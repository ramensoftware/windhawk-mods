// ==WindhawkMod==
// @id              andkon-multirow-taskbar
// @name            Draggable, All-in-One Multirow Taskbar & Systray for Windows 11 (v2)
// @description     Bring the Windows 10 taskbar experience to Windows 11 with draggable rows, a full-height Search box and a multirow system tray.
// @version         2.1.3
// @author          andkon
// @github          https://github.com/andkondev
// @homepage        https://andkon.dev/draggable-multirow-taskbar-systray-windows-11/
// @license         GPL-3.0
// @include         explorer.exe
// @include         SearchHost.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lole32 -loleaut32 -lruntimeobject -ladvapi32 -ldwmapi -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
The Windows 10 taskbar experience, brought back to Windows 11.

**[See the interactive comparison and setup guide on andkon.dev](https://andkon.dev/draggable-multirow-taskbar-systray-windows-11/)**

**Windows 11 (17 of 21 buttons visible)**

![One row with 17 of 21 buttons visible](https://raw.githubusercontent.com/andkondev/draggable-multirow-taskbar-systray-windows-11/f1e0d096694100aac8a319757cdbd16cd95e79a7/site/assets/screenshots/windows-11.png)

**With the mod (all 21 visible)**

![Two rows with all 21 buttons visible](https://raw.githubusercontent.com/andkondev/draggable-multirow-taskbar-systray-windows-11/f1e0d096694100aac8a319757cdbd16cd95e79a7/site/assets/screenshots/windows-11-with-mod.png)

Drag the top edge to resize the taskbar, wrap apps and rearrange the tray together. Choose left alignment and Search box to keep the editor centered vertically as you type. Windows 10-style buttons, Search, a solid background and all tray icons are enabled by default.

**Before enabling** - Disable other taskbar layout mods, including the original Draggable, All-in-One Multirow Taskbar (0.1.0). Only one tool can use XAML Diagnostics in Explorer at a time. Windows 11 Taskbar Styler may prompt you to block this mod. Avoid using both together, or running UWPSpy or TranslucentTB on the same connection.

**Similar mods** - Multirow taskbar for Windows 11, Taskbar height and icon size, and Taskbar tray icon spacing and grid handle parts of this layout separately. You don't need Always show all taskbar tray icons with our show-all option enabled.

**Tray icons** - Refreshing the tray briefly writes and deletes an empty value under `HKCU\Control Panel\NotifyIconSettings`. Failed cleanup can leave it behind. On disable, Windows may mark icons with no saved preference as hidden.

**Compatibility** - Tested on Windows 11 x64 with one display. ARM64 is untested. If re-enabling has no effect, save your work and sign out and back in.

Based on Shaerif's Taskbar Resize and Rows Without Symbols, with code from m417z and the TranslucentTB contributors.

[Settings and troubleshooting](https://github.com/andkondev/draggable-multirow-taskbar-systray-windows-11/blob/main/docs/user-guide.md) | [Credits](https://github.com/andkondev/draggable-multirow-taskbar-systray-windows-11/blob/main/THIRD_PARTY_NOTICES.md)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- SolidBackground: true
  $name: Solid taskbar background
  $description: Cover the area behind the taskbar while Windows repaints after sign-in or resizing. Turn off to preserve wallpaper tint.
- ClassicButtons: true
  $name: Windows 10 running lines and highlights
  $description: Underline the whole running app and tint the active button with the system accent.
- SmoothLaunch: true
  $name: Smooth pinned app transitions
  $description: Keep a pinned icon in place and reveal its label as neighboring buttons move aside.
- ClassicSearch: true
  $name: Full-height rectangular Search box
  $description: Choose Search box and left alignment in Windows. With panel fitting enabled, keep a full-height box on crowded rows. Other Search modes keep their native designs.
- FitSearch: true
  $name: Fit the Windows Search panel above the taskbar
  $description: With the full Windows search box enabled, line up the native text field and leave room for all taskbar rows. Requires access to SearchHost.exe.
- ShowAllTrayIcons: true
  $name: Show all notification icons
  $description: Display ordinary tray icons without changing saved per-app choices. Apps can still hide their own icons.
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
  $description: Fill each row from left to right, reserving space for Start, Search and Task View. Turn off to stretch buttons across the height of the bar.
- TrayIconLayout: wrap
  $name: Notification area icons on a taller taskbar
  $description: How the icons next to the clock use two or more rows. With "Fill the rows" they stack into the rows, so the notification area gets narrower and the button rows get longer.
  $options:
  - wrap: Fill the rows
  - line: One line in the middle
- IntegrateSystemIcons: true
  $name: Include system icons in the notification rows
  $description: Keep the Windows controls for network, volume and battery side by side in the same grid as app and status icons. Only applies when icons fill two or more rows. One row and unfamiliar layouts use the standard Windows controls.
- DirectStatusClicks: false
  $name: Open Wi-Fi and sound panels directly
  $description: On wrapped rows, a left click on a recognized Wi-Fi signal or volume icon opens available networks or sound output. Battery, Ethernet, unrecognized icons and Win+A keep Quick Settings. These Windows shortcuts can change with an update.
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
  $description: Choose the height of centered notification controls and the clock. In a shared grid each icon uses one row. Show desktop always fills the full height.
  $options:
  - icon: Icon size, like one row
  - full: Full taskbar height
- EdgeResizeEnabled: true
  $name: Drag the top edge to resize
- EdgeResizeGripPixels: 4
  $name: Grip height
  $description: Height of the drag area at the top edge, in pixels at 100% scaling.
*/
// ==/WindhawkModSettings==

/*
Derived from Shaerif's Taskbar Resize and Rows Without Symbols 0.1.35
(https://github.com/Shaerif/windhawk-mods/tree/706be5fcc4fd17afda78769af883a168a9d5c703).
Modified by andkon in December 2026. The base adapts m417z's Windows 11
Taskbar Styler, based on ExplorerTAP from TranslucentTB, and uses techniques
from Taskbar height and icon size. Tray visibility adapts m417z's Always
show all taskbar tray icons 1.1. See https://github.com/m417z and
https://github.com/TranslucentTB/TranslucentTB/tree/develop/ExplorerTAP.
This derivative is distributed under the GNU General Public License v3.0.
*/

#include <algorithm>
#include <cmath>

// Independent of Win32 and XAML so the installed single file and the
// offline regression tests both run exactly the same layout arithmetic.
namespace RowGeometry {
// Convert the native 12-DIP results inset and 32-DIP editor to
// physical pixels once. Only the editor may cover the taskbar. Leave
// the resize edge, both gutters and the neighboring buttons reachable.
struct SearchDock {
    int x{}, y{}, width{}, height{}, results{}, left{}, right{}, top{}, bottom{};
    bool operator==(SearchDock const&) const = default;
    explicit operator bool() const { return results > 0; }
};

inline SearchDock PlaceSearch(int screenWidth, int screenHeight, int barHeight,
                              int popupWidth, int popupHeight, int anchor,
                              double scale) {
    if (scale < 0.5 || scale > 8) return {};
    auto px = [=](int dip) { return static_cast<int>(std::round(dip * scale)); };
    int x = anchor - px(12);
    int y = screenHeight - popupHeight;
    int results = popupHeight - barHeight;
    if (anchor < px(16) || anchor > px(110) || x < 0 || y < 0 ||
        barHeight < px(40) || results < px(200) ||
        popupWidth < px(300) || popupWidth > screenWidth - x) return {};
    int center = popupHeight - barHeight / 2;
    return {x, y, popupWidth, popupHeight, results, px(12), px(12) + px(220),
            center - px(16) - 1, center + px(16) + 1};
}

struct Pack {
    const double width;
    const double indent;
    const int rows;
    double cursor = 0;
    int row = 0;
    double gaps = 0;
    double extent = 0;

    // Preserve the native order and every launcher's column on each row.
    // Count end gaps only where another row can absorb the next button.
    bool Next(double button, double& start) {
        if (row >= rows) return false;
        const double origin = row == 0 ? 0 : indent;
        if (cursor > origin && cursor + button > width + 0.5) {
            if (++row >= rows) return false;
            gaps += std::max(0.0, width - cursor);
            cursor = indent;
        }
        start = cursor;
        cursor += button;
        extent = std::max(extent, cursor);
        return true;
    }

    double RightMargin(double firstRowExtra, bool preparingSingle) const {
        if (preparingSingle) return 0;
        return std::min(0.0, gaps - (rows - 1) * (width - indent) - firstRowExtra);
    }
};

// A wider list can make Windows expand the search box and switch all
// buttons to a larger size. If that overflowed, the newly freed launcher
// columns do not represent additional capacity at the larger size.
bool RepeatsOverflow(double requested, double failed, double previousIndent,
                     double indent, int rows) {
    const double freed = std::max(0.0, previousIndent - indent) * (rows - 1);
    return requested <= failed + freed + 0.5;
}

int RowsAtDrag(int from, int delta, int pixels, int low, int high) {
    if (pixels <= 0) return from;
    auto steps = static_cast<int>(std::lround(static_cast<double>(delta) / pixels));
    return std::clamp(from + steps, low, std::max(low, high));
}

int ShrinkStep(int current, int requested) {
    return std::max(current - 1, requested);
}

// A centered one-row tray control extends half a row below the
// middle of the target frame. XAML can still be clipping to the
// previous surface, even when Explorer has already moved the bar.
bool CenteredTrayFits(double available, double frame, double row) {
    return available + 0.5 >= (frame + row) / 2;
}

// Compute both edges from the same monitor origin. Do not assume that
// the primary display is leftmost, topmost or at the same scale.
struct Bounds { int left, top, right, bottom; };
bool VisibleEdge(const Bounds& bar, const Bounds& monitor, int grip,
                 Bounds& edge, bool& bottom) {
    const int height = bar.bottom - bar.top;
    if (grip <= 0 || height < 2 * grip || bar.right - bar.left <= height) return false;
    edge = {std::max(bar.left, monitor.left), std::max(bar.top, monitor.top),
            std::min(bar.right, monitor.right), std::min(bar.bottom, monitor.bottom)};
    bottom = std::abs(bar.bottom - monitor.bottom) <= 1;
    if (edge.right <= edge.left || edge.bottom - edge.top < height - 1 ||
        (!bottom && std::abs(bar.top - monitor.top) > 1)) return false;
    if (bottom) edge.bottom = edge.top + grip;
    else edge.top = edge.bottom - grip;
    return true;
}
template<class Thickness>
bool SameThickness(Thickness const& a, Thickness const& b) {
    return std::abs(a.Left - b.Left) < 0.01 && std::abs(a.Top - b.Top) < 0.01 &&
           std::abs(a.Right - b.Right) < 0.01 &&
           std::abs(a.Bottom - b.Bottom) < 0.01;
}

// Layout reaches the new size before the host surface on growth. On a
// shrink the host can crop the old layout before the next arrangement.
// Fit whole rows in both. A transitional single row inside the taller
// frame is still a grid. A settled single row uses Windows' own controls.
int VisibleTrayRows(int rows, int pending, double surface, double rowHeight) {
    if (pending > 0) rows = std::min(rows, pending);
    // Physical rounding at fractional scale (e.g. 3 x 45 at 125%) and
    // a one-pixel edge can both shorten the reported surface. Allow two
    // DIPs, well below a single row even at the minimum setting of 24.
    while (rows > 1 && surface + 2.0 < rows * rowHeight) --rows;
    return rows;
}

// Place app icons, auxiliary stacks and the Quick Settings strip in tab
// order. Each Windows-owned stack stays on one row. With no holes around
// the clock, advancing a single cursor also avoids a scan per icon.
template<class Items>
int PlaceTrayRuns(Items& items, int rows) {
    if (rows < 1 || items.empty()) return 0;
    int total = 0, widest = 1;
    for (auto const& item : items) {
        if (item.span < 1 || item.span > 4096 - total) return 0;
        total += item.span;
        widest = std::max(widest, item.span);
    }
    int first = std::max(widest, 1 + (total - 1) / rows);
    for (int columns = first; columns <= total; ++columns) {
        int row = 0, column = 0;
        for (auto& item : items) {
            if (column + item.span > columns) {
                column = 0;
                if (++row == rows) break;
            }
            item.row = row;
            item.column = column;
            column += item.span;
        }
        if (row < rows) return columns;
    }
    return 0;
}

} // namespace RowGeometry

#ifndef ANDKON_GEOMETRY_TEST

#define WH_WINRT_WINUI2
#include <windhawk_utils.h>

#include <Unknwn.h>
#include <combaseapi.h>
#include <ocidl.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <windowsx.h>
#include <xamlom.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>

#include <atomic>
#include <memory>
#include <condition_variable>
#include <deque>
#include <limits>
#include <mutex>
#include <string>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.Devices.Input.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/base.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <unordered_map>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;

////////////////////////////////////////////////////////////////////////////////
// Settings and shared state

// LoadSettings writes these on the Windhawk thread while the grip window and
// the XAML threads read them, so each field is atomic.
struct {
    std::atomic<bool> solidBackground;
    std::atomic<int> rowHeight;
    std::atomic<int> rows;
    std::atomic<int> minRows;
    std::atomic<int> maxRows;
    std::atomic<int> iconSize;
    std::atomic<bool> multirowLayout;
    std::atomic<bool> showAllTrayIcons;
    std::atomic<bool> classicButtons;
    std::atomic<bool> classicSearch;
    std::atomic<bool> fitSearch;
    std::atomic<bool> smoothLaunch;
    // Notification area at more than one row: icons fill the rows (true) or
    // stay on one line, and the icons and clock are one row tall (false) or
    // as tall as the taskbar.
    std::atomic<bool> trayWrap;
    std::atomic<bool> integrateSystemIcons;
    std::atomic<bool> directStatusClicks;
    // The same choice for the buttons of the Separate System Tray Icons mod.
    std::atomic<bool> trayExtraWrap;
    // The shared grid also uses the free rows above and below the clock.
    std::atomic<bool> fillAroundClock;
    std::atomic<bool> trayFullHighlight;
    std::atomic<bool> edgeResizeEnabled;
    std::atomic<int> edgeResizeGripPixels;
} g_settings;

std::atomic<int> g_effectiveRows{1};
// While shrinking, move the leading controls inside the new bounds before
// changing the height. On growth the XAML root supplies the visible bounds.
std::atomic<int> g_pendingHeightRows{0};
std::atomic<bool> g_unloading{false};
// A failed event revocation must never turn into a call into freed code.
std::atomic<bool> g_detachUncertain{false};
std::atomic<bool> g_tapInjected{false};
std::atomic<unsigned> g_styleRevision{1};

////////////////////////////////////////////////////////////////////////////////
// Explorer-only view of ordinary tray icon preferences. Adapted from m417z's
// Always show all taskbar tray icons v1.1 (GPL-3.0):
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-notification-icons-show-all.wh.cpp
// Keep Explorer's own icons, callbacks and overflow UI. No persisted promotion,
// settings polling, symbols or dependency on the taskbar's XAML layout.

namespace TrayVisibility {

using QueryKeyFn = LONG(NTAPI*)(HANDLE, int, PVOID, ULONG, PULONG);
static QueryKeyFn queryKey;
static decltype(&RegGetValueW) readOriginal;
static decltype(&RegSetValueExW) writeOriginal;
static std::atomic<bool> active{false};
static bool installed;
static bool applied;
static std::mutex refreshMutex;

// KeyNameInformation returns a byte count and a counted, nonterminated name.
// Other Explorer registry accesses never need this query or a heap allocation.
struct KeyName {
    ULONG bytes;
    WCHAR text[320];
};
static KeyName prefix;

static bool ReadName(HKEY key, KeyName& name) {
    ULONG size = 0;
    constexpr int kKeyNameInformation = 3;
    return queryKey(key, kKeyNameInformation, &name, sizeof(name), &size) == 0 &&
           size >= sizeof(ULONG) && size <= sizeof(name) && name.bytes != 0 &&
           name.bytes <= size - sizeof(ULONG) &&
           name.bytes % sizeof(WCHAR) == 0;
}

static bool GetUserPrefix() {
    // Obtain a real handle even on first logon before NotifyIconSettings exists.
    HKEY key;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel", 0,
                      KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
        return false;
    }
    bool ok = ReadName(key, prefix);
    RegCloseKey(key);
    constexpr WCHAR suffix[] = L"\\NotifyIconSettings\\";
    if (!ok || prefix.bytes + sizeof(suffix) > sizeof(prefix.text)) {
        return false;
    }
    memcpy(prefix.text + prefix.bytes / sizeof(WCHAR), suffix, sizeof(suffix));
    prefix.bytes += sizeof(suffix) - sizeof(WCHAR);
    return true;
}

static bool IsIconId(PCWSTR id, size_t length) {
    if (length == 0 || length > 20) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (id[i] < L'0' || id[i] > L'9') {
            return false;
        }
    }
    return true;
}

static bool IsPromotion(HKEY key, PCWSTR value) {
    if (!value || (*value != L'I' && *value != L'i') ||
        !active.load() || _wcsicmp(value, L"IsPromoted") || g_unloading) {
        return false;
    }
    KeyName name;
    size_t n = prefix.bytes / sizeof(WCHAR);
    return ReadName(key, name) && name.bytes > prefix.bytes &&
           _wcsnicmp(name.text, prefix.text, n) == 0 &&
           IsIconId(name.text + n, name.bytes / sizeof(WCHAR) - n);
}

static LSTATUS WINAPI Read(HKEY key, PCWSTR subkey, PCWSTR value, DWORD flags,
                           LPDWORD type, PVOID data, LPDWORD bytes) {
    if ((!subkey || !*subkey) && (flags & RRF_RT_REG_DWORD) &&
        data && bytes && *bytes >= sizeof(DWORD) && IsPromotion(key, value)) {
        // Both a missing preference and an explicit "hidden" become visible.
        // Keep invalid calls, unexpected types and access errors native.
        DWORD actualType = 0;
        LSTATUS status = readOriginal(key, subkey, value, flags, &actualType,
                                      data, bytes);
        if (type) {
            *type = actualType;
        }
        if (status != ERROR_FILE_NOT_FOUND &&
            (status != ERROR_SUCCESS || actualType != REG_DWORD)) {
            return status;
        }
        constexpr DWORD shown = 1;
        memcpy(data, &shown, sizeof(shown));
        *bytes = sizeof(shown);
        if (type) {
            *type = REG_DWORD;
        }
        return ERROR_SUCCESS;
    }
    return readOriginal(key, subkey, value, flags, type, data, bytes);
}

static LSTATUS WINAPI Write(HKEY key, PCWSTR value, DWORD reserved, DWORD type,
                            const BYTE* data, DWORD bytes) {
    // Don't let Explorer persist the temporary view. Other processes (including
    // Settings) still read and edit the user's actual per-app choices.
    if (type == REG_DWORD && !reserved && data && bytes == sizeof(DWORD) &&
        IsPromotion(key, value)) {
        return ERROR_SUCCESS;
    }
    return writeOriginal(key, value, reserved, type, data, bytes);
}

static void RefreshExistingTray() {
    // A fresh shell will read through the hooks as it creates the tray.
    DWORD pid = 0;
    HWND bar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!bar || !GetWindowThreadProcessId(bar, &pid) ||
        pid != GetCurrentProcessId()) {
        return;
    }

    // An existing shell caches icon promotion and watches each icon key.
    // Wake the watchers once with our own short-lived, unique marker. Never
    // touch IsPromoted, UIOrderList, or any pre-existing value.
    GUID id;
    WCHAR marker[64] = L"_AndkonTray_";
    constexpr int offset = ARRAYSIZE(L"_AndkonTray_") - 1;
    if (FAILED(CoCreateGuid(&id)) ||
        !StringFromGUID2(id, marker + offset, ARRAYSIZE(marker) - offset)) {
        return;
    }
    HKEY base;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\NotifyIconSettings",
                      0, KEY_ENUMERATE_SUB_KEYS, &base) != ERROR_SUCCESS) {
        return;
    }
    for (DWORD i = 0;; ++i) {
        WCHAR child[256];
        DWORD n = ARRAYSIZE(child);
        if (RegEnumKeyExW(base, i, child, &n, nullptr, nullptr, nullptr,
                          nullptr) != ERROR_SUCCESS) {
            break;
        }
        HKEY key;
        if (!IsIconId(child, n) ||
            RegOpenKeyExW(base, child, 0, KEY_QUERY_VALUE | KEY_SET_VALUE,
                          &key) != ERROR_SUCCESS) {
            continue;
        }
        DWORD size = 0;
        if (RegQueryValueExW(key, marker, nullptr, nullptr, nullptr, &size) ==
                ERROR_FILE_NOT_FOUND &&
            RegSetValueExW(key, marker, 0, REG_NONE, nullptr, 0) ==
                ERROR_SUCCESS) {
            LSTATUS result = RegDeleteValueW(key, marker);
            if (result != ERROR_SUCCESS && result != ERROR_FILE_NOT_FOUND) {
                Wh_Log(L"Tray refresh marker cleanup failed (%ld): %s",
                       result, marker);
            }
        }
        RegCloseKey(key);
    }
    RegCloseKey(base);
}

void Install(HMODULE kernelBase) {
    HMODULE nt = GetModuleHandleW(L"ntdll.dll");
    if (!kernelBase || !nt) {
        return;
    }
    queryKey = reinterpret_cast<QueryKeyFn>(GetProcAddress(nt, "NtQueryKey"));
    auto read = reinterpret_cast<decltype(readOriginal)>(
        GetProcAddress(kernelBase, "RegGetValueW"));
    auto write = reinterpret_cast<decltype(writeOriginal)>(
        GetProcAddress(kernelBase, "RegSetValueExW"));
    // A partially installed pair passes everything through unchanged.
    installed = queryKey && read && write && GetUserPrefix() &&
                WindhawkUtils::SetFunctionHook(write, Write, &writeOriginal) &&
                WindhawkUtils::SetFunctionHook(read, Read, &readOriginal);
    if (!installed) {
        Wh_Log(L"Tray promotion unavailable, keeping Windows icon preferences");
        return;
    }
    // Icon promotion uses only Explorer's ordinary tray preference reads.
    // Start before the first read even if XAML is not ready yet.
    active = g_settings.showAllTrayIcons.load();
}

void SetEnabled(bool enabled) {
    std::lock_guard guard(refreshMutex);
    enabled = installed && enabled && !g_unloading;
    active = enabled;
    if (applied != enabled) {
        applied = enabled;
        RefreshExistingTray();
    }
}

void Shutdown() {
    SetEnabled(false);
}

}  // namespace TrayVisibility

constexpr double kDefaultFrameHeight = 48.0;

int ClampInt(int value, int low, int high) {
    if (high < low) {
        high = low;
    }
    return std::min(std::max(value, low), high);
}

void LoadSettings() {
    g_settings.solidBackground = Wh_GetIntSetting(L"SolidBackground") != 0;
    g_settings.rowHeight = ClampInt(Wh_GetIntSetting(L"RowHeight"), 24, 200);
    g_settings.minRows = ClampInt(Wh_GetIntSetting(L"MinRows"), 1, 10);
    g_settings.maxRows =
        ClampInt(Wh_GetIntSetting(L"MaxRows"), g_settings.minRows, 10);
    g_settings.rows = ClampInt(Wh_GetIntSetting(L"Rows"), g_settings.minRows,
                               g_settings.maxRows);
    g_settings.iconSize = ClampInt(Wh_GetIntSetting(L"IconSize"), 0, 128);
    g_settings.multirowLayout = Wh_GetIntSetting(L"MultirowLayout") != 0;
    g_settings.smoothLaunch = Wh_GetIntSetting(L"SmoothLaunch") != 0;
    g_settings.classicButtons = Wh_GetIntSetting(L"ClassicButtons") != 0;
    g_settings.classicSearch = Wh_GetIntSetting(L"ClassicSearch") != 0;
    g_settings.fitSearch = Wh_GetIntSetting(L"FitSearch") != 0;
    g_settings.showAllTrayIcons = Wh_GetIntSetting(L"ShowAllTrayIcons") != 0;
    g_settings.integrateSystemIcons = Wh_GetIntSetting(L"IntegrateSystemIcons") != 0;
    g_settings.directStatusClicks = Wh_GetIntSetting(L"DirectStatusClicks") != 0;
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

// Wait for known callback frames before fencing the UI threads. A nested
// message loop can answer a message before its outer callback returns.
struct CallbackFrame {
    std::atomic<int>& count;
    explicit CallbackFrame(std::atomic<int>& depth) : count(depth) { ++count; }
    ~CallbackFrame() { --count; }
};
std::atomic<int> g_dispatchDepth{0};
std::mutex g_fenceLock;
std::vector<DWORD> g_fenceThreads;

void RequireThreadFence(DWORD thread) noexcept {
    try {
        std::lock_guard guard(g_fenceLock);
        auto& ids = g_fenceThreads;
        if (std::find(ids.begin(), ids.end(), thread) == ids.end())
            ids.push_back(thread);
    } catch (...) {
        g_detachUncertain = true;
    }
}

// Only for unresolved registrations, windows or callbacks at final unload.
// Never let a late callback return into unmapped code.
void KeepCallbackCodeLoaded(PCWSTR reason) {
    HMODULE module = nullptr;
    if (GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                              GET_MODULE_HANDLE_EX_FLAG_PIN,
                          reinterpret_cast<LPCWSTR>(&g_unloading), &module)) {
        Wh_Log(L"Keeping inactive module until process exit: %s", reason);
    } else {
        Wh_Log(L"Cannot retain module (%u): %s", GetLastError(), reason);
    }
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    DWORD pid = 0;
    DWORD thread = GetWindowThreadProcessId(hWnd, &pid);
    if (!thread || pid != GetCurrentProcessId() || !runFromWindowThreadRegisteredMsg) {
        return false;
    }
    if (thread == GetCurrentThreadId()) {
        try {
            proc(procParam);
            return true;
        } catch (...) {
            return false;
        }
    }

    // Only the sending thread supplies a function and its arguments. The
    // registered window message carries an opaque serial number. Execute
    // once, even if more than one dispatch hook is active on a UI thread.
    struct Request {
        HWND window;
        DWORD thread;
        RunFromWindowThreadProc_t run;
        PVOID arg;
        bool started = false;
        bool done = false;
        bool ok = false;
    };
    static std::mutex lock;
    static std::condition_variable complete;
    static std::unordered_map<WPARAM, Request*> pending;
    static std::atomic<WPARAM> serial{0};
    Request request{hWnd, thread, proc, procParam};
    const WPARAM ticket = ++serial;
    auto dispatch = [](int code, WPARAM w, LPARAM l) -> LRESULT {
        CallbackFrame frame(g_dispatchDepth);
        if (code == HC_ACTION) {
            const auto& msg = *reinterpret_cast<const CWPSTRUCT*>(l);
            if (msg.message == runFromWindowThreadRegisteredMsg) {
                Request* job = nullptr;
                {
                    std::lock_guard guard(lock);
                    auto it = pending.find(msg.wParam);
                    if (it != pending.end() && it->second->window == msg.hwnd &&
                        it->second->thread == GetCurrentThreadId() &&
                        !it->second->started) {
                        job = it->second;
                        job->started = true;
                    }
                }
                if (job) {
                    try {
                        job->run(job->arg);
                        job->ok = true;
                    } catch (...) {
                        Wh_Log(L"UI thread dispatch failed %08X", winrt::to_hresult());
                    }
                    std::lock_guard guard(lock);
                    job->done = true;
                    complete.notify_all();
                }
            }
        }
        return CallNextHookEx(nullptr, code, w, l);
    };

    {
        std::lock_guard guard(lock);
        if (!pending.emplace(ticket, &request).second) return false;
    }
    auto hook = SetWindowsHookEx(WH_CALLWNDPROC, dispatch, nullptr, thread);
    bool delivered = false;
    if (hook) {
        // Abandon an undelivered ticket if the thread is hung. If work
        // began, its argument remains valid until the handler returns.
        delivered = SendMessageTimeout(hWnd, runFromWindowThreadRegisteredMsg,
            ticket, 0, SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT, 3000, nullptr) != 0;
        if (!UnhookWindowsHookEx(hook) &&
            GetLastError() != ERROR_INVALID_HOOK_HANDLE) {
            g_detachUncertain = true;
        }
    }
    std::unique_lock guard(lock);
    pending.erase(ticket);
    // An undelivered send may still have a hook frame on the stack.
    // Don't turn a transient timeout into a permanent unload failure.
    if (hook && !delivered) RequireThreadFence(thread);
    complete.wait(guard, [&] { return !request.started || request.done; });
    return request.done && request.ok;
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

    // Post directly to both classes. Secondary bars may be owned by
    // another thread and cannot rely on the primary forwarding this hint.
    for (auto cls : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND bar = nullptr;
        while ((bar = FindWindowEx(nullptr, bar, cls, nullptr))) {
            DWORD pid = 0;
            if (GetWindowThreadProcessId(bar, &pid) && pid == GetCurrentProcessId())
                PostMessage(bar, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0);
        }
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

namespace AppMotion { struct History; }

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
    winrt::weak_ref<wux::UIElement> fadeTarget;
    ULONGLONG installedAt = 0;
    double nativeX = std::numeric_limits<double>::quiet_NaN();
};

// Each XAML island owns its measurements and transforms, even when
// Windows uses a single dispatcher for multiple displays.
namespace SearchFace {
struct Face;
struct StartInset;
struct Column;
struct TrayHold;
}
struct RowLayout {
    std::shared_ptr<SearchFace::Face> face;
    std::shared_ptr<SearchFace::StartInset> startInset;
    std::shared_ptr<SearchFace::Column> searchColumn;
    std::shared_ptr<SearchFace::TrayHold> trayHold;
    winrt::weak_ref<wux::FrameworkElement> searchTemplate;
    bool wantsBox = false;
    ULONGLONG checkSearchMode = 0;
    winrt::weak_ref<wux::FrameworkElement> unsupportedSearch;
    unsigned unsupportedRevision = 0;
    bool verified = false;
    int probes = 0;
    int targetRows = 0;
    ULONGLONG reflowUntil = 0;
    ULONGLONG reflowLimit = 0;
    ULONGLONG settleDue = 0;
    bool settleOnce = false;
    ULONGLONG firstPaintUntil = 0;
    ULONGLONG nextProbe = 0;
    std::unordered_map<void*, RowTransform> transforms;
    std::vector<int> lastCounts;
    int lastWidth = -1;
    int lastWidgets = -1;
    size_t lastItemCount = 0;
    double leftOverMargin = 0;
    double leftOverIndent = 0;
    size_t leftOverItems = 0;
    int leftOverRows = 0;
    ULONGLONG windowStart = 0;
    int changes = 0;
};

struct TrayLayout;
struct TrackedElement {
    std::unique_ptr<RowLayout> layout;
    std::unique_ptr<TrayLayout> tray;
    bool dead = false;
    bool detached = false;
    std::shared_ptr<AppMotion::History> motion;
    InstanceHandle handle = 0;
    ElementKind kind = ElementKind::Inner;
    winrt::weak_ref<wux::FrameworkElement> element;
    std::vector<SavedValue> saved;
    int64_t heightToken = 0;
    int64_t maxHeightToken = 0;
    winrt::event_token layoutUpdatedToken{};
    winrt::event_token preparedToken{};
    // TrayItems only: keeps Left and Right in icon order while the icons
    // fill the rows.
    winrt::event_token previewKeyToken{};
    winrt::event_token gettingFocusToken{};
    // TrayItems only: the tray row that has the key and focus handlers for
    // the shared notification grid or stacked third-party buttons.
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

// A deque keeps references valid when tracking adds entries during a pass.
thread_local std::deque<TrackedElement> g_tracked;
thread_local bool g_selfSetting = false;
thread_local bool g_inArrangeRows = false;

// A XAML write can synchronously report Remove and Add. Make an entry
// unfindable immediately, but defer teardown and compaction until the
// outermost caller is finished with its references.
thread_local unsigned g_trackingDepth = 0;
thread_local bool g_removalsPending = false;
struct TrackingPass {
    bool previousSetting = g_selfSetting;
    TrackingPass() { ++g_trackingDepth; }
    TrackingPass(const TrackingPass&) = delete;
    ~TrackingPass();
};
// The last logged rows pass stop and button rows summary. Logs repeat only
// when they change.
thread_local std::wstring g_lastPassStop;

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
    if (!handle) return nullptr;
    for (size_t i = 0; i < g_tracked.size(); ++i) {
        auto& entry = g_tracked[i];
        if (!entry.dead && entry.handle == handle) {
            return &entry;
        }
    }
    return nullptr;
}

TrackedElement* FindTrackedByElement(wux::FrameworkElement const& element) {
    for (size_t i = 0; i < g_tracked.size(); ++i) {
        auto& entry = g_tracked[i];
        if (entry.dead) continue;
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

// Classic app buttons. Keep Explorer in charge of template selection, window
// grouping, badges, labels, progress, attention and all input. Only the paint
// changes. In particular, resizing a running line never remeasures its button.
#include <chrono>
#include <map>
#include <memory>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>

namespace Indicators {
namespace comp = winrt::Windows::UI::Composition;
namespace view = winrt::Windows::UI::ViewManagement;
using Preview = wux::Hosting::ElementCompositionPreview;
using Color = winrt::Windows::UI::Color;
using Element = wux::FrameworkElement;
using Group = wux::VisualStateGroup;

// A clip hides the shell's pill or empty background plate without fighting
// visual-state animations, unbinding its brush or changing the grid's size.
struct Part {
    winrt::weak_ref<Element> element;
    wuxm::RectangleGeometry mask{nullptr};
    bool localNull = false;

    bool Hide() {
        auto part = element.get();
        if (!part) {
            return false;
        }
        if (mask) {
            return part.Clip() == mask;
        }
        auto saved = part.ReadLocalValue(wux::UIElement::ClipProperty());
        if (part.Clip() || (saved && saved != wux::DependencyProperty::UnsetValue())) {
            return false;
        }
        localNull = !saved;
        mask = wuxm::RectangleGeometry();
        // XAML can retain the previous insets after removing the clip.
        // Reusing them can leave a new composition clip fully open. Keep
        // the rectangle outside the part and vary its origin on each hide.
        static thread_local uint32_t nextMask = GetTickCount();
        const uint32_t id = ++nextMask;
        const float x = -16.f - (id & 0xffffu) / 64.f;
        const float y = -16.f - (id >> 16) / 64.f;
        mask.Rect({x, y, 1, 1});
        part.Clip(mask);
        return true;
    }

    void Show() noexcept {
        if (auto old = std::exchange(mask, nullptr)) {
            try {
                if (auto part = element.get(); part && part.Clip() == old) {
                    if (localNull) {
                        part.Clip(nullptr);
                    } else {
                        part.ClearValue(wux::UIElement::ClipProperty());
                    }
                }
            } catch (...) {}
        }
    }
};

struct Button {
    InstanceHandle owner = 0;
    uint64_t lastPass = 0;
    int needParts = 0;
    winrt::weak_ref<Element> button;
    winrt::weak_ref<wuxc::Panel> panel;
    Part pill, plate;
    winrt::weak_ref<Group> running, common;
    Group::CurrentStateChanged_revoker runningChanged, commonChanged;
    Element::Loaded_revoker loaded;
    Element::ActualThemeChanged_revoker themeChanged;
    comp::SpriteVisual line{nullptr};
    comp::InsetClip edges{nullptr};
    comp::CompositionColorBrush ink{nullptr};
    float inset = -1;
    wf::IInspectable savedBackground{nullptr};
    wuxm::SolidColorBrush fill{nullptr};
    bool busy = false;

    void ResetLine() noexcept {
        pill.Show();
        if (auto old = std::exchange(line, nullptr)) {
            try {
                if (auto host = panel.get();
                    host && Preview::GetElementChildVisual(host) == old) {
                    Preview::SetElementChildVisual(host, nullptr);
                }
            } catch (...) {}
        }
        edges = nullptr;
        ink = nullptr;
        inset = -1;
    }

    void ResetBackground() noexcept {
        plate.Show();
        if (auto old = std::exchange(fill, nullptr)) {
            try {
                if (auto p = panel.get(); p && p.Background() == old) {
                    if (savedBackground == wux::DependencyProperty::UnsetValue()) {
                        p.ClearValue(wuxc::Panel::BackgroundProperty());
                    } else {
                        p.SetValue(wuxc::Panel::BackgroundProperty(), savedBackground);
                    }
                }
            } catch (...) {}
        }
        savedBackground = nullptr;
    }

    void Reset() noexcept {
        ResetLine();
        ResetBackground();
    }

    void Disconnect() noexcept {
        loaded.revoke();
        themeChanged.revoke();
        runningChanged.revoke();
        commonChanged.revoke();
        running = {};
        common = {};
        Reset();
    }

    void DrawLine(Element const& host, Color color, float target, bool animate) {
        auto child = Preview::GetElementChildVisual(host);
        if (child != line) {
            // Another component owns the visual. Leave that and the shell's
            // indicator alone.
            ResetLine();
            return;
        }
        if (!line) {
            auto compositor = Preview::GetElementVisual(host).Compositor();
            line = compositor.CreateSpriteVisual();
            ink = compositor.CreateColorBrush(color);
            edges = compositor.CreateInsetClip(target, 0, target, 0);
            line.Brush(ink);
            line.Clip(edges);
            line.BorderMode(comp::CompositionBorderMode::Hard);
            line.RelativeSizeAdjustment({1, 0});
            line.RelativeOffsetAdjustment({0, 1, 0});
            line.Size({0, 3});
            line.Offset({0, -3, 0});
            inset = target;
            Preview::SetElementChildVisual(host, line);
        } else {
            if (ink.Color() != color) {
                ink.Color(color);
            }
            if (inset != target) {
                if (animate) {
                    auto move = line.Compositor().CreateScalarKeyFrameAnimation();
                    move.Duration(std::chrono::milliseconds(90));
                    move.InsertKeyFrame(1, target);
                    edges.StartAnimation(L"LeftInset", move);
                    edges.StartAnimation(L"RightInset", move);
                } else {
                    edges.LeftInset(target);
                    edges.RightInset(target);
                }
                inset = target;
            }
        }
        if (!pill.Hide()) {
            ResetLine();
        }
    }

    void DrawBackground(wuxc::Panel const& p, Color tint) {
        if (!fill) {
            savedBackground = p.ReadLocalValue(wuxc::Panel::BackgroundProperty());
            if (IsBinding(savedBackground)) {
                savedBackground = nullptr;
                return;
            }
            fill = wuxm::SolidColorBrush(tint);
            p.Background(fill);
        } else if (p.Background() != fill) {
            ResetBackground();
            return;
        } else if (fill.Color() != tint) {
            fill.Color(tint);
        }
        if (!plate.Hide()) {
            ResetBackground();
        }
    }
};

// Handlers look up a button by its current XAML identity. Only a weak
// reference is kept to the view, which Windows can recycle.
thread_local std::map<InstanceHandle, std::shared_ptr<Button>> buttons;
thread_local view::UISettings colors{nullptr};

void DiscoverParts(Button& b, wuxc::Panel const& panel);

winrt::hstring State(winrt::weak_ref<Group> const& group) {
    auto g = group.get();
    auto state = g ? g.CurrentState() : nullptr;
    return state ? state.Name() : winrt::hstring{};
}

void Paint(Button& b, bool animate) {
    auto host = b.button.get();
    auto panel = b.panel.get();
    if (!host || !panel || !g_settings.classicButtons || g_unloading) {
        b.Reset();
        return;
    }
    auto state = State(b.running);
    auto common = State(b.common);
    const std::wstring_view interaction = common;
    const bool active = state == L"ActiveRunningIndicator";
    const bool over = state == L"InactiveRunningIndicatorPointerOver";
    const bool pin = state == L"NoRunningIndicator";
    if (!b.plate.element.get() || (!pin && !b.pill.element.get())) {
        DiscoverParts(b, panel);
    }
    b.needParts = (!b.plate.element.get() || (!pin && !b.pill.element.get()))
                      ? std::min(4, b.needParts + 1) : 0;
    HIGHCONTRASTW contrast{sizeof(contrast)};
    if ((!active && !over && !pin && state != L"InactiveRunningIndicator") ||
        interaction.starts_with(L"RequestingAttention") ||
        !SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) ||
        (contrast.dwFlags & HCF_HIGHCONTRASTON)) {
        // Preserve attention/progress effects, accessibility and unknown states.
        b.Reset();
        return;
    }
    if (!colors) {
        colors = view::UISettings();
    }
    bool dark = panel.ActualTheme() == wux::ElementTheme::Dark;
    bool pressed = interaction.ends_with(L"Pressed");
    bool hover = over || interaction.ends_with(L"PointerOver") || pressed;
    if (pin) {
        b.ResetLine();
    } else if (b.pill.element.get()) {
        auto color = colors.GetColorValue(dark ? view::UIColorType::AccentLight2
                                               : view::UIColorType::AccentDark1);
        b.DrawLine(panel, color, active || hover ? 0.f : 4.f,
                   animate && colors.AnimationsEnabled());
    }
    if (b.plate.element.get() && !interaction.empty()) {
        // A transparent idle brush keeps the entire panel a usable hit target.
        Color tint{};
        if (active) {
            tint = colors.GetColorValue(view::UIColorType::Accent);
            tint.A = pressed ? 78 : hover ? 137 : 110;
            if (!dark) {
                tint.A = static_cast<uint8_t>(tint.A * 2 / 3);
            }
        } else if (hover) {
            tint = dark ? Color{32, 255, 255, 255} : Color{24, 0, 0, 0};
            if (pressed) {
                tint.A += 16;
            }
        }
        b.DrawBackground(panel, tint);
    } else {
        b.ResetBackground();
    }
}

void Update(InstanceHandle handle, bool animate = false) noexcept {
    if (g_unloading) {
        return;
    }
    TrackingPass pass;
    auto it = buttons.find(handle);
    if (it == buttons.end() || it->second->busy) {
        return;
    }
    auto b = it->second;
    b->busy = true;
    try {
        Paint(*b, animate);
    } catch (...) {
        b->Reset();
        Wh_Log(L"App indicator paint error %08X", winrt::to_hresult());
    }
    b->busy = false;
}

// ItemsRepeater can reuse a visible app panel after the slot briefly
// moved out of range. The panel itself can still report IsLoaded=false
// even after its button and running indicator are loaded in the same tree.
bool CanBind(Button& b, wuxc::Panel const& panel) {
    if (panel.IsLoaded()) return true;
    auto host = b.button.get();
    if (!host || !host.IsLoaded() || panel.ActualWidth() <= 0 ||
        panel.ActualHeight() <= 0 || panel.Visibility() != wux::Visibility::Visible ||
        wuxm::VisualTreeHelper::GetParent(panel) != host) return false;
    auto root = host.XamlRoot();
    if (!root || panel.XamlRoot() != root) return false;
    DiscoverParts(b, panel);
    auto pill = b.pill.element.get();
    return pill && pill.IsLoaded() && pill.XamlRoot() == root &&
           wuxm::VisualTreeHelper::GetParent(pill) == panel;
}

void Bind(InstanceHandle handle) noexcept {
    auto it = buttons.find(handle);
    if (it == buttons.end() || g_unloading) {
        return;
    }
    auto b = it->second;
    try {
        auto panel = b->panel.get();
        if (!panel || !g_settings.classicButtons || !CanBind(*b, panel)) {
            b->Reset();
            return;
        }
        // Only inspect an app's IconPanel. Enumerating visual state groups on
        // some similarly named Search templates crashes inside the shell.
        auto callback = [handle](wf::IInspectable const&,
                                 wux::VisualStateChangedEventArgs const&) {
            Update(handle, true);
        };
        for (auto const& group : wux::VisualStateManager::GetVisualStateGroups(panel)) {
            if (!group) {
                continue;
            }
            if (group.Name() == L"RunningIndicatorStates" && group != b->running.get()) {
                b->runningChanged = group.CurrentStateChanged(winrt::auto_revoke, callback);
                b->running = winrt::make_weak(group);
            } else if (group.Name() == L"CommonStates" && group != b->common.get()) {
                b->commonChanged = group.CurrentStateChanged(winrt::auto_revoke, callback);
                b->common = winrt::make_weak(group);
            }
        }
        Update(handle);
    } catch (...) {
        b->Reset();
        Wh_Log(L"App indicator state error %08X", winrt::to_hresult());
    }
}

// Reconcile against live ItemsRepeater children. An Add notification can
// precede parenting, and a parked button can return with a new template
// without another Add for the same node.
void DiscoverParts(Button& b, wuxc::Panel const& panel) {
    for (int i = 0; i < wuxm::VisualTreeHelper::GetChildrenCount(panel); ++i) {
        auto e = wuxm::VisualTreeHelper::GetChild(panel, i).try_as<Element>();
        if (!e) continue;
        auto name = e.Name();
        if (name == L"RunningIndicator" && b.pill.element.get() != e) {
            b.ResetLine();
            b.pill.element = winrt::make_weak(e);
        } else if (name == L"BackgroundElement" && b.plate.element.get() != e) {
            auto border = e.try_as<wuxc::Border>();
            if (border && !border.Child()) {
                b.ResetBackground();
                b.plate.element = winrt::make_weak(e);
            }
        }
    }
}

void ForgetList(InstanceHandle owner) noexcept {
    for (auto it = buttons.begin(); it != buttons.end();) {
        if (it->second->owner == owner) {
            auto old = buttons.extract(it++);
            old.mapped()->Disconnect();
        } else {
            ++it;
        }
    }
}

void SyncOne(InstanceHandle owner, Element const& host, uint64_t pass) {
    auto key = reinterpret_cast<uintptr_t>(winrt::get_abi(host));
    auto it = buttons.find(key);
    if (it != buttons.end()) {
        auto b = it->second;
        auto panel = b->panel.get();
        if (panel && b->button.get() == host &&
            wuxm::VisualTreeHelper::GetParent(panel) == host) {
            b->lastPass = pass;
            if (b->busy) return;
            if (!b->running.get() || !b->common.get()) {
                Bind(key);
            } else if (b->needParts > 0 && b->needParts < 4) {
                Update(key);
            }
            return;
        }
        buttons.erase(it);
        b->Disconnect();
    }
    if (ClassNameOf(host) != L"Taskbar.TaskListButton" ||
        !wuxm::VisualTreeHelper::GetChildrenCount(host)) return;
    auto panel = wuxm::VisualTreeHelper::GetChild(host, 0).try_as<wuxc::Panel>();
    if (!panel || panel.Name() != L"IconPanel") return;
    auto type = ClassNameOf(panel);
    if (type != L"Windows.UI.Xaml.Controls.Grid" &&
        type != L"Taskbar.TaskListLabeledButtonPanel" &&
        type != L"Taskbar.TaskListButtonPanel") return;
    auto b = std::make_shared<Button>();
    b->button = winrt::make_weak(host);
    b->panel = winrt::make_weak(panel);
    b->owner = owner;
    b->lastPass = pass;
    b->loaded = panel.Loaded(winrt::auto_revoke,
        [key](auto&&, auto&&) { Bind(key); });
    b->themeChanged = panel.ActualThemeChanged(winrt::auto_revoke,
        [key](auto&&, auto&&) { Update(key); });
    buttons.emplace(key, b);
    Bind(key);
}

template<typename Items>
void Sync(InstanceHandle owner, Items const& live) noexcept {
    if (g_unloading || !g_settings.classicButtons) {
        ForgetList(owner);
        return;
    }
    static thread_local uint64_t generation;
    uint64_t pass = ++generation;
    for (auto const& item : live) {
        try { SyncOne(owner, item.item, pass); } catch (...) {}
    }
    for (auto it = buttons.begin(); it != buttons.end();) {
        if (it->second->owner == owner && it->second->lastPass != pass) {
            auto old = buttons.extract(it++);
            old.mapped()->Disconnect();
        } else {
            ++it;
        }
    }
}

void Refresh() {
    for (auto const& [handle, _] : buttons) {
        Bind(handle);
    }
}

void Restore() noexcept {
    auto old = std::exchange(buttons, {});
    for (auto const& [_, b] : old) {
        b->Disconnect();
    }
    colors = nullptr;
}
}  // namespace Indicators

// Saves the local value the first time the mod is about to change a property,
// so that the exact original can be put back on unload. A property that holds a
// binding is never touched.
bool SaveOnce(TrackedElement& entry,
              wux::FrameworkElement const& element,
              wux::DependencyProperty const& property) {
    if (entry.dead) return false;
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

// Free space kept between the last button of a row and the notification area.
constexpr double kTrayGap = 8;

// A tall taskbar gives the notification area the full frame height.
// The notification layout controls how many rows the icons actually use.
bool TrayFullHeightOn() {
    return !g_unloading && g_effectiveRows > 1 &&
           TargetFrameHeight() != kDefaultFrameHeight;
}

bool IsShellBar(HWND hwnd);
void StartBarWindows();
void WithdrawBarWindows(HWND bar);
namespace Taskbars {
bool Ready(wux::FrameworkElement const& element) noexcept;
}

void ApplyHeight(TrackedElement& entry) {
    auto element = entry.element.get();
    if (entry.dead || !Taskbars::Ready(element)) {
        return;
    }

    double target = TargetFrameHeight();
    auto heightProperty = wux::FrameworkElement::HeightProperty();
    auto maxHeightProperty = wux::FrameworkElement::MaxHeightProperty();

    if (entry.kind == ElementKind::Frame && !g_unloading &&
        SaveOnce(entry, element, wux::FrameworkElement::VerticalAlignmentProperty()) &&
        element.VerticalAlignment() != wux::VerticalAlignment::Top) {
        // Centering within the previous taller HWND briefly clips every
        // button, especially when the last extra row is removed.
        element.VerticalAlignment(wux::VerticalAlignment::Top);
    }

    if ((entry.kind != ElementKind::Frame && !IsResizeActive()) ||
        g_unloading || (entry.trayParent && !TrayFullHeightOn())) {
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
    if (entry.dead || !Taskbars::Ready(element)) {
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

RowTransform* FindRowTransform(RowLayout& layout, wux::UIElement const& element) {
    auto it = layout.transforms.find(winrt::get_abi(element));
    if (it == layout.transforms.end()) {
        return nullptr;
    }
    if (!it->second.element.get()) {
        layout.transforms.erase(it);
        return nullptr;
    }
    return &it->second;
}

RowTransform* AddRowItem(RowLayout& layout, wux::UIElement const& element) {
    if (auto item = FindRowTransform(layout, element)) {
        return item;
    }
    auto& item = layout.transforms[winrt::get_abi(element)];
    item.element = winrt::make_weak(element);
    return &item;
}

void RestoreMotion(RowTransform& item, wux::UIElement const&) noexcept {
    if (item.installedAt) {
        try {
            if (auto target = item.fadeTarget.get()) {
                auto v = wux::Hosting::ElementCompositionPreview::GetElementVisual(target);
                v.StopAnimation(L"Opacity");
                v.Opacity(1);
            }
        } catch (...) {}
        item.fadeTarget = {};
        item.installedAt = 0;
    }
}

void PrepareMotion(RowLayout& layout, wux::FrameworkElement const& button,
                   double nativeX, double dx, double dy) try {
    auto item = FindRowTransform(layout, button);
    if (!item) {
        return;
    }
    double oldY = item->transform ? item->transform.Y() : 0;
    const bool wraps = std::isfinite(item->nativeX) && std::abs(oldY - dy) > 0.5;
    const bool moved = std::abs(item->nativeX - nativeX) > 0.5;
    const double previousX = item->nativeX;
    const double previousDelta = item->transform ? item->transform.X() : 0;
    item->nativeX = nativeX;
    // An earlier row changing width can shift every native slot on this
    // row without moving any of the final buttons. Cancel only that
    // spurious movement, keeping the shell's own motions elsewhere.
    if (moved && !wraps &&
        std::abs(previousX + previousDelta - nativeX - dx) <= 1.0) {
        auto v = wux::Hosting::ElementCompositionPreview::GetElementVisual(button);
        auto saved = v.ImplicitAnimations();
        v.ImplicitAnimations(nullptr);
        try {
            v.StopAnimation(L"Offset");
            v.Offset(button.ActualOffset());
        } catch (...) {
            v.ImplicitAnimations(saved);
            throw;
        }
        v.ImplicitAnimations(saved);
    }
    // A second close can redirect a crossing button while it is still
    // over the tray. Keep following it until it reaches the latest slot.
    if (item->installedAt && GetTickCount64() - item->installedAt > 1300) {
        RestoreMotion(*item, button);
    }
    if (!wraps && !(moved && item->installedAt)) {
        return;
    }
    if (!wuxm::VisualTreeHelper::GetChildrenCount(button)) return;
    auto panel = wuxm::VisualTreeHelper::GetChild(button, 0)
                     .try_as<wux::FrameworkElement>();
    if (!panel || panel.Name() != L"IconPanel" || panel.Opacity() != 1) return;
    auto shell = wux::Hosting::ElementCompositionPreview::GetElementVisual(button);
    auto layer = wux::Hosting::ElementCompositionPreview::GetElementVisual(panel);
    auto fade = layer.Compositor().CreateExpressionAnimation(
        L"1 - Clamp(Abs(b.Offset.X - t) / 8, 0, 1)");
    fade.SetReferenceParameter(L"b", shell);
    fade.SetScalarParameter(L"t", button.ActualOffset().x);
    layer.StartAnimation(L"Opacity", fade);
    item->fadeTarget = winrt::make_weak(panel.as<wux::UIElement>());
    item->installedAt = GetTickCount64();
} catch (...) {
    Wh_Log(L"Could not adjust task button motion %08X", winrt::to_hresult());
}

bool HasLocalValue(wux::DependencyObject const& element,
                   wux::DependencyProperty const& property) {
    auto local = element.ReadLocalValue(property);
    return local && local != wux::DependencyProperty::UnsetValue();
}

using RowGeometry::SameThickness;

void PutBackLocalValue(wux::DependencyObject const& element,
                       wux::DependencyProperty const& property,
                       wf::IInspectable const& saved) {
    if (!saved || saved == wux::DependencyProperty::UnsetValue()) {
        element.ClearValue(property);
    } else {
        element.SetValue(property, saved);
    }
}

void SetRowOffset(RowLayout& layout, wux::UIElement const& element, double dx, double dy) {
    RowTransform* item = FindRowTransform(layout, element);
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
        item = AddRowItem(layout, element);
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
void SetOneRowHeight(RowLayout& layout, wux::FrameworkElement const& element, double rowHeight) {
    RowTransform* item = FindRowTransform(layout, element);
    if (!item || !item->heightSet) {
        auto height =
            element.ReadLocalValue(wux::FrameworkElement::HeightProperty());
        auto alignment = element.ReadLocalValue(
            wux::FrameworkElement::VerticalAlignmentProperty());
        // A bound value is Windows' own and stays as it is.
        if (IsBinding(height) || IsBinding(alignment)) {
            return;
        }
        item = AddRowItem(layout, element);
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

void ClearOneRowHeight(RowLayout& layout, wux::FrameworkElement const& element) {
    RowTransform* item = FindRowTransform(layout, element);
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

void ClearRowTransforms(RowLayout& layout) {
    auto old = std::exchange(layout.transforms, {});
    for (auto& [key, item] : old) {
        try {
            auto element = item.element.get();
            if (!element) {
                continue;
            }
            RestoreMotion(item, element);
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
}

void UndoRows(TrackedElement& entry) {
    ClearRowTransforms(*entry.layout);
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

// Only reserve known launchers. Never infer Search from the position of
// the first app, since Search and Task View may both be hidden.
bool IsCenteredLauncher(wux::FrameworkElement const& item) try {
    auto id = wux::Automation::AutomationProperties::GetAutomationId(item);
    if (id == L"StartButton" || id == L"TaskViewButton" || id == L"SearchButton") {
        return true;
    }
    std::wstring cls = ClassNameOf(item);
    if (cls == L"Taskbar.TaskbarExtensionElement") {
        auto extension = item.try_as<wuxc::ContentControl>();
        if (extension && extension.Content()) {
            cls = ClassNameOf(extension.Content());
        } else {
            auto node = item;
            for (unsigned i = 0; i < 2 && node &&
                 wuxm::VisualTreeHelper::GetChildrenCount(node); i++) {
                node = wuxm::VisualTreeHelper::GetChild(node, 0)
                           .try_as<wux::FrameworkElement>();
                if (node) cls = ClassNameOf(node);
            }
        }
    }
    return cls == L"SearchUx.SearchUI.SearchButtonControl" ||
           cls == L"SearchUx.SearchUI.SearchBoxButton" ||
           cls == L"SearchUx.SearchUI.SearchIconButton" ||
           cls == L"SearchUx.SearchUI.SearchPillButton" ||
           cls == L"Taskbar.SearchBoxButton" ||
           cls == L"Taskbar.SearchBoxLaunchListButton";
} catch (...) {
    return false;
}

// The Widgets (weather) button is an item of the button list too.
bool IsWidgetsButton(wux::FrameworkElement const& element) {
    return ClassNameOf(element) == L"Taskbar.AugmentedEntryPointButton";
}

// Match an actual taskbar frame, its WinUI repeater, and its native XAML
// island. Diagnostics can report the source before it has content. Keep
// weak references only. The Content identity match is also used by
// TranslucentTB ExplorerTAP. A thread id alone cannot identify a display.
namespace Taskbars {
using Source = wux::Hosting::DesktopWindowXamlSource;
using List = winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater;
using Element = wux::FrameworkElement;
using Timer = winrt::Windows::System::DispatcherQueueTimer;

struct Surface {
    InstanceHandle list{};
    winrt::weak_ref<wux::UIElement> content;
    HWND window{};
    HWND bridge{};
    ULONGLONG retireAt{};
};

thread_local std::map<InstanceHandle, winrt::weak_ref<Source>> sources;
thread_local std::map<InstanceHandle, Surface> frames;
thread_local Timer timer{nullptr};
thread_local winrt::event_token tick;
thread_local ULONGLONG due;
std::mutex windowsMutex;
std::map<HWND, HWND> windows;

bool Ready(HWND bar) {
    if (!bar || g_unloading) return false;
    HWND bridge{};
    {
        std::lock_guard guard(windowsMutex);
        auto it = windows.find(bar);
        if (it == windows.end()) return false;
        bridge = it->second;
    }
    return GetAncestor(bridge, GA_ROOT) == bar && IsShellBar(bar);
}

bool Ready(Element const& element) noexcept try {
    if (!element || frames.empty() || g_unloading) return false;
    auto root = element.XamlRoot();
    auto content = root ? root.Content() : nullptr;
    if (!content) return false;
    for (auto const& [_, frame] : frames) {
        if (!frame.retireAt && frame.content.get() == content) return true;
    }
    return false;
} catch (...) {
    return false;
}

void Check();
void Later(ULONGLONG delay = 1) noexcept try {
    if (g_unloading) return;
    auto when = GetTickCount64() + delay;
    if (due && due <= when) return;
    if (!timer) {
        auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
        if (!queue) return;
        timer = queue.CreateTimer();
        timer.IsRepeating(false);
        tick = timer.Tick([](Timer const&, wf::IInspectable const&) {
            due = 0;
            if (g_unloading) return;
            TrackingPass pass;
            try { Check(); }
            catch (...) { Wh_Log(L"Taskbar verification failed %08X", winrt::to_hresult()); }
        });
    }
    timer.Interval(std::chrono::milliseconds(std::max<ULONGLONG>(delay, 1)));
    timer.Start();
    due = when;
} catch (...) {
    due = 0;
}

void Observe(InstanceHandle handle, wf::IInspectable const& object) {
    if (auto source = object.try_as<Source>()) {
        std::erase_if(sources, [](auto const& kv) { return !kv.second.get(); });
        sources[handle] = winrt::make_weak(source);
        bool pending = false;
        for (auto& entry : g_tracked) {
            if (entry.dead || !entry.layout || entry.layout->verified) continue;
            entry.layout->nextProbe = 0;
            entry.layout->probes = 0;
            pending = true;
        }
        if (pending) Later();
    }
}

void Forget(TrackedElement const& entry) {
    if (g_unloading) return;
    for (auto& [handle, frame] : frames) {
        if ((entry.kind == ElementKind::Repeater && frame.list == entry.handle) ||
            (entry.kind == ElementKind::Frame && handle == entry.handle)) {
            // A template can be replaced in the same layout pass. Give a
            // replacement time to arrive before shrinking the native bar.
            frame.retireAt = GetTickCount64() + 300;
            Later(300);
        }
    }
}

HWND FindIsland(wux::UIElement const& content) {
    for (auto const& [_, weak] : sources) try {
        auto source = weak.get();
        if (!source || source.Content() != content) continue;
        auto native = source.try_as<IDesktopWindowXamlSourceNative>();
        HWND hwnd{};
        if (native && SUCCEEDED(native->get_WindowHandle(&hwnd)) &&
            hwnd && GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId() &&
            IsShellBar(GetAncestor(hwnd, GA_ROOT))) return hwnd;
    } catch (...) {}
    return nullptr;
}

// A matching name on a different control is insufficient. Require a
// live, positively sized item with an index belonging to the repeater.
bool KnownChildren(Element const& e, List const& list) {
    bool launcher = false, other = false;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(e);
    for (int i = 0; i < count; ++i) {
        auto child = wuxm::VisualTreeHelper::GetChild(e, i).try_as<Element>();
        if (!child || child.Visibility() != wux::Visibility::Visible ||
            child.ActualWidth() <= 0 || child.ActualHeight() <= 0 ||
            list.GetElementIndex(child) < 0) continue;
        if (ClassNameOf(child) == L"Taskbar.TaskListButton") return true;
        if (IsCenteredLauncher(child)) launcher = true;
        else if (!IsWidgetsButton(child) && !FindTrayFrameInItem(child)) other = true;
    }
    return launcher && !other;
}

bool Recognize(TrackedElement& entry) try {
    auto e = entry.element.get();
    if (!e || e.Name() != L"TaskbarFrameRepeater") return false;
    auto list = e.try_as<List>();
    auto frame = FindFrameAncestor(e);
    auto owner = frame ? FindTrackedByElement(frame) : nullptr;
    if (!owner || owner->kind != ElementKind::Frame || !list ||
        !KnownChildren(e, list)) return false;
    auto root = frame.XamlRoot();
    auto content = root ? root.Content() : nullptr;
    if (!content || e.XamlRoot() != root) return false;
    HWND bridge = FindIsland(content);
    HWND bar = bridge ? GetAncestor(bridge, GA_ROOT) : nullptr;
    if (!bar || !IsShellBar(bar) || owner->dead || entry.dead || g_unloading) {
        return false;
    }
    auto it = frames.find(owner->handle);
    if (it != frames.end() && !it->second.retireAt &&
        it->second.list != entry.handle) return false;
    frames[owner->handle] = {entry.handle, winrt::make_weak(content), bar, bridge};
    {
        std::lock_guard guard(windowsMutex);
        windows[bar] = bridge;
    }
    entry.layout->verified = true;
    entry.layout->firstPaintUntil = GetTickCount64() + 800;
    Wh_Log(L"Recognized native taskbar %p, bridge %p", bar, bridge);
    return true;
} catch (...) {
    return false;
}

void Stop() noexcept {
    if (timer) {
        try {
            timer.Stop();
            timer.Tick(tick);
        } catch (...) { g_detachUncertain = true; }
        timer = nullptr;
        tick = {};
    }
    due = 0;
    frames.clear();
    sources.clear();
}
} // namespace Taskbars

// Keep Search's real toggle button, accessible name, hover, keyboard
// activation, advanced search highlights and input process. On the wide
// variant only, let the native button fill the column with square corners.
namespace SearchFace {
using Element = wux::FrameworkElement;
using Border = wuxc::Border;
using Text = wuxc::TextBlock;
using Tree = wuxm::VisualTreeHelper;

// The two processes exchange only geometry. Never proxy keyboard input,
// move focus or read the user's query. A missing anchor means native Search.
constexpr WCHAR kAnchor[] = L"Andkon.Search.Column.1";
constexpr WCHAR kPage[] = L"Andkon.Search.Page.1";
constexpr UINT_PTR kAttached = 1, kEditing = 2;
constexpr int kCompact = 1 << 16;
constexpr int kSlot = 224, kBox = 220;

UINT RefreshMessage() {
    static const auto msg = RegisterWindowMessage(L"Andkon.Search.Realign.1");
    return msg;
}

bool WantsBox() {
    DWORD mode = 0, bytes = sizeof(mode);
    return RegGetValueW(HKEY_CURRENT_USER,
               L"Software\\Microsoft\\Windows\\CurrentVersion\\Search",
               L"SearchboxTaskbarMode", RRF_RT_REG_DWORD, nullptr, &mode, &bytes) ==
               ERROR_SUCCESS && mode == 2;
}

void NotifyEditor() {
    auto panel = GetForegroundWindow();
    if (panel && GetProp(panel, kPage) && RefreshMessage())
        PostMessage(panel, RefreshMessage(), 0, 0);
}

// Reserve real space on the extension itself. The shell still counts
// this width for overflow. The reservation outlives template switches
// and the temporary removal of multi-row transforms on the way to one row.
struct Column {
    winrt::weak_ref<Element> launcher;
    wf::IInspectable original{nullptr};
    HWND bar{};
    HANDLE anchor{};
    int height{};
    wux::XamlRoot::Changed_revoker scaleChanged;
    ULONGLONG measureDue = 0;

    ~Column() {
        scaleChanged.revoke();
        if (bar && anchor && GetProp(bar, kAnchor) == anchor) {
            RemoveProp(bar, kAnchor);
            NotifyEditor();
        }
        try {
            if (auto e = launcher.get(); e && e.MinWidth() == kSlot &&
                !IsBinding(e.ReadLocalValue(Element::MinWidthProperty())))
                PutBackLocalValue(e, Element::MinWidthProperty(), original);
        } catch (...) {}
    }

    void Publish(float slotX, bool compact) {
        RECT bounds{};
        if (!bar || !GetWindowRect(bar, &bounds)) return;
        const UINT dpi = GetDpiForWindow(bar);
        if (!dpi) return;
        const int x = static_cast<int>(std::round(slotX * dpi / 96.0)) + MulDiv(2, dpi, 96);
        auto next = reinterpret_cast<HANDLE>(static_cast<INT_PTR>(x | (compact ? kCompact : 0)));
        const int h = bounds.bottom - bounds.top;
        if (anchor == next && height == h) return;
        if (anchor != next && !SetProp(bar, kAnchor, next)) return;
        height = h;
        anchor = next;
        NotifyEditor();
    }
};

bool Reserve(RowLayout& layout, Element const& e, HWND bar) {
    auto& saved = layout.searchColumn;
    if (saved && saved->launcher.get() == e && saved->bar == bar)
        return e.MinWidth() == kSlot;
    saved.reset();
    auto value = e.ReadLocalValue(Element::MinWidthProperty());
    if (!bar || IsBinding(value) || e.MinWidth() > kSlot || e.MaxWidth() < kSlot)
        return false;
    auto column = std::make_shared<Column>();
    column->launcher = winrt::make_weak(e);
    column->bar = bar;
    column->original = value;
    // On a scale decrease the launcher may keep the old rounded inset
    // until the first click. Request a fresh measure after XAML switches
    // scale, on this taskbar's thread, without polling the monitor.
    if (auto root = e.XamlRoot()) {
        column->scaleChanged = root.Changed(winrt::auto_revoke,
            [weak = std::weak_ptr(column), scale = root.RasterizationScale()]
            (wux::XamlRoot const& changed, auto&&) mutable noexcept {
                if (g_unloading) return;
                TrackingPass pass;
                try {
                    auto current = changed.RasterizationScale();
                    if (std::exchange(scale, current) == current) return;
                    if (auto c = weak.lock()) {
                        c->measureDue = GetTickCount64() + 60;
                        Taskbars::Later(60);
                    }
                } catch (...) {}
            });
    }
    e.MinWidth(kSlot);
    layout.leftOverMargin = 0;
    saved = std::move(column);
    return true;
}

// Windows can switch back to its wide Search template as soon as the
// tray wraps, even if the list hasn't widened. Keep the old allocation
// while a compact query is active. The tray contents can still reflow.
struct TrayHold {
    winrt::weak_ref<Element> tray;
    wf::IInspectable saved{nullptr};
    double width = 0;
    double right = 0;

    void Keep(Element const& e) {
        if (!e || tray.get() == e) return;
        Restore();
        auto prop = Element::MinWidthProperty();
        const double current = e.ActualWidth();
        if (!(current > e.MinWidth()) || current > e.MaxWidth()) return;
        saved = e.ReadLocalValue(prop);
        if (IsBinding(saved)) return;
        tray = winrt::make_weak(e);
        width = current;
        e.MinWidth(current);
    }

    void Restore() noexcept {
        try {
            auto prop = Element::MinWidthProperty();
            if (auto e = tray.get(); e && std::abs(e.MinWidth() - width) < 0.01 &&
                !IsBinding(e.ReadLocalValue(prop)))
                PutBackLocalValue(e, prop, saved);
        } catch (...) {}
        tray = {};
        saved = nullptr;
    }

    ~TrayHold() { Restore(); }
};

// The leftmost Start button extends to the edge. Its inner panel normally
// reserves 12 DIP on the left and 2 on the right. Center the plate and
// glyph in the space before Search, including the box's 2 DIP gutter.
// Keeping the sum fixed preserves the edge hit target and app positions.
struct StartInset {
    winrt::weak_ref<wuxc::Grid> target;
    wf::IInspectable original{nullptr};
    wux::Thickness applied{};

    ~StartInset() {
        try {
            if (auto panel = target.get(); panel && SameThickness(panel.Padding(), applied))
                PutBackLocalValue(panel, wuxc::Grid::PaddingProperty(), original);
        } catch (...) {}
    }
};

void CenterStart(RowLayout& layout, Element const& start, bool besideBox) try {
    auto& saved = layout.startInset;
    if (g_unloading || !start || !g_settings.classicButtons ||
        start.FlowDirection() != wux::FlowDirection::LeftToRight ||
        Tree::GetChildrenCount(start) != 1 ||
        wux::Automation::AutomationProperties::GetAutomationId(start) != L"StartButton") {
        saved.reset();
        return;
    }
    auto grid = Tree::GetChild(start, 0).try_as<wuxc::Grid>();
    if (!grid || grid.Name() != L"ExperienceToggleButtonRootPanel") {
        saved.reset();
        return;
    }
    auto pad = grid.Padding();
    const double left = besideBox ? 8 : 7;
    if (saved && saved->target.get() == grid &&
        SameThickness(pad, saved->applied) && pad.Left == left) return;
    saved.reset();
    pad = grid.Padding();
    if (pad.Left != 12 || pad.Right != 2) return;
    auto value = grid.ReadLocalValue(wuxc::Grid::PaddingProperty());
    if (IsBinding(value)) return;
    auto inset = std::make_shared<StartInset>();
    inset->target = winrt::make_weak(grid);
    inset->original = value;
    pad.Left = left;
    pad.Right = 14 - left;
    inset->applied = pad;
    saved = inset;
    grid.Padding(pad);
} catch (...) {
    layout.startInset.reset();
}

struct Face {
    wux::ElementTheme theme{};
    winrt::weak_ref<Element> launcher;
    winrt::weak_ref<Border> background;
    winrt::weak_ref<Text> prompt;
    wuxm::Animation::Storyboard style{nullptr};
    winrt::weak_ref<wuxc::Grid> surface;
    wuxm::LinearGradientBrush paint{nullptr};
    winrt::Windows::UI::ViewManagement::UISettings palette;
    winrt::Windows::UI::Color fill{};
    wf::IInspectable savedFill{nullptr};
    wf::IInspectable savedMargin{nullptr};
    wux::Thickness inset{};
    bool extended = false, english = false;
    wf::IInspectable savedText{nullptr};
    wux::CornerRadius originalRadius{};
    ULONGLONG appliedAt = 0, windowStart = 0;
    int retries = 0;
    ULONGLONG textWindowEnd = 0, textDue = 0;
    int textWrites = 0;
    bool deferred = false;

    // The prompt has no binding on the supported English template.
    // Use the existing label before the frame is drawn. Scheduling a
    // second animation for its text can leave the first frame blank.
    void SetPrompt(Text const& label) {
        if (label.Text() != L"Search") return;
        auto value = label.ReadLocalValue(Text::TextProperty());
        if (value && value != wux::DependencyProperty::UnsetValue()) {
            auto p = value.try_as<wf::IPropertyValue>();
            if (!p || p.Type() != wf::PropertyType::String || p.GetString() != L"Search")
                return;
        }
        // Windows can reset the text and corners at different times.
        // Restore the prompt immediately. Allow only one deferred pass
        // if another writer repeatedly resets it during the same burst.
        const auto now = GetTickCount64();
        if (now >= textWindowEnd) {
            if (now >= textWindowEnd + 1000) deferred = false;
            textWindowEnd = now + 1000;
            textWrites = 0;
        }
        if (textWrites >= 3) {
            if (!deferred) {
                deferred = true;
                textDue = textWindowEnd;
                Taskbars::Later(textDue - now);
            }
            return;
        }
        ++textWrites;
        savedText = value;
        label.Text(L"Type here to search");
        english = true;
    }

    void RestorePrompt() {
        textDue = 0;
        if (!english) return;
        if (auto label = prompt.get()) {
            auto prop = Text::TextProperty();
            auto value = label.ReadLocalValue(prop).try_as<wf::IPropertyValue>();
            if (value && value.Type() == wf::PropertyType::String &&
                value.GetString() == L"Type here to search")
                PutBackLocalValue(label, prop, savedText);
        }
        english = false;
        savedText = nullptr;
    }

    // The native editor stays light on a light taskbar. On a dark
    // taskbar it follows the app palette. The launcher brush can be
    // transparent while typing, or a white tint in either app mode.
    winrt::Windows::UI::Color Background() const {
        if (theme == wux::ElementTheme::Light) return {255, 255, 255, 255};
        auto c = palette.GetColorValue(
            winrt::Windows::UI::ViewManagement::UIColorType::Background);
        if (!c.R && !c.G && !c.B) {
            // Match the native dark Search editor.
            c.R = c.G = c.B = 30;
        }
        c.A = 255;
        return c;
    }

    void RefreshPaint() noexcept {
        if (!paint) return;
        try {
            auto color = Background();
            if (color == fill) return;
            auto stops = paint.GradientStops();
            if (stops.Size() != 4) return;
            stops.GetAt(1).Color(color);
            stops.GetAt(2).Color(color);
            fill = color;
        } catch (...) {
            // A transient palette failure can be retried on the next pass.
        }
    }

    // A crowded bar gets the shell's icon template even with 224 DIP
    // reserved. Cover its glyph with a decorative plate on the same
    // button. Its click, tooltip, automation peer and keyboard behavior
    // remain Windows' own.
    winrt::weak_ref<wuxc::Grid> iconPanel;
    wf::IInspectable savedMinWidth{nullptr};
    wuxc::Grid plate{nullptr};
    wuxm::SolidColorBrush paper{nullptr}, ink{nullptr}, symbol{nullptr};
    HWND bar{};
    bool suppressed = false, watching = false;

    // The icon template never hides its prompt when Search opens.
    // During a resize the shell and SearchHost present separate frames,
    // so the moving editor can reveal a second line of text underneath.
    // Only hide the ink. The column and hit target must stay in place.
    void RefreshPrompt() noexcept try {
        if (!ink) return;
        auto host = GetForegroundWindow();
        DWORD cloaked = 0;
        const auto state = host ? reinterpret_cast<UINT_PTR>(GetProp(host, kPage)) : 0;
        watching = state &&
            MonitorFromWindow(host, MONITOR_DEFAULTTONULL) ==
                MonitorFromWindow(bar, MONITOR_DEFAULTTONULL) &&
            SUCCEEDED(DwmGetWindowAttribute(host, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
            !cloaked;
        bool editing = watching && state == kEditing;
        if (suppressed != editing) {
            ink.Opacity(editing ? 0 : 1);
            symbol.Opacity(editing ? 0 : 1);
            suppressed = editing;
        }
        // Dismissal doesn't always cause another taskbar layout.
        if (watching) Taskbars::Later(90);
    } catch (...) {}

    void PaintPlate() {
        auto color = Background();
        if (fill == color) return;
        auto fg = color;
        fg.R = fg.G = fg.B = color.R + color.G + color.B > 384 ? 92 : 218;
        paper.Color(color);
        ink.Color(fg);
        fg.R = fg.G = fg.B = fg.R < 128 ? 32 : 244;
        symbol.Color(fg);
        fill = color;
    }

    void RemovePlate() noexcept {
        wuxc::Grid panel{nullptr};
        try { panel = iconPanel.get(); } catch (...) { return; }
        if (!panel) return;
        try {
            uint32_t index = 0;
            if (plate && panel.Children().IndexOf(plate, index))
                panel.Children().RemoveAt(index);
        } catch (...) {}
        try {
            if (panel.MinWidth() == kSlot &&
                !IsBinding(panel.ReadLocalValue(Element::MinWidthProperty())))
                PutBackLocalValue(panel, Element::MinWidthProperty(), savedMinWidth);
        } catch (...) {}
    }

    ~Face() {
        RemovePlate();
        try {
            auto g = surface.get();
            auto prop = wuxc::Panel::BackgroundProperty();
            if (paint && g && g.ReadLocalValue(prop) == paint)
                PutBackLocalValue(g, prop, savedFill);
        } catch (...) {}
        try {
            RestorePrompt();
        } catch (...) {}
        try {
            if (style) style.Stop();
        } catch (...) {}
        try {
            if (auto b = background.get()) {
                if (extended && SameThickness(b.Margin(), inset))
                    PutBackLocalValue(b, Element::MarginProperty(), savedMargin);
            }
        } catch (...) {}
    }
};

// Follow only the leading Search extension, never arbitrary app buttons.
Element FindPanel(Element current) {
    for (int depth = 0; current && depth <= 6; ++depth) {
        if (current.Name() == L"SearchBoxButtonRootPanel" &&
            ClassNameOf(current) == L"SearchUx.SearchUI.SearchButtonRootGrid") {
            return current;
        }
        auto n = Tree::GetChildrenCount(current);
        if (!n || n > 6) break;
        Element next{nullptr};
        for (int i = 0; i < n; ++i) {
            auto child = Tree::GetChild(current, i).try_as<Element>();
            if (!child || child.Visibility() != wux::Visibility::Visible) continue;
            if (n == 1 || ClassNameOf(child) == L"SearchUx.SearchUI.SearchBoxButton") {
                next = child;
                break;
            }
        }
        current = next;
    }
    return nullptr;
}

bool Use(RowLayout& layout, Element const& e) try {
    if (layout.unsupportedRevision == g_styleRevision &&
        layout.unsupportedSearch.get() == e) return false;
    auto panel = FindPanel(e);
    if (!panel || panel.ActualWidth() < 160) return false;
    auto button = Tree::GetParent(panel).try_as<Element>();
    if (!button || ClassNameOf(button) != L"SearchUx.SearchUI.SearchBoxButton" ||
        wux::Automation::AutomationProperties::GetAutomationId(button) != L"SearchButton")
        return false;
    Border border{nullptr};
    Text label{nullptr};
    for (int i = 0; i < Tree::GetChildrenCount(panel); ++i) {
        auto child = Tree::GetChild(panel, i).try_as<Element>();
        if (!child) continue;
        auto name = child.Name();
        if (name == L"BackgroundElement") border = child.try_as<Border>();
        if (name == L"SearchBoxTextBlock") label = child.try_as<Text>();
    }
    if (!border || !label || border.Visibility() != wux::Visibility::Visible) return false;
    if (auto f = layout.face; f && f->launcher.get() == e &&
        f->background.get() == border && f->prompt.get() == label &&
        f->theme == panel.ActualTheme()) {
        f->RefreshPaint();
        const auto now = GetTickCount64();
        if (panel.ActualWidth() >= 200) f->SetPrompt(label);
        else f->RestorePrompt();
        // Restore only the original resting shape. Other states,
        // including the smaller focus corners, belong to Windows.
        const auto radius = border.CornerRadius();
        const bool restored = radius != wux::CornerRadius{} && radius == f->originalRadius;
        if (restored && now - f->appliedAt >= 30) {
            if (now - f->windowStart > 1000) {
                f->windowStart = now;
                f->retries = 0;
            }
            if (f->retries < 3) {
                ++f->retries;
                f->appliedAt = now;
                f->style.Stop();
                f->style.Begin();
            }
        }
        return true;
    }

    layout.face.reset();
    auto f = std::make_shared<Face>();
    f->theme = panel.ActualTheme();
    f->launcher = winrt::make_weak(e);
    f->background = winrt::make_weak(border);
    f->prompt = winrt::make_weak(label);
    f->savedMargin = border.ReadLocalValue(Element::MarginProperty());
    if (IsBinding(f->savedMargin)) return false;
    auto slot = wuxc::Primitives::LayoutInformation::GetLayoutSlot(border);
    auto margins = border.Margin();
    // The native template reserves eight DIPs above and below the box.
    // Don't assume the inset is the same on a new template.
    double inset = slot.Y;
    if (slot.Height <= 0 || inset < 0 || inset > 12 ||
        std::abs(panel.ActualHeight() - slot.Height - inset * 2) > 1.5) return false;
    // Keep the template's live binding. A single discrete key frame
    // overrides just the rendered value until Stop restores the base.
    using namespace wuxm::Animation;
    f->style = Storyboard{};
    ObjectAnimationUsingKeyFrames animation;
    animation.EnableDependentAnimation(true);
    DiscreteObjectKeyFrame frame;
    frame.KeyTime(KeyTime{});
    frame.Value(winrt::box_value(wux::CornerRadius{}));
    animation.KeyFrames().Append(frame);
    Storyboard::SetTarget(animation, border);
    Storyboard::SetTargetProperty(animation, L"CornerRadius");
    f->style.Children().Append(animation);
    // Translate only the default English prompt and leave its accessible
    // name, the shell's localized strings and narrower layouts alone.
    if (panel.ActualWidth() >= 200) f->SetPrompt(label);
    f->originalRadius = border.CornerRadius();
    f->windowStart = f->appliedAt = GetTickCount64();
    f->style.Begin();
    if (inset > 0) {
        f->inset = {margins.Left, margins.Top - inset,
                    margins.Right, margins.Bottom - inset};
        border.Margin(f->inset);
        f->extended = true;
    }
    // Explorer hides the button while the Search window is open. Keep
    // the column painted on its empty parent across the compositor handoff.
    // Hard stops preserve the taskbar gutter and the native input bounds.
    auto grid = Tree::GetParent(button).try_as<wuxc::Grid>();
    auto brush = border.Background().try_as<wuxm::SolidColorBrush>();
    if (brush && grid && !grid.Background() && Tree::GetChildrenCount(grid) == 1 &&
        grid.ActualWidth() >= panel.ActualWidth()) {
        f->savedFill = grid.ReadLocalValue(wuxc::Panel::BackgroundProperty());
        const double width = grid.ActualWidth();
        const double left = panel.ActualOffset().x / width;
        const double right = left + panel.ActualWidth() / width;
        if (!IsBinding(f->savedFill) && left >= 0 && left <= 0.05 &&
            right >= 0.95 && right <= 1) {
            auto color = f->fill = f->Background();
            auto clear = color;
            clear.A = 0;
            wuxm::LinearGradientBrush background;
            background.StartPoint({0, 0});
            background.EndPoint({1, 0});
            for (auto [offset, shade] : {std::pair{left, clear}, std::pair{left, color},
                                        std::pair{right, color}, std::pair{right, clear}}) {
                wuxm::GradientStop stop;
                stop.Color(shade);
                stop.Offset(offset);
                background.GradientStops().Append(stop);
            }
            f->surface = winrt::make_weak(grid);
            f->paint = background;
            grid.Background(background);
        }
    }
    layout.face = f;
    return true;
} catch (...) {
    // Never repeat a failing storyboard on every LayoutUpdated. Allow
    // another attempt only with a different launcher or new settings.
    try {
        layout.unsupportedSearch = winrt::make_weak(e);
        layout.unsupportedRevision = g_styleRevision;
    } catch (...) {}
    return false;
}

bool UseIcon(RowLayout& layout, Element const& e, wuxc::Grid const& panel,
             Element const& button) try {
    if (auto f = layout.face; f && f->plate && f->launcher.get() == e &&
        f->iconPanel.get() == panel && f->theme == panel.ActualTheme()) {
        f->PaintPlate();
        f->RefreshPrompt();
        return true;
    }
    layout.face.reset();
    if (!panel || panel.Children().Size() != 1 ||
        panel.MaxWidth() < kSlot || panel.MinWidth() >= kSlot) return false;
    auto saved = panel.ReadLocalValue(Element::MinWidthProperty());
    if (IsBinding(saved)) return false;
    auto name = wux::Automation::AutomationProperties::GetName(button);
    if (name.empty()) name = wux::Automation::AutomationProperties::GetName(e);
    auto f = std::make_shared<Face>();
    f->launcher = winrt::make_weak(e);
    f->theme = panel.ActualTheme();
    f->paper = wuxm::SolidColorBrush{};
    f->ink = wuxm::SolidColorBrush{};
    f->symbol = wuxm::SolidColorBrush{};
    f->bar = layout.searchColumn->bar;
    f->PaintPlate();
    f->RefreshPrompt();
    f->plate = wuxc::Grid{};
    auto plate = f->plate;
    auto pad = panel.Padding();
    plate.Margin({pad.Left - 2, -pad.Top, pad.Right - 2, -pad.Bottom});
    plate.Background(f->paper);
    plate.IsHitTestVisible(false);
    auto decorate = [](Element const& item) {
        wux::Automation::AutomationProperties::SetAccessibilityView(
            item, wux::Automation::Peers::AccessibilityView::Raw);
        item.HorizontalAlignment(wux::HorizontalAlignment::Left);
        item.VerticalAlignment(wux::VerticalAlignment::Center);
    };
    decorate(plate);
    plate.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    plate.VerticalAlignment(wux::VerticalAlignment::Stretch);
    wuxc::FontIcon glyph;
    glyph.Glyph(L"\xE721");
    glyph.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    glyph.FontSize(16);
    glyph.Foreground(f->symbol);
    glyph.Margin({11, 0, 0, 0});
    decorate(glyph);
    plate.Children().Append(glyph);
    Text prompt;
    prompt.Text(name.empty() || name == L"Search" ? L"Type here to search" : name);
    prompt.FontFamily(wuxm::FontFamily(L"Segoe UI"));
    prompt.FontWeight({400});
    prompt.FontSize(14);
    prompt.Foreground(f->ink);
    prompt.Margin({37, 0, 8, 0});
    prompt.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    decorate(prompt);
    plate.Children().Append(prompt);
    f->iconPanel = winrt::make_weak(panel);
    f->savedMinWidth = saved;
    panel.MinWidth(kSlot);
    panel.Children().Append(plate);
    layout.face = std::move(f);
    return true;
} catch (...) {
    layout.unsupportedSearch = winrt::make_weak(e);
    layout.unsupportedRevision = g_styleRevision;
    return false;
}

HWND Owner(InstanceHandle list) {
    for (auto const& [_, frame] : Taskbars::frames)
        if (frame.list == list && !frame.retireAt) return frame.window;
    return nullptr;
}

// Only widen an actual Search launcher when the user's Windows setting
// asks for a box and there is room for the remaining launchers and apps.
// The supported anchor is measured from the screen edge in left alignment.
bool KeepBox(TrackedElement& entry, Element const& e, wf::Rect slot, double room) {
    auto& layout = *entry.layout;
    if (!g_settings.fitSearch || slot.X < 1 || slot.X > 100 ||
        room < slot.X + kSlot + 3 * g_settings.rowHeight ||
        e.FlowDirection() != wux::FlowDirection::LeftToRight ||
        ClassNameOf(e) != L"Taskbar.TaskbarExtensionElement" ||
        (layout.unsupportedRevision == g_styleRevision &&
         layout.unsupportedSearch.get() == e)) return false;
    auto panel = FindPanel(e);
    if (!panel) return false;
    auto button = Tree::GetParent(panel).try_as<Element>();
    if (!button || wux::Automation::AutomationProperties::GetAutomationId(button) !=
                        L"SearchButton") return false;
    const auto kind = ClassNameOf(button);
    const bool compact = kind == L"SearchUx.SearchUI.SearchIconButton";
    if (!compact && kind != L"SearchUx.SearchUI.SearchBoxButton") return false;
    auto now = GetTickCount64();
    if (now >= layout.checkSearchMode || layout.searchTemplate.get() != panel) {
        layout.wantsBox = WantsBox();
        layout.checkSearchMode = now + 1000;
        layout.searchTemplate = winrt::make_weak(panel);
    }
    if (!layout.wantsBox || !Reserve(layout, e, Owner(entry.handle))) return false;
    if (compact && !UseIcon(layout, e, panel.try_as<wuxc::Grid>(), button)) return false;
    if (!compact && !Use(layout, e)) {
        // A new native template can take a layout pass to get its bounds.
        if (layout.face && layout.face->plate) layout.face.reset();
    }
    layout.searchColumn->Publish(slot.X, compact);
    return true;
}

template <typename Candidates>
Element Update(TrackedElement& entry, Candidates const& candidates, size_t leading,
               double room, bool leftAligned) {
    auto& layout = *entry.layout;
    if (g_settings.classicSearch && !g_unloading) {
        HIGHCONTRAST contrast{sizeof(contrast)};
        if (SystemParametersInfo(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) &&
            !(contrast.dwFlags & HCF_HIGHCONTRASTON)) {
            for (size_t i = 0; i < leading; ++i) {
                auto const& item = candidates[i];
                try {
                    if (leftAligned && KeepBox(entry, item.element, item.slot, room))
                        return item.element;
                } catch (...) {}
                if (item.slot.Width >= 160 && Use(layout, item.element)) {
                    layout.searchColumn.reset();
                    return item.element;
                }
            }
            // A launcher can have no slot for one layout between density
            // changes. Don't give its space away under an active editor.
            if (auto column = layout.searchColumn; column && g_settings.fitSearch &&
                leftAligned && GetTickCount64() < layout.reflowUntil &&
                room >= kSlot + 3 * g_settings.rowHeight && WantsBox()) {
                auto button = column->launcher.get();
                if (button && button.Visibility() == wux::Visibility::Visible &&
                    Tree::GetParent(button) == entry.element.get() &&
                    button.MinWidth() == kSlot) return button;
            }
        }
    }
    layout.searchColumn.reset();
    layout.face.reset();
    return nullptr;
}
} // namespace SearchFace

void LogPassStop(PCWSTR text) {
    if (g_lastPassStop != text) {
        g_lastPassStop = text;
        Wh_Log(L"Rows pass stopped: %s", text);
    }
}

// A labeled app may have two different taskbar items during a launch. The
// pin is recycled and its replacement slides in from a parking slot. Keep
// native motion for new windows. Settle only a confirmed in-place swap.
namespace AppMotion {
using Element = wux::FrameworkElement;
using List = winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater;
using Preview = wux::Hosting::ElementCompositionPreview;
using Shape = wux::Shapes::Rectangle;
namespace comp = winrt::Windows::UI::Composition;

Element Child(Element const& parent, std::wstring_view name) {
    if (parent) {
        int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
        for (int i = 0; i < count; ++i) {
            auto e = wuxm::VisualTreeHelper::GetChild(parent, i).try_as<Element>();
            if (e && e.Name() == name) return e;
        }
    }
    return nullptr;
}

void Settle(Element const& e, bool restoreOpacity = true) {
    if (!e || e.Visibility() != wux::Visibility::Visible || e.Opacity() != 1) return;
    auto visual = Preview::GetElementVisual(e);
    auto implicit = visual.ImplicitAnimations();
    visual.ImplicitAnimations(nullptr);
    try {
        visual.StopAnimation(L"Offset");
        if (restoreOpacity) visual.StopAnimation(L"Opacity");
        visual.Offset(e.ActualOffset());
        if (restoreOpacity) visual.Opacity(1);
    } catch (...) {
        visual.ImplicitAnimations(implicit);
        throw;
    }
    visual.ImplicitAnimations(implicit);
}

struct Live {
    Element item;
    double x, width;
    int row;
};

struct Slot {
    winrt::weak_ref<Element> button;
    double x, width;
};

// All saved state belongs to a single button, even when multiple pinned
// apps are launched between two layout passes.
struct Arrival {
    winrt::weak_ref<Element> button, neighbour, icon;
    comp::Visual layer{nullptr}, text{nullptr};
    comp::InsetClip clip{nullptr};
    winrt::weak_ref<Shape> placeholder;
    wf::IInspectable savedFill{nullptr};
    wuxm::ImageBrush cover{nullptr};
    comp::SpriteVisual echo{nullptr};
    ULONGLONG started = GetTickCount64();
    double x = 0, width = 0;
    int row = 0;

    void RestoreFill() noexcept {
        if (echo) {
            try {
                if (auto shape = placeholder.get();
                    shape && Preview::GetElementChildVisual(shape) == echo) {
                    Preview::SetElementChildVisual(shape, nullptr);
                }
            } catch (...) {}
            echo = nullptr;
        }
        if (cover) {
            try {
                if (auto shape = placeholder.get(); shape && shape.Fill() == cover) {
                    PutBackLocalValue(shape, wux::Shapes::Shape::FillProperty(), savedFill);
                }
            } catch (...) {}
            cover = nullptr;
            savedFill = nullptr;
        }
    }

    ~Arrival() {
        RestoreFill();
        try {
            if (text) {
                text.StopAnimation(L"Opacity");
                text.Opacity(1);
            }
        } catch (...) {}
        try {
            if (layer && clip && layer.Clip() == clip) layer.Clip(nullptr);
        } catch (...) {}
    }

    void CoverPlaceholder(Element const& oldButton, Element const& fallback) {
        if (!fallback || fallback.Visibility() != wux::Visibility::Visible) return;
        auto shape = fallback.try_as<Shape>();
        auto old = Child(Child(oldButton, L"IconPanel"), L"Icon");
        auto image = old ? old.try_as<wuxc::Image>() : nullptr;
        if (!image || !shape || !image.Source()) return;
        auto saved = shape.ReadLocalValue(wux::Shapes::Shape::FillProperty());
        if (IsBinding(saved)) return;
        auto brush = wuxm::ImageBrush();
        brush.ImageSource(image.Source());
        brush.Stretch(wuxm::Stretch::Uniform);
        placeholder = winrt::make_weak(shape);
        savedFill = saved;
        cover = brush;
        shape.Fill(brush);

        // XAML can take a frame to decode even an already visible image.
        // Reuse just the outgoing icon's composition surface in that gap.
        if (old.ActualWidth() > 0 && old.ActualHeight() > 0 &&
            !Preview::GetElementChildVisual(shape)) {
            auto v = Preview::GetElementVisual(old);
            auto c = v.Compositor();
            auto surface = c.CreateVisualSurface();
            surface.SourceVisual(v);
            surface.SourceSize({static_cast<float>(old.ActualWidth()),
                                static_cast<float>(old.ActualHeight())});
            auto copy = c.CreateSurfaceBrush(surface);
            copy.Stretch(comp::CompositionStretch::Uniform);
            echo = c.CreateSpriteVisual();
            echo.RelativeSizeAdjustment({1, 1});
            echo.Brush(copy);
            Preview::SetElementChildVisual(shape, echo);
        }
    }

    void RevealLabel(Element const& panel, Live const& current, Live const& next,
                     float pinWidth) {
        if (current.row != next.row || current.width < pinWidth + 2 ||
            std::abs(next.x - current.x - current.width) > 1) return;
        auto label = Child(panel, L"LabelControl");
        if (!label || label.Opacity() != 1) return;
        auto parent = Preview::GetElementVisual(panel);
        if (parent.Clip()) return;
        auto moving = Preview::GetElementVisual(current.item);
        auto following = Preview::GetElementVisual(next.item);
        auto compositor = parent.Compositor();
        auto expression = [&](const wchar_t* source) {
            auto expr = compositor.CreateExpressionAnimation(source);
            expr.SetReferenceParameter(L"b", moving);
            expr.SetReferenceParameter(L"n", following);
            expr.SetScalarParameter(L"w", static_cast<float>(current.width));
            expr.SetScalarParameter(L"p", pinWidth);
            return expr;
        };
        layer = parent;
        neighbour = winrt::make_weak(next.item);
        clip = compositor.CreateInsetClip();
        clip.StartAnimation(L"RightInset", expression(
            L"Clamp(b.Offset.X + w - n.Offset.X, 0, w - p)"));
        layer.Clip(clip);
        text = Preview::GetElementVisual(label);
        text.StartAnimation(L"Opacity", expression(
            L"Clamp((n.Offset.X - b.Offset.X - p) / 8, 0, 1)"));
    }

    void Begin(Live const& current, Live const* next, Element const& oldButton,
               double oldWidth, bool starting) {
        auto panel = Child(current.item, L"IconPanel");
        if (!panel) return;
        button = winrt::make_weak(current.item);
        x = current.x;
        width = current.width;
        row = current.row;
        Settle(current.item);
        auto glyph = Child(panel, L"Icon");
        if (glyph) {
            icon = winrt::make_weak(glyph);
            // A replacement inherits the shell's vertical entrance motion
            // even though its icon is already on screen. A new window that
            // didn't replace a pin keeps that animation.
            auto shift = glyph.Translation();
            if (shift.y > 0 && shift.y <= 24) {
                shift.y = 0;
                glyph.Translation(shift);
            }
            Settle(glyph);
        }
        auto fallback = Child(panel, L"DefaultIcon");
        Settle(fallback);
        Settle(Child(panel, L"LabelControl"));
        if (starting) {
            CoverPlaceholder(oldButton, fallback);
            if (next) RevealLabel(panel, current, *next, static_cast<float>(oldWidth));
        }
    }

    bool Continue(Live const& current, Live const* next, ULONGLONG now) {
        if (now - started > 1250 || row != current.row ||
            std::abs(current.x - x) > 0.5 || std::abs(current.width - width) > 0.5 ||
            (clip && (!next || next->row != row || neighbour.get() != next->item ||
                      std::abs(next->x - x - width) > 1))) return false;
        if (cover) {
            auto shape = placeholder.get();
            if (!shape || shape.Visibility() != wux::Visibility::Visible ||
                now - started > 250) RestoreFill();
        }
        if (now - started < 150) {
            if (auto e = icon.get(); e && e.Visibility() == wux::Visibility::Visible &&
                e.Opacity() == 1 && e.ActualHeight() > 0) {
                auto pos = e.ActualOffset();
                auto visual = Preview::GetElementVisual(e).Offset();
                if (std::abs(pos.y - visual.y) > 0.5f ||
                    std::abs(pos.x - visual.x) > 0.5f) {
                    Settle(e);
                }
            }
        }
        return true;
    }
};

enum class Type { Other, Pin, Window };
Type Identify(Element const& e) {
    if (ClassNameOf(e) != L"Taskbar.TaskListButton") return Type::Other;
    auto id = wux::Automation::AutomationProperties::GetAutomationId(e);
    std::wstring_view name{id};
    if (name.starts_with(L"Appid: ")) return Type::Pin;
    if (name.starts_with(L"Window: ")) return Type::Window;
    return Type::Other;
}

struct History : std::enable_shared_from_this<History> {
    std::vector<Slot> previous;
    std::vector<std::unique_ptr<Arrival>> active;
    wux::DispatcherTimer cleanup{nullptr};
    winrt::event_token tick{};
    int rows = 0;

    ~History() {
        if (cleanup) {
            try {
                cleanup.Stop();
                cleanup.Tick(tick);
            } catch (...) { g_detachUncertain = true; }
        }
    }

    void Expire(ULONGLONG now) {
        std::erase_if(active, [now](auto const& item) {
            return now - item->started >= 1250 || !item->button.get();
        });
        if (active.empty() && cleanup && cleanup.IsEnabled()) cleanup.Stop();
    }

    void ScheduleCleanup() {
        if (!cleanup) {
            cleanup = wux::DispatcherTimer();
            cleanup.Interval(std::chrono::milliseconds(150));
            tick = cleanup.Tick([self = weak_from_this()](auto&&,auto&&) {
                if (g_unloading) return;
                TrackingPass pass;
                auto object = self.lock();
                if (!object) return;
                try {
                    auto now = GetTickCount64();
                    for (auto& a : object->active) {
                        if (now - a->started >= 150) a->RestoreFill();
                    }
                    object->Expire(now);
                } catch (...) {}
            });
        }
        if (!cleanup.IsEnabled()) cleanup.Start();
    }

    void Update(std::vector<Live> const& items, List const& list, int count) {
        if (count != rows) {
            active.clear();
            previous.clear();
            rows = count;
        }
        auto now = GetTickCount64();
        std::erase_if(active, [&](auto const& a) {
            auto b = a->button.get();
            for (size_t i = 0; i < items.size(); ++i) {
                if (items[i].item == b) {
                    return !a->Continue(items[i], i + 1 < items.size() ? &items[i + 1] : nullptr, now);
                }
            }
            return true;
        });
        for (size_t i = 0; i < items.size(); ++i) {
            const auto& live = items[i];
            // Most passes have the same buttons in the same order.
            if (i < previous.size() && previous[i].button.get() == live.item) continue;
            if (previous.empty() || std::any_of(previous.begin(), previous.end(),
                    [&](auto const& slot) { return slot.button.get() == live.item; })) continue;
            auto it = std::find_if(previous.begin(), previous.end(), [&](auto const& slot) {
                return std::abs(slot.x - live.x) <= 1;
            });
            if (it == previous.end()) continue;
            auto outgoing = it->button.get();
            if (!outgoing || list.GetElementIndex(outgoing) >= 0) continue;
            Type oldKind = Identify(outgoing);
            Type newKind = Identify(live.item);
            bool starting = oldKind == Type::Pin && newKind == Type::Window;
            if (!starting && !(oldKind == Type::Window && newKind == Type::Pin)) continue;
            auto state = std::make_unique<Arrival>();
            state->Begin(live, i + 1 < items.size() ? &items[i + 1] : nullptr,
                         outgoing, it->width, starting);
            active.push_back(std::move(state));
            ScheduleCleanup();
        }
        Remember(items);
    }

    void Remember(std::vector<Live> const& items) {
        previous.resize(items.size());
        for (size_t i = 0; i < items.size(); ++i) {
            auto& s = previous[i];
            if (s.button.get() != items[i].item)
                s.button = winrt::make_weak(items[i].item);
            s.x = items[i].x;
            s.width = items[i].width;
        }
    }
};

void Track(TrackedElement& entry, List const& list,
           std::vector<Live> const& items, int rows) noexcept {
    auto& layout = *entry.layout;
    const bool finalPass = std::exchange(layout.settleOnce, false);
    auto now = GetTickCount64();
    // Windows can change density and Search width after the first row
    // layout. Follow actual slot changes for this resize only. One final
    // pass is necessary even if XAML goes idle before the deadline.
    if (layout.settleDue && !finalPass && now < layout.reflowLimit && entry.motion) {
        const auto& previous = entry.motion->previous;
        bool changed = items.size() != previous.size();
        for (size_t i = 0; !changed && i < items.size(); ++i) {
            changed = std::abs(previous[i].x - items[i].x) > 0.5 ||
                      std::abs(previous[i].width - items[i].width) > 0.5;
        }
        if (changed) {
            layout.settleDue = layout.reflowUntil = std::min(
                layout.reflowLimit, std::max(layout.reflowUntil, now + 250));
        }
    }

    if (finalPass || now < layout.reflowUntil) {
        // During a row change Windows also switches the overflow, Search
        // and small-icon layouts. Previously its implicit motion traversed
        // the new tray while the old, wider slots were being discarded.
        for (auto const& i : items) try {
            if (ClassNameOf(i.item) != L"Taskbar.TaskListButton") continue;
            if (finalPass) {
                if (auto t = FindRowTransform(layout, i.item)) RestoreMotion(*t, i.item);
            }
            Settle(i.item);
            auto panel = Child(i.item, L"IconPanel");
            Settle(Child(panel, L"Icon"));
            Settle(Child(panel, L"LabelControl"));
        } catch (...) {}
    }
    Indicators::Sync(entry.handle, items);
    try {
        const bool animate = g_settings.smoothLaunch;
        if (g_unloading || !list || (!animate && !layout.settleDue)) {
            entry.motion.reset();
            return;
        }
        if (!entry.motion) entry.motion = std::make_shared<History>();
        auto history = entry.motion;
        if (animate) {
            history->Update(items, list, rows);
        } else {
            // A density change is part of resizing, even with launch
            // animation off. Discard the history after the final pass.
            history->active.clear();
            history->Remember(items);
        }
    } catch (...) {
        entry.motion.reset();
        Wh_Log(L"App replacement error %08X", winrt::to_hresult());
    }
}

void TrackSingle(TrackedElement& entry, Element const& repeater) {
    if ((!g_settings.smoothLaunch && !g_settings.classicButtons &&
          !g_settings.classicSearch && !entry.layout->settleDue &&
          !entry.layout->settleOnce) || g_unloading) {
        entry.layout->face.reset();
        entry.layout->searchColumn.reset();
        entry.layout->startInset.reset();
        Indicators::ForgetList(entry.handle);
        entry.motion.reset();
        return;
    }
    auto list = repeater.try_as<List>();
    if (!list) return;
    std::vector<Live> items;
    struct Single { Element element; wf::Rect slot; };
    std::vector<Single> candidates;
    double room = repeater.ActualWidth();
    int n = wuxm::VisualTreeHelper::GetChildrenCount(repeater);
    for (int i = 0; i < n; ++i) {
        auto e = wuxm::VisualTreeHelper::GetChild(repeater, i).try_as<Element>();
        if (!e || e.Visibility() != wux::Visibility::Visible) continue;
        auto slot = wuxc::Primitives::LayoutInformation::GetLayoutSlot(e);
        if (slot.Width <= 0 || slot.X < -1000 || list.GetElementIndex(e) < 0) continue;
        items.push_back({e, slot.X, slot.Width, 0});
        if (g_settings.classicSearch && (slot.X <= 100 || slot.Width >= 160) &&
            IsCenteredLauncher(e)) {
            candidates.push_back({e, slot});
        } else if (g_settings.classicSearch && slot.X > 100 && slot.Width >= 40) {
            if (auto tray = FindTrayFrameInItem(e)) {
                auto left = tray.TransformToVisual(repeater).TransformPoint({0, 0}).X;
                if (left > 0) room = std::min(room, static_cast<double>(left));
            }
        }
    }
    std::sort(items.begin(), items.end(), [](auto const& a, auto const& b) {
        return a.x < b.x;
    });
    if (auto frame = FindFrameAncestor(repeater)) {
        if (auto tray = FindTrayFrameNear(frame)) {
            auto left = tray.TransformToVisual(repeater).TransformPoint({0, 0}).X;
            if (left > 0) room = std::min(room, static_cast<double>(left));
        }
    }
    bool leftAligned = !items.empty() && items.front().x <= 0.5;
    auto wide = SearchFace::Update(entry, candidates, candidates.size(), room, leftAligned);
    SearchFace::CenterStart(*entry.layout, leftAligned ? items.front().item : nullptr, !!wide);
    // The shell switches icon density during a resize. Move the launchers
    // with the pins so Task View cannot slide through the first app.
    if (entry.layout->settleOnce || GetTickCount64() < entry.layout->reflowUntil) {
        for (size_t i = 0; i < items.size() && i < 3; ++i) {
            if (!IsCenteredLauncher(items[i].item)) break;
            try { Settle(items[i].item, /*restoreOpacity=*/false); }
            catch (...) {}
        }
    }
    Track(entry, list, items, 1);
}
} // namespace AppMotion

// Hold expansion only on the display whose compact Search was open
// when dragging up. Other taskbars can expand immediately.
std::atomic<HWND> g_compactSearchBar{};

bool KeepCompact(InstanceHandle list) {
    if (HWND bar = g_compactSearchBar) return SearchFace::Owner(list) == bar;
    return false;
}

void ArrangeRows(TrackedElement& entry) {
    auto& layout = *entry.layout;
    if (!layout.verified) {
        if (GetTickCount64() >= layout.nextProbe) Taskbars::Later();
        return;
    }
    auto repeater = entry.element.get();
    if (!repeater) {
        return;
    }

    auto frame = FindFrameAncestor(repeater);
    const bool hold = !g_unloading && g_settings.multirowLayout && g_settings.fitSearch &&
                      KeepCompact(entry.handle);
    const bool released = !hold && layout.trayHold;
    if (released) layout.trayHold.reset();

    int rows = g_effectiveRows;
    const int pendingRows = g_pendingHeightRows;
    const int target = pendingRows > 0 ? pendingRows : rows;
    if (target != layout.targetRows || released) {
        // Ending a compact query can release a whole row of apps.
        // The first tall surface goes through the same tray-width and
        // density changes as a drag. Arrange immediately, then settle
        // any still-running native offset animations as it fills in.
        if (layout.targetRows || (target > 1 && g_settings.multirowLayout)) {
            auto now = GetTickCount64();
            layout.reflowUntil = now + 650;
            layout.reflowLimit = now + 2500;
            layout.settleDue = layout.reflowUntil;
            layout.settleOnce = false;
            Taskbars::Later(layout.settleDue - now);
            if (layout.targetRows) layout.firstPaintUntil = 0;
        }
        layout.targetRows = target;
    }
    if (g_unloading || !g_settings.multirowLayout || rows <= 1) {
        if (entry.rowsApplied) UndoRows(entry);
        AppMotion::TrackSingle(entry, repeater);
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

    // The list spans all rows. The full Search column and an embedded
    // notification area can use that height. Other buttons use one row.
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
    auto list = repeater.try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
    std::erase_if(layout.transforms, [](auto const& entry) {
        return !entry.second.element.get();
    });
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
            if (auto item = FindRowTransform(layout, child)) {
                RestoreMotion(*item, child);
                item->nativeX = std::numeric_limits<double>::quiet_NaN();
            }
            SetRowOffset(layout, child, 0, 0);
            continue;
        }
        // ItemsRepeater keeps a closing child visible for its exit animation.
        // Its old nonempty slot can coincide with the new occupant's slot.
        // Let it finish in place without packing it a second time.
        if (list && list.GetElementIndex(child) < 0) {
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
            ClearOneRowHeight(layout, child);
            g_selfSetting = false;
            widgets = {child, slot};
            continue;
        }
        items.push_back({child, slot});
    }

    if (hold) {
        if (!layout.trayHold) {
            layout.trayHold = std::make_shared<SearchFace::TrayHold>();
            layout.trayHold->right = std::min(0.0, repeater.Margin().Right);
        }
        layout.trayHold->Keep(trayFrame ? trayFrame : FindTrayFrameNear(frame));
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
            SetRowOffset(layout, trayItem.element,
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
                SetRowOffset(layout, widgets.element, 0, 0);
            } else {
                SetRowOffset(layout, widgets.element, rowWidth - widgets.slot.X, 0);
            }
        } else {
            SetRowOffset(layout, widgets.element, 0, 0);
        }
    }

    // Reserve a fixed column for each leading control on every row. A
    // single-row hit target keeps the normal hover and keyboard behavior.
    double indent = 0;
    size_t leading = 0;
    for (auto const& item : items) {
        if (leading >= 3 || !IsCenteredLauncher(item.element) ||
            indent + item.slot.Width > rowWidth - rowHeight) {
            break;
        }
        indent += item.slot.Width;
        ++leading;
    }
    // Keep the prompt inside the visible surface while Explorer finishes
    // a resize. Start and Task View already center in the same space.
    double visibleHeight = fullHeight;
    if (auto root = repeater.XamlRoot()) {
        const double available = root.Size().Height;
        if (available + 0.5 >= fullHeight) layout.firstPaintUntil = 0;
        if (GetTickCount64() >= layout.firstPaintUntil) {
            visibleHeight = std::clamp(available, rowHeight, fullHeight);
        }
    }
    if (int pending = g_pendingHeightRows) {
        visibleHeight = std::min(visibleHeight, pending * rowHeight);
    }
    auto fullSearch = SearchFace::Update(entry, items, leading, rowWidth, !centered);
    SearchFace::CenterStart(layout,
        leading && !centered ? items[0].element : nullptr, !!fullSearch);
    g_selfSetting = true;
    for (auto const& item : items) {
        SetOneRowHeight(layout, item.element, item.element == fullSearch ? visibleHeight : rowHeight);
    }
    g_selfSetting = false;

    RowGeometry::Pack packing{rowWidth, indent, rows};
    struct Placement {
        wux::FrameworkElement element{nullptr};
        double x;
        double slotX;
        int row;
    };
    std::vector<Placement> placed;
    std::vector<int> perRow(rows + 1, 0);
    placed.reserve(items.size());
    for (auto& item : items) {
        double x = 0;
        if (!packing.Next(item.slot.Width, x)) {
            // More buttons than rows can hold, leave the rest where Windows
            // put them.
            if (auto tracked = FindRowTransform(layout, item.element)) {
                RestoreMotion(*tracked, item.element);
            }
            SetRowOffset(layout, item.element, 0, 0);
            perRow[rows]++;
            continue;
        }
        placed.push_back({item.element, x, item.slot.X, packing.row});
        perRow[packing.row]++;
    }
    const double blockWidth = packing.extent;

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
    std::vector<AppMotion::Live> live;
    const bool needButtons = g_settings.smoothLaunch || g_settings.classicButtons ||
                             layout.settleDue || layout.settleOnce;
    if (needButtons) live.reserve(placed.size());
    for (size_t i = 0; i < placed.size(); ++i) {
        auto const& p = placed[i];
        double dx = blockStart + p.x - p.slotX;
        double dy = p.element == fullSearch ? 0 :
                    i < leading ? (visibleHeight - rowHeight) / 2 : p.row * rowHeight;
        if (i >= leading) {
            if (needButtons)
                live.push_back({p.element, p.slotX, p.element.ActualWidth(), p.row});
            PrepareMotion(layout, p.element, p.slotX, dx, dy);
        }
        SetRowOffset(layout, p.element, dx, dy);
    }

    // A multi-row list keeps its launchers outside AppMotion::Track.
    if (layout.settleOnce || GetTickCount64() < layout.reflowUntil) {
        for (size_t i = 0; i < leading; ++i) {
            try { AppMotion::Settle(items[i].element, /*restoreOpacity=*/false); }
            catch (...) {}
        }
    }
    AppMotion::Track(entry, list, live, rows);

    // The button list is made exactly as wide as the rows can hold, so Windows
    // itself shrinks or collapses the buttons that don't fit and no button
    // lands past the screen edge. Buttons can change width with the
    // space they get, so the changes per second are capped to rule out a
    // layout loop.
    // Windows keeps the part of the list under the notification area free,
    // so the list gets the extra rows on top of its one row width.
    // Let Windows prepare its one-row widths while the second row still
    // exists. The final height change then needs little or no remeasurement.
    double wantedRight = packing.RightMargin(firstRowExtra, pendingRows == 1);
    if (layout.trayHold) {
        // A reversal can shrink the list, but don't expand it again until
        // Windows has closed this editor. Keep existing overflow reachable.
        auto& right = layout.trayHold->right;
        right = wantedRight = std::max(wantedRight, right);
    }
    wux::Thickness margin = repeater.Margin();
    // On growth the tray can still be using its one-row width. Expanding
    // the app list against that temporary width makes Windows reload
    // desktop icons while the tray is also changing its column count.
    // Keep arranging the visible buttons, but leave the first widening
    // to the next layout at full height. The existing settle pass also
    // retries with settleDue cleared, even if the host stays undersized.
    const bool firstGrowth = !pendingRows && margin.Right == 0 && wantedRight < 0 &&
                             g_settings.trayWrap && g_settings.integrateSystemIcons &&
                             TrayFullHeightOn();
    if (firstGrowth && layout.settleDue && GetTickCount64() < layout.settleDue) {
        auto root = repeater.XamlRoot();
        if (root && RowGeometry::VisibleTrayRows(
                        rows, 0, root.Size().Height, g_settings.rowHeight) < rows) {
            return;
        }
    }
    // A wider list lets Windows widen some buttons, and then one of them may
    // no longer fit its row, which asks for a narrower list again. Seen with
    // 40 windows at 3 rows: the two layouts took turns until the pause below
    // stopped on the one with a button past the screen edge. While every
    // button fits and none was added, the list doesn't grow by less than one
    // button, since that can't make room for another button anyway.
    double widest = 0;
    for (auto const& item : items) {
        widest = std::max(widest, static_cast<double>(item.slot.Width));
    }
    bool smallGrowth = wantedRight < margin.Right &&
                       margin.Right - wantedRight <= widest &&
                       perRow[rows] == 0 && items.size() == layout.lastItemCount;
    layout.lastItemCount = items.size();
    // When a button was left over at some list width, the list gets
    // narrower and Windows moves a button to its overflow menu. The buttons
    // left then fit with room to spare, which asks for the wider list again,
    // where Windows shows the button and it's left over once more (seen with
    // 50 windows at 2 rows, 8 changes a second). So the width where a button
    // was left over isn't asked for again while the same buttons are shown
    // and the row count stays. A window that opens or closes changes the
    // button count and ends that.
    if (perRow[rows] > 0) {
        layout.leftOverMargin = margin.Right;
        layout.leftOverIndent = indent;
        layout.leftOverItems = 0;
        layout.leftOverRows = rows;
    } else if (layout.leftOverMargin != 0 && layout.leftOverItems == 0) {
        layout.leftOverItems = items.size();
    }
    bool backToLeftOver = layout.leftOverMargin != 0 && layout.leftOverRows == rows &&
                          items.size() == layout.leftOverItems &&
                          RowGeometry::RepeatsOverflow(wantedRight, layout.leftOverMargin,
                              layout.leftOverIndent, indent, rows);
    if (layout.leftOverMargin != 0 && (layout.leftOverRows != rows ||
                                (layout.leftOverItems != 0 &&
                                 items.size() != layout.leftOverItems))) {
        layout.leftOverMargin = 0;
    }
    if (std::fabs(margin.Right - wantedRight) > 1 && !smallGrowth &&
        !backToLeftOver) {
        ULONGLONG now = GetTickCount64();
        if (now - layout.windowStart > 1000) {
            layout.windowStart = now;
            layout.changes = 0;
        }
        if (layout.changes < 8) {
            layout.changes++;
            Wh_Log(L"List margin %.0f -> %.0f: row width %.0f, end gaps"
                   L" %.0f, first row extra %.0f, %zu items, widest %.0f,"
                   L" first slot x %.0f, left over %d",
                   margin.Right, wantedRight, rowWidth, packing.gaps,
                   firstRowExtra, items.size(), widest,
                   items.empty() ? 0.0 : items[0].slot.X, perRow[rows]);
            // The last settle pass can itself be the first chance to
            // widen. Windows moves the buttons on a later layout. Give
            // those changes the same short settling period as other slot
            // changes, bounded by the original resize deadline.
            if (firstGrowth && now < layout.reflowLimit) {
                const auto until = std::min(layout.reflowLimit, now + 250);
                if (until > layout.reflowUntil) {
                    layout.settleDue = layout.reflowUntil = until;
                    Taskbars::Later(until - now);
                }
            }
            margin.Right = wantedRight;
            g_selfSetting = true;
            repeater.Margin(margin);
            g_selfSetting = false;
        } else if (layout.changes == 8) {
            layout.changes++;
            Wh_Log(L"Button list width changes paused for a second");
        }
    }

    // Compare integers first. LayoutUpdated runs on unrelated XAML work,
    // including clock updates and pointer hover.
    if (layout.lastCounts == perRow &&
        layout.lastWidth == static_cast<int>(rowWidth) &&
        layout.lastWidgets == static_cast<int>(widgetsWidth)) return;
    layout.lastCounts = perRow;
    layout.lastWidth = static_cast<int>(rowWidth);
    layout.lastWidgets = static_cast<int>(widgetsWidth);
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
    Wh_Log(L"%s", summary.c_str());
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

// Leave the network, sound and power controls in their original ItemsPresenter.
// No network lookups, replacement glyphs or duplicate accessibility peers.
namespace StatusItems {
using Element = wux::FrameworkElement;
using Panel = wuxc::StackPanel;
using Tree = wuxm::VisualTreeHelper;

struct Parts {
    Element button{nullptr};
    Element plate{nullptr};
    Panel panel{nullptr};
    std::vector<Element> slots;

    // Match controls by role. Don't search the contents of
    // an icon (the battery, for example, has a StackPanel of its own).
    bool Walk(Element const& parent, int depth) {
        if (depth == 0) return false;
        const int count = Tree::GetChildrenCount(parent);
        for (int i = 0; i < count; ++i) {
            auto e = Tree::GetChild(parent, i).try_as<Element>();
            if (!e || e.Visibility() != wux::Visibility::Visible) continue;
            if (e.Name() == L"BackgroundBorder" && e.try_as<wuxc::Border>()) {
                if (plate) return false;
                plate = e;
            } else if (auto p = e.try_as<Panel>()) {
                if (panel || p.Orientation() != wuxc::Orientation::Horizontal ||
                    !parent.try_as<wuxc::ItemsPresenter>()) return false;
                panel = p;
            } else if (!Walk(e, depth - 1)) {
                return false;
            }
        }
        return true;
    }

    bool Read(Element const& group, double cell) {
        button = group;
        if (!Walk(button, 8) || !panel || !plate) return false;
        const int count = Tree::GetChildrenCount(panel);
        if (count < 2 || count > 3) return false;
        for (int i = 0; i < count; ++i) {
            auto holder = Tree::GetChild(panel, i).try_as<wuxc::ContentPresenter>();
            if (!holder || holder.Visibility() != wux::Visibility::Visible ||
                !holder.IsHitTestVisible() || !std::isnan(holder.Width()) ||
                holder.MaxWidth() < cell || Tree::GetChildrenCount(holder) != 1) {
                return false;
            }
            auto icon = Tree::GetChild(holder, 0).try_as<wuxc::Control>();
            if (!icon || icon.Visibility() != wux::Visibility::Visible ||
                ClassNameOf(icon) != L"SystemTray.IconView" ||
                !icon.IsHitTestVisible() || !icon.IsTabStop()) return false;
            slots.push_back(holder);
        }
        return true;
    }
};

// Crop only the native hover plate to the current mouse target. The shell
// keeps its own hover / pressed brushes, corner radii, keyboard focus and UIA.
bool StatusPanelActive();
struct Highlight : std::enable_shared_from_this<Highlight> {
    winrt::weak_ref<Element> group;
    winrt::weak_ref<Element> border;
    winrt::weak_ref<Element> current;
    wf::IInspectable saved{nullptr};
    wux::Thickness applied{};
    bool owned = false;
    double lastWidth = 0;
    winrt::Windows::System::DispatcherQueueTimer fade{nullptr};
    winrt::event_token tick{};
    ULONGLONG restoreAfter = 0;

    ~Highlight() {
        if (!fade) return;
        try {
            fade.Stop();
            if (tick) fade.Tick(tick);
        } catch (...) { g_detachUncertain = true; }
    }

    // Explorer fades the old plate for a few frames. Wait for the fade
    // before restoring the full plate for the next keyboard invocation.
    void Leave() {
        if (!owned) return;
        if (!fade) {
            auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!queue) return;
            fade = queue.CreateTimer();
            fade.IsRepeating(false);
            tick = fade.Tick([weak = weak_from_this()](auto&&, auto&&) {
                if (g_unloading) return;
                TrackingPass pass;
                auto h = weak.lock();
                if (!h || !h->restoreAfter || GetTickCount64() < h->restoreAfter)
                    return;
                // A mouse-opened panel should keep the clicked cell lit
                // until it is dismissed. It can outlive the pointer exit.
                if (StatusPanelActive()) {
                    try {
                        h->fade.Interval(std::chrono::milliseconds(400));
                        h->fade.Start();
                        return;
                    } catch (...) {}
                }
                h->Restore();
            });
        }
        restoreAfter = GetTickCount64() + 125;
        fade.Stop();
        fade.Interval(std::chrono::milliseconds(150));
        fade.Start();
    }

    void Restore() noexcept {
        restoreAfter = 0;
        if (!std::exchange(owned, false)) return;
        current = nullptr;
        try {
            if (auto e = border.get(); e && SameThickness(e.Margin(), applied) &&
                !IsBinding(e.ReadLocalValue(Element::MarginProperty()))) {
                PutBackLocalValue(e, Element::MarginProperty(), saved);
            }
        } catch (...) {}
        saved = nullptr;
    }

    void Enter(Element const& item) {
        restoreAfter = 0;
        auto b = border.get();
        auto root = group.get();
        if (!b || !root || !item || current.get() == item) return;
        Restore();
        auto m = b.Margin();
        auto old = b.ReadLocalValue(Element::MarginProperty());
        if (IsBinding(old) || m.Left != 0 || m.Right != 0) return;
        const auto x = item.TransformToVisual(root).TransformPoint({0,0}).X;
        const double end = x + item.ActualWidth();
        if (x < -1 || end > root.ActualWidth() + 1 || end - x < 4) return;
        saved = old;
        lastWidth = root.ActualWidth();
        applied = {std::max(0.0, double(x)), m.Top,
                   std::max(0.0, root.ActualWidth() - end), m.Bottom};
        current = winrt::make_weak(item);
        owned = true;
        b.Margin(applied);
    }
};

// Match only the active layer of a known stock icon. Never use its position
// in the row, its localized accessible name, tooltip or device description.
enum class Destination { None, Wifi, Sound };
Destination Resolve(Element const& root, int depth = 0, bool base = false) {
    if (!root || depth > 8 || root.Visibility() != wux::Visibility::Visible)
        return Destination::None;
    if (base && root.Name() == L"InnerTextBlock") {
        if (auto text = root.try_as<wuxc::TextBlock>()) {
            // Segoe Fluent Icons  MobWifi1..4, Volume0..3 and Mute.
            auto glyph = text.Text();
            if (glyph.size() == 1) {
                auto ch = glyph[0];
                if (ch >= 0xec3c && ch <= 0xec3f) return Destination::Wifi;
                if ((ch >= 0xe992 && ch <= 0xe995) || ch == 0xe74f)
                    return Destination::Sound;
            }
        }
    }
    base = base || (root.Name() == L"Base" &&
                    ClassNameOf(root) == L"SystemTray.AdaptiveTextBlock");
    int count = Tree::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        auto child = Tree::GetChild(root, i).try_as<Element>();
        auto dest = Resolve(child, depth + 1, base);
        if (dest != Destination::None) return dest;
    }
    return Destination::None;
}

// The shell toggles the active flyout. Asking it to open the Wi-Fi URI
// again would otherwise close the list and immediately reopen it.
bool StatusPanelActive() {
    wchar_t name[64];
    HWND window = GetForegroundWindow();
    return window && GetClassNameW(window, name, ARRAYSIZE(name)) &&
           wcscmp(name, L"ControlCenterWindow") == 0;
}

struct DirectTap {
    winrt::weak_ref<Element> source;
    winrt::weak_ref<Element> cell;
    winrt::event_token pressed{}, released{}, tapped{};
    unsigned pointer = 0;
    ULONGLONG ready = 0;
    Destination armed = Destination::None;

    void Sample(Element const& sender, wux::Input::PointerRoutedEventArgs const& a,
                bool down) {
        using Device = winrt::Windows::Devices::Input::PointerDeviceType;
        using Update = winrt::Windows::UI::Input::PointerUpdateKind;
        auto previous = std::exchange(pointer, 0u);
        ready = 0;
        if (a.Handled() || !sender || !g_settings.directStatusClicks ||
            a.Pointer().PointerDeviceType() != Device::Mouse ||
            a.KeyModifiers() != winrt::Windows::System::VirtualKeyModifiers::None)
            return;
        auto point = a.GetCurrentPoint(sender);
        auto pos = point.Position();
        if (pos.X < 0 || pos.X >= sender.ActualWidth() ||
            pos.Y < 0 || pos.Y >= sender.ActualHeight()) return;
        auto kind = point.Properties().PointerUpdateKind();
        if (down && kind == Update::LeftButtonPressed && !StatusPanelActive()) {
            armed = Resolve(source.get());
            if (armed != Destination::None) pointer = a.Pointer().PointerId();
        } else if (!down && previous && previous == a.Pointer().PointerId() &&
                   kind == Update::LeftButtonReleased) {
            ready = GetTickCount64();
        }
    }

    void Invoke(Element const& sender, wux::Input::TappedRoutedEventArgs const& a) {
        auto ended = std::exchange(ready, 0ull);
        if (!ended || GetTickCount64() - ended > 250 || a.Handled() ||
            !g_settings.directStatusClicks || g_effectiveRows <= 1 ||
            a.PointerDeviceType() !=
                winrt::Windows::Devices::Input::PointerDeviceType::Mouse) return;
        auto destination = Resolve(sender);
        if (destination == Destination::None || destination != armed ||
            StatusPanelActive()) return;
        // These fixed shell protocols can disappear on a future Windows build.
        // Check the registered URL marker before asking the shell to launch.
        const bool wifi = destination == Destination::Wifi;
        if (RegGetValueW(HKEY_CLASSES_ROOT,
                         wifi ? L"ms-availablenetworks" : L"ms-controlcenter",
                         L"URL Protocol", RRF_RT_REG_SZ, nullptr,
                         nullptr, nullptr) != ERROR_SUCCESS) return;
        SHELLEXECUTEINFOW shell{sizeof(shell)};
        shell.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_ASYNCOK;
        shell.lpFile = wifi ? L"ms-availablenetworks:" : L"ms-controlcenter:volume";
        shell.nShow = SW_SHOWNORMAL;
        if (ShellExecuteExW(&shell)) a.Handled(true);
    }

    void Detach() noexcept {
        try {
            if (auto e = cell.get()) {
                if (pressed) e.PointerPressed(pressed);
                if (released) e.PointerReleased(released);
            }
            if (auto e = source.get(); e && tapped) e.Tapped(tapped);
        } catch (...) { g_detachUncertain = true; }
        cell = source = nullptr;
    }

    static wuxc::Grid Target(Element const& holder) {
        if (!holder || Tree::GetChildrenCount(holder) != 1) return nullptr;
        auto view = Tree::GetChild(holder, 0);
        if (Tree::GetChildrenCount(view) != 1) return nullptr;
        auto target = Tree::GetChild(view, 0).try_as<wuxc::Grid>();
        if (!target || target.Name() != L"ContainerGrid") return nullptr;
        return target;
    }

    // A visual template can arrive late or be replaced without disturbing
    // its presenter. Drop the old tap, including any incomplete press.
    static void Sync(Element const& holder, std::shared_ptr<DirectTap>& hook) {
        auto target = Target(holder);
        if (hook) {
            if (target && hook->source.get() == target) return;
            hook->Detach();
            hook.reset();
        }
        if (!target) return;
        hook = std::make_shared<DirectTap>();
        hook->source = winrt::make_weak(target.as<Element>());
        hook->cell = winrt::make_weak(holder);
        std::weak_ptr<DirectTap> weak = hook;
        auto sample = [weak](bool down) {
            return [weak, down](wf::IInspectable const& sender,
                                wux::Input::PointerRoutedEventArgs const& args) {
                if (g_unloading) return;
                TrackingPass pass;
                try {
                    if (auto h = weak.lock())
                        h->Sample(sender.try_as<Element>(), args, down);
                } catch (...) {}
            };
        };
        // The native IconView captures the mouse. Its presenter sees both
        // edges. Only the content sees the tap before IconView consumes it.
        hook->pressed = holder.PointerPressed(sample(true));
        hook->released = holder.PointerReleased(sample(false));
        hook->tapped = target.Tapped(
            [weak](wf::IInspectable const& sender,
                   wux::Input::TappedRoutedEventArgs const& args) {
                if (g_unloading) return;
                TrackingPass pass;
                try {
                    if (auto h = weak.lock())
                        h->Invoke(sender.try_as<Element>(), args);
                } catch (...) {}
            });
    }
};

// The shell resets the panel's spacing after sign-in. Leave those properties
// alone. Offset each presenter's leading gap and the two outside insets.
struct Run {
    struct Slot {
        winrt::weak_ref<Element> element;
        wux::Thickness margin;
        winrt::event_token enter{};
        std::shared_ptr<DirectTap> direct;
    };
    std::vector<Slot> slots;
    winrt::weak_ref<Panel> conflict;
    double width = 0;

    std::shared_ptr<Highlight> hover;
    bool directEnabled = false;
    winrt::event_token canceled{}, exited{};

    void Unhook() noexcept {
        if (!hover) return;
        hover->Restore();
        auto group = hover->group.get();
        hover.reset();
        for (auto& slot : slots) {
            if (slot.direct) slot.direct->Detach();
            if (auto e = slot.element.get()) {
                try {
                    if (slot.enter) e.PointerEntered(slot.enter);
                } catch (...) { g_detachUncertain = true; }
            }
        }
        try {
            if (group && canceled) group.PointerCanceled(canceled);
            if (group && exited) group.PointerExited(exited);
        } catch (...) { g_detachUncertain = true; }
        canceled = exited = {};
    }

    void Hook(Parts const& parts) {
        directEnabled = g_settings.directStatusClicks;
        hover = std::make_shared<Highlight>();
        hover->group = winrt::make_weak(parts.button);
        hover->border = winrt::make_weak(parts.plate);
        std::weak_ptr<Highlight> weak = hover;
        auto stop = [weak](wf::IInspectable const&,
                           wux::Input::PointerRoutedEventArgs const&) {
            if (g_unloading) return;
            TrackingPass pass;
            if (auto h = weak.lock()) h->Restore();
        };
        auto enter = [weak](wf::IInspectable const& sender,
                            wux::Input::PointerRoutedEventArgs const& args) {
            if (g_unloading) return;
            TrackingPass pass;
            try {
                auto h = weak.lock();
                if (!h) return;
                // Keep the same crop through Explorer's fade on exit. Widening
                // it on exit or mouse release briefly lights all three icons.
                if (args.Pointer().PointerDeviceType() ==
                    winrt::Windows::Devices::Input::PointerDeviceType::Mouse) {
                    h->Enter(sender.try_as<Element>());
                } else {
                    h->Restore();
                }
            } catch (...) {}
        };
        for (auto& slot : slots) {
            if (auto e = slot.element.get()) {
                slot.enter = e.PointerEntered(enter);
                if (directEnabled) DirectTap::Sync(e, slot.direct);
            }
        }
        canceled = parts.button.PointerCanceled(stop);
        exited = parts.button.PointerExited(
            [weak](wf::IInspectable const&, wux::Input::PointerRoutedEventArgs const&) {
                if (g_unloading) return;
                TrackingPass pass;
                try {
                    if (auto h = weak.lock()) h->Leave();
                } catch (...) {}
            });
    }

    void Clear() noexcept {
        Unhook();
        for (auto& slot : slots) {
            try {
                if (auto e = slot.element.get()) {
                    if (SameThickness(e.Margin(), slot.margin) &&
                        !IsBinding(e.ReadLocalValue(Element::MarginProperty())))
                        e.ClearValue(Element::MarginProperty());
                    if (e.MinWidth() == width &&
                        !IsBinding(e.ReadLocalValue(Element::MinWidthProperty())))
                        e.ClearValue(Element::MinWidthProperty());
                }
            } catch (...) {}
        }
        slots.clear();
        width = 0;
    }

    wux::Thickness Offset(Parts const& parts, size_t i) const {
        const auto pad = parts.panel.Padding();
        const auto gap = parts.panel.Spacing();
        return {i ? -gap : -pad.Left, 0,
                i + 1 == parts.slots.size() ? -pad.Right : 0, 0};
    }

    bool Ready(Parts const& parts, double cell) {
        if (!parts.panel || conflict.get() == parts.panel) return false;
        const auto pad = parts.panel.Padding();
        const auto gap = parts.panel.Spacing();
        if (gap < 0 || gap >= cell / 2 || pad.Left < 0 || pad.Right < 0 ||
            pad.Left >= cell / 2 || pad.Right >= cell / 2) return false;
        for (auto const& e : parts.slots) {
            auto it = std::find_if(slots.begin(), slots.end(),
                [&](auto const& slot) { return slot.element.get() == e; });
            if (it != slots.end()) {
                if (IsBinding(e.ReadLocalValue(Element::MarginProperty())) ||
                    IsBinding(e.ReadLocalValue(Element::MinWidthProperty())) ||
                    e.MinWidth() != width || !SameThickness(e.Margin(), it->margin)) {
                    Wh_Log(L"System icon layout changed externally, restoring the tray");
                    conflict = winrt::make_weak(parts.panel);
                    return false;
                }
            } else if (e.MinWidth() != 0 || e.Margin() != wux::Thickness{} ||
                       e.ReadLocalValue(Element::MinWidthProperty()) !=
                           wux::DependencyProperty::UnsetValue() ||
                       e.ReadLocalValue(Element::MarginProperty()) !=
                           wux::DependencyProperty::UnsetValue()) {
                return false;
            }
        }
        return true;
    }

    bool Apply(Parts const& parts, double cell, bool& changed) {
        if (!parts.panel) {
            Clear();
            return true;
        }
        bool same = width == cell && slots.size() == parts.slots.size();
        for (size_t i = 0; same && i < slots.size(); ++i) {
            same = slots[i].element.get() == parts.slots[i] &&
                   SameThickness(slots[i].margin, Offset(parts, i));
        }
        if (same && directEnabled == g_settings.directStatusClicks &&
            hover && hover->group.get() == parts.button &&
            hover->border.get() == parts.plate) {
            if (directEnabled) {
                try {
                    for (size_t i = 0; i < slots.size(); ++i)
                        DirectTap::Sync(parts.slots[i], slots[i].direct);
                } catch (...) {
                    conflict = winrt::make_weak(parts.panel);
                    Clear();
                    return false;
                }
            }
            if (hover->owned &&
                std::abs(hover->lastWidth - parts.button.ActualWidth()) > 0.5) {
                auto item = hover->current.get();
                hover->Restore();
                if (item) hover->Enter(item);
            }
            return true;
        }
        Clear();
        width = cell;
        try {
            for (size_t i = 0; i < parts.slots.size(); ++i) {
                auto const& e = parts.slots[i];
                auto m = Offset(parts, i);
                slots.push_back({winrt::make_weak(e), m});
                // A minimum leaves room for the optional battery text.
                e.MinWidth(cell);
                e.Margin(m);
            }
            Hook(parts);
            changed = true;
        } catch (...) {
            conflict = winrt::make_weak(parts.panel);
            Clear();
            return false;
        }
        return true;
    }
};
} // namespace StatusItems

// The tray heights, margins, keyboard navigation and layout loop breaker
// belong to one specific notification area, never to the dispatcher.
struct TrayLayout {
    StatusItems::Run systemRun;
    wuxc::ItemsPanelTemplate wrapTemplate{nullptr};
    int templateColumns{};

    // Windows can add a chevron for the duration of a tray icon drag.
    // Replacing the panel then destroys the drag source. Adjust only our
    // own grid, and leave an unfamiliar panel alone on a verification pass.
    enum class GridUpdate { Unchanged, Adjusted, Rebuild };

    GridUpdate SetGridColumns(wuxc::ItemsControl const& list, int previous,
                              int columns, int width, int height) noexcept {
        const auto fallback = previous == columns ? GridUpdate::Unchanged
                                                  : GridUpdate::Rebuild;
        // A new panel made from our template starts at its original column
        // count. Recheck the live value while it differs from the template.
        if (previous == columns && templateColumns == columns) {
            return GridUpdate::Unchanged;
        }
        try {
            if (!wrapTemplate || list.ItemsPanel() != wrapTemplate) return fallback;
            auto root = list.ItemsPanelRoot();
            auto grid = root ? root.try_as<wuxc::WrapGrid>() : nullptr;
            if (!grid || grid.ItemWidth() != width || grid.ItemHeight() != height ||
                grid.Orientation() != wuxc::Orientation::Horizontal) {
                return fallback;
            }
            int live = grid.MaximumRowsOrColumns();
            if (live != previous && live != templateColumns) return fallback;
            if (live != columns) {
                grid.MaximumRowsOrColumns(columns);
                return GridUpdate::Adjusted;
            }
            return GridUpdate::Unchanged;
        } catch (...) {
            return fallback;
        }
    }

    int lastStackShape = 0;
    int lastGridShape = 0;

    // Items of the notification area (the chevron, the icon list, the quick
    // settings buttons, the clock) that the mod made one row tall and centred, so
    // their hover and press background keeps the stock shape on a taller taskbar.
    struct TraySlot {
        winrt::weak_ref<wux::FrameworkElement> element;
        wf::IInspectable savedHeight{nullptr};
        wf::IInspectable savedAlignment{nullptr};
    };
    std::vector<TraySlot> traySlots{};

    TraySlot* FindTraySlot(wux::FrameworkElement const& element) {
        for (auto& slot : traySlots) {
            auto tracked = slot.element.get();
            if (tracked && tracked == element) {
                return &slot;
            }
        }
        return nullptr;
    }

    void SetTraySlot(wux::FrameworkElement const& element, double height,
                     wux::VerticalAlignment alignment) {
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
            traySlots.push_back(std::move(slot));
        }
        g_selfSetting = true;
        if (element.Height() != height) {
            element.Height(height);
        }
        if (element.VerticalAlignment() != alignment) {
            element.VerticalAlignment(alignment);
        }
        g_selfSetting = false;
    }

    void ClearTraySlot(wux::FrameworkElement const& element) {
        for (auto it = traySlots.begin(); it != traySlots.end(); ++it) {
            auto tracked = it->element.get();
            if (tracked && tracked == element) {
                g_selfSetting = true;
                PutBackLocalValue(element, wux::FrameworkElement::HeightProperty(),
                                  it->savedHeight);
                PutBackLocalValue(
                    element, wux::FrameworkElement::VerticalAlignmentProperty(),
                    it->savedAlignment);
                g_selfSetting = false;
                traySlots.erase(it);
                return;
            }
        }
    }

    void ClearAllTraySlots() {
        g_selfSetting = true;
        auto old = std::exchange(traySlots, {});
        for (auto& slot : old) {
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
        auto name = element.Name();
        return std::wstring_view(name).starts_with(L"SeparateQuickSettingsXaml");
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
    std::vector<StackedButton> stackedButtons{};
    // The notification icons and system buttons share one grid.
    bool trayGrid{};

    // Margins that change again on every layout pass end explorer with XAML's
    // layout cycle error. Tray changes need a few changing passes a second, so past
    // this many the margins are left as they are for a while and layout settles.
    static constexpr int kMaxStackChangesPerSecond = 30;
    static constexpr ULONGLONG kStackPauseMs = 5000;
    ULONGLONG stackWindowStart{};
    int stackChanges{};
    ULONGLONG stackPausedUntil{};
    // For testers: the counted changes since the last log line.
    ULONGLONG stackLogStart{};
    int stackLogged{};

    bool StackingPaused() {
        return GetTickCount64() < stackPausedUntil;
    }

    // Counts a pass that changed margins.
    void CountStackChange() {
        ULONGLONG now = GetTickCount64();
        stackLogged++;
        if (now - stackLogStart >= 1000) {
            stackLogStart = now;
            Wh_Log(L"Notification area layout changes counted: %d", stackLogged);
            stackLogged = 0;
        }
        if (now - stackWindowStart >= 1000) {
            stackWindowStart = now;
            stackChanges = 0;
        }
        if (++stackChanges >= kMaxStackChangesPerSecond) {
            stackChanges = 0;
            stackPausedUntil = now + kStackPauseMs;
            Wh_Log(L"The notification area layout doesn't settle, leaving it as it"
                   L" is for %d seconds",
                   static_cast<int>(kStackPauseMs / 1000));
        }
    }

    StackedButton* FindStackedButton(wux::FrameworkElement const& element) {
        for (auto& button : stackedButtons) {
            auto tracked = button.element.get();
            if (tracked && tracked == element) {
                return &button;
            }
        }
        return nullptr;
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
        systemRun.Clear();
        trayGrid = false;
        if (stackedButtons.empty()) {
            return;
        }
        auto old = std::exchange(stackedButtons, {});
        for (auto const& button : old) PutBackStackedButton(button);
        Wh_Log(L"Restored notification area margins");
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
    static constexpr int kMaxRebases = 3;
    static constexpr double kWidthSlack = 1.0;
    static constexpr double kMarginSlack = 0.75;

    bool NearThickness(wux::Thickness const& a, wux::Thickness const& b) {
        return std::abs(a.Left - b.Left) < kMarginSlack &&
               std::abs(a.Top - b.Top) < kMarginSlack &&
               std::abs(a.Right - b.Right) < kMarginSlack &&
               std::abs(a.Bottom - b.Bottom) < kMarginSlack;
    }

    // The element's width, as it was last used unless it really changed.
    double NaturalWidth(wux::FrameworkElement const& element) {
        double width = element.ActualWidth();
        // A negative trailing margin can stretch an empty stack to its old
        // width. Measure the content so removing a temporary icon frees space.
        if (ClassNameOf(element) == L"SystemTray.Stack" &&
            wuxm::VisualTreeHelper::GetChildrenCount(element) == 1) {
            auto content = wuxm::VisualTreeHelper::GetChild(element, 0)
                               .try_as<wux::FrameworkElement>();
            if (content && content.Name() == L"Content") {
                width = content.DesiredSize().Width;
            }
        }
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
            stackedButtons.push_back(std::move(button));
            known = &stackedButtons.back();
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
        for (auto it = stackedButtons.begin(); it != stackedButtons.end();) {
            auto element = it->element.get();
            if (element &&
                std::find(keep.begin(), keep.end(), element) != keep.end()) {
                ++it;
                continue;
            }
            PutBackStackedButton(*it);
            it = stackedButtons.erase(it);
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
            return !stackedButtons.empty();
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
                return !stackedButtons.empty();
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
        int& lastShape = lastStackShape;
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
        StatusItems::Parts status;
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
    // of the Separate System Tray Icons mod or the native Quick Settings run.
    // Unknown controls retain their own layout. Never combine both strategies.
    bool PlanTrayGrid(wux::FrameworkElement const& iconList,
                      double cellWidth,
                      std::vector<GridItem>& items,
                      GridShape& shape) {
        items.clear();
        shape = {};
        int rows = g_effectiveRows;
        if (rows < 2 || cellWidth <= 0 || !TrayFullHeightOn() ||
            !g_settings.multirowLayout || !g_settings.trayWrap ||
            (!g_settings.trayExtraWrap && !g_settings.integrateSystemIcons)) {
            return false;
        }
        auto itemsRow = FindTrayItemsRow(iconList);
        if (!itemsRow) {
            return false;
        }
        bool otherMod = false;
        bool standard = true;
        wux::FrameworkElement quick{nullptr};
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
            const double measured = NaturalWidth(child);
            if (!(measured > 0)) continue;
            otherMod = otherMod || IsSeparateTrayButton(child);
            if (name == L"ControlCenterButton" && !quick &&
                ClassNameOf(child) == L"SystemTray.OmniButton") {
                quick = child;
            } else if (name != L"NotifyIconStack" && name != L"MainStack" &&
                       name != L"NonActivatableStack") {
                standard = false;
            }
            double width = measured + base.Left + base.Right;
            // 2 spare pixels, so rounding doesn't cost a cell.
            int span = std::max(
                1, static_cast<int>(std::ceil((width - 2) / cellWidth)));
            items.push_back({child, false, span});
        }
        // The last item of the tray row carries the width of the grid.
        if (!list || items.empty() || items.back().icon) {
            return false;
        }
        if (otherMod) {
            if (!g_settings.trayExtraWrap) {
                return false;
            }
            FindRoomAroundClock(itemsRow, clock, rows, cellWidth, shape);
            PackGrid(items, rows, shape);
        } else {
            auto strip = itemsRow.try_as<wuxc::StackPanel>();
            if (!g_settings.integrateSystemIcons || !standard || !quick ||
                quick != items.back().element || !clock ||
                !strip || strip.Orientation() != wuxc::Orientation::Horizontal ||
                strip.Spacing() != 0 ||
                itemsRow.FlowDirection() != wux::FlowDirection::LeftToRight) {
                return false;
            }
            HIGHCONTRASTW contrast{sizeof(contrast)};
            if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast),
                                       &contrast, 0) ||
                (contrast.dwFlags & HCF_HIGHCONTRASTON) ||
                !shape.status.Read(quick, cellWidth) ||
                !systemRun.Ready(shape.status, cellWidth)) {
                return false;
            }
            // The panel may still have its original padding on this pass.
            auto& tail = items.back();
            tail.span = std::max(tail.span, static_cast<int>(shape.status.slots.size()));
            const auto root = iconList.XamlRoot();
            if (root) {
                rows = RowGeometry::VisibleTrayRows(
                    rows, g_pendingHeightRows, root.Size().Height, g_settings.rowHeight);
            }
            shape.columns = RowGeometry::PlaceTrayRuns(items, rows);
            if (!shape.columns) return false;
        }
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
        bool cellsChanged = false;
        if (!systemRun.Apply(shape.status, cellWidth, cellsChanged)) return false;
        ForgetOtherStacked(keep);

        int rows = g_effectiveRows;
        double rowHeight = g_settings.rowHeight;
        // The width the grid takes in the tray row, and the width of the icon
        // list, which also covers the columns over the clock.
        double gridWidth = shape.columns * cellWidth;
        double listWidth = ListColumns(shape) * cellWidth;
        // The rows above and below the clock only line up with the grid when the
        // grid keeps all the rows.
        if (shape.extra > 0 || shape.status.panel) {
            // Keep sparse native rows on the same boundaries as the apps.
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
            // Let the battery percentage use spare space on the right.
            // The two narrower targets stay on their app icon columns.
            if (item.element == shape.status.button)
                left = item.column * cellWidth + base.Left;
            double down = (item.row - (usedRows - 1) / 2.0) * rowHeight;
            double slotWidth = i == items.size() - 1 ? gridWidth : 0;
            changed |= SetStackedMargin(item.element, base,
                                        {left, base.Top + down,
                                         slotWidth - width - left,
                                         base.Bottom - down});
            RememberWidth(item.element, width);
        }
        trayGrid = true;
        if (changed || cellsChanged) {
            CountStackChange();
        }
        int& lastShape = lastGridShape;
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
            systemRun.Clear();
            // The shared grid is gone, so is the icon list's part in it.
            if (trayGrid) {
                ClearStackedButtons();
            }
            stacked = StackSeparateTrayButtons(itemsRow);
        }
        UpdateStackKeys(iconList, itemsRow, stacked);
        // Move the clock up with Start before the last shrink. On growth,
        // keep it there until the entire centered button will fit. Leave
        // the notification icon grid and Show Desktop alone.
        auto alignment = wux::VerticalAlignment::Center;
        if (wrap && (!stacked || systemRun.width > 0) && oneRow) {
            auto root = iconList.XamlRoot();
            if (g_pendingHeightRows == 1 ||
                (root && !RowGeometry::CenteredTrayFits(
                    root.Size().Height, TargetFrameHeight(), rowHeight))) {
                alignment = wux::VerticalAlignment::Top;
            }
        }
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
                SetTraySlot(child, rowHeight,
                            stacked && FindStackedButton(child)
                                ? wux::VerticalAlignment::Center
                                : alignment);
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
        if (trayGrid ||
            (!next && key != winrt::Windows::System::VirtualKey::Left)) {
            return;
        }
        TrackedElement* entry = nullptr;
        for (size_t i = 0; i < g_tracked.size(); ++i) {
            auto& tracked = g_tracked[i];
            if (!tracked.dead && tracked.kind == ElementKind::TrayItems &&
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
        if (trayGrid ||
            (!fromRight &&
             direction != wux::Input::FocusNavigationDirection::Right)) {
            return;
        }
        TrackedElement* entry = nullptr;
        for (size_t i = 0; i < g_tracked.size(); ++i) {
            auto& tracked = g_tracked[i];
            if (!tracked.dead && tracked.kind == ElementKind::TrayItems &&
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
        if (trayGrid) {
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
        if (systemRun.hover && args.InputDevice() ==
                wux::Input::FocusInputDeviceKind::Keyboard) {
            systemRun.hover->Restore();
        }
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
        if (trayGrid) {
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
        if (trayGrid) {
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
            g_detachUncertain = true;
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
        for (size_t i = 0; i < g_tracked.size(); ++i) {
            auto& tracked = g_tracked[i];
            if (!tracked.dead && tracked.kind == ElementKind::TrayItems &&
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
        if (entry->dead || !stacked || entry->extraKeyToken) {
            return;
        }
        entry->extraRow = winrt::make_weak(itemsRow);
        entry->extraKeyToken = itemsRow.PreviewKeyDown(
            [owner = entry->handle](wf::IInspectable const& sender,
               wux::Input::KeyRoutedEventArgs const& args) {
                if (g_unloading) {
                    return;
                }
                TrackingPass pass;
                try {
                    if (auto row = sender.try_as<wux::FrameworkElement>()) {
                        if (auto e = FindTracked(owner); e && e->tray) {
                            e->tray->OnStackedButtonKeyDown(row, args);
                        }
                    }
                } catch (...) {
                    Wh_Log(L"Tray key error %08X", winrt::to_hresult());
                }
            });
        entry->extraFocusToken = itemsRow.GettingFocus(
            [owner = entry->handle](wux::UIElement const& sender,
               wux::Input::GettingFocusEventArgs const& args) {
                if (g_unloading) {
                    return;
                }
                TrackingPass pass;
                try {
                    if (auto row = sender.try_as<wux::FrameworkElement>()) {
                        if (auto e = FindTracked(owner); e && e->tray) {
                            e->tray->OnStackedButtonsGettingFocus(row, args);
                        }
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
            wrapTemplate = nullptr;
            templateColumns = 0;
            entry.trayRows = 0;
            entry.trayItemHeight = 0;
            entry.baseWidth = 0;
            Wh_Log(L"Tray icons back on one line");
        }
    }

    void Apply(TrackedElement& entry) {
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
        // Include status controls when computing the shared column count.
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
        if (entry.trayRows == 0 || !StackingPaused()) {
            const int width = static_cast<int>(iconWidth);
            const int height = static_cast<int>(itemHeight);
            auto update = entry.trayRows && entry.trayItemHeight == itemHeight
                              ? SetGridColumns(itemsControl, entry.trayRows,
                                               columns, width, height)
                              : GridUpdate::Rebuild;
            if (update == GridUpdate::Rebuild) {
                auto itemsPanel = LoadWrapGridTemplate(columns, width, height);
                if (!itemsPanel) {
                    ApplyTraySlots(element, 0);
                    return;
                }
                g_selfSetting = true;
                itemsControl.ItemsPanel(itemsPanel);
                g_selfSetting = false;
                wrapTemplate = itemsPanel;
                templateColumns = columns;
            }
            entry.trayRows = columns;
            entry.trayItemHeight = itemHeight;
            if (update != GridUpdate::Unchanged) {
                CountStackChange();
                Wh_Log(L"Tray icons in %d columns (%d icons, %d rows), icon slot"
                       L" %.0fx%.0f",
                       columns, shown, rows, entry.baseWidth, itemHeight);
            }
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
};

void ApplyTrayRows(TrackedElement& entry) {
    if (!entry.dead && entry.tray && Taskbars::Ready(entry.element.get())) {
        entry.tray->Apply(entry);
    }
}

void ApplyTrayHost(TrackedElement& entry) {
    if (!TrayFullHeightOn()) {
        return;
    }
    auto host = entry.element.get();
    if (entry.dead || !Taskbars::Ready(host)) {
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
    TrackingPass pass;
    try {
        auto element = sender.try_as<wux::FrameworkElement>();
        if (!element) {
            return;
        }
        TrackedElement* entry = FindTrackedByElement(element);
        if (!entry || !Taskbars::Ready(element)) {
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
    if (auto previous = FindTracked(handle)) {
        if (previous->kind != ElementKind::TrayHost ||
            previous->element.get() == element) {
            return;
        }
        previous->dead = true;
        g_removalsPending = true;
    }

    RememberCurrentThread();

    g_tracked.emplace_back();
    auto& entry = g_tracked.back();
    entry.handle = handle;
    entry.kind = kind;
    entry.element = winrt::make_weak(element);

    try {
        if (kind == ElementKind::Frame || kind == ElementKind::Inner) {
            auto callback = wux::DependencyPropertyChangedCallback(
                &OnTrackedPropertyChanged);
            entry.heightToken = element.RegisterPropertyChangedCallback(
                wux::FrameworkElement::HeightProperty(), callback);
            entry.maxHeightToken = element.RegisterPropertyChangedCallback(
                wux::FrameworkElement::MaxHeightProperty(), callback);
        } else if (kind == ElementKind::Repeater) {
            entry.layout = std::make_unique<RowLayout>();
            if (auto list = element.try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>()) {
                entry.preparedToken = list.ElementPrepared([handle](auto const&, auto const& args) {
                    if (g_unloading || g_effectiveRows <= 1 || !g_settings.multirowLayout) return;
                    TrackingPass pass;
                    try {
                        auto app = args.Element().template try_as<wux::FrameworkElement>();
                        if (app && ClassNameOf(app) == L"Taskbar.TaskListButton") {
                            if (auto tracked = FindTracked(handle); tracked && tracked->layout) {
                                if (!tracked->layout->verified) {
                                    Taskbars::Later();
                                    return;
                                }
                                SetOneRowHeight(*tracked->layout, app, g_settings.rowHeight);
                            }
                        }
                    } catch (...) {}
                });
            }
            entry.layoutUpdatedToken = element.LayoutUpdated(
                [handle](wf::IInspectable const&, wf::IInspectable const&) {
                    if (g_unloading || g_inArrangeRows) {
                        return;
                    }
                    TrackingPass pass;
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
            entry.tray = std::make_unique<TrayLayout>();
            entry.previewKeyToken = element.PreviewKeyDown(
                [handle](wf::IInspectable const& sender,
                   wux::Input::KeyRoutedEventArgs const& args) {
                    if (g_unloading) {
                        return;
                    }
                    TrackingPass pass;
                    try {
                        if (auto list = sender.try_as<wux::FrameworkElement>()) {
                            if (auto e = FindTracked(handle); e && e->tray) {
                                e->tray->OnTrayIconsPreviewKeyDown(list, args);
                            }
                        }
                    } catch (...) {
                        Wh_Log(L"Tray key error %08X", winrt::to_hresult());
                    }
                });
            entry.gettingFocusToken = element.GettingFocus(
                [handle](wux::UIElement const& sender,
                   wux::Input::GettingFocusEventArgs const& args) {
                    if (g_unloading) {
                        return;
                    }
                    TrackingPass pass;
                    try {
                        if (auto list = sender.try_as<wux::FrameworkElement>()) {
                            if (auto e = FindTracked(handle); e && e->tray) {
                                e->tray->OnTrayIconsGettingFocus(list, args);
                            }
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
                    TrackingPass pass;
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

    } catch (...) {
        entry.dead = true;
        g_removalsPending = true;
        throw;
    }
    if (entry.dead) return;
    TrackedElement& added = entry;

    if (kind == ElementKind::Frame || kind == ElementKind::Inner) {
        ApplyHeight(added);
    } else if (kind == ElementKind::Repeater) {
        Taskbars::Later();
    } else if (kind == ElementKind::Icon) {
        ApplyIcon(added);
    } else if (kind == ElementKind::TrayHost) {
        ApplyTrayHost(added);
    } else if (kind == ElementKind::TrayItems) {
        ApplyTrayRows(added);
    }
}

void UntrackEntry(TrackedElement& entry, bool restore) {
    if (std::exchange(entry.detached, true)) return;
    entry.dead = true;
    Taskbars::Forget(entry);
    if (entry.kind == ElementKind::Repeater) {
        Indicators::ForgetList(entry.handle);
        if (entry.layout) {
            entry.layout->face.reset();
            entry.layout->searchColumn.reset();
            entry.layout->trayHold.reset();
            entry.layout->startInset.reset();
            ClearRowTransforms(*entry.layout);
        }
    } else if (entry.tray) {
        entry.tray->DetachStackKeys(entry);
        entry.tray->ClearStackedButtons();
        entry.tray->ClearAllTraySlots();
    }
    entry.motion.reset();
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
        if (entry.preparedToken) {
            if (auto list = element.try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>()) {
                list.ElementPrepared(entry.preparedToken);
            }
            entry.preparedToken = {};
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
        g_detachUncertain = true;
        Wh_Log(L"Untrack error %08X", winrt::to_hresult());
    }
    entry.heightToken = 0;
    entry.maxHeightToken = 0;
    entry.layoutUpdatedToken = {};
    entry.previewKeyToken = {};
    entry.gettingFocusToken = {};
    if (restore) {
        RestoreSaved(entry, element);
        entry.rowsApplied = false;
    }
}

void ForgetHandle(InstanceHandle handle) {
    if (auto entry = FindTracked(handle)) {
        entry->dead = true;
        g_removalsPending = true;
    }
}

TrackingPass::~TrackingPass() {
    if (g_trackingDepth == 1 && g_removalsPending) {
        // Keep one pass open throughout revocation. A revoker may retire
        // another object, including one earlier in the collection.
        while (std::exchange(g_removalsPending, false)) {
            for (size_t i = 0; i < g_tracked.size(); ++i) {
                auto& entry = g_tracked[i];
                if (!entry.dead || entry.detached) continue;
                try {
                    UntrackEntry(entry, false);
                } catch (...) {
                    g_detachUncertain = true;
                }
                // Drop WinRT references here, before deque compaction.
                TrackedElement retired = std::move(entry);
                entry.dead = entry.detached = true;
            }
        }
        std::erase_if(g_tracked, [](auto const& e) { return e.dead; });
    }
    --g_trackingDepth;
    g_selfSetting = previousSetting;
}

// Tray parents and the icon list have address-based handles. The tray host
// is weak too, as its diagnostics handle can be released before a Remove
// report. Retire expired entries before a replacement uses the same address.
void PruneExpiredTrayParents() {
    for (size_t i = 0; i < g_tracked.size(); ++i) {
        auto& entry = g_tracked[i];
        if (!entry.dead &&
            (entry.trayParent || entry.kind == ElementKind::TrayItems ||
             entry.kind == ElementKind::TrayHost) &&
            !entry.element.get()) {
            ForgetHandle(entry.handle);
        }
    }
}

// Re-applies the current settings to everything tracked on this thread.
void WINAPI ApplyAllForCurrentThread(PVOID) {
    if (g_unloading) return;
    TrackingPass pass;
    try {
        PruneExpiredTrayParents();
        Indicators::Refresh();
        for (size_t i = 0; i < g_tracked.size(); ++i) {
            auto& entry = g_tracked[i];
            if (entry.dead) continue;
            switch (entry.kind) {
                case ElementKind::Frame:
                case ElementKind::Inner:
                    ApplyHeight(entry);
                    break;
                case ElementKind::Icon:
                    ApplyIcon(entry);
                    break;
                case ElementKind::Repeater:
                    if (!entry.layout || !entry.layout->verified) break;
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
            if (g_tracked[i].dead) continue;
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

// Always called after the originating diagnostics/layout callback returns.
// Only the first few frames of a new island get a bounded warm-up retry.
// An unfamiliar template never acquires a height or input surface.
void Taskbars::Check() {
    bool changed = false;
    auto now = GetTickCount64();
    for (size_t i = 0; i < g_tracked.size(); ++i) {
        auto& entry = g_tracked[i];
        if (entry.dead || !entry.layout) continue;
        if (entry.layout->verified) {
            auto& layout = *entry.layout;
            if (auto column = layout.searchColumn; column && column->measureDue) {
                if (column->measureDue > now) {
                    Later(column->measureDue - now);
                } else {
                    column->measureDue = 0;
                    if (auto button = column->launcher.get()) {
                        if (auto panel = SearchFace::FindPanel(button)) panel.InvalidateMeasure();
                        button.InvalidateMeasure();
                    }
                    if (auto e = entry.element.get(); Ready(e)) e.InvalidateMeasure();
                }
            }
            if (auto face = layout.face; face && face->watching) face->RefreshPrompt();
            if (auto face = layout.face; face && face->textDue) {
                if (face->textDue > now) {
                    Later(face->textDue - now);
                } else {
                    face->textDue = 0;
                    if (auto e = entry.element.get(); Ready(e)) e.InvalidateArrange();
                }
            }
            if (layout.settleDue > now) {
                Later(layout.settleDue - now);
            } else if (layout.settleDue) {
                layout.settleDue = 0;
                if (auto e = entry.element.get(); Ready(e)) {
                    layout.settleOnce = true;
                    e.InvalidateArrange();
                }
            }
            continue;
        }
        if (entry.layout->nextProbe > now) {
            if (entry.layout->probes <= 12) Later(entry.layout->nextProbe - now);
            continue;
        }
        if (Recognize(entry)) {
            changed = true;
        } else {
            auto& layout = *entry.layout;
            const int attempt = ++layout.probes;
            const ULONGLONG delay = attempt <= 4 ? 20 * attempt :
                                    attempt <= 10 ? 250 : 2000;
            layout.nextProbe = now + delay;
            if (attempt <= 12) Later(delay);
            if (attempt == 13) {
                Wh_Log(L"Unrecognized taskbar structure, leaving native layout in place");
            }
        }
    }

    for (auto it = frames.begin(); it != frames.end();) {
        auto expires = it->second.retireAt;
        if (!expires || expires > now) {
            if (expires) Later(expires - now);
            ++it;
            continue;
        }
        auto removed = std::move(it->second);
        it = frames.erase(it);
        auto content = removed.content.get();
        bool replaced = false;
        for (auto const& [_, current] : frames) {
            if (current.window == removed.window && !current.retireAt) {
                replaced = true;
                break;
            }
        }
        if (!replaced) {
            std::lock_guard guard(windowsMutex);
            auto w = windows.find(removed.window);
            if (w != windows.end() && w->second == removed.bridge) windows.erase(w);
        }
        if (!Ready(removed.window)) WithdrawBarWindows(removed.window);
        // Restore just this root. A second display or a replacement list
        // on the same dispatcher must keep its own settings.
        if (content) {
            for (size_t i = 0; i < g_tracked.size(); ++i) try {
                auto& item = g_tracked[i];
                if (item.dead) continue;
                auto e = item.element.get();
                auto root = e ? e.XamlRoot() : nullptr;
                if (!root || root.Content() != content || Ready(e)) continue;
                if (item.layout) {
                    Indicators::ForgetList(item.handle);
                    item.motion.reset();
                    UndoRows(item);
                    item.layout->face.reset();
                    item.layout->searchColumn.reset();
                    item.layout->trayHold.reset();
                    item.layout->targetRows = 0;
                    item.layout->startInset.reset();
                    item.layout->settleOnce = false;
                    item.layout->reflowUntil = item.layout->settleDue = 0;
                    item.layout->verified = false;
                    item.layout->probes = 0;
                    item.layout->nextProbe = 0;
                }
                if (item.tray) ForgetHandle(item.handle);
                RestoreSaved(item, e);
                item.rowsApplied = false;
            } catch (...) {}
        }
        changed = true;
    }

    if (changed && !g_unloading) {
        StartBarWindows();
        ApplyAllForCurrentThread(nullptr);
        RequestTaskbarRecalc(true);
    }
}

void WINAPI RestoreAllForCurrentThread(PVOID) {
    if (g_trackingDepth) {
        // A nested message pump interrupted a XAML write. Never free
        // storage belonging to its suspended caller.
        winrt::throw_hresult(RPC_E_CALL_REJECTED);
    }
    TrackingPass pass;
    Taskbars::Stop();
    Indicators::Restore();
    for (size_t i = 0; i < g_tracked.size(); ++i) {
        try {
            UntrackEntry(g_tracked[i], /*restore=*/true);
        } catch (...) {
            g_detachUncertain = true;
            Wh_Log(L"Restore error %08X", winrt::to_hresult());
        }
    }
    // std::exchange frees the memory too, clear() would keep it.
    std::exchange(g_tracked, {});
    std::exchange(g_lastPassStop, {});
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
        PruneExpiredTrayParents();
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

// Replacing a site cannot block the UI waiting for Advise. Whichever
// side sees both completion and retirement owns the one disconnect.
class WatchSubscription {
    enum class State { Pending, Active, Failed, Retired };
    std::atomic<State> state{State::Pending};

   public:
    bool Complete(bool needsDisconnect) {
        State expected = State::Pending;
        return !state.compare_exchange_strong(
                   expected, needsDisconnect ? State::Active : State::Failed) &&
               expected == State::Retired && needsDisconnect;
    }
    bool Retire() { return state.exchange(State::Retired) == State::Active; }
    bool Retired() const { return state == State::Retired; }
};

class VisualTreeWatcher
    : public winrt::implements<VisualTreeWatcher,
                               IVisualTreeServiceCallback2,
                               winrt::non_agile> {
   public:
    VisualTreeWatcher(winrt::com_ptr<IUnknown> site);
    void StartWatching();
    void Retire() {
        if (m_subscription.Retire()) Disconnect();
    }
    bool Detached() const { return !m_disconnectFailed; }
    std::vector<DWORD> GetCallbackThreadIds();
    winrt::com_ptr<IXamlDiagnosticsTestHooks> TestHooks() {
        return m_testHooks;
    }

   private:
    void RecordCallbackThread();
    WatchSubscription m_subscription;
    std::atomic<bool> m_disconnectFailed{false};
    void Disconnect() noexcept;
    void FinishAdvise(bool success);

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
// stop for kDiagReleaseDelayMs. Windows can stop reporting removals for
// released handles. Keep tracked handles until removal, except for the
// weak tray host lookup in FlushDiagReleases.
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
        // TrayHost only discovers the icon list. Its callbacks and saved
        // properties belong to a separate TrayItems entry. Keeping the
        // diagnostics host alive retains old panels across row changes.
        auto tracked = final ? nullptr : FindTracked(handle);
        if (tracked && tracked->kind != ElementKind::TrayHost) {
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
    Taskbars::sources.clear();
    if (g_diagReleaseTimer) {
        try {
            g_diagReleaseTimer.Stop();
            g_diagReleaseTimer.Tick(g_diagReleaseTimerToken);
        } catch (...) {
            g_detachUncertain = true;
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
// XAML may call back through a raw pointer. Retain replaced watchers
// until their worker has exited and their UI threads have drained.
[[clang::no_destroy]] std::vector<winrt::com_ptr<VisualTreeWatcher>> g_retiredWatchers;
std::atomic<int> g_watcherDepth{0};

VisualTreeWatcher::VisualTreeWatcher(winrt::com_ptr<IUnknown> site)
    : m_xamlDiagnostics(site.as<IXamlDiagnostics>()) {
    HRESULT hooksResult = m_xamlDiagnostics->QueryInterface(
        IID_IXamlDiagnosticsTestHooks, m_testHooks.put_void());
    if (FAILED(hooksResult)) {
        Wh_Log(L"IXamlDiagnosticsTestHooks unavailable %08X, element "
               L"references are kept",
               hooksResult);
    }
}

// Called with g_adviseThreadsMutex held, after publishing the watcher.
void VisualTreeWatcher::StartWatching() {
    // Calling AdviseVisualTreeChange from this thread can hang, the Styler
    // calls it from a new thread for that reason. The thread holds a
    // reference from before it starts, so a quick failure can't release the
    // watcher before the reference is taken.
    g_adviseThreads.reserve(g_adviseThreads.size() + 1);
    AddRef();
    HANDLE thread = CreateThread(
        nullptr, 0,
        [](LPVOID lpParam) -> DWORD {
            auto watcher = reinterpret_cast<VisualTreeWatcher*>(lpParam);
            HRESULT hr;
            try {
                auto service =
                    watcher->m_xamlDiagnostics.as<IVisualTreeService3>();
                g_reportCompositionDiagAsDisabled = true;
                hr = service->AdviseVisualTreeChange(watcher);
            } catch (...) {
                hr = winrt::to_hresult();
            }
            g_reportCompositionDiagAsDisabled = false;
            watcher->FinishAdvise(SUCCEEDED(hr));
            watcher->Release();
            if (FAILED(hr)) {
                Wh_Log(L"AdviseVisualTreeChange failed %08X", hr);
            }
            return 0;
        },
        this, 0, nullptr);
    if (thread) {
        g_adviseThreads.push_back(thread);
    } else {
        Wh_Log(L"Advise thread creation failed %u", GetLastError());
        FinishAdvise(false);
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

void VisualTreeWatcher::FinishAdvise(bool success) {
    // Even on a failure, be conservative if XAML already called us.
    if (!success) {
        std::lock_guard guard(m_callbackThreadIdsMutex);
        success = !m_callbackThreadIds.empty();
    }
    if (m_subscription.Complete(success)) Disconnect();
}

void VisualTreeWatcher::Disconnect() noexcept {
    HRESULT hr;
    try {
        hr = m_xamlDiagnostics.as<IVisualTreeService3>()
                 ->UnadviseVisualTreeChange(this);
    } catch (...) {
        hr = winrt::to_hresult();
    }
    if (FAILED(hr)) {
        m_disconnectFailed = true;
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
    CallbackFrame frame(g_watcherDepth);
    try { RecordCallbackThread(); } catch (...) {
        g_detachUncertain = true;
        return S_OK;
    }
    if (g_unloading) return S_OK;

    // Every reported element on every thread, see QueueDiagRelease.
    if (mutationType == Add) {
        QueueDiagRelease(element.Handle);
        QueueDiagRelease(relation.Parent);
    } else if (mutationType == Remove) {
        QueueDiagRelease(element.Handle);
    }

    // A replaced watcher can still report elements from its initial walk.
    // Release their references above, but don't change the current layout.
    if (m_subscription.Retired()) return S_OK;
    if (mutationType == Add) {
        // Cheap filter on the type and name before any runtime object work.
        std::wstring_view type = element.Type ? element.Type : L"";
        std::wstring_view name = element.Name ? element.Name : L"";
        if (type == L"Windows.UI.Xaml.Hosting.DesktopWindowXamlSource") {
            wf::IInspectable source;
            if (SUCCEEDED(m_xamlDiagnostics->GetIInspectableFromHandle(
                    element.Handle,
                    reinterpret_cast<::IInspectable**>(winrt::put_abi(source))))) {
                Taskbars::Observe(element.Handle, source);
            }
            return S_OK;
        }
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
            TrackingPass pass;
            OnElementAdded(element.Handle, frameworkElement, element.Type);
        }
    } else if (mutationType == Remove) {
        Taskbars::sources.erase(element.Handle);
        if (!g_tracked.empty()) {
            TrackingPass pass;
            ForgetHandle(element.Handle);
        }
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
    CallbackFrame frame(g_watcherDepth);
    try { RecordCallbackThread(); } catch (...) { g_detachUncertain = true; }
    return S_OK;
}

// Separate TAP identity for the Andkon build.
static constexpr CLSID CLSID_TaskbarRowsTAP = {
    0x9cf50ac1, 0x7235, 0x40d8,
    {0x8b, 0x5f, 0x20, 0xca, 0xcb, 0x6a, 0xb0, 0x08}};

class TaskbarRowsTAP : public winrt::implements<TaskbarRowsTAP,
                                                IObjectWithSite,
                                                winrt::non_agile> {
   public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* pUnkSite) override try {
        CallbackFrame frame(g_watcherDepth);
        site.copy_from(pUnkSite);
        winrt::com_ptr<VisualTreeWatcher> next, previous;
        if (site) {
            // Balance InitializeXamlDiagnosticsEx even during shutdown.
            FreeLibrary(GetCurrentModuleHandle());
            if (g_unloading) return S_OK;
            next = winrt::make_self<VisualTreeWatcher>(site);
        }
        {
            // No new workers can escape the final JoinAdviseThreads.
            std::lock_guard guard(g_adviseThreadsMutex);
            if (g_unloading) return S_OK;
            g_retiredWatchers.reserve(g_retiredWatchers.size() + 1);
            previous = ExchangeVisualTreeWatcher(next);
            if (previous) g_retiredWatchers.push_back(previous);
        }
        if (previous) previous->Retire();
        if (next) {
            std::lock_guard guard(g_adviseThreadsMutex);
            if (!g_unloading && GetVisualTreeWatcher().get() == next.get())
                next->StartWatching();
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

HWND FindAnyWindowOrMessageWindowOfThread(DWORD threadId);

// A terminated thread has no live XAML delegates. An id belonging to a
// different process has been reused. On access errors assume it is live.
bool ThreadMayHaveCallbacks(DWORD id) {
    HANDLE thread = OpenThread(SYNCHRONIZE | THREAD_QUERY_LIMITED_INFORMATION,
                               FALSE, id);
    if (!thread) return GetLastError() != ERROR_INVALID_PARAMETER;
    DWORD pid = GetProcessIdOfThread(thread);
    bool live = (!pid || pid == GetCurrentProcessId()) &&
                WaitForSingleObject(thread, 0) != WAIT_OBJECT_0;
    CloseHandle(thread);
    return live;
}

// One retry budget per process, not a fresh timeout for every UI thread.
// Existing in-flight stack arguments must still outlive the call.
constexpr ULONGLONG kCleanupRetryMs = 10000;

template <typename Work>
bool ReachUiThread(DWORD id, ULONGLONG deadline, Work work) {
    for (int attempt = 1; ; ++attempt) {
        HWND hwnd = FindAnyWindowOrMessageWindowOfThread(id);
        DWORD pid = 0;
        if (hwnd && GetWindowThreadProcessId(hwnd, &pid) == id &&
            pid == GetCurrentProcessId() && work(hwnd)) return true;
        if (!ThreadMayHaveCallbacks(id)) return true;
        if (!deadline || id == GetCurrentThreadId() ||
            (attempt >= 3 && GetTickCount64() >= deadline)) {
            Wh_Log(L"Cannot reach live UI thread %u", id);
            return false;
        }
        Sleep(100);
    }
}

bool DrainFrames(const std::atomic<int>& depth, ULONGLONG deadline) {
    while (depth.load()) {
        if (GetTickCount64() >= deadline) return false;
        // Keep answering synchronous calls while another thread unwinds.
        if (MsgWaitForMultipleObjects(0, nullptr, FALSE, 10, QS_SENDMESSAGE)
                == WAIT_OBJECT_0) {
            MSG msg;
            PeekMessage(&msg, nullptr, 0, 0, PM_NOREMOVE);
        }
    }
    return true;
}

bool FinishUiCallbacks(const std::atomic<int>& depth, ULONGLONG deadline) {
    if (!DrainFrames(depth, deadline) || !DrainFrames(g_dispatchDepth, deadline))
        return false;
    std::vector<DWORD> ids;
    {
        std::lock_guard guard(g_fenceLock);
        ids.swap(g_fenceThreads);
    }
    for (DWORD id : ids) {
        if (id == GetCurrentThreadId()) continue;
        if (!ReachUiThread(id, deadline, [](HWND hwnd) {
                return SendMessageTimeout(hwnd, WM_NULL, 0, 0,
                      SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT, 1000, nullptr) != 0;
            })) return false;
    }
    std::lock_guard guard(g_fenceLock);
    return g_fenceThreads.empty() && !depth && !g_dispatchDepth;
}

bool RunOnTrackedThreads(RunFromWindowThreadProc_t proc, ULONGLONG deadline = 0) {
    bool ok = true;
    std::vector<DWORD> threads;
    {
        std::lock_guard<std::mutex> lock(g_threadsMutex);
        threads = g_trackedThreads;
    }
    for (DWORD id : threads) {
        ok &= ReachUiThread(id, deadline, [&](HWND hwnd) {
            return RunFromWindowThread(hwnd, proc, nullptr);
        });
    }
    return ok;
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
// One thin owned window per horizontal taskbar. Only this edge takes
// input. Native Start, Search, Task View, the tray and the clock retain
// their normal click targets everywhere below it.
// If an interrupted unload left a class instance from a previous
// generation, never reuse or destroy a window owned by that module.
bool IsOurWindow(HWND hwnd) {
    auto module = GetCurrentModuleHandle();
    return hwnd && module &&
        reinterpret_cast<HMODULE>(GetClassLongPtr(hwnd, GCLP_HMODULE)) == module;
}
constexpr WCHAR kBackingClass[] = L"AndkonTaskbarRowFill";
constexpr UINT kUpdateFill = WM_APP + 23;

HWND BackingFor(HWND bar) {
    HWND child = nullptr;
    while ((child = FindWindowEx(bar, child, kBackingClass, nullptr))) {
        if (IsOurWindow(child)) return child;
    }
    return nullptr;
}

constexpr BYTE kGripAlpha = 1;
constexpr UINT kGripTimer = 1;
constexpr UINT kShrinkTimer = 2;
constexpr UINT kAlignGrip = WM_APP + 17;
constexpr WCHAR kGripClassName[] = L"AndkonTaskbarRowsGrip";

struct GripState {
    HWND owner = nullptr;
    int startY = 0;
    int rowPx = 0;
    int startRows = 0;
    bool atBottom = true;
    bool dragging = false;
    bool timerFilter = false;
    bool tracking = false;
    HWND compact = nullptr;
    DWORD compactPid = 0;
    LONG panelTop = 0, lastEdge = 0;
    bool docked = false;
    int attempts = 0;
    int shrinkPending = 0;
    int shrinkStage = 0;
    HWND fill = nullptr;
    int fillTop = 0;
    ULONGLONG fillUntil = 0;
    ULONGLONG settled = 0;
    ULONGLONG lastRaise = 0;
};

bool IsShellBar(HWND hwnd) {
    DWORD pid = 0;
    WCHAR name[48]{};
    return hwnd && GetWindowThreadProcessId(hwnd, &pid) &&
           pid == GetCurrentProcessId() &&
           GetClassName(hwnd, name, ARRAYSIZE(name)) &&
           (!_wcsicmp(name, L"Shell_TrayWnd") ||
            !_wcsicmp(name, L"Shell_SecondaryTrayWnd"));
}

// Switching from the icon to the wide launcher clears an open query,
// leaving a cloaked SearchHost with keyboard focus. Postpone the width
// change until that opening is over. Never access text or change focus.
bool VisibleCompact(HWND panel, HWND bar, RECT& popup, RECT& bounds) {
    DWORD cloaked = 0;
    MONITORINFO mi{sizeof(mi)};
    auto monitor = MonitorFromWindow(bar, MONITOR_DEFAULTTONULL);
    return monitor && panel == GetForegroundWindow() && IsWindowVisible(panel) &&
           MonitorFromWindow(panel, MONITOR_DEFAULTTONULL) == monitor &&
           GetMonitorInfo(monitor, &mi) && GetWindowRect(bar, &bounds) &&
           std::abs(bounds.bottom - mi.rcMonitor.bottom) <= 2 &&
           GetWindowRect(panel, &popup) && popup.top >= mi.rcMonitor.top &&
           popup.bottom <= mi.rcMonitor.bottom + 2 &&
           SUCCEEDED(DwmGetWindowAttribute(panel, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
           !cloaked;
}

void HoldCompact(GripState& state) {
    HWND panel = GetForegroundWindow();
    WCHAR name[48]{};
    RECT popup{}, bounds{};
    if (!state.tracking || g_compactSearchBar || !panel ||
        !GetClassNameW(panel, name, ARRAYSIZE(name)) ||
        _wcsicmp(name, L"Windows.UI.Core.CoreWindow") ||
        !VisibleCompact(panel, state.owner, popup, bounds) ||
        !g_settings.fitSearch || !SearchFace::WantsBox()) return;
    const auto anchor = reinterpret_cast<UINT_PTR>(GetProp(state.owner, SearchFace::kAnchor));
    if (std::abs(popup.bottom - bounds.top) > 2 &&
        (!(anchor & SearchFace::kCompact) || std::abs(popup.bottom - bounds.bottom) > 2)) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(panel, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return;
    WCHAR path[MAX_PATH]{};
    DWORD size = ARRAYSIZE(path);
    BOOL ok = QueryFullProcessImageNameW(process, 0, path, &size);
    CloseHandle(process);
    const auto* base = ok ? wcsrchr(path, L'\\') : nullptr;
    HWND empty = nullptr;
    if (!base || _wcsicmp(base + 1, L"SearchHost.exe") ||
        !g_compactSearchBar.compare_exchange_strong(empty, state.owner)) return;
    state.compact = panel;
    state.compactPid = pid;
    state.panelTop = popup.top;
    state.docked = std::abs(popup.bottom - bounds.bottom) <= 2;
    state.lastEdge = bounds.top;
    state.attempts = 0;
}

void ReleaseCompact(GripState& state) {
    if (std::exchange(state.compact, nullptr)) g_compactSearchBar = nullptr;
}

// Give Search time to shrink its results as the new rows arrive.
// The existing grip timer checks the actual height, including reversals.
bool CheckCompact(GripState& state, int growTo = 0) {
    HWND panel = state.compact;
    RECT popup{}, bounds{};
    DWORD pid = 0;
    if (g_settings.fitSearch && g_settings.multirowLayout &&
        GetWindowThreadProcessId(panel, &pid) && pid == state.compactPid &&
        VisibleCompact(panel, state.owner, popup, bounds) &&
        (state.docked || popup.top == state.panelTop || std::abs(popup.bottom - bounds.bottom) <= 2)) {
        // The docked editor owns its own bounds. Only hold the width
        // until this opening ends to avoid a query-clearing template switch.
        if (std::abs(popup.bottom - bounds.bottom) <= 2) {
            state.docked = true;
            if (GetProp(state.owner, SearchFace::kAnchor)) return true;
            ReleaseCompact(state);
            return false;
        }
        // A failed dock moves the same query back above the bar. Adopt
        // its new top once, keeping the compact template until dismissal.
        if (std::exchange(state.docked, false)) {
            state.panelTop = popup.top;
            state.attempts = 0;
        }
        // A timer tick can precede the shell resize, even after button
        // release. Leave room for both the current and committed heights.
        int rows = growTo ? growTo : g_effectiveRows.load();
        UINT dpi = GetDpiForWindow(state.owner);
        int rowPx = MulDiv(g_settings.rowHeight, dpi ? dpi : 96, 96);
        LONG edge = std::min<LONG>(bounds.top, bounds.bottom - rows * rowPx);
        // An asynchronous request can be accepted and then ignored.
        // Verify actual bounds even after success. Let the normal layout
        // take over if the panel resists adjustment at this height.
        if (std::exchange(state.lastEdge, edge) != edge) state.attempts = 0;
        if (std::abs(popup.bottom - edge) <= 2) return true;
        if (edge - popup.top >= MulDiv(220, GetDpiForWindow(panel), 96) &&
            ++state.attempts <= 3 && SetWindowPos(panel, nullptr, 0, 0,
            popup.right - popup.left, edge - popup.top,
            SWP_ASYNCWINDOWPOS | SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER |
            SWP_NOOWNERZORDER)) return true;
    }
    ReleaseCompact(state);
    return false;
}

bool GetVisibleEdge(HWND bar, RECT& edge, bool& bottom) {
    if (g_unloading || !g_settings.edgeResizeEnabled || !IsWindowVisible(bar) ||
        !(GetWindowLongPtr(bar, GWL_EXSTYLE) & WS_EX_TOPMOST) ||
        !Taskbars::Ready(bar)) {
        return false;
    }
    RECT rect{};
    MONITORINFO info{sizeof(info)};
    if (!GetWindowRect(bar, &rect) ||
        !GetMonitorInfo(MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST), &info)) {
        return false;
    }
    int dpi = GetDpiForWindow(bar);
    int grip = MulDiv(g_settings.edgeResizeGripPixels, dpi ? dpi : 96, 96);
    // Don't consume Explorer's auto-hide reveal strip or catch a sliding bar.
    const auto& m = info.rcMonitor;
    RowGeometry::Bounds hit{};
    if (!RowGeometry::VisibleEdge({rect.left, rect.top, rect.right, rect.bottom},
                                  {m.left, m.top, m.right, m.bottom}, grip,
                                  hit, bottom)) return false;
    edge = {hit.left, hit.top, hit.right, hit.bottom};
    return true;
}

bool IsFullscreenWindowOnTaskbarMonitor(HWND hTaskbarWnd) {
    HWND foreground = GetForegroundWindow();
    // With auto-hide the work area is the whole screen, so a maximized window
    // covers the monitor too. That isn't a full screen app.
    if (!foreground || foreground == hTaskbarWnd) {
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
    if (IsZoomed(foreground) &&
        EqualRect(&monitorInfo.rcWork, &monitorInfo.rcMonitor) &&
        (GetWindowLongPtr(foreground, GWL_STYLE) & WS_CAPTION) == WS_CAPTION) {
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

void UpdateGrip(HWND hwnd, GripState& state) {
    if (state.dragging) {
        return;
    }
    RECT edge{}, now{};
    bool bottom = true;
    bool shown = IsWindowVisible(hwnd) != FALSE;
    if (!GetVisibleEdge(state.owner, edge, bottom) ||
        IsFullscreenWindowOnTaskbarMonitor(state.owner)) {
        if (shown) ShowWindow(hwnd, SW_HIDE);
        return;
    }
    GetWindowRect(hwnd, &now);
    bool moved = !EqualRect(&now, &edge);
    bool raise = !shown;
    ULONGLONG tick = GetTickCount64();
    if (!raise && tick - state.lastRaise >= 1000) {
        state.lastRaise = tick;
        raise = !IsGripAboveTaskbar(hwnd, state.owner);
    }
    if (moved && GetProp(state.owner, SearchFace::kAnchor)) SearchFace::NotifyEditor();
    if (moved || raise) {
        SetWindowPos(hwnd, HWND_TOPMOST, edge.left, edge.top,
                     edge.right - edge.left, edge.bottom - edge.top,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER | (shown ? 0 : SWP_SHOWWINDOW) |
                         (raise ? 0 : SWP_NOZORDER));
    }
}

std::atomic<int> g_activeDragCallbacks{0};
LRESULT CALLBACK DragTimer(HWND bar, UINT msg, WPARAM w, LPARAM l,
                           UINT_PTR id, DWORD_PTR) {
    ++g_activeDragCallbacks;
    // Explorer's hide check can fire while the pointer is just beyond the
    // old edge, before the next row has snapped into place. Leave its timer
    // running so Explorer makes its own decision on the next tick.
    constexpr UINT_PTR kTrayHideTimer = 2;
    HWND grip = reinterpret_cast<HWND>(id);
    if (!g_unloading && msg == WM_TIMER && w == kTrayHideTimer && !l &&
        GetCapture() == grip && GetWindow(grip, GW_OWNER) == bar) {
        --g_activeDragCallbacks;
        return 0;
    }
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(bar, DragTimer, id);
    LRESULT result = DefSubclassProc(bar, msg, w, l);
    --g_activeDragCallbacks;
    return result;
}

void EndTimerFilter(HWND hwnd, GripState& state) {
    if (!state.timerFilter) return;
    state.timerFilter = false;
    if (!RemoveWindowSubclass(state.owner, DragTimer, reinterpret_cast<UINT_PTR>(hwnd)) &&
        IsWindow(state.owner)) {
        g_detachUncertain = true;
    }
}

void FinishDrag(HWND hwnd, GripState& state) {
    if (!state.dragging) return;
    state.dragging = false;
    EndTimerFilter(hwnd, state);
    if (GetCapture() == hwnd) ReleaseCapture();
    if (!g_unloading) {
        const int rows = state.shrinkPending ? state.shrinkPending : g_effectiveRows.load();
        if (rows != state.startRows) {
            Wh_SetIntValue(L"EdgeResizeRows", rows);
        }
        // Reconcile a rapid final step even if the mouse was released before
        // Explorer accepted the last geometry update.
        RECT bounds{};
        if (!state.shrinkPending && (!GetWindowRect(state.owner, &bounds) ||
            std::abs(bounds.bottom - bounds.top - rows * state.rowPx) > 1))
            RequestTaskbarRecalc(true);
        UpdateGrip(hwnd, state);
    }
}

// Explorer may present the reduced client height one frame before it
// moves the shell window. Its backing child is clipped too. Keep the
// retained strip painted behind the bar only during that transition.
// An unowned popup can sit immediately below the shell in Z order. An
// owned one could obscure it.
constexpr WCHAR kResizeFillClass[] = L"AndkonTaskbarResizeFill";
constexpr UINT kFillTimer = 3;
COLORREF BarColor();

// Explorer broadcasts each committed work area asynchronously. During
// a multi-row shrink the preceding step can report its work area after
// the next step has painted its cover but before the bar has moved.
// Let the geometry check retire the cover in that case.
bool InvalidatesResizeFill(UINT message, WPARAM action) {
    return message != WM_SETTINGCHANGE || action != SPI_SETWORKAREA;
}

LRESULT CALLBACK ResizeFillProc(HWND hwnd, UINT message, WPARAM w, LPARAM l) {
    if (message == WM_NCHITTEST) return HTTRANSPARENT;
    if (g_unloading) return DefWindowProc(hwnd, message, w, l);
    if (message == WM_ERASEBKGND) return TRUE;
    if (message == WM_PAINT) {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(hwnd, &ps);
        if (dc) {
            SetDCBrushColor(dc, BarColor());
            FillRect(dc, &ps.rcPaint, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    if (message == WM_DISPLAYCHANGE || message == WM_DPICHANGED ||
        message == WM_THEMECHANGED || message == WM_SETTINGCHANGE) {
        if (InvalidatesResizeFill(message, w)) ShowWindow(hwnd, SW_HIDE);
        return 0;
    }
    return DefWindowProc(hwnd, message, w, l);
}

void HideResizeFill(HWND grip, GripState& state) {
    KillTimer(grip, kFillTimer);
    if (state.fill && IsWindowVisible(state.fill)) ShowWindow(state.fill, SW_HIDE);
    state.fillUntil = 0;
    state.settled = 0;
}

void PrepareResizeFill(HWND grip, GripState& state, int next) {
    HWND bar = state.owner;
    HideResizeFill(grip, state);
    if (g_unloading || !g_settings.solidBackground || !state.atBottom ||
        !state.fill || !Taskbars::Ready(bar) || !IsWindowVisible(bar) ||
        !(GetWindowLongPtr(bar, GWL_EXSTYLE) & WS_EX_TOPMOST) ||
        IsFullscreenWindowOnTaskbarMonitor(bar)) return;
    APPBARDATA appBar{sizeof(appBar)};
    if (SHAppBarMessage(ABM_GETSTATE, &appBar) & ABS_AUTOHIDE) return;

    MONITORINFO mi{sizeof(mi)};
    RECT r{};
    if (!GetWindowRect(bar, &r) ||
        !GetMonitorInfo(MonitorFromWindow(bar, MONITOR_DEFAULTTONULL), &mi) ||
        r.bottom != mi.rcMonitor.bottom || r.left < mi.rcMonitor.left ||
        r.right > mi.rcMonitor.right) return;
    const UINT dpi = GetDpiForWindow(bar);
    const int height = MulDiv(next * g_settings.rowHeight, dpi ? dpi : 96, 96);
    if (height <= 0 || height >= r.bottom - r.top) return;

    state.fillTop = r.bottom - height;
    // This deadline also includes time in the shell's layout queue.
    // A busy 4-to-1 shrink can take over 300 ms on its last step.
    // Normal completion still hides the cover after 35 ms of settling.
    state.fillUntil = GetTickCount64() + 750;
    if (!SetTimer(grip, kFillTimer, 16, nullptr) ||
        !SetWindowPos(state.fill, bar, r.left, state.fillTop,
                      r.right - r.left, height,
                      SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW) ||
        GetWindow(state.fill, GW_HWNDPREV) != bar) {
        HideResizeFill(grip, state);
        return;
    }
    RedrawWindow(state.fill, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}

void CheckResizeFill(HWND grip, GripState& state) {
    auto now = GetTickCount64();
    RECT r{};
    if (now >= state.fillUntil || !state.fill ||
        !GetWindowRect(state.owner, &r) || !IsWindowVisible(state.owner) ||
        !(GetWindowLongPtr(state.owner, GWL_EXSTYLE) & WS_EX_TOPMOST) ||
        GetWindow(state.fill, GW_HWNDPREV) != state.owner) {
        HideResizeFill(grip, state);
        return;
    }
    if (r.top >= state.fillTop) {
        if (!state.settled) state.settled = now;
        if (now - state.settled >= 35) HideResizeFill(grip, state);
    }
}

// For a fast 4 -> 1 gesture, commit one shrink at a time. The shield
// always stays inside the destination bar. Save only the final choice.
void QueueShrink(HWND hwnd, GripState& state, int requested) {
    int stage = RowGeometry::ShrinkStep(g_effectiveRows, requested);
    state.shrinkPending = requested;
    state.shrinkStage = stage;
    g_pendingHeightRows = stage;
    PrepareResizeFill(hwnd, state, stage);
    if (!SetTimer(hwnd, kShrinkTimer, 50, nullptr)) {
        state.shrinkPending = state.shrinkStage = 0;
        g_pendingHeightRows = 0;
        g_effectiveRows = requested;
        ApplyRowsEverywhere(true);
        return;
    }
    RunOnTrackedThreads([](void*) {
        TrackingPass pass;
        for (size_t i = 0; i < g_tracked.size(); ++i) {
            auto& item = g_tracked[i];
            if (!item.dead && item.layout && item.layout->verified) {
                if (auto r = item.element.get()) r.InvalidateArrange();
            }
        }
    });
}

LRESULT CALLBACK GripWndProc(HWND hwnd, UINT message, WPARAM w, LPARAM l) {
    auto state = reinterpret_cast<GripState*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    if (g_unloading && message != WM_NCDESTROY) {
        if (message == WM_CREATE) return -1;
        if (message == WM_NCHITTEST) return HTTRANSPARENT;
        return DefWindowProc(hwnd, message, w, l);
    }
    if (message == WM_CREATE) {
        state = new (std::nothrow) GripState;
        if (!state) return -1;
        state->owner = GetWindow(hwnd, GW_OWNER);
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
        if (!g_settings.edgeResizeEnabled) return 0;
        state->tracking = SetTimer(hwnd, kGripTimer, 250, nullptr) != 0;
        state->fill = CreateWindowEx(
            WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT |
                WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
            kResizeFillClass, L"", WS_POPUP | WS_DISABLED, 0, 0, 1, 1,
            nullptr, nullptr, GetCurrentModuleHandle(), nullptr);
        if (state->fill && !SetLayeredWindowAttributes(state->fill, 0, 255, LWA_ALPHA)) {
            DestroyWindow(state->fill);
            state->fill = nullptr;
        }
        return 0;
    }
    if (!state) return DefWindowProc(hwnd, message, w, l);

    switch (message) {
        case WM_TIMER:
            if (w == kGripTimer && state->compact && !CheckCompact(*state)) {
                ApplyRowsEverywhere();
                return 0;
            }
            if (w == kFillTimer) {
                CheckResizeFill(hwnd, *state);
                return 0;
            }
            if (w == kShrinkTimer) {
                KillTimer(hwnd, kShrinkTimer);
                int pending = std::exchange(state->shrinkPending, 0);
                int stage = std::exchange(state->shrinkStage, 0);
                if (pending && stage && g_pendingHeightRows.exchange(0) == stage &&
                    !g_unloading) {
                    g_effectiveRows = stage;
                    ApplyRowsEverywhere(true);
                    if (GetWindowLongPtr(hwnd, GWLP_USERDATA) !=
                        reinterpret_cast<LONG_PTR>(state) || g_unloading) return 0;
                    if (stage > pending && !state->shrinkPending) {
                        QueueShrink(hwnd, *state, pending);
                        return 0;
                    }
                }
            }
            [[fallthrough]];
        case kAlignGrip:
            UpdateGrip(hwnd, *state);
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_THEMECHANGED:
        case WM_SETTINGCHANGE:
        case WM_SYSCOLORCHANGE:
        case WM_DPICHANGED:
            // The backing is a child. Only top-level windows receive
            // broadcasts, so forward the update even with resizing off.
            if (InvalidatesResizeFill(message, w)) HideResizeFill(hwnd, *state);
            if (auto child = BackingFor(state->owner)) PostMessage(child, kUpdateFill, 0, 0);
            UpdateGrip(hwnd, *state);
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST: {
            RECT edge{};
            bool bottom;
            if (!GetVisibleEdge(state->owner, edge, bottom) ||
                IsFullscreenWindowOnTaskbarMonitor(state->owner) ||
                !PtInRect(&edge, {GET_X_LPARAM(l), GET_Y_LPARAM(l)})) {
                return HTTRANSPARENT;
            }
            return HTCLIENT;
        }
        case WM_SETCURSOR:
            SetCursor(LoadCursor(nullptr, IDC_SIZENS));
            return TRUE;
        case WM_LBUTTONDOWN: {
            RECT edge{};
            POINT cursor{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            if (!GetVisibleEdge(state->owner, edge, state->atBottom) ||
                IsFullscreenWindowOnTaskbarMonitor(state->owner) ||
                !ClientToScreen(hwnd, &cursor) || !PtInRect(&edge, cursor)) return 0;
            UINT dpi = GetDpiForWindow(state->owner);
            state->startY = cursor.y;
            state->startRows = g_effectiveRows;
            state->rowPx = MulDiv(g_settings.rowHeight, dpi ? dpi : 96, 96);
            SetCapture(hwnd);
            if (GetWindowLongPtr(hwnd, GWLP_USERDATA) != reinterpret_cast<LONG_PTR>(state))
                return 0;
            state->dragging = GetCapture() == hwnd;
            if (state->dragging && !state->timerFilter) {
                APPBARDATA info{sizeof(info)};
                if ((SHAppBarMessage(ABM_GETSTATE, &info) & ABS_AUTOHIDE) &&
                    GetWindowLongPtr(hwnd, GWLP_USERDATA) == reinterpret_cast<LONG_PTR>(state) &&
                    GetCapture() == hwnd && !g_unloading) {
                    state->timerFilter = SetWindowSubclass(state->owner, DragTimer,
                                                           reinterpret_cast<UINT_PTR>(hwnd), 0);
                    if (state->timerFilter) RequireThreadFence(GetCurrentThreadId());
                }
            }
            // A click can open Search without any further taskbar layout.
            // Hide the compact prompt before the first row moves out from
            // under the editor, while the grip still has the original size.
            if (!g_unloading && GetCapture() == hwnd &&
                (reinterpret_cast<UINT_PTR>(GetProp(GetWindow(hwnd, GW_OWNER),
                                                    SearchFace::kAnchor)) & SearchFace::kCompact) &&
                reinterpret_cast<UINT_PTR>(GetProp(GetForegroundWindow(),
                                                  SearchFace::kPage)) == SearchFace::kEditing) {
                RunOnTrackedThreads([](void*) {
                    TrackingPass pass;
                    for (size_t i = 0; !g_unloading && i < g_tracked.size(); ++i) {
                        auto& entry = g_tracked[i];
                        if (entry.dead || !entry.layout) continue;
                        if (auto f = entry.layout->face; f && f->plate) f->RefreshPrompt();
                    }
                });
            }
            return 0;
        }
        case WM_MOUSEMOVE:
            if (!(w & MK_LBUTTON)) {
                // Recover if the release did not reach this grip.
                FinishDrag(hwnd, *state);
                return 0;
            }
            [[fallthrough]];
        case WM_LBUTTONUP: {
            if (!state->dragging || state->rowPx <= 0 || g_unloading) return 0;
            // A busy taskbar can still be processing the move after the
            // user has released and moved away. Use the queued coordinates,
            // including the final release, never the current cursor.
            POINT cursor{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            if (!ClientToScreen(hwnd, &cursor)) {
                if (message == WM_LBUTTONUP) FinishDrag(hwnd, *state);
                return 0;
            }
            int delta = (state->atBottom ? 1 : -1) * (state->startY - cursor.y);
            int rows = RowGeometry::RowsAtDrag(state->startRows, delta, state->rowPx,
                                               g_settings.minRows, g_settings.maxRows);
            int requested = state->shrinkPending ? state->shrinkPending : g_effectiveRows.load();
            if (rows != requested) {
                if (state->shrinkPending) {
                    KillTimer(hwnd, kShrinkTimer);
                    state->shrinkPending = state->shrinkStage = 0;
                    g_pendingHeightRows = 0;
                }
                if (rows < g_effectiveRows && g_settings.multirowLayout) {
                    QueueShrink(hwnd, *state, rows);
                } else {
                    if (rows > g_effectiveRows && state->atBottom &&
                        g_settings.multirowLayout && !state->compact &&
                        (g_effectiveRows == 1 || (reinterpret_cast<UINT_PTR>(
                            GetProp(state->owner, SearchFace::kAnchor)) & SearchFace::kCompact)))
                        HoldCompact(*state);
                    if (state->compact && rows > g_effectiveRows) {
                        CheckCompact(*state, rows);
                        if (g_unloading || GetWindowLongPtr(hwnd, GWLP_USERDATA) !=
                            reinterpret_cast<LONG_PTR>(state) || !state->dragging) return 0;
                    }
                    HideResizeFill(hwnd, *state);
                    g_effectiveRows = rows;
                    ApplyRowsEverywhere(true);
                }
            }
            if (message == WM_LBUTTONUP &&
                GetWindowLongPtr(hwnd, GWLP_USERDATA) == reinterpret_cast<LONG_PTR>(state)) {
                FinishDrag(hwnd, *state);
            }
            return 0;
        }
        case WM_CANCELMODE:
        case WM_CAPTURECHANGED:
            if (state->dragging && !state->shrinkPending) HideResizeFill(hwnd, *state);
            FinishDrag(hwnd, *state);
            return 0;
        case WM_CONTEXTMENU:
            PostMessage(state->owner, WM_CONTEXTMENU, (WPARAM)state->owner, l);
            return 0;
        case WM_NCDESTROY:
            ReleaseCompact(*state);
            EndTimerFilter(hwnd, *state);
            KillTimer(hwnd, kGripTimer);
            KillTimer(hwnd, kShrinkTimer);
            if (state->shrinkPending) g_pendingHeightRows = 0;
            SetWindowLongPtr(hwnd, GWLP_USERDATA, 0);
            KillTimer(hwnd, kFillTimer);
            if (state->fill && IsWindow(state->fill) && !DestroyWindow(state->fill)) {
                g_detachUncertain = true;
            }
            delete state;
            break;
    }
    return DefWindowProc(hwnd, message, w, l);
}


// The grip window class. Registered once, unregistered in Wh_ModUninit.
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
    wc.lpfnWndProc = ResizeFillProc;
    wc.hCursor = nullptr;
    wc.hbrBackground = nullptr;
    wc.lpszClassName = kResizeFillClass;
    if (!RegisterClass(&wc)) Wh_Log(L"Resize backing class unavailable");
    g_gripClassRegistered = true;
    return true;
}

bool UnregisterGripClass() {
    std::lock_guard<std::mutex> lock(g_gripClassMutex);
    if (!g_gripClassRegistered) return true;
    const bool backingOk = UnregisterClass(kResizeFillClass, GetCurrentModuleHandle()) ||
                           GetLastError() == ERROR_CLASS_DOES_NOT_EXIST;
    if (!UnregisterClass(kGripClassName, GetCurrentModuleHandle()) &&
        GetLastError() != ERROR_CLASS_DOES_NOT_EXIST) {
        Wh_Log(L"Grip class unregistration failed %u", GetLastError());
        return false;
    }
    g_gripClassRegistered = false;
    return backingOk;
}

// The taskbar can grow a frame before the XAML bridge presents its larger
// surface. A non-interactive child behind the bridge fills only the taskbar
// client area. It follows auto-hide and is clipped by the native parent.
std::mutex g_fillClassMutex;

COLORREF BarColor() {
    HIGHCONTRAST hc{sizeof(hc)};
    if (SystemParametersInfo(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
        (hc.dwFlags & HCF_HIGHCONTRASTON)) {
        return GetSysColor(COLOR_WINDOW);
    }
    DWORD light = 0, bytes = sizeof(light);
    RegGetValue(HKEY_CURRENT_USER,
                L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &bytes);
    return light ? RGB(243, 243, 243) : RGB(34, 35, 38);
}

void RefreshFill(HWND child) {
    HWND bar = GetParent(child);
    MONITORINFO info{sizeof(info)};
    if (!g_settings.solidBackground || !Taskbars::Ready(bar) ||
        !GetMonitorInfo(MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST), &info)) {
        return;
    }
    int dpi = GetDpiForWindow(bar);
    int height = MulDiv(g_settings.maxRows * g_settings.rowHeight,
                        dpi ? dpi : 96, 96);
    const auto& r = info.rcMonitor;
    // Allocate once at the maximum usable height. Drawing or reallocating
    // during a drag would reintroduce the frame we want to avoid.
    SetWindowPos(child, HWND_BOTTOM, 0, 0, r.right - r.left,
                 std::min<int>(height, r.bottom - r.top),
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(child, nullptr, FALSE);
}

LRESULT CALLBACK FillProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    if (g_unloading) return DefWindowProc(hwnd, msg, w, l);
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_ERASEBKGND:
            return TRUE;
        case WM_DPICHANGED_AFTERPARENT:
        case WM_DISPLAYCHANGE:
            PostMessage(hwnd, kUpdateFill, 0, 0);
            break;
        case kUpdateFill:
            RefreshFill(hwnd);
            return 0;
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE:
        case WM_SETTINGCHANGE:
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(hwnd, &ps);
            if (dc) {
                SetDCBrushColor(dc, BarColor());
                FillRect(dc, &ps.rcPaint, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProc(hwnd, msg, w, l);
}

void FillBar(HWND bar) {
    if (!g_settings.solidBackground || g_unloading) return;
    HWND child = BackingFor(bar);
    if (!child) {
        {
            std::lock_guard<std::mutex> lock(g_fillClassMutex);
            WNDCLASS wc{};
            wc.lpfnWndProc = FillProc;
            wc.hInstance = GetCurrentModuleHandle();
            wc.lpszClassName = kBackingClass;
            if (!RegisterClass(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
                return;
            }
        }
        child = CreateWindowEx(WS_EX_NOACTIVATE | WS_EX_TRANSPARENT | WS_EX_LAYERED,
                               kBackingClass, L"", WS_CHILD | WS_DISABLED,
                               0, 0, 1, 1, bar, nullptr, GetCurrentModuleHandle(), nullptr);
        if (!child) return;
        if (!SetLayeredWindowAttributes(child, 0, 255, LWA_ALPHA)) {
            DestroyWindow(child);
            return;
        }
    }
    RefreshFill(child);
}

// Only final unload supplies a deadline. Earlier passes stay single-shot.
// ReachUiThread can dispatch through any window on the owning thread.
// Always validate and destroy the original target, never the dispatch window.
struct BarWindowRemoval {
    HWND window;
    HWND bar;
    WNDPROC proc;

    static void WINAPI Destroy(void* param) {
        const auto& target = *static_cast<BarWindowRemoval*>(param);
        HWND w = target.window;
        if (GetWindowThreadProcessId(w, nullptr) != GetCurrentThreadId() ||
            !IsOurWindow(w) || GetParent(w) != target.bar ||
            reinterpret_cast<WNDPROC>(GetWindowLongPtr(w, GWLP_WNDPROC)) !=
                target.proc) return;
        DestroyWindow(w);
    }

    bool Run(ULONGLONG deadline) {
        DWORD pid = 0;
        DWORD thread = GetWindowThreadProcessId(window, &pid);
        if (!thread || pid != GetCurrentProcessId()) return !IsWindow(window);
        auto attempt = [&](HWND anchor) {
            if (!IsWindow(window)) return true;
            RunFromWindowThread(anchor, Destroy, this);
            return !IsWindow(window);
        };
        if (!deadline) return attempt(window);
        return ReachUiThread(thread, deadline, attempt) && !IsWindow(window);
    }
};

bool StopBarFills(ULONGLONG deadline = 0) {
    std::vector<BarWindowRemoval> fills;
    bool ok = EnumWindows([](HWND bar, LPARAM param) -> BOOL {
        if (IsShellBar(bar)) {
            if (HWND child = BackingFor(bar)) {
                auto& list = *reinterpret_cast<std::vector<BarWindowRemoval>*>(param);
                try {
                    list.push_back({child, bar, FillProc});
                } catch (...) {
                    return FALSE;
                }
            }
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&fills)) != FALSE;
    for (auto& fill : fills) ok &= fill.Run(deadline);
    std::lock_guard<std::mutex> lock(g_fillClassMutex);
    return (UnregisterClass(kBackingClass, GetCurrentModuleHandle()) ||
            GetLastError() == ERROR_CLASS_DOES_NOT_EXIST) && ok;
}

void WINAPI CreateBarWindowsForCurrentThread(PVOID param) {
    HWND owner = static_cast<HWND>(param);
    if (g_unloading || !Taskbars::Ready(owner) ||
        GetWindowThreadProcessId(owner, nullptr) != GetCurrentThreadId()) {
        return;
    }
    FillBar(owner);
    // With resizing off keep just a hidden broadcast receiver for the
    // solid backing. It never takes input or runs a periodic timer.
    if (!g_settings.edgeResizeEnabled && !g_settings.solidBackground) return;
    HWND existing = nullptr;
    while ((existing = FindWindowEx(nullptr, existing, kGripClassName, nullptr))) {
        if (IsOurWindow(existing) && GetWindow(existing, GW_OWNER) == owner) {
            PostMessage(existing, kAlignGrip, 0, 0);
            return;
        }
    }
    if (!RegisterGripClass()) return;
    auto context = SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HWND grip = CreateWindowEx(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE |
                                   WS_EX_LAYERED,
                               kGripClassName, L"", WS_POPUP, 0, 0, 1, 1,
                               owner, nullptr, GetCurrentModuleHandle(), nullptr);
    if (grip) {
        if (SetLayeredWindowAttributes(grip, 0, kGripAlpha, LWA_ALPHA)) {
            PostMessage(grip, kAlignGrip, 0, 0);
        } else {
            DestroyWindow(grip);
        }
    }
    if (context) SetThreadDpiAwarenessContext(context);
}

void StartBarWindows() {
    if (g_unloading) return;
    EnumWindows([](HWND hwnd, LPARAM) -> BOOL {
        if (Taskbars::Ready(hwnd)) {
            RunFromWindowThread(hwnd, CreateBarWindowsForCurrentThread, hwnd);
        }
        return TRUE;
    }, 0);
}

void WithdrawBarWindows(HWND bar) {
    if (!IsShellBar(bar) || Taskbars::Ready(bar)) return;
    if (auto fill = BackingFor(bar)) {
        ShowWindowAsync(fill, SW_HIDE);
    }
    HWND grip = nullptr;
    while ((grip = FindWindowEx(nullptr, grip, kGripClassName, nullptr))) {
        if (IsOurWindow(grip) && GetWindow(grip, GW_OWNER) == bar) {
            PostMessage(grip, WM_CANCELMODE, 0, 0);
            PostMessage(grip, kAlignGrip, 0, 0);
        }
    }
}

bool StopGrips(ULONGLONG deadline = 0) {
    bool ok = true;
    std::vector<BarWindowRemoval> leftovers;
    HWND hWnd = nullptr;
    while ((hWnd = FindWindowEx(nullptr, hWnd, kGripClassName, nullptr))) {
        DWORD processId = 0;
        GetWindowThreadProcessId(hWnd, &processId);
        if (processId == GetCurrentProcessId() && IsOurWindow(hWnd)) {
            leftovers.push_back({hWnd, GetWindow(hWnd, GW_OWNER), GripWndProc});
        }
    }
    for (auto& grip : leftovers) {
        if (!grip.Run(deadline)) {
            Wh_Log(L"A leftover grip window could not be destroyed");
            ok = false;
        }
    }
    return ok;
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
        _wcsicmp(className, L"Shell_SecondaryTrayWnd") != 0 ||
        !Taskbars::Ready(pData->hWnd)) {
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
        if (IsShellBar(hWnd)) {
            Wh_Log(L"Taskbar created, awaiting XAML layout");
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

// Full Search runs in a separate Windows process. Keep the native popup,
// WebView and keyboard focus. On a taller bottom taskbar the shell leaves
// space for just one input row. Reflow the page's two existing margins so
// results finish above the bar and the input meets its actual launch button.
// This branch never reads the query or handles keyboard/mouse input.
namespace SearchLayout {
using Element = wux::FrameworkElement;
using Grid = wuxc::Grid;
using Tree = wuxm::VisualTreeHelper;
std::atomic<HWND> attached;
thread_local bool onHostThread = false;
std::atomic<bool> enabled;
std::atomic<int> maxBarDip;
bool isHost = false;
std::atomic<int> callbacks{0};

struct Callback {
    Callback() { ++callbacks; }
    ~Callback() { --callbacks; }
};

struct Margin {
    winrt::weak_ref<Element> target;
    wf::IInspectable original{nullptr};
    wux::Thickness initial{}, applied{};

    void Restore() noexcept {
        try {
            auto e = target.get();
            if (e && SameThickness(e.Margin(), applied) &&
                !IsBinding(e.ReadLocalValue(Element::MarginProperty()))) {
                PutBackLocalValue(e, Element::MarginProperty(), original);
            }
        } catch (...) {}
        target = {};
        original = nullptr;
    }
    bool Prepare(Element const& e) {
        if (e != target.get()) {
            Restore();
            auto saved = e.ReadLocalValue(Element::MarginProperty());
            if (IsBinding(saved)) return false;
            initial = applied = e.Margin();
            original = saved;
            target = winrt::make_weak(e);
        }
        // XAML may store a fractional thickness as floats. Exact equality
        // mistakes that rounding for another writer and leaves an inset
        // behind on restore. A later opening would add it a second time.
        return SameThickness(e.Margin(), applied);
    }
    bool Needs(double bottom) const {
        return std::abs(applied.Bottom - initial.Bottom - bottom) >= 0.5;
    }
    void Set(Element const& e, double bottom) {
        if (!Needs(bottom)) return;
        auto next = initial;
        next.Bottom += bottom;
        e.Margin(next);
        applied = next;
    }
};

// An icon selected by the shell for lack of space opens the same page
// with its editor in row 0. Put the two existing controls in the empty
// bottom row. The visual state manager owns Margin and Width, so use a
// reversible storyboard rather than overwriting its local values.
struct EditorRow {
    using Story = wuxm::Animation::Storyboard;
    Story story{nullptr};
    int attempts = 0;
    ULONGLONG began = 0;

    void Reset() noexcept {
        try { if (story) story.Stop(); } catch (...) {}
        story = nullptr;
    }

    void Animate(Element const& part, PCWSTR property, wf::IInspectable value) {
        using namespace wuxm::Animation;
        ObjectAnimationUsingKeyFrames animation;
        animation.EnableDependentAnimation(true);
        DiscreteObjectKeyFrame frame;
        frame.KeyTime(KeyTime{});
        frame.Value(value);
        animation.KeyFrames().Append(frame);
        Story::SetTarget(animation, part);
        Story::SetTargetProperty(animation, property);
        story.Children().Append(animation);
    }

    bool Apply(Grid const& grid, Element const& box) {
        // Several layout notifications can arrive in the very same
        // millisecond before the first animation tick. Don't restart
        // the storyboard or spend the retry budget during that interval.
        if (Grid::GetRow(box) == 3 && box.Margin().Left <= 12) return true;
        if (story && GetTickCount64() - began < 80) return true;
        if (++attempts > 4) return false;
        Reset();
        if (Grid::GetRow(box) != 0 && Grid::GetRow(box) != 3) return false;
        Element paint{nullptr};
        for (auto const& child : grid.Children()) {
            auto e = child.try_as<Element>();
            if (e && e.Name() == L"TaskbarSearchBackground" && e.try_as<wuxc::Border>())
                paint = e;
        }
        if (!paint || (Grid::GetRow(paint) != 0 && Grid::GetRow(paint) != 3))
            return false;
        story = Story{};
        for (auto const& part : {box, paint}) {
            Animate(part, L"(Grid.Row)", winrt::box_value(3));
            Animate(part, L"Margin", winrt::box_value(wux::Thickness{0, 8, 0, 8}));
            Animate(part, L"MinWidth", winrt::box_value(double(SearchFace::kBox)));
            Animate(part, L"MaxWidth", winrt::box_value(double(SearchFace::kBox)));
            Animate(part, L"HorizontalAlignment", winrt::box_value(wux::HorizontalAlignment::Left));
        }
        began = GetTickCount64();
        story.Begin();
        return true;
    }
};

struct Region {
    HRGN value = nullptr;
    Region() = default;
    explicit Region(HRGN handle) : value(handle) {}
    Region(Region const&) = delete;
    ~Region() { Reset(); }
    void Reset(HRGN handle = nullptr) {
        if (auto previous = std::exchange(value, handle)) DeleteObject(previous);
    }
    bool GiveTo(HWND hwnd) {
        if (!SetWindowRgn(hwnd, value, TRUE)) return false;
        value = nullptr; // The window manager now owns the handle.
        return true;
    }
};

struct Dock {
    EditorRow editor;
    RowGeometry::SearchDock target{}, shown{};
    HWND window{}, barWindow{};
    Region original, applied;
    RECT placed{};
    RECT shortened{};
    int priorHeight = 0;
    int nativeX{}, nativeY{}, nativeHeight{}, screenTop{};
    bool moved = false, dirty = false, above = false;
    bool verified = false, raised = false;
    ULONGLONG sampled = 0, pending = 0, matched = 0;
    int corrections = 0, checks = 0;
    static constexpr UINT moveFlags =
        SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER;

    // A focused edit must never stay clipped if Windows changes its
    // template or stops sending layout events. Use the subclass's own
    // message loop, only until the edit is visible or we give up.
    UINT_PTR TimerId() const { return reinterpret_cast<UINT_PTR>(this); }

    void CancelCheck() {
        if (window && pending) KillTimer(window, TimerId());
        pending = matched = 0;
        checks = 0;
    }

    bool CheckSoon() {
        if (pending) return true;
        if (!SetTimer(window, TimerId(), 16, nullptr)) return false;
        pending = GetTickCount64();
        return true;
    }

    void Mark(bool editing) {
        if (window && GetProp(window, SearchFace::kPage))
            SetProp(window, SearchFace::kPage, reinterpret_cast<HANDLE>(
                editing ? SearchFace::kEditing : SearchFace::kAttached));
    }

    // In icon mode the popup normally ends above the taskbar. Its
    // editor may now be in the right rectangle but *behind* the bar.
    // Correct only that case, once per position, without activating
    // anything or changing the popup's existing topmost status.
    bool CanEdit() {
        POINT pt{target.x + (target.left + target.right) / 2,
                 target.y + (target.top + target.bottom) / 2};
        auto at = GetAncestor(WindowFromPoint(pt), GA_ROOT);
        // An unrelated floating tool may legitimately be over this
        // point. Leave its position and the Search layout alone.
        if (at != barWindow) return true;
        if (!raised && GetForegroundWindow() == window &&
            (GetWindowLongPtr(window, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
            raised = true;
            SetWindowPos(window, HWND_TOP, 0, 0, 0, 0,
                         SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER);
            return GetAncestor(WindowFromPoint(pt), GA_ROOT) != barWindow;
        }
        return false;
    }

    // Keep the popup's native width and height. Its old rectangular
    // input area must never intercept clicks on Start or app buttons.
    bool Clip(HWND hwnd) {
        auto const& d = target;
        Region area(CreateRectRgn(0, 0, d.width, d.results));
        Region edit(CreateRectRgn(shown.left, shown.top, shown.right, shown.bottom));
        Region old(CreateRectRgn(0, 0, 0, 0));
        if (!area.value || !edit.value || !old.value ||
            (shown && CombineRgn(area.value, area.value, edit.value, RGN_OR) == ERROR))
            return false;
        // The editor can arrive one frame before the region. Admit
        // both positions only when neither can expose old results.
        // This covers shrinking and short upward steps on a tall bar.
        if (shown && d.results != shown.results && d.top >= shown.results) {
            Region next(CreateRectRgn(d.left, d.top, d.right, d.bottom));
            if (!next.value || CombineRgn(area.value, area.value, next.value, RGN_OR) == ERROR)
                return false;
        }
        bool hasOld = GetWindowRgn(hwnd, old.value) != ERROR;
        if (hasOld && EqualRgn(old.value, area.value)) return true;
        // Opening, closing and resizing all change our own region.
        // Count only a replacement by the host, not normal transitions.
        if (applied.value && (!hasOld || !EqualRgn(old.value, applied.value)) &&
            ++corrections > 6) return false;
        Region copy(CreateRectRgn(0, 0, 0, 0));
        if (!copy.value || CombineRgn(copy.value, area.value, nullptr, RGN_COPY) == ERROR ||
            !area.GiveTo(hwnd)) return false;
        if (!hasOld || !applied.value || !EqualRgn(old.value, applied.value))
            original.Reset(hasOld ? std::exchange(old.value, nullptr) : nullptr);
        applied.Reset(std::exchange(copy.value, nullptr));
        return true;
    }

    // A compact fallback during a tall drag may have to shorten the
    // native window. Windows remembers that size even when the XAML
    // still has its old height. Undo only our own resize, once hidden.
    void UndoShortening(HWND hwnd) noexcept {
        if (!priorHeight) return;
        const int height = std::exchange(priorHeight, 0);
        RECT current{}, bar{};
        if (!GetWindowRect(hwnd, &current) || current.left != shortened.left ||
            current.top != shortened.top || current.right != shortened.right ||
            current.bottom - current.top == height) return;
        // The user can continue the drag in native mode. CheckCompact
        // then follows the moving edge with just the bottom of the panel.
        // It rounds each row before multiplying, so with ten rows the
        // bottom can be up to five pixels above the actual edge.
        if (current.bottom == shortened.bottom ||
            (GetWindowRect(barWindow, &bar) && current.bottom <= bar.top &&
             bar.top - current.bottom <= 5)) {
            SetWindowPos(hwnd, nullptr, 0, 0, current.right - current.left, height,
                         (moveFlags & ~SWP_NOSIZE) | SWP_NOMOVE);
        }
    }

    void Restore() noexcept {
        CancelCheck();
        Mark(false);
        auto hwnd = std::exchange(window, nullptr);
        shown = target = {};
        verified = raised = dirty = false;
        corrections = 0;
        editor.Reset();
        editor.attempts = 0;
        if (hwnd) {
            RECT r{};
            if (moved && GetWindowRect(hwnd, &r) && EqualRect(&r, &placed)) {
                // SearchHost reuses its last size on the next opening.
                // Only shorten the native panel if falling back in front
                // of the user. An ordinary close must not lock in the
                // smaller work area of a four-row taskbar.
                DWORD cloaked = 0;
                const bool compactFallback = above && GetForegroundWindow() == hwnd &&
                    SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED,
                                                    &cloaked, sizeof(cloaked))) && !cloaked;
                const bool fit = compactFallback && nativeHeight != r.bottom - r.top;
                if (SetWindowPos(hwnd, nullptr, nativeX, nativeY,
                                 r.right - r.left, nativeHeight,
                                 fit ? moveFlags & ~SWP_NOSIZE : moveFlags) && compactFallback) {
                    shortened = {nativeX, nativeY, nativeX + r.right - r.left,
                                 nativeY + nativeHeight};
                    priorHeight = r.bottom - r.top;
                }
            }
            if (applied.value) {
                Region current(CreateRectRgn(0, 0, 0, 0));
                if (current.value && GetWindowRgn(hwnd, current.value) != ERROR &&
                    EqualRgn(applied.value, current.value))
                    original.GiveTo(hwnd);
            }
        }
        original.Reset();
        applied.Reset();
        moved = false;
    }

    bool Apply(HWND hwnd, Grid const& grid, Element const& box) {
        if (!target) {
            if (window) Restore();
            return true;
        }
        window = hwnd;
        if (!editor.Apply(grid, box)) return false;
        if (!verified && !CheckSoon()) return false;
        if (!std::exchange(dirty, false)) return true;
        RECT r{};
        if (!GetWindowRect(hwnd, &r) || !Clip(hwnd)) return false;
        // Never save a transient origin with a different size. Restore
        // the native kind of placement against the latest bar height.
        if (!moved || !EqualRect(&placed, &r)) nativeX = r.left;
        // If Windows reuses our previous position it can skip its own move.
        // The icon template needs its whole rectangular panel above the
        // bar again, even when the dock only changed the window region.
        const int bottom = target.y + (above ? target.results : target.height);
        nativeY = (std::max)(screenTop, bottom - target.height);
        nativeHeight = bottom - nativeY;
        if (r.left != target.x || r.top != target.y) {
            if (++corrections > 6) return false;
            if (!SetWindowPos(hwnd, nullptr, target.x, target.y, 0, 0, moveFlags)) return false;
            placed = {target.x, target.y, target.x + target.width, target.y + target.height};
            moved = true;
        } else if (above && nativeY != r.top) {
            placed = r;
            moved = true;
        }
        return true;
    }
};

// Preserve the native editor backdrop. It remains readable even if
// the taskbar has not yet painted the column during a live update.
struct Page {
    Dock dock;
    bool queued = false, opening = false;
    bool cloaked = false, idle = false;
    double scale = 1;
    winrt::weak_ref<Grid> grid;
    winrt::weak_ref<Element> spacer, box;
    wux::FrameworkElement::LayoutUpdated_revoker layout;
    Margin outer, inner;
    int changes = 0;
    bool blocked = false;
    double barHeight = 0, popupHeight = 0;
    bool busy = false;

    // With only the desktop behind it, Search can keep both focus and
    // activation across Escape and the next click. The shell cloaks and
    // uncloaks the same HWND instead of sending another WM_ACTIVATE.
    bool CheckVisibility(HWND hwnd) noexcept {
        DWORD flags = 0;
        if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &flags, sizeof(flags))))
            return false;
        return std::exchange(cloaked, flags != 0) && !flags;
    }

    void Restore() noexcept {
        inner.Restore();
        outer.Restore();
    }

    void Clear() noexcept {
        bool previous = std::exchange(busy, true);
        layout.revoke();
        cloaked = idle = false;
        dock.Restore();
        dock.priorHeight = 0;
        changes = 0;
        blocked = false;
        Restore();
        grid = {};
        spacer = {};
        box = {};
        busy = previous;
    }
};

thread_local Page page;

bool FindPage() {
    auto window = wux::Window::Current();
    if (!window) return false;
    wux::DependencyObject item = window.Content();
    for (int i = 0; item && i < 6; ++i) {
        if (ClassNameOf(item) == L"Cortana.UI.Views.TaskbarSearchPage") break;
        if (!Tree::GetChildrenCount(item)) return false;
        item = Tree::GetChild(item, 0);
    }
    if (!item || ClassNameOf(item) != L"Cortana.UI.Views.TaskbarSearchPage" ||
        !Tree::GetChildrenCount(item)) return false;
    auto grid = Tree::GetChild(item, 0).try_as<Grid>();
    if (!grid || grid.Name() != L"RootGrid" || grid.RowDefinitions().Size() != 4)
        return false;
    Element spacer{nullptr}, box{nullptr};
    bool results = false;
    for (auto const& child : grid.Children()) {
        auto e = child.try_as<Element>();
        if (!e) continue;
        auto name = e.Name();
        if (name == L"TaskbarMargin" && Grid::GetRow(e) == 2 && e.try_as<wuxc::Border>())
            spacer = e;
        if (name == L"SearchBoxControl" &&
            ClassNameOf(e) == L"Cortana.UI.Views.RichSearchBoxControl") box = e;
        if (name == L"QueryFormulationRoot" && Grid::GetRow(e) == 1) results = true;
    }
    if (!box || !spacer || !results) return false;
    page.grid = winrt::make_weak(grid);
    page.spacer = winrt::make_weak(spacer);
    page.box = winrt::make_weak(box);
    return true;
}

HWND BarOnMonitor(HMONITOR monitor) {
    auto bar = FindWindow(L"Shell_TrayWnd", nullptr);
    if (bar && MonitorFromWindow(bar, MONITOR_DEFAULTTONULL) == monitor) return bar;
    for (bar = nullptr; (bar = FindWindowEx(nullptr, bar, L"Shell_SecondaryTrayWnd", nullptr));) {
        if (MonitorFromWindow(bar, MONITOR_DEFAULTTONULL) == monitor) return bar;
    }
    return nullptr;
}

// Read monitor and taskbar geometry only on shell/window events. A
// LayoutUpdated notification while typing uses these cached values.
void Measure(HWND hwnd, bool opening) noexcept {
    using namespace SearchFace;
    auto& dock = page.dock;
    const auto prior = std::exchange(dock.target, {});
    const auto priorBar = std::exchange(page.barHeight, 0);
    auto monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
    MONITORINFO mi{sizeof(mi)};
    if (!monitor || !GetMonitorInfo(monitor, &mi)) return;
    auto bar = BarOnMonitor(monitor);
    RECT bounds{}, popup{};
    if (!bar || !GetWindowRect(bar, &bounds) || !GetWindowRect(hwnd, &popup) ||
        bounds.right - bounds.left <= bounds.bottom - bounds.top ||
        std::abs(bounds.bottom - mi.rcMonitor.bottom) > 2) return;
    const UINT dpi = GetDpiForWindow(hwnd);
    if (!dpi) return;
    const auto scale = dpi / 96.0;
    const int height = bounds.bottom - bounds.top;
    const int popupHeight = popup.bottom - popup.top;
    const auto& screen = mi.rcMonitor;
    auto anchor = reinterpret_cast<UINT_PTR>(GetProp(bar, kAnchor));
    if (enabled && anchor && anchor <= 0x1ffff && GetForegroundWindow() == hwnd &&
        // A newly scaled popup can still have the previous origin.
        // Limit correction to the two bottom layouts and their transition.
        (std::abs(popup.bottom - screen.bottom) <=
             (std::max)(height, MulDiv(maxBarDip.load(), dpi, 96)) + 2 || dock.window == hwnd)) {
        auto next = RowGeometry::PlaceSearch(
            screen.right - screen.left, screen.bottom - screen.top, height,
            popup.right - popup.left, popupHeight, int(anchor & 0xffff), scale);
        if (next) {
            next.x += screen.left;
            next.y += screen.top;
            dock.dirty = true;
            dock.barWindow = bar;
            // At uncloak the edit can still be in the previous opening's
            // XAML row. The launcher knows which template was invoked.
            // Keep that choice during a drag even if the launcher changes.
            if (opening || !dock.window) dock.above = (anchor & kCompact) != 0;
            dock.screenTop = screen.top;
            dock.target = next;
            if (next != prior) {
                dock.CancelCheck();
                dock.verified = dock.raised = false;
                if (next.width != prior.width || next.height != prior.height)
                    dock.shown = {};
                dock.corrections = 0;
                dock.editor.attempts = 0;
            }
        }
    }
    if (!dock.target && std::abs(popup.bottom - screen.bottom) > 2) return;
    page.barHeight = height / scale;
    page.popupHeight = popupHeight / scale;
    page.scale = scale;
    if (std::abs(page.barHeight - priorBar) > 0.5) page.changes = 0;
}

void Adjust() noexcept {
    if (page.busy || page.blocked || page.idle || g_unloading) return;
    page.busy = true;
    try {
        auto fit = [&]() -> bool {
            if (!enabled || page.barHeight <= 0) {
                page.dock.Restore();
                return false;
            }
            auto box = page.box.get();
            auto grid = page.grid.get();
            auto spacer = page.spacer.get();
            if (!grid || !box || !spacer ||
                box.Visibility() != wux::Visibility::Visible ||
                spacer.Visibility() != wux::Visibility::Visible ||
                grid.RowDefinitions().Size() != 4) return false;
            if (!page.dock.Apply(attached, grid, box)) {
                page.blocked = true;
                return false;
            }
            if (Grid::GetRow(box) != 3) return false;
            double native = grid.RowDefinitions().GetAt(3).ActualHeight();
            if (native < 24 || native > 100) return false;
            double extra = page.barHeight - native;
            if (extra < -0.5 || page.popupHeight - extra < 220) return false;
            if (extra < 1) extra = 0;
            // Check both values before writing either. Respect bindings and
            // changes from other styles. A template fighting the adjustment
            // falls back to native Search for the rest of this opening.
            if (!page.outer.Prepare(grid) || !page.inner.Prepare(spacer)) {
                page.blocked = true;
                return false;
            }
            // The supported layout has no initial bottom margins here.
            // Don't stack our inset on a previous style or a new template.
            if (std::abs(page.outer.initial.Bottom) > 0.01 ||
                std::abs(page.inner.initial.Bottom) > 0.01) {
                page.blocked = true;
                return false;
            }
            // Split an odd physical pixel only once. Independently
            // rounding two identical margins can add one extra pixel.
            const auto pixels = std::round(extra * page.scale);
            double inset = std::floor(pixels / 2) / page.scale;
            double above = pixels / page.scale - inset;
            if (page.outer.Needs(inset) || page.inner.Needs(above)) {
                if (++page.changes > 4) {
                    page.blocked = true;
                    return false;
                }
                page.outer.Set(grid, inset);
                page.inner.Set(spacer, above);
            }
            return true;
        };
        if (!fit()) page.Restore();
    } catch (...) {
        page.blocked = true;
        page.Restore();
    }
    if (page.blocked) page.dock.Restore();
    page.busy = false;
}

// The results and editor slide together. Avoid cutting a hole into the
// moving results. When only the bar changes, keep the last good opening
// for one frame so the compositor can present the new editor position.
void FollowSlide() noexcept {
    auto& dock = page.dock;
    if (!dock.window || !dock.target || page.busy || page.blocked || page.idle) return;
    const auto now = GetTickCount64();
    if (now == dock.sampled) return;
    dock.sampled = now;
    Callback guard;
    page.busy = true;
    try {
        auto grid = page.grid.get();
        auto box = page.box.get();
        bool active = GetForegroundWindow() == dock.window;
        bool resting = grid && box && grid.Opacity() > 0.99 &&
            std::abs(grid.TransformToVisual(nullptr).TransformPoint({0, 0}).Y) *
                page.scale < 0.75;
        if (!resting || !active) {
            if (dock.shown) {
                dock.verified = false;
                dock.shown = {};
                if (!dock.Clip(dock.window)) page.blocked = true;
            }
            dock.matched = 0;
            if (!active) dock.CancelCheck();
        } else if (dock.shown != dock.target) {
            auto top = box.TransformToVisual(nullptr).TransformPoint({0, 0}).Y;
            auto center = (top + box.ActualHeight() / 2) * page.scale;
            auto& d = dock.target;
            bool ready = box.Visibility() == wux::Visibility::Visible &&
                         std::abs(center - (d.top + d.bottom) / 2.0) < 2 &&
                         std::abs(box.ActualWidth() - SearchFace::kBox) < 1;
            if (!ready) dock.matched = 0;
            else if (!dock.matched && dock.shown) dock.matched = now;
            else if (!dock.shown || now - dock.matched >= 15) {
                dock.shown = d;
                if (!dock.Clip(dock.window)) page.blocked = true;
                dock.verified = false;
            }
        }
        if (active && !dock.verified && dock.shown == dock.target &&
            !page.blocked && dock.CanEdit()) {
            dock.verified = true;
            dock.Mark(true);
            dock.CancelCheck();
        }
        if (active && !dock.verified) {
            if (!dock.CheckSoon()) {
                page.blocked = true;
            } else if (++dock.checks >= 10 && now > dock.pending + 750) {
                // A refresh can precede the actual uncloak. Give it the
                // normal grace period, then leave a hidden panel alone.
                // A suspended timer can also wake just before the new
                // opening's window-position message.
                if (page.CheckVisibility(dock.window)) {
                    dock.CancelCheck();
                    page.opening = true;
                    SearchFace::NotifyEditor();
                } else if (page.cloaked) {
                    dock.CancelCheck();
                    dock.Mark(false);
                    page.idle = true;
                } else {
                    page.blocked = true;
                }
            }
        }
    } catch (...) {
        page.blocked = true;
    }
    if (page.blocked) {
        page.Restore();
        dock.Restore();
    }
    page.busy = false;
}

void Update(HWND hwnd, bool reset = false) noexcept {
    if (page.busy || g_unloading) return;
    try {
        if (!page.grid.get() || !page.box.get() || !page.spacer.get()) {
            page.Clear();
            if (!FindPage()) return;
            auto grid = page.grid.get();
            page.layout = grid.LayoutUpdated(winrt::auto_revoke,
                [](auto&&, auto&&) {
                    Callback guard;
                    Adjust();
                });
            reset = true;
        }
        reset = page.CheckVisibility(hwnd) || reset;
        if (page.cloaked) page.dock.UndoShortening(hwnd);
        if (reset) {
            page.idle = false;
            page.dock.CancelCheck();
            page.dock.verified = page.dock.raised = false;
            page.dock.corrections = 0;
            page.dock.editor.attempts = 0;
            page.changes = 0;
            page.blocked = false;
        }
        Measure(hwnd, reset);
        Adjust();
    } catch (...) {
        page.Clear();
    }
}

LRESULT CALLBACK Subclass(HWND hwnd, UINT msg, WPARAM w, LPARAM l,
                          UINT_PTR id, DWORD_PTR) {
    Callback guard;
    if (msg == WM_TIMER && w == page.dock.TimerId()) {
        if (!g_unloading && page.dock.pending) FollowSlide();
        return 0;
    }
    const UINT refresh = SearchFace::RefreshMessage();
    if (msg && msg == refresh && !g_unloading) {
        page.queued = false;
        Update(hwnd, std::exchange(page.opening, false));
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        RemoveProp(hwnd, SearchFace::kPage);
        attached = nullptr;
        onHostThread = false;
        page.Clear();
        RemoveWindowSubclass(hwnd, Subclass, id);
    }
    auto result = DefSubclassProc(hwnd, msg, w, l);
    if (!g_unloading && !page.busy && attached == hwnd &&
        (msg == WM_WINDOWPOSCHANGED || msg == WM_ACTIVATE ||
         msg == WM_SHOWWINDOW || msg == WM_SIZE ||
         msg == WM_DPICHANGED || msg == WM_SETTINGCHANGE)) {
        // SearchHost applies the new position and size in separate
        // messages. Don't recursively move a half-updated window.
        if ((msg == WM_SHOWWINDOW && w) ||
            (msg == WM_ACTIVATE && LOWORD(w) != WA_INACTIVE))
            page.opening = true;
        if (refresh && !page.queued)
            page.queued = PostMessage(hwnd, refresh, 0, 0) != FALSE;
    }
    return result;
}

// Search may be suspended and may not have created its XAML window yet.
// Discover it on its own thread. Only the attached UI thread has a dock.
// Unrecognized Search versions back off between attempts.
using Dispatch_t = LRESULT(WINAPI*)(const MSG*);
Dispatch_t dispatch;
void TryAttach() noexcept {
    Callback guard;
    static thread_local bool checking = false;
    static thread_local ULONGLONG next = 0;
    static thread_local unsigned misses = 0;
    if (g_unloading || checking || GetTickCount64() < next) return;
    checking = true;
    next = GetTickCount64() + (misses < 12 ? 80 : misses < 30 ? 1000 : 5000);
    if (misses < 30) ++misses;
    EnumThreadWindows(GetCurrentThreadId(), [](HWND w, LPARAM) -> BOOL {
        WCHAR cls[64]{};
        if (!GetClassName(w, cls, ARRAYSIZE(cls)) ||
            _wcsicmp(cls, L"Windows.UI.Core.CoreWindow")) return TRUE;
        try {
            if (g_unloading || !FindPage()) return TRUE;
            page.Clear();
            HWND empty = nullptr;
            if (!attached.compare_exchange_strong(empty, w)) return FALSE;
            if (g_unloading || !SetWindowSubclass(w, Subclass,
                                    reinterpret_cast<UINT_PTR>(Subclass), 0)) {
                attached = nullptr;
                return TRUE;
            }
            RequireThreadFence(GetCurrentThreadId());
            onHostThread = true;
            SetProp(w, SearchFace::kPage, reinterpret_cast<HANDLE>(SearchFace::kAttached));
            misses = 0;
            page.opening = true;
            page.queued = SearchFace::RefreshMessage() &&
                          PostMessage(w, SearchFace::RefreshMessage(), 0, 0);
            if (!page.queued) Update(w, true);
        } catch (...) { page.Clear(); }
        return FALSE;
    }, 0);
    checking = false;
}

LRESULT WINAPI OnMessage(const MSG* msg) {
    if (!attached && enabled && !g_unloading) TryAttach();
    if (onHostThread && !g_unloading && page.dock.window) FollowSlide();
    [[clang::musttail]] return dispatch(msg);
}

void ReadOptions() {
    enabled = Wh_GetIntSetting(L"FitSearch") != 0;
    maxBarDip = ClampInt(Wh_GetIntSetting(L"RowHeight"), 24, 200) *
                ClampInt(Wh_GetIntSetting(L"MaxRows"), 1, 10);
}

bool Init() {
    ReadOptions();
    return WindhawkUtils::SetFunctionHook(DispatchMessageW, OnMessage, &dispatch);
}

void Settings() {
    ReadOptions();
    if (HWND hwnd = attached) {
        RunFromWindowThread(hwnd, [](void* p) {
            Update(static_cast<HWND>(p), true);
        }, hwnd);
    }
}

void Stop(bool final) {
    g_unloading = true;
    const auto deadline = GetTickCount64() + kCleanupRetryMs;
    for (int attempt = 0; ; ++attempt) {
        HWND hwnd = attached;
        if (!hwnd) break;
        if (attempt && !final) break;
        // Suspension can consume the entire retry budget during one send.
        if (attempt >= 3 && GetTickCount64() >= deadline) break;
        if (attempt) Sleep(100);
        RunFromWindowThread(hwnd, [](void* p) {
            HWND w = static_cast<HWND>(p);
            if (attached != w) return;
            onHostThread = false;
            RemoveProp(w, SearchFace::kPage);
            page.Clear();
            UINT_PTR id = reinterpret_cast<UINT_PTR>(Subclass);
            // SearchHost can load common controls v5.82, which doesn't
            // expose GetWindowSubclass by name. Never import that function.
            if (RemoveWindowSubclass(w, Subclass, id)) attached = nullptr;
        }, hwnd);
    }
    if (final) {
        const bool drained = FinishUiCallbacks(callbacks, deadline);
        if (attached || !drained || g_detachUncertain)
            KeepCallbackCodeLoaded(attached ? L"Search subclass" :
                                   !drained ? L"Search callback" : L"Search hook");
    }
}
} // namespace SearchLayout

BOOL Wh_ModInit() {
    if (g_unloading) {
        Wh_Log(L"Previous instance still releasing UI callbacks; restart this process");
        return FALSE;
    }
    WCHAR path[MAX_PATH];
    auto n = GetModuleFileName(nullptr, path, ARRAYSIZE(path));
    if (!n || n >= ARRAYSIZE(path)) return FALSE;
    const auto* base = wcsrchr(path, L'\\');
    if (!base) return FALSE;
    if (!_wcsicmp(base + 1, L"SearchHost.exe")) {
        SearchLayout::isHost = true;
        return SearchLayout::Init();
    }
    if (_wcsicmp(base + 1, L"explorer.exe")) return FALSE;
    Wh_Log(L">");

    LoadSettings();

    // Each hook is optional. If one can't be set, the part that needs it stays
    // off and the mod still loads.

    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                        &CreateWindowExW_Original)) {
        Wh_Log(L"CreateWindowExW hook failed");
    }

    HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
    TrayVisibility::Install(kernelBase);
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
    if (SearchLayout::isHost) { return; }
    TrayVisibility::SetEnabled(g_settings.showAllTrayIcons);
    Wh_Log(L">");
    Wh_Log(L"Loaded " WH_MOD_VERSION L": rows %d (effective %d), multirow %d, row height %d",
           g_settings.rows.load(), g_effectiveRows.load(),
           g_settings.multirowLayout.load(), g_settings.rowHeight.load());

    if (GetTaskbarUiWnd()) {
        Wh_Log(L"Taskbar XAML island found, connecting");
        InjectTAPOnce();
    }

    StartBarWindows();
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

void Wh_ModBeforeUninit() {
    if (SearchLayout::isHost) { SearchLayout::Stop(false); return; }
    Wh_Log(L">");
    g_unloading = true;
    TrayVisibility::Shutdown();
    StopGrips();
}

void Wh_ModUninit() {
    if (SearchLayout::isHost) { SearchLayout::Stop(true); return; }
    Wh_Log(L">");

    g_unloading = true;

    // An advise that is still running must end before the unadvise.
    JoinAdviseThreads();

    auto unadvisedWatcher = ExchangeVisualTreeWatcher(nullptr);
    const auto deadline = GetTickCount64() + kCleanupRetryMs;
    if (unadvisedWatcher) unadvisedWatcher->Retire();
    bool clean = RunOnTrackedThreads(RestoreAllForCurrentThread, deadline);
    {
        std::lock_guard guard(Taskbars::windowsMutex);
        Taskbars::windows.clear();
    }

    // Current watcher first. A replaced watcher may have been the only
    // one called on another thread. Clean each thread's timer just once.
    std::vector<DWORD> cleaned;
    auto releaseThreadState = [&](auto& watcher) {
        if (!watcher) return;
        auto hooks = watcher->TestHooks();
        for (DWORD id : watcher->GetCallbackThreadIds()) {
            if (std::find(cleaned.begin(), cleaned.end(), id) != cleaned.end()) continue;
            cleaned.push_back(id);
            RequireThreadFence(id);
            clean &= ReachUiThread(id, deadline, [&](HWND hwnd) {
                return RunFromWindowThread(hwnd, FinalDiagReleaseForCurrentThread,
                                           hooks.get());
            });
        }
    };
    releaseThreadState(unadvisedWatcher);
    for (auto& watcher : g_retiredWatchers) releaseThreadState(watcher);
    clean &= StopGrips(deadline);
    clean &= StopBarFills(deadline);
    clean &= UnregisterGripClass();
    bool drained = DrainFrames(g_watcherDepth, deadline) &&
                   FinishUiCallbacks(g_activeDragCallbacks, deadline) && !g_watcherDepth;
    // XAML can call through raw pointers. Do not release the object if
    // disconnection or return from its previous calls is still in doubt.
    bool detached = true;
    auto releaseWatcher = [&](auto& watcher) {
        if (!watcher) return;
        if (!watcher->Detached()) detached = false;
        if (!drained || !watcher->Detached()) watcher.detach();
        else watcher = nullptr;
    };
    releaseWatcher(unadvisedWatcher);
    for (auto& watcher : g_retiredWatchers) releaseWatcher(watcher);
    g_retiredWatchers.clear();
    if (!detached || !clean || !drained || g_detachUncertain)
        KeepCallbackCodeLoaded(!detached ? L"XAML disconnect" :
                               !clean ? L"UI cleanup" :
                               !drained ? L"UI callback" : L"event or hook removal");

    RequestTaskbarRecalc(true);
}

void Wh_ModSettingsChanged() {
    if (SearchLayout::isHost) { SearchLayout::Settings(); return; }
    Wh_Log(L">");

    g_pendingHeightRows = 0;
    bool oldResizeEnabled = g_settings.edgeResizeEnabled;
    ++g_styleRevision;
    int oldRowsSetting = g_settings.rows;
    LoadSettings();
    TrayVisibility::SetEnabled(g_settings.showAllTrayIcons);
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

    if (oldResizeEnabled != g_settings.edgeResizeEnabled ||
        (!g_settings.edgeResizeEnabled && !g_settings.solidBackground)) StopGrips();
    if (!g_settings.solidBackground) StopBarFills();
    StartBarWindows();

    ApplyRowsEverywhere(/*forceRecalc=*/true);
}
#endif // ANDKON_GEOMETRY_TEST

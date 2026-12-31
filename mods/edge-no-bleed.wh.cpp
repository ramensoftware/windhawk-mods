// ==WindhawkMod==
// @id              edge-no-bleed
// @name            Edge No Bleed
// @description     Eliminates 1-2px screen edge gaps where desktop wallpaper bleeds behind maximized windows.
// @version         1.1
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @homepage        https://github.com/Dev-StudioCode/Edge-No-Bleed
// @include         windhawk.exe
// @compilerOptions -ldwmapi -lgdi32 -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Edge No Bleed

Eliminates the persistent 1-2px margin gap where desktop wallpaper bleeds through along screen edges behind maximized windows.

## The Problem

On Windows 10 and 11, users running dark-mode themes, IDEs, terminals, and browsers frequently notice a razor-thin 1-2px strip of desktop wallpaper leaking through along the edges of maximized windows (especially at the bottom or side monitor borders).

### Why This Happens

* **DWM Frame Padding & Fractional DPI Rounding:** Windows calculates maximized client coordinates by converting logical device-independent units into physical screen pixels. At fractional display scaling factors (such as 125%, 150%, or 175%), rounding calculations frequently leave a 1-2 physical pixel deficit against the work area, exposing bright desktop wallpaper pixels.
* **Chromium/Electron Auto-Hide Client Inset:** When a bottom auto-hide taskbar is active, Chromium and Electron apps shrink their maximized client rectangle by 2px at the bottom in `WM_NCCALCSIZE`, leaving a 2px gap at the bottom of the screen even when `DWMWA_EXTENDED_FRAME_BOUNDS` reaches the monitor edge.

## How It Works

`Edge No Bleed` runs as a dedicated tool mod within Windhawk without injecting invasive hooks into third-party processes. It monitors window position and state changes via out-of-context WinEvents on a dedicated message-loop worker thread:

1. **Maximized Window Edge Clamping (Default On):** Measures true visible frame bounds using `DwmGetWindowAttribute(DWMWA_EXTENDED_FRAME_BOUNDS)` against `MONITORINFO::rcWork` and expands resizable maximized windows by the 1-2px fractional discrepancy while safely skipping non-resizable and DPI-unaware fixed-canvas apps.
2. **Seal Bottom Client Inset (Optional):** When enabled, places a click-through, edge-matched 1-4px cover strip over the bottom client inset of maximized windows (hiding immediately via a dedicated low-level mouse hook thread when the cursor approaches the bottom edge so auto-hide taskbars reveal normally).

## Manual System Tweaks for Video & Hardware Overlay (MPO) Bleed

If you also see 1px lines on playing `<video>` elements, YouTube thumbnail hovers, or transparent taskbar edges that do not appear in software screenshots at fractional scaling (such as 125% on Intel Iris Xe), those occur inside DWM/GPU hardware planes rather than window bounds. You can apply these optional Windows tweaks manually (run from an elevated Command Prompt and restart Windows to apply; delete the values to revert):

* **Disable DWM Multi-Plane Overlays (MPO):**
  `reg add "HKLM\SOFTWARE\Microsoft\Windows\Dwm" /v OverlayTestMode /t REG_DWORD /d 5 /f`
* **Disable Intel Panel Self-Refresh 2 (PSR2) on Intel Graphics:**
  Disable **Panel Self-Refresh** in Intel Graphics Command Center.
* **Disable Transparency Effects:** Toggle **Settings > Personalization > Colors > Transparency effects** off.

## Comparison With Other Mods

* **Maximized Window Margins:** That mod intentionally adds large margins (10px to 200px, macOS-style) by shrinking the system work area with AppBars. `Edge No Bleed` does the opposite: it eliminates unwanted 1-2px fractional DPI gaps so maximized windows sit completely flush.
* **Classic Maximized Windows Fix:** That mod is exclusively designed for the legacy Classic 3D Theme on Windows 10/11 using region clipping (`SetWindowRgn`). `Edge No Bleed` targets standard modern DWM themes and dark-mode setups.
* **Taskbar auto-hide fine tuning / Taskbar auto-hide custom activation area:** Those Explorer mods customize when and how the Windows taskbar itself hides or activates on hover. `Edge No Bleed` focuses on maximized window edge clamping and sealing the 1-4px bottom client inset without hooking `explorer.exe`.

## More Mods by Dev-StudioCode
- [Remove Shortcut Arrow Icons](https://windhawk.net/mods/remove-shortcut-arrows)
- [Safe Audio & Headphone Volume Guard](https://windhawk.net/mods/audio-hardware-volume-preset)
- [Bluetooth Auto Toggle](https://windhawk.net/mods/bluetooth-auto-toggle)
- [Bluetooth No Sleep](https://windhawk.net/mods/bluetooth-no-sleep)
- [Virtual Desktop Wallpaper Switch](https://windhawk.net/mods/virtual-desktop-wallpaper-switch)
- [Voicemeeter Auto Output Select](https://windhawk.net/mods/voicemeeter-auto-output-select)
- [ZoneShift - Per-App Timezone Spoofer](https://windhawk.net/mods/zoneshift)
- [TimeTrack](https://windhawk.net/mods/timetrack)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- clampBottom: true
  $name: 'Clamp Bottom Edge'
  $description: 'Extends maximized window frames flush against the bottom monitor boundary.'
- clampSides: true
  $name: 'Clamp Side Edges'
  $description: 'Extends maximized window frames flush against left and right monitor boundaries.'
- clampTop: false
  $name: 'Clamp Top Edge'
  $description: 'Extends maximized window frames flush against the top monitor boundary if an appbar or top taskbar leaves a gap.'
- maxGapCompensationPx: 2
  $name: 'Maximum Gap Compensation'
  $description: 'Maximum gap in pixels to compensate for fractional DPI rounding (1 to 8, default 2).'
- preserveAutoHideTaskbar: true
  $name: 'Preserve Auto-Hide Taskbar Strip'
  $description: 'Preserves the 1px edge strip when an auto-hide taskbar is docked at that edge (ignored for bottom edge if Seal Bottom Client Inset is enabled).'
- sealBottomClientInset: false
  $name: 'Seal Bottom Client Inset'
  $description: 'Places a click-through, edge-matched cover strip over the 1-4px bottom client inset under maximized windows (such as Chromium apps with an auto-hide taskbar), hiding automatically when the cursor approaches the bottom edge.'
*/
// ==/WindhawkModSettings==

#include <windhawk_api.h>
#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>

#include <algorithm>
#include <cstdlib>
#include <unordered_map>
#include <utility>
#include <vector>

#ifndef ABM_GETAUTOHIDEBAREX
#define ABM_GETAUTOHIDEBAREX 0x0000000b
#endif

// ---------------------------------------------------------------------------
// Settings and State
// ---------------------------------------------------------------------------

struct Settings {
    bool clampBottom = true;
    bool clampSides = true;
    bool clampTop = false;
    int maxGapCompensationPx = 2;
    bool preserveAutoHideTaskbar = true;
    bool sealBottomClientInset = false;
} g_settings;

struct WindowAdjustState {
    DWORD lastAdjustTick = 0;
    int adjustCount = 0;
};

struct EdgeSealWindowState {
    HWND hwndSeal = nullptr;
    RECT lastBounds = {};
    RECT monitorRect = {};
    COLORREF lastColor = RGB(0, 0, 0);
    bool visible = false;
    DWORD lastWakeTick = 0;
};

static std::unordered_map<HWND, WindowAdjustState> g_adjustStates;
static std::unordered_map<HMONITOR, EdgeSealWindowState> g_edgeSealWindows;
static std::vector<HWINEVENTHOOK> g_winEventHooks;
static ATOM g_edgeSealClassAtom = 0;
static HANDLE g_workerThread = nullptr;
static DWORD g_workerThreadId = 0;
static HANDLE g_mouseThread = nullptr;
static DWORD g_mouseThreadId = 0;
static HHOOK g_mouseHook = nullptr;
static UINT_PTR g_resealTimerId = 0;
static UINT_PTR g_debounceTimerId = 0;

constexpr const WCHAR* kEdgeSealClassName = L"EdgeNoBleedSealBar";
constexpr UINT kReloadSettingsMsg = WM_APP + 1;
constexpr UINT kWakeSealMsg = WM_APP + 2;
constexpr UINT kDisplayChangeMsg = WM_APP + 3;
constexpr int kMouseWakeMarginPx = 4;
constexpr DWORD kSealWakeCooldownMs = 1000;
constexpr UINT kDebounceDelayMs = 50;

static void LoadSettings() {
    g_settings.clampBottom = Wh_GetIntSetting(L"clampBottom") != 0;
    g_settings.clampSides = Wh_GetIntSetting(L"clampSides") != 0;
    g_settings.clampTop = Wh_GetIntSetting(L"clampTop") != 0;
    int maxGap = Wh_GetIntSetting(L"maxGapCompensationPx");
    g_settings.maxGapCompensationPx = std::clamp(maxGap, 1, 8);
    g_settings.preserveAutoHideTaskbar = Wh_GetIntSetting(L"preserveAutoHideTaskbar") != 0;
    g_settings.sealBottomClientInset = Wh_GetIntSetting(L"sealBottomClientInset") != 0;
}

// ---------------------------------------------------------------------------
// DPI Awareness & Window Safety Helpers
// ---------------------------------------------------------------------------

static bool IsDpiUnawareWindow(HWND hwnd) {
    using GetWindowDpiAwarenessContext_t = HANDLE(WINAPI*)(HWND);
    using GetAwarenessFromDpiAwarenessContext_t = int(WINAPI*)(HANDLE);

    static HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    static auto pGetWindowDpiAwarenessContext =
        hUser32 ? reinterpret_cast<GetWindowDpiAwarenessContext_t>(
                      GetProcAddress(hUser32, "GetWindowDpiAwarenessContext"))
                : nullptr;
    static auto pGetAwarenessFromDpiAwarenessContext =
        hUser32 ? reinterpret_cast<GetAwarenessFromDpiAwarenessContext_t>(
                      GetProcAddress(hUser32, "GetAwarenessFromDpiAwarenessContext"))
                : nullptr;

    if (!pGetWindowDpiAwarenessContext || !pGetAwarenessFromDpiAwarenessContext) {
        return false;
    }

    HANDLE ctx = pGetWindowDpiAwarenessContext(hwnd);
    if (!ctx) {
        return false;
    }

    // DPI_AWARENESS_UNAWARE == 0. Cross-DPI SetWindowPos on GDI-scaled unaware apps
    // (such as fixed-canvas audio mixers) can stretch them vertically.
    return pGetAwarenessFromDpiAwarenessContext(ctx) == 0;
}

static bool IsWindowCloaked(HWND hwnd) {
    DWORD cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
           cloaked != 0;
}

static bool IsTaskbarWindow(HWND hwnd) {
    WCHAR className[64];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) > 0) {
        return wcscmp(className, L"Shell_TrayWnd") == 0 ||
               wcscmp(className, L"Shell_SecondaryTrayWnd") == 0;
    }
    return false;
}

static bool IsShellOrDesktopWindow(HWND hwnd) {
    WCHAR className[64];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) > 0) {
        if (wcscmp(className, L"Progman") == 0 ||
            wcscmp(className, L"WorkerW") == 0 ||
            wcscmp(className, L"Shell_TrayWnd") == 0 ||
            wcscmp(className, L"Shell_SecondaryTrayWnd") == 0 ||
            wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
            return true;
        }
    }
    return false;
}

static bool IsEdgeSealWindowClass(HWND hwnd) {
    WCHAR className[64];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) > 0) {
        return wcscmp(className, kEdgeSealClassName) == 0;
    }
    return false;
}

static bool IsNonBlockingOverlayWindow(HWND hwnd) {
    if (IsWindowCloaked(hwnd)) {
        return true;
    }
    WCHAR className[64];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) > 0) {
        if (wcscmp(className, L"VirtualDesktopGestureSwitcher") == 0) {
            return true;
        }
    }
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    return (exStyle & WS_EX_TRANSPARENT) != 0 &&
           (exStyle & (WS_EX_TOOLWINDOW | WS_EX_LAYERED)) != 0;
}

static bool IsCursorNearBottomEdge(const RECT& rcMon, POINT pt) {
    return pt.x >= rcMon.left && pt.x < rcMon.right &&
           pt.y >= rcMon.bottom - kMouseWakeMarginPx && pt.y <= rcMon.bottom;
}

static bool HasAutoHideTaskbarOnEdge(HMONITOR hMon, UINT edge) {
    MONITORINFO mi = {};
    mi.cbSize = sizeof(MONITORINFO);
    if (!GetMonitorInfoW(hMon, &mi)) {
        return false;
    }

    APPBARDATA abd = {};
    abd.cbSize = sizeof(APPBARDATA);
    abd.uEdge = edge;
    abd.rc = mi.rcMonitor;

    HWND hAutoHide = (HWND)SHAppBarMessage(ABM_GETAUTOHIDEBAREX, &abd);
    return hAutoHide != nullptr;
}

// ---------------------------------------------------------------------------
// Bottom Client-Inset Cover Strip (Dedicated Mouse-Hook Thread + Seal Window)
// ---------------------------------------------------------------------------

static bool IsEligibleMaximizedWindow(HWND hwnd, HMONITOR targetMon) {
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd) ||
        !IsZoomed(hwnd) || IsWindowCloaked(hwnd)) {
        return false;
    }
    if (IsShellOrDesktopWindow(hwnd) || IsTaskbarWindow(hwnd) || IsEdgeSealWindowClass(hwnd)) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_THICKFRAME) == 0 || (style & WS_MAXIMIZEBOX) == 0) {
        return false;
    }
    if (IsDpiUnawareWindow(hwnd)) {
        return false;
    }
    return MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) == targetMon;
}

static bool GetMaximizedBottomClientGap(HWND hwnd, const RECT& rcMon, int* outClientBottom) {
    RECT rcFrame = {};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rcFrame, sizeof(rcFrame)))) {
        return false;
    }
    // Only apply to windows snapped/maximized to the full monitor height, not F11 fullscreen.
    if (std::abs(rcFrame.bottom - rcMon.bottom) > 2 || rcFrame.top > rcMon.top + 2) {
        return false;
    }

    RECT rcClient = {};
    POINT ptOrigin = {0, 0};
    if (!GetClientRect(hwnd, &rcClient) || !ClientToScreen(hwnd, &ptOrigin)) {
        return false;
    }

    int clientBottom = ptOrigin.y + rcClient.bottom;
    int gap = rcMon.bottom - clientBottom;
    if (gap >= 1 && gap <= 4) {
        *outClientBottom = clientBottom;
        return true;
    }
    return false;
}

static COLORREF SampleWindowBottomEdgeColor(const RECT& rcMon, int sampleY) {
    int width = rcMon.right - rcMon.left;
    if (width <= 0) {
        return RGB(0, 0, 0);
    }

    HDC hdcScreen = GetDC(nullptr);
    if (!hdcScreen) {
        return RGB(0, 0, 0);
    }

    constexpr int kSamples = 9;
    COLORREF samples[kSamples] = {};
    int validCount = 0;

    for (int i = 0; i < kSamples; i++) {
        int x = rcMon.left + ((width * (i + 1)) / (kSamples + 1));
        COLORREF c = GetPixel(hdcScreen, x, sampleY);
        if (c != CLR_INVALID) {
            samples[validCount++] = c;
        }
    }
    ReleaseDC(nullptr, hdcScreen);

    if (validCount == 0) {
        return RGB(0, 0, 0);
    }

    int bestIdx = 0;
    int bestCount = 0;
    for (int i = 0; i < validCount; i++) {
        int freq = 0;
        for (int j = 0; j < validCount; j++) {
            if (samples[i] == samples[j]) {
                freq++;
            }
        }
        if (freq > bestCount) {
            bestCount = freq;
            bestIdx = i;
        }
    }

    return samples[bestIdx];
}

static LRESULT CALLBACK EdgeSealWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_ERASEBKGND) {
        return 1;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps = {};
        HDC hdc = BeginPaint(hwnd, &ps);
        COLORREF color = static_cast<COLORREF>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        HBRUSH brush = CreateSolidBrush(color);
        if (brush) {
            FillRect(hdc, &ps.rcPaint, brush);
            DeleteObject(brush);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    if (msg == WM_NCHITTEST) {
        return HTTRANSPARENT;
    }
    if (msg == WM_DISPLAYCHANGE && g_workerThreadId != 0) {
        PostThreadMessageW(g_workerThreadId, kDisplayChangeMsg, 0, 0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static bool EnsureEdgeSealWindowClass() {
    if (g_edgeSealClassAtom != 0) {
        return true;
    }
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = EdgeSealWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kEdgeSealClassName;
    g_edgeSealClassAtom = RegisterClassExW(&wc);
    return g_edgeSealClassAtom != 0;
}

static HWND EnsureEdgeSealWindow(HMONITOR hMon) {
    auto& state = g_edgeSealWindows[hMon];
    if (state.hwndSeal && IsWindow(state.hwndSeal)) {
        return state.hwndSeal;
    }
    if (!EnsureEdgeSealWindowClass()) {
        return nullptr;
    }
    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT |
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kEdgeSealClassName,
        L"",
        WS_POPUP,
        0, 0, 0, 0,
        nullptr, nullptr, GetModuleHandleW(nullptr), nullptr
    );
    if (hwnd) {
        SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        state.hwndSeal = hwnd;
        state.visible = false;
    }
    return hwnd;
}

static void HideEdgeSealForMonitor(HMONITOR hMon) {
    auto it = g_edgeSealWindows.find(hMon);
    if (it != g_edgeSealWindows.end() && it->second.visible && IsWindow(it->second.hwndSeal)) {
        ShowWindow(it->second.hwndSeal, SW_HIDE);
        it->second.visible = false;
    }
}

static void HideAllEdgeSeals() {
    for (auto& [hMon, state] : g_edgeSealWindows) {
        if (state.visible && IsWindow(state.hwndSeal)) {
            ShowWindow(state.hwndSeal, SW_HIDE);
        }
        state.visible = false;
    }
}

static void DestroyAllEdgeSeals() {
    for (auto& [hMon, state] : g_edgeSealWindows) {
        if (state.hwndSeal && IsWindow(state.hwndSeal)) {
            DestroyWindow(state.hwndSeal);
        }
    }
    g_edgeSealWindows.clear();
    if (g_edgeSealClassAtom != 0) {
        UnregisterClassW(kEdgeSealClassName, GetModuleHandleW(nullptr));
        g_edgeSealClassAtom = 0;
    }
}

static bool IsTaskbarExpandedOnMonitor(HWND hwnd, HMONITOR hMon, const RECT& rcMon) {
    if (!hwnd || !IsWindowVisible(hwnd)) {
        return false;
    }
    if (MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) != hMon) {
        return false;
    }
    RECT rcTray = {};
    if (GetWindowRect(hwnd, &rcTray)) {
        // Hidden auto-hide taskbar sits within ~6px of rcMon.bottom.
        if (rcTray.top < rcMon.bottom - 6 && rcTray.bottom >= rcMon.bottom - 6) {
            return true;
        }
    }
    return false;
}

static bool IsExpandedBottomTaskbarPresent(HMONITOR hMon, const RECT& rcMon) {
    HWND primary = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (IsTaskbarExpandedOnMonitor(primary, hMon, rcMon)) {
        return true;
    }
    HWND secondary = nullptr;
    while ((secondary = FindWindowExW(nullptr, secondary, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr) {
        if (IsTaskbarExpandedOnMonitor(secondary, hMon, rcMon)) {
            return true;
        }
    }
    return false;
}

static HWND FindTopMaximizedWindowOnMonitor(HMONITOR hMon, const RECT& stripRect) {
    for (HWND hwnd = GetTopWindow(nullptr); hwnd != nullptr; hwnd = GetWindow(hwnd, GW_HWNDNEXT)) {
        if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
            continue;
        }
        if (IsEdgeSealWindowClass(hwnd) || IsTaskbarWindow(hwnd) ||
            IsShellOrDesktopWindow(hwnd) || IsNonBlockingOverlayWindow(hwnd)) {
            continue;
        }
        if (IsEligibleMaximizedWindow(hwnd, hMon)) {
            return hwnd;
        }
        if (MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) == hMon) {
            RECT rcWin = {};
            RECT rcDummy = {};
            if (GetWindowRect(hwnd, &rcWin) && IntersectRect(&rcDummy, &rcWin, &stripRect)) {
                return nullptr;
            }
        }
    }
    return nullptr;
}

static void EnsureResealTimer(bool needed) {
    if (needed && g_resealTimerId == 0) {
        g_resealTimerId = SetTimer(nullptr, 0, 250, nullptr);
    } else if (!needed && g_resealTimerId != 0) {
        KillTimer(nullptr, g_resealTimerId);
        g_resealTimerId = 0;
    }
}

static void EnsureDebounceTimer(bool needed) {
    if (needed) {
        g_debounceTimerId = SetTimer(nullptr, g_debounceTimerId, kDebounceDelayMs, nullptr);
    } else if (g_debounceTimerId != 0) {
        KillTimer(nullptr, g_debounceTimerId);
        g_debounceTimerId = 0;
    }
}

static bool UpdateBottomEdgeSealForMonitor(HMONITOR hMon) {
    if (!g_settings.sealBottomClientInset || !HasAutoHideTaskbarOnEdge(hMon, ABE_BOTTOM)) {
        HideEdgeSealForMonitor(hMon);
        return false;
    }

    MONITORINFO mi = {};
    mi.cbSize = sizeof(MONITORINFO);
    if (!GetMonitorInfoW(hMon, &mi)) {
        HideEdgeSealForMonitor(hMon);
        return false;
    }

    auto& state = g_edgeSealWindows[hMon];
    state.monitorRect = mi.rcMonitor;

    POINT pt = {};
    if (GetCursorPos(&pt) && IsCursorNearBottomEdge(mi.rcMonitor, pt)) {
        HideEdgeSealForMonitor(hMon);
        state.lastWakeTick = GetTickCount();
        return true;
    }

    if (GetTickCount() - state.lastWakeTick < kSealWakeCooldownMs) {
        HideEdgeSealForMonitor(hMon);
        return true;
    }

    if (IsExpandedBottomTaskbarPresent(hMon, mi.rcMonitor)) {
        HideEdgeSealForMonitor(hMon);
        return true;
    }

    RECT probeStrip = {mi.rcMonitor.left, mi.rcMonitor.bottom - 4, mi.rcMonitor.right, mi.rcMonitor.bottom};
    HWND hMax = FindTopMaximizedWindowOnMonitor(hMon, probeStrip);
    if (!hMax) {
        HideEdgeSealForMonitor(hMon);
        return false;
    }

    int clientBottom = 0;
    if (!GetMaximizedBottomClientGap(hMax, mi.rcMonitor, &clientBottom)) {
        HideEdgeSealForMonitor(hMon);
        return false;
    }

    HWND hSeal = EnsureEdgeSealWindow(hMon);
    if (!hSeal) {
        return false;
    }

    RECT targetBounds = {mi.rcMonitor.left, clientBottom, mi.rcMonitor.right, mi.rcMonitor.bottom};
    COLORREF edgeColor = SampleWindowBottomEdgeColor(mi.rcMonitor, clientBottom - 2);

    bool boundsChanged = !EqualRect(&state.lastBounds, &targetBounds);
    bool colorChanged = (state.lastColor != edgeColor);

    if (colorChanged) {
        SetWindowLongPtrW(hSeal, GWLP_USERDATA, static_cast<LONG_PTR>(edgeColor));
        state.lastColor = edgeColor;
    }

    if (!state.visible || boundsChanged) {
        SetWindowPos(
            hSeal, HWND_TOPMOST,
            targetBounds.left, targetBounds.top,
            targetBounds.right - targetBounds.left,
            targetBounds.bottom - targetBounds.top,
            SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_ASYNCWINDOWPOS
        );
        state.lastBounds = targetBounds;
        state.visible = true;
    }

    if (colorChanged || boundsChanged) {
        InvalidateRect(hSeal, nullptr, TRUE);
    }

    return false;
}

static BOOL CALLBACK RefreshSealMonitorProc(HMONITOR hMon, HDC, LPRECT, LPARAM lp) {
    bool* anyNeedsTick = reinterpret_cast<bool*>(lp);
    if (UpdateBottomEdgeSealForMonitor(hMon)) {
        *anyNeedsTick = true;
    }
    return TRUE;
}

static void RefreshAllBottomEdgeSeals() {
    if (!g_settings.sealBottomClientInset) {
        EnsureResealTimer(false);
        HideAllEdgeSeals();
        return;
    }
    bool anyNeedsTick = false;
    EnumDisplayMonitors(nullptr, nullptr, RefreshSealMonitorProc,
                        reinterpret_cast<LPARAM>(&anyNeedsTick));
    EnsureResealTimer(anyNeedsTick);
}

// Dedicated low-level mouse hook thread so blocking DWM/SetWindowPos work on the
// worker thread can never delay input events or cause Windows to drop the hook.
static LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && wParam == WM_MOUSEMOVE && g_workerThreadId != 0) {
        const auto* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        // Quick bottom-edge check using virtual/monitor bounds via MonitorFromPoint
        static HMONITOR s_zoneMonitor = nullptr;
        HMONITOR hMon = MonitorFromPoint(ms->pt, MONITOR_DEFAULTTONULL);
        MONITORINFO mi = {};
        mi.cbSize = sizeof(MONITORINFO);
        HMONITOR zoneMon = (hMon && GetMonitorInfoW(hMon, &mi) &&
                            IsCursorNearBottomEdge(mi.rcMonitor, ms->pt)) ? hMon : nullptr;
        if (zoneMon && zoneMon != s_zoneMonitor) {
            PostThreadMessageW(g_workerThreadId, kWakeSealMsg,
                               reinterpret_cast<WPARAM>(zoneMon), 0);
        }
        s_zoneMonitor = zoneMon;
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

static DWORD WINAPI MouseHookThread(LPVOID param) {
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc,
                                    GetModuleHandleW(nullptr), 0);
    if (!g_mouseHook) {
        Wh_Log(L"SetWindowsHookExW(WH_MOUSE_LL) failed: %u", GetLastError());
    }
    SetEvent(reinterpret_cast<HANDLE>(param));

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    return 0;
}

static void SyncMouseHookThread() {
    if (g_settings.sealBottomClientInset) {
        if (!g_mouseThread) {
            HANDLE readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            if (readyEvent) {
                g_mouseThread = CreateThread(nullptr, 0, MouseHookThread, readyEvent, 0, &g_mouseThreadId);
                if (g_mouseThread) {
                    WaitForSingleObject(readyEvent, INFINITE);
                } else {
                    Wh_Log(L"CreateThread(MouseHookThread) failed: %u", GetLastError());
                }
                CloseHandle(readyEvent);
            }
        }
    } else if (g_mouseThread && g_mouseThreadId) {
        PostThreadMessageW(g_mouseThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_mouseThread, INFINITE);
        CloseHandle(g_mouseThread);
        g_mouseThread = nullptr;
        g_mouseThreadId = 0;
    }
}

// ---------------------------------------------------------------------------
// Window Geometry Inspection & Clamping
// ---------------------------------------------------------------------------

static void CheckAndClampWindow(HWND hwnd) {
    if (GetAncestor(hwnd, GA_ROOT) != hwnd) {
        return;
    }

    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return;
    }

    if (!IsZoomed(hwnd)) {
        auto it = g_adjustStates.find(hwnd);
        if (it != g_adjustStates.end()) {
            it->second.adjustCount = 0;
        }
        return;
    }

    if (IsShellOrDesktopWindow(hwnd) || IsEdgeSealWindowClass(hwnd) || IsWindowCloaked(hwnd)) {
        return;
    }

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_THICKFRAME) == 0 || (style & WS_MAXIMIZEBOX) == 0) {
        return;
    }

    if (IsDpiUnawareWindow(hwnd)) {
        return;
    }

    DWORD now = GetTickCount();
    auto& state = g_adjustStates[hwnd];

    if (now - state.lastAdjustTick < 250) {
        return;
    }

    if (state.adjustCount >= 3) {
        return;
    }

    HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!hMon) {
        return;
    }

    MONITORINFO mi = {};
    mi.cbSize = sizeof(MONITORINFO);
    if (!GetMonitorInfoW(hMon, &mi)) {
        return;
    }

    RECT rcFrame = {};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rcFrame, sizeof(rcFrame)))) {
        return;
    }

    int adjustBottom = 0;
    int adjustRight = 0;
    int adjustLeft = 0;
    int adjustTop = 0;

    if (g_settings.clampBottom) {
        int gapBottom = mi.rcWork.bottom - rcFrame.bottom;
        if (gapBottom > 0 && gapBottom <= g_settings.maxGapCompensationPx) {
            bool skipBottom = g_settings.preserveAutoHideTaskbar &&
                              !g_settings.sealBottomClientInset &&
                              HasAutoHideTaskbarOnEdge(hMon, ABE_BOTTOM);
            if (!skipBottom) {
                adjustBottom = gapBottom;
            }
        }
    }

    if (g_settings.clampSides) {
        int gapLeft = rcFrame.left - mi.rcWork.left;
        if (gapLeft > 0 && gapLeft <= g_settings.maxGapCompensationPx) {
            bool skipLeft = g_settings.preserveAutoHideTaskbar && HasAutoHideTaskbarOnEdge(hMon, ABE_LEFT);
            if (!skipLeft) {
                adjustLeft = gapLeft;
            }
        }

        int gapRight = mi.rcWork.right - rcFrame.right;
        if (gapRight > 0 && gapRight <= g_settings.maxGapCompensationPx) {
            bool skipRight = g_settings.preserveAutoHideTaskbar && HasAutoHideTaskbarOnEdge(hMon, ABE_RIGHT);
            if (!skipRight) {
                adjustRight = gapRight;
            }
        }
    }

    if (g_settings.clampTop) {
        int gapTop = rcFrame.top - mi.rcWork.top;
        if (gapTop > 0 && gapTop <= g_settings.maxGapCompensationPx) {
            bool skipTop = g_settings.preserveAutoHideTaskbar && HasAutoHideTaskbarOnEdge(hMon, ABE_TOP);
            if (!skipTop) {
                adjustTop = gapTop;
            }
        }
    }

    if (adjustBottom > 0 || adjustRight > 0 || adjustLeft > 0 || adjustTop > 0) {
        RECT rcWindow = {};
        if (!GetWindowRect(hwnd, &rcWindow)) {
            return;
        }

        state.lastAdjustTick = now;
        state.adjustCount++;

        int newLeft = rcWindow.left - adjustLeft;
        int newTop = rcWindow.top - adjustTop;
        int newWidth = (rcWindow.right - rcWindow.left) + adjustLeft + adjustRight;
        int newHeight = (rcWindow.bottom - rcWindow.top) + adjustTop + adjustBottom;

        SetWindowPos(hwnd, nullptr, newLeft, newTop, newWidth, newHeight,
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
    }
}

static BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    CheckAndClampWindow(hwnd);
    return TRUE;
}

static void CALLBACK WinEventProc(
    HWINEVENTHOOK hWinEventHook,
    DWORD event,
    HWND hwnd,
    LONG idObject,
    LONG idChild,
    DWORD idEventThread,
    DWORD dwmsEventTime
) {
    if (idObject == OBJID_WINDOW && idChild == CHILDID_SELF && hwnd) {
        if (event == EVENT_OBJECT_DESTROY) {
            g_adjustStates.erase(hwnd);
        } else if (!IsEdgeSealWindowClass(hwnd)) {
            if (!IsTaskbarWindow(hwnd)) {
                CheckAndClampWindow(hwnd);
            }
            if (g_settings.sealBottomClientInset) {
                if (IsTaskbarWindow(hwnd) || event == EVENT_SYSTEM_FOREGROUND ||
                    event == EVENT_SYSTEM_MOVESIZEEND ||
                    (event == EVENT_OBJECT_SHOW && IsZoomed(hwnd))) {
                    HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
                    if (hMon && UpdateBottomEdgeSealForMonitor(hMon)) {
                        EnsureResealTimer(true);
                    }
                } else if (event == EVENT_OBJECT_LOCATIONCHANGE && hwnd == GetForegroundWindow()) {
                    EnsureDebounceTimer(true);
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Worker Thread with Message Loop
// ---------------------------------------------------------------------------

static DWORD WINAPI WorkerThread(LPVOID param) {
    constexpr std::pair<DWORD, DWORD> kEventRanges[] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND},
        {EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW},
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY},
    };

    for (const auto& [first, last] : kEventRanges) {
        HWINEVENTHOOK hook = SetWinEventHook(
            first,
            last,
            nullptr,
            WinEventProc,
            0,
            0,
            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS
        );
        if (hook) {
            g_winEventHooks.push_back(hook);
        } else {
            Wh_Log(L"SetWinEventHook failed: %u", GetLastError());
        }
    }

    SyncMouseHookThread();
    EnumWindows(EnumWindowsProc, 0);
    RefreshAllBottomEdgeSeals();

    SetEvent((HANDLE)param);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == kReloadSettingsMsg) {
            LoadSettings();
            SyncMouseHookThread();
            EnumWindows(EnumWindowsProc, 0);
            RefreshAllBottomEdgeSeals();
            continue;
        }
        if (!msg.hwnd && msg.message == kDisplayChangeMsg) {
            HideAllEdgeSeals();
            EnumWindows(EnumWindowsProc, 0);
            RefreshAllBottomEdgeSeals();
            continue;
        }
        if (!msg.hwnd && msg.message == kWakeSealMsg) {
            HMONITOR hMon = reinterpret_cast<HMONITOR>(msg.wParam);
            auto it = g_edgeSealWindows.find(hMon);
            if (it != g_edgeSealWindows.end()) {
                if (it->second.visible) {
                    HideEdgeSealForMonitor(hMon);
                }
                it->second.lastWakeTick = GetTickCount();
                if (g_settings.sealBottomClientInset) {
                    EnsureResealTimer(true);
                }
            }
            continue;
        }
        if (!msg.hwnd && msg.message == WM_TIMER && msg.wParam == g_debounceTimerId) {
            EnsureDebounceTimer(false);
            RefreshAllBottomEdgeSeals();
            continue;
        }
        if (!msg.hwnd && msg.message == WM_TIMER && msg.wParam == g_resealTimerId) {
            RefreshAllBottomEdgeSeals();
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    EnsureDebounceTimer(false);
    EnsureResealTimer(false);
    g_settings.sealBottomClientInset = false;
    SyncMouseHookThread();
    DestroyAllEdgeSeals();

    for (HWINEVENTHOOK hook : g_winEventHooks) {
        UnhookWinEvent(hook);
    }
    g_winEventHooks.clear();
    g_adjustStates.clear();

    return 0;
}

// ---------------------------------------------------------------------------
// Tool Mod Lifecycle Callbacks
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"Initializing Edge No Bleed Tool Process");
    LoadSettings();

    HANDLE readyEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!readyEvent) {
        return FALSE;
    }

    g_workerThread = CreateThread(nullptr, 0, WorkerThread, readyEvent, 0, &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        CloseHandle(readyEvent);
        return FALSE;
    }

    WaitForSingleObject(readyEvent, INFINITE);
    CloseHandle(readyEvent);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"Posting reload settings message to worker thread");
    if (g_workerThreadId) {
        PostThreadMessage(g_workerThreadId, kReloadSettingsMsg, 0, 0);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninitializing Edge No Bleed Tool Process");
    if (g_workerThread && g_workerThreadId) {
        PostThreadMessage(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        g_workerThreadId = 0;
    }
}

// ---------------------------------------------------------------------------
// Tool-mod launcher boilerplate (verbatim from Windhawk wiki)
// ---------------------------------------------------------------------------

// clang-format off

// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

// clang-format on

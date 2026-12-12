// ==WindhawkMod==
// @id              taskbar-win10-tray-spacing
// @name            Taskbar Tray Icon Spacing & 2 Rows (Windows 10 / ExplorerPatcher)
// @description     Customize icon spacing and force a compact 2-row grid in the system tray on Windows 10 taskbar (including ExplorerPatcher)
// @version         1.23
// @author          Jäkubix
// @github          https://github.com/jakubix30
// @include         explorer.exe
// @compilerOptions -lcomctl32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Tray Icon Spacing & 2 Rows Grid (Windows 10 / ExplorerPatcher)

Arranges system tray icons into a compact **two-row balanced grid (50% top / 50% bottom)** on the Windows 10 taskbar (including Windows 11 with **ExplorerPatcher**), and snaps them flush against the right-side controls.

![Demonstration](https://raw.githubusercontent.com/jakubix30/mods-windhawk/main/demo_tray.png)

### Key Features
- **2 Rows Balanced Grid (50% top / 50% bottom):** Divides visible tray icons evenly across two rows.
- **Full Row-Height Slots:** Icons fill the entire per-row height (half of the taskbar height) with zero bottom gap.
- **DPI-Intelligent Startup Layout:** Never falls back to unscaled 96 DPI dimensions during Windows logon or screen resolution initialization.
- **Self-Healing Geometry:** Automatically detects and repairs undersized icon slots upon first paint or dynamic icon addition.
- **Native Explorer Right-Control Layout:** Preserves native clock, action center, and gear positioning without flicker or ghosting.
- **No Scroll Arrows:** Completely eliminates the intrusive pager scroll arrow (`>`).
- **Centered Icons & Hover Highlights:** Symmetrical horizontal and vertical padding.
- **Auto-Debounced Taskbar Resize:** Automatically recalculates geometry when dragging or resizing the taskbar.
- **Full Drag-and-Drop Support:** Freely rearrange icons across rows.

> **Note:** Only horizontal taskbars are supported (vertical taskbars are left unchanged). Do not enable this mod together with **Adjustable tray icons padding for Win10 taskbar** (`dense-tray-icons-padding-old-taskbar`), as both modify tray toolbar padding and button sizing.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- horizontalPadding: 2
  $name: Horizontal icon padding (px)
  $description: >-
    Horizontal space on each side of every notification icon.
    Default: 2px (compact).
- applyToOverflow: false
  $name: Apply to overflow menu
  $description: >-
    Also apply custom padding to the hidden icons popup (chevron overflow window).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <windhawk_utils.h>

#include <atomic>
#include <unordered_map>
#include <vector>

constexpr UINT_PTR SUBCLASS_ID_TOOLBAR       = 0x54524159; // 'TRAY'
constexpr UINT_PTR SUBCLASS_ID_PAGER         = 0x50414752; // 'PAGR'
constexpr UINT_PTR SUBCLASS_ID_NOTIFY        = 0x4E4F5446; // 'NOTF'
constexpr UINT_PTR SUBCLASS_ID_TRAYWND       = 0x54574E44; // 'TWND'
constexpr UINT_PTR SUBCLASS_ID_RIGHTCTRL     = 0x5243544C; // 'RCTL'
constexpr UINT_PTR TIMER_ID_RESIZE_RELAYOUT  = 0x5245535A; // 'RESZ'
constexpr UINT_PTR TIMER_ID_TOOLBAR_RELAYOUT = 0x54424C59; // 'TBLY'
constexpr UINT_PTR TIMER_ID_NOTIFY_RELAYOUT  = 0x4E54524C; // 'NTRL'

struct Settings {
    std::atomic<int> horizontalPadding{2};
    std::atomic<bool> applyToOverflow{false};
} g_settings;

struct OriginalToolbarState {
    DWORD style = 0;
    DWORD padding = 0;
    DWORD buttonSize = 0;
    bool valid = false;
    bool applied = false;
};

std::atomic<bool> g_unloading{false};
volatile LONG     g_wrapButtonId   = -1;
volatile LONG     g_in0464         = 0;
volatile LONG     g_inNotifySize   = 0;
HANDLE            g_stopEvent    = nullptr;
HANDLE            g_retryThread  = nullptr;

std::unordered_map<HWND, OriginalToolbarState> g_origToolbarStates;
std::vector<HWND>                              g_subclassedSecondaryTrays;

// Re-entrant guard: prevents RelayoutTray from triggering itself via
// WM_WINDOWPOSCHANGED -> SetWindowPos(pager) -> WM_WINDOWPOSCHANGED -> ...
volatile LONG g_layoutDepth = 0;

inline bool LayoutDepthTryEnter() {
    if (InterlockedIncrement(&g_layoutDepth) == 1) {
        return true;
    }
    InterlockedDecrement(&g_layoutDepth);
    return false;
}
inline void LayoutDepthLeave() {
    InterlockedDecrement(&g_layoutDepth);
}
inline bool LayoutDepthIsZero() {
    return InterlockedAdd(&g_layoutDepth, 0) == 0;
}

bool IsCurrentProcessWindow(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    return pid == GetCurrentProcessId();
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hWnd = nullptr;
    while ((hWnd = FindWindowExW(nullptr, hWnd, L"Shell_TrayWnd", nullptr)) != nullptr) {
        if (IsCurrentProcessWindow(hWnd)) {
            return hWnd;
        }
    }
    return nullptr;
}

bool IsVerticalTaskbar(HWND hAnyWnd) {
    HWND hTrayWnd = GetAncestor(hAnyWnd, GA_ROOT);
    if (!hTrayWnd) {
        hTrayWnd = FindCurrentProcessTaskbarWnd();
    }
    if (!hTrayWnd) {
        return false;
    }
    RECT rc{};
    if (GetClientRect(hTrayWnd, &rc)) {
        return (rc.bottom - rc.top) > (rc.right - rc.left);
    }
    return false;
}

bool IsTrayPagerToolbar(HWND hToolbar, HWND& outPager, HWND& outNotify) {
    outPager = GetParent(hToolbar);
    outNotify = outPager ? GetParent(outPager) : nullptr;
    if (!outPager || !outNotify) {
        return false;
    }
    WCHAR pagerCls[64]{};
    WCHAR notifyCls[64]{};
    GetClassNameW(outPager, pagerCls, ARRAYSIZE(pagerCls));
    GetClassNameW(outNotify, notifyCls, ARRAYSIZE(notifyCls));
    return _wcsicmp(pagerCls, L"SysPager") == 0 &&
           _wcsicmp(notifyCls, L"TrayNotifyWnd") == 0;
}

// Helper to run code synchronously on the taskbar's UI thread
using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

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

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) WINAPI -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* param = reinterpret_cast<RUN_FROM_WINDOW_THREAD_PARAM*>(cwp->lParam);
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param{
        .proc = proc,
        .procParam = procParam,
    };
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, reinterpret_cast<LPARAM>(&param));

    UnhookWindowsHookEx(hook);
    return true;
}

// Queries actual icon bitmap dimensions for the toolbar (ImageList or DPI-aware metrics)
void GetToolbarIconSize(HWND hToolbar, int& outIconW, int& outIconH) {
    outIconW = 16;
    outIconH = 16;

    // 1. Check ImageList attached to Toolbar
    HIMAGELIST himl = reinterpret_cast<HIMAGELIST>(SendMessage(hToolbar, TB_GETIMAGELIST, 0, 0));
    if (himl && ImageList_GetIconSize(himl, &outIconW, &outIconH) && outIconW > 0 && outIconH > 0) {
        return;
    }

    // 2. Check DPI-aware system metrics
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
        using GetSystemMetricsForDpi_t = int(WINAPI*)(int, UINT);
        auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
            GetProcAddress(user32, "GetDpiForWindow"));
        auto pGetMetricsForDpi = reinterpret_cast<GetSystemMetricsForDpi_t>(
            GetProcAddress(user32, "GetSystemMetricsForDpi"));
        if (pGetDpiForWindow && pGetMetricsForDpi) {
            UINT dpi = pGetDpiForWindow(hToolbar);
            if (dpi == 0) {
                HWND hTray = FindWindowW(L"Shell_TrayWnd", nullptr);
                if (hTray) dpi = pGetDpiForWindow(hTray);
            }
            if (dpi > 0) {
                int cx = pGetMetricsForDpi(SM_CXSMICON, dpi);
                int cy = pGetMetricsForDpi(SM_CYSMICON, dpi);
                if (cx > 0 && cy > 0) {
                    outIconW = cx;
                    outIconH = cy;
                    return;
                }
            }
        }
    }

    // 3. Fallback to standard SM_CXSMICON / SM_CYSMICON
    int cx = GetSystemMetrics(SM_CXSMICON);
    int cy = GetSystemMetrics(SM_CYSMICON);
    if (cx > 0 && cy > 0) {
        outIconW = cx;
        outIconH = cy;
    } else {
        outIconW = 16;
        outIconH = 16;
    }
}

// Returns taskbar height by querying Shell_TrayWnd with DPI-aware fallback.
// Avoids hardcoded 40px fallback which causes an icon height gap on high-DPI displays.
int GetTaskbarHeight(HWND hToolbar) {
    UINT dpi = 96;
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
        auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
            GetProcAddress(user32, "GetDpiForWindow"));
        if (pGetDpiForWindow && hToolbar) {
            dpi = pGetDpiForWindow(hToolbar);
        }
    }
    if (dpi == 0) dpi = 96;
    int expectedDpiH = MulDiv(40, dpi, 96); // 60 at 150%, 50 at 125%, 40 at 100%

    HWND hTray = GetAncestor(hToolbar, GA_ROOT);
    if (!hTray) hTray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (hTray) {
        RECT rc{};
        if (GetClientRect(hTray, &rc)) {
            int h = rc.bottom - rc.top;
            if (h > 8) {
                // If Explorer has not yet applied DPI scaling to Shell_TrayWnd during early boot
                // (e.g. h is still 40 while monitor DPI is 144), use expectedDpiH so buttons
                // are never clamped to 24px!
                if (dpi > 96 && h < expectedDpiH) {
                    return expectedDpiH;
                }
                return h;
            }
        }
    }
    return expectedDpiH;
}

// Returns slot dimensions for a tray icon button.
// btnH = taskbarH / 2 (fills full row height, pixel-perfect hot-tracking without bottom gap)
void GetButtonDimensions(HWND hToolbar, int& outWidth, int& outHeight) {
    int iconW = 16, iconH = 16;
    GetToolbarIconSize(hToolbar, iconW, iconH);

    int cxPad = g_settings.horizontalPadding.load(std::memory_order_relaxed);
    outWidth  = iconW + 2 * cxPad;
    if (outWidth < iconW) outWidth = iconW;

    int taskbarH  = GetTaskbarHeight(hToolbar);
    outHeight     = taskbarH / 2;
    if (outHeight < iconH) outHeight = iconH;
}

// Computes icon, button, and total comctl32 padding metrics for a tray toolbar.
// TB_SETPADDING / TBMETRICS use total horizontal and vertical padding (btn - icon).
void GetToolbarMetricsValues(HWND hToolbar,
                             bool isOverflow,
                             int& outIconW,
                             int& outIconH,
                             int& outBtnW,
                             int& outBtnH,
                             int& outCxPad,
                             int& outCyPad) {
    GetToolbarIconSize(hToolbar, outIconW, outIconH);
    GetButtonDimensions(hToolbar, outBtnW, outBtnH);
    outCxPad = (outBtnW >= outIconW) ? (outBtnW - outIconW) : 0;
    outCyPad = (!isOverflow)
        ? ((outBtnH >= outIconH) ? (outBtnH - outIconH) : 0)
        : 2;
}

int GetVisibleButtonCount(HWND hToolbar) {
    int count = static_cast<int>(SendMessage(hToolbar, TB_BUTTONCOUNT, 0, 0));
    int visible = 0;
    for (int i = 0; i < count; i++) {
        TBBUTTON btn{};
        if (SendMessage(hToolbar, TB_GETBUTTON, i, reinterpret_cast<LPARAM>(&btn))) {
            if (!(btn.fsState & TBSTATE_HIDDEN) && !(btn.fsStyle & BTNS_SEP) && btn.iBitmap >= 0) {
                visible++;
            }
        }
    }
    return visible;
}

// Returns true if hChild is a visible right-side control in TrayNotifyWnd
// (excluding SysPager, overflow/scroll Button, and ToolbarWindow32).
bool IsRightTrayControl(HWND hChild, HWND hPager) {
    if (!hChild || hChild == hPager || !IsWindowVisible(hChild)) {
        return false;
    }
    WCHAR cls[64]{};
    GetClassNameW(hChild, cls, ARRAYSIZE(cls));
    return _wcsicmp(cls, L"Button") != 0 && _wcsicmp(cls, L"ToolbarWindow32") != 0;
}

// Shifts visible right-side controls horizontally so the rightmost control
// sits flush against TrayNotifyWnd's right client edge.
void AlignRightControls(HWND hNotify, HWND hPager) {
    RECT rcNotify{};
    GetClientRect(hNotify, &rcNotify);
    if (rcNotify.right <= 0) {
        return;
    }

    int maxRight = -0x7FFFFFFF;
    HWND hChild = FindWindowExW(hNotify, nullptr, nullptr, nullptr);
    while (hChild) {
        if (IsRightTrayControl(hChild, hPager)) {
            RECT rcChild{};
            if (GetWindowRect(hChild, &rcChild) && rcChild.right > rcChild.left) {
                POINT ptRight = { rcChild.right, rcChild.top };
                ScreenToClient(hNotify, &ptRight);
                if (ptRight.x > maxRight) {
                    maxRight = ptRight.x;
                }
            }
        }
        hChild = FindWindowExW(hNotify, hChild, nullptr, nullptr);
    }

    if (maxRight <= -0x7FFFFFFF) {
        return;
    }

    int shiftX = rcNotify.right - maxRight;
    if (shiftX == 0) {
        return;
    }

    hChild = FindWindowExW(hNotify, nullptr, nullptr, nullptr);
    while (hChild) {
        if (IsRightTrayControl(hChild, hPager)) {
            RECT rcChild{};
            if (GetWindowRect(hChild, &rcChild) && rcChild.right > rcChild.left) {
                POINT ptLeft = { rcChild.left, rcChild.top };
                ScreenToClient(hNotify, &ptLeft);
                SetWindowPos(hChild, nullptr,
                             ptLeft.x + shiftX, ptLeft.y, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
            }
        }
        hChild = FindWindowExW(hNotify, hChild, nullptr, nullptr);
    }
}

// Dynamically finds the leftmost boundary of any right-side controls in TrayNotifyWnd
// (e.g. ControlCenterButton, TrayClockWClass, TrayButton, TrayInputIndicatorWClass).
// Sums individual control widths anchored to rcNotify.right so SysPager never follows
// temporarily shifted or overlapping right controls during WM_WINDOWPOSCHANGING.
int GetTrayRightAnchor(HWND hTrayNotify) {
    RECT rcNotify{};
    GetClientRect(hTrayNotify, &rcNotify);
    if (rcNotify.right <= 0) {
        return 0;
    }

    HWND hPager = FindWindowExW(hTrayNotify, nullptr, L"SysPager", nullptr);
    int totalRightW = 0;
    HWND hChild     = FindWindowExW(hTrayNotify, nullptr, nullptr, nullptr);
    while (hChild) {
        if (IsRightTrayControl(hChild, hPager)) {
            RECT rcChild{};
            if (GetWindowRect(hChild, &rcChild) && rcChild.right > rcChild.left) {
                totalRightW += (rcChild.right - rcChild.left);
            }
        }
        hChild = FindWindowExW(hTrayNotify, hChild, nullptr, nullptr);
    }

    if (totalRightW > 0) {
        int anchor = rcNotify.right - totalRightW;
        return (anchor > 0) ? anchor : 0;
    }

    return rcNotify.right;
}

// Compute the expected pager geometry given visible icon count.
// Returns false if there are no visible icons (caller should skip layout).
bool ComputePagerGeometry(HWND hToolbar, HWND hNotify,
                          int& outPagerX, int& outPagerW,
                          int& outToolbarH, int& outTaskbarH) {
    int visibleCount = GetVisibleButtonCount(hToolbar);
    if (visibleCount <= 0) return false;

    int btnW, btnH;
    GetButtonDimensions(hToolbar, btnW, btnH);
    int cols      = (visibleCount + 1) / 2;
    int expectedW = cols * btnW;

    outTaskbarH = GetTaskbarHeight(hToolbar);
    outToolbarH = outTaskbarH;

    int rightAnchor = GetTrayRightAnchor(hNotify);
    outPagerX       = rightAnchor - expectedW;
    if (outPagerX < 0) outPagerX = 0;
    outPagerW       = expectedW;
    return true;
}

// Computes the exact width TrayNotifyWnd needs for 2-row tray icons + right-side controls + chevron.
// Returns origW unchanged if geometry is not yet ready or taskbar is vertical.
int ComputeNeededTrayWidth(HWND hTrayNotify, int origW) {
    if (!hTrayNotify || !IsWindow(hTrayNotify)) return origW;

    HWND hTrayWnd = GetAncestor(hTrayNotify, GA_ROOT);
    if (hTrayWnd) {
        RECT rcTray{};
        GetClientRect(hTrayWnd, &rcTray);
        if ((rcTray.bottom - rcTray.top) > (rcTray.right - rcTray.left)) {
            return origW;
        }
    }

    HWND hPager   = FindWindowExW(hTrayNotify, nullptr, L"SysPager", nullptr);
    HWND hToolbar = hPager ? FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr) : nullptr;
    if (!hToolbar) return origW;

    int visibleCount = GetVisibleButtonCount(hToolbar);
    if (visibleCount <= 0) return origW;

    int btnW = 0, btnH = 0;
    GetButtonDimensions(hToolbar, btnW, btnH);
    int cols         = (visibleCount + 1) / 2;
    int twoRowIconsW = cols * btnW;

    int rightControlsW = 0;
    HWND hChild = FindWindowExW(hTrayNotify, nullptr, nullptr, nullptr);
    while (hChild) {
        if (IsRightTrayControl(hChild, hPager)) {
            RECT rcChild{};
            if (GetWindowRect(hChild, &rcChild) && rcChild.right > rcChild.left) {
                rightControlsW += (rcChild.right - rcChild.left);
            }
        }
        hChild = FindWindowExW(hTrayNotify, hChild, nullptr, nullptr);
    }

    if (rightControlsW <= 0) return origW;

    int chevW = 0;
    HWND hChevron = FindWindowExW(hTrayNotify, nullptr, L"Button", nullptr);
    if (hChevron && IsWindowVisible(hChevron)) {
        RECT rcChev{};
        GetWindowRect(hChevron, &rcChev);
        int w = rcChev.right - rcChev.left;
        if (w > 0) {
            chevW = w;
        }
    }

    int neededW = twoRowIconsW + rightControlsW + chevW;
    return (neededW > 0) ? neededW : origW;
}

// Forward declarations
void ApplyToolbarSettings(HWND hToolbar, bool isOverflow);
void FindAndConfigureAllTrayToolbars();
void RestoreAllTrayToolbars();

// Restores a toolbar's saved original style, padding, and button size if currently applied.
bool RestoreToolbarMetrics(HWND hToolbar) {
    auto it = g_origToolbarStates.find(hToolbar);
    if (it == g_origToolbarStates.end() || !it->second.valid || !it->second.applied) {
        return false;
    }

    const OriginalToolbarState orig = it->second;
    it->second.applied = false;

    int count = static_cast<int>(SendMessage(hToolbar, TB_BUTTONCOUNT, 0, 0));
    for (int i = 0; i < count; i++) {
        TBBUTTON btn{};
        if (SendMessage(hToolbar, TB_GETBUTTON, i, reinterpret_cast<LPARAM>(&btn)) &&
            (btn.fsState & TBSTATE_WRAP)) {
            SendMessage(hToolbar, TB_SETSTATE, btn.idCommand,
                        MAKELPARAM(btn.fsState & ~TBSTATE_WRAP, 0));
        }
    }
    g_wrapButtonId = -1;

    SendMessage(hToolbar, TB_SETSTYLE, 0, orig.style);
    SendMessage(hToolbar, TB_SETPADDING, 0, orig.padding);
    SendMessage(hToolbar, TB_SETBUTTONSIZE, 0, orig.buttonSize);
    SendMessage(hToolbar, TB_SETROWS, MAKEWPARAM(1, FALSE), 0);
    SendMessage(hToolbar, TB_AUTOSIZE, 0, 0);
    InvalidateRect(hToolbar, nullptr, TRUE);
    return true;
}

// Balances visible buttons 50/50 and sets TBSTATE_WRAP strictly on the middle visible button.
// Avoids resetting wrap state if already correct to prevent 1-row layout flicker.
int UpdateRowWrapping(HWND hToolbar) {
    int count = static_cast<int>(SendMessage(hToolbar, TB_BUTTONCOUNT, 0, 0));
    if (count <= 0) {
        g_wrapButtonId = -1;
        return -1;
    }

    // 1. Collect visible buttons
    int visibleCount = 0;
    int visibleIds[64];

    for (int i = 0; i < count && visibleCount < 64; i++) {
        TBBUTTON btn{};
        if (SendMessage(hToolbar, TB_GETBUTTON, i, reinterpret_cast<LPARAM>(&btn))) {
            if (!(btn.fsState & TBSTATE_HIDDEN) && !(btn.fsStyle & BTNS_SEP) && btn.iBitmap >= 0) {
                visibleIds[visibleCount] = btn.idCommand;
                visibleCount++;
            }
        }
    }

    if (visibleCount <= 1) {
        g_wrapButtonId = -1;
        return -1;
    }

    int half = (visibleCount + 1) / 2;
    int wrapIdx = half - 1;
    int targetWrapBtnId = visibleIds[wrapIdx];

    // If target wrap button is ALREADY active and has TBSTATE_WRAP, nothing to do!
    if (g_wrapButtonId == targetWrapBtnId) {
        LRESULT state = SendMessage(hToolbar, TB_GETSTATE, targetWrapBtnId, 0);
        if (state != -1 && (state & TBSTATE_WRAP)) {
            return targetWrapBtnId;
        }
    }

    g_wrapButtonId = targetWrapBtnId;

    // First set WRAP on target button (ensures toolbar never enters a 0-wrap 1-row state)
    LRESULT state = SendMessage(hToolbar, TB_GETSTATE, targetWrapBtnId, 0);
    if (state != -1 && !(state & TBSTATE_WRAP)) {
        SendMessage(hToolbar, TB_SETSTATE, targetWrapBtnId, MAKELPARAM(state | TBSTATE_WRAP, 0));
    }

    // Then clear WRAP on any other buttons
    for (int i = 0; i < count; i++) {
        TBBUTTON btn{};
        if (SendMessage(hToolbar, TB_GETBUTTON, i, reinterpret_cast<LPARAM>(&btn))) {
            if (btn.idCommand != targetWrapBtnId && (btn.fsState & TBSTATE_WRAP)) {
                SendMessage(hToolbar, TB_SETSTATE, btn.idCommand,
                            MAKELPARAM(btn.fsState & ~TBSTATE_WRAP, 0));
            }
        }
    }

    return targetWrapBtnId;
}

// Recalculates exact dimensions, positions SysPager and Toolbar, and updates wrapping.
// Guarded by g_layoutDepth to prevent reentrancy loops.
void RelayoutTray(HWND hToolbar) {
    if (!IsWindow(hToolbar) || IsVerticalTaskbar(hToolbar)) {
        return;
    }

    // Reentrancy guard: our SetWindowPos calls would otherwise trigger
    // WM_WINDOWPOSCHANGED -> RelayoutTray again infinitely.
    if (!LayoutDepthTryEnter()) {
        return;
    }

    HWND hPager = nullptr;
    HWND hNotify = nullptr;
    if (!IsTrayPagerToolbar(hToolbar, hPager, hNotify)) {
        LayoutDepthLeave();
        return;
    }

    int iconW, iconH, btnW, btnH, cxPad, cyPad;
    GetToolbarMetricsValues(hToolbar, false, iconW, iconH, btnW, btnH, cxPad, cyPad);

    // 1. Ensure WRAPABLE style (always needed for 2-row layout)
    auto origIt = g_origToolbarStates.find(hToolbar);
    if (origIt != g_origToolbarStates.end()) {
        origIt->second.applied = true;
    }
    DWORD curStyle = static_cast<DWORD>(SendMessage(hToolbar, TB_GETSTYLE, 0, 0));
    if (!(curStyle & TBSTYLE_WRAPABLE)) {
        SendMessage(hToolbar, TB_SETSTYLE, 0, curStyle | TBSTYLE_WRAPABLE);
    }

    // 2. Update row wrapping (50/50 balance) BEFORE button sizing
    UpdateRowWrapping(hToolbar);

    // 3. Set bitmap size and padding (DPI-aware and centered)
    SendMessage(hToolbar, TB_SETBITMAPSIZE, 0, MAKELPARAM(iconW, iconH));
    SendMessage(hToolbar, TB_SETPADDING, 0, MAKELPARAM(cxPad, cyPad));

    // 4. Apply button dimensions and force 2-row comctl32 metrics.
    // Crucial: TB_SETROWS with 2 gives each row its full slot height (btnH = taskbarH / 2),
    // eliminating the bottom gap completely!
    SendMessage(hToolbar, TB_SETBUTTONSIZE, 0, MAKELPARAM(btnW, btnH));
    SendMessage(hToolbar, TB_SETROWS, MAKEWPARAM(2, FALSE), 0);

    TBMETRICS metrics{};
    metrics.cbSize = sizeof(TBMETRICS);
    metrics.dwMask = TBMF_PAD | TBMF_BARPAD | TBMF_BUTTONSPACING;
    metrics.cxPad = cxPad;
    metrics.cyPad = cyPad;
    metrics.cxBarPad = 0;
    metrics.cyBarPad = 0;
    metrics.cxButtonSpacing = 0;
    metrics.cyButtonSpacing = 0;
    SendMessage(hToolbar, TB_SETMETRICS, 0, reinterpret_cast<LPARAM>(&metrics));

    // 4.5. Align right-side controls flush against TrayNotifyWnd's right edge.
    AlignRightControls(hNotify, hPager);

    int pagerX, pagerW, toolbarH, taskbarH;
    if (ComputePagerGeometry(hToolbar, hNotify,
                             pagerX, pagerW, toolbarH, taskbarH)) {
        // 5. Force SysPager to correct position/size.
        //    SWP_NOSENDCHANGING prevents ep_taskbar from seeing this as an
        //    external move and re-triggering its own layout.
        SetWindowPos(hPager, HWND_TOP,
                     pagerX, 0, pagerW, taskbarH,
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING);

        // 6. Position toolbar inside pager (fills full height, y=0 — no
        //    vertical offset, so comctl32 hot-tracking is pixel-perfect)
        SetWindowPos(hToolbar, nullptr,
                     0, 0, pagerW, toolbarH,
                     SWP_NOZORDER | SWP_NOACTIVATE);

        // 7. Recalculate pager scroll state (should produce no arrows now)
        SendMessage(hPager, PGM_RECALCSIZE, 0, 0);

        // 8. If an overflow chevron Button exists in TrayNotifyWnd, keep it flush to the left of the pager
        HWND hChevron = FindWindowExW(hNotify, nullptr, L"Button", nullptr);
        if (hChevron && IsWindowVisible(hChevron)) {
            RECT rcChev{};
            GetWindowRect(hChevron, &rcChev);
            int chevW = rcChev.right - rcChev.left;
            int chevH = rcChev.bottom - rcChev.top;
            if (chevW > 0 && chevH > 0) {
                int chevX = pagerX - chevW;
                if (chevX < 0) chevX = 0;
                int chevY = (taskbarH - chevH) / 2;
                SetWindowPos(hChevron, nullptr,
                             chevX, chevY, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
            }
        }

        int neededNotifyW = ComputeNeededTrayWidth(hNotify, 0);
        bool notifyNeedsResize = false;
        if (neededNotifyW > 0) {
            RECT rcNotify{};
            GetClientRect(hNotify, &rcNotify);
            int currentNotifyW = rcNotify.right - rcNotify.left;
            int diff = currentNotifyW - neededNotifyW;
            if (diff < 0) diff = -diff;
            notifyNeedsResize = (diff > 2);
        }

        // Defer synchronous paint when TrayNotifyWnd is about to resize via Shell_TrayWnd
        UINT redrawFlags = RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN;
        if (!notifyNeedsResize) {
            redrawFlags |= RDW_UPDATENOW;
        }
        RedrawWindow(hNotify, nullptr, nullptr, redrawFlags);

        // 9. If TrayNotifyWnd is wider or narrower than needed for 2-row layout,
        //     notify Shell_TrayWnd once to recalculate ReBarWindow32 & TrayNotifyWnd bounds.
        if (notifyNeedsResize && neededNotifyW > 0) {
            HWND hTrayWnd = GetAncestor(hNotify, GA_ROOT);
            if (hTrayWnd) {
                static LONG  s_lastRequestedNotifyW = -1;
                static DWORD s_lastRequestTick      = 0;
                DWORD now = GetTickCount();
                if (s_lastRequestedNotifyW != neededNotifyW || (now - s_lastRequestTick) > 500) {
                    s_lastRequestedNotifyW = neededNotifyW;
                    s_lastRequestTick      = now;
                    RECT rcTray{};
                    GetClientRect(hTrayWnd, &rcTray);
                    PostMessage(hTrayWnd, WM_SIZE, SIZE_RESTORED,
                                MAKELPARAM(rcTray.right - rcTray.left, rcTray.bottom - rcTray.top));
                }
            }
        }
    }

    LayoutDepthLeave();
}

// Subclass for right-side controls (ControlCenterButton, TrayClockWClass, TrayButton,
// TrayShowDesktopButtonWClass): blocks CTrayNotify from shifting them offscreen during
// 0x0464 queries, and realigns if moved outside 0x0464 (e.g. Task Manager icon add/remove).
LRESULT CALLBACK RightControlSubclassProc(HWND hWnd,
                                          UINT uMsg,
                                          WPARAM wParam,
                                          LPARAM lParam,
                                          UINT_PTR uIdSubclass,
                                          DWORD_PTR /*dwRefData*/) {
    if (g_unloading || IsVerticalTaskbar(hWnd)) {
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    switch (uMsg) {
        case WM_WINDOWPOSCHANGING: {
            auto* pos = reinterpret_cast<WINDOWPOS*>(lParam);
            if (InterlockedAdd(&g_in0464, 0) != 0) {
                pos->flags |= SWP_NOMOVE | SWP_NOSIZE;
                return 0;
            }
            if (InterlockedAdd(&g_inNotifySize, 0) == 0 && LayoutDepthIsZero() && !(pos->flags & SWP_NOMOVE)) {
                pos->flags |= SWP_NOMOVE;
                return 0;
            }
            break;
        }

        case WM_WINDOWPOSCHANGED: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (InterlockedAdd(&g_in0464, 0) == 0 && LayoutDepthIsZero()) {
                HWND hNotify = GetParent(hWnd);
                HWND hPager  = hNotify ? FindWindowExW(hNotify, nullptr, L"SysPager", nullptr) : nullptr;
                HWND hToolbar = hPager ? FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr) : nullptr;
                if (hToolbar) {
                    RECT rcNotify{};
                    RECT rcSelf{};
                    GetClientRect(hNotify, &rcNotify);
                    GetWindowRect(hWnd, &rcSelf);
                    POINT ptRight = { rcSelf.right, rcSelf.top };
                    ScreenToClient(hNotify, &ptRight);
                    if (ptRight.x > rcNotify.right) {
                        RelayoutTray(hToolbar);
                    }
                }
            }
            return res;
        }

        case WM_NCDESTROY: {
            RemoveWindowSubclass(hWnd, RightControlSubclassProc, uIdSubclass);
            break;
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Subclass for TrayNotifyWnd.
LRESULT CALLBACK TrayNotifySubclassProc(HWND hWnd,
                                        UINT uMsg,
                                        WPARAM wParam,
                                        LPARAM lParam,
                                        UINT_PTR uIdSubclass,
                                        DWORD_PTR /*dwRefData*/) {
    if (g_unloading || IsVerticalTaskbar(hWnd)) {
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    switch (uMsg) {
        // 0x0464 (WM_USER + 100): Explorer / ExplorerPatcher queries TrayNotifyWnd ideal size ──
        // Suppress child window moves during DefSubclassProc(0x0464) so CTrayNotify never
        // pushes right-side controls offscreen or causes flicker on NIM_MODIFY.
        case 0x0464: {
            InterlockedIncrement(&g_in0464);
            LRESULT origRes = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            InterlockedDecrement(&g_in0464);
            WORD origW = LOWORD(origRes);
            WORD origH = HIWORD(origRes);
            int neededW = ComputeNeededTrayWidth(hWnd, origW);
            if (neededW > 0 && LayoutDepthIsZero()) {
                HWND hPager   = FindWindowExW(hWnd, nullptr, L"SysPager", nullptr);
                HWND hToolbar = hPager ? FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr) : nullptr;
                if (hToolbar) {
                    RECT rcNotify{};
                    GetClientRect(hWnd, &rcNotify);
                    int diff = (rcNotify.right - rcNotify.left) - neededW;
                    if (diff < 0) diff = -diff;
                    if (diff > 2) {
                        SetTimer(hWnd, TIMER_ID_NOTIFY_RELAYOUT, 15, nullptr);
                    }
                }
            }
            if (neededW > 0 && neededW != static_cast<int>(origW)) {
                return MAKELRESULT(neededW, origH);
            }
            return origRes;
        }

        case WM_TIMER: {
            if (wParam == TIMER_ID_NOTIFY_RELAYOUT) {
                KillTimer(hWnd, TIMER_ID_NOTIFY_RELAYOUT);
                if (LayoutDepthIsZero()) {
                    HWND hPager = FindWindowExW(hWnd, nullptr, L"SysPager", nullptr);
                    if (hPager) {
                        HWND hToolbar = FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr);
                        if (hToolbar) {
                            RelayoutTray(hToolbar);
                        }
                    }
                }
                return 0;
            }
            break;
        }

        // PGN_CALCSIZE: tell pager the exact child dimensions ─────────────────
        case WM_NOTIFY: {
            if (lParam != 0) {
                auto* hdr = reinterpret_cast<NMHDR*>(lParam);
                if (hdr->code == PGN_CALCSIZE) {
                    HWND hPager   = hdr->hwndFrom;
                    HWND hToolbar = FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr);
                    if (hToolbar) {
                        int visibleCount = GetVisibleButtonCount(hToolbar);
                        if (visibleCount > 0) {
                            int btnW, btnH;
                            GetButtonDimensions(hToolbar, btnW, btnH);
                            int cols      = (visibleCount + 1) / 2;
                            int expectedW = cols * btnW;
                            int taskbarH  = GetTaskbarHeight(hToolbar);

                            auto* pCalc = reinterpret_cast<NMPGCALCSIZE*>(lParam);
                            if (pCalc->dwFlag == PGF_CALCWIDTH) {
                                pCalc->iWidth = expectedW;
                            } else if (pCalc->dwFlag == PGF_CALCHEIGHT) {
                                pCalc->iHeight = taskbarH;
                            }
                            return 0;
                        }
                    }
                }
            }
            break;
        }

        // WM_SIZE: ep_taskbar lays out SysPager here; we correct it after ─────
        case WM_SIZE: {
            InterlockedIncrement(&g_inNotifySize);
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            InterlockedDecrement(&g_inNotifySize);
            if (LayoutDepthIsZero()) {
                HWND hPager = FindWindowExW(hWnd, nullptr, L"SysPager", nullptr);
                if (hPager) {
                    HWND hToolbar = FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr);
                    if (hToolbar) {
                        RelayoutTray(hToolbar);
                    }
                }
            }
            return res;
        }

        // WM_WINDOWPOSCHANGED: catch DPI / monitor topology changes ───────────
        case WM_WINDOWPOSCHANGED: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            auto* pos = reinterpret_cast<const WINDOWPOS*>(lParam);
            if (LayoutDepthIsZero() && (!pos || (pos->flags & (SWP_NOSIZE | SWP_NOMOVE)) != (SWP_NOSIZE | SWP_NOMOVE))) {
                HWND hPager = FindWindowExW(hWnd, nullptr, L"SysPager", nullptr);
                if (hPager) {
                    HWND hToolbar = FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr);
                    if (hToolbar) {
                        RelayoutTray(hToolbar);
                    }
                }
            }
            return res;
        }

        case WM_LBUTTONUP:
        case WM_RBUTTONUP: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (LayoutDepthIsZero()) {
                HWND hPager = FindWindowExW(hWnd, nullptr, L"SysPager", nullptr);
                if (hPager) {
                    HWND hToolbar = FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr);
                    if (hToolbar) {
                        RelayoutTray(hToolbar);
                    }
                }
            }
            return res;
        }

        case WM_NCDESTROY: {
            KillTimer(hWnd, TIMER_ID_NOTIFY_RELAYOUT);
            RemoveWindowSubclass(hWnd, TrayNotifySubclassProc, uIdSubclass);
            break;
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Subclass for Shell_TrayWnd.
// Uses a 40ms debounce timer on WM_SIZE / WM_WINDOWPOSCHANGED / WM_EXITSIZEMOVE.
// When the user drags the taskbar height up or down, this ensures RelayoutTray
// automatically executes against the final, settled coordinates of right-side
// controls once dragging pauses or ends, eliminating the persistent gap without clicking.
LRESULT CALLBACK ShellTrayWndSubclassProc(HWND hWnd,
                                           UINT uMsg,
                                           WPARAM wParam,
                                           LPARAM lParam,
                                           UINT_PTR uIdSubclass,
                                           DWORD_PTR /*dwRefData*/) {
    if (g_unloading) {
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    switch (uMsg) {
        case WM_TIMER: {
            if (wParam == TIMER_ID_RESIZE_RELAYOUT) {
                KillTimer(hWnd, TIMER_ID_RESIZE_RELAYOUT);
                if (LayoutDepthIsZero()) {
                    HWND hNotify = FindWindowExW(hWnd, nullptr, L"TrayNotifyWnd", nullptr);
                    if (hNotify) {
                        HWND hPager = FindWindowExW(hNotify, nullptr, L"SysPager", nullptr);
                        if (hPager) {
                            HWND hToolbar = FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr);
                            if (hToolbar) {
                                if (IsVerticalTaskbar(hWnd)) {
                                    if (RestoreToolbarMetrics(hToolbar)) {
                                        SendNotifyMessageW(hWnd, WM_SETTINGCHANGE, 0,
                                                           reinterpret_cast<LPARAM>(L"TraySettings"));
                                    }
                                } else {
                                    RelayoutTray(hToolbar);
                                }
                            }
                        }
                    }
                }
                return 0;
            }
            break;
        }

        case WM_EXITSIZEMOVE: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            SetTimer(hWnd, TIMER_ID_RESIZE_RELAYOUT, 20, nullptr);
            return res;
        }

        case WM_WINDOWPOSCHANGED: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            auto* pos = reinterpret_cast<const WINDOWPOS*>(lParam);
            if (!pos || (pos->flags & (SWP_NOSIZE | SWP_NOMOVE)) != (SWP_NOSIZE | SWP_NOMOVE)) {
                SetTimer(hWnd, TIMER_ID_RESIZE_RELAYOUT, 40, nullptr);
            }
            return res;
        }
        case WM_DPICHANGED:
        case WM_SIZE: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            SetTimer(hWnd, TIMER_ID_RESIZE_RELAYOUT, 40, nullptr);
            return res;
        }

        case WM_NCDESTROY: {
            KillTimer(hWnd, TIMER_ID_RESIZE_RELAYOUT);
            RemoveWindowSubclass(hWnd, ShellTrayWndSubclassProc, uIdSubclass);
            break;
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Subclass for SysPager (WC_PAGESCROLLER).
LRESULT CALLBACK SysPagerSubclassProc(HWND hWnd,
                                      UINT uMsg,
                                      WPARAM wParam,
                                      LPARAM lParam,
                                      UINT_PTR uIdSubclass,
                                      DWORD_PTR /*dwRefData*/) {
    if (g_unloading || IsVerticalTaskbar(hWnd)) {
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    switch (uMsg) {
        // Clamp incoming resize to our computed 2-row geometry ────────────────
        case WM_WINDOWPOSCHANGING: {
            if (InterlockedAdd(&g_in0464, 0) != 0) {
                auto* pos = reinterpret_cast<WINDOWPOS*>(lParam);
                pos->flags |= SWP_NOMOVE | SWP_NOSIZE;
                return 0;
            }
            if (LayoutDepthIsZero()) {
                HWND hToolbar = FindWindowExW(hWnd, nullptr, L"ToolbarWindow32", nullptr);
                HWND hNotify  = GetParent(hWnd);
                if (hToolbar && hNotify) {
                    int pagerX, pagerW, toolbarH, taskbarH;
                    if (ComputePagerGeometry(hToolbar, hNotify,
                                            pagerX, pagerW, toolbarH, taskbarH)) {
                        auto* pos = reinterpret_cast<WINDOWPOS*>(lParam);
                        pos->flags &= ~(SWP_NOMOVE | SWP_NOSIZE);
                        pos->x  = pagerX;
                        pos->y  = 0;
                        pos->cx = pagerW;
                        pos->cy = taskbarH;
                    }
                }
            }
            break;
        }

        // After position commit, redraw notify window ─────────────────────────
        case WM_WINDOWPOSCHANGED: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            HWND hNotify = GetParent(hWnd);
            if (hNotify) {
                RedrawWindow(hNotify, nullptr, nullptr,
                             RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);
            }
            return res;
        }

        case WM_NCDESTROY: {
            RemoveWindowSubclass(hWnd, SysPagerSubclassProc, uIdSubclass);
            break;
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Subclass for ToolbarWindow32 to manage padding, sizing, wrapping, and ideal size
LRESULT CALLBACK TrayToolbarSubclassProc(HWND hWnd,
                                         UINT uMsg,
                                         WPARAM wParam,
                                         LPARAM lParam,
                                         UINT_PTR uIdSubclass,
                                         DWORD_PTR dwRefData) {
    bool isOverflow = (dwRefData != 0);

    if (g_unloading || (!isOverflow && IsVerticalTaskbar(hWnd))) {
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    switch (uMsg) {
        case TB_GETMAXSIZE:
        case TB_GETIDEALSIZE: {
            if (!isOverflow && lParam != 0) {
                auto* pSize = reinterpret_cast<SIZE*>(lParam);
                int visibleCount = GetVisibleButtonCount(hWnd);
                if (visibleCount > 0) {
                    int btnW, btnH;
                    GetButtonDimensions(hWnd, btnW, btnH);
                    int cols = (visibleCount + 1) / 2;

                    pSize->cx = cols * btnW;
                    pSize->cy = GetTaskbarHeight(hWnd);
                    return TRUE;
                }
            }
            break;
        }

        case TB_SETIMAGELIST: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (!isOverflow && LayoutDepthIsZero()) {
                SetTimer(hWnd, TIMER_ID_TOOLBAR_RELAYOUT, 15, nullptr);
            }
            return res;
        }

        case TB_SETROWS: {
            if (!isOverflow) {
                wParam = MAKEWPARAM(2, FALSE);
                LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
                if (LayoutDepthIsZero()) {
                    RelayoutTray(hWnd);
                }
                return res;
            }
            return DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }

        case TB_SETPADDING: {
            if (!isOverflow || g_settings.applyToOverflow) {
                int iconW, iconH, btnW, btnH, cxPad, cyPad;
                GetToolbarMetricsValues(hWnd, isOverflow, iconW, iconH, btnW, btnH, cxPad, cyPad);
                lParam = MAKELPARAM(cxPad, cyPad);
            }
            return DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }

        case TB_SETBITMAPSIZE: {
            if (!isOverflow) {
                int iconW, iconH;
                GetToolbarIconSize(hWnd, iconW, iconH);
                lParam = MAKELPARAM(iconW, iconH);
            }
            return DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }

        case TB_SETBUTTONSIZE: {
            if (!isOverflow || g_settings.applyToOverflow) {
                int iconW, iconH, btnW, btnH, cxPad, cyPad;
                GetToolbarMetricsValues(hWnd, isOverflow, iconW, iconH, btnW, btnH, cxPad, cyPad);
                DefSubclassProc(hWnd, TB_SETBITMAPSIZE, 0, MAKELPARAM(iconW, iconH));
                DefSubclassProc(hWnd, TB_SETPADDING, 0, MAKELPARAM(cxPad, cyPad));
                DefSubclassProc(hWnd, TB_SETBUTTONSIZE, 0, 0);
                lParam = MAKELPARAM(btnW, btnH);
            }
            return DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }

        case TB_SETMETRICS: {
            if ((!isOverflow || g_settings.applyToOverflow) && lParam != 0) {
                auto* pMetrics = reinterpret_cast<TBMETRICS*>(lParam);
                int iconW, iconH, btnW, btnH, cxPad, cyPad;
                GetToolbarMetricsValues(hWnd, isOverflow, iconW, iconH, btnW, btnH, cxPad, cyPad);
                if (pMetrics->dwMask & TBMF_PAD) {
                    pMetrics->cxPad = cxPad;
                    pMetrics->cyPad = cyPad;
                }
                if (pMetrics->dwMask & TBMF_BARPAD) {
                    pMetrics->cxBarPad = 0;
                    pMetrics->cyBarPad = 0;
                }
                if (pMetrics->dwMask & TBMF_BUTTONSPACING) {
                    pMetrics->cxButtonSpacing = 0;
                    pMetrics->cyButtonSpacing = 0;
                }
            }
            return DefSubclassProc(hWnd, uMsg, wParam, lParam);
        }

        case WM_TIMER: {
            if (wParam == TIMER_ID_TOOLBAR_RELAYOUT) {
                KillTimer(hWnd, TIMER_ID_TOOLBAR_RELAYOUT);
                if (!isOverflow && LayoutDepthIsZero()) {
                    RelayoutTray(hWnd);
                }
                return 0;
            }
            break;
        }

        // Self-healing check: if buttons are undersized (e.g. from early startup race condition),
        // automatically trigger a clean relayout before the user can notice.
        case WM_PAINT: {
            if (!isOverflow && LayoutDepthIsZero()) {
                int btnW, btnH;
                GetButtonDimensions(hWnd, btnW, btnH);
                LRESULT curSize = DefSubclassProc(hWnd, TB_GETBUTTONSIZE, 0, 0);
                if (HIWORD(curSize) > 0 && HIWORD(curSize) < btnH) {
                    SetTimer(hWnd, TIMER_ID_TOOLBAR_RELAYOUT, 10, nullptr);
                }
            }
            break;
        }

        case WM_DPICHANGED: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (!isOverflow && LayoutDepthIsZero()) {
                SetTimer(hWnd, TIMER_ID_TOOLBAR_RELAYOUT, 30, nullptr);
            }
            return res;
        }

        case WM_SETREDRAW: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (wParam && !isOverflow && LayoutDepthIsZero()) {
                int btnW, btnH;
                GetButtonDimensions(hWnd, btnW, btnH);
                LRESULT curSize = DefSubclassProc(hWnd, TB_GETBUTTONSIZE, 0, 0);
                int prevWrap = static_cast<int>(g_wrapButtonId);
                UpdateRowWrapping(hWnd);
                if (LOWORD(curSize) != btnW || HIWORD(curSize) != btnH ||
                    static_cast<int>(g_wrapButtonId) != prevWrap) {
                    RelayoutTray(hWnd);
                }
            }
            return res;
        }

        case TB_SETSTATE: {
            int visBefore = (!isOverflow && LayoutDepthIsZero()) ? GetVisibleButtonCount(hWnd) : -1;
            if (!isOverflow) {
                int btnId      = static_cast<int>(wParam);
                int targetWrap = static_cast<int>(g_wrapButtonId);
                if (targetWrap >= 0) {
                    if (btnId == targetWrap) {
                        lParam = MAKELPARAM(LOWORD(lParam) | TBSTATE_WRAP, HIWORD(lParam));
                    } else {
                        lParam = MAKELPARAM(LOWORD(lParam) & ~TBSTATE_WRAP, HIWORD(lParam));
                    }
                }
            }
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (!isOverflow && LayoutDepthIsZero() && GetVisibleButtonCount(hWnd) != visBefore) {
                RelayoutTray(hWnd);
            }
            return res;
        }

        case WM_LBUTTONUP:
        case WM_RBUTTONUP: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (!isOverflow && LayoutDepthIsZero()) {
                RelayoutTray(hWnd);
            }
            return res;
        }

        case TB_SETBUTTONINFOA:
        case TB_SETBUTTONINFOW: {
            int visBefore = (!isOverflow && LayoutDepthIsZero()) ? GetVisibleButtonCount(hWnd) : -1;
            if (!isOverflow && lParam != 0) {
                auto* pbi = reinterpret_cast<TBBUTTONINFOW*>(lParam);
                if (pbi->dwMask & TBIF_STATE) {
                    int btnId = static_cast<int>(wParam);
                    if (pbi->dwMask & TBIF_BYINDEX) {
                        TBBUTTON btn{};
                        if (DefSubclassProc(hWnd, TB_GETBUTTON, wParam, reinterpret_cast<LPARAM>(&btn))) {
                            btnId = btn.idCommand;
                        } else {
                            btnId = -1;
                        }
                    }
                    int targetWrap = static_cast<int>(g_wrapButtonId);
                    if (targetWrap >= 0 && btnId >= 0) {
                        if (btnId == targetWrap) {
                            pbi->fsState |= TBSTATE_WRAP;
                        } else {
                            pbi->fsState &= ~TBSTATE_WRAP;
                        }
                    }
                }
            }
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (!isOverflow && LayoutDepthIsZero() && GetVisibleButtonCount(hWnd) != visBefore) {
                RelayoutTray(hWnd);
            }
            return res;
        }

        case TB_AUTOSIZE:
        case TB_HIDEBUTTON:
        case TB_MOVEBUTTON:
        case TB_INSERTBUTTONA:
        case TB_INSERTBUTTONW:
        case TB_DELETEBUTTON:
        case TB_ADDBUTTONSA:
        case TB_ADDBUTTONSW: {
            int visBefore = (!isOverflow && LayoutDepthIsZero()) ? GetVisibleButtonCount(hWnd) : -1;
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (!isOverflow && LayoutDepthIsZero() &&
                (GetVisibleButtonCount(hWnd) != visBefore || uMsg == TB_MOVEBUTTON || uMsg == TB_AUTOSIZE)) {
                RelayoutTray(hWnd);
            }
            return res;
        }

        case WM_WINDOWPOSCHANGING: {
            if (!isOverflow && LayoutDepthIsZero()) {
                auto* pos = reinterpret_cast<WINDOWPOS*>(lParam);
                int visibleCount = GetVisibleButtonCount(hWnd);
                if (visibleCount > 1) {
                    int btnW, btnH;
                    GetButtonDimensions(hWnd, btnW, btnH);
                    int cols     = (visibleCount + 1) / 2;
                    int taskbarH = GetTaskbarHeight(hWnd);

                    pos->flags &= ~(SWP_NOSIZE | SWP_NOMOVE);
                    pos->x  = 0;
                    pos->y  = 0;
                    pos->cx = cols * btnW;
                    pos->cy = taskbarH;
                }
            }
            break;
        }

        case WM_NCDESTROY: {
            KillTimer(hWnd, TIMER_ID_TOOLBAR_RELAYOUT);
            RemoveWindowSubclass(hWnd, TrayToolbarSubclassProc, uIdSubclass);
            break;
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void ApplyToolbarSettings(HWND hToolbar, bool isOverflow) {
    if (!IsWindow(hToolbar) || !IsCurrentProcessWindow(hToolbar)) {
        return;
    }

    if (isOverflow && !g_settings.applyToOverflow.load(std::memory_order_relaxed)) {
        return;
    }

    HWND hPager  = nullptr;
    HWND hNotify = nullptr;
    if (!isOverflow) {
        if (IsVerticalTaskbar(hToolbar) || !IsTrayPagerToolbar(hToolbar, hPager, hNotify)) {
            return;
        }
    }

    Wh_Log(L"ApplyToolbarSettings: toolbar=0x%p, isOverflow=%d",
           hToolbar, isOverflow);

    if (g_origToolbarStates.find(hToolbar) == g_origToolbarStates.end()) {
        OriginalToolbarState state{};
        state.style      = static_cast<DWORD>(SendMessage(hToolbar, TB_GETSTYLE, 0, 0));
        state.padding    = static_cast<DWORD>(SendMessage(hToolbar, TB_GETPADDING, 0, 0));
        state.buttonSize = static_cast<DWORD>(SendMessage(hToolbar, TB_GETBUTTONSIZE, 0, 0));
        state.valid      = true;
        state.applied    = true;
        g_origToolbarStates[hToolbar] = state;
    } else {
        g_origToolbarStates[hToolbar].applied = true;
    }

    SetWindowSubclass(hToolbar, TrayToolbarSubclassProc, SUBCLASS_ID_TOOLBAR,
                      isOverflow ? 1 : 0);

    if (!isOverflow) {
        if (hPager)  SetWindowSubclass(hPager,  SysPagerSubclassProc,   SUBCLASS_ID_PAGER,  0);
        if (hNotify) {
            SetWindowSubclass(hNotify, TrayNotifySubclassProc, SUBCLASS_ID_NOTIFY, 0);
            HWND hChild = FindWindowExW(hNotify, nullptr, nullptr, nullptr);
            while (hChild) {
                if (IsRightTrayControl(hChild, hPager)) {
                    SetWindowSubclass(hChild, RightControlSubclassProc, SUBCLASS_ID_RIGHTCTRL, 0);
                }
                hChild = FindWindowExW(hNotify, hChild, nullptr, nullptr);
            }
        }
        HWND hTrayWnd = GetAncestor(hToolbar, GA_ROOT);
        if (hTrayWnd) SetWindowSubclass(hTrayWnd, ShellTrayWndSubclassProc, SUBCLASS_ID_TRAYWND, 0);
    }

    // 1. Style: always wrapable for 2-row layout
    DWORD curStyle = static_cast<DWORD>(SendMessage(hToolbar, TB_GETSTYLE, 0, 0));
    if (!isOverflow) {
        if (!(curStyle & TBSTYLE_WRAPABLE)) {
            SendMessage(hToolbar, TB_SETSTYLE, 0, curStyle | TBSTYLE_WRAPABLE);
        }
    }

    // 2. Padding & Bitmap size
    int iconW, iconH, btnWidth, btnHeight, cxPad, cyPad;
    GetToolbarMetricsValues(hToolbar, isOverflow, iconW, iconH, btnWidth, btnHeight, cxPad, cyPad);
    SendMessage(hToolbar, TB_SETPADDING, 0, MAKELPARAM(cxPad, cyPad));
    SendMessage(hToolbar, TB_SETBITMAPSIZE, 0, MAKELPARAM(iconW, iconH));

    SendMessage(hToolbar, TB_SETBUTTONSIZE, 0, 0);
    SendMessage(hToolbar, TB_SETBUTTONSIZE, 0, MAKELPARAM(btnWidth, btnHeight));

    TBMETRICS metrics{};
    metrics.cbSize = sizeof(TBMETRICS);
    metrics.dwMask = TBMF_PAD | TBMF_BARPAD | TBMF_BUTTONSPACING;
    metrics.cxPad = cxPad;
    metrics.cyPad = cyPad;
    metrics.cxBarPad = 0;
    metrics.cyBarPad = 0;
    metrics.cxButtonSpacing = 0;
    metrics.cyButtonSpacing = 0;
    SendMessage(hToolbar, TB_SETMETRICS, 0, reinterpret_cast<LPARAM>(&metrics));

    // 3. Layout (2-row pager positioning)
    if (!isOverflow) {
        if (hNotify) {
            RECT rcNotify{};
            if (GetClientRect(hNotify, &rcNotify) && rcNotify.right > rcNotify.left) {
                SendMessage(hNotify, WM_SIZE, SIZE_RESTORED,
                            MAKELPARAM(rcNotify.right - rcNotify.left, rcNotify.bottom - rcNotify.top));
            }
        }
        RelayoutTray(hToolbar);
    }

    InvalidateRect(hToolbar, nullptr, TRUE);
    UpdateWindow(hToolbar);
}

void UnsubclassToolbar(HWND hToolbar) {
    if (!IsWindow(hToolbar)) {
        g_origToolbarStates.erase(hToolbar);
        return;
    }

    KillTimer(hToolbar, TIMER_ID_TOOLBAR_RELAYOUT);
    RemoveWindowSubclass(hToolbar, TrayToolbarSubclassProc, SUBCLASS_ID_TOOLBAR);

    HWND hPager = GetParent(hToolbar);
    HWND hNotify = hPager ? GetParent(hPager) : nullptr;
    if (hPager) {
        RemoveWindowSubclass(hPager, SysPagerSubclassProc, SUBCLASS_ID_PAGER);
    }
    if (hNotify) {
        KillTimer(hNotify, TIMER_ID_NOTIFY_RELAYOUT);
        RemoveWindowSubclass(hNotify, TrayNotifySubclassProc, SUBCLASS_ID_NOTIFY);
        HWND hChild = FindWindowExW(hNotify, nullptr, nullptr, nullptr);
        while (hChild) {
            RemoveWindowSubclass(hChild, RightControlSubclassProc, SUBCLASS_ID_RIGHTCTRL);
            hChild = FindWindowExW(hNotify, hChild, nullptr, nullptr);
        }
    }

    HWND hTrayWnd = GetAncestor(hToolbar, GA_ROOT);
    if (hTrayWnd) {
        KillTimer(hTrayWnd, TIMER_ID_RESIZE_RELAYOUT);
        RemoveWindowSubclass(hTrayWnd, ShellTrayWndSubclassProc, SUBCLASS_ID_TRAYWND);
    }

    // Only restore toolbars that this mod actually modified
    if (RestoreToolbarMetrics(hToolbar) && hNotify) {
        RedrawWindow(hNotify, nullptr, nullptr,
                     RDW_ERASE | RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
    }
    g_origToolbarStates.erase(hToolbar);
}

void ConfigureTrayInTaskbar(HWND hTaskbar) {
    if (!hTaskbar || !IsCurrentProcessWindow(hTaskbar)) {
        return;
    }

    SetWindowSubclass(hTaskbar, ShellTrayWndSubclassProc, SUBCLASS_ID_TRAYWND, 0);
    WCHAR cls[64]{};
    if (GetClassNameW(hTaskbar, cls, ARRAYSIZE(cls)) &&
        _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
        bool tracked = false;
        for (HWND h : g_subclassedSecondaryTrays) {
            if (h == hTaskbar) { tracked = true; break; }
        }
        if (!tracked) {
            g_subclassedSecondaryTrays.push_back(hTaskbar);
        }
    }

    HWND hTrayNotify = FindWindowExW(hTaskbar, nullptr, L"TrayNotifyWnd", nullptr);
    if (!hTrayNotify) {
        return;
    }

    SetWindowSubclass(hTrayNotify, TrayNotifySubclassProc, SUBCLASS_ID_NOTIFY, 0);

    HWND hPager = FindWindowExW(hTrayNotify, nullptr, L"SysPager", nullptr);
    if (hPager) {
        SetWindowSubclass(hPager, SysPagerSubclassProc, SUBCLASS_ID_PAGER, 0);
        HWND hToolbar = FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr);
        while (hToolbar) {
            ApplyToolbarSettings(hToolbar, false);
            hToolbar = FindWindowExW(hPager, hToolbar, L"ToolbarWindow32", nullptr);
        }
    }
}

void ConfigureOverflowWindow() {
    if (!g_settings.applyToOverflow.load(std::memory_order_relaxed)) {
        return;
    }
    HWND hOverflow = nullptr;
    while ((hOverflow = FindWindowExW(nullptr, hOverflow, L"NotifyIconOverflowWindow", nullptr)) != nullptr) {
        if (!IsCurrentProcessWindow(hOverflow)) continue;
        HWND hPager = FindWindowExW(hOverflow, nullptr, L"SysPager", nullptr);
        HWND hParent = hPager ? hPager : hOverflow;

        HWND hToolbar = FindWindowExW(hParent, nullptr, L"ToolbarWindow32", nullptr);
        while (hToolbar) {
            ApplyToolbarSettings(hToolbar, true);
            hToolbar = FindWindowExW(hParent, hToolbar, L"ToolbarWindow32", nullptr);
        }
    }
}

void FindAndConfigureAllTrayToolbars() {
    Wh_Log(L"FindAndConfigureAllTrayToolbars running on UI thread");

    HWND hPrimaryTaskbar = FindCurrentProcessTaskbarWnd();
    if (hPrimaryTaskbar) {
        ConfigureTrayInTaskbar(hPrimaryTaskbar);
    }

    EnumWindows([](HWND hWnd, LPARAM) WINAPI -> BOOL {
        if (!IsCurrentProcessWindow(hWnd)) return TRUE;
        WCHAR className[64]{};
        if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
            _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
            ConfigureTrayInTaskbar(hWnd);
        }
        return TRUE;
    }, 0);

    ConfigureOverflowWindow();
}

void RestoreAllTrayToolbars() {
    Wh_Log(L"Restoring all tray toolbars");

    auto RestoreTrayInTaskbar = [](HWND hTaskbar) {
        if (!IsWindow(hTaskbar) || !IsCurrentProcessWindow(hTaskbar)) return;
        KillTimer(hTaskbar, TIMER_ID_RESIZE_RELAYOUT);
        RemoveWindowSubclass(hTaskbar, ShellTrayWndSubclassProc, SUBCLASS_ID_TRAYWND);

        HWND hTrayNotify = FindWindowExW(hTaskbar, nullptr, L"TrayNotifyWnd", nullptr);
        if (!hTrayNotify) return;

        KillTimer(hTrayNotify, TIMER_ID_NOTIFY_RELAYOUT);
        RemoveWindowSubclass(hTrayNotify, TrayNotifySubclassProc, SUBCLASS_ID_NOTIFY);

        HWND hPager = FindWindowExW(hTrayNotify, nullptr, L"SysPager", nullptr);
        HWND hChild = FindWindowExW(hTrayNotify, nullptr, nullptr, nullptr);
        while (hChild) {
            RemoveWindowSubclass(hChild, RightControlSubclassProc, SUBCLASS_ID_RIGHTCTRL);
            hChild = FindWindowExW(hTrayNotify, hChild, nullptr, nullptr);
        }

        if (hPager) {
            RemoveWindowSubclass(hPager, SysPagerSubclassProc, SUBCLASS_ID_PAGER);
            HWND hToolbar = FindWindowExW(hPager, nullptr, L"ToolbarWindow32", nullptr);
            while (hToolbar) {
                UnsubclassToolbar(hToolbar);
                hToolbar = FindWindowExW(hPager, hToolbar, L"ToolbarWindow32", nullptr);
            }
        }
    };

    HWND hPrimaryTaskbar = FindCurrentProcessTaskbarWnd();
    if (hPrimaryTaskbar) {
        RestoreTrayInTaskbar(hPrimaryTaskbar);
    }

    for (HWND hSec : g_subclassedSecondaryTrays) {
        RestoreTrayInTaskbar(hSec);
    }
    g_subclassedSecondaryTrays.clear();

    EnumWindows([](HWND hWnd, LPARAM) WINAPI -> BOOL {
        if (!IsCurrentProcessWindow(hWnd)) return TRUE;
        WCHAR className[64]{};
        if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
            _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
            KillTimer(hWnd, TIMER_ID_RESIZE_RELAYOUT);
            RemoveWindowSubclass(hWnd, ShellTrayWndSubclassProc, SUBCLASS_ID_TRAYWND);
        }
        return TRUE;
    }, 0);

    // Restore any overflow toolbars that were actually modified
    std::vector<HWND> remaining;
    for (const auto& kv : g_origToolbarStates) {
        remaining.push_back(kv.first);
    }
    for (HWND hToolbar : remaining) {
        UnsubclassToolbar(hToolbar);
    }
    g_origToolbarStates.clear();

    if (hPrimaryTaskbar) {
        SendMessageW(hPrimaryTaskbar, WM_SETTINGCHANGE, 0,
                     reinterpret_cast<LPARAM>(L"TraySettings"));
    }
}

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
                                 LPVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                        dwStyle, X, Y, nWidth, nHeight,
                                        hWndParent, hMenu, hInstance, lpParam);
    if (!hWnd || g_unloading) {
        return hWnd;
    }

    if ((reinterpret_cast<ULONG_PTR>(lpClassName) & ~static_cast<ULONG_PTR>(0xFFFF)) != 0) {
        if (_wcsicmp(lpClassName, L"ToolbarWindow32") == 0) {
            if (hWndParent) {
                WCHAR parentClass[64]{};
                if (GetClassName(hWndParent, parentClass, ARRAYSIZE(parentClass))) {
                    if (_wcsicmp(parentClass, L"SysPager") == 0) {
                        HWND hGrandParent = GetParent(hWndParent);
                        WCHAR grandParentClass[64]{};
                        if (hGrandParent && GetClassName(hGrandParent, grandParentClass, ARRAYSIZE(grandParentClass))) {
                            if (_wcsicmp(grandParentClass, L"TrayNotifyWnd") == 0) {
                                Wh_Log(L"New tray toolbar created under SysPager: 0x%p", hWnd);
                                HWND hTrayWnd = GetParent(hGrandParent);
                                if (hTrayWnd) {
                                    SetWindowSubclass(hTrayWnd, ShellTrayWndSubclassProc, SUBCLASS_ID_TRAYWND, 0);
                                }
                                SetWindowSubclass(hGrandParent, TrayNotifySubclassProc, SUBCLASS_ID_NOTIFY, 0);
                                SetWindowSubclass(hWndParent, SysPagerSubclassProc, SUBCLASS_ID_PAGER, 0);
                                ApplyToolbarSettings(hWnd, false);
                            } else if (_wcsicmp(grandParentClass, L"NotifyIconOverflowWindow") == 0) {
                                Wh_Log(L"New overflow toolbar created under SysPager: 0x%p", hWnd);
                                ApplyToolbarSettings(hWnd, true);
                            }
                        }
                    } else if (_wcsicmp(parentClass, L"NotifyIconOverflowWindow") == 0) {
                        Wh_Log(L"New overflow toolbar created directly under NotifyIconOverflowWindow: 0x%p", hWnd);
                        ApplyToolbarSettings(hWnd, true);
                    }
                }
            }
        } else if (_wcsicmp(lpClassName, L"SysPager") == 0) {
            if (hWndParent) {
                WCHAR parentClass[64]{};
                if (GetClassName(hWndParent, parentClass, ARRAYSIZE(parentClass)) &&
                    _wcsicmp(parentClass, L"TrayNotifyWnd") == 0) {
                    Wh_Log(L"New SysPager created under TrayNotifyWnd: 0x%p", hWnd);
                    HWND hTrayWnd = GetParent(hWndParent);
                    if (hTrayWnd) {
                        SetWindowSubclass(hTrayWnd, ShellTrayWndSubclassProc, SUBCLASS_ID_TRAYWND, 0);
                    }
                    SetWindowSubclass(hWndParent, TrayNotifySubclassProc, SUBCLASS_ID_NOTIFY, 0);
                    SetWindowSubclass(hWnd, SysPagerSubclassProc, SUBCLASS_ID_PAGER, 0);
                }
            }
        } else if (_wcsicmp(lpClassName, L"TrayNotifyWnd") == 0) {
            Wh_Log(L"New TrayNotifyWnd created: 0x%p", hWnd);
            if (hWndParent) {
                SetWindowSubclass(hWndParent, ShellTrayWndSubclassProc, SUBCLASS_ID_TRAYWND, 0);
            }
            SetWindowSubclass(hWnd, TrayNotifySubclassProc, SUBCLASS_ID_NOTIFY, 0);
        }
    }

    return hWnd;
}

void LoadSettings() {
    int pad = Wh_GetIntSetting(L"horizontalPadding");
    if (pad < 0) {
        pad = 2; // Default 2px
    }
    bool overflow = Wh_GetIntSetting(L"applyToOverflow") != 0;

    g_settings.horizontalPadding.store(pad, std::memory_order_relaxed);
    g_settings.applyToOverflow.store(overflow, std::memory_order_relaxed);

    Wh_Log(L"Settings: horizontalPadding=%d, applyToOverflow=%d", pad, overflow);
}

void ApplySettingsToAllTaskbars() {
    HWND hPrimaryTaskbar = FindCurrentProcessTaskbarWnd();
    if (hPrimaryTaskbar) {
        RunFromWindowThread(
            hPrimaryTaskbar,
            [](void*) WINAPI {
                FindAndConfigureAllTrayToolbars();
            },
            nullptr);
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Taskbar Tray 2-Row Mod (Windows 10 / ExplorerPatcher) " WH_MOD_VERSION);

    LoadSettings();

    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW,
                                        CreateWindowExW_Hook,
                                        &CreateWindowExW_Original)) {
        Wh_Log(L"Failed to hook CreateWindowExW");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"Wh_ModAfterInit: applying initial layout");
    ApplySettingsToAllTaskbars();

    // Multi-stage progressive retry to catch Explorer settling across slow/cold boots
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_stopEvent) {
        g_retryThread = CreateThread(nullptr, 0,
            [](LPVOID) WINAPI -> DWORD {
                const DWORD delays[] = { 300, 700, 1500, 2500 };
                for (DWORD d : delays) {
                    if (WaitForSingleObject(g_stopEvent, d) != WAIT_TIMEOUT) {
                        break;
                    }
                    if (g_unloading) break;
                    ApplySettingsToAllTaskbars();
                }
                return 0;
            },
            nullptr, 0, nullptr);
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"Wh_ModBeforeUninit");
    g_unloading = true;

    if (g_retryThread) {
        if (g_stopEvent) {
            SetEvent(g_stopEvent);
        }
        WaitForSingleObject(g_retryThread, INFINITE);
        CloseHandle(g_retryThread);
        g_retryThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    HWND hPrimaryTaskbar = FindCurrentProcessTaskbarWnd();
    if (hPrimaryTaskbar) {
        RunFromWindowThread(
            hPrimaryTaskbar,
            [](void*) WINAPI {
                RestoreAllTrayToolbars();
            },
            nullptr);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Wh_ModUninit");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Wh_ModSettingsChanged");
    LoadSettings();
    ApplySettingsToAllTaskbars();
}

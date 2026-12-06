// ==WindhawkMod==
// @id              adaptive-taskbar-color
// @name            Adaptive Taskbar Color
// @description     Draws a strip behind the taskbar that matches the color of the maximized app (works with most Windows 11 taskbar themes)
// @version         1.0.0
// @author          Eurycake
// @github          https://github.com/Eurycake
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Adaptive Taskbar Color

Draws a colored strip directly behind the Windows taskbar that dynamically
matches the edge color of the currently focused maximized window. Designed to
pair with most taskbar themes from **Windows 11 Taskbar Styler**.

## Preview

**Mod disabled** (taskbar stays static):

![Adaptive Taskbar Color disabled](https://raw.githubusercontent.com/Eurycake/adaptive-taskbar-color/main/demo-disabled.gif)

**Mod enabled** (taskbar dynamically matches the maximized app):

![Adaptive Taskbar Color enabled](https://raw.githubusercontent.com/Eurycake/adaptive-taskbar-color/main/demo-enabled.gif)

## Features
- **Runs outside Explorer**: Runs as a dedicated Windhawk tool process with no
  `explorer.exe` injection or XAML hooks, and survives Explorer restarts.
- **Instant 1-frame switching** with zero overshoot flash on every app switch.
- **Automatic tint correction** (~2–3 frames) when a theme applies acrylic blur
  or tint, while staying 1-frame instant on fully transparent themes.
- **Zero configuration** — works automatically for both transparent and tinted
  themes with no settings required.
- Automatically hides when no window is maximized on the primary monitor or
  when showing the desktop.
- Supports both bottom- and top-docked taskbars.

## Comparison with similar mods
- **[Top Taskbar Bleed](https://windhawk.net/mods/top-taskbar-bleed)**: Injects
  into `explorer.exe` to insert a XAML panel inside the taskbar and samples the
  window's **title bar** (designed around top-docked taskbars, with extensive
  per-app settings and multi-monitor support). **Adaptive Taskbar Color** takes
  a fundamentally different approach: it runs in Windhawk's isolated tool
  process with **no `explorer.exe` injection or XAML hooks**, samples the actual
  **app edge touching the taskbar** (so bottom-docked taskbars blend seamlessly
  with scrolling content and pages whose bottom differs from their title bar),
  and uses closed-loop tint compensation to work cleanly underneath translucent
  **Windows 11 Taskbar Styler** themes with zero configuration.
- **[Taskbar Background Helper](https://windhawk.net/mods/taskbar-background-helper)**:
  Applies a fixed color or blur when maximized rather than dynamically sampling
  the active window's color.

## Performance, RAM & Power Usage
- **RAM**: Negligible (~1–2 MB total, using a single reused ~100–250 KB
  capture buffer depending on monitor width and DPI).
- **CPU / GPU**: Event-driven and adaptive. When no window is maximized, the
  poll timer is **completely off** (no periodic polling or screen capture).
  While a maximized window is active, it polls at 16 ms only during active
  transitions or color changes (e.g., scrolling) and automatically drops to a
  low 200 ms steady poll once the color settles.
- **Power / Battery**: Minimal impact on both desktop and battery-powered
  laptops thanks to zero idle polling when unmaximized and low steady polling
  on static maximized windows.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>

EXTERN_C IMAGE_DOS_HEADER __ImageBase;
#define HINST_THISCOMPONENT ((HINSTANCE)&__ImageBase)

namespace {

constexpr int kSampleOffset = 6;
constexpr int kObservedInset = 3;
constexpr int kSampleCount = 7;
constexpr UINT kTimerId = 1;
constexpr UINT kFastTimerMs = 16;
constexpr UINT kSteadyTimerMs = 200;
constexpr ULONGLONG kFastHoldMs = 800;
constexpr double kCorrectionGain = 0.85;
constexpr double kMaxCorrectionOffset = 80.0;
constexpr int kResetDiffThreshold = 24;
constexpr WCHAR kStripClassName[] = L"WindhawkAdaptiveTaskbarColorStrip";

std::atomic<bool> g_stopping{false};
std::atomic<HWND> g_stripWnd{nullptr};
HANDLE g_thread = nullptr;

// State accessed exclusively on StripThread.
struct StripState {
    HWND cachedTaskbar = nullptr;
    COLORREF currentColor = CLR_INVALID;
    COLORREF prevTarget = CLR_INVALID;
    RECT lastRect = {};
    double offset[3] = {0.0, 0.0, 0.0};
    UINT activeTimerMs = 0;
    ULONGLONG fastUntilTick = 0;
    bool shown = false;
    bool inTick = false;

    HDC capDC = nullptr;
    HBITMAP capBmp = nullptr;
    HGDIOBJ capOldBmp = nullptr;
    DWORD* capBits = nullptr;
    int capW = 0;
    int capH = 0;

    void FreeCaptureBuffer() {
        if (capDC) {
            if (capOldBmp) {
                SelectObject(capDC, capOldBmp);
                capOldBmp = nullptr;
            }
            DeleteDC(capDC);
            capDC = nullptr;
        }
        if (capBmp) {
            DeleteObject(capBmp);
            capBmp = nullptr;
        }
        capBits = nullptr;
        capW = 0;
        capH = 0;
    }

    bool EnsureCaptureBuffer(HDC screenDC, int w, int h) {
        if (w <= 0 || h <= 0) {
            return false;
        }
        if (capDC && capBits && w == capW && h == capH) {
            return true;
        }
        FreeCaptureBuffer();

        capDC = CreateCompatibleDC(screenDC);
        if (!capDC) {
            return false;
        }

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;  // Top-down DIB.
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        capBmp = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS,
                                  reinterpret_cast<void**>(&capBits), nullptr, 0);
        if (!capBmp || !capBits) {
            FreeCaptureBuffer();
            return false;
        }

        capOldBmp = SelectObject(capDC, capBmp);
        capW = w;
        capH = h;
        return true;
    }

    void ResetCorrection() {
        offset[0] = offset[1] = offset[2] = 0.0;
        prevTarget = CLR_INVALID;
    }
};

StripState g_state;

struct ReentrancyGuard {
    bool& flag;
    bool acquired;

    explicit ReentrancyGuard(bool& f) : flag(f), acquired(!f) {
        if (acquired) {
            flag = true;
        }
    }
    ~ReentrancyGuard() {
        if (acquired) {
            flag = false;
        }
    }
};

void SetPollInterval(HWND wnd, UINT intervalMs) {
    if (g_state.activeTimerMs == intervalMs) {
        return;
    }
    if (intervalMs == 0) {
        KillTimer(wnd, kTimerId);
    } else {
        SetTimer(wnd, kTimerId, intervalMs, nullptr);
    }
    g_state.activeTimerMs = intervalMs;
}

HWND GetTaskbarWindow() {
    if (!g_state.cachedTaskbar || !IsWindow(g_state.cachedTaskbar)) {
        g_state.cachedTaskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    }
    return g_state.cachedTaskbar;
}

int MaxChannelDiff(COLORREF a, COLORREF b) {
    int dr = std::abs(static_cast<int>(GetRValue(a)) - static_cast<int>(GetRValue(b)));
    int dg = std::abs(static_cast<int>(GetGValue(a)) - static_cast<int>(GetGValue(b)));
    int db = std::abs(static_cast<int>(GetBValue(a)) - static_cast<int>(GetBValue(b)));
    return (std::max)(dr, (std::max)(dg, db));
}

bool IsTaskbarOrShellPopup(HWND hwnd) {
    WCHAR cls[64];
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return wcscmp(cls, L"Shell_TrayWnd") == 0 ||
           wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
           wcscmp(cls, kStripClassName) == 0 ||
           wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
           wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0 ||
           wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0;
}

COLORREF SampleRowMedianFromDib(const DWORD* row, int width) {
    BYTE r[kSampleCount];
    BYTE g[kSampleCount];
    BYTE b[kSampleCount];
    for (int i = 0; i < kSampleCount; ++i) {
        int x = (width * (2 * i + 1)) / (2 * kSampleCount);
        DWORD px = row[x];
        r[i] = static_cast<BYTE>((px >> 16) & 0xFF);
        g[i] = static_cast<BYTE>((px >> 8) & 0xFF);
        b[i] = static_cast<BYTE>(px & 0xFF);
    }
    std::sort(r, r + kSampleCount);
    std::sort(g, g + kSampleCount);
    std::sort(b, b + kSampleCount);
    constexpr int kMid = kSampleCount / 2;
    return RGB(r[kMid], g[kMid], b[kMid]);
}

void PositionBehindTaskbar(HWND wnd, HWND taskbar, const RECT& rc) {
    bool needsUpdate = !g_state.shown ||
                       !EqualRect(&rc, &g_state.lastRect) ||
                       GetWindow(taskbar, GW_HWNDNEXT) != wnd;
    if (needsUpdate) {
        SetWindowPos(wnd, taskbar, rc.left, rc.top,
                     rc.right - rc.left, rc.bottom - rc.top,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_state.lastRect = rc;
        g_state.shown = true;
    }
}

void HideStrip(HWND wnd) {
    if (g_state.shown) {
        ShowWindow(wnd, SW_HIDE);
        g_state.shown = false;
        g_state.lastRect = {};
    }
    g_state.ResetCorrection();
    SetPollInterval(wnd, 0);
}

void Tick(HWND wnd) {
    if (!wnd) {
        return;
    }
    ReentrancyGuard guard(g_state.inTick);
    if (!guard.acquired) {
        return;
    }

    HWND taskbar = GetTaskbarWindow();
    RECT rc = {};
    if (!taskbar || !IsWindowVisible(taskbar) || !GetWindowRect(taskbar, &rc)) {
        HideStrip(wnd);
        return;
    }

    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    if (width <= 0 || height <= 0) {
        HideStrip(wnd);
        return;
    }

    HWND fg = GetForegroundWindow();
    if (fg && IsTaskbarOrShellPopup(fg)) {
        if (g_state.shown) {
            PositionBehindTaskbar(wnd, taskbar, rc);
            UINT nextInterval = (GetTickCount64() < g_state.fastUntilTick)
                                    ? kFastTimerMs
                                    : kSteadyTimerMs;
            SetPollInterval(wnd, nextInterval);
        } else {
            SetPollInterval(wnd, 0);
        }
        return;
    }

    HMONITOR taskbarMon = MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST);
    bool maximizedHere = fg && IsZoomed(fg) && IsWindowVisible(fg) &&
                         MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST) == taskbarMon;
    if (!maximizedHere) {
        HideStrip(wnd);
        return;
    }

    MONITORINFO mi = {sizeof(mi)};
    if (!GetMonitorInfoW(taskbarMon, &mi)) {
        HideStrip(wnd);
        return;
    }

    // Support both bottom-docked (default) and top-docked taskbars.
    bool isTopTaskbar = rc.top <= mi.rcMonitor.top + 4;
    int sampleY = isTopTaskbar ? (rc.bottom + kSampleOffset)
                               : (rc.top - kSampleOffset);
    if (sampleY < mi.rcMonitor.top || sampleY >= mi.rcMonitor.bottom) {
        HideStrip(wnd);
        return;
    }

    // Sample the observed taskbar color a few pixels inside the edge facing the
    // maximized app, clearing the 1 px border while avoiding taskbar icons.
    int obsY = isTopTaskbar
                   ? (std::max)(static_cast<int>(rc.top),
                                static_cast<int>(rc.bottom) - 1 - kObservedInset)
                   : (std::min)(static_cast<int>(rc.bottom) - 1,
                                static_cast<int>(rc.top) + kObservedInset);

    int topY = (std::min)(sampleY, obsY);
    int capH = (std::max)(sampleY, obsY) - topY + 1;

    HDC screenDC = GetDC(nullptr);
    if (!screenDC) {
        return;
    }

    bool captured = g_state.EnsureCaptureBuffer(screenDC, width, capH) &&
                    BitBlt(g_state.capDC, 0, 0, width, capH,
                           screenDC, rc.left, topY, SRCCOPY);
    ReleaseDC(nullptr, screenDC);

    if (!captured) {
        SetPollInterval(wnd, kSteadyTimerMs);
        return;
    }

    COLORREF target = SampleRowMedianFromDib(
        g_state.capBits + (sampleY - topY) * width, width);
    COLORREF observed = SampleRowMedianFromDib(
        g_state.capBits + (obsY - topY) * width, width);

    // Reset offset on large color jumps so frame 1 lands directly on the new
    // target without overshooting from the previous app's correction.
    bool targetChanged = target != g_state.prevTarget;
    if (g_state.prevTarget == CLR_INVALID ||
        MaxChannelDiff(target, g_state.prevTarget) >= kResetDiffThreshold) {
        g_state.offset[0] = g_state.offset[1] = g_state.offset[2] = 0.0;
    }

    double t[3] = {
        static_cast<double>(GetRValue(target)),
        static_cast<double>(GetGValue(target)),
        static_cast<double>(GetBValue(target)),
    };

    bool correctionAdjusted = false;
    if (g_state.shown && !targetChanged) {
        double o[3] = {
            static_cast<double>(GetRValue(observed)),
            static_cast<double>(GetGValue(observed)),
            static_cast<double>(GetBValue(observed)),
        };
        for (int i = 0; i < 3; ++i) {
            double err = t[i] - o[i];
            if (std::abs(err) > 1.0) {
                double nextOffset = std::clamp(
                    g_state.offset[i] + kCorrectionGain * err,
                    -kMaxCorrectionOffset, kMaxCorrectionOffset);
                if (std::abs(nextOffset - g_state.offset[i]) > 0.25) {
                    g_state.offset[i] = nextOffset;
                    correctionAdjusted = true;
                }
            }
        }
    }
    g_state.prevTarget = target;

    COLORREF drawColor = RGB(
        static_cast<BYTE>(std::lround(std::clamp(t[0] + g_state.offset[0], 0.0, 255.0))),
        static_cast<BYTE>(std::lround(std::clamp(t[1] + g_state.offset[1], 0.0, 255.0))),
        static_cast<BYTE>(std::lround(std::clamp(t[2] + g_state.offset[2], 0.0, 255.0))));

    bool wasHidden = !g_state.shown;
    bool colorChanged = drawColor != g_state.currentColor;
    if (colorChanged) {
        g_state.currentColor = drawColor;
    }

    PositionBehindTaskbar(wnd, taskbar, rc);

    if (colorChanged) {
        InvalidateRect(wnd, nullptr, FALSE);
        UpdateWindow(wnd);
    }

    ULONGLONG now = GetTickCount64();
    if (wasHidden || targetChanged || colorChanged || correctionAdjusted) {
        g_state.fastUntilTick = now + kFastHoldMs;
    }
    SetPollInterval(wnd, (now < g_state.fastUntilTick) ? kFastTimerMs : kSteadyTimerMs);
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                           LONG idObject, LONG idChild, DWORD, DWORD) {
    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) {
            return;
        }
        HWND fg = GetForegroundWindow();
        if (hwnd != fg && hwnd != g_state.cachedTaskbar) {
            return;
        }
    }

    if (HWND wnd = g_stripWnd.load(std::memory_order_acquire)) {
        g_state.fastUntilTick = GetTickCount64() + kFastHoldMs;
        Tick(wnd);
    }
}

LRESULT CALLBACK StripWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            if (dc && g_state.currentColor != CLR_INVALID) {
                HBRUSH brush = CreateSolidBrush(g_state.currentColor);
                if (brush) {
                    FillRect(dc, &ps.rcPaint, brush);
                    DeleteObject(brush);
                }
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_TIMER:
            if (wParam == kTimerId) {
                Tick(hwnd);
            }
            return 0;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            SetPollInterval(hwnd, 0);
            g_state.FreeCaptureBuffer();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI StripThread(LPVOID) {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = StripWndProc;
    wc.hInstance = HINST_THISCOMPONENT;
    wc.lpszClassName = kStripClassName;
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"Failed to register strip window class: %lu", GetLastError());
        return 1;
    }

    HWND wnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        kStripClassName, L"", WS_POPUP, 0, 0, 0, 0,
        nullptr, nullptr, HINST_THISCOMPONENT, nullptr);
    if (!wnd) {
        Wh_Log(L"Failed to create strip window: %lu", GetLastError());
        UnregisterClassW(kStripClassName, HINST_THISCOMPONENT);
        return 1;
    }

    g_stripWnd.store(wnd, std::memory_order_seq_cst);
    if (g_stopping.load(std::memory_order_seq_cst)) {
        g_stripWnd.store(nullptr, std::memory_order_seq_cst);
        DestroyWindow(wnd);
        UnregisterClassW(kStripClassName, HINST_THISCOMPONENT);
        return 0;
    }

    HWINEVENTHOOK hFg = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK hMinStart = SetWinEventHook(
        EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZESTART,
        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK hMinEnd = SetWinEventHook(
        EVENT_SYSTEM_MINIMIZEEND, EVENT_SYSTEM_MINIMIZEEND,
        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK hLoc = SetWinEventHook(
        EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE,
        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);

    // Run once at startup in case a window is already maximized.
    g_state.fastUntilTick = GetTickCount64() + kFastHoldMs;
    Tick(wnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (hFg) {
        UnhookWinEvent(hFg);
    }
    if (hMinStart) {
        UnhookWinEvent(hMinStart);
    }
    if (hMinEnd) {
        UnhookWinEvent(hMinEnd);
    }
    if (hLoc) {
        UnhookWinEvent(hLoc);
    }

    g_stripWnd.store(nullptr, std::memory_order_seq_cst);
    g_state = {};
    UnregisterClassW(kStripClassName, HINST_THISCOMPONENT);
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    g_stopping.store(false, std::memory_order_seq_cst);
    g_thread = CreateThread(nullptr, 0, StripThread, nullptr, 0, nullptr);
    if (!g_thread) {
        Wh_Log(L"Failed to create strip thread: %lu", GetLastError());
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {}

void WhTool_ModUninit() {
    g_stopping.store(true, std::memory_order_seq_cst);
    if (HWND wnd = g_stripWnd.load(std::memory_order_seq_cst)) {
        PostMessageW(wnd, WM_CLOSE, 0, 0);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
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

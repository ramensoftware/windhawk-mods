// ==WindhawkMod==
// @id              adaptive-taskbar-color
// @name            Adaptive Taskbar Color
// @description     Draws a strip behind the taskbar that matches the color of the maximized app (works with most Windows 11 taskbar themes)
// @version         1.0.0
// @author          Eurycake
// @github          https://github.com/Eurycake
// @include         explorer.exe
// @compilerOptions -luser32 -lgdi32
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
- **Instant 1-frame switching** with zero overshoot flash on every app switch.
- **Automatic tint correction** (~2–3 frames) when a theme applies acrylic blur
  or tint, while staying 1-frame instant on fully transparent themes.
- **Zero configuration** — works automatically for both transparent and tinted
  themes with no settings required.
- Automatically hides when no window is maximized on the primary monitor or
  when showing the desktop.
- Supports both bottom- and top-docked taskbars.

## Performance, RAM & Power Usage
- **RAM**: Negligible (~1–2 MB total, using a single reused ~250–700 KB
  capture buffer depending on monitor width and DPI).
- **CPU / GPU**: Very lightweight (typically ~0–1% CPU). Screen capture is
  skipped completely whenever no window is maximized. While a maximized window
  is active, it samples a narrow strip across the taskbar edge at ~60 Hz
  (~16 ms) for instant responsiveness.
- **Power / Battery**: Minimal impact on desktop PCs. On laptops running on
  battery, continuous 60 Hz desktop sampling while using maximized apps may
  slightly increase idle CPU/GPU wakeups compared to the stock taskbar.
*/
// ==/WindhawkModReadme==

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>

namespace {

constexpr int kSampleOffset = 6;
constexpr int kSampleCount = 7;
constexpr UINT kTimerId = 1;
constexpr UINT kTimerIntervalMs = 16;
constexpr double kCorrectionGain = 0.85;
constexpr double kMaxCorrectionOffset = 80.0;
constexpr int kResetDiffThreshold = 24;
constexpr WCHAR kStripClassName[] = L"WindhawkAdaptiveTaskbarColorStrip";

std::atomic<bool> g_stopping{false};
std::atomic<HWND> g_stripWnd{nullptr};
HANDLE g_thread = nullptr;

// State accessed exclusively on StripThread.
struct StripState {
    COLORREF currentColor = CLR_INVALID;
    COLORREF prevTarget = CLR_INVALID;
    RECT lastRect = {};
    double offset[3] = {0.0, 0.0, 0.0};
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

bool IsCurrentProcessWindow(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid == GetCurrentProcessId();
}

COLORREF DibPixelToColorRef(DWORD px) {
    return RGB((px >> 16) & 0xFF, (px >> 8) & 0xFF, px & 0xFF);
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

COLORREF MostCommonColor(const COLORREF* samples, int count) {
    COLORREF best = samples[0];
    int bestCount = 0;
    for (int i = 0; i < count; ++i) {
        int matches = 0;
        for (int j = 0; j < count; ++j) {
            if (samples[j] == samples[i]) {
                ++matches;
            }
        }
        if (matches > bestCount) {
            bestCount = matches;
            best = samples[i];
        }
    }
    return best;
}

COLORREF SampleRowFromDib(const DWORD* row, int width) {
    COLORREF samples[kSampleCount];
    for (int i = 0; i < kSampleCount; ++i) {
        int x = (width * (2 * i + 1)) / (2 * kSampleCount);
        samples[i] = DibPixelToColorRef(row[x]);
    }
    return MostCommonColor(samples, kSampleCount);
}

COLORREF SampleRowWithGetPixel(HDC dc, int left, int width, int y) {
    COLORREF samples[kSampleCount];
    int n = 0;
    for (int i = 0; i < kSampleCount; ++i) {
        int x = left + (width * (2 * i + 1)) / (2 * kSampleCount);
        COLORREF c = GetPixel(dc, x, y);
        if (c != CLR_INVALID) {
            samples[n++] = c;
        }
    }
    return n > 0 ? MostCommonColor(samples, n) : CLR_INVALID;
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
}

void Tick(HWND wnd) {
    if (!wnd) {
        return;
    }
    ReentrancyGuard guard(g_state.inTick);
    if (!guard.acquired) {
        return;
    }

    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT rc = {};
    if (!taskbar || !IsCurrentProcessWindow(taskbar) ||
        !IsWindowVisible(taskbar) || !GetWindowRect(taskbar, &rc)) {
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
        return;
    }

    // Support both bottom-docked (default) and top-docked taskbars.
    bool isTopTaskbar = rc.top <= mi.rcMonitor.top + 4;
    int sampleY = isTopTaskbar ? (rc.bottom + kSampleOffset)
                               : (rc.top - kSampleOffset);
    if (sampleY < mi.rcMonitor.top || sampleY >= mi.rcMonitor.bottom) {
        return;
    }

    HDC screenDC = GetDC(nullptr);
    if (!screenDC) {
        return;
    }

    int obsY = rc.top + height / 2;
    int topY = (std::min)(sampleY, obsY);
    int capH = (std::max)(sampleY, obsY) - topY + 1;

    COLORREF target = CLR_INVALID;
    COLORREF observed = CLR_INVALID;
    if (g_state.EnsureCaptureBuffer(screenDC, width, capH) &&
        BitBlt(g_state.capDC, 0, 0, width, capH, screenDC, rc.left, topY, SRCCOPY)) {
        target = SampleRowFromDib(g_state.capBits + (sampleY - topY) * width, width);
        observed = SampleRowFromDib(g_state.capBits + (obsY - topY) * width, width);
    } else {
        target = SampleRowWithGetPixel(screenDC, rc.left, width, sampleY);
        observed = SampleRowWithGetPixel(screenDC, rc.left, width, obsY);
    }
    ReleaseDC(nullptr, screenDC);

    if (target == CLR_INVALID) {
        return;
    }

    // Reset offset on large color jumps so frame 1 lands directly on the new
    // target without overshooting from the previous app's correction.
    if (g_state.prevTarget == CLR_INVALID ||
        MaxChannelDiff(target, g_state.prevTarget) >= kResetDiffThreshold) {
        g_state.offset[0] = g_state.offset[1] = g_state.offset[2] = 0.0;
    }

    double t[3] = {
        static_cast<double>(GetRValue(target)),
        static_cast<double>(GetGValue(target)),
        static_cast<double>(GetBValue(target)),
    };

    if (g_state.shown && target == g_state.prevTarget && observed != CLR_INVALID) {
        double o[3] = {
            static_cast<double>(GetRValue(observed)),
            static_cast<double>(GetGValue(observed)),
            static_cast<double>(GetBValue(observed)),
        };
        for (int i = 0; i < 3; ++i) {
            double err = t[i] - o[i];
            if (std::abs(err) > 1.0) {
                g_state.offset[i] = std::clamp(
                    g_state.offset[i] + kCorrectionGain * err,
                    -kMaxCorrectionOffset, kMaxCorrectionOffset);
            }
        }
    }
    g_state.prevTarget = target;

    COLORREF drawColor = RGB(
        static_cast<BYTE>(std::lround(std::clamp(t[0] + g_state.offset[0], 0.0, 255.0))),
        static_cast<BYTE>(std::lround(std::clamp(t[1] + g_state.offset[1], 0.0, 255.0))),
        static_cast<BYTE>(std::lround(std::clamp(t[2] + g_state.offset[2], 0.0, 255.0))));

    bool colorChanged = drawColor != g_state.currentColor;
    if (colorChanged) {
        g_state.currentColor = drawColor;
    }

    PositionBehindTaskbar(wnd, taskbar, rc);

    if (colorChanged) {
        InvalidateRect(wnd, nullptr, FALSE);
        UpdateWindow(wnd);
    }
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    if (HWND wnd = g_stripWnd.load(std::memory_order_acquire)) {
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
            KillTimer(hwnd, kTimerId);
            g_state.FreeCaptureBuffer();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI StripThread(LPVOID) {
    HINSTANCE inst = GetModuleHandleW(nullptr);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = StripWndProc;
    wc.hInstance = inst;
    wc.lpszClassName = kStripClassName;
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"Failed to register strip window class: %lu", GetLastError());
        return 1;
    }

    HWND wnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        kStripClassName, L"", WS_POPUP, 0, 0, 0, 0,
        nullptr, nullptr, inst, nullptr);
    if (!wnd) {
        Wh_Log(L"Failed to create strip window: %lu", GetLastError());
        UnregisterClassW(kStripClassName, inst);
        return 1;
    }

    g_stripWnd.store(wnd, std::memory_order_seq_cst);
    if (g_stopping.load(std::memory_order_seq_cst)) {
        g_stripWnd.store(nullptr, std::memory_order_seq_cst);
        DestroyWindow(wnd);
        UnregisterClassW(kStripClassName, inst);
        return 0;
    }

    SetTimer(wnd, kTimerId, kTimerIntervalMs, nullptr);

    HWINEVENTHOOK hFg = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK hMinStart = SetWinEventHook(
        EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZESTART,
        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK hMinEnd = SetWinEventHook(
        EVENT_SYSTEM_MINIMIZEEND, EVENT_SYSTEM_MINIMIZEEND,
        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);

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

    g_stripWnd.store(nullptr, std::memory_order_seq_cst);
    g_state = {};
    UnregisterClassW(kStripClassName, inst);
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    // Only run in the explorer.exe instance that owns the taskbar.
    if (HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
        taskbar && !IsCurrentProcessWindow(taskbar)) {
        return TRUE;
    }

    g_stopping.store(false, std::memory_order_seq_cst);
    g_thread = CreateThread(nullptr, 0, StripThread, nullptr, 0, nullptr);
    if (!g_thread) {
        Wh_Log(L"Failed to create strip thread: %lu", GetLastError());
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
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

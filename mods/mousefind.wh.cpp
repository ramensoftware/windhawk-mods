TEST_LINE_1
    indented// ==WindhawkMod==
// @id              mousefind
// @name            mousefind
// @description     Shake the mouse to show a large arrow at the cursor position
// @version         1.0
// @author          Hakan Yılmaz
// @github          https://github.com/HakanYilmazzz
// @include         explorer.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# mousefind

Shake the mouse quickly and a large arrow appears at the cursor position, so
you can find it instantly on large or multiple screens. The arrow grows in
smoothly, follows the cursor while you keep shaking, then shrinks and
disappears once you stop.

The arrow is drawn with anti-aliasing in a click-through overlay window, so it
never steals focus or blocks clicks. While the arrow is visible, the real
cursor is hidden (optional) so only the big arrow is shown. The cursor scheme
is restored from the registry when the arrow disappears; nothing is written
to the registry.

## Settings

- **Direction changes:** how many quick direction changes within the detection
  window count as a shake.
- **Minimum movement:** how many pixels the cursor must travel in one direction
  before a reversal counts. Higher values ignore small, accidental jiggles.
- **Detection window:** the time span (ms) in which direction changes are
  counted.
- **Hold time:** how long (ms) the arrow stays after shaking stops.
- **Arrow size:** scale factor of the arrow (5 = five times the normal cursor).
- **Hide real cursor:** hides the system cursor while the big arrow is shown.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- reversals: 4
  $name: Direction changes
  $description: Number of quick direction changes that count as a shake
- minSegment: 30
  $name: Minimum movement (px)
  $description: Distance to travel in one direction before a reversal counts
- windowMs: 700
  $name: Detection window (ms)
  $description: Time span in which direction changes are counted
- holdMs: 800
  $name: Hold time (ms)
  $description: How long the arrow stays after shaking stops
- arrowScale: 5
  $name: Arrow size
  $description: Scale factor of the arrow relative to the normal cursor
- hideCursor: true
  $name: Hide real cursor
  $description: Hide the system cursor while the big arrow is shown
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <gdiplus.h>

#include <cmath>
#include <cstring>
#include <deque>

using namespace Gdiplus;

struct {
    int reversals;
    int minSegment;
    int windowMs;
    int holdMs;
    int arrowScale;
    bool hideCursor;
} g_cfg;

// Standard arrow cursor shape, tip at (0, 0).
const PointF kArrow[] = {{0, 0},  {0, 16},  {4, 12}, {7, 19},
                         {10, 18}, {7, 11}, {12, 11}};

// System cursors hidden while the big arrow is shown.
const DWORD kCursorIds[] = {32512, 32513, 32514, 32515, 32516, 32642, 32643,
                            32644, 32645, 32646, 32648, 32649, 32650};

const wchar_t kClassName[] = L"mousefind_wh_overlay";

HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
int g_winSize = 0;
bool g_cursorHidden = false;
bool g_visible = false;
double g_scale = 0;
double g_lastShake = -1e9;
double g_lastTick = 0;

// ----------------------------- Shake detection -----------------------------

struct AxisShakeDetector {
    int direction = 0;
    bool hasValue = false;
    LONG extreme = 0;

    // Returns true when a direction reversal happened.
    bool Update(LONG value, int minSegment) {
        if (!hasValue) {
            hasValue = true;
            extreme = value;
            return false;
        }
        if (direction == 0) {
            if (labs(value - extreme) >= 3) {  // ignore tiny jitter
                direction = value > extreme ? 1 : -1;
                extreme = value;
            }
            return false;
        }
        if (direction > 0) {
            if (value > extreme) {
                extreme = value;
                return false;
            }
            if (extreme - value >= minSegment) {
                direction = -1;
                extreme = value;
                return true;
            }
        } else {
            if (value < extreme) {
                extreme = value;
                return false;
            }
            if (value - extreme >= minSegment) {
                direction = 1;
                extreme = value;
                return true;
            }
        }
        return false;
    }
};

struct ShakeDetector {
    AxisShakeDetector axes[2];
    std::deque<double> events[2];

    // Returns true if there were enough reversals within the detection window.
    bool Update(LONG x, LONG y, double now) {
        LONG values[2] = {x, y};
        size_t best = 0;
        for (int i = 0; i < 2; i++) {
            if (axes[i].Update(values[i], g_cfg.minSegment)) {
                events[i].push_back(now);
            }
            while (!events[i].empty() &&
                   now - events[i].front() > g_cfg.windowMs / 1000.0) {
                events[i].pop_front();
            }
            if (events[i].size() > best) {
                best = events[i].size();
            }
        }
        return best >= (size_t)g_cfg.reversals;
    }
};

ShakeDetector g_shake;

// --------------------------------- Helpers ---------------------------------

double NowSeconds() {
    static LARGE_INTEGER freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / freq.QuadPart;
}

void HideSystemCursor() {
    if (g_cursorHidden || !g_cfg.hideCursor) {
        return;
    }
    BYTE andPlane[128];
    BYTE xorPlane[128];
    memset(andPlane, 0xFF, sizeof(andPlane));  // 1 = background visible
    memset(xorPlane, 0, sizeof(xorPlane));
    for (DWORD id : kCursorIds) {
        HCURSOR blank =
            CreateCursor(nullptr, 0, 0, 32, 32, andPlane, xorPlane);
        if (blank) {
            SetSystemCursor(blank, id);  // the system takes ownership
        }
    }
    g_cursorHidden = true;
}

void RestoreSystemCursor() {
    // Reloads the user's cursor scheme from the registry.
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
    g_cursorHidden = false;
}

// --------------------------------- Drawing ---------------------------------

void Render(HWND hwnd, POINT cursor, double scale) {
    int size = g_winSize;
    HDC screenDc = GetDC(nullptr);
    HDC memDc = CreateCompatibleDC(screenDc);

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;  // top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(screenDc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) {
        DeleteDC(memDc);
        ReleaseDC(nullptr, screenDc);
        return;
    }
    HGDIOBJ oldBitmap = SelectObject(memDc, bitmap);

    {
        Bitmap canvas(size, size, size * 4, PixelFormat32bppPARGB,
                      (BYTE*)bits);
        Graphics graphics(&canvas);
        graphics.SetSmoothingMode(SmoothingModeAntiAlias);
        graphics.Clear(Color(0, 0, 0, 0));

        if (scale > 0.02) {
            REAL k = (REAL)(g_cfg.arrowScale * scale);
            REAL center = size / 2.0f;
            PointF points[7];
            for (int i = 0; i < 7; i++) {
                points[i] = PointF(center + kArrow[i].X * k,
                                   center + kArrow[i].Y * k);
            }
            SolidBrush fill(Color(255, 255, 255, 255));
            Pen edge(Color(255, 0, 0, 0), (REAL)fmax(1.0, 2.5 * scale));
            edge.SetLineJoin(LineJoinMiter);
            graphics.FillPolygon(&fill, points, 7);
            graphics.DrawPolygon(&edge, points, 7);
        }
    }

    // The arrow tip sits exactly at the cursor position.
    POINT dst{cursor.x - size / 2, cursor.y - size / 2};
    POINT src{0, 0};
    SIZE windowSize{size, size};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, screenDc, &dst, &windowSize, memDc, &src, 0,
                        &blend, ULW_ALPHA);

    SelectObject(memDc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memDc);
    ReleaseDC(nullptr, screenDc);
}

// -------------------------------- Main loop --------------------------------

void Tick(HWND hwnd) {
    double now = NowSeconds();
    double dt = now - g_lastTick;
    g_lastTick = now;

    POINT pt;
    if (!GetCursorPos(&pt)) {
        return;
    }
    if (g_shake.Update(pt.x, pt.y, now)) {
        g_lastShake = now;
    }
    bool active = (now - g_lastShake) < g_cfg.holdMs / 1000.0;

    double target = active ? 1.0 : 0.0;
    g_scale += (target - g_scale) * (1 - exp(-dt * 16));

    if (active && !g_visible) {
        g_visible = true;
        HideSystemCursor();
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    } else if (!active && g_visible && g_scale < 0.03) {
        g_visible = false;
        g_scale = 0;
        ShowWindow(hwnd, SW_HIDE);
        if (g_cursorHidden) {
            RestoreSystemCursor();
        }
    }

    if (g_visible) {
        Render(hwnd, pt, g_scale);
    }
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd,
                                UINT msg,
                                WPARAM wParam,
                                LPARAM lParam) {
    switch (msg) {
        case WM_TIMER:
            Tick(hwnd);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI OverlayThread(LPVOID) {
    // Physical pixel coordinates on mixed-DPI multi-monitor setups.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    GdiplusStartupInput gdiplusInput;
    ULONG_PTR gdiplusToken = 0;
    GdiplusStartup(&gdiplusToken, &gdiplusInput, nullptr);

    // Fix a cursor left hidden by a previous crash.
    RestoreSystemCursor();

    HINSTANCE hInstance = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = kClassName;
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE,
        kClassName, L"mousefind", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
        hInstance, nullptr);

    if (hwnd) {
        g_lastTick = NowSeconds();
        SetTimer(hwnd, 1, 8, nullptr);  // rounded up to ~15 ms by Windows

        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (IsWindow(hwnd)) {
            DestroyWindow(hwnd);
        }
    } else {
        Wh_Log(L"CreateWindowExW failed: %u", GetLastError());
    }

    if (g_cursorHidden) {
        RestoreSystemCursor();
    }
    UnregisterClassW(kClassName, hInstance);
    GdiplusShutdown(gdiplusToken);
    return 0;
}

// -------------------------------- Windhawk --------------------------------

void LoadSettings() {
    g_cfg.reversals = Wh_GetIntSetting(L"reversals");
    g_cfg.minSegment = Wh_GetIntSetting(L"minSegment");
    g_cfg.windowMs = Wh_GetIntSetting(L"windowMs");
    g_cfg.holdMs = Wh_GetIntSetting(L"holdMs");
    g_cfg.arrowScale = Wh_GetIntSetting(L"arrowScale");
    g_cfg.hideCursor = Wh_GetIntSetting(L"hideCursor") != 0;

    if (g_cfg.reversals < 2) {
        g_cfg.reversals = 2;
    }
    if (g_cfg.minSegment < 5) {
        g_cfg.minSegment = 5;
    }
    if (g_cfg.windowMs < 100) {
        g_cfg.windowMs = 100;
    }
    if (g_cfg.holdMs < 0) {
        g_cfg.holdMs = 0;
    }
    if (g_cfg.arrowScale < 1) {
        g_cfg.arrowScale = 1;
    } else if (g_cfg.arrowScale > 20) {
        g_cfg.arrowScale = 20;
    }

    // Large enough for the arrow (19 px tall) plus its outline.
    g_winSize = 2 * (19 * g_cfg.arrowScale + 8);
}

void StartOverlay() {
    LoadSettings();
    g_shake = ShakeDetector{};
    g_visible = false;
    g_scale = 0;
    g_lastShake = -1e9;
    g_thread =
        CreateThread(nullptr, 0, OverlayThread, nullptr, 0, &g_threadId);
}

void StopOverlay() {
    if (!g_thread) {
        return;
    }
    PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, 3000);
    CloseHandle(g_thread);
    g_thread = nullptr;
    g_threadId = 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");
    StartOverlay();
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L">");
    StopOverlay();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    StopOverlay();
    StartOverlay();
}

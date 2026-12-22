// ==WindhawkMod==
// @id              tray-overflow-animation
// @name            Tray Overflow Animation
// @description     Adds a smooth fade and slide open animation to the Windows 10 system tray hidden-icons popup
// @version         1.0.0
// @author          1limix
// @github          https://github.com/1limix
// @include         explorer.exe
// @license         MIT
// @compilerOptions -lwinmm
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Tray Overflow Animation

Adds a smooth open animation to the Windows 10 system tray hidden-icons popup
(`NotifyIconOverflowWindow`), which otherwise opens instantly with no
transition.

## Features
- **Fade + Slide** (default), **Fade only**, or **Slide only** modes
- Smooth cubic ease-out easing
- Automatically slides from the correct taskbar edge (bottom, top, left, or right)
- DPI-aware slide distance
- Temporarily applies `WS_EX_LAYERED` only during the fade and restores the
  popup's original extended style once the animation finishes

## Compatibility
Designed for the classic Windows 10 `NotifyIconOverflowWindow` tray popup.
Windows 11 uses a XAML overflow flyout (`SystemTray.NotificationAreaOverflow`)
that already has its own transition.

## Settings
- **Animation style:** `Fade + Slide`, `Fade only`, or `Slide only`
- **Fade / animation duration (ms):** Default `240` (recommended `180`-`350`)
- **Slide distance (px):** Default `12` (scaled by window DPI)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- style: fade_slide
  $name: Animation style
  $options:
    - fade_slide: Fade + Slide
    - fade: Fade only
    - slide: Slide only
- durationMs: 240
  $name: Fade / animation duration (ms)
  $description: Recommended range is 180-350 ms.
- slideDistance: 12
  $name: Slide distance (px)
  $description: Distance the tray slides in (at 100% DPI scaling).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <mmsystem.h>
#include <cmath>
#include <cwchar>

namespace {

constexpr UINT_PTR kAnimTimerId = 0x57485452;  // "WHTR"

struct Settings {
    bool useFade = true;
    bool useSlide = true;
    int durationMs = 240;
    int slideDistance = 12;
};

struct AnimState {
    bool active = false;
    HWND hWnd = nullptr;
    LARGE_INTEGER startTime{};
    int durationMs = 240;
    bool useFade = true;
    bool useSlide = true;
    bool hadLayered = false;
    int startX = 0;
    int startY = 0;
    int targetX = 0;
    int targetY = 0;
};

Settings g_settings;
CRITICAL_SECTION g_cs;
bool g_csInitialized = false;
LARGE_INTEGER g_qpcFreq{};
AnimState g_anim;
bool g_timerPeriodActive = false;

thread_local int g_inOurCall = 0;

struct ScopedInOurCall {
    ScopedInOurCall() { g_inOurCall++; }
    ~ScopedInOurCall() { g_inOurCall--; }
};

using ShowWindow_t = BOOL(WINAPI*)(HWND hWnd, int nCmdShow);
using SetWindowPos_t = BOOL(WINAPI*)(HWND hWnd,
                                     HWND hWndInsertAfter,
                                     int X,
                                     int Y,
                                     int cx,
                                     int cy,
                                     UINT uFlags);
using GetDpiForWindow_t = UINT(WINAPI*)(HWND hWnd);

ShowWindow_t ShowWindow_Original = nullptr;
SetWindowPos_t SetWindowPos_Original = nullptr;
GetDpiForWindow_t GetDpiForWindow_Func = nullptr;

int ClampInt(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

double ClampDouble(double v, double lo, double hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void LoadSettings() {
    Settings s;

    PCWSTR style = Wh_GetStringSetting(L"style");
    if (wcscmp(style, L"fade") == 0) {
        s.useFade = true;
        s.useSlide = false;
    } else if (wcscmp(style, L"slide") == 0) {
        s.useFade = false;
        s.useSlide = true;
    } else {
        s.useFade = true;
        s.useSlide = true;
    }
    Wh_FreeStringSetting(style);

    s.durationMs = ClampInt(Wh_GetIntSetting(L"durationMs"), 50, 1000);
    s.slideDistance = ClampInt(Wh_GetIntSetting(L"slideDistance"), 0, 60);

    EnterCriticalSection(&g_cs);
    g_settings = s;
    LeaveCriticalSection(&g_cs);
}

bool IsTrayOverflowWindow(HWND hWnd) {
    if (!hWnd) {
        return false;
    }
    WCHAR className[64];
    int len = GetClassNameW(hWnd, className, ARRAYSIZE(className));
    return len > 0 && wcscmp(className, L"NotifyIconOverflowWindow") == 0;
}

void EndTimerPeriodLocked() {
    if (g_timerPeriodActive) {
        timeEndPeriod(1);
        g_timerPeriodActive = false;
    }
}

void GetSlideOffset(HWND hWnd,
                    int targetX,
                    int targetY,
                    int width,
                    int height,
                    int baseDistance,
                    int* outDx,
                    int* outDy) {
    *outDx = 0;
    *outDy = 0;
    if (baseDistance <= 0) {
        return;
    }

    UINT dpi = GetDpiForWindow_Func ? GetDpiForWindow_Func(hWnd) : 96;
    int dist = dpi > 0 ? MulDiv(baseDistance, (int)dpi, 96) : baseDistance;

    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT tbRect{};
    if (taskbar && GetWindowRect(taskbar, &tbRect)) {
        int tbW = tbRect.right - tbRect.left;
        int tbH = tbRect.bottom - tbRect.top;
        int centerX = targetX + width / 2;
        int centerY = targetY + height / 2;

        if (tbW >= tbH) {
            *outDy = (tbRect.top >= centerY) ? dist : -dist;
        } else {
            *outDx = (tbRect.left >= centerX) ? dist : -dist;
        }
        return;
    }

    *outDy = dist;
}

void CleanupWindow(HWND hWnd, const AnimState& snap, bool restorePos) {
    if (!hWnd || !IsWindow(hWnd)) {
        return;
    }

    if (restorePos && snap.useSlide) {
        ScopedInOurCall guard;
        SetWindowPos_Original(hWnd, nullptr, snap.targetX, snap.targetY, 0, 0,
                              SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }

    if (snap.useFade) {
        SetLayeredWindowAttributes(hWnd, 0, 255, LWA_ALPHA);
        if (!snap.hadLayered) {
            LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
            if (exStyle & WS_EX_LAYERED) {
                SetWindowLongPtrW(hWnd, GWL_EXSTYLE, exStyle & ~WS_EX_LAYERED);
            }
        }
    }
}

void StopAnimation(HWND hWnd, bool restorePos) {
    AnimState snap;
    bool hadActive = false;

    EnterCriticalSection(&g_cs);
    if (g_anim.active && (!hWnd || g_anim.hWnd == hWnd)) {
        snap = g_anim;
        g_anim.active = false;
        g_anim.hWnd = nullptr;
        EndTimerPeriodLocked();
        hadActive = true;
    }
    LeaveCriticalSection(&g_cs);

    if (hadActive) {
        if (snap.hWnd && IsWindow(snap.hWnd)) {
            KillTimer(snap.hWnd, kAnimTimerId);
        }
        CleanupWindow(snap.hWnd, snap, restorePos);
    }
}

VOID CALLBACK AnimTimerProc(HWND hWnd, UINT, UINT_PTR, DWORD) {
    AnimState snap;
    double elapsedMs = 0.0;

    EnterCriticalSection(&g_cs);
    if (!g_anim.active || g_anim.hWnd != hWnd) {
        KillTimer(hWnd, kAnimTimerId);
        EndTimerPeriodLocked();
        LeaveCriticalSection(&g_cs);
        return;
    }
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    elapsedMs = (double)(now.QuadPart - g_anim.startTime.QuadPart) * 1000.0 /
                (double)g_qpcFreq.QuadPart;
    snap = g_anim;
    LeaveCriticalSection(&g_cs);

    if (!IsWindow(hWnd) || !IsWindowVisible(hWnd)) {
        StopAnimation(hWnd, false);
        return;
    }

    double t = snap.durationMs > 0
                   ? ClampDouble(elapsedMs / (double)snap.durationMs, 0.0, 1.0)
                   : 1.0;
    // Cubic ease-out: quick responsive start, smooth gentle settle.
    double eased = 1.0 - std::pow(1.0 - t, 3.0);

    if (snap.useFade) {
        BYTE alpha = (BYTE)ClampInt((int)std::lround(eased * 255.0), 0, 255);
        SetLayeredWindowAttributes(hWnd, 0, alpha, LWA_ALPHA);
    }

    if (snap.useSlide) {
        int curX =
            snap.startX + (int)std::lround((snap.targetX - snap.startX) * eased);
        int curY =
            snap.startY + (int)std::lround((snap.targetY - snap.startY) * eased);
        ScopedInOurCall guard;
        SetWindowPos_Original(hWnd, nullptr, curX, curY, 0, 0,
                              SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }

    if (t >= 1.0) {
        StopAnimation(hWnd, true);
    }
}

void StartAnimation(HWND hWnd,
                    int targetX,
                    int targetY,
                    int width,
                    int height,
                    int* outStartX,
                    int* outStartY) {
    *outStartX = targetX;
    *outStartY = targetY;

    Settings s;
    EnterCriticalSection(&g_cs);
    s = g_settings;
    LeaveCriticalSection(&g_cs);

    if (!s.useFade && !s.useSlide) {
        return;
    }

    int dx = 0;
    int dy = 0;
    if (s.useSlide) {
        GetSlideOffset(hWnd, targetX, targetY, width, height, s.slideDistance,
                       &dx, &dy);
    }

    *outStartX = targetX + dx;
    *outStartY = targetY + dy;

    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    bool hadLayered = (exStyle & WS_EX_LAYERED) != 0;

    if (s.useFade) {
        if (!hadLayered) {
            SetWindowLongPtrW(hWnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
        }
        SetLayeredWindowAttributes(hWnd, 0, 0, LWA_ALPHA);
    }

    AnimState next;
    next.active = true;
    next.hWnd = hWnd;
    QueryPerformanceCounter(&next.startTime);
    next.durationMs = s.durationMs;
    next.useFade = s.useFade;
    next.useSlide = s.useSlide && (dx != 0 || dy != 0);
    next.hadLayered = hadLayered;
    next.startX = *outStartX;
    next.startY = *outStartY;
    next.targetX = targetX;
    next.targetY = targetY;

    EnterCriticalSection(&g_cs);
    if (!g_timerPeriodActive) {
        timeBeginPeriod(1);
        g_timerPeriodActive = true;
    }
    g_anim = next;
    LeaveCriticalSection(&g_cs);

    if (!SetTimer(hWnd, kAnimTimerId, 8, AnimTimerProc)) {
        StopAnimation(hWnd, true);
    }
}

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (g_inOurCall || !IsTrayOverflowWindow(hWnd)) {
        return ShowWindow_Original(hWnd, nCmdShow);
    }

    if (nCmdShow == SW_HIDE) {
        StopAnimation(hWnd, true);
        ScopedInOurCall guard;
        return ShowWindow_Original(hWnd, nCmdShow);
    }

    if (!IsWindowVisible(hWnd)) {
        RECT rc{};
        GetWindowRect(hWnd, &rc);
        int startX = rc.left;
        int startY = rc.top;
        StartAnimation(hWnd, rc.left, rc.top, rc.right - rc.left,
                       rc.bottom - rc.top, &startX, &startY);

        if (startX != rc.left || startY != rc.top) {
            ScopedInOurCall guard;
            SetWindowPos_Original(hWnd, nullptr, startX, startY, 0, 0,
                                  SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        }

        ScopedInOurCall guard;
        return ShowWindow_Original(hWnd, nCmdShow);
    }

    return ShowWindow_Original(hWnd, nCmdShow);
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    if (g_inOurCall || !IsTrayOverflowWindow(hWnd)) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    }

    if (uFlags & SWP_HIDEWINDOW) {
        StopAnimation(hWnd, true);
        ScopedInOurCall guard;
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    }

    if ((uFlags & SWP_SHOWWINDOW) && !IsWindowVisible(hWnd)) {
        RECT rc{};
        GetWindowRect(hWnd, &rc);
        int targetX = (uFlags & SWP_NOMOVE) ? rc.left : X;
        int targetY = (uFlags & SWP_NOMOVE) ? rc.top : Y;
        int width = (uFlags & SWP_NOSIZE) ? (rc.right - rc.left) : cx;
        int height = (uFlags & SWP_NOSIZE) ? (rc.bottom - rc.top) : cy;

        int startX = targetX;
        int startY = targetY;
        StartAnimation(hWnd, targetX, targetY, width, height, &startX, &startY);

        UINT newFlags = uFlags;
        if (startX != targetX || startY != targetY) {
            newFlags &= ~SWP_NOMOVE;
        }

        ScopedInOurCall guard;
        return SetWindowPos_Original(hWnd, hWndInsertAfter, startX, startY, cx,
                                     cy, newFlags);
    }

    // If Windows repositions the popup mid-animation, keep the final target in sync.
    if (!(uFlags & SWP_NOMOVE)) {
        EnterCriticalSection(&g_cs);
        if (g_anim.active && g_anim.hWnd == hWnd) {
            int dx = g_anim.startX - g_anim.targetX;
            int dy = g_anim.startY - g_anim.targetY;
            g_anim.targetX = X;
            g_anim.targetY = Y;
            g_anim.startX = X + dx;
            g_anim.startY = Y + dy;
        }
        LeaveCriticalSection(&g_cs);
    }

    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

}  // namespace

BOOL Wh_ModInit() {
    InitializeCriticalSection(&g_cs);
    g_csInitialized = true;
    QueryPerformanceFrequency(&g_qpcFreq);

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        GetDpiForWindow_Func = (GetDpiForWindow_t)GetProcAddress(
            user32, "GetDpiForWindow");
    }

    LoadSettings();

    if (!Wh_SetFunctionHook((void*)ShowWindow, (void*)ShowWindow_Hook,
                            (void**)&ShowWindow_Original)) {
        return FALSE;
    }

    if (!Wh_SetFunctionHook((void*)SetWindowPos, (void*)SetWindowPos_Hook,
                            (void**)&SetWindowPos_Original)) {
        return FALSE;
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    StopAnimation(nullptr, true);
    if (g_csInitialized) {
        DeleteCriticalSection(&g_cs);
        g_csInitialized = false;
    }
}

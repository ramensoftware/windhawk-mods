// ==WindhawkMod==
// @id              free-resize
// @name            Free Window Resize
// @description     Makes fixed-size windows freely resizable and lifts their minimum and maximum size limits.
// @version         1.1.1
// @author          aadfPT
// @github          https://github.com/aadfPT
// @homepage        https://github.com/aadfPT/windhawk-free-resize
// @license         MIT
// @include         *
// @exclude         explorer.exe
// @exclude         dwm.exe
// @exclude         csrss.exe
// @exclude         winlogon.exe
// @exclude         LogonUI.exe
// @exclude         TextInputHost.exe
// @exclude         ShellExperienceHost.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         SearchHost.exe
// @exclude         windhawk.exe
// @compilerOptions -lcomctl32 -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Free Window Resize

Lets you drag the edges of windows that normally cannot be resized, and removes the
minimum and maximum size an application imposes on its own windows, maximized size included.
It works for every program by default.

## Leave a program out
Open the mod's **Advanced** tab and add the program to its custom process exclusion list.
Core Windows shell processes are already excluded.

## What it does
- Adds the sizing border to top-level windows that have a title bar and no owner window
  (tool windows excluded), also when a window gets its title bar after creation, if the thread that
  owns the window is the one adding it.
- Keeps the sizing border when the program tries to remove it later.
- Lowers the program's minimum window size to a small, configurable floor (a smaller minimum
  set by the program is kept) and raises its maximum to the system limit.
- Lets a window with a title bar maximize normally when the program limits its maximized size.
- Takes the sizing border away again when the mod is turned off.
- Leaves fullscreen alone: a program that drops its title bar keeps a clean fullscreen window.

## Compared with other mods
- **Force thick frames** adds the same sizing border when a window or dialog box is created.
  This mod also lifts size limits, keeps the border through later style changes, handles windows
  already open and fullscreen, skips owned and tool windows, and removes the border when turned off.
- **Explorer No Minimum Window Size** covers File Explorer only, which this mod excludes.
- **MultiWM Companion** can remove minimum sizes for MultiWM users but adds no sizing border.

## Settings
- **Lift size limits**: ignore the minimum and maximum size the program asks for.
- **Minimum width / height**: how far a larger minimum size set by the program is lowered (in
  96 dpi pixels, scaled for the monitor). Windows' own smallest size applies if it is larger.
- **Include borderless windows**: also make large windows without a title bar resizable.
  They get a thin sizing border, borderless fullscreen windows included. Overlay-style windows
  (layered, click-through or never activated) are left alone.

## Limits
A window that gains the sizing border keeps its outer size, so its content area gets a few
pixels smaller.
Message boxes and dialog boxes opened without an owner window become resizable too, even
though their content does not follow the new size.
On Windows 7, 8 and 32-bit Windows, dialog boxes built from a dialog template only get the
sizing border if they were already open when the mod was turned on.
While a program has a menu or dialog box open, turning the mod off or changing **Include borderless windows**
may only take effect in that program once it is closed.
A program that is not responding can also delay turning the mod on or off in it.
Window tools such as AutoHotkey cannot remove the border from a window the mod manages: leave that
program out instead.
Programs that draw their own frame or enforce size inside their own code (not through
Windows) may still refuse some sizes.
The mod cannot tell its border from one a program adds later: it assumes the program wants it when
a maximize button is added at the same time. So turning the mod off can leave the border on a fixed
window that only gained a maximize button, or remove it from one made resizable without one.
Programs protected by anti-cheat may object to any injected code. Excluding them from this mod is
not enough: add them to Windhawk's **Process exclusion list** (Settings > Advanced settings > More
advanced settings), see
https://github.com/ramensoftware/windhawk/wiki/Troubleshooting#windhawk-isnt-compatible-with-a-specific-program
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- liftSizeLimits: true
  $name: Lift size limits
  $description: Ignore the minimum and maximum window size the program asks for.
- minimumWidth: 240
  $name: Minimum width
  $description: A larger minimum width set by the program is lowered to this, in 96 dpi pixels.
- minimumHeight: 160
  $name: Minimum height
  $description: A larger minimum height set by the program is lowered to this, in 96 dpi pixels.
- includeBorderless: false
  $name: Include borderless windows
  $description: Also make large windows without a title bar resizable.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <unordered_set>

constexpr wchar_t kTrackedPropertyName[] = L"FreeResize.Tracked";
constexpr int kMinBorderlessWidth = 200;
constexpr int kMinBorderlessHeight = 150;
constexpr LONG kMaxSizeTolerance = 32;
constexpr DWORD kOverlayExStyles = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE;
constexpr DWORD kUnloadPollMilliseconds = 100;
constexpr DWORD kPollsBeforeLoggingWait = 50;
constexpr UINT kFrameChangedFlags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                                    SWP_FRAMECHANGED | SWP_ASYNCWINDOWPOS;

enum class FrameOrigin : UINT_PTR {
    Untracked = 0,
    AddedByMod = 1,
    AlreadyPresent = 2,
};

struct Settings {
    std::atomic<bool> liftSizeLimits{true};
    std::atomic<bool> includeBorderless{false};
    std::atomic<int> minimumWidth{240};
    std::atomic<int> minimumHeight{160};
};

Settings g_settings;
ATOM g_trackedProperty = 0;
std::atomic<bool> g_unloading{false};
std::atomic<int> g_callsInProgress{0};
SRWLOCK g_trackedWindowsLock = SRWLOCK_INIT;
std::unordered_set<HWND> g_trackedWindows;

struct CallInProgress {
    CallInProgress() { g_callsInProgress++; }
    ~CallInProgress() { g_callsInProgress--; }
    CallInProgress(const CallInProgress&) = delete;
    CallInProgress& operator=(const CallInProgress&) = delete;
};

void WaitForCallsInProgress() {
    for (DWORD polls = 0; g_callsInProgress > 0; polls++) {
        if (polls == kPollsBeforeLoggingWait) {
            Wh_Log(L"Waiting for a menu, dialog or unresponsive window to finish");
        }
        Sleep(kUnloadPollMilliseconds);
    }
}

void LoadSettings() {
    g_settings.liftSizeLimits = Wh_GetIntSetting(L"liftSizeLimits") != 0;
    g_settings.includeBorderless = Wh_GetIntSetting(L"includeBorderless") != 0;
    g_settings.minimumWidth = Wh_GetIntSetting(L"minimumWidth");
    g_settings.minimumHeight = Wh_GetIntSetting(L"minimumHeight");
}

LPCWSTR TrackedPropertyKey() {
    return MAKEINTATOM(g_trackedProperty);
}

FrameOrigin FrameOriginOf(HWND window) {
    return static_cast<FrameOrigin>(reinterpret_cast<UINT_PTR>(GetPropW(window, TrackedPropertyKey())));
}

bool IsTracked(HWND window) {
    return FrameOriginOf(window) != FrameOrigin::Untracked;
}

void MarkTracked(HWND window, FrameOrigin origin) {
    SetPropW(window, TrackedPropertyKey(), reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(origin)));
}

void UnmarkTracked(HWND window) {
    RemovePropW(window, TrackedPropertyKey());
}

bool RememberTrackedWindow(HWND window) {
    bool remembered = true;
    AcquireSRWLockExclusive(&g_trackedWindowsLock);
    try {
        g_trackedWindows.insert(window);
    } catch (...) {
        remembered = false;
    }
    ReleaseSRWLockExclusive(&g_trackedWindowsLock);
    return remembered;
}

void ForgetTrackedWindow(HWND window) {
    AcquireSRWLockExclusive(&g_trackedWindowsLock);
    g_trackedWindows.erase(window);
    ReleaseSRWLockExclusive(&g_trackedWindowsLock);
}

std::unordered_set<HWND> TakeTrackedWindows() {
    std::unordered_set<HWND> windows;
    AcquireSRWLockExclusive(&g_trackedWindowsLock);
    windows.swap(g_trackedWindows);
    ReleaseSRWLockExclusive(&g_trackedWindowsLock);
    return windows;
}

bool HasCaption(DWORD style) {
    return (style & WS_CAPTION) == WS_CAPTION;
}

DWORD StyleAfterCreation(DWORD style) {
    return (style & (WS_POPUP | WS_CHILD)) ? style : style | WS_CAPTION;
}

bool IsTopLevelAppWindow(DWORD style, DWORD exStyle, HWND parent) {
    return !(style & WS_CHILD) && !parent && !(exStyle & WS_EX_TOOLWINDOW);
}

bool IsLargeBorderlessPopup(DWORD style, int width, int height) {
    return g_settings.includeBorderless && (style & WS_POPUP) && width >= kMinBorderlessWidth &&
           height >= kMinBorderlessHeight;
}

bool IsHiddenPlaceholder(DWORD style, int width, int height, POINT emptySize) {
    return !(style & WS_VISIBLE) && width >= 0 && width <= emptySize.x && height >= 0 &&
           height <= emptySize.y;
}

bool IsResizableCandidate(DWORD style, DWORD exStyle, HWND parent, int width, int height) {
    return IsTopLevelAppWindow(style, exStyle, parent) &&
           (HasCaption(style) ||
            (!(exStyle & kOverlayExStyles) && IsLargeBorderlessPopup(style, width, height)));
}

FrameOrigin FrameOriginForStyle(DWORD style) {
    return (style & WS_THICKFRAME) ? FrameOrigin::AlreadyPresent : FrameOrigin::AddedByMod;
}

template <typename Function>
Function FindUser32Function(const char* name) {
    return reinterpret_cast<Function>(
        reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"user32.dll"), name)));
}

UINT DpiOfWindow(HWND window) {
    static const auto getDpiForWindow =
        FindUser32Function<UINT(WINAPI*)(HWND)>("GetDpiForWindow");
    if (getDpiForWindow) {
        return getDpiForWindow(window);
    }
    HDC screen = GetDC(nullptr);
    if (!screen) {
        return USER_DEFAULT_SCREEN_DPI;
    }
    int dpi = GetDeviceCaps(screen, LOGPIXELSX);
    ReleaseDC(nullptr, screen);
    return dpi;
}

int SystemMetricForDpi(int index, UINT dpi) {
    static const auto getSystemMetricsForDpi =
        FindUser32Function<int(WINAPI*)(int, UINT)>("GetSystemMetricsForDpi");
    return getSystemMetricsForDpi ? getSystemMetricsForDpi(index, dpi) : GetSystemMetrics(index);
}

int ScaleToDpi(int value, UINT dpi) {
    return MulDiv(value, static_cast<int>(dpi), USER_DEFAULT_SCREEN_DPI);
}

POINT MaximumTrackSize() {
    return {GetSystemMetrics(SM_CXMAXTRACK), GetSystemMetrics(SM_CYMAXTRACK)};
}

int MinimumTrackLength(int configuredLength, UINT dpi, int systemMinimum, int systemMaximum) {
    int ceiling = std::max(systemMinimum, systemMaximum);
    return std::clamp(ScaleToDpi(std::clamp(configuredLength, 0, ceiling), dpi), systemMinimum,
                      ceiling);
}

POINT MinimumTrackSize(UINT dpi) {
    POINT maximum = MaximumTrackSize();
    return {MinimumTrackLength(g_settings.minimumWidth, dpi,
                               SystemMetricForDpi(SM_CXMINTRACK, dpi), maximum.x),
            MinimumTrackLength(g_settings.minimumHeight, dpi,
                               SystemMetricForDpi(SM_CYMINTRACK, dpi), maximum.y)};
}

POINT RaisedMaximumTrackSize(POINT programMaximum, POINT ceiling) {
    return {std::max(programMaximum.x, ceiling.x), std::max(programMaximum.y, ceiling.y)};
}

POINT LiftedMinimumTrackSize(POINT programMinimum, POINT floor) {
    return {std::min(programMinimum.x, floor.x), std::min(programMinimum.y, floor.y)};
}

void RestoreDefaultMaximum(LONG defaultSize, LONG defaultPosition, LONG tolerance, LONG& size,
                           LONG& position) {
    if (size < defaultSize - tolerance) {
        size = defaultSize;
        position = defaultPosition;
    }
}

LRESULT HandleGetMinMaxInfo(HWND window, WPARAM wParam, LPARAM lParam) {
    MINMAXINFO defaults{};
    if (lParam) {
        defaults = *reinterpret_cast<MINMAXINFO*>(lParam);
    }
    LRESULT result = DefSubclassProc(window, WM_GETMINMAXINFO, wParam, lParam);
    if (auto* info = reinterpret_cast<MINMAXINFO*>(lParam)) {
        UINT dpi = DpiOfWindow(window);
        info->ptMinTrackSize = LiftedMinimumTrackSize(info->ptMinTrackSize, MinimumTrackSize(dpi));
        info->ptMaxTrackSize = RaisedMaximumTrackSize(info->ptMaxTrackSize, MaximumTrackSize());
        if (HasCaption(static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE)))) {
            LONG tolerance = ScaleToDpi(kMaxSizeTolerance, dpi);
            RestoreDefaultMaximum(defaults.ptMaxSize.x, defaults.ptMaxPosition.x, tolerance,
                                  info->ptMaxSize.x, info->ptMaxPosition.x);
            RestoreDefaultMaximum(defaults.ptMaxSize.y, defaults.ptMaxPosition.y, tolerance,
                                  info->ptMaxSize.y, info->ptMaxPosition.y);
        }
    }
    return result;
}

LRESULT CALLBACK FreeResizeSubclassProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
                                        DWORD_PTR) {
    CallInProgress call;
    switch (message) {
        case WM_GETMINMAXINFO:
            if (g_settings.liftSizeLimits) {
                return HandleGetMinMaxInfo(window, wParam, lParam);
            }
            break;
        case WM_NCDESTROY:
            UnmarkTracked(window);
            ForgetTrackedWindow(window);
            break;
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

void RemoveThickFrame(HWND window) {
    LONG_PTR style = GetWindowLongPtrW(window, GWL_STYLE);
    SetWindowLongPtrW(window, GWL_STYLE, style & ~static_cast<LONG_PTR>(WS_THICKFRAME));
    SetWindowPos(window, nullptr, 0, 0, 0, 0, kFrameChangedFlags);
}

void Track(HWND window, FrameOrigin origin) {
    if (IsTracked(window)) {
        return;
    }
    MarkTracked(window, origin);
    if (RememberTrackedWindow(window) &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(window, FreeResizeSubclassProc, 0)) {
        return;
    }
    ForgetTrackedWindow(window);
    UnmarkTracked(window);
    if (origin == FrameOrigin::AddedByMod) {
        RemoveThickFrame(window);
    }
}

void Release(HWND window) {
    FrameOrigin origin = FrameOriginOf(window);
    UnmarkTracked(window);
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, FreeResizeSubclassProc);
    if (origin == FrameOrigin::AddedByMod) {
        RemoveThickFrame(window);
    }
}

bool BelongsToCurrentThread(HWND window) {
    return GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId();
}

SIZE WindowSize(HWND window) {
    RECT rect{};
    GetWindowRect(window, &rect);
    return {rect.right - rect.left, rect.bottom - rect.top};
}

bool IsExistingResizableCandidate(HWND window, DWORD style) {
    SIZE size = WindowSize(window);
    auto exStyle = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_EXSTYLE));
    return IsResizableCandidate(style, exStyle, GetWindow(window, GW_OWNER), size.cx, size.cy);
}

void TrackWindowGainingCaption(HWND window, DWORD requestedStyle) {
    if (HasCaption(requestedStyle) &&
        !HasCaption(static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE))) &&
        !g_unloading.load(std::memory_order_relaxed) &&
        BelongsToCurrentThread(window) && !IsTracked(window) &&
        IsExistingResizableCandidate(window, requestedStyle)) {
        Track(window, FrameOriginForStyle(requestedStyle));
    }
}

bool ShouldKeepThickFrame(DWORD requestedStyle, DWORD exStyle, SIZE size) {
    if (requestedStyle & WS_CHILD) {
        return false;
    }
    return HasCaption(requestedStyle) ||
           (!(exStyle & kOverlayExStyles) &&
            IsLargeBorderlessPopup(requestedStyle, size.cx, size.cy));
}

bool LeavesResizableState(DWORD currentStyle, DWORD requestedStyle) {
    bool dropsCaption = HasCaption(currentStyle) && !HasCaption(requestedStyle);
    bool becomesChild = (requestedStyle & WS_CHILD) && !(currentStyle & WS_CHILD);
    return dropsCaption || becomesChild;
}

void UpdateFrameOrigin(HWND window, DWORD currentStyle, DWORD requestedStyle) {
    if (!HasCaption(currentStyle) || !HasCaption(requestedStyle)) {
        return;
    }
    if (!(requestedStyle & WS_THICKFRAME)) {
        MarkTracked(window, FrameOrigin::AddedByMod);
    } else if ((requestedStyle & WS_MAXIMIZEBOX) && !(currentStyle & WS_MAXIMIZEBOX)) {
        MarkTracked(window, FrameOrigin::AlreadyPresent);
    }
}

template <typename StyleValue>
StyleValue StyleWithFreeResize(HWND window, int index, StyleValue value) {
    if (index != GWL_STYLE) {
        return value;
    }
    auto requestedStyle = static_cast<DWORD>(value);
    TrackWindowGainingCaption(window, requestedStyle);
    FrameOrigin origin = FrameOriginOf(window);
    if (origin == FrameOrigin::Untracked) {
        return value;
    }
    auto currentStyle = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE));
    UpdateFrameOrigin(window, currentStyle, requestedStyle);
    auto exStyle = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_EXSTYLE));
    if (ShouldKeepThickFrame(requestedStyle, exStyle, WindowSize(window))) {
        return value | WS_THICKFRAME;
    }
    if (FrameOriginOf(window) == FrameOrigin::AddedByMod &&
        LeavesResizableState(currentStyle, requestedStyle)) {
        return value & ~static_cast<StyleValue>(WS_THICKFRAME);
    }
    return value;
}

template <typename CreateWindowFn>
HWND CreateWindowWithFreeResize(DWORD exStyle, DWORD style, int width, int height, HWND parent,
                                CreateWindowFn create) {
    CallInProgress call;
    bool candidate = IsResizableCandidate(StyleAfterCreation(style), exStyle, parent, width,
                                          height) &&
                     !IsHiddenPlaceholder(style, width, height, {1, 1}) &&
                     !g_unloading.load(std::memory_order_relaxed);
    FrameOrigin origin = FrameOriginForStyle(style);
    HWND window = create(candidate ? style | WS_THICKFRAME : style);
    if (window && candidate) {
        Track(window, origin);
    }
    return window;
}

using NtUserCreateWindowEx_t = HWND(WINAPI*)(DWORD exStyle, void* className, void* versionedClass,
                                             void* windowName, DWORD style, int x, int y, int width,
                                             int height, HWND parent, HMENU menu,
                                             HINSTANCE instance, LPVOID param, void* flags,
                                             void* reserved1, void* reserved2, void* reserved3);
NtUserCreateWindowEx_t NtUserCreateWindowEx_Original;
HWND WINAPI NtUserCreateWindowEx_Hook(DWORD exStyle, void* className, void* versionedClass,
                                      void* windowName, DWORD style, int x, int y, int width,
                                      int height, HWND parent, HMENU menu, HINSTANCE instance,
                                      LPVOID param, void* flags, void* reserved1, void* reserved2,
                                      void* reserved3) {
    return CreateWindowWithFreeResize(exStyle, style, width, height, parent, [&](DWORD finalStyle) {
        return NtUserCreateWindowEx_Original(exStyle, className, versionedClass, windowName,
                                             finalStyle, x, y, width, height, parent, menu,
                                             instance, param, flags, reserved1, reserved2,
                                             reserved3);
    });
}

decltype(&CreateWindowExW) CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style,
                                 int x, int y, int width, int height, HWND parent, HMENU menu,
                                 HINSTANCE instance, LPVOID param) {
    return CreateWindowWithFreeResize(exStyle, style, width, height, parent, [&](DWORD finalStyle) {
        return CreateWindowExW_Original(exStyle, className, windowName, finalStyle, x, y, width,
                                        height, parent, menu, instance, param);
    });
}

decltype(&CreateWindowExA) CreateWindowExA_Original;
HWND WINAPI CreateWindowExA_Hook(DWORD exStyle, LPCSTR className, LPCSTR windowName, DWORD style,
                                 int x, int y, int width, int height, HWND parent, HMENU menu,
                                 HINSTANCE instance, LPVOID param) {
    return CreateWindowWithFreeResize(exStyle, style, width, height, parent, [&](DWORD finalStyle) {
        return CreateWindowExA_Original(exStyle, className, windowName, finalStyle, x, y, width,
                                        height, parent, menu, instance, param);
    });
}

decltype(&SetWindowLongW) SetWindowLongW_Original;
LONG WINAPI SetWindowLongW_Hook(HWND window, int index, LONG value) {
    CallInProgress call;
    return SetWindowLongW_Original(window, index, StyleWithFreeResize(window, index, value));
}

decltype(&SetWindowLongA) SetWindowLongA_Original;
LONG WINAPI SetWindowLongA_Hook(HWND window, int index, LONG value) {
    CallInProgress call;
    return SetWindowLongA_Original(window, index, StyleWithFreeResize(window, index, value));
}

#ifdef _WIN64
decltype(&SetWindowLongPtrW) SetWindowLongPtrW_Original;
LONG_PTR WINAPI SetWindowLongPtrW_Hook(HWND window, int index, LONG_PTR value) {
    CallInProgress call;
    return SetWindowLongPtrW_Original(window, index, StyleWithFreeResize(window, index, value));
}

decltype(&SetWindowLongPtrA) SetWindowLongPtrA_Original;
LONG_PTR WINAPI SetWindowLongPtrA_Hook(HWND window, int index, LONG_PTR value) {
    CallInProgress call;
    return SetWindowLongPtrA_Original(window, index, StyleWithFreeResize(window, index, value));
}
#endif

bool IsOwnedByCurrentProcess(HWND window) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    return processId == GetCurrentProcessId();
}

void AddMissingThickFrame(HWND window) {
    LONG_PTR style = GetWindowLongPtrW(window, GWL_STYLE);
    if ((style & WS_THICKFRAME) || !IsTracked(window) ||
        !IsExistingResizableCandidate(window, static_cast<DWORD>(style))) {
        return;
    }
    SetWindowLongPtrW(window, GWL_STYLE, style | WS_THICKFRAME);
    SetWindowPos(window, nullptr, 0, 0, 0, 0, kFrameChangedFlags);
}

BOOL CALLBACK AdoptExistingWindow(HWND window, LPARAM) {
    if (!IsOwnedByCurrentProcess(window) || IsTracked(window) || IsHungAppWindow(window)) {
        return TRUE;
    }
    LONG_PTR style = GetWindowLongPtrW(window, GWL_STYLE);
    SIZE size = WindowSize(window);
    UINT dpi = DpiOfWindow(window);
    POINT emptySize = {SystemMetricForDpi(SM_CXMINTRACK, dpi),
                       SystemMetricForDpi(SM_CYMINTRACK, dpi)};
    if (!IsHiddenPlaceholder(static_cast<DWORD>(style), size.cx, size.cy, emptySize) &&
        IsExistingResizableCandidate(window, static_cast<DWORD>(style))) {
        Track(window, FrameOriginForStyle(static_cast<DWORD>(style)));
        AddMissingThickFrame(window);
    }
    return TRUE;
}

void ReleaseTrackedWindows() {
    for (HWND window : TakeTrackedWindows()) {
        if (IsOwnedByCurrentProcess(window) && IsTracked(window)) {
            Release(window);
        }
    }
}

bool IsWow64StubPoppingSeventeenArguments(const BYTE* code) {
    return code[0] == 0xB8 && code[5] == 0xBA && code[10] == 0xFF && code[11] == 0xD2 &&
           code[12] == 0xC2 && code[13] == 0x44 && code[14] == 0x00;
}

NtUserCreateWindowEx_t FindNtUserCreateWindowEx() {
    HMODULE win32u = GetModuleHandleW(L"win32u.dll");
    auto function = win32u ? reinterpret_cast<NtUserCreateWindowEx_t>(
                                 GetProcAddress(win32u, "NtUserCreateWindowEx"))
                           : nullptr;
#ifndef _WIN64
    if (function && !IsWow64StubPoppingSeventeenArguments(reinterpret_cast<const BYTE*>(function))) {
        return nullptr;
    }
#endif
    return function;
}

bool HookWindowCreation() {
    if (NtUserCreateWindowEx_t function = FindNtUserCreateWindowEx()) {
        return WindhawkUtils::SetFunctionHook(function, NtUserCreateWindowEx_Hook,
                                              &NtUserCreateWindowEx_Original);
    }
    return WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                          &CreateWindowExW_Original) &&
           WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_Hook,
                                          &CreateWindowExA_Original);
}

bool InstallHooks() {
    bool installed =
        HookWindowCreation() &&
        WindhawkUtils::SetFunctionHook(SetWindowLongW, SetWindowLongW_Hook,
                                       &SetWindowLongW_Original) &&
        WindhawkUtils::SetFunctionHook(SetWindowLongA, SetWindowLongA_Hook,
                                       &SetWindowLongA_Original);
#ifdef _WIN64
    installed = installed &&
                WindhawkUtils::SetFunctionHook(SetWindowLongPtrW, SetWindowLongPtrW_Hook,
                                               &SetWindowLongPtrW_Original) &&
                WindhawkUtils::SetFunctionHook(SetWindowLongPtrA, SetWindowLongPtrA_Hook,
                                               &SetWindowLongPtrA_Original);
#endif
    return installed;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_trackedProperty = GlobalAddAtomW(kTrackedPropertyName);
    if (!g_trackedProperty) {
        Wh_Log(L"GlobalAddAtomW failed: %u", GetLastError());
        return FALSE;
    }
    if (!InstallHooks()) {
        Wh_Log(L"Failed to hook window functions");
        GlobalDeleteAtom(g_trackedProperty);
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    EnumWindows(AdoptExistingWindow, 0);
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    ReleaseTrackedWindows();
}

void Wh_ModUninit() {
    g_unloading = true;
    WaitForCallsInProgress();
    ReleaseTrackedWindows();
    WaitForCallsInProgress();
    GlobalDeleteAtom(g_trackedProperty);
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    bool includedBorderless = g_settings.includeBorderless;
    LoadSettings();
    *bReload = g_settings.includeBorderless != includedBorderless;
    return TRUE;
}

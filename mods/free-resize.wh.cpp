// ==WindhawkMod==
// @id              free-resize
// @name            Free Window Resize
// @description     Makes fixed-size windows freely resizable and lifts their minimum and maximum size limits.
// @version         1.0.4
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
// @compilerOptions -lcomctl32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Free Window Resize

Lets you drag the edges of windows that normally cannot be resized, and removes the
minimum and maximum size an application imposes on its own windows, maximized size included.
It works for every program by default.

## Leave a program out
Open the mod's **Settings** and add the program's `.exe` name (for example `game.exe`)
to **Excluded programs**. Saving applies it immediately. Core Windows shell processes
are already excluded.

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
Dialog boxes built from a dialog template only get the sizing border if they were already open
when the mod was turned on.
While a program has a menu or dialog box open, turning the mod off or changing its settings
may only take effect in that program once it is closed.
Programs that draw their own frame or enforce size inside their own code (not through
Windows) may still refuse some sizes.
A program that makes its own window resizable after creation without also adding a maximize button
cannot be told apart from the mod's border, so turning the mod off makes that window fixed again.
Programs protected by anti-cheat may object to any injected mod: add them to **Excluded programs**.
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
- excludedProcesses: [""]
  $name: Excluded programs
  $description: Executable names the mod must leave alone, such as game.exe.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>

constexpr wchar_t kTrackedPropertyName[] = L"FreeResize.Tracked";
constexpr wchar_t kExcludedProcessSetting[] = L"excludedProcesses[%d]";
constexpr int kMinBorderlessWidth = 200;
constexpr int kMinBorderlessHeight = 150;
constexpr int kMaxConsecutiveBlankExclusions = 3;
constexpr LONG kMaxSizeTolerance = 32;
constexpr DWORD kOverlayExStyles = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE;
constexpr DWORD kUnloadPollMilliseconds = 100;
constexpr UINT kFrameChangedFlags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                                    SWP_FRAMECHANGED | SWP_ASYNCWINDOWPOS;

enum class FrameOrigin : UINT_PTR {
    Untracked = 0,
    AddedByMod = 1,
    AlreadyPresent = 2,
    Unsupported = 3,
};

struct Settings {
    bool liftSizeLimits = true;
    bool includeBorderless = false;
    int minimumWidth = 240;
    int minimumHeight = 160;
};

Settings g_settings;
ATOM g_trackedProperty = 0;
std::atomic<bool> g_unloading{false};
std::atomic<int> g_callsInProgress{0};

struct CallInProgress {
    CallInProgress() { g_callsInProgress++; }
    ~CallInProgress() { g_callsInProgress--; }
    CallInProgress(const CallInProgress&) = delete;
    CallInProgress& operator=(const CallInProgress&) = delete;
};

void WaitForCallsInProgress() {
    while (g_callsInProgress > 0) {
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

bool IsResizableCandidate(DWORD style, DWORD exStyle, HWND parent, int width, int height) {
    return IsTopLevelAppWindow(style, exStyle, parent) &&
           (HasCaption(style) ||
            (!(exStyle & kOverlayExStyles) && IsLargeBorderlessPopup(style, width, height)));
}

FrameOrigin FrameOriginForStyle(DWORD style) {
    return (style & WS_THICKFRAME) ? FrameOrigin::AlreadyPresent : FrameOrigin::AddedByMod;
}

int ScaleToDpi(int value, UINT dpi) {
    return MulDiv(value, static_cast<int>(dpi), USER_DEFAULT_SCREEN_DPI);
}

POINT MaximumTrackSize() {
    return {GetSystemMetrics(SM_CXMAXTRACK), GetSystemMetrics(SM_CYMAXTRACK)};
}

int MinimumTrackLength(int configuredLength, UINT dpi, int systemMinimum, int systemMaximum) {
    return std::clamp(ScaleToDpi(configuredLength, dpi), systemMinimum,
                      std::max(systemMinimum, systemMaximum));
}

POINT MinimumTrackSize(UINT dpi) {
    POINT maximum = MaximumTrackSize();
    return {MinimumTrackLength(g_settings.minimumWidth, dpi,
                               GetSystemMetricsForDpi(SM_CXMINTRACK, dpi), maximum.x),
            MinimumTrackLength(g_settings.minimumHeight, dpi,
                               GetSystemMetricsForDpi(SM_CYMINTRACK, dpi), maximum.y)};
}

POINT LiftedMinimumTrackSize(POINT programMinimum, POINT floor) {
    return {std::min(programMinimum.x, floor.x), std::min(programMinimum.y, floor.y)};
}

void RestoreDefaultMaximum(LONG defaultSize, LONG defaultPosition, LONG& size, LONG& position) {
    if (size < defaultSize - kMaxSizeTolerance) {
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
        info->ptMinTrackSize = LiftedMinimumTrackSize(info->ptMinTrackSize,
                                                      MinimumTrackSize(GetDpiForWindow(window)));
        info->ptMaxTrackSize = MaximumTrackSize();
        if (HasCaption(static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE)))) {
            RestoreDefaultMaximum(defaults.ptMaxSize.x, defaults.ptMaxPosition.x, info->ptMaxSize.x,
                                  info->ptMaxPosition.x);
            RestoreDefaultMaximum(defaults.ptMaxSize.y, defaults.ptMaxPosition.y, info->ptMaxSize.y,
                                  info->ptMaxPosition.y);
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
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(window, FreeResizeSubclassProc, 0)) {
        MarkTracked(window, FrameOrigin::Unsupported);
        if (origin == FrameOrigin::AddedByMod) {
            RemoveThickFrame(window);
        }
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
    if (HasCaption(requestedStyle) && !g_unloading.load(std::memory_order_relaxed) &&
        BelongsToCurrentThread(window) && !IsTracked(window) &&
        IsExistingResizableCandidate(window, requestedStyle)) {
        Track(window, FrameOriginForStyle(requestedStyle));
    }
}

bool ShouldKeepThickFrame(DWORD currentStyle, DWORD requestedStyle) {
    if (requestedStyle & WS_CHILD) {
        return false;
    }
    return HasCaption(requestedStyle) ||
           (g_settings.includeBorderless && !HasCaption(currentStyle));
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
    if (origin == FrameOrigin::Untracked || origin == FrameOrigin::Unsupported) {
        return value;
    }
    auto currentStyle = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE));
    UpdateFrameOrigin(window, currentStyle, requestedStyle);
    if (ShouldKeepThickFrame(currentStyle, requestedStyle)) {
        return value | WS_THICKFRAME;
    }
    if (FrameOriginOf(window) == FrameOrigin::AddedByMod &&
        LeavesResizableState(currentStyle, requestedStyle)) {
        return value & ~static_cast<StyleValue>(WS_THICKFRAME);
    }
    return value;
}

template <typename CreateWindowFn, typename Name>
HWND CreateWindowWithFreeResize(CreateWindowFn original, DWORD exStyle, Name className,
                                Name windowName, DWORD style, int x, int y, int width, int height,
                                HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    CallInProgress call;
    bool candidate = IsResizableCandidate(StyleAfterCreation(style), exStyle, parent, width,
                                          height) &&
                     !g_unloading.load(std::memory_order_relaxed);
    FrameOrigin origin = FrameOriginForStyle(style);
    if (candidate) {
        style |= WS_THICKFRAME;
    }
    HWND window = original(exStyle, className, windowName, style, x, y, width, height, parent, menu,
                           instance, param);
    if (window && candidate) {
        Track(window, origin);
    }
    return window;
}

decltype(&CreateWindowExW) CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style,
                                 int x, int y, int width, int height, HWND parent, HMENU menu,
                                 HINSTANCE instance, LPVOID param) {
    return CreateWindowWithFreeResize(CreateWindowExW_Original, exStyle, className, windowName,
                                      style, x, y, width, height, parent, menu, instance, param);
}

decltype(&CreateWindowExA) CreateWindowExA_Original;
HWND WINAPI CreateWindowExA_Hook(DWORD exStyle, LPCSTR className, LPCSTR windowName, DWORD style,
                                 int x, int y, int width, int height, HWND parent, HMENU menu,
                                 HINSTANCE instance, LPVOID param) {
    return CreateWindowWithFreeResize(CreateWindowExA_Original, exStyle, className, windowName,
                                      style, x, y, width, height, parent, menu, instance, param);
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
    if ((style & WS_THICKFRAME) || FrameOriginOf(window) == FrameOrigin::Unsupported ||
        !IsExistingResizableCandidate(window, static_cast<DWORD>(style))) {
        return;
    }
    SetWindowLongPtrW(window, GWL_STYLE, style | WS_THICKFRAME);
    SetWindowPos(window, nullptr, 0, 0, 0, 0, kFrameChangedFlags);
}

BOOL CALLBACK AdoptExistingWindow(HWND window, LPARAM) {
    if (!IsOwnedByCurrentProcess(window) || IsTracked(window)) {
        return TRUE;
    }
    LONG_PTR style = GetWindowLongPtrW(window, GWL_STYLE);
    if (IsExistingResizableCandidate(window, static_cast<DWORD>(style))) {
        Track(window, FrameOriginForStyle(static_cast<DWORD>(style)));
        AddMissingThickFrame(window);
    }
    return TRUE;
}

BOOL CALLBACK ReleaseTrackedWindow(HWND window, LPARAM) {
    if (IsOwnedByCurrentProcess(window) && IsTracked(window)) {
        Release(window);
    }
    return TRUE;
}

HWND MessageOnlyRoot() {
    HWND messageWindow = FindWindowExW(HWND_MESSAGE, nullptr, nullptr, nullptr);
    return messageWindow ? GetAncestor(messageWindow, GA_PARENT) : nullptr;
}

void ReleaseTrackedWindows() {
    EnumChildWindows(GetDesktopWindow(), ReleaseTrackedWindow, 0);
    if (HWND messageRoot = MessageOnlyRoot()) {
        EnumChildWindows(messageRoot, ReleaseTrackedWindow, 0);
    }
}

PCWSTR FileNameFromPath(PCWSTR path) {
    PCWSTR lastSeparator = wcsrchr(path, L'\\');
    return lastSeparator ? lastSeparator + 1 : path;
}

bool IsProcessNameExcluded(PCWSTR processName) {
    int consecutiveBlankEntries = 0;
    for (int index = 0; consecutiveBlankEntries < kMaxConsecutiveBlankExclusions; index++) {
        auto entry = WindhawkUtils::StringSetting::make(kExcludedProcessSetting, index);
        PCWSTR excludedName = entry.get();
        if (!excludedName || !*excludedName) {
            consecutiveBlankEntries++;
            continue;
        }
        consecutiveBlankEntries = 0;
        if (_wcsicmp(excludedName, processName) == 0) {
            return true;
        }
    }
    return false;
}

bool IsCurrentProcessExcluded() {
    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (length == 0 || length >= ARRAYSIZE(path)) {
        return false;
    }
    return IsProcessNameExcluded(FileNameFromPath(path));
}

bool InstallHooks() {
    bool installed =
        WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                       &CreateWindowExW_Original) &&
        WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_Hook,
                                       &CreateWindowExA_Original) &&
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
    if (IsCurrentProcessExcluded()) {
        return FALSE;
    }
    LoadSettings();
    if (!InstallHooks()) {
        Wh_Log(L"Failed to hook window functions");
        return FALSE;
    }
    g_trackedProperty = GlobalAddAtomW(kTrackedPropertyName);
    if (!g_trackedProperty) {
        Wh_Log(L"GlobalAddAtomW failed: %u", GetLastError());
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
    *bReload = TRUE;
    return TRUE;
}

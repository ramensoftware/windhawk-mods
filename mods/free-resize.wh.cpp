// ==WindhawkMod==
// @id              free-resize
// @name            Free Window Resize
// @description     Makes fixed-size windows freely resizable and lifts their minimum and maximum size limits.
// @version         1.0.0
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
minimum and maximum size an application imposes on its own windows.
It works for every program by default.

## Leave a program out
Open the mod's **Settings** and add the program's `.exe` name (for example `game.exe`)
to **Excluded programs**. Saving applies it immediately. Core Windows shell processes
are already excluded.

## What it does
- Adds the sizing border to top-level windows that lack it.
- Keeps the sizing border when the program tries to remove it later.
- Replaces the program's minimum and maximum window size with the system limits.

## Settings
- **Lift size limits**: ignore the minimum and maximum size the program asks for.
- **Include borderless windows**: also make large windows without a title bar resizable.
  They get a thin sizing border.

## Limits
Programs that draw their own frame or enforce size inside their own code (not through
Windows) may still refuse some sizes.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- liftSizeLimits: true
  $name: Lift size limits
  $description: Ignore the minimum and maximum window size the program asks for.
- includeBorderless: false
  $name: Include borderless windows
  $description: Also make large windows without a title bar resizable.
- excludedProcesses: [""]
  $name: Excluded programs
  $description: Executable names the mod must leave alone, such as game.exe.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <atomic>

constexpr wchar_t kTrackedPropertyName[] = L"FreeResize.Tracked";
constexpr wchar_t kExcludedProcessSetting[] = L"excludedProcesses[%d]";
constexpr int kMinBorderlessWidth = 200;
constexpr int kMinBorderlessHeight = 150;
constexpr UINT kFrameChangedFlags =
    SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED |
    SWP_ASYNCWINDOWPOS;

struct Settings {
    bool liftSizeLimits = true;
    bool includeBorderless = false;
};

Settings g_settings;
ATOM g_trackedProperty = 0;
std::atomic<bool> g_unloading{false};

void LoadSettings() {
    g_settings.liftSizeLimits = Wh_GetIntSetting(L"liftSizeLimits") != 0;
    g_settings.includeBorderless = Wh_GetIntSetting(L"includeBorderless") != 0;
}

LPCWSTR TrackedPropertyKey() {
    return MAKEINTATOM(g_trackedProperty);
}

bool IsTracked(HWND window) {
    return GetPropW(window, TrackedPropertyKey()) != nullptr;
}

void MarkTracked(HWND window) {
    SetPropW(window, TrackedPropertyKey(), reinterpret_cast<HANDLE>(TRUE));
}

void UnmarkTracked(HWND window) {
    RemovePropW(window, TrackedPropertyKey());
}

bool IsTopLevelAppWindow(DWORD style, DWORD exStyle, HWND parent) {
    return !(style & WS_CHILD) && !parent && !(exStyle & WS_EX_TOOLWINDOW);
}

bool HasCaption(DWORD style) {
    return (style & WS_CAPTION) == WS_CAPTION;
}

bool IsLargeBorderlessPopup(DWORD style, int width, int height) {
    return g_settings.includeBorderless && (style & WS_POPUP) && width >= kMinBorderlessWidth &&
           height >= kMinBorderlessHeight;
}

bool IsResizableCandidate(DWORD style, DWORD exStyle, HWND parent, int width, int height) {
    return IsTopLevelAppWindow(style, exStyle, parent) &&
           (HasCaption(style) || IsLargeBorderlessPopup(style, width, height));
}

void LiftTrackSizeLimits(MINMAXINFO* info) {
    info->ptMinTrackSize = {GetSystemMetrics(SM_CXMINTRACK), GetSystemMetrics(SM_CYMINTRACK)};
    info->ptMaxTrackSize = {GetSystemMetrics(SM_CXMAXTRACK), GetSystemMetrics(SM_CYMAXTRACK)};
}

LRESULT HandleGetMinMaxInfo(HWND window, WPARAM wParam, LPARAM lParam) {
    LRESULT result = DefSubclassProc(window, WM_GETMINMAXINFO, wParam, lParam);
    if (auto* info = reinterpret_cast<MINMAXINFO*>(lParam)) {
        LiftTrackSizeLimits(info);
    }
    return result;
}

LRESULT CALLBACK FreeResizeSubclassProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
                                        DWORD_PTR) {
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

void Track(HWND window) {
    MarkTracked(window);
    WindhawkUtils::SetWindowSubclassFromAnyThread(window, FreeResizeSubclassProc, 0);
}

void Release(HWND window) {
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, FreeResizeSubclassProc);
    UnmarkTracked(window);
}

bool IsLeavingCaptionedMode(HWND window, DWORD newStyle) {
    auto currentStyle = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE));
    return HasCaption(currentStyle) && !HasCaption(newStyle);
}

template <typename StyleValue>
StyleValue KeepThickFrameIfTracked(HWND window, int index, StyleValue value) {
    if (index == GWL_STYLE && IsTracked(window) &&
        !IsLeavingCaptionedMode(window, static_cast<DWORD>(value))) {
        value |= WS_THICKFRAME;
    }
    return value;
}

decltype(&CreateWindowExW) CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style,
                                 int x, int y, int width, int height, HWND parent, HMENU menu,
                                 HINSTANCE instance, LPVOID param) {
    bool candidate = IsResizableCandidate(style, exStyle, parent, width, height) &&
                     !g_unloading.load(std::memory_order_relaxed);
    if (candidate) {
        style |= WS_THICKFRAME;
    }
    HWND window = CreateWindowExW_Original(exStyle, className, windowName, style, x, y, width,
                                           height, parent, menu, instance, param);
    if (window && candidate) {
        Track(window);
    }
    return window;
}

decltype(&SetWindowLongW) SetWindowLongW_Original;
LONG WINAPI SetWindowLongW_Hook(HWND window, int index, LONG value) {
    return SetWindowLongW_Original(window, index, KeepThickFrameIfTracked(window, index, value));
}

#ifdef _WIN64
decltype(&SetWindowLongPtrW) SetWindowLongPtrW_Original;
LONG_PTR WINAPI SetWindowLongPtrW_Hook(HWND window, int index, LONG_PTR value) {
    return SetWindowLongPtrW_Original(window, index, KeepThickFrameIfTracked(window, index, value));
}
#endif

bool IsOwnedByCurrentProcess(HWND window) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    return processId == GetCurrentProcessId();
}

SIZE WindowSize(HWND window) {
    RECT rect{};
    GetWindowRect(window, &rect);
    return {rect.right - rect.left, rect.bottom - rect.top};
}

bool IsExistingResizableCandidate(HWND window, LONG_PTR style) {
    SIZE size = WindowSize(window);
    auto exStyle = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_EXSTYLE));
    return IsResizableCandidate(static_cast<DWORD>(style), exStyle, GetParent(window), size.cx,
                                size.cy);
}

void ApplyThickFrame(HWND window, LONG_PTR style) {
    SetWindowLongPtrW(window, GWL_STYLE, style | WS_THICKFRAME);
    SetWindowPos(window, nullptr, 0, 0, 0, 0, kFrameChangedFlags);
}

BOOL CALLBACK AdoptExistingWindow(HWND window, LPARAM) {
    if (!IsOwnedByCurrentProcess(window) || IsTracked(window)) {
        return TRUE;
    }
    LONG_PTR style = GetWindowLongPtrW(window, GWL_STYLE);
    if (IsExistingResizableCandidate(window, style)) {
        Track(window);
        ApplyThickFrame(window, style);
    }
    return TRUE;
}

BOOL CALLBACK ReleaseTrackedWindow(HWND window, LPARAM) {
    if (IsOwnedByCurrentProcess(window) && IsTracked(window)) {
        Release(window);
    }
    return TRUE;
}

PCWSTR FileNameFromPath(PCWSTR path) {
    PCWSTR lastSeparator = wcsrchr(path, L'\\');
    return lastSeparator ? lastSeparator + 1 : path;
}

bool IsProcessNameExcluded(PCWSTR processName) {
    for (int index = 0;; index++) {
        auto entry = WindhawkUtils::StringSetting::make(kExcludedProcessSetting, index);
        if (!entry.get() || !*entry.get()) {
            return false;
        }
        if (_wcsicmp(entry, processName) == 0) {
            return true;
        }
    }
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
        WindhawkUtils::SetFunctionHook(SetWindowLongW, SetWindowLongW_Hook,
                                       &SetWindowLongW_Original);
#ifdef _WIN64
    installed = installed && WindhawkUtils::SetFunctionHook(SetWindowLongPtrW,
                                                            SetWindowLongPtrW_Hook,
                                                            &SetWindowLongPtrW_Original);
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
    EnumWindows(ReleaseTrackedWindow, 0);
}

void Wh_ModUninit() {
    EnumWindows(ReleaseTrackedWindow, 0);
    GlobalDeleteAtom(g_trackedProperty);
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = TRUE;
    return TRUE;
}

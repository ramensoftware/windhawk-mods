// ==WindhawkMod==
// @id              win10-volume-osd-position-v2
// @name            Windows 10 Volume OSD Position
// @description     Customize the position and target monitor of the native Windows 10 volume and media OSD.
// @version         0.4
// @author          Jerry
// @github          https://github.com/Jerry0SS
// @license         MIT
// @include         explorer.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows 10 Volume OSD Position

Customize where the Windows 10 volume control panel appears on your screen.

- Choose between five positions: Top Left, Top Right, Bottom Left, Bottom Right, or Center.
- Adjust horizontal and vertical offsets.
- Display the panel on the primary monitor or the monitor containing the mouse cursor.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- position: bottomLeft
  $name: Position
  $description: Choose where the volume control panel appears.
  $options:
  - topLeft: Top Left
  - topRight: Top Right
  - bottomLeft: Bottom Left
  - bottomRight: Bottom Right
  - center: Center

- horizontalOffset: 20
  $name: Horizontal offset (px)
  $description: Distance from the selected left or right edge. For Center, positive values move the panel right.

- verticalOffset: 60
  $name: Vertical offset (px)
  $description: Distance from the selected top or bottom edge of the usable screen area (excluding the taskbar). For Center, positive values move the panel down.

- monitor: primary
  $name: Target monitor
  $description: Choose which monitor displays the volume control panel.
  $options:
  - primary: Primary display
  - cursor: Follow mouse cursor

- debugLog: false
  $name: Debug logging
  $description: Enable diagnostic logging for troubleshooting.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_utils.h>

struct Settings {
    int position;
    int horizontalOffset;
    int verticalOffset;
    int monitor;
    bool debugLog;
};

Settings g_settings = {};

SRWLOCK g_settingsLock = SRWLOCK_INIT;
SRWLOCK g_windowLock = SRWLOCK_INIT;

HWND g_osdWindow = nullptr;
POINT g_originalPosition = {};
bool g_hasOriginalPosition = false;

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original = nullptr;

using MoveWindow_t = decltype(&MoveWindow);
MoveWindow_t MoveWindow_Original = nullptr;

using InternalGetWindowText_t =
    int (WINAPI*)(HWND, LPWSTR, int);

InternalGetWindowText_t g_internalGetWindowText = nullptr;

thread_local bool g_insideHook = false;

// --------------------------------------------------
// Settings
// --------------------------------------------------

Settings GetSettings() {
    AcquireSRWLockShared(&g_settingsLock);

    Settings settings = g_settings;

    ReleaseSRWLockShared(&g_settingsLock);

    return settings;
}

void LoadSettings() {
    Settings settings = {};

    settings.position = 2;

    PCWSTR position = Wh_GetStringSetting(L"position");

    if (position) {
        if (wcscmp(position, L"topLeft") == 0)
            settings.position = 0;
        else if (wcscmp(position, L"topRight") == 0)
            settings.position = 1;
        else if (wcscmp(position, L"bottomLeft") == 0)
            settings.position = 2;
        else if (wcscmp(position, L"bottomRight") == 0)
            settings.position = 3;
        else if (wcscmp(position, L"center") == 0)
            settings.position = 4;

        Wh_FreeStringSetting(position);
    }

    settings.horizontalOffset =
        Wh_GetIntSetting(L"horizontalOffset");

    settings.verticalOffset =
        Wh_GetIntSetting(L"verticalOffset");

    PCWSTR monitor = Wh_GetStringSetting(L"monitor");

    settings.monitor =
        monitor && wcscmp(monitor, L"cursor") == 0 ? 1 : 0;

    if (monitor)
        Wh_FreeStringSetting(monitor);

    settings.debugLog =
        Wh_GetIntSetting(L"debugLog") != 0;

    AcquireSRWLockExclusive(&g_settingsLock);

    g_settings = settings;

    ReleaseSRWLockExclusive(&g_settingsLock);
}

// --------------------------------------------------
// Window identification
// --------------------------------------------------

bool HasClass(HWND hwnd, const wchar_t* className) {
    wchar_t buffer[128] = {};

    if (!GetClassNameW(hwnd, buffer, ARRAYSIZE(buffer)))
        return false;

    return lstrcmpW(buffer, className) == 0;
}

bool IsOsdWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd))
        return false;

    DWORD processId = 0;

    if (!GetWindowThreadProcessId(hwnd, &processId))
        return false;

    if (processId != GetCurrentProcessId())
        return false;

    if (GetAncestor(hwnd, GA_ROOT) != hwnd)
        return false;

    if (GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CHILD)
        return false;

    if (!HasClass(hwnd, L"NativeHWNDHost"))
        return false;

    WCHAR title[2] = {};

    int titleLength = 0;

    if (g_internalGetWindowText) {
        titleLength = g_internalGetWindowText(
            hwnd, title, ARRAYSIZE(title));
    } else {
        titleLength = GetWindowTextW(
            hwnd, title, ARRAYSIZE(title));
    }

    if (titleLength != 0)
        return false;

    HWND child = FindWindowExW(
        hwnd,
        nullptr,
        L"DirectUIHWND",
        nullptr);

    return child != nullptr;
}

// --------------------------------------------------
// Original position
// --------------------------------------------------

void RememberOsdWindow(
    HWND hwnd,
    bool hasRequestedPosition = false,
    int requestedX = 0,
    int requestedY = 0) {

    AcquireSRWLockExclusive(&g_windowLock);

    if (g_osdWindow != hwnd) {
        g_osdWindow = hwnd;
        g_hasOriginalPosition = false;
    }

    // Update the original position whenever Windows
    // explicitly requests a new location.
    if (hasRequestedPosition) {
        g_originalPosition.x = requestedX;
        g_originalPosition.y = requestedY;
        g_hasOriginalPosition = true;
    }
    // Otherwise, capture the current position only once.
    else if (!g_hasOriginalPosition) {
        RECT rect = {};

        if (GetWindowRect(hwnd, &rect)) {
            g_originalPosition.x = rect.left;
            g_originalPosition.y = rect.top;
            g_hasOriginalPosition = true;
        }
    }

    ReleaseSRWLockExclusive(&g_windowLock);
}

// --------------------------------------------------
// Monitor selection
// --------------------------------------------------

HMONITOR GetTargetMonitor(const Settings& settings) {
    if (settings.monitor == 1) {
        POINT cursor = {};

        if (GetCursorPos(&cursor)) {
            return MonitorFromPoint(
                cursor,
                MONITOR_DEFAULTTONEAREST);
        }
    }

    POINT point = {0, 0};

    return MonitorFromPoint(
        point,
        MONITOR_DEFAULTTOPRIMARY);
}

int ClampCoordinate(
    int value,
    int minimum,
    int maximum) {

    if (maximum < minimum)
        maximum = minimum;

    if (value < minimum)
        return minimum;

    if (value > maximum)
        return maximum;

    return value;
}

// --------------------------------------------------
// Position calculation
// --------------------------------------------------

bool CalculatePosition(
    HWND hwnd,
    int width,
    int height,
    int* x,
    int* y) {

    if (!IsOsdWindow(hwnd))
        return false;

    if (width <= 0 || height <= 0)
        return false;

    Settings settings = GetSettings();

    HMONITOR monitor = GetTargetMonitor(settings);

    MONITORINFO info = {};
    info.cbSize = sizeof(info);

    if (!GetMonitorInfoW(monitor, &info))
        return false;

    RECT area = info.rcWork;

    int left = area.left;
    int top = area.top;
    int right = area.right;
    int bottom = area.bottom;

    int offsetX = settings.horizontalOffset;
    int offsetY = settings.verticalOffset;

    int newX = left;
    int newY = top;

    switch (settings.position) {
        case 0:
            newX = left + offsetX;
            newY = top + offsetY;
            break;

        case 1:
            newX = right - width - offsetX;
            newY = top + offsetY;
            break;

        case 2:
            newX = left + offsetX;
            newY = bottom - height - offsetY;
            break;

        case 3:
            newX = right - width - offsetX;
            newY = bottom - height - offsetY;
            break;

        case 4:
            newX =
                left + (right - left - width) / 2 + offsetX;

            newY =
                top + (bottom - top - height) / 2 + offsetY;
            break;

        default:
            return false;
    }

    newX = ClampCoordinate(
        newX, left, right - width);

    newY = ClampCoordinate(
        newY, top, bottom - height);

    *x = newX;
    *y = newY;

    return true;
}

// --------------------------------------------------
// SetWindowPos hook
// --------------------------------------------------

BOOL WINAPI SetWindowPos_Hook(
    HWND hwnd,
    HWND hwndInsertAfter,
    int x,
    int y,
    int cx,
    int cy,
    UINT flags) {

    if (g_insideHook) {
        return SetWindowPos_Original(
            hwnd, hwndInsertAfter,
            x, y, cx, cy, flags);
    }

    g_insideHook = true;

    if (IsOsdWindow(hwnd)) {
        RECT rect = {};

        if (GetWindowRect(hwnd, &rect)) {
            int width = rect.right - rect.left;
            int height = rect.bottom - rect.top;

            if (!(flags & SWP_NOSIZE)) {
                width = cx;
                height = cy;
            }

            RememberOsdWindow(
                hwnd,
                !(flags & SWP_NOMOVE),
                x,
                y);

            int newX = x;
            int newY = y;

            if (CalculatePosition(
                    hwnd,
                    width,
                    height,
                    &newX,
                    &newY)) {

                x = newX;
                y = newY;

                flags &= ~SWP_NOMOVE;

                if (GetSettings().debugLog) {
                    Wh_Log(
                        L"SetWindowPos OSD: %d,%d",
                        x, y);
                }
            }
        }
    }

    BOOL result = SetWindowPos_Original(
        hwnd,
        hwndInsertAfter,
        x,
        y,
        cx,
        cy,
        flags);

    g_insideHook = false;

    return result;
}

// --------------------------------------------------
// MoveWindow hook
// --------------------------------------------------

BOOL WINAPI MoveWindow_Hook(
    HWND hwnd,
    int x,
    int y,
    int width,
    int height,
    BOOL repaint) {

    if (g_insideHook) {
        return MoveWindow_Original(
            hwnd, x, y, width, height, repaint);
    }

    g_insideHook = true;

    if (IsOsdWindow(hwnd)) {
        RememberOsdWindow(hwnd, true, x, y);

        int newX = x;
        int newY = y;

        if (CalculatePosition(
                hwnd,
                width,
                height,
                &newX,
                &newY)) {

            x = newX;
            y = newY;

            if (GetSettings().debugLog) {
                Wh_Log(
                    L"MoveWindow OSD: %d,%d",
                    x, y);
            }
        }
    }

    BOOL result = MoveWindow_Original(
        hwnd,
        x,
        y,
        width,
        height,
        repaint);

    g_insideHook = false;

    return result;
}

// --------------------------------------------------
// Existing OSD detection
// --------------------------------------------------

BOOL CALLBACK FindOsdCallback(
    HWND hwnd,
    LPARAM param) {

    if (IsOsdWindow(hwnd)) {
        HWND* result = reinterpret_cast<HWND*>(param);
        *result = hwnd;
        return FALSE;
    }

    return TRUE;
}

HWND FindExistingOsdWindow() {
    HWND result = nullptr;

    EnumWindows(
        FindOsdCallback,
        reinterpret_cast<LPARAM>(&result));

    return result;
}

void ApplyCurrentPosition() {
    HWND hwnd = FindExistingOsdWindow();

    if (!hwnd)
        return;

    RememberOsdWindow(hwnd);

    SetWindowPos(
        hwnd,
        nullptr,
        0,
        0,
        0,
        0,
        SWP_NOMOVE |
        SWP_NOSIZE |
        SWP_NOZORDER |
        SWP_NOACTIVATE |
        SWP_NOOWNERZORDER);
}

// --------------------------------------------------
// Windhawk lifecycle
// --------------------------------------------------

BOOL Wh_ModInit() {
    LoadSettings();

    HMODULE user32 = GetModuleHandleW(L"user32.dll");

    if (user32) {
        g_internalGetWindowText =
            reinterpret_cast<InternalGetWindowText_t>(
                GetProcAddress(
                    user32,
                    "InternalGetWindowText"));
    }

    WindhawkUtils::SetFunctionHook(
        SetWindowPos,
        SetWindowPos_Hook,
        &SetWindowPos_Original);

    WindhawkUtils::SetFunctionHook(
        MoveWindow,
        MoveWindow_Hook,
        &MoveWindow_Original);

    Wh_Log(L"Windows 10 Volume OSD Position v0.3 initialized");

    return TRUE;
}

void Wh_ModAfterInit() {
    ApplyCurrentPosition();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    ApplyCurrentPosition();
}

void Wh_ModUninit() {
    HWND hwnd = nullptr;
    POINT originalPosition = {};
    bool hasOriginalPosition = false;

    AcquireSRWLockShared(&g_windowLock);

    hwnd = g_osdWindow;
    originalPosition = g_originalPosition;
    hasOriginalPosition = g_hasOriginalPosition;

    ReleaseSRWLockShared(&g_windowLock);

    if (hasOriginalPosition &&
        IsOsdWindow(hwnd)) {

        SetWindowPos(
            hwnd,
            nullptr,
            originalPosition.x,
            originalPosition.y,
            0,
            0,
            SWP_NOSIZE |
            SWP_NOZORDER |
            SWP_NOACTIVATE |
            SWP_NOOWNERZORDER);
    }

    Wh_Log(L"Windows 10 Volume OSD Position v0.3 unloaded");
}

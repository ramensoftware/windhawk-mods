// ==WindhawkMod==
// @id              win10-volume-osd-position-v2
// @name            Windows 10 Volume OSD Position
// @description     Customize the position and target monitor of the native Windows 10 volume and media OSD.
// @version         0.2
// @author          Jerry
// @github          https://github.com/Jerry0SS
// @license         MIT
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @architecture    x86-64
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

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original = nullptr;

using MoveWindow_t = decltype(&MoveWindow);
MoveWindow_t MoveWindow_Original = nullptr;

thread_local bool g_insideHook = false;

void LoadSettings() {

    PCWSTR position = Wh_GetStringSetting(L"position");

    if (position) {
        if (wcscmp(position, L"topLeft") == 0)
            g_settings.position = 0;
        else if (wcscmp(position, L"topRight") == 0)
            g_settings.position = 1;
        else if (wcscmp(position, L"bottomLeft") == 0)
            g_settings.position = 2;
        else if (wcscmp(position, L"bottomRight") == 0)
            g_settings.position = 3;
        else if (wcscmp(position, L"center") == 0)
            g_settings.position = 4;
        else
            g_settings.position = 2;

        Wh_FreeStringSetting(position);
    } else {
        g_settings.position = 2;
    }

    g_settings.horizontalOffset =
        Wh_GetIntSetting(L"horizontalOffset");

    g_settings.verticalOffset =
        Wh_GetIntSetting(L"verticalOffset");

    PCWSTR monitor = Wh_GetStringSetting(L"monitor");

    g_settings.monitor =
        monitor && wcscmp(monitor, L"cursor") == 0 ? 1 : 0;

    if (monitor)
        Wh_FreeStringSetting(monitor);

    g_settings.debugLog =
        Wh_GetIntSetting(L"debugLog") != 0;
}

bool HasClass(HWND hwnd, const wchar_t* className) {
    wchar_t buffer[128] = {};

    if (!GetClassNameW(hwnd, buffer, ARRAYSIZE(buffer)))
        return false;

    return lstrcmpW(buffer, className) == 0;
}

bool IsOsdWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd))
        return false;

    if (!HasClass(hwnd, L"NativeHWNDHost"))
        return false;

    HWND child = FindWindowExW(
        hwnd,
        nullptr,
        L"DirectUIHWND",
        nullptr);

    return child != nullptr;
}

HMONITOR GetTargetMonitor() {
    if (g_settings.monitor == 1) {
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

int ClampCoordinate(int value, int minimum, int maximum) {
    if (maximum < minimum)
        maximum = minimum;

    if (value < minimum)
        return minimum;

    if (value > maximum)
        return maximum;

    return value;
}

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

    HMONITOR monitor = GetTargetMonitor();

    MONITORINFO info = {};
    info.cbSize = sizeof(info);

    if (!GetMonitorInfoW(monitor, &info))
        return false;

    RECT area = info.rcWork;

    int left = area.left;
    int top = area.top;
    int right = area.right;
    int bottom = area.bottom;

    int offsetX = g_settings.horizontalOffset;
    int offsetY = g_settings.verticalOffset;

    int newX = left;
    int newY = top;

    switch (g_settings.position) {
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
            int width =
                rect.right - rect.left;

            int height =
                rect.bottom - rect.top;

            if (!(flags & SWP_NOSIZE)) {
                width = cx;
                height = cy;
            }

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

                if (g_settings.debugLog) {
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

        if (g_settings.debugLog) {
            Wh_Log(
                L"MoveWindow OSD: %d,%d",
                x, y);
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

BOOL Wh_ModInit() {
    LoadSettings();

    Wh_Log(L"Windows 10 Volume OSD Position v2 initializing");

    WindhawkUtils::SetFunctionHook(
        SetWindowPos,
        SetWindowPos_Hook,
        &SetWindowPos_Original);

    WindhawkUtils::SetFunctionHook(
        MoveWindow,
        MoveWindow_Hook,
        &MoveWindow_Original);

    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    Wh_Log(L"Windows 10 Volume OSD Position v2 unloaded");
}

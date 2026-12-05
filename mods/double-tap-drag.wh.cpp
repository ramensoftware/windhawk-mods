// ==WindhawkMod==
// @id              double-tap-drag
// @name            Double Tap Drag
// @description     Tap, tap again and drag with two, three or four fingers to move any window. The tap gesture of Windows is held back until the mod knows if it's a double tap
// @version         1.0.0
// @author          Abriham
// @github          https://github.com/abrihamdemisse
// @include         windhawk.exe
// @compilerOptions -lhid -ldwmapi -lwtsapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Double Tap Drag

![Double tap and drag moving a window](https://raw.githubusercontent.com/abrihamdemisse/public_storage/main/gifs/double-tap-drag-demonistration_2-ezgif.com-gif-maker.gif)

Tap the touchpad with two, three or four fingers, lift, put the same fingers
down again and move them: the window under the cursor follows, from anywhere
in it, and drops when you lift the fingers. A plain swipe never drags anything.

## Single tap or double tap

A tap is something Windows reacts to by itself: two fingers right click, three
and four fingers open Search or the notification center, play and pause or
middle click. The mod can't know a tap is the first of two until the fingers
come back or the **Double tap delay** runs out, so with **Take over the tap**
on (the default) it holds the reaction of Windows back and decides:

- fingers come back within the delay: it's a double tap. What Windows did for
  the first tap is thrown away, and moving the fingers drags the window.
- they don't: it's a single tap. The reaction of Windows is fired then, as
  it would have been, just that much later.

A double tap which isn't followed by a drag does nothing, or fires the tap's
normal action once, as set in **Double tap without dragging**.

With **Two fingers** the scrolling Windows does for two fingers is held back
while a drag is on, too.

## Settings

- **Number of fingers**: two, three or four.
- **Mode**: *Move the window* moves the window under the cursor directly, from
  anywhere in it. *Hold the left button* presses the left button instead, to
  select text, drag files or move a window by its title bar, the way a
  mouse would.
- **Double tap delay**: how long after a tap the fingers have to come back. A
  single tap fires this much later.
- **Start distance**, **Speed**, **Acceleration** and **Release delay**: how
  the drag feels. With a release delay, lifting the fingers and putting them
  back within it keeps dragging.

## Limits

- Requires a precision touchpad.
- A tap is held back only where Windows shows it as input: mouse buttons, and
  keys it sends for the three and four finger actions. If an action of
  yours still fires at once, set what that tap does to *Nothing* in the
  touchpad settings, the mod needs no help from it.
- Three and four finger swipes of Windows react to the drag too. Set them to
  *Nothing* in the touchpad settings.
- Windows keeps programs from seeing the input of programs running as
  administrator. Run Windhawk as administrator to use the mod with them.
- Windows aren't snapped, only moved. Windows of programs running at a higher
  level than Windhawk aren't moved.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- fingers: "3"
  $name: Number of fingers
  $options:
  - "2": Two fingers
  - "3": Three fingers
  - "4": Four fingers
- mode: move
  $name: Mode
  $options:
  - move: Move the window under the cursor, from anywhere in it
  - drag: Hold the left button
- doubleTapDelay: 300
  $name: Double tap delay (ms)
  $description: >-
    How long after a tap the fingers have to come back to make a double tap.
    A single tap is fired this much later.
- takeOverTap: true
  $name: Take over the tap
  $description: >-
    Hold back what Windows does for a tap until it's known if it's a single
    tap or a double tap. When off, Windows reacts at once, whatever follows.
- noDragAction: nothing
  $name: Double tap without dragging
  $options:
  - nothing: Do nothing
  - default: Fire the tap's normal action
- startDistance: 10
  $name: Start distance (px)
  $description: >-
    How far the cursor would move before a drag starts, so that a double tap
    doesn't move anything.
- speed: 150
  $name: Speed (%)
  $description: >-
    At 100, moving across the whole touchpad moves across the whole width of
    the main screen.
- acceleration: medium
  $name: Acceleration
  $options:
  - none: None
  - low: Low
  - medium: Medium
  - high: High
- releaseDelay: 0
  $name: Release delay (ms)
  $description: >-
    How long the drag goes on after you lift your fingers. Putting them back
    within this time keeps dragging. 0 drops the window right away.
- activate: true
  $name: Bring the window to the front
- excludedPrograms: [""]
  $name: Excluded programs
  $description: >-
    Executable file names, such as game.exe. Windows of these programs aren't
    moved.
*/
// ==/WindhawkModSettings==

// How it works.
//
// This is a tool mod: it runs in a process of its own, started from
// windhawk.exe, so that its input thread and its hooks don't live in
// somebody else's program.
//
// The touchpad is read as raw HID input, which a window gets in the
// background with RIDEV_INPUTSINK. A precision touchpad reports in frames: all
// the contacts at once, or, on a hybrid device, spread over several reports,
// the first of which carries the contact count. A frame with no finger down
// is the lift.
//
// A touch lasts from the first finger down to the last one up. It's a tap if
// the most fingers it had at once is the chosen number, it was short, and it
// hardly moved. A tap arms the next touch for the double tap delay; if that
// touch comes in time it's the second of a double tap, and it may start a
// drag once its fingers moved the start distance.
//
// What Windows does for a tap can't be told not to happen, so it's caught on
// its way: low level mouse and keyboard hooks hold back the buttons and the
// injected keys which come out of a touch that still looks like a tap, and
// for a short while after one. They're kept, and either thrown away, when
// the fingers come back, or sent again, marked as the mod's own so that the
// hooks let them by, when they don't. Anything else passes untouched.
//
// All coordinates are physical: the worker thread is per monitor DPI aware.

#include <dwmapi.h>
#include <hidusage.h>
#include <hidpi.h>
#include <wtsapi32.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <map>
#include <mutex>
#include <string>
#include <vector>

struct {
    std::atomic<int> fingers;
    std::atomic<bool> dragMode;
    std::atomic<int> doubleTapDelay;
    std::atomic<bool> takeOverTap;
    std::atomic<bool> fireOnNoDrag;
    std::atomic<int> startDistance;
    std::atomic<int> speed;
    // The extra gain at full speed, in percent.
    std::atomic<int> acceleration;
    std::atomic<int> releaseDelay;
    std::atomic<bool> activate;
} g_settings;

// Executable file names, compared ignoring case.
std::mutex g_excludedProgramsMutex;
std::vector<std::wstring> g_excludedPrograms;

constexpr int kMaxFingers = 4;

constexpr USAGE kPageGeneric = 0x01;
constexpr USAGE kUsageX = 0x30;
constexpr USAGE kUsageY = 0x31;
constexpr USAGE kPageDigitizer = 0x0D;
constexpr USAGE kUsageTouchPad = 0x05;
constexpr USAGE kUsageTipSwitch = 0x42;
constexpr USAGE kUsageContactId = 0x51;
constexpr USAGE kUsageContactCount = 0x54;

constexpr UINT_PTR kDecisionTimerId = 1;
constexpr UINT_PTR kReleaseTimerId = 2;

// What the mod's own input carries in its extra information, so that its own
// hooks let it by.
constexpr ULONG_PTR kMark = 0x44544450;

// How long a touch may last, from the first finger down to the last one up,
// and how far its centroid may travel, in touchpad widths, to be a tap.
constexpr ULONGLONG kTapMaxDurationMs = 300;
constexpr double kTapMoveTolerance = 0.03;

// How long after the fingers lift what Windows does for a tap may still come.
constexpr ULONGLONG kCaptureGraceMs = 150;

// How long scrolling goes on being held back after a two finger drag, so that
// its inertia doesn't scroll whatever the window was dropped on.
constexpr ULONGLONG kWheelGraceMs = 400;

// Finger speeds, in touchpad widths per second, between which acceleration
// goes from none to full.
constexpr double kAccelerationLowSpeed = 0.2;
constexpr double kAccelerationHighSpeed = 2.0;

// Unassigned, the key AutoHotkey masks menu keys with (A_MenuMaskKey).
constexpr WORD kMenuMaskKey = 0xE8;

constexpr WCHAR kWindowClassName[] = L"Windhawk_DoubleTapDrag_" WH_MOD_ID;
constexpr WCHAR kCursorOverlayClassName[] =
    L"Windhawk_DoubleTapDrag_Cursor_" WH_MOD_ID;

// Sized for the cursor alone.
constexpr int kCursorOverlaySize = 32;

// The touchpad.

struct Device {
    bool valid = false;
    std::vector<BYTE> preparsed;
    // The link collections holding a contact's X value, one per finger slot.
    std::vector<USHORT> fingerCollections;
    bool hasContactCount = false;
    USHORT contactCountCollection = 0;
    double rangeX = 0;
    double rangeY = 0;
    // In the device's physical unit, 0 if it doesn't report one.
    double physX = 0;
    double physY = 0;
};

std::map<HANDLE, Device> g_devices;

struct Contact {
    ULONG id;
    LONG x;
    LONG y;
    bool tip;
};

std::vector<Contact> g_frame;
ULONG g_frameExpected;

// The state of the gesture. Everything here belongs to the worker thread,
// the hooks included, which run on it.

// A touch: from the first finger down to the last one up.
struct Touch {
    bool active = false;
    // The most fingers it had at once, and when it began.
    int maxCount = 0;
    ULONGLONG startTime = 0;
    // The centroid it's measured from, the one the chosen number of fingers
    // first had, and whether it went anywhere from there.
    bool anchorSet = false;
    double anchorU = 0;
    double anchorV = 0;
    bool moved = false;
    // It's the second touch of a double tap, so that it may start a drag, and
    // whether it did.
    bool candidate = false;
    bool dragged = false;
};
Touch g_touch;

// The fingers of the chosen number, followed.
struct Track {
    bool valid = false;
    DWORD idsKey = 0;
    double lastU = 0;
    double lastV = 0;
    double startU = 0;
    double startV = 0;
    // The smoothed finger speed, and when the last frame came.
    double velocity = 0;
    LONGLONG lastTime = 0;
};
Track g_track;

struct Drag {
    bool active = false;
    bool releasePending = false;
    // Hold the left button mode: the button is held.
    bool buttonDown = false;
    // Where the cursor is being taken. Tracked here rather than read back,
    // SendInput being processed asynchronously.
    POINT cursor{};
    double fracX = 0;
    double fracY = 0;
    // Move mode: the window, where it's held relative to its origin, the size
    // it's given with the next position, if any, and the last position sent.
    HWND target = nullptr;
    POINT grab{};
    bool hasPendingSize = false;
    SIZE pendingSize{};
    bool hasLastPos = false;
    POINT lastPos{};
    bool placeFailed = false;
};
Drag g_drag;

// A tap ended and the next touch, until g_armedUntil, is the second of a
// double tap.
bool g_armed;
ULONGLONG g_armedUntil;

// What to do with what was held back once the decision timer runs out.
enum class Decision {
    kNone,
    kFire,
    kDiscard,
};
Decision g_decision;

// Until when what Windows does for a tap, which comes with the lift, is still
// held back, and until when scrolling is.
ULONGLONG g_captureUntil;
ULONGLONG g_wheelBlockUntil;

// Input held back, in the order it came.
struct Captured {
    bool isKey;
    // The mouse message of a button, or the virtual key.
    UINT message;
    WORD scan;
    DWORD flags;
    bool up;
};
std::vector<Captured> g_captured;

// The buttons (right, middle) and the keys whose press was held back: their
// release is too, whenever it comes.
bool g_heldButtons[2];
std::vector<DWORD> g_heldKeys;

HWND g_hWnd;
HWND g_cursorOverlayWnd;
HHOOK g_mouseHook;
HHOOK g_keyboardHook;

HANDLE g_stopEvent;
HANDLE g_thread;

// Sending input. Everything the mod sends carries its mark.

void SendMouseFlags(DWORD flags) {
    INPUT input{};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = flags;
    input.mi.dwExtraInfo = kMark;
    if (!SendInput(1, &input, sizeof(input))) {
        Wh_Log(L"SendInput error: %u", GetLastError());
    }
}

// The buttons are logical ones, which with the buttons swapped are the other
// physical one, the one sent input names.
DWORD ButtonFlags(UINT message) {
    bool swapped = GetSystemMetrics(SM_SWAPBUTTON);
    switch (message) {
        case WM_LBUTTONDOWN:
            return swapped ? MOUSEEVENTF_RIGHTDOWN : MOUSEEVENTF_LEFTDOWN;
        case WM_LBUTTONUP:
            return swapped ? MOUSEEVENTF_RIGHTUP : MOUSEEVENTF_LEFTUP;
        case WM_RBUTTONDOWN:
            return swapped ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_RIGHTDOWN;
        case WM_RBUTTONUP:
            return swapped ? MOUSEEVENTF_LEFTUP : MOUSEEVENTF_RIGHTUP;
        case WM_MBUTTONDOWN:
            return MOUSEEVENTF_MIDDLEDOWN;
        case WM_MBUTTONUP:
            return MOUSEEVENTF_MIDDLEUP;
    }

    return 0;
}

void SendKeyEvent(WORD vk, WORD scan, DWORD hookFlags, bool up) {
    INPUT input{};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vk;
    input.ki.wScan = scan;
    input.ki.dwFlags = (up ? KEYEVENTF_KEYUP : 0) |
                       ((hookFlags & LLKHF_EXTENDED) ? KEYEVENTF_EXTENDEDKEY : 0);
    input.ki.dwExtraInfo = kMark;
    if (!SendInput(1, &input, sizeof(input))) {
        Wh_Log(L"SendInput error: %u", GetLastError());
    }
}

// Absolute, so that the pointer speed and acceleration settings don't apply.
// The normalized coordinate is rounded up, which maps back to the same pixel.
void SendCursorPos(POINT pt) {
    int left = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int top = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int height = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (width <= 0 || height <= 0) {
        return;
    }

    INPUT input{};
    input.type = INPUT_MOUSE;
    input.mi.dx = (LONG)(((LONGLONG)(pt.x - left) * 65536 + width - 1) / width);
    input.mi.dy =
        (LONG)(((LONGLONG)(pt.y - top) * 65536 + height - 1) / height);
    input.mi.dwFlags =
        MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_VIRTUALDESK;
    input.mi.dwExtraInfo = kMark;
    if (!SendInput(1, &input, sizeof(input))) {
        Wh_Log(L"SendInput error: %u", GetLastError());
    }
}

// Holding back the reaction of Windows to a tap.

// Whether a touch which is going on still looks like a tap, or one just
// ended as one.
bool ShouldCapture() {
    if (!g_settings.takeOverTap) {
        return false;
    }

    ULONGLONG now = GetTickCount64();
    if (g_touch.active) {
        return g_touch.maxCount == g_settings.fingers && !g_touch.moved &&
               !g_touch.dragged &&
               now - g_touch.startTime <= kTapMaxDurationMs + kCaptureGraceMs;
    }

    return now <= g_captureUntil;
}

// What was held back is sent again, or dropped. The releases of the presses
// held back are let through from here on, whether they came yet or not.
void ReplayCaptured() {
    std::vector<Captured> events = std::move(g_captured);
    g_captured.clear();
    g_heldButtons[0] = false;
    g_heldButtons[1] = false;
    g_heldKeys.clear();

    for (const Captured& event : events) {
        if (event.isKey) {
            SendKeyEvent((WORD)event.message, event.scan, event.flags,
                         event.up);
        } else if (DWORD flags = ButtonFlags(event.message)) {
            SendMouseFlags(flags);
        }
    }
}

void DiscardCaptured() {
    g_captured.clear();
    g_heldButtons[0] = false;
    g_heldButtons[1] = false;
    g_heldKeys.clear();
}

LRESULT CALLBACK MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const MSLLHOOKSTRUCT* mouse = (const MSLLHOOKSTRUCT*)lParam;
        if (mouse->dwExtraInfo != kMark) {
            UINT message = (UINT)wParam;
            bool right =
                message == WM_RBUTTONDOWN || message == WM_RBUTTONUP;
            bool middle =
                message == WM_MBUTTONDOWN || message == WM_MBUTTONUP;
            if (right || middle) {
                bool* held = &g_heldButtons[right ? 0 : 1];
                bool up = message == WM_RBUTTONUP || message == WM_MBUTTONUP;
                if (up ? *held : ShouldCapture()) {
                    *held = !up;
                    g_captured.push_back({false, message, 0, 0, up});
                    return 1;
                }
            } else if (message == WM_MOUSEWHEEL || message == WM_MOUSEHWHEEL) {
                // The scrolling Windows does for two fingers.
                if (g_settings.fingers == 2 &&
                    (g_drag.active || g_touch.candidate ||
                     GetTickCount64() <= g_wheelBlockUntil)) {
                    return 1;
                }
            }
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

// Only the keys something else sent, which is how Windows sends the ones of
// the three and four finger actions.
LRESULT CALLBACK KeyboardHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const KBDLLHOOKSTRUCT* kbd = (const KBDLLHOOKSTRUCT*)lParam;
        if ((kbd->flags & LLKHF_INJECTED) && kbd->dwExtraInfo != kMark) {
            bool up = (kbd->flags & LLKHF_UP) != 0;
            auto held =
                std::find(g_heldKeys.begin(), g_heldKeys.end(), kbd->vkCode);
            if (up ? held != g_heldKeys.end() : ShouldCapture()) {
                if (up) {
                    g_heldKeys.erase(held);
                } else if (held == g_heldKeys.end()) {
                    g_heldKeys.push_back(kbd->vkCode);
                }

                g_captured.push_back({true, kbd->vkCode, (WORD)kbd->scanCode,
                                      kbd->flags, up});
                return 1;
            }
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

// Which windows are moved.

bool IsExcludedClass(HWND hWnd) {
    WCHAR className[64];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return true;
    }

    // The taskbar, the desktop, menus, the Start menu and other shell
    // flyouts.
    static const PCWSTR kExcluded[] = {
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"Progman",
        L"WorkerW",
        L"#32768",
        L"Windows.UI.Core.CoreWindow",
        L"XamlExplorerHostIslandWindow",
        L"TopLevelWindowForOverflowXamlIsland",
        L"NotifyIconOverflowWindow",
        kCursorOverlayClassName,
    };
    for (PCWSTR excluded : kExcluded) {
        if (_wcsicmp(className, excluded) == 0) {
            return true;
        }
    }

    return false;
}

bool IsExcludedProgram(HWND hWnd) {
    std::lock_guard<std::mutex> guard(g_excludedProgramsMutex);
    if (g_excludedPrograms.empty()) {
        return false;
    }

    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return false;
    }

    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    bool gotPath = QueryFullProcessImageName(process, 0, path, &size);
    CloseHandle(process);
    if (!gotPath) {
        return false;
    }

    PCWSTR fileName = wcsrchr(path, L'\\');
    fileName = fileName ? fileName + 1 : path;
    for (const std::wstring& excluded : g_excludedPrograms) {
        if (_wcsicmp(fileName, excluded.c_str()) == 0) {
            return true;
        }
    }

    return false;
}

// A window covering its monitor exactly without being maximized is a full
// screen one, e.g. a game or a video.
bool IsFullScreen(HWND hWnd) {
    RECT rc;
    MONITORINFO mi{.cbSize = sizeof(mi)};
    return !IsZoomed(hWnd) && GetWindowRect(hWnd, &rc) &&
           GetMonitorInfo(MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST),
                          &mi) &&
           EqualRect(&rc, &mi.rcMonitor);
}

bool CanMoveWindow(HWND hWnd) {
    if (!IsWindowVisible(hWnd) || IsIconic(hWnd) || IsExcludedClass(hWnd)) {
        return false;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked) {
        return false;
    }

    LONG style = GetWindowLong(hWnd, GWL_STYLE);
    if ((style & WS_CHILD) ||
        ((style & WS_CAPTION) != WS_CAPTION && !(style & WS_THICKFRAME))) {
        return false;
    }

    return !IsFullScreen(hWnd) && !IsExcludedProgram(hWnd);
}

HWND WindowToMoveAt(POINT pt) {
    HWND hWnd = WindowFromPoint(pt);
    HWND hRootWnd = hWnd ? GetAncestor(hWnd, GA_ROOT) : nullptr;
    return hRootWnd && CanMoveWindow(hRootWnd) ? hRootWnd : nullptr;
}

// A point off every monitor is brought onto the nearest one, where the system
// would put the cursor anyway.
POINT ClampToMonitors(POINT pt) {
    if (MonitorFromPoint(pt, MONITOR_DEFAULTTONULL)) {
        return pt;
    }

    MONITORINFO mi{.cbSize = sizeof(mi)};
    if (!GetMonitorInfo(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &mi)) {
        return pt;
    }

    const RECT& rc = mi.rcMonitor;
    return POINT{std::clamp<LONG>(pt.x, rc.left, rc.right - 1),
                 std::clamp<LONG>(pt.y, rc.top, rc.bottom - 1)};
}

// A foreground change is allowed to the process which received the last
// input, so an unassigned key is tapped first. Short of that, the window is at
// least raised.
void ActivateWindow(HWND hWnd) {
    if (GetForegroundWindow() == hWnd) {
        return;
    }

    SendKeyEvent(kMenuMaskKey, 0, 0, false);
    SendKeyEvent(kMenuMaskKey, 0, 0, true);
    if (!SetForegroundWindow(hWnd)) {
        SetWindowPos(hWnd, HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_ASYNCWINDOWPOS);
    }
}

// The move cursor. A window of its own follows the cursor, nearly invisible,
// so that the cursor shows as the move cursor over whatever is underneath.
// It's only up in move mode: in hold the left button mode the press has to
// reach the window below.

LRESULT CALLBACK OverlayWndProc(HWND hWnd,
                                UINT uMsg,
                                WPARAM wParam,
                                LPARAM lParam) {
    switch (uMsg) {
        case WM_SETCURSOR:
            SetCursor(LoadCursor(nullptr, IDC_SIZEALL));
            return TRUE;

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
    }

    return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

void PlaceCursorOverlay() {
    if (g_cursorOverlayWnd) {
        SetWindowPos(g_cursorOverlayWnd, nullptr,
                     g_drag.cursor.x - kCursorOverlaySize / 2,
                     g_drag.cursor.y - kCursorOverlaySize / 2, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void ShowCursorOverlay() {
    if (g_cursorOverlayWnd) {
        PlaceCursorOverlay();
        return;
    }

    POINT pt = g_drag.cursor;
    g_cursorOverlayWnd = CreateWindowEx(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
        kCursorOverlayClassName, nullptr, WS_POPUP,
        pt.x - kCursorOverlaySize / 2, pt.y - kCursorOverlaySize / 2,
        kCursorOverlaySize, kCursorOverlaySize, nullptr, nullptr,
        (HINSTANCE)GetWindowLongPtr(g_hWnd, GWLP_HINSTANCE), nullptr);
    if (!g_cursorOverlayWnd) {
        Wh_Log(L"CreateWindowEx error: %u", GetLastError());
        return;
    }

    // As good as invisible, while an alpha of zero would let the mouse through.
    SetLayeredWindowAttributes(g_cursorOverlayWnd, 0, 1, LWA_ALPHA);
    ShowWindow(g_cursorOverlayWnd, SW_SHOWNOACTIVATE);
}

void HideCursorOverlay() {
    if (g_cursorOverlayWnd) {
        DestroyWindow(g_cursorOverlayWnd);
        g_cursorOverlayWnd = nullptr;
    }
}

// The drag.

// Fractions of the touchpad's width, which positions are in, to screen pixels.
double PixelScale() {
    return GetSystemMetrics(SM_CXSCREEN) * g_settings.speed / 100.0;
}

void BeginDrag() {
    POINT cursor;
    GetCursorPos(&cursor);

    g_drag = Drag{};
    g_drag.active = true;
    g_drag.cursor = cursor;
    g_touch.dragged = true;

    if (g_settings.dragMode) {
        Wh_Log(L"Starting a drag, holding the left button");
        SendMouseFlags(ButtonFlags(WM_LBUTTONDOWN));
        g_drag.buttonDown = true;
        return;
    }

    // With no window to move, the fingers still move the cursor.
    HWND hWnd = WindowToMoveAt(cursor);
    RECT rc;
    if (!hWnd || !GetWindowRect(hWnd, &rc)) {
        Wh_Log(L"No window to move under the cursor");
        return;
    }

    WCHAR className[64] = L"";
    GetClassName(hWnd, className, ARRAYSIZE(className));
    Wh_Log(L"Moving %08X, class %s", (DWORD)(ULONG_PTR)hWnd, className);

    g_drag.target = hWnd;
    g_drag.grab = {cursor.x - rc.left, cursor.y - rc.top};

    // A maximized window goes back to its normal size, the grab keeping its
    // place in it, the way a title bar drag does it.
    WINDOWPLACEMENT placement{.length = sizeof(placement)};
    if (IsZoomed(hWnd) && GetWindowPlacement(hWnd, &placement)) {
        const RECT& normal = placement.rcNormalPosition;
        int width = rc.right - rc.left;
        int height = rc.bottom - rc.top;
        int normalWidth = normal.right - normal.left;
        int normalHeight = normal.bottom - normal.top;
        if (normalWidth > 0 && normalHeight > 0 && width > 0 && height > 0) {
            g_drag.grab.x = MulDiv(g_drag.grab.x, normalWidth, width);
            g_drag.grab.y = MulDiv(g_drag.grab.y, normalHeight, height);
            g_drag.hasPendingSize = true;
            g_drag.pendingSize = {normalWidth, normalHeight};
            ShowWindowAsync(hWnd, SW_RESTORE);
        }
    }

    if (g_settings.activate) {
        ActivateWindow(hWnd);
    }

    ShowCursorOverlay();
}

void UpdateTarget() {
    if (!g_drag.target) {
        return;
    }

    if (!IsWindow(g_drag.target)) {
        g_drag.target = nullptr;
        return;
    }

    POINT pos{g_drag.cursor.x - g_drag.grab.x, g_drag.cursor.y - g_drag.grab.y};
    if (g_drag.hasLastPos && pos.x == g_drag.lastPos.x &&
        pos.y == g_drag.lastPos.y && !g_drag.hasPendingSize) {
        return;
    }

    UINT flags = SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS;
    if (!g_drag.hasPendingSize) {
        flags |= SWP_NOSIZE;
    }

    if (!SetWindowPos(g_drag.target, nullptr, pos.x, pos.y,
                      g_drag.pendingSize.cx, g_drag.pendingSize.cy, flags) &&
        !g_drag.placeFailed) {
        // Once per drag: it's the same for every position.
        g_drag.placeFailed = true;
        Wh_Log(L"SetWindowPos error: %u", GetLastError());
    }

    g_drag.lastPos = pos;
    g_drag.hasLastPos = true;
    g_drag.hasPendingSize = false;
}

void EndDrag() {
    Wh_Log(L"Ending the drag");

    KillTimer(g_hWnd, kReleaseTimerId);

    if (g_drag.buttonDown) {
        SendMouseFlags(ButtonFlags(WM_LBUTTONUP));
    }

    if (g_settings.fingers == 2) {
        g_wheelBlockUntil = GetTickCount64() + kWheelGraceMs;
    }

    HideCursorOverlay();
    g_drag = Drag{};

    // The fingers still down, if any, have to double tap again before they
    // start another drag.
    g_touch.candidate = false;
    g_track.valid = false;
}

void BeginRelease() {
    if (!g_drag.active || g_drag.releasePending) {
        return;
    }

    int delay = g_settings.releaseDelay;
    if (delay <= 0) {
        EndDrag();
        return;
    }

    g_drag.releasePending = true;
    SetTimer(g_hWnd, kReleaseTimerId, delay, nullptr);
}

void CancelRelease() {
    if (g_drag.releasePending) {
        KillTimer(g_hWnd, kReleaseTimerId);
        g_drag.releasePending = false;
    }
}

// The cursor may have moved by other means while the fingers were off, e.g.
// with one finger during the release delay. The drag picks up from there, the
// window keeping its place relative to the cursor.
void ResyncDrag() {
    POINT pt;
    if (!GetCursorPos(&pt) ||
        (pt.x == g_drag.cursor.x && pt.y == g_drag.cursor.y)) {
        return;
    }

    g_drag.fracX = 0;
    g_drag.fracY = 0;

    RECT rc;
    if (g_drag.target && !g_drag.hasPendingSize &&
        GetWindowRect(g_drag.target, &rc)) {
        g_drag.grab = {pt.x - rc.left, pt.y - rc.top};
    }

    g_drag.cursor = pt;
    PlaceCursorOverlay();
}

// The gain for the finger speed of this frame, smoothed over the last few.
double AccelerationGain(double du, double dv, double dt) {
    double acceleration = g_settings.acceleration / 100.0;
    if (acceleration <= 0) {
        return 1;
    }

    if (dt > 0 && dt < 0.1) {
        double speed = std::hypot(du, dv) / dt;
        g_track.velocity = g_track.velocity * 0.5 + speed * 0.5;
    }

    double t = std::clamp((g_track.velocity - kAccelerationLowSpeed) /
                              (kAccelerationHighSpeed - kAccelerationLowSpeed),
                          0.0, 1.0);
    return 1 + acceleration * t;
}

void MoveCursorBy(double du, double dv) {
    double scale = PixelScale();

    // The fraction of a pixel left over is kept for the next move, so that
    // slow motion isn't lost.
    g_drag.fracX += du * scale;
    g_drag.fracY += dv * scale;
    int ix = (int)g_drag.fracX;
    int iy = (int)g_drag.fracY;
    g_drag.fracX -= ix;
    g_drag.fracY -= iy;
    if (!ix && !iy) {
        return;
    }

    g_drag.cursor =
        ClampToMonitors(POINT{g_drag.cursor.x + ix, g_drag.cursor.y + iy});
    PlaceCursorOverlay();
    SendCursorPos(g_drag.cursor);
}

// Taps and double taps.

void StartTouch(ULONGLONG now) {
    g_touch = Touch{};
    g_touch.active = true;
    g_touch.startTime = now;

    // The fingers are back in time: this is the second tap of a double tap,
    // and what Windows did for the first is no longer wanted.
    g_touch.candidate = g_armed && now <= g_armedUntil;
    g_armed = false;
    if (g_touch.candidate) {
        KillTimer(g_hWnd, kDecisionTimerId);
        g_decision = Decision::kNone;
        DiscardCaptured();
        g_captureUntil = 0;
    }
}

// A touch ended. A tap is a touch of exactly the chosen number of fingers
// which was short and hardly moved. The first one arms the next touch and
// waits for it; the second, if it didn't drag, is a double tap without a
// drag. A touch which was no tap lets whatever was held back through.
void EndTouch(ULONGLONG now) {
    bool wasCandidate = g_touch.candidate;
    bool tap = g_touch.maxCount == g_settings.fingers && !g_touch.moved &&
               !g_touch.dragged && now - g_touch.startTime <= kTapMaxDurationMs;
    g_touch = Touch{};

    if (!tap) {
        ReplayCaptured();
        return;
    }

    g_captureUntil = now + kCaptureGraceMs;

    if (wasCandidate) {
        g_decision =
            g_settings.fireOnNoDrag ? Decision::kFire : Decision::kDiscard;
        SetTimer(g_hWnd, kDecisionTimerId, (UINT)(kCaptureGraceMs + 30),
                 nullptr);
        return;
    }

    ULONGLONG delay = (ULONGLONG)(int)g_settings.doubleTapDelay;
    g_armed = true;
    g_armedUntil = now + delay;
    g_decision = Decision::kFire;
    SetTimer(g_hWnd, kDecisionTimerId, (UINT)(delay + kCaptureGraceMs),
             nullptr);
}

void OnDecisionTimer() {
    KillTimer(g_hWnd, kDecisionTimerId);
    g_armed = false;

    if (g_decision == Decision::kFire) {
        Wh_Log(L"Tap, firing what Windows did");
        ReplayCaptured();
    } else {
        DiscardCaptured();
    }

    g_decision = Decision::kNone;
}

// A frame: the number of fingers down, a key telling their set apart, and
// their centroid in fractions of the touchpad's width.
void OnFrame(int count, DWORD idsKey, double u, double v) {
    ULONGLONG now = GetTickCount64();
    int fingers = g_settings.fingers;

    if (count == 0) {
        if (g_touch.active) {
            BeginRelease();
            EndTouch(now);
        }

        g_track.valid = false;
        return;
    }

    if (!g_touch.active) {
        StartTouch(now);
    }

    g_touch.maxCount = std::max(g_touch.maxCount, count);

    if (count != fingers) {
        g_track.valid = false;

        // An extra finger, e.g. a resting thumb, doesn't end the drag.
        if (count < fingers) {
            BeginRelease();
        }

        return;
    }

    CancelRelease();

    if (!g_touch.anchorSet) {
        g_touch.anchorSet = true;
        g_touch.anchorU = u;
        g_touch.anchorV = v;
    } else if (std::hypot(u - g_touch.anchorU, v - g_touch.anchorV) >
               kTapMoveTolerance) {
        g_touch.moved = true;
    }

    LARGE_INTEGER counter;
    LARGE_INTEGER frequency;
    QueryPerformanceCounter(&counter);
    QueryPerformanceFrequency(&frequency);
    double dt = g_track.lastTime
                    ? (double)(counter.QuadPart - g_track.lastTime) /
                          frequency.QuadPart
                    : 0;
    g_track.lastTime = counter.QuadPart;

    // A new set of fingers starts over from where it is, with no jump.
    if (!g_track.valid || idsKey != g_track.idsKey) {
        g_track.valid = true;
        g_track.idsKey = idsKey;
        g_track.lastU = g_track.startU = u;
        g_track.lastV = g_track.startV = v;
        g_track.velocity = 0;
        if (g_drag.active) {
            ResyncDrag();
        }
        return;
    }

    double du = u - g_track.lastU;
    double dv = v - g_track.lastV;
    g_track.lastU = u;
    g_track.lastV = v;

    if (!g_drag.active) {
        // Only the second touch of a double tap drags.
        if (!g_touch.candidate) {
            return;
        }

        double travel = std::hypot(u - g_track.startU, v - g_track.startV) *
                        PixelScale();
        if (travel >= g_settings.startDistance) {
            BeginDrag();
        }
        return;
    }

    double gain = AccelerationGain(du, dv, dt);
    MoveCursorBy(du * gain, dv * gain);
    UpdateTarget();
}

// Everything given up, e.g. when the touchpad goes away: what was held back
// is let through, since there's nothing left to decide it.
void ResetGesture() {
    KillTimer(g_hWnd, kDecisionTimerId);
    g_decision = Decision::kNone;
    g_armed = false;
    g_captureUntil = 0;
    ReplayCaptured();

    if (g_drag.active) {
        EndDrag();
    }

    g_touch = Touch{};
    g_track = Track{};
    g_frame.clear();
    g_frameExpected = 0;
}

// Reading the touchpad.

double LogicalRange(const HIDP_VALUE_CAPS& caps) {
    LONGLONG min = caps.LogicalMin;
    LONGLONG max = caps.LogicalMax;
    // Some devices declare a maximum which only fits unsigned.
    if (max <= min && caps.BitSize > 0 && caps.BitSize <= 32) {
        min = 0;
        max = (1LL << caps.BitSize) - 1;
    }
    return (double)(max - min);
}

double PhysicalRange(const HIDP_VALUE_CAPS& caps) {
    LONGLONG range = (LONGLONG)caps.PhysicalMax - caps.PhysicalMin;
    return range > 0 ? (double)range : 0;
}

const Device* GetDevice(HANDLE hDevice) {
    auto it = g_devices.find(hDevice);
    if (it != g_devices.end()) {
        return it->second.valid ? &it->second : nullptr;
    }

    Device& dev = g_devices[hDevice];

    UINT size = 0;
    if (GetRawInputDeviceInfo(hDevice, RIDI_PREPARSEDDATA, nullptr, &size) !=
            0 ||
        !size) {
        return nullptr;
    }

    dev.preparsed.resize(size);
    if (GetRawInputDeviceInfo(hDevice, RIDI_PREPARSEDDATA,
                              dev.preparsed.data(), &size) == (UINT)-1) {
        return nullptr;
    }

    auto preparsed = (PHIDP_PREPARSED_DATA)dev.preparsed.data();
    HIDP_CAPS caps;
    if (HidP_GetCaps(preparsed, &caps) != HIDP_STATUS_SUCCESS) {
        return nullptr;
    }

    USHORT valueCapsCount = caps.NumberInputValueCaps;
    std::vector<HIDP_VALUE_CAPS> valueCaps(valueCapsCount);
    if (!valueCapsCount ||
        HidP_GetValueCaps(HidP_Input, valueCaps.data(), &valueCapsCount,
                          preparsed) != HIDP_STATUS_SUCCESS) {
        return nullptr;
    }

    for (USHORT i = 0; i < valueCapsCount; i++) {
        const HIDP_VALUE_CAPS& vc = valueCaps[i];
        USAGE usage = vc.IsRange ? vc.Range.UsageMin : vc.NotRange.Usage;

        if (vc.UsagePage == kPageDigitizer && usage == kUsageContactCount) {
            dev.hasContactCount = true;
            dev.contactCountCollection = vc.LinkCollection;
        } else if (vc.UsagePage == kPageGeneric && usage == kUsageX) {
            if (std::find(dev.fingerCollections.begin(),
                          dev.fingerCollections.end(),
                          vc.LinkCollection) == dev.fingerCollections.end()) {
                dev.fingerCollections.push_back(vc.LinkCollection);
            }
            if (!dev.rangeX) {
                dev.rangeX = LogicalRange(vc);
                dev.physX = PhysicalRange(vc);
            }
        } else if (vc.UsagePage == kPageGeneric && usage == kUsageY) {
            if (!dev.rangeY) {
                dev.rangeY = LogicalRange(vc);
                dev.physY = PhysicalRange(vc);
            }
        }
    }

    dev.valid =
        !dev.fingerCollections.empty() && dev.rangeX > 0 && dev.rangeY > 0;

    Wh_Log(L"Device %p: valid=%d, slots=%u, contact count=%d, range %.0fx%.0f",
           hDevice, dev.valid, (UINT)dev.fingerCollections.size(),
           dev.hasContactCount, dev.rangeX, dev.rangeY);

    return dev.valid ? &dev : nullptr;
}

// Positions are in fractions of the touchpad's width on both axes. Units are
// taken as square when the device doesn't report its physical dimensions. The
// ids of up to four fingers make up the key, 6 bits each.
void ProcessFrame(const Device& dev) {
    int count = 0;
    ULONG ids[kMaxFingers]{};
    double x = 0;
    double y = 0;
    for (const Contact& contact : g_frame) {
        if (!contact.tip) {
            continue;
        }

        if (count < kMaxFingers) {
            ids[count] = contact.id;
        }
        x += contact.x;
        y += contact.y;
        count++;
    }

    double u = 0;
    double v = 0;
    if (count) {
        bool physical = dev.physX > 0 && dev.physY > 0;
        double unitX = physical ? dev.physX / dev.rangeX : 1.0;
        double unitY = physical ? dev.physY / dev.rangeY : 1.0;
        double width = physical ? dev.physX : dev.rangeX;
        u = x / count * unitX / width;
        v = y / count * unitY / width;
    }

    int keyed = std::min(count, kMaxFingers);
    std::sort(ids, ids + keyed);
    DWORD idsKey = 0;
    for (int i = 0; i < keyed; i++) {
        idsKey = (idsKey << 6) | (ids[i] & 0x3F);
    }

    OnFrame(count, idsKey, u, v);
}

void OnReport(const Device& dev, PCHAR report, ULONG length) {
    auto preparsed = (PHIDP_PREPARSED_DATA)dev.preparsed.data();

    if (dev.hasContactCount) {
        ULONG count = 0;
        if (HidP_GetUsageValue(HidP_Input, kPageDigitizer,
                               dev.contactCountCollection, kUsageContactCount,
                               &count, preparsed, report,
                               length) == HIDP_STATUS_SUCCESS &&
            count > 0) {
            g_frame.clear();
            g_frameExpected = count;
        }

        // The rest of a frame whose start was missed.
        if (!g_frameExpected) {
            return;
        }
    }

    for (USHORT collection : dev.fingerCollections) {
        ULONG x;
        ULONG y;
        if (HidP_GetUsageValue(HidP_Input, kPageGeneric, collection, kUsageX,
                               &x, preparsed, report,
                               length) != HIDP_STATUS_SUCCESS ||
            HidP_GetUsageValue(HidP_Input, kPageGeneric, collection, kUsageY,
                               &y, preparsed, report,
                               length) != HIDP_STATUS_SUCCESS) {
            continue;
        }

        ULONG id = collection;
        HidP_GetUsageValue(HidP_Input, kPageDigitizer, collection,
                           kUsageContactId, &id, preparsed, report, length);

        bool tip = false;
        USAGE usages[16];
        ULONG usageCount = ARRAYSIZE(usages);
        if (HidP_GetUsages(HidP_Input, kPageDigitizer, collection, usages,
                           &usageCount, preparsed, report,
                           length) == HIDP_STATUS_SUCCESS) {
            tip = std::find(usages, usages + usageCount, kUsageTipSwitch) !=
                  usages + usageCount;
        }

        g_frame.push_back({id, (LONG)x, (LONG)y, tip});
    }

    if (!dev.hasContactCount || g_frame.size() >= g_frameExpected) {
        ProcessFrame(dev);
        g_frame.clear();
        g_frameExpected = 0;
    }
}

void OnRawInput(HRAWINPUT hRawInput) {
    UINT size = 0;
    if (GetRawInputData(hRawInput, RID_INPUT, nullptr, &size,
                        sizeof(RAWINPUTHEADER)) != 0 ||
        !size) {
        return;
    }

    static std::vector<BYTE> buffer;
    buffer.resize(size);
    if (GetRawInputData(hRawInput, RID_INPUT, buffer.data(), &size,
                        sizeof(RAWINPUTHEADER)) == (UINT)-1) {
        return;
    }

    const RAWINPUT* raw = (const RAWINPUT*)buffer.data();
    if (raw->header.dwType != RIM_TYPEHID) {
        return;
    }

    const Device* dev = GetDevice(raw->header.hDevice);
    if (!dev) {
        return;
    }

    const RAWHID& hid = raw->data.hid;
    for (DWORD i = 0; i < hid.dwCount; i++) {
        OnReport(*dev, (PCHAR)hid.bRawData + i * hid.dwSizeHid, hid.dwSizeHid);
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_INPUT:
            OnRawInput((HRAWINPUT)lParam);
            break;

        // A handle can be reused by another device, and a device that went
        // away takes the fingers on it with it.
        case WM_INPUT_DEVICE_CHANGE:
            g_devices.erase((HANDLE)lParam);
            if (wParam == GIDC_REMOVAL) {
                ResetGesture();
            }
            return 0;

        case WM_TIMER:
            if (wParam == kDecisionTimerId) {
                OnDecisionTimer();
                return 0;
            }
            if (wParam == kReleaseTimerId) {
                KillTimer(hWnd, kReleaseTimerId);
                if (g_drag.releasePending) {
                    EndDrag();
                }
                return 0;
            }
            break;

        // The lift of the fingers may never be seen from here on.
        case WM_POWERBROADCAST:
            if (wParam == PBT_APMSUSPEND) {
                ResetGesture();
            }
            break;

        case WM_WTSSESSION_CHANGE:
            if (wParam == WTS_SESSION_LOCK ||
                wParam == WTS_CONSOLE_DISCONNECT ||
                wParam == WTS_REMOTE_DISCONNECT) {
                ResetGesture();
            }
            break;
    }

    return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

void RunMessageLoop() {
    while (true) {
        DWORD result = MsgWaitForMultipleObjectsEx(
            1, &g_stopEvent, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) {
            return;
        }

        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                return;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
}

void RunTouchpad(HINSTANCE hInstance) {
    // A hidden top level window rather than a message-only one, which raw
    // input in the background isn't reliably delivered to, nor broadcasts.
    g_hWnd = CreateWindowEx(WS_EX_TOOLWINDOW, kWindowClassName, nullptr,
                            WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, hInstance,
                            nullptr);
    if (!g_hWnd) {
        Wh_Log(L"CreateWindowEx error: %u", GetLastError());
        return;
    }

    RAWINPUTDEVICE rid{
        .usUsagePage = kPageDigitizer,
        .usUsage = kUsageTouchPad,
        .dwFlags = RIDEV_INPUTSINK | RIDEV_DEVNOTIFY,
        .hwndTarget = g_hWnd,
    };
    if (RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        WTSRegisterSessionNotification(g_hWnd, NOTIFY_FOR_THIS_SESSION);

        g_mouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseHookProc, hInstance, 0);
        g_keyboardHook =
            SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardHookProc, hInstance, 0);
        if (!g_mouseHook || !g_keyboardHook) {
            Wh_Log(L"SetWindowsHookEx error: %u", GetLastError());
        }

        RunMessageLoop();

        if (g_mouseHook) {
            UnhookWindowsHookEx(g_mouseHook);
            g_mouseHook = nullptr;
        }
        if (g_keyboardHook) {
            UnhookWindowsHookEx(g_keyboardHook);
            g_keyboardHook = nullptr;
        }

        WTSUnRegisterSessionNotification(g_hWnd);

        rid.dwFlags = RIDEV_REMOVE;
        rid.hwndTarget = nullptr;
        RegisterRawInputDevices(&rid, 1, sizeof(rid));
    } else {
        Wh_Log(L"RegisterRawInputDevices error: %u", GetLastError());
    }

    // Nothing is left held back or held down.
    ResetGesture();

    DestroyWindow(g_hWnd);
    g_hWnd = nullptr;
}

DWORD WINAPI WorkerThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    // It turns touches into cursor moves, as the system's input threads do,
    // and waits the rest of the time, so a delay in scheduling it shows as
    // jitter in the drag.
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);

    HINSTANCE hInstance = nullptr;
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      (LPCWSTR)&WndProc, &hInstance);

    WNDCLASS wc{
        .lpfnWndProc = WndProc,
        .hInstance = hInstance,
        .lpszClassName = kWindowClassName,
    };
    WNDCLASS overlayClass{
        .lpfnWndProc = OverlayWndProc,
        .hInstance = hInstance,
        .lpszClassName = kCursorOverlayClassName,
    };
    if (RegisterClass(&wc) && RegisterClass(&overlayClass)) {
        RunTouchpad(hInstance);
        UnregisterClass(kCursorOverlayClassName, hInstance);
        UnregisterClass(kWindowClassName, hInstance);
    } else {
        Wh_Log(L"RegisterClass error: %u", GetLastError());
    }

    return 0;
}

void LoadSettings() {
    PCWSTR fingers = Wh_GetStringSetting(L"fingers");
    g_settings.fingers = wcscmp(fingers, L"2") == 0   ? 2
                         : wcscmp(fingers, L"4") == 0 ? 4
                                                      : 3;
    Wh_FreeStringSetting(fingers);

    PCWSTR mode = Wh_GetStringSetting(L"mode");
    g_settings.dragMode = wcscmp(mode, L"drag") == 0;
    Wh_FreeStringSetting(mode);

    PCWSTR noDragAction = Wh_GetStringSetting(L"noDragAction");
    g_settings.fireOnNoDrag = wcscmp(noDragAction, L"default") == 0;
    Wh_FreeStringSetting(noDragAction);

    PCWSTR acceleration = Wh_GetStringSetting(L"acceleration");
    g_settings.acceleration = _wcsicmp(acceleration, L"none") == 0     ? 0
                              : _wcsicmp(acceleration, L"low") == 0    ? 75
                              : _wcsicmp(acceleration, L"high") == 0   ? 250
                                                                       : 150;
    Wh_FreeStringSetting(acceleration);

    g_settings.doubleTapDelay =
        std::clamp(Wh_GetIntSetting(L"doubleTapDelay"), 100, 1000);
    g_settings.takeOverTap = Wh_GetIntSetting(L"takeOverTap");
    g_settings.startDistance =
        std::clamp(Wh_GetIntSetting(L"startDistance"), 1, 500);
    g_settings.speed = std::clamp(Wh_GetIntSetting(L"speed"), 10, 1000);
    g_settings.releaseDelay =
        std::clamp(Wh_GetIntSetting(L"releaseDelay"), 0, 5000);
    g_settings.activate = Wh_GetIntSetting(L"activate");

    std::vector<std::wstring> excludedPrograms;
    for (int i = 0;; i++) {
        PCWSTR program = Wh_GetStringSetting(L"excludedPrograms[%d]", i);
        bool hasValue = *program;
        if (hasValue) {
            excludedPrograms.push_back(program);
        }
        Wh_FreeStringSetting(program);
        if (!hasValue) {
            break;
        }
    }

    std::lock_guard<std::mutex> guard(g_excludedProgramsMutex);
    g_excludedPrograms = std::move(excludedPrograms);
}

BOOL WhTool_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (g_stopEvent) {
        g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    }

    if (!g_thread) {
        Wh_Log(L"Can't start the touchpad thread: %u", GetLastError());
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();
}

void WhTool_ModUninit() {
    Wh_Log(L">");

    SetEvent(g_stopEvent);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;

    CloseHandle(g_stopEvent);
    g_stopEvent = nullptr;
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

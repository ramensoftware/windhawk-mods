// ==WindhawkMod==
// @id              screen-edge-actions
// @name            Screen Edge Actions
// @description     Assign mouse-wheel and middle-click actions to the edges and corners of your screens. Adjust volume, control media, navigate windows, or launch applications, folders, and shortcuts.
// @version         1.0.1
// @author          nami
// @github          https://github.com/nakunakumanami-design
// @include         windhawk.exe
// @include         windhawk-mod.exe
// @include         windhawk-mod-uiaccess.exe
// @compilerOptions -lshell32 -lole32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Screen Edge Actions

Assign mouse-wheel and middle-click actions to the edges and corners of your screens.
Adjust volume, control media, navigate windows, or launch applications, folders, and shortcuts.

## Setup

1. Open **Settings** and expand an edge or corner.
2. Assign **Wheel up**, **Wheel down**, and **Middle-click** actions.
3. For **Open target**, select an application, file, folder, or shortcut.
4. Apply the settings.

Unassigned triggers leave normal mouse behavior unchanged.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- General:
    - EdgeWidth: 12
      $name: Edge width (px)
      #! $min: 1
      #! $max: 100
    - CornerSize: 64
      $name: Corner priority size (px)
      #! $min: 1
      #! $max: 300
    - RequireCtrl: false
      $name: Require Ctrl to trigger
  $name: General
  $description: Edge sensitivity and activation
- TopLeft:
    - Up: none
      $name: Wheel up
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Down: none
      $name: Wheel down
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Middle: none
      $name: Middle-click
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Launcher:
        - Target: ''
          $name: Application, file, folder or shortcut
          #! $format: filePath
        - Arguments: ''
          $name: Optional launch arguments
      $name: Launch target
      $description: Used when any trigger above is set to Open target
  $name: Top-left corner
- TopEdge:
    - Up: none
      $name: Wheel up
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Down: none
      $name: Wheel down
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Middle: none
      $name: Middle-click
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Launcher:
        - Target: ''
          $name: Application, file, folder or shortcut
          #! $format: filePath
        - Arguments: ''
          $name: Optional launch arguments
      $name: Launch target
      $description: Used when any trigger above is set to Open target
  $name: Top edge
- TopRight:
    - Up: none
      $name: Wheel up
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Down: none
      $name: Wheel down
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Middle: none
      $name: Middle-click
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Launcher:
        - Target: ''
          $name: Application, file, folder or shortcut
          #! $format: filePath
        - Arguments: ''
          $name: Optional launch arguments
      $name: Launch target
      $description: Used when any trigger above is set to Open target
  $name: Top-right corner
- LeftEdge:
    - Up: none
      $name: Wheel up
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Down: none
      $name: Wheel down
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Middle: none
      $name: Middle-click
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Launcher:
        - Target: ''
          $name: Application, file, folder or shortcut
          #! $format: filePath
        - Arguments: ''
          $name: Optional launch arguments
      $name: Launch target
      $description: Used when any trigger above is set to Open target
  $name: Left edge
- RightEdge:
    - Up: none
      $name: Wheel up
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Down: none
      $name: Wheel down
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Middle: none
      $name: Middle-click
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Launcher:
        - Target: ''
          $name: Application, file, folder or shortcut
          #! $format: filePath
        - Arguments: ''
          $name: Optional launch arguments
      $name: Launch target
      $description: Used when any trigger above is set to Open target
  $name: Right edge
- BottomLeft:
    - Up: none
      $name: Wheel up
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Down: none
      $name: Wheel down
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Middle: none
      $name: Middle-click
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Launcher:
        - Target: ''
          $name: Application, file, folder or shortcut
          #! $format: filePath
        - Arguments: ''
          $name: Optional launch arguments
      $name: Launch target
      $description: Used when any trigger above is set to Open target
  $name: Bottom-left corner
- BottomEdge:
    - Up: none
      $name: Wheel up
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Down: none
      $name: Wheel down
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Middle: none
      $name: Middle-click
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Launcher:
        - Target: ''
          $name: Application, file, folder or shortcut
          #! $format: filePath
        - Arguments: ''
          $name: Optional launch arguments
      $name: Launch target
      $description: Used when any trigger above is set to Open target
  $name: Bottom edge
- BottomRight:
    - Up: none
      $name: Wheel up
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Down: none
      $name: Wheel down
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Middle: none
      $name: Middle-click
      $options:
        - none: Disabled
        - volumeup: Volume up
        - volumedown: Volume down
        - mute: Mute / unmute
        - playpause: Play / pause
        - next: Next track
        - previous: Previous track
        - desktopleft: Switch desktop left
        - desktopright: Switch desktop right
        - tabprevious: Previous tab
        - tabnext: Next tab
        - pageup: Page up
        - pagedown: Page down
        - launch: Open target
    - Launcher:
        - Target: ''
          $name: Application, file, folder or shortcut
          #! $format: filePath
        - Arguments: ''
          $name: Optional launch arguments
      $name: Launch target
      $description: Used when any trigger above is set to Open target
  $name: Bottom-right corner
*/
// ==/WindhawkModSettings==

#include <windows.h>
// Windhawk 2.x provides the native tool host. Older compilers use the
// official Windhawk 1.x launcher implementation at the end of this file.
#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#define SEA_NATIVE_TOOL 1
#else
#define SEA_NATIVE_TOOL 0
#include <cwchar>
#include <cstdio>
#endif
#include <array>
#include <string>
#include <shellapi.h>
#include <objbase.h>
#include <memory>
#include <new>

namespace {

enum class Action {
    None, VolumeUp, VolumeDown, Mute, PlayPause, Next, Previous,
    DesktopLeft, DesktopRight, TabPrevious, TabNext, PageUp, PageDown, Launch
};
enum Zone { TopLeft, Top, TopRight, Left, Right, BottomLeft, Bottom, BottomRight, ZoneCount };

struct Configuration {
    int edgeWidth = 12;
    int cornerSize = 64;
    bool requireCtrl = false;
    std::array<Action, ZoneCount> wheelUp{};
    std::array<Action, ZoneCount> wheelDown{};
    std::array<Action, ZoneCount> middle{};
    std::array<std::wstring, ZoneCount> targets{};
    std::array<std::wstring, ZoneCount> arguments{};
};

Configuration g_config;
HANDLE g_thread = nullptr;
HANDLE g_ready = nullptr;
DWORD g_threadId = 0;
HANDLE g_launcherThread = nullptr;
HANDLE g_launcherReady = nullptr;
DWORD g_launcherThreadId = 0;
bool g_launcherInitialized = false;
HHOOK g_hook = nullptr;
bool g_hookInstalled = false;
bool g_swallowMiddleUp = false;
constexpr UINT kLaunchMessage = WM_APP + 174;
constexpr UINT kReloadSettingsMessage = WM_APP + 176;
struct LaunchRequest {
    std::wstring target;
    std::wstring args;
};


std::wstring ReadText(const std::wstring& name) {
    PCWSTR value = Wh_GetStringSetting(name.c_str());
    std::wstring result = value ? value : L"";
    if (value) Wh_FreeStringSetting(value);
    return result;
}

Action ReadAction(const std::wstring& name) {
    std::wstring value = ReadText(name);
    struct Choice { PCWSTR name; Action action; };
    static constexpr Choice choices[] = {
        {L"volumeup", Action::VolumeUp}, {L"volumedown", Action::VolumeDown},
        {L"mute", Action::Mute}, {L"playpause", Action::PlayPause},
        {L"next", Action::Next}, {L"previous", Action::Previous},
        {L"desktopleft", Action::DesktopLeft},
        {L"desktopright", Action::DesktopRight},
        {L"tabprevious", Action::TabPrevious}, {L"tabnext", Action::TabNext},
        {L"pageup", Action::PageUp}, {L"pagedown", Action::PageDown},
        {L"launch", Action::Launch}
    };
    for (const auto& choice : choices) {
        if (_wcsicmp(value.c_str(), choice.name) == 0) return choice.action;
    }
    return Action::None;
}

void LoadSettings() {
    auto clamp = [](int v, int lo, int hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    };
    g_config.edgeWidth = clamp(Wh_GetIntSetting(L"General.EdgeWidth"), 1, 100);
    g_config.cornerSize = clamp(Wh_GetIntSetting(L"General.CornerSize"), 1, 300);
    g_config.requireCtrl = Wh_GetIntSetting(L"General.RequireCtrl") != 0;
    constexpr PCWSTR names[ZoneCount] = {
        L"TopLeft", L"TopEdge", L"TopRight", L"LeftEdge",
        L"RightEdge", L"BottomLeft", L"BottomEdge", L"BottomRight"
    };
    for (int i = 0; i < ZoneCount; ++i) {
        std::wstring base(names[i]);
        g_config.wheelUp[i] = ReadAction(base + L".Up");
        g_config.wheelDown[i] = ReadAction(base + L".Down");
        g_config.middle[i] = ReadAction(base + L".Middle");
        g_config.targets[i] = ReadText(base + L".Launcher.Target");
        g_config.arguments[i] = ReadText(base + L".Launcher.Arguments");
    }
}

Zone WhichZone(POINT pt) {
    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(monitor, &info)) return ZoneCount;
    const RECT& r = info.rcMonitor;
    // Reject coordinates not on a monitor (including virtual desktop gaps).
    if (pt.x < r.left || pt.x >= r.right ||
        pt.y < r.top || pt.y >= r.bottom) return ZoneCount;

    const int c = g_config.cornerSize;
    const bool nearLeftCorner = pt.x - r.left < c;
    const bool nearRightCorner = r.right - 1 - pt.x < c;
    const bool nearTopCorner = pt.y - r.top < c;
    const bool nearBottomCorner = r.bottom - 1 - pt.y < c;
    const int e = g_config.edgeWidth;
    const bool onLeft = pt.x - r.left < e;
    const bool onRight = r.right - 1 - pt.x < e;
    const bool onTop = pt.y - r.top < e;
    const bool onBottom = r.bottom - 1 - pt.y < e;

    // Corners activate only at a physical screen boundary, not in a
    // broad square floating away from both adjacent screen edges.
    if ((onTop || onLeft) && nearTopCorner && nearLeftCorner) return TopLeft;
    if ((onTop || onRight) && nearTopCorner && nearRightCorner) return TopRight;
    if ((onBottom || onLeft) && nearBottomCorner && nearLeftCorner) return BottomLeft;
    if ((onBottom || onRight) && nearBottomCorner && nearRightCorner) return BottomRight;
    if (onTop) return Top;
    if (onBottom) return Bottom;
    if (onLeft) return Left;
    if (onRight) return Right;
    return ZoneCount;
}

bool SendChord(WORD first, WORD second, bool shift) {
    // Key-down and key-up are emitted in one atomic SendInput batch.
    INPUT in[8]{};
    UINT n = 0;
    auto add = [&](WORD key, bool up) {
        INPUT& x = in[n++];
        x.type = INPUT_KEYBOARD;
        x.ki.wVk = key;
        x.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
    };
    add(first, false);
    if (shift) add(VK_SHIFT, false);
    add(second, false);
    add(second, true);
    if (shift) add(VK_SHIFT, true);
    add(first, true);
    return SendInput(n, in, sizeof(INPUT)) == n;
}

bool SendMediaKey(WORD key) {
    INPUT events[2]{};
    for (auto& ev : events) {
        ev.type = INPUT_KEYBOARD;
        ev.ki.wVk = key;
    }
    events[1].ki.dwFlags = KEYEVENTF_KEYUP;
    return SendInput(2, events, sizeof(INPUT)) == 2;
}

bool SendDesktop(bool left) {
    INPUT events[6]{};
    WORD keys[3] = {VK_LWIN, VK_CONTROL,
                    static_cast<WORD>(left ? VK_LEFT : VK_RIGHT)};
    for (int i = 0; i < 3; ++i) {
        events[i].type = INPUT_KEYBOARD;
        events[i].ki.wVk = keys[i];
        events[5-i].type = INPUT_KEYBOARD;
        events[5-i].ki.wVk = keys[i];
        events[5-i].ki.dwFlags = KEYEVENTF_KEYUP;
    }
    return SendInput(6, events, sizeof(INPUT)) == 6;
}

std::wstring ExpandEnv(const std::wstring& value) {
    DWORD required = ExpandEnvironmentStringsW(value.c_str(), nullptr, 0);
    if (required == 0 || required > 32768) return value;
    std::wstring expanded(required, L'\0');
    DWORD written = ExpandEnvironmentStringsW(value.c_str(), &expanded[0], required);
    if (written == 0 || written > required) return value;
    expanded.resize(written - 1);
    return expanded;
}

void LaunchTarget(const std::wstring& rawTarget, const std::wstring& rawArgs) {
    const std::wstring target = ExpandEnv(rawTarget);
    const std::wstring args = ExpandEnv(rawArgs);
    if (target.empty()) return;
    HINSTANCE result = ShellExecuteW(nullptr, L"open", target.c_str(),
                                     args.empty() ? nullptr : args.c_str(),
                                     nullptr, SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(result) <= 32) {
        Wh_Log(L"Screen Edge Actions: unable to open target (code %lld)",
               static_cast<long long>(reinterpret_cast<INT_PTR>(result)));
    }
}

DWORD WINAPI LauncherThread(LPVOID) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED |
                                         COINIT_DISABLE_OLE1DDE);
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_launcherInitialized = SUCCEEDED(hr);
    if (g_launcherReady) SetEvent(g_launcherReady);
    // ShellExecute supports a limited set of operations even without COM, but
    // avoid using it in a partially initialized launcher.
    if (FAILED(hr)) {
        Wh_Log(L"Screen Edge Actions: launcher COM initialization failed (0x%08lx)",
               static_cast<unsigned long>(hr));
        return 1;
    }
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == kLaunchMessage) {
            std::unique_ptr<LaunchRequest> request(
                reinterpret_cast<LaunchRequest*>(msg.lParam));
            if (request) LaunchTarget(request->target, request->args);
        }
    }
    CoUninitialize();
    return 0;
}

Action AssignedAction(Zone zone, bool wheel, bool up) {
    return wheel ? (up ? g_config.wheelUp[zone] : g_config.wheelDown[zone])
                 : g_config.middle[zone];
}

bool DoAction(Zone zone, Action action) {
    switch (action) {
    case Action::None: return false;
    case Action::VolumeUp:
    case Action::VolumeDown:
    case Action::Mute: {
        WORD key = action == Action::VolumeUp ? VK_VOLUME_UP :
                   action == Action::VolumeDown ? VK_VOLUME_DOWN : VK_VOLUME_MUTE;
        return SendMediaKey(key);
    }
    case Action::PlayPause: return SendMediaKey(VK_MEDIA_PLAY_PAUSE);
    case Action::Next: return SendMediaKey(VK_MEDIA_NEXT_TRACK);
    case Action::Previous: return SendMediaKey(VK_MEDIA_PREV_TRACK);
    case Action::DesktopLeft: return SendDesktop(true);
    case Action::DesktopRight: return SendDesktop(false);
    case Action::TabPrevious: return SendChord(VK_CONTROL, VK_TAB, true);
    case Action::TabNext: return SendChord(VK_CONTROL, VK_TAB, false);
    case Action::PageUp: return SendMediaKey(VK_PRIOR);
    case Action::PageDown: return SendMediaKey(VK_NEXT);
    case Action::Launch: {
        if (g_config.targets[zone].empty() || !g_launcherThread) return false;
        auto request = std::unique_ptr<LaunchRequest>(new (std::nothrow)
            LaunchRequest{g_config.targets[zone], g_config.arguments[zone]});
        if (!request) return false;
        if (!PostThreadMessageW(g_launcherThreadId, kLaunchMessage, 0,
                                reinterpret_cast<LPARAM>(request.get()))) {
            return false;
        }
        request.release();
        return true;
    }
    }
    return false;
}

LRESULT CALLBACK MouseHook(int code, WPARAM wParam, LPARAM lParam) {
    if (code != HC_ACTION || !lParam) {
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }
    const auto* ev = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
    if (wParam == WM_MBUTTONUP && g_swallowMiddleUp) {
        g_swallowMiddleUp = false;
        return 1;
    }
    if (ev->flags & LLMHF_INJECTED) {
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }
    if (wParam != WM_MOUSEWHEEL && wParam != WM_MBUTTONDOWN) {
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }
    if (g_config.requireCtrl && !(GetAsyncKeyState(VK_CONTROL) & 0x8000)) {
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }
    Zone zone = WhichZone(ev->pt);
    if (zone == ZoneCount) {
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }
    if (wParam == WM_MOUSEWHEEL) {
        SHORT delta = static_cast<SHORT>(HIWORD(ev->mouseData));
        if (delta != 0 && DoAction(zone, AssignedAction(zone, true, delta > 0))) {
            return 1;
        }
    } else if (wParam == WM_MBUTTONDOWN && !g_swallowMiddleUp) {
        if (DoAction(zone, AssignedAction(zone, false, false))) {
            g_swallowMiddleUp = true;
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

DWORD WINAPI HookThread(LPVOID) {
    // Create message queue before publishing thread readiness.
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&MouseHook), &module)) {
        if (g_ready) SetEvent(g_ready);
        return 1;
    }
    g_hook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook, module, 0);
    g_hookInstalled = (g_hook != nullptr);
    if (g_ready) SetEvent(g_ready);
    if (!g_hook) {
        Wh_Log(L"Screen Edge Actions: SetWindowsHookEx failed: %lu", GetLastError());
        return 1;
    }
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == kReloadSettingsMessage) {
            LoadSettings();
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    UnhookWindowsHookEx(g_hook);
    g_hook = nullptr;
    return 0;
}

} // namespace

BOOL WhTool_ModInit() {
    LoadSettings();
    g_launcherInitialized = false;
    g_launcherReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_launcherReady) return FALSE;
    g_launcherThread = CreateThread(nullptr, 0, LauncherThread, nullptr, 0,
                                    &g_launcherThreadId);
    if (!g_launcherThread) {
        CloseHandle(g_launcherReady);
        g_launcherReady = nullptr;
        return FALSE;
    }
    WaitForSingleObject(g_launcherReady, INFINITE);
    CloseHandle(g_launcherReady);
    g_launcherReady = nullptr;
    if (!g_launcherInitialized) {
        WaitForSingleObject(g_launcherThread, INFINITE);
        CloseHandle(g_launcherThread);
        g_launcherThread = nullptr;
        return FALSE;
    }
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_ready) {
        g_hookInstalled = false;
        g_thread = CreateThread(nullptr, 0, HookThread, nullptr, 0, &g_threadId);
    }
    if (!g_thread) {
        if (g_ready) CloseHandle(g_ready);
        g_ready = nullptr;
        PostThreadMessageW(g_launcherThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_launcherThread, INFINITE);
        CloseHandle(g_launcherThread);
        g_launcherThread = nullptr;
        return FALSE;
    }
    WaitForSingleObject(g_ready, INFINITE);
    CloseHandle(g_ready);
    g_ready = nullptr;
    if (!g_hookInstalled) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
        PostThreadMessageW(g_launcherThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_launcherThread, INFINITE);
        CloseHandle(g_launcherThread);
        g_launcherThread = nullptr;
        return FALSE;
    }
    Wh_Log(L"Screen Edge Actions: mouse hook thread running");
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    // Executed on the host's management thread. The hook thread owns g_config.
    if (g_thread) PostThreadMessageW(g_threadId, kReloadSettingsMessage, 0, 0);
}

void WhTool_ModUninit() {
    if (g_thread) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_launcherThread) {
        PostThreadMessageW(g_launcherThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_launcherThread, INFINITE);
        CloseHandle(g_launcherThread);
        g_launcherThread = nullptr;
    }
    Wh_Log(L"Screen Edge Actions: stopped");
}

#if !SEA_NATIVE_TOOL
// Windhawk 1.x tool launcher. Windhawk 2.x uses windhawk_tool_mod.h instead.
// Based on Windhawk's official "Mods as tools" compatibility implementation.
// This legacy host does not provide UIAccess for elevated-window input.


bool g_isToolModProcessLauncher = false;
HANDLE g_toolModProcessMutex = nullptr;

void WINAPI EntryPoint_Hook() {
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool excluded = false;
    bool toolProcess = false;
    bool currentToolProcess = false;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return FALSE;
    for (int i = 1; i < argc; ++i) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            excluded = true;
            break;
        }
    }
    for (int i = 1; i < argc - 1; ++i) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            toolProcess = true;
            currentToolProcess = wcscmp(argv[i + 1], WH_MOD_ID) == 0;
            break;
        }
    }
    LocalFree(argv);
    if (excluded) return FALSE;

    if (currentToolProcess) {
        g_toolModProcessMutex = CreateMutexW(nullptr, TRUE,
                                             L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Screen Edge Actions: tool already running or mutex failed");
            ExitProcess(1);
        }
        if (!WhTool_ModInit()) ExitProcess(1);

        auto* dosHeader = reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
        auto* ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(
            reinterpret_cast<BYTE*>(dosHeader) + dosHeader->e_lfanew);
        DWORD rva = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = reinterpret_cast<BYTE*>(dosHeader) + rva;
        Wh_SetFunctionHook(entryPoint, reinterpret_cast<void*>(EntryPoint_Hook),
                           nullptr);
        return TRUE;
    }
    if (toolProcess) return FALSE;
    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) return;

    WCHAR exePath[MAX_PATH]{};
    DWORD size = GetModuleFileNameW(nullptr, exePath, ARRAYSIZE(exePath));
    if (size == 0 || size >= ARRAYSIZE(exePath)) {
        Wh_Log(L"Screen Edge Actions: GetModuleFileName failed");
        return;
    }
    WCHAR cmdLine[MAX_PATH + 100]{};
    if (swprintf_s(cmdLine, L"\"%s\" -tool-mod \"%s\"", exePath,
                   WH_MOD_ID) < 0) {
        return;
    }

    HMODULE kernel = GetModuleHandleW(L"kernelbase.dll");
    if (!kernel) kernel = GetModuleHandleW(L"kernel32.dll");
    if (!kernel) return;
    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        WINBOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW,
        LPPROCESS_INFORMATION, PHANDLE);
    auto createProcessInternal = reinterpret_cast<CreateProcessInternalW_t>(
        GetProcAddress(kernel, "CreateProcessInternalW"));
    if (!createProcessInternal) {
        Wh_Log(L"Screen Edge Actions: CreateProcessInternalW unavailable");
        return;
    }
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi{};
    if (!createProcessInternal(nullptr, exePath, cmdLine, nullptr, nullptr,
                               FALSE, NORMAL_PRIORITY_CLASS, nullptr, nullptr,
                               &si, &pi, nullptr)) {
        Wh_Log(L"Screen Edge Actions: legacy tool creation failed");
        return;
    }
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (!g_isToolModProcessLauncher) WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) return;
    WhTool_ModUninit();
    ExitProcess(0);
}
#endif

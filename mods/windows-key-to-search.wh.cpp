// ==WindhawkMod==
// @id              windows-key-to-search
// @name            Windows Key to Search
// @description     Open Windows Search when either Windows key is tapped.
// @version         1.3
// @author          Tyler
// @github          https://github.com/snowtyler
// @include         windhawk.exe
// @include         windhawk-mod.exe
// @include         windhawk-mod-uiaccess.exe
// @compilerOptions -luser32 -lshell32 -ladvapi32 -lole32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows Key to Search

Tap either Windows key to open Search instead of Start, and tap again to
close it. This works even when the taskbar Search button is hidden.

Keys typed right after the tap are held back and delivered to Search once it
has focus, so fast typing isn't lost. If Search doesn't open within 1.5
seconds, they go to the current window instead.

Windows-key shortcuts (Win+E, Win+R, Win+Shift+S, etc.) work normally, and so
do other tools that use the Windows key, such as PowerToys Keyboard Manager
remaps and Win+drag in AltSnap.

On the Windows 11 taskbar, the taskbar appears alongside Search, even over
fullscreen apps. This relies on an internal Windows message and may break in
future Windows versions; it can be turned off in the settings. It isn't used
on Windows 10 or with a restored Windows 10 taskbar (e.g. ExplorerPatcher).

Thanks to [Asteski](https://github.com/Asteski) for the idea of opening Search
through the taskbar's Search command instead of simulating Win+S.

## Administrator windows

- **Windhawk 2.0 alpha 4+:** works in administrator windows automatically.
- **Windhawk 1.7.3:** administrator windows keep normal Windows-key behavior
  unless you enable **Support administrator windows on Windhawk 1.7.3**. That
  option shows a UAC prompt at sign-in and after enabling or updating the mod.

## Limitations

- Doesn't work on secure desktops such as the UAC prompt.
- Search is opened with the taskbar's internal Search command, the one
  Windows' own `Shell.Application.SearchCommand` uses. It's the same on
  Windows 10 and 11, but a future Windows version could change it.
- Third-party and patched taskbars (e.g. RetroBar, StartAllBack,
  ExplorerPatcher) aren't supported. The mod may work with them, but problems
  specific to them may not be fixed.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showTaskbarWithSearch: true
  $name: Show the taskbar with Search
  $description: >-
    Show the taskbar alongside Search, including over fullscreen apps. Windows 11
    taskbar only.
- supportAdministratorWindows: false
  $name: Support administrator windows on Windhawk 1.7.3
  $description: >-
    Run as administrator so the mod works in administrator windows. Shows a UAC
    prompt at sign-in. Re-enable the mod after changing. Not needed on
    Windhawk 2.0.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <atomic>
#include <cwchar>

namespace {
constexpr ULONG_PTR kInputTag = 0x57485352;
constexpr UINT kOpenSearchMessage = WM_APP + 1;
// Posted when a Win key goes down or up, so the hook thread installs the
// mouse hook only while a Win key is held.
constexpr UINT kSyncMouseHookMessage = WM_APP + 2;
HANDLE g_thread;
HANDLE g_ready;
DWORD g_threadId;
bool g_hooksInstalled;
bool g_hasElevatedInputAccess;
bool g_canRemapForeground;
HWND g_cachedForeground;
HANDLE g_elevationThread;
HANDLE g_elevationThreadDone;
bool g_keys[256];
bool g_tap[2];
bool g_shortcutUsed[2];
// Event time of each Win key's last fresh press, to spot a Start button.
DWORD g_winDownTime[2];
// RetroBar's Start button (ManagedShell's ShellKeyCombo(LWIN, LWIN)) sends
// Win down twice in one SendInput batch, then Win up twice. Physical repeats
// are never injected, and remapped keys (PowerToys) only repeat after the
// keyboard repeat delay (250 ms or more), so an injected repeat this soon is
// a Start button: let it open Start rather than Search, whose window couldn't
// take the foreground from the just-clicked button anyway.
constexpr DWORD kStartButtonRepeatMs = 50;
// After a tap that opens Search, keys are held until Search has focus (or
// 1.5 s pass) and then replayed. Hook thread only.
struct BufferedKey {
    WORD vk;
    WORD scan;
    bool extended;
    bool up;
    // Another app's injected key, replayed as it arrived (see FlushTypeAhead).
    bool injected = false;
    ULONG_PTR extraInfo = 0;
};
constexpr UINT kTypeAheadCapacity = 64;
bool g_typeAheadActive;
ULONGLONG g_typeAheadDeadline;
UINT_PTR g_typeAheadTimer;
UINT g_typeAheadCount;
BufferedKey g_typeAheadKeys[kTypeAheadCapacity];
// TrayUI::WndProc forwards this to CTaskBand::_HandleSearchVisibilityChange,
// updates the Search monitor, unhides the tray, and resets its z-order.
// Verified in Windows 11 Taskbar.dll; lParam is an HMONITOR, not a pointer.
constexpr UINT kTaskbarSearchVisibility = WM_USER + 0x1D1;
UINT_PTR g_taskbarTimer;
HWND g_taskbarWindow;
HWND g_taskbarSearchWindow;
std::atomic<bool> g_showTaskbar{true};
ULONGLONG g_taskbarDeadline;
bool g_taskbarNotified;
HWND g_lastSearchCandidate;

void EndTaskbarReveal() {
    if (g_taskbarTimer) {
        KillTimer(nullptr, g_taskbarTimer);
        g_taskbarTimer = 0;
    }
    if (g_taskbarNotified) {
        if (!PostMessageW(g_taskbarWindow, kTaskbarSearchVisibility, FALSE, 0)) {
            Wh_Log(L"Could not clear taskbar Search visibility (error %lu)", GetLastError());
        }
    }
    g_taskbarWindow = nullptr;
    g_taskbarSearchWindow = nullptr;
    g_taskbarNotified = false;
}

// Recognizes Search by process and class. Ambiguous on its own: newer builds
// host Search in ShellHost.exe and Start in SearchHost.exe (Search's process
// on older builds), and the new Run dialog uses Search's ShellHost frame
// class. IsSearchWindow narrows this to the window Search actually uses.
bool LooksLikeSearchWindow(HWND window) {
    DWORD pid = 0;
    WCHAR className[64] = {};
    GetClassNameW(window, className, ARRAYSIZE(className));
    const bool logCandidate = window != g_lastSearchCandidate;
    g_lastSearchCandidate = window;
    if (!GetWindowThreadProcessId(window, &pid)) {
        if (logCandidate) {
            Wh_Log(L"Foreground window: no process (error %lu)", GetLastError());
        }
        return false;
    }
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        if (logCandidate) {
            Wh_Log(L"Foreground window: HWND=%p, class=%s, PID=%lu; process query denied (error %lu)",
                   window, className, pid, GetLastError());
        }
        return false;
    }
    WCHAR path[MAX_PATH];
    DWORD length = ARRAYSIZE(path);
    const BOOL read = QueryFullProcessImageNameW(process, 0, path, &length);
    const DWORD error = read ? ERROR_SUCCESS : GetLastError();
    CloseHandle(process);
    if (!read) {
        if (logCandidate) {
            Wh_Log(L"Foreground window: HWND=%p, class=%s, PID=%lu; path query failed (error %lu)",
                   window, className, pid, error);
        }
        return false;
    }
    const WCHAR* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    if (logCandidate) {
        Wh_Log(L"Foreground window: HWND=%p, class=%s, PID=%lu, process=%s",
               window, className, pid, name);
    }
    // Newer Windows 11 builds host Search in ShellHost.exe. It also hosts
    // other shell flyouts, so require its frame class. This runs on every tap
    // (to choose between Escape and opening Search) and while tracking the
    // taskbar after our own Search request.
    if (_wcsicmp(name, L"ShellHost.exe") == 0) {
        return wcscmp(className, L"ShellUXFrameWindowClass") == 0;
    }
    return _wcsicmp(name, L"SearchHost.exe") == 0 ||
           _wcsicmp(name, L"SearchApp.exe") == 0 ||
           _wcsicmp(name, L"SearchUI.exe") == 0;
}

// The window that took the foreground after our last Search command, if it
// looks like Search. Search keeps that window (hidden) between uses, so it
// identifies Search from then on, and Start or the Run dialog no longer count.
// Until a Search command has been seen to open it, LooksLikeSearchWindow
// decides. Hook thread only.
HWND g_searchWindow;
HWND g_searchLearnExclude;
ULONGLONG g_searchLearnUntil;

// Runs after a Search command, on foreground changes and Search checks.
void LearnSearchWindow() {
    if (!g_searchLearnUntil) {
        return;
    }
    if (GetTickCount64() >= g_searchLearnUntil) {
        g_searchLearnUntil = 0;
        return;
    }
    HWND foreground = GetForegroundWindow();
    // The window in front when we asked (e.g. Start) isn't Search.
    if (foreground == g_searchLearnExclude || !LooksLikeSearchWindow(foreground)) {
        return;
    }
    g_searchLearnUntil = 0;
    if (foreground != g_searchWindow) {
        g_searchWindow = foreground;
        Wh_Log(L"Search window: HWND=%p", foreground);
    }
}

bool IsSearchWindow(HWND window) {
    LearnSearchWindow();
    const bool looksLike = LooksLikeSearchWindow(window);  // Also logs.
    if (g_searchWindow && !IsWindow(g_searchWindow)) {
        g_searchWindow = nullptr;  // Search's host restarted: learn again.
    }
    return g_searchWindow ? window == g_searchWindow : looksLike;
}

void CheckTaskbarReveal() {
    if (!g_taskbarTimer) {
        return;
    }
    HWND foreground = GetForegroundWindow();
    if (g_taskbarSearchWindow && foreground == g_taskbarSearchWindow) {
        return;
    }
    if (IsSearchWindow(foreground)) {
        g_taskbarSearchWindow = foreground;
        // Search can open on a monitor other than the former fullscreen app.
        HMONITOR monitor = MonitorFromWindow(foreground, MONITOR_DEFAULTTONEAREST);
        if (!monitor ||
            !PostMessageW(g_taskbarWindow, kTaskbarSearchVisibility, TRUE,
                          reinterpret_cast<LPARAM>(monitor))) {
            Wh_Log(L"Could not notify taskbar of Search visibility (error %lu)", GetLastError());
            EndTaskbarReveal();
            return;
        }
        g_taskbarNotified = true;
        Wh_Log(L"Notified taskbar: Search visible on monitor %p", monitor);
    } else if (g_taskbarNotified || GetTickCount64() >= g_taskbarDeadline) {
        if (!g_taskbarNotified) {
            Wh_Log(L"Search visibility request expired without finding the Search foreground window");
        }
        EndTaskbarReveal();
    }
}

// Taskbar replacements such as RetroBar (ManagedShell) create their own
// topmost Shell_TrayWnd to receive tray icons, and FindWindow returns
// whichever is highest. Prefer the one in the desktop's process (Explorer),
// falling back to the first found when Explorer isn't the shell.
HWND FindExplorerTaskbar() {
    DWORD shellProcess = 0;
    if (HWND shell = GetShellWindow()) {
        GetWindowThreadProcessId(shell, &shellProcess);
    }
    HWND first = nullptr;
    HWND window = nullptr;
    while ((window = FindWindowExW(nullptr, window, L"Shell_TrayWnd", nullptr))) {
        DWORD process = 0;
        if (shellProcess && GetWindowThreadProcessId(window, &process) &&
            process == shellProcess) {
            return window;
        }
        if (!first) {
            first = window;
        }
    }
    return first;
}

void PrepareTaskbarReveal() {
    EndTaskbarReveal();
    if (!g_showTaskbar) {
        return;
    }
    // A tap while Search is open closes it; tracking would re-show the taskbar
    // until the closing Search window loses the foreground.
    if (IsSearchWindow(GetForegroundWindow())) {
        return;
    }
    // The primary tray forwards this notification to secondary taskbars too.
    HWND taskbar = FindExplorerTaskbar();
    // The message is only verified on the Windows 11 XAML taskbar, not on
    // Windows 10 or a restored Windows 10 taskbar (e.g. ExplorerPatcher).
    if (!taskbar ||
        !FindWindowExW(taskbar, nullptr,
                       L"Windows.UI.Composition.DesktopWindowContentBridge",
                       nullptr)) {
        Wh_Log(L"Taskbar Search visibility unavailable: no Windows 11 taskbar");
        return;
    }
    g_taskbarWindow = taskbar;
    g_taskbarDeadline = GetTickCount64() + 1500;
    g_taskbarTimer = SetTimer(nullptr, 0, 50, nullptr);
    if (!g_taskbarTimer) {
        Wh_Log(L"Could not start Search visibility tracking (error %lu)", GetLastError());
        EndTaskbarReveal();
    } else {
        Wh_Log(L"Tracking Search visibility for taskbar HWND=%p", taskbar);
    }
}

bool IsWindowsKey(DWORD vk) {
    return vk == VK_LWIN || vk == VK_RWIN;
}

bool IsModifierKey(DWORD vk) {
    return vk == VK_SHIFT || vk == VK_CONTROL || vk == VK_MENU ||
           vk == VK_LSHIFT || vk == VK_RSHIFT ||
           vk == VK_LCONTROL || vk == VK_RCONTROL ||
           vk == VK_LMENU || vk == VK_RMENU;
}

INPUT KeyboardInput(WORD vk, DWORD flags = 0, WORD scan = 0) {
    if (vk == VK_RCONTROL || vk == VK_RMENU || IsWindowsKey(vk)) {
        flags |= KEYEVENTF_EXTENDEDKEY;
    }
    INPUT input = {};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vk;
    input.ki.wScan = scan;
    input.ki.dwFlags = flags;
    input.ki.dwExtraInfo = kInputTag;
    return input;
}

// Pressed before a Win release to keep Start from opening. Chosen per release:
// - Sticky Keys on: 0xE8, an unassigned key. A modifier tap would latch under
//   Sticky Keys. Being no modifier, Sticky Keys ignores it, but browsers treat
//   it as keyboard use and show focus rings.
// - Pointer location on: RShift. A Ctrl tap would trigger "Show location of
//   pointer when I press the CTRL key".
// - Otherwise RCtrl. A bare Shift tap toggles Chinese IME (e.g. Microsoft
//   Pinyin) mode by default, and an Alt tap activates menu bars.
WORD MenuMaskKey() {
    STICKYKEYS sticky = {};
    sticky.cbSize = sizeof(sticky);
    if (SystemParametersInfoW(SPI_GETSTICKYKEYS, sizeof(sticky), &sticky, 0) &&
        (sticky.dwFlags & SKF_STICKYKEYSON)) {
        return 0xE8;
    }
    BOOL pointerLocation = FALSE;
    if (SystemParametersInfoW(SPI_GETMOUSESONAR, 0, &pointerLocation, 0) &&
        pointerLocation) {
        return VK_RSHIFT;
    }
    return VK_RCONTROL;
}

// Builds the swallowed Win release. The mask key goes down before it so Start
// doesn't open. If the mask key is already physically held, only its down is
// sent (it reads as an autorepeat) and no up, so the held key isn't released.
UINT MaskedWinRelease(INPUT* out, WORD vk) {
    UINT count = 0;
    const WORD mask = MenuMaskKey();
    out[count++] = KeyboardInput(mask);
    if (!g_keys[mask]) {
        out[count++] = KeyboardInput(mask, KEYEVENTF_KEYUP);
    }
    out[count++] = KeyboardInput(vk, KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP);
    return count;
}

bool Inject(INPUT* inputs, UINT count) {
    const UINT sent = SendInput(count, inputs, sizeof(INPUT));
    if (sent == count) {
        return true;
    }
    // Release any key-downs that made it into a partially accepted batch.
    INPUT releases[3 * (kTypeAheadCapacity + 1)] = {};
    UINT releaseCount = 0;
    for (UINT i = 0; i < sent; ++i) {
        if (!(inputs[i].ki.dwFlags & KEYEVENTF_KEYUP)) {
            if (IsWindowsKey(inputs[i].ki.wVk)) {
                const WORD mask = MenuMaskKey();
                releases[releaseCount++] = KeyboardInput(mask);
                releases[releaseCount++] = KeyboardInput(mask, KEYEVENTF_KEYUP);
            }
            releases[releaseCount] = inputs[i];
            releases[releaseCount++].ki.dwFlags |= KEYEVENTF_KEYUP;
        }
    }
    if (releaseCount) {
        SendInput(releaseCount, releases, sizeof(INPUT));
    }
    return false;
}

void StopTypeAhead() {
    if (g_typeAheadTimer) {
        KillTimer(nullptr, g_typeAheadTimer);
        g_typeAheadTimer = 0;
    }
    g_typeAheadActive = false;
    g_typeAheadCount = 0;
}

// Replays the held keys to whichever window is foreground, followed by an
// optional extra event, and stops holding keys. Stops first so that nothing
// sent here can be held again.
bool FlushTypeAhead(const wchar_t* reason, const BufferedKey* trailing = nullptr,
                    bool tagTrailing = true) {
    if (!g_typeAheadActive && !trailing) {
        return true;
    }
    INPUT inputs[kTypeAheadCapacity + 1];
    UINT count = 0;
    const auto add = [&](const BufferedKey& event, bool tag) {
        DWORD flags = event.up ? KEYEVENTF_KEYUP : 0;
        if (event.extended) {
            flags |= KEYEVENTF_EXTENDEDKEY;
        }
        if (event.vk == VK_PACKET) {
            // Text sent with KEYEVENTF_UNICODE reaches the hook as VK_PACKET
            // with the UTF-16 unit in the scan code; resend it as such.
            inputs[count] = KeyboardInput(
                0, (event.up ? KEYEVENTF_KEYUP : 0) | KEYEVENTF_UNICODE,
                event.scan);
        } else {
            inputs[count] = KeyboardInput(event.vk, flags, event.scan);
        }
        if (event.injected) {
            // Keep the sender's dwExtraInfo: remappers (PowerToys, AutoHotkey)
            // mark their output with it so their own hooks skip it, and would
            // remap it again if it carried our tag. The replay isn't held
            // again: type-ahead is already stopped, so it takes the injected
            // pass-through path in KeyboardProc.
            inputs[count].ki.dwExtraInfo = event.extraInfo;
        } else if (!tag) {
            inputs[count].ki.dwExtraInfo = 0;
        }
        ++count;
    };
    for (UINT i = 0; i < g_typeAheadCount; ++i) {
        add(g_typeAheadKeys[i], true);
    }
    const UINT held = count;
    if (trailing) {
        add(*trailing, tagTrailing);
    }
    StopTypeAhead();
    if (!count) {
        return true;
    }
    if (held) {
        Wh_Log(L"Type-ahead: replaying %u key events (%s)", held, reason);
    }
    return Inject(inputs, count);
}

void StartTypeAhead() {
    FlushTypeAhead(L"re-armed");
    g_typeAheadTimer = SetTimer(nullptr, 0, 50, nullptr);
    if (!g_typeAheadTimer) {
        Wh_Log(L"Could not start type-ahead (error %lu)", GetLastError());
        return;
    }
    g_typeAheadDeadline = GetTickCount64() + 1500;
    g_typeAheadActive = true;
}

// Holds a key event; false if it must pass through instead.
bool BufferTypeAhead(const KBDLLHOOKSTRUCT& key, bool up) {
    const BufferedKey event = {static_cast<WORD>(key.vkCode),
                               static_cast<WORD>(key.scanCode),
                               (key.flags & LLKHF_EXTENDED) != 0, up,
                               (key.flags & LLKHF_INJECTED) != 0,
                               key.dwExtraInfo};
    if (g_typeAheadCount == kTypeAheadCapacity) {
        return FlushTypeAhead(L"buffer full", &event);
    }
    if (GetTickCount64() >= g_typeAheadDeadline) {
        // The timer can lag behind a busy message queue.
        return FlushTypeAhead(L"timed out", &event);
    }
    g_typeAheadKeys[g_typeAheadCount++] = event;
    return true;
}

void CheckTypeAhead() {
    if (!g_typeAheadActive) {
        return;
    }
    if (IsSearchWindow(GetForegroundWindow())) {
        FlushTypeAhead(L"Search focused");
    } else if (GetTickCount64() >= g_typeAheadDeadline) {
        FlushTypeAhead(L"timed out");
    }
}

// What Shell.Application's SearchCommand does (shell32
// CShellDispatch::_TrayCommand): let the taskbar's process take the
// foreground, then post it WM_COMMAND 0x207. Done here directly so both go to
// Explorer's taskbar; shell32 uses FindWindow, which can pick a taskbar
// replacement's tray window instead and grant it the foreground. Opens Search
// whether or not the taskbar Search button is shown, and needs no COM or UI
// Automation (the Search button's Toggle, used up to 1.2, took 5-30 ms a tap).
constexpr WPARAM kTraySearchCommand = 0x207;

HRESULT TraySearchCommand() {
    HWND taskbar = FindExplorerTaskbar();
    if (!taskbar) {
        return HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
    }
    DWORD process = 0;
    if (GetWindowThreadProcessId(taskbar, &process)) {
        // Fails harmlessly when we may not set the foreground ourselves.
        AllowSetForegroundWindow(process);
    }
    if (!PostMessageW(taskbar, WM_COMMAND, kTraySearchCommand, 0)) {
        const DWORD error = GetLastError();
        return error ? HRESULT_FROM_WIN32(error) : E_FAIL;
    }
    return S_OK;
}

// Search's window stays in the foreground for a moment while it closes. A tap
// then means "open again", not another Escape (which could land in the window
// behind it), so the open waits until the closing window leaves the
// foreground. Hook thread only.
constexpr ULONGLONG kSearchClosingMs = 500;
HWND g_dismissedSearch;
ULONGLONG g_dismissedAt;
bool g_openPending;

void RequestSearch() {
    PrepareTaskbarReveal();
    // Posting never blocks, so this runs on the hook thread.
    const HRESULT hr = TraySearchCommand();
    if (SUCCEEDED(hr)) {
        g_searchLearnExclude = GetForegroundWindow();
        g_searchLearnUntil = GetTickCount64() + 1500;
    } else {
        Wh_Log(L"Search: could not send the taskbar Search command (0x%08X)", hr);
        EndTaskbarReveal();
        FlushTypeAhead(L"Search not opened");
    }
}

// Runs on foreground changes: opens Search once the closing one has left.
void CheckPendingOpen() {
    if (!g_dismissedSearch || GetForegroundWindow() == g_dismissedSearch) {
        return;
    }
    g_dismissedSearch = nullptr;
    if (!g_openPending) {
        return;
    }
    g_openPending = false;
    if (GetTickCount64() - g_dismissedAt >= 2 * kSearchClosingMs) {
        Wh_Log(L"Search: closed too late; not reopening");
        return;
    }
    Wh_Log(L"Search: reopening after it closed");
    StartTypeAhead();
    RequestSearch();
}

void OpenSearch() {
    // The Search command only opens Search, so a tap on focused Search closes
    // it with Escape instead.
    HWND foreground = GetForegroundWindow();
    if (IsSearchWindow(foreground)) {
        if (foreground == g_dismissedSearch &&
            GetTickCount64() - g_dismissedAt < kSearchClosingMs) {
            // Taps alternate: one while an open is pending cancels it.
            g_openPending = !g_openPending;
            // Wh_Log needs a literal format string.
            Wh_Log(L"Search: %s", g_openPending
                                      ? L"closing; reopening once it has"
                                      : L"reopen cancelled");
            FlushTypeAhead(L"Search closing");
            return;
        }
        INPUT escape[] = {
            KeyboardInput(VK_ESCAPE),
            KeyboardInput(VK_ESCAPE, KEYEVENTF_KEYUP),
        };
        if (Inject(escape, ARRAYSIZE(escape))) {
            EndTaskbarReveal();
            g_dismissedSearch = foreground;
            g_dismissedAt = GetTickCount64();
            g_openPending = false;
            Wh_Log(L"Search: dismissed focused Search with Escape");
        } else {
            Wh_Log(L"Search: could not send Escape");
        }
        FlushTypeAhead(L"Search dismissed");
        return;
    }
    g_dismissedSearch = nullptr;
    g_openPending = false;
    RequestSearch();
}

void ResetKeyTracking() {
    const bool winHeld = g_keys[VK_LWIN] || g_keys[VK_RWIN];
    ZeroMemory(g_keys, sizeof(g_keys));
    ZeroMemory(g_tap, sizeof(g_tap));
    ZeroMemory(g_shortcutUsed, sizeof(g_shortcutUsed));
    if (winHeld) {
        PostThreadMessageW(g_threadId, kSyncMouseHookMessage, 0, 0);
    }
}

LRESULT CALLBACK KeyboardProc(int code, WPARAM message, LPARAM param) {
    if (code != HC_ACTION) {
        return CallNextHookEx(nullptr, code, message, param);
    }
    const auto& key = *reinterpret_cast<const KBDLLHOOKSTRUCT*>(param);
    if (key.dwExtraInfo == kInputTag || key.vkCode >= 256) {
        return CallNextHookEx(nullptr, code, message, param);
    }
    const bool down = message == WM_KEYDOWN || message == WM_SYSKEYDOWN;
    const bool up = message == WM_KEYUP || message == WM_SYSKEYUP;
    if (!down && !up) {
        return CallNextHookEx(nullptr, code, message, param);
    }
    if (!g_hasElevatedInputAccess &&
        (!g_canRemapForeground || GetForegroundWindow() != g_cachedForeground)) {
        // Inaccessible/elevated foreground windows retain their original input.
        // This also runs when Search takes the foreground before the
        // foreground event refreshes the cache. Replay this key after the held
        // ones so it can't overtake them (a Win press would otherwise turn
        // them into shortcuts). A Win press is re-sent untagged so the hook
        // tracks it again. Pass the key through if injection fails.
        bool replayed = false;
        if (g_typeAheadActive && g_typeAheadCount &&
            !(key.flags & LLKHF_INJECTED)) {
            const BufferedKey event = {static_cast<WORD>(key.vkCode),
                                       static_cast<WORD>(key.scanCode),
                                       (key.flags & LLKHF_EXTENDED) != 0, up};
            replayed = FlushTypeAhead(L"foreground changed", &event,
                                      !IsWindowsKey(key.vkCode));
        } else {
            FlushTypeAhead(L"foreground changed");
        }
        ResetKeyTracking();
        if (replayed) {
            return 1;
        }
        if (IsWindowsKey(key.vkCode) && down) {
            // Record the held Win so autorepeats after focus moves to an
            // accessible window aren't mistaken for a fresh press (and a tap).
            g_keys[key.vkCode] = true;
        }
        return CallNextHookEx(nullptr, code, message, param);
    }
    const bool win = IsWindowsKey(key.vkCode);
    const int index = key.vkCode == VK_LWIN ? 0 : 1;
    if (win && up && !g_keys[key.vkCode]) {
        // A down outside our desktop/access scope has no tracked tap.
        return CallNextHookEx(nullptr, code, message, param);
    }
    if (win && down && g_typeAheadActive && !g_keys[key.vkCode]) {
        // A new Win press ends type-ahead. Replay the held keys ahead of it, so
        // none lands after Win down as a shortcut, then re-send the press for
        // the hook to track (g_keys isn't set here, so it isn't a repeat).
        if (!g_typeAheadCount) {
            StopTypeAhead();
        } else {
            const BufferedKey press = {static_cast<WORD>(key.vkCode),
                                       static_cast<WORD>(key.scanCode), true, false};
            if (FlushTypeAhead(L"Windows key pressed", &press, false)) {
                return 1;
            }
        }
    }
    if (!win && (key.flags & LLKHF_INJECTED)) {
        // Other apps' injected keys (AltSnap's kill key, PowerToys remaps)
        // never autorepeat and may lack a matching up, so they aren't
        // recorded in g_keys: each down is a fresh press and can't leave a
        // stale record that makes a later physical press look like a repeat.
        // They are still held during type-ahead, in order with the physical
        // keys: passing them through would let a remapped key overtake the
        // held ones and reach Search out of order.
        if (down) {
            g_tap[0] = g_tap[1] = false;
            if (!IsModifierKey(key.vkCode)) {
                for (int i = 0; i < 2; ++i) {
                    if (g_keys[i == 0 ? VK_LWIN : VK_RWIN]) {
                        g_shortcutUsed[i] = true;
                    }
                }
            }
        }
        // Keys from lower-integrity processes aren't held: the replay comes
        // from this process, at its integrity level (elevated or UIAccess),
        // and could reach a window their sender can't.
        if (g_typeAheadActive && !(key.flags & LLKHF_LOWER_IL_INJECTED) &&
            BufferTypeAhead(key, up)) {
            return 1;
        }
        return CallNextHookEx(nullptr, code, message, param);
    }
    if (down) {
        // A down while already recorded as held is an autorepeat. Never ask
        // GetAsyncKeyState: it isn't reliable for repeats in the hook. Stale
        // records from lost releases (Win+L) are cleared by desktop-switch
        // events; one that slips through only costs that press its Search.
        const bool repeat = g_keys[key.vkCode];
        g_keys[key.vkCode] = true;
        if (win) {
            if (repeat) {
                if ((key.flags & LLKHF_INJECTED) && g_tap[index] &&
                    key.time - g_winDownTime[index] < kStartButtonRepeatMs) {
                    // A Start button: pass its real releases through.
                    g_tap[index] = false;
                    g_shortcutUsed[index] = true;
                    Wh_Log(L"Start button input detected; leaving Start alone");
                }
                return CallNextHookEx(nullptr, code, message, param);
            }
            // Any other key (including the other Win) cancels a tap.
            g_tap[0] = g_tap[1] = false;
            g_tap[index] = true;
            g_shortcutUsed[index] = false;
            g_winDownTime[index] = key.time;
            PostThreadMessageW(g_threadId, kSyncMouseHookMessage, 0, 0);
        } else if (!repeat || !IsModifierKey(key.vkCode)) {
            // A fresh key down (a modifier too, which is how Win+Shift gets a
            // masked release and no Search) or a non-modifier repeat while Win
            // is held cancels the tap, even a key held before Win: a missed
            // Search is safer than Search opening on top of a shortcut.
            g_tap[0] = g_tap[1] = false;
            if (!repeat && !IsModifierKey(key.vkCode)) {
                for (int i = 0; i < 2; ++i) {
                    if (g_keys[i == 0 ? VK_LWIN : VK_RWIN]) {
                        g_shortcutUsed[i] = true;
                    }
                }
            }
        }
    } else {
        g_keys[key.vkCode] = false;
        if (win) {
            const bool tap = g_tap[index];
            const bool shortcutUsed = g_shortcutUsed[index];
            g_tap[index] = false;
            g_shortcutUsed[index] = false;
            PostThreadMessageW(g_threadId, kSyncMouseHookMessage, 0, 0);
            if (tap) {
                // Post to our own thread so input is sent after this hook
                // returns, rather than during the physical Win-up callback.
                if (!PostThreadMessageW(g_threadId, kOpenSearchMessage, 0, 0)) {
                    Wh_Log(L"Could not queue Search (error %lu)", GetLastError());
                } else if (!IsSearchWindow(GetForegroundWindow())) {
                    // Hold the next keys until Search has focus. Armed here,
                    // not when the message is handled: later keys can reach
                    // this hook first. A tap on focused Search closes it.
                    StartTypeAhead();
                }
            }
            if (shortcutUsed) {
                // Win+V and other flyouts must receive the real release, with
                // no mask keystroke to dismiss their UI.
                return CallNextHookEx(nullptr, code, message, param);
            }
            // Bare taps and modifier-only combos (e.g. Win+Shift) would open
            // Start; swallow the release and send it with a mask key instead.
            INPUT release[3];
            const UINT releaseCount =
                MaskedWinRelease(release, static_cast<WORD>(key.vkCode));
            if (Inject(release, releaseCount)) {
                return 1;
            }
        }
    }
    if (!win && g_typeAheadActive && BufferTypeAhead(key, up)) {
        return 1;
    }
    return CallNextHookEx(nullptr, code, message, param);
}

LRESULT CALLBACK MouseProc(int code, WPARAM message, LPARAM param) {
    if (code == HC_ACTION && (g_keys[VK_LWIN] || g_keys[VK_RWIN])) {
        switch (message) {
            case WM_LBUTTONDOWN:
            case WM_RBUTTONDOWN:
            case WM_MBUTTONDOWN:
            case WM_XBUTTONDOWN:
            case WM_MOUSEWHEEL:
            case WM_MOUSEHWHEEL:
                // Win+click/drag/scroll isn't a bare tap. The release stays
                // masked (not passed through): Start suppression after a
                // mouse gesture isn't guaranteed, and no flyout needs the
                // real release. Never swallow mouse input.
                g_tap[0] = g_tap[1] = false;
                break;
        }
    }
    return CallNextHookEx(nullptr, code, message, param);
}

// Installs the mouse hook while a Win key is held and removes it otherwise,
// so no global mouse hook runs (and delays input) the rest of the time.
void SyncMouseHook(HHOOK& mouse, HMODULE module) {
    const bool winHeld = g_keys[VK_LWIN] || g_keys[VK_RWIN];
    if (winHeld && !mouse) {
        // Optional: without it only Win+mouse gestures lose tap cancellation.
        mouse = SetWindowsHookExW(WH_MOUSE_LL, MouseProc, module, 0);
        if (!mouse) {
            Wh_Log(L"Mouse hook failed (error %lu); Win+mouse may open Search",
                   GetLastError());
        }
    } else if (!winHeld && mouse) {
        UnhookWindowsHookEx(mouse);
        mouse = nullptr;
    }
}

void RefreshForegroundAccess() {
    g_cachedForeground = GetForegroundWindow();
    g_canRemapForeground = g_hasElevatedInputAccess;
    if (g_hasElevatedInputAccess) {
        return;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(g_cachedForeground, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    HANDLE token = nullptr;
    if (process && OpenProcessToken(process, TOKEN_QUERY, &token)) {
        TOKEN_ELEVATION elevation = {};
        DWORD uiAccess = 0;
        DWORD length = 0;
        const BOOL readElevation = GetTokenInformation(
            token, TokenElevation, &elevation, sizeof(elevation), &length);
        const BOOL readUiAccess = GetTokenInformation(
            token, TokenUIAccess, &uiAccess, sizeof(uiAccess), &length);
        g_canRemapForeground = readElevation && readUiAccess &&
                              !elevation.TokenIsElevated && !uiAccess;
        CloseHandle(token);
    }
    if (process) {
        CloseHandle(process);
    }
    if (!g_canRemapForeground) {
        ResetKeyTracking();
    }
}

void HandleOpenSearch() {
    RefreshForegroundAccess();
    if (!g_canRemapForeground) {
        FlushTypeAhead(L"Search not opened");
        return;
    }
    OpenSearch();
}

void CALLBACK InputContextChanged(HWINEVENTHOOK, DWORD event, HWND, LONG,
                                  LONG, DWORD, DWORD) {
    if (event == EVENT_SYSTEM_DESKTOPSWITCH) {
        // Releases on the lock screen/UAC desktop are invisible to our hook.
        ResetKeyTracking();
        EndTaskbarReveal();
        if (g_typeAheadActive) {
            // Held keys belong to the old desktop (lock screen/UAC).
            Wh_Log(L"Type-ahead: discarded %u key events (desktop switch)",
                   g_typeAheadCount);
            StopTypeAhead();
        }
        g_dismissedSearch = nullptr;
        g_openPending = false;
    }
    RefreshForegroundAccess();
    LearnSearchWindow();
    CheckTaskbarReveal();
    CheckTypeAhead();
    CheckPendingOpen();
}

DWORD WINAPI HookThread(void*) {
    // Create the message queue before publishing readiness to ModInit.
    MSG message;
    PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE);
    for (int vk = VK_BACK; vk < 256; ++vk) {
        // Hooks report left/right modifiers, never these aggregate values.
        // Seeding aggregates would leave stale "held" keys after release.
        if (vk != VK_SHIFT && vk != VK_CONTROL && vk != VK_MENU) {
            g_keys[vk] = (GetAsyncKeyState(vk) & 0x8000) != 0;
        }
    }
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      reinterpret_cast<LPCWSTR>(&KeyboardProc), &module);
    HWINEVENTHOOK foregroundHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        InputContextChanged, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK desktopHook = SetWinEventHook(
        EVENT_SYSTEM_DESKTOPSWITCH, EVENT_SYSTEM_DESKTOPSWITCH, nullptr,
        InputContextChanged, 0, 0, WINEVENT_OUTOFCONTEXT);
    RefreshForegroundAccess();
    HHOOK keyboard = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, module, 0);
    g_hooksInstalled = keyboard && foregroundHook && desktopHook;
    // Installed only while a Win key is held (see SyncMouseHook).
    HHOOK mouse = nullptr;
    SetEvent(g_ready);

    if (g_hooksInstalled) {
        SyncMouseHook(mouse, module);  // A Win key may already be held.
        while (GetMessageW(&message, nullptr, 0, 0) > 0) {
            if (message.message == WM_TIMER && g_taskbarTimer &&
                message.wParam == g_taskbarTimer) {
                CheckTaskbarReveal();
                continue;
            }
            if (message.message == WM_TIMER && g_typeAheadTimer &&
                message.wParam == g_typeAheadTimer) {
                CheckTypeAhead();
                continue;
            }
            if (message.message == kSyncMouseHookMessage) {
                SyncMouseHook(mouse, module);
                continue;
            }
            if (message.message == kOpenSearchMessage) {
                HandleOpenSearch();
                continue;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    FlushTypeAhead(L"mod unloading");
    EndTaskbarReveal();
    if (keyboard) {
        UnhookWindowsHookEx(keyboard);
    }
    if (mouse) {
        UnhookWindowsHookEx(mouse);
    }
    if (foregroundHook) {
        UnhookWinEvent(foregroundHook);
    }
    if (desktopHook) {
        UnhookWinEvent(desktopHook);
    }
    // A forwarded Windows key may still be held when the mod is disabled.
    INPUT releases[6] = {};
    UINT count = 0;
    for (int i = 0; i < 2; ++i) {
        const WORD vk = i == 0 ? VK_LWIN : VK_RWIN;
        if (g_keys[vk]) {
            count += MaskedWinRelease(releases + count, vk);
        }
    }
    if (count) {
        Inject(releases, count);
    }
    return 0;
}

void Cleanup() {
    if (g_thread) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_ready) {
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
}
}  // namespace

bool HasElevatedInputAccess() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return false;
    }
    TOKEN_ELEVATION elevation = {};
    DWORD uiAccess = 0;
    DWORD length = 0;
    const BOOL readElevation = GetTokenInformation(
        token, TokenElevation, &elevation, sizeof(elevation), &length);
    const BOOL readUiAccess = GetTokenInformation(
        token, TokenUIAccess, &uiAccess, sizeof(uiAccess), &length);
    CloseHandle(token);
    Wh_Log(L"Keyboard helper PID=%lu: elevated=%lu, UIAccess=%lu",
           GetCurrentProcessId(), elevation.TokenIsElevated, uiAccess);
    return (readElevation && elevation.TokenIsElevated) ||
           (readUiAccess && uiAccess);
}

BOOL WhTool_ModInit() {
    g_showTaskbar = Wh_GetIntSetting(L"showTaskbarWithSearch") != 0;
    g_hasElevatedInputAccess = HasElevatedInputAccess();
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_ready) {
        Cleanup();
        return FALSE;
    }
    g_thread = CreateThread(nullptr, 0, HookThread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        Cleanup();
        return FALSE;
    }
    WaitForSingleObject(g_ready, INFINITE);
    if (!g_hooksInstalled) {
        Cleanup();
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() {
    Cleanup();
}

void WhTool_ModSettingsChanged() {
    // Read on the hook thread; this callback runs on another thread.
    g_showTaskbar = Wh_GetIntSetting(L"showTaskbarWithSearch") != 0;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool-mod launcher. The default CreateProcessInternalW path follows
// the wiki snippet. The optional elevation path runs on a background thread.
// For mods which don't need to inject to other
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

void LaunchStandardHelper() {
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
    WCHAR commandLine[MAX_PATH + 2 +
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
        (CreateProcessInternalW_t)GetProcAddress(kernelModule, "CreateProcessInternalW");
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

bool IsToolHelperRunning() {
    HANDLE helper = OpenMutexW(SYNCHRONIZE, FALSE, L"windhawk-tool-mod_" WH_MOD_ID);
    if (helper) {
        CloseHandle(helper);
        return true;
    }
    // A higher-integrity helper may deny access; it still exists.
    return GetLastError() == ERROR_ACCESS_DENIED;
}

DWORD WINAPI OptionalElevationThread(void*) {
    // Hold a separate reservation through the prompt and helper startup. This
    // prevents two launcher instances from showing concurrent UAC prompts.
    HANDLE reservation = CreateMutexW(
        nullptr, FALSE, L"Local\\Windhawk.Search.Launch_" WH_MOD_ID);
    if (!reservation) {
        Wh_Log(L"Could not reserve elevated helper launch");
        return 0;
    }
    if (GetLastError() == ERROR_ALREADY_EXISTS || IsToolHelperRunning() ||
        WaitForSingleObject(g_elevationThreadDone, 0) == WAIT_OBJECT_0) {
        CloseHandle(reservation);
        return 0;
    }
    WCHAR path[MAX_PATH];
    DWORD pathLength = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!pathLength || pathLength == ARRAYSIZE(path)) {
        CloseHandle(reservation);
        return 0;
    }
    WCHAR parameters[sizeof(L"-tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)];
    swprintf_s(parameters, L"-tool-mod \"%s\"", WH_MOD_ID);
    SHELLEXECUTEINFOW launch = {};
    launch.cbSize = sizeof(launch);
    launch.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
    launch.lpVerb = L"runas";
    launch.lpFile = path;
    launch.lpParameters = parameters;
    launch.nShow = SW_HIDE;
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const BOOL launched = ShellExecuteExW(&launch);
    const DWORD error = launched ? ERROR_SUCCESS : GetLastError();
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    if (!launched && WaitForSingleObject(g_elevationThreadDone, 0) != WAIT_OBJECT_0) {
        Wh_Log(L"Elevation cancelled or unavailable (error %lu); using normal helper", error);
        LaunchStandardHelper();
    }
    // Process creation can finish before Windhawk loads the mod into it. Keep
    // the reservation until the helper owns its mutex (or startup times out).
    const ULONGLONG deadline = GetTickCount64() + 10000;
    while (GetTickCount64() < deadline && !IsToolHelperRunning() &&
           WaitForSingleObject(g_elevationThreadDone, 50) == WAIT_TIMEOUT) {
        if (launched && launch.hProcess &&
            WaitForSingleObject(launch.hProcess, 0) == WAIT_OBJECT_0) {
            break;
        }
    }
    if (launch.hProcess) {
        CloseHandle(launch.hProcess);
    }
    CloseHandle(reservation);
    return 0;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }
    if (!Wh_GetIntSetting(L"supportAdministratorWindows")) {
        LaunchStandardHelper();
        return;
    }
    if (IsToolHelperRunning()) {
        return;
    }
    g_elevationThreadDone = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_elevationThreadDone) {
        g_elevationThread = CreateThread(nullptr, 0, OptionalElevationThread,
                                         nullptr, 0, nullptr);
    }
    if (!g_elevationThread) {
        Wh_Log(L"Could not start elevation worker; using normal helper");
        if (g_elevationThreadDone) {
            CloseHandle(g_elevationThreadDone);
            g_elevationThreadDone = nullptr;
        }
        LaunchStandardHelper();
    }
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        if (g_elevationThreadDone) {
            SetEvent(g_elevationThreadDone);
        }
        if (g_elevationThread) {
            // The DLL must remain mapped until its worker has returned.
            WaitForSingleObject(g_elevationThread, INFINITE);
            CloseHandle(g_elevationThread);
            g_elevationThread = nullptr;
        }
        if (g_elevationThreadDone) {
            CloseHandle(g_elevationThreadDone);
            g_elevationThreadDone = nullptr;
        }
        return;
    }
    WhTool_ModUninit();
    ExitProcess(0);
}

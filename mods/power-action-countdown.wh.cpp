// ==WindhawkMod==
// @id              power-action-countdown
// @name            Power Action Countdown
// @name:de-DE      Countdown vor Energieaktionen
// @description     Shows a configurable cancellable countdown before shutdown, restart, sleep, or hibernation.
// @description:de-DE Zeigt vor Herunterfahren, Neustart, Standby oder Ruhezustand einen konfigurierbaren, abbrechbaren Countdown an.
// @version         1.3
// @author          Nerdworld
// @github          https://github.com/nerdworldDE
// @homepage        https://nerdworld.de/
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         RuntimeBroker.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lgdi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Power action countdown

Shows an individually configurable countdown before Windows shuts down,
restarts, enters sleep, or enters hibernation. A value of `0` disables the
countdown for the corresponding action and executes it immediately. Values
above 30 seconds are limited to 30 seconds.

The countdown is cancelled by:

- any keyboard key
- a mouse button
- the mouse wheel
- a touchscreen press on the overlay

Moving the mouse alone does not cancel the countdown. The cancelling input is
consumed and isn't forwarded to the application underneath the overlay.

The countdown is displayed on the primary monitor. Keyboard and mouse-button
input on other monitors still cancels it.

## Screenshot
![Power action countdown](https://i.imgur.com/GpcwW3m.png)

## Scope and limitations

The mod targets power actions initiated through the Windows shell. It is loaded
into:

- `explorer.exe` for classic shell power paths and the Start menu overlay
- `StartMenuExperienceHost.exe` to intercept Windows 11 Start menu power calls
- `RuntimeBroker.exe` because current Windows 11 builds can delegate Start-menu
  power actions to a runtime broker

Power actions initiated by `shutdown.exe`, Task Manager, the Ctrl+Alt+Delete
screen, the sign-in/lock screen, or arbitrary third-party applications aren't
covered unless they ultimately call a hooked API from one of these processes.

## Troubleshooting

Enable mod logging in Windhawk's **Advanced** tab. When an action is detected,
the log states which Windows API was intercepted. The exact API used by Windows
can differ between builds.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- shutdownCountdownSeconds: 5
  $name: Shutdown countdown in seconds
  $name:de-DE: Countdown vor Herunterfahren in Sekunden
- restartCountdownSeconds: 5
  $name: Restart countdown in seconds
  $name:de-DE: Countdown vor Neustart in Sekunden
- sleepCountdownSeconds: 5
  $name: Sleep countdown in seconds
  $name:de-DE: Countdown vor Standby in Sekunden
- hibernateCountdownSeconds: 5
  $name: Hibernation countdown in seconds
  $name:de-DE: Countdown vor Ruhezustand in Sekunden
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_utils.h>
#include <objbase.h>
#include <powrprof.h>

#include <algorithm>
#include <atomic>
#include <cwchar>
#include <iterator>

namespace {

constexpr int kMaximumCountdownSeconds = 30;
constexpr UINT kCancelCountdownMessage = WM_APP + 1;
constexpr UINT_PTR kCountdownTimerId = 1;
constexpr UINT kCountdownTimerIntervalMs = 250;
constexpr NTSTATUS kStatusCancelled = static_cast<NTSTATUS>(0xC0000120L);
constexpr wchar_t kExplorerCountdownWindowClass[] =
    L"Windhawk_" WH_MOD_ID L"_CountdownReceiver";
constexpr DWORD kExplorerCountdownRequestMaxAgeMs = 2000;

enum class PowerAction {
    Shutdown,
    Restart,
    Sleep,
    Hibernate,
};

enum class CountdownInputSource : WPARAM {
    KeyboardHook,
    MouseHook,
};

enum class ExplorerCountdownResult : LRESULT {
    Cancel,
    Proceed,
};

struct UiStrings {
    const wchar_t* shutdown;
    const wchar_t* restart;
    const wchar_t* sleep;
    const wchar_t* hibernate;
    const wchar_t* genericAction;
    const wchar_t* cancelHint;
};

struct CountdownThreadContext {
    PowerAction action;
    int seconds;
    HANDLE doneEvent;
    ULONGLONG endTick;
    int displayedSeconds;
    bool proceed;
    HHOOK keyboardHook;
    HHOOK mouseHook;
    bool swallowedKeys[256]{};
    bool swallowedMouseButtons[4]{};
};

std::atomic<int> g_shutdownCountdownSeconds{5};
std::atomic<int> g_restartCountdownSeconds{5};
std::atomic<int> g_sleepCountdownSeconds{5};
std::atomic<int> g_hibernateCountdownSeconds{5};
std::atomic<bool> g_unloading{false};
std::atomic<HWND> g_countdownWindow{nullptr};
std::atomic<CountdownThreadContext*> g_inputContext{nullptr};

HMODULE g_modModule = nullptr;
HMODULE g_advapi32 = nullptr;
HMODULE g_powrprof = nullptr;
ATOM g_countdownWindowClassAtom = 0;
wchar_t g_countdownWindowClassName[96]{};
HANDLE g_countdownStopEvent = nullptr;
HANDLE g_countdownIdleEvent = nullptr;
SRWLOCK g_countdownLifecycleLock = SRWLOCK_INIT;

bool g_isStartMenuHost = false;
bool g_isExplorer = false;
UINT g_explorerCountdownMessage = 0;
HANDLE g_explorerCountdownStopEvent = nullptr;
HANDLE g_explorerCountdownThread = nullptr;

thread_local bool g_bypassHooks = false;

struct BypassHooksGuard {
    bool previous;

    BypassHooksGuard() : previous(g_bypassHooks) {
        g_bypassHooks = true;
    }

    ~BypassHooksGuard() {
        g_bypassHooks = previous;
    }
};

struct CountdownActivityGuard {
    bool active = false;

    bool Begin() {
        AcquireSRWLockExclusive(&g_countdownLifecycleLock);
        if (!g_unloading.load(std::memory_order_acquire) &&
            WaitForSingleObject(g_countdownIdleEvent, 0) == WAIT_OBJECT_0) {
            ResetEvent(g_countdownIdleEvent);
            ResetEvent(g_countdownStopEvent);
            active = true;
        }
        ReleaseSRWLockExclusive(&g_countdownLifecycleLock);
        return active;
    }

    ~CountdownActivityGuard() {
        if (active) {
            SetEvent(g_countdownIdleEvent);
        }
    }
};

using ExitWindowsEx_t = decltype(&ExitWindowsEx);
using InitiateShutdownW_t = decltype(&InitiateShutdownW);
using InitiateSystemShutdownExW_t = decltype(&InitiateSystemShutdownExW);
using SetSuspendState_t = decltype(&SetSuspendState);
using SetSystemPowerState_t = decltype(&SetSystemPowerState);
using NtInitiatePowerAction_t = NTSTATUS(NTAPI*)(
    POWER_ACTION, SYSTEM_POWER_STATE, ULONG, BOOLEAN);
using NtSetSystemPowerState_t = NTSTATUS(NTAPI*)(
    POWER_ACTION, SYSTEM_POWER_STATE, ULONG);

ExitWindowsEx_t ExitWindowsEx_Original = nullptr;
InitiateShutdownW_t InitiateShutdownW_Original = nullptr;
InitiateSystemShutdownExW_t InitiateSystemShutdownExW_Original = nullptr;
SetSuspendState_t SetSuspendState_Original = nullptr;
SetSystemPowerState_t SetSystemPowerState_Original = nullptr;
NtInitiatePowerAction_t NtInitiatePowerAction_Original = nullptr;
NtSetSystemPowerState_t NtSetSystemPowerState_Original = nullptr;

int ClampCountdownSetting(int seconds) {
    return std::clamp(seconds, 0, kMaximumCountdownSeconds);
}

void LoadSettings() {
    g_shutdownCountdownSeconds.store(
        ClampCountdownSetting(
            Wh_GetIntSetting(L"shutdownCountdownSeconds")),
        std::memory_order_relaxed);
    g_restartCountdownSeconds.store(
        ClampCountdownSetting(
            Wh_GetIntSetting(L"restartCountdownSeconds")),
        std::memory_order_relaxed);
    g_sleepCountdownSeconds.store(
        ClampCountdownSetting(
            Wh_GetIntSetting(L"sleepCountdownSeconds")),
        std::memory_order_relaxed);
    g_hibernateCountdownSeconds.store(
        ClampCountdownSetting(
            Wh_GetIntSetting(L"hibernateCountdownSeconds")),
        std::memory_order_relaxed);
}

int GetCountdownSeconds(PowerAction action) {
    switch (action) {
        case PowerAction::Shutdown:
            return g_shutdownCountdownSeconds.load(
                std::memory_order_relaxed);
        case PowerAction::Restart:
            return g_restartCountdownSeconds.load(
                std::memory_order_relaxed);
        case PowerAction::Sleep:
            return g_sleepCountdownSeconds.load(
                std::memory_order_relaxed);
        case PowerAction::Hibernate:
            return g_hibernateCountdownSeconds.load(
                std::memory_order_relaxed);
    }

    return 0;
}

const UiStrings& GetUiStrings() {
    static const UiStrings english{
        .shutdown = L"Shut down",
        .restart = L"Restart",
        .sleep = L"Sleep",
        .hibernate = L"Hibernate",
        .genericAction = L"Power action",
        .cancelHint =
            L"Press any key, click a mouse button, or use the mouse wheel "
            L"to cancel. Mouse movement is ignored.",
    };

    static const UiStrings german{
        .shutdown = L"Herunterfahren",
        .restart = L"Neustart",
        .sleep = L"Standby",
        .hibernate = L"Ruhezustand",
        .genericAction = L"Energieaktion",
        .cancelHint =
            L"Taste, Mausklick oder Mausrad bricht ab. "
            L"Mausbewegungen werden ignoriert.",
    };

    const LANGID language = GetUserDefaultUILanguage();
    return PRIMARYLANGID(language) == LANG_GERMAN ? german : english;
}

const wchar_t* GetActionTitle(PowerAction action) {
    const UiStrings& strings = GetUiStrings();

    switch (action) {
        case PowerAction::Shutdown:
            return strings.shutdown;
        case PowerAction::Restart:
            return strings.restart;
        case PowerAction::Sleep:
            return strings.sleep;
        case PowerAction::Hibernate:
            return strings.hibernate;
    }

    return strings.genericAction;
}

void EnsureCountdownAlwaysOnTop(HWND hWnd) {
    if (!IsWindow(hWnd)) {
        return;
    }

    SetWindowPos(
        hWnd,
        HWND_TOPMOST,
        0,
        0,
        0,
        0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
            SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
}

void CancelCountdown(HWND hWnd) {
    auto* context = reinterpret_cast<CountdownThreadContext*>(
        GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    if (!context) {
        return;
    }

    context->proceed = false;
    DestroyWindow(hWnd);
}

bool PostCancelToCountdown(CountdownInputSource source) {
    HWND hWnd = g_countdownWindow.load(std::memory_order_acquire);
    return hWnd && IsWindow(hWnd) &&
           PostMessageW(hWnd, kCancelCountdownMessage,
                        static_cast<WPARAM>(source), 0);
}

bool IsKeyboardReleaseMessage(WPARAM wParam) {
    return wParam == WM_KEYUP || wParam == WM_SYSKEYUP;
}

bool IsKeyboardPressMessage(WPARAM wParam) {
    return wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
}

bool IsMouseReleaseMessage(WPARAM message) {
    switch (message) {
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
        case WM_MBUTTONUP:
        case WM_XBUTTONUP:
            return true;
        default:
            return false;
    }
}

bool IsMousePressMessage(WPARAM message) {
    switch (message) {
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
        case WM_XBUTTONDOWN:
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
            return true;
        default:
            return false;
    }
}

int GetMouseButtonIndex(WPARAM message) {
    switch (message) {
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
            return 0;
        case WM_RBUTTONDOWN:
        case WM_RBUTTONUP:
            return 1;
        case WM_MBUTTONDOWN:
        case WM_MBUTTONUP:
            return 2;
        case WM_XBUTTONDOWN:
        case WM_XBUTTONUP:
            return 3;
        default:
            return -1;
    }
}

LRESULT CALLBACK LowLevelKeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    auto* context = g_inputContext.load(std::memory_order_acquire);
    if (code == HC_ACTION && context) {
        const auto* keyboard = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        const unsigned int vk = keyboard ? keyboard->vkCode : 0;
        if (vk < std::size(context->swallowedKeys)) {
            if (IsKeyboardPressMessage(wParam) &&
                PostCancelToCountdown(CountdownInputSource::KeyboardHook)) {
                context->swallowedKeys[vk] = true;
                return 1;
            }
            if (IsKeyboardReleaseMessage(wParam) && context->swallowedKeys[vk]) {
                context->swallowedKeys[vk] = false;
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

LRESULT CALLBACK LowLevelMouseProc(int code, WPARAM wParam, LPARAM lParam) {
    auto* context = g_inputContext.load(std::memory_order_acquire);
    if (code == HC_ACTION && context) {
        const int buttonIndex = GetMouseButtonIndex(wParam);
        if (IsMousePressMessage(wParam) &&
            PostCancelToCountdown(CountdownInputSource::MouseHook)) {
            if (buttonIndex >= 0) context->swallowedMouseButtons[buttonIndex] = true;
            return 1;
        }
        if (IsMouseReleaseMessage(wParam) && buttonIndex >= 0 &&
            context->swallowedMouseButtons[buttonIndex]) {
            context->swallowedMouseButtons[buttonIndex] = false;
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

LRESULT CALLBACK CountdownWindowProc(HWND hWnd,
                                     UINT message,
                                     WPARAM wParam,
                                     LPARAM lParam) {
    auto* context = reinterpret_cast<CountdownThreadContext*>(
        GetWindowLongPtrW(hWnd, GWLP_USERDATA));

    if (message == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        context = static_cast<CountdownThreadContext*>(create->lpCreateParams);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(context));
    }

    switch (message) {
        case WM_CREATE:
            if (!SetTimer(hWnd, kCountdownTimerId,
                          kCountdownTimerIntervalMs, nullptr)) {
                Wh_Log(L"Couldn't start countdown timer: %lu", GetLastError());
                return -1;
            }
            return 0;

        case WM_TIMER: {
            EnsureCountdownAlwaysOnTop(hWnd);

            if (!context) {
                return 0;
            }

            const ULONGLONG now = GetTickCount64();
            if (now >= context->endTick) {
                context->displayedSeconds = 0;
                context->proceed = true;
                DestroyWindow(hWnd);
                return 0;
            }

            const ULONGLONG remainingMs = context->endTick - now;
            const int remainingSeconds =
                static_cast<int>((remainingMs + 999) / 1000);

            if (remainingSeconds != context->displayedSeconds) {
                context->displayedSeconds = remainingSeconds;
                InvalidateRect(hWnd, nullptr, TRUE);
            }
            return 0;
        }

        case kCancelCountdownMessage: {
            const auto source = static_cast<CountdownInputSource>(wParam);
            Wh_Log(L"Countdown cancelled by %ls hook",
                   source == CountdownInputSource::KeyboardHook ? L"keyboard"
                                                               : L"mouse");
            CancelCountdown(hWnd);
            return 0;
        }

        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
        case WM_XBUTTONDOWN:
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
        case WM_POINTERDOWN:
            Wh_Log(L"Countdown cancelled by window input");
            CancelCountdown(hWnd);
            return 0;

        // WM_MOUSEMOVE and WM_POINTERUPDATE are deliberately ignored.

        case WM_WINDOWPOSCHANGING: {
            auto* windowPos = reinterpret_cast<WINDOWPOS*>(lParam);
            if (windowPos) {
                windowPos->hwndInsertAfter = HWND_TOPMOST;
                windowPos->flags &= ~SWP_NOZORDER;
                windowPos->flags |= SWP_NOOWNERZORDER;
            }
            break;
        }

        case WM_CLOSE:
            Wh_Log(L"Countdown cancelled by window close");
            CancelCountdown(hWnd);
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT paint;
            HDC hdc = BeginPaint(hWnd, &paint);

            RECT clientRect;
            GetClientRect(hWnd, &clientRect);

            HBRUSH backgroundBrush = CreateSolidBrush(RGB(24, 24, 27));
            FillRect(hdc, &clientRect, backgroundBrush);
            DeleteObject(backgroundBrush);

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(245, 245, 245));

            UINT dpi = GetDpiForWindow(hWnd);
            if (!dpi) {
                dpi = 96;
            }

            HFONT numberFont = CreateFontW(
                -MulDiv(96, dpi, 72), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE,
                FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH,
                L"Segoe UI");
            HFONT titleFont = CreateFontW(
                -MulDiv(28, dpi, 72), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE,
                FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH,
                L"Segoe UI");
            HFONT infoFont = CreateFontW(
                -MulDiv(16, dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE,
                FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH,
                L"Segoe UI");

            const int centerY =
                (clientRect.bottom - clientRect.top) / 2;

            wchar_t numberText[16];
            swprintf(numberText, std::size(numberText), L"%d",
                     context ? context->displayedSeconds : 0);

            RECT numberRect = clientRect;
            numberRect.top = centerY - MulDiv(120, dpi, 96);
            numberRect.bottom = centerY + MulDiv(20, dpi, 96);

            HGDIOBJ oldFont = SelectObject(hdc, numberFont);
            DrawTextW(hdc, numberText, -1, &numberRect,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

            RECT titleRect = clientRect;
            titleRect.top = centerY + MulDiv(20, dpi, 96);
            titleRect.bottom = centerY + MulDiv(80, dpi, 96);

            SelectObject(hdc, titleFont);
            DrawTextW(
                hdc,
                context ? GetActionTitle(context->action)
                        : GetUiStrings().genericAction,
                -1,
                &titleRect,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

            RECT infoRect = clientRect;
            infoRect.left += MulDiv(40, dpi, 96);
            infoRect.right -= MulDiv(40, dpi, 96);
            infoRect.top = centerY + MulDiv(95, dpi, 96);
            infoRect.bottom = centerY + MulDiv(170, dpi, 96);

            SelectObject(hdc, infoFont);
            SetTextColor(hdc, RGB(190, 190, 195));
            DrawTextW(hdc, GetUiStrings().cancelHint, -1, &infoRect,
                      DT_CENTER | DT_VCENTER | DT_WORDBREAK | DT_NOPREFIX);

            SelectObject(hdc, oldFont);
            DeleteObject(numberFont);
            DeleteObject(titleFont);
            DeleteObject(infoFont);

            EndPaint(hWnd, &paint);
            return 0;
        }

        case WM_DESTROY:
            KillTimer(hWnd, kCountdownTimerId);
            if (g_countdownWindow.load(std::memory_order_relaxed) == hWnd) {
                g_countdownWindow.store(nullptr, std::memory_order_release);
            }
            return 0;
    }

    return DefWindowProcW(hWnd, message, wParam, lParam);
}

RECT GetPrimaryMonitorRectangle() {
    POINT primaryMonitorPoint{0, 0};
    HMONITOR primaryMonitor = MonitorFromPoint(
        primaryMonitorPoint, MONITOR_DEFAULTTOPRIMARY);

    MONITORINFO monitorInfo{
        .cbSize = sizeof(monitorInfo),
    };

    if (primaryMonitor && GetMonitorInfoW(primaryMonitor, &monitorInfo)) {
        return monitorInfo.rcMonitor;
    }

    return RECT{
        .left = 0,
        .top = 0,
        .right = GetSystemMetrics(SM_CXSCREEN),
        .bottom = GetSystemMetrics(SM_CYSCREEN),
    };
}

void InstallCountdownInputHooks(CountdownThreadContext* context) {
    context->keyboardHook = SetWindowsHookExW(
        WH_KEYBOARD_LL, LowLevelKeyboardProc, g_modModule, 0);
    if (!context->keyboardHook) {
        Wh_Log(L"SetWindowsHookExW(WH_KEYBOARD_LL) failed: %lu",
               GetLastError());
    }

    context->mouseHook = SetWindowsHookExW(
        WH_MOUSE_LL, LowLevelMouseProc, g_modModule, 0);
    if (!context->mouseHook) {
        Wh_Log(L"SetWindowsHookExW(WH_MOUSE_LL) failed: %lu",
               GetLastError());
    }
}

void UninstallCountdownInputHooks(CountdownThreadContext* context) {
    if (context->keyboardHook) {
        UnhookWindowsHookEx(context->keyboardHook);
        context->keyboardHook = nullptr;
    }

    if (context->mouseHook) {
        UnhookWindowsHookEx(context->mouseHook);
        context->mouseHook = nullptr;
    }
}

DWORD WINAPI CountdownThreadProc(void* parameter) {
    auto* context = static_cast<CountdownThreadContext*>(parameter);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    context->proceed = true;  // Fail open until the UI is fully established.

    if (WaitForSingleObject(g_countdownStopEvent, 0) == WAIT_OBJECT_0 ||
        g_unloading.load(std::memory_order_acquire)) {
        context->proceed = false;
        SetEvent(context->doneEvent);
        return 0;
    }

    const RECT monitorRect = GetPrimaryMonitorRectangle();
    const int width = monitorRect.right - monitorRect.left;
    const int height = monitorRect.bottom - monitorRect.top;

    context->endTick =
        GetTickCount64() + static_cast<ULONGLONG>(context->seconds) * 1000;
    context->displayedSeconds = context->seconds;
    context->proceed = false;
    context->keyboardHook = nullptr;
    context->mouseHook = nullptr;

    HWND hWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        g_countdownWindowClassName,
        L"Power action countdown",
        WS_POPUP,
        monitorRect.left,
        monitorRect.top,
        width,
        height,
        nullptr,
        nullptr,
        g_modModule,
        context);

    if (!hWnd) {
        Wh_Log(L"CreateWindowExW failed: %lu", GetLastError());
        context->proceed = true;
        SetEvent(context->doneEvent);
        return 0;
    }

    g_countdownWindow.store(hWnd, std::memory_order_release);
    g_inputContext.store(context, std::memory_order_release);
    InstallCountdownInputHooks(context);

    ShowWindow(hWnd, SW_SHOW);
    if (!SetWindowPos(hWnd, HWND_TOPMOST, monitorRect.left, monitorRect.top,
                      width, height, SWP_SHOWWINDOW | SWP_FRAMECHANGED)) {
        Wh_Log(L"Countdown SetWindowPos failed: %lu", GetLastError());
    }
    UpdateWindow(hWnd);

    // Don't merge this thread's input queue with another process. The normal
    // foreground request is sufficient on shell-initiated power actions, and
    // the low-level input hooks provide cancellation even if activation fails.
    SetForegroundWindow(hWnd);
    SetActiveWindow(hWnd);
    SetFocus(hWnd);

    Wh_Log(L"Countdown foreground activation: %ls",
           GetForegroundWindow() == hWnd ? L"successful" : L"failed");

    bool running = true;
    while (running && IsWindow(hWnd)) {
        const DWORD waitResult = MsgWaitForMultipleObjects(
            1, &g_countdownStopEvent, FALSE, INFINITE, QS_ALLINPUT);

        if (waitResult == WAIT_OBJECT_0) {
            Wh_Log(L"Countdown stopped by mod unload or wait failure");
            context->proceed = false;
            if (IsWindow(hWnd)) {
                DestroyWindow(hWnd);
            }
            break;
        }

        if (waitResult != WAIT_OBJECT_0 + 1) {
            Wh_Log(L"Countdown thread wait failed: %lu", GetLastError());
            context->proceed = true;
            if (IsWindow(hWnd)) {
                DestroyWindow(hWnd);
            }
            break;
        }

        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);

            if (!IsWindow(hWnd)) {
                running = false;
                break;
            }
        }
    }

    UninstallCountdownInputHooks(context);
    g_inputContext.store(nullptr, std::memory_order_release);

    if (IsWindow(hWnd)) {
        DestroyWindow(hWnd);
    }

    g_countdownWindow.store(nullptr, std::memory_order_release);
    SetEvent(context->doneEvent);
    return 0;
}

HANDLE AcquireCountdownMutex() {
    wchar_t mutexName[96];
    swprintf(mutexName, std::size(mutexName),
             L"Local\\Windhawk_%ls", WH_MOD_ID);

    HANDLE mutex = CreateMutexW(nullptr, FALSE, mutexName);
    if (!mutex) {
        return nullptr;
    }

    const DWORD waitResult = WaitForSingleObject(mutex, 0);
    if (waitResult != WAIT_OBJECT_0 && waitResult != WAIT_ABANDONED) {
        CloseHandle(mutex);
        return INVALID_HANDLE_VALUE;
    }

    return mutex;
}

void ReleaseCountdownMutex(HANDLE mutex) {
    if (mutex && mutex != INVALID_HANDLE_VALUE) {
        ReleaseMutex(mutex);
        CloseHandle(mutex);
    }
}

bool WaitForCountdownWithoutPumpingPostedMessages(HANDLE doneEvent) {
    HANDLE handles[] = {doneEvent};
    for (;;) {
        DWORD index = 0;
        HRESULT hr = CoWaitForMultipleHandles(
            COWAIT_DISPATCH_CALLS, INFINITE, std::size(handles), handles, &index);
        if (SUCCEEDED(hr) && index == 0) return true;
        if (hr == RPC_S_CALLPENDING) continue;
        Wh_Log(L"CoWaitForMultipleHandles failed: 0x%08X",
               static_cast<unsigned int>(hr));
        return false;
    }
}

bool RunLocalCountdown(PowerAction action, int seconds, bool dispatchComCalls) {
    HANDLE doneEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!doneEvent) {
        Wh_Log(L"CreateEventW failed: %lu; allowing power action",
               GetLastError());
        return true;
    }

    CountdownThreadContext context{
        .action = action,
        .seconds = seconds,
        .doneEvent = doneEvent,
        .endTick = 0,
        .displayedSeconds = seconds,
        .proceed = true,
        .keyboardHook = nullptr,
        .mouseHook = nullptr,
    };

    HANDLE thread = CreateThread(
        nullptr, 0, CountdownThreadProc, &context, 0, nullptr);
    if (!thread) {
        Wh_Log(L"CreateThread failed: %lu; allowing power action",
               GetLastError());
        CloseHandle(doneEvent);
        return true;
    }

    // The Explorer receiver has a dedicated thread with no COM calls to dispatch.
    const bool waited =
        dispatchComCalls
            ? WaitForCountdownWithoutPumpingPostedMessages(doneEvent)
            : WaitForSingleObject(doneEvent, INFINITE) == WAIT_OBJECT_0;
    if (!waited) {
        SetEvent(g_countdownStopEvent);
    }

    // The event reports that cleanup has finished; waiting for the thread
    // handle additionally guarantees that no countdown-thread instruction is
    // still executing in the mod DLL.
    WaitForSingleObject(thread, INFINITE);

    CloseHandle(thread);
    CloseHandle(doneEvent);
    return waited ? context.proceed : true;
}

bool RunCountdownInExplorer(PowerAction action) {
    DWORD shellProcessId = 0;
    GetWindowThreadProcessId(GetShellWindow(), &shellProcessId);

    if (g_explorerCountdownMessage && shellProcessId) {
        HWND receiver = nullptr;
        while ((receiver = FindWindowExW(HWND_MESSAGE, receiver,
                                        kExplorerCountdownWindowClass, nullptr))) {
            DWORD receiverProcessId = 0;
            GetWindowThreadProcessId(receiver, &receiverProcessId);
            if (receiverProcessId != shellProcessId) {
                continue;
            }

            AllowSetForegroundWindow(shellProcessId);
            DWORD_PTR result = 0;
            SetLastError(ERROR_SUCCESS);
            // The receiver intentionally stops pumping messages while waiting
            // for the overlay. Use the deadline without the hung-thread heuristic.
            if (!SendMessageTimeoutW(
                    receiver, g_explorerCountdownMessage,
                    static_cast<WPARAM>(action),
                    static_cast<LPARAM>(GetTickCount64()),
                    SMTO_BLOCK | SMTO_ERRORONEXIT,
                    kMaximumCountdownSeconds * 1000 + 5000, &result)) {
                const DWORD error = GetLastError();
                Wh_Log(L"Explorer countdown request failed: %lu", error);
                // A denied message never reached the receiver. Other failures
                // may have left an active countdown, so cancel this request.
                return error == ERROR_ACCESS_DENIED;
            }
            return result ==
                   static_cast<DWORD_PTR>(ExplorerCountdownResult::Proceed);
        }
    }

    Wh_Log(L"Explorer countdown receiver unavailable; allowing power action");
    return true;
}

bool RunCountdown(PowerAction action, int seconds, bool dispatchComCalls = true) {
    CountdownActivityGuard activity;
    if (!activity.Begin()) {
        Wh_Log(L"Countdown already active in this process or unloading");
        return false;
    }

    bool proceed;
    if (g_isStartMenuHost) {
        // Explorer takes the shared mutex when it displays the overlay.
        // Holding it here would make Explorer reject this same request.
        proceed = RunCountdownInExplorer(action) &&
                  !g_unloading.load(std::memory_order_acquire);
    } else {
        HANDLE mutex = AcquireCountdownMutex();
        if (mutex == INVALID_HANDLE_VALUE) {
            Wh_Log(L"A countdown is already active; blocking duplicate action");
            return false;
        }
        if (!mutex) {
            Wh_Log(L"CreateMutexW failed: %lu; allowing power action",
                   GetLastError());
            return true;
        }

        proceed = RunLocalCountdown(action, seconds, dispatchComCalls);
        ReleaseCountdownMutex(mutex);
    }
    Wh_Log(L"Countdown result: %ls", proceed ? L"execute" : L"cancel");
    return proceed;
}

LRESULT CALLBACK ExplorerCountdownWindowProc(HWND hWnd, UINT message,
                                             WPARAM wParam, LPARAM lParam) {
    if (message != g_explorerCountdownMessage) {
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }

    // This message can cross integrity levels. It only requests UI and can
    // never initiate a power action. Ignore posted or stale requests.
    if (!(InSendMessageEx(nullptr) & ISMEX_SEND) ||
        g_unloading.load(std::memory_order_acquire) ||
        wParam > static_cast<WPARAM>(PowerAction::Hibernate) ||
        GetTickCount64() - static_cast<ULONGLONG>(lParam) >
            kExplorerCountdownRequestMaxAgeMs) {
        return static_cast<LRESULT>(ExplorerCountdownResult::Cancel);
    }

    const auto action = static_cast<PowerAction>(wParam);
    const int seconds = GetCountdownSeconds(action);
    const bool proceed = seconds == 0 || RunCountdown(action, seconds, false);
    return static_cast<LRESULT>(proceed ? ExplorerCountdownResult::Proceed
                                        : ExplorerCountdownResult::Cancel);
}

DWORD WINAPI ExplorerCountdownThread(void*) {
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = ExplorerCountdownWindowProc;
    windowClass.hInstance = g_modModule;
    windowClass.lpszClassName = kExplorerCountdownWindowClass;
    if (!RegisterClassExW(&windowClass)) {
        Wh_Log(L"Couldn't register Explorer countdown receiver: %lu", GetLastError());
        return 0;
    }

    HWND receiver = CreateWindowExW(0, kExplorerCountdownWindowClass, nullptr,
                                    0, 0, 0, 0, 0, HWND_MESSAGE, nullptr,
                                    g_modModule, nullptr);
    if (!receiver) {
        Wh_Log(L"Couldn't create Explorer countdown receiver: %lu", GetLastError());
    } else if (!ChangeWindowMessageFilterEx(
                   receiver, g_explorerCountdownMessage, MSGFLT_ALLOW, nullptr)) {
        Wh_Log(L"Couldn't enable Start menu countdown requests: %lu", GetLastError());
    } else {
        Wh_Log(L"Explorer countdown receiver ready");
        while (MsgWaitForMultipleObjectsEx(
                   1, &g_explorerCountdownStopEvent, INFINITE, QS_ALLINPUT,
                   MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0 + 1) {
            MSG message;
            while (WaitForSingleObject(g_explorerCountdownStopEvent, 0) == WAIT_TIMEOUT &&
                   PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                DispatchMessageW(&message);
            }
        }
    }

    if (receiver) {
        DestroyWindow(receiver);
    }
    UnregisterClassW(kExplorerCountdownWindowClass, g_modModule);
    return 0;
}

bool IsLocalMachineName(const wchar_t* machineName) {
    if (!machineName || !*machineName) {
        return true;
    }

    while (*machineName == L'\\') {
        machineName++;
    }

    wchar_t localName[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD localNameLength = std::size(localName);
    if (!GetComputerNameW(localName, &localNameLength)) {
        return false;
    }

    return _wcsicmp(machineName, localName) == 0 ||
           _wcsicmp(machineName, L"localhost") == 0 ||
           _wcsicmp(machineName, L".") == 0;
}

bool ConfirmAction(PowerAction action, const wchar_t* apiName) {
    if (g_unloading.load(std::memory_order_acquire)) {
        return true;
    }

    const int seconds = GetCountdownSeconds(action);
    if (seconds == 0) {
        Wh_Log(L"Intercepted %ls in process %lu; countdown disabled",
               apiName, GetCurrentProcessId());
        return true;
    }

    Wh_Log(L"Intercepted %ls in process %lu; countdown: %d seconds",
           apiName, GetCurrentProcessId(), seconds);
    return RunCountdown(action, seconds);
}

BOOL WINAPI ExitWindowsEx_Hook(UINT flags, DWORD reason) {
    if (g_bypassHooks || g_unloading.load(std::memory_order_acquire)) {
        return ExitWindowsEx_Original(flags, reason);
    }

    constexpr UINT kShutdownFlags =
        EWX_SHUTDOWN | EWX_POWEROFF | EWX_HYBRID_SHUTDOWN;

    const bool isShutdown = (flags & kShutdownFlags) != 0;
    const bool isRestart = (flags & EWX_REBOOT) != 0;

    PowerAction action{};
    bool handledAction = false;

    if (isRestart) {
        action = PowerAction::Restart;
        handledAction = true;
    } else if (isShutdown) {
        action = PowerAction::Shutdown;
        handledAction = true;
    }

    if (handledAction && !ConfirmAction(action, L"ExitWindowsEx")) {
        SetLastError(ERROR_CANCELLED);
        return FALSE;
    }

    BypassHooksGuard bypass;
    return ExitWindowsEx_Original(flags, reason);
}

DWORD WINAPI InitiateShutdownW_Hook(LPWSTR machineName,
                                    LPWSTR message,
                                    DWORD gracePeriod,
                                    DWORD shutdownFlags,
                                    DWORD reason) {
    if (g_bypassHooks || g_unloading.load(std::memory_order_acquire)) {
        return InitiateShutdownW_Original(machineName, message, gracePeriod,
                                          shutdownFlags, reason);
    }

    const bool isRestart = (shutdownFlags & SHUTDOWN_RESTART) != 0;

    if (IsLocalMachineName(machineName)) {
        const PowerAction action = isRestart
                                       ? PowerAction::Restart
                                       : PowerAction::Shutdown;
        if (!ConfirmAction(action, L"InitiateShutdownW")) {
            return ERROR_CANCELLED;
        }
    }

    BypassHooksGuard bypass;
    return InitiateShutdownW_Original(machineName, message, gracePeriod,
                                      shutdownFlags, reason);
}

BOOL WINAPI InitiateSystemShutdownExW_Hook(LPWSTR machineName,
                                           LPWSTR message,
                                           DWORD timeout,
                                           BOOL forceAppsClosed,
                                           BOOL rebootAfterShutdown,
                                           DWORD reason) {
    if (g_bypassHooks || g_unloading.load(std::memory_order_acquire)) {
        return InitiateSystemShutdownExW_Original(
            machineName, message, timeout, forceAppsClosed,
            rebootAfterShutdown, reason);
    }

    if (IsLocalMachineName(machineName)) {
        const PowerAction action = rebootAfterShutdown
                                       ? PowerAction::Restart
                                       : PowerAction::Shutdown;
        if (!ConfirmAction(action, L"InitiateSystemShutdownExW")) {
            SetLastError(ERROR_CANCELLED);
            return FALSE;
        }
    }

    BypassHooksGuard bypass;
    return InitiateSystemShutdownExW_Original(
        machineName, message, timeout, forceAppsClosed,
        rebootAfterShutdown, reason);
}

BOOLEAN WINAPI SetSuspendState_Hook(BOOLEAN hibernate,
                                    BOOLEAN force,
                                    BOOLEAN disableWakeEvents) {
    if (g_bypassHooks || g_unloading.load(std::memory_order_acquire)) {
        return SetSuspendState_Original(hibernate, force, disableWakeEvents);
    }

    const PowerAction action = hibernate
                                   ? PowerAction::Hibernate
                                   : PowerAction::Sleep;
    if (!ConfirmAction(action, L"SetSuspendState")) {
        SetLastError(ERROR_CANCELLED);
        return FALSE;
    }

    BypassHooksGuard bypass;
    return SetSuspendState_Original(hibernate, force, disableWakeEvents);
}

BOOL WINAPI SetSystemPowerState_Hook(BOOL suspend, BOOL force) {
    if (g_bypassHooks || g_unloading.load(std::memory_order_acquire)) {
        return SetSystemPowerState_Original(suspend, force);
    }

    const PowerAction action = suspend
                                   ? PowerAction::Sleep
                                   : PowerAction::Hibernate;
    if (!ConfirmAction(action, L"SetSystemPowerState")) {
        SetLastError(ERROR_CANCELLED);
        return FALSE;
    }

    BypassHooksGuard bypass;
    return SetSystemPowerState_Original(suspend, force);
}

bool MapNativePowerAction(POWER_ACTION systemAction,
                          SYSTEM_POWER_STATE minimumState,
                          PowerAction* action) {
    switch (systemAction) {
        case PowerActionSleep:
            *action = minimumState == PowerSystemHibernate
                          ? PowerAction::Hibernate
                          : PowerAction::Sleep;
            return true;

        case PowerActionHibernate:
            *action = PowerAction::Hibernate;
            return true;

        case PowerActionShutdownReset:
            *action = PowerAction::Restart;
            return true;

        case PowerActionShutdown:
        case PowerActionShutdownOff:
            *action = PowerAction::Shutdown;
            return true;

        default:
            return false;
    }
}

NTSTATUS NTAPI NtInitiatePowerAction_Hook(POWER_ACTION systemAction,
                                          SYSTEM_POWER_STATE minimumState,
                                          ULONG flags,
                                          BOOLEAN asynchronous) {
    if (g_bypassHooks || g_unloading.load(std::memory_order_acquire)) {
        return NtInitiatePowerAction_Original(systemAction, minimumState,
                                              flags, asynchronous);
    }

    PowerAction action{};
    if (MapNativePowerAction(systemAction, minimumState, &action) &&
        !ConfirmAction(action, L"NtInitiatePowerAction")) {
        return kStatusCancelled;
    }

    BypassHooksGuard bypass;
    return NtInitiatePowerAction_Original(systemAction, minimumState,
                                          flags, asynchronous);
}

NTSTATUS NTAPI NtSetSystemPowerState_Hook(POWER_ACTION systemAction,
                                          SYSTEM_POWER_STATE minimumState,
                                          ULONG flags) {
    if (g_bypassHooks || g_unloading.load(std::memory_order_acquire)) {
        return NtSetSystemPowerState_Original(systemAction, minimumState,
                                              flags);
    }

    PowerAction action{};
    if (MapNativePowerAction(systemAction, minimumState, &action) &&
        !ConfirmAction(action, L"NtSetSystemPowerState")) {
        return kStatusCancelled;
    }

    BypassHooksGuard bypass;
    return NtSetSystemPowerState_Original(systemAction, minimumState, flags);
}

bool InitializeModModuleHandle() {
    return GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&CountdownWindowProc),
        &g_modModule) != FALSE;
}

bool RegisterCountdownWindowClass() {
    swprintf(g_countdownWindowClassName,
             std::size(g_countdownWindowClassName),
             L"Windhawk_%ls_%lu",
             WH_MOD_ID,
             GetCurrentProcessId());

    WNDCLASSEXW windowClass{
        .cbSize = sizeof(windowClass),
        .style = CS_HREDRAW | CS_VREDRAW,
        .lpfnWndProc = CountdownWindowProc,
        .hInstance = g_modModule,
        .hCursor = LoadCursorW(nullptr, IDC_ARROW),
        .lpszClassName = g_countdownWindowClassName,
    };

    g_countdownWindowClassAtom = RegisterClassExW(&windowClass);
    if (!g_countdownWindowClassAtom) {
        Wh_Log(L"RegisterClassExW failed: %lu", GetLastError());
        return false;
    }

    return true;
}

template <typename FunctionPointer>
bool HookExport(HMODULE module, const char* functionName,
                FunctionPointer hookFunction, FunctionPointer* originalFunction) {
    if (!module) {
        Wh_Log(L"Module unavailable; skipping %S", functionName);
        return false;
    }
    auto target = reinterpret_cast<FunctionPointer>(
        GetProcAddress(module, functionName));
    if (!target) {
        Wh_Log(L"Couldn't find %S", functionName);
        return false;
    }
    if (!WindhawkUtils::SetFunctionHook(target, hookFunction, originalFunction)) {
        Wh_Log(L"Couldn't hook %S", functionName);
        return false;
    }
    Wh_Log(L"Hooked %S", functionName);
    return true;
}

void ClosePowerModules() {
    if (g_powrprof) {
        FreeLibrary(g_powrprof);
        g_powrprof = nullptr;
    }
    if (g_advapi32) {
        FreeLibrary(g_advapi32);
        g_advapi32 = nullptr;
    }
}

void CloseLifecycleHandles() {
    if (g_countdownStopEvent) {
        CloseHandle(g_countdownStopEvent);
        g_countdownStopEvent = nullptr;
    }

    if (g_countdownIdleEvent) {
        CloseHandle(g_countdownIdleEvent);
        g_countdownIdleEvent = nullptr;
    }
}

}  // namespace

BOOL Wh_ModInit() {
    LoadSettings();

    wchar_t processPath[MAX_PATH]{};
    GetModuleFileNameW(nullptr, processPath, std::size(processPath));
    Wh_Log(L"Initializing in process %lu: %ls",
           GetCurrentProcessId(), processPath);

    const wchar_t* fileName = wcsrchr(processPath, L'\\');
    fileName = fileName ? fileName + 1 : processPath;
    g_isStartMenuHost = _wcsicmp(fileName, L"StartMenuExperienceHost.exe") == 0;
    g_isExplorer = _wcsicmp(fileName, L"explorer.exe") == 0;
    if (g_isStartMenuHost || g_isExplorer) {
        g_explorerCountdownMessage = RegisterWindowMessageW(
            L"Windhawk_" WH_MOD_ID L"_StartCountdown");
    }

    if (!InitializeModModuleHandle()) {
        Wh_Log(L"Couldn't resolve the mod module handle: %lu",
               GetLastError());
        return FALSE;
    }

    g_countdownStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_countdownIdleEvent = CreateEventW(nullptr, TRUE, TRUE, nullptr);
    if (!g_countdownStopEvent || !g_countdownIdleEvent) {
        Wh_Log(L"Couldn't create lifecycle events: %lu", GetLastError());
        CloseLifecycleHandles();
        return FALSE;
    }

    if (!RegisterCountdownWindowClass()) {
        // Never reuse an existing class: its WndProc might belong to an
        // unloaded instance of this mod.
        CloseLifecycleHandles();
        return FALSE;
    }

    // Shell processes can load these DLLs after mod initialization. Keep a
    // reference to each loaded module until Windhawk has removed the hooks.
    g_advapi32 = LoadLibraryExW(
        L"advapi32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    g_powrprof = LoadLibraryExW(
        L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);

    const HMODULE user32 = GetModuleHandleW(L"user32.dll");
    const HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
    const HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");

    bool hooked = false;
    hooked |= HookExport(user32, "ExitWindowsEx",
                         ExitWindowsEx_Hook,
                         &ExitWindowsEx_Original);
    hooked |= HookExport(g_advapi32, "InitiateShutdownW",
                         InitiateShutdownW_Hook,
                         &InitiateShutdownW_Original);
    hooked |= HookExport(g_advapi32, "InitiateSystemShutdownExW",
                         InitiateSystemShutdownExW_Hook,
                         &InitiateSystemShutdownExW_Original);
    hooked |= HookExport(g_powrprof, "SetSuspendState",
                         SetSuspendState_Hook,
                         &SetSuspendState_Original);
    hooked |= HookExport(kernel32, "SetSystemPowerState",
                         SetSystemPowerState_Hook,
                         &SetSystemPowerState_Original);
    hooked |= HookExport(ntdll, "NtInitiatePowerAction",
                         NtInitiatePowerAction_Hook,
                         &NtInitiatePowerAction_Original);
    hooked |= HookExport(ntdll, "NtSetSystemPowerState",
                         NtSetSystemPowerState_Hook,
                         &NtSetSystemPowerState_Original);

    if (!hooked) {
        Wh_Log(L"No supported power API could be hooked");
        ClosePowerModules();
        UnregisterClassW(g_countdownWindowClassName, g_modModule);
        g_countdownWindowClassAtom = 0;
        CloseLifecycleHandles();
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isExplorer || !g_explorerCountdownMessage) {
        return;
    }

    g_explorerCountdownStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_explorerCountdownStopEvent) {
        g_explorerCountdownThread = CreateThread(
            nullptr, 0, ExplorerCountdownThread, nullptr, 0, nullptr);
    }
    if (!g_explorerCountdownThread) {
        Wh_Log(L"Couldn't start Explorer countdown receiver: %lu", GetLastError());
    }
}

void Wh_ModBeforeUninit() {
    AcquireSRWLockExclusive(&g_countdownLifecycleLock);
    g_unloading.store(true, std::memory_order_release);
    if (g_countdownStopEvent) {
        SetEvent(g_countdownStopEvent);
    }
    ReleaseSRWLockExclusive(&g_countdownLifecycleLock);

    if (g_explorerCountdownStopEvent) {
        SetEvent(g_explorerCountdownStopEvent);
    }
    if (g_explorerCountdownThread) {
        WaitForSingleObject(g_explorerCountdownThread, INFINITE);
        CloseHandle(g_explorerCountdownThread);
        g_explorerCountdownThread = nullptr;
    }
    if (g_explorerCountdownStopEvent) {
        CloseHandle(g_explorerCountdownStopEvent);
        g_explorerCountdownStopEvent = nullptr;
    }

    if (g_countdownIdleEvent) {
        if (WaitForSingleObject(g_countdownIdleEvent, INFINITE) == WAIT_FAILED) {
            Wh_Log(L"Failed waiting for the countdown thread to stop: %lu",
                   GetLastError());
        }
    }
}

void Wh_ModUninit() {
    if (g_countdownWindowClassAtom) {
        if (!UnregisterClassW(g_countdownWindowClassName, g_modModule)) {
            Wh_Log(L"UnregisterClassW failed: %lu", GetLastError());
        }
        g_countdownWindowClassAtom = 0;
    }

    ClosePowerModules();
    CloseLifecycleHandles();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

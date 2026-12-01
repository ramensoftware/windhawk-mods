// ==WindhawkMod==
// @id              keyboard-wheel
// @name            Keyboard Wheel
// @description     Use Alt + Arrow keys for continuous scrolling with automatic momentum.
// @version         1.4.0
// @author          rockinggreninja-bot
// @github          https://github.com/rockinggreninja-bot
// @include         windhawk.exe
// @compilerOptions -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Keyboard Wheel

Use Alt + Arrow keys for continuous scrolling.

- Alt + Up: Scroll up.
- Alt + Down: Scroll down.
- Alt + Left: Scroll left.
- Alt + Right: Scroll right.

Hold an arrow key to scroll continuously.
Release Alt or the arrow key to start automatic deceleration.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- ScrollAmount: 120
  $name: Scrolling speed
  $description: Higher values produce faster continuous scrolling.
  #! $min: 30
  #! $max: 600

- EnableHorizontalScroll: true
  $name: Enable horizontal scrolling
  $description: Allow Alt + Left and Alt + Right.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_utils.h>
#include <cmath>

namespace
{
    constexpr UINT TIMER_INTERVAL = 16;
    constexpr double MOMENTUM_DECAY = 0.94;
    constexpr double MOMENTUM_STOP_THRESHOLD = 12.0;

    HHOOK g_keyboardHook = nullptr;
    HANDLE g_readyEvent = nullptr;
    HANDLE g_thread = nullptr;

    DWORD g_threadId = 0;
    UINT_PTR g_timerId = 0;

    volatile LONG g_shuttingDown = 0;
    volatile LONG g_threadReady = 0;

    volatile LONG g_scrollAmount = 120;
    volatile LONG g_horizontalEnabled = 1;

    // Scrolling state is accessed only on the message thread.
    int g_activeDirection = 0;
    int g_lastDirection = 0;

    double g_velocity = 0.0;
    double g_fractionalDelta = 0.0;

    ULONGLONG g_lastTick = 0;

    bool g_consumedKeys[256] = {};

    LONG ReadAtomic(volatile LONG* value)
    {
        return InterlockedCompareExchange(value, 0, 0);
    }

    void LoadSettings()
    {
        LONG speed = Wh_GetIntValue(L"ScrollAmount", 120);

        if (speed < 30)
            speed = 30;

        if (speed > 600)
            speed = 600;

        InterlockedExchange(&g_scrollAmount, speed);

        InterlockedExchange(
            &g_horizontalEnabled,
            Wh_GetIntValue(L"EnableHorizontalScroll", 1) ? 1 : 0
        );

        Wh_Log(
            L"Settings loaded: speed=%d, horizontal=%d",
            speed,
            ReadAtomic(&g_horizontalEnabled)
        );
    }

    int GetDirection(DWORD vk)
    {
        switch (vk)
        {
            case VK_UP:
                return 1;

            case VK_DOWN:
                return -1;

            case VK_RIGHT:
                return 2;

            case VK_LEFT:
                return -2;
        }

        return 0;
    }

    bool IsHorizontal(int direction)
    {
        return direction == 2 || direction == -2;
    }

    bool IsAltOnlyPressed(const KBDLLHOOKSTRUCT* key)
    {
        const bool altDown =
            (key->flags & LLKHF_ALTDOWN) != 0;

        const bool ctrlDown =
            (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;

        const bool shiftDown =
            (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;

        const bool winDown =
            (GetAsyncKeyState(VK_LWIN) & 0x8000) != 0 ||
            (GetAsyncKeyState(VK_RWIN) & 0x8000) != 0;

        return altDown &&
               !ctrlDown &&
               !shiftDown &&
               !winDown;
    }

    void ClearMomentum()
    {
        g_velocity = 0.0;
        g_fractionalDelta = 0.0;
        g_lastDirection = 0;
    }

    void StopActiveScrolling()
    {
        // Stop constant-speed scrolling.
        // Keep velocity and direction for automatic momentum.
        g_activeDirection = 0;
    }

    void SendWheelDelta(int delta, bool horizontal)
    {
        if (delta == 0)
            return;

        INPUT input = {};
        input.type = INPUT_MOUSE;

        input.mi.dwFlags = horizontal
            ? MOUSEEVENTF_HWHEEL
            : MOUSEEVENTF_WHEEL;

        input.mi.mouseData = static_cast<DWORD>(delta);

        SendInput(1, &input, sizeof(INPUT));
    }

    void ScrollTimerTick()
    {
        const ULONGLONG now = GetTickCount64();

        double elapsed = 0.016;

        if (g_lastTick != 0 && now > g_lastTick)
        {
            elapsed =
                static_cast<double>(now - g_lastTick) / 1000.0;

            if (elapsed > 0.05)
                elapsed = 0.05;
        }

        g_lastTick = now;

        if (g_activeDirection != 0)
        {
            // Read the latest speed setting on every tick.
            const double speed =
                static_cast<double>(ReadAtomic(&g_scrollAmount));

            // Continuous scrolling speed.
            g_velocity = speed * 10.0;
            g_lastDirection = g_activeDirection;
        }
        else
        {
            // Always apply momentum after releasing the keys.
            if (g_lastDirection == 0 || g_velocity <= 0.0)
                return;

            const double decay =
                std::pow(MOMENTUM_DECAY, elapsed / 0.016);

            g_velocity *= decay;

            if (g_velocity < MOMENTUM_STOP_THRESHOLD)
            {
                ClearMomentum();
                return;
            }
        }

        const int direction =
            g_activeDirection != 0
                ? g_activeDirection
                : g_lastDirection;

        if (direction == 0)
            return;

        const bool horizontal = IsHorizontal(direction);

        if (horizontal && !ReadAtomic(&g_horizontalEnabled))
        {
            g_activeDirection = 0;
            ClearMomentum();
            return;
        }

        const double sign = direction > 0 ? 1.0 : -1.0;

        g_fractionalDelta +=
            sign * g_velocity * elapsed;

        const int delta =
            static_cast<int>(g_fractionalDelta);

        if (delta != 0)
        {
            g_fractionalDelta -= delta;
            SendWheelDelta(delta, horizontal);
        }
    }

    LRESULT CALLBACK KeyboardHookProc(
        int code,
        WPARAM wParam,
        LPARAM lParam)
    {
        if (code != HC_ACTION ||
            ReadAtomic(&g_shuttingDown))
        {
            return CallNextHookEx(
                g_keyboardHook,
                code,
                wParam,
                lParam
            );
        }

        const KBDLLHOOKSTRUCT* key =
            reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);

        if (key->flags & LLKHF_INJECTED)
        {
            return CallNextHookEx(
                g_keyboardHook,
                code,
                wParam,
                lParam
            );
        }

        const bool keyDown =
            wParam == WM_KEYDOWN ||
            wParam == WM_SYSKEYDOWN;

        const bool keyUp =
            wParam == WM_KEYUP ||
            wParam == WM_SYSKEYUP;

        // Releasing Alt starts momentum.
        if (key->vkCode == VK_MENU ||
            key->vkCode == VK_LMENU ||
            key->vkCode == VK_RMENU)
        {
            if (keyUp && g_activeDirection != 0)
                StopActiveScrolling();

            return CallNextHookEx(
                g_keyboardHook,
                code,
                wParam,
                lParam
            );
        }

        if (key->vkCode >= 256)
        {
            return CallNextHookEx(
                g_keyboardHook,
                code,
                wParam,
                lParam
            );
        }

        const int direction = GetDirection(key->vkCode);

        if (direction == 0)
        {
            return CallNextHookEx(
                g_keyboardHook,
                code,
                wParam,
                lParam
            );
        }

        const DWORD vk = key->vkCode;

        // Handle intercepted key repeats and matching key-up.
        if (g_consumedKeys[vk])
        {
            if (keyUp)
            {
                g_consumedKeys[vk] = false;

                if (g_activeDirection == direction)
                    StopActiveScrolling();

                return 1;
            }

            if (keyDown)
                return 1;
        }

        if (keyDown && IsAltOnlyPressed(key))
        {
            if (IsHorizontal(direction) &&
                !ReadAtomic(&g_horizontalEnabled))
            {
                return CallNextHookEx(
                    g_keyboardHook,
                    code,
                    wParam,
                    lParam
                );
            }

            g_consumedKeys[vk] = true;

            // Switching direction starts a fresh movement.
            if (g_lastDirection != direction)
                ClearMomentum();

            g_activeDirection = direction;
            g_lastDirection = direction;
            g_lastTick = GetTickCount64();

            return 1;
        }

        return CallNextHookEx(
            g_keyboardHook,
            code,
            wParam,
            lParam
        );
    }

    DWORD WINAPI MessageThreadProc(void*)
    {
        MSG msg = {};

        PeekMessageW(
            &msg,
            nullptr,
            WM_USER,
            WM_USER,
            PM_NOREMOVE
        );

        g_keyboardHook = SetWindowsHookExW(
            WH_KEYBOARD_LL,
            KeyboardHookProc,
            nullptr,
            0
        );

        if (!g_keyboardHook)
        {
            InterlockedExchange(&g_threadReady, -1);
            SetEvent(g_readyEvent);
            return 0;
        }

        g_timerId = SetTimer(
            nullptr,
            0,
            TIMER_INTERVAL,
            nullptr
        );

        if (!g_timerId)
        {
            UnhookWindowsHookEx(g_keyboardHook);
            g_keyboardHook = nullptr;

            InterlockedExchange(&g_threadReady, -1);
            SetEvent(g_readyEvent);
            return 0;
        }

        InterlockedExchange(&g_threadReady, 1);
        SetEvent(g_readyEvent);

        while (true)
        {
            const BOOL result = GetMessageW(
                &msg,
                nullptr,
                0,
                0
            );

            if (result <= 0)
                break;

            if (msg.message == WM_TIMER &&
                msg.wParam == g_timerId)
            {
                ScrollTimerTick();
                continue;
            }

            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (g_timerId)
        {
            KillTimer(nullptr, g_timerId);
            g_timerId = 0;
        }

        if (g_keyboardHook)
        {
            UnhookWindowsHookEx(g_keyboardHook);
            g_keyboardHook = nullptr;
        }

        return 0;
    }
}

// ============================================================
// Windhawk callbacks
// ============================================================

BOOL Wh_ModInit()
{
    LoadSettings();

    InterlockedExchange(&g_shuttingDown, 0);
    InterlockedExchange(&g_threadReady, 0);

    g_activeDirection = 0;
    g_lastDirection = 0;
    g_velocity = 0.0;
    g_fractionalDelta = 0.0;
    g_lastTick = 0;

    for (int i = 0; i < 256; ++i)
        g_consumedKeys[i] = false;

    g_readyEvent = CreateEventW(
        nullptr,
        TRUE,
        FALSE,
        nullptr
    );

    if (!g_readyEvent)
        return FALSE;

    g_thread = CreateThread(
        nullptr,
        0,
        MessageThreadProc,
        nullptr,
        0,
        &g_threadId
    );

    if (!g_thread)
    {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }

    WaitForSingleObject(g_readyEvent, INFINITE);

    if (ReadAtomic(&g_threadReady) != 1)
    {
        InterlockedExchange(&g_shuttingDown, 1);

        WaitForSingleObject(g_thread, INFINITE);

        CloseHandle(g_thread);
        CloseHandle(g_readyEvent);

        g_thread = nullptr;
        g_readyEvent = nullptr;
        g_threadId = 0;

        return FALSE;
    }

    Wh_Log(L"Keyboard Wheel initialized.");

    return TRUE;
}

void Wh_ModSettingsChanged()
{
    LoadSettings();
}

void Wh_ModUninit()
{
    InterlockedExchange(&g_shuttingDown, 1);

    if (g_threadId)
    {
        PostThreadMessageW(
            g_threadId,
            WM_QUIT,
            0,
            0
        );
    }

    if (g_thread)
    {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }

    if (g_readyEvent)
    {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }

    g_threadId = 0;

    Wh_Log(L"Keyboard Wheel stopped.");
}

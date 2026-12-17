// ==WindhawkMod==
// @id              taskbar-hide
// @name            Taskbar Hide
// @description     Hide the taskbar completely and bring it back whenever you need it.
// @version         1.0.0
// @author          Talos
// @github          https://github.com/Talos-Sentries101
// @license         MIT
// @include         explorer.exe
// @compilerOptions -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Hotkey Toggle — AppBar Hook Edition

This version does NOT use Windows' built-in Auto-hide setting and does NOT use
SPI_SETWORKAREA. It hooks Explorer's SHAppBarMessage calls for the real taskbar
windows and collapses the taskbar's AppBar rectangle to zero thickness while
hidden. It also blocks normal ShowWindow/SetWindowPos attempts that try to show
the taskbar again.

- Hidden: Shell_TrayWnd and Shell_SecondaryTrayWnd are hidden, and their AppBar
  reservation is collapsed to zero thickness.
- Shown: the saved AppBar rectangle is submitted again, then the taskbar window
  is restored.
- The Start menu is not targeted; it remains a separate shell window.
- The Windows Auto-hide setting is not read or changed.
- Default toggle hotkey: Ctrl+Alt+T.
- Default temporary-reveal hotkey: Ctrl+Alt+Space. It shows the taskbar for
  the configured number of seconds, then hides it again if the saved preference
  is hidden.
- Startup behavior defaults to "previous": the last user-selected hidden/shown
  preference is stored using Windhawk's per-mod local storage. A first run with
  no saved state starts visible.
- Temporary reveal does not overwrite the saved visibility preference.
- The reveal duration defaults to 5 seconds (configurable from 1 to 60).

The hook affects only windows whose class is Shell_TrayWnd or
Shell_SecondaryTrayWnd. It does not hide the Start menu, notification flyouts,
or other Explorer windows. The AppBar-hook implementation remains dependent on
Explorer's use of SHAppBarMessage and should be tested on the target Windows build.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: Ctrl+Alt+T
  $name: Toggle hotkey
  $description: "Toggle the persistent hidden/shown preference."
- revealHotkey: Ctrl+Alt+Space
  $name: Temporary reveal hotkey
  $description: "Show the taskbar temporarily, then hide it again if the saved preference is hidden."
- startupBehavior: previous
  $name: Startup behavior
  $options:
    - previous: Restore previous visibility state
    - hidden: Always start hidden
    - visible: Always start visible
- revealDurationSeconds: 5
  $name: Temporary reveal duration (seconds)
  $description: "Clamped to 1-60 seconds."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>

#include <atomic>
#include <cwctype>
#include <cwchar>
#include <cstdlib>
#include <string>
#include <vector>

namespace {

constexpr UINT kToggleHotkeyId = 1;
constexpr UINT kRevealHotkeyId = 2;
constexpr UINT_PTR kTimerInit = 1;
constexpr UINT_PTR kTimerEnforce = 2;
constexpr UINT_PTR kTimerDiscover = 3;
constexpr UINT_PTR kTimerReveal = 4;
constexpr UINT kInitIntervalMs = 500;
constexpr UINT kEnforceIntervalMs = 100;
constexpr UINT kDiscoverIntervalMs = 1000;
constexpr int kInitMaxTries = 60;
constexpr wchar_t kWndClass[] = L"WindhawkTaskbarHotkeyToggleWndV41";

HANDLE g_thread = nullptr;
HANDLE g_stopEvent = nullptr;
std::atomic<HWND> g_messageWindow{nullptr};
std::atomic<bool> g_hidden{false};

// Worker-thread state.
bool g_active = false;
bool g_preferredHidden = false; // Persisted user preference, not temporary visibility.
bool g_temporaryRevealActive = false;
int g_revealDurationSeconds = 5;
int g_initTries = 0;
UINT g_toggleMods = 0;
UINT g_toggleVk = 0;
UINT g_revealMods = 0;
UINT g_revealVk = 0;
bool g_toggleHotkeyRegistered = false;
bool g_revealHotkeyRegistered = false;

struct TaskbarEntry {
    HWND hwnd = nullptr;
    RECT originalRect = {};
    UINT edge = ABE_BOTTOM;
    bool wasVisible = true;
};
std::vector<TaskbarEntry> g_taskbars;

using SHAppBarMessageFn = decltype(&SHAppBarMessage);
using ShowWindowFn = decltype(&ShowWindow);
using SetWindowPosFn = decltype(&SetWindowPos);

SHAppBarMessageFn g_SHAppBarMessage_Original = nullptr;
ShowWindowFn g_ShowWindow_Original = nullptr;
SetWindowPosFn g_SetWindowPos_Original = nullptr;

// ---------------------------------------------------------------- hotkey parse

std::wstring Trim(const std::wstring& s) {
    size_t b = 0, e = s.size();
    while (b < e && iswspace(s[b])) b++;
    while (e > b && iswspace(s[e - 1])) e--;
    return s.substr(b, e - b);
}

std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = (wchar_t)towlower(c);
    return s;
}

UINT KeyFromName(const std::wstring& t) {
    if (t.size() == 1) {
        wchar_t c = t[0];
        if (c >= L'a' && c <= L'z') return (UINT)(c - L'a' + L'A');
        if (c >= L'0' && c <= L'9') return (UINT)c;
        switch (c) {
            case L'`': return VK_OEM_3;
            case L'-': return VK_OEM_MINUS;
            case L'=': return VK_OEM_PLUS;
            case L'[': return VK_OEM_4;
            case L']': return VK_OEM_6;
            case L'\\': return VK_OEM_5;
            case L';': return VK_OEM_1;
            case L'\'': return VK_OEM_7;
            case L',': return VK_OEM_COMMA;
            case L'.': return VK_OEM_PERIOD;
            case L'/': return VK_OEM_2;
        }
        return 0;
    }

    if (t.size() >= 2 && t[0] == L'f' && t.size() <= 3) {
        int n = 0;
        for (size_t i = 1; i < t.size(); i++) {
            if (t[i] < L'0' || t[i] > L'9') return 0;
            n = n * 10 + (t[i] - L'0');
        }
        if (n >= 1 && n <= 24) return (UINT)(VK_F1 + n - 1);
    }

    struct Named { const wchar_t* name; UINT vk; };
    static const Named table[] = {
        {L"space", VK_SPACE},   {L"tab", VK_TAB},        {L"enter", VK_RETURN},
        {L"return", VK_RETURN}, {L"esc", VK_ESCAPE},     {L"escape", VK_ESCAPE},
        {L"backspace", VK_BACK},{L"delete", VK_DELETE},  {L"del", VK_DELETE},
        {L"insert", VK_INSERT}, {L"ins", VK_INSERT},     {L"home", VK_HOME},
        {L"end", VK_END},       {L"pageup", VK_PRIOR},   {L"pagedown", VK_NEXT},
        {L"up", VK_UP},         {L"down", VK_DOWN},      {L"left", VK_LEFT},
        {L"right", VK_RIGHT},   {L"plus", VK_OEM_PLUS},  {L"minus", VK_OEM_MINUS},
    };
    for (const auto& n : table) {
        if (t == n.name) return n.vk;
    }
    return 0;
}

bool ParseHotkey(PCWSTR text, UINT* mods, UINT* vk) {
    *mods = 0;
    *vk = 0;
    if (!text) return false;

    std::wstring s(text);
    size_t pos = 0;
    while (pos <= s.size()) {
        size_t next = s.find(L'+', pos);
        if (next == std::wstring::npos) next = s.size();
        std::wstring tok = Lower(Trim(s.substr(pos, next - pos)));
        pos = next + 1;
        if (tok.empty()) continue;

        if (tok == L"ctrl" || tok == L"control") {
            *mods |= MOD_CONTROL;
        } else if (tok == L"alt") {
            *mods |= MOD_ALT;
        } else if (tok == L"shift") {
            *mods |= MOD_SHIFT;
        } else if (tok == L"win" || tok == L"windows") {
            *mods |= MOD_WIN;
        } else {
            if (*vk) return false;
            *vk = KeyFromName(tok);
            if (!*vk) return false;
        }
    }
    return *vk != 0;
}

void LoadHotkeySettings() {
    PCWSTR toggle = Wh_GetStringSetting(L"hotkey");
    bool toggleOk = ParseHotkey(toggle, &g_toggleMods, &g_toggleVk);
    Wh_Log(L"Toggle hotkey setting '%s': %s", toggle ? toggle : L"(null)",
           toggleOk ? L"valid" : L"invalid");
    Wh_FreeStringSetting(toggle);
    if (!toggleOk) {
        g_toggleMods = MOD_CONTROL | MOD_ALT;
        g_toggleVk = 'T';
        Wh_Log(L"Using fallback toggle hotkey Ctrl+Alt+T");
    }

    PCWSTR reveal = Wh_GetStringSetting(L"revealHotkey");
    bool revealOk = ParseHotkey(reveal, &g_revealMods, &g_revealVk);
    Wh_Log(L"Reveal hotkey setting '%s': %s", reveal ? reveal : L"(null)",
           revealOk ? L"valid" : L"invalid");
    Wh_FreeStringSetting(reveal);
    if (!revealOk) {
        g_revealMods = MOD_CONTROL | MOD_ALT;
        g_revealVk = VK_SPACE;
    }

    g_revealDurationSeconds = Wh_GetIntSetting(L"revealDurationSeconds");
    if (g_revealDurationSeconds < 1) g_revealDurationSeconds = 1;
    if (g_revealDurationSeconds > 60) g_revealDurationSeconds = 60;
    Wh_Log(L"Temporary reveal duration: %d seconds", g_revealDurationSeconds);
}

bool RegisterHotkeys(HWND hwnd) {
    if (g_toggleHotkeyRegistered) {
        UnregisterHotKey(hwnd, kToggleHotkeyId);
        g_toggleHotkeyRegistered = false;
    }
    if (g_revealHotkeyRegistered) {
        UnregisterHotKey(hwnd, kRevealHotkeyId);
        g_revealHotkeyRegistered = false;
    }

    g_toggleHotkeyRegistered = RegisterHotKey(
        hwnd, kToggleHotkeyId, g_toggleMods | MOD_NOREPEAT, g_toggleVk) != FALSE;
    if (g_toggleHotkeyRegistered) {
        Wh_Log(L"Registered toggle hotkey (modifiers=0x%X, key=0x%X)",
               g_toggleMods, g_toggleVk);
    } else {
        Wh_Log(L"Failed to register toggle hotkey: error %lu", GetLastError());
        return false;
    }

    g_revealHotkeyRegistered = RegisterHotKey(
        hwnd, kRevealHotkeyId, g_revealMods | MOD_NOREPEAT, g_revealVk) != FALSE;
    if (g_revealHotkeyRegistered) {
        Wh_Log(L"Registered temporary reveal hotkey (modifiers=0x%X, key=0x%X)",
               g_revealMods, g_revealVk);
    } else {
        Wh_Log(L"Temporary reveal hotkey registration failed: error %lu; toggle remains available",
               GetLastError());
    }
    return true;
}

// --------------------------------------------------------------- taskbar lookup

bool IsTaskbarWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;

    wchar_t cls[80] = {};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return false;

    return wcscmp(cls, L"Shell_TrayWnd") == 0 ||
           wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0;
}

template <typename F>
void ForEachTaskbar(F f) {
    HWND h = nullptr;
    while ((h = FindWindowExW(nullptr, h, L"Shell_TrayWnd", nullptr)) != nullptr) {
        f(h);
    }
    h = nullptr;
    while ((h = FindWindowExW(nullptr, h, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr) {
        f(h);
    }
}

TaskbarEntry* FindEntry(HWND hwnd) {
    for (auto& e : g_taskbars) {
        if (e.hwnd == hwnd) return &e;
    }
    return nullptr;
}

UINT DetermineTaskbarEdge(const RECT& taskbarRect, const RECT& monitorRect) {
    long dLeft = std::labs((long)taskbarRect.left - monitorRect.left);
    long dTop = std::labs((long)taskbarRect.top - monitorRect.top);
    long dRight = std::labs((long)monitorRect.right - taskbarRect.right);
    long dBottom = std::labs((long)monitorRect.bottom - taskbarRect.bottom);

    long best = dBottom;
    UINT edge = ABE_BOTTOM;
    if (dLeft < best) { best = dLeft; edge = ABE_LEFT; }
    if (dTop < best) { best = dTop; edge = ABE_TOP; }
    if (dRight < best) { edge = ABE_RIGHT; }
    return edge;
}

TaskbarEntry* CaptureTaskbar(HWND hwnd) {
    if (TaskbarEntry* existing = FindEntry(hwnd)) return existing;

    TaskbarEntry entry = {};
    entry.hwnd = hwnd;
    entry.wasVisible = IsWindowVisible(hwnd) != FALSE;

    if (!GetWindowRect(hwnd, &entry.originalRect)) {
        Wh_Log(L"GetWindowRect failed for taskbar %p (error %lu)", hwnd, GetLastError());
        return nullptr;
    }

    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (monitor && GetMonitorInfoW(monitor, &mi)) {
        entry.edge = DetermineTaskbarEdge(entry.originalRect, mi.rcMonitor);
    } else {
        entry.edge = ABE_BOTTOM;
    }

    g_taskbars.push_back(entry);
    Wh_Log(L"Captured taskbar %p edge=%u visible=%d rect=(%ld,%ld)-(%ld,%ld)",
           hwnd, entry.edge, entry.wasVisible, entry.originalRect.left,
           entry.originalRect.top, entry.originalRect.right, entry.originalRect.bottom);
    return &g_taskbars.back();
}

// ------------------------------------------------------------- AppBar handling

void CollapseAppBarRect(PAPPBARDATA data) {
    switch (data->uEdge) {
        case ABE_LEFT:   data->rc.right = data->rc.left; break;
        case ABE_RIGHT:  data->rc.left = data->rc.right; break;
        case ABE_TOP:    data->rc.bottom = data->rc.top; break;
        case ABE_BOTTOM: data->rc.top = data->rc.bottom; break;
        default: break;
    }
}

UINT_PTR WINAPI SHAppBarMessage_Hook(DWORD message, PAPPBARDATA data) {
    if (g_hidden.load(std::memory_order_relaxed) && data &&
        (message == ABM_QUERYPOS || message == ABM_SETPOS) &&
        IsTaskbarWindow(data->hWnd)) {
        CollapseAppBarRect(data);
    }

    if (!g_SHAppBarMessage_Original) return 0;
    return g_SHAppBarMessage_Original(message, data);
}

void RefreshTaskbarAppBar(TaskbarEntry& entry, bool hidden) {
    if (!IsWindow(entry.hwnd)) return;

    APPBARDATA abd = {};
    abd.cbSize = sizeof(abd);
    abd.hWnd = entry.hwnd;
    abd.uEdge = entry.edge;
    abd.rc = entry.originalRect;

    // The SHAppBarMessage hook collapses this proposed rectangle to zero
    // thickness while hidden. When shown, the saved original rectangle is used.
    UINT_PTR queryResult = SHAppBarMessage(ABM_QUERYPOS, &abd);
    UINT_PTR setResult = SHAppBarMessage(ABM_SETPOS, &abd);

    Wh_Log(L"AppBar refresh for %p hidden=%d query=%llu set=%llu rect=(%ld,%ld)-(%ld,%ld)",
           entry.hwnd, hidden, (unsigned long long)queryResult,
           (unsigned long long)setResult,
           abd.rc.left, abd.rc.top, abd.rc.right, abd.rc.bottom);

    if (!hidden && entry.wasVisible && IsWindow(entry.hwnd)) {
        SetWindowPos(entry.hwnd, nullptr, abd.rc.left, abd.rc.top,
                     abd.rc.right - abd.rc.left, abd.rc.bottom - abd.rc.top,
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

// --------------------------------------------------------------- visibility hooks

BOOL WINAPI ShowWindow_Hook(HWND hwnd, int command) {
    if (g_hidden.load(std::memory_order_relaxed) && IsTaskbarWindow(hwnd) &&
        command != SW_HIDE) {
        if (g_ShowWindow_Original) return g_ShowWindow_Original(hwnd, SW_HIDE);
        return FALSE;
    }

    if (!g_ShowWindow_Original) return FALSE;
    return g_ShowWindow_Original(hwnd, command);
}

BOOL WINAPI SetWindowPos_Hook(HWND hwnd, HWND insertAfter, int x, int y,
                              int cx, int cy, UINT flags) {
    if (g_hidden.load(std::memory_order_relaxed) && IsTaskbarWindow(hwnd) &&
        (flags & SWP_SHOWWINDOW)) {
        flags &= ~SWP_SHOWWINDOW;
        flags |= SWP_HIDEWINDOW;
    }

    if (!g_SetWindowPos_Original) return FALSE;
    return g_SetWindowPos_Original(hwnd, insertAfter, x, y, cx, cy, flags);
}

void HideTaskbarWindow(HWND hwnd) {
    if (!IsWindow(hwnd)) return;

    if (IsWindowVisible(hwnd)) {
        // Use the public APIs here. If the detours are installed, their hook
        // functions pass SW_HIDE/SWP_HIDEWINDOW through unchanged; if an
        // optional detour failed, these calls still hide the taskbar.
        ShowWindow(hwnd, SW_HIDE);
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_HIDEWINDOW);
    }
}

void RestoreTaskbarWindow(TaskbarEntry& entry) {
    if (!IsWindow(entry.hwnd)) return;

    if (entry.wasVisible) {
        // RefreshTaskbarAppBar has restored the AppBar position and moved the
        // window to the rectangle returned by ABM_QUERYPOS/ABM_SETPOS.
        ShowWindow(entry.hwnd, SW_SHOWNA);
        RedrawWindow(entry.hwnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_FRAME);
    } else {
        HideTaskbarWindow(entry.hwnd);
    }
}

void DiscoverTaskbars() {
    ForEachTaskbar([&](HWND hwnd) {
        TaskbarEntry* entry = CaptureTaskbar(hwnd);
        if (!entry) return;

        if (g_hidden.load(std::memory_order_relaxed)) {
            RefreshTaskbarAppBar(*entry, true);
            HideTaskbarWindow(hwnd);
        }
    });
}

void SetHidden(HWND hwnd, bool hide, bool savePreference) {
    if (savePreference) {
        g_preferredHidden = hide;
        if (!Wh_SetIntValue(L"lastHidden", hide ? 1 : 0)) {
            Wh_Log(L"Warning: failed to persist lastHidden=%d", hide ? 1 : 0);
        }
    }

    if (hide == g_hidden.load(std::memory_order_relaxed)) return;

    if (hide) {
        // Capture all taskbar rectangles before changing their AppBar slots.
        DiscoverTaskbars();
        g_hidden.store(true, std::memory_order_relaxed);
        Wh_Log(L"Taskbar state -> HIDDEN: collapsing AppBar reservations");

        for (auto& entry : g_taskbars) {
            if (!IsWindow(entry.hwnd)) continue;
            RefreshTaskbarAppBar(entry, true);
            HideTaskbarWindow(entry.hwnd);
        }

        SetTimer(hwnd, kTimerEnforce, kEnforceIntervalMs, nullptr);
        SetTimer(hwnd, kTimerDiscover, kDiscoverIntervalMs, nullptr);
    } else {
        KillTimer(hwnd, kTimerEnforce);
        KillTimer(hwnd, kTimerDiscover);
        Wh_Log(L"Taskbar state -> SHOWN: restoring AppBar reservations");
        g_hidden.store(false, std::memory_order_relaxed);

        for (auto& entry : g_taskbars) {
            if (!IsWindow(entry.hwnd)) continue;
            RefreshTaskbarAppBar(entry, false);
            RestoreTaskbarWindow(entry);
        }
        g_taskbars.clear();
    }
}

void BeginTemporaryReveal(HWND hwnd) {
    if (!g_preferredHidden) {
        Wh_Log(L"Temporary reveal ignored because the saved preference is visible");
        return;
    }

    g_temporaryRevealActive = true;
    KillTimer(hwnd, kTimerReveal);
    SetHidden(hwnd, false, false);
    if (!SetTimer(hwnd, kTimerReveal,
                  (UINT)(g_revealDurationSeconds * 1000), nullptr)) {
        Wh_Log(L"Failed to start temporary reveal timer (error %lu); restoring hidden state",
               GetLastError());
        g_temporaryRevealActive = false;
        if (g_preferredHidden) SetHidden(hwnd, true, false);
        return;
    }
    Wh_Log(L"Temporary reveal started for %d seconds", g_revealDurationSeconds);
}

void ApplyStartupBehavior(HWND hwnd) {
    PCWSTR behavior = Wh_GetStringSetting(L"startupBehavior");
    std::wstring mode = behavior ? Lower(Trim(behavior)) : L"previous";
    Wh_FreeStringSetting(behavior);

    bool startHidden = false;
    if (mode == L"hidden") {
        startHidden = true;
        Wh_SetIntValue(L"lastHidden", 1);
    } else if (mode == L"visible") {
        startHidden = false;
        Wh_SetIntValue(L"lastHidden", 0);
    } else {
        // "previous": on first run, default to visible for safety.
        startHidden = Wh_GetIntValue(L"lastHidden", 0) != 0;
    }

    g_preferredHidden = startHidden;
    Wh_Log(L"Startup behavior '%s' resolved to %s", mode.c_str(),
           startHidden ? L"HIDDEN" : L"VISIBLE");
    SetHidden(hwnd, startHidden, false);
}

// ------------------------------------------------------------- mod activation

bool TryActivate(HWND hwnd) {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!tray) {
        Wh_Log(L"Shell_TrayWnd not found yet (attempt %d)", g_initTries + 1);
        return ++g_initTries < kInitMaxTries;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(tray, &pid);
    if (pid != GetCurrentProcessId()) {
        Wh_Log(L"Shell_TrayWnd belongs to PID %lu, not this Explorer process %lu",
               pid, GetCurrentProcessId());
        return false;
    }

    LoadHotkeySettings();
    if (!RegisterHotkeys(hwnd)) {
        Wh_Log(L"Activation aborted because the toggle hotkey could not be registered; taskbar left visible");
        return false;
    }

    g_active = true;
    Wh_Log(L"Taskbar Hotkey Toggle active; taskbar windows will be captured when hiding");
    ApplyStartupBehavior(hwnd);
    return true;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_HOTKEY:
            if (g_active && wParam == kToggleHotkeyId) {
                Wh_Log(L"Persistent toggle hotkey pressed");
                KillTimer(hwnd, kTimerReveal);
                g_temporaryRevealActive = false;
                SetHidden(hwnd, !g_preferredHidden, true);
            } else if (g_active && wParam == kRevealHotkeyId) {
                Wh_Log(L"Temporary reveal hotkey pressed");
                BeginTemporaryReveal(hwnd);
            }
            return 0;

        case WM_TIMER:
            if (wParam == kTimerReveal) {
                KillTimer(hwnd, kTimerReveal);
                if (g_temporaryRevealActive) {
                    g_temporaryRevealActive = false;
                    Wh_Log(L"Temporary reveal expired");
                    if (g_preferredHidden) SetHidden(hwnd, true, false);
                }
            } else if (wParam == kTimerEnforce && g_hidden.load(std::memory_order_relaxed)) {
                ForEachTaskbar([](HWND taskbar) { HideTaskbarWindow(taskbar); });
            } else if (wParam == kTimerDiscover && g_hidden.load(std::memory_order_relaxed)) {
                DiscoverTaskbars();
            } else if (wParam == kTimerInit) {
                if (!TryActivate(hwnd)) {
                    KillTimer(hwnd, kTimerInit);
                    PostQuitMessage(0);
                } else if (g_active) {
                    KillTimer(hwnd, kTimerInit);
                }
            }
            return 0;

        case WM_DISPLAYCHANGE:
            if (g_hidden.load(std::memory_order_relaxed)) DiscoverTaskbars();
            return 0;

        case WM_APP: // Settings changed.
            if (g_active) {
                LoadHotkeySettings();
                if (!RegisterHotkeys(hwnd)) {
                    Wh_Log(L"New toggle hotkey could not be registered; showing taskbar to avoid lockout");
                    KillTimer(hwnd, kTimerReveal);
                    g_temporaryRevealActive = false;
                    if (g_hidden.load(std::memory_order_relaxed)) SetHidden(hwnd, false, false);
                    g_preferredHidden = false;
                    g_active = false;
                }
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------- worker

DWORD WINAPI Worker(LPVOID) {
    Wh_Log(L"Worker thread started");
    Sleep(kInitIntervalMs); // Let Windhawk apply the registered detours first.

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kWndClass;
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(0, kWndClass, L"", 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    if (!hwnd) {
        Wh_Log(L"CreateWindowEx for message window failed (error %lu)", GetLastError());
        UnregisterClassW(kWndClass, wc.hInstance);
        return 1;
    }
    g_messageWindow = hwnd;

    bool keepGoing = TryActivate(hwnd);
    if (keepGoing && !g_active) SetTimer(hwnd, kTimerInit, 1000, nullptr);

    bool quit = !keepGoing;
    MSG msg;
    while (!quit) {
        DWORD result = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE, QS_ALLINPUT);
        if (result == WAIT_OBJECT_0) break;

        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    g_messageWindow = nullptr;
    if (g_toggleHotkeyRegistered) {
        UnregisterHotKey(hwnd, kToggleHotkeyId);
        g_toggleHotkeyRegistered = false;
    }
    if (g_revealHotkeyRegistered) {
        UnregisterHotKey(hwnd, kRevealHotkeyId);
        g_revealHotkeyRegistered = false;
    }
    KillTimer(hwnd, kTimerReveal);
    g_temporaryRevealActive = false;
    if (g_hidden.load(std::memory_order_relaxed)) {
        KillTimer(hwnd, kTimerEnforce);
        KillTimer(hwnd, kTimerDiscover);
        // Unhide state before restoring so the visibility hooks pass the calls.
        g_hidden.store(false, std::memory_order_relaxed);
        for (auto& entry : g_taskbars) {
            if (!IsWindow(entry.hwnd)) continue;
            RefreshTaskbarAppBar(entry, false);
            RestoreTaskbarWindow(entry);
        }
        g_taskbars.clear();
    }

    DestroyWindow(hwnd);
    UnregisterClassW(kWndClass, wc.hInstance);
    Wh_Log(L"Worker thread exiting");
    return 0;
}

bool InstallHooks() {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
    if (!user32 || !shell32) {
        Wh_Log(L"Could not locate user32.dll or shell32.dll");
        return false;
    }

    FARPROC appBarTarget = GetProcAddress(shell32, "SHAppBarMessage");
    if (!appBarTarget || !Wh_SetFunctionHook((void*)appBarTarget,
            (void*)SHAppBarMessage_Hook, (void**)&g_SHAppBarMessage_Original)) {
        Wh_Log(L"Failed to hook shell32!SHAppBarMessage; cannot safely remove phantom AppBar space");
        return false;
    }

    FARPROC showTarget = GetProcAddress(user32, "ShowWindow");
    if (showTarget && Wh_SetFunctionHook((void*)showTarget,
            (void*)ShowWindow_Hook, (void**)&g_ShowWindow_Original)) {
        Wh_Log(L"Hooked user32!ShowWindow");
    } else {
        Wh_Log(L"Could not hook user32!ShowWindow; periodic hide enforcement remains enabled");
    }

    FARPROC posTarget = GetProcAddress(user32, "SetWindowPos");
    if (posTarget && Wh_SetFunctionHook((void*)posTarget,
            (void*)SetWindowPos_Hook, (void**)&g_SetWindowPos_Original)) {
        Wh_Log(L"Hooked user32!SetWindowPos");
    } else {
        Wh_Log(L"Could not hook user32!SetWindowPos; periodic hide enforcement remains enabled");
    }

    return true;
}

} // namespace

// ------------------------------------------------------------------ Windhawk API

BOOL Wh_ModInit() {
    Wh_Log(L"Taskbar Hotkey Toggle v4.1.0 init");
    if (!InstallHooks()) return FALSE;

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        Wh_Log(L"CreateEvent failed (error %lu)", GetLastError());
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    if (!g_thread) {
        Wh_Log(L"CreateThread failed (error %lu)", GetLastError());
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    HWND hwnd = g_messageWindow.load();
    if (hwnd) PostMessageW(hwnd, WM_APP, 0, 0);
}

void Wh_ModUninit() {
    Wh_Log(L"Taskbar Hotkey Toggle uninit");
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_thread) {
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

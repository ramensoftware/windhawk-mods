// ==WindhawkMod==
// @id              per-monitor-selection-color
// @name            Per-Monitor Selection Color
// @description     Gives every monitor its own selection rectangle color and switches it as the cursor moves between screens
// @version         0.1.0
// @author          Toveal
// @github          https://github.com/Toveal
// @homepage        https://github.com/Toveal/Airo
// @include         explorer.exe
// @compilerOptions -lwtsapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Per-Monitor Selection Color

![Demo](https://raw.githubusercontent.com/Toveal/Airo/main/docs/demo.gif)

Windows paints the selection rectangle (the box you drag across the desktop or
in Explorer) with one color on every display. This mod lets you set a
**different color for each monitor** and applies it when the cursor enters that
screen, or on the first click after switching.

Colors change **globally for your Windows session** (`SetSysColors` on
`COLOR_HIGHLIGHT` — outline, and `COLOR_HOTLIGHT` — fill). The mod does not
render different colors simultaneously on different displays.

The mod is a port of [Airo](https://github.com/Toveal/Airo), a standalone
tray app with the same idea. Use one or the other, not both.

## Monitors
Each entry in **Monitors** is matched by:
- a number — `1` is the primary monitor, then left to right, top to bottom
  (may differ from the numbers in Windows display settings);
- or any part of the panel name, e.g. `DELL U2720Q` (case insensitive).

Detected monitors are written to the mod log. Monitors with no matching entry,
or with the entry disabled, get the original system colors back.

## Notes
- Disabling the mod restores the original colors.
- If Explorer crashed while custom colors were applied, the originals are
  restored on the next start.
- After returning from UAC / the lock screen, and after reconnecting via
  Remote Desktop, the colors are re-applied, because winlogon may reset them.
- Other mods or apps that change system colors (e.g. Translucent Windows with
  system colors enabled, Classic Selection Rectangle Color) will conflict.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- applyOnClick: true
  $name: Apply on first click
  $description: >-
    Change colors on the first left click after the cursor enters another
    monitor. When off, colors change as soon as the cursor crosses the
    boundary.
- monitors:
  - - monitor: "1"
      $name: Monitor
      $description: >-
        Number (1 = primary, then left to right) or part of the panel name.
        An empty value ends the list.
    - enabled: true
      $name: Enabled
    - highlight: "#0078D7"
      $name: Outline color
      $description: Hex RRGGBB
    - hotlight: "#0066CC"
      $name: Fill color
      $description: Hex RRGGBB
  - - monitor: "2"
    - enabled: true
    - highlight: "#10893E"
    - hotlight: "#0D6E32"
  $name: Monitors
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <wtsapi32.h>

#include <algorithm>
#include <cwctype>
#include <string>
#include <vector>

// --- Settings ----------------------------------------------------------------

struct Profile {
    std::wstring match;  // lower-cased
    int number;          // > 0 when `match` is a monitor number
    bool enabled;
    COLORREF highlight;
    COLORREF hotlight;
};

static bool g_applyOnClick;
static std::vector<Profile> g_profiles;

static std::wstring Lower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), towlower);
    return s;
}

// "#RRGGBB" or "RRGGBB" -> COLORREF (0x00BBGGRR); `fallback` on bad input.
static COLORREF ParseHex(PCWSTR s, COLORREF fallback) {
    if (*s == L'#') {
        s++;
    }
    wchar_t* end;
    unsigned long v = wcstoul(s, &end, 16);
    if (end - s != 6 || *end) {
        Wh_Log(L"Invalid color \"%s\", using the default", s);
        return fallback;
    }
    return RGB((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF);
}

static void LoadSettings() {
    g_applyOnClick = Wh_GetIntSetting(L"applyOnClick");
    g_profiles.clear();

    for (int i = 0;; i++) {
        PCWSTR monitor = Wh_GetStringSetting(L"monitors[%d].monitor", i);
        Profile p{Lower(monitor), 0, false, 0, 0};
        Wh_FreeStringSetting(monitor);
        if (p.match.empty()) {
            break;
        }

        wchar_t* end;
        long n = wcstol(p.match.c_str(), &end, 10);
        p.number = (*end == 0 && n > 0) ? (int)n : 0;
        p.enabled = Wh_GetIntSetting(L"monitors[%d].enabled", i);

        PCWSTR hl = Wh_GetStringSetting(L"monitors[%d].highlight", i);
        p.highlight = ParseHex(hl, RGB(0, 120, 215));
        Wh_FreeStringSetting(hl);

        PCWSTR hot = Wh_GetStringSetting(L"monitors[%d].hotlight", i);
        p.hotlight = ParseHex(hot, RGB(0, 102, 204));
        Wh_FreeStringSetting(hot);

        g_profiles.push_back(p);
    }
}

// --- Monitors ----------------------------------------------------------------

struct Monitor {
    HMONITOR handle;
    RECT rc;
    bool primary;
    std::wstring device;  // \\.\DISPLAY1
    std::wstring name;    // panel name, falls back to `device`
    int number;           // 1-based: primary first, then left to right
};

static BOOL CALLBACK EnumProc(HMONITOR h, HDC, LPRECT, LPARAM lp) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(h, &mi)) {
        ((std::vector<Monitor>*)lp)
            ->push_back({h, mi.rcMonitor,
                         (mi.dwFlags & MONITORINFOF_PRIMARY) != 0, mi.szDevice,
                         {}, 0});
    }
    return TRUE;
}

// \\.\DISPLAYn -> panel name such as "DELL U2720Q", via QueryDisplayConfig.
static std::wstring PanelName(const std::wstring& device) {
    UINT32 pathCount = 0, modeCount = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount,
                                    &modeCount) != ERROR_SUCCESS) {
        return device;
    }
    std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathCount);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(modeCount);
    if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount, paths.data(),
                           &modeCount, modes.data(),
                           nullptr) != ERROR_SUCCESS) {
        return device;
    }

    for (UINT32 i = 0; i < pathCount; i++) {
        DISPLAYCONFIG_SOURCE_DEVICE_NAME src{};
        src.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
        src.header.size = sizeof(src);
        src.header.adapterId = paths[i].sourceInfo.adapterId;
        src.header.id = paths[i].sourceInfo.id;
        if (DisplayConfigGetDeviceInfo(&src.header) != ERROR_SUCCESS ||
            device != src.viewGdiDeviceName) {
            continue;
        }

        // In clone mode several paths share a source; the first one wins.
        DISPLAYCONFIG_TARGET_DEVICE_NAME tgt{};
        tgt.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME;
        tgt.header.size = sizeof(tgt);
        tgt.header.adapterId = paths[i].targetInfo.adapterId;
        tgt.header.id = paths[i].targetInfo.id;
        if (DisplayConfigGetDeviceInfo(&tgt.header) == ERROR_SUCCESS &&
            tgt.monitorFriendlyDeviceName[0]) {
            return tgt.monitorFriendlyDeviceName;
        }
        break;
    }
    return device;
}

static std::vector<Monitor> EnumerateMonitors() {
    std::vector<Monitor> mons;
    EnumDisplayMonitors(nullptr, nullptr, EnumProc, (LPARAM)&mons);

    std::sort(mons.begin(), mons.end(), [](const Monitor& a, const Monitor& b) {
        if (a.primary != b.primary) return a.primary;
        if (a.rc.left != b.rc.left) return a.rc.left < b.rc.left;
        return a.rc.top < b.rc.top;
    });

    for (size_t i = 0; i < mons.size(); i++) {
        mons[i].number = (int)i + 1;
        mons[i].name = PanelName(mons[i].device);
        Wh_Log(L"Monitor %d: %s (%s)%s", mons[i].number, mons[i].name.c_str(),
               mons[i].device.c_str(), mons[i].primary ? L", primary" : L"");
    }
    return mons;
}

// The enabled profile for a monitor; nullptr means "original colors".
static const Profile* FindProfile(const Monitor& m) {
    std::wstring name = Lower(m.name);
    for (const Profile& p : g_profiles) {
        bool hit = p.number ? p.number == m.number
                            : name.find(p.match) != std::wstring::npos;
        if (hit) {
            return p.enabled ? &p : nullptr;
        }
    }
    return nullptr;
}

// --- System colors -----------------------------------------------------------
// Touched only by the worker thread.

static const int kElements[2] = {COLOR_HIGHLIGHT, COLOR_HOTLIGHT};
static COLORREF g_originals[2];
static COLORREF g_current[2];
static bool g_applied;

static bool SetColors(const COLORREF colors[2]) {
    if (!SetSysColors(2, kElements, colors)) {
        Wh_Log(L"SetSysColors failed: %u", GetLastError());
        return false;
    }
    return true;
}

// Saves the current colors as the originals. If a previous owner died with our
// colors applied ("dirty"), puts its saved originals back first, otherwise our
// own color would be recorded as the original one forever.
static void CaptureOriginals() {
    if (Wh_GetIntValue(L"dirty", 0)) {
        COLORREF saved[2] = {(COLORREF)Wh_GetIntValue(L"origHighlight", 0),
                             (COLORREF)Wh_GetIntValue(L"origHotlight", 0)};
        Wh_Log(L"Previous run ended badly, restoring colors");
        SetColors(saved);
        Wh_SetIntValue(L"dirty", 0);
    }
    g_originals[0] = GetSysColor(COLOR_HIGHLIGHT);
    g_originals[1] = GetSysColor(COLOR_HOTLIGHT);
    Wh_SetIntValue(L"origHighlight", g_originals[0]);
    Wh_SetIntValue(L"origHotlight", g_originals[1]);
    g_applied = false;
}

// SetSysColors broadcasts WM_SYSCOLORCHANGE, so skip no-op calls.
static void ApplyProfile(const Profile* p) {
    if (!p) {
        if (g_applied && SetColors(g_originals)) {
            g_applied = false;
            Wh_SetIntValue(L"dirty", 0);
        }
        return;
    }
    COLORREF colors[2] = {p->highlight, p->hotlight};
    if (g_applied && g_current[0] == colors[0] && g_current[1] == colors[1]) {
        return;
    }
    Wh_SetIntValue(L"dirty", 1);  // before the change, in case we crash
    if (SetColors(colors)) {
        g_applied = true;
        g_current[0] = colors[0];
        g_current[1] = colors[1];
    }
}

// --- Worker thread -----------------------------------------------------------

static HANDLE g_stopEvent;
static HANDLE g_thread;
static bool g_sessionEvent;  // set by SessionWndProc on the worker thread

// Unlock and RDP / console reconnect: winlogon may have reset the colors, and
// a reconnect may bring a different set of monitors.
static LRESULT CALLBACK SessionWndProc(HWND hwnd, UINT msg, WPARAM wp,
                                       LPARAM lp) {
    if (msg == WM_WTSSESSION_CHANGE &&
        (wp == WTS_REMOTE_CONNECT || wp == WTS_CONSOLE_CONNECT ||
         wp == WTS_SESSION_UNLOCK)) {
        Wh_Log(L"Session event %u", (unsigned)wp);
        g_sessionEvent = true;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

extern "C" IMAGE_DOS_HEADER __ImageBase;
static const wchar_t kSessionClass[] = L"WindhawkPerMonitorSelectionColor";

// A plain hidden window, not message-only: WTS notifications need an HWND.
// Created only by the owner, so idle processes never get WM_SYSCOLORCHANGE.
static HWND CreateSessionWindow() {
    WNDCLASSW wc{};
    wc.lpfnWndProc = SessionWndProc;
    wc.hInstance = (HINSTANCE)&__ImageBase;
    wc.lpszClassName = kSessionClass;
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowExW(0, kSessionClass, L"", WS_OVERLAPPED, 0, 0, 0,
                                0, nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd || !WTSRegisterSessionNotification(hwnd, NOTIFY_FOR_THIS_SESSION)) {
        Wh_Log(L"Session notifications unavailable: %u", GetLastError());
    }
    return hwnd;
}

static void DestroySessionWindow(HWND hwnd) {
    if (hwnd) {
        WTSUnRegisterSessionNotification(hwnd);
        DestroyWindow(hwnd);
    }
    UnregisterClassW(kSessionClass, (HINSTANCE)&__ImageBase);
}

// Waits for the stop event while pumping the session window's messages.
static bool WaitTick(DWORD ms) {
    if (MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, ms, QS_ALLINPUT) ==
        WAIT_OBJECT_0) {
        return false;
    }
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        DispatchMessageW(&msg);
    }
    return true;
}

static DWORD WINAPI Worker(LPVOID) {
    // Several explorer.exe processes may load the mod; only the mutex owner
    // drives the colors. An abandoned mutex means the owner died, so a
    // waiting process takes over and CaptureOriginals cleans up after it.
    HANDLE mutex = CreateMutexW(nullptr, FALSE, L"Local\\WindhawkPerMonitorSelectionColorOwner");
    bool owner = false;
    HWND sessionWnd = nullptr;

    std::vector<Monitor> mons;
    HMONITOR last = nullptr;
    bool pending = false;
    const Profile* pendingProfile = nullptr;
    bool lmbDown = false;
    bool secureDesktop = false;

    // 16 ms is about a frame: a monitor change and a click are both caught
    // before the selection is repainted. Non-owners only retry once a second.
    for (unsigned tick = 0;
         WaitTick(owner ? 16 : 1000);
         tick++) {
        if (!owner) {
            DWORD w = mutex ? WaitForSingleObject(mutex, 0) : WAIT_OBJECT_0;
            if (w != WAIT_OBJECT_0 && w != WAIT_ABANDONED) {
                continue;
            }
            owner = true;
            Wh_Log(L"This process now drives the colors");
            CaptureOriginals();
            mons = EnumerateMonitors();
            sessionWnd = CreateSessionWindow();
        }

        if (g_sessionEvent) {
            g_sessionEvent = false;
            if (g_applied) {
                SetColors(g_current);
            }
            mons = EnumerateMonitors();
            last = nullptr;
            pending = false;
        }

        // A monitor was plugged in or removed.
        if (GetSystemMetrics(SM_CMONITORS) != (int)mons.size()) {
            mons = EnumerateMonitors();
            last = nullptr;
            pending = false;
        }

        POINT pt;
        if (GetCursorPos(&pt)) {
            HMONITOR h = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
            if (h != last) {
                auto find = [&] {
                    return std::find_if(mons.begin(), mons.end(),
                                        [h](const Monitor& m) {
                                            return m.handle == h;
                                        });
                };
                auto it = find();
                if (it == mons.end()) {
                    mons = EnumerateMonitors();
                    it = find();
                }
                if (it != mons.end()) {
                    last = h;
                    const Profile* p = FindProfile(*it);
                    Wh_Log(L"Cursor on monitor %d (%s)", it->number,
                           it->name.c_str());
                    if (g_applyOnClick) {
                        pending = true;
                        pendingProfile = p;
                    } else {
                        ApplyProfile(p);
                    }
                }
            }
        }

        bool down = GetAsyncKeyState(VK_LBUTTON) & 0x8000;
        if (down && !lmbDown && pending) {
            pending = false;
            ApplyProfile(pendingProfile);
        }
        lmbDown = down;

        // On the secure desktop (UAC, lock screen) the session has no
        // foreground window; winlogon may reset the colors there.
        if (tick % 12 == 0) {
            bool hasWindow = GetForegroundWindow() != nullptr;
            if (hasWindow && secureDesktop && g_applied) {
                SetColors(g_current);
            }
            secureDesktop = !hasWindow;
        }
    }

    if (owner) {
        DestroySessionWindow(sessionWnd);
        ApplyProfile(nullptr);
        if (mutex) {
            ReleaseMutex(mutex);
        }
    }
    if (mutex) {
        CloseHandle(mutex);
    }
    return 0;
}

// --- Windhawk entry points ---------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Init");
    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = g_stopEvent
                   ? CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr)
                   : nullptr;
    if (!g_thread) {
        Wh_Log(L"Could not start the worker thread");
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
        }
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    SetEvent(g_stopEvent);
    WaitForSingleObject(g_thread, INFINITE);  // the thread restores the colors
    CloseHandle(g_thread);
    CloseHandle(g_stopEvent);
}

// Full reload: uninit restores the colors, init re-reads everything.
BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = TRUE;
    return TRUE;
}

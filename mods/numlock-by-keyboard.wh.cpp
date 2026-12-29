// ==WindhawkMod==
// @id              numlock-by-keyboard
// @name            NumLock by keyboard
// @description     NumLock on while an external keyboard is connected, off with only the built-in keyboard. Leaves your own NumLock presses alone.
// @version         1.0
// @author          tojala1998
// @github          https://github.com/tojala1998
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lsetupapi -lwtsapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# NumLock by keyboard

* An external keyboard (USB, Bluetooth, dock) is connected: NumLock on.
* Only the laptop's built-in keyboard: NumLock off.
* It acts only when that changes (keyboard plugged in or unplugged), at sign-in, and for 20 seconds
  after waking from sleep (sleep resets the keyboard's NumLock). In between, pressing NumLock
  yourself is left alone.

Built-in keyboards show up as `ACPI\` (or `ROOT\` for virtual ones); anything else counts as
external, except devices on the "Not keyboards" list (mice and receivers that report a keyboard
to Windows).

No polling: it listens for Windows' keyboard plug/unplug, wake-up and unlock notifications.

## If NumLock turns on with no keyboard plugged in

Many mice and wireless receivers tell Windows they're also a keyboard (for their extra buttons),
so the mod counts them as an external keyboard. Add them to **Not keyboards**:

1. Open Device Manager and expand **Keyboards**.
2. For each entry, open Properties → Details → **Hardware Ids**.
3. Copy the `VID_xxxx&PID_xxxx` part of the device that isn't a real keyboard into the setting.

Examples: `VID_046D&PID_C52B` is a Logitech Unifying receiver, `VID_1532&PID_008A` a Razer Viper
Mini. Don't add a receiver that a wireless keyboard also uses, or that keyboard stops counting.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- ignore:
  - ""
  $name: Not keyboards
  $description: Mice and receivers that report a keyboard to Windows but aren't one. Part of the device ID, such as VID_046D&PID_C52B (Logitech Unifying receiver). See the readme for how to find it.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dbt.h>
#include <setupapi.h>
#include <wtsapi32.h>

#include <string>
#include <vector>

namespace {

const GUID kDevClassKeyboard = {0x4D36E96B, 0xE325, 0x11CE, {0xBF, 0xC1, 0x08, 0x00, 0x2B, 0xE1, 0x03, 0x18}};
const GUID kDevInterfaceKeyboard = {0x884B96C3, 0x56EF, 0x11D1, {0xBC, 0x8C, 0x00, 0xA0, 0xC9, 0x14, 0x05, 0xDD}};
const wchar_t kClassName[] = L"WindhawkNumLockByKeyboard";

constexpr UINT_PTR kTimerDeviceCheck = 1;   // shortly after a device change
constexpr UINT_PTR kTimerLateCheck = 2;     // once more a bit later (docks bring devices up slowly)
constexpr UINT_PTR kTimerForce = 3;         // keep applying for a short window after wake / sign-in
constexpr ULONGLONG kWakeForceMs = 20000;
constexpr ULONGLONG kSignInForceMs = 15000;
constexpr ULONGLONG kSignInGraceMs = 180000;  // Explorer started this soon after sign-in = it's a sign-in
constexpr ULONGLONG kWakeUnlockWindowMs = 600000;

UINT g_msgReload;
HANDLE g_mutex, g_thread;
HWND g_hwnd;
DWORD g_threadId;

// window-thread state
std::vector<std::wstring> g_ignore;  // upper-case
int g_last = -1;                     // last seen "external keyboard present" (0/1), -1 = unknown
ULONGLONG g_forceUntil;
bool g_wakePending;
ULONGLONG g_wakeAt;
HDEVNOTIFY g_devNotify;
HPOWERNOTIFY g_powerNotify;

std::wstring Upper(std::wstring s) {
    if (!s.empty()) CharUpperBuffW(s.data(), (DWORD)s.size());
    return s;
}

void LoadIgnoreList() {
    g_ignore.clear();
    for (int i = 0; i < 64; i++) {
        PCWSTR v = Wh_GetStringSetting(L"ignore[%d]", i);
        std::wstring s = v ? v : L"";
        if (v) Wh_FreeStringSetting(v);
        if (s.empty()) break;
        g_ignore.push_back(Upper(s));
    }
}

// 1 = an external keyboard is present, 0 = only built-in ones, -1 = couldn't tell
int ExternalKeyboardPresent() {
    HDEVINFO set = SetupDiGetClassDevsW(&kDevClassKeyboard, nullptr, nullptr, DIGCF_PRESENT);
    if (set == INVALID_HANDLE_VALUE) return -1;
    int found = 0;
    SP_DEVINFO_DATA dev{sizeof(dev)};
    for (DWORD i = 0; SetupDiEnumDeviceInfo(set, i, &dev); i++) {
        wchar_t id[512];
        if (!SetupDiGetDeviceInstanceIdW(set, &dev, id, ARRAYSIZE(id), nullptr)) continue;
        std::wstring u = Upper(id);
        if (u.rfind(L"ACPI\\", 0) == 0 || u.rfind(L"ROOT\\", 0) == 0) continue;  // built-in / virtual
        bool ignored = false;
        for (auto& s : g_ignore)
            if (u.find(s) != std::wstring::npos) { ignored = true; break; }
        if (ignored) continue;
        found = 1;
        break;
    }
    SetupDiDestroyDeviceInfoList(set);
    return found;
}

bool NumLockOn() { return (GetKeyState(VK_NUMLOCK) & 1) != 0; }

void SetNumLock(bool on) {
    if (NumLockOn() == on) return;
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = VK_NUMLOCK;
    in[0].ki.wScan = 0x45;
    in[0].ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
    in[1] = in[0];
    in[1].ki.dwFlags |= KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
    Wh_Log(L"NumLock turned %s.", on ? L"on" : L"off");
}

// force = apply the rule even if the keyboard situation hasn't changed (wake / sign-in / request)
void Apply(bool force) {
    int want = ExternalKeyboardPresent();
    if (want < 0) return;
    if (force || want != g_last) {
        if (want != g_last) Wh_Log(L"External keyboard %s.", want ? L"connected" : L"not connected");
        SetNumLock(want == 1);
    }
    g_last = want;
}

void StartForceWindow(ULONGLONG ms) {
    g_forceUntil = GetTickCount64() + ms;
    Apply(true);
    SetTimer(g_hwnd, kTimerForce, 2000, nullptr);
}

ULONGLONG MsSinceSignIn() {
    WTSINFOW* info = nullptr;
    DWORD bytes = 0;
    ULONGLONG ms = ~0ULL;
    if (WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE, WTS_CURRENT_SESSION, WTSSessionInfo,
                                    (LPWSTR*)&info, &bytes) && info) {
        FILETIME nowFt;
        GetSystemTimeAsFileTime(&nowFt);
        ULARGE_INTEGER now{{nowFt.dwLowDateTime, nowFt.dwHighDateTime}};
        ULONGLONG logon = (ULONGLONG)info->LogonTime.QuadPart;
        if (logon && now.QuadPart > logon) ms = (now.QuadPart - logon) / 10000;
        WTSFreeMemory(info);
    }
    return ms;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_DEVICECHANGE:
            if (wParam == DBT_DEVICEARRIVAL || wParam == DBT_DEVICEREMOVECOMPLETE || wParam == DBT_DEVNODES_CHANGED) {
                // several notifications arrive per device; check once things settle
                SetTimer(hwnd, kTimerDeviceCheck, 1000, nullptr);
                SetTimer(hwnd, kTimerLateCheck, 4000, nullptr);
            }
            return TRUE;
        case WM_POWERBROADCAST:
            if (wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMESUSPEND) {
                if (!g_wakePending) Wh_Log(L"Woke from sleep.");
                g_wakePending = true;
                g_wakeAt = GetTickCount64();
                StartForceWindow(kWakeForceMs);
            }
            return TRUE;
        case WM_WTSSESSION_CHANGE:
            // the lock screen blocks key presses, so after a wake apply again once you're back in
            if ((wParam == WTS_SESSION_UNLOCK || wParam == WTS_SESSION_LOGON) && g_wakePending &&
                GetTickCount64() - g_wakeAt < kWakeUnlockWindowMs) {
                g_wakePending = false;
                StartForceWindow(kWakeForceMs);
            }
            return 0;
        case WM_TIMER:
            if (wParam == kTimerDeviceCheck || wParam == kTimerLateCheck) {
                KillTimer(hwnd, wParam);
                Apply(GetTickCount64() < g_forceUntil);
            } else if (wParam == kTimerForce) {
                if (GetTickCount64() >= g_forceUntil) KillTimer(hwnd, kTimerForce);
                else Apply(true);
            }
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            if (g_devNotify) { UnregisterDeviceNotification(g_devNotify); g_devNotify = nullptr; }
            if (g_powerNotify) { UnregisterSuspendResumeNotification(g_powerNotify); g_powerNotify = nullptr; }
            WTSUnRegisterSessionNotification(hwnd);
            PostQuitMessage(0);
            return 0;
    }
    if (msg == g_msgReload && msg) {
        LoadIgnoreList();
        Apply(false);
        return 1;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

HMODULE ThisModule() {
    HMODULE h = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&WndProc, &h);
    return h;
}

DWORD WINAPI WindowThread(LPVOID) {
    HMODULE mod = ThisModule();
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = mod;
    wc.lpszClassName = kClassName;
    RegisterClassW(&wc);
    // a hidden top-level window: it receives wake-up and device broadcasts (message-only windows don't)
    g_hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kClassName, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, mod, nullptr);
    if (!g_hwnd) { UnregisterClassW(kClassName, mod); return 1; }

    DEV_BROADCAST_DEVICEINTERFACE_W filter{};
    filter.dbcc_size = sizeof(filter);
    filter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
    filter.dbcc_classguid = kDevInterfaceKeyboard;
    g_devNotify = RegisterDeviceNotificationW(g_hwnd, &filter, DEVICE_NOTIFY_WINDOW_HANDLE);
    g_powerNotify = RegisterSuspendResumeNotification(g_hwnd, DEVICE_NOTIFY_WINDOW_HANDLE);
    WTSRegisterSessionNotification(g_hwnd, NOTIFY_FOR_THIS_SESSION);

    LoadIgnoreList();
    if (MsSinceSignIn() < kSignInGraceMs) {
        Wh_Log(L"Sign-in: applying the NumLock rule.");
        StartForceWindow(kSignInForceMs);  // keyboards on a dock can show up a few seconds late
    } else {
        g_last = ExternalKeyboardPresent();  // Explorer restarted or mod just enabled: don't touch NumLock
    }

    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    g_hwnd = nullptr;
    UnregisterClassW(kClassName, mod);
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    // only one Explorer process does this (folder windows can run in a second explorer.exe)
    g_mutex = CreateMutexW(nullptr, FALSE, L"Local\\WindhawkNumLockByKeyboard");
    if (g_mutex && GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
    }
    g_msgReload = RegisterWindowMessageW(L"WindhawkNumLockByKeyboard.Reload");
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_mutex) g_thread = CreateThread(nullptr, 0, WindowThread, nullptr, 0, &g_threadId);
}

void Wh_ModSettingsChanged() {
    if (g_hwnd) PostMessageW(g_hwnd, g_msgReload, 0, 0);
}

void Wh_ModUninit() {
    if (g_thread) {
        if (g_hwnd) PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
        else PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_mutex) { CloseHandle(g_mutex); g_mutex = nullptr; }
}

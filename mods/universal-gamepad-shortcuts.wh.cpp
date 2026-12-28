// ==WindhawkMod==
// @id              universal-gamepad-shortcuts
// @name            Universal Gamepad Shortcuts (XInput)
// @description     Gamepad shortcuts for the Windows system volume, the volume and mute of the focused app, a picture-in-picture shortcut and the NVIDIA or AMD FPS overlay (Guide x3), without AutoHotkey
// @version         1.0.0
// @author          r4ndomico
// @github          https://github.com/r4ndomico
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Universal Gamepad Shortcuts (XInput)

Gamepad shortcuts for Windows, without AutoHotkey. The mod runs in `explorer.exe`
and reads an XInput controller.

| Gamepad input | Action |
| :--- | :--- |
| `R3` + `D-pad Up/Down` | Windows system volume up and down |
| `L3` + `D-pad Up/Down` | Volume of the foreground application (its audio session) |
| `Guide` + `Y` | Mute and unmute the foreground application |
| `Guide` + `X` | `Ctrl` + `Alt` + `P`: open or close a WinScreen live view (picture-in-picture) of the active window |
| `Guide` pressed three times | FPS overlay: NVIDIA (`Alt` + `R`) or AMD (`Ctrl` + `Shift` + `O`), as the setting says |

* `R3` = press the right stick. `L3` = press the left stick.
* The three `Guide` taps must be at most 600 ms apart. A `Guide` press that is part of
  `Guide` + `Y`, `Guide` + `X` or `Guide` + `B` is not a tap.
* FPS overlay: **NVIDIA** sends `Alt` + `R`, the statistics overlay of the NVIDIA app
  (NVIDIA graphics cards; the overlay must be on in the NVIDIA app). **AMD** sends
  `Ctrl` + `Shift` + `O`, the metrics overlay of AMD Software: Adrenalin Edition (AMD
  graphics cards).
* The `Guide` button (Xbox logo) needs `XInputGetStateEx` (ordinal 100, not documented).
  When the XInput driver does not export it, the `Guide` shortcuts are not available.
* A toast near the cursor shows the application volume and the mute state for 900 ms.
* Controller: automatic (the first connected) or slot 1 to 4. XInput sees Xbox
  controllers; a PlayStation controller works through Steam Input or DS4Windows.
* The gamepad control of the desktop icons (D-pad navigation, `Start`, `Guide` + `B`)
  is part of the *Desktop Icon Enhancer* mod.

---

*Feito com carinho no Brasil/RJ* 🇧🇷
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- controller: auto
  $name: "Controller"
  $description: "XInput controllers (Xbox; PlayStation through Steam Input or DS4Windows)"
  $options:
    - auto: "Automatic (first connected)"
    - slot1: "Controller 1"
    - slot2: "Controller 2"
    - slot3: "Controller 3"
    - slot4: "Controller 4"
- poll_interval_ms: 40
  $name: "Poll Interval (ms)"
  $description: "Time between XInput reads in milliseconds (Default: 40)"
- volume_repeat_ms: 120
  $name: "System Volume Repeat (ms)"
  $description: "Time between volume steps while R3 + D-pad Up/Down is held (Default: 120)"
- app_volume_repeat_ms: 120
  $name: "App Volume Repeat (ms)"
  $description: "Time between app volume steps while L3 + D-pad Up/Down is held (Default: 120)"
- app_volume_step_percent: 2
  $name: "App Volume Step (%)"
  $description: "Focused-app volume change per step in percent (Default: 2)"
- enable_system_volume: true
  $name: "R3 + D-pad Up/Down: System Volume"
  $description: "Send the Windows volume up and down keys"
- enable_app_volume: true
  $name: "L3 + D-pad Up/Down: App Volume"
  $description: "Adjust the volume of the audio session of the foreground application"
- enable_live_view: true
  $name: "Guide + X: WinScreen Live View (Ctrl+Alt+P)"
  $description: "Guide + X sends Ctrl + Alt + P, the shortcut of WinScreen that opens or closes a live view (picture-in-picture) of the active window"
- enable_app_mute: true
  $name: "Guide + Y: Mute App"
  $description: "Toggle mute of the audio session of the foreground application"
- enable_guide_overlay: true
  $name: "Guide x3: FPS Overlay"
  $description: "Press Guide three times quickly to toggle the FPS overlay chosen below. A Guide press of Guide + Y, Guide + X or Guide + B is not a tap"
- fps_overlay: nvidia
  $name: "FPS Overlay"
  $description: "NVIDIA: Alt + R, the statistics overlay of the NVIDIA app (NVIDIA graphics cards only; turn the overlay on in the NVIDIA app). AMD: Ctrl + Shift + O, the metrics overlay of AMD Software: Adrenalin Edition (AMD graphics cards only)"
  $options:
    - nvidia: "NVIDIA (Alt + R)"
    - amd: "AMD (Ctrl + Shift + O)"
- show_toast: true
  $name: "Show Toast Messages"
  $description: "Show a small message for the app volume and the app mute"
- log_debug: false
  $name: "Log Debug Messages"
  $description: "Write controller and action data to the Windhawk mod log and to debug.log in the storage folder of the mod"
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <objbase.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <algorithm>
#include <atomic>
#include <cwchar>
#include <cstdarg>
#include <cmath>
#include <vector>

// The log of the mod goes to the Windhawk log and, with "Log Debug Messages"
// on, to debug.log in the storage folder of the mod (moved to debug.old.log
// past 1 MB).
static CRITICAL_SECTION g_logLock;
static bool g_logLockReady = false;
static wchar_t g_logPath[MAX_PATH] = L"";
static wchar_t g_logOldPath[MAX_PATH] = L"";
static std::atomic<bool> g_logToFile{false};
// The log files go to the storage folder of the mod, which Windhawk removes
// with the mod.
static void InitLogPath() {
    wchar_t dir[MAX_PATH] = L"";
    size_t n = Wh_GetModStoragePath(dir, ARRAYSIZE(dir));
    if (n == 0 || n + 20 >= ARRAYSIZE(dir)) return;
    CreateDirectoryW(dir, NULL);
    swprintf_s(g_logPath, L"%s\\debug.log", dir);
    swprintf_s(g_logOldPath, L"%s\\debug.old.log", dir);
}
static void GpLog(const wchar_t* fmt, ...) {
    wchar_t msg[1024];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf(msg, ARRAYSIZE(msg) - 1, fmt, ap);
    va_end(ap);
    msg[ARRAYSIZE(msg) - 1] = L'\0';
    Wh_Log(L"%s", msg);
    if (!g_logLockReady || !g_logToFile.load() || !g_logPath[0]) return;
    EnterCriticalSection(&g_logLock);
    const wchar_t* path = g_logPath;
    WIN32_FILE_ATTRIBUTE_DATA fa;
    if (GetFileAttributesExW(path, GetFileExInfoStandard, &fa) && fa.nFileSizeLow > 1024 * 1024) {
        MoveFileExW(path, g_logOldPath, MOVEFILE_REPLACE_EXISTING);
    }
    HANDLE h = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, 0, NULL);
    if (h != INVALID_HANDLE_VALUE) {
        SYSTEMTIME st;
        GetLocalTime(&st);
        wchar_t line[1200];
        int n = _snwprintf(line, ARRAYSIZE(line) - 1, L"[%02d:%02d:%02d.%03d] [pid %u tid %u] %s\r\n",
                           st.wHour, st.wMinute, st.wSecond, st.wMilliseconds,
                           GetCurrentProcessId(), GetCurrentThreadId(), msg);
        if (n > 0) {
            char utf8[3600];
            int bytes = WideCharToMultiByte(CP_UTF8, 0, line, n, utf8, sizeof(utf8), NULL, NULL);
            DWORD written = 0;
            if (bytes > 0) WriteFile(h, utf8, (DWORD)bytes, &written, NULL);
        }
        CloseHandle(h);
    }
    LeaveCriticalSection(&g_logLock);
}

static constexpr ULONGLONG kToastDurationMs = 900;
static constexpr ULONGLONG kTimerIntervalMs = 10;

// Guide pressed three times sends Alt + R (the NVIDIA performance overlay).
// Three taps further apart than this many milliseconds are two sequences.
static constexpr ULONGLONG kGuideTripleWindowMs = 600;

// XInput button flags
static constexpr WORD kPadDpadUp = 0x0001;
static constexpr WORD kPadDpadDown = 0x0002;
static constexpr WORD kPadDpadLeft = 0x0004;
static constexpr WORD kPadDpadRight = 0x0008;
static constexpr WORD kPadStart = 0x0010;
static constexpr WORD kPadBack = 0x0020;          // Select (View) button
static constexpr WORD kPadLeftThumb = 0x0040;
static constexpr WORD kPadRightThumb = 0x0080;
static constexpr WORD kPadLeftShoulder = 0x0100;
static constexpr WORD kPadRightShoulder = 0x0200;
static constexpr WORD kPadGuide = 0x0400;
static constexpr WORD kPadB = 0x2000;
static constexpr WORD kPadX = 0x4000;
static constexpr WORD kPadY = 0x8000;

struct XInputGamepad {
    WORD buttons;
    BYTE leftTrigger;
    BYTE rightTrigger;
    SHORT thumbLX;
    SHORT thumbLY;
    SHORT thumbRX;
    SHORT thumbRY;
};

struct XInputState {
    DWORD packetNumber;
    XInputGamepad gamepad;
};

typedef DWORD (WINAPI *XInputGetStateFn)(DWORD dwUserIndex, XInputState* pState);

static HMODULE g_hXInput = NULL;
static XInputGetStateFn g_xinputRead = NULL;
static bool g_usingGetStateEx = false;
static WCHAR g_xinputDllName[32] = L"";

struct Settings {
    int controllerIndex = -1;     // -1 = automatic (the first connected), else 0..3
    bool fpsOverlayAmd = false;   // false = NVIDIA (Alt + R), true = AMD (Ctrl + Shift + O)
    DWORD pollIntervalMs = 40;
    DWORD volumeRepeatMs = 120;
    DWORD appVolumeRepeatMs = 120;
    int appVolumeStepPercent = 2;
    bool enableSystemVolume = true;
    bool enableAppVolume = true;
    bool enableAppMute = true;
    bool enableLiveView = true;
    bool enableGuideOverlay = true;
    bool showToast = true;
    bool logDebug = false;
};

static Settings g_settings;

static HANDLE g_hWorkerThread = NULL;
static DWORD g_workerThreadId = 0;
static HANDLE g_initEvent = NULL;
static std::atomic<bool> g_initOk{false};
// At sign-in Windhawk loads the mod into explorer.exe before the shell creates
// its desktop window: the worker then waits for that window to know whether
// this process is the shell.
static bool g_waitForShell = false;

// Worker thread state
static ULONGLONG g_lastPollTick = 0;
static ULONGLONG g_lastVolumeTick = 0;
static ULONGLONG g_lastAppVolumeTick = 0;
static bool g_muteWasActive = false;
static bool g_liveViewWasActive = false;
static bool g_padWasConnected = false;

// Automatic controller: the slot read now, and the last scan of the slots
// while no controller answers (once a second).
static int g_activeIndex = 0;
static ULONGLONG g_lastScanTick = 0;

// Toast state
static HWND g_toastHwnd = NULL;
static WCHAR g_toastText[256] = L"";

static int ClampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static void LoadSettings() {
    int idx = -1;
    PCWSTR controller = Wh_GetStringSetting(L"controller");
    if (controller && wcsncmp(controller, L"slot", 4) == 0 && controller[4] >= L'1' &&
        controller[4] <= L'4' && controller[5] == L'\0') {
        idx = controller[4] - L'1';
    }
    if (controller) Wh_FreeStringSetting(controller);
    g_settings.controllerIndex = idx;
    PCWSTR overlay = Wh_GetStringSetting(L"fps_overlay");
    g_settings.fpsOverlayAmd = overlay && wcscmp(overlay, L"amd") == 0;
    if (overlay) Wh_FreeStringSetting(overlay);
    g_settings.pollIntervalMs = (DWORD)ClampInt(Wh_GetIntSetting(L"poll_interval_ms"), 10, 500);
    g_settings.volumeRepeatMs = (DWORD)ClampInt(Wh_GetIntSetting(L"volume_repeat_ms"), 30, 2000);
    g_settings.appVolumeRepeatMs = (DWORD)ClampInt(Wh_GetIntSetting(L"app_volume_repeat_ms"), 30, 2000);
    g_settings.appVolumeStepPercent = ClampInt(Wh_GetIntSetting(L"app_volume_step_percent"), 1, 100);
    g_settings.enableSystemVolume = Wh_GetIntSetting(L"enable_system_volume") != 0;
    g_settings.enableAppVolume = Wh_GetIntSetting(L"enable_app_volume") != 0;
    g_settings.enableAppMute = Wh_GetIntSetting(L"enable_app_mute") != 0;
    g_settings.enableLiveView = Wh_GetIntSetting(L"enable_live_view") != 0;
    g_settings.enableGuideOverlay = Wh_GetIntSetting(L"enable_guide_overlay") != 0;
    g_settings.showToast = Wh_GetIntSetting(L"show_toast") != 0;
    g_settings.logDebug = Wh_GetIntSetting(L"log_debug") != 0;
    g_logToFile = g_settings.logDebug;

    GpLog(L"Settings loaded: controller=%d (-1 = automatic) poll=%u appStep=%d guideOverlay=%d fpsOverlay=%s toast=%d debug=%d",
           g_settings.controllerIndex, g_settings.pollIntervalMs, g_settings.appVolumeStepPercent,
           (int)g_settings.enableGuideOverlay, g_settings.fpsOverlayAmd ? L"AMD" : L"NVIDIA",
           (int)g_settings.showToast, (int)g_settings.logDebug);
}

// ---------------------------------------------------------------------------
// Toast Window (replaces the AutoHotkey ToolTip)
// ---------------------------------------------------------------------------
static const WCHAR* const kToastWindowClass = L"WindhawkGamepadShortcutsToast";
static HINSTANCE g_toastClassModule = NULL;

static LRESULT CALLBACK ToastWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            HBRUSH bg = CreateSolidBrush(RGB(255, 255, 225));
            FillRect(hdc, &rc, bg);
            DeleteObject(bg);
            FrameRect(hdc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
            SetBkMode(hdc, TRANSPARENT);
            HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
            HFONT oldFont = (HFONT)SelectObject(hdc, font);
            RECT textRc = rc;
            InflateRect(&textRc, -6, 0);
            DrawTextW(hdc, g_toastText, -1, &textRc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            SelectObject(hdc, oldFont);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_TIMER:
            if (wParam == 1) {
                KillTimer(hwnd, 1);
                ShowWindow(hwnd, SW_HIDE);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// The window class must belong to the mod DLL, not to explorer.exe. Windows
// removes the classes of a DLL when the DLL unloads. A class of explorer.exe
// would keep the address of ToastWndProc after the mod unloads.
static HINSTANCE GetModModule() {
    HINSTANCE hMod = NULL;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)&ToastWndProc, &hMod)) {
        return hMod;
    }
    return GetModuleHandleW(NULL);
}

static bool InitToastWindow() {
    g_toastClassModule = GetModModule();

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ToastWndProc;
    wc.hInstance = g_toastClassModule;
    wc.lpszClassName = kToastWindowClass;
    RegisterClassExW(&wc);  // Fails when the class is already registered. That is safe.

    g_toastHwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        kToastWindowClass, L"", WS_POPUP, 0, 0, 10, 10, NULL, NULL, g_toastClassModule, NULL);
    return g_toastHwnd != NULL;
}

static void UninitToastWindow() {
    if (g_toastHwnd) {
        KillTimer(g_toastHwnd, 1);
        DestroyWindow(g_toastHwnd);
        g_toastHwnd = NULL;
    }
    if (g_toastClassModule) {
        UnregisterClassW(kToastWindowClass, g_toastClassModule);
        g_toastClassModule = NULL;
    }
}

static void ToastShow(const WCHAR* text) {
    if (!g_settings.showToast) return;
    if (!text || !*text) return;
    if (!g_toastHwnd && !InitToastWindow()) return;

    wcsncpy(g_toastText, text, ARRAYSIZE(g_toastText) - 1);
    g_toastText[ARRAYSIZE(g_toastText) - 1] = L'\0';

    HDC hdc = GetDC(NULL);
    HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HFONT oldFont = (HFONT)SelectObject(hdc, font);
    RECT rc = {0, 0, 0, 0};
    DrawTextW(hdc, g_toastText, -1, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(hdc, oldFont);
    ReleaseDC(NULL, hdc);

    int w = (rc.right - rc.left) + 14;
    int h = (rc.bottom - rc.top) + 10;

    POINT pt = {};
    GetCursorPos(&pt);
    int x = pt.x + 16;
    int y = pt.y + 16;
    RECT work = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    if (x + w > work.right) x = work.right - w;
    if (y + h > work.bottom) y = work.bottom - h;
    if (x < work.left) x = work.left;
    if (y < work.top) y = work.top;

    SetWindowPos(g_toastHwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_toastHwnd, NULL, TRUE);
    UpdateWindow(g_toastHwnd);
    KillTimer(g_toastHwnd, 1);
    SetTimer(g_toastHwnd, 1, (UINT)kToastDurationMs, NULL);
}

static void ToastFmt(const WCHAR* fmt, ...) {
    WCHAR buffer[256] = L"";
    va_list args;
    va_start(args, fmt);
    _vsnwprintf(buffer, ARRAYSIZE(buffer) - 1, fmt, args);
    va_end(args);
    buffer[ARRAYSIZE(buffer) - 1] = L'\0';
    ToastShow(buffer);
}

// ---------------------------------------------------------------------------
// Synthetic Key Input
// ---------------------------------------------------------------------------
static void SendVirtualKey(WORD vk) {
    INPUT inputs[2] = {};
    WORD scan = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);

    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = vk;
    inputs[0].ki.wScan = scan;

    inputs[1] = inputs[0];
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;

    UINT sent = SendInput(2, inputs, sizeof(INPUT));
    GpLog(L"Key 0x%02X sent: %u of 2 events (error %lu)", vk, sent, sent == 2 ? 0UL : GetLastError());
}

// Alt + R toggles the NVIDIA performance overlay. Guide pressed three times
// sends this combination (see PollGuideTriple).
static void SendAltR() {
    INPUT inputs[4] = {};
    const WORD keys[2] = {VK_LMENU, (WORD)L'R'};

    for (int i = 0; i < 2; ++i) {
        inputs[i].type = INPUT_KEYBOARD;
        inputs[i].ki.wVk = keys[i];
        inputs[i].ki.wScan = (WORD)MapVirtualKeyW(keys[i], MAPVK_VK_TO_VSC);
    }
    for (int i = 0; i < 2; ++i) {
        inputs[3 - i] = inputs[i];
        inputs[3 - i].ki.dwFlags = KEYEVENTF_KEYUP;
    }

    SendInput(4, inputs, sizeof(INPUT));
}

// Ctrl + Shift + O toggles the metrics overlay of AMD Software: Adrenalin
// Edition. Guide pressed three times sends this combination when the FPS
// overlay setting is AMD.
static void SendCtrlShiftO() {
    INPUT inputs[6] = {};
    const WORD keys[3] = {VK_LCONTROL, VK_LSHIFT, (WORD)L'O'};
    for (int i = 0; i < 3; ++i) {
        inputs[i].type = INPUT_KEYBOARD;
        inputs[i].ki.wVk = keys[i];
        inputs[i].ki.wScan = (WORD)MapVirtualKeyW(keys[i], MAPVK_VK_TO_VSC);
    }
    for (int i = 0; i < 3; ++i) {
        inputs[5 - i] = inputs[i];
        inputs[5 - i].ki.dwFlags = KEYEVENTF_KEYUP;
    }
    SendInput(6, inputs, sizeof(INPUT));
}

// Ctrl + Alt + P: WinScreen opens or closes a live view (picture-in-picture)
// of the active window. Guide + X sends this combination.
static void SendCtrlAltP() {
    INPUT inputs[6] = {};
    const WORD keys[3] = {VK_LCONTROL, VK_LMENU, (WORD)L'P'};
    for (int i = 0; i < 3; ++i) {
        inputs[i].type = INPUT_KEYBOARD;
        inputs[i].ki.wVk = keys[i];
        inputs[i].ki.wScan = (WORD)MapVirtualKeyW(keys[i], MAPVK_VK_TO_VSC);
    }
    for (int i = 0; i < 3; ++i) {
        inputs[5 - i] = inputs[i];
        inputs[5 - i].ki.dwFlags = KEYEVENTF_KEYUP;
    }
    SendInput(6, inputs, sizeof(INPUT));
}

// Guide pressed three times: the FPS overlay (Alt + R for NVIDIA, Ctrl + Shift
// + O for AMD). A Guide press that is part of Guide + Y, Guide + X or Guide + B
// is a combo and breaks the sequence.
static bool g_guideWasDown = false;
static bool g_guidePressIsCombo = false;
static int g_guideTapCount = 0;
static ULONGLONG g_guideLastTapTick = 0;





// ---------------------------------------------------------------------------
// Focused Application Volume and Mute (WASAPI / Core Audio)
// ---------------------------------------------------------------------------
struct AppSession {
    ISimpleAudioVolume* vol;
    DWORD pid;
};

// Core Audio GUIDs. They are declared here, so the mod does not depend on
// uuid.lib symbols.
static const GUID kClsidMMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
static const GUID kIIDIMMDeviceEnumerator = {
    0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
static const GUID kIIDIAudioSessionManager2 = {
    0x77AA99A0, 0x1BD6, 0x484F, {0x8B, 0xC7, 0x2C, 0x65, 0x4C, 0x9A, 0x9B, 0x6F}};
static const GUID kIIDIAudioSessionControl2 = {
    0xBFB7FF88, 0x7239, 0x4FC9, {0x8F, 0xA2, 0x07, 0xC9, 0x50, 0xBE, 0x9C, 0x6D}};
static const GUID kIIDISimpleAudioVolume = {
    0x87CE5498, 0x68D6, 0x44E5, {0x92, 0x15, 0x6D, 0xA4, 0x7E, 0xF8, 0x83, 0xD8}};

static constexpr int kMaxAppSessions = 8;

static void GetForegroundAppIdentity(DWORD* outPid, WCHAR* outName, size_t outChars) {
    *outPid = 0;
    outName[0] = L'\0';

    HWND fg = GetForegroundWindow();
    if (!fg) return;

    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (!pid) return;
    *outPid = pid;

    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) return;

    WCHAR full[MAX_PATH] = {};
    DWORD size = MAX_PATH;
    if (QueryFullProcessImageNameW(hProc, 0, full, &size)) {
        const WCHAR* base = wcsrchr(full, L'\\');
        base = base ? base + 1 : full;
        wcsncpy(outName, base, outChars - 1);
        outName[outChars - 1] = L'\0';
    }
    CloseHandle(hProc);
}

static bool ProcessNameMatches(DWORD pid, const WCHAR* expectedName) {
    if (!pid || pid == 4 || !expectedName || !*expectedName) return false;

    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) return false;

    bool match = false;
    WCHAR full[MAX_PATH] = {};
    DWORD size = MAX_PATH;
    if (QueryFullProcessImageNameW(hProc, 0, full, &size)) {
        const WCHAR* base = wcsrchr(full, L'\\');
        base = base ? base + 1 : full;
        match = _wcsicmp(base, expectedName) == 0;
    }
    CloseHandle(hProc);
    return match;
}

// Collects the audio sessions of the foreground application. The caller must
// call Release on each returned interface.
static int CollectFocusedAppSessions(AppSession* out, int maxOut, const WCHAR* fgName) {
    int found = 0;

    DWORD fgPid = 0;
    WCHAR localName[MAX_PATH] = L"";
    GetForegroundAppIdentity(&fgPid, localName, ARRAYSIZE(localName));
    if (!fgName) fgName = localName;

    IMMDeviceEnumerator* pEnum = NULL;
    HRESULT hr = CoCreateInstance(kClsidMMDeviceEnumerator, NULL, CLSCTX_ALL,
                                  kIIDIMMDeviceEnumerator, (void**)&pEnum);
    if (FAILED(hr) || !pEnum) return 0;

    IMMDevice* pDevice = NULL;
    hr = pEnum->GetDefaultAudioEndpoint(eRender, eConsole, &pDevice);
    pEnum->Release();
    if (FAILED(hr) || !pDevice) return 0;

    IAudioSessionManager2* pMgr = NULL;
    hr = pDevice->Activate(kIIDIAudioSessionManager2, CLSCTX_ALL, NULL, (void**)&pMgr);
    pDevice->Release();
    if (FAILED(hr) || !pMgr) return 0;

    IAudioSessionEnumerator* pSessEnum = NULL;
    hr = pMgr->GetSessionEnumerator(&pSessEnum);
    pMgr->Release();
    if (FAILED(hr) || !pSessEnum) return 0;

    int count = 0;
    if (SUCCEEDED(pSessEnum->GetCount(&count))) {
        for (int i = 0; i < count && found < maxOut; ++i) {
            IAudioSessionControl* pSess = NULL;
            if (FAILED(pSessEnum->GetSession(i, &pSess)) || !pSess) continue;

            DWORD pid = 0;
            bool isMatch = false;
            IAudioSessionControl2* pCtrl2 = NULL;
            if (SUCCEEDED(pSess->QueryInterface(kIIDIAudioSessionControl2, (void**)&pCtrl2)) && pCtrl2) {
                if (SUCCEEDED(pCtrl2->GetProcessId(&pid)) && pid != 0) {
                    if (fgPid && pid == fgPid) {
                        isMatch = true;
                    } else if (ProcessNameMatches(pid, fgName)) {
                        isMatch = true;
                    }
                }
                pCtrl2->Release();
            }

            if (isMatch) {
                ISimpleAudioVolume* pVol = NULL;
                if (SUCCEEDED(pSess->QueryInterface(kIIDISimpleAudioVolume, (void**)&pVol)) && pVol) {
                    out[found].vol = pVol;
                    out[found].pid = pid;
                    ++found;
                }
            }
            pSess->Release();
        }
    }

    pSessEnum->Release();
    return found;
}

static void AppVolumeAdjust(int deltaPercent) {
    WCHAR fgName[MAX_PATH] = L"";
    DWORD fgPid = 0;
    GetForegroundAppIdentity(&fgPid, fgName, ARRAYSIZE(fgName));

    AppSession sessions[kMaxAppSessions] = {};
    int count = CollectFocusedAppSessions(sessions, kMaxAppSessions, fgName);
    if (count == 0) {
        ToastShow(L"No audio session for the foreground application");
        if (g_settings.logDebug) GpLog(L"App volume: no session for pid=%u name=%s", fgPid, fgName);
        return;
    }

    float delta = (float)deltaPercent / 100.0f;
    int pct = -1;
    for (int i = 0; i < count; ++i) {
        float vol = 0.0f;
        if (SUCCEEDED(sessions[i].vol->GetMasterVolume(&vol))) {
            float nv = vol + delta;
            if (nv < 0.0f) nv = 0.0f;
            if (nv > 1.0f) nv = 1.0f;
            sessions[i].vol->SetMasterVolume(nv, NULL);
            pct = (int)lroundf(nv * 100.0f);
        }
        sessions[i].vol->Release();
    }

    if (pct >= 0 && fgName[0]) {
        ToastFmt(L"%s: %d%%", fgName, pct);
        if (g_settings.logDebug) GpLog(L"App volume: %s -> %d%%", fgName, pct);
    }
}

static void AppToggleMute() {
    WCHAR fgName[MAX_PATH] = L"";
    DWORD fgPid = 0;
    GetForegroundAppIdentity(&fgPid, fgName, ARRAYSIZE(fgName));

    AppSession sessions[kMaxAppSessions] = {};
    int count = CollectFocusedAppSessions(sessions, kMaxAppSessions, fgName);
    if (count == 0) {
        ToastShow(L"No audio session for the foreground application");
        if (g_settings.logDebug) GpLog(L"App mute: no session for pid=%u name=%s", fgPid, fgName);
        return;
    }

    BOOL muted = FALSE;
    if (SUCCEEDED(sessions[0].vol->GetMute(&muted))) {
        BOOL newMute = muted ? FALSE : TRUE;
        HRESULT hr = sessions[0].vol->SetMute(newMute, NULL);
        if (SUCCEEDED(hr)) {
            if (fgName[0]) {
                ToastFmt(L"%s: %s", fgName, newMute ? L"MUTED" : L"SOUND ON");
            }
            if (g_settings.logDebug) GpLog(L"App mute: %s -> %d", fgName, (int)newMute);
        } else {
            ToastShow(L"App mute: the change failed");
        }
    }

    for (int i = 0; i < count; ++i) {
        sessions[i].vol->Release();
    }
}

// ---------------------------------------------------------------------------
// XInput Loading and Gamepad Polling
// ---------------------------------------------------------------------------
static bool InitXInput() {
    const WCHAR* dllList[] = {L"xinput1_4.dll", L"xinput1_3.dll", L"xinput9_1_0.dll"};

    for (size_t i = 0; i < ARRAYSIZE(dllList); ++i) {
        HMODULE hDll = LoadLibraryW(dllList[i]);
        if (!hDll) continue;

        // XInputGetStateEx (Guide button) is exported by ordinal 100 only.
        XInputGetStateFn pEx = (XInputGetStateFn)GetProcAddress(hDll, MAKEINTRESOURCEA(100));
        XInputGetStateFn pPlain = (XInputGetStateFn)GetProcAddress(hDll, "XInputGetState");

        if (pEx) {
            g_xinputRead = pEx;
            g_usingGetStateEx = true;
        } else if (pPlain) {
            g_xinputRead = pPlain;
            g_usingGetStateEx = false;
        }

        if (g_xinputRead) {
            g_hXInput = hDll;
            wcsncpy(g_xinputDllName, dllList[i], ARRAYSIZE(g_xinputDllName) - 1);
            g_xinputDllName[ARRAYSIZE(g_xinputDllName) - 1] = L'\0';
            return true;
        }
        FreeLibrary(hDll);
    }
    return false;
}

// Guide pressed three times toggles the FPS overlay of the setting. The
// count follows the Guide release edge, so each press is one tap. A Guide press
// that is part of Guide + Y (mute), Guide + B (Win + D) or Guide + X (live view) is a combo: it breaks
// the sequence and does not count. Taps further apart than kGuideTripleWindowMs
// start a new sequence. The Guide button needs XInputGetStateEx.
static void PollGuideTriple(WORD b, ULONGLONG now) {
    bool guide = (b & kPadGuide) != 0;
    bool combo = (b & (kPadY | kPadB | kPadX)) != 0;

    if (!g_usingGetStateEx || !g_settings.enableGuideOverlay) {
        g_guideWasDown = guide;
        g_guidePressIsCombo = false;
        g_guideTapCount = 0;
        return;
    }

    if (guide) {
        if (!g_guideWasDown) {
            g_guidePressIsCombo = combo;
        } else if (combo) {
            g_guidePressIsCombo = true;
        }
    } else if (g_guideWasDown) {
        if (g_guidePressIsCombo) {
            g_guideTapCount = 0;   // Guide of Guide + Y or Guide + B: not a tap.
        } else {
            if (g_guideTapCount > 0 && (now - g_guideLastTapTick) > kGuideTripleWindowMs) {
                g_guideTapCount = 0;
            }
            g_guideLastTapTick = now;
            ++g_guideTapCount;
            if (g_guideTapCount >= 3) {
                g_guideTapCount = 0;
                if (g_settings.fpsOverlayAmd) {
                    SendCtrlShiftO();
                    GpLog(L"Guide x3: Ctrl + Shift + O (AMD metrics overlay)");
                } else {
                    SendAltR();
                    GpLog(L"Guide x3: Alt + R (NVIDIA statistics overlay)");
                }
            }
        }
        g_guidePressIsCombo = false;
    }
    g_guideWasDown = guide;
}

// The slot of the setting, or (automatic) the slot that answered last and,
// when it does not answer, the first connected one. Without a controller the
// slots are read once a second, not at every poll.
static bool ReadPad(XInputState* st, ULONGLONG now) {
    if (!g_padWasConnected && now - g_lastScanTick < 1000) return false;
    if (g_settings.controllerIndex >= 0) {
        g_activeIndex = g_settings.controllerIndex;
        bool ok = g_xinputRead((DWORD)g_activeIndex, st) == ERROR_SUCCESS;
        if (!ok) g_lastScanTick = now;
        return ok;
    }
    if (g_xinputRead((DWORD)g_activeIndex, st) == ERROR_SUCCESS) return true;
    for (int i = 0; i < 4; ++i) {
        if (i != g_activeIndex && g_xinputRead((DWORD)i, st) == ERROR_SUCCESS) {
            g_activeIndex = i;
            return true;
        }
    }
    g_lastScanTick = now;
    return false;
}

static void PollGamepad() {
    if (!g_xinputRead) return;

    XInputState state = {};
    if (!ReadPad(&state, GetTickCount64())) {
        if (g_padWasConnected) {
            g_padWasConnected = false;
            if (g_settings.logDebug) GpLog(L"Controller %d disconnected", g_activeIndex + 1);
        }
        g_muteWasActive = false;
        g_liveViewWasActive = false;
        g_guideWasDown = false;
        g_guidePressIsCombo = false;
        g_guideTapCount = 0;
        return;
    }

    if (!g_padWasConnected) {
        g_padWasConnected = true;
        GpLog(L"Controller %d connected (dll=%s GetStateEx=%d)",
               g_activeIndex + 1, g_xinputDllName, (int)g_usingGetStateEx);
    }

    WORD b = state.gamepad.buttons;
    ULONGLONG now = GetTickCount64();
    static WORD s_lastButtons = 0;
    static ULONGLONG s_lastBeat = 0;
    static unsigned long s_polls = 0;
    ++s_polls;
    if (b != s_lastButtons) {
        GpLog(L"Buttons 0x%04X (was 0x%04X)", b, s_lastButtons);
        s_lastButtons = b;
    }
    if (now - s_lastBeat >= 60000) {
        s_lastBeat = now;
        GpLog(L"Alive: %lu polls, packet %lu", s_polls, (unsigned long)state.packetNumber);
    }

    // R3 + D-pad Up/Down: system volume
    if (g_settings.enableSystemVolume && (b & kPadRightThumb)) {
        if ((b & kPadDpadUp) && (now - g_lastVolumeTick >= g_settings.volumeRepeatMs)) {
            SendVirtualKey(VK_VOLUME_UP);
            g_lastVolumeTick = now;
        } else if ((b & kPadDpadDown) && (now - g_lastVolumeTick >= g_settings.volumeRepeatMs)) {
            SendVirtualKey(VK_VOLUME_DOWN);
            g_lastVolumeTick = now;
        }
    }

    // L3 + D-pad Up/Down: app volume
    if (g_settings.enableAppVolume && (b & kPadLeftThumb)) {
        if ((b & kPadDpadUp) && (now - g_lastAppVolumeTick >= g_settings.appVolumeRepeatMs)) {
            AppVolumeAdjust(g_settings.appVolumeStepPercent);
            g_lastAppVolumeTick = now;
        } else if ((b & kPadDpadDown) && (now - g_lastAppVolumeTick >= g_settings.appVolumeRepeatMs)) {
            AppVolumeAdjust(-g_settings.appVolumeStepPercent);
            g_lastAppVolumeTick = now;
        }
    }

    // Guide + Y: app mute toggle (one action per press)
    if (g_settings.enableAppMute && g_usingGetStateEx) {
        bool muteActive = (b & kPadGuide) && (b & kPadY);
        if (muteActive && !g_muteWasActive) {
            AppToggleMute();
        }
        g_muteWasActive = muteActive;
    }

    // Guide + X: Ctrl + Alt + P, the WinScreen live view (one action per press)
    if (g_settings.enableLiveView && g_usingGetStateEx) {
        bool liveActive = (b & kPadGuide) && (b & kPadX);
        if (liveActive && !g_liveViewWasActive) {
            SendCtrlAltP();
            GpLog(L"Guide + X: Ctrl + Alt + P (WinScreen live view)");
        }
        g_liveViewWasActive = liveActive;
    }

    // Guide pressed three times: the FPS overlay of the setting.
    PollGuideTriple(b, now);
}

// The timer runs at 10 ms and polls XInput at the configured interval, so a
// new poll_interval_ms value applies without a mod reload.
static VOID CALLBACK PollTimerProc(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime) {
    ULONGLONG now = GetTickCount64();
    if (now - g_lastPollTick >= g_settings.pollIntervalMs) {
        g_lastPollTick = now;
        PollGamepad();
        ULONGLONG took = GetTickCount64() - now;
        if (took >= 200) GpLog(L"Slow poll: %llu ms", took);
    }
}

// ---------------------------------------------------------------------------
// Worker Thread
// ---------------------------------------------------------------------------
static bool IsShellProcess();
// Waits until the shell window exists (or WM_QUIT arrives). Returns true if
// this process owns it.
static bool WaitForShellWindow() {
    MSG msg;
    PeekMessageW(&msg, NULL, 0, 0, PM_NOREMOVE);       // creates the message queue
    ULONGLONG start = GetTickCount64();
    while (!GetShellWindow()) {
        if (GetTickCount64() - start > 300000) {
            GpLog(L"Worker thread: no shell window after 5 min, the mod stays idle");
            return false;
        }
        MsgWaitForMultipleObjects(0, NULL, FALSE, 250, QS_ALLINPUT);
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return false;
        }
    }
    bool mine = IsShellProcess();
    GpLog(L"Worker thread: shell window after %llu ms, %s",
          GetTickCount64() - start, mine ? L"this is the shell process" : L"another process is the shell: the mod stays idle");
    return mine;
}

static DWORD WINAPI WorkerThreadProc(LPVOID lpParam) {
    GpLog(L"Worker thread starting");

    if (g_waitForShell) {
        // Wh_ModInit does not wait for the shell: it goes on at once.
        g_initOk.store(true);
        SetEvent(g_initEvent);
        if (!WaitForShellWindow()) return 0;
    }

    HRESULT hrCo = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    if (!InitXInput()) {
        GpLog(L"Worker thread: no XInput DLL available (xinput1_4/1_3/9_1_0)");
        if (SUCCEEDED(hrCo)) CoUninitialize();
        if (!g_waitForShell) SetEvent(g_initEvent);
        return 1;
    }
    GpLog(L"Worker thread: XInput loaded from %s (GetStateEx=%d)",
           g_xinputDllName, (int)g_usingGetStateEx);

    if (g_settings.showToast) {
        InitToastWindow();
    }

    UINT_PTR timerId = SetTimer(NULL, 1, (UINT)kTimerIntervalMs, (TIMERPROC)PollTimerProc);

    g_initOk.store(true);
    if (!g_waitForShell) SetEvent(g_initEvent);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    GpLog(L"Worker thread received WM_QUIT, cleaning up");

    if (timerId) KillTimer(NULL, timerId);
    // The mod does not subclass a window and does not change the cursor shape,
    // so only the toast window and the state of the worker are left to clean
    // up here.
    UninitToastWindow();
    if (g_hXInput) {
        FreeLibrary(g_hXInput);
        g_hXInput = NULL;
        g_xinputRead = NULL;
    }
    if (SUCCEEDED(hrCo)) CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk Lifecycle Hooks
// ---------------------------------------------------------------------------
// The mod runs in every explorer.exe process. Only the shell process owns the
// desktop windows, so the other processes (folder windows) stay idle and do
// not poll the controller a second time.
static bool IsShellProcess() {
    HWND shell = GetShellWindow();
    if (!shell) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(shell, &pid);
    return pid != 0 && pid == GetCurrentProcessId();
}

BOOL Wh_ModInit() {
    if (!g_logLockReady) { InitializeCriticalSection(&g_logLock); g_logLockReady = true; }
    InitLogPath();
    GpLog(L"Universal Gamepad Shortcuts (XInput): Wh_ModInit");
    LoadSettings();

    if (!GetShellWindow()) {
        GpLog(L"Process %u: no shell window yet, the worker waits for it",
               GetCurrentProcessId());
        g_waitForShell = true;
    } else if (!IsShellProcess()) {
        GpLog(L"Process %u is not the shell process: the mod stays idle",
               GetCurrentProcessId());
        return TRUE;
    }

    g_initEvent = CreateEventW(NULL, TRUE, FALSE, NULL);

    g_hWorkerThread = CreateThread(NULL, 0, WorkerThreadProc, NULL, 0, &g_workerThreadId);
    if (!g_hWorkerThread) {
        GpLog(L"Failed to create worker thread");
        CloseHandle(g_initEvent);
        g_initEvent = NULL;
        return FALSE;
    }

    WaitForSingleObject(g_initEvent, 3000);
    CloseHandle(g_initEvent);
    g_initEvent = NULL;

    if (!g_initOk.load()) {
        GpLog(L"Worker thread failed to complete initialization");
        return FALSE;
    }

    GpLog(L"Universal Gamepad Shortcuts (XInput) initialized successfully");
    return TRUE;
}

void Wh_ModUninit() {
    GpLog(L"Universal Gamepad Shortcuts (XInput): Wh_ModUninit");

    // The mod does not subclass a window and does not change the cursor shape,
    // so nothing outside the worker thread (toast window, XInput DLL) stays
    // changed when the mod stops.

    if (g_hWorkerThread && g_workerThreadId != 0) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hWorkerThread, 2000);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = NULL;
        g_workerThreadId = 0;
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    LoadSettings();
    *bReload = FALSE;
    return TRUE;
}









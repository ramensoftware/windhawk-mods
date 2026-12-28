// ==WindhawkMod==
// @id              universal-gamepad-shortcuts
// @name            Universal Gamepad Shortcuts (XInput)
// @description     Gamepad shortcuts for the Windows system volume, the volume and mute of the focused app, a picture-in-picture shortcut and the NVIDIA or AMD FPS overlay (Guide x3), without AutoHotkey
// @version         1.0.0
// @author          r4ndomico
// @github          https://github.com/r4ndomico
// @donateUrl       https://ko-fi.com/r4ndomico
// @include         windhawk.exe
// @compilerOptions -lole32 -lgdi32 -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Universal Gamepad Shortcuts (XInput)

Gamepad shortcuts for Windows, without AutoHotkey. The mod reads an XInput
controller from its own `windhawk.exe` process (a tool mod): it injects into no
other process.

| Gamepad input | Action |
| :--- | :--- |
| `R3` + `D-pad Up/Down` | Windows system volume up and down |
| `L3` + `D-pad Up/Down` | Volume of the foreground application (its audio session) |
| `Guide` + `Y` | Mute and unmute the foreground application |
| `Guide` + `X` | `Ctrl` + `Alt` + `P`: open or close a live view (picture-in-picture) of the active window in WinScreen, an app of the Microsoft Store. Off by default |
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
* Windows opens Xbox Game Bar when `Guide` is pressed, unless **Settings > Gaming >
  Game Bar > Open Xbox Game Bar using this button on a controller** is off. Turn it
  off, so the `Guide` shortcuts do not open Game Bar as well.
* The log goes to the Windhawk log (the *Advanced* tab of the mod).

---

*Feito com carinho no Brasil/RJ* 🇧🇷

If this mod helps you, consider [buying me a coffee on Ko-fi](https://ko-fi.com/r4ndomico) ☕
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
- enable_live_view: false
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
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <objbase.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <atomic>
#include <cwchar>
#include <cstdarg>
#include <cmath>

// The log goes to the Windhawk log, which has its own switch in the Advanced
// tab of the mod.
#define GpLog(...) Wh_Log(__VA_ARGS__)

static constexpr ULONGLONG kToastDurationMs = 900;

// Guide pressed three times sends the FPS overlay hotkey of the setting.
// Three taps further apart than this many milliseconds are two sequences.
static constexpr ULONGLONG kGuideTripleWindowMs = 600;

// XInput button flags
static constexpr WORD kPadDpadUp = 0x0001;
static constexpr WORD kPadDpadDown = 0x0002;
static constexpr WORD kPadLeftThumb = 0x0040;
static constexpr WORD kPadRightThumb = 0x0080;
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
    DWORD reserved;  // XInputGetStateEx (ordinal 100) writes past XINPUT_GAMEPAD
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
};

static Settings g_settings;

static HANDLE g_hWorkerThread = NULL;
static DWORD g_workerThreadId = 0;
static HANDLE g_initEvent = NULL;
static std::atomic<bool> g_initOk{false};

// Worker thread state
static UINT g_timerPeriodMs = 0;   // the period the poll timer runs at now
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

    GpLog(L"Settings loaded: controller=%d (-1 = automatic) poll=%u appStep=%d guideOverlay=%d fpsOverlay=%s toast=%d",
           g_settings.controllerIndex, g_settings.pollIntervalMs, g_settings.appVolumeStepPercent,
           (int)g_settings.enableGuideOverlay, g_settings.fpsOverlayAmd ? L"AMD" : L"NVIDIA",
           (int)g_settings.showToast);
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

// The window class belongs to the mod DLL. Windows does not unregister the
// classes of a DLL when the DLL unloads, so UninitToastWindow unregisters it.
extern "C" IMAGE_DOS_HEADER __ImageBase;

static bool InitToastWindow() {
    HINSTANCE module = (HINSTANCE)&__ImageBase;

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ToastWndProc;
    wc.hInstance = module;
    wc.lpszClassName = kToastWindowClass;
    if (!RegisterClassExW(&wc)) {
        GpLog(L"Toast: RegisterClassExW failed (error %lu), no toast", GetLastError());
        return false;
    }
    g_toastClassModule = module;

    g_toastHwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        kToastWindowClass, L"", WS_POPUP, 0, 0, 10, 10, NULL, NULL, module, NULL);
    if (!g_toastHwnd) {
        UnregisterClassW(kToastWindowClass, module);
        g_toastClassModule = NULL;
        return false;
    }
    return true;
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
    // The work area of the monitor under the cursor.
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &mi);
    RECT work = mi.rcWork;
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
// The volume keys are extended keys (E0 scan codes). Without the E0 prefix and
// KEYEVENTF_EXTENDEDKEY, a program that reads scan codes sees B and C.
static void SendVirtualKey(WORD vk) {
    INPUT inputs[2] = {};
    UINT sc = MapVirtualKeyW(vk, MAPVK_VK_TO_VSC_EX);
    DWORD flags = (sc & 0xFF00) == 0xE000 ? KEYEVENTF_EXTENDEDKEY : 0;

    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = vk;
    inputs[0].ki.wScan = (WORD)(sc & 0xFF);
    inputs[0].ki.dwFlags = flags;

    inputs[1] = inputs[0];
    inputs[1].ki.dwFlags = flags | KEYEVENTF_KEYUP;

    UINT sent = SendInput(2, inputs, sizeof(INPUT));
    GpLog(L"Key 0x%02X sent: %u of 2 events (error %lu)", vk, sent, sent == 2 ? 0UL : GetLastError());
}

// Alt + R toggles the statistics overlay of the NVIDIA app. Guide pressed
// three times sends it when the FPS overlay setting is NVIDIA.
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

// Collects the audio sessions of the foreground application (its process id
// and image name, read once by the caller). The caller must call Release on
// each returned interface.
static int CollectFocusedAppSessions(AppSession* out, int maxOut, DWORD fgPid, const WCHAR* fgName) {
    int found = 0;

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
    int count = CollectFocusedAppSessions(sessions, kMaxAppSessions, fgPid, fgName);
    if (count == 0) {
        ToastShow(L"No audio session for the foreground application");
        GpLog(L"App volume: no session for pid=%u name=%s", fgPid, fgName);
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
        GpLog(L"App volume: %s -> %d%%", fgName, pct);
    }
}

static void AppToggleMute() {
    WCHAR fgName[MAX_PATH] = L"";
    DWORD fgPid = 0;
    GetForegroundAppIdentity(&fgPid, fgName, ARRAYSIZE(fgName));

    AppSession sessions[kMaxAppSessions] = {};
    int count = CollectFocusedAppSessions(sessions, kMaxAppSessions, fgPid, fgName);
    if (count == 0) {
        ToastShow(L"No audio session for the foreground application");
        GpLog(L"App mute: no session for pid=%u name=%s", fgPid, fgName);
        return;
    }

    // The first session decides the new state; every session of the app gets
    // it (a game or a chat app can have several).
    BOOL muted = FALSE;
    if (SUCCEEDED(sessions[0].vol->GetMute(&muted))) {
        BOOL newMute = muted ? FALSE : TRUE;
        HRESULT hr = S_OK;
        for (int i = 0; i < count; ++i) {
            HRESULT one = sessions[i].vol->SetMute(newMute, NULL);
            if (FAILED(one)) hr = one;
        }
        if (SUCCEEDED(hr)) {
            if (fgName[0]) {
                ToastFmt(L"%s: %s", fgName, newMute ? L"MUTED" : L"SOUND ON");
            }
            GpLog(L"App mute: %s -> %d", fgName, (int)newMute);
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
        HMODULE hDll = LoadLibraryExW(dllList[i], NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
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
// that is part of Guide + Y (mute), Guide + X (live view) or Guide + B (a
// combo of the Desktop Icon Enhancer mod) is a combo: it breaks the sequence
// and does not count. Taps further apart than kGuideTripleWindowMs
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
            GpLog(L"Controller %d disconnected", g_activeIndex + 1);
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

// The timer runs at the poll interval while a controller answers and once a
// second otherwise. A new poll_interval_ms applies at the next tick.
static VOID CALLBACK PollTimerProc(HWND, UINT, UINT_PTR idEvent, DWORD) {
    ULONGLONG start = GetTickCount64();
    PollGamepad();
    ULONGLONG took = GetTickCount64() - start;
    if (took >= 200) GpLog(L"Slow poll: %llu ms", took);

    UINT period = g_padWasConnected ? (UINT)g_settings.pollIntervalMs : 1000;
    if (period != g_timerPeriodMs) {
        g_timerPeriodMs = period;
        SetTimer(NULL, idEvent, period, PollTimerProc);  // re-arms the same thread timer
    }
}

// ---------------------------------------------------------------------------
// Worker Thread
// ---------------------------------------------------------------------------
// WhTool_ModSettingsChanged posts this thread message, so the settings are read
// on the worker thread, the only thread that uses them.
static constexpr UINT kMsgReloadSettings = WM_APP + 1;

static DWORD WINAPI WorkerThreadProc(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, NULL, 0, 0, PM_NOREMOVE);  // the message queue exists from here on
    GpLog(L"Worker thread starting");

    HRESULT hrCo = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    if (!InitXInput()) {
        GpLog(L"Worker thread: no XInput DLL available (xinput1_4/1_3/9_1_0)");
        if (SUCCEEDED(hrCo)) CoUninitialize();
        SetEvent(g_initEvent);
        return 1;
    }
    GpLog(L"Worker thread: XInput loaded from %s (GetStateEx=%d)",
           g_xinputDllName, (int)g_usingGetStateEx);

    if (g_settings.showToast) {
        InitToastWindow();
    }

    g_timerPeriodMs = 1000;
    UINT_PTR timerId = SetTimer(NULL, 0, g_timerPeriodMs, PollTimerProc);

    g_initOk.store(true);
    SetEvent(g_initEvent);

    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        if (msg.hwnd == NULL && msg.message == kMsgReloadSettings) {
            LoadSettings();
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    GpLog(L"Worker thread received WM_QUIT, cleaning up");

    if (timerId) KillTimer(NULL, timerId);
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
// Tool mod callbacks (the mod runs in its own windhawk.exe process)
// ---------------------------------------------------------------------------
BOOL WhTool_ModInit() {
    GpLog(L"Universal Gamepad Shortcuts (XInput): init");
    LoadSettings();

    g_initEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!g_initEvent) return FALSE;

    g_hWorkerThread = CreateThread(NULL, 0, WorkerThreadProc, NULL, 0, &g_workerThreadId);
    if (!g_hWorkerThread) {
        GpLog(L"Failed to create worker thread");
        CloseHandle(g_initEvent);
        g_initEvent = NULL;
        return FALSE;
    }

    // Every path of the worker signals the event.
    WaitForSingleObject(g_initEvent, INFINITE);
    CloseHandle(g_initEvent);
    g_initEvent = NULL;

    if (!g_initOk.load()) {
        GpLog(L"Worker thread failed to complete initialization");
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = NULL;
        g_workerThreadId = 0;
        return FALSE;
    }

    GpLog(L"Universal Gamepad Shortcuts (XInput) initialized successfully");
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_workerThreadId) PostThreadMessageW(g_workerThreadId, kMsgReloadSettings, 0, 0);
}

void WhTool_ModUninit() {
    GpLog(L"Universal Gamepad Shortcuts (XInput): uninit");
    if (g_hWorkerThread) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = NULL;
        g_workerThreadId = 0;
    }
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

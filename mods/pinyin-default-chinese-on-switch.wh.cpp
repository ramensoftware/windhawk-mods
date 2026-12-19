// ==WindhawkMod==
// @id              pinyin-default-chinese-on-switch
// @name            Pinyin Default Chinese on Switch
// @description     Resets Microsoft Pinyin to Chinese mode whenever switching into it from another keyboard layout, while preserving Shift to toggle Chinese/English.
// @version         1.0.0
// @author          thd2020
// @github          https://github.com/thd2020
// @include         windhawk.exe
// @include         windhawk-mod.exe
// @include         windhawk-mod-uiaccess.exe
// @compilerOptions -luser32 -limm32 -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Pinyin Default Chinese on Switch

Resets Microsoft Pinyin (Simplified Chinese, `0x0804`) to Chinese mode (`中`)
whenever you switch into it from another keyboard layout (such as English US),
while leaving `Shift` completely free to toggle between Chinese and English
once you are inside Microsoft Pinyin.

## Why this mod exists

On Windows 10 and 11, switching into Microsoft Pinyin often lands in English
(`英`) mode for three reasons:

1. **Sticky English state:** If Microsoft Pinyin was left in `英` mode earlier,
   switching out to English US and back into Microsoft Pinyin keeps it in `英`.
2. **`Ctrl+Shift` vs. `Shift` collision:** When `Ctrl+Shift` is used to switch
   keyboard layouts, releasing `Shift` a fraction of a second after `Ctrl`
   triggers Microsoft Pinyin's own `Shift` toggle and flips `中` back to `英`.
3. **Hardcoded English-app list:** Microsoft Pinyin (`ChsEM.dll`) forces English
   mode on entry in apps such as PowerShell, Command Prompt, File Explorer,
   Visual Studio (`devenv.exe`), Vim, and Bash, even when `Default Mode` is set
   to Chinese.

Unlike mods that permanently lock Microsoft Pinyin in Chinese mode (which block
temporary `Shift` toggling) and inject into every process (`*`), this mod runs
as a lightweight Windhawk tool mod in its own process, uses read-only raw
keyboard input (`WM_INPUT`) and out-of-context WinEvent hooks (no DLL injection
and no global `WH_KEYBOARD_LL` hook), and only acts on a layout transition into
`0x0804`.

## Behavior

- **Switching from another layout into Microsoft Pinyin (`!= 0x0804` -> `0x0804`):**
  Opens the IME if closed and sets conversion mode to Simplified Chinese
  (`0x0401` with Chinese punctuation, or `0x0001` with English punctuation).
  After all layout-switch keys (`Ctrl`, `Shift`, `Alt`, `Win`, `Space`) are
  released, a brief settle check catches trailing `Shift` key-ups from
  `Ctrl+Shift` and asynchronous resets in terminals or File Explorer.
- **Staying inside Microsoft Pinyin (`0x0804`):** The mod stays hands-off, so
  tapping `Shift` toggles freely between `中` and `英`. Pressing a fresh `Shift`
  immediately after releasing the switch chord cancels the settle check.
- **Administrator windows:** Supported automatically on Windhawk 2.0 via
  `windhawk-mod-uiaccess.exe`. On Windhawk 1.7.3, elevated windows cannot be
  modified from a non-elevated tool host due to Windows UIPI.

---

# 切换微软拼音时默认中文

每次从其他键盘布局（例如美式英文键盘）切换进微软拼音（简体中文 `0x0804`）时，
自动将微软拼音重置为中文模式（`中`）；进入微软拼音后不再干预，仍然可以随时按
`Shift` 临时切换中/英文。

与全局注入所有进程并永久锁死中文模式的 mod 不同，本 mod 以 Windhawk 独立工具进程
运行，不注入其他程序、不安装全局键盘钩子（`WH_KEYBOARD_LL`），并处理了 `Ctrl+Shift`
切换时 `Shift` 稍晚松开导致的误切英文，以及 PowerShell、资源管理器等程序强制切英文的问题。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- chinesePunctuation: true
  $name: Use Chinese punctuation by default
  $name:zh-CN: 默认启用中文标点
  $description: >-
    When resetting Microsoft Pinyin to Chinese mode, enable Chinese punctuation
    (0x0401) instead of English punctuation (0x0001).
  $description:zh-CN: >-
    重置微软拼音为中文模式时，同时启用中文标点（0x0401）；
    关闭则保留英文标点（0x0001）。
- settleDelayMs: 80
  $name: Post-release settle delay (ms)
  $name:zh-CN: 按键松开后二次确认延迟（毫秒）
  $description: >-
    Delay after switch keys are released before the final Chinese-mode check,
    catching trailing Shift releases from Ctrl+Shift and apps that force English
    on entry. Range: 20-500.
  $description:zh-CN: >-
    切换快捷键松开后等待多久再做一次中文状态确认，用于兜底 Ctrl+Shift
    晚松开 Shift 或终端/资源管理器自动切回英文。范围：20-500。
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <imm.h>
#include <shellapi.h>

#include <atomic>
#include <cwchar>

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif

namespace {

constexpr LANGID kZhCnLang = 0x0804;
constexpr WPARAM kImcGetConversionMode = 0x0001;
constexpr WPARAM kImcSetConversionMode = 0x0002;
constexpr WPARAM kImcGetOpenStatus = 0x0005;
constexpr WPARAM kImcSetOpenStatus = 0x0006;

constexpr UINT_PTR kTimerPollId = 1;
constexpr UINT kPollIntervalMs = 25;
constexpr ULONGLONG kFocusSyncDelayMs = 50;
constexpr ULONGLONG kProbeWindowMs = 200;
constexpr ULONGLONG kMaxWaitReleaseMs = 600;
constexpr UINT kImeTimeoutMs = 80;

constexpr wchar_t kWindowClassName[] = L"WhPinyinDefaultChineseOnSwitchWnd";

enum class WatchPhase {
    Idle,
    Probing,
    WaitRelease,
};

struct TargetInfo {
    HWND hwnd = nullptr;
    DWORD tid = 0;
    LANGID lang = 0;
};

std::atomic<bool> g_chinesePunctuation{true};
std::atomic<DWORD> g_settleDelayMs{80};

HANDLE g_workerThread = nullptr;
std::atomic<bool> g_workerReady{false};
std::atomic<HWND> g_msgWnd{nullptr};

// Accessed exclusively on the worker thread.
LANGID g_lastLang = 0;
WatchPhase g_phase = WatchPhase::Idle;
bool g_timerActive = false;
ULONGLONG g_earliestCheckAt = 0;
ULONGLONG g_deadline = 0;
ULONGLONG g_releaseClearedAt = 0;
HWINEVENTHOOK g_hookForeground = nullptr;
HWINEVENTHOOK g_hookCaptureEnd = nullptr;
HWINEVENTHOOK g_hookFocus = nullptr;

void LoadSettings() {
    g_chinesePunctuation.store(Wh_GetIntSetting(L"chinesePunctuation") != 0,
                               std::memory_order_relaxed);
    int delayMs = Wh_GetIntSetting(L"settleDelayMs");
    if (delayMs < 20) {
        delayMs = 20;
    } else if (delayMs > 500) {
        delayMs = 500;
    }
    g_settleDelayMs.store(static_cast<DWORD>(delayMs),
                          std::memory_order_relaxed);
}

bool AreSwitchKeysDown() {
    static constexpr int kKeys[] = {
        VK_SHIFT, VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN, VK_SPACE,
    };
    for (int vk : kKeys) {
        if (GetAsyncKeyState(vk) & 0x8000) {
            return true;
        }
    }
    return false;
}

bool IsModifierSwitchVKey(USHORT vk) {
    switch (vk) {
        case VK_SHIFT:
        case VK_LSHIFT:
        case VK_RSHIFT:
        case VK_CONTROL:
        case VK_LCONTROL:
        case VK_RCONTROL:
        case VK_MENU:
        case VK_LMENU:
        case VK_RMENU:
        case VK_LWIN:
        case VK_RWIN:
            return true;
        default:
            return false;
    }
}

bool IsTransientShellWindow(const wchar_t* cls) {
    return lstrcmpW(cls, L"MultitaskingViewFrame") == 0 ||
           lstrcmpW(cls, L"TaskSwitcherWnd") == 0 ||
           lstrcmpW(cls, L"ForegroundStaging") == 0 ||
           lstrcmpW(cls, L"Shell_TrayWnd") == 0 ||
           lstrcmpW(cls, L"Shell_SecondaryTrayWnd") == 0;
}

TargetInfo GetActiveTarget() {
    TargetInfo info{};
    HWND fg = GetForegroundWindow();
    if (!fg) {
        return info;
    }

    wchar_t cls[64] = {};
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) > 0 &&
        IsTransientShellWindow(cls)) {
        return info;
    }

    DWORD fgTid = GetWindowThreadProcessId(fg, nullptr);
    if (!fgTid) {
        return info;
    }

    HWND target = fg;
    DWORD targetTid = fgTid;

    if (lstrcmpW(cls, L"ApplicationFrameWindow") == 0) {
        HWND core =
            FindWindowExW(fg, nullptr, L"Windows.UI.Core.CoreWindow", nullptr);
        if (core) {
            DWORD coreTid = GetWindowThreadProcessId(core, nullptr);
            if (coreTid) {
                target = core;
                targetTid = coreTid;
            }
        }
    } else {
        GUITHREADINFO gti{};
        gti.cbSize = sizeof(gti);
        if (GetGUIThreadInfo(fgTid, &gti)) {
            if (gti.hwndFocus) {
                DWORD focusTid =
                    GetWindowThreadProcessId(gti.hwndFocus, nullptr);
                if (focusTid) {
                    target = gti.hwndFocus;
                    targetTid = focusTid;
                }
            } else if (gti.hwndActive) {
                DWORD activeTid =
                    GetWindowThreadProcessId(gti.hwndActive, nullptr);
                if (activeTid) {
                    target = gti.hwndActive;
                    targetTid = activeTid;
                }
            }
        }
    }

    HKL hkl = GetKeyboardLayout(targetTid);
    if (!hkl && targetTid != fgTid) {
        hkl = GetKeyboardLayout(fgTid);
    }

    info.hwnd = target;
    info.tid = targetTid;
    info.lang = LOWORD(reinterpret_cast<UINT_PTR>(hkl));
    return info;
}

bool SendIme(HWND imeWnd,
             WPARAM cmd,
             LPARAM param,
             DWORD_PTR* outResult = nullptr) {
    DWORD_PTR res = 0;
    if (!SendMessageTimeoutW(imeWnd, WM_IME_CONTROL, cmd, param,
                             SMTO_ABORTIFHUNG | SMTO_NORMAL, kImeTimeoutMs,
                             &res)) {
        return false;
    }
    if (outResult) {
        *outResult = res;
    }
    return true;
}

void ForceChinese(HWND target) {
    if (!target) {
        return;
    }

    HWND imeWnd = ImmGetDefaultIMEWnd(target);
    if (!imeWnd) {
        HWND fg = GetForegroundWindow();
        if (fg && fg != target) {
            imeWnd = ImmGetDefaultIMEWnd(fg);
        }
    }
    if (!imeWnd) {
        return;
    }

    DWORD_PTR openStatus = 0;
    DWORD_PTR convMode = 0;
    if (!SendIme(imeWnd, kImcGetOpenStatus, 0, &openStatus)) {
        return;
    }
    if (!SendIme(imeWnd, kImcGetConversionMode, 0, &convMode)) {
        return;
    }

    // Already open and in Chinese (native) mode: leave user's state untouched.
    if (openStatus != 0 && (convMode & IME_CMODE_NATIVE) != 0) {
        return;
    }

    if (openStatus == 0) {
        SendIme(imeWnd, kImcSetOpenStatus, 1);
        if (!SendIme(imeWnd, kImcGetConversionMode, 0, &convMode)) {
            convMode = 0;
        }
    }

    if ((convMode & IME_CMODE_NATIVE) == 0) {
        bool useZhPunct = g_chinesePunctuation.load(std::memory_order_relaxed);
        DWORD_PTR desired = convMode | IME_CMODE_NATIVE;
        if (useZhPunct) {
            desired |= IME_CMODE_SYMBOL;
        } else {
            desired &= ~static_cast<DWORD_PTR>(IME_CMODE_SYMBOL);
        }
        SendIme(imeWnd, kImcSetConversionMode, static_cast<LPARAM>(desired));
    }
}

void StartPollTimer(HWND hwnd) {
    if (!g_timerActive && hwnd) {
        SetTimer(hwnd, kTimerPollId, kPollIntervalMs, nullptr);
        g_timerActive = true;
    }
}

void StopPollTimer(HWND hwnd) {
    if (g_timerActive && hwnd) {
        KillTimer(hwnd, kTimerPollId);
        g_timerActive = false;
    }
}

void ScheduleProbe(HWND hwnd, ULONGLONG delayMs, bool pushDelayIfProbing) {
    ULONGLONG now = GetTickCount64();
    if (g_phase == WatchPhase::Idle) {
        g_phase = WatchPhase::Probing;
        g_earliestCheckAt = now + delayMs;
        g_deadline = g_earliestCheckAt + kProbeWindowMs;
        StartPollTimer(hwnd);
    } else if (g_phase == WatchPhase::Probing) {
        if (pushDelayIfProbing && now + delayMs > g_earliestCheckAt) {
            g_earliestCheckAt = now + delayMs;
        }
        ULONGLONG newDeadline = g_earliestCheckAt + kProbeWindowMs;
        if (newDeadline > g_deadline) {
            g_deadline = newDeadline;
        }
    }
}

void OnPollTick(HWND hwnd) {
    ULONGLONG now = GetTickCount64();
    if (g_phase == WatchPhase::Probing && now < g_earliestCheckAt) {
        return;
    }

    TargetInfo cur = GetActiveTarget();
    if (!cur.hwnd || cur.lang == 0) {
        if (now >= g_deadline) {
            g_phase = WatchPhase::Idle;
            StopPollTimer(hwnd);
        }
        return;
    }

    if (g_lastLang == 0) {
        g_lastLang = cur.lang;
        g_phase = WatchPhase::Idle;
        StopPollTimer(hwnd);
        return;
    }

    if (cur.lang != kZhCnLang) {
        g_lastLang = cur.lang;
        if (g_phase == WatchPhase::WaitRelease || now >= g_deadline) {
            g_phase = WatchPhase::Idle;
            StopPollTimer(hwnd);
        }
        return;
    }

    // cur.lang == kZhCnLang (Microsoft Pinyin).
    if (g_lastLang != kZhCnLang) {
        g_lastLang = kZhCnLang;
        ForceChinese(cur.hwnd);
        g_phase = WatchPhase::WaitRelease;
        g_releaseClearedAt = AreSwitchKeysDown() ? 0 : now;
        g_deadline = now + kMaxWaitReleaseMs;
        return;
    }

    if (g_phase == WatchPhase::WaitRelease) {
        ULONGLONG settleDelay = static_cast<ULONGLONG>(
            g_settleDelayMs.load(std::memory_order_relaxed));
        if (AreSwitchKeysDown()) {
            g_releaseClearedAt = 0;
        } else if (g_releaseClearedAt == 0) {
            g_releaseClearedAt = now;
        } else if (now - g_releaseClearedAt >= settleDelay) {
            ForceChinese(cur.hwnd);
            g_phase = WatchPhase::Idle;
            StopPollTimer(hwnd);
            return;
        }

        if (now >= g_deadline) {
            ForceChinese(cur.hwnd);
            g_phase = WatchPhase::Idle;
            StopPollTimer(hwnd);
        }
        return;
    }

    // Already in Microsoft Pinyin and no transition occurred: stay hands-off.
    if (now >= g_deadline) {
        g_phase = WatchPhase::Idle;
        StopPollTimer(hwnd);
    }
}

void OnRawInput(HWND hwnd, HRAWINPUT hRawInput) {
    RAWINPUT ri{};
    UINT size = sizeof(ri);
    if (GetRawInputData(hRawInput, RID_INPUT, &ri, &size,
                        sizeof(RAWINPUTHEADER)) == static_cast<UINT>(-1)) {
        return;
    }
    if (ri.header.dwType != RIM_TYPEKEYBOARD) {
        return;
    }

    const USHORT vk = ri.data.keyboard.VKey;
    const bool isUp = (ri.data.keyboard.Flags & RI_KEY_BREAK) != 0;

    // If all switch keys already cleared after entering Pinyin and the user
    // presses a fresh Shift down, abort the settle beat so Shift toggles
    // freely.
    if (!isUp && (vk == VK_SHIFT || vk == VK_LSHIFT || vk == VK_RSHIFT) &&
        g_phase == WatchPhase::WaitRelease && g_releaseClearedAt != 0) {
        g_phase = WatchPhase::Idle;
        StopPollTimer(hwnd);
        return;
    }

    if (IsModifierSwitchVKey(vk)) {
        ScheduleProbe(hwnd, 0, false);
    } else if (vk == VK_SPACE && ((GetAsyncKeyState(VK_LWIN) & 0x8000) ||
                                  (GetAsyncKeyState(VK_RWIN) & 0x8000) ||
                                  (GetAsyncKeyState(VK_CONTROL) & 0x8000))) {
        ScheduleProbe(hwnd, 0, false);
    }
}

void CALLBACK
WinEventProc(HWINEVENTHOOK, DWORD event, HWND, LONG, LONG, DWORD, DWORD) {
    HWND hwnd = g_msgWnd.load(std::memory_order_relaxed);
    if (!hwnd) {
        return;
    }

    if (event == EVENT_SYSTEM_FOREGROUND) {
        ScheduleProbe(hwnd, kFocusSyncDelayMs, true);
    } else if (event == EVENT_OBJECT_FOCUS ||
               event == EVENT_SYSTEM_CAPTUREEND) {
        ScheduleProbe(hwnd, kFocusSyncDelayMs, false);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_INPUT:
            OnRawInput(hwnd, reinterpret_cast<HRAWINPUT>(lParam));
            return 0;
        case WM_TIMER:
            if (wParam == kTimerPollId) {
                OnPollTick(hwnd);
                return 0;
            }
            break;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY: {
            StopPollTimer(hwnd);
            g_msgWnd.store(nullptr, std::memory_order_release);
            RAWINPUTDEVICE ridRemove{};
            ridRemove.usUsagePage = 0x01;
            ridRemove.usUsage = 0x06;
            ridRemove.dwFlags = RIDEV_REMOVE;
            ridRemove.hwndTarget = nullptr;
            RegisterRawInputDevices(&ridRemove, 1, sizeof(ridRemove));
            PostQuitMessage(0);
            return 0;
        }
        default:
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerThreadProc(LPVOID param) {
    HANDLE readyEvent = static_cast<HANDLE>(param);
    HINSTANCE hInstance = GetModuleHandleW(nullptr);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = kWindowClassName;
    if (!RegisterClassExW(&wc) &&
        GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"RegisterClassExW failed (%lu)", GetLastError());
        SetEvent(readyEvent);
        return 1;
    }

    HWND hwnd = CreateWindowExW(0, kWindowClassName, L"", 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, hInstance, nullptr);
    if (!hwnd) {
        Wh_Log(L"CreateWindowExW failed (%lu)", GetLastError());
        UnregisterClassW(kWindowClassName, hInstance);
        SetEvent(readyEvent);
        return 1;
    }

    g_msgWnd.store(hwnd, std::memory_order_release);
    g_lastLang = GetActiveTarget().lang;
    g_phase = WatchPhase::Idle;
    g_timerActive = false;
    g_earliestCheckAt = 0;
    g_deadline = 0;
    g_releaseClearedAt = 0;

    RAWINPUTDEVICE rid{};
    rid.usUsagePage = 0x01;
    rid.usUsage = 0x06;
    rid.dwFlags = RIDEV_INPUTSINK;
    rid.hwndTarget = hwnd;
    if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        Wh_Log(L"RegisterRawInputDevices failed (%lu)", GetLastError());
    }

    g_hookForeground = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, WinEventProc,
        0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    g_hookCaptureEnd = SetWinEventHook(
        EVENT_SYSTEM_CAPTUREEND, EVENT_SYSTEM_CAPTUREEND, nullptr, WinEventProc,
        0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    g_hookFocus = SetWinEventHook(
        EVENT_OBJECT_FOCUS, EVENT_OBJECT_FOCUS, nullptr, WinEventProc, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);

    g_workerReady.store(true, std::memory_order_release);
    SetEvent(readyEvent);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_hookFocus) {
        UnhookWinEvent(g_hookFocus);
        g_hookFocus = nullptr;
    }
    if (g_hookCaptureEnd) {
        UnhookWinEvent(g_hookCaptureEnd);
        g_hookCaptureEnd = nullptr;
    }
    if (g_hookForeground) {
        UnhookWinEvent(g_hookForeground);
        g_hookForeground = nullptr;
    }

    g_msgWnd.store(nullptr, std::memory_order_release);
    UnregisterClassW(kWindowClassName, hInstance);
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    LoadSettings();

    g_workerReady.store(false, std::memory_order_relaxed);
    HANDLE readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!readyEvent) {
        Wh_Log(L"CreateEventW failed (%lu)", GetLastError());
        return FALSE;
    }

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, readyEvent, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed (%lu)", GetLastError());
        CloseHandle(readyEvent);
        return FALSE;
    }

    WaitForSingleObject(readyEvent, INFINITE);
    CloseHandle(readyEvent);

    if (!g_workerReady.load(std::memory_order_acquire)) {
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
}

void WhTool_ModUninit() {
    HWND hwnd = g_msgWnd.load(std::memory_order_acquire);
    if (hwnd) {
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
    }

    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
}

#if !__has_include(<windhawk_tool_mod.h>)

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

#endif

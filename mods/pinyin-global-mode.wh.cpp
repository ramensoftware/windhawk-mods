// ==WindhawkMod==
// @id              pinyin-global-mode
// @name            Pinyin Global Mode
// @name:zh-CN      微软拼音全局中英文模式
// @description     Switch Microsoft Pinyin between Chinese and English with a hotkey and keep your choice across apps.
// @description:zh-CN 用快捷键切换微软拼音的中英文模式，切换应用或输入框时自动恢复上次选择。
// @version         0.2.2
// @author          Barrypp-zzx
// @github          https://github.com/Barrypp-zzx
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -limm32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Pinyin Global Mode

Keep Microsoft Pinyin in the same mode across apps. For example, switch to
English in your editor and Pinyin will also use English in your browser.

1. Disable other IME mode locks, including Chinese IME fixed mode.
2. Select Microsoft Pinyin and click a regular text field.
3. Press **Ctrl+Space** to switch between Chinese and English. The mod saves
   your choice and restores it when you move to another window or field.

Until you use the hotkey, the mod follows the first mode it can read after
loading. Only the mod's hotkey saves a preference. Changes made with Shift
or the taskbar button may be undone at the next check.

## Hotkey conflicts

If you use Ctrl+Space for code completion, turn off **Use Ctrl+Space** to
use **Ctrl+Alt+M** instead. You can change the letter. The mod also tries
this shortcut if it can't register Ctrl+Space. If neither is available,
choose a free shortcut and reload the mod.

The active shortcut is reserved system-wide, even on the ENG keyboard.
It doesn't switch keyboard layouts.

## Compatibility

- Intended for PCs where Microsoft Pinyin is the only Simplified Chinese
  IME. The mod checks the language ID (0x0804), so it can affect other
  IMEs with that ID. Switching to English also clears Chinese punctuation.
- The mod runs in 64-bit Explorer and skips standard password fields.
  Elevated apps, custom controls and fields with the IME disabled may
  not respond. If you type immediately after switching windows, the first
  character may use the previous mode.

---

# 微软拼音全局中英文模式

让微软拼音在不同应用中保持同一种模式。例如，在编辑器里切到英文后，
再切到浏览器，微软拼音也会恢复为英文。

1. 停用 Chinese IME fixed mode 等会锁定输入法模式的工具。
2. 选择微软拼音，点击普通文本框。
3. 按 **Ctrl+空格** 切换中英文。模组会记住这次选择，切换窗口或输入框时自动恢复。

在首次使用模组快捷键之前，模组会沿用本次加载后读到的第一个模式。
只有模组快捷键会保存偏好。用 Shift 或任务栏按钮临时切换后，下次检查时可能恢复原来的模式。

## 快捷键冲突

如果需要用 Ctrl+空格 触发代码补全，请关闭“使用 Ctrl+空格”，改用 **Ctrl+Alt+M**。
备用字母可以修改。注册 Ctrl+空格 失败时，模组也会尝试使用备用快捷键。
若没有可用的快捷键，请换一个未被占用的组合键并重新加载模组。

生效的快捷键会在全系统占用，即使选中 ENG 键盘也一样。按下它不会切换键盘布局。

## 兼容性

- 适合仅安装微软拼音这一种简体中文输入法的电脑。模组按语言 ID（0x0804）识别输入法，
  其他使用相同 ID 的输入法也可能受影响。切到英文时会同时清除中文标点标志。
- 模组在 64 位资源管理器中运行，跳过标准密码框。以管理员身份运行的应用、
  自绘控件和禁用输入法的输入框可能无法同步。切窗后立即打字，首字可能仍使用原来的模式。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- CtrlSpace: true
  $name: Use Ctrl+Space
  $name:zh-CN: 使用 Ctrl+空格
  $description: Turn this off to free Ctrl+Space for other apps. The alternative shortcut is used when this is off or Ctrl+Space is unavailable.
  $description:zh-CN: 关闭后可将 Ctrl+空格 留给其他应用。关闭此项或注册 Ctrl+空格 失败时，模组会使用备用快捷键。
- Key: M
  $name: Alternative shortcut (Ctrl+Alt+letter)
  $name:zh-CN: 备用快捷键（Ctrl+Alt+字母）
  $description: Enter one letter from A to Z. The default M gives Ctrl+Alt+M.
  $description:zh-CN: 输入一个 A 到 Z 的字母，不区分大小写。默认填 M，快捷键为 Ctrl+Alt+M。
- Watchdog: true
  $name: Check the mode periodically
  $name:zh-CN: 定期检查输入模式
  $description: Check every 750 ms while you stay in the same field. Turn this off to check only on load, focus changes and hotkey presses, including brief follow-up checks.
  $description:zh-CN: 在同一输入框内每 750 毫秒检查一次。关闭后仅在加载、切换窗口或输入框、按下快捷键时检查，并在短时间内复查。
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <imm.h>
#include <windhawk_api.h>

namespace {
// IMM IME window control commands. Not all desktop SDKs declare these.
constexpr WPARAM kReadMode = 1, kWriteMode = 2, kIsOpen = 5;
constexpr int kHotkey = 1;
constexpr wchar_t kStorage[] = L"ManualNativeMode";
constexpr DWORD kCheckMs = 750;
constexpr DWORD kTimeoutMs = 45;
HANDLE stopEvent, worker, readyEvent;
UINT key;
bool watchdog, preferSpace;
DWORD startError;
// Accessed only by the worker and its out-of-context callbacks.
bool focusChanged;
int desired = -1;

struct Target {
    HWND focus;
    HWND ime;
    DWORD thread;
    bool operator==(const Target&) const = default;
};

Target CurrentTarget() {
    GUITHREADINFO gui{};
    gui.cbSize = sizeof(gui);
    if (!GetGUIThreadInfo(0, &gui) || !gui.hwndFocus ||
        gui.hwndActive != GetForegroundWindow() || !gui.hwndActive ||
        (gui.flags & (GUI_INMENUMODE | GUI_INMOVESIZE | GUI_POPUPMENUMODE))) {
        return {};
    }
    HWND focus = gui.hwndFocus;
    DWORD thread = GetWindowThreadProcessId(focus, nullptr);
    if (!thread || LOWORD(reinterpret_cast<UINT_PTR>(GetKeyboardLayout(thread))) != 0x0804)
        return {};
    // Never try to open a disabled IME. Also avoid standard password edits.
    if (GetWindowLongPtrW(focus, GWL_STYLE) & ES_PASSWORD) {
        wchar_t cls[64]{};
        if (!GetClassNameW(focus, cls, ARRAYSIZE(cls)) ||
            !_wcsicmp(cls, L"Edit") || !_wcsnicmp(cls, L"RichEdit", 8))
            return {};
    }
    HWND ime = ImmGetDefaultIMEWnd(focus);
    return ime ? Target{focus, ime, thread} : Target{};
}

bool Control(HWND ime, WPARAM command, LPARAM value, DWORD_PTR& result) {
    return SendMessageTimeoutW(ime, WM_IME_CONTROL, command, value,
        SMTO_ABORTIFHUNG | SMTO_BLOCK | SMTO_ERRORONEXIT, kTimeoutMs, &result) != 0;
}

Target lastTarget{};
unsigned failedWrites;

void Reconcile(bool manual) {
    auto target = CurrentTarget();
    if (manual || target != lastTarget) {
        lastTarget = target;
        failedWrites = 0;
    }
    if (!target.ime) return;

    DWORD_PTR open = 0, mode = 0;
    if (!Control(target.ime, kIsOpen, 0, open) || open != 1 ||
        !Control(target.ime, kReadMode, 0, mode) || mode > 0xffff ||
        target != CurrentTarget()) return;

    const int actual = (mode & IME_CMODE_NATIVE) != 0;
    if (desired < 0) desired = actual;
    if (manual) {
        // Never learn a mode that Windows restored during a focus change.
        desired = 1 - desired;
        if (!Wh_SetIntValue(kStorage, desired))
            Wh_Log(L"Cannot persist preference, using session memory");
        Wh_Log(L"Selected native mode = %d", desired);
    }
    if (actual == desired) {
        failedWrites = 0;
        return;
    }
    // Still allow readback after the cap, in case an earlier write was delayed.
    // Persisting the preference can take time. Recheck focus before writing.
    if (failedWrites >= 3 || target != CurrentTarget()) return;
    // Microsoft Pinyin normalizes 0x0400 back to 0x0401 asynchronously.
    // Clear the Chinese punctuation bit when requesting English, keeping width.
    DWORD_PTR ignored = 0;
    auto next = static_cast<LPARAM>(desired ? (mode | IME_CMODE_NATIVE) :
        (mode & ~(IME_CMODE_NATIVE | IME_CMODE_SYMBOL)));
    ++failedWrites;
    // An immediate GET may echo a transient value. Confirm on the next pass.
    Control(target.ime, kWriteMode, next, ignored);
}

void CALLBACK OnFocus(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    // Coalesce events. Never keep a window handle from a queued event.
    focusChanged = true;
}

DWORD WINAPI Run(void*) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    const bool useSpace = preferSpace &&
        RegisterHotKey(nullptr, kHotkey, MOD_CONTROL | MOD_NOREPEAT, VK_SPACE);
    if (!useSpace) {
        if (key < 'A' || key > 'Z') {
            Wh_Log(L"Expected a single letter A-Z for the alternative shortcut");
            startError = ERROR_INVALID_PARAMETER;
        } else if (!RegisterHotKey(nullptr, kHotkey,
                                   MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, key)) {
            startError = GetLastError();
            if (!startError) startError = ERROR_HOTKEY_ALREADY_REGISTERED;
        }
        if (startError) {
            SetEvent(readyEvent);
            return 0;
        }
    }
    auto listen = [](DWORD event) {
        return SetWinEventHook(event, event, nullptr, OnFocus, 0, 0, WINEVENT_OUTOFCONTEXT);
    };
    auto foreground = listen(EVENT_SYSTEM_FOREGROUND);
    auto focus = listen(EVENT_OBJECT_FOCUS);
    if (!foreground || !focus) startError = ERROR_INVALID_HOOK_HANDLE;
    SetEvent(readyEvent);
    if (!startError) Wh_Log(L"Using %s", useSpace ? L"Ctrl+Space" : L"Ctrl+Alt+letter");

    ULONGLONG due = 0;
    unsigned phase = 0;
    while (!startError && WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT) {
        ULONGLONG now = GetTickCount64();
        DWORD wait = due == MAXULONGLONG ? INFINITE :
                     due <= now ? 0 : static_cast<DWORD>(due - now);
        DWORD wake = MsgWaitForMultipleObjectsEx(1, &stopEvent, wait, QS_ALLINPUT,
                                                  MWMO_INPUTAVAILABLE);
        if (wake == WAIT_OBJECT_0 || wake == WAIT_FAILED) break;
        for (int n = 0; n < 64 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++n) {
            if (msg.message == WM_QUIT) {
                SetEvent(stopEvent);
                break;
            }
            if (msg.message == WM_HOTKEY && msg.wParam == kHotkey) {
                Reconcile(true);
                focusChanged = true;
            } else {
                DispatchMessageW(&msg);
            }
        }
        if (focusChanged) {
            focusChanged = false;
            phase = 0;
            due = 0;
        }
        if (GetTickCount64() >= due) {
            Reconcile(false);
            // A control may restore its own conversion mode after activation.
            now = GetTickCount64();
            if (phase == 0) { due = now + 70; phase = 1; }
            else if (phase == 1) { due = now + 160; phase = 2; }
            else due = watchdog ? now + kCheckMs : MAXULONGLONG;
        }
    }
    if (foreground) UnhookWinEvent(foreground);
    if (focus) UnhookWinEvent(focus);
    UnregisterHotKey(nullptr, kHotkey);
    return 0;
}

void Stop() {
    if (worker) {
        SetEvent(stopEvent);
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
        worker = nullptr;
    }
    if (readyEvent) CloseHandle(readyEvent);
    if (stopEvent) CloseHandle(stopEvent);
    readyEvent = stopEvent = nullptr;
}
} // namespace

BOOL Wh_ModInit() {
    DWORD shellPid = 0;
    HWND shell = GetShellWindow();
    if (shell && GetWindowThreadProcessId(shell, &shellPid) &&
        shellPid != GetCurrentProcessId()) return FALSE;
    PCWSTR letter = Wh_GetStringSetting(L"Key");
    key = letter && letter[0] && !letter[1] ? letter[0] : 0;
    Wh_FreeStringSetting(letter);
    if (key >= 'a' && key <= 'z') key -= 'a' - 'A';
    watchdog = Wh_GetIntSetting(L"Watchdog") != 0;
    preferSpace = Wh_GetIntSetting(L"CtrlSpace") != 0;
    desired = Wh_GetIntValue(kStorage, -1);
    if (desired != 0 && desired != 1) desired = -1;
    lastTarget = {};
    failedWrites = 0;
    focusChanged = false;
    startError = 0;
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (stopEvent && readyEvent)
        worker = CreateThread(nullptr, 0, Run, nullptr, 0, nullptr);
    if (!worker || WaitForSingleObject(readyEvent, 3000) != WAIT_OBJECT_0 || startError) {
        Stop();
        Wh_Log(L"Cannot register hotkey or start focus hooks (error %lu)", startError);
        return FALSE;
    }
    return TRUE;
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = TRUE;
    return TRUE;
}

void Wh_ModUninit() {
    Stop();
}

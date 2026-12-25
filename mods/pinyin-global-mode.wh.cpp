// ==WindhawkMod==
// @id              pinyin-global-mode
// @name            Pinyin Global Mode
// @name:zh-CN      微软拼音全局中英文模式
// @description     Switch Microsoft Pinyin between Chinese and English with a hotkey and keep your choice across apps.
// @description:zh-CN 用快捷键切换微软拼音的中英文模式，切换应用或输入框时自动恢复上次选择。
// @version         0.2.3
// @author          Barrypp-zzx
// @github          https://github.com/Barrypp-zzx
// @include         windhawk.exe
// @compilerOptions -limm32 -ladvapi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Pinyin Global Mode

Keep Microsoft Pinyin in the same mode across apps. For example, switch to
English in your editor and Pinyin will also use English in your browser.

1. Disable other IME mode locks, including Chinese IME fixed mode.
2. Select Microsoft Pinyin and click a regular text field.
3. Press **Ctrl+Space** to switch from the current mode to the other one.
   The mod saves your choice for your Windows account and restores it
   when you move to another window or field.

Until you use the hotkey, the mod follows the first mode it can read after
loading. Only the mod's hotkey saves a preference. Changes made with Shift
or the taskbar button may be undone at the next check.

## Which mod should I use?

Choose **Chinese IME fixed mode** or **IME Native Mode Lock** if you always
want Chinese. Those mods hook message dispatch in applications. Pinyin Global
Mode runs in a dedicated Windhawk process and follows your last hotkey choice
in either direction. It reserves a shortcut and can take a moment to correct
the mode after focus changes. Keep only one of these mods enabled.

## Hotkey conflicts

If you use Ctrl+Space for code completion, turn off **Use Ctrl+Space** to
use **Ctrl+Alt+M** instead. You can change the letter. The mod also tries
this shortcut if it can't register Ctrl+Space. If neither is available,
choose a free shortcut and save the settings to try again.

The active shortcut is reserved system-wide, even on the ENG keyboard.
It doesn't switch keyboard layouts.

## Compatibility

- Intended for PCs where Microsoft Pinyin is the only Simplified Chinese
  IME. The mod checks the language ID (0x0804), so it can affect other
  IMEs with that ID. The hotkey remembers the Chinese punctuation setting
  when leaving Chinese and requests it again when switching back.
- The mod skips standard password fields.
  Elevated apps, custom controls and fields with the IME disabled may
  not respond. If you type immediately after switching windows, the first
  character may use the previous mode.

---

# 微软拼音全局中英文模式

让微软拼音在不同应用中保持同一种模式。例如，在编辑器里切到英文后，
再切到浏览器，微软拼音也会恢复为英文。

1. 停用 Chinese IME fixed mode 等会锁定输入法模式的工具。
2. 选择微软拼音，点击普通文本框。
3. 按 **Ctrl+空格** 切换当前的中英文模式。模组按 Windows 账户保存选择，切换窗口或输入框时自动恢复。

在首次使用模组快捷键之前，模组会沿用本次加载后读到的第一个模式。
只有模组快捷键会保存偏好。用 Shift 或任务栏按钮临时切换后，下次检查时可能恢复原来的模式。

## 该选哪个模组？

如果希望始终使用中文，可以选择 Chinese IME fixed mode 或 IME Native Mode Lock。
这两款模组会在应用内拦截消息。本模组在独立的 Windhawk 进程中运行，既能记住中文也能记住英文。
它会占用一个全局快捷键，切换焦点后恢复模式也可能稍有延迟。请只启用其中一款。

## 快捷键冲突

如果需要用 Ctrl+空格 触发代码补全，请关闭“使用 Ctrl+空格”，改用 **Ctrl+Alt+M**。
备用字母可以修改。注册 Ctrl+空格 失败时，模组也会尝试使用备用快捷键。
若没有可用的快捷键，请换一个未被占用的组合键并保存设置，模组会自动重试。

生效的快捷键会在全系统占用，即使选中 ENG 键盘也一样。按下它不会切换键盘布局。

## 兼容性

- 适合仅安装微软拼音这一种简体中文输入法的电脑。模组按语言 ID（0x0804）识别输入法，
  其他使用相同 ID 的输入法也可能受影响。用快捷键从中文切到英文时会记下中文标点设置，切回时尝试恢复。
- 模组跳过标准密码框。以管理员身份运行的应用、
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
#include <sddl.h>
#include <shellapi.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>

namespace {
// IMM IME window control commands. Not all desktop SDKs declare these.
constexpr WPARAM kReadMode = 1, kWriteMode = 2, kIsOpen = 5;
constexpr int kHotkey = 1;
constexpr DWORD kCheckMs = 750;
constexpr DWORD kTimeoutMs = 45;
enum { kStop, kReload, kEventCount };
HANDLE events[kEventCount], worker;
// Accessed only by the worker and its out-of-context callbacks.
bool focusChanged;
int desired = -1;
int punctuation = -1;  // Unknown until the user leaves Chinese via the hotkey.
wchar_t storage[256];

bool GetStorageName() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return false;
    alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size;
    BOOL ok = GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size);
    CloseHandle(token);
    if (!ok) return false;

    LPWSTR sid;
    if (!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer)->User.Sid,
                               &sid)) return false;
    int length = swprintf_s(storage, L"PinyinMode.%ls", sid);
    LocalFree(sid);
    return length > 0;
}

void LoadPreference() {
    desired = punctuation = -1;
    if (!GetStorageName()) {
        storage[0] = 0;
        Wh_Log(L"Cannot identify user, keeping mode in memory only");
        return;
    }
    // Bit 0 is the mode. The high bits encode unknown/off/on as 0/1/2.
    int value = Wh_GetIntValue(storage, -1);
    if (value >= 0 && value <= 5) {
        desired = value & 1;
        punctuation = (value >> 1) - 1;
    }
}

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
        // Shift or an app may have changed the field since our last check.
        if (actual) punctuation = (mode & IME_CMODE_SYMBOL) != 0;
        desired = 1 - actual;
        int value = desired | ((punctuation + 1) << 1);
        if (storage[0] && !Wh_SetIntValue(storage, value))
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
    auto next = mode;
    if (desired) {
        next |= IME_CMODE_NATIVE;
        if (punctuation == 1) next |= IME_CMODE_SYMBOL;
        if (punctuation == 0) next &= ~IME_CMODE_SYMBOL;
    } else {
        next &= ~(IME_CMODE_NATIVE | IME_CMODE_SYMBOL);
    }
    ++failedWrites;
    // An immediate GET may echo a transient value. Confirm on the next pass.
    Control(target.ime, kWriteMode, static_cast<LPARAM>(next), ignored);
}

void CALLBACK OnFocus(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    // Coalesce events. Never keep a window handle from a queued event.
    focusChanged = true;
}

bool RegisterShortcut() {
    if (Wh_GetIntSetting(L"CtrlSpace") &&
        RegisterHotKey(nullptr, kHotkey, MOD_CONTROL | MOD_NOREPEAT, VK_SPACE)) {
        Wh_Log(L"Using Ctrl+Space");
        return true;
    }

    WindhawkUtils::StringSetting letter(Wh_GetStringSetting(L"Key"));
    UINT key = letter[0] && !letter[1] ? letter[0] : 0;
    if (key >= 'a' && key <= 'z') key -= 'a' - 'A';
    if (key < 'A' || key > 'Z') {
        Wh_Log(L"Expected a single letter A-Z for the alternative shortcut");
        return false;
    }
    if (!RegisterHotKey(nullptr, kHotkey,
                        MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, key)) {
        Wh_Log(L"Alternative shortcut unavailable (error %lu)", GetLastError());
        return false;
    }
    Wh_Log(L"Using Ctrl+Alt+%c", key);
    return true;
}

void Monitor(bool watchdog) {
    MSG msg{};
    focusChanged = false;
    lastTarget = {};
    failedWrites = 0;
    ULONGLONG due = 0;
    unsigned phase = 0;
    for (;;) {
        ULONGLONG now = GetTickCount64();
        DWORD wait = due == MAXULONGLONG ? INFINITE :
                     due <= now ? 0 : static_cast<DWORD>(due - now);
        DWORD wake = MsgWaitForMultipleObjectsEx(kEventCount, events, wait,
                                                  QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wake == WAIT_FAILED) {
            Wh_Log(L"Message wait failed (error %lu)", GetLastError());
            return;
        }
        if (wake != WAIT_TIMEOUT && wake != WAIT_OBJECT_0 + kEventCount) return;
        for (int n = 0; n < 64 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++n) {
            if (msg.message == WM_QUIT) return;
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
            if (phase == 0) {
                due = now + 70;
                phase = 1;
            } else if (phase == 1) {
                due = now + 160;
                phase = 2;
            } else {
                due = watchdog ? now + kCheckMs : MAXULONGLONG;
            }
        }
    }
}

DWORD WINAPI Run(void*) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    LoadPreference();
    auto listen = [](DWORD event) {
        return SetWinEventHook(event, event, nullptr, OnFocus, 0, 0,
                               WINEVENT_OUTOFCONTEXT);
    };
    do {
        ResetEvent(events[kReload]);
        if (RegisterShortcut()) {
            auto foreground = listen(EVENT_SYSTEM_FOREGROUND);
            auto focus = listen(EVENT_OBJECT_FOCUS);
            if (foreground && focus) {
                Monitor(Wh_GetIntSetting(L"Watchdog") != 0);
            } else {
                Wh_Log(L"Cannot register focus hooks");
            }
            if (foreground) UnhookWinEvent(foreground);
            if (focus) UnhookWinEvent(focus);
            UnregisterHotKey(nullptr, kHotkey);
            // Discard messages from the old binding before registering again.
            while (PeekMessageW(&msg, nullptr, WM_HOTKEY, WM_HOTKEY, PM_REMOVE)) {}
        }
        // Both events are manual-reset. A failed registration leaves this
        // thread alive and idle until the user changes settings or unloads.
    } while (WaitForMultipleObjects(kEventCount, events, FALSE, INFINITE) ==
             WAIT_OBJECT_0 + kReload);
    return 0;
}

void CloseEvents() {
    for (auto& event : events) {
        if (event) CloseHandle(event);
        event = nullptr;
    }
}
}  // namespace

BOOL WhTool_ModInit() {
    for (auto& event : events) {
        event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!event) {
            CloseEvents();
            return FALSE;
        }
    }
    worker = CreateThread(nullptr, 0, Run, nullptr, 0, nullptr);
    if (!worker) {
        CloseEvents();
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    SetEvent(events[kReload]);
}

void WhTool_ModUninit() {
    if (worker) {
        SetEvent(events[kStop]);
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
        worker = nullptr;
    }
    CloseEvents();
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

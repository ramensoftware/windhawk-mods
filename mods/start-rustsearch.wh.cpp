// ==WindhawkMod==
// @id              start-rustsearch
// @name            Start Menu search with WinRust
// @name:pt-BR      Pesquisa do Menu Iniciar com WinRust
// @description     Type in the Start menu to search with WinRust's rust-search instead of Windows Search
// @description:pt-BR  Digite no Menu Iniciar para pesquisar com o rust-search do WinRust em vez da Pesquisa do Windows
// @version         1.0
// @author          EuMicaGames
// @github          https://github.com/EuMicaGames
// @include         windhawk.exe
// @license         GPL-3.0
// @compilerOptions -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# start-rustsearch

Open the Start menu and just start typing. The Start menu closes, the
[WinRust](https://github.com/HuhDept/WinRust) search window (rust-search)
opens, and what you typed is already there.

Use it to keep your Start menu, tiles and layout as they are, while searching
files and apps with rust-search. The mod doesn't inject anything into the
Start menu.

![start-rustsearch](https://i.imgur.com/IPepui1.gif)

## Requirements

- `rust-search` (part of WinRust) installed and running. If it isn't running,
  your keys go to Windows as usual.
- Works with the Windows 10 style Start menu from ExplorerPatcher. No
  separate switch is needed to choose the Start menu style.

## How to use

1. Open the Start menu.
2. Type. Press Esc before the search appears to cancel.

## Settings

- **Timing**: how long to wait for the Start menu to close. Increase the delay
  if the menu stays in front of the search window.
- **Keys that open the search**: any character, or only letters and numbers.
- **Send typed text**: turn off to open the search without the typed text.
- **Windows search panel**: also act when the Windows search panel has focus.
- **Pause with Scroll Lock**: useful while renaming tile groups.
- **Win+S**: turn on only if Win+S doesn't already open `rust-search`.

## Limitations

- Renaming a tile group counts as typing. Use the Scroll Lock option.
- If `rust-search` runs as administrator, the mod can't open it.
- Input method editors (Chinese, Japanese, Korean) aren't applied to the text
  typed before the search window appears.

## Credits

Based on the idea of "Everything & Power Tools in the Start Menu" by bardelyne.

## Português

### Requisitos

- `rust-search` (parte do WinRust) instalado e em execução. Se não estiver
  rodando, as teclas vão para o Windows normalmente.
- Funciona com o menu Iniciar no estilo Windows 10 do ExplorerPatcher. Não é
  necessário ativar nenhuma opção separada para escolher o estilo do menu.

### Como usar

1. Abra o menu Iniciar.
2. Digite. Pressione Esc antes que a busca apareça para cancelar.

### Configurações

- **Tempo de resposta**: quanto tempo aguardar o menu Iniciar fechar. Aumente o
  atraso caso o menu permaneça na frente da janela de busca.
- **Teclas que abrem a busca**: qualquer caractere ou apenas letras e números.
- **Enviar texto digitado**: desative para abrir a busca sem o texto digitado.
- **Painel de pesquisa do Windows**: também atua quando o painel está em foco.
- **Pausar com Scroll Lock**: útil ao renomear grupos de blocos (tiles).
- **Win+S**: ative apenas se o atalho Win+S ainda não abrir o `rust-search`.

### Limitações

- Renomear um grupo de blocos conta como digitação. Use a opção de Scroll Lock.
- Se o `rust-search` estiver rodando como administrador, o mod não consegue
  abri-lo.
- Editores de método de entrada (chinês, japonês, coreano) não se aplicam ao
  texto digitado antes de a janela de busca aparecer.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- timing:
  - closeDelayMs: 60
    $name: Delay after the Start menu closes (ms)
    $name:pt-BR: Espera depois que o Menu Iniciar fecha (ms)
    $description: From 0 to 500
    $description:pt-BR: De 0 a 500
  - closeTimeoutMs: 600
    $name: Longest wait for the Start menu to close (ms)
    $name:pt-BR: Espera máxima para o Menu Iniciar fechar (ms)
    $description: From 200 to 3000
    $description:pt-BR: De 200 a 3000
  $name: Timing
  $name:pt-BR: Tempo de resposta
- triggerKeys: any
  $name: Keys that open the search
  $name:pt-BR: Teclas que abrem a pesquisa
  $options:
  - any: Any character
  - alphanumeric: Only letters and numbers
  $options:pt-BR:
  - any: Qualquer caractere
  - alphanumeric: Somente letras e números
- forwardTyping: true
  $name: Send typed text to the search
  $name:pt-BR: Enviar o texto digitado para a pesquisa
- includeWindowsSearch: true
  $name: Also act in the Windows search panel
  $name:pt-BR: Agir também no painel de pesquisa do Windows
- pauseWithScrollLock: false
  $name: Pause while Scroll Lock is on
  $name:pt-BR: Pausar com o Scroll Lock ligado
- interceptWinS: false
  $name: Open the search with Win+S
  $name:pt-BR: Abrir a pesquisa com Win+S
  $description: Only needed if Win+S doesn't already open rust-search
  $description:pt-BR: Necessário somente se o Win+S não abrir o rust-search
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <atomic>
#include <string>

// rust-search (rs-launcher) creates a window with this class and opens the
// search on WM_HOTKEY id 1. The WinRust topbar opens it the same way.
constexpr wchar_t kLauncherClass[] = L"rs_launcher";
constexpr WPARAM kSearchHotkeyId = 1;
constexpr ULONGLONG kOpeningTimeoutMs = 1500;

static std::atomic<int> g_closeDelayMs{60};
static std::atomic<int> g_closeTimeoutMs{600};
static std::atomic<bool> g_onlyAlphanumeric{false};
static std::atomic<bool> g_forwardTyping{true};
static std::atomic<bool> g_includeWindowsSearch{true};
static std::atomic<bool> g_pauseWithScrollLock{false};
static std::atomic<bool> g_interceptWinS{false};
static HANDLE g_thread;
static HANDLE g_readyEvent;
static DWORD g_threadId;
static bool g_hookInstalled;

// Used only by the hook thread.
static ULONGLONG g_openingUntil;
static bool g_swallowed[256];

// While the Start menu closes, typed text is kept here.
constexpr ULONG_PTR kOwnInput = 0x52535354;  // marks the keys sent by the mod
constexpr UINT kPollMs = 15;
static UINT_PTR g_closeTimer;
static ULONGLONG g_closeStarted;
static ULONGLONG g_closedAt;
static std::wstring g_pending;
static bool g_pendingEnter;
static wchar_t g_deadKey;  // accent waiting for the next letter

static bool IsKeyDown(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

static bool IsStartMenu(HWND hwnd) {
    wchar_t cls[64] = {};
    if (!hwnd || !GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) ||
        wcscmp(cls, L"Windows.UI.Core.CoreWindow") != 0) {
        return false;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return false;
    }

    wchar_t path[MAX_PATH] = {};
    DWORD size = ARRAYSIZE(path);
    bool match = false;
    if (QueryFullProcessImageNameW(process, 0, path, &size)) {
        const wchar_t* name = wcsrchr(path, L'\\');
        name = name ? name + 1 : path;
        match = _wcsicmp(name, L"StartMenuExperienceHost.exe") == 0 ||
                (g_includeWindowsSearch &&
                 (_wcsicmp(name, L"SearchHost.exe") == 0 ||
                  _wcsicmp(name, L"SearchApp.exe") == 0));
    }
    CloseHandle(process);
    return match;
}

static bool OpenSearch(HWND launcher) {
    // WM_HOTKEY toggles the card: if it's already open, this post closes it.
    const bool opens = !IsWindowVisible(launcher);
    DWORD pid = 0;
    GetWindowThreadProcessId(launcher, &pid);
    AllowSetForegroundWindow(pid);
    if (!PostMessageW(launcher, WM_HOTKEY, kSearchHotkeyId, 0)) {
        // Error 5: rust-search runs as administrator and this process doesn't.
        Wh_Log(L"Couldn't open rust-search: %lu", GetLastError());
        return false;
    }
    g_openingUntil = opens ? GetTickCount64() + kOpeningTimeoutMs : 0;
    return true;
}

static void SendToSearch(HWND launcher, const wchar_t* text, int count) {
    if (!g_forwardTyping) {
        return;
    }
    for (int i = 0; i < count; i++) {
        PostMessageW(launcher, WM_CHAR, text[i], 0);
    }
}

static void CancelPending() {
    if (g_closeTimer) {
        KillTimer(nullptr, g_closeTimer);
        g_closeTimer = 0;
    }
    g_pending.clear();
    g_pendingEnter = false;
}

// Opens rust-search only after the Start menu is out of the way. Earlier, the
// menu would stay on top, or take the focus back from the search as it closes.
static void CALLBACK CloseTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    const ULONGLONG now = GetTickCount64();
    if (IsStartMenu(GetForegroundWindow())) {
        g_closedAt = 0;
        if (now - g_closeStarted < static_cast<ULONGLONG>(g_closeTimeoutMs)) {
            return;
        }
    } else if (!g_closedAt) {
        g_closedAt = now;
        return;
    } else if (now - g_closedAt < static_cast<ULONGLONG>(g_closeDelayMs)) {
        return;
    }

    HWND launcher = FindWindowW(kLauncherClass, nullptr);
    bool ready = false;
    if (launcher && IsWindowVisible(launcher)) {
        if (GetForegroundWindow() == launcher) {
            // Already open and focused: just send the text.
            ready = true;
        } else if (now - g_closeStarted <
                   g_closeTimeoutMs + kOpeningTimeoutMs) {
            // The card is still on screen and about to close. Posting now could
            // close it, so wait until it's hidden.
            return;
        }
    } else if (launcher) {
        ready = OpenSearch(launcher);
    }
    if (ready) {
        SendToSearch(launcher, g_pending.c_str(),
                     static_cast<int>(g_pending.size()));
        if (g_pendingEnter) {
            PostMessageW(launcher, WM_KEYDOWN, VK_RETURN, 1);
        }
    }
    CancelPending();
}

// Sends a key press marked as ours, so the hook ignores it.
static void TapKey(WORD vk) {
    INPUT inputs[2] = {};
    for (INPUT& input : inputs) {
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = vk;
        input.ki.dwExtraInfo = kOwnInput;
    }
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

static bool CloseStartThenOpen() {
    g_closeTimer = SetTimer(nullptr, 0, kPollMs, CloseTimerProc);
    if (!g_closeTimer) {
        return false;
    }
    g_closeStarted = GetTickCount64();
    g_closedAt = 0;

    g_deadKey = 0;
    TapKey(VK_ESCAPE);
    return true;
}

// Translates a key to text without changing the Windows keyboard state.
// Returns -1 for a dead key (accent) and 0 when there is no text.
static int TranslateKey(const KBDLLHOOKSTRUCT& key, wchar_t (&text)[8]) {
    if (key.vkCode == VK_PACKET) {
        text[0] = static_cast<wchar_t>(key.scanCode);
        return 1;
    }

    BYTE state[256] = {};
    const int modifiers[] = {VK_SHIFT, VK_LSHIFT, VK_RSHIFT, VK_CONTROL,
                             VK_LCONTROL, VK_RCONTROL, VK_MENU, VK_RMENU};
    for (int vk : modifiers) {
        if (IsKeyDown(vk)) {
            state[vk] = 0x80;
        }
    }
    GetKeyState(0);  // refreshes the Caps Lock state on this thread
    state[VK_CAPITAL] = GetKeyState(VK_CAPITAL) & 1;

    HKL layout = GetKeyboardLayout(
        GetWindowThreadProcessId(GetForegroundWindow(), nullptr));
    // Flag 4: don't touch the dead key state (Windows 10 1607 or newer).
    int count = ToUnicodeEx(key.vkCode, key.scanCode, state, text,
                            ARRAYSIZE(text), 4, layout);
    if (count > 0 && (text[0] < 0x20 || text[0] == 0x7f)) {
        return 0;
    }
    return count;
}

// ToUnicodeEx with flag 4 never combines a dead key with the next letter, so
// it's done here. Returns the new number of characters in text.
static int ComposeDeadKey(wchar_t (&text)[8], int count) {
    if (count < 0) {
        g_deadKey = text[0];
        return count;
    }
    if (count == 0 || !g_deadKey) {
        return count;
    }

    const wchar_t dead = g_deadKey;
    g_deadKey = 0;
    if (text[0] == L' ') {
        text[0] = dead;
        return 1;
    }

    wchar_t mark = 0;
    switch (dead) {
        case L'`':
            mark = 0x0300;
            break;
        case 0x00B4:  // acute accent
        case L'\'':
            mark = 0x0301;
            break;
        case L'^':
            mark = 0x0302;
            break;
        case L'~':
            mark = 0x0303;
            break;
        case 0x00A8:  // diaeresis
        case L'"':
            mark = 0x0308;
            break;
    }

    const wchar_t letter = text[0];
    const wchar_t pair[] = {letter, mark};
    wchar_t composed[4] = {};
    if (mark && FoldStringW(MAP_PRECOMPOSED, pair, 2, composed, 4) == 1) {
        text[0] = composed[0];
        return 1;
    }

    text[0] = dead;
    text[1] = letter;
    return 2;
}

// Returns true when the key must be blocked.
static bool HandleKeyDown(const KBDLLHOOKSTRUCT& key) {
    const DWORD vk = key.vkCode;
    const bool win = IsKeyDown(VK_LWIN) || IsKeyDown(VK_RWIN);
    const bool altGr = IsKeyDown(VK_RMENU);
    const bool shortcut =
        win || ((IsKeyDown(VK_CONTROL) || IsKeyDown(VK_MENU)) && !altGr);

    HWND foreground = GetForegroundWindow();
    HWND launcher = FindWindowW(kLauncherClass, nullptr);
    if (!launcher) {
        g_openingUntil = 0;
        return false;
    }

    if (g_closeTimer) {
        if (vk == VK_ESCAPE) {
            CancelPending();
            return true;
        }
        if (shortcut) {
            return false;
        }
        if (vk == VK_BACK) {
            if (!g_pending.empty()) {
                g_pending.pop_back();
            }
            return true;
        }
        if (vk == VK_RETURN) {
            g_pendingEnter = true;
            return true;
        }
        wchar_t text[8] = {};
        int count = ComposeDeadKey(text, TranslateKey(key, text));
        if (count > 0) {
            g_pending.append(text, count);
        }
        return count != 0;
    }

    // Between the request to open and rust-search getting the focus, forward
    // what is typed so that no letter is lost.
    if (g_openingUntil) {
        if (foreground == launcher || GetTickCount64() > g_openingUntil ||
            vk == VK_ESCAPE) {
            g_openingUntil = 0;
        } else if (shortcut) {
            return false;
        } else if (vk == VK_BACK || vk == VK_RETURN) {
            PostMessageW(launcher, WM_KEYDOWN, vk, 1);
            return true;
        } else {
            wchar_t text[8] = {};
            int count = ComposeDeadKey(text, TranslateKey(key, text));
            SendToSearch(launcher, text, count);
            return count != 0;
        }
    }

    if (g_interceptWinS && vk == 'S' && win && !IsKeyDown(VK_CONTROL) &&
        !IsKeyDown(VK_MENU) && !IsKeyDown(VK_SHIFT)) {
        if (!OpenSearch(launcher)) {
            return false;
        }
        // An unassigned key keeps releasing Win from opening the Start menu.
        TapKey(0xE8);
        return true;
    }

    if (shortcut || !IsStartMenu(foreground)) {
        return false;
    }
    if (g_pauseWithScrollLock) {
        GetKeyState(0);
        if (GetKeyState(VK_SCROLL) & 1) {
            return false;
        }
    }

    wchar_t text[8] = {};
    int count = TranslateKey(key, text);
    // A space alone doesn't start a search (it activates the selected tile).
    if (count == 0 || (count > 0 && text[0] == L' ')) {
        return false;
    }
    if (g_onlyAlphanumeric && (count < 0 || !IsCharAlphaNumericW(text[0]))) {
        return false;
    }
    if (!CloseStartThenOpen()) {
        return false;
    }
    if (count > 0) {
        g_pending.assign(text, count);
    } else {
        g_deadKey = text[0];
    }
    return true;
}

static LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const auto& key = *reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        if (key.vkCode < 256 && key.dwExtraInfo != kOwnInput) {
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                if (HandleKeyDown(key)) {
                    g_swallowed[key.vkCode] = true;
                    return 1;
                }
                g_swallowed[key.vkCode] = false;
            } else if (g_swallowed[key.vkCode]) {
                g_swallowed[key.vkCode] = false;
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

static DWORD WINAPI HookThread(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(KeyboardProc), &module);
    HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, module, 0);
    if (!hook) {
        Wh_Log(L"Couldn't install the keyboard hook: %lu", GetLastError());
    }
    g_hookInstalled = hook != nullptr;
    SetEvent(g_readyEvent);
    if (!hook) {
        return 0;
    }

    // A low-level hook only works with a message loop.
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        DispatchMessageW(&msg);
    }
    CancelPending();
    UnhookWindowsHookEx(hook);
    return 0;
}

static int ReadInt(PCWSTR name, int minimum, int maximum) {
    int value = Wh_GetIntSetting(name);
    if (value < minimum) {
        return minimum;
    }
    return value > maximum ? maximum : value;
}

static void LoadSettings() {
    g_closeDelayMs = ReadInt(L"timing.closeDelayMs", 0, 500);
    g_closeTimeoutMs = ReadInt(L"timing.closeTimeoutMs", 200, 3000);

    auto keys = WindhawkUtils::StringSetting::make(L"triggerKeys");
    g_onlyAlphanumeric = wcscmp(keys, L"alphanumeric") == 0;

    g_forwardTyping = Wh_GetIntSetting(L"forwardTyping") != 0;
    g_includeWindowsSearch = Wh_GetIntSetting(L"includeWindowsSearch") != 0;
    g_pauseWithScrollLock = Wh_GetIntSetting(L"pauseWithScrollLock") != 0;
    g_interceptWinS = Wh_GetIntSetting(L"interceptWinS") != 0;
}

BOOL WhTool_ModInit() {
    LoadSettings();
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) {
        return FALSE;
    }
    g_thread = CreateThread(nullptr, 0, HookThread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        CloseHandle(g_readyEvent);
        return FALSE;
    }
    WaitForSingleObject(g_readyEvent, INFINITE);
    CloseHandle(g_readyEvent);
    if (!g_hookInstalled) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() {
    PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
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

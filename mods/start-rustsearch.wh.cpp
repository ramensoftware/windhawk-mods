// ==WindhawkMod==
// @id              start-rustsearch
// @name            Start Menu search with WinRust (start-rustsearch)
// @name:pt-BR      Pesquisa do Menu Iniciar com WinRust (start-rustsearch)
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

- `rust-search`  (part of WinRust) installed and running. If it isn't running,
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
- An accent (dead key) as the first key opens the search but isn't applied.
- If `rust-search`  runs as administrator, the mod can't open it.

## Português

## Requisitos

- `rust-search` (parte do WinRust) instalado e em execução. Se não estiver rodando,
  as teclas vão para o Windows normalmente.
- Funciona com o menu Iniciar no estilo Windows 10 do ExplorerPatcher. Não é
  necessário ativar nenhuma opção separada para escolher o estilo do menu Iniciar.

## Como usar

1. Abra o menu Iniciar.
2. Digite. Pressione Esc antes que a busca apareça para cancelar.

## Configurações

- **Tempo de espera (Timing)**: quanto tempo aguardar para o menu Iniciar fechar. Aumente o atraso
  caso o menu permaneça na frente da janela de busca.
- **Teclas que abrem a busca**: qualquer caractere ou apenas letras e números.
- **Enviar texto digitado**: desative para abrir a busca sem o texto digitado.
- **Painel de pesquisa do Windows**: também atua quando o painel de pesquisa do Windows está em foco.
- **Pausar com Scroll Lock**: útil ao renomear grupos de blocos (tiles).
- **Win+S**: ative apenas se o atalho Win+S ainda não abrir o `rust-search`.

## Limitações

- Renomear um grupo de blocos conta como digitação. Use a opção de Scroll Lock.
- Um acento (tecla morta) como primeira tecla abre a busca, mas não é aplicado.
- Se o `rust-search` estiver rodando como administrador, o mod não consegue abri-lo.

## Credits

Based on the idea of "Everything & Power Tools in the Start Menu" by bardelyne.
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

#include <windows.h>
#include <atomic>
#include <string>

// O rs-launcher (rust-search) cria uma janela com esta classe e abre a
// pesquisa ao receber WM_HOTKEY com id 1. A barra do WinRust usa o mesmo caminho.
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

// Usados somente pela thread do hook.
static ULONGLONG g_openingUntil;
static bool g_swallowed[256];

// Enquanto o Menu Iniciar fecha, o que for digitado fica guardado aqui.
constexpr ULONG_PTR kOwnInput = 0x52535354;  // marca o Esc enviado pelo mod
constexpr UINT kPollMs = 15;
static UINT_PTR g_closeTimer;
static ULONGLONG g_closeStarted;
static ULONGLONG g_closedAt;
[[clang::no_destroy]] static std::wstring g_pending;
static bool g_pendingEnter;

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
    DWORD pid = 0;
    GetWindowThreadProcessId(launcher, &pid);
    AllowSetForegroundWindow(pid);
    if (!PostMessageW(launcher, WM_HOTKEY, kSearchHotkeyId, 0)) {
        // Erro 5: o rust-search está como administrador e o Explorer não.
        Wh_Log(L"Não foi possível abrir o rust-search: %lu", GetLastError());
        return false;
    }
    g_openingUntil = GetTickCount64() + kOpeningTimeoutMs;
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

// Abre o rust-search somente depois que o Menu Iniciar sair da frente. Se fosse
// antes, o menu continuaria por cima ou tiraria o foco da pesquisa ao fechar.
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
    if (launcher && OpenSearch(launcher)) {
        SendToSearch(launcher, g_pending.c_str(),
                     static_cast<int>(g_pending.size()));
        if (g_pendingEnter) {
            PostMessageW(launcher, WM_KEYDOWN, VK_RETURN, 1);
        }
    }
    CancelPending();
}

static bool CloseStartThenOpen() {
    g_closeTimer = SetTimer(nullptr, 0, kPollMs, CloseTimerProc);
    if (!g_closeTimer) {
        return false;
    }
    g_closeStarted = GetTickCount64();
    g_closedAt = 0;

    INPUT esc[2] = {};
    for (INPUT& input : esc) {
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = VK_ESCAPE;
        input.ki.dwExtraInfo = kOwnInput;
    }
    esc[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, esc, sizeof(INPUT));
    return true;
}

// Converte a tecla em texto sem alterar o estado do teclado do Windows.
// Retorna -1 para tecla morta (acento) e 0 quando não gera texto.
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
    GetKeyState(0);  // atualiza o estado do Caps Lock nesta thread
    state[VK_CAPITAL] = GetKeyState(VK_CAPITAL) & 1;

    HKL layout = GetKeyboardLayout(
        GetWindowThreadProcessId(GetForegroundWindow(), nullptr));
    // Flag 4: não mexe no estado de teclas mortas (Windows 10 1607 ou mais novo).
    int count = ToUnicodeEx(key.vkCode, key.scanCode, state, text,
                            ARRAYSIZE(text), 4, layout);
    if (count > 0 && (text[0] < 0x20 || text[0] == 0x7f)) {
        return 0;
    }
    return count;
}

// Retorna true quando a tecla deve ser bloqueada.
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
        int count = TranslateKey(key, text);
        if (count > 0) {
            g_pending.append(text, count);
        }
        return count != 0;
    }

    // Entre o pedido de abrir e o rust-search ganhar o foco, repassa o que for
    // digitado para nenhuma letra se perder.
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
            int count = TranslateKey(key, text);
            SendToSearch(launcher, text, count);
            return count != 0;
        }
    }

    if (g_interceptWinS && vk == 'S' && win && !IsKeyDown(VK_CONTROL) &&
        !IsKeyDown(VK_MENU) && !IsKeyDown(VK_SHIFT)) {
        if (!OpenSearch(launcher)) {
            return false;
        }
        // Uma tecla sem função evita que soltar o Win abra o Menu Iniciar.
        keybd_event(0xE8, 0, 0, 0);
        keybd_event(0xE8, 0, KEYEVENTF_KEYUP, 0);
        return true;
    }

    if (shortcut || vk == 0xE8 || !IsStartMenu(foreground)) {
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
    // Espaço sozinho não inicia uma pesquisa (ele aciona o tile selecionado).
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
        Wh_Log(L"Falha ao instalar o hook: %lu", GetLastError());
    }
    SetEvent(g_readyEvent);
    if (!hook) {
        return 0;
    }

    // Um hook de baixo nível só funciona com um loop de mensagens.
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

    PCWSTR keys = Wh_GetStringSetting(L"triggerKeys");
    g_onlyAlphanumeric = wcscmp(keys, L"alphanumeric") == 0;
    Wh_FreeStringSetting(keys);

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

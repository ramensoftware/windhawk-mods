
// ==WindhawkMod==
// @id              windows-virtual-ram-booster-70
// @name            Windows Virtual RAM Booster 7.0 - Ultimate Performance
// @description     Pannello RAM, memoria virtuale e ottimizzazione Windows 10
// @version         7.0
// @author          ChatGPT
// @include         explorer.exe
// @compilerOptions -std=c++17 -ladvapi32
// ==/WindhawkMod==

#include <windows.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <vector>
#include <cwchar>

#define ID_OPTIMIZE 1001
#define ID_REFRESH  1002
#define ID_HIDE     1003

#define WM_EXIT_MOD (WM_APP + 10)

static HWND g_window = nullptr;
static HWND g_ram = nullptr;
static HWND g_pagefile = nullptr;
static HWND g_status = nullptr;

static HANDLE g_thread = nullptr;
static HANDLE g_readyEvent = nullptr;

static const wchar_t CLASS_NAME[] =
    L"WindowsVirtualRamBooster70Window";

// --------------------------------------------------
// Lettura configurazione memoria virtuale
// --------------------------------------------------

std::wstring GetPagefileInfo() {
    HKEY key = nullptr;

    LONG result = RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Memory Management",
        0,
        KEY_QUERY_VALUE,
        &key
    );

    if (result != ERROR_SUCCESS) {
        return L"Impossibile leggere il registro.";
    }

    DWORD automatic = 0;
    DWORD automaticSize = sizeof(automatic);

    LONG automaticResult = RegQueryValueExW(
        key,
        L"AutomaticManagedPagefile",
        nullptr,
        nullptr,
        reinterpret_cast<BYTE*>(&automatic),
        &automaticSize
    );

    DWORD type = 0;
    DWORD bufferSize = 8192;

    std::vector<wchar_t> buffer(
        bufferSize / sizeof(wchar_t) + 2,
        L'\0'
    );

    result = RegQueryValueExW(
        key,
        L"PagingFiles",
        nullptr,
        &type,
        reinterpret_cast<BYTE*>(buffer.data()),
        &bufferSize
    );

    RegCloseKey(key);

    std::wstringstream output;

    if (automaticResult == ERROR_SUCCESS) {
        output << L"Gestione automatica: "
               << (automatic ? L"ATTIVA" : L"DISATTIVATA")
               << L"\n";
    }

    if (result != ERROR_SUCCESS || buffer[0] == L'\0') {
        output << L"Percorso pagefile non disponibile.";
        return output.str();
    }

    output << L"Configurazione pagefile:\n";

    const wchar_t* current = buffer.data();
    bool found = false;

    while (*current) {
        output << current << L"\n";
        current += wcslen(current) + 1;
        found = true;
    }

    if (!found) {
        output << L"Nessuna configurazione trovata.";
    }

    return output.str();
}

// --------------------------------------------------
// Monitoraggio RAM e memoria impegnata
// --------------------------------------------------

void UpdateInformation() {
    if (!g_ram || !g_pagefile) {
        return;
    }

    MEMORYSTATUSEX memory = {};
    memory.dwLength = sizeof(memory);

    if (!GlobalMemoryStatusEx(&memory)) {
        SetWindowTextW(
            g_ram,
            L"Impossibile leggere le informazioni RAM."
        );
        return;
    }

    const double GB = 1073741824.0;

    double totalRAM =
        static_cast<double>(memory.ullTotalPhys) / GB;

    double availableRAM =
        static_cast<double>(memory.ullAvailPhys) / GB;

    double usedRAM = totalRAM - availableRAM;

    double totalCommit =
        static_cast<double>(memory.ullTotalPageFile) / GB;

    double availableCommit =
        static_cast<double>(memory.ullAvailPageFile) / GB;

    double usedCommit = totalCommit - availableCommit;

    std::wstringstream ramText;

    ramText << std::fixed << std::setprecision(2);

    ramText << L"MONITORAGGIO RAM FISICA\n\n";
    ramText << L"RAM totale: "
            << totalRAM << L" GB\n";

    ramText << L"RAM utilizzata: "
            << usedRAM << L" GB\n";

    ramText << L"RAM disponibile: "
            << availableRAM << L" GB\n";

    ramText << L"Utilizzo RAM: "
            << memory.dwMemoryLoad << L"%\n\n";

    ramText << L"MEMORIA IMPEGNATA (COMMIT)\n";

    ramText << L"Totale disponibile: "
            << totalCommit << L" GB\n";

    ramText << L"Attualmente impegnata: "
            << usedCommit << L" GB";

    SetWindowTextW(
        g_ram,
        ramText.str().c_str()
    );

    std::wstring pagefileText = GetPagefileInfo();

    SetWindowTextW(
        g_pagefile,
        pagefileText.c_str()
    );
}

// --------------------------------------------------
// Attivazione piano Prestazioni elevate
// --------------------------------------------------

bool EnableHighPerformance() {
    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);

    PROCESS_INFORMATION process = {};

    wchar_t command[] =
        L"powercfg.exe /setactive SCHEME_MIN";

    BOOL created = CreateProcessW(
        nullptr,
        command,
        nullptr,
        nullptr,
        FALSE,
        CREATE_NO_WINDOW,
        nullptr,
        nullptr,
        &startup,
        &process
    );

    if (!created) {
        return false;
    }

    DWORD waitResult = WaitForSingleObject(
        process.hProcess,
        7000
    );

    DWORD exitCode = 1;

    if (waitResult == WAIT_OBJECT_0) {
        GetExitCodeProcess(
            process.hProcess,
            &exitCode
        );
    } else {
        TerminateProcess(process.hProcess, 1);
    }

    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);

    return waitResult == WAIT_OBJECT_0 &&
           exitCode == 0;
}

// --------------------------------------------------
// Ottimizzazione effetti visivi
// --------------------------------------------------

bool ApplyVisualOptimizations() {
    bool success = true;

    HKEY key = nullptr;

    LONG result = RegCreateKeyExW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VisualEffects",
        0,
        nullptr,
        0,
        KEY_SET_VALUE,
        nullptr,
        &key,
        nullptr
    );

    if (result == ERROR_SUCCESS) {
        DWORD setting = 2;

        result = RegSetValueExW(
            key,
            L"VisualFXSetting",
            0,
            REG_DWORD,
            reinterpret_cast<const BYTE*>(&setting),
            sizeof(setting)
        );

        if (result != ERROR_SUCCESS) {
            success = false;
        }

        RegCloseKey(key);
    } else {
        success = false;
    }

    UINT flags =
        SPIF_UPDATEINIFILE | SPIF_SENDCHANGE;

    ANIMATIONINFO animation = {};
    animation.cbSize = sizeof(animation);
    animation.iMinAnimate = FALSE;

    if (!SystemParametersInfoW(
        SPI_SETANIMATION,
        sizeof(animation),
        &animation,
        flags
    )) {
        success = false;
    }

    if (!SystemParametersInfoW(
        SPI_SETMENUANIMATION,
        FALSE,
        nullptr,
        flags
    )) {
        success = false;
    }

    if (!SystemParametersInfoW(
        SPI_SETTOOLTIPANIMATION,
        FALSE,
        nullptr,
        flags
    )) {
        success = false;
    }

    if (!SystemParametersInfoW(
        SPI_SETUIEFFECTS,
        FALSE,
        nullptr,
        flags
    )) {
        success = false;
    }

    if (!SystemParametersInfoW(
        SPI_SETDRAGFULLWINDOWS,
        FALSE,
        nullptr,
        flags
    )) {
        success = false;
    }

    return success;
}

// --------------------------------------------------
// Ottimizzazione generale
// --------------------------------------------------

void OptimizeEverything() {
    if (g_status) {
        SetWindowTextW(
            g_status,
            L"Applicazione delle ottimizzazioni in corso..."
        );
    }

    bool visualSuccess =
        ApplyVisualOptimizations();

    bool powerSuccess =
        EnableHighPerformance();

    std::wstringstream message;

    message << L"OTTIMIZZAZIONE 7.0 COMPLETATA\n\n";

    message << L"Effetti visivi: "
            << (visualSuccess
                ? L"ottimizzati"
                : L"alcune modifiche non applicate")
            << L"\n";

    message << L"Piano energetico: "
            << (powerSuccess
                ? L"Prestazioni elevate attivato"
                : L"non modificato")
            << L"\n\n";

    message << L"Memoria virtuale: configurazione mantenuta.\n";
    message << L"File pagefile.sys: non modificato.\n\n";

    message << L"Le modifiche agli effetti visivi possono ";
    message << L"richiedere la riapertura di alcune finestre.";

    std::wstring result = message.str();

    if (g_status) {
        SetWindowTextW(
            g_status,
            result.c_str()
        );
    }

    UpdateInformation();

    MessageBoxW(
        g_window,
        result.c_str(),
        L"Windows Virtual RAM Booster 7.0",
        MB_OK | MB_ICONINFORMATION
    );
}

// --------------------------------------------------
// Creazione interfaccia
// --------------------------------------------------

void CreateInterface(HWND hwnd) {
    CreateWindowExW(
        0,
        L"STATIC",
        L"WINDOWS VIRTUAL RAM BOOSTER 7.0",
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        20, 15, 500, 30,
        hwnd,
        nullptr,
        nullptr,
        nullptr
    );

    CreateWindowExW(
        0,
        L"STATIC",
        L"ULTIMATE PERFORMANCE CONTROL",
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        20, 45, 500, 25,
        hwnd,
        nullptr,
        nullptr,
        nullptr
    );

    g_ram = CreateWindowExW(
        WS_EX_CLIENTEDGE,
        L"STATIC",
        L"Caricamento informazioni RAM...",
        WS_CHILD | WS_VISIBLE | SS_LEFT,
        20, 85, 500, 165,
        hwnd,
        nullptr,
        nullptr,
        nullptr
    );

    g_pagefile = CreateWindowExW(
        WS_EX_CLIENTEDGE,
        L"STATIC",
        L"Caricamento memoria virtuale...",
        WS_CHILD | WS_VISIBLE | SS_LEFT,
        20, 260, 500, 100,
        hwnd,
        nullptr,
        nullptr,
        nullptr
    );

    CreateWindowExW(
        0,
        L"BUTTON",
        L"OTTIMIZZA TUTTO",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        20, 380, 240, 45,
        hwnd,
        (HMENU)(INT_PTR)ID_OPTIMIZE,
        nullptr,
        nullptr
    );

    CreateWindowExW(
        0,
        L"BUTTON",
        L"AGGIORNA DATI",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        280, 380, 240, 45,
        hwnd,
        (HMENU)(INT_PTR)ID_REFRESH,
        nullptr,
        nullptr
    );

    g_status = CreateWindowExW(
        WS_EX_CLIENTEDGE,
        L"STATIC",
        L"Pronto. Premi OTTIMIZZA TUTTO per iniziare.",
        WS_CHILD | WS_VISIBLE | SS_LEFT,
        20, 440, 500, 90,
        hwnd,
        nullptr,
        nullptr,
        nullptr
    );

    CreateWindowExW(
        0,
        L"STATIC",
        L"Il pannello si aggiorna automaticamente ogni 2 secondi.",
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        20, 540, 500, 22,
        hwnd,
        nullptr,
        nullptr,
        nullptr
    );

    CreateWindowExW(
        0,
        L"STATIC",
        L"CTRL + ALT + V: mostra o nasconde il pannello",
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        20, 562, 500, 22,
        hwnd,
        nullptr,
        nullptr,
        nullptr
    );

    UpdateInformation();

    SetTimer(
        hwnd,
        1,
        2000,
        nullptr
    );
}

// --------------------------------------------------
// Gestione finestra
// --------------------------------------------------

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (message) {
    case WM_CREATE:
        CreateInterface(hwnd);
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_OPTIMIZE:
            OptimizeEverything();
            return 0;

        case ID_REFRESH:
            UpdateInformation();

            if (g_status) {
                SetWindowTextW(
                    g_status,
                    L"Informazioni aggiornate correttamente."
                );
            }

            return 0;
        }
        break;

    case WM_TIMER:
        if (wParam == 1) {
            UpdateInformation();
            return 0;
        }
        break;

    case WM_HOTKEY:
        if (wParam == 1) {
            if (IsWindowVisible(hwnd)) {
                ShowWindow(hwnd, SW_HIDE);
            } else {
                ShowWindow(hwnd, SW_RESTORE);
                SetForegroundWindow(hwnd);
            }

            return 0;
        }
        break;

    case WM_CLOSE:
        ShowWindow(hwnd, SW_HIDE);
        return 0;

    case WM_EXIT_MOD:
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        UnregisterHotKey(hwnd, 1);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(
        hwnd,
        message,
        wParam,
        lParam
    );
}

// --------------------------------------------------
// Thread interfaccia
// --------------------------------------------------

DWORD WINAPI InterfaceThread(LPVOID) {
    WNDCLASSEXW wc = {};

    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);

    if (!RegisterClassExW(&wc) &&
        GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {

        SetEvent(g_readyEvent);
        return 1;
    }

    HWND hwnd = CreateWindowExW(
        WS_EX_APPWINDOW,
        CLASS_NAME,
        L"Windows Virtual RAM Booster 7.0",
        WS_OVERLAPPED |
        WS_CAPTION |
        WS_SYSMENU |
        WS_MINIMIZEBOX,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        560,
        650,
        nullptr,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    g_window = hwnd;

    if (!hwnd) {
        SetEvent(g_readyEvent);
        return 1;
    }

    RegisterHotKey(
        hwnd,
        1,
        MOD_CONTROL | MOD_ALT,
        'V'
    );

    // Nella versione 7.0 il pannello viene mostrato
    // immediatamente, non rimane nascosto all'avvio.
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    SetForegroundWindow(hwnd);

    SetEvent(g_readyEvent);

    MSG msg = {};

    while (GetMessageW(
        &msg,
        nullptr,
        0,
        0
    ) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_window = nullptr;

    return 0;
}

// --------------------------------------------------
// Avvio mod
// --------------------------------------------------

BOOL Wh_ModInit() {
    g_readyEvent = CreateEventW(
        nullptr,
        TRUE,
        FALSE,
        nullptr
    );

    if (!g_readyEvent) {
        return FALSE;
    }

    g_thread = CreateThread(
        nullptr,
        0,
        InterfaceThread,
        nullptr,
        0,
        nullptr
    );

    if (!g_thread) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }

    DWORD result = WaitForSingleObject(
        g_readyEvent,
        10000
    );

    if (result != WAIT_OBJECT_0 || !g_window) {
        WaitForSingleObject(
            g_thread,
            5000
        );

        CloseHandle(g_thread);
        CloseHandle(g_readyEvent);

        g_thread = nullptr;
        g_readyEvent = nullptr;

        return FALSE;
    }

    return TRUE;
}

// --------------------------------------------------
// Chiusura mod
// --------------------------------------------------

void Wh_ModUninit() {
    if (g_window && IsWindow(g_window)) {
        PostMessageW(
            g_window,
            WM_EXIT_MOD,
            0,
            0
        );
    }

    if (g_thread) {
        WaitForSingleObject(
            g_thread,
            10000
        );

        CloseHandle(g_thread);
        g_thread = nullptr;
    }

    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }

    g_window = nullptr;
    g_ram = nullptr;
    g_pagefile = nullptr;
    g_status = nullptr;
}

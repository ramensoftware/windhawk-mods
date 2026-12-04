
// ==WindhawkMod==
// @id              windows-virtual-ram-booster-70
// @name            Windows Virtual RAM Booster 7.0 - Ultimate Performance
// @description     Monitor RAM, memoria virtuale e ottimizzazioni Windows
// @version         7.0
// @author          Pok14gg
// @github          https://github.com/Pok14gg
// @include         explorer.exe
// @compilerOptions -std=c++17 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows Virtual RAM Booster 7.0

Pannello di monitoraggio e ottimizzazione per Windows 10.

## Funzioni

- Monitoraggio della RAM utilizzata e disponibile.
- Visualizzazione della memoria virtuale.
- Aggiornamento automatico delle informazioni.
- Attivazione del piano energetico Prestazioni elevate.
- Riduzione di alcune animazioni dell'interfaccia.
- Apertura delle impostazioni delle prestazioni di Windows.

## Apertura

Il pannello viene mostrato all'avvio della mod.
Puoi nasconderlo con il pulsante Chiudi e riaprirlo con Ctrl + Alt + V.

## Nota

La mod non trasforma la memoria virtuale in RAM fisica e non modifica
automaticamente le dimensioni del file di paging.
Le ottimizzazioni applicate modificano alcune impostazioni di Windows.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <string>
#include <sstream>

static HWND g_window = nullptr;
static HWND g_ramLabel = nullptr;
static HWND g_virtualLabel = nullptr;
static HWND g_statusLabel = nullptr;

static const UINT ID_REFRESH = 1001;
static const UINT ID_OPTIMIZE = 1002;
static const UINT ID_SETTINGS = 1003;
static const UINT ID_CLOSE = 1004;

static const UINT TIMER_REFRESH = 1;
static const UINT HOTKEY_ID = 1;

static bool g_hotkeyRegistered = false;

static std::wstring FormatMB(ULONGLONG value) {
    std::wstringstream stream;
    stream << value / (1024 * 1024) << L" MB";
    return stream.str();
}

static std::wstring ReadPagefileConfiguration() {
    HKEY key = nullptr;

    LONG result = RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Memory Management",
        0,
        KEY_QUERY_VALUE,
        &key
    );

    if (result != ERROR_SUCCESS) {
        return L"Impossibile leggere la configurazione";
    }

    DWORD type = 0;
    DWORD size = 0;

    result = RegQueryValueExW(
        key,
        L"PagingFiles",
        nullptr,
        &type,
        nullptr,
        &size
    );

    if (result != ERROR_SUCCESS || size == 0) {
        RegCloseKey(key);
        return L"Configurazione non disponibile";
    }

    std::wstring buffer(size / sizeof(wchar_t), L'\0');

    result = RegQueryValueExW(
        key,
        L"PagingFiles",
        nullptr,
        &type,
        reinterpret_cast<BYTE*>(&buffer[0]),
        &size
    );

    RegCloseKey(key);

    if (result != ERROR_SUCCESS) {
        return L"Errore durante la lettura";
    }

    if (type != REG_MULTI_SZ && type != REG_SZ) {
        return L"Formato non riconosciuto";
    }

    size_t end = buffer.find(L'\0');

    if (end != std::wstring::npos) {
        buffer.resize(end);
    }

    if (buffer.empty()) {
        return L"Nessuna configurazione trovata";
    }

    return buffer;
}

static void UpdateInformation() {
    if (!g_ramLabel || !g_virtualLabel) {
        return;
    }

    MEMORYSTATUSEX memory = {};
    memory.dwLength = sizeof(memory);

    if (!GlobalMemoryStatusEx(&memory)) {
        SetWindowTextW(g_ramLabel, L"Errore lettura memoria");
        return;
    }

    std::wstring ram =
        L"RAM utilizzata: " +
        std::to_wstring(memory.dwMemoryLoad) +
        L"%\r\nRAM totale: " +
        FormatMB(memory.ullTotalPhys) +
        L"\r\nRAM disponibile: " +
        FormatMB(memory.ullAvailPhys);

    SetWindowTextW(g_ramLabel, ram.c_str());

    std::wstring pagefile = ReadPagefileConfiguration();

    std::wstring virtualMemory =
        L"Memoria virtuale totale: " +
        FormatMB(memory.ullTotalPageFile) +
        L"\r\nMemoria virtuale disponibile: " +
        FormatMB(memory.ullAvailPageFile) +
        L"\r\nConfigurazione file di paging:\r\n" +
        pagefile;

    SetWindowTextW(g_virtualLabel, virtualMemory.c_str());
}

static bool RunPowerCommand(const wchar_t* arguments) {
    std::wstring command = L"powercfg.exe ";
    command += arguments;

    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);

    PROCESS_INFORMATION process = {};

    BOOL created = CreateProcessW(
        nullptr,
        &command[0],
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

    DWORD waitResult = WaitForSingleObject(process.hProcess, 10000);

    DWORD exitCode = 1;

    if (waitResult == WAIT_OBJECT_0) {
        GetExitCodeProcess(process.hProcess, &exitCode);
    }

    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);

    return waitResult == WAIT_OBJECT_0 && exitCode == 0;
}

static void ApplyVisualOptimizations() {
    SystemParametersInfoW(
        SPI_SETMENUANIMATION,
        FALSE,
        nullptr,
        SPIF_UPDATEINIFILE | SPIF_SENDCHANGE
    );

    SystemParametersInfoW(
        SPI_SETTOOLTIPANIMATION,
        FALSE,
        nullptr,
        SPIF_UPDATEINIFILE | SPIF_SENDCHANGE
    );
}

static void OptimizeEverything() {
    if (g_statusLabel) {
        SetWindowTextW(
            g_statusLabel,
            L"Applicazione delle ottimizzazioni..."
        );
    }

    bool powerSuccess = RunPowerCommand(L"/setactive SCHEME_MIN");

    ApplyVisualOptimizations();

    if (g_statusLabel) {
        if (powerSuccess) {
            SetWindowTextW(
                g_statusLabel,
                L"Ottimizzazioni applicate! Piano Prestazioni elevate attivato."
            );
        } else {
            SetWindowTextW(
                g_statusLabel,
                L"Animazioni ottimizzate. Piano energetico non modificato."
            );
        }
    }

    UpdateInformation();
}

static void OpenPerformanceSettings() {
    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);

    PROCESS_INFORMATION process = {};

    if (CreateProcessW(
        L"C:\\Windows\\System32\\SystemPropertiesPerformance.exe",
        nullptr,
        nullptr,
        nullptr,
        FALSE,
        0,
        nullptr,
        nullptr,
        &startup,
        &process
    )) {
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
    } else if (g_statusLabel) {
        SetWindowTextW(
            g_statusLabel,
            L"Impossibile aprire le impostazioni."
        );
    }
}

static HWND CreateControl(
    DWORD style,
    const wchar_t* className,
    const wchar_t* text,
    int x,
    int y,
    int width,
    int height,
    int id
) {
    return CreateWindowExW(
        0,
        className,
        text,
        WS_CHILD | WS_VISIBLE | style,
        x,
        y,
        width,
        height,
        g_window,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        GetModuleHandleW(nullptr),
        nullptr
    );
}

static void CreateInterface(HWND hwnd) {
    g_window = hwnd;

    CreateControl(
        0,
        L"STATIC",
        L"WINDOWS VIRTUAL RAM BOOSTER 7.0",
        20, 15, 410, 30, 0
    );

    CreateControl(
        0,
        L"STATIC",
        L"MONITORAGGIO MEMORIA",
        20, 55, 410, 22, 0
    );

    g_ramLabel = CreateControl(
        SS_LEFT,
        L"STATIC",
        L"Caricamento RAM...",
        20, 82, 410, 75, 0
    );

    g_virtualLabel = CreateControl(
        SS_LEFT,
        L"STATIC",
        L"Caricamento memoria virtuale...",
        20, 165, 410, 100, 0
    );

    g_statusLabel = CreateControl(
        SS_LEFT,
        L"STATIC",
        L"Pronto.",
        20, 275, 410, 40, 0
    );

    CreateControl(
        BS_PUSHBUTTON,
        L"BUTTON",
        L"AGGIORNA",
        20, 330, 95, 32, ID_REFRESH
    );

    CreateControl(
        BS_PUSHBUTTON,
        L"BUTTON",
        L"OTTIMIZZA",
        125, 330, 105, 32, ID_OPTIMIZE
    );

    CreateControl(
        BS_PUSHBUTTON,
        L"BUTTON",
        L"IMPOSTAZIONI",
        240, 330, 105, 32, ID_SETTINGS
    );

    CreateControl(
        BS_PUSHBUTTON,
        L"BUTTON",
        L"CHIUDI",
        355, 330, 75, 32, ID_CLOSE
    );

    UpdateInformation();

    SetTimer(hwnd, TIMER_REFRESH, 2000, nullptr);
}

static LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (message) {
    case WM_CREATE:
        CreateInterface(hwnd);
        return 0;

    case WM_TIMER:
        if (wParam == TIMER_REFRESH) {
            UpdateInformation();
        }
        return 0;

    case WM_HOTKEY:
        if (wParam == HOTKEY_ID) {
            ShowWindow(hwnd, SW_SHOWNORMAL);
            SetForegroundWindow(hwnd);
            UpdateInformation();
        }
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_REFRESH:
            UpdateInformation();
            if (g_statusLabel) {
                SetWindowTextW(g_statusLabel, L"Informazioni aggiornate.");
            }
            return 0;

        case ID_OPTIMIZE:
            OptimizeEverything();
            return 0;

        case ID_SETTINGS:
            OpenPerformanceSettings();
            return 0;

        case ID_CLOSE:
            ShowWindow(hwnd, SW_HIDE);
            return 0;
        }
        break;

    case WM_CLOSE:
        ShowWindow(hwnd, SW_HIDE);
        return 0;

    case WM_DESTROY:
        KillTimer(hwnd, TIMER_REFRESH);
        g_window = nullptr;
        g_ramLabel = nullptr;
        g_virtualLabel = nullptr;
        g_statusLabel = nullptr;
        return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

BOOL Wh_ModInit() {
    const wchar_t CLASS_NAME[] =
        L"WindowsVirtualRAMBooster70Window";

    WNDCLASSW wc = {};

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(
        static_cast<INT_PTR>(COLOR_BTNFACE + 1)
    );

    if (!RegisterClassW(&wc)) {
        if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
            Wh_Log(L"Impossibile registrare la classe della finestra.");
            return FALSE;
        }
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
        470,
        415,
        nullptr,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    if (!hwnd) {
        Wh_Log(L"Impossibile creare la finestra.");
        return FALSE;
    }

    g_hotkeyRegistered = RegisterHotKey(
        hwnd,
        HOTKEY_ID,
        MOD_CONTROL | MOD_ALT,
        'V'
    ) != FALSE;

    ShowWindow(hwnd, SW_SHOWNORMAL);
    UpdateWindow(hwnd);

    Wh_Log(L"Windows Virtual RAM Booster 7.0 avviato.");

    return TRUE;
}

void Wh_ModUninit() {
    if (g_window) {
        if (g_hotkeyRegistered) {
            UnregisterHotKey(g_window, HOTKEY_ID);
            g_hotkeyRegistered = false;
        }

        DestroyWindow(g_window);
        g_window = nullptr;
    }

    Wh_Log(L"Windows Virtual RAM Booster 7.0 arrestato.");
}

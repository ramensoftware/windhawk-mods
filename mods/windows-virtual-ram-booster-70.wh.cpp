
// ==WindhawkMod==
// @id              windows-virtual-ram-booster-70
// @name            Windows Virtual RAM Booster 7.0 - Ultimate Performance
// @description     Pannello RAM, memoria virtuale e ottimizzazione Windows 10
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

- Monitoraggio della RAM in tempo reale.
- Visualizzazione della memoria disponibile.
- Lettura della configurazione del file di paging.
- Attivazione del profilo energetico ad alte prestazioni.
- Riduzione di alcune animazioni di Windows.
- Pulsante per applicare le ottimizzazioni disponibili.

## Utilizzo

Il pannello viene aperto automaticamente quando viene caricata la mod.

Premi "Ottimizza tutto" per applicare le ottimizzazioni disponibili.

Nota: il file di paging utilizza il disco e non aumenta la RAM fisica.
La mod non modifica automaticamente le dimensioni del file di paging.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <string>
#include <cwchar>

static const wchar_t CLASS_NAME[] =
    L"WindowsVirtualRAMBooster70Window";

static HWND g_window = nullptr;
static HWND g_ramLabel = nullptr;
static HWND g_pageLabel = nullptr;
static HWND g_statusLabel = nullptr;

static HANDLE g_thread = nullptr;
static HANDLE g_readyEvent = nullptr;
static DWORD g_threadId = 0;

static const int ID_HIGH = 1001;
static const int ID_VISUAL = 1002;
static const int ID_ALL = 1003;
static const int ID_REFRESH = 1004;

static std::wstring GetPagefileInfo()
{
    HKEY key = nullptr;

    LONG result = RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Memory Management",
        0,
        KEY_QUERY_VALUE,
        &key
    );

    if (result != ERROR_SUCCESS)
        return L"Configurazione file di paging non disponibile";

    WCHAR data[2048] = {};
    DWORD size = sizeof(data);
    DWORD type = 0;

    result = RegQueryValueExW(
        key,
        L"PagingFiles",
        nullptr,
        &type,
        reinterpret_cast<LPBYTE>(data),
        &size
    );

    RegCloseKey(key);

    if (result != ERROR_SUCCESS || type != REG_MULTI_SZ)
        return L"File di paging non configurato o non leggibile";

    std::wstring output;
    const wchar_t* current = data;

    while (*current)
    {
        if (!output.empty())
            output += L" | ";

        output += current;
        current += wcslen(current) + 1;
    }

    if (output.empty())
        return L"Nessun file di paging configurato";

    return output;
}

static void UpdateInformation()
{
    if (!g_ramLabel || !g_pageLabel)
        return;

    MEMORYSTATUSEX memory = {};
    memory.dwLength = sizeof(memory);

    if (GlobalMemoryStatusEx(&memory))
    {
        WCHAR text[512];

        unsigned long long total =
            memory.ullTotalPhys / (1024ULL * 1024ULL);

        unsigned long long available =
            memory.ullAvailPhys / (1024ULL * 1024ULL);

        unsigned long long used =
            total > available ? total - available : 0;

        wsprintfW(
            text,
            L"RAM utilizzata: %llu MB / %llu MB\n"
            L"RAM disponibile: %llu MB\n"
            L"Utilizzo RAM: %lu%%",
            used,
            total,
            available,
            memory.dwMemoryLoad
        );

        SetWindowTextW(g_ramLabel, text);
    }
    else
    {
        SetWindowTextW(
            g_ramLabel,
            L"Impossibile leggere le informazioni RAM"
        );
    }

    std::wstring pagefile = GetPagefileInfo();

    std::wstring pageText =
        L"Configurazione memoria virtuale:\n" + pagefile;

    SetWindowTextW(
        g_pageLabel,
        pageText.c_str()
    );
}

static void SetStatus(const wchar_t* message)
{
    if (g_statusLabel)
        SetWindowTextW(g_statusLabel, message);
}

static bool EnableHighPerformance()
{
    WCHAR command[] = L"powercfg.exe /setactive SCHEME_MIN";

    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);

    PROCESS_INFORMATION process = {};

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

    if (!created)
        return false;

    DWORD waitResult = WaitForSingleObject(
        process.hProcess,
        10000
    );

    DWORD exitCode = 1;

    if (waitResult == WAIT_OBJECT_0)
        GetExitCodeProcess(process.hProcess, &exitCode);

    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);

    return waitResult == WAIT_OBJECT_0 && exitCode == 0;
}

static bool ApplyVisualOptimizations()
{
    BOOL disabled = FALSE;

    bool menuResult = SystemParametersInfoW(
        SPI_SETMENUANIMATION,
        0,
        &disabled,
        SPIF_SENDCHANGE
    ) != FALSE;

    bool tooltipResult = SystemParametersInfoW(
        SPI_SETTOOLTIPANIMATION,
        0,
        &disabled,
        SPIF_SENDCHANGE
    ) != FALSE;

    return menuResult || tooltipResult;
}

static void OptimizeEverything()
{
    bool power = EnableHighPerformance();
    bool visual = ApplyVisualOptimizations();

    if (power && visual)
    {
        SetStatus(
            L"Ottimizzazioni energetiche e visive applicate."
        );
    }
    else if (power)
    {
        SetStatus(
            L"Profilo alte prestazioni attivato. "
            L"Alcune modifiche visive non sono riuscite."
        );
    }
    else if (visual)
    {
        SetStatus(
            L"Modifiche visive applicate. "
            L"Profilo energetico non modificato."
        );
    }
    else
    {
        SetStatus(
            L"Non e' stato possibile applicare le ottimizzazioni."
        );
    }

    UpdateInformation();
}

static HWND CreateControl(
    DWORD style,
    const wchar_t* className,
    const wchar_t* text,
    int x,
    int y,
    int width,
    int height,
    HWND parent,
    HMENU id
)
{
    return CreateWindowExW(
        0,
        className,
        text,
        WS_CHILD | WS_VISIBLE | style,
        x,
        y,
        width,
        height,
        parent,
        id,
        GetModuleHandleW(nullptr),
        nullptr
    );
}

static void CreateInterface(HWND window)
{
    CreateControl(
        0,
        L"STATIC",
        L"WINDOWS VIRTUAL RAM BOOSTER 7.0",
        22, 15, 560, 35,
        window,
        nullptr
    );

    CreateControl(
        0,
        L"STATIC",
        L"MONITORAGGIO MEMORIA",
        22, 65, 560, 25,
        window,
        nullptr
    );

    g_ramLabel = CreateControl(
        0,
        L"STATIC",
        L"Caricamento informazioni RAM...",
        25, 95, 550, 65,
        window,
        nullptr
    );

    CreateControl(
        0,
        L"STATIC",
        L"MEMORIA VIRTUALE",
        22, 170, 560, 25,
        window,
        nullptr
    );

    g_pageLabel = CreateControl(
        0,
        L"STATIC",
        L"Caricamento configurazione...",
        25, 198, 550, 55,
        window,
        nullptr
    );

    CreateControl(
        BS_PUSHBUTTON,
        L"BUTTON",
        L"ALTE PRESTAZIONI",
        20, 270, 175, 38,
        window,
        reinterpret_cast<HMENU>(ID_HIGH)
    );

    CreateControl(
        BS_PUSHBUTTON,
        L"BUTTON",
        L"OTTIMIZZA ANIMAZIONI",
        205, 270, 180, 38,
        window,
        reinterpret_cast<HMENU>(ID_VISUAL)
    );

    CreateControl(
        BS_PUSHBUTTON,
        L"BUTTON",
        L"OTTIMIZZA TUTTO",
        395, 270, 180, 38,
        window,
        reinterpret_cast<HMENU>(ID_ALL)
    );

    CreateControl(
        BS_PUSHBUTTON,
        L"BUTTON",
        L"AGGIORNA",
        20, 315, 120, 32,
        window,
        reinterpret_cast<HMENU>(ID_REFRESH)
    );

    g_statusLabel = CreateControl(
        0,
        L"STATIC",
        L"Windows Virtual RAM Booster 7.0 avviato.",
        155, 315, 420, 35,
        window,
        nullptr
    );

    UpdateInformation();
}

static LRESULT CALLBACK WindowProc(
    HWND window,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
)
{
    switch (message)
    {
    case WM_CREATE:
        CreateInterface(window);
        SetTimer(window, 1, 1500, nullptr);
        return 0;

    case WM_TIMER:
        UpdateInformation();
        return 0;

    case WM_COMMAND:
    {
        switch (LOWORD(wParam))
        {
        case ID_HIGH:
            if (EnableHighPerformance())
                SetStatus(L"Profilo alte prestazioni attivato.");
            else
                SetStatus(L"Impossibile attivare il profilo energetico.");
            return 0;

        case ID_VISUAL:
            if (ApplyVisualOptimizations())
                SetStatus(L"Ottimizzazioni visive applicate.");
            else
                SetStatus(L"Modifiche visive non riuscite.");
            return 0;

        case ID_ALL:
            OptimizeEverything();
            return 0;

        case ID_REFRESH:
            UpdateInformation();
            SetStatus(L"Informazioni aggiornate.");
            return 0;
        }
        break;
    }

    case WM_CLOSE:
        DestroyWindow(window);
        return 0;

    case WM_DESTROY:
        KillTimer(window, 1);
        g_window = nullptr;
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(
        window,
        message,
        wParam,
        lParam
    );
}

static DWORD WINAPI InterfaceThread(LPVOID)
{
    MSG message = {};

    PeekMessageW(
        &message,
        nullptr,
        WM_USER,
        WM_USER,
        PM_NOREMOVE
    );

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(
        COLOR_BTNFACE + 1
    );

    ATOM registered = RegisterClassExW(&wc);

    if (!registered && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
    {
        SetEvent(g_readyEvent);
        return 1;
    }

    g_window = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Windows Virtual RAM Booster 7.0",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        630,
        410,
        nullptr,
        nullptr,
        wc.hInstance,
        nullptr
    );

    if (!g_window)
    {
        SetEvent(g_readyEvent);
        return 1;
    }

    ShowWindow(g_window, SW_SHOW);
    UpdateWindow(g_window);

    SetEvent(g_readyEvent);

    while (GetMessageW(&message, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return 0;
}

BOOL Wh_ModInit()
{
    g_readyEvent = CreateEventW(
        nullptr,
        TRUE,
        FALSE,
        nullptr
    );

    if (!g_readyEvent)
        return FALSE;

    g_thread = CreateThread(
        nullptr,
        0,
        InterfaceThread,
        nullptr,
        0,
        &g_threadId
    );

    if (!g_thread)
    {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }

    DWORD result = WaitForSingleObject(
        g_readyEvent,
        10000
    );

    if (result != WAIT_OBJECT_0 || !g_window)
    {
        if (g_window)
            PostMessageW(g_window, WM_CLOSE, 0, 0);
        else
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);

        WaitForSingleObject(g_thread, 5000);

        CloseHandle(g_thread);
        CloseHandle(g_readyEvent);

        g_thread = nullptr;
        g_readyEvent = nullptr;

        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit()
{
    if (g_window)
        PostMessageW(g_window, WM_CLOSE, 0, 0);
    else if (g_threadId)
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);

    if (g_thread)
    {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }

    if (g_readyEvent)
    {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }

    g_window = nullptr;
    g_threadId = 0;
}

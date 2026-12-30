// ==WindhawkMod==
// @id              razer-viper-battery-monitor
// @name            Razer Viper Ultimate Battery Monitor
// @description     Shows Razer Viper Ultimate (2.4GHz dongle VID_1532&PID_007B / wired PID_007A / Dock) battery level in the system tray
// @version         1.3.3
// @author          Tequila
// @github          https://github.com/thelernerone
// @include         windhawk.exe
// @license         MIT
// @compilerOptions -lhid -lsetupapi -lgdi32 -luser32 -lshell32 -lole32 -luuid -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Razer Viper Ultimate Battery Monitor

Displays the battery percentage of a **Razer Viper Ultimate** wireless mouse connected via its 2.4GHz USB dongle (`VID_1532&PID_007B`), wired USB cable (`VID_1532&PID_007A`), or **Razer Mouse Dock** directly in the Windows system tray.

- **Left-click** the tray icon to force an immediate rescan.
- **Right-click** the tray icon for quick actions.
- Works alongside SignalRGB by retrying until a matching Razer battery response (`Class 0x07`, `Cmd 0x80` / `0x84`) is received.
- Automatically adapts the icon color to Windows Light and Dark taskbar themes.
- Animates the battery fill up continuously while charging, switches immediately on cable plug/unplug, detects dock charging, and smoothly transitions up or down when the battery percentage changes.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <shellapi.h>
#include <strsafe.h>
#include <wchar.h>
#include <atomic>

#define WM_TRAY_CALLBACK (WM_APP + 1)
#define WM_UPDATE_BATTERY (WM_APP + 2)
#define TRAY_ICON_ID 101
#define IDM_RESCAN 2001
#define POLL_INTERVAL_MS 15000

static std::atomic<bool> g_running{false};
static HANDLE g_stopEvent = NULL;
static HANDLE g_rescanEvent = NULL;
static HANDLE g_workerThread = NULL;
static HANDLE g_trayThread = NULL;
static HWND g_trayHwnd = NULL;
static HICON g_currentIcon = NULL;
static int g_lastPercent = -1;
static int g_displayedPercent = -1;
static bool g_isCharging = false;
static int g_animStep = 0;

static bool IsLightTaskbar() {
    DWORD value = 1; // Default to light if key missing
    DWORD size = sizeof(value);
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"SystemUsesLightTheme",
        RRF_RT_REG_DWORD,
        NULL,
        &value,
        &size
    );
    return value != 0;
}

static bool IsWiredMouseConnected() {
    GUID hidGuid;
    HidD_GetHidGuid(&hidGuid);
    HDEVINFO devInfo = SetupDiGetClassDevsW(&hidGuid, NULL, NULL, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (devInfo == INVALID_HANDLE_VALUE) return false;

    SP_DEVICE_INTERFACE_DATA ifData = {};
    ifData.cbSize = sizeof(ifData);
    bool found = false;

    for (DWORD i = 0; SetupDiEnumDeviceInterfaces(devInfo, NULL, &hidGuid, i, &ifData); i++) {
        DWORD reqSize = 0;
        SetupDiGetDeviceInterfaceDetailW(devInfo, &ifData, NULL, 0, &reqSize, NULL);
        if (reqSize == 0) continue;

        BYTE* detailBuf = (BYTE*)HeapAlloc(GetProcessHeap(), 0, reqSize);
        if (!detailBuf) continue;

        SP_DEVICE_INTERFACE_DETAIL_DATA_W* detail = (SP_DEVICE_INTERFACE_DETAIL_DATA_W*)detailBuf;
        detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);

        if (SetupDiGetDeviceInterfaceDetailW(devInfo, &ifData, detail, reqSize, NULL, NULL)) {
            if (wcsstr(detail->DevicePath, L"vid_1532") &&
                wcsstr(detail->DevicePath, L"pid_007a") &&
                wcsstr(detail->DevicePath, L"mi_00")) {
                found = true;
            }
        }
        HeapFree(GetProcessHeap(), 0, detailBuf);
        if (found) break;
    }

    SetupDiDestroyDeviceInfoList(devInfo);
    return found;
}

static int ReadRazerBatteryStatus(bool* outCharging) {
    GUID hidGuid;
    HidD_GetHidGuid(&hidGuid);

    HDEVINFO devInfo = SetupDiGetClassDevsW(&hidGuid, NULL, NULL, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (devInfo == INVALID_HANDLE_VALUE) {
        return -1;
    }

    WCHAR wiredPath[MAX_PATH * 2] = {};
    WCHAR donglePath[MAX_PATH * 2] = {};

    SP_DEVICE_INTERFACE_DATA ifData = {};
    ifData.cbSize = sizeof(ifData);

    for (DWORD i = 0; SetupDiEnumDeviceInterfaces(devInfo, NULL, &hidGuid, i, &ifData); i++) {
        DWORD reqSize = 0;
        SetupDiGetDeviceInterfaceDetailW(devInfo, &ifData, NULL, 0, &reqSize, NULL);
        if (reqSize == 0) continue;

        BYTE* detailBuf = (BYTE*)HeapAlloc(GetProcessHeap(), 0, reqSize);
        if (!detailBuf) continue;

        SP_DEVICE_INTERFACE_DETAIL_DATA_W* detail = (SP_DEVICE_INTERFACE_DETAIL_DATA_W*)detailBuf;
        detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);

        if (SetupDiGetDeviceInterfaceDetailW(devInfo, &ifData, detail, reqSize, NULL, NULL)) {
            if (wcsstr(detail->DevicePath, L"vid_1532") && wcsstr(detail->DevicePath, L"mi_00")) {
                if (wcsstr(detail->DevicePath, L"pid_007a")) {
                    StringCchCopyW(wiredPath, ARRAYSIZE(wiredPath), detail->DevicePath);
                } else if (wcsstr(detail->DevicePath, L"pid_007b")) {
                    StringCchCopyW(donglePath, ARRAYSIZE(donglePath), detail->DevicePath);
                }
            }
        }
        HeapFree(GetProcessHeap(), 0, detailBuf);
    }

    SetupDiDestroyDeviceInfoList(devInfo);

    auto sendRazerCmd = [&](HANDLE hDev, BYTE txId, BYTE cmdId, BYTE* outVal) -> bool {
        BYTE req[91] = {};
        req[0] = 0x00; // Report ID
        req[1] = 0x00; // Status
        req[2] = txId; // Transaction ID
        req[6] = 0x02; // Data size
        req[7] = 0x07; // Command class: Power
        req[8] = cmdId;

        BYTE crc = 0;
        for (int j = 3; j <= 88; j++) {
            crc ^= req[j];
        }
        req[89] = crc;

        for (int attempt = 0; attempt < 25 && g_running.load(); attempt++) {
            if (HidD_SetFeature(hDev, req, sizeof(req))) {
                // Poll rapidly right after SetFeature before SignalRGB overwrites the buffer
                for (int poll = 0; poll < 5; poll++) {
                    Sleep(10);
                    BYTE resp[91] = {};
                    if (HidD_GetFeature(hDev, resp, sizeof(resp))) {
                        if (resp[1] == 0x02 && resp[7] == 0x07 && resp[8] == cmdId) {
                            *outVal = resp[10];
                            return true;
                        }
                    }
                }
            }
            Sleep(25);
        }
        return false;
    };

    bool isWired = (wiredPath[0] != L'\0');
    const WCHAR* targetPath = isWired ? wiredPath : donglePath;
    if (targetPath[0] == L'\0') {
        return -1;
    }

    int resultPercent = -1;
    bool charging = isWired; // Connected via USB cable -> charging

    HANDLE hDev = CreateFileW(
        targetPath,
        0,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );

    if (hDev != INVALID_HANDLE_VALUE) {
        BYTE txId = isWired ? 0x00 : 0x1F;
        BYTE rawBat = 0;
        bool okBat = sendRazerCmd(hDev, txId, 0x80, &rawBat);
        if (!okBat && isWired) {
            okBat = sendRazerCmd(hDev, 0x1F, 0x80, &rawBat);
        }

        if (okBat) {
            resultPercent = (rawBat * 100 + 127) / 255;
            if (resultPercent < 0) resultPercent = 0;
            if (resultPercent > 100) resultPercent = 100;
        }

        if (!isWired) {
            BYTE rawChg = 0;
            if (sendRazerCmd(hDev, 0x1F, 0x84, &rawChg)) {
                charging = (rawChg == 1);
            }
        }

        CloseHandle(hDev);
    }

    if (outCharging) *outCharging = charging;
    return resultPercent;
}

static HICON CreateBatteryIcon(int percent) {
    const int size = 32;
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = size;
    bmi.bmiHeader.biHeight = -size; // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    DWORD* pixels = NULL;
    HBITMAP hbmColor = CreateDIBSection(NULL, &bmi, DIB_RGB_COLORS, (void**)&pixels, NULL, 0);
    if (!hbmColor || !pixels) return NULL;

    // 1. Start completely transparent
    ZeroMemory(pixels, size * size * sizeof(DWORD));

    // Adapt to Light/Dark taskbar theme automatically
    DWORD fgColor = (percent < 0)
        ? 0xFF8C8C8C
        : (IsLightTaskbar() ? 0xFF28323C : 0xFFF0F0F0);

    auto setPx = [&](int x, int y, DWORD col) {
        if (x >= 0 && x < size && y >= 0 && y < size) {
            pixels[y * size + x] = col;
        }
    };

    auto fillRect = [&](int x1, int y1, int x2, int y2, DWORD col) {
        for (int y = y1; y <= y2; y++) {
            for (int x = x1; x <= x2; x++) {
                setPx(x, y, col);
            }
        }
    };

    // Tall and slim vertical battery dimensions
    int left = 9;
    int right = 22;
    int top = 4;
    int bottom = 30;
    int border = 2;

    // 2. Top battery terminal (nub)
    fillRect(13, 1, 18, 3, fgColor);

    // 3. Outer border shell
    fillRect(left, top, right, top + border - 1, fgColor);             // Top edge
    fillRect(left, bottom - border + 1, right, bottom, fgColor);       // Bottom edge
    fillRect(left, top, left + border - 1, bottom, fgColor);           // Left edge
    fillRect(right - border + 1, top, right, bottom, fgColor);         // Right edge

    // 4. Inner dynamic fill from bottom to top (flush with the border)
    if (percent > 0) {
        int innerLeft = left + border;
        int innerRight = right - border;
        int innerTop = top + border;
        int innerBottom = bottom - border;
        int maxH = innerBottom - innerTop + 1;
        int fillH = (maxH * percent) / 100;
        if (fillH < 1) fillH = 1;
        if (fillH > maxH) fillH = maxH;

        fillRect(innerLeft, innerBottom - fillH + 1, innerRight, innerBottom, fgColor);
    }

    // 5. Empty mask bitmap (since alpha channel handles transparency)
    HBITMAP hbmMask = CreateBitmap(size, size, 1, 1, NULL);

    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmMask = hbmMask;
    ii.hbmColor = hbmColor;
    HICON hIcon = CreateIconIndirect(&ii);

    DeleteObject(hbmColor);
    DeleteObject(hbmMask);

    return hIcon;
}

static void UpdateTray(HWND hwnd, int percent, bool charging, int displayPercent) {
    HICON newIcon = CreateBatteryIcon(displayPercent);

    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = hwnd;
    nid.uID = TRAY_ICON_ID;
    nid.uFlags = NIF_ICON | NIF_TIP;
    nid.hIcon = newIcon;

    if (percent < 0) {
        StringCchCopyW(nid.szTip, ARRAYSIZE(nid.szTip), L"Razer Viper Ultimate \u2014 unavailable");
    } else if (charging) {
        StringCchPrintfW(nid.szTip, ARRAYSIZE(nid.szTip), L"Razer Viper Ultimate \u2014 %d%% (Charging)", percent);
    } else {
        StringCchPrintfW(nid.szTip, ARRAYSIZE(nid.szTip), L"Razer Viper Ultimate \u2014 %d%%", percent);
    }

    Shell_NotifyIconW(NIM_MODIFY, &nid);

    if (g_currentIcon) {
        DestroyIcon(g_currentIcon);
    }
    g_currentIcon = newIcon;
}

static LRESULT CALLBACK TrayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_UPDATE_BATTERY:
        UpdateTray(hwnd, (int)wParam, g_isCharging, (int)lParam);
        return 0;

    case WM_TRAY_CALLBACK:
        if (lParam == WM_LBUTTONUP) {
            if (g_rescanEvent) SetEvent(g_rescanEvent);
        } else if (lParam == WM_RBUTTONUP) {
            POINT pt;
            GetCursorPos(&pt);
            HMENU hMenu = CreatePopupMenu();
            AppendMenuW(hMenu, MF_STRING, IDM_RESCAN, L"Refresh battery now");
            SetForegroundWindow(hwnd);
            int cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD | TPM_NONOTIFY, pt.x, pt.y, 0, hwnd, NULL);
            DestroyMenu(hMenu);
            if (cmd == IDM_RESCAN && g_rescanEvent) {
                SetEvent(g_rescanEvent);
            }
        }
        return 0;

    case WM_DESTROY: {
        NOTIFYICONDATAW nid = {};
        nid.cbSize = sizeof(nid);
        nid.hWnd = hwnd;
        nid.uID = TRAY_ICON_ID;
        Shell_NotifyIconW(NIM_DELETE, &nid);
        if (g_currentIcon) {
            DestroyIcon(g_currentIcon);
            g_currentIcon = NULL;
        }
        PostQuitMessage(0);
        return 0;
    }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static DWORD WINAPI WorkerThreadProc(LPVOID) {
    HANDLE handles[2] = {g_stopEvent, g_rescanEvent};
    DWORD lastPoll = 0;
    bool wasWired = false;
    bool dockCharging = false;

    while (g_running.load()) {
        // 1. Instant detection for USB cable plug / unplug (PID_007A)
        bool wiredNow = IsWiredMouseConnected();
        if (wiredNow != wasWired) {
            wasWired = wiredNow;
            g_isCharging = wiredNow || dockCharging;
            lastPoll = 0; // Force immediate battery read
        }

        // 2. Poll every 2s on wireless/dock (to catch dock fast), or 15s on cable
        DWORD pollInterval = wiredNow ? POLL_INTERVAL_MS : 2000;
        DWORD now = GetTickCount();
        if (lastPoll == 0 || (now - lastPoll) >= pollInterval) {
            bool chg = wiredNow;
            int pct = ReadRazerBatteryStatus(&chg);
            if (pct >= 0) {
                g_lastPercent = pct;
                if (g_displayedPercent < 0) {
                    g_displayedPercent = pct;
                }
            }
            if (!wiredNow) {
                dockCharging = chg; // Keep Dock charging state from cmd 0x84
            } else {
                dockCharging = false;
            }
            g_isCharging = wiredNow || dockCharging;
            lastPoll = now;
        }

        int displayPct = g_displayedPercent;
        DWORD waitTime = 500;

        if (g_isCharging) {
            int steps[] = {20, 40, 60, 80, 100};
            displayPct = steps[g_animStep % 5];
            g_animStep++;
            waitTime = 500;
        } else if (g_lastPercent >= 0 && g_displayedPercent != g_lastPercent) {
            if (g_displayedPercent < g_lastPercent) {
                g_displayedPercent += 2;
                if (g_displayedPercent > g_lastPercent) g_displayedPercent = g_lastPercent;
            } else {
                g_displayedPercent -= 2;
                if (g_displayedPercent < g_lastPercent) g_displayedPercent = g_lastPercent;
            }
            displayPct = g_displayedPercent;
            waitTime = 80;
        }

        if (g_trayHwnd) {
            PostMessageW(g_trayHwnd, WM_UPDATE_BATTERY, (WPARAM)g_lastPercent, (LPARAM)displayPct);
        }

        DWORD wait = WaitForMultipleObjects(2, handles, FALSE, waitTime);
        if (wait == WAIT_OBJECT_0) {
            break;
        } else if (wait == WAIT_OBJECT_0 + 1) {
            lastPoll = 0;
        }
    }
    return 0;
}

static DWORD WINAPI TrayThreadProc(LPVOID) {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = TrayWndProc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.lpszClassName = L"RazerViperBatteryTrayWnd";
    RegisterClassW(&wc);

    g_trayHwnd = CreateWindowExW(
        0, wc.lpszClassName, L"RazerViperBattery", 0,
        0, 0, 0, 0, HWND_MESSAGE, NULL, wc.hInstance, NULL
    );

    if (g_trayHwnd) {
        g_currentIcon = CreateBatteryIcon(-1);
        NOTIFYICONDATAW nid = {};
        nid.cbSize = sizeof(nid);
        nid.hWnd = g_trayHwnd;
        nid.uID = TRAY_ICON_ID;
        nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
        nid.uCallbackMessage = WM_TRAY_CALLBACK;
        nid.hIcon = g_currentIcon;
        StringCchCopyW(nid.szTip, ARRAYSIZE(nid.szTip), L"Razer Viper Ultimate \u2014 reading...");
        Shell_NotifyIconW(NIM_ADD, &nid);

        MSG msg;
        while (GetMessageW(&msg, NULL, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    g_trayHwnd = NULL;
    return 0;
}

BOOL WhTool_ModInit() {
    g_running.store(true);
    g_stopEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    g_rescanEvent = CreateEventW(NULL, FALSE, FALSE, NULL);

    g_trayThread = CreateThread(NULL, 0, TrayThreadProc, NULL, 0, NULL);
    Sleep(100);
    g_workerThread = CreateThread(NULL, 0, WorkerThreadProc, NULL, 0, NULL);
    return TRUE;
}

void WhTool_ModUninit() {
    g_running.store(false);
    if (g_stopEvent) SetEvent(g_stopEvent);

    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 3000);
        CloseHandle(g_workerThread);
        g_workerThread = NULL;
    }

    if (g_trayHwnd) {
        PostMessageW(g_trayHwnd, WM_CLOSE, 0, 0);
    }

    if (g_trayThread) {
        WaitForSingleObject(g_trayThread, 3000);
        CloseHandle(g_trayThread);
        g_trayThread = NULL;
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = NULL;
    }
    if (g_rescanEvent) {
        CloseHandle(g_rescanEvent);
        g_rescanEvent = NULL;
    }
}

void WhTool_ModSettingsChanged() {}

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
    bool isService = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0) {
            isService = true;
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

    if (isService) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            return FALSE;
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            CloseHandle(g_toolModProcessMutex);
            return FALSE;
        }

        if (!WhTool_ModInit()) {
            CloseHandle(g_toolModProcessMutex);
            return FALSE;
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

    WCHAR commandLine[MAX_PATH + 256];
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
        LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles,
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
        Wh_Log(L"CreateProcessInternalW failed");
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

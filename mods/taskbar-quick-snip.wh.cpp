// ==WindhawkMod==
// @id              taskbar-quick-snip
// @name            Taskbar Quick Snip
// @description     Opens the native Windows screen snipping overlay with one click on a taskbar notification icon.
// @version         0.1.6
// @author          Ali Al-Ojeely
// @github          https://github.com/AliAl-ojeely
// @include         windhawk.exe
// @compilerOptions -lshell32 -luser32 -lgdi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Quick Snip

![Taskbar Quick Snip on Windows 10](https://raw.githubusercontent.com/AliAl-ojeely/taskbar-quick-snip/main/docs/screenshot.png)

Click the white scissors icon in the taskbar notification area to launch the built-in
Windows screen snipping overlay (Win+Shift+S). Keyboard activation of the notification
icon is supported too.

Tested on Windows 10. Intended for Windows 10 version 1809 and later.
Windows 11 compatibility has not been verified. The Windows screen snipping
component and its normal keyboard shortcut must be available. On Windows 10,
the overlay is provided by Snip & Sketch.
A light taskbar can make the white icon difficult to see. If the foreground
application is elevated, Windows may block synthetic keyboard input.

If the icon is in the overflow menu, drag it to the visible notification
area or enable it in Windows taskbar settings. Windows controls its position.
This mod does not insert an independent button among pinned applications.

It does not capture or store images itself, intercept keys, change registry
settings, or replace Snipping Tool. Disabling the mod removes its icon.
It runs separately from Explorer and supports the main notification area.

## How it differs from Taskbar Snipper

[Taskbar Snipper](https://windhawk.net/mods/taskbar-snipper) provides its own
capture, annotation and recording tools integrated into the Windows 11 taskbar.
Taskbar Quick Snip is a lightweight notification-area shortcut to the native
Windows capture overlay, with Windows 10 as the primary target.
It does not replace the capture engine or take over existing keyboard shortcuts.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <shellapi.h>
#include <cstdint>
#include <cwchar>

namespace {

constexpr wchar_t kWindowClass[] = L"Windhawk.TaskbarQuickSnip.Notification.1";
constexpr UINT kTrayCallback = WM_APP + 0x150;
constexpr UINT_PTR kRetryTimer = 1;
constexpr UINT_PTR kCaptureTimer = 2;
constexpr UINT kIconId = 1;
constexpr GUID kIconGuid = {0xb7f82634, 0x30d6, 0x4ce6,
                           {0x8e, 0x99, 0x95, 0xf3, 0x74, 0xd4, 0x42, 0x88}};
constexpr UINT kCaptureDelayMs = 120;
constexpr UINT kDuplicateActivationMs = 500;
constexpr UINT kModifierTimeoutMs = 1500;
constexpr UINT kIconRetryMs = 1500;
constexpr int kIconRetryLimit = 40;

HANDLE g_stopEvent = nullptr;
HANDLE g_workerThread = nullptr;

// Accessed only on the worker thread, including its window procedure.
struct TrayState {
    UINT taskbarCreatedMessage = 0;
    HICON icon = nullptr;
    bool iconAdded = false;
    bool version4 = false;
    bool capturePending = false;
    int iconRetryCount = 0;
    ULONGLONG lastRequest = 0;
    ULONGLONG requestStart = 0;
};
TrayState g_tray;

bool IsStopping() {
    return WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0;
}

bool IsInsideStroke(double x, double y, double ax, double ay,
                    double bx, double by, double radius) {
    double dx = bx - ax, dy = by - ay;
    double len2 = dx * dx + dy * dy;
    if (len2 <= 0.0001) {
        double ex = x - ax, ey = y - ay;
        return ex * ex + ey * ey <= radius * radius;
    }
    double t = ((x - ax) * dx + (y - ay) * dy) / len2;
    if (t < 0.0) {
        t = 0.0;
    }
    if (t > 1.0) {
        t = 1.0;
    }
    double ex = x - (ax + t * dx), ey = y - (ay + t * dy);
    return ex * ex + ey * ey <= radius * radius;
}

bool IsInsideRing(double x, double y, double cx, double cy,
                  double innerRadius, double outerRadius) {
    double dx = x - cx, dy = y - cy;
    double d2 = dx * dx + dy * dy;
    return d2 >= innerRadius * innerRadius && d2 <= outerRadius * outerRadius;
}

bool IsInsideScissors(double x, double y) {
    // Fill the tray icon canvas with the glyph instead of leaving
    // a large transparent margin. Keep the original proportions.
    constexpr double kGlyphScale = 1.65;
    x = (x - 16.0) / kGlyphScale + 15.75;
    y = (y - 16.0) / kGlyphScale + 16.0;
    bool loopTop = IsInsideRing(x, y, 11.2, 12.2, 1.45, 3.25);
    bool loopBottom = IsInsideRing(x, y, 11.2, 19.8, 1.45, 3.25);
    bool pivot = IsInsideStroke(x, y, 14.2, 16.0, 14.2, 16.0, 1.25);
    bool bladeUp = IsInsideStroke(x, y, 14.5, 15.7, 22.4, 8.7, 1.25);
    bool bladeDown = IsInsideStroke(x, y, 14.5, 16.3, 22.4, 23.3, 1.25);
    bool handleUp = IsInsideStroke(x, y, 13.0, 14.1, 15.2, 15.5, 1.0);
    bool handleDown = IsInsideStroke(x, y, 13.0, 17.9, 15.2, 16.5, 1.0);
    return loopTop || loopBottom || pivot || bladeUp || bladeDown ||
           handleUp || handleDown;
}

// Generate a simple white scissors icon with a transparent background.
HICON CreateCaptureIcon() {
    constexpr int kIconSize = 32;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = kIconSize;
    info.bmiHeader.biHeight = -kIconSize;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;

    void* pixels = nullptr;
    HBITMAP color = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS,
                                     &pixels, nullptr, 0);
    if (!color || !pixels) {
        if (color) {
            DeleteObject(color);
        }
        return nullptr;
    }

    auto* iconPixels = static_cast<uint32_t*>(pixels);
    // Monochrome AND masks use word-aligned rows. A 32-pixel row is 4 bytes.
    constexpr int kMaskStride = kIconSize / 8;
    BYTE maskBits[kIconSize * kMaskStride]{};

    constexpr int kSamplesPerAxis = 4;
    constexpr int kSampleCount = kSamplesPerAxis * kSamplesPerAxis;
    for (int y = 0; y < kIconSize; ++y) {
        for (int x = 0; x < kIconSize; ++x) {
            int coveredSamples = 0;
            for (int sy = 0; sy < kSamplesPerAxis; ++sy) {
                for (int sx = 0; sx < kSamplesPerAxis; ++sx) {
                    double px = x + (sx + 0.5) / kSamplesPerAxis;
                    double py = y + (sy + 0.5) / kSamplesPerAxis;
                    if (IsInsideScissors(px, py)) {
                        ++coveredSamples;
                    }
                }
            }

            if (!coveredSamples) {
                iconPixels[y * kIconSize + x] = 0u;
                maskBits[y * kMaskStride + x / 8] |= static_cast<BYTE>(0x80 >> (x % 8));
                continue;
            }

            const auto alpha = static_cast<uint32_t>(
                (255 * coveredSamples + kSampleCount / 2) / kSampleCount);
            iconPixels[y * kIconSize + x] = (alpha << 24) | 0x00ffffffu;
        }
    }

    HBITMAP mask = CreateBitmap(kIconSize, kIconSize, 1, 1, maskBits);
    HICON result = nullptr;
    if (mask) {
        ICONINFO iconInfo{};
        iconInfo.fIcon = TRUE;
        iconInfo.hbmMask = mask;
        iconInfo.hbmColor = color;
        result = CreateIconIndirect(&iconInfo);
        DeleteObject(mask);
    }
    DeleteObject(color);
    return result;
}

NOTIFYICONDATAW MakeIconData(HWND hwnd) {
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = hwnd;
    data.uID = kIconId;
    data.uFlags = NIF_GUID;
    data.guidItem = kIconGuid;
    return data;
}

void AddIcon(HWND hwnd) {
    if (g_tray.iconAdded || !g_tray.icon || IsStopping()) {
        return;
    }

    auto data = MakeIconData(hwnd);
    data.uFlags |= NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_SHOWTIP;
    data.hIcon = g_tray.icon;
    data.uCallbackMessage = kTrayCallback;
    lstrcpynW(data.szTip, L"Quick Snip - Capture screen", ARRAYSIZE(data.szTip));
    if (!Shell_NotifyIconW(NIM_ADD, &data)) {
        return;
    }

    g_tray.iconAdded = true;
    g_tray.iconRetryCount = 0;
    KillTimer(hwnd, kRetryTimer);
    data.uVersion = NOTIFYICON_VERSION_4;
    g_tray.version4 = !!Shell_NotifyIconW(NIM_SETVERSION, &data);
    Wh_Log(L"Notification icon added (version 4: %d)", g_tray.version4);
}

void AddIconOrRetry(HWND hwnd) {
    g_tray.iconRetryCount = 0;
    AddIcon(hwnd);
    if (!g_tray.iconAdded && g_tray.icon && !IsStopping() &&
        !SetTimer(hwnd, kRetryTimer, kIconRetryMs, nullptr)) {
        Wh_Log(L"Could not start icon retry timer");
    }
}

void RemoveIcon(HWND hwnd) {
    if (!g_tray.iconAdded) {
        return;
    }
    auto data = MakeIconData(hwnd);
    if (!Shell_NotifyIconW(NIM_DELETE, &data)) {
        Wh_Log(L"Notification icon removal failed (the taskbar may be gone)");
    }
    g_tray.iconAdded = false;
    g_tray.version4 = false;
}

bool IsKeyDown(int virtualKey) {
    return (GetAsyncKeyState(virtualKey) & 0x8000) != 0;
}

bool CaptureKeysHeld() {
    return IsKeyDown(VK_LWIN) || IsKeyDown(VK_RWIN) || IsKeyDown(VK_SHIFT) ||
           IsKeyDown(VK_CONTROL) || IsKeyDown(VK_MENU) || IsKeyDown('S');
}

INPUT MakeKeyInput(WORD virtualKey, bool keyUp) {
    INPUT input{};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = virtualKey;
    if (keyUp) {
        input.ki.dwFlags |= KEYEVENTF_KEYUP;
    }
    if (virtualKey == VK_LWIN) {
        input.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
    }
    return input;
}

void ReleasePartiallySentKeys(UINT sent) {
    // Only release keys whose synthetic down event was sent without its up event.
    INPUT release[3]{};
    UINT count = 0;
    if (sent == 3) {
        release[count++] = MakeKeyInput('S', true);
    }
    if (sent >= 2 && sent < 5) {
        release[count++] = MakeKeyInput(VK_LSHIFT, true);
    }
    if (sent >= 1 && sent < 6) {
        release[count++] = MakeKeyInput(VK_LWIN, true);
    }
    if (count && SendInput(count, release, sizeof(INPUT)) != count) {
        Wh_Log(L"Could not release all partially sent shortcut keys");
    }
}

void LaunchSnip() {
    INPUT keys[] = {MakeKeyInput(VK_LWIN, false), MakeKeyInput(VK_LSHIFT, false),
                    MakeKeyInput('S', false), MakeKeyInput('S', true),
                    MakeKeyInput(VK_LSHIFT, true), MakeKeyInput(VK_LWIN, true)};
    constexpr UINT count = ARRAYSIZE(keys);
    const UINT sent = SendInput(count, keys, sizeof(INPUT));
    if (sent == count) {
        Wh_Log(L"Native screen snip shortcut sent");
        return;
    }
    const DWORD error = GetLastError();
    ReleasePartiallySentKeys(sent);
    Wh_Log(L"SendInput inserted %u/%u events (error %lu)", sent, count, error);
}

void CancelCapture(HWND hwnd) {
    KillTimer(hwnd, kCaptureTimer);
    g_tray.capturePending = false;
}

void ScheduleCapture(HWND hwnd) {
    if (IsStopping()) {
        return;
    }
    const ULONGLONG now = GetTickCount64();
    // Some shells report mouse-up and NIN_SELECT for the same activation.
    if (g_tray.capturePending ||
        (g_tray.lastRequest && now - g_tray.lastRequest < kDuplicateActivationMs)) {
        return;
    }
    // Let the tray complete its own mouse/keyboard handling first.
    if (!SetTimer(hwnd, kCaptureTimer, kCaptureDelayMs, nullptr)) {
        Wh_Log(L"Could not schedule screen snip");
        return;
    }
    g_tray.capturePending = true;
    g_tray.lastRequest = now;
    g_tray.requestStart = now;
}

void OnCaptureTimer(HWND hwnd) {
    // KillTimer does not remove already queued WM_TIMER messages.
    if (!g_tray.capturePending || IsStopping()) {
        CancelCapture(hwnd);
        return;
    }
    // Never forcibly release modifiers held by the user.
    if (CaptureKeysHeld()) {
        if (GetTickCount64() - g_tray.requestStart < kModifierTimeoutMs) {
            return;
        }
        Wh_Log(L"Capture skipped: keyboard modifiers still held");
        CancelCapture(hwnd);
        return;
    }
    CancelCapture(hwnd);
    LaunchSnip();
}

void OnTrayCallback(HWND hwnd, LPARAM lp) {
    // This window owns just one GUID-based notification icon.
    if (!g_tray.iconAdded) {
        return;
    }
    const UINT event = g_tray.version4 ? LOWORD(lp) : static_cast<UINT>(lp);
    if (event == WM_LBUTTONUP || event == NIN_SELECT || event == NIN_KEYSELECT) {
        ScheduleCapture(hwnd);
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) {
    if (g_tray.taskbarCreatedMessage && message == g_tray.taskbarCreatedMessage) {
        // The shell has lost its previous notification icons.
        g_tray.iconAdded = false;
        g_tray.version4 = false;
        AddIconOrRetry(hwnd);
        return 0;
    }

    switch (message) {
        case kTrayCallback:
            OnTrayCallback(hwnd, lp);
            return 0;
        case WM_TIMER:
            if (wp == kRetryTimer) {
                AddIcon(hwnd);
                if (!g_tray.iconAdded &&
                    ++g_tray.iconRetryCount >= kIconRetryLimit) {
                    KillTimer(hwnd, kRetryTimer);
                    Wh_Log(L"Tray unavailable; waiting for TaskbarCreated");
                }
                return 0;
            }
            if (wp == kCaptureTimer) {
                OnCaptureTimer(hwnd);
                return 0;
            }
            break;
        case WM_CLOSE:
            // Lifetime is controlled by Windhawk, not by window messages.
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}

void RunMessageLoop() {
    while (!IsStopping()) {
        DWORD result = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE,
                                                INFINITE, QS_ALLINPUT);
        if (result == WAIT_OBJECT_0) {
            return;
        }
        if (result != WAIT_OBJECT_0 + 1) {
            Wh_Log(L"Message wait failed (result %lu, error %lu)", result, GetLastError());
            return;
        }
        MSG message{};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT || IsStopping()) {
                return;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
}

DWORD WINAPI WorkerThread(void*) {
    if (IsStopping()) {
        return 0;
    }

    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            kWindowClass, &module)) {
        Wh_Log(L"Cannot find mod module: %lu", GetLastError());
        return 0;
    }
    g_tray.taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
    if (!g_tray.taskbarCreatedMessage) {
        Wh_Log(L"RegisterWindowMessage failed: %lu", GetLastError());
        return 0;
    }

    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = module;
    windowClass.lpszClassName = kWindowClass;
    if (!RegisterClassW(&windowClass)) {
        Wh_Log(L"RegisterClass failed: %lu", GetLastError());
        return 0;
    }

    // A hidden top-level window receives the TaskbarCreated broadcast.
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                               kWindowClass, L"Taskbar Quick Snip", WS_POPUP,
                               0, 0, 0, 0, nullptr, nullptr, module, nullptr);
    if (!hwnd) {
        Wh_Log(L"CreateWindow failed: %lu", GetLastError());
        UnregisterClassW(kWindowClass, module);
        return 0;
    }

    g_tray.icon = CreateCaptureIcon();
    if (g_tray.icon) {
        AddIconOrRetry(hwnd);
        RunMessageLoop();
    } else {
        Wh_Log(L"Could not create capture icon");
    }

    // All window, timer and icon operations stay on the owning thread.
    CancelCapture(hwnd);
    KillTimer(hwnd, kRetryTimer);
    RemoveIcon(hwnd);
    DestroyWindow(hwnd);
    UnregisterClassW(kWindowClass, module);
    if (g_tray.icon) {
        DestroyIcon(g_tray.icon);
    }
    g_tray = {};
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        Wh_Log(L"CreateEvent failed: %lu", GetLastError());
        return FALSE;
    }
    g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed: %lu", GetLastError());
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

// No user settings; required by the Windhawk 1.7 tool launcher.
void WhTool_ModSettingsChanged() {}

void WhTool_ModUninit() {
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_workerThread) {
        // Wait until the worker and its window procedure have stopped before
        // Windhawk unloads the mod DLL.
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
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

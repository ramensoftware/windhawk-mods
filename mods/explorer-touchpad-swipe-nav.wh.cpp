// ==WindhawkMod==
// @id              explorer-touchpad-swipe-nav
// @name            Explorer Touchpad Swipe Navigation
// @description     Swipe left/right on the precision touchpad to go Back / Forward in File Explorer
// @version         1.0
// @author          Megz
// @github          https://github.com/mmmmegzzzzz
// @include         windhawk.exe
// @compilerOptions -lhid
// ==/WindhawkMod==

// Licensed under the GNU General Public License v3.0. The touchpad reading
// code is adapted from the "Three Finger Drag" mod by rodrigothomazi.

// ==WindhawkModReadme==
/*
# Explorer Touchpad Swipe Navigation

Swipe sideways on your precision touchpad to go **Back** and **Forward** in File Explorer, just like in Chrome, Edge and macOS.

Windows has no built-in two-finger swipe for this in File Explorer, and the three-finger one needs a gesture you may already use for something else. This mod adds it.

## Usage

Place the mouse pointer over a File Explorer window and swipe sideways with two fingers:

* Fingers moving **right** → **Back**
* Fingers moving **left** → **Forward**

The swipe only works over File Explorer windows. Other programs, such as browsers, keep handling their own gestures.

## Settings

* **Number of fingers**: 2 (default), 3 or 4. For 3 or 4 fingers, set the matching swipe in *Settings → Bluetooth & devices → Touchpad* to **Nothing**, otherwise Windows reacts to it as well.
* **Swipe distance**: how far the fingers must travel sideways, as a percentage of the touchpad width. Lower is more sensitive. Default: 15.
* **Invert direction**: swap Back and Forward.

## Requirements

* A **precision touchpad** (check in *Settings → Bluetooth & devices → Touchpad*).
* A recent version of Windhawk, since this is a tool mod.

## How it works

The mod runs in its own dedicated process and reads the touchpad as raw HID input, so it doesn't inject into Explorer or depend on how Explorer receives the touchpad. When a swipe is detected over a File Explorer window, that window is sent the standard browser Back/Forward command, the same one the mouse side buttons and `Alt+Left` / `Alt+Right` trigger.

## Notes

* The regular two-finger scrolling of Windows is not blocked. In File Explorer's **List** view (and in Details views wider than the window), a sideways scroll is also a swipe and will navigate to the previous or next folder. If you use those views, set *Number of fingers* to 3.
* If you also use the "GPU-accelerated Explorer view" mod with its touchpad swipe navigation option enabled, keep only one of the two on, otherwise a single swipe may navigate twice.
* If nothing happens, open the mod's *Advanced* tab in Windhawk, set *Debug logging* to *Detailed debug logs*, and check the log. You should see `Listening to the touchpad` and `Fingers down: 2` when you touch the touchpad. If you do, try a lower swipe distance.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- fingers: 2
  $name: Number of fingers
  $description: 2, 3 or 4. For 3 or 4, set the matching swipe in Windows touchpad settings to "Nothing" so Windows doesn't react too.
- distance: 15
  $name: Swipe distance (% of touchpad width)
  $description: How far the fingers must travel sideways. Lower = more sensitive.
- invert: false
  $name: Invert direction
  $description: By default, fingers moving right = Back (like browsers).
*/
// ==/WindhawkModSettings==

// The touchpad is read as raw HID input (like the "Three Finger Drag" mod
// does), in a dedicated tool mod process, so it doesn't depend on how Explorer
// receives the touchpad. When a swipe is detected and the window under the
// cursor is a File Explorer window, it gets a browser Back/Forward command.

#include <windows.h>
#include <hidusage.h>
#include <hidpi.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <map>
#include <vector>

struct {
    std::atomic<int> fingers{2};
    std::atomic<int> distance{15};
    std::atomic<bool> invert{false};
} g_settings;

constexpr int kMaxFingers = 4;

constexpr USAGE kPageGeneric = 0x01;
constexpr USAGE kUsageX = 0x30;
constexpr USAGE kUsageY = 0x31;
constexpr USAGE kPageDigitizer = 0x0D;
constexpr USAGE kUsageTouchPad = 0x05;
constexpr USAGE kUsageTipSwitch = 0x42;
constexpr USAGE kUsageConfidence = 0x47;
constexpr USAGE kUsageContactId = 0x51;
constexpr USAGE kUsageContactCount = 0x54;

constexpr WCHAR kWindowClassName[] = L"Windhawk_TouchpadSwipeNav_" WH_MOD_ID;

HANDLE g_thread;
DWORD g_threadId;
HANDLE g_readyEvent;
HWND g_hWnd;

struct Device {
    bool valid;
    std::vector<BYTE> preparsed;
    std::vector<USHORT> fingerCollections;
    bool hasContactCount;
    USHORT contactCountCollection;
    // Whether the device reports the Confidence usage (palm/thumb rejection).
    bool hasConfidence;
    double rangeX;
    double rangeY;
    double physX;
    double physY;
};

std::map<HANDLE, Device> g_devices;

struct Contact {
    ULONG id;
    LONG x;
    LONG y;
    bool tip;
};

std::vector<Contact> g_frame;
ULONG g_frameExpected;

void LoadSettings() {
    g_settings.fingers = std::clamp(Wh_GetIntSetting(L"fingers"), 2, 4);
    g_settings.distance = std::clamp(Wh_GetIntSetting(L"distance"), 3, 90);
    g_settings.invert = Wh_GetIntSetting(L"invert") != 0;
}

// The swipe itself.

void TriggerSwipe(bool fingersMovedRight) {
    bool back = fingersMovedRight;
    if (g_settings.invert) {
        back = !back;
    }

    POINT pt;
    if (!GetCursorPos(&pt)) {
        return;
    }

    HWND hWnd = WindowFromPoint(pt);
    HWND hRootWnd = hWnd ? GetAncestor(hWnd, GA_ROOT) : nullptr;
    WCHAR className[64] = L"";
    if (hRootWnd) {
        GetClassName(hRootWnd, className, ARRAYSIZE(className));
    }

    Wh_Log(L"Swipe %s over window of class %s", back ? L"BACK" : L"FORWARD",
           className);

    if (!hRootWnd || wcscmp(className, L"CabinetWClass") != 0) {
        return;
    }

    WORD command =
        back ? APPCOMMAND_BROWSER_BACKWARD : APPCOMMAND_BROWSER_FORWARD;
    PostMessage(hRootWnd, WM_APPCOMMAND, (WPARAM)hRootWnd,
                MAKELPARAM(0, command));
}

// Positions are fractions of the touchpad's width on both axes.
void OnFrame(int count, DWORD idsKey, double u, double v) {
    static bool tracking;
    static bool fired;
    static DWORD key;
    static double startU;
    static double startV;
    static int lastCount = -1;

    if (count != lastCount) {
        Wh_Log(L"Fingers down: %d", count);
    }
    lastCount = count;

    if (count != g_settings.fingers) {
        tracking = false;
        fired = false;
        return;
    }

    if (!tracking || idsKey != key) {
        tracking = true;
        fired = false;
        key = idsKey;
        startU = u;
        startV = v;
        return;
    }

    if (fired) {
        return;
    }

    double dx = u - startU;
    double dy = v - startV;
    double need = g_settings.distance / 100.0;
    if (std::fabs(dx) >= need && std::fabs(dx) > 2 * std::fabs(dy)) {
        fired = true;
        TriggerSwipe(dx > 0);
    }
}

void ProcessFrame(const Device& dev) {
    int count = 0;
    ULONG ids[kMaxFingers]{};
    double x = 0;
    double y = 0;
    for (const Contact& contact : g_frame) {
        if (!contact.tip) {
            continue;
        }

        if (count < kMaxFingers) {
            ids[count] = contact.id;
        }
        x += contact.x;
        y += contact.y;
        count++;
    }

    double u = 0;
    double v = 0;
    if (count) {
        bool physical = dev.physX > 0 && dev.physY > 0;
        double unitX = physical ? dev.physX / dev.rangeX : 1.0;
        double unitY = physical ? dev.physY / dev.rangeY : 1.0;
        double width = physical ? dev.physX : dev.rangeX;
        u = x / count * unitX / width;
        v = y / count * unitY / width;
    }

    int keyed = std::min(count, kMaxFingers);
    std::sort(ids, ids + keyed);
    DWORD idsKey = 0;
    for (int i = 0; i < keyed; i++) {
        idsKey = (idsKey << 6) | (ids[i] & 0x3F);
    }

    OnFrame(count, idsKey, u, v);
}

// Reading the touchpad.

double LogicalRange(const HIDP_VALUE_CAPS& caps) {
    LONGLONG min = caps.LogicalMin;
    LONGLONG max = caps.LogicalMax;
    if (max <= min && caps.BitSize > 0 && caps.BitSize <= 32) {
        min = 0;
        max = (1LL << caps.BitSize) - 1;
    }
    return (double)(max - min);
}

double PhysicalRange(const HIDP_VALUE_CAPS& caps) {
    LONGLONG range = (LONGLONG)caps.PhysicalMax - caps.PhysicalMin;
    return range > 0 ? (double)range : 0;
}

const Device* GetDevice(HANDLE hDevice) {
    auto it = g_devices.find(hDevice);
    if (it != g_devices.end()) {
        return it->second.valid ? &it->second : nullptr;
    }

    Device& dev = g_devices[hDevice];

    UINT size = 0;
    if (GetRawInputDeviceInfo(hDevice, RIDI_PREPARSEDDATA, nullptr, &size) !=
            0 ||
        !size) {
        return nullptr;
    }

    dev.preparsed.resize(size);
    if (GetRawInputDeviceInfo(hDevice, RIDI_PREPARSEDDATA,
                              dev.preparsed.data(), &size) == (UINT)-1) {
        return nullptr;
    }

    auto preparsed = (PHIDP_PREPARSED_DATA)dev.preparsed.data();
    HIDP_CAPS caps;
    if (HidP_GetCaps(preparsed, &caps) != HIDP_STATUS_SUCCESS) {
        return nullptr;
    }

    USHORT valueCapsCount = caps.NumberInputValueCaps;
    std::vector<HIDP_VALUE_CAPS> valueCaps(valueCapsCount);
    if (!valueCapsCount ||
        HidP_GetValueCaps(HidP_Input, valueCaps.data(), &valueCapsCount,
                          preparsed) != HIDP_STATUS_SUCCESS) {
        return nullptr;
    }

    for (USHORT i = 0; i < valueCapsCount; i++) {
        const HIDP_VALUE_CAPS& vc = valueCaps[i];
        USAGE usage = vc.IsRange ? vc.Range.UsageMin : vc.NotRange.Usage;

        if (vc.UsagePage == kPageDigitizer && usage == kUsageContactCount) {
            dev.hasContactCount = true;
            dev.contactCountCollection = vc.LinkCollection;
        } else if (vc.UsagePage == kPageGeneric && usage == kUsageX) {
            if (std::find(dev.fingerCollections.begin(),
                          dev.fingerCollections.end(),
                          vc.LinkCollection) == dev.fingerCollections.end()) {
                dev.fingerCollections.push_back(vc.LinkCollection);
            }
            if (!dev.rangeX) {
                dev.rangeX = LogicalRange(vc);
                dev.physX = PhysicalRange(vc);
            }
        } else if (vc.UsagePage == kPageGeneric && usage == kUsageY) {
            if (!dev.rangeY) {
                dev.rangeY = LogicalRange(vc);
                dev.physY = PhysicalRange(vc);
            }
        }
    }

    // Confidence is a one-bit usage, so it shows up in the button caps. Only
    // filter on it when the device declares it, so touchpads that don't report
    // it keep working.
    USHORT buttonCapsCount = caps.NumberInputButtonCaps;
    std::vector<HIDP_BUTTON_CAPS> buttonCaps(buttonCapsCount);
    if (buttonCapsCount &&
        HidP_GetButtonCaps(HidP_Input, buttonCaps.data(), &buttonCapsCount,
                           preparsed) == HIDP_STATUS_SUCCESS) {
        for (USHORT i = 0; i < buttonCapsCount; i++) {
            const HIDP_BUTTON_CAPS& bc = buttonCaps[i];
            USAGE lo = bc.IsRange ? bc.Range.UsageMin : bc.NotRange.Usage;
            USAGE hi = bc.IsRange ? bc.Range.UsageMax : bc.NotRange.Usage;
            if (bc.UsagePage == kPageDigitizer && kUsageConfidence >= lo &&
                kUsageConfidence <= hi) {
                dev.hasConfidence = true;
            }
        }
    }

    dev.valid =
        !dev.fingerCollections.empty() && dev.rangeX > 0 && dev.rangeY > 0;

    Wh_Log(L"Touchpad device %p: valid=%d, slots=%u, contact count=%d, "
           L"confidence=%d",
           hDevice, dev.valid, (UINT)dev.fingerCollections.size(),
           dev.hasContactCount, dev.hasConfidence);

    return dev.valid ? &dev : nullptr;
}

void OnReport(const Device& dev, PCHAR report, ULONG length) {
    auto preparsed = (PHIDP_PREPARSED_DATA)dev.preparsed.data();

    if (dev.hasContactCount) {
        ULONG count = 0;
        if (HidP_GetUsageValue(HidP_Input, kPageDigitizer,
                               dev.contactCountCollection, kUsageContactCount,
                               &count, preparsed, report,
                               length) == HIDP_STATUS_SUCCESS &&
            count > 0) {
            g_frame.clear();
            g_frameExpected = count;
        }

        if (!g_frameExpected) {
            return;
        }
    }

    for (USHORT collection : dev.fingerCollections) {
        ULONG x;
        ULONG y;
        if (HidP_GetUsageValue(HidP_Input, kPageGeneric, collection, kUsageX,
                               &x, preparsed, report,
                               length) != HIDP_STATUS_SUCCESS ||
            HidP_GetUsageValue(HidP_Input, kPageGeneric, collection, kUsageY,
                               &y, preparsed, report,
                               length) != HIDP_STATUS_SUCCESS) {
            continue;
        }

        ULONG id = collection;
        HidP_GetUsageValue(HidP_Input, kPageDigitizer, collection,
                           kUsageContactId, &id, preparsed, report, length);

        bool tip = false;
        USAGE usages[16];
        ULONG usageCount = ARRAYSIZE(usages);
        if (HidP_GetUsages(HidP_Input, kPageDigitizer, collection, usages,
                           &usageCount, preparsed, report,
                           length) == HIDP_STATUS_SUCCESS) {
            USAGE* end = usages + usageCount;
            tip = std::find(usages, end, kUsageTipSwitch) != end;

            // Palms and other non-finger contacts have Tip Switch set but
            // Confidence cleared. Windows ignores them, so do the same.
            if (tip && dev.hasConfidence) {
                tip = std::find(usages, end, kUsageConfidence) != end;
            }
        }

        g_frame.push_back({id, (LONG)x, (LONG)y, tip});
    }

    if (!dev.hasContactCount || g_frame.size() >= g_frameExpected) {
        ProcessFrame(dev);
        g_frame.clear();
        g_frameExpected = 0;
    }
}

void OnRawInput(HRAWINPUT hRawInput) {
    UINT size = 0;
    if (GetRawInputData(hRawInput, RID_INPUT, nullptr, &size,
                        sizeof(RAWINPUTHEADER)) != 0 ||
        !size) {
        return;
    }

    static std::vector<BYTE> buffer;
    buffer.resize(size);
    if (GetRawInputData(hRawInput, RID_INPUT, buffer.data(), &size,
                        sizeof(RAWINPUTHEADER)) == (UINT)-1) {
        return;
    }

    const RAWINPUT* raw = (const RAWINPUT*)buffer.data();
    if (raw->header.dwType != RIM_TYPEHID) {
        return;
    }

    const Device* dev = GetDevice(raw->header.hDevice);
    if (!dev) {
        return;
    }

    const RAWHID& hid = raw->data.hid;
    for (DWORD i = 0; i < hid.dwCount; i++) {
        OnReport(*dev, (PCHAR)hid.bRawData + i * hid.dwSizeHid, hid.dwSizeHid);
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_INPUT:
            OnRawInput((HRAWINPUT)lParam);
            break;

        case WM_INPUT_DEVICE_CHANGE:
            g_devices.erase((HANDLE)lParam);
            g_frame.clear();
            g_frameExpected = 0;
            return 0;
    }

    return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

DWORD WINAPI WorkerThread(LPVOID) {
    HINSTANCE hInstance = nullptr;
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      (LPCWSTR)&WndProc, &hInstance);

    WNDCLASS wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = kWindowClassName;
    if (!RegisterClass(&wc)) {
        Wh_Log(L"RegisterClass error: %u", GetLastError());
        SetEvent(g_readyEvent);
        return 1;
    }

    // A hidden top level window, since raw input in the background isn't
    // reliably delivered to a message-only one.
    g_hWnd = CreateWindowEx(WS_EX_TOOLWINDOW, kWindowClassName, nullptr,
                            WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, hInstance,
                            nullptr);
    SetEvent(g_readyEvent);

    if (!g_hWnd) {
        Wh_Log(L"CreateWindowEx error: %u", GetLastError());
        UnregisterClass(kWindowClassName, hInstance);
        return 1;
    }

    RAWINPUTDEVICE rid{
        .usUsagePage = kPageDigitizer,
        .usUsage = kUsageTouchPad,
        .dwFlags = RIDEV_INPUTSINK | RIDEV_DEVNOTIFY,
        .hwndTarget = g_hWnd,
    };
    if (RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        Wh_Log(L"Listening to the touchpad");

        MSG msg;
        while (GetMessage(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        rid.dwFlags = RIDEV_REMOVE;
        rid.hwndTarget = nullptr;
        RegisterRawInputDevices(&rid, 1, sizeof(rid));
    } else {
        Wh_Log(L"RegisterRawInputDevices error: %u", GetLastError());
    }

    DestroyWindow(g_hWnd);
    g_hWnd = nullptr;
    UnregisterClass(kWindowClassName, hInstance);
    return 0;
}

BOOL WhTool_ModInit() {
    LoadSettings();

    g_readyEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) {
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        Wh_Log(L"Can't start the touchpad thread: %u", GetLastError());
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }

    // The thread's message queue exists once its window does.
    WaitForSingleObject(g_readyEvent, 3000);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
}

void WhTool_ModUninit() {
    if (g_thread) {
        PostThreadMessage(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 3000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }

    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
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

// ==WindhawkMod==
// @id              edge-volume-brightness-control
// @name            Edge Volume & Brightness Control
// @description     Scroll left screen edge for volume/mute and right screen edge for brightness (works standalone without Bloom)
// @version         1.4
// @author          KGXB
// @github          https://github.com/KGXB
// @include         windhawk.exe
// @compilerOptions -ldxva2 -lole32 -loleaut32 -lwbemuuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Edge Volume & Brightness Control

Control your system volume and screen brightness effortlessly by scrolling your mouse wheel along the **left and right vertical edges** of your screen—no need to aim for the taskbar or system tray.

### Compatibility & Requirements
* **Works Independently:** Does **not** require Bloom, TranslucentTB, or any third-party visual/taskbar styling mods to work. It runs standalone on standard Windows 10 and Windows 11 desktops.
* **Multi-Monitor Support:** Automatically detects the active monitor under your cursor.

### Features
* **Left Screen Edge — Volume & Mute:**
  * Scroll **Up / Down** to increase or decrease system volume.
  * **Middle-Click** to quickly mute or unmute audio (can be toggled in settings).
* **Right Screen Edge — Screen Brightness:**
  * Scroll **Up / Down** to adjust display brightness smoothly.
  * Supports both laptop built-in displays (via WMI) and external monitors (via DDC/CI).
* **Customizable Settings:**
  * Adjust the width (in pixels) of both the left and right trigger zones.
  * Customize the brightness step percentage per scroll tick.

### Preview — Volume & Mute
![Volume Control Preview](https://raw.githubusercontent.com/KGXB/windhawk-assets/6fb6328519207df398aa3c3e1be543c390542171/Part%201.gif)

### Preview — Brightness Control
![Brightness Control Preview](https://raw.githubusercontent.com/KGXB/windhawk-assets/6fb6328519207df398aa3c3e1be543c390542171/Part%202.gif)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- leftZoneWidth: 50
  $name: Left area width - Volume (pixels)
- rightZoneWidth: 50
  $name: Right area width - Brightness (pixels)
- brightnessStep: 5
  $name: Brightness step (%)
- middleClickMute: true
  $name: Middle click left edge to mute
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <highlevelmonitorconfigurationapi.h>
#include <physicalmonitorenumerationapi.h>
#include <wbemidl.h>
#include <atomic>

struct {
    std::atomic<int> leftZoneWidth;
    std::atomic<int> rightZoneWidth;
    std::atomic<int> brightnessStep;
    std::atomic<bool> middleClickMute;
} g_settings;

HHOOK g_mouseHook = NULL;
HANDLE g_hookThread = NULL;
DWORD g_hookThreadId = 0;
HANDLE g_hookReadyEvent = NULL;

HANDLE g_brightnessThread = NULL;
HANDLE g_brightnessEvent = NULL;
std::atomic<int> g_pendingBrightnessDelta{0};
std::atomic<bool> g_stopThreads{false};

void LoadSettings() {
    g_settings.leftZoneWidth = Wh_GetIntSetting(L"leftZoneWidth");
    g_settings.rightZoneWidth = Wh_GetIntSetting(L"rightZoneWidth");
    g_settings.brightnessStep = Wh_GetIntSetting(L"brightnessStep");
    g_settings.middleClickMute = Wh_GetIntSetting(L"middleClickMute");
}

void SendVolumeKey(BYTE vk) {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = vk;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = vk;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

bool AdjustBrightnessWMI(int deltaStep) {
    IWbemLocator* pLoc = NULL;
    if (FAILED(CoCreateInstance(CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID*)&pLoc))) {
        return false;
    }

    BSTR ns = SysAllocString(L"ROOT\\WMI");
    IWbemServices* pSvc = NULL;
    HRESULT connHr = pLoc->ConnectServer(ns, NULL, NULL, 0, NULL, 0, 0, &pSvc);
    SysFreeString(ns);

    if (FAILED(connHr)) {
        pLoc->Release();
        return false;
    }

    CoSetProxyBlanket(pSvc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL,
                      RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE);

    BSTR wql = SysAllocString(L"WQL");
    BSTR query = SysAllocString(L"SELECT CurrentBrightness FROM WmiMonitorBrightness");
    IEnumWbemClassObject* pEnumerator = NULL;
    HRESULT qHr = pSvc->ExecQuery(wql, query, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, NULL, &pEnumerator);
    SysFreeString(query);

    if (FAILED(qHr)) {
        SysFreeString(wql);
        pSvc->Release();
        pLoc->Release();
        return false;
    }

    IWbemClassObject* pclsObj = NULL;
    ULONG uReturn = 0;
    int currentBrightness = -1;
    if (pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn) == S_OK && uReturn > 0) {
        VARIANT vtProp;
        if (SUCCEEDED(pclsObj->Get(L"CurrentBrightness", 0, &vtProp, 0, 0))) {
            currentBrightness = vtProp.bVal;
            VariantClear(&vtProp);
        }
        pclsObj->Release();
    }
    pEnumerator->Release();

    bool success = false;
    if (currentBrightness >= 0) {
        int nextB = currentBrightness + deltaStep;
        if (nextB < 0) nextB = 0;
        if (nextB > 100) nextB = 100;

        BSTR mQuery = SysAllocString(L"SELECT * FROM WmiMonitorBrightnessMethods");
        IEnumWbemClassObject* pMethodEnum = NULL;
        HRESULT mHr = pSvc->ExecQuery(wql, mQuery, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, NULL, &pMethodEnum);
        SysFreeString(mQuery);

        if (SUCCEEDED(mHr)) {
            IWbemClassObject* pMethodObj = NULL;
            if (pMethodEnum->Next(WBEM_INFINITE, 1, &pMethodObj, &uReturn) == S_OK && uReturn > 0) {
                VARIANT varPath;
                pMethodObj->Get(L"__PATH", 0, &varPath, 0, 0);

                BSTR className = SysAllocString(L"WmiMonitorBrightnessMethods");
                BSTR methodName = SysAllocString(L"WmiSetBrightness");

                IWbemClassObject* pClass = NULL;
                pSvc->GetObject(className, 0, NULL, &pClass, NULL);

                IWbemClassObject* pInParamsDef = NULL;
                pClass->GetMethod(methodName, 0, &pInParamsDef, NULL);

                IWbemClassObject* pInParams = NULL;
                pInParamsDef->SpawnInstance(0, &pInParams);

                VARIANT varTimeout;
                VariantInit(&varTimeout);
                varTimeout.vt = VT_I4;
                varTimeout.lVal = 0;
                pInParams->Put(L"Timeout", 0, &varTimeout, 0);

                VARIANT varBrightness;
                VariantInit(&varBrightness);
                varBrightness.vt = VT_UI1;
                varBrightness.bVal = (BYTE)nextB;
                pInParams->Put(L"Brightness", 0, &varBrightness, 0);

                IWbemClassObject* pOutParams = NULL;
                if (SUCCEEDED(pSvc->ExecMethod(varPath.bstrVal, methodName, 0, NULL, pInParams, &pOutParams, NULL))) {
                    success = true;
                    if (pOutParams) pOutParams->Release();
                }

                SysFreeString(methodName);
                SysFreeString(className);
                pInParams->Release();
                pInParamsDef->Release();
                pClass->Release();
                VariantClear(&varPath);
                pMethodObj->Release();
            }
            pMethodEnum->Release();
        }
    }

    SysFreeString(wql);
    pSvc->Release();
    pLoc->Release();
    return success;
}
void AdjustBrightness(int deltaStep) {
    if (AdjustBrightnessWMI(deltaStep)) return;

    POINT pt;
    GetCursorPos(&pt);
    HMONITOR hMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    DWORD numMonitors = 0;
    if (!GetNumberOfPhysicalMonitorsFromHMONITOR(hMonitor, &numMonitors) || numMonitors == 0) return;

    PHYSICAL_MONITOR* pMonitors = new PHYSICAL_MONITOR[numMonitors];
    if (GetPhysicalMonitorsFromHMONITOR(hMonitor, numMonitors, pMonitors)) {
        for (DWORD i = 0; i < numMonitors; i++) {
            DWORD minB = 0, curB = 0, maxB = 0;
            if (GetMonitorBrightness(pMonitors[i].hPhysicalMonitor, &minB, &curB, &maxB)) {
                int nextB = (int)curB + deltaStep;
                if (nextB < (int)minB) nextB = (int)minB;
                if (nextB > (int)maxB) nextB = (int)maxB;
                SetMonitorBrightness(pMonitors[i].hPhysicalMonitor, (DWORD)nextB);
            }
        }
        DestroyPhysicalMonitors(numMonitors, pMonitors);
    }
    delete[] pMonitors;
}

DWORD WINAPI BrightnessWorkerThread(LPVOID) {
    HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);

    while (!g_stopThreads.load()) {
        WaitForSingleObject(g_brightnessEvent, INFINITE);
        if (g_stopThreads.load()) break;

        int delta = g_pendingBrightnessDelta.exchange(0);
        if (delta != 0) {
            AdjustBrightness(delta);
            // Coalesce rapid scroll ticks to avoid overloading WMI/DDC
            Sleep(40);
        }
    }

    if (SUCCEEDED(hr)) {
        CoUninitialize();
    }
    return 0;
}

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && (wParam == WM_MOUSEWHEEL || wParam == WM_MBUTTONDOWN)) {
        MSLLHOOKSTRUCT* pMouse = (MSLLHOOKSTRUCT*)lParam;

        HMONITOR hMon = MonitorFromPoint(pMouse->pt, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = { sizeof(mi) };
        if (GetMonitorInfo(hMon, &mi)) {
            int leftEdge = mi.rcMonitor.left;
            int rightEdge = mi.rcMonitor.right;
            int leftWidth = g_settings.leftZoneWidth.load();
            int rightWidth = g_settings.rightZoneWidth.load();

            // LEFT AREA: Volume & Mute
            if (pMouse->pt.x >= leftEdge && pMouse->pt.x <= (leftEdge + leftWidth)) {
                if (wParam == WM_MOUSEWHEEL) {
                    short delta = HIWORD(pMouse->mouseData);
                    SendVolumeKey(delta > 0 ? VK_VOLUME_UP : VK_VOLUME_DOWN);
                    return 1;
                }
                if (wParam == WM_MBUTTONDOWN && g_settings.middleClickMute.load()) {
                    SendVolumeKey(VK_VOLUME_MUTE);
                    return 1;
                }
            }

            // RIGHT AREA: Brightness (queued asynchronously so hook never stalls)
            if (pMouse->pt.x >= (rightEdge - rightWidth) && pMouse->pt.x <= rightEdge) {
                if (wParam == WM_MOUSEWHEEL) {
                    short delta = HIWORD(pMouse->mouseData);
                    int step = g_settings.brightnessStep.load();
                    g_pendingBrightnessDelta.fetch_add(delta > 0 ? step : -step);
                    SetEvent(g_brightnessEvent);
                    return 1;
                }
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

DWORD WINAPI MouseHookThread(LPVOID) {
    MSG msg;
    PeekMessage(&msg, NULL, WM_USER, WM_USER, PM_NOREMOVE);

    g_mouseHook = SetWindowsHookEx(WH_MOUSE_LL, LowLevelMouseProc, GetModuleHandle(NULL), 0);
    SetEvent(g_hookReadyEvent);

    if (!g_mouseHook) {
        return 1;
    }

    BOOL bRet;
    while ((bRet = GetMessage(&msg, NULL, 0, 0)) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    UnhookWindowsHookEx(g_mouseHook);
    g_mouseHook = NULL;
    return 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_stopThreads = false;
    g_pendingBrightnessDelta = 0;

    g_brightnessEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
    if (!g_brightnessEvent) {
        return FALSE;
    }

    g_brightnessThread = CreateThread(NULL, 0, BrightnessWorkerThread, NULL, 0, NULL);
    if (!g_brightnessThread) {
        CloseHandle(g_brightnessEvent);
        g_brightnessEvent = NULL;
        return FALSE;
    }

    g_hookReadyEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    if (!g_hookReadyEvent) {
        g_stopThreads = true;
        SetEvent(g_brightnessEvent);
        WaitForSingleObject(g_brightnessThread, INFINITE);
        CloseHandle(g_brightnessThread);
        CloseHandle(g_brightnessEvent);
        return FALSE;
    }

    g_hookThread = CreateThread(NULL, 0, MouseHookThread, NULL, 0, &g_hookThreadId);
    if (!g_hookThread) {
        CloseHandle(g_hookReadyEvent);
        g_stopThreads = true;
        SetEvent(g_brightnessEvent);
        WaitForSingleObject(g_brightnessThread, INFINITE);
        CloseHandle(g_brightnessThread);
        CloseHandle(g_brightnessEvent);
        return FALSE;
    }

    WaitForSingleObject(g_hookReadyEvent, INFINITE);
    CloseHandle(g_hookReadyEvent);
    g_hookReadyEvent = NULL;

    return TRUE;
}

void Wh_ModUninit() {
    g_stopThreads = true;

    if (g_hookThread) {
        PostThreadMessage(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
        g_hookThread = NULL;
    }

    if (g_brightnessThread) {
        SetEvent(g_brightnessEvent);
        WaitForSingleObject(g_brightnessThread, INFINITE);
        CloseHandle(g_brightnessThread);
        g_brightnessThread = NULL;
    }

    if (g_brightnessEvent) {
        CloseHandle(g_brightnessEvent);
        g_brightnessEvent = NULL;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

// Required entry points for @include windhawk.exe root mods
BOOL WhTool_ModInit() {
    return Wh_ModInit();
}

void WhTool_ModSettingsChanged() {
    Wh_ModSettingsChanged();
}

void WhTool_ModUninit() {
    Wh_ModUninit();
}

// ==WindhawkMod==
// @id              edge-volume-brightness-control
// @name            Edge Volume & Brightness Control
// @description     Scroll left edge for volume, right edge for brightness
// @version         1.4
// @author          KGXB
// @github          https://github.com/KGXB
// @include         explorer.exe
// @compilerOptions -ldxva2 -lole32 -loleaut32 -lwbemuuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Edge Volume & Brightness Control

Control your system volume and screen brightness effortlessly by scrolling your mouse wheel along the left and right edges of your screen.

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

### Left Edge: Volume & Mute
![Volume Control Preview](https://raw.githubusercontent.com/KGXB/windhawk-assets/6fb6328519207df398aa3c3e1be543c390542171/Part%201.gif)

### Right Edge: Brightness Control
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

struct {
    int leftZoneWidth;
    int rightZoneWidth;
    int brightnessStep;
    bool middleClickMute;
} g_settings;

HHOOK g_mouseHook = NULL;
HANDLE g_hookThread = NULL;
DWORD g_hookThreadId = 0;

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
    HRESULT hr = CoInitializeEx(0, COINIT_MULTITHREADED);
    bool didInit = SUCCEEDED(hr);

    IWbemLocator* pLoc = NULL;
    if (FAILED(CoCreateInstance(CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID*)&pLoc))) {
        if (didInit) CoUninitialize();
        return false;
    }

    BSTR ns = SysAllocString(L"ROOT\\WMI");
    IWbemServices* pSvc = NULL;
    HRESULT connHr = pLoc->ConnectServer(ns, NULL, NULL, 0, NULL, 0, 0, &pSvc);
    SysFreeString(ns);

    if (FAILED(connHr)) {
        pLoc->Release();
        if (didInit) CoUninitialize();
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
        if (didInit) CoUninitialize();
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
    if (didInit) CoUninitialize();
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

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && (wParam == WM_MOUSEWHEEL || wParam == WM_MBUTTONDOWN)) {
        MSLLHOOKSTRUCT* pMouse = (MSLLHOOKSTRUCT*)lParam;

        HMONITOR hMon = MonitorFromPoint(pMouse->pt, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = { sizeof(mi) };
        if (GetMonitorInfo(hMon, &mi)) {
            int leftEdge = mi.rcMonitor.left;
            int rightEdge = mi.rcMonitor.right;

            // LEFT BLUE AREA: Volume
            if (pMouse->pt.x >= leftEdge && pMouse->pt.x <= (leftEdge + g_settings.leftZoneWidth)) {
                if (wParam == WM_MOUSEWHEEL) {
                    short delta = HIWORD(pMouse->mouseData);
                    SendVolumeKey(delta > 0 ? VK_VOLUME_UP : VK_VOLUME_DOWN);
                    return 1;
                }
                if (wParam == WM_MBUTTONDOWN && g_settings.middleClickMute) {
                    SendVolumeKey(VK_VOLUME_MUTE);
                    return 1;
                }
            }

            // RIGHT GREEN AREA: Brightness
            if (pMouse->pt.x >= (rightEdge - g_settings.rightZoneWidth) && pMouse->pt.x <= rightEdge) {
                if (wParam == WM_MOUSEWHEEL) {
                    short delta = HIWORD(pMouse->mouseData);
                    AdjustBrightness(delta > 0 ? g_settings.brightnessStep : -g_settings.brightnessStep);
                    return 1;
                }
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

DWORD WINAPI HookThreadProc(LPVOID lpParam) {
    g_mouseHook = SetWindowsHookEx(WH_MOUSE_LL, LowLevelMouseProc, GetModuleHandle(NULL), 0);
    Wh_Log(L"Hook installed: %p", g_mouseHook);
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = NULL;
    }
    return 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_hookThread = CreateThread(NULL, 0, HookThreadProc, NULL, 0, &g_hookThreadId);
    return g_hookThread != NULL;
}

void Wh_ModUninit() {
    if (g_hookThreadId) {
        PostThreadMessage(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

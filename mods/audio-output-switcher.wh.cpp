Audio Output Switcher
audio-output-switcher
1.0
You
explorer.exe
Cycles through sound output devices with a keyboard shortcut
Details
Settings
Source Code
Advanced
Collapse Readme and Settings
// ==WindhawkMod==
// @id              audio-output-switcher
// @name            Audio Output Switcher
// @description     Cycles through sound output devices with a keyboard shortcut
// @version         1.0
// @author          kn-a11y-glitch
// @github          https://github.com/kn-a11y-glitch
// @include         explorer.exe
// @compilerOptions -lole32 -luser32 -lgdi32
// ==/WindhawkMod==


// ==WindhawkModSettings==
/*...*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <mmdeviceapi.h>
#include <wchar.h>

namespace {
constexpr UINT WM_APP_RELOAD = WM_APP + 1;
constexpr int kHotkeyId = 1;
constexpr UINT_PTR kHideTimer = 1;
constexpr int kMaxDevices = 32;

HANDLE g_thread = nullptr;
HANDLE g_stopEvent = nullptr;
volatile HWND g_hwnd = nullptr;
WCHAR g_text[256] = L"";

// Windows has no public API for changing the default device. This is the
// interface the Sound control panel uses; only SetDefaultEndpoint is called.
struct IPolicyConfig : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Unused1() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused2() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused3() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused4() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused5() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused6() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused7() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused8() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused9() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused10() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR id, ERole role) = 0;
};
const CLSID kPolicyClsid = {0x870af99c, 0x171d, 0x4f9e,
    {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
const IID kPolicyIid = {0xf8679f50, 0x850a, 0x41cf,
    {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};

bool IsSkipped(const WCHAR* name) {
    PCWSTR setting = Wh_GetStringSetting(L"skip");
    WCHAR list[512], lowerName[256];
    wcsncpy_s(list, setting, _TRUNCATE);
    wcsncpy_s(lowerName, name, _TRUNCATE);
    Wh_FreeStringSetting(setting);
    CharLowerW(list);
    CharLowerW(lowerName);

    WCHAR* ctx = nullptr;
    for (WCHAR* t = wcstok_s(list, L",", &ctx); t; t = wcstok_s(nullptr, L",", &ctx)) {
        while (*t == L' ') t++;
        size_t len = wcslen(t);
        while (len && t[len - 1] == L' ') t[--len] = L'\0';
        if (len && wcsstr(lowerName, t)) return true;
    }
    return false;
}

// Switches to the next connected output device and returns its name.
void SwitchOutput(WCHAR* result, size_t size) {
    wcsncpy_s(result, size, L"Could not switch output", _TRUNCATE);
    IMMDeviceEnumerator* devices = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator),
                                reinterpret_cast<void**>(&devices)))) return;

    LPWSTR currentId = nullptr;
    IMMDevice* def = nullptr;
    if (SUCCEEDED(devices->GetDefaultAudioEndpoint(eRender, eConsole, &def))) {
        def->GetId(&currentId);
        def->Release();
    }

    const PROPERTYKEY nameKey = {{0xa45c254e, 0xdf1c, 0x4efd,
        {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
    LPWSTR ids[kMaxDevices] = {};
    static WCHAR names[kMaxDevices][256];
    bool allowed[kMaxDevices] = {};
    UINT count = 0;
    IMMDeviceCollection* list = nullptr;
    if (SUCCEEDED(devices->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &list))) {
        list->GetCount(&count);
    }
    if (count > kMaxDevices) count = kMaxDevices;

    int current = -1;
    for (UINT i = 0; i < count; i++) {
        IMMDevice* dev = nullptr;
        if (FAILED(list->Item(i, &dev))) continue;
        dev->GetId(&ids[i]);
        wcscpy_s(names[i], L"Unknown device");
        IPropertyStore* props = nullptr;
        if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &props))) {
            PROPVARIANT value;
            PropVariantInit(&value);
            if (SUCCEEDED(props->GetValue(nameKey, &value)) && value.vt == VT_LPWSTR) {
                wcsncpy_s(names[i], value.pwszVal, _TRUNCATE);
            }
            PropVariantClear(&value);
            props->Release();
        }
        dev->Release();
        allowed[i] = ids[i] && !IsSkipped(names[i]);
        if (ids[i] && currentId && !wcscmp(ids[i], currentId)) current = i;
    }

    int next = -1;
    for (UINT step = 1; step <= count && next < 0; step++) {
        int i = (current + step) % count;
        if (allowed[i]) next = i;
    }

    if (next < 0) {
        wcsncpy_s(result, size, L"No output devices to switch to", _TRUNCATE);
    } else {
        IPolicyConfig* policy = nullptr;
        if (SUCCEEDED(CoCreateInstance(kPolicyClsid, nullptr, CLSCTX_ALL, kPolicyIid,
                                       reinterpret_cast<void**>(&policy)))) {
            HRESULT hr = policy->SetDefaultEndpoint(ids[next], eConsole);
            policy->SetDefaultEndpoint(ids[next], eMultimedia);
            policy->SetDefaultEndpoint(ids[next], eCommunications);
            if (SUCCEEDED(hr)) wcsncpy_s(result, size, names[next], _TRUNCATE);
            policy->Release();
        }
    }

    for (UINT i = 0; i < count; i++) CoTaskMemFree(ids[i]);
    CoTaskMemFree(currentId);
    if (list) list->Release();
    devices->Release();
}

void ShowPopup(HWND hwnd) {
    RECT work{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    int dpi = GetDpiForWindow(hwnd);
    int w = MulDiv(360, dpi, 96), h = MulDiv(100, dpi, 96), gap = MulDiv(16, dpi, 96);
    // Centered at the bottom, so it doesn't cover other corner popups
    SetWindowPos(hwnd, HWND_TOPMOST, (work.left + work.right - w) / 2,
                 work.bottom - h - gap, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(hwnd, nullptr, TRUE);
    int seconds = Wh_GetIntSetting(L"popupSeconds");
    if (seconds < 1 || seconds > 60) seconds = 2;
    SetTimer(hwnd, kHideTimer, seconds * 1000, nullptr);
}

void ApplyHotkey(HWND hwnd) {
    UnregisterHotKey(hwnd, kHotkeyId);
    PCWSTR setting = Wh_GetStringSetting(L"hotkey");
    WCHAR text[128];
    wcsncpy_s(text, setting, _TRUNCATE);
    Wh_FreeStringSetting(setting);

    UINT mods = MOD_NOREPEAT, vk = 0;
    WCHAR* ctx = nullptr;
    for (WCHAR* t = wcstok_s(text, L"+ ", &ctx); t; t = wcstok_s(nullptr, L"+ ", &ctx)) {
        int f = (towupper(t[0]) == L'F') ? _wtoi(t + 1) : 0;
        if (!_wcsicmp(t, L"CTRL")) mods |= MOD_CONTROL;
        else if (!_wcsicmp(t, L"SHIFT")) mods |= MOD_SHIFT;
        else if (!_wcsicmp(t, L"ALT")) mods |= MOD_ALT;
        else if (!_wcsicmp(t, L"WIN")) mods |= MOD_WIN;
        else if (f >= 1 && f <= 24) vk = VK_F1 + f - 1;
        else if (!t[1] && iswalnum(t[0])) vk = towupper(t[0]);
    }
    if (!vk) return;
    BOOL ok = RegisterHotKey(hwnd, kHotkeyId, mods, vk);
    Wh_Log(L"RegisterHotKey ok=%d", ok);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_HOTKEY:
            SwitchOutput(g_text, ARRAYSIZE(g_text));
            Wh_Log(L"Output: %ls", g_text);
            ShowPopup(hwnd);
            return 0;
        case WM_APP_RELOAD:
            ApplyHotkey(hwnd);
            return 0;
        case WM_TIMER:
        case WM_LBUTTONUP:
            KillTimer(hwnd, kHideTimer);
            ShowWindow(hwnd, SW_HIDE);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            FillRect(dc, &rc, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
            int dpi = GetDpiForWindow(hwnd);
            HFONT font = CreateFontW(-MulDiv(12, dpi, 72), 0, 0, 0, FW_SEMIBOLD,
                                     FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0,
                                     CLEARTYPE_QUALITY, 0, L"Segoe UI");
            HGDIOBJ old = SelectObject(dc, font);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            InflateRect(&rc, -MulDiv(16, dpi, 96), -MulDiv(16, dpi, 96));
            WCHAR message[300];
            swprintf_s(message, L"Sound output:\n%ls", g_text);
            DrawTextW(dc, message, -1, &rc, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX);
            SelectObject(dc, old);
            DeleteObject(font);
            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerMain(LPVOID) {
    // Only one explorer.exe process should run the shortcut.
    HANDLE mutex = CreateMutexW(nullptr, FALSE, L"Local\\WhAudioSwitcher");
    if (!mutex) return 0;
    HANDLE waits[] = {g_stopEvent, mutex};
    DWORD r = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
    if (r != WAIT_OBJECT_0 + 1 && r != WAIT_ABANDONED_0 + 1) {
        CloseHandle(mutex);
        return 0;
    }
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.lpszClassName = L"WhAudioSwitcherClass";
    wc.hInstance = GetModuleHandleW(nullptr);
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                wc.lpszClassName, L"", WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, wc.hInstance, nullptr);
    if (hwnd) {
        g_hwnd = hwnd;
        ApplyHotkey(hwnd);
        MSG msg;
        while (MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE,
                                         QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                DispatchMessageW(&msg);
            }
        }
        g_hwnd = nullptr;
        UnregisterHotKey(hwnd, kHotkeyId);
        DestroyWindow(hwnd);
    }
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    CoUninitialize();
    ReleaseMutex(mutex);
    CloseHandle(mutex);
    return 0;
}
}  // namespace

BOOL Wh_ModInit() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return FALSE;
    g_thread = CreateThread(nullptr, 0, WorkerMain, nullptr, 0, nullptr);
    if (!g_thread) {
        CloseHandle(g_stopEvent);
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    SetEvent(g_stopEvent);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    CloseHandle(g_stopEvent);
}

void Wh_ModSettingsChanged() {
    HWND hwnd = g_hwnd;
    if (hwnd) PostMessageW(hwnd, WM_APP_RELOAD, 0, 0);
}
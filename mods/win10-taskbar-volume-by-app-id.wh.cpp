// ==WindhawkMod==
// @id              win10-taskbar-volume-by-app-id
// @name            Win10 Taskbar Per-App Volume (All Outputs)
// @description     Scroll over a Windows 10 taskbar button to adjust the app's volume across audio outputs, including grouped windows.
// @version         1.0.2
// @author          HamzaETTH
// @github          https://github.com/HamzaETTH
// @license         MIT
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lcomctl32 -loleacc -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Win10 Taskbar Per-App Volume (All Outputs)

Scroll up or down over a running app's button on the classic Windows 10
taskbar. A tooltip shows the new volume. The default step is two percentage
points per notch. You can change it from 1 to 20 in Settings.

This mod uses Windows app IDs. For example, Firefox can show a page title
in its window while its taskbar button says "Firefox - 1 running window".
The mod can still find the right audio sessions when the title changes.

Grouped windows share the adjustment. Each active audio session for the
app moves by the same step, including sessions on a secondary output.
If nothing is playing, the mod adjusts existing idle sessions for the app.
It leaves mute and system volume alone. If the sessions have different
levels, the tooltip shows the first one adjusted.

If you see **No audio session**, play audio in the app once and try again.
If you also use a system volume mod, configure it to act on the tray or
require a modifier key so both mods don't handle the same scroll.

## Related mods

This is a fork of [Anixx's Win10 Taskbar Per-App Volume Control](https://windhawk.net/mods/win10-taskbar-per-app-volume-control).
Disable that mod while using this one.

For the native Windows 11 taskbar, use
[Taskbar Volume Control Per-App by m417z](https://windhawk.net/mods/taskbar-volume-control-per-app).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- volumeStep: 2
  $name: Volume step (%)
  $description: Percentage points per wheel notch (1-20)
*/
// ==/WindhawkModSettings==

/*
MIT License

Copyright (c) 2026 Anixx
Copyright (c) 2026 HamzaETTH

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include <windowsx.h>
#include <commctrl.h>
#include <oleacc.h>
#include <shobjidl.h>
#include <uiautomation.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <tlhelp32.h>
#include <wrl/client.h>
#include <algorithm>
#include <atomic>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {
using Microsoft::WRL::ComPtr;
using Pids = std::unordered_set<DWORD>;
using DispatchFn = LRESULT (WINAPI*)(const MSG*);

DispatchFn originalDispatch;
std::atomic<int> stepPercent{2};
std::atomic<DWORD> workerId{0};
HANDLE stopEvent;
HANDLE workerThread;
constexpr UINT kWheel = WM_APP + 28;

void LoadSettings() {
    int step = Wh_GetIntSetting(L"volumeStep");
    stepPercent = step > 0 ? (std::min)(20, step) : 2;
}

HWND TaskListAt(POINT pt) {
    for (HWND h = WindowFromPoint(pt); h; h = GetAncestor(h, GA_PARENT)) {
        WCHAR cls[64]{};
        if (GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
            wcscmp(cls, L"MSTaskListWClass") == 0) {
            return h;
        }
    }
    return nullptr;
}

// Quick native hit test on the taskbar thread. Leave empty space, tray,
// other windows and non-button controls to the original message handler.
int ButtonAt(POINT pt) {
    if (!TaskListAt(pt)) return -1;
    ComPtr<IAccessible> acc;
    VARIANT child{}, role{};
    int index = -1;
    if (SUCCEEDED(AccessibleObjectFromPoint(pt, &acc, &child)) && acc &&
        child.vt == VT_I4 && child.lVal >= 0 && child.lVal <= 65535 &&
        SUCCEEDED(acc->get_accRole(child, &role)) && role.vt == VT_I4 &&
        (role.lVal == ROLE_SYSTEM_PUSHBUTTON || role.lVal == ROLE_SYSTEM_LISTITEM ||
         role.lVal == ROLE_SYSTEM_BUTTONMENU)) {
        index = child.lVal;
    }
    VariantClear(&role);
    VariantClear(&child);
    return index;
}

LRESULT WINAPI OnDispatch(const MSG* msg) {
    if (msg && msg->message == WM_MOUSEWHEEL) {
        DWORD id = workerId.load();
        short delta = GET_WHEEL_DELTA_WPARAM(msg->wParam);
        if (id && delta) {
            POINT pt{GET_X_LPARAM(msg->lParam), GET_Y_LPARAM(msg->lParam)};
            int index = ButtonAt(pt);
            if (index >= 0 && PostThreadMessageW(id, kWheel, MAKEWPARAM(index, delta),
                                                 msg->lParam)) {
                return 0;
            }
        }
    }
    return originalDispatch(msg);
}

// Private Windows 8+ Shell COM interface, only the leading slots are needed.
// ABI: https://github.com/winsiderss/systeminformer/blob/master/phlib/include/appresolverp.h
// Class and interface IDs: https://gist.github.com/m417z/451dfc2dad88d7ba88ed1814779a26b4
constexpr CLSID kResolverClass = {0x660b90c8, 0x73a9, 0x4b58, {0x8c,0xae,0x35,0x5b,0x7f,0x55,0x34,0x1b}};
constexpr IID kResolverId = {0xde25675a, 0x72de, 0x44b4, {0x93,0x73,0x05,0x17,0x04,0x50,0xc1,0x40}};
struct AppResolver : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcut(IShellItem*, PWSTR*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcutObject(IShellLinkW*, IShellItem*, PWSTR*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForWindow(HWND, PWSTR*, BOOL*, BOOL*, BOOL*) = 0;
};

// UI Automation is used only on the MTA worker. The Explorer taskbar thread
// must be free to service automation requests to its own windows.
std::wstring ButtonAppId(IUIAutomation* uia, POINT pt, int expectedIndex) {
    HWND list = TaskListAt(pt);
    if (!list || ButtonAt(pt) != expectedIndex) return {};
    DWORD owner = 0;
    GetWindowThreadProcessId(list, &owner);
    ComPtr<IUIAutomationElement> el;
    // On Windows 10 a group of two or more windows is a MenuItem in
    // UI Automation, even though the same app was a Button with one window.
    CONTROLTYPEID type = 0;
    int pid = 0;
    if (FAILED(uia->ElementFromPoint(pt, &el)) || !el ||
        FAILED(el->get_CurrentProcessId(&pid)) || static_cast<DWORD>(pid) != owner ||
        FAILED(el->get_CurrentControlType(&type)) ||
        (type != UIA_ButtonControlTypeId && type != UIA_ListItemControlTypeId &&
         type != UIA_SplitButtonControlTypeId && type != UIA_MenuItemControlTypeId)) {
        return {};
    }
    BSTR id = nullptr;
    std::wstring result;
    if (SUCCEEDED(el->get_CurrentAutomationId(&id)) && id) {
        result.assign(id, SysStringLen(id));
    }
    SysFreeString(id);
    return result;
}

bool SameId(PCWSTR a, PCWSTR b) {
    return a && *a && b && *b && CompareStringOrdinal(a, -1, b, -1, TRUE) == CSTR_EQUAL;
}

struct WindowsForApp {
    AppResolver* resolver;
    PCWSTR appId;
    DWORD shellPid;
    Pids roots;
    Pids visible;
};

BOOL CALLBACK CheckWindow(HWND hwnd, LPARAM data) {
    if (!IsWindowVisible(hwnd)) return TRUE;
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (!(ex & WS_EX_APPWINDOW) &&
        ((ex & WS_EX_TOOLWINDOW) || GetWindow(hwnd, GW_OWNER))) return TRUE;
    auto& app = *reinterpret_cast<WindowsForApp*>(data);
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) return TRUE;
    app.visible.insert(pid);

    // Explorer launches unrelated programs. Never follow its process tree.
    if (pid == app.shellPid) return TRUE;

    PWSTR id = nullptr;
    if (SUCCEEDED(app.resolver->GetAppIDForWindow(hwnd, &id, nullptr, nullptr, nullptr))
        && SameId(id, app.appId)) {
        app.roots.insert(pid);
    }
    CoTaskMemFree(id);
    return TRUE;
}

Pids FindAppProcesses(AppResolver* resolver, PCWSTR appId) {
    WindowsForApp app{resolver, appId, 0, {}, {}};
    GetWindowThreadProcessId(GetShellWindow(), &app.shellPid);
    EnumWindows(CheckWindow, reinterpret_cast<LPARAM>(&app));
    if (app.roots.empty()) return {};

    // Include browser audio helpers, stopping at other top-level apps.
    std::unordered_multimap<DWORD, DWORD> children;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W p{};
        p.dwSize = sizeof(p);
        if (Process32FirstW(snap, &p)) {
            do {
                if (p.th32ProcessID && !app.visible.count(p.th32ProcessID)) {
                    children.emplace(p.th32ParentProcessID, p.th32ProcessID);
                }
            } while (Process32NextW(snap, &p));
        }
        CloseHandle(snap);
    }
    std::vector<DWORD> pending(app.roots.begin(), app.roots.end());
    while (!pending.empty()) {
        auto [first, last] = children.equal_range(pending.back());
        pending.pop_back();
        for (auto it = first; it != last; ++it) {
            if (app.roots.insert(it->second).second) pending.push_back(it->second);
        }
    }
    return std::move(app.roots);
}

struct Session {
    ComPtr<ISimpleAudioVolume> volume;
    DWORD pid;
    bool active;
};

std::vector<Session> FindSessions(IMMDeviceEnumerator* devices, const Pids& pids) {
    std::vector<Session> matches;
    if (pids.empty()) return matches;
    ComPtr<IMMDeviceCollection> outputs;
    UINT count = 0;
    if (FAILED(devices->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &outputs)) ||
        FAILED(outputs->GetCount(&count))) return matches;
    for (UINT i = 0; i < count; ++i) {
        ComPtr<IMMDevice> device;
        ComPtr<IAudioSessionManager2> manager;
        ComPtr<IAudioSessionEnumerator> sessions;
        int n = 0;
        if (FAILED(outputs->Item(i, &device)) ||
            FAILED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr,
                                    &manager)) ||
            FAILED(manager->GetSessionEnumerator(&sessions)) ||
            FAILED(sessions->GetCount(&n))) continue;
        for (int j = 0; j < n; ++j) {
            ComPtr<IAudioSessionControl> base;
            ComPtr<IAudioSessionControl2> control;
            ComPtr<ISimpleAudioVolume> volume;
            DWORD pid = 0;
            AudioSessionState state{};
            if (FAILED(sessions->GetSession(j, &base)) || FAILED(base.As(&control)) ||
                FAILED(control->GetProcessId(&pid)) || !pid || !pids.count(pid) ||
                FAILED(control->GetState(&state)) || state == AudioSessionStateExpired ||
                FAILED(control.As(&volume))) continue;
            matches.push_back({volume, pid, state == AudioSessionStateActive});
        }
    }
    return matches;
}

// Read all starting levels before any writes. Grouped sessions can share a
// volume control. A notch must never be applied twice to the same level.
int Adjust(const std::vector<Session>& sessions, int ticks) {
    bool playing = std::any_of(sessions.begin(), sessions.end(),
                               [](const Session& s) { return s.active; });
    struct Change { const Session* session; float level; };
    std::vector<Change> changes;
    const float offset = ticks * stepPercent.load() / 100.0f;
    for (const auto& s : sessions) {
        float level = 0;
        if (s.active == playing && SUCCEEDED(s.volume->GetMasterVolume(&level))) {
            changes.push_back({&s, std::clamp(level + offset, 0.0f, 1.0f)});
        }
    }
    int percent = -1;
    for (const auto& c : changes) {
        float actual = 0;
        auto* v = c.session->volume.Get();
        if (SUCCEEDED(v->SetMasterVolume(c.level, nullptr)) &&
            SUCCEEDED(v->GetMasterVolume(&actual))) {
            int value = static_cast<int>(actual * 100 + .5f);
            Wh_Log(L"Session PID %lu now %d%%", c.session->pid, value);
            if (percent < 0) percent = value;
        }
    }
    return percent;
}

// Only the worker owns the tooltip, its text and the one-shot hide timer.
struct Tooltip {
    HWND hwnd = nullptr;
    UINT_PTR timer = 0;
    TTTOOLINFOW tool{};
    WCHAR text[96]{};

    void Hide() {
        if (timer) KillTimer(nullptr, timer);
        timer = 0;
        if (hwnd) SendMessageW(hwnd, TTM_TRACKACTIVATE, FALSE, (LPARAM)&tool);
    }

    void Show(int percent, POINT pt) {
        if (!hwnd) {
            hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE,
                TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP,
                CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
            if (!hwnd) {
                Wh_Log(L"Could not create tooltip (%lu)", GetLastError());
                return;
            }
            // v5 and v6 common controls both accept the V2 structure.
            tool.cbSize = TTTOOLINFOW_V2_SIZE;
            tool.hwnd = hwnd;
            tool.uFlags = TTF_TRACK | TTF_ABSOLUTE;
            tool.uId = 1;
            tool.lpszText = text;
            if (!SendMessageW(hwnd, TTM_ADDTOOLW, 0, (LPARAM)&tool)) {
                Wh_Log(L"Could not register tooltip");
                DestroyWindow(hwnd);
                hwnd = nullptr;
                return;
            }
        }
        if (percent >= 0) {
            swprintf_s(text, ARRAYSIZE(text), L"Volume: %d%%", percent);
        } else {
            wcscpy_s(text, ARRAYSIZE(text), L"No audio session");
        }
        SendMessageW(hwnd, TTM_UPDATETIPTEXTW, 0, (LPARAM)&tool);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        LONG x = pt.x + 16, y = pt.y - 40;
        if (GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &mi)) {
            if (x + 170 > mi.rcMonitor.right) x = pt.x - 170;
            if (y < mi.rcMonitor.top) y = pt.y + 24;
        }
        SendMessageW(hwnd, TTM_TRACKPOSITION, 0, MAKELPARAM(x, y));
        SendMessageW(hwnd, TTM_TRACKACTIVATE, TRUE, (LPARAM)&tool);
        if (timer) KillTimer(nullptr, timer);
        timer = SetTimer(nullptr, 0, 1500, nullptr);
        if (!timer) Hide();
    }

    ~Tooltip() {
        Hide();
        if (hwnd) DestroyWindow(hwnd);
    }
};

struct Wheel {
    std::wstring appId;
    DWORD lastTime = 0;
    int remainder = 0;

    int Ticks(PCWSTR id, int delta, DWORD time) {
        if (time - lastTime > 1000 || !SameId(appId.c_str(), id)) {
            appId = id;
            remainder = 0;
        }
        lastTime = time;
        remainder += delta;
        int ticks = remainder / WHEEL_DELTA;
        remainder %= WHEEL_DELTA;
        return ticks;
    }
};

void RunWorker() {
    ComPtr<IUIAutomation> uia;
    ComPtr<AppResolver> resolver;
    ComPtr<IMMDeviceEnumerator> devices;
    HRESULT hr = CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(&uia));
    if (SUCCEEDED(hr)) {
        hr = CoCreateInstance(kResolverClass, nullptr, CLSCTX_INPROC_SERVER,
                              kResolverId, reinterpret_cast<void**>(resolver.GetAddressOf()));
    }
    if (SUCCEEDED(hr)) {
        hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                              IID_PPV_ARGS(&devices));
    }
    if (FAILED(hr)) {
        Wh_Log(L"App or audio lookup unavailable (0x%08lX)", hr);
        return;
    }

    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES};
    InitCommonControlsEx(&controls);
    Tooltip tip;
    Wheel wheel;
    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    workerId = GetCurrentThreadId();
    Wh_Log(L"Ready for taskbar wheel input");
    while (MsgWaitForMultipleObjectsEx(1, &stopEvent, INFINITE, QS_ALLINPUT,
                                        MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0 + 1) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT ||
                WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return;
            if (!msg.hwnd && msg.message == WM_TIMER && msg.wParam == tip.timer) {
                tip.Hide();
            } else if (!msg.hwnd && msg.message == kWheel) {
                if (GetTickCount() - msg.time > 1000) continue;
                POINT pt{GET_X_LPARAM(msg.lParam), GET_Y_LPARAM(msg.lParam)};
                auto id = ButtonAppId(uia.Get(), pt, LOWORD(msg.wParam));
                if (id.empty()) {
                    Wh_Log(L"No app ID at (%ld, %ld)", pt.x, pt.y);
                    continue;
                }
                int ticks = wheel.Ticks(id.c_str(), GET_WHEEL_DELTA_WPARAM(msg.wParam),
                                        msg.time);
                if (!ticks) continue;
                auto pids = FindAppProcesses(resolver.Get(), id.c_str());
                auto sessions = FindSessions(devices.Get(), pids);
                Wh_Log(L"%d matching processes, %d sessions, %d ticks",
                       (int)pids.size(), (int)sessions.size(), ticks);
                if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return;
                int percent = Adjust(sessions, ticks);
                if (percent >= 0 || sessions.empty()) tip.Show(percent, pt);
                else Wh_Log(L"Could not change session volume");
            } else {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
    }
}

DWORD WINAPI Worker(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (SUCCEEDED(hr)) {
        RunWorker();
        workerId = 0;
        CoUninitialize();
    } else {
        Wh_Log(L"CoInitializeEx failed (0x%08lX)", hr);
    }
    return 0;
}

bool StartWorker() {
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent) return false;
    workerThread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    if (!workerThread) {
        CloseHandle(stopEvent);
        stopEvent = nullptr;
        return false;
    }
    return true;
}

void StopWorker() {
    if (!workerThread) return;
    workerId = 0;
    SetEvent(stopEvent);
    WaitForSingleObject(workerThread, INFINITE);
    CloseHandle(workerThread);
    CloseHandle(stopEvent);
    workerThread = stopEvent = nullptr;
}
} // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    if (!Wh_SetFunctionHook((void*)DispatchMessageW, (void*)OnDispatch,
                            (void**)&originalDispatch)) {
        Wh_Log(L"DispatchMessageW hook failed");
        return FALSE;
    }
    return StartWorker();
}

void Wh_ModUninit() {
    StopWorker();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

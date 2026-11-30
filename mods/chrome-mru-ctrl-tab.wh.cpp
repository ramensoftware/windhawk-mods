// ==WindhawkMod==
// @id              chrome-mru-ctrl-tab
// @name            Chrome MRU Ctrl+Tab
// @description     Ctrl+Tab in Chrome switches to the most recently used tab (like Firefox) instead of the next tab in order
// @description:tr-TR Chrome'da Ctrl+Tab sekmeleri sırayla değil, Firefox'taki gibi en son kullanılan sırayla gezer
// @version         1.0.0
// @author          isousluer
// @github          https://github.com/isousluer
// @homepage        https://github.com/isousluer/chrome-recent-tab-switcher
// @include         chrome.exe
// @compilerOptions -lole32 -loleaut32 -luuid
// @license         MIT
// ==/WindhawkMod==

// Source code is published under The MIT License.
// https://github.com/isousluer/chrome-recent-tab-switcher

// ==WindhawkModReadme==
/*
# Chrome MRU Ctrl+Tab

Makes **Ctrl+Tab** in Google Chrome behave like Firefox's "Ctrl+Tab cycles
through tabs in recently used order":

* **Ctrl+Tab** (quick press & release) jumps back to the previously active
  tab. Pressing it again jumps back again, so you can toggle between your two
  latest tabs (e.g. 2 ⇄ 3).
* **Hold Ctrl and press Tab repeatedly** to go further back in history
  (3 → 2 → 1 …). Releasing Ctrl makes the chosen tab the most recent one.
* **Ctrl+Shift+Tab** walks the same list in the opposite direction.

History is kept per Chrome window.

## How it works
The mod runs only in Chrome's main (browser) process. A low-level keyboard
hook intercepts Ctrl+Tab while a Chrome window is in the foreground. Tabs are
read and activated through Windows UI Automation, and the active tab is
sampled periodically to build the most-recently-used list.

If the tab strip can't be read (e.g. DevTools or app windows), the original
Ctrl+Tab is passed through, so Chrome's default behavior is kept there.

## Notes
* A tab that was active for less than the polling interval may not be
  recorded in the history. Lower the interval for more precision.
* Using UI Automation makes Chrome enable its accessibility support, which
  can cost a little extra CPU/memory.
* For other Chromium browsers, add their executable (e.g. `brave.exe`,
  `msedge.exe`) to the mod's include list under Advanced settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- holdCtrlToCycle: true
  $name: Hold Ctrl to go deeper into history
  $description: >-
    Enabled: while Ctrl is held, each Tab press moves one step further back in
    the recently-used list (Firefox style). Disabled: every Ctrl+Tab simply
    toggles between the two most recent tabs.
- pollInterval: 250
  $name: Active tab polling interval (ms)
  $description: How often the active tab is sampled to build the history (100-2000).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <oleauto.h>
#include <uiautomation.h>

#include <algorithm>
#include <atomic>
#include <deque>
#include <map>
#include <mutex>
#include <vector>

// ---------------------------------------------------------------------------
// Small COM smart pointer
// ---------------------------------------------------------------------------

template <typename T>
class ComPtr {
   public:
    ComPtr() = default;
    ComPtr(const ComPtr& o) : p_(o.p_) {
        if (p_)
            p_->AddRef();
    }
    ComPtr& operator=(const ComPtr& o) {
        if (this != &o) {
            Reset();
            p_ = o.p_;
            if (p_)
                p_->AddRef();
        }
        return *this;
    }
    ~ComPtr() { Reset(); }
    void Reset() {
        if (p_) {
            p_->Release();
            p_ = nullptr;
        }
    }
    T** Put() {
        Reset();
        return &p_;
    }
    T* Get() const { return p_; }
    T* operator->() const { return p_; }
    explicit operator bool() const { return p_ != nullptr; }

   private:
    T* p_ = nullptr;
};

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

using TabKey = std::vector<int>;  // UIA runtime id of a tab

struct Command {
    enum Type { Switch, Commit } type;
    int dir;
    HWND hwnd;
};

constexpr ULONG_PTR kInjectedMarker = 0x4D525554;  // "MRUT"

std::atomic<bool> g_holdCtrlToCycle{true};
std::atomic<int> g_pollIntervalMs{250};

HANDLE g_hookThread;
DWORD g_hookThreadId;
HANDLE g_workerThread;
HANDLE g_stopEvent;
HANDLE g_wakeEvent;

std::mutex g_cmdMutex;
std::deque<Command> g_cmds;

// Used only by the hook thread.
bool g_tabSwallowed;
bool g_ctrlSession;

void PushCommand(Command cmd) {
    {
        std::lock_guard<std::mutex> lock(g_cmdMutex);
        g_cmds.push_back(cmd);
    }
    SetEvent(g_wakeEvent);
}

bool IsKeyDown(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

HWND GetOurChromeForegroundWindow() {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd)
        return nullptr;
    hwnd = GetAncestor(hwnd, GA_ROOT);
    if (!hwnd)
        return nullptr;

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId())
        return nullptr;

    WCHAR cls[64];
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) ||
        wcscmp(cls, L"Chrome_WidgetWin_1") != 0)
        return nullptr;

    return hwnd;
}

// Re-sends a native Ctrl(+Shift)+Tab so Chrome handles it as usual.
void SendNativeCtrlTab(int dir) {
    INPUT inputs[6] = {};
    int n = 0;
    auto add = [&](WORD vk, bool up) {
        INPUT& in = inputs[n++];
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = vk;
        in.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
        in.ki.dwExtraInfo = kInjectedMarker;
    };

    bool addCtrl = !IsKeyDown(VK_CONTROL);
    bool addShift = dir < 0 && !IsKeyDown(VK_SHIFT);

    if (addCtrl)
        add(VK_CONTROL, false);
    if (addShift)
        add(VK_SHIFT, false);
    add(VK_TAB, false);
    add(VK_TAB, true);
    if (addShift)
        add(VK_SHIFT, true);
    if (addCtrl)
        add(VK_CONTROL, true);

    SendInput(n, inputs, sizeof(INPUT));
}

// ---------------------------------------------------------------------------
// Keyboard hook thread
// ---------------------------------------------------------------------------

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION)
        return CallNextHookEx(nullptr, nCode, wParam, lParam);

    auto* k = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
    if ((k->flags & LLKHF_INJECTED) && k->dwExtraInfo == kInjectedMarker)
        return CallNextHookEx(nullptr, nCode, wParam, lParam);

    bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;

    if (k->vkCode == VK_TAB) {
        if (down) {
            if (IsKeyDown(VK_CONTROL) && !IsKeyDown(VK_MENU) &&
                !IsKeyDown(VK_LWIN) && !IsKeyDown(VK_RWIN)) {
                if (HWND hwnd = GetOurChromeForegroundWindow()) {
                    int dir = IsKeyDown(VK_SHIFT) ? -1 : 1;
                    PushCommand({Command::Switch, dir, hwnd});
                    g_tabSwallowed = true;
                    g_ctrlSession = true;
                    return 1;
                }
            }
        } else if (g_tabSwallowed) {
            g_tabSwallowed = false;
            return 1;
        }
    } else if (!down && g_ctrlSession &&
               (k->vkCode == VK_LCONTROL || k->vkCode == VK_RCONTROL ||
                k->vkCode == VK_CONTROL)) {
        int other = k->vkCode == VK_LCONTROL ? VK_RCONTROL : VK_LCONTROL;
        if (k->vkCode == VK_CONTROL || !IsKeyDown(other)) {
            g_ctrlSession = false;
            PushCommand({Command::Commit, 0, nullptr});
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

DWORD WINAPI HookThreadProc(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&LowLevelKeyboardProc),
                       &module);

    HHOOK hook =
        SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, module, 0);
    if (!hook) {
        Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
        return 1;
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(hook);
    return 0;
}

// ---------------------------------------------------------------------------
// UI Automation worker thread
// ---------------------------------------------------------------------------

struct WindowState {
    ComPtr<IUIAutomationElement> tabList;
    std::vector<TabKey> mru;  // front = most recent
};

struct Session {
    bool active = false;
    HWND hwnd = nullptr;
    std::vector<TabKey> order;
    int index = 0;
};

struct TabSnapshot {
    std::vector<TabKey> keys;
    std::vector<ComPtr<IUIAutomationElement>> elements;
    int selected = -1;
};

ComPtr<IUIAutomation> g_uia;
ComPtr<IUIAutomationCondition> g_tabItemCondition;
ComPtr<IUIAutomationCacheRequest> g_cacheRequest;
std::map<HWND, WindowState> g_windows;
Session g_session;
DWORD g_suppressPollUntil;

int GetControlType(IUIAutomationElement* el) {
    CONTROLTYPEID type = 0;
    if (FAILED(el->get_CurrentControlType(&type)))
        return 0;
    return type;
}

// Breadth-first search for Chrome's tab strip (a Tab control containing
// TabItems), not descending into web page documents.
ComPtr<IUIAutomationElement> FindTabList(HWND hwnd) {
    ComPtr<IUIAutomationElement> root;
    if (FAILED(g_uia->ElementFromHandle(hwnd, root.Put())) || !root)
        return {};

    ComPtr<IUIAutomationTreeWalker> walker;
    if (FAILED(g_uia->get_ControlViewWalker(walker.Put())) || !walker)
        return {};

    std::deque<std::pair<ComPtr<IUIAutomationElement>, int>> queue;
    queue.push_back({root, 0});
    int visited = 0;

    while (!queue.empty() && visited < 2000) {
        auto [el, depth] = queue.front();
        queue.pop_front();
        visited++;

        int type = GetControlType(el.Get());
        if (type == UIA_TabControlTypeId) {
            ComPtr<IUIAutomationElement> item;
            if (SUCCEEDED(el->FindFirst(TreeScope_Descendants,
                                        g_tabItemCondition.Get(),
                                        item.Put())) &&
                item) {
                return el;
            }
        }

        if (type == UIA_DocumentControlTypeId || depth >= 15)
            continue;

        ComPtr<IUIAutomationElement> child;
        if (FAILED(walker->GetFirstChildElement(el.Get(), child.Put())))
            continue;
        while (child) {
            queue.push_back({child, depth + 1});
            ComPtr<IUIAutomationElement> next;
            if (FAILED(walker->GetNextSiblingElement(child.Get(), next.Put())))
                break;
            child = next;
        }
    }

    return {};
}

bool ReadRuntimeId(IUIAutomationElement* el, TabKey& key) {
    VARIANT v;
    VariantInit(&v);
    if (FAILED(el->GetCachedPropertyValue(UIA_RuntimeIdPropertyId, &v)))
        return false;

    bool ok = false;
    if (v.vt == (VT_ARRAY | VT_I4) && v.parray) {
        LONG lb = 0, ub = -1;
        SafeArrayGetLBound(v.parray, 1, &lb);
        SafeArrayGetUBound(v.parray, 1, &ub);
        int* data = nullptr;
        if (SUCCEEDED(SafeArrayAccessData(v.parray, (void**)&data))) {
            key.assign(data, data + (ub - lb + 1));
            SafeArrayUnaccessData(v.parray);
            ok = !key.empty();
        }
    }
    VariantClear(&v);
    return ok;
}

bool ReadIsSelected(IUIAutomationElement* el) {
    VARIANT v;
    VariantInit(&v);
    bool selected = false;
    if (SUCCEEDED(el->GetCachedPropertyValue(
            UIA_SelectionItemIsSelectedPropertyId, &v)) &&
        v.vt == VT_BOOL) {
        selected = v.boolVal != VARIANT_FALSE;
    }
    VariantClear(&v);
    return selected;
}

bool QueryTabs(IUIAutomationElement* tabList, TabSnapshot& snap) {
    ComPtr<IUIAutomationElementArray> arr;
    if (FAILED(tabList->FindAllBuildCache(TreeScope_Descendants,
                                          g_tabItemCondition.Get(),
                                          g_cacheRequest.Get(), arr.Put())) ||
        !arr)
        return false;

    int len = 0;
    arr->get_Length(&len);
    for (int i = 0; i < len; i++) {
        ComPtr<IUIAutomationElement> el;
        if (FAILED(arr->GetElement(i, el.Put())) || !el)
            continue;
        TabKey key;
        if (!ReadRuntimeId(el.Get(), key))
            continue;
        if (ReadIsSelected(el.Get()))
            snap.selected = (int)snap.keys.size();
        snap.keys.push_back(std::move(key));
        snap.elements.push_back(el);
    }

    return !snap.keys.empty();
}

bool GetTabs(HWND hwnd, TabSnapshot& snap) {
    WindowState& state = g_windows[hwnd];

    for (int attempt = 0; attempt < 2; attempt++) {
        if (!state.tabList) {
            state.tabList = FindTabList(hwnd);
            if (!state.tabList)
                return false;
        }

        snap = {};
        if (QueryTabs(state.tabList.Get(), snap))
            return true;

        // Cached element is stale (e.g. tab strip rebuilt), search again.
        state.tabList.Reset();
    }

    return false;
}

void MoveToFront(std::vector<TabKey>& mru, const TabKey& key) {
    auto it = std::find(mru.begin(), mru.end(), key);
    if (it != mru.end())
        mru.erase(it);
    mru.insert(mru.begin(), key);
}

void UpdateMru(WindowState& state, const TabSnapshot& snap) {
    // Drop closed tabs.
    auto& mru = state.mru;
    mru.erase(std::remove_if(mru.begin(), mru.end(),
                             [&](const TabKey& k) {
                                 return std::find(snap.keys.begin(),
                                                  snap.keys.end(),
                                                  k) == snap.keys.end();
                             }),
              mru.end());

    if (snap.selected >= 0)
        MoveToFront(mru, snap.keys[snap.selected]);
}

bool SelectTab(IUIAutomationElement* el) {
    {
        ComPtr<IUIAutomationSelectionItemPattern> p;
        if (SUCCEEDED(el->GetCurrentPatternAs(
                UIA_SelectionItemPatternId,
                __uuidof(IUIAutomationSelectionItemPattern),
                (void**)p.Put())) &&
            p && SUCCEEDED(p->Select()))
            return true;
    }
    {
        ComPtr<IUIAutomationLegacyIAccessiblePattern> p;
        if (SUCCEEDED(el->GetCurrentPatternAs(
                UIA_LegacyIAccessiblePatternId,
                __uuidof(IUIAutomationLegacyIAccessiblePattern),
                (void**)p.Put())) &&
            p && SUCCEEDED(p->DoDefaultAction()))
            return true;
    }
    {
        ComPtr<IUIAutomationInvokePattern> p;
        if (SUCCEEDED(el->GetCurrentPatternAs(
                UIA_InvokePatternId, __uuidof(IUIAutomationInvokePattern),
                (void**)p.Put())) &&
            p && SUCCEEDED(p->Invoke()))
            return true;
    }
    return false;
}

void CommitSession() {
    if (!g_session.active)
        return;

    auto it = g_windows.find(g_session.hwnd);
    if (it != g_windows.end() && g_session.index >= 0 &&
        g_session.index < (int)g_session.order.size()) {
        MoveToFront(it->second.mru, g_session.order[g_session.index]);
    }

    g_session = {};
    // Give Chrome a moment to apply the switch before sampling again.
    g_suppressPollUntil = GetTickCount() + 400;
}

void HandleSwitch(const Command& cmd) {
    if (g_session.active && g_session.hwnd != cmd.hwnd)
        CommitSession();

    TabSnapshot snap;
    if (!GetTabs(cmd.hwnd, snap) || snap.keys.size() < 2) {
        SendNativeCtrlTab(cmd.dir);
        return;
    }

    WindowState& state = g_windows[cmd.hwnd];

    if (!g_session.active) {
        UpdateMru(state, snap);

        // Recently used tabs first, then never-visited tabs in strip order.
        std::vector<TabKey> order = state.mru;
        for (const auto& k : snap.keys) {
            if (std::find(order.begin(), order.end(), k) == order.end())
                order.push_back(k);
        }

        g_session.active = true;
        g_session.hwnd = cmd.hwnd;
        g_session.order = std::move(order);
        g_session.index = 0;
    } else {
        // Drop tabs that were closed during the session.
        auto& order = g_session.order;
        TabKey current = order[g_session.index];
        order.erase(std::remove_if(order.begin(), order.end(),
                                   [&](const TabKey& k) {
                                       return std::find(snap.keys.begin(),
                                                        snap.keys.end(),
                                                        k) == snap.keys.end();
                                   }),
                    order.end());
        auto it = std::find(order.begin(), order.end(), current);
        g_session.index = it != order.end() ? (int)(it - order.begin()) : 0;
    }

    int n = (int)g_session.order.size();
    if (n < 2) {
        g_session = {};
        SendNativeCtrlTab(cmd.dir);
        return;
    }

    g_session.index = ((g_session.index + cmd.dir) % n + n) % n;
    const TabKey& target = g_session.order[g_session.index];

    auto it = std::find(snap.keys.begin(), snap.keys.end(), target);
    bool ok = it != snap.keys.end() &&
              SelectTab(snap.elements[it - snap.keys.begin()].Get());
    if (!ok) {
        Wh_Log(L"Failed to select tab, falling back to native Ctrl+Tab");
        g_session = {};
        SendNativeCtrlTab(cmd.dir);
        return;
    }

    if (!g_holdCtrlToCycle)
        CommitSession();
}

void Poll() {
    // Forget destroyed windows.
    for (auto it = g_windows.begin(); it != g_windows.end();) {
        if (!IsWindow(it->first))
            it = g_windows.erase(it);
        else
            ++it;
    }

    if (g_session.active)
        return;
    if ((int)(GetTickCount() - g_suppressPollUntil) < 0)
        return;

    HWND hwnd = GetOurChromeForegroundWindow();
    if (!hwnd)
        return;

    TabSnapshot snap;
    if (GetTabs(hwnd, snap))
        UpdateMru(g_windows[hwnd], snap);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    HRESULT hrInit = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    bool ready = false;
    if (SUCCEEDED(CoCreateInstance(__uuidof(CUIAutomation), nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   __uuidof(IUIAutomation),
                                   (void**)g_uia.Put())) &&
        g_uia) {
        VARIANT v;
        VariantInit(&v);
        v.vt = VT_I4;
        v.lVal = UIA_TabItemControlTypeId;
        if (SUCCEEDED(g_uia->CreatePropertyCondition(
                UIA_ControlTypePropertyId, v, g_tabItemCondition.Put())) &&
            SUCCEEDED(g_uia->CreateCacheRequest(g_cacheRequest.Put()))) {
            g_cacheRequest->AddProperty(UIA_RuntimeIdPropertyId);
            g_cacheRequest->AddProperty(UIA_SelectionItemIsSelectedPropertyId);
            ready = true;
        }
    }

    if (!ready)
        Wh_Log(L"Failed to initialize UI Automation");

    HANDLE handles[] = {g_stopEvent, g_wakeEvent};
    DWORD lastPoll = 0;

    while (true) {
        DWORD interval = (DWORD)g_pollIntervalMs.load();
        DWORD res = WaitForMultipleObjects(2, handles, FALSE, interval);
        if (res == WAIT_OBJECT_0)
            break;

        std::deque<Command> cmds;
        {
            std::lock_guard<std::mutex> lock(g_cmdMutex);
            cmds.swap(g_cmds);
        }

        for (const auto& cmd : cmds) {
            if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0)
                break;
            if (!ready) {
                if (cmd.type == Command::Switch)
                    SendNativeCtrlTab(cmd.dir);
                continue;
            }
            if (cmd.type == Command::Switch)
                HandleSwitch(cmd);
            else
                CommitSession();
        }

        if (ready && GetTickCount() - lastPoll >= interval) {
            Poll();
            lastPoll = GetTickCount();
        }
    }

    g_windows.clear();
    g_session = {};
    g_cacheRequest.Reset();
    g_tabItemCondition.Reset();
    g_uia.Reset();

    if (SUCCEEDED(hrInit))
        CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

void LoadSettings() {
    g_holdCtrlToCycle = Wh_GetIntSetting(L"holdCtrlToCycle") != 0;
    int interval = Wh_GetIntSetting(L"pollInterval");
    if (interval < 100)
        interval = 100;
    if (interval > 2000)
        interval = 2000;
    g_pollIntervalMs = interval;
}

BOOL Wh_ModInit() {
    // Only the main browser process owns the tab strip; skip renderer,
    // GPU, utility and other child processes.
    if (wcsstr(GetCommandLineW(), L"--type=")) {
        return FALSE;
    }

    Wh_Log(L"Init (browser process)");
    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_wakeEvent)
        return FALSE;

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    g_hookThread =
        CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, &g_hookThreadId);

    return g_workerThread && g_hookThread;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");

    if (g_hookThread) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, 5000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }

    if (g_workerThread) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }

    if (g_stopEvent)
        CloseHandle(g_stopEvent);
    if (g_wakeEvent)
        CloseHandle(g_wakeEvent);
    g_stopEvent = g_wakeEvent = nullptr;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

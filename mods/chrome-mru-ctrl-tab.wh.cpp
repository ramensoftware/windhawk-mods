// ==WindhawkMod==
// @id              chrome-mru-ctrl-tab
// @name            Chrome MRU Ctrl+Tab
// @description     Ctrl+Tab in Chrome switches to the most recently used tab (like Firefox) instead of the next tab in order
// @description:tr-TR Chrome'da Ctrl+Tab sekmeleri sırayla değil, Firefox'taki gibi en son kullanılan sırayla gezer
// @version         1.0.0
// @author          isousluer
// @github          https://github.com/isousluer
// @homepage        https://github.com/isousluer/chrome-recent-tab-switcher
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -luuid -lshell32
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

History is kept per browser window.

## How it works
The mod runs in its own Windhawk process and isn't injected into the browser.
A low-level keyboard hook intercepts Ctrl+Tab while a browser window is in the
foreground. Tabs are read and activated through Windows UI Automation. The
active tab is sampled whenever the window title changes (Chrome shows the
active tab's title there), with periodic polling as a fallback.

If the tab strip can't be read (e.g. DevTools or app windows), the original
Ctrl+Tab is passed through, so the browser's default behavior is kept there.

## Other browsers
Chrome is the only browser enabled by default. Other Chromium-based browsers
(`msedge.exe`, `brave.exe`, `vivaldi.exe`…) can be added in the settings,
but they haven't been tested.

## Notes
* Using UI Automation makes the browser enable its accessibility support,
  which can cost extra CPU and memory, especially on heavy pages.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- browsers:
  - chrome.exe
  $name: Browsers
  $description: >-
    Executable names of the Chromium-based browsers the mod works in, for
    example msedge.exe or brave.exe.
- holdCtrlToCycle: true
  $name: Hold Ctrl to go deeper into history
  $description: >-
    Enabled: while Ctrl is held, each Tab press moves one step further back in
    the recently-used list (Firefox style). Disabled: Ctrl+Tab and
    Ctrl+Shift+Tab both simply toggle between the two most recent tabs.
- pollInterval: 500
  $name: Fallback polling interval (ms)
  $description: >-
    The active tab is sampled whenever the window title changes. This interval
    is a fallback for tab switches the title doesn't reveal, such as two tabs
    with the same title (100-5000).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <oleauto.h>
#include <shellapi.h>
#include <uiautomation.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <deque>
#include <initializer_list>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

using Microsoft::WRL::ComPtr;

// ---------------------------------------------------------------------------
// Shared state
// ---------------------------------------------------------------------------

using TabKey = std::vector<int>;  // UIA runtime id of a tab

struct Command {
    enum Type { Switch, Commit } type;
    int dir;
    HWND hwnd;
};

constexpr ULONG_PTR kInjectedMarker = 0x4D525554;  // "MRUT"
constexpr DWORD kNoTabStripRetryMs = 3000;
constexpr DWORD kSampleDelayMs = 60;
constexpr DWORD kPidCacheLifetimeMs = 30000;

std::atomic<bool> g_holdCtrlToCycle{true};
std::atomic<int> g_pollIntervalMs{500};
std::atomic<bool> g_sampleRequested{false};

HANDLE g_hookThread;
HANDLE g_workerThread;
HANDLE g_stopEvent;
HANDLE g_wakeEvent;

std::mutex g_cmdMutex;
std::deque<Command> g_cmds;

// Browser executable names and a per-process cache of whether a process is
// one of them. Used by both threads.
std::mutex g_browserMutex;
std::vector<std::wstring> g_browserNames;
std::unordered_map<DWORD, bool> g_pidCache;
DWORD g_pidCacheTime;

void PushCommand(Command cmd) {
    {
        std::lock_guard<std::mutex> lock(g_cmdMutex);
        g_cmds.push_back(cmd);
    }
    SetEvent(g_wakeEvent);
}

void RequestSample() {
    if (!g_sampleRequested.exchange(true))
        SetEvent(g_wakeEvent);
}

bool IsStopping() {
    return WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0;
}

bool IsKeyDown(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

bool IsBrowserProcess(DWORD pid) {
    std::lock_guard<std::mutex> lock(g_browserMutex);

    DWORD now = GetTickCount();
    if (now - g_pidCacheTime > kPidCacheLifetimeMs) {
        g_pidCache.clear();
        g_pidCacheTime = now;
    }

    auto it = g_pidCache.find(pid);
    if (it != g_pidCache.end())
        return it->second;

    bool result = false;
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process) {
        WCHAR path[MAX_PATH * 2];
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(process, 0, path, &size)) {
            PCWSTR name = wcsrchr(path, L'\\');
            name = name ? name + 1 : path;
            for (const auto& browser : g_browserNames) {
                if (_wcsicmp(browser.c_str(), name) == 0) {
                    result = true;
                    break;
                }
            }
        }
        CloseHandle(process);
    }

    g_pidCache[pid] = result;
    return result;
}

// `hwnd` must be a top-level window.
bool IsBrowserWindow(HWND hwnd, DWORD* pidOut = nullptr) {
    WCHAR cls[64];
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) ||
        wcscmp(cls, L"Chrome_WidgetWin_1") != 0)
        return false;

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid || !IsBrowserProcess(pid))
        return false;

    if (pidOut)
        *pidOut = pid;
    return true;
}

HWND GetBrowserForegroundWindow() {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd)
        return nullptr;
    hwnd = GetAncestor(hwnd, GA_ROOT);
    if (!hwnd || !IsBrowserWindow(hwnd))
        return nullptr;
    return hwnd;
}

// Re-sends a native Ctrl(+Shift)+Tab so the browser handles it as usual.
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
// Hook thread: keyboard hook and window events
// ---------------------------------------------------------------------------

// Used only by the hook thread.
bool g_tabSwallowed;
bool g_ctrlSession;
HWINEVENTHOOK g_nameChangeHook;
DWORD g_nameChangeHookPid;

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
                if (HWND hwnd = GetBrowserForegroundWindow()) {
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

void CALLBACK WinEventProc(HWINEVENTHOOK hook,
                           DWORD event,
                           HWND hwnd,
                           LONG idObject,
                           LONG idChild,
                           DWORD eventThread,
                           DWORD eventTime);

// Listens for title changes only in the browser process that owns the
// foreground window, so the hook isn't flooded by every process's events.
void UpdateNameChangeHook(DWORD pid) {
    if (pid == g_nameChangeHookPid)
        return;

    if (g_nameChangeHook) {
        UnhookWinEvent(g_nameChangeHook);
        g_nameChangeHook = nullptr;
    }
    g_nameChangeHookPid = 0;

    if (pid) {
        g_nameChangeHook = SetWinEventHook(
            EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE, nullptr,
            WinEventProc, pid, 0, WINEVENT_OUTOFCONTEXT);
        if (g_nameChangeHook)
            g_nameChangeHookPid = pid;
    }
}

void OnForegroundChanged(HWND hwnd) {
    HWND root = hwnd ? GetAncestor(hwnd, GA_ROOT) : nullptr;
    DWORD pid = 0;
    if (root && IsBrowserWindow(root, &pid)) {
        UpdateNameChangeHook(pid);
        RequestSample();
    } else {
        UpdateNameChangeHook(0);
    }
}

void CALLBACK WinEventProc(HWINEVENTHOOK,
                           DWORD event,
                           HWND hwnd,
                           LONG idObject,
                           LONG idChild,
                           DWORD,
                           DWORD) {
    if (!hwnd || idObject != OBJID_WINDOW || idChild != CHILDID_SELF)
        return;

    if (event == EVENT_SYSTEM_FOREGROUND) {
        OnForegroundChanged(hwnd);
        return;
    }

    // EVENT_OBJECT_NAMECHANGE: the browser window's title follows the
    // active tab, so a title change is a hint that the active tab changed.
    if (GetAncestor(hwnd, GA_ROOT) != hwnd)
        return;
    HWND fg = GetForegroundWindow();
    if (fg && GetAncestor(fg, GA_ROOT) == hwnd)
        RequestSample();
}

DWORD WINAPI HookThreadProc(LPVOID) {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&LowLevelKeyboardProc),
                       &module);

    HHOOK keyboardHook =
        SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, module, 0);
    if (!keyboardHook) {
        Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
        return 1;
    }

    HWINEVENTHOOK foregroundHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    if (!foregroundHook)
        Wh_Log(L"SetWinEventHook failed: %u", GetLastError());

    OnForegroundChanged(GetForegroundWindow());

    while (MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE,
                                     QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    UpdateNameChangeHook(0);
    if (foregroundHook)
        UnhookWinEvent(foregroundHook);
    UnhookWindowsHookEx(keyboardHook);
    return 0;
}

// ---------------------------------------------------------------------------
// Worker thread: UI Automation
// ---------------------------------------------------------------------------

// All UI Automation objects live in this class, which is created on the
// worker thread's stack. They are released on that thread before
// CoUninitialize, and never by global destructors at process exit.
class Worker {
   public:
    bool Init();
    void Run();

   private:
    struct WindowState {
        ComPtr<IUIAutomationElement> tabList;
        bool noTabStrip = false;
        DWORD noTabStripRetryAt = 0;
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

    ComPtr<IUIAutomationElement> FindTabList(HWND hwnd);
    bool QueryTabs(IUIAutomationElement* tabList, TabSnapshot& snap);
    bool GetTabs(HWND hwnd, TabSnapshot& snap);
    void UpdateMru(WindowState& state, const TabSnapshot& snap);
    void CommitSession();
    void HandleSwitch(const Command& cmd);
    void Sample();

    ComPtr<IUIAutomation> uia_;
    ComPtr<IUIAutomationCondition> tabItemCondition_;
    ComPtr<IUIAutomationCacheRequest> cacheRequest_;
    std::map<HWND, WindowState> windows_;
    Session session_;
    DWORD suppressSampleUntil_ = 0;
};

int GetControlType(IUIAutomationElement* el) {
    CONTROLTYPEID type = 0;
    if (FAILED(el->get_CurrentControlType(&type)))
        return 0;
    return type;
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
        if (SUCCEEDED(SafeArrayAccessData(
                v.parray, reinterpret_cast<void**>(&data)))) {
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

bool SelectTab(IUIAutomationElement* el) {
    {
        ComPtr<IUIAutomationSelectionItemPattern> p;
        if (SUCCEEDED(el->GetCurrentPatternAs(
                UIA_SelectionItemPatternId,
                __uuidof(IUIAutomationSelectionItemPattern),
                reinterpret_cast<void**>(p.GetAddressOf()))) &&
            p && SUCCEEDED(p->Select()))
            return true;
    }
    {
        ComPtr<IUIAutomationLegacyIAccessiblePattern> p;
        if (SUCCEEDED(el->GetCurrentPatternAs(
                UIA_LegacyIAccessiblePatternId,
                __uuidof(IUIAutomationLegacyIAccessiblePattern),
                reinterpret_cast<void**>(p.GetAddressOf()))) &&
            p && SUCCEEDED(p->DoDefaultAction()))
            return true;
    }
    {
        ComPtr<IUIAutomationInvokePattern> p;
        if (SUCCEEDED(el->GetCurrentPatternAs(
                UIA_InvokePatternId, __uuidof(IUIAutomationInvokePattern),
                reinterpret_cast<void**>(p.GetAddressOf()))) &&
            p && SUCCEEDED(p->Invoke()))
            return true;
    }
    return false;
}

void MoveToFront(std::vector<TabKey>& mru, const TabKey& key) {
    auto it = std::find(mru.begin(), mru.end(), key);
    if (it != mru.end())
        mru.erase(it);
    mru.insert(mru.begin(), key);
}

void RemoveMissing(std::vector<TabKey>& list, const std::vector<TabKey>& keys) {
    list.erase(std::remove_if(list.begin(), list.end(),
                              [&](const TabKey& k) {
                                  return std::find(keys.begin(), keys.end(),
                                                   k) == keys.end();
                              }),
               list.end());
}

bool Worker::Init() {
    if (FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(uia_.ReleaseAndGetAddressOf()))))
        return false;

    VARIANT v;
    VariantInit(&v);
    v.vt = VT_I4;
    v.lVal = UIA_TabItemControlTypeId;
    if (FAILED(uia_->CreatePropertyCondition(UIA_ControlTypePropertyId, v,
                                             &tabItemCondition_)) ||
        FAILED(uia_->CreateCacheRequest(&cacheRequest_)))
        return false;

    cacheRequest_->AddProperty(UIA_RuntimeIdPropertyId);
    cacheRequest_->AddProperty(UIA_SelectionItemIsSelectedPropertyId);
    return true;
}

// Breadth-first search for the tab strip (a Tab control containing TabItems),
// not descending into web page documents.
ComPtr<IUIAutomationElement> Worker::FindTabList(HWND hwnd) {
    ComPtr<IUIAutomationElement> root;
    if (FAILED(uia_->ElementFromHandle(hwnd, &root)) || !root)
        return {};

    ComPtr<IUIAutomationTreeWalker> walker;
    if (FAILED(uia_->get_ControlViewWalker(&walker)) || !walker)
        return {};

    std::deque<std::pair<ComPtr<IUIAutomationElement>, int>> queue;
    queue.emplace_back(std::move(root), 0);
    int visited = 0;

    while (!queue.empty() && visited < 2000) {
        if (IsStopping())
            return {};

        ComPtr<IUIAutomationElement> el = std::move(queue.front().first);
        int depth = queue.front().second;
        queue.pop_front();
        visited++;

        int type = GetControlType(el.Get());
        if (type == UIA_TabControlTypeId) {
            ComPtr<IUIAutomationElement> item;
            if (SUCCEEDED(el->FindFirst(TreeScope_Descendants,
                                        tabItemCondition_.Get(), &item)) &&
                item) {
                return el;
            }
        }

        if (type == UIA_DocumentControlTypeId || depth >= 15)
            continue;

        ComPtr<IUIAutomationElement> child;
        if (FAILED(walker->GetFirstChildElement(el.Get(), &child)))
            continue;
        while (child) {
            ComPtr<IUIAutomationElement> next;
            HRESULT hr = walker->GetNextSiblingElement(child.Get(), &next);
            queue.emplace_back(std::move(child), depth + 1);
            if (FAILED(hr))
                break;
            child = std::move(next);
        }
    }

    return {};
}

bool Worker::QueryTabs(IUIAutomationElement* tabList, TabSnapshot& snap) {
    ComPtr<IUIAutomationElementArray> arr;
    if (FAILED(tabList->FindAllBuildCache(TreeScope_Descendants,
                                          tabItemCondition_.Get(),
                                          cacheRequest_.Get(), &arr)) ||
        !arr)
        return false;

    int len = 0;
    arr->get_Length(&len);
    for (int i = 0; i < len; i++) {
        ComPtr<IUIAutomationElement> el;
        if (FAILED(arr->GetElement(i, &el)) || !el)
            continue;
        TabKey key;
        if (!ReadRuntimeId(el.Get(), key))
            continue;
        if (ReadIsSelected(el.Get()))
            snap.selected = (int)snap.keys.size();
        snap.keys.push_back(std::move(key));
        snap.elements.push_back(std::move(el));
    }

    return !snap.keys.empty();
}

bool Worker::GetTabs(HWND hwnd, TabSnapshot& snap) {
    WindowState& state = windows_[hwnd];

    for (int attempt = 0; attempt < 2; attempt++) {
        if (!state.tabList) {
            // Windows without a tab strip (DevTools, app windows) aren't
            // searched again on every call.
            if (state.noTabStrip &&
                (int)(GetTickCount() - state.noTabStripRetryAt) < 0)
                return false;

            state.tabList = FindTabList(hwnd);
            if (!state.tabList) {
                state.noTabStrip = true;
                state.noTabStripRetryAt = GetTickCount() + kNoTabStripRetryMs;
                return false;
            }
            state.noTabStrip = false;
        }

        snap = {};
        if (QueryTabs(state.tabList.Get(), snap))
            return true;

        // Cached element is stale (e.g. tab strip rebuilt), search again.
        state.tabList.Reset();
    }

    return false;
}

void Worker::UpdateMru(WindowState& state, const TabSnapshot& snap) {
    RemoveMissing(state.mru, snap.keys);  // Drop closed tabs.
    if (snap.selected >= 0)
        MoveToFront(state.mru, snap.keys[snap.selected]);
}

void Worker::CommitSession() {
    if (!session_.active)
        return;

    auto it = windows_.find(session_.hwnd);
    if (it != windows_.end() && session_.index >= 0 &&
        session_.index < (int)session_.order.size()) {
        MoveToFront(it->second.mru, session_.order[session_.index]);
    }

    session_ = {};
    // Give the browser a moment to apply the switch before sampling again.
    suppressSampleUntil_ = GetTickCount() + 400;
}

void Worker::HandleSwitch(const Command& cmd) {
    if (session_.active && session_.hwnd != cmd.hwnd)
        CommitSession();

    TabSnapshot snap;
    if (!GetTabs(cmd.hwnd, snap) || snap.keys.size() < 2) {
        session_ = {};
        SendNativeCtrlTab(cmd.dir);
        return;
    }

    WindowState& state = windows_[cmd.hwnd];

    if (!session_.active) {
        UpdateMru(state, snap);

        // Recently used tabs first, then never-visited tabs in strip order.
        std::vector<TabKey> order = state.mru;
        for (const auto& k : snap.keys) {
            if (std::find(order.begin(), order.end(), k) == order.end())
                order.push_back(k);
        }

        session_.active = true;
        session_.hwnd = cmd.hwnd;
        session_.order = std::move(order);
        session_.index = 0;
    } else {
        // Drop tabs that were closed during the session.
        TabKey current = session_.order[session_.index];
        RemoveMissing(session_.order, snap.keys);
        auto it = std::find(session_.order.begin(), session_.order.end(),
                            current);
        session_.index =
            it != session_.order.end() ? (int)(it - session_.order.begin()) : 0;
    }

    int n = (int)session_.order.size();
    if (n < 2) {
        session_ = {};
        SendNativeCtrlTab(cmd.dir);
        return;
    }

    bool hold = g_holdCtrlToCycle;
    if (hold) {
        session_.index = ((session_.index + cmd.dir) % n + n) % n;
    } else {
        // Toggle mode: both directions go to the previous tab.
        session_.index = 1;
    }

    const TabKey& target = session_.order[session_.index];
    auto it = std::find(snap.keys.begin(), snap.keys.end(), target);
    bool ok = it != snap.keys.end() &&
              SelectTab(snap.elements[it - snap.keys.begin()].Get());
    if (!ok) {
        Wh_Log(L"Failed to select tab, falling back to native Ctrl+Tab");
        session_ = {};
        SendNativeCtrlTab(cmd.dir);
        return;
    }

    if (!hold)
        CommitSession();
}

void Worker::Sample() {
    // Forget destroyed windows.
    for (auto it = windows_.begin(); it != windows_.end();) {
        if (!IsWindow(it->first))
            it = windows_.erase(it);
        else
            ++it;
    }

    if (session_.active)
        return;
    if ((int)(GetTickCount() - suppressSampleUntil_) < 0)
        return;

    HWND hwnd = GetBrowserForegroundWindow();
    if (!hwnd)
        return;

    TabSnapshot snap;
    if (GetTabs(hwnd, snap))
        UpdateMru(windows_[hwnd], snap);
}

void Worker::Run() {
    HANDLE handles[] = {g_stopEvent, g_wakeEvent};
    DWORD lastPoll = GetTickCount();
    bool sampleDue = false;
    DWORD sampleDueAt = 0;

    while (true) {
        DWORD now = GetTickCount();
        DWORD interval = (DWORD)g_pollIntervalMs.load();
        DWORD sincePoll = now - lastPoll;
        DWORD timeout = sincePoll >= interval ? 0 : interval - sincePoll;
        if (sampleDue) {
            int left = (int)(sampleDueAt - now);
            timeout = std::min<DWORD>(timeout, left > 0 ? left : 0);
        }

        if (WaitForMultipleObjects(2, handles, FALSE, timeout) ==
            WAIT_OBJECT_0)
            break;

        if (g_sampleRequested.exchange(false) && !sampleDue) {
            // Sample slightly later, so the browser has updated its tab strip.
            sampleDue = true;
            sampleDueAt = GetTickCount() + kSampleDelayMs;
        }

        std::deque<Command> cmds;
        {
            std::lock_guard<std::mutex> lock(g_cmdMutex);
            cmds.swap(g_cmds);
        }

        for (const auto& cmd : cmds) {
            if (IsStopping())
                return;
            if (cmd.type == Command::Switch)
                HandleSwitch(cmd);
            else
                CommitSession();
        }

        now = GetTickCount();
        if ((sampleDue && (int)(now - sampleDueAt) >= 0) ||
            now - lastPoll >= interval) {
            sampleDue = false;
            Sample();
            lastPoll = GetTickCount();
        }
    }
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    HRESULT hrInit = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    {
        Worker worker;
        if (worker.Init()) {
            worker.Run();
        } else {
            Wh_Log(L"Failed to initialize UI Automation");
            // Keep Ctrl+Tab working while the mod is enabled.
            HANDLE handles[] = {g_stopEvent, g_wakeEvent};
            while (WaitForMultipleObjects(2, handles, FALSE, INFINITE) !=
                   WAIT_OBJECT_0) {
                std::deque<Command> cmds;
                {
                    std::lock_guard<std::mutex> lock(g_cmdMutex);
                    cmds.swap(g_cmds);
                }
                for (const auto& cmd : cmds) {
                    if (cmd.type == Command::Switch)
                        SendNativeCtrlTab(cmd.dir);
                }
            }
        }
    }  // UI Automation objects are released here, before CoUninitialize.

    if (SUCCEEDED(hrInit))
        CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Tool mod callbacks
// ---------------------------------------------------------------------------

void LoadSettings() {
    g_holdCtrlToCycle = Wh_GetIntSetting(L"holdCtrlToCycle") != 0;

    int interval = Wh_GetIntSetting(L"pollInterval");
    g_pollIntervalMs = std::clamp(interval, 100, 5000);

    std::vector<std::wstring> names;
    for (int i = 0;; i++) {
        PCWSTR name = Wh_GetStringSetting(L"browsers[%d]", i);
        bool done = !*name;
        if (!done) {
            std::wstring s = name;
            s.erase(0, s.find_first_not_of(L" \t"));
            s.erase(s.find_last_not_of(L" \t") + 1);
            if (!s.empty())
                names.push_back(std::move(s));
        }
        Wh_FreeStringSetting(name);
        if (done)
            break;
    }

    std::lock_guard<std::mutex> lock(g_browserMutex);
    g_browserNames = std::move(names);
    g_pidCache.clear();
}

// Stops both threads and closes all handles. Safe to call with any subset of
// the objects created.
void StopThreads() {
    if (g_stopEvent)
        SetEvent(g_stopEvent);

    for (HANDLE* thread : {&g_hookThread, &g_workerThread}) {
        if (!*thread)
            continue;
        // UI Automation calls end at their own timeouts, so this only fails
        // if something is badly stuck. The tool process exits right after
        // uninit, so exiting now is safe.
        if (WaitForSingleObject(*thread, 30000) != WAIT_OBJECT_0) {
            Wh_Log(L"Thread did not exit in time");
            ExitProcess(1);
        }
        CloseHandle(*thread);
        *thread = nullptr;
    }

    for (HANDLE* event : {&g_stopEvent, &g_wakeEvent}) {
        if (*event) {
            CloseHandle(*event);
            *event = nullptr;
        }
    }
}

BOOL WhTool_ModInit() {
    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_wakeEvent) {
        StopThreads();
        return FALSE;
    }

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    g_hookThread =
        CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread || !g_hookThread) {
        StopThreads();
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
}

void WhTool_ModUninit() {
    StopThreads();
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

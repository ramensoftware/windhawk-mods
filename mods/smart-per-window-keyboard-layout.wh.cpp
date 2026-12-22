// ==WindhawkMod==
// @id              smart-per-window-keyboard-layout
// @name            Smart Per-Window Keyboard Layout
// @description     Remember keyboard layouts per window and set application defaults
// @version         2.1.1
// @author          Igor
// @github          https://github.com/laneravennoir
// @include         explorer.exe
// @compilerOptions -luser32 -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Smart Per-Window Keyboard Layout
The first time a window is seen, the mod looks up its executable name.
After that it remembers changes separately for each window until it closes
or the mod stops. New defaults apply to newly tracked windows.

For a new Notepad window with a default, the first request waits for
350 ms of stable focus. If focus does not settle within two seconds,
the mod skips the default and learns the current layout.

* Choose an already active layout in the target app and press **Ctrl+Alt+F10**
  to save it as the default for that executable. **Ctrl+Alt+F11** removes
  the shortcut assignment and reveals any matching Settings rule.
* In Settings, use a file name such as `blender.exe`. Windhawk 2.0 offers a
  dropdown. On 1.7.3 the field accepts the exact key shown in brackets in
  the F10 debug log, including the slash. The first matching rule wins.
  Keep process names contiguous. A saved shortcut takes priority, even
  if its layout is unavailable.
* Disable **Remember other windows** to skip new windows without a usable
  default. Disable shortcuts if they interfere with another app.
* By default the mod enables the Windows per-thread input setting for
  your account. This persists after unloading. To undo it, disable automatic
  configuration and change the option in Advanced keyboard settings.

Only loaded layouts are requested. The mod never installs, loads, removes
or edits keyboard layouts. Custom layout names are best effort. Reassign
a default if its identifier changes after sign-in. Elevated apps, IMEs and
apps that reject language requests may not switch.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- rules:
  - process: blender.exe
    $name: Executable name
  - initialLayout: ""
    $name: Initial layout (loaded layouts only)
    #! $dynamicSelect: true
  $name: Application defaults
- configureWindows: true
  $name: Enable Windows per-thread input mode (persists after unload)
- rememberOtherWindows: true
  $name: Remember other windows
- enableHotkeys: true
  $name: Enable Ctrl+Alt+F10/F11 assignment shortcuts
*/
// ==/WindhawkModSettings==

#include <algorithm>
#include <cwchar>
#include <cwctype>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <windows.h>

struct Layout
{
    HKL h;
    std::wstring key, label;
};
struct State
{
    DWORD pid, tid;
    HKL h;
    bool startingNotepad = false;
};
static HANDLE stopEvent, worker;
static volatile LONG changed;
static std::vector<Layout> layouts;
static std::unordered_map<HWND, State> states;

static std::wstring Hex(DWORD n)
{
    wchar_t b[16];
    swprintf(b, 16, L"%08lX", (unsigned long)n);
    return b;
}
static std::wstring RegText(HKEY k, PCWSTR name)
{
    wchar_t b[512] = {};
    DWORD bytes = sizeof(b), type = 0;
    if (RegQueryValueExW(k, name, nullptr, &type, (BYTE *)b, &bytes) != ERROR_SUCCESS || type != REG_SZ)
        return {};
    b[511] = 0;
    return b;
}
struct RegistryKey
{
    HKEY handle = nullptr;
    ~RegistryKey()
    {
        if (handle)
            RegCloseKey(handle);
    }
};

static bool ParseHex(PCWSTR text, size_t length, DWORD &value)
{
    if (!length || length > 8 || wcslen(text) != length)
        return false;
    for (size_t i = 0; i < length; ++i)
        if (!iswxdigit(text[i]))
            return false;
    value = wcstoul(text, nullptr, 16);
    return true;
}

// Registry metadata is only a hint. Never resolve an HKL from a language ID.
static std::vector<Layout> Describe(const std::vector<HKL> &handles)
{
    std::vector<Layout> result;
    for (auto h : handles)
        result.push_back({h, {}, {}});
    RegistryKey root;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Keyboard Layouts", 0, KEY_READ,
                      &root.handle) == ERROR_SUCCESS)
    {
        for (DWORD i = 0;; ++i)
        {
            wchar_t name[64];
            DWORD len = ARRAYSIZE(name), id;
            LONG status = RegEnumKeyExW(root.handle, i, name, &len, nullptr, nullptr, nullptr, nullptr);
            if (status == ERROR_MORE_DATA)
                continue;
            if (status != ERROR_SUCCESS)
                break;
            if (len != 8 || !ParseHex(name, len, id))
                continue;
            RegistryKey key;
            if (RegOpenKeyExW(root.handle, name, 0, KEY_QUERY_VALUE, &key.handle) != ERROR_SUCCESS)
                continue;
            auto lid = RegText(key.handle, L"Layout Id");
            DWORD number = 0;
            bool valid = ParseHex(lid.c_str(), lid.size(), number);
            for (auto &l : result)
            {
                DWORD raw = (DWORD)(ULONG_PTR)l.h;
                WORD hi = HIWORD(raw);
                bool match =
                    (hi & 0xF000) == 0xF000 ? valid && number == (hi & 0xFFF) && LOWORD(id) == LOWORD(raw) : id == hi;
                if (!match)
                    continue;
                if (!l.key.empty())
                {
                    l.key = L"?";
                    l.label.clear();
                }
                else
                {
                    l.key = name;
                    l.label = RegText(key.handle, L"Layout Text");
                }
            }
        }
    }
    for (auto &l : result)
    {
        if (l.key == L"?")
            l.key.clear();
        l.key = Hex((DWORD)(ULONG_PTR)l.h) + L"/" + l.key;
        if (l.label.empty())
            l.label = L"Existing layout";
        l.label += L" [" + l.key + L"]";
    }
    return result;
}
static std::vector<HKL> LoadedLayouts()
{
    int n = GetKeyboardLayoutList(0, nullptr);
    if (n <= 0)
        return {};
    std::vector<HKL> v(n);
    n = GetKeyboardLayoutList(n, v.data());
    if (n <= 0)
        return {};
    v.resize(n);
    return v;
}
static bool Available(HKL h)
{
    auto v = LoadedLayouts();
    return h && std::find(v.begin(), v.end(), h) != v.end();
}
static void RefreshLayouts()
{
    auto v = LoadedLayouts();
    if (v.empty())
        return;
    if (v.size() == layouts.size() &&
        std::equal(v.begin(), v.end(), layouts.begin(), [](HKL h, const Layout &l) { return h == l.h; }))
        return;
    // Remove the options we published previously (including across reloads).
    wchar_t old[16384] = {};
    Wh_GetStringValue(L"publishedLayoutKeys", old, ARRAYSIZE(old));
    std::wstring s = old;
    size_t pos = 0;
    const std::wstring prefix = L"::wh_select_option::rules.initialLayout::";
    while (pos < s.size())
    {
        size_t end = s.find(L'\n', pos);
        if (end == std::wstring::npos)
            end = s.size();
        Wh_DeleteValue((prefix + s.substr(pos, end - pos)).c_str());
        pos = end + 1;
    }
    auto next = Describe(v);
    for (auto &entry : states)
    {
        HKL h = entry.second.h;
        auto same = [h](const Layout &l) { return l.h == h; };
        auto a = std::find_if(layouts.begin(), layouts.end(), same);
        auto b = std::find_if(next.begin(), next.end(), same);
        if (a == layouts.end() || b == next.end() || a->key != b->key)
            entry.second.h = nullptr;
    }
    layouts.swap(next);
    s.clear();
    for (const auto &l : layouts)
    {
        if (!Wh_SetStringValue((prefix + l.key).c_str(), l.label.c_str()))
        {
            Wh_Log(L"Could not publish layout option");
        }
        s += l.key + L"\n";
    }
    Wh_SetStringValue(L"publishedLayoutKeys", s.c_str());
}
static HKL Resolve(const std::wstring &key)
{
    if (key.empty())
        return nullptr;
    for (const auto &l : layouts)
        if (l.key == key && Available(l.h))
            return l.h;
    return nullptr;
}
static std::wstring Exe(DWORD pid)
{
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p)
        return {};
    wchar_t b[32768];
    DWORD n = ARRAYSIZE(b);
    BOOL ok = QueryFullProcessImageNameW(p, 0, b, &n);
    CloseHandle(p);
    if (!ok)
        return {};
    std::wstring s(b, n);
    s = s.substr(s.find_last_of(L"\\/") + 1);
    for (auto &c : s)
        c = towlower(c);
    return s;
}
static std::wstring Binding(const std::wstring &exe)
{
    return L"assignment_" + exe;
}
static std::wstring Setting(PCWSTR format, int index)
{
    PCWSTR value = Wh_GetStringSetting(format, index);
    if (!value)
        return {};
    std::unique_ptr<const WCHAR, decltype(&Wh_FreeStringSetting)> guard(value, Wh_FreeStringSetting);
    return value;
}

static HKL Default(const std::wstring &exe)
{
    if (exe.empty())
        return nullptr;
    wchar_t b[256] = {};
    Wh_GetStringValue(Binding(exe).c_str(), b, ARRAYSIZE(b));
    if (*b)
        return Resolve(b); // Never substitute a different layout if missing.
    for (int i = 0; i < 512; ++i)
    {
        auto name = Setting(L"rules[%d].process", i);
        if (name.empty())
            break;
        if (!_wcsicmp(name.c_str(), exe.c_str()))
            return Resolve(Setting(L"rules[%d].initialLayout", i));
    }
    return nullptr;
}
static HWND Focused(HWND w, DWORD tid)
{
    GUITHREADINFO g = {};
    g.cbSize = sizeof(g);
    if (GetGUIThreadInfo(tid, &g) && g.hwndFocus && GetAncestor(g.hwndFocus, GA_ROOT) == w)
        return g.hwndFocus;
    return nullptr;
}
static HWND Target(HWND w, DWORD tid)
{
    HWND focus = Focused(w, tid);
    return focus ? focus : w;
}
static HKL Read(HWND w, DWORD tid)
{
    DWORD t = GetWindowThreadProcessId(Target(w, tid), nullptr);
    return t ? GetKeyboardLayout(t) : nullptr;
}
static bool SameWindow(HWND w, DWORD pid, DWORD tid)
{
    DWORD current = 0;
    return tid && GetWindowThreadProcessId(w, &current) == tid && current == pid;
}

static void Apply(HWND w, const State &state, HWND expectedFocus = nullptr)
{
    if (!state.h || !Available(state.h))
        return;
    HWND target = expectedFocus ? expectedFocus : Target(w, state.tid);
    DWORD input = GetWindowThreadProcessId(target, nullptr);
    HKL active = input ? GetKeyboardLayout(input) : nullptr;
    if (!active || !SameWindow(w, state.pid, state.tid) || GetForegroundWindow() != w ||
        (expectedFocus ? Focused(w, state.tid) : Target(w, state.tid)) != target)
        return;
    if (active == state.h)
    {
        if (expectedFocus)
            Wh_Log(L"Notepad startup: layout already active, no request");
        return;
    }
    if (!PostMessageW(target, WM_INPUTLANGCHANGEREQUEST, 0, (LPARAM)state.h))
    {
        Wh_Log(L"Layout request failed: %lu", GetLastError());
    }
    else if (expectedFocus)
    {
        Wh_Log(L"Notepad startup: posted layout request");
    }
}
static bool Ignore(HWND w)
{
    wchar_t c[128] = {};
    GetClassNameW(w, c, ARRAYSIZE(c));
    return !wcscmp(c, L"Shell_TrayWnd") || !wcscmp(c, L"Shell_SecondaryTrayWnd") || !wcscmp(c, L"Progman") ||
           !wcscmp(c, L"WorkerW") || !wcscmp(c, L"MultitaskingViewFrame") || !wcscmp(c, L"ForegroundStaging");
}
static void Configure()
{
    if (!Wh_GetIntSetting(L"configureWindows"))
        return;
    BOOL on = FALSE;
    if (SystemParametersInfoW(SPI_GETTHREADLOCALINPUTSETTINGS, 0, &on, 0) && !on)
    {
        if (!SystemParametersInfoW(SPI_SETTHREADLOCALINPUTSETTINGS, 0, (PVOID)(ULONG_PTR)TRUE,
                                   SPIF_UPDATEINIFILE | SPIF_SENDCHANGE))
            Wh_Log(L"Input mode change failed: %lu", GetLastError());
    }
}
static void Capture(bool clear)
{
    HWND w = GetForegroundWindow();
    if (!w || Ignore(w))
        return;
    DWORD pid = 0, tid = GetWindowThreadProcessId(w, &pid);
    auto exe = Exe(pid);
    if (exe.empty())
        return;
    if (!SameWindow(w, pid, tid) || GetForegroundWindow() != w)
        return;
    if (clear)
    {
        if (Wh_DeleteValue(Binding(exe).c_str()))
        {
            Wh_Log(L"Removed assignment: %s", exe.c_str());
        }
        return;
    }
    RefreshLayouts();
    HKL h = Read(w, tid);
    for (const auto &l : layouts)
        if (l.h == h && Available(h) && SameWindow(w, pid, tid) && GetForegroundWindow() == w)
        {
            if (Wh_SetStringValue(Binding(exe).c_str(), l.key.c_str()))
            {
                states[w] = {pid, tid, h};
                Wh_Log(L"Saved %s: %s", exe.c_str(), l.label.c_str());
            }
            return;
        }
}

struct Shortcut
{
    UINT key;
    PCWSTR name;
    ATOM atom = 0;

    void Reset()
    {
        if (atom)
        {
            UnregisterHotKey(nullptr, atom);
            GlobalDeleteAtom(atom);
            atom = 0;
        }
    }

    void Enable(bool enabled)
    {
        if (!enabled)
            return Reset();
        if (atom)
            return;
        atom = GlobalAddAtomW(name);
        if (!atom || !RegisterHotKey(nullptr, atom, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, key))
        {
            DWORD error = GetLastError();
            if (atom)
                GlobalDeleteAtom(atom);
            atom = 0;
            Wh_Log(L"Ctrl+Alt+F%u unavailable: %lu", key - VK_F1 + 1, error);
        }
    }

    bool Matches(const MSG &msg) const
    {
        return atom && !msg.hwnd && msg.message == WM_HOTKEY && msg.wParam == atom && HIWORD(msg.lParam) == key &&
               (LOWORD(msg.lParam) & ~MOD_NOREPEAT) == (MOD_CONTROL | MOD_ALT);
    }

    ~Shortcut()
    {
        Reset();
    }
};

// Out-of-context callbacks run on the worker, possibly reentrantly.
// Defer erasure so that the callback never invalidates a live iterator.
static HWND destroyed[256];
static size_t pending;
static bool overflow;

static void CALLBACK OnDestroy(HWINEVENTHOOK, DWORD, HWND w, LONG object, LONG child, DWORD, DWORD)
{
    if (!w || object != OBJID_WINDOW || child != CHILDID_SELF || states.find(w) == states.end())
        return;
    if (pending < ARRAYSIZE(destroyed))
        destroyed[pending++] = w;
    else
        overflow = true;
}

struct DestroyHook
{
    HWINEVENTHOOK hook =
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY, nullptr, OnDestroy, 0, 0, WINEVENT_OUTOFCONTEXT);
    ~DestroyHook()
    {
        if (hook)
            UnhookWinEvent(hook);
    }
};

struct Tracker
{
    HWND last = nullptr;
    DWORD pid = 0, tid = 0;
    ULONGLONG settle = 0;
    HWND startupFocus = nullptr;
    ULONGLONG focusSince = 0, startupDeadline = 0;

    void ForgetClosed()
    {
        if (overflow)
        {
            states.clear();
            last = nullptr;
            overflow = false;
        }
        while (pending)
        {
            HWND w = destroyed[--pending];
            states.erase(w);
            if (last == w)
                last = nullptr;
        }
    }

    void Poll(ULONGLONG now)
    {
        HWND w = GetForegroundWindow();
        if (!w || Ignore(w))
        {
            startupFocus = nullptr;
            return;
        }
        DWORD p = 0, t = GetWindowThreadProcessId(w, &p);
        if (!t)
            return;
        auto i = states.find(w);
        if (i != states.end() && (i->second.pid != p || i->second.tid != t))
        {
            states.erase(i);
            i = states.end();
            last = nullptr;
        }
        if (last != w || pid != p || tid != t)
        {
            last = w;
            pid = p;
            tid = t;
            if (i == states.end())
            {
                auto exe = Exe(p);
                HKL h = Default(exe);
                if (!h && !Wh_GetIntSetting(L"rememberOtherWindows"))
                    return;
                if (!SameWindow(w, p, t) || GetForegroundWindow() != w)
                {
                    last = nullptr;
                    return;
                }
                i = states.emplace(w, State{p, t, h ? h : Read(w, t), h && exe == L"notepad.exe"}).first;
            }
            if (i->second.startingNotepad)
            {
                startupFocus = Focused(w, t);
                focusSince = now;
                startupDeadline = now + 2000;
                Wh_Log(L"Notepad startup: waiting for focus");
                return;
            }
            settle = now + 150;
            Apply(w, i->second);
        }
        else if (i != states.end() && i->second.startingNotepad)
        {
            // Never post to the top-level fallback while the editor is starting.
            auto &state = i->second;
            HWND focus = Focused(w, t);
            if (now >= startupDeadline)
            {
                state.startingNotepad = false;
                state.h = nullptr;
                settle = now;
                Wh_Log(L"Notepad startup: focus timeout, skipped default");
                return;
            }
            if (focus != startupFocus)
            {
                startupFocus = focus;
                focusSince = now;
            }
            if (!focus || now - focusSince < 350)
                return;
            state.startingNotepad = false;
            settle = now + 150;
            Apply(w, state, focus);
        }
        else if (i != states.end() && now >= settle)
        {
            HKL h = Read(w, t);
            if (h && GetForegroundWindow() == w && SameWindow(w, p, t))
                i->second.h = h;
        }
    }
};

static void Monitor()
{
    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    // Additional Explorer processes must not issue competing requests.
    while (true)
    {
        HWND shell = GetShellWindow();
        DWORD owner = 0;
        if (shell && GetWindowThreadProcessId(shell, &owner))
        {
            if (owner != GetCurrentProcessId())
                return;
            break;
        }
        if (WaitForSingleObject(stopEvent, 250) != WAIT_TIMEOUT)
            return;
    }

    DestroyHook events;
    if (!events.hook)
    {
        Wh_Log(L"Window destroy notifications unavailable: %lu", GetLastError());
    }
    Shortcut save{VK_F10, L"Windhawk.smart-per-window-keyboard-layout.save"};
    Shortcut remove{VK_F11, L"Windhawk.smart-per-window-keyboard-layout.remove"};
    auto configure = [&] {
        Configure();
        bool enabled = Wh_GetIntSetting(L"enableHotkeys") != 0;
        save.Enable(enabled);
        remove.Enable(enabled);
        RefreshLayouts();
    };
    configure();
    Tracker tracker;
    ULONGLONG refresh = GetTickCount64();
    while (WaitForSingleObject(stopEvent, 25) == WAIT_TIMEOUT)
    {
        if (InterlockedExchange(&changed, 0))
        {
            configure();
            if (!states.count(tracker.last))
                tracker.last = nullptr;
        }
        for (int n = 0; n < 64 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++n)
        {
            tracker.ForgetClosed();
            if (save.Matches(msg))
                Capture(false);
            if (remove.Matches(msg))
                Capture(true);
        }
        tracker.ForgetClosed();
        auto now = GetTickCount64();
        if (now - refresh >= 2000)
        {
            RefreshLayouts();
            refresh = now;
            for (auto i = states.begin(); i != states.end();)
            {
                if (!SameWindow(i->first, i->second.pid, i->second.tid))
                {
                    if (tracker.last == i->first)
                        tracker.last = nullptr;
                    i = states.erase(i);
                }
                else
                    ++i;
            }
        }
        tracker.Poll(now);
    }
}

static DWORD WINAPI Run(LPVOID)
{
    try
    {
        Monitor();
    }
    catch (...)
    {
        Wh_Log(L"Keyboard layout worker stopped after an exception");
        return 1;
    }
    return 0;
}

BOOL Wh_ModInit()
{
    InterlockedExchange(&changed, 0);
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent)
        return FALSE;
    worker = CreateThread(nullptr, 0, Run, nullptr, 0, nullptr);
    if (!worker)
    {
        CloseHandle(stopEvent);
        stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit()
{
    if (!worker)
        return;
    SetEvent(stopEvent);
    WaitForSingleObject(worker, INFINITE);
    CloseHandle(worker);
    CloseHandle(stopEvent);
    worker = stopEvent = nullptr;
    states.clear();
    layouts.clear();
    pending = 0;
    overflow = false;
}

void Wh_ModSettingsChanged()
{
    InterlockedExchange(&changed, 1);
}

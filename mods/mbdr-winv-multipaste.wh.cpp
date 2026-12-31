// ==WindhawkMod==
// @id              mbdr-winv-multipaste
// @name            Win+V Multi Paste
// @description     Paste multiple items from Windows 11 clipboard history without reopening Win+V after each selection.
// @version         1.1.2
// @author          MBdr
// @github          https://github.com/iiMBdr
// @license         MIT
// @include         TextInputHost.exe
// @architecture    x86-64
// @compilerOptions -luser32 -lcomctl32 -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Win+V Multi Paste

Copy several items, place the cursor where you want to paste, and press
**Win+V**. Select each item in turn. Click outside the panel or press
**Esc** when you're done. Windows handles the paste and the order of items.
The mod doesn't read, store, or log clipboard contents.

## Requirements

64-bit Windows 11 with clipboard history enabled. On first use, open
the panel once to load its components and allow Windhawk to download symbols.
Reopen the panel if the first selection closes it.

Tested on Windows 11 26H2 (OS build 26300.10253).

## Related mod

[Win+V Panel Tweaks](https://windhawk.net/mods/winv-panel-tweaks) offers
themes, resizing, search and Alt+number shortcuts. Use Multi Paste on its
own if you want repeated pastes with the stock layout and controls. It
targets only TextInputHost, without changing browsers or injecting scripts
into the panel. Both mods hook the panel's show method. Using them together
hasn't been verified.

## Settings

- **Close on outside click** checks mouse clicks against the panel's bounds
  while the mod keeps it open. If Windows doesn't report those bounds,
  switching windows can still dismiss the panel. Use Esc to close it in
  the same window. Turn this option off to leave dismissal to Windows.
- **Compatibility mode** lets Windows close the panel and then sends Win+V
  once to reopen it. Try it if selecting an item closes the panel or fails
  to paste. The panel might move, flash, or lose its scroll position.
  Elevated apps may block the shortcut. Increase **Reopen delay** inside
  this group if Windows takes longer than usual to close the panel.

The default mode suppresses the automatic close after each selection,
including overlapping selections. It doesn't simulate keystrokes.
Windows updates can change the internal interfaces used by this mod.

## الاستخدام

انسخ أكثر من عنصر، وحط المؤشر في مكان اللصق، ثم اضغط **Win+V**.
اختر العناصر بالترتيب اللي تبيه. إذا خلصت اضغط **Esc** أو انقر خارج
اللوحة. إذا قفلت اللوحة بعد أول لصقة، جرّب تفعيل **Compatibility mode**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- closeOnOutsideClick: true
  $name: Close on outside click
  $description: Wait for the click to finish and let a clipboard selection take priority. Disable to use only Windows dismissal and Esc.
- compatibilityMode:
  - enabled: false
    $name: Enable compatibility mode
    $description: Reopen Win+V once after selection instead of suppressing the immediate close. Try this if the panel closes or the item does not paste.
  - reopenDelay: 180
    $name: Reopen delay (ms)
    $description: Range 90 to 600. Try 280 if the panel closes too slowly.
  $name: Compatibility mode
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.h>

namespace {
constexpr wchar_t kModule[] =
    L"WindowsInternal.ComposableShell.Experiences.SuggestionUIUndocked.dll";

// Match the full implementation names. The adjustor thunks receive
// different interface pointers and must not be used for identity comparison.
using SelectFn = void*(WINAPI*)(void*, void*, unsigned int);
using ActionFn = void(WINAPI*)(void*);
using ShowFn = void(WINAPI*)(void*, void*);
SelectFn originalSelect;
ActionFn originalCollapse;
ShowFn originalShow;

// Native selection and collapse callbacks can interleave: A, B, close A,
// close B. Count outstanding callbacks without storing clipboard IDs or data.
// A new session, settings change, or change of target invalidates the count.
struct Selection {
    void* bridge = nullptr;  // identity only, never dereferenced
    HWND target = nullptr;
    ULONGLONG tick = 0;
    unsigned long generation = 0;
    unsigned outstanding = 0;
    bool rapid = false;

    void begin(void* source, HWND active, ULONGLONG now, unsigned long serial) {
        const bool same =
            bridge == source && target == active && generation + 1UL == serial;
        const auto gap = now - tick;
        const bool pending =
            same && outstanding && gap <= (rapid ? 650ULL : 250ULL);
        if (!pending)
            outstanding = 0;
        rapid = pending || (same && gap <= 220);
        bridge = source;
        target = active;
        tick = now;
        generation = serial;
        ++outstanding;
    }

    void failed(unsigned long serial) {
        if (generation == serial && outstanding)
            --outstanding;
    }

    bool consume(void* source,
                 HWND active,
                 ULONGLONG now,
                 unsigned long current,
                 bool cancel) {
        if (!bridge || bridge != source)
            return false;
        if (cancel || generation != current || !target || active != target ||
            now - tick > (rapid ? 650ULL : 250ULL) || !outstanding) {
            *this = {};
            return false;
        }
        --outstanding;
        return true;
    }
};

// Both methods are dispatched by the panel on its UI thread. Never allow a
// selection on one UI thread to affect a different input experience.
thread_local Selection selection;
std::atomic<bool> ready{false}, compatibility{false};
std::atomic<DWORD> delayMs{180};
std::atomic<unsigned long> generation{0};
HANDLE stopEvent, requestEvent, worker;
std::atomic<HMODULE> moduleRef{};

struct Reopen {
    HWND target;
    ULONGLONG tick;
    unsigned long generation;
};
SRWLOCK pendingLock = SRWLOCK_INIT;
Reopen pending{};

bool Down(int key) {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

bool ExplicitDismissal() {
    return Down(VK_ESCAPE) || Down(VK_RBUTTON) || Down(VK_MBUTTON) ||
           Down(VK_LWIN) || Down(VK_RWIN) || Down(VK_TAB);
}

bool Dismissing() {
    return ExplicitDismissal() || Down(VK_LBUTTON);
}

// Win+V is a XAML island, not a normal top-level HWND. The host window can
// cover the whole monitor. Inspect the live page on its own UI thread.
// Use a timer with no callback so no function pointer survives its removal.
namespace xaml = winrt::Windows::UI::Xaml;
using Peer = xaml::Automation::Peers::FrameworkElementAutomationPeer;
using HideFn = void(WINAPI*)(void*, bool);
ActionFn originalPageShow;
HideFn originalPageHide;
std::atomic<HMODULE> inputRef{};
std::atomic<HWND> messageWindow{nullptr};
std::atomic<bool> quitting{false}, closeOnOutside{true};
std::atomic<DWORD> ownerThread{0};
std::atomic<ULONGLONG> reopenStamp{0};
std::atomic<HWND> reopenTarget{nullptr};
[[clang::no_destroy]] winrt::weak_ref<xaml::FrameworkElement> pageWeak;
void* pageAbi = nullptr;
HWND pasteTarget = nullptr;
bool watching = false;
UINT_PTR TimerId() {
    return reinterpret_cast<UINT_PTR>(&messageWindow);
}

struct ClickState {
    bool pressed = false;
    bool candidate = false;
    unsigned long serial = 0;
    ULONGLONG releasedAt = 0;
    POINT point{};

    // Pointer-down can precede SelectClipboardItemAsync by an arbitrary
    // amount of time. Never dismiss while the click is still in progress.
    // Wait past pointer-up for the WebView to deliver its selection.
    bool confirmed(bool down, unsigned long current, ULONGLONG now) {
        if (down) {
            if (!pressed) {
                pressed = true;
                serial = current;
                candidate = GetPhysicalCursorPos(&point) != FALSE;
            }
            return false;
        }
        if (pressed) {
            pressed = false;
            releasedAt = now;
        }
        if (!candidate)
            return false;
        if (serial != current || now - releasedAt > 750) {
            candidate = false;
            return false;
        }
        if (now - releasedAt < 150)
            return false;
        candidate = false;
        return true;
    }
    static bool outside(POINT pt,
                        float left,
                        float top,
                        float width,
                        float height) {
        return width > 0 && height > 0 &&
               (pt.x < left || pt.y < top || pt.x >= left + width ||
                pt.y >= top + height);
    }
};
ClickState clicks;

bool MouseDown() {
    return Down(VK_LBUTTON) || Down(VK_RBUTTON) || Down(VK_MBUTTON);
}

void StopWatching() {
    clicks = {};
    if (watching) {
        watching = false;
        if (HWND hwnd = messageWindow.load())
            KillTimer(hwnd, TimerId());
    }
    pasteTarget = nullptr;
}

void CheckMouse() {
    if (!watching)
        return;
    if (!ready || quitting || !pageAbi || !closeOnOutside) {
        StopWatching();
        return;
    }
    const auto serial = generation.load();
    if (!clicks.confirmed(MouseDown(), serial, GetTickCount64()))
        return;
    const POINT pt = clicks.point;
    void* const instance = pageAbi;
    auto page =
        pageWeak.get();  // Keep the original page alive through TryHide.
    if (!page) {
        StopWatching();
        return;
    }
    HWND fg = GetForegroundWindow();
    bool outside = fg && pasteTarget && fg != pasteTarget;
    try {
        if (!page.IsLoaded()) {
            StopWatching();
            return;
        }
        // Query on every press so moving the panel or changing DPI is safe.
        auto peer = Peer::CreatePeerForElement(page);
        auto rect = peer ? peer.GetBoundingRectangle()
                         : Peer(page).GetBoundingRectangle();
        if (rect.Width > 0 && rect.Height > 0)
            outside = ClickState::outside(pt, rect.X, rect.Y, rect.Width,
                                          rect.Height);
    } catch (...) {
        Wh_Log(L"Bounds unavailable, falling back to foreground change");
    }
    if (!outside || !watching || !ready || quitting || instance != pageAbi ||
        !closeOnOutside || serial != generation.load() || MouseDown())
        return;
    StopWatching();
    selection = {};
    ++generation;
    Wh_Log(L"Outside press, closing Win+V");
    // Same action as the title bar's close button. No synthetic Escape is
    // sent to the application under the pointer and its click is untouched.
    originalPageHide(pageAbi, false);
}

LRESULT CALLBACK
PanelProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == WM_TIMER && wp == TimerId()) {
        CheckMouse();
        return 0;
    }
    // WindhawkUtils removes its subclass wrapper before dispatching this.
    if (msg == WM_NCDESTROY) {
        StopWatching();
        pageWeak = nullptr;
        pageAbi = nullptr;
        messageWindow = nullptr;
        ownerThread = 0;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void ObservePage(void* self) {
    DWORD tid = GetCurrentThreadId();
    if (quitting || !originalPageHide)
        return;
    DWORD expected = 0;
    if (!ownerThread.compare_exchange_strong(expected, tid) && expected != tid)
        return;
    StopWatching();
    pageWeak = nullptr;
    pageAbi = nullptr;
    if (!messageWindow.load()) {
        HWND h = nullptr;
        while ((h = FindWindowExW(HWND_MESSAGE, h, L"XAMLMessageWindowClass",
                                  nullptr))) {
            if (GetWindowThreadProcessId(h, nullptr) != tid)
                continue;
            if (WindhawkUtils::SetWindowSubclassFromAnyThread(h, PanelProc,
                                                              0)) {
                messageWindow = h;
                break;
            }
        }
        if (!h) {
            ownerThread = 0;
            Wh_Log(L"No panel message window");
            return;
        }
    }
    try {
        winrt::Windows::Foundation::IInspectable obj{nullptr};
        winrt::copy_from_abi(obj, self);
        auto page = obj.try_as<xaml::FrameworkElement>();
        // make_weak assumes that QueryInterface succeeded. Check first.
        if (page && page.try_as<winrt::impl::IWeakReferenceSource>()) {
            pageWeak = winrt::make_weak(page);
            pageAbi = self;
        }
    } catch (...) {
        Wh_Log(L"Cannot track panel");
    }
}

void WatchOutside(HWND target);

void WINAPI PageShowHook(void* self) {
    originalPageShow(self);
    if (quitting)
        return;
    ObservePage(self);
    if (!ready)
        return;
    // Limit compatibility monitoring to a panel this mod just reopened.
    const ULONGLONG stamp = reopenStamp.exchange(0);
    const HWND target = reopenTarget.load();
    if (compatibility && stamp && GetTickCount64() - stamp < 800 && target &&
        target == GetForegroundWindow())
        WatchOutside(target);
}

void WINAPI PageHideHook(void* self, bool notify) {
    if (ownerThread == GetCurrentThreadId() && pageAbi == self) {
        StopWatching();
        pageWeak = nullptr;
        pageAbi = nullptr;
        selection = {};
    }
    originalPageHide(self, notify);
}

void WatchOutside(HWND target) {
    if (ownerThread != GetCurrentThreadId() || quitting || !pageAbi ||
        !closeOnOutside)
        return;
    HWND hwnd = messageWindow.load();
    if (!hwnd)
        return;
    pasteTarget = target;
    // A late callback for a paste must not erase a newer outside click.
    // SelectHook already cancels the corresponding inside click.
    if (watching)
        return;
    clicks = {};
    clicks.pressed = MouseDown();
    watching = SetTimer(hwnd, TimerId(), 25, nullptr) != 0;
}

void InstallPageHooks() {
    // InputApp.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(private: void __cdecl WindowsInternal::ComposableShell::Experiences::TextInputUndocked::InputApp::ExpressiveSuggestionUIPage::TryShow(void))"},
         &originalPageShow,
         PageShowHook,
         true},
        {{LR"(private: void __cdecl WindowsInternal::ComposableShell::Experiences::TextInputUndocked::InputApp::ExpressiveSuggestionUIPage::TryHide(bool))"},
         &originalPageHide,
         PageHideHook,
         true},
    };
    if (!WindhawkUtils::HookSymbols(inputRef, hooks, ARRAYSIZE(hooks)) ||
        !originalPageShow || !originalPageHide || quitting ||
        !Wh_ApplyHookOperations()) {
        Wh_Log(L"Outside click hooks unavailable on this build");
    }
}

void ReadSettings() {
    closeOnOutside = Wh_GetIntSetting(L"closeOnOutsideClick") != 0;
    compatibility = Wh_GetIntSetting(L"compatibilityMode.enabled") != 0;
    int value = Wh_GetIntSetting(L"compatibilityMode.reopenDelay");
    delayMs = static_cast<DWORD>(std::clamp(value, 90, 600));
    ++generation;
}

DWORD WINAPI ReopenWorker(void*);

void* WINAPI SelectHook(void* self, void* id, unsigned int options) {
    if (!ready)
        return originalSelect(self, id, options);
    const auto serial = ++generation;
    // A native selection is authoritative, even when the mouse is still
    // held or the XAML rectangle is expressed in local coordinates.
    if (ownerThread == GetCurrentThreadId() && watching) {
        clicks = {};
        clicks.pressed = MouseDown();
    }
    const HWND target = GetForegroundWindow();
    const bool reopen = compatibility;
    if (!reopen && target) {
        selection.begin(self, target, GetTickCount64(), serial);
    } else {
        selection = {};
    }
    // Forward the original ID and paste options unchanged, exactly once.
    void* operation = originalSelect(self, id, options);
    if (!operation) {
        selection.failed(serial);
        return operation;
    }
    Wh_Log(L"Selection, compatibility=%d", static_cast<int>(reopen));
    if (reopen && target && ready && serial == generation.load()) {
        AcquireSRWLockExclusive(&pendingLock);
        if (!quitting && serial == generation.load()) {
            if (!worker)
                worker =
                    CreateThread(nullptr, 0, ReopenWorker, nullptr, 0, nullptr);
            if (worker) {
                pending = {target, GetTickCount64(), serial};
                SetEvent(requestEvent);
            } else {
                Wh_Log(L"Cannot start compatibility worker");
            }
        }
        ReleaseSRWLockExclusive(&pendingLock);
    }
    return operation;
}

void WINAPI CollapseHook(void* self) {
    const bool skip =
        ready && !compatibility &&
        selection.consume(self, GetForegroundWindow(), GetTickCount64(),
                          generation.load(), ExplicitDismissal());
    Wh_Log(L"Collapse %s, outstanding=%u", skip ? L"skipped" : L"forwarded",
           selection.outstanding);
    if (skip) {
        WatchOutside(selection.target);
    } else {
        originalCollapse(self);
    }
}

void WINAPI ShowHook(void* self, void* info) {
    ++generation;  // A new panel session supersedes any earlier selection.
    selection = {};
    originalShow(self, info);
}

bool Install() {
    // WindowsInternal.ComposableShell.Experiences.SuggestionUIUndocked.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: virtual struct Windows::Foundation::IAsyncAction ^ __cdecl WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::NativeBridge::[WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::INativeBridge_2]::SelectClipboardItemAsync(class Platform::String ^,unsigned int))"},
         &originalSelect,
         SelectHook},
        {{LR"(public: virtual void __cdecl WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::NativeBridge::[WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::INativeBridge_1]::RequestCollapse(void))"},
         &originalCollapse,
         CollapseHook,
         true},
        {{LR"(public: virtual void __cdecl WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::NativeBridge::[WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::ISuggestionUIContainerViewModel]::OnTryShow(class WindowsInternal::ComposableShell::Experiences::TextInput::Common::ShellViewShowRequestInfo ^))"},
         &originalShow,
         ShowHook,
         true},
    };
    if (!WindhawkUtils::HookSymbols(moduleRef, hooks, ARRAYSIZE(hooks)) ||
        !originalSelect || WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT ||
        !Wh_ApplyHookOperations()) {
        Wh_Log(
            L"Cannot activate clipboard hooks. Check the OS build and Microsoft symbols.");
        return false;
    }
    ready = true;
    Wh_Log(L"Ready. Collapse=%d Show=%d", originalCollapse != nullptr,
           originalShow != nullptr);
    if (!originalCollapse)
        Wh_Log(L"Enable Compatibility mode on this build.");
    return true;
}

bool Current(const Reopen& job) {
    return ready && compatibility && job.target &&
           job.generation == generation.load() &&
           GetForegroundWindow() == job.target && !Dismissing();
}

void ReopenOnce(const Reopen& job) {
    const DWORD delay = delayMs.load();
    while (Current(job)) {
        const ULONGLONG elapsed = GetTickCount64() - job.tick;
        if (elapsed > delay + 100)
            return;  // Stale after sleep or a stall.
        if (elapsed >= delay)
            break;
        if (WaitForSingleObject(stopEvent, 10) != WAIT_TIMEOUT)
            return;
    }
    if (!Current(job) || Down(VK_SHIFT) || Down(VK_CONTROL) || Down(VK_MENU) ||
        Down('V') || Down(VK_RETURN))
        return;

    INPUT keys[4]{};
    for (auto& key : keys)
        key.type = INPUT_KEYBOARD;
    keys[0].ki.wVk = keys[3].ki.wVk = VK_LWIN;
    keys[1].ki.wVk = keys[2].ki.wVk = 'V';
    keys[0].ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
    keys[2].ki.dwFlags = KEYEVENTF_KEYUP;
    keys[3].ki.dwFlags = KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP;
    if (WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT || !Current(job))
        return;
    reopenTarget = job.target;
    reopenStamp = GetTickCount64();
    UINT sent = SendInput(4, keys, sizeof(INPUT));
    if (sent != 4)
        reopenStamp = 0;
    if (sent && sent < 4) {
        // Complete only the missing key-up events on a partial send.
        UINT start = sent == 2 ? 2 : 3;
        SendInput(4 - start, keys + start, sizeof(INPUT));
    }
    Wh_Log(L"Reopen shortcut, %u/4 events", sent);
}

DWORD WINAPI ReopenWorker(void*) {
    HANDLE events[] = {stopEvent, requestEvent};
    while (WaitForMultipleObjects(2, events, FALSE, INFINITE) ==
           WAIT_OBJECT_0 + 1) {
        AcquireSRWLockExclusive(&pendingLock);
        Reopen job = pending;
        pending = {};
        ReleaseSRWLockExclusive(&pendingLock);
        if (job.target)
            ReopenOnce(job);
    }
    return 0;
}
// Resolve symbols away from the loader and the panel UI. A module may
// arrive before the other one, or both may already be present on startup.
// Each module queues work at most once. Serialize the two possible jobs.
PTP_WORK installWork;
SRWLOCK installLock = SRWLOCK_INIT;
decltype(&LoadLibraryExW) originalLoadLibraryExW;

void CALLBACK InstallModules(PTP_CALLBACK_INSTANCE, void*, PTP_WORK) {
    static bool pageAttempted, bridgeAttempted;
    AcquireSRWLockExclusive(&installLock);
    if (!quitting && inputRef.load() && !pageAttempted) {
        pageAttempted = true;
        InstallPageHooks();
    }
    if (!quitting && moduleRef.load() && !bridgeAttempted) {
        bridgeAttempted = true;
        Install();
    }
    ReleaseSRWLockExclusive(&installLock);
}

void QueueModule(PCWSTR name, std::atomic<HMODULE>& slot) {
    if (slot.load() || quitting)
        return;
    HMODULE module;
    if (!GetModuleHandleExW(0, name, &module))
        return;
    // Serialize submission with shutdown. Keep a reference until the
    // hooks have been removed, including for modules loaded on demand.
    AcquireSRWLockExclusive(&pendingLock);
    if (!quitting && !slot.load()) {
        slot = module;
        module = nullptr;
        SubmitThreadpoolWork(installWork);
    }
    ReleaseSRWLockExclusive(&pendingLock);
    if (module)
        FreeLibrary(module);
}

void CheckModules() {
    QueueModule(L"InputApp.dll", inputRef);
    QueueModule(kModule, moduleRef);
}

HMODULE WINAPI LoadLibraryExWHook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE result = originalLoadLibraryExW(name, file, flags);
    if (result && (!inputRef.load() || !moduleRef.load())) {
        DWORD error = GetLastError();
        // Also pick up modules loaded as dependencies of the requested DLL.
        CheckModules();
        SetLastError(error);
    }
    return result;
}

void ReleaseResources() {
    if (installWork)
        CloseThreadpoolWork(installWork);
    if (stopEvent)
        CloseHandle(stopEvent);
    if (requestEvent)
        CloseHandle(requestEvent);
}
}  // namespace

BOOL Wh_ModInit() {
    ReadSettings();
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    requestEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    installWork = CreateThreadpoolWork(InstallModules, nullptr, nullptr);
    if (!stopEvent || !requestEvent || !installWork) {
        ReleaseResources();
        return FALSE;
    }
    if (!GetModuleHandleW(L"InputApp.dll") || !GetModuleHandleW(kModule)) {
        HMODULE base = GetModuleHandleW(L"kernelbase.dll");
        auto load = base ? reinterpret_cast<decltype(&LoadLibraryExW)>(
                               GetProcAddress(base, "LoadLibraryExW"))
                         : nullptr;
        if (!load || !WindhawkUtils::SetFunctionHook(load, LoadLibraryExWHook,
                                                     &originalLoadLibraryExW)) {
            ReleaseResources();
            return FALSE;
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    // Catch modules that loaded before the loader hook became active.
    CheckModules();
}

void Wh_ModSettingsChanged() {
    ReadSettings();
}

void Wh_ModBeforeUninit() {
    AcquireSRWLockExclusive(&pendingLock);
    quitting = true;
    ReleaseSRWLockExclusive(&pendingLock);
    ready = false;
    ++generation;
    SetEvent(stopEvent);
    WaitForThreadpoolWorkCallbacks(installWork, TRUE);
    if (worker)
        WaitForSingleObject(worker, INFINITE);
    ready = false;
}

void Wh_ModUninit() {
    // All native page hooks have been removed. Drain the UI subclass before
    // releasing either module, including if uninit raced with a panel show.
    if (HWND hwnd = messageWindow.load()) {
        KillTimer(hwnd, TimerId());
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, PanelProc);
    }
    // No UI callbacks remain after synchronous subclass removal.
    pageWeak = nullptr;
    if (inputRef)
        FreeLibrary(inputRef);
    if (worker)
        CloseHandle(worker);
    ReleaseResources();
    if (moduleRef)
        FreeLibrary(moduleRef);
}

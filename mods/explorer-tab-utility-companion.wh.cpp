// ==WindhawkMod==
// @id              explorer-tab-utility-companion
// @name            Explorer Tab Utility Companion
// @description     Lets Explorer Tab Utility hide new windows before they appear, switch tabs directly and place new tabs next to the current one
// @version         1.0.0
// @author          Dirk Mueller
// @github          https://github.com/dmatrix68-boop
// @license         MIT
// @architecture    x86-64
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lcomctl32 -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Tab Utility Companion

A helper for [this fork of Explorer Tab Utility](https://github.com/dmatrix68-boop/ExplorerTabUtility)
(ETU), an app that turns File Explorer windows into tabs and adds hotkeys, tab
sets, a history of closed windows and a tab search. The mod does nothing on its
own. ETU detects it automatically and hands over the tasks that are faster or
smoother from inside File Explorer:

* **New windows** that become a tab are hidden before they are shown for the first
  time. ETU alone can only react after Explorer has reported the window.
* **Switching to an open tab** goes straight to it instead of stepping through the
  tabs before it.
* **"Open new tabs next to the current tab"** moves the new tab directly, without
  opening the context menu of the tab.

If the mod is disabled or a task is not possible, ETU does it the usual way. If
ETU is closed or does not respond for a few seconds, the mod shows hidden windows
again.

## Requirements

* Windows 11 with File Explorer tabs. ARM64 is untested.
* [Version 2.10.0 or newer of the fork](https://github.com/dmatrix68-boop/ExplorerTabUtility/releases).
  The original Explorer Tab Utility by w4po does not use this mod.

Switching and moving tabs use internal functions of File Explorer. After a Windows
update they may be unavailable until Windhawk has loaded the new symbols.

## Other mods for File Explorer tabs

If you only want new windows to open as tabs, you do not need ETU or this mod. Use
Explorer Tab Router, Explorer Single Window Tabs or Explorer Tab Manager, they do
it without another app. This mod is for people who use ETU for its other features.
Do not combine it with one of these mods, both would handle the same windows.
*/
// ==/WindhawkModReadme==

/*
SelectTab() is adapted from Explorer Tab Router, which is available under the
MIT License:

Copyright (c) ALMAS CP
Copyright (c) Explorer Tab Router contributors
Copyright (c) 2026 AFuatK
Copyright (c) 2026 zcfchina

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

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <dwmapi.h>
#include <oleidl.h>

#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>

#include <atomic>
#include <cstring>
#include <map>
#include <mutex>
#include <utility>
#include <vector>

namespace MUXC = winrt::Microsoft::UI::Xaml::Controls;
using winrt::Windows::Foundation::IInspectable;

////////////////////////////////////////////////////////////////////////////////
// Protocol, keep in sync with ExplorerTabUtility/Helpers/CompanionMod.cs.
// Incompatible changes need a new number in all names.

// Exists as long as the mod is loaded in at least one explorer.exe
constexpr WCHAR kPresenceEvent[] = L"Local\\ExplorerTabUtility.Companion.1";

// Title of ETU's message-only window. Its property tells what ETU wants.
constexpr WCHAR kHostTitle[] = L"ExplorerTabUtility.Host.1";
constexpr WCHAR kHostFlagsProp[] = L"ExplorerTabUtility.Flags";
constexpr UINT_PTR kHostHideNewWindows = 1;
constexpr UINT_PTR kHostWindowPerDesktop = 2;

// Set on every Explorer window the mod takes care of
constexpr WCHAR kAttachedProp[] = L"ExplorerTabUtility.Companion.1";
// Set while the mod hides the window
constexpr WCHAR kHiddenProp[] = L"ExplorerTabUtility.Hidden.1";

// Registered message sent by ETU to an Explorer window.
// wParam: operation in the low byte, argument above it. Result 0: not done.
constexpr WCHAR kRequestMessage[] = L"ExplorerTabUtility.Request.1";
enum class Request : BYTE {
    Hide = 1,            // Hide the window until Show, also confirms the mod's own hiding
    Show = 2,            // Show the window and never hide it on its own again
    SelectTab = 3,       // lParam: ShellTabWindowClass window
    GetActiveIndex = 4,  // Returns the index + 1
    MoveNewTab = 5,      // Argument: new index, lParam: the active tab, still the last one
    Detach = 100,        // Only used by the mod itself
};

////////////////////////////////////////////////////////////////////////////////

#ifndef ETU_FRAME_CLASS  // Replaced by the tests
#define ETU_FRAME_CLASS L"CabinetWClass"
#endif
constexpr WCHAR kTabClass[] = L"ShellTabWindowClass";
constexpr UINT_PTR kFailsafeTimer = 0x45545543;  // "ETUC"
constexpr UINT kFailsafeIntervalMs = 500;
constexpr ULONGLONG kConfirmTimeoutMs = 3000;
constexpr ULONGLONG kHiddenTimeoutMs = 60000;
constexpr WPARAM kSelectTabCommand = 0xA221;

struct Frame {
    bool wasShown = false;
    bool hidden = false;
    bool confirmed = false;       // ETU knows about the hidden window
    BOOL explorerCloak = FALSE;   // What Explorer itself asked for
    ULONGLONG hiddenSince = 0;
    winrt::weak_ref<MUXC::TabView> tabView{nullptr};
};

std::mutex g_framesLock;
std::map<HWND, Frame> g_frames;
std::atomic<bool> g_unloading;
std::atomic<bool> g_tabStripHooked;
HANDLE g_presenceEvent;
UINT g_requestMessage;

bool HasClass(HWND window, PCWSTR name) {
    WCHAR actual[64];
    return GetClassNameW(window, actual, ARRAYSIZE(actual)) &&
           _wcsicmp(actual, name) == 0;
}

bool IsFrame(HWND window) {
    return HasClass(window, ETU_FRAME_CLASS) &&
           GetAncestor(window, GA_PARENT) == GetDesktopWindow();
}

// The active tab is always on top of the others
HWND GetActiveTab(HWND frame) {
    return FindWindowExW(frame, nullptr, kTabClass, nullptr);
}

UINT CountTabs(HWND frame) {
    UINT count = 0;
    for (HWND tab = nullptr;
         (tab = FindWindowExW(frame, tab, kTabClass, nullptr)) != nullptr;)
        count++;
    return count;
}

////////////////////////////////////////////////////////////////////////////////
// Hiding of new windows

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;

thread_local bool t_ownCloak;

// Calls the real function and not the trampoline, because this also runs in
// Wh_ModUninit, after the hooks are removed
void SetCloak(HWND frame, BOOL cloak) {
    t_ownCloak = true;
    DwmSetWindowAttribute(frame, DWMWA_CLOAK, &cloak, sizeof(cloak));
    t_ownCloak = false;
}

// Explorer must not reveal a window that is still hidden for ETU
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND window,
                                          DWORD attribute,
                                          LPCVOID value,
                                          DWORD size) {
    if (attribute == DWMWA_CLOAK && value && size == sizeof(BOOL) &&
        !t_ownCloak) {
        std::lock_guard lock(g_framesLock);
        auto frame = g_frames.find(window);
        if (frame != g_frames.end()) {
            frame->second.explorerCloak = *static_cast<const BOOL*>(value);
            if (frame->second.hidden)
                return S_OK;
        }
    }
    return DwmSetWindowAttribute_Original(window, attribute, value, size);
}

HWND FindHost() {
    return FindWindowExW(HWND_MESSAGE, nullptr, nullptr, kHostTitle);
}

bool IsKeyDown(int key) {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

// Without another visible window ETU has nowhere to put the tab
bool HasOtherVisibleFrame(HWND except, bool sameDesktop) {
    for (HWND other = nullptr;
         (other = FindWindowExW(nullptr, other, ETU_FRAME_CLASS, nullptr)) !=
         nullptr;) {
        if (other == except || !IsWindowVisible(other) ||
            GetPropW(other, kHiddenProp))
            continue;
        if (!sameDesktop)
            return true;

        // The shell cloaks windows on other virtual desktops
        DWORD cloaked = 0;
        DwmGetWindowAttribute(other, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        if (!(cloaked & DWM_CLOAKED_SHELL))
            return true;
    }
    return false;
}

bool ShouldHideNewFrame(HWND window) {
    HWND host = FindHost();
    if (!host || IsHungAppWindow(host))
        return false;
    auto flags = reinterpret_cast<UINT_PTR>(GetPropW(host, kHostFlagsProp));
    if (!(flags & kHostHideNewWindows))
        return false;
    // Ctrl+Shift: the user wants a separate window
    if (IsKeyDown(VK_CONTROL) && IsKeyDown(VK_SHIFT))
        return false;
    return HasOtherVisibleFrame(window, (flags & kHostWindowPerDesktop) != 0);
}

// Called in the thread of the window
bool HideFrame(HWND window, bool confirmed) {
    if (g_unloading)
        return false;
    {
        std::lock_guard lock(g_framesLock);
        auto frame = g_frames.find(window);
        if (frame == g_frames.end())
            return false;
        frame->second.confirmed |= confirmed;
        if (frame->second.hidden)
            return true;
        frame->second.hidden = true;
        frame->second.confirmed = confirmed;
        frame->second.hiddenSince = GetTickCount64();
    }
    // Never hide a window that nothing would show again
    if (!SetTimer(window, kFailsafeTimer, kFailsafeIntervalMs, nullptr)) {
        std::lock_guard lock(g_framesLock);
        auto frame = g_frames.find(window);
        if (frame != g_frames.end())
            frame->second.hidden = false;
        return false;
    }
    SetPropW(window, kHiddenProp, reinterpret_cast<HANDLE>(1));
    SetCloak(window, TRUE);
    Wh_Log(L"Hidden: %p", window);
    return true;
}

// Called in the thread of the window
bool ShowFrame(HWND window) {
    BOOL cloak;
    {
        std::lock_guard lock(g_framesLock);
        auto frame = g_frames.find(window);
        if (frame == g_frames.end())
            return false;
        frame->second.wasShown = true;
        if (!frame->second.hidden)
            return true;
        frame->second.hidden = false;
        cloak = frame->second.explorerCloak;
    }
    KillTimer(window, kFailsafeTimer);
    RemovePropW(window, kHiddenProp);
    SetCloak(window, cloak);
    Wh_Log(L"Shown: %p", window);
    return true;
}

void OnBeforeShow(HWND window) {
    {
        std::lock_guard lock(g_framesLock);
        auto frame = g_frames.find(window);
        // Only a new window can become a tab
        if (frame == g_frames.end() || frame->second.wasShown)
            return;
        frame->second.wasShown = true;
        if (frame->second.hidden)
            return;
    }
    if (ShouldHideNewFrame(window))
        HideFrame(window, false);
}

void OnFailsafeTimer(HWND window) {
    HWND host = FindHost();
    ULONGLONG elapsed;
    bool confirmed;
    {
        std::lock_guard lock(g_framesLock);
        auto frame = g_frames.find(window);
        if (frame == g_frames.end() || !frame->second.hidden)
            return;
        elapsed = GetTickCount64() - frame->second.hiddenSince;
        confirmed = frame->second.confirmed;
    }
    if (elapsed > kHiddenTimeoutMs ||
        (!confirmed && elapsed > kConfirmTimeoutMs) || !host ||
        IsHungAppWindow(host)) {
        Wh_Log(L"No answer from Explorer Tab Utility");
        ShowFrame(window);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Direct selection of a tab

// Explorer keeps tabs by GUID. Only its own frame object knows which window
// belongs to which GUID. It is available here while it handles a command.
struct ITabOrder : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetTabIdAtIndex(UINT index, GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetTabIndex(const GUID* id,
                                                  UINT* index) = 0;
};
constexpr GUID kTabOrderIid = {
    0x9f8df3b4,
    0x87ae,
    0x4631,
    {0xa7, 0xb2, 0x92, 0x69, 0x51, 0x04, 0xcd, 0x1b}};

struct BrowserTabStart {
    IUnknown* host;
    IUnknown* state;
    GUID id;
};
static_assert(sizeof(BrowserTabStart) == 32);

using FrameOnCommand_t = void (*)(void*, WPARAM, LPARAM);
using FrameGetTabHelpers_t = HRESULT (*)(void*, UINT, IUnknown**);
using FrameGetBrowserTab_t = HRESULT (*)(const void*, GUID, void*);
FrameOnCommand_t FrameOnCommand_Original;
FrameGetTabHelpers_t FrameGetTabHelpers_Original;
FrameGetBrowserTab_t FrameGetBrowserTab_Original;

std::atomic<bool> g_selectTabBroken;
thread_local HWND t_tabToSelect;

void SelectTab(void* frameObject, HWND wanted) {
    HWND frame = GetAncestor(wanted, GA_ROOT);
    if (GetWindowThreadProcessId(frame, nullptr) != GetCurrentThreadId())
        return;

    winrt::com_ptr<IUnknown> helpers;
    if (FAILED(FrameGetTabHelpers_Original(frameObject, kSelectTabCommand,
                                           helpers.put())) ||
        !helpers)
        return;

    winrt::com_ptr<ITabOrder> order;
    if (FAILED(helpers->QueryInterface(kTabOrderIid, order.put_void())) ||
        !order) {
        Wh_Log(L"Unknown tab order interface");
        g_selectTabBroken = true;
        return;
    }

    const UINT count = CountTabs(frame);
    for (UINT index = 0; index < count; index++) {
        GUID id{};
        if (FAILED(order->GetTabIdAtIndex(index, &id)))
            return;

        // Larger than needed, only the start is known
        alignas(16) BYTE record[2048]{};
        if (FAILED(FrameGetBrowserTab_Original(frameObject, id, record)))
            return;
        BrowserTabStart start;
        memcpy(&start, record, sizeof(start));
        if (!IsEqualGUID(start.id, id)) {
            // Never touch the pointers of an unknown layout
            Wh_Log(L"Unknown tab record");
            g_selectTabBroken = true;
            return;
        }

        winrt::com_ptr<IUnknown> host, state;
        host.attach(start.host);
        state.attach(start.state);
        auto oleWindow = host ? host.try_as<IOleWindow>() : nullptr;
        HWND tab = nullptr;
        if (!oleWindow || FAILED(oleWindow->GetWindow(&tab)))
            return;

        if (tab == wanted) {
            FrameOnCommand_Original(frameObject, kSelectTabCommand, index + 1);
            return;
        }
    }
}

void FrameOnCommand_Hook(void* self, WPARAM command, LPARAM parameter) {
    // The tab is not passed as a parameter, other processes can send commands too
    if (t_tabToSelect && command == g_requestMessage) {
        SelectTab(self, std::exchange(t_tabToSelect, nullptr));
        return;
    }
    FrameOnCommand_Original(self, command, parameter);
}

bool RequestSelectTab(HWND frame, HWND tab) {
    if (!HasClass(tab, kTabClass) || GetAncestor(tab, GA_PARENT) != frame)
        return false;
    if (GetActiveTab(frame) == tab)
        return true;
    if (g_selectTabBroken || !FrameOnCommand_Original ||
        !FrameGetTabHelpers_Original || !FrameGetBrowserTab_Original)
        return false;

    t_tabToSelect = tab;
    SendMessageW(frame, WM_COMMAND, g_requestMessage, 0);
    t_tabToSelect = nullptr;
    return GetActiveTab(frame) == tab;
}

////////////////////////////////////////////////////////////////////////////////
// Order of the tabs

winrt::Windows::Foundation::Collections::IVector<IInspectable> GetTabItems(
    MUXC::TabView const& view) {
    using Items =
        winrt::Windows::Foundation::Collections::IVector<IInspectable>;
    if (auto source = view.TabItemsSource())
        return source.try_as<Items>();
    return view.TabItems();
}

MUXC::TabView GetTabView(HWND window) {
    std::lock_guard lock(g_framesLock);
    auto frame = g_frames.find(window);
    return frame == g_frames.end() ? nullptr : frame->second.tabView.get();
}

LRESULT GetActiveIndex(HWND window) {
    auto view = GetTabView(window);
    auto items = view ? GetTabItems(view) : nullptr;
    // Without a known strip, or while tabs are being added or removed: unknown
    if (!items || items.Size() != CountTabs(window))
        return 0;
    return view.SelectedIndex() + 1;
}

bool MoveNewTab(HWND window, HWND tab, UINT target) {
    if (GetActiveTab(window) != tab)
        return false;
    auto view = GetTabView(window);
    auto items = view ? GetTabItems(view) : nullptr;
    if (!items || items.Size() != CountTabs(window))
        return false;

    const UINT last = items.Size() - 1;
    if (view.SelectedIndex() != static_cast<int>(last) || target > last)
        return false;

    // Pass the other tabs to the right one by one. Removing the new tab itself
    // would make Explorer activate another one.
    for (UINT index = last; index > target; index--) {
        auto neighbor = items.GetAt(index - 1);
        items.RemoveAt(index - 1);
        items.InsertAt(index, neighbor);
    }
    if (view.SelectedIndex() != static_cast<int>(target))
        view.SelectedIndex(static_cast<int>(target));
    Wh_Log(L"Moved tab from %u to %u", last, target);
    return true;
}

void RememberTabView(IInspectable const& sender) {
    if (g_unloading)
        return;
    try {
        auto view = sender ? sender.try_as<MUXC::TabView>() : nullptr;
        auto root = view ? view.XamlRoot() : nullptr;
        auto island = root ? root.ContentIslandEnvironment() : nullptr;
        if (!island)
            return;
        auto window = GetAncestor(
            reinterpret_cast<HWND>(island.AppWindowId().Value), GA_ROOT);

        std::lock_guard lock(g_framesLock);
        auto frame = g_frames.find(window);
        if (frame != g_frames.end())
            frame->second.tabView = winrt::make_weak(view);
    } catch (...) {
        Wh_Log(L"Tab strip not available: %08X", winrt::to_hresult());
    }
}

using TabViewEvent_t = void(WINAPI*)(void*,
                                     IInspectable const&,
                                     IInspectable const&);
TabViewEvent_t TabViewLoaded_Original;
void WINAPI TabViewLoaded_Hook(void* self,
                               IInspectable const& sender,
                               IInspectable const& args) {
    TabViewLoaded_Original(self, sender, args);
    RememberTabView(sender);
}

// Reaches windows that were open before the mod was loaded
TabViewEvent_t TabViewSelectionChanged_Original;
void WINAPI TabViewSelectionChanged_Hook(void* self,
                                         IInspectable const& sender,
                                         IInspectable const& args) {
    TabViewSelectionChanged_Original(self, sender, args);
    RememberTabView(sender);
}

////////////////////////////////////////////////////////////////////////////////
// Explorer windows

LRESULT OnRequest(HWND window, WPARAM wParam, LPARAM lParam) {
    auto tab = reinterpret_cast<HWND>(lParam);
    try {
        switch (static_cast<Request>(wParam & 0xFF)) {
            case Request::Hide:
                return HideFrame(window, true);
            case Request::Show:
                return ShowFrame(window);
            case Request::SelectTab:
                return RequestSelectTab(window, tab);
            case Request::GetActiveIndex:
                return GetActiveIndex(window);
            case Request::MoveNewTab:
                return MoveNewTab(window, tab, static_cast<UINT>(wParam >> 8));
            case Request::Detach:
                if (!g_unloading)
                    return 0;
                ShowFrame(window);
                RemovePropW(window, kAttachedProp);
                return 1;
        }
    } catch (...) {
        Wh_Log(L"Request %u failed: %08X", static_cast<UINT>(wParam & 0xFF),
               winrt::to_hresult());
    }
    return 0;
}

LRESULT CALLBACK FrameSubclassProc(HWND window,
                                   UINT message,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   DWORD_PTR) {
    if (message == g_requestMessage)
        return OnRequest(window, wParam, lParam);

    switch (message) {
        case WM_WINDOWPOSCHANGING:
            if (reinterpret_cast<WINDOWPOS*>(lParam)->flags & SWP_SHOWWINDOW)
                OnBeforeShow(window);
            break;

        case WM_TIMER:
            if (wParam == kFailsafeTimer) {
                OnFailsafeTimer(window);
                return 0;
            }
            break;

        case WM_NCDESTROY: {
            RemovePropW(window, kHiddenProp);
            RemovePropW(window, kAttachedProp);
            std::lock_guard lock(g_framesLock);
            g_frames.erase(window);
            break;
        }
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

void AttachFrame(HWND window) {
    DWORD cloaked = 0;
    DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    {
        std::lock_guard lock(g_framesLock);
        auto [frame, added] = g_frames.try_emplace(window);
        if (!added)
            return;
        frame->second.wasShown = IsWindowVisible(window);
        frame->second.explorerCloak = (cloaked & DWM_CLOAKED_APP) != 0;
    }
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(window, FrameSubclassProc,
                                                      0)) {
        SetPropW(window, kAttachedProp, reinterpret_cast<HANDLE>(1));
    } else {
        std::lock_guard lock(g_framesLock);
        g_frames.erase(window);
    }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle,
                                 LPCWSTR className,
                                 LPCWSTR windowName,
                                 DWORD style,
                                 int x,
                                 int y,
                                 int width,
                                 int height,
                                 HWND parent,
                                 HMENU menu,
                                 HINSTANCE instance,
                                 LPVOID param) {
    HWND window =
        CreateWindowExW_Original(exStyle, className, windowName, style, x, y,
                                 width, height, parent, menu, instance, param);
    if (window && !(style & WS_CHILD) && !g_unloading) {
        DWORD error = GetLastError();
        if (IsFrame(window))
            AttachFrame(window);
        SetLastError(error);
    }
    return window;
}

////////////////////////////////////////////////////////////////////////////////
// Mod

void HookTabStrip(HMODULE module) {
    if (g_tabStripHooked.exchange(true))
        return;

    // FileExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::FileExplorerTabControl::TabView_Loaded(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Microsoft::UI::Xaml::RoutedEventArgs const &))"},
         &TabViewLoaded_Original,
         TabViewLoaded_Hook,
         true},
        {{LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::FileExplorerTabControl::TabView_SelectionChanged(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Microsoft::UI::Xaml::Controls::SelectionChangedEventArgs const &))"},
         &TabViewSelectionChanged_Original,
         TabViewSelectionChanged_Hook,
         true},
    };
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks)))
        Wh_Log(L"Moving tabs is not available");
}

void HookExplorerFrame() {
    HMODULE module = LoadLibraryExW(L"ExplorerFrame.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module)
        return;

    // ExplorerFrame.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(private: void __cdecl CExplorerFrame::_OnCommand(unsigned __int64,__int64))"},
         &FrameOnCommand_Original,
         FrameOnCommand_Hook,
         true},
        {{LR"(private: long __cdecl CExplorerFrame::TryGetFileExplorerTabsExtensionHelpers(unsigned int,struct IFileExplorerTabsExtensionHelpers * *))"},
         &FrameGetTabHelpers_Original,
         nullptr,
         true},
        {{LR"(private: long __cdecl CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct FEBrowserTab &)const )",
          LR"(private: long __cdecl CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct FEBrowserTab &)const)",
          LR"(private: long __cdecl CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct FEBrowserTab &) const)"},
         &FrameGetBrowserTab_Original,
         nullptr,
         true},
    };
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks)))
        Wh_Log(L"Direct selection of tabs is not available");
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && !g_tabStripHooked && !g_unloading &&
        module == GetModuleHandleW(L"FileExplorerExtensions.dll")) {
        DWORD error = GetLastError();
        HookTabStrip(module);
        Wh_ApplyHookOperations();
        SetLastError(error);
    }
    return module;
}

std::vector<HWND> GetFrames() {
    std::lock_guard lock(g_framesLock);
    std::vector<HWND> windows;
    for (auto const& [window, frame] : g_frames)
        windows.push_back(window);
    return windows;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    g_requestMessage = RegisterWindowMessageW(kRequestMessage);
    if (!g_requestMessage)
        return FALSE;

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                   DwmSetWindowAttribute_Hook,
                                   &DwmSetWindowAttribute_Original);

    auto loadLibrary = reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(
        GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW"));
    WindhawkUtils::SetFunctionHook(loadLibrary, LoadLibraryExW_Hook,
                                   &LoadLibraryExW_Original);

    // The hooks become active when this function returns. Explorer often starts
    // a new process for a folder and creates its window right away, so anything
    // slow, like loading symbols, has to wait until Wh_ModAfterInit.
    return TRUE;
}

void Wh_ModAfterInit() {
    for (HWND window = nullptr;
         (window = FindWindowExW(nullptr, window, ETU_FRAME_CLASS, nullptr)) !=
         nullptr;) {
        DWORD process = 0;
        GetWindowThreadProcessId(window, &process);
        if (process == GetCurrentProcessId())
            AttachFrame(window);
    }

    g_presenceEvent = CreateEventW(nullptr, TRUE, FALSE, kPresenceEvent);

    HookExplorerFrame();
    if (HMODULE module = GetModuleHandleW(L"FileExplorerExtensions.dll"))
        HookTabStrip(module);
    Wh_ApplyHookOperations();
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    if (g_presenceEvent)
        CloseHandle(std::exchange(g_presenceEvent, nullptr));
}

void Wh_ModUninit() {
    Wh_Log(L">");

    for (HWND window : GetFrames()) {
        SendMessageW(window, g_requestMessage,
                     static_cast<WPARAM>(Request::Detach), 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(window,
                                                         FrameSubclassProc);
    }
    std::lock_guard lock(g_framesLock);
    g_frames.clear();
}

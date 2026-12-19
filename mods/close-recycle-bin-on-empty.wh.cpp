// ==WindhawkMod==
// @id              close-recycle-bin-on-empty
// @name            Close Recycle Bin on Empty
// @name:zh-CN      清空后关闭回收站
// @description     Close the current Recycle Bin window or tab after successfully emptying it
// @description:zh-CN 成功清空回收站后，自动关闭当前回收站窗口或标签页
// @version         1.1.1
// @author          1Dot
// @github          https://github.com/1-Dot
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lshell32 -lole32 -luuid
// @license         MIT
// ==/WindhawkMod==

// SPDX-License-Identifier: MIT

// ==WindhawkModReadme==
/*
# Close Recycle Bin on Empty

Use **Empty Recycle Bin** in File Explorer to close the current Recycle Bin
tab after a successful operation. Explorer handles confirmation and deletion.
Other tabs stay open. Cancelling or leaving items in the bin keeps the tab open.

The mod checks the original view again before closing. It skips ambiguous
targets and never searches background windows. If Windows supplies no owner,
only the foreground Explorer window is eligible.

Only SHEmptyRecycleBinW/A calls in explorer.exe are intercepted. Explorer's
browser message and Close Tab command are undocumented and may vary by build.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <windhawk_api.h>
#include <wrl/client.h>
#include <atomic>
#include <memory>
#include <mutex>

namespace {
using Microsoft::WRL::ComPtr;
using Pidl = std::unique_ptr<ITEMIDLIST, decltype(&CoTaskMemFree)>;
constexpr UINT kGetShellBrowser = WM_USER + 7;
constexpr UINT kCloseTab = 0xA021;
decltype(&SHEmptyRecycleBinW) g_emptyW;
decltype(&SHEmptyRecycleBinA) g_emptyA;
std::atomic<bool> g_unloading{};
thread_local bool g_inside{};
UINT g_uiMessage;

bool IsExplorerWindow(HWND root) {
    DWORD pid{};
    wchar_t name[64]{};
    return root && GetWindowThreadProcessId(root, &pid) &&
           pid == GetCurrentProcessId() && GetClassNameW(root, name, 64) &&
           (!wcscmp(name, L"CabinetWClass") || !wcscmp(name, L"ExploreWClass"));
}

HWND ActiveTab(HWND root) {
    // Explorer can keep WS_VISIBLE on every tab. The selected tab is first in Z order.
    bool hasTabs = false;
    for (HWND tab = nullptr;
         (tab = FindWindowExW(root, tab, L"ShellTabWindowClass", nullptr));) {
        hasTabs = true;
        if (GetWindowLongPtrW(tab, GWL_STYLE) & WS_VISIBLE) {
            return tab;
        }
    }
    return hasTabs ? nullptr : root;
}

// All COM objects are local to the browser's UI thread.
HWND BinView(HWND tab) {
    if (!tab || GetWindowThreadProcessId(tab, nullptr) != GetCurrentThreadId())
        return nullptr;
    auto* browser = reinterpret_cast<IShellBrowser*>(
        SendMessageW(tab, kGetShellBrowser, 0, 0));  // borrowed
    ComPtr<IShellView> view;
    ComPtr<IFolderView> fv;
    ComPtr<IPersistFolder2> folder;
    HWND hwnd{};
    if (!browser || FAILED(browser->QueryActiveShellView(&view)) || !view ||
        FAILED(view->GetWindow(&hwnd)) || !IsChild(tab, hwnd) ||
        FAILED(view.As(&fv)) || !fv ||
        FAILED(fv->GetFolder(IID_PPV_ARGS(&folder))) || !folder)
        return nullptr;

    PIDLIST_ABSOLUTE current{}, bin{};
    HRESULT hr = folder->GetCurFolder(&current);
    Pidl currentOwner(current, CoTaskMemFree);
    if (hr != S_OK || !current) return nullptr;
    hr = SHGetKnownFolderIDList(FOLDERID_RecycleBinFolder, 0, nullptr, &bin);
    Pidl binOwner(bin, CoTaskMemFree);
    return hr == S_OK && bin && ILIsEqual(current, bin) ? hwnd : nullptr;
}

struct Target {
    HWND root{}, tab{}, view{};
    DWORD thread{};
};

std::atomic<UINT_PTR> g_pending{};
std::atomic<unsigned> g_callbacks{};

bool Inspect(Target& t, bool close, UINT_PTR request = 0) {
    if (g_unloading || t.thread != GetCurrentThreadId() ||
        !IsExplorerWindow(t.root) || ActiveTab(t.root) != t.tab)
        return false;
    HWND view = BinView(t.tab);
    if (!view || g_unloading || ActiveTab(t.root) != t.tab ||
        !IsChild(t.tab, view)) return false;
    if (!close) {
        t.view = view;
        return true;
    }
    if (view != t.view || (request && g_pending != request)) return false;
    if (t.tab == t.root)
        SendMessageW(t.root, WM_CLOSE, 0, 0);
    else
        SendMessageW(t.tab, WM_COMMAND, kCloseTab, 1);
    return true;
}

// One short UI request at a time. Messages carry only a serial number.
// Copy the handles under lock, never hold the lock across COM or window calls.
std::mutex g_lock;
UINT_PTR g_serial{};
Target g_target;
bool g_close{}, g_claimed{}, g_ok{};

LRESULT CALLBACK UiHook(int code, WPARAM wp, LPARAM lp) {
    ++g_callbacks;
    struct Leave { ~Leave() { --g_callbacks; } } leave;
    auto* msg = reinterpret_cast<const CWPRETSTRUCT*>(lp);
    if (code == HC_ACTION && msg->message == g_uiMessage && msg->wParam) {
        Target local{};
        bool close = false;
        {
            std::lock_guard guard(g_lock);
            if (msg->wParam == g_pending && msg->hwnd == g_target.root &&
                !g_claimed && g_target.thread == GetCurrentThreadId()) {
                g_claimed = true;
                local = g_target;
                close = g_close;
            }
        }
        if (local.root) {
            bool ok = Inspect(local, close, msg->wParam);
            std::lock_guard guard(g_lock);
            if (g_pending == msg->wParam) {
                g_target = local;
                g_ok = ok;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

bool OnUi(Target& t, bool close) {
    if (t.thread == GetCurrentThreadId()) return Inspect(t, close);
    if (!t.thread || g_unloading) return false;
    UINT_PTR id;
    {
        std::lock_guard guard(g_lock);
        if (g_pending) return false;
        id = g_pending = ++g_serial;
        g_target = t;
        g_close = close;
        g_claimed = g_ok = false;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROCRET, UiHook, nullptr, t.thread);
    if (hook) {
        SendMessageTimeoutW(t.root, g_uiMessage, id, 0,
                            SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT, 500, nullptr);
        UnhookWindowsHookEx(hook);
    }
    std::lock_guard guard(g_lock);
    g_pending = 0;
    if (g_ok) t = g_target;
    return g_ok;
}

LONGLONG Count() {
    SHQUERYRBINFO info{};
    info.cbSize = sizeof(info);
    return SHQueryRecycleBinW(nullptr, &info) == S_OK ? info.i64NumItems : -1;
}

template <typename Original, typename Path>
HRESULT EmptyAndClose(Original original, HWND owner, Path path, DWORD flags) {
    if (g_inside || g_unloading) return original(owner, path, flags);
    g_inside = true;
    struct ResetDepth { ~ResetDepth() { g_inside = false; } } reset;
    HWND root = GetAncestor(owner ? owner : GetForegroundWindow(), GA_ROOT);
    if (!IsExplorerWindow(root)) return original(owner, path, flags);
    Target t{root, ActiveTab(root), nullptr, GetWindowThreadProcessId(root, nullptr)};
    if (!t.tab) return original(owner, path, flags);
    // A command bar can be outside the tab, but a hidden sibling can't own it.
    for (HWND child = owner; child && child != root; child = GetParent(child)) {
        wchar_t name[64]{};
        if (GetClassNameW(child, name, 64) && !wcscmp(name, L"ShellTabWindowClass") &&
            child != t.tab) return original(owner, path, flags);
    }
    bool captured = OnUi(t, false) && Count() > 0;
    HRESULT hr = original(owner, path, flags);
    if (captured && hr == S_OK && !g_unloading && Count() == 0)
        OnUi(t, true);
    Wh_Log(L"Empty Recycle Bin hr=0x%08lX captured=%d", (ULONG)hr, captured);
    return hr;
}

HRESULT WINAPI EmptyWHook(HWND owner, LPCWSTR path, DWORD flags) {
    return EmptyAndClose(g_emptyW, owner, path, flags);
}

HRESULT WINAPI EmptyAHook(HWND owner, LPCSTR path, DWORD flags) {
    return EmptyAndClose(g_emptyA, owner, path, flags);
}

}  // namespace

BOOL Wh_ModInit() {
    g_unloading = false;
    g_uiMessage = RegisterWindowMessageW(
        L"Windhawk.CloseRecycleBinOnEmpty.UiTask.v2");
    HMODULE shell = GetModuleHandleW(L"shell32.dll");
    if (!shell || !g_uiMessage) return FALSE;

    auto* emptyW = reinterpret_cast<void*>(GetProcAddress(shell, "SHEmptyRecycleBinW"));
    auto* emptyA = reinterpret_cast<void*>(GetProcAddress(shell, "SHEmptyRecycleBinA"));
    if (!emptyW || !Wh_SetFunctionHook(emptyW, reinterpret_cast<void*>(EmptyWHook),
                                     reinterpret_cast<void**>(&g_emptyW))) {
        return FALSE;
    }
    if (emptyA && emptyA != emptyW &&
        !Wh_SetFunctionHook(emptyA, reinterpret_cast<void*>(EmptyAHook),
                            reinterpret_cast<void**>(&g_emptyA))) {
        return FALSE;
    }
    return TRUE;
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
}

void Wh_ModUninit() {
    // A timed-out callback can still be returning from Explorer.
    while (g_callbacks.load()) Sleep(10);
}

// ==WindhawkMod==
// @id              explorer-ctrl-t-duplicate-folder
// @name            Explorer Ctrl+T Duplicate Folder
// @description     Open the current folder in a foreground tab with Ctrl+T and copy Back and Forward history when available.
// @version         0.3
// @author          davuses
// @github          https://github.com/davuses
// @license         MIT
// @architecture    x86-64
// @include         explorer.exe
// @compilerOptions -lole32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Ctrl+T Duplicate Folder

Press **Ctrl+T** in File Explorer to open the active folder in a new foreground
tab in the same window. The **+** button keeps its usual behavior.

The mod asks Explorer to clone the active tab's navigation history so you can
go Back or Forward independently in the new tab. If cloning is unavailable,
the new tab still opens the current folder. If the folder cannot be resolved,
Explorer handles Ctrl+T normally.

## Compatibility

Designed for Windows 11 File Explorer with tabs. After a Windows update,
Ctrl+T can still duplicate the folder if the required Explorer functions
are available. History copying is experimental and limited to x64 systems
with ExplorerFrame.dll 10.0.26100.8972 (Windows build 26300.9974).
On other versions, the new tab starts with fresh history.

## Credits

[Explorer Command Bar](https://windhawk.net/mods/explorer-command-bar) by
DanRotaru informed the active Shell view lookup.
[Explorer Tab Router](https://windhawk.net/mods/explorer-tab-router) by
afate123 informed the native tab handling and symbol resolution. Both are
MIT licensed.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <shlobj.h>
#include <wrl/client.h>
#include <shdeprecated.h>

namespace {
using Microsoft::WRL::ComPtr;
HMODULE g_explorerFrameModule;

// Only the prefix accessed by CShellBrowser::_InitializeBrowserState.
struct Params {
    BYTE reserved[0x10];
    ITravelLog* log;
    DWORD flags;
};
HRESULT (*CShellBrowser_GetTravelLog)(void*, ITravelLog**);
HRESULT (*CShellBrowser_InitializeTravelLog)(void*, ITravelLog*, DWORD);
HRESULT (*CShellBrowser_InitializeBrowserState_Original)(void*, PCIDLIST_ABSOLUTE, Params*);

struct Request {
    void* tabs;
    PCIDLIST_ABSOLUTE folder;
    ITravelLog* copy;
};
thread_local Request* request;

// Verified on ExplorerFrame 26100.8972. WM_USER+7 gives CShellBrowser+0x10,
// while GetTravelLog takes the adjacent service interface at +0x20.
ComPtr<ITravelLog> CloneHistory(IShellBrowser* browser) {
    ComPtr<ITravelLog> original, copy;
    auto ptr = reinterpret_cast<BYTE*>(browser);
    auto base = reinterpret_cast<BYTE*>(g_explorerFrameModule);
    if (!CShellBrowser_GetTravelLog || !CShellBrowser_InitializeBrowserState_Original || !CShellBrowser_InitializeTravelLog ||
        *reinterpret_cast<void**>(ptr) != base + 0x26c160 ||
        *reinterpret_cast<void**>(ptr + 0x10) != base + 0x26c388 ||
        FAILED(CShellBrowser_GetTravelLog(ptr + 0x10, &original)) || !original ||
        FAILED(original->Clone(&copy)) || !copy || copy.Get() == original.Get())
        return {};
    return copy;
}

HRESULT InitState(void* target, PCIDLIST_ABSOLUTE folder, Params* params) {
    Request* current = request;
    // AddTabAtIndex passes this frame's IETHREADPARAM to CBrowserHost.
    // Never write into it: Explorer can reuse it on subsequent tabs.
    if (current && params && params == *reinterpret_cast<Params**>(
            static_cast<BYTE*>(current->tabs) + 0x35d0) &&
        folder && ILIsEqual(folder, current->folder)) {
        request = nullptr;
        if (!params->log) {
            // Native initialization QIs the clone and suppresses the first
            // history append, so Forward survives the initial navigation.
            HRESULT hr = CShellBrowser_InitializeTravelLog(target, current->copy, params->flags);
            Wh_Log(L"History initialization 0x%08X", (unsigned)hr);
        }
    }
    return CShellBrowser_InitializeBrowserState_Original(target, folder, params);
}

void (*CExplorerFrame_OnCommand_Original)(void*, WPARAM, LPARAM);

HRESULT (*CExplorerFrame_AddTab_Original)(void*, PCIDLIST_ABSOLUTE, int, GUID*);

// Only the synchronous Ctrl+T command can supply a window. A nested
// command shadows the outer request until it returns.
thread_local HWND pendingWindow;

void OnCommand(void* frame, WPARAM wParam, LPARAM lParam) {
    HWND saved = pendingWindow;
    pendingWindow = nullptr;
    if (LOWORD(wParam) == 0xA21B && !lParam &&
        (HIWORD(wParam) == 1 || (!HIWORD(wParam) &&
         GetKeyState(VK_CONTROL) < 0 && GetKeyState('T') < 0))) {
        HWND root = GetActiveWindow();
        WCHAR name[32];
        if (root && GetClassNameW(root, name, ARRAYSIZE(name)) &&
            wcscmp(name, L"CabinetWClass") == 0) {
            pendingWindow = root;
        }
    }
    CExplorerFrame_OnCommand_Original(frame, wParam, lParam);
    pendingWindow = saved;
}

// Explorer Command Bar (DanRotaru, MIT) documents the borrowed browser.
// CShellBrowser::WndProcBS on this build returns it for WM_USER + 7.
PIDLIST_ABSOLUTE CurrentFolder(HWND root, ComPtr<ITravelLog>& history) {
    HWND tab = FindWindowExW(root, nullptr, L"ShellTabWindowClass", nullptr);
    if (!tab || !IsWindowVisible(tab) ||
        GetWindowThreadProcessId(tab, nullptr) != GetCurrentThreadId())
        return nullptr;

    auto browser = reinterpret_cast<IShellBrowser*>(
        SendMessageW(tab, WM_USER + 7, 0, 0));
    ComPtr<IShellView> view;
    ComPtr<IFolderView> folder;
    ComPtr<IPersistFolder2> persist;
    if (!browser || FAILED(browser->QueryActiveShellView(&view)) || !view ||
        FAILED(view.As(&folder)) ||
        FAILED(folder->GetFolder(IID_PPV_ARGS(&persist))) || !persist)
        return nullptr;

    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(persist->GetCurFolder(&pidl))) {
        CoTaskMemFree(pidl);
        return nullptr;
    }
    if (pidl && CShellBrowser_GetTravelLog) history = CloneHistory(browser);
    return pidl;
}

HRESULT AddTab(void* tabs, PCIDLIST_ABSOLUTE location, int source, GUID* id) {
    HWND root = pendingWindow;
    if (!root || location || source != 3 || !id || root != GetActiveWindow()) {
        return CExplorerFrame_AddTab_Original(tabs, location, source, id);
    }
    pendingWindow = nullptr;
    ComPtr<ITravelLog> history;
    PIDLIST_ABSOLUTE pidl = CurrentFolder(root, history);

    // The original caller selects the returned GUID. Never retry creation.
    Request current{tabs, pidl, history.Get()};
    Request* saved = request;
    request = history ? &current : nullptr;
    HRESULT result = CExplorerFrame_AddTab_Original(tabs, pidl, source, id);
    request = saved;
    CoTaskMemFree(pidl);
    return result;
}

bool Install(HMODULE image) {
    // Only history uses private object layouts. On other builds install
    // just the two folder hooks, without resolving any history symbols.
    size_t hookCount = 2;
#if defined(__x86_64__) && !defined(__arm64ec__)
    auto base = reinterpret_cast<const BYTE*>(image);
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    const bool knownHistoryLayout =
        nt->FileHeader.TimeDateStamp == 0x8f9c8877 &&
        nt->OptionalHeader.SizeOfImage == 0x327000;
#else
    const bool knownHistoryLayout = false;
#endif

    WindhawkUtils::SYMBOL_HOOK explorerFrameDllHooks[] = {
        {{L"private: void __cdecl CExplorerFrame::_OnCommand(unsigned __int64,__int64)"}, &CExplorerFrame_OnCommand_Original, OnCommand},
        {{L"public: virtual long __cdecl CExplorerFrame::AddTab(struct _ITEMIDLIST_ABSOLUTE const *,enum NewTabEntryPoint,struct _GUID *)"},
         &CExplorerFrame_AddTab_Original, AddTab},
        {{L"public: virtual long __cdecl CShellBrowser::GetTravelLog(struct ITravelLog * *)"},
         &CShellBrowser_GetTravelLog, nullptr, true},
        {{L"private: long __cdecl CShellBrowser::_InitializeTravelLog(struct ITravelLog *,unsigned long)"},
         &CShellBrowser_InitializeTravelLog, nullptr, true},
        {{L"private: long __cdecl CShellBrowser::_InitializeBrowserState(struct _ITEMIDLIST_ABSOLUTE const *,struct IETHREADPARAM *)"},
         &CShellBrowser_InitializeBrowserState_Original, InitState, true},
    };
    if (knownHistoryLayout) hookCount = ARRAYSIZE(explorerFrameDllHooks);
    return WindhawkUtils::HookSymbols(image, explorerFrameDllHooks, hookCount);
}
}

BOOL Wh_ModInit() {
    g_explorerFrameModule = LoadLibraryExW(L"ExplorerFrame.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_explorerFrameModule) return FALSE;
    if (Install(g_explorerFrameModule)) return TRUE;
    FreeLibrary(g_explorerFrameModule);
    g_explorerFrameModule = nullptr;
    return FALSE;
}

void Wh_ModUninit() {
    if (g_explorerFrameModule) FreeLibrary(g_explorerFrameModule);
}

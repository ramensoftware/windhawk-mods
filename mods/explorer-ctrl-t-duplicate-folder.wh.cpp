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

This release targets **Windows 11 x64 build 26300.9974** with
**ExplorerFrame.dll 10.0.26100.8972**. It checks the DLL timestamp and image
size before installing hooks. A Windows update can disable the mod until the
internal layouts are reviewed. Windhawk needs matching ExplorerFrame symbols.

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
HMODULE module;

// Only the prefix accessed by CShellBrowser::_InitializeBrowserState.
struct Params {
    BYTE reserved[0x10];
    ITravelLog* log;
    DWORD flags;
};
HRESULT (*getLog)(void*, ITravelLog**);
HRESULT (*initLog)(void*, ITravelLog*, DWORD);
HRESULT (*initState)(void*, PCIDLIST_ABSOLUTE, Params*);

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
    auto base = reinterpret_cast<BYTE*>(module);
    if (!getLog || !initState || !initLog ||
        *reinterpret_cast<void**>(ptr) != base + 0x26c160 ||
        *reinterpret_cast<void**>(ptr + 0x10) != base + 0x26c388 ||
        FAILED(getLog(ptr + 0x10, &original)) || !original ||
        FAILED(original->Clone(&copy)) || !copy || copy.Get() == original.Get())
        return {};
    return copy;
}

HRESULT InitState(void* target, PCIDLIST_ABSOLUTE folder, Params* params) {
    Request* r = request;
    // AddTabAtIndex passes this frame's IETHREADPARAM to CBrowserHost.
    // Never write into it: Explorer can reuse it on subsequent tabs.
    if (r && params && params == *reinterpret_cast<Params**>(
            static_cast<BYTE*>(r->tabs) + 0x35d0) &&
        folder && ILIsEqual(folder, r->folder)) {
        request = nullptr;
        if (!params->log) {
            // Native initialization QIs the clone and suppresses the first
            // history append, so Forward survives the initial navigation.
            HRESULT hr = initLog(target, r->copy, params->flags);
            Wh_Log(L"History initialization 0x%08X", (unsigned)hr);
        }
    }
    return initState(target, folder, params);
}

void (*command)(void*, WPARAM, LPARAM);

HRESULT (*add)(void*, PCIDLIST_ABSOLUTE, int, GUID*);

// Only the synchronous accelerator dispatch may supply a frame. Nested
// commands shadow it, and AddTab consumes it before calling Shell code.
thread_local void* pendingFrame;

void OnCommand(void* frame, WPARAM w, LPARAM l) {
    void* saved = pendingFrame;
    bool shortcut = HIWORD(w) == 1 ||
                    (!HIWORD(w) && GetKeyState(VK_CONTROL) < 0 && GetKeyState('T') < 0);
    pendingFrame = (LOWORD(w) == 0xA21B && shortcut && !l) ? frame : nullptr;
    command(frame, w, l);
    pendingFrame = saved;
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
    if (pidl) history = CloneHistory(browser);
    return pidl;
}
HRESULT AddTab(void* tabs, PCIDLIST_ABSOLUTE location, int source, GUID* id) {
    void* frame = pendingFrame;
    // ExplorerFrame 26100.8972 passes its tabs interface at this + 0xe8.
    if (!frame || location || source != 3 || !id ||
        tabs != static_cast<BYTE*>(frame) + 0xe8) {
        return add(tabs, location, source, id);
    }
    pendingFrame = nullptr;

    ComPtr<ITravelLog> history;
    HWND root = GetActiveWindow();
    PIDLIST_ABSOLUTE pidl = root && root == *reinterpret_cast<HWND*>(
        static_cast<BYTE*>(frame) + 8) ? CurrentFolder(root, history) : nullptr;
    Wh_Log(L"Ctrl+T folder resolved = %d", pidl != nullptr);

    // The original caller selects the returned GUID. Never retry creation.
    Request current{tabs, pidl, history.Get()};
    Request* saved = request;
    request = history ? &current : nullptr;
    HRESULT result = add(tabs, pidl, source, id);
    request = saved;
    CoTaskMemFree(pidl);
    return result;
}

bool Install(HMODULE image) {
    auto base = reinterpret_cast<const BYTE*>(image);
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (nt->FileHeader.TimeDateStamp != 0x8f9c8877 ||
        nt->OptionalHeader.SizeOfImage != 0x327000) {
        Wh_Log(L"Unsupported ExplorerFrame.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK explorerFrameDllHooks[] = {
        {{L"private: void __cdecl CExplorerFrame::_OnCommand(unsigned __int64,__int64)"}, &command, OnCommand},
        {{L"public: virtual long __cdecl CExplorerFrame::AddTab(struct _ITEMIDLIST_ABSOLUTE const *,enum NewTabEntryPoint,struct _GUID *)"},
         &add, AddTab},
        {{L"public: virtual long __cdecl CShellBrowser::GetTravelLog(struct ITravelLog * *)"},
         &getLog, nullptr, true},
        {{L"private: long __cdecl CShellBrowser::_InitializeTravelLog(struct ITravelLog *,unsigned long)"},
         &initLog, nullptr, true},
        {{L"private: long __cdecl CShellBrowser::_InitializeBrowserState(struct _ITEMIDLIST_ABSOLUTE const *,struct IETHREADPARAM *)"},
         &initState, InitState, true},
    };
    return WindhawkUtils::HookSymbols(image, explorerFrameDllHooks,
                                      ARRAYSIZE(explorerFrameDllHooks));
}
}

BOOL Wh_ModInit() {
    module = LoadLibraryExW(L"ExplorerFrame.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return FALSE;
    if (Install(module)) return TRUE;
    FreeLibrary(module);
    module = nullptr;
    return FALSE;
}

void Wh_ModUninit() {
    if (module) FreeLibrary(module);
}

// ==WindhawkMod==
// @id ctrl-g-last-explorer-folder
// @name Ctrl+G - Last Explorer Folder
// @description Jump from a standard file dialog to the most recently used Explorer folder.
// @version 0.1.0
// @author Shawn
// @github https://github.com/iamnoonethen
// @include *
// @architecture x86
// @architecture amd64
// @compilerOptions -lole32 -loleaut32 -luuid -lshell32 -lcomdlg32 -ladvapi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Ctrl+G - Last Explorer Folder

Visit a folder in File Explorer. In an Open, Save As, or Select Folder dialog,
press **Ctrl+G** to jump to that folder. In a modern Save As dialog you can
type the file name first. Pressing the shortcut changes the folder and leaves
the file name in place.

- If another command uses Ctrl+G, choose **Use Ctrl+Shift+G** in the settings.
- In tabbed Explorer, the active tab of the most recently used window supplies
  the folder. Locations such as This PC have no filesystem path.
- You can close the Explorer window and still jump to its last valid folder
  while the tracker is running.
- Works with modern Windows file dialogs, Explorer-style legacy Open/Save
  dialogs and the classic folder tree. Applications with custom file pickers
  may handle the shortcut themselves.

[Quick Explorer Switcher](https://windhawk.net/mods/quick-explorer-switcher)
adds shortcuts for open Explorer folders in the modern dialog's navigation
pane. This mod keeps the dialog layout intact and lets you jump on demand,
including in supported classic dialogs.

After enabling, restart the applications where you want to use the shortcut.
Close open file dialogs before disabling or updating the mod.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- useShift: false
  $name: Use Ctrl+Shift+G
  $description: Enable if Ctrl+G conflicts with an application's shortcut.
- legacyBrowser: true
  $name: Legacy Open/Save compatibility
  $description: Use the historical WM_USER+7 shell-browser protocol in recognized legacy file dialogs.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_api.h>
#include <commdlg.h>
#include <dlgs.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <exdisp.h>
#include <servprov.h>
#include <sddl.h>
#include <atomic>
#include <string>
#include <vector>
#include <cwchar>

namespace {
template<class T> struct Com {
    T* p = nullptr;
    ~Com() { if (p) p->Release(); }
    T* operator->() const { return p; }
    Com() = default;
    Com(const Com&) = delete;
    Com& operator=(const Com&) = delete;
};

constexpr DWORD kMagic = 0x31474357; // WCG1, fixed cross-bitness layout
constexpr size_t kPathChars = 32768;
struct Shared {
    DWORD magic;
    DWORD tick;
    DWORD length;
    WCHAR path[kPathChars];
};
static_assert(sizeof(Shared) == 12 + kPathChars * 2);
std::wstring g_base;
HANDLE g_stop = nullptr, g_worker = nullptr;
HANDLE g_mapping = nullptr, g_lock = nullptr;
Shared* g_shared = nullptr;
HWND g_lastExplorer = nullptr; // only accessed by the tracker's STA
DWORD g_lastExplorerPid = 0;
std::wstring g_lastPath;
std::atomic<bool> g_stopping{false}, g_shift{false}, g_legacy{true};
std::atomic<unsigned> g_activeDialogs{0};
bool g_isExplorer = false;

bool ClassIs(HWND w, PCWSTR name) {
    WCHAR cls[128]{};
    return GetClassNameW(w, cls, ARRAYSIZE(cls)) && !wcscmp(cls, name);
}
bool ExplorerWindow(HWND w) {
    return w && (ClassIs(w, L"CabinetWClass") || ClassIs(w, L"ExploreWClass"));
}
bool Lock(HANDLE h) {
    if (!h) return false;
    DWORD r = WaitForSingleObject(h, 0);
    return r == WAIT_OBJECT_0 || r == WAIT_ABANDONED;
}

// Do not share HWNDs, pointers, size_t, or COM objects across x86/x64 processes.
void Publish(const std::wstring& path) {
    if (!g_shared || !Lock(g_lock)) return;
    g_shared->magic = kMagic;
    g_shared->tick = GetTickCount();
    size_t n = path.size() < kPathChars ? path.size() : 0;
    g_shared->length = static_cast<DWORD>(n);
    memcpy(g_shared->path, path.c_str(), n * sizeof(WCHAR));
    g_shared->path[n] = 0;
    ReleaseMutex(g_lock);
}

bool ReadTarget(std::wstring& path) {
    // Open on demand: readers cannot keep an obsolete tracker mapping alive.
    HANDLE lock = OpenMutexW(SYNCHRONIZE | MUTEX_MODIFY_STATE, FALSE,
                             (g_base + L"-lock").c_str());
    HANDLE mapping = OpenFileMappingW(FILE_MAP_READ, FALSE,
                                      (g_base + L"-data").c_str());
    if (!lock || !mapping) {
        if (lock) CloseHandle(lock);
        if (mapping) CloseHandle(mapping);
        return false;
    }
    auto p = static_cast<const Shared*>(MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, sizeof(Shared)));
    bool ok = false;
    if (p && Lock(lock)) {
        if (p->magic == kMagic && p->length > 0 && p->length < kPathChars &&
            p->path[p->length] == 0 && DWORD(GetTickCount() - p->tick) < 5000) {
            path.assign(p->path, p->length);
            ok = true;
        }
        ReleaseMutex(lock);
    }
    if (p) UnmapViewOfFile(p);
    CloseHandle(mapping);
    CloseHandle(lock);
    return ok;
}

bool InitName() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return false;
    DWORD bytes = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &bytes);
    std::vector<BYTE> buf(bytes);
    bool ok = GetTokenInformation(token, TokenUser, buf.data(), bytes, &bytes);
    CloseHandle(token);
    if (!ok) return false;
    LPWSTR sid = nullptr;
    if (!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buf.data())->User.Sid, &sid)) return false;
    // Local namespace separates sessions; SID separates users. Default token
    // DACL is retained. No low-integrity or cross-user access is granted.
    g_base = std::wstring(L"Local\\Windhawk-CtrlG-v1-") + sid;
    LocalFree(sid);
    return true;
}

void ObserveForeground(HWND w) {
    if (!ExplorerWindow(w) || w == g_lastExplorer) return;
    g_lastExplorer = w;
    GetWindowThreadProcessId(w, &g_lastExplorerPid);
    g_lastPath.clear();
    Publish(g_lastPath); // never jump to the previous window while resolving
}
void CALLBACK ForegroundEvent(HWINEVENTHOOK, DWORD, HWND w, LONG, LONG, DWORD, DWORD) {
    ObserveForeground(w);
}

// Microsoft Shell COM chain; filesystem paths avoid URL escaping/localization.
// The shell view HWND visibility rejects inactive Windows 11 tabs. Multiple
// visible candidates are ambiguous, so we do not guess based on enumeration.
bool FolderFromExplorer(IShellWindows* windows, HWND wanted, std::wstring& path) {
    long count = 0;
    if (FAILED(windows->get_Count(&count))) return false;
    int matches = 0;
    for (long i = 0; i < count; ++i) {
        VARIANT index{};
        index.vt = VT_I4;
        index.lVal = i;
        Com<IDispatch> dispatch;
        if (FAILED(windows->Item(index, &dispatch.p)) || !dispatch.p) continue;
        Com<IWebBrowserApp> app;
        if (FAILED(dispatch->QueryInterface(IID_PPV_ARGS(&app.p)))) continue;
        SHANDLE_PTR hwnd = 0;
        if (FAILED(app->get_HWND(&hwnd)) || reinterpret_cast<HWND>(hwnd) != wanted) continue;
        Com<IServiceProvider> provider;
        if (FAILED(app->QueryInterface(IID_PPV_ARGS(&provider.p)))) continue;
        Com<IShellBrowser> browser;
        if (FAILED(provider->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&browser.p)))) continue;
        Com<IShellView> view;
        if (FAILED(browser->QueryActiveShellView(&view.p))) continue;
        HWND viewWindow = nullptr;
        if (FAILED(view->GetWindow(&viewWindow)) || !viewWindow ||
            GetAncestor(viewWindow, GA_ROOT) != wanted || !IsWindowVisible(viewWindow)) continue;
        if (++matches > 1) return false;
        Com<IFolderView> folderView;
        Com<IPersistFolder2> folder;
        if (FAILED(view->QueryInterface(IID_PPV_ARGS(&folderView.p))) ||
            FAILED(folderView->GetFolder(IID_PPV_ARGS(&folder.p)))) continue;
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (FAILED(folder->GetCurFolder(&pidl))) continue;
        PWSTR value = nullptr;
        HRESULT hr = SHGetNameFromIDList(pidl, SIGDN_FILESYSPATH, &value);
        if (SUCCEEDED(hr) && value) path = value;
        CoTaskMemFree(value);
        CoTaskMemFree(pidl);
    }
    return matches == 1 && !path.empty();
}

DWORD WINAPI Tracker(void*) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hr)) return 0;
    // Extra explorer.exe processes compete; only one enumerates and publishes.
    HANDLE leader = CreateMutexW(nullptr, FALSE, (g_base + L"-leader").c_str());
    bool ownsLeader = false;
    HWINEVENTHOOK events = nullptr;
    Com<IShellWindows> windows;
    while (WaitForSingleObject(g_stop, 0) != WAIT_OBJECT_0) {
        if (!ownsLeader && Lock(leader)) {
            ownsLeader = true;
            g_lock = CreateMutexW(nullptr, FALSE, (g_base + L"-lock").c_str());
            g_mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE,
                                           0, sizeof(Shared), (g_base + L"-data").c_str());
            if (g_mapping) g_shared = static_cast<Shared*>(MapViewOfFile(
                g_mapping, FILE_MAP_WRITE, 0, 0, sizeof(Shared)));
            Publish(L"");
            events = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                nullptr, ForegroundEvent, 0, 0, WINEVENT_OUTOFCONTEXT);
            ObserveForeground(GetForegroundWindow());
        }
        if (ownsLeader) {
            ObserveForeground(GetForegroundWindow()); // fallback if WinEvent unavailable
            if (!windows.p) CoCreateInstance(CLSID_ShellWindows, nullptr,
                CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(&windows.p));
            DWORD pid = 0;
            GetWindowThreadProcessId(g_lastExplorer, &pid);
            if (windows.p && ExplorerWindow(g_lastExplorer) && pid == g_lastExplorerPid &&
                !IsIconic(g_lastExplorer)) {
                HWND sampled = g_lastExplorer;
                std::wstring path;
                if (!FolderFromExplorer(windows.p, sampled, path)) path.clear();
                // COM calls can pump the STA and deliver a newer foreground event.
                if (sampled == g_lastExplorer) g_lastPath = std::move(path);
            }
            Publish(g_lastPath);
            // Recreate the automation object after a shell disconnect.
            long count;
            if (windows.p && FAILED(windows->get_Count(&count))) {
                windows.p->Release();
                windows.p = nullptr;
                g_lastPath.clear();
                Publish(g_lastPath);
            }
        }
        // A real STA message pump is necessary for WinEvent and Shell COM.
        DWORD deadline = GetTickCount() + 200;
        for (;;) {
            LONG remaining = static_cast<LONG>(deadline - GetTickCount());
            if (remaining <= 0) break;
            DWORD r = MsgWaitForMultipleObjects(1, &g_stop, FALSE, remaining, QS_ALLINPUT);
            if (r != WAIT_OBJECT_0 + 1) break;
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
    }
    if (events) UnhookWinEvent(events);
    if (ownsLeader) {
        Publish(L"");
        if (g_shared) UnmapViewOfFile(g_shared);
        if (g_mapping) CloseHandle(g_mapping);
        if (g_lock) CloseHandle(g_lock);
        g_shared = nullptr;
        g_mapping = g_lock = nullptr;
        ReleaseMutex(leader);
    }
    if (leader) CloseHandle(leader);
    if (windows.p) { windows.p->Release(); windows.p = nullptr; }
    CoUninitialize();
    return 0;
}

enum class Kind { Modern, File, Tree };
LRESULT CALLBACK KeyboardMessages(int code, WPARAM remove, LPARAM value);
struct DialogScope {
    Kind kind;
    IFileDialog* dialog = nullptr; // borrowed, only on its owning UI thread
    HWND tree = nullptr;
    PCIDLIST_ABSOLUTE root = nullptr;
    UINT flags = 0;
    BFFCALLBACK callback = nullptr;
    LPARAM callbackData = 0;
    HHOOK messages = nullptr;
    DialogScope* previous;
    static thread_local DialogScope* current;
    explicit DialogScope(Kind k) : kind(k), previous(current) {
        ++g_activeDialogs;
        current = this;
        // A thread-local Windows hook also covers user32's internal modal
        // loops, which need not call the exported GetMessage/PeekMessage APIs.
        if (!previous) {
            messages = SetWindowsHookExW(WH_GETMESSAGE, KeyboardMessages,
                                        nullptr, GetCurrentThreadId());
            if (!messages) Wh_Log(L"Dialog message hook failed: %lu", GetLastError());
        }
    }
    ~DialogScope() {
        if (messages) UnhookWindowsHookEx(messages);
        current = previous;
        --g_activeDialogs;
    }
};
thread_local DialogScope* DialogScope::current = nullptr;

using ShowFn = HRESULT (STDMETHODCALLTYPE*)(IFileDialog*, HWND);
ShowFn g_showOriginal[2]{};
void* g_showAddress[2]{};
HMODULE g_showModules[2]{};
HRESULT STDMETHODCALLTYPE Show0(IFileDialog* self, HWND owner) {
    DialogScope scope(Kind::Modern);
    scope.dialog = self;
    return g_showOriginal[0](self, owner);
}
HRESULT STDMETHODCALLTYPE Show1(IFileDialog* self, HWND owner) {
    DialogScope scope(Kind::Modern);
    scope.dialog = self;
    return g_showOriginal[1](self, owner);
}

// Discover Microsoft's Show implementation in a private STA, without changing
// the apartment type of the application/engine initialization thread.
DWORD WINAPI DiscoverShow(void*) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 0;
    const CLSID classes[] = {CLSID_FileOpenDialog, CLSID_FileSaveDialog};
    for (int i = 0; i < 2; ++i) {
        Com<IFileDialog> dialog;
        if (SUCCEEDED(CoCreateInstance(classes[i], nullptr, CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(&dialog.p)))) {
            void* address = (*reinterpret_cast<void***>(dialog.p))[3]; // IModalWindow::Show
            // Hold a module reference so the discovered implementation stays loaded.
            if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                    reinterpret_cast<PCWSTR>(address), &g_showModules[i]))
                g_showAddress[i] = address;
        }
    }
    CoUninitialize();
    return 0;
}

decltype(&GetOpenFileNameW) g_openW;
decltype(&GetOpenFileNameA) g_openA;
decltype(&GetSaveFileNameW) g_saveW;
decltype(&GetSaveFileNameA) g_saveA;
BOOL WINAPI OpenW(LPOPENFILENAMEW p) { DialogScope s(Kind::File); return g_openW(p); }
BOOL WINAPI OpenA(LPOPENFILENAMEA p) { DialogScope s(Kind::File); return g_openA(p); }
BOOL WINAPI SaveW(LPOPENFILENAMEW p) { DialogScope s(Kind::File); return g_saveW(p); }
BOOL WINAPI SaveA(LPOPENFILENAMEA p) { DialogScope s(Kind::File); return g_saveA(p); }

int CALLBACK BrowseCallback(HWND w, UINT msg, LPARAM data, LPARAM context) {
    auto s = reinterpret_cast<DialogScope*>(context);
    if (msg == BFFM_INITIALIZED) s->tree = w;
    return s->callback ? s->callback(w, msg, data, s->callbackData) : 0;
}
decltype(&SHBrowseForFolderW) g_browseW;
decltype(&SHBrowseForFolderA) g_browseA;
template<class T, class F> PIDLIST_ABSOLUTE Browse(T* p, F original) {
    if (!p) return original(p);
    DialogScope s(Kind::Tree);
    s.root = p->pidlRoot;
    s.flags = p->ulFlags;
    s.callback = p->lpfn;
    s.callbackData = p->lParam;
    T copy = *p; // preserve caller structure, buffer pointers and callback semantics
    copy.lpfn = BrowseCallback;
    copy.lParam = reinterpret_cast<LPARAM>(&s);
    PIDLIST_ABSOLUTE result = original(&copy);
    p->iImage = copy.iImage; // the only scalar output field of BROWSEINFO
    return result;
}
PIDLIST_ABSOLUTE WINAPI BrowseW(LPBROWSEINFOW p) { return Browse(p, g_browseW); }
PIDLIST_ABSOLUTE WINAPI BrowseA(LPBROWSEINFOA p) { return Browse(p, g_browseA); }

BOOL CALLBACK FindShellView(HWND w, LPARAM value) {
    if (ClassIs(w, L"SHELLDLL_DefView")) {
        *reinterpret_cast<bool*>(value) = true;
        return FALSE;
    }
    return TRUE;
}

bool Navigate(HWND foreground) {
    DialogScope* scope = DialogScope::current;
    if (!scope) return false;
    DWORD pid;
    if (GetWindowThreadProcessId(foreground, &pid) != GetCurrentThreadId() ||
        pid != GetCurrentProcessId() || !IsWindowEnabled(foreground)) return false;

    // Only use the innermost scope. A nested confirmation/prompt must not
    // redirect the disabled file dialog behind it.
    if (scope->kind == Kind::Modern) {
        Com<IOleWindow> window;
        HWND hwnd = nullptr;
        if (FAILED(scope->dialog->QueryInterface(IID_PPV_ARGS(&window.p))) ||
            FAILED(window->GetWindow(&hwnd)) || hwnd != foreground) return false;
    } else if (scope->kind == Kind::Tree) {
        if (scope->tree != foreground || (scope->flags &
            (BIF_BROWSEFORCOMPUTER | BIF_BROWSEFORPRINTER))) return false;
    } else {
        if (!g_legacy || !ClassIs(foreground, L"#32770") ||
            (!GetDlgItem(foreground, edt1) && !GetDlgItem(foreground, cmb13))) return false;
        bool hasView = false;
        EnumChildWindows(foreground, FindShellView, reinterpret_cast<LPARAM>(&hasView));
        if (!hasView) return false;
    }

    std::wstring path;
    if (!ReadTarget(path)) return false;
    // Shell parsing supports Unicode and UNC. SFGAO verifies folder semantics,
    // without rejecting valid directories merely because they exceed MAX_PATH.
    Com<IShellItem> item;
    HRESULT hr = SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item.p));
    if (FAILED(hr)) { Wh_Log(L"Target parse failed: 0x%08X", static_cast<UINT>(hr)); return false; }
    SFGAOF attrs = 0;
    if (FAILED(item->GetAttributes(SFGAO_FOLDER | SFGAO_FILESYSTEM, &attrs)) ||
        (attrs & (SFGAO_FOLDER | SFGAO_FILESYSTEM)) != (SFGAO_FOLDER | SFGAO_FILESYSTEM)) return false;
    // Parsing can run Shell extensions and pump messages; recheck focus.
    if (GetForegroundWindow() != foreground || !IsWindowEnabled(foreground)) return false;

    if (scope->kind == Kind::Modern) {
        // Preserve typed save/open name; no synthetic OK/Enter is ever sent.
        PWSTR name = nullptr;
        scope->dialog->GetFileName(&name);
        hr = scope->dialog->SetFolder(item.p);
        if (SUCCEEDED(hr) && name) scope->dialog->SetFileName(name);
        CoTaskMemFree(name);
    } else {
        PIDLIST_ABSOLUTE pidl = nullptr;
        hr = SHGetIDListFromObject(item.p, &pidl);
        if (FAILED(hr)) return false;
        if (scope->kind == Kind::Tree) {
            // Honor a caller-restricted root instead of trying to escape it.
            if (scope->root && !ILIsEmpty(scope->root) &&
                !ILIsEqual(scope->root, pidl) && !ILIsParent(scope->root, pidl, FALSE)) {
                CoTaskMemFree(pidl);
                return false;
            }
            SendMessageW(foreground, BFFM_SETSELECTIONW, FALSE, reinterpret_cast<LPARAM>(pidl));
            hr = S_OK; // This message supplies no reliable navigation result.
        } else {
            // Historical common-dialog protocol. Same process AND same UI
            // thread only; never send it cross-process or to arbitrary dialogs.
            // The returned IShellBrowser is borrowed, so do not Release it.
            auto browser = reinterpret_cast<IShellBrowser*>(
                SendMessageW(foreground, WM_USER + 7, 0, 0));
            hr = browser ? browser->BrowseObject(pidl, SBSP_ABSOLUTE | SBSP_SAMEBROWSER)
                         : E_NOINTERFACE;
        }
        CoTaskMemFree(pidl);
    }
    if (FAILED(hr)) Wh_Log(L"Folder navigation failed: 0x%08X", static_cast<UINT>(hr));
    return SUCCEEDED(hr);
}

thread_local bool g_inFilter = false;
thread_local bool g_consumedG = false;
void FilterMessage(MSG* msg) {
    if (!msg || g_inFilter || g_stopping) return;
    if (msg->message == WM_KEYUP && msg->wParam == 'G' && g_consumedG) {
        g_consumedG = false;
        msg->message = WM_NULL;
        return;
    }
    if (msg->message != WM_KEYDOWN || msg->wParam != 'G') return;
    bool repeat = (msg->lParam & (1L << 30)) != 0;
    if (repeat) {
        if (g_consumedG) msg->message = WM_NULL;
        return;
    }
    g_consumedG = false;
    if (!(GetKeyState(VK_CONTROL) & 0x8000) || (GetKeyState(VK_MENU) & 0x8000) ||
        (GetKeyState(VK_LWIN) & 0x8000) || (GetKeyState(VK_RWIN) & 0x8000) ||
        bool(GetKeyState(VK_SHIFT) & 0x8000) != g_shift.load()) return;
    HWND fg = GetForegroundWindow();
    if (!msg->hwnd || GetAncestor(msg->hwnd, GA_ROOT) != fg) return;
    g_inFilter = true;
    bool ok = Navigate(fg);
    g_inFilter = false;
    if (ok) { g_consumedG = true; msg->message = WM_NULL; }
}

LRESULT CALLBACK KeyboardMessages(int code, WPARAM remove, LPARAM value) {
    LRESULT result = CallNextHookEx(nullptr, code, remove, value);
    if (code == HC_ACTION && remove == PM_REMOVE)
        FilterMessage(reinterpret_cast<MSG*>(value));
    return result;
}

void LoadSettings() {
    g_shift = Wh_GetIntSetting(L"useShift") != 0;
    g_legacy = Wh_GetIntSetting(L"legacyBrowser") != 0;
}
void ReleaseResources() {
    if (g_stop) SetEvent(g_stop);
    // Wh_ModUninit runs after API hooks have been removed, so new modal calls
    // cannot enter this mod. Existing calls and their thread hooks must finish
    // before our code or TLS can be unloaded. Never force-close a user's dialog.
    while (g_activeDialogs.load() != 0) Sleep(20);
    // Do not TerminateThread or unload executable callbacks while COM is active.
    if (g_worker) { WaitForSingleObject(g_worker, INFINITE); CloseHandle(g_worker); g_worker = nullptr; }
    if (g_stop) { CloseHandle(g_stop); g_stop = nullptr; }
    for (auto& module : g_showModules) {
        if (module) { FreeLibrary(module); module = nullptr; }
    }
}
} // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    if (!InitName()) return FALSE;
    WCHAR exe[32768]{};
    GetModuleFileNameW(nullptr, exe, ARRAYSIZE(exe));
    PCWSTR base = wcsrchr(exe, L'\\');
    g_isExplorer = !_wcsicmp(base ? base + 1 : exe, L"explorer.exe");
    if (g_isExplorer) {
        g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!g_stop) return FALSE;
    }
    HANDLE discovery = CreateThread(nullptr, 0, DiscoverShow, nullptr, 0, nullptr);
    if (discovery) { WaitForSingleObject(discovery, INFINITE); CloseHandle(discovery); }
    for (int i = 0; i < 2; ++i) {
        if (i == 1 && g_showAddress[1] == g_showAddress[0]) continue;
        if (g_showAddress[i] && !Wh_SetFunctionHook(g_showAddress[i],
            reinterpret_cast<void*>(i == 0 ? Show0 : Show1),
            reinterpret_cast<void**>(&g_showOriginal[i]))) {
            Wh_Log(L"IFileDialog Show hook unavailable (%d)", i);
        }
    }
    // Each intercepted modal call installs a thread-scoped WH_GETMESSAGE hook.
    // PM_NOREMOVE observations are deliberately never consumed or acted upon.
#define HOOK(api, replacement, original) \
    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(api), \
        reinterpret_cast<void*>(replacement), reinterpret_cast<void**>(&(original)))) \
        Wh_Log(L"Optional API hook unavailable: " L## #api)
    HOOK(GetOpenFileNameW, OpenW, g_openW);
    HOOK(GetOpenFileNameA, OpenA, g_openA);
    HOOK(GetSaveFileNameW, SaveW, g_saveW);
    HOOK(GetSaveFileNameA, SaveA, g_saveA);
    HOOK(SHBrowseForFolderW, BrowseW, g_browseW);
    HOOK(SHBrowseForFolderA, BrowseA, g_browseA);
#undef HOOK
    return TRUE;
}
void Wh_ModAfterInit() {
    if (g_isExplorer) {
        g_worker = CreateThread(nullptr, 0, Tracker, nullptr, 0, nullptr);
        if (!g_worker) Wh_Log(L"Explorer tracker thread could not start");
    }
}
void Wh_ModBeforeUninit() {
    g_stopping = true;
    if (g_stop) SetEvent(g_stop);
}
void Wh_ModUninit() { ReleaseResources(); }
void Wh_ModSettingsChanged() { LoadSettings(); }

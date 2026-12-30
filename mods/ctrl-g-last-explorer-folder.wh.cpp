// ==WindhawkMod==
// @id ctrl-g-last-explorer-folder
// @name Ctrl+G - Last Explorer Folder
// @description Jump from a standard file dialog to the most recently used Explorer folder.
// @version 0.1.1
// @author Shawn
// @github https://github.com/iamnoonethen
// @include *
// @compilerOptions -lole32 -luuid -lshell32 -lcomctl32 -ladvapi32 -luser32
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
pane and can switch folders automatically as a modern dialog opens. Ctrl+G
lets you decide when to jump, including after typing a file name, in supported
classic dialogs, or after closing the last Explorer window.

Open a new file dialog after enabling the mod. A dialog that was already open
may need to be reopened to use the shortcut.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- useShift: false
  $name: Use Ctrl+Shift+G
  $description: Enable if Ctrl+G conflicts with an application's shortcut.
- legacyBrowser: true
  $name: Legacy Open/Save compatibility
  $description: Allow Ctrl+G to change folders in older Open and Save As windows.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_api.h>
#include <commdlg.h>
#include <commctrl.h>
#include <algorithm>
#include <memory>
#include <mutex>
#include <deque>
#include <dlgs.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <exdisp.h>
#include <exdispid.h>
#include <ocidl.h>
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
    DWORD reserved;
    DWORD length;
    WCHAR path[kPathChars];
};
static_assert(sizeof(Shared) == 12 + kPathChars * 2);
std::wstring g_base;
bool EnsureName();
HANDLE g_stop = nullptr, g_worker = nullptr;
HANDLE g_mapping = nullptr, g_lock = nullptr;
Shared* g_shared = nullptr;
HWND g_lastExplorer = nullptr; // only accessed by the tracker's STA
DWORD g_lastExplorerPid = 0;
std::wstring g_lastPath;
std::atomic<bool> g_stopping{false}, g_shift{false}, g_legacy{true};

bool g_isExplorer = false;

bool ClassIs(HWND w, PCWSTR name) {
    WCHAR cls[128]{};
    return GetClassNameW(w, cls, ARRAYSIZE(cls)) && !wcscmp(cls, name);
}
bool ExplorerWindow(HWND w) {
    return w && (ClassIs(w, L"CabinetWClass") || ClassIs(w, L"ExploreWClass"));
}
bool Lock(HANDLE h, DWORD wait = 0) {
    if (!h) return false;
    DWORD r = WaitForSingleObject(h, wait);
    return r == WAIT_OBJECT_0 || r == WAIT_ABANDONED;
}

// Do not share HWNDs, pointers, size_t, or COM objects across x86/x64 processes.
void Publish(const std::wstring& path) {
    if (!g_shared || !Lock(g_lock)) return;
    g_shared->magic = kMagic;
    g_shared->reserved = 0;
    size_t n = path.size() < kPathChars ? path.size() : 0;
    g_shared->length = static_cast<DWORD>(n);
    memcpy(g_shared->path, path.c_str(), n * sizeof(WCHAR));
    g_shared->path[n] = 0;
    ReleaseMutex(g_lock);
}

bool ReadTarget(std::wstring& path) {
    // Open on demand: readers cannot keep an obsolete tracker mapping alive.
    if (!EnsureName()) return false;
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
    if (p && Lock(lock, 30)) {
        if (p->magic == kMagic && p->length > 0 && p->length < kPathChars &&
            p->path[p->length] == 0) {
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
    g_base = std::wstring(L"Local\\Windhawk-CtrlG-v2-") + sid;
    LocalFree(sid);
    return true;
}

bool EnsureName() {
    static const bool initialized = InitName();
    return initialized;
}

// All tracker state below lives on the Explorer worker's STA. WinEvents and
// COM notifications only schedule a sample, never enumerate from a callback.
UINT_PTR g_sampleTimer = 0;
unsigned g_generation = 0;
void RequestSample() {
    if (!g_sampleTimer && !g_stopping)
        g_sampleTimer = SetTimer(nullptr, 0, USER_TIMER_MINIMUM, nullptr);
}
void CALLBACK ExplorerEvent(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG object,
                            LONG child, DWORD, DWORD) {
    if (!hwnd || g_stopping) return;
    if (event == EVENT_SYSTEM_FOREGROUND) {
        if (ExplorerWindow(hwnd) && hwnd != g_lastExplorer) {
            g_lastExplorer = hwnd;
            GetWindowThreadProcessId(hwnd, &g_lastExplorerPid);
            ++g_generation;
            g_lastPath.clear();
            Publish(L"");
        }
        static bool wasExplorer = false;
        bool isExplorer = ExplorerWindow(hwnd);
        if (isExplorer || wasExplorer) RequestSample();
        wasExplorer = isExplorer;
    } else if (g_lastExplorer && object == OBJID_WINDOW && child == CHILDID_SELF &&
               GetAncestor(hwnd, GA_ROOT) == g_lastExplorer &&
               (hwnd == g_lastExplorer || ClassIs(hwnd, L"ShellTabWindowClass") ||
                ClassIs(hwnd, L"SHELLDLL_DefView"))) {
        RequestSample();
    }
}

class NavigationEvents final : public IDispatch {
    std::atomic<ULONG> refs{1};
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (id != IID_IUnknown && id != IID_IDispatch && id != DIID_DWebBrowserEvents2)
            return E_NOINTERFACE;
        *out = static_cast<IDispatch*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG n = --refs;
        if (!n) delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* n) override { *n = 0; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Invoke(DISPID id, REFIID, LCID, WORD, DISPPARAMS*,
                                     VARIANT*, EXCEPINFO*, UINT*) override {
        if (id == DISPID_NAVIGATECOMPLETE2 || id == DISPID_DOCUMENTCOMPLETE) RequestSample();
        return S_OK;
    }
};
struct NavigationSubscription {
    Com<IUnknown> identity;
    Com<IConnectionPoint> point;
    DWORD cookie = 0;
    void Reset() {
        if (point.p && cookie) point->Unadvise(cookie);
        cookie = 0;
        if (point.p) { point.p->Release(); point.p = nullptr; }
        if (identity.p) { identity.p->Release(); identity.p = nullptr; }
    }
    ~NavigationSubscription() { Reset(); }
    void Follow(IWebBrowserApp* app) {
        Com<IUnknown> next;
        if (FAILED(app->QueryInterface(IID_PPV_ARGS(&next.p))) || next.p == identity.p) return;
        Reset();
        Com<IConnectionPointContainer> container;
        if (FAILED(app->QueryInterface(IID_PPV_ARGS(&container.p))) ||
            FAILED(container->FindConnectionPoint(DIID_DWebBrowserEvents2, &point.p))) return;
        auto sink = new NavigationEvents;
        HRESULT hr = point->Advise(sink, &cookie);
        sink->Release();
        if (SUCCEEDED(hr)) { identity.p = next.p; next.p = nullptr; }
        else Reset();
    }
};

// Microsoft Shell COM chain; filesystem paths avoid URL escaping/localization.
// The shell view HWND visibility rejects inactive Windows 11 tabs. Multiple
// visible candidates are ambiguous, so we do not guess based on enumeration.
enum class Sample { Unavailable, Folder, Clear };
Sample FolderFromExplorer(IShellWindows* windows, HWND wanted, std::wstring& path, NavigationSubscription& subscription) {
    long count = 0;
    if (FAILED(windows->get_Count(&count))) return Sample::Unavailable;
    bool resolved = false;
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
        if (++matches > 1) return Sample::Clear;
        subscription.Follow(app.p);
        Com<IFolderView> folderView;
        Com<IPersistFolder2> folder;
        if (FAILED(view->QueryInterface(IID_PPV_ARGS(&folderView.p))) ||
            FAILED(folderView->GetFolder(IID_PPV_ARGS(&folder.p)))) continue;
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (FAILED(folder->GetCurFolder(&pidl))) continue;
        resolved = true;
        PWSTR value = nullptr;
        HRESULT hr = SHGetNameFromIDList(pidl, SIGDN_FILESYSPATH, &value);
        if (SUCCEEDED(hr) && value) path = value;
        CoTaskMemFree(value);
        CoTaskMemFree(pidl);
    }
    return !resolved ? Sample::Unavailable : path.empty() ? Sample::Clear : Sample::Folder;
}

DWORD WINAPI Tracker(void*) {
    if (!EnsureName()) return 0;
    HANDLE leader = CreateMutexW(nullptr, FALSE, (g_base + L"-leader").c_str());
    if (!leader) return 0;
    HANDLE waits[] = {g_stop, leader};
    DWORD acquired = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
    if (acquired != WAIT_OBJECT_0 + 1 && acquired != WAIT_ABANDONED_0 + 1) {
        CloseHandle(leader);
        return 0;
    }
    if (SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) {
        g_lock = CreateMutexW(nullptr, FALSE, (g_base + L"-lock").c_str());
        g_mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE,
                                       0, sizeof(Shared), (g_base + L"-data").c_str());
        if (g_mapping) g_shared = static_cast<Shared*>(MapViewOfFile(
            g_mapping, FILE_MAP_WRITE, 0, 0, sizeof(Shared)));
        Publish(L"");
        const DWORD eventTypes[] = {EVENT_SYSTEM_FOREGROUND, EVENT_OBJECT_SHOW, EVENT_OBJECT_NAMECHANGE};
        HWINEVENTHOOK hooks[ARRAYSIZE(eventTypes)]{};
        for (size_t i = 0; i < ARRAYSIZE(eventTypes); ++i)
            hooks[i] = SetWinEventHook(eventTypes[i], eventTypes[i], nullptr, ExplorerEvent,
                                       0, 0, WINEVENT_OUTOFCONTEXT);
        ExplorerEvent(nullptr, EVENT_SYSTEM_FOREGROUND, GetForegroundWindow(), 0, 0, 0, 0);
        {
            Com<IShellWindows> windows;
            NavigationSubscription subscription;
            while (!g_stopping && MsgWaitForMultipleObjectsEx(1, &g_stop, INFINITE,
                    QS_ALLINPUT, MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0 + 1) {
                MSG msg;
                while (!g_stopping && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                    if (msg.message != WM_TIMER || msg.hwnd || msg.wParam != g_sampleTimer) {
                        TranslateMessage(&msg);
                        DispatchMessageW(&msg);
                        continue;
                    }
                    KillTimer(nullptr, g_sampleTimer);
                    g_sampleTimer = 0;
                    DWORD pid = 0;
                    HWND target = g_lastExplorer;
                    unsigned generation = g_generation;
                    GetWindowThreadProcessId(target, &pid);
                    if (!ExplorerWindow(target) || pid != g_lastExplorerPid) {
                        subscription.Reset();
                        continue; // keep the last resolved folder after the window closes
                    }
                    if (IsIconic(target)) continue;
                    if (!windows.p) CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER,
                                                     IID_PPV_ARGS(&windows.p));
                    if (!windows.p) continue;
                    std::wstring folder;
                    Sample sample = FolderFromExplorer(windows.p, target, folder, subscription);
                    if (generation == g_generation && sample != Sample::Unavailable) {
                        if (sample == Sample::Clear) folder.clear();
                        g_lastPath = folder;
                        Publish(folder);
                    } else if (sample == Sample::Unavailable) {
                        windows.p->Release();
                        windows.p = nullptr;
                    }
                }
            }
        }
        for (auto hook : hooks) if (hook) UnhookWinEvent(hook);
        if (g_sampleTimer) { KillTimer(nullptr, g_sampleTimer); g_sampleTimer = 0; }
        Publish(L"");
        if (g_shared) UnmapViewOfFile(g_shared);
        if (g_mapping) CloseHandle(g_mapping);
        if (g_lock) CloseHandle(g_lock);
        g_shared = nullptr;
        g_mapping = g_lock = nullptr;
        CoUninitialize();
    }
    ReleaseMutex(leader);
    CloseHandle(leader);
    return 0;
}

enum class Kind { Modern, File, Tree };
struct Presentation {
    Kind kind;
    Com<IFileDialog> dialog;
    HWND window = nullptr;
    PIDLIST_ABSOLUTE root = nullptr;
    UINT flags = 0;
    explicit Presentation(Kind k) : kind(k) {}
    ~Presentation() { CoTaskMemFree(root); }
};
using Entry = std::shared_ptr<Presentation>;
struct DialogThread {
    HWND helper = nullptr;
    HHOOK keys = nullptr;
    Entry pending;
    std::vector<Entry> open;
    unsigned depth = 0;
    bool binding = false;
};
thread_local DialogThread* g_thread = nullptr;
std::mutex g_threadsLock;
struct UiRegistration { HWND window; HANDLE thread; };
std::vector<UiRegistration> g_helpers;
constexpr wchar_t kOwnerProp[] = L"Windhawk.CtrlG.LastExplorerFolder.0.1.1";
constexpr UINT kDetach = WM_APP + 0x172;
LRESULT CALLBACK KeyboardMessages(int code, WPARAM remove, LPARAM value);
struct ChildClassSearch { PCWSTR cls; bool found; };
BOOL CALLBACK MatchChildClass(HWND child, LPARAM param) {
    auto& search = *reinterpret_cast<ChildClassSearch*>(param);
    if (!ClassIs(child, search.cls)) return TRUE;
    search.found = true;
    return FALSE;
}
bool ClassBelow(HWND parent, PCWSTR cls) {
    ChildClassSearch search{cls, false};
    EnumChildWindows(parent, MatchChildClass, reinterpret_cast<LPARAM>(&search));
    return search.found;
}
bool OwnedDialog(HWND w) {
    return w && GetWindowThreadProcessId(w, nullptr) == GetCurrentThreadId() &&
           ClassIs(w, L"#32770") && IsWindowEnabled(w);
}
bool ProcedureIn(HWND w, PCWSTR module) {
    HMODULE actual = nullptr;
    auto proc = GetWindowLongPtrW(w, DWLP_DLGPROC);
    return proc && GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<PCWSTR>(proc), &actual) &&
        actual == GetModuleHandleW(module);
}
bool Matches(const Presentation& entry, HWND w) {
    if (!OwnedDialog(w)) return false;
    if (entry.kind == Kind::Modern) {
        Com<IOleWindow> ole;
        HWND actual = nullptr;
        return SUCCEEDED(entry.dialog->QueryInterface(IID_PPV_ARGS(&ole.p))) &&
               SUCCEEDED(ole->GetWindow(&actual)) && actual == w;
    }
    if (entry.kind == Kind::File)
        return ProcedureIn(w, L"comdlg32.dll") &&
               (GetDlgItem(w, edt1) || GetDlgItem(w, cmb13)) && ClassBelow(w, L"SHELLDLL_DefView");
    return ProcedureIn(w, L"shell32.dll") && ClassBelow(w, L"SysTreeView32");
}
void ObserveDialog(DialogThread& state, HWND candidate) {
    if (state.binding) return;
    state.binding = true;
    // Properties are removed by Windows at destruction, even if the HWND value is reused.
    std::vector<Entry> retired;
    for (auto it = state.open.begin(); it != state.open.end();) {
        if (GetPropW((*it)->window, kOwnerProp) != state.helper) {
            retired.push_back(std::move(*it));
            it = state.open.erase(it);
        } else ++it;
    }
    Entry e = state.pending;
    if (e && candidate && !GetPropW(candidate, kOwnerProp) && Matches(*e, candidate) &&
        state.pending == e && !g_stopping && SetPropW(candidate, kOwnerProp, state.helper)) {
        e->window = candidate;
        state.open.push_back(std::move(state.pending));
    }
    retired.clear();
    state.binding = false;
}
LRESULT CALLBACK HelperProc(HWND w, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    auto* state = reinterpret_cast<DialogThread*>(data);
    bool detach = msg == kDetach && g_stopping;
    if (detach && (state->depth || state->binding)) return 1;
    if (detach || msg == WM_NCDESTROY) {
        if (state->keys) UnhookWindowsHookEx(state->keys);
        for (const auto& e : state->open)
            if (GetPropW(e->window, kOwnerProp) == w) RemovePropW(e->window, kOwnerProp);
        g_thread = nullptr;
        RemoveWindowSubclass(w, HelperProc, id);
        delete state; // release COM interfaces on the owning apartment
        // The engine owns the registration until this synchronous window call
        // has returned, or the UI thread has exited.
        if (detach) {
            PostMessageW(w, WM_CLOSE, 0, 0); // handled by the native STATIC procedure
            return 2; // acknowledged after removing the subclass
        }
    }
    return DefSubclassProc(w, msg, wp, lp);
}
DialogThread* GetDialogThread() {
    if (g_stopping) return nullptr;
    if (g_thread) return g_thread;
    auto state = std::make_unique<DialogThread>();
    HWND w = CreateWindowExW(0, L"STATIC", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, nullptr, nullptr);
    if (!w) return nullptr;
    state->helper = w;
    if (!SetWindowSubclass(w, HelperProc, 1, reinterpret_cast<DWORD_PTR>(state.get()))) {
        DestroyWindow(w);
        return nullptr;
    }
    {
        std::lock_guard guard(g_threadsLock);
        if (!g_stopping) {
            HANDLE thread = nullptr;
            if (DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(),
                                &thread, SYNCHRONIZE | THREAD_QUERY_LIMITED_INFORMATION, FALSE, 0)) {
                std::erase_if(g_helpers, [](const UiRegistration& r) {
                    if (WaitForSingleObject(r.thread, 0) != WAIT_OBJECT_0) return false;
                    CloseHandle(r.thread);
                    return true;
                });
                g_helpers.push_back({w, thread});
                g_thread = state.release();
                return g_thread;
            }
        }
    }
    state.release(); // WM_NCDESTROY owns deletion
    DestroyWindow(w);
    return nullptr;
}
void Prepare(Kind kind, IFileDialog* dialog = nullptr, PCIDLIST_ABSOLUTE root = nullptr, UINT flags = 0) {
    auto* state = GetDialogThread();
    if (!state) return;
    ++state->depth;
    ObserveDialog(*state, GetForegroundWindow());
    auto entry = std::make_shared<Presentation>(kind);
    if (dialog) { dialog->AddRef(); entry->dialog.p = dialog; }
    if (root) entry->root = ILCloneFull(root);
    entry->flags = flags;
    if (!root || entry->root) {
        state->pending = std::move(entry);
        if (!state->keys) state->keys = SetWindowsHookExW(WH_GETMESSAGE, KeyboardMessages,
                                                          nullptr, GetCurrentThreadId());
    } else state->pending.reset();
    --state->depth;
}
// The compiler enforces that these detours leave no return address in the mod
// while Windows runs a modal dialog. Setup data is owned by the UI thread.
using ShowFn = HRESULT (STDMETHODCALLTYPE*)(IFileDialog*, HWND);
ShowFn g_showOriginal[2]{};
void* g_showAddress[2]{};
template<int slot> HRESULT STDMETHODCALLTYPE Show(IFileDialog* self, HWND owner) {
    Prepare(Kind::Modern, self);
    [[clang::musttail]] return g_showOriginal[slot](self, owner);
}

bool Navigate(HWND foreground) {
    auto* state = g_thread;
    if (!state || !OwnedDialog(foreground)) return false;
    auto it = std::find_if(state->open.begin(), state->open.end(),
                           [foreground](const Entry& e) { return e->window == foreground; });
    if (it == state->open.end()) return false;
    Entry scope = *it; // Shell calls may pump a nested dialog.
    if (!Matches(*scope, foreground) ||
        (scope->kind == Kind::File && !g_legacy) ||
        (scope->kind == Kind::Tree && (scope->flags & (BIF_BROWSEFORCOMPUTER | BIF_BROWSEFORPRINTER))))
        return false;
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
    auto* state = g_thread;
    if (!state) return CallNextHookEx(nullptr, code, remove, value);
    ++state->depth;
    LRESULT result = CallNextHookEx(nullptr, code, remove, value);
    if (code == HC_ACTION && remove == PM_REMOVE && !g_stopping) {
        MSG* msg = reinterpret_cast<MSG*>(value);
        ObserveDialog(*state, state->pending ? GetForegroundWindow() : nullptr);
        if (!state->open.empty()) FilterMessage(msg);
        if (!state->pending && state->open.empty() && state->keys) {
            UnhookWindowsHookEx(state->keys);
            state->keys = nullptr;
        }
    }
    --state->depth;
    return result;
}
void LoadSettings() {
    g_shift = Wh_GetIntSetting(L"useShift") != 0;
    g_legacy = Wh_GetIntSetting(L"legacyBrowser") != 0;
}
std::recursive_mutex g_installLock;
thread_local bool g_registering = false;
HMODULE g_dialogModule = nullptr;
std::atomic<bool> g_dialogExports{false};
decltype(&CoCreateInstance) g_create = nullptr;
decltype(&CoCreateInstanceEx) g_createEx = nullptr;
decltype(&LoadLibraryExW) g_load = nullptr;
decltype(&GetOpenFileNameW) g_openW = nullptr;
decltype(&GetOpenFileNameA) g_openA = nullptr;
decltype(&GetSaveFileNameW) g_saveW = nullptr;
decltype(&GetSaveFileNameA) g_saveA = nullptr;
decltype(&SHBrowseForFolderW) g_treeW = nullptr;
decltype(&SHBrowseForFolderA) g_treeA = nullptr;

template<class F> bool HookExport(HMODULE module, const char* name, F hook, F* original) {
    auto address = module ? GetProcAddress(module, name) : nullptr;
    return address && Wh_SetFunctionHook(reinterpret_cast<void*>(address),
                  reinterpret_cast<void*>(hook), reinterpret_cast<void**>(original));
}
void CaptureShow(IUnknown* object) {
    if (g_stopping || g_registering || !object) return;
    Com<IFileDialog> dialog;
    if (FAILED(object->QueryInterface(IID_PPV_ARGS(&dialog.p)))) return;
    auto address = (*reinterpret_cast<void***>(dialog.p))[3]; // IModalWindow::Show
    HMODULE owner = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                           reinterpret_cast<PCWSTR>(address), &owner)) return;
    // An MTA proxy or a third-party wrapper can use a shared COM thunk.
    if (owner == GetModuleHandleW(L"comdlg32.dll")) {
        std::lock_guard guard(g_installLock);
        if (!g_stopping && address != g_showAddress[0] && address != g_showAddress[1]) {
            int slot = g_showAddress[0] ? 1 : 0;
            if (!g_showAddress[slot]) {
                g_registering = true;
                ShowFn hook = slot ? Show<1> : Show<0>;
                if (Wh_SetFunctionHook(address, reinterpret_cast<void*>(hook),
                                       reinterpret_cast<void**>(&g_showOriginal[slot]))) {
                    g_showAddress[slot] = address;
                    if (!g_dialogModule) { g_dialogModule = owner; owner = nullptr; }
                    Wh_ApplyHookOperations();
                }
                g_registering = false;
            }
        }
    }
    if (owner) FreeLibrary(owner);
}
bool FilePicker(REFCLSID cls) { return cls == CLSID_FileOpenDialog || cls == CLSID_FileSaveDialog; }
HRESULT WINAPI Create(REFCLSID cls, IUnknown* outer, DWORD ctx, REFIID iid, void** out) {
    HRESULT hr = g_create(cls, outer, ctx, iid, out);
    if (SUCCEEDED(hr) && out && FilePicker(cls)) CaptureShow(static_cast<IUnknown*>(*out));
    return hr;
}
HRESULT WINAPI CreateEx(REFCLSID cls, IUnknown* outer, DWORD ctx, COSERVERINFO* server,
                        DWORD count, MULTI_QI* results) {
    HRESULT hr = g_createEx(cls, outer, ctx, server, count, results);
    if (SUCCEEDED(hr) && results && FilePicker(cls))
        for (DWORD i = 0; i < count; ++i)
            if (SUCCEEDED(results[i].hr) && results[i].pItf) { CaptureShow(results[i].pItf); break; }
    return hr;
}
std::atomic<bool> g_knownOpen{false}, g_knownSave{false};
void PrepareFile(bool save) {
    // Some common-dialog API implementations create their modern dialog
    // internally. Discover that implementation only on a real Open/Save call.
    auto& known = save ? g_knownSave : g_knownOpen;
    if (!g_stopping && !known) {
        HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        if (SUCCEEDED(init)) {
            {
                Com<IFileDialog> dialog;
                if (SUCCEEDED(CoCreateInstance(save ? CLSID_FileSaveDialog : CLSID_FileOpenDialog,
                        nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog.p)))) {
                    CaptureShow(dialog.p);
                    auto address = (*reinterpret_cast<void***>(dialog.p))[3];
                    std::lock_guard guard(g_installLock);
                    known = address == g_showAddress[0] || address == g_showAddress[1];
                }
            }
            CoUninitialize();
        }
    }
    Prepare(Kind::File);
}
template<auto& original, bool save, class T> BOOL WINAPI FileDialog(T* info) {
    PrepareFile(save);
    [[clang::musttail]] return original(info);
}
template<auto& original, class T> PIDLIST_ABSOLUTE WINAPI TreeDialog(T* info) {
    if (info) Prepare(Kind::Tree, nullptr, info->pidlRoot, info->ulFlags);
    [[clang::musttail]] return original(info);
}
void InstallFileExports(bool apply) {
    if (g_dialogExports || g_stopping || g_registering || !GetModuleHandleW(L"comdlg32.dll")) return;
    std::lock_guard guard(g_installLock);
    if (g_dialogExports || g_stopping) return;
    if (!g_dialogModule && !GetModuleHandleExW(0, L"comdlg32.dll", &g_dialogModule)) return;
    g_registering = true;
    HookExport(g_dialogModule, "GetOpenFileNameW", &FileDialog<g_openW, false, OPENFILENAMEW>, &g_openW);
    HookExport(g_dialogModule, "GetOpenFileNameA", &FileDialog<g_openA, false, OPENFILENAMEA>, &g_openA);
    HookExport(g_dialogModule, "GetSaveFileNameW", &FileDialog<g_saveW, true, OPENFILENAMEW>, &g_saveW);
    HookExport(g_dialogModule, "GetSaveFileNameA", &FileDialog<g_saveA, true, OPENFILENAMEA>, &g_saveA);
    if (apply) Wh_ApplyHookOperations();
    g_dialogExports = true;
    g_registering = false;
}
HMODULE WINAPI Loaded(PCWSTR name, HANDLE file, DWORD flags) {
    HMODULE h = g_load(name, file, flags);
    if (h && !(flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
                       LOAD_LIBRARY_AS_IMAGE_RESOURCE | DONT_RESOLVE_DLL_REFERENCES)))
        InstallFileExports(true);
    return h;
}
} // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    g_isExplorer = GetModuleHandleW(nullptr) == GetModuleHandleW(L"explorer.exe");
    if (g_isExplorer && !(g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr))) return FALSE;
    HMODULE com = GetModuleHandleW(L"combase.dll");
    HookExport(com, "CoCreateInstance", Create, &g_create);
    HookExport(com, "CoCreateInstanceEx", CreateEx, &g_createEx);
    HMODULE shell = GetModuleHandleW(L"shell32.dll");
    HookExport(shell, "SHBrowseForFolderW", &TreeDialog<g_treeW, BROWSEINFOW>, &g_treeW);
    HookExport(shell, "SHBrowseForFolderA", &TreeDialog<g_treeA, BROWSEINFOA>, &g_treeA);
    HookExport(GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW", Loaded, &g_load);
    InstallFileExports(false);
    return TRUE;
}
void Wh_ModAfterInit() {
    if (g_isExplorer) g_worker = CreateThread(nullptr, 0, Tracker, nullptr, 0, nullptr);
}
void Wh_ModBeforeUninit() {
    {
        std::lock_guard guard(g_installLock);
        g_stopping = true;
    }
    if (g_stop) SetEvent(g_stop);
}
void Wh_ModUninit() {
    // A modal dialog pumps sent messages. Detach on its UI thread, so no
    // keyboard callback or apartment-bound COM reference is left behind.
    std::vector<UiRegistration> registrations;
    {
        std::lock_guard guard(g_threadsLock);
        registrations.swap(g_helpers);
    }
    for (const auto& r : registrations) {
        while (WaitForSingleObject(r.thread, 0) != WAIT_OBJECT_0) {
            if (GetWindowThreadProcessId(r.window, nullptr) != GetThreadId(r.thread)) {
                // A thread being torn down can already have lost its HWND
                // while its final window procedure is still returning.
                WaitForSingleObject(r.thread, INFINITE);
                break;
            }
            LRESULT result = SendMessageW(r.window, kDetach, 0, 0);
            if (result == 2) break; // synchronous call has left mod code
            if (!result) { WaitForSingleObject(r.thread, INFINITE); break; }
            Sleep(1);
        }
        CloseHandle(r.thread);
    }
    if (g_worker) { WaitForSingleObject(g_worker, INFINITE); CloseHandle(g_worker); }
    if (g_stop) CloseHandle(g_stop);
    if (g_dialogModule) FreeLibrary(g_dialogModule);
}
void Wh_ModSettingsChanged() { LoadSettings(); }

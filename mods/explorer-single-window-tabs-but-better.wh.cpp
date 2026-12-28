// ==WindhawkMod==
// @id              explorer-single-window-tabs-but-better
// @name            Explorer Single Window Tabs But Better
// @description     Opens File Explorer folders as tabs in one window, handles Win+E directly, reuses matching tabs, and keeps file selection
// @version         1.0.0
// @author          loerei
// @github          https://github.com/loerei
// @homepage        https://github.com/loerei/windhawk-mods
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lshell32 -luuid -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Single Window Tabs But Better

Keeps File Explorer in a single window on Windows 11 22H2 or later.

- **Win+E:** intercepts the hotkey directly via `WH_KEYBOARD_LL` inside the shell
  process and posts `CMD_NEW_TAB` to the existing window (no throwaway window).
- **External folder requests:** redirects new folder windows into tabs in the
  existing window and skips redundant navigation for Home.
- **Tab reuse and activation:** switches to an existing matching tab instead of
  staying on Home when reopening a folder (including from Run dialog).
- **File selection:** preserves selection for "Show in folder" / file reveal
  requests when redirecting or reusing a tab.

## Modifiers

- Hold **Shift** to force a separate window.
- Hold **Ctrl** to skip tab reuse and open a duplicate tab in the same window.

## Known Limitations

- Control Panel and special `shell:::` locations always open in their own windows.
- Direct tab activation uses internal `ExplorerFrame.dll` x64 symbols. If a
  Windows update changes them, tab switching disables itself safely while window
  redirection and `Win+E` continue working.
- `CSDWindows::FindWindowSW` does not distinguish folder-open callers from
  read-only queries, so a matching lookup can switch the active tab.

## Credits

- Based on **Explorer Single Window Tabs** by [ALMAS CP](https://github.com/almas-cp/windhawk-mods).
- Direct tab activation and selection snapshot logic adapted from
  **Explorer Tab Router** contributors (with routing refinements originally
  adapted from Explorer Smart Tabs 2.0.4 by AFuatK).
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>
#include <shlobj.h>
#include <exdisp.h>
#include <shlwapi.h>
#include <string>
#include <cstdint>
#include <atomic>
#include <array>
#include <vector>
#include <memory>
#include <optional>
#include <algorithm>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

// ---------------------------------------------------------------------------
// Constants
// ---------------------------------------------------------------------------
#define WC_CABINET      L"CabinetWClass"
#define WC_SHELLTAB     L"ShellTabWindowClass"
#define CMD_NEW_TAB     0xA21B  // Internal Explorer "new tab" command
#define MASK_VK         0xE8    // Unassigned VK to prevent Start Menu on Win release
#define MASK_EXTRA_INFO 0x57485431UL

// CLSIDs for special windows
static const WCHAR kControlPanelCLSID[] =
    L"::{26EE0668-A00A-44D7-9371-BEB064C98683}";
static const WCHAR kHomeCLSID[] =
    L"::{F874310E-B6B7-47DC-BC84-B9E6B38F5903}";

static PVOID g_lastPrimaryWindow = nullptr;
static thread_local bool g_creatingExplorerWindow = false;

static HHOOK  g_kbHook = nullptr;
static HANDLE g_hookThread = nullptr;
static DWORD  g_hookThreadId = 0;
static bool   g_swallowEKeyUp = false;
static volatile LONG g_redirectSeq = 0;

static LARGE_INTEGER GetQpcFreq() {
    static LARGE_INTEGER freq = []() {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    return freq;
}

static uint64_t NowQpc() {
    LARGE_INTEGER v;
    QueryPerformanceCounter(&v);
    return static_cast<uint64_t>(v.QuadPart);
}

static double QpcDeltaMs(uint64_t start, uint64_t end) {
    return static_cast<double>(end - start) * 1000.0 /
           static_cast<double>(GetQpcFreq().QuadPart);
}

static std::atomic<bool> g_unloading{false};
static std::atomic<LONG> g_activeWorkers{0};
static SRWLOCK g_tabCreateLock = SRWLOCK_INIT;

struct CoTaskMemDeleter {
    void operator()(void* p) const noexcept { CoTaskMemFree(p); }
};
using OwnedPidl = std::unique_ptr<ITEMIDLIST_ABSOLUTE, CoTaskMemDeleter>;
using OwnedChildPidl = std::unique_ptr<ITEMID_CHILD, CoTaskMemDeleter>;

struct WorkerGuard {
    std::atomic<LONG>& count;
    bool active = true;
    explicit WorkerGuard(std::atomic<LONG>& c) noexcept : count(c) {}
    void Dismiss() noexcept { active = false; }
    ~WorkerGuard() {
        if (active)
            count.fetch_sub(1, std::memory_order_seq_cst);
    }
    WorkerGuard(const WorkerGuard&) = delete;
    WorkerGuard& operator=(const WorkerGuard&) = delete;
};

struct SrwLockGuard {
    SRWLOCK* lock;
    bool locked = false;
    explicit SrwLockGuard(SRWLOCK* l) noexcept : lock(l) {
        AcquireSRWLockExclusive(lock);
        locked = true;
    }
    void Unlock() noexcept {
        if (locked) {
            ReleaseSRWLockExclusive(lock);
            locked = false;
        }
    }
    ~SrwLockGuard() { Unlock(); }
    SrwLockGuard(const SrwLockGuard&) = delete;
    SrwLockGuard& operator=(const SrwLockGuard&) = delete;
};

static bool IsHomePath(const std::wstring& path) {
    return _wcsicmp(path.c_str(), kHomeCLSID) == 0;
}

static bool HasWindowClass(HWND hwnd, LPCWSTR className) {
    WCHAR buf[64] = {};
    return GetClassNameW(hwnd, buf, ARRAYSIZE(buf)) > 0 &&
           wcscmp(buf, className) == 0;
}

static bool IsClsidPath(const std::wstring& path) {
    return path.size() >= 3 && path[0] == L':' &&
           path[1] == L':' && path[2] == L'{';
}

static std::wstring NormalizeFolderPath(const std::wstring& path) {
    if (path.empty() || IsClsidPath(path))
        return path;
    std::wstring result = path;
    while (result.size() > 3 && result.back() == L'\\') {
        result.pop_back();
    }
    return result;
}

static bool SameFolder(IShellView* view, PCIDLIST_ABSOLUTE expected) {
    if (!view || !expected)
        return false;
    ComPtr<IFolderView> fv;
    if (FAILED(view->QueryInterface(IID_PPV_ARGS(&fv))) || !fv)
        return false;
    ComPtr<IPersistFolder2> pf;
    if (FAILED(fv->GetFolder(IID_PPV_ARGS(&pf))) || !pf)
        return false;
    PIDLIST_ABSOLUTE raw = nullptr;
    if (FAILED(pf->GetCurFolder(&raw)) || !raw)
        return false;
    OwnedPidl current(raw);
    return ILIsEqual(current.get(), expected) != FALSE;
}

static void FocusExplorerFrame(HWND frame, bool allowForeground = false) {
    if (!frame || !IsWindow(frame))
        return;
    if (IsIconic(frame))
        ShowWindowAsync(frame, SW_RESTORE);
    if (allowForeground) {
        DWORD pid = 0;
        GetWindowThreadProcessId(frame, &pid);
        if (pid)
            AllowSetForegroundWindow(pid);
    }
    if (GetForegroundWindow() != frame)
        SetForegroundWindow(frame);
}

static bool ActivateShellTab(HWND tab);

// Forward declaration (needed by RedirectThread before ShowWindow hook)
using ShowWindow_t = decltype(&ShowWindow);
static ShowWindow_t ShowWindow_Original;

struct RedirectInfo {
    HWND newWindow;
    HWND primaryWindow;
    uint64_t seq;
    uint64_t tHookEnter;
    double findExistingMs;
    double createWndMs;
    bool ctrlHeld;
};

struct SelectionSnapshot {
    OwnedPidl parent;
    // Child-relative PIDLs yielded by IEnumIDList::Next (freed via CoTaskMemFree)
    std::vector<OwnedChildPidl> children;
};

// ---------------------------------------------------------------------------
// Check whether a path is a normal folder that can be opened as a tab.
// Returns false for Control Panel and other special shell locations.
// ---------------------------------------------------------------------------
static bool IsRedirectablePath(const std::wstring& path) {
    if (path.find(kControlPanelCLSID) != std::wstring::npos)
        return false;

    if (path.compare(0, 9, L"shell:::{" ) == 0)
        return false;

    return true;
}

// ---------------------------------------------------------------------------
// Restore a window that was hidden for redirect but needs to be shown
// (e.g. Control Panel, or abort cases).
// ---------------------------------------------------------------------------
static void AbortRedirect(HWND hwnd) {
    InterlockedCompareExchangePointer(&g_lastPrimaryWindow, nullptr, hwnd);

    if (!IsWindow(hwnd))
        return;

    // Remove transparency and restore the window
    LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_LAYERED) {
        SetWindowLongW(hwnd, GWL_EXSTYLE, exStyle & ~WS_EX_LAYERED);
    }
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                 SWP_NOACTIVATE | SWP_FRAMECHANGED);
    ShowWindow_Original(hwnd, SW_SHOW);
}

// ---------------------------------------------------------------------------
// Pure-Win32 lookup for an existing tabbed File Explorer window.
// Zero COM / zero UI-thread blocking. Walks Z-order so topmost/MRU wins.
// ---------------------------------------------------------------------------
struct EnumExplorerCtx {
    HWND exclude;
    HWND result;
};

static bool IsHiddenRedirectWindow(HWND hwnd) {
    LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_LAYERED) {
        BYTE alpha = 255;
        DWORD flags = 0;
        if (GetLayeredWindowAttributes(hwnd, nullptr, &alpha, &flags) &&
            (flags & LWA_ALPHA) && alpha == 0) {
            return true;
        }
    }
    return false;
}

static BOOL CALLBACK EnumExplorerProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<EnumExplorerCtx*>(lParam);
    if (hwnd == ctx->exclude || !IsWindowVisible(hwnd))
        return TRUE;

    // Skip hidden/transparent redirect windows created by our hook
    if (IsHiddenRedirectWindow(hwnd))
        return TRUE;

    WCHAR className[64];
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className)) ||
        wcscmp(className, WC_CABINET) != 0) {
        return TRUE;
    }

    // Must have a ShellTabWindowClass child (filters out empty/initializing frames)
    HWND shellTab = FindWindowExW(hwnd, nullptr, WC_SHELLTAB, nullptr);
    if (!shellTab)
        return TRUE;

    // Read kernel-cached title without sending synchronous WM_GETTEXT
    // (GetWindowTextW across threads blocks when Explorer UI thread is busy).
    WCHAR title[128] = {};
    if (InternalGetWindowText(hwnd, title, ARRAYSIZE(title)) > 0) {
        if (wcscmp(title, L"Control Panel") == 0 ||
            wcscmp(title, L"All Control Panel Items") == 0) {
            return TRUE;
        }
    }

    ctx->result = hwnd;
    return FALSE;
}

static HWND FindExistingExplorer(HWND exclude) {
    EnumExplorerCtx ctx{exclude, nullptr};
    EnumWindows(EnumExplorerProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.result;
}

// ---------------------------------------------------------------------------
// Consolidated IShellWindows seam (STA-local ComPtr<IShellWindows>)
// ---------------------------------------------------------------------------
namespace ShellWindowsApi {

static bool IsDisconnectError(HRESULT hr) {
    return hr == RPC_E_DISCONNECTED || hr == RPC_E_SERVER_DIED;
}

static ComPtr<IShellWindows> Connect() {
    ComPtr<IShellWindows> sw;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&sw)))) {
        return nullptr;
    }
    return sw;
}

static bool EnsureConnected(ComPtr<IShellWindows>& sw) {
    if (!sw)
        sw = Connect();
    return sw != nullptr;
}

static HRESULT GetCountWithRetry(ComPtr<IShellWindows>& sw, long* outCount) {
    if (!outCount)
        return E_POINTER;
    *outCount = 0;
    if (!EnsureConnected(sw))
        return E_FAIL;
    HRESULT hr = sw->get_Count(outCount);
    if (IsDisconnectError(hr)) {
        sw = Connect();
        if (!sw)
            return hr;
        hr = sw->get_Count(outCount);
    }
    return hr;
}

static HRESULT GetItemWithRetry(ComPtr<IShellWindows>& sw, long index,
                                ComPtr<IDispatch>& outDisp) {
    outDisp.Reset();
    if (!EnsureConnected(sw))
        return E_FAIL;
    VARIANT idx;
    VariantInit(&idx);
    idx.vt = VT_I4;
    idx.lVal = index;
    HRESULT hr = sw->Item(idx, outDisp.GetAddressOf());
    if (IsDisconnectError(hr)) {
        sw = Connect();
        if (!sw)
            return hr;
        outDisp.Reset();
        hr = sw->Item(idx, outDisp.GetAddressOf());
    }
    return hr;
}

static bool ReadTabLocation(IDispatch* disp,
                            std::wstring* outPath,
                            HWND* outFrameHwnd,
                            HWND* outTabHwnd,
                            OwnedPidl* outPidl = nullptr,
                            ComPtr<IShellView>* outView = nullptr) {
    if (outPath)
        outPath->clear();
    if (outFrameHwnd)
        *outFrameHwnd = nullptr;
    if (outTabHwnd)
        *outTabHwnd = nullptr;
    if (outPidl)
        outPidl->reset();
    if (outView)
        outView->Reset();

    if (!disp)
        return false;

    ComPtr<IWebBrowser2> browser;
    if (FAILED(disp->QueryInterface(IID_PPV_ARGS(&browser))) || !browser)
        return false;

    if (outFrameHwnd) {
        SHANDLE_PTR hwndPtr = 0;
        if (SUCCEEDED(browser->get_HWND(&hwndPtr))) {
            *outFrameHwnd =
                reinterpret_cast<HWND>(static_cast<ULONG_PTR>(hwndPtr));
        }
    }

    if (outPath) {
        BSTR url = nullptr;
        if (SUCCEEDED(browser->get_LocationURL(&url)) && url) {
            if (wcslen(url) > 0) {
                WCHAR filePath[MAX_PATH * 2];
                DWORD len = MAX_PATH * 2;
                if (SUCCEEDED(PathCreateFromUrlW(url, filePath, &len, 0)))
                    *outPath = filePath;
                else
                    *outPath = url;
            }
            SysFreeString(url);
        }
    }

    const bool needView =
        (outView != nullptr) || (outPidl != nullptr) ||
        (outPath != nullptr && outPath->empty());
    const bool needBrowserService = (outTabHwnd != nullptr) || needView;

    if (needBrowserService) {
        ComPtr<IServiceProvider> sp;
        if (SUCCEEDED(disp->QueryInterface(IID_PPV_ARGS(&sp))) && sp) {
            ComPtr<IShellBrowser> sb;
            if (SUCCEEDED(sp->QueryService(SID_STopLevelBrowser,
                                           IID_PPV_ARGS(&sb))) &&
                sb) {
                if (outTabHwnd) {
                    HWND tabHwnd = nullptr;
                    if (SUCCEEDED(sb->GetWindow(&tabHwnd)) && tabHwnd &&
                        HasWindowClass(tabHwnd, WC_SHELLTAB)) {
                        *outTabHwnd = tabHwnd;
                    }
                }

                if (needView) {
                    ComPtr<IShellView> sv;
                    if (SUCCEEDED(sb->QueryActiveShellView(&sv)) && sv) {
                        if (outPidl != nullptr ||
                            (outPath != nullptr && outPath->empty())) {
                            ComPtr<IFolderView> fv;
                            if (SUCCEEDED(sv->QueryInterface(
                                    IID_PPV_ARGS(&fv))) &&
                                fv) {
                                ComPtr<IPersistFolder2> pf;
                                if (SUCCEEDED(
                                        fv->GetFolder(IID_PPV_ARGS(&pf))) &&
                                    pf) {
                                    PIDLIST_ABSOLUTE raw = nullptr;
                                    if (SUCCEEDED(pf->GetCurFolder(&raw)) &&
                                        raw) {
                                        OwnedPidl pidl(raw);
                                        if (outPath && outPath->empty()) {
                                            PWSTR name = nullptr;
                                            if (SUCCEEDED(SHGetNameFromIDList(
                                                    pidl.get(),
                                                    SIGDN_DESKTOPABSOLUTEPARSING,
                                                    &name)) &&
                                                name) {
                                                *outPath = name;
                                                CoTaskMemFree(name);
                                            }
                                        }
                                        if (outPidl) {
                                            *outPidl = std::move(pidl);
                                        }
                                    }
                                }
                            }
                        }
                        if (outView) {
                            *outView = std::move(sv);
                        }
                    }
                }
            }
        }
    }

    return true;
}

static std::wstring FindWindowPath(ComPtr<IShellWindows>& sw,
                                   HWND targetHwnd,
                                   OwnedPidl* outPidl = nullptr) {
    if (outPidl)
        outPidl->reset();
    std::wstring result;
    if (!targetHwnd)
        return result;

    long count = 0;
    if (FAILED(GetCountWithRetry(sw, &count)))
        return result;

    for (long i = 0; i < count; i++) {
        ComPtr<IDispatch> disp;
        if (FAILED(GetItemWithRetry(sw, i, disp)) || !disp)
            continue;

        std::wstring path;
        HWND frameHwnd = nullptr;
        OwnedPidl pidl;
        if (ReadTabLocation(disp.Get(), &path, &frameHwnd, nullptr,
                            outPidl ? &pidl : nullptr) &&
            frameHwnd == targetHwnd) {
            result = std::move(path);
            if (outPidl)
                *outPidl = std::move(pidl);
            break;
        }
    }
    return result;
}

static HWND FindTabByPath(ComPtr<IShellWindows>& sw,
                          const std::wstring& path,
                          PCIDLIST_ABSOLUTE targetPidl,
                          HWND excludeFrame) {
    const std::wstring targetNorm = NormalizeFolderPath(path);
    long count = 0;
    if (FAILED(GetCountWithRetry(sw, &count)))
        return nullptr;

    for (long i = 0; i < count; i++) {
        ComPtr<IDispatch> disp;
        if (FAILED(GetItemWithRetry(sw, i, disp)) || !disp)
            continue;

        std::wstring tabPath;
        HWND frameHwnd = nullptr;
        HWND tabHwnd = nullptr;
        OwnedPidl tabPidl;
        if (!ReadTabLocation(disp.Get(), &tabPath, &frameHwnd, &tabHwnd,
                             targetPidl ? &tabPidl : nullptr)) {
            continue;
        }
        if (!frameHwnd || frameHwnd == excludeFrame || !tabHwnd)
            continue;
        if (!IsWindowVisible(frameHwnd) || IsHiddenRedirectWindow(frameHwnd))
            continue;

        bool match = false;
        if (targetPidl && tabPidl) {
            match = ILIsEqual(tabPidl.get(), targetPidl) != FALSE;
        } else if (!targetNorm.empty() && !tabPath.empty()) {
            const std::wstring tabNorm = NormalizeFolderPath(tabPath);
            match = _wcsicmp(tabNorm.c_str(), targetNorm.c_str()) == 0;
        }
        if (match)
            return tabHwnd;
    }
    return nullptr;
}

static std::vector<HWND> SnapshotWindowTabs(HWND primaryHwnd) {
    std::vector<HWND> tabs;
    if (!primaryHwnd)
        return tabs;
    for (HWND tab = nullptr;
         (tab = FindWindowExW(primaryHwnd, tab, WC_SHELLTAB, nullptr)) !=
         nullptr;) {
        tabs.push_back(tab);
    }
    return tabs;
}

static bool FindTabViewByHwnd(ComPtr<IShellWindows>& sw,
                              HWND targetTab,
                              ComPtr<IShellView>& outView) {
    outView.Reset();
    if (!targetTab || !IsWindow(targetTab) ||
        !HasWindowClass(targetTab, WC_SHELLTAB)) {
        return false;
    }

    long count = 0;
    if (FAILED(GetCountWithRetry(sw, &count)))
        return false;

    for (long i = 0; i < count; i++) {
        ComPtr<IDispatch> disp;
        if (FAILED(GetItemWithRetry(sw, i, disp)) || !disp)
            continue;

        HWND tabHwnd = nullptr;
        ComPtr<IShellView> view;
        if (ReadTabLocation(disp.Get(), nullptr, nullptr, &tabHwnd, nullptr,
                            &view) &&
            tabHwnd == targetTab && view) {
            outView = std::move(view);
            return true;
        }
    }
    return false;
}

static bool NavigateNewTab(ComPtr<IShellWindows>& sw,
                           HWND primaryHwnd,
                           const std::wstring& path,
                           const std::vector<HWND>& existingTabs,
                           HWND* outTabHwnd = nullptr) {
    if (outTabHwnd)
        *outTabHwnd = nullptr;

    long count = 0;
    if (FAILED(GetCountWithRetry(sw, &count)))
        return false;

    for (long i = count - 1; i >= 0; i--) {
        ComPtr<IDispatch> disp;
        if (FAILED(GetItemWithRetry(sw, i, disp)) || !disp)
            continue;

        HWND frameHwnd = nullptr;
        HWND tabHwnd = nullptr;
        if (!ReadTabLocation(disp.Get(), nullptr, &frameHwnd, &tabHwnd))
            continue;
        if (frameHwnd != primaryHwnd || !tabHwnd)
            continue;

        if (std::find(existingTabs.begin(), existingTabs.end(), tabHwnd) !=
            existingTabs.end()) {
            continue;
        }

        ComPtr<IWebBrowser2> browser;
        if (FAILED(disp->QueryInterface(IID_PPV_ARGS(&browser))) || !browser)
            continue;

        VARIANT target;
        VariantInit(&target);
        VARIANT empty;
        VariantInit(&empty);
        HRESULT hr = E_FAIL;

        // CLSID paths (e.g. `::{...}`) need PIDL-based navigation
        // because Navigate2 with a BSTR doesn't handle them.
        if (IsClsidPath(path)) {
            PIDLIST_ABSOLUTE rawPidl = nullptr;
            if (SUCCEEDED(SHParseDisplayName(path.c_str(), nullptr, &rawPidl,
                                             0, nullptr)) &&
                rawPidl) {
                OwnedPidl pidl(rawPidl);
                UINT pidlSize = ILGetSize(pidl.get());
                SAFEARRAY* sa = SafeArrayCreateVector(VT_UI1, 0, pidlSize);
                if (sa) {
                    void* data = nullptr;
                    SafeArrayAccessData(sa, &data);
                    memcpy(data, pidl.get(), pidlSize);
                    SafeArrayUnaccessData(sa);

                    target.vt = VT_ARRAY | VT_UI1;
                    target.parray = sa;
                    hr = browser->Navigate2(&target, &empty, &empty, &empty,
                                            &empty);
                    SafeArrayDestroy(sa);
                }
            }
        } else {
            // Regular filesystem path — BSTR works fine
            target.vt = VT_BSTR;
            target.bstrVal = SysAllocString(path.c_str());
            hr = browser->Navigate2(&target, &empty, &empty, &empty, &empty);
            SysFreeString(target.bstrVal);
        }

        Wh_Log(L"Navigate2 [%d] hr=0x%08X", static_cast<int>(i), hr);
        if (SUCCEEDED(hr)) {
            if (outTabHwnd)
                *outTabHwnd = tabHwnd;
            return true;
        }
        return false;
    }
    return false;
}

}  // namespace ShellWindowsApi

// ---------------------------------------------------------------------------
// Selection preservation helpers (adapted from Explorer Tab Router)
// ---------------------------------------------------------------------------
static std::optional<SelectionSnapshot>
CaptureSelection(ComPtr<IShellWindows>& sw,
                 HWND targetFrame,
                 PCIDLIST_ABSOLUTE expectedPidl) {
    if (!targetFrame)
        return std::nullopt;

    long count = 0;
    if (FAILED(ShellWindowsApi::GetCountWithRetry(sw, &count)))
        return std::nullopt;

    for (long i = 0; i < count; i++) {
        ComPtr<IDispatch> disp;
        if (FAILED(ShellWindowsApi::GetItemWithRetry(sw, i, disp)) || !disp)
            continue;

        HWND frameHwnd = nullptr;
        OwnedPidl actualPidl;
        ComPtr<IShellView> view;
        if (!ShellWindowsApi::ReadTabLocation(disp.Get(), nullptr, &frameHwnd,
                                              nullptr, &actualPidl, &view) ||
            frameHwnd != targetFrame) {
            continue;
        }

        if (!actualPidl || !view)
            return std::nullopt;

        if (expectedPidl && !ILIsEqual(actualPidl.get(), expectedPidl))
            return std::nullopt;

        ComPtr<IFolderView> folderView;
        if (FAILED(view.As(&folderView)) || !folderView)
            return std::nullopt;

        SelectionSnapshot result;
        result.parent = std::move(actualPidl);
        PCIDLIST_ABSOLUTE verifyPidl = result.parent.get();

        int selected = -1;
        if (folderView->ItemCount(SVGIO_SELECTION, &selected) == S_OK &&
            selected == 0) {
            // Explorer returns ERROR_NOT_FOUND from Items for an empty selection.
            return SameFolder(view.Get(), verifyPidl)
                       ? std::optional<SelectionSnapshot>(std::move(result))
                       : std::nullopt;
        }

        ComPtr<IEnumIDList> items;
        if (FAILED(folderView->Items(SVGIO_SELECTION, IID_PPV_ARGS(&items))) ||
            !items) {
            return std::nullopt;
        }

        for (;;) {
            PITEMID_CHILD raw = nullptr;
            ULONG fetched = 0;
            const HRESULT hr = items->Next(1, &raw, &fetched);
            OwnedChildPidl child(raw);
            if (hr == S_FALSE && !fetched)
                break;
            if (FAILED(hr) || fetched != 1 || !child)
                return std::nullopt;
            result.children.push_back(std::move(child));
        }

        if (!SameFolder(view.Get(), verifyPidl))
            return std::nullopt;
        return result;
    }
    return std::nullopt;
}

static bool ApplySelection(IShellView* view,
                           PCIDLIST_ABSOLUTE expected,
                           const SelectionSnapshot& selection) {
    if (!view || !expected || !selection.parent ||
        !ILIsEqual(selection.parent.get(), expected) ||
        !SameFolder(view, expected)) {
        return false;
    }
    for (size_t i = 0; i < selection.children.size(); ++i) {
        if (!selection.children[i])
            return false;
        UINT select = SVSI_SELECT | SVSI_ENSUREVISIBLE;
        if (i == 0)
            select |= SVSI_DESELECTOTHERS | SVSI_FOCUSED;
        if (FAILED(view->SelectItem(selection.children[i].get(), select)))
            return false;
    }
    return SameFolder(view, expected);
}

static bool ApplySelectionToTab(ComPtr<IShellWindows>& sw,
                                HWND targetTab,
                                const SelectionSnapshot& selection) {
    if (!selection.parent)
        return false;
    ComPtr<IShellView> view;
    if (!ShellWindowsApi::FindTabViewByHwnd(sw, targetTab, view) || !view)
        return false;
    return ApplySelection(view.Get(), selection.parent.get(), selection);
}

// ---------------------------------------------------------------------------
// Redirect thread: close new window → dedup or create tab → navigate
// ---------------------------------------------------------------------------
static DWORD WINAPI RedirectThread(LPVOID param) {
    WorkerGuard workerGuard(g_activeWorkers);

    auto* info          = static_cast<RedirectInfo*>(param);
    HWND     newWnd     = info->newWindow;
    HWND     primary    = info->primaryWindow;
    uint64_t seq        = info->seq;
    uint64_t tHookEnter = info->tHookEnter;
    double   findMs     = info->findExistingMs;
    double   createMs   = info->createWndMs;
    bool     ctrlHeld   = info->ctrlHeld;
    delete info;

    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) {
        AbortRedirect(newWnd);
        return 1;
    }

    ComPtr<IShellWindows> sw = ShellWindowsApi::Connect();

    // Wait for the new window to finish navigating (max ~2s)
    uint64_t tWaitPathStart = NowQpc();
    int pathAttempts = 0;
    std::wstring path;
    OwnedPidl targetPidl;
    for (int attempt = 0; attempt < 40 && IsWindow(newWnd); attempt++) {
        if (g_unloading.load(std::memory_order_seq_cst)) {
            AbortRedirect(newWnd);
            CoUninitialize();
            return 0;
        }
        Sleep(50);
        pathAttempts++;
        path = ShellWindowsApi::FindWindowPath(sw, newWnd, &targetPidl);
        if (!path.empty()) break;
    }
    double waitPathMs = QpcDeltaMs(tWaitPathStart, NowQpc());

    if (g_unloading.load(std::memory_order_seq_cst)) {
        AbortRedirect(newWnd);
        CoUninitialize();
        return 0;
    }

    // Re-verify primary is still alive
    if (!IsWindow(primary))
        primary = FindExistingExplorer(newWnd);

    if (path.empty() || !primary || !IsWindow(primary) ||
        newWnd == primary) {
        Wh_Log(L"[REDIRECT #%llu] ABORT(no_path_or_primary) total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d)",
               static_cast<unsigned long long>(seq),
               QpcDeltaMs(tHookEnter, NowQpc()),
               findMs, createMs, waitPathMs, pathAttempts);
        AbortRedirect(newWnd);
        CoUninitialize();
        return 0;
    }

    // Don't redirect Control Panel or other special shell windows
    if (!IsRedirectablePath(path)) {
        Wh_Log(L"[REDIRECT #%llu] Non-redirectable path: %s",
               static_cast<unsigned long long>(seq), path.c_str());
        AbortRedirect(newWnd);
        CoUninitialize();
        return 0;
    }

    // Capture selection from newWnd before closing it (non-Home folders only)
    std::optional<SelectionSnapshot> selection;
    if (!IsHomePath(path)) {
        selection = CaptureSelection(sw, newWnd, targetPidl.get());
        // One bounded late re-capture for delayed "Show in folder" selections
        if (!selection || selection->children.empty()) {
            if (g_unloading.load(std::memory_order_seq_cst)) {
                AbortRedirect(newWnd);
                CoUninitialize();
                return 0;
            }
            Sleep(50);
            if (g_unloading.load(std::memory_order_seq_cst)) {
                AbortRedirect(newWnd);
                CoUninitialize();
                return 0;
            }
            auto late = CaptureSelection(sw, newWnd, targetPidl.get());
            if (late && !late->children.empty())
                selection = std::move(late);
            else if (!selection)
                selection = std::move(late);
        }

        // B.1: Dedup into an existing matching tab unless Ctrl is held
        if (!ctrlHeld) {
            HWND existingTab = ShellWindowsApi::FindTabByPath(
                sw, path, targetPidl.get(), newWnd);
            if (existingTab) {
                HWND targetFrame = GetAncestor(existingTab, GA_ROOT);
                if (targetFrame && targetFrame != newWnd &&
                    IsWindow(targetFrame)) {
                    if (g_unloading.load(std::memory_order_seq_cst)) {
                        AbortRedirect(newWnd);
                        CoUninitialize();
                        return 0;
                    }
                    if (ActivateShellTab(existingTab)) {
                        if (g_unloading.load(std::memory_order_seq_cst)) {
                            AbortRedirect(newWnd);
                            CoUninitialize();
                            return 0;
                        }
                        PostMessageW(newWnd, WM_CLOSE, 0, 0);
                        InterlockedCompareExchangePointer(
                            &g_lastPrimaryWindow, nullptr, newWnd);
                        FocusExplorerFrame(targetFrame, true);

                        bool selApplied = false;
                        if (selection && !selection->children.empty()) {
                            selApplied = ApplySelectionToTab(
                                sw, existingTab, *selection);
                        }
                        Wh_Log(L"[REDIRECT #%llu] dedup_activated=1 total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d) sel=%d | path=%s",
                               static_cast<unsigned long long>(seq),
                               QpcDeltaMs(tHookEnter, NowQpc()),
                               findMs, createMs, waitPathMs, pathAttempts,
                               selApplied ? 1 : 0,
                               path.c_str());
                        CoUninitialize();
                        return 0;
                    }
                    // Activation failed: re-check unload/primary below and fall through to new tab
                }
            }
        }
    }

    // Serialize SnapshotWindowTabs -> CMD_NEW_TAB -> wait_tab -> NavigateNewTab
    if (g_unloading.load(std::memory_order_seq_cst)) {
        AbortRedirect(newWnd);
        CoUninitialize();
        return 0;
    }
    SrwLockGuard tabLock(&g_tabCreateLock);
    if (g_unloading.load(std::memory_order_seq_cst)) {
        AbortRedirect(newWnd);
        CoUninitialize();
        return 0;
    }
    if (!IsWindow(primary))
        primary = FindExistingExplorer(newWnd);
    if (!primary || !IsWindow(primary) || newWnd == primary) {
        AbortRedirect(newWnd);
        CoUninitialize();
        return 0;
    }

    // Resolve shellTab BEFORE posting WM_CLOSE to newWnd so a request is never dropped
    HWND shellTab = FindWindowExW(primary, nullptr, WC_SHELLTAB, nullptr);
    if (!shellTab) {
        Wh_Log(L"[REDIRECT #%llu] ShellTabWindowClass not found on %p",
               static_cast<unsigned long long>(seq), primary);
        AbortRedirect(newWnd);
        CoUninitialize();
        return 0;
    }

    // Snapshot existing tabs on primary before creating a new tab
    std::vector<HWND> existingTabs = ShellWindowsApi::SnapshotWindowTabs(primary);

    // Final unload check right before closing newWnd
    if (g_unloading.load(std::memory_order_seq_cst)) {
        AbortRedirect(newWnd);
        CoUninitialize();
        return 0;
    }

    // Close the duplicate window
    PostMessageW(newWnd, WM_CLOSE, 0, 0);
    InterlockedCompareExchangePointer(&g_lastPrimaryWindow, nullptr, newWnd);

    // Create a new tab via internal WM_COMMAND
    PostMessageW(shellTab, WM_COMMAND, CMD_NEW_TAB, 0);

    // Focus immediately instead of waiting for Navigate2
    FocusExplorerFrame(primary, true);

    // Home is already what CMD_NEW_TAB opens; skip wait_tab + Navigate2
    if (IsHomePath(path)) {
        tabLock.Unlock();
        Wh_Log(L"[REDIRECT #%llu] total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d) skip_nav=1 | path=HOME",
               static_cast<unsigned long long>(seq),
               QpcDeltaMs(tHookEnter, NowQpc()),
               findMs, createMs, waitPathMs, pathAttempts);
        CoUninitialize();
        return 0;
    }

    // Wait for the new tab to register in IShellWindows (max ~3s)
    uint64_t tWaitTabStart = NowQpc();
    int tabWaits = 0;
    double navMs = 0.0;
    bool navigated = false;
    HWND navigatedTabHwnd = nullptr;
    for (int wait = 0; wait < 30; wait++) {
        if (g_unloading.load(std::memory_order_seq_cst) || !IsWindow(primary))
            break;
        Sleep(100);
        tabWaits++;
        if (g_unloading.load(std::memory_order_seq_cst) || !IsWindow(primary))
            break;
        uint64_t tNavStart = NowQpc();
        navigated = ShellWindowsApi::NavigateNewTab(
            sw, primary, path, existingTabs, &navigatedTabHwnd);
        navMs += QpcDeltaMs(tNavStart, NowQpc());
        if (navigated)
            break;
    }
    double waitTabMs = QpcDeltaMs(tWaitTabStart, NowQpc()) - navMs;

    tabLock.Unlock();

    // B.3: Apply captured selection outside g_tabCreateLock with bounded retry
    bool selApplied = false;
    if (navigated && navigatedTabHwnd && selection &&
        !selection->children.empty()) {
        const ULONGLONG selDeadline = GetTickCount64() + 1500;
        while (GetTickCount64() < selDeadline) {
            if (g_unloading.load(std::memory_order_seq_cst) ||
                !IsWindow(primary) || !IsWindow(navigatedTabHwnd) ||
                !HasWindowClass(navigatedTabHwnd, WC_SHELLTAB)) {
                break;
            }
            if (ApplySelectionToTab(sw, navigatedTabHwnd, *selection)) {
                selApplied = true;
                break;
            }
            Sleep(60);
        }
    }

    Wh_Log(L"[REDIRECT #%llu] total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d) wait_tab=%.1fms(%d) nav=%.1fms(ok=%d) sel=%d | path=%s",
           static_cast<unsigned long long>(seq),
           QpcDeltaMs(tHookEnter, NowQpc()),
           findMs, createMs, waitPathMs, pathAttempts,
           waitTabMs, tabWaits, navMs, navigated ? 1 : 0,
           selApplied ? 1 : 0,
           path.c_str());

    CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Hook: CreateWindowExW
// ---------------------------------------------------------------------------
using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle, LPCWSTR lpClassName,
                                  LPCWSTR lpWindowName, DWORD dwStyle,
                                  int X, int Y, int nWidth, int nHeight,
                                  HWND hWndParent, HMENU hMenu,
                                  HINSTANCE hInstance, LPVOID lpParam) {
    auto original = [=]() {
        return CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                        dwStyle, X, Y, nWidth, nHeight,
                                        hWndParent, hMenu, hInstance, lpParam);
    };

    bool isCabinet = lpClassName && !IS_INTRESOURCE(lpClassName) &&
                     wcscmp(lpClassName, WC_CABINET) == 0;
    if (!isCabinet) {
        return original();
    }

    // Bypass if Shift is held
    if (GetAsyncKeyState(VK_SHIFT) & 0x8000) {
        return original();
    }
    const bool ctrlHeld = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;

    uint64_t tHookEnter = NowQpc();
    HWND existing = FindExistingExplorer(nullptr);
    double findMs = QpcDeltaMs(tHookEnter, NowQpc());

    // First window
    if (!existing) {
        return original();
    }

    // Increment worker count BEFORE checking g_unloading to avoid TOCTOU
    g_activeWorkers.fetch_add(1, std::memory_order_seq_cst);
    WorkerGuard workerGuard(g_activeWorkers);
    if (g_unloading.load(std::memory_order_seq_cst)) {
        return original();
    }

    uint64_t seq = static_cast<uint64_t>(InterlockedIncrement(&g_redirectSeq));
    g_creatingExplorerWindow = true;

    uint64_t tCreateStart = NowQpc();
    HWND hwnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                          dwStyle, X, Y, nWidth, nHeight,
                                          hWndParent, hMenu, hInstance,
                                          lpParam);
    double createMs = QpcDeltaMs(tCreateStart, NowQpc());

    g_creatingExplorerWindow = false;

    if (hwnd) {
        if (g_unloading.load(std::memory_order_seq_cst)) {
            return hwnd;
        }

        // Make window fully transparent instead of stripping WS_VISIBLE.
        // This keeps WS_VISIBLE set so the window registers in IShellWindows
        // (required for path extraction of special folders like Recycle Bin)
        // but the user never sees it.
        SetWindowLongW(hwnd, GWL_EXSTYLE,
                       GetWindowLongW(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED);
        SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);

        InterlockedExchangePointer(&g_lastPrimaryWindow, hwnd);

        // Redirect — window is transparent, thread will close it
        auto* ri = new RedirectInfo{hwnd, existing, seq, tHookEnter, findMs, createMs, ctrlHeld};
        HANDLE hThread =
            CreateThread(nullptr, 0, RedirectThread, ri, 0, nullptr);
        if (hThread) {
            workerGuard.Dismiss();
            CloseHandle(hThread);
        } else {
            delete ri;
            AbortRedirect(hwnd);
        }
    }

    return hwnd;
}

// ---------------------------------------------------------------------------
// Hook: ShowWindow — prevent the redirected window from flashing
// ---------------------------------------------------------------------------
BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    HWND lastCreated =
        reinterpret_cast<HWND>(InterlockedCompareExchangePointer(
            &g_lastPrimaryWindow, nullptr, nullptr));
    if (g_creatingExplorerWindow || hWnd == lastCreated) {
        WCHAR className[64];
        if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
            wcscmp(className, WC_CABINET) == 0) {
            return TRUE;
        }
    }
    return ShowWindow_Original(hWnd, nCmdShow);
}

// ---------------------------------------------------------------------------
// Intercept Win+E directly via WH_KEYBOARD_LL inside the shell process
// so Explorer never creates a throwaway CabinetWClass window at all.
// ---------------------------------------------------------------------------
static void SendWinMenuMaskKey() {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = MASK_VK;
    inputs[0].ki.dwExtraInfo = MASK_EXTRA_INFO;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = MASK_VK;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[1].ki.dwExtraInfo = MASK_EXTRA_INFO;
    SendInput(2, inputs, sizeof(INPUT));
}

static LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam,
                                               LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        if (!(kb->flags & LLKHF_INJECTED) && kb->dwExtraInfo != MASK_EXTRA_INFO &&
            kb->vkCode == 'E') {
            if ((wParam == WM_KEYUP || wParam == WM_SYSKEYUP) &&
                g_swallowEKeyUp) {
                g_swallowEKeyUp = false;
                return 1;
            }
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                bool winDown = (GetAsyncKeyState(VK_LWIN) & 0x8000) ||
                               (GetAsyncKeyState(VK_RWIN) & 0x8000);
                bool otherMod = (GetAsyncKeyState(VK_SHIFT) & 0x8000) ||
                                (GetAsyncKeyState(VK_CONTROL) & 0x8000) ||
                                (GetAsyncKeyState(VK_MENU) & 0x8000);
                if (winDown && !otherMod) {
                    uint64_t tStart = NowQpc();
                    HWND primary = FindExistingExplorer(nullptr);
                    uint64_t tFindEnd = NowQpc();
                    if (primary) {
                        HWND shellTab =
                            FindWindowExW(primary, nullptr, WC_SHELLTAB, nullptr);
                        if (shellTab) {
                            SendWinMenuMaskKey();
                            uint64_t tFgStart = NowQpc();
                            FocusExplorerFrame(primary, false);
                            uint64_t tFgEnd = NowQpc();
                            PostMessageW(shellTab, WM_COMMAND, CMD_NEW_TAB, 0);
                            uint64_t tEnd = NowQpc();
                            g_swallowEKeyUp = true;
                            Wh_Log(L"[WIN+E] total=%.2fms | find=%.2fms fg=%.2fms | hwnd=%p tab=%p",
                                   QpcDeltaMs(tStart, tEnd),
                                   QpcDeltaMs(tStart, tFindEnd),
                                   QpcDeltaMs(tFgStart, tFgEnd),
                                   primary, shellTab);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
}

static DWORD WINAPI KeyboardHookThread(LPVOID) {
    // Force creation of a message queue before installing hook
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    if (g_unloading.load(std::memory_order_acquire))
        return 0;

    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc,
                                 GetModuleHandleW(nullptr), 0);
    if (!g_kbHook) {
        Wh_Log(L"SetWindowsHookExW(WH_KEYBOARD_LL) failed: %lu", GetLastError());
        return 1;
    }

    Wh_Log(L"Win+E keyboard hook installed");
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(g_kbHook);
    g_kbHook = nullptr;
    g_swallowEKeyUp = false;
    return 0;
}

// ---------------------------------------------------------------------------
// Direct tab activation (adapted from Explorer Tab Router)
// When Windows resolves an existing folder tab via CSDWindows::FindWindowSW
// (e.g. Run dialog "D:\Media\R18"), it restores the frame window but can leave
// the previously active tab (e.g. Home) selected instead of switching to the
// matching tab.
// ---------------------------------------------------------------------------
#ifdef _WIN64
#define CMD_SELECT_TAB 0xA221

struct ExplorerTabOrder : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetTabIdAtIndex(UINT index, GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetTabIndex(const GUID* id,
                                                  UINT* index) = 0;
};

static const GUID kExplorerTabOrderIID = {
    0x9f8df3b4, 0x87ae, 0x4631,
    {0xa7, 0xb2, 0x92, 0x69, 0x51, 0x04, 0xcd, 0x1b}};

struct ExplorerTabPrefix {
    IUnknown* host;
    IUnknown* state;
    GUID id{};
};
static_assert(sizeof(ExplorerTabPrefix) == 32);

using FrameCommand_t = void (*)(void*, WPARAM, LPARAM);
using FrameTabOrder_t = HRESULT (*)(void*, UINT, IUnknown**);
using FrameBrowserTab_t = HRESULT (*)(const void*, GUID, void*);
using FindWindowSW_t = HRESULT(STDMETHODCALLTYPE*)(void*,
                                                   VARIANT*,
                                                   VARIANT*,
                                                   int,
                                                   LONG*,
                                                   int,
                                                   IDispatch**);

static FrameCommand_t FrameCommand_Original = nullptr;
static FrameTabOrder_t FrameTabOrder_Original = nullptr;
static FrameBrowserTab_t FrameBrowserTab_Original = nullptr;
static FindWindowSW_t FindWindowSW_Original = nullptr;
static std::atomic<UINT> g_activateTabCommand{0};
static std::atomic<bool> g_tabActivationReady{false};
static std::atomic<bool> g_directActivationBroken{false};

static int CountShellTabs(HWND frame) {
    int count = 0;
    for (HWND tab = nullptr;
         (tab = FindWindowExW(frame, tab, WC_SHELLTAB, nullptr)) != nullptr;) {
        ++count;
    }
    return count;
}

static bool SelectTabOnFrameThread(void* frameObject, HWND wanted) {
    if (g_directActivationBroken || !FrameCommand_Original ||
        !FrameTabOrder_Original || !FrameBrowserTab_Original ||
        !IsWindow(wanted)) {
        return false;
    }
    const HWND frame = GetAncestor(wanted, GA_ROOT);
    if (!frame || !HasWindowClass(frame, WC_CABINET))
        return false;

    DWORD process = 0;
    const DWORD thread = GetWindowThreadProcessId(frame, &process);
    if (process != GetCurrentProcessId() || thread != GetCurrentThreadId() ||
        !HasWindowClass(wanted, WC_SHELLTAB)) {
        return false;
    }

    const int count = CountShellTabs(frame);
    ComPtr<IUnknown> unverifiedOrder;
    if (FAILED(FrameTabOrder_Original(frameObject, CMD_SELECT_TAB,
                                      &unverifiedOrder)) ||
        !unverifiedOrder) {
        return false;
    }

    ComPtr<ExplorerTabOrder> order;
    if (FAILED(unverifiedOrder->QueryInterface(
            kExplorerTabOrderIID,
            reinterpret_cast<void**>(order.GetAddressOf()))) ||
        !order) {
        if (!g_directActivationBroken.exchange(true)) {
            Wh_Log(L"[ACTIVATE-TAB] Unsupported tab-order interface; disabling");
        }
        return false;
    }

    const ULONGLONG deadline = GetTickCount64() + 1000;
    for (int index = 0; index < count; ++index) {
        if (GetTickCount64() >= deadline)
            return false;

        GUID id{};
        if (FAILED(order->GetTabIdAtIndex(static_cast<UINT>(index), &id)))
            return false;

        alignas(16) std::array<BYTE, 256> record{};
        if (FAILED(FrameBrowserTab_Original(frameObject, id, record.data())))
            return false;

        ExplorerTabPrefix prefix{};
        memcpy(&prefix, record.data(), sizeof(prefix));
        if (!IsEqualGUID(prefix.id, id)) {
            if (!g_directActivationBroken.exchange(true)) {
                Wh_Log(L"[ACTIVATE-TAB] Unexpected tab-record layout; disabling");
            }
            return false;
        }

        ComPtr<IUnknown> host, state;
        host.Attach(prefix.host);
        state.Attach(prefix.state);
        if (!host)
            return false;

        ComPtr<IOleWindow> window;
        HWND handle = nullptr;
        if (FAILED(host.As(&window)) || FAILED(window->GetWindow(&handle)))
            return false;

        if (handle != wanted)
            continue;

        GUID current{};
        if (GetTickCount64() >= deadline || !IsWindow(wanted) ||
            GetAncestor(wanted, GA_ROOT) != frame ||
            FAILED(order->GetTabIdAtIndex(static_cast<UINT>(index), &current)) ||
            !IsEqualGUID(id, current)) {
            return false;
        }

        FrameCommand_Original(frameObject, CMD_SELECT_TAB,
                              static_cast<LPARAM>(index + 1));
        return FindWindowExW(frame, nullptr, WC_SHELLTAB, nullptr) == wanted;
    }
    return false;
}

static void FrameCommand_Hook(void* self, WPARAM command, LPARAM parameter) {
    const UINT activateCmd = g_activateTabCommand.load(std::memory_order_relaxed);
    if (activateCmd && command == activateCmd) {
        (void)SelectTabOnFrameThread(self, reinterpret_cast<HWND>(parameter));
        return;
    }
    FrameCommand_Original(self, command, parameter);
}

static bool ActivateShellTab(HWND tab) {
    if (!IsWindow(tab) || !HasWindowClass(tab, WC_SHELLTAB))
        return false;

    HWND frame = GetAncestor(tab, GA_ROOT);
    if (!frame || !HasWindowClass(frame, WC_CABINET))
        return false;

    if (FindWindowExW(frame, nullptr, WC_SHELLTAB, nullptr) == tab)
        return true;

    if (!g_tabActivationReady.load(std::memory_order_acquire) ||
        g_directActivationBroken.load()) {
        return false;
    }

    const UINT activateCmd = g_activateTabCommand.load(std::memory_order_relaxed);
    DWORD_PTR ignored = 0;
    BOOL sent = SendMessageTimeoutW(frame, WM_COMMAND, activateCmd,
                                    reinterpret_cast<LPARAM>(tab),
                                    SMTO_ABORTIFHUNG, 1200, &ignored);
    HWND afterTab = FindWindowExW(frame, nullptr, WC_SHELLTAB, nullptr);
    Wh_Log(L"[ACTIVATE-TAB] frame=%p target=%p ok=%d (sent=%d)",
           frame, tab, (afterTab == tab) ? 1 : 0, sent ? 1 : 0);
    return sent && afterTab == tab;
}

static DWORD WINAPI ActivateTabThread(LPVOID param) {
    WorkerGuard workerGuard(g_activeWorkers);

    HWND tab = static_cast<HWND>(param);
    // Allow ShellWindows RPC caller to finish restoring/foregrounding first
    Sleep(30);
    if (g_unloading.load(std::memory_order_seq_cst))
        return 0;

    if (!IsWindow(tab) || !HasWindowClass(tab, WC_SHELLTAB))
        return 0;

    HWND frame = GetAncestor(tab, GA_ROOT);
    if (!frame || !HasWindowClass(frame, WC_CABINET))
        return 0;

    FocusExplorerFrame(frame, true);
    (void)ActivateShellTab(tab);
    return 0;
}

static HRESULT STDMETHODCALLTYPE FindWindowSW_Hook(void* self,
                                                   VARIANT* loc,
                                                   VARIANT* root,
                                                   int cls,
                                                   LONG* frame,
                                                   int options,
                                                   IDispatch** out) {
    HRESULT hr =
        FindWindowSW_Original(self, loc, root, cls, frame, options, out);
    if (SUCCEEDED(hr) && hr != S_FALSE && out && *out &&
        cls != SWC_DESKTOP && (options & SWFO_NEEDDISPATCH) &&
        !(GetAsyncKeyState(VK_SHIFT) & 0x8000) &&
        !(GetAsyncKeyState(VK_CONTROL) & 0x8000)) {
        g_activeWorkers.fetch_add(1, std::memory_order_seq_cst);
        WorkerGuard workerGuard(g_activeWorkers);
        if (g_unloading.load(std::memory_order_seq_cst))
            return hr;

        ComPtr<IServiceProvider> sp;
        if (SUCCEEDED((*out)->QueryInterface(IID_PPV_ARGS(&sp))) && sp) {
            ComPtr<IShellBrowser> browser;
            if (SUCCEEDED(sp->QueryService(SID_STopLevelBrowser,
                                           IID_PPV_ARGS(&browser))) &&
                browser) {
                HWND tab = nullptr;
                if (SUCCEEDED(browser->GetWindow(&tab)) && tab &&
                    HasWindowClass(tab, WC_SHELLTAB)) {
                    HANDLE hThread = CreateThread(
                        nullptr, 0, ActivateTabThread, tab, 0, nullptr);
                    if (hThread) {
                        workerGuard.Dismiss();
                        CloseHandle(hThread);
                    }
                }
            }
        }
    }
    return hr;
}

static void InstallTabActivationHooks() {
    UINT cmd = RegisterWindowMessageW(
        L"ExplorerSingleWindowTabsButBetter.ActivateTab.v1");
    g_activateTabCommand.store(cmd, std::memory_order_relaxed);
    if (!cmd)
        return;

    HMODULE ef = LoadLibraryExW(L"ExplorerFrame.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!ef) {
        Wh_Log(L"[ACTIVATE-TAB] Failed to load ExplorerFrame.dll");
        return;
    }

    WindhawkUtils::SYMBOL_HOOK efHooks[] = {
        {{L"public: virtual long __cdecl CSDWindows::FindWindowSW(struct "
          L"tagVARIANT *,struct tagVARIANT *,int,long *,int,struct IDispatch * "
          L"*)"},
         &FindWindowSW_Original,
         FindWindowSW_Hook,
         true},
        {{L"private: void __cdecl CExplorerFrame::_OnCommand(unsigned "
          L"__int64,__int64)"},
         &FrameCommand_Original,
         FrameCommand_Hook,
         true},
        {{L"private: long __cdecl "
          L"CExplorerFrame::TryGetFileExplorerTabsExtensionHelpers("
          L"unsigned int,struct IFileExplorerTabsExtensionHelpers * *)"},
         &FrameTabOrder_Original,
         nullptr,
         true},
        {{L"private: long __cdecl "
          L"CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct "
          L"FEBrowserTab &)const ",
          L"private: long __cdecl "
          L"CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct "
          L"FEBrowserTab &)const",
          L"private: long __cdecl "
          L"CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct "
          L"FEBrowserTab &) const"},
         &FrameBrowserTab_Original,
         nullptr,
         true},
    };

    if (!WindhawkUtils::HookSymbols(ef, efHooks, ARRAYSIZE(efHooks))) {
        Wh_Log(L"[ACTIVATE-TAB] HookSymbols failed");
        return;
    }

    if (FrameCommand_Original && FrameTabOrder_Original &&
        FrameBrowserTab_Original) {
        g_tabActivationReady.store(true, std::memory_order_release);
    }

    Wh_Log(L"[ACTIVATE-TAB] Hooks ready: findSW=%d cmd=%d order=%d tab=%d ready=%d",
           FindWindowSW_Original ? 1 : 0,
           FrameCommand_Original ? 1 : 0,
           FrameTabOrder_Original ? 1 : 0,
           FrameBrowserTab_Original ? 1 : 0,
           g_tabActivationReady.load(std::memory_order_acquire) ? 1 : 0);
}
#else
static bool ActivateShellTab(HWND) { return false; }
static void InstallTabActivationHooks() {}
#endif

// ---------------------------------------------------------------------------
// Mod lifecycle
// ---------------------------------------------------------------------------
BOOL Wh_ModInit() {
    g_unloading.store(false, std::memory_order_seq_cst);

    Wh_SetFunctionHook(reinterpret_cast<void*>(CreateWindowExW),
                        reinterpret_cast<void*>(CreateWindowExW_Hook),
                        reinterpret_cast<void**>(&CreateWindowExW_Original));
    Wh_SetFunctionHook(reinterpret_cast<void*>(ShowWindow),
                        reinterpret_cast<void*>(ShowWindow_Hook),
                        reinterpret_cast<void**>(&ShowWindow_Original));

    // Only install WH_KEYBOARD_LL in the primary shell explorer.exe process.
    // Start before InstallTabActivationHooks so Win+E works immediately even
    // while Windhawk fetches ExplorerFrame.dll PDB symbols.
    if (GetShellWindow() != nullptr) {
        DWORD shellPid = 0;
        GetWindowThreadProcessId(GetShellWindow(), &shellPid);
        if (shellPid == GetCurrentProcessId()) {
            g_hookThread = CreateThread(nullptr, 0, KeyboardHookThread,
                                        nullptr, 0, &g_hookThreadId);
        }
    }

    InstallTabActivationHooks();
    return TRUE;
}

void Wh_ModUninit() {
    g_unloading.store(true, std::memory_order_seq_cst);

    if (g_hookThread) {
        if (g_hookThreadId)
            PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, 2000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
        g_hookThreadId = 0;
    }

    const ULONGLONG deadline = GetTickCount64() + 2000;
    while (g_activeWorkers.load(std::memory_order_seq_cst) > 0 &&
           GetTickCount64() < deadline) {
        Sleep(10);
    }
    const LONG remaining = g_activeWorkers.load(std::memory_order_seq_cst);
    if (remaining > 0) {
        Wh_Log(L"[UNINIT] Worker drain timed out with %ld active worker(s)",
               remaining);
    }
}

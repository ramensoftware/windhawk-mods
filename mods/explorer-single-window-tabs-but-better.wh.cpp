// ==WindhawkMod==
// @id              explorer-single-window-tabs-but-better
// @name            Explorer Single Window Tabs But Better
// @description     Opens File Explorer folders as tabs in one window, handles Win+E directly, reuses matching tabs, and keeps file selection
// @version         1.2.0
// @author          Loerei
// @github          https://github.com/loerei
// @homepage        https://github.com/loerei/windhawk-mods
// @license         MIT
// @architecture    x86-64
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lshell32 -luuid -lcomctl32
// ==/WindhawkMod==

/*
MIT License

Copyright (c) ALMAS CP
Copyright (c) Explorer Tab Router contributors
Copyright (c) 2026 AFuatK
Copyright (c) 2026 zcfchina
Copyright (c) 2026 Loerei

Routing refinements adapted from Explorer Smart Tabs 2.0.4 (AFuatK).
Initial visibility and taskbar handling adapted from zcfchina's PR #1.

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

// ==WindhawkModReadme==
/*
# Explorer Single Window Tabs But Better

Keeps File Explorer in a single window on Windows 11 22H2 or later (x64).

**Note:** You should close any open File Explorer windows before installing or enabling this mod.
Do not enable alongside **Explorer Single Window Tabs**, **Explorer Tab Router**, or
`explorer-tabs-session-saver`, as they redirect the same windows or manage the same
session file.

- **Win+E:** intercepts the hotkey directly via `WH_KEYBOARD_LL` inside the shell
  process and posts `CMD_NEW_TAB` to the existing window (no throwaway window).
- **External folder requests:** redirects new folder windows into tabs in the
  existing window and skips redundant navigation for Home.
- **Tab reuse and activation:** switches to an existing matching tab instead of
  staying on Home when reopening a folder (including from Run dialog).
- **File selection:** preserves selection for "Show in folder" / file reveal
  requests when redirecting or reusing a tab.
- **Remember open tabs (opt-in):** saves open File Explorer tabs to disk
  (`tabs_session.txt` in mod storage) and reopens them the next time File
  Explorer starts.
- **Deduplicate Home tab (opt-in):** focuses an already-open Home tab on
  `Win+E` or open-Home requests instead of opening a duplicate Home tab.
- **Focus last active tab on Win+E (default on):** on the first `Win+E` press,
  brings File Explorer forward on its last active tab (cold launch restores the
  saved active tab; warm `Win+E` while unfocused or minimized restores/focuses
  the window without switching tabs). Press `Win+E` a second time while Explorer
  is focused to switch to or open Home. Disable this setting to restore the
  original single-press `Win+E` new-tab / Home behavior.

## Comparison with Existing Mods

- **Explorer Single Window Tabs** (ALMAS CP): adds direct `WH_KEYBOARD_LL` `Win+E`
  dispatch (avoiding throwaway-window creation), direct tab activation on
  `FindWindowSW` lookups, file selection preservation, opt-in
  `deduplicateHomeTab` and `rememberOpenTabs`, and `focusLastTabOnWinE`
  (default on; first `Win+E` resumes the last active tab).
- **Explorer Tab Router** (afate123): adds direct `WH_KEYBOARD_LL` `Win+E`
  dispatch without spawning a throwaway window and integrates opt-in
  `rememberOpenTabs` session persistence into the same mod with a minimal
  settings surface.
- **Explorer Tabs Session Saver / Revamped / Explorer Tab Memory Saver**:
  combines opt-in `rememberOpenTabs` directly with single-window routing,
  direct `Win+E`, and tab reuse/activation so users only need one mod.

## Modifiers

- Hold **Shift** to force a separate window.
- Hold **Ctrl** to skip tab reuse and open a duplicate tab in the same window.

## Known Limitations

- Control Panel and special `shell:::` locations always open in their own windows.
- Dragging a tab out of the window creates a new `CabinetWClass` window, which is
  redirected back into the primary window as a tab.
- Multi-window sessions (such as Shift-opened windows) are captured into one list
  and restored into a single window.
- `CMD_NEW_TAB` opens whichever page is configured in Windows under "Open File
  Explorer to". If set to **This PC** instead of **Home**, Home redirect skip,
  saved Home restore, and Home deduplication assume Home is the new-tab page.
- Direct tab activation uses internal `ExplorerFrame.dll` x64 symbols. If a
  Windows update changes them, tab switching disables itself safely while window
  redirection and `Win+E` continue working.
- `CSDWindows::FindWindowSW` does not distinguish folder-open callers from
  read-only queries, so a matching lookup can switch the active tab.
- In-tab navigation inside an already-open tab (without creating or closing a
  tab) is not hooked in this release; saved tabs refresh on tab redirect,
  create, close, pre-close, and mod unload.

## Credits

- Based on **Explorer Single Window Tabs** by [ALMAS CP](https://github.com/almas-cp/windhawk-mods).
- Direct tab activation and selection snapshot logic adapted from
  **Explorer Tab Router** contributors (with routing refinements originally
  adapted from Explorer Smart Tabs 2.0.4 by AFuatK and initial visibility/taskbar
  handling by zcfchina).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- rememberOpenTabs: false
  $name: Remember open tabs
  $description: Save open File Explorer tabs to disk and reopen them the next time File Explorer starts.
- deduplicateHomeTab: false
  $name: Deduplicate Home tab
  $description: Focus an already-open Home tab on Win+E or open-Home requests instead of opening a new Home tab.
- focusLastTabOnWinE: true
  $name: Focus last active tab on Win+E
  $description: On the first Win+E press, bring File Explorer forward on its last active tab instead of switching to or opening Home. Press Win+E a second time while Explorer is focused to switch to or open Home.
- clearSavedTabsCache: false
  $name: Clear saved tabs cache
  $description: Toggle on to delete tabs_session.txt and clear the in-memory session cache (Windhawk has no button control; toggle back off to trigger again).
*/
// ==/WindhawkModSettings==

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
#define WC_TRAYWND      L"Shell_TrayWnd"
#define CMD_NEW_TAB     0xA21B  // Internal Explorer "new tab" command
#define MASK_VK         0xE8    // Unassigned VK to prevent Start Menu on Win release
#define MASK_EXTRA_INFO 0x57485431UL

// Single lifecycle property for CabinetWClass frames. Replaces separate
// await-restore / await-redirect / handled booleans so invalid combinations
// cannot occur and preloaded frames created before mod load are caught cleanly.
static const WCHAR kFrameStateProp[] = L"ESWTBB.FrameState";

enum FrameState : uintptr_t {
    FRAME_STATE_UNSEEN = 0,
    FRAME_STATE_AWAIT_RESTORE = 1,
    FRAME_STATE_AWAIT_REDIRECT = 2,
    FRAME_STATE_HANDLED = 3,
};

static FrameState GetFrameState(HWND hwnd) {
    return static_cast<FrameState>(
        reinterpret_cast<uintptr_t>(GetPropW(hwnd, kFrameStateProp)));
}

static void SetFrameState(HWND hwnd, FrameState state) {
    if (state == FRAME_STATE_UNSEEN)
        RemovePropW(hwnd, kFrameStateProp);
    else
        SetPropW(hwnd, kFrameStateProp, reinterpret_cast<HANDLE>(state));
}

// CLSIDs for special windows
static const WCHAR kControlPanelCLSID[] =
    L"::{26EE0668-A00A-44D7-9371-BEB064C98683}";
static const WCHAR kHomeCLSID[] =
    L"::{F874310E-B6B7-47DC-BC84-B9E6B38F5903}";

static PVOID g_lastHiddenRedirectWindow = nullptr;
static thread_local bool g_creatingExplorerWindow = false;
static thread_local bool g_suppressedDuringCreate = false;
static thread_local bool g_creatingKnownFrame = false;

static std::atomic<bool> g_rememberOpenTabs{false};
static std::atomic<bool> g_deduplicateHomeTab{false};
static std::atomic<bool> g_focusLastTabOnWinE{true};
static std::atomic<bool> g_clearSavedTabsCache{false};

static void LoadSettings() {
    g_rememberOpenTabs.store(Wh_GetIntSetting(L"rememberOpenTabs") != 0,
                             std::memory_order_relaxed);
    g_deduplicateHomeTab.store(Wh_GetIntSetting(L"deduplicateHomeTab") != 0,
                               std::memory_order_relaxed);
    g_focusLastTabOnWinE.store(Wh_GetIntSetting(L"focusLastTabOnWinE") != 0,
                               std::memory_order_relaxed);
    g_clearSavedTabsCache.store(Wh_GetIntSetting(L"clearSavedTabsCache") != 0,
                                std::memory_order_relaxed);
}

static std::atomic<bool> g_isPrimaryShellProcess{false};
static std::atomic<bool> g_primaryServicesStarted{false};

static bool QueryIsPrimaryShellProcess() {
    HWND shellWnd = GetShellWindow();
    if (!shellWnd)
        return false;
    DWORD shellPid = 0;
    GetWindowThreadProcessId(shellWnd, &shellPid);
    return shellPid == GetCurrentProcessId();
}

static bool IsPrimaryShellProcess() {
    return g_isPrimaryShellProcess.load(std::memory_order_acquire);
}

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
static SRWLOCK g_tabCreateLock = SRWLOCK_INIT;
static SRWLOCK g_workersLock = SRWLOCK_INIT;
static std::vector<HANDLE>* g_workerHandles = nullptr;
static constexpr size_t kMaxNonRedirectableFrames = 32;
static SRWLOCK g_nonRedirectableLock = SRWLOCK_INIT;
static HWND g_nonRedirectableFrames[kMaxNonRedirectableFrames] = {};
static size_t g_nonRedirectableFrameCount = 0;

struct CoTaskMemDeleter {
    void operator()(void* p) const noexcept { CoTaskMemFree(p); }
};
using OwnedPidl = std::unique_ptr<ITEMIDLIST_ABSOLUTE, CoTaskMemDeleter>;
using OwnedChildPidl = std::unique_ptr<ITEMID_CHILD, CoTaskMemDeleter>;

struct ComInitGuard {
    HRESULT hr;
    explicit ComInitGuard(DWORD coInit = COINIT_APARTMENTTHREADED) noexcept
        : hr(CoInitializeEx(nullptr, coInit)) {}
    bool usable() const noexcept {
        return SUCCEEDED(hr) || hr == RPC_E_CHANGED_MODE;
    }
    ~ComInitGuard() {
        if (SUCCEEDED(hr))
            CoUninitialize();
    }
    ComInitGuard(const ComInitGuard&) = delete;
    ComInitGuard& operator=(const ComInitGuard&) = delete;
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

static void PruneExitedWorkersLocked() {
    if (!g_workerHandles)
        return;
    size_t dst = 0;
    for (size_t i = 0; i < g_workerHandles->size(); ++i) {
        HANDLE h = (*g_workerHandles)[i];
        if (WaitForSingleObject(h, 0) == WAIT_OBJECT_0) {
            CloseHandle(h);
        } else {
            (*g_workerHandles)[dst++] = h;
        }
    }
    g_workerHandles->resize(dst);
}

static bool SpawnTrackedWorker(LPTHREAD_START_ROUTINE startAddr,
                               LPVOID param) {
    SrwLockGuard lock(&g_workersLock);
    if (g_unloading.load(std::memory_order_seq_cst))
        return false;
    PruneExitedWorkersLocked();
    HANDLE hThread = CreateThread(nullptr, 0, startAddr, param, 0, nullptr);
    if (!hThread)
        return false;
    if (!g_workerHandles)
        g_workerHandles = new std::vector<HANDLE>();
    g_workerHandles->push_back(hThread);
    return true;
}

static bool IsKnownNonRedirectableFrame(HWND hwnd) {
    if (!hwnd)
        return false;
    AcquireSRWLockShared(&g_nonRedirectableLock);
    bool found = false;
    for (size_t i = 0; i < g_nonRedirectableFrameCount; ++i) {
        if (g_nonRedirectableFrames[i] == hwnd) {
            found = true;
            break;
        }
    }
    ReleaseSRWLockShared(&g_nonRedirectableLock);
    return found;
}

static void MarkNonRedirectableFrame(HWND hwnd) {
    if (!hwnd)
        return;
    SrwLockGuard lock(&g_nonRedirectableLock);
    size_t dst = 0;
    bool exists = false;
    for (size_t i = 0; i < g_nonRedirectableFrameCount; ++i) {
        if (IsWindow(g_nonRedirectableFrames[i])) {
            if (g_nonRedirectableFrames[i] == hwnd)
                exists = true;
            g_nonRedirectableFrames[dst++] = g_nonRedirectableFrames[i];
        }
    }
    g_nonRedirectableFrameCount = dst;
    if (!exists && g_nonRedirectableFrameCount < kMaxNonRedirectableFrames)
        g_nonRedirectableFrames[g_nonRedirectableFrameCount++] = hwnd;
}

static void UnmarkNonRedirectableFrame(HWND hwnd) {
    if (!hwnd)
        return;
    SrwLockGuard lock(&g_nonRedirectableLock);
    size_t dst = 0;
    for (size_t i = 0; i < g_nonRedirectableFrameCount; ++i) {
        if (g_nonRedirectableFrames[i] != hwnd)
            g_nonRedirectableFrames[dst++] = g_nonRedirectableFrames[i];
    }
    g_nonRedirectableFrameCount = dst;
}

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
    InterlockedCompareExchangePointer(&g_lastHiddenRedirectWindow, nullptr, hwnd);

    if (!IsWindow(hwnd)) {
        Wh_Log(L"[ABORT-REDIR] hwnd=%p valid=0", hwnd);
        return;
    }

    // Remove transparency and restore the window
    LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_LAYERED) {
        SetWindowLongW(hwnd, GWL_EXSTYLE, exStyle & ~WS_EX_LAYERED);
    }
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                 SWP_NOACTIVATE | SWP_FRAMECHANGED);
    BOOL shown = ShowWindow(hwnd, SW_SHOW);
    Wh_Log(L"[ABORT-REDIR] hwnd=%p valid=1 ex=0x%lX shown=%d",
           hwnd, static_cast<unsigned long>(exStyle), shown ? 1 : 0);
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

static bool IsRedirectableCandidateFrame(HWND hwnd,
                                         HWND exclude,
                                         bool skipKnownNonRedirectable) {
    if (hwnd == exclude || !IsWindowVisible(hwnd))
        return false;

    // Skip hidden/transparent redirect windows created by our hook
    if (IsHiddenRedirectWindow(hwnd))
        return false;

    // EnumExplorerProc skips known non-redirectable frames for fast lookup;
    // CollectExplorerCandidates keeps them so FindRedirectableExplorer can
    // re-probe and clear stale marks.
    if (skipKnownNonRedirectable && IsKnownNonRedirectableFrame(hwnd))
        return false;

    // Skip preloaded/dormant frames awaiting their first non-hide ShowWindow
    const FrameState frameState = GetFrameState(hwnd);
    if (frameState == FRAME_STATE_AWAIT_RESTORE ||
        frameState == FRAME_STATE_AWAIT_REDIRECT) {
        return false;
    }

    if (!HasWindowClass(hwnd, WC_CABINET))
        return false;

    // Must have a ShellTabWindowClass child (filters out empty/initializing frames)
    return FindWindowExW(hwnd, nullptr, WC_SHELLTAB, nullptr) != nullptr;
}

static BOOL CALLBACK EnumExplorerProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<EnumExplorerCtx*>(lParam);
    if (!IsRedirectableCandidateFrame(hwnd, ctx->exclude, true))
        return TRUE;

    ctx->result = hwnd;
    return FALSE;
}

static HWND FindExistingExplorer(HWND exclude) {
    EnumExplorerCtx ctx{exclude, nullptr};
    EnumWindows(EnumExplorerProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.result;
}

static void CollectExplorerCandidates(HWND exclude, std::vector<HWND>& out) {
    out.clear();
    struct Ctx {
        HWND exclude;
        std::vector<HWND>* out;
    } ctx{exclude, &out};
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<Ctx*>(lParam);
            if (IsRedirectableCandidateFrame(hwnd, c->exclude, false))
                c->out->push_back(hwnd);
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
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
                            ComPtr<IShellView>* outView = nullptr,
                            HWND filterFrame = nullptr,
                            ComPtr<IWebBrowser2>* outBrowser = nullptr) {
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
    if (outBrowser)
        outBrowser->Reset();

    if (!disp)
        return false;

    ComPtr<IWebBrowser2> browser;
    if (FAILED(disp->QueryInterface(IID_PPV_ARGS(&browser))) || !browser)
        return false;

    if (outFrameHwnd || filterFrame) {
        SHANDLE_PTR hwndPtr = 0;
        HWND frameHwnd = nullptr;
        if (SUCCEEDED(browser->get_HWND(&hwndPtr))) {
            frameHwnd =
                reinterpret_cast<HWND>(static_cast<ULONG_PTR>(hwndPtr));
        }
        if (outFrameHwnd)
            *outFrameHwnd = frameHwnd;
        if (filterFrame && frameHwnd != filterFrame)
            return false;
    }

    if (outBrowser)
        *outBrowser = browser;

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
                                   OwnedPidl* outPidl = nullptr,
                                   HWND* outTabHwnd = nullptr) {
    if (outPidl)
        outPidl->reset();
    if (outTabHwnd)
        *outTabHwnd = nullptr;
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
        HWND tabHwnd = nullptr;
        OwnedPidl pidl;
        if (ReadTabLocation(disp.Get(), &path, &frameHwnd,
                            outTabHwnd ? &tabHwnd : nullptr,
                            outPidl ? &pidl : nullptr) &&
            frameHwnd == targetHwnd) {
            result = std::move(path);
            if (outPidl)
                *outPidl = std::move(pidl);
            if (outTabHwnd)
                *outTabHwnd = tabHwnd;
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

static HRESULT NavigateBrowser(IWebBrowser2* browser,
                               const std::wstring& path,
                               int logIndex) {
    if (!browser)
        return E_POINTER;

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
                if (SUCCEEDED(SafeArrayAccessData(sa, &data)) && data) {
                    memcpy(data, pidl.get(), pidlSize);
                    SafeArrayUnaccessData(sa);

                    target.vt = VT_ARRAY | VT_UI1;
                    target.parray = sa;
                    hr = browser->Navigate2(&target, &empty, &empty,
                                            &empty, &empty);
                }
                SafeArrayDestroy(sa);
            }
        }
    } else {
        // Regular filesystem path — BSTR works fine
        BSTR bstr = SysAllocString(path.c_str());
        if (bstr) {
            target.vt = VT_BSTR;
            target.bstrVal = bstr;
            hr = browser->Navigate2(&target, &empty, &empty,
                                    &empty, &empty);
            SysFreeString(bstr);
        }
    }

    Wh_Log(L"Navigate2 [%d] hr=0x%08X", logIndex, hr);
    return hr;
}

static bool NavigateTabByHwnd(ComPtr<IShellWindows>& sw,
                              HWND targetTab,
                              const std::wstring& path) {
    if (!targetTab || !IsWindow(targetTab))
        return false;

    long count = 0;
    if (FAILED(GetCountWithRetry(sw, &count)))
        return false;

    for (long i = 0; i < count; ++i) {
        ComPtr<IDispatch> disp;
        if (FAILED(GetItemWithRetry(sw, i, disp)) || !disp)
            continue;

        HWND tabHwnd = nullptr;
        ComPtr<IWebBrowser2> browser;
        if (!ReadTabLocation(disp.Get(), nullptr, nullptr, &tabHwnd, nullptr,
                             nullptr, nullptr, &browser)) {
            continue;
        }
        if (tabHwnd != targetTab || !browser)
            continue;

        return SUCCEEDED(NavigateBrowser(browser.Get(), path, static_cast<int>(i)));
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

        HWND tabHwnd = nullptr;
        ComPtr<IWebBrowser2> browser;
        if (!ReadTabLocation(disp.Get(), nullptr, nullptr, &tabHwnd, nullptr,
                             nullptr, primaryHwnd, &browser)) {
            continue;
        }
        if (!tabHwnd || !browser)
            continue;

        if (std::find(existingTabs.begin(), existingTabs.end(), tabHwnd) !=
            existingTabs.end()) {
            continue;
        }

        HRESULT hr = NavigateBrowser(browser.Get(), path, static_cast<int>(i));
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

static std::optional<SelectionSnapshot>
CaptureSelectionWithRetry(ComPtr<IShellWindows>& sw,
                          HWND frame,
                          const ITEMIDLIST* targetPidl,
                          DWORD retryMs = 50,
                          bool* outAborted = nullptr) {
    if (outAborted)
        *outAborted = false;
    std::optional<SelectionSnapshot> selection =
        CaptureSelection(sw, frame, targetPidl);
    if (!selection || selection->children.empty()) {
        if (g_unloading.load(std::memory_order_seq_cst) || !IsWindow(frame)) {
            if (outAborted)
                *outAborted = true;
            return selection;
        }
        Sleep(retryMs);
        if (g_unloading.load(std::memory_order_seq_cst) || !IsWindow(frame)) {
            if (outAborted)
                *outAborted = true;
            return selection;
        }
        auto late = CaptureSelection(sw, frame, targetPidl);
        if (late && !late->children.empty())
            selection = std::move(late);
        else if (!selection)
            selection = std::move(late);
    }
    return selection;
}

static bool ApplySelectionWithRetry(ComPtr<IShellWindows>& sw,
                                    HWND frame,
                                    HWND targetTab,
                                    const SelectionSnapshot& selection,
                                    DWORD timeoutMs = 1500,
                                    DWORD pollMs = 60) {
    if (selection.children.empty())
        return false;
    const ULONGLONG selDeadline = GetTickCount64() + timeoutMs;
    while (GetTickCount64() < selDeadline) {
        if (g_unloading.load(std::memory_order_seq_cst) ||
            !IsWindow(frame) || !IsWindow(targetTab) ||
            !HasWindowClass(targetTab, WC_SHELLTAB)) {
            break;
        }
        if (ApplySelectionToTab(sw, targetTab, selection))
            return true;
        Sleep(pollMs);
    }
    return false;
}

// ---------------------------------------------------------------------------
// Session persistence (rememberOpenTabs) — atomic UTF-8 tabs_session.txt
// ---------------------------------------------------------------------------
static constexpr size_t kMaxSavedTabs = 64;
static constexpr DWORD  kMaxSessionFileBytes = 1024 * 1024;  // 1 MiB
static constexpr size_t kMaxTrackedFrames = 32;
static constexpr size_t kMaxTrackedTabs = 128;

struct SessionSnapshot {
    std::vector<std::wstring> tabs;
    std::vector<HWND> tabHwnds;
    size_t activeIndex = 0;
    uint64_t gen = 0;
};

static SRWLOCK g_sessionLock = SRWLOCK_INIT;
static SRWLOCK g_fileWriteLock = SRWLOCK_INIT;

static std::atomic<bool>     g_sessionRestoreActive{false};
static std::atomic<long>     g_restoreActiveCount{0};
static std::atomic<bool>     g_sessionRestoredThisLaunch{false};
static std::atomic<HANDLE>   g_saveWakeEvent{nullptr};
static std::atomic<bool>     g_savePending{false};
static std::atomic<bool>     g_saveFlushNow{false};
static std::atomic<bool>     g_lastWindowClosingFlush{false};
static std::atomic<uint64_t> g_snapshotGenSeq{0};
static HANDLE                g_saveWorkerThread = nullptr;

// Protected by g_sessionLock (trivially destructible for safe timed-out unload)
static std::string*     g_lastSavedPayload = nullptr;
static uint64_t         g_lastSavedPayloadGen = 0;
static SessionSnapshot* g_cachedSnapshot = nullptr;
static HWND             g_closingFrames[kMaxTrackedFrames] = {};
static size_t           g_closingFrameCount = 0;
static HWND             g_destroyedTabs[kMaxTrackedTabs] = {};
static size_t           g_destroyedTabCount = 0;

// Protected by g_fileWriteLock
static uint64_t      g_lastWrittenGen = 0;
static volatile LONG g_tempFileSeq = 0;

static bool ContainsHwnd(const HWND* arr, size_t count, HWND hwnd) {
    for (size_t i = 0; i < count; ++i) {
        if (arr[i] == hwnd)
            return true;
    }
    return false;
}

static void AddTrackedHwnd(HWND* arr, size_t& count, size_t cap, HWND hwnd) {
    if (!hwnd)
        return;
    size_t dst = 0;
    for (size_t i = 0; i < count; ++i) {
        if (IsWindow(arr[i]))
            arr[dst++] = arr[i];
    }
    count = dst;
    if (ContainsHwnd(arr, count, hwnd))
        return;
    if (count < cap)
        arr[count++] = hwnd;
}

static void RemoveTrackedHwnd(HWND* arr, size_t& count, HWND hwnd) {
    size_t dst = 0;
    for (size_t i = 0; i < count; ++i) {
        if (arr[i] != hwnd)
            arr[dst++] = arr[i];
    }
    count = dst;
}

static void RequestSessionSave(bool flushNow = false) {
    if (!g_rememberOpenTabs.load(std::memory_order_relaxed) ||
        g_sessionRestoreActive.load(std::memory_order_relaxed) ||
        g_unloading.load(std::memory_order_relaxed)) {
        return;
    }
    HANDLE ev = g_saveWakeEvent.load(std::memory_order_acquire);
    if (!ev)
        return;
    g_savePending.store(true, std::memory_order_release);
    if (flushNow)
        g_saveFlushNow.store(true, std::memory_order_release);
    SetEvent(ev);
}

namespace SessionStore {

static bool GetSessionPaths(std::wstring& outDir, std::wstring& outFile) {
    WCHAR dir[MAX_PATH * 2] = {};
    const size_t len = Wh_GetModStoragePath(dir, ARRAYSIZE(dir));
    if (len == 0 || len >= ARRAYSIZE(dir))
        return false;
    outDir.assign(dir, len);
    if (outDir.back() != L'\\' && outDir.back() != L'/')
        outDir.push_back(L'\\');
    outFile = outDir + L"tabs_session.txt";
    return true;
}

static bool EnsureDirExists(const std::wstring& dir) {
    std::wstring trimmed = dir;
    while (trimmed.size() > 3 &&
           (trimmed.back() == L'\\' || trimmed.back() == L'/')) {
        trimmed.pop_back();
    }
    if (CreateDirectoryW(trimmed.c_str(), nullptr))
        return true;
    return GetLastError() == ERROR_ALREADY_EXISTS;
}

static bool HasLineBreakOrNul(const std::wstring& s) {
    for (WCHAR ch : s) {
        if (ch == L'\r' || ch == L'\n' || ch == L'\0')
            return true;
    }
    return false;
}

static bool EncodeUtf8Strict(const std::wstring& wide, std::string& outUtf8) {
    outUtf8.clear();
    if (wide.empty())
        return false;
    const int needed = WideCharToMultiByte(
        CP_UTF8, WC_ERR_INVALID_CHARS, wide.data(),
        static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0)
        return false;
    outUtf8.resize(static_cast<size_t>(needed));
    const int written = WideCharToMultiByte(
        CP_UTF8, WC_ERR_INVALID_CHARS, wide.data(),
        static_cast<int>(wide.size()), outUtf8.data(), needed, nullptr, nullptr);
    if (written != needed) {
        outUtf8.clear();
        return false;
    }
    return true;
}

static bool Serialize(const std::vector<std::wstring>& tabs,
                      size_t activeIndex,
                      std::string& outPayload) {
    outPayload.clear();
    std::vector<std::string> encoded;
    encoded.reserve(std::min(tabs.size(), kMaxSavedTabs));
    size_t mappedActive = 0;
    bool activeMapped = false;

    for (size_t i = 0; i < tabs.size() && encoded.size() < kMaxSavedTabs; ++i) {
        const std::wstring& path = tabs[i];
        if (path.empty() || HasLineBreakOrNul(path) || !IsRedirectablePath(path))
            continue;
        std::string utf8;
        if (!EncodeUtf8Strict(path, utf8))
            continue;
        if (i == activeIndex) {
            mappedActive = encoded.size();
            activeMapped = true;
        }
        encoded.push_back(std::move(utf8));
    }

    if (encoded.empty())
        return false;
    if (!activeMapped || mappedActive >= encoded.size())
        mappedActive = 0;

    outPayload = "v1\n";
    outPayload += std::to_string(mappedActive);
    outPayload.push_back('\n');
    for (const auto& line : encoded) {
        outPayload += line;
        outPayload.push_back('\n');
        if (outPayload.size() > kMaxSessionFileBytes) {
            outPayload.clear();
            return false;
        }
    }
    return true;
}

static bool ParseStrictUInt(const std::string& s, size_t& outVal) {
    outVal = 0;
    if (s.empty())
        return false;
    size_t val = 0;
    for (unsigned char c : s) {
        if (c < '0' || c > '9')
            return false;
        const size_t digit = static_cast<size_t>(c - '0');
        if (val > (SIZE_MAX - digit) / 10)
            return false;
        val = val * 10 + digit;
    }
    outVal = val;
    return true;
}

// Caller MUST hold g_fileWriteLock and MUST NOT hold g_sessionLock.
static bool WriteFileAtomic(const std::string& payload) {
    if (payload.empty() || payload.size() > kMaxSessionFileBytes)
        return false;

    std::wstring dir;
    std::wstring targetFile;
    if (!GetSessionPaths(dir, targetFile)) {
        Wh_Log(L"[SESSION] Wh_GetModStoragePath failed");
        return false;
    }
    if (!EnsureDirExists(dir)) {
        Wh_Log(L"[SESSION] CreateDirectoryW failed: %lu", GetLastError());
        return false;
    }

    const LONG seq = InterlockedIncrement(&g_tempFileSeq);
    WCHAR tempName[128] = {};
    swprintf_s(tempName, L"tabs_session.%lu.%lu.%ld.tmp",
               GetCurrentProcessId(), GetCurrentThreadId(), seq);
    const std::wstring tempFile = dir + tempName;

    HANDLE hFile = CreateFileW(tempFile.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        Wh_Log(L"[SESSION] CreateFileW(temp) failed: %lu", GetLastError());
        return false;
    }

    const DWORD totalBytes = static_cast<DWORD>(payload.size());
    DWORD bytesWritten = 0;
    BOOL writeOk = WriteFile(hFile, payload.data(), totalBytes, &bytesWritten,
                             nullptr) &&
                   bytesWritten == totalBytes;
    BOOL flushOk = writeOk ? FlushFileBuffers(hFile) : FALSE;
    const DWORD ioErr = (!writeOk || !flushOk) ? GetLastError() : ERROR_SUCCESS;

    if (hFile != INVALID_HANDLE_VALUE) {
        CloseHandle(hFile);
        hFile = INVALID_HANDLE_VALUE;
    }

    if (!writeOk || !flushOk) {
        DeleteFileW(tempFile.c_str());
        Wh_Log(L"[SESSION] Temp write/flush failed (write=%d flush=%d err=%lu)",
               writeOk ? 1 : 0, flushOk ? 1 : 0, ioErr);
        return false;
    }

    bool moved = false;
    DWORD lastErr = ERROR_SUCCESS;
    for (int attempt = 0; attempt < 4; ++attempt) {
        if (MoveFileExW(tempFile.c_str(), targetFile.c_str(),
                        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            moved = true;
            break;
        }
        lastErr = GetLastError();
        if (lastErr != ERROR_SHARING_VIOLATION &&
            lastErr != ERROR_ACCESS_DENIED) {
            break;
        }
        Sleep(25);
    }

    if (!moved) {
        DeleteFileW(tempFile.c_str());
        Wh_Log(L"[SESSION] MoveFileExW failed: %lu", lastErr);
        return false;
    }
    return true;
}

static bool Load(std::vector<std::wstring>& outTabs, size_t& outActiveIndex) {
    outTabs.clear();
    outActiveIndex = 0;

    std::wstring dir;
    std::wstring targetFile;
    if (!GetSessionPaths(dir, targetFile))
        return false;

    HANDLE hFile = CreateFileW(
        targetFile.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        const DWORD err = GetLastError();
        if (err != ERROR_FILE_NOT_FOUND && err != ERROR_PATH_NOT_FOUND)
            Wh_Log(L"[SESSION] Load open failed: %lu", err);
        return false;
    }

    LARGE_INTEGER fileSize{};
    if (!GetFileSizeEx(hFile, &fileSize) || fileSize.QuadPart <= 0 ||
        fileSize.QuadPart > kMaxSessionFileBytes) {
        Wh_Log(L"[SESSION] Load skipped: invalid size=%lld",
               static_cast<long long>(fileSize.QuadPart));
        CloseHandle(hFile);
        return false;
    }

    const DWORD toRead = static_cast<DWORD>(fileSize.QuadPart);
    std::string raw(toRead, '\0');
    DWORD bytesRead = 0;
    BOOL readOk = ReadFile(hFile, raw.data(), toRead, &bytesRead, nullptr);
    CloseHandle(hFile);
    if (!readOk || bytesRead != toRead) {
        Wh_Log(L"[SESSION] Load skipped: ReadFile failed (ok=%d read=%lu expected=%lu)",
               readOk ? 1 : 0, bytesRead, toRead);
        return false;
    }

    size_t pos = 0;
    if (raw.size() >= 3 &&
        static_cast<unsigned char>(raw[0]) == 0xEF &&
        static_cast<unsigned char>(raw[1]) == 0xBB &&
        static_cast<unsigned char>(raw[2]) == 0xBF) {
        pos = 3;
    }

    std::vector<std::string> lines;
    while (pos < raw.size()) {
        const size_t nl = raw.find('\n', pos);
        size_t end = (nl == std::string::npos) ? raw.size() : nl;
        size_t lineEnd = end;
        if (lineEnd > pos && raw[lineEnd - 1] == '\r')
            --lineEnd;
        lines.emplace_back(raw.data() + pos, lineEnd - pos);
        if (nl == std::string::npos)
            break;
        pos = nl + 1;
    }

    if (lines.size() < 3) {
        Wh_Log(L"[SESSION] Load skipped: too few lines (%zu)", lines.size());
        return false;
    }
    if (lines[0] != "v1") {
        Wh_Log(L"[SESSION] Load skipped: unknown version header");
        return false;
    }

    size_t parsedActive = 0;
    if (!ParseStrictUInt(lines[1], parsedActive)) {
        Wh_Log(L"[SESSION] Load skipped: invalid active index");
        return false;
    }

    for (size_t i = 2; i < lines.size() && outTabs.size() < kMaxSavedTabs; ++i) {
        const std::string& line = lines[i];
        if (line.empty())
            continue;
        const int wlen = MultiByteToWideChar(
            CP_UTF8, MB_ERR_INVALID_CHARS, line.data(),
            static_cast<int>(line.size()), nullptr, 0);
        if (wlen <= 0) {
            Wh_Log(L"[SESSION] Load skipped: invalid UTF-8 on line %zu", i + 1);
            outTabs.clear();
            return false;
        }
        std::wstring wide(static_cast<size_t>(wlen), L'\0');
        const int decoded = MultiByteToWideChar(
            CP_UTF8, MB_ERR_INVALID_CHARS, line.data(),
            static_cast<int>(line.size()), wide.data(), wlen);
        if (decoded != wlen) {
            Wh_Log(L"[SESSION] Load skipped: UTF-8 decode mismatch on line %zu",
                   i + 1);
            outTabs.clear();
            return false;
        }
        if (wide.find(L'\0') != std::wstring::npos) {
            Wh_Log(L"[SESSION] Load skipped: embedded NUL on line %zu", i + 1);
            outTabs.clear();
            return false;
        }
        if (wide.empty())
            continue;
        if (!IsRedirectablePath(wide))
            continue;
        outTabs.push_back(std::move(wide));
    }

    if (outTabs.empty())
        return false;
    if (parsedActive >= outTabs.size())
        parsedActive = 0;
    outActiveIndex = parsedActive;
    return true;
}

// Strict non-nested lock ordering:
//   g_sessionLock (read/compare, release)
//   -> g_fileWriteLock (gen check + atomic I/O, release)
//   -> g_sessionLock (update cached payload if newer, release)
static bool SaveSnapshot(const SessionSnapshot& snap) {
    if (snap.tabs.empty())
        return false;

    std::string payload;
    if (!Serialize(snap.tabs, snap.activeIndex, payload))
        return false;

    {
        SrwLockGuard sessionLock(&g_sessionLock);
        if (g_lastSavedPayload && *g_lastSavedPayload == payload)
            return true;
    }

    bool written = false;
    {
        SrwLockGuard fileLock(&g_fileWriteLock);
        if (snap.gen <= g_lastWrittenGen)
            return false;
        written = WriteFileAtomic(payload);
        if (written)
            g_lastWrittenGen = snap.gen;
    }

    if (written) {
        SrwLockGuard sessionLock(&g_sessionLock);
        if (snap.gen > g_lastSavedPayloadGen) {
            if (!g_lastSavedPayload)
                g_lastSavedPayload = new std::string();
            *g_lastSavedPayload = std::move(payload);
            g_lastSavedPayloadGen = snap.gen;
        }
    }
    return written;
}

static bool Clear() {
    g_savePending.store(false, std::memory_order_release);
    g_saveFlushNow.store(false, std::memory_order_release);
    g_lastWindowClosingFlush.store(false, std::memory_order_release);

    std::wstring dir, targetFile;
    bool deletedOrMissing = false;
    DWORD deleteErr = 0;
    if (GetSessionPaths(dir, targetFile)) {
        SrwLockGuard fileLock(&g_fileWriteLock);
        g_lastWrittenGen = g_snapshotGenSeq.fetch_add(1, std::memory_order_acq_rel) + 1;
        if (DeleteFileW(targetFile.c_str())) {
            deletedOrMissing = true;
        } else {
            deleteErr = GetLastError();
            if (deleteErr == ERROR_FILE_NOT_FOUND ||
                deleteErr == ERROR_PATH_NOT_FOUND) {
                deletedOrMissing = true;
            }
        }
    }

    {
        SrwLockGuard sessionLock(&g_sessionLock);
        if (g_lastSavedPayload)
            g_lastSavedPayload->clear();
        g_lastSavedPayloadGen = 0;
        if (g_cachedSnapshot) {
            g_cachedSnapshot->tabs.clear();
            g_cachedSnapshot->tabHwnds.clear();
            g_cachedSnapshot->activeIndex = 0;
            g_cachedSnapshot->gen = 0;
        }
    }

    if (deletedOrMissing) {
        Wh_Log(L"[SESSION] Cleared saved tabs cache");
    } else {
        Wh_Log(L"[SESSION] Clear saved tabs cache failed: err=%lu", deleteErr);
    }
    return deletedOrMissing;
}

}  // namespace SessionStore

static HWND FindRedirectableExplorer(ComPtr<IShellWindows>& sw,
                                     HWND exclude,
                                     HWND* outTabHwnd = nullptr,
                                     bool markEmpty = false) {
    if (outTabHwnd)
        *outTabHwnd = nullptr;
    std::vector<HWND> candidates;
    CollectExplorerCandidates(exclude, candidates);
    std::vector<HWND> emptyCandidates;
    for (HWND hwnd : candidates) {
        if (!IsWindow(hwnd))
            continue;
        HWND tabHwnd = nullptr;
        std::wstring loc = ShellWindowsApi::FindWindowPath(
            sw, hwnd, nullptr, outTabHwnd ? &tabHwnd : nullptr);
        if (!loc.empty()) {
            if (IsRedirectablePath(loc)) {
                UnmarkNonRedirectableFrame(hwnd);
                if (outTabHwnd)
                    *outTabHwnd = tabHwnd;
                return hwnd;
            }
            MarkNonRedirectableFrame(hwnd);
            Wh_Log(L"[NON-REDIR] mark frame=%p reason=path path=%s",
                   hwnd, loc.c_str());
        } else if (markEmpty) {
            emptyCandidates.push_back(hwnd);
        }
    }
    if (markEmpty) {
        for (HWND hwnd : emptyCandidates) {
            MarkNonRedirectableFrame(hwnd);
            Wh_Log(L"[NON-REDIR] mark frame=%p reason=empty_loc", hwnd);
        }
    }
    return nullptr;
}

static int CountShellTabs(HWND frame);
static bool QueryFrameTabOrder(HWND frame,
                               std::vector<HWND>& outTabs,
                               HWND& outActiveTab);

static bool ReorderSnapshotByVisualOrder(SessionSnapshot& snap,
                                         const std::vector<HWND>& orderedTabs,
                                         HWND activeTab) {
    if (snap.tabs.empty() || snap.tabs.size() != snap.tabHwnds.size() ||
        orderedTabs.empty()) {
        return false;
    }

    const size_t n = snap.tabs.size();
    std::vector<bool> used(n, false);
    std::vector<std::wstring> newTabs;
    std::vector<HWND> newHwnds;
    newTabs.reserve(n);
    newHwnds.reserve(n);

    for (HWND target : orderedTabs) {
        for (size_t i = 0; i < n; ++i) {
            if (!used[i] && snap.tabHwnds[i] == target) {
                used[i] = true;
                newTabs.push_back(snap.tabs[i]);
                newHwnds.push_back(snap.tabHwnds[i]);
                break;
            }
        }
    }
    for (size_t i = 0; i < n; ++i) {
        if (!used[i]) {
            newTabs.push_back(snap.tabs[i]);
            newHwnds.push_back(snap.tabHwnds[i]);
        }
    }

    size_t newActive = snap.activeIndex;
    if (activeTab) {
        for (size_t i = 0; i < newHwnds.size(); ++i) {
            if (newHwnds[i] == activeTab) {
                newActive = i;
                break;
            }
        }
    }
    if (newActive >= newTabs.size())
        newActive = 0;

    const bool changed = (newActive != snap.activeIndex) ||
                         (newHwnds != snap.tabHwnds) ||
                         (newTabs != snap.tabs);
    if (changed) {
        snap.tabs = std::move(newTabs);
        snap.tabHwnds = std::move(newHwnds);
        snap.activeIndex = newActive;
    }
    return changed;
}

static SessionSnapshot CaptureCurrentSession(ComPtr<IShellWindows>& sw) {
    SessionSnapshot snap;
    // Assign generation BEFORE COM enumeration so a stalled worker snapshot
    // cannot overtake a newer Wh_ModBeforeUninit() snapshot.
    snap.gen = g_snapshotGenSeq.fetch_add(1, std::memory_order_acq_rel) + 1;

    HWND closingCopy[kMaxTrackedFrames] = {};
    size_t closingCount = 0;
    HWND destroyedCopy[kMaxTrackedTabs] = {};
    size_t destroyedCount = 0;
    {
        SrwLockGuard lock(&g_sessionLock);
        closingCount = g_closingFrameCount;
        if (closingCount > 0)
            memcpy(closingCopy, g_closingFrames, closingCount * sizeof(HWND));
        destroyedCount = g_destroyedTabCount;
        if (destroyedCount > 0)
            memcpy(destroyedCopy, g_destroyedTabs, destroyedCount * sizeof(HWND));
    }

    const HWND primaryFrame = FindRedirectableExplorer(sw, nullptr);
    const HWND activeTab =
        primaryFrame ? FindWindowExW(primaryFrame, nullptr, WC_SHELLTAB, nullptr)
                     : nullptr;

    long count = 0;
    if (FAILED(ShellWindowsApi::GetCountWithRetry(sw, &count)))
        return snap;

    const size_t reserveCount =
        std::min(static_cast<size_t>(std::max(0L, count)), kMaxSavedTabs);
    snap.tabHwnds.reserve(reserveCount);
    snap.tabs.reserve(reserveCount);

    for (long i = 0; i < count && snap.tabs.size() < kMaxSavedTabs; ++i) {
        ComPtr<IDispatch> disp;
        if (FAILED(ShellWindowsApi::GetItemWithRetry(sw, i, disp)) || !disp)
            continue;

        std::wstring tabPath;
        HWND frameHwnd = nullptr;
        HWND tabHwnd = nullptr;
        if (!ShellWindowsApi::ReadTabLocation(disp.Get(), &tabPath, &frameHwnd,
                                              &tabHwnd)) {
            continue;
        }
        if (!frameHwnd || !tabHwnd)
            continue;
        if (!IsWindowVisible(frameHwnd) || IsHiddenRedirectWindow(frameHwnd))
            continue;
        if (ContainsHwnd(closingCopy, closingCount, frameHwnd))
            continue;
        if (ContainsHwnd(destroyedCopy, destroyedCount, tabHwnd))
            continue;
        if (tabPath.empty() || !IsRedirectablePath(tabPath))
            continue;

        if (activeTab && tabHwnd == activeTab)
            snap.activeIndex = snap.tabs.size();
        snap.tabHwnds.push_back(tabHwnd);
        snap.tabs.push_back(std::move(tabPath));
    }

    if (snap.activeIndex >= snap.tabs.size())
        snap.activeIndex = 0;

    if (primaryFrame && !snap.tabs.empty()) {
        std::vector<HWND> orderedTabs;
        HWND visualActive = nullptr;
        bool qOk = QueryFrameTabOrder(primaryFrame, orderedTabs, visualActive);
        bool changed = qOk && ReorderSnapshotByVisualOrder(snap, orderedTabs,
                                                           visualActive);
        Wh_Log(L"[TAB-ORDER] src=capture frame=%p ok=%d n=%zu active=%p activeIdx=%zu changed=%d tabs=%zu",
               primaryFrame, qOk ? 1 : 0, orderedTabs.size(), visualActive,
               snap.activeIndex, changed ? 1 : 0, snap.tabs.size());
    }
    return snap;
}

static void StoreCachedSnapshot(const SessionSnapshot& snap) {
    if (snap.tabs.empty())
        return;
    SrwLockGuard lock(&g_sessionLock);
    if (!g_cachedSnapshot)
        g_cachedSnapshot = new SessionSnapshot();
    if (snap.gen >= g_cachedSnapshot->gen)
        *g_cachedSnapshot = snap;
}

static SessionSnapshot CopyCachedSnapshot() {
    SrwLockGuard lock(&g_sessionLock);
    if (!g_cachedSnapshot)
        return {};
    return *g_cachedSnapshot;
}

static void LogSessionSnapshotTabs(const wchar_t* mode,
                                   const SessionSnapshot& snap) {
    for (size_t i = 0; i < snap.tabs.size(); ++i) {
        HWND tabHwnd = (i < snap.tabHwnds.size()) ? snap.tabHwnds[i] : nullptr;
        Wh_Log(L"[SESSION-TAB] mode=%s %zu/%zu%s tab=%p path=%s",
               mode, i + 1, snap.tabs.size(),
               (i == snap.activeIndex) ? L"*" : L"",
               tabHwnd, snap.tabs[i].c_str());
    }
}

static DWORD WINAPI SaveWorkerThread(LPVOID) {
    ComInitGuard com;
    if (!com.usable()) {
        Wh_Log(L"[SESSION] SaveWorkerThread CoInitializeEx failed: 0x%08lX",
               static_cast<unsigned long>(com.hr));
        return 1;
    }

    ComPtr<IShellWindows> sw;
    for (;;) {
        HANDLE ev = g_saveWakeEvent.load(std::memory_order_acquire);
        if (!ev)
            break;

        // Step 1: wait indefinitely for wake
        DWORD wr = WaitForSingleObject(ev, INFINITE);
        if (wr != WAIT_OBJECT_0)
            break;

        // Step 2: ResetEvent first, check unload, consume flags
        ResetEvent(ev);
        if (g_unloading.load(std::memory_order_seq_cst))
            break;

        bool pending = g_savePending.exchange(false, std::memory_order_acq_rel);
        bool flushNow = g_saveFlushNow.exchange(false, std::memory_order_acq_rel);
        bool lastWinFlush =
            g_lastWindowClosingFlush.exchange(false, std::memory_order_acq_rel);
        if (!pending && !flushNow)
            continue;

        // Steps 3-5 loop (re-enters step 3 when a wake arrives during 1500ms wait)
        bool exitWorker = false;
        for (;;) {
            // Step 3: 150ms coalesce (skipped when flushNow is true)
            while (!flushNow) {
                DWORD cwr = WaitForSingleObject(ev, 150);
                if (cwr == WAIT_OBJECT_0) {
                    ResetEvent(ev);
                    if (g_unloading.load(std::memory_order_seq_cst)) {
                        exitWorker = true;
                        break;
                    }
                    pending |= g_savePending.exchange(false, std::memory_order_acq_rel);
                    flushNow |= g_saveFlushNow.exchange(false, std::memory_order_acq_rel);
                    lastWinFlush |= g_lastWindowClosingFlush.exchange(false, std::memory_order_acq_rel);
                    continue;
                }
                break;  // WAIT_TIMEOUT
            }
            if (exitWorker || g_unloading.load(std::memory_order_seq_cst)) {
                exitWorker = true;
                break;
            }

            // Skip dead COM capture when the last Explorer window is closing
            if (flushNow && lastWinFlush) {
                SessionSnapshot toWrite = CopyCachedSnapshot();
                if (!toWrite.tabs.empty()) {
                    uint64_t tWriteStart = NowQpc();
                    bool saved = SessionStore::SaveSnapshot(toWrite);
                    Wh_Log(L"[SESSION-SAVE] mode=flush_cached tabs=%zu activeIdx=%zu cap=0.00ms write=%.2fms saved=%d",
                           toWrite.tabs.size(), toWrite.activeIndex,
                           QpcDeltaMs(tWriteStart, NowQpc()), saved ? 1 : 0);
                    LogSessionSnapshotTabs(L"flush_cached", toWrite);
                }
                break;  // Back to step 1
            }

            // Lock-free COM snapshot excluding closingFrames / destroyedTabs
            uint64_t tCapStart = NowQpc();
            SessionSnapshot fresh = CaptureCurrentSession(sw);
            double capMs = QpcDeltaMs(tCapStart, NowQpc());
            if (!fresh.tabs.empty())
                StoreCachedSnapshot(fresh);

            // Step 4: immediate flush
            if (flushNow) {
                SessionSnapshot toWrite =
                    !fresh.tabs.empty() ? std::move(fresh) : CopyCachedSnapshot();
                if (!toWrite.tabs.empty()) {
                    uint64_t tWriteStart = NowQpc();
                    bool saved = SessionStore::SaveSnapshot(toWrite);
                    Wh_Log(L"[SESSION-SAVE] mode=flush tabs=%zu activeIdx=%zu cap=%.2fms write=%.2fms saved=%d",
                           toWrite.tabs.size(), toWrite.activeIndex, capMs,
                           QpcDeltaMs(tWriteStart, NowQpc()), saved ? 1 : 0);
                    LogSessionSnapshotTabs(L"flush", toWrite);
                }
                break;  // Back to step 1
            }

            // Step 5: 1,500ms debounce wait
            const ULONGLONG debounceDeadline = GetTickCount64() + 1500;
            bool reenterStep3 = false;
            for (;;) {
                const ULONGLONG now = GetTickCount64();
                const DWORD remain =
                    (now < debounceDeadline)
                        ? static_cast<DWORD>(debounceDeadline - now)
                        : 0;
                DWORD dwr = WaitForSingleObject(ev, remain);
                if (dwr == WAIT_TIMEOUT) {
                    SessionSnapshot toWrite = CopyCachedSnapshot();
                    if (!toWrite.tabs.empty()) {
                        uint64_t tWriteStart = NowQpc();
                        bool saved = SessionStore::SaveSnapshot(toWrite);
                        Wh_Log(L"[SESSION-SAVE] mode=debounce tabs=%zu activeIdx=%zu cap=%.2fms write=%.2fms saved=%d",
                               toWrite.tabs.size(), toWrite.activeIndex, capMs,
                               QpcDeltaMs(tWriteStart, NowQpc()), saved ? 1 : 0);
                        LogSessionSnapshotTabs(L"debounce", toWrite);
                    }
                    break;  // Back to step 1
                }
                if (dwr == WAIT_OBJECT_0) {
                    ResetEvent(ev);
                    if (g_unloading.load(std::memory_order_seq_cst)) {
                        exitWorker = true;
                        break;
                    }
                    pending |= g_savePending.exchange(false, std::memory_order_acq_rel);
                    flushNow |= g_saveFlushNow.exchange(false, std::memory_order_acq_rel);
                    lastWinFlush |= g_lastWindowClosingFlush.exchange(false, std::memory_order_acq_rel);
                    if (flushNow || pending) {
                        reenterStep3 = true;
                        break;
                    }
                    continue;
                }
                exitWorker = true;
                break;
            }
            if (exitWorker)
                break;
            if (!reenterStep3)
                break;  // Back to step 1
        }
        if (exitWorker)
            break;
    }
    return 0;
}

static void EnsureSaveWorkerStarted() {
    if (!IsPrimaryShellProcess())
        return;
    SrwLockGuard lock(&g_sessionLock);
    if (g_unloading.load(std::memory_order_seq_cst))
        return;
    if (g_saveWorkerThread != nullptr)
        return;
    HANDLE ev = g_saveWakeEvent.load(std::memory_order_relaxed);
    if (!ev) {
        ev = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!ev) {
            Wh_Log(L"[SESSION] CreateEventW failed: %lu", GetLastError());
            return;
        }
        g_saveWakeEvent.store(ev, std::memory_order_release);
    }
    HANDLE hThread = CreateThread(nullptr, 0, SaveWorkerThread, nullptr, 0, nullptr);
    if (hThread) {
        g_saveWorkerThread = hThread;
    } else {
        Wh_Log(L"[SESSION] CreateThread(SaveWorkerThread) failed: %lu",
               GetLastError());
    }
}

static LRESULT CALLBACK FrameSubclassProc(HWND hWnd,
                                          UINT uMsg,
                                          WPARAM wParam,
                                          LPARAM lParam,
                                          DWORD_PTR) {
    if (uMsg == WM_NCDESTROY) {
        Wh_Log(L"[FRAME-DESTROY] hwnd=%p", hWnd);
        UnmarkNonRedirectableFrame(hWnd);
        SrwLockGuard lock(&g_sessionLock);
        RemoveTrackedHwnd(g_closingFrames, g_closingFrameCount, hWnd);
    } else if (uMsg == WM_SHOWWINDOW) {
        Wh_Log(L"[FRAME-SHOW] hwnd=%p show=%d status=%ld vis=%d tabs=%d",
               hWnd, wParam ? 1 : 0, static_cast<long>(lParam),
               IsWindowVisible(hWnd) ? 1 : 0, CountShellTabs(hWnd));
    } else if (uMsg == WM_PARENTNOTIFY &&
               IsPrimaryShellProcess() &&
               g_rememberOpenTabs.load(std::memory_order_relaxed)) {
        const UINT event = LOWORD(wParam);
        if (event == WM_CREATE || event == WM_DESTROY) {
            HWND child = reinterpret_cast<HWND>(lParam);
            if (child && HasWindowClass(child, WC_SHELLTAB)) {
                if (event == WM_CREATE) {
                    {
                        SrwLockGuard lock(&g_sessionLock);
                        RemoveTrackedHwnd(g_destroyedTabs, g_destroyedTabCount,
                                          child);
                    }
                    RequestSessionSave(false);
                } else {
                    bool shouldFlush = false;
                    {
                        SrwLockGuard lock(&g_sessionLock);
                        if (!ContainsHwnd(g_closingFrames, g_closingFrameCount,
                                          hWnd)) {
                            AddTrackedHwnd(g_destroyedTabs, g_destroyedTabCount,
                                           kMaxTrackedTabs, child);
                            shouldFlush = true;
                        }
                    }
                    if (shouldFlush)
                        RequestSessionSave(true);
                }
            }
        }
    } else if (uMsg == WM_CLOSE &&
               IsPrimaryShellProcess() &&
               g_rememberOpenTabs.load(std::memory_order_relaxed)) {
        if (!IsHiddenRedirectWindow(hWnd)) {
            std::vector<HWND> orderedTabs;
            HWND visualActive = nullptr;
            HWND otherFrame = FindExistingExplorer(hWnd);
            const bool isLastFrame = (otherFrame == nullptr);
            bool qOk = false;
            if (isLastFrame && !g_sessionRestoreActive.load(std::memory_order_relaxed))
                qOk = QueryFrameTabOrder(hWnd, orderedTabs, visualActive);

            bool changed = false;
            size_t cachedTabs = 0;
            size_t activeIdx = 0;
            {
                SrwLockGuard lock(&g_sessionLock);
                AddTrackedHwnd(g_closingFrames, g_closingFrameCount,
                               kMaxTrackedFrames, hWnd);
                if (g_cachedSnapshot) {
                    cachedTabs = g_cachedSnapshot->tabs.size();
                    if (isLastFrame && !orderedTabs.empty() &&
                        ReorderSnapshotByVisualOrder(*g_cachedSnapshot, orderedTabs,
                                                     visualActive)) {
                        changed = true;
                        g_cachedSnapshot->gen =
                            g_snapshotGenSeq.fetch_add(1, std::memory_order_acq_rel) + 1;
                    }
                    activeIdx = g_cachedSnapshot->activeIndex;
                }
            }
            Wh_Log(L"[CLOSE] frame=%p isLast=%d other=%p qOk=%d n=%zu active=%p cachedTabs=%zu activeIdx=%zu changed=%d",
                   hWnd, isLastFrame ? 1 : 0, otherFrame, qOk ? 1 : 0,
                   orderedTabs.size(), visualActive, cachedTabs, activeIdx,
                   changed ? 1 : 0);
            if (qOk && !orderedTabs.empty()) {
                for (size_t i = 0; i < orderedTabs.size(); ++i) {
                    Wh_Log(L"[CLOSE-ORDER] %zu/%zu%s tab=%p",
                           i + 1, orderedTabs.size(),
                           (orderedTabs[i] == visualActive) ? L"*" : L"",
                           orderedTabs[i]);
                }
            }
            if (isLastFrame) {
                g_sessionRestoredThisLaunch.store(false,
                                                  std::memory_order_seq_cst);
                g_lastWindowClosingFlush.store(true, std::memory_order_release);
                RequestSessionSave(true);
            } else {
                RequestSessionSave(false);
            }
        } else {
            Wh_Log(L"[CLOSE-SKIP] frame=%p reason=hidden_redirect", hWnd);
        }
    } else if (uMsg == WM_CLOSE) {
        Wh_Log(L"[CLOSE-SKIP] frame=%p primary=%d remember=%d",
               hWnd, IsPrimaryShellProcess() ? 1 : 0,
               g_rememberOpenTabs.load(std::memory_order_relaxed) ? 1 : 0);
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

static void EnsureFrameSubclassed(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || !IsPrimaryShellProcess() ||
        !g_rememberOpenTabs.load(std::memory_order_relaxed) ||
        g_unloading.load(std::memory_order_seq_cst)) {
        return;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId())
        return;
    if (!HasWindowClass(hwnd, WC_CABINET))
        return;
    WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, FrameSubclassProc, 0);
}

static BOOL CALLBACK SubclassExistingFramesProc(HWND hwnd, LPARAM) {
    if (!IsWindowVisible(hwnd) || IsHiddenRedirectWindow(hwnd))
        return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() && HasWindowClass(hwnd, WC_CABINET)) {
        SetFrameState(hwnd, FRAME_STATE_HANDLED);
        EnsureFrameSubclassed(hwnd);
    }
    return TRUE;
}

static void SubclassExistingExplorerFrames() {
    EnumWindows(SubclassExistingFramesProc, 0);
}

static BOOL CALLBACK RemoveFrameSubclassProc(HWND hwnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() && HasWindowClass(hwnd, WC_CABINET)) {
        const FrameState state = GetFrameState(hwnd);
        if (state == FRAME_STATE_AWAIT_RESTORE ||
            state == FRAME_STATE_AWAIT_REDIRECT) {
            Wh_Log(L"[UNINIT-PROP] hwnd=%p state=%u",
                   hwnd, static_cast<unsigned>(state));
        }
        SetFrameState(hwnd, FRAME_STATE_UNSEEN);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, FrameSubclassProc);
    }
    return TRUE;
}

// MUST be called with zero locks held (RemoveWindowSubclassFromAnyThread uses SendMessage).
static void RemoveAllFrameSubclasses() {
    EnumWindows(RemoveFrameSubclassProc, 0);
}

struct RestoreActiveGuard {
    bool callSaveAfterClear = false;
    RestoreActiveGuard() {
        g_restoreActiveCount.fetch_add(1, std::memory_order_seq_cst);
    }
    ~RestoreActiveGuard() {
        long prev = g_restoreActiveCount.fetch_sub(1, std::memory_order_seq_cst);
        if (prev == 1) {
            g_sessionRestoreActive.store(false, std::memory_order_seq_cst);
            if (callSaveAfterClear)
                RequestSessionSave(false);
        }
    }
    RestoreActiveGuard(const RestoreActiveGuard&) = delete;
    RestoreActiveGuard& operator=(const RestoreActiveGuard&) = delete;
};

struct RestoreInfo {
    HWND     firstFrame;
    uint64_t tHookEnter;
    double   findMs;
    double   createMs;
    uint64_t tSpawn;
};

static DWORD WINAPI RestoreSessionThread(LPVOID param);

static void MaybeStartSessionRestore(HWND frame,
                                     uint64_t tHookEnter,
                                     double findMs,
                                     double createMs) {
    if (!frame || !IsPrimaryShellProcess() ||
        !g_rememberOpenTabs.load(std::memory_order_relaxed) ||
        g_unloading.load(std::memory_order_seq_cst)) {
        return;
    }
    if (g_sessionRestoredThisLaunch.exchange(
            true, std::memory_order_seq_cst) != false) {
        return;
    }
    g_sessionRestoreActive.store(true, std::memory_order_seq_cst);
    auto* rinfo = new RestoreInfo{frame, tHookEnter, findMs, createMs, NowQpc()};
    if (!SpawnTrackedWorker(RestoreSessionThread, rinfo)) {
        delete rinfo;
        g_sessionRestoreActive.store(false, std::memory_order_seq_cst);
        g_sessionRestoredThisLaunch.store(false, std::memory_order_seq_cst);
    }
}

static DWORD WINAPI RestoreSessionThread(LPVOID param) {
    RestoreActiveGuard restoreGuard;
    auto* info = static_cast<RestoreInfo*>(param);
    HWND firstFrame = info->firstFrame;
    uint64_t tHookEnter = info->tHookEnter;
    double findMs = info->findMs;
    double createMs = info->createMs;
    uint64_t tSpawn = info->tSpawn;
    delete info;

    uint64_t tThreadStart = NowQpc();
    double tSpawnMs = QpcDeltaMs(tSpawn, tThreadStart);

    uint64_t tCoStart = NowQpc();
    ComInitGuard com;
    double coinitMs = QpcDeltaMs(tCoStart, NowQpc());
    if (!com.usable()) {
        Wh_Log(L"[RESTORE-PERF] aborted=com_init find=%.2fms create=%.2fms tspawn=%.2fms coinit=%.2fms",
               findMs, createMs, tSpawnMs, coinitMs);
        return 1;
    }

    uint64_t tLoadStart = NowQpc();
    std::vector<std::wstring> savedTabs;
    size_t savedActiveIndex = 0;
    bool loaded = SessionStore::Load(savedTabs, savedActiveIndex);
    double loadMs = QpcDeltaMs(tLoadStart, NowQpc());
    if (!loaded || savedTabs.empty()) {
        Wh_Log(L"[RESTORE-PERF] skipped=empty_or_invalid load=%.2fms find=%.2fms create=%.2fms tspawn=%.2fms",
               loadMs, findMs, createMs, tSpawnMs);
        return 0;
    }

    uint64_t tConnStart = NowQpc();
    ComPtr<IShellWindows> sw = ShellWindowsApi::Connect();
    double connMs = QpcDeltaMs(tConnStart, NowQpc());

    uint64_t tWaitRegStart = NowQpc();
    int waitRegAttempts = 0;
    std::wstring initialPath;
    OwnedPidl initialPidl;
    HWND initialTabHwnd = nullptr;
    const ULONGLONG waitRegDeadline = GetTickCount64() + 3000;
    while (GetTickCount64() < waitRegDeadline && IsWindow(firstFrame)) {
        if (g_unloading.load(std::memory_order_seq_cst))
            return 0;
        waitRegAttempts++;
        initialPath = ShellWindowsApi::FindWindowPath(sw, firstFrame,
                                                      &initialPidl,
                                                      &initialTabHwnd);
        if (!initialPath.empty())
            break;
        Sleep(15);
    }
    double waitRegMs = QpcDeltaMs(tWaitRegStart, NowQpc());

    if (g_unloading.load(std::memory_order_seq_cst) ||
        !IsWindow(firstFrame) ||
        initialPath.empty() ||
        !IsRedirectablePath(initialPath)) {
        Wh_Log(L"[RESTORE-PERF] aborted=bad_initial find=%.2fms create=%.2fms load=%.2fms conn=%.2fms wait_reg=%.2fms(n=%d) initial=%s",
               findMs, createMs, loadMs, connMs, waitRegMs, waitRegAttempts,
               initialPath.c_str());
        g_sessionRestoredThisLaunch.store(false, std::memory_order_seq_cst);
        return 0;
    }

    const std::wstring initialNorm = NormalizeFolderPath(initialPath);
    // If the launched folder exists at saved index > 0, navigate tab 0 to
    // savedTabs[0] first so the entire session restores in exact saved order.
    bool initialInSavedAfterFirst = false;
    const std::wstring firstSavedNorm = NormalizeFolderPath(savedTabs[0]);
    if (_wcsicmp(initialNorm.c_str(), firstSavedNorm.c_str()) != 0) {
        for (size_t i = 1; i < savedTabs.size(); ++i) {
            if (_wcsicmp(NormalizeFolderPath(savedTabs[i]).c_str(),
                         initialNorm.c_str()) == 0) {
                initialInSavedAfterFirst = true;
                break;
            }
        }
    }

    HWND activeTargetTab = nullptr;
    HWND initialMatchTab = nullptr;
    std::optional<SelectionSnapshot> initialSelection;
    bool reusedInitialAsFirst = false;
    size_t skippedCount = 0;
    size_t restoredCount = 0;
    size_t failedCount = 0;
    uint64_t tLoopStart = NowQpc();

    Wh_Log(L"[RESTORE-INIT] inSavedAfterFirst=%d saved0=%s initial=%s activeIdx=%zu saved=%zu",
           initialInSavedAfterFirst ? 1 : 0, savedTabs[0].c_str(),
           initialPath.c_str(), savedActiveIndex, savedTabs.size());

    if (initialInSavedAfterFirst && initialTabHwnd != nullptr &&
        !g_unloading.load(std::memory_order_seq_cst) && IsWindow(firstFrame)) {
        if (!IsHomePath(initialPath))
            initialSelection = CaptureSelectionWithRetry(sw, firstFrame, initialPidl.get());
        uint64_t tNav0 = NowQpc();
        if (ShellWindowsApi::NavigateTabByHwnd(sw, initialTabHwnd,
                                               savedTabs[0])) {
            reusedInitialAsFirst = true;
            restoredCount++;
            if (savedActiveIndex == 0)
                activeTargetTab = initialTabHwnd;
            Wh_Log(L"[RESTORE-TAB 1/%zu] type=nav_initial ok=1 total=%.2fms | tab=%p | path=%s",
                   savedTabs.size(), QpcDeltaMs(tNav0, NowQpc()),
                   initialTabHwnd, savedTabs[0].c_str());
        } else {
            Wh_Log(L"[RESTORE-TAB 1/%zu] type=nav_initial ok=0 total=%.2fms | tab=%p | path=%s",
                   savedTabs.size(), QpcDeltaMs(tNav0, NowQpc()),
                   initialTabHwnd, savedTabs[0].c_str());
        }
    }

    for (size_t i = reusedInitialAsFirst ? 1 : 0; i < savedTabs.size(); ++i) {
        if (g_unloading.load(std::memory_order_seq_cst) || !IsWindow(firstFrame))
            break;

        uint64_t tTabStart = NowQpc();
        const std::wstring savedNorm = NormalizeFolderPath(savedTabs[i]);
        if (!reusedInitialAsFirst &&
            _wcsicmp(savedNorm.c_str(), initialNorm.c_str()) == 0) {
            if (i == savedActiveIndex)
                activeTargetTab = initialTabHwnd;
            skippedCount++;
            Wh_Log(L"[RESTORE-TAB %zu/%zu] type=skip_initial total=%.2fms | path=%s",
                   i + 1, savedTabs.size(), QpcDeltaMs(tTabStart, NowQpc()),
                   savedTabs[i].c_str());
            continue;
        }

        uint64_t tLockStart = NowQpc();
        SrwLockGuard tabLock(&g_tabCreateLock);
        double lockMs = QpcDeltaMs(tLockStart, NowQpc());
        if (g_unloading.load(std::memory_order_seq_cst) || !IsWindow(firstFrame))
            break;

        HWND shellTab = FindWindowExW(firstFrame, nullptr, WC_SHELLTAB, nullptr);
        if (!shellTab)
            break;

        uint64_t tSnapStart = NowQpc();
        std::vector<HWND> existingTabs =
            ShellWindowsApi::SnapshotWindowTabs(firstFrame);
        double snapMs = QpcDeltaMs(tSnapStart, NowQpc());

        PostMessageW(shellTab, WM_COMMAND, CMD_NEW_TAB, 0);

        HWND createdTabHwnd = nullptr;
        int pollAttempts = 0;
        double sleepWaitMs = 0.0;
        double navCallMs = 0.0;
        bool isHome = IsHomePath(savedTabs[i]);
        bool ok = false;
        const ULONGLONG tabDeadline = GetTickCount64() + 3000;
        if (isHome) {
            bool viewReady = false;
            while (GetTickCount64() < tabDeadline) {
                if (g_unloading.load(std::memory_order_seq_cst) ||
                    !IsWindow(firstFrame)) {
                    break;
                }
                uint64_t tSl = NowQpc();
                Sleep(20);
                sleepWaitMs += QpcDeltaMs(tSl, NowQpc());
                if (g_unloading.load(std::memory_order_seq_cst) ||
                    !IsWindow(firstFrame)) {
                    break;
                }
                pollAttempts++;
                if (!createdTabHwnd) {
                    std::vector<HWND> currentTabs =
                        ShellWindowsApi::SnapshotWindowTabs(firstFrame);
                    for (HWND t : currentTabs) {
                        if (std::find(existingTabs.begin(), existingTabs.end(), t) ==
                            existingTabs.end()) {
                            createdTabHwnd = t;
                            break;
                        }
                    }
                }
                if (createdTabHwnd) {
                    uint64_t tView = NowQpc();
                    ComPtr<IShellView> view;
                    viewReady = ShellWindowsApi::FindTabViewByHwnd(
                        sw, createdTabHwnd, view);
                    navCallMs += QpcDeltaMs(tView, NowQpc());
                    if (viewReady) {
                        ok = true;
                        break;
                    }
                }
            }
        } else {
            while (GetTickCount64() < tabDeadline) {
                if (g_unloading.load(std::memory_order_seq_cst) ||
                    !IsWindow(firstFrame)) {
                    break;
                }
                uint64_t tSl = NowQpc();
                Sleep(20);
                sleepWaitMs += QpcDeltaMs(tSl, NowQpc());
                if (g_unloading.load(std::memory_order_seq_cst) ||
                    !IsWindow(firstFrame)) {
                    break;
                }
                pollAttempts++;
                uint64_t tNav = NowQpc();
                ok = ShellWindowsApi::NavigateNewTab(sw, firstFrame, savedTabs[i],
                                                     existingTabs,
                                                     &createdTabHwnd);
                navCallMs += QpcDeltaMs(tNav, NowQpc());
                if (ok)
                    break;
            }
        }

        if (ok)
            restoredCount++;
        else
            failedCount++;

        if (i == savedActiveIndex && createdTabHwnd)
            activeTargetTab = createdTabHwnd;
        if (reusedInitialAsFirst && !initialMatchTab && createdTabHwnd &&
            _wcsicmp(savedNorm.c_str(), initialNorm.c_str()) == 0) {
            initialMatchTab = createdTabHwnd;
        }

        Wh_Log(L"[RESTORE-TAB %zu/%zu] type=%s ok=%d total=%.2fms | lock=%.2fms snap=%.2fms sleep=%.2fms nav=%.2fms n=%d | tab=%p | path=%s",
               i + 1, savedTabs.size(), isHome ? L"home" : L"nav", ok ? 1 : 0,
               QpcDeltaMs(tTabStart, NowQpc()), lockMs, snapMs, sleepWaitMs,
               navCallMs, pollAttempts, createdTabHwnd, savedTabs[i].c_str());
    }
    double loopMs = QpcDeltaMs(tLoopStart, NowQpc());

    uint64_t tActStart = NowQpc();
    bool actOk = false;
    if (!g_unloading.load(std::memory_order_seq_cst) && IsWindow(firstFrame)) {
        if (reusedInitialAsFirst) {
            if (!IsHomePath(initialPath) && initialMatchTab != nullptr) {
                actOk = ActivateShellTab(initialMatchTab);
            } else {
                HWND target = g_focusLastTabOnWinE.load(std::memory_order_relaxed)
                                  ? activeTargetTab
                                  : initialMatchTab;
                if (target != nullptr)
                    actOk = ActivateShellTab(target);
            }
        } else if (IsHomePath(initialPath)) {
            HWND target = g_focusLastTabOnWinE.load(std::memory_order_relaxed)
                              ? activeTargetTab
                              : initialTabHwnd;
            if (target != nullptr)
                actOk = ActivateShellTab(target);
        } else if (!IsHomePath(initialPath) && initialTabHwnd != nullptr) {
            actOk = ActivateShellTab(initialTabHwnd);
        }
    }
    double actMs = QpcDeltaMs(tActStart, NowQpc());
    bool selApplied = false;
    if (reusedInitialAsFirst && initialMatchTab != nullptr &&
        initialSelection) {
        selApplied = ApplySelectionWithRetry(sw, firstFrame, initialMatchTab,
                                             *initialSelection);
    }
    double totalMs = QpcDeltaMs(tHookEnter, NowQpc());

    restoreGuard.callSaveAfterClear = true;
    HWND finalActiveTab =
        IsWindow(firstFrame)
            ? FindWindowExW(firstFrame, nullptr, WC_SHELLTAB, nullptr)
            : nullptr;
    WCHAR frameTitle[128] = {};
    if (IsWindow(firstFrame)) {
        DWORD_PTR copied = 0;
        SendMessageTimeoutW(firstFrame, WM_GETTEXT, ARRAYSIZE(frameTitle),
                            reinterpret_cast<LPARAM>(frameTitle),
                            SMTO_ABORTIFHUNG, 200, &copied);
    }
    Wh_Log(L"[RESTORE-PERF] total=%.2fms | find=%.2fms create=%.2fms tspawn=%.2fms coinit=%.2fms load=%.2fms conn=%.2fms wait_reg=%.2fms(n=%d) loop=%.2fms activate=%.2fms(ok=%d) sel=%d | saved=%zu restored=%zu skipped=%zu failed=%zu activeIdx=%zu | tabs=%d finalActive=%p title='%s' | initial=%s",
           totalMs, findMs, createMs, tSpawnMs, coinitMs, loadMs, connMs,
           waitRegMs, waitRegAttempts, loopMs, actMs, actOk ? 1 : 0,
           selApplied ? 1 : 0, savedTabs.size(), restoredCount, skippedCount,
           failedCount, savedActiveIndex,
           IsWindow(firstFrame) ? CountShellTabs(firstFrame) : -1,
           finalActiveTab, frameTitle, initialPath.c_str());
    return 0;
}

// ---------------------------------------------------------------------------
// Redirect thread: close new window → dedup or create tab → navigate
// ---------------------------------------------------------------------------
static DWORD WINAPI RedirectThread(LPVOID param) {
    auto* info          = static_cast<RedirectInfo*>(param);
    HWND     newWnd     = info->newWindow;
    HWND     primary    = info->primaryWindow;
    uint64_t seq        = info->seq;
    uint64_t tHookEnter = info->tHookEnter;
    double   findMs     = info->findExistingMs;
    double   createMs   = info->createWndMs;
    bool     ctrlHeld   = info->ctrlHeld;
    delete info;

    // ComInitGuard must be declared before sw so the proxy releases before CoUninitialize.
    ComInitGuard com;
    if (!com.usable()) {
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
        return 0;
    }

    if (path.empty()) {
        Wh_Log(L"[REDIRECT #%llu] ABORT(no_path) total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d)",
               static_cast<unsigned long long>(seq),
               QpcDeltaMs(tHookEnter, NowQpc()),
               findMs, createMs, waitPathMs, pathAttempts);
        AbortRedirect(newWnd);
        return 0;
    }

    // Don't redirect Control Panel or other special shell windows
    if (!IsRedirectablePath(path)) {
        MarkNonRedirectableFrame(newWnd);
        Wh_Log(L"[REDIRECT #%llu] Non-redirectable path: %s",
               static_cast<unsigned long long>(seq), path.c_str());
        AbortRedirect(newWnd);
        return 0;
    }
    UnmarkNonRedirectableFrame(newWnd);

    // Verify primary is alive and redirectable (not Control Panel / special shell window).
    bool primaryValid = false;
    if (primary && IsWindow(primary) && primary != newWnd) {
        std::wstring primaryPath = ShellWindowsApi::FindWindowPath(sw, primary);
        if (!primaryPath.empty()) {
            if (IsRedirectablePath(primaryPath)) {
                UnmarkNonRedirectableFrame(primary);
                primaryValid = true;
            } else {
                MarkNonRedirectableFrame(primary);
            }
        }
    }
    if (!primaryValid)
        primary = FindRedirectableExplorer(sw, newWnd, nullptr, true);

    if (!primary || !IsWindow(primary) || newWnd == primary) {
        // Only non-redirectable frames (e.g. Control Panel) were open; promote
        // newWnd as the first redirectable Explorer window.
        EnsureFrameSubclassed(newWnd);
        AbortRedirect(newWnd);
        MaybeStartSessionRestore(newWnd, tHookEnter, findMs, createMs);
        Wh_Log(L"[REDIRECT #%llu] promoted_first_window=1 total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d) | path=%s",
               static_cast<unsigned long long>(seq),
               QpcDeltaMs(tHookEnter, NowQpc()),
               findMs, createMs, waitPathMs, pathAttempts,
               path.c_str());
        return 0;
    }

    // Capture selection from newWnd before closing it (non-Home folders only)
    std::optional<SelectionSnapshot> selection;
    if (IsHomePath(path)) {
        if (g_deduplicateHomeTab.load(std::memory_order_relaxed) && !ctrlHeld) {
            HWND homeTab = ShellWindowsApi::FindTabByPath(
                sw, kHomeCLSID, targetPidl.get(), newWnd);
            if (homeTab) {
                HWND targetFrame = GetAncestor(homeTab, GA_ROOT);
                if (targetFrame && targetFrame != newWnd &&
                    IsWindow(targetFrame)) {
                    if (g_unloading.load(std::memory_order_seq_cst)) {
                        AbortRedirect(newWnd);
                        return 0;
                    }
                    if (ActivateShellTab(homeTab)) {
                        if (g_unloading.load(std::memory_order_seq_cst)) {
                            AbortRedirect(newWnd);
                            return 0;
                        }
                        PostMessageW(newWnd, WM_CLOSE, 0, 0);
                        InterlockedCompareExchangePointer(
                            &g_lastHiddenRedirectWindow, nullptr, newWnd);
                        FocusExplorerFrame(targetFrame, true);
                        Wh_Log(L"[REDIRECT #%llu] dedup_home=1 total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d)",
                               static_cast<unsigned long long>(seq),
                               QpcDeltaMs(tHookEnter, NowQpc()),
                               findMs, createMs, waitPathMs, pathAttempts);
                        return 0;
                    }
                }
            }
        }
    } else {
        bool captureAborted = false;
        selection = CaptureSelectionWithRetry(sw, newWnd, targetPidl.get(), 50,
                                              &captureAborted);
        if (captureAborted && g_unloading.load(std::memory_order_seq_cst)) {
            AbortRedirect(newWnd);
            return 0;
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
                        return 0;
                    }
                    if (ActivateShellTab(existingTab)) {
                        if (g_unloading.load(std::memory_order_seq_cst)) {
                            AbortRedirect(newWnd);
                            return 0;
                        }
                        PostMessageW(newWnd, WM_CLOSE, 0, 0);
                        InterlockedCompareExchangePointer(
                            &g_lastHiddenRedirectWindow, nullptr, newWnd);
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
        return 0;
    }
    SrwLockGuard tabLock(&g_tabCreateLock);
    if (g_unloading.load(std::memory_order_seq_cst)) {
        AbortRedirect(newWnd);
        return 0;
    }
    if (!IsWindow(primary))
        primary = FindRedirectableExplorer(sw, newWnd);
    if (!primary || !IsWindow(primary) || newWnd == primary) {
        AbortRedirect(newWnd);
        return 0;
    }

    // Resolve shellTab BEFORE posting WM_CLOSE to newWnd so a request is never dropped
    HWND shellTab = FindWindowExW(primary, nullptr, WC_SHELLTAB, nullptr);
    if (!shellTab) {
        Wh_Log(L"[REDIRECT #%llu] ShellTabWindowClass not found on %p",
               static_cast<unsigned long long>(seq), primary);
        AbortRedirect(newWnd);
        return 0;
    }

    // Snapshot existing tabs on primary before creating a new tab
    std::vector<HWND> existingTabs = ShellWindowsApi::SnapshotWindowTabs(primary);

    // Final unload check right before closing newWnd
    if (g_unloading.load(std::memory_order_seq_cst)) {
        AbortRedirect(newWnd);
        return 0;
    }

    // Close the duplicate window
    PostMessageW(newWnd, WM_CLOSE, 0, 0);
    InterlockedCompareExchangePointer(&g_lastHiddenRedirectWindow, nullptr, newWnd);

    // Create a new tab via internal WM_COMMAND
    PostMessageW(shellTab, WM_COMMAND, CMD_NEW_TAB, 0);

    // Focus immediately instead of waiting for Navigate2
    FocusExplorerFrame(primary, true);

    // Home is already what CMD_NEW_TAB opens; skip wait_tab + Navigate2
    if (IsHomePath(path)) {
        tabLock.Unlock();
        RequestSessionSave(false);
        Wh_Log(L"[REDIRECT #%llu] total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d) skip_nav=1 | path=HOME",
               static_cast<unsigned long long>(seq),
               QpcDeltaMs(tHookEnter, NowQpc()),
               findMs, createMs, waitPathMs, pathAttempts);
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

    if (navigated)
        RequestSessionSave(false);

    // B.3: Apply captured selection outside g_tabCreateLock with bounded retry
    bool selApplied = false;
    if (navigated && navigatedTabHwnd && selection) {
        selApplied = ApplySelectionWithRetry(sw, primary, navigatedTabHwnd,
                                             *selection);
    }

    Wh_Log(L"[REDIRECT #%llu] total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d) wait_tab=%.1fms(%d) nav=%.1fms(ok=%d) sel=%d | path=%s",
           static_cast<unsigned long long>(seq),
           QpcDeltaMs(tHookEnter, NowQpc()),
           findMs, createMs, waitPathMs, pathAttempts,
           waitTabMs, tabWaits, navMs, navigated ? 1 : 0,
           selApplied ? 1 : 0,
           path.c_str());

    return 0;
}

static DWORD WINAPI KeyboardHookThread(LPVOID);

static void EnsurePrimaryShellServicesStarted() {
    if (!IsPrimaryShellProcess() || g_unloading.load(std::memory_order_seq_cst))
        return;
    if (g_primaryServicesStarted.exchange(true, std::memory_order_seq_cst))
        return;

    if (g_clearSavedTabsCache.load(std::memory_order_relaxed))
        SessionStore::Clear();

    {
        SrwLockGuard lock(&g_sessionLock);
        if (!g_unloading.load(std::memory_order_seq_cst) && !g_hookThread) {
            g_hookThread = CreateThread(nullptr, 0, KeyboardHookThread,
                                        nullptr, 0, &g_hookThreadId);
        }
    }

    // Always mark already-visible frames HANDLED so preloadedUnknown in
    // ShowWindow_Hook cannot redirect/close an open window when
    // rememberOpenTabs is disabled. EnsureFrameSubclassed still gates
    // installing FrameSubclassProc on rememberOpenTabs.
    SubclassExistingExplorerFrames();
    if (g_rememberOpenTabs.load(std::memory_order_relaxed)) {
        EnsureSaveWorkerStarted();
        RequestSessionSave(false);
    }
}

// ---------------------------------------------------------------------------
// Shared hidden-redirect launch helper
// ---------------------------------------------------------------------------
static BOOL BeginHiddenRedirect(HWND hwnd,
                                HWND existing,
                                uint64_t tStart,
                                double findMs,
                                double createMs,
                                bool ctrlHeld,
                                bool showNa,
                                int nCmdShow,
                                const wchar_t* srcLabel,
                                uint64_t* outSeq = nullptr) {
    const uint64_t seq =
        static_cast<uint64_t>(InterlockedIncrement(&g_redirectSeq));
    if (outSeq)
        *outSeq = seq;

    // Make window fully transparent instead of stripping WS_VISIBLE so it
    // still registers in IShellWindows for path extraction without flashing.
    SetWindowLongW(hwnd, GWL_EXSTYLE,
                   GetWindowLongW(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED);
    SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);

    SetFrameState(hwnd, FRAME_STATE_HANDLED);
    InterlockedExchangePointer(&g_lastHiddenRedirectWindow, hwnd);

    BOOL res = showNa ? ShowWindow_Original(hwnd, SW_SHOWNA) : TRUE;
    Wh_Log(L"[SW-DIAG] %s_start hwnd=%p existing=%p seq=%llu cmd=%d ctrl=%d create=%.1fms",
           srcLabel, hwnd, existing, static_cast<unsigned long long>(seq),
           nCmdShow, ctrlHeld ? 1 : 0, createMs);

    auto* ri =
        new RedirectInfo{hwnd, existing, seq, tStart, findMs, createMs, ctrlHeld};
    if (!SpawnTrackedWorker(RedirectThread, ri)) {
        delete ri;
        AbortRedirect(hwnd);
    }
    return res;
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

    if (lpClassName && !IS_INTRESOURCE(lpClassName) &&
        wcscmp(lpClassName, WC_TRAYWND) == 0) {
        HWND hwnd = original();
        if (hwnd && !IsPrimaryShellProcess()) {
            g_isPrimaryShellProcess.store(true, std::memory_order_release);
            EnsurePrimaryShellServicesStarted();
        }
        return hwnd;
    }

    bool isCabinet = lpClassName && !IS_INTRESOURCE(lpClassName) &&
                     wcscmp(lpClassName, WC_CABINET) == 0;
    if (!isCabinet) {
        HWND hwnd = original();
        if (hwnd && lpClassName && IS_INTRESOURCE(lpClassName)) {
            WCHAR cn[64] = {};
            if (GetClassNameW(hwnd, cn, ARRAYSIZE(cn)) &&
                wcscmp(cn, WC_CABINET) == 0) {
                Wh_Log(L"[CW-DIAG] CabinetWClass created via ATOM=0x%lX hwnd=%p ex=0x%lX style=0x%lX",
                       static_cast<unsigned long>(reinterpret_cast<ULONG_PTR>(lpClassName)),
                       hwnd, dwExStyle, dwStyle);
            }
        }
        return hwnd;
    }

    if (!IsPrimaryShellProcess() && QueryIsPrimaryShellProcess()) {
        g_isPrimaryShellProcess.store(true, std::memory_order_release);
        EnsurePrimaryShellServicesStarted();
    }

    // Bypass if Shift is held
    if (GetAsyncKeyState(VK_SHIFT) & 0x8000) {
        const bool prevKnown = g_creatingKnownFrame;
        g_creatingKnownFrame = true;
        HWND hwnd = original();
        g_creatingKnownFrame = prevKnown;
        Wh_Log(L"[CW-DIAG] branch=shift hwnd=%p", hwnd);
        if (hwnd) {
            SetFrameState(hwnd, FRAME_STATE_HANDLED);
            EnsureFrameSubclassed(hwnd);
        }
        return hwnd;
    }
    const bool ctrlHeld = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;

    uint64_t tHookEnter = NowQpc();
    HWND existing = FindExistingExplorer(nullptr);
    double findMs = QpcDeltaMs(tHookEnter, NowQpc());

    // First window
    if (!existing) {
        uint64_t tCreateStart = NowQpc();
        const bool prevKnown = g_creatingKnownFrame;
        g_creatingKnownFrame = true;
        HWND hwnd = original();
        g_creatingKnownFrame = prevKnown;
        double createMs = QpcDeltaMs(tCreateStart, NowQpc());
        Wh_Log(L"[CW-DIAG] branch=first hwnd=%p isPrimary=%d remember=%d restored=%d create=%.1fms style=0x%lX ex=0x%lX vis=%d",
               hwnd, IsPrimaryShellProcess() ? 1 : 0,
               g_rememberOpenTabs.load(std::memory_order_relaxed) ? 1 : 0,
               g_sessionRestoredThisLaunch.load(std::memory_order_relaxed) ? 1 : 0,
               createMs,
               static_cast<unsigned long>(dwStyle),
               static_cast<unsigned long>(dwExStyle),
               (hwnd && IsWindowVisible(hwnd)) ? 1 : 0);
        if (!hwnd)
            return nullptr;

        EnsureFrameSubclassed(hwnd);

        // Defer session restore until the frame's first non-hide ShowWindow so
        // Windows 11 preloaded/dormant Explorer frames do not consume restore.
        // If already visible after CreateWindowExW (WS_VISIBLE or shown during
        // create), start restore immediately so the await property cannot get
        // stuck and exclude the primary window from routing.
        if (IsPrimaryShellProcess() &&
            g_rememberOpenTabs.load(std::memory_order_relaxed) &&
            !g_unloading.load(std::memory_order_seq_cst) &&
            !g_sessionRestoredThisLaunch.load(std::memory_order_acquire)) {
            if (IsWindowVisible(hwnd)) {
                SetFrameState(hwnd, FRAME_STATE_HANDLED);
                MaybeStartSessionRestore(hwnd, tHookEnter, findMs, createMs);
            } else {
                SetFrameState(hwnd, FRAME_STATE_AWAIT_RESTORE);
            }
        } else {
            SetFrameState(hwnd, FRAME_STATE_HANDLED);
        }
        return hwnd;
    }

    if (g_unloading.load(std::memory_order_seq_cst)) {
        Wh_Log(L"[CW-DIAG] branch=unloading existing=%p", existing);
        return original();
    }

    g_suppressedDuringCreate = false;
    g_creatingExplorerWindow = true;

    uint64_t tCreateStart = NowQpc();
    HWND hwnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                          dwStyle, X, Y, nWidth, nHeight,
                                          hWndParent, hMenu, hInstance,
                                          lpParam);
    double createMs = QpcDeltaMs(tCreateStart, NowQpc());

    const bool suppressedInCreate = g_suppressedDuringCreate;
    g_suppressedDuringCreate = false;
    g_creatingExplorerWindow = false;

    if (hwnd) {
        if (g_unloading.load(std::memory_order_seq_cst)) {
            return hwnd;
        }

        const bool isVis = IsWindowVisible(hwnd) != FALSE;
        // Dormant preloaded frames (e.g. ExplorerHostWithPrelaunch) are created
        // hidden with no ShowWindow call. Wait for the first non-hide ShowWindow
        // so RedirectThread does not spin 2.6s and force-show an empty Home frame.
        if (!isVis && !suppressedInCreate) {
            SetFrameState(hwnd, FRAME_STATE_AWAIT_REDIRECT);
            Wh_Log(L"[CW-DIAG] branch=redirect_await hwnd=%p existing=%p create=%.1fms style=0x%lX ex=0x%lX vis=0",
                   hwnd, existing, createMs,
                   static_cast<unsigned long>(dwStyle),
                   static_cast<unsigned long>(dwExStyle));
            return hwnd;
        }

        uint64_t seq = 0;
        (void)BeginHiddenRedirect(hwnd, existing, tHookEnter, findMs, createMs,
                                  ctrlHeld, false, 0, L"create", &seq);
        Wh_Log(L"[CW-DIAG] branch=redirect hwnd=%p existing=%p seq=%llu create=%.1fms ctrl=%d style=0x%lX ex=0x%lX vis=%d sup=%d",
               hwnd, existing, static_cast<unsigned long long>(seq), createMs,
               ctrlHeld ? 1 : 0,
               static_cast<unsigned long>(dwStyle),
               static_cast<unsigned long>(dwExStyle),
               isVis ? 1 : 0, suppressedInCreate ? 1 : 0);
    }

    return hwnd;
}

// ---------------------------------------------------------------------------
// Hook: ShowWindow — prevent the redirected window from flashing
// ---------------------------------------------------------------------------
BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    HWND lastCreated =
        reinterpret_cast<HWND>(InterlockedCompareExchangePointer(
            &g_lastHiddenRedirectWindow, nullptr, nullptr));
    if (g_creatingExplorerWindow || hWnd == lastCreated) {
        WCHAR className[64];
        if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
            wcscmp(className, WC_CABINET) == 0) {
            if (g_creatingExplorerWindow)
                g_suppressedDuringCreate = true;
            Wh_Log(L"[SW-DIAG] suppress hwnd=%p cmd=%d creating=%d last=%p",
                   hWnd, nCmdShow, g_creatingExplorerWindow ? 1 : 0,
                   lastCreated);
            return TRUE;
        }
    } else {
        WCHAR className[64];
        if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
            wcscmp(className, WC_CABINET) == 0) {
            const FrameState state = GetFrameState(hWnd);
            if (nCmdShow == SW_HIDE) {
                Wh_Log(L"[SW-DIAG] hide hwnd=%p vis=%d state=%u",
                       hWnd, IsWindowVisible(hWnd) ? 1 : 0,
                       static_cast<unsigned>(state));
                return ShowWindow_Original(hWnd, nCmdShow);
            }
            const bool awaitingRedirect = (state == FRAME_STATE_AWAIT_REDIRECT);
            const bool awaitingRestore = (state == FRAME_STATE_AWAIT_RESTORE);
            const bool preloadedUnknown =
                (state == FRAME_STATE_UNSEEN) &&
                !g_creatingKnownFrame &&
                !IsHiddenRedirectWindow(hWnd) &&
                IsPrimaryShellProcess();
            if (awaitingRedirect || preloadedUnknown) {
                if (g_unloading.load(std::memory_order_seq_cst)) {
                    Wh_Log(L"[SW-DIAG] skip_unloading hwnd=%p cmd=%d src=%s",
                           hWnd, nCmdShow,
                           awaitingRedirect ? L"redirect" : L"preloaded");
                    return ShowWindow_Original(hWnd, nCmdShow);
                }
                SetFrameState(hWnd, FRAME_STATE_HANDLED);
                const wchar_t* src = awaitingRedirect ? L"redirect" : L"preloaded";
                if (preloadedUnknown) {
                    Wh_Log(L"[SW-DIAG] preloaded_unknown_show hwnd=%p cmd=%d vis=%d style=0x%lX ex=0x%lX tabs=%d",
                           hWnd, nCmdShow, IsWindowVisible(hWnd) ? 1 : 0,
                           static_cast<unsigned long>(GetWindowLongW(hWnd, GWL_STYLE)),
                           static_cast<unsigned long>(GetWindowLongW(hWnd, GWL_EXSTYLE)),
                           CountShellTabs(hWnd));
                }
                if (GetAsyncKeyState(VK_SHIFT) & 0x8000) {
                    Wh_Log(L"[SW-DIAG] %s_shift hwnd=%p cmd=%d", src, hWnd, nCmdShow);
                    EnsureFrameSubclassed(hWnd);
                    return ShowWindow_Original(hWnd, nCmdShow);
                }
                const bool ctrlHeld = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
                uint64_t tStart = NowQpc();
                HWND existing = FindExistingExplorer(hWnd);
                double findMs = QpcDeltaMs(tStart, NowQpc());
                if (!existing) {
                    Wh_Log(L"[SW-DIAG] %s_promoted_first hwnd=%p cmd=%d", src, hWnd, nCmdShow);
                    EnsureFrameSubclassed(hWnd);
                    BOOL res = ShowWindow_Original(hWnd, nCmdShow);
                    MaybeStartSessionRestore(hWnd, tStart, findMs, 0.0);
                    return res;
                }
                return BeginHiddenRedirect(hWnd, existing, tStart, findMs, 0.0,
                                           ctrlHeld, true, nCmdShow, src);
            }
            Wh_Log(L"[SW-DIAG] ShowWindow hwnd=%p cmd=%d vis=%d last=%p state=%u",
                   hWnd, nCmdShow, IsWindowVisible(hWnd) ? 1 : 0, lastCreated,
                   static_cast<unsigned>(state));
            BOOL res = ShowWindow_Original(hWnd, nCmdShow);
            if (awaitingRestore) {
                SetFrameState(hWnd, FRAME_STATE_HANDLED);
                MaybeStartSessionRestore(hWnd, NowQpc(), 0.0, 0.0);
            }
            return res;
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

struct WinEWorkerCtx {
    uint64_t tStart;
    uint64_t tFindEnd;
    HWND fgAtPress;
    bool dedupHome;
    bool focusLastTab;
    bool ctrlHeld;
};

static DWORD WINAPI WinEWorker(LPVOID param) {
    auto* ctx = static_cast<WinEWorkerCtx*>(param);
    const uint64_t tStart = ctx->tStart;
    const uint64_t tFindEnd = ctx->tFindEnd;
    const HWND fgAtPress = ctx->fgAtPress;
    const bool dedupHome = ctx->dedupHome;
    const bool focusLastTab = ctx->focusLastTab;
    const bool ctrlHeld = ctx->ctrlHeld;
    delete ctx;

    ComInitGuard com;
    if (!com.usable() || g_unloading.load(std::memory_order_seq_cst))
        return 1;

    ComPtr<IShellWindows> sw = ShellWindowsApi::Connect();
    HWND primary = FindRedirectableExplorer(sw, nullptr, nullptr, true);
    if (g_unloading.load(std::memory_order_seq_cst))
        return 0;

    if (!primary) {
        // Only non-redirectable frames (e.g. Control Panel) are open.
        ShellExecuteW(nullptr, L"open", L"explorer.exe", nullptr, nullptr,
                      SW_SHOWNORMAL);
        Wh_Log(L"[WIN+E] no_redirectable_frame=1 total=%.2fms",
               QpcDeltaMs(tStart, NowQpc()));
        return 0;
    }

    if (focusLastTab && !ctrlHeld && !g_unloading.load(std::memory_order_seq_cst) &&
        IsWindow(primary)) {
        const bool wasIconic = IsIconic(primary) != FALSE;
        if (fgAtPress != primary || wasIconic) {
            FocusExplorerFrame(primary, true);
            Wh_Log(L"[WIN+E] focus_last_tab=1 total=%.2fms | find=%.2fms | frame=%p fg=%p iconic=%d",
                   QpcDeltaMs(tStart, NowQpc()),
                   QpcDeltaMs(tStart, tFindEnd),
                   primary, fgAtPress, wasIconic ? 1 : 0);
            return 0;
        }
    }

    if (dedupHome && !ctrlHeld) {
        HWND homeTab = ShellWindowsApi::FindTabByPath(
            sw, kHomeCLSID, nullptr, nullptr);
        if (homeTab && !g_unloading.load(std::memory_order_seq_cst) &&
            ActivateShellTab(homeTab)) {
            HWND targetFrame = GetAncestor(homeTab, GA_ROOT);
            FocusExplorerFrame(targetFrame, true);
            Wh_Log(L"[WIN+E] dedup_home=1 total=%.2fms | find=%.2fms | frame=%p tab=%p",
                   QpcDeltaMs(tStart, NowQpc()),
                   QpcDeltaMs(tStart, tFindEnd),
                   targetFrame, homeTab);
            return 0;
        }
    }

    if (!g_unloading.load(std::memory_order_seq_cst) && IsWindow(primary)) {
        HWND freshTab = FindWindowExW(primary, nullptr, WC_SHELLTAB, nullptr);
        if (freshTab) {
            FocusExplorerFrame(primary, false);
            PostMessageW(freshTab, WM_COMMAND, CMD_NEW_TAB, 0);
            RequestSessionSave(false);
            Wh_Log(L"[WIN+E] total=%.2fms | find=%.2fms | hwnd=%p tab=%p",
                   QpcDeltaMs(tStart, NowQpc()),
                   QpcDeltaMs(tStart, tFindEnd),
                   primary, freshTab);
        }
    }
    return 0;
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
                const bool dedupHome =
                    g_deduplicateHomeTab.load(std::memory_order_relaxed);
                const bool focusLastTab =
                    g_focusLastTabOnWinE.load(std::memory_order_relaxed);
                bool winDown = (GetAsyncKeyState(VK_LWIN) & 0x8000) ||
                               (GetAsyncKeyState(VK_RWIN) & 0x8000);
                bool shiftOrAlt = (GetAsyncKeyState(VK_SHIFT) & 0x8000) ||
                                  (GetAsyncKeyState(VK_MENU) & 0x8000);
                bool ctrlHeld = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
                bool otherMod = (dedupHome || focusLastTab)
                                    ? shiftOrAlt
                                    : (shiftOrAlt || ctrlHeld);
                if (winDown && !otherMod) {
                    HWND fgAtPress = GetForegroundWindow();
                    uint64_t tStart = NowQpc();
                    HWND primary = FindExistingExplorer(nullptr);
                    uint64_t tFindEnd = NowQpc();
                    if (primary) {
                        auto* ctx = new WinEWorkerCtx{tStart, tFindEnd,
                                                      fgAtPress, dedupHome,
                                                      focusLastTab, ctrlHeld};
                        if (SpawnTrackedWorker(WinEWorker, ctx)) {
                            SendWinMenuMaskKey();
                            g_swallowEKeyUp = true;
                            return 1;
                        }
                        delete ctx;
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
static std::atomic<UINT> g_getTabOrderCommand{0};
static std::atomic<bool> g_tabActivationReady{false};
static std::atomic<bool> g_directActivationBroken{false};

// Zero-pointer cross-thread tab-order slot (safe across SendMessageTimeoutW)
static SRWLOCK g_tabOrderResultLock = SRWLOCK_INIT;
static std::atomic<uint64_t> g_tabOrderTokenSeq{0};
static uint64_t g_tabOrderRequestToken = 0;
static HWND g_tabOrderRequestFrame = nullptr;
static uint64_t g_tabOrderResultToken = 0;
static HWND g_tabOrderResultActive = nullptr;
static HWND g_tabOrderResultHwnds[kMaxSavedTabs] = {};
static size_t g_tabOrderResultCount = 0;

static int CountShellTabs(HWND frame) {
    int count = 0;
    for (HWND tab = nullptr;
         (tab = FindWindowExW(frame, tab, WC_SHELLTAB, nullptr)) != nullptr;) {
        ++count;
    }
    return count;
}

static bool ReadTabRecordAtIndex(void* frameObject,
                                 ExplorerTabOrder* order,
                                 UINT index,
                                 GUID* outId,
                                 HWND* outHwnd) {
    if (outId)
        *outId = {};
    if (outHwnd)
        *outHwnd = nullptr;

    GUID id{};
    HRESULT hr = order->GetTabIdAtIndex(index, &id);
    if (FAILED(hr)) {
        Wh_Log(L"[TAB-REC-FAIL] index=%u step=get_id hr=0x%08lX",
               index, static_cast<unsigned long>(hr));
        return false;
    }

    alignas(16) std::array<BYTE, 256> record{};
    hr = FrameBrowserTab_Original(frameObject, id, record.data());
    if (FAILED(hr)) {
        Wh_Log(L"[TAB-REC-FAIL] index=%u step=get_record hr=0x%08lX",
               index, static_cast<unsigned long>(hr));
        return false;
    }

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
    if (!host) {
        Wh_Log(L"[TAB-REC-FAIL] index=%u step=null_host", index);
        return false;
    }

    ComPtr<IOleWindow> window;
    HWND handle = nullptr;
    hr = host.As(&window);
    if (FAILED(hr)) {
        Wh_Log(L"[TAB-REC-FAIL] index=%u step=qi_olewindow hr=0x%08lX",
               index, static_cast<unsigned long>(hr));
        return false;
    }
    hr = window->GetWindow(&handle);
    if (FAILED(hr) || !handle) {
        Wh_Log(L"[TAB-REC-FAIL] index=%u step=get_window hr=0x%08lX hwnd=%p",
               index, static_cast<unsigned long>(hr), handle);
        return false;
    }

    if (outId)
        *outId = id;
    if (outHwnd)
        *outHwnd = handle;
    return true;
}

static ComPtr<ExplorerTabOrder> QueryTabOrderInterface(void* frameObject) {
    ComPtr<IUnknown> unverifiedOrder;
    if (FAILED(FrameTabOrder_Original(frameObject, CMD_SELECT_TAB,
                                      &unverifiedOrder)) ||
        !unverifiedOrder) {
        return nullptr;
    }
    ComPtr<ExplorerTabOrder> order;
    if (FAILED(unverifiedOrder->QueryInterface(
            kExplorerTabOrderIID,
            reinterpret_cast<void**>(order.GetAddressOf()))) ||
        !order) {
        if (!g_directActivationBroken.exchange(true)) {
            Wh_Log(L"[ACTIVATE-TAB] Unsupported tab-order interface; disabling");
        }
        return nullptr;
    }
    return order;
}

static void CollectTabOrderOnFrameThread(void* frameObject, uint64_t token) {
    if (g_directActivationBroken || !FrameTabOrder_Original ||
        !FrameBrowserTab_Original || !token) {
        return;
    }

    HWND targetFrame = nullptr;
    {
        SrwLockGuard lock(&g_tabOrderResultLock);
        if (g_tabOrderRequestToken == token)
            targetFrame = g_tabOrderRequestFrame;
    }
    if (!targetFrame || !IsWindow(targetFrame) ||
        !HasWindowClass(targetFrame, WC_CABINET)) {
        return;
    }

    DWORD process = 0;
    const DWORD thread = GetWindowThreadProcessId(targetFrame, &process);
    if (process != GetCurrentProcessId() || thread != GetCurrentThreadId())
        return;

    const int rawCount = CountShellTabs(targetFrame);
    if (rawCount <= 0)
        return;
    const UINT limit = std::min(static_cast<UINT>(rawCount),
                                static_cast<UINT>(kMaxSavedTabs));

    ComPtr<ExplorerTabOrder> order = QueryTabOrderInterface(frameObject);
    if (!order) {
        Wh_Log(L"[TAB-ORDER-FAIL-FRAME] frame=%p reason=no_order rawCount=%d",
               targetFrame, rawCount);
        return;
    }

    HWND activeTab = FindWindowExW(targetFrame, nullptr, WC_SHELLTAB, nullptr);
    HWND buf[kMaxSavedTabs] = {};
    size_t count = 0;
    for (UINT index = 0; index < limit; ++index) {
        HWND handle = nullptr;
        if (!ReadTabRecordAtIndex(frameObject, order.Get(), index, nullptr,
                                  &handle)) {
            Wh_Log(L"[TAB-ORDER-FAIL-FRAME] frame=%p reason=read_record index=%u limit=%u",
                   targetFrame, index, limit);
            return;
        }
        buf[count++] = handle;
    }

    if (count == 0) {
        Wh_Log(L"[TAB-ORDER-FAIL-FRAME] frame=%p reason=zero_count rawCount=%d",
               targetFrame, rawCount);
        return;
    }

    Wh_Log(L"[TAB-ORDER-FRAME] frame=%p rawCount=%d collected=%zu active=%p",
           targetFrame, rawCount, count, activeTab);

    SrwLockGuard lock(&g_tabOrderResultLock);
    g_tabOrderResultToken = token;
    g_tabOrderResultActive = activeTab;
    g_tabOrderResultCount = count;
    memcpy(g_tabOrderResultHwnds, buf, count * sizeof(HWND));
}

static bool QueryFrameTabOrder(HWND frame,
                               std::vector<HWND>& outTabs,
                               HWND& outActiveTab) {
    outTabs.clear();
    outActiveTab = nullptr;
    if (!frame || !IsWindow(frame) ||
        !g_tabActivationReady.load(std::memory_order_acquire) ||
        g_directActivationBroken.load() ||
        g_unloading.load(std::memory_order_seq_cst)) {
        return false;
    }

    DWORD pid = 0;
    const DWORD tid = GetWindowThreadProcessId(frame, &pid);
    if (pid != GetCurrentProcessId()) {
        Wh_Log(L"[TAB-ORDER-FAIL] frame=%p reason=other_pid pid=%lu",
               frame, pid);
        return false;
    }

    const UINT cmd = g_getTabOrderCommand.load(std::memory_order_relaxed);
    if (!cmd)
        return false;

    const uint64_t token =
        g_tabOrderTokenSeq.fetch_add(1, std::memory_order_acq_rel) + 1;
    {
        SrwLockGuard lock(&g_tabOrderResultLock);
        g_tabOrderRequestToken = token;
        g_tabOrderRequestFrame = frame;
    }
    if (tid == GetCurrentThreadId()) {
        SendMessageW(frame, WM_COMMAND, cmd, static_cast<LPARAM>(token));
    } else {
        DWORD_PTR ignored = 0;
        if (!SendMessageTimeoutW(frame, WM_COMMAND, cmd,
                                 static_cast<LPARAM>(token),
                                 SMTO_ABORTIFHUNG, 500, &ignored)) {
            Wh_Log(L"[TAB-ORDER-FAIL] frame=%p reason=send_timeout err=%lu",
                   frame, GetLastError());
            return false;
        }
    }

    SrwLockGuard lock(&g_tabOrderResultLock);
    if (g_tabOrderResultToken != token || g_tabOrderResultCount == 0) {
        Wh_Log(L"[TAB-ORDER-FAIL] frame=%p reason=token_mismatch got=%llu want=%llu count=%zu",
               frame, static_cast<unsigned long long>(g_tabOrderResultToken),
               static_cast<unsigned long long>(token), g_tabOrderResultCount);
        return false;
    }
    outActiveTab = g_tabOrderResultActive;
    outTabs.assign(g_tabOrderResultHwnds,
                   g_tabOrderResultHwnds + g_tabOrderResultCount);
    return true;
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
    ComPtr<ExplorerTabOrder> order = QueryTabOrderInterface(frameObject);
    if (!order) {
        Wh_Log(L"[ACTIVATE-FAIL] frame=%p target=%p reason=no_order count=%d",
               frame, wanted, count);
        return false;
    }

    const ULONGLONG deadline = GetTickCount64() + 1000;
    for (int index = 0; index < count; ++index) {
        if (GetTickCount64() >= deadline) {
            Wh_Log(L"[ACTIVATE-FAIL] frame=%p target=%p reason=timeout index=%d count=%d",
                   frame, wanted, index, count);
            return false;
        }

        GUID id{};
        HWND handle = nullptr;
        if (!ReadTabRecordAtIndex(frameObject, order.Get(),
                                  static_cast<UINT>(index), &id, &handle)) {
            Wh_Log(L"[ACTIVATE-FAIL] frame=%p target=%p reason=read_record index=%d count=%d",
                   frame, wanted, index, count);
            return false;
        }

        if (handle != wanted)
            continue;

        GUID current{};
        if (GetTickCount64() >= deadline || !IsWindow(wanted) ||
            GetAncestor(wanted, GA_ROOT) != frame ||
            FAILED(order->GetTabIdAtIndex(static_cast<UINT>(index), &current)) ||
            !IsEqualGUID(id, current)) {
            Wh_Log(L"[ACTIVATE-FAIL] frame=%p target=%p reason=stale_at_select index=%d",
                   frame, wanted, index);
            return false;
        }

        FrameCommand_Original(frameObject, CMD_SELECT_TAB,
                              static_cast<LPARAM>(index + 1));
        HWND activeAfter = FindWindowExW(frame, nullptr, WC_SHELLTAB, nullptr);
        if (activeAfter != wanted) {
            Wh_Log(L"[ACTIVATE-FAIL] frame=%p target=%p reason=not_active_after index=%d active=%p",
                   frame, wanted, index, activeAfter);
            return false;
        }
        return true;
    }
    Wh_Log(L"[ACTIVATE-FAIL] frame=%p target=%p reason=not_found count=%d",
           frame, wanted, count);
    return false;
}

static void FrameCommand_Hook(void* self, WPARAM command, LPARAM parameter) {
    const UINT activateCmd = g_activateTabCommand.load(std::memory_order_relaxed);
    if (activateCmd && command == activateCmd) {
        (void)SelectTabOnFrameThread(self, reinterpret_cast<HWND>(parameter));
        return;
    }
    const UINT getOrderCmd = g_getTabOrderCommand.load(std::memory_order_relaxed);
    if (getOrderCmd && command == getOrderCmd) {
        CollectTabOrderOnFrameThread(self, static_cast<uint64_t>(parameter));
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
                    (void)SpawnTrackedWorker(ActivateTabThread, tab);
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
    UINT getOrderCmd = RegisterWindowMessageW(
        L"ExplorerSingleWindowTabsButBetter.GetTabOrder.v1");
    g_getTabOrderCommand.store(getOrderCmd, std::memory_order_relaxed);

    HMODULE ef = LoadLibraryExW(L"ExplorerFrame.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!ef) {
        Wh_Log(L"[ACTIVATE-TAB] Failed to load ExplorerFrame.dll");
        return;
    }

    WindhawkUtils::SYMBOL_HOOK explorerFrameDllHooks[] = {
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

    if (!WindhawkUtils::HookSymbols(ef, explorerFrameDllHooks,
                                    ARRAYSIZE(explorerFrameDllHooks))) {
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

// ---------------------------------------------------------------------------
// Mod lifecycle
// ---------------------------------------------------------------------------
BOOL Wh_ModInit() {
    g_unloading.store(false, std::memory_order_seq_cst);
    LoadSettings();

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook,
                                   &ShowWindow_Original);

    // If Explorer is already running, initialize primary shell services now.
    // Otherwise CreateWindowExW_Hook detects Shell_TrayWnd (or CabinetWClass
    // fallback) and starts them once the desktop process finishes initializing.
    if (QueryIsPrimaryShellProcess()) {
        g_isPrimaryShellProcess.store(true, std::memory_order_release);
        EnsurePrimaryShellServicesStarted();
    }

    InstallTabActivationHooks();
    return TRUE;
}

void Wh_ModSettingsChanged() {
    const bool prevRemember = g_rememberOpenTabs.load(std::memory_order_relaxed);
    const bool prevClear = g_clearSavedTabsCache.load(std::memory_order_relaxed);
    LoadSettings();
    const bool nowRemember = g_rememberOpenTabs.load(std::memory_order_relaxed);
    const bool nowClear = g_clearSavedTabsCache.load(std::memory_order_relaxed);
    if (!prevClear && nowClear && IsPrimaryShellProcess())
        SessionStore::Clear();
    if (!prevRemember && nowRemember && IsPrimaryShellProcess()) {
        {
            SrwLockGuard lock(&g_sessionLock);
            if (g_lastSavedPayload)
                g_lastSavedPayload->clear();
            g_lastSavedPayloadGen = 0;
        }
        SubclassExistingExplorerFrames();
        EnsureSaveWorkerStarted();
        RequestSessionSave(false);
    }
}

void Wh_ModBeforeUninit() {
    if (IsPrimaryShellProcess() &&
        g_rememberOpenTabs.load(std::memory_order_relaxed) &&
        !g_sessionRestoreActive.load(std::memory_order_relaxed)) {
        ComInitGuard com;
        if (com.usable()) {
            ComPtr<IShellWindows> sw = ShellWindowsApi::Connect();
            SessionSnapshot snap = CaptureCurrentSession(sw);
            if (!snap.tabs.empty())
                SessionStore::SaveSnapshot(snap);
        }
    }
}

void Wh_ModUninit() {
    Wh_Log(L"[UNINIT] starting");
    // 1. Signal unloading before touching threads or handles
    g_unloading.store(true, std::memory_order_seq_cst);

    // 2. Snapshot hook thread and save worker handles under g_sessionLock
    HANDLE hookThread = nullptr;
    DWORD hookThreadId = 0;
    HANDLE saveWorker = nullptr;
    HANDLE saveEv = nullptr;
    {
        SrwLockGuard lock(&g_sessionLock);
        hookThread = g_hookThread;
        hookThreadId = g_hookThreadId;
        g_hookThread = nullptr;
        g_hookThreadId = 0;
        saveWorker = g_saveWorkerThread;
        saveEv = g_saveWakeEvent.load(std::memory_order_acquire);
    }

    // 3. Signal and wait for the keyboard hook thread to exit completely
    if (hookThread) {
        for (;;) {
            if (hookThreadId)
                PostThreadMessageW(hookThreadId, WM_QUIT, 0, 0);
            if (WaitForSingleObject(hookThread, 50) == WAIT_OBJECT_0)
                break;
        }
        CloseHandle(hookThread);
    }

    // 4. Wake save worker early and drain all tracked worker threads
    if (saveEv)
        SetEvent(saveEv);

    for (;;) {
        std::vector<HANDLE> pending;
        {
            SrwLockGuard lock(&g_workersLock);
            if (g_workerHandles && !g_workerHandles->empty())
                pending.swap(*g_workerHandles);
        }
        if (pending.empty())
            break;
        for (HANDLE h : pending) {
            WaitForSingleObject(h, INFINITE);
            CloseHandle(h);
        }
    }

    // 5. Remove window subclasses after workers exit (zero locks held) so no
    //    RedirectThread promote path can re-install a subclass after removal.
    RemoveAllFrameSubclasses();

    // 6. Wait for the save worker thread to exit completely before closing its event
    if (saveWorker) {
        WaitForSingleObject(saveWorker, INFINITE);
        CloseHandle(saveWorker);
    }

    // 7. Release event and session state only after all threads have exited
    {
        SrwLockGuard lock(&g_sessionLock);
        g_saveWorkerThread = nullptr;
        HANDLE ev = g_saveWakeEvent.exchange(nullptr, std::memory_order_seq_cst);
        if (ev)
            CloseHandle(ev);
    }

    SessionSnapshot cached = CopyCachedSnapshot();
    if (!cached.tabs.empty() &&
        g_rememberOpenTabs.load(std::memory_order_relaxed)) {
        SessionStore::SaveSnapshot(cached);
    }

    {
        SrwLockGuard lock(&g_sessionLock);
        delete g_lastSavedPayload;
        g_lastSavedPayload = nullptr;
        delete g_cachedSnapshot;
        g_cachedSnapshot = nullptr;
    }
    {
        SrwLockGuard lock(&g_workersLock);
        delete g_workerHandles;
        g_workerHandles = nullptr;
    }
}

// ==WindhawkMod==
// @id              explorer-single-window-tabs-fast
// @name            Explorer Single Window Tabs (Fast Win+E)
// @description     Redirects new File Explorer windows to tabs; intercepts Win+E directly for near-instant tab creation
// @version         0.8-fast
// @author          ALMAS CP
// @github          https://github.com/almas-cp
// @homepage        https://github.com/almas-cp
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lshell32 -luuid -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Single Window Tabs

Prevents File Explorer from opening multiple windows. Every new folder is
redirected into a **new tab** inside the first (primary) Explorer window.

**Requires Windows 11 22H2 or later** (tabbed File Explorer).

## Bypass

Hold **Shift** while opening a folder to force a separate window.

## Known Limitations

- Control Panel always opens in its own window (by design).
- Dragging a tab out to detach it will be re-merged. Use **Shift** to
  open a separate window instead.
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
static volatile LONG g_perfSeq = 0;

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

static bool IsHomePath(const std::wstring& path) {
    return _wcsicmp(path.c_str(), kHomeCLSID) == 0;
}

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
// Fast pure-Win32 lookup for an existing tabbed File Explorer window.
// Zero COM / zero UI-thread blocking. Walks Z-order so topmost/MRU wins.
// ---------------------------------------------------------------------------
struct EnumExplorerCtx {
    HWND exclude;
    HWND result;
};

static BOOL CALLBACK EnumExplorerProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<EnumExplorerCtx*>(lParam);
    if (hwnd == ctx->exclude || !IsWindowVisible(hwnd))
        return TRUE;

    // Skip hidden/transparent redirect windows created by our hook
    LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_LAYERED) {
        BYTE alpha = 255;
        DWORD flags = 0;
        if (GetLayeredWindowAttributes(hwnd, nullptr, &alpha, &flags) &&
            (flags & LWA_ALPHA) && alpha == 0) {
            return TRUE;
        }
    }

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

static HWND FindExistingExplorerFast(HWND exclude) {
    EnumExplorerCtx ctx{exclude, nullptr};
    EnumWindows(EnumExplorerProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.result;
}

// ---------------------------------------------------------------------------
// Find an existing visible File Explorer window (not Control Panel).
// Uses IShellWindows COM to check each window's actual path.
// ---------------------------------------------------------------------------
static HWND FindExistingExplorer(HWND exclude) {
    IShellWindows* pSW = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&pSW))))
        return nullptr;

    long count = 0;
    pSW->get_Count(&count);

    HWND result = nullptr;
    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt   = VT_I4;
        idx.lVal = i;

        IDispatch* pDisp = nullptr;
        if (FAILED(pSW->Item(idx, &pDisp)) || !pDisp)
            continue;

        IWebBrowser2* pBrowser = nullptr;
        if (SUCCEEDED(pDisp->QueryInterface(IID_PPV_ARGS(&pBrowser)))) {
            SHANDLE_PTR hwndPtr = 0;
            pBrowser->get_HWND(&hwndPtr);
            HWND hwnd =
                reinterpret_cast<HWND>(static_cast<ULONG_PTR>(hwndPtr));

            if (hwnd && hwnd != exclude && IsWindowVisible(hwnd)) {
                // Get the window's path to verify it's real File Explorer
                std::wstring path;

                BSTR url = nullptr;
                if (SUCCEEDED(pBrowser->get_LocationURL(&url)) && url &&
                    wcslen(url) > 0) {
                    WCHAR filePath[MAX_PATH * 2];
                    DWORD len = MAX_PATH * 2;
                    if (SUCCEEDED(PathCreateFromUrlW(url, filePath, &len, 0)))
                        path = filePath;
                    else
                        path = url;
                    SysFreeString(url);
                } else {
                    if (url) SysFreeString(url);

                    // Fallback: PIDL path (for "This PC", etc.)
                    IServiceProvider* pSP = nullptr;
                    if (SUCCEEDED(
                            pDisp->QueryInterface(IID_PPV_ARGS(&pSP)))) {
                        IShellBrowser* pSB = nullptr;
                        if (SUCCEEDED(pSP->QueryService(
                                SID_STopLevelBrowser, IID_PPV_ARGS(&pSB)))) {
                            IShellView* pSV = nullptr;
                            if (SUCCEEDED(
                                    pSB->QueryActiveShellView(&pSV))) {
                                IFolderView* pFV = nullptr;
                                if (SUCCEEDED(pSV->QueryInterface(
                                        IID_PPV_ARGS(&pFV)))) {
                                    IPersistFolder2* pPF = nullptr;
                                    if (SUCCEEDED(pFV->GetFolder(
                                            IID_PPV_ARGS(&pPF)))) {
                                        PIDLIST_ABSOLUTE pidl = nullptr;
                                        if (SUCCEEDED(
                                                pPF->GetCurFolder(&pidl))) {
                                            PWSTR name = nullptr;
                                            if (SUCCEEDED(
                                                    SHGetNameFromIDList(
                                                        pidl,
                                                        SIGDN_DESKTOPABSOLUTEPARSING,
                                                        &name))) {
                                                path = name;
                                                CoTaskMemFree(name);
                                            }
                                            CoTaskMemFree(pidl);
                                        }
                                        pPF->Release();
                                    }
                                    pFV->Release();
                                }
                                pSV->Release();
                            }
                            pSB->Release();
                        }
                        pSP->Release();
                    }
                }

                // Only use this window if its path is redirectable
                // (i.e. not Control Panel or other special shell locations)
                if (!path.empty() && IsRedirectablePath(path)) {
                    result = hwnd;
                    pBrowser->Release();
                    pDisp->Release();
                    break;
                }
            }
            pBrowser->Release();
        }
        pDisp->Release();
    }
    pSW->Release();
    return result;
}

// ---------------------------------------------------------------------------
// COM: Extract navigation path from an Explorer window by HWND
// ---------------------------------------------------------------------------
static std::wstring GetExplorerWindowPath(HWND targetHwnd) {
    std::wstring result;

    IShellWindows* pSW = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&pSW))))
        return result;

    long count = 0;
    pSW->get_Count(&count);

    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt   = VT_I4;
        idx.lVal = i;

        IDispatch* pDisp = nullptr;
        if (FAILED(pSW->Item(idx, &pDisp)) || !pDisp)
            continue;

        IWebBrowser2* pBrowser = nullptr;
        if (SUCCEEDED(pDisp->QueryInterface(IID_PPV_ARGS(&pBrowser)))) {
            SHANDLE_PTR hwndPtr = 0;
            pBrowser->get_HWND(&hwndPtr);

            if (reinterpret_cast<HWND>(static_cast<ULONG_PTR>(hwndPtr)) ==
                targetHwnd) {
                // Method 1: LocationURL → filesystem path
                BSTR url = nullptr;
                if (SUCCEEDED(pBrowser->get_LocationURL(&url)) && url &&
                    wcslen(url) > 0) {
                    WCHAR path[MAX_PATH * 2];
                    DWORD pathLen = MAX_PATH * 2;
                    if (SUCCEEDED(PathCreateFromUrlW(url, path, &pathLen, 0)))
                        result = path;
                    else
                        result = url;
                    SysFreeString(url);
                } else {
                    if (url) SysFreeString(url);
                }

                // Method 2: PIDL via IShellBrowser (for special folders)
                if (result.empty()) {
                    IServiceProvider* pSP = nullptr;
                    if (SUCCEEDED(
                            pDisp->QueryInterface(IID_PPV_ARGS(&pSP)))) {
                        IShellBrowser* pSB = nullptr;
                        if (SUCCEEDED(pSP->QueryService(
                                SID_STopLevelBrowser, IID_PPV_ARGS(&pSB)))) {
                            IShellView* pSV = nullptr;
                            if (SUCCEEDED(
                                    pSB->QueryActiveShellView(&pSV))) {
                                IFolderView* pFV = nullptr;
                                if (SUCCEEDED(pSV->QueryInterface(
                                        IID_PPV_ARGS(&pFV)))) {
                                    IPersistFolder2* pPF = nullptr;
                                    if (SUCCEEDED(pFV->GetFolder(
                                            IID_PPV_ARGS(&pPF)))) {
                                        PIDLIST_ABSOLUTE pidl = nullptr;
                                        if (SUCCEEDED(
                                                pPF->GetCurFolder(&pidl))) {
                                            PWSTR name = nullptr;
                                            if (SUCCEEDED(
                                                    SHGetNameFromIDList(
                                                        pidl,
                                                        SIGDN_DESKTOPABSOLUTEPARSING,
                                                        &name))) {
                                                result = name;
                                                CoTaskMemFree(name);
                                            }
                                            CoTaskMemFree(pidl);
                                        }
                                        pPF->Release();
                                    }
                                    pFV->Release();
                                }
                                pSV->Release();
                            }
                            pSB->Release();
                        }
                        pSP->Release();
                    }
                }

                pBrowser->Release();
                pDisp->Release();
                break;
            }
            pBrowser->Release();
        }
        pDisp->Release();
    }
    pSW->Release();
    return result;
}

// ---------------------------------------------------------------------------
// COM: Count current IShellWindows entries
// ---------------------------------------------------------------------------
static int GetShellWindowCount() {
    IShellWindows* pSW = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&pSW))))
        return 0;
    long count = 0;
    pSW->get_Count(&count);
    pSW->Release();
    return static_cast<int>(count);
}

// ---------------------------------------------------------------------------
// COM: Navigate the most recently added tab to the target path
// ---------------------------------------------------------------------------
static bool NavigateNewTab(HWND primaryHwnd, const std::wstring& path,
                           int prevCount) {
    IShellWindows* pSW = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&pSW))))
        return false;

    long count = 0;
    pSW->get_Count(&count);

    bool success = false;
    for (long i = count - 1; i >= 0; i--) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt   = VT_I4;
        idx.lVal = i;

        IDispatch* pDisp = nullptr;
        if (FAILED(pSW->Item(idx, &pDisp)) || !pDisp)
            continue;

        IWebBrowser2* pBrowser = nullptr;
        if (SUCCEEDED(pDisp->QueryInterface(IID_PPV_ARGS(&pBrowser)))) {
            SHANDLE_PTR hwndPtr = 0;
            pBrowser->get_HWND(&hwndPtr);

            if (reinterpret_cast<HWND>(static_cast<ULONG_PTR>(hwndPtr)) ==
                primaryHwnd) {
                // Only navigate empty/home tabs to avoid clobbering
                BSTR url = nullptr;
                pBrowser->get_LocationURL(&url);
                bool isEmptyOrNew =
                    (!url || wcslen(url) == 0 || i >= prevCount);
                if (url) SysFreeString(url);

                if (isEmptyOrNew) {
                    VARIANT target;
                    VariantInit(&target);
                    VARIANT empty;
                    VariantInit(&empty);
                    HRESULT hr = E_FAIL;

                    // CLSID paths (e.g. `::{...}`) need PIDL-based navigation
                    // because Navigate2 with a BSTR doesn't handle them.
                    if (path.size() >= 3 && path[0] == L':' &&
                        path[1] == L':' && path[2] == L'{') {
                        PIDLIST_ABSOLUTE pidl = nullptr;
                        if (SUCCEEDED(SHParseDisplayName(path.c_str(),
                                nullptr, &pidl, 0, nullptr)) && pidl) {
                            UINT pidlSize = ILGetSize(pidl);
                            SAFEARRAY* sa = SafeArrayCreateVector(
                                VT_UI1, 0, pidlSize);
                            if (sa) {
                                void* data = nullptr;
                                SafeArrayAccessData(sa, &data);
                                memcpy(data, pidl, pidlSize);
                                SafeArrayUnaccessData(sa);

                                target.vt     = VT_ARRAY | VT_UI1;
                                target.parray = sa;
                                hr = pBrowser->Navigate2(&target, &empty,
                                                          &empty, &empty,
                                                          &empty);
                                SafeArrayDestroy(sa);
                            }
                            CoTaskMemFree(pidl);
                        }
                    } else {
                        // Regular filesystem path — BSTR works fine
                        target.vt      = VT_BSTR;
                        target.bstrVal = SysAllocString(path.c_str());
                        hr = pBrowser->Navigate2(&target, &empty,
                                                  &empty, &empty, &empty);
                        SysFreeString(target.bstrVal);
                    }

                    Wh_Log(L"Navigate2 [%d] hr=0x%08X", static_cast<int>(i),
                           hr);
                    success = SUCCEEDED(hr);

                    pBrowser->Release();
                    pDisp->Release();
                    break;
                }
            }
            pBrowser->Release();
        }
        pDisp->Release();
    }
    pSW->Release();
    return success;
}

// ---------------------------------------------------------------------------
// Redirect thread: close new window → create tab → navigate
// ---------------------------------------------------------------------------
static DWORD WINAPI RedirectThread(LPVOID param) {
    auto* info          = static_cast<RedirectInfo*>(param);
    HWND     newWnd     = info->newWindow;
    HWND     primary    = info->primaryWindow;
    uint64_t seq        = info->seq;
    uint64_t tHookEnter = info->tHookEnter;
    double   findMs     = info->findExistingMs;
    double   createMs   = info->createWndMs;
    delete info;

    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)))
        return 1;

    // Wait for the new window to finish navigating (max ~2s)
    uint64_t tWaitPathStart = NowQpc();
    int pathAttempts = 0;
    std::wstring path;
    for (int attempt = 0; attempt < 40 && IsWindow(newWnd); attempt++) {
        Sleep(50);
        pathAttempts++;
        path = GetExplorerWindowPath(newWnd);
        if (!path.empty()) break;
    }
    double waitPathMs = QpcDeltaMs(tWaitPathStart, NowQpc());

    // Re-verify primary is still alive
    if (!IsWindow(primary))
        primary = FindExistingExplorerFast(newWnd);

    if (path.empty() || !primary || !IsWindow(primary) ||
        newWnd == primary) {
        Wh_Log(L"[FALLBACK #%llu] ABORT(no_path_or_primary) total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d)",
               static_cast<unsigned long long>(seq),
               QpcDeltaMs(tHookEnter, NowQpc()),
               findMs, createMs, waitPathMs, pathAttempts);
        AbortRedirect(newWnd);
        CoUninitialize();
        return 0;
    }

    // Don't redirect Control Panel or other special shell windows
    if (!IsRedirectablePath(path)) {
        Wh_Log(L"[FALLBACK #%llu] Non-redirectable path: %s",
               static_cast<unsigned long long>(seq), path.c_str());
        AbortRedirect(newWnd);
        CoUninitialize();
        return 0;
    }

    // Snapshot tab count before creating a new tab
    int prevCount = GetShellWindowCount() - 1;

    // Close the duplicate window
    PostMessageW(newWnd, WM_CLOSE, 0, 0);
    InterlockedCompareExchangePointer(&g_lastPrimaryWindow, nullptr, newWnd);

    // Create a new tab via internal WM_COMMAND
    HWND shellTab = FindWindowExW(primary, nullptr, WC_SHELLTAB, nullptr);
    if (!shellTab) {
        Wh_Log(L"[FALLBACK #%llu] ShellTabWindowClass not found on %p",
               static_cast<unsigned long long>(seq), primary);
        CoUninitialize();
        return 0;
    }
    PostMessageW(shellTab, WM_COMMAND, CMD_NEW_TAB, 0);

    // Focus immediately instead of waiting for Navigate2
    if (IsIconic(primary))
        ShowWindowAsync(primary, SW_RESTORE);
    DWORD pid = 0;
    GetWindowThreadProcessId(primary, &pid);
    AllowSetForegroundWindow(pid);
    SetForegroundWindow(primary);

    // Home is already what CMD_NEW_TAB opens; skip wait_tab + Navigate2
    if (IsHomePath(path)) {
        Wh_Log(L"[FALLBACK #%llu] total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d) skip_nav=1 | path=HOME",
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
    for (int wait = 0; wait < 30; wait++) {
        Sleep(100);
        tabWaits++;
        if (GetShellWindowCount() > prevCount) {
            uint64_t tNavStart = NowQpc();
            navigated = NavigateNewTab(primary, path, prevCount);
            navMs = QpcDeltaMs(tNavStart, NowQpc());
            break;
        }
    }
    double waitTabMs = QpcDeltaMs(tWaitTabStart, NowQpc()) - navMs;

    // Fallback: try navigating the last matching entry
    if (!navigated) {
        uint64_t tNavStart = NowQpc();
        navigated = NavigateNewTab(primary, path, 0);
        navMs += QpcDeltaMs(tNavStart, NowQpc());
    }

    Wh_Log(L"[FALLBACK #%llu] total=%.1fms | find=%.2fms create=%.1fms wait_path=%.1fms(%d) wait_tab=%.1fms(%d) nav=%.1fms(ok=%d) | path=%s",
           static_cast<unsigned long long>(seq),
           QpcDeltaMs(tHookEnter, NowQpc()),
           findMs, createMs, waitPathMs, pathAttempts,
           waitTabMs, tabWaits, navMs, navigated ? 1 : 0,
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

    uint64_t tHookEnter = NowQpc();
    HWND existing = FindExistingExplorerFast(nullptr);
    double findMs = QpcDeltaMs(tHookEnter, NowQpc());

    // First window
    if (!existing) {
        return original();
    }

    uint64_t seq = static_cast<uint64_t>(InterlockedIncrement(&g_perfSeq));
    g_creatingExplorerWindow = true;

    uint64_t tCreateStart = NowQpc();
    HWND hwnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                          dwStyle, X, Y, nWidth, nHeight,
                                          hWndParent, hMenu, hInstance,
                                          lpParam);
    double createMs = QpcDeltaMs(tCreateStart, NowQpc());

    g_creatingExplorerWindow = false;

    if (hwnd) {
        // Make window fully transparent instead of stripping WS_VISIBLE.
        // This keeps WS_VISIBLE set so the window registers in IShellWindows
        // (required for path extraction of special folders like Recycle Bin)
        // but the user never sees it.
        SetWindowLongW(hwnd, GWL_EXSTYLE,
                       GetWindowLongW(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED);
        SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);

        InterlockedExchangePointer(&g_lastPrimaryWindow, hwnd);

        // Redirect — window is transparent, thread will close it
        auto* ri = new RedirectInfo{hwnd, existing, seq, tHookEnter, findMs, createMs};
        HANDLE hThread =
            CreateThread(nullptr, 0, RedirectThread, ri, 0, nullptr);
        if (hThread) CloseHandle(hThread);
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
// Fast path: intercept Win+E directly via WH_KEYBOARD_LL inside shell process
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
                    HWND primary = FindExistingExplorerFast(nullptr);
                    uint64_t tFindEnd = NowQpc();
                    if (primary) {
                        HWND shellTab =
                            FindWindowExW(primary, nullptr, WC_SHELLTAB, nullptr);
                        if (shellTab) {
                            SendWinMenuMaskKey();
                            uint64_t tFgStart = NowQpc();
                            if (IsIconic(primary))
                                ShowWindowAsync(primary, SW_RESTORE);
                            if (GetForegroundWindow() != primary)
                                SetForegroundWindow(primary);
                            uint64_t tFgEnd = NowQpc();
                            PostMessageW(shellTab, WM_COMMAND, CMD_NEW_TAB, 0);
                            uint64_t tEnd = NowQpc();
                            g_swallowEKeyUp = true;
                            Wh_Log(L"[FAST-WIN+E] total=%.2fms | find=%.2fms fg=%.2fms | hwnd=%p tab=%p",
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
    g_hookThreadId = GetCurrentThreadId();
    // Force creation of a message queue before installing hook
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc,
                                 GetModuleHandleW(nullptr), 0);
    if (!g_kbHook) {
        Wh_Log(L"SetWindowsHookExW(WH_KEYBOARD_LL) failed: %lu", GetLastError());
        return 1;
    }

    Wh_Log(L"Fast Win+E keyboard hook installed");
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
static UINT g_activateTabCommand = 0;
static std::atomic<bool> g_directActivationBroken{false};

static bool HasWindowClass(HWND hwnd, LPCWSTR className) {
    WCHAR buf[64] = {};
    return GetClassNameW(hwnd, buf, ARRAYSIZE(buf)) > 0 &&
           wcscmp(buf, className) == 0;
}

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
    if (g_activateTabCommand && command == g_activateTabCommand) {
        (void)SelectTabOnFrameThread(self, reinterpret_cast<HWND>(parameter));
        return;
    }
    FrameCommand_Original(self, command, parameter);
}

static DWORD WINAPI ActivateTabThread(LPVOID param) {
    HWND tab = static_cast<HWND>(param);
    // Allow ShellWindows RPC caller to finish restoring/foregrounding first
    Sleep(30);
    if (!IsWindow(tab) || !HasWindowClass(tab, WC_SHELLTAB))
        return 0;

    HWND frame = GetAncestor(tab, GA_ROOT);
    if (!frame || !HasWindowClass(frame, WC_CABINET))
        return 0;

    if (IsIconic(frame))
        ShowWindowAsync(frame, SW_RESTORE);
    if (GetForegroundWindow() != frame)
        SetForegroundWindow(frame);

    HWND activeTab = FindWindowExW(frame, nullptr, WC_SHELLTAB, nullptr);
    if (activeTab == tab) {
        return 0;
    }

    if (!g_activateTabCommand)
        return 0;

    DWORD_PTR ignored = 0;
    BOOL sent = SendMessageTimeoutW(frame, WM_COMMAND, g_activateTabCommand,
                                    reinterpret_cast<LPARAM>(tab),
                                    SMTO_ABORTIFHUNG, 1200, &ignored);
    HWND afterTab = FindWindowExW(frame, nullptr, WC_SHELLTAB, nullptr);
    Wh_Log(L"[ACTIVATE-TAB] frame=%p target=%p ok=%d (sent=%d)",
           frame, tab, (afterTab == tab) ? 1 : 0, sent ? 1 : 0);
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
        !(GetAsyncKeyState(VK_SHIFT) & 0x8000)) {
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
                    if (hThread)
                        CloseHandle(hThread);
                }
            }
        }
    }
    return hr;
}

static void InstallTabActivationHooks() {
    g_activateTabCommand =
        RegisterWindowMessageW(L"ExplorerSingleWindowTabsFast.ActivateTab.v1");
    if (!g_activateTabCommand)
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

    Wh_Log(L"[ACTIVATE-TAB] Hooks ready: findSW=%d cmd=%d order=%d tab=%d",
           FindWindowSW_Original ? 1 : 0,
           FrameCommand_Original ? 1 : 0,
           FrameTabOrder_Original ? 1 : 0,
           FrameBrowserTab_Original ? 1 : 0);
}
#else
static void InstallTabActivationHooks() {}
#endif

// ---------------------------------------------------------------------------
// Mod lifecycle
// ---------------------------------------------------------------------------
BOOL Wh_ModInit() {
    Wh_SetFunctionHook(reinterpret_cast<void*>(CreateWindowExW),
                        reinterpret_cast<void*>(CreateWindowExW_Hook),
                        reinterpret_cast<void**>(&CreateWindowExW_Original));
    Wh_SetFunctionHook(reinterpret_cast<void*>(ShowWindow),
                        reinterpret_cast<void*>(ShowWindow_Hook),
                        reinterpret_cast<void**>(&ShowWindow_Original));

    InstallTabActivationHooks();

    // Only install WH_KEYBOARD_LL in the primary shell explorer.exe process
    if (GetShellWindow() != nullptr) {
        DWORD shellPid = 0;
        GetWindowThreadProcessId(GetShellWindow(), &shellPid);
        if (shellPid == GetCurrentProcessId()) {
            g_hookThread = CreateThread(nullptr, 0, KeyboardHookThread,
                                        nullptr, 0, nullptr);
        }
    }
    return TRUE;
}

void Wh_ModUninit() {
    if (g_hookThread) {
        if (g_hookThreadId)
            PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, 2000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
        g_hookThreadId = 0;
    }
}

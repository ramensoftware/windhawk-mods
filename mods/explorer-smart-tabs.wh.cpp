// ==WindhawkMod==
// @id              explorer-smart-tabs
// @name            Explorer Smart Tabs
// @description     Opens folders as tabs in an existing Windows 11 File Explorer window and focuses already-open tabs instead of creating duplicates.
// @version         1.4.0
// @author          AFuatK
// @github          https://github.com/AFuatK
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshell32 -luuid -lshlwapi -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Smart Tabs

Forces Windows 11 File Explorer to open folders as tabs inside an existing Explorer window rather than spawning new windows.

## Key Features
* **Smart tab deduplication:** If a folder (including virtual shell folders like **This PC**) is already open in a tab, the mod switches to that existing tab instead of opening a duplicate.
* **Reuse open Home tab:** If an empty **Home** (`Giriş`) tab is already open, it can be navigated directly instead of creating another tab.
* **Middle-click tabs:** Optionally middle-click folders to open them in a tab (foreground or background), with independent desktop and deduplication options.
* **Quick escape & limits:** Hold `Shift` while double-clicking to force a new window, exclude specific folders (with optional subfolder matching), and cap maximum tabs per window.
* **Double-click empty space to go up:** Optionally navigate to the parent folder when double-clicking empty space inside File Explorer.
* **Safe dialog handling:** Strictly ignores **Open / Save As** dialogs (`#32770`) so file picking workflows are never interrupted.
* **No keyboard simulation:** Uses native COM (`IShellWindows`) and UI Automation (`IUIAutomation`) instead of sending `Ctrl+T`.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- deduplicateTabs: true
  $name: Focus existing tab instead of duplicating
  $description: If the folder is already open in a tab, switch to that tab instead of opening a new one.
- explorerDoubleClickMode: deduplicateOnly
  $name: Inside File Explorer double-click behavior
  $description: Controls what happens when double-clicking folders inside an open File Explorer window.
  $options:
  - deduplicateOnly: Switch if already open, otherwise stay in the same tab
  - newTab: Always open in a new tab
- reuseHomeTab: true
  $name: Reuse open Home tab
  $description: Navigate an already-open Home tab directly instead of opening another tab.
- shiftOpensNewWindow: true
  $name: Shift + double-click opens new window
  $description: Temporarily bypass tab opening when holding Shift while double-clicking a folder.
- targetWindow: first
  $name: Target Explorer window
  $description: Which existing File Explorer window receives the new tab when multiple windows are open.
  $options:
  - first: First found window
  - lastActive: Most recently active window
- focusWindow: true
  $name: Bring window to foreground
  $description: Restore and focus the target File Explorer window when opening or switching to a tab.
- captureDesktop: true
  $name: Capture desktop double-clicks
  $description: Intercept double-clicks on folders on the desktop and open them as tabs.
- doubleClickEmptyToGoUp: false
  $name: Double-click empty space to go up
  $description: Navigate up one folder level when double-clicking empty space inside File Explorer.
- includeVirtualFolders: true
  $name: Include virtual shell folders
  $description: "Handle virtual folders such as This PC (shell: and ::{CLSID} paths) as tabs."
- excludedPaths: [""]
  $name: Excluded folder paths
  $description: Folder paths (one per entry) that should always open in a new window instead of a tab.
- excludeSubfolders: false
  $name: Exclude subfolders of excluded paths
  $description: Also open subfolders inside any excluded folder path in a new window.
- maxTabsPerWindow: 0
  $name: Maximum tabs per window
  $description: Open a new Explorer window when the target window reaches this tab count (0 means unlimited, max 100).
- middleClickNewTab: false
  $name: Middle-click opens folder in tab
  $description: Open folders in a tab when clicked with the middle mouse button.
- middleClickOpenInBackground: true
  $name: Middle-click opens in background tab
  $description: Restore focus to the previously active tab after opening a folder via middle-click.
- middleClickCaptureDesktop: false
  $name: Middle-click captures desktop folders
  $description: Allow middle-click interception on folders located on the desktop.
- middleClickDeduplicate: true
  $name: Middle-click deduplicates open tabs
  $description: Switch to an already-open tab on middle-click instead of opening a duplicate.
- pollIntervalMs: 10
  $name: New tab poll interval (ms)
  $description: How often to check for the newly created tab (clamped between 1 and 200 ms).
- pollTimeoutMs: 1500
  $name: New tab poll timeout (ms)
  $description: Maximum time to wait for the newly created tab to register (clamped between 100 and 5000 ms).
- busyWaitMs: 40
  $name: Pre-navigation wait (ms)
  $description: Maximum time to wait for the new tab's initial Home load before navigating (clamped between 0 and 500 ms).
- enableLogging: false
  $name: Enable debug logging
  $description: Write diagnostic messages to the Windhawk log output.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shlobj.h>
#include <exdisp.h>
#include <shlwapi.h>
#include <servprov.h>
#include <uiautomation.h>
#include <string>
#include <vector>
#include <unordered_set>
#include <thread>
#include <atomic>
#include <mutex>
#include <algorithm>
#include <cwctype>

struct ModSettings {
    bool deduplicateTabs = true;
    std::wstring explorerDoubleClickMode = L"deduplicateonly";
    bool reuseHomeTab = true;
    bool shiftOpensNewWindow = true;
    std::wstring targetWindow = L"first";
    bool focusWindow = true;
    bool captureDesktop = true;
    bool doubleClickEmptyToGoUp = false;
    bool includeVirtualFolders = true;
    std::vector<std::wstring> excludedPaths;
    bool excludeSubfolders = false;
    int maxTabsPerWindow = 0;
    bool middleClickNewTab = false;
    bool middleClickOpenInBackground = true;
    bool middleClickCaptureDesktop = false;
    bool middleClickDeduplicate = true;
    int pollIntervalMs = 10;
    int pollTimeoutMs = 1500;
    int busyWaitMs = 40;
    bool enableLogging = false;
};

static HHOOK g_mouseHook = NULL;
static DWORD g_hookThreadId = 0;
static HANDLE g_hookThread = NULL;
static std::atomic<bool> g_isHandling{false};
static std::atomic<bool> g_captureDesktop{true};
static std::atomic<bool> g_middleClickNewTab{false};
static std::atomic<bool> g_middleClickCaptureDesktop{false};
static std::atomic<bool> g_shiftOpensNewWindow{true};

static std::mutex g_settingsMutex;
static ModSettings g_settings;

static DWORD g_lastClickTime = 0;
static POINT g_lastClickPos = {0, 0};

static std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](wchar_t c) { return static_cast<wchar_t>(std::towlower(c)); });
    return s;
}

static std::wstring TrimTrailingSlashes(std::wstring s) {
    while (!s.empty() && (s.back() == L'\\' || s.back() == L'/')) {
        s.pop_back();
    }
    return s;
}

static std::wstring DecodeUrlPath(const std::wstring& url) {
    wchar_t buf[MAX_PATH * 4] = {};
    DWORD size = static_cast<DWORD>(std::size(buf));
    if (SUCCEEDED(PathCreateFromUrlW(url.c_str(), buf, &size, 0))) {
        return std::wstring(buf);
    }
    return url;
}

static std::wstring NormalizePath(const std::wstring& path) {
    if (path.empty()) return L"";
    std::wstring lower = ToLower(path);
    if (lower.find(L"20d04fe0-3aea-1069-a2d8-08002b30309d") != std::wstring::npos ||
        lower == L"shell:mycomputerfolder") {
        return L"mycomputer";
    }
    if (lower.rfind(L"::{", 0) == 0 || lower.rfind(L"shell:", 0) == 0) {
        return lower;
    }
    std::wstring decoded = path;
    if (lower.rfind(L"file:///", 0) == 0) {
        decoded = DecodeUrlPath(path);
    }
    wchar_t full[MAX_PATH * 2] = {};
    if (GetFullPathNameW(decoded.c_str(), static_cast<DWORD>(std::size(full)), full, NULL) > 0) {
        return ToLower(TrimTrailingSlashes(full));
    }
    return ToLower(TrimTrailingSlashes(decoded));
}

static bool IsVirtualShellFolder(const std::wstring& path) {
    if (path.empty()) return false;
    std::wstring lower = ToLower(path);
    return (lower.rfind(L"::{", 0) == 0 || lower.rfind(L"shell:", 0) == 0);
}

static bool IsFolderOrVirtualShellFolder(const std::wstring& path) {
    if (path.empty()) return false;
    if (IsVirtualShellFolder(path)) {
        return true;
    }
    DWORD attr = GetFileAttributesW(path.c_str());
    return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_DIRECTORY) != 0);
}

static bool IsShortcutFile(const std::wstring& path) {
    if (path.size() < 4) return false;
    return ToLower(path.substr(path.size() - 4)) == L".lnk";
}

static std::wstring ResolveShortcutTarget(const std::wstring& lnkPath) {
    if (!IsShortcutFile(lnkPath)) return L"";

    IShellLinkW* pShellLink = NULL;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
                                IID_IShellLinkW, (void**)&pShellLink)) || !pShellLink) {
        return L"";
    }

    std::wstring resolved;
    IPersistFile* pPersistFile = NULL;
    if (SUCCEEDED(pShellLink->QueryInterface(IID_IPersistFile, (void**)&pPersistFile)) && pPersistFile) {
        if (SUCCEEDED(pPersistFile->Load(lnkPath.c_str(), STGM_READ))) {
            wchar_t targetBuf[MAX_PATH * 4] = {};
            if (SUCCEEDED(pShellLink->GetPath(targetBuf, static_cast<int>(std::size(targetBuf)), NULL, SLGP_RAWPATH)) &&
                targetBuf[0] != L'\0') {
                resolved = targetBuf;
            } else if (SUCCEEDED(pShellLink->GetPath(targetBuf, static_cast<int>(std::size(targetBuf)), NULL, SLGP_UNCPRIORITY)) &&
                       targetBuf[0] != L'\0') {
                resolved = targetBuf;
            }

            if (resolved.empty()) {
                PIDLIST_ABSOLUTE pidl = NULL;
                if (SUCCEEDED(pShellLink->GetIDList(&pidl)) && pidl) {
                    PWSTR parsingName = NULL;
                    if (SUCCEEDED(SHGetNameFromIDList(pidl, SIGDN_DESKTOPABSOLUTEPARSING, &parsingName)) && parsingName) {
                        resolved = parsingName;
                        CoTaskMemFree(parsingName);
                    }
                    CoTaskMemFree(pidl);
                }
            }
        }
        pPersistFile->Release();
    }
    pShellLink->Release();

    if (!resolved.empty() && resolved.find(L'%') != std::wstring::npos) {
        wchar_t expanded[MAX_PATH * 4] = {};
        DWORD len = ExpandEnvironmentStringsW(resolved.c_str(), expanded, static_cast<DWORD>(std::size(expanded)));
        if (len > 0 && len < std::size(expanded)) {
            resolved = expanded;
        }
    }

    return resolved;
}

static bool IsPathExcluded(const std::wstring& normalizedPath,
                           const std::vector<std::wstring>& excludedPaths,
                           bool excludeSubfolders) {
    if (normalizedPath.empty()) return false;
    for (const auto& ex : excludedPaths) {
        if (ex.empty()) continue;
        if (normalizedPath == ex) {
            return true;
        }
        if (excludeSubfolders &&
            normalizedPath.size() > ex.size() &&
            normalizedPath.compare(0, ex.size(), ex) == 0 &&
            normalizedPath[ex.size()] == L'\\') {
            return true;
        }
    }
    return false;
}

static std::wstring ConvertToNavigableTarget(const std::wstring& path) {
    std::wstring lower = ToLower(path);
    if (lower.find(L"20d04fe0-3aea-1069-a2d8-08002b30309d") != std::wstring::npos) {
        return L"shell:MyComputerFolder";
    }
    if (lower.rfind(L"::{", 0) == 0) {
        return L"shell:" + path;
    }
    return path;
}

static void LoadSettings() {
    ModSettings s;
    s.deduplicateTabs = Wh_GetIntSetting(L"deduplicateTabs") != 0;

    PCWSTR explorerMode = Wh_GetStringSetting(L"explorerDoubleClickMode");
    if (explorerMode && *explorerMode) {
        s.explorerDoubleClickMode = ToLower(explorerMode);
    }
    Wh_FreeStringSetting(explorerMode);
    if (s.explorerDoubleClickMode != L"newtab") {
        s.explorerDoubleClickMode = L"deduplicateonly";
    }

    s.reuseHomeTab = Wh_GetIntSetting(L"reuseHomeTab") != 0;
    s.shiftOpensNewWindow = Wh_GetIntSetting(L"shiftOpensNewWindow") != 0;

    PCWSTR targetWindow = Wh_GetStringSetting(L"targetWindow");
    if (targetWindow && *targetWindow) {
        s.targetWindow = ToLower(targetWindow);
    }
    Wh_FreeStringSetting(targetWindow);

    if (s.targetWindow != L"lastactive") {
        s.targetWindow = L"first";
    }

    s.focusWindow = Wh_GetIntSetting(L"focusWindow") != 0;
    s.captureDesktop = Wh_GetIntSetting(L"captureDesktop") != 0;
    s.doubleClickEmptyToGoUp = Wh_GetIntSetting(L"doubleClickEmptyToGoUp") != 0;
    s.includeVirtualFolders = Wh_GetIntSetting(L"includeVirtualFolders") != 0;

    for (int i = 0; ; i++) {
        PCWSTR rawPath = Wh_GetStringSetting(L"excludedPaths[%d]", i);
        if (!rawPath || !*rawPath) {
            Wh_FreeStringSetting(rawPath);
            break;
        }
        std::wstring normalized = NormalizePath(rawPath);
        if (!normalized.empty()) {
            s.excludedPaths.push_back(normalized);
        }
        Wh_FreeStringSetting(rawPath);
    }

    s.excludeSubfolders = Wh_GetIntSetting(L"excludeSubfolders") != 0;
    s.maxTabsPerWindow = std::clamp(Wh_GetIntSetting(L"maxTabsPerWindow"), 0, 100);
    s.middleClickNewTab = Wh_GetIntSetting(L"middleClickNewTab") != 0;
    s.middleClickOpenInBackground = Wh_GetIntSetting(L"middleClickOpenInBackground") != 0;
    s.middleClickCaptureDesktop = Wh_GetIntSetting(L"middleClickCaptureDesktop") != 0;
    s.middleClickDeduplicate = Wh_GetIntSetting(L"middleClickDeduplicate") != 0;

    s.pollIntervalMs = std::clamp(Wh_GetIntSetting(L"pollIntervalMs"), 1, 200);
    s.pollTimeoutMs = std::clamp(Wh_GetIntSetting(L"pollTimeoutMs"), 100, 5000);
    s.busyWaitMs = std::clamp(Wh_GetIntSetting(L"busyWaitMs"), 0, 500);
    s.enableLogging = Wh_GetIntSetting(L"enableLogging") != 0;

    g_captureDesktop.store(s.captureDesktop);
    g_middleClickNewTab.store(s.middleClickNewTab);
    g_middleClickCaptureDesktop.store(s.middleClickCaptureDesktop);
    g_shiftOpensNewWindow.store(s.shiftOpensNewWindow);
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(s);
    }
}

static ModSettings GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

static std::wstring GetWindowClassNameStr(HWND hwnd) {
    wchar_t cls[64] = {};
    GetClassNameW(hwnd, cls, 64);
    return cls;
}

static std::wstring BstrToWstring(BSTR b) {
    if (!b) return L"";
    return std::wstring(b, SysStringLen(b));
}

static void NavigateBrowserTo(IWebBrowser2* pBrowser, const std::wstring& navTarget) {
    if (!pBrowser || navTarget.empty()) return;
    VARIANT vUrl, vEmpty;
    VariantInit(&vUrl);
    VariantInit(&vEmpty);
    vUrl.vt = VT_BSTR;
    vUrl.bstrVal = SysAllocString(navTarget.c_str());
    pBrowser->Navigate2(&vUrl, &vEmpty, &vEmpty, &vEmpty, &vEmpty);
    VariantClear(&vUrl);
}

static std::wstring GetSelectedPathFromWebBrowser(IWebBrowser2* pBrowser) {
    if (!pBrowser) return L"";
    IDispatch* pDocDisp = NULL;
    if (FAILED(pBrowser->get_Document(&pDocDisp)) || !pDocDisp) return L"";

    IShellFolderViewDual* pFolderView = NULL;
    HRESULT hr = pDocDisp->QueryInterface(IID_IShellFolderViewDual, (void**)&pFolderView);
    pDocDisp->Release();
    if (FAILED(hr) || !pFolderView) return L"";

    FolderItems* pSelected = NULL;
    hr = pFolderView->SelectedItems(&pSelected);
    pFolderView->Release();
    if (FAILED(hr) || !pSelected) return L"";

    long count = 0;
    std::wstring result;
    if (SUCCEEDED(pSelected->get_Count(&count)) && count == 1) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = 0;
        FolderItem* pItem = NULL;
        if (SUCCEEDED(pSelected->Item(idx, &pItem)) && pItem) {
            BSTR pathBstr = NULL;
            if (SUCCEEDED(pItem->get_Path(&pathBstr)) && pathBstr) {
                result = BstrToWstring(pathBstr);
                SysFreeString(pathBstr);
            }
            pItem->Release();
        }
    }
    pSelected->Release();
    return result;
}

static std::wstring GetItemPathByNameFromWebBrowser(IWebBrowser2* pBrowser, const std::wstring& itemName) {
    if (!pBrowser || itemName.empty()) return L"";
    IDispatch* pDocDisp = NULL;
    if (FAILED(pBrowser->get_Document(&pDocDisp)) || !pDocDisp) return L"";

    IShellFolderViewDual* pFolderView = NULL;
    HRESULT hr = pDocDisp->QueryInterface(IID_IShellFolderViewDual, (void**)&pFolderView);
    pDocDisp->Release();
    if (FAILED(hr) || !pFolderView) return L"";

    Folder* pFolder = NULL;
    hr = pFolderView->get_Folder(&pFolder);
    pFolderView->Release();
    if (FAILED(hr) || !pFolder) return L"";

    std::wstring result;
    BSTR bName = SysAllocString(itemName.c_str());
    FolderItem* pItem = NULL;
    if (bName && SUCCEEDED(pFolder->ParseName(bName, &pItem)) && pItem) {
        BSTR pathBstr = NULL;
        if (SUCCEEDED(pItem->get_Path(&pathBstr)) && pathBstr) {
            result = BstrToWstring(pathBstr);
            SysFreeString(pathBstr);
        }
        pItem->Release();
    }
    if (bName) SysFreeString(bName);
    pFolder->Release();
    return result;
}

static std::wstring GetSelfPathFromWebBrowser(IWebBrowser2* pBrowser) {
    if (!pBrowser) return L"";
    IDispatch* pDocDisp = NULL;
    if (FAILED(pBrowser->get_Document(&pDocDisp)) || !pDocDisp) return L"";

    IShellFolderViewDual* pFolderView = NULL;
    HRESULT hr = pDocDisp->QueryInterface(IID_IShellFolderViewDual, (void**)&pFolderView);
    pDocDisp->Release();
    if (FAILED(hr) || !pFolderView) return L"";

    Folder* pFolder = NULL;
    hr = pFolderView->get_Folder(&pFolder);
    pFolderView->Release();
    if (FAILED(hr) || !pFolder) return L"";

    Folder2* pFolder2 = NULL;
    hr = pFolder->QueryInterface(IID_Folder2, (void**)&pFolder2);
    pFolder->Release();
    if (FAILED(hr) || !pFolder2) return L"";

    FolderItem* pSelf = NULL;
    std::wstring result;
    if (SUCCEEDED(pFolder2->get_Self(&pSelf)) && pSelf) {
        BSTR pathBstr = NULL;
        if (SUCCEEDED(pSelf->get_Path(&pathBstr)) && pathBstr) {
            result = BstrToWstring(pathBstr);
            SysFreeString(pathBstr);
        }
        pSelf->Release();
    }
    pFolder2->Release();
    return result;
}

static bool IsHomeTab(IWebBrowser2* pBrowser) {
    if (!pBrowser) return false;
    BSTR locUrl = NULL, locName = NULL;
    pBrowser->get_LocationURL(&locUrl);
    pBrowser->get_LocationName(&locName);
    std::wstring urlLower = ToLower(BstrToWstring(locUrl));
    std::wstring nameLower = ToLower(BstrToWstring(locName));
    if (locUrl) SysFreeString(locUrl);
    if (locName) SysFreeString(locName);

    std::wstring selfLower = ToLower(GetSelfPathFromWebBrowser(pBrowser));
    if (urlLower.find(L"f874310e-b6b7-47dc-bc84-b9e6b38f5903") != std::wstring::npos ||
        selfLower.find(L"f874310e-b6b7-47dc-bc84-b9e6b38f5903") != std::wstring::npos) {
        return true;
    }
    if (urlLower.empty() && selfLower.empty() &&
        (nameLower == L"giriş" || nameLower == L"home")) {
        return true;
    }
    return false;
}

static HWND GetUniqueTabKey(IWebBrowser2* pBrowser, HWND mainHwnd) {
    if (!pBrowser) return NULL;
    IServiceProvider* pSp = NULL;
    if (FAILED(pBrowser->QueryInterface(IID_IServiceProvider, (void**)&pSp)) || !pSp) {
        return NULL;
    }

    HWND key = NULL;
    IShellBrowser* pSb = NULL;
    if (SUCCEEDED(pSp->QueryService(SID_STopLevelBrowser, IID_IShellBrowser, (void**)&pSb)) && pSb) {
        HWND tabHwnd = NULL;
        if (SUCCEEDED(pSb->GetWindow(&tabHwnd)) && tabHwnd && tabHwnd != mainHwnd) {
            key = tabHwnd;
        } else {
            IShellView* pView = NULL;
            if (SUCCEEDED(pSb->QueryActiveShellView(&pView)) && pView) {
                HWND viewHwnd = NULL;
                if (SUCCEEDED(pView->GetWindow(&viewHwnd)) && viewHwnd) {
                    key = viewHwnd;
                }
                pView->Release();
            }
        }
        pSb->Release();
    }
    pSp->Release();
    return key;
}

static IWebBrowser2* FindBrowserForClick(IShellWindows* pShellWindows, HWND clickedRootHwnd, HWND clickedHwnd) {
    if (!pShellWindows || !clickedRootHwnd || !clickedHwnd) return NULL;
    long count = 0;
    if (FAILED(pShellWindows->get_Count(&count))) return NULL;

    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = i;
        IDispatch* pDisp = NULL;
        if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
            IWebBrowser2* pBrowser = NULL;
            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                SHANDLE_PTR hwnd = 0;
                if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == clickedRootHwnd) {
                    HWND tabKey = GetUniqueTabKey(pBrowser, clickedRootHwnd);
                    if (tabKey && (tabKey == clickedHwnd || IsChild(tabKey, clickedHwnd))) {
                        pDisp->Release();
                        return pBrowser;
                    }
                }
                pBrowser->Release();
            }
            pDisp->Release();
        }
    }
    return NULL;
}

static IWebBrowser2* FindDesktopBrowser(IShellWindows* pShellWindows) {
    if (!pShellWindows) return NULL;
    VARIANT empty;
    VariantInit(&empty);
    long hwndDesktop = 0;
    IDispatch* pDisp = NULL;
    if (SUCCEEDED(pShellWindows->FindWindowSW(&empty, &empty, SWC_DESKTOP, &hwndDesktop, SWFO_NEEDDISPATCH, &pDisp)) && pDisp) {
        IWebBrowser2* pBrowser = NULL;
        pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser);
        pDisp->Release();
        return pBrowser;
    }
    return NULL;
}

static std::wstring GetSelectedPathForSource(IShellWindows* pShellWindows, HWND clickedRootHwnd, bool isDesktopClick) {
    if (isDesktopClick) {
        IWebBrowser2* pBrowser = FindDesktopBrowser(pShellWindows);
        if (pBrowser) {
            std::wstring path = GetSelectedPathFromWebBrowser(pBrowser);
            pBrowser->Release();
            return path;
        }
        return L"";
    }

    long count = 0;
    if (FAILED(pShellWindows->get_Count(&count))) return L"";

    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = i;
        IDispatch* pDisp = NULL;
        if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
            IWebBrowser2* pBrowser = NULL;
            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                SHANDLE_PTR hwnd = 0;
                if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == clickedRootHwnd) {
                    std::wstring path = GetSelectedPathFromWebBrowser(pBrowser);
                    pBrowser->Release();
                    pDisp->Release();
                    if (!path.empty()) return path;
                } else {
                    pBrowser->Release();
                }
            }
            pDisp->Release();
        }
    }
    return L"";
}

static std::wstring GetItemNameAtPoint(IUIAutomation* pUia, POINT pt) {
    if (!pUia) return L"";
    IUIAutomationElement* pEl = NULL;
    if (FAILED(pUia->ElementFromPoint(pt, &pEl)) || !pEl) return L"";

    IUIAutomationTreeWalker* pWalker = NULL;
    pUia->get_ControlViewWalker(&pWalker);

    std::wstring result;
    IUIAutomationElement* pCur = pEl;
    pCur->AddRef();

    for (int depth = 0; depth < 4 && pCur; depth++) {
        CONTROLTYPEID ct = 0;
        if (SUCCEEDED(pCur->get_CurrentControlType(&ct)) && ct == UIA_ListItemControlTypeId) {
            BSTR name = NULL;
            if (SUCCEEDED(pCur->get_CurrentName(&name)) && name) {
                result = BstrToWstring(name);
                SysFreeString(name);
            }
            break;
        }
        IUIAutomationElement* pParent = NULL;
        if (pWalker && SUCCEEDED(pWalker->GetParentElement(pCur, &pParent)) && pParent) {
            pCur->Release();
            pCur = pParent;
        } else {
            break;
        }
    }

    if (pCur) pCur->Release();
    if (pWalker) pWalker->Release();
    pEl->Release();
    return result;
}

static HWND GetExistingExplorerHwnd(IShellWindows* pShellWindows, const std::wstring& targetMode,
                                    HWND clickedRootHwnd, bool isDesktopClick) {
    long count = 0;
    if (FAILED(pShellWindows->get_Count(&count))) return NULL;

    HWND firstHwnd = NULL;
    std::unordered_set<HWND> explorerHwnds;

    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = i;
        IDispatch* pDisp = NULL;
        if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
            IWebBrowser2* pBrowser = NULL;
            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                BSTR fullName = NULL;
                if (SUCCEEDED(pBrowser->get_FullName(&fullName)) && fullName) {
                    std::wstring fn = ToLower(BstrToWstring(fullName));
                    SysFreeString(fullName);
                    if (fn.size() >= 12 && fn.compare(fn.size() - 12, 12, L"explorer.exe") == 0) {
                        SHANDLE_PTR hwnd = 0;
                        if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && hwnd != 0) {
                            HWND candidate = reinterpret_cast<HWND>(hwnd);
                            if (!firstHwnd) {
                                firstHwnd = candidate;
                                if (targetMode == L"first") {
                                    pBrowser->Release();
                                    pDisp->Release();
                                    return firstHwnd;
                                }
                            }
                            explorerHwnds.insert(candidate);
                        }
                    }
                }
                pBrowser->Release();
            }
            pDisp->Release();
        }
    }

    if (explorerHwnds.empty()) return NULL;

    if (targetMode == L"lastactive") {
        if (!isDesktopClick && clickedRootHwnd && explorerHwnds.find(clickedRootHwnd) != explorerHwnds.end()) {
            return clickedRootHwnd;
        }
        for (HWND w = GetTopWindow(NULL); w != NULL; w = GetWindow(w, GW_HWNDNEXT)) {
            if (explorerHwnds.find(w) != explorerHwnds.end()) {
                return w;
            }
        }
    }

    return firstHwnd;
}

static bool InvokeNewTabButton(IUIAutomation* pUia, HWND mainHwnd) {
    IUIAutomationElement* pRoot = NULL;
    if (FAILED(pUia->ElementFromHandle(mainHwnd, &pRoot)) || !pRoot) return false;

    VARIANT varAddId;
    VariantInit(&varAddId);
    varAddId.vt = VT_BSTR;
    varAddId.bstrVal = SysAllocString(L"AddButton");

    IUIAutomationCondition* pCond = NULL;
    IUIAutomationElement* pAddBtn = NULL;
    if (SUCCEEDED(pUia->CreatePropertyCondition(UIA_AutomationIdPropertyId, varAddId, &pCond)) && pCond) {
        pRoot->FindFirst(TreeScope_Descendants, pCond, &pAddBtn);
        pCond->Release();
    }
    VariantClear(&varAddId);

    if (!pAddBtn) {
        VARIANT varBtn;
        VariantInit(&varBtn);
        varBtn.vt = VT_I4;
        varBtn.lVal = UIA_ButtonControlTypeId;
        IUIAutomationCondition* pBtnCond = NULL;
        IUIAutomationElementArray* pBtns = NULL;
        if (SUCCEEDED(pUia->CreatePropertyCondition(UIA_ControlTypePropertyId, varBtn, &pBtnCond)) && pBtnCond) {
            if (SUCCEEDED(pRoot->FindAll(TreeScope_Descendants, pBtnCond, &pBtns)) && pBtns) {
                int len = 0;
                pBtns->get_Length(&len);
                for (int i = 0; i < len; i++) {
                    IUIAutomationElement* pEl = NULL;
                    if (SUCCEEDED(pBtns->GetElement(i, &pEl)) && pEl) {
                        BSTR name = NULL, autoId = NULL;
                        pEl->get_CurrentName(&name);
                        pEl->get_CurrentAutomationId(&autoId);
                        std::wstring nameL = ToLower(BstrToWstring(name));
                        std::wstring idL = ToLower(BstrToWstring(autoId));
                        if (name) SysFreeString(name);
                        if (autoId) SysFreeString(autoId);

                        if (nameL.find(L"yeni sekme") != std::wstring::npos ||
                            nameL.find(L"add new tab") != std::wstring::npos ||
                            nameL.find(L"new tab") != std::wstring::npos ||
                            idL.find(L"add") != std::wstring::npos) {
                            pAddBtn = pEl;
                            break;
                        }
                        pEl->Release();
                    }
                }
                pBtns->Release();
            }
            pBtnCond->Release();
        }
    }

    bool invoked = false;
    if (pAddBtn) {
        IUIAutomationInvokePattern* pInvoke = NULL;
        if (SUCCEEDED(pAddBtn->GetCurrentPatternAs(UIA_InvokePatternId, IID_IUIAutomationInvokePattern, (void**)&pInvoke)) && pInvoke) {
            invoked = SUCCEEDED(pInvoke->Invoke());
            pInvoke->Release();
        }
        pAddBtn->Release();
    }
    pRoot->Release();
    return invoked;
}

static bool SelectTabElement(IUIAutomationElement* pTargetTab) {
    if (!pTargetTab) return false;
    bool switched = false;
    IUIAutomationSelectionItemPattern* pSel = NULL;
    if (SUCCEEDED(pTargetTab->GetCurrentPatternAs(UIA_SelectionItemPatternId, IID_IUIAutomationSelectionItemPattern, (void**)&pSel)) && pSel) {
        switched = SUCCEEDED(pSel->Select());
        pSel->Release();
    }
    if (!switched) {
        IUIAutomationInvokePattern* pInv = NULL;
        if (SUCCEEDED(pTargetTab->GetCurrentPatternAs(UIA_InvokePatternId, IID_IUIAutomationInvokePattern, (void**)&pInv)) && pInv) {
            switched = SUCCEEDED(pInv->Invoke());
            pInv->Release();
        }
    }
    if (!switched) {
        switched = SUCCEEDED(pTargetTab->SetFocus());
    }
    return switched;
}

static bool SelectTabByNameOrIndex(IUIAutomation* pUia, HWND mainHwnd, int matchingIndex,
                                   const std::wstring& matchingLocationName, const std::wstring& rawTargetPath) {
    IUIAutomationElement* pRoot = NULL;
    if (FAILED(pUia->ElementFromHandle(mainHwnd, &pRoot)) || !pRoot) return false;

    VARIANT varTab;
    VariantInit(&varTab);
    varTab.vt = VT_I4;
    varTab.lVal = UIA_TabItemControlTypeId;
    IUIAutomationCondition* pTabCond = NULL;
    IUIAutomationElementArray* pTabs = NULL;
    bool switched = false;

    if (SUCCEEDED(pUia->CreatePropertyCondition(UIA_ControlTypePropertyId, varTab, &pTabCond)) && pTabCond) {
        if (SUCCEEDED(pRoot->FindAll(TreeScope_Descendants, pTabCond, &pTabs)) && pTabs) {
            int len = 0;
            pTabs->get_Length(&len);

            std::wstring folderName;
            std::wstring rawLower = ToLower(rawTargetPath);
            if (rawLower.find(L"20d04fe0-3aea-1069-a2d8-08002b30309d") != std::wstring::npos) {
                folderName = L"bu bilgisayar";
            } else if (!rawLower.empty() && rawLower.rfind(L"::{", 0) != 0) {
                std::wstring trimmed = TrimTrailingSlashes(rawTargetPath);
                size_t slash = trimmed.find_last_of(L"\\/");
                folderName = ToLower(slash != std::wstring::npos ? trimmed.substr(slash + 1) : trimmed);
            }

            std::wstring locLower = ToLower(matchingLocationName);
            IUIAutomationElement* pTargetTab = NULL;

            for (int i = 0; i < len && !pTargetTab; i++) {
                IUIAutomationElement* pEl = NULL;
                if (SUCCEEDED(pTabs->GetElement(i, &pEl)) && pEl) {
                    BSTR name = NULL;
                    pEl->get_CurrentName(&name);
                    std::wstring n = ToLower(BstrToWstring(name));
                    if (name) SysFreeString(name);

                    if ((!locLower.empty() && n == locLower) || (!folderName.empty() && n == folderName)) {
                        pTargetTab = pEl;
                        break;
                    }
                    pEl->Release();
                }
            }

            if (!pTargetTab && !folderName.empty()) {
                for (int i = 0; i < len; i++) {
                    IUIAutomationElement* pEl = NULL;
                    if (SUCCEEDED(pTabs->GetElement(i, &pEl)) && pEl) {
                        BSTR name = NULL;
                        pEl->get_CurrentName(&name);
                        std::wstring n = ToLower(BstrToWstring(name));
                        if (name) SysFreeString(name);

                        if (n.rfind(folderName, 0) == 0) {
                            pTargetTab = pEl;
                            break;
                        }
                        pEl->Release();
                    }
                }
            }

            if (!pTargetTab && matchingIndex >= 0 && matchingIndex < len) {
                pTabs->GetElement(matchingIndex, &pTargetTab);
            }

            if (pTargetTab) {
                switched = SelectTabElement(pTargetTab);
                pTargetTab->Release();
            }
            pTabs->Release();
        }
        pTabCond->Release();
    }
    pRoot->Release();
    return switched;
}

static IUIAutomationElement* GetCurrentlySelectedTabElement(IUIAutomation* pUia, HWND mainHwnd) {
    IUIAutomationElement* pRoot = NULL;
    if (FAILED(pUia->ElementFromHandle(mainHwnd, &pRoot)) || !pRoot) return NULL;

    VARIANT varTab;
    VariantInit(&varTab);
    varTab.vt = VT_I4;
    varTab.lVal = UIA_TabItemControlTypeId;
    IUIAutomationCondition* pTabCond = NULL;
    IUIAutomationElementArray* pTabs = NULL;
    IUIAutomationElement* pSelected = NULL;

    if (SUCCEEDED(pUia->CreatePropertyCondition(UIA_ControlTypePropertyId, varTab, &pTabCond)) && pTabCond) {
        if (SUCCEEDED(pRoot->FindAll(TreeScope_Descendants, pTabCond, &pTabs)) && pTabs) {
            int len = 0;
            pTabs->get_Length(&len);
            for (int i = 0; i < len; i++) {
                IUIAutomationElement* pEl = NULL;
                if (SUCCEEDED(pTabs->GetElement(i, &pEl)) && pEl) {
                    IUIAutomationSelectionItemPattern* pSel = NULL;
                    if (SUCCEEDED(pEl->GetCurrentPatternAs(UIA_SelectionItemPatternId, IID_IUIAutomationSelectionItemPattern, (void**)&pSel)) && pSel) {
                        BOOL isSel = FALSE;
                        if (SUCCEEDED(pSel->get_CurrentIsSelected(&isSel)) && isSel) {
                            pSelected = pEl;
                            pSel->Release();
                            break;
                        }
                        pSel->Release();
                    }
                    pEl->Release();
                }
            }
            pTabs->Release();
        }
        pTabCond->Release();
    }
    pRoot->Release();
    return pSelected;
}

static bool SwitchToExistingTab(IShellWindows* pShellWindows, IUIAutomation* pUia, HWND mainHwnd,
                                const std::wstring& normalizedTarget, const std::wstring& rawTargetPath) {
    int matchingIndex = -1;
    std::wstring matchingLocationName;
    int tabIdx = 0;

    long count = 0;
    if (SUCCEEDED(pShellWindows->get_Count(&count))) {
        for (long i = 0; i < count; i++) {
            VARIANT idx;
            VariantInit(&idx);
            idx.vt = VT_I4;
            idx.lVal = i;
            IDispatch* pDisp = NULL;
            if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                IWebBrowser2* pBrowser = NULL;
                if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                    SHANDLE_PTR hwnd = 0;
                    if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == mainHwnd) {
                        BSTR locUrl = NULL, locName = NULL;
                        pBrowser->get_LocationURL(&locUrl);
                        pBrowser->get_LocationName(&locName);
                        std::wstring normUrl = NormalizePath(BstrToWstring(locUrl));
                        std::wstring normSelf = NormalizePath(GetSelfPathFromWebBrowser(pBrowser));
                        std::wstring nameStr = BstrToWstring(locName);
                        if (locUrl) SysFreeString(locUrl);
                        if (locName) SysFreeString(locName);

                        if ((!normUrl.empty() && normUrl == normalizedTarget) ||
                            (!normSelf.empty() && normSelf == normalizedTarget)) {
                            matchingIndex = tabIdx;
                            matchingLocationName = nameStr;
                            pBrowser->Release();
                            pDisp->Release();
                            break;
                        }
                        tabIdx++;
                    }
                    pBrowser->Release();
                }
                pDisp->Release();
            }
        }
    }

    if (matchingIndex < 0) return false;
    return SelectTabByNameOrIndex(pUia, mainHwnd, matchingIndex, matchingLocationName, rawTargetPath);
}

static bool ReuseOpenHomeTab(IShellWindows* pShellWindows, IUIAutomation* pUia, HWND mainHwnd,
                             const std::wstring& navTarget, bool switchToTab, bool enableLogging) {
    int tabIdx = 0;
    long count = 0;
    if (FAILED(pShellWindows->get_Count(&count))) return false;

    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = i;
        IDispatch* pDisp = NULL;
        if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
            IWebBrowser2* pBrowser = NULL;
            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                SHANDLE_PTR hwnd = 0;
                if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == mainHwnd) {
                    if (IsHomeTab(pBrowser)) {
                        BSTR locName = NULL;
                        pBrowser->get_LocationName(&locName);
                        std::wstring nameStr = BstrToWstring(locName);
                        if (locName) SysFreeString(locName);

                        if (enableLogging) {
                            Wh_Log(L"Reusing open Home tab (idx=%d) for: %s", tabIdx, navTarget.c_str());
                        }
                        if (switchToTab) {
                            SelectTabByNameOrIndex(pUia, mainHwnd, tabIdx, nameStr, L"");
                        }
                        NavigateBrowserTo(pBrowser, navTarget);
                        pBrowser->Release();
                        pDisp->Release();
                        return true;
                    }
                    tabIdx++;
                }
                pBrowser->Release();
            }
            pDisp->Release();
        }
    }
    return false;
}

static void NavigateUpOneLevel(IWebBrowser2* pBrowser, bool enableLogging) {
    if (!pBrowser) return;

    std::wstring currentNorm = NormalizePath(GetSelfPathFromWebBrowser(pBrowser));
    if (currentNorm.empty()) {
        if (enableLogging) {
            Wh_Log(L"Cannot go up: current folder path is empty (e.g. Home).");
        }
        return;
    }

    IDispatch* pDocDisp = NULL;
    if (FAILED(pBrowser->get_Document(&pDocDisp)) || !pDocDisp) return;

    IShellFolderViewDual* pFolderView = NULL;
    HRESULT hr = pDocDisp->QueryInterface(IID_IShellFolderViewDual, (void**)&pFolderView);
    pDocDisp->Release();
    if (FAILED(hr) || !pFolderView) return;

    Folder* pFolder = NULL;
    hr = pFolderView->get_Folder(&pFolder);
    pFolderView->Release();
    if (FAILED(hr) || !pFolder) return;

    Folder* pParent = NULL;
    hr = pFolder->get_ParentFolder(&pParent);
    pFolder->Release();
    if (FAILED(hr) || !pParent) return;

    Folder2* pParent2 = NULL;
    hr = pParent->QueryInterface(IID_Folder2, (void**)&pParent2);
    pParent->Release();
    if (FAILED(hr) || !pParent2) return;

    FolderItem* pSelf = NULL;
    std::wstring parentPath;
    if (SUCCEEDED(pParent2->get_Self(&pSelf)) && pSelf) {
        BSTR pathBstr = NULL;
        if (SUCCEEDED(pSelf->get_Path(&pathBstr)) && pathBstr) {
            parentPath = BstrToWstring(pathBstr);
            SysFreeString(pathBstr);
        }
        pSelf->Release();
    }
    pParent2->Release();

    std::wstring parentNorm = NormalizePath(parentPath);
    if (parentPath.empty() || parentNorm == currentNorm) {
        if (enableLogging) {
            Wh_Log(L"Cannot go up further from: %s", currentNorm.c_str());
        }
        return;
    }

    std::wstring navTarget = ConvertToNavigableTarget(parentPath);
    if (enableLogging) {
        Wh_Log(L"Navigating up to parent folder: %s", navTarget.c_str());
    }
    NavigateBrowserTo(pBrowser, navTarget);
}

static void ForceForegroundWindow(HWND targetHwnd) {
    if (!targetHwnd) return;
    if (IsIconic(targetHwnd)) {
        ShowWindow(targetHwnd, SW_RESTORE);
    }

    HWND fgHwnd = GetForegroundWindow();
    DWORD fgThread = fgHwnd ? GetWindowThreadProcessId(fgHwnd, NULL) : 0;
    DWORD curThread = GetCurrentThreadId();
    DWORD targetThread = GetWindowThreadProcessId(targetHwnd, NULL);

    bool attachedFg = false;
    bool attachedTarget = false;
    if (fgThread && fgThread != curThread) {
        attachedFg = AttachThreadInput(curThread, fgThread, TRUE) != 0;
    }
    if (targetThread && targetThread != curThread && targetThread != fgThread) {
        attachedTarget = AttachThreadInput(curThread, targetThread, TRUE) != 0;
    }

    BringWindowToTop(targetHwnd);
    SetForegroundWindow(targetHwnd);
    SetActiveWindow(targetHwnd);

    if (GetForegroundWindow() != targetHwnd) {
        SetWindowPos(targetHwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
        SetWindowPos(targetHwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
        SetForegroundWindow(targetHwnd);
    }

    if (attachedTarget) AttachThreadInput(curThread, targetThread, FALSE);
    if (attachedFg) AttachThreadInput(curThread, fgThread, FALSE);
}

static void LaunchNewExplorerWindow(IShellWindows* pShellWindows, const std::wstring& navTarget,
                                    bool focusNewWindow, const ModSettings& settings) {
    std::unordered_set<HWND> existingWindows;
    if (focusNewWindow && pShellWindows) {
        long count = 0;
        if (SUCCEEDED(pShellWindows->get_Count(&count))) {
            for (long i = 0; i < count; i++) {
                VARIANT idx;
                VariantInit(&idx);
                idx.vt = VT_I4;
                idx.lVal = i;
                IDispatch* pDisp = NULL;
                if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                    IWebBrowser2* pBrowser = NULL;
                    if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                        SHANDLE_PTR hwnd = 0;
                        if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && hwnd != 0) {
                            existingWindows.insert(reinterpret_cast<HWND>(hwnd));
                        }
                        pBrowser->Release();
                    }
                    pDisp->Release();
                }
            }
        }
    }

    if (focusNewWindow) {
        AllowSetForegroundWindow(ASFW_ANY);
    }
    ShellExecuteW(NULL, L"open", L"explorer.exe", (L"\"" + navTarget + L"\"").c_str(), NULL, SW_SHOWNORMAL);

    if (!focusNewWindow || !pShellWindows) return;

    const int pollStepMs = 5;
    const int maxAttempts = 240; // max 1200 ms, returns immediately once found
    for (int attempt = 0; attempt < maxAttempts; attempt++) {
        Sleep(pollStepMs);
        HWND newHwnd = NULL;
        long count = 0;
        if (SUCCEEDED(pShellWindows->get_Count(&count))) {
            for (long i = 0; i < count; i++) {
                VARIANT idx;
                VariantInit(&idx);
                idx.vt = VT_I4;
                idx.lVal = i;
                IDispatch* pDisp = NULL;
                if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                    IWebBrowser2* pBrowser = NULL;
                    if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                        SHANDLE_PTR hwnd = 0;
                        if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && hwnd != 0) {
                            HWND candidate = reinterpret_cast<HWND>(hwnd);
                            if (existingWindows.find(candidate) == existingWindows.end()) {
                                newHwnd = candidate;
                                pBrowser->Release();
                                pDisp->Release();
                                break;
                            }
                        }
                        pBrowser->Release();
                    }
                    pDisp->Release();
                }
            }
        }
        if (newHwnd) {
            ForceForegroundWindow(newHwnd);
            if (settings.enableLogging) {
                Wh_Log(L"Focused new Explorer window HWND: %p (fg=%p)", newHwnd, GetForegroundWindow());
            }
            return;
        }
    }
}

static void OpenFolderInTabOrWindow(IShellWindows* pShellWindows, IUIAutomation* pUia,
                                    const ModSettings& settings, HWND clickedRootHwnd,
                                    bool isDesktopClick, const std::wstring& rawInputPath,
                                    bool isMiddleClick, bool shiftHeld,
                                    IWebBrowser2* pClickedBrowser) {
    std::wstring rawTargetPath = rawInputPath;
    if (IsShortcutFile(rawInputPath)) {
        std::wstring resolved = ResolveShortcutTarget(rawInputPath);
        if (!resolved.empty() && IsFolderOrVirtualShellFolder(resolved)) {
            if (settings.enableLogging) {
                Wh_Log(L"Resolved shortcut: %s -> %s", rawInputPath.c_str(), resolved.c_str());
            }
            rawTargetPath = resolved;
        } else {
            if (!isMiddleClick) {
                ShellExecuteW(NULL, L"open", rawInputPath.c_str(), NULL, NULL, SW_SHOWNORMAL);
            }
            return;
        }
    }

    bool isVirtual = IsVirtualShellFolder(rawTargetPath);
    std::wstring navTarget = ConvertToNavigableTarget(rawTargetPath);
    std::wstring normalizedTarget = NormalizePath(rawTargetPath);
    bool openInBackground = isMiddleClick && settings.middleClickOpenInBackground;
    bool focusNewWindow = settings.focusWindow && !openInBackground;

    if (!IsFolderOrVirtualShellFolder(rawTargetPath)) {
        if (!isMiddleClick) {
            DWORD attr = GetFileAttributesW(rawTargetPath.c_str());
            if (attr != INVALID_FILE_ATTRIBUTES && ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0)) {
                ShellExecuteW(NULL, L"open", rawTargetPath.c_str(), NULL, NULL, SW_SHOWNORMAL);
            }
        }
        return;
    }

    if (shiftHeld && settings.shiftOpensNewWindow) {
        if (settings.enableLogging) {
            Wh_Log(L"Shift held; opening in new window: %s", rawTargetPath.c_str());
        }
        LaunchNewExplorerWindow(pShellWindows, navTarget, focusNewWindow, settings);
        return;
    }

    if (isVirtual && !settings.includeVirtualFolders) {
        if (settings.enableLogging) {
            Wh_Log(L"Skipping virtual folder due to settings: %s", rawTargetPath.c_str());
        }
        LaunchNewExplorerWindow(pShellWindows, navTarget, focusNewWindow, settings);
        return;
    }

    if (IsPathExcluded(normalizedTarget, settings.excludedPaths, settings.excludeSubfolders)) {
        if (settings.enableLogging) {
            Wh_Log(L"Opening excluded path in new window: %s", rawTargetPath.c_str());
        }
        LaunchNewExplorerWindow(pShellWindows, navTarget, focusNewWindow, settings);
        return;
    }

    HWND mainHwnd = GetExistingExplorerHwnd(pShellWindows, settings.targetWindow, clickedRootHwnd, isDesktopClick);
    if (!mainHwnd) {
        if (settings.enableLogging) {
            Wh_Log(L"No existing Explorer window found; opening new window.");
        }
        LaunchNewExplorerWindow(pShellWindows, navTarget, focusNewWindow, settings);
        return;
    }

    if (settings.enableLogging) {
        Wh_Log(L"Target Explorer HWND: %p (mode=%s, middle=%d)", mainHwnd, settings.targetWindow.c_str(), isMiddleClick ? 1 : 0);
    }

    bool deduplicate = isMiddleClick ? settings.middleClickDeduplicate : settings.deduplicateTabs;

    if (settings.focusWindow && !openInBackground) {
        ShowWindow(mainHwnd, SW_RESTORE);
        SetForegroundWindow(mainHwnd);
        Sleep(15);
    }

    if (deduplicate && SwitchToExistingTab(pShellWindows, pUia, mainHwnd, normalizedTarget, rawTargetPath)) {
        if (settings.enableLogging) {
            Wh_Log(L"Switched to existing tab for: %s", normalizedTarget.c_str());
        }
        return;
    }

    if (!isDesktopClick && !isMiddleClick &&
        settings.explorerDoubleClickMode == L"deduplicateonly" &&
        pClickedBrowser) {
        if (settings.enableLogging) {
            Wh_Log(L"Navigating current tab in-place to: %s", navTarget.c_str());
        }
        NavigateBrowserTo(pClickedBrowser, navTarget);
        return;
    }

    if (settings.reuseHomeTab && ReuseOpenHomeTab(pShellWindows, pUia, mainHwnd, navTarget, !openInBackground, settings.enableLogging)) {
        return;
    }

    std::unordered_set<HWND> existingTabKeys;
    int beforeCount = 0;

    long count = 0;
    if (SUCCEEDED(pShellWindows->get_Count(&count))) {
        for (long i = 0; i < count; i++) {
            VARIANT idx;
            VariantInit(&idx);
            idx.vt = VT_I4;
            idx.lVal = i;
            IDispatch* pDisp = NULL;
            if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                IWebBrowser2* pBrowser = NULL;
                if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                    SHANDLE_PTR hwnd = 0;
                    if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == mainHwnd) {
                        beforeCount++;
                        HWND tabKey = GetUniqueTabKey(pBrowser, mainHwnd);
                        if (tabKey) {
                            existingTabKeys.insert(tabKey);
                        }
                    }
                    pBrowser->Release();
                }
                pDisp->Release();
            }
        }
    }

    if (settings.maxTabsPerWindow > 0 && beforeCount >= settings.maxTabsPerWindow) {
        if (settings.enableLogging) {
            Wh_Log(L"Max tabs reached (%d >= %d); opening in new window.", beforeCount, settings.maxTabsPerWindow);
        }
        ShellExecuteW(NULL, L"open", L"explorer.exe", (L"\"" + navTarget + L"\"").c_str(), NULL, SW_SHOWNORMAL);
        return;
    }

    IUIAutomationElement* pPrevSelectedTab = NULL;
    if (openInBackground) {
        pPrevSelectedTab = GetCurrentlySelectedTabElement(pUia, mainHwnd);
    }

    if (!InvokeNewTabButton(pUia, mainHwnd)) {
        if (pPrevSelectedTab) pPrevSelectedTab->Release();
        if (settings.enableLogging) {
            Wh_Log(L"Failed to invoke New Tab button; falling back to new window.");
        }
        ShellExecuteW(NULL, L"open", L"explorer.exe", (L"\"" + navTarget + L"\"").c_str(), NULL, SW_SHOWNORMAL);
        return;
    }

    int maxAttempts = std::max(1, settings.pollTimeoutMs / settings.pollIntervalMs);
    IWebBrowser2* pNewTab = NULL;

    for (int attempt = 0; attempt < maxAttempts && !pNewTab; attempt++) {
        Sleep(settings.pollIntervalMs);
        int currentCount = 0;
        IWebBrowser2* pLastCandidate = NULL;

        if (SUCCEEDED(pShellWindows->get_Count(&count))) {
            for (long i = 0; i < count; i++) {
                VARIANT idx;
                VariantInit(&idx);
                idx.vt = VT_I4;
                idx.lVal = i;
                IDispatch* pDisp = NULL;
                if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                    IWebBrowser2* pBrowser = NULL;
                    if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                        SHANDLE_PTR hwnd = 0;
                        if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == mainHwnd) {
                            currentCount++;
                            HWND tabKey = GetUniqueTabKey(pBrowser, mainHwnd);
                            if (tabKey && existingTabKeys.find(tabKey) == existingTabKeys.end()) {
                                if (pNewTab) pNewTab->Release();
                                pNewTab = pBrowser;
                                pNewTab->AddRef();
                            } else if (!tabKey && currentCount > beforeCount) {
                                if (pLastCandidate) pLastCandidate->Release();
                                pLastCandidate = pBrowser;
                                pLastCandidate->AddRef();
                            }
                        }
                        pBrowser->Release();
                    }
                    pDisp->Release();
                }
            }
        }

        if (!pNewTab && currentCount > beforeCount && pLastCandidate) {
            pNewTab = pLastCandidate;
            pLastCandidate = NULL;
        }
        if (pLastCandidate) pLastCandidate->Release();
    }

    if (pNewTab) {
        if (settings.busyWaitMs > 0) {
            const int waitStep = 10;
            int maxWaitSteps = (settings.busyWaitMs + waitStep - 1) / waitStep;
            for (int w = 0; w < maxWaitSteps; w++) {
                VARIANT_BOOL busy = VARIANT_FALSE;
                if (SUCCEEDED(pNewTab->get_Busy(&busy)) && busy == VARIANT_FALSE) {
                    break;
                }
                Sleep(waitStep);
            }
        }
        if (settings.enableLogging) {
            Wh_Log(L"Navigating new tab to: %s", navTarget.c_str());
        }
        NavigateBrowserTo(pNewTab, navTarget);
        pNewTab->Release();

        if (openInBackground && pPrevSelectedTab) {
            Sleep(25);
            SelectTabElement(pPrevSelectedTab);
        }
    } else if (settings.enableLogging) {
        Wh_Log(L"Timed out waiting for new tab (beforeCount=%d, timeout=%dms).",
               beforeCount, settings.pollTimeoutMs);
    }

    if (pPrevSelectedTab) pPrevSelectedTab->Release();
}

static void ProcessDoubleClick(HWND clickedRootHwnd, HWND clickedHwnd, bool isDesktopClick, bool shiftHeld) {
    ModSettings settings = GetSettings();
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    IShellWindows* pShellWindows = NULL;
    IUIAutomation* pUia = NULL;

    if (SUCCEEDED(CoCreateInstance(CLSID_ShellWindows, NULL, CLSCTX_ALL, IID_IShellWindows, (void**)&pShellWindows)) && pShellWindows) {
        IWebBrowser2* pClickedBrowser = NULL;
        std::wstring rawTargetPath;

        if (!isDesktopClick) {
            pClickedBrowser = FindBrowserForClick(pShellWindows, clickedRootHwnd, clickedHwnd);
            if (pClickedBrowser) {
                rawTargetPath = GetSelectedPathFromWebBrowser(pClickedBrowser);
            } else {
                rawTargetPath = GetSelectedPathForSource(pShellWindows, clickedRootHwnd, false);
            }
        } else {
            rawTargetPath = GetSelectedPathForSource(pShellWindows, clickedRootHwnd, true);
        }

        if (rawTargetPath.empty()) {
            if (!isDesktopClick && settings.doubleClickEmptyToGoUp && pClickedBrowser) {
                NavigateUpOneLevel(pClickedBrowser, settings.enableLogging);
            }
        } else if (SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, NULL, CLSCTX_INPROC_SERVER, IID_IUIAutomation, (void**)&pUia)) && pUia) {
            if (settings.enableLogging) {
                Wh_Log(L"Double-click target: %s (desktop=%d, shift=%d)",
                       rawTargetPath.c_str(), isDesktopClick ? 1 : 0, shiftHeld ? 1 : 0);
            }
            OpenFolderInTabOrWindow(pShellWindows, pUia, settings, clickedRootHwnd, isDesktopClick,
                                    rawTargetPath, false, shiftHeld, pClickedBrowser);
            pUia->Release();
        }

        if (pClickedBrowser) {
            pClickedBrowser->Release();
        }
        pShellWindows->Release();
    }

    CoUninitialize();
    Sleep(80);
    g_isHandling.store(false);
}

static void ProcessMiddleClick(HWND clickedRootHwnd, HWND clickedHwnd, POINT clickPt, bool isDesktopClick) {
    ModSettings settings = GetSettings();
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    IShellWindows* pShellWindows = NULL;
    IUIAutomation* pUia = NULL;

    if (SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, NULL, CLSCTX_INPROC_SERVER, IID_IUIAutomation, (void**)&pUia)) && pUia) {
        std::wstring itemName = GetItemNameAtPoint(pUia, clickPt);
        if (!itemName.empty()) {
            if (SUCCEEDED(CoCreateInstance(CLSID_ShellWindows, NULL, CLSCTX_ALL, IID_IShellWindows, (void**)&pShellWindows)) && pShellWindows) {
                IWebBrowser2* pSourceBrowser = isDesktopClick
                    ? FindDesktopBrowser(pShellWindows)
                    : FindBrowserForClick(pShellWindows, clickedRootHwnd, clickedHwnd);

                if (pSourceBrowser) {
                    std::wstring rawTargetPath = GetItemPathByNameFromWebBrowser(pSourceBrowser, itemName);
                    pSourceBrowser->Release();

                    if (!rawTargetPath.empty() &&
                        (IsFolderOrVirtualShellFolder(rawTargetPath) || IsShortcutFile(rawTargetPath))) {
                        if (settings.enableLogging) {
                            Wh_Log(L"Middle-click target: %s (desktop=%d)", rawTargetPath.c_str(), isDesktopClick ? 1 : 0);
                        }
                        OpenFolderInTabOrWindow(pShellWindows, pUia, settings, clickedRootHwnd, isDesktopClick,
                                                rawTargetPath, true, false, NULL);
                    }
                }
                pShellWindows->Release();
            }
        }
        pUia->Release();
    }

    CoUninitialize();
    Sleep(80);
    g_isHandling.store(false);
}

static LRESULT CALLBACK MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0 && !g_isHandling.load()) {
        MSLLHOOKSTRUCT* pStruct = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);

        if (wParam == WM_MBUTTONDOWN && g_middleClickNewTab.load()) {
            HWND hwnd = WindowFromPoint(pStruct->pt);
            std::wstring cls = GetWindowClassNameStr(hwnd);
            if (cls == L"SysListView32" || cls == L"DirectUIHWND") {
                HWND rootHwnd = GetAncestor(hwnd, GA_ROOT);
                std::wstring rootCls = GetWindowClassNameStr(rootHwnd);
                if (rootCls == L"CabinetWClass" || rootCls == L"Progman" || rootCls == L"WorkerW") {
                    bool isDesktopClick = (rootCls == L"Progman" || rootCls == L"WorkerW");
                    if (!isDesktopClick || g_middleClickCaptureDesktop.load()) {
                        g_isHandling.store(true);
                        std::thread(ProcessMiddleClick, rootHwnd, hwnd, pStruct->pt, isDesktopClick).detach();
                        return 1;
                    }
                }
            }
        } else if (wParam == WM_LBUTTONDOWN) {
            DWORD now = GetTickCount();
            UINT dblTime = GetDoubleClickTime();
            int dx = abs(pStruct->pt.x - g_lastClickPos.x);
            int dy = abs(pStruct->pt.y - g_lastClickPos.y);

            if ((now - g_lastClickTime) <= dblTime && dx <= 4 && dy <= 4) {
                g_lastClickTime = 0;
                HWND hwnd = WindowFromPoint(pStruct->pt);
                std::wstring cls = GetWindowClassNameStr(hwnd);

                if (cls == L"SysListView32" || cls == L"DirectUIHWND") {
                    HWND rootHwnd = GetAncestor(hwnd, GA_ROOT);
                    std::wstring rootCls = GetWindowClassNameStr(rootHwnd);

                    if (rootCls == L"CabinetWClass" || rootCls == L"Progman" || rootCls == L"WorkerW") {
                        bool isDesktopClick = (rootCls == L"Progman" || rootCls == L"WorkerW");
                        if (isDesktopClick && !g_captureDesktop.load()) {
                            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
                        }
                        bool shiftHeld = g_shiftOpensNewWindow.load() && ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0);
                        g_isHandling.store(true);
                        std::thread(ProcessDoubleClick, rootHwnd, hwnd, isDesktopClick, shiftHeld).detach();
                        return 1;
                    }
                }
            } else {
                g_lastClickTime = now;
                g_lastClickPos = pStruct->pt;
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

static DWORD WINAPI HookThreadProc(LPVOID) {
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc, GetModuleHandleW(NULL), 0);
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = NULL;
    }
    return 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_hookThread = CreateThread(NULL, 0, HookThreadProc, NULL, 0, &g_hookThreadId);
    return g_hookThread != NULL;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    if (g_hookThreadId != 0) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    }
    if (g_hookThread) {
        WaitForSingleObject(g_hookThread, 3000);
        CloseHandle(g_hookThread);
        g_hookThread = NULL;
    }
    g_hookThreadId = 0;
}

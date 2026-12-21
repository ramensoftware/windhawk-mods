// ==WindhawkMod==
// @id              explorer-smart-tabs
// @name            Explorer Smart Tabs
// @description     Opens folders as tabs in an existing Windows 11 File Explorer window and focuses already-open tabs instead of creating duplicates.
// @version         1.2.0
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
* **Safe dialog handling:** Strictly ignores **Open / Save As** dialogs (`#32770`) so file picking workflows are never interrupted.
* **Empty space protection:** Double-clicking empty space inside File Explorer will not trigger accidental navigation to desktop selections.
* **First-window fallback:** If no File Explorer window is open yet, a new window is created normally.
* **Configurable settings:** Control tab deduplication, target window selection, desktop interception, virtual folders, excluded paths, polling timings, and debug logging directly from Windhawk.
* **No keyboard simulation:** Uses native COM (`IShellWindows`) and UI Automation (`IUIAutomation`) instead of sending `Ctrl+T`.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- deduplicateTabs: true
  $name: Focus existing tab instead of duplicating
  $description: If the folder is already open in a tab, switch to that tab instead of opening a new one.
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
    std::wstring targetWindow = L"first";
    bool focusWindow = true;
    bool captureDesktop = true;
    bool doubleClickEmptyToGoUp = false;
    bool includeVirtualFolders = true;
    std::vector<std::wstring> excludedPaths;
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

static bool IsPathExcluded(const std::wstring& normalizedPath, const std::vector<std::wstring>& excludedPaths) {
    if (normalizedPath.empty()) return false;
    for (const auto& ex : excludedPaths) {
        if (!ex.empty() && normalizedPath == ex) {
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

    s.pollIntervalMs = std::clamp(Wh_GetIntSetting(L"pollIntervalMs"), 1, 200);
    s.pollTimeoutMs = std::clamp(Wh_GetIntSetting(L"pollTimeoutMs"), 100, 5000);
    s.busyWaitMs = std::clamp(Wh_GetIntSetting(L"busyWaitMs"), 0, 500);
    s.enableLogging = Wh_GetIntSetting(L"enableLogging") != 0;

    g_captureDesktop.store(s.captureDesktop);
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

static std::wstring GetSelectedPathForSource(IShellWindows* pShellWindows, HWND clickedRootHwnd, bool isDesktopClick) {
    if (isDesktopClick) {
        VARIANT empty;
        VariantInit(&empty);
        long hwndDesktop = 0;
        IDispatch* pDisp = NULL;
        if (SUCCEEDED(pShellWindows->FindWindowSW(&empty, &empty, SWC_DESKTOP, &hwndDesktop, SWFO_NEEDDISPATCH, &pDisp)) && pDisp) {
            IWebBrowser2* pBrowser = NULL;
            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                std::wstring path = GetSelectedPathFromWebBrowser(pBrowser);
                pBrowser->Release();
                pDisp->Release();
                return path;
            }
            pDisp->Release();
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
            } else if (rawLower.rfind(L"::{", 0) != 0) {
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
                pTargetTab->Release();
            }
            pTabs->Release();
        }
        pTabCond->Release();
    }
    pRoot->Release();
    return switched;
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

    VARIANT vUrl, vEmpty;
    VariantInit(&vUrl);
    VariantInit(&vEmpty);
    vUrl.vt = VT_BSTR;
    vUrl.bstrVal = SysAllocString(navTarget.c_str());
    pBrowser->Navigate2(&vUrl, &vEmpty, &vEmpty, &vEmpty, &vEmpty);
    VariantClear(&vUrl);
}

static void ProcessDoubleClick(HWND clickedRootHwnd, HWND clickedHwnd, bool isDesktopClick) {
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
        } else {
            if (settings.enableLogging) {
                Wh_Log(L"Double-click target: %s (desktop=%d)", rawTargetPath.c_str(), isDesktopClick ? 1 : 0);
            }

            bool isVirtual = IsVirtualShellFolder(rawTargetPath);
            std::wstring navTarget = ConvertToNavigableTarget(rawTargetPath);
            std::wstring normalizedTarget = NormalizePath(rawTargetPath);

            if (!IsFolderOrVirtualShellFolder(rawTargetPath)) {
                DWORD attr = GetFileAttributesW(rawTargetPath.c_str());
                if (attr != INVALID_FILE_ATTRIBUTES && ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0)) {
                    ShellExecuteW(NULL, L"open", rawTargetPath.c_str(), NULL, NULL, SW_SHOWNORMAL);
                }
            } else if (isVirtual && !settings.includeVirtualFolders) {
                if (settings.enableLogging) {
                    Wh_Log(L"Skipping virtual folder due to settings: %s", rawTargetPath.c_str());
                }
                ShellExecuteW(NULL, L"open", L"explorer.exe", (L"\"" + navTarget + L"\"").c_str(), NULL, SW_SHOWNORMAL);
            } else if (IsPathExcluded(normalizedTarget, settings.excludedPaths)) {
                if (settings.enableLogging) {
                    Wh_Log(L"Opening excluded path in new window: %s", rawTargetPath.c_str());
                }
                ShellExecuteW(NULL, L"open", L"explorer.exe", (L"\"" + navTarget + L"\"").c_str(), NULL, SW_SHOWNORMAL);
            } else {
                HWND mainHwnd = GetExistingExplorerHwnd(pShellWindows, settings.targetWindow, clickedRootHwnd, isDesktopClick);

                if (!mainHwnd) {
                    if (settings.enableLogging) {
                        Wh_Log(L"No existing Explorer window found; opening new window.");
                    }
                    ShellExecuteW(NULL, L"open", L"explorer.exe", (L"\"" + navTarget + L"\"").c_str(), NULL, SW_SHOWNORMAL);
                } else if (SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, NULL, CLSCTX_INPROC_SERVER, IID_IUIAutomation, (void**)&pUia)) && pUia) {
                    if (settings.enableLogging) {
                        Wh_Log(L"Target Explorer HWND: %p (mode=%s)", mainHwnd, settings.targetWindow.c_str());
                    }

                    if (settings.focusWindow) {
                        ShowWindow(mainHwnd, SW_RESTORE);
                        SetForegroundWindow(mainHwnd);
                        Sleep(40);
                    }

                    bool switched = false;
                    if (settings.deduplicateTabs) {
                        switched = SwitchToExistingTab(pShellWindows, pUia, mainHwnd, normalizedTarget, rawTargetPath);
                        if (switched && settings.enableLogging) {
                            Wh_Log(L"Switched to existing tab for: %s", normalizedTarget.c_str());
                        }
                    }

                    if (!switched) {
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

                        if (!InvokeNewTabButton(pUia, mainHwnd)) {
                            if (settings.enableLogging) {
                                Wh_Log(L"Failed to invoke New Tab button; falling back to new window.");
                            }
                            ShellExecuteW(NULL, L"open", L"explorer.exe", (L"\"" + navTarget + L"\"").c_str(), NULL, SW_SHOWNORMAL);
                        } else {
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
                                VARIANT vUrl, vEmpty;
                                VariantInit(&vUrl);
                                VariantInit(&vEmpty);
                                vUrl.vt = VT_BSTR;
                                vUrl.bstrVal = SysAllocString(navTarget.c_str());
                                pNewTab->Navigate2(&vUrl, &vEmpty, &vEmpty, &vEmpty, &vEmpty);
                                VariantClear(&vUrl);
                                pNewTab->Release();
                            } else if (settings.enableLogging) {
                                Wh_Log(L"Timed out waiting for new tab (beforeCount=%d, timeout=%dms).",
                                       beforeCount, settings.pollTimeoutMs);
                            }
                        }
                    }
                    pUia->Release();
                }
            }
        }
        if (pClickedBrowser) {
            pClickedBrowser->Release();
        }
        pShellWindows->Release();
    }

    CoUninitialize();
    Sleep(150);
    g_isHandling.store(false);
}

static LRESULT CALLBACK MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0 && wParam == WM_LBUTTONDOWN && !g_isHandling.load()) {
        MSLLHOOKSTRUCT* pStruct = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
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
                    g_isHandling.store(true);
                    std::thread(ProcessDoubleClick, rootHwnd, hwnd, isDesktopClick).detach();
                    return 1;
                }
            }
        } else {
            g_lastClickTime = now;
            g_lastClickPos = pStruct->pt;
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

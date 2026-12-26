// ==WindhawkMod==
// @id              hide-win32-focus-borders
// @name            Hide Win32 Focus Borders
// @description     Hides dotted and 1px solid focus borders in Explorer, Task Manager, WinRAR, and Open/Save As dialogs without downloading symbols
// @version         1.0.0
// @author          m3trixix
// @github          https://github.com/m3trixix
// @include         *
// @exclude         windhawk.exe
// @exclude         conhost.exe
// @exclude         SearchHost.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         ShellExperienceHost.exe
// @exclude         TextInputHost.exe
// @architecture    x86-64
// @compilerOptions -lgdi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hide Win32 Focus Borders

Removes dotted focus rectangles and 1px solid black focus borders drawn by Win32/UxTheme APIs in File Explorer, Task Manager, WinRAR, and standard Open/Save As dialogs (including CommandModule and top navigation bar controls) while preserving selection highlights.

## Screenshots
| Before | After |
| :---: | :---: |
| ![Explorer Before](https://raw.githubusercontent.com/m3trixix/hide-win32-focus-borders/main/assets/explorer-before.png) | ![Explorer After](https://raw.githubusercontent.com/m3trixix/hide-win32-focus-borders/main/assets/explorer-after.png) |

## Key Features
- **No symbol downloads required** (loads instantly without the "Loading symbols" dialog).
- **Preserves selection background highlights** by skipping `ItemsView` focus frames (`part 3, state 1`) and clipping only the outer border on selected/hot items and top navigation bar controls.
- **DPI-aware** inset and size thresholds scaled via `GetDpiForWindow` (96 DPI baseline).
- **File Explorer & WinRAR:** covers list views from Details/List up to Large and Extra large icons using an explicit theme-class allowlist so push buttons, tabs, and unrelated toolbars stay untouched.
- **Task Manager:** covers Details, Services, Processes, App history, Startup apps, and Users without symbols.
- **Open/Save As dialogs (`#32770`):** handled across 64-bit desktop apps by registering hooks once in `Wh_ModInit` and gating drawing hooks behind an atomic flag until a dialog window is created.

## How This Differs from Existing Mods
Several existing Windhawk mods address parts of this problem:
- **File Explorer Focus Border Remover (`explorer-hide-focus-border`)** targets `explorer.exe` only and skips `ItemsView` part 3, state 1. It does not cover Open/Save As dialogs in other apps, Task Manager, WinRAR, or selection/navigation-bar outer borders.
- **No Focus Rectangle (`no-focus-rectangle`)** hooks `DrawFocusRect` in `explorer.exe` only and does not handle UxTheme solid borders or other apps.
- **Disable Task Manager Navigation Border (`disable-taskmgr-navigation-border`)** removes Task Manager borders using symbol downloads. This mod covers Task Manager lists without symbols.
- **Win32 Modernizer (`win32-ui-modernizer`)** is a full UI overhaul mod (`@include *`) that hides focus rectangles globally across all apps. This mod is intentionally lightweight and single-purpose, scoping suppression to `explorer.exe`, `Taskmgr.exe`, `WinRAR.exe`, and active `#32770` file dialogs while clipping outer UxTheme borders so stock UI and selection highlights stay intact.

This mod consolidates all four surfaces into a single symbol-free mod with DPI-aware border clipping for selection highlights and dialog navigation bars.

## How It Targets Processes
- **Full target apps:** `explorer.exe`, `Taskmgr.exe`, and `WinRAR.exe`.
  - Theme-class clipping uses an allowlist (`ItemsView`, `ListView`, `TreeView`, `CommandModule`, and navigation bar controls).
  - Inside `Taskmgr.exe`, `FillRect` also suppresses dark 1px (DPI-scaled) `DC_BRUSH` strips used on Processes, App history, Startup apps, and Users rows.
- **Other apps (`@include *`):**
  - Heavy Chromium/Electron child processes (`--type=renderer`, `--type=gpu-process`, `--type=crashpad-handler`) are skipped immediately.
  - Drawing hooks are registered in `Wh_ModInit` without calling `Wh_ApplyHookOperations()` later, and return immediately until `CreateWindowExW` sees a `#32770`, `DUIViewWndClassName`, or `SHELLDLL_DefView` window.
  - Borders are only suppressed inside an active Open/Save As dialog (`#32770` containing `DUIViewWndClassName` or `SHELLDLL_DefView`).

If you play competitive games with strict anti-cheat software, add those game executables to Windhawk's **Process exclusion list** (or add `// @exclude GameName.exe` lines in the header).

## Notes & Limitations
- Does not affect WinUI 3 / XAML / UWP controls or modern browsers' own UI.
- Currently built for `x86-64` processes; 32-bit Open/Save As dialogs are not targeted.
- Theme class filtering relies on the undocumented `uxtheme.dll` ordinal `74` (`GetThemeClass`). If a future Windows update changes it, `DrawFocusRect` and `FrameRect` keep working while UxTheme clipping safely skips.
- Tested on Windows 11 x64. Windows 10 uses the same Win32/UxTheme APIs and typically works, though theme part/state IDs may differ slightly.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <uxtheme.h>
#include <atomic>
#include <cwchar>

namespace {

constexpr int kBaseInset = 1;    // 96 DPI base inset for item views and CommandModule
constexpr int kBaseNavInset = 2; // 96 DPI base inset for top navigation bar controls
constexpr UINT kBaseDpi = 96;

bool g_isFullTarget = false;
bool g_isTaskmgr = false;
HBRUSH g_dcBrush = nullptr;
std::atomic<bool> g_fileDialogSeen{false};

SRWLOCK g_dlgCacheLock = SRWLOCK_INIT;
HWND g_cachedRootHwnd = nullptr;
bool g_cachedRootIsFileDialog = false;

using GetDpiForWindow_t = UINT(WINAPI*)(HWND hwnd);
GetDpiForWindow_t g_GetDpiForWindow = nullptr;

using GetThemeClass_t = HRESULT(WINAPI*)(HTHEME hTheme, LPWSTR pszClassName, int cchClassName);
GetThemeClass_t g_GetThemeClass = nullptr;

using DrawFocusRect_t = BOOL(WINAPI*)(HDC hDC, const RECT* lprc);
DrawFocusRect_t DrawFocusRect_Original = nullptr;

using FrameRect_t = int(WINAPI*)(HDC hDC, const RECT* lprc, HBRUSH hbr);
FrameRect_t FrameRect_Original = nullptr;

using FillRect_t = int(WINAPI*)(HDC hDC, const RECT* lprc, HBRUSH hbr);
FillRect_t FillRect_Original = nullptr;

using DrawThemeBackground_t = HRESULT(WINAPI*)(
    HTHEME, HDC, int, int, LPCRECT, LPCRECT);
DrawThemeBackground_t DrawThemeBackground_Original = nullptr;

using DrawThemeBackgroundEx_t = HRESULT(WINAPI*)(
    HTHEME, HDC, int, int, LPCRECT, const DTBGOPTS*);
DrawThemeBackgroundEx_t DrawThemeBackgroundEx_Original = nullptr;

using CreateWindowExW_t = HWND(WINAPI*)(
    DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle,
    int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
    HINSTANCE hInstance, LPVOID lpParam);
CreateWindowExW_t CreateWindowExW_Original = nullptr;

void InitProcessFlags() {
    wchar_t path[MAX_PATH] = {};
    DWORD len = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (len == 0 || len >= ARRAYSIZE(path)) {
        return;
    }
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;

    g_isTaskmgr = (_wcsicmp(name, L"Taskmgr.exe") == 0);
    g_isFullTarget =
        _wcsicmp(name, L"explorer.exe") == 0 ||
        g_isTaskmgr ||
        _wcsicmp(name, L"WinRAR.exe") == 0;
}

bool ContainsInsensitive(const wchar_t* haystack, const wchar_t* needle) {
    if (!haystack || !needle || !*needle) {
        return false;
    }
    size_t nlen = wcslen(needle);
    for (const wchar_t* p = haystack; *p; ++p) {
        if (_wcsnicmp(p, needle, nlen) == 0) {
            return true;
        }
    }
    return false;
}

HWND ResolveTargetHwnd(HDC hdc) {
    HWND hwnd = hdc ? WindowFromDC(hdc) : nullptr;
    if (!hwnd) {
        hwnd = GetActiveWindow();
    }
    return hwnd;
}

UINT GetWindowDpiSafe(HWND hwnd) {
    if (hwnd && g_GetDpiForWindow) {
        UINT dpi = g_GetDpiForWindow(hwnd);
        if (dpi >= 48 && dpi <= 480) {
            return dpi;
        }
    }
    return kBaseDpi;
}

int ScaleForDpi(int pxAt96, UINT dpi) {
    int scaled = MulDiv(pxAt96, static_cast<int>(dpi), static_cast<int>(kBaseDpi));
    return scaled > 0 ? scaled : 1;
}

bool IsDialogClassName(LPCWSTR lpClassName) {
    if (!lpClassName) {
        return false;
    }
    if (IS_INTRESOURCE(lpClassName)) {
        return reinterpret_cast<ULONG_PTR>(lpClassName) == 32770;
    }
    return _wcsicmp(lpClassName, L"#32770") == 0 ||
           _wcsicmp(lpClassName, L"DUIViewWndClassName") == 0 ||
           _wcsicmp(lpClassName, L"SHELLDLL_DefView") == 0;
}

struct ChildSearchCtx {
    bool found;
};

BOOL CALLBACK EnumDialogChildProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<ChildSearchCtx*>(lParam);
    wchar_t cls[64] = {};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
        if (_wcsicmp(cls, L"DUIViewWndClassName") == 0 ||
            _wcsicmp(cls, L"SHELLDLL_DefView") == 0) {
            ctx->found = true;
            return FALSE;
        }
    }
    return TRUE;
}

bool IsInActiveFileDialog(HWND base) {
    if (!g_fileDialogSeen.load(std::memory_order_relaxed) || !base) {
        return false;
    }
    HWND root = GetAncestor(base, GA_ROOT);
    if (!root) {
        return false;
    }

    AcquireSRWLockShared(&g_dlgCacheLock);
    if (root == g_cachedRootHwnd && IsWindow(root)) {
        bool cached = g_cachedRootIsFileDialog;
        ReleaseSRWLockShared(&g_dlgCacheLock);
        return cached;
    }
    ReleaseSRWLockShared(&g_dlgCacheLock);

    bool isFileDialog = false;
    wchar_t cls[64] = {};
    if (GetClassNameW(root, cls, ARRAYSIZE(cls)) > 0 &&
        _wcsicmp(cls, L"#32770") == 0) {
        if (FindWindowExW(root, nullptr, L"DUIViewWndClassName", nullptr) != nullptr ||
            FindWindowExW(root, nullptr, L"SHELLDLL_DefView", nullptr) != nullptr) {
            isFileDialog = true;
        } else {
            ChildSearchCtx ctx = {};
            EnumChildWindows(root, EnumDialogChildProc, reinterpret_cast<LPARAM>(&ctx));
            isFileDialog = ctx.found;
        }
    }

    AcquireSRWLockExclusive(&g_dlgCacheLock);
    g_cachedRootHwnd = root;
    g_cachedRootIsFileDialog = isFileDialog;
    ReleaseSRWLockExclusive(&g_dlgCacheLock);

    return isFileDialog;
}

bool IsInNavBarWindow(HWND hwnd) {
    for (HWND cur = hwnd; cur != nullptr; cur = GetParent(cur)) {
        wchar_t cls[64] = {};
        if (GetClassNameW(cur, cls, ARRAYSIZE(cls)) == 0) {
            continue;
        }
        if (_wcsicmp(cls, L"Address Band Root") == 0 ||
            _wcsicmp(cls, L"TravelBand") == 0 ||
            _wcsicmp(cls, L"Breadcrumb Parent") == 0 ||
            _wcsicmp(cls, L"msctls_progress32") == 0) {
            return true;
        }
    }
    return false;
}

bool IsItemRect(LPCRECT rc, UINT dpi) {
    if (!rc) {
        return false;
    }
    int w = rc->right - rc->left;
    int h = rc->bottom - rc->top;
    return w > ScaleForDpi(40, dpi) &&
           h >= ScaleForDpi(18, dpi) &&
           h <= ScaleForDpi(450, dpi);
}

bool IsCommandModuleRect(LPCRECT rc, UINT dpi) {
    if (!rc) {
        return false;
    }
    int w = rc->right - rc->left;
    int h = rc->bottom - rc->top;
    return w >= ScaleForDpi(16, dpi) &&
           w <= ScaleForDpi(300, dpi) &&
           h >= ScaleForDpi(16, dpi) &&
           h <= ScaleForDpi(60, dpi);
}

bool IsTopNavBarRect(LPCRECT rc, UINT dpi) {
    if (!rc) {
        return false;
    }
    int w = rc->right - rc->left;
    int h = rc->bottom - rc->top;
    return w >= ScaleForDpi(8, dpi) &&
           w <= ScaleForDpi(1200, dpi) &&
           h >= ScaleForDpi(16, dpi) &&
           h <= ScaleForDpi(60, dpi);
}

bool IsTargetThemePart(int iPartId, int iStateId) {
    return (iPartId == 1 && iStateId >= 2 && iStateId <= 6) ||
           (iPartId == 3 && iStateId >= 1 && iStateId <= 6);
}

bool IsCommandModulePart(int iPartId, int iStateId) {
    return (iPartId == 3 || iPartId == 4 || iPartId == 5) &&
           iStateId >= 2 && iStateId <= 6;
}

bool IsTopNavBarPart(const wchar_t* cls, int iPartId, int iStateId, HWND hwnd, bool inFileDialog) {
    if (_wcsicmp(cls, L"Navigation") == 0) {
        return (iPartId >= 1 && iPartId <= 3) && iStateId >= 2 && iStateId <= 4;
    }
    if (_wcsicmp(cls, L"AddressBand") == 0) {
        return iPartId == 1 && iStateId >= 2 && iStateId <= 4;
    }
    if (_wcsicmp(cls, L"BreadcrumbBar") == 0) {
        return iPartId == 1 && iStateId >= 2 && iStateId <= 8;
    }
    if (_wcsicmp(cls, L"Toolbar") == 0) {
        if (!inFileDialog && !IsInNavBarWindow(hwnd)) {
            return false;
        }
        return (iPartId >= 1 && iPartId <= 6) && iStateId >= 2 && iStateId <= 8;
    }
    return false;
}

bool QueryThemeClass(HTHEME hTheme, wchar_t* outCls, size_t outCount) {
    outCls[0] = L'\0';
    if (!g_GetThemeClass) {
        return false;
    }
    return SUCCEEDED(g_GetThemeClass(hTheme, outCls, static_cast<int>(outCount)));
}

bool IsTargetThemeClassName(const wchar_t* cls) {
    return ContainsInsensitive(cls, L"ItemsView") ||
           ContainsInsensitive(cls, L"ListView") ||
           ContainsInsensitive(cls, L"TreeView");
}

bool IsItemsViewFocusBorder(const wchar_t* cls, int iPartId, int iStateId) {
    return iPartId == 3 && iStateId == 1 && ContainsInsensitive(cls, L"ItemsView");
}

// Returns: -1 = skip drawing completely (return S_OK), 0 = draw normally, >0 = clip inset in px
int GetThemeBorderAction(HTHEME hTheme, HDC hdc, int iPartId, int iStateId, LPCRECT pRect) {
    if (!pRect) {
        return 0;
    }
    if (!g_isFullTarget && !g_fileDialogSeen.load(std::memory_order_relaxed)) {
        return 0;
    }

    HWND hwnd = ResolveTargetHwnd(hdc);
    bool inFileDialog = !g_isFullTarget ? IsInActiveFileDialog(hwnd) : false;
    if (!g_isFullTarget && !inFileDialog) {
        return 0;
    }

    UINT dpi = GetWindowDpiSafe(hwnd);
    bool matchItem = IsTargetThemePart(iPartId, iStateId) && IsItemRect(pRect, dpi);
    bool matchCmd = IsCommandModulePart(iPartId, iStateId) && IsCommandModuleRect(pRect, dpi);
    bool matchBar = IsTopNavBarRect(pRect, dpi);
    if (!matchItem && !matchCmd && !matchBar) {
        return 0;
    }

    wchar_t themeCls[128] = {};
    if (!QueryThemeClass(hTheme, themeCls, ARRAYSIZE(themeCls))) {
        return 0;
    }

    if (IsItemsViewFocusBorder(themeCls, iPartId, iStateId)) {
        return -1;
    }
    if (matchItem && IsTargetThemeClassName(themeCls)) {
        return ScaleForDpi(kBaseInset, dpi);
    }
    if (matchCmd && ContainsInsensitive(themeCls, L"CommandModule")) {
        return ScaleForDpi(kBaseInset, dpi);
    }
    if (matchBar && IsTopNavBarPart(themeCls, iPartId, iStateId, hwnd, inFileDialog)) {
        return ScaleForDpi(kBaseNavInset, dpi);
    }
    return 0;
}

bool IsDarkColor(COLORREF c, int maxChan = 30) {
    return c != CLR_INVALID &&
           GetRValue(c) <= maxChan &&
           GetGValue(c) <= maxChan &&
           GetBValue(c) <= maxChan;
}

bool IsDarkSolidBrush(HBRUSH hbr) {
    LOGBRUSH lb = {};
    if (GetObjectW(hbr, sizeof(lb), &lb) == sizeof(lb) && lb.lbStyle == BS_SOLID) {
        return IsDarkColor(lb.lbColor, 30);
    }
    return false;
}

BOOL WINAPI DrawFocusRect_Hook(HDC hDC, const RECT* lprc) {
    if (g_isFullTarget ||
        (g_fileDialogSeen.load(std::memory_order_relaxed) &&
         IsInActiveFileDialog(ResolveTargetHwnd(hDC)))) {
        return TRUE;
    }
    return DrawFocusRect_Original(hDC, lprc);
}

int WINAPI FrameRect_Hook(HDC hDC, const RECT* lprc, HBRUSH hbr) {
    if (!g_isFullTarget && !g_fileDialogSeen.load(std::memory_order_relaxed)) {
        return FrameRect_Original(hDC, lprc, hbr);
    }
    if (lprc && IsDarkSolidBrush(hbr)) {
        HWND hwnd = ResolveTargetHwnd(hDC);
        if (g_isFullTarget || IsInActiveFileDialog(hwnd)) {
            UINT dpi = GetWindowDpiSafe(hwnd);
            if (IsItemRect(lprc, dpi) || (IsTopNavBarRect(lprc, dpi) && (IsInNavBarWindow(hwnd) || !g_isFullTarget))) {
                return 1;
            }
        }
    }
    return FrameRect_Original(hDC, lprc, hbr);
}

int WINAPI FillRect_Hook(HDC hDC, const RECT* lprc, HBRUSH hbr) {
    if (lprc && hbr == g_dcBrush) {
        UINT dpi = GetWindowDpiSafe(ResolveTargetHwnd(hDC));
        int maxStrip = ScaleForDpi(kBaseInset, dpi);
        int w = lprc->right - lprc->left;
        int h = lprc->bottom - lprc->top;
        bool isThinStrip = (h >= 1 && h <= maxStrip && w >= ScaleForDpi(40, dpi)) ||
                           (w >= 1 && w <= maxStrip && h >= ScaleForDpi(16, dpi) && h <= ScaleForDpi(80, dpi));
        if (isThinStrip && IsDarkColor(GetDCBrushColor(hDC), 30)) {
            return 1;
        }
    }
    return FillRect_Original(hDC, lprc, hbr);
}

HRESULT WINAPI DrawThemeBackground_Hook(
    HTHEME hTheme, HDC hdc, int iPartId, int iStateId, LPCRECT pRect, LPCRECT pClipRect) {
    int action = GetThemeBorderAction(hTheme, hdc, iPartId, iStateId, pRect);
    if (action < 0) {
        return S_OK;
    }
    if (action > 0) {
        int saved = SaveDC(hdc);
        if (saved != 0) {
            RECT clip = {
                pRect->left + action,
                pRect->top + action,
                pRect->right - action,
                pRect->bottom - action
            };
            if (pClipRect) {
                IntersectRect(&clip, &clip, pClipRect);
            }
            IntersectClipRect(hdc, clip.left, clip.top, clip.right, clip.bottom);
            HRESULT hr = DrawThemeBackground_Original(hTheme, hdc, iPartId, iStateId, pRect, pClipRect);
            RestoreDC(hdc, saved);
            return hr;
        }
    }
    return DrawThemeBackground_Original(hTheme, hdc, iPartId, iStateId, pRect, pClipRect);
}

HRESULT WINAPI DrawThemeBackgroundEx_Hook(
    HTHEME hTheme, HDC hdc, int iPartId, int iStateId, LPCRECT pRect, const DTBGOPTS* pOptions) {
    int action = GetThemeBorderAction(hTheme, hdc, iPartId, iStateId, pRect);
    if (action < 0) {
        return S_OK;
    }
    if (action > 0) {
        DTBGOPTS opts = {};
        opts.dwSize = sizeof(opts);
        if (pOptions) {
            opts = *pOptions;
        }
        RECT clip = {
            pRect->left + action,
            pRect->top + action,
            pRect->right - action,
            pRect->bottom - action
        };
        if (pOptions && (pOptions->dwFlags & DTBG_CLIPRECT)) {
            IntersectRect(&clip, &clip, &pOptions->rcClip);
        }
        opts.dwFlags |= DTBG_CLIPRECT;
        opts.rcClip = clip;
        return DrawThemeBackgroundEx_Original(hTheme, hdc, iPartId, iStateId, pRect, &opts);
    }
    return DrawThemeBackgroundEx_Original(hTheme, hdc, iPartId, iStateId, pRect, pOptions);
}

void InstallDrawingHooks() {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        g_GetDpiForWindow = (GetDpiForWindow_t)(void*)GetProcAddress(user32, "GetDpiForWindow");
    }

    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    if (!uxtheme) {
        uxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }

    g_dcBrush = static_cast<HBRUSH>(GetStockObject(DC_BRUSH));

    Wh_SetFunctionHook((void*)DrawFocusRect,
                       (void*)DrawFocusRect_Hook,
                       (void**)&DrawFocusRect_Original);
    Wh_SetFunctionHook((void*)FrameRect,
                       (void*)FrameRect_Hook,
                       (void**)&FrameRect_Original);

    if (g_isTaskmgr && g_dcBrush) {
        Wh_SetFunctionHook((void*)FillRect,
                           (void*)FillRect_Hook,
                           (void**)&FillRect_Original);
    }

    if (uxtheme) {
        g_GetThemeClass = (GetThemeClass_t)(void*)GetProcAddress(uxtheme, MAKEINTRESOURCEA(74));

        void* pfnDrawThemeBackground = (void*)GetProcAddress(uxtheme, "DrawThemeBackground");
        if (pfnDrawThemeBackground) {
            Wh_SetFunctionHook(pfnDrawThemeBackground,
                               (void*)DrawThemeBackground_Hook,
                               (void**)&DrawThemeBackground_Original);
        }

        void* pfnDrawThemeBackgroundEx = (void*)GetProcAddress(uxtheme, "DrawThemeBackgroundEx");
        if (pfnDrawThemeBackgroundEx) {
            Wh_SetFunctionHook(pfnDrawThemeBackgroundEx,
                               (void*)DrawThemeBackgroundEx_Hook,
                               (void**)&DrawThemeBackgroundEx_Original);
        }
    }
}

HWND WINAPI CreateWindowExW_Hook(
    DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle,
    int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
    HINSTANCE hInstance, LPVOID lpParam) {
    if (!g_fileDialogSeen.load(std::memory_order_relaxed) && IsDialogClassName(lpClassName)) {
        g_fileDialogSeen.store(true, std::memory_order_relaxed);
    }

    return CreateWindowExW_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle,
        X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

} // namespace

BOOL Wh_ModInit() {
    InitProcessFlags();

    if (!g_isFullTarget) {
        // Skip heavy Chromium/Electron child processes that never open file dialogs
        const wchar_t* cmdLine = GetCommandLineW();
        if (cmdLine &&
            (wcsstr(cmdLine, L"--type=renderer") != nullptr ||
             wcsstr(cmdLine, L"--type=gpu-process") != nullptr ||
             wcsstr(cmdLine, L"--type=crashpad-handler") != nullptr)) {
            return FALSE;
        }

        Wh_SetFunctionHook((void*)CreateWindowExW,
                           (void*)CreateWindowExW_Hook,
                           (void**)&CreateWindowExW_Original);
    }

    InstallDrawingHooks();
    return TRUE;
}

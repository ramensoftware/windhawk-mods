// ==WindhawkMod==
// @id              hide-win32-focus-borders
// @name            Hide Win32 Focus Borders
// @description     Hides dotted and 1px solid focus borders in Explorer, Task Manager, WinRAR, and Open/Save As dialogs without downloading symbols
// @version         1.0.0
// @author          m3trixix
// @github          https://github.com/m3trixix
// @include         *
// @exclude         windhawk.exe
// @exclude         dwm.exe
// @exclude         conhost.exe
// @exclude         consent.exe
// @exclude         lsass.exe
// @exclude         winlogon.exe
// @exclude         logonui.exe
// @exclude         svchost.exe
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
- No symbol downloads required (loads instantly without the "Loading symbols" dialog).
- Preserves selection background highlights by clipping only the outer border instead of blocking the entire element background (`kInset = 1` for item views and `CommandModule`, `kNavInset = 2` for the top navigation bar).
- Supports File Explorer views from Details/List up to Large and Extra large icons.
- Covers Task Manager lists across Details, Services, Processes, App history, Startup apps, and Users without symbols.
- Automatically handles standard Common Item Open/Save As dialogs (`#32770`) across 64-bit desktop apps via lazy hooking to minimize startup overhead.

## How It Targets Processes
- **Full target apps:** `explorer.exe`, `Taskmgr.exe`, and `WinRAR.exe`.
  - Item background clipping skips `Header` and `Window` theme classes to avoid clipping column headers.
  - Inside `Taskmgr.exe`, `FillRect` also suppresses dark 1px `DC_BRUSH` strips used on Processes, App history, Startup apps, and Users rows.
- **Other apps (`@include *`):**
  - Heavy Chromium/Electron child processes (`--type=renderer`, `--type=gpu-process`, `--type=crashpad-handler`) are skipped immediately.
  - Only `CreateWindowExW` is hooked at startup; drawing hooks and `uxtheme.dll` resolution are installed lazily the first time a `#32770`, `DUIViewWndClassName`, or `SHELLDLL_DefView` window is created.
  - Borders are only suppressed when drawing inside an active Open/Save As dialog (`#32770` containing `DUIViewWndClassName` or `SHELLDLL_DefView`) and, for UxTheme calls, when the theme class matches `ItemsView`, `ListView`, `TreeView`, `CommandModule`, `Navigation`, `Toolbar`, `AddressBand`, or `BreadcrumbBar`.

If you play competitive games with strict anti-cheat software, add those game executables to Windhawk's **Process exclusion list** (or add `// @exclude GameName.exe` lines in the header).

## Notes & Limitations
- Does not affect WinUI 3 / XAML / UWP controls or modern browsers' own UI.
- Currently built for `x86-64` processes; 32-bit Open/Save As dialogs are not targeted.
- Theme class filtering relies on the undocumented `uxtheme.dll` ordinal `74` (`GetThemeClass`). If a future Windows update changes it, the three primary apps keep working on item views while other apps safely skip UxTheme clipping.
- Tested on Windows 11 x64. Windows 10 uses the same Win32/UxTheme APIs and typically works, though theme part/state IDs may differ slightly.
- If a thin border remains at high DPI scaling, adjust `kInset` or `kNavInset` in the source code and recompile.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <uxtheme.h>
#include <cwchar>

namespace {

constexpr int kInset = 1;    // Keep 1px for file lists, tree views, and CommandModule
constexpr int kNavInset = 2; // Apply 2px only to the top navigation bar

bool g_isFullTarget = false;
bool g_isTaskmgr = false;
HBRUSH g_dcBrush = nullptr;
volatile LONG g_lazyHooksState = 0; // 0 = not started, 1 = installing, 2 = done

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

bool IsInActiveFileDialog(HDC hdc) {
    HWND base = hdc ? WindowFromDC(hdc) : nullptr;
    if (!base) {
        base = GetActiveWindow();
    }
    if (!base) {
        return false;
    }
    HWND root = GetAncestor(base, GA_ROOT);
    if (!root) {
        return false;
    }
    wchar_t cls[64] = {};
    if (GetClassNameW(root, cls, ARRAYSIZE(cls)) == 0 ||
        _wcsicmp(cls, L"#32770") != 0) {
        return false;
    }
    if (FindWindowExW(root, nullptr, L"DUIViewWndClassName", nullptr) != nullptr ||
        FindWindowExW(root, nullptr, L"SHELLDLL_DefView", nullptr) != nullptr) {
        return true;
    }
    ChildSearchCtx ctx = {};
    EnumChildWindows(root, EnumDialogChildProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.found;
}

bool IsItemRect(LPCRECT rc) {
    if (!rc) {
        return false;
    }
    int w = rc->right - rc->left;
    int h = rc->bottom - rc->top;
    return w > 40 && h >= 18 && h <= 450;
}

bool IsCommandModuleRect(LPCRECT rc) {
    if (!rc) {
        return false;
    }
    int w = rc->right - rc->left;
    int h = rc->bottom - rc->top;
    return w >= 16 && w <= 300 && h >= 16 && h <= 60;
}

bool IsTopNavBarRect(LPCRECT rc) {
    if (!rc) {
        return false;
    }
    int w = rc->right - rc->left;
    int h = rc->bottom - rc->top;
    return w >= 8 && w <= 1200 && h >= 16 && h <= 60;
}

bool IsTargetThemePart(int iPartId, int iStateId) {
    return (iPartId == 1 && iStateId >= 2 && iStateId <= 6) ||
           (iPartId == 3 && iStateId >= 1 && iStateId <= 6);
}

bool IsCommandModulePart(int iPartId, int iStateId) {
    return (iPartId == 3 || iPartId == 4 || iPartId == 5) &&
           iStateId >= 2 && iStateId <= 6;
}

bool IsTopNavBarPart(const wchar_t* cls, int iPartId, int iStateId) {
    if (ContainsInsensitive(cls, L"Navigation")) {
        return (iPartId >= 1 && iPartId <= 3) && iStateId >= 2 && iStateId <= 4;
    }
    if (ContainsInsensitive(cls, L"Toolbar")) {
        return (iPartId >= 1 && iPartId <= 6) && iStateId >= 2 && iStateId <= 8;
    }
    if (ContainsInsensitive(cls, L"AddressBand")) {
        return iPartId == 1 && iStateId >= 2 && iStateId <= 4;
    }
    if (ContainsInsensitive(cls, L"BreadcrumbBar")) {
        return iPartId == 1 && iStateId >= 2 && iStateId <= 8;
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

int ShouldClipThemeBorder(HTHEME hTheme, HDC hdc, int iPartId, int iStateId, LPCRECT pRect) {
    if (!pRect) {
        return 0;
    }
    bool matchItem = IsTargetThemePart(iPartId, iStateId) && IsItemRect(pRect);
    bool matchCmd = IsCommandModulePart(iPartId, iStateId) && IsCommandModuleRect(pRect);
    bool matchBar = IsTopNavBarRect(pRect);
    if (!matchItem && !matchCmd && !matchBar) {
        return 0;
    }

    if (g_isFullTarget && matchItem) {
        wchar_t themeCls[128] = {};
        if (QueryThemeClass(hTheme, themeCls, ARRAYSIZE(themeCls))) {
            if (_wcsicmp(themeCls, L"Header") == 0 ||
                _wcsicmp(themeCls, L"Window") == 0) {
                return 0;
            }
        }
        return kInset;
    }

    if (!g_isFullTarget && !IsInActiveFileDialog(hdc)) {
        return 0;
    }

    wchar_t themeCls[128] = {};
    if (!QueryThemeClass(hTheme, themeCls, ARRAYSIZE(themeCls))) {
        return 0;
    }

    if (matchItem && IsTargetThemeClassName(themeCls)) {
        return kInset;
    }
    if (matchCmd && ContainsInsensitive(themeCls, L"CommandModule")) {
        return kInset;
    }
    if (matchBar && IsTopNavBarPart(themeCls, iPartId, iStateId)) {
        return kNavInset;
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
    if (g_isFullTarget || IsInActiveFileDialog(hDC)) {
        return TRUE;
    }
    return DrawFocusRect_Original(hDC, lprc);
}

int WINAPI FrameRect_Hook(HDC hDC, const RECT* lprc, HBRUSH hbr) {
    if ((IsItemRect(lprc) || IsTopNavBarRect(lprc)) && IsDarkSolidBrush(hbr) &&
        (g_isFullTarget || IsInActiveFileDialog(hDC))) {
        return 1;
    }
    return FrameRect_Original(hDC, lprc, hbr);
}

int WINAPI FillRect_Hook(HDC hDC, const RECT* lprc, HBRUSH hbr) {
    if (lprc && hbr == g_dcBrush) {
        int w = lprc->right - lprc->left;
        int h = lprc->bottom - lprc->top;
        bool isThinStrip = (h >= 1 && h <= kInset && w >= 40) ||
                           (w >= 1 && w <= kInset && h >= 16 && h <= 80);
        if (isThinStrip && IsDarkColor(GetDCBrushColor(hDC), 30)) {
            return 1;
        }
    }
    return FillRect_Original(hDC, lprc, hbr);
}

HRESULT WINAPI DrawThemeBackground_Hook(
    HTHEME hTheme, HDC hdc, int iPartId, int iStateId, LPCRECT pRect, LPCRECT pClipRect) {
    int inset = ShouldClipThemeBorder(hTheme, hdc, iPartId, iStateId, pRect);
    if (inset > 0) {
        int saved = SaveDC(hdc);
        RECT clip = {
            pRect->left + inset,
            pRect->top + inset,
            pRect->right - inset,
            pRect->bottom - inset
        };
        if (pClipRect) {
            IntersectRect(&clip, &clip, pClipRect);
        }
        IntersectClipRect(hdc, clip.left, clip.top, clip.right, clip.bottom);
        HRESULT hr = DrawThemeBackground_Original(hTheme, hdc, iPartId, iStateId, pRect, pClipRect);
        if (saved) {
            RestoreDC(hdc, saved);
        }
        return hr;
    }
    return DrawThemeBackground_Original(hTheme, hdc, iPartId, iStateId, pRect, pClipRect);
}

HRESULT WINAPI DrawThemeBackgroundEx_Hook(
    HTHEME hTheme, HDC hdc, int iPartId, int iStateId, LPCRECT pRect, const DTBGOPTS* pOptions) {
    int inset = ShouldClipThemeBorder(hTheme, hdc, iPartId, iStateId, pRect);
    if (inset > 0) {
        DTBGOPTS opts = {};
        opts.dwSize = sizeof(opts);
        if (pOptions) {
            opts = *pOptions;
        }
        RECT clip = {
            pRect->left + inset,
            pRect->top + inset,
            pRect->right - inset,
            pRect->bottom - inset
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

void InstallDrawingHooks(bool applyNow) {
    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    if (!uxtheme) {
        uxtheme = LoadLibraryW(L"uxtheme.dll");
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

    if (applyNow) {
        Wh_ApplyHookOperations();
    }
}

HWND WINAPI CreateWindowExW_Hook(
    DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle,
    int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
    HINSTANCE hInstance, LPVOID lpParam) {
    if (IsDialogClassName(lpClassName) &&
        InterlockedCompareExchange(&g_lazyHooksState, 1, 0) == 0) {
        InstallDrawingHooks(true);
        InterlockedExchange(&g_lazyHooksState, 2);
    }

    return CreateWindowExW_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle,
        X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

} // namespace

BOOL Wh_ModInit() {
    InitProcessFlags();

    if (g_isFullTarget) {
        InstallDrawingHooks(false);
        return TRUE;
    }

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
    return TRUE;
}

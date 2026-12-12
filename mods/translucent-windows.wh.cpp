// ==WindhawkMod==
// @id              translucent-windows
// @name            Translucent Windows
// @description     Enables native translucent effects in Windows 11
// @version         1.8.2
// @author          Undisputed00x
// @github          https://github.com/Undisputed00x
// @include         *
// @compilerOptions -ldwmapi -luxtheme -lgdi32 -lmsimg32 -ffp-exception-behavior=maytrap
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*

### ⚠️ FAQ section below ⚠️
### ❗For any excluded process, if the global "New system colors" setting is enabled, please add the excluded processes to the process rules in the mod settings instead.❗

- ## Theme Customization
| **Default cleartype text** | **Greyscale text** |
|:---:|:---:|
| ![Cleartype](https://i.imgur.com/utajxyq.png) | ![Greyscale](https://i.imgur.com/0OelxZH.png) |

| **Default text** | **Alpha blended text** |
|:---:|:---:|
| ![Default](https://i.imgur.com/ZgrJMgP.png) | ![Composited](https://i.imgur.com/4lQU2a4.png) |

| **Default themed controls** | **Custom themed controls** |
|:---:|:---:|
| ![Default Theme](https://i.imgur.com/8hYI1DZ.png) | ![Custom Theme](https://i.imgur.com/vWbelew.png) |

- ## Translucent effects
| **Blur (AccentBlurBehind)** | **Acrylic (SystemBackdrop)** |
|:---:|:---:|
| ![AccentBlurBehind](https://i.imgur.com/tSf5ztk.png) | ![Acrylic SystemBackdrop](https://i.imgur.com/YNktLTu.png) |

| **Mica (SystemBackdrop)** | **MicaAlt (SystemBackdrop)** |
|:---:|:---:|
| ![Mica](https://i.imgur.com/1ciJJck.png) | ![MicaTabbed](https://i.imgur.com/5Dxj5PS.png) |

## Credits 
The custom theme is a close copy of the Rectify 11 theme created by [WinExperiments](https://github.com/WinExperiments).
#
The inspiration for this mod came from the awesome Windows effects customization projects of [Maplespe](https://github.com/Maplespe) and [ALTaleX531](https://github.com/ALTaleX531).
#
Thanks also to [m417z](https://github.com/m417z) for his help and input in completing the mod.

## FAQ

* ⚠️Use Windows 11 File Explorer Styler mod and select the Translucent Explorer11 theme
in order to get translucent WinUI parts of the new file explorer.⚠️

* ❗The new system colors setting option adjusts the [system colors](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getsyscolor) 
in order to blend with the background translucency / custom theme rendering. 
This setting option overrides any process exclusion as these colors are applied system-wide using 
the [SetSysColor](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setsyscolors) API.
Intercepting and changing the system colors in a proper way is quite difficult, more details
in another software project that faced the same problem: https://github.com/namazso/SecureUxTheme/issues/9#issuecomment-611897882 ❗

* ⚠️Set a process rule in the mod's settings with custom theme rendering disabled, in order to reset (if possible) the custom system colors to default for the target process.⚠️

* ❗The Windows custom theme rendering also fixes invisible text by restoring alpha and modifying text colors.
Extending effects to the entire window can result in text being barely readable or even invisible in some cases. 
Enabling HDR, 10bit color depth output, having a black color, or a white background behind the window can cause this. 
This is because most GDI rendering operations ignore or do not preserve alpha values.❗

* ⚠️Prerequisited windows settings to enable the background effects⚠️
    - Transparency effects enabled
    - Energy saver disabled
#
* ⚠️The background effects do not affect most modern windows (UWP/WinUI), 
apps with different front-end rendering (e.g Qt, Electron, Chromium etc.. programs) and native windows with hardcoded colors.⚠️

* ⚠️If parts of the Windows UI colors remain modified after disabling the modification, this is happening when new system colors are applied in a selected Windows custom theme.
Changing the theme to the default and vice versa fixes the problem. As a last resort, you can delete the registry key HKEY_CURRENT_USER\Control Panel\Colors and reboot.⚠️

* ⚠️ARM64 system is only partially supported.⚠️

* ❕The blur effect may show a bleeding effect at the edges of a window when maximized or snapped to the edge of the screen. 
This is caused by default by the AccentBlur API.❕

* ✨The mod works best on the default dark theme.✨

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- RenderingMod:
    - ThemeBackground: TRUE
      $name: 🔷 Windows theme custom rendering
      $description: >-
       Modifies parts of the Windows theme using the Direct2D graphics API and modifies 
       Windows GDI text rendering by patching the alpha channel and adjusting text colors.
        ✨It is recommended to enable this with background translucent effects.
    - SysColors: FALSE
      $name: 🔷 New system colors
      $description: >-
       Modifies additional system UI colors by calling SetSysColors API. (Requires Windows theme custom rendering)
        ⚠️For issues with excluded processes, use process rules in mod's settings. For more refer to the FAQ.
    - AccentColorControls: TRUE
      $name: 🔷 Windows theme accent colorizer
      $description: >-
       Paint with accent color parts of windows theme. (Requires Windows theme custom rendering)
  $name: 🔶 Theme Customization
- BackgroundEffects:
    - type: acrylicblur
      $name: 🔷 Background effects
      $description: >-
        Windows 11 version >= 22621.xxx (22H2) is required for SystemBackdrop effects.
      $options:
      - none: Default
      - acrylicblur: Blur (AccentBlurBehind)
      - acrylicsystem: Acrylic (SystemBackdrop)
      - mica: Mica (SystemBackdrop)
      - mica_tabbed: MicaAlt (SystemBackdrop)
    - AccentBlurBehind: "3A232323"
      $name: 🔷 AccentBlurBehind color blend
      $description: >-
        Blending color with blur background.
        Color in hexadecimal ARGB format e.g. 3A232323
  $name: 🔶 Translucent Effects
- FlyoutsEffects: TRUE
  $name: 🔶 Flyout effects
  $description: >-
    Expand the effects to Win32 flyouts (context menus, dropdown menus, tooltips)
     ✨It is recommended to enable this with both background translucent effects and Windows theme custom rendering.
- RuledPrograms:
    - - target: "Notepad.exe"
        $name: 🔶 Process
        $description: >-
         Entries can be process names, paths or subdirectories for example:
          • Notepad.exe
          • C:\Program Files\Microsoft Office\root\Office16\EXCEL.EXE
          • C:\Users
      - RenderingMod:
          - ThemeBackground: FALSE
            $name: 🔷 Windows theme custom rendering
            $description: >-
              Modifies parts of the Windows theme using the Direct2D graphics API and modifies Windows GDI text rendering by patching the alpha channel and adjusting text colors.
               ✨It is recommended to enable this with background translucent effects.
          - AccentColorControls: FALSE
            $name: 🔷 Windows theme accent colorizer
            $description: >-
              Paint with accent color parts of windows theme. (Requires Windows theme custom rendering)
        $name: 🔶 Theme Customization
      - BackgroundEffects:
        - type: none
          $name: 🔷 Background translucent effects
          $description: >-
           Windows 11 version >= 22621.xxx (22H2) is required for SystemBackdrop effects.
          $options:
          - none: Default
          - acrylicblur: Blur (AccentBlurBehind)
          - acrylicsystem: Acrylic (SystemBackdrop)
          - mica: Mica (SystemBackdrop)
          - mica_tabbed: MicaAlt (SystemBackdrop)
        - AccentBlurBehind: "3A232323"
          $name: 🔷 AccentBlurBehind color blend
          $description: >-
           Blending color with blur background.
            Color in hexadecimal ARGB format e.g. 3A232323
        $name: 🔶 Translucent Effects
  $name: ⏩ Process Rules
  $description: >-
      Add rules to each specified process or processes from specific subdirectories
       ❗ Add process rules for the excluded process instead of using Windhawk's process exclusion when the "New system colors" global setting is enabled.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <vssym32.h>
#include <uxtheme.h>
#include <cmath>
#include <cstdint>
#include <string>
#include <array>
#include <d2d1.h>

template <typename T>
class ComPtr
{
public:
    ComPtr() = default;
    ComPtr(std::nullptr_t) {}
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ComPtr& operator=(std::nullptr_t) { Reset(); return *this; }
    T* Get() const { return ptr_; }
    T* operator->() const { return ptr_; }
    T** operator&() { Reset(); return &ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }
    void Reset()
    {
        if (ptr_) {
            ptr_->Release();
            ptr_ = nullptr;
        }
    }
private:
    T* ptr_ = nullptr;
};

template <typename T>
T ResolveSystemProc(LPCWSTR dllName, LPCSTR procName)
{
    HMODULE hMod = GetModuleHandleW(dllName);
    if (!hMod)
        hMod = LoadLibraryExW(dllName, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    return hMod ? reinterpret_cast<T>(GetProcAddress(hMod, procName)) : nullptr;
}

#define RECTWIDTH(lprc)     ((lprc)->right - (lprc)->left)
#define RECTHEIGHT(lprc)    ((lprc)->bottom - (lprc)->top)

#ifdef _WIN64
#define THISCALL  __cdecl
#define _THISCALL L"__cdecl"
#else
#define THISCALL  __thiscall
#define _THISCALL L"__thiscall"
#endif

#ifdef _WIN64
#define STDCALL  __cdecl
#define _STDCALL L"__cdecl"
#else
#define STDCALL  __stdcall
#define _STDCALL L"__stdcall"
#endif

static constexpr UINT ENABLE = 1;
static constexpr UINT AUTO = 0; // DWMSBT_AUTO
//static constexpr UINT NONE = 1; // DWMSBT_NONE
static constexpr UINT MAINWINDOW = 2; // DWMSBT_MAINWINDOW
static constexpr UINT TRANSIENTWINDOW = 3; // DWMSBT_TRANSIENTWINDOW
static constexpr UINT TABBEDWINDOW = 4; // DWMSBT_TABBEDWINDOW

// Get DPI value from the primary monitor without dependance to DPI-aware API
// TODO: Get DPI per window monitor
UINT GetDpiFromMonitor()
{
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static const auto pGetDpiForMonitor =
        ResolveSystemProc<GetDpiForMonitor_t>(L"shcore.dll", "GetDpiForMonitor");
    if (!pGetDpiForMonitor)
        return USER_DEFAULT_SCREEN_DPI;

    constexpr int kMdtEffectiveDpi = 0;
    // Get monitor handle without the need of a window handle
    HMONITOR hPrimary = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    UINT dpiX = USER_DEFAULT_SCREEN_DPI, dpiY = USER_DEFAULT_SCREEN_DPI;
    if (SUCCEEDED(pGetDpiForMonitor(hPrimary, kMdtEffectiveDpi, &dpiX, &dpiY)))
        return dpiY;
    return USER_DEFAULT_SCREEN_DPI;
}
UINT g_Dpi = USER_DEFAULT_SCREEN_DPI;

typedef HRESULT(WINAPI* pDrawTextWithGlow)(HDC hdcMem, LPWSTR pszText, UINT cch, RECT* pRect, DWORD dwFlags, COLORREF crText,
                                          COLORREF crGlow, UINT nGlowRadius, UINT nGlowIntensity, BOOL fPreMultiply,
                                          DTT_CALLBACK_PROC pfnDrawTextCallback, LPARAM lParam);
static pDrawTextWithGlow DrawTextWithGlow = nullptr;

// Detects system dark/light theme mode
typedef BOOL(WINAPI* pShouldSystemUseDarkMode)();
static pShouldSystemUseDarkMode ShouldSystemUseDarkMode = nullptr;
BOOL g_IsSysThemeDarkMode = FALSE;

// Redirect per ruled program the system colors to hardcoded default ones 
// when custom system colors are applied in global settings.
BOOL g_DefaultSysColors = FALSE;
// Global system colors buffers like Windows does.
std::array<HBRUSH, COLOR_MENUBAR + 1> g_themeCachedCustomSysColorBrushes {nullptr};
std::array<HBRUSH, COLOR_MENUBAR + 1> g_themeCachedDefaultSysColorBrushes {nullptr};
SRWLOCK g_SysColorsLock = SRWLOCK_INIT;

// Helpers for resetting theming containers and attributes
std::wstring GetCurrentWindowsThemePath();
// Lock in order to safely reset theme cache and attributes on theme change
SRWLOCK g_ThemeChangeLock = SRWLOCK_INIT;
std::wstring g_LastThemePath;

// Flag to prevent customizing text colors of Task Manager
BOOL g_InsideTaskMgrProc = FALSE;

BOOL g_InsideExplorerProc = FALSE;

using PUNICODE_STRING = PVOID;
constexpr auto MENUPOPUP_CLASS = L"#32768";
constexpr UINT THEMECLS_COMMONPROPS_PART = 0;

ATOM g_explorerStylerNoBackgroundEffectAtom = 0;

struct Settings{
    BOOL FillBg = FALSE;
    BOOL AccentColorize = FALSE;
    COLORREF AccentColor = 0xFFFFFFFF;
    BOOL SetSystemColors = FALSE;
    COLORREF AccentBlurBehindClr = 0x00000000;
    BOOL FlyoutsEffects = FALSE;
    BOOL Unload = FALSE;

    enum BACKGROUNDTYPE
    {
        Default,
        AccentBlurBehind,
        AcrylicSystemBackdrop,
        Mica,
        MicaAlt,
    } BgType = Default;

} g_settings;

struct ACCENT_POLICY 
{
    INT AccentState;
    INT AccentFlags;
    INT GradientColor;
    INT AnimationId;
};

enum ACCENT_STATE
{
    ACCENT_STATE_DISABLED,
    ACCENT_STATE_ENABLE_GRADIENT,
    ACCENT_STATE_ENABLE_TRANSPARENTGRADIENT,
    ACCENT_STATE_ENABLE_BLURBEHIND,	// Removed in Windows 11 22H2+
    ACCENT_STATE_ENABLE_ACRYLICBLURBEHIND,
    ACCENT_STATE_ENABLE_HOSTBACKDROP,
    ACCENT_STATE_INVALID_STATE
};

enum ACCENT_FLAG
{
    ACCENT_FLAG_NONE,
    ACCENT_FLAG_ENABLE_MODERN_ACRYLIC_RECIPE = 1 << 1,	// Windows 11 22H2+
    ACCENT_FLAG_ENABLE_GRADIENT_COLOR = 1 << 1, // ACCENT_ENABLE_BLURBEHIND
    ACCENT_FLAG_ENABLE_FULLSCREEN = 1 << 2,
    ACCENT_FLAG_ENABLE_BORDER_LEFT = 1 << 5,
    ACCENT_FLAG_ENABLE_BORDER_TOP = 1 << 6,
    ACCENT_FLAG_ENABLE_BORDER_RIGHT = 1 << 7,
    ACCENT_FLAG_ENABLE_BORDER_BOTTOM = 1 << 8,
    ACCENT_FLAG_ENABLE_BLUR_RECT = 1 << 9,	// DwmpUpdateAccentBlurRect, it is conflicted with ACCENT_ENABLE_GRADIENT_COLOR when using ACCENT_ENABLE_BLURBEHIND
    ACCENT_FLAG_ENABLE_BORDER = ACCENT_FLAG_ENABLE_BORDER_LEFT | ACCENT_FLAG_ENABLE_BORDER_TOP 
    | ACCENT_FLAG_ENABLE_BORDER_RIGHT | ACCENT_FLAG_ENABLE_BORDER_BOTTOM
};

struct WINCOMPATTRDATA 
{
    DWORD Attrib;
    PVOID pvData;
    SIZE_T cbData;
};

enum WINDOWCOMPOSITIONATTRIB 
{
    WCA_UNDEFINED,
    WCA_NCRENDERING_ENABLED,
    WCA_NCRENDERING_POLICY,
    WCA_TRANSITIONS_FORCEDISABLED,
    WCA_ALLOW_NCPAINT,
    WCA_CAPTION_BUTTON_BOUNDS,
    WCA_NONCLIENT_RTL_LAYOUT,
    WCA_FORCE_ICONIC_REPRESENTATION,
    WCA_EXTENDED_FRAME_BOUNDS,
    WCA_HAS_ICONIC_BITMAP,
    WCA_THEME_ATTRIBUTES,
    WCA_NCRENDERING_EXILED,
    WCA_NCADORNMENTINFO,
    WCA_EXCLUDED_FROM_LIVEPREVIEW,
    WCA_VIDEO_OVERLAY_ACTIVE,
    WCA_FORCE_ACTIVEWINDOW_APPEARANCE,
    WCA_DISALLOW_PEEK,
    WCA_CLOAK,
    WCA_CLOAKED,
    WCA_ACCENT_POLICY,
    WCA_FREEZE_REPRESENTATION,
    WCA_EVER_UNCLOAKED,
    WCA_VISUAL_OWNER,
    WCA_HOLOGRAPHIC,
    WCA_EXCLUDED_FROM_DDA,
    WCA_PASSIVEUPDATEMODE,
    WCA_USEDARKMODECOLORS,
    WCA_CORNER_STYLE,
    WCA_PART_COLOR,
    WCA_DISABLE_MOVESIZE_FEEDBACK,
    WCA_LAST
};

typedef BOOL(WINAPI* pSetWindowCompositionAttribute)(HWND, WINCOMPATTRDATA*);
pSetWindowCompositionAttribute SetWindowCompositionAttribute = nullptr;

ID2D1Factory* g_d2dFactory = nullptr;
SRWLOCK g_d2dRenderLock = SRWLOCK_INIT;
ID2D1DCRenderTarget* g_d2dRenderTarget = nullptr;
ID2D1SolidColorBrush* g_d2dBrush = nullptr;

VOID InitDirect2D()
{
    if (!g_d2dFactory)
    {
        using D2D1CreateFactory_t = HRESULT(WINAPI*)(D2D1_FACTORY_TYPE, REFIID, const D2D1_FACTORY_OPTIONS*, void**);
        static const auto pD2D1CreateFactory =
            ResolveSystemProc<D2D1CreateFactory_t>(L"d2d1.dll", "D2D1CreateFactory");
        if (pD2D1CreateFactory)
        {
            D2D1_FACTORY_OPTIONS options = {};
            pD2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory),
                               &options, reinterpret_cast<void**>(&g_d2dFactory));
        }
    }
}

VOID ReleaseD2DRenderTarget()
{
    if (g_d2dBrush) {
        g_d2dBrush->Release();
        g_d2dBrush = nullptr;
    }
    if (g_d2dRenderTarget) {
        g_d2dRenderTarget->Release();
        g_d2dRenderTarget = nullptr;
    }
}

VOID ReleaseDirect2D()
{
    AcquireSRWLockExclusive(&g_d2dRenderLock);
    ReleaseD2DRenderTarget();
    if (g_d2dFactory) {
        g_d2dFactory->Release();
        g_d2dFactory = nullptr;
    }
    ReleaseSRWLockExclusive(&g_d2dRenderLock);
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT *puPtrLen)
{
    using VerQueryValueW_t = BOOL(WINAPI*)(LPCVOID, LPCWSTR, LPVOID*, PUINT);
    static const auto pVerQueryValueW =
        ResolveSystemProc<VerQueryValueW_t>(L"version.dll", "VerQueryValueW");
    void *pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    if (pVerQueryValueW)
    {
        HRSRC hResource =
            FindResourceW(hModule, MAKEINTRESOURCEW(VS_VERSION_INFO), RT_VERSION);
        if (hResource)
        {
            HGLOBAL hGlobal = LoadResource(hModule, hResource);
            if (hGlobal)
            {
                void *pData = LockResource(hGlobal);
                if (pData)
                {
                    if (!pVerQueryValueW(pData, L"\\", &pFixedFileInfo, &uPtrLen)
                    || uPtrLen == 0)
                    {
                        pFixedFileInfo = nullptr;
                        uPtrLen = 0;
                    }
                }
            }
        }
    }

    if (puPtrLen)
    {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO *)pFixedFileInfo;
}

/*
  * Loads comctl32.dll, version 6.0.
  * This uses an activation context that uses shell32.dll's manifest
  * to load 6.0, even in apps which don't have the proper manifest for
  * it.
  * From: https://github.com/ramensoftware/windhawk-mods/blob/main/mods/classic-list-group-fix.wh.cpp
*/
HMODULE LoadComCtlModule(void)
{
    HMODULE hShell32 = LoadLibraryW(L"shell32.dll");
    if (!hShell32)
        return nullptr;

    ACTCTXW actCtx = { sizeof(actCtx) };
    actCtx.dwFlags = ACTCTX_FLAG_RESOURCE_NAME_VALID | ACTCTX_FLAG_HMODULE_VALID;
    actCtx.lpResourceName = MAKEINTRESOURCEW(124);
    actCtx.hModule = hShell32;
    HANDLE hActCtx = CreateActCtxW(&actCtx);
    if (hActCtx == INVALID_HANDLE_VALUE)
    {
        FreeLibrary(hShell32);
        return nullptr;
    }

    ULONG_PTR ulCookie = 0;
    BOOL activated = ActivateActCtx(hActCtx, &ulCookie);
    HMODULE hComCtl = LoadLibraryExW(L"comctl32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    /**
      * Certain processes will ignore the activation context and load
      * comctl32.dll 5.82 anyway. If that occurs, just reject it.
      */
    if (hComCtl)
    {
        VS_FIXEDFILEINFO *pVerInfo = GetModuleVersionInfo(hComCtl, nullptr);
        if (!pVerInfo || HIWORD(pVerInfo->dwFileVersionMS) < 6)
        {
            FreeLibrary(hComCtl);
            hComCtl = NULL;
        }
    }
    if (activated)
        DeactivateActCtx(0, ulCookie);
    ReleaseActCtx(hActCtx);
    FreeLibrary(hShell32);
    return hComCtl;
}

using NtUserCreateWindowEx_t = HWND(WINAPI*)(DWORD, PUNICODE_STRING, LPCWSTR, PUNICODE_STRING, DWORD, LONG, LONG, LONG, LONG, HWND, HMENU, HINSTANCE, LPVOID, DWORD, DWORD, DWORD, VOID*);
NtUserCreateWindowEx_t NtUserCreateWindowEx_Original;

static decltype(&DwmExtendFrameIntoClientArea) DwmExtendFrameIntoClientArea_orig = nullptr;
static decltype(&DwmSetWindowAttribute) DwmSetWindowAttribute_orig = nullptr;

static decltype(&DrawTextW) DrawTextW_orig = nullptr;
static decltype(&ExtTextOutW) ExtTextOutW_orig = nullptr;
static decltype(&DrawThemeText) DrawThemeText_orig = nullptr;
static decltype(&DrawThemeTextEx) DrawThemeTextEx_orig = nullptr;

static decltype(&GetThemeColor) GetThemeColor_orig = nullptr;
static decltype(&DrawThemeBackground) DrawThemeBackground_orig = nullptr;
static decltype(&DrawThemeBackgroundEx) DrawThemeBackgroundEx_orig = nullptr;
static decltype(&GetThemeMargins) GetThemeMargins_orig = nullptr;
static decltype(&GetThemeTransitionDuration) GetThemeTransitionDuration_orig = nullptr;
static decltype (&GetThemeFont) GetThemeFont_orig = nullptr;
static decltype(&GetSysColor) GetSysColor_orig = GetSysColor; // Assign the pointer to the original function as we call HookedSysColor() even if the function isn't hooked.
static decltype(&GetSysColorBrush) GetSysColorBrush_orig = GetSysColorBrush;
static decltype(&FillRect) FillRect_orig = nullptr;
static decltype(&DrawThemeEdge) DrawThemeEdge_orig = nullptr;
static decltype(&DefWindowProcW) DefWindowProc_orig = nullptr;

VOID NewWindowShown(HWND);
VOID HandleEffects(HWND hWnd);

inline int GetWindowClassBuf(HWND hWnd, WCHAR (&buffer)[256])
{
    if (!hWnd) {
        buffer[0] = L'\0';
        return 0;
    }
    int len = GetClassNameW(hWnd, buffer, ARRAYSIZE(buffer));
    if (len <= 0) {
        buffer[0] = L'\0';
        return 0;
    }
    return len;
}

BOOL IsWindowClass(HWND hWnd, LPCWSTR className)
{
    WCHAR buffer[256];
    return GetWindowClassBuf(hWnd, buffer) > 0 && wcscmp(buffer, className) == 0;
}

BOOL IsWindowCloaked(HWND hwnd) {
    BOOL isCloaked = FALSE;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &isCloaked,
                                           sizeof(isCloaked))) &&
           isCloaked;
}

BOOL IsFlyoutClassName(LPCWSTR cls)
{
    return wcscmp(cls, TOOLTIPS_CLASS) == 0
        || wcscmp(cls, L"DropDown") == 0
        || wcscmp(cls, L"ViewControlClass") == 0
        || wcscmp(cls, MENUPOPUP_CLASS) == 0
        || wcscmp(cls, L"MicrosoftWindowsTooltip") == 0
        || wcscmp(cls, L"BaseBar") == 0; // Support m417z Folder Hover Menu mod
}

BOOL isWindowFlyout(HWND hWnd)
{
    WCHAR cls[256];
    return GetWindowClassBuf(hWnd, cls) > 0 && IsFlyoutClassName(cls);
}

BOOL IsWindowEligible(HWND hWnd) 
{       
    WCHAR cls[256];
    int clsLen = GetWindowClassBuf(hWnd, cls);

    if (g_settings.FlyoutsEffects && clsLen > 0 && IsFlyoutClassName(cls))
        return TRUE;
    
    LONG_PTR styleEx = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
    
    HWND hParentWnd = GetAncestor(hWnd, GA_PARENT);
    if (hParentWnd && hParentWnd != GetDesktopWindow())
        return FALSE;
    
    BOOL hasTitleBar = (style & WS_CAPTION) == WS_CAPTION;
    BOOL hasCaptionButtons = (style & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX)) != 0;
    BOOL hasSystemMenu = (style & WS_SYSMENU) != 0;
    BOOL hasThickFrame = (style & WS_THICKFRAME) == WS_THICKFRAME;
    BOOL isWindowCEF = clsLen > 0 && (wcscmp(cls, L"Chrome_WidgetWin_1") == 0 || wcscmp(cls, L"Chrome_WidgetWin_0") == 0);

    // https://devblogs.microsoft.com/oldnewthing/20200302-00/?p=103507
    // Allow containers of Windows Store apps (WinStore.exe, Settings.exe, etc.)
    // Allow also Chromium Embedded Framework (Brave.exe) created as cloaked.
    if (IsWindowCloaked(hWnd) && !isWindowCEF && (clsLen == 0 || wcscmp(cls, L"ApplicationFrameWindow") != 0))
        return FALSE;

    // Windows become disabled even when they are displayed (e.g. Recycle Bin) when a pop-up window opens in front.
    if (!IsWindowEnabled(hWnd) && !IsWindowVisible(hWnd))
        return FALSE;
    
    // Pass ineligible CEF windows like Discord/Vencord
    if (isWindowCEF && (hasCaptionButtons || hasTitleBar))
        return TRUE;
    // Fixes Snipping Tool recording
    if ((styleEx & WS_EX_NOACTIVATE) || (styleEx & WS_EX_TRANSPARENT))
        return FALSE;
    // Most top-level windows
    if ((style & WS_POPUPWINDOW) == WS_POPUPWINDOW || (style & WS_OVERLAPPEDWINDOW) == WS_OVERLAPPEDWINDOW 
       || (styleEx & WS_EX_DLGMODALFRAME) == WS_EX_DLGMODALFRAME) // || (styleEx & WS_EX_CONTROLPARENT) == WS_EX_CONTROLPARENT)
            return TRUE;
    // Overlapped windows like the Win32 progress window
    if (hasTitleBar && hasSystemMenu && (hasCaptionButtons || hasThickFrame))
        return TRUE;

    return FALSE;
}

std::wstring GetCurrentWindowsThemePath() 
{
    std::wstring themePath;
    HKEY hKey = nullptr;

    LSTATUS status = RegOpenKeyExW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes",
        0,
        KEY_READ,
        &hKey
    );

    if (status != ERROR_SUCCESS)
        return L"";

    // 2. Query the size of the string buffer first
    DWORD bufferSize = 0;
    status = RegQueryValueExW(
        hKey,
        L"CurrentTheme",
        nullptr,
        nullptr,
        nullptr, // Pass nullptr to just get the required size
        &bufferSize
    );

    // 3. Allocate the string buffer and fetch the actual data
    if (status == ERROR_SUCCESS && bufferSize > 0) 
    {
        // Resize our wstring to fit the data (bufferSize includes the null terminator)
        themePath.resize(bufferSize / sizeof(wchar_t) - 1);

        status = RegQueryValueExW(
            hKey,
            L"CurrentTheme",
            nullptr,
            nullptr,
            reinterpret_cast<LPBYTE>(&themePath[0]),
            &bufferSize
        );

        if (status != ERROR_SUCCESS)
            themePath.clear();
    }
    RegCloseKey(hKey);

    return themePath;
}

enum AccentColorShade
{
    SystemAccentColorLight3,
    SystemAccentColorLight2,
    SystemAccentColorLight1,
    SystemAccentColorBase,
    SystemAccentColorDark1,
    SystemAccentColorDark2,
    SystemAccentColorDark3,
    Unused,
    AccentColorCount
};

class AccentPalette
{
public:
    std::array<COLORREF, AccentColorCount> Colors{};
    BOOL LoadAccentPalette();
    void Init()
    {
        if (!LoadAccentPalette())
            Colors.fill(GetSysColor(COLOR_HIGHLIGHT));
    }
};
AccentPalette g_AccentPalette;

BOOL AccentPalette::LoadAccentPalette()
{
    const LPCWSTR kAccentRegPath = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent";
    const LPCWSTR kAccentPaletteValue = L"AccentPalette";

    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kAccentRegPath, 0, KEY_READ, &hKey) != ERROR_SUCCESS)
        return FALSE;

    BYTE data[32] = {};
    DWORD dataSize = sizeof(data);
    DWORD type = 0;

    if (RegQueryValueExW(hKey, kAccentPaletteValue, nullptr, &type, data, &dataSize) != ERROR_SUCCESS || type != REG_BINARY || dataSize < AccentColorCount * 4)
    {
        RegCloseKey(hKey);
        return FALSE;
    }

    RegCloseKey(hKey);

    for (INT i = 0; i < AccentColorCount; ++i)
    {
        DWORD color = *reinterpret_cast<DWORD*>(&data[i * 4]);
        Colors[i] = color;
    }
    return TRUE;
}

COLORREF GetAccentColor()
{
    // In some programs, e.g. snippingtool.exe, the default blue accent color is used instead of the Windows theme with DwmGetColorizationColor.
    // Use the immersive color API if available, fall back to DwmGetColorizationColor
    // https://github.com/ALTaleX531/TranslucentFlyouts/blob/017970cbac7b77758ab6217628912a8d551fcf7c/Common/ThemeHelper.hpp#L278
    static const auto s_GetImmersiveColorFromColorSetEx{reinterpret_cast<DWORD(WINAPI*)(DWORD dwImmersiveColorSet, DWORD dwImmersiveColorType, BOOL bIgnoreHighContrast, DWORD dwHighContrastCacheMode)>(GetProcAddress(GetModuleHandleW(L"UxTheme.dll"), MAKEINTRESOURCEA(95)))};
    static const auto s_GetImmersiveColorTypeFromName{reinterpret_cast<DWORD(WINAPI*)(LPCWSTR name)>(GetProcAddress(GetModuleHandleW(L"UxTheme.dll"), MAKEINTRESOURCEA(96)))};
    static const auto s_GetImmersiveUserColorSetPreference{reinterpret_cast<DWORD(WINAPI*)(BOOL bForceCheckRegistry, BOOL bSkipCheckOnFail)>(GetProcAddress(GetModuleHandleW(L"UxTheme.dll"), MAKEINTRESOURCEA(98)))};

    COLORREF AccentClr{ 0 };
    BOOL opaque = FALSE;
    
    if (s_GetImmersiveColorFromColorSetEx && s_GetImmersiveColorTypeFromName && s_GetImmersiveUserColorSetPreference) 
    {
        static const DWORD s_colorType = s_GetImmersiveColorTypeFromName(L"ImmersiveStartHoverBackground");
        AccentClr = s_GetImmersiveColorFromColorSetEx(
            s_GetImmersiveUserColorSetPreference(FALSE, FALSE),
            s_colorType,
            TRUE,
            0
        );
        return RGB((AccentClr & 0xFF), (AccentClr >> 8) & 0xFF, (AccentClr >> 16) & 0xFF);
    }
    else if (SUCCEEDED(DwmGetColorizationColor(&AccentClr, &opaque)))
    {
        return RGB((AccentClr >> 16) & 0xFF, (AccentClr >> 8) & 0xFF,  AccentClr & 0xFF);
    }
    else
        return g_AccentPalette.Colors[SystemAccentColorBase];
}

D2D1_COLOR_F MyD2D1Color(BYTE A, BYTE R, BYTE G, BYTE B)
{
    return D2D1_COLOR_F{
        static_cast<FLOAT>(R) / 255.0f,
        static_cast<FLOAT>(G) / 255.0f,
        static_cast<FLOAT>(B) / 255.0f,
        static_cast<FLOAT>(A) / 255.0f
    };
}

D2D1_COLOR_F MyD2D1Color(BYTE R, BYTE G, BYTE B)
{
    return MyD2D1Color(255, R, G, B);
}

D2D1_COLOR_F IsAccentColorPossibleD2D(BYTE A, BYTE R, BYTE G, BYTE B, AccentColorShade AccentShade = SystemAccentColorBase)
{
    if (g_settings.AccentColorize)
    {       
        // Change light/dark accent shades to dark/light depending theme dark mode
        /* if (ShouldSystemUseDarkMode() && AccentShade > 3)
            AccentShade = static_cast<AccentColorShade>(6 - AccentShade);
        else if (!ShouldSystemUseDarkMode() && AccentShade < 3)
            AccentShade = static_cast<AccentColorShade>(6 - AccentShade); */
        R = GetRValue(g_AccentPalette.Colors[(INT)AccentShade]);
        G = GetGValue(g_AccentPalette.Colors[(INT)AccentShade]);
        B = GetBValue(g_AccentPalette.Colors[(INT)AccentShade]);
        return MyD2D1Color(A, R, G, B);
    }
    else
        return MyD2D1Color(A, R, G, B);
}

D2D1_COLOR_F IsAccentColorPossibleD2D(BYTE R, BYTE G, BYTE B, AccentColorShade AccentShade = SystemAccentColorBase)
{
    if (g_settings.AccentColorize)
    {   
        // Change light/dark accent shades to dark/light depending theme dark mode
        /* if (ShouldSystemUseDarkMode() && AccentShade > 3)
            AccentShade = static_cast<AccentColorShade>(6 - AccentShade);
        else if (!ShouldSystemUseDarkMode() && AccentShade < 3)
            AccentShade = static_cast<AccentColorShade>(6 - AccentShade); */
        R = GetRValue(g_AccentPalette.Colors[(INT)AccentShade]);
        G = GetGValue(g_AccentPalette.Colors[(INT)AccentShade]);
        B = GetBValue(g_AccentPalette.Colors[(INT)AccentShade]);
        return MyD2D1Color(255, R, G, B);
    }
    else
        return MyD2D1Color(R, G, B);
}

HRESULT WINAPI HookedDwmSetWindowAttribute(HWND hWnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute)
{
    if (dwAttribute != DWMWA_WINDOW_CORNER_PREFERENCE
        && dwAttribute != DWMWA_SYSTEMBACKDROP_TYPE
        && dwAttribute != DWMWA_USE_HOSTBACKDROPBRUSH)
        return DwmSetWindowAttribute_orig(hWnd, dwAttribute, pvAttribute, cbAttribute);

    if(!IsWindowEligible(hWnd))
        return DwmSetWindowAttribute_orig(hWnd, dwAttribute, pvAttribute, cbAttribute);
    
    // Popup menus (#32768) pass here by default to paint 
    // handle by the internal uxtheme function CThemeMenuPopup::EnableRoundedCorners()
    if (dwAttribute == DWMWA_WINDOW_CORNER_PREFERENCE && g_settings.FlyoutsEffects && IsWindowClass(hWnd, MENUPOPUP_CLASS)) {
        UINT menuCornerRadius = DWMWCP_ROUND;
        return DwmSetWindowAttribute_orig(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &menuCornerRadius, sizeof(menuCornerRadius));
    }
    
    if ((dwAttribute == DWMWA_SYSTEMBACKDROP_TYPE || dwAttribute == DWMWA_USE_HOSTBACKDROPBRUSH) && g_settings.BgType != g_settings.Default)
    {
        if (g_settings.BgType == g_settings.AccentBlurBehind)
            return DwmSetWindowAttribute_orig(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &AUTO, sizeof(UINT));
        if(g_settings.BgType == g_settings.AcrylicSystemBackdrop)
            return DwmSetWindowAttribute_orig(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &TRANSIENTWINDOW, sizeof(UINT));
        else if(g_settings.BgType == g_settings.MicaAlt)
            return DwmSetWindowAttribute_orig(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &TABBEDWINDOW, sizeof(UINT));
        else if(g_settings.BgType == g_settings.Mica)
            return DwmSetWindowAttribute_orig(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &MAINWINDOW, sizeof(UINT));
    }
    
    return DwmSetWindowAttribute_orig(hWnd, dwAttribute, pvAttribute, cbAttribute);
}

HRESULT WINAPI HookedDwmExtendFrameIntoClientArea(HWND hWnd, const MARGINS* pMarInset)
{
    if(!IsWindowEligible(hWnd))
        [[clang::musttail]]return DwmExtendFrameIntoClientArea_orig(hWnd, pMarInset);
    
    if(!IsWindowClass(hWnd, L"CASCADIA_HOSTING_WINDOW_CLASS")) {
        static const MARGINS margins = {-1, -1, -1, -1};
        [[clang::musttail]]return DwmExtendFrameIntoClientArea_orig(hWnd, &margins);
    }
    else
        [[clang::musttail]]return DwmExtendFrameIntoClientArea_orig(hWnd, pMarInset);
}

HWND WINAPI HookedNtUserCreateWindowEx(DWORD dwExStyle,
                                       PUNICODE_STRING UnsafeClassName,
                                       LPCWSTR         VersionedClass,
                                       PUNICODE_STRING UnsafeWindowName,
                                       DWORD           dwStyle,
                                       LONG            x,
                                       LONG            y,
                                       LONG            nWidth,
                                       LONG            nHeight,
                                       HWND            hWndParent,
                                       HMENU           hMenu,
                                       HINSTANCE       hInstance,
                                       LPVOID          lpParam,
                                       DWORD           dwShowMode,
                                       DWORD           dwUnknown1,
                                       DWORD           dwUnknown2,
                                       VOID*           qwUnknown3) 
{
    HWND hWnd = NtUserCreateWindowEx_Original(
        dwExStyle, UnsafeClassName, VersionedClass, UnsafeWindowName, dwStyle,
        x, y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam,
        dwShowMode, dwUnknown1, dwUnknown2, qwUnknown3);
    
    if(hWnd)
        NewWindowShown(hWnd);

    return hWnd;
}

enum class ThemeClass : uint8_t
{
    Unknown = 0,
    AddressBand,
    AeroWizard,
    AeroWizardStyle,
    Button,
    ChartView,
    ComboBox,
    Combobox,
    CommandModule,
    CommonItemsDialog,
    ControlPanel,
    ControlPanelStyle,
    DragDrop,
    Edit,
    Header,
    ItemsView,
    ListView,
    Listbox,
    Menu,
    MonthCal,
    Navigation,
    PreviewPane,
    Progress,
    Rebar,
    ScrollBar,
    ScrollbarStyle,
    SearchBox,
    SearchEditBox,
    Spin,
    Static,
    Status,
    Tab,
    TaskDialog,
    TaskDialogStyle,
    TaskManager,
    Toolbar,
    Tooltip,
    TrackBar,
    TreeView,
};

constexpr uint32_t ThemeClassHash(LPCWSTR s)
{
    uint32_t h = 2166136261u;
    while (*s) {
        h ^= static_cast<uint32_t>(*s++);
        h *= 16777619u;
    }
    return h;
}

ThemeClass GetThemeClassId(HTHEME hTheme)
{
    typedef HRESULT(WINAPI* pGetThemeClass)(HTHEME, LPCTSTR, INT);
    static auto GetClassName = (pGetThemeClass)GetProcAddress(GetModuleHandleW(L"uxtheme"), MAKEINTRESOURCEA(74));
    if (!hTheme || !GetClassName)
        return ThemeClass::Unknown;

    WCHAR buffer[256];
    if (FAILED(GetClassName(hTheme, buffer, ARRAYSIZE(buffer))))
        return ThemeClass::Unknown;

    switch (ThemeClassHash(buffer))
    {
        case ThemeClassHash(L"AddressBand"):       return wcscmp(buffer, L"AddressBand") == 0 ? ThemeClass::AddressBand : ThemeClass::Unknown;
        case ThemeClassHash(L"AeroWizard"):        return wcscmp(buffer, L"AeroWizard") == 0 ? ThemeClass::AeroWizard : ThemeClass::Unknown;
        case ThemeClassHash(L"AeroWizardStyle"):   return wcscmp(buffer, L"AeroWizardStyle") == 0 ? ThemeClass::AeroWizardStyle : ThemeClass::Unknown;
        case ThemeClassHash(L"Button"):            return wcscmp(buffer, L"Button") == 0 ? ThemeClass::Button : ThemeClass::Unknown;
        case ThemeClassHash(L"ChartView"):         return wcscmp(buffer, L"ChartView") == 0 ? ThemeClass::ChartView : ThemeClass::Unknown;
        case ThemeClassHash(L"ComboBox"):          return wcscmp(buffer, L"ComboBox") == 0 ? ThemeClass::ComboBox : ThemeClass::Unknown;
        case ThemeClassHash(L"Combobox"):          return wcscmp(buffer, L"Combobox") == 0 ? ThemeClass::Combobox : ThemeClass::Unknown;
        case ThemeClassHash(L"CommandModule"):     return wcscmp(buffer, L"CommandModule") == 0 ? ThemeClass::CommandModule : ThemeClass::Unknown;
        case ThemeClassHash(L"CommonItemsDialog"): return wcscmp(buffer, L"CommonItemsDialog") == 0 ? ThemeClass::CommonItemsDialog : ThemeClass::Unknown;
        case ThemeClassHash(L"ControlPanel"):      return wcscmp(buffer, L"ControlPanel") == 0 ? ThemeClass::ControlPanel : ThemeClass::Unknown;
        case ThemeClassHash(L"ControlPanelStyle"): return wcscmp(buffer, L"ControlPanelStyle") == 0 ? ThemeClass::ControlPanelStyle : ThemeClass::Unknown;
        case ThemeClassHash(L"DragDrop"):          return wcscmp(buffer, L"DragDrop") == 0 ? ThemeClass::DragDrop : ThemeClass::Unknown;
        case ThemeClassHash(L"Edit"):              return wcscmp(buffer, L"Edit") == 0 ? ThemeClass::Edit : ThemeClass::Unknown;
        case ThemeClassHash(L"Header"):            return wcscmp(buffer, L"Header") == 0 ? ThemeClass::Header : ThemeClass::Unknown;
        case ThemeClassHash(L"ItemsView"):         return wcscmp(buffer, L"ItemsView") == 0 ? ThemeClass::ItemsView : ThemeClass::Unknown;
        case ThemeClassHash(L"ListView"):          return wcscmp(buffer, L"ListView") == 0 ? ThemeClass::ListView : ThemeClass::Unknown;
        case ThemeClassHash(L"Listbox"):           return wcscmp(buffer, L"Listbox") == 0 ? ThemeClass::Listbox : ThemeClass::Unknown;
        case ThemeClassHash(L"Menu"):              return wcscmp(buffer, L"Menu") == 0 ? ThemeClass::Menu : ThemeClass::Unknown;
        case ThemeClassHash(L"MonthCal"):          return wcscmp(buffer, L"MonthCal") == 0 ? ThemeClass::MonthCal : ThemeClass::Unknown;
        case ThemeClassHash(L"Navigation"):        return wcscmp(buffer, L"Navigation") == 0 ? ThemeClass::Navigation : ThemeClass::Unknown;
        case ThemeClassHash(L"PreviewPane"):       return wcscmp(buffer, L"PreviewPane") == 0 ? ThemeClass::PreviewPane : ThemeClass::Unknown;
        case ThemeClassHash(L"Progress"):          return wcscmp(buffer, L"Progress") == 0 ? ThemeClass::Progress : ThemeClass::Unknown;
        case ThemeClassHash(L"Rebar"):             return wcscmp(buffer, L"Rebar") == 0 ? ThemeClass::Rebar : ThemeClass::Unknown;
        case ThemeClassHash(L"ScrollBar"):         return wcscmp(buffer, L"ScrollBar") == 0 ? ThemeClass::ScrollBar : ThemeClass::Unknown;
        case ThemeClassHash(L"ScrollbarStyle"):    return wcscmp(buffer, L"ScrollbarStyle") == 0 ? ThemeClass::ScrollbarStyle : ThemeClass::Unknown;
        case ThemeClassHash(L"SearchBox"):         return wcscmp(buffer, L"SearchBox") == 0 ? ThemeClass::SearchBox : ThemeClass::Unknown;
        case ThemeClassHash(L"SearchEditBox"):     return wcscmp(buffer, L"SearchEditBox") == 0 ? ThemeClass::SearchEditBox : ThemeClass::Unknown;
        case ThemeClassHash(L"Spin"):              return wcscmp(buffer, L"Spin") == 0 ? ThemeClass::Spin : ThemeClass::Unknown;
        case ThemeClassHash(L"Static"):            return wcscmp(buffer, L"Static") == 0 ? ThemeClass::Static : ThemeClass::Unknown;
        case ThemeClassHash(L"Status"):            return wcscmp(buffer, L"Status") == 0 ? ThemeClass::Status : ThemeClass::Unknown;
        case ThemeClassHash(L"Tab"):               return wcscmp(buffer, L"Tab") == 0 ? ThemeClass::Tab : ThemeClass::Unknown;
        case ThemeClassHash(L"TaskDialog"):        return wcscmp(buffer, L"TaskDialog") == 0 ? ThemeClass::TaskDialog : ThemeClass::Unknown;
        case ThemeClassHash(L"TaskDialogStyle"):   return wcscmp(buffer, L"TaskDialogStyle") == 0 ? ThemeClass::TaskDialogStyle : ThemeClass::Unknown;
        case ThemeClassHash(L"TaskManager"):       return wcscmp(buffer, L"TaskManager") == 0 ? ThemeClass::TaskManager : ThemeClass::Unknown;
        case ThemeClassHash(L"Toolbar"):           return wcscmp(buffer, L"Toolbar") == 0 ? ThemeClass::Toolbar : ThemeClass::Unknown;
        case ThemeClassHash(L"Tooltip"):           return wcscmp(buffer, L"Tooltip") == 0 ? ThemeClass::Tooltip : ThemeClass::Unknown;
        case ThemeClassHash(L"TrackBar"):          return wcscmp(buffer, L"TrackBar") == 0 ? ThemeClass::TrackBar : ThemeClass::Unknown;
        case ThemeClassHash(L"TreeView"):          return wcscmp(buffer, L"TreeView") == 0 ? ThemeClass::TreeView : ThemeClass::Unknown;
        default:                                  return ThemeClass::Unknown;
    }
}

// Alpha gamma correction LUT — built once at process startup.
// Applies sRGB inverse gamma ^(1/1.4) to coverage values, which:
// Brightens antialiased edge pixels
// Closely matches DrawTextWithGlow's CGamma table behavior
// Requires no RGB linearization — operates on alpha only
static std::array<BYTE, 256> g_textAlphaGammaLUT = {0};
VOID GenerateTextAlphaGammaLUT()
{
    for (INT i = 0; i < 256; ++i) 
    {
        FLOAT a = i * (1.0f / 255.0f);
        // a = 1.0 (white luma) -> gamma = 1.5
        // a = 0.0 (black luma) -> gamma = 1.2
        FLOAT gamma = 1.2f + (0.3f * a);
        // Apply the dynamic inverse gamma
        FLOAT g = powf(a, 1.0f / gamma);
        g_textAlphaGammaLUT[i] = (BYTE)(g * 255.0f + 0.5f);
    }
}

BOOL ExtTextOutBkPaint(HDC hdc, LPCRECT lprect, UINT options)
{
    if (!(options & ETO_OPAQUE)) 
        return TRUE;
        
    // Make opaque highlighted text background rectangle
    if (GetBkColor(hdc) == GetSysColor(COLOR_HIGHLIGHT)) 
    {
        BP_PAINTPARAMS params = { sizeof(BP_PAINTPARAMS) };
        HDC memDC = nullptr;
        HPAINTBUFFER hpb = BeginBufferedPaint(hdc, lprect, BPBF_TOPDOWNDIB, &params, &memDC); 
        if (!hpb) {
            Wh_Log(L"Failed BeginBufferedPaint error:0x%08x", GetLastError());
            return FALSE;
        }

        FillRect(memDC, lprect, GetSysColorBrush(COLOR_HIGHLIGHT));
        BufferedPaintMakeOpaque(hpb, lprect);

        if (FAILED(EndBufferedPaint(hpb, TRUE))) {
            Wh_Log(L"EndBufferedPaint failed error:0x%08x", GetLastError());
            return FALSE;
        }
    }
    else {
        ExtTextOutW_orig(hdc, 0, 0, ETO_OPAQUE, lprect, nullptr, 0, nullptr);
    }
    return TRUE;
}

BOOL ExtTextOutComposition(HDC hdc, HPAINTBUFFER hpb, LPCRECT pTextRect)
{
    RGBQUAD* pPixels = nullptr;
    INT rowWidth = 0; // stride
    if (FAILED(GetBufferedPaintBits(hpb, &pPixels, &rowWidth))) {
        EndBufferedPaint(hpb, FALSE);
        Wh_Log(L"Failed GetBufferedPaintBits error:0x%08x", GetLastError());
        return FALSE;
    }

    INT txtRcHeight = RECTHEIGHT(pTextRect);
    INT txtRcWidth = RECTWIDTH(pTextRect);
    
    COLORREF textColor = GetTextColor(hdc);
    BYTE pxBlue = GetBValue(textColor);
    BYTE pxGreen = GetGValue(textColor);
    BYTE pxRed = GetRValue(textColor);
    
    // Alpha composition
    for (INT cy = 0; cy < txtRcHeight; ++cy) {
        RGBQUAD* row = pPixels + (cy * rowWidth);
        for (INT cx = 0; cx < txtRcWidth; ++cx) {
            RGBQUAD& px = row[cx];
            // Avoid background pixels
            if (((*reinterpret_cast<const DWORD*>(&px)) & 0x00FFFFFF) == 0)
                continue;
            
            // Greyscale alpha
            BYTE luma = (px.rgbBlue + (px.rgbGreen << 1) + px.rgbRed) >> 2;          
            // Gamma alpha correction
            BYTE txtA = g_textAlphaGammaLUT[luma];
            
            px.rgbBlue     = (pxBlue * txtA) >> 8;
            px.rgbGreen    = (pxGreen * txtA) >> 8;
            px.rgbRed      = (pxRed * txtA) >> 8;
            px.rgbReserved = txtA;
        }
    }
    
    return TRUE;
}

VOID ExtTextOutAlignRect(HDC hdc, POINT &point, SIZE textSize, UINT textAlignment)
{
    // TA_BASELINE's bits are a superset of TA_BOTTOM's, and TA_CENTER's are
    // a superset of TA_RIGHT's - mask the field and compare for equality
    // rather than testing individual bits, or TA_CENTER/TA_BASELINE get
    // misread as TA_RIGHT/TA_BOTTOM.
    UINT vAlign = textAlignment & (TA_BOTTOM | TA_BASELINE);
    UINT hAlign = textAlignment & (TA_RIGHT | TA_CENTER);
    if (vAlign == TA_BASELINE)
    {
        TEXTMETRIC tm;
        if (GetTextMetrics(hdc, &tm))
            point.y = point.y - tm.tmAscent;        
    }
    else if (vAlign == TA_BOTTOM)
        point.y = point.y - textSize.cy;

    if (hAlign == TA_CENTER)
        point.x = point.x - textSize.cx / 2;
    else if (hAlign == TA_RIGHT)
        point.x = point.x - textSize.cx;

    return;
}

VOID ExtTextOutDxWidth(UINT options, const INT* lpDx, UINT c, SIZE& textSize)
{    
    INT dx = 0;
    INT dy = 0;
    UINT stride = (options & ETO_PDY) ? 2 : 1;
    
    for (UINT i = 0; i < c; i++)
    {
        dx += lpDx[i * stride];
        if (options & ETO_PDY)
            dy += lpDx[i * stride + 1];
    }
    
    textSize.cx = std::max<LONG>(textSize.cx, dx);
    if (options & ETO_PDY)
        textSize.cy += abs(dy); // Expand height to encompass the vertical shifting
}

// Calculate text boundaries
BOOL ExtTextOutCalcRect(HDC hdc, POINT point, UINT options, RECT& textRect,
                        LPCRECT lprect, LPCWSTR lpString, UINT c, const INT* lpDx, UINT ta)
{
    SIZE textSize = {0};

    BOOL res = (options & ETO_GLYPH_INDEX)
        ? GetTextExtentPointI(hdc, (WORD*)lpString, c, &textSize)
        : GetTextExtentPoint32W(hdc, lpString, c, &textSize);
    if (!res)
        return FALSE;

    if (lpDx)
        ExtTextOutDxWidth(options, lpDx, c, textSize);
    if (ta)
        ExtTextOutAlignRect(hdc, point, textSize, ta);

    SetRect(&textRect, point.x, point.y, point.x + textSize.cx, point.y + textSize.cy);

    if (lprect) {
        if (options & ETO_CLIPPED)                        // GDI clips the glyphs to it
            IntersectRect(&textRect, &textRect, lprect);
        if (options & ETO_OPAQUE)                         // ...and fills it
            UnionRect(&textRect, &textRect, lprect);
    }

    return !IsRectEmpty(&textRect);
}

BOOL WINAPI HookedExtTextOutW(
    HDC hdc,
    INT x,
    INT y,
    UINT options,
    LPCRECT lprect,
    LPCWSTR lpString,
    UINT c,
    const INT* lpDx)
{   
    if (!hdc || !lpString || !c || !options)
        return ExtTextOutW_orig(hdc, x, y, options, lprect, lpString, c, lpDx);

    if ((options & (ETO_OPAQUE | ETO_CLIPPED)) && (!lprect || IsRectEmpty(lprect)))
        return ExtTextOutW_orig(hdc, x, y, options, lprect, lpString, c, lpDx);

    UINT ta = GetTextAlign(hdc);
    if (ta & TA_UPDATECP)
        return ExtTextOutW_orig(hdc, x, y, options, lprect, lpString, c, lpDx);

    RECT textRect {0};
    if (!ExtTextOutCalcRect(hdc, {x, y}, options, textRect, lprect, lpString, c, lpDx, ta))
        return ExtTextOutW_orig(hdc, x, y, options, lprect, lpString, c, lpDx);

    if (!ExtTextOutBkPaint(hdc, lprect, options))
        return ExtTextOutW_orig(hdc, x, y, options, lprect, lpString, c, lpDx);
            
    // https://devblogs.microsoft.com/oldnewthing/20110520-00/?p=10613
    BP_PAINTPARAMS params = { sizeof(BP_PAINTPARAMS) };
    params.dwFlags = BPPF_ERASE | BPPF_NOCLIP;
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    params.pBlendFunction = &blend;

    HDC memDC = nullptr;
    HPAINTBUFFER hpb = BeginBufferedPaint(hdc, &textRect, BPBF_TOPDOWNDIB, &params, &memDC);
    if (!hpb) {
        Wh_Log(L"Failed BeginBufferedPaint error:0x%08x", GetLastError());
        return ExtTextOutW_orig(hdc, x, y, options, lprect, lpString, c, lpDx);
    }

    SelectObject(memDC, GetCurrentObject(hdc, OBJ_FONT));
    SetTextAlign(memDC, ta);
    SetLayout(memDC, GetLayout(hdc));
    SetBkMode(memDC, TRANSPARENT);
    SetTextColor(memDC, RGB(255, 255, 255)); // White text mask

    // Remove default background painting operation, as it done by our ExtTextOutBkPaint helper
    WINBOOL res = ExtTextOutW_orig(memDC, x, y, options & ~ETO_OPAQUE, lprect, lpString, c, lpDx);

    // Text greyscale alpha composition
    if (!ExtTextOutComposition(hdc, hpb, &textRect))
        return ExtTextOutW_orig(hdc, x, y, options, lprect, lpString, c, lpDx);

    // EndBufferedPaint executes AlphaBlend only on DIBs otherwise applies BitBlt.
    if (FAILED(EndBufferedPaint(hpb, TRUE))) {
        Wh_Log(L"EndBufferedPaint failed error:0x%08x", GetLastError());
        return ExtTextOutW_orig(hdc, x, y, options, lprect, lpString, c, lpDx);
    }
    return res;
}

// Bypass alpha blending operation done by DrawTextWithGlow (e.g context menus, win32 adressbar) as it is done by our ExtTextOutW hook.
HRESULT WINAPI HookedDrawTextWithGlow(HDC hdcMem, LPWSTR pszText, UINT cch, RECT* pRect, DWORD dwFlags, COLORREF crText,
                                      COLORREF crGlow, UINT nGlowRadius, UINT nGlowIntensity, BOOL fPreMultiply,
                                      DTT_CALLBACK_PROC pfnDrawTextCallback, LPARAM lParam)
{
    if (pRect->right == pRect->left || pRect->bottom == pRect->top) { 
        if ((dwFlags & DT_CALCRECT) == 0)
            return DrawTextWithGlow(hdcMem, pszText, cch, pRect, dwFlags, crText, crGlow, nGlowRadius, nGlowIntensity, fPreMultiply, pfnDrawTextCallback, lParam);
    }

    // Do not mess with text using glow effects (if such exist in Win11)
    if (nGlowRadius > 0)
        return DrawTextWithGlow(hdcMem, pszText, cch, pRect, dwFlags, crText, crGlow, nGlowRadius, nGlowIntensity, fPreMultiply, pfnDrawTextCallback, lParam);

    SetTextColor(hdcMem, crText);
    SetBkColor(hdcMem, RGB(0, 0, 0));
    
    HRESULT hr = S_OK;
    
    if (pfnDrawTextCallback)
        hr = pfnDrawTextCallback(hdcMem, pszText, cch, pRect, dwFlags, lParam);
    else
        hr = DrawTextW(hdcMem, pszText, cch, pRect, dwFlags & ~DT_MODIFYSTRING);

    return hr;
}

INT WINAPI HookedDrawTextW(HDC hdc, LPCWSTR lpchText, INT cchText, LPRECT lprc, UINT format)
{   
    // Windows 11 context menus use Fluent icons as glyphs
    // Handled internally in the shell32 routine s_DrawGlyph()
    auto ContextMenuGlyphs = [&hdc, &lpchText]() {
        const WCHAR fluentIconGlyph_ChevronRightMed = 0xE974;
        const WCHAR fluentIconGlyph_ChevronLeftMed = 0xE973;
        const WCHAR fluentIconGlyph_AcceptMedium = 0xF78C;
        const WCHAR fluentIconGlyph_RadioBullet = 0xE915;
        
        if (*lpchText == fluentIconGlyph_ChevronRightMed || *lpchText == fluentIconGlyph_ChevronLeftMed 
            || *lpchText == fluentIconGlyph_AcceptMedium || *lpchText == fluentIconGlyph_RadioBullet)
                g_IsSysThemeDarkMode ? SetTextColor(hdc, RGB(255, 255, 255)) : SetTextColor(hdc, RGB(0, 0, 0));
    };

    // Catch and modify context menu fluent icons coloring
    if (cchText == 1)
        ContextMenuGlyphs();

    // Modify and convert hardcoded Syslink black text color into white (e.g. inside "Sharing" win32 Properties tab)
    if (!g_IsSysThemeDarkMode || (GetTextColor(hdc) & 0x00FFFFFF) != RGB(0, 0, 0))
        return DrawTextW_orig(hdc, lpchText, cchText, lprc, format);
    
    HWND hWnd = WindowFromDC(hdc);
    if (IsWindowClass(hWnd, L"SysLink"))
        SetTextColor(hdc, RGB(255, 255, 255));

    return DrawTextW_orig(hdc, lpchText, cchText, lprc, format);
}

HRESULT WINAPI HookedDrawThemeTextEx(HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId, LPCWSTR pszText,
    INT cchText, DWORD dwTextFlags, LPRECT pRect, const DTTOPTS* pOptions)
{
    if (pOptions == nullptr) {
        DTTOPTS Options = { sizeof(DTTOPTS) };
        GetThemeColor(hTheme, iPartId, iStateId, TMT_TEXTCOLOR, &Options.crText);
        Options.dwFlags |= DTT_TEXTCOLOR;
        return DrawThemeTextEx_orig(hTheme, hdc, iPartId, iStateId, pszText, cchText, dwTextFlags, (LPRECT)pRect, &Options);
    }

    if ((pOptions->dwFlags & DTT_CALCRECT))
        return DrawThemeTextEx_orig(hTheme, hdc, iPartId, iStateId, pszText, cchText, dwTextFlags, (LPRECT)pRect, pOptions);
    
    DTTOPTS Options = { sizeof(DTTOPTS) };
    Options = *pOptions;
    GetThemeColor(hTheme, iPartId, iStateId, TMT_TEXTCOLOR, &Options.crText);
    Options.dwFlags |= DTT_TEXTCOLOR;
    return DrawThemeTextEx_orig(hTheme, hdc, iPartId, iStateId, pszText, cchText, dwTextFlags, (LPRECT)pRect, &Options);

}

HRESULT WINAPI HookedDrawThemeText(HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId, LPCTSTR pszText,
    INT cchText, DWORD dwTextFlags, DWORD dwTextFlags2, LPCRECT pRect) 
{
    DTTOPTS Options = { sizeof(DTTOPTS) };
    RECT Rect = *pRect;

    GetThemeColor(hTheme, iPartId, iStateId, TMT_TEXTCOLOR, &Options.crText);
    HRESULT ret = HookedDrawThemeTextEx(hTheme, hdc, iPartId, iStateId, pszText, cchText, dwTextFlags, &Rect, &Options);

    return ret;
}

// https://github.com/ramensoftware/windhawk-mods/blob/15e5d9838349e4b927ed8ac5433e9894ff6cda28/mods/uxtheme-hook.wh.cpp#L90
typedef VOID(CALLBACK *Element_PaintBgT)(class Element*, HDC , class Value*, LPRECT, LPRECT, LPRECT, LPRECT);
Element_PaintBgT Element_PaintBg;
VOID CALLBACK Element_PaintBgHook(class Element* This, HDC hdc, class Value* value, LPRECT pRect, LPRECT pClipRect, LPRECT pExcludeRect, LPRECT pTargetRect)
{   
    Element_PaintBg(This, hdc, value, pRect, pClipRect, pExcludeRect, pTargetRect);

    //unsigned char byteValue = *(reinterpret_cast<unsigned char*>(value) + 8);
    if ((INT)(*(DWORD *)value << 26) >> 26 != 9 )
    {
        auto v44 = *((__int64 *)value + 1);
        auto v45 = (v44+20)& 7;
        // 6-> selection
        // 3-> hovered stuff
        // 4-> cpanel top bar and side bar (white image)
        // 1-> some new cp page style (cp_hub_frame)
        if (v45 == 4)
            FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        else
            return;
    }
    else
        return;
}

VOID CplDuiHook()
{
    WindhawkUtils::SYMBOL_HOOK dui70dll_hooks[] =
    {
        {
            {
                L"public: void __cdecl DirectUI::Element::PaintBackground(struct HDC__ *,class DirectUI::Value *,struct tagRECT const &,struct tagRECT const &,struct tagRECT const &,struct tagRECT const &)"
            },
            &Element_PaintBg,
            Element_PaintBgHook,
            FALSE
        },
    };

    HMODULE hDui = LoadLibraryEx(L"dui70.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    WindhawkUtils::HookSymbols(hDui, dui70dll_hooks, ARRAYSIZE(dui70dll_hooks));
}

constexpr INT SysColorElements[] = {
	COLOR_SCROLLBAR ,
    COLOR_BACKGROUND ,
    COLOR_ACTIVECAPTION ,
    COLOR_INACTIVECAPTION ,
    COLOR_MENU ,
    COLOR_WINDOW ,
    COLOR_WINDOWFRAME ,
    COLOR_MENUTEXT ,
    COLOR_WINDOWTEXT ,
    COLOR_CAPTIONTEXT ,
    COLOR_ACTIVEBORDER ,
    COLOR_INACTIVEBORDER ,
    COLOR_APPWORKSPACE ,
    COLOR_HIGHLIGHT ,
    COLOR_HIGHLIGHTTEXT ,
    COLOR_BTNFACE ,
    COLOR_BTNSHADOW ,
    COLOR_GRAYTEXT ,
    COLOR_BTNTEXT ,
    COLOR_INACTIVECAPTIONTEXT ,
    COLOR_BTNHIGHLIGHT ,
    COLOR_3DDKSHADOW ,
    COLOR_3DLIGHT ,
    COLOR_INFOTEXT ,
    COLOR_INFOBK ,
    COLOR_GRADIENTACTIVECAPTION ,
    COLOR_GRADIENTINACTIVECAPTION ,
    COLOR_MENUHILIGHT ,
    COLOR_MENUBAR,
    COLOR_HOTLIGHT
};

class ScopedTheme
{
public:
    explicit ScopedTheme(HWND hWnd, LPCWSTR pszClassList)
        : m_hTheme(OpenThemeData(hWnd, pszClassList)) {}
    ~ScopedTheme()
    {
        if (m_hTheme)
            CloseThemeData(m_hTheme);
    }
    ScopedTheme(const ScopedTheme&) = delete;
    ScopedTheme& operator=(const ScopedTheme&) = delete;
    operator HTHEME() const { return m_hTheme; }
    explicit operator bool() const { return m_hTheme != nullptr; }
private:
    HTHEME m_hTheme = nullptr;
};

VOID RevertSysColors()
{
    ScopedTheme hThemeSysMetrics(nullptr, L"sysmetrics");
    if (!hThemeSysMetrics)
        return;
    
    COLORREF aNewColors[ARRAYSIZE(SysColorElements)];

    for (UINT i = 0; i < ARRAYSIZE(SysColorElements); i++) 
        aNewColors[i] = GetThemeSysColor(hThemeSysMetrics, i); 
    SetSysColors(ARRAYSIZE(SysColorElements), SysColorElements, aNewColors); 
}

static COLORREF GetDefaultSysColor(INT nIndex)
{
    static constexpr COLORREF kUnset = 0xFFFFFFFFu;
    constexpr auto kTable = []() {
        std::array<COLORREF, COLOR_MENUBAR + 1> t{};
        t.fill(kUnset);
        t[COLOR_SCROLLBAR]               = RGB(200, 200, 200);
        t[COLOR_BACKGROUND]              = RGB(0, 0, 0);
        t[COLOR_ACTIVECAPTION]           = RGB(153, 180, 209);
        t[COLOR_INACTIVECAPTION]         = RGB(191, 205, 219);
        t[COLOR_MENU]                    = RGB(240, 240, 240);
        t[COLOR_WINDOW]                  = RGB(255, 255, 255);
        t[COLOR_WINDOWFRAME]             = RGB(100, 100, 100);
        t[COLOR_MENUTEXT]                = RGB(0, 0, 0);
        t[COLOR_WINDOWTEXT]              = RGB(0, 0, 0);
        t[COLOR_CAPTIONTEXT]             = RGB(0, 0, 0);
        t[COLOR_ACTIVEBORDER]            = RGB(180, 180, 180);
        t[COLOR_INACTIVEBORDER]          = RGB(244, 247, 252);
        t[COLOR_APPWORKSPACE]            = RGB(171, 171, 171);
        t[COLOR_HIGHLIGHT]               = RGB(0, 120, 212);
        t[COLOR_HIGHLIGHTTEXT]           = RGB(255, 255, 255);
        t[COLOR_BTNFACE]                 = RGB(240, 240, 240);
        t[COLOR_BTNSHADOW]               = RGB(160, 160, 160);
        t[COLOR_GRAYTEXT]                = RGB(109, 109, 109);
        t[COLOR_BTNTEXT]                 = RGB(0, 0, 0);
        t[COLOR_INACTIVECAPTIONTEXT]     = RGB(0, 0, 0);
        t[COLOR_BTNHIGHLIGHT]            = RGB(255, 255, 255);
        t[COLOR_3DDKSHADOW]              = RGB(105, 105, 105);
        t[COLOR_3DLIGHT]                 = RGB(227, 227, 227);
        t[COLOR_INFOTEXT]                = RGB(0, 0, 0);
        t[COLOR_INFOBK]                  = RGB(255, 255, 255);
        t[COLOR_HOTLIGHT]                = RGB(0, 102, 204);
        t[COLOR_GRADIENTACTIVECAPTION]   = RGB(185, 209, 234);
        t[COLOR_GRADIENTINACTIVECAPTION] = RGB(215, 228, 242);
        t[COLOR_MENUHILIGHT]             = RGB(0, 120, 212);
        t[COLOR_MENUBAR]                 = RGB(240, 240, 240);
        return t;
    }();
    if (nIndex >= 0 && nIndex <= COLOR_MENUBAR && kTable[nIndex] != kUnset)
        return kTable[nIndex];
    return GetSysColor_orig(nIndex);
}

static COLORREF GetCustomSysColor(INT nIndex)
{
    static constexpr COLORREF kUnset = 0xFFFFFFFFu;
    constexpr uint32_t kAccentMask =
        (1u << COLOR_ACTIVECAPTION) |
        (1u << COLOR_INACTIVECAPTION) |
        (1u << COLOR_HIGHLIGHT) |
        (1u << COLOR_HOTLIGHT) |
        (1u << COLOR_GRADIENTACTIVECAPTION) |
        (1u << COLOR_GRADIENTINACTIVECAPTION) |
        (1u << COLOR_MENUHILIGHT);

    constexpr auto kTable = []() {
        std::array<COLORREF, COLOR_MENUBAR + 1> t{};
        t.fill(kUnset);
        t[COLOR_SCROLLBAR]               = RGB(0, 0, 0);
        t[COLOR_BACKGROUND]              = RGB(0, 0, 0);
        t[COLOR_ACTIVECAPTION]           = RGB(32, 32, 32);
        t[COLOR_INACTIVECAPTION]         = RGB(0, 0, 0);
        t[COLOR_MENU]                    = RGB(0, 0, 0);
        t[COLOR_WINDOW]                  = RGB(0, 0, 0);
        t[COLOR_WINDOWFRAME]             = RGB(96, 96, 96);
        t[COLOR_MENUTEXT]                = RGB(255, 255, 255);
        t[COLOR_WINDOWTEXT]              = RGB(240, 240, 240);
        t[COLOR_CAPTIONTEXT]             = RGB(255, 255, 255);
        t[COLOR_ACTIVEBORDER]            = RGB(32, 32, 32);
        t[COLOR_INACTIVEBORDER]          = RGB(0, 0, 0);
        t[COLOR_APPWORKSPACE]            = RGB(8, 8, 8);
        t[COLOR_HIGHLIGHT]               = RGB(0, 120, 215);
        t[COLOR_HIGHLIGHTTEXT]           = RGB(255, 255, 255);
        t[COLOR_BTNFACE]                 = RGB(0, 0, 0);
        t[COLOR_BTNSHADOW]               = RGB(32, 32, 32);
        t[COLOR_GRAYTEXT]                = RGB(128, 128, 128);
        t[COLOR_BTNTEXT]                 = RGB(255, 255, 255);
        t[COLOR_INACTIVECAPTIONTEXT]     = RGB(160, 160, 160);
        t[COLOR_BTNHIGHLIGHT]            = RGB(64, 64, 64);
        t[COLOR_3DDKSHADOW]              = RGB(16, 16, 16);
        t[COLOR_3DLIGHT]                 = RGB(4, 4, 4);
        t[COLOR_INFOTEXT]                = RGB(255, 255, 255);
        t[COLOR_INFOBK]                  = RGB(0, 0, 0);
        t[COLOR_HOTLIGHT]                = RGB(0, 148, 251);
        t[COLOR_GRADIENTACTIVECAPTION]   = RGB(0, 0, 0);
        t[COLOR_GRADIENTINACTIVECAPTION] = RGB(32, 32, 32);
        t[COLOR_MENUHILIGHT]             = RGB(0, 120, 215);
        t[COLOR_MENUBAR]                 = RGB(0, 0, 0);
        return t;
    }();
    if (nIndex < 0 || nIndex > COLOR_MENUBAR || kTable[nIndex] == kUnset)
        return GetSysColor_orig(nIndex);
    if (g_settings.AccentColorize && (kAccentMask & (1u << nIndex)))
        return g_settings.AccentColor;
    return kTable[nIndex];
}

COLORREF WINAPI HookedGetSysColor(INT nIndex) 
{
    if (g_DefaultSysColors)
        return GetDefaultSysColor(nIndex);
    else
        return GetCustomSysColor(nIndex);
}

HBRUSH WINAPI HookedGetSysColorBrush(INT nIndex) 
{
    if (nIndex < 0 || nIndex > COLOR_MENUBAR)
        return GetSysColorBrush_orig(nIndex);
    
    auto& cacheArray = g_DefaultSysColors ? g_themeCachedDefaultSysColorBrushes : g_themeCachedCustomSysColorBrushes;
    
    HBRUSH cachedBrush = cacheArray[nIndex];
    
    if (cachedBrush && GetObjectType(cachedBrush) == OBJ_BRUSH)
        return cachedBrush; 

    AcquireSRWLockExclusive(&g_SysColorsLock);
    
    HBRUSH& refSysBrush = cacheArray[nIndex];
    
    if (refSysBrush && GetObjectType(refSysBrush) != OBJ_BRUSH)
        refSysBrush = NULL; 

    if (!refSysBrush) {
        COLORREF color = HookedGetSysColor(nIndex);
        refSysBrush = CreateSolidBrush(color);
    }

    HBRUSH hbr = refSysBrush;
    ReleaseSRWLockExclusive(&g_SysColorsLock);
    
    return hbr;
}

VOID ColorizeSysColors()
{   
    // Stop recalling SetSysColors if syscolor changes have been applied.
    // SetSysColors redraws all top level windows causing flickering.
    if (GetSysColor_orig(COLOR_WINDOW) == RGB(0, 0, 0))
    {
        if (g_settings.AccentColorize && GetSysColor_orig(COLOR_HIGHLIGHT) == g_settings.AccentColor)
            return;
        else if (!g_settings.AccentColorize)
            return ;
    }
    
    COLORREF aNewColors[ARRAYSIZE(SysColorElements)];
    for (UINT i = 0; i < ARRAYSIZE(SysColorElements); i++)
        aNewColors[i] = GetCustomSysColor(SysColorElements[i]);
        
    SetSysColors(ARRAYSIZE(SysColorElements), SysColorElements, aNewColors);
}

HRESULT WINAPI HookedGetColorTheme(HTHEME hTheme, INT iPartId, INT iStateId, INT iPropId, COLORREF *pColor) 
{
    HRESULT hr = GetThemeColor_orig(hTheme, iPartId, iStateId, iPropId, pColor);
    switch (GetThemeClassId(hTheme))
    {
        case ThemeClass::ItemsView:
            if (iPropId == TMT_TEXTCOLOR && ((iPartId == 4 && iStateId == 1) || iPartId == 5)) {
                *pColor = (!g_IsSysThemeDarkMode && *pColor == 0x006D6D6D) ? RGB(0, 0, 0) : *pColor;
                return S_OK;
            }
            break;

        case ThemeClass::ListView:
            if (iPropId == TMT_TEXTCOLOR && iPartId == LVP_LISTITEM) {
                *pColor = (g_IsSysThemeDarkMode && (iStateId == THEMECLS_COMMONPROPS_PART || iStateId == LISS_SELECTED)) ? RGB(255, 255, 255) : *pColor;
                *pColor = (!g_IsSysThemeDarkMode && *pColor == 0x006D6D6D) ? RGB(0, 0, 0) : *pColor;
                return S_OK;
            }
            if (iPartId == LVP_GROUPHEADER) {
                *pColor = (g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : *pColor;
                return S_OK;
            }
            break;

        case ThemeClass::PreviewPane:
            if ((iPartId == 5 || iPartId == 7 || iPartId == 6) && iPropId == TMT_FILLCOLOR) {
                *pColor = (iPartId == 6) ? RGB(192, 192, 192) : RGB(255, 255, 255);
                return S_OK;
            }
            if (iPropId == TMT_TEXTCOLOR) {
                *pColor = g_IsSysThemeDarkMode ? RGB(255, 255, 255) : *pColor;
                return S_OK;
            }
            break;

        case ThemeClass::ControlPanel:
            if (iPropId == TMT_TEXTCOLOR && iPartId == CPANEL_HELPLINK) {
                *pColor = (g_settings.AccentColorize) ? g_settings.AccentColor : RGB(96,205,255);
                return S_OK;
            }
            break;

        case ThemeClass::ControlPanelStyle:
            if (iPropId == TMT_TEXTCOLOR) {
                if ((iPartId == CPANEL_BODYTITLE || iPartId == CPANEL_GROUPTEXT || iPartId == CPANEL_MESSAGETEXT 
                    || iPartId == CPANEL_BODYTEXT || iPartId == CPANEL_TITLE || iPartId == CPANEL_CONTENTPANELABEL) && iStateId == 0)
                {
                    *pColor =  (g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : *pColor;
                    return S_OK;
                }
                if (iPartId == CPANEL_SECTIONTITLELINK && (iStateId == CPCL_NORMAL || iStateId == CPCL_HOT))
                {
                    *pColor = (g_IsSysThemeDarkMode) ? ((iStateId == CPCL_NORMAL) ? RGB(240, 255, 240) : RGB(224, 255, 224)) : *pColor;
                    return S_OK;
                }
                if (iPartId == CPANEL_CONTENTLINK || iPartId == CPANEL_HELPLINK)
                {
                    *pColor = (g_IsSysThemeDarkMode) ? ((iStateId == CPHL_NORMAL) ? RGB(96, 205, 255) : (iStateId == CPHL_HOT) ? RGB(153, 236, 255) : 
                              (iStateId == CPHL_PRESSED) ? RGB(0, 148, 251) : RGB(96, 96, 96)) : *pColor;
                    return S_OK;
                }
                if (iPartId == CPANEL_TASKLINK) 
                {
                    *pColor = (g_IsSysThemeDarkMode) ? ((iStateId == CPTL_NORMAL) ? RGB(190, 190, 190): (iStateId == CPTL_HOT) ? RGB(255, 255, 255) : 
                              (iStateId == CPTL_PRESSED) ? RGB(160, 160, 160) : (iStateId == CPTL_DISABLED) ? RGB(96, 96, 96) : RGB(255, 255, 255)) : *pColor;
                    return S_OK;
                }
                return hr;
            }
            if (iPropId == TMT_FILLCOLORHINT && (iPartId == CPANEL_CONTENTPANELINE && iStateId == 0)) {
                *pColor = RGB(64, 64, 64);
                return S_OK;
            }
            break;

        case ThemeClass::CommandModule:
            if (iPropId == TMT_TEXTCOLOR) {
                // TASKBUTTON
                if(iPartId == 3 && iStateId == 1)
                {
                    *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
                    return S_OK;
                }
                // LYBRARYPANETOPVIEW
                if (iPartId == 9)
                {
                    *pColor = (iStateId == 1) ? RGB(96, 205, 255) : (iStateId == 2) ? RGB(153, 236, 255) : (iStateId == 3) ? RGB(0, 148, 251) : RGB(96, 96, 96);
                    return S_OK;
                }
                return hr;
            }
            break;

        case ThemeClass::TaskDialogStyle:
            if (iPropId == TMT_TEXTCOLOR) {
                if (iPartId == TDLG_MAININSTRUCTIONPANE) {
                    *pColor = RGB(96, 205, 255);
                    return S_OK;
                }
                if (iPartId == TDLG_CONTENTPANE || iPartId == TDLG_VERIFICATIONTEXT) {
                    *pColor =  (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
                    return S_OK;
                }
                return hr;
            }
            break;

        case ThemeClass::Button:
            if (iPropId == TMT_TEXTCOLOR) {
                if (iPartId == BP_PUSHBUTTON && iStateId != PBS_DISABLED)
                {
                    *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
                    return S_OK;
                }
                if (iPartId != BP_PUSHBUTTON)
                {
                    *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(192, 192, 192) : *pColor;
                    return S_OK;
                }
                return hr;
            }
            break;

        case ThemeClass::Static:
            *pColor = (g_IsSysThemeDarkMode && *pColor < RGB(16, 16, 16)) ? RGB(255, 255, 255) : *pColor;
            return S_OK;

        case ThemeClass::TreeView:
            if (iPropId == TMT_TEXTCOLOR) {
                *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
                return S_OK;
            }
            break;

        case ThemeClass::Tab:
            if (iPropId == TMT_TEXTCOLOR) {
                if (iStateId == CSTB_HOT)
                    *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(224, 224, 224) : *pColor;
                else if (iStateId == CSTB_SELECTED)
                    *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
                else
                    *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(192, 192, 192) : *pColor;
                return S_OK;
            }
            break;

        case ThemeClass::Edit:
            if (iPropId == TMT_TEXTCOLOR) {
                if (iPartId == 1) {
                    *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
                    return S_OK;
                }
                if (iPartId == THEMECLS_COMMONPROPS_PART) {
                    *pColor = (g_IsSysThemeDarkMode && (*pColor & 0xff000000) == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
                    return S_OK;
                }
                return hr;
            }
            break;

        case ThemeClass::Header:
            if (iPropId == TMT_TEXTCOLOR) {
                *pColor = (g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : *pColor;
                return S_OK;
            }
            break;

        case ThemeClass::SearchEditBox:
            if (iPropId == TMT_TEXTCOLOR) {
                *pColor = (*pColor == 0x006d6d6d) ? ((g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : RGB(0, 0, 0)) : *pColor;
                return S_OK;
            }
            break;

        case ThemeClass::Combobox:
            if (iPropId == TMT_TEXTCOLOR) {
                if (iStateId != CBXS_DISABLED)
                    *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
                return S_OK;
            }
            break;

        case ThemeClass::Menu:
            if (iPropId == TMT_TEXTCOLOR) {
                if (iPartId == MENU_BARITEM && (iStateId != MBI_DISABLED && iStateId != MBI_DISABLEDPUSHED)) {
                    *pColor = g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0);
                    return S_OK;
                }
                if ((iPartId == MENU_POPUPITEM || iPartId == 27) && (iStateId != 3 && iStateId != 4)) {
                    *pColor = g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0);
                    return S_OK;
                }
                return hr;
            }
            if (iPropId == TMT_FILLCOLOR || iPropId == TMT_FILLCOLORHINT) {
                *pColor = (g_settings.FlyoutsEffects) ? RGB(0, 0, 0) : (g_settings.FillBg) ? RGB(32, 32, 32) : *pColor;
                return S_OK;
            }
            break;

        case ThemeClass::Toolbar:
            if (iPropId == TMT_TEXTCOLOR) {
                if (iPartId == THEMECLS_COMMONPROPS_PART && iStateId != TS_DISABLED) {
                    *pColor = (g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : RGB(0, 0, 0);
                    return S_OK;
                }
                if (iStateId == TS_DISABLED) {
                    *pColor = RGB(128,128,128);
                    return S_OK;
                }
                return hr;
            }
            break;

        case ThemeClass::Tooltip:
            if (iPropId == TMT_TEXTCOLOR) {
                if (iPartId == TTP_STANDARD || iPartId == TTP_BALLOON) {
                    *pColor = (g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : RGB(0, 0, 0);
                    return S_OK;
                }
                if (iPartId == TTP_BALLOONTITLE) {
                    *pColor = (g_IsSysThemeDarkMode) ? RGB(96, 205, 255) : *pColor;
                    return hr;
                }
                return hr;
            }
            break;

        case ThemeClass::DragDrop:
            if (iPropId == TMT_TEXTCOLOR) {
                *pColor = (iStateId == 1) ? ((g_settings.AccentColorize) ? g_settings.AccentColor : RGB(96, 205, 255)) : RGB(255, 255, 255);
                return S_OK;
            }
            break;

        case ThemeClass::ChartView:
            if ((iPartId == 29 || iPartId == 31 || iPartId == 32 || iPartId == 33) && iStateId == 1) {
                if (iPropId == TMT_FILLCOLOR)
                    *pColor = (g_settings.AccentColorize) ? g_settings.AccentColor : RGB(96,205,255);
                // Instead of the 1st byte of the DWORD/COLORREF variable, the last byte is used as the alpha of the fill color
                else if (iPropId == TMT_ALPHALEVEL)
                    *pColor = RGB(255, 0, 0);
                return S_OK;
            }
            if ((iPartId == 34) && iStateId == 1) {
                if (iPropId == TMT_FILLCOLOR)
                    *pColor = (g_settings.AccentColorize) ? g_settings.AccentColor : RGB(96,205,255);
                else if (iPropId == TMT_ALPHALEVEL)
                    *pColor = RGB(96, 0, 0);
                return S_OK;
            }
            return hr;

        case ThemeClass::MonthCal:
            return hr;

        case ThemeClass::AeroWizardStyle:
            if (iPropId == TMT_TEXTCOLOR) {
                *pColor = RGB(255, 255, 255);
                return S_OK;
            }
            break;

        case ThemeClass::ScrollbarStyle:
            if (iPropId == TMT_FILLCOLORHINT) {
                *pColor = RGB(96, 96, 96);
                return S_OK;
            }
            break;

        case ThemeClass::TaskManager:
        {
            static constexpr COLORREF kUnset = 0xFFFFFFFFu;
            struct TaskMgrPartColors { COLORREF fill; COLORREF text; };
            constexpr auto kTaskMgrTable = []() {
                std::array<TaskMgrPartColors, 43> t{};
                t.fill({kUnset, kUnset});
                t[2]  = t[41] = t[42] = {RGB(21, 21, 21), kUnset};
                t[3]  = t[20] = t[26] = {RGB(0, 0, 0), kUnset};
                t[4]  = {RGB(8, 4, 0), kUnset};
                t[5]  = {RGB(20, 8, 0), RGB(0, 0, 0)};
                t[6]  = {RGB(36, 12, 0), RGB(12, 0, 0)};
                t[7]  = {RGB(56, 16, 0), RGB(24, 0, 0)};
                t[8]  = {RGB(80, 20, 0), RGB(40, 0, 0)};
                t[9]  = {RGB(108, 24, 0), RGB(60, 0, 0)};
                t[10] = {RGB(140, 24, 0), RGB(84, 0, 0)};
                t[11] = {RGB(176, 32, 0), RGB(112, 0, 0)};
                t[12] = {RGB(252, 104, 42), RGB(140, 0, 0)};
                t[13] = {RGB(241, 112, 122), kUnset};
                t[14] = t[15] = t[16] = t[17] = t[18] = t[19] = t[24] = t[25] = {RGB(255, 255, 255), kUnset};
                t[21] = {RGB(97, 113, 186), kUnset};
                t[22] = {RGB(68, 79, 125), kUnset};
                t[23] = {RGB(64, 64, 64), kUnset};
                t[27] = {RGB(32, 36, 44), kUnset};
                t[28] = {RGB(32, 40, 56), kUnset};
                t[29] = {RGB(32, 44, 68), kUnset};
                t[30] = {RGB(32, 48, 80), kUnset};
                t[31] = {RGB(32, 52, 92), kUnset};
                t[32] = {RGB(32, 52, 104), kUnset};
                t[33] = {RGB(32, 60, 116), kUnset};
                t[34] = {RGB(32, 64, 128), kUnset};
                t[35] = {RGB(32, 68, 140), kUnset};
                t[36] = {RGB(32, 72, 152), kUnset};
                t[37] = {RGB(32, 76, 164), kUnset};
                t[38] = {RGB(17, 125, 187), kUnset};
                t[39] = {RGB(34, 38, 55), kUnset};
                t[40] = {RGB(35, 45, 71), kUnset};
                return t;
            }();
            if (iPartId >= 0 && static_cast<size_t>(iPartId) < kTaskMgrTable.size()) {
                const auto& entry = kTaskMgrTable[iPartId];
                if (iPropId == TMT_FILLCOLOR && entry.fill != kUnset)
                    *pColor = entry.fill;
                else if (iPropId == TMT_TEXTCOLOR && entry.text != kUnset)
                    *pColor = entry.text;
            }
            return S_OK;
        }

        default:
            break;
    }

    if (iPropId == TMT_TEXTCOLOR)
    {
        *pColor = (g_IsSysThemeDarkMode && (*pColor & 0xff000000) == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
        return S_OK;
    }
    if (iPropId == TMT_FILLCOLOR || iPropId == TMT_FILLCOLORHINT)
    {
        *pColor = RGB(0,0,0);
        return S_OK;
    }

    return hr;
}

BOOL DrawWithD2DImpl(HDC hdc, LPCRECT pRect,
                     void (*drawFn)(ID2D1DCRenderTarget*, ID2D1SolidColorBrush*, void*),
                     void* ctx)
{
    if (!g_d2dFactory || !hdc || !pRect)
        return FALSE;

    AcquireSRWLockExclusive(&g_d2dRenderLock);
    if (!g_d2dRenderTarget)
    {
        D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            0.0f, 0.0f,
            D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE,
            D2D1_FEATURE_LEVEL_DEFAULT
        );
        HRESULT hr = g_d2dFactory->CreateDCRenderTarget(&rtProps, &g_d2dRenderTarget);
        if (FAILED(hr)) {
            Wh_Log(L"Failed to create DC target [ERROR]: 0x%08X\n", hr);
            ReleaseSRWLockExclusive(&g_d2dRenderLock);
            return FALSE;
        }
        hr = g_d2dRenderTarget->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 1), &g_d2dBrush);
        if (FAILED(hr)) {
            ReleaseD2DRenderTarget();
            ReleaseSRWLockExclusive(&g_d2dRenderLock);
            return FALSE;
        }
    }

    HRESULT hr = g_d2dRenderTarget->BindDC(hdc, pRect);
    if (FAILED(hr)) {
        Wh_Log(L"Failed to Bind DC target [ERROR]: 0x%08X\n", hr);
        if (hr == D2DERR_RECREATE_TARGET)
            ReleaseD2DRenderTarget();
        ReleaseSRWLockExclusive(&g_d2dRenderLock);
        return FALSE;
    }

    g_d2dRenderTarget->BeginDraw();
    drawFn(g_d2dRenderTarget, g_d2dBrush, ctx);
    hr = g_d2dRenderTarget->EndDraw();
    if (FAILED(hr)) {
        Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr);
        if (hr == D2DERR_RECREATE_TARGET)
            ReleaseD2DRenderTarget();
        ReleaseSRWLockExclusive(&g_d2dRenderLock);
        return FALSE;
    }

    ReleaseSRWLockExclusive(&g_d2dRenderLock);
    return TRUE;
}

template <typename DrawFn>
__forceinline BOOL DrawWithD2D(HDC hdc, LPCRECT pRect, DrawFn&& drawFn)
{
    return DrawWithD2DImpl(
        hdc, pRect,
        [](ID2D1DCRenderTarget* rt, ID2D1SolidColorBrush* brush, void* p) {
            (*static_cast<DrawFn*>(p))(rt, brush);
        },
        &drawFn);
}

struct CachedBitmap
{
    HDC hdc = nullptr;
    INT w = 0;
    INT h = 0;
    explicit operator bool() const { return hdc != nullptr; }
};

class CThemeCache
{
public:
    SRWLOCK lock = SRWLOCK_INIT;
    std::array<CachedBitmap, 4> pushbutton{};
    std::array<CachedBitmap, 8> radiobutton{};
    std::array<CachedBitmap, 20> checkbutton{};
    std::array<CachedBitmap, 4> commandlinkbutton{};
    std::array<CachedBitmap, 4> commandlinkglyph{};
    std::array<CachedBitmap, 14> listview{};
    std::array<CachedBitmap, 4> scrollbar{};
    std::array<CachedBitmap, 4> tab{};
    std::array<CachedBitmap, 8> combobox{};
    std::array<CachedBitmap, 4> editbox{};
    std::array<CachedBitmap, 5> treeview{};
    std::array<CachedBitmap, 8> treeviewglyph{};
    std::array<CachedBitmap, 6> itemsview{};
    std::array<CachedBitmap, 10> progressbar{};
    std::array<CachedBitmap, 2> indeterminatebar{};
    std::array<CachedBitmap, 2> trackbar{};
    std::array<CachedBitmap, 24> trackbarthumb{};
    std::array<CachedBitmap, 2> header{};
    std::array<CachedBitmap, 1> previewseparator{};
    std::array<CachedBitmap, 4> modulebutton{};
    std::array<CachedBitmap, 4> modulelocationbutton{};
    std::array<CachedBitmap, 8> modulesplitbutton{};
    std::array<CachedBitmap, 12> navigationbutton{};
    std::array<CachedBitmap, 1> navigationdivider{};
    std::array<CachedBitmap, 5> toolbarbutton{};
    std::array<CachedBitmap, 4> addressband{};
    std::array<CachedBitmap, 4> menuitem{};
    std::array<CachedBitmap, 1> dragdrop{};
    std::array<CachedBitmap, 8> spin{};

    BOOL CachePushButton(INT, INT);
    BOOL CacheRadioButton(LPCRECT, INT, INT);
    BOOL CacheCheckButton(LPCRECT, INT, INT);
    BOOL CacheCommandlinkButton(INT, INT);
    BOOL CacheCommandlinkGlyph(INT, INT);
    BOOL CacheListItem(INT, INT, INT);
    BOOL CacheListGroupHeader(INT, INT, INT);
    BOOL CacheScrollbar(INT, INT, INT);
    BOOL CacheTab(INT, INT);
    BOOL CacheCombobox(INT, INT, INT);
    BOOL CacheEditBox(INT, INT, INT);
    BOOL CacheTreeViewButton(INT, INT, INT);
    BOOL CacheTreeViewGlyph(INT, INT, INT, BOOL);
    BOOL CacheItemsView(INT, INT, INT);
    BOOL CacheProgressBar(INT, INT, INT);
    BOOL CacheIndeterminateBar(INT, INT);
    BOOL CacheTrackBar(INT, INT);
    BOOL CacheTrackBarThumb(INT, INT, INT);
    BOOL CacheTrackBarPointedThumb(INT, INT, INT);
    BOOL CacheHeader(INT, INT);
    BOOL CachePreviewPaneSeparator();
    BOOL CacheModuleButton(INT, INT);
    BOOL CacheModuleLocationButton(INT, INT);
    BOOL CacheModuleSplitButton(INT, INT, INT);
    BOOL CacheNavigationButton(INT, INT, INT);
    BOOL CacheNavigationDivider();
    BOOL CacheToolbarButton(INT, INT);
    BOOL CacheAddressBand(INT, INT);
    BOOL CacheMenuItem(INT, INT, INT);
    BOOL CacheDragDrop();
    BOOL CacheSpinButton(INT, INT, INT);

    BOOL DrawCachedImpl(CachedBitmap* slots, size_t count, INT index,
                        BOOL (*cacheFn)(void*), void* ctx,
                        HDC hdc, LPCRECT pRect,
                        INT left, INT top, INT right, INT bottom,
                        BOOL clearBlack);

    template <size_t N, typename CacheFn>
    __forceinline BOOL DrawCached(std::array<CachedBitmap, N>& slots, INT index, CacheFn&& cacheFn,
                                  HDC hdc, LPCRECT pRect,
                                  INT left = 0, INT top = 0, INT right = 0, INT bottom = 0,
                                  BOOL clearBlack = FALSE)
    {
        return DrawCachedImpl(
            slots.data(), N, index,
            [](void* p) -> BOOL { return (*static_cast<CacheFn*>(p))(); },
            &cacheFn, hdc, pRect, left, top, right, bottom, clearBlack);
    }

    BOOL CreateDIB(CachedBitmap& slot, INT Width, INT Height)
    {
        if (slot.hdc)
            DeleteHDC(slot);

        if (!(slot.hdc = CreateCompatibleDC(NULL)))
            return FALSE;

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = Width;
        bmi.bmiHeader.biHeight = -Height;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        
        VOID* pvBits;
        HBITMAP hBitmap = CreateDIBSection(slot.hdc, &bmi, DIB_RGB_COLORS, &pvBits, nullptr, 0);
        if (!hBitmap) {
            DeleteDC(std::exchange(slot.hdc, nullptr));
            return FALSE;
        }
        
        SelectObject(slot.hdc, hBitmap);
        slot.w = Width;
        slot.h = Height;
        return TRUE;
    }

    VOID ClearCache()
    {
        AcquireSRWLockExclusive(&lock);
        for (auto& s : pushbutton) DeleteHDC(s);
        for (auto& s : radiobutton) DeleteHDC(s);
        for (auto& s : checkbutton) DeleteHDC(s);
        for (auto& s : commandlinkbutton) DeleteHDC(s);
        for (auto& s : commandlinkglyph) DeleteHDC(s);
        for (auto& s : listview) DeleteHDC(s);
        for (auto& s : scrollbar) DeleteHDC(s);
        for (auto& s : tab) DeleteHDC(s);
        for (auto& s : combobox) DeleteHDC(s);
        for (auto& s : editbox) DeleteHDC(s);
        for (auto& s : treeview) DeleteHDC(s);
        for (auto& s : treeviewglyph) DeleteHDC(s);
        for (auto& s : itemsview) DeleteHDC(s);
        for (auto& s : progressbar) DeleteHDC(s);
        for (auto& s : indeterminatebar) DeleteHDC(s);
        for (auto& s : trackbar) DeleteHDC(s);
        for (auto& s : trackbarthumb) DeleteHDC(s);
        for (auto& s : header) DeleteHDC(s);
        for (auto& s : previewseparator) DeleteHDC(s);
        for (auto& s : modulebutton) DeleteHDC(s);
        for (auto& s : modulelocationbutton) DeleteHDC(s);
        for (auto& s : modulesplitbutton) DeleteHDC(s);
        for (auto& s : navigationbutton) DeleteHDC(s);
        for (auto& s : navigationdivider) DeleteHDC(s);
        for (auto& s : toolbarbutton) DeleteHDC(s);
        for (auto& s : addressband) DeleteHDC(s);
        for (auto& s : menuitem) DeleteHDC(s);
        for (auto& s : dragdrop) DeleteHDC(s);
        for (auto& s : spin) DeleteHDC(s);
        ReleaseSRWLockExclusive(&lock);
    }

    VOID DeleteHDC(CachedBitmap& slot)
    {
        if (slot.hdc) {
            HBITMAP hBmp = (HBITMAP)GetCurrentObject(slot.hdc, OBJ_BITMAP);
            DeleteDC(std::exchange(slot.hdc, nullptr));
            DeleteObject(hBmp);
            slot.w = 0;
            slot.h = 0;
        }
    }

    ~CThemeCache()
    {
        ClearCache();
    }
};
CThemeCache g_themeCache;

VOID DrawNineGridStretch(HDC hdc, const CachedBitmap& src, LPCRECT dstRect, INT left = 0, INT top = 0, INT right = 0, INT bottom = 0)
{
    if (!hdc || !src.hdc)
        return;

    HDC srcDC = src.hdc;
    INT srcW = src.w;
    INT srcH = src.h;
    INT dstW = dstRect->right - dstRect->left;
    INT dstH = dstRect->bottom - dstRect->top;

    left   = std::min(left, dstW);
    right  = std::min(right, dstW - left);
    top    = std::min(top, dstH);
    bottom = std::min(bottom, dstH - top);

    INT centerW = dstW - left - right;
    INT centerH = dstH - top - bottom;

    INT srcCenterW = srcW - left - right;
    INT srcCenterH = srcH - top - bottom;

    BLENDFUNCTION blend = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };

    // Full stretch
    if (left + right >= srcW || top + bottom >= srcH)
    {
        AlphaBlend(hdc, dstRect->left, dstRect->top, dstW, dstH,
                srcDC, 0, 0, srcW, srcH, blend);
        return;
    }
    // Short-circuit if the entire region is fully covered by the top-left corner
    if (dstW <= left && dstH <= top)
    {
        AlphaBlend(hdc, dstRect->left, dstRect->top, dstW, dstH,
                   srcDC, 0, 0, dstW, dstH, blend);
        return;
    }
    // Center
    if (centerW > 0 && centerH > 0 && srcCenterW > 0 && srcCenterH > 0)
    {
        AlphaBlend(hdc, dstRect->left + left, dstRect->top + top, centerW, centerH,
                   srcDC, left, top, srcCenterW, srcCenterH, blend);
    }
    // Top-left
    if (left > 0 && top > 0)
    {
        AlphaBlend(hdc, dstRect->left, dstRect->top, left, top,
                   srcDC, 0, 0, left, top, blend);
    }
    // Top
    if (centerW > 0 && top > 0 && srcCenterW > 0)
    {
        AlphaBlend(hdc, dstRect->left + left, dstRect->top, centerW, top,
                   srcDC, left, 0, srcCenterW, top, blend);
    }
    // Top-right
    if (right > 0 && top > 0)
    {
        AlphaBlend(hdc, dstRect->right - right, dstRect->top, right, top,
                   srcDC, srcW - right, 0, right, top, blend);
    }
    // Left
    if (left > 0 && centerH > 0 && srcCenterH > 0)
    {
        AlphaBlend(hdc, dstRect->left, dstRect->top + top, left, centerH,
                   srcDC, 0, top, left, srcCenterH, blend);
    }
    // Right
    if (right > 0 && centerH > 0 && srcCenterH > 0)
    {
        AlphaBlend(hdc, dstRect->right - right, dstRect->top + top, right, centerH,
                   srcDC, srcW - right, top, right, srcCenterH, blend);
    }
    // Bottom-left
    if (left > 0 && bottom > 0)
    {
        AlphaBlend(hdc, dstRect->left, dstRect->bottom - bottom, left, bottom,
                   srcDC, 0, srcH - bottom, left, bottom, blend);
    }
    // Bottom
    if (centerW > 0 && bottom > 0 && srcCenterW > 0)
    {
        AlphaBlend(hdc, dstRect->left + left, dstRect->bottom - bottom, centerW, bottom,
                   srcDC, left, srcH - bottom, srcCenterW, bottom, blend);
    }
    // Bottom-right
    if (right > 0 && bottom > 0)
    {
        AlphaBlend(hdc, dstRect->right - right, dstRect->bottom - bottom, right, bottom,
                   srcDC, srcW - right, srcH - bottom, right, bottom, blend);
    }
}

BOOL CThemeCache::DrawCachedImpl(CachedBitmap* slots, size_t count, INT index,
                                 BOOL (*cacheFn)(void*), void* ctx,
                                 HDC hdc, LPCRECT pRect,
                                 INT left, INT top, INT right, INT bottom,
                                 BOOL clearBlack)
{
    if (index < 0 || static_cast<size_t>(index) >= count)
        return FALSE;

    AcquireSRWLockShared(&lock);
    if (slots[index])
    {
        if (clearBlack)
            FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        DrawNineGridStretch(hdc, slots[index], pRect, left, top, right, bottom);
        ReleaseSRWLockShared(&lock);
        return TRUE;
    }
    ReleaseSRWLockShared(&lock);

    AcquireSRWLockExclusive(&lock);
    BOOL ok = slots[index].hdc != nullptr || cacheFn(ctx);
    if (ok)
    {
        if (clearBlack)
            FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        DrawNineGridStretch(hdc, slots[index], pRect, left, top, right, bottom);
    }
    ReleaseSRWLockExclusive(&lock);
    return ok;
}

BOOL PaintScroll(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if ((iPartId == SBP_UPPERTRACKVERT || iPartId == SBP_LOWERTRACKVERT
    || iPartId == SBP_UPPERTRACKHORZ || iPartId == SBP_LOWERTRACKHORZ))
        return TRUE;
    if ((!g_d2dFactory ||(iPartId != SBP_THUMBBTNVERT && iPartId != SBP_THUMBBTNHORZ)))
        return FALSE;
    
    INT index = (iStateId == SCRBS_NORMAL) ? 0 : 1;
    if (iPartId == SBP_THUMBBTNHORZ) index += 2;

    return g_themeCache.DrawCached(
        g_themeCache.scrollbar, index,
        [&]() { return g_themeCache.CacheScrollbar(iPartId, iStateId, index); },
        hdc, pRect, 8, 5, 8, 5, TRUE);
}

BOOL CThemeCache::CacheScrollbar(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 17 * scale, height = 11 * scale;
    if (iPartId == SBP_THUMBBTNHORZ)
        width = 20 * scale, height = 17 * scale;
    FLOAT cornerRadius = 4.f * scale;

    if (!CreateDIB(scrollbar[stateIndex], width, height))
        return FALSE;

    D2D1_RECT_F Rect;
    if (iPartId == SBP_THUMBBTNVERT && iStateId == SCRBS_NORMAL)
        Rect = D2D1::RectF(width*0.35, 0, width-width*0.35, height);
    else if (iPartId == SBP_THUMBBTNHORZ && iStateId == SCRBS_NORMAL)
        Rect = D2D1::RectF(0, height*0.35, width, height-height*0.35);
    else if (iPartId == SBP_THUMBBTNVERT)
        Rect = D2D1::RectF(width*0.25, 0, width-width*0.25, height);
    else if (iPartId == SBP_THUMBBTNHORZ)
        Rect = D2D1::RectF(0, height*0.25, width, height-height*0.25);

    D2D1_COLOR_F Color = (iStateId == SCRBS_NORMAL) ? MyD2D1Color(128, 160, 160, 160) : MyD2D1Color(160, 224, 224, 224);
    D2D1_ROUNDED_RECT rr = {Rect, cornerRadius, cornerRadius};
    RECT rc = { 0, 0, width, height};

    if (!DrawWithD2D(scrollbar[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(Color);
        pRenderTarget->FillRoundedRectangle(&rr, brush);
    })) {
        DeleteHDC(scrollbar[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintScrollBarArrows(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId != SBP_ARROWBTN || !g_d2dFactory)
        return FALSE;

    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT width = static_cast<FLOAT>RECTWIDTH(pRect);
    FLOAT height = static_cast<FLOAT>RECTHEIGHT(pRect);

    FLOAT triangleBaseWidth = 7.0f * scale;
    FLOAT triangleHeight = 4.5f * scale;
    FLOAT centerX = width / 2.0f;
    FLOAT centerY = height / 2.0f;

    D2D1_COLOR_F arrowColor = {};
    if (iStateId == 2 || iStateId == 6 || iStateId == 10 || iStateId == 14) {
        triangleBaseWidth = 8.0f * scale;
        triangleHeight = 5.5f * scale;
        arrowColor = MyD2D1Color(192, 224, 224, 224);
    }
    else if (iStateId == 4 || iStateId == 8 || iStateId == 12 || iStateId == 16)
        arrowColor = MyD2D1Color(192, 64, 64, 64);
    else 
        arrowColor = MyD2D1Color(128, 160, 160, 160);

    D2D1_POINT_2F points[6] = {};
    if ((iStateId > ABS_UPNORMAL && iStateId <= ABS_UPDISABLED) || iStateId == ABS_UPHOVER)
    {
        points[0] = D2D1::Point2F(centerX-1 - triangleBaseWidth / 2.0f, centerY + triangleHeight / 2.0f);
        points[1] = D2D1::Point2F(centerX-1 - triangleBaseWidth / 2.0f, centerY+2 + triangleHeight / 2.0f);
        points[2] = D2D1::Point2F(centerX + triangleBaseWidth / 2.0f, centerY+2 + triangleHeight / 2.0f);
        points[3] = D2D1::Point2F(centerX + triangleBaseWidth / 2.0f, centerY + triangleHeight / 2.0f);
        points[4] = D2D1::Point2F(centerX, centerY - triangleHeight / 2.0f);
        points[5] = D2D1::Point2F(centerX-1, centerY - triangleHeight / 2.0f);
    }
    else if ((iStateId > ABS_DOWNNORMAL && iStateId <= ABS_DOWNDISABLED) || iStateId == ABS_DOWNHOVER)
    {
        points[0] = D2D1::Point2F(centerX-1 - triangleBaseWidth / 2.0f, centerY - triangleHeight / 2.0f);
        points[1] = D2D1::Point2F(centerX-1 - triangleBaseWidth / 2.0f, centerY-2 - triangleHeight / 2.0f);
        points[2] = D2D1::Point2F(centerX + triangleBaseWidth / 2.0f, centerY-2 - triangleHeight / 2.0f);
        points[3] = D2D1::Point2F(centerX + triangleBaseWidth / 2.0f, centerY - triangleHeight / 2.0f);
        points[4] = D2D1::Point2F(centerX, centerY + triangleHeight / 2.0f);
        points[5] = D2D1::Point2F(centerX-1, centerY + triangleHeight / 2.0f);
    }
    else if ((iStateId > ABS_LEFTNORMAL && iStateId <= ABS_LEFTDISABLED) || iStateId == ABS_LEFTHOVER)
    {
        points[0] = D2D1::Point2F(centerX + triangleHeight / 2.0f, centerY - 1 - triangleBaseWidth / 2.0f);
        points[1] = D2D1::Point2F(centerX+2 + triangleHeight / 2.0f, centerY - 1 - triangleBaseWidth / 2.0f);
        points[2] = D2D1::Point2F(centerX+2 + triangleHeight / 2.0f, centerY + triangleBaseWidth / 2.0f);
        points[3] = D2D1::Point2F(centerX + triangleHeight / 2.0f, centerY + triangleBaseWidth / 2.0f);
        points[4] = D2D1::Point2F(centerX - triangleHeight / 2.0f, centerY);
        points[5] = D2D1::Point2F(centerX - triangleHeight / 2.0f, centerY-1);
    }
    else if ((iStateId > ABS_RIGHTNORMAL && iStateId <= ABS_RIGHTDISABLED) || iStateId == ABS_RIGHTHOVER)
    {
        points[0] = D2D1::Point2F(centerX - triangleHeight / 2.0f, centerY-1 - triangleBaseWidth / 2.0f);
        points[1] = D2D1::Point2F(centerX-2 - triangleHeight / 2.0f, centerY-1 - triangleBaseWidth / 2.0f);
        points[2] = D2D1::Point2F(centerX-2 - triangleHeight / 2.0f, centerY + triangleBaseWidth / 2.0f);
        points[3] = D2D1::Point2F(centerX - triangleHeight / 2.0f, centerY + triangleBaseWidth / 2.0f);
        points[4] = D2D1::Point2F(centerX + triangleHeight / 2.0f, centerY);
        points[5] = D2D1::Point2F(centerX + triangleHeight / 2.0f, centerY-1);
    }

    FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));

    return DrawWithD2D(hdc, pRect, [&](ID2D1DCRenderTarget* dcRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(arrowColor);
        ComPtr<ID2D1PathGeometry> triangleGeo = nullptr;
        if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(&triangleGeo)))
        {
            ComPtr<ID2D1GeometrySink> sink = nullptr;
            if (SUCCEEDED(triangleGeo->Open(&sink)))
            {
                sink->BeginFigure(points[0], D2D1_FIGURE_BEGIN_FILLED);
                sink->AddLine(points[1]);
                sink->AddLine(points[2]);
                sink->AddLine(points[3]);
                sink->AddLine(points[4]);
                sink->AddLine(points[5]);
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();

                dcRenderTarget->FillGeometry(triangleGeo.Get(), brush);
            }
        }
    });
}

BOOL PaintPushButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect, LPCRECT pClipRect)
{
    if (iPartId != BP_PUSHBUTTON || !g_d2dFactory)
        return FALSE;
    
    RECT clipRect{ *pRect };
    if (pClipRect)
        IntersectRect(&clipRect, &clipRect, pClipRect);

    INT index = (iStateId == PBS_HOT) ? 1 : (iStateId == PBS_PRESSED) ? 2
    : (iStateId == PBS_DISABLED) ? 3 : 0;

    return g_themeCache.DrawCached(
        g_themeCache.pushbutton, index,
        [&]() { return g_themeCache.CachePushButton(iStateId, index); },
        hdc, &clipRect, 9, 9, 8, 8);
}

BOOL CThemeCache::CachePushButton(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 18, height = 18;
    FLOAT cornerRadius = 3.f * scale;

    if (!CreateDIB(pushbutton[stateIndex], width, height))
        return FALSE;

    D2D1_ROUNDED_RECT rr = {
        D2D1::RectF(0.5f, 0.5f, (FLOAT)width - 0.5f, (FLOAT)height - 0.5f),
        cornerRadius, cornerRadius
    };

    D2D1_COLOR_F fillColor =
        (iStateId == PBS_HOT)      ? MyD2D1Color(128, 96, 96, 96) :
        (iStateId == PBS_PRESSED)  ? MyD2D1Color(180, 60, 60, 60)  :
        (iStateId == PBS_DISABLED) ? MyD2D1Color(64, 64, 64, 64)  :
                                     MyD2D1Color(96, 80, 80, 80);

    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(pushbutton[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(fillColor);
        pRenderTarget->FillRoundedRectangle(&rr, brush);
        brush->SetColor(MyD2D1Color(96, 112, 112, 112));
        pRenderTarget->DrawRoundedRectangle(&rr, brush, scale);
    })) {
        DeleteHDC(pushbutton[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintRadioButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId != BP_RADIOBUTTON || !g_d2dFactory)
        return FALSE;
    
    INT index = iStateId - 1;

    return g_themeCache.DrawCached(
        g_themeCache.radiobutton, index,
        [&]() { return g_themeCache.CacheRadioButton(pRect, iStateId, index); },
        hdc, pRect);
}

BOOL CThemeCache::CacheRadioButton(LPCRECT pRect,  INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT width = RECTWIDTH(pRect), height = RECTHEIGHT(pRect);
    if (!CreateDIB(radiobutton[stateIndex], width, height))
        return FALSE;

    FLOAT diameter = width - 1.f;
    FLOAT x = 0.5f, y = 0.5f;

    D2D1_ELLIPSE outerEllipse = D2D1::Ellipse(
        D2D1::Point2F(x + diameter / 2.f, y + diameter / 2.f),
        diameter / 2.f, diameter / 2.f
    );

    D2D1_COLOR_F borderColor = {}, radioColor = {};
    D2D1_COLOR_F innerColor = MyD2D1Color(0, 0, 0);
    FLOAT innerRatio = 0.0f;

    switch (iStateId)
    {
        case CBS_UNCHECKEDNORMAL:
            borderColor = MyD2D1Color(96, 128, 128, 128);
            radioColor = MyD2D1Color(64, 64, 64, 64);
            break;
        case RBS_UNCHECKEDHOT:
            borderColor = MyD2D1Color(144, 144, 144);
            radioColor = MyD2D1Color(48, 144, 144, 144);
            break;
        case RBS_UNCHECKEDPRESSED:
            radioColor = MyD2D1Color(64, 64, 64);
            innerRatio = 0.3f;
            break;
        case RBS_UNCHECKEDDISABLED:
            borderColor = MyD2D1Color(64, 128, 128, 128);
            break;
        case RBS_CHECKEDNORMAL:
            borderColor = radioColor = IsAccentColorPossibleD2D(105, 205, 255, SystemAccentColorLight2);
            innerRatio = 0.4f;
            break;
        case RBS_CHECKEDHOT:
            borderColor = radioColor = IsAccentColorPossibleD2D(225, 105, 205, 255, SystemAccentColorLight3);
            innerRatio = 0.6f;
            break;
        case RBS_CHECKEDPRESSED:
            borderColor = radioColor = IsAccentColorPossibleD2D(192, 105, 205, 255, SystemAccentColorLight1);
            innerRatio = 0.33f;
            break;
        case RBS_CHECKEDDISABLED:
            borderColor = radioColor = MyD2D1Color(96, 96, 96);
            innerRatio = 0.3f;
            break;
    }

    RECT rc = { 0, 0, (INT)width, (INT)height};
    if (!DrawWithD2D(radiobutton[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(radioColor);
        pRenderTarget->FillEllipse(outerEllipse, brush);
        brush->SetColor(borderColor);
        pRenderTarget->DrawEllipse(outerEllipse, brush, scale);

        if (innerRatio > 0.f)
        {
            FLOAT innerDiameter = diameter * innerRatio;
            D2D1_ELLIPSE innerEllipse = D2D1::Ellipse(
                D2D1::Point2F(x + diameter / 2.f, y + diameter / 2.f),
                innerDiameter / 2.f, innerDiameter / 2.f
            );

            brush->SetColor(innerColor);
            pRenderTarget->FillEllipse(innerEllipse, brush);
        }
    })) {
        DeleteHDC(radiobutton[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintCheckBox(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId != BP_CHECKBOX || !g_d2dFactory)
        return FALSE;
    
    INT index = iStateId - 1;

    return g_themeCache.DrawCached(
        g_themeCache.checkbutton, index,
        [&]() { return g_themeCache.CacheCheckButton(pRect, iStateId, index); },
        hdc, pRect);
}

BOOL CThemeCache::CacheCheckButton(LPCRECT pRect, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT width = RECTWIDTH(pRect), height = RECTHEIGHT(pRect);
    FLOAT cornerRadius = 3.f * scale;

    if (!CreateDIB(checkbutton[stateIndex], width, height))
        return FALSE;

    D2D1_ROUNDED_RECT roundedRect = {
        D2D1::RectF(0, 0, width, height),
        cornerRadius, cornerRadius
    };

    D2D1_COLOR_F fillColor = {}, borderColor = {};
    switch (iStateId) 
    {
        case CBS_UNCHECKEDNORMAL:
            borderColor = MyD2D1Color(96, 128, 128, 128);
            fillColor = MyD2D1Color(64, 96, 96, 96);
            break;
        case CBS_UNCHECKEDHOT:
            borderColor = MyD2D1Color(144, 144, 144);
            fillColor = MyD2D1Color(48, 144, 144, 144);
            break;
        case CBS_UNCHECKEDPRESSED:
            borderColor = MyD2D1Color(96, 144, 144, 144);
            fillColor = MyD2D1Color(48, 144, 144, 144);
            break;
        case CBS_UNCHECKEDDISABLED:
            borderColor = MyD2D1Color(64, 144, 144, 144);
            fillColor = MyD2D1Color(64, 128, 128, 128);
            break;
        case CBS_CHECKEDNORMAL: case CBS_MIXEDNORMAL:
        case CBS_IMPLICITNORMAL: case CBS_EXCLUDEDNORMAL:
            fillColor = IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2);
            break;
        case CBS_CHECKEDHOT: case CBS_MIXEDHOT:
        case CBS_IMPLICITHOT: case CBS_EXCLUDEDHOT:
            fillColor = IsAccentColorPossibleD2D(224, 102, 206, 255, SystemAccentColorLight3);
            break;
        case CBS_CHECKEDPRESSED: case CBS_MIXEDPRESSED:
        case CBS_IMPLICITPRESSED: case CBS_EXCLUDEDPRESSED:
            fillColor = IsAccentColorPossibleD2D(192, 102, 206, 255, SystemAccentColorLight1);
            break;
        case CBS_CHECKEDDISABLED: case CBS_MIXEDDISABLED:
        case CBS_IMPLICITDISABLED: case CBS_EXCLUDEDDISABLED:
            fillColor = MyD2D1Color(96, 96, 96);
    }

    RECT rc = { 0, 0, (INT)width, (INT)height};
    if (!DrawWithD2D(checkbutton[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(fillColor);
        pRenderTarget->FillRoundedRectangle(&roundedRect, brush);

        if (iStateId >= CBS_UNCHECKEDNORMAL && iStateId <= CBS_UNCHECKEDDISABLED)
        {
            brush->SetColor(borderColor);
            pRenderTarget->DrawRoundedRectangle
            (D2D1_ROUNDED_RECT(D2D1::RectF(.5f, .5f, width - .5f, height - .5f), cornerRadius, cornerRadius), brush, scale);
        }
        if (iStateId > CBS_UNCHECKEDDISABLED)
        {       
            brush->SetColor(MyD2D1Color(0, 0, 0));
            if ((iStateId >= CBS_CHECKEDNORMAL && iStateId <= CBS_CHECKEDDISABLED) ||
                (iStateId >= CBS_IMPLICITNORMAL && iStateId <= CBS_IMPLICITDISABLED)) // Checkmark
            {
                FLOAT centerX = width/2.f - 2*scale;
                FLOAT centerY = height/2.f + 2.5*scale;
                FLOAT rightLen = width *.65f ;
                FLOAT leftLen  = width *.3f;

                DOUBLE dxyR = rightLen * 0.7071067;

                DOUBLE dxL = leftLen * 0.5;
                DOUBLE dyL = leftLen * 0.8660254;

                D2D1_POINT_2F ptTip   = D2D1::Point2F(centerX, centerY);
                D2D1_POINT_2F ptLeft  = D2D1::Point2F(ptTip.x - dxL, ptTip.y - dyL);
                D2D1_POINT_2F ptRight = D2D1::Point2F(ptTip.x + dxyR, ptTip.y - dxyR);

                pRenderTarget->DrawLine(ptLeft, ptTip, brush, scale * 1.2f);
                pRenderTarget->DrawLine(ptTip, ptRight, brush, scale * 1.2f);
            }
            if (iStateId >= CBS_EXCLUDEDNORMAL && iStateId <= CBS_EXCLUDEDDISABLED) // X
            {
                pRenderTarget->DrawLine((D2D1::Point2F(width *.3f, height/3.f)), (D2D1::Point2F(width *.7f, height/1.5f)), brush);
                pRenderTarget->DrawLine((D2D1::Point2F(width *.3f, height/1.5f)), (D2D1::Point2F(width *.7f, height/3.f)), brush); 
            }
            if (iStateId >= CBS_MIXEDNORMAL && iStateId <= CBS_MIXEDDISABLED) // Minus
                pRenderTarget->DrawLine((D2D1::Point2F(width *.3f, height/2.f)), (D2D1::Point2F(width *.7f, height/2.f)), brush);        
        }
    })) {
        DeleteHDC(checkbutton[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintGroupBox(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect, LPCRECT pClippedRect)
{
    if (!g_d2dFactory)
        return FALSE;

    const FLOAT radius = 4.0f;
    const FLOAT x = 0.5f;
    const FLOAT y = 0.5f;
    const FLOAT width = static_cast<FLOAT>RECTWIDTH(pRect) - 0.5f;
    const FLOAT h = static_cast<FLOAT>RECTHEIGHT(pRect) - 0.5f;

    return DrawWithD2D(hdc, pRect, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(MyD2D1Color(96, 96, 96));

        ComPtr<ID2D1PathGeometry> geometry;
        ComPtr<ID2D1GeometrySink> sink;
        g_d2dFactory->CreatePathGeometry(&geometry);
        geometry->Open(&sink);
        
        if (!pClippedRect) // Top line if label does clip it
        {
            sink->BeginFigure(D2D1::Point2F(radius, y), D2D1_FIGURE_BEGIN_HOLLOW);
            sink->AddLine(D2D1::Point2F(width - radius, y));
        }
        else
            sink->BeginFigure(D2D1::Point2F(width - radius, y), D2D1_FIGURE_BEGIN_HOLLOW);

        sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(width, radius), D2D1::SizeF(radius, radius), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        sink->AddLine(D2D1::Point2F(width, h - radius));
        sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(width - radius, h), D2D1::SizeF(radius, radius), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        sink->AddLine(D2D1::Point2F(radius, h));
        sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(x, h - radius), D2D1::SizeF(radius, radius), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        sink->AddLine(D2D1::Point2F(x, radius));
        sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(radius + 1.f, y), D2D1::SizeF(radius, radius), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        if (pClippedRect && (FLOAT)(pClippedRect->top) == (FLOAT)pRect->top) 
        {
            // Clipped rect sides
            const FLOAT cx = static_cast<FLOAT>(pClippedRect->left) + radius - .5f;
            const FLOAT cx2 = static_cast<FLOAT>(pClippedRect->right) - radius;
            // Top line right side of the label
            pRenderTarget->DrawLine(
                D2D1::Point2F(cx, .5f),
                D2D1::Point2F(cx2, .5f),
                brush
            );
        }
        sink->Close();
        pRenderTarget->DrawGeometry(geometry.Get(), brush);
    });
}

BOOL PaintCommandLink(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId != BP_COMMANDLINK || !g_d2dFactory)
        return FALSE;
    
    INT index = (iStateId == CMDLS_NORMAL || iStateId == CMDLS_DISABLED) ? 0 : (iStateId == CMDLS_HOT) ? 1
    : (iStateId == CMDLS_PRESSED) ? 2 : 3;

    return g_themeCache.DrawCached(
        g_themeCache.commandlinkbutton, index,
        [&]() { return g_themeCache.CacheCommandlinkButton(iStateId, index); },
        hdc, pRect, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheCommandlinkButton(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 18, height = 18;
    FLOAT cornerRadius = 4.f * scale;

    if (!CreateDIB(commandlinkbutton[stateIndex], width, height))
        return FALSE;

    D2D1_ROUNDED_RECT roundedRect = { D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius};
    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(commandlinkbutton[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        switch (iStateId)
        {
            case CMDLS_NORMAL:
            case CMDLS_DISABLED:
                brush->SetColor(MyD2D1Color(0, 0, 0, 0));
                pRenderTarget->FillRoundedRectangle(&roundedRect, brush);
                break;
            case CMDLS_HOT:
                brush->SetColor(MyD2D1Color(96, 144, 144, 144));
                pRenderTarget->FillRoundedRectangle(&roundedRect, brush);
                break;
            case CMDLS_PRESSED:
                brush->SetColor(MyD2D1Color(64, 144, 144, 144));
                pRenderTarget->FillRoundedRectangle(&roundedRect, brush);
                break;
            case CMDLS_DEFAULTED:
            case CMDLS_DEFAULTED_ANIMATING:
                roundedRect = {D2D1::RectF(1.f * scale, 1.f * scale, width - 1.f * scale, height - 1.f * scale), cornerRadius - 1.f, cornerRadius - 1.f};
                brush->SetColor(MyD2D1Color(255, 255, 255));
                pRenderTarget->DrawRoundedRectangle(&roundedRect, brush, 2.f * scale);
                break;
        }
    })) {
        DeleteHDC(commandlinkbutton[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintCommandLinkGlyph(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId != BP_COMMANDLINKGLYPH || !g_d2dFactory)
        return FALSE;
    
    INT index = (iStateId == CMDLGS_HOT) ? 1 : (iStateId == CMDLGS_PRESSED) ? 2
    : (iStateId == CMDLGS_DISABLED) ? 3 : 0;

    return g_themeCache.DrawCached(
        g_themeCache.commandlinkglyph, index,
        [&]() { return g_themeCache.CacheCommandlinkGlyph(iStateId, index); },
        hdc, pRect);
}

BOOL CThemeCache::CacheCommandlinkGlyph(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT x = 0;
    INT width = 20 * scale, height = 20 * scale;
    if (!CreateDIB(commandlinkglyph[stateIndex], width, height))
        return FALSE;

    FLOAT tailScale = 1.f;
    D2D1_COLOR_F arrowColor = MyD2D1Color(192, 192, 192);
    if (iStateId == CMDLGS_HOT || iStateId == CMDLGS_PRESSED) {
        arrowColor = MyD2D1Color(255, 255, 255);
        if (iStateId == CMDLGS_PRESSED)
            tailScale = 0.8f;
    }
    else if (iStateId == CMDLGS_DISABLED)
        arrowColor = MyD2D1Color(160, 160, 160);

    FLOAT centerY = height / 2.f;
    FLOAT tailLength = width * tailScale;
    FLOAT tailStartX = x;
    FLOAT tailEndX = tailStartX + tailLength;

    FLOAT headSpan = tailLength * 0.4f;
    FLOAT headOffset = headSpan * 0.7071f; // 45 degrees

    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(commandlinkglyph[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(arrowColor);
        pRenderTarget->DrawLine(
            D2D1::Point2F(x, centerY),
            D2D1::Point2F(tailLength, centerY),
            brush, 1.f
        );
        pRenderTarget->DrawLine(
            D2D1::Point2F(tailEndX - headOffset, centerY - headOffset),
            D2D1::Point2F(tailEndX, centerY),
            brush, 1.f
        );
        pRenderTarget->DrawLine(
            D2D1::Point2F(tailEndX - headOffset, centerY + headOffset),
            D2D1::Point2F(tailEndX, centerY),
            brush
        );
    })) {
        DeleteHDC(commandlinkglyph[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL SanitizeAddressCombobox(HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId)
{
    if (iPartId != CP_BORDER && iPartId != CP_TRANSPARENTBACKGROUND)
        return FALSE;

    ScopedTheme hThemeAddressCB(WindowFromDC(hdc), L"AddressComposited::ComboBox");
    return hThemeAddressCB != nullptr;
}

BOOL PaintCombobox(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != CP_READONLY && iPartId != CP_BORDER))
        return FALSE;
    
    INT index = (iPartId == CP_READONLY) ? iStateId - 1 : iStateId + 3;
    
    return g_themeCache.DrawCached(
        g_themeCache.combobox, index,
        [&]() { return g_themeCache.CacheCombobox(iPartId, iStateId, index); },
        hdc, pRect, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheCombobox(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 3.f * scale;
    INT width = 18, height = 18;

    if (!CreateDIB(combobox[stateIndex], width, height))
        return FALSE;

    D2D1_ROUNDED_RECT roundedRect = {D2D1::RectF(0.5, 0.5, width - .5f, height - .5f), cornerRadius, cornerRadius};
    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(combobox[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iPartId == CP_READONLY)
        {
            D2D1_COLOR_F fillColor = (iStateId == PBS_HOT)      ? MyD2D1Color(128, 96, 96, 96) : 
                                     (iStateId == PBS_PRESSED)  ? MyD2D1Color(180, 60, 60, 60) :
                                     (iStateId == PBS_DISABLED) ? MyD2D1Color(64, 64, 64, 64) :
                                                                  MyD2D1Color(96, 80, 80, 80);
            brush->SetColor(fillColor);
            pRenderTarget->FillRoundedRectangle(&roundedRect, brush);

            brush->SetColor(MyD2D1Color(96, 112, 112, 112));
            pRenderTarget->DrawRoundedRectangle(&roundedRect, brush, scale);
        }
        else if (iPartId == CP_BORDER)
        {
            D2D1_COLOR_F borderColor = (iStateId == CBXS_HOT) ? MyD2D1Color(128, 160, 160, 160) : MyD2D1Color(96, 128, 128, 128);
            brush->SetColor(borderColor);
            pRenderTarget->DrawRoundedRectangle(&roundedRect, brush, scale);

            if (iStateId == CBXS_PRESSED) 
            {
                brush->SetColor(IsAccentColorPossibleD2D(105, 205, 255, SystemAccentColorLight2));
                pRenderTarget->DrawLine(
                    D2D1::Point2F(cornerRadius/2 - 1.f * scale, height - 1.5f),
                    D2D1::Point2F(width - cornerRadius/2 + 1.f *scale, height - 1.5f),
                    brush
                );
                pRenderTarget->DrawLine(
                    D2D1::Point2F(2.f * scale, height - .5f),
                    D2D1::Point2F(width - 2.f * scale, height - .5f),
                    brush
                );
            }
            else if (iStateId == CBXS_DISABLED)
            {
                brush->SetColor(MyD2D1Color(96, 80, 80, 80));
                pRenderTarget->FillRoundedRectangle(&roundedRect, brush);
            }
        }
    })) {
        DeleteHDC(combobox[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL IsAddressInnerBackground(HTHEME hTheme, HDC hdc, INT iPartId)
{
    if (iPartId != EP_BACKGROUNDWITHBORDER)
        return FALSE;

    ScopedTheme hThemeAddress(WindowFromDC(hdc), L"AddressComposited::Edit");
    return hThemeAddress != nullptr;
}

BOOL PaintEditBox(HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != EP_EDITBORDER_NOSCROLL && iPartId != EP_EDITBORDER_HSCROLL
    && iPartId != EP_EDITBORDER_VSCROLL && iPartId != EP_EDITBORDER_HVSCROLL && iPartId != EP_BACKGROUND
    && (!IsAddressInnerBackground(hTheme, hdc, iPartId))
    ))
        return FALSE;

    // Remove editbox white background flashing
    if (iPartId ==  EP_BACKGROUND) {
        FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return TRUE;
    }
    INT index = (iPartId == EP_BACKGROUNDWITHBORDER) ? 3 : (iStateId == 1) ? 0 : iStateId - 2;

    // hide the borders of the inner black background of EP_BACKGROUNDWITHBORDER theme class by expanding the black drawing.
    RECT rc = (iPartId == EP_BACKGROUNDWITHBORDER) ? RECT{pRect->left-1, pRect->top-1, pRect->right+3,pRect->bottom+1} : *pRect;
    return g_themeCache.DrawCached(
        g_themeCache.editbox, index,
        [&]() { return g_themeCache.CacheEditBox(iPartId, iStateId, index); },
        hdc, &rc, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheEditBox(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 3.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;
    if(!CreateDIB(editbox[stateIndex], width, height))
        return FALSE;

    D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x + .5f, y + .5f, width - .5f, height - .5f), cornerRadius, cornerRadius);
    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(editbox[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iPartId == EP_BACKGROUNDWITHBORDER)
        {
            brush->SetColor(g_IsSysThemeDarkMode ? MyD2D1Color(0, 0, 0) : MyD2D1Color(255, 255, 255));
            D2D1_RECT_F fillRc(0, 0, (FLOAT)width, (FLOAT)height);
            pRenderTarget->FillRectangle(&fillRc, brush);
        }
        if (iStateId == ETS_NORMAL || iStateId == ETS_HOT)
        {
            D2D1_COLOR_F borderColor = (iStateId == ETS_HOT) ? MyD2D1Color(128, 160, 160, 160) : MyD2D1Color(96, 112, 112, 112);
            brush->SetColor(borderColor);
            pRenderTarget->DrawRoundedRectangle(rect, brush, scale);
        }
        else if (iStateId == ETS_SELECTED)
        {
            FLOAT X = .5f;
            FLOAT Width = static_cast<FLOAT>(width) - .5f, Height = static_cast<FLOAT>(height) - .5f;
            brush->SetColor(MyD2D1Color(96, 112, 112, 112));
            pRenderTarget->DrawRoundedRectangle(rect, brush, scale);
            brush->SetColor(IsAccentColorPossibleD2D(105, 205, 255, SystemAccentColorLight2));
            pRenderTarget->DrawLine(D2D1::Point2F(cornerRadius/2 - 1.f * scale, Height - 1.f), D2D1::Point2F(width - cornerRadius/2 + 1.f * scale, Height - 1.f), brush);
            pRenderTarget->DrawLine(D2D1::Point2F(X + 2.f * scale, Height), D2D1::Point2F(Width - 2.f * scale , Height), brush);
        }
        else if (iStateId == ETS_DISABLED)
        {
            D2D1_ROUNDED_RECT disabledRect = D2D1::RoundedRect(D2D1::RectF(x, y, width, height), cornerRadius, cornerRadius);
            brush->SetColor(MyD2D1Color(96, 96, 96));
            pRenderTarget->FillRoundedRectangle(disabledRect, brush);
        }
    })) {
        DeleteHDC(editbox[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintListBox(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory)
        return FALSE;

    D2D1_RECT_F rect((FLOAT)pRect->left, (FLOAT)pRect->top, (FLOAT)RECTWIDTH(pRect), (FLOAT)RECTHEIGHT(pRect));

    return DrawWithD2D(hdc, pRect, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iPartId == THEMECLS_COMMONPROPS_PART)
        {   
            brush->SetColor(MyD2D1Color(96, 96, 96));
            pRenderTarget->FillRectangle(&rect, brush);
        }
        else
        {
            D2D1_COLOR_F borderColor = {};
            switch (iStateId)
            {
            case LBPSH_NORMAL:
                borderColor = MyD2D1Color(160, 160, 160);
                break;
            case LBPSH_HOT:
            case LBPSH_FOCUSED:
                borderColor = IsAccentColorPossibleD2D(105, 205, 255, SystemAccentColorLight2);
                break;
            case LBPSH_DISABLED:
                borderColor = MyD2D1Color(96, 96, 96);
                break;
            default:
                borderColor = MyD2D1Color(160, 160, 160);
                break;
            }
            brush->SetColor(borderColor);
            pRenderTarget->FillRectangle(&rect, brush);
        }
    });
}

BOOL PaintDropDownArrow(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect, BOOL addressPart)
{
    if (!g_d2dFactory || (iPartId != CP_DROPDOWNBUTTON && iPartId != CP_DROPDOWNBUTTONRIGHT
        && iPartId != CP_DROPDOWNBUTTONLEFT))
        return FALSE;

    D2D1_COLOR_F arrowColor = {};
    switch (iStateId)
    {
    case CBXSL_NORMAL:
        arrowColor = MyD2D1Color(192, 192, 192);
        break;
    case CBXS_HOT:
        arrowColor = MyD2D1Color(255, 255, 255);
        break;
    case CBXS_PRESSED:
        arrowColor = MyD2D1Color(160, 160, 160);
        break;
    case CBXS_DISABLED:
        arrowColor = MyD2D1Color(96, 96, 96);
        break;
    }

    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT width = static_cast<FLOAT>RECTWIDTH(pRect);
    FLOAT height = static_cast<FLOAT>RECTHEIGHT(pRect);
    FLOAT centerX = width / 2.f;
    FLOAT centerY = height / 2.f;

    FLOAT arrowLength = (addressPart) ? fminf(width, height) *  0.14f : fminf(width, height) *  0.25f;
    // 60 degree angle
    FLOAT dx = arrowLength * 0.866f;
    FLOAT dy = arrowLength * 0.5f;

    D2D1_POINT_2F ptTip   = D2D1::Point2F(centerX, centerY + dy);
    D2D1_POINT_2F ptLeft  = D2D1::Point2F(centerX - dx, centerY - dy);
    D2D1_POINT_2F ptRight = D2D1::Point2F(centerX + dx, centerY - dy);

    return DrawWithD2D(hdc, pRect, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(arrowColor);
        pRenderTarget->DrawLine(ptLeft, ptTip, brush, scale*1.2f);
        pRenderTarget->DrawLine(ptRight, ptTip, brush, scale*1.2f);
    });
}

BOOL PaintTab(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId == TABP_PANE || !g_d2dFactory)
        return FALSE;

    INT index = (iStateId == TIS_NORMAL) ? 0 
              : (iStateId == TIS_HOT) ? 1 : (iStateId == TIS_DISABLED) ? 2 : 3;

    return g_themeCache.DrawCached(
        g_themeCache.tab, index,
        [&]() { return g_themeCache.CacheTab(iStateId, index); },
        hdc, pRect, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheTab(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT width = 18, height = 18;

    if(!CreateDIB(tab[stateIndex], width, height))
        return FALSE;

    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(tab[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iStateId == TIS_NORMAL)
        {
            D2D1_RECT_F rect{0, 0, (FLOAT)width, (FLOAT)height};
            brush->SetColor(MyD2D1Color(0, 0, 0, 0));
            pRenderTarget->FillRectangle(rect, brush);
        }
        else if (iStateId == TIS_HOT || iStateId == TIS_DISABLED)
        {
            D2D1_COLOR_F fillColor = (iStateId == TIS_HOT) ? MyD2D1Color(128, 96, 96, 96) : MyD2D1Color(96, 96, 96);
            brush->SetColor(fillColor);
            D2D1_ROUNDED_RECT tabRect = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
            pRenderTarget->FillRoundedRectangle(tabRect, brush);
        }
        else if (iStateId == TIS_SELECTED || iStateId == TIS_FOCUSED)
        {
            const FLOAT desiredHeight = 2.0f + round(scale);       
            const FLOAT widthPadding  = 5.0f;
            const FLOAT verticalOffset = 1.0f;      
        
            FLOAT pillLeft   = widthPadding;
            FLOAT pillRight  = width - widthPadding;
            FLOAT pillBottom = height - verticalOffset;
            FLOAT pillTop    = pillBottom - desiredHeight;
            FLOAT pillRadius = 1.f + round(scale);

            D2D1_ROUNDED_RECT pillRect = D2D1::RoundedRect(D2D1::RectF(pillLeft, pillTop, pillRight, pillBottom),pillRadius, pillRadius);

            brush->SetColor(IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2));
            pRenderTarget->FillRoundedRectangle(pillRect, brush);
        }
    })) {
        DeleteHDC(tab[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintTrackbar(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != TKP_TRACK && iPartId != TKP_TRACKVERT))
        return FALSE;
    
    INT index = (iPartId == TKP_TRACK) ? 0 : 1;

    return g_themeCache.DrawCached(
        g_themeCache.trackbar, index,
        [&]() { return g_themeCache.CacheTrackBar(iPartId, index); },
        hdc, pRect, 2, 2, 2, 2);
}

BOOL CThemeCache::CacheTrackBar(INT iPartId, INT stateIndex)
{
    INT width = 6, height = 6;
    if(!CreateDIB(trackbar[stateIndex], width, height))
        return FALSE;

    D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), 2.f, 2.f);
    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(trackbar[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(MyD2D1Color(96, 96, 96));
        pRenderTarget->FillRoundedRectangle(&body, brush);
    })) {
        DeleteHDC(trackbar[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintTrackbarThumb(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != TKP_THUMB && iPartId != TKP_THUMBVERT))
        return FALSE;
    
    if (iStateId == TUBS_FOCUSED) iStateId = 1;
    else if (iStateId == TUBS_DISABLED) iStateId = 4;
    INT index = (iPartId == TKP_THUMB) ? iStateId - 1 : iStateId + 3;

    return g_themeCache.DrawCached(
        g_themeCache.trackbarthumb, index,
        [&]() { return g_themeCache.CacheTrackBarThumb(iPartId, iStateId, index); },
        hdc, pRect);
}

BOOL CThemeCache::CacheTrackBarThumb(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 3.f * scale;
    INT width = 10 * scale, height = 21 * scale;

    if (iPartId == TKP_THUMBVERT)
        width = std::exchange(height, width);
    
    if(!CreateDIB(trackbarthumb[stateIndex], width, height))
        return FALSE;

    D2D1_COLOR_F fillColor = (iStateId == TUBS_HOT) ? IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight3) : 
                             (iStateId == TUBS_PRESSED) ? IsAccentColorPossibleD2D(60, 110, 180, SystemAccentColorLight1) :
                             (iStateId == TUBS_DISABLED) ? MyD2D1Color(96, 96, 96) : MyD2D1Color(64, 64, 64);
    D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(trackbarthumb[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(fillColor);
        pRenderTarget->FillRoundedRectangle(&body, brush);
    })) {
        DeleteHDC(trackbarthumb[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintTrackBarPointedThumb(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != TKP_THUMBBOTTOM && iPartId != TKP_THUMBTOP 
        && iPartId != TKP_THUMBLEFT && iPartId != TKP_THUMBRIGHT))
        return FALSE;

    if (iStateId == TUBS_FOCUSED) iStateId = 1;
    else if (iStateId == TUBS_DISABLED) iStateId = 4;
    INT index = (iPartId == TKP_THUMBBOTTOM) ? iStateId + 7 : (iPartId == TKP_THUMBTOP) ? iStateId + 11 :
                (iPartId == TKP_THUMBLEFT) ? iStateId + 15 : iStateId + 19;

    return g_themeCache.DrawCached(
        g_themeCache.trackbarthumb, index,
        [&]() { return g_themeCache.CacheTrackBarPointedThumb(iPartId, iStateId, index); },
        hdc, pRect);
}

BOOL CThemeCache::CacheTrackBarPointedThumb(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 11 * scale, height = 19 * scale;

    if (iPartId == TKP_THUMBLEFT || iPartId == TKP_THUMBRIGHT)
        width = std::exchange(height, width);
    
    if(!CreateDIB(trackbarthumb[stateIndex], width, height))
        return FALSE;

    D2D1_COLOR_F fillColor = (iStateId == TUBS_HOT) ? IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight3) : 
                             (iStateId == TUBS_PRESSED) ? IsAccentColorPossibleD2D(60, 110, 180, SystemAccentColorLight1) :
                             (iStateId == TUBS_DISABLED) ? MyD2D1Color(96, 96, 96) : MyD2D1Color(64, 64, 64);
    FLOAT cx = width * 0.5f;
    FLOAT cy = height * 0.5f;
    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(trackbarthumb[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(fillColor);
        ComPtr<ID2D1PathGeometry> triangleGeo;
        ComPtr<ID2D1GeometrySink> sink;

        if (iPartId == TKP_THUMBBOTTOM)
        {
            FLOAT tipHeight = height * 0.3f;
            FLOAT bodyHeight = height - tipHeight;
            FLOAT bodyRadius = 2.f * scale;

            D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(0, 0, width, bodyHeight), bodyRadius, bodyRadius);
            pRenderTarget->FillRoundedRectangle(body, brush);

            D2D1_POINT_2F p1 = D2D1::Point2F(cx - width * 0.5f, bodyHeight - 1.f);
            D2D1_POINT_2F p2 = D2D1::Point2F(cx + width * 0.5f, bodyHeight - 1.f);
            D2D1_POINT_2F p3 = D2D1::Point2F(cx, height);

            g_d2dFactory->CreatePathGeometry(&triangleGeo);
            triangleGeo->Open(&sink);
            sink->BeginFigure(p1, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(p2);
            sink->AddLine(p3);
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
            pRenderTarget->FillGeometry(triangleGeo.Get(), brush);
        }
        else if (iPartId == TKP_THUMBTOP)
        {
            FLOAT tipHeight = height * 0.3f;
            FLOAT bodyY = tipHeight;
            FLOAT bodyRadius = 2.f * scale;

            D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(0, bodyY, width, height), bodyRadius, bodyRadius);
            pRenderTarget->FillRoundedRectangle(body, brush);

            D2D1_POINT_2F p1 = D2D1::Point2F(cx - width * 0.5f, tipHeight + 1.f);
            D2D1_POINT_2F p2 = D2D1::Point2F(cx + width * 0.5f, tipHeight + 1.f);
            D2D1_POINT_2F p3 = D2D1::Point2F(cx, 0);

            g_d2dFactory->CreatePathGeometry(&triangleGeo);
            triangleGeo->Open(&sink);
            sink->BeginFigure(p1, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(p2);
            sink->AddLine(p3);
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();

            pRenderTarget->FillGeometry(triangleGeo.Get(), brush);
        }
        else if (iPartId == TKP_THUMBLEFT)
        {
            FLOAT tipWidth = width * 0.3f;
            FLOAT bodyRadius = 2.f * scale;

            D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(tipWidth, 0, width, height), bodyRadius, bodyRadius);
            pRenderTarget->FillRoundedRectangle(body, brush);

            D2D1_POINT_2F p1 = D2D1::Point2F(tipWidth + 1.f, cy - height * 0.5f);
            D2D1_POINT_2F p2 = D2D1::Point2F(tipWidth + 1.f, cy + height * 0.5f);
            D2D1_POINT_2F p3 = D2D1::Point2F(0, cy);

            g_d2dFactory->CreatePathGeometry(&triangleGeo);
            triangleGeo->Open(&sink);
            sink->BeginFigure(p1, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(p2);
            sink->AddLine(p3);
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();

            pRenderTarget->FillGeometry(triangleGeo.Get(), brush);
        }
        else if (iPartId == TKP_THUMBRIGHT)
        {
            FLOAT tipWidth = width * 0.3f;
            FLOAT bodyWidth = width - tipWidth;
            FLOAT bodyRadius = 2.f * scale;

            D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(0, 0, bodyWidth, height), bodyRadius, bodyRadius);
            pRenderTarget->FillRoundedRectangle(body, brush);

            D2D1_POINT_2F p1 = D2D1::Point2F(bodyWidth - 1.f, cy - height * 0.5f);
            D2D1_POINT_2F p2 = D2D1::Point2F(bodyWidth - 1.f, cy + height * 0.5f);
            D2D1_POINT_2F p3 = D2D1::Point2F(width, cy);

            g_d2dFactory->CreatePathGeometry(&triangleGeo);
            triangleGeo->Open(&sink);
            sink->BeginFigure(p1, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(p2);
            sink->AddLine(p3);
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();

            pRenderTarget->FillGeometry(triangleGeo.Get(), brush);
        }
    })) {
        DeleteHDC(trackbarthumb[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintProgressBar(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory)
        return FALSE;
    if (iPartId == PP_PULSEOVERLAY || iPartId == PP_MOVEOVERLAY || iPartId == PP_PULSEOVERLAYVERT || iPartId == PP_MOVEOVERLAYVERT)
        return TRUE;

    INT index = (iPartId == PP_FILL) ? iStateId - 1 : (iPartId == PP_FILLVERT) ? iStateId + 3 
              : (iPartId == PP_CHUNK || iPartId == PP_CHUNKVERT) ? 8 : 9;
    
    INT mH = (iPartId == PP_FILL) ? 8 : (iPartId == PP_FILLVERT) ? 10 : 8;
    INT mV = (iPartId == PP_FILL) ? 10 : (iPartId == PP_FILLVERT) ? 8 : 8;
    INT mR = (iPartId == PP_FILL || iPartId == PP_FILLVERT) ? mH : 9;
    INT mB = (iPartId == PP_FILL || iPartId == PP_FILLVERT) ? mV : 9;
    return g_themeCache.DrawCached(
        g_themeCache.progressbar, index,
        [&]() { return g_themeCache.CacheProgressBar(iPartId, iStateId, index); },
        hdc, pRect, mH, mV, mR, mB);
}

BOOL CThemeCache::CacheProgressBar(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 3.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;

    if (iPartId == PP_FILL) 
        width = 50, height = 23;
    else if (iPartId == PP_FILLVERT)
        width = 23, height = 50;

    if(!CreateDIB(progressbar[stateIndex], width, height))
        return FALSE;

    D2D1_RECT_F rect = D2D1::RectF(0, 0, width, height);
    D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(rect, cornerRadius, cornerRadius);
    RECT rc = { x, y, width, height};
    if (!DrawWithD2D(progressbar[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iPartId == PP_BAR || iPartId == PP_BARVERT ||
            iPartId == PP_TRANSPARENTBAR || iPartId == PP_TRANSPARENTBARVERT)
        {
            brush->SetColor(MyD2D1Color(96, 96, 96));
            pRenderTarget->FillRoundedRectangle(rounded, brush);
        }
        else if (iPartId == PP_CHUNK || iPartId == PP_CHUNKVERT)
        {
            brush->SetColor(IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2));
            pRenderTarget->FillRoundedRectangle(rounded, brush);
        }
        else if (iPartId == PP_FILL || iPartId == PP_FILLVERT)
        {
            BOOL isVertical = (iPartId == PP_FILLVERT);
            D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES props = {};
            props.startPoint = isVertical ? D2D1::Point2F(rect.right/2, rect.bottom)
                                          : D2D1::Point2F(rect.left, rect.bottom/2);
            props.endPoint   = isVertical ? D2D1::Point2F(rect.right/2, rect.top)
                                          : D2D1::Point2F(rect.right, rect.bottom/2);
            D2D1_GRADIENT_STOP stops[2] = {};

            switch (iStateId)
            {
                case PBFS_NORMAL:
                {
                    brush->SetColor(IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2));
                    pRenderTarget->FillRoundedRectangle(rounded, brush);
                    break;
                }
                case PBFS_ERROR:
                {
                    stops[0].color = MyD2D1Color(228, 48, 96);
                    stops[0].position = 0.0f;
                    stops[1].color = MyD2D1Color(255, 96, 81);
                    stops[1].position = 1.0f;
                    break;
                }
                case PBFS_PAUSED:
                {
                    stops[0].color = MyD2D1Color(228, 128, 48);
                    stops[0].position = 0.0f;
                    stops[1].color = MyD2D1Color(237, 206, 80);
                    stops[1].position = 1.0f;
                    break;
                }
                case PBFS_PARTIAL:
                {
                    stops[0].color = IsAccentColorPossibleD2D(0, 120, 215, SystemAccentColorBase);
                    stops[0].position = 0.0f;
                    stops[1].color = IsAccentColorPossibleD2D(64, 160, 255, SystemAccentColorLight2);
                    stops[1].position = 1.0f;
                    break;
                }
            }
            if (iStateId != PBFS_NORMAL)
            {
                ComPtr<ID2D1GradientStopCollection> gradientStops;
                pRenderTarget->CreateGradientStopCollection(stops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &gradientStops);

                ComPtr<ID2D1LinearGradientBrush> gradientBrush;
                pRenderTarget->CreateLinearGradientBrush(props, gradientStops.Get(), &gradientBrush);

                pRenderTarget->FillRoundedRectangle(rounded, gradientBrush.Get());
            }
        }
    })) {
        DeleteHDC(progressbar[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintIndeterminateProgressBar(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory)
        return FALSE;
    if (iPartId != PP_MOVEOVERLAY && iPartId != PP_MOVEOVERLAYVERT)
        return TRUE;

    INT index = (iPartId == PP_MOVEOVERLAY) ? 0 : 1;
    
    // Make progress bar thin
    RECT overlayRect;
    if (iPartId == PP_MOVEOVERLAY)
    {
        INT overlayHeight = RECTHEIGHT(pRect) / 3;
        INT overlayY = (RECTHEIGHT(pRect) - overlayHeight) / 1.5f;
        overlayRect = RECT(pRect->left, overlayY, pRect->right, overlayY + overlayHeight);
    }
    else if (iPartId == PP_MOVEOVERLAYVERT)
    {
        FLOAT overlayWidth = RECTWIDTH(pRect) / 3.0f;
        FLOAT overlayX = (RECTWIDTH(pRect) - overlayWidth) / 1.5f;
        overlayRect = RECT(overlayX, pRect->top, overlayX + overlayWidth, pRect->bottom);
    }
    
    return g_themeCache.DrawCached(
        g_themeCache.indeterminatebar, index,
        [&]() { return g_themeCache.CacheIndeterminateBar(iStateId, index); },
        hdc, &overlayRect, 6, 6, 5, 5);
}

BOOL CThemeCache::CacheIndeterminateBar(INT iPartId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 3.f * scale;
    INT width = 12, height = 12;

    if (iPartId == PP_MOVEOVERLAYVERT)
        width = std::exchange(height, width);

    if(!CreateDIB(indeterminatebar[stateIndex], width, height))
        return FALSE;

    D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
    RECT rc = {0, 0, width, height};
    if (!DrawWithD2D(indeterminatebar[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2));
        pRenderTarget->FillRoundedRectangle(&rounded, brush);
    })) {
        DeleteHDC(indeterminatebar[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintListView(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != THEMECLS_COMMONPROPS_PART && iPartId != LVP_LISTITEM 
        && iPartId != LVP_GROUPHEADER && iPartId != LVP_GROUPHEADERLINE && iPartId != LVP_COLUMNDETAIL))
        return FALSE;

    INT index;
    if (iPartId == THEMECLS_COMMONPROPS_PART || iPartId == LVP_LISTITEM) 
        index = (!iPartId) ? 0 : iStateId;
    else if (iPartId == LVP_GROUPHEADER)
    {
        if (iStateId == 2 || iStateId == 4 || iStateId == 6
        || iStateId == 8 || iStateId == 10) index = 7;
        else if (iStateId == 11 || iStateId == 15) index = 8;
        else if (iStateId == 12 || iStateId == 16) index = 9;
        else if (iStateId == 13) index = 10;
        else if (iStateId == 14) index = 11;
        else return FALSE; 
    }
    else if (iPartId == LVP_GROUPHEADERLINE) index = 12;
    else if (iPartId == LVP_COLUMNDETAIL) index = 13;
    else return FALSE;

    return g_themeCache.DrawCached(
        g_themeCache.listview, index,
        [&]() {
            return (index <= 6)
                ? g_themeCache.CacheListItem(iPartId, iStateId, index)
                : g_themeCache.CacheListGroupHeader(iPartId, iStateId, index);
        },
        hdc, pRect, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheListItem(INT iPartId, INT iStateId, INT stateIndex)
{
    if (iPartId != THEMECLS_COMMONPROPS_PART && iPartId != LVP_LISTITEM)
        return FALSE;
    
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;

    if(!CreateDIB(listview[stateIndex], width, height))
        return FALSE;

    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(listview[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iPartId == THEMECLS_COMMONPROPS_PART)
        {
            D2D1_RECT_F rect = D2D1::RectF(x, y, width, height);
            brush->SetColor(MyD2D1Color(96, 96, 96));
            pRenderTarget->FillRectangle(&rect, brush);
        }
        else
        {
            D2D1_COLOR_F fillColor = {}, borderColor = {};
            switch (iStateId)
            {
                case LISS_NORMAL:
                    fillColor = MyD2D1Color(96, 144, 144, 144);
                    borderColor = IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2);
                    break;
                case LISS_HOT:
                    fillColor = MyD2D1Color(96, 144, 144, 144);
                    break;
                case LISS_SELECTED:
                    fillColor = MyD2D1Color(64, 144, 144, 144);
                    break;
                case LISS_DISABLED:
                    fillColor = MyD2D1Color(96, 144, 144, 144);
                    borderColor = IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2);
                    break;
                case LISS_SELECTEDNOTFOCUS:
                    fillColor = MyD2D1Color(32, 144, 144, 144);
                    break;
                case LISS_HOTSELECTED:
                    fillColor = MyD2D1Color(64, 144, 144, 144);
                    borderColor = IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2);
                    break;
            }
            
            D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(D2D1::RectF(x, y, width , height), cornerRadius, cornerRadius);
            brush->SetColor(fillColor);
            pRenderTarget->FillRoundedRectangle(&rounded, brush);

            if (iStateId == LISS_HOTSELECTED || iStateId == LISS_NORMAL || iStateId == LISS_DISABLED)
            {
                x = y = 1.f;
                width = height -= 1.f;
                rounded = D2D1::RoundedRect(D2D1::RectF(x, y, width , height), cornerRadius - 1.f, cornerRadius - 1.f);
                brush->SetColor(borderColor);
                pRenderTarget->DrawRoundedRectangle(&rounded, brush, 2.f * scale);
            }
        }
    })) {
        DeleteHDC(listview[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL CThemeCache::CacheListGroupHeader(INT iPartId, INT iStateId, INT stateIndex)
{
    if (iPartId != LVP_GROUPHEADER && iPartId != LVP_GROUPHEADERLINE && iPartId != LVP_COLUMNDETAIL)
        return FALSE;

    D2D1_COLOR_F fillColor = {};
    D2D1_COLOR_F borderColor = {};
    if (iPartId == LVP_GROUPHEADER)
    {
        switch (iStateId)
        {
            case LVGH_OPENHOT: case LVGH_OPENSELECTEDHOT:
            case LVGH_OPENSELECTEDNOTFOCUSEDHOT: case LVGH_OPENMIXEDSELECTIONHOT:
            case LVGH_CLOSEHOT:
                fillColor = MyD2D1Color(96, 144, 144, 144);
                break;
            case LVGH_CLOSESELECTED:
            case LVGH_CLOSEMIXEDSELECTION:
                fillColor = MyD2D1Color(64, 144, 144, 144);
                break;
            case LVGHL_CLOSEMIXEDSELECTIONHOT:
            case LVGHL_CLOSESELECTEDHOT:
                fillColor = MyD2D1Color(64, 144, 144, 144);
                break;
            case LVGHL_CLOSESELECTEDNOTFOCUSED:
                borderColor = MyD2D1Color(255, 255, 255);
                break;
            case LVGHL_CLOSESELECTEDNOTFOCUSEDHOT:
                fillColor = MyD2D1Color(96, 144, 144, 144);
                borderColor = MyD2D1Color(255, 255, 255);
                break;
            default:
                return FALSE;
        }
    }

    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = (iPartId == LVP_COLUMNDETAIL) ? 2 : 18, height = (iPartId == LVP_COLUMNDETAIL) ? 1 : 18;

    if (!CreateDIB(listview[stateIndex], width, height))
        return FALSE;

    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(listview[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iPartId == LVP_COLUMNDETAIL)
        {
            brush->SetColor(MyD2D1Color(128, 160, 160, 160));
            pRenderTarget->DrawLine(D2D1_POINT_2F(width, y), D2D1_POINT_2F(width, height), brush);
        }
        else if (iPartId == LVP_GROUPHEADER)
        {
            D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(D2D1::RectF(x, y, width , height), cornerRadius, cornerRadius);
            if (iStateId != LVGHL_CLOSESELECTEDNOTFOCUSED)
            {
                brush->SetColor(fillColor);
                pRenderTarget->FillRoundedRectangle(&rounded, brush);
            }

            if (iStateId == LVGHL_CLOSESELECTEDNOTFOCUSED || iStateId == LVGHL_CLOSESELECTEDNOTFOCUSEDHOT)
            {
                x = y = 1.f;
                width = height -= 1.f;
                rounded = D2D1::RoundedRect(D2D1::RectF(x, y, width , height), cornerRadius - 1.f, cornerRadius - 1.f);
                brush->SetColor(borderColor);
                pRenderTarget->DrawRoundedRectangle(&rounded, brush, 2.f * scale);
            }
        }
        else
        {
            D2D1_RECT_F rect = D2D1::RectF(x, y, width, height);
            brush->SetColor(MyD2D1Color(96, 160, 160, 160));
            pRenderTarget->FillRectangle(&rect, brush);
        }
    })) {
        DeleteHDC(listview[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintTreeViewButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != THEMECLS_COMMONPROPS_PART && iPartId != TVP_TREEITEM))
        return FALSE;
    
    INT index = (iPartId == THEMECLS_COMMONPROPS_PART) ? 0 : (iStateId == TREIS_HOT) ? 1 : (iStateId == TREIS_SELECTED) ? 2 :
                (iStateId == TREIS_SELECTEDNOTFOCUS) ? 3 : 4;

    return g_themeCache.DrawCached(
        g_themeCache.treeview, index,
        [&]() { return g_themeCache.CacheTreeViewButton(iPartId, iStateId, index); },
        hdc, pRect, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheTreeViewButton(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 5.f * scale;
    FLOAT x = 0, y = 0;
    INT width = 18, height = 18;

    if (!CreateDIB(treeview[stateIndex], width, height))
        return FALSE;

    D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(D2D1::RectF(x, y, width, height), cornerRadius, cornerRadius);
    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(treeview[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iPartId == THEMECLS_COMMONPROPS_PART)
        {
            brush->SetColor(MyD2D1Color(96, 96, 96));
            pRenderTarget->FillRectangle(D2D1::RectF(x, y, width, height), brush);
        }
        else if (iPartId == TVP_TREEITEM)
        {
            D2D1_COLOR_F fillColor = (iStateId == TREIS_HOT)              ? MyD2D1Color(96, 144, 144, 144) : 
                                     (iStateId == TREIS_SELECTED)         ? MyD2D1Color(64, 144, 144, 144) :
                                     (iStateId == TREIS_SELECTEDNOTFOCUS) ? MyD2D1Color(32, 144, 144, 144) :
                                                                            //TREIS_HOTSELECTED
                                                                            MyD2D1Color(64, 144, 144, 144); 

            brush->SetColor(fillColor);
            pRenderTarget->FillRoundedRectangle(&roundedRect, brush);

            if (iStateId == TREIS_SELECTED || iStateId == TREIS_SELECTEDNOTFOCUS || iStateId == TREIS_HOTSELECTED)
            {
                FLOAT pillOffsetY = 7, pillWidth = round(3.4f + scale), pillRadius = round(1.4f + scale);
                brush->SetColor(IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2));
                pRenderTarget->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, y + pillOffsetY, x + pillWidth, height - pillOffsetY), pillRadius, pillRadius), brush);
            }
        }
    })) {
        DeleteHDC(treeview[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintTreeViewGlyph(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != TVP_GLYPH && iPartId != TVP_HOTGLYPH))
        return FALSE;

    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT width = RECTWIDTH(pRect);

    // TreeView glyph symbols have a fixed bitmap size (marked as SIZINGTYPE=TRUESIZE)
    // The TreeView theme class has a bitmap size of 9x9px, while the Explorer::TreeView theme class has a bitmap size of 16x16px
    // Unfortunately, OpenThemeData only detects the parent TreeView theme class
    BOOL ExplorerTreeView = FALSE;
    if (width / (16 * scale) == 1)
        ExplorerTreeView = TRUE;

    INT index = (iPartId == TVP_GLYPH) ? (iStateId - 1) : (iStateId + 1);
    index = (ExplorerTreeView) ? index + 4 : index;

    return g_themeCache.DrawCached(
        g_themeCache.treeviewglyph, index,
        [&]() { return g_themeCache.CacheTreeViewGlyph(iPartId, iStateId, index, ExplorerTreeView); },
        hdc, pRect);
}

BOOL CThemeCache::CacheTreeViewGlyph(INT iPartId, INT iStateId, INT stateIndex, BOOL ExplorerTreeView)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 9 * scale;
    INT height = 9 * scale;

    if (ExplorerTreeView)
        width = height = 16 * scale;

    if (!CreateDIB(treeviewglyph[stateIndex], width, height))
        return FALSE;

    D2D1_COLOR_F arrowColor = {};
    if (iPartId == TVP_HOTGLYPH) {
        if (iStateId == HGLPS_CLOSED) arrowColor =  MyD2D1Color(255, 255, 255);
        else if (iStateId == HGLPS_OPENED) arrowColor = (g_IsSysThemeDarkMode) ? MyD2D1Color(192, 192, 192) : MyD2D1Color(128, 128, 128);
    }
    else if (iPartId == TVP_GLYPH) {
        if (iStateId == GLPS_CLOSED) arrowColor = (g_IsSysThemeDarkMode) ? MyD2D1Color(148, 148, 148) : MyD2D1Color(64, 64, 64);
        else if (iStateId == GLPS_OPENED) arrowColor = MyD2D1Color(255, 255, 255);
    }

    FLOAT centerX = width / 2.f;
    FLOAT centerY = height / 2.f;
    FLOAT arrowLength = (ExplorerTreeView) ? width * 0.3f : width * 0.55f;
    // 60 degrees
    FLOAT dx = arrowLength * 0.866f;
    FLOAT dy = arrowLength * 0.5f;

    D2D1_POINT_2F ptTip{}, ptLeft{}, ptRight{};

    if (iStateId == GLPS_OPENED)
    {
        ptTip   = {centerX, centerY + dy};
        ptLeft  = {centerX - dx, centerY - dy};
        ptRight = {centerX + dx, centerY - dy};
    }
    else if (iStateId == GLPS_CLOSED)
    {
        ptTip   = { centerX + dy, centerY };
        ptLeft  = { centerX - dy, centerY - dx };
        ptRight = { centerX - dy, centerY + dx };
    }

    RECT rc {0, 0, width, height};
    if (!DrawWithD2D(treeviewglyph[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* arrowBrush) {
        arrowBrush->SetColor(arrowColor);
        pRenderTarget->DrawLine(ptLeft, ptTip, arrowBrush, 1.5f * scale);
        pRenderTarget->DrawLine(ptRight, ptTip, arrowBrush, 1.5f * scale);
    })) {
        DeleteHDC(treeviewglyph[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintItemsView(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory)
        return FALSE;

    // New DarkTheme file conflict dialog buttons
    if (iPartId == 4 && iStateId == 11)
        return PaintListView(hdc, 1, 6, pRect);
    else if (iPartId == 4 && iStateId == 12)
        return PaintListView(hdc, 1, 2, pRect);

    if (iPartId != 1 && iPartId != 3 && iPartId != 6)
        return FALSE;

    INT index = (iPartId == 1 && (iStateId % 2 == 1)) ? 0 :
                (iPartId == 1 && (iStateId % 2 == 0)) ? 1 : (iPartId == 6) ? iStateId + 1 : iStateId + 3;
    
    return g_themeCache.DrawCached(
        g_themeCache.itemsview, index,
        [&]() { return g_themeCache.CacheItemsView(iPartId, iStateId, index); },
        hdc, pRect, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheItemsView(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;

    if(!CreateDIB(itemsview[stateIndex], width, height))
        return FALSE;

    RECT rc = { x, y, width, height};
    x = y += 1;
    width = height -= 1;

    if (!DrawWithD2D(itemsview[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iPartId == 1)
        {
            if (iStateId == 1 || iStateId == 3)
            {
                D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x, y, width, height), cornerRadius, cornerRadius);
                brush->SetColor(IsAccentColorPossibleD2D(0, 96, 188, SystemAccentColorLight2));
                pRenderTarget->FillRoundedRectangle(rect, brush);

                brush->SetColor(IsAccentColorPossibleD2D(0, 120, 215, SystemAccentColorLight2));
                pRenderTarget->DrawRoundedRectangle(rect, brush, 2.0f * scale);
            }
            else if (iStateId == 2 || iStateId == 4)
            {
                D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x, y, width, height), cornerRadius, cornerRadius);
                brush->SetColor(IsAccentColorPossibleD2D(0, 96, 188, SystemAccentColorLight2));
                pRenderTarget->FillRoundedRectangle(rect, brush);
            }
        }
        else if (iPartId == 3 || iPartId == 6)
        {
            if (iStateId == 1)
            {
                FLOAT radius = (iPartId == 6) ? 2.f * scale : 3.f * scale;
                D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x, y, width, height), radius, radius);
                brush->SetColor(MyD2D1Color(255, 255, 255));
                pRenderTarget->DrawRoundedRectangle(rect, brush, 2.0f * scale);
            }
            else if (iStateId == 2)
            {
                D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x-1, y-1, width+1, height+1), cornerRadius, cornerRadius);
                brush->SetColor(MyD2D1Color(128, 144, 144, 144));
                pRenderTarget->FillRoundedRectangle(rect, brush);
            }
        }
    })) {
        DeleteHDC(itemsview[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintHeader(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || iPartId != HP_HEADERITEM)
        return FALSE;

    if (iStateId % 3 == 1) return TRUE;
    INT index = (iStateId % 3 == 2) ? 0 : 1;
    
    return g_themeCache.DrawCached(
        g_themeCache.header, index,
        [&]() { return g_themeCache.CacheHeader(iStateId, index); },
        hdc, pRect, 12, 0, 11, 12);
}

BOOL CThemeCache::CacheHeader(INT iStateId, INT stateIndex)
{
    D2D1_COLOR_F fillColor = {};
    switch (iStateId)
    {
        case HIS_HOT: case HIS_SORTEDHOT:
        case HIS_ICONHOT: case HIS_ICONSORTEDHOT:
            fillColor = MyD2D1Color(96, 144, 144, 144);
            break;
        case HIS_PRESSED: case HIS_SORTEDPRESSED:
        case HIS_ICONPRESSED: case HIS_ICONSORTEDPRESSED:
            fillColor = MyD2D1Color(64, 144, 144, 144);
            break;
        case HIS_NORMAL: case HIS_SORTEDNORMAL:
        case HIS_ICONNORMAL: case HIS_ICONSORTEDNORMAL:
            return TRUE;
    }

    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 6.f * scale;
    INT x = 0, y = 0;
    INT width = 24, height = 24;

    if(!CreateDIB(header[stateIndex], width, height))
        return FALSE;

    RECT rc = { x, y, width, height};
    if (!DrawWithD2D(header[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        ComPtr<ID2D1PathGeometry> geometry;
        ComPtr<ID2D1GeometrySink> sink;
        g_d2dFactory->CreatePathGeometry(&geometry);
        geometry->Open(&sink);
        sink->BeginFigure(D2D1::Point2F(x, y), D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine(D2D1::Point2F(width, y));
        sink->AddLine(D2D1::Point2F(width, height - cornerRadius));
        sink->AddArc(D2D1::ArcSegment(
            D2D1::Point2F(width - cornerRadius, height),
            D2D1::SizeF(cornerRadius, cornerRadius), 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        sink->AddLine(D2D1::Point2F(cornerRadius, height));
        sink->AddArc(D2D1::ArcSegment(
            D2D1::Point2F(x, height - cornerRadius),
            D2D1::SizeF(cornerRadius, cornerRadius), 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        sink->AddLine(D2D1::Point2F(x, y));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();
        brush->SetColor(fillColor);
        pRenderTarget->FillGeometry(geometry.Get(), brush);
    })) {
        DeleteHDC(header[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintPreviewPaneSeparator(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != 3 && iPartId != 4))
        return FALSE;

    RECT rc{pRect->left+1, pRect->top, pRect->right, pRect->bottom};
    return g_themeCache.DrawCached(
        g_themeCache.previewseparator, 0,
        []() { return g_themeCache.CachePreviewPaneSeparator(); },
        hdc, &rc, 1, 0, 0, 0);
}

BOOL CThemeCache::CachePreviewPaneSeparator()
{
    INT x = 0, y = 0;
    INT width = 3, height = 3;
    if(!CreateDIB(previewseparator[0], width, height))
        return FALSE;

    RECT rc = { x, y, width, height};
    if (!DrawWithD2D(previewseparator[0].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(g_IsSysThemeDarkMode ? MyD2D1Color(128, 160, 160, 160) : MyD2D1Color(128, 0, 0, 0));
        pRenderTarget->DrawLine(D2D1_POINT_2F(x, y), D2D1_POINT_2F(x, height), brush);
    })) {
        DeleteHDC(previewseparator[0]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintModuleButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if ((iPartId != 3) || !g_d2dFactory)
        return FALSE;
    // Let windows theme paint its (transparent) buttons
    if (iStateId == 1 || iStateId == 6) return FALSE;
    INT index = iStateId - 2; 

    return g_themeCache.DrawCached(
        g_themeCache.modulebutton, index,
        [&]() { return g_themeCache.CacheModuleButton(iStateId, index); },
        hdc, pRect, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheModuleButton(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;

    if(!CreateDIB(modulebutton[stateIndex], width, height))
        return FALSE;

    D2D1_COLOR_F fillColor = {};
    D2D1_COLOR_F borderColor = MyD2D1Color(255, 255, 255);
    FLOAT Border2pxOffset = 0.f;
    switch (iStateId) 
    {
        case 2: fillColor = MyD2D1Color(96, 144, 144, 144);
            break;
        case 3: fillColor = MyD2D1Color(64, 144, 144, 144);
            break;
        case 4: Border2pxOffset = 1.f * scale;
            break;
        case 5: 
            fillColor = MyD2D1Color(96, 144, 144, 144);
            Border2pxOffset = 1.f * scale;
            break;
    }

    D2D1_ROUNDED_RECT roundedRect = {
        D2D1::RectF(Border2pxOffset, Border2pxOffset,
                    width -Border2pxOffset, height -Border2pxOffset) ,
        cornerRadius, cornerRadius
    };

    RECT rc = { x, y, width, height};
    if (!DrawWithD2D(modulebutton[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iStateId != 4)
        {
            brush->SetColor(fillColor);
            pRenderTarget->FillRoundedRectangle(&roundedRect, brush);
        }
        if (iStateId == 4 || iStateId == 5)
        {
            Border2pxOffset += 1.f;
            brush->SetColor(borderColor);
            pRenderTarget->DrawRoundedRectangle(&roundedRect, brush, Border2pxOffset);
        }
    })) {
        DeleteHDC(modulebutton[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintModuleLocation(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if ((iPartId != 9) || !g_d2dFactory)
        return FALSE;
    if (iStateId == 6) return FALSE;
    INT index = iStateId - 1; 

    return g_themeCache.DrawCached(
        g_themeCache.modulelocationbutton, index,
        [&]() { return g_themeCache.CacheModuleLocationButton(iStateId, index); },
        hdc, pRect, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheModuleLocationButton(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;
    if(!CreateDIB(modulelocationbutton[stateIndex], width, height))
        return FALSE;

    D2D1_COLOR_F fillColor = {};
    D2D1_COLOR_F borderColor = MyD2D1Color(255, 255, 255);
    FLOAT Border2pxOffset = 0.f;
    switch (iStateId) 
    {
        case 1:
            fillColor = MyD2D1Color(96, 78, 78, 78);
            borderColor = MyD2D1Color(96, 112, 112, 112);
            break;
        case 2:
            fillColor = MyD2D1Color(96, 96, 96, 96);
            borderColor = MyD2D1Color(96, 144, 144, 144);
            break;
        case 3:
            fillColor = MyD2D1Color(96, 88, 88, 88);
            borderColor = MyD2D1Color(96, 80, 80, 80);
            break;
        case 4:
            Border2pxOffset = 1.f * scale;
            borderColor = MyD2D1Color(255, 255, 255);
            break;
    }

    D2D1_ROUNDED_RECT roundedRect = {
        D2D1::RectF(Border2pxOffset, Border2pxOffset,
                    width -Border2pxOffset, height -Border2pxOffset) ,
        cornerRadius, cornerRadius
    };

    RECT rc = { x, y, width, height};
    if (!DrawWithD2D(modulelocationbutton[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iStateId != 4)
        {
            brush->SetColor(fillColor);
            pRenderTarget->FillRoundedRectangle(&roundedRect, brush);
        }

        Border2pxOffset += 1.f;
        brush->SetColor(borderColor);
        pRenderTarget->DrawRoundedRectangle(&roundedRect, brush, Border2pxOffset);
    })) {
        DeleteHDC(modulelocationbutton[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintModuleSplitButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != 4 && iPartId != 5))
        return FALSE;
    if (iStateId == 1 || iStateId == 6) return FALSE;
    INT index = (iPartId == 4) ? iStateId - 2 : iStateId + 2; 

    RECT newRc = (iPartId == 4 && iStateId == 4) ? RECT{pRect->left, pRect->top, pRect->right+2, pRect->bottom} : *pRect;
    return g_themeCache.DrawCached(
        g_themeCache.modulesplitbutton, index,
        [&]() { return g_themeCache.CacheModuleSplitButton(iPartId, iStateId, index); },
        hdc, &newRc, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheModuleSplitButton(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;

    if(!CreateDIB(modulesplitbutton[stateIndex], width, height))
        return FALSE;

    D2D1_COLOR_F fillColor = {};
    if (iStateId == 2) fillColor = MyD2D1Color(96, 144, 144, 144);
    else if (iStateId == 3 || iStateId == 5) fillColor = MyD2D1Color(64, 144, 144, 144);

    RECT rc = { x, y, width, height};
    if (iStateId == 4) {
        y = x += 1.f;
        width = height -= 1;
    }

    if (!DrawWithD2D(modulesplitbutton[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iPartId == 4)
        {
            ComPtr<ID2D1PathGeometry> path;
            ComPtr<ID2D1GeometrySink> sink;
            g_d2dFactory->CreatePathGeometry(&path);
            path->Open(&sink);

            sink->BeginFigure(D2D1::Point2F(width, y), D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(D2D1::Point2F(x + cornerRadius, y));
            sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(x, cornerRadius + y), D2D1::SizeF(cornerRadius, cornerRadius),
                0.f,
                D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
                D2D1_ARC_SIZE_SMALL
            ));
            sink->AddLine(D2D1::Point2F(x, height - cornerRadius));
            sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(x + cornerRadius, height), D2D1::SizeF(cornerRadius, cornerRadius),
                0.f,
                D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
                D2D1_ARC_SIZE_SMALL
            ));
            sink->AddLine(D2D1::Point2F(width, height));
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
            sink->Close();

            if (iStateId == 2 || iStateId == 3 || iStateId == 5)
            {
                brush->SetColor(fillColor);
                pRenderTarget->FillGeometry(path.Get(), brush);
            }
            else if (iStateId == 4)
            {
                brush->SetColor(MyD2D1Color(255, 255, 255));
                pRenderTarget->DrawGeometry(path.Get(), brush, 2.f * scale);
            }
        }
        else if (iPartId == 5)
        {
            ComPtr<ID2D1PathGeometry> path;
            ComPtr<ID2D1GeometrySink> sink;
            g_d2dFactory->CreatePathGeometry(&path);
            path->Open(&sink);

            sink->BeginFigure(D2D1::Point2F(x, y), D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(D2D1::Point2F(width - cornerRadius, y));
            sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(width, y + cornerRadius), D2D1::SizeF(cornerRadius, cornerRadius),
                0.f,
                D2D1_SWEEP_DIRECTION_CLOCKWISE,
                D2D1_ARC_SIZE_SMALL
            ));
            sink->AddLine(D2D1::Point2F(width, height - cornerRadius));
            sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(width - cornerRadius, height), D2D1::SizeF(cornerRadius, cornerRadius),
                0.f,
                D2D1_SWEEP_DIRECTION_CLOCKWISE,
                D2D1_ARC_SIZE_SMALL
            ));
            sink->AddLine(D2D1::Point2F(x, height));
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
            sink->Close();

            if (iStateId == 2 || iStateId == 3 || iStateId == 5)
            {
                brush->SetColor(fillColor);
                pRenderTarget->FillGeometry(path.Get(), brush);
            }
            else if (iStateId == 4)
            {
                brush->SetColor(MyD2D1Color(255, 255, 255));
                pRenderTarget->DrawGeometry(path.Get(), brush, 2.f * scale);
            }
        }
    })) {
        DeleteHDC(modulesplitbutton[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintNavigationButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory)
        return FALSE;
    INT index = (iPartId == NAV_BACKBUTTON) ? iStateId - 1 : (iPartId == NAV_FORWARDBUTTON) ? iStateId + 3 : iStateId + 7;

    return g_themeCache.DrawCached(
        g_themeCache.navigationbutton, index,
        [&]() { return g_themeCache.CacheNavigationButton(iPartId, iStateId, index); },
        hdc, pRect);
}

BOOL CThemeCache::CacheNavigationButton(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 30 * scale, height = 30 * scale;
    
    if (iPartId == NAV_MENUBUTTON)
        width = 13 * scale, height = 27 * scale;
    
    if(!CreateDIB(navigationbutton[stateIndex], width, height))
        return FALSE;

    D2D1_COLOR_F fillColor = {}, arrowColor = {};
    switch (iStateId) 
    {
        case NAV_BB_NORMAL:
            arrowColor = g_IsSysThemeDarkMode ? MyD2D1Color(255, 255, 255) : MyD2D1Color(32, 32, 32);
            fillColor = MyD2D1Color(0, 0, 0, 0);
            break;
        case NAV_BB_HOT:
            fillColor = MyD2D1Color(32, 255, 255, 255);
            arrowColor = g_IsSysThemeDarkMode ? MyD2D1Color(200, 255, 255, 255) : MyD2D1Color(200, 32, 32, 32);
            break;
        case NAV_BB_PRESSED:
            fillColor = MyD2D1Color(16, 255, 255, 255);
            arrowColor = g_IsSysThemeDarkMode ?MyD2D1Color(200, 160, 160, 160) : MyD2D1Color(200, 96, 96, 96);
            break;
        case NAV_BB_DISABLED:
            arrowColor = MyD2D1Color(160, 64, 64, 64);
            fillColor = MyD2D1Color(0, 0, 0, 0);
            break;
    }

    D2D1_ROUNDED_RECT Rect = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
    RECT rc = { x, y, width, height};
    if (!DrawWithD2D(navigationbutton[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(fillColor);
        pRenderTarget->FillRoundedRectangle(&Rect, brush);

        brush->SetColor(arrowColor);
        if (iPartId == NAV_BACKBUTTON)
        {
            FLOAT centerY = height / 2.f;
            FLOAT tailLength = width / 2.5f;
            FLOAT tailStartX = width - (tailLength / 1.5f);
            FLOAT tailEndX = tailStartX - tailLength;

            FLOAT headSpand = tailLength * .5f;
            FLOAT headOffset = headSpand * 0.866f;

            pRenderTarget->DrawLine(
                D2D1::Point2F(tailStartX, centerY),
                D2D1::Point2F(tailEndX+1.5f, centerY),
                brush, 1.5f
            );
            
            pRenderTarget->DrawLine(
                D2D1::Point2F(tailEndX + headOffset, centerY + headOffset),
                D2D1::Point2F(tailEndX, centerY),
                brush, 1.5f
            );

            pRenderTarget->DrawLine(
                D2D1::Point2F(tailEndX + headOffset, centerY - headOffset),
                D2D1::Point2F(tailEndX, centerY),
                brush, 1.5f
            );  
        }
        else if (iPartId == NAV_FORWARDBUTTON)
        {
            FLOAT centerY = height / 2.f;
            FLOAT tailLength = width / 2.5f;
            FLOAT tailStartX = tailLength / 1.5f;
            FLOAT tailEndX = tailStartX + tailLength;

            FLOAT headSpand = tailLength * .5f;
            FLOAT headOffset = headSpand * 0.866f;

            pRenderTarget->DrawLine(
                D2D1::Point2F(tailStartX, centerY),
                D2D1::Point2F(tailEndX-1.5f, centerY),
                brush, 1.5f
            );
            
            pRenderTarget->DrawLine(
                D2D1::Point2F(tailEndX - headOffset, centerY - headOffset),
                D2D1::Point2F(tailEndX, centerY),
                brush, 1.5f
            );

            pRenderTarget->DrawLine(
                D2D1::Point2F(tailEndX - headOffset, centerY + headOffset),
                D2D1::Point2F(tailEndX, centerY),
                brush, 2.f
            );  
        }
        else if (iPartId == NAV_MENUBUTTON)
        {
            FLOAT centerX = width / 2.f;
            FLOAT centerY = height / 2.f;

            FLOAT arrowLength = std::min(width, height) * 0.33f;
            // 60 degree angle
            FLOAT dx = arrowLength * 0.866f;
            FLOAT dy = arrowLength * 0.5f;

            D2D1_POINT_2F ptTip   = D2D1::Point2F(centerX, centerY + dy);
            D2D1_POINT_2F ptLeft  = D2D1::Point2F(centerX - dx, centerY - dy);
            D2D1_POINT_2F ptRight = D2D1::Point2F(centerX + dx, centerY - dy);

            pRenderTarget->DrawLine(ptLeft, ptTip, brush, 2.f);
            pRenderTarget->DrawLine(ptRight, ptTip, brush, 2.f);
        }
    })) {
        DeleteHDC(navigationbutton[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintToolbarButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != TP_BUTTON && iPartId != TP_DROPDOWNBUTTON && iPartId != TP_SPLITBUTTON))
        return FALSE;
    if (iStateId == TS_NORMAL || iStateId == TS_DISABLED || iStateId == TS_NEARHOT) return FALSE;

    INT index = (iStateId == TS_HOTCHECKED) ? 0 : (iStateId == TS_PRESSED) ? 1 : (iStateId == TS_CHECKED) ? 2 : 3;

    return g_themeCache.DrawCached(
        g_themeCache.toolbarbutton, index,
        [&]() { return g_themeCache.CacheToolbarButton(iStateId, index); },
        hdc, pRect, 9, 9, 8, 8);
}

BOOL CThemeCache::CacheToolbarButton(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT width = 18, height = 18;

    if (!CreateDIB(toolbarbutton[stateIndex], width, height))
        return FALSE;

    D2D1_COLOR_F fillColor = (iStateId == TS_HOT || iStateId == TS_OTHERSIDEHOT) ? MyD2D1Color(96, 144, 144, 144) :
                             (iStateId == TS_PRESSED || iStateId == TS_CHECKED) ? MyD2D1Color(64, 144, 144, 144) : MyD2D1Color(80, 144, 144, 144);
    D2D1_ROUNDED_RECT Rect = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
    RECT rc = { 0, 0, width, height};

    if (!DrawWithD2D(toolbarbutton[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* fillBrush) {
        fillBrush->SetColor(fillColor);
        pRenderTarget->FillRoundedRectangle(&Rect, fillBrush);

        if (iStateId == TS_HOTCHECKED || iStateId == TS_CHECKED)
        {
            FLOAT pillOffset = width * 0.2f;
            fillBrush->SetColor(IsAccentColorPossibleD2D(105, 205, 255, SystemAccentColorLight2));
            pRenderTarget->DrawLine(D2D1::Point2F(pillOffset, height-1), D2D1::Point2F(width - pillOffset, height-1), fillBrush, 2.0f);
        }
    })) {
        DeleteHDC(toolbarbutton[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintToolbarSplitDropDown(HDC hdc, INT iPartId,  INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || iPartId != TP_SPLITBUTTONDROPDOWN)
        return FALSE;
    
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT width = RECTWIDTH(pRect), height = RECTHEIGHT(pRect);

    D2D1_COLOR_F fillColor = (iStateId == TS_HOT || iStateId == TS_HOTCHECKED || iStateId == TS_OTHERSIDEHOT) ? MyD2D1Color(96, 144, 144, 144) : 
                             (iStateId == TS_PRESSED || iStateId == TS_CHECKED) ? MyD2D1Color(64, 144, 144, 144) : MyD2D1Color(0, 0, 0, 0);

    D2D1_ROUNDED_RECT Rect = D2D1::RoundedRect(D2D1::RectF(1.f, 0.f, (FLOAT)width, (FLOAT)height),cornerRadius, cornerRadius);
    FLOAT centerX = width/2.f + 1;
    FLOAT centerY = height/2.f;

    FLOAT arrowLen = width * .25f;
    FLOAT dx = arrowLen * 0.707f;

    return DrawWithD2D(hdc, pRect, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(fillColor);
        pRenderTarget->FillRoundedRectangle(&Rect, brush);
        if (iStateId == TS_DISABLED) 
            brush->SetColor(MyD2D1Color(64, 64, 64));
        else
            brush->SetColor(g_IsSysThemeDarkMode ? MyD2D1Color(255, 255, 255) : MyD2D1Color(0, 0, 0));

        if (iStateId == TS_PRESSED) {
            pRenderTarget->DrawLine(D2D1::Point2F(centerX , centerY + arrowLen/2.f), D2D1::Point2F(centerX - dx , centerY - arrowLen/2.f), brush, scale * 1.5f);
            pRenderTarget->DrawLine(D2D1::Point2F(centerX , centerY + arrowLen/2.f), D2D1::Point2F(centerX + dx, centerY - arrowLen/2.f), brush, scale * 1.5f);
        }
        else {
            pRenderTarget->DrawLine(D2D1::Point2F(centerX + arrowLen/2.f, centerY), D2D1::Point2F(centerX - arrowLen/2.f, centerY - dx), brush, scale * 1.5f);
            pRenderTarget->DrawLine(D2D1::Point2F(centerX + arrowLen/2.f, centerY), D2D1::Point2F(centerX - arrowLen/2.f, centerY + dx), brush, scale * 1.5f);
        }
    });
}

BOOL PaintAddressBand(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || iPartId != 1)
        return FALSE;
    INT index = iStateId - 1;

    return g_themeCache.DrawCached(
        g_themeCache.addressband, index,
        [&]() { return g_themeCache.CacheAddressBand(iStateId, index); },
        hdc, pRect, 12, 12, 11, 11);
}

BOOL CThemeCache::CacheAddressBand(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 5.f * scale;
    INT width = 24, height = 24;

    if (!CreateDIB(addressband[stateIndex], width, height))
        return FALSE;

    D2D1_COLOR_F fillColor = {}, borderColor = {};
    switch (iStateId) 
    {
        case 1:
            fillColor = MyD2D1Color(48, 96, 96, 96);
            borderColor = MyD2D1Color(64, 255, 255, 255);
            break;
        case 2:
            fillColor = MyD2D1Color(96, 96, 96, 96);
            borderColor = MyD2D1Color(64, 255, 255, 255);
            break;
        case 3:
            fillColor = MyD2D1Color(24, 96, 96, 96);
            borderColor = MyD2D1Color(64, 255, 255, 255);
            break;
        case 4:
            fillColor = g_IsSysThemeDarkMode ? MyD2D1Color(0, 0, 0) : MyD2D1Color(255, 255, 255);
            borderColor = IsAccentColorPossibleD2D(105, 205, 255, SystemAccentColorLight2);
            break;
    }
    D2D1_ROUNDED_RECT Rect = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(addressband[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* fillBrush) {
        fillBrush->SetColor(fillColor);
        pRenderTarget->FillRoundedRectangle(&Rect, fillBrush);
        fillBrush->SetColor(borderColor);
        pRenderTarget->DrawLine(D2D1::Point2F(cornerRadius/2, height-.5f), D2D1::Point2F(width-cornerRadius/2, height-.5f), fillBrush);
        pRenderTarget->DrawLine(D2D1::Point2F(cornerRadius/2 - 1.5f, height-1.5f), D2D1::Point2F(width - cornerRadius/2 + 1.5f, height-1.5f), fillBrush);
    })) {
        DeleteHDC(addressband[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintMenu(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    // Part:14 (Win10) - Part:27 (Win11)
    if (!g_d2dFactory || (iPartId != 27 && iPartId != MENU_POPUPITEM && iPartId != MENU_BARITEM && iPartId != MENU_POPUPSEPARATOR))
        return FALSE;
    if ((iPartId == 27 || iPartId == MENU_POPUPITEM) && iStateId != 2) return FALSE;
    if ((iPartId == MENU_BARITEM) && 
        (iStateId == MBI_NORMAL || iStateId == MBI_DISABLED || iStateId == MBI_DISABLEDPUSHED)) return FALSE;

    INT index = (iPartId == MENU_POPUPSEPARATOR) ? 0 : (iPartId == 27 || iPartId == MENU_POPUPITEM) ? 1 : (iPartId == MENU_BARITEM && iStateId == MBI_PUSHED) ?  3 : 2;

    if (iPartId != MENU_POPUPSEPARATOR)
        return g_themeCache.DrawCached(
            g_themeCache.menuitem, index,
            [&]() { return g_themeCache.CacheMenuItem(iPartId, iStateId, index); },
            hdc, pRect, 9, 9, 8, 8);
    return g_themeCache.DrawCached(
        g_themeCache.menuitem, index,
        [&]() { return g_themeCache.CacheMenuItem(iPartId, iStateId, index); },
        hdc, pRect, 1, 5, 0, 0);
}

BOOL CThemeCache::CacheMenuItem(INT iPartId, INT iStateId, INT indexState)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT width = 18, height = 18;

    if (iPartId == MENU_POPUPSEPARATOR) {
        width = 1;
        height = 5;
    }

    if (!CreateDIB(menuitem[indexState], width, height))
        return FALSE;

    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(menuitem[indexState].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        if (iPartId == MENU_POPUPITEM || iPartId == 27)
        {
            D2D1_ROUNDED_RECT Rect = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
            brush->SetColor(IsAccentColorPossibleD2D(0, 160, 255, SystemAccentColorLight1));
            pRenderTarget->FillRoundedRectangle(&Rect, brush);
        }
        else if (iPartId == MENU_POPUPSEPARATOR) {
            brush->SetColor((g_IsSysThemeDarkMode) ? MyD2D1Color(96, 255, 255, 255) : MyD2D1Color(64, 0, 0, 0));
            pRenderTarget->DrawLine({0, (FLOAT)height/2}, {(FLOAT)width, (FLOAT)height/2}, brush);
        }
        else {
            D2D1_COLOR_F fillColor = (iStateId == MBI_PUSHED) ? MyD2D1Color(64, 144, 144, 144) : MyD2D1Color(128, 96, 96, 96);
            D2D1_ROUNDED_RECT Rect = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
            brush->SetColor(fillColor);
            pRenderTarget->FillRoundedRectangle(&Rect, brush);
        }
    })) {
        DeleteHDC(menuitem[indexState]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintDragDrop(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || iPartId != DD_IMAGEBG)
        return FALSE;

    return g_themeCache.DrawCached(
        g_themeCache.dragdrop, 0,
        []() { return g_themeCache.CacheDragDrop(); },
        hdc, pRect);
}

BOOL CThemeCache::CacheDragDrop()
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 108, height = 108;
    FLOAT cornerRadius = 4.f * scale;

    if (!CreateDIB(dragdrop[0], width, height))
        return FALSE;

    D2D1_ROUNDED_RECT roundedRect = { D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius};
    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(dragdrop[0].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(MyD2D1Color(128, 96, 96, 96));
        pRenderTarget->FillRoundedRectangle(&roundedRect, brush);
    })) {
        DeleteHDC(dragdrop[0]);
        return FALSE;
    }
    return TRUE;
}

BOOL PaintSpinArrowGlyph(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory)
        return FALSE;

    INT width = RECTWIDTH(pRect);
    INT height = RECTHEIGHT(pRect);

    D2D1_COLOR_F arrowColor =
        (iStateId == UPS_HOT)      ? MyD2D1Color(255, 255, 255) :
        (iStateId == UPS_PRESSED)  ? MyD2D1Color(128, 128, 128)  :
        (iStateId == UPS_DISABLED) ? MyD2D1Color(64, 64, 64)  :
                                     MyD2D1Color(192, 192, 192);

    FLOAT centerX = width / 2.f;
    FLOAT centerY = height / 2.f;
    FLOAT arrowLength = (iPartId == SPNP_UP || iPartId == SPNP_DOWN) ? std::min(width, height) * 0.5f
                        : std::min(width, height) * 0.3f;
    FLOAT dx = arrowLength * 0.866f;
    FLOAT dy = arrowLength * .5f;

    D2D1_POINT_2F ptTip{}, ptLeft{}, ptRight{};

    if (iPartId == SPNP_UP) {
        ptTip   = { centerX,      centerY - dy };
        ptLeft  = { centerX - dx, centerY + dy };
        ptRight = { centerX + dx, centerY + dy };
    }
    else if (iPartId == SPNP_DOWN) {
        ptTip   = {centerX, centerY + dy};
        ptLeft  = {centerX - dx, centerY - dy};
        ptRight = {centerX + dx, centerY - dy};
    }
    else if (iPartId == SPNP_DOWNHORZ)
    {
        ptTip   = { centerX - dy, centerY };
        ptLeft  = { centerX + dy, centerY - dx };
        ptRight = { centerX + dy, centerY + dx };
    }
    else if (iPartId == SPNP_UPHORZ)
    {
        ptTip   = { centerX + dy, centerY };
        ptLeft  = { centerX - dy, centerY - dx };
        ptRight = { centerX - dy, centerY + dx };
    }

    return DrawWithD2D(hdc, pRect, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* arrowBrush) {
        arrowBrush->SetColor(arrowColor);
        pRenderTarget->DrawLine(ptLeft, ptTip, arrowBrush, 1.5f);
        pRenderTarget->DrawLine(ptRight, ptTip, arrowBrush, 1.5f);
    });
}

BOOL PaintSpin(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory)
        return FALSE;

    INT index = (iStateId == UPS_HOT) ? 1 : (iStateId == UPS_PRESSED) ? 2
            : (iStateId == UPS_DISABLED) ? 3 : 0;

    index = (iPartId == SPNP_DOWNHORZ || iPartId == SPNP_UPHORZ) ? index + 4 : index;
    
    // Clean previous paintings
    PatBlt(hdc, pRect->left, pRect->top, RECTWIDTH(pRect), RECTHEIGHT(pRect), BLACKNESS);

    if (!g_themeCache.DrawCached(
            g_themeCache.spin, index,
            [&]() { return g_themeCache.CacheSpinButton(iPartId, iStateId, index); },
            hdc, pRect, 6, 5, 6, 5))
        return FALSE;

    // Custom glyphs aren't cached due to no image stretching, draw them at runtime
    if (PaintSpinArrowGlyph(hdc, iPartId, iStateId, pRect))
        return TRUE;
    else {
        // Erase any previous custom drawing
        PatBlt(hdc, pRect->left, pRect->top, RECTWIDTH(pRect), RECTHEIGHT(pRect), BLACKNESS);
        return FALSE;
    }
}

BOOL CThemeCache::CacheSpinButton(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 12, height = 12;
    FLOAT cornerRadius = 2.f * scale;

    if (!CreateDIB(spin[stateIndex], width, height))
        return FALSE;

    D2D1_ROUNDED_RECT roundedRect = {{0.f, 0.f, (FLOAT)width, (FLOAT)height}, cornerRadius, cornerRadius};
    D2D1_RECT_F Rect = {0.f, 0.f, (FLOAT)width, (FLOAT)height};

    D2D1_COLOR_F fillColor =
        (iStateId == UPS_HOT)      ? MyD2D1Color(128, 96, 96, 96) :
        (iStateId == UPS_PRESSED)  ? MyD2D1Color(180, 60, 60, 60)  :
        (iStateId == UPS_DISABLED) ? MyD2D1Color(160, 0, 0, 0)  :
                                     MyD2D1Color(96, 80, 80, 80);

    RECT rc = { 0, 0, width, height};
    if (!DrawWithD2D(spin[stateIndex].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* fillBrush) {
        fillBrush->SetColor(fillColor);
        if (iPartId == SPNP_UP || iPartId == SPNP_DOWN)
            pRenderTarget->FillRectangle(&Rect, fillBrush);
        else
            pRenderTarget->FillRoundedRectangle(&roundedRect, fillBrush);
    })) {
        DeleteHDC(spin[stateIndex]);
        return FALSE;
    }
    return TRUE;
}

HRESULT WINAPI HookedDrawThemeBackground(
    HTHEME hTheme,
    HDC hdc,
    INT iPartId,
    INT iStateId,
    LPCRECT pRect,
    LPCRECT pClipRect)
{       
    ThemeClass themeClass = GetThemeClassId(hTheme);

    switch (themeClass)
    {
        case ThemeClass::ScrollBar:
            if (PaintScroll(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintScrollBarArrows(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Button:
            if (PaintPushButton(hdc, iPartId, iStateId, pRect, pClipRect))
                return S_OK;
            if (PaintRadioButton(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintCheckBox(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintCommandLink(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintCommandLinkGlyph(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (iPartId == BP_GROUPBOX)
            {
                ScopedTheme hThemeGroupBox(WindowFromDC(hdc), L"Button");
                if (hTheme == hThemeGroupBox && PaintGroupBox(hdc, iPartId, iStateId, pRect, pClipRect))
                    return S_OK;
            }
            break;

        case ThemeClass::Tab:
            if (PaintTab(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::ComboBox:
            // The Win32 address bar uses both the "Combobox" and "ComboBox" theme classes along with other classes
            // ComboBox is used when the address bar is selected, while combobox is used when the drop-down window is open
            if (SanitizeAddressCombobox(hTheme, hdc, iPartId, iStateId))
                return S_OK;
            if (PaintDropDownArrow(hdc, iPartId, iStateId, pRect, TRUE))
                return S_OK;
            break;

        case ThemeClass::Combobox:
            if (PaintCombobox(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintDropDownArrow(hdc, iPartId, iStateId, pRect, FALSE))
                return S_OK;
            break;

        case ThemeClass::Listbox:
            if (PaintListBox(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Edit:
            if (PaintEditBox(hTheme, hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::TrackBar:
            if (PaintTrackbar(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintTrackbarThumb(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintTrackBarPointedThumb(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Progress:
        {
            // The exported GetThemeClass function does not provide
            // full string of theme class names of derived theme classes
            // Use the OpenThemeData API instead.
            ScopedTheme hThemeProgress(WindowFromDC(hdc), L"Indeterminate::Progress");
            if (hTheme == hThemeProgress)
            {
                if (PaintIndeterminateProgressBar(hdc, iPartId, iStateId, pRect))
                    return S_OK;
            }
            else if (PaintProgressBar(hdc, iPartId, iStateId, pRect)) 
            {
                return S_OK;
            }
            break;
        }

        case ThemeClass::ListView:
            if (PaintListView(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::TreeView:
            if (PaintTreeViewButton(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintTreeViewGlyph(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Header:
            if (PaintHeader(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Navigation:
            if (PaintNavigationButton(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Toolbar:
            if (iPartId == TP_SPLITBUTTONDROPDOWN)
            {
                ScopedTheme hThemeToolbar(WindowFromDC(hdc), L"BB::Toolbar");
                if (hThemeToolbar && PaintToolbarSplitDropDown(hdc, iPartId, iStateId, pRect))
                    return S_OK;
            }
            if (PaintToolbarButton(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::AddressBand:
        case ThemeClass::SearchBox:
            if (PaintAddressBand(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Menu:
            if (PaintMenu(hdc, iPartId, iStateId, pRect))
                return S_OK;
            // Force menu white glyphs
            if (iPartId <= MENU_SYSTEMRESTORE && iPartId >= MENU_SYSTEMCLOSE && g_IsSysThemeDarkMode) {
                ScopedTheme hThemeMenu(WindowFromDC(hdc), L"DarkMode::Menu");
                if (hThemeMenu)
                    return DrawThemeBackground_orig(hThemeMenu, hdc, iPartId, iStateId, pRect, pClipRect);
            }
            break;

        case ThemeClass::DragDrop:
            if (PaintDragDrop(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Spin:
            if (PaintSpin(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        default:
            break;
    }

    HRESULT hr = DrawThemeBackground_orig(hTheme, hdc, iPartId, iStateId, pRect, pClipRect);
    
    if ((themeClass == ThemeClass::Rebar && (iPartId == RP_BAND || iPartId == RP_BACKGROUND) && iStateId == 0)
        || (themeClass == ThemeClass::Header && (iPartId == THEMECLS_COMMONPROPS_PART || (iPartId == HP_HEADERITEM && (iStateId == HIS_NORMAL || iStateId == HIS_SORTEDNORMAL || iStateId == HIS_ICONNORMAL))))
        || (themeClass == ThemeClass::TaskDialog && iPartId == TDLG_FOOTNOTEPANE && iStateId == 0)
        || (themeClass == ThemeClass::Tab && iPartId == TABP_PANE)
        || (themeClass == ThemeClass::Status && iPartId == THEMECLS_COMMONPROPS_PART)
        || (themeClass == ThemeClass::Tooltip && (iPartId == TTP_STANDARD || iPartId == TTP_BALLOON || iPartId == TTP_BALLOONSTEM)))
    {
        FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return S_OK;
    }
    if (themeClass == ThemeClass::Menu && (iPartId == MENU_BARBACKGROUND || iPartId == MENU_BARITEM))
    {
        RECT clipRect{*pRect};
        if (pClipRect)
            IntersectRect(&clipRect, pRect, pClipRect);
        FillRect(hdc, &clipRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return S_OK;
    }
    if (themeClass == ThemeClass::Menu && (iPartId == MENU_POPUPBACKGROUND || iPartId == MENU_POPUPBORDERS || iPartId == MENU_POPUPGUTTER || 
        iPartId == MENU_POPUPCHECKBACKGROUND || ((iPartId == MENU_POPUPITEM || iPartId == 27) && iStateId != MPI_HOT)))
    {
        RECT clipRect{*pRect};
        if (pClipRect)
            IntersectRect(&clipRect, pRect, pClipRect);
        if (g_settings.FlyoutsEffects)
            FillRect(hdc, &clipRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        else if (g_settings.FillBg) {
            COLORREF prevClr = SetDCBrushColor(hdc, RGB(32, 32, 32));
            FillRect(hdc, &clipRect, (HBRUSH)GetStockObject(DC_BRUSH));
            SetDCBrushColor(hdc, prevClr);
        }
        return S_OK;
    }
    if (themeClass == ThemeClass::Toolbar && iPartId == THEMECLS_COMMONPROPS_PART) {
        ScopedTheme hThemeToolbar(WindowFromDC(hdc), L"Placesbar::Toolbar");
        if (hThemeToolbar) {
            FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
            return S_OK;
        }
    }
    return hr;
}

HRESULT WINAPI HookedDrawThemeBackgroundEx(
    HTHEME hTheme,
    HDC hdc,
    INT iPartId,
    INT iStateId,
    LPCRECT pRect,
    const DTBGOPTS* pOptions)
{    
    ThemeClass themeClass = GetThemeClassId(hTheme);

    switch (themeClass)
    {
        case ThemeClass::ScrollBar:
            if (PaintScroll(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintScrollBarArrows(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::ListView:
            if (PaintListView(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Edit:
            if (PaintEditBox(hTheme, hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Button:
        {
            RECT rcClip = *pRect;
            if(pOptions && pOptions->dwFlags & DTBG_CLIPRECT)
                rcClip = pOptions->rcClip;
            if (PaintPushButton(hdc, iPartId, iStateId, pRect, &rcClip))
                return S_OK;
            if (PaintRadioButton(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintCheckBox(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintCommandLink(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintCommandLinkGlyph(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;
        }

        case ThemeClass::ItemsView:
            if (PaintItemsView(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Header:
            if (PaintHeader(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::PreviewPane:
            if (PaintPreviewPaneSeparator(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        case ThemeClass::Progress:
        {
            ScopedTheme hThemeProgress(WindowFromDC(hdc), L"Indeterminate::Progress");
            if (hTheme == hThemeProgress)
            {
                if (PaintIndeterminateProgressBar(hdc, iPartId, iStateId, pRect))
                    return S_OK;
            }
            else if (PaintProgressBar(hdc, iPartId, iStateId, pRect)) 
            {
                return S_OK;
            }
            break;
        }

        case ThemeClass::CommandModule:
            if (PaintModuleButton(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintModuleSplitButton(hdc, iPartId, iStateId, pRect))
                return S_OK;
            if (PaintModuleLocation(hdc, iPartId, iStateId, pRect))
                return S_OK;
            break;

        default:
            break;
    }

    HRESULT hr = DrawThemeBackgroundEx_orig(hTheme, hdc, iPartId, iStateId, pRect, pOptions);

    if ((themeClass == ThemeClass::Rebar && (iPartId == RP_BAND || iPartId == RP_BACKGROUND) && iStateId == 0) 
        || (themeClass == ThemeClass::TreeView && iPartId == THEMECLS_COMMONPROPS_PART))
    {
        return S_OK;    
    }
    if ((themeClass == ThemeClass::PreviewPane && iPartId == 1)
        || (themeClass == ThemeClass::Header && iPartId == THEMECLS_COMMONPROPS_PART)
        || (themeClass == ThemeClass::CommandModule && iPartId == 1 && iStateId == 0)
        || (themeClass == ThemeClass::TaskDialog && (iPartId == TDLG_CONTENTPANE || iPartId == TDLG_FOOTNOTESEPARATOR ||  iPartId == TDLG_FOOTNOTEPANE || iPartId == TDLG_SECONDARYPANEL) && iStateId == 0)
        || (themeClass == ThemeClass::TaskDialog && iPartId == TDLG_PRIMARYPANEL)
        || (themeClass == ThemeClass::AeroWizard && (iPartId == AW_TITLEBAR || iPartId == AW_HEADERAREA || iPartId == AW_CONTENTAREA || iPartId == AW_COMMANDAREA))
        || (themeClass == ThemeClass::CommonItemsDialog && iPartId == 1)
        || (themeClass == ThemeClass::ControlPanel && (iPartId == CPANEL_CONTENTPANE || iPartId == CPANEL_CONTENTPANELINE || iPartId == CPANEL_BANNERAREA || iPartId == CPANEL_LARGECOMMANDAREA || iPartId == CPANEL_SMALLCOMMANDAREA)))
    {
        FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return S_OK;
    }
    return hr;
}

// Remove white rect below menubar (e.g. seen in mmc.exe)
HRESULT WINAPI HookedDrawThemeEdge(HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId, const RECT *pDestRect, UINT uEdge, UINT uFlags, RECT *pContentRect)
{
    if (iPartId == RP_BAND && GetThemeClassId(hTheme) == ThemeClass::Rebar) {
        FillRect(hdc, pContentRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return S_OK;
    }

    return DrawThemeEdge_orig(hTheme, hdc, iPartId, iStateId, pDestRect, uEdge, uFlags, pContentRect);
}

HRESULT WINAPI HookedGetThemeMargins(HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId, INT iPropId, RECT* prc, MARGINS *pMargins)
{
    auto ret = GetThemeMargins_orig(hTheme, hdc, iPartId, iStateId, iPropId, prc, pMargins);

    if (iPropId != TMT_CONTENTMARGINS && iPropId != TMT_CAPTIONMARGINS && iPropId != TMT_SIZINGMARGINS && iPropId != 10000)
        return ret;

    switch (GetThemeClassId(hTheme))
    {
        case ThemeClass::Tooltip:
            if (iPartId == TTP_STANDARD) {
                if (iPropId == TMT_CONTENTMARGINS)
                    *pMargins = {8, 8, 8, 8};
                else if (iPropId == TMT_CAPTIONMARGINS)
                    *pMargins = {10, 10, 10, 10};
            }
            break;

        case ThemeClass::Menu:
            if (iPartId == MENU_POPUPITEM || iPartId == 27 || iPartId == 26) 
            {
                if (iPropId == TMT_CONTENTMARGINS)
                    *pMargins = {2, 2, 4, 4};
                else if (iPropId == TMT_SIZINGMARGINS)
                    *pMargins = {10, 10, 10, 10};
                else if (iPropId == 10000)
                    *pMargins = {0, 0, 4, 4};
            }
            else if (iPartId == MENU_BARITEM && iPropId == 10000) {
                *pMargins = {9, 9, 3, 3};
            }
            break;

        case ThemeClass::Edit:
            if (iPropId == TMT_SIZINGMARGINS)
                *pMargins = {8, 8, 8, 8};
            break;

        default:
            break;
    }
    
    return ret;
}

HRESULT WINAPI HookedGetThemeFont (HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId, INT iPropId, LOGFONTW* pFont)
{
    auto hr = GetThemeFont_orig(hTheme, hdc, iPartId, iStateId, iPropId, pFont);
    if (iPropId != TMT_FONT)
        return hr;

    switch (GetThemeClassId(hTheme))
    {
        case ThemeClass::Menu:
            // Return if it's not the original font
            if (wcscmp(pFont->lfFaceName, L"Segoe UI") != 0)
                return hr;
            wcscpy_s(pFont->lfFaceName, LF_FACESIZE, L"Segoe UI Variable Small");
            pFont->lfHeight = -13;
            pFont->lfWeight = 400;
            pFont->lfQuality = CLEARTYPE_QUALITY;
            pFont->lfPitchAndFamily = DEFAULT_PITCH;
            break;

        case ThemeClass::ControlPanelStyle:
            if (iPartId == CPANEL_TITLE) {
                wcscpy_s(pFont->lfFaceName, LF_FACESIZE, L"Segoe UI Variable Display Semib");
                pFont->lfHeight = -24;
            }
            break;

        default:
            break;
    }
    return hr;
}

//https://github.com/ALTaleX531/TranslucentFlyouts/blob/master/TFMain/EffectHelper.hpp
// Required for flyouts with DWM SYSTEMBACKDROP effects
VOID TriggerWindowNCRendering(HWND hwnd)
{
    // NOTICE WINDOWS THAT WE HAVE ACTIVATED THE WINDOW
    DefWindowProcW(hwnd, WM_NCACTIVATE, TRUE, 0);
    //SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_DRAWFRAME | SWP_NOACTIVATE);
}

VOID DwmMakeWindowTransparent(HWND hwnd)
{
    DWM_BLURBEHIND bb{ DWM_BB_ENABLE | DWM_BB_BLURREGION | DWM_BB_TRANSITIONONMAXIMIZED, TRUE, CreateRectRgn(0, 0, -1, -1), TRUE };
    DwmEnableBlurBehindWindow(hwnd, &bb);
    DeleteObject(bb.hRgnBlur);
}

VOID EnableBlurBehind(HWND hWnd)
{
    // Does not interfere with the Windows Terminal, GameBar overlay
    WCHAR cls[256];
    int clsLen = GetWindowClassBuf(hWnd, cls);
    if (clsLen == 0 || (wcscmp(cls, L"CASCADIA_HOSTING_WINDOW_CLASS") != 0 && wcscmp(cls, L"ApplicationFrameWindow") != 0))
    {
        ACCENT_POLICY accentPolicy = {};
        WINCOMPATTRDATA winCompositionAttrib = {};
        DWM_BLURBEHIND dwmBlurBehindData = { };

        dwmBlurBehindData.fEnable = TRUE;
        dwmBlurBehindData.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION | DWM_BB_TRANSITIONONMAXIMIZED;
        // Blurs window client area
        HRGN hRgn = CreateRectRgn(0, 0, -1, -1);
        dwmBlurBehindData.hRgnBlur = hRgn;
        dwmBlurBehindData.fTransitionOnMaximized = TRUE;

        DwmEnableBlurBehindWindow(hWnd, &dwmBlurBehindData);
        DeleteObject(hRgn);

        accentPolicy.AccentState = ACCENT_STATE_ENABLE_ACRYLICBLURBEHIND;
        accentPolicy.GradientColor = g_settings.AccentBlurBehindClr;

        winCompositionAttrib.Attrib = WCA_ACCENT_POLICY;
        winCompositionAttrib.pvData = &accentPolicy;
        winCompositionAttrib.cbData = sizeof(accentPolicy);

        if (SetWindowCompositionAttribute)
            SetWindowCompositionAttribute(hWnd, &winCompositionAttrib);    
    }
}

static LRESULT WINAPI HookedDefWindowProcW(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{    
    if (msg == WM_SETTINGCHANGE) 
    {
        // System theme change
        if (lParam && wcscmp((LPCWSTR)lParam, L"ImmersiveColorSet") == 0) 
        {
            // Fetch the actual current theme file path from registry
            std::wstring currentTheme = GetCurrentWindowsThemePath();

            AcquireSRWLockExclusive(&g_ThemeChangeLock);

            COLORREF crAccent = (g_settings.AccentColorize) ? GetAccentColor() : g_settings.AccentColor;

            if (currentTheme != g_LastThemePath || g_settings.AccentColor != crAccent) 
            {
                g_LastThemePath = currentTheme; 

                // Process the theme change
                g_themeCache.ClearCache();
                if (ShouldSystemUseDarkMode)
                    g_IsSysThemeDarkMode = ShouldSystemUseDarkMode();
                g_AccentPalette.LoadAccentPalette();
                
                if (g_settings.AccentColorize)
                    g_settings.AccentColor = crAccent;

                if (g_settings.SetSystemColors)
                    ColorizeSysColors();

                AcquireSRWLockExclusive(&g_SysColorsLock);
                for (HBRUSH& brush : g_themeCachedCustomSysColorBrushes) {
                    if (brush) { 
                        DeleteObject(brush); brush = nullptr; 
                    }
                }
                ReleaseSRWLockExclusive(&g_SysColorsLock);
            }
            
            ReleaseSRWLockExclusive(&g_ThemeChangeLock);
        }
    }   

    if (msg == WM_NCPAINT && IsWindowClass(hWnd, L"ViewControlClass")) {
        UINT borderType = DWMWCP_ROUND;
        DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &borderType, sizeof(UINT));
    }
    return DefWindowProc_orig(hWnd, msg, wParam, lParam);
}

VOID HandleEffects(HWND hWnd)
{
    BOOL isFlyoutWindow = isWindowFlyout(hWnd);

    if (g_IsSysThemeDarkMode) 
        DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &ENABLE, sizeof(UINT));

    if(g_settings.BgType == g_settings.AccentBlurBehind)
        EnableBlurBehind(hWnd);
    else if (g_settings.BgType > g_settings.AccentBlurBehind)
    {
        if (isFlyoutWindow) {
            DwmMakeWindowTransparent(hWnd);
            TriggerWindowNCRendering(hWnd);
        }
        DwmSetWindowAttribute(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &g_settings.BgType, sizeof(UINT));
    }

    if (!isFlyoutWindow && g_settings.BgType != g_settings.Default) {
        MARGINS margins = {-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(hWnd, &margins);
    }
    
    if (isFlyoutWindow) {
        UINT borderType = DWMWCP_ROUND;
        DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &borderType, sizeof(UINT));
    }
    
    return;
}

VOID NewWindowShown(HWND hWnd) 
{
    if(!IsWindowEligible(hWnd))
        return;        
    //else
        //Wh_Log(L"Eligible window: %p", hWnd);
    HandleEffects(hWnd);
}

VOID DwmExpandFrameIntoClientAreaHook() {
    WindhawkUtils::SetFunctionHook(DwmExtendFrameIntoClientArea, HookedDwmExtendFrameIntoClientArea, &DwmExtendFrameIntoClientArea_orig);
}

VOID DwmSetWindowAttributeHook() {
    WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute, HookedDwmSetWindowAttribute, &DwmSetWindowAttribute_orig); 
}

HRESULT WINAPI HookedGetThemeTransitionDuration(HTHEME hTheme, INT iPartId, INT iStateIdFrom, INT iStateIdTo, INT iPropId, DWORD *pdwDuration)
{
    auto hr = GetThemeTransitionDuration_orig(hTheme, iPartId, iStateIdFrom, iStateIdTo, iPropId, pdwDuration);
    if ((((iPartId == SBP_ARROWBTN || iPartId == SBP_THUMBBTNHORZ || iPartId == SBP_THUMBBTNVERT) && iStateIdTo == SCRBS_NORMAL)
         || (iPartId == SBP_ARROWBTN && iStateIdFrom == SCRBS_HOT && iStateIdTo == SCRBS_HOVER))
        && GetThemeClassId(hTheme) == ThemeClass::ScrollBar)
    {
        *pdwDuration = 40;
    }
    
    return hr;
}

LRESULT (STDCALL *CThemeMenu_MenuKeyboardMsgProc_orig)(INT, WPARAM, LPARAM);
LRESULT STDCALL HookedCThemeMenu_MenuKeyboardMsgProc_orig(INT code, WPARAM wParam, LPARAM lParam)
{
    auto res = CThemeMenu_MenuKeyboardMsgProc_orig(code, wParam, lParam);

    #ifdef _WIN64
        INT archOffset = 1;
    #else
        INT archOffset = 2;
    #endif

    UINT msg = *reinterpret_cast<DWORD*>(lParam + 16 / archOffset);
    HWND hWnd = *reinterpret_cast<HWND*>(lParam + 24 / archOffset);

    if ((msg == WM_NCPAINT || msg == WM_PRINT) && IsWindowClass(hWnd, MENUPOPUP_CLASS))
        HandleEffects(hWnd);

    return res;
}

HRESULT (__fastcall *_GetBrushesForPart_orig)(HTHEME, INT, COLORREF, HBITMAP*, HBRUSH*);
HRESULT __fastcall Hooked_GetBrushesForPart(HTHEME hTheme, INT iPartId, COLORREF Color, HBITMAP *phBitmap, HBRUSH *phBrush)
{
    if ((iPartId == TABP_BODY || iPartId == TABP_AEROWIZARDBODY) && GetThemeClassId(hTheme) == ThemeClass::Tab) {
        if (!*phBrush || *phBrush != GetSysColorBrush(COLOR_WINDOW)) {
            *phBrush = GetSysColorBrush(COLOR_WINDOW);
            return S_OK;
        }
    }
    
    return _GetBrushesForPart_orig(hTheme, iPartId, Color, phBitmap, phBrush);
}

void (__fastcall *_BorderRect_orig)(HDC, COLORREF, LPRECT, INT, INT);
void __fastcall Hooked_BorderRect(HDC hdc, COLORREF color, LPRECT pRect, INT cxThickness, INT cyThickness)
{
    if (!pRect) return;

    auto BorderComposition = [&](RECT rcBorder)
    {
        BP_PAINTPARAMS params = { sizeof(BP_PAINTPARAMS) };
        params.dwFlags = BPPF_ERASE | BPPF_NOCLIP;
        HDC memDC = NULL;

        HPAINTBUFFER hpb = BeginBufferedPaint(hdc, &rcBorder, BPBF_TOPDOWNDIB, &params, &memDC);
        if (!hpb) {
            Wh_Log(L"Failed BeginBufferedPaint error:0x%08x", GetLastError());
            return _BorderRect_orig(hdc, color, pRect, cxThickness, cyThickness);
        }

        SetBkColor(memDC, color);
        ExtTextOutW(memDC, pRect->left, pRect->top, ETO_OPAQUE, pRect, NULL, NULL, NULL);
        BufferedPaintMakeOpaque(hpb, pRect);
        EndBufferedPaint(hpb, TRUE);
    };

    RECT rcBorder;
    // 1. Bottom Border
    rcBorder = *pRect;
    rcBorder.top = rcBorder.bottom - cyThickness;
    BorderComposition(rcBorder);

    // 2. Right Border
    rcBorder = *pRect;
    rcBorder.left = rcBorder.right - cxThickness;
    BorderComposition(rcBorder);

    // 3. Left Border
    rcBorder = *pRect;
    rcBorder.right = rcBorder.left + cxThickness;
    BorderComposition(rcBorder);

    // 4. Top Border
    rcBorder = *pRect;
    rcBorder.bottom = rcBorder.top + cyThickness;
    BorderComposition(rcBorder);

    return;
}

VOID UxThemeHooks(BOOL isFlyoutEffectEnabled)
{
    WindhawkUtils::SYMBOL_HOOK uxtheme_dll_hooks[] =
    {   
        // Inlined symbol in ARM64 system, avoid hooking.
        #ifdef _M_ARM64
        #else
            {
                {
                    #ifdef _WIN64
                        L"void __cdecl _BorderRect(struct HDC__ *,unsigned long,struct tagRECT const *,int,int)"
                    #else
                        L"void __stdcall _BorderRect(struct HDC__ *,unsigned long,struct tagRECT const *,int,int)"
                    #endif
                },
                &_BorderRect_orig,
                Hooked_BorderRect,
                FALSE
            },
        #endif
        {
            {
                #ifdef _WIN64
                    L"long __cdecl _GetBrushesForPart(void *,int,int,struct HBITMAP__ * *,struct HBRUSH__ * *)"
                #else
                    L"long __stdcall _GetBrushesForPart(void *,int,int,struct HBITMAP__ * *,struct HBRUSH__ * *)"
                #endif
            },
            &_GetBrushesForPart_orig,
            Hooked_GetBrushesForPart,
            FALSE
        },
        
        {
            {
                #ifdef _WIN64
                    L"protected: static __int64 __cdecl CThemeMenu::MenuKeyboardMsgProc(int,unsigned __int64,__int64)"
                #else
                    L"protected: static long __stdcall CThemeMenu::MenuKeyboardMsgProc(int,unsigned int,long)"
                #endif
            },
            &CThemeMenu_MenuKeyboardMsgProc_orig,
            HookedCThemeMenu_MenuKeyboardMsgProc_orig,
            FALSE
        },
    };

    HMODULE hUxTheme = LoadLibraryEx(L"uxtheme.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hUxTheme) {
        Wh_Log(L"Failed to load uxtheme.dll");
        return;
    }

    // If flyout effects setting isn't enabled hook to all symbols except the last one -> CThemeMenu::MenuKeyboardMsgProc
    if (!WindhawkUtils::HookSymbols(hUxTheme, uxtheme_dll_hooks, !isFlyoutEffectEnabled ? ARRAYSIZE(uxtheme_dll_hooks) - 1 : ARRAYSIZE(uxtheme_dll_hooks))) {
        Wh_Log(L"Failed to hook one or more symbol functions in uxtheme.dll");
        return;
    }
}

VOID RestoreWindowCustomizations(HWND hWnd)
{
    if(!IsWindowEligible(hWnd))
        return;

    ACCENT_POLICY accentPolicy = {};
    WINCOMPATTRDATA winCompositionAttrib = {};
    DWM_BLURBEHIND dwmBlurBehindData = {};

    // Disabling AccentBlurBehind temp workaround
    dwmBlurBehindData.fEnable = FALSE;
    dwmBlurBehindData.dwFlags = DWM_BB_ENABLE;
    DwmEnableBlurBehindWindow(hWnd, &dwmBlurBehindData);

    accentPolicy.AccentState = ACCENT_STATE_DISABLED;

    winCompositionAttrib.Attrib = WCA_ACCENT_POLICY;
    winCompositionAttrib.pvData = &accentPolicy;
    winCompositionAttrib.cbData = sizeof(accentPolicy);

    if (SetWindowCompositionAttribute)
        SetWindowCompositionAttribute(hWnd, &winCompositionAttrib);
    
    DWM_SYSTEMBACKDROP_TYPE backdrop = DWMSBT_NONE;
    DwmSetWindowAttribute(hWnd, DWMWA_SYSTEMBACKDROP_TYPE , &backdrop, sizeof(UINT));

    // Manually restore frame extension
    if(!(g_settings.BgType != g_settings.Default && IsWindowClass(hWnd, L"TaskManagerWindow")))
    {
        MARGINS margins = { 0, 0, 0, 0 };
        DwmExtendFrameIntoClientArea(hWnd, &margins);
    }
}

BOOL CALLBACK EnumWindowsProc(HWND hWnd, LPARAM lParam) 
{
    DWORD dwProcessId = 0;
    // Pass console window, it might be called from other processes like Clink:https://github.com/chrisant996/clink
    if ((!GetWindowThreadProcessId(hWnd, &dwProcessId) || dwProcessId != GetCurrentProcessId()) && !IsWindowClass(hWnd, L"ConsoleWindowClass")) 
        return TRUE;
    else
    {
        HWND hParentWnd = GetAncestor(hWnd, GA_PARENT);
        if (hParentWnd && hParentWnd != GetDesktopWindow())
            return TRUE;
        else if(g_settings.Unload)
            RestoreWindowCustomizations(hWnd);
        else
            NewWindowShown(hWnd);
    }
    return TRUE;
}

VOID ApplyForExistingWindows()
{
    EnumWindows(EnumWindowsProc, 0);
}

COLORREF GetColorSetting(LPCWSTR hexColor) 
{
    if (!hexColor)
        return DWMWA_COLOR_NONE;
    else 
    {
        size_t len = wcslen(hexColor);
        if (len != 6 && len != 8)
        {
            Wh_Log(L"[ERROR] Invalid color length");
            return FALSE;
        }
        
        auto hexToByte = [](WCHAR c) -> INT {
            if (c >= L'0' && c <= L'9') return c - L'0';
            if (c >= L'A' && c <= L'F') return 10 + (c - L'A');
            if (c >= L'a' && c <= L'f') return 10 + (c - L'a');
            return -1;
        };

        BYTE alpha = 0x00;
        BYTE rgb[3] = { 0 };

        if (len == 8) 
        {
            alpha = 0XFF;
            INT alphaHigh = hexToByte(hexColor[0]);
            INT alphaLow  = hexToByte(hexColor[1]);
            if (alphaHigh < 0 || alphaLow < 0)
                return FALSE;
            alpha = (alphaHigh << 4) | alphaLow;
            hexColor += 2;
        }

        for (INT i = 0; i < 3; ++i) 
        {
            INT high = hexToByte(hexColor[i * 2]);
            INT low  = hexToByte(hexColor[i * 2 + 1]);
            if (high < 0 || low < 0)
                return FALSE;
            rgb[i] = (high << 4) | low;
        }

        return (alpha << 24) | (rgb[2] << 16) | (rgb[1] << 8) | rgb[0];
    }
}

// ---------------------------------------------------------------------------------------------
// User32.dll internal operations in most cases use the gpsi pointer (global pointer shared info) in order to fetch useful attributes about the system session
// one of them being the system color buffer, gpsi pointing to offest 4568 to system COLORREFs and offset 4696 to system BRUSHES
//
// Kernel operations (e.g. win32kfull.sys) use: W32GetUserSessionState() + offset (<20016> as of Win11 26200.8655) + <System color offset>
//
// System color offsets:
//
//     -System colors-                      -System brushes-
//
// 4568: COLOR_SCROLLBAR                4696: COLOR_SCROLLBAR
// 4572: COLOR_BACKGROUND               4704: COLOR_BACKGROUND
// 4576: COLOR_ACTIVECAPTION            4712: COLOR_ACTIVECAPTION
// 4580: COLOR_INACTIVECAPTION          4720: COLOR_INACTIVECAPTION
// 4584: COLOR_MENU                     4728: COLOR_MENU
// 4588: COLOR_WINDOW                   4736: COLOR_WINDOW
// 4592: COLOR_WINDOWFRAME              4744: COLOR_WINDOWFRAME
// 4596: COLOR_MENUTEXT                 4752: COLOR_MENUTEXT
// 4600: COLOR_WINDOWTEXT               4760: COLOR_WINDOWTEXT
// 4604: COLOR_CAPTIONTEXT              4768: COLOR_CAPTIONTEXT
// 4608: COLOR_ACTIVEBORDER             4776: COLOR_ACTIVEBORDER
// 4612: COLOR_INACTIVEBORDER           4784: COLOR_INACTIVEBORDER
// 4616: COLOR_APPWORKSPACE             4792: COLOR_APPWORKSPACE
// 4620: COLOR_HIGHLIGHT                4800: COLOR_HIGHLIGHT
// 4624: COLOR_HIGHLIGHTTEXT            4808: COLOR_HIGHLIGHTTEXT
// 4628: COLOR_BTNFACE                  4816: COLOR_BTNFACE
// 4632: COLOR_BTNSHADOW                4824: COLOR_BTNSHADOW
// 4636: COLOR_GRAYTEXT                 4832: COLOR_GRAYTEXT
// 4640: COLOR_BTNTEXT                  4840: COLOR_BTNTEXT
// 4644: COLOR_INACTIVECAPTIONTEXT      4848: COLOR_INACTIVECAPTIONTEXT
// 4648: COLOR_BTNHIGHLIGHT             4856: COLOR_BTNHIGHLIGHT
// 4652: COLOR_3DDKSHADOW               4864: COLOR_3DDKSHADOW
// 4656: COLOR_3DLIGHT                  4872: COLOR_3DLIGHT
// 4660: COLOR_INFOTEXT                 4880: COLOR_INFOTEXT
// 4664: COLOR_INFOBK                   4888: COLOR_INFOBK
// 4668: COLOR_HOTLIGHT                 4896: COLOR_HOTLIGHT
// 4672: COLOR_GRADIENTACTIVECAPTION    4904: COLOR_GRADIENTACTIVECAPTION
// 4676: COLOR_GRADIENTACTIVECAPTION    4912: COLOR_GRADIENTACTIVECAPTION
// 4680: COLOR_MENUHIGHLIGHT            4920: COLOR_MENUHIGHLIGHT
// 4688: COLOR_MENUBAR                  4928: COLOR_MENUBAR
// ---------------------------------------------------------------------------------------------

// Replace the gpsi pointer inside user32 internal symbols with SysColor APIs (GetSysColor()/GetSysColorBrush())
LRESULT MyRealDefWindowProcWorker(UINT msg, WPARAM wParam)
{
    COLORREF sysColorBk = 0;
    COLORREF sysColorTxt = 0;
    HBRUSH sysBrush = nullptr;
    if (msg == WM_CTLCOLOR || msg == WM_CTLCOLOREDIT || msg == WM_CTLCOLORLISTBOX)
    {
        sysColorBk = GetSysColor(COLOR_WINDOW);                                 // Default: *gpsi + 4588 (COLOR_WINDOW)
        sysColorTxt = g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0); // Default: *gpsi + 4600 (COLOR_WINDOWTEXT)
        sysBrush = GetSysColorBrush(COLOR_WINDOW);                              // Default: *gpsi + 4736 (COLOR_WINDOW)
    }
    else if (msg == WM_CTLCOLORMSGBOX || msg == WM_CTLCOLORDLG || msg == WM_CTLCOLORSTATIC)
    {
        sysColorBk = GetSysColor(COLOR_BTNFACE);                                // Default: *gpsi + 4628 (COLOR_BTNTEXT)
        sysColorTxt = g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0); // Default: *gpsi + 4600 (COLOR_WINDOWTEXT)
        sysBrush = GetSysColorBrush(COLOR_BTNFACE);                             // Default: *gpsi + 4816 (COLOR_BTNTEXT)
    }
    else if (msg == WM_CTLCOLORBTN)
    {
        sysColorBk = GetSysColor(COLOR_BTNFACE);                                // Default: *gpsi + 4628 (COLOR_BTNTEXT)
        sysColorTxt = g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0); // Default: *gpsi + 4816 (COLOR_BTNTEXT)
        sysBrush = GetSysColorBrush(COLOR_BTNFACE);                             // Default: *gpsi + 4816 (COLOR_BTNTEXT)
    }
    else if (msg == WM_CTLCOLORSCROLLBAR)
    {
        sysColorBk = GetSysColor(COLOR_BTNHIGHLIGHT);                           // Default: *gpsi + 4648 (COLOR_BTNHIGHLIGHT)
        sysColorTxt = g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0); // Default: *gpsi + 4840 (COLOR_BTNTEXT)
        sysBrush = GetSysColorBrush(COLOR_BTNHIGHLIGHT);                        // Default: *gpsi + 4856 (COLOR_BTNHIGHLIGHT)
    }

    HDC hdc = reinterpret_cast<HDC>(wParam);

    SetTextColor(hdc, sysColorTxt);
    SetBkColor(hdc, sysColorBk);
    return reinterpret_cast<LRESULT>(sysBrush);
}

#ifdef _WIN64
    LRESULT (__fastcall *RealDefWindowProcWorker_orig)(struct tagWND*, UINT, WPARAM, LPARAM, UINT);
    LRESULT __fastcall HookedRealDefWindowProcWorker(struct tagWND* pwnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT flags)
    {
        switch (msg)
        {
            case WM_CTLCOLOR:
            case WM_CTLCOLORMSGBOX:
            case WM_CTLCOLOREDIT:
            case WM_CTLCOLORLISTBOX:
            case WM_CTLCOLORBTN:
            case WM_CTLCOLORDLG:
            case WM_CTLCOLORSCROLLBAR:
            case WM_CTLCOLORSTATIC:
            {
                LRESULT res = MyRealDefWindowProcWorker(msg, wParam);
                return res;
            }
        }

        return RealDefWindowProcWorker_orig(pwnd, msg, wParam, lParam, flags);
    }
#else
    LRESULT (__fastcall *RealDefWindowProcWorker_orig)(UINT, WPARAM, struct tagWND*, UINT, LPARAM, UINT);
    LRESULT __fastcall HookedRealDefWindowProcWorker(UINT msg, WPARAM wParam, struct tagWND* pwnd, UINT msg_dup, LPARAM lParam, UINT flags)
    {
        switch (msg)
        {
            case WM_CTLCOLOR:
            case WM_CTLCOLORMSGBOX:
            case WM_CTLCOLOREDIT:
            case WM_CTLCOLORLISTBOX:
            case WM_CTLCOLORBTN:
            case WM_CTLCOLORDLG:
            case WM_CTLCOLORSCROLLBAR:
            case WM_CTLCOLORSTATIC:
            {
                LRESULT res = MyRealDefWindowProcWorker(msg, wParam);
                return res;
            }
        }

        return RealDefWindowProcWorker_orig(msg, wParam, pwnd, msg_dup, lParam, flags);
    }
#endif

// Paints the background of message boxes
HBRUSH (STDCALL *MB_DlgProc_orig)(HWND, UINT, WPARAM, LPARAM);
HBRUSH STDCALL Hooked_MB_DlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_CTLCOLORDLG || msg == WM_CTLCOLORSTATIC)
        return GetSysColorBrush(COLOR_WINDOW); // Default: gpsi + 4736 (COLOR_WINDOW)
    return MB_DlgProc_orig(hwnd, msg, wParam, lParam);
}

// Paints the lower part of message boxes
void (THISCALL *DrawCommandRectangle_orig)(HWND);
void THISCALL Hooked_DrawCommandRectangle(HWND hWnd)
{
    PAINTSTRUCT ps{};
    HDC hdc = BeginPaint(hWnd, &ps);
    if (!hdc)
        return;

    // Get window or client rectangle
    RECT rc{};
    GetClientRect(hWnd, &rc);

    // Match USER behavior
    FillRect(hdc, &rc, GetSysColorBrush(COLOR_WINDOW));

    EndPaint(hWnd, &ps);
}

// Modifying the background and text color of the classic Win32 tooltip (e.g., the one that appears when hovering the pointer over title bar buttons) which uses the gpsi pointer.
// Additionally, enlarging the tooltip window and applying mod's effects.
void (__fastcall *RenderTooltip_orig)(HWND, HDC, HGDIOBJ*);
void __fastcall HookedRenderTooltip(HWND hWnd, HDC hdc, HGDIOBJ *a3)
{
    HGDIOBJ oldObj = SelectObject(hdc, a3[1]);
    
    LPCWCHAR lpString = reinterpret_cast<LPCWCHAR>(*a3);
    UINT cch = wcslen(lpString); 

    SIZE textSize;
    GetTextExtentPoint32W(hdc, lpString, static_cast<INT>(cch), &textSize);

    RECT clientRect {0};
    GetClientRect(hWnd, &clientRect);

    // Inflate tooltip window rect by x1.8
    if (clientRect.bottom < static_cast<LONG>(textSize.cy * 1.8)) 
    {
        RECT winRect {0};
        GetWindowRect(hWnd, &winRect);
        
        INT newWidth = static_cast<INT>((winRect.right - winRect.left) * 1.8);
        INT newHeight = static_cast<INT>((winRect.bottom - winRect.top) * 1.8);

        // Start with the X and Y coordinates the system originally gave it
        INT newX = winRect.left;
        INT newY = winRect.top;

        // Screen Edge Detection
        POINT cursorPos;
        GetCursorPos(&cursorPos);
        
        // Find out exactly which monitor the cursor is currently on
        HMONITOR hMonitor = MonitorFromPoint(cursorPos, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = { sizeof(mi) };
        GetMonitorInfoW(hMonitor, &mi);

        // Check if our new width pushes it past the right edge of this monitor
        if ((newX + newWidth) > mi.rcMonitor.right)
            // Shift X leftwards so the right edge of the tooltip matches the screen edge
            // (Subtracting an extra 2 pixels so it doesn't touch the absolute physical bezel)
            newX = mi.rcMonitor.right - newWidth - 2;

        // Optional bonus: Do the same check for the bottom edge, just in case
        if ((newY + newHeight) > mi.rcMonitor.bottom)
            newY = mi.rcMonitor.bottom - newHeight - 2;

        // Apply the new position and dimensions
        SetWindowPos(hWnd, NULL, newX, newY, newWidth, newHeight,
                     SWP_NOZORDER | SWP_NOACTIVATE
                     );
        
        GetClientRect(hWnd, &clientRect);
    }

    COLORREF oldTextClr = SetTextColor(hdc, g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0));  // Default: gpsi + 4660 (COLOR_WINDOWTEXT)
    COLORREF oldBkClr = SetBkColor(hdc, RGB(0, 0, 0));                                                  // Default: gpsi + 4888 (COLOR_INFOTEXT)

    INT textX = (clientRect.right - textSize.cx) / 2;
    INT textY = (clientRect.bottom - textSize.cy) / 2;
    
    if (textX < 0) textX = 2;
    if (textY < 0) textY = 1;

    ExtTextOutW(hdc, textX, textY, ETO_OPAQUE, &clientRect, lpString, cch, 0);
    
    SetTextColor(hdc, oldTextClr);
    SetBkColor(hdc, oldBkClr);
    SelectObject(hdc, oldObj);
    
    return;
}

VOID User32Hooks(BOOL areSysColorsApplied)
{
    WindhawkUtils::SYMBOL_HOOK user32_dll_hooks[] =
    {
        {
            {
                #ifdef _WIN64
                    L"__int64 __cdecl RealDefWindowProcWorker(struct tagWND *,unsigned int,unsigned __int64,__int64,unsigned long)"
                #else
                    L"long __stdcall RealDefWindowProcWorker(struct tagWND *,unsigned int,unsigned int,long,unsigned long)"
                #endif
            },
            &RealDefWindowProcWorker_orig,
            HookedRealDefWindowProcWorker,
            FALSE
        },
        {
            {
                #ifdef _WIN64
                    L"void __cdecl RenderTooltip(struct HWND__ *,struct HDC__ *,struct TooltipInfo *)"
                #else
                    L"void __stdcall RenderTooltip(struct HWND__ *,struct HDC__ *,struct TooltipInfo *)"
                #endif
            },
            &RenderTooltip_orig,
            HookedRenderTooltip,
            FALSE
        },
        {
            {
                #ifdef _WIN64
                    L"__int64 __cdecl MB_DlgProc(struct HWND__ *,unsigned int,unsigned __int64,__int64)"
                #else
                    L"int __stdcall MB_DlgProc(struct HWND__ *,unsigned int,unsigned int,long)"
                #endif

            },
            &MB_DlgProc_orig,
            Hooked_MB_DlgProc,
            FALSE
        },
        {
            {
                #ifdef _WIN64
                    L"void __cdecl DrawCommandRectangle(struct HWND__ *)"
                #else
                    L"void __stdcall DrawCommandRectangle(struct HWND__ *)"
                #endif

            },
            &DrawCommandRectangle_orig,
            Hooked_DrawCommandRectangle,
            FALSE
        }
    };

    HMODULE hUser32 = LoadLibraryEx(L"user32.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hUser32) {
        Wh_Log(L"Failed to load user32.dll");
        return;
    }

    // If SetSysColors API is executed then hook only the first two symbols of the array -> RealDefWindowProcWorker, RenderTooltip routines
    if (!WindhawkUtils::HookSymbols(hUser32, user32_dll_hooks, areSysColorsApplied ? 2 : ARRAYSIZE(user32_dll_hooks))) {
        Wh_Log(L"Failed to hook one or more symbol functions in user32.dll");
        return;
    }
}

// Change Desktop items text and shadow colors in light theme
int (__fastcall *DrawShadowTextEx_orig)(HDC, LPCWSTR, INT, LPRECT, UINT, COLORREF, COLORREF, INT, INT, BYTE, BOOL);
int __fastcall HookedDrawShadowTextEx(HDC hdc, LPCWSTR lpchText, INT cchText, LPRECT pRect, UINT uformat, 
                COLORREF crText, COLORREF crShadow, INT ixOffset, INT iyOffset, BYTE bAlpha, BOOL InitBufferPaintFlag)
{
    if (!g_IsSysThemeDarkMode && g_InsideExplorerProc) {
        crText = RGB(0, 0, 0);
        crShadow = RGB(255, 255, 255);
    }
    return DrawShadowTextEx_orig(hdc, lpchText, cchText, pRect, uformat, crText, crShadow, ixOffset, iyOffset, bAlpha, InitBufferPaintFlag);
}

void (__fastcall *SHThemeDrawText_orig)(void*, HDC, INT, INT, DTTOPTS*, LPCWSTR, LPRECT, INT, UINT, INT, __int64, COLORREF, COLORREF);
void __fastcall Hooked_SHThemeDrawText(void *hTheme, HDC hdc, INT iPartId, INT iStateId, DTTOPTS *pOptions, LPCWSTR lpString, LPRECT pRect, INT iLVGroupAlignFlag, UINT uFormat, INT a10, __int64 a11, COLORREF crText, COLORREF crBackground)
{
    if (!g_InsideTaskMgrProc)
        crText = g_IsSysThemeDarkMode && (crText & 0x00ffffff) <= RGB(96, 96, 96) ? RGB(255, 255, 255) : !g_IsSysThemeDarkMode ? RGB(0, 0, 0) : crText;

    SHThemeDrawText_orig(hTheme, hdc, iPartId, iStateId, pOptions, lpString, pRect, iLVGroupAlignFlag, uFormat, a10, a11, crText, crBackground);
    return;

}

// Alpha blend highlighted text rectangle
void (__fastcall *SHThemeFillTextRect_orig)(HDC, LPRECT, COLORREF, INT);
void __fastcall HookedSHThemeFillTextRect(HDC hDC, LPRECT lprc, COLORREF color, INT sysColorCode)
{
    if (color != GetSysColor(COLOR_HIGHLIGHT))
        return SHThemeFillTextRect_orig(hDC, lprc, color, sysColorCode);
    
    BP_PAINTPARAMS params = { sizeof(BP_PAINTPARAMS) };

    HDC memDC = nullptr;
    HPAINTBUFFER hpb = BeginBufferedPaint(hDC, lprc, BPBF_TOPDOWNDIB, &params, &memDC); 
    if (!hpb) {
        Wh_Log(L"Failed BeginBufferedPaint error:0x%08x", GetLastError());
        return SHThemeFillTextRect_orig(hDC, lprc, color, sysColorCode); 
    }

    SHThemeFillTextRect_orig(memDC, lprc, color, sysColorCode);

    BufferedPaintMakeOpaque(hpb, lprc);
    EndBufferedPaint(hpb, TRUE); 
}

// Alpha blend highlighted text rectangle
COLORREF (__fastcall *FillRectClr_orig)(HDC, LPRECT, COLORREF);
COLORREF __fastcall HookedFillRectClr(HDC hdc, LPRECT lprect, COLORREF color)
{
    if (color != GetSysColor(COLOR_HIGHLIGHT))
        return FillRectClr_orig(hdc, lprect, color);
        
    BP_PAINTPARAMS params = { sizeof(BP_PAINTPARAMS) };

    HDC memDC = nullptr;
    HPAINTBUFFER hpb = BeginBufferedPaint(hdc, lprect, BPBF_TOPDOWNDIB, &params, &memDC);
    if (!hpb) {
        Wh_Log(L"Failed BeginBufferedPaint error:0x%08x", GetLastError());
        return FillRectClr_orig(hdc, lprect, color);
    }

    HBRUSH highlightedBrush = GetSysColorBrush(COLOR_HIGHLIGHT);
    FillRect(memDC, lprect, highlightedBrush);

    BufferedPaintMakeOpaque(hpb, lprect);
    EndBufferedPaint(hpb, TRUE); 
    
    return color;
}

// As of Win11 26200.8655 - Listbox background fill color return COLOR_WINDOW system color
// We return white color so the black text inside listboxes are readable on system light theme.
HBRUSH (__fastcall *ListBox_GetBrush_orig)(struct tagLBIV*, HBRUSH*);
HBRUSH __fastcall HookedListBox_GetBrush(struct tagLBIV *a1, HBRUSH *hbr)
{   
    // Default return brush: GetSysColorBrush(COLOR_WINDOW)
    HBRUSH ret = g_IsSysThemeDarkMode ? ListBox_GetBrush_orig(a1, hbr) : (HBRUSH)GetStockObject(WHITE_BRUSH);
    return ret;
}

// As of Win11 26200.8655 - The ComboBox control (e.g., the Windows address bar) draws an internal rectangle using a brush with the COLOR_WINDOW system color.
// Since the custom COLOR_WINDOW is black, whereas the rest of the ComboBox control's background is intended to be drawn in white,
// we intervene to correct this behavior in light theme mode.
void (__fastcall *ComboEx_OnDrawItem_orig)(struct COMBOEX*, struct tagDRAWITEMSTRUCT*);
void __fastcall HookedComboEx_OnDrawItem(struct COMBOEX *a1, struct tagDRAWITEMSTRUCT *a2)
{
    if (!g_IsSysThemeDarkMode) 
    {
        InflateRect(&a2->rcItem, 1, 1);
        FillRect(a2->hDC, &a2->rcItem, (HBRUSH)GetStockObject(WHITE_BRUSH));
        InflateRect(&a2->rcItem, -1, -1);
    }
    ComboEx_OnDrawItem_orig(a1, a2);
    return;
}

VOID Comctl32Hooks()
{
    WindhawkUtils::SYMBOL_HOOK comctl32_dll_hooks[] =
    {   
        // 32-bit version contains complex color specification, avoid it.
        #ifdef _WIN64
        {
            {
                L"SHThemeDrawText"
            },
            &SHThemeDrawText_orig,
            Hooked_SHThemeDrawText,
            FALSE
        },
        #endif
        {
            {
                #ifdef _WIN64
                    L"DrawShadowTextEx"
                #else
                    L"_DrawShadowTextEx@44"
                #endif
            },
            &DrawShadowTextEx_orig,
            HookedDrawShadowTextEx,
            FALSE
        },
        // Symbols are inlined in ARM64, avoid hooking.
        #ifdef _M_ARM64
        #else
            // SHThemeFillTextRect available only to 64-bit version.
            // Color specification for the 32-bit version is implemented within SHThemeDrawText()
            // Color specification for the 64-bit version is implemented within SHThemeDrawText() -> SHThemeComputeTextColors()
            #ifdef _WIN64
            {
                {
                    L"SHThemeFillTextRect"
                },
                &SHThemeFillTextRect_orig,
                HookedSHThemeFillTextRect,
                FALSE
            },
            #endif
            {
                {
                    #ifdef _WIN64
                        L"FillRectClr"
                    #else
                        L"_FillRectClr@12"
                    #endif
                },
                &FillRectClr_orig,
                HookedFillRectClr,
                FALSE
            },
            {
                {
                    #ifdef _WIN64
                        L"struct HBRUSH__ * __cdecl ListBox_GetBrush(struct tagLBIV *,struct HBRUSH__ * *)"
                    #else
                        L"struct HBRUSH__ * __stdcall ListBox_GetBrush(struct tagLBIV *,struct HBRUSH__ * *)"
                    #endif
                },
                &ListBox_GetBrush_orig,
                HookedListBox_GetBrush,
                FALSE
            },
        #endif
        {
            {
                #ifdef _WIN64
                    L"void __cdecl ComboEx_OnDrawItem(struct COMBOEX *,struct tagDRAWITEMSTRUCT *)"
                #else
                    L"void __stdcall ComboEx_OnDrawItem(struct COMBOEX *,struct tagDRAWITEMSTRUCT *)"
                #endif
            },
            &ComboEx_OnDrawItem_orig,
            HookedComboEx_OnDrawItem,
            FALSE
        },           
    };

    HMODULE hComCtl32 = LoadComCtlModule();
    if (!hComCtl32) {
        Wh_Log(L"Failed to load comctl32.dll");
        return;
    }

    if (!WindhawkUtils::HookSymbols(hComCtl32, comctl32_dll_hooks, ARRAYSIZE(comctl32_dll_hooks))) {
        Wh_Log(L"Failed to hook one or more symbol functions in comctl32.dll");
        return;
    }
}

BOOL CThemeCache::CacheNavigationDivider()
{
    FLOAT x = 0, y = 0;
    FLOAT width = 2, height = 2;

    if(!CreateDIB(navigationdivider[0], width, height))
        return FALSE;

    RECT rc = {(INT)x, (INT)y, (INT)width, (INT)height};
    if (!DrawWithD2D(navigationdivider[0].hdc, &rc, [&](ID2D1DCRenderTarget* pRenderTarget, ID2D1SolidColorBrush* brush) {
        brush->SetColor(g_IsSysThemeDarkMode ? MyD2D1Color(96, 160, 160, 160) : MyD2D1Color(96, 0, 0, 0));
        // 0.5f makes stroke height 1px
        pRenderTarget->DrawLine(D2D1_POINT_2F(x, y + .5f), D2D1_POINT_2F(width, y + .5f), brush);
    })) {
        DeleteHDC(navigationdivider[0]);
        return FALSE;
    }
    return TRUE;
}

// Internal symbol returning Systreeview window handle
__int64 (THISCALL *CNscTree_GetWindowsDDT_orig)(class CNscTree*, HWND *, HWND *);

// Render custom D2D alpha blended navigation pane divider
void (THISCALL *CNscTree_DrawDivider_orig)(class CNscTree* , HDC, struct _TREEITEM*);
void THISCALL Hooked_CNscTree_DrawDivider(CNscTree *__this, HDC hdc, struct _TREEITEM *hTreeItem)
{
    auto Fallback = [&](LPCWSTR errorMessage = NULL) {
        if (errorMessage)
            Wh_Log(L"%s", errorMessage);
        CNscTree_DrawDivider_orig(__this, hdc, hTreeItem);
        return;
    };

    HWND hwndTreeView = nullptr;
    // CNscTree_GetWindowsDDT returns 0 if succeeded
    if (CNscTree_GetWindowsDDT_orig && CNscTree_GetWindowsDDT_orig(__this, &hwndTreeView, &hwndTreeView))
        return Fallback(L"Failed acquiring treeview window handle");
    
    RECT treeItemRect = {0};
    *reinterpret_cast<HTREEITEM*>(&treeItemRect) = (HTREEITEM)hTreeItem;
    
    if (!SendMessageW(hwndTreeView, TVM_GETITEMRECT, 0, (LPARAM)&treeItemRect))
        return Fallback();
    
    if (!g_d2dFactory)
        return Fallback();

    RECT lineRc = treeItemRect;
    INT middlePoint = RECTHEIGHT(&treeItemRect) / 4.f;
    lineRc.top = treeItemRect.top + middlePoint - 1;
    lineRc.bottom = treeItemRect.top + middlePoint + 1;
    lineRc.left = treeItemRect.left + RECTWIDTH(&treeItemRect) * 0.05f; // default horizontal bounds offset
    lineRc.right = treeItemRect.right - lineRc.left;

    if (!g_themeCache.DrawCached(
            g_themeCache.navigationdivider, 0,
            []() { return g_themeCache.CacheNavigationDivider(); },
            hdc, &lineRc, 1, 1, 0, 0))
        return Fallback();
    return;
}

VOID ExplorerFrameHooks()
{
    WindhawkUtils::SYMBOL_HOOK explorerframe_dll_hooks[] =
    {
        {
            {
                #ifdef _WIN64
                    L"private: void __cdecl CNscTree::DrawDivider(struct HDC__ *,struct _TREEITEM *)"
                #else
                    L"private: void __thiscall CNscTree::DrawDivider(struct HDC__ *,struct _TREEITEM *)"
                #endif
            },
            &CNscTree_DrawDivider_orig,
            Hooked_CNscTree_DrawDivider,
            FALSE
        },
        // We're getting only the symbol address.
        {
            {
                #ifdef _WIN64
                    L"public: virtual long __cdecl CNscTree::GetWindowsDDT(struct HWND__ * *,struct HWND__ * *)"
                #else
                    L"public: virtual long __thiscall CNscTree::GetWindowsDDT(struct HWND__ * *,struct HWND__ * *)"
                #endif
            },
            &CNscTree_GetWindowsDDT_orig,
            nullptr,
            FALSE
        },          
    };

    HMODULE hExplorerFrame = LoadLibraryEx(L"ExplorerFrame.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hExplorerFrame) {
        Wh_Log(L"Failed to load ExplorerFrame.dll");
        return;
    }

    if (!WindhawkUtils::HookSymbols(hExplorerFrame, explorerframe_dll_hooks, ARRAYSIZE(explorerframe_dll_hooks))) {
        Wh_Log(L"Failed to hook one or more symbol functions in ExplorerFrame.dll");
        return;
    }
}

// Branding images are painted using TransparentBlt() with white transparency mask.
// Paint everything except the image text into white in order to force transparency to the background.
void RecolorBrandingLogoBackground(HBITMAP hbm)
{
    if (!hbm) 
        return;

    BITMAP bm{};
    if (!GetObject(hbm, sizeof(bm), &bm)) 
        return;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       = bm.bmWidth;
    bmi.bmiHeader.biHeight      = bm.bmHeight;
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biBitCount    = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    HDC hdc = CreateCompatibleDC(nullptr);
    if (!hdc) 
        return;

    size_t pixels = static_cast<size_t>(bm.bmWidth) * bm.bmHeight;
    
    auto px = std::make_unique<COLORREF[]>(pixels);

    if (GetDIBits(hdc, hbm, 0, bm.bmHeight, px.get(), &bmi, DIB_RGB_COLORS))
    {
        // Check if the first pixel is RGB(240, 240, 240). If not, it's probably a custom image -> abort.
        if ((px[0] & 0x00FFFFFF) == 0x00F0F0F0)
        {
            // Target color to keep: RGB(0, 120, 212)
            constexpr COLORREF targetColor = 0x000078D4; 

            for (size_t i = 0; i < pixels; ++i)
            {
                if ((px[i] & 0x00FFFFFF) != targetColor)
                    px[i] = 0xFFFFFFFF; // Turn white
                else
                    px[i] = g_settings.AccentColorize ?
                            // bgr -> rgb 
                            (0xFF000000 | ((g_settings.AccentColor & 0x0000FF) << 16) | (g_settings.AccentColor & 0x00FF00) | ((g_settings.AccentColor & 0xFF0000) >> 16))
                            : px[i];
            }
            SetDIBits(hdc, hbm, 0, bm.bmHeight, px.get(), &bmi, DIB_RGB_COLORS);
        }
    }
    DeleteDC(hdc); 
}

// Intercept the windows branding logo image (e.g winver, shutdown dialog, regedit etc.)
// Winver loads the bitmap using LoadAboutBitmaps() routine, shutdown dialog using LoadBrandingBitmap().
HANDLE (STDCALL *BrandingLoadImage_orig)(LPCWSTR, UINT, UINT, INT, INT, UINT);
HANDLE STDCALL HookedBrandingLoadImage(LPCWSTR pszBrand, UINT uID, UINT type, INT cx, INT cy, UINT  fuLoad)
{   
    auto hImage = BrandingLoadImage_orig(pszBrand, uID, type, cx, cy, fuLoad);

    // The image resource is fetched from basebrd.dll resource image 121.
    if (!wcscmp(pszBrand, L"Basebrd") && uID == 121)
        RecolorBrandingLogoBackground(reinterpret_cast<HBITMAP>(hImage));
    return hImage;
}

VOID WinbrandHooks()
{
    WindhawkUtils::SYMBOL_HOOK winbrand_dll_hooks[] =
    {
        {
            {
                #ifdef _WIN64
                    L"BrandingLoadImage"
                #else
                    L"_BrandingLoadImage@24"
                #endif
            },
            &BrandingLoadImage_orig,
            HookedBrandingLoadImage,
            FALSE
        },
    };

    HMODULE hWinbrand = LoadLibraryEx(L"winbrand.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hWinbrand ) {
        Wh_Log(L"Failed to load winbrand.dll");
        return;
    }

    if (!WindhawkUtils::HookSymbols(hWinbrand , winbrand_dll_hooks, ARRAYSIZE(winbrand_dll_hooks))) {
        Wh_Log(L"Failed to hook one or more symbol functions in winbrand.dll");
        return;
    }
}

// Imitate the internal pseudohandle logic and replace gpsi pointer with GetSysColorBrush getter API.
BOOL WINAPI HookedFillRect(HDC hdc, LPCRECT lprc, HBRUSH hbr)
{    
    ULONG_PTR pseudoSystemBrush = (ULONG_PTR)hbr - 1;
    if (pseudoSystemBrush <= 30)
        return FillRect_orig(hdc, lprc, GetSysColorBrush((INT)pseudoSystemBrush));    

    return FillRect_orig(hdc, lprc, hbr);
}

// Paint the explorer dialogs bottom part background
BOOL (__fastcall *SetDarkThemeColors_orig)(void **, HDC);
BOOL __fastcall HookedSetDarkThemeColors(void **Brush, HDC hdc)
{
    SetBkColor(hdc, RGB(0, 0, 0));
    SetTextColor(hdc, g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0));
    //if ( !*Brush )
        *Brush = (void*)GetSysColorBrush(COLOR_WINDOW);
    return *Brush != nullptr;
}

// Paint the explorer dialogs editbox background
LRESULT (STDCALL *CFileNameComboBox_s_ComboBoxRootSubclass_orig)(HWND, UINT, HDC, LPARAM, UINT_PTR, DWORD_PTR);
LRESULT STDCALL HookedCFileNameComboBox_s_ComboBoxRootSubclass(HWND hWnd, UINT uMsg, HDC wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData)
{
    auto ret = CFileNameComboBox_s_ComboBoxRootSubclass_orig(hWnd, uMsg, wParam, lParam, uIdSubclass, dwRefData);

    // Intercept the paint messages
    if (uMsg != WM_CTLCOLOREDIT && uMsg != WM_CTLCOLORLISTBOX && uMsg != WM_CTLCOLORSTATIC) 
        return ret;
    
    HDC hdc = reinterpret_cast<HDC>(wParam);
    SetBkColor(hdc, RGB(0, 0, 0));
    SetTextColor(hdc, g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0));
    return reinterpret_cast<LRESULT>(GetSysColorBrush(COLOR_WINDOW));
}

// Paint the explorer dialogs editbox background
BOOL (STDCALL *CComboBoxExBase_OnWinEvent_orig)(class CComboBoxExBase *, HWND, UINT, HDC, LPARAM, LRESULT*);
BOOL STDCALL HookedCComboBoxExBase_OnWinEvent(class CComboBoxExBase *__this, HWND hWnd, UINT uMsg, HDC hdc, LPARAM lParam, LRESULT* pResult)
{
    auto ret = CComboBoxExBase_OnWinEvent_orig(__this, hWnd, uMsg, hdc, lParam, pResult);

    // Intercept the paint messages
    if (uMsg != WM_CTLCOLOREDIT && uMsg != WM_CTLCOLORLISTBOX && uMsg != WM_CTLCOLORSTATIC) 
        return ret;

    if (ret == false && pResult != nullptr && *pResult != 0) 
    {
        // C. Overwrite the original SetBkColor and SetTextColor
        SetBkColor(hdc, RGB(0, 0, 0));          // Black Background
        SetTextColor(hdc, g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0));  // White Text

        // D. Replace the original Dark Gray brush in the out-parameter with our Black Brush
        *pResult = reinterpret_cast<LRESULT>(GetSysColorBrush(COLOR_WINDOW));
    }
    return ret;
}

VOID Comdlg32Hooks()
{
    WindhawkUtils::SYMBOL_HOOK comdlg32_dll_hooks[] =
    {
        
        {
            {
                #ifdef _WIN64
                    L"bool __cdecl SetDarkThemeColors(class wil::unique_any_t<class wil::details::unique_storage<struct wil::details::resource_policy<struct HBRUSH__ *,int (__cdecl*)(void *),&int __cdecl DeleteObject(void *),struct wistd::integral_constant<unsigned __int64,0>,struct HBRUSH__ *,struct HBRUSH__ *,0,std::nullptr_t> > > &,struct HDC__ *)"
                #else
                    L"bool __stdcall SetDarkThemeColors(class wil::unique_any_t<class wil::details::unique_storage<struct wil::details::resource_policy<struct HBRUSH__ *,int (__stdcall*)(void *),&int __stdcall DeleteObject(void *),struct wistd::integral_constant<unsigned int,0>,struct HBRUSH__ *,struct HBRUSH__ *,0,std::nullptr_t> > > &,struct HDC__ *)"
                #endif
            },
            &SetDarkThemeColors_orig,
            HookedSetDarkThemeColors,
            FALSE
        },
        
        {
            {
                #ifdef _WIN64
                    L"private: static __int64 __cdecl CFileNameComboBox::s_ComboBoxRootSubclass(struct HWND__ *,unsigned int,unsigned __int64,__int64,unsigned __int64,unsigned __int64)"
                #else
                    L"private: static long __stdcall CFileNameComboBox::s_ComboBoxRootSubclass(struct HWND__ *,unsigned int,unsigned int,long,unsigned int,unsigned long)"
                #endif
            },
            &CFileNameComboBox_s_ComboBoxRootSubclass_orig,
            HookedCFileNameComboBox_s_ComboBoxRootSubclass,
            FALSE
        },
        
        {
            {
                #ifdef _WIN64
                    L"public: virtual long __cdecl CComboBoxExBase::OnWinEvent(struct HWND__ *,unsigned int,unsigned __int64,__int64,__int64 *)"
                #else
                    L"public: virtual long __stdcall CComboBoxExBase::OnWinEvent(struct HWND__ *,unsigned int,unsigned int,long,long *)"
                #endif
            },
            &CComboBoxExBase_OnWinEvent_orig,
            HookedCComboBoxExBase_OnWinEvent,
            FALSE
        },
        
    };

    HMODULE hComDlg32 = LoadLibraryEx(L"comdlg32.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hComDlg32 ) {
        Wh_Log(L"Failed to load comdlg32.dll");
        return;
    }

    if (!WindhawkUtils::HookSymbols(hComDlg32 , comdlg32_dll_hooks, ARRAYSIZE(comdlg32_dll_hooks))) {
        Wh_Log(L"Failed to hook one or more symbol functions in comdlg32.dll");
        return;
    }
}

VOID CustomRenderingHooks()
{
    InitDirect2D();
    #ifdef _WIN64
        CplDuiHook();
    #endif
    WindhawkUtils::SetFunctionHook(DefWindowProc, HookedDefWindowProcW, &DefWindowProc_orig);
    WindhawkUtils::SetFunctionHook(GetThemeColor, HookedGetColorTheme, &GetThemeColor_orig);   
    WindhawkUtils::SetFunctionHook(DrawThemeBackground, HookedDrawThemeBackground, &DrawThemeBackground_orig);
    WindhawkUtils::SetFunctionHook(DrawThemeBackgroundEx, HookedDrawThemeBackgroundEx, &DrawThemeBackgroundEx_orig);
    WindhawkUtils::SetFunctionHook(DrawThemeEdge, HookedDrawThemeEdge, &DrawThemeEdge_orig);
    ExplorerFrameHooks();
    Comctl32Hooks();
    if (g_IsSysThemeDarkMode)
        Comdlg32Hooks();
    WinbrandHooks();
    User32Hooks(g_settings.SetSystemColors);
    if (!g_settings.SetSystemColors) {
        WindhawkUtils::SetFunctionHook(FillRect, HookedFillRect, &FillRect_orig);
        WindhawkUtils::SetFunctionHook(GetSysColor, HookedGetSysColor, &GetSysColor_orig);
        WindhawkUtils::SetFunctionHook(GetSysColorBrush, HookedGetSysColorBrush, &GetSysColorBrush_orig);
    }
    if (DrawTextWithGlow)
        WindhawkUtils::SetFunctionHook(DrawTextWithGlow, HookedDrawTextWithGlow, &DrawTextWithGlow);
    WindhawkUtils::SetFunctionHook(DrawTextW, HookedDrawTextW, &DrawTextW_orig);
    WindhawkUtils::SetFunctionHook(ExtTextOutW, HookedExtTextOutW, &ExtTextOutW_orig);
    WindhawkUtils::SetFunctionHook(DrawThemeText, HookedDrawThemeText, &DrawThemeText_orig);
    WindhawkUtils::SetFunctionHook(DrawThemeTextEx, HookedDrawThemeTextEx, &DrawThemeTextEx_orig);
    UxThemeHooks(g_settings.FlyoutsEffects);
    if (g_settings.FlyoutsEffects)
        WindhawkUtils::SetFunctionHook(GetThemeMargins, HookedGetThemeMargins, &GetThemeMargins_orig);
    WindhawkUtils::SetFunctionHook(GetThemeTransitionDuration, HookedGetThemeTransitionDuration, &GetThemeTransitionDuration_orig);
    WindhawkUtils::SetFunctionHook(GetThemeFont, HookedGetThemeFont, &GetThemeFont_orig);
}

VOID ApplyHooks()
{
    if(g_settings.FillBg)
        CustomRenderingHooks();
    if (g_settings.BgType != g_settings.Default) {
        DwmSetWindowAttributeHook();
        DwmExpandFrameIntoClientAreaHook();
    }        
}

// Normalizes a path: flips slashes, trims trailing slashes, lowercases.
std::wstring NormalizeRule(std::wstring path) 
{
    if (path.empty()) return path;

    // 1. Normalize slashes
    for (auto& ch : path)
        if (ch == L'/') 
            ch = L'\\';

    // 2. Trim trailing slashes (now guaranteed to be backslashes)
    while (!path.empty() && path.back() == L'\\')
        path.pop_back();
    
    if (path.empty()) 
        return path;

    // 3. Lowercase
    LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_LOWERCASE, 
                  path.c_str(), (INT)path.length(), &path[0], (INT)path.length(), 
                  nullptr, nullptr, 0);

    return path;
}

struct CurrentProcessInfo {
    std::wstring fullPath;   // (e.g. c:\windows\system32\notepad.exe)
    std::wstring fileName;   // (e.g. notepad.exe)
    std::wstring directory;  // (e.g. c:\windows\system32)
};

CurrentProcessInfo GetCurrentProcessInfo() 
{
    WCHAR modulePath[MAX_PATH];
    GetModuleFileNameW(nullptr, modulePath, MAX_PATH);

    CurrentProcessInfo info;
    info.fullPath = modulePath;

    // FIX 1: Strip Windows long path prefix if present, otherwise string matches fail
    if (info.fullPath.find(L"\\\\?\\") == 0) {
        info.fullPath.erase(0, 4);
    }

    // FIX 2: Process paths can occasionally contain forward slashes depending on launch method.
    for (auto& ch : info.fullPath) {
        if (ch == L'/') ch = L'\\';
    }

    // Lowercase the main string once
    LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_LOWERCASE, 
                  info.fullPath.c_str(), (INT)info.fullPath.length(), 
                  &info.fullPath[0], (INT)info.fullPath.length(), 
                  nullptr, nullptr, 0);

    // Extract substrings cleanly 
    size_t pos = info.fullPath.find_last_of(L'\\');
    if (pos != std::wstring::npos) {
        info.fileName = info.fullPath.substr(pos + 1);
        info.directory = info.fullPath.substr(0, pos);
    } else {
        info.fileName = info.fullPath;
        info.directory = L""; 
    }

    return info;
}

bool MatchesProcessRule(const std::wstring& rawEntry, const CurrentProcessInfo& proc) 
{
    std::wstring entry = NormalizeRule(rawEntry);
    if (entry.empty()) return false;

    // Exact full path or directory match
    if (entry == proc.fullPath || entry == proc.directory)
        return true;

    // Bare name, e.g. "mspaint.exe"
    if (entry.find(L'\\') == std::wstring::npos) {
        return entry == proc.fileName;
    }

    // FIX 3: Subfolder match. Use .find() == 0 for a bulletproof "starts_with" check.
    std::wstring prefix = entry + L"\\";
    if (proc.fullPath.find(prefix) == 0)
        return true;

    return false;
}

VOID LoadWindowProcessRules(const CurrentProcessInfo& currProc)
{

    for (INT i = 0;; i++) 
    {
        auto program = WindhawkUtils::StringSetting(Wh_GetStringSetting(L"RuledPrograms[%d].target", i));
        
        if (!*program)
            break; 

        if (MatchesProcessRule(program.get(), currProc))
        {
            g_settings.FillBg = Wh_GetIntSetting(L"RuledPrograms[%d].RenderingMod.ThemeBackground", i);
            
            BOOL globalSetting_CustomTheme = Wh_GetIntSetting(L"RenderingMod.ThemeBackground");
            if (!globalSetting_CustomTheme)
                GenerateTextAlphaGammaLUT();
            
            g_settings.AccentColorize = Wh_GetIntSetting(L"RuledPrograms[%d].RenderingMod.AccentColorControls", i);
            if (g_settings.AccentColorize)
                g_settings.AccentColor = GetAccentColor();
            
            BOOL globalSetting_SetSysColorAPI = Wh_GetIntSetting(L"RenderingMod.Syscolors");

            // Reset system colors to default values if the system color setting is disabled for the specific ruled process
            if (!g_settings.FillBg && globalSetting_SetSysColorAPI)
                g_DefaultSysColors = TRUE;
            
            // Hook all necessary APIs to restore system colors when SetSysColors API has been executed by the mod
            if (g_DefaultSysColors) {
                WindhawkUtils::SetFunctionHook(GetSysColor, HookedGetSysColor, &GetSysColor_orig);
                WindhawkUtils::SetFunctionHook(GetSysColorBrush, HookedGetSysColorBrush, &GetSysColorBrush_orig);               
                WindhawkUtils::SetFunctionHook(FillRect, HookedFillRect, &FillRect_orig);
                User32Hooks(g_settings.SetSystemColors);
            }   

            auto strStyle = WindhawkUtils::StringSetting(Wh_GetStringSetting(L"RuledPrograms[%d].BackgroundEffects.type", i));
            if (0 == wcscmp(strStyle, L"acrylicblur"))
                g_settings.BgType = g_settings.AccentBlurBehind;
            else if (0 == wcscmp(strStyle, L"acrylicsystem"))
                g_settings.BgType = g_settings.AcrylicSystemBackdrop;
            else if (0 == wcscmp(strStyle, L"mica"))
                g_settings.BgType = g_settings.Mica;
            else if (0 == wcscmp(strStyle, L"mica_tabbed"))
                g_settings.BgType = g_settings.MicaAlt;
            else 
                g_settings.BgType = g_settings.Default;

            g_settings.AccentBlurBehindClr = GetColorSetting(WindhawkUtils::StringSetting(Wh_GetStringSetting(L"RuledPrograms[%d].BackgroundEffects.AccentBlurBehind", i)));
            
            break;
        }
    }
}

VOID LoadSettings(const CurrentProcessInfo& currProc)
{
    g_settings.AccentColorize = Wh_GetIntSetting(L"RenderingMod.AccentColorControls");
    if (g_settings.AccentColorize)
       g_settings.AccentColor = GetAccentColor();

    g_settings.FillBg = Wh_GetIntSetting(L"RenderingMod.ThemeBackground");
    if (g_settings.FillBg)
        GenerateTextAlphaGammaLUT();
    
    g_settings.SetSystemColors = Wh_GetIntSetting(L"RenderingMod.Syscolors");
    // SetSysColors API available only in theme customization
    if (g_settings.SetSystemColors && g_settings.FillBg)
        ColorizeSysColors();
    
    auto strStyle = WindhawkUtils::StringSetting(Wh_GetStringSetting(L"BackgroundEffects.type"));
    if (0 == wcscmp(strStyle, L"acrylicblur"))
        g_settings.BgType = g_settings.AccentBlurBehind;
    else if (0 == wcscmp(strStyle, L"acrylicsystem"))
        g_settings.BgType = g_settings.AcrylicSystemBackdrop;
    else if (0 == wcscmp(strStyle, L"mica"))
        g_settings.BgType = g_settings.Mica;
    else if (0 == wcscmp(strStyle, L"mica_tabbed"))
        g_settings.BgType = g_settings.MicaAlt;
    else 
        g_settings.BgType = g_settings.Default;
    
    g_settings.AccentBlurBehindClr = GetColorSetting(WindhawkUtils::StringSetting(Wh_GetStringSetting(L"BackgroundEffects.AccentBlurBehind")));

    g_settings.FlyoutsEffects = Wh_GetIntSetting(L"FlyoutsEffects");
        
    LoadWindowProcessRules(currProc);
    
    ApplyHooks();
}

BOOL Wh_ModInit(VOID) 
{
    g_Dpi = GetDpiFromMonitor();
    if (HMODULE hUxTheme = GetModuleHandleW(L"uxtheme.dll")) {
        DrawTextWithGlow = (pDrawTextWithGlow)GetProcAddress(hUxTheme, MAKEINTRESOURCEA(126));
        ShouldSystemUseDarkMode = (pShouldSystemUseDarkMode)GetProcAddress(hUxTheme, MAKEINTRESOURCEA(138));
    }
    if (ShouldSystemUseDarkMode)
        g_IsSysThemeDarkMode = ShouldSystemUseDarkMode();
    if (HMODULE hUser32 = GetModuleHandleW(L"user32.dll")) {
        SetWindowCompositionAttribute = (pSetWindowCompositionAttribute)GetProcAddress(hUser32, "SetWindowCompositionAttribute");
    }
    g_LastThemePath = GetCurrentWindowsThemePath();
    g_AccentPalette.Init();

    CurrentProcessInfo currProc = GetCurrentProcessInfo();
    g_InsideExplorerProc = (currProc.fileName == L"explorer.exe");
    if (g_InsideExplorerProc)
        g_explorerStylerNoBackgroundEffectAtom = AddAtom(L"WindhawkFileExplorerStylerNoBackgroundEffect");
    g_InsideTaskMgrProc = (currProc.fileName == L"taskmgr.exe");

    LoadSettings(currProc);

    HMODULE hModule = GetModuleHandle(L"win32u.dll");
    if (!hModule) 
        return FALSE;
        
    NtUserCreateWindowEx_t pNtUserCreateWindowEx = (NtUserCreateWindowEx_t)GetProcAddress(hModule, "NtUserCreateWindowEx");
    if (!pNtUserCreateWindowEx)
        return FALSE;
    
    WindhawkUtils::SetFunctionHook(pNtUserCreateWindowEx, HookedNtUserCreateWindowEx, &NtUserCreateWindowEx_Original);
    
    return TRUE;
}

VOID Wh_ModAfterInit() 
{
    #ifdef _WIN64
        const size_t OFFSET_SAME_TEB_FLAGS = 0x17EE;
    #else
        const size_t OFFSET_SAME_TEB_FLAGS = 0x0FCA;
    #endif
    BOOL isInitialThread = *(USHORT*)((BYTE*)NtCurrentTeb() + OFFSET_SAME_TEB_FLAGS) & 0x0400;
    if (!isInitialThread)
        ApplyForExistingWindows();
}

VOID Wh_ModUninit(VOID) 
{
    if (g_explorerStylerNoBackgroundEffectAtom)
        DeleteAtom(g_explorerStylerNoBackgroundEffectAtom);
     
    g_settings.Unload = TRUE;
    g_themeCache.ClearCache();
    ReleaseDirect2D();
    
    if (g_settings.SetSystemColors)
        RevertSysColors();

    AcquireSRWLockExclusive(&g_SysColorsLock);
    for (size_t i = 0; i < g_themeCachedDefaultSysColorBrushes.size(); i++) {
        HBRUSH& brushCustom = g_themeCachedCustomSysColorBrushes[i];
        HBRUSH& brushDefault = g_themeCachedDefaultSysColorBrushes[i];
        if (brushCustom) { 
            DeleteObject(brushCustom); 
            brushCustom = nullptr; 
        }
        if (brushDefault) { 
            DeleteObject(brushDefault); 
            brushDefault = nullptr; 
        }
    }
    ReleaseSRWLockExclusive(&g_SysColorsLock);

    ApplyForExistingWindows();
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) 
{
    *bReload = TRUE;
    return TRUE;
}

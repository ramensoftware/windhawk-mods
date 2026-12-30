// ==WindhawkMod==
// @id              translucent-windows-plus
// @name            Translucent Windows Plus
// @description     Fork of Translucent Windows by Undisputed00x with a clear File Explorer tab strip, a translucent Task Manager, effects that stay on without focus and readable dark mode text. Improved by Claude Opus 5.6
// @version         1.11.2
// @author          kurox313
// @github          https://github.com/kurox313
// @include         *
// @include         consent.exe
// @exclude         Skydive.exe
// @exclude         RadeonSoftware.exe
// @exclude         AMDRSServ.exe
// @exclude         NVIDIA Overlay.exe
// @exclude         GameBar.exe
// @exclude         GameBarFTServer.exe
// @exclude         gameoverlayui.exe
// @exclude         gameoverlayui64.exe
// @exclude         RTSS.exe
// @exclude         Overwolf.exe
// @exclude         OverwolfBrowser.exe
// @exclude         Twinkle Tray.exe
// @compilerOptions -ldwmapi -luxtheme -lcomctl32 -lgdi32 -ld2d1 -lmsimg32 -lshcore -lversion -lole32 -loleaut32 -lruntimeobject -lwindowscodecs -ldelayimp -Wl,--delayload=ole32.dll,--delayload=oleaut32.dll -ffp-exception-behavior=maytrap
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Translucent Windows Plus

A fork of [Translucent Windows](https://windhawk.net/mods/translucent-windows) 1.8.2 by
[Undisputed00x](https://github.com/Undisputed00x), who wrote the original mod.

> 🤖 **Improved by Claude Opus 5.6.** The changes listed below were written by Claude, Anthropic's AI model,
> at the request of the person who published this fork. The original author isn't involved in this fork,
> so please report problems with it here and not to them.

**Disable the original Translucent Windows before enabling this mod.** Both change the same functions.

## What this fork adds
- **Clear File Explorer tab strip:** the tab strip is fully transparent with no blur, outline or frosted edge,
  and the rest of the window is translucent.
- **Clear transparency type:** see-through windows with a tint of your choice and no blur, next to Blur, Acrylic, Mica
  and MicaAlt. Menus and tooltips keep the blur so that they stay readable.
- **Clear Windows Terminal tab strip:** the same look for Windows Terminal, when its own settings have a transparent
  tab row and acrylic turned on.
- **Translucent Task Manager:** the lists and charts are translucent too. This part is
  [Translucent Task Manager](https://github.com/Andreigr0/translucent-taskmgr) 1.1 by Andrey Gritsay (MIT license),
  built into this mod. Don't use the separate mod at the same time.
- **Smooth UAC prompt:** the screen you were looking at blurs and dims behind the User Account Control prompt, and
  clears again when you answer. The secure desktop stays on. The picture of your screen is only kept in memory and is
  erased when the prompt closes. Windhawk skips this process by default: to use it, add `consent.exe` to the process
  inclusion list in Settings > Advanced settings > More advanced settings. Nothing else of this mod runs in that process.
- **Effects without focus:** Acrylic and Mica windows no longer turn solid gray when they lose focus.
- **Readable dark mode text:** black and dim gray labels in Control Panel and Network Connections become light.
  Disabled items stay dimmer.

These features have settings and are on by default. The File Explorer and Windows Terminal tab strips share one.

## What this fork fixes
- Overlays (click-through, never focused, or borderless and always on top) are left alone, also when a normal window
  turns into one. Common overlay programs such as the Radeon, NVIDIA, Steam and Xbox Game Bar ones are skipped entirely.
- Two out of bounds array reads in the custom theme rendering.
- System colors are restored to the matching elements when the mod is turned off.
- Less work for each window message: the window class is only read when it is needed.
- Less memory in every program: the File Explorer, file dialog and DirectUI libraries are no longer loaded into
  programs that never use them.

## Good to know
- The clear tab strip is made for the Windows 11 File Explorer with tabs. It was only tested on
  one 64-bit Windows 11 PC at 100% display scaling. Other scaling values are calculated and untested.
- Windows still draws a shadow around the clear tab strip. To remove it, turn off
  "Show shadows under windows" in the Windows Performance Options. This affects all apps.
- Inactive title bars look the same as active ones while "Keep translucency when unfocused" is on.
- The address bar, command bar and Home page of File Explorer need the Windows 11 File Explorer Styler mod
  with transparent backgrounds.

The rest of this page comes from the original mod.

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
      $name: 🔷 Transparency type
      $description: >-
        Clear and Blur use the tint color below. Mica shows the desktop wallpaper colors, not the windows behind.
        Windows 11 version >= 22621.xxx (22H2) is required for Acrylic and Mica.
      $options:
      - none: Off (Windows default)
      - clear: Clear - see-through without blur
      - acrylicblur: Blur - with your tint color (AccentBlurBehind)
      - acrylicsystem: Acrylic - frosted glass (SystemBackdrop)
      - mica: Mica - soft wallpaper colors (SystemBackdrop)
      - mica_tabbed: MicaAlt - darker Mica (SystemBackdrop)
    - AccentBlurBehind: "3A232323"
      $name: 🔷 Tint color
      $description: >-
        Used by Clear, Blur and File Explorer windows with a clear tab strip.
        Color in hexadecimal ARGB format e.g. 3A232323. The first two digits are the strength,
        00 (no tint) to FF (solid). Raise them, e.g. to A0, if text is hard to read with Clear.
  $name: 🔶 Translucent Effects
- FlyoutsEffects: TRUE
  $name: 🔶 Flyout effects
  $description: >-
    Expand the effects to Win32 flyouts (context menus, dropdown menus, tooltips)
     ✨It is recommended to enable this with both background translucent effects and Windows theme custom rendering.
- KeepEffectsUnfocused: TRUE
  $name: 🔶 Keep translucency when unfocused
  $description: >-
    Windows replaces Acrylic and Mica with solid gray on inactive windows. This keeps the effect.
    Side effect: inactive title bars look the same as active ones.
- ClearTabStrip: TRUE
  $name: 🔶 Clear tab strip in File Explorer and Windows Terminal
  $description: >-
    Makes the tab strip fully transparent without blur. The rest of File Explorer uses the tint color,
    with blur unless the transparency type is Clear. Has no effect with Mica and MicaAlt, which always fill the whole window.
    Windows Terminal also needs a transparent tab row and acrylic in its own settings.
- ReadableText: TRUE
  $name: 🔶 Lift dim text in dark mode
  $description: >-
    Brightens text that is too dark to read on a dark translucent background.
    (Requires Windows theme custom rendering)
- TaskManager:
    - Pages: TRUE
      $name: 🔷 Translucent pages
      $description: >-
        Makes the lists and charts of the Windows 11 Task Manager translucent, not only its sidebar and title bar.
        Uses the transparency type above. Process rules don't apply to Task Manager while this is on.
    - BackgroundOpacity: 20
      $name: 🔷 Background opacity, %
      $description: >-
        How much of the theme color covers the background, 0 (none) to 100 (opaque). Text and icons stay opaque.
    - RowFont: TRUE
      $name: 🔷 Larger row font
      $description: >-
        Rows of Processes, Details and Services in Segoe UI Variable
  $name: 🔶 Task Manager
- UacPrompt:
    - Enabled: TRUE
      $name: 🔷 Smooth UAC prompt
      $description: >-
        Blurs and dims the screen behind the User Account Control prompt and animates the prompt.
        Only works after adding consent.exe to the process inclusion list of Windhawk, see the details of this mod.
    - Blur: 24
      $name: 🔷 Blur strength
      $description: From 0 (no blur) to 60
    - Dim: 40
      $name: 🔷 Dimming, %
      $description: From 0 to 90
    - Duration: 350
      $name: 🔷 Background animation length
      $description: Milliseconds, from 0 (no animation) to 1000
    - ExitDuration: 180
      $name: 🔷 Closing animation length
      $description: Milliseconds, from 0 (no animation) to 400
    - DialogDuration: 220
      $name: 🔷 Prompt animation length
      $description: Milliseconds, from 0 (no animation) to 500
    - DialogSlide: 28
      $name: 🔷 Prompt slide distance
      $description: Pixels, from 0 to 100
  $name: 🔶 UAC prompt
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
          - clear: Clear (no blur)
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
#include <string>
#include <array>
#include <d2d1.h>
#include <wrl.h>
#include <ShellScalingApi.h>

// Task Manager pages
#ifdef __x86_64__
#include <commctrl.h>
#include <dwmapi.h>
#include <uxtheme.h>
#include <wincodec.h>
#include <d2d1.h>
#include <dwrite_3.h>
#undef GetCurrentTime  // Clashes with a member of the XAML animation headers.
#if defined(__x86_64__) || defined(__i386__)
#include <emmintrin.h>
#endif
#include <winrt/base.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.System.h>
#include <dispatcherqueue.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Navigation.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <new>
#include <optional>
#include <string>
#include <memory>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#endif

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
static constexpr UINT NONE = 1; // DWMSBT_NONE
static constexpr UINT MAINWINDOW = 2; // DWMSBT_MAINWINDOW
static constexpr UINT TRANSIENTWINDOW = 3; // DWMSBT_TRANSIENTWINDOW
static constexpr UINT TABBEDWINDOW = 4; // DWMSBT_TABBEDWINDOW

// The UAC prompt only gets the SmoothUac code. This is the first global, so that the ones below can use it.
static bool IsUacPromptProcess()
{
    WCHAR path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    LPCWSTR name = wcsrchr(path, L'\\');
    return name && _wcsicmp(name + 1, L"consent.exe") == 0;
}
static const bool g_InsideUacPrompt = IsUacPromptProcess();

// Get DPI value from the primary monitor without dependance to DPI-aware API
// TODO: Get DPI per window monitor
UINT GetDpiFromMonitor()
{
    // Get monitor handle without the need of a window handle
    HMONITOR hPrimary = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    UINT dpiX = USER_DEFAULT_SCREEN_DPI, dpiY = USER_DEFAULT_SCREEN_DPI;
    if (SUCCEEDED(GetDpiForMonitor(hPrimary, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)))
        return dpiY;
    return USER_DEFAULT_SCREEN_DPI;
}
UINT g_Dpi = g_InsideUacPrompt ? USER_DEFAULT_SCREEN_DPI : GetDpiFromMonitor();

typedef HRESULT(WINAPI* pDrawTextWithGlow)(HDC hdcMem, LPWSTR pszText, UINT cch, RECT* pRect, DWORD dwFlags, COLORREF crText,
                                          COLORREF crGlow, UINT nGlowRadius, UINT nGlowIntensity, BOOL fPreMultiply,
                                          DTT_CALLBACK_PROC pfnDrawTextCallback, LPARAM lParam);
static auto DrawTextWithGlow = (pDrawTextWithGlow)GetProcAddress(GetModuleHandle(L"uxtheme.dll"), MAKEINTRESOURCEA(126));

// Detects system dark/light theme mode
typedef BOOL(WINAPI* pShouldSystemUseDarkMode)();
static auto ShouldSystemUseDarkMode = (pShouldSystemUseDarkMode)GetProcAddress(GetModuleHandle(L"uxtheme.dll"), MAKEINTRESOURCEA(138));
BOOL g_IsSysThemeDarkMode = !g_InsideUacPrompt && ShouldSystemUseDarkMode();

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
std::wstring g_LastThemePath = g_InsideUacPrompt ? std::wstring() : GetCurrentWindowsThemePath();

// Flag to prevent customizing text colors of Task Manager
BOOL g_InsideTaskMgrProc = FALSE;
// The Task Manager code replaces all other effects and hooks in that process
BOOL g_TaskManagerPages = FALSE;

BOOL g_InsideExplorerProc = FALSE;

using PUNICODE_STRING = PVOID;
constexpr auto MENUPOPUP_CLASS = L"#32768";
constexpr UINT THEMECLS_COMMONPROPS_PART = 0;

ATOM g_explorerStylerNoBackgroundEffectAtom = 0;

struct Settings{
    BOOL FillBg = FALSE;
    BOOL AccentColorize = FALSE;
    COLORREF AccentColor = 0xFFFFFFFF;
    BOOL TextAlphaBlend = FALSE;
    BOOL SetSystemColors = FALSE;
    COLORREF AccentBlurBehindClr = 0x00000000;
    BOOL FlyoutsEffects = FALSE;
    BOOL Unload = FALSE;
    BOOL KeepEffectsUnfocused = FALSE;
    BOOL ClearTabStrip = FALSE;
    BOOL ReadableText = FALSE;

    enum BACKGROUNDTYPE
    {
        Default,
        Clear,
        AccentBlurBehind,
        // System backdrops, everything below is compared with > AccentBlurBehind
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
auto SetWindowCompositionAttribute = (pSetWindowCompositionAttribute) GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute");

Settings::BACKGROUNDTYPE ParseBackgroundType(PCWSTR type)
{
    if (0 == wcscmp(type, L"clear"))
        return Settings::Clear;
    if (0 == wcscmp(type, L"acrylicblur"))
        return Settings::AccentBlurBehind;
    if (0 == wcscmp(type, L"acrylicsystem"))
        return Settings::AcrylicSystemBackdrop;
    if (0 == wcscmp(type, L"mica"))
        return Settings::Mica;
    if (0 == wcscmp(type, L"mica_tabbed"))
        return Settings::MicaAlt;
    return Settings::Default;
}

// Tints what is behind the window, with or without blur
VOID SetAccentTint(HWND hWnd, BOOL blur, INT flags = ACCENT_FLAG_NONE)
{
    if (!SetWindowCompositionAttribute)
        return;
    // Without the gradient color flag the clear state ignores the color
    ACCENT_POLICY accentPolicy = { blur ? ACCENT_STATE_ENABLE_ACRYLICBLURBEHIND : ACCENT_STATE_ENABLE_TRANSPARENTGRADIENT,
        blur ? flags : flags | ACCENT_FLAG_ENABLE_GRADIENT_COLOR, (INT)g_settings.AccentBlurBehindClr, 0 };
    WINCOMPATTRDATA winCompositionAttrib = { WCA_ACCENT_POLICY, &accentPolicy, sizeof(accentPolicy) };
    SetWindowCompositionAttribute(hWnd, &winCompositionAttrib);
}

ID2D1Factory* g_d2dFactory = nullptr;

VOID InitDirect2D()
{
    if (!g_d2dFactory)
    {
        D2D1_FACTORY_OPTIONS options = {};
        D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, options, &g_d2dFactory);
    }
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT *puPtrLen)
{
    void *pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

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
                if (!VerQueryValueW(pData, L"\\", &pFixedFileInfo, &uPtrLen)
                || uPtrLen == 0)
                {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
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
    ACTCTXW actCtx = { sizeof(actCtx) };
    actCtx.dwFlags = ACTCTX_FLAG_RESOURCE_NAME_VALID | ACTCTX_FLAG_HMODULE_VALID;
    actCtx.lpResourceName = MAKEINTRESOURCEW(124);
    actCtx.hModule = hShell32;
    HANDLE hActCtx = CreateActCtxW(&actCtx);
    ULONG_PTR ulCookie;
    ActivateActCtx(hActCtx, &ulCookie);
    HMODULE hComCtl = LoadLibraryExW(L"comctl32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    /**
      * Certain processes will ignore the activation context and load
      * comctl32.dll 5.82 anyway. If that occurs, just reject it.
      */
    VS_FIXEDFILEINFO *pVerInfo = GetModuleVersionInfo(hComCtl, nullptr);
    if (!pVerInfo || HIWORD(pVerInfo->dwFileVersionMS) < 6)
    {
        FreeLibrary(hComCtl);
        hComCtl = NULL;
    }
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

std::wstring GetWindowClass(HWND hWnd)
{
    if (!hWnd)
        return L"";
    WCHAR buffer[MAX_PATH];
    GetClassNameW(hWnd, buffer, MAX_PATH);
    return buffer;
}

BOOL IsWindowClass(HWND hWnd, LPCWSTR className)
{
    WCHAR buffer[MAX_PATH];
    return hWnd && GetClassNameW(hWnd, buffer, MAX_PATH) && wcscmp(buffer, className) == 0;
}

BOOL IsWindowCloaked(HWND hwnd) {
    BOOL isCloaked = FALSE;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &isCloaked,
                                           sizeof(isCloaked))) &&
           isCloaked;
}

BOOL isFlyoutClass(const std::wstring& name)
{
    return name == TOOLTIPS_CLASS || name == L"DropDown" || name == L"ViewControlClass" 
           || name == MENUPOPUP_CLASS || name == L"MicrosoftWindowsTooltip" || name == L"BaseBar"; // Support m417z Folder Hover Menu mod
}

BOOL isWindowFlyout(HWND hWnd)
{
    return isFlyoutClass(GetWindowClass(hWnd));
}

// Windows laid over other apps: click-through, never focused, or borderless and always on top.
// Menus and tooltips look the same, so callers check for these first.
BOOL IsOverlayWindow(HWND hWnd)
{
    LONG_PTR styleEx = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if (styleEx & (WS_EX_TRANSPARENT | WS_EX_NOACTIVATE))
        return TRUE;
    if (!(styleEx & WS_EX_TOPMOST))
        return FALSE;
    // Full screen File Explorer and Windows Terminal windows have no caption either
    if ((GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CAPTION) != WS_CAPTION)
        return !IsWindowClass(hWnd, L"CabinetWClass") && !IsWindowClass(hWnd, L"CASCADIA_HOSTING_WINDOW_CLASS");
    return (styleEx & WS_EX_TOOLWINDOW) 
        && (IsWindowClass(hWnd, L"Chrome_WidgetWin_1") || IsWindowClass(hWnd, L"Chrome_WidgetWin_0"));
}

// Window properties, to give a window back what it had when it turns into an overlay
constexpr WCHAR EFFECT_PROP[] = L"TranslucentWindowsPlus_Effect";
constexpr WCHAR APP_BACKDROP_PROP[] = L"TranslucentWindowsPlus_AppBackdrop";
constexpr WCHAR APP_MARGINS_PROP[] = L"TranslucentWindowsPlus_AppMargins";
enum : ULONG_PTR { EFFECT_APPLIED = 1, EFFECT_REMOVED = 2 };
// Set while the mod itself calls the hooked functions
thread_local BOOL g_ApplyingEffects = FALSE;

BOOL IsWindowEligible(HWND hWnd) 
{       
    const std::wstring className = GetWindowClass(hWnd);
    if (g_settings.FlyoutsEffects && isFlyoutClass(className))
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
    BOOL isWindowCEF = (className == L"Chrome_WidgetWin_1" || className == L"Chrome_WidgetWin_0");

    // https://devblogs.microsoft.com/oldnewthing/20200302-00/?p=103507
    // Allow containers of Windows Store apps (WinStore.exe, Settings.exe, etc.)
    // Allow also Chromium Embedded Framework (Brave.exe) created as cloaked.
    if (!isWindowCEF && className != L"ApplicationFrameWindow" && IsWindowCloaked(hWnd))
        return FALSE;

    // Windows become disabled even when they are displayed (e.g. Recycle Bin) when a pop-up window opens in front.
    if (!IsWindowEnabled(hWnd) && !IsWindowVisible(hWnd))
        return FALSE;
    
    // Also fixes Snipping Tool recording
    if (IsOverlayWindow(hWnd))
        return FALSE;
    // Pass ineligible CEF windows like Discord/Vencord
    if (isWindowCEF && (hasCaptionButtons || hasTitleBar))
        return TRUE;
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

std::wstring GetProcStrFromPath(std::wstring path) {
    size_t pos = path.find_last_of(L"\\/");
    if (pos != std::wstring::npos && pos + 1 < path.length()) {
        path = path.substr(pos + 1);
    }

    if (!path.empty()) 
    {
        LCMapStringEx(
            LOCALE_NAME_USER_DEFAULT, 
            LCMAP_LOWERCASE,
            path.c_str(),
            path.length(),
            &path[0],
            path.length(),
            nullptr, nullptr, 0);
    }
    return path;
}

std::wstring GetCurrProcStr() {
    WCHAR modulePath[MAX_PATH];
    GetModuleFileNameW(NULL, modulePath, MAX_PATH);

    return GetProcStrFromPath(modulePath);
}

BOOL CheckExplorerProcess() {
    return GetCurrProcStr() == L"explorer.exe";
}

BOOL InTaskManagerProcess() {
    return GetCurrProcStr() == L"taskmgr.exe";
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
    AccentPalette()
    {
        if (!g_InsideUacPrompt && !LoadAccentPalette())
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
        AccentClr = s_GetImmersiveColorFromColorSetEx(
            s_GetImmersiveUserColorSetPreference(FALSE, FALSE),
            s_GetImmersiveColorTypeFromName(L"ImmersiveStartHoverBackground"),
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

// Mica can't be limited to a part of a window
BOOL HasClearTabStripType()
{
    return g_settings.BgType != g_settings.Default && g_settings.BgType < g_settings.Mica;
}

// File Explorer windows with tabs. Control Panel uses the same window class with
// the legacy frame, which has no tab strip.
HWND FindExplorerTabStrip(HWND hWnd)
{
    if (!g_InsideExplorerProc || !g_settings.ClearTabStrip || g_settings.Unload 
        || !HasClearTabStripType() || !IsWindowClass(hWnd, L"CabinetWClass"))
        return nullptr;
    return FindWindowExW(hWnd, nullptr, L"TITLE_BAR_SCAFFOLDING_WINDOW_CLASS", nullptr);
}

VOID ApplyClearTabStrip(HWND hWnd);

// Windows Terminal draws its own acrylic below the tab strip, so it only has to
// go without a system backdrop
BOOL IsClearTabStripTerminal(HWND hWnd)
{
    return g_settings.ClearTabStrip && !g_settings.Unload && HasClearTabStripType()
        && IsWindowClass(hWnd, L"CASCADIA_HOSTING_WINDOW_CLASS");
}

HRESULT WINAPI HookedDwmSetWindowAttribute(HWND hWnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute)
{    
    if(!IsWindowEligible(hWnd))
        return DwmSetWindowAttribute_orig(hWnd, dwAttribute, pvAttribute, cbAttribute);
    
    // Popup menus (#32768) pass here by default to paint 
    // handle by the internal uxtheme function CThemeMenuPopup::EnableRoundedCorners()
    if (IsWindowClass(hWnd, MENUPOPUP_CLASS) && g_settings.FlyoutsEffects && dwAttribute == DWMWA_WINDOW_CORNER_PREFERENCE) {
        UINT menuCornerRadius = DWMWCP_ROUND;
        return DwmSetWindowAttribute_orig(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &menuCornerRadius, sizeof(menuCornerRadius));
    }
    
    if ((dwAttribute == DWMWA_SYSTEMBACKDROP_TYPE || dwAttribute == DWMWA_USE_HOSTBACKDROPBRUSH) && g_settings.BgType != g_settings.Default)
    {
        if (!g_ApplyingEffects && dwAttribute == DWMWA_SYSTEMBACKDROP_TYPE && pvAttribute && cbAttribute == sizeof(UINT))
            SetPropW(hWnd, APP_BACKDROP_PROP, (HANDLE)((ULONG_PTR)*(const UINT*)pvAttribute + 1));
        // A system backdrop always fills the entire window, including the tab strip
        if (FindExplorerTabStrip(hWnd) || IsClearTabStripTerminal(hWnd))
            return DwmSetWindowAttribute_orig(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &NONE, sizeof(UINT));
        if (g_settings.BgType == g_settings.Clear)
            return DwmSetWindowAttribute_orig(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &NONE, sizeof(UINT));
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

    if (!g_ApplyingEffects)
        SetPropW(hWnd, APP_MARGINS_PROP, (HANDLE)1);
    
    if(!IsWindowClass(hWnd, L"CASCADIA_HOSTING_WINDOW_CLASS")) {
        static const MARGINS margins = {-1, -1, -1, -1};
        [[clang::musttail]]return DwmExtendFrameIntoClientArea_orig(hWnd, &margins);
    }
    else
        [[clang::musttail]]return DwmExtendFrameIntoClientArea_orig(hWnd, pMarInset);
}

extern volatile LONG g_deferredHookCount;
BOOL HookLoadedModules();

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
    // These libraries draw into windows that they create after being loaded
    if (g_deferredHookCount && HookLoadedModules())
        Wh_ApplyHookOperations();

    HWND hWnd = NtUserCreateWindowEx_Original(
        dwExStyle, UnsafeClassName, VersionedClass, UnsafeWindowName, dwStyle,
        x, y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam,
        dwShowMode, dwUnknown1, dwUnknown2, qwUnknown3);
    
    if(hWnd) {
        // The tab strip is created after its top level window
        if (g_InsideExplorerProc && g_settings.ClearTabStrip && IsWindowClass(hWnd, L"TITLE_BAR_SCAFFOLDING_WINDOW_CLASS")) {
            HWND hRoot = GetAncestor(hWnd, GA_ROOT);
            if (FindExplorerTabStrip(hRoot))
                ApplyClearTabStrip(hRoot);
        }
        NewWindowShown(hWnd);
    }

    return hWnd;
}

// Read on every theme drawing call, so it stays on the stack
struct ThemeClass
{
    WCHAR name[255];
    bool operator==(LPCWSTR other) const { return wcscmp(name, other) == 0; }
};

ThemeClass GetThemeClass(HTHEME hTheme) 
{
    typedef HRESULT(WINAPI* pGetThemeClass)(HTHEME, LPWSTR, INT);
    static auto GetClassName = (pGetThemeClass)GetProcAddress(GetModuleHandleW(L"uxtheme"), MAKEINTRESOURCEA(74));

    ThemeClass ret;
    if (!GetClassName || FAILED(GetClassName(hTheme, ret.name, ARRAYSIZE(ret.name))))
        ret.name[0] = L'\0';
    return ret;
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
        HBRUSH brush = CreateSolidBrush(GetBkColor(hdc));
        FillRect(hdc, lprect, brush);
        DeleteObject(brush);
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
    
    BYTE pxBlue = GetBValue(GetTextColor(hdc));
    BYTE pxGreen = GetGValue(GetTextColor(hdc));
    BYTE pxRed = GetRValue(GetTextColor(hdc));
    
    // Alpha composition
    for (INT cy = 0; cy < txtRcHeight; ++cy) {
        RGBQUAD* row = pPixels + (cy * rowWidth);
        for (INT cx = 0; cx < txtRcWidth; ++cx) {
            RGBQUAD& px = row[cx];
            // Avoid background pixels
            if ((px.rgbBlue | px.rgbGreen | px.rgbRed) == 0)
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
                        LPCRECT lprect, LPCWSTR lpString, UINT c, const INT* lpDx)
{
    SIZE textSize = {0};
    UINT ta = GetTextAlign(hdc);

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

BOOL ExtTextOutShouldSkip(HDC hdc, UINT options, LPCRECT lprect, LPCWSTR lpString, INT c)
{
    if (!hdc || !lpString || !c || !options || GetTextAlign(hdc) & TA_UPDATECP)
        return TRUE;
    
    if (options & (ETO_OPAQUE | ETO_CLIPPED) && (!lprect || IsRectEmpty(lprect)))
        return TRUE;
    
    return FALSE;
}

inline INT ColorLuma(COLORREF cr) 
{
    return (GetRValue(cr) * 54 + GetGValue(cr) * 183 + GetBValue(cr) * 19) >> 8;
}

// Blends a dark color towards white, keeps its hue
COLORREF LiftDimColor(COLORREF cr, BOOL isDisabled)
{
    // Disabled text stays below the 190 of normal task links
    const INT targetLuma = isDisabled ? 165 : 230;
    INT luma = ColorLuma(cr);
    if (luma >= 150)
        return cr;
    auto lift = [luma, targetLuma](INT c) { return c + (255 - c) * (targetLuma - luma) / (255 - luma); };
    return RGB(lift(GetRValue(cr)), lift(GetGValue(cr)), lift(GetBValue(cr)));
}

// Text drawn without a theme color. Limited to explorer.exe, as the background is unknown here.
COLORREF ReadableTextColor(HDC hdc, UINT options)
{
    if (!g_settings.ReadableText || !g_InsideExplorerProc || !g_IsSysThemeDarkMode)
        return CLR_INVALID;
    COLORREF cr = GetTextColor(hdc);
    // Pure black is used for text shadows (e.g. desktop icon labels)
    if (cr == CLR_INVALID || (cr & 0x00FFFFFF) == 0)
        return cr;
    if (((options & ETO_OPAQUE) || GetBkMode(hdc) == OPAQUE) && ColorLuma(GetBkColor(hdc)) > 110)
        return cr;
    return LiftDimColor(cr, cr == GetSysColor(COLOR_GRAYTEXT));
}

struct ScopedTextColor 
{
    HDC hdc;
    COLORREF oldColor = CLR_INVALID;
    ScopedTextColor(HDC hdc, COLORREF cr) : hdc(hdc) { if (hdc && cr != CLR_INVALID && GetTextColor(hdc) != cr) oldColor = SetTextColor(hdc, cr); }
    ~ScopedTextColor() { if (oldColor != CLR_INVALID) SetTextColor(hdc, oldColor); }
};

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
    ScopedTextColor textColor(hdc, ReadableTextColor(hdc, options));

    if (ExtTextOutShouldSkip(hdc, options, lprect, lpString, c))
        return ExtTextOutW_orig(hdc, x, y, options, lprect, lpString, c, lpDx);

    RECT textRect {0};
    if (!ExtTextOutCalcRect(hdc, {x, y}, options, textRect, lprect, lpString, c, lpDx))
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
    SetTextAlign(memDC, GetTextAlign(hdc));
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
    
    if (IsWindowClass(WindowFromDC(hdc), L"SysLink"))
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

HTHEME SetThemeHandle(HWND hWnd, HTHEME& hTheme, LPCWSTR themeclass)
{
    return hTheme = OpenThemeData(hWnd, themeclass);
}

VOID RevertSysColors()
{
    HTHEME hThemeSysMetrics = nullptr;
    if (!SetThemeHandle(nullptr, hThemeSysMetrics, L"sysmetrics"))
        return;
    
    COLORREF aNewColors[ARRAYSIZE(SysColorElements)];

    for (UINT i = 0; i < ARRAYSIZE(SysColorElements); i++) 
        aNewColors[i] = GetThemeSysColor(hThemeSysMetrics, SysColorElements[i]); 
    SetSysColors(ARRAYSIZE(SysColorElements), SysColorElements, aNewColors); 

    CloseThemeData(hThemeSysMetrics);
    hThemeSysMetrics = nullptr;
}

static COLORREF GetDefaultSysColor(INT nIndex)
{
    if (nIndex == COLOR_SCROLLBAR)
        return RGB(200, 200, 200);
    else if (nIndex == COLOR_BACKGROUND || nIndex == COLOR_MENUTEXT || nIndex == COLOR_WINDOWTEXT || nIndex == COLOR_CAPTIONTEXT
            || nIndex == COLOR_BTNTEXT || nIndex == COLOR_INACTIVECAPTIONTEXT || nIndex == COLOR_INFOTEXT)
                return RGB(0, 0, 0);
    else if (nIndex == COLOR_ACTIVECAPTION)
        return RGB(153, 180, 209);
    else if (nIndex == COLOR_INACTIVECAPTION)
        return RGB (191, 205, 219);
    else if (nIndex == COLOR_MENU || nIndex == COLOR_BTNFACE || nIndex == COLOR_MENUBAR)  
        return RGB(240, 240, 240);
    else if (nIndex == COLOR_WINDOW || nIndex == COLOR_BTNHIGHLIGHT || nIndex == COLOR_INFOBK || nIndex == COLOR_HIGHLIGHTTEXT)
        return RGB(255, 255, 255);
    else if (nIndex == COLOR_WINDOWFRAME)
        return RGB(100, 100, 100);
    else if (nIndex == COLOR_ACTIVEBORDER)
        return RGB(180, 180, 180);
    else if (nIndex == COLOR_INACTIVEBORDER)
        return RGB(244, 247, 252);
    else if (nIndex == COLOR_APPWORKSPACE)
        return RGB(171, 171, 171);
    else if (nIndex == COLOR_HIGHLIGHT || nIndex == COLOR_MENUHILIGHT)
        return RGB(0, 120, 212);
    else if (nIndex == COLOR_BTNSHADOW)
        return RGB(160, 160, 160);
    else if (nIndex == COLOR_GRAYTEXT)
        return RGB(109, 109, 109);
    else if (nIndex == COLOR_3DDKSHADOW)
        return RGB(105, 105, 105);
    else if (nIndex == COLOR_3DLIGHT)
        return RGB(227, 227, 227);
    else if (nIndex == COLOR_HOTLIGHT)
        return RGB(0, 102, 204);
    else if (nIndex == COLOR_GRADIENTACTIVECAPTION)
        return RGB(185, 209, 234);
    else if (nIndex == COLOR_GRADIENTINACTIVECAPTION)
        return RGB(215, 228, 242);
    
    return GetSysColor_orig(nIndex);
}

static COLORREF GetCustomSysColor(INT nIndex)
{
    if (nIndex == COLOR_SCROLLBAR || nIndex == COLOR_BACKGROUND || nIndex == COLOR_MENU || nIndex == COLOR_WINDOW || nIndex == COLOR_INACTIVEBORDER || nIndex == COLOR_INFOBK ||
        nIndex == COLOR_MENUBAR)
        return RGB(0, 0, 0);
    else if (nIndex == COLOR_GRADIENTACTIVECAPTION || nIndex == COLOR_INACTIVECAPTION)
        return (g_settings.AccentColorize) ? g_settings.AccentColor : RGB(0, 0, 0);
    else if (nIndex == COLOR_ACTIVECAPTION || nIndex == COLOR_GRADIENTINACTIVECAPTION)
        return (g_settings.AccentColorize) ? g_settings.AccentColor : RGB(32, 32, 32);
    else if (nIndex == COLOR_ACTIVEBORDER)
        return RGB(32, 32, 32);
    else if (nIndex == COLOR_BTNSHADOW)
        return RGB(32, 32, 32);
    else if (nIndex == COLOR_WINDOWFRAME)
        return RGB(96, 96, 96);
    else if (nIndex == COLOR_BTNHIGHLIGHT)
        return RGB(64, 64, 64);
    else if (nIndex == COLOR_WINDOWTEXT)
        return RGB(240, 240, 240);
    else if (nIndex == COLOR_MENUTEXT || nIndex == COLOR_CAPTIONTEXT ||
             nIndex == COLOR_BTNTEXT || nIndex == COLOR_INFOTEXT || nIndex == COLOR_HIGHLIGHTTEXT)
        return RGB(255, 255, 255);
    else if (nIndex == COLOR_APPWORKSPACE)
        return RGB(8, 8, 8);
    else if (nIndex == COLOR_HIGHLIGHT || nIndex == COLOR_MENUHILIGHT)
        return (g_settings.AccentColorize) ? g_settings.AccentColor : RGB(0, 120, 215);
    else if (nIndex == COLOR_BTNFACE)
        return RGB(0, 0, 0);
    else if (nIndex == COLOR_GRAYTEXT)
        return RGB(128, 128, 128);
    else if (nIndex == COLOR_INACTIVECAPTIONTEXT)
        return RGB(160, 160, 160);
    else if (nIndex == COLOR_3DDKSHADOW)
        return RGB(16, 16, 16);
    else if (nIndex == COLOR_3DLIGHT)
        return RGB(4, 4, 4);
    else if (nIndex == COLOR_HOTLIGHT)
        return (g_settings.AccentColorize) ? g_settings.AccentColor : RGB(0, 148, 251);

    return GetSysColor_orig(nIndex);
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

HRESULT WINAPI GetCustomThemeColor(HTHEME hTheme, INT iPartId, INT iStateId, INT iPropId, COLORREF *pColor) 
{
    HRESULT hr = GetThemeColor_orig(hTheme, iPartId, iStateId, iPropId, pColor);
    const ThemeClass ThemeClassName = GetThemeClass(hTheme);

    if (ThemeClassName == L"ItemsView" && iPropId == TMT_TEXTCOLOR && ((iPartId == 4 && iStateId == 1) || iPartId == 5))
    {
        *pColor = (!g_IsSysThemeDarkMode && *pColor == 0x006D6D6D) ? RGB(0, 0, 0) : *pColor;
        return S_OK;
    }
    if (ThemeClassName == L"ListView" && iPropId == TMT_TEXTCOLOR && iPartId == LVP_LISTITEM)
    {
        *pColor = (g_IsSysThemeDarkMode && (iStateId == THEMECLS_COMMONPROPS_PART || iStateId == LISS_SELECTED)) ? RGB(255, 255, 255) : *pColor;
        *pColor = (!g_IsSysThemeDarkMode && *pColor == 0x006D6D6D) ? RGB(0, 0, 0) : *pColor;
        return S_OK;
    }
    else if (ThemeClassName == L"ListView" && iPartId == LVP_GROUPHEADER)
    {
        *pColor = (g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : *pColor;
        return S_OK;
    }
    else if (ThemeClassName == L"PreviewPane" && (iPartId == 5 || iPartId == 7 || iPartId == 6) && iPropId == TMT_FILLCOLOR) {
        *pColor = (iPartId == 6) ? RGB(192, 192, 192) : RGB(255, 255, 255);
        return S_OK;
    }
    else if (ThemeClassName == L"PreviewPane" && iPropId == TMT_TEXTCOLOR) {
        *pColor = g_IsSysThemeDarkMode ? RGB(255, 255, 255) : *pColor;
        return S_OK;
    }
    else if (iPropId == TMT_TEXTCOLOR && ThemeClassName == L"ControlPanel" && iPartId == CPANEL_HELPLINK) {
        *pColor = (g_settings.AccentColorize) ? g_settings.AccentColor : RGB(96,205,255);
        return S_OK;
    }  
    else if (ThemeClassName == L"ControlPanelStyle" && iPropId == TMT_TEXTCOLOR)
    {
        if ((iPartId == CPANEL_BODYTITLE || iPartId == CPANEL_GROUPTEXT || iPartId == CPANEL_MESSAGETEXT 
            || iPartId == CPANEL_BODYTEXT || iPartId == CPANEL_TITLE || iPartId == CPANEL_CONTENTPANELABEL) && iStateId == 0)
        {
            *pColor =  (g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : *pColor;
            return S_OK;
        }
        else if (iPartId == CPANEL_SECTIONTITLELINK && (iStateId == CPCL_NORMAL || iStateId == CPCL_HOT))
        {
            *pColor = (g_IsSysThemeDarkMode) ? ((iStateId == CPCL_NORMAL) ? RGB(240, 255, 240) : RGB(224, 255, 224)) : *pColor;
            return S_OK;                   
        }
        else if (iPartId == CPANEL_CONTENTLINK || iPartId == CPANEL_HELPLINK)
        {
            *pColor = (g_IsSysThemeDarkMode) ? ((iStateId == CPHL_NORMAL) ? RGB(96, 205, 255) : (iStateId == CPHL_HOT) ? RGB(153, 236, 255) : 
                      (iStateId == CPHL_PRESSED) ? RGB(0, 148, 251) : RGB(96, 96, 96)) : *pColor;
            return S_OK;
        }
        else if (iPartId == CPANEL_TASKLINK) 
        {
            *pColor = (g_IsSysThemeDarkMode) ? ((iStateId == CPTL_NORMAL) ? RGB(190, 190, 190): (iStateId == CPTL_HOT) ? RGB(255, 255, 255) : 
                      (iStateId == CPTL_PRESSED) ? RGB(160, 160, 160) : (iStateId == CPTL_DISABLED) ? RGB(96, 96, 96) : RGB(255, 255, 255)) : *pColor;
            return S_OK;
        }
    }     
    else if (ThemeClassName == L"ControlPanelStyle" && iPropId == TMT_FILLCOLORHINT && (iPartId == CPANEL_CONTENTPANELINE && iStateId == 0))
    {
        *pColor = RGB(64, 64, 64);
        return S_OK;
    }
    else if (ThemeClassName == L"CommandModule" && iPropId == TMT_TEXTCOLOR)
    {
        // TASKBUTTON
        if(iPartId == 3 && iStateId == 1)
        {
            *pColor = *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
            return S_OK;
        }
        // LYBRARYPANETOPVIEW
        else if (iPartId == 9)
        {
            *pColor = (iStateId == 1) ? RGB(96, 205, 255) : (iStateId == 2) ? RGB(153, 236, 255) : (iStateId == 3) ? RGB(0, 148, 251) : RGB(96, 96, 96);
            return S_OK;
        }  
    }
    else if (ThemeClassName == L"TaskDialogStyle" && iPropId == TMT_TEXTCOLOR)
    {
        if (iPartId == TDLG_MAININSTRUCTIONPANE) {
            *pColor = RGB(96, 205, 255);
            return S_OK;
        }
        else if (iPartId == TDLG_CONTENTPANE || iPartId == TDLG_VERIFICATIONTEXT) {
            *pColor =  (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
            return S_OK;
        }
    }
    else if (ThemeClassName == L"Button" && iPropId == TMT_TEXTCOLOR)
    {
        if (iPartId == BP_PUSHBUTTON && iStateId != PBS_DISABLED)
        {
            *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
            return S_OK;
        }
        else if (iPartId != BP_PUSHBUTTON)
        {
            *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(192, 192, 192) : *pColor;
            return S_OK;
        }   
    }
    else if (ThemeClassName == L"Static")
    {
        *pColor = (g_IsSysThemeDarkMode && *pColor < RGB(16, 16, 16)) ? RGB(255, 255, 255) : *pColor;
        return S_OK;
    }
    else if (ThemeClassName == L"TreeView" && iPropId == TMT_TEXTCOLOR)
    {
        *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
        return S_OK;
    }
    else if (ThemeClassName == L"Tab" && iPropId == TMT_TEXTCOLOR)
    {
        if (iStateId == CSTB_HOT)
            *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(224, 224, 224) : *pColor;
        else if (iStateId == CSTB_SELECTED)
            *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
        else
            *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(192, 192, 192) : *pColor;
        return S_OK;
    }
    else if (ThemeClassName == L"Edit" && iPropId == TMT_TEXTCOLOR)
    {
        if (iPartId == 1) {
            *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
            return S_OK;
        }
        else if (iPartId == THEMECLS_COMMONPROPS_PART) {
            *pColor = (g_IsSysThemeDarkMode && (*pColor & 0xff000000) == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
            return S_OK;
        }
    }
    else if (ThemeClassName == L"Header" && iPropId == TMT_TEXTCOLOR)
    {
        *pColor = (g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : *pColor;
        return S_OK;
    }
    else if (ThemeClassName == L"SearchEditBox" && iPropId == TMT_TEXTCOLOR)
    {
        *pColor = (*pColor == 0x006d6d6d) ? ((g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : RGB(0, 0, 0)) : *pColor;
        return S_OK;
    }
    else if (ThemeClassName == L"Combobox" && iPropId == TMT_TEXTCOLOR)
    {
        if (iStateId != CBXS_DISABLED)
            *pColor = (g_IsSysThemeDarkMode && *pColor == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
        return S_OK;
    }
    
    else if (ThemeClassName == L"Menu" && iPropId == TMT_TEXTCOLOR)
    {
        if (iPartId == MENU_BARITEM && (iStateId != MBI_DISABLED && iStateId != MBI_DISABLEDPUSHED)) {
            *pColor = g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0);
            return S_OK;
        }
        else if ((iPartId == MENU_POPUPITEM || iPartId == 27) && (iStateId != 3 && iStateId != 4)) {
            *pColor = g_IsSysThemeDarkMode ? RGB(255, 255, 255) : RGB(0, 0, 0);
            return S_OK;
        }
    }
    else if (ThemeClassName == L"Menu" && (iPropId == TMT_FILLCOLOR || iPropId == TMT_FILLCOLORHINT))
    {
        *pColor = (g_settings.FlyoutsEffects) ? RGB(0, 0, 0) : (g_settings.FillBg) ? RGB(32, 32, 32) : *pColor;
        return S_OK;
    }
    else if ((ThemeClassName == L"Toolbar") && iPropId == TMT_TEXTCOLOR)
    {
        if (iPartId == THEMECLS_COMMONPROPS_PART && iStateId != TS_DISABLED) {
            *pColor = (g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : RGB(0, 0, 0);
            return S_OK;
        }
        if (iStateId == TS_DISABLED) {
            *pColor = RGB(128,128,128);
            return S_OK;
        }
    }
    else if (ThemeClassName == L"Tooltip" && iPropId == TMT_TEXTCOLOR)
    {
        if (iPartId== TTP_STANDARD || iPartId == TTP_BALLOON) {
            *pColor = (g_IsSysThemeDarkMode) ? RGB(255, 255, 255) : RGB(0, 0, 0);
            return S_OK;
        }
        else if (iPartId == TTP_BALLOONTITLE) {
            *pColor = (g_IsSysThemeDarkMode) ? RGB(96, 205, 255) : *pColor;
            return hr;        
        }        
    }
    else if (ThemeClassName == L"DragDrop" && iPropId == TMT_TEXTCOLOR)
    {
        *pColor = (iStateId == 1) ? ((g_settings.AccentColorize) ? g_settings.AccentColor : RGB(96, 205, 255)) : RGB(255, 255, 255);
        return S_OK;
    }
    else if (ThemeClassName == L"ChartView")
    {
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
    }
    else if (ThemeClassName == L"MonthCal") {
        return hr;
    }
    else if (ThemeClassName == L"AeroWizardStyle" && iPropId == TMT_TEXTCOLOR)
    {
        *pColor = RGB(255, 255, 255);
        return S_OK;
    }
    else if (ThemeClassName == L"ScrollbarStyle" && iPropId == TMT_FILLCOLORHINT)
    {
        *pColor = RGB(96, 96, 96);
        return S_OK;
    }
    else if (ThemeClassName == L"TaskManager")
    {
        switch (iPartId)
        {
            case 2: case 41:
            case 42:
                *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(21, 21, 21) : *pColor;
                break;
            case 3: case 20:
            case 26:
                *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(0, 0, 0) : *pColor;
                break;
            case 4:
                *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(8, 4, 0) : *pColor;
                break;
            case 5:
                if (iPropId == TMT_FILLCOLOR) *pColor = RGB(20, 8, 0);
                else if (iPropId == TMT_TEXTCOLOR) *pColor = RGB(0, 0, 0);
                break;
            case 6:
                if (iPropId == TMT_FILLCOLOR) *pColor = RGB(36, 12, 0);
                else if (iPropId == TMT_TEXTCOLOR) *pColor = RGB(12, 0, 0);
                break;
            case 7:
                if (iPropId == TMT_FILLCOLOR) *pColor = RGB(56, 16, 0);
                else if (iPropId == TMT_TEXTCOLOR) *pColor = RGB(24, 0, 0);
                break;
            case 8:
                if (iPropId == TMT_FILLCOLOR) *pColor = RGB(80, 20, 0);
                else if (iPropId == TMT_TEXTCOLOR) *pColor = RGB(40, 0, 0);
                break;
            case 9:
                if (iPropId == TMT_FILLCOLOR) *pColor = RGB(108, 24, 0);
                else if (iPropId == TMT_TEXTCOLOR) *pColor = RGB(60, 0, 0);
                break;
            case 10:
                if (iPropId == TMT_FILLCOLOR) *pColor = RGB(140, 24, 0);
                else if (iPropId == TMT_TEXTCOLOR) *pColor = RGB(84, 0, 0);
                break;
            case 11:
                if (iPropId == TMT_FILLCOLOR) *pColor = RGB(176, 32, 0);
                else if (iPropId == TMT_TEXTCOLOR) *pColor = RGB(112, 0, 0);
                break;
            case 12:
                if (iPropId == TMT_FILLCOLOR) *pColor = RGB(252, 104, 42);
                else if (iPropId == TMT_TEXTCOLOR) *pColor = RGB(140, 0, 0);
                break;
            case 13:
                *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(241, 112, 122) : *pColor;
                break;
            case 14: case 15:
            case 16: case 17:
            case 18: case 19:
            case 24: case 25:
                *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(255, 255, 255) : *pColor;
                break;
            case 21: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(97, 113, 186) : *pColor; break;
            case 22: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(68, 79, 125) : *pColor; break;
            case 23: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(64, 64, 64) : *pColor; break;
            case 27: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 36, 44) : *pColor; break;
            case 28: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 40, 56) : *pColor; break;
            case 29: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 44, 68) : *pColor; break;
            case 30: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 48, 80) : *pColor; break;
            case 31: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 52, 92) : *pColor; break;
            case 32: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 52, 104) : *pColor; break;
            case 33: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 60, 116) : *pColor; break;
            case 34: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 64, 128) : *pColor; break;
            case 35: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 68, 140) : *pColor; break;
            case 36: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 72, 152) : *pColor; break;
            case 37: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(32, 76, 164) : *pColor; break;
            case 38: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(17, 125, 187) : *pColor; break;
            case 39: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(34, 38, 55) : *pColor; break;
            case 40: *pColor = (iPropId == TMT_FILLCOLOR) ? RGB(35, 45, 71) : *pColor; break;
        }
        return S_OK;
    }
    else
    {
        if (iPropId == TMT_TEXTCOLOR)
        {
            *pColor = (g_IsSysThemeDarkMode && (*pColor & 0xff000000) == RGB(0, 0, 0)) ? RGB(255, 255, 255) : *pColor;
            return S_OK;
        }
        if (iPropId == TMT_FILLCOLOR)
        {
            *pColor = RGB(0,0,0);
            return S_OK;
        }
        else if (iPropId == TMT_FILLCOLORHINT)
        {
            *pColor = RGB(0,0,0);
            return S_OK;
        }
    }
    
    return hr;
}

HRESULT CreateBoundD2DRenderTarget(HDC hdc, LPCRECT pRect, ID2D1Factory* pFactory, ID2D1DCRenderTarget** ppRenderTarget)
{
    if (!pFactory || !ppRenderTarget)
        return FALSE;

    D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
        NULL,
        NULL,
        D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE,
        D2D1_FEATURE_LEVEL_DEFAULT
    );

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> renderTarget;
    HRESULT hr = pFactory->CreateDCRenderTarget(&rtProps, &renderTarget);
    if (FAILED(hr)) {
        Wh_Log(L"Failed to create DC target [ERROR]: 0x%08X\n", hr);
        return hr;
    }

    hr = renderTarget->BindDC(hdc, pRect);
    if (FAILED(hr)) {
        Wh_Log(L"Failed to Bind DC target [ERROR]: 0x%08X\n", hr);
        return hr;
    }
    *ppRenderTarget = renderTarget.Detach();
    return S_OK;
}

class CThemeCache
{
public:
    std::array<HDC, 4> pushbutton;
    std::array<HDC, 8> radiobutton;
    std::array<HDC, 20> checkbutton;
    std::array<HDC, 4> commandlinkbutton;
    std::array<HDC, 6> commandlinkglyph;
    std::array<HDC, 14> listview;
    std::array<HDC, 4> scrollbar;
    std::array<HDC, 4> tab;
    std::array<HDC, 8> combobox;
    std::array<HDC, 4> editbox;
    std::array<HDC, 5> treeview;
    std::array<HDC, 8> treeviewglyph;
    std::array<HDC, 6> itemsview;
    std::array<HDC, 10> progressbar;
    std::array<HDC, 2> indeterminatebar;
    std::array<HDC, 2> trackbar;
    std::array<HDC, 24> trackbarthumb;
    std::array<HDC, 2> header;
    std::array<HDC, 1> previewseparator;
    std::array<HDC, 4> modulebutton;
    std::array<HDC, 4> modulelocationbutton;
    std::array<HDC, 8> modulesplitbutton;
    std::array<HDC, 12> navigationbutton;
    std::array<HDC, 1> navigationdivider;
    std::array<HDC, 5> toolbarbutton;
    std::array<HDC, 4> addressband;
    std::array<HDC, 4> menuitem;
    std::array<HDC, 1> dragdrop;
    std::array<HDC, 8> spin;

    BOOL CachePushButton(INT, INT);
    BOOL CacheRadioButton(LPCRECT, INT, INT);
    BOOL CacheCheckButton(LPCRECT, INT, INT);
    BOOL CacheCommandlinkButton(INT, INT);
    BOOL CacheCommandlinkGlyph(INT, INT);
    BOOL CacheListItem(INT, INT, INT);
    BOOL CacheListGroupHeader(INT, INT, INT);
    BOOL CacheScrollbar(INT, INT, INT);
    BOOL CacheScrollArrow(INT, INT);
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

    BOOL CreateDIB(HDC& elementHdc, INT Width, INT Height)
    {
        if (elementHdc)
            DeleteHDC(elementHdc);

        if (!(elementHdc = CreateCompatibleDC(NULL)))
            return FALSE;

        BITMAPINFO bmi;
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = Width;
        bmi.bmiHeader.biHeight = -Height;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        
        VOID* pvBits;
        HBITMAP hBitmap = CreateDIBSection(elementHdc, &bmi, DIB_RGB_COLORS, &pvBits, nullptr, 0);
        if (!hBitmap)
            return FALSE;
        
        SelectObject(elementHdc, hBitmap);
        return TRUE;
    }

    VOID ClearCache()
    {
        for (HDC& hDC : pushbutton)
            DeleteHDC(hDC);
        for (HDC& hDC : radiobutton)
            DeleteHDC(hDC);
        for (HDC& hDC : checkbutton)
            DeleteHDC(hDC);
        for (HDC& hDC : commandlinkbutton)
            DeleteHDC(hDC);
        for (HDC& hDC : commandlinkglyph)
            DeleteHDC(hDC);
        for (HDC& hDC : listview)
            DeleteHDC(hDC);
        for (HDC& hDC : scrollbar)
            DeleteHDC(hDC);
        for (HDC& hDC : tab)
            DeleteHDC(hDC);
        for (HDC& hDC : combobox)
            DeleteHDC(hDC);
        for (HDC& hDC : editbox)
            DeleteHDC(hDC);
        for (HDC& hDC : treeview)
            DeleteHDC(hDC);
        for (HDC& hDC : treeviewglyph)
            DeleteHDC(hDC);
        for (HDC& hDC : itemsview)
            DeleteHDC(hDC);
        for (HDC& hDC : progressbar)
            DeleteHDC(hDC);
        for (HDC& hDC : indeterminatebar)
            DeleteHDC(hDC);
        for (HDC& hDC : trackbar)
            DeleteHDC(hDC);
        for (HDC& hDC : trackbarthumb)
            DeleteHDC(hDC);
        for (HDC& hDC : header)
            DeleteHDC(hDC);
        for (HDC& hDC : previewseparator)
            DeleteHDC(hDC);
        for (HDC& hDC : modulebutton)
            DeleteHDC(hDC);
        for (HDC& hDC : modulelocationbutton)
            DeleteHDC(hDC);
        for (HDC& hDC : modulesplitbutton)
            DeleteHDC(hDC);
        for (HDC& hDC : navigationbutton)
            DeleteHDC(hDC);
        for (HDC& hDC : navigationdivider)
            DeleteHDC(hDC);
        for (HDC& hDC : toolbarbutton)
            DeleteHDC(hDC);
        for (HDC& hDC : addressband)
            DeleteHDC(hDC);
        for (HDC& hDC : menuitem)
            DeleteHDC(hDC);
        for (HDC& hDC : dragdrop)
            DeleteHDC(hDC);
        for (HDC& hDC : spin)
            DeleteHDC(hDC);
    }

    VOID DeleteHDC(HDC& hDC)
{
    if (hDC) {
        HBITMAP hBmp = (HBITMAP)GetCurrentObject(hDC, OBJ_BITMAP);
        DeleteDC(std::exchange(hDC, nullptr));
        DeleteObject(hBmp);
    }
}

    ~CThemeCache()
    {
        ClearCache();
    }
};
CThemeCache g_themeCache;

VOID DrawNineGridStretch(HDC hdc, HDC& srcDC, LPCRECT dstRect, INT left = 0, INT top = 0, INT right = 0, INT bottom = 0)
{
    if (!hdc || !srcDC)
        return;
    
    HBITMAP hBmp = (HBITMAP)GetCurrentObject(srcDC, OBJ_BITMAP);
    BITMAP bmp = {};
    GetObject(hBmp, sizeof(bmp), &bmp);

    INT srcW = bmp.bmWidth;
    INT srcH = bmp.bmHeight;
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

BOOL PaintScroll(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if ((iPartId == SBP_UPPERTRACKVERT || iPartId == SBP_LOWERTRACKVERT
    || iPartId == SBP_UPPERTRACKHORZ || iPartId == SBP_LOWERTRACKHORZ))
        return TRUE;
    if ((!g_d2dFactory ||(iPartId != SBP_THUMBBTNVERT && iPartId != SBP_THUMBBTNHORZ)))
        return FALSE;
    
    INT index = (iStateId == SCRBS_NORMAL) ? 0 : 1;
    if (iPartId == SBP_THUMBBTNHORZ) index += 2;

    if (!g_themeCache.scrollbar[index])
        if (!g_themeCache.CacheScrollbar(iPartId, iStateId, index))
            return FALSE;

    FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
    DrawNineGridStretch(hdc, g_themeCache.scrollbar[index], pRect, 8, 5, 8, 5);
    return TRUE;
}

BOOL CThemeCache::CacheScrollbar(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 17 * scale, height = 11 * scale;
    if (iPartId == SBP_THUMBBTNHORZ)
        width = 20 * scale, height = 17 * scale;
    FLOAT cornerRadius = 4.f * scale;

    if (!g_themeCache.CreateDIB(g_themeCache.scrollbar[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.scrollbar[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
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

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush = nullptr;
    pRenderTarget->CreateSolidColorBrush(Color, &brush);
    D2D1_ROUNDED_RECT rr = {Rect, cornerRadius, cornerRadius};

    pRenderTarget->BeginDraw();
    pRenderTarget->FillRoundedRectangle(&rr, brush.Get());
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintScrollBarArrows(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId != SBP_ARROWBTN || !g_d2dFactory)
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> dcRenderTarget = nullptr;
    if (FAILED(CreateBoundD2DRenderTarget(hdc, pRect, g_d2dFactory, &dcRenderTarget)))
        return FALSE;

    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT width = static_cast<FLOAT>RECTWIDTH(pRect);
    FLOAT height = static_cast<FLOAT>RECTHEIGHT(pRect);

    FLOAT triangleBaseWidth = 7.0f * scale;
    FLOAT triangleHeight = 4.5f * scale;
    FLOAT centerX = width / 2.0f;
    FLOAT centerY = height / 2.0f;

    D2D1_COLOR_F arrowColor;
    if (iStateId == 2 || iStateId == 6 || iStateId == 10 || iStateId == 14) {
        triangleBaseWidth = 8.0f * scale;
        triangleHeight = 5.5f * scale;
        arrowColor = MyD2D1Color(192, 224, 224, 224);
    }
    else if (iStateId == 4 || iStateId == 8 || iStateId == 12 || iStateId == 16)
        arrowColor = MyD2D1Color(192, 64, 64, 64);
    else 
        arrowColor = MyD2D1Color(128, 160, 160, 160);

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush = nullptr;
    dcRenderTarget->CreateSolidColorBrush(arrowColor, &brush);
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

    dcRenderTarget->BeginDraw();

    Microsoft::WRL::ComPtr<ID2D1PathGeometry> triangleGeo = nullptr;
    if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(&triangleGeo)))
    {
        Microsoft::WRL::ComPtr<ID2D1GeometrySink> sink = nullptr;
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

            dcRenderTarget->FillGeometry(triangleGeo.Get(), brush.Get());
        }
    }
    auto hr = dcRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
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

    if (!g_themeCache.pushbutton[index])
        if (!g_themeCache.CachePushButton(iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.pushbutton[index], &clipRect, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CachePushButton(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 18, height = 18;
    FLOAT cornerRadius = 3.f * scale;

    if (!g_themeCache.CreateDIB(g_themeCache.pushbutton[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.pushbutton[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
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

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
    pRenderTarget->CreateSolidColorBrush(fillColor, &fillBrush);
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> borderBrush;
    pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 112, 112, 112), &borderBrush);
    
    pRenderTarget->BeginDraw();
    pRenderTarget->FillRoundedRectangle(&rr, fillBrush.Get());
    pRenderTarget->DrawRoundedRectangle(&rr, borderBrush.Get(), scale);
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintRadioButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId != BP_RADIOBUTTON || !g_d2dFactory)
        return FALSE;
    
    INT index = iStateId - 1;

    if (!g_themeCache.radiobutton[index])
        if (!g_themeCache.CacheRadioButton(pRect, iStateId, index))
            return FALSE;
    // Some theme parts are always fixed size so no stretching is needed
    DrawNineGridStretch(hdc, g_themeCache.radiobutton[index], pRect);
    return TRUE;
}

BOOL CThemeCache::CacheRadioButton(LPCRECT pRect,  INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT width = RECTWIDTH(pRect), height = RECTHEIGHT(pRect);
    if (!g_themeCache.CreateDIB(g_themeCache.radiobutton[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, (INT)width, (INT)height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.radiobutton[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    FLOAT diameter = width - 1.f;
    FLOAT x = 0.5f, y = 0.5f;

    D2D1_ELLIPSE outerEllipse = D2D1::Ellipse(
        D2D1::Point2F(x + diameter / 2.f, y + diameter / 2.f),
        diameter / 2.f, diameter / 2.f
    );

    D2D1_COLOR_F borderColor, radioColor;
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

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush = nullptr;
    pRenderTarget->CreateSolidColorBrush(radioColor, &brush);

    pRenderTarget->BeginDraw();
    pRenderTarget->FillEllipse(outerEllipse, brush.Get());
    brush->SetColor(borderColor);
    pRenderTarget->DrawEllipse(outerEllipse, brush.Get(), scale);

    if (innerRatio > 0.f)
    {
        FLOAT innerDiameter = diameter * innerRatio;
        D2D1_ELLIPSE innerEllipse = D2D1::Ellipse(
            D2D1::Point2F(x + diameter / 2.f, y + diameter / 2.f),
            innerDiameter / 2.f, innerDiameter / 2.f
        );

        pRenderTarget->CreateSolidColorBrush(innerColor, &brush);
        pRenderTarget->FillEllipse(innerEllipse, brush.Get());
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintCheckBox(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId != BP_CHECKBOX || !g_d2dFactory)
        return FALSE;
    
    INT index = iStateId - 1;

    if (!g_themeCache.checkbutton[index])
        if (!g_themeCache.CacheCheckButton(pRect, iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.checkbutton[index], pRect);
    return TRUE;
}

BOOL CThemeCache::CacheCheckButton(LPCRECT pRect, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT width = RECTWIDTH(pRect), height = RECTHEIGHT(pRect);
    FLOAT cornerRadius = 3.f * scale;

    if (!g_themeCache.CreateDIB(g_themeCache.checkbutton[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, (INT)width, (INT)height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.checkbutton[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_ROUNDED_RECT roundedRect = {
        D2D1::RectF(0, 0, width, height),
        cornerRadius, cornerRadius
    };

    D2D1_COLOR_F fillColor, borderColor;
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
    pRenderTarget->BeginDraw();

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> Brush = nullptr;
    pRenderTarget->CreateSolidColorBrush(fillColor, &Brush);
    pRenderTarget->FillRoundedRectangle(&roundedRect, Brush.Get());

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> glyphBrush = nullptr;
    pRenderTarget->CreateSolidColorBrush(MyD2D1Color(0, 0, 0), &glyphBrush);

    if (iStateId >= CBS_UNCHECKEDNORMAL && iStateId <= CBS_UNCHECKEDDISABLED)
    {
        Brush->SetColor(borderColor);
        pRenderTarget->DrawRoundedRectangle
        (D2D1_ROUNDED_RECT(D2D1::RectF(.5f, .5f, width - .5f, height - .5f), cornerRadius, cornerRadius), Brush.Get(), scale);
    }
    if (iStateId > CBS_UNCHECKEDDISABLED)
    {       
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

            pRenderTarget->DrawLine(ptLeft, ptTip, glyphBrush.Get(), scale * 1.2f);
            pRenderTarget->DrawLine(ptTip, ptRight, glyphBrush.Get(), scale * 1.2f);
        }
        if (iStateId >= CBS_EXCLUDEDNORMAL && iStateId <= CBS_EXCLUDEDDISABLED) // X
        {
            pRenderTarget->DrawLine((D2D1::Point2F(width *.3f, height/3.f)), (D2D1::Point2F(width *.7f, height/1.5f)), glyphBrush.Get());
            pRenderTarget->DrawLine((D2D1::Point2F(width *.3f, height/1.5f)), (D2D1::Point2F(width *.7f, height/3.f)), glyphBrush.Get()); 
        }
        if (iStateId >= CBS_MIXEDNORMAL && iStateId <= CBS_MIXEDDISABLED) // Minus
            pRenderTarget->DrawLine((D2D1::Point2F(width *.3f, height/2.f)), (D2D1::Point2F(width *.7f, height/2.f)), glyphBrush.Get());        
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintGroupBox(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect, LPCRECT pClippedRect)
{
    if (!g_d2dFactory)
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    if (FAILED(CreateBoundD2DRenderTarget(hdc, pRect, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    const FLOAT radius = 4.0f;
    const FLOAT x = 0.5f;
    const FLOAT y = 0.5f;
    const FLOAT width = static_cast<FLOAT>RECTWIDTH(pRect) - 0.5f;
    const FLOAT h = static_cast<FLOAT>RECTHEIGHT(pRect) - 0.5f;

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 96, 96), &brush);

    pRenderTarget->BeginDraw();

    Microsoft::WRL::ComPtr<ID2D1PathGeometry> geometry;
    Microsoft::WRL::ComPtr<ID2D1GeometrySink> sink;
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
            brush.Get()
        );
    }
    sink->Close();
    pRenderTarget->DrawGeometry(geometry.Get(), brush.Get());
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}

    return TRUE;
}

BOOL PaintCommandLink(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId != BP_COMMANDLINK || !g_d2dFactory)
        return FALSE;
    
    INT index = (iStateId == CMDLS_NORMAL || iStateId == CMDLS_DISABLED) ? 0 : (iStateId == CMDLS_HOT) ? 1
    : (iStateId == CMDLS_PRESSED) ? 2 : 3;

    if (!g_themeCache.commandlinkbutton[index])
        if (!g_themeCache.CacheCommandlinkButton(iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.commandlinkbutton[index], pRect, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheCommandlinkButton(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 18, height = 18;
    FLOAT cornerRadius = 4.f * scale;

    if (!g_themeCache.CreateDIB(g_themeCache.commandlinkbutton[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.commandlinkbutton[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_ROUNDED_RECT roundedRect = { D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius};
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->BeginDraw();
    switch (iStateId)
    {
        case CMDLS_NORMAL:
        case CMDLS_DISABLED:
            pRenderTarget->CreateSolidColorBrush(MyD2D1Color(0, 0, 0, 0), &brush);
            pRenderTarget->FillRoundedRectangle(&roundedRect, brush.Get());
            break;
        case CMDLS_HOT:
            pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 144, 144, 144), &brush);
            pRenderTarget->FillRoundedRectangle(&roundedRect, brush.Get());
            break;
        case CMDLS_PRESSED:
            pRenderTarget->CreateSolidColorBrush(MyD2D1Color(64, 144, 144, 144), &brush);
            pRenderTarget->FillRoundedRectangle(&roundedRect, brush.Get());
            break;
        case CMDLS_DEFAULTED:
        case CMDLS_DEFAULTED_ANIMATING:
            roundedRect = {D2D1::RectF(1.f * scale, 1.f * scale, width - 1.f * scale, height - 1.f * scale), cornerRadius - 1.f, cornerRadius - 1.f};
            pRenderTarget->CreateSolidColorBrush(MyD2D1Color(255, 255, 255), &brush);
            pRenderTarget->DrawRoundedRectangle(&roundedRect, brush.Get(), 2.f * scale);
            break;
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintCommandLinkGlyph(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId != BP_COMMANDLINKGLYPH || !g_d2dFactory)
        return FALSE;
    
    INT index = (iStateId == CMDLGS_HOT) ? 1 : (iStateId == CMDLGS_PRESSED) ? 2
    : (iStateId == CMDLGS_DISABLED) ? 3 : 0;

    if (!g_themeCache.commandlinkglyph[index])
        if (!g_themeCache.CacheCommandlinkGlyph(iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.commandlinkglyph[index], pRect);
    return TRUE;
}

BOOL CThemeCache::CacheCommandlinkGlyph(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT x = 0;
    INT width = 20 * scale, height = 20 * scale;
    if (!g_themeCache.CreateDIB(g_themeCache.commandlinkglyph[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.commandlinkglyph[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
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

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->CreateSolidColorBrush(arrowColor, &brush);

    FLOAT centerY = height / 2.f;
    FLOAT tailLength = width * tailScale;
    FLOAT tailStartX = x;
    FLOAT tailEndX = tailStartX + tailLength;

    FLOAT headSpan = tailLength * 0.4f;
    FLOAT headOffset = headSpan * 0.7071f; // 45 degrees

    pRenderTarget->BeginDraw();
    pRenderTarget->DrawLine(
    D2D1::Point2F(x, centerY),
    D2D1::Point2F(tailLength, centerY),
    brush.Get(), 1.f
    );
    pRenderTarget->DrawLine(
        D2D1::Point2F(tailEndX - headOffset, centerY - headOffset),
        D2D1::Point2F(tailEndX, centerY),
        brush.Get(), 1.f
    );
    pRenderTarget->DrawLine(
        D2D1::Point2F(tailEndX - headOffset, centerY + headOffset),
        D2D1::Point2F(tailEndX, centerY),
        brush.Get()
    );  
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL SanitizeAddressCombobox(HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId)
{
    HTHEME hThemeAddressCB = nullptr;
    if (SetThemeHandle(WindowFromDC(hdc), hThemeAddressCB, L"AddressComposited::ComboBox")
    && (iPartId == CP_BORDER || iPartId == CP_TRANSPARENTBACKGROUND))
    {
        CloseThemeData(hThemeAddressCB);
        return TRUE;
    }
    return FALSE;
}

BOOL PaintCombobox(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != CP_READONLY && iPartId != CP_BORDER))
        return FALSE;
    
    INT index = (iPartId == CP_READONLY) ? iStateId - 1 : iStateId + 3;
    
    if (!g_themeCache.combobox[index])
        if (!g_themeCache.CacheCombobox(iPartId, iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.combobox[index], pRect, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheCombobox(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 3.f * scale;
    INT width = 18, height = 18;

    if (!g_themeCache.CreateDIB(g_themeCache.combobox[stateIndex], width, height))
        return FALSE;
    
    // Direct2D render target
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.combobox[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    D2D1_ROUNDED_RECT roundedRect = {D2D1::RectF(0.5, 0.5, width - .5f, height - .5f), cornerRadius, cornerRadius};

    pRenderTarget->BeginDraw();
    if (iPartId == CP_READONLY)
    {
        D2D1_COLOR_F fillColor = (iStateId == PBS_HOT)      ? MyD2D1Color(128, 96, 96, 96) : 
                                 (iStateId == PBS_PRESSED)  ? MyD2D1Color(180, 60, 60, 60) :
                                 (iStateId == PBS_DISABLED) ? MyD2D1Color(64, 64, 64, 64) :
                                                              MyD2D1Color(96, 80, 80, 80);
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> Brush;
        pRenderTarget->CreateSolidColorBrush(fillColor, &Brush);
        pRenderTarget->FillRoundedRectangle(&roundedRect, Brush.Get());

        Brush->SetColor(MyD2D1Color(96, 112, 112, 112));
        pRenderTarget->DrawRoundedRectangle(&roundedRect, Brush.Get(), scale);
    }
    else if (iPartId == CP_BORDER)
    {
        D2D1_COLOR_F borderColor = (iStateId == CBXS_HOT) ? MyD2D1Color(128, 160, 160, 160) : MyD2D1Color(96, 128, 128, 128);
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> borderBrush;
        pRenderTarget->CreateSolidColorBrush(borderColor, &borderBrush);
        pRenderTarget->DrawRoundedRectangle(&roundedRect, borderBrush.Get(), scale);

        if (iStateId == CBXS_PRESSED) 
        {
            borderBrush->SetColor(IsAccentColorPossibleD2D(105, 205, 255, SystemAccentColorLight2));
            pRenderTarget->DrawLine(
                D2D1::Point2F(cornerRadius/2 - 1.f * scale, height - 1.5f),
                D2D1::Point2F(width - cornerRadius/2 + 1.f *scale, height - 1.5f),
                borderBrush.Get()
            );
            pRenderTarget->DrawLine(
                D2D1::Point2F(2.f * scale, height - .5f),
                D2D1::Point2F(width - 2.f * scale, height - .5f),
                borderBrush.Get()
            );
        }
        else if (iStateId == CBXS_DISABLED)
        {
            Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> Brush;
            pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 80, 80, 80), &Brush);
            pRenderTarget->FillRoundedRectangle(&roundedRect, Brush.Get());
        }
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL IsAddressInnerBackground(HTHEME hTheme, HDC hdc, INT iPartId)
{
    HTHEME hThemeAddress = NULL;
    if (SetThemeHandle(WindowFromDC(hdc), hThemeAddress, L"AddressComposited::Edit") && iPartId == EP_BACKGROUNDWITHBORDER)
    {
        CloseThemeData(hThemeAddress);
        return TRUE;
    }
    return FALSE;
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

    if (!g_themeCache.editbox[index])
        if (!g_themeCache.CacheEditBox(iPartId, iStateId, index))
            return FALSE;
    // hide the borders of the inner black background of EP_BACKGROUNDWITHBORDER theme class by expanding the black drawing.
    RECT rc = (iPartId == EP_BACKGROUNDWITHBORDER) ? RECT{pRect->left-1, pRect->top-1, pRect->right+3,pRect->bottom+1} : *pRect;
    DrawNineGridStretch(hdc, g_themeCache.editbox[index], &rc, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheEditBox(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 3.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;
    if(!g_themeCache.CreateDIB(g_themeCache.editbox[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.editbox[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x + .5f, y + .5f, width - .5f, height - .5f), cornerRadius, cornerRadius);
    pRenderTarget->BeginDraw();  
    if (iPartId == EP_BACKGROUNDWITHBORDER)
    {
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        pRenderTarget->CreateSolidColorBrush(g_IsSysThemeDarkMode ? MyD2D1Color(0, 0, 0) : MyD2D1Color(255, 255, 255), &brush);
        D2D1_RECT_F rc (0, 0, (FLOAT)width, (FLOAT)height);
        pRenderTarget->FillRectangle(&rc, brush.Get());
    }
    if (iStateId == ETS_NORMAL || iStateId == ETS_HOT)
    {
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        D2D1_COLOR_F borderColor = (iStateId == ETS_HOT) ? MyD2D1Color(128, 160, 160, 160) : MyD2D1Color(96, 112, 112, 112);
        pRenderTarget->CreateSolidColorBrush(borderColor, &brush);
        pRenderTarget->DrawRoundedRectangle(rect, brush.Get(), scale);
    }
    else if (iStateId == ETS_SELECTED)
    {
        FLOAT X = .5f;
        FLOAT Width = static_cast<FLOAT>(width) - .5f, Height = static_cast<FLOAT>(height) - .5f;
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 112, 112, 112), &brush);
        pRenderTarget->DrawRoundedRectangle(rect, brush.Get(), scale);
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> linebrush;
        pRenderTarget->CreateSolidColorBrush(IsAccentColorPossibleD2D(105, 205, 255, SystemAccentColorLight2), &linebrush);
        pRenderTarget->DrawLine(D2D1::Point2F(cornerRadius/2 - 1.f * scale, Height - 1.f), D2D1::Point2F(width - cornerRadius/2 + 1.f * scale, Height - 1.f), linebrush.Get());
        pRenderTarget->DrawLine(D2D1::Point2F(X + 2.f * scale, Height), D2D1::Point2F(Width - 2.f * scale , Height), linebrush.Get());
    }
    else if (iStateId == ETS_DISABLED)
    {
        D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x, y, width, height), cornerRadius, cornerRadius);
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 96, 96), &brush); 
        pRenderTarget->FillRoundedRectangle(rect, brush.Get());
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintListBox(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory)
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    if (FAILED(CreateBoundD2DRenderTarget(hdc, pRect, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    D2D1_RECT_F rect((FLOAT)pRect->left, (FLOAT)pRect->top, (FLOAT)RECTWIDTH(pRect), (FLOAT)RECTHEIGHT(pRect));

    pRenderTarget->BeginDraw();

    if (iPartId == THEMECLS_COMMONPROPS_PART)
    {   
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> Brush;
        pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 96, 96), &Brush);
        pRenderTarget->FillRectangle(&rect, Brush.Get());
    }
    else
    {
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> borderBrush = nullptr;
        D2D1_COLOR_F borderColor;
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
        pRenderTarget->CreateSolidColorBrush(borderColor, &borderBrush);
        pRenderTarget->FillRectangle(&rect, borderBrush.Get());
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintDropDownArrow(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect, BOOL addressPart)
{
    if (!g_d2dFactory || (iPartId != CP_DROPDOWNBUTTON && iPartId != CP_DROPDOWNBUTTONRIGHT
        && iPartId != CP_DROPDOWNBUTTONLEFT))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    if (FAILED(CreateBoundD2DRenderTarget(hdc, pRect, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    D2D1_COLOR_F arrowColor;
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

    pRenderTarget->CreateSolidColorBrush(arrowColor, &brush);

    pRenderTarget->BeginDraw();
    pRenderTarget->DrawLine(ptLeft, ptTip, brush.Get(), scale*1.2f);
    pRenderTarget->DrawLine(ptRight, ptTip, brush.Get(), scale*1.2f);
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintTab(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (iPartId == TABP_PANE || !g_d2dFactory)
        return FALSE;

    INT index = (iStateId == TIS_NORMAL) ? 0 
              : (iStateId == TIS_HOT) ? 1 : (iStateId == TIS_DISABLED) ? 2 : 3;

    if (!g_themeCache.tab[index])
        if (!g_themeCache.CacheTab(iStateId, index))
            return FALSE;

    DrawNineGridStretch(hdc, g_themeCache.tab[index], pRect, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheTab(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT width = 18, height = 18;

    if(!g_themeCache.CreateDIB(g_themeCache.tab[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.tab[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    pRenderTarget->BeginDraw();
    if (iStateId == TIS_NORMAL)
    {
        D2D1_RECT_F rect{0, 0, (FLOAT)width, (FLOAT)height};
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        pRenderTarget->CreateSolidColorBrush(MyD2D1Color(0, 0, 0, 0), &brush);
        pRenderTarget->FillRectangle(rect, brush.Get());
    }
    else if (iStateId == TIS_HOT || iStateId == TIS_DISABLED)
    {
        D2D1_COLOR_F fillColor = (iStateId == TIS_HOT) ? MyD2D1Color(128, 96, 96, 96) : MyD2D1Color(96, 96, 96);
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        pRenderTarget->CreateSolidColorBrush(fillColor, &brush);
        D2D1_ROUNDED_RECT tabRect = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
        pRenderTarget->FillRoundedRectangle(tabRect, brush.Get());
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

        D2D1_COLOR_F pillColor = IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2);
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        pRenderTarget->CreateSolidColorBrush(pillColor, &brush);
        pRenderTarget->FillRoundedRectangle(pillRect, brush.Get());
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintTrackbar(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != TKP_TRACK && iPartId != TKP_TRACKVERT))
        return FALSE;
    
    INT index = (iPartId == TKP_TRACK) ? 0 : 1;

    if (!g_themeCache.trackbar[index])
        if (!g_themeCache.CacheTrackBar(iPartId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.trackbar[index], pRect, 2, 2, 2, 2);
    return TRUE;
}

BOOL CThemeCache::CacheTrackBar(INT iPartId, INT stateIndex)
{
    INT width = 6, height = 6;
    if(!g_themeCache.CreateDIB(g_themeCache.trackbar[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.trackbar[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    pRenderTarget->BeginDraw();
    D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), 2.f, 2.f);
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 96, 96), &brush);
    pRenderTarget->FillRoundedRectangle(&body, brush.Get());
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintTrackbarThumb(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != TKP_THUMB && iPartId != TKP_THUMBVERT))
        return FALSE;
    
    if (iStateId == TUBS_FOCUSED) iStateId = 1;
    else if (iStateId == TUBS_DISABLED) iStateId = 4;
    INT index = (iPartId == TKP_THUMB) ? iStateId - 1 : iStateId + 3;

    if (!g_themeCache.trackbarthumb[index])
        if (!g_themeCache.CacheTrackBarThumb(iPartId, iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.trackbarthumb[index], pRect);
    return TRUE;
}

BOOL CThemeCache::CacheTrackBarThumb(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 3.f * scale;
    INT width = 10 * scale, height = 21 * scale;

    if (iPartId == TKP_THUMBVERT)
        width = std::exchange(height, width);
    
    if(!g_themeCache.CreateDIB(g_themeCache.trackbarthumb[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.trackbarthumb[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_COLOR_F fillColor = (iStateId == TUBS_HOT) ? IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight3) : 
                             (iStateId == TUBS_PRESSED) ? IsAccentColorPossibleD2D(60, 110, 180, SystemAccentColorLight1) :
                             (iStateId == TUBS_DISABLED) ? MyD2D1Color(96, 96, 96) : MyD2D1Color(64, 64, 64);
    D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->CreateSolidColorBrush(fillColor, &brush);
    pRenderTarget->BeginDraw();
    pRenderTarget->FillRoundedRectangle(&body, brush.Get());
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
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

    if (!g_themeCache.trackbarthumb[index])
        if (!g_themeCache.CacheTrackBarPointedThumb(iPartId, iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.trackbarthumb[index], pRect);
    return TRUE;
}

BOOL CThemeCache::CacheTrackBarPointedThumb(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 11 * scale, height = 19 * scale;

    if (iPartId == TKP_THUMBLEFT || iPartId == TKP_THUMBRIGHT)
        width = std::exchange(height, width);
    
    if(!g_themeCache.CreateDIB(g_themeCache.trackbarthumb[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.trackbarthumb[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_COLOR_F fillColor = (iStateId == TUBS_HOT) ? IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight3) : 
                             (iStateId == TUBS_PRESSED) ? IsAccentColorPossibleD2D(60, 110, 180, SystemAccentColorLight1) :
                             (iStateId == TUBS_DISABLED) ? MyD2D1Color(96, 96, 96) : MyD2D1Color(64, 64, 64);
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->CreateSolidColorBrush(fillColor, &brush);

    FLOAT cx = width * 0.5f;
    FLOAT cy = height * 0.5f;
    Microsoft::WRL::ComPtr<ID2D1PathGeometry> triangleGeo;
    Microsoft::WRL::ComPtr<ID2D1GeometrySink> sink;

    pRenderTarget->BeginDraw();
    if (iPartId == TKP_THUMBBOTTOM)
    {
        FLOAT tipHeight = height * 0.3f;
        FLOAT bodyHeight = height - tipHeight;
        FLOAT bodyRadius = 2.f * scale;

        D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(0, 0, width, bodyHeight), bodyRadius, bodyRadius);
        pRenderTarget->FillRoundedRectangle(body, brush.Get());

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
        pRenderTarget->FillGeometry(triangleGeo.Get(), brush.Get());
    }
    else if (iPartId == TKP_THUMBTOP)
    {
        FLOAT tipHeight = height * 0.3f;
        FLOAT bodyY = tipHeight;
        FLOAT bodyRadius = 2.f * scale;

        D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(0, bodyY, width, height), bodyRadius, bodyRadius);
        pRenderTarget->FillRoundedRectangle(body, brush.Get());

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

        pRenderTarget->FillGeometry(triangleGeo.Get(), brush.Get());
    }
    else if (iPartId == TKP_THUMBLEFT)
    {
        FLOAT tipWidth = width * 0.3f;
        FLOAT bodyRadius = 2.f * scale;

        D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(tipWidth, 0, width, height), bodyRadius, bodyRadius);
        pRenderTarget->FillRoundedRectangle(body, brush.Get());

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

        pRenderTarget->FillGeometry(triangleGeo.Get(), brush.Get());
    }
    else if (iPartId == TKP_THUMBRIGHT)
    {
        FLOAT tipWidth = width * 0.3f;
        FLOAT bodyWidth = width - tipWidth;
        FLOAT bodyRadius = 2.f * scale;

        D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(0, 0, bodyWidth, height), bodyRadius, bodyRadius);
        pRenderTarget->FillRoundedRectangle(body, brush.Get());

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

        pRenderTarget->FillGeometry(triangleGeo.Get(), brush.Get());
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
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
    
    if (!g_themeCache.progressbar[index])
        if (!g_themeCache.CacheProgressBar(iPartId, iStateId, index))
            return FALSE;
    if (iPartId == PP_FILL)
        DrawNineGridStretch(hdc, g_themeCache.progressbar[index], pRect, 8, 10, 8, 10);
    else if (iPartId == PP_FILLVERT)
        DrawNineGridStretch(hdc, g_themeCache.progressbar[index], pRect, 10, 8, 10, 8);
    else
        DrawNineGridStretch(hdc, g_themeCache.progressbar[index], pRect, 8, 8, 9, 9);
    return TRUE;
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

    if(!g_themeCache.CreateDIB(g_themeCache.progressbar[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { x, y, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.progressbar[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_RECT_F rect = D2D1::RectF(0, 0, width, height);
    D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(rect, cornerRadius, cornerRadius);

    pRenderTarget->BeginDraw();
    if (iPartId == PP_BAR || iPartId == PP_BARVERT ||
        iPartId == PP_TRANSPARENTBAR || iPartId == PP_TRANSPARENTBARVERT)
    {
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 96, 96), &brush);
        pRenderTarget->FillRoundedRectangle(rounded, brush.Get());
    }
    else if (iPartId == PP_CHUNK || iPartId == PP_CHUNKVERT)
    {
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        pRenderTarget->CreateSolidColorBrush(IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2), &brush);
        pRenderTarget->FillRoundedRectangle(rounded, brush.Get());
    }
    else if (iPartId == PP_FILL || iPartId == PP_FILLVERT)
    {
        BOOL isVertical = (iPartId == PP_FILLVERT);
        D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES props = {};
        props.startPoint = isVertical ? D2D1::Point2F(rect.right/2, rect.bottom)
                                      : D2D1::Point2F(rect.left, rect.bottom/2);
        props.endPoint   = isVertical ? D2D1::Point2F(rect.right/2, rect.top)
                                      : D2D1::Point2F(rect.right, rect.bottom/2);
        D2D1_GRADIENT_STOP stops[2];

        switch (iStateId)
        {
            case PBFS_NORMAL:
            {
                Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> solidBrush;
                pRenderTarget->CreateSolidColorBrush(IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2), &solidBrush);
                pRenderTarget->FillRoundedRectangle(rounded, solidBrush.Get());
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
            Microsoft::WRL::ComPtr<ID2D1GradientStopCollection> gradientStops;
            pRenderTarget->CreateGradientStopCollection(stops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &gradientStops);

            Microsoft::WRL::ComPtr<ID2D1LinearGradientBrush> gradientBrush;
            pRenderTarget->CreateLinearGradientBrush(props, gradientStops.Get(), &gradientBrush);

            pRenderTarget->FillRoundedRectangle(rounded, gradientBrush.Get());
        }
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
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
    
    if (!g_themeCache.indeterminatebar[index])
        if (!g_themeCache.CacheIndeterminateBar(iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.indeterminatebar[index], &overlayRect, 6, 6, 5, 5);
    return TRUE;
}

BOOL CThemeCache::CacheIndeterminateBar(INT iPartId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 3.f * scale;
    INT width = 12, height = 12;

    if (iPartId == PP_MOVEOVERLAYVERT)
        width = std::exchange(height, width);

    if(!g_themeCache.CreateDIB(g_themeCache.indeterminatebar[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = {0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.indeterminatebar[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->CreateSolidColorBrush(IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2), &brush);

    pRenderTarget->BeginDraw();
    pRenderTarget->FillRoundedRectangle(&rounded, brush.Get());
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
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

    if (!g_themeCache.listview[index])
    {
        if (index <= 6)
        {
            if (!g_themeCache.CacheListItem(iPartId, iStateId, index))
                return FALSE;
        }
        else
            if (!g_themeCache.CacheListGroupHeader(iPartId, iStateId, index))
                return FALSE;
    }
    DrawNineGridStretch(hdc, g_themeCache.listview[index], pRect, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheListItem(INT iPartId, INT iStateId, INT stateIndex)
{
    if (iPartId != THEMECLS_COMMONPROPS_PART && iPartId != LVP_LISTITEM)
        return FALSE;
    
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;

    if(!g_themeCache.CreateDIB(g_themeCache.listview[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.listview[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    if (iPartId == THEMECLS_COMMONPROPS_PART)
    {
        D2D1_RECT_F rect = D2D1::RectF(x, y, width, height);
        pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 96, 96), &brush);
        pRenderTarget->BeginDraw();
        pRenderTarget->FillRectangle(&rect, brush.Get());
        auto hr = pRenderTarget->EndDraw();
        if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    }
    else
    {
        D2D1_COLOR_F fillColor, borderColor;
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
        pRenderTarget->CreateSolidColorBrush(fillColor, &brush);
        pRenderTarget->BeginDraw();
        pRenderTarget->FillRoundedRectangle(&rounded, brush.Get());

        if (iStateId == LISS_HOTSELECTED || iStateId == LISS_NORMAL || iStateId == LISS_DISABLED)
        {
            x = y = 1.f;
            width = height -= 1.f;
            rounded = D2D1::RoundedRect(D2D1::RectF(x, y, width , height), cornerRadius - 1.f, cornerRadius - 1.f);
            brush->SetColor(borderColor);
            pRenderTarget->DrawRoundedRectangle(&rounded, brush.Get(), 2.f * scale);
        }
        auto hr = pRenderTarget->EndDraw();
        if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    }
    return TRUE;
}

BOOL CThemeCache::CacheListGroupHeader(INT iPartId, INT iStateId, INT stateIndex)
{
    if (iPartId != LVP_GROUPHEADER && iPartId != LVP_GROUPHEADERLINE && iPartId != LVP_COLUMNDETAIL)
        return FALSE;

    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = (iPartId == LVP_COLUMNDETAIL) ? 2 : 18, height = (iPartId == LVP_COLUMNDETAIL) ? 1 : 18;

    if (!g_themeCache.CreateDIB(g_themeCache.listview[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.listview[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    if (iPartId == LVP_COLUMNDETAIL)
    {
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        pRenderTarget->CreateSolidColorBrush(MyD2D1Color(128, 160, 160, 160), &brush);

        pRenderTarget->BeginDraw();
        pRenderTarget->DrawLine(D2D1_POINT_2F(width, y), D2D1_POINT_2F(width, height), brush.Get());
        auto hr = pRenderTarget->EndDraw();
        if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    }
    else if (iPartId == LVP_GROUPHEADER)
    {
        D2D1_COLOR_F fillColor = {};
        D2D1_COLOR_F borderColor = {};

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
        D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(D2D1::RectF(x, y, width , height), cornerRadius, cornerRadius);
        pRenderTarget->BeginDraw();
        if (iStateId != LVGHL_CLOSESELECTEDNOTFOCUSED)
        {
            pRenderTarget->CreateSolidColorBrush(fillColor, &brush);
            pRenderTarget->FillRoundedRectangle(&rounded, brush.Get());
        }

        if (iStateId == LVGHL_CLOSESELECTEDNOTFOCUSED || iStateId == LVGHL_CLOSESELECTEDNOTFOCUSEDHOT)
        {
            x = y = 1.f;
            width = height -= 1.f;
            rounded = D2D1::RoundedRect(D2D1::RectF(x, y, width , height), cornerRadius - 1.f, cornerRadius - 1.f);
            pRenderTarget->CreateSolidColorBrush(borderColor, &brush);
            pRenderTarget->DrawRoundedRectangle(&rounded, brush.Get(), 2.f * scale);
        }
        auto hr = pRenderTarget->EndDraw();
        if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    }
    else
    {
        D2D1_RECT_F rect = D2D1::RectF(x, y, width, height);
        pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 160, 160, 160), &brush);
        pRenderTarget->BeginDraw();
        pRenderTarget->FillRectangle(&rect, brush.Get());
        auto hr = pRenderTarget->EndDraw();
        if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    }
    return TRUE;
}

BOOL PaintTreeViewButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != THEMECLS_COMMONPROPS_PART && iPartId != TVP_TREEITEM))
        return FALSE;
    
    INT index = (iPartId == THEMECLS_COMMONPROPS_PART) ? 0 : (iStateId == TREIS_HOT) ? 1 : (iStateId == TREIS_SELECTED) ? 2 :
                (iStateId == TREIS_SELECTEDNOTFOCUS) ? 3 : 4;

    if (!g_themeCache.treeview[index])
        if (!g_themeCache.CacheTreeViewButton(iPartId, iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.treeview[index], pRect, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheTreeViewButton(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 5.f * scale;
    FLOAT x = 0, y = 0;
    INT width = 18, height = 18;

    if (!g_themeCache.CreateDIB(g_themeCache.treeview[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.treeview[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(D2D1::RectF(x, y, width, height), cornerRadius, cornerRadius);
    pRenderTarget->BeginDraw();
    if (iPartId == THEMECLS_COMMONPROPS_PART)
    {
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> borderBrush;
        pRenderTarget->CreateSolidColorBrush(MyD2D1Color(96, 96, 96), &borderBrush);
        pRenderTarget->FillRectangle(D2D1::RectF(x, y, width, height), borderBrush.Get());
    }
    else if (iPartId == TVP_TREEITEM)
    {
        D2D1_COLOR_F fillColor = (iStateId == TREIS_HOT)              ? MyD2D1Color(96, 144, 144, 144) : 
                                 (iStateId == TREIS_SELECTED)         ? MyD2D1Color(64, 144, 144, 144) :
                                 (iStateId == TREIS_SELECTEDNOTFOCUS) ? MyD2D1Color(32, 144, 144, 144) :
                                                                        //TREIS_HOTSELECTED
                                                                        MyD2D1Color(64, 144, 144, 144); 

        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        pRenderTarget->CreateSolidColorBrush(fillColor, &brush);
        pRenderTarget->FillRoundedRectangle(&roundedRect, brush.Get());

        if (iStateId == TREIS_SELECTED || iStateId == TREIS_SELECTEDNOTFOCUS || iStateId == TREIS_HOTSELECTED)
        {
            FLOAT pillOffsetY = 7, pillWidth = round(3.4f + scale), pillRadius = round(1.4f + scale);
            brush->SetColor(IsAccentColorPossibleD2D(102, 206, 255, SystemAccentColorLight2));
            pRenderTarget->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, y + pillOffsetY, x + pillWidth, height - pillOffsetY), pillRadius, pillRadius),brush.Get());
        }
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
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

    INT index = (iPartId == TVP_GLYPH) ? index = iStateId - 1 : index = iStateId + 1;
    index = (ExplorerTreeView) ? index + 4 : index;

    if (!g_themeCache.treeviewglyph[index])
        if (!g_themeCache.CacheTreeViewGlyph(iPartId, iStateId, index, ExplorerTreeView))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.treeviewglyph[index], pRect);
    return TRUE;
}

BOOL CThemeCache::CacheTreeViewGlyph(INT iPartId, INT iStateId, INT stateIndex, BOOL ExplorerTreeView)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 9 * scale;
    INT height = 9 * scale;

    if (ExplorerTreeView)
        width = height = 16 * scale;

    if (!g_themeCache.CreateDIB(g_themeCache.treeviewglyph[stateIndex], width, height))
        return FALSE;

    RECT rc {0, 0, width, height};
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.treeviewglyph[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_COLOR_F arrowColor;
    if (iPartId == TVP_HOTGLYPH) {
        if (iStateId == HGLPS_CLOSED) arrowColor =  MyD2D1Color(255, 255, 255);
        else if (iStateId == HGLPS_OPENED) arrowColor = (g_IsSysThemeDarkMode) ? MyD2D1Color(192, 192, 192) : MyD2D1Color(128, 128, 128);
    }
    else if (iPartId == TVP_GLYPH) {
        if (iStateId == GLPS_CLOSED) arrowColor = (g_IsSysThemeDarkMode) ? MyD2D1Color(148, 148, 148) : MyD2D1Color(64, 64, 64);
        else if (iStateId == GLPS_OPENED) arrowColor = MyD2D1Color(255, 255, 255);
    }

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> arrowBrush;
    pRenderTarget->CreateSolidColorBrush(arrowColor, &arrowBrush);

    FLOAT centerX = width / 2.f;
    FLOAT centerY = height / 2.f;
    FLOAT arrowLength = (ExplorerTreeView) ? width * 0.3f : width * 0.55f;
    // 60 degrees
    FLOAT dx = arrowLength * 0.866f;
    FLOAT dy = arrowLength * 0.5f;

    D2D1_POINT_2F ptTip, ptLeft, ptRight;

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

    pRenderTarget->BeginDraw();

    pRenderTarget->DrawLine(ptLeft, ptTip, arrowBrush.Get(), 1.5f * scale);
    pRenderTarget->DrawLine(ptRight, ptTip, arrowBrush.Get(), 1.5f * scale);

    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintItemsView(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != 1 && iPartId != 3 && iPartId != 6
        && (iPartId != 4 && (iStateId == 11 || iStateId == 12))))
        return FALSE;

    INT index = (iPartId == 1 && (iStateId % 2 == 1)) ? 0 :
                (iPartId == 1 && (iStateId % 2 == 0)) ? 1 : (iPartId == 6) ? iStateId + 1 : iStateId + 3;
    
    // New DarkTheme file conflict dialog buttons
    if (iPartId == 4 && iStateId == 11)
        return PaintListView(hdc, 1, 6, pRect);
    else if (iPartId == 4 && iStateId == 12)
        return PaintListView(hdc, 1, 2, pRect);
    
    if (index < 0 || index >= (INT)g_themeCache.itemsview.size())
        return FALSE;

    if (!g_themeCache.itemsview[index])
        if (!g_themeCache.CacheItemsView(iPartId, iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.itemsview[index], pRect, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheItemsView(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;

    if(!g_themeCache.CreateDIB(g_themeCache.itemsview[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { x, y, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.itemsview[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    x = y += 1;
    width = height -= 1;

    pRenderTarget->BeginDraw();
    if (iPartId == 1)
    {
        if (iStateId == 1 || iStateId == 3)
        {
            D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x, y, width, height), cornerRadius, cornerRadius);
            Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
            pRenderTarget->CreateSolidColorBrush(IsAccentColorPossibleD2D(0, 96, 188, SystemAccentColorLight2), &brush);
            pRenderTarget->FillRoundedRectangle(rect, brush.Get());

            brush->SetColor(IsAccentColorPossibleD2D(0, 120, 215, SystemAccentColorLight2));
            pRenderTarget->DrawRoundedRectangle(rect, brush.Get(), 2.0f * scale);
        }
        else if (iStateId == 2 || iStateId == 4)
        {
            D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x, y, width, height), cornerRadius, cornerRadius);
            Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
            pRenderTarget->CreateSolidColorBrush(IsAccentColorPossibleD2D(0, 96, 188, SystemAccentColorLight2), &fillBrush);
            pRenderTarget->FillRoundedRectangle(rect, fillBrush.Get());
        }
    }
    else if (iPartId == 3 || iPartId == 6)
    {
        if (iStateId == 1)
        {
            FLOAT radius = (iPartId == 6) ? 2.f * scale : 3.f * scale;
            D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x, y, width, height), radius, radius);
            Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> borderBrush;
            pRenderTarget->CreateSolidColorBrush(MyD2D1Color(255, 255, 255), &borderBrush);
            pRenderTarget->DrawRoundedRectangle(rect, borderBrush.Get(), 2.0f * scale);
        }
        else if (iStateId == 2)
        {
            D2D1_ROUNDED_RECT rect = D2D1::RoundedRect(D2D1::RectF(x-1, y-1, width+1, height+1), cornerRadius, cornerRadius);
            Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
            pRenderTarget->CreateSolidColorBrush(MyD2D1Color(128, 144, 144, 144), &fillBrush);
            pRenderTarget->FillRoundedRectangle(rect, fillBrush.Get());
        }
    }

    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintHeader(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || iPartId != HP_HEADERITEM)
        return FALSE;

    if (iStateId % 3 == 1) return TRUE;
    INT index = (iStateId % 3 == 2) ? 0 : 1;
    
    if (!g_themeCache.header[index])
        if (!g_themeCache.CacheHeader(iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.header[index], pRect, 12, 0, 11, 12);
    return TRUE;
}

BOOL CThemeCache::CacheHeader(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 6.f * scale;
    INT x = 0, y = 0;
    INT width = 24, height = 24;

    if(!g_themeCache.CreateDIB(g_themeCache.header[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { x, y, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.header[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    D2D1_COLOR_F fillColor;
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
    Microsoft::WRL::ComPtr<ID2D1PathGeometry> geometry;
    Microsoft::WRL::ComPtr<ID2D1GeometrySink> sink;
    pRenderTarget->BeginDraw();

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
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->CreateSolidColorBrush(fillColor, &brush);
    pRenderTarget->FillGeometry(geometry.Get(), brush.Get());

    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintPreviewPaneSeparator(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != 3 && iPartId != 4))
        return FALSE;

    if (!g_themeCache.previewseparator[0])
        if (!g_themeCache.CachePreviewPaneSeparator())
            return FALSE;
    
    RECT rc{pRect->left+1, pRect->top, pRect->right, pRect->bottom};
    DrawNineGridStretch(hdc, g_themeCache.previewseparator[0], &rc, 1, 0, 0, 0);
    return TRUE;
}

BOOL CThemeCache::CachePreviewPaneSeparator()
{
    INT x = 0, y = 0;
    INT width = 3, height = 3;
    if(!g_themeCache.CreateDIB(g_themeCache.previewseparator[0], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { x, y, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.previewseparator[0], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->CreateSolidColorBrush(g_IsSysThemeDarkMode ? MyD2D1Color(128, 160, 160, 160) : MyD2D1Color(128, 0, 0, 0), &brush);

    pRenderTarget->BeginDraw();
    pRenderTarget->DrawLine(D2D1_POINT_2F(x, y), D2D1_POINT_2F(x, height), brush.Get());
    auto hr = pRenderTarget->EndDraw();

    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintModuleButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if ((iPartId != 3) || !g_d2dFactory)
        return FALSE;
    // Let windows theme paint its (transparent) buttons
    if (iStateId == 1 || iStateId == 6) return FALSE;
    INT index = iStateId - 2; 

    if (!g_themeCache.modulebutton[index])
        if (!g_themeCache.CacheModuleButton(iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.modulebutton[index], pRect, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheModuleButton(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;

    if(!g_themeCache.CreateDIB(g_themeCache.modulebutton[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { x, y, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.modulebutton[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    D2D1_COLOR_F fillColor;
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

    pRenderTarget->BeginDraw();
    if (iStateId != 4)
    {
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
        pRenderTarget->CreateSolidColorBrush(fillColor, &fillBrush);
        pRenderTarget->FillRoundedRectangle(&roundedRect, fillBrush.Get());
    }
    if (iStateId == 4 || iStateId == 5)
    {
        Border2pxOffset += 1.f;
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> borderBrush;
        pRenderTarget->CreateSolidColorBrush(borderColor, &borderBrush);
        pRenderTarget->DrawRoundedRectangle(&roundedRect, borderBrush.Get(), Border2pxOffset);
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintModuleLocation(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if ((iPartId != 9) || !g_d2dFactory)
        return FALSE;
    if (iStateId == 6) return FALSE;
    INT index = iStateId - 1; 

    if (!g_themeCache.modulelocationbutton[index])
        if (!g_themeCache.CacheModuleLocationButton(iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.modulelocationbutton[index], pRect, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheModuleLocationButton(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;
    if(!g_themeCache.CreateDIB(g_themeCache.modulelocationbutton[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { x, y, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.modulelocationbutton[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_COLOR_F fillColor;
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

    pRenderTarget->BeginDraw();
    if (iStateId != 4)
    {
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
        pRenderTarget->CreateSolidColorBrush(fillColor, &fillBrush);
        pRenderTarget->FillRoundedRectangle(&roundedRect, fillBrush.Get());
    }

    Border2pxOffset += 1.f;
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> borderBrush;
    pRenderTarget->CreateSolidColorBrush(borderColor, &borderBrush);
    pRenderTarget->DrawRoundedRectangle(&roundedRect, borderBrush.Get(), Border2pxOffset);

    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintModuleSplitButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != 4 && iPartId != 5))
        return FALSE;
    if (iStateId == 1 || iStateId == 6) return FALSE;
    INT index = (iPartId == 4) ? iStateId - 2 : iStateId + 2; 

    if (!g_themeCache.modulesplitbutton[index])
        if (!g_themeCache.CacheModuleSplitButton(iPartId, iStateId, index))
            return FALSE;
    RECT newRc = (iPartId == 4 && iStateId == 4) ? RECT{pRect->left, pRect->top, pRect->right+2, pRect->bottom} : *pRect;
    DrawNineGridStretch(hdc, g_themeCache.modulesplitbutton[index], &newRc, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheModuleSplitButton(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 18, height = 18;

    if(!g_themeCache.CreateDIB(g_themeCache.modulesplitbutton[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { x, y, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.modulesplitbutton[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    D2D1_COLOR_F fillColor;
    if (iStateId == 2) fillColor = MyD2D1Color(96, 144, 144, 144);
    else if (iStateId == 3 || iStateId == 5) fillColor = MyD2D1Color(64, 144, 144, 144);
    if (iStateId == 4) {
        y = x += 1.f;
        width = height -= 1;
    }

    pRenderTarget->BeginDraw();
    if (iPartId == 4)
    {
        Microsoft::WRL::ComPtr<ID2D1PathGeometry> path;
        Microsoft::WRL::ComPtr<ID2D1GeometrySink> sink;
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

        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        if (iStateId == 2 || iStateId == 3 || iStateId == 5)
        {
            pRenderTarget->CreateSolidColorBrush(fillColor, &brush);
            pRenderTarget->FillGeometry(path.Get(), brush.Get());
        }
        else if (iStateId == 4)
        {
            pRenderTarget->CreateSolidColorBrush(MyD2D1Color(255, 255, 255), &brush);
            pRenderTarget->DrawGeometry(path.Get(), brush.Get(), 2.f * scale);
        }
    }
    else if (iPartId == 5)
    {
        Microsoft::WRL::ComPtr<ID2D1PathGeometry> path;
        Microsoft::WRL::ComPtr<ID2D1GeometrySink> sink;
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

        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
        if (iStateId == 2 || iStateId == 3 || iStateId == 5)
        {
            pRenderTarget->CreateSolidColorBrush(fillColor, &brush);
            pRenderTarget->FillGeometry(path.Get(), brush.Get());
        }
        else if (iStateId == 4)
        {
            pRenderTarget->CreateSolidColorBrush(MyD2D1Color(255, 255, 255), &brush);
            pRenderTarget->DrawGeometry(path.Get(), brush.Get(), 2.f * scale);
        }
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintNavigationButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory)
        return FALSE;
    INT index = (iPartId == NAV_BACKBUTTON) ? iStateId - 1 : (iPartId == NAV_FORWARDBUTTON) ? iStateId + 3 : iStateId + 7;

    if (!g_themeCache.navigationbutton[index])
        if (!g_themeCache.CacheNavigationButton(iPartId, iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.navigationbutton[index], pRect);
    return TRUE;
}

BOOL CThemeCache::CacheNavigationButton(INT iPartId, INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT x = 0, y = 0;
    INT width = 30 * scale, height = 30 * scale;
    
    if (iPartId == NAV_MENUBUTTON)
        width = 13 * scale, height = 27 * scale;
    
    if(!g_themeCache.CreateDIB(g_themeCache.navigationbutton[stateIndex], width, height))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { x, y, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.navigationbutton[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    D2D1_COLOR_F fillColor, arrowColor;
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
    pRenderTarget->BeginDraw();

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
    pRenderTarget->CreateSolidColorBrush(fillColor, &fillBrush);
    pRenderTarget->FillRoundedRectangle(&Rect, fillBrush.Get());

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> arrowBrush;
    pRenderTarget->CreateSolidColorBrush(arrowColor, &arrowBrush);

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
        arrowBrush.Get(), 1.5f
        );
        
        pRenderTarget->DrawLine(
            D2D1::Point2F(tailEndX + headOffset, centerY + headOffset),
            D2D1::Point2F(tailEndX, centerY),
            arrowBrush.Get(), 1.5f
        );

        pRenderTarget->DrawLine(
            D2D1::Point2F(tailEndX + headOffset, centerY - headOffset),
            D2D1::Point2F(tailEndX, centerY),
            arrowBrush.Get(), 1.5f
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
        arrowBrush.Get(), 1.5f
        );
        
        pRenderTarget->DrawLine(
            D2D1::Point2F(tailEndX - headOffset, centerY - headOffset),
            D2D1::Point2F(tailEndX, centerY),
            arrowBrush.Get(), 1.5f
        );

        pRenderTarget->DrawLine(
            D2D1::Point2F(tailEndX - headOffset, centerY + headOffset),
            D2D1::Point2F(tailEndX, centerY),
            arrowBrush.Get(), 2.f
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

        pRenderTarget->DrawLine(ptLeft, ptTip, arrowBrush.Get(), 2.f);
        pRenderTarget->DrawLine(ptRight, ptTip, arrowBrush.Get(), 2.f);
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintToolbarButton(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || (iPartId != TP_BUTTON && iPartId != TP_DROPDOWNBUTTON && iPartId != TP_SPLITBUTTON))
        return FALSE;
    if (iStateId == TS_NORMAL || iStateId == TS_DISABLED || iStateId == TS_NEARHOT) return FALSE;

    INT index = (iStateId == TS_HOTCHECKED) ? 0 : (iStateId == TS_PRESSED) ? 1 : (iStateId == TS_CHECKED) ? 2 : 3;

    if (!g_themeCache.toolbarbutton[index])
        if (!g_themeCache.CacheToolbarButton(iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.toolbarbutton[index], pRect, 9, 9, 8, 8);
    return TRUE;
}

BOOL CThemeCache::CacheToolbarButton(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT width = 18, height = 18;

    if (!g_themeCache.CreateDIB(g_themeCache.toolbarbutton[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.toolbarbutton[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    D2D1_COLOR_F fillColor = (iStateId == TS_HOT || iStateId == TS_OTHERSIDEHOT) ? MyD2D1Color(96, 144, 144, 144) :
                             (iStateId == TS_PRESSED || iStateId == TS_CHECKED) ? MyD2D1Color(64, 144, 144, 144) : MyD2D1Color(80, 144, 144, 144);

    pRenderTarget->BeginDraw();

    D2D1_ROUNDED_RECT Rect = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
    pRenderTarget->CreateSolidColorBrush(fillColor, &fillBrush);
    pRenderTarget->FillRoundedRectangle(&Rect, fillBrush.Get());

    if (iStateId == TS_HOTCHECKED || iStateId == TS_CHECKED)
    {
        FLOAT pillOffset = width * 0.2f;
        D2D1_COLOR_F pillColor = IsAccentColorPossibleD2D(105, 205, 255, SystemAccentColorLight2);
        fillBrush->SetColor(pillColor);
        pRenderTarget->DrawLine(D2D1::Point2F(pillOffset, height-1), D2D1::Point2F(width - pillOffset, height-1), fillBrush.Get(), 2.0f);
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintToolbarSplitDropDown(HDC hdc, INT iPartId,  INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || iPartId != TP_SPLITBUTTONDROPDOWN)
        return FALSE;
    
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 4.f * scale;
    INT width = RECTWIDTH(pRect), height = RECTHEIGHT(pRect);

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    if (FAILED(CreateBoundD2DRenderTarget(hdc, pRect, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    D2D1_COLOR_F fillColor = (iStateId == TS_HOT || iStateId == TS_HOTCHECKED || iStateId == TS_OTHERSIDEHOT) ? MyD2D1Color(96, 144, 144, 144) : 
                             (iStateId == TS_PRESSED || iStateId == TS_CHECKED) ? MyD2D1Color(64, 144, 144, 144) : MyD2D1Color(0, 0, 0, 0);

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->CreateSolidColorBrush(fillColor, &brush);
    
    D2D1_ROUNDED_RECT Rect = D2D1::RoundedRect(D2D1::RectF(1.f, 0.f, (FLOAT)width, (FLOAT)height),cornerRadius, cornerRadius);
    FLOAT centerX = width/2.f + 1;
    FLOAT centerY = height/2.f;

    FLOAT arrowLen = width * .25f;
    FLOAT dx = arrowLen * 0.707f;

    pRenderTarget->BeginDraw();

    pRenderTarget->FillRoundedRectangle(&Rect, brush.Get());
    if (iStateId == TS_DISABLED) 
        brush->SetColor(MyD2D1Color(64, 64, 64));
    else
        brush->SetColor( g_IsSysThemeDarkMode ?  MyD2D1Color(255, 255, 255) : MyD2D1Color(0, 0, 0));

    if (iStateId == TS_PRESSED) {
        pRenderTarget->DrawLine(D2D1::Point2F(centerX , centerY + arrowLen/2.f), D2D1::Point2F(centerX - dx , centerY - arrowLen/2.f), brush.Get(), scale * 1.5f);
        pRenderTarget->DrawLine(D2D1::Point2F(centerX , centerY + arrowLen/2.f), D2D1::Point2F(centerX + dx, centerY - arrowLen/2.f), brush.Get(), scale * 1.5f);
    }
    else {
        pRenderTarget->DrawLine(D2D1::Point2F(centerX + arrowLen/2.f, centerY), D2D1::Point2F(centerX - arrowLen/2.f, centerY - dx), brush.Get(), scale * 1.5f);
        pRenderTarget->DrawLine(D2D1::Point2F(centerX + arrowLen/2.f, centerY), D2D1::Point2F(centerX - arrowLen/2.f, centerY + dx), brush.Get(), scale * 1.5f);
    }

    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintAddressBand(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || iPartId != 1)
        return FALSE;
    INT index = iStateId - 1;

    if (!g_themeCache.addressband[index])
        if (!g_themeCache.CacheAddressBand(iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.addressband[index], pRect, 12, 12, 11, 11);
    return TRUE;
}

BOOL CThemeCache::CacheAddressBand(INT iStateId, INT stateIndex)
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    FLOAT cornerRadius = 5.f * scale;
    INT width = 24, height = 24;

    if (!g_themeCache.CreateDIB(g_themeCache.addressband[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.addressband[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    D2D1_COLOR_F fillColor, borderColor;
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
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
    pRenderTarget->CreateSolidColorBrush(fillColor, &fillBrush);

    pRenderTarget->BeginDraw();

    pRenderTarget->FillRoundedRectangle(&Rect, fillBrush.Get());
    fillBrush->SetColor(borderColor);
    pRenderTarget->DrawLine(D2D1::Point2F(cornerRadius/2, height-.5f), D2D1::Point2F(width-cornerRadius/2, height-.5f), fillBrush.Get());
    pRenderTarget->DrawLine(D2D1::Point2F(cornerRadius/2 - 1.5f, height-1.5f), D2D1::Point2F(width - cornerRadius/2 + 1.5f, height-1.5f), fillBrush.Get());

    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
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

    if (!g_themeCache.menuitem[index])
        if (!g_themeCache.CacheMenuItem(iPartId, iStateId, index))
            return FALSE;
    if (iPartId != MENU_POPUPSEPARATOR)
        DrawNineGridStretch(hdc, g_themeCache.menuitem[index], pRect, 9, 9, 8, 8);
    else
        DrawNineGridStretch(hdc, g_themeCache.menuitem[index], pRect, 1, 5, 0, 0);
    return TRUE;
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

    if (!g_themeCache.CreateDIB(g_themeCache.menuitem[indexState], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.menuitem[indexState], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    pRenderTarget->BeginDraw();
    
    if (iPartId == MENU_POPUPITEM || iPartId == 27)
    {
        D2D1_COLOR_F fillColor = IsAccentColorPossibleD2D(0, 160, 255, SystemAccentColorLight1);
        D2D1_ROUNDED_RECT Rect = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
        pRenderTarget->CreateSolidColorBrush(fillColor, &fillBrush);
        pRenderTarget->FillRoundedRectangle(&Rect, fillBrush.Get());
    }
    else if (iPartId == MENU_POPUPSEPARATOR) {
        D2D1_COLOR_F lineColor = (g_IsSysThemeDarkMode) ? MyD2D1Color(96, 255, 255, 255) : MyD2D1Color(64, 0, 0, 0);
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> lineBrush;
        pRenderTarget->CreateSolidColorBrush(lineColor, &lineBrush);

        pRenderTarget->DrawLine({0, (FLOAT)height/2}, {(FLOAT)width, (FLOAT)height/2}, lineBrush.Get());
    }
    else {
        D2D1_COLOR_F fillColor = (iStateId == MBI_PUSHED) ? MyD2D1Color(64, 144, 144, 144) : MyD2D1Color(128, 96, 96, 96);
        D2D1_ROUNDED_RECT Rect = D2D1::RoundedRect(D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius);
        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
        pRenderTarget->CreateSolidColorBrush(fillColor, &fillBrush);
        pRenderTarget->FillRoundedRectangle(&Rect, fillBrush.Get());
    }
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintDragDrop(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory || iPartId != DD_IMAGEBG)
        return FALSE;

    if (!g_themeCache.dragdrop[0])
        if (!g_themeCache.CacheDragDrop())
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.dragdrop[0], pRect);
    return TRUE;
}

BOOL CThemeCache::CacheDragDrop()
{
    FLOAT scale = (FLOAT)g_Dpi / USER_DEFAULT_SCREEN_DPI;
    INT width = 108, height = 108;
    FLOAT cornerRadius = 4.f * scale;

    if (!g_themeCache.CreateDIB(g_themeCache.dragdrop[0], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.dragdrop[0], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_ROUNDED_RECT roundedRect = { D2D1::RectF(0, 0, width, height), cornerRadius, cornerRadius};
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->BeginDraw();

    pRenderTarget->CreateSolidColorBrush(MyD2D1Color(128, 96, 96, 96), &brush);
    pRenderTarget->FillRoundedRectangle(&roundedRect, brush.Get());

    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
}

BOOL PaintSpinArrowGlyph(HDC hdc, INT iPartId, INT iStateId, LPCRECT pRect)
{
    if (!g_d2dFactory)
        return FALSE;

    INT width = RECTWIDTH(pRect);
    INT height = RECTHEIGHT(pRect);

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    if (FAILED(CreateBoundD2DRenderTarget(hdc, pRect, g_d2dFactory, &pRenderTarget)))
        return FALSE;

    D2D1_COLOR_F arrowColor =
        (iStateId == UPS_HOT)      ? MyD2D1Color(255, 255, 255) :
        (iStateId == UPS_PRESSED)  ? MyD2D1Color(128, 128, 128)  :
        (iStateId == UPS_DISABLED) ? MyD2D1Color(64, 64, 64)  :
                                     MyD2D1Color(192, 192, 192);

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> arrowBrush;
    pRenderTarget->CreateSolidColorBrush(arrowColor, &arrowBrush);

    FLOAT centerX = width / 2.f;
    FLOAT centerY = height / 2.f;
    FLOAT arrowLength = (iPartId == SPNP_UP || iPartId == SPNP_DOWN) ? std::min(width, height) * 0.5f
                        : std::min(width, height) * 0.3f;
    FLOAT dx = arrowLength * 0.866f;
    FLOAT dy = arrowLength * .5f;

    D2D1_POINT_2F ptTip, ptLeft, ptRight;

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

    pRenderTarget->BeginDraw();

    pRenderTarget->DrawLine(ptLeft, ptTip, arrowBrush.Get(), 1.5f);
    pRenderTarget->DrawLine(ptRight, ptTip, arrowBrush.Get(), 1.5f);
    
    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
    return TRUE;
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

    if (!g_themeCache.spin[index])
        if (!g_themeCache.CacheSpinButton(iPartId, iStateId, index))
            return FALSE;
    DrawNineGridStretch(hdc, g_themeCache.spin[index], pRect, 6, 5, 6, 5);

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

    if (!g_themeCache.CreateDIB(g_themeCache.spin[stateIndex], width, height))
        return FALSE;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    RECT rc = { 0, 0, width, height};
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.spin[stateIndex], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    D2D1_ROUNDED_RECT roundedRect = {{0.f, 0.f, (FLOAT)width, (FLOAT)height}, cornerRadius, cornerRadius};
    D2D1_RECT_F Rect = {0.f, 0.f, (FLOAT)width, (FLOAT)height};

    D2D1_COLOR_F fillColor =
        (iStateId == UPS_HOT)      ? MyD2D1Color(128, 96, 96, 96) :
        (iStateId == UPS_PRESSED)  ? MyD2D1Color(180, 60, 60, 60)  :
        (iStateId == UPS_DISABLED) ? MyD2D1Color(160, 0, 0, 0)  :
                                     MyD2D1Color(96, 80, 80, 80);

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> fillBrush;
    pRenderTarget->CreateSolidColorBrush(fillColor, &fillBrush);

    pRenderTarget->BeginDraw();

    if (iPartId == SPNP_UP || iPartId == SPNP_DOWN)
        pRenderTarget->FillRectangle(&Rect, fillBrush.Get());
    else
        pRenderTarget->FillRoundedRectangle(&roundedRect, fillBrush.Get());

    auto hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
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
    const ThemeClass ThemeClassName = GetThemeClass(hTheme);

    if (ThemeClassName == L"ScrollBar")
    {
        if (PaintScroll(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintScrollBarArrows(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Button")
    {
        if (PaintPushButton(hdc, iPartId, iStateId, pRect, pClipRect))
            return S_OK;
        else if (PaintRadioButton(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintCheckBox(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintCommandLink(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintCommandLinkGlyph(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (iPartId == BP_GROUPBOX)
        {
            HTHEME hThemeGroupBox = nullptr;
            if (hTheme == SetThemeHandle(WindowFromDC(hdc), hThemeGroupBox, L"Button"))
            {
                if (PaintGroupBox(hdc, iPartId, iStateId, pRect, pClipRect)) {
                    CloseThemeData(hThemeGroupBox);
                    return S_OK;
                }
            }
            
            if (hThemeGroupBox)
                CloseThemeData(hThemeGroupBox);
        }
    }
    else if (ThemeClassName == L"Tab")
    {
        if (PaintTab(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"ComboBox")
    {
        // The Win32 address bar uses both the "Combobox" and "ComboBox" theme classes along with other classes
        // ComboBox is used when the address bar is selected, while combobox is used when the drop-down window is open
        if (SanitizeAddressCombobox(hTheme, hdc, iPartId, iStateId))
            return S_OK;
        else if (PaintDropDownArrow(hdc, iPartId, iStateId, pRect, TRUE))
            return S_OK;
    }
    else if (ThemeClassName == L"Combobox")
    {
        if (PaintCombobox(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintDropDownArrow(hdc, iPartId, iStateId, pRect, FALSE))
            return S_OK;
    }
    else if (ThemeClassName == L"Listbox")
    {
        if (PaintListBox(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Edit")
    {
        if (PaintEditBox(hTheme, hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"TrackBar")
    {
        if (PaintTrackbar(hdc, iPartId, iStateId, pRect))
            return S_OK;
        if (PaintTrackbarThumb(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintTrackBarPointedThumb(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Progress")
    {
        // The exported GetThemeClass function does not provide
        // full string of theme class names of derived theme classes
        // Use the OpenThemeData API instead.
        HTHEME hThemeProgress = NULL;
        if (hTheme == SetThemeHandle(WindowFromDC(hdc), hThemeProgress, L"Indeterminate::Progress"))
        {
            if (PaintIndeterminateProgressBar(hdc, iPartId, iStateId, pRect))
            {
                CloseThemeData(hThemeProgress);
                return S_OK;
            }
            CloseThemeData(hThemeProgress);
        }
        else if (PaintProgressBar(hdc, iPartId, iStateId, pRect)) 
        {
            CloseThemeData(hThemeProgress);
            return S_OK;
        }
        if (hThemeProgress)
            CloseThemeData(hThemeProgress);
    } 
    else if (ThemeClassName == L"ListView")
    {
        if (PaintListView(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"TreeView")
    {
        if (PaintTreeViewButton(hdc, iPartId, iStateId, pRect))
            return S_OK;
        if (PaintTreeViewGlyph(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Header")
    {
        if (PaintHeader(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Navigation")
    {
        if (PaintNavigationButton(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Toolbar")
    {
        HTHEME hThemeToolbar = NULL;
        if (SetThemeHandle(WindowFromDC(hdc), hThemeToolbar, L"BB::Toolbar"))
        {
            if (PaintToolbarSplitDropDown(hdc, iPartId, iStateId, pRect)) {
                CloseThemeData(hThemeToolbar);
                return S_OK;
            }
        }
        if (PaintToolbarButton(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"AddressBand" || ThemeClassName == L"SearchBox")
    {
        if (PaintAddressBand(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Menu")
    {
        if (PaintMenu(hdc, iPartId, iStateId, pRect))
            return S_OK;
        // Force menu white glyphs
        else if (iPartId <= MENU_SYSTEMRESTORE && iPartId >= MENU_SYSTEMCLOSE && g_IsSysThemeDarkMode) {
            HTHEME hThemeMenu = NULL;
            if (SetThemeHandle(WindowFromDC(hdc), hThemeMenu, L"DarkMode::Menu")) {
                auto hr = DrawThemeBackground_orig(hThemeMenu, hdc, iPartId, iStateId, pRect, pClipRect);
                CloseThemeData(hThemeMenu);
                return hr;
            }
        }
    }
    else if (ThemeClassName == L"DragDrop")
    {
        if (PaintDragDrop(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Spin")
    {
        if (PaintSpin(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }

    HRESULT hr = DrawThemeBackground_orig(hTheme, hdc, iPartId, iStateId, pRect, pClipRect);
    
    if((ThemeClassName == L"Rebar" && (iPartId == RP_BAND || iPartId == RP_BACKGROUND) && iStateId == 0)
        || (ThemeClassName == L"Header" && (iPartId == THEMECLS_COMMONPROPS_PART || (iPartId == HP_HEADERITEM && (iStateId == HIS_NORMAL || iStateId == HIS_SORTEDNORMAL || iStateId == HIS_ICONNORMAL))))
        || (ThemeClassName == L"TaskDialog" && iPartId == TDLG_FOOTNOTEPANE && iStateId == 0)
        || (ThemeClassName == L"Tab" && iPartId == TABP_PANE)
        || (ThemeClassName == L"Status" && iPartId == THEMECLS_COMMONPROPS_PART)
        || (ThemeClassName == L"Tooltip" && (iPartId == TTP_STANDARD || iPartId == TTP_BALLOON || iPartId == TTP_BALLOONSTEM)))
    {
        FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return S_OK;
    }
    else if (ThemeClassName == L"Menu" && (iPartId == MENU_BARBACKGROUND || iPartId == MENU_BARITEM))
    {
        RECT clipRect{*pRect};
        if (pClipRect)
            IntersectRect(&clipRect, pRect, pClipRect);
        FillRect(hdc, &clipRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return S_OK;
    }
    else if (ThemeClassName == L"Menu" && (iPartId == MENU_POPUPBACKGROUND || iPartId == MENU_POPUPBORDERS || iPartId == MENU_POPUPGUTTER || 
        iPartId == MENU_POPUPCHECKBACKGROUND || ((iPartId == MENU_POPUPITEM || iPartId == 27) && iStateId != MPI_HOT)))
    {
        RECT clipRect{*pRect};
        if (pClipRect)
            IntersectRect(&clipRect, pRect, pClipRect);
        if (g_settings.FlyoutsEffects)
            FillRect(hdc, &clipRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        else if (g_settings.FillBg) {
            HBRUSH brush = CreateSolidBrush(RGB(32, 32, 32));
            FillRect(hdc, &clipRect, brush);
            DeleteObject(brush);
        }
        return S_OK;
    }
    else if (ThemeClassName == L"Toolbar" && iPartId == THEMECLS_COMMONPROPS_PART) {
        HTHEME hThemeToolbar = nullptr;
        if ((SetThemeHandle(WindowFromDC(hdc), hThemeToolbar, L"Placesbar::Toolbar"))) {
            FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
            CloseThemeData(hThemeToolbar);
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
    const ThemeClass ThemeClassName = GetThemeClass(hTheme);

    if (ThemeClassName == L"ScrollBar")
    {
        if (PaintScroll(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintScrollBarArrows(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"ListView")
    {
        if (PaintListView(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Edit")
    {
        if (PaintEditBox(hTheme ,hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Button")
    {
        RECT rcClip = *pRect;
        if(pOptions && pOptions->dwFlags & DTBG_CLIPRECT)
            rcClip = pOptions->rcClip;
        if (PaintPushButton(hdc, iPartId, iStateId, pRect, &rcClip))
            return S_OK;
        else if (PaintRadioButton(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintCheckBox(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintCommandLink(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintCommandLinkGlyph(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"ItemsView")
    {
        if (PaintItemsView(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Header")
    {
        if (PaintHeader(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"PreviewPane")
    {
        if (PaintPreviewPaneSeparator(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }
    else if (ThemeClassName == L"Progress")
    {
        HTHEME hThemeProgress = NULL;
        if (hTheme == SetThemeHandle(WindowFromDC(hdc), hThemeProgress, L"Indeterminate::Progress"))
        {
            if (PaintIndeterminateProgressBar(hdc, iPartId, iStateId, pRect))
            {
                CloseThemeData(hThemeProgress);
                return S_OK;
            }
        }
        else if (PaintProgressBar(hdc, iPartId, iStateId, pRect)) 
        {
            CloseThemeData(hThemeProgress);
            return S_OK;
        }

        if (hThemeProgress)
            CloseThemeData(hThemeProgress);
    } 
    else if (ThemeClassName == L"CommandModule")
    {
        if (PaintModuleButton(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintModuleSplitButton(hdc, iPartId, iStateId, pRect))
            return S_OK;
        else if (PaintModuleLocation(hdc, iPartId, iStateId, pRect))
            return S_OK;
    }

    HRESULT hr = DrawThemeBackgroundEx_orig(hTheme, hdc, iPartId, iStateId, pRect, pOptions);

    if ((ThemeClassName == L"Rebar" && (iPartId == RP_BAND || iPartId == RP_BACKGROUND) && iStateId == 0) 
        || (ThemeClassName == L"TreeView" && iPartId == THEMECLS_COMMONPROPS_PART))
    {
        return S_OK;    
    }
    else if ((ThemeClassName == L"PreviewPane" && iPartId == 1)
        || (ThemeClassName == L"Header" && iPartId == THEMECLS_COMMONPROPS_PART)
        || (ThemeClassName == L"CommandModule" && iPartId == 1 && iStateId == 0)
        || (ThemeClassName == L"TaskDialog" && (iPartId == TDLG_CONTENTPANE || iPartId == TDLG_FOOTNOTESEPARATOR ||  iPartId == TDLG_FOOTNOTEPANE || iPartId == TDLG_SECONDARYPANEL) && iStateId == 0)
        || (ThemeClassName == L"TaskDialog" && iPartId == TDLG_PRIMARYPANEL)
        || (ThemeClassName == L"AeroWizard" && (iPartId == AW_TITLEBAR || iPartId == AW_HEADERAREA || iPartId == AW_CONTENTAREA || iPartId == AW_COMMANDAREA))
        || (ThemeClassName == L"CommonItemsDialog" && iPartId == 1)
        || (ThemeClassName == L"ControlPanel" && (iPartId == CPANEL_CONTENTPANE || iPartId == CPANEL_CONTENTPANELINE || iPartId == CPANEL_BANNERAREA || iPartId == CPANEL_LARGECOMMANDAREA || iPartId == CPANEL_SMALLCOMMANDAREA)))
    {
        FillRect(hdc, pRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return S_OK;
    }
    return hr;
}

// Remove white rect below menubar (e.g. seen in mmc.exe)
HRESULT WINAPI HookedDrawThemeEdge(HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId, const RECT *pDestRect, UINT uEdge, UINT uFlags, RECT *pContentRect)
{
    if (iPartId == RP_BAND && GetThemeClass(hTheme) == L"Rebar") {
        FillRect(hdc, pContentRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return S_OK;
    }

    return DrawThemeEdge_orig(hTheme, hdc, iPartId, iStateId, pDestRect, uEdge, uFlags, pContentRect);
}

HRESULT WINAPI HookedGetThemeMargins(HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId, INT iPropId, RECT* prc, MARGINS *pMargins)
{
    const ThemeClass ThemeClassName = GetThemeClass(hTheme);

    auto ret = GetThemeMargins_orig(hTheme, hdc, iPartId, iStateId, iPropId, prc, pMargins);

    if (ThemeClassName == L"Tooltip" && iPartId == TTP_STANDARD) {
        if (iPropId == TMT_CONTENTMARGINS)
            *pMargins = {8, 8, 8, 8};
        else if (iPropId == TMT_CAPTIONMARGINS)
            *pMargins = {10, 10, 10, 10};
    }
    else if (ThemeClassName == L"Menu")
    {
        if (iPartId == MENU_POPUPITEM || iPartId == 27 || iPartId == 26) 
        {
            if (iPropId == TMT_CONTENTMARGINS)
                *pMargins = {2, 2, 4, 4};
            else if (iPropId == TMT_SIZINGMARGINS)
                *pMargins = {10, 10, 10, 10};
            else if (iPropId == 10000)
                *pMargins = {0, 0, 4, 4};
        }
        else if (iPartId == MENU_BARITEM) {
            if (iPropId == 10000)
                *pMargins = {9, 9, 3, 3};
        }
    }
    else if (ThemeClassName == L"Edit")
    {
        if (iPropId == TMT_SIZINGMARGINS)
            *pMargins = {8, 8, 8, 8};
    }   
    
    return ret;
}

HRESULT WINAPI HookedGetThemeFont (HTHEME hTheme, HDC hdc, INT iPartId, INT iStateId, INT iPropId, LOGFONTW* pFont)
{
    auto hr = GetThemeFont_orig(hTheme, hdc, iPartId, iStateId, iPropId, pFont);
    if (iPropId != TMT_FONT)
        return hr;
    const ThemeClass ThemeClassName = GetThemeClass(hTheme);
    
    if (ThemeClassName == L"Menu" && iPropId == TMT_FONT) 
    {
        // Return if it's not the original font
        if (wcscmp(pFont->lfFaceName, L"Segoe UI"))
            return hr;
        wcscpy_s(pFont->lfFaceName, LF_FACESIZE, L"Segoe UI Variable Small");
        pFont->lfHeight = -13;
        pFont->lfWeight = 400;
        pFont->lfQuality = CLEARTYPE_QUALITY;
        pFont->lfPitchAndFamily = DEFAULT_PITCH;
    }
    else if (ThemeClassName == L"ControlPanelStyle" && iPartId == CPANEL_TITLE && iPropId == TMT_FONT) {
        wcscpy_s(pFont->lfFaceName, LF_FACESIZE, L"Segoe UI Variable Display Semib");
        pFont->lfHeight = -24;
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

VOID EnableBlurBehind(HWND hWnd, BOOL blur)
{
    // Does not interfere with the Windows Terminal, GameBar overlay
    if(!(IsWindowClass(hWnd, L"CASCADIA_HOSTING_WINDOW_CLASS") || (blur && IsWindowClass(hWnd, L"ApplicationFrameWindow"))))
    {
        DWM_BLURBEHIND dwmBlurBehindData = { };

        dwmBlurBehindData.fEnable = TRUE;
        dwmBlurBehindData.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION | DWM_BB_TRANSITIONONMAXIMIZED;
        // Blurs window client area
        HRGN hRgn = CreateRectRgn(0, 0, -1, -1);
        dwmBlurBehindData.hRgnBlur = hRgn;
        dwmBlurBehindData.fTransitionOnMaximized = TRUE;

        DwmEnableBlurBehindWindow(hWnd, &dwmBlurBehindData);
        DeleteObject(hRgn);

        SetAccentTint(hWnd, blur);
    }
}

VOID RemoveEffectsFromOverlay(HWND hWnd)
{
    if (g_settings.BgType == g_settings.Clear || g_settings.BgType == g_settings.AccentBlurBehind) {
        ACCENT_POLICY accentPolicy = {};
        accentPolicy.AccentState = ACCENT_STATE_DISABLED;
        WINCOMPATTRDATA winCompositionAttrib = {};
        winCompositionAttrib.Attrib = WCA_ACCENT_POLICY;
        winCompositionAttrib.pvData = &accentPolicy;
        winCompositionAttrib.cbData = sizeof(accentPolicy);
        if (SetWindowCompositionAttribute)
            SetWindowCompositionAttribute(hWnd, &winCompositionAttrib);
    }

    ULONG_PTR appBackdrop = (ULONG_PTR)GetPropW(hWnd, APP_BACKDROP_PROP);
    UINT backdrop = appBackdrop ? (UINT)(appBackdrop - 1) : AUTO;
    DwmSetWindowAttribute_orig(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop, sizeof(backdrop));

    // Apps extend the frame to get a see-through window, which would turn black without it
    if (!GetPropW(hWnd, APP_MARGINS_PROP)) {
        MARGINS margins = { 0, 0, 0, 0 };
        DwmExtendFrameIntoClientArea_orig(hWnd, &margins);
    }
}

// Many overlays are created as a normal window and get their final styles later
VOID UpdateOverlayState(HWND hWnd)
{
    ULONG_PTR effect = (ULONG_PTR)GetPropW(hWnd, EFFECT_PROP);
    if (!effect || g_settings.Unload)
        return;
    BOOL isOverlay = IsOverlayWindow(hWnd);
    if (isOverlay && effect == EFFECT_APPLIED) {
        SetPropW(hWnd, EFFECT_PROP, (HANDLE)EFFECT_REMOVED);
        RemoveEffectsFromOverlay(hWnd);
    }
    else if (!isOverlay && effect == EFFECT_REMOVED)
        NewWindowShown(hWnd);
}

// DWM draws system backdrops as solid gray on windows with an inactive frame
WPARAM KeepFrameActive(HWND hWnd, UINT msg, WPARAM wParam)
{
    if (msg == WM_STYLECHANGED || msg == WM_WINDOWPOSCHANGED || msg == WM_SHOWWINDOW)
        UpdateOverlayState(hWnd);

    // The accent blur of these windows works without an active frame, and the
    // inactive frame has a softer shadow around the clear tab strip
    if (msg == WM_NCACTIVATE && FindExplorerTabStrip(hWnd))
        return wParam;
    if (msg == WM_NCACTIVATE && !wParam && g_settings.KeepEffectsUnfocused && !g_settings.Unload 
        && g_settings.BgType > g_settings.AccentBlurBehind && IsWindowEligible(hWnd))
        return TRUE;
    return wParam;
}

decltype(&DefWindowProcW) DefWindowProcActiveW_orig;
LRESULT WINAPI HookedDefWindowProcActiveW(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    return DefWindowProcActiveW_orig(hWnd, msg, KeepFrameActive(hWnd, msg, wParam), lParam);
}

decltype(&DefWindowProcA) DefWindowProcA_orig;
LRESULT WINAPI HookedDefWindowProcA(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    return DefWindowProcA_orig(hWnd, msg, KeepFrameActive(hWnd, msg, wParam), lParam);
}

decltype(&DefDlgProcW) DefDlgProcW_orig;
LRESULT WINAPI HookedDefDlgProcW(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    return DefDlgProcW_orig(hWnd, msg, KeepFrameActive(hWnd, msg, wParam), lParam);
}

decltype(&DefDlgProcA) DefDlgProcA_orig;
LRESULT WINAPI HookedDefDlgProcA(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    return DefDlgProcA_orig(hWnd, msg, KeepFrameActive(hWnd, msg, wParam), lParam);
}

VOID KeepEffectsUnfocusedHooks()
{
    // The theme customization has its own DefWindowProcW hook
    if (!g_settings.FillBg)
        WindhawkUtils::SetFunctionHook(DefWindowProcW, HookedDefWindowProcActiveW, &DefWindowProcActiveW_orig);
    WindhawkUtils::SetFunctionHook(DefWindowProcA, HookedDefWindowProcA, &DefWindowProcA_orig);
    WindhawkUtils::SetFunctionHook(DefDlgProcW, HookedDefDlgProcW, &DefDlgProcW_orig);
    WindhawkUtils::SetFunctionHook(DefDlgProcA, HookedDefDlgProcA, &DefDlgProcA_orig);
}

// Undocumented dwmapi export, limits an accent effect with ACCENT_FLAG_ENABLE_BLUR_RECT to a window rectangle
typedef HRESULT(WINAPI* pDwmpUpdateAccentBlurRect)(HWND, const RECT*);
static auto DwmpUpdateAccentBlurRect = (pDwmpUpdateAccentBlurRect)GetProcAddress(GetModuleHandleW(L"dwmapi.dll"), MAKEINTRESOURCEA(159));

// Measured from the window top, same for restored and maximized windows.
// The TITLE_BAR_SCAFFOLDING_WINDOW_CLASS window is a few pixels shorter.
INT GetClearTabStripHeight(HWND hWnd)
{
    return MulDiv(40, GetDpiForWindow(hWnd), USER_DEFAULT_SCREEN_DPI);
}

// Everything below the tab strip. The far edges are clipped by the window.
BOOL UpdateClearTabStripRect(HWND hWnd)
{
    if (!DwmpUpdateAccentBlurRect || !FindExplorerTabStrip(hWnd))
        return FALSE;
    RECT rcBlur = { 0, GetClearTabStripHeight(hWnd), 32767, 32767 };
    return SUCCEEDED(DwmpUpdateAccentBlurRect(hWnd, &rcBlur));
}

// DWM can drop the rectangle while a window is still opening, so it is sent again shortly after
constexpr UINT_PTR CLEAR_STRIP_TIMER_ID = 0x54575031;
constexpr UINT CLEAR_STRIP_DELAYS[] = { 50, 200, 600, 1500 };
// Registered on first use. The mod is loaded into new processes before user32 can register messages.
UINT g_ClearStripMsg = 0;

LRESULT CALLBACK ExplorerFrameSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR)
{
    if (g_ClearStripMsg && msg == g_ClearStripMsg) {
        for (UINT i = 0; i < ARRAYSIZE(CLEAR_STRIP_DELAYS); ++i)
            SetTimer(hWnd, CLEAR_STRIP_TIMER_ID + i, CLEAR_STRIP_DELAYS[i], nullptr);
        return 0;
    }
    if (msg == WM_TIMER && wParam >= CLEAR_STRIP_TIMER_ID && wParam < CLEAR_STRIP_TIMER_ID + ARRAYSIZE(CLEAR_STRIP_DELAYS)) {
        KillTimer(hWnd, wParam);
        UpdateClearTabStripRect(hWnd);
        return 0;
    }

    // Dragging a window only moves it, the rectangle is relative to the window
    constexpr UINT moveOnly = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE;
    BOOL isMoveOnly = msg == WM_WINDOWPOSCHANGED && lParam 
        && (((const WINDOWPOS*)lParam)->flags & (moveOnly | SWP_FRAMECHANGED | SWP_SHOWWINDOW)) == moveOnly;

    LRESULT res = DefSubclassProc(hWnd, msg, wParam, lParam);
    if (isMoveOnly)
        return res;
    if (msg == WM_SHOWWINDOW || msg == WM_DPICHANGED || msg == WM_WINDOWPOSCHANGED || msg == WM_NCACTIVATE)
        UpdateClearTabStripRect(hWnd);
    return res;
}

// WindhawkUtils::RemoveAllWindowSubclasses requires Windhawk 2.0
BOOL CALLBACK RemoveClearTabStripSubclassProc(HWND hWnd, LPARAM)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId() && IsWindowClass(hWnd, L"CabinetWClass")) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, ExplorerFrameSubclassProc);
    }
    return TRUE;
}

VOID ApplyClearTabStrip(HWND hWnd)
{
    if (!SetWindowCompositionAttribute || !DwmpUpdateAccentBlurRect)
        return;

    DwmSetWindowAttribute_orig(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &NONE, sizeof(UINT));
    MARGINS margins = {-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea_orig(hWnd, &margins);
    DwmMakeWindowTransparent(hWnd);
    COLORREF borderColor = DWMWA_COLOR_NONE;
    DwmSetWindowAttribute_orig(hWnd, DWMWA_BORDER_COLOR, &borderColor, sizeof(borderColor));

    SetAccentTint(hWnd, g_settings.BgType != g_settings.Clear, ACCENT_FLAG_ENABLE_BLUR_RECT);

    UpdateClearTabStripRect(hWnd);
    if (!g_ClearStripMsg)
        g_ClearStripMsg = RegisterWindowMessageW(L"TranslucentWindowsPlus_ClearTabStrip");
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, ExplorerFrameSubclassProc, 0))
        PostMessageW(hWnd, g_ClearStripMsg, 0, 0);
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

    if (msg == WM_SHOWWINDOW && wParam && FindExplorerTabStrip(hWnd))
        ApplyClearTabStrip(hWnd);

    if (msg == WM_NCPAINT && IsWindowClass(hWnd, L"ViewControlClass")) {
        UINT borderType = DWMWCP_ROUND;
        DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &borderType, sizeof(UINT));
    }
    return DefWindowProc_orig(hWnd, msg, KeepFrameActive(hWnd, msg, wParam), lParam);
}

VOID HandleEffects(HWND hWnd)
{
    BOOL isFlyoutWindow = isWindowFlyout(hWnd);

    if (g_IsSysThemeDarkMode) 
        DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &ENABLE, sizeof(UINT));

    if (FindExplorerTabStrip(hWnd)) {
        ApplyClearTabStrip(hWnd);
        return;
    }
    if (IsClearTabStripTerminal(hWnd)) {
        MARGINS margins = {-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(hWnd, &margins);
        DwmMakeWindowTransparent(hWnd);
        COLORREF borderColor = DWMWA_COLOR_NONE;
        DwmSetWindowAttribute_orig(hWnd, DWMWA_BORDER_COLOR, &borderColor, sizeof(borderColor));
        DwmSetWindowAttribute_orig(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &NONE, sizeof(UINT));
        return;
    }

    if (g_settings.BgType == g_settings.Clear) {
        DwmSetWindowAttribute_orig(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &NONE, sizeof(UINT));
        // Menus and tooltips are unreadable over other text without blur
        EnableBlurBehind(hWnd, isFlyoutWindow);
    }
    else if(g_settings.BgType == g_settings.AccentBlurBehind)
        EnableBlurBehind(hWnd, TRUE);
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
    if (g_settings.BgType != g_settings.Default && !isWindowFlyout(hWnd))
        SetPropW(hWnd, EFFECT_PROP, (HANDLE)EFFECT_APPLIED);
    BOOL wasApplying = g_ApplyingEffects;
    g_ApplyingEffects = TRUE;
    HandleEffects(hWnd);
    g_ApplyingEffects = wasApplying;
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
    const ThemeClass ThemeClassStr = GetThemeClass(hTheme);
    
    if (ThemeClassStr == L"ScrollBar" && (iPartId == SBP_ARROWBTN || iPartId == SBP_THUMBBTNHORZ || iPartId == SBP_THUMBBTNVERT) && iStateIdTo == SCRBS_NORMAL)
        *pdwDuration = 40;
    else if (ThemeClassStr == L"ScrollBar" && (iPartId == SBP_ARROWBTN && iStateIdFrom == SCRBS_HOT && iStateIdTo == SCRBS_HOVER))
        *pdwDuration = 40;
    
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
    if ((iPartId == TABP_BODY || iPartId == TABP_AEROWIZARDBODY) && GetThemeClass(hTheme) == L"Tab") {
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
    ULONG_PTR effect = (ULONG_PTR)RemovePropW(hWnd, EFFECT_PROP);
    // Turned into an overlay without the mod noticing
    if (effect == EFFECT_APPLIED && IsOverlayWindow(hWnd))
        RemoveEffectsFromOverlay(hWnd);
    RemovePropW(hWnd, APP_BACKDROP_PROP);
    RemovePropW(hWnd, APP_MARGINS_PROP);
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

    if (g_settings.ClearTabStrip && ((g_InsideExplorerProc && IsWindowClass(hWnd, L"CabinetWClass"))
        || IsWindowClass(hWnd, L"CASCADIA_HOSTING_WINDOW_CLASS"))) {
        COLORREF borderColor = DWMWA_COLOR_DEFAULT;
        DwmSetWindowAttribute(hWnd, DWMWA_BORDER_COLOR, &borderColor, sizeof(borderColor));
    }

    // Manually restore frame extension
    if(!(IsWindowClass(hWnd,  L"TaskManagerWindow") && g_settings.BgType != g_settings.Default))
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
    HBRUSH hBrush = CreateSolidBrush(GetSysColor(COLOR_WINDOW)); // Default: gpsi + 4736 (COLOR_WINDOW)
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);

    HPEN hPen = CreatePen(PS_NULL, 0, 0);
    HGDIOBJ oldPen = SelectObject(hdc, hPen);

    Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);

    // Restore
    SelectObject(hdc, oldPen);
    DeleteObject(hPen);

    SelectObject(hdc, oldBrush);
    DeleteObject(hBrush);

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

    if(!g_themeCache.CreateDIB(g_themeCache.navigationdivider[0], width, height))
        return FALSE;

    RECT rc = {(INT)x, (INT)y, (INT)width, (INT)height};
    
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRenderTarget;
    if (FAILED(CreateBoundD2DRenderTarget(g_themeCache.navigationdivider[0], &rc, g_d2dFactory, &pRenderTarget)))
        return FALSE;
    
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRenderTarget->CreateSolidColorBrush(g_IsSysThemeDarkMode ? MyD2D1Color(96, 160, 160, 160) : MyD2D1Color(96, 0, 0, 0), &brush);

    pRenderTarget->BeginDraw();

    // 0.5f makes stroke height 1px
    pRenderTarget->DrawLine(D2D1_POINT_2F(x, y + .5f), D2D1_POINT_2F(width, y + .5f), brush.Get());

    HRESULT hr = pRenderTarget->EndDraw();
    if (FAILED(hr)) {Wh_Log(L"Failed D2D drawing [ERROR]: 0x%08X\n", hr); return FALSE;}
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

    if (!g_themeCache.navigationdivider[0] && !g_themeCache.CacheNavigationDivider())
        return Fallback();
    
    RECT lineRc = treeItemRect;
    INT middlePoint = RECTHEIGHT(&treeItemRect) / 4.f;
    lineRc.top = treeItemRect.top + middlePoint - 1;
    lineRc.bottom = treeItemRect.top + middlePoint + 1;
    lineRc.left = treeItemRect.left + RECTWIDTH(&treeItemRect) * 0.05f; // default horizontal bounds offset
    lineRc.right = treeItemRect.right - lineRc.left;

    DrawNineGridStretch(hdc, g_themeCache.navigationdivider[0], &lineRc, 1, 1, 0, 0);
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

HRESULT WINAPI HookedGetColorTheme(HTHEME hTheme, INT iPartId, INT iStateId, INT iPropId, COLORREF *pColor) 
{
    HRESULT hr = GetCustomThemeColor(hTheme, iPartId, iStateId, iPropId, pColor);
    if (FAILED(hr) || !pColor || iPropId != TMT_TEXTCOLOR || !g_settings.ReadableText || !g_IsSysThemeDarkMode || ColorLuma(*pColor) >= 150)
        return hr;

    const ThemeClass ThemeClassName = GetThemeClass(hTheme);
    // Command bar labels like "Organize"
    if (ThemeClassName == L"CommandModule" && iPartId >= 3 && iPartId <= 5)
        *pColor = RGB(255, 255, 255);
    // Black and gray labels like "View by:". State 4 is a disabled link, which stays dimmer.
    else if (ThemeClassName == L"ControlPanelStyle" && iStateId != 4 
             && GetRValue(*pColor) == GetGValue(*pColor) && GetGValue(*pColor) == GetBValue(*pColor))
        *pColor = RGB(255, 255, 255);
    else if (ThemeClassName == L"ControlPanelStyle" || ThemeClassName == L"ControlPanel" 
             || ThemeClassName == L"CommandModule" || ThemeClassName == L"ItemsView")
        *pColor = LiftDimColor(*pColor, iStateId == 4 && ThemeClassName != L"ItemsView");
    return hr;
}

// Libraries that most programs never use. Loading them only to hook them would cost every process
// memory and startup time, so they are hooked once the program has loaded them itself.
struct DeferredHook
{
    LPCWSTR module;
    VOID (*hook)();
    volatile LONG pending;
};

DeferredHook g_deferredHooks[] = {
#ifdef _WIN64
    { L"dui70.dll", CplDuiHook, FALSE },
#endif
    { L"ExplorerFrame.dll", ExplorerFrameHooks, FALSE },
    { L"comdlg32.dll", Comdlg32Hooks, FALSE },
};
volatile LONG g_deferredHookCount = 0;

// Returns whether new hooks have to be applied
BOOL HookLoadedModules()
{
    BOOL hooked = FALSE;
    for (auto& deferred : g_deferredHooks)
    {
        if (deferred.pending && GetModuleHandleW(deferred.module) && InterlockedExchange(&deferred.pending, FALSE))
        {
            InterlockedDecrement(&g_deferredHookCount);
            // Also keeps the library loaded, so that its hooks stay valid
            deferred.hook();
            hooked = TRUE;
        }
    }
    return hooked;
}

VOID CustomRenderingHooks()
{
    InitDirect2D();
    for (auto& deferred : g_deferredHooks)
    {
        if (deferred.hook == Comdlg32Hooks && !g_IsSysThemeDarkMode)
            continue;
        deferred.pending = TRUE;
        g_deferredHookCount = g_deferredHookCount + 1;
    }
    HookLoadedModules();
    WindhawkUtils::SetFunctionHook(DefWindowProc, HookedDefWindowProcW, &DefWindowProc_orig);
    WindhawkUtils::SetFunctionHook(GetThemeColor, HookedGetColorTheme, &GetThemeColor_orig);   
    WindhawkUtils::SetFunctionHook(DrawThemeBackground, HookedDrawThemeBackground, &DrawThemeBackground_orig);
    WindhawkUtils::SetFunctionHook(DrawThemeBackgroundEx, HookedDrawThemeBackgroundEx, &DrawThemeBackgroundEx_orig);
    WindhawkUtils::SetFunctionHook(DrawThemeEdge, HookedDrawThemeEdge, &DrawThemeEdge_orig);
    Comctl32Hooks();
    WinbrandHooks();
    User32Hooks(g_settings.SetSystemColors);
    if (!g_settings.SetSystemColors) {
        WindhawkUtils::SetFunctionHook(FillRect, HookedFillRect, &FillRect_orig);
        WindhawkUtils::SetFunctionHook(GetSysColor, HookedGetSysColor, &GetSysColor_orig);
        WindhawkUtils::SetFunctionHook(GetSysColorBrush, HookedGetSysColorBrush, &GetSysColorBrush_orig);
    }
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
        // Also needed to notice windows that turn into overlays
        KeepEffectsUnfocusedHooks();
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

VOID LoadWindowProcessRules()
{
    CurrentProcessInfo currProc = GetCurrentProcessInfo();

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
            g_settings.BgType = ParseBackgroundType(strStyle);

            g_settings.AccentBlurBehindClr = GetColorSetting(WindhawkUtils::StringSetting(Wh_GetStringSetting(L"RuledPrograms[%d].BackgroundEffects.AccentBlurBehind", i)));
            
            break;
        }
    }
}

VOID LoadSettings()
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
    g_settings.BgType = ParseBackgroundType(strStyle);
    
    g_settings.AccentBlurBehindClr = GetColorSetting(WindhawkUtils::StringSetting(Wh_GetStringSetting(L"BackgroundEffects.AccentBlurBehind")));

    g_settings.FlyoutsEffects = Wh_GetIntSetting(L"FlyoutsEffects");
    g_settings.KeepEffectsUnfocused = Wh_GetIntSetting(L"KeepEffectsUnfocused");
    g_settings.ClearTabStrip = Wh_GetIntSetting(L"ClearTabStrip");
    g_settings.ReadableText = Wh_GetIntSetting(L"ReadableText");

#ifdef __x86_64__
    if (g_InsideTaskMgrProc && g_settings.BgType != g_settings.Default && Wh_GetIntSetting(L"TaskManager.Pages")) {
        g_TaskManagerPages = TRUE;
        g_settings.FillBg = FALSE;
        if (g_settings.KeepEffectsUnfocused && g_settings.BgType > g_settings.AccentBlurBehind)
            KeepEffectsUnfocusedHooks();
        return;
    }
#endif
        
    LoadWindowProcessRules();
    
    ApplyHooks();
}

// ============================================================================
// Task Manager pages, only used in taskmgr.exe
//
// Taken from Translucent Task Manager 1.1 by Andrey Gritsay
// https://github.com/Andreigr0/translucent-taskmgr
// Changed for this mod: its own namespace, settings names and entry points, and
// DirectWrite, WIC and GetWindowSubclass are loaded on demand.
//
// MIT License
//
// Copyright (c) 2026 Andrey Gritsay
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
// ============================================================================
#ifdef __x86_64__
namespace TaskManagerPages {

namespace xaml {
constexpr UINT_PTR kFindPageTimer = 0x7469;
constexpr UINT_PTR kRestoreSizeTimer = 0x746A;
void FindPageNow(HWND main);
void PutSizeBack();
void ClearPageBackgroundBrush();
void Restore();
void FindCurrentPage(HWND main);
void Reset();
void StopFindingPage(HWND main);
}  // namespace xaml

namespace {

// The Details and Processes rows use Segoe UI at 15 px, Services at 17 px, which reads much better.
// The row font is created at the Services size in Segoe UI Variable (the Windows 11 / XAML font),
// so the layout follows; its text is drawn one weight step heavier (kRowWeight).
constexpr LONG kRowFontHeight = -15;
constexpr LONG kServicesFontHeight = -17;
constexpr wchar_t kRowFace[] = L"Segoe UI Variable Text";
constexpr FLOAT kRowWeight = 500;

constexpr UINT_PTR kSubclassId = 0x7467;  // 'tg'

// Windows subclassed by the mod. A subclass can only be removed on its window's thread, so on unload
// each is sent kUnsubclassMessage; a callback left behind would run in the unloaded module.
// Disjoint sets, guarded by g_mutex. A settings change only needs the main windows.
std::unordered_set<HWND> g_mainWindows;
std::unordered_set<HWND> g_trackedChildren;
UINT kUnsubclassMessage;  // Registered in Wh_ModInit, not under the loader lock.
UINT kRelayoutMessage;    // Posted to the main window when the row font setting changes.
UINT kFlushHeldMessage;   // Posted by g_heldTimer: paints have been held behind pending clears for a frame.
// Settings: read on the engine thread (init, settings change), used on the UI thread.
std::atomic<int> g_tintAlpha = 51;   // Opacity of the background tint, 0..255.
std::atomic<bool> g_rowFont = true;  // Replace the row font.

// Premultiplied image of one list window, drawn into the main window under its invisible host.
struct ListSurface {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    DWORD* bits = nullptr;
    int width = 0;
    int height = 0;
    DWORD background = 0;
    bool hasBackground = false;
    bool hostsCharts = false;  // Performance page: device selection drawn as a dimmed backdrop.
    bool fresh = false;  // Reallocated and not yet drawn into.
    bool inheritsBackground = false;  // A chart: background taken from its page (see PageBackground).
    int tint = -1;                    // The tint alpha the image was last rebuilt with.
    RECT pending{};          // Drawn but not yet copied to the main window.
    int depth = 0;           // Nesting of BeginPaint/GetDC redirections.
    bool wholeDirty = false;  // GetDC drew outside the paint rect.
    HDC windowDc = nullptr;  // Real DC while a paint is redirected.
};

// One scroll bar as user32 lays it out (see the scroll bar section).
struct BarPart {
    RECT rect;  // In window coordinates.
    bool vertical;
    int thumbStart, thumbEnd;  // Along the bar from its start; equal when there is no thumb.
    int arrow;                 // Length of each arrow button.
};

// The scroll bars of one window (a ScrollBar control, or a list view's own) as the mod draws them.
struct ScrollBarView {
    ListSurface image;  // The whole window; only the scroll bars are shown.
    HWND panePage = nullptr;  // Index key for a horizontal DirectUI scroll control.
    BarPart parts[2];
    int count = 0;
    bool laidOut = false;   // Read by UpdateScrollBars at least once.
    DWORD activeUntil = 0;  // Shown until then after the list is used.
    DWORD hoverUntil = 0;   // Expanded until then after the pointer leaves.
    int visible = 0;        // Animated, 0..256.
    int expanded = 0;       // Animated, 0..256.
    bool animating = false;  // kScrollBarTimer runs.
    DWORD lastFrame = 0;     // When it last ran.
};

// Recursive: Direct2D, drawing text under the lock, calls the hooked GetDC/ReleaseDC.
std::recursive_mutex g_mutex;

// Set in Wh_ModBeforeUninit, while the hooks are still installed: from then on the subclass
// procedures, the present timer and the refresh thread stop, so nothing calls a trampoline after
// Windhawk removes the hooks (before Wh_ModUninit).
std::atomic<bool> g_unloading;

// What Task Manager itself asked for on the main window, put back on unload. UI thread.
MARGINS g_requestedMargins{};
int g_requestedBackdrop = DWMSBT_MAINWINDOW;  // Task Manager uses Mica.
bool g_addedClipChildren = false;

// Cleared together with the next presentation, so the old page stays until the new one is drawn.
std::unordered_map<HWND, std::vector<RECT>> g_pendingClears;
// When each main window's first paint was held behind pending clears. WM_TIMER waits while input keeps
// arriving (a splitter or chart drag), so held paints are also shown once this is a frame old.
std::unordered_map<HWND, ULONGLONG> g_clearsSince;
constexpr ULONGLONG kMaxHeldPaint = 16;
std::unordered_map<HWND, ListSurface> g_surfaces;
// Scroll bars, drawn by the mod (see the scroll bar section). Guarded by g_mutex.
std::unordered_map<HWND, ScrollBarView> g_scrollBars;
std::unordered_map<HWND, std::unordered_set<HWND>> g_paneBars;
// Windows whose captured text did not reach their image (copied in a way the hooks do not follow,
// as on some Task Manager builds): GDI draws their text, so it is never lost (see LostText).
// Guarded by g_mutex.
std::unordered_set<HWND> g_gdiTextWindows;
// Consecutive paints of a window that lost visible text. A single lost paint is normal: a page
// switch or a resize step can draw a buffer that is then discarded. Guarded by g_mutex.
std::unordered_map<HWND, int> g_lostPaints;

using ReleaseDC_t = decltype(&ReleaseDC);
ReleaseDC_t ReleaseDC_Original = ReleaseDC;  // Replaced by the hook's trampoline.
using BitBlt_t = decltype(&BitBlt);
BitBlt_t BitBlt_Original = BitBlt;  // Replaced by the hook's trampoline.

template <size_t N>
bool HasClass(HWND hwnd, const wchar_t (&className)[N]) {
    // One extra character distinguishes a longer class with the same prefix.
    WCHAR name[N + 1];
    return GetClassNameW(hwnd, name, ARRAYSIZE(name)) == int(N - 1) && wcscmp(name, className) == 0;
}

bool IsHostWindow(HWND hwnd) {
    return HasClass(hwnd, L"NativeHWNDHost");
}

// Every GDI-painted window inside a DirectUI page host: the grids, the list views of Details and
// Services, the charts of Performance. They all paint into the invisible host.
bool IsListWindow(HWND hwnd) {
    for (HWND parent = GetParent(hwnd); parent; parent = GetParent(parent)) {
        if (IsHostWindow(parent)) {
            return true;
        }
    }
    return false;
}

// A chart's fresh surface taken with GetDC (see GetDC_Hook) and whether anything was copied into it.
thread_local HDC t_watchedDc;
thread_local bool t_watchedDrawn;

void FreeSurface(ListSurface& s) {
    if (s.dc && s.dc == t_watchedDc) t_watchedDc = nullptr;  // The handle can be reused.
    if (s.dc) {
        SelectObject(s.dc, s.oldBitmap);
        DeleteDC(s.dc);
    }
    if (s.bitmap) DeleteObject(s.bitmap);
    s = {};
}

bool EnsureSurface(ListSurface& s, HDC reference, int width, int height) {
    if (s.dc && s.width == width && s.height == height) {
        return true;
    }
    // A resize keeps the window's background: until the next large repaint, a page measured
    // afresh would leave its charts without a background (their fill then turns transparent).
    DWORD background = s.background;
    bool hasBackground = s.hasBackground, inherits = s.inheritsBackground, charts = s.hostsCharts;
    FreeSurface(s);
    s.background = background;
    s.hasBackground = hasBackground;
    s.inheritsBackground = inherits;
    s.hostsCharts = charts;
    s.fresh = true;
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB};
    s.bitmap = CreateDIBSection(reference, &bi, DIB_RGB_COLORS, (void**)&s.bits, nullptr, 0);
    s.dc = CreateCompatibleDC(reference);
    if (!s.bitmap || !s.dc) {
        Wh_Log(L"Surface %dx%d failed: %u", width, height, GetLastError());
        FreeSurface(s);
        return false;
    }
    s.oldBitmap = SelectObject(s.dc, s.bitmap);
    if (!s.oldBitmap || s.oldBitmap == HGDI_ERROR) {
        Wh_Log(L"Selecting surface bitmap failed: %u", GetLastError());
        FreeSurface(s);
        return false;
    }
    s.width = width;
    s.height = height;
    return true;
}

int Channel(DWORD c, int shift) { return (c >> shift) & 0xFF; }

// How far value v has moved from background value b towards black or white, 0..255, relative to
// the most it could move that way (see BuildAlphaTables).
int ChannelCoverage(int b, int v) {
    int range = v < b ? b : 255 - b;
    return range > 0 ? abs(v - b) * 255 / range : 0;
}

// The coverage RebuildAlpha gives `color` over background `bg`: 0 is the tint, 255 opaque.
int Coverage(DWORD bg, DWORD color) {
    int sum = 0;
    for (int shift = 0; shift <= 16; shift += 8) {
        sum += ChannelCoverage(Channel(bg, shift), Channel(color, shift));
    }
    return sum / 3;
}

// The colour covering most of the region, sampled sparsely (at most about 64 x 64 points, so a
// maximized 4K list costs no more than a small one): the list background.
DWORD DominantColor(const ListSurface& s, const RECT& rc, bool page) {
    constexpr int kSamples = 64;
    int stepX = std::max<int>(7, (rc.right - rc.left) / kSamples);
    int stepY = std::max<int>(7, (rc.bottom - rc.top) / kSamples);
    std::unordered_map<DWORD, int> counts;
    std::unordered_map<DWORD, int> header;
    int headerSamples = 0;
    for (int y = rc.top; y < rc.bottom; y += stepY) {
        for (int x = rc.left; x < rc.right; x += stepX) {
            DWORD color = s.bits[y * s.width + x] & 0xFFFFFF;
            counts[color]++;
            if (page && rc.top == 0 && y < 32) {
                header[color]++;
                ++headerSamples;
            }
        }
    }
    DWORD best = 0xFFFFFF;
    int bestCount = -1;
    DWORD neutral = 0;
    int neutralCount = 0;
    int samples = 0;
    for (auto& [color, count] : counts) {
        samples += count;
        if ((color & 0xFFFF) == (color >> 8) && count > neutralCount) {
            neutral = color;
            neutralCount = count;
        }
        if (count > bestCount) {
            best = color;
            bestCount = count;
        }
    }
    // Expanded Users rows have their own lighter fill. The fixed header
    // still contains the page colour even when no empty rows are left.
    // In the light theme the header is the darker one (F6 over white rows):
    // taken as the background it would turn the rows opaque white, so it is
    // used only when the rows stay closer to the tint than the other way round.
    for (auto [color, count] : header) {
        if ((color & 0xFFFF) == (color >> 8) && count * 2 > headerSamples &&
            counts[color] * 32 >= samples && Coverage(color, best) <= Coverage(best, color)) {
            return color;
        }
    }
    if (page && rc.top > 0 && s.hasBackground) {
        return s.background;
    }
    // Processes and Users can scroll the name column out of view. The
    // coloured heat map then outnumbers the actual, neutral page fill.
    if (neutralCount * 10 >= samples && neutralCount > 0) {
        return neutral;
    }
    return best;
}

// Per-background lookup tables for RebuildAlpha, so the per-pixel loop has no divisions.
struct AlphaTables {
    BYTE coverage[3][256];  // Per channel: how far a value is from the background, 0..255.
    BYTE alpha[256];        // By coverage: tint alpha .. opaque.
    BYTE removed[3][256];   // By coverage: the background share the backdrop replaces.
};

// How far a pixel has moved from the background towards black or white, 0..255, relative to the
// most it could move that way. Text of any colour (black headings, grey captions, coloured links)
// gets its own coverage, so anti-aliased edges are unblended consistently over any backdrop.
// Averaged over the channels: one alpha cannot carry per-channel (subpixel) coverage, and taking
// the strongest channel turns any colour fringe into a saturated outline.
void BuildAlphaTables(DWORD bg, int tint, AlphaTables& t) {
    for (int ch = 0; ch < 3; ch++) {
        int b = Channel(bg, ch * 8);
        for (int v = 0; v < 256; v++) {
            t.coverage[ch][v] = BYTE(ChannelCoverage(b, v));
        }
        for (int c = 0; c < 256; c++) {
            t.removed[ch][c] = BYTE((255 - c) * (255 - tint) * b / 65025);
        }
    }
    for (int c = 0; c < 256; c++) {
        t.alpha[c] = BYTE(tint + (255 - tint) * c / 255);
    }
}

// Selection/hover fills: at most this far from the page grey, shown this much stronger.
constexpr int kSubtleFillRange = 24;
constexpr int kSubtleFillGain = 2;
constexpr int kSubtleFillMax = 32;

// Rebuilds premultiplied alpha: background -> tint alpha, far from background -> opaque.
// Replaces the run of `in` starting at x with `out`, four pixels at a time; returns where it ends.
// Most of a repaint is such runs (the page background), so this is most of RebuildAlpha's work.
int RepeatRun(DWORD* row, int x, int end, DWORD in, DWORD out) {
#if defined(__x86_64__) || defined(__i386__)
    const __m128i want = _mm_set1_epi32(int(in)), put = _mm_set1_epi32(int(out));
    for (; x + 4 <= end; x += 4) {
        __m128i v = _mm_loadu_si128(reinterpret_cast<const __m128i*>(row + x));
        if (_mm_movemask_epi8(_mm_cmpeq_epi32(v, want)) != 0xFFFF) break;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(row + x), put);
    }
#endif
    for (; x < end && row[x] == in; ++x) row[x] = out;
    return x;
}

void RebuildAlpha(HWND hwnd, ListSurface& s, const RECT& rc) {
    // A small repainted rect can be mostly text, so the background is taken from large repaints only
    // (the rest of the buffer already holds rebuilt pixels).
    LONG area = (rc.right - rc.left) * (rc.bottom - rc.top);
    if (!s.inheritsBackground && (!s.hasBackground || area * 2 >= s.width * s.height)) {
        s.background = DominantColor(s, rc, HasClass(hwnd, L"DirectUIHWND"));
        s.hasBackground = true;
    }
    int tint = g_tintAlpha;  // One value for the whole rebuild: the setting can change meanwhile.
    s.tint = tint;
    if (tint == 255) {
        // Fully opaque: RGB is unchanged. The simple loop can be vectorized.
        for (int y = rc.top; y < rc.bottom; ++y) {
            DWORD* row = s.bits + y * s.width;
            for (int x = rc.left; x < rc.right; ++x) row[x] |= 0xFF000000u;
        }
        return;
    }
    static thread_local AlphaTables tables;
    static thread_local DWORD tablesFor = 0xFFFFFFFF;
    static thread_local int tablesTint = -1;
    if (tablesFor != s.background || tablesTint != tint) {
        BuildAlphaTables(s.background, tint, tables);
        tablesFor = s.background;
        tablesTint = tint;
    }
    const AlphaTables& t = tables;
    // On the Performance page, selection and hover fills differ from a neutral page by a few
    // levels (F6 on white). Unblended like text they would all but vanish; shown as a dimmed
    // (or, on a dark page, lit) backdrop they read like the navigation's selection. Only runs
    // qualify: anti-aliased glyph fringes don't.
    int pageGrey = Channel(s.background, 0);
    bool neutralPage = s.hostsCharts && s.background == RGB(pageGrey, pageGrey, pageGrey);
    int tintGrey = pageGrey * tint / 255;
    // Runs of one colour (the background, row fills) are most of the pixels: the previous result is
    // reused (a maximized 4K page is rebuilt on every scroll step).
    DWORD lastIn = 0, lastOut = 0;
    bool haveLast = false;
    for (int y = rc.top; y < rc.bottom; y++) {
        DWORD* row = s.bits + y * s.width;
        for (int x = rc.left; x < rc.right; x++) {
            DWORD c = row[x];
            if (haveLast && c == lastIn) {
                row[x] = lastOut;
                x = RepeatRun(row, x + 1, rc.right, lastIn, lastOut) - 1;
                continue;
            }
            bool run = (haveLast && ((lastIn ^ c) & 0xFFFFFF) == 0) ||
                       (x + 1 < rc.right && ((row[x + 1] ^ c) & 0xFFFFFF) == 0);
            lastIn = c;
            int b = c & 0xFF, g = (c >> 8) & 0xFF, r = (c >> 16) & 0xFF;
            int delta = b - pageGrey;
            if (neutralPage && run && b == g && b == r && delta != 0 && std::abs(delta) <= kSubtleFillRange) {
                int dim = std::min(kSubtleFillMax, std::abs(delta) * kSubtleFillGain);
                int a = tint + dim * (255 - tint) / 255;
                int v = tintGrey * (255 - dim) / 255 + (delta > 0 ? dim : 0);
                row[x] = lastOut = DWORD(a) << 24 | DWORD(v) * 0x010101u;
                haveLast = true;
                continue;
            }
            int coverage = (t.coverage[0][b] + t.coverage[1][g] + t.coverage[2][r]) / 3;
            int a = t.alpha[coverage];
            // The pixel is coverage*text + (1-coverage)*background. Shown over the backdrop it should be
            // coverage*text + (1-coverage)*(tint*background + (1-tint)*backdrop), so the premultiplied
            // colour is the pixel minus the background share that the backdrop replaces.
            int ob = b - t.removed[0][coverage], og = g - t.removed[1][coverage], orr = r - t.removed[2][coverage];
            ob = ob < 0 ? 0 : ob > a ? a : ob;
            og = og < 0 ? 0 : og > a ? a : og;
            orr = orr < 0 ? 0 : orr > a ? a : orr;
            row[x] = lastOut = DWORD(a) << 24 | DWORD(orr) << 16 | DWORD(og) << 8 | DWORD(ob);
            haveLast = true;
        }
    }
}

// Task Manager makes the list host a layered child (faded in by SetWindowOpacity 0 -> 255 on a
// timer, DataGridNativeHWNDHost::OnMessage). A layered child with constant opacity drops per-pixel
// alpha, but it must stay layered: input over XAML islands is routed by composition visuals, and
// only as its own layer is the host above the island that covers the client area. So the host is
// kept at opacity 1 (invisible, still hit-tested) and the list image is drawn under it, into the
// main window, whose redirection surface keeps alpha under the extended DWM frame.
constexpr BYTE kHostAlpha = 1;

bool IsMainWindow(HWND hwnd);

// The main window is only changed while subclassed: its unsubclass message undoes the changes.
bool IsSubclassedMain(HWND hwnd) {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    return g_mainWindows.contains(hwnd);
}

// For the windows inside it: hosts, lists and charts.
bool RootIsSubclassedMain(HWND hwnd) {
    return IsSubclassedMain(GetAncestor(hwnd, GA_ROOT));
}

using SetLayeredWindowAttributes_t = decltype(&SetLayeredWindowAttributes);
SetLayeredWindowAttributes_t SetLayeredWindowAttributes_Original;

BOOL WINAPI SetLayeredWindowAttributes_Hook(HWND hwnd, COLORREF key, BYTE alpha, DWORD flags) {
    if (!g_unloading && IsHostWindow(hwnd) && RootIsSubclassedMain(hwnd)) {
        return SetLayeredWindowAttributes_Original(hwnd, 0, kHostAlpha, LWA_ALPHA);
    }
    return SetLayeredWindowAttributes_Original(hwnd, key, alpha, flags);
}

void ApplyBackdrop(HWND hwnd);
bool PagesUseAccent();

// The rest of the window (navigation, header, title bar, the XAML pages) is tinted like the lists,
// in their colour, so the setting covers the whole window evenly. Until a list has painted, the
// colour follows the window's theme.
constexpr DWORD kNoColor = 0xFFFFFFFF;
constexpr DWORD kDarkPageColor = 0x191919;
std::atomic<DWORD> g_pageColor = kNoColor;  // Background of the last DirectUI page painted.
std::atomic<bool> g_darkTheme = false;      // The window's dark mode (DWMWA_USE_IMMERSIVE_DARK_MODE).

DWORD WindowColor() {
    DWORD color = g_pageColor;
    return color != kNoColor ? color : g_darkTheme ? kDarkPageColor : 0xFFFFFF;
}

DWORD TintPixel(DWORD background);

// DWM composites the caption buttons below the extended client surface. An opaque
// client fill hides them. Let DWM paint the solid colour behind its own glyphs.
COLORREF g_captionColor = DWMWA_COLOR_DEFAULT;
namespace comp = winrt::Windows::UI::Composition;
struct DesktopInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(HWND, BOOL, void**) = 0;
};
[[clang::no_destroy]] comp::Desktop::DesktopWindowTarget g_captionLayer{nullptr};
// Caption state: main window's UI thread only, like g_captionLayer.
HWND g_transparentBridge;
SIZE g_captionSize;
DWORD g_captionPixel;
bool g_captionZoomed;

// DWM keeps the caption glyphs below the client. Leave their actual theme masks
// clear in the tint rather than drawing duplicate buttons over the system ones.
struct CaptionMask {
    int width, height;
    BYTE alpha[48 * 48];
};
struct CaptionMasks {
    UINT dpi;
    CaptionMask close, maximize, minimize, restore;
};
CaptionMasks g_masks{};

// Not linked, as this mod is loaded into every process
HRESULT ConvertBitmapSource(REFWICPixelFormatGUID format, IWICBitmapSource* source, IWICBitmapSource** converted) {
    HMODULE wic = LoadLibraryExW(L"windowscodecs.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto convert = wic ? (decltype(&WICConvertBitmapSource))GetProcAddress(wic, "WICConvertBitmapSource") : nullptr;
    return convert ? convert(format, source, converted) : E_NOINTERFACE;
}

// The older common controls library exports it only by ordinal, a normal import fails to load there
BOOL FindWindowSubclass(HWND hwnd, SUBCLASSPROC proc, UINT_PTR id, DWORD_PTR* data) {
    auto find = (decltype(&GetWindowSubclass))GetProcAddress(GetModuleHandleW(L"comctl32.dll"), MAKEINTRESOURCEA(411));
    return find && find(hwnd, proc, id, data);
}

bool ReadCaptionMask(HTHEME theme, IWICBitmapSource* image, int part, CaptionMask& mask) {
    RECT rc{};
    // DWMWINDOW atlas: four vertical states, each with a one-pixel gutter.
    if (FAILED(GetThemeRect(theme, part, 0, 8002, &rc))) {
        return false;
    }
    WICRect area{rc.left + 1, rc.top + 1, rc.right - rc.left - 2, (rc.bottom - rc.top) / 4 - 2};
    if (area.Width < 1 || area.Height < 1 || area.Width > 48 || area.Height > 48) {
        return false;
    }
    DWORD pixels[48 * 48];
    if (FAILED(image->CopyPixels(&area, area.Width * 4, sizeof(pixels), reinterpret_cast<BYTE*>(pixels)))) {
        return false;
    }
    mask.width = area.Width;
    mask.height = area.Height;
    for (int i = 0; i < area.Width * area.Height; ++i) {
        mask.alpha[i] = BYTE(pixels[i] >> 24);
    }
    return true;
}

bool LoadCaptionMasks(HTHEME theme, HMODULE file, UINT dpi) {
    void* bytes = nullptr;
    DWORD length = 0;
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::com_ptr<IWICStream> stream;
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    winrt::com_ptr<IWICBitmapSource> image;
    if (FAILED(GetThemeStream(theme, 0, 0, 213, &bytes, &length, file)) ||
        FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.put()))) ||
        FAILED(factory->CreateStream(stream.put())) ||
        FAILED(stream->InitializeFromMemory(static_cast<BYTE*>(bytes), length)) ||
        FAILED(factory->CreateDecoderFromStream(stream.get(), nullptr, WICDecodeMetadataCacheOnLoad, decoder.put())) ||
        FAILED(decoder->GetFrame(0, frame.put())) ||
        FAILED(ConvertBitmapSource(GUID_WICPixelFormat32bppBGRA, frame.get(), image.put()))) {
        return false;
    }
    // CTopLevelWindow::CreateGlyphsFromAtlas and UpdateButtonVisuals: four DPI buckets.
    int scale = (dpi >= 120) + (dpi >= 144) + (dpi >= 192);
    return ReadCaptionMask(theme, image.get(), 11 + scale, g_masks.close) &&
           ReadCaptionMask(theme, image.get(), 19 + scale, g_masks.maximize) &&
           ReadCaptionMask(theme, image.get(), 23 + scale, g_masks.minimize) &&
           ReadCaptionMask(theme, image.get(), 27 + scale, g_masks.restore);
}

void EnsureCaptionMasks(UINT dpi) {
    if (g_masks.dpi == dpi) {
        return;
    }
    g_masks = {};
    WCHAR path[MAX_PATH];
    HMODULE file = SUCCEEDED(GetCurrentThemeName(path, MAX_PATH, nullptr, 0, nullptr, 0))
                       ? LoadLibraryExW(path, nullptr, LOAD_LIBRARY_AS_DATAFILE)
                       : nullptr;
    HTHEME theme = OpenThemeData(nullptr, L"DWMWINDOW");
    if (!file || !theme || !LoadCaptionMasks(theme, file, dpi)) {
        Wh_Log(L"System caption masks unavailable at %u DPI", dpi);
    }
    if (theme) CloseThemeData(theme);
    if (file) FreeLibrary(file);
    g_masks.dpi = dpi;
}

void UncoverGlyph(ListSurface& strip, const CaptionMask& mask, int center, int top) {
    int left = center - mask.width / 2;
    if (left < 0 || top < 0 || left + mask.width > strip.width || top + mask.height > strip.height) {
        return;
    }
    for (int y = 0; y < mask.height; ++y) {
        for (int x = 0; x < mask.width; ++x) {
            if (mask.alpha[y * mask.width + x] > 12) {
                strip.bits[(top + y) * strip.width + left + x] = 0;
            }
        }
    }
}

void UncoverCaption(HWND main, ListSurface& strip) {
    UINT dpi = GetDpiForWindow(main);
    EnsureCaptionMasks(dpi);
    TITLEBARINFOEX info{sizeof(info)};
    if (!SendMessageW(main, WM_GETTITLEBARINFOEX, 0, reinterpret_cast<LPARAM>(&info))) {
        return;
    }
    auto uncover = [&](int index, const CaptionMask& mask, int adjustment) {
        RECT r = info.rgrect[index];
        MapWindowPoints(nullptr, main, reinterpret_cast<POINT*>(&r), 2);
        if (!mask.width) {
            // No theme masks (undocumented atlas, third-party style): keep the whole button clear.
            for (int y = std::max(0L, r.top); y < std::min(LONG(strip.height), r.bottom); ++y) {
                for (int x = std::max(0L, r.left); x < std::min(LONG(strip.width), r.right); ++x) {
                    strip.bits[y * strip.width + x] = 0;
                }
            }
            return;
        }
        UncoverGlyph(strip, mask, (r.left + r.right) / 2 + adjustment, (r.bottom - r.top - mask.height) / 2);
    };
    uncover(2, g_masks.minimize, 1);
    uncover(3, IsZoomed(main) ? g_masks.restore : g_masks.maximize, 0);
    uncover(5, g_masks.close, -1);
}

constexpr wchar_t kTitleBridgeClass[] = L"Windows.UI.Composition.DesktopWindowContentBridge";

void RestoreTitleBridge(HWND main) {
    HWND bridge = std::exchange(g_transparentBridge, nullptr);
    if (bridge && GetParent(bridge) == main && HasClass(bridge, kTitleBridgeClass)) {
        auto style = GetWindowLongPtrW(bridge, GWL_EXSTYLE);
        SetLastError(0);
        if (!SetWindowLongPtrW(bridge, GWL_EXSTYLE, style & ~WS_EX_TRANSPARENT) && GetLastError()) {
            Wh_Log(L"Restoring title bridge failed: %u", GetLastError());
        }
    }
}

void RemoveCaptionLayer() {
    if (g_captionLayer) {
        try {
            g_captionLayer.Close();
        } catch (...) {
            Wh_Log(L"Caption layer removal failed: %08X", winrt::to_hresult());
        }
        g_captionLayer = nullptr;
    }
    g_captionSize = {};
}

void AttachCaptionTarget(const comp::Compositor& compositor, HWND hwnd, comp::Desktop::DesktopWindowTarget& target) {
    if (!target) {
        constexpr GUID iid{0x29e691fa, 0x4567, 0x4dca, {0xb3, 0x19, 0xd0, 0xf2, 0x07, 0xeb, 0x68, 0x07}};
        winrt::com_ptr<DesktopInterop> interop;
        winrt::check_hresult(winrt::get_unknown(compositor)->QueryInterface(iid, interop.put_void()));
        winrt::check_hresult(interop->CreateDesktopWindowTarget(hwnd, FALSE, winrt::put_abi(target)));
    }
}

void ComposeCaption(HWND main, ListSurface& strip, int iconArea, DWORD pixel) {
    comp::Compositor compositor = g_captionLayer ? g_captionLayer.Compositor() : comp::Compositor();
    AttachCaptionTarget(compositor, main, g_captionLayer);
    auto root = compositor.CreateContainerVisual();
    root.RelativeSizeAdjustment({1, 1});
    DWORD color = WindowColor();
    auto brush = compositor.CreateColorBrush({BYTE(pixel >> 24), BYTE(color >> 16), BYTE(color >> 8), BYTE(color)});
    auto children = root.Children();
    for (int y = 0; y < strip.height; ++y) {
        DWORD* row = strip.bits + strip.width * y;
        for (int x = 0; x < strip.width;) {
            if (!row[x]) {
                ++x;
                continue;
            }
            int start = x;
            while (x < strip.width && row[x]) ++x;
            auto span = compositor.CreateSpriteVisual();
            span.Brush(brush);
            bool right = start > iconArea;
            bool stretch = !right && x > iconArea;
            span.RelativeOffsetAdjustment({right ? 1.f : 0.f, 0, 0});
            span.Offset({float(start - (right ? strip.width : 0)), float(y), 0});
            span.RelativeSizeAdjustment({stretch ? 1.f : 0.f, 0});
            span.Size({float(x - start - (stretch ? strip.width : 0)), 1});
            children.InsertAtTop(span);
        }
    }
    g_captionLayer.Root(root);
}

HWND FindTitleBridge(HWND main, int height, RECT& r) {
    HWND bridge = nullptr;
    while ((bridge = FindWindowExW(main, bridge, kTitleBridgeClass, nullptr))) {
        if (!IsWindowVisible(bridge) || !GetWindowRect(bridge, &r)) continue;
        MapWindowPoints(nullptr, main, reinterpret_cast<POINT*>(&r), 2);
        if (r.top < 0 || r.top >= height || r.bottom <= r.top || r.right <= r.left) continue;
        return bridge;
    }
    return nullptr;
}

// Without WS_EX_TRANSPARENT the search/title island clips the bottom composition
// visual even where its XAML is clear. Leave the input windows above it alone.
void PrepareTitleBridge(HWND main, int height) {
    if (g_transparentBridge && GetParent(g_transparentBridge) == main) return;
    RECT r{};
    HWND bridge = FindTitleBridge(main, height, r);
    if (!bridge) return;
    auto style = GetWindowLongPtrW(bridge, GWL_EXSTYLE);
    if (style & WS_EX_TRANSPARENT) return;
    SetLastError(0);
    if (SetWindowLongPtrW(bridge, GWL_EXSTYLE, style | WS_EX_TRANSPARENT) || !GetLastError()) {
        g_transparentBridge = bridge;
    } else {
        Wh_Log(L"Title bridge transparency failed: %u", GetLastError());
    }
}

void UpdateCaptionLayer(HWND main) {
    DWORD pixel = TintPixel(WindowColor());
    if (!(pixel >> 24) || (pixel >> 24) == 255) {
        RestoreTitleBridge(main);
        RemoveCaptionLayer();
        return;
    }
    RECT client{}, buttons{};
    if (!GetClientRect(main, &client) || client.right <= 0 ||
        FAILED(DwmGetWindowAttribute(main, DWMWA_CAPTION_BUTTON_BOUNDS, &buttons, sizeof(buttons))) ||
        buttons.bottom <= 0) {
        return;
    }
    SIZE size{client.right, buttons.bottom + 1};
    PrepareTitleBridge(main, size.cy);
    bool zoomed = IsZoomed(main) != FALSE;
    if (g_captionLayer && g_captionSize.cy == size.cy && g_captionPixel == pixel &&
        g_captionZoomed == zoomed && g_masks.dpi == GetDpiForWindow(main)) {
        return;
    }
    ListSurface strip{};
    if (!EnsureSurface(strip, nullptr, size.cx, size.cy)) {
        return;
    }
    int iconArea = std::min<int>(size.cx, MulDiv(60, GetDpiForWindow(main), 96));
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    bool copied = dc && BitBlt_Original(strip.dc, 0, 0, iconArea, size.cy, dc, 0, 0, SRCCOPY) && GdiFlush();
    if (dc) ReleaseDC_Original(main, dc);
    for (int y = 0; y < size.cy; ++y) {
        DWORD* line = strip.bits + y * size.cx;
        for (int x = 0; x < iconArea; ++x) {
            line[x] = copied && (line[x] >> 24) && line[x] != line[iconArea - 1] ? 0 : pixel;
        }
        std::fill(line + iconArea, line + size.cx, pixel);
    }
    UncoverCaption(main, strip);
    try {
        ComposeCaption(main, strip, iconArea, pixel);
        g_captionSize = size;
        g_captionPixel = pixel;
        g_captionZoomed = zoomed;
    } catch (...) {
        Wh_Log(L"Caption layer update failed: %08X", winrt::to_hresult());
        RemoveCaptionLayer();
    }
    FreeSurface(strip);
}

void UpdateCaptionColor(HWND main) {
    DWORD bg = WindowColor();
    COLORREF color = g_tintAlpha == 255 ? RGB(Channel(bg, 16), Channel(bg, 8), Channel(bg, 0))
                                       : DWMWA_COLOR_DEFAULT;
    if (color == g_captionColor) {
        return;
    }
    COLORREF previous = g_captionColor;
    g_captionColor = color;  // The attribute change can itself trigger a frame paint.
    HRESULT hr = DwmSetWindowAttribute(main, DWMWA_CAPTION_COLOR, &color, sizeof(color));
    if (FAILED(hr)) {
        g_captionColor = previous;
        Wh_Log(L"Caption colour failed: %08X", hr);
    }
}

// The window colour at the tint alpha, premultiplied. Under the extended DWM frame it is blended over
// the backdrop; at 0 it is transparent black, the backdrop alone. GDI fills write no alpha, so the
// pixel is copied from a 32-bit bitmap.
void FillClear(HDC dc, const RECT& rc) {
    DWORD pixel = TintPixel(WindowColor());
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), 1, 1, 1, 32, BI_RGB};
    if (!StretchDIBits(dc, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, 0, 0, 1, 1, &pixel, &info,
                       DIB_RGB_COLORS, SRCCOPY)) {
        FillRect(dc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
    }
}

// The main window fills its client area with opaque GDI colour, which under the DWM frame adds to
// the backdrop (white turns everything white). Its paint is replaced by transparent black; it clips
// its children so the lists are not painted over.
void ClearMain(HWND main, HDC dc, const RECT& rc) {
    UpdateCaptionColor(main);
    if (g_tintAlpha) {
        RECT buttons{};
        if (SUCCEEDED(DwmGetWindowAttribute(main, DWMWA_CAPTION_BUTTON_BOUNDS, &buttons, sizeof(buttons))) &&
            buttons.bottom > 0) {
            RECT strip = rc;
            strip.bottom = std::min(strip.bottom, buttons.bottom + 1);
            if (strip.bottom > strip.top) {
                FillRect(dc, &strip, (HBRUSH)GetStockObject(BLACK_BRUSH));
                ExcludeClipRect(dc, strip.left, strip.top, strip.right, strip.bottom);
            }
        }
    }
    // Layered children are not clipped out of their parent, and the list images under the hosts are
    // not repainted until Task Manager's UI thread is free again, so those areas are left alone.
    EnumChildWindows(main, [](HWND child, LPARAM param) -> BOOL {
        if (IsHostWindow(child) && IsWindowVisible(child)) {
            RECT host;
            GetWindowRect(child, &host);
            MapWindowPoints(nullptr, GetAncestor(child, GA_ROOT), (POINT*)&host, 2);
            ExcludeClipRect(reinterpret_cast<HDC>(param), host.left, host.top, host.right, host.bottom);
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(dc));
    FillClear(dc, rc);
}

// The frame paint draws the caption strip (under the extended frame, inside the client area, a pixel
// lower than the caption buttons) in transparent black around the app icon, which wiped the tint
// there. The tint is put back under what it drew: read back, blended under, written again. Only
// pixels less opaque than the tint are blended, so a strip already tinted (the frame was not
// repainted, or the rows below it) is left as it is. Rare: frame and main window paints only.
void TintCaption(HWND main) {
    if (g_captionLayer || g_captionColor != DWMWA_COLOR_DEFAULT || !g_tintAlpha) {
        return;
    }
    RECT caption{};
    if (FAILED(DwmGetWindowAttribute(main, DWMWA_CAPTION_BUTTON_BOUNDS, &caption, sizeof(caption)))) {
        return;
    }
    RECT client;
    if (!GetClientRect(main, &client) || caption.bottom <= 0 || client.right <= 0) {
        return;
    }
    int margin = MulDiv(4, GetDpiForWindow(main), 96);
    int width = client.right, height = std::min<int>(caption.bottom + margin, client.bottom);
    DWORD tint = TintPixel(WindowColor());
    int tintAlpha = Channel(tint, 24);
    if (!tintAlpha || height <= 0) {
        return;  // No tint: transparent black is already right.
    }
    ListSurface strip;
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"TintCaption: GetDCEx failed: %u", GetLastError());
        return;
    }
    if (EnsureSurface(strip, dc, width, height)) {
        if (!BitBlt_Original(strip.dc, 0, 0, width, height, dc, 0, 0, SRCCOPY) || !GdiFlush()) {
            Wh_Log(L"TintCaption: caption read failed");
            FreeSurface(strip);
            ReleaseDC_Original(main, dc);
            return;
        }
        for (DWORD* p = strip.bits; p < strip.bits + width * height; ++p) {
            if (Channel(*p, 24) >= tintAlpha) {
                continue;
            }
            int keep = 255 - Channel(*p, 24);
            DWORD out = 0;
            for (int shift = 0; shift < 32; shift += 8) {
                out |= DWORD(std::min(255, Channel(*p, shift) + Channel(tint, shift) * keep / 255)) << shift;
            }
            *p = out;
        }
        if (!BitBlt_Original(dc, 0, 0, width, height, strip.dc, 0, 0, SRCCOPY)) {
            Wh_Log(L"TintCaption: caption write failed");
        }
    }
    FreeSurface(strip);
    ReleaseDC_Original(main, dc);
}

SIZE g_clearedSize{};  // Client size at the last clearing of the main window. UI thread.

void EnsureClipChildren(HWND main) {
    LONG_PTR style = GetWindowLongPtrW(main, GWL_STYLE);
    if (!(style & WS_CLIPCHILDREN)) {
        SetWindowLongPtrW(main, GWL_STYLE, style | WS_CLIPCHILDREN);
        g_addedClipChildren = true;
    }
}

void RepaintMain(HWND main, const PAINTSTRUCT* ps) {
    EnsureClipChildren(main);
    ClearMain(main, ps->hdc, ps->rcPaint);
}

// The paint rect of the main window never includes the top 38 px of the client area (under the
// title bar), so they would keep Task Manager's first white fill. The whole client area is cleared
// through an unclipped DC instead.
void ClearWholeMain(HWND main) {
    EnsureClipChildren(main);
    RECT client;
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"ClearWholeMain: GetDCEx failed: %u", GetLastError());
        return;
    }
    if (GetClientRect(main, &client)) {
        ClearMain(main, dc, client);
        g_clearedSize = {client.right, client.bottom};
    }
    ReleaseDC_Original(main, dc);
}

// Dragging the top edge up also exposes pixels under the search/title island.
// The composition layer ends at the caption buttons, short of the island's bottom.
void RepairTitleBand(HWND main, HDC dc) {
    RECT buttons{}, title{};
    if (!g_tintAlpha || FAILED(DwmGetWindowAttribute(main, DWMWA_CAPTION_BUTTON_BOUNDS, &buttons, sizeof(buttons))) ||
        buttons.bottom <= 0 || !FindTitleBridge(main, buttons.bottom + 1, title)) {
        return;
    }
    title.top = buttons.bottom + 1;
    if (title.bottom > title.top) {
        FillClear(dc, title);
    }
}

// While the frame is dragged, avoid clearing the entire client area on every paint.
void ClearGrownArea(HWND main) {
    RECT client;
    if (!GetClientRect(main, &client)) {
        return;
    }
    SIZE old = g_clearedSize;
    if (client.right <= old.cx && client.bottom <= old.cy) {
        g_clearedSize = {client.right, client.bottom};
        return;
    }
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"ClearGrownArea: GetDCEx failed: %u", GetLastError());
        return;
    }
    if (client.bottom > old.cy) RepairTitleBand(main, dc);
    if (client.right > old.cx) {
        ClearMain(main, dc, {old.cx, 0, client.right, client.bottom});
    }
    if (client.bottom > old.cy) {
        ClearMain(main, dc, {0, old.cy, std::min(old.cx, client.right), client.bottom});
    }
    g_clearedSize = {client.right, client.bottom};
    ReleaseDC_Original(main, dc);
}

// Maintain the index on layout, not once per chart on every frame. Under g_mutex.
void SetPanePage(HWND bar, ScrollBarView& view, HWND page) {
    if (view.panePage == page) return;
    if (auto old = g_paneBars.find(view.panePage); old != g_paneBars.end()) {
        old->second.erase(bar);
        if (old->second.empty()) g_paneBars.erase(old);
    }
    view.panePage = page;
    if (page) g_paneBars[page].insert(bar);
}

// Performance has two panes in one DirectUI window. A wide chart moves
// behind the device list; its horizontal bar marks the actual viewport.
// Use the same bounds for painting, reserving and clearing the chart.
void ClipChartToPane(HWND chart, RECT& screen) {
    HWND page = GetParent(GetParent(chart));
    auto bars = g_paneBars.find(page);
    if (bars == g_paneBars.end()) return;
    for (HWND bar : bars->second) {
        if (!IsWindowVisible(bar) || GetParent(GetParent(bar)) != page) continue;
        RECT track;
        if (GetWindowRect(bar, &track) && screen.right > track.left && screen.left < track.right) {
            screen.left = std::max(screen.left, track.left);
            screen.right = std::min(screen.right, track.right);
            screen.bottom = std::min(screen.bottom, track.top);
            break;
        }
    }
}

// Child windows paint their own image (Details: list view inside the DirectUI page), so a parent's
// image must not cover them.
void ExcludeChildren(HDC dc, HWND list, HWND main, std::vector<HWND>* movedCharts) {
    for (HWND child = GetWindow(list, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT)) {
        if (!IsWindowVisible(child)) {
            continue;
        }
        RECT rc;
        GetWindowRect(child, &rc);
        if (HWND chart = GetWindow(child, GW_CHILD); chart && HasClass(chart, L"CvChartWindow")) {
            ClipChartToPane(chart, rc);
            if (IsRectEmpty(&rc)) {
                continue;
            }
            if (movedCharts) {
                for (; chart; chart = GetWindow(chart, GW_HWNDNEXT)) {
                    if (HasClass(chart, L"CvChartWindow")) movedCharts->push_back(chart);
                }
            }
        }
        MapWindowPoints(nullptr, main, (POINT*)&rc, 2);
        ExcludeClipRect(dc, rc.left, rc.top, rc.right, rc.bottom);
    }
}

LRESULT CALLBACK MainSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR);
void FlushHeldPaints(HWND main);

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original = DwmSetWindowAttribute;
using DwmExtendFrameIntoClientArea_t = decltype(&DwmExtendFrameIntoClientArea);
DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original = DwmExtendFrameIntoClientArea;

// The main DC bypasses child clipping. Scrolled charts can be entirely above
// the page even though their windows still have WS_VISIBLE.
bool ClipToParents(HWND hwnd, HWND main, RECT& rect) {
    for (HWND parent = GetParent(hwnd); parent && parent != main; parent = GetParent(parent)) {
        RECT client;
        if (!GetClientRect(parent, &client)) {
            return false;
        }
        MapWindowPoints(parent, main, reinterpret_cast<POINT*>(&client), 2);
        if (!IntersectRect(&rect, &rect, &client)) {
            return false;
        }
    }
    return true;
}

void PresentMovedCharts(const std::vector<HWND>& charts);

// Copies the drawn part of a list image into the main window.
void PresentNow(HWND hwnd, ListSurface& s, const RECT& rc, bool includeCharts = true) {
    // Hidden windows still draw: the Performance charts keep updating through GetDC on other pages.
    if (!IsWindowVisible(hwnd)) {
        return;
    }
    HWND main = GetAncestor(hwnd, GA_ROOT);
    POINT offset{};
    MapWindowPoints(hwnd, main, &offset, 1);
    RECT dst = rc;
    OffsetRect(&dst, offset.x, offset.y);
    if (HasClass(hwnd, L"CvChartWindow")) {
        RECT viewport;
        if (!GetWindowRect(hwnd, &viewport)) {
            return;
        }
        ClipChartToPane(hwnd, viewport);
        if (IsRectEmpty(&viewport)) {
            return;
        }
        MapWindowPoints(nullptr, main, reinterpret_cast<POINT*>(&viewport), 2);
        if (!IntersectRect(&dst, &dst, &viewport)) {
            return;
        }
    }
    if (!ClipToParents(hwnd, main, dst)) {
        return;
    }
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"GetDCEx failed: %u", GetLastError());
        return;
    }
    std::vector<HWND> charts;
    ExcludeChildren(dc, hwnd, main, includeCharts && HasClass(hwnd, L"DirectUIHWND") ? &charts : nullptr);
    BitBlt_Original(dc, dst.left, dst.top, dst.right - dst.left, dst.bottom - dst.top, s.dc,
                    dst.left - offset.x, dst.top - offset.y, SRCCOPY);
    ReleaseDC_Original(main, dc);
    if (!charts.empty()) PresentMovedCharts(charts);
}

// DirectUI scrolls the chart containers without asking chartv to draw.
// Fill the holes excluded above from the last completed chart images now,
// rather than leaving slices of the old frame until the next data sample.
void PresentMovedCharts(const std::vector<HWND>& charts) {
    for (HWND chart : charts) {
        auto it = g_surfaces.find(chart);
        if (it == g_surfaces.end() || !IsWindowVisible(chart)) continue;
        auto& image = it->second;
        if (image.depth || !image.dc) continue;
        RECT client;
        if (GetClientRect(chart, &client) && client.right == image.width && client.bottom == image.height) {
            PresentNow(chart, image, client, false);
        }
    }
}

// A ScrollBar control is drawn whole; a window with scroll bars only outside its client area.
bool IsScrollBarControl(HWND hwnd) {
    return HasClass(hwnd, L"ScrollBar");
}

// The client area of `hwnd` in its window coordinates.
RECT ClientInWindow(HWND hwnd) {
    RECT window, client;
    GetWindowRect(hwnd, &window);
    GetClientRect(hwnd, &client);
    MapWindowPoints(hwnd, nullptr, (POINT*)&client, 2);
    OffsetRect(&client, -window.left, -window.top);
    return client;
}

// Copies the scroll bar image of `hwnd` into the main window. Called under g_mutex.
void PresentScrollBarsNow(HWND hwnd, ListSurface& s) {
    if (!IsWindowVisible(hwnd)) {
        return;
    }
    HWND main = GetAncestor(hwnd, GA_ROOT);
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"GetDCEx failed: %u", GetLastError());
        return;
    }
    RECT window;
    GetWindowRect(hwnd, &window);
    MapWindowPoints(nullptr, main, (POINT*)&window, 2);
    if (!IsScrollBarControl(hwnd)) {
        RECT client = ClientInWindow(hwnd);
        ExcludeClipRect(dc, window.left + client.left, window.top + client.top, window.left + client.right,
                        window.top + client.bottom);
    }
    BitBlt_Original(dc, window.left, window.top, s.width, s.height, s.dc, 0, 0, SRCCOPY);
    ReleaseDC_Original(main, dc);
}

// When a tab switch hides windows, their areas are cleared and the new page is drawn in many paints
// (DirectUI elements, list views, charts). Showing each at once exposes a half-drawn page, so the
// clearing and the paints are copied together once the paints are done: WM_TIMER is dispatched only
// after all pending WM_PAINT.
constexpr UINT_PTR kPresentTimer = 0x7467;

// While the user drags the frame, the modal size loop dispatches WM_TIMER only at the end, so the
// lists would stay stale for the whole drag. Then clearings and paints are shown at once.
std::atomic<HWND> g_sizing;

// Called under g_mutex. The scroll bars are drawn again over the cleared areas: they are not
// repainted by their windows (an old area of a moved bar can overlap the new one).
void FlushClears(HWND main) {
    auto clears = g_pendingClears.find(main);
    if (clears == g_pendingClears.end()) {
        return;
    }
    if (HDC dc = GetDCEx(main, nullptr, DCX_CACHE)) {
        for (const RECT& rc : clears->second) {
            FillClear(dc, rc);
        }
        ReleaseDC_Original(main, dc);
    }
    g_pendingClears.erase(clears);
    g_clearsSince.erase(main);
    for (auto& [hwnd, view] : g_scrollBars) {
        if (view.image.dc && IsWindow(hwnd) && GetAncestor(hwnd, GA_ROOT) == main) {
            PresentScrollBarsNow(hwnd, view.image);
        }
    }
}

void PresentPending(HWND main) {
    if (g_unloading) {
        return;
    }
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    FlushClears(main);
    for (auto& [list, s] : g_surfaces) {
        if (s.depth > 0) continue;  // Still being drawn: its own EndRedirect presents it.
        if (!IsRectEmpty(&s.pending) && IsWindow(list) && GetAncestor(list, GA_ROOT) == main) {
            PresentNow(list, s, s.pending);
        }
        s.pending = {};
    }
}

// On theme changes Task Manager rebuilds the window frame (SWP_FRAMECHANGED), which wipes the pages
// copied into the main window, and then its UI thread is busy restyling XAML for about half a second:
// nothing repaints, so the pages would stay empty. The finished images are copied again from a
// worker thread meanwhile. Owned by the mod: stopped and joined in Wh_ModBeforeUninit, while the
// hooks it calls through are still installed.
constexpr DWORD kRefreshDuration = 1500;  // ms
constexpr DWORD kRefreshInterval = 16;    // ms, one frame
// Started on the UI thread, stopped on Windhawk's thread: both under g_refreshLock.
std::mutex g_refreshLock;
HANDLE g_refreshThread;
HANDLE g_refreshStop;  // Manual-reset event: set on unload.
std::atomic<DWORD> g_refreshUntil;

void RefreshAll(HWND main) {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    for (auto& [list, s] : g_surfaces) {
        if (s.depth == 0 && s.dc && IsWindow(list) && GetAncestor(list, GA_ROOT) == main) {
            // This pass already visits every chart. Don't scan all surfaces again per page.
            PresentNow(list, s, RECT{0, 0, s.width, s.height}, false);
        }
    }
    for (auto& [hwnd, view] : g_scrollBars) {
        if (view.image.dc && IsWindow(hwnd) && GetAncestor(hwnd, GA_ROOT) == main) {
            PresentScrollBarsNow(hwnd, view.image);
        }
    }
}

DWORD WINAPI RefreshThread(LPVOID param) {
    HWND main = static_cast<HWND>(param);
    while (WaitForSingleObject(g_refreshStop, kRefreshInterval) == WAIT_TIMEOUT && !g_unloading &&
           int(g_refreshUntil - GetTickCount()) > 0) {
        RefreshAll(main);
    }
    return 0;
}

void ScheduleRefresh(HWND main) {
    std::lock_guard<std::mutex> lock(g_refreshLock);
    if (g_unloading) {
        return;  // Checked under the lock: StopRefresh cannot have run in between.
    }
    g_refreshUntil = GetTickCount() + kRefreshDuration;
    if (g_refreshThread && WaitForSingleObject(g_refreshThread, 0) == WAIT_TIMEOUT) {
        return;  // Still running; the deadline was extended.
    }
    if (g_refreshThread) {
        CloseHandle(g_refreshThread);
    }
    if (!g_refreshStop) {
        g_refreshStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!g_refreshStop) {
            Wh_Log(L"Refresh event failed: %u", GetLastError());
            g_refreshThread = nullptr;
            return;
        }
    }
    g_refreshThread = CreateThread(nullptr, 0, RefreshThread, main, 0, nullptr);
    if (!g_refreshThread) {
        Wh_Log(L"Refresh thread failed: %u", GetLastError());
    }
}

// Sent outside the lock: the window threads take it while painting.
void RemoveSubclasses() {
    std::vector<HWND> windows;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        windows.reserve(g_trackedChildren.size() + g_mainWindows.size());
        windows.insert(windows.end(), g_trackedChildren.begin(), g_trackedChildren.end());
        windows.insert(windows.end(), g_mainWindows.begin(), g_mainWindows.end());
        g_trackedChildren.clear();
        g_mainWindows.clear();
    }
    for (HWND hwnd : windows) {
        if (IsWindow(hwnd)) {
            SendMessageW(hwnd, kUnsubclassMessage, 0, 0);
        }
    }
}

void StopRefresh() {
    std::lock_guard<std::mutex> lock(g_refreshLock);
    g_unloading = true;
    if (g_refreshThread) {
        SetEvent(g_refreshStop);
        WaitForSingleObject(g_refreshThread, INFINITE);
        CloseHandle(g_refreshThread);
        g_refreshThread = nullptr;
    }
    if (g_refreshStop) {
        CloseHandle(g_refreshStop);
        g_refreshStop = nullptr;
    }
}

// Direct calls: during unload the hooks are already removed; while hooked, the hook forces alpha 1.
void SetHostsAlpha(HWND main, BYTE alpha) {
    EnumChildWindows(main, [](HWND child, LPARAM param) -> BOOL {
        if (IsHostWindow(child)) {
            SetLayeredWindowAttributes(child, 0, BYTE(param), LWA_ALPHA);
        }
        return TRUE;
    }, alpha);
}

// The hosts are layered, so the main window's invalidation does not reach them. RDW_UPDATENOW
// (painting before returning) only on the window's own thread; elsewhere it is only invalidated.
void RedrawEverything(HWND main, bool now = true) {
    UINT flags = RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | (now ? RDW_UPDATENOW : 0);
    RedrawWindow(main, nullptr, nullptr, flags | RDW_FRAME);
    EnumChildWindows(main, [](HWND child, LPARAM flags) -> BOOL {
        if (IsHostWindow(child)) {
            RedrawWindow(child, nullptr, nullptr, UINT(flags));
        }
        return TRUE;
    }, flags);
}

// DirectUI (dui70) keeps each element's measured size and measures again only when the element
// changes, so names measured with the previous row font kept their old width and were cut off
// with "..." until the page was rebuilt. Each DirectUI window holds its root element at window
// extra offset 0 (HWNDElement::StaticWndProc); the exported _InvalidateCachedDSConstraints marks
// that whole tree for measuring, and a WM_SIZE pair (the real size last) lays it out again.
// dui70 registers the class for Task Manager (its module), so a window qualifies when its root
// element's vtable lies in dui70 or Task Manager. UI thread of the windows.
bool IsOwnThread(HWND hwnd);

bool IsDirectUiElement(void* element) {
    HMODULE owner = nullptr;
    void* vtable = nullptr;
    if (!ReadProcessMemory(GetCurrentProcess(), element, &vtable, sizeof(vtable), nullptr) || !vtable) {
        return false;
    }
    return GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                              static_cast<LPCWSTR>(vtable), &owner) &&
           (owner == GetModuleHandleW(L"dui70.dll") || owner == GetModuleHandleW(nullptr));
}

void RelayoutDirectUi(HWND main) {
    using Invalidate_t = void(__cdecl*)(void* element);
    HMODULE dui = GetModuleHandleW(L"dui70.dll");
    if (!dui) {
        return;
    }
    struct Exports {
        Invalidate_t invalidate;
        HMODULE module;
    } exports{reinterpret_cast<Invalidate_t>(GetProcAddress(
                  dui, "?_InvalidateCachedDSConstraints@Element@DirectUI@@KAXPEAV12@@Z")),
              GetModuleHandleW(nullptr)};
    if (!exports.invalidate) {
        Wh_Log(L"dui70 layout export not found");
        return;
    }
    EnumChildWindows(main, [](HWND hwnd, LPARAM param) -> BOOL {
        auto& exports = *reinterpret_cast<Exports*>(param);
        RECT client;
        if (!HasClass(hwnd, L"DirectUIHWND") || !IsOwnThread(hwnd) ||
            GetClassLongPtrW(hwnd, GCLP_HMODULE) != reinterpret_cast<ULONG_PTR>(exports.module) ||
            !GetClientRect(hwnd, &client)) {
            return TRUE;
        }
        if (void* root = reinterpret_cast<void*>(GetWindowLongPtrW(hwnd, 0)); root && IsDirectUiElement(root)) {
            exports.invalidate(root);
            SendMessageW(hwnd, WM_SIZE, SIZE_RESTORED, MAKELPARAM(client.right + 1, client.bottom));
            SendMessageW(hwnd, WM_SIZE, SIZE_RESTORED, MAKELPARAM(client.right, client.bottom));
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&exports));
}

// Undoes every change to the main window. UI thread, after its subclass is removed.
void FreeThreadText();

void RestoreMain(HWND main) {
    RestoreTitleBridge(main);
    RemoveCaptionLayer();
    if (g_captionColor != DWMWA_COLOR_DEFAULT) {
        g_captionColor = DWMWA_COLOR_DEFAULT;
        HRESULT hr = DwmSetWindowAttribute(main, DWMWA_CAPTION_COLOR, &g_captionColor, sizeof(g_captionColor));
        if (FAILED(hr)) {
            Wh_Log(L"Restoring caption colour failed: %08X", hr);
        }
    }
    xaml::StopFindingPage(main);
    xaml::Restore();
    SetHostsAlpha(main, 255);
    if (PagesUseAccent()) {
        DWM_BLURBEHIND blur{DWM_BB_ENABLE, FALSE};
        DwmEnableBlurBehindWindow(main, &blur);
        ACCENT_POLICY policy{};
        WINCOMPATTRDATA data{WCA_ACCENT_POLICY, &policy, sizeof(policy)};
        if (SetWindowCompositionAttribute) {
            SetWindowCompositionAttribute(main, &data);
        }
    }
    // Direct calls: Windhawk removed the hooks before Wh_ModUninit.
    DwmSetWindowAttribute(main, DWMWA_SYSTEMBACKDROP_TYPE, &g_requestedBackdrop, sizeof(int));
    DwmExtendFrameIntoClientArea(main, &g_requestedMargins);
    if (g_addedClipChildren) {
        SetWindowLongPtrW(main, GWL_STYLE, GetWindowLongPtrW(main, GWL_STYLE) & ~WS_CLIPCHILDREN);
        g_addedClipChildren = false;
    }
    RelayoutDirectUi(main);  // Names measured with the row font, measured again with Task Manager's.
    // Painted now; the paint hooks are already removed.
    RedrawEverything(main);
    FreeThreadText();
}

constexpr UINT_PTR kPaletteTimer = 0x746C;
// A frame change dropped during a theme refresh (see SetWindowPos_Hook) is applied once the refresh
// ends: some of them are the ones that turn the caption into client area, and without them the
// system caption is drawn over Task Manager's own title (a doubled title bar).
constexpr UINT_PTR kFrameTimer = 0x746D;
using SetWindowPos_t = decltype(&SetWindowPos);
extern SetWindowPos_t SetWindowPos_Original;
bool g_frameChangeDropped = false;  // UI thread.

void ApplyDroppedFrameChange(HWND main) {
    int left = int(g_refreshUntil - GetTickCount());
    if (left > 0) {
        if (!SetTimer(main, kFrameTimer, left + 50, nullptr)) {
            Wh_Log(L"Frame timer failed: %u", GetLastError());
        }
        return;
    }
    KillTimer(main, kFrameTimer);
    if (g_frameChangeDropped) {
        g_frameChangeDropped = false;
        SetWindowPos_Original(main, nullptr, 0, 0, 0, 0,
                              SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

LRESULT CALLBACK MainSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR) {
    if (msg == kUnsubclassMessage) {
        KillTimer(hwnd, kPresentTimer);
        KillTimer(hwnd, kPaletteTimer);
        KillTimer(hwnd, kFrameTimer);
        RemoveWindowSubclass(hwnd, MainSubclass, kSubclassId);
        if (g_frameChangeDropped) {
            // Not left for the timer just killed. Direct call: the hooks are already removed.
            g_frameChangeDropped = false;
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        }
        RestoreMain(hwnd);
        return 0;
    }
    if (g_unloading && msg != WM_NCDESTROY) {
        return DefSubclassProc(hwnd, msg, wp, lp);  // Until the unsubclass message arrives.
    }
    // KillTimer doesn't remove already queued messages. Keep DLL addresses
    // out of WM_TIMER so queued ticks are harmless after unsubclassing.
    if (msg == WM_TIMER && !lp) {
        switch (wp) {
            case kPresentTimer:
                KillTimer(hwnd, wp);
                PresentPending(hwnd);
                return 0;
            case xaml::kFindPageTimer:
                KillTimer(hwnd, wp);
                xaml::FindPageNow(hwnd);
                return 0;
            case xaml::kRestoreSizeTimer:
                xaml::PutSizeBack();
                return 0;
        }
    }
    if (msg == WM_TIMER && wp == kPaletteTimer) {
        KillTimer(hwnd, kPaletteTimer);
        // DirectUI can read the previous palette while XAML is processing
        // the broadcast. Reapply it locally once the UI queue is idle.
        DefSubclassProc(hwnd, WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"ImmersiveColorSet"));
        return 0;
    }
    if (msg == kFlushHeldMessage) {
        FlushHeldPaints(hwnd);
        return 0;
    }
    if (msg == kRelayoutMessage) {
        RelayoutDirectUi(hwnd);
        RedrawEverything(hwnd);
        return 0;
    }
    if (msg == WM_TIMER && wp == kFrameTimer) {
        ApplyDroppedFrameChange(hwnd);
        return 0;
    }
    if (msg == WM_ERASEBKGND) {
        return 1;  // Painted in RepaintMain; erasing would wipe the list images (see there).
    }
    switch (msg) {
        case WM_PAINT: {
            // Task Manager leaves the main window's paint to DefWindowProc, whose internal BeginPaint
            // bypasses the hooks, so the client area would keep its first opaque white GDI fill.
            // DWM hides it on screen, but screen capture through GDI shows it under the XAML islands.
            // While the frame is dragged every frame repaints the whole client area, and clearing it
            // each time makes resizing lag. The white fill is only visible to GDI screen capture, so
            // the paint is skipped until WM_EXITSIZEMOVE repaints once.
            // With a tint the uncleared area shows, so only the area the window grew by is filled
            // then, and the caption strip the frame paint wiped is tinted again.
            if (g_sizing == hwnd) {
                ValidateRect(hwnd, nullptr);
                ClearGrownArea(hwnd);
                TintCaption(hwnd);
                return 0;
            }
            ValidateRect(hwnd, nullptr);
            ClearWholeMain(hwnd);
            // The app icon of the caption is drawn by the frame paint into the same top strip.
            DefSubclassProc(hwnd, WM_NCPAINT, 1, 0);
            UpdateCaptionLayer(hwnd);
            TintCaption(hwnd);
            return 0;
        }
        case WM_NCPAINT:
        case WM_NCACTIVATE: {
            // Both draw the caption strip again (see TintCaption).
            LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
            TintCaption(hwnd);
            return result;
        }
        case WM_ENTERSIZEMOVE:
            g_sizing = hwnd;
            break;
        case WM_EXITSIZEMOVE:
            g_sizing = nullptr;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE:
        case WM_DWMCOLORIZATIONCOLORCHANGED:
        case WM_DWMCOMPOSITIONCHANGED: {
            // Before Task Manager handles it: its frame change is dropped only during a refresh.
            // Not before the window is shown: in the dark theme Task Manager sends itself
            // WM_THEMECHANGED while starting, and the frame changes that follow are the ones that
            // turn the caption into client area (dropped, the system caption stayed visible).
            if (msg == WM_THEMECHANGED) g_masks.dpi = 0;  // Another visual style: reload the masks.
            if (!IsWindowVisible(hwnd)) {
                return DefSubclassProc(hwnd, msg, wp, lp);
            }
            g_refreshUntil = GetTickCount() + kRefreshDuration;
            bool palette = msg == WM_SETTINGCHANGE && lp &&
                           !lstrcmpiW(reinterpret_cast<LPCWSTR>(lp), L"ImmersiveColorSet");
            LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
            if (palette && !SetTimer(hwnd, kPaletteTimer, 50, nullptr)) {
                Wh_Log(L"Palette refresh timer failed: %u", GetLastError());
            }
            ScheduleRefresh(hwnd);
            return result;
        }
        case WM_NCDESTROY:
            g_transparentBridge = nullptr;
            RemoveCaptionLayer();
            g_captionColor = DWMWA_COLOR_DEFAULT;
            RemoveWindowSubclass(hwnd, MainSubclass, kSubclassId);
            {
                std::lock_guard<std::recursive_mutex> lock(g_mutex);
                g_mainWindows.erase(hwnd);
                g_pendingClears.erase(hwnd);
                g_clearsSince.erase(hwnd);
            }
            // The timers die with the window; a later main window starts with no state of this one.
            g_frameChangeDropped = false;
            if (g_sizing == hwnd) {
                g_sizing = nullptr;
            }
            xaml::StopFindingPage(hwnd);
            xaml::Restore();  // Revokes the handlers: the frames may outlive this window.
            xaml::Reset();    // A later main window in this process is set up afresh.
            break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void SchedulePresent(HWND main) {
    if (g_unloading || !IsSubclassedMain(main)) {
        return;  // Only the unsubclass message kills the timer.
    }
    if (!SetTimer(main, kPresentTimer, 0, nullptr)) {
        Wh_Log(L"Present timer failed: %u", GetLastError());
        PresentPending(main);
    }
}

// WM_TIMER (SchedulePresent) is not delivered while input keeps arriving: dragging the Performance
// splitter held its paints for up to a second. A posted message is delivered before input, so a
// thread pool timer posts one a frame after the first held paint.
PTP_TIMER g_heldTimer;
std::atomic<HWND> g_heldMain;

void CALLBACK FlushHeldSoon(PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER) {
    if (HWND main = g_heldMain.exchange(nullptr); main && !g_unloading) {
        PostMessageW(main, kFlushHeldMessage, 0, 0);
    }
}

void ArmHeldFlush(HWND main) {
    if (!g_heldTimer || g_unloading) {
        return;
    }
    g_heldMain = main;
    LARGE_INTEGER due;
    due.QuadPart = -LONGLONG(kMaxHeldPaint) * 10000;  // Relative, in 100 ns units.
    FILETIME ft{due.LowPart, DWORD(due.HighPart)};
    SetThreadpoolTimer(g_heldTimer, &ft, 0, 0);
}

// Paints still waiting are drawn now, so the frame shown is whole rather than whatever was drawn
// in the frame so far.
void FlushHeldPaints(HWND main) {
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        if (g_pendingClears.find(main) == g_pendingClears.end()) {
            return;
        }
    }
    RedrawWindow(main, nullptr, nullptr, RDW_UPDATENOW | RDW_ALLCHILDREN);
    PresentPending(main);
}

// Ordinary paints (scrolling, live updates) are shown at once: WM_TIMER comes after every other
// message, so deferring them makes scrolling lag. Only while a page switch has cleared areas waiting
// are paints held back, to be shown together with the clearing.
void Present(HWND hwnd, ListSurface& s, const RECT& rc) {
    HWND main = GetAncestor(hwnd, GA_ROOT);
    if (g_sizing == main) {
        FlushClears(main);
    }
    if (g_pendingClears.find(main) == g_pendingClears.end()) {
        RECT all;
        UnionRect(&all, &rc, &s.pending);  // Held while it was drawn (see PresentPending).
        s.pending = {};
        PresentNow(hwnd, s, all);
        return;
    }
    UnionRect(&s.pending, &s.pending, &rc);
    // Counted from the first held paint: a page switch's burst of paints stays together however
    // long the navigation before it took, while a drag still shows a frame at a time.
    auto [since, first] = g_clearsSince.try_emplace(main, GetTickCount64());
    if (GetTickCount64() - since->second >= kMaxHeldPaint) {
        PresentPending(main);
    } else if (first) {
        ArmHeldFlush(main);
    }
}

// Scrolling moves pixels inside the (invisible) host and repaints only the area uncovered. The
// list image is moved the same way, so it is not repainted whole on every step (a maximized 4K
// window scrolled visibly slower).
using ScrollWindowEx_t = decltype(&ScrollWindowEx);
ScrollWindowEx_t ScrollWindowEx_Original;

// Moves the list pixels already shown in the main window instead of copying the whole moved image
// again: on a maximized 4K window that copy took ~16 ms a step, as GDI waits for DWM on the window's
// surface. Only when the shown image is current (nothing held) and not cut by a parent. Called under
// g_mutex.
bool ScrollShown(HWND hwnd, const ListSurface& s, const RECT& moved, int dx, int dy) {
    HWND main = GetAncestor(hwnd, GA_ROOT);
    if (g_pendingClears.count(main) || !IsRectEmpty(&s.pending) || !IsWindowVisible(hwnd)) {
        return false;
    }
    POINT offset{};
    MapWindowPoints(hwnd, main, &offset, 1);
    RECT to = moved;
    OffsetRect(&to, offset.x, offset.y);
    RECT visible = to;
    RECT from = to;  // The source must be shown too, or hidden pixels move in.
    OffsetRect(&from, -dx, -dy);
    RECT shownFrom = from;
    if (!ClipToParents(hwnd, main, visible) || !EqualRect(&visible, &to) ||
        !ClipToParents(hwnd, main, shownFrom) || !EqualRect(&shownFrom, &from)) {
        return false;
    }
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"GetDCEx failed: %u", GetLastError());
        return false;
    }
    std::vector<HWND> charts;
    ExcludeChildren(dc, hwnd, main, HasClass(hwnd, L"DirectUIHWND") ? &charts : nullptr);
    BOOL ok = BitBlt_Original(dc, to.left, to.top, to.right - to.left, to.bottom - to.top, dc, to.left - dx,
                              to.top - dy, SRCCOPY);
    ReleaseDC_Original(main, dc);
    if (!charts.empty()) PresentMovedCharts(charts);
    return ok;
}

bool ScrollSurface(HWND hwnd, int dx, int dy, const RECT* scroll, const RECT* clip) {
    RECT client;
    GetClientRect(hwnd, &client);
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    auto it = g_surfaces.find(hwnd);
    if (it == g_surfaces.end() || it->second.depth > 0 || !it->second.dc ||
        it->second.width != client.right || it->second.height != client.bottom) {
        return false;
    }
    ListSurface& s = it->second;
    RECT area = client, bounds = client;
    if (scroll) {
        IntersectRect(&area, &area, scroll);
    }
    if (clip) {
        IntersectRect(&bounds, &bounds, clip);
    }
    // The pixels of `area` that land inside `bounds` once moved.
    RECT dst = area;
    OffsetRect(&dst, dx, dy);
    if (IntersectRect(&dst, &dst, &bounds)) {
        RECT src = dst;
        OffsetRect(&src, -dx, -dy);
        BitBlt_Original(s.dc, dst.left, dst.top, dst.right - dst.left, dst.bottom - dst.top, s.dc, src.left,
                        src.top, SRCCOPY);
        GdiFlush();
        if (!ScrollShown(hwnd, s, dst, dx, dy)) {
            Present(hwnd, s, dst);
        }
    }
    return true;
}

int WINAPI ScrollWindowEx_Hook(HWND hwnd, int dx, int dy, const RECT* scroll, const RECT* clip, HRGN update,
                               LPRECT updateRect, UINT flags) {
    int result = ScrollWindowEx_Original(hwnd, dx, dy, scroll, clip, update, updateRect, flags);
    if (!g_unloading && result != ERROR && IsListWindow(hwnd) && !ScrollSurface(hwnd, dx, dy, scroll, clip)) {
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    return result;
}

// The list image lives in the main window, so when a list (or its host) is hidden, moved or resized
// - switching pages, resizing the window - its old area must be cleared there and the lists that
// remain visible redrawn.

void ClearInMain(HWND hwnd, const RECT& screenRect) {
    if (g_unloading) {
        return;
    }
    HWND main = GetAncestor(hwnd, GA_ROOT);
    RECT rc = screenRect;
    MapWindowPoints(nullptr, main, (POINT*)&rc, 2);
    // SetTimer resets an existing timer. During a continuous scroll, keep
    // the first deadline instead of postponing it on each move and paint.
    bool first;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        auto& clears = g_pendingClears[main];
        first = clears.empty();
        clears.push_back(rc);
    }
    RedrawWindow(main, &rc, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
    // The list host is layered, so the main window's invalidation does not reach it: the page
    // underneath has to repaint the cleared area itself.
    for (HWND host = GetParent(hwnd); host; host = GetParent(host)) {
        if (IsHostWindow(host)) {
            RECT inHost = screenRect;
            MapWindowPoints(nullptr, host, (POINT*)&inHost, 2);
            RedrawWindow(host, &inHost, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
            break;
        }
    }
    if (first) {
        SchedulePresent(main);
    }
}

// Where the window was before a position change, if it was showing anything there. A window that
// was hidden left nothing behind; clearing its old rect would punch holes into the page still shown
// (switching to Performance moves its hidden charts into place).
struct TrackedPosition {
    RECT rect;
    bool visible;
    int wheelRemainder = 0;
};

constexpr UINT_PTR kScrollBarTimer = 0x746B;  // On a window with scroll bars: their animation.

// On the window's own thread, when the window goes away or the mod unloads.
void FreeWindowSurface(HWND hwnd) {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    auto it = g_surfaces.find(hwnd);
    if (it != g_surfaces.end() && it->second.depth == 0) {
        FreeSurface(it->second);
        g_surfaces.erase(it);
    }
    if (auto bars = g_scrollBars.find(hwnd); bars != g_scrollBars.end()) {
        SetPanePage(hwnd, bars->second, nullptr);
        FreeSurface(bars->second.image);
        g_scrollBars.erase(bars);
    }
    g_gdiTextWindows.erase(hwnd);
    g_lostPaints.erase(hwnd);
}

void AnimateScrollBars(HWND hwnd);
void OnScrollBarMessage(HWND hwnd, UINT msg);

struct GridBars {
    HWND horizontal = nullptr;
    HWND vertical = nullptr;
};

GridBars VisibleGridBars(HWND page) {
    GridBars bars;
    EnumChildWindows(page, [](HWND child, LPARAM data) -> BOOL {
        if (IsScrollBarControl(child) && IsWindowVisible(child)) {
            auto& bars = *reinterpret_cast<GridBars*>(data);
            if (GetWindowLongPtrW(child, GWL_STYLE) & SBS_VERT) {
                bars.vertical = child;
            } else {
                bars.horizontal = child;
            }
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&bars));
    return bars;
}

bool ShiftWheel(HWND hwnd, WPARAM wp, int& remainder) {
    HWND bar = nullptr;
    if (HasClass(hwnd, L"DirectUIHWND")) {
        bar = VisibleGridBars(hwnd).horizontal;
        if (!bar) return false;
    } else if (!(GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_HSCROLL)) {
        return false;
    }
    int delta = remainder + GET_WHEEL_DELTA_WPARAM(wp);
    remainder = delta % WHEEL_DELTA;
    int steps = delta / WHEEL_DELTA;
    if (bar) {
        for (int i = 0; i < abs(steps) * 3 && IsWindow(bar); ++i) {
            SendMessageW(GetParent(bar), WM_HSCROLL, steps > 0 ? SB_LINELEFT : SB_LINERIGHT,
                         reinterpret_cast<LPARAM>(bar));
        }
    } else if (steps && HasClass(hwnd, L"SysListView32")) {
        SendMessageW(hwnd, LVM_SCROLL, -steps * MulDiv(30, GetDpiForWindow(hwnd), 96), 0);
    } else if (steps) {
        return false;
    }
    return true;
}

// DirectUI brings an already visible row into view on button-up, shifting
// the viewport by the focus border. Keep intentional larger movements.
void RestoreGridPosition(HWND bar, int before, UINT message) {
    if (!bar || !IsWindowVisible(bar)) return;
    int drift = GetScrollPos(bar, SB_CTL) - before;
    if (!drift || abs(drift) > 2) return;
    SetScrollPos(bar, SB_CTL, before, TRUE);
    SendMessageW(GetParent(bar), message, MAKEWPARAM(SB_THUMBTRACK, before), reinterpret_cast<LPARAM>(bar));
}

LRESULT SelectGridRow(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    GridBars bars = VisibleGridBars(hwnd);
    int x = bars.horizontal ? GetScrollPos(bars.horizontal, SB_CTL) : 0;
    int y = bars.vertical ? GetScrollPos(bars.vertical, SB_CTL) : 0;
    LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
    RestoreGridPosition(bars.horizontal, x, WM_HSCROLL);
    RestoreGridPosition(bars.vertical, y, WM_VSCROLL);
    return result;
}

LRESULT CALLBACK TrackSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
    auto* old = reinterpret_cast<TrackedPosition*>(data);
    // A cold light launch uses explicit system colours. On a live switch
    // Task Manager sends CLR_DEFAULT instead; its RGB bits are black, which
    // leaks into icon masks, hover brushes and separators in themed lists.
    if (!g_unloading && (msg == LVM_SETBKCOLOR || msg == LVM_SETTEXTBKCOLOR || msg == LVM_SETTEXTCOLOR) &&
        static_cast<COLORREF>(lp) == CLR_DEFAULT && HasClass(hwnd, L"SysListView32")) {
        lp = GetSysColor(msg == LVM_SETTEXTCOLOR ? COLOR_WINDOWTEXT : COLOR_WINDOW);
    }
    if (!g_unloading && msg == WM_MOUSEWHEEL && (wp & MK_SHIFT) &&
        ShiftWheel(hwnd, wp, old->wheelRemainder)) {
        return 0;
    }
    if (!g_unloading && msg == WM_LBUTTONUP && HasClass(hwnd, L"DirectUIHWND")) {
        return SelectGridRow(hwnd, msg, wp, lp);
    }
    if (msg == kUnsubclassMessage) {
        KillTimer(hwnd, kScrollBarTimer);
        RemoveWindowSubclass(hwnd, TrackSubclass, kSubclassId);
        delete old;
        FreeWindowSurface(hwnd);
        return 0;
    }
    if (msg == WM_TIMER && wp == kScrollBarTimer) {
        if (g_unloading) {
            KillTimer(hwnd, kScrollBarTimer);
        } else {
            AnimateScrollBars(hwnd);
        }
        return 0;
    }
    switch (msg) {
        case WM_WINDOWPOSCHANGING:
            GetWindowRect(hwnd, &old->rect);
            old->visible = IsWindowVisible(hwnd);
            if (old->visible && HasClass(hwnd, L"CvChartWindow")) {
                std::lock_guard<std::recursive_mutex> lock(g_mutex);
                ClipChartToPane(hwnd, old->rect);
            }
            break;
        case WM_WINDOWPOSCHANGED: {
            auto* pos = reinterpret_cast<WINDOWPOS*>(lp);
            bool changed = (pos->flags & SWP_HIDEWINDOW) || !(pos->flags & SWP_NOMOVE) || !(pos->flags & SWP_NOSIZE);
            if (changed && old->visible && !IsRectEmpty(&old->rect)) {
                // A list-view header grows to the left as the columns scroll.
                // Its visible area stays put; queuing a page clear on every
                // step would defer the entire list until input stops.
                RECT now;
                if (HasClass(hwnd, L"SysHeader32") && IsWindowVisible(hwnd) &&
                    GetWindowRect(hwnd, &now) && now.top == old->rect.top &&
                    now.bottom == old->rect.bottom && now.right == old->rect.right) {
                    InvalidateRect(hwnd, nullptr, FALSE);
                } else {
                    ClearInMain(hwnd, old->rect);
                }
            }
            break;
        }
        case WM_NCDESTROY:
            RemoveWindowSubclass(hwnd, TrackSubclass, kSubclassId);
            delete old;
            FreeWindowSurface(hwnd);  // Not mid-paint: WM_NCDESTROY does not come inside its own paint.
            {
                std::lock_guard<std::recursive_mutex> lock(g_mutex);
                g_trackedChildren.erase(hwnd);
            }
            break;
    }
    LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
    if (!g_unloading) {
        OnScrollBarMessage(hwnd, msg);
    }
    return result;
}

// Under g_mutex, checked against g_unloading: RemoveSubclasses takes its list under the same lock
// once g_unloading is set, so every subclass is either in that list or never installed.
void Track(HWND hwnd) {
    DWORD_PTR existing;
    if (FindWindowSubclass(hwnd, TrackSubclass, kSubclassId, &existing)) {
        return;
    }
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (g_unloading) {
        return;
    }
    auto* position = new TrackedPosition{};
    if (!SetWindowSubclass(hwnd, TrackSubclass, kSubclassId, reinterpret_cast<DWORD_PTR>(position))) {
        delete position;
        return;
    }
    g_trackedChildren.insert(hwnd);
}

// ---- Scroll bars -------------------------------------------------------------------------------
// user32 draws scroll bars itself, outside BeginPaint: the ScrollBar controls of the DirectUI pages
// and the non-client scroll bars of the Details and Services list views. That drawing stays in the
// invisible host. The mod draws its own scroll bars into the main window instead, in the style of
// the XAML pages (Settings): a thin indicator while the list is used, a wider thumb with arrows
// under the pointer, nothing when idle. Input still goes to user32's scroll bars; the drawing
// follows their layout (GetScrollBarInfo).

constexpr UINT kScrollBarFrame = 16;             // ms
constexpr DWORD kScrollBarIdle = 1500;           // ms the indicator stays after the list is used
constexpr DWORD kScrollBarCollapseDelay = 400;   // ms the bar stays expanded after the pointer leaves
constexpr int kScrollBarStep = 48;               // Animation progress per frame, of 256 (about 90 ms).
// Sizes at 96 DPI, as in the XAML ScrollBar.
constexpr float kIndicatorWidth = 2;
constexpr float kThumbWidth = 6;
constexpr float kIndicatorInset = 3;  // From the outer edge.
constexpr float kArrowHeight = 4;

bool PageBackground(HWND chart, DWORD* background, bool fromChart = false);

bool HasScrollBars(HWND hwnd) {
    return IsScrollBarControl(hwnd) || (GetWindowLongPtrW(hwnd, GWL_STYLE) & (WS_VSCROLL | WS_HSCROLL));
}

bool IsOwnThread(HWND hwnd) {
    return GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId();
}

// Sends SBM_GETSCROLLBARINFO to a ScrollBar control: only on its own thread, outside g_mutex.
bool ReadBarPart(HWND hwnd, LONG object, const RECT& window, BarPart* part) {
    SCROLLBARINFO info{sizeof(info)};
    if (!GetScrollBarInfo(hwnd, object, &info) ||
        (info.rgstate[0] & (STATE_SYSTEM_INVISIBLE | STATE_SYSTEM_OFFSCREEN))) {
        return false;
    }
    part->rect = info.rcScrollBar;
    OffsetRect(&part->rect, -window.left, -window.top);
    part->vertical = object == OBJID_VSCROLL ||
                     (object == OBJID_CLIENT && (GetWindowLongPtrW(hwnd, GWL_STYLE) & SBS_VERT));
    bool usable = !(info.rgstate[0] & STATE_SYSTEM_UNAVAILABLE) && info.xyThumbBottom > info.xyThumbTop;
    part->thumbStart = usable ? info.xyThumbTop : 0;
    part->thumbEnd = usable ? info.xyThumbBottom : 0;
    part->arrow = info.dxyLineButton;
    return !IsRectEmpty(&part->rect);
}

int ReadBars(HWND hwnd, const RECT& window, BarPart parts[2]) {
    if (IsScrollBarControl(hwnd)) {
        return ReadBarPart(hwnd, OBJID_CLIENT, window, &parts[0]) ? 1 : 0;
    }
    int count = 0;
    count += ReadBarPart(hwnd, OBJID_VSCROLL, window, &parts[count]) ? 1 : 0;
    count += ReadBarPart(hwnd, OBJID_HSCROLL, window, &parts[count]) ? 1 : 0;
    return count;
}

// The background the bars sit on: a list view's own, or the page's. Called under g_mutex.
bool BarBackground(HWND hwnd, DWORD* background) {
    auto it = g_surfaces.find(hwnd);
    if (it != g_surfaces.end() && it->second.hasBackground) {
        *background = it->second.background;
        return true;
    }
    return PageBackground(hwnd, background);
}

// The list background as RebuildAlpha turns it: the tint, premultiplied.
DWORD TintPixel(DWORD background) {
    DWORD a = DWORD(g_tintAlpha);
    return a << 24 | DWORD(Channel(background, 16)) * a / 255 << 16 | DWORD(Channel(background, 8)) * a / 255 << 8 |
           DWORD(Channel(background, 0)) * a / 255;
}

// Blends `ink` (an opaque colour) at `alpha` (0..255) over a premultiplied pixel.
void BlendInk(DWORD& pixel, DWORD ink, int alpha) {
    if (alpha <= 0) {
        return;
    }
    int keep = 255 - alpha;
    DWORD out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        int source = shift == 24 ? 255 : Channel(ink, shift);
        out |= DWORD(source * alpha / 255 + Channel(pixel, shift) * keep / 255) << shift;
    }
    pixel = out;
}

// Draws into one bar in its own axes: `along` runs with the bar, `across` over its width.
struct BarCanvas {
    ListSurface& s;
    const BarPart& part;
    DWORD ink;

    int Length() const { return part.vertical ? part.rect.bottom - part.rect.top : part.rect.right - part.rect.left; }
    int Breadth() const { return part.vertical ? part.rect.right - part.rect.left : part.rect.bottom - part.rect.top; }

    void Blend(int along, int across, int alpha) {
        int x = part.rect.left + (part.vertical ? across : along);
        int y = part.rect.top + (part.vertical ? along : across);
        if (x >= 0 && y >= 0 && x < s.width && y < s.height) {
            BlendInk(s.bits[y * s.width + x], ink, alpha);
        }
    }

    // A capsule from `start` to `end` along the bar, `width` wide around `centre`, anti-aliased.
    void Capsule(float start, float end, float centre, float width, int alpha) {
        float radius = width / 2;
        if (end - start < width) {
            end = start + width;
        }
        for (int a = int(start) - 1; a <= int(end) + 1; a++) {
            for (int c = int(centre - radius) - 1; c <= int(centre + radius) + 1; c++) {
                float pa = a + 0.5f, pc = c + 0.5f;
                float na = std::clamp(pa, start + radius, end - radius);
                float distance = std::hypot(pa - na, pc - centre) - radius;
                float coverage = std::clamp(0.5f - distance, 0.0f, 1.0f);
                Blend(a, c, int(alpha * coverage));
            }
        }
    }

    // A triangle pointing to the start (or the end) of the bar, 4x4 supersampled.
    void Arrow(float tipAlong, float centre, float height, bool towardsStart, int alpha) {
        float direction = towardsStart ? 1.0f : -1.0f;  // From the tip to the base.
        for (int a = int(tipAlong - height) - 1; a <= int(tipAlong + height) + 1; a++) {
            for (int c = int(centre - height) - 1; c <= int(centre + height) + 1; c++) {
                int inside = 0;
                for (int sa = 0; sa < 4; sa++) {
                    for (int sc = 0; sc < 4; sc++) {
                        float depth = (a + (sa + 0.5f) / 4 - tipAlong) * direction;
                        float side = std::fabs(c + (sc + 0.5f) / 4 - centre);
                        inside += depth >= 0 && depth <= height && side <= depth ? 1 : 0;
                    }
                }
                Blend(a, c, alpha * inside / 16);
            }
        }
    }
};

void DrawBarPart(ListSurface& s, const BarPart& part, DWORD ink, int inkAlpha, const ScrollBarView& view,
                 float scale) {
    BarCanvas canvas{s, part, ink};
    float t = view.expanded / 256.0f;
    float width = (kIndicatorWidth + (kThumbWidth - kIndicatorWidth) * t) * scale;
    float breadth = float(canvas.Breadth());
    float collapsedCentre = breadth - kIndicatorInset * scale - kIndicatorWidth * scale / 2;
    float centre = collapsedCentre + (breadth / 2 - collapsedCentre) * t;
    int alpha = inkAlpha * view.visible / 256;
    if (part.thumbEnd > part.thumbStart) {
        canvas.Capsule(float(part.thumbStart), float(part.thumbEnd), centre, width, alpha);
    }
    int arrowAlpha = alpha * view.expanded / 256;
    if (arrowAlpha > 0 && part.arrow > 0) {
        float height = kArrowHeight * scale;
        canvas.Arrow(part.arrow / 2.0f - height / 2, breadth / 2, height, true, arrowAlpha);
        canvas.Arrow(canvas.Length() - part.arrow / 2.0f + height / 2, breadth / 2, height, false, arrowAlpha);
    }
}

// Draws the bars from their last layout and shows them. Any thread, under g_mutex: no messages.
void DrawScrollBars(HWND hwnd, ScrollBarView& view) {
    DWORD background;
    RECT window;
    if (!view.laidOut || !BarBackground(hwnd, &background) || !GetWindowRect(hwnd, &window) ||
        !EnsureSurface(view.image, nullptr, window.right - window.left, window.bottom - window.top)) {
        return;  // Drawn once a page colour is known (see RedrawScrollBarsOf).
    }
    ListSurface& s = view.image;
    // A list view's non-client bars share a window-sized bitmap. Never
    // rewrite the millions of client pixels excluded by PresentScrollBarsNow.
    RECT client{};
    if (!IsScrollBarControl(hwnd)) {
        RECT bounds{0, 0, s.width, s.height};
        RECT area = ClientInWindow(hwnd);
        IntersectRect(&client, &bounds, &area);
    }
    DWORD tint = TintPixel(background);
    std::fill(s.bits, s.bits + client.top * s.width, tint);
    for (int y = client.top; y < client.bottom; ++y) {
        DWORD* row = s.bits + y * s.width;
        std::fill(row, row + client.left, tint);
        std::fill(row + client.right, row + s.width, tint);
    }
    std::fill(s.bits + client.bottom * s.width, s.bits + s.width * s.height, tint);
    int luminance = (Channel(background, 16) * 299 + Channel(background, 8) * 587 + Channel(background, 0) * 114) / 1000;
    bool dark = luminance < 128;
    // The XAML thumb colour: ControlStrongFillColorDefault.
    DWORD ink = dark ? 0xFFFFFF : 0x000000;
    int inkAlpha = dark ? 139 : 114;
    float scale = GetDpiForWindow(hwnd) / 96.0f;
    for (int i = 0; i < view.count; i++) {
        DrawBarPart(s, view.parts[i], ink, inkAlpha, view, scale > 0 ? scale : 1);
    }
    HWND main = GetAncestor(hwnd, GA_ROOT);
    if (g_pendingClears.find(main) == g_pendingClears.end() || g_sizing == main) {
        PresentScrollBarsNow(hwnd, s);
    }  // Otherwise shown with the clearing (FlushClears).
}

void EnsureAnimation(HWND hwnd);

// Lays out and draws the bars of `hwnd` again. On the window's own thread.
void UpdateScrollBars(HWND hwnd) {
    if (!IsOwnThread(hwnd) || !HasScrollBars(hwnd) || !RootIsSubclassedMain(hwnd)) {
        return;
    }
    // Followed while still hidden too: a page shows its bars with the page, and nothing else would
    // draw over the area under them.
    Track(hwnd);
    if (!IsWindowVisible(hwnd)) {
        return;
    }
    RECT window;
    GetWindowRect(hwnd, &window);
    BarPart parts[2];
    int count = ReadBars(hwnd, window, parts);
    // A ScrollBar control with nothing to scroll still covers its area, which only the mod draws.
    bool control = IsScrollBarControl(hwnd);
    if (!count && !control) {
        return;
    }
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        ScrollBarView& view = g_scrollBars[hwnd];
        bool horizontal = control && !(GetWindowLongPtrW(hwnd, GWL_STYLE) & SBS_VERT);
        SetPanePage(hwnd, view, horizontal ? GetParent(GetParent(hwnd)) : nullptr);
        std::copy(parts, parts + count, view.parts);
        view.count = count;
        view.laidOut = true;
        DrawScrollBars(hwnd, view);
    }
    EnsureAnimation(hwnd);
}

// The page under some bars has painted, possibly in a new colour (theme change). Under g_mutex.
void RedrawScrollBarsOf(HWND page) {
    for (auto& [hwnd, view] : g_scrollBars) {
        if ((hwnd == page || IsChild(page, hwnd)) && IsWindowVisible(hwnd)) {
            DrawScrollBars(hwnd, view);
        }
    }
}

// Starts the animation if the bars are not at rest, or restarts it if its timer stopped coming
// (it is not reset while running: pointer messages come faster than its frames). On the window's
// own thread.
void EnsureAnimation(HWND hwnd) {
    constexpr DWORD kStalled = 10 * kScrollBarFrame;
    bool start;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        auto it = g_scrollBars.find(hwnd);
        if (it == g_scrollBars.end()) {
            return;
        }
        ScrollBarView& view = it->second;
        DWORD now = GetTickCount();
        bool atRest = view.visible == 0 && int(view.activeUntil - now) <= 0;
        start = view.animating ? now - view.lastFrame > kStalled : !atRest;
        if (start) {
            view.animating = true;
            view.lastFrame = now;
        }
    }
    if (start && !SetTimer(hwnd, kScrollBarTimer, kScrollBarFrame, nullptr)) {
        Wh_Log(L"Scroll bar timer failed: %u", GetLastError());
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        if (auto it = g_scrollBars.find(hwnd); it != g_scrollBars.end()) {
            it->second.animating = false;
        }
    }
}

// Shows the bars of `hwnd` for a while: the list was scrolled or the pointer moved over it.
void ActivateScrollBars(HWND hwnd) {
    if (!IsOwnThread(hwnd)) {
        return;  // Its timer can only be set on its thread.
    }
    bool known;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        auto it = g_scrollBars.find(hwnd);
        known = it != g_scrollBars.end();
        if (known) {
            it->second.activeUntil = GetTickCount() + kScrollBarIdle;
        }
    }
    if (!known) {
        UpdateScrollBars(hwnd);  // Found now; activated on the next message.
        return;
    }
    EnsureAnimation(hwnd);
}

// A DirectUI page gets the pointer, its ScrollBar controls do not.
void ActivateChildScrollBars(HWND page) {
    EnumChildWindows(page, [](HWND child, LPARAM) -> BOOL {
        if (IsScrollBarControl(child) && IsWindowVisible(child)) {
            ActivateScrollBars(child);
        }
        return TRUE;
    }, 0);
}

bool PointerOverBars(HWND hwnd, const ScrollBarView& view) {
    if (IsScrollBarControl(hwnd) && GetCapture() == hwnd) {
        return true;  // Dragging the thumb.
    }
    POINT pointer;
    RECT window;
    if (!GetCursorPos(&pointer) || !GetWindowRect(hwnd, &window)) {
        return false;
    }
    for (int i = 0; i < view.count; i++) {
        RECT rc = view.parts[i].rect;
        OffsetRect(&rc, window.left, window.top);
        if (PtInRect(&rc, pointer)) {
            return true;
        }
    }
    return false;
}

int StepTowards(int value, int target) {
    return value < target ? std::min(value + kScrollBarStep, target) : std::max(value - kScrollBarStep, target);
}

// kScrollBarTimer: expands under the pointer, collapses and fades out when idle.
void AnimateScrollBars(HWND hwnd) {
    bool done;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        auto it = g_scrollBars.find(hwnd);
        if (it == g_scrollBars.end()) {
            KillTimer(hwnd, kScrollBarTimer);
            return;
        }
        ScrollBarView& view = it->second;
        DWORD now = GetTickCount();
        view.lastFrame = now;
        if (PointerOverBars(hwnd, view)) {
            view.hoverUntil = now + kScrollBarCollapseDelay;
            view.activeUntil = now + kScrollBarIdle;
        }
        int expanded = int(view.hoverUntil - now) > 0 ? 256 : 0;
        int visible = int(view.activeUntil - now) > 0 ? 256 : 0;
        view.expanded = StepTowards(view.expanded, expanded);
        view.visible = StepTowards(view.visible, visible);
        done = view.visible == 0 && visible == 0;
        if (done) {
            view.expanded = 0;
            view.animating = false;
            KillTimer(hwnd, kScrollBarTimer);
        }
    }
    UpdateScrollBars(hwnd);
}

// A page is shown by showing its host: the bars inside get no message of their own.
void UpdateScrollBarsUnder(HWND host) {
    EnumChildWindows(host, [](HWND child, LPARAM) -> BOOL {
        if (HasScrollBars(child)) {
            UpdateScrollBars(child);
        }
        return TRUE;
    }, 0);
}

// After the window handled `msg`: its bars may have moved, changed or been used.
void OnScrollBarMessage(HWND hwnd, UINT msg) {
    if (msg == WM_WINDOWPOSCHANGED && IsHostWindow(hwnd)) {
        UpdateScrollBarsUnder(hwnd);
        return;
    }
    switch (msg) {
        case WM_MOUSEMOVE:
        case WM_NCMOUSEMOVE:
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
            if (HasScrollBars(hwnd)) {
                ActivateScrollBars(hwnd);
            } else if (HasClass(hwnd, L"DirectUIHWND")) {
                ActivateChildScrollBars(hwnd);
            }
            break;
        case WM_WINDOWPOSCHANGED:
        case WM_NCPAINT:
        case WM_ENABLE:
        case WM_THEMECHANGED:
        case WM_STYLECHANGED:
        case SBM_SETSCROLLINFO:
        case SBM_SETPOS:
        case SBM_SETRANGE:
        case SBM_SETRANGEREDRAW:
            if (HasScrollBars(hwnd)) {
                UpdateScrollBars(hwnd);
            }
            break;
    }
}

// The lists update their scroll bars through SetScrollInfo, which is also how the bars are found.
// Only a position change shows them: the Processes list sets its range on every refresh.
using SetScrollInfo_t = decltype(&SetScrollInfo);
SetScrollInfo_t SetScrollInfo_Original;

int WINAPI SetScrollInfo_Hook(HWND hwnd, int bar, LPCSCROLLINFO info, BOOL redraw) {
    bool watched = !g_unloading && hwnd && IsOwnThread(hwnd) && IsListWindow(hwnd);
    int before = watched ? GetScrollPos(hwnd, bar) : 0;
    int result = SetScrollInfo_Original(hwnd, bar, info, redraw);
    if (watched) {
        if (info && (info->fMask & SIF_POS) && GetScrollPos(hwnd, bar) != before) {
            ActivateScrollBars(hwnd);
        }
        UpdateScrollBars(hwnd);
    }
    return result;
}

// ---- Text --------------------------------------------------------------------------------------
// GDI text cannot carry alpha, and recovering it from pixels over a backdrop is never exact. So
// text is not drawn by GDI at all: ExtTextOutW calls made while a list paints (DirectUI and list
// views draw through Uniscribe into their own buffers) are rendered with DirectWrite greyscale
// anti-aliasing through Direct2D, as XAML does (gamma-correct blending), using the same glyphs,
// font and GDI positions. The glyph runs follow the buffers through BitBlt and are drawn onto the
// surface after its alpha is rebuilt.

struct FaceRelease {
    void operator()(IDWriteFontFace* face) const { face->Release(); }
};

struct TextOp {
    std::shared_ptr<IDWriteFontFace> face;
    FLOAT emSize;
    std::vector<UINT16> glyphs;
    std::vector<FLOAT> advances;
    POINT origin;  // Baseline start, device coordinates of the DC the run belongs to.
    RECT bounds;   // Approximate ink box, to match runs with copied rects.
    RECT clip;
    COLORREF color;
};

using TextOps = std::vector<std::unique_ptr<TextOp>>;
thread_local std::unordered_map<HDC, TextOps> t_text;


// One row across the middle: catches a fill drawn by a call the hooks do not see. Reading more of a
// fresh DIB faults its untouched pages in, which cost more than the scan it replaces.
bool SampledEmpty(const ListSurface& s) {
    if (!s.bits || s.width <= 0 || s.height <= 0) return true;
    const DWORD* row = s.bits + size_t(s.height / 2) * s.width;
    for (int i = 0; i < 32; ++i) {
        if (row[size_t(s.width - 1) * i / 31]) return false;
    }
    return true;
}

void NoteBlit(HDC dst) {
    if (dst == t_watchedDc) t_watchedDrawn = true;
}

// thread_local destructors do not run for a thread that outlives the mod: frees the buckets now.
void FreeThreadText() {
    std::unordered_map<HDC, TextOps>().swap(t_text);
}

// Paints run on the thread that owns the list windows.
thread_local int t_paintDepth = 0;
thread_local HWND t_paintWindow;  // The outermost window being painted.

// The fallback decision changes only at the end of an outer paint, under g_mutex.
thread_local bool t_gdiText;

// Runs left at the end of a paint were never copied to the surface. Only runs inside the painted
// rect count: list views draw whole rows into their buffer and copy just the updated cells, and runs
// clipped away entirely (measuring DCs, DirectUI cells narrowed by a resize) never showed anyway.
bool LostText(const RECT& painted) {
    for (auto& [dc, ops] : t_text) {
        for (auto& op : ops) {
            RECT ink;
            if (IntersectRect(&ink, &op->clip, &op->bounds) && IntersectRect(&ink, &ink, &painted)) {
                return true;
            }
        }
    }
    return false;
}

// Switches a window to GDI text only when it keeps losing text: GDI text is a fallback for copies
// the hooks do not follow, not for one discarded buffer. The caller (EndRedirect) holds g_mutex;
// InvalidateRect of a window on this thread sends no message, so that is safe.
void CountLostText(HWND hwnd, bool lost) {
    constexpr int kLostPaintsForGdi = 3;
    if (!lost) {
        g_lostPaints.erase(hwnd);
        return;
    }
    if (++g_lostPaints[hwnd] < kLostPaintsForGdi || !g_gdiTextWindows.insert(hwnd).second) return;
    g_lostPaints.erase(hwnd);
    WCHAR name[64] = L"";
    GetClassNameW(hwnd, name, ARRAYSIZE(name));
    Wh_Log(L"Text of %s did not reach its image; drawn by GDI", name);
    InvalidateRect(hwnd, nullptr, TRUE);
}
// Set while Direct2D draws onto a surface: its own BitBlt calls must not move the runs.
thread_local bool t_compositing = false;

IDWriteFactory2* g_dwrite;
IDWriteGdiInterop* g_gdiInterop;
ID2D1Factory* g_d2d;

bool InitDirectWrite() {
    // Not linked, as this mod is loaded into every process
    HMODULE dwrite = LoadLibraryExW(L"dwrite.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto createFactory = dwrite ? (decltype(&DWriteCreateFactory))GetProcAddress(dwrite, "DWriteCreateFactory") : nullptr;
    if (!createFactory) {
        return false;
    }
    HRESULT hr = createFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory2),
                                     reinterpret_cast<IUnknown**>(&g_dwrite));
    if (FAILED(hr) || FAILED(hr = g_dwrite->GetGdiInterop(&g_gdiInterop))) {
        Wh_Log(L"DirectWrite unavailable: %08X", hr);
        return false;
    }
    if (FAILED(hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory), nullptr,
                                      (void**)&g_d2d))) {
        Wh_Log(L"Direct2D unavailable: %08X", hr);
        return false;
    }
    return true;
}

// Only unscaled mappings are handled (DirectUI offsets elements with translating world
// transforms, which LPtoDP applies); anything else keeps GDI text.
bool HasPlainMapping(HDC dc) {
    if (GetMapMode(dc) != MM_TEXT) {
        return false;
    }
    if (GetGraphicsMode(dc) != GM_ADVANCED) {
        return true;
    }
    XFORM x;
    return GetWorldTransform(dc, &x) && x.eM11 == 1 && x.eM12 == 0 && x.eM21 == 0 && x.eM22 == 1;
}

struct GlyphLine {
    std::vector<UINT16> glyphs;
    std::vector<FLOAT> advances;
    int width = 0;
};

bool BuildGlyphLine(HDC dc, UINT options, LPCWSTR text, UINT count, const INT* dx, GlyphLine& line) {
    line.glyphs.resize(count);
    if (options & ETO_GLYPH_INDEX) {
        std::copy_n(text, count, line.glyphs.begin());
    } else {
        if (GetGlyphIndicesW(dc, text, count, line.glyphs.data(), GGI_MARK_NONEXISTING_GLYPHS) == GDI_ERROR ||
            std::find(line.glyphs.begin(), line.glyphs.end(), 0xFFFF) != line.glyphs.end()) {
            return false;  // A missing glyph needs GDI font fallback.
        }
    }
    // Most cells already supply advances. Only GDI measurement needs scratch storage.
    INT local[64];
    std::vector<INT> longer;
    bool paired = dx && (options & ETO_PDY);
    if (!dx) {
        INT* widths = local;
        if (count > ARRAYSIZE(local)) {
            longer.resize(count);
            widths = longer.data();
        }
        if (!GetCharWidthI(dc, 0, count, line.glyphs.data(), widths)) return false;
        dx = widths;
    }
    line.advances.reserve(count);
    for (UINT i = 0; i < count; ++i, dx += paired ? 2 : 1) {
        if (paired && dx[1] != 0) return false;  // Vertical offsets.
        line.advances.push_back(FLOAT(*dx));
        line.width += *dx;
    }
    return true;
}

// GDI only exposes the named instances of a variable font; the weight axis is set directly.
// Takes ownership of `face`, returns the face to use.
IDWriteFontFace* WithWeight(IDWriteFontFace* face, FLOAT weight) {
    IDWriteFontFace5* face5;
    if (FAILED(face->QueryInterface(__uuidof(IDWriteFontFace5), (void**)&face5))) {
        return face;
    }
    IDWriteFontResource* resource;
    IDWriteFontFace5* weighted = nullptr;
    UINT32 count = face5->GetFontAxisValueCount();
    std::vector<DWRITE_FONT_AXIS_VALUE> axes(count);
    if (count && SUCCEEDED(face5->GetFontAxisValues(axes.data(), count)) &&
        SUCCEEDED(face5->GetFontResource(&resource))) {
        for (auto& axis : axes) {
            if (axis.axisTag == DWRITE_FONT_AXIS_TAG_WEIGHT) {
                axis.value = weight;
            }
        }
        HRESULT hr = resource->CreateFontFace(face5->GetSimulations(), axes.data(), count, &weighted);
        if (FAILED(hr)) {
            Wh_Log(L"Weighted font face failed: %08X", hr);
        }
        resource->Release();
    }
    face5->Release();
    if (!weighted) {
        return face;
    }
    face->Release();
    return weighted;
}

// Keyed by the logical font, not the HFONT: handles are deleted and reused, logical fonts are few.
// Guarded by g_mutex; released in Wh_ModUninit.
using FontFaces = std::unordered_map<std::wstring, std::shared_ptr<IDWriteFontFace>>;
[[clang::no_destroy]] std::optional<FontFaces> g_faces{std::in_place};

const std::shared_ptr<IDWriteFontFace>* LookUpFontFace(HDC dc, const LOGFONTW& logFont);

// The last font looked up on this thread: a paint draws most runs in one or two fonts. Plain data,
// so nothing is released when a thread outlives the mod: an element of g_faces, whose nodes stay
// in place until the map is cleared on unload.
thread_local LOGFONTW t_lastFont;
thread_local const std::shared_ptr<IDWriteFontFace>* t_lastFace;

std::shared_ptr<IDWriteFontFace> FontFaceOf(HDC dc) {
    LOGFONTW logFont{};
    if (!GetObjectW(GetCurrentObject(dc, OBJ_FONT), sizeof(logFont), &logFont)) {
        return nullptr;  // Drawn by GDI instead.
    }
    // Bytes after the name's terminator are not part of the font.
    size_t nameLength = wcsnlen(logFont.lfFaceName, LF_FACESIZE);
    std::fill(logFont.lfFaceName + nameLength, logFont.lfFaceName + LF_FACESIZE, L'\0');
    if (t_lastFace && memcmp(&logFont, &t_lastFont, sizeof(logFont)) == 0) {
        return *t_lastFace;
    }
    const std::shared_ptr<IDWriteFontFace>* face = LookUpFontFace(dc, logFont);
    if (!face) {
        return nullptr;
    }
    t_lastFont = logFont;
    t_lastFace = face;
    return *face;
}

const std::shared_ptr<IDWriteFontFace>* LookUpFontFace(HDC dc, const LOGFONTW& logFont) {
    std::wstring key(reinterpret_cast<const wchar_t*>(&logFont), sizeof(logFont) / sizeof(wchar_t));
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (!g_faces) return nullptr;
    auto it = g_faces->find(key);
    if (it != g_faces->end()) {
        return &it->second;
    }
    IDWriteFontFace* face = nullptr;
    if (FAILED(g_gdiInterop->CreateFontFaceFromHdc(dc, &face))) {
        return nullptr;
    }
    if (_wcsicmp(logFont.lfFaceName, kRowFace) == 0) {
        face = WithWeight(face, kRowWeight);
    }
    auto inserted = g_faces->emplace(std::move(key), std::shared_ptr<IDWriteFontFace>(face, FaceRelease()));
    return &inserted.first->second;
}

// Captures one ExtTextOutW call as a glyph run. `box` receives the text cell, for opaque backgrounds.
std::unique_ptr<TextOp> RenderText(HDC dc, int x, int y, UINT options, const RECT* rect, LPCWSTR text,
                                   UINT count, const INT* dx, RECT* box) {
    UINT align = GetTextAlign(dc);
    if ((options & ETO_RTLREADING) || !HasPlainMapping(dc)) {
        return nullptr;
    }
    GlyphLine line;
    std::shared_ptr<IDWriteFontFace> face = FontFaceOf(dc);
    TEXTMETRICW tm;
    if (!face || !GetTextMetricsW(dc, &tm) || !BuildGlyphLine(dc, options, text, count, dx, line)) {
        return nullptr;
    }
    // Uniscribe draws runs from the current position, which the call then advances.
    POINT current{x, y};
    if ((align & TA_UPDATECP) && GetCurrentPositionEx(dc, &current)) {
        x = current.x;
        y = current.y;
    }
    if ((align & TA_CENTER) == TA_CENTER) {
        x -= line.width / 2;
    } else if (align & TA_RIGHT) {
        x -= line.width;
    }
    if ((align & TA_UPDATECP) && (align & TA_CENTER) != TA_CENTER) {
        MoveToEx(dc, (align & TA_RIGHT) ? x : x + line.width, current.y, nullptr);
    }
    int baseline = (align & TA_BASELINE) == TA_BASELINE ? y : (align & TA_BOTTOM) ? y - tm.tmDescent : y + tm.tmAscent;
    *box = {x, baseline - tm.tmAscent, x + line.width, baseline + tm.tmDescent};
    POINT origin{x, baseline};
    LPtoDP(dc, &origin, 1);

    auto op = std::make_unique<TextOp>();
    op->face = std::move(face);
    op->emSize = FLOAT(tm.tmHeight - tm.tmInternalLeading);
    op->glyphs = std::move(line.glyphs);
    op->advances = std::move(line.advances);
    op->origin = origin;
    op->bounds = {origin.x - tm.tmHeight, origin.y - tm.tmAscent - tm.tmHeight / 2,
                  origin.x + line.width + tm.tmHeight, origin.y + tm.tmDescent + tm.tmHeight / 2};
    RECT clip;
    GetClipBox(dc, &clip);
    if ((options & ETO_CLIPPED) && rect) {
        IntersectRect(&clip, &clip, rect);
    }
    LPtoDP(dc, (POINT*)&clip, 2);
    op->clip = clip;
    op->color = GetTextColor(dc);
    return op;
}

// uxtheme draws composited text (DTT_COMPOSITED, used e.g. by win32-ui-modernizer in dark mode) as
// a black mask in a scratch bitmap and turns it into coloured alpha itself. Taking the text out of
// that mask leaves nothing to show, so such calls are left to GDI.
// Its address range is compared with the stack: no loader lock per frame.
// uxtheme's image range, looked up until it is loaded. Atomics: any painting thread may set it.
std::atomic<const char*> g_uxThemeBegin;
std::atomic<const char*> g_uxThemeEnd;

bool CalledFromUxTheme() {
    const char* begin = g_uxThemeBegin.load(std::memory_order_acquire);
    const char* end = g_uxThemeEnd.load(std::memory_order_relaxed);
    if (!begin) {
        auto* base = reinterpret_cast<const char*>(GetModuleHandleW(L"uxtheme.dll"));
        if (!base) {
            return false;
        }
        auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
        begin = base;
        end = base + nt->OptionalHeader.SizeOfImage;
        g_uxThemeEnd.store(end, std::memory_order_relaxed);
        g_uxThemeBegin.store(begin, std::memory_order_release);
    }
    void* frames[24];
    USHORT count = RtlCaptureStackBackTrace(1, ARRAYSIZE(frames), frames, nullptr);
    for (USHORT i = 0; i < count; i++) {
        auto* frame = static_cast<const char*>(frames[i]);
        if (frame >= begin && frame < end) {
            return true;
        }
    }
    return false;
}

using ExtTextOutW_t = BOOL(WINAPI*)(HDC, int, int, UINT, const RECT*, LPCWSTR, UINT, const INT*);
ExtTextOutW_t ExtTextOutW_Original;

// Greyscale copies of the fonts GDI still draws list text with, keyed by the logical font. Guarded
// by g_mutex; deleted in Wh_ModUninit, after the hooks are gone.
std::unordered_map<std::wstring, HFONT> g_greyFonts;

// Text GDI still draws in a list (runs DirectWrite cannot take, or a window whose runs got lost)
// must not use ClearType: its per-channel coverage survives the alpha rebuild as red and blue
// fringes over the backdrop. The same font with greyscale antialiasing is selected for the call.
BOOL GreyscaleTextOut(HDC dc, int x, int y, UINT options, const RECT* rect, LPCWSTR text, UINT count,
                      const INT* dx) {
    HGDIOBJ font = GetCurrentObject(dc, OBJ_FONT);
    LOGFONTW logFont{};
    HFONT grey = nullptr;
    if (font && GetObjectW(font, sizeof(logFont), &logFont) && logFont.lfQuality != ANTIALIASED_QUALITY &&
        logFont.lfQuality != NONANTIALIASED_QUALITY) {
        std::fill(logFont.lfFaceName + wcsnlen(logFont.lfFaceName, LF_FACESIZE), logFont.lfFaceName + LF_FACESIZE,
                  L'\0');
        logFont.lfQuality = ANTIALIASED_QUALITY;
        std::wstring key(reinterpret_cast<const wchar_t*>(&logFont), sizeof(logFont) / sizeof(wchar_t));
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        auto [it, inserted] = g_greyFonts.try_emplace(std::move(key), nullptr);
        if (inserted && !(it->second = CreateFontIndirectW(&logFont))) {
            Wh_Log(L"Greyscale font failed: %u", GetLastError());
        }
        grey = it->second;
    }
    if (!grey) {
        return ExtTextOutW_Original(dc, x, y, options, rect, text, count, dx);
    }
    HGDIOBJ old = SelectObject(dc, grey);
    BOOL ok = ExtTextOutW_Original(dc, x, y, options, rect, text, count, dx);
    SelectObject(dc, old);
    return ok;
}

void DeleteGreyFonts() {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    for (auto& [key, font] : g_greyFonts) {
        if (font) {
            DeleteObject(font);
        }
    }
    g_greyFonts.clear();
}

BOOL WINAPI ExtTextOutW_Hook(HDC dc, int x, int y, UINT options, const RECT* rect, LPCWSTR text, UINT count,
                             const INT* dx) {
    if (t_paintDepth == 0 || !text || count == 0 || !g_dwrite || CalledFromUxTheme()) {
        return ExtTextOutW_Original(dc, x, y, options, rect, text, count, dx);
    }
    if (t_gdiText) {
        return GreyscaleTextOut(dc, x, y, options, rect, text, count, dx);
    }
    RECT box;
    auto op = RenderText(dc, x, y, options, rect, text, count, dx, &box);
    if (!op) {
        return GreyscaleTextOut(dc, x, y, options, rect, text, count, dx);
    }
    if ((options & ETO_OPAQUE) && rect) {
        ExtTextOutW_Original(dc, 0, 0, ETO_OPAQUE, rect, nullptr, 0, nullptr);
    } else if (GetBkMode(dc) == OPAQUE) {
        ExtTextOutW_Original(dc, 0, 0, ETO_OPAQUE, &box, nullptr, 0, nullptr);
    }
    t_text[dc].push_back(std::move(op));
    return TRUE;
}

RECT DeviceRect(HDC dc, int x, int y, int cx, int cy) {
    RECT rc{x, y, x + cx, y + cy};
    LPtoDP(dc, (POINT*)&rc, 2);
    return rc;
}

// Moves the masks inside the copied source rect to the destination DC.
void TransferText(HDC src, int sx, int sy, HDC dst, int x, int y, int cx, int cy) {
    if (!t_paintDepth || t_compositing || !src || src == dst || t_text.empty()) return;
    // A one-pixel line is a read-back (the list samples each cell it just drew), not a copy of the
    // text to where it will be shown: the runs stay in the source.
    if (cx <= 1 || cy <= 1) {
        return;
    }
    auto it = t_text.find(src);
    if (it == t_text.end() || it->second.empty()) {
        return;
    }
    RECT from = DeviceRect(src, sx, sy, cx, cy);
    RECT to = DeviceRect(dst, x, y, cx, cy);
    int ox = to.left - from.left, oy = to.top - from.top;
    TextOps& ops = it->second;
    TextOps& out = t_text[dst];
    // Compact once, preserving draw order in both DCs without copying glyph arrays.
    size_t kept = 0;
    for (auto& op : ops) {
        RECT overlap;
        if (!IntersectRect(&overlap, &op->bounds, &from)) {
            if (&ops[kept] != &op) ops[kept] = std::move(op);
            ++kept;
            continue;
        }
        op->origin.x += ox;
        op->origin.y += oy;
        OffsetRect(&op->bounds, ox, oy);
        OffsetRect(&op->clip, ox, oy);
        IntersectRect(&op->clip, &op->clip, &to);
        out.push_back(std::move(op));
    }
    ops.resize(kept);
}

BOOL WINAPI BitBlt_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, DWORD rop) {
    BOOL ok = BitBlt_Original(dst, x, y, cx, cy, src, sx, sy, rop);
    if (ok) NoteBlit(dst);
    if (ok) TransferText(src, sx, sy, dst, x, y, cx, cy);
    return ok;
}

// DirectUI also composes its buffers with alpha blending (dark theme) or stretching; the runs follow
// those copies too. Stretched copies are 1:1 in practice; only the destination offset is applied.
using StretchBlt_t = decltype(&StretchBlt);
StretchBlt_t StretchBlt_Original;
using GdiAlphaBlend_t = decltype(&GdiAlphaBlend);
GdiAlphaBlend_t GdiAlphaBlend_Original;
using GdiTransparentBlt_t = decltype(&GdiTransparentBlt);
GdiTransparentBlt_t GdiTransparentBlt_Original;

void TransferScaled(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx, int scy) {
    if (cx == scx && cy == scy) TransferText(src, sx, sy, dst, x, y, cx, cy);
}

BOOL WINAPI StretchBlt_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx, int scy,
                            DWORD rop) {
    BOOL ok = StretchBlt_Original(dst, x, y, cx, cy, src, sx, sy, scx, scy, rop);
    if (ok) NoteBlit(dst);
    if (ok) {
        TransferScaled(dst, x, y, cx, cy, src, sx, sy, scx, scy);
    }
    return ok;
}

BOOL WINAPI GdiAlphaBlend_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx, int scy,
                               BLENDFUNCTION blend) {
    BOOL ok = GdiAlphaBlend_Original(dst, x, y, cx, cy, src, sx, sy, scx, scy, blend);
    if (ok) NoteBlit(dst);
    if (ok) {
        TransferScaled(dst, x, y, cx, cy, src, sx, sy, scx, scy);
    }
    return ok;
}

BOOL WINAPI GdiTransparentBlt_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx,
                                   int scy, UINT key) {
    BOOL ok = GdiTransparentBlt_Original(dst, x, y, cx, cy, src, sx, sy, scx, scy, key);
    if (ok) NoteBlit(dst);
    if (ok) {
        TransferScaled(dst, x, y, cx, cy, src, sx, sy, scx, scy);
    }
    return ok;
}

// Shared by every surface; used under g_mutex (CompositeText runs inside EndRedirect's lock).
ID2D1DCRenderTarget* g_target;
ID2D1SolidColorBrush* g_brush;

void ReleaseTextTarget() {
    if (g_brush) {
        g_brush->Release();
        g_brush = nullptr;
    }
    if (g_target) {
        g_target->Release();
        g_target = nullptr;
    }
}

void ReleaseText() {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    ReleaseTextTarget();
    g_faces.reset();  // Release faces before DLL unload.
    if (g_gdiInterop) g_gdiInterop->Release();
    if (g_dwrite) g_dwrite->Release();
    if (g_d2d) g_d2d->Release();
    g_gdiInterop = nullptr;
    g_dwrite = nullptr;
    g_d2d = nullptr;
}

// Draws the runs that reached a surface with Direct2D, bound to the surface's premultiplied DIB.
// The shared Direct2D target, created on first use. Under g_mutex.
ID2D1DCRenderTarget* TextTarget() {
    if (!g_target) {
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        HRESULT hr = g_d2d->CreateDCRenderTarget(&props, &g_target);
        if (SUCCEEDED(hr)) {
            hr = g_target->CreateSolidColorBrush(D2D1::ColorF(0), &g_brush);
        }
        if (FAILED(hr)) {
            Wh_Log(L"Direct2D target failed: %08X", hr);
            ReleaseTextTarget();
            return nullptr;
        }
        // Exactly what XAML does in this process (observed on its DrawGlyphRun calls): default
        // antialiasing, which is greyscale on a target with alpha, and Direct2D's default rendering
        // parameters.
        g_target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_DEFAULT);
    }
    return g_target;
}

// Draws the runs [first, last) into `rc` of the surface. False if the target had to be dropped.
bool DrawTextBatch(ListSurface& s, const RECT& rc, TextOps::iterator first, TextOps::iterator last) {
    ID2D1DCRenderTarget* target = TextTarget();
    if (!target || FAILED(target->BindDC(s.dc, &rc))) {
        return target != nullptr;
    }
    target->BeginDraw();
    std::optional<COLORREF> lastColor;
    for (auto it = first; it != last; ++it) {
        const TextOp& op = **it;
        RECT clip;
        if (!IntersectRect(&clip, &op.clip, &rc)) {
            continue;
        }
        OffsetRect(&clip, -rc.left, -rc.top);
        target->PushAxisAlignedClip(D2D1::RectF(FLOAT(clip.left), FLOAT(clip.top), FLOAT(clip.right),
                                                FLOAT(clip.bottom)),
                                    D2D1_ANTIALIAS_MODE_ALIASED);
        if (lastColor != op.color) {
            g_brush->SetColor(D2D1::ColorF(GetRValue(op.color) / 255.0f, GetGValue(op.color) / 255.0f,
                                           GetBValue(op.color) / 255.0f));
            lastColor = op.color;
        }
        DWRITE_GLYPH_RUN run{op.face.get(), op.emSize, UINT32(op.glyphs.size()), op.glyphs.data(),
                             op.advances.data(), nullptr, FALSE, 0};
        target->DrawGlyphRun(D2D1::Point2F(FLOAT(op.origin.x - rc.left), FLOAT(op.origin.y - rc.top)), &run,
                             g_brush, DWRITE_MEASURING_MODE_NATURAL);
        target->PopAxisAlignedClip();
    }
    HRESULT hr = target->EndDraw();
    if (FAILED(hr)) {
        Wh_Log(L"Direct2D draw failed: %08X", hr);
        if (hr == D2DERR_RECREATE_TARGET) {
            ReleaseTextTarget();
            return false;
        }
    }
    return true;
}

LONGLONG Area(const RECT& r) {
    return LONGLONG(r.right - r.left) * (r.bottom - r.top);
}

// Direct2D copies the whole bound rect in and out of the DIB, so the runs are drawn in batches of
// neighbours, each bound to its own ink: bound to all of a maximized 4K page, a repaint with the
// sidebar labels and one header run took ~12 ms. Batches keep the draw order.
void CompositeText(ListSurface& s, const RECT& painted, TextOps& ops) {
    GdiFlush();
    t_compositing = true;
    RECT batch{};
    LONGLONG inked = 0;
    auto first = ops.begin();
    for (auto it = ops.begin(); it != ops.end(); ++it) {
        RECT ink;
        if (!IntersectRect(&ink, &(*it)->clip, &(*it)->bounds) || !IntersectRect(&ink, &ink, &painted)) {
            continue;
        }
        RECT grown;
        UnionRect(&grown, &batch, &ink);
        // Joined while the union stays mostly ink: rows of a list, not a sidebar and a far header.
        constexpr LONGLONG kSlack = 64 * 64;
        if (!IsRectEmpty(&batch) && Area(grown) > 2 * (inked + Area(ink)) + kSlack) {
            // A failed batch (target lost) does not stop the rest: TextTarget recreates the target.
            DrawTextBatch(s, batch, first, it);
            first = it;
            grown = ink;
            inked = 0;
        }
        batch = grown;
        inked += Area(ink);
    }
    if (!IsRectEmpty(&batch)) {
        DrawTextBatch(s, batch, first, ops.end());
    }
    t_compositing = false;
}

// Starts drawing a list window into its surface instead of its real DC. Nested starts (a chart
// calls GetDC inside its own BeginPaint) share the redirection.
HDC BeginRedirect(HWND hwnd, HDC realDc) {
    Track(hwnd);
    if (HWND host = GetParent(hwnd); host && IsHostWindow(host)) {
        Track(host);
    }
    RECT client;
    GetClientRect(hwnd, &client);
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    auto [it, inserted] = g_surfaces.try_emplace(hwnd);
    ListSurface& s = it->second;
    if (s.depth > 0) {
        s.depth++;
        s.wholeDirty = true;
        return s.dc;
    }
    if (client.right <= 0 || client.bottom <= 0 || !EnsureSurface(s, realDc, client.right, client.bottom)) {
        if (inserted) {
            g_surfaces.erase(it);  // Nothing allocated; no entry for a window that may never be tracked.
        }
        return nullptr;
    }
    s.windowDc = realDc;
    s.depth = 1;
    if (t_paintDepth++ == 0) {
        t_text.clear();
        t_paintWindow = hwnd;
        t_gdiText = g_gdiTextWindows.contains(hwnd);
    }
    s.wholeDirty = false;
    return s.dc;
}

// A chart's own most common colour is its fill once usage passes half (memory, GPU memory), which
// would turn the empty part opaque. Its background is the one of the DirectUI page it sits on.
// Called under g_mutex.
bool PageBackground(HWND chart, DWORD* background, bool fromChart) {
    for (HWND parent = GetParent(chart); parent; parent = GetParent(parent)) {
        auto it = g_surfaces.find(parent);
        if (it != g_surfaces.end() && it->second.hasBackground && !it->second.inheritsBackground) {
            it->second.hostsCharts |= fromChart;  // Scroll bars ask too, on every page.
            *background = it->second.background;
            return true;
        }
    }
    // A page not painted yet: the last page colour, never the chart's own fill.
    *background = g_pageColor;
    return *background != kNoColor;
}

// Ends a redirection: rebuilds alpha of the drawn rect and presents it. Returns the real DC to
// release, or nullptr if the window was not redirected or the redirection is still nested.
HDC EndRedirect(HWND hwnd, HDC dc, RECT rc, bool* redirected) {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    auto it = g_surfaces.find(hwnd);
    *redirected = it != g_surfaces.end() && it->second.depth > 0 && dc == it->second.dc;
    if (!*redirected) {
        return nullptr;
    }
    ListSurface& s = it->second;
    if (--s.depth > 0) {
        return nullptr;
    }
    GdiFlush();
    RECT bounds{0, 0, s.width, s.height};
    if (s.wholeDirty) {
        rc = bounds;
    }
    IntersectRect(&rc, &rc, &bounds);
    if (HasClass(hwnd, L"CvChartWindow")) {
        // During resize chartv can acquire and release the new DC before
        // copying any pixels. Leave that empty DIB transparent; rebuilding
        // its alpha would turn every zero into opaque black. For a GetDC the
        // copies are watched: scanning the empty DIB on every resize step was
        // most of the time spent dragging the Performance splitter.
        bool watched = t_watchedDc == s.dc;
        bool empty = s.fresh && (watched ? !t_watchedDrawn && SampledEmpty(s)
                                         : std::all_of(s.bits, s.bits + s.width * s.height,
                                                       [](DWORD pixel) { return pixel == 0; }));
        if (watched) t_watchedDc = nullptr;
        if (empty) {
            SetRectEmpty(&rc);
        }
        DWORD background;
        s.inheritsBackground = PageBackground(hwnd, &background, true);
        if (s.inheritsBackground) {
            s.background = background;
            s.hasBackground = true;
        }
    }
    if (!IsRectEmpty(&rc)) {
        s.fresh = false;
        bool hadBackground = s.hasBackground;
        DWORD oldBackground = s.background;
        int oldTint = s.tint;
        RebuildAlpha(hwnd, s, rc);
        if (auto text = t_text.find(s.dc); text != t_text.end()) {
            CompositeText(s, rc, text->second);
        }
        Present(hwnd, s, rc);
        if (!hadBackground || s.background != oldBackground || s.tint != oldTint) {
            RedrawScrollBarsOf(hwnd);  // Drawn on this background and tint.
        }
        if (!s.inheritsBackground && HasClass(hwnd, L"DirectUIHWND") && IsWindowVisible(hwnd) &&
            g_pageColor.exchange(s.background) != s.background) {
            // The rest of the window is tinted in this colour (FillClear): cleared again.
            InvalidateRect(GetAncestor(hwnd, GA_ROOT), nullptr, FALSE);
        }
    }
    t_text.erase(s.dc);
    if (--t_paintDepth == 0) {
        CountLostText(t_paintWindow, LostText(rc));
        t_paintWindow = nullptr;
        t_text.clear();
    }
    HDC real = s.windowDc;
    s.windowDc = nullptr;
    return real;
}

using BeginPaint_t = decltype(&BeginPaint);
BeginPaint_t BeginPaint_Original;

HDC WINAPI BeginPaint_Hook(HWND hwnd, LPPAINTSTRUCT ps) {
    HDC dc = BeginPaint_Original(hwnd, ps);
    // ScrollBar controls stay in the host: the mod draws its own scroll bars (see UpdateScrollBars).
    if (!dc || g_unloading || !IsListWindow(hwnd) || IsScrollBarControl(hwnd) || !RootIsSubclassedMain(hwnd)) {
        return dc;
    }
    HDC surface = BeginRedirect(hwnd, dc);
    if (!surface) {
        return dc;
    }
    ps->hdc = surface;
    return surface;
}

using EndPaint_t = decltype(&EndPaint);
EndPaint_t EndPaint_Original;

BOOL WINAPI EndPaint_Hook(HWND hwnd, const PAINTSTRUCT* ps) {
    if (!g_unloading && IsSubclassedMain(hwnd)) {
        RepaintMain(hwnd, ps);
        return EndPaint_Original(hwnd, ps);
    }
    bool redirected;
    HDC real = EndRedirect(hwnd, ps->hdc, ps->rcPaint, &redirected);
    if (!redirected) {
        return EndPaint_Original(hwnd, ps);
    }
    PAINTSTRUCT copy = *ps;
    copy.hdc = real ? real : ps->hdc;
    return EndPaint_Original(hwnd, &copy);
}

// The Performance charts (chartv.dll) render into a memory bitmap and copy it through GetDC.
using GetDC_t = decltype(&GetDC);
GetDC_t GetDC_Original;

HDC WINAPI GetDC_Hook(HWND hwnd) {
    HDC dc = GetDC_Original(hwnd);
    if (!dc || !hwnd || g_unloading || !HasClass(hwnd, L"CvChartWindow") || !RootIsSubclassedMain(hwnd)) {
        return dc;
    }
    HDC surface = BeginRedirect(hwnd, dc);
    if (!surface) {
        return dc;
    }
    // A nested GetDC got the surface; its own real DC is not needed.
    bool nested;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        nested = g_surfaces[hwnd].windowDc != dc;
    }
    if (nested) {
        ReleaseDC_Original(hwnd, dc);
    } else if (std::lock_guard<std::recursive_mutex> lock(g_mutex); g_surfaces[hwnd].fresh) {
        t_watchedDc = surface;
        t_watchedDrawn = false;
    }
    return surface;
}

int WINAPI ReleaseDC_Hook(HWND hwnd, HDC dc) {
    if (!hwnd) {
        return ReleaseDC_Original(hwnd, dc);
    }
    bool redirected;
    RECT all{0, 0, 0x7FFF, 0x7FFF};
    HDC real = EndRedirect(hwnd, dc, all, &redirected);
    if (!redirected) {
        return ReleaseDC_Original(hwnd, dc);
    }
    return real ? ReleaseDC_Original(hwnd, real) : 1;
}

// The chosen transparency type behind the whole client area.
int PagesBackdrop() {
    switch (g_settings.BgType) {
        case Settings::AcrylicSystemBackdrop:
            return DWMSBT_TRANSIENTWINDOW;
        case Settings::Mica:
            return DWMSBT_MAINWINDOW;
        case Settings::MicaAlt:
            return DWMSBT_TABBEDWINDOW;
        default:
            return DWMSBT_NONE;  // Clear and Blur are accent effects, see ApplyBackdrop.
    }
}

bool PagesUseAccent() {
    return g_settings.BgType == Settings::Clear || g_settings.BgType == Settings::AccentBlurBehind;
}

// Task Manager resets the frame margins on every theme change; the pages drawn into the main window
// vanish until it is extended again, so the main window keeps the whole client area as frame.
HRESULT WINAPI DwmExtendFrameIntoClientArea_Hook(HWND hwnd, const MARGINS* margins) {
    if (!g_unloading && margins && IsMainWindow(hwnd)) {
        g_requestedMargins = *margins;  // Recorded even before the subclass (set up at creation).
        if (!IsSubclassedMain(hwnd)) {
            return DwmExtendFrameIntoClientArea_Original(hwnd, margins);
        }
        MARGINS whole{-1, -1, -1, -1};
        return DwmExtendFrameIntoClientArea_Original(hwnd, &whole);
    }
    return DwmExtendFrameIntoClientArea_Original(hwnd, margins);
}

SetWindowPos_t SetWindowPos_Original;

// On theme changes Task Manager re-applies its frame with SWP_FRAMECHANGED. That wipes the pages
// copied into the main window, and they cannot be shown again until its UI thread, busy restyling
// XAML for about half a second, commits the next frame. The frame is extended over the whole window
// and DWM redraws the caption on its own, so a pure frame change is dropped while a theme-change
// refresh runs.
BOOL WINAPI SetWindowPos_Hook(HWND hwnd, HWND after, int x, int y, int cx, int cy, UINT flags) {
    constexpr UINT kPureFrameChange = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER;
    if (!g_unloading && (flags & SWP_FRAMECHANGED) && (flags & kPureFrameChange) == kPureFrameChange &&
        !(flags & (SWP_SHOWWINDOW | SWP_HIDEWINDOW)) && int(g_refreshUntil - GetTickCount()) > 0 &&
        IsSubclassedMain(hwnd) && IsOwnThread(hwnd)) {
        if (!g_frameChangeDropped) {
            g_frameChangeDropped = true;
            ApplyDroppedFrameChange(hwnd);  // Schedules it for the end of the refresh.
        }
        return TRUE;
    }
    return SetWindowPos_Original(hwnd, after, x, y, cx, cy, flags);
}

// Task Manager sets Mica on the main window right before showing it, which is opaque until the mod
// would re-apply Acrylic on the first list paint: the open animation showed a solid dark window.
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD attribute, LPCVOID value, DWORD size) {
    if (attribute == DWMWA_USE_IMMERSIVE_DARK_MODE && value && size == sizeof(BOOL) && IsMainWindow(hwnd)) {
        bool dark = *static_cast<const BOOL*>(value) != FALSE;
        if (g_darkTheme.exchange(dark) != dark) {
            // The page colour is of the old theme. On Settings (XAML only) no list paints to
            // replace it, so the theme's colour is used until one does.
            g_pageColor = kNoColor;
            if (!g_unloading && IsSubclassedMain(hwnd)) {
                RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME);
            }
        }
    }
    if (!g_unloading && attribute == DWMWA_SYSTEMBACKDROP_TYPE && value && size == sizeof(int) &&
        IsMainWindow(hwnd)) {
        g_requestedBackdrop = *static_cast<const int*>(value);
        if (!IsSubclassedMain(hwnd)) {
            return DwmSetWindowAttribute_Original(hwnd, attribute, value, size);
        }
        int backdrop = PagesBackdrop();
        return DwmSetWindowAttribute_Original(hwnd, attribute, &backdrop, sizeof(backdrop));
    }
    return DwmSetWindowAttribute_Original(hwnd, attribute, value, size);
}

void ApplyBackdrop(HWND hwnd) {
    MARGINS margins{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea_Original(hwnd, &margins);
    int backdrop = PagesBackdrop();
    HRESULT hr = DwmSetWindowAttribute_Original(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop, sizeof(backdrop));
    if (FAILED(hr)) {
        Wh_Log(L"DWMWA_SYSTEMBACKDROP_TYPE failed: %08X", hr);
    }
    if (PagesUseAccent()) {
        DwmMakeWindowTransparent(hwnd);
        SetAccentTint(hwnd, g_settings.BgType == Settings::AccentBlurBehind);
    }
}

bool IsMainWindow(HWND hwnd) {
    return hwnd && HasClass(hwnd, L"TaskManagerWindow");
}

// The row font is swapped where a font is selected into a DC, not where it is created: DirectUI
// caches the fonts it creates for the life of the process, so a swap at creation could only change
// after a restart. Selected in place of Task Manager's font, it is used for measuring and drawing
// alike, so a setting change or unload takes effect with the next layout (see RelayoutDirectUi).
// Each cached DirectUI handle needs its own replacement so SelectObject can return the exact
// original handle even when two fonts have identical metrics. Own lock: selected
// from any thread, also inside g_mutex.
std::mutex g_rowFontLock;
std::unordered_map<HGDIOBJ, HFONT> g_rowFonts;
std::unordered_map<HGDIOBJ, HGDIOBJ> g_originalFonts;
std::vector<HFONT> g_selectedRowFonts;  // Replacements whose original was deleted while selected.

HFONT RowFontFor(HGDIOBJ object) {
    LOGFONTW font{};
    if (!GetObjectW(object, sizeof(font), &font) ||
        font.lfHeight != kRowFontHeight || _wcsicmp(font.lfFaceName, L"Segoe UI") != 0) {
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(g_rowFontLock);
    auto [it, inserted] = g_rowFonts.try_emplace(object, nullptr);
    if (inserted) {
        font.lfHeight = kServicesFontHeight;
        wcscpy_s(font.lfFaceName, kRowFace);
        if (!(it->second = CreateFontIndirectW(&font))) {
            Wh_Log(L"Row font failed: %u", GetLastError());
        } else {
            g_originalFonts.emplace(it->second, object);
        }
    }
    return it->second;
}

decltype(&DeleteObject) DeleteObject_Original;

BOOL WINAPI DeleteObject_Hook(HGDIOBJ object) {
    if (!object || GetObjectType(object) != OBJ_FONT) {
        return DeleteObject_Original(object);
    }
    std::lock_guard<std::mutex> lock(g_rowFontLock);
    BOOL result = DeleteObject_Original(object);
    if (result) {
        auto it = g_rowFonts.find(object);
        if (it != g_rowFonts.end()) {
            HFONT row = it->second;
            g_originalFonts.erase(row);
            g_rowFonts.erase(it);
            if (row && !DeleteObject_Original(row)) {
                g_selectedRowFonts.push_back(row);  // Still selected in a DC; retried on unload.
            }
        }
    }
    return result;
}

void DeleteRowFonts() {
    std::lock_guard<std::mutex> lock(g_rowFontLock);
    for (auto& [key, font] : g_rowFonts) {
        // Fails only while still selected in some DC: that DC keeps it, Task Manager's next select
        // replaces it.
        if (font && !DeleteObject(font)) {
            Wh_Log(L"Row font still selected, left to Task Manager");
        }
    }
    for (HFONT font : g_selectedRowFonts) {
        if (!DeleteObject(font)) Wh_Log(L"Row font still selected, left to Task Manager");
    }
    g_selectedRowFonts.clear();
    g_rowFonts.clear();
    g_originalFonts.clear();
}

using SelectObject_t = decltype(&SelectObject);
SelectObject_t SelectObject_Original;

HGDIOBJ WINAPI SelectObject_Hook(HDC dc, HGDIOBJ object) {
    if (!object || GetObjectType(object) != OBJ_FONT) {
        return SelectObject_Original(dc, object);
    }
    if (!g_unloading && g_rowFont) {
        if (HFONT row = RowFontFor(object)) {
            object = row;
        }
    }
    HGDIOBJ previous = SelectObject_Original(dc, object);
    std::lock_guard<std::mutex> lock(g_rowFontLock);
    auto it = g_originalFonts.find(previous);
    return it == g_originalFonts.end() ? previous : it->second;
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

// Subclassed from creation: until then its background is erased with the opaque class brush, which
// shows during the open animation.
// Everything else done to the main window is undone from its unsubclass message, so nothing else is
// done when this fails.
// Under g_mutex for the reason given at Track.
bool SubclassMain(HWND hwnd) {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (g_unloading) {
        return false;
    }
    if (!SetWindowSubclass(hwnd, MainSubclass, kSubclassId, 0)) {
        Wh_Log(L"Main window subclass failed");
        return false;
    }
    g_mainWindows.insert(hwnd);
    return true;
}

// The XAML handlers are revoked from the main window's unsubclass message, so they are only added
// on a thread whose main window is subclassed: otherwise they could outlive the module.
bool MainSubclassedOnThisThread() {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    for (HWND hwnd : g_mainWindows) {
        if (IsOwnThread(hwnd)) {
            return true;
        }
    }
    return false;
}

// Applied as soon as the main window exists, so it never shows its opaque first frames. Task
// Manager creates it through CreateWindowInBand(Ex), other windows go through CreateWindowExW.
// May run twice for one window (CreateWindowExW can reach CreateWindowInBandEx): harmless, the
// subclass entry is replaced, the set ignores the duplicate and g_brushCleared stops a second clear.
void OnWindowCreated(HWND hwnd) {
    if (g_unloading) {
        return;
    }
    if (!hwnd) {
        return;
    }
    if (IsMainWindow(hwnd) && SubclassMain(hwnd)) {
        ApplyBackdrop(hwnd);
    }
    // Followed from creation: a page can show its ScrollBar controls before it first sets them.
    if (IsScrollBarControl(hwnd) && IsListWindow(hwnd) && RootIsSubclassedMain(hwnd)) {
        Track(hwnd);
    }
    // The application resources exist once the first island bridge is created. Only the main
    // window's own islands: g_brushes belongs to its UI thread.
    WCHAR name[64];
    HWND root = GetAncestor(hwnd, GA_ROOT);
    if (GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
        wcscmp(name, L"Windows.UI.Composition.DesktopWindowContentBridge") == 0 && root &&
        IsSubclassedMain(root) && GetWindowThreadProcessId(root, nullptr) == GetCurrentThreadId()) {
        xaml::ClearPageBackgroundBrush();
    }
}

HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x,
                                 int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance,
                                 LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style, x, y, width, height, parent,
                                         menu, instance, param);
    OnWindowCreated(hwnd);
    return hwnd;
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                           HINSTANCE, LPVOID, DWORD);
CreateWindowInBand_t CreateWindowInBand_Original;

HWND WINAPI CreateWindowInBand_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x,
                                    int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance,
                                    LPVOID param, DWORD band) {
    HWND hwnd = CreateWindowInBand_Original(exStyle, className, windowName, style, x, y, width, height, parent,
                                            menu, instance, param, band);
    OnWindowCreated(hwnd);
    return hwnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                             HINSTANCE, LPVOID, DWORD, DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;

HWND WINAPI CreateWindowInBandEx_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x,
                                      int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance,
                                      LPVOID param, DWORD band, DWORD typeFlags) {
    HWND hwnd = CreateWindowInBandEx_Original(exStyle, className, windowName, style, x, y, width, height,
                                              parent, menu, instance, param, band, typeFlags);
    OnWindowCreated(hwnd);
    return hwnd;
}

}  // namespace

// ---------------------------------------------------------------------------------------------
// XAML part: the page backgrounds of the XAML shell are opaque theme brushes and would cover the
// backdrop. The theme brush they use is made transparent, and when a page of the shell's content
// Frame is loaded, the layout containers near it get a null background. A null brush, not Transparent: a transparent brush is still hit-testable and would take
// the clicks meant for the GDI pages underneath. Everything changed is recorded and put back when the
// mod is unloaded.
namespace xaml {

namespace wux = winrt::Windows::UI::Xaml;

std::wstring ClassOf(const winrt::Windows::Foundation::IInspectable& object) {
    return object ? std::wstring(winrt::get_class_name(object)) : std::wstring();
}

bool IsPageClass(const std::wstring& name) {
    return name.starts_with(L"TaskManagerApp.") && name.ends_with(L"Page");
}

// Original values, UI thread only.
struct ClearedBackground {
    winrt::weak_ref<wux::DependencyObject> element;
    wux::DependencyProperty property{nullptr};
    winrt::Windows::Foundation::IInspectable value;  // ReadLocalValue: UnsetValue if not set locally.
};
struct ClearedBrush {
    winrt::weak_ref<wux::Media::SolidColorBrush> brush;
    winrt::Windows::UI::Color color;
};
// Strong XAML references: released on the UI thread by Restore(), never by the automatic destructor
// at process exit.
using Backgrounds = std::unordered_map<uintptr_t, ClearedBackground>;
[[clang::no_destroy]] std::optional<Backgrounds> g_backgrounds{std::in_place};
std::vector<ClearedBrush> g_brushes;  // Weak refs only: safe to destroy at exit.
bool g_brushCleared = false;

wux::DependencyProperty BackgroundProperty(const wux::DependencyObject& element) {
    if (element.try_as<wux::Controls::Panel>()) return wux::Controls::Panel::BackgroundProperty();
    if (element.try_as<wux::Controls::Border>()) return wux::Controls::Border::BackgroundProperty();
    if (element.try_as<wux::Controls::Control>()) return wux::Controls::Control::BackgroundProperty();
    return nullptr;
}

void ClearBackground(const wux::DependencyObject& element) {
    if (!g_backgrounds) return;
    // COM identity is only a lookup key. Check the weak reference before
    // reusing an entry, since a destroyed element's address can be recycled.
    auto identity = element.as<IUnknown>();
    auto key = reinterpret_cast<uintptr_t>(identity.get());
    auto it = g_backgrounds->find(key);
    if (it != g_backgrounds->end() && it->second.element.get() == element) {
        element.SetValue(it->second.property, nullptr);
        return;
    }
    auto property = BackgroundProperty(element);
    if (!property) return;
    g_backgrounds->insert_or_assign(key, ClearedBackground{winrt::make_weak(element), property,
                                                          element.ReadLocalValue(property)});
    element.SetValue(property, nullptr);
}

// The layout containers near the top of each page: its root grid, the header strip (a grid holding
// the title and the CommandBar) and the Settings scroll viewer.
bool ShouldClearBelowPage(const std::wstring& type) {
    return type == L"Windows.UI.Xaml.Controls.Grid" || type == L"Windows.UI.Xaml.Controls.CommandBar" ||
           type == L"Windows.UI.Xaml.Controls.ScrollViewer";
}

void ClearBelow(const wux::DependencyObject& element, int depth) {
    if (depth > 3) {
        return;
    }
    if (depth > 0 && ShouldClearBelowPage(ClassOf(element))) {
        ClearBackground(element);
    }
    int count = wux::Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        ClearBelow(wux::Media::VisualTreeHelper::GetChild(element, i), depth + 1);
    }
}

// The grid inside the shell's ScrollViewer that holds the pages (ScrollContentPresenter > Border >
// Grid), found walking up from a page.
void ClearShellAbove(wux::DependencyObject element) {
    for (int depth = 0; depth < 12 && element; depth++) {
        auto parent = wux::Media::VisualTreeHelper::GetParent(element);
        auto grandparent = parent ? wux::Media::VisualTreeHelper::GetParent(parent) : nullptr;
        if (ClassOf(element) == L"Windows.UI.Xaml.Controls.Grid" &&
            ClassOf(parent) == L"Windows.UI.Xaml.Controls.Border" &&
            ClassOf(grandparent) == L"Windows.UI.Xaml.Controls.ScrollContentPresenter") {
            ClearBackground(element);
        }
        element = parent;
    }
}

// The pages take their opaque fill from this theme brush. It is made transparent in every theme as
// soon as the application resources exist, before any page is built, so the first frames are not
// opaque.
constexpr wchar_t kPageBackgroundKey[] = L"AppBackgroundFillColorBrush";

void ClearThemeBrush(const wux::ResourceDictionary& dictionary, const winrt::Windows::Foundation::IInspectable& key,
                     int depth) {
    if (depth > 4) {
        return;
    }
    if (dictionary.HasKey(key)) {
        if (auto brush = dictionary.Lookup(key).try_as<wux::Media::SolidColorBrush>()) {
            g_brushes.push_back({winrt::make_weak(brush), brush.Color()});
            brush.Color(winrt::Windows::UI::Color{0, 0, 0, 0});
        }
    }
    for (auto theme : dictionary.ThemeDictionaries()) {
        if (auto inner = theme.Value().try_as<wux::ResourceDictionary>()) {
            ClearThemeBrush(inner, key, depth + 1);
        }
    }
    for (auto merged : dictionary.MergedDictionaries()) {
        ClearThemeBrush(merged, key, depth + 1);
    }
}

// Called on the UI thread (window creation, page loads) until the resources exist.
void ClearPageBackgroundBrush() {
    if (g_brushCleared || !GetModuleHandleW(L"Windows.UI.Xaml.dll")) {
        return;
    }
    try {
        auto app = wux::Application::Current();
        if (!app) {
            return;
        }
        ClearThemeBrush(app.Resources(), winrt::box_value(kPageBackgroundKey), 0);
        g_brushCleared = !g_brushes.empty();
    } catch (...) {
        // No application on this thread yet: retried on the next window.
    }
}

void OnPageLoaded(const winrt::Windows::Foundation::IInspectable& page) {
    try {
        ClearPageBackgroundBrush();
        auto element = page.try_as<wux::DependencyObject>();
        if (!element || !IsPageClass(ClassOf(element))) {
            return;
        }
        if (!g_backgrounds) return;
        std::erase_if(*g_backgrounds, [](const auto& entry) { return !entry.second.element.get(); });
        ClearBelow(element, 0);
        ClearShellAbove(element);
    } catch (...) {
        Wh_Log(L"Page loaded: %08X", winrt::to_hresult());
    }
}

// Pages are shown in the shell's content Frame. Task Manager reads it through
// NavigationControl::ContentFrame() on every navigation, so the getter is hooked to find the Frame,
// which is then followed through its Navigated event. Each page is processed once it is loaded.
struct WatchedFrame {
    winrt::weak_ref<wux::Controls::Frame> frame;
    winrt::event_token navigated;
};
std::vector<WatchedFrame> g_frames;  // UI thread only.

struct PendingLoad {
    winrt::weak_ref<wux::FrameworkElement> page;
    winrt::event_token loaded;
};
std::vector<PendingLoad> g_pendingLoads;  // UI thread only; revoked on unload if still pending.

void ProcessWhenLoaded(const winrt::Windows::Foundation::IInspectable& content) {
    auto page = content.try_as<wux::FrameworkElement>();
    if (!page) {
        return;
    }
    if (page.IsLoaded()) {
        OnPageLoaded(page);
        return;
    }
    std::erase_if(g_pendingLoads, [](const PendingLoad& p) { return !p.page.get(); });
    for (auto& pending : g_pendingLoads) {
        if (pending.page.get() == page) {
            return;
        }
    }
    auto token = page.Loaded([](const winrt::Windows::Foundation::IInspectable& sender, const wux::RoutedEventArgs&) {
        try {
            auto element = sender.as<wux::FrameworkElement>();
            for (auto it = g_pendingLoads.begin(); it != g_pendingLoads.end(); ++it) {
                if (it->page.get() == element) {
                    element.Loaded(it->loaded);
                    g_pendingLoads.erase(it);
                    break;
                }
            }
            OnPageLoaded(element);
        } catch (...) {
            Wh_Log(L"Loaded: %08X", winrt::to_hresult());
        }
    });
    g_pendingLoads.push_back({winrt::make_weak(page), token});
}

void WatchFrame(const wux::Controls::Frame& frame) {
    std::erase_if(g_frames, [](const WatchedFrame& f) { return !f.frame.get(); });
    for (auto& watched : g_frames) {
        if (watched.frame.get() == frame) {
            return;
        }
    }
    auto token = frame.Navigated([](const winrt::Windows::Foundation::IInspectable&,
                                    const wux::Navigation::NavigationEventArgs& args) {
        try {
            ProcessWhenLoaded(args.Content());
        } catch (...) {
            Wh_Log(L"Navigated: %08X", winrt::to_hresult());
        }
    });
    g_frames.push_back({winrt::make_weak(frame), token});
    ProcessWhenLoaded(frame.Content());
}

// Frame ContentFrame(): the Frame is returned through a hidden result pointer.
using ContentFrame_t = void**(WINAPI*)(void* self, void** result);
ContentFrame_t ContentFrame_Original;

void** WINAPI ContentFrame_Hook(void* self, void** result) {
    void** returned = ContentFrame_Original(self, result);
    if (g_unloading) {
        return returned;
    }
    try {
        wux::Controls::Frame frame{nullptr};
        winrt::copy_from_abi(frame, *returned);
        if (frame && MainSubclassedOnThisThread()) {
            ClearPageBackgroundBrush();
            WatchFrame(frame);
        }
    } catch (...) {
        Wh_Log(L"ContentFrame: %08X", winrt::to_hresult());
    }
    return returned;
}

// Loaded into a running Task Manager, the mod has missed the navigation to the page shown, and
// ContentFrame() is not called again until the next one. The pages' MeasureOverride is (two folded
// templates cover all of them), so the Frame is found as the ancestor of the page measured. UI thread.
bool g_findFrame = false;
constexpr UINT kFindPageTimeout = 250;
HWND g_resizedMain;
RECT g_resizedFrom;

void FindFrameAbove(wux::DependencyObject element) {
    for (; element; element = wux::Media::VisualTreeHelper::GetParent(element)) {
        if (auto frame = element.try_as<wux::Controls::Frame>()) {
            g_findFrame = false;
            WatchFrame(frame);
            if (g_resizedMain && !SetTimer(g_resizedMain, kRestoreSizeTimer, 0, nullptr)) {
                Wh_Log(L"Early size restore timer failed: %u", GetLastError());
            }
            return;
        }
    }
}

// int32_t MeasureOverride(Size, Size*) of C++/WinRT's produce<Page, IFrameworkElementOverrides>, the
// ABI method XAML calls: self is the page's IFrameworkElementOverrides pointer.
using MeasureOverride_t = int32_t(WINAPI*)(void* self, winrt::Windows::Foundation::Size available, void* result);

void OnMeasure(void* self) {
    if (!g_findFrame || g_unloading) {
        return;
    }
    try {
        winrt::Windows::Foundation::IInspectable page{nullptr};
        winrt::copy_from_abi(page, self);
        if (auto element = page.try_as<wux::DependencyObject>()) {
            FindFrameAbove(element);
        }
    } catch (...) {
        Wh_Log(L"MeasureOverride: %08X", winrt::to_hresult());
    }
}

MeasureOverride_t MeasureProcesses_Original;
int32_t WINAPI MeasureProcesses_Hook(void* self, winrt::Windows::Foundation::Size available, void* result) {
    int32_t hr = MeasureProcesses_Original(self, available, result);
    OnMeasure(self);
    return hr;
}

MeasureOverride_t MeasurePerformance_Original;
int32_t WINAPI MeasurePerformance_Hook(void* self, winrt::Windows::Foundation::Size available, void* result) {
    int32_t hr = MeasurePerformance_Original(self, available, result);
    OnMeasure(self);
    return hr;
}

// Task Manager's AppLogic singleton holds the content Frame: read directly, the Frame is found
// without a layout pass, which a maximized or snapped window cannot be given (it would lose that
// state if resized). Only located, not hooked.
using AppLogicCurrent_t = void**(WINAPI*)(void** result);
AppLogicCurrent_t AppLogicCurrent;
using GetContentFrame_t = int32_t(WINAPI*)(void* self, void** result);
GetContentFrame_t AppLogicGetContentFrame;

wux::Controls::Frame AppLogicFrame() {
    if (!AppLogicCurrent || !AppLogicGetContentFrame) {
        return nullptr;
    }
    try {
        winrt::Windows::Foundation::IInspectable logic{nullptr};
        AppLogicCurrent(winrt::put_abi(logic));
        if (!logic) {
            return nullptr;
        }
        winrt::Windows::Foundation::IInspectable content{nullptr};
        winrt::check_hresult(AppLogicGetContentFrame(winrt::get_abi(logic), winrt::put_abi(content)));
        return content ? content.try_as<wux::Controls::Frame>() : nullptr;
    } catch (...) {
        Wh_Log(L"AppLogic frame: %08X", winrt::to_hresult());
        return nullptr;
    }
}

bool HookPageLoaded() {
    WindhawkUtils::SYMBOL_HOOK taskmgrExeHooks[] = {
        {{LR"(public: struct winrt::Windows::UI::Xaml::Controls::Frame __cdecl winrt::TaskManagerApp::implementation::NavigationControl::ContentFrame(void))"},
         &ContentFrame_Original, ContentFrame_Hook},
        // Optional, for loading into a running Task Manager. Folded: together they cover every page.
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::TaskManagerApp::implementation::ProcessesPage,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &MeasureProcesses_Original, MeasureProcesses_Hook, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::TaskManagerApp::implementation::PerformancePage,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &MeasurePerformance_Original, MeasurePerformance_Hook, true},
        {{LR"(public: static struct winrt::TaskManagerApp::AppLogic __cdecl winrt::TaskManagerApp::AppLogic::Current(void))"},
         &AppLogicCurrent, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::TaskManagerApp::implementation::AppLogic,struct winrt::TaskManagerApp::IAppLogic>::GetContentFrame(void * *))"},
         &AppLogicGetContentFrame, nullptr, true},
    };
    if (!WindhawkUtils::HookSymbols(GetModuleHandleW(nullptr), taskmgrExeHooks, ARRAYSIZE(taskmgrExeHooks))) {
        Wh_Log(L"Task Manager symbols not found");
        return false;
    }
    return true;
}

// Task Manager lays the XAML out again when its window is resized, but asynchronously: the window
// is made one pixel wider, and put back once the Frame is found (or after kFindPageTimeout).

void PutSizeBack() {
    HWND main = std::exchange(g_resizedMain, nullptr);
    if (!main) {
        return;
    }
    KillTimer(main, kRestoreSizeTimer);
    g_findFrame = false;
    if (!SetWindowPos(main, nullptr, 0, 0, g_resizedFrom.right - g_resizedFrom.left,
                      g_resizedFrom.bottom - g_resizedFrom.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE)) {
        Wh_Log(L"Restoring window size after page detection failed: %u", GetLastError());
        return;
    }
    // The page probe resizes DirectUI after the initial font layout. Its periodic
    // updates can skip the start of the header indefinitely. Queue one full paint
    // of the visible hosts at the final size, outside the XAML layout callback.
    if (!g_unloading) RedrawEverything(main, false);
}

// Snapped: a programmatic resize may drop the snap state. user32 export, not in the SDK headers.
bool IsSnapped(HWND hwnd) {
    using IsWindowArranged_t = BOOL(WINAPI*)(HWND);
    static auto isWindowArranged = reinterpret_cast<IsWindowArranged_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "IsWindowArranged"));
    return isWindowArranged && isWindowArranged(hwnd);
}

void FindPageNow(HWND main) {
    if (g_unloading || g_resizedMain) {
        return;
    }
    if (auto frame = AppLogicFrame()) {
        WatchFrame(frame);
        RedrawEverything(main, false);
        return;
    }
    if (IsIconic(main) || IsZoomed(main) || IsSnapped(main)) {
        return;  // The header turns transparent at the next page switch.
    }
    if (!GetWindowRect(main, &g_resizedFrom) || !SetTimer(main, kRestoreSizeTimer, kFindPageTimeout, nullptr)) {
        Wh_Log(L"Preparing page detection failed: %u", GetLastError());
        return;  // Nothing would put the size back.
    }
    g_resizedMain = main;
    g_findFrame = true;
    // Wider, not taller: the pages sit in a ScrollViewer, unbounded vertically.
    SetWindowPos(main, nullptr, 0, 0, g_resizedFrom.right - g_resizedFrom.left + 1,
                 g_resizedFrom.bottom - g_resizedFrom.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void StopFindingPage(HWND main) {
    KillTimer(main, kFindPageTimer);
    PutSizeBack();
}

void FindCurrentPage(HWND main) {
    bool measured = MeasureProcesses_Original && MeasurePerformance_Original;
    bool direct = AppLogicCurrent && AppLogicGetContentFrame;
    if ((measured || direct) && !SetTimer(main, kFindPageTimer, 0, nullptr)) {
        Wh_Log(L"Page detection timer failed: %u", GetLastError());
    }
}

void Reset() {
    if (!g_backgrounds) {
        g_backgrounds.emplace();
    }
}

// Puts back every changed value. UI thread (the main window's unsubclass message).
void Restore() {
    if (!g_backgrounds) {
        return;  // Already restored.
    }
    // Item by item: one disconnected element must not leave the rest transparent.
    for (auto& [key, cleared] : *g_backgrounds) {
        try {
            if (auto element = cleared.element.get()) {
                if (cleared.value == wux::DependencyProperty::UnsetValue()) {
                    element.ClearValue(cleared.property);
                } else if (auto binding = cleared.value.try_as<wux::Data::BindingExpression>()) {
                    if (auto target = element.try_as<wux::FrameworkElement>()) {
                        target.SetBinding(cleared.property, binding.ParentBinding());
                    }
                } else {
                    element.SetValue(cleared.property, cleared.value);
                }
            }
        } catch (...) {
            Wh_Log(L"Background restore: %08X", winrt::to_hresult());
        }
    }
    // Reversed: a retried clear records a brush again, after it was already made transparent.
    for (auto it = g_brushes.rbegin(); it != g_brushes.rend(); ++it) {
        try {
            if (auto brush = it->brush.get()) {
                brush.Color(it->color);
            }
        } catch (...) {
            Wh_Log(L"Brush restore: %08X", winrt::to_hresult());
        }
    }
    // Each revocation on its own: XAML may be torn down, and nothing may escape the window procedure.
    for (auto& watched : g_frames) {
        try {
            if (auto frame = watched.frame.get()) {
                frame.Navigated(watched.navigated);
            }
        } catch (...) {
            Wh_Log(L"Navigated revoke: %08X", winrt::to_hresult());
        }
    }
    g_frames.clear();
    for (auto& pending : g_pendingLoads) {
        try {
            if (auto page = pending.page.get()) {
                page.Loaded(pending.loaded);
            }
        } catch (...) {
            Wh_Log(L"Loaded revoke: %08X", winrt::to_hresult());
        }
    }
    g_pendingLoads.clear();
    g_backgrounds.reset();
    g_brushes.clear();
    g_brushCleared = false;
    g_findFrame = false;
}

}  // namespace xaml

namespace {

// The mod can be loaded into a running Task Manager (enabled or updated): the main window exists
// already, so it is set up on its UI thread through a one-off WH_CALLWNDPROC hook. The pages shown
// are found through FindCurrentPage.
void SetUpRunning(HWND main) {
    if (!SubclassMain(main)) {
        return;
    }
    // Set before the mod was loaded, so the hook has not seen it.
    BOOL dark = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(main, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark)))) {
        g_darkTheme = dark != FALSE;
    }
    ApplyBackdrop(main);
    SetHostsAlpha(main, kHostAlpha);
    xaml::ClearPageBackgroundBrush();
    xaml::FindCurrentPage(main);
    RelayoutDirectUi(main);  // Laid out with Task Manager's font before the mod was loaded.
    RedrawEverything(main);
    // Its ScrollBar controls exist already, so no creation or message has made them tracked.
    EnumChildWindows(main, [](HWND child, LPARAM) -> BOOL {
        if (IsHostWindow(child)) {
            UpdateScrollBarsUnder(child);
        }
        return TRUE;
    }, 0);
}

HWND FindMainWindow() {
    HWND main = nullptr;
    EnumWindows([](HWND hwnd, LPARAM lp) -> BOOL {
        DWORD pid;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == GetCurrentProcessId() && IsMainWindow(hwnd)) {
            *reinterpret_cast<HWND*>(lp) = hwnd;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&main));
    return main;
}

UINT kSetUpMessage;  // Registered in Wh_ModInit.

void SetUpRunningTaskManager() {
    HWND main = FindMainWindow();
    if (!main) {
        return;  // Not started yet: set up on window creation.
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, [](int code, WPARAM wp, LPARAM lp) -> LRESULT {
        auto* message = reinterpret_cast<const CWPSTRUCT*>(lp);
        if (code == HC_ACTION && message->message == kSetUpMessage) {
            SetUpRunning(message->hwnd);
        }
        return CallNextHookEx(nullptr, code, wp, lp);
    }, nullptr, GetWindowThreadProcessId(main, nullptr));
    if (!hook) {
        Wh_Log(L"Set-up hook failed: %u", GetLastError());
        return;
    }
    // Set-up must finish on the UI thread before hooks may run there, and unload must likewise
    // wait for the undo: a timeout would leave subclass procedures pointing into a freed DLL.
    SendMessageW(main, kSetUpMessage, 0, 0);
    UnhookWindowsHookEx(hook);
}

void FreeAllSurfaces() {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    // A paint still redirected into a surface keeps using its DC; leave that one rather than
    // free it under the painting thread.
    std::erase_if(g_surfaces, [](auto& entry) {
        if (entry.second.depth) {
            Wh_Log(L"Surface still painting at unload, left allocated");
            return false;
        }
        FreeSurface(entry.second);
        return true;
    });
    for (auto& [hwnd, view] : g_scrollBars) {
        FreeSurface(view.image);
    }
    g_scrollBars.clear();
    g_paneBars.clear();
    g_pendingClears.clear();
    g_clearsSince.clear();
}

void LoadSettings() {
    int percent = std::clamp(Wh_GetIntSetting(L"TaskManager.BackgroundOpacity"), 0, 100);
    g_tintAlpha = (percent * 255 + 50) / 100;
    g_rowFont = Wh_GetIntSetting(L"TaskManager.RowFont") != 0;
}

template <typename T>
void HookExport(HMODULE module, const char* name, T hook, T* original) {
    auto target = reinterpret_cast<T>(GetProcAddress(module, name));
    if (!target) {
        Wh_Log(L"%S not found", name);
        return;
    }
    WindhawkUtils::SetFunctionHook(target, hook, original);
}

}  // namespace

BOOL Init() {
    kUnsubclassMessage = RegisterWindowMessageW(L"translucent-taskmgr-unsubclass");
    kSetUpMessage = RegisterWindowMessageW(L"translucent-taskmgr-setup");
    kRelayoutMessage = RegisterWindowMessageW(L"translucent-taskmgr-relayout");
    kFlushHeldMessage = RegisterWindowMessageW(L"translucent-taskmgr-flush-held");
    if (!kUnsubclassMessage || !kSetUpMessage || !kRelayoutMessage || !kFlushHeldMessage) {
        Wh_Log(L"RegisterWindowMessage failed: %u", GetLastError());
        return FALSE;  // 0 would be taken for WM_NULL.
    }
    LoadSettings();
    // gdi32 forwards these to gdi32full, which every GUI process has loaded.
    HMODULE gdi = GetModuleHandleW(L"gdi32full.dll");
    if (gdi && InitDirectWrite()) {
        HookExport(gdi, "ExtTextOutW", ExtTextOutW_Hook, &ExtTextOutW_Original);
        HookExport(gdi, "BitBlt", BitBlt_Hook, &BitBlt_Original);
        HookExport(gdi, "StretchBlt", StretchBlt_Hook, &StretchBlt_Original);
        HookExport(gdi, "GdiAlphaBlend", GdiAlphaBlend_Hook, &GdiAlphaBlend_Original);
        HookExport(gdi, "GdiTransparentBlt", GdiTransparentBlt_Hook, &GdiTransparentBlt_Original);
    }
    WindhawkUtils::SetFunctionHook(SetLayeredWindowAttributes, SetLayeredWindowAttributes_Hook,
                                   &SetLayeredWindowAttributes_Original);
    WindhawkUtils::SetFunctionHook(ScrollWindowEx, ScrollWindowEx_Hook, &ScrollWindowEx_Original);
    WindhawkUtils::SetFunctionHook(SetScrollInfo, SetScrollInfo_Hook, &SetScrollInfo_Original);
    WindhawkUtils::SetFunctionHook(SelectObject, SelectObject_Hook, &SelectObject_Original);
    WindhawkUtils::SetFunctionHook(DeleteObject, DeleteObject_Hook, &DeleteObject_Original);
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    HookExport(user32, "CreateWindowInBand", CreateWindowInBand_Hook, &CreateWindowInBand_Original);
    HookExport(user32, "CreateWindowInBandEx", CreateWindowInBandEx_Hook, &CreateWindowInBandEx_Original);
    WindhawkUtils::SetFunctionHook(BeginPaint, BeginPaint_Hook, &BeginPaint_Original);
    WindhawkUtils::SetFunctionHook(EndPaint, EndPaint_Hook, &EndPaint_Original);
    WindhawkUtils::SetFunctionHook(GetDC, GetDC_Hook, &GetDC_Original);
    WindhawkUtils::SetFunctionHook(ReleaseDC, ReleaseDC_Hook, &ReleaseDC_Original);
    WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute, DwmSetWindowAttribute_Hook, &DwmSetWindowAttribute_Original);
    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
    WindhawkUtils::SetFunctionHook(DwmExtendFrameIntoClientArea, DwmExtendFrameIntoClientArea_Hook,
                                   &DwmExtendFrameIntoClientArea_Original);
    xaml::HookPageLoaded();
    g_heldTimer = CreateThreadpoolTimer(FlushHeldSoon, nullptr, nullptr);
    if (!g_heldTimer) {
        Wh_Log(L"Held paint timer failed: %u", GetLastError());  // Held paints then wait for WM_TIMER.
    }
    return TRUE;
}

void AfterInit() {
    SetUpRunningTaskManager();
}

void BeforeUninit() {
    StopRefresh();  // Sets g_unloading under the refresh lock; the refresh presents call trampolines.
    // Barrier: a sent message is processed only between messages, so a paint redirected before
    // g_unloading was set has reached its EndPaint/ReleaseDC while the hooks still exist.
    std::vector<HWND> mains;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        mains.assign(g_mainWindows.begin(), g_mainWindows.end());
    }
    for (HWND main : mains) {
        if (IsWindow(main)) SendMessageW(main, WM_NULL, 0, 0);
    }
    // After the barrier: no paint is redirected any more, so nothing arms the timer again.
    if (g_heldTimer) {
        SetThreadpoolTimer(g_heldTimer, nullptr, 0, 0);
        WaitForThreadpoolTimerCallbacks(g_heldTimer, TRUE);
        CloseThreadpoolTimer(g_heldTimer);
        g_heldTimer = nullptr;
    }
}

void Uninit() {
    // The refresh thread was stopped in Wh_ModBeforeUninit. Each window undoes its changes on its own
    // thread.
    RemoveSubclasses();
    FreeAllSurfaces();
    ReleaseText();
    DeleteGreyFonts();
    DeleteRowFonts();
}

}  // namespace TaskManagerPages
#endif

#ifdef __x86_64__
// UAC prompt, only used in consent.exe. Nothing else of this mod runs in that process.
namespace SmoothUac {

constexpr WCHAR kBackgroundClass[] = L"$$$Secure UAP Background Window Class";
constexpr WCHAR kDialogClass[] = L"Credential Dialog Xaml Host";
constexpr WCHAR kCoreWindowClass[] = L"Windows.UI.Core.CoreWindow";

// What consent.exe sends to winlogon to return to the normal desktop
constexpr UINT kSwitchBackMessage = 0x501;

// Level 0 is the untouched screen, the last one has the full blur and dimming.
// Neighbouring levels are close enough for a blend to look like a real blur.
constexpr int kSteps = 6;

struct {
    int blur = 24, dim = 40, duration = 350, exitDuration = 180;
    int dialogDuration = 220, dialogSlide = 28;
} g_settings;

struct Monitor {
    RECT rc{};
    int w = 0, h = 0;
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    uint32_t* frame = nullptr;  // What is on screen now, owned by the bitmap
    // Not vectors: filling these with zeros first would cost a lot of time
    std::unique_ptr<uint32_t[]> levels[kSteps + 1];
    size_t Pixels() const { return (size_t)w * h; }
};

std::vector<Monitor> g_monitors;
SRWLOCK g_frameLock = SRWLOCK_INIT;
WNDPROC g_originalProc;
HWND g_background;
HDESK g_backgroundDesktop;
HANDLE g_animationThread;
std::atomic<bool> g_active, g_stop, g_levelsReady, g_exitDone;
std::atomic<float> g_position;
bool g_captured;

// Numbers about the last prompt, for troubleshooting without a log viewer
void Note(PCWSTR name, int value) {
    WCHAR key[64] = L"uac.";
    wcsncat(key, name, 48);
    Wh_SetIntValue(key, value);
}

double Now() {
    LARGE_INTEGER c, f;
    QueryPerformanceCounter(&c);
    QueryPerformanceFrequency(&f);
    return 1000.0 * c.QuadPart / f.QuadPart;
}

float EaseOut(float t) {
    t = 1 - std::clamp(t, 0.f, 1.f);
    return 1 - t * t * t;
}

float EaseInOut(float t) {
    t = std::clamp(t, 0.f, 1.f);
    return t * t * (3 - 2 * t);
}

////////////////////////////////////////////////////////////////////////////////
// Blur

// One box pass over `count` pixels of 3 floats. A fractional radius keeps the
// levels evenly spaced.
void BoxRow(const float* in, float* out, int count, float radius) {
#pragma clang fp exceptions(ignore)
    int r = (int)radius;
    float edge = radius - r, scale = 1 / (2 * radius + 1);
    auto at = [&](int i) { return in + 3 * std::clamp(i, 0, count - 1); };
    float sum[3]{};
    for (int i = -r; i <= r; i++) {
        for (int c = 0; c < 3; c++) sum[c] += at(i)[c];
    }
    for (int x = 0; x < count; x++) {
        const float *a = at(x - r - 1), *b = at(x + r + 1), *drop = at(x - r);
        for (int c = 0; c < 3; c++) {
            out[3 * x + c] = (sum[c] + edge * (a[c] + b[c])) * scale;
            sum[c] += b[c] - drop[c];
        }
    }
}

void BoxColumns(const float* in, float* out, int w, int h, float radius) {
#pragma clang fp exceptions(ignore)
    int r = (int)radius, n = w * 3;
    float edge = radius - r, scale = 1 / (2 * radius + 1);
    auto row = [&](int y) { return in + (size_t)n * std::clamp(y, 0, h - 1); };
    std::vector<float> sums(n);
    float* sum = sums.data();
    for (int i = -r; i <= r; i++) {
        const float* p = row(i);
        for (int x = 0; x < n; x++) sum[x] += p[x];
    }
    for (int y = 0; y < h; y++) {
        const float *a = row(y - r - 1), *b = row(y + r + 1), *drop = row(y - r);
        float* o = out + (size_t)n * y;
        for (int x = 0; x < n; x++) {
            o[x] = (sum[x] + edge * (a[x] + b[x])) * scale;
            sum[x] += b[x] - drop[x];
        }
    }
}

void BuildLevel(Monitor& m, int level) {
#pragma clang fp exceptions(ignore)
    float t = (float)level / kSteps;
    float sigma = g_settings.blur * std::pow(t, 1.6f);
    float light = 1 - g_settings.dim / 100.f * t;
    const uint32_t* src = m.levels[0].get();
    uint32_t* dst = m.levels[level].get();

    if (sigma < 0.5f) {
        int k = (int)(light * 256);
        for (size_t i = 0; i < (size_t)m.w * m.h; i++) {
            uint32_t p = src[i];
            dst[i] = ((((p & 0xFF00FF) * k) >> 8) & 0xFF00FF) |
                     ((((p & 0x00FF00) * k) >> 8) & 0x00FF00) | 0xFF000000;
        }
        return;
    }

    // Blur a smaller copy: the lost detail would be blurred away anyway
    int d = sigma < 6 ? 2 : sigma < 14 ? 4 : 8;
    int w = (m.w + d - 1) / d, h = (m.h + d - 1) / d;
    std::vector<float> a((size_t)w * h * 3), b(a.size());
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            uint32_t red = 0, green = 0, blue = 0;
            for (int j = 0; j < d; j++) {
                const uint32_t* line =
                    src + (size_t)m.w * std::min(y * d + j, m.h - 1);
                for (int i = 0; i < d; i++) {
                    uint32_t p = line[std::min(x * d + i, m.w - 1)];
                    blue += p & 255;
                    green += (p >> 8) & 255;
                    red += (p >> 16) & 255;
                }
            }
            float* o = &a[((size_t)y * w + x) * 3];
            float k = light / (d * d);
            o[0] = blue * k;
            o[1] = green * k;
            o[2] = red * k;
        }
    }

    float s = sigma / d;
    float radius = (std::sqrt(4 * s * s + 1) - 1) / 2;
    for (int pass = 0; pass < 3; pass++) {
        for (int y = 0; y < h; y++) {
            BoxRow(&a[(size_t)y * w * 3], &b[(size_t)y * w * 3], w, radius);
        }
        BoxColumns(b.data(), a.data(), w, h, radius);
    }

    // Scale back up, with ordered noise so that dark gradients don't band
    static const float kDither[4][4] = {{0.03f, 0.53f, 0.16f, 0.66f},
                                        {0.78f, 0.28f, 0.91f, 0.41f},
                                        {0.22f, 0.72f, 0.09f, 0.59f},
                                        {0.97f, 0.47f, 0.84f, 0.34f}};
    std::vector<int> x0(m.w), x1(m.w);
    std::vector<float> fx(m.w), line((size_t)w * 3);
    for (int x = 0; x < m.w; x++) {
        float p = std::clamp((x + 0.5f) / d - 0.5f, 0.f, w - 1.f);
        int i = (int)p;
        x0[x] = i * 3;
        x1[x] = std::min(i + 1, w - 1) * 3;
        fx[x] = p - i;
    }
    for (int y = 0; y < m.h; y++) {
        float p = std::clamp((y + 0.5f) / d - 0.5f, 0.f, h - 1.f);
        int i = (int)p;
        float fy = p - i;
        const float* top = &a[(size_t)i * w * 3];
        const float* bottom = &a[(size_t)std::min(i + 1, h - 1) * w * 3];
        for (int x = 0; x < w * 3; x++) {
            line[x] = top[x] + (bottom[x] - top[x]) * fy;
        }
        uint32_t* o = dst + (size_t)y * m.w;
        for (int x = 0; x < m.w; x++) {
            const float *l = &line[x0[x]], *r = &line[x1[x]];
            float n = kDither[y & 3][x & 3], f = fx[x];
            int blue = std::min(255, (int)(l[0] + (r[0] - l[0]) * f + n));
            int green = std::min(255, (int)(l[1] + (r[1] - l[1]) * f + n));
            int red = std::min(255, (int)(l[2] + (r[2] - l[2]) * f + n));
            o[x] = 0xFF000000 | red << 16 | green << 8 | blue;
        }
    }
}

// Allocates everything first, so that running out of memory is noticed here
// and not inside a worker thread
bool BuildLevels() {
    for (auto& m : g_monitors) {
        for (int i = 1; i <= kSteps; i++) {
            m.levels[i].reset(new (std::nothrow) uint32_t[m.Pixels()]);
            if (!m.levels[i]) return false;
        }
    }

    std::atomic<int> next = 0;
    std::atomic<bool> failed = false;
    int jobs = (int)g_monitors.size() * kSteps;
    auto work = [&] {
        try {
            for (int i; (i = next++) < jobs;) {
                BuildLevel(g_monitors[i / kSteps], i % kSteps + 1);
            }
        } catch (...) {
            failed = true;
        }
    };
    std::vector<std::thread> threads;
    int count = std::clamp((int)std::thread::hardware_concurrency() - 1, 1, 12);
    try {
        for (int i = 1; i < std::min(count, jobs); i++) threads.emplace_back(work);
    } catch (...) {
        // The threads that did start, and this one, share the work
    }
    work();
    for (auto& t : threads) t.join();
    return !failed;
}

void BlendRows(const Monitor& m, int level, int f, int top, int bottom) {
    size_t first = (size_t)m.w * top * 4, bytes = (size_t)m.w * bottom * 4;
    auto* a = (const uint8_t*)m.levels[level].get();
    auto* b = (const uint8_t*)m.levels[level + 1].get();
    auto* o = (uint8_t*)m.frame;
    if (f == 0 || f == 256) {
        memcpy(o + first, (f ? b : a) + first, bytes - first);
        return;
    }
    for (size_t n = first; n < bytes; n++) {
        o[n] = (uint8_t)((a[n] * (256 - f) + b[n] * f) >> 8);
    }
}

struct FrameJob {
    int level, f;
    std::atomic<int> next = 0;
};

constexpr int kBands = 4;

void CALLBACK FrameWorker(PTP_CALLBACK_INSTANCE, void* param, PTP_WORK) {
    auto& job = *(FrameJob*)param;
    int count = (int)g_monitors.size() * kBands;
    for (int i; (i = job.next++) < count;) {
        auto& m = g_monitors[i / kBands];
        int band = i % kBands;
        BlendRows(m, job.level, job.f, m.h * band / kBands,
                  m.h * (band + 1) / kBands);
    }
}

void RenderFrame(float position) {
    position = std::clamp(position, 0.f, (float)kSteps);
    FrameJob job;
    job.level = std::min((int)position, kSteps - 1);
    job.f = (int)((position - job.level) * 256 + 0.5f);
    PTP_WORK work = CreateThreadpoolWork(FrameWorker, &job, nullptr);
    if (work) {
        for (int i = 0; i < 3; i++) SubmitThreadpoolWork(work);
    }
    FrameWorker(nullptr, &job, nullptr);
    if (work) {
        WaitForThreadpoolWorkCallbacks(work, FALSE);
        CloseThreadpoolWork(work);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Background window

BOOL CALLBACK AddMonitor(HMONITOR, HDC, LPRECT rc, LPARAM) {
    Monitor m;
    m.rc = *rc;
    m.w = rc->right - rc->left;
    m.h = rc->bottom - rc->top;
    if (m.w > 0 && m.h > 0) g_monitors.push_back(std::move(m));
    return TRUE;
}

bool CaptureScreen() {
    EnumDisplayMonitors(nullptr, nullptr, AddMonitor, 0);
    HDC screen = GetDC(nullptr);
    if (!screen) return false;
    bool ok = !g_monitors.empty();
    for (auto& m : g_monitors) {
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), m.w, -m.h, 1, 32, BI_RGB};
        m.dc = CreateCompatibleDC(screen);
        m.bitmap = CreateDIBSection(screen, &bi, DIB_RGB_COLORS,
                                    (void**)&m.frame, nullptr, 0);
        if (!m.dc || !m.bitmap) {
            ok = false;
            break;
        }
        m.oldBitmap = SelectObject(m.dc, m.bitmap);
        if (!BitBlt(m.dc, 0, 0, m.w, m.h, screen, m.rc.left, m.rc.top,
                    SRCCOPY)) {
            ok = false;
            break;
        }
        GdiFlush();
        m.levels[0].reset(new (std::nothrow) uint32_t[m.Pixels()]);
        if (!m.levels[0]) {
            ok = false;
            break;
        }
        memcpy(m.levels[0].get(), m.frame, m.Pixels() * 4);
    }
    ReleaseDC(nullptr, screen);
    return ok;
}

// The window may cover all monitors or only one, so go through its position
void Present(HWND hwnd, HDC dc) {
    POINT origin{};
    ClientToScreen(hwnd, &origin);
    for (auto& m : g_monitors) {
        BitBlt(dc, m.rc.left - origin.x, m.rc.top - origin.y, m.w, m.h, m.dc, 0,
               0, SRCCOPY);
    }
    GdiFlush();
}

void ShowFrame(HWND hwnd, float position) {
    AcquireSRWLockExclusive(&g_frameLock);
    g_position = position;
    RenderFrame(position);
    if (HDC dc = GetDC(hwnd)) {
        Present(hwnd, dc);
        ReleaseDC(hwnd, dc);
    }
    ReleaseSRWLockExclusive(&g_frameLock);
}

void WaitForNextFrame(double frameStart) {
    if (FAILED(DwmFlush()) || Now() - frameStart < 2) Sleep(7);
}

bool IsDesktopVisible(HDESK desktop) {
    WCHAR mine[64]{}, input[64]{};
    DWORD size;
    HDESK current = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!current) return false;
    bool ok = GetUserObjectInformationW(desktop, UOI_NAME, mine, sizeof(mine),
                                        &size) &&
              GetUserObjectInformationW(current, UOI_NAME, input, sizeof(input),
                                        &size) &&
              _wcsicmp(mine, input) == 0;
    CloseDesktop(current);
    return ok;
}

// Names the visible windows, in case Windows changes how it makes the prompt
BOOL CALLBACK ListWindow(HWND hwnd, LPARAM lp) {
    auto& list = *(std::wstring*)lp;
    WCHAR name[128]{};
    if (IsWindowVisible(hwnd) && list.size() < 600 &&
        GetClassNameW(hwnd, name, ARRAYSIZE(name))) {
        DWORD process = 0;
        GetWindowThreadProcessId(hwnd, &process);
        list += name;
        list += process == GetCurrentProcessId() ? L" (own); " : L" (other); ";
    }
    return TRUE;
}

DWORD WINAPI AnimationThread(void* param) {
    // New threads start on the desktop of the process, not of the window
    HDESK desktop = (HDESK)param;
    SetThreadDesktop(desktop);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);

    double start = Now();
    if (!BuildLevels()) {
        Wh_Log(L"Couldn't prepare the blur");
        return 0;  // The sharp picture stays, which is safe
    }
    g_levelsReady = true;
    Wh_Log(L"Blur ready in %d ms", (int)(Now() - start));
    Note(L"blurMs", (int)(Now() - start));

    // Don't play the animation before the screen has switched to it
    start = Now();
    while (!g_stop && !IsDesktopVisible(desktop) && Now() - start < 3000) {
        Sleep(4);
    }
    Wh_Log(L"Desktop visible after %d ms", (int)(Now() - start));
    Note(L"desktopWaitMs", (int)(Now() - start));

    int frames = 0;
    start = Now();
    while (!g_stop) {
        double now = Now();
        float t = g_settings.duration
                      ? (float)((now - start) / g_settings.duration)
                      : 1.f;
        ShowFrame(g_background, EaseInOut(t) * kSteps);
        frames++;
        if (t >= 1) break;
        WaitForNextFrame(now);
    }
    Wh_Log(L"Animated with %d frames in %d ms", frames, (int)(Now() - start));
    Note(L"frames", frames);

    for (int i = 0; i < 60 && !g_stop; i++) Sleep(20);
    if (!g_stop) {
        std::wstring list;
        EnumDesktopWindows(desktop, ListWindow, (LPARAM)&list);
        Wh_SetStringValue(L"uac.windows", list.c_str());
    }
    return 0;
}

void StartAnimation(HWND hwnd) {
    g_background = hwnd;
    g_active = true;
    g_backgroundDesktop = GetThreadDesktop(GetCurrentThreadId());
    g_animationThread = CreateThread(nullptr, 0, AnimationThread,
                                     g_backgroundDesktop, 0, nullptr);
}

void StopAnimation() {
    g_stop = true;
    if (g_animationThread) WaitForSingleObject(g_animationThread, 1000);
}

DWORD WINAPI ExitThread(void*) {
    SetThreadDesktop(g_backgroundDesktop);
    if (!IsDesktopVisible(g_backgroundDesktop)) {
        Wh_Log(L"Too late for the closing animation");
        Note(L"exitTooLate", 1);
        return 0;
    }
    StopAnimation();
    double start = Now();
    float from = g_position;
    int frames = 0;
    while (g_active) {
        double now = Now();
        float t = (float)((now - start) / g_settings.exitDuration);
        ShowFrame(g_background, from * (1 - EaseInOut(t)));
        frames++;
        if (t >= 1) break;
        WaitForNextFrame(now);
    }
    Wh_Log(L"Closing animation played with %d frames", frames);
    Note(L"exitFrames", frames);
    return 0;
}

// The caller can be on another desktop, where it can't draw on the background,
// so this always uses a thread of its own. The limit keeps a problem here from
// holding up the answer.
void PlayExit() {
    if (!g_active || !g_levelsReady || !g_settings.exitDuration ||
        g_exitDone.exchange(true)) {
        return;
    }
    if (HANDLE thread =
            CreateThread(nullptr, 0, ExitThread, nullptr, 0, nullptr)) {
        WaitForSingleObject(thread, g_settings.exitDuration + 500);
        CloseHandle(thread);
    }
}

// The picture can show private things, so don't leave it in memory
void ErasePictures() {
    AcquireSRWLockExclusive(&g_frameLock);
    g_active = false;
    for (auto& m : g_monitors) {
        for (auto& level : m.levels) {
            if (level) SecureZeroMemory(level.get(), m.Pixels() * 4);
        }
        if (m.frame) SecureZeroMemory(m.frame, (size_t)m.w * m.h * 4);
    }
    ReleaseSRWLockExclusive(&g_frameLock);
}

LRESULT CALLBACK BackgroundProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE && !g_background) {
        Wh_Log(L"Background window created");
        Note(L"background", 1);
        StartAnimation(hwnd);
    }
    if (hwnd == g_background && g_active) {
        switch (msg) {
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT: {
                PAINTSTRUCT ps;
                if (HDC dc = BeginPaint(hwnd, &ps)) {
                    AcquireSRWLockShared(&g_frameLock);
                    Present(hwnd, dc);
                    ReleaseSRWLockShared(&g_frameLock);
                }
                EndPaint(hwnd, &ps);
                return 0;
            }
            case WM_DISPLAYCHANGE:
                // The picture no longer fits: hand over to Windows
                StopAnimation();
                ErasePictures();
                InvalidateRect(hwnd, nullptr, TRUE);
                break;
            case WM_WINDOWPOSCHANGING:
                if (((WINDOWPOS*)lp)->flags & SWP_HIDEWINDOW) PlayExit();
                break;
            case WM_DESTROY:
                StopAnimation();
                ErasePictures();
                break;
        }
    }
    return CallWindowProcW(g_originalProc, hwnd, msg, wp, lp);
}

////////////////////////////////////////////////////////////////////////////////
// Prompt

// Prompt windows that this mod fades. A slot is only ever filled once.
struct Dialog {
    HWND hwnd;
    std::atomic<bool> closing;
} g_dialogs[8];
std::atomic<int> g_dialogCount;

Dialog* FindDialog(HWND hwnd) {
    int count = std::min(g_dialogCount.load(), (int)ARRAYSIZE(g_dialogs));
    for (int i = 0; hwnd && i < count; i++) {
        if (g_dialogs[i].hwnd == hwnd) return &g_dialogs[i];
    }
    return nullptr;
}

struct DialogParams {
    HWND hwnd;
    HDESK desktop;
    Dialog* dialog;
};

void ShowDialogFully(HWND hwnd) {
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
}

DWORD WINAPI DialogThread(void* param) {
    DialogParams p = *(DialogParams*)param;
    delete (DialogParams*)param;
    SetThreadDesktop(p.desktop);

    // Wait until Windows shows the prompt on the visible desktop. The limit makes
    // sure that the prompt can't stay invisible if the desktop check fails.
    while (IsWindow(p.hwnd) && !IsWindowVisible(p.hwnd)) Sleep(4);
    double shown = Now();
    while (IsWindow(p.hwnd) && !IsDesktopVisible(p.desktop) &&
           Now() - shown < 1500) {
        Sleep(4);
    }

    if (GetAncestor(p.hwnd, GA_ROOT) != p.hwnd) {
        // It became part of another window, which has its own animation
        ShowDialogFully(p.hwnd);
        return 0;
    }

    RECT rc{};
    GetWindowRect(p.hwnd, &rc);
    int x = rc.left, baseY = rc.top, offset = 0;
    double start = Now();
    while (IsWindow(p.hwnd) && !p.dialog->closing) {
        double now = Now();
        float t = (float)((now - start) / g_settings.dialogDuration);
        float e = EaseOut(t);
        GetWindowRect(p.hwnd, &rc);
        // Windows can move the prompt while its contents load: follow it. Moves
        // arrive late, so anywhere along the slide is still our own doing.
        if (rc.left != x || rc.top < baseY ||
            rc.top > baseY + g_settings.dialogSlide) {
            x = rc.left;
            baseY = rc.top;
            offset = 0;
        }
        int wanted = (int)std::lround(g_settings.dialogSlide * (1 - e));
        if (wanted != offset &&
            SetWindowPos(p.hwnd, nullptr, x, baseY + wanted, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                             SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS)) {
            offset = wanted;
        }
        SetLayeredWindowAttributes(p.hwnd, 0, (BYTE)(255 * e), LWA_ALPHA);
        if (t >= 1) break;
        WaitForNextFrame(now);
    }
    if (!p.dialog->closing) ShowDialogFully(p.hwnd);
    Wh_Log(L"Prompt animated at %d,%d", x, baseY);
    Note(L"promptAnimated", 1);
    return 0;
}

// Call right before the prompt is hidden or destroyed
void OnWindowClosing(HWND hwnd) {
    Dialog* dialog = FindDialog(hwnd);
    if (!dialog || !IsWindowVisible(hwnd) || dialog->closing.exchange(true)) {
        return;
    }
    BYTE from = 255;
    GetLayeredWindowAttributes(hwnd, nullptr, &from, nullptr);
    double start = Now(), length = g_settings.dialogDuration / 2.0;
    for (;;) {
        double now = Now();
        float t = (float)((now - start) / length);
        SetLayeredWindowAttributes(hwnd, 0, (BYTE)(from * (1 - EaseInOut(t))),
                                   LWA_ALPHA);
        if (t >= 1) break;
        WaitForNextFrame(now);
    }
    Note(L"promptFadedOut", 1);
}

// If the prompt is hidden and shown again, it must not stay invisible
void OnWindowShown(HWND hwnd) {
    Dialog* dialog = FindDialog(hwnd);
    if (dialog && dialog->closing.exchange(false)) ShowDialogFully(hwnd);
}

void OnWindowCreated(HWND hwnd) {
    WCHAR name[128]{};
    if (!hwnd || !GetClassNameW(hwnd, name, ARRAYSIZE(name))) return;
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if (style & WS_CHILD) return;
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    Wh_Log(L"Window: %s, style %08X, extended style %08X", name, (UINT)style,
           (UINT)exStyle);

    bool isHost = wcscmp(name, kDialogClass) == 0;
    if (!isHost && wcscmp(name, kCoreWindowClass) != 0) return;
    Note(isHost ? L"prompt" : L"promptCoreWindow", 1);
    Note(L"promptExStyle", (int)exStyle);
    if (!g_settings.dialogDuration ||
        (exStyle & WS_EX_LAYERED)) {
        return;
    }
    int slot = g_dialogCount.load();
    do {
        if (slot >= (int)ARRAYSIZE(g_dialogs)) return;
    } while (!g_dialogCount.compare_exchange_weak(slot, slot + 1));
    Dialog* dialog = &g_dialogs[slot];

    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
    if (!SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA)) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle);
        return;
    }
    auto* params = new (std::nothrow)
        DialogParams{hwnd, GetThreadDesktop(GetCurrentThreadId()), dialog};
    dialog->hwnd = hwnd;
    HANDLE thread =
        params ? CreateThread(nullptr, 0, DialogThread, params, 0, nullptr)
               : nullptr;
    if (thread) {
        CloseHandle(thread);
    } else {
        // Never leave the prompt invisible
        delete params;
        ShowDialogFully(hwnd);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Hooks

decltype(&RegisterClassW) RegisterClassW_Original;
ATOM WINAPI RegisterClassW_Hook(const WNDCLASSW* wc) {
    if (g_captured && !g_originalProc && wc && wc->lpfnWndProc &&
        !IS_INTRESOURCE(wc->lpszClassName) &&
        wcscmp(wc->lpszClassName, kBackgroundClass) == 0) {
        WNDCLASSW changed = *wc;
        g_originalProc = wc->lpfnWndProc;
        changed.lpfnWndProc = BackgroundProc;
        return RegisterClassW_Original(&changed);
    }
    return RegisterClassW_Original(wc);
}

decltype(&CreateWindowExW) CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR title,
                                 DWORD style, int x, int y, int w, int h,
                                 HWND parent, HMENU menu, HINSTANCE instance,
                                 void* param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, cls, title, style, x, y, w, h,
                                         parent, menu, instance, param);
    DWORD error = GetLastError();
    OnWindowCreated(hwnd);
    SetLastError(error);
    return hwnd;
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int,
                                           int, int, int, HWND, HMENU,
                                           HINSTANCE, void*, DWORD);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR title,
                                    DWORD style, int x, int y, int w, int h,
                                    HWND parent, HMENU menu, HINSTANCE instance,
                                    void* param, DWORD band) {
    HWND hwnd =
        CreateWindowInBand_Original(exStyle, cls, title, style, x, y, w, h,
                                    parent, menu, instance, param, band);
    DWORD error = GetLastError();
    OnWindowCreated(hwnd);
    SetLastError(error);
    return hwnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int,
                                             int, int, int, HWND, HMENU,
                                             HINSTANCE, void*, DWORD, DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR title,
                                      DWORD style, int x, int y, int w, int h,
                                      HWND parent, HMENU menu,
                                      HINSTANCE instance, void* param,
                                      DWORD band, DWORD typeFlags) {
    HWND hwnd = CreateWindowInBandEx_Original(exStyle, cls, title, style, x, y,
                                              w, h, parent, menu, instance,
                                              param, band, typeFlags);
    DWORD error = GetLastError();
    OnWindowCreated(hwnd);
    SetLastError(error);
    return hwnd;
}

decltype(&ShowWindow) ShowWindow_Original;
BOOL WINAPI ShowWindow_Hook(HWND hwnd, int command) {
    if (command == SW_HIDE) {
        OnWindowClosing(hwnd);
    } else {
        OnWindowShown(hwnd);
    }
    return ShowWindow_Original(hwnd, command);
}

decltype(&SetWindowPos) SetWindowPos_Original;
BOOL WINAPI SetWindowPos_Hook(HWND hwnd, HWND after, int x, int y, int w, int h,
                              UINT flags) {
    if (flags & SWP_HIDEWINDOW) OnWindowClosing(hwnd);
    if (flags & SWP_SHOWWINDOW) OnWindowShown(hwnd);
    return SetWindowPos_Original(hwnd, after, x, y, w, h, flags);
}

decltype(&DestroyWindow) DestroyWindow_Original;
BOOL WINAPI DestroyWindow_Hook(HWND hwnd) {
    OnWindowClosing(hwnd);
    return DestroyWindow_Original(hwnd);
}

using WmsgSendMessage_t = DWORD(WINAPI*)(DWORD, UINT, WPARAM, LPARAM);
WmsgSendMessage_t WmsgSendMessage_Original;
DWORD WINAPI WmsgSendMessage_Hook(DWORD session, UINT msg, WPARAM wp,
                                  LPARAM lp) {
    if (msg == kSwitchBackMessage) {
        Note(L"switchBack", 1);
        PlayExit();
    }
    return WmsgSendMessage_Original(session, msg, wp, lp);
}

BOOL Init() {
    if (!Wh_GetIntSetting(L"UacPrompt.Enabled")) return FALSE;
    g_settings.blur = std::clamp(Wh_GetIntSetting(L"UacPrompt.Blur"), 0, 60);
    g_settings.dim = std::clamp(Wh_GetIntSetting(L"UacPrompt.Dim"), 0, 90);
    g_settings.duration = std::clamp(Wh_GetIntSetting(L"UacPrompt.Duration"), 0, 1000);
    g_settings.exitDuration =
        std::clamp(Wh_GetIntSetting(L"UacPrompt.ExitDuration"), 0, 400);
    g_settings.dialogDuration =
        std::clamp(Wh_GetIntSetting(L"UacPrompt.DialogDuration"), 0, 500);
    g_settings.dialogSlide =
        std::clamp(Wh_GetIntSetting(L"UacPrompt.DialogSlide"), 0, 100);

    double start = Now();
    g_captured = CaptureScreen();
    Wh_Log(L"Captured %d monitors in %d ms: %s", (int)g_monitors.size(),
           (int)(Now() - start), g_captured ? L"OK" : L"failed");

    for (auto name : {L"background", L"prompt", L"promptExStyle",
                      L"promptAnimated", L"promptCoreWindow",
                      L"promptFadedOut", L"switchBack", L"exitFrames",
                      L"exitTooLate", L"frames", L"blurMs", L"desktopWaitMs"}) {
        Note(name, 0);
    }
    Note(L"captured", g_captured);
    Note(L"captureMs", (int)(Now() - start));
    Note(L"loads", Wh_GetIntValue(L"uac.loads", 0) + 1);

    Wh_SetFunctionHook((void*)RegisterClassW, (void*)RegisterClassW_Hook,
                       (void**)&RegisterClassW_Original);
    Wh_SetFunctionHook((void*)CreateWindowExW, (void*)CreateWindowExW_Hook,
                       (void**)&CreateWindowExW_Original);
    if (void* p = (void*)GetProcAddress(GetModuleHandleW(L"user32.dll"),
                                        "CreateWindowInBand")) {
        Wh_SetFunctionHook(p, (void*)CreateWindowInBand_Hook,
                           (void**)&CreateWindowInBand_Original);
    }
    if (void* p = (void*)GetProcAddress(GetModuleHandleW(L"user32.dll"),
                                        "CreateWindowInBandEx")) {
        Wh_SetFunctionHook(p, (void*)CreateWindowInBandEx_Hook,
                           (void**)&CreateWindowInBandEx_Original);
    }
    Wh_SetFunctionHook((void*)ShowWindow, (void*)ShowWindow_Hook,
                       (void**)&ShowWindow_Original);
    Wh_SetFunctionHook((void*)SetWindowPos, (void*)SetWindowPos_Hook,
                       (void**)&SetWindowPos_Original);
    Wh_SetFunctionHook((void*)DestroyWindow, (void*)DestroyWindow_Hook,
                       (void**)&DestroyWindow_Original);
    HMODULE wmsg = LoadLibraryExW(L"wmsgapi.dll", nullptr,
                                  LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (void* p = wmsg ? (void*)GetProcAddress(wmsg, "WmsgSendMessage")
                       : nullptr) {
        Wh_SetFunctionHook(p, (void*)WmsgSendMessage_Hook,
                           (void**)&WmsgSendMessage_Original);
    }
    return TRUE;
}

// An open prompt still uses this code. Staying loaded until it closes is safer
// than unloading under it.
void BeforeUninit() {
    if (g_background) {
        HMODULE self;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_PIN,
                           (LPCWSTR)BackgroundProc, &self);
    }
}

}  // namespace SmoothUac
#endif

BOOL Wh_ModInit(VOID) 
{
    if (g_InsideUacPrompt) {
#ifdef __x86_64__
        return SmoothUac::Init();
#else
        return FALSE;
#endif
    }

    g_InsideExplorerProc = CheckExplorerProcess();
    if (g_InsideExplorerProc)
        g_explorerStylerNoBackgroundEffectAtom = AddAtom(L"WindhawkFileExplorerStylerNoBackgroundEffect");
    if (InTaskManagerProcess())
        g_InsideTaskMgrProc = TRUE;

    LoadSettings();

#ifdef __x86_64__
    if (g_TaskManagerPages)
        return TaskManagerPages::Init();
#endif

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
    if (g_InsideUacPrompt)
        return;
#ifdef __x86_64__
    if (g_TaskManagerPages) {
        TaskManagerPages::AfterInit();
        return;
    }
#endif
    #ifdef _WIN64
        const size_t OFFSET_SAME_TEB_FLAGS = 0x17EE;
    #else
        const size_t OFFSET_SAME_TEB_FLAGS = 0x0FCA;
    #endif
    BOOL isInitialThread = *(USHORT*)((BYTE*)NtCurrentTeb() + OFFSET_SAME_TEB_FLAGS) & 0x0400;
    if (!isInitialThread)
        ApplyForExistingWindows();
}

VOID Wh_ModBeforeUninit(VOID) 
{
#ifdef __x86_64__
    if (g_InsideUacPrompt) {
        SmoothUac::BeforeUninit();
        return;
    }
    if (g_TaskManagerPages)
        TaskManagerPages::BeforeUninit();
#endif
}

VOID Wh_ModUninit(VOID) 
{
    if (g_InsideUacPrompt)
        return;
#ifdef __x86_64__
    if (g_TaskManagerPages) {
        g_settings.Unload = TRUE;
        TaskManagerPages::Uninit();
        if (g_settings.SetSystemColors)
            RevertSysColors();
        return;
    }
#endif
    if (g_explorerStylerNoBackgroundEffectAtom)
        DeleteAtom(g_explorerStylerNoBackgroundEffectAtom);
     
    g_settings.Unload = TRUE;
    if (g_InsideExplorerProc)
        EnumWindows(RemoveClearTabStripSubclassProc, 0);
    if (g_settings.FillBg && g_d2dFactory)
        g_d2dFactory->Release();
    
    if (g_settings.SetSystemColors)
        RevertSysColors();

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

    ApplyForExistingWindows();
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) 
{
    // An open UAC prompt keeps its settings, the next one gets the new ones
    *bReload = !g_InsideUacPrompt;
    return TRUE;
}

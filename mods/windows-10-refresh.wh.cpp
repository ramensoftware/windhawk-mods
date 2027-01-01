// ==WindhawkMod==
// @id              windows-10-refresh
// @name            Windows 10 Refresh
// @description     Dark mode for legacy windows, correct drive sizes, smoother controls and a volume panel
// @version         1.1
// @author          BluuePaanda
// @github          https://github.com/bluujunk222-debug
// @include         %SystemRoot%\*
// @include         windhawk.exe
// @include         7zFM.exe
// @include         7zG.exe
// @include         WinRAR.exe
// @include         putty.exe
// @include         puttygen.exe
// @include         WinSCP.exe
// @include         HxD.exe
// @include         cpuz*.exe
// @include         HWiNFO*.exe
// @include         CrystalDiskInfo*.exe
// @include         autoruns*.exe
// @include         procexp*.exe
// @include         Procmon*.exe
// @include         tcpview*.exe
// @exclude         %SystemRoot%\SystemApps\*
// @exclude         %SystemRoot%\ImmersiveControlPanel\*
// @exclude         %SystemRoot%\Microsoft.NET\*
// @exclude         %SystemRoot%\servicing\*
// @exclude         %SystemRoot%\WinSxS\*
// @exclude         conhost.exe
// @exclude         cmd.exe
// @exclude         powershell.exe
// @exclude         svchost.exe
// @exclude         winlogon.exe
// @exclude         audiodg.exe
// @exclude         sihost.exe
// @exclude         ctfmon.exe
// @exclude         RuntimeBroker.exe
// @exclude         backgroundTaskHost.exe
// @exclude         ApplicationFrameHost.exe
// @exclude         SearchFilterHost.exe
// @exclude         mspaint.exe
// @exclude         wordpad.exe
// @exclude         SnippingTool.exe
// @compilerOptions -ladvapi32 -ldwmapi -lgdi32 -lole32 -lruntimeobject -lshell32 -lshlwapi -luser32 -luxtheme -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows 10 Refresh

Dark mode for legacy windows, correct drive sizes, smoother controls and a
volume panel for Windows 10. Each part can be turned off in the settings.

![Dark Computer Management, Control Panel and drive properties, and the volume panel](https://raw.githubusercontent.com/bluujunk222-debug/windhawk-mods/windows-10-refresh-images/windows-10-refresh.png)
## Dark mode

Covers Task Manager, Control Panel, Device Manager, Disk Management, Event
Viewer, Services, Registry Editor, Run, Properties, copy dialogs, message boxes
and most other classic windows.

* Only active while Windows is in dark mode, and switches with it.
* File Explorer's folder windows are left alone, they're dark already.
* Three palettes, accent color and an optional tint.

## Drive and file sizes

Shows decimal units, so a 1 TB drive reads 1 TB instead of 931 GB. Drive
capacities can be rounded to the advertised size. Works in This PC, Properties,
the Size column, Disk Cleanup and Disk Management. RAM sizes aren't changed.

## Motion

* Buttons, check boxes and combo boxes fade between states.
* Classic lists, trees and text boxes scroll line by line instead of jumping.
* Shorter menu delay.
* Desktop icon names stay visible while renaming with wide or monospaced fonts.

## Volume panel

Opens from the regular volume icon or with Win+Alt+V.

* Master and per-app volume with live levels, and device switching.
* Right-click an app to send it to another device.
* Scroll on the taskbar to change the volume, middle-click the icon to mute.
* Keyboard: arrows, M to mute, Esc to close.

There are also optional hotkeys for muting the microphone, keeping a window on
top, making a window see-through and switching between light and dark. The last
one changes the Windows setting itself, so it stays when the mod is turned off.

Device choices are Windows settings, so they stay when the mod is turned off too.

## Adding programs

The mod only loads into Windows' own programs and a few classic tools. To add
another one, use the custom process inclusion list in the **Advanced** tab. To
skip a program, add it to **Leave these programs alone** in the settings.

## Similar mods

* **Win32 Modernizer** restyles programs, including File Explorer, to look like
  WinUI 3. This mod keeps the Windows 10 look, leaves folder windows alone and
  only loads into Windows' own programs and a few classic tools.
* **MMC Dark Mode** covers the management consoles only.
* **Better Volume Mixer** has more options, and its own tray icon. The panel here
  opens from the built-in one.
* **Better file sizes in Explorer details** can show folder sizes. This mod
  changes sizes to decimal units, also outside of Explorer.
* **Taskbar Volume Control**, **Smooth Scroll for Win32**, **Always On Top
  Windows** and **Global Hotkey Mute Microphone** do more in their areas. Those
  parts are small extras here, turn them off if you use one of these mods.
## Notes
* Works with **Classic Menus**, but check marks and disabled items keep their
  fixed colors. The desktop and taskbar menus stay light in that case.
* If the volume icon is turned off in Windows, the mod adds its own.
* Embedded web pages, such as HTML Help, stay light.
* Paint, WordPad and Snipping Tool are excluded, since the colors would end up
  in your documents.
* Only for Windows 10, it does nothing on Windows 11. Tested on 21H2.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- dark:
  - mode: system
    $name: Dark mode
    $options:
    - system: On while Windows is in dark mode
    - off: Off
  - palette: charcoal
    $name: Palette
    $options:
    - charcoal: Charcoal
    - black: True black
    - slate: Slate
  - accent: system
    $name: Accent color
    $description: "\"system\" uses the Windows accent color. Or enter a color such as #4CC2FF."
  - tint: 0
    $name: Accent tint
    $description: Mixes the accent color into every surface, 0 to 25 percent.
  - radius: 3
    $name: Corner radius
    $description: For buttons and other controls, 0 to 8 pixels.
  - recolorText: true
    $name: Fix hard-coded colors
    $description: Lightens text that a program insists on drawing in black. Turn off if a program's text looks wrong.
  - exclude: [""]
    $name: Leave these programs alone
    $description: File names, such as regedit.exe.
  $name: Appearance
- sizes:
  - units: decimal
    $name: Size units
    $options:
    - decimal: "Real units (1 TB = 1,000,000,000,000 bytes)"
    - windows: "Windows default (a 1 TB drive shows as 931 GB)"
  - snapDrives: true
    $name: Round drives to their advertised size
    $description: "Shows 1 TB instead of 1.02 TB. Only for total capacity, free space stays exact."
  $name: Drive and file sizes
- motion:
  - fades: true
    $name: Fade buttons between states
  - fadeMs: 160
    $name: Fade duration
    $description: In milliseconds.
  - smoothScroll: true
    $name: Smooth mouse wheel scrolling
  - scrollMs: 170
    $name: Scroll duration
    $description: In milliseconds. Lower is snappier.
  - menuDelay: 80
    $name: Menu open delay
    $description: "In milliseconds. The Windows default is 400. Enter -1 to leave it alone. Restored when the mod is turned off."
  $name: Motion
- volume:
  - enabled: true
    $name: Volume panel
  - icon: builtin
    $name: Volume icon
    $options:
    - builtin: Use the built-in Windows icon
    - own: Add a separate icon
    - none: No icon, hotkey only
  - hotkey: Win+Alt+V
    $name: Hotkey
    $description: "Ctrl, Alt, Shift and Win plus a key. Leave empty for none."
  - step: 2
    $name: Scroll step
    $description: Percent per wheel notch.
  - width: 360
    $name: Panel width
  - meters: true
    $name: Show live levels
  $name: Volume panel
- taskbar:
  - style: default
    $name: Taskbar background
    $options:
    - default: Windows default
    - clear: Clear
    - blur: Blur
    - acrylic: Acrylic
    - opaque: "Opaque, matches the palette"
  - opacity: 40
    $name: Background opacity
    $description: 0 to 100 percent, for clear, blur and acrylic.
  - wheelVolume: true
    $name: Scroll on the taskbar to change the volume
  $name: Taskbar
- hotkeys:
  - micMute: ""
    $name: Mute or unmute the microphone
  - pin: ""
    $name: Keep the active window on top
  - fade: ""
    $name: "Make the active window see-through (100, 85, 70 percent)"
  - theme: ""
    $name: Switch between light and dark
    $description: Changes the Windows setting, which stays that way when the mod is turned off.
  $name: Hotkeys
*/
// ==/WindhawkModSettings==

#include <initguid.h>

#include <windows.h>
#include <windowsx.h>

#include <appmodel.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <psapi.h>
#include <richedit.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <uxtheme.h>
#include <vssym32.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

// Settings

enum class TaskbarStyle { Default, Clear, Blur, Acrylic, Opaque };

struct Settings {
    bool dark;
    std::wstring palette;
    std::wstring accent;
    int tint;
    int radius;
    bool recolorText;
    std::vector<std::wstring> exclude;

    bool fades;
    int fadeMs;
    bool smoothScroll;
    int scrollMs;

    bool sizes;
    bool snapDrives;

    TaskbarStyle taskbar;
    int taskbarOpacity;
    bool taskbarWheel;
    bool takeOverIcon;
};

Settings g_cfg;

std::wstring GetStr(PCWSTR name) {
    PCWSTR s = Wh_GetStringSetting(name);
    std::wstring r = s ? s : L"";
    Wh_FreeStringSetting(s);
    return r;
}

void LoadSettings() {
    g_cfg.dark = GetStr(L"dark.mode") != L"off";
    g_cfg.palette = GetStr(L"dark.palette");
    g_cfg.accent = GetStr(L"dark.accent");
    g_cfg.tint = std::clamp(Wh_GetIntSetting(L"dark.tint"), 0, 25);
    g_cfg.radius = std::clamp(Wh_GetIntSetting(L"dark.radius"), 0, 8);
    g_cfg.recolorText = Wh_GetIntSetting(L"dark.recolorText");
    g_cfg.exclude.clear();
    for (int i = 0; i < 64; i++) {
        PCWSTR s = Wh_GetStringSetting(L"dark.exclude[%d]", i);
        bool has = s && *s;
        if (has) {
            g_cfg.exclude.push_back(s);
        }
        Wh_FreeStringSetting(s);
        if (!has) {
            break;
        }
    }

    g_cfg.fades = Wh_GetIntSetting(L"motion.fades");
    g_cfg.fadeMs = std::clamp(Wh_GetIntSetting(L"motion.fadeMs"), 40, 600);
    g_cfg.smoothScroll = Wh_GetIntSetting(L"motion.smoothScroll");
    g_cfg.scrollMs = std::clamp(Wh_GetIntSetting(L"motion.scrollMs"), 60, 500);

    g_cfg.sizes = GetStr(L"sizes.units") != L"windows";
    g_cfg.snapDrives = Wh_GetIntSetting(L"sizes.snapDrives");

    std::wstring tb = GetStr(L"taskbar.style");
    g_cfg.taskbar = tb == L"clear"     ? TaskbarStyle::Clear
                    : tb == L"blur"    ? TaskbarStyle::Blur
                    : tb == L"acrylic" ? TaskbarStyle::Acrylic
                    : tb == L"opaque"  ? TaskbarStyle::Opaque
                                       : TaskbarStyle::Default;
    g_cfg.taskbarOpacity =
        std::clamp(Wh_GetIntSetting(L"taskbar.opacity"), 0, 100);
    g_cfg.taskbarWheel = Wh_GetIntSetting(L"taskbar.wheelVolume");
    std::wstring icon = GetStr(L"volume.icon");
    g_cfg.takeOverIcon = Wh_GetIntSetting(L"volume.enabled") &&
                         icon != L"own" && icon != L"none";
}

// Colors

int Luma(COLORREF c) {
    return (GetRValue(c) * 299 + GetGValue(c) * 587 + GetBValue(c) * 114) /
           1000;
}

// Mixes b into a, t = 0..256.
COLORREF Mix(COLORREF a, COLORREF b, int t) {
    auto ch = [t](int x, int y) { return x + (y - x) * t / 256; };
    return RGB(ch(GetRValue(a), GetRValue(b)), ch(GetGValue(a), GetGValue(b)),
               ch(GetBValue(a), GetBValue(b)));
}

COLORREF Hex(DWORD rgb) {
    return RGB((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255);
}

struct Palette {
    COLORREF bg;       // Dialog and toolbar background
    COLORREF surface;  // Lists, edits, content areas
    COLORREF ctrl, ctrlHot, ctrlDown;
    COLORREF border, soft;
    COLORREF text, dim;
    COLORREF accent, onAccent, select, selectIdle, hover;
};

Palette g_pal;
COLORREF g_sys[31];
HBRUSH g_sysBrush[31];
HBRUSH g_realBrush[31];
std::atomic<bool> g_dark;
std::atomic<bool> g_unloading;
bool g_isExplorer;
bool g_isMmc;

DWORD RegDword(PCWSTR key, PCWSTR value, DWORD def) {
    DWORD v = def, cb = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, key, value, RRF_RT_REG_DWORD, nullptr, &v,
                 &cb);
    return v;
}

constexpr WCHAR kPersonalize[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

bool WantDark() {
    if (!g_cfg.dark) {
        return false;
    }
    HIGHCONTRASTW hc{sizeof(hc)};
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
        (hc.dwFlags & HCF_HIGHCONTRASTON)) {
        return false;
    }
    return !RegDword(kPersonalize, L"AppsUseLightTheme", 1);
}

COLORREF AccentColor() {
    COLORREF c;
    if (!g_cfg.accent.empty() && g_cfg.accent != L"system") {
        PCWSTR s = g_cfg.accent.c_str();
        c = Hex(wcstoul(*s == L'#' ? s + 1 : s, nullptr, 16));
    } else {
        c = RegDword(L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                     0xFFD47800) &
            0xFFFFFF;
    }
    // Lighten accents that are too dark to read, keeping their hue.
    int hi = std::max({GetRValue(c), GetGValue(c), GetBValue(c), (BYTE)1});
    if (Luma(c) < 110) {
        int k = std::min(255 * 256 / hi, 110 * 256 / std::max(Luma(c), 1));
        c = RGB(GetRValue(c) * k / 256, GetGValue(c) * k / 256,
                GetBValue(c) * k / 256);
    }
    for (int i = 0; i < 12 && Luma(c) < 110; i++) {
        c = Mix(c, RGB(255, 255, 255), 20);
    }
    return c;
}

Palette MakePalette() {
    Palette p;
    if (g_cfg.palette == L"black") {
        p = {Hex(0x0A0A0A), Hex(0x000000), Hex(0x1A1A1A), Hex(0x292929),
             Hex(0x121212), Hex(0x3C3C3C), Hex(0x222222), Hex(0xEDEDED),
             Hex(0x8F8F8F)};
    } else if (g_cfg.palette == L"slate") {
        p = {Hex(0x1E2127), Hex(0x171A1F), Hex(0x2A2F37), Hex(0x373D48),
             Hex(0x23272E), Hex(0x4A5260), Hex(0x2F343D), Hex(0xE9ECF1),
             Hex(0x98A0AC)};
    } else {
        p = {Hex(0x202020), Hex(0x191919), Hex(0x2D2D2D), Hex(0x3A3A3A),
             Hex(0x262626), Hex(0x4A4A4A), Hex(0x343434), Hex(0xF0F0F0),
             Hex(0x9D9D9D)};
    }
    p.accent = AccentColor();
    if (g_cfg.tint) {
        int t = g_cfg.tint * 256 / 100;
        for (COLORREF* c : {&p.bg, &p.surface, &p.ctrl, &p.ctrlHot, &p.ctrlDown,
                            &p.border, &p.soft}) {
            *c = Mix(*c, p.accent, t);
        }
    }
    p.onAccent = Luma(p.accent) > 140 ? RGB(0, 0, 0) : RGB(255, 255, 255);
    p.select = Mix(p.surface, p.accent, 96);
    p.selectIdle = Mix(p.surface, RGB(255, 255, 255), 36);
    p.hover = Mix(p.surface, RGB(255, 255, 255), 20);
    return p;
}

decltype(&GetSysColor) GetSysColor_Orig = GetSysColor;
decltype(&GetSysColorBrush) GetSysColorBrush_Orig = GetSysColorBrush;
decltype(&DeleteObject) DeleteObject_Orig = DeleteObject;

void BuildColors() {
    g_pal = MakePalette();
    const Palette& p = g_pal;
    for (int i = 0; i < 31; i++) {
        g_sys[i] = GetSysColor_Orig(i);
        g_realBrush[i] = GetSysColorBrush_Orig(i);
    }
    g_sys[COLOR_SCROLLBAR] = p.bg;
    g_sys[COLOR_MENU] = p.ctrl;
    g_sys[COLOR_MENUBAR] = p.bg;
    g_sys[COLOR_WINDOW] = p.surface;
    g_sys[COLOR_WINDOWFRAME] = p.border;
    g_sys[COLOR_MENUTEXT] = p.text;
    g_sys[COLOR_WINDOWTEXT] = p.text;
    g_sys[COLOR_ACTIVEBORDER] = p.soft;
    g_sys[COLOR_INACTIVEBORDER] = p.soft;
    g_sys[COLOR_APPWORKSPACE] = p.surface;
    g_sys[COLOR_HIGHLIGHT] = p.select;
    g_sys[COLOR_HIGHLIGHTTEXT] = RGB(255, 255, 255);
    g_sys[COLOR_BTNFACE] = p.bg;
    g_sys[COLOR_BTNSHADOW] = p.border;
    g_sys[COLOR_GRAYTEXT] = p.dim;
    g_sys[COLOR_BTNTEXT] = p.text;
    g_sys[COLOR_BTNHIGHLIGHT] = p.soft;
    g_sys[COLOR_3DDKSHADOW] = p.border;
    g_sys[COLOR_3DLIGHT] = p.soft;
    g_sys[COLOR_INFOTEXT] = p.text;
    g_sys[COLOR_INFOBK] = p.ctrl;
    g_sys[COLOR_HOTLIGHT] = Mix(p.accent, RGB(255, 255, 255), 60);
    g_sys[COLOR_MENUHILIGHT] = p.ctrlHot;
    // Used for gradient strips in apps, not by DWM.
    g_sys[COLOR_ACTIVECAPTION] = Mix(p.bg, p.accent, 56);
    g_sys[COLOR_GRADIENTACTIVECAPTION] = Mix(p.bg, p.accent, 32);
    g_sys[COLOR_INACTIVECAPTION] = p.ctrl;
    g_sys[COLOR_GRADIENTINACTIVECAPTION] = p.bg;
    g_sys[COLOR_CAPTIONTEXT] = p.text;
    g_sys[COLOR_INACTIVECAPTIONTEXT] = p.dim;

    for (int i = 0; i < 31; i++) {
        g_sysBrush[i] = nullptr;
        for (int j = 0; j < i; j++) {
            if (g_sys[j] == g_sys[i]) {
                g_sysBrush[i] = g_sysBrush[j];
                break;
            }
        }
        if (!g_sysBrush[i]) {
            g_sysBrush[i] = CreateSolidBrush(g_sys[i]);
        }
    }
}

// Light fill to dark fill
COLORREF MapFill(COLORREF c) {
    int r = GetRValue(c), g = GetGValue(c), b = GetBValue(c);
    int hi = std::max({r, g, b}), lo = std::min({r, g, b});
    if (Luma(c) < 128) {
        return c;
    }
    if (hi - lo < 28) {
        int v = (hi + lo) / 2;
        return Mix(g_pal.surface, RGB(255, 255, 255), (255 - v) * 140 / 256);
    }
    return Mix(g_pal.surface, c, 72);
}

// Leaves saturated colors alone (swatches, charts)
COLORREF MapAppFill(COLORREF c) {
    int hi = std::max({GetRValue(c), GetGValue(c), GetBValue(c)});
    int lo = std::min({GetRValue(c), GetGValue(c), GetBValue(c)});
    return Luma(c) > 200 && hi - lo < 64 ? MapFill(c) : c;
}

// Dark text to light text
COLORREF MapText(COLORREF c) {
    int l = Luma(c);
    if (l >= 128) {
        return c;
    }
    // Emboss colors
    if ((c == g_pal.soft && !g_isMmc) || c == g_pal.border ||
        c == g_pal.dim) {
        return c;
    }
    int r = GetRValue(c), g = GetGValue(c), b = GetBValue(c);
    if (std::max({r, g, b}) - std::min({r, g, b}) < 28) {
        return Mix(g_pal.text, g_pal.surface, l * 170 / 256);
    }
    for (int i = 0; i < 16 && Luma(c) < 150; i++) {
        c = Mix(c, RGB(255, 255, 255), 28);
    }
    return c;
}

// Context checks

// The taskbar, desktop and folder windows are dark already. Control Panel pages
// are in a folder window too, but aren't.
enum class ThreadKind : signed char { Unknown, Normal, Shell, Folder };

struct ExplorerThread {
    ThreadKind kind;
    bool nativeView;
    ULONGLONG tick;
    HWND frame;
    HWND view;
    HWND oldView;
    HWND dialog;
};
thread_local ExplorerThread t_explorer;

using DarkForWindow_t = bool(WINAPI*)(HWND);
DarkForWindow_t g_isDarkAllowed;

bool HasClass(HWND wnd, PCWSTR name) {
    WCHAR cls[40];
    return GetClassNameW(wnd, cls, ARRAYSIZE(cls)) && !wcscmp(cls, name);
}

bool IsFolderWindow(HWND wnd) {
    return HasClass(wnd, L"CabinetWClass") || HasClass(wnd, L"ExploreWClass");
}

constexpr WCHAR kViewClass[] = L"DUIViewWndClassName";

BOOL CALLBACK FindView(HWND wnd, LPARAM view) {
    if (HasClass(wnd, kViewClass)) {
        *(HWND*)view = wnd;
        return FALSE;
    }
    return TRUE;
}

BOOL CALLBACK FindFolderWindow(HWND wnd, LPARAM found) {
    return !IsFolderWindow(wnd) || (*(HWND*)found = wnd, FALSE);
}

ThreadKind GetThreadKind() {
    ExplorerThread& t = t_explorer;
    if (t.kind == ThreadKind::Unknown) {
        DWORD me = GetCurrentThreadId();
        HWND folder = nullptr;
        EnumThreadWindows(me, FindFolderWindow, (LPARAM)&folder);
        t.kind = folder ? ThreadKind::Folder : ThreadKind::Normal;
        t.frame = folder;
        for (PCWSTR cls : {L"Shell_TrayWnd", L"Progman"}) {
            HWND h = FindWindowW(cls, nullptr);
            if (h && GetWindowThreadProcessId(h, nullptr) == me) {
                t.kind = ThreadKind::Shell;
            }
        }
    }
    return t.kind;
}

bool IsShellThread() {
    return g_isExplorer && GetThreadKind() == ThreadKind::Shell;
}

void RedrawAll(HWND wnd) {
    RedrawWindow(wnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
}

// Explorer sets this flag on folder views but not on Control Panel pages.
bool IsNativeView() {
    ExplorerThread& t = t_explorer;
    ULONGLONG now = GetTickCount64();
    if (now != t.tick) {
        t.tick = now;
        if (!IsWindow(t.view)) {
            t.view = nullptr;
            if (IsWindow(t.frame)) {
                EnumChildWindows(t.frame, FindView, (LPARAM)&t.view);
            }
        }
        bool native =
            !t.view || !g_isDarkAllowed || g_isDarkAllowed(t.view);
        if (std::exchange(t.nativeView, native) != native &&
            IsWindow(t.frame)) {
            RedrawAll(t.frame);
        }
    }
    return t.nativeView;
}

bool IsNativeThread() {
    if (!g_isExplorer) {
        return false;
    }
    ThreadKind kind = GetThreadKind();
    if (kind != ThreadKind::Folder) {
        return kind == ThreadKind::Shell;
    }
    HWND dialog = t_explorer.dialog;
    return !(dialog && IsWindow(dialog)) && IsNativeView();
}

bool Active() {
    return g_dark.load(std::memory_order_relaxed) && !IsNativeThread();
}

void TrackExplorerWindow(HWND wnd) {
    ExplorerThread& t = t_explorer;
    bool child = GetWindowLongW(wnd, GWL_STYLE) & WS_CHILD;
    if (!child) {
        if (HasClass(wnd, L"Shell_TrayWnd") || HasClass(wnd, L"Progman")) {
            t.kind = ThreadKind::Shell;
        } else if (IsFolderWindow(wnd)) {
            t.kind = ThreadKind::Folder;
            t.frame = wnd;
        } else if (GetThreadKind() == ThreadKind::Folder &&
                   HasClass(wnd, L"#32770")) {
            t.dialog = wnd;
        }
        return;
    }
    // Children are created before the frame's CreateWindow returns.
    if (GetThreadKind() == ThreadKind::Normal &&
        IsFolderWindow(GetAncestor(wnd, GA_ROOT))) {
        t.kind = ThreadKind::Folder;
        t.frame = GetAncestor(wnd, GA_ROOT);
        t.nativeView = true;
    }
    if (t.kind == ThreadKind::Folder) {
        HWND parent = GetAncestor(wnd, GA_PARENT);
        HWND view = HasClass(wnd, kViewClass)      ? wnd
                    : HasClass(parent, kViewClass) ? parent
                                                   : nullptr;
        if (view && view != t.view && view != t.oldView) {
            t.oldView = t.view;
            t.view = view;
            t.tick = 0;
        }
    }
}
// Skips printers, metafiles and masks
bool IsScreenDC(HDC dc) {
    DWORD type = GetObjectType(dc);
    return (type == OBJ_DC || type == OBJ_MEMDC) &&
           GetDeviceCaps(dc, TECHNOLOGY) == DT_RASDISPLAY &&
           GetDeviceCaps(dc, BITSPIXEL) > 1;
}

// Painter

decltype(&FillRect) FillRect_Orig = FillRect;
decltype(&FrameRect) FrameRect_Orig = FrameRect;

void Fill(HDC dc, const RECT& rc, COLORREF c) {
    if (rc.right <= rc.left || rc.bottom <= rc.top) {
        return;
    }
    COLORREF old = SetDCBrushColor(dc, c);
    FillRect_Orig(dc, &rc, (HBRUSH)GetStockObject(DC_BRUSH));
    SetDCBrushColor(dc, old);
}

void Frame(HDC dc, const RECT& rc, COLORREF c) {
    COLORREF old = SetDCBrushColor(dc, c);
    FrameRect_Orig(dc, &rc, (HBRUSH)GetStockObject(DC_BRUSH));
    SetDCBrushColor(dc, old);
}

enum Shape : BYTE {
    S_Disc,       // Filled circle with a 1px ring, also used for corners
    S_Check,      // Check box, arg: 0 empty, 1 checked, 2 mixed
    S_Radio,      // Radio button, arg: 0 empty, 1 selected
    S_Chevron,    // arg: 0 down, 1 up, 2 left, 3 right
    S_Cross,
};

constexpr int kCell = 32;
constexpr int kCells = 32;

struct Atlas {
    SRWLOCK lock = SRWLOCK_INIT;
    HDC dc;
    HBITMAP bmp;
    DWORD* bits;
    struct Key {
        DWORD shape;
        COLORREF fill, line, mark;
        bool operator==(const Key&) const = default;
    } keys[kCells];
    int used, next;
} g_atlas;

float SegDist(float px, float py, float ax, float ay, float bx, float by) {
    float dx = bx - ax, dy = by - ay;
    float t = ((px - ax) * dx + (py - ay) * dy) / (dx * dx + dy * dy);
    t = std::clamp(t, 0.f, 1.f);
    return std::hypot(px - ax - dx * t, py - ay - dy * t);
}

float BoxDist(float px, float py, float half, float r) {
    float qx = std::fabs(px) - half + r, qy = std::fabs(py) - half + r;
    return std::hypot(std::max(qx, 0.f), std::max(qy, 0.f)) +
           std::min(std::max(qx, qy), 0.f) - r;
}

// Returns the cell's x offset. Lock must be held.
int AtlasCell(Shape shape, int size, int arg, COLORREF fill, COLORREF line,
              COLORREF mark) {
    Atlas& a = g_atlas;
    if (!a.dc) {
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), kCell * kCells, -kCell, 1,
                        32, BI_RGB};
        a.bmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS,
                                 (void**)&a.bits, nullptr, 0);
        a.dc = CreateCompatibleDC(nullptr);
        SelectObject(a.dc, a.bmp);
    }
    Atlas::Key key{(DWORD)shape | size << 8 | arg << 16, fill, line, mark};
    for (int i = 0; i < a.used; i++) {
        if (a.keys[i] == key) {
            return i * kCell;
        }
    }
    int slot = a.used < kCells ? a.used++ : (a.next = (a.next + 1) % kCells);
    a.keys[slot] = key;

    GdiFlush();
    float s = (float)size, half = s / 2;
    float stroke = std::max(1.1f, s / 11);
    for (int y = 0; y < size; y++) {
        DWORD* row = a.bits + y * kCell * kCells + slot * kCell;
        for (int x = 0; x < size; x++) {
            float px = x + .5f, py = y + .5f, cx = px - half, cy = py - half;
            float outer = 0, inner = 0, m = 0;
            auto cov = [](float d) { return std::clamp(.5f - d, 0.f, 1.f); };
            switch (shape) {
                case S_Disc:
                case S_Radio: {
                    float d = std::hypot(cx, cy) - half;
                    outer = cov(d);
                    inner = cov(d + 1);
                    if (shape == S_Radio && arg) {
                        m = cov(std::hypot(cx, cy) - half * .42f);
                    }
                    break;
                }
                case S_Check: {
                    float d = BoxDist(cx, cy, half, std::min(3.f, s / 5));
                    outer = cov(d);
                    inner = cov(d + 1);
                    if (arg == 1) {
                        d = std::min(
                            SegDist(px, py, s * .24f, s * .52f, s * .43f,
                                    s * .70f),
                            SegDist(px, py, s * .43f, s * .70f, s * .77f,
                                    s * .32f));
                        m = cov(d - stroke * .62f);
                    } else if (arg == 2) {
                        m = cov(SegDist(px, py, s * .28f, half, s * .72f,
                                        half) -
                                stroke * .62f);
                    }
                    break;
                }
                case S_Chevron: {
                    float u = cx, v = cy;
                    if (arg == 1) {
                        v = -cy;
                    } else if (arg >= 2) {
                        u = cy;
                        v = arg == 2 ? -cx : cx;
                    }
                    float d = std::min(
                        SegDist(u, v, -s * .27f, -s * .13f, 0, s * .15f),
                        SegDist(u, v, 0, s * .15f, s * .27f, -s * .13f));
                    m = cov(d - .55f * std::max(1.f, s / 14));
                    break;
                }
                case S_Cross: {
                    float d = std::min(
                        SegDist(cx, cy, -s * .25f, -s * .25f, s * .25f,
                                s * .25f),
                        SegDist(cx, cy, -s * .25f, s * .25f, s * .25f,
                                -s * .25f));
                    m = cov(d - .55f * std::max(1.f, s / 14));
                    break;
                }
            }
            float alpha = std::max(outer, m);
            auto ch = [&](int f, int l, int k) {
                float v = l * (outer - inner) + f * inner;
                v = v * (1 - m) + k * m;
                return (DWORD)std::clamp(v + .5f, 0.f, alpha * 255);
            };
            row[x] = (DWORD)(alpha * 255) << 24 |
                     ch(GetRValue(fill), GetRValue(line), GetRValue(mark))
                         << 16 |
                     ch(GetGValue(fill), GetGValue(line), GetGValue(mark))
                         << 8 |
                     ch(GetBValue(fill), GetBValue(line), GetBValue(mark));
        }
    }
    return slot * kCell;
}

constexpr BLENDFUNCTION kBlend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};

void DrawShape(HDC dc, const RECT& rc, Shape shape, int size, int arg,
               COLORREF fill, COLORREF line, COLORREF mark) {
    size = std::clamp(size, 5, kCell);
    int x = (rc.left + rc.right - size) / 2, y = (rc.top + rc.bottom - size) / 2;
    AcquireSRWLockExclusive(&g_atlas.lock);
    int sx = AtlasCell(shape, size, arg, fill, line, mark);
    GdiAlphaBlend(dc, x, y, size, size, g_atlas.dc, sx, 0, size, size, kBlend);
    ReleaseSRWLockExclusive(&g_atlas.lock);
}

void RoundBox(HDC dc, const RECT& rc, int r, COLORREF fill, COLORREF line) {
    int w = rc.right - rc.left, h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) {
        return;
    }
    r = std::min({r, w / 2, h / 2, kCell / 2});
    if (r <= 1) {
        RECT in{rc.left + 1, rc.top + 1, rc.right - 1, rc.bottom - 1};
        Fill(dc, in, fill);
        Frame(dc, rc, line);
        return;
    }
    int l = rc.left, t = rc.top, R = rc.right, b = rc.bottom;
    AcquireSRWLockExclusive(&g_atlas.lock);
    int sx = AtlasCell(S_Disc, r * 2, 0, fill, line, 0);
    HDC s = g_atlas.dc;
    GdiAlphaBlend(dc, l, t, r, r, s, sx, 0, r, r, kBlend);
    GdiAlphaBlend(dc, R - r, t, r, r, s, sx + r, 0, r, r, kBlend);
    GdiAlphaBlend(dc, l, b - r, r, r, s, sx, r, r, r, kBlend);
    GdiAlphaBlend(dc, R - r, b - r, r, r, s, sx + r, r, r, r, kBlend);
    ReleaseSRWLockExclusive(&g_atlas.lock);
    Fill(dc, {l + r, t, R - r, t + 1}, line);
    Fill(dc, {l + r, b - 1, R - r, b}, line);
    Fill(dc, {l, t + r, l + 1, b - r}, line);
    Fill(dc, {R - 1, t + r, R, b - r}, line);
    Fill(dc, {l + r, t + 1, R - r, t + r}, fill);
    Fill(dc, {l + 1, t + r, R - 1, b - r}, fill);
    Fill(dc, {l + r, b - r, R - r, b - 1}, fill);
}

void FreePainter() {
    if (g_atlas.dc) {
        DeleteDC(g_atlas.dc);
        DeleteObject_Orig(g_atlas.bmp);
        g_atlas.dc = nullptr;
        g_atlas.used = 0;
    }
}

// Drive and file sizes

struct Volumes {
    SRWLOCK lock = SRWLOCK_INIT;
    ULONGLONG total[26];
    int count;
    ULONGLONG tick;
} g_volumes;

bool IsDriveCapacity(ULONGLONG bytes) {
    if (bytes < 1000000000ull) {
        return false;
    }
    AcquireSRWLockExclusive(&g_volumes.lock);
    ULONGLONG now = GetTickCount64();
    if (!g_volumes.tick || now - g_volumes.tick > 30000) {
        g_volumes.tick = now;
        g_volumes.count = 0;
        DWORD mask = GetLogicalDrives();
        for (int i = 0; i < 26; i++) {
            WCHAR root[] = {(WCHAR)(L'A' + i), L':', L'\\', 0};
            ULARGE_INTEGER total;
            // Skip network drives, they can hang
            if ((mask >> i & 1) &&
                (GetDriveTypeW(root) == DRIVE_FIXED ||
                 GetDriveTypeW(root) == DRIVE_REMOVABLE) &&
                GetDiskFreeSpaceExW(root, nullptr, &total, nullptr)) {
                g_volumes.total[g_volumes.count++] = total.QuadPart;
            }
        }
    }
    bool found = false;
    for (int i = 0; i < g_volumes.count; i++) {
        found |= g_volumes.total[i] == bytes;
    }
    ReleaseSRWLockExclusive(&g_volumes.lock);
    return found;
}

// 1,023,545,307,136 -> 1 TB
double SnapCapacity(double bytes) {
    static const double kSizes[] = {8,    16,   32,   60,   64,   120,  128,
                                    160,  240,  250,  256,  320,  480,  500,
                                    512,  640,  750,  800,  960,  1000, 1500,
                                    1920, 2000, 2500, 3000, 3840, 4000, 5000,
                                    6000, 8000, 10000};
    double gb = bytes / 1e9, best = 0, bestErr = .04;
    for (double s : kSizes) {
        double err = std::fabs(gb - s) / s;
        if (err < bestErr) {
            bestErr = err;
            best = s;
        }
    }
    if (!best && gb > 10000) {
        double tb = std::round(gb / 1000);
        if (std::fabs(gb / 1000 - tb) / tb < .025) {
            best = tb * 1000;
        }
    }
    return best ? best * 1e9 : bytes;
}

HMODULE g_propsys;

using StrFormatByteSizeEx_t = HRESULT(WINAPI*)(ULONGLONG, int, PWSTR, UINT);
StrFormatByteSizeEx_t StrFormatByteSizeEx_Orig;

// Set while the units are read, in case the original calls a hooked function.
thread_local bool t_readingUnits;

// "%s MB" and so on, taken from what Windows itself writes, so that it's in the
// right language. unit: 0 bytes, 1 KB, ...
PCWSTR UnitFormat(int unit) {
    static const auto formats = [] {
        static const PCWSTR kEnglish[] = {L"bytes", L"KB", L"MB", L"GB",
                                          L"TB",    L"PB", L"EB"};
        std::vector<std::wstring> r;
        t_readingUnits = true;
        for (int i = 0; i < 7; i++) {
            std::wstring format = std::wstring(L"%s ") + kEnglish[i];
            WCHAR s[64];
            if (StrFormatByteSizeEx_Orig &&
                SUCCEEDED(StrFormatByteSizeEx_Orig(
                    5ull << (10 * i),
                    SFBS_FLAGS_TRUNCATE_UNDISPLAYED_DECIMAL_DIGITS, s,
                    ARRAYSIZE(s)))) {
                std::wstring text = s;
                size_t a = text.find_first_of(L"0123456789");
                size_t b = text.find_last_of(L"0123456789");
                if (a != text.npos && text.find(L'%') == text.npos) {
                    format = text.replace(a, b - a + 1, L"%s");
                }
            }
            r.push_back(format);
        }
        t_readingUnits = false;
        return r;
    }();
    return formats[unit].c_str();
}

void FormatDecimal(double bytes, PWSTR out, size_t cch) {
    int u = 0;
    while (bytes >= 999.5 && u < 6) {
        bytes /= 1000;
        u++;
    }
    int dec = u == 0 || bytes >= 99.95 ? 0 : bytes >= 9.995 ? 1 : 2;
    WCHAR num[32];
    swprintf(num, ARRAYSIZE(num), L"%.*f", dec, bytes);
    if (PWSTR dot = wcschr(num, L'.')) {
        PWSTR end = num + wcslen(num);
        while (end[-1] == L'0') {
            *--end = 0;
        }
        if (end[-1] == L'.') {
            end[-1] = 0;
        } else {
            WCHAR sep[4] = L".";
            GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SDECIMAL, sep, 4);
            *dot = sep[0];
        }
    }
    _snwprintf_s(out, cch, _TRUNCATE, UnitFormat(u), num);
}

bool IsMemorySize(ULONGLONG bytes) {
    // RAM sizes are binary
    static ULONGLONG phys, installed;
    if (!phys) {
        MEMORYSTATUSEX ms{sizeof(ms)};
        GlobalMemoryStatusEx(&ms);
        ULONGLONG kb = 0;
        GetPhysicallyInstalledSystemMemory(&kb);
        installed = kb * 1024;
        phys = ms.ullTotalPhys;
    }
    return bytes == phys || bytes == installed;
}

bool FormatSize(ULONGLONG bytes, PWSTR out, size_t cch) {
    if (!out || !cch || t_readingUnits || (LONGLONG)bytes < 0 ||
        IsMemorySize(bytes)) {
        return false;
    }
    double v = (double)bytes;
    if (g_cfg.snapDrives && IsDriveCapacity(bytes)) {
        v = SnapCapacity(v);
    }
    FormatDecimal(v, out, cch);
    return true;
}

void FormatKB(ULONGLONG bytes, PWSTR out, size_t cch) {
    WCHAR raw[32], num[48];
    swprintf(raw, ARRAYSIZE(raw), L"%llu", (bytes + 999) / 1000);
    WCHAR sep[8] = L",", dot[8] = L".";
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_STHOUSAND, sep, 8);
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SDECIMAL, dot, 8);
    NUMBERFMTW nf{0, 0, 3, dot, sep, 1};
    if (!GetNumberFormatEx(LOCALE_NAME_USER_DEFAULT, 0, raw, &nf, num,
                           ARRAYSIZE(num))) {
        wcscpy_s(num, raw);
    }
    _snwprintf_s(out, cch, _TRUNCATE, UnitFormat(1), num);
}

using StrFormatByteSizeW_t = PWSTR(WINAPI*)(LONGLONG, PWSTR, UINT);
StrFormatByteSizeW_t StrFormatByteSizeW_Orig;
PWSTR WINAPI StrFormatByteSizeW_Hook(LONGLONG v, PWSTR buf, UINT cch) {
    return FormatSize(v, buf, cch) ? buf : StrFormatByteSizeW_Orig(v, buf, cch);
}

StrFormatByteSizeW_t StrFormatKBSizeW_Orig;
PWSTR WINAPI StrFormatKBSizeW_Hook(LONGLONG v, PWSTR buf, UINT cch) {
    if (v < 0 || !buf || !cch) {
        return StrFormatKBSizeW_Orig(v, buf, cch);
    }
    FormatKB(v, buf, cch);
    return buf;
}

HRESULT WINAPI StrFormatByteSizeEx_Hook(ULONGLONG v, int flags, PWSTR buf,
                                        UINT cch) {
    return FormatSize(v, buf, cch) ? S_OK
                                   : StrFormatByteSizeEx_Orig(v, flags, buf,
                                                              cch);
}

using PSStrFormat_t = void*(WINAPI*)(ULONGLONG, PWSTR, DWORD);
PSStrFormat_t PSStrFormatByteSizeW_Orig;
void* WINAPI PSStrFormatByteSizeW_Hook(ULONGLONG v, PWSTR buf, DWORD cch) {
    void* r = PSStrFormatByteSizeW_Orig(v, buf, cch);
    FormatSize(v, buf, cch);
    return r;
}

PSStrFormat_t PSStrFormatKBSizeW_Orig;
void* WINAPI PSStrFormatKBSizeW_Hook(ULONGLONG v, PWSTR buf, DWORD cch) {
    void* r = PSStrFormatKBSizeW_Orig(v, buf, cch);
    if (buf && cch && (LONGLONG)v >= 0) {
        FormatKB(v, buf, cch);
    }
    return r;
}

// Disk Management formats sizes itself, so its text is changed while drawing.
// DrawText can end up in ExtTextOut, only convert once.
thread_local int t_converted;

struct ConvertedScope {
    ConvertedScope() { t_converted++; }
    ~ConvertedScope() { t_converted--; }
};

bool RewriteDiskText(PCWSTR s, int len, std::wstring& out) {
    static bool loaded;
    if (!g_isMmc || t_converted || !g_cfg.sizes || !s || len < 4 || len > 64) {
        return false;
    }
    if (!loaded && !(loaded = GetModuleHandleW(L"dmdskmgr.dll"))) {
        return false;
    }
    if (s[0] < L'0' || s[0] > L'9') {
        return false;
    }
    int i = 0;
    double value = 0, scale = 0;
    for (; i < len; i++) {
        WCHAR c = s[i];
        if (c >= L'0' && c <= L'9') {
            value = value * 10 + (c - L'0');
            scale *= 10;
        } else if ((c == L'.' || c == L',') && !scale) {
            scale = 1;
        } else {
            break;
        }
    }
    while (i < len && (s[i] == L' ' || s[i] == 0xA0)) {
        i++;
    }
    if (i + 2 > len || s[i + 1] != L'B' ||
        (i + 2 < len && s[i + 2] != L' ' && s[i + 2] != 0)) {
        return false;
    }
    double mul = s[i] == L'M'   ? 1048576.
                 : s[i] == L'G' ? 1073741824.
                 : s[i] == L'T' ? 1099511627776.
                                : 0;
    if (!mul) {
        return false;
    }
    double bytes = value / (scale ? scale : 1) * mul;
    if (g_cfg.snapDrives && bytes > 1e11) {
        double snapped = SnapCapacity(bytes);
        ULONGLONG total = 0;
        AcquireSRWLockShared(&g_volumes.lock);
        int count = g_volumes.count;
        ReleaseSRWLockShared(&g_volumes.lock);
        if (!count) {
            IsDriveCapacity(2000000000ull);  // Fills the volume list.
        }
        AcquireSRWLockShared(&g_volumes.lock);
        for (int v = 0; v < g_volumes.count; v++) {
            double t = (double)g_volumes.total[v];
            if (std::fabs(t - bytes) / t < .002) {
                total = g_volumes.total[v];
            }
        }
        ReleaseSRWLockShared(&g_volumes.lock);
        if (total) {
            bytes = snapped;
        }
    }
    WCHAR num[48];
    FormatDecimal(bytes, num, ARRAYSIZE(num));
    out = num;
    out.append(s + i + 2, len - i - 2);
    return true;
}

// Theme classes

enum ThemeClass : BYTE {
    T_Unknown,
    T_Other,
    T_Skip,
    T_Button,
    T_Combo,
    T_Edit,
    T_Header,
    T_Tab,
    T_Status,
    T_Rebar,
    T_Toolbar,
    T_Progress,
    T_Trackbar,
    T_Spin,
    T_ScrollBar,
    T_TreeView,
    T_ListView,
    T_Tooltip,
    T_Menu,
    T_TaskDialog,
    T_Wizard,
    T_ControlPanel,
};

struct ClassName {
    PCWSTR name;
    ThemeClass id;
};

constexpr ClassName kClasses[] = {
    {L"Button", T_Button},         {L"Combobox", T_Combo},
    {L"Edit", T_Edit},             {L"Header", T_Header},
    {L"Tab", T_Tab},               {L"Status", T_Status},
    {L"Rebar", T_Rebar},           {L"Toolbar", T_Toolbar},
    {L"Progress", T_Progress},     {L"Trackbar", T_Trackbar},
    {L"Spin", T_Spin},             {L"ScrollBar", T_ScrollBar},
    {L"TreeView", T_TreeView},     {L"ListView", T_ListView},
    {L"Tooltip", T_Tooltip},       {L"Menu", T_Menu},
    {L"TaskDialog", T_TaskDialog}, {L"AeroWizard", T_Wizard},
    {L"ControlPanel", T_ControlPanel},
    {L"Window", T_Skip},           {L"CompositedWindow", T_Skip},
    {L"DWMWindow", T_Skip},        {L"TaskBand", T_Skip},
    {L"TaskBar", T_Skip},          {L"TrayNotify", T_Skip},
    {L"StartPanel", T_Skip},       {L"AltTab", T_Skip},
};

using GetThemeClass_t = HRESULT(WINAPI*)(HTHEME, PWSTR, int);
GetThemeClass_t g_getThemeClass;

std::atomic<uint64_t> g_classCache[64];

std::atomic<uint64_t>& CacheSlot(HTHEME h) {
    auto v = (uintptr_t)h;
    return g_classCache[(v ^ v >> 6 ^ v >> 16) & 63];
}

ThemeClass ClassOf(HTHEME h) {
    if (!h) {
        return T_Skip;
    }
    auto& slot = CacheSlot(h);
    uint64_t v = slot.load(std::memory_order_relaxed);
    uint64_t tag = (uint64_t)(uintptr_t)h << 8;
    if ((v & ~0xFFull) == tag && (v & 0xFF)) {
        return (ThemeClass)(v & 0xFF);
    }
    WCHAR name[128] = L"";
    ThemeClass id = T_Other;
    if (!g_getThemeClass || FAILED(g_getThemeClass(h, name, 128))) {
        return T_Skip;
    }
    PCWSTR base = name;
    if (PCWSTR sep = wcsstr(name, L"::")) {
        base = sep + 2;
    }
    for (const ClassName& c : kClasses) {
        if (!_wcsicmp(base, c.name)) {
            id = c.id;
            break;
        }
    }
    slot.store(tag | id, std::memory_order_relaxed);
    return id;
}

decltype(&CloseThemeData) CloseThemeData_Orig = CloseThemeData;
HRESULT WINAPI CloseThemeData_Hook(HTHEME h) {
    CacheSlot(h).store(0, std::memory_order_relaxed);
    return CloseThemeData_Orig(h);
}

// Theme painters

// uxtheme draws text through a black on white mask, which has to stay as is.
thread_local int t_themeText;
struct ThemeTextScope {
    ThemeTextScope() { t_themeText++; }
    ~ThemeTextScope() { t_themeText--; }
};

decltype(&DrawThemeBackground) DrawThemeBackground_Orig = DrawThemeBackground;
decltype(&DrawThemeBackgroundEx) DrawThemeBackgroundEx_Orig =
    DrawThemeBackgroundEx;

int Scale(HDC dc, int v) {
    return MulDiv(v, GetDeviceCaps(dc, LOGPIXELSY), 96);
}

int Radius(HDC dc) {
    return Scale(dc, g_cfg.radius);
}

struct BoxColors {
    COLORREF fill, line, mark;
};

BoxColors CheckColors(int state, bool on) {
    const Palette& p = g_pal;
    // state: 1 normal, 2 hot, 3 pressed, 4 disabled
    if (state == 4) {
        return {p.bg, p.soft, p.dim};
    }
    if (on) {
        COLORREF f = state == 2   ? Mix(p.accent, RGB(255, 255, 255), 40)
                     : state == 3 ? Mix(p.accent, p.bg, 50)
                                  : p.accent;
        return {f, f, p.onAccent};
    }
    COLORREF line = Mix(p.border, p.text, state >= 2 ? 130 : 80);
    return {state == 3   ? p.ctrlDown
            : state == 2 ? p.ctrlHot
                         : p.surface,
            line, p.text};
}

void PaintButtonFace(HDC dc, const RECT& rc, int state) {
    const Palette& p = g_pal;
    COLORREF fill = p.ctrl, line = p.border;
    switch (state) {
        case PBS_HOT:
            fill = p.ctrlHot;
            line = Mix(p.border, p.text, 50);
            break;
        case PBS_PRESSED:
            fill = p.ctrlDown;
            line = p.border;
            break;
        case PBS_DISABLED:
            fill = Mix(p.bg, p.ctrl, 100);
            line = p.soft;
            break;
        case PBS_DEFAULTED:
        case PBS_DEFAULTED_ANIMATING:
            line = p.accent;
            break;
    }
    RoundBox(dc, rc, Radius(dc), fill, line);
}

void PaintListItem(HDC dc, const RECT& rc, int state) {
    const Palette& p = g_pal;
    COLORREF c;
    switch (state) {
        case LISS_HOT:
            c = p.hover;
            break;
        case LISS_SELECTED:
            c = p.select;
            break;
        case LISS_SELECTEDNOTFOCUS:
            c = p.selectIdle;
            break;
        case LISS_HOTSELECTED:
            c = Mix(p.select, RGB(255, 255, 255), 24);
            break;
        default:
            return;
    }
    Fill(dc, rc, c);
}

void PaintBorderBox(HDC dc, const RECT& rc, int state, bool fill) {
    // state: 1 normal, 2 hot, 3 focused, 4 disabled
    const Palette& p = g_pal;
    COLORREF line = state == 3   ? p.accent
                    : state == 2 ? Mix(p.border, p.text, 70)
                    : state == 4 ? p.soft
                                 : p.border;
    if (fill) {
        Fill(dc, rc, state == 4 ? p.bg : p.surface);
    }
    Frame(dc, rc, line);
    if (rc.right - rc.left > 4 && rc.bottom - rc.top > 4 && !fill) {
        RECT in{rc.left + 1, rc.top + 1, rc.right - 1, rc.bottom - 1};
        Frame(dc, in, state == 4 ? p.bg : p.surface);
    }
}

// For parts without a painter: draw the original and remap light pixels.
bool PaintRemapped(HTHEME h, HDC dc, int part, int state, const RECT& rc) {
    int w = rc.right - rc.left, hgt = rc.bottom - rc.top;
    if (w <= 0 || hgt <= 0 || w > 4096 || hgt > 4096 ||
        (LONGLONG)w * hgt > 3000000) {
        return false;
    }
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -hgt, 1, 32, BI_RGB};
    DWORD* bits;
    HBITMAP bmp =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, (void**)&bits, 0, 0);
    if (!bmp) {
        return false;
    }
    HDC mem = CreateCompatibleDC(dc);
    HGDIOBJ old = SelectObject(mem, bmp);
    RECT local{0, 0, w, hgt};
    bool ok =
        SUCCEEDED(DrawThemeBackground_Orig(h, mem, part, state, &local, 0));
    if (ok) {
        GdiFlush();
        size_t n = (size_t)w * hgt, seen = 0;
        ULONGLONG sumL = 0, sumA = 0;
        for (size_t i = 0; i < n; i++) {
            DWORD px = bits[i];
            if (!px) {
                continue;
            }
            int a = px >> 24;
            if (!a) {
                a = 255;  // GDI leaves alpha at 0
                bits[i] = px |= 0xFF000000;
            }
            int r = std::min(255, (int)((px >> 16 & 255) * 255 / a));
            int g = std::min(255, (int)((px >> 8 & 255) * 255 / a));
            int b = std::min(255, (int)((px & 255) * 255 / a));
            sumL += (ULONGLONG)Luma(RGB(r, g, b)) * a;
            sumA += a;
            seen++;
        }
        // Dark glyph
        bool glyph = seen && sumL / sumA < 128 && seen * 5 < n * 3;
        COLORREF last = 1, lastOut = 0;
        for (size_t i = 0; i < n; i++) {
            DWORD px = bits[i];
            int a = px >> 24;
            if (!a) {
                continue;
            }
            COLORREF c = RGB(std::min(255, (int)((px >> 16 & 255) * 255 / a)),
                             std::min(255, (int)((px >> 8 & 255) * 255 / a)),
                             std::min(255, (int)((px & 255) * 255 / a)));
            if (c != last) {
                last = c;
                lastOut = glyph ? MapText(c) : MapFill(c);
            }
            bits[i] = (DWORD)a << 24 | GetRValue(lastOut) * a / 255 << 16 |
                      GetGValue(lastOut) * a / 255 << 8 |
                      GetBValue(lastOut) * a / 255;
        }
        GdiAlphaBlend(dc, rc.left, rc.top, w, hgt, mem, 0, 0, w, hgt, kBlend);
    }
    SelectObject(mem, old);
    DeleteDC(mem);
    DeleteObject_Orig(bmp);
    return ok;
}

// Returns false to let the original part draw.
bool PaintPart(HTHEME h, ThemeClass cls, HDC dc, int part, int state,
               const RECT& rc) {
    const Palette& p = g_pal;
    int w = rc.right - rc.left, hgt = rc.bottom - rc.top;
    int side = std::min(w, hgt);
    switch (cls) {
        case T_Button:
            switch (part) {
                case BP_PUSHBUTTON:
                case 11:  // BP_PUSHBUTTONDROPDOWN
                    PaintButtonFace(dc, rc, state);
                    return true;
                case BP_CHECKBOX: {
                    int kind = state <= 4    ? 0
                               : state <= 8  ? 1
                               : state <= 12 ? 2
                                             : (state <= 16 ? 1 : 0);
                    BoxColors c = CheckColors((state - 1) % 4 + 1, kind != 0);
                    DrawShape(dc, rc, S_Check, side, kind, c.fill, c.line,
                              c.mark);
                    return true;
                }
                case BP_RADIOBUTTON: {
                    bool on = state > 4;
                    BoxColors c = CheckColors((state - 1) % 4 + 1, on);
                    DrawShape(dc, rc, S_Radio, side, on, c.fill, c.line,
                              c.mark);
                    return true;
                }
                case BP_GROUPBOX:
                    RoundBox(dc, rc, Radius(dc), p.bg, p.soft);
                    return true;
                case BP_COMMANDLINK:
                    if (state == CMDLS_HOT || state == CMDLS_PRESSED ||
                        state == CMDLS_DEFAULTED ||
                        state == CMDLS_DEFAULTED_ANIMATING) {
                        RoundBox(dc, rc, Radius(dc),
                                 state == CMDLS_HOT       ? p.ctrl
                                 : state == CMDLS_PRESSED ? p.ctrlDown
                                                          : p.surface,
                                 state >= CMDLS_DEFAULTED ? p.accent
                                                          : p.border);
                    }
                    return true;
                case BP_USERBUTTON:
                    return true;
            }
            return false;

        case T_Combo:
            switch (part) {
                case CP_READONLY:
                    PaintButtonFace(dc, rc, state);
                    return true;
                case CP_BORDER:
                    PaintBorderBox(dc, rc, state, true);
                    return true;
                case CP_BACKGROUND:
                    Fill(dc, rc, p.surface);
                    return true;
                case CP_TRANSPARENTBACKGROUND:
                    return true;
                case CP_DROPDOWNBUTTON:
                case CP_DROPDOWNBUTTONRIGHT:
                case CP_DROPDOWNBUTTONLEFT:
                    if (part == CP_DROPDOWNBUTTON && (state == 2 || state == 3)) {
                        RECT in{rc.left, rc.top + 1, rc.right - 1,
                                rc.bottom - 1};
                        Fill(dc, in, state == 2 ? p.ctrlHot : p.ctrlDown);
                    }
                    DrawShape(dc, rc, S_Chevron, std::min(Scale(dc, 13), side),
                              0, 0, 0, state == 4 ? p.border : p.text);
                    return true;
            }
            return false;

        case T_Edit:
            switch (part) {
                case EP_BACKGROUND:
                    Fill(dc, rc, state == EBS_DISABLED ? p.bg : p.surface);
                    return true;
                case EP_BACKGROUNDWITHBORDER:
                    PaintBorderBox(dc, rc, state, true);
                    return true;
                case EP_EDITBORDER_NOSCROLL:
                case EP_EDITBORDER_HSCROLL:
                case EP_EDITBORDER_VSCROLL:
                case EP_EDITBORDER_HVSCROLL:
                    PaintBorderBox(dc, rc, state, false);
                    return true;
                case EP_EDITTEXT:
                    // States: 1 normal 2 hot 3 selected 4 disabled 5 focused
                    // 6 readonly 7 assist
                    PaintBorderBox(dc, rc,
                                   state == ETS_FOCUSED    ? 3
                                   : state == ETS_HOT      ? 2
                                   : state == ETS_DISABLED ? 4
                                                           : 1,
                                   true);
                    return true;
            }
            return false;

        case T_Header:
            switch (part) {
                case 0:
                    Fill(dc, rc, p.surface);
                    return true;
                case HP_HEADERITEM:
                case HP_HEADERITEMLEFT:
                case HP_HEADERITEMRIGHT: {
                    int s = (state - 1) % 3;
                    Fill(dc, rc, s == 1   ? p.ctrlHot
                                 : s == 2 ? p.ctrlDown
                                          : p.surface);
                    Fill(dc, {rc.right - 1, rc.top + 3, rc.right,
                              rc.bottom - 3}, p.border);
                    Fill(dc, {rc.left, rc.bottom - 1, rc.right, rc.bottom},
                         p.soft);
                    return true;
                }
                case HP_HEADERSORTARROW:
                    DrawShape(dc, rc, S_Chevron, Scale(dc, 9),
                              state == HSAS_SORTEDUP, 0, 0, p.dim);
                    return true;
                case HP_HEADERDROPDOWN:
                case HP_HEADERDROPDOWNFILTER:
                    if (state >= 2) {
                        Fill(dc, rc, p.ctrlHot);
                    }
                    DrawShape(dc, rc, S_Chevron, Scale(dc, 11), 0, 0, 0,
                              p.text);
                    return true;
            }
            return false;

        case T_Tab:
            if (part >= TABP_TABITEM && part <= TABP_TOPTABITEMBOTHEDGE) {
                bool sel = state == TIS_SELECTED || state == TIS_FOCUSED;
                RECT r = rc;
                COLORREF fill = sel                    ? p.bg
                                : state == TIS_HOT     ? p.ctrlHot
                                                       : p.surface;
                Fill(dc, r, fill);
                Fill(dc, {r.left, r.top, r.right, r.top + 1}, p.soft);
                Fill(dc, {r.left, r.top, r.left + 1, r.bottom}, p.soft);
                Fill(dc, {r.right - 1, r.top, r.right, r.bottom}, p.soft);
                if (sel) {
                    Fill(dc, {r.left, r.top, r.right, r.top + Scale(dc, 2)},
                         p.accent);
                } else {
                    Fill(dc, {r.left, r.bottom - 1, r.right, r.bottom},
                         p.soft);
                }
                return true;
            }
            if (part == TABP_PANE) {
                Fill(dc, rc, p.bg);
                Frame(dc, rc, p.soft);
                return true;
            }
            if (part == TABP_BODY || part == TABP_AEROWIZARDBODY) {
                Fill(dc, rc, p.bg);
                return true;
            }
            return false;

        case T_Status:
            if (part == 0) {
                Fill(dc, rc, p.bg);
                Fill(dc, {rc.left, rc.top, rc.right, rc.top + 1}, p.soft);
            } else if (part == SP_PANE) {
                Fill(dc, {rc.right - 1, rc.top + 3, rc.right, rc.bottom - 3},
                     p.soft);
            } else if (part == SP_GRIPPER) {
                int d = std::max(1, Scale(dc, 2));
                for (int i = 0; i < 3; i++) {
                    for (int j = 0; j <= i; j++) {
                        int x = rc.right - (j + 1) * d * 2;
                        int y = rc.bottom - (3 - i) * d * 2;
                        Fill(dc, {x, y, x + d, y + d}, p.border);
                    }
                }
            }
            return true;

        case T_Rebar:
            switch (part) {
                case 0:
                case RP_BACKGROUND:
                    Fill(dc, rc, p.bg);
                    return true;
                case RP_BAND:
                    return true;
                case RP_GRIPPER:
                    Fill(dc, {rc.left + 1, rc.top + 3, rc.left + 2,
                              rc.bottom - 3}, p.border);
                    return true;
                case RP_GRIPPERVERT:
                    Fill(dc, {rc.left + 3, rc.top + 1, rc.right - 3,
                              rc.top + 2}, p.border);
                    return true;
                case RP_CHEVRON:
                case RP_CHEVRONVERT:
                    if (state >= 2) {
                        Fill(dc, rc, p.ctrlHot);
                    }
                    DrawShape(dc, rc, S_Chevron, Scale(dc, 11), 3, 0, 0,
                              p.text);
                    return true;
                case RP_SPLITTER:
                case RP_SPLITTERVERT:
                    Fill(dc, rc, p.soft);
                    return true;
            }
            return false;

        case T_Toolbar:
            switch (part) {
                case 0:
                    return true;
                case TP_BUTTON:
                case TP_DROPDOWNBUTTON:
                case TP_SPLITBUTTON:
                case TP_SPLITBUTTONDROPDOWN:
                    if (state == TS_HOT || state == TS_HOTCHECKED) {
                        RoundBox(dc, rc, Radius(dc), p.ctrlHot, p.border);
                    } else if (state == TS_PRESSED || state == TS_CHECKED) {
                        RoundBox(dc, rc, Radius(dc), p.ctrl, p.border);
                    }
                    if (part == TP_SPLITBUTTONDROPDOWN) {
                        DrawShape(dc, rc, S_Chevron, Scale(dc, 9), 0, 0, 0,
                                  state == TS_DISABLED ? p.border : p.text);
                    }
                    return true;
                case TP_SEPARATOR: {
                    int x = (rc.left + rc.right) / 2;
                    Fill(dc, {x, rc.top + 2, x + 1, rc.bottom - 2}, p.border);
                    return true;
                }
                case TP_SEPARATORVERT: {
                    int y = (rc.top + rc.bottom) / 2;
                    Fill(dc, {rc.left + 2, y, rc.right - 2, y + 1}, p.border);
                    return true;
                }
            }
            return false;

        case T_Progress:
            switch (part) {
                case PP_BAR:
                case PP_BARVERT:
                case PP_TRANSPARENTBAR:
                case PP_TRANSPARENTBARVERT:
                    RoundBox(dc, rc, std::min(Radius(dc), 3), p.ctrl, p.soft);
                    return true;
                case PP_CHUNK:
                case PP_CHUNKVERT:
                case PP_FILL:
                case PP_FILLVERT: {
                    // 1 normal, 2 error, 3 paused, 4 partial
                    COLORREF c = state == 2   ? Hex(0xE5484D)
                                 : state == 3 ? Hex(0xE2B93B)
                                              : p.accent;
                    Fill(dc, rc, c);
                    return true;
                }
                case PP_PULSEOVERLAY:
                case PP_MOVEOVERLAY:
                case PP_PULSEOVERLAYVERT:
                case PP_MOVEOVERLAYVERT:
                    return true;
            }
            return false;

        case T_Trackbar:
            switch (part) {
                case TKP_TRACK:
                case TKP_TRACKVERT:
                    RoundBox(dc, rc, 2, p.border, p.border);
                    return true;
                case TKP_THUMB:
                case TKP_THUMBBOTTOM:
                case TKP_THUMBTOP:
                case TKP_THUMBVERT:
                case TKP_THUMBLEFT:
                case TKP_THUMBRIGHT: {
                    COLORREF c = state == TUS_DISABLED ? p.border
                                 : state == TUS_HOT
                                     ? Mix(p.accent, RGB(255, 255, 255), 60)
                                     : p.accent;
                    RoundBox(dc, rc, side / 2, c, c);
                    return true;
                }
                case TKP_TICS:
                case TKP_TICSVERT:
                    Fill(dc, rc, p.border);
                    return true;
            }
            return false;

        case T_Spin: {
            Fill(dc, rc, state == UPS_HOT || state == UPS_PRESSED ? p.ctrlHot
                                                                  : p.ctrl);
            Frame(dc, rc, p.border);
            int dir = part == SPNP_UP       ? 1
                      : part == SPNP_DOWN   ? 0
                      : part == SPNP_UPHORZ ? 3
                                            : 2;
            DrawShape(dc, rc, S_Chevron, std::min(Scale(dc, 9), side + 2), dir,
                      0, 0, state == UPS_DISABLED ? p.border : p.text);
            return true;
        }

        case T_ScrollBar:
            switch (part) {
                case SBP_ARROWBTN: {
                    static const BYTE kDir[] = {1, 0, 2, 3};
                    int dir = state <= 16 ? (state - 1) / 4 : state - 17;
                    int s = state <= 16 ? (state - 1) % 4 : 0;
                    Fill(dc, rc, s == 1   ? p.ctrlHot
                                 : s == 2 ? p.border
                                          : p.bg);
                    DrawShape(dc, rc, S_Chevron, std::min(Scale(dc, 11), side),
                              kDir[dir & 3], 0, 0, s == 3 ? p.border : p.dim);
                    return true;
                }
                case SBP_THUMBBTNHORZ:
                case SBP_THUMBBTNVERT:
                    Fill(dc, rc, p.bg);
                    if (state != SCRBS_DISABLED) {
                        RECT in = rc;
                        InflateRect(&in, part == SBP_THUMBBTNVERT ? -2 : 0,
                                    part == SBP_THUMBBTNVERT ? 0 : -2);
                        COLORREF c =
                            Mix(p.border, p.text,
                                state == SCRBS_PRESSED ? 110
                                : state == SCRBS_HOT   ? 70
                                                       : 20);
                        RoundBox(dc, in, Radius(dc), c, c);
                    }
                    return true;
                case SBP_GRIPPERHORZ:
                case SBP_GRIPPERVERT:
                    return true;
                default:
                    Fill(dc, rc, p.bg);
                    return true;
            }

        case T_TreeView:
            switch (part) {
                case TVP_TREEITEM:
                    PaintListItem(dc, rc, state);
                    return true;
                case TVP_GLYPH:
                case TVP_HOTGLYPH:
                    DrawShape(dc, rc, S_Chevron, std::min(Scale(dc, 11), side),
                              state == GLPS_CLOSED ? 3 : 0, 0, 0,
                              part == TVP_HOTGLYPH ? p.accent : p.dim);
                    return true;
            }
            return false;

        case T_ListView:
            switch (part) {
                case LVP_LISTITEM:
                    PaintListItem(dc, rc, state);
                    return true;
                case LVP_GROUPHEADERLINE: {
                    int y = (rc.top + rc.bottom) / 2;
                    Fill(dc, {rc.left, y, rc.right, y + 1}, p.border);
                    return true;
                }
                case LVP_EXPANDBUTTON:
                case LVP_COLLAPSEBUTTON:
                    DrawShape(dc, rc, S_Chevron, std::min(Scale(dc, 13), side),
                              part == LVP_COLLAPSEBUTTON, 0, 0,
                              state == 2 ? p.text : p.dim);
                    return true;
                case LVP_GROUPHEADER:
                    return true;
            }
            return false;

        case T_Tooltip:
            if (part == TTP_STANDARD || part == TTP_BALLOON) {
                Fill(dc, rc, p.ctrl);
                Frame(dc, rc, p.border);
                return true;
            }
            return false;

        case T_Menu:
            switch (part) {
                case MENU_BARBACKGROUND:
                    Fill(dc, rc, p.bg);
                    return true;
                case MENU_BARITEM:
                    if (state == MBI_HOT || state == MBI_PUSHED) {
                        Fill(dc, rc, p.ctrlHot);
                    }
                    return true;
                case MENU_POPUPBACKGROUND:
                case MENU_POPUPGUTTER:
                    Fill(dc, rc, p.ctrl);
                    return true;
                case MENU_POPUPBORDERS:
                    Fill(dc, rc, p.ctrl);
                    Frame(dc, rc, p.border);
                    return true;
                case MENU_POPUPITEM:
                    // Clears the old highlight
                    Fill(dc, rc, state == MPI_HOT ? p.ctrlHot : p.ctrl);
                    return true;
                case MENU_POPUPSEPARATOR: {
                    int y = (rc.top + rc.bottom) / 2;
                    Fill(dc, {rc.left, y, rc.right, y + 1}, p.border);
                    return true;
                }
                case MENU_POPUPSUBMENU:
                    DrawShape(dc, rc, S_Chevron, Scale(dc, 11), 3, 0, 0,
                              p.text);
                    return true;
                case MENU_POPUPCHECKBACKGROUND:
                    return true;
                case MENU_POPUPCHECK:
                    if (state <= MC_CHECKMARKDISABLED) {
                        DrawShape(dc, rc, S_Check, side, 1, p.ctrl, p.ctrl,
                                  state == MC_CHECKMARKDISABLED ? p.dim
                                                                : p.text);
                    } else {
                        DrawShape(dc, rc, S_Disc, side / 3, 0, p.text, p.text,
                                  0);
                    }
                    return true;
            }
            return false;

        case T_TaskDialog:
            switch (part) {
                case TDLG_PRIMARYPANEL:
                    Fill(dc, rc, p.surface);
                    return true;
                case TDLG_SECONDARYPANEL:
                case TDLG_FOOTNOTEPANE:
                    Fill(dc, rc, p.bg);
                    return true;
                case TDLG_FOOTNOTESEPARATOR:
                    Fill(dc, rc, p.soft);
                    return true;
            }
            return PaintRemapped(h, dc, part, state, rc);

        case T_Wizard:
            switch (part) {
                case AW_TITLEBAR:
                case AW_HEADERAREA:
                case AW_CONTENTAREA:
                    Fill(dc, rc, p.bg);
                    return true;
                case AW_COMMANDAREA:
                    Fill(dc, rc, p.surface);
                    return true;
            }
            return PaintRemapped(h, dc, part, state, rc);

        case T_ControlPanel:
            switch (part) {
                case CPANEL_NAVIGATIONPANE:
                case CPANEL_LARGECOMMANDAREA:
                case CPANEL_SMALLCOMMANDAREA:
                case CPANEL_BANNERAREA:
                    Fill(dc, rc, p.bg);
                    return true;
                case CPANEL_CONTENTPANE:
                    Fill(dc, rc, p.surface);
                    return true;
                case CPANEL_NAVIGATIONPANELINE:
                case CPANEL_CONTENTPANELINE:
                    Fill(dc, rc, p.soft);
                    return true;
            }
            return PaintRemapped(h, dc, part, state, rc);

        case T_Other:
            return PaintRemapped(h, dc, part, state, rc);

        default:
            return false;
    }
}

bool PaintClipped(HTHEME h, HDC dc, int part, int state, const RECT* rc,
                  const RECT* clip) {
    if (!rc || !Active()) {
        return false;
    }
    ThemeClass cls = ClassOf(h);
    if (cls == T_Skip || !IsScreenDC(dc)) {
        return false;
    }
    RECT isect;
    if (clip && (!IntersectRect(&isect, rc, clip))) {
        return true;
    }
    int saved = 0;
    if (clip && !EqualRect(&isect, rc)) {
        saved = SaveDC(dc);
        IntersectClipRect(dc, clip->left, clip->top, clip->right,
                          clip->bottom);
    }
    bool done = PaintPart(h, cls, dc, part, state, *rc);
    if (saved) {
        RestoreDC(dc, saved);
    }
    return done;
}

HRESULT WINAPI DrawThemeBackground_Hook(HTHEME h, HDC dc, int part, int state,
                                        LPCRECT rc, LPCRECT clip) {
    if (PaintClipped(h, dc, part, state, rc, clip)) {
        return S_OK;
    }
    return DrawThemeBackground_Orig(h, dc, part, state, rc, clip);
}

HRESULT WINAPI DrawThemeBackgroundEx_Hook(HTHEME h, HDC dc, int part,
                                          int state, LPCRECT rc,
                                          const DTBGOPTS* opts) {
    const RECT* clip =
        opts && (opts->dwFlags & DTBG_CLIPRECT) ? &opts->rcClip : nullptr;
    if (PaintClipped(h, dc, part, state, rc, clip)) {
        return S_OK;
    }
    return DrawThemeBackgroundEx_Orig(h, dc, part, state, rc, opts);
}

decltype(&IsThemeBackgroundPartiallyTransparent) IsPartTransparent_Orig =
    IsThemeBackgroundPartiallyTransparent;
BOOL WINAPI IsPartTransparent_Hook(HTHEME h, int part, int state) {
    if (Active()) {
        // Needed for rounded corners
        ThemeClass c = ClassOf(h);
        if (c == T_Button || c == T_Combo || c == T_Toolbar ||
            c == T_Trackbar || c == T_Progress) {
            return TRUE;
        }
    }
    return IsPartTransparent_Orig(h, part, state);
}

decltype(&GetThemeColor) GetThemeColor_Orig = GetThemeColor;
HRESULT WINAPI GetThemeColor_Hook(HTHEME h, int part, int state, int prop,
                                  COLORREF* out) {
    HRESULT hr = GetThemeColor_Orig(h, part, state, prop, out);
    if (SUCCEEDED(hr) && out && Active() && ClassOf(h) != T_Skip) {
        switch (prop) {
            case TMT_TEXTCOLOR:
            case TMT_HEADING1TEXTCOLOR:
            case TMT_HEADING2TEXTCOLOR:
            case TMT_BODYTEXTCOLOR:
                *out = MapText(*out);
                break;
            case TMT_FILLCOLOR:
            case TMT_BORDERCOLOR:
            case TMT_FILLCOLORHINT:
            case TMT_BORDERCOLORHINT:
            case TMT_EDGELIGHTCOLOR:
            case TMT_EDGEHIGHLIGHTCOLOR:
            case TMT_GRADIENTCOLOR1:
            case TMT_GRADIENTCOLOR2:
            case TMT_GRADIENTCOLOR3:
            case TMT_GRADIENTCOLOR4:
            case TMT_GRADIENTCOLOR5:
            case TMT_WINDOW:
            case TMT_BTNFACE:
                *out = MapFill(*out);
                break;
        }
    }
    return hr;
}

decltype(&DrawThemeTextEx) DrawThemeTextEx_Orig = DrawThemeTextEx;
HRESULT WINAPI DrawThemeTextEx_Hook(HTHEME h, HDC dc, int part, int state,
                                    LPCWSTR text, int len, DWORD flags,
                                    LPRECT rc, const DTTOPTS* opts) {
    ThemeTextScope scope;
    if (!Active() || (flags & DT_CALCRECT) || ClassOf(h) == T_Skip ||
        (opts && opts->dwSize != sizeof(DTTOPTS)) || !IsScreenDC(dc)) {
        return DrawThemeTextEx_Orig(h, dc, part, state, text, len, flags, rc,
                                    opts);
    }
    DTTOPTS o{sizeof(o)};
    if (opts) {
        o = *opts;
    }
    COLORREF c = 0;
    if (o.dwFlags & DTT_TEXTCOLOR) {
        c = o.crText;
    } else if (FAILED(GetThemeColor_Orig(h, part, state, TMT_TEXTCOLOR, &c))) {
        c = GetTextColor(dc);
    }
    if (ClassOf(h) == T_Button && part == BP_PUSHBUTTON &&
        state == PBS_DISABLED) {
        c = g_pal.dim;
    }
    o.crText = MapText(c);
    o.dwFlags |= DTT_TEXTCOLOR;
    return DrawThemeTextEx_Orig(h, dc, part, state, text, len, flags, rc, &o);
}

decltype(&DrawThemeText) DrawThemeText_Orig = DrawThemeText;
HRESULT WINAPI DrawThemeText_Hook(HTHEME h, HDC dc, int part, int state,
                                  LPCWSTR text, int len, DWORD flags,
                                  DWORD flags2, LPCRECT rc) {
    if (!Active() || !rc) {
        ThemeTextScope scope;
        return DrawThemeText_Orig(h, dc, part, state, text, len, flags, flags2,
                                  rc);
    }
    RECT r = *rc;
    DTTOPTS o{sizeof(o)};
    if (flags2 & DTT_GRAYED) {
        o.dwFlags = DTT_TEXTCOLOR;
        o.crText = g_pal.dim;
    }
    return DrawThemeTextEx_Hook(h, dc, part, state, text, len, flags, &r, &o);
}

decltype(&DrawThemeEdge) DrawThemeEdge_Orig = DrawThemeEdge;
decltype(&DrawEdge) DrawEdge_Orig = DrawEdge;

BOOL WINAPI DrawEdge_Hook(HDC dc, LPRECT rc, UINT edge, UINT flags) {
    if (!rc || !Active() || (flags & BF_DIAGONAL) || !IsScreenDC(dc)) {
        return DrawEdge_Orig(dc, rc, edge, flags);
    }
    int width = ((edge & BDR_OUTER) ? 1 : 0) + ((edge & BDR_INNER) ? 1 : 0);
    RECT r = *rc;
    if (width) {
        COLORREF c = g_pal.border;
        if (flags & BF_LEFT) {
            Fill(dc, {r.left, r.top, r.left + 1, r.bottom}, c);
        }
        if (flags & BF_TOP) {
            Fill(dc, {r.left, r.top, r.right, r.top + 1}, c);
        }
        if (flags & BF_RIGHT) {
            Fill(dc, {r.right - 1, r.top, r.right, r.bottom}, c);
        }
        if (flags & BF_BOTTOM) {
            Fill(dc, {r.left, r.bottom - 1, r.right, r.bottom}, c);
        }
    }
    RECT in = r;
    in.left += flags & BF_LEFT ? width : 0;
    in.top += flags & BF_TOP ? width : 0;
    in.right -= flags & BF_RIGHT ? width : 0;
    in.bottom -= flags & BF_BOTTOM ? width : 0;
    if (flags & BF_MIDDLE) {
        RECT m = r;
        m.left += flags & BF_LEFT ? 1 : 0;
        m.top += flags & BF_TOP ? 1 : 0;
        m.right -= flags & BF_RIGHT ? 1 : 0;
        m.bottom -= flags & BF_BOTTOM ? 1 : 0;
        Fill(dc, m, g_pal.bg);
    }
    if (flags & BF_ADJUST) {
        *rc = in;
    }
    return TRUE;
}

HRESULT WINAPI DrawThemeEdge_Hook(HTHEME h, HDC dc, int part, int state,
                                  LPCRECT rc, UINT edge, UINT flags,
                                  LPRECT content) {
    if (!rc || !Active()) {
        return DrawThemeEdge_Orig(h, dc, part, state, rc, edge, flags, content);
    }
    RECT r = *rc;
    DrawEdge_Hook(dc, &r, edge, content ? flags | BF_ADJUST : flags);
    if (content) {
        *content = r;
    }
    return S_OK;
}

decltype(&DrawFrameControl) DrawFrameControl_Orig = DrawFrameControl;
BOOL WINAPI DrawFrameControl_Hook(HDC dc, LPRECT rc, UINT type, UINT state) {
    if (!rc || !Active() || !IsScreenDC(dc)) {
        return DrawFrameControl_Orig(dc, rc, type, state);
    }
    int s = state & DFCS_INACTIVE ? 4
            : state & DFCS_PUSHED ? 3
            : state & DFCS_HOT    ? 2
                                  : 1;
    int side = std::min(rc->right - rc->left, rc->bottom - rc->top);
    if (type == DFC_BUTTON) {
        UINT kind = state & 0x1F;
        if (kind == DFCS_BUTTONPUSH) {
            PaintButtonFace(dc, *rc, s);
            return TRUE;
        }
        if (kind == DFCS_BUTTONCHECK || kind == DFCS_BUTTON3STATE) {
            bool on = state & DFCS_CHECKED;
            BoxColors c = CheckColors(s, on);
            DrawShape(dc, *rc, S_Check, side,
                      !on ? 0 : kind == DFCS_BUTTONCHECK ? 1 : 2, c.fill,
                      c.line, c.mark);
            return TRUE;
        }
        if (kind == DFCS_BUTTONRADIO) {
            bool on = state & DFCS_CHECKED;
            BoxColors c = CheckColors(s, on);
            DrawShape(dc, *rc, S_Radio, side, on, c.fill, c.line, c.mark);
            return TRUE;
        }
    } else if (type == DFC_SCROLL && (state & 0x1F) <= DFCS_SCROLLCOMBOBOX) {
        static const BYTE kDir[] = {1, 0, 2, 3, 0, 0};
        UINT kind = state & 0x1F;
        Fill(dc, *rc, s >= 2 && s <= 3 ? g_pal.ctrlHot : g_pal.ctrl);
        DrawShape(dc, *rc, S_Chevron,
                  std::min(Scale(dc, 11), side), kDir[kind], 0, 0,
                  s == 4 ? g_pal.border : g_pal.text);
        return TRUE;
    }
    return DrawFrameControl_Orig(dc, rc, type, state);
}

decltype(&EnableThemeDialogTexture) EnableDlgTexture_Orig =
    EnableThemeDialogTexture;
HRESULT WINAPI EnableDlgTexture_Hook(HWND wnd, DWORD flags) {
    if (Active()) {
        return EnableDlgTexture_Orig(wnd, ETDT_DISABLE);
    }
    return EnableDlgTexture_Orig(wnd, flags);
}

using OpenNcThemeData_t = HTHEME(WINAPI*)(HWND, LPCWSTR);
OpenNcThemeData_t OpenNcThemeData_Orig;
HTHEME WINAPI OpenNcThemeData_Hook(HWND wnd, LPCWSTR classes) {
    if (Active() && classes && !_wcsicmp(classes, L"ScrollBar")) {
        if (HTHEME h =
                OpenNcThemeData_Orig(nullptr, L"DarkMode_Explorer::ScrollBar")) {
            return h;
        }
    }
    return OpenNcThemeData_Orig(wnd, classes);
}

// System colors and GDI

// MSHTML pages hard-code black text, so keep their background light.
struct ModuleRange {
    std::atomic<BYTE*> base;
    DWORD size;
    void Set(PCWSTR name) {
        auto m = (BYTE*)GetModuleHandleW(name);
        if (m && !base) {
            size = ((IMAGE_NT_HEADERS*)(m + ((IMAGE_DOS_HEADER*)m)->e_lfanew))
                       ->OptionalHeader.SizeOfImage;
            base = m;
        }
    }
    bool Contains(void* p) const {
        BYTE* b = base.load(std::memory_order_relaxed);
        return b && (BYTE*)p >= b && (BYTE*)p < b + size;
    }
};
ModuleRange g_mshtml, g_comdlg;

DWORD WINAPI GetSysColor_Hook(int i) {
    if ((unsigned)i < 31 && Active() &&
        !g_mshtml.Contains(__builtin_return_address(0))) {
        return g_sys[i];
    }
    return GetSysColor_Orig(i);
}

HBRUSH WINAPI GetSysColorBrush_Hook(int i) {
    if ((unsigned)i < 31 && Active() &&
        !g_mshtml.Contains(__builtin_return_address(0))) {
        return g_sysBrush[i];
    }
    return GetSysColorBrush_Orig(i);
}

decltype(&GetThemeSysColor) GetThemeSysColor_Orig = GetThemeSysColor;
COLORREF WINAPI GetThemeSysColor_Hook(HTHEME h, int i) {
    // TMT_ ids start at 1601
    int idx = i >= 1601 ? i - 1601 : i;
    if ((unsigned)idx < 31 && Active()) {
        return g_sys[idx];
    }
    return GetThemeSysColor_Orig(h, i);
}

// Some programs call DeleteObject on system brushes.
BOOL WINAPI DeleteObject_Hook(HGDIOBJ obj) {
    for (HBRUSH b : g_sysBrush) {
        if (b == obj && obj) {
            return TRUE;
        }
    }
    return DeleteObject_Orig(obj);
}

struct BrushSlot {
    COLORREF color;
    HBRUSH brush;
};
SRWLOCK g_brushLock = SRWLOCK_INIT;
BrushSlot g_mapped[16];
int g_mappedCount;

HBRUSH MapBrush(HBRUSH b) {
    auto v = (ULONG_PTR)b;
    if (!v) {
        return b;
    }
    if (v <= 31) {
        return g_sysBrush[v - 1];
    }
    for (int i = 0; i < 31; i++) {
        if (b == g_sysBrush[i]) {
            return b;
        }
    }
    for (int i = 0; i < 31; i++) {
        if (b == g_realBrush[i]) {
            return g_sysBrush[i];
        }
    }
    LOGBRUSH lb;
    if (!GetObjectW(b, sizeof(lb), &lb) || lb.lbStyle != BS_SOLID) {
        return b;
    }
    COLORREF c = MapAppFill(lb.lbColor);
    if (c == lb.lbColor) {
        return b;
    }
    HBRUSH r = b;
    AcquireSRWLockExclusive(&g_brushLock);
    int i = 0;
    while (i < g_mappedCount && g_mapped[i].color != c) {
        i++;
    }
    if (i < g_mappedCount) {
        r = g_mapped[i].brush;
    } else if (g_mappedCount < (int)ARRAYSIZE(g_mapped)) {
        r = CreateSolidBrush(c);
        g_mapped[g_mappedCount++] = {c, r};
    } else {
        r = g_sysBrush[COLOR_WINDOW];
    }
    ReleaseSRWLockExclusive(&g_brushLock);
    return r;
}

struct FillScope {
    HDC dc;
    HBRUSH brush;
    COLORREF color = CLR_INVALID;

    FillScope(HDC dc, HBRUSH b, void* caller) : dc(dc), brush(b) {
        if (!b || t_themeText || !Active() || !IsScreenDC(dc) ||
            g_mshtml.Contains(caller) ||
            // Color picker swatches
            ((ULONG_PTR)b > 31 && g_comdlg.Contains(caller))) {
            return;
        }
        if (b == GetStockObject(DC_BRUSH)) {
            COLORREF c = GetDCBrushColor(dc), m = MapAppFill(c);
            if (m != c) {
                color = SetDCBrushColor(dc, m);
            }
        } else {
            brush = MapBrush(b);
        }
    }
    ~FillScope() {
        if (color != CLR_INVALID) {
            SetDCBrushColor(dc, color);
        }
    }
};

int WINAPI FillRect_Hook(HDC dc, const RECT* rc, HBRUSH b) {
    FillScope scope(dc, b, __builtin_return_address(0));
    return FillRect_Orig(dc, rc, scope.brush);
}

int WINAPI FrameRect_Hook(HDC dc, const RECT* rc, HBRUSH b) {
    FillScope scope(dc, b, __builtin_return_address(0));
    return FrameRect_Orig(dc, rc, scope.brush);
}

// Used by DirectUI
decltype(&PatBlt) PatBlt_Orig = PatBlt;
BOOL WINAPI PatBlt_Hook(HDC dc, int x, int y, int w, int h, DWORD rop) {
    if (rop != PATCOPY || !Active()) {
        return PatBlt_Orig(dc, x, y, w, h, rop);
    }
    auto b = (HBRUSH)GetCurrentObject(dc, OBJ_BRUSH);
    FillScope scope(dc, b, __builtin_return_address(0));
    if (scope.brush == b) {
        return PatBlt_Orig(dc, x, y, w, h, rop);
    }
    SelectObject(dc, scope.brush);
    BOOL r = PatBlt_Orig(dc, x, y, w, h, rop);
    SelectObject(dc, b);
    return r;
}

decltype(&GdiGradientFill) GdiGradientFill_Orig = GdiGradientFill;
BOOL WINAPI GdiGradientFill_Hook(HDC dc, TRIVERTEX* v, ULONG n, void* mesh,
                                 ULONG count, ULONG mode) {
    if (!v || n > 16 || !Active() || !IsScreenDC(dc)) {
        return GdiGradientFill_Orig(dc, v, n, mesh, count, mode);
    }
    TRIVERTEX mine[16];
    for (ULONG i = 0; i < n; i++) {
        mine[i] = v[i];
        COLORREF c = MapAppFill(
            RGB(v[i].Red >> 8, v[i].Green >> 8, v[i].Blue >> 8));
        mine[i].Red = (COLOR16)(GetRValue(c) << 8);
        mine[i].Green = (COLOR16)(GetGValue(c) << 8);
        mine[i].Blue = (COLOR16)(GetBValue(c) << 8);
    }
    return GdiGradientFill_Orig(dc, mine, n, mesh, count, mode);
}

// DirectUI backdrops and splitters made from a small stretched bitmap
decltype(&StretchBlt) StretchBlt_Orig = StretchBlt;
BOOL WINAPI StretchBlt_Hook(HDC dc, int x, int y, int w, int h, HDC src, int sx,
                            int sy, int sw, int sh, DWORD rop) {
    if (rop == SRCCOPY && sw > 0 && sh > 0 && w > 0 && h > 0 &&
        ((std::min(sw, sh) <= 64 &&
          (LONGLONG)w * h >= (LONGLONG)sw * sh * 4) ||
         (std::min(sw, sh) <= 16 && std::max(w, h) >= 40)) &&
        Active() && IsScreenDC(dc)) {
        COLORREF mid = GetPixel(src, sx + sw / 2, sy + sh / 2);
        bool plain = mid != CLR_INVALID && Luma(mid) > 200;
        for (int i = 0; plain && i < 4; i++) {
            COLORREF c = GetPixel(src, sx + (i & 1 ? sw - 1 : 0),
                                  sy + (i & 2 ? sh - 1 : 0));
            plain = c != CLR_INVALID && Luma(c) > 200 && MapAppFill(c) != c;
        }
        if (plain) {
            Fill(dc, {x, y, x + w, y + h}, MapFill(mid));
            return TRUE;
        }
    }
    return StretchBlt_Orig(dc, x, y, w, h, src, sx, sy, sw, sh, rop);
}

bool ClassicMenus();

// Hard-coded black text and white text backgrounds
struct TextScope {
    HDC dc;
    COLORREF text = CLR_INVALID, back = CLR_INVALID;

    TextScope(HDC dc, bool opaque) : dc(dc) {
        if (!g_cfg.recolorText || t_themeText || !Active()) {
            return;
        }
        COLORREF t = GetTextColor(dc), nt = MapText(t), b = 0, nb = 0;
        if (opaque || GetBkMode(dc) == OPAQUE) {
            b = GetBkColor(dc);
            nb = MapFill(b);
        }
        if ((nt == t && nb == b) || !IsScreenDC(dc)) {
            return;
        }
        // Mask for disabled items in unthemed menus
        if (!t && b == RGB(255, 255, 255) && GetObjectType(dc) == OBJ_MEMDC &&
            ClassicMenus()) {
            return;
        }
        if (nt != t) {
            text = SetTextColor(dc, nt);
        }
        if (nb != b) {
            back = SetBkColor(dc, nb);
        }
    }
    ~TextScope() {
        if (text != CLR_INVALID) {
            SetTextColor(dc, text);
        }
        if (back != CLR_INVALID) {
            SetBkColor(dc, back);
        }
    }
};

decltype(&ExtTextOutW) ExtTextOutW_Orig = ExtTextOutW;
BOOL WINAPI ExtTextOutW_Hook(HDC dc, int x, int y, UINT opt, const RECT* rc,
                             LPCWSTR s, UINT len, const INT* dx) {
    TextScope scope(dc, opt & ETO_OPAQUE);
    if (g_isMmc && !(opt & ETO_GLYPH_INDEX)) {
        std::wstring t;
        if (RewriteDiskText(s, (int)len, t)) {
            ConvertedScope once;
            return ExtTextOutW_Orig(dc, x, y, opt, rc, t.c_str(),
                                    (UINT)t.size(), nullptr);
        }
    }
    return ExtTextOutW_Orig(dc, x, y, opt, rc, s, len, dx);
}

// Used by rich edit controls
using ScriptTextOut_t = HRESULT(WINAPI*)(HDC, void*, int, int, UINT,
                                         const RECT*, const void*, const WCHAR*,
                                         int, const WORD*, int, const int*,
                                         const int*, const void*);
ScriptTextOut_t ScriptTextOut_Orig;
HRESULT WINAPI ScriptTextOut_Hook(HDC dc, void* cache, int x, int y, UINT opt,
                                  const RECT* rc, const void* sa,
                                  const WCHAR* res, int nres, const WORD* glyphs,
                                  int n, const int* adv, const int* just,
                                  const void* off) {
    TextScope scope(dc, opt & ETO_OPAQUE);
    return ScriptTextOut_Orig(dc, cache, x, y, opt, rc, sa, res, nres, glyphs,
                              n, adv, just, off);
}

decltype(&DrawTextExW) DrawTextExW_Orig = DrawTextExW;
decltype(&DrawTextW) DrawTextW_Orig = DrawTextW;

template <class F>
int DrawTextCommon(HDC dc, LPWSTR s, int len, UINT fmt, F&& draw) {
    TextScope scope(dc, false);
    if (g_isMmc && s && !(fmt & DT_MODIFYSTRING)) {
        std::wstring t;
        if (RewriteDiskText(s, len < 0 ? (int)wcsnlen(s, 65) : len, t)) {
            ConvertedScope once;
            return draw(t.data(), (int)t.size());
        }
    }
    return draw(s, len);
}

int WINAPI DrawTextExW_Hook(HDC dc, LPWSTR s, int len, LPRECT rc, UINT fmt,
                            LPDRAWTEXTPARAMS prm) {
    return DrawTextCommon(dc, s, len, fmt, [&](LPWSTR t, int n) {
        return DrawTextExW_Orig(dc, t, n, rc, fmt, prm);
    });
}

int WINAPI DrawTextW_Hook(HDC dc, LPCWSTR s, int len, LPRECT rc, UINT fmt) {
    return DrawTextCommon(dc, (LPWSTR)s, len, fmt, [&](LPWSTR t, int n) {
        return DrawTextW_Orig(dc, t, n, rc, fmt);
    });
}

// Window procedures

// Undocumented
constexpr UINT kUahDrawMenu = 0x91;
constexpr UINT kUahDrawMenuItem = 0x92;

struct UahMenu {
    HMENU menu;
    HDC dc;
    DWORD flags;
};

struct UahDrawMenuItem {
    DRAWITEMSTRUCT dis;
    UahMenu um;
    int position;
};

HFONT MenuFont(HWND wnd) {
    static SRWLOCK lock = SRWLOCK_INIT;
    static HFONT font;
    static UINT fontDpi;
    UINT dpi = GetDpiForWindow(wnd);
    AcquireSRWLockExclusive(&lock);
    if (!font || fontDpi != dpi) {
        NONCLIENTMETRICSW ncm{sizeof(ncm)};
        SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm,
                                   0, dpi);
        if (font) {
            DeleteObject_Orig(font);
        }
        font = CreateFontIndirectW(&ncm.lfMenuFont);
        fontDpi = dpi;
    }
    ReleaseSRWLockExclusive(&lock);
    return font;
}

bool PaintMenuBar(HWND wnd, const UahMenu* m) {
    MENUBARINFO mbi{sizeof(mbi)};
    RECT w;
    if (!m || !GetMenuBarInfo(wnd, OBJID_MENU, 0, &mbi) ||
        !GetWindowRect(wnd, &w)) {
        return false;
    }
    OffsetRect(&mbi.rcBar, -w.left, -w.top);
    Fill(m->dc, mbi.rcBar, g_pal.bg);
    return true;
}

bool PaintMenuBarItem(HWND wnd, UahDrawMenuItem* d) {
    if (!d) {
        return false;
    }
    WCHAR text[256] = L"";
    MENUITEMINFOW mii{sizeof(mii)};
    mii.fMask = MIIM_STRING;
    mii.dwTypeData = text;
    mii.cch = ARRAYSIZE(text) - 1;
    if (!GetMenuItemInfoW(d->um.menu, d->position, TRUE, &mii) || !*text) {
        return false;
    }
    UINT st = d->dis.itemState;
    bool off = st & (ODS_GRAYED | ODS_DISABLED | ODS_INACTIVE);
    Fill(d->um.dc, d->dis.rcItem,
         st & (ODS_HOTLIGHT | ODS_SELECTED) ? g_pal.ctrlHot : g_pal.bg);
    HDC dc = d->um.dc;
    HGDIOBJ old = SelectObject(dc, MenuFont(wnd));
    int mode = SetBkMode(dc, TRANSPARENT);
    COLORREF tc = SetTextColor(dc, off ? g_pal.dim : g_pal.text);
    DrawTextW_Orig(dc, text, -1, &d->dis.rcItem,
                   DT_CENTER | DT_SINGLELINE | DT_VCENTER |
                       (st & ODS_NOACCEL ? DT_HIDEPREFIX : 0));
    SetTextColor(dc, tc);
    SetBkMode(dc, mode);
    SelectObject(dc, old);
    return true;
}

// With the Classic Menus mod, menus are only dark if they have a background brush.
bool ClassicMenus() {
    static std::atomic<bool> found;
    static std::atomic<ULONGLONG> checked;
    ULONGLONG now = GetTickCount64();
    if (found || (checked && now - checked < 5000)) {
        return found;
    }
    checked = now;
    // Relies on Windhawk naming the DLL after the mod id.
    HMODULE mods[512];
    DWORD cb = 0;
    if (!K32EnumProcessModules(GetCurrentProcess(), mods, sizeof(mods), &cb)) {
        return false;
    }
    for (DWORD i = 0; i < std::min<DWORD>(cb / sizeof(HMODULE), 512); i++) {
        WCHAR name[64];
        if (K32GetModuleBaseNameW(GetCurrentProcess(), mods[i], name, 64) &&
            wcsstr(name, L"classic-menus") == name) {
            found = true;
            return true;
        }
    }
    return false;
}

void SetMenuBackground(HMENU menu, bool dark) {
    if (!menu) {
        return;
    }
    MENUINFO mi{sizeof(mi)};
    mi.fMask = MIM_BACKGROUND | MIM_APPLYTOSUBMENUS;
    if (dark) {
        MENUINFO now{sizeof(now)};
        now.fMask = MIM_BACKGROUND;
        // Same color as in TextScope
        static HBRUSH brush =
            CreateSolidBrush(MapFill(GetSysColor_Orig(COLOR_MENU)));
        if (!GetMenuInfo(menu, &now) || now.hbrBack) {
            return;
        }
        mi.hbrBack = brush;
    }
    SetMenuInfo(menu, &mi);
}

using NtUserTrackPopupMenuEx_t = BOOL(WINAPI*)(HMENU, UINT, int, int, HWND,
                                               TPMPARAMS*);
NtUserTrackPopupMenuEx_t NtUserTrackPopupMenuEx_Orig;
BOOL WINAPI NtUserTrackPopupMenuEx_Hook(HMENU menu, UINT flags, int x, int y,
                                        HWND wnd, TPMPARAMS* prm) {
    if (Active() && ClassicMenus()) {
        SetMenuBackground(menu, true);
    }
    [[clang::musttail]] return NtUserTrackPopupMenuEx_Orig(menu, flags, x, y,
                                                           wnd, prm);
}

void PaintNonClient(HWND wnd) {
    LONG style = GetWindowLongW(wnd, GWL_STYLE);
    LONG ex = GetWindowLongW(wnd, GWL_EXSTYLE);
    bool child = style & WS_CHILD;
    bool edge = child && ((ex & (WS_EX_CLIENTEDGE | WS_EX_STATICEDGE)) ||
                          (style & WS_BORDER));
    bool bar = !child && GetMenu(wnd);
    if (!edge && !bar) {
        return;
    }
    RECT w, c;
    GetWindowRect(wnd, &w);
    HDC dc = GetWindowDC(wnd);
    if (!dc) {
        return;
    }
    if (edge) {
        RECT r{0, 0, w.right - w.left, w.bottom - w.top};
        Frame(dc, r, g_pal.border);
        if (ex & WS_EX_CLIENTEDGE) {
            InflateRect(&r, -1, -1);
            Frame(dc, r, g_pal.surface);
        }
    } else {
        GetClientRect(wnd, &c);
        MapWindowPoints(wnd, nullptr, (POINT*)&c, 2);
        OffsetRect(&c, -w.left, -w.top);
        Fill(dc, {c.left, c.top - 1, c.right, c.top}, g_pal.bg);
    }
    ReleaseDC(wnd, dc);
}

HBRUSH ControlColor(UINT msg, HDC dc) {
    bool field = msg == WM_CTLCOLOREDIT || msg == WM_CTLCOLORLISTBOX;
    int i = field ? COLOR_WINDOW : COLOR_BTNFACE;
    SetTextColor(dc, g_pal.text);
    SetBkColor(dc, g_sys[i]);
    return g_sysBrush[i];
}

void RefreshTheme();

bool BeforeDefault(HWND wnd, UINT msg, WPARAM wp, LPARAM lp, LRESULT* res) {
    switch (msg) {
        case WM_ERASEBKGND: {
            auto b = (HBRUSH)GetClassLongPtrW(wnd, GCLP_HBRBACKGROUND);
            if (!b || !Active()) {
                return false;
            }
            HBRUSH m = MapBrush(b);
            if (m == b) {
                return false;
            }
            RECT rc;
            GetClipBox((HDC)wp, &rc);
            FillRect_Orig((HDC)wp, &rc, m);
            *res = 1;
            return true;
        }
        case WM_CTLCOLORMSGBOX:
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
        case WM_CTLCOLORBTN:
        case WM_CTLCOLORDLG:
        case WM_CTLCOLORSCROLLBAR:
        case WM_CTLCOLORSTATIC:
            if (!Active()) {
                return false;
            }
            *res = (LRESULT)ControlColor(msg, (HDC)wp);
            return true;
        case kUahDrawMenu:
            return Active() && PaintMenuBar(wnd, (UahMenu*)lp) &&
                   (*res = TRUE, true);
        case kUahDrawMenuItem:
            return Active() && PaintMenuBarItem(wnd, (UahDrawMenuItem*)lp) &&
                   (*res = TRUE, true);
        case WM_INITMENUPOPUP:
            if (Active() && ClassicMenus()) {
                SetMenuBackground((HMENU)wp, true);
            }
            return false;
        case WM_SETTINGCHANGE:
            if (lp && !wcscmp((LPCWSTR)lp, L"ImmersiveColorSet")) {
                RefreshTheme();
            }
            return false;
    }
    return false;
}

void AfterDefault(HWND wnd, UINT msg) {
    if ((msg == WM_NCPAINT || msg == WM_NCACTIVATE) && Active()) {
        PaintNonClient(wnd);
        // The menu may be attached later
        if (msg == WM_NCPAINT) {
            HMENU menu = GetWindowLongW(wnd, GWL_STYLE) & WS_CHILD
                             ? nullptr
                             : GetMenu(wnd);
            MENUINFO mi{sizeof(mi)};
            mi.fMask = MIM_BACKGROUND;
            if (menu && GetMenuInfo(menu, &mi) && !mi.hbrBack &&
                ClassicMenus()) {
                SetMenuBackground(menu, true);
                DrawMenuBar(wnd);
            }
        }
    }
}

template <int N>
struct DefProc {
    static inline WNDPROC Orig;
    static LRESULT CALLBACK Hook(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
        LRESULT res;
        if (BeforeDefault(wnd, msg, wp, lp, &res)) {
            return res;
        }
        if (msg == WM_NCPAINT || msg == WM_NCACTIVATE) {
            res = Orig(wnd, msg, wp, lp);
            AfterDefault(wnd, msg);
            return res;
        }
        [[clang::musttail]] return Orig(wnd, msg, wp, lp);
    }
};

// About Windows has its logo on a light strip.
void RecolorBanner(HWND wnd) {
    if ((HMODULE)GetWindowLongPtrW(wnd, GWLP_HINSTANCE) !=
        GetModuleHandleW(L"shell32.dll")) {
        return;
    }
    HDC dc = GetDC(wnd);
    if (!dc) {
        return;
    }
    COLORREF strip = GetPixel(dc, 4, 2);
    RECT rc;
    GetClientRect(wnd, &rc);
    if (strip == GetSysColor_Orig(COLOR_BTNFACE) ||
        strip == RGB(255, 255, 255)) {
        int w = rc.right, h = 0;
        while (h < rc.bottom && h < 300 && GetPixel(dc, 4, h) == strip) {
            h += 2;
        }
        while (h > 0 && GetPixel(dc, 4, h - 1) != strip) {
            h--;
        }
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
        DWORD* px = nullptr;
        HBITMAP bmp = w > 0 && h > 8
                          ? CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS,
                                             (void**)&px, nullptr, 0)
                          : nullptr;
        if (bmp) {
            HDC mem = CreateCompatibleDC(dc);
            HGDIOBJ old = SelectObject(mem, bmp);
            BitBlt(mem, 0, 0, w, h, dc, 0, 0, SRCCOPY);
            GdiFlush();
            auto rgb = [](DWORD v) { return Hex(v & 0xFFFFFF); };
            auto sat = [](COLORREF c) {
                return std::max({GetRValue(c), GetGValue(c), GetBValue(c)}) -
                       std::min({GetRValue(c), GetGValue(c), GetBValue(c)});
            };
            int best = 1;
            COLORREF logo = g_pal.text;
            for (int i = 0; i < w * h; i++) {
                COLORREF c = rgb(px[i]);
                if (sat(c) > best) {
                    best = sat(c);
                    logo = c;
                }
            }
            COLORREF shown = Mix(logo, RGB(255, 255, 255), 40);
            for (int i = 0; i < w * h; i++) {
                COLORREF c = Mix(g_pal.bg, shown,
                                 std::min(256, sat(rgb(px[i])) * 256 / best));
                px[i] = GetRValue(c) << 16 | GetGValue(c) << 8 | GetBValue(c);
            }
            BitBlt(dc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
            SelectObject(mem, old);
            DeleteDC(mem);
            DeleteObject_Orig(bmp);
        }
    }
    ReleaseDC(wnd, dc);
}

template <int N>
struct DlgProc {
    static inline WNDPROC Orig;
    static LRESULT CALLBACK Hook(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
        LRESULT res;
        if (msg == kUahDrawMenu || msg == kUahDrawMenuItem ||
            msg == WM_SETTINGCHANGE || msg == WM_INITMENUPOPUP) {
            if (BeforeDefault(wnd, msg, wp, lp, &res)) {
                return res;
            }
        }
        bool color = msg >= WM_CTLCOLORMSGBOX && msg <= WM_CTLCOLORSTATIC;
        if (!color && msg != WM_NCPAINT && msg != WM_NCACTIVATE &&
            msg != WM_PAINT) {
            // Commands can open another dialog in here
            [[clang::musttail]] return Orig(wnd, msg, wp, lp);
        }
        res = Orig(wnd, msg, wp, lp);
        if (color && Active()) {
            HDC dc = (HDC)wp;
            auto b = (HBRUSH)res;
            HBRUSH m = b ? MapBrush(b) : ControlColor(msg, dc);
            if (m != b) {
                SetBkColor(dc, MapFill(GetBkColor(dc)));
            }
            SetTextColor(dc, MapText(GetTextColor(dc)));
            return (LRESULT)m;
        }
        AfterDefault(wnd, msg);
        if (msg == WM_PAINT && Active()) {
            RecolorBanner(wnd);
        }
        return res;
    }
};

// Window setup

using AllowDarkModeForWindow_t = bool(WINAPI*)(HWND, bool);
using SetPreferredAppMode_t = int(WINAPI*)(int);
using FlushMenuThemes_t = void(WINAPI*)();
AllowDarkModeForWindow_t g_allowDarkWindow;
SetPreferredAppMode_t g_setAppMode;
FlushMenuThemes_t g_flushMenus;
int g_oldAppMode = -1;

// Existing windows are set up from another thread, and may not respond.
void Send(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    SendMessageTimeoutW(wnd, msg, wp, lp, SMTO_ABORTIFHUNG, 1000, nullptr);
}

void SetupWindow(HWND wnd, bool dark) {
    WCHAR cls[64];
    if (!GetClassNameW(wnd, cls, ARRAYSIZE(cls))) {
        return;
    }
    LONG style = GetWindowLongW(wnd, GWL_STYLE);
    if (!(style & WS_CHILD)) {
        if (!wcscmp(cls, L"#32770")) {
            g_comdlg.Set(L"comdlg32.dll");
        }
        if (IsNativeThread()) {
            return;
        }
        if ((style & WS_CAPTION) == WS_CAPTION) {
            BOOL on = dark;
            if (FAILED(DwmSetWindowAttribute(wnd, 20, &on, sizeof(on)))) {
                DwmSetWindowAttribute(wnd, 19, &on, sizeof(on));
            }
        }
        if (g_allowDarkWindow) {
            g_allowDarkWindow(wnd, dark);
        }
        if (HMENU menu = GetMenu(wnd); menu && ClassicMenus()) {
            SetMenuBackground(menu, dark);
        }
        return;
    }
    if (IsNativeThread()) {
        return;
    }
    if (!wcscmp(cls, L"Shell Embedding") ||
        !wcscmp(cls, L"Internet Explorer_Server")) {
        g_mshtml.Set(L"mshtml.dll");
        return;
    }
    COLORREF back = dark ? g_pal.surface : GetSysColor_Orig(COLOR_WINDOW);
    COLORREF text = dark ? g_pal.text : GetSysColor_Orig(COLOR_WINDOWTEXT);
    if (!wcscmp(cls, WC_LISTVIEWW)) {
        Send(wnd, LVM_SETBKCOLOR, 0, back);
        Send(wnd, LVM_SETTEXTBKCOLOR, 0, back);
        Send(wnd, LVM_SETTEXTCOLOR, 0, text);
    } else if (!wcscmp(cls, WC_TREEVIEWW)) {
        Send(wnd, TVM_SETBKCOLOR, 0, back);
        Send(wnd, TVM_SETTEXTCOLOR, 0, text);
        Send(wnd, TVM_SETLINECOLOR, 0,
                     dark ? g_pal.border : CLR_DEFAULT);
    } else if (!wcscmp(cls, MONTHCAL_CLASSW)) {
        COLORREF title = dark ? g_pal.ctrl : GetSysColor_Orig(COLOR_WINDOW);
        Send(wnd, MCM_SETCOLOR, MCSC_BACKGROUND, back);
        Send(wnd, MCM_SETCOLOR, MCSC_MONTHBK, back);
        Send(wnd, MCM_SETCOLOR, MCSC_TEXT, text);
        Send(wnd, MCM_SETCOLOR, MCSC_TITLEBK, title);
        Send(wnd, MCM_SETCOLOR, MCSC_TITLETEXT, text);
    } else if (!_wcsnicmp(cls, L"RichEdit", 8)) {
        Send(wnd, EM_SETBKGNDCOLOR, !dark, back);
    }
}

void MarkTaskbar(bool on);

// The rename box is only 6px wider than the text, which is too narrow for fonts
// with wide margins.
void FixRenameBox(HWND wnd, DWORD style, HWND parent) {
    WCHAR cls[32];
    if (!(style & WS_CHILD) || !(style & ES_MULTILINE) || !parent ||
        !GetClassNameW(wnd, cls, ARRAYSIZE(cls)) || _wcsicmp(cls, L"Edit") ||
        !GetClassNameW(parent, cls, ARRAYSIZE(cls)) ||
        wcscmp(cls, WC_LISTVIEWW)) {
        return;
    }
    // Posted, since WM_SETFONT resets the margins
    PostMessageW(wnd, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, 0);
}

using NtUserCreateWindowEx_t = HWND(WINAPI*)(DWORD, void*, void*, void*, DWORD,
                                             int, int, int, int, HWND, HMENU,
                                             HINSTANCE, void*, DWORD, DWORD,
                                             DWORD, void*);
NtUserCreateWindowEx_t NtUserCreateWindowEx_Orig;
HWND WINAPI NtUserCreateWindowEx_Hook(DWORD ex, void* cls, void* ver,
                                      void* name, DWORD style, int x, int y,
                                      int w, int h, HWND parent, HMENU menu,
                                      HINSTANCE inst, void* param, DWORD a,
                                      DWORD b, DWORD c, void* d) {
    HWND wnd =
        NtUserCreateWindowEx_Orig(ex, cls, ver, name, style, x, y, w, h,
                                  parent, menu, inst, param, a, b, c, d);
    if (!wnd) {
        return wnd;
    }
    DWORD err = GetLastError();
    if (g_isExplorer) {
        TrackExplorerWindow(wnd);
        FixRenameBox(wnd, style, parent);
        if (g_cfg.takeOverIcon && !parent && IsShellThread()) {
            MarkTaskbar(true);
        }
    }
    if (g_dark.load(std::memory_order_relaxed)) {
        SetupWindow(wnd, true);
    }
    SetLastError(err);
    return wnd;
}

using WindowFn = void (*)(HWND);

BOOL CALLBACK EachChild(HWND w, LPARAM fn) {
    ((WindowFn)fn)(w);
    return TRUE;
}

BOOL CALLBACK EachTopLevel(HWND w, LPARAM fn) {
    DWORD pid;
    DWORD tid = GetWindowThreadProcessId(w, &pid);
    if (pid != GetCurrentProcessId()) {
        return TRUE;
    }
    if (g_isExplorer) {
        for (PCWSTR cls : {L"Shell_TrayWnd", L"Progman"}) {
            HWND s = FindWindowW(cls, nullptr);
            if (s && GetWindowThreadProcessId(s, nullptr) == tid) {
                return TRUE;
            }
        }
    }
    if (g_isExplorer && IsFolderWindow(w)) {
        RedrawAll(w);
        return TRUE;
    }
    ((WindowFn)fn)(w);
    EnumChildWindows(w, EachChild, fn);
    return TRUE;
}

void ForEachWindow(WindowFn fn) {
    EnumWindows(EachTopLevel, (LPARAM)fn);
}

void ApplyToExisting() {
    ForEachWindow([](HWND w) { SetupWindow(w, g_dark); });
    ForEachWindow([](HWND w) {
        SendNotifyMessageW(w, WM_THEMECHANGED, 0, 0);
        if (!(GetWindowLongW(w, GWL_STYLE) & WS_CHILD)) {
            SendNotifyMessageW(w, WM_SYSCOLORCHANGE, 0, 0);
            RedrawAll(w);
        }
    });
}

void SetAppMode(bool dark) {
    if (g_setAppMode && !g_isExplorer) {
        int old = g_setAppMode(dark ? 2 : std::max(g_oldAppMode, 0));
        if (dark && g_oldAppMode < 0) {
            g_oldAppMode = old;
        }
        if (g_flushMenus) {
            g_flushMenus();
        }
    }
}

struct {
    SRWLOCK lock = SRWLOCK_INIT;
    HANDLE thread;
    bool busy, again;
} g_apply;

DWORD WINAPI ApplyThread(void*) {
    for (;;) {
        ApplyToExisting();
        AcquireSRWLockExclusive(&g_apply.lock);
        bool again = std::exchange(g_apply.again, false) && !g_unloading;
        g_apply.busy = again;
        ReleaseSRWLockExclusive(&g_apply.lock);
        if (!again) {
            return 0;
        }
    }
}

void RefreshTheme() {
    bool dark = WantDark();
    if (g_unloading || g_dark.exchange(dark) == dark) {
        return;
    }
    SetAppMode(dark);
    // This can run in several window procedures at once, so the windows are
    // updated by a single worker thread.
    AcquireSRWLockExclusive(&g_apply.lock);
    if (g_apply.busy) {
        g_apply.again = true;
    } else {
        if (g_apply.thread) {
            // Already past its last use of the lock
            WaitForSingleObject(g_apply.thread, INFINITE);
            CloseHandle(g_apply.thread);
        }
        g_apply.thread =
            CreateThread(nullptr, 0, ApplyThread, nullptr, 0, nullptr);
        g_apply.busy = g_apply.thread != nullptr;
    }
    ReleaseSRWLockExclusive(&g_apply.lock);
}

// Motion

decltype(&GetThemeTransitionDuration) GetTransition_Orig =
    GetThemeTransitionDuration;
HRESULT WINAPI GetTransition_Hook(HTHEME h, int part, int from, int to,
                                  int prop, DWORD* ms) {
    HRESULT hr = GetTransition_Orig(h, part, from, to, prop, ms);
    if (!ms || !g_cfg.fades || IsNativeThread()) {
        return hr;
    }
    switch (ClassOf(h)) {
        case T_Button:
        case T_Combo:
        case T_Edit:
        case T_Spin:
        case T_ScrollBar:
        case T_Trackbar:
        case T_Toolbar:
            if (FAILED(hr) && ClassOf(h) != T_Button) {
                return hr;
            }
            *ms = to == PBS_PRESSED ? 0
                  : to == PBS_HOT   ? g_cfg.fadeMs * 2 / 3
                                    : g_cfg.fadeMs;
            return S_OK;
        default:
            return hr;
    }
}

struct WheelState {
    HWND wnd;
    UINT_PTR timer;
    double left;  // Lines
    ULONGLONG last;
};
thread_local WheelState t_wheel;
std::atomic<int> g_wheelTimers;

// Scroll classic lists line by line instead of three lines at once.
bool ScrollsByLine(HWND wnd) {
    WCHAR cls[32];
    if (!GetClassNameW(wnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    if (!(GetWindowLongW(wnd, GWL_STYLE) & WS_VSCROLL)) {
        return false;
    }
    if (!wcscmp(cls, WC_TREEVIEWW) || !wcscmp(cls, L"Edit")) {
        return true;
    }
    return !wcscmp(cls, WC_LISTVIEWW) &&
           SendMessageW(wnd, LVM_GETVIEW, 0, 0) == LV_VIEW_DETAILS &&
           !SendMessageW(wnd, LVM_ISGROUPVIEWENABLED, 0, 0);
}

void WheelTick() {
    WheelState& s = t_wheel;
    ULONGLONG now = GetTickCount64();
    double dt = (double)std::min<ULONGLONG>(now - s.last, 60);
    s.last = now;
    // Ease out
    double step = s.left * (1 - std::exp(-dt * 4.2 / g_cfg.scrollMs));
    if (std::fabs(step) < 1) {
        step = std::copysign(1., s.left);
    }
    int n = (int)std::lround(step);
    s.left -= n;
    HWND wnd = s.wnd;
    bool alive = IsWindow(wnd);
    if (std::fabs(s.left) < .5 || !alive || g_unloading) {
        KillTimer(nullptr, s.timer);
        s.timer = 0;
        s.left = 0;
        g_wheelTimers--;
    }
    if (!alive || !n) {
        return;
    }
    for (int i = std::abs(n); i; i--) {
        SendMessageW(wnd, WM_VSCROLL, n > 0 ? SB_LINEUP : SB_LINEDOWN, 0);
    }
}
// The built-in volume icon

constexpr WCHAR kPanelClass[] = L"Win10RefreshPanel";
constexpr WCHAR kTakenOver[] = L"Win10RefreshVolumeIcon";
constexpr UINT WM_WHEEL_FROM_TASKBAR = WM_APP + 2;
constexpr UINT WM_BUILTIN_ICON = WM_APP + 6;  // wParam: mouse message

// The volume icon of SndVolSSO.dll
constexpr GUID kVolumeIconId = {
    0x7820ae73, 0x23e3, 0x4229, {0x82, 0xc1, 0xe4, 0x1c, 0xb6, 0x7d, 0x5b, 0x9c}};

bool BuiltinIconRect(RECT* rc) {
    NOTIFYICONIDENTIFIER id{sizeof(id)};
    id.guidItem = kVolumeIconId;
    return SUCCEEDED(Shell_NotifyIconGetRect(&id, rc)) && !IsRectEmpty(rc);
}

// Clicks are forwarded to a SndVolSSO.dll window in the same process.
decltype(&SendNotifyMessageW) SendNotifyMessageW_Orig = SendNotifyMessageW;
BOOL WINAPI SendNotifyMessageW_Hook(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    UINT event = LOWORD(lp);
    bool click = (event >= WM_LBUTTONDOWN && event <= WM_LBUTTONDBLCLK) ||
                 event == WM_MBUTTONUP || event == NIN_SELECT ||
                 event == NIN_KEYSELECT;
    if (msg < WM_USER || !click || !IsShellThread()) {
        return SendNotifyMessageW_Orig(wnd, msg, wp, lp);
    }
    HMODULE sso = GetModuleHandleW(L"SndVolSSO.dll");
    if (!sso ||
        (HMODULE)GetWindowLongPtrW(wnd, GWLP_HINSTANCE) != sso) {
        return SendNotifyMessageW_Orig(wnd, msg, wp, lp);
    }
    HWND panel = FindWindowW(kPanelClass, nullptr);
    if (!panel) {
        return SendNotifyMessageW_Orig(wnd, msg, wp, lp);
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(panel, &pid);
    AllowSetForegroundWindow(pid);
    PostMessageW(panel, WM_BUILTIN_ICON, event, 0);
    return TRUE;
}

void MarkTaskbar(bool on) {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    if (tray && GetWindowThreadProcessId(tray, &pid) &&
        pid == GetCurrentProcessId()) {
        if (on && GetPropW(tray, kTakenOver)) {
            return;
        }
        if (on) {
            SetPropW(tray, kTakenOver, (HANDLE)1);
            if (HWND panel = FindWindowW(kPanelClass, nullptr)) {
                PostMessageW(panel, WM_BUILTIN_ICON, 0, 0);
            }
        } else {
            RemovePropW(tray, kTakenOver);
        }
    }
}

bool g_wheelToTool;

bool TakeWheel(const MSG* m) {
    if (m->message != WM_MOUSEWHEEL) {
        return false;
    }
    if (g_isExplorer && IsShellThread()) {
        if (!g_wheelToTool) {
            return false;
        }
        POINT pt{GET_X_LPARAM(m->lParam), GET_Y_LPARAM(m->lParam)};
        HWND under = GetAncestor(WindowFromPoint(pt), GA_ROOT);
        WCHAR cls[40] = L"";
        GetClassNameW(under, cls, ARRAYSIZE(cls));
        if (wcscmp(cls, L"Shell_TrayWnd") &&
            wcscmp(cls, L"Shell_SecondaryTrayWnd")) {
            return false;
        }
        RECT icon;
        if (!g_cfg.taskbarWheel &&
            !(BuiltinIconRect(&icon) && PtInRect(&icon, pt))) {
            return false;
        }
        HWND tool = FindWindowW(kPanelClass, nullptr);
        return tool && PostMessageW(tool, WM_WHEEL_FROM_TASKBAR,
                                    (WPARAM)GET_WHEEL_DELTA_WPARAM(m->wParam),
                                    0);
    }
    int delta = GET_WHEEL_DELTA_WPARAM(m->wParam);
    // Touchpads are smooth already
    if (!g_cfg.smoothScroll || g_unloading || delta % WHEEL_DELTA ||
        (LOWORD(m->wParam) & (MK_CONTROL | MK_SHIFT)) ||
        !ScrollsByLine(m->hwnd)) {
        return false;
    }
    UINT lines = 3;
    SystemParametersInfoW(SPI_GETWHEELSCROLLLINES, 0, &lines, 0);
    if (!lines || lines > 20) {  // Off, or a page at a time
        return false;
    }
    WheelState& s = t_wheel;
    if (s.wnd != m->hwnd || (s.left < 0) != (delta < 0)) {
        s.left = 0;
    }
    s.wnd = m->hwnd;
    s.left += (double)delta / WHEEL_DELTA * lines;
    if (!s.timer) {
        s.last = GetTickCount64() - 10;
        // No callback, a pending tick must not point into an unloaded mod.
        s.timer = SetTimer(nullptr, 0, USER_TIMER_MINIMUM, nullptr);
        if (!s.timer) {
            s.left = 0;
            return false;
        }
        g_wheelTimers++;
        WheelTick();
    }
    return true;
}

bool TakeMessage(const MSG* m) {
    if (m->message == WM_TIMER && !m->hwnd && t_wheel.timer &&
        m->wParam == t_wheel.timer) {
        WheelTick();
        return true;
    }
    return TakeWheel(m);
}

// Tail calls: a nested message loop must not leave a frame of the mod on the
// stack, which would be gone if it's unloaded in the meantime.
decltype(&DispatchMessageW) DispatchMessageW_Orig = DispatchMessageW;
LRESULT WINAPI DispatchMessageW_Hook(const MSG* m) {
    if (m && TakeMessage(m)) {
        return 0;
    }
    [[clang::musttail]] return DispatchMessageW_Orig(m);
}

decltype(&DispatchMessageA) DispatchMessageA_Orig = DispatchMessageA;
LRESULT WINAPI DispatchMessageA_Hook(const MSG* m) {
    if (m && TakeMessage(m)) {
        return 0;
    }
    [[clang::musttail]] return DispatchMessageA_Orig(m);
}

// Taskbar background

struct AccentPolicy {
    int state;
    int flags;
    DWORD color;  // ABGR
    int animation;
};

struct CompositionData {
    int attribute;  // 19: accent policy
    void* data;
    SIZE_T size;
};

using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, CompositionData*);
SetWindowCompositionAttribute_t SetWCA_Orig;

bool TaskbarPolicy(AccentPolicy& p) {
    if (g_cfg.taskbar == TaskbarStyle::Default) {
        return false;
    }
    COLORREF base = g_pal.bg;
    DWORD alpha = g_cfg.taskbarOpacity * 255 / 100;
    p = {};
    p.flags = 2;
    switch (g_cfg.taskbar) {
        case TaskbarStyle::Clear:
            p.state = 2;  // Transparent gradient
            break;
        case TaskbarStyle::Blur:
            p.state = 3;
            break;
        case TaskbarStyle::Acrylic:
            p.state = 4;
            alpha = std::max<DWORD>(alpha, 1);  // 0 disables the effect
            break;
        default:
            p.state = 1;
            alpha = 255;
            break;
    }
    p.color = alpha << 24 | base;
    return true;
}

bool IsTaskbar(HWND wnd) {
    WCHAR cls[40];
    return GetClassNameW(wnd, cls, ARRAYSIZE(cls)) &&
           (!wcscmp(cls, L"Shell_TrayWnd") ||
            !wcscmp(cls, L"Shell_SecondaryTrayWnd"));
}

BOOL WINAPI SetWCA_Hook(HWND wnd, CompositionData* d) {
    AccentPolicy p;
    if (d && d->attribute == 19 && d->size == sizeof(p) && IsTaskbar(wnd) &&
        TaskbarPolicy(p)) {
        CompositionData mine{19, &p, sizeof(p)};
        return SetWCA_Orig(wnd, &mine);
    }
    return SetWCA_Orig(wnd, d);
}

void NudgeTaskbars() {
    // Makes Explorer reapply its policy
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    if (tray) {
        GetWindowThreadProcessId(tray, &pid);
    }
    if (pid != GetCurrentProcessId()) {
        return;
    }
    SendNotifyMessageW(tray, WM_DWMCOLORIZATIONCOLORCHANGED, 0, 0);
    for (HWND w = nullptr;
         (w = FindWindowExW(nullptr, w, L"Shell_SecondaryTrayWnd", nullptr));) {
        SendNotifyMessageW(w, WM_DWMCOLORIZATIONCOLORCHANGED, 0, 0);
    }
}

// Volume panel and hotkeys, in a separate windhawk.exe process

#include <audiopolicy.h>
#include <endpointvolume.h>
#include <functiondiscoverykeys_devpkey.h>
#include <mmdeviceapi.h>
#include <roapi.h>
#include <winstring.h>

enum class Role { None, Paint, ToolLauncher, Tool };

constexpr WCHAR kToastClass[] = L"Win10RefreshToast";
constexpr UINT WM_TRAY = WM_APP + 1;
constexpr UINT WM_VOLUME_CHANGED = WM_APP + 3;
constexpr UINT WM_DEVICE_CHANGED = WM_APP + 4;
constexpr UINT WM_RELOAD = WM_APP + 5;
constexpr UINT_PTR TIMER_FRAME = 1, TIMER_HOVER = 2, TIMER_TOAST = 3,
                   TIMER_ICON = 4;

template <class T>
class Com {
   public:
    Com() = default;
    Com(const Com& o) : p(o.p) {
        if (p) {
            p->AddRef();
        }
    }
    Com(Com&& o) noexcept : p(o.p) { o.p = nullptr; }
    Com& operator=(Com o) noexcept {
        std::swap(p, o.p);
        return *this;
    }
    ~Com() { Reset(); }
    void Reset() {
        if (T* old = p) {
            p = nullptr;
            old->Release();
        }
    }
    T** Put() {
        Reset();
        return &p;
    }
    T* operator->() const { return p; }
    T* Get() const { return p; }
    explicit operator bool() const { return p; }

   private:
    T* p = nullptr;
};

template <class T>
struct ComBase : T {
    LONG refs = 1;
    IFACEMETHODIMP QueryInterface(REFIID id, void** out) override {
        if (id == __uuidof(IUnknown) || id == __uuidof(T)) {
            *out = this;
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() override {
        return InterlockedIncrement(&refs);
    }
    IFACEMETHODIMP_(ULONG) Release() override {
        LONG r = InterlockedDecrement(&refs);
        if (!r) {
            delete this;
        }
        return r;
    }
    virtual ~ComBase() = default;
};

// IAudioMeterInformation, missing from the headers
struct IPeakMeter : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float*) = 0;
};
constexpr IID IID_PeakMeter = {
    0xc02216f6, 0x8c67, 0x4b5b, {0x9d, 0x00, 0xd0, 0x08, 0xe7, 0x3e, 0x00, 0x64}};

// Undocumented
constexpr IID IID_PolicyConfig = {
    0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
struct IPolicyConfig : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, int, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, int, INT64*,
                                                          INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, int, void*,
                                                       void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, int, void*,
                                                       void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR, ERole) = 0;
};
constexpr CLSID CLSID_PolicyConfigClient = {
    0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};

// Undocumented, per-app output device
struct IAudioRouting : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Unused01() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused02() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused03() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused04() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused05() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused06() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused07() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused08() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused09() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused10() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused11() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused12() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused13() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused14() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused15() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused16() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused17() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused18() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unused19() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpoint(UINT pid, EDataFlow flow,
                                                  ERole role, HSTRING id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetEndpoint(UINT pid, EDataFlow flow,
                                                  ERole role, HSTRING* id) = 0;
};
constexpr IID IID_AudioRouting = {
    0x2a59116d, 0x6c4f, 0x45e0, {0xa7, 0x4f, 0x70, 0x7e, 0x3f, 0xef, 0x92, 0x58}};
constexpr IID IID_AudioRouting21H2 = {
    0xab3d4648, 0xe242, 0x459f, {0xb0, 0x2f, 0x54, 0x1c, 0x70, 0x30, 0x63, 0x24}};

struct ToolSettings {
    bool enabled, ownIcon, builtinIcon, meters;
    int step, width, menuDelay;
    std::wstring hotkeys[5];  // panel, mic, pin, fade, theme
};

struct Device {
    std::wstring id, name;
    bool current;
};

struct Row {
    std::wstring key, name;
    HICON icon = nullptr;
    DWORD pid = 0;
    std::vector<Com<ISimpleAudioVolume>> volumes;
    std::vector<Com<IPeakMeter>> meters;
    float volume = 0, shown = -1, peak = 0, hover = 0;
    bool mute = false;
    RECT rc{}, muteRc{}, trackRc{};
};

enum class Hit { None, Header, DeviceItem, Mute, Slider, Row, Link };

struct Target {
    Hit hit = Hit::None;
    int index = -1;
    bool operator==(const Target&) const = default;
};

struct Panel {
    ToolSettings cfg;
    HWND wnd, toast;
    HANDLE thread;
    UINT taskbarCreated;
    bool visible, menuOpen, devicesOpen, light;
    ULONGLONG hiddenAt, sessionsAt, volumesAt;
    int dpi;
    SIZE size;
    HDC backDC;
    HBITMAP back;
    HFONT font, small, big, glyph;
    int fontDpi;

    Com<IMMDeviceEnumerator> devices;
    Com<IMMNotificationClient> deviceEvents;
    Com<IAudioEndpointVolume> master;
    Com<IPeakMeter> masterMeter;
    Com<IAudioEndpointVolumeCallback> volumeEvents;
    std::wstring deviceId, deviceName;

    std::vector<Device> list;
    std::vector<Row> rows;  // rows[0] is the master volume
    RECT headerRc, linkRc[2];
    std::vector<RECT> deviceRc;
    Target hot;
    int selected, drag;

    NOTIFYICONDATAW nid;
    bool trayAdded, rawInput;
    bool iconFallback;
    int iconTries;
    bool ignoreClick;
    int trayState;

    std::wstring toastText;
    float toastValue;
    int toastAlpha;

    std::vector<HWND> faded;
    UINT oldMenuDelay;
    bool menuDelaySet;
} g_panel{};

int S(int v) {
    return MulDiv(v, g_panel.dpi, 96);
}

void LoadToolSettings() {
    LoadSettings();
    ToolSettings& c = g_panel.cfg;
    c.enabled = Wh_GetIntSetting(L"volume.enabled");
    c.ownIcon = GetStr(L"volume.icon") == L"own";
    c.builtinIcon = g_cfg.takeOverIcon;
    c.meters = Wh_GetIntSetting(L"volume.meters");
    c.step = std::clamp(Wh_GetIntSetting(L"volume.step"), 1, 20);
    c.width = std::clamp(Wh_GetIntSetting(L"volume.width"), 260, 640);
    c.menuDelay = std::clamp(Wh_GetIntSetting(L"motion.menuDelay"), -1, 2000);
    c.hotkeys[0] = c.enabled ? GetStr(L"volume.hotkey") : L"";
    c.hotkeys[1] = GetStr(L"hotkeys.micMute");
    c.hotkeys[2] = GetStr(L"hotkeys.pin");
    c.hotkeys[3] = GetStr(L"hotkeys.fade");
    c.hotkeys[4] = GetStr(L"hotkeys.theme");
}

void RefreshPanelColors() {
    Panel& p = g_panel;
    p.light = RegDword(kPersonalize, L"SystemUsesLightTheme", 0);
    g_pal = MakePalette();
    if (p.light) {
        COLORREF accent =
            RegDword(L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                     0xFFD47800) &
            0xFFFFFF;
        g_pal = {Hex(0xF3F3F3), Hex(0xFFFFFF), Hex(0xE6E6E6), Hex(0xDADADA),
                 Hex(0xCFCFCF), Hex(0xC4C4C4), Hex(0xDDDDDD), Hex(0x1A1A1A),
                 Hex(0x5F5F5F), accent, 0, Hex(0xE0E0E0), Hex(0xE0E0E0),
                 Hex(0xEAEAEA)};
        g_pal.onAccent = Luma(accent) > 140 ? 0 : RGB(255, 255, 255);
    }
    // "Show accent color on Start, taskbar and action center"
    COLORREF shades[8];
    DWORD cb = sizeof(shades);
    if (RegDword(kPersonalize, L"ColorPrevalence", 0) &&
        !RegGetValueW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer"
                      L"\\Accent",
                      L"AccentPalette", RRF_RT_REG_BINARY, nullptr, shades,
                      &cb)) {
        // The taskbar uses the fifth shade
        COLORREF white = RGB(255, 255, 255);
        g_pal.bg = shades[4] & 0xFFFFFF;
        g_pal.text = white;
        g_pal.dim = Mix(g_pal.bg, white, 160);
        g_pal.border = Mix(g_pal.bg, white, 90);
        g_pal.soft = Mix(g_pal.bg, white, 40);
        g_pal.hover = Mix(g_pal.bg, white, 26);
        g_pal.accent = shades[1] & 0xFFFFFF;
    }
}

// Audio

struct VolumeEvents : ComBase<IAudioEndpointVolumeCallback> {
    IFACEMETHODIMP OnNotify(AUDIO_VOLUME_NOTIFICATION_DATA*) override {
        PostMessageW(g_panel.wnd, WM_VOLUME_CHANGED, 0, 0);
        return S_OK;
    }
};

struct DeviceEvents : ComBase<IMMNotificationClient> {
    static HRESULT Notify() {
        PostMessageW(g_panel.wnd, WM_DEVICE_CHANGED, 0, 0);
        return S_OK;
    }
    IFACEMETHODIMP OnDeviceStateChanged(LPCWSTR, DWORD) override {
        return Notify();
    }
    IFACEMETHODIMP OnDeviceAdded(LPCWSTR) override { return Notify(); }
    IFACEMETHODIMP OnDeviceRemoved(LPCWSTR) override { return Notify(); }
    IFACEMETHODIMP OnDefaultDeviceChanged(EDataFlow flow, ERole role,
                                          LPCWSTR) override {
        return flow == eRender && role == eMultimedia ? Notify() : S_OK;
    }
    IFACEMETHODIMP OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        return S_OK;
    }
};

std::wstring DeviceId(IMMDevice* d) {
    PWSTR s = nullptr;
    std::wstring r;
    if (SUCCEEDED(d->GetId(&s))) {
        r = s;
        CoTaskMemFree(s);
    }
    return r;
}

std::wstring DeviceName(IMMDevice* d) {
    Com<IPropertyStore> store;
    std::wstring r = L"Playback device";
    if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, store.Put()))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName, &v)) &&
            v.vt == VT_LPWSTR) {
            r = v.pwszVal;
        }
        PropVariantClear(&v);
    }
    return r;
}

void CloseMaster() {
    Panel& p = g_panel;
    if (p.master && p.volumeEvents) {
        p.master->UnregisterControlChangeNotify(p.volumeEvents.Get());
    }
    p.master.Reset();
    p.masterMeter.Reset();
}

void OpenMaster() {
    Panel& p = g_panel;
    CloseMaster();
    p.deviceId.clear();
    p.deviceName = L"No playback device";
    Com<IMMDevice> d;
    if (!p.devices || FAILED(p.devices->GetDefaultAudioEndpoint(
                          eRender, eMultimedia, d.Put()))) {
        return;
    }
    p.deviceId = DeviceId(d.Get());
    p.deviceName = DeviceName(d.Get());
    if (SUCCEEDED(d->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                              nullptr, (void**)p.master.Put()))) {
        p.master->RegisterControlChangeNotify(p.volumeEvents.Get());
    }
    d->Activate(IID_PeakMeter, CLSCTX_ALL, nullptr,
                (void**)p.masterMeter.Put());
}

void ListDevices() {
    Panel& p = g_panel;
    p.list.clear();
    Com<IMMDeviceCollection> c;
    UINT n = 0;
    if (!p.devices || FAILED(p.devices->EnumAudioEndpoints(
                          eRender, DEVICE_STATE_ACTIVE, c.Put())) ||
        FAILED(c->GetCount(&n))) {
        return;
    }
    for (UINT i = 0; i < n; i++) {
        Com<IMMDevice> d;
        if (SUCCEEDED(c->Item(i, d.Put()))) {
            std::wstring id = DeviceId(d.Get());
            p.list.push_back({id, DeviceName(d.Get()), id == p.deviceId});
        }
    }
}

void SetDefaultDevice(const std::wstring& id) {
    Com<IPolicyConfig> pc;
    if (SUCCEEDED(CoCreateInstance(CLSID_PolicyConfigClient, nullptr,
                                   CLSCTX_ALL, IID_PolicyConfig,
                                   (void**)pc.Put()))) {
        pc->SetDefaultEndpoint(id.c_str(), eConsole);
        pc->SetDefaultEndpoint(id.c_str(), eMultimedia);
        pc->SetDefaultEndpoint(id.c_str(), eCommunications);
    }
}

Com<IAudioRouting> OpenRouting() {
    Com<IAudioRouting> r;
    PCWSTR name = L"Windows.Media.Internal.AudioPolicyConfig";
    HSTRING cls = nullptr;
    if (SUCCEEDED(WindowsCreateString(name, (UINT32)wcslen(name), &cls))) {
        if (FAILED(RoGetActivationFactory(cls, IID_AudioRouting21H2,
                                          (void**)r.Put()))) {
            RoGetActivationFactory(cls, IID_AudioRouting, (void**)r.Put());
        }
        WindowsDeleteString(cls);
    }
    return r;
}

std::wstring RoutingId(const std::wstring& id) {
    return L"\\\\?\\SWD#MMDEVAPI#" + id +
           L"#{e6327cad-dcec-4949-ae8a-991e976a79d2}";
}

std::wstring GetAppDevice(DWORD pid) {
    std::wstring r;
    Com<IAudioRouting> routing = OpenRouting();
    HSTRING h = nullptr;
    if (routing &&
        SUCCEEDED(routing->GetEndpoint(pid, eRender, eMultimedia, &h)) && h) {
        r = WindowsGetStringRawBuffer(h, nullptr);
        WindowsDeleteString(h);
    }
    return r;
}

void SetAppDevice(DWORD pid, const std::wstring& id) {
    Com<IAudioRouting> routing = OpenRouting();
    if (!routing) {
        return;
    }
    HSTRING h = nullptr;
    if (!id.empty()) {
        std::wstring full = RoutingId(id);
        WindowsCreateString(full.c_str(), (UINT32)full.size(), &h);
    }
    routing->SetEndpoint(pid, eRender, eConsole, h);
    routing->SetEndpoint(pid, eRender, eMultimedia, h);
    WindowsDeleteString(h);
}

std::wstring FileDescription(const std::wstring& path) {
    DWORD zero, cb = GetFileVersionInfoSizeW(path.c_str(), &zero);
    if (cb) {
        std::vector<BYTE> buf(cb);
        struct {
            WORD lang, page;
        }* tr;
        UINT len;
        if (GetFileVersionInfoW(path.c_str(), 0, cb, buf.data()) &&
            VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation",
                           (void**)&tr, &len) &&
            len >= 4) {
            WCHAR key[64];
            swprintf(key, ARRAYSIZE(key),
                     L"\\StringFileInfo\\%04x%04x\\FileDescription", tr->lang,
                     tr->page);
            PWSTR s;
            if (VerQueryValueW(buf.data(), key, (void**)&s, &len) && len > 1 &&
                *s) {
                return s;
            }
        }
    }
    std::wstring name = PathFindFileNameW(path.c_str());
    if (size_t dot = name.rfind(L'.'); dot != name.npos) {
        name.resize(dot);
    }
    return name;
}

std::wstring ProcessPath(DWORD pid) {
    WCHAR buf[1024];
    DWORD n = ARRAYSIZE(buf);
    std::wstring r;
    if (HANDLE h =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        if (QueryFullProcessImageNameW(h, 0, buf, &n)) {
            r.assign(buf, n);
        }
        CloseHandle(h);
    }
    return r;
}

void FreeRows(std::vector<Row>& rows) {
    for (Row& r : rows) {
        if (r.icon) {
            DestroyIcon(r.icon);
        }
    }
    rows.clear();
}

void ReadVolumes() {
    Panel& p = g_panel;
    for (size_t i = 0; i < p.rows.size(); i++) {
        Row& r = p.rows[i];
        BOOL mute = FALSE;
        if (!i) {
            if (p.master) {
                p.master->GetMasterVolumeLevelScalar(&r.volume);
                p.master->GetMute(&mute);
                r.mute = mute;
            }
        } else if (!r.volumes.empty()) {
            r.volumes[0]->GetMasterVolume(&r.volume);
            r.volumes[0]->GetMute(&mute);
            r.mute = mute;
        }
    }
}

// Returns true if the set of rows changed.
bool ListSessions() {
    Panel& p = g_panel;
    std::vector<Row> rows(1);
    rows[0].key = L"master";
    rows[0].name = p.deviceName;

    Com<IMMDevice> dev;
    Com<IAudioSessionManager2> mgr;
    Com<IAudioSessionEnumerator> en;
    int n = 0;
    if (p.devices &&
        SUCCEEDED(p.devices->GetDefaultAudioEndpoint(eRender, eMultimedia,
                                                     dev.Put())) &&
        SUCCEEDED(dev->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL,
                                nullptr, (void**)mgr.Put())) &&
        SUCCEEDED(mgr->GetSessionEnumerator(en.Put()))) {
        en->GetCount(&n);
    }
    for (int i = 0; i < n; i++) {
        Com<IAudioSessionControl> c;
        Com<IAudioSessionControl2> c2;
        Com<ISimpleAudioVolume> vol;
        Com<IPeakMeter> meter;
        AudioSessionState state;
        if (FAILED(en->GetSession(i, c.Put())) ||
            FAILED(c->GetState(&state)) || state == AudioSessionStateExpired ||
            FAILED(c->QueryInterface(__uuidof(IAudioSessionControl2),
                                     (void**)c2.Put())) ||
            FAILED(c->QueryInterface(__uuidof(ISimpleAudioVolume),
                                     (void**)vol.Put()))) {
            continue;
        }
        c->QueryInterface(IID_PeakMeter,
                          (void**)meter.Put());
        DWORD pid = 0;
        c2->GetProcessId(&pid);
        bool system = c2->IsSystemSoundsSession() == S_OK;
        std::wstring path = system ? L"" : ProcessPath(pid);
        std::wstring key =
            system ? L"system" : path.empty() ? std::to_wstring(pid) : path;

        auto it = std::find_if(rows.begin() + 1, rows.end(),
                               [&](const Row& r) { return r.key == key; });
        if (it == rows.end()) {
            Row r;
            r.key = key;
            r.pid = pid;
            auto old = std::find_if(p.rows.begin(), p.rows.end(),
                                    [&](const Row& o) { return o.key == key; });
            if (old != p.rows.end()) {
                r.name = old->name;
                r.icon = old->icon;
                r.shown = old->shown;
                r.hover = old->hover;
                r.peak = old->peak;
                old->icon = nullptr;
            } else if (system) {
                r.name = L"System sounds";
            } else if (!path.empty()) {
                r.name = FileDescription(path);
                SHFILEINFOW fi{};
                if (SHGetFileInfoW(path.c_str(), 0, &fi, sizeof(fi),
                                   SHGFI_ICON | SHGFI_LARGEICON)) {
                    r.icon = fi.hIcon;
                }
            } else {
                r.name = L"Process " + key;
            }
            rows.push_back(std::move(r));
            it = rows.end() - 1;
        }
        it->volumes.push_back(std::move(vol));
        if (meter) {
            it->meters.push_back(std::move(meter));
        }
    }
    std::sort(rows.begin() + 1, rows.end(), [](const Row& a, const Row& b) {
        bool sa = a.key == L"system", sb = b.key == L"system";
        return sa != sb ? sb : _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
    });
    if (!p.rows.empty()) {
        rows[0].shown = p.rows[0].shown;
        rows[0].hover = p.rows[0].hover;
        rows[0].peak = p.rows[0].peak;
    }
    bool changed = rows.size() != p.rows.size();
    for (size_t i = 0; !changed && i < rows.size(); i++) {
        changed = rows[i].key != p.rows[i].key;
    }
    if (!changed) {
        for (size_t i = 0; i < rows.size(); i++) {
            rows[i].rc = p.rows[i].rc;
            rows[i].muteRc = p.rows[i].muteRc;
            rows[i].trackRc = p.rows[i].trackRc;
        }
    }
    FreeRows(p.rows);
    p.rows = std::move(rows);
    ReadVolumes();
    return changed;
}

void SetRowVolume(int i, float v) {
    Panel& p = g_panel;
    if (i < 0 || i >= (int)p.rows.size()) {
        return;
    }
    v = std::clamp(v, 0.f, 1.f);
    Row& r = p.rows[i];
    r.volume = v;
    if (!i) {
        if (p.master) {
            p.master->SetMasterVolumeLevelScalar(v, nullptr);
            if (r.mute && v > 0) {
                p.master->SetMute(FALSE, nullptr);
                r.mute = false;
            }
        }
        return;
    }
    for (auto& s : r.volumes) {
        s->SetMasterVolume(v, nullptr);
        if (r.mute && v > 0) {
            s->SetMute(FALSE, nullptr);
        }
    }
    r.mute = r.mute && v <= 0;
}

void ToggleRowMute(int i) {
    Panel& p = g_panel;
    if (i < 0 || i >= (int)p.rows.size()) {
        return;
    }
    Row& r = p.rows[i];
    r.mute = !r.mute;
    if (!i) {
        if (p.master) {
            p.master->SetMute(r.mute, nullptr);
        }
    } else {
        for (auto& s : r.volumes) {
            s->SetMute(r.mute, nullptr);
        }
    }
}

// Drawing

constexpr PCWSTR kVolumeGlyphs[] = {L"\uE74F", L"\uE992", L"\uE993", L"\uE994",
                                    L"\uE995"};

int VolumeLevel(float v, bool mute) {
    return mute ? 0 : v <= .005f ? 1 : v < .34f ? 2 : v < .67f ? 3 : 4;
}

void EnsureFonts() {
    Panel& p = g_panel;
    if (p.font && p.fontDpi == p.dpi) {
        return;
    }
    for (HFONT* f : {&p.font, &p.small, &p.big, &p.glyph}) {
        if (*f) {
            DeleteObject(*f);
        }
    }
    auto make = [](int px, PCWSTR face) {
        return CreateFontW(-S(px), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                           0, 0, CLEARTYPE_QUALITY, 0, face);
    };
    p.font = make(15, L"Segoe UI");
    p.big = make(24, L"Segoe UI");
    p.small = make(12, L"Segoe UI");
    p.glyph = make(20, L"Segoe MDL2 Assets");
    p.fontDpi = p.dpi;
}

void Text(HDC dc, HFONT font, PCWSTR s, RECT rc, COLORREF c, UINT fmt) {
    HGDIOBJ old = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, c);
    DrawTextW(dc, s, -1, &rc,
              fmt | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX |
                  DT_END_ELLIPSIS);
    SelectObject(dc, old);
}

void Layout() {
    Panel& p = g_panel;
    int w = S(p.cfg.width), pad = S(12), y = 1;
    p.headerRc = {1, y, w - 1, y + S(42)};
    y = p.headerRc.bottom;
    p.deviceRc.clear();
    if (p.devicesOpen) {
        for (size_t i = 0; i < p.list.size(); i++) {
            p.deviceRc.push_back({1, y, w - 1, y + S(32)});
            y += S(32);
        }
        y += S(4);
    }
    auto place = [&](Row& r, int h, int trackY) {
        r.rc = {1, y, w - 1, y + h};
        r.muteRc = {pad, y + h / 2 - S(14), pad + S(28), y + h / 2 + S(14)};
        int cy = y + trackY;
        r.trackRc = {pad + S(42), cy - S(1), w - pad - S(50), cy + S(1)};
        y += h;
    };
    for (size_t i = 0; i < p.rows.size(); i++) {
        place(p.rows[i], i ? S(50) : S(56), i ? S(34) : S(28));
        if (!i) {
            y += S(9);  // Separator
        }
    }
    y += S(9);
    int half = w / 2;
    p.linkRc[0] = {1, y, half, y + S(36)};
    p.linkRc[1] = {half, y, w - 1, y + S(36)};
    y += S(36) + 1;
    p.size = {w, y};
}

void PaintRow(HDC dc, int i) {
    Panel& p = g_panel;
    Row& r = p.rows[i];
    const Palette& c = g_pal;
    bool hot = p.hot.index == i && (p.hot.hit == Hit::Row ||
                                    p.hot.hit == Hit::Slider ||
                                    p.hot.hit == Hit::Mute);
    Fill(dc, r.rc, c.bg);
    if (hot || p.selected == i) {
        Fill(dc, r.rc, c.hover);
    }
    bool muteHot = hot && p.hot.hit == Hit::Mute;
    if (i && r.icon && !r.mute && !muteHot) {
        int s = S(22);
        DrawIconEx(dc, (r.muteRc.left + r.muteRc.right - s) / 2,
                   (r.muteRc.top + r.muteRc.bottom - s) / 2, r.icon, s, s, 0,
                   nullptr, DI_NORMAL);
    } else {
        Text(dc, p.glyph, kVolumeGlyphs[VolumeLevel(r.volume, r.mute)],
             r.muteRc, r.mute ? c.dim : c.text, DT_CENTER);
    }
    if (i) {
        RECT t{r.trackRc.left, r.rc.top + S(4), r.rc.right - S(8),
               r.rc.top + S(23)};
        Text(dc, p.small, r.name.c_str(), t, r.mute ? c.dim : c.text, 0);
    }

    float shown = r.shown < 0 ? r.volume : r.shown;
    RECT t = r.trackRc;
    int len = t.right - t.left, x = t.left + (int)std::lround(len * shown);
    COLORREF fill = r.mute ? c.border : c.accent;
    Fill(dc, t, c.border);
    Fill(dc, {t.left, t.top, x, t.bottom}, fill);
    if (p.cfg.meters && !r.mute && r.peak > .003f) {
        int m = t.left + (int)(len * shown * std::min(1.f, r.peak));
        COLORREF bright = Mix(c.accent, c.text, 150);
        Fill(dc, {t.left, t.top, std::max(m, (int)t.left + 2), t.bottom},
             bright);
    }
    int cy = (t.top + t.bottom) / 2, half = S(i ? 9 : 12);
    COLORREF thumb =
        Mix(r.mute ? c.dim : c.accent, c.text, (int)(200 * r.hover));
    RECT pill{x - S(4), cy - half, x - S(4) + S(8), cy + half};
    RoundBox(dc, pill, S(4), thumb, thumb);

    WCHAR num[8];
    swprintf(num, ARRAYSIZE(num), L"%d", (int)std::lround(r.volume * 100));
    RECT n{t.right + S(8), cy - S(16), r.rc.right - S(10), cy + S(16)};
    Text(dc, i ? p.font : p.big, num, n, r.mute ? c.dim : c.text,
         DT_RIGHT | DT_NOCLIP);
}

void PaintPanel(HDC dc) {
    Panel& p = g_panel;
    const Palette& c = g_pal;
    RECT all{0, 0, p.size.cx, p.size.cy};
    Fill(dc, all, c.bg);

    if (p.hot.hit == Hit::Header) {
        Fill(dc, p.headerRc, c.hover);
    }
    RECT t = p.headerRc;
    t.left += S(16);
    t.right -= S(40);
    Text(dc, p.font, p.deviceName.c_str(), t, c.text, 0);
    RECT chev{p.headerRc.right - S(42), t.top, p.headerRc.right, t.bottom};
    DrawShape(dc, chev, S_Chevron, S(13), p.devicesOpen, 0, 0, c.dim);

    for (size_t i = 0; i < p.deviceRc.size(); i++) {
        RECT r = p.deviceRc[i];
        if (p.hot == Target{Hit::DeviceItem, (int)i}) {
            Fill(dc, r, c.hover);
        }
        if (p.list[i].current) {
            Fill(dc, {r.left + S(3), r.top + S(9), r.left + S(6),
                      r.bottom - S(9)}, c.accent);
        }
        r.left += S(16);
        r.right -= S(8);
        Text(dc, p.small, p.list[i].name.c_str(), r,
             p.list[i].current ? c.text : c.dim, 0);
    }
    for (size_t i = 0; i < p.rows.size(); i++) {
        PaintRow(dc, (int)i);
    }
    if (!p.rows.empty()) {
        int y = p.rows[0].rc.bottom + S(4);
        Fill(dc, {S(14), y, p.size.cx - S(14), y + 1}, c.soft);
    }
    int y = p.linkRc[0].top - S(5);
    Fill(dc, {S(14), y, p.size.cx - S(14), y + 1}, c.soft);
    static const PCWSTR kLinks[] = {L"Sound settings", L"Playback devices"};
    for (int i = 0; i < 2; i++) {
        bool hot = p.hot == Target{Hit::Link, i};
        if (hot) {
            Fill(dc, p.linkRc[i], c.hover);
        }
        Text(dc, p.small, kLinks[i], p.linkRc[i], hot ? c.text : c.dim,
             DT_CENTER);
    }
    Frame(dc, all, c.border);
}

void EnsureBackBuffer() {
    Panel& p = g_panel;
    BITMAP bm{};
    if (p.back) {
        GetObjectW(p.back, sizeof(bm), &bm);
    }
    if (bm.bmWidth == p.size.cx && bm.bmHeight == p.size.cy) {
        return;
    }
    if (!p.backDC) {
        p.backDC = CreateCompatibleDC(nullptr);
    }
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), p.size.cx, -p.size.cy, 1, 32,
                    BI_RGB};
    void* bits;
    HBITMAP bmp =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    SelectObject(p.backDC, bmp);
    if (p.back) {
        DeleteObject(p.back);
    }
    p.back = bmp;
}

void FreeBackBuffer() {
    Panel& p = g_panel;
    if (p.backDC) {
        DeleteDC(p.backDC);
        p.backDC = nullptr;
    }
    if (p.back) {
        DeleteObject(p.back);
        p.back = nullptr;
    }
}

// Tray icon

HICON MakeTrayIcon(int level) {
    int s = GetSystemMetricsForDpi(SM_CXSMICON, GetDpiForSystem());
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), s, -s, 1, 32, BI_RGB};
    DWORD* px;
    HBITMAP color =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
    HBITMAP mask = CreateBitmap(s, s, 1, 1, nullptr);
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ oldBmp = SelectObject(dc, color);
    HFONT f = CreateFontW(-s, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0,
                          0, ANTIALIASED_QUALITY, 0, L"Segoe MDL2 Assets");
    HGDIOBJ oldFont = SelectObject(dc, f);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    RECT rc{0, 0, s, s};
    DrawTextW(dc, kVolumeGlyphs[level], -1, &rc,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);
    GdiFlush();
    // Brightness is the coverage
    bool light = RegDword(kPersonalize, L"SystemUsesLightTheme", 0);
    for (int i = 0; i < s * s; i++) {
        DWORD a = px[i] >> 8 & 255;
        px[i] = a << 24 | (light ? 0 : a * 0x010101);
    }
    SelectObject(dc, oldFont);
    SelectObject(dc, oldBmp);
    DeleteDC(dc);
    DeleteObject(f);
    ICONINFO ii{TRUE, 0, 0, mask, color};
    HICON icon = CreateIconIndirect(&ii);
    DeleteObject(mask);
    DeleteObject(color);
    return icon;
}

void UpdateTray(bool force) {
    Panel& p = g_panel;
    if (!p.cfg.enabled || !(p.cfg.ownIcon || p.iconFallback)) {
        if (p.trayAdded) {
            Shell_NotifyIconW(NIM_DELETE, &p.nid);
            p.trayAdded = false;
        }
        return;
    }
    float v = 0;
    BOOL mute = TRUE;
    if (p.master) {
        p.master->GetMasterVolumeLevelScalar(&v);
        p.master->GetMute(&mute);
    }
    int pct = (int)std::lround(v * 100);
    int state = pct << 1 | (mute ? 1 : 0);
    if (!force && p.trayAdded && state == p.trayState) {
        return;
    }
    p.trayState = state;
    p.nid.cbSize = sizeof(p.nid);
    p.nid.hWnd = p.wnd;
    p.nid.uID = 1;
    p.nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_SHOWTIP;
    p.nid.uCallbackMessage = WM_TRAY;
    HICON old = p.nid.hIcon;
    p.nid.hIcon = MakeTrayIcon(VolumeLevel(v, mute));
    if (mute) {
        _snwprintf_s(p.nid.szTip, _TRUNCATE, L"%s: Muted",
                     p.deviceName.c_str());
    } else {
        _snwprintf_s(p.nid.szTip, _TRUNCATE, L"%s: %d%%", p.deviceName.c_str(),
                     pct);
    }
    if (!Shell_NotifyIconW(p.trayAdded ? NIM_MODIFY : NIM_ADD, &p.nid) &&
        p.trayAdded) {
        Shell_NotifyIconW(NIM_ADD, &p.nid);
    } else if (!p.trayAdded) {
        p.nid.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &p.nid);
    }
    p.trayAdded = true;
    if (old) {
        DestroyIcon(old);
    }
}

bool TrayRect(RECT* rc) {
    NOTIFYICONIDENTIFIER id{sizeof(id)};
    id.hWnd = g_panel.wnd;
    id.uID = 1;
    return g_panel.trayAdded && SUCCEEDED(Shell_NotifyIconGetRect(&id, rc));
}

void WatchWheel(bool on) {
    Panel& p = g_panel;
    if (on == p.rawInput) {
        return;
    }
    RAWINPUTDEVICE d{1, 2, on ? (DWORD)RIDEV_INPUTSINK : (DWORD)RIDEV_REMOVE,
                     on ? p.wnd : nullptr};
    p.rawInput = RegisterRawInputDevices(&d, 1, sizeof(d)) && on;
    if (p.rawInput) {
        SetTimer(p.wnd, TIMER_HOVER, 150, nullptr);
    } else {
        KillTimer(p.wnd, TIMER_HOVER);
    }
}

// Toast

RECT AnchorArea() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    MONITORINFO mi{sizeof(mi)};
    HMONITOR m = tray ? MonitorFromWindow(tray, MONITOR_DEFAULTTOPRIMARY)
                      : MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    GetMonitorInfoW(m, &mi);
    UINT x = 96, y = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi = (GetDpiForMonitor_t)GetProcAddress(
        LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32),
        "GetDpiForMonitor");
    if (getDpi) {
        getDpi(m, 0, &x, &y);
    }
    g_panel.dpi = (int)x;
    return mi.rcWork;
}

bool TaskbarOnTop(const RECT& work) {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromRect(&work, MONITOR_DEFAULTTOPRIMARY), &mi);
    return work.top > mi.rcMonitor.top;
}

void ShowToast(std::wstring text, float value = -1) {
    Panel& p = g_panel;
    if (p.visible) {
        return;
    }
    RECT work = AnchorArea();
    EnsureFonts();
    p.toastText = std::move(text);
    p.toastValue = value;
    int w = S(260), h = value >= 0 ? S(58) : S(42);
    int x = work.right - w;
    int y = TaskbarOnTop(work) ? work.top : work.bottom - h;
    p.toastAlpha = 255;
    SetLayeredWindowAttributes(p.toast, 0, 255, LWA_ALPHA);
    SetWindowPos(p.toast, HWND_TOPMOST, x, y, w, h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(p.toast, nullptr, FALSE);
    SetTimer(p.toast, TIMER_TOAST, 1200, nullptr);
}

LRESULT CALLBACK ToastProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    Panel& p = g_panel;
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC win = BeginPaint(wnd, &ps);
            RECT rc;
            GetClientRect(wnd, &rc);
            HDC dc;
            HPAINTBUFFER buf =
                BeginBufferedPaint(win, &rc, BPBF_COMPATIBLEBITMAP, nullptr,
                                   &dc);
            if (buf) {
                Fill(dc, rc, g_pal.bg);
                RECT t{S(14), S(4), rc.right - S(14),
                       p.toastValue >= 0 ? S(36) : rc.bottom - S(4)};
                Text(dc, p.font, p.toastText.c_str(), t, g_pal.text, 0);
                if (p.toastValue >= 0) {
                    RECT b{S(14), S(40), rc.right - S(14), S(44)};
                    RoundBox(dc, b, S(2), g_pal.border, g_pal.border);
                    b.right = b.left + (int)((b.right - b.left) * p.toastValue);
                    if (b.right > b.left + 1) {
                        RoundBox(dc, b, S(2), g_pal.accent, g_pal.accent);
                    }
                }
                Frame(dc, rc, g_pal.border);
                EndBufferedPaint(buf, TRUE);
            }
            EndPaint(wnd, &ps);
            return 0;
        }
        case WM_TIMER:
            if (p.toastAlpha == 255) {
                SetTimer(wnd, TIMER_TOAST, 15, nullptr);
            }
            p.toastAlpha -= 28;
            if (p.toastAlpha <= 0) {
                KillTimer(wnd, TIMER_TOAST);
                ShowWindow(wnd, SW_HIDE);
            } else {
                SetLayeredWindowAttributes(wnd, 0, (BYTE)p.toastAlpha,
                                           LWA_ALPHA);
            }
            return 0;
    }
    return DefWindowProcW(wnd, msg, wp, lp);
}

void NudgeMaster(int wheel) {
    Panel& p = g_panel;
    if (!p.master || !wheel) {
        return;
    }
    static int carry;
    carry += wheel;
    int steps = carry / 30;
    if (!steps) {
        return;
    }
    carry -= steps * 30;
    float v = 0;
    p.master->GetMasterVolumeLevelScalar(&v);
    v = std::clamp(v + steps * p.cfg.step / 400.f, 0.f, 1.f);
    p.master->SetMasterVolumeLevelScalar(v, nullptr);
    if (v > 0) {
        p.master->SetMute(FALSE, nullptr);
    }
    WCHAR s[32];
    swprintf(s, ARRAYSIZE(s), L"Volume %d%%", (int)std::lround(v * 100));
    ShowToast(s, v);
}

void ToggleMasterMute() {
    Panel& p = g_panel;
    BOOL mute = FALSE;
    if (p.master && SUCCEEDED(p.master->GetMute(&mute)) &&
        SUCCEEDED(p.master->SetMute(!mute, nullptr))) {
        float v = 0;
        p.master->GetMasterVolumeLevelScalar(&v);
        WCHAR s[32];
        swprintf(s, ARRAYSIZE(s), L"Volume %d%%", (int)std::lround(v * 100));
        ShowToast(mute ? s : L"Muted", mute ? v : 0);
    }
}

void WatchBuiltinIcon(int ms) {
    g_panel.iconTries = 0;
    SetTimer(g_panel.wnd, TIMER_ICON, ms, nullptr);
}

// Falls back to a separate icon if the built-in one isn't there. Explorer may
// still be loading, so retry a few times.
void CheckBuiltinIcon() {
    Panel& p = g_panel;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT rc;
    bool ok = tray && GetPropW(tray, kTakenOver) && BuiltinIconRect(&rc);
    KillTimer(p.wnd, TIMER_ICON);
    if (p.cfg.builtinIcon && !ok && ++p.iconTries < 4) {
        SetTimer(p.wnd, TIMER_ICON, p.iconTries * 10000, nullptr);
        return;
    }
    p.iconFallback = p.cfg.builtinIcon && !ok;
    UpdateTray(true);
}

// Showing and hiding

POINT PanelPosition() {
    RECT work = AnchorArea();
    Layout();
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromRect(&work, MONITOR_DEFAULTTOPRIMARY), &mi);
    bool left = work.left > mi.rcMonitor.left;
    return {left ? work.left : work.right - g_panel.size.cx,
            TaskbarOnTop(work) ? work.top : work.bottom - g_panel.size.cy};
}

void BelowTaskbar() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (tray && (GetWindowLongW(tray, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
        SetWindowPos(g_panel.wnd, tray, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

void Animate(POINT at, bool in, int ms) {
    Panel& p = g_panel;
    BOOL on = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &on, 0);
    LARGE_INTEGER f, a, b;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&a);
    RECT work = AnchorArea();
    int dist = TaskbarOnTop(work) ? -S(40) : S(40);
    for (double t = 0; on && t < 1;) {
        double e = 1 - std::pow(1 - t, 3);
        double k = in ? e : 1 - e;
        SetLayeredWindowAttributes(p.wnd, 0, (BYTE)(255 * k), LWA_ALPHA);
        SetWindowPos(p.wnd, nullptr, at.x, at.y + (int)(dist * (1 - k)), 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        if (FAILED(DwmFlush())) {
            Sleep(8);
        }
        QueryPerformanceCounter(&b);
        t = (double)(b.QuadPart - a.QuadPart) / f.QuadPart * 1000 / ms;
    }
    if (in) {
        SetLayeredWindowAttributes(p.wnd, 0, 255, LWA_ALPHA);
        SetWindowPos(p.wnd, nullptr, at.x, at.y, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void Relayout() {
    Panel& p = g_panel;
    POINT at = PanelPosition();
    SetWindowPos(p.wnd, nullptr, at.x, at.y, p.size.cx, p.size.cy,
                 SWP_NOACTIVATE | SWP_NOZORDER);
    InvalidateRect(p.wnd, nullptr, FALSE);
}

void HidePanel() {
    Panel& p = g_panel;
    if (!p.visible) {
        return;
    }
    p.visible = false;
    p.hiddenAt = GetTickCount64();
    KillTimer(p.wnd, TIMER_FRAME);
    RECT r;
    GetWindowRect(p.wnd, &r);
    Animate({r.left, r.top}, false, 110);
    ShowWindow(p.wnd, SW_HIDE);
    p.devicesOpen = false;
    p.hot = {};
    p.drag = -1;
    FreeRows(p.rows);
    p.list.clear();
    FreeBackBuffer();
}

void ShowPanel() {
    Panel& p = g_panel;
    if (p.visible) {
        HidePanel();
        return;
    }
    if (GetTickCount64() - p.hiddenAt < 250) {
        return;  // Closed by this click
    }
    RefreshPanelColors();
    p.selected = -1;
    p.drag = -1;
    ListSessions();
    p.sessionsAt = p.volumesAt = GetTickCount64();
    for (Row& r : p.rows) {
        r.shown = r.volume;
    }
    ShowWindow(p.toast, SW_HIDE);
    POINT at = PanelPosition();
    EnsureFonts();
    SetLayeredWindowAttributes(p.wnd, 0, 0, LWA_ALPHA);
    SetWindowPos(p.wnd, HWND_TOPMOST, at.x, at.y + S(40), p.size.cx, p.size.cy,
                 SWP_SHOWWINDOW | SWP_NOACTIVATE);
    BelowTaskbar();
    p.visible = true;
    SetForegroundWindow(p.wnd);
    BelowTaskbar();
    RedrawWindow(p.wnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    Animate(at, true, 190);
    SetTimer(p.wnd, TIMER_FRAME, 15, nullptr);
}

void Frame() {
    Panel& p = g_panel;
    ULONGLONG now = GetTickCount64();
    if (p.drag < 0 && now - p.sessionsAt > 1000) {
        p.sessionsAt = now;
        if (ListSessions()) {
            p.selected = std::min(p.selected, (int)p.rows.size() - 1);
            Relayout();
        }
    } else if (p.drag < 0 && now - p.volumesAt > 200) {
        p.volumesAt = now;
        ReadVolumes();
    }
    static bool odd;
    odd = !odd;
    for (size_t i = 0; i < p.rows.size(); i++) {
        Row& r = p.rows[i];
        bool dirty = false;
        float peak = 0;
        if (p.cfg.meters && odd) {
            if (!i) {
                if (p.masterMeter) {
                    p.masterMeter->GetPeakValue(&peak);
                }
            } else {
                for (auto& m : r.meters) {
                    float v = 0;
                    m->GetPeakValue(&v);
                    peak = std::max(peak, v);
                }
            }
            float next = peak > r.peak ? peak : r.peak * .82f;
            if (next < .003f) {
                next = 0;
            }
            dirty |= std::fabs(next - r.peak) > .004f;
            r.peak = next;
        }
        if (r.shown < 0) {
            r.shown = r.volume;
        }
        float d = r.volume - r.shown;
        if (std::fabs(d) > .0005f) {
            r.shown = (int)i == p.drag || std::fabs(d) < .004f
                          ? r.volume
                          : r.shown + d * .35f;
            dirty = true;
        }
        bool hot = (int)i == p.drag ||
                   (p.hot.index == (int)i && p.hot.hit == Hit::Slider);
        float h = std::clamp(r.hover + (hot ? .16f : -.12f), 0.f, 1.f);
        if (h != r.hover) {
            r.hover = h;
            dirty = true;
        }
        if (dirty) {
            InvalidateRect(p.wnd, &r.rc, FALSE);
        }
    }
}

// Input

Target HitTest(POINT pt) {
    Panel& p = g_panel;
    if (PtInRect(&p.headerRc, pt)) {
        return {Hit::Header, 0};
    }
    for (size_t i = 0; i < p.deviceRc.size(); i++) {
        if (PtInRect(&p.deviceRc[i], pt)) {
            return {Hit::DeviceItem, (int)i};
        }
    }
    for (size_t i = 0; i < p.rows.size(); i++) {
        const Row& r = p.rows[i];
        if (PtInRect(&r.rc, pt)) {
            RECT t = r.trackRc;
            InflateRect(&t, S(10), S(11));
            return {PtInRect(&r.muteRc, pt) ? Hit::Mute
                    : PtInRect(&t, pt)      ? Hit::Slider
                                            : Hit::Row,
                    (int)i};
        }
    }
    for (int i = 0; i < 2; i++) {
        if (PtInRect(&p.linkRc[i], pt)) {
            return {Hit::Link, i};
        }
    }
    return {};
}

void DragTo(int x) {
    Panel& p = g_panel;
    const RECT& t = p.rows[p.drag].trackRc;
    SetRowVolume(p.drag, (float)(x - t.left) / (t.right - t.left));
    InvalidateRect(p.wnd, &p.rows[p.drag].rc, FALSE);
}

void RouteMenu(int row, POINT at) {
    Panel& p = g_panel;
    if (row < 1 || row >= (int)p.rows.size() || !p.rows[row].pid) {
        return;
    }
    DWORD pid = p.rows[row].pid;
    ListDevices();
    std::wstring now = GetAppDevice(pid);
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING | MF_GRAYED, 0, L"Play this app on");
    AppendMenuW(m, MF_STRING | (now.empty() ? MF_CHECKED : 0), 1,
                L"Default device");
    for (size_t i = 0; i < p.list.size(); i++) {
        bool on = !now.empty() && StrStrIW(now.c_str(), p.list[i].id.c_str());
        AppendMenuW(m, MF_STRING | (on ? MF_CHECKED : 0), 2 + i,
                    p.list[i].name.c_str());
    }
    p.menuOpen = true;
    int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, at.x, at.y, 0,
                             p.wnd, nullptr);
    p.menuOpen = false;
    DestroyMenu(m);
    if (cmd == 1) {
        SetAppDevice(pid, L"");
    } else if (cmd >= 2 && cmd - 2 < (int)p.list.size()) {
        SetAppDevice(pid, p.list[cmd - 2].id);
    }
    if (GetForegroundWindow() != p.wnd) {
        HidePanel();
    }
}

void OpenLink(int i) {
    if (i) {
        ShellExecuteW(nullptr, nullptr, L"control.exe", L"mmsys.cpl,,0",
                      nullptr, SW_SHOW);
    } else {
        ShellExecuteW(nullptr, nullptr, L"ms-settings:sound", nullptr, nullptr,
                      SW_SHOW);
    }
}

void Click(Target t, int x) {
    Panel& p = g_panel;
    switch (t.hit) {
        case Hit::Header:
            p.devicesOpen = !p.devicesOpen;
            if (p.devicesOpen) {
                ListDevices();
            }
            Relayout();
            break;
        case Hit::DeviceItem:
            SetDefaultDevice(p.list[t.index].id);
            p.devicesOpen = false;
            Relayout();
            break;
        case Hit::Mute:
            ToggleRowMute(t.index);
            InvalidateRect(p.wnd, &p.rows[t.index].rc, FALSE);
            break;
        case Hit::Slider:
            p.drag = t.index;
            SetCapture(p.wnd);
            DragTo(x);
            break;
        case Hit::Link:
            HidePanel();
            OpenLink(t.index);
            break;
        default:
            break;
    }
}

bool PanelKey(WPARAM vk) {
    Panel& p = g_panel;
    int n = (int)p.rows.size();
    int row = std::max(p.selected, 0);
    switch (vk) {
        case VK_ESCAPE:
            HidePanel();
            return true;
        case VK_DOWN:
        case VK_UP:
            p.selected = p.selected < 0 ? 0
                         : vk == VK_DOWN ? std::min(p.selected + 1, n - 1)
                                         : std::max(p.selected - 1, 0);
            break;
        case VK_LEFT:
        case VK_RIGHT:
            if (row < n) {
                SetRowVolume(row, p.rows[row].volume +
                                      (vk == VK_RIGHT ? 1 : -1) * p.cfg.step /
                                          100.f);
            }
            break;
        case 'M':
            ToggleRowMute(row);
            break;
        default:
            return false;
    }
    InvalidateRect(p.wnd, nullptr, FALSE);
    return true;
}

// Hotkeys

bool ParseHotkey(const std::wstring& s, UINT* mods, UINT* vk) {
    static const struct {
        PCWSTR name;
        UINT mod, vk;
    } kNames[] = {
        {L"CTRL", MOD_CONTROL, 0},     {L"CONTROL", MOD_CONTROL, 0},
        {L"ALT", MOD_ALT, 0},          {L"SHIFT", MOD_SHIFT, 0},
        {L"WIN", MOD_WIN, 0},          {L"SPACE", 0, VK_SPACE},
        {L"TAB", 0, VK_TAB},           {L"ENTER", 0, VK_RETURN},
        {L"ESC", 0, VK_ESCAPE},        {L"UP", 0, VK_UP},
        {L"DOWN", 0, VK_DOWN},         {L"LEFT", 0, VK_LEFT},
        {L"RIGHT", 0, VK_RIGHT},       {L"HOME", 0, VK_HOME},
        {L"END", 0, VK_END},           {L"PAGEUP", 0, VK_PRIOR},
        {L"PAGEDOWN", 0, VK_NEXT},     {L"INSERT", 0, VK_INSERT},
        {L"DELETE", 0, VK_DELETE},     {L"PAUSE", 0, VK_PAUSE},
    };
    *mods = *vk = 0;
    for (size_t i = 0; i <= s.size();) {
        size_t e = s.find(L'+', i);
        if (e == s.npos) {
            e = s.size();
        }
        std::wstring part;
        for (WCHAR c : s.substr(i, e - i)) {
            if (c != L' ') {
                part += (WCHAR)towupper(c);
            }
        }
        i = e + 1;
        if (part.empty()) {
            continue;
        }
        bool known = false;
        for (auto& n : kNames) {
            if (part == n.name) {
                *mods |= n.mod;
                *vk = n.vk ? n.vk : *vk;
                known = true;
            }
        }
        if (known) {
            continue;
        }
        int f = part[0] == L'F' && part.size() > 1 ? _wtoi(&part[1]) : 0;
        if (f >= 1 && f <= 24) {
            *vk = VK_F1 + f - 1;
        } else if (part.size() == 1) {
            *vk = LOBYTE(VkKeyScanW(towlower(part[0])));
        } else {
            return false;
        }
    }
    return *vk != 0;
}

void SetupHotkeys(bool on) {
    Panel& p = g_panel;
    for (int i = 0; i < 5; i++) {
        UnregisterHotKey(p.wnd, i + 1);
        UINT mods, vk;
        if (on && !p.cfg.hotkeys[i].empty()) {
            if (!ParseHotkey(p.cfg.hotkeys[i], &mods, &vk)) {
                Wh_Log(L"Can't read hotkey: %s", p.cfg.hotkeys[i].c_str());
            } else if (!RegisterHotKey(p.wnd, i + 1, mods | MOD_NOREPEAT, vk)) {
                Wh_Log(L"Hotkey is in use: %s", p.cfg.hotkeys[i].c_str());
                ShowToast(p.cfg.hotkeys[i] + L" is used by another program");
            }
        }
    }
}

void ToggleMic() {
    Panel& p = g_panel;
    Com<IMMDevice> d;
    Com<IAudioEndpointVolume> v;
    BOOL mute = FALSE;
    if (!p.devices ||
        FAILED(p.devices->GetDefaultAudioEndpoint(eCapture, eCommunications,
                                                  d.Put())) ||
        FAILED(d->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                           (void**)v.Put()))) {
        ShowToast(L"No microphone found");
        return;
    }
    v->GetMute(&mute);
    if (SUCCEEDED(v->SetMute(!mute, nullptr))) {
        ShowToast(mute ? L"Microphone on" : L"Microphone muted");
    }
}

HWND TargetWindow() {
    HWND w = GetAncestor(GetForegroundWindow(), GA_ROOT);
    WCHAR cls[64] = L"";
    GetClassNameW(w, cls, ARRAYSIZE(cls));
    for (PCWSTR c : {L"Progman", L"WorkerW", L"Shell_TrayWnd", kPanelClass}) {
        if (!wcscmp(cls, c)) {
            return nullptr;
        }
    }
    return w;
}

void TogglePin() {
    HWND w = TargetWindow();
    if (!w) {
        return;
    }
    bool top = GetWindowLongW(w, GWL_EXSTYLE) & WS_EX_TOPMOST;
    bool ok = SetWindowPos(w, top ? HWND_NOTOPMOST : HWND_TOPMOST, 0, 0, 0, 0,
                           SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    ShowToast(!ok    ? L"This window can't be changed"
              : top ? L"No longer on top"
                    : L"Kept on top");
}

void Unfade(HWND w) {
    SetLayeredWindowAttributes(w, 0, 255, LWA_ALPHA);
    SetWindowLongW(w, GWL_EXSTYLE,
                   GetWindowLongW(w, GWL_EXSTYLE) & ~WS_EX_LAYERED);
}

void CycleFade() {
    Panel& p = g_panel;
    HWND w = TargetWindow();
    if (!w) {
        return;
    }
    auto it = std::find(p.faded.begin(), p.faded.end(), w);
    LONG ex = GetWindowLongW(w, GWL_EXSTYLE);
    if (it == p.faded.end() && (ex & WS_EX_LAYERED)) {
        ShowToast(L"This window manages its own transparency");
        return;
    }
    BYTE a = 255;
    if (it == p.faded.end()) {
        SetWindowLongW(w, GWL_EXSTYLE, ex | WS_EX_LAYERED);
        p.faded.push_back(w);
    } else {
        GetLayeredWindowAttributes(w, nullptr, &a, nullptr);
    }
    int next = a > 230 ? 85 : a > 200 ? 70 : 100;
    if (next == 100) {
        Unfade(w);
        std::erase(p.faded, w);
    } else if (!SetLayeredWindowAttributes(w, 0, (BYTE)(next * 255 / 100),
                                           LWA_ALPHA)) {
        std::erase(p.faded, w);
        ShowToast(L"This window can't be changed");
        return;
    }
    ShowToast(L"Opacity " + std::to_wstring(next) + L"%");
}

void ToggleTheme() {
    DWORD light = !RegDword(kPersonalize, L"AppsUseLightTheme", 1);
    for (PCWSTR v : {L"AppsUseLightTheme", L"SystemUsesLightTheme"}) {
        RegSetKeyValueW(HKEY_CURRENT_USER, kPersonalize, v, REG_DWORD, &light,
                        sizeof(light));
    }
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                        (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 1000,
                        nullptr);
}

void ApplyMenuDelay(bool on) {
    Panel& p = g_panel;
    // Not saved, only lasts for the session
    if (p.menuDelaySet) {
        SystemParametersInfoW(SPI_SETMENUSHOWDELAY, p.oldMenuDelay, nullptr, 0);
        p.menuDelaySet = false;
    }
    if (on && p.cfg.menuDelay >= 0) {
        WCHAR saved[16] = L"400";
        DWORD cb = sizeof(saved);
        RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop",
                     L"MenuShowDelay", RRF_RT_REG_SZ, nullptr, saved, &cb);
        p.oldMenuDelay = wcstoul(saved, nullptr, 10);
        p.menuDelaySet = SystemParametersInfoW(
            SPI_SETMENUSHOWDELAY, p.cfg.menuDelay, nullptr, 0);
    }
}

// Window

LRESULT CALLBACK PanelProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    Panel& p = g_panel;
    if (msg == p.taskbarCreated && msg) {
        p.trayAdded = false;
        UpdateTray(true);
        WatchBuiltinIcon(5000);
        return 0;
    }
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(wnd, &ps);
            if (p.visible && !p.rows.empty()) {
                EnsureBackBuffer();
                const RECT& r = ps.rcPaint;
                IntersectClipRect(p.backDC, r.left, r.top, r.right, r.bottom);
                PaintPanel(p.backDC);
                SelectClipRgn(p.backDC, nullptr);
                BitBlt(dc, r.left, r.top, r.right - r.left, r.bottom - r.top,
                       p.backDC, r.left, r.top, SRCCOPY);
            }
            EndPaint(wnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_TIMER:
            if (wp == TIMER_FRAME && p.visible) {
                Frame();
            } else if (wp == TIMER_ICON) {
                CheckBuiltinIcon();
            } else if (wp == TIMER_HOVER) {
                RECT rc;
                POINT pt;
                GetCursorPos(&pt);
                if (!TrayRect(&rc) || !PtInRect(&rc, pt)) {
                    WatchWheel(false);
                }
            }
            return 0;
        case WM_TRAY:
            switch (LOWORD(lp)) {
                case WM_MOUSEMOVE:
                    WatchWheel(true);
                    break;
                case NIN_SELECT:
                case NIN_KEYSELECT:
                    ShowPanel();
                    break;
                case WM_MBUTTONUP:
                    ToggleMasterMute();
                    break;
                case WM_CONTEXTMENU: {
                    HMENU m = CreatePopupMenu();
                    AppendMenuW(m, MF_STRING, 1, L"Sound settings");
                    AppendMenuW(m, MF_STRING, 2, L"Playback devices");
                    SetForegroundWindow(wnd);
                    int cmd = TrackPopupMenu(
                        m, TPM_RETURNCMD | TPM_RIGHTBUTTON, GET_X_LPARAM(wp),
                        GET_Y_LPARAM(wp), 0, wnd, nullptr);
                    DestroyMenu(m);
                    if (cmd) {
                        OpenLink(cmd - 1);
                    }
                    break;
                }
            }
            return 0;
        case WM_INPUT: {
            RAWINPUT ri;
            UINT cb = sizeof(ri);
            if (GetRawInputData((HRAWINPUT)lp, RID_INPUT, &ri, &cb,
                                sizeof(RAWINPUTHEADER)) != (UINT)-1 &&
                ri.header.dwType == RIM_TYPEMOUSE &&
                (ri.data.mouse.usButtonFlags & RI_MOUSE_WHEEL)) {
                RECT rc;
                POINT pt;
                GetCursorPos(&pt);
                if (TrayRect(&rc) && PtInRect(&rc, pt)) {
                    NudgeMaster((short)ri.data.mouse.usButtonData);
                }
            }
            break;
        }
        case WM_BUILTIN_ICON:
            switch (wp) {
                case 0:  // Explorer side is ready
                    WatchBuiltinIcon(1000);
                    break;
                case WM_LBUTTONDOWN:
                    // The press already closed it
                    p.ignoreClick = p.visible ||
                                    GetTickCount64() - p.hiddenAt < 250;
                    break;
                case NIN_SELECT:
                    if (!p.ignoreClick) {
                        p.hiddenAt = 0;
                        ShowPanel();
                    } else {
                        HidePanel();
                    }
                    p.ignoreClick = false;
                    break;
                case NIN_KEYSELECT:
                    ShowPanel();
                    break;
                case WM_MBUTTONUP:
                    ToggleMasterMute();
                    break;
            }
            return 0;
        case WM_WHEEL_FROM_TASKBAR: {
            // Handled by raw input
            RECT rc;
            POINT pt;
            GetCursorPos(&pt);
            if (!(p.rawInput && TrayRect(&rc) && PtInRect(&rc, pt))) {
                NudgeMaster((short)wp);
            }
            return 0;
        }
        case WM_VOLUME_CHANGED:
            UpdateTray(false);
            return 0;
        case WM_DEVICE_CHANGED:
            OpenMaster();
            UpdateTray(true);
            if (p.visible) {
                ListDevices();
                ListSessions();
                Relayout();
            }
            return 0;
        case WM_SETTINGCHANGE:
            if (lp && !wcscmp((LPCWSTR)lp, L"ImmersiveColorSet")) {
                RefreshPanelColors();
                UpdateTray(true);
                InvalidateRect(wnd, nullptr, FALSE);
            }
            return 0;
        case WM_RELOAD:
            HidePanel();
            LoadToolSettings();
            RefreshPanelColors();
            ApplyMenuDelay(true);
            SetupHotkeys(true);
            p.iconFallback = false;
            UpdateTray(true);
            WatchBuiltinIcon(5000);
            return 0;
        case WM_HOTKEY:
            switch (wp) {
                case 1:
                    ShowPanel();
                    break;
                case 2:
                    ToggleMic();
                    break;
                case 3:
                    TogglePin();
                    break;
                case 4:
                    CycleFade();
                    break;
                case 5:
                    ToggleTheme();
                    break;
            }
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE && !p.menuOpen) {
                HidePanel();
            }
            return 0;
        case WM_MOUSEMOVE: {
            if (p.drag >= 0) {
                DragTo(GET_X_LPARAM(lp));
                return 0;
            }
            Target t = HitTest({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            if (!(t == p.hot)) {
                p.hot = t;
                InvalidateRect(wnd, nullptr, FALSE);
                TRACKMOUSEEVENT tm{sizeof(tm), TME_LEAVE, wnd, 0};
                TrackMouseEvent(&tm);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            p.hot = {};
            InvalidateRect(wnd, nullptr, FALSE);
            return 0;
        case WM_LBUTTONDOWN:
            Click(HitTest({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)}),
                  GET_X_LPARAM(lp));
            return 0;
        case WM_LBUTTONUP:
            if (p.drag >= 0) {
                p.drag = -1;
                ReleaseCapture();
            }
            return 0;
        case WM_CAPTURECHANGED:
            p.drag = -1;
            return 0;
        case WM_MBUTTONUP: {
            Target t = HitTest({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            if (t.hit == Hit::Row || t.hit == Hit::Slider ||
                t.hit == Hit::Mute) {
                ToggleRowMute(t.index);
                InvalidateRect(wnd, &p.rows[t.index].rc, FALSE);
            }
            return 0;
        }
        case WM_RBUTTONUP: {
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            Target t = HitTest(pt);
            if (t.hit == Hit::Row || t.hit == Hit::Slider ||
                t.hit == Hit::Mute) {
                ClientToScreen(wnd, &pt);
                RouteMenu(t.index, pt);
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(wnd, &pt);
            Target t = HitTest(pt);
            bool row = t.hit == Hit::Row || t.hit == Hit::Slider ||
                       t.hit == Hit::Mute;
            int i = row ? t.index : 0;
            if (i < (int)p.rows.size()) {
                SetRowVolume(i, p.rows[i].volume +
                                    GET_WHEEL_DELTA_WPARAM(wp) / 120.f *
                                        p.cfg.step / 100.f);
            }
            return 0;
        }
        case WM_KEYDOWN:
            if (PanelKey(wp)) {
                return 0;
            }
            break;
        case WM_CLOSE:
            DestroyWindow(wnd);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(wnd, msg, wp, lp);
}

DWORD WINAPI ToolThread(void*) {
    Panel& p = g_panel;
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    BufferedPaintInit();

    HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
    if (auto mode = (SetPreferredAppMode_t)GetProcAddress(
            ux, MAKEINTRESOURCEA(135))) {
        mode(1);
    }

    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpfnWndProc = PanelProc;
    wc.lpszClassName = kPanelClass;
    RegisterClassExW(&wc);
    wc.lpfnWndProc = ToastProc;
    wc.lpszClassName = kToastClass;
    RegisterClassExW(&wc);

    p.drag = p.selected = -1;
    p.dpi = (int)GetDpiForSystem();
    p.taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    RefreshPanelColors();
    DWORD ex = WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_LAYERED;
    p.toast = CreateWindowExW(ex | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                              kToastClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr,
                              nullptr, inst, nullptr);
    p.wnd = CreateWindowExW(ex, kPanelClass, L"Volume", WS_POPUP, 0, 0, 0, 0,
                            nullptr, nullptr, inst, nullptr);
    if (!p.wnd) {
        return 1;
    }
    ChangeWindowMessageFilterEx(p.wnd, WM_WHEEL_FROM_TASKBAR, MSGFLT_ALLOW,
                                nullptr);
    ChangeWindowMessageFilterEx(p.wnd, p.taskbarCreated, MSGFLT_ALLOW, nullptr);

    *p.volumeEvents.Put() = new VolumeEvents;
    *p.deviceEvents.Put() = new DeviceEvents;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                   CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                   (void**)p.devices.Put()))) {
        p.devices->RegisterEndpointNotificationCallback(p.deviceEvents.Get());
    }
    OpenMaster();
    ApplyMenuDelay(true);
    SetupHotkeys(true);
    UpdateTray(true);
    WatchBuiltinIcon(5000);

    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        DispatchMessageW(&m);
    }

    SetupHotkeys(false);
    ApplyMenuDelay(false);
    for (HWND w : p.faded) {
        Unfade(w);
    }
    if (p.trayAdded) {
        Shell_NotifyIconW(NIM_DELETE, &p.nid);
    }
    FreeRows(p.rows);
    CloseMaster();
    if (p.devices) {
        p.devices->UnregisterEndpointNotificationCallback(p.deviceEvents.Get());
        p.devices.Reset();
    }
    CoUninitialize();
    return 0;
}

// Tool process, based on the "Mods as tools" pattern from the Windhawk wiki

HANDLE g_toolMutex;

Role ToolRole() {
    int argc;
    PWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) {
        return Role::None;
    }
    Role role = Role::ToolLauncher;
    for (int i = 1; i < argc; i++) {
        if (!wcscmp(argv[i], L"-service") ||
            !wcscmp(argv[i], L"-service-start") ||
            !wcscmp(argv[i], L"-service-stop")) {
            role = Role::None;
            break;
        }
        if (!wcscmp(argv[i], L"-tool-mod")) {
            role = i + 1 < argc && !wcscmp(argv[i + 1], WH_MOD_ID) ? Role::Tool
                                                                   : Role::None;
            break;
        }
    }
    LocalFree(argv);
    return role;
}

BOOL WhTool_ModInit() {
    LoadToolSettings();
    g_panel.thread = CreateThread(nullptr, 0, ToolThread, nullptr, 0, nullptr);
    return g_panel.thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    if (g_panel.wnd) {
        PostMessageW(g_panel.wnd, WM_RELOAD, 0, 0);
    }
}

void WhTool_ModUninit() {
    if (g_panel.wnd) {
        PostMessageW(g_panel.wnd, WM_CLOSE, 0, 0);
    }
    if (g_panel.thread) {
        WaitForSingleObject(g_panel.thread, 3000);
    }
}

void WINAPI ToolEntryPoint() {
    ExitThread(0);
}

BOOL StartTool() {
    g_toolMutex = CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
    if (!g_toolMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        ExitProcess(1);
    }
    if (!WhTool_ModInit()) {
        ExitProcess(1);
    }
    auto base = (BYTE*)GetModuleHandleW(nullptr);
    auto nt = (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    Wh_SetFunctionHook(base + nt->OptionalHeader.AddressOfEntryPoint,
                       (void*)ToolEntryPoint, nullptr);
    return TRUE;
}

void LaunchTool() {
    WCHAR path[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!n || n == ARRAYSIZE(path)) {
        return;
    }
    std::wstring cmd = std::wstring(L"\"") + path + L"\" -tool-mod \"" +
                       WH_MOD_ID + L"\"";
    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION,
        PHANDLE);
    auto create = (CreateProcessInternalW_t)GetProcAddress(
        GetModuleHandleW(L"kernelbase.dll"), "CreateProcessInternalW");
    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi;
    if (create && create(nullptr, path, cmd.data(), nullptr, nullptr, FALSE,
                         NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi,
                         nullptr)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

// Loading

Role g_role = Role::None;

// Follows import thunks
void* SkipThunks(void* p) {
    for (int i = 0; i < 4 && p; i++) {
        auto b = (BYTE*)p;
#ifdef _WIN64
        int skip = b[0] == 0x48 ? 1 : 0;
        if (b[skip] != 0xFF || b[skip + 1] != 0x25) {
            break;
        }
        p = *(void**)(b + skip + 6 + *(int*)(b + skip + 2));
#else
        // mov edi, edi / push ebp / mov ebp, esp / pop ebp / jmp [x]
        if (b[0] == 0x8B && b[1] == 0xFF && b[2] == 0x55 && b[3] == 0x8B &&
            b[4] == 0xEC && b[5] == 0x5D) {
            b += 6;
        }
        if (b[0] != 0xFF || b[1] != 0x25) {
            break;
        }
        p = **(void***)(b + 2);
#endif
    }
    return p;
}

std::vector<void*> g_hooked;

template <class T>
void Hook(HMODULE mod, PCSTR name, T hook, T* orig, bool skipThunks = false) {
    void* target = mod ? (void*)GetProcAddress(mod, name) : nullptr;
    if (target && skipThunks) {
        target = SkipThunks(target);
    }
    if (!target) {
        if (IS_INTRESOURCE(name)) {
            Wh_Log(L"Missing ordinal %d", (int)(uintptr_t)name);
        } else {
            Wh_Log(L"Missing %S", name);
        }
        return;
    }
    // shlwapi and propsys can share functions
    if (std::find(g_hooked.begin(), g_hooked.end(), target) != g_hooked.end()) {
        return;
    }
    g_hooked.push_back(target);
    Wh_SetFunctionHook(target, (void*)hook, (void**)orig);
}

void HookPainting() {
    HMODULE user = GetModuleHandleW(L"user32.dll");
    HMODULE gdi = GetModuleHandleW(L"gdi32.dll");
    HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
    HMODULE win32u = GetModuleHandleW(L"win32u.dll");

    g_getThemeClass =
        (GetThemeClass_t)GetProcAddress(ux, MAKEINTRESOURCEA(74));
    g_allowDarkWindow =
        (AllowDarkModeForWindow_t)GetProcAddress(ux, MAKEINTRESOURCEA(133));
    g_isDarkAllowed =
        (DarkForWindow_t)GetProcAddress(ux, MAKEINTRESOURCEA(137));
    g_setAppMode =
        (SetPreferredAppMode_t)GetProcAddress(ux, MAKEINTRESOURCEA(135));
    g_flushMenus =
        (FlushMenuThemes_t)GetProcAddress(ux, MAKEINTRESOURCEA(136));

    Hook(ux, "DrawThemeBackground", DrawThemeBackground_Hook,
         &DrawThemeBackground_Orig);
    Hook(ux, "DrawThemeBackgroundEx", DrawThemeBackgroundEx_Hook,
         &DrawThemeBackgroundEx_Orig);
    Hook(ux, "DrawThemeText", DrawThemeText_Hook, &DrawThemeText_Orig);
    Hook(ux, "DrawThemeTextEx", DrawThemeTextEx_Hook, &DrawThemeTextEx_Orig);
    Hook(ux, "DrawThemeEdge", DrawThemeEdge_Hook, &DrawThemeEdge_Orig);
    Hook(ux, "GetThemeColor", GetThemeColor_Hook, &GetThemeColor_Orig);
    Hook(ux, "GetThemeSysColor", GetThemeSysColor_Hook, &GetThemeSysColor_Orig);
    Hook(ux, "CloseThemeData", CloseThemeData_Hook, &CloseThemeData_Orig);
    Hook(ux, "IsThemeBackgroundPartiallyTransparent", IsPartTransparent_Hook,
         &IsPartTransparent_Orig);
    Hook(ux, "EnableThemeDialogTexture", EnableDlgTexture_Hook,
         &EnableDlgTexture_Orig);
    Hook(ux, MAKEINTRESOURCEA(49), OpenNcThemeData_Hook, &OpenNcThemeData_Orig);

    Hook(user, "GetSysColor", GetSysColor_Hook, &GetSysColor_Orig);
    Hook(user, "GetSysColorBrush", GetSysColorBrush_Hook,
         &GetSysColorBrush_Orig);
    Hook(user, "FillRect", FillRect_Hook, &FillRect_Orig);
    Hook(user, "FrameRect", FrameRect_Hook, &FrameRect_Orig);
    Hook(user, "DrawEdge", DrawEdge_Hook, &DrawEdge_Orig);
    Hook(user, "DrawFrameControl", DrawFrameControl_Hook,
         &DrawFrameControl_Orig);
    Hook(user, "DrawTextW", DrawTextW_Hook, &DrawTextW_Orig);
    Hook(user, "DrawTextExW", DrawTextExW_Hook, &DrawTextExW_Orig);
    Hook(gdi, "ExtTextOutW", ExtTextOutW_Hook, &ExtTextOutW_Orig);
    Hook(gdi, "ScriptTextOut", ScriptTextOut_Hook, &ScriptTextOut_Orig);
    Hook(gdi, "PatBlt", PatBlt_Hook, &PatBlt_Orig);
    Hook(gdi, "StretchBlt", StretchBlt_Hook, &StretchBlt_Orig);
    Hook(gdi, "GdiGradientFill", GdiGradientFill_Hook, &GdiGradientFill_Orig);
    Hook(gdi, "DeleteObject", DeleteObject_Hook, &DeleteObject_Orig);

    Hook(user, "DefWindowProcW", DefProc<0>::Hook, &DefProc<0>::Orig);
    Hook(user, "DefWindowProcA", DefProc<1>::Hook, &DefProc<1>::Orig);
    Hook(user, "DefDlgProcW", DlgProc<0>::Hook, &DlgProc<0>::Orig);
    Hook(user, "DefDlgProcA", DlgProc<1>::Hook, &DlgProc<1>::Orig);
    Hook(win32u, "NtUserTrackPopupMenuEx", NtUserTrackPopupMenuEx_Hook,
         &NtUserTrackPopupMenuEx_Orig);
    Hook(win32u, "NtUserCreateWindowEx", NtUserCreateWindowEx_Hook,
         &NtUserCreateWindowEx_Orig);
}

void HookSizes() {
    HMODULE shlwapi = GetModuleHandleW(L"shlwapi.dll");
    g_propsys = LoadLibraryExW(L"propsys.dll", nullptr,
                               LOAD_LIBRARY_SEARCH_SYSTEM32);
    // Resolve delay-loaded thunks first
    WCHAR warm[32];
    StrFormatByteSizeW(1, warm, ARRAYSIZE(warm));
    StrFormatKBSizeW(1, warm, ARRAYSIZE(warm));
    StrFormatByteSizeEx(1, SFBS_FLAGS_TRUNCATE_UNDISPLAYED_DECIMAL_DIGITS, warm,
                        ARRAYSIZE(warm));
    Hook(shlwapi, "StrFormatByteSizeW", StrFormatByteSizeW_Hook,
         &StrFormatByteSizeW_Orig, true);
    Hook(shlwapi, "StrFormatKBSizeW", StrFormatKBSizeW_Hook,
         &StrFormatKBSizeW_Orig, true);
    Hook(shlwapi, "StrFormatByteSizeEx", StrFormatByteSizeEx_Hook,
         &StrFormatByteSizeEx_Orig, true);
    Hook(g_propsys, MAKEINTRESOURCEA(421), PSStrFormatByteSizeW_Hook,
         &PSStrFormatByteSizeW_Orig);
    Hook(g_propsys, MAKEINTRESOURCEA(422), PSStrFormatKBSizeW_Hook,
         &PSStrFormatKBSizeW_Orig);
}

bool IsGuiProgram() {
    auto base = (BYTE*)GetModuleHandleW(nullptr);
    auto nt =
        (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    if (nt->OptionalHeader.Subsystem != IMAGE_SUBSYSTEM_WINDOWS_GUI) {
        return false;
    }
    UINT32 len = 0;
    return GetCurrentPackageFullName(&len, nullptr) ==
           APPMODEL_ERROR_NO_PACKAGE;
}

BOOL InitPaint(PCWSTR exe) {
    if (!IsGuiProgram()) {
        return FALSE;
    }
    for (const std::wstring& e : g_cfg.exclude) {
        if (!_wcsicmp(e.c_str(), exe)) {
            return FALSE;
        }
    }
    g_isExplorer = !_wcsicmp(exe, L"explorer.exe");
    g_isMmc = !_wcsicmp(exe, L"mmc.exe");

    bool paint = g_cfg.dark;
    bool wheel = g_cfg.smoothScroll;
    if (g_isExplorer) {
        g_wheelToTool = Wh_GetIntSetting(L"volume.enabled") &&
                        (g_cfg.taskbarWheel || g_cfg.takeOverIcon);
        wheel |= g_wheelToTool;
    }
    if (!paint && !wheel && !g_cfg.sizes && !g_cfg.fades) {
        return FALSE;
    }

    BuildColors();
    g_dark = WantDark();

    HMODULE user = GetModuleHandleW(L"user32.dll");
    HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
    if (paint) {
        HookPainting();
        SetAppMode(g_dark);
    } else {
        g_getThemeClass =
            (GetThemeClass_t)GetProcAddress(ux, MAKEINTRESOURCEA(74));
    }
    if (g_cfg.fades) {
        Hook(ux, "GetThemeTransitionDuration", GetTransition_Hook,
             &GetTransition_Orig);
    }
    if (g_cfg.sizes) {
        HookSizes();
    }
    if (wheel) {
        Hook(user, "DispatchMessageW", DispatchMessageW_Hook,
             &DispatchMessageW_Orig);
        Hook(user, "DispatchMessageA", DispatchMessageA_Hook,
             &DispatchMessageA_Orig);
    }
    if (g_isExplorer && g_cfg.takeOverIcon) {
        Hook(user, "SendNotifyMessageW", SendNotifyMessageW_Hook,
             &SendNotifyMessageW_Orig);
    }
    if (g_isExplorer && g_cfg.taskbar != TaskbarStyle::Default) {
        Hook(user, "SetWindowCompositionAttribute", SetWCA_Hook, &SetWCA_Orig);
    }
    return TRUE;
}

bool IsWindows11() {
    using RtlGetNtVersionNumbers_t = void(WINAPI*)(DWORD*, DWORD*, DWORD*);
    auto get = (RtlGetNtVersionNumbers_t)GetProcAddress(
        GetModuleHandleW(L"ntdll.dll"), "RtlGetNtVersionNumbers");
    DWORD major = 0, minor = 0, build = 0;
    if (get) {
        get(&major, &minor, &build);
    }
    return (build & 0xFFFF) >= 22000;
}

BOOL Wh_ModInit() {
    DWORD session;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &session) && !session) {
        return FALSE;
    }
    if (IsWindows11()) {
        return FALSE;
    }
    WCHAR path[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) {
        return FALSE;
    }
    PCWSTR exe = PathFindFileNameW(path);
    LoadSettings();
    // windhawk-mod.exe is the host process in Windhawk 2.0.
    if (!_wcsicmp(exe, L"windhawk.exe") ||
        !_wcsicmp(exe, L"windhawk-mod.exe")) {
        g_role = ToolRole();
        if (g_role == Role::Tool) {
            return StartTool();
        }
        return g_role == Role::ToolLauncher;
    }
    g_role = Role::Paint;
    return InitPaint(exe);
}

void Wh_ModAfterInit() {
    if (g_role == Role::ToolLauncher) {
        LaunchTool();
        return;
    }
    if (g_role != Role::Paint) {
        return;
    }
    if (g_dark) {
        ApplyToExisting();
    }
    if (g_isExplorer && SetWCA_Orig) {
        NudgeTaskbars();
    }
    if (g_isExplorer && g_cfg.takeOverIcon) {
        MarkTaskbar(true);
    }
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    if (g_role == Role::Tool) {
        WhTool_ModSettingsChanged();
    }
    *reload = g_role == Role::Paint;
    return TRUE;
}

void Wh_ModBeforeUninit() {
    if (g_role != Role::Paint) {
        return;
    }
    g_unloading = true;
    // Wait for scroll timers
    for (int i = 0; i < 100 && g_wheelTimers; i++) {
        Sleep(5);
    }
}

void Wh_ModUninit() {
    if (g_role == Role::Tool) {
        WhTool_ModUninit();
        ExitProcess(0);
    }
    if (g_role != Role::Paint) {
        return;
    }
    if (g_apply.thread) {
        WaitForSingleObject(g_apply.thread, INFINITE);
        CloseHandle(g_apply.thread);
    }
    if (g_dark) {
        g_dark = false;
        SetAppMode(false);
        ApplyToExisting();
    }
    if (g_isExplorer && SetWCA_Orig) {
        NudgeTaskbars();
    }
    if (g_isExplorer) {
        MarkTaskbar(false);
    }
    FreePainter();
    if (g_propsys) {
        FreeLibrary(g_propsys);
    }
    // Brushes aren't freed, windows may still use them.
}

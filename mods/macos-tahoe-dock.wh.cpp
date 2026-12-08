// ==WindhawkMod==
// @id              macos-tahoe-dock
// @name            macOS Tahoe Desktop (Liquid Glass Dock + Widgets)
// @description     Turns Windows 11 into a macOS 26 Tahoe style desktop: Liquid Glass dock with magnification and bounce, big desktop clock, menu bar, Control Center and desktop widgets
// @version         1.0.0
// @author          imammuttaqin5213-debug
// @github          https://github.com/imammuttaqin5213-debug
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lgdiplus -lgdi32 -luser32 -ladvapi32 -lshell32 -luuid -lwlanapi -lpowrprof -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# macOS Tahoe Desktop (Liquid Glass)

![macOS Tahoe Desktop: Liquid Glass dock, desktop clock, menu bar, Control Center and widgets](https://raw.githubusercontent.com/imammuttaqin5213-debug/windhawk-mods/screenshots/macos-tahoe-desktop-v3.jpg)

Turns the Windows 11 desktop into a **macOS 26 Tahoe** look: the taskbar
becomes a floating Liquid Glass dock, and the desktop gets a large lock-screen
style clock, a menu bar, a Control Center and a grid of widgets. Everything is
live and clickable.

## Dock
* **Liquid Glass**: a floating, clear, rounded dock with a specular rim and a
  glass sheen. Frosted (Sonoma/Sequoia), native Windows material or a solid
  color are also available.
* **Magnification** that follows the cursor with a smooth curve; neighbours
  grow and shift, and the dock widens.
* **Bounce** while an app is launching, and when an app asks for attention.
* **Running dots**, **app name labels** in a glass capsule, **click effect**
  and **pop-in** animation for new icons.
* **HD icons on uniform squircle plates** (can be turned off).
* **Always visible over full-screen apps**: maximized apps use the whole
  screen and the dock floats on top of them, like on macOS (can be set to
  slide away instead).
* Separator between the system buttons and the apps. The tray (clock, Wi-Fi
  and so on) is hidden by default since the menu bar shows the status; it
  can be shown as a glass capsule or plain.
* All animations run per frame at the display refresh rate and stop
  completely when idle.

## Desktop
* **Big clock** at the top center (classic or Liquid Glass digits) with the
  date above it.
* **Menu bar** at the top, laid out like macOS Tahoe: the Apple (or Windows)
  logo opens an Apple-style menu (About, System Settings, App Store, Force
  Quit, Sleep, Restart, Shut Down, Lock Screen, Log Out), then the name of the
  app in use in bold (Finder on the desktop) and working **File, Edit, View,
  Go, Window and Help** menus whose commands go to that app. On the right:
  battery, Wi-Fi, Search, Control Center, then the date and time. Apps fill
  the whole screen; optionally the bar can stay above windows instead.
* **Control Center** (top right): Wi-Fi and Bluetooth toggles, dark mode,
  battery saver, CPU / memory / disk / battery readouts, and **draggable
  brightness and volume sliders**.
* **Widget grid** (bottom left): volume and radios, battery, uptime, month
  calendar, system usage and status. Clicks open the matching Windows
  feature (Task Manager, settings pages, calendar).
* Widget labels in English or Indonesian.

## Recommended setup (to look like the screenshots)
1. Windows Settings > Personalization > Taskbar: Search **Hide**, Widgets
   **Off**. The mod centers the dock and handles taskbar auto-hide itself.
2. Windows Settings > Personalization > Colors: **Dark** mode.
3. Optional, for translucent app windows: install the
   **Translucent Windows** mod from the Windhawk catalog and set
   *Background effects* to **Acrylic blur**.
4. Optional, for the macOS minimize animation: install
   **macOS minimize animation** from the Windhawk catalog.
5. Use a dark wallpaper (for example a dark purple / indigo abstract one).

Do not enable it together with another dock mod or a Taskbar Styler theme that
changes the taskbar background.

## Notes
* Brightness control works on laptops with an internal display.
* Turning Wi-Fi / Bluetooth on or off may need the radio permission; if it is
  refused, the matching Settings page opens instead.
* Apple and macOS are trademarks of Apple Inc. This mod is not affiliated with
  Apple. The logo in the menu bar can be switched to a Windows logo.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- magnification: 170
  $name: Magnification (%)
  $description: Largest icon size under the cursor. 100 = off.
- magnifyRange: 3
  $name: Magnification range (icons)
  $description: How many neighbouring icons grow along.
- allowOverflow: false
  $name: Allow overflow
  $description: Full zoom and bounce even if icons get clipped at the top of the taskbar.
- iconSize: 26
  $name: Icon size (px)
  $description: Dock icon size. 0 = Windows default. Limited automatically to fit the taskbar height.
- iconOffsetY: 0
  $name: Icon vertical offset (px, + = down)
- dockStyle: liquidglass
  $name: Dock material
  $options:
  - liquidglass: Liquid Glass (macOS 26 Tahoe)
  - frosted: Frosted glass (macOS Sonoma/Sequoia)
  - native: Native Windows taskbar material
  - solid: Solid color
- glassColor: clear
  $name: Glass color
  $options:
  - adaptive: Adaptive, follows the wallpaper (Liquid Glass)
  - clear: Clear
  - dark: Dark clear
  - light: Light clear
  - auto: Follow the Windows theme
- glassTint: 20
  $name: Glass tint strength (%)
- solidColor: "#D91E1E1E"
  $name: Solid color (#AARRGGBB)
- specularRim: true
  $name: Specular rim and glass sheen
- cornerRadius: 0
  $name: Dock corner radius (0 = automatic)
- dockPaddingX: 6
  $name: Dock left/right padding (px)
- dockPaddingTop: 5
  $name: Dock top padding (px)
- dockBottomMargin: 2
  $name: Dock distance from the bottom (px)
- separator: true
  $name: Separator between system buttons and apps
- autoHideTaskbar: true
  $name: Maximized apps fill the whole screen
  $description: Turns on Windows taskbar auto-hide so apps use the full screen height. The previous setting comes back when the mod is turned off.
- keepDockVisible: true
  $name: Keep the dock visible
  $description: The dock never slides away; it floats over full-screen apps like on macOS. Off = the dock hides and slides in when the pointer reaches the bottom edge.
- keepSearch: false
  $name: Keep Search, Task View and Widgets buttons
  $description: Off = the dock only holds Start and apps.
- keepAlignment: false
  $name: Do not center the dock
- standardIcons: false
  $name: Use standard Windows icons (instead of HD icons)
- plainIcons: false
  $name: Original icon shapes (no uniform squircle plates)
- flatGlass: false
  $name: Flat glass (no 3D depth and shadow)
- desktopClock: true
  $name: macOS style desktop clock (top center)
- clockSize: 100
  $name: Desktop clock size (%)
- clockTop: 70
  $name: Desktop clock distance from the top (px)
- clockStyle: classic
  $name: Desktop clock style
  $options:
  - classic: Classic (clean white digits)
  - liquid: Liquid Glass (tall glass digits like iPhone)
- hideDesktopWidgets: false
  $name: Hide the menu bar, Control Center and desktop widgets
- widgetLanguage: en
  $name: Widget language
  $options:
  - en: English
  - id: Bahasa Indonesia
- menuBarLogo: apple
  $name: Menu bar logo
  $options:
  - apple: Apple logo
  - windows: Windows logo
- menuBarText: ""
  $name: Menu bar title
  $description: Bold text next to the logo. Empty = the name of the app in use (Finder on the desktop), like macOS.
- menuBarMenus: true
  $name: Menu bar menus (File, Edit, View, Window, Help)
  $description: Each opens a menu whose commands go to the app in use, with the standard Windows shortcuts. The logo opens an Apple-style menu (settings, sleep, restart, shut down, lock).
- menuBarOnTop: false
  $name: Menu bar stays above windows
  $description: Reserves its height at the top of the screen, so maximized apps start below it. Off = apps fill the whole screen and cover the menu bar, which shows on the desktop.
- indicator: dot
  $name: Running app indicator
  $options:
  - dot: Dot (macOS)
  - native: Native Windows line
- dotSize: 4
  $name: Dot size (px)
- hideHoverHighlight: true
  $name: Hide the Windows hover box
- bounceOnLaunch: true
  $name: Bounce while an app launches
- launchBounces: 6
  $name: Maximum launch bounces
- bounceOnAttention: true
  $name: Bounce when an app asks for attention
- bounceHeight: 14
  $name: Bounce height (px)
- popIn: true
  $name: Pop-in animation for new icons
- clickEffect: true
  $name: Click effect (icon shrinks briefly)
- labels: true
  $name: App name labels above icons
- trayStyle: hidden
  $name: Tray style (clock, Wi-Fi and so on)
  $options:
  - pill: Separate glass capsule
  - plain: Plain, no background
  - hidden: Hidden
- animationSpeed: 100
  $name: Animation speed (%)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include <shobjidl.h>
#include <condition_variable>
#include <deque>
#include <thread>
#include <unordered_set>
#include <initializer_list>
#include <chrono>
#include <windowsx.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <wlanapi.h>
#include <powrprof.h>
#include <winrt/Windows.Devices.Radios.h>

namespace Gdiplus {
using std::max;
using std::min;
}  // namespace Gdiplus
#include <gdiplus.h>

using namespace winrt::Windows::UI::Xaml;
namespace wf = winrt::Windows::Foundation;
namespace wu = winrt::Windows::UI;
using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;

constexpr double kPi = 3.14159265358979323846;

////////////////////////////////////////////////////////////////////////////////
// Settings

enum class DockMaterial { LiquidGlass, Frosted, Native, Solid };
enum class TrayStyle { Pill, Plain, Hidden };

struct ModSettings {
    double magnification = 1.7;
    double range = 3;
    bool allowOverflow = false;
    double iconSize = 26;
    double iconOffsetY = 0;
    int glassColor = 4;  // 0 dark, 1 light, 2 auto, 3 clear, 4 adaptive
    DockMaterial material = DockMaterial::LiquidGlass;
    double glassTint = 0.20;
    wu::Color solidColor{0xD9, 0x1E, 0x1E, 0x1E};
    bool specularRim = true;
    double cornerRadius = 0;
    double padX = 6;
    double padTop = 5;
    double bottomMargin = 2;
    bool separator = true;
    bool appsOnly = true;
    bool centerDock = true;
    bool hdIcons = true;
    bool depth3d = true;
    bool desktopClock = true;
    double clockSize = 1.0;
    int clockTop = 34;
    bool clockClassic = true;
    bool desktopWidgets = true;
    bool iconPlates = true;
    bool autoHide = true;    // Turn on taskbar auto-hide while the mod runs.
    bool keepVisible = true; // ...but never let the dock slide away.
    bool langId = false;     // Widget labels in Indonesian.
    bool appleLogo = true;   // Menu bar logo: Apple or Windows.
    std::wstring menuText;   // Menu bar title (empty: the app in use).
    bool menuMenus = true;   // File, Edit, View... menus.
    bool menuOnTop = false;  // Menu bar as a top app bar.
    bool dotIndicator = true;
    double dotSize = 4;
    bool hideHover = true;
    bool bounceLaunch = true;
    int launchBounces = 6;
    bool bounceAttention = true;
    double bounceHeight = 14;
    bool popIn = true;
    bool clickEffect = true;
    bool labels = true;
    TrayStyle tray = TrayStyle::Hidden;
    double speed = 1.0;
};

ModSettings g_s;

// Widget label in the chosen language.
PCWSTR Tr(PCWSTR en, PCWSTR id) {
    return g_s.langId ? id : en;
}

bool ParseColor(PCWSTR s, wu::Color* out) {
    if (!s || s[0] != L'#') {
        return false;
    }
    size_t len = wcslen(s + 1);
    if (len != 6 && len != 8) {
        return false;
    }
    wchar_t* end = nullptr;
    unsigned long v = wcstoul(s + 1, &end, 16);
    if (!end || *end) {
        return false;
    }
    if (len == 6) {
        v |= 0xFF000000;
    }
    *out = wu::Color{(uint8_t)(v >> 24), (uint8_t)(v >> 16), (uint8_t)(v >> 8),
                     (uint8_t)v};
    return true;
}

double ClampD(double v, double lo, double hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void LoadSettings() {
    ModSettings s;

    // Windhawk may not have stored the settings yet (a freshly created local
    // mod): then every value reads as 0. Use the defaults in that case.
    PCWSTR probe = Wh_GetStringSetting(L"dockStyle");
    bool stored = probe && probe[0];
    Wh_FreeStringSetting(probe);
    if (!stored) {
        Wh_Log(L"Settings not stored yet, using defaults");
        g_s = s;
        return;
    }
    s.magnification =
        ClampD(Wh_GetIntSetting(L"magnification") / 100.0, 1.0, 3.0);
    s.range = ClampD(Wh_GetIntSetting(L"magnifyRange"), 1, 8);
    s.allowOverflow = Wh_GetIntSetting(L"allowOverflow") != 0;
    s.iconSize = ClampD(Wh_GetIntSetting(L"iconSize"), 0, 96);
    s.iconOffsetY = ClampD(Wh_GetIntSetting(L"iconOffsetY"), -20, 20);
    PCWSTR glassColor = Wh_GetStringSetting(L"glassColor");
    s.glassColor = wcscmp(glassColor, L"light") == 0  ? 1
                   : wcscmp(glassColor, L"auto") == 0 ? 2
                   : wcscmp(glassColor, L"clear") == 0 ? 3
                   : wcscmp(glassColor, L"adaptive") == 0 ? 4
                                                      : 0;
    Wh_FreeStringSetting(glassColor);

    PCWSTR style = Wh_GetStringSetting(L"dockStyle");
    if (wcscmp(style, L"frosted") == 0) {
        s.material = DockMaterial::Frosted;
    } else if (wcscmp(style, L"native") == 0) {
        s.material = DockMaterial::Native;
    } else if (wcscmp(style, L"solid") == 0) {
        s.material = DockMaterial::Solid;
    } else {
        s.material = DockMaterial::LiquidGlass;
    }
    Wh_FreeStringSetting(style);

    s.glassTint = ClampD(Wh_GetIntSetting(L"glassTint") / 100.0, 0, 1);
    PCWSTR color = Wh_GetStringSetting(L"solidColor");
    ParseColor(color, &s.solidColor);
    Wh_FreeStringSetting(color);
    s.specularRim = Wh_GetIntSetting(L"specularRim") != 0;
    s.cornerRadius = ClampD(Wh_GetIntSetting(L"cornerRadius"), 0, 64);
    s.padX = ClampD(Wh_GetIntSetting(L"dockPaddingX"), 0, 40);
    s.padTop = ClampD(Wh_GetIntSetting(L"dockPaddingTop"), 0, 30);
    s.bottomMargin = ClampD(Wh_GetIntSetting(L"dockBottomMargin"), 0, 30);
    s.separator = Wh_GetIntSetting(L"separator") != 0;
    s.appsOnly = Wh_GetIntSetting(L"keepSearch") == 0;
    s.centerDock = Wh_GetIntSetting(L"keepAlignment") == 0;
    s.hdIcons = Wh_GetIntSetting(L"standardIcons") == 0;
    s.depth3d = Wh_GetIntSetting(L"flatGlass") == 0;
    s.desktopClock = Wh_GetIntSetting(L"desktopClock") != 0;
    s.desktopWidgets = Wh_GetIntSetting(L"hideDesktopWidgets") == 0;
    s.iconPlates = Wh_GetIntSetting(L"plainIcons") == 0;
    s.autoHide = Wh_GetIntSetting(L"autoHideTaskbar") != 0;
    s.keepVisible = Wh_GetIntSetting(L"keepDockVisible") != 0;
    {
        PCWSTR lang = Wh_GetStringSetting(L"widgetLanguage");
        s.langId = wcscmp(lang, L"id") == 0;
        Wh_FreeStringSetting(lang);
        PCWSTR logo = Wh_GetStringSetting(L"menuBarLogo");
        s.appleLogo = wcscmp(logo, L"windows") != 0;
        Wh_FreeStringSetting(logo);
        PCWSTR title = Wh_GetStringSetting(L"menuBarText");
        s.menuText = title ? title : L"";
        Wh_FreeStringSetting(title);
        if (s.menuText.size() > 40) {
            s.menuText.resize(40);
        }
        s.menuMenus = Wh_GetIntSetting(L"menuBarMenus") != 0;
        s.menuOnTop = Wh_GetIntSetting(L"menuBarOnTop") != 0;
    }
    {
        int size = Wh_GetIntSetting(L"clockSize");
        s.clockSize = size > 0 ? ClampD(size / 100.0, 0.4, 2.5) : 1.0;
        s.clockTop = std::clamp(Wh_GetIntSetting(L"clockTop"), 0, 600);
        PCWSTR style = Wh_GetStringSetting(L"clockStyle");
        s.clockClassic = wcscmp(style, L"liquid") != 0;
        Wh_FreeStringSetting(style);
    }

    PCWSTR indicator = Wh_GetStringSetting(L"indicator");
    s.dotIndicator = wcscmp(indicator, L"native") != 0;
    Wh_FreeStringSetting(indicator);
    s.dotSize = ClampD(Wh_GetIntSetting(L"dotSize"), 2, 10);

    s.hideHover = Wh_GetIntSetting(L"hideHoverHighlight") != 0;
    s.bounceLaunch = Wh_GetIntSetting(L"bounceOnLaunch") != 0;
    s.launchBounces = (int)ClampD(Wh_GetIntSetting(L"launchBounces"), 1, 30);
    s.bounceAttention = Wh_GetIntSetting(L"bounceOnAttention") != 0;
    s.bounceHeight = ClampD(Wh_GetIntSetting(L"bounceHeight"), 2, 60);
    s.popIn = Wh_GetIntSetting(L"popIn") != 0;
    s.clickEffect = Wh_GetIntSetting(L"clickEffect") != 0;
    s.labels = Wh_GetIntSetting(L"labels") != 0;

    PCWSTR tray = Wh_GetStringSetting(L"trayStyle");
    if (wcscmp(tray, L"plain") == 0) {
        s.tray = TrayStyle::Plain;
    } else if (wcscmp(tray, L"hidden") == 0) {
        s.tray = TrayStyle::Hidden;
    } else {
        s.tray = TrayStyle::Pill;
    }
    Wh_FreeStringSetting(tray);

    s.speed = ClampD(Wh_GetIntSetting(L"animationSpeed") / 100.0, 0.25, 4.0);
    g_s = s;
}

////////////////////////////////////////////////////////////////////////////////
// Small helpers

// Diagnostics, also written to %TEMP%\macos-tahoe-dock.log.
void DiagLog(PCWSTR fmt, ...) {
    WCHAR buf[1024];
    va_list args;
    va_start(args, fmt);
    _vsnwprintf_s(buf, ARRAYSIZE(buf), _TRUNCATE, fmt, args);
    va_end(args);
    Wh_Log(L"%s", buf);

#ifdef MACDOCK_FILE_LOG  // Development builds only: also append to %TEMP%.
    WCHAR path[MAX_PATH];
    DWORD n = GetTempPathW(MAX_PATH, path);
    if (!n || n > MAX_PATH - 32) {
        return;
    }
    wcscat_s(path, L"macos-tahoe-dock.log");
    HANDLE f = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        return;
    }
    SYSTEMTIME st;
    GetLocalTime(&st);
    WCHAR line[1200];
    int len = _snwprintf_s(line, ARRAYSIZE(line), _TRUNCATE,
                           L"%02d:%02d:%02d.%03d [%u] %s\r\n", st.wHour,
                           st.wMinute, st.wSecond, st.wMilliseconds,
                           GetCurrentThreadId(), buf);
    if (len > 0) {
        char utf8[3600];
        int bytes = WideCharToMultiByte(CP_UTF8, 0, line, len, utf8,
                                        sizeof(utf8), nullptr, nullptr);
        DWORD written;
        WriteFile(f, utf8, bytes, &written, nullptr);
    }
    CloseHandle(f);
#endif
}

double NowSec() {
    static const double freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return (double)f.QuadPart;
    }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / freq;
}

// Exponential smoothing factor, frame-rate independent.
double Smooth(double rate, double dt) {
    return 1.0 - std::exp(-rate * dt);
}

double EaseOutBack(double t) {
    const double c1 = 1.70158, c3 = c1 + 1;
    double u = t - 1;
    return 1 + c3 * u * u * u + c1 * u * u;
}

bool IsLightTheme() {
    DWORD value = 0, size = sizeof(value);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
            &size) != ERROR_SUCCESS) {
        return false;
    }
    return value != 0;
}

// Whether the glass is the light kind (else dark).
bool GlassIsAdaptive() {
    return g_s.glassColor == 4 && g_s.material == DockMaterial::LiquidGlass;
}

bool GlassIsClear() {
    return g_s.glassColor == 3 || GlassIsAdaptive();
}

bool GlassIsLight() {
    return g_s.glassColor == 1 || (g_s.glassColor == 2 && IsLightTheme());
}

std::wstring ClassName(wf::IInspectable const& obj) {
    return std::wstring(winrt::get_class_name(obj));
}

FrameworkElement FindByName(DependencyObject const& root,
                            std::wstring_view name,
                            int depth = 0) {
    if (!root || depth > 48) {
        return nullptr;
    }
    int n = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < n; i++) {
        auto child = VisualTreeHelper::GetChild(root, i);
        if (auto fe = child.try_as<FrameworkElement>()) {
            if (fe.Name() == name) {
                return fe;
            }
        }
        if (auto found = FindByName(child, name, depth + 1)) {
            return found;
        }
    }
    return nullptr;
}

FrameworkElement FindByClass(DependencyObject const& root,
                             std::wstring_view cls,
                             int depth = 0) {
    if (!root || depth > 48) {
        return nullptr;
    }
    int n = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < n; i++) {
        auto child = VisualTreeHelper::GetChild(root, i);
        if (winrt::get_class_name(child) == cls) {
            if (auto fe = child.try_as<FrameworkElement>()) {
                return fe;
            }
        }
        if (auto found = FindByClass(child, cls, depth + 1)) {
            return found;
        }
    }
    return nullptr;
}

std::wstring CleanAppName(std::wstring name) {
    // "App - 2 running windows" / "App - 2 jendela berjalan" -> "App".
    size_t pos = name.rfind(L" - ");
    if (pos != std::wstring::npos) {
        bool digit = false;
        for (size_t i = pos + 3; i < name.size(); i++) {
            if (iswdigit(name[i])) {
                digit = true;
                break;
            }
        }
        if (digit) {
            name.resize(pos);
        }
    }
    // "App pinned" / "App disematkan" -> "App".
    for (std::wstring_view suffix : {L" pinned", L" disematkan", L" - pinned"}) {
        if (name.size() > suffix.size() &&
            name.compare(name.size() - suffix.size(), suffix.size(),
                         suffix.data(), suffix.size()) == 0) {
            name.resize(name.size() - suffix.size());
        }
    }
    return name;
}

////////////////////////////////////////////////////////////////////////////////
// Run code on a window's thread

using RunProc = void (*)(void* param);

struct RunParam {
    RunProc proc;
    void* param;
};

UINT g_runMsg = 0;

LRESULT CALLBACK RunHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        auto* cwp = (const CWPSTRUCT*)lParam;
        if (cwp->message == g_runMsg) {
            auto* p = (RunParam*)cwp->lParam;
            p->proc(p->param);
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

bool RunFromWindowThread(HWND hWnd, RunProc proc, void* param) {
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) {
        return false;
    }
    if (tid == GetCurrentThreadId()) {
        proc(param);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunHookProc, nullptr, tid);
    if (!hook) {
        return false;
    }
    RunParam p{proc, param};
    SendMessageW(hWnd, g_runMsg, 0, (LPARAM)&p);
    UnhookWindowsHookEx(hook);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Getting the taskbar's XAML root (taskbar.dll symbols)

void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
GetTaskbarHost_t CTaskBand_GetTaskbarHost;
GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost;

using FrameHeight_t = int(WINAPI*)(void* pThis);
FrameHeight_t TaskbarHost_FrameHeight;

using Decref_t = void(WINAPI*)(void* pThis);
Decref_t std__Ref_count_base__Decref;

size_t g_taskbarElementOffset = 0x48;

void DetectTaskbarElementOffset() {
    // TaskbarHost::FrameHeight starts with:
    //   48 83 EC xx   sub rsp, xx
    //   48 83 C1 yy   add rcx, yy   <- offset of the taskbar element
    const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight;
    if (b && b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
        b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        g_taskbarElementOffset = b[7];
    } else {
        Wh_Log(L"Unknown TaskbarHost::FrameHeight prologue, using 0x%zX",
               g_taskbarElementOffset);
    }
}

XamlRoot XamlRootFromHost(void* hostShared[2]) {
    if (!hostShared[0]) {
        if (hostShared[1]) {
            std__Ref_count_base__Decref(hostShared[1]);
        }
        return nullptr;
    }
    auto* unk =
        *(IUnknown**)((BYTE*)hostShared[0] + g_taskbarElementOffset);
    FrameworkElement element = nullptr;
    if (unk) {
        unk->QueryInterface(winrt::guid_of<FrameworkElement>(),
                            winrt::put_abi(element));
    }
    XamlRoot result = nullptr;
    if (element) {
        try {
            result = element.XamlRoot();
        } catch (...) {
        }
    }
    if (hostShared[1]) {
        std__Ref_count_base__Decref(hostShared[1]);
    }
    return result;
}

void* FindInterface(void* object, void* vftable) {
    if (!object || !vftable) {
        return nullptr;
    }
    void* p = object;
    for (int i = 0; i < 20; i++) {
        if (*(void**)p == vftable) {
            return p;
        }
        p = (void**)p + 1;
    }
    return nullptr;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSw = (HWND)GetPropW(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSw || !CTaskBand_GetTaskbarHost) {
        return nullptr;
    }
    void* site = FindInterface((void*)GetWindowLongPtrW(hTaskSw, 0),
                               CTaskBand_ITaskListWndSite_vftable);
    if (!site) {
        return nullptr;
    }
    void* host[2]{};
    CTaskBand_GetTaskbarHost(site, host);
    return XamlRootFromHost(host);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hWnd) {
    HWND hTaskSw = FindWindowExW(hWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSw || !CSecondaryTaskBand_GetTaskbarHost) {
        return nullptr;
    }
    void* site = FindInterface((void*)GetWindowLongPtrW(hTaskSw, 0),
                               CSecondaryTaskBand_ITaskListWndSite_vftable);
    if (!site) {
        return nullptr;
    }
    void* host[2]{};
    CSecondaryTaskBand_GetTaskbarHost(site, host);
    return XamlRootFromHost(host);
}

////////////////////////////////////////////////////////////////////////////////
// HD icons: each app's own icon, loaded big from the shell in the background
// (Windows hands the taskbar a 24 px bitmap, which turns blurry when zoomed).

struct HdIcon {
    int w = 0, h = 0;
    std::vector<uint8_t> px;  // BGRA, premultiplied, top-down.
    bool failed = true;
};

constexpr int kHdIconPx = 96;
const GUID kIID_ShellItemImageFactory = {
    0xbcc18b79, 0xba16, 0x442f, {0x80, 0xc4, 0x8a, 0x59, 0xc3, 0x0c, 0x46, 0x3b}};
const GUID kIID_BufferByteAccess = {
    0x905a0fef, 0xbc53, 0x11df, {0x8c, 0x49, 0x00, 0x1e, 0x4f, 0xc6, 0x86, 0xda}};

struct IBufferByteAccessX : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Buffer(BYTE** value) = 0;
};

std::mutex g_iconLock;
std::condition_variable g_iconCv;
std::unordered_map<std::wstring, std::shared_ptr<HdIcon>> g_iconCache;
std::deque<std::wstring> g_iconQueue;
std::thread g_iconThread;
bool g_iconStop = false;

std::shared_ptr<HdIcon> LoadHdIcon(std::wstring const& aumid) {
    auto r = std::make_shared<HdIcon>();
    std::wstring path = L"shell:AppsFolder\\" + aumid;
    IShellItemImageFactory* factory = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                           kIID_ShellItemImageFactory,
                                           (void**)&factory)) ||
        !factory) {
        factory = nullptr;
        // Apps without a registered id are known by their exe path.
        if (aumid.size() < 3 || aumid[1] != L':' ||
            FAILED(SHCreateItemFromParsingName(aumid.c_str(), nullptr,
                                               kIID_ShellItemImageFactory,
                                               (void**)&factory)) ||
            !factory) {
            return r;
        }
    }
    HBITMAP hbmp = nullptr;
    HRESULT hr = factory->GetImage({kHdIconPx, kHdIconPx}, SIIGBF_ICONONLY, &hbmp);
    factory->Release();
    if (FAILED(hr) || !hbmp) {
        return r;
    }
    BITMAP bm{};
    GetObjectW(hbmp, sizeof(bm), &bm);
    int w = bm.bmWidth, h = std::abs(bm.bmHeight);
    if (w > 0 && h > 0 && w <= 512 && h <= 512) {
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        r->px.resize((size_t)w * h * 4);
        HDC dc = GetDC(nullptr);
        int lines = GetDIBits(dc, hbmp, 0, h, r->px.data(), &bi, DIB_RGB_COLORS);
        ReleaseDC(nullptr, dc);
        if (lines == h) {
            bool anyAlpha = false, straight = false;
            for (size_t i = 0; i < r->px.size(); i += 4) {
                uint8_t a = r->px[i + 3];
                anyAlpha |= a != 0;
                straight |= r->px[i] > a || r->px[i + 1] > a || r->px[i + 2] > a;
            }
            for (size_t i = 0; i < r->px.size(); i += 4) {
                uint8_t* q = &r->px[i];
                if (!anyAlpha) {
                    q[3] = 255;
                } else if (straight) {
                    for (int k = 0; k < 3; k++) {
                        q[k] = (uint8_t)((q[k] * q[3] + 127) / 255);
                    }
                }
            }
            r->w = w;
            r->h = h;
            r->failed = false;
        }
    }
    DeleteObject(hbmp);
    return r;
}

// Uniform dock icons, like the reference: every icon sits on a squircle
// plate in its own main color, with a light glyph. Icons that already are a
// tile are just cut to the same squircle.
float SquircleCoverage(float px, float py, float c, float r) {
    // 4x4 samples of |x|^5 + |y|^5 <= 1 around the pixel.
    int in = 0;
    for (int sy = 0; sy < 4; sy++) {
        for (int sx = 0; sx < 4; sx++) {
            float x = std::fabs((px + (sx + 0.5f) / 4 - c) / r);
            float y = std::fabs((py + (sy + 0.5f) / 4 - c) / r);
            in += std::pow(x, 5.0f) + std::pow(y, 5.0f) <= 1.0f;
        }
    }
    return in / 16.0f;
}

void PlateHdIcon(HdIcon& ic) {
    if (ic.failed || ic.w != ic.h || ic.w < 16) {
        return;
    }
    const int n = ic.w;
    auto at = [&](int x, int y) { return &ic.px[((size_t)y * n + x) * 4]; };

    // Coverage and main color (hue histogram weighted by saturation).
    int opaque = 0, counted = 0;
    float hist[24] = {}, sr[24] = {}, sg[24] = {}, sb[24] = {};
    float satSum = 0;
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            uint8_t* q = at(x, y);
            float a = q[3] / 255.0f;
            if (q[3] > 200) {
                opaque++;
            }
            if (a < 0.5f) {
                continue;
            }
            float b = q[0] / 255.0f / a, g = q[1] / 255.0f / a, r = q[2] / 255.0f / a;
            float mx = std::max({r, g, b}), mn = std::min({r, g, b});
            float sat = mx > 0 ? (mx - mn) / mx : 0;
            satSum += sat;
            counted++;
            if (sat < 0.2f || mx < 0.15f) {
                continue;
            }
            float h;
            float d = mx - mn;
            if (mx == r) {
                h = std::fmod((g - b) / d + 6, 6.0f);
            } else if (mx == g) {
                h = (b - r) / d + 2;
            } else {
                h = (r - g) / d + 4;
            }
            int bin = std::clamp((int)(h / 6 * 24), 0, 23);
            float wgt = sat * mx;
            hist[bin] += wgt;
            sr[bin] += r * wgt;
            sg[bin] += g * wgt;
            sb[bin] += b * wgt;
        }
    }
    if (!counted) {
        return;
    }
    const bool tile = opaque > n * n * 0.55;
    float pr = 0.36f, pg = 0.37f, pb = 0.42f;  // Gray plate for gray icons.
    if (satSum / counted > 0.12f) {
        int best = 0;
        for (int i = 1; i < 24; i++) {
            float v = hist[i] + 0.5f * (hist[(i + 23) % 24] + hist[(i + 1) % 24]);
            float bv = hist[best] + 0.5f * (hist[(best + 23) % 24] + hist[(best + 1) % 24]);
            if (v > bv) {
                best = i;
            }
        }
        if (hist[best] > 0) {
            pr = sr[best] / hist[best];
            pg = sg[best] / hist[best];
            pb = sb[best] / hist[best];
            // Same brightness for every plate: calm, even row of tiles.
            float mx = std::max({pr, pg, pb, 0.01f});
            float k = 0.62f / mx;
            pr *= k;
            pg *= k;
            pb *= k;
            // A little less saturated, like the reference.
            float l = 0.3f * pr + 0.59f * pg + 0.11f * pb;
            pr = l + (pr - l) * 0.8f;
            pg = l + (pg - l) * 0.8f;
            pb = l + (pb - l) * 0.8f;
        }
    }

    std::vector<uint8_t> out((size_t)n * n * 4, 0);
    const float c = n / 2.0f, rad = n / 2.0f - n * 0.045f;
    // Glyph: the icon at 64%, centered, lightened toward white.
    const float gs = 0.64f, g0 = c - n * gs / 2;
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            float cov = SquircleCoverage((float)x, (float)y, c, rad);
            if (cov <= 0) {
                continue;
            }
            float r, g, b;
            if (tile) {
                uint8_t* q = at(x, y);
                float a = q[3] / 255.0f;
                if (a <= 0) {
                    r = pr, g = pg, b = pb;
                } else {
                    // Straight color, over the plate where the icon is clear.
                    b = q[0] / 255.0f + pb * (1 - a);
                    g = q[1] / 255.0f + pg * (1 - a);
                    r = q[2] / 255.0f + pr * (1 - a);
                }
            } else {
                // Plate: lighter at the top.
                float t = (float)y / n;
                float shade = 1.14f - 0.28f * t;
                r = pr * shade, g = pg * shade, b = pb * shade;
                // Glyph sample (bilinear) from the shrunk icon.
                float sx = (x + 0.5f - g0) / gs - 0.5f, sy = (y + 0.5f - g0) / gs - 0.5f;
                if (sx > -1 && sy > -1 && sx < n && sy < n) {
                    int x0 = (int)std::floor(sx), y0 = (int)std::floor(sy);
                    float fx = sx - x0, fy = sy - y0;
                    float acc[4] = {};
                    for (int k = 0; k < 4; k++) {
                        int xx = x0 + (k & 1), yy = y0 + (k >> 1);
                        if (xx < 0 || yy < 0 || xx >= n || yy >= n) {
                            continue;
                        }
                        float wgt = ((k & 1) ? fx : 1 - fx) * ((k >> 1) ? fy : 1 - fy);
                        uint8_t* q = at(xx, yy);
                        for (int ch = 0; ch < 4; ch++) {
                            acc[ch] += q[ch] / 255.0f * wgt;
                        }
                    }
                    float a = acc[3];
                    if (a > 0) {
                        // Premultiplied glyph, 75% toward white.
                        float gb = acc[0] + (a - acc[0]) * 0.75f;
                        float gg = acc[1] + (a - acc[1]) * 0.75f;
                        float gr = acc[2] + (a - acc[2]) * 0.75f;
                        r = gr + r * (1 - a);
                        g = gg + g * (1 - a);
                        b = gb + b * (1 - a);
                    }
                }
            }
            // Hairline light along the top edge.
            float edge = std::fabs(std::pow(std::fabs((x + 0.5f - c) / rad), 5.0f) +
                                   std::pow(std::fabs((y + 0.5f - c) / rad), 5.0f) - 1);
            if (edge < 0.08f && y < c) {
                float h = (1 - edge / 0.08f) * 0.18f * (1 - y / c);
                r += (1 - r) * h, g += (1 - g) * h, b += (1 - b) * h;
            }
            uint8_t* o = &out[((size_t)y * n + x) * 4];
            o[0] = (uint8_t)std::lround(std::clamp(b, 0.0f, 1.0f) * cov * 255);
            o[1] = (uint8_t)std::lround(std::clamp(g, 0.0f, 1.0f) * cov * 255);
            o[2] = (uint8_t)std::lround(std::clamp(r, 0.0f, 1.0f) * cov * 255);
            o[3] = (uint8_t)std::lround(cov * 255);
        }
    }
    ic.px.swap(out);
}

void IconWorker() {
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    for (;;) {
        std::wstring aumid;
        {
            std::unique_lock<std::mutex> lock(g_iconLock);
            g_iconCv.wait(lock, [] { return g_iconStop || !g_iconQueue.empty(); });
            if (g_iconStop) {
                break;
            }
            aumid = std::move(g_iconQueue.front());
            g_iconQueue.pop_front();
        }
        std::shared_ptr<HdIcon> icon;
        try {
            icon = LoadHdIcon(aumid);
            if (icon && g_s.iconPlates) {
                PlateHdIcon(*icon);
            }
        } catch (...) {
        }
        if (!icon) {
            icon = std::make_shared<HdIcon>();
        }
        std::lock_guard<std::mutex> lock(g_iconLock);
        g_iconCache[aumid] = icon;
    }
    if (SUCCEEDED(co)) {
        CoUninitialize();
    }
}

// Null while it is still loading.
std::shared_ptr<HdIcon> RequestHdIcon(std::wstring const& aumid) {
    std::lock_guard<std::mutex> lock(g_iconLock);
    auto it = g_iconCache.find(aumid);
    if (it != g_iconCache.end()) {
        return it->second;
    }
    if (g_iconStop) {
        return nullptr;
    }
    g_iconCache.emplace(aumid, nullptr);
    g_iconQueue.push_back(aumid);
    if (!g_iconThread.joinable()) {
        g_iconThread = std::thread(IconWorker);
    }
    g_iconCv.notify_one();
    return nullptr;
}

void StopIconWorker() {
    {
        std::lock_guard<std::mutex> lock(g_iconLock);
        g_iconStop = true;
        g_iconQueue.clear();
    }
    g_iconCv.notify_all();
    if (g_iconThread.joinable()) {
        g_iconThread.join();
    }
}

Media::Imaging::WriteableBitmap MakeHdBitmap(HdIcon const& ic) {
    Media::Imaging::WriteableBitmap wb(ic.w, ic.h);
    auto buf = wb.PixelBuffer();
    auto unk = reinterpret_cast<::IUnknown*>(winrt::get_abi(buf));
    IBufferByteAccessX* access = nullptr;
    if (SUCCEEDED(unk->QueryInterface(kIID_BufferByteAccess, (void**)&access)) &&
        access) {
        BYTE* p = nullptr;
        if (SUCCEEDED(access->Buffer(&p)) && p) {
            memcpy(p, ic.px.data(),
                   std::min<size_t>(ic.px.size(), buf.Capacity()));
        }
        access->Release();
    }
    wb.Invalidate();
    return wb;
}

////////////////////////////////////////////////////////////////////////////////
// Dock state

enum class ItemKind { App, System };

struct SavedProp {
    winrt::weak_ref<DependencyObject> obj;
    void* objKey = nullptr;
    DependencyProperty dp{nullptr};
    wf::IInspectable original{nullptr};
};

struct ItemState {
    winrt::weak_ref<FrameworkElement> item;
    winrt::weak_ref<FrameworkElement> icon;
    winrt::weak_ref<FrameworkElement> iconPanel;
    winrt::weak_ref<FrameworkElement> indicator;
    Media::CompositeTransform itemXf{nullptr};
    Media::CompositeTransform iconXf{nullptr};
    bool itemXfOk = false;
    bool iconXfOk = false;
    ItemKind kind = ItemKind::App;

    bool running = false;
    bool attention = false;

    double press = 1, pressTarget = 1;
    double pop = 1, popStart = -1;

    int bounceMode = 0;  // 0 none, 1 launch, 2 attention
    double bounceStart = 0;
    int bounceCycle = 0;
    double bounceY = 0;

    // Per-frame geometry (root grid coordinates, rest layout).
    double left = 0, width = 0, center = 0;
    double itemBottom = 0;
    double iconTop = 0, iconW = 0, iconH = 0;
    double scale = 1, dx = 0, half = 0;
    bool present = false;
    bool inDock = false;
    bool oddIcon = false;
    std::wstring hdFor;  // App id whose HD icon is shown.
};

struct DockCtx {
    HWND hwnd = nullptr;
    double created = 0;

    winrt::weak_ref<FrameworkElement> frame, rootGrid, repeater, tray;
    winrt::weak_ref<Shapes::Rectangle> bgFill;

    Controls::Canvas canvas{nullptr};
    Controls::Border dockGlass{nullptr}, dockSheen{nullptr};
    Controls::Border trayGlass{nullptr}, traySheen{nullptr};
    Shapes::Rectangle separator{nullptr};

    std::unordered_map<void*, ItemState> items;
    std::vector<SavedProp> saved;
    std::unordered_map<std::wstring, Media::Imaging::WriteableBitmap> hdBitmaps;
    std::unordered_map<void*, bool> extras;  // Search & co: hidden or not.
    std::vector<Controls::Border> shadows;
    double shift = 0;

    // Adaptive glass: tint follows what is behind the dock.
    Media::SolidColorBrush tintBrush{nullptr};
    double tintCur[4] = {0, 0, 0, 0};  // a, r, g, b
    double tintTarget[4] = {0, 0, 0, 0};
    bool haveSample = false;
    bool adaptLight = false;
    double canvasX = 0, canvasY = 0;
    int sampleTick = 0;

    wf::IInspectable hMoved{nullptr}, hExited{nullptr}, hPressed{nullptr},
        hReleased{nullptr}, hCanceled{nullptr}, hCaptureLost{nullptr};

    winrt::event_token renderTok{};
    bool rendering = false;
    DispatcherTimer timer{nullptr};
    winrt::event_token timerTok{};

    bool light = false;
    bool hovering = false;
    double intensity = 0;
    double mouseX = 0;
    double lastPointer = 0;
    double lastTick = 0;
    double settleUntil = 0;
    void* pressKey = nullptr;
    bool mouseDown = false;
    int timerCount = 0;

    bool dockValid = false;
    double dockL = 0, dockR = 0, dockT = 0, dockB = 0;
    double restL = 0, restR = 0;
    double lastLayoutSig = 0;
    double appliedMx = -1e9;
    int diagFrames = 0;
    bool diagHover = false;

    // Label window.
    HWND label = nullptr;
    HBITMAP labelBmp = nullptr;
    int labelW = 0, labelH = 0;
    std::wstring labelText;
    double labelAlpha = 0;
    bool labelShown = false;
    double labelX = 0, labelY = 0;
};

std::mutex g_ctxLock;
std::vector<std::unique_ptr<DockCtx>> g_ctxs;

HINSTANCE g_hInst;
ULONG_PTR g_gdipToken;
const wchar_t kLabelClass[] = L"WindhawkMacTahoeDockLabel";
std::atomic<bool> g_unloading{false};

void StartRendering(DockCtx* c);
void DumpTree(DependencyObject const& o, int depth, int maxDepth);

////////////////////////////////////////////////////////////////////////////////
// Property bookkeeping (everything is put back on unload)

bool SetSaved(DockCtx* c,
              DependencyObject const& obj,
              DependencyProperty const& dp,
              wf::IInspectable const& value) {
    if (!obj) {
        return false;
    }
    void* key = winrt::get_abi(obj);
    bool known = false;
    for (auto& s : c->saved) {
        if (s.objKey == key && s.dp == dp && s.obj.get()) {
            known = true;
            break;
        }
    }
    if (!known) {
        auto original = obj.ReadLocalValue(dp);
        if (original && original.try_as<Data::BindingExpressionBase>()) {
            // Bound by the template: leave it alone.
            static int n = 0;
            if (n++ < 5) {
                DiagLog(L"SetSaved: bound value on %s", ClassName(obj).c_str());
            }
            return false;
        }
        SavedProp s;
        s.obj = winrt::make_weak(obj);
        s.objKey = key;
        s.dp = dp;
        s.original = original;
        c->saved.push_back(std::move(s));
    }
    try {
        obj.SetValue(dp, value);
    } catch (...) {
        static int n = 0;
        if (n++ < 5) {
            DiagLog(L"SetSaved: SetValue failed %08X on %s", winrt::to_hresult(),
                    ClassName(obj).c_str());
        }
        return false;
    }
    return true;
}

void RestoreAll(DockCtx* c) {
    for (auto it = c->saved.rbegin(); it != c->saved.rend(); ++it) {
        auto obj = it->obj.get();
        if (!obj) {
            continue;
        }
        try {
            if (!it->original ||
                it->original == DependencyProperty::UnsetValue()) {
                obj.ClearValue(it->dp);
            } else {
                obj.SetValue(it->dp, it->original);
            }
        } catch (...) {
        }
    }
    c->saved.clear();
}

////////////////////////////////////////////////////////////////////////////////
// Liquid Glass materials

Media::Brush MakeGlassBrush(DockCtx* c) {
    const bool light = c->light;
    if (g_s.material == DockMaterial::Solid) {
        return Media::SolidColorBrush(g_s.solidColor);
    }
    if (g_s.material == DockMaterial::Native) {
        if (auto fill = c->bgFill.get()) {
            if (auto brush = fill.Fill()) {
                return brush;
            }
        }
    }

    const bool frosted = g_s.material == DockMaterial::Frosted;
    if (GlassIsAdaptive()) {
        if (!c->tintBrush) {
            c->tintBrush = Media::SolidColorBrush(
                {(uint8_t)c->tintCur[0], (uint8_t)c->tintCur[1],
                 (uint8_t)c->tintCur[2], (uint8_t)c->tintCur[3]});
        }
        return c->tintBrush;
    }
    if (GlassIsClear() && !frosted) {
        // Clear glass: barely tinted, the desktop shows through.
        Media::AcrylicBrush b;
        b.BackgroundSource(Media::AcrylicBackgroundSource::HostBackdrop);
        b.TintColor({0xFF, 0xFF, 0xFF, 0xFF});
        b.TintOpacity(std::min(g_s.glassTint, 0.5) * 0.3);
        b.TintLuminosityOpacity(
            winrt::box_value(0.02).as<wf::IReference<double>>());
        b.FallbackColor({0x26, 0xFF, 0xFF, 0xFF});
        return b;
    }
    Media::AcrylicBrush b;
    b.BackgroundSource(Media::AcrylicBackgroundSource::HostBackdrop);
    b.TintColor(light ? wu::Color{0xFF, 0xF5, 0xF5, 0xF7}
                      : wu::Color{0xFF, 0x0B, 0x0B, 0x0E});
    double tint = frosted ? std::max(g_s.glassTint, 0.55) : g_s.glassTint;
    b.TintOpacity(tint);
    double lum = frosted ? (light ? 0.75 : 0.65) : (light ? 0.30 : 0.22);
    b.TintLuminosityOpacity(winrt::box_value(lum).as<wf::IReference<double>>());
    b.FallbackColor(light ? wu::Color{0xC8, 0xF2, 0xF2, 0xF5}
                          : wu::Color{0xA8, 0x10, 0x10, 0x13});
    return b;
}

Media::GradientStop Stop(wu::Color color, double offset) {
    Media::GradientStop s;
    s.Color(color);
    s.Offset(offset);
    return s;
}

// The bright glass edge: strong at the top, faint in the middle, a soft
// reflection at the bottom.
Media::Brush MakeRimBrush(DockCtx* c) {
    const bool light = c->light;
    Media::LinearGradientBrush b;
    b.StartPoint({0, 0});
    b.EndPoint({0, 1});
    if (GlassIsClear() && g_s.material != DockMaterial::Solid) {
        // Clear glass lives on its edges.
        b.GradientStops().Append(Stop({0xC8, 0xFF, 0xFF, 0xFF}, 0));
        b.GradientStops().Append(Stop({0x40, 0xFF, 0xFF, 0xFF}, 0.45));
        b.GradientStops().Append(Stop({0x80, 0xFF, 0xFF, 0xFF}, 1));
    } else if (g_s.specularRim && g_s.material != DockMaterial::Solid) {
        b.GradientStops().Append(
            Stop({(uint8_t)(light ? 0xD0 : 0x80), 0xFF, 0xFF, 0xFF}, 0));
        b.GradientStops().Append(
            Stop({(uint8_t)(light ? 0x30 : 0x1C), 0xFF, 0xFF, 0xFF}, 0.45));
        b.GradientStops().Append(
            Stop({(uint8_t)(light ? 0x70 : 0x38), 0xFF, 0xFF, 0xFF}, 1));
    } else {
        wu::Color edge = light ? wu::Color{0x26, 0x00, 0x00, 0x00}
                               : wu::Color{0x30, 0xFF, 0xFF, 0xFF};
        b.GradientStops().Append(Stop(edge, 0));
        b.GradientStops().Append(Stop(edge, 1));
    }
    return b;
}

// The glossy highlight across the upper half of the glass.
Media::Brush MakeSheenBrush(DockCtx* c) {
    const bool light = c->light;
    Media::LinearGradientBrush b;
    b.StartPoint({0, 0});
    b.EndPoint({0, 1});
    const bool clear = GlassIsClear();
    if (clear) {
        // Liquid Glass: light caught on the top edge, a clear middle and
        // a glow where the light refracts out at the bottom.
        b.GradientStops().Append(Stop({0x3C, 0xFF, 0xFF, 0xFF}, 0));
        b.GradientStops().Append(Stop({0x10, 0xFF, 0xFF, 0xFF}, 0.30));
        b.GradientStops().Append(Stop({0x00, 0xFF, 0xFF, 0xFF}, 0.50));
        b.GradientStops().Append(Stop({0x00, 0xFF, 0xFF, 0xFF}, 0.72));
        b.GradientStops().Append(
            Stop({(uint8_t)(light ? 0x30 : 0x1C), 0xFF, 0xFF, 0xFF}, 1));
        return b;
    }
    b.GradientStops().Append(Stop(
        {(uint8_t)(clear ? 0x48 : light ? 0x60 : 0x26), 0xFF, 0xFF, 0xFF}, 0));
    b.GradientStops().Append(
        Stop({(uint8_t)(light ? 0x14 : 0x08), 0xFF, 0xFF, 0xFF}, 0.38));
    b.GradientStops().Append(Stop({0x00, 0xFF, 0xFF, 0xFF}, 0.55));
    if (g_s.depth3d) {
        // Volume: the lower half of the glass falls into shade.
        b.GradientStops().Append(
            Stop({(uint8_t)(clear ? 0x12 : light ? 0x10 : 0x30), 0x00, 0x00, 0x00},
                 1));
    }
    return b;
}

Media::Brush MakeDotBrush(DockCtx* c) {
    return Media::SolidColorBrush(c->light ? wu::Color{0xFF, 0x3A, 0x3A, 0x3C}
                                           : wu::Color{0xFF, 0xE5, 0xE5, 0xEA});
}

void ApplyMaterials(DockCtx* c) {
    bool sheen = g_s.specularRim && g_s.material != DockMaterial::Solid;
    for (auto [glass, shine] : {std::pair{c->dockGlass, c->dockSheen},
                                std::pair{c->trayGlass, c->traySheen}}) {
        if (!glass) {
            continue;
        }
        glass.Background(MakeGlassBrush(c));
        glass.BorderBrush(MakeRimBrush(c));
        glass.BorderThickness({1, 1, 1, 1});
        shine.Background(MakeSheenBrush(c));
        if (GlassIsClear()) {
            // Second, inner edge: the glass has thickness.
            Media::LinearGradientBrush inner;
            inner.StartPoint({0, 0});
            inner.EndPoint({0, 1});
            inner.GradientStops().Append(Stop({0x50, 0xFF, 0xFF, 0xFF}, 0));
            inner.GradientStops().Append(Stop({0x00, 0xFF, 0xFF, 0xFF}, 0.35));
            inner.GradientStops().Append(Stop({0x00, 0xFF, 0xFF, 0xFF}, 0.65));
            inner.GradientStops().Append(Stop({0x38, 0xFF, 0xFF, 0xFF}, 1));
            shine.BorderBrush(inner);
            shine.BorderThickness({1, 1, 1, 1});
        } else {
            shine.BorderThickness({0, 0, 0, 0});
        }
        shine.Visibility(sheen ? Visibility::Visible : Visibility::Collapsed);
    }
    // Same glass on the tray: its text and icons switch with the glass so
    // they stay readable (white on dark glass, black on light glass).
    if (GlassIsAdaptive()) {
        if (auto tray = c->tray.get()) {
            SetSaved(c, tray, FrameworkElement::RequestedThemeProperty(),
                     winrt::box_value(c->light ? ElementTheme::Light
                                               : ElementTheme::Dark));
        }
    }
    for (size_t i = 0; i < c->shadows.size(); i++) {
        static const uint8_t dark[] = {0x30, 0x1A, 0x0C, 0x05};
        static const uint8_t lite[] = {0x1C, 0x10, 0x08, 0x03};
        c->shadows[i].BorderBrush(Media::SolidColorBrush(
            {(c->light || GlassIsClear() ? lite : dark)[i], 0x00, 0x00, 0x00}));
    }
    if (c->separator) {
        c->separator.Fill(Media::SolidColorBrush(
            c->light ? wu::Color{0x38, 0x00, 0x00, 0x00}
                     : wu::Color{0x50, 0xFF, 0xFF, 0xFF}));
    }
    for (auto& [key, st] : c->items) {
        if (!g_s.dotIndicator) {
            break;
        }
        if (auto ind = st.indicator.get()) {
            if (auto rect = ind.try_as<Shapes::Shape>()) {
                SetSaved(c, rect, Shapes::Shape::FillProperty(),
                         MakeDotBrush(c));
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Label (app name capsule above the icon)

LRESULT CALLBACK LabelWndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
    }
    return DefWindowProcW(hWnd, msg, wp, lp);
}

void AddCapsule(Gdiplus::GraphicsPath& path,
                float x,
                float y,
                float w,
                float h) {
    float d = h;
    if (d > w) {
        d = w;
    }
    path.AddArc(x, y, d, d, 90, 180);
    path.AddArc(x + w - d, y, d, d, 270, 180);
    path.CloseFigure();
}

void RenderLabel(DockCtx* c, std::wstring const& text, double dpi) {
    if (c->labelBmp) {
        DeleteObject(c->labelBmp);
        c->labelBmp = nullptr;
    }
    const bool light = c->light;
    const float s = (float)dpi;

    Gdiplus::FontFamily family(L"Segoe UI Variable Text");
    Gdiplus::FontFamily fallback(L"Segoe UI");
    Gdiplus::FontFamily* fam =
        family.IsAvailable() ? &family : &fallback;
    Gdiplus::Font font(fam, 12.5f * s, Gdiplus::FontStyleRegular,
                       Gdiplus::UnitPixel);
    Gdiplus::StringFormat fmt(Gdiplus::StringFormat::GenericTypographic());
    fmt.SetFormatFlags(fmt.GetFormatFlags() |
                       Gdiplus::StringFormatFlagsNoWrap |
                       Gdiplus::StringFormatFlagsMeasureTrailingSpaces);

    Gdiplus::RectF bounds;
    {
        Gdiplus::Bitmap tmp(1, 1, PixelFormat32bppPARGB);
        Gdiplus::Graphics g(&tmp);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
        g.MeasureString(text.c_str(), (INT)text.size(), &font,
                        Gdiplus::PointF(0, 0), &fmt, &bounds);
    }

    const float shadow = 8 * s;
    const float padX = 11 * s, padY = 5 * s;
    float capW = std::ceil(bounds.Width) + padX * 2;
    float capH = std::ceil(std::max(bounds.Height, 16 * s)) + padY * 2;
    if (capW < capH * 1.6f) {
        capW = capH * 1.6f;
    }
    int w = (int)std::ceil(capW + shadow * 2);
    int h = (int)std::ceil(capH + shadow * 2);

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) {
        return;
    }
    memset(bits, 0, (size_t)w * h * 4);
    {
        Gdiplus::Bitmap canvas(w, h, w * 4, PixelFormat32bppPARGB,
                               (BYTE*)bits);
        Gdiplus::Graphics g(&canvas);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

        const float x = shadow, y = shadow;

        // Soft drop shadow.
        for (int i = 8; i >= 1; i--) {
            float grow = i * s;
            Gdiplus::GraphicsPath p;
            AddCapsule(p, x - grow * 0.6f, y - grow * 0.4f + 1.5f * s,
                       capW + grow * 1.2f, capH + grow * 1.0f);
            Gdiplus::SolidBrush b(
                Gdiplus::Color((BYTE)(light ? 5 : 9), 0, 0, 0));
            g.FillPath(&b, &p);
        }

        Gdiplus::GraphicsPath cap;
        AddCapsule(cap, x, y, capW, capH);
        Gdiplus::SolidBrush fill(light ? Gdiplus::Color(214, 250, 250, 252)
                                       : Gdiplus::Color(214, 44, 44, 46));
        g.FillPath(&fill, &cap);

        // Glass gloss on the upper half.
        Gdiplus::LinearGradientBrush gloss(
            Gdiplus::PointF(0, y), Gdiplus::PointF(0, y + capH),
            Gdiplus::Color((BYTE)(light ? 120 : 46), 255, 255, 255),
            Gdiplus::Color(0, 255, 255, 255));
        g.FillPath(&gloss, &cap);

        // Specular rim.
        Gdiplus::LinearGradientBrush rimBrush(
            Gdiplus::PointF(0, y), Gdiplus::PointF(0, y + capH),
            Gdiplus::Color((BYTE)(light ? 230 : 120), 255, 255, 255),
            Gdiplus::Color((BYTE)(light ? 60 : 30), 255, 255, 255));
        Gdiplus::Pen rim(&rimBrush, 1.0f * s);
        g.DrawPath(&rim, &cap);
        Gdiplus::GraphicsPath outer;
        AddCapsule(outer, x - 0.75f * s, y - 0.75f * s, capW + 1.5f * s,
                   capH + 1.5f * s);
        Gdiplus::Pen hair(Gdiplus::Color((BYTE)(light ? 28 : 70), 0, 0, 0),
                          0.75f * s);
        g.DrawPath(&hair, &outer);

        Gdiplus::SolidBrush textBrush(light ? Gdiplus::Color(255, 29, 29, 31)
                                            : Gdiplus::Color(255, 245, 245, 247));
        Gdiplus::RectF layout(x, y + (capH - bounds.Height) / 2, capW,
                              bounds.Height + 2);
        Gdiplus::StringFormat center(&fmt);
        center.SetAlignment(Gdiplus::StringAlignmentCenter);
        g.DrawString(text.c_str(), (INT)text.size(), &font, layout, &center,
                     &textBrush);
    }
    c->labelBmp = bmp;
    c->labelW = w;
    c->labelH = h;
    c->labelText = text;
}

void UpdateLabelWindow(DockCtx* c) {
    if (!c->label || !c->labelBmp) {
        return;
    }
    BYTE alpha = (BYTE)ClampD(c->labelAlpha * 255.0, 0, 255);
    if (alpha == 0) {
        if (c->labelShown) {
            ShowWindow(c->label, SW_HIDE);
            c->labelShown = false;
        }
        return;
    }
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    HGDIOBJ old = SelectObject(mem, c->labelBmp);
    POINT pos{(LONG)std::lround(c->labelX - c->labelW / 2.0),
              (LONG)std::lround(c->labelY - c->labelH)};

    HMONITOR mon = MonitorFromPoint({(LONG)c->labelX, (LONG)c->labelY},
                                    MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(mon, &mi)) {
        pos.x = std::max(pos.x, mi.rcMonitor.left);
        pos.x = std::min(pos.x, mi.rcMonitor.right - c->labelW);
    }

    SIZE size{c->labelW, c->labelH};
    POINT src{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(c->label, screen, &pos, &size, mem, &src, 0, &blend,
                        ULW_ALPHA);
    SelectObject(mem, old);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    if (!c->labelShown) {
        SetWindowPos(c->label, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_SHOWWINDOW);
        c->labelShown = true;
    }
}

void EnsureLabelWindow(DockCtx* c) {
    if (c->label) {
        return;
    }
    c->label = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE | WS_EX_TOPMOST,
        kLabelClass, L"", WS_POPUP, 0, 0, 1, 1, c->hwnd, nullptr, g_hInst,
        nullptr);
}

////////////////////////////////////////////////////////////////////////////////
// Items

bool IsRunningFromStates(ItemState& st, bool* attention) {
    *attention = false;
    auto panel = st.iconPanel.get();
    if (!panel) {
        return st.running;
    }
    try {
        for (auto const& group : VisualStateManager::GetVisualStateGroups(panel)) {
            if (group.Name() != L"RunningIndicatorStates") {
                continue;
            }
            auto state = group.CurrentState();
            if (!state) {
                return false;
            }
            std::wstring name(state.Name());
            *attention = name.find(L"RequestingAttention") != std::wstring::npos;
            return name != L"NoRunningIndicator";
        }
    } catch (...) {
    }
    // No state group: fall back to the indicator's visibility.
    if (auto ind = st.indicator.get()) {
        return ind.Visibility() == Visibility::Visible && ind.Opacity() > 0.01;
    }
    return st.running;
}

// Windows gives every element an unused identity transform; only a value set
// on the element itself belongs to someone.
bool IsDefaultTransform(UIElement const& e) {
    auto local = e.ReadLocalValue(UIElement::RenderTransformProperty());
    return !local || local == DependencyProperty::UnsetValue();
}

void AttachIconTransform(DockCtx* c, ItemState& st, FrameworkElement const& item) {
    st.iconXfOk = false;
    FrameworkElement icon = FindByName(item, L"Icon");
    if (!icon) {
        icon = FindByClass(item, L"Windows.UI.Xaml.Controls.Image");
    }
    std::vector<FrameworkElement> candidates;
    if (icon) {
        candidates.push_back(icon);
        if (auto parent = VisualTreeHelper::GetParent(icon)
                              .try_as<FrameworkElement>()) {
            if (parent != item && parent.Name() != L"IconPanel" &&
                !FindByName(parent, L"RunningIndicator")) {
                candidates.push_back(parent);
            }
        }
    } else if (VisualTreeHelper::GetChildrenCount(item) > 0) {
        // Buttons without an image (like Start): their template root.
        if (auto root = VisualTreeHelper::GetChild(item, 0)
                            .try_as<FrameworkElement>()) {
            candidates.push_back(root);
        }
    }
    for (auto& cand : candidates) {
        auto existing = cand.RenderTransform();
        if (existing && st.iconXf && existing == st.iconXf) {
            st.icon = winrt::make_weak(cand);
            st.iconXfOk = true;
            return;
        }
        if (!existing || IsDefaultTransform(cand)) {
            if (!st.iconXf) {
                st.iconXf = Media::CompositeTransform();
            }
            if (SetSaved(c, cand, UIElement::RenderTransformProperty(),
                         st.iconXf)) {
                st.icon = winrt::make_weak(cand);
                st.iconXfOk = true;
                return;
            }
        }
    }
    // Keep the icon (for geometry) even if it can't be scaled.
    if (!candidates.empty()) {
        st.icon = winrt::make_weak(candidates[0]);
    }
}

void StyleItem(DockCtx* c, ItemState& st, FrameworkElement const& item) {
    // Horizontal spread on the whole button (icon and dot move together).
    auto existing = item.RenderTransform();
    {
        static int n = 0;
        if (n++ < 3) {
            auto local = item.ReadLocalValue(UIElement::RenderTransformProperty());
            auto icon = FindByName(item, L"Icon");
            auto iconXf = icon ? icon.RenderTransform() : nullptr;
            auto iconLocal = icon ? icon.ReadLocalValue(UIElement::RenderTransformProperty()) : nullptr;
            DiagLog(L"xf item=%s local=%s | icon=%s local=%s",
                    existing ? ClassName(existing).c_str() : L"null",
                    local == DependencyProperty::UnsetValue() ? L"unset"
                        : local ? ClassName(local).c_str() : L"null",
                    iconXf ? ClassName(iconXf).c_str() : L"null",
                    !icon ? L"-" : iconLocal == DependencyProperty::UnsetValue() ? L"unset"
                        : iconLocal ? ClassName(iconLocal).c_str() : L"null");
        }
    }
    if (existing && st.itemXf && existing == st.itemXf) {
        st.itemXfOk = true;
    } else if (!existing || IsDefaultTransform(item)) {
        if (!st.itemXf) {
            st.itemXf = Media::CompositeTransform();
        }
        st.itemXfOk =
            SetSaved(c, item, UIElement::RenderTransformProperty(), st.itemXf);
    } else {
        st.itemXfOk = false;
    }

    AttachIconTransform(c, st, item);

    st.iconPanel = winrt::make_weak(FindByName(item, L"IconPanel"));

    if (g_s.hideHover) {
        auto bg = FindByName(item, L"BackgroundElement");
        if (bg && VisualTreeHelper::GetChildrenCount(bg) == 0) {
            SetSaved(c, bg, UIElement::OpacityProperty(), winrt::box_value(0.0));
        }
        // The unnamed plate behind the active app (the white square).
        if (auto panel = st.iconPanel.get()) {
            int n = VisualTreeHelper::GetChildrenCount(panel);
            for (int i = 0; i < n; i++) {
                auto b = VisualTreeHelper::GetChild(panel, i)
                             .try_as<Controls::Border>();
                if (b && b.Name().empty() &&
                    VisualTreeHelper::GetChildrenCount(b) == 0) {
                    SetSaved(c, b, UIElement::OpacityProperty(),
                             winrt::box_value(0.0));
                }
            }
        }
    }

    if (st.kind == ItemKind::App) {
        auto ind = FindByName(item, L"RunningIndicator");
        st.indicator = winrt::make_weak(ind);
        if (ind && g_s.dotIndicator) {
            double d = g_s.dotSize;
            auto boxed = winrt::box_value(d);
            // Caps only: a hidden indicator (width 0) stays hidden.
            SetSaved(c, ind, FrameworkElement::MaxWidthProperty(), boxed);
            SetSaved(c, ind, FrameworkElement::MaxHeightProperty(), boxed);
            SetSaved(c, ind, FrameworkElement::HeightProperty(), boxed);
            if (auto rect = ind.try_as<Shapes::Rectangle>()) {
                auto r = winrt::box_value(d / 2);
                SetSaved(c, rect, Shapes::Rectangle::RadiusXProperty(), r);
                SetSaved(c, rect, Shapes::Rectangle::RadiusYProperty(), r);
            } else if (auto border = ind.try_as<Controls::Border>()) {
                SetSaved(c, border, Controls::Border::CornerRadiusProperty(),
                         winrt::box_value(CornerRadius{d / 2, d / 2, d / 2, d / 2}));
            }
            if (auto shape = ind.try_as<Shapes::Shape>()) {
                SetSaved(c, shape, Shapes::Shape::FillProperty(), MakeDotBrush(c));
            }
        }
    }
}

// Search, Task View, Widgets: everything that isn't Start, an app or the tray.
bool IsExtra(FrameworkElement const& e, std::wstring const& cls) {
    if (cls == L"Taskbar.SearchBoxButton" ||
        cls == L"Taskbar.AugmentedEntryPointButton") {
        return true;
    }
    if (cls == L"Taskbar.ExperienceToggleButton") {
        return Automation::AutomationProperties::GetAutomationId(e) !=
               L"StartButton";
    }
    if (cls == L"Taskbar.TaskbarExtensionElement") {
        return !FindByClass(e, L"SystemTray.SystemTrayFrame") &&
               FindByClass(e, L"SearchUx.SearchUI.SearchButtonControl");
    }
    return false;
}

void HideExtra(DockCtx* c, FrameworkElement const& e) {
    if (e.Visibility() != Visibility::Collapsed) {
        SetSaved(c, e, UIElement::VisibilityProperty(),
                 winrt::box_value(Visibility::Collapsed));
    }
    if (e.MaxWidth() != 0) {
        SetSaved(c, e, FrameworkElement::MaxWidthProperty(), winrt::box_value(0.0));
        SetSaved(c, e, UIElement::OpacityProperty(), winrt::box_value(0.0));
        SetSaved(c, e, UIElement::IsHitTestVisibleProperty(),
                 winrt::box_value(false));
    }
}

void ApplyHdIcon(DockCtx* c, ItemState& st, FrameworkElement const& item) {
    std::wstring aid(Automation::AutomationProperties::GetAutomationId(item));
    const std::wstring prefix = L"Appid: ";
    if (aid.compare(0, prefix.size(), prefix) != 0 || aid.size() <= prefix.size()) {
        return;
    }
    std::wstring aumid = aid.substr(prefix.size());
    auto img = FindByName(item, L"Icon").try_as<Controls::Image>();
    if (!img) {
        return;
    }
    Media::Imaging::WriteableBitmap bmp{nullptr};
    auto it = c->hdBitmaps.find(aumid);
    if (it != c->hdBitmaps.end()) {
        bmp = it->second;
    } else {
        auto ic = RequestHdIcon(aumid);
        if (!ic) {
            return;  // Still loading.
        }
        if (!ic->failed && ic->w > 0) {
            bmp = MakeHdBitmap(*ic);
        }
        c->hdBitmaps.emplace(aumid, bmp);
        DiagLog(L"HD icon %s: %dx%d", aumid.c_str(), ic->w, ic->h);
    }
    if (!bmp) {
        return;
    }
    if (img.Source() != bmp) {
        SetSaved(c, img, Controls::Image::SourceProperty(), bmp);
    }
    st.hdFor = aumid;
}

bool ClassifyItem(std::wstring const& cls, ItemKind* kind) {
    if (cls == L"Taskbar.TaskListButton") {
        *kind = ItemKind::App;
        return true;
    }
    if (cls == L"Taskbar.ExperienceToggleButton" ||
        cls == L"Taskbar.AugmentedEntryPointButton" ||
        cls == L"Taskbar.SearchBoxButton" ||
        cls == L"Taskbar.OverflowToggleButton") {
        *kind = ItemKind::System;
        return true;
    }
    return false;
}

void StartBounce(ItemState& st, int mode, double now) {
    if (st.bounceMode == mode) {
        return;
    }
    if (st.bounceMode == 1 && mode == 2) {
        return;  // Let the launch bounce finish first.
    }
    st.bounceMode = mode;
    st.bounceStart = now;
    st.bounceCycle = 0;
}

// Walks the taskbar buttons: new ones get styled, states are read.
void Maintain(DockCtx* c) {
    auto rep = c->repeater.get();
    if (!rep) {
        return;
    }
    const double now = NowSec();
    bool wake = false;

    for (auto& [key, st] : c->items) {
        st.present = false;
    }

    int n = VisualTreeHelper::GetChildrenCount(rep);
    for (int i = 0; i < n; i++) {
        auto child = VisualTreeHelper::GetChild(rep, i).try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        ItemKind kind;
        auto cls = ClassName(child);
        void* key = winrt::get_abi(child);
        if (g_s.appsOnly && cls != L"Taskbar.TaskListButton") {
            auto ex = c->extras.find(key);
            if (ex == c->extras.end()) {
                ex = c->extras.emplace(key, IsExtra(child, cls)).first;
            }
            if (ex->second) {
                HideExtra(c, child);
                continue;
            }
        }
        if (!ClassifyItem(cls, &kind)) {
            continue;
        }
        auto it = c->items.find(key);
        bool isNew = it == c->items.end();
        if (!isNew && !it->second.item.get()) {
            c->items.erase(it);
            isNew = true;
        }
        if (isNew) {
            ItemState st;
            st.item = winrt::make_weak(child);
            st.kind = kind;
            it = c->items.emplace(key, std::move(st)).first;
            StyleItem(c, it->second, child);
            bool attention = false;
            it->second.running = IsRunningFromStates(it->second, &attention);
            it->second.attention = attention;
            if (now - c->created > 2.0 && kind == ItemKind::App) {
                if (g_s.popIn) {
                    it->second.pop = 0.2;
                    it->second.popStart = now;
                }
                if (g_s.bounceLaunch) {
                    StartBounce(it->second, 1, now);
                }
                wake = true;
            }
        } else {
            auto& st = it->second;
            // Someone else took over a transform: re-attach.
            if (st.itemXfOk && child.RenderTransform() != st.itemXf) {
                st.itemXfOk = false;
            }
            auto icon = st.icon.get();
            if (st.iconXfOk && (!icon || icon.RenderTransform() != st.iconXf)) {
                AttachIconTransform(c, st, child);
            }
        }

        auto& st = it->second;
        st.present = true;
        if (st.kind == ItemKind::App && g_s.hdIcons) {
            ApplyHdIcon(c, st, child);
        }
        if (st.kind == ItemKind::App) {
            bool attention = false;
            bool running = IsRunningFromStates(st, &attention);
            if (attention && !st.attention && g_s.bounceAttention) {
                StartBounce(st, 2, now);
                wake = true;
            }
            st.running = running;
            st.attention = attention;
        }
    }

    for (auto it = c->items.begin(); it != c->items.end();) {
        if (!it->second.present) {
            if (c->pressKey == it->first) {
                c->pressKey = nullptr;
            }
            it = c->items.erase(it);
        } else {
            ++it;
        }
    }

    if (wake) {
        StartRendering(c);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Per-frame update

// Integral of the cosine bell (1 + cos(pi u / R)) / 2 from 0 to u.
double BellIntegral(double u, double R) {
    if (u >= R) {
        return R / 2;
    }
    if (u <= -R) {
        return -R / 2;
    }
    return u / 2 + R / (2 * kPi) * std::sin(kPi * u / R);
}

double Bell(double u, double R) {
    if (u >= R || u <= -R) {
        return 0;
    }
    return (1 + std::cos(kPi * u / R)) / 2;
}

bool CursorOverTaskbar(DockCtx* c) {
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return false;
    }
    HWND w = WindowFromPoint(pt);
    return w && GetAncestor(w, GA_ROOT) == c->hwnd;
}

void SetCanvasRect(FrameworkElement const& e,
                   double l,
                   double t,
                   double w,
                   double h) {
    Controls::Canvas::SetLeft(e, l);
    Controls::Canvas::SetTop(e, t);
    if (std::isnan(e.Width()) || std::fabs(e.Width() - w) > 0.05) {
        e.Width(std::max(0.0, w));
    }
    if (std::isnan(e.Height()) || std::fabs(e.Height() - h) > 0.05) {
        e.Height(std::max(0.0, h));
    }
}

void SetCorner(Controls::Border const& b, double r) {
    auto cur = b.CornerRadius();
    if (std::fabs(cur.TopLeft - r) > 0.05) {
        b.CornerRadius({r, r, r, r});
    }
}

POINT IslandOrigin(DockCtx* c) {
    HWND island = FindWindowExW(
        c->hwnd, nullptr, L"Windows.UI.Composition.DesktopWindowContentBridge",
        nullptr);
    RECT rc{};
    GetWindowRect(island ? island : c->hwnd, &rc);
    return {rc.left, rc.top};
}

double DpiOf(DockCtx* c) {
    if (auto root = c->rootGrid.get()) {
        try {
            double s = root.XamlRoot().RasterizationScale();
            if (s > 0.1) {
                return s;
            }
        } catch (...) {
        }
    }
    return 1.0;
}

void StopRendering(DockCtx* c) {
    if (c->rendering) {
        Media::CompositionTarget::Rendering(c->renderTok);
        c->rendering = false;
    }
}

// The cursor in canvas coordinates; false when it isn't over this taskbar.
// Read from the system rather than from XAML pointer events, which the
// taskbar's buttons don't always pass on.
bool CursorInCanvas(DockCtx* c, double* x, double* y) {
    if (!c->canvas || !CursorOverTaskbar(c)) {
        return false;
    }
    POINT pt;
    GetCursorPos(&pt);
    POINT o = IslandOrigin(c);
    double dpi = DpiOf(c);
    auto rp = c->canvas.TransformToVisual(nullptr).TransformPoint({0, 0});
    *x = (pt.x - o.x) / dpi - rp.X;
    *y = (pt.y - o.y) / dpi - rp.Y;
    return true;
}

// Returns true when something changed that needs frames.
bool UpdateHover(DockCtx* c) {
    double x = 0, y = 0;
    bool over = CursorInCanvas(c, &x, &y);
    bool inside = false;
    if (over && c->dockValid) {
        inside = c->hovering ? (x >= c->dockL - 2 && x <= c->dockR + 2)
                             : (x >= c->restL && x <= c->restR);
    }
    bool changed = inside != c->hovering ||
                   (inside && std::fabs(x - c->mouseX) > 0.01);
    if (over) {
        c->mouseX = x;
    }
    c->hovering = inside;
    return changed;
}

ItemState* HitItem(DockCtx* c, double x, void** keyOut = nullptr) {
    ItemState* best = nullptr;
    double bestDist = 1e9;
    for (auto& [key, st] : c->items) {
        if (!st.inDock || !st.item.get()) {
            continue;
        }
        double d = std::fabs(x - (st.center + st.dx));
        if (d <= st.half && d < bestDist) {
            best = &st;
            bestDist = d;
            if (keyOut) {
                *keyOut = key;
            }
        }
    }
    return best;
}

// Mouse button, read from the system (see CursorInCanvas).
bool PollPress(DockCtx* c) {
    int vk = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
    bool down = (GetAsyncKeyState(vk) & 0x8000) != 0;
    bool changed = false;
    if (down && !c->mouseDown) {
        void* key = nullptr;
        if (c->hovering) {
            if (ItemState* st = HitItem(c, c->mouseX, &key)) {
                c->pressKey = key;
                if (g_s.clickEffect) {
                    st->pressTarget = 0.86;
                }
                changed = true;
            }
        }
    } else if (!down && c->mouseDown && c->pressKey) {
        auto it = c->items.find(c->pressKey);
        if (it != c->items.end()) {
            auto& st = it->second;
            st.pressTarget = 1;
            void* key = nullptr;
            bool sameItem = c->hovering && HitItem(c, c->mouseX, &key) &&
                            key == c->pressKey;
            if (sameItem && g_s.bounceLaunch && st.kind == ItemKind::App &&
                !st.running && st.bounceMode == 0) {
                StartBounce(st, 1, NowSec());
            }
        }
        c->pressKey = nullptr;
        changed = true;
    }
    c->mouseDown = down;
    return changed;
}

void ResetItemTransforms(ItemState* s) {
    s->scale = 1;
    s->dx = 0;
    s->inDock = false;
    if (s->itemXfOk) {
        s->itemXf.TranslateX(0);
    }
    if (s->iconXfOk) {
        s->iconXf.ScaleX(1);
        s->iconXf.ScaleY(1);
        s->iconXf.TranslateX(0);
        s->iconXf.TranslateY(0);
    }
}

// The dock's current glass color, shared with the desktop clock so both are
// made of the same glass.
struct SharedGlass {
    bool valid = false;
    bool light = false;
    double a = 0, r = 0, g = 0, b = 0;  // 0..255
};
std::mutex g_glassLock;
SharedGlass g_glass;

// Reads the screen just above the dock (what the glass sits on) and picks a
// tint from it: light content gives light glass, dark content dark glass.
void SampleBackground(DockCtx* c) {
    if (!c->dockValid || c->hovering || c->labelAlpha > 0.01 || c->pressKey) {
        return;
    }
    RECT wr;
    if (!IsWindowVisible(c->hwnd) || !GetWindowRect(c->hwnd, &wr)) {
        return;
    }
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(c->hwnd, MONITOR_DEFAULTTONEAREST), &mi);
    if (wr.top >= mi.rcMonitor.bottom - 6) {
        return;  // Auto-hidden.
    }
    const double dpi = DpiOf(c);
    POINT o = IslandOrigin(c);
    int x0 = o.x + (int)((c->canvasX + c->dockL + 8) * dpi);
    int x1 = o.x + (int)((c->canvasX + c->dockR - 8) * dpi);
    int yTop = o.y + (int)((c->canvasY + c->dockT) * dpi);
    int y0 = yTop - (int)(18 * dpi), y1 = yTop - (int)(3 * dpi);
    x0 = std::max<int>(x0, mi.rcMonitor.left);
    x1 = std::min<int>(x1, mi.rcMonitor.right);
    y0 = std::max<int>(y0, mi.rcMonitor.top);
    if (x1 - x0 < 8 || y1 - y0 < 2) {
        return;
    }
    // Shrunk while copying: a cheap average.
    const int sw = 64, sh = 4;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = sw;
    bi.bmiHeader.biHeight = -sh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    double r = 0, g = 0, b = 0;
    if (bmp && bits) {
        HGDIOBJ old = SelectObject(mem, bmp);
        SetStretchBltMode(mem, HALFTONE);
        SetBrushOrgEx(mem, 0, 0, nullptr);
        ok = StretchBlt(mem, 0, 0, sw, sh, screen, x0, y0, x1 - x0, y1 - y0,
                        SRCCOPY);
        GdiFlush();
        if (ok) {
            auto* px = static_cast<uint8_t*>(bits);
            for (int i = 0; i < sw * sh; i++) {
                b += px[i * 4];
                g += px[i * 4 + 1];
                r += px[i * 4 + 2];
            }
            r /= sw * sh;
            g /= sw * sh;
            b /= sw * sh;
        }
        SelectObject(mem, old);
        DeleteObject(bmp);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    if (!ok) {
        return;
    }

    const double lum = (0.2126 * r + 0.7152 * g + 0.0722 * b) / 255;
    // Hysteresis so it doesn't flicker on mid-tones.
    bool light = c->adaptLight ? lum > 0.47 : lum > 0.58;
    // Toward white or black, and a little less saturated: frosted glass.
    const double mixTo = light ? 255 : 0;
    const double mix = light ? 0.55 : 0.45;
    const double grey = (r + g + b) / 3;
    auto chan = [&](double v) {
        v = v * 0.75 + grey * 0.25;
        return v + (mixTo - v) * mix;
    };
    const double strength = 0.45 + g_s.glassTint * 0.6;  // 0.57 at 20%.
    c->tintTarget[0] = 255 * ClampD(strength, 0, 0.9);
    c->tintTarget[1] = chan(r);
    c->tintTarget[2] = chan(g);
    c->tintTarget[3] = chan(b);
    {
        std::lock_guard<std::mutex> lock(g_glassLock);
        g_glass.valid = true;
        g_glass.light = light;
        g_glass.a = c->tintTarget[0];
        g_glass.r = c->tintTarget[1];
        g_glass.g = c->tintTarget[2];
        g_glass.b = c->tintTarget[3];
    }
    if (!c->haveSample) {
        std::copy(c->tintTarget, c->tintTarget + 4, c->tintCur);
        c->haveSample = true;
        DiagLog(L"Adaptive glass: bg %.0f,%.0f,%.0f lum=%.2f light=%d", r, g, b,
                lum, light);
    }
    if (light != c->adaptLight) {
        c->adaptLight = light;
        c->light = light;
        ApplyMaterials(c);
        StartRendering(c);
    }
}

// Glides the tint toward the latest sample.
void AnimateTint(DockCtx* c) {
    if (!c->tintBrush || !c->haveSample) {
        return;
    }
    bool moved = false;
    for (int i = 0; i < 4; i++) {
        double d = c->tintTarget[i] - c->tintCur[i];
        if (std::fabs(d) > 0.5) {
            c->tintCur[i] += d * 0.18;
            moved = true;
        } else {
            c->tintCur[i] = c->tintTarget[i];
        }
    }
    wu::Color col{(uint8_t)std::lround(c->tintCur[0]),
                  (uint8_t)std::lround(c->tintCur[1]),
                  (uint8_t)std::lround(c->tintCur[2]),
                  (uint8_t)std::lround(c->tintCur[3])};
    auto cur = c->tintBrush.Color();
    if (moved || cur.A != col.A || cur.R != col.R || cur.G != col.G ||
        cur.B != col.B) {
        c->tintBrush.Color(col);
    }
}

void Tick(DockCtx* c) {
    auto root = c->rootGrid.get();
    auto rep = c->repeater.get();
    if (!root || !rep || !c->canvas) {
        StopRendering(c);
        return;
    }

    const double now = NowSec();
    double dt = now - c->lastTick;
    if (dt <= 0 || dt > 0.05) {
        dt = 1.0 / 60;
    }
    c->lastTick = now;
    const double speed = g_s.speed;

    bool animating = UpdateHover(c);
    animating |= PollPress(c);

    // Everything is measured in our canvas' space (which is also where the
    // glass is drawn); rootPos is the canvas in window coordinates.
    const auto repPos = rep.TransformToVisual(c->canvas).TransformPoint({0, 0});
    const auto rootPos =
        c->canvas.TransformToVisual(nullptr).TransformPoint({0, 0});
    c->canvasX = rootPos.X;
    c->canvasY = rootPos.Y;

    // Gather the rest layout of every button.
    std::vector<ItemState*> list;
    for (auto& [key, st] : c->items) {
        auto item = st.item.get();
        if (!item || item.Visibility() != Visibility::Visible ||
            item.ActualWidth() < 1) {
            st.inDock = false;
            continue;
        }
        auto off = item.ActualOffset();
        st.left = repPos.X + off.x;
        st.width = item.ActualWidth();
        st.center = st.left + st.width / 2;
        double top = repPos.Y + off.y;
        double h = item.ActualHeight();
        st.itemBottom = top + h;
        if (st.left + st.width < 0 || st.left > root.ActualWidth()) {
            st.inDock = false;
            continue;
        }
        auto icon = st.icon.get();
        if (icon && icon.ActualHeight() > 0) {
            double iy = 0;
            if (icon != item) {
                if (auto parent = VisualTreeHelper::GetParent(icon)
                                      .try_as<UIElement>()) {
                    auto io = icon.ActualOffset();
                    iy = parent.TransformToVisual(item)
                             .TransformPoint({io.x, io.y})
                             .Y;
                }
            }
            st.iconTop = top + iy;
            st.iconH = icon.ActualHeight();
            st.iconW = icon.ActualWidth();
        } else {
            st.iconTop = top + h * 0.3;
            st.iconH = h * 0.4;
            st.iconW = std::min(st.width, h) * 0.4;
        }
        list.push_back(&st);
    }
    std::sort(list.begin(), list.end(),
              [](ItemState* a, ItemState* b) { return a->left < b->left; });

    // Split into clusters (Widgets sits far left on a centered taskbar) and
    // take the one with the most apps.
    std::vector<ItemState*> cluster;
    {
        std::vector<ItemState*> cur, best;
        int bestApps = -1;
        auto finish = [&] {
            int apps = 0;
            for (auto* s : cur) {
                apps += s->kind == ItemKind::App;
            }
            if (!cur.empty() &&
                (apps > bestApps ||
                 (apps == bestApps && cur.size() > best.size()))) {
                bestApps = apps;
                best = cur;
            }
            cur.clear();
        };
        for (auto* s : list) {
            if (!cur.empty()) {
                auto* prev = cur.back();
                if (s->left - (prev->left + prev->width) > 24) {
                    finish();
                }
            }
            cur.push_back(s);
        }
        finish();
        cluster = std::move(best);
    }

    for (auto* s : list) {
        if (std::find(cluster.begin(), cluster.end(), s) == cluster.end()) {
            ResetItemTransforms(s);
        }
    }

    if (cluster.empty()) {
        c->dockValid = false;
        c->hovering = false;
        c->dockGlass.Visibility(Visibility::Collapsed);
        c->separator.Visibility(Visibility::Collapsed);
        for (auto& sh : c->shadows) {
            sh.Visibility(Visibility::Collapsed);
        }
        StopRendering(c);
        return;
    }

    // Reference icon size: the median app icon (buttons like Overflow have no
    // real icon and would skew it).
    double S = 0, itemBottomMax = 0;
    std::vector<double> appH, allH;
    for (auto* s : cluster) {
        S += s->width;
        itemBottomMax = std::max(itemBottomMax, s->itemBottom);
        if (s->iconH > 0) {
            allH.push_back(s->iconH);
            if (s->kind == ItemKind::App) {
                appH.push_back(s->iconH);
            }
        }
    }
    S /= cluster.size();
    auto& hs = appH.empty() ? allH : appH;
    double iconH = 16;
    if (!hs.empty()) {
        std::nth_element(hs.begin(), hs.begin() + hs.size() / 2, hs.end());
        iconH = hs[hs.size() / 2];
    }
    const double I = iconH;
    // Items without a normal-sized icon only magnify, they don't grow.
    for (auto* s : cluster) {
        s->oddIcon = s->iconH > iconH * 1.5;
        if (s->oddIcon) {
            s->iconW = I;
        }
    }

    // Where the icons stand: their bottom just above the running dot.
    const double iconBottom = itemBottomMax - g_s.bottomMargin - g_s.dotSize -
                              5 + g_s.iconOffsetY;
    const double room = rootPos.Y + iconBottom - 1;  // Space above, in window.

    // Base icon size (bigger than Windows' own), and magnification, both
    // kept inside the window unless overflow is allowed.
    double b = g_s.iconSize > 0 ? g_s.iconSize / iconH : 1.0;
    b = ClampD(b, 0.5, 4.0);
    double M = g_s.magnification;
    if (!g_s.allowOverflow) {
        double maxTotal = std::max(1.0, room / iconH);
        double keepZoom = std::min(M, 1.35);
        b = std::min(b, std::max(1.0, maxTotal / keepZoom));
        b = std::min(b, maxTotal);
        M = ClampD(maxTotal / b, 1.0, M);
    }

    // Bigger icons need bigger slots: spread the rest layout from the middle.
    const double S2 = S + I * (b - 1);
    const double grow = S > 0 ? S2 / S : 1;
    auto* first = cluster.front();
    auto* last = cluster.back();
    const double cc = (first->left + last->left + last->width) / 2;

    c->restL = cc + (first->center - cc) * grow - S2 / 2 - g_s.padX;
    c->restR = cc + (last->center - cc) * grow + S2 / 2 + g_s.padX;

    // Centered on the screen like the macOS Dock, clear of the tray.
    double shift = 0.0;
    if (g_s.centerDock) {
        // The glass is drawn around the first and last icon centers, so
        // center those (button widths differ: Start is wider than apps).
        const double midC =
            cc + ((first->center + last->center) / 2 - cc) * grow;
        shift = root.ActualWidth() / 2 - midC;
        double limitR = root.ActualWidth() - 8;
        if (auto tray = c->tray.get(); tray && tray.ActualWidth() > 0) {
            limitR = tray.TransformToVisual(c->canvas).TransformPoint({0, 0}).X - 16;
        }
        shift = std::min(shift, limitR - c->restR);
        shift = std::max(shift, 8 - c->restL);
    }
    if (std::fabs(shift - c->shift) > 0.5) {
        animating = true;
        c->shift += (shift - c->shift) * Smooth(10.0 * speed, dt);
    } else {
        c->shift = shift;
    }
    c->restL += c->shift;
    c->restR += c->shift;
    c->dockValid = true;

    // Hover intensity.
    double target = c->hovering && M > 1.001 ? 1.0 : 0.0;
    double rate = (target > c->intensity ? 13.0 : 8.0) * speed;
    c->intensity += (target - c->intensity) * Smooth(rate, dt);
    if (std::fabs(target - c->intensity) < 0.0015) {
        c->intensity = target;
    } else {
        animating = true;
    }
    const double a = c->intensity;
    const double R = std::max(1.0, g_s.range) * S2;
    const double k = ClampD(I * b / S2 * 1.2, 0.3, 1.0);
    const double mx = c->mouseX;
    if (now < c->settleUntil) {
        animating = true;
    }

    for (auto* s : cluster) {
        s->inDock = true;
        const double baseCenter = cc + (s->center - cc) * grow + c->shift;
        const double u = baseCenter - mx;
        const double mag = 1 + a * (M - 1) * Bell(u, R);
        s->scale = mag;
        s->dx = (baseCenter - s->center) + a * (M - 1) * k * BellIntegral(u, R);
        s->half = S2 / 2 + s->iconW * b * (mag - 1) / 2;

        // Click squeeze.
        s->press += (s->pressTarget - s->press) * Smooth(30.0 * speed, dt);
        if (std::fabs(s->press - s->pressTarget) < 0.002) {
            s->press = s->pressTarget;
        } else {
            animating = true;
        }

        // Pop-in.
        if (s->popStart >= 0) {
            double p = (now - s->popStart) / (0.42 / speed);
            if (p >= 1) {
                s->pop = 1;
                s->popStart = -1;
            } else {
                s->pop = 0.2 + 0.8 * EaseOutBack(p);
                animating = true;
            }
        }

        // Bounce: a ball-like parabola per cycle.
        s->bounceY = 0;
        if (s->bounceMode) {
            const double period = (s->bounceMode == 1 ? 0.62 : 0.55) / speed;
            const double pause = (s->bounceMode == 1 ? 0.04 : 0.55) / speed;
            const double cycle = period + pause;
            double t = now - s->bounceStart;
            int idx = (int)(t / cycle);
            if (idx != s->bounceCycle) {
                s->bounceCycle = idx;
                bool stop = s->bounceMode == 1
                                ? (s->running || idx >= g_s.launchBounces)
                                : (!s->attention || idx >= 40);
                if (stop) {
                    s->bounceMode = 0;
                }
            }
            if (s->bounceMode) {
                double local = t - idx * cycle;
                if (local < period) {
                    double p = local / period;
                    double H = g_s.bounceHeight;
                    if (!g_s.allowOverflow) {
                        H = ClampD(room - iconH * b * mag, 0.0, H);
                    }
                    s->bounceY = H * 4 * p * (1 - p);
                }
                animating = true;
            }
        }

        // Apply.
        const double bi = s->oddIcon ? 1.0 : b;
        const double sc = bi * (s->oddIcon ? 1.0 : mag) * s->press * s->pop;
        const double offY =
            s->oddIcon ? 0.0 : iconBottom - (s->iconTop + s->iconH);
        if (s->itemXfOk) {
            s->itemXf.TranslateX(s->dx);
        }
        if (s->iconXfOk) {
            if (auto icon = s->icon.get()) {
                s->iconXf.CenterX(icon.ActualWidth() / 2);
                s->iconXf.CenterY(icon.ActualHeight());
            }
            s->iconXf.ScaleX(sc);
            s->iconXf.ScaleY(sc);
            s->iconXf.TranslateX(s->itemXfOk ? 0 : s->dx);
            s->iconXf.TranslateY(offY - s->bounceY);
        }
    }

    // Dock body.
    c->dockL = first->center + first->dx - first->half - g_s.padX;
    c->dockR = last->center + last->dx + last->half + g_s.padX;
    c->dockT = std::max(1.0, iconBottom - iconH * b - g_s.padTop);
    c->dockB = itemBottomMax - g_s.bottomMargin;
    if (c->dockB - c->dockT < 8) {
        c->dockT = std::max(0.0, c->dockB - 8);
    }

    if (c->diagFrames < 2 || (c->hovering && !c->diagHover)) {
        c->diagFrames++;
        c->diagHover = c->diagHover || c->hovering;
        DiagLog(L"Frame: n=%zu S=%.1f I=%.1f iconH=%.1f b=%.2f M=%.2f a=%.2f "
                L"hover=%d mx=%.0f dock=%.0f..%.0f y=%.0f..%.0f room=%.0f",
                cluster.size(), S, I, iconH, b, M, a, c->hovering, mx, c->dockL,
                c->dockR, c->dockT, c->dockB, room);
    }

    const double dockH = c->dockB - c->dockT;
    const double radius =
        g_s.cornerRadius > 0 ? g_s.cornerRadius : std::round(dockH * 0.36);
    c->dockGlass.Visibility(Visibility::Visible);
    SetCanvasRect(c->dockGlass, c->dockL, c->dockT, c->dockR - c->dockL, dockH);
    // Soft shadow rings around the glass (it floats above the desktop).
    for (size_t i = 0; i < c->shadows.size(); i++) {
        double e = 1.0 + i * 2.0;
        double oy = 0.5 + i * 0.6;
        auto& sh = c->shadows[i];
        sh.Visibility(Visibility::Visible);
        SetCanvasRect(sh, c->dockL - e, c->dockT - e + oy,
                      c->dockR - c->dockL + 2 * e, dockH + 2 * e);
        SetCorner(sh, radius + e);
        if (std::fabs(sh.BorderThickness().Left - 2) > 0.01) {
            sh.BorderThickness({2, 2, 2, 2});
        }
    }
    SetCorner(c->dockGlass, radius);
    SetCorner(c->dockSheen, std::max(0.0, radius - 1));

    // Separator between the system buttons and the apps.
    ItemState* lastSys = nullptr;
    ItemState* firstApp = nullptr;
    for (size_t i = 0; i + 1 < cluster.size(); i++) {
        if (cluster[i]->kind == ItemKind::System &&
            cluster[i + 1]->kind == ItemKind::App) {
            lastSys = cluster[i];
            firstApp = cluster[i + 1];
            break;
        }
    }
    if (g_s.separator && lastSys && firstApp) {
        double x1 = lastSys->center + lastSys->dx +
                    lastSys->iconW * b * lastSys->scale / 2;
        double x2 = firstApp->center + firstApp->dx -
                    firstApp->iconW * b * firstApp->scale / 2;
        double sx = std::round((x1 + x2) / 2);
        double sh = dockH * 0.56;
        c->separator.Visibility(Visibility::Visible);
        SetCanvasRect(c->separator, sx, c->dockT + (dockH - sh) / 2, 1, sh);
    } else {
        c->separator.Visibility(Visibility::Collapsed);
    }

    // Tray capsule.
    if (c->trayGlass) {
        auto tray = c->tray.get();
        if (g_s.tray == TrayStyle::Pill && tray && tray.ActualWidth() > 0 &&
            tray.Visibility() == Visibility::Visible) {
            auto p = tray.TransformToVisual(c->canvas).TransformPoint({0, 0});
            double l = p.X - 4;
            double r = std::min(p.X + tray.ActualWidth() + 4,
                                root.ActualWidth() - 4);
            c->trayGlass.Visibility(Visibility::Visible);
            SetCanvasRect(c->trayGlass, l, c->dockT, r - l, dockH);
            SetCorner(c->trayGlass, radius);
            SetCorner(c->traySheen, std::max(0.0, radius - 1));
        } else {
            c->trayGlass.Visibility(Visibility::Collapsed);
        }
    }

    // App name label.
    double labelTarget = 0;
    if (g_s.labels && c->hovering && a > 0.05 && !c->pressKey) {
        if (ItemState* hovered = HitItem(c, mx)) {
            auto item = hovered->item.get();
            std::wstring name =
                item ? CleanAppName(std::wstring(
                           Automation::AutomationProperties::GetName(item)))
                     : L"";
            if (!name.empty()) {
                double dpi = DpiOf(c);
                EnsureLabelWindow(c);
                if (name != c->labelText || !c->labelBmp) {
                    RenderLabel(c, name, dpi);
                }
                POINT origin = IslandOrigin(c);
                double topY = iconBottom - hovered->bounceY -
                              iconH * b * hovered->scale;
                double rise = (1 - c->labelAlpha) * 4;
                c->labelX = origin.x +
                            (rootPos.X + hovered->center + hovered->dx) * dpi;
                c->labelY = origin.y + (rootPos.Y + topY - 2 + rise) * dpi;
                labelTarget = 1;
            }
        }
    }
    if (c->label) {
        double lr = Smooth((labelTarget > c->labelAlpha ? 22.0 : 14.0) * speed,
                           dt);
        c->labelAlpha += (labelTarget - c->labelAlpha) * lr;
        if (std::fabs(labelTarget - c->labelAlpha) < 0.01) {
            c->labelAlpha = labelTarget;
        } else {
            animating = true;
        }
        UpdateLabelWindow(c);
    }

    // Stop the frame loop as soon as nothing moves; the timer restarts it.
    if (!animating) {
        StopRendering(c);
    }
}

void StartRendering(DockCtx* c) {
    if (c->rendering || g_unloading) {
        return;
    }
    c->lastTick = NowSec();
    c->renderTok = Media::CompositionTarget::Rendering(
        [c](wf::IInspectable const&, wf::IInspectable const&) {
            try {
                Tick(c);
            } catch (...) {
                Wh_Log(L"Tick error %08X", winrt::to_hresult());
                StopRendering(c);
            }
        });
    c->rendering = true;
}

////////////////////////////////////////////////////////////////////////////////
// Pointer input: XAML events only wake the frame loop up; hover and clicks are
// read from the system in Tick and in the timer.

void OnPointerMoved(DockCtx* c, Input::PointerRoutedEventArgs const&) {
    StartRendering(c);
}

void OnPointerExited(DockCtx* c) {
    StartRendering(c);
}

void OnPointerPressed(DockCtx* c, Input::PointerRoutedEventArgs const&) {
    StartRendering(c);
}

void OnPointerReleased(DockCtx* c, bool) {
    StartRendering(c);
}

////////////////////////////////////////////////////////////////////////////////
// Setup and teardown

void DestroyCtx(DockCtx* c) {
    StopRendering(c);
    if (c->timer) {
        c->timer.Stop();
        c->timer.Tick(c->timerTok);
        c->timer = nullptr;
    }

    if (auto root = c->rootGrid.get()) {
        auto remove = [&](RoutedEvent const& ev, wf::IInspectable& h) {
            if (h) {
                root.RemoveHandler(ev, h);
                h = nullptr;
            }
        };
        remove(UIElement::PointerMovedEvent(), c->hMoved);
        remove(UIElement::PointerExitedEvent(), c->hExited);
        remove(UIElement::PointerPressedEvent(), c->hPressed);
        remove(UIElement::PointerReleasedEvent(), c->hReleased);
        remove(UIElement::PointerCanceledEvent(), c->hCanceled);
        remove(UIElement::PointerCaptureLostEvent(), c->hCaptureLost);

        if (c->canvas) {
            if (auto panel = root.try_as<Controls::Panel>()) {
                uint32_t idx;
                if (panel.Children().IndexOf(c->canvas, idx)) {
                    panel.Children().RemoveAt(idx);
                }
            }
        }
    }

    // Transforms back to identity before they are removed.
    for (auto& [key, st] : c->items) {
        if (st.itemXf) {
            st.itemXf.TranslateX(0);
        }
        if (st.iconXf) {
            st.iconXf.ScaleX(1);
            st.iconXf.ScaleY(1);
            st.iconXf.TranslateX(0);
            st.iconXf.TranslateY(0);
        }
    }
    RestoreAll(c);
    c->items.clear();

    c->canvas = nullptr;
    c->dockGlass = nullptr;
    c->dockSheen = nullptr;
    c->trayGlass = nullptr;
    c->traySheen = nullptr;
    c->separator = nullptr;
    c->shadows.clear();
    c->tintBrush = nullptr;
    c->hdBitmaps.clear();
    c->extras.clear();

    if (c->label) {
        DestroyWindow(c->label);
        c->label = nullptr;
    }
    if (c->labelBmp) {
        DeleteObject(c->labelBmp);
        c->labelBmp = nullptr;
    }
}

std::pair<Controls::Border, Controls::Border> MakeGlass() {
    Controls::Border glass;
    glass.IsHitTestVisible(false);
    Controls::Border sheen;
    sheen.IsHitTestVisible(false);
    sheen.Margin({1, 1, 1, 1});
    glass.Child(sheen);
    glass.Visibility(Visibility::Collapsed);
    return {glass, sheen};
}

bool SetupCtx(DockCtx* c, XamlRoot const& xamlRoot) {
    auto content = xamlRoot.Content().try_as<FrameworkElement>();
    if (!content) {
        return false;
    }
    // The frame can be the content itself or somewhere below it.
    FrameworkElement frame = winrt::get_class_name(content) == L"Taskbar.TaskbarFrame"
                                 ? content
                                 : FindByClass(content, L"Taskbar.TaskbarFrame");
    if (!frame) {
        DiagLog(L"Setup: no TaskbarFrame yet (content %s)",
                ClassName(content).c_str());
        return false;
    }
    auto rootGrid = FindByName(frame, L"RootGrid");
    auto repeater = FindByName(frame, L"TaskbarFrameRepeater");
    auto panel = rootGrid ? rootGrid.try_as<Controls::Panel>() : nullptr;
    if (!panel || !repeater) {
        DiagLog(L"Setup: RootGrid=%d repeater=%d", (bool)panel, (bool)repeater);
        return false;
    }

    c->created = NowSec();
    c->frame = winrt::make_weak(frame);
    c->rootGrid = winrt::make_weak(rootGrid);
    c->repeater = winrt::make_weak(repeater);
    c->light = GlassIsAdaptive() ? c->adaptLight : GlassIsLight();

    // Hide Windows' own full-width background.
    auto background = FindByClass(rootGrid, L"Taskbar.TaskbarBackground");
    if (background) {
        if (auto fill = FindByName(background, L"BackgroundFill")) {
            c->bgFill = winrt::make_weak(fill.try_as<Shapes::Rectangle>());
            SetSaved(c, fill, UIElement::OpacityProperty(), winrt::box_value(0.0));
        }
        if (auto stroke = FindByName(background, L"BackgroundStroke")) {
            SetSaved(c, stroke, UIElement::OpacityProperty(),
                     winrt::box_value(0.0));
        }
    }

    // Our layer: right above the background, under the buttons.
    c->canvas = Controls::Canvas();
    c->canvas.IsHitTestVisible(false);
    if (auto grid = rootGrid.try_as<Controls::Grid>()) {
        Controls::Grid::SetRowSpan(
            c->canvas, std::max<int>(1, grid.RowDefinitions().Size()));
        Controls::Grid::SetColumnSpan(
            c->canvas, std::max<int>(1, grid.ColumnDefinitions().Size()));
    }
    if (g_s.depth3d && g_s.material != DockMaterial::Solid) {
        for (int i = 0; i < 4; i++) {
            Controls::Border sh;
            sh.IsHitTestVisible(false);
            sh.Visibility(Visibility::Collapsed);
            c->shadows.push_back(sh);
        }
        // Outermost first, so the darker inner rings lie on top.
        for (auto it = c->shadows.rbegin(); it != c->shadows.rend(); ++it) {
            c->canvas.Children().Append(*it);
        }
    }
    auto [dockGlass, dockSheen] = MakeGlass();
    c->dockGlass = dockGlass;
    c->dockSheen = dockSheen;
    c->canvas.Children().Append(dockGlass);

    c->tray = winrt::make_weak(FindByClass(content, L"SystemTray.SystemTrayFrame"));
    if (auto tray = c->tray.get()) {
        if (g_s.tray == TrayStyle::Pill) {
            auto [trayGlass, traySheen] = MakeGlass();
            c->trayGlass = trayGlass;
            c->traySheen = traySheen;
            c->canvas.Children().Append(trayGlass);
        } else if (g_s.tray == TrayStyle::Hidden) {
            SetSaved(c, tray, UIElement::OpacityProperty(), winrt::box_value(0.0));
            SetSaved(c, tray, UIElement::IsHitTestVisibleProperty(),
                     winrt::box_value(false));
        }
    }

    c->separator = Shapes::Rectangle();
    c->separator.RadiusX(0.5);
    c->separator.RadiusY(0.5);
    c->separator.Visibility(Visibility::Collapsed);
    c->canvas.Children().Append(c->separator);

    uint32_t insertAt = 0;
    if (background) {
        uint32_t idx;
        if (panel.Children().IndexOf(background, idx)) {
            insertAt = idx + 1;
        }
    }
    panel.Children().InsertAt(insertAt, c->canvas);

    ApplyMaterials(c);

    // Pointer tracking on the whole taskbar (also already handled events).
    c->hMoved = winrt::box_value(Input::PointerEventHandler(
        [c](wf::IInspectable const&, Input::PointerRoutedEventArgs const& e) {
            try {
                OnPointerMoved(c, e);
            } catch (...) {
            }
        }));
    c->hExited = winrt::box_value(Input::PointerEventHandler(
        [c](wf::IInspectable const&, Input::PointerRoutedEventArgs const&) {
            OnPointerExited(c);
        }));
    c->hPressed = winrt::box_value(Input::PointerEventHandler(
        [c](wf::IInspectable const&, Input::PointerRoutedEventArgs const& e) {
            try {
                OnPointerPressed(c, e);
            } catch (...) {
            }
        }));
    c->hReleased = winrt::box_value(Input::PointerEventHandler(
        [c](wf::IInspectable const&, Input::PointerRoutedEventArgs const&) {
            OnPointerReleased(c, true);
        }));
    c->hCanceled = winrt::box_value(Input::PointerEventHandler(
        [c](wf::IInspectable const&, Input::PointerRoutedEventArgs const&) {
            OnPointerReleased(c, false);
        }));
    c->hCaptureLost = winrt::box_value(Input::PointerEventHandler(
        [c](wf::IInspectable const&, Input::PointerRoutedEventArgs const&) {
            OnPointerReleased(c, false);
        }));
    rootGrid.AddHandler(UIElement::PointerMovedEvent(), c->hMoved, true);
    rootGrid.AddHandler(UIElement::PointerExitedEvent(), c->hExited, true);
    rootGrid.AddHandler(UIElement::PointerPressedEvent(), c->hPressed, true);
    rootGrid.AddHandler(UIElement::PointerReleasedEvent(), c->hReleased, true);
    rootGrid.AddHandler(UIElement::PointerCanceledEvent(), c->hCanceled, true);
    rootGrid.AddHandler(UIElement::PointerCaptureLostEvent(), c->hCaptureLost,
                        true);

    // Housekeeping: new buttons, app states, theme, layout changes.
    c->timer = DispatcherTimer();
    c->timer.Interval(std::chrono::milliseconds(50));
    c->timerTok = c->timer.Tick(
        [c](wf::IInspectable const&, wf::IInspectable const&) {
            try {
                if (g_unloading) {
                    return;
                }
                // The app name label never outlives the hover. The frame
                // loop gets no frames while the auto-hidden taskbar is down,
                // so it can't fade the label out then.
                if (c->labelShown && !CursorOverTaskbar(c)) {
                    c->labelAlpha = 0;
                    UpdateLabelWindow(c);
                }
                // A frame loop that gets no frames (hidden taskbar) counts
                // as asleep, so hover keeps being read here.
                if (c->rendering && NowSec() - c->lastTick > 0.5) {
                    StopRendering(c);
                }
                // Hover and clicks, also while the frame loop sleeps.
                if (!c->rendering) {
                    bool wake = UpdateHover(c);
                    wake |= PollPress(c);
                    if (wake) {
                        StartRendering(c);
                    }
                }
                if (GlassIsAdaptive()) {
                    AnimateTint(c);
                }
                if (++c->timerCount % 4 != 0) {
                    return;
                }
                if (GlassIsAdaptive() && ++c->sampleTick % 3 == 0) {
                    SampleBackground(c);
                }

                bool light = GlassIsAdaptive() ? c->adaptLight : GlassIsLight();
                if (light != c->light) {
                    c->light = light;
                    ApplyMaterials(c);
                }
                if (auto fill = c->bgFill.get(); fill && fill.Opacity() != 0) {
                    fill.Opacity(0);
                    if (g_s.material == DockMaterial::Native) {
                        ApplyMaterials(c);
                    }
                }
                Maintain(c);

                // Layout changed (app opened/closed, moved): follow it.
                double sig = 0;
                for (auto& [key, st] : c->items) {
                    if (auto item = st.item.get()) {
                        auto off = item.ActualOffset();
                        sig += off.x * 1.7 + item.ActualWidth() * 3.1 + off.y;
                    }
                }
                if (auto rep = c->repeater.get()) {
                    sig += rep.TransformToVisual(c->canvas)
                               .TransformPoint({0, 0})
                               .X;
                }
                if (auto root = c->rootGrid.get()) {
                    sig += root.ActualWidth() * 0.37;
                }
                if (auto tray = c->tray.get()) {
                    sig += tray.ActualWidth() * 5.3;
                }
                if (std::fabs(sig - c->lastLayoutSig) > 0.01) {
                    c->lastLayoutSig = sig;
                    c->settleUntil = NowSec() + 0.6;
                    StartRendering(c);
                }
            } catch (...) {
                Wh_Log(L"Timer error %08X", winrt::to_hresult());
            }
        });
    c->timer.Start();

    Maintain(c);
    c->settleUntil = NowSec() + 1.0;
    StartRendering(c);
    DiagLog(L"Dock ready on %p (%zu items), mag=%.2f labels=%d bounce=%d",
            c->hwnd, c->items.size(), g_s.magnification, g_s.labels,
            g_s.bounceLaunch);
    for (auto& [key, st] : c->items) {
        auto item = st.item.get();
        auto icon = st.icon.get();
        DiagLog(L"  item %s app=%d itemXf=%d iconXf=%d icon=%s/%s %.0fx%.0f",
                item ? ClassName(item).c_str() : L"?", st.kind == ItemKind::App,
                st.itemXfOk, st.iconXfOk,
                icon ? ClassName(icon).c_str() : L"-",
                icon ? icon.Name().c_str() : L"-",
                icon ? icon.ActualWidth() : 0.0, icon ? icon.ActualHeight() : 0.0);
    }
    return true;
}

void DumpTree(DependencyObject const& o, int depth, int maxDepth) {
    if (!o || depth > maxDepth) {
        return;
    }
    std::wstring line(depth * 2, L' ');
    line += ClassName(o);
    if (auto fe = o.try_as<FrameworkElement>()) {
        line += L"#" + std::wstring(fe.Name());
        WCHAR buf[160];
        _snwprintf_s(buf, ARRAYSIZE(buf), _TRUNCATE, L" %.0fx%.0f op=%.2f vis=%d",
                     fe.ActualWidth(), fe.ActualHeight(), fe.Opacity(),
                     (int)fe.Visibility());
        line += buf;
        if (auto img = fe.try_as<Controls::Image>()) {
            if (auto src = img.Source().try_as<Media::Imaging::BitmapSource>()) {
                _snwprintf_s(buf, ARRAYSIZE(buf), _TRUNCATE, L" src=%dx%d",
                             src.PixelWidth(), src.PixelHeight());
                line += buf;
            } else if (img.Source()) {
                line += L" src=" + ClassName(img.Source());
            }
        }
        if (auto ctl = fe.try_as<Controls::Control>()) {
            line += L" aid=" + std::wstring(Automation::AutomationProperties::GetAutomationId(fe));
        }
    }
    DiagLog(L"%s", line.c_str());
    int n = VisualTreeHelper::GetChildrenCount(o);
    for (int i = 0; i < n; i++) {
        DumpTree(VisualTreeHelper::GetChild(o, i), depth + 1, maxDepth);
    }
}

bool CtxAlive(DockCtx* c) {
    auto root = c->rootGrid.get();
    if (!root || !c->frame.get() || !c->repeater.get() || !c->canvas) {
        return false;
    }
    auto parent = VisualTreeHelper::GetParent(c->canvas);
    return parent && parent == root;
}

// Runs on the taskbar's thread.
void EnsureDock(void* param) {
    HWND hwnd = (HWND)param;
    if (g_unloading) {
        return;
    }
    DockCtx* existing = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_ctxLock);
        for (auto& c : g_ctxs) {
            if (c->hwnd == hwnd) {
                existing = c.get();
            }
        }
    }
    try {
        if (existing) {
            if (CtxAlive(existing)) {
                return;
            }
            DestroyCtx(existing);
            std::lock_guard<std::mutex> lock(g_ctxLock);
            g_ctxs.erase(std::remove_if(g_ctxs.begin(), g_ctxs.end(),
                                        [&](auto& c) { return c.get() == existing; }),
                         g_ctxs.end());
        }

        WCHAR cls[64];
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        XamlRoot xamlRoot = wcscmp(cls, L"Shell_TrayWnd") == 0
                                ? GetTaskbarXamlRoot(hwnd)
                                : GetSecondaryTaskbarXamlRoot(hwnd);
        if (!xamlRoot) {
            static int misses = 0;
            if (misses++ < 3) {
                DiagLog(L"No XamlRoot for %s %p", cls, hwnd);
            }
            return;
        }
        auto ctx = std::make_unique<DockCtx>();
        ctx->hwnd = hwnd;
        if (!SetupCtx(ctx.get(), xamlRoot)) {
            DestroyCtx(ctx.get());
            return;
        }
        std::lock_guard<std::mutex> lock(g_ctxLock);
        g_ctxs.push_back(std::move(ctx));
    } catch (...) {
        Wh_Log(L"EnsureDock error %08X", winrt::to_hresult());
    }
}

void DestroyDockForWindow(void* param) {
    HWND hwnd = (HWND)param;
    std::unique_ptr<DockCtx> victim;
    {
        std::lock_guard<std::mutex> lock(g_ctxLock);
        for (auto it = g_ctxs.begin(); it != g_ctxs.end(); ++it) {
            if ((*it)->hwnd == hwnd) {
                victim = std::move(*it);
                g_ctxs.erase(it);
                break;
            }
        }
    }
    if (victim) {
        try {
            DestroyCtx(victim.get());
        } catch (...) {
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Finding taskbars (primary and other monitors)

std::mutex g_scanLock;
HANDLE g_stopEvent;
HANDLE g_scanThread;

std::vector<HWND> FindTaskbarWindows() {
    std::vector<HWND> result;
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            if (pid != GetCurrentProcessId()) {
                return TRUE;
            }
            WCHAR cls[64];
            if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
                (wcscmp(cls, L"Shell_TrayWnd") == 0 ||
                 wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0)) {
                ((std::vector<HWND>*)lp)->push_back(hwnd);
            }
            return TRUE;
        },
        (LPARAM)&result);
    return result;
}

void ScanTaskbars() {
    std::lock_guard<std::mutex> lock(g_scanLock);
    if (g_unloading) {
        return;
    }
    auto wnds = FindTaskbarWindows();
    for (HWND hwnd : wnds) {
        RunFromWindowThread(hwnd, EnsureDock, hwnd);
    }
    // Forget taskbars that are gone (monitor unplugged). Their XAML went with
    // the window; the leftovers are leaked on purpose rather than released
    // from the wrong thread.
    std::lock_guard<std::mutex> ctxLock(g_ctxLock);
    for (auto it = g_ctxs.begin(); it != g_ctxs.end();) {
        if (!IsWindow((*it)->hwnd)) {
            (void)it->release();
            it = g_ctxs.erase(it);
        } else {
            ++it;
        }
    }
}

// Taskbar auto-hide, so maximized apps use the whole screen (the dock floats
// in when the pointer reaches the bottom). Explorer may apply its own saved
// taskbar state a while after starting and overwrite ours, so it's checked
// every scan for a minute after the taskbar is found; after that the user's
// own choice in Settings is left alone. The state found first is put back on
// unload.
bool g_autoHideSet = false;
LPARAM g_autoHidePrev = 0;
ULONGLONG g_autoHideUntil = 0;
constexpr ULONGLONG kAutoHideEnforceMs = 60000;
// The dock may already be hidden when it should stay visible (mod loaded with
// auto-hide on, or the setting just turned on): show it once.
std::atomic<bool> g_dockUnhidePending{true};

// With auto-hide on, apps use the full screen; these keep the dock itself on
// screen anyway, floating over them like the macOS Dock.
bool KeepDockShown() {
    return g_s.autoHide && g_s.keepVisible && !g_unloading;
}

using TrayUI__Hide_t = void(WINAPI*)(void* pThis);
TrayUI__Hide_t TrayUI__Hide_Original;
void WINAPI TrayUI__Hide_Hook(void* pThis) {
    if (KeepDockShown()) {
        return;
    }
    TrayUI__Hide_Original(pThis);
}

using CSecondaryTray__AutoHide_t = void(WINAPI*)(void* pThis, bool param1);
CSecondaryTray__AutoHide_t CSecondaryTray__AutoHide_Original;
void WINAPI CSecondaryTray__AutoHide_Hook(void* pThis, bool param1) {
    if (KeepDockShown()) {
        return;
    }
    CSecondaryTray__AutoHide_Original(pThis, param1);
}

UINT_PTR AppBarState(HWND tray, UINT msg, LPARAM state) {
    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = tray;
    abd.lParam = state;
    return SHAppBarMessage(msg, &abd);
}

void EnsureAutoHide() {
    if (!g_s.autoHide) {
        return;
    }
    // Without the hide hook the dock couldn't stay visible: leave the
    // taskbar alone rather than have the dock disappear.
    if (g_s.keepVisible && !TrayUI__Hide_Original) {
        return;
    }
    const ULONGLONG now = GetTickCount64();
    if (g_autoHideSet && now > g_autoHideUntil && !g_dockUnhidePending) {
        return;
    }
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    if (!tray || !GetWindowThreadProcessId(tray, &pid) || pid != GetCurrentProcessId()) {
        return;
    }
    LPARAM state = (LPARAM)AppBarState(tray, ABM_GETSTATE, 0);
    if (!g_autoHideSet) {
        g_autoHidePrev = state;
        g_autoHideSet = true;
        g_autoHideUntil = now + kAutoHideEnforceMs;
    }
    if (!(state & ABS_AUTOHIDE)) {
        // Hiding is blocked by the hooks when the dock should stay visible.
        AppBarState(tray, ABM_SETSTATE, state | ABS_AUTOHIDE);
        DiagLog(L"Auto-hide turned on");
        g_dockUnhidePending = false;
    } else if (g_dockUnhidePending.exchange(false) && g_s.keepVisible) {
        // Already auto-hide, the dock may be slid away: turning auto-hide off
        // shows it, and turning it back on can't hide it again.
        AppBarState(tray, ABM_SETSTATE, state & ~(LPARAM)ABS_AUTOHIDE);
        AppBarState(tray, ABM_SETSTATE, state);
        DiagLog(L"Dock shown");
    }
}

void RestoreAutoHide() {
    if (!g_autoHideSet) {
        return;
    }
    g_autoHideSet = false;
    if (!(g_autoHidePrev & ABS_AUTOHIDE)) {
        if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
            AppBarState(tray, ABM_SETSTATE, g_autoHidePrev);
        }
    }
}

DWORD WINAPI ScanThreadProc(LPVOID) {
    do {
        ScanTaskbars();
        {
            std::lock_guard<std::mutex> lock(g_scanLock);
            EnsureAutoHide();
        }
    } while (WaitForSingleObject(g_stopEvent, 1000) == WAIT_TIMEOUT);
    return 0;
}

void DestroyAllDocks() {
    std::vector<HWND> hwnds;
    {
        std::lock_guard<std::mutex> lock(g_ctxLock);
        for (auto& c : g_ctxs) {
            hwnds.push_back(c->hwnd);
        }
    }
    for (HWND hwnd : hwnds) {
        if (!IsWindow(hwnd) || !RunFromWindowThread(hwnd, DestroyDockForWindow, hwnd)) {
            std::lock_guard<std::mutex> lock(g_ctxLock);
            for (auto it = g_ctxs.begin(); it != g_ctxs.end(); ++it) {
                if ((*it)->hwnd == hwnd) {
                    (void)it->release();
                    g_ctxs.erase(it);
                    break;
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Mod entry points

bool LoadTaskbarSymbols() {
    HMODULE module =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"taskbar.dll not loaded");
        return false;
    }
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CSecondaryTaskBand_ITaskListWndSite_vftable,
         nullptr,
         true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &CSecondaryTaskBand_GetTaskbarHost,
         nullptr,
         true},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &TaskbarHost_FrameHeight},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &std__Ref_count_base__Decref},
        // Optional: keeping the dock visible over full-screen apps.
        {{LR"(public: void __cdecl TrayUI::_Hide(void))"},
         &TrayUI__Hide_Original,
         TrayUI__Hide_Hook,
         true},
        {{LR"(private: void __cdecl CSecondaryTray::_AutoHide(bool))"},
         &CSecondaryTray__AutoHide_Original,
         CSecondaryTray__AutoHide_Hook,
         true},
    };
    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        DiagLog(L"Symbols not found");
        return false;
    }
    DetectTaskbarElementOffset();
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Desktop clock: rendering (Liquid Glass numerals, like the Lock Screen)

struct ClockImage {
    int w = 0, h = 0;
    std::vector<uint32_t> px;  // Premultiplied BGRA.
};

// Separable box blur, three passes (close to a Gaussian).
void ClockBlur(std::vector<float>& v, int w, int h, int r) {
    if (r < 1) {
        return;
    }
    std::vector<float> tmp(v.size());
    for (int pass = 0; pass < 3; pass++) {
        for (int y = 0; y < h; y++) {
            const float* src = &v[(size_t)y * w];
            float* dst = &tmp[(size_t)y * w];
            float acc = 0;
            for (int x = -r; x <= r; x++) {
                acc += src[std::clamp(x, 0, w - 1)];
            }
            for (int x = 0; x < w; x++) {
                dst[x] = acc / (2 * r + 1);
                acc += src[std::min(x + r + 1, w - 1)] - src[std::max(x - r, 0)];
            }
        }
        for (int x = 0; x < w; x++) {
            float acc = 0;
            for (int y = -r; y <= r; y++) {
                acc += tmp[(size_t)std::clamp(y, 0, h - 1) * w + x];
            }
            for (int y = 0; y < h; y++) {
                v[(size_t)y * w + x] = acc / (2 * r + 1);
                acc += tmp[(size_t)std::min(y + r + 1, h - 1) * w + x] -
                       tmp[(size_t)std::max(y - r, 0) * w + x];
            }
        }
    }
}

// Coverage (0..1) of a path, filled with the nonzero rule so overlapping
// glyph contours don't leave seams.
std::vector<float> ClockMask(Gdiplus::GraphicsPath& path, int w, int h) {
    std::vector<float> m((size_t)w * h, 0.0f);
    Gdiplus::Bitmap bmp(w, h, PixelFormat32bppARGB);
    {
        Gdiplus::Graphics g(&bmp);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias8x8);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        path.SetFillMode(Gdiplus::FillModeWinding);
        Gdiplus::SolidBrush white(Gdiplus::Color(255, 255, 255, 255));
        g.FillPath(&white, &path);
    }
    Gdiplus::Rect rc(0, 0, w, h);
    Gdiplus::BitmapData bd;
    if (bmp.LockBits(&rc, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB,
                     &bd) == Gdiplus::Ok) {
        for (int y = 0; y < h; y++) {
            auto* row = (const uint8_t*)bd.Scan0 + (size_t)y * bd.Stride;
            for (int x = 0; x < w; x++) {
                m[(size_t)y * w + x] = row[x * 4 + 3] / 255.0f;
            }
        }
        bmp.UnlockBits(&bd);
    }
    return m;
}

std::unique_ptr<Gdiplus::FontFamily> ClockFamily(
    std::initializer_list<PCWSTR> names) {
    for (PCWSTR n : names) {
        auto f = std::make_unique<Gdiplus::FontFamily>(n);
        if (f->IsAvailable()) {
            return f;
        }
    }
    return std::make_unique<Gdiplus::FontFamily>(L"Segoe UI");
}

// scale: pixels per DIP times the size setting. darkGlass: for light
// wallpapers (the glass turns smoky instead of milky).
struct ClockLook {
    float r = 0.2f, g = 0.25f, b = 0.35f;  // Glass tint, 0..1.
    float alpha = 0.5f;                     // Tint strength, like the dock's.
    bool light = false;                     // Light glass (dark date text).
};

bool RenderClockImage(std::wstring const& hours,
                      std::wstring const& minutes,
                      std::wstring const& date,
                      double scale,
                      ClockLook const& look,
                      ClockImage* out) {
    const bool darkGlass = look.light;  // Light glass: softer shadow/rim.
    using namespace Gdiplus;
    const float s = (float)scale;
    const bool classic = g_s.clockClassic;
    auto digitFam =
        classic ? ClockFamily({L"Segoe UI Variable Display", L"Segoe UI"})
                : ClockFamily({L"Bahnschrift Condensed",
                               L"Bahnschrift SemiLight Condensed",
                               L"Bahnschrift Light Condensed", L"Arial Narrow"});
    auto dateFam = classic
        ? ClockFamily({L"Segoe UI Variable Display", L"Segoe UI"})
        : ClockFamily({L"Segoe UI Variable Display Semib",
                       L"Segoe UI Semibold", L"Segoe UI"});
    const StringFormat* fmt = StringFormat::GenericTypographic();

    // Numerals: tall and narrow, stretched like the Lock Screen clock.
    // Laid out symmetrically: every digit gets the same cell, two digits on
    // each side, the colon exactly in the middle (so it lines up with the
    // dock's center and nothing shifts when the minutes change).
    // Classic: plain proportions; Liquid Glass: tall, narrow numerals.
    // Classic: regular weight, a little wider spacing (like the reference
    // desktop: "Monday, 20 July / 23:02").
    const float em = (classic ? 98 : 128) * s;
    const float stretch = classic ? 1.0f : 1.9f;
    float cell = 0, top = 1e9f, bottom = -1e9f;
    for (wchar_t ch = L'0'; ch <= L'9'; ch++) {
        wchar_t str[2] = {ch, 0};
        GraphicsPath p;
        p.AddString(str, 1, digitFam.get(), FontStyleRegular, em, PointF(0, 0),
                    fmt);
        RectF b;
        p.GetBounds(&b);
        cell = std::max(cell, b.Width);
        if (ch == L'0') {
            top = b.Y;
            bottom = b.GetBottom();
        }
    }
    if (cell <= 0 || bottom <= top || hours.size() != 2 || minutes.size() != 2) {
        return false;
    }
    const float digitH = (bottom - top) * stretch;
    const float track = em * (classic ? 0.075f : 0.035f);  // Between digits.
    const float dot = em * (classic ? 0.072f : 0.092f);   // Colon dots.
    const float gap = dot * (classic ? 2.1f : 0.55f);
    const float pad = 30 * s;
    const float sideW = 2 * cell + track;

    // Date above the numerals.
    GraphicsPath pd;
    pd.AddString(date.c_str(), -1, dateFam.get(), FontStyleRegular,
                 (classic ? 25 : 23) * s,
                 PointF(0, 0), fmt);
    RectF bd;
    pd.GetBounds(&bd);
    const float dateGap = (classic ? 18 : 12) * s;

    const float timeW = sideW + gap + dot + gap + sideW;
    int W = (int)std::ceil(std::max(timeW, bd.Width) + 2 * pad);
    W += W % 2;  // Even, so the middle falls on a whole pixel.
    const int H = (int)std::ceil(bd.Height + dateGap + digitH + 2 * pad);
    const float mid = W / 2.0f;
    const float timeY = pad + bd.Height + dateGap;

    GraphicsPath pt;
    const std::wstring digits = hours + minutes;
    for (int i = 0; i < 4; i++) {
        float cellX = i < 2 ? mid - gap - dot / 2 - sideW + i * (cell + track)
                            : mid + dot / 2 + gap + (i - 2) * (cell + track);
        wchar_t str[2] = {digits[i], 0};
        GraphicsPath p;
        p.AddString(str, 1, digitFam.get(), FontStyleRegular, em, PointF(0, 0),
                    fmt);
        RectF b;
        p.GetBounds(&b);
        Matrix m;
        m.Translate(cellX + (cell - b.Width) / 2, timeY);
        m.Scale(1, stretch);
        m.Translate(-b.X, -top);
        p.Transform(&m);
        pt.AddPath(&p, FALSE);
    }
    const float dot1 = classic ? 0.30f : 0.35f, dot2 = classic ? 0.78f : 0.65f;
    pt.AddEllipse(mid - dot / 2, timeY + digitH * dot1 - dot / 2, dot, dot);
    pt.AddEllipse(mid - dot / 2, timeY + digitH * dot2 - dot / 2, dot, dot);
    {
        Matrix m;
        m.Translate(mid - bd.Width / 2 - bd.X, pad - bd.Y);
        pd.Transform(&m);
    }

    std::vector<float> A = ClockMask(pt, W, H);
    std::vector<float> D = ClockMask(pd, W, H);

    // Edge band (the glass' thickness) and the soft drop shadow.
    std::vector<float> E = A;
    ClockBlur(E, W, H, std::max(1, (int)std::lround(2.2 * s)));
    std::vector<float> S = A;
    for (size_t i = 0; i < S.size(); i++) {
        S[i] = std::max(S[i], D[i] * 0.8f);
    }
    ClockBlur(S, W, H, std::max(1, (int)std::lround(5 * s)));
    const int shOff = (int)std::lround(3 * s);

    out->w = W;
    out->h = H;
    out->px.assign((size_t)W * H, 0);
    const float digitTop = timeY, digitBot = timeY + digitH;
    for (int y = 0; y < H; y++) {
        const float yn = std::clamp((y - digitTop) / (digitBot - digitTop), 0.0f, 1.0f);
        for (int x = 0; x < W; x++) {
            const size_t i = (size_t)y * W + x;
            const float a = A[i];
            const float d = D[i];

            // Shadow, moved down a little.
            float sh = 0;
            if (y - shOff >= 0) {
                sh = S[(size_t)(y - shOff) * W + x];
            }
            sh *= darkGlass ? 0.16f : 0.30f;

            // Glass body: the dock's tint, plus the same top sheen.
            float bodyA = a * look.alpha * (1.0f - 0.22f * yn);
            float sheenA = a * 0.26f * (1 - yn) * (1 - yn);
            float bodyR = look.r, bodyG = look.g, bodyB = look.b;
            if (classic) {
                // Plain, solid numerals: white (dark on light glass).
                bodyA = a * 0.96f;
                sheenA = 0;
                bodyR = bodyG = bodyB = darkGlass ? 0.08f : 1.0f;
            }

            // Rim: light falling on the edges from the top left, and a
            // fainter refraction on the far side.
            float rim = 0;
            if (a > 0.003f && !classic) {
                float e = std::clamp((a - E[i]) * 3.2f + (1 - E[i]) * a * 0.35f,
                                     0.0f, 1.0f);
                float gx = E[(size_t)y * W + std::min(x + 1, W - 1)] -
                           E[(size_t)y * W + std::max(x - 1, 0)];
                float gy = E[(size_t)std::min(y + 1, H - 1) * W + x] -
                           E[(size_t)std::max(y - 1, 0) * W + x];
                float len = std::sqrt(gx * gx + gy * gy);
                float facing = len > 1e-4f ? (gx * 0.6f + gy * 0.8f) / len : 0;
                rim = e * (0.50f + 0.75f * std::max(0.0f, facing));
                rim = std::min(1.0f, rim * (darkGlass ? 0.85f : 1.0f));
            }

            // Date: solid, readable.
            float dateA = d * (darkGlass ? 0.78f : classic ? 0.88f : 0.94f);
            float dateC = darkGlass ? 0.10f : 1.0f;

            // Composite back to front: shadow, body, sheen, rim, date.
            float oa = sh, orr = 0, og = 0, ob = 0;  // Premultiplied.
            auto over = [&](float srcA, float r, float g, float b) {
                orr = r * srcA + orr * (1 - srcA);
                og = g * srcA + og * (1 - srcA);
                ob = b * srcA + ob * (1 - srcA);
                oa = srcA + oa * (1 - srcA);
            };
            over(bodyA, bodyR, bodyG, bodyB);
            over(sheenA, 1, 1, 1);
            over(rim, 1, 1, 1);
            over(dateA, dateC, dateC, dateC);

            auto q = [&](float v) {
                return (uint32_t)std::lround(std::clamp(v, 0.0f, oa) * 255);
            };
            uint32_t A8 = (uint32_t)std::lround(std::clamp(oa, 0.0f, 1.0f) * 255);
            out->px[i] = (A8 << 24) | (q(orr) << 16) | (q(og) << 8) | q(ob);
        }
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Desktop clock: the window. It sits on the desktop, just above the desktop
// icons layer, so app windows cover it; it never takes clicks.

const wchar_t kClockClass[] = L"WindhawkMacTahoeDesktopClock";
const wchar_t kWidgetClass[] = L"WindhawkMacTahoeDesktopWidget";
std::thread g_clockThread;
std::atomic<HWND> g_clockWnd{nullptr};

struct ClockWndState {
    std::wstring shown;  // Text + look last drawn.
    bool darkGlass = false;
    bool sampled = false;
    int sampleCountdown = 0;
};

HMONITOR PrimaryMonitor() {
    return MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

// Puts the clock right above the desktop (Progman), under every app window.
void PlaceClockZOrder(HWND hwnd) {
    HWND desktop = FindWindowW(L"Progman", nullptr);
    if (!desktop) {
        return;
    }
    // Skip our own desktop windows (clock and widgets) right above the
    // desktop, so they don't keep swapping places with each other.
    HWND above = GetWindow(desktop, GW_HWNDPREV);
    for (int guard = 0; above && guard < 8; guard++) {
        WCHAR cls[64] = L"";
        GetClassNameW(above, cls, ARRAYSIZE(cls));
        if (wcscmp(cls, kClockClass) != 0 && wcscmp(cls, kWidgetClass) != 0) {
            break;
        }
        if (above == hwnd) {
            return;
        }
        above = GetWindow(above, GW_HWNDPREV);
    }
    // Insert after the window that is above the desktop: we land between.
    SetWindowPos(hwnd, above ? above : HWND_TOP, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                     SWP_NOOWNERZORDER | SWP_NOSENDCHANGING);
}

// True when the desktop itself is what shows at that point (no app window).
bool DesktopVisibleAt(POINT pt) {
    HWND w = WindowFromPoint(pt);
    if (!w) {
        return false;
    }
    HWND root = GetAncestor(w, GA_ROOT);
    WCHAR cls[64] = L"";
    GetClassNameW(root, cls, ARRAYSIZE(cls));
    return wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0;
}

// Brightness of the wallpaper behind the clock. Screen copies leave out
// layered windows, so the clock itself isn't read back.
bool SampleClockBackground(RECT const& rc, double* lum) {
    const int sw = 32, sh = 16;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = sw;
    bi.bmiHeader.biHeight = -sh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (bmp && bits) {
        HGDIOBJ old = SelectObject(mem, bmp);
        SetStretchBltMode(mem, HALFTONE);
        SetBrushOrgEx(mem, 0, 0, nullptr);
        ok = StretchBlt(mem, 0, 0, sw, sh, screen, rc.left, rc.top,
                        rc.right - rc.left, rc.bottom - rc.top, SRCCOPY);
        GdiFlush();
        if (ok) {
            auto* px = static_cast<uint8_t*>(bits);
            double sum = 0;
            for (int i = 0; i < sw * sh; i++) {
                sum += 0.0722 * px[i * 4] + 0.7152 * px[i * 4 + 1] +
                       0.2126 * px[i * 4 + 2];
            }
            *lum = sum / (sw * sh) / 255;
        }
        SelectObject(mem, old);
        DeleteObject(bmp);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    return ok;
}

void ClockTexts(std::wstring* hours, std::wstring* minutes, std::wstring* date) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    WCHAR buf[8] = L"";
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_ITIME, buf, ARRAYSIZE(buf));
    const bool h24 = buf[0] == L'1';
    int h = st.wHour;
    if (!h24) {
        h = h % 12 == 0 ? 12 : h % 12;
    }
    WCHAR hh[8];
    swprintf_s(hh, L"%02d", h);  // Always two digits: symmetric.
    *hours = hh;
    WCHAR m[8];
    swprintf_s(m, L"%02d", st.wMinute);
    *minutes = m;
    WCHAR d[96] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st,
                    g_s.clockClassic ? L"dddd, d MMMM" : L"ddd MMM d", d,
                    ARRAYSIZE(d), nullptr);
    *date = d;
}

void UpdateClockWindow(HWND hwnd, ClockWndState* cs, bool force) {
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(PrimaryMonitor(), &mi)) {
        return;
    }
    UINT dpi = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi = (GetDpiForMonitor_t)GetProcAddress(
        LoadLibraryW(L"shcore.dll"), "GetDpiForMonitor");
    UINT dx = 96, dy = 96;
    if (getDpi && SUCCEEDED(getDpi(PrimaryMonitor(), 0, &dx, &dy))) {
        dpi = dx;
    }
    const double scale = dpi / 96.0 * g_s.clockSize;

    // Follow the wallpaper: smoky glass on light backgrounds. Read every few
    // seconds, and only while the desktop is uncovered there.
    if (--cs->sampleCountdown <= 0) {
        cs->sampleCountdown = 5;
        RECT wr;
        if (IsWindowVisible(hwnd) && GetWindowRect(hwnd, &wr) &&
            wr.right > wr.left) {
            POINT mid{(wr.left + wr.right) / 2, (wr.top + wr.bottom) / 2};
            double lum;
            if (DesktopVisibleAt(mid) && SampleClockBackground(wr, &lum)) {
                bool dark = cs->darkGlass ? lum > 0.55 : lum > 0.66;
                if (!cs->sampled || dark != cs->darkGlass) {
                    DiagLog(L"Clock: background lum=%.2f dark glass=%d", lum, dark);
                }
                cs->darkGlass = dark;
                cs->sampled = true;
            }
        }
    }

    // Same glass as the dock when it has one; otherwise from the wallpaper.
    ClockLook look;
    SharedGlass glass;
    {
        std::lock_guard<std::mutex> lock(g_glassLock);
        glass = g_glass;
    }
    if (glass.valid) {
        look.r = (float)(glass.r / 255);
        look.g = (float)(glass.g / 255);
        look.b = (float)(glass.b / 255);
        look.alpha = (float)(glass.a / 255);
        look.light = glass.light;
    } else {
        look.light = cs->darkGlass;
        look.r = look.g = look.b = look.light ? 0.93f : 0.10f;
        look.alpha = 0.55f;
    }

    std::wstring hours, minutes, date;
    ClockTexts(&hours, &minutes, &date);
    WCHAR key[200];
    swprintf_s(key, L"%s:%s|%s|%u|%d|%d,%d,%d,%d|%ld,%ld,%ld", hours.c_str(),
               minutes.c_str(), date.c_str(), dpi, look.light,
               (int)(look.r * 255) / 6, (int)(look.g * 255) / 6,
               (int)(look.b * 255) / 6, (int)(look.alpha * 255) / 6,
               mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right);
    if (!force && cs->shown == key) {
        PlaceClockZOrder(hwnd);
        return;
    }

    ClockImage img;
    if (!RenderClockImage(hours, minutes, date, scale, look, &img)) {
        return;
    }
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = img.w;
    bi.bmiHeader.biHeight = -img.h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bmp && bits) {
        memcpy(bits, img.px.data(), img.px.size() * 4);
        HGDIOBJ old = SelectObject(mem, bmp);
        const int cx = (mi.rcMonitor.left + mi.rcMonitor.right) / 2;
        POINT pos{cx - img.w / 2,
                  mi.rcMonitor.top + (int)std::lround(g_s.clockTop * dpi / 96.0)};
        SIZE size{img.w, img.h};
        POINT src{0, 0};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(hwnd, screen, &pos, &size, mem, &src, 0, &bf,
                            ULW_ALPHA);
        SelectObject(mem, old);
        cs->shown = key;
    }
    if (bmp) {
        DeleteObject(bmp);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    if (!IsWindowVisible(hwnd)) {
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    }
    PlaceClockZOrder(hwnd);
}

////////////////////////////////////////////////////////////////////////////////
// Desktop widgets: dark glass cards left (calendar) and right (system), level
// with the clock. Same layer as the clock: above the wallpaper, under apps,
// and clicks go through to the desktop.

UINT PrimaryDpi() {
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi = (GetDpiForMonitor_t)GetProcAddress(
        LoadLibraryW(L"shcore.dll"), "GetDpiForMonitor");
    UINT dx = 96, dy = 96;
    if (getDpi && SUCCEEDED(getDpi(PrimaryMonitor(), 0, &dx, &dy)) && dx) {
        return dx;
    }
    return 96;
}

struct SysStats {
    int battery = -1;  // -1: no battery.
    bool charging = false;
    bool saver = false;
    int cpu = 0, mem = 0, disk = 0;
    double memUsedGb = 0, memTotalGb = 0, diskFreeGb = 0;
    ULONGLONG uptimeMin = 0;
};

// Read off the clock thread (COM in its own MTA): audio, brightness, radios.
struct LiveStatus {
    int volume = -1;  // 0..100, -1 unknown.
    bool muted = false;
    int brightness = -1;
    int wifi = -1;  // -1 unknown, 0 off, 1 on.
    bool wifiConnected = false;
    std::wstring ssid;
    int bt = -1;  // -1 no radio, 0 off, 1 on.
    bool darkMode = true;
};

std::mutex g_liveLock;
LiveStatus g_live;
std::thread g_liveThread;
std::mutex g_liveWaitLock;
std::condition_variable g_liveWait;
bool g_liveStop = false;
// Requests from the widgets (clicks), run by the worker. Guarded by
// g_liveWaitLock.
std::deque<int> g_liveCmds;
int g_livePendingVolume = -1, g_livePendingBrightness = -1;
std::atomic<HWND> g_widgetMsgWnd{nullptr};
const UINT kWmWidgetRefresh = WM_APP + 41;   // Status changed: redraw now.
const UINT kWmWidgetFallback = WM_APP + 42;  // wParam: action to open instead.

enum WidgetAction {
    kActNone = 0,
    kActVolume,      // Slider (vertical in the grid, horizontal in the panel).
    kActBrightness,  // Slider.
    kActWifi,
    kActBluetooth,
    kActDarkMode,
    kActSaver,
    kActTaskMgr,
    kActBattery,
    kActCalendar,
    kActStart,
    kActQuick,
    kActWifiSettings,
    kActBtSettings,
    kActPowerMenu,
    kActSearch,
    // Menu bar menus.
    kActMenuApple,
    kActMenuApp,
    kActMenuFile,
    kActMenuEdit,
    kActMenuView,
    kActMenuGo,
    kActMenuWindow,
    kActMenuHelp,
};

const GUID kVideoSubgroup = {0x7516b95f, 0xf776, 0x4464,
                             {0x8c, 0x53, 0x06, 0x16, 0x7f, 0x40, 0xcc, 0x99}};
const GUID kVideoBrightness = {0xaded5e82, 0xb909, 0x4619,
                               {0x99, 0x49, 0xf5, 0xd7, 0x1d, 0xac, 0x0b, 0xcb}};

void LiveStatusWorker() {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }
    winrt::com_ptr<IAudioEndpointVolume> vol;
    HANDLE wlan = nullptr;
    DWORD wlanVer = 0;
    if (WlanOpenHandle(2, nullptr, &wlanVer, &wlan) != ERROR_SUCCESS) {
        wlan = nullptr;
    }
    int round = 0;
    int wifiRadio = -1, btRadio = -1;
    bool radiosNow = false;
    // Last good Wi-Fi reading: kept when a query fails (it can, for a while,
    // right after Explorer starts) instead of showing Wi-Fi as off.
    bool lastWifiConnected = false;
    std::wstring lastSsid;
    for (;;) {
        // Requests first, so the readings below already show their result.
        std::deque<int> cmds;
        int wantVolume = -1, wantBrightness = -1;
        {
            std::lock_guard<std::mutex> lock(g_liveWaitLock);
            cmds.swap(g_liveCmds);
            std::swap(wantVolume, g_livePendingVolume);
            std::swap(wantBrightness, g_livePendingBrightness);
        }
        if (wantVolume >= 0) {
            if (!vol) {
                winrt::com_ptr<IMMDeviceEnumerator> en;
                winrt::com_ptr<IMMDevice> dev;
                if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                               CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                               en.put_void())) &&
                    SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, dev.put()))) {
                    dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                                  vol.put_void());
                }
            }
            if (vol) {
                vol->SetMasterVolumeLevelScalar(std::clamp(wantVolume, 0, 100) / 100.0f,
                                                nullptr);
                vol->SetMute(wantVolume == 0, nullptr);
            }
        }
        if (wantBrightness >= 0) {
            GUID* scheme = nullptr;
            if (PowerGetActiveScheme(nullptr, &scheme) == ERROR_SUCCESS && scheme) {
                DWORD v = (DWORD)std::clamp(wantBrightness, 0, 100);
                PowerWriteACValueIndex(nullptr, scheme, &kVideoSubgroup, &kVideoBrightness, v);
                PowerWriteDCValueIndex(nullptr, scheme, &kVideoSubgroup, &kVideoBrightness, v);
                PowerSetActiveScheme(nullptr, scheme);  // Applies it now.
                LocalFree(scheme);
            }
        }
        for (int cmd : cmds) {
            if (cmd == kActWifi || cmd == kActBluetooth) {
                bool done = false;
                try {
                    using namespace winrt::Windows::Devices::Radios;
                    if (Radio::RequestAccessAsync().get() == RadioAccessStatus::Allowed) {
                        RadioKind kind = cmd == kActWifi ? RadioKind::WiFi : RadioKind::Bluetooth;
                        for (auto const& r : Radio::GetRadiosAsync().get()) {
                            if (r.Kind() != kind) {
                                continue;
                            }
                            RadioState next = r.State() == RadioState::On ? RadioState::Off
                                                                          : RadioState::On;
                            if (r.SetStateAsync(next).get() == RadioAccessStatus::Allowed) {
                                done = true;
                            }
                        }
                    }
                } catch (...) {
                }
                if (!done) {
                    if (HWND h = g_widgetMsgWnd) {
                        PostMessageW(h, kWmWidgetFallback,
                                     cmd == kActWifi ? kActWifiSettings : kActBtSettings, 0);
                    }
                }
                radiosNow = true;
            } else if (cmd == kActDarkMode) {
                const WCHAR kKey[] =
                    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
                DWORD light = 0, size = sizeof(light);
                RegGetValueW(HKEY_CURRENT_USER, kKey, L"AppsUseLightTheme", RRF_RT_REG_DWORD,
                             nullptr, &light, &size);
                DWORD next = light ? 0 : 1;
                RegSetKeyValueW(HKEY_CURRENT_USER, kKey, L"AppsUseLightTheme", REG_DWORD,
                                &next, sizeof(next));
                RegSetKeyValueW(HKEY_CURRENT_USER, kKey, L"SystemUsesLightTheme", REG_DWORD,
                                &next, sizeof(next));
                DWORD_PTR res;
                SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                                    (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 3000, &res);
            }
        }

        LiveStatus st;
        // Volume (default output); re-acquired now and then so a change of
        // device is picked up.
        if (round % 10 == 0) {
            vol = nullptr;
        }
        if (!vol) {
            winrt::com_ptr<IMMDeviceEnumerator> en;
            winrt::com_ptr<IMMDevice> dev;
            if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                           CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                           en.put_void())) &&
                SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, dev.put()))) {
                dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                              vol.put_void());
            }
        }
        float level = 0;
        BOOL mute = FALSE;
        if (vol && SUCCEEDED(vol->GetMasterVolumeLevelScalar(&level)) &&
            SUCCEEDED(vol->GetMute(&mute))) {
            st.volume = (int)std::lround(level * 100);
            st.muted = mute != FALSE;
        } else {
            vol = nullptr;
        }

        // Brightness: the active power plan keeps the panel's level.
        GUID* scheme = nullptr;
        if (PowerGetActiveScheme(nullptr, &scheme) == ERROR_SUCCESS && scheme) {
            SYSTEM_POWER_STATUS ps{};
            GetSystemPowerStatus(&ps);
            DWORD v = 0;
            DWORD r = ps.ACLineStatus == 1
                          ? PowerReadACValueIndex(nullptr, scheme, &kVideoSubgroup,
                                                  &kVideoBrightness, &v)
                          : PowerReadDCValueIndex(nullptr, scheme, &kVideoSubgroup,
                                                  &kVideoBrightness, &v);
            if (r == ERROR_SUCCESS && v <= 100) {
                st.brightness = (int)v;
            }
            LocalFree(scheme);
        }

        // Wi-Fi connection and network name (the name may be withheld when
        // location access is off: then just "connected").
        if (!wlan && round % 4 == 0 &&
            WlanOpenHandle(2, nullptr, &wlanVer, &wlan) != ERROR_SUCCESS) {
            wlan = nullptr;
        }
        bool wlanRead = false;
        if (wlan) {
            PWLAN_INTERFACE_INFO_LIST list = nullptr;
            if (WlanEnumInterfaces(wlan, nullptr, &list) == ERROR_SUCCESS && list) {
                wlanRead = true;
                for (DWORD i = 0; i < list->dwNumberOfItems; i++) {
                    auto& itf = list->InterfaceInfo[i];
                    if (itf.isState != wlan_interface_state_connected) {
                        continue;
                    }
                    st.wifiConnected = true;
                    DWORD size = 0;
                    PWLAN_CONNECTION_ATTRIBUTES ca = nullptr;
                    WLAN_OPCODE_VALUE_TYPE type;
                    if (WlanQueryInterface(wlan, &itf.InterfaceGuid,
                                           wlan_intf_opcode_current_connection,
                                           nullptr, &size, (PVOID*)&ca,
                                           &type) == ERROR_SUCCESS &&
                        ca) {
                        auto& ssid = ca->wlanAssociationAttributes.dot11Ssid;
                        ULONG n = std::min<ULONG>(ssid.uSSIDLength, 32);
                        WCHAR name[40] = L"";
                        int len = MultiByteToWideChar(CP_UTF8, 0, (LPCCH)ssid.ucSSID,
                                                      (int)n, name, 39);
                        if (len > 0) {
                            st.ssid.assign(name, len);
                        }
                        WlanFreeMemory(ca);
                    }
                    break;
                }
                WlanFreeMemory(list);
            }
        }
        if (wlanRead) {
            lastWifiConnected = st.wifiConnected;
            lastSsid = st.ssid;
        } else {
            st.wifiConnected = lastWifiConnected;
            st.ssid = lastSsid;
        }

        // Radio switches (Wi-Fi, Bluetooth): every few rounds, it's slower.
        if (round % 4 == 0 || radiosNow) {
            radiosNow = false;
            try {
                using namespace winrt::Windows::Devices::Radios;
                int w = -1, b = -1;
                for (auto const& r : Radio::GetRadiosAsync().get()) {
                    // Only a clear On or Off counts; Unknown (seen while
                    // the system starts) leaves the state unknown.
                    RadioState rs = r.State();
                    if (rs != RadioState::On && rs != RadioState::Off) {
                        continue;
                    }
                    bool on = rs == RadioState::On;
                    if (r.Kind() == RadioKind::WiFi) {
                        w = std::max(w, on ? 1 : 0);
                    } else if (r.Kind() == RadioKind::Bluetooth) {
                        b = std::max(b, on ? 1 : 0);
                    }
                }
                wifiRadio = w;
                btRadio = b;
            } catch (...) {
            }
        }
        st.wifi = wifiRadio >= 0 ? wifiRadio : (st.wifiConnected ? 1 : -1);
        if (st.wifiConnected) {
            st.wifi = 1;
        }
        st.bt = btRadio;

        DWORD light = 0, size = sizeof(light);
        if (RegGetValueW(HKEY_CURRENT_USER,
                         L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                         L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light,
                         &size) == ERROR_SUCCESS) {
            st.darkMode = light == 0;
        }

        bool changed;
        {
            std::lock_guard<std::mutex> lock(g_liveLock);
            changed = g_live.volume != st.volume || g_live.muted != st.muted ||
                      g_live.brightness != st.brightness || g_live.wifi != st.wifi ||
                      g_live.wifiConnected != st.wifiConnected || g_live.ssid != st.ssid ||
                      g_live.bt != st.bt || g_live.darkMode != st.darkMode;
            g_live = st;
        }
        if (changed || !cmds.empty()) {
            if (HWND h = g_widgetMsgWnd) {
                PostMessageW(h, kWmWidgetRefresh, 0, 0);
            }
        }
        round++;
        std::unique_lock<std::mutex> lock(g_liveWaitLock);
        if (g_liveWait.wait_for(lock, std::chrono::milliseconds(1500), [] {
                return g_liveStop || !g_liveCmds.empty() || g_livePendingVolume >= 0 ||
                       g_livePendingBrightness >= 0;
            })) {
            if (g_liveStop) {
                break;
            }
        }
    }
    vol = nullptr;
    if (wlan) {
        WlanCloseHandle(wlan, nullptr);
    }
    winrt::uninit_apartment();
}

void StartLiveStatus() {
    if (g_liveThread.joinable()) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_liveWaitLock);
        g_liveStop = false;
        g_liveCmds.clear();
        g_livePendingVolume = g_livePendingBrightness = -1;
    }
    g_liveThread = std::thread(LiveStatusWorker);
}

void StopLiveStatus() {
    if (!g_liveThread.joinable()) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_liveWaitLock);
        g_liveStop = true;
    }
    g_liveWait.notify_all();
    g_liveThread.join();
}

// A clickable spot on a widget window, in DIPs from the window's corner.
struct WHot {
    Gdiplus::RectF r;
    int action = kActNone;
    int shape = 0;  // 0 rounded rect, 1 circle, 2 no highlight.
    float radius = 0;
    Gdiplus::RectF track;  // Sliders: the bar.
    bool vertical = false;
};

struct WidgetsState {
    HWND left = nullptr, right = nullptr, top = nullptr;
    // Menu bar as a top app bar: registered, its height and top, and whether
    // a full-screen app is up (then it steps back).
    bool appbar = false;
    int barH = 0, barTop = 0;
    bool fullscreen = false;
    std::vector<WHot> hot[3];  // left, right, top.
    int hover[3] = {-1, -1, -1};
    int pressed = -1, pressedWnd = -1;
    int drag = -1, dragWnd = -1;
    float s = 1;
    std::wstring leftKey, rightKey, topKey;
    ULONGLONG lastIdle = 0, lastTotal = 0;
    int cpu = 0;
    ULONGLONG statsTick = 0;
    SysStats stats;
};

ULONGLONG FtToU64(FILETIME const& f) {
    return ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime;
}

void ReadSysStats(WidgetsState* ws, SysStats* st) {
    FILETIME idle, kernel, user;
    if (GetSystemTimes(&idle, &kernel, &user)) {
        ULONGLONG i = FtToU64(idle), t = FtToU64(kernel) + FtToU64(user);
        if (ws->lastTotal && t > ws->lastTotal) {
            ULONGLONG dt = t - ws->lastTotal, di = i - ws->lastIdle;
            ws->cpu = (int)std::lround(100.0 * (double)(dt - std::min(di, dt)) / dt);
        }
        ws->lastIdle = i;
        ws->lastTotal = t;
    }
    st->cpu = std::clamp(ws->cpu, 0, 100);
    MEMORYSTATUSEX ms{sizeof(ms)};
    if (GlobalMemoryStatusEx(&ms) && ms.ullTotalPhys) {
        st->mem = (int)ms.dwMemoryLoad;
        st->memTotalGb = ms.ullTotalPhys / 1073741824.0;
        st->memUsedGb = (ms.ullTotalPhys - ms.ullAvailPhys) / 1073741824.0;
    }
    ULARGE_INTEGER freeU, total, freeAll;
    if (GetDiskFreeSpaceExW(L"C:\\", &freeU, &total, &freeAll) && total.QuadPart) {
        st->disk = (int)std::lround(100.0 * (1.0 - (double)freeAll.QuadPart / total.QuadPart));
        st->diskFreeGb = freeAll.QuadPart / 1073741824.0;
    }
    SYSTEM_POWER_STATUS ps;
    if (GetSystemPowerStatus(&ps)) {
        st->saver = ps.SystemStatusFlag == 1;
        if (!(ps.BatteryFlag & 128) && ps.BatteryLifePercent <= 100) {
            st->battery = ps.BatteryLifePercent;
            st->charging = ps.ACLineStatus == 1;
        }
    }
    st->uptimeMin = GetTickCount64() / 60000;
}

////////////////////////////////////////////////////////////////////////////////
// Drawing helpers for the widgets.

struct WPaint {
    Gdiplus::Graphics* g;
    float s;
    std::unique_ptr<Gdiplus::FontFamily> text, display, icons;
};

void WRounded(Gdiplus::GraphicsPath& p, Gdiplus::RectF r, float rr) {
    rr = std::min(rr, std::min(r.Width, r.Height) / 2);
    float d = rr * 2;
    if (d <= 0) {
        p.AddRectangle(r);
        return;
    }
    p.AddArc(r.X, r.Y, d, d, 180, 90);
    p.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
    p.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90);
    p.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
    p.CloseFigure();
}

// align: 0 left, 1 center, 2 right. Coordinates in DIPs.
void WText(WPaint& w, PCWSTR t, float x, float y, float wd, float ht, float size,
           int style, Gdiplus::Color c, int align = 0, bool display = false) {
    using namespace Gdiplus;
    Font f(display ? w.display.get() : w.text.get(), size * w.s, style, UnitPixel);
    SolidBrush b(c);
    StringFormat fmt;
    fmt.SetAlignment(align == 1 ? StringAlignmentCenter
                     : align == 2 ? StringAlignmentFar
                                  : StringAlignmentNear);
    fmt.SetLineAlignment(StringAlignmentCenter);
    fmt.SetFormatFlags(StringFormatFlagsNoWrap);
    fmt.SetTrimming(StringTrimmingEllipsisCharacter);
    w.g->DrawString(t, -1, &f, RectF(x * w.s, y * w.s, wd * w.s, ht * w.s), &fmt, &b);
}

void WGlyph(WPaint& w, wchar_t glyph, float cx, float cy, float size, Gdiplus::Color c) {
    using namespace Gdiplus;
    wchar_t str[2] = {glyph, 0};
    Font f(w.icons.get(), size * w.s, FontStyleRegular, UnitPixel);
    SolidBrush b(c);
    StringFormat fmt;
    fmt.SetAlignment(StringAlignmentCenter);
    fmt.SetLineAlignment(StringAlignmentCenter);
    REAL box = size * 2 * w.s;
    w.g->DrawString(str, 1, &f, RectF(cx * w.s - box / 2, cy * w.s - box / 2, box, box),
                    &fmt, &b);
}

void WFill(WPaint& w, float x, float y, float wd, float ht, float r, Gdiplus::Color c) {
    using namespace Gdiplus;
    GraphicsPath p;
    WRounded(p, RectF(x * w.s, y * w.s, wd * w.s, ht * w.s), r * w.s);
    SolidBrush b(c);
    w.g->FillPath(&b, &p);
}

void WCircle(WPaint& w, float cx, float cy, float d, Gdiplus::Color c) {
    using namespace Gdiplus;
    SolidBrush b(c);
    w.g->FillEllipse(&b, (cx - d / 2) * w.s, (cy - d / 2) * w.s, d * w.s, d * w.s);
}

// Horizontal level bar (0..100).
void WBar(WPaint& w, float x, float y, float wd, float ht, int pct, Gdiplus::Color fill) {
    WFill(w, x, y, wd, ht, ht / 2, Gdiplus::Color(46, 255, 255, 255));
    if (pct >= 0) {
        float fw = std::max(ht, wd * std::clamp(pct, 0, 100) / 100.0f);
        WFill(w, x, y, fw, ht, ht / 2, fill);
    }
}

const Gdiplus::Color kWWhite(240, 255, 255, 255);
const Gdiplus::Color kWDim(135, 255, 255, 255);
const Gdiplus::Color kWFaint(80, 255, 255, 255);
const Gdiplus::Color kWRed(255, 255, 69, 58);
const Gdiplus::Color kWBlue(255, 10, 132, 255);
const Gdiplus::Color kWInk(230, 28, 28, 34);

// Canvas with dark glass tiles (soft shadows, translucent fill, top sheen,
// hairline rim). tiles are in DIPs relative to the canvas.
std::unique_ptr<Gdiplus::Bitmap> WGlassCanvas(int w, int h, float s,
                                              std::vector<Gdiplus::RectF> const& tiles,
                                              float radius, BYTE fillA) {
    using namespace Gdiplus;
    std::vector<float> sh;
    {
        GraphicsPath sp;
        for (auto t : tiles) {
            WRounded(sp, RectF(t.X * s, (t.Y + 3) * s, t.Width * s, t.Height * s),
                     radius * s);
        }
        sh = ClockMask(sp, w, h);
        ClockBlur(sh, w, h, std::max(1, (int)std::lround(5 * s)));
    }
    auto bmp = std::make_unique<Bitmap>(w, h, PixelFormat32bppPARGB);
    Rect all(0, 0, w, h);
    BitmapData bd;
    if (bmp->LockBits(&all, ImageLockModeWrite, PixelFormat32bppPARGB, &bd) == Ok) {
        for (int y = 0; y < h; y++) {
            auto* row = (uint32_t*)((uint8_t*)bd.Scan0 + (size_t)y * bd.Stride);
            for (int x = 0; x < w; x++) {
                float v = std::clamp(sh[(size_t)y * w + x], 0.0f, 1.0f);
                row[x] = (uint32_t)std::lround(v * 0.30f * 255) << 24;
            }
        }
        bmp->UnlockBits(&bd);
    }
    Graphics g(bmp.get());
    g.SetSmoothingMode(SmoothingModeAntiAlias8x8);
    g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
    for (auto t : tiles) {
        RectF r(t.X * s, t.Y * s, t.Width * s, t.Height * s);
        GraphicsPath body;
        WRounded(body, r, radius * s);
        g.SetCompositingMode(CompositingModeSourceCopy);
        SolidBrush fill(Color(fillA, 30, 31, 46));
        g.FillPath(&fill, &body);
        g.SetCompositingMode(CompositingModeSourceOver);
        LinearGradientBrush sheen(PointF(0, r.Y - 1), PointF(0, r.Y + r.Height + 1),
                                  Color(22, 255, 255, 255), Color(0, 255, 255, 255));
        g.FillPath(&sheen, &body);
        Pen rim(Color(34, 255, 255, 255), std::max(1.0f, 0.75f * s));
        g.DrawPath(&rim, &body);
    }
    return bmp;
}

bool WidgetToImage(Gdiplus::Bitmap* bmp, ClockImage* out) {
    using namespace Gdiplus;
    out->w = (int)bmp->GetWidth();
    out->h = (int)bmp->GetHeight();
    out->px.assign((size_t)out->w * out->h, 0);
    Rect all(0, 0, out->w, out->h);
    BitmapData bd;
    if (bmp->LockBits(&all, ImageLockModeRead, PixelFormat32bppPARGB, &bd) != Ok) {
        return false;
    }
    for (int y = 0; y < out->h; y++) {
        memcpy(&out->px[(size_t)y * out->w], (uint8_t*)bd.Scan0 + (size_t)y * bd.Stride,
               (size_t)out->w * 4);
    }
    bmp->UnlockBits(&bd);
    return true;
}

WPaint WBegin(Gdiplus::Graphics* g, float s) {
    WPaint w{g, s};
    w.text = ClockFamily({L"Segoe UI Variable Text", L"Segoe UI"});
    w.display = ClockFamily({L"Segoe UI Variable Display", L"Segoe UI"});
    w.icons = ClockFamily({L"Segoe Fluent Icons", L"Segoe MDL2 Assets"});
    g->SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias8x8);
    g->SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
    g->SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    return w;
}

// Hover highlight on top of a clickable spot.
void WHighlight(WPaint& w, std::vector<WHot> const& hot, int hover) {
    if (hover < 0 || hover >= (int)hot.size()) {
        return;
    }
    WHot const& h = hot[hover];
    Gdiplus::Color c(34, 255, 255, 255);
    if (h.shape == 1) {
        WCircle(w, h.r.X + h.r.Width / 2, h.r.Y + h.r.Height / 2, h.r.Width, c);
    } else if (h.shape == 0) {
        WFill(w, h.r.X, h.r.Y, h.r.Width, h.r.Height, h.radius, c);
    }
}

wchar_t BatteryGlyph(int pct, bool charging) {
    int lvl = std::clamp((pct + 5) / 10, 0, 10);
    return (wchar_t)((charging ? 0xEBAB : 0xEBA0) + lvl);
}

// Widget sizes (DIPs), measured from the reference desktop.
const float kTileW = 112, kTileH = 92, kTileGap = 8, kTileR = 20;
const float kShadowPad = 12;
const float kCcW = 174, kCcH = 208;

// Left: 2 x 3 grid of small widgets.
bool RenderLeftGrid(SysStats const& st, LiveStatus const& lv, SYSTEMTIME const& now,
                    float s, std::vector<WHot>* hot, int hover, ClockImage* out) {
    hot->clear();
    using namespace Gdiplus;
    const float P = kShadowPad;
    const float gw = 2 * kTileW + kTileGap, gh = 3 * kTileH + 2 * kTileGap;
    const int W = (int)std::ceil((gw + 2 * P) * s), H = (int)std::ceil((gh + 2 * P) * s);
    std::vector<RectF> tiles;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 2; c++) {
            tiles.emplace_back(P + c * (kTileW + kTileGap), P + r * (kTileH + kTileGap),
                               kTileW, kTileH);
        }
    }
    auto bmp = WGlassCanvas(W, H, s, tiles, kTileR, 128);
    Graphics g(bmp.get());
    WPaint w = WBegin(&g, s);
    WCHAR buf[96];

    // 1. Controls: volume capsule, Wi-Fi and Bluetooth buttons.
    {
        float x = tiles[0].X, y = tiles[0].Y;
        float cx = x + 14, cy = y + 11, cw = 30, ch = 70;
        WFill(w, cx, cy, cw, ch, cw / 2, Color(52, 255, 255, 255));
        int v = lv.volume < 0 ? 0 : (lv.muted ? 0 : lv.volume);
        float fh = std::max(cw, ch * v / 100.0f);
        WFill(w, cx, cy + ch - fh, cw, fh, cw / 2, kWWhite);
        WGlyph(w, lv.muted || lv.volume == 0 ? 0xE74F : 0xE767, cx + cw / 2,
               cy + ch - cw / 2, 12, kWInk);
        WHot vh;
        vh.r = RectF(cx - 4, cy - 4, cw + 8, ch + 8);
        vh.action = kActVolume;
        vh.shape = 2;
        vh.track = RectF(cx, cy, cw, ch);
        vh.vertical = true;
        hot->push_back(vh);
        auto button = [&](float bx, float by, wchar_t glyph, bool on, int act) {
            WHot b;
            b.r = RectF(bx - 16, by - 16, 32, 32);
            b.action = act;
            b.shape = 1;
            hot->push_back(b);
            WCircle(w, bx, by, 32, on ? kWWhite : Color(52, 255, 255, 255));
            WGlyph(w, glyph, bx, by, 13, on ? kWInk : kWWhite);
        };
        button(x + 82, y + 27, 0xE701, lv.wifi == 1, kActWifi);
        button(x + 82, y + 65, 0xE702, lv.bt == 1, kActBluetooth);
    }
    auto tileHot = [&](int i, int act) {
        WHot h;
        h.r = tiles[i];
        h.action = act;
        h.radius = kTileR;
        hot->push_back(h);
    };
    // 2. Battery: icon, big number, state.
    {
        tileHot(1, kActBattery);
        float x = tiles[1].X, y = tiles[1].Y;
        if (st.battery >= 0) {
            WGlyph(w, BatteryGlyph(st.battery, st.charging), x + 24, y + 22, 17, kWWhite);
            swprintf_s(buf, L"%d", st.battery);
            WText(w, buf, x + 12, y + 36, 70, 34, 30, FontStyleRegular, kWWhite, 0, true);
            // "%" right after the number.
            Font f(w.display.get(), 30 * s, FontStyleRegular, UnitPixel);
            RectF bb;
            g.MeasureString(buf, -1, &f, PointF(0, 0), StringFormat::GenericTypographic(), &bb);
            WText(w, L"%", x + 14 + bb.Width / s, y + 44, 24, 20, 14, FontStyleRegular, kWDim, 0, true);
            WText(w, st.charging ? Tr(L"Charging", L"Mengisi daya") : st.saver ? Tr(L"Battery saver", L"Hemat daya") : Tr(L"Battery", L"Baterai"),
                  x + 12, y + 70, kTileW - 24, 14, 10, FontStyleRegular, kWDim);
        } else {
            WGlyph(w, 0xE945, x + 24, y + 22, 17, kWWhite);
            WText(w, L"AC", x + 12, y + 36, 80, 34, 30, FontStyleRegular, kWWhite, 0, true);
            WText(w, Tr(L"Power adapter", L"Daya listrik"), x + 12, y + 70, kTileW - 24, 14, 10, FontStyleRegular, kWDim);
        }
    }
    // 3. Up time.
    {
        tileHot(2, kActTaskMgr);
        float x = tiles[2].X, y = tiles[2].Y;
        WText(w, Tr(L"UP TIME", L"MENYALA"), x + 12, y + 10, kTileW - 24, 14, 9.5f, FontStyleBold, kWDim);
        ULONGLONG m = st.uptimeMin;
        if (m >= 24 * 60) {
            swprintf_s(buf, g_s.langId ? L"%llu h %llu j" : L"%llu d %llu h", m / (24 * 60), (m / 60) % 24);
        } else {
            swprintf_s(buf, g_s.langId ? L"%llu j %llu m" : L"%llu h %llu m", m / 60, m % 60);
        }
        WText(w, buf, x + 12, y + 26, kTileW - 24, 24, 19, FontStyleRegular, kWWhite, 0, true);
        SYSTEMTIME boot = now;
        {
            FILETIME ft;
            SystemTimeToFileTime(&now, &ft);
            ULARGE_INTEGER u;
            u.LowPart = ft.dwLowDateTime;
            u.HighPart = ft.dwHighDateTime;
            u.QuadPart -= (ULONGLONG)m * 60 * 10000000ULL;
            ft.dwLowDateTime = u.LowPart;
            ft.dwHighDateTime = u.HighPart;
            FileTimeToSystemTime(&ft, &boot);
        }
        swprintf_s(buf, g_s.langId ? L"sejak %02u:%02u" : L"since %02u:%02u", boot.wHour, boot.wMinute);
        WText(w, buf, x + 12, y + 68, kTileW - 24, 14, 10, FontStyleRegular, kWDim);
    }
    // 4. Month.
    {
        tileHot(3, kActCalendar);
        float x = tiles[3].X, y = tiles[3].Y;
        WCHAR month[48] = L"";
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &now, L"MMMM", month, ARRAYSIZE(month), nullptr);
        std::wstring mo = month;
        for (auto& c : mo) {
            c = towupper(c);
        }
        WText(w, mo.c_str(), x + 10, y + 6, kTileW - 20, 13, 8.5f, FontStyleBold, kWRed);
        WCHAR fd[4] = L"6";
        GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IFIRSTDAYOFWEEK, fd, ARRAYSIZE(fd));
        const int firstMon0 = std::clamp(fd[0] - L'0', 0, 6);
        const float gx = x + 7, gwid = kTileW - 14, cw = gwid / 7;
        float gy = y + 20;
        for (int i = 0; i < 7; i++) {
            int d0 = (firstMon0 + i) % 7;
            WCHAR nm[16] = L"";
            GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SSHORTESTDAYNAME1 + d0, nm, ARRAYSIZE(nm));
            std::wstring n = nm;
            if (n.size() > 1) {
                n.resize(1);
            }
            WText(w, n.c_str(), gx + i * cw, gy, cw, 10, 7, FontStyleBold, kWFaint, 1);
        }
        gy += 11;
        SYSTEMTIME first = now;
        first.wDay = 1;
        FILETIME ft;
        SystemTimeToFileTime(&first, &ft);
        FileTimeToSystemTime(&ft, &first);
        const int lead = ((first.wDayOfWeek + 6) % 7 - firstMon0 + 7) % 7;
        static const int kDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int days = kDays[std::clamp((int)now.wMonth, 1, 12) - 1];
        if (now.wMonth == 2 &&
            ((now.wYear % 4 == 0 && now.wYear % 100 != 0) || now.wYear % 400 == 0)) {
            days = 29;
        }
        const int rows = (lead + days + 6) / 7;
        const float rh = (y + kTileH - 5 - gy) / rows;
        for (int d = 1; d <= days; d++) {
            int idx = lead + d - 1;
            float cx = gx + (idx % 7) * cw, cy = gy + (idx / 7) * rh;
            swprintf_s(buf, L"%d", d);
            if (d == now.wDay) {
                WCircle(w, cx + cw / 2, cy + rh / 2, std::min(cw, rh) + 1, kWRed);
                WText(w, buf, cx - 2, cy, cw + 4, rh, 7, FontStyleBold, kWWhite, 1);
            } else {
                WText(w, buf, cx - 2, cy, cw + 4, rh, 7, FontStyleBold, kWWhite, 1);
            }
        }
    }
    // 5. Resources: icon column with values.
    {
        tileHot(4, kActTaskMgr);
        float x = tiles[4].X, y = tiles[4].Y;
        struct ResRow {
            wchar_t glyph;
            PCWSTR name;
            int pct;
        } rs[] = {{0xE950, L"CPU", st.cpu}, {0xE9D9, Tr(L"Memory", L"Memori"), st.mem}, {0xEDA2, L"Disk", st.disk}};
        for (int i = 0; i < 3; i++) {
            float ry = y + 9 + i * 26;
            WCircle(w, x + 23, ry + 11, 22, Color(46, 255, 255, 255));
            WGlyph(w, rs[i].glyph, x + 23, ry + 11, 10.5f, kWWhite);
            WText(w, rs[i].name, x + 40, ry + 1, 50, 11, 8.5f, FontStyleRegular, kWDim);
            swprintf_s(buf, L"%d%%", rs[i].pct);
            WText(w, buf, x + 40, ry + 10, 60, 13, 11, FontStyleBold, kWWhite);
        }
    }
    // 6. Status list.
    {
        float x = tiles[5].X, y = tiles[5].Y;
        std::wstring wifi = lv.wifi == 0 ? Tr(L"Off", L"Mati")
                            : lv.wifiConnected ? (lv.ssid.empty() ? Tr(L"Connected", L"Terhubung") : lv.ssid)
                                               : Tr(L"Not connected", L"Tidak terhubung");
        struct StatusRow {
            wchar_t glyph;
            PCWSTR name;
            std::wstring value;
            bool on;
            int act;
        } ls[] = {
            {0xE701, L"Wi-Fi", wifi, lv.wifi == 1, kActWifi},
            {0xE702, L"Bluetooth", lv.bt == 1 ? Tr(L"On", L"Aktif") : lv.bt == 0 ? Tr(L"Off", L"Mati") : L"-",
             lv.bt == 1, kActBluetooth},
            {0xE708, Tr(L"Dark", L"Gelap"), lv.darkMode ? Tr(L"On", L"Aktif") : Tr(L"Off", L"Mati"), lv.darkMode, kActDarkMode},
            {0xE8BE, Tr(L"Saver", L"Hemat"), st.saver ? Tr(L"On", L"Aktif") : Tr(L"Off", L"Mati"), st.saver, kActSaver},
        };
        for (int i = 0; i < 4; i++) {
            float ry = y + 9 + i * 19;
            WHot h;
            h.r = RectF(x + 5, ry - 1, kTileW - 10, 18);
            h.action = ls[i].act;
            h.radius = 7;
            hot->push_back(h);
            WGlyph(w, ls[i].glyph, x + 17, ry + 8, 9.5f, ls[i].on ? kWWhite : kWFaint);
            WText(w, ls[i].name, x + 28, ry, 44, 16, 8.5f, FontStyleRegular, kWDim);
            WText(w, ls[i].value.c_str(), x + 62, ry, kTileW - 62 - 10, 16, 8.5f,
                  FontStyleBold, ls[i].on ? kWWhite : kWDim, 2);
        }
    }
    WHighlight(w, *hot, hover);
    return WidgetToImage(bmp.get(), out);
}

// Right: Control Center panel.
bool RenderControlCenter(SysStats const& st, LiveStatus const& lv, float s,
                         std::vector<WHot>* hot, int hover, ClockImage* out) {
    hot->clear();
    using namespace Gdiplus;
    const float P = kShadowPad;
    const int W = (int)std::ceil((kCcW + 2 * P) * s), H = (int)std::ceil((kCcH + 2 * P) * s);
    auto bmp = WGlassCanvas(W, H, s, {RectF(P, P, kCcW, kCcH)}, 18, 132);
    Graphics g(bmp.get());
    WPaint w = WBegin(&g, s);
    const float x = P, y = P;
    const Color module(30, 255, 255, 255);
    const Color offBtn(52, 255, 255, 255);
    WCHAR buf[64];

    // Connectivity module.
    WFill(w, x + 8, y + 8, 92, 72, 14, module);
    std::wstring wifi = lv.wifi == 0 ? Tr(L"Off", L"Mati")
                        : lv.wifiConnected ? (lv.ssid.empty() ? Tr(L"Connected", L"Terhubung") : lv.ssid)
                                           : Tr(L"Not connected", L"Tidak terhubung");
    auto row = [&](float ry, wchar_t glyph, PCWSTR name, PCWSTR sub, bool on, int act) {
        WHot h;
        h.r = RectF(x + 11, ry - 15, 86, 30);
        h.action = act;
        h.radius = 10;
        hot->push_back(h);
        WCircle(w, x + 26, ry, 24, on ? kWBlue : offBtn);
        WGlyph(w, glyph, x + 26, ry, 11, kWWhite);
        WText(w, name, x + 43, ry - 12, 54, 12, 9, FontStyleBold, kWWhite);
        WText(w, sub, x + 43, ry, 54, 12, 8, FontStyleRegular, kWDim);
    };
    row(y + 27, 0xE701, L"Wi-Fi", wifi.c_str(), lv.wifi == 1, kActWifi);
    row(y + 61, 0xE702, L"Bluetooth", lv.bt == 1 ? Tr(L"On", L"Aktif") : lv.bt == 0 ? Tr(L"Off", L"Mati") : L"-",
        lv.bt == 1, kActBluetooth);

    // Two small modules on the right.
    auto small = [&](float my, wchar_t glyph, PCWSTR name, bool on, int act) {
        WFill(w, x + 106, my, 60, 33, 12, module);
        WHot h;
        h.r = RectF(x + 106, my, 60, 33);
        h.action = act;
        h.radius = 12;
        hot->push_back(h);
        WCircle(w, x + 122, my + 16.5f, 20, on ? kWWhite : offBtn);
        WGlyph(w, glyph, x + 122, my + 16.5f, 9.5f, on ? kWInk : kWWhite);
        WText(w, name, x + 135, my + 9, 30, 15, 8, FontStyleBold, kWWhite);
    };
    small(y + 8, 0xE708, Tr(L"Dark", L"Gelap"), lv.darkMode, kActDarkMode);
    small(y + 47, 0xE8BE, Tr(L"Saver", L"Hemat"), st.saver, kActSaver);

    // Row of four readouts.
    struct Readout {
        wchar_t glyph;
        int pct;
    } is[] = {{0xE950, st.cpu},
              {0xE9D9, st.mem},
              {0xEDA2, st.disk},
              {st.battery >= 0 ? BatteryGlyph(st.battery, st.charging) : (wchar_t)0xE945,
               st.battery}};
    const float cw = (kCcW - 16) / 4;
    for (int i = 0; i < 4; i++) {
        float cx = x + 8 + cw * i + cw / 2;
        WHot h;
        h.r = RectF(cx - 12, y + 88, 24, 24);
        h.action = i == 3 ? kActBattery : kActTaskMgr;
        h.shape = 1;
        hot->push_back(h);
        WCircle(w, cx, y + 100, 24, offBtn);
        WGlyph(w, is[i].glyph, cx, y + 100, 11, kWWhite);
        if (is[i].pct >= 0) {
            swprintf_s(buf, L"%d%%", is[i].pct);
        } else {
            swprintf_s(buf, L"AC");
        }
        WText(w, buf, cx - cw / 2, y + 113, cw, 12, 8, FontStyleRegular, kWDim, 1);
    }

    // Sliders.
    auto slider = [&](float my, PCWSTR name, wchar_t glyph, int pct, int act) {
        WFill(w, x + 8, my, kCcW - 16, 32, 12, module);
        WText(w, name, x + 16, my + 2, 100, 13, 8.5f, FontStyleBold, kWWhite);
        float bx = x + 16, bw = kCcW - 32, by = my + 17, bh = 10;
        WHot h;
        h.r = RectF(x + 8, my, kCcW - 16, 32);
        h.action = act;
        h.shape = 2;
        h.track = RectF(bx, by, bw, bh);
        hot->push_back(h);
        WFill(w, bx, by, bw, bh, bh / 2, Color(46, 255, 255, 255));
        if (pct >= 0) {
            WFill(w, bx, by, std::max(bh, bw * std::clamp(pct, 0, 100) / 100.0f), bh, bh / 2,
                  kWWhite);
        }
        WGlyph(w, glyph, bx + 6, by + bh / 2, 6.5f, kWInk);
    };
    slider(y + 132, Tr(L"Display", L"Layar"), 0xE706, lv.brightness, kActBrightness);
    slider(y + 170, Tr(L"Sound", L"Suara"), lv.muted ? 0xE74F : 0xE767, lv.muted ? 0 : lv.volume,
           kActVolume);
    WHighlight(w, *hot, hover);
    return WidgetToImage(bmp.get(), out);
}

// Top: thin menu bar text over the wallpaper (no bar fill), like the
// reference: Windows mark and "Desktop" left, status and date right.
// Menu bar: the app in use, shown in bold like the macOS menu bar (clock
// thread only).
std::wstring g_menuApp = L"Finder";
bool g_menuOnDesktop = true;
HWND g_menuTarget = nullptr;
std::unordered_map<std::wstring, std::wstring> g_appNameCache;

std::wstring TrimName(std::wstring v) {
    while (!v.empty() && iswspace(v.back())) {
        v.pop_back();
    }
    size_t b = 0;
    while (b < v.size() && iswspace(v[b])) {
        b++;
    }
    v.erase(0, b);
    if (v.size() > 32) {
        v.resize(31);
        v += L"\x2026";
    }
    return v;
}

std::wstring FileDescriptionOf(std::wstring const& path) {
    DWORD handle = 0;
    DWORD n = GetFileVersionInfoSizeW(path.c_str(), &handle);
    if (!n) {
        return L"";
    }
    std::vector<BYTE> buf(n);
    if (!GetFileVersionInfoW(path.c_str(), 0, n, buf.data())) {
        return L"";
    }
    struct LangCp {
        WORD lang, cp;
    }* tr = nullptr;
    UINT trLen = 0;
    if (!VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation", (void**)&tr, &trLen) ||
        !tr || trLen < sizeof(LangCp)) {
        return L"";
    }
    WCHAR key[80];
    swprintf_s(key, L"\\StringFileInfo\\%04x%04x\\FileDescription", tr[0].lang, tr[0].cp);
    PWSTR v = nullptr;
    UINT len = 0;
    if (VerQueryValueW(buf.data(), key, (void**)&v, &len) && v && len > 1) {
        return v;
    }
    return L"";
}

// Windows that don't change the app in use: our own, the taskbar, menus,
// flyouts and switchers. *desktop is set for the desktop itself.
bool IsShellSurface(HWND w, bool* desktop) {
    *desktop = false;
    WCHAR cls[96] = L"";
    GetClassNameW(w, cls, ARRAYSIZE(cls));
    if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0) {
        *desktop = true;
        return true;
    }
    static PCWSTR const kIgnored[] = {
        kClockClass, kWidgetClass, kLabelClass, L"#32768", L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd", L"Windows.UI.Core.CoreWindow",
        L"XamlExplorerHostIslandWindow", L"TopLevelWindowForOverflowXamlIsland",
        L"NotifyIconOverflowWindow", L"ForegroundStaging", L"MultitaskingViewFrame",
        L"TaskSwitcherWnd", L"XamlExplorerHostIslandWindow_WASDK",
    };
    for (PCWSTR c : kIgnored) {
        if (wcscmp(cls, c) == 0) {
            return true;
        }
    }
    return false;
}

std::wstring AppNameFor(HWND w) {
    WCHAR cls[64] = L"";
    GetClassNameW(w, cls, ARRAYSIZE(cls));
    if (wcscmp(cls, L"CabinetWClass") == 0) {
        return L"File Explorer";
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    std::wstring path;
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR buf[MAX_PATH * 2];
        DWORD len = ARRAYSIZE(buf);
        if (QueryFullProcessImageNameW(p, 0, buf, &len)) {
            path.assign(buf, len);
        }
        CloseHandle(p);
    }
    size_t slash = path.find_last_of(L"\\/");
    std::wstring exe = slash == std::wstring::npos ? path : path.substr(slash + 1);
    std::wstring lower = exe;
    for (auto& c : lower) {
        c = towlower(c);
    }
    // Store apps run in a frame host: their window title is the app's name.
    if (lower == L"applicationframehost.exe" || path.empty()) {
        WCHAR title[128] = L"";
        GetWindowTextW(w, title, ARRAYSIZE(title));
        std::wstring t = TrimName(title);
        return t.empty() ? L"App" : t;
    }
    if (lower == L"explorer.exe") {
        return L"File Explorer";
    }
    auto it = g_appNameCache.find(lower);
    if (it != g_appNameCache.end()) {
        return it->second;
    }
    std::wstring name = TrimName(FileDescriptionOf(path));
    if (name.empty()) {
        name = exe.substr(0, exe.find_last_of(L'.'));
        if (!name.empty()) {
            name[0] = towupper(name[0]);
        }
        name = TrimName(name);
    }
    if (g_appNameCache.size() > 200) {
        g_appNameCache.clear();
    }
    g_appNameCache[lower] = name;
    return name;
}

// Follows the foreground window; true when the shown app changed.
bool UpdateActiveApp(HWND fg) {
    if (!fg) {
        return false;
    }
    bool desktop = false;
    if (IsShellSurface(fg, &desktop) && !desktop) {
        return false;
    }
    std::wstring name = L"Finder";
    HWND target = nullptr;
    if (!desktop) {
        target = GetAncestor(fg, GA_ROOTOWNER);
        if (!target) {
            target = fg;
        }
        name = AppNameFor(target);
    }
    bool changed = name != g_menuApp || desktop != g_menuOnDesktop;
    g_menuApp = name;
    g_menuOnDesktop = desktop;
    g_menuTarget = target;
    return changed;
}

// The app's last window closed or was minimized: back to the desktop.
void CheckActiveAppGone() {
    // Foreground events can be missed (e.g. right after a restart): poll too.
    UpdateActiveApp(GetForegroundWindow());
    if (!g_menuOnDesktop && (!IsWindow(g_menuTarget) || IsIconic(g_menuTarget) ||
                             !IsWindowVisible(g_menuTarget))) {
        g_menuApp = L"Finder";
        g_menuOnDesktop = true;
        g_menuTarget = nullptr;
    }
}

// The macOS Control Center icon: two small switches.
void DrawControlCenterIcon(WPaint& w, float cx, float cy, Gdiplus::Color c) {
    using namespace Gdiplus;
    const float s = w.s;
    Pen pen(c, 1.1f * s);
    SolidBrush brush(c);
    const float pw = 13, ph = 5.2f;
    for (int i = 0; i < 2; i++) {
        float y = cy + (i == 0 ? -3.4f : 3.4f) - ph / 2;
        GraphicsPath p;
        WRounded(p, RectF((cx - pw / 2) * s, y * s, pw * s, ph * s), ph / 2 * s);
        w.g->DrawPath(&pen, &p);
        float kx = i == 0 ? cx - pw / 2 + ph / 2 : cx + pw / 2 - ph / 2;
        float d = ph - 1.4f;
        w.g->FillEllipse(&brush, (kx - d / 2) * s, (y + ph / 2 - d / 2) * s, d * s, d * s);
    }
}

bool RenderTopBar(SysStats const& st, LiveStatus const& lv, SYSTEMTIME const& now,
                  int monW, float s, std::vector<WHot>* hot, int hover, ClockImage* out) {
    hot->clear();
    using namespace Gdiplus;
    const float hDip = 26;
    const int W = monW, H = (int)std::ceil(hDip * s);
    auto bmp = std::make_unique<Bitmap>(W, H, PixelFormat32bppPARGB);
    Graphics g(bmp.get());
    g.Clear(Color(0, 0, 0, 0));
    WPaint w = WBegin(&g, s);
    const float wDip = monW / s;
    const float cy = hDip / 2;
    // With an app in use the bar gets a dark glass backing, so the strip above
    // the app's window never looks like a gap. On the desktop it stays clear.
    if (g_s.menuOnTop && !g_menuOnDesktop) {
        SolidBrush back(Color(222, 26, 26, 30));
        g.FillRectangle(&back, 0, 0, W, H);
        SolidBrush line(Color(40, 255, 255, 255));
        g.FillRectangle(&line, 0.0f, (float)H - std::max(1.0f, s * 0.6f), (float)W,
                        std::max(1.0f, s * 0.6f));
    }
    // Clickable spots get an invisible fill (alpha 1) so the window takes
    // clicks there; everywhere else clicks reach the desktop.
    auto addHot = [&](float hx, float hw, int act) {
        WHot h;
        h.r = RectF(hx, 2, hw, hDip - 4);
        h.action = act;
        h.radius = 7;
        hot->push_back(h);
        WFill(w, hx, 2, hw, hDip - 4, 7, Color(1, 0, 0, 0));
    };
    // Apple mark at the far left (opens the power menu, like the Apple menu).
    {
        const float ax = 14, aw = 12.5f, ah = aw * 1.1f, ay = cy - ah / 2 - 0.6f;
        auto P = [&](float u, float v) {
            return PointF((ax + u * aw) * s, (ay + v * aw) * s);
        };
        GraphicsPath body;
        body.AddBezier(P(0.5f, 0.30f), P(0.62f, 0.22f), P(0.86f, 0.20f), P(0.95f, 0.38f));
        body.AddBezier(P(0.95f, 0.38f), P(0.78f, 0.47f), P(0.76f, 0.73f), P(0.99f, 0.83f));
        body.AddBezier(P(0.99f, 0.83f), P(0.93f, 0.99f), P(0.83f, 1.11f), P(0.72f, 1.11f));
        body.AddBezier(P(0.72f, 1.11f), P(0.62f, 1.11f), P(0.58f, 1.05f), P(0.5f, 1.05f));
        body.AddBezier(P(0.5f, 1.05f), P(0.42f, 1.05f), P(0.38f, 1.11f), P(0.28f, 1.11f));
        body.AddBezier(P(0.28f, 1.11f), P(0.13f, 1.11f), P(0.0f, 0.87f), P(0.0f, 0.62f));
        body.AddBezier(P(0.0f, 0.62f), P(0.0f, 0.33f), P(0.18f, 0.21f), P(0.32f, 0.22f));
        body.AddBezier(P(0.32f, 0.22f), P(0.40f, 0.23f), P(0.45f, 0.27f), P(0.5f, 0.30f));
        body.CloseFigure();
        GraphicsPath leaf;
        leaf.AddBezier(P(0.50f, 0.20f), P(0.50f, 0.09f), P(0.58f, 0.01f), P(0.71f, -0.01f));
        leaf.AddBezier(P(0.71f, -0.01f), P(0.72f, 0.11f), P(0.63f, 0.20f), P(0.50f, 0.20f));
        leaf.CloseFigure();
        SolidBrush white(kWWhite);
        if (g_s.appleLogo) {
            g.FillPath(&white, &body);
            g.FillPath(&white, &leaf);
        } else {
            // Windows mark: four squares.
            const float q = aw * 0.47f, gap = aw * 0.06f, wy = cy - aw / 2;
            for (int i = 0; i < 4; i++) {
                g.FillRectangle(&white, (ax + (i % 2) * (q + gap)) * s,
                                (wy + (i / 2) * (q + gap)) * s, q * s, q * s);
            }
        }
        WHot h;
        h.r = RectF(ax - 7, 2, aw + 14, hDip - 4);
        h.action = g_s.menuMenus ? kActMenuApple : kActPowerMenu;
        h.radius = 7;
        hot->push_back(h);
        WFill(w, ax - 7, 2, aw + 14, hDip - 4, 7, Color(1, 0, 0, 0));
    }
    // The app in use (or the chosen title) in bold, then the menus.
    float mx = 40;
    {
        std::wstring title = g_s.menuText.empty() ? g_menuApp : g_s.menuText;
        Font f(w.text.get(), 10.5f * s, FontStyleBold, UnitPixel);
        RectF bb;
        g.MeasureString(title.c_str(), -1, &f, PointF(0, 0), &bb);
        const float tw = std::min(bb.Width / s, 300.0f);
        addHot(mx - 7, tw + 14, g_s.menuMenus ? kActMenuApp : kActStart);
        WText(w, title.c_str(), mx, 0, tw + 4, hDip, 10.5f, FontStyleBold, kWWhite);
        mx += tw + 17;
    }
    if (g_s.menuMenus) {
        struct {
            PCWSTR name;
            int act;
            bool desktopOnly;
        } const menus[] = {
            {L"File", kActMenuFile, false},     {L"Edit", kActMenuEdit, false},
            {L"View", kActMenuView, false},     {L"Go", kActMenuGo, true},
            {L"Window", kActMenuWindow, false}, {L"Help", kActMenuHelp, false},
        };
        Font f(w.text.get(), 10.5f * s, FontStyleRegular, UnitPixel);
        for (auto const& m : menus) {
            if (m.desktopOnly && !g_menuOnDesktop) {
                continue;
            }
            RectF bb;
            g.MeasureString(m.name, -1, &f, PointF(0, 0), &bb);
            const float tw = bb.Width / s;
            addHot(mx - 7, tw + 14, m.act);
            WText(w, m.name, mx, 0, tw + 4, hDip, 10.5f, FontStyleRegular, kWWhite);
            mx += tw + 17;
        }
    }

    // Right side, from the right edge inwards: date and time, then Control
    // Center, Search, Wi-Fi and battery, like the macOS menu bar.
    WCHAR date[64] = L"", time[32] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &now, L"ddd MMM d", date, ARRAYSIZE(date),
                    nullptr);
    if (!GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &now, nullptr, time,
                         ARRAYSIZE(time))) {
        swprintf_s(time, L"%02u:%02u", now.wHour, now.wMinute);
    }
    std::wstring dt = std::wstring(date) + L"  " + time;
    float rx = wDip - 14;
    {
        Font f(w.text.get(), 10.5f * s, FontStyleRegular, UnitPixel);
        RectF bb;
        g.MeasureString(dt.c_str(), -1, &f, PointF(0, 0), &bb);
        float tw = bb.Width / s;
        addHot(rx - tw - 8, tw + 14, kActCalendar);
        WText(w, dt.c_str(), rx - tw - 4, 0, tw + 8, hDip, 10.5f, FontStyleRegular, kWWhite, 2);
        rx -= tw + 22;
    }
    auto icon = [&](int act) {
        addHot(rx - 11, 22, act);
        float cx = rx;
        rx -= 27;
        return cx;
    };
    DrawControlCenterIcon(w, icon(kActQuick), cy, kWWhite);
    WGlyph(w, 0xE721, icon(kActSearch), cy, 11.5f, kWWhite);
    WGlyph(w, 0xE701, icon(kActQuick), cy, 11.5f, lv.wifi == 1 ? kWWhite : kWFaint);
    if (st.battery >= 0) {
        WGlyph(w, BatteryGlyph(st.battery, st.charging), icon(kActBattery), cy, 13, kWWhite);
    }
    WHighlight(w, *hot, hover);
    return WidgetToImage(bmp.get(), out);
}

void ShowWidgetImage(HWND hwnd, ClockImage const& img, POINT pos) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = img.w;
    bi.bmiHeader.biHeight = -img.h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bmp && bits) {
        memcpy(bits, img.px.data(), img.px.size() * 4);
        HGDIOBJ old = SelectObject(mem, bmp);
        SIZE size{img.w, img.h};
        POINT src{0, 0};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(hwnd, screen, &pos, &size, mem, &src, 0, &bf, ULW_ALPHA);
        SelectObject(mem, old);
    }
    if (bmp) {
        DeleteObject(bmp);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    if (!IsWindowVisible(hwnd)) {
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    }
}

const UINT kWmAppBar = WM_APP + 43;  // App bar notifications (menu bar).

// The menu bar as a top app bar: maximized windows start below it, like on
// macOS. Registered once; the position is set again when its height changes.
void MenuBarAppBar(WidgetsState* ws, RECT const& mon, int h) {
    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = ws->top;
    if (!ws->appbar) {
        abd.uCallbackMessage = kWmAppBar;
        if (!SHAppBarMessage(ABM_NEW, &abd)) {
            ws->barTop = mon.top;
            return;
        }
        ws->appbar = true;
        ws->barH = 0;
    }
    if (ws->barH == h) {
        return;
    }
    abd.uEdge = ABE_TOP;
    abd.rc = {mon.left, mon.top, mon.right, mon.top + h};
    SHAppBarMessage(ABM_QUERYPOS, &abd);
    abd.rc.bottom = abd.rc.top + h;
    SHAppBarMessage(ABM_SETPOS, &abd);
    ws->barH = h;
    ws->barTop = abd.rc.top;
}

void MenuBarRemoveAppBar(WidgetsState* ws) {
    if (!ws->appbar) {
        return;
    }
    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = ws->top;
    SHAppBarMessage(ABM_REMOVE, &abd);
    ws->appbar = false;
}

void UpdateWidgets(WidgetsState* ws, bool force) {
    if (!ws->left || !ws->right || !ws->top) {
        return;
    }
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(PrimaryMonitor(), &mi)) {
        return;
    }
    const UINT dpi = PrimaryDpi();
    const float s = dpi / 96.0f;
    const RECT& mon = mi.rcMonitor;
    ws->s = s;

    // System numbers every 2 s (by time: redraws on hover or drag come
    // much faster and would make the CPU figure jumpy).
    const ULONGLONG nowTick = GetTickCount64();
    if (force || nowTick - ws->statsTick >= 2000) {
        ReadSysStats(ws, &ws->stats);
        ws->statsTick = nowTick;
    }
    SysStats const& st = ws->stats;
    LiveStatus lv;
    {
        std::lock_guard<std::mutex> lock(g_liveLock);
        lv = g_live;
    }
    SYSTEMTIME now;
    GetLocalTime(&now);

    WCHAR common[200];
    swprintf_s(common, L"%u|%ld,%ld,%ld,%ld|b%d%d%d|c%d m%d d%d|v%d%d br%d|w%d%d%s|bt%d|dk%d|",
               dpi, mon.left, mon.top, mon.right, mon.bottom, st.battery, st.charging,
               st.saver, st.cpu, st.mem, st.disk, lv.volume, lv.muted, lv.brightness,
               lv.wifi, lv.wifiConnected, lv.ssid.c_str(), lv.bt, lv.darkMode);

    // Left grid: bottom-left, its bottom close to the dock's.
    {
        WCHAR k[300];
        swprintf_s(k, L"%s%u-%u-%u|%llu|h%d", common, now.wYear, now.wMonth, now.wDay,
                   st.uptimeMin, ws->hover[0]);
        if (force || ws->leftKey != k) {
            ClockImage img;
            if (RenderLeftGrid(st, lv, now, s, &ws->hot[0], ws->hover[0], &img)) {
                const int pad = (int)std::lround(kShadowPad * s);
                POINT pos{mon.left + (int)std::lround(56 * s) - pad,
                          mon.bottom - (int)std::lround(56 * s) + pad - img.h};
                ShowWidgetImage(ws->left, img, pos);
                ws->leftKey = k;
            }
        }
    }
    // Control Center: top-right, under the top bar.
    {
        WCHAR k[300];
        swprintf_s(k, L"%s|h%d", common, ws->hover[1]);
        if (force || ws->rightKey != k) {
            ClockImage img;
            if (RenderControlCenter(st, lv, s, &ws->hot[1], ws->hover[1], &img)) {
                const int pad = (int)std::lround(kShadowPad * s);
                POINT pos{mon.right - (int)std::lround(12 * s) + pad - img.w,
                          mon.top + (int)std::lround(32 * s) - pad};
                ShowWidgetImage(ws->right, img, pos);
                ws->rightKey = k;
            }
        }
    }
    // Top bar.
    {
        CheckActiveAppGone();
        WCHAR k[400];
        swprintf_s(k, L"%s%u-%u-%u %u:%u|h%d|%s|%d", common, now.wYear, now.wMonth, now.wDay,
                   now.wHour, now.wMinute, ws->hover[2], g_menuApp.c_str(), g_menuOnDesktop);
        if (force || ws->topKey != k) {
            ClockImage img;
            if (RenderTopBar(st, lv, now, mon.right - mon.left, s, &ws->hot[2], ws->hover[2],
                             &img)) {
                POINT pos{mon.left, mon.top};
                if (g_s.menuOnTop) {
                    MenuBarAppBar(ws, mon, img.h);
                    pos.y = ws->barTop;
                } else if (ws->appbar) {
                    // Turned off in the settings: give the space back.
                    MenuBarRemoveAppBar(ws);
                }
                ShowWidgetImage(ws->top, img, pos);
                ws->topKey = k;
            }
        }
    }
    PlaceClockZOrder(ws->left);
    PlaceClockZOrder(ws->right);
    if (ws->appbar && !ws->fullscreen) {
        if (!(GetWindowLongPtrW(ws->top, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
            SetWindowPos(ws->top, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    } else {
        PlaceClockZOrder(ws->top);
    }
}


WidgetsState* g_widgets = nullptr;  // Owned by the clock thread.

void PressKeys(std::initializer_list<WORD> keys) {
    std::vector<INPUT> in;
    // Arrows and the like need the extended flag (else they're numpad keys).
    auto ext = [](WORD k) -> DWORD {
        switch (k) {
            case VK_LEFT: case VK_RIGHT: case VK_UP: case VK_DOWN:
            case VK_HOME: case VK_END: case VK_PRIOR: case VK_NEXT:
            case VK_INSERT: case VK_DELETE: case VK_LWIN: case VK_RWIN:
                return KEYEVENTF_EXTENDEDKEY;
        }
        return 0;
    };
    for (WORD k : keys) {
        INPUT i{};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = k;
        i.ki.dwFlags = ext(k);
        in.push_back(i);
    }
    for (auto it = keys.end(); it != keys.begin();) {
        --it;
        INPUT i{};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = *it;
        i.ki.dwFlags = KEYEVENTF_KEYUP | ext(*it);
        in.push_back(i);
    }
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

void OpenTarget(PCWSTR target) {
    ShellExecuteW(nullptr, L"open", target, nullptr, nullptr, SW_SHOWNORMAL);
}

void QueueLiveCommand(int cmd) {
    {
        std::lock_guard<std::mutex> lock(g_liveWaitLock);
        g_liveCmds.push_back(cmd);
    }
    g_liveWait.notify_all();
}

// Runs a click on the widgets (clock thread).
void RunWidgetAction(int act) {
    DiagLog(L"Widgets: action %d", act);
    switch (act) {
        case kActWifi:
        case kActBluetooth:
        case kActDarkMode:
            QueueLiveCommand(act);
            break;
        case kActSaver:
        case kActBattery:
            OpenTarget(L"ms-settings:batterysaver");
            break;
        case kActTaskMgr:
            OpenTarget(L"taskmgr.exe");
            break;
        case kActCalendar:
            PressKeys({VK_LWIN, 'N'});
            break;
        case kActQuick:
            PressKeys({VK_LWIN, 'A'});
            break;
        case kActStart:
            PressKeys({VK_LWIN});
            break;
        case kActPowerMenu:
            PressKeys({VK_LWIN, 'X'});
            break;
        case kActSearch:
            PressKeys({VK_LWIN, 'S'});
            break;
        case kActWifiSettings:
            OpenTarget(L"ms-settings:network-wifi");
            break;
        case kActBtSettings:
            OpenTarget(L"ms-settings:bluetooth");
            break;
    }
}

// Menu bar menus. Commands go to the app in use with the standard Windows
// shortcuts, or open Windows features.
enum MenuCmd : UINT {
    kCmdNone = 0,
    kCmdAbout,
    kCmdSettings,
    kCmdStore,
    kCmdForceQuit,
    kCmdSleep,
    kCmdRestart,
    kCmdShutDown,
    kCmdLock,
    kCmdLogOut,
    kCmdExplorer,
    kCmdHideApp,
    kCmdQuitApp,
    kCmdNewWindow,
    kCmdNewTab,
    kCmdOpen,
    kCmdSave,
    kCmdPrint,
    kCmdClose,
    kCmdRecycleBin,
    kCmdUndo,
    kCmdRedo,
    kCmdCut,
    kCmdCopy,
    kCmdPaste,
    kCmdSelectAll,
    kCmdFind,
    kCmdEmoji,
    kCmdZoomIn,
    kCmdZoomOut,
    kCmdActualSize,
    kCmdReload,
    kCmdFullScreen,
    kCmdGoDesktop,
    kCmdGoDocuments,
    kCmdGoDownloads,
    kCmdGoHome,
    kCmdGoThisPC,
    kCmdMinimize,
    kCmdZoom,
    kCmdTileLeft,
    kCmdTileRight,
    kCmdShowAll,
    kCmdShowDesktop,
    kCmdAppHelp,
    kCmdSearch,
    kCmdWindowsHelp,
};

// Sleep needs the shutdown privilege switched on in this process.
void EnableShutdownPrivilege() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token)) {
        return;
    }
    TOKEN_PRIVILEGES tp{};
    tp.PrivilegeCount = 1;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    if (LookupPrivilegeValueW(nullptr, SE_SHUTDOWN_NAME, &tp.Privileges[0].Luid)) {
        AdjustTokenPrivileges(token, FALSE, &tp, 0, nullptr, nullptr);
    }
    CloseHandle(token);
}

bool ConfirmPower(PCWSTR text) {
    return MessageBoxW(nullptr, text, L"macOS Tahoe Desktop",
                       MB_OKCANCEL | MB_ICONQUESTION | MB_TOPMOST | MB_SETFOREGROUND) == IDOK;
}

void RunMenuCommand(UINT cmd, HWND target) {
    switch (cmd) {
        case kCmdAbout:
            OpenTarget(L"ms-settings:about");
            break;
        case kCmdSettings:
            OpenTarget(L"ms-settings:");
            break;
        case kCmdStore:
            OpenTarget(L"ms-windows-store:");
            break;
        case kCmdForceQuit:
            OpenTarget(L"taskmgr.exe");
            break;
        case kCmdSleep:
            EnableShutdownPrivilege();
            SetSuspendState(FALSE, FALSE, FALSE);
            break;
        case kCmdRestart:
            if (ConfirmPower(L"Restart the computer now?")) {
                ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/r /t 0", nullptr, SW_HIDE);
            }
            break;
        case kCmdShutDown:
            if (ConfirmPower(L"Shut down the computer now?")) {
                ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/s /t 0", nullptr, SW_HIDE);
            }
            break;
        case kCmdLock:
            LockWorkStation();
            break;
        case kCmdLogOut:
            if (ConfirmPower(L"Sign out now? Unsaved work in open apps may be lost.")) {
                ExitWindowsEx(EWX_LOGOFF, SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_FLAG_PLANNED);
            }
            break;
        case kCmdExplorer:
            OpenTarget(L"explorer.exe");
            break;
        case kCmdRecycleBin:
            OpenTarget(L"shell:RecycleBinFolder");
            break;
        case kCmdHideApp:
        case kCmdMinimize:
            if (target) {
                ShowWindowAsync(target, SW_MINIMIZE);
            }
            break;
        case kCmdQuitApp:
            if (target) {
                PostMessageW(target, WM_CLOSE, 0, 0);
            }
            break;
        case kCmdZoom:
            if (target) {
                ShowWindowAsync(target, IsZoomed(target) ? SW_RESTORE : SW_MAXIMIZE);
            }
            break;
        case kCmdNewWindow:
            PressKeys({VK_CONTROL, 'N'});
            break;
        case kCmdNewTab:
            PressKeys({VK_CONTROL, 'T'});
            break;
        case kCmdOpen:
            PressKeys({VK_CONTROL, 'O'});
            break;
        case kCmdSave:
            PressKeys({VK_CONTROL, 'S'});
            break;
        case kCmdPrint:
            PressKeys({VK_CONTROL, 'P'});
            break;
        case kCmdClose:
            PressKeys({VK_CONTROL, 'W'});
            break;
        case kCmdUndo:
            PressKeys({VK_CONTROL, 'Z'});
            break;
        case kCmdRedo:
            PressKeys({VK_CONTROL, 'Y'});
            break;
        case kCmdCut:
            PressKeys({VK_CONTROL, 'X'});
            break;
        case kCmdCopy:
            PressKeys({VK_CONTROL, 'C'});
            break;
        case kCmdPaste:
            PressKeys({VK_CONTROL, 'V'});
            break;
        case kCmdSelectAll:
            PressKeys({VK_CONTROL, 'A'});
            break;
        case kCmdFind:
            PressKeys({VK_CONTROL, 'F'});
            break;
        case kCmdEmoji:
            PressKeys({VK_LWIN, VK_OEM_PERIOD});
            break;
        case kCmdZoomIn:
            PressKeys({VK_CONTROL, VK_OEM_PLUS});
            break;
        case kCmdZoomOut:
            PressKeys({VK_CONTROL, VK_OEM_MINUS});
            break;
        case kCmdActualSize:
            PressKeys({VK_CONTROL, '0'});
            break;
        case kCmdReload:
            PressKeys({VK_F5});
            break;
        case kCmdFullScreen:
            PressKeys({VK_F11});
            break;
        case kCmdGoDesktop:
            OpenTarget(L"shell:Desktop");
            break;
        case kCmdGoDocuments:
            OpenTarget(L"shell:Personal");
            break;
        case kCmdGoDownloads:
            OpenTarget(L"shell:Downloads");
            break;
        case kCmdGoHome:
            OpenTarget(L"shell:Profile");
            break;
        case kCmdGoThisPC:
            OpenTarget(L"shell:MyComputerFolder");
            break;
        case kCmdTileLeft:
            PressKeys({VK_LWIN, VK_LEFT});
            break;
        case kCmdTileRight:
            PressKeys({VK_LWIN, VK_RIGHT});
            break;
        case kCmdShowAll:
            PressKeys({VK_LWIN, VK_TAB});
            break;
        case kCmdShowDesktop:
            PressKeys({VK_LWIN, 'D'});
            break;
        case kCmdAppHelp:
            PressKeys({VK_F1});
            break;
        case kCmdSearch:
            PressKeys({VK_LWIN, 'S'});
            break;
        case kCmdWindowsHelp:
            OpenTarget(L"https://support.microsoft.com/windows");
            break;
    }
}

// Opens a menu bar menu under its title (r: the title's spot, in DIPs).
void ShowMenuBarMenu(WidgetsState* ws, HWND bar, int act, Gdiplus::RectF r) {
    const bool desk = g_menuOnDesktop || !IsWindow(g_menuTarget);
    HWND target = desk ? nullptr : g_menuTarget;
    const std::wstring app = g_menuApp;
    HMENU m = CreatePopupMenu();
    if (!m) {
        return;
    }
    auto add = [&](UINT id, std::wstring const& text, bool enabled = true) {
        AppendMenuW(m, MF_STRING | (enabled ? 0 : MF_GRAYED), id, text.c_str());
    };
    auto sep = [&] { AppendMenuW(m, MF_SEPARATOR, 0, nullptr); };
    switch (act) {
        case kActMenuApple:
            add(kCmdAbout, L"About This PC");
            sep();
            add(kCmdSettings, L"System Settings...");
            add(kCmdStore, L"App Store...");
            sep();
            add(kCmdForceQuit, L"Force Quit...\tCtrl+Shift+Esc");
            sep();
            add(kCmdSleep, L"Sleep");
            add(kCmdRestart, L"Restart...");
            add(kCmdShutDown, L"Shut Down...");
            sep();
            add(kCmdLock, L"Lock Screen\tWin+L");
            add(kCmdLogOut, L"Log Out...");
            break;
        case kActMenuApp:
            if (desk) {
                add(kCmdExplorer, L"New File Explorer Window");
                add(kCmdSettings, L"Settings...");
            } else {
                add(kCmdHideApp, L"Hide " + app);
                sep();
                add(kCmdQuitApp, L"Quit " + app + L"\tAlt+F4");
            }
            break;
        case kActMenuFile:
            if (desk) {
                add(kCmdExplorer, L"New File Explorer Window");
                add(kCmdRecycleBin, L"Open Recycle Bin");
            } else {
                add(kCmdNewWindow, L"New Window\tCtrl+N");
                add(kCmdNewTab, L"New Tab\tCtrl+T");
                add(kCmdOpen, L"Open...\tCtrl+O");
                sep();
                add(kCmdSave, L"Save\tCtrl+S");
                add(kCmdPrint, L"Print...\tCtrl+P");
                sep();
                add(kCmdClose, L"Close\tCtrl+W");
            }
            break;
        case kActMenuEdit:
            add(kCmdUndo, L"Undo\tCtrl+Z");
            add(kCmdRedo, L"Redo\tCtrl+Y");
            sep();
            add(kCmdCut, L"Cut\tCtrl+X");
            add(kCmdCopy, L"Copy\tCtrl+C");
            add(kCmdPaste, L"Paste\tCtrl+V");
            add(kCmdSelectAll, L"Select All\tCtrl+A");
            sep();
            add(kCmdFind, L"Find...\tCtrl+F", !desk);
            sep();
            add(kCmdEmoji, L"Emoji & Symbols\tWin+.");
            break;
        case kActMenuView:
            add(kCmdZoomIn, L"Zoom In\tCtrl++", !desk);
            add(kCmdZoomOut, L"Zoom Out\tCtrl+-", !desk);
            add(kCmdActualSize, L"Actual Size\tCtrl+0", !desk);
            sep();
            add(kCmdReload, L"Reload\tF5");
            add(kCmdFullScreen, L"Enter Full Screen\tF11", !desk);
            break;
        case kActMenuGo:
            add(kCmdGoDesktop, L"Desktop");
            add(kCmdGoDocuments, L"Documents");
            add(kCmdGoDownloads, L"Downloads");
            add(kCmdGoHome, L"Home");
            add(kCmdGoThisPC, L"This PC");
            sep();
            add(kCmdRecycleBin, L"Recycle Bin");
            break;
        case kActMenuWindow:
            add(kCmdMinimize, L"Minimize", !desk);
            add(kCmdZoom, L"Zoom", !desk);
            sep();
            add(kCmdTileLeft, L"Move Window to Left Side of Screen\tWin+Left", !desk);
            add(kCmdTileRight, L"Move Window to Right Side of Screen\tWin+Right", !desk);
            sep();
            add(kCmdShowAll, L"Show All Windows\tWin+Tab");
            add(kCmdShowDesktop, L"Show Desktop\tWin+D");
            break;
        case kActMenuHelp:
            if (!desk) {
                add(kCmdAppHelp, app + L" Help\tF1");
            }
            add(kCmdSearch, L"Search...\tWin+S");
            add(kCmdWindowsHelp, L"Windows Help");
            break;
    }
    POINT pt{(LONG)std::lround((r.X + 1) * ws->s), (LONG)std::lround((r.Y + r.Height + 3) * ws->s)};
    ClientToScreen(bar, &pt);
    // The owner must be in front for the menu to close on an outside click.
    SetForegroundWindow(bar);
    UINT cmd = (UINT)TrackPopupMenuEx(
        m, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN | TPM_NONOTIFY | TPM_LEFTBUTTON,
        pt.x, pt.y, bar, nullptr);
    PostMessageW(bar, WM_NULL, 0, 0);
    DestroyMenu(m);
    // The pointer left during the menu: drop the stale highlight.
    ws->hover[2] = -1;
    UpdateWidgets(ws, false);
    // Back to the app in use: the command goes to it.
    HWND back = target ? target : FindWindowW(L"Progman", nullptr);
    if (back) {
        SetForegroundWindow(back);
        Sleep(40);
    }
    if (cmd != kCmdNone) {
        DiagLog(L"Menu bar: command %u", cmd);
        RunMenuCommand(cmd, target);
    }
}

int WidgetIndex(WidgetsState* ws, HWND hwnd) {
    return hwnd == ws->left ? 0 : hwnd == ws->right ? 1 : hwnd == ws->top ? 2 : -1;
}

int WidgetHitTest(WidgetsState* ws, int wi, LPARAM lp) {
    float x = GET_X_LPARAM(lp) / ws->s, y = GET_Y_LPARAM(lp) / ws->s;
    auto const& hot = ws->hot[wi];
    for (int i = (int)hot.size() - 1; i >= 0; i--) {
        auto const& r = hot[i].r;
        if (x >= r.X && x < r.X + r.Width && y >= r.Y && y < r.Y + r.Height) {
            return i;
        }
    }
    return -1;
}

// Slider value from the pointer, applied at once on screen and sent to the
// worker (which keeps only the latest value while dragging).
void WidgetSlide(WidgetsState* ws, int wi, int idx, LPARAM lp) {
    if (idx < 0 || idx >= (int)ws->hot[wi].size()) {
        return;
    }
    WHot const& h = ws->hot[wi][idx];
    float x = GET_X_LPARAM(lp) / ws->s, y = GET_Y_LPARAM(lp) / ws->s;
    float f = h.vertical ? (h.track.Y + h.track.Height - y) / h.track.Height
                         : (x - h.track.X) / h.track.Width;
    int v = (int)std::lround(std::clamp(f, 0.0f, 1.0f) * 100);
    {
        std::lock_guard<std::mutex> lock(g_liveLock);
        if (h.action == kActVolume) {
            g_live.volume = v;
            g_live.muted = v == 0;
        } else {
            g_live.brightness = v;
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_liveWaitLock);
        (h.action == kActVolume ? g_livePendingVolume : g_livePendingBrightness) = v;
    }
    g_liveWait.notify_all();
    UpdateWidgets(ws, false);
}

LRESULT CALLBACK WidgetWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    WidgetsState* ws = g_widgets;
    int wi = ws ? WidgetIndex(ws, hwnd) : -1;
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_DPICHANGED:
            return 0;
        case WM_SETCURSOR:
            if (ws && wi >= 0 && LOWORD(lp) == HTCLIENT) {
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(hwnd, &pt);
                if (ws->drag >= 0 || WidgetHitTest(ws, wi, MAKELPARAM(pt.x, pt.y)) >= 0) {
                    SetCursor(LoadCursorW(nullptr, IDC_HAND));
                    return TRUE;
                }
            }
            break;
        case WM_MOUSEMOVE:
            if (ws && wi >= 0) {
                if (ws->drag >= 0 && ws->dragWnd == wi) {
                    WidgetSlide(ws, wi, ws->drag, lp);
                    return 0;
                }
                int h = WidgetHitTest(ws, wi, lp);
                if (h != ws->hover[wi]) {
                    ws->hover[wi] = h;
                    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                    TrackMouseEvent(&tme);
                    UpdateWidgets(ws, false);
                }
            }
            return 0;
        case WM_MOUSELEAVE:
            if (ws && wi >= 0 && ws->hover[wi] != -1) {
                ws->hover[wi] = -1;
                UpdateWidgets(ws, false);
            }
            return 0;
        case WM_LBUTTONDOWN:
            if (ws && wi >= 0) {
                int h = WidgetHitTest(ws, wi, lp);
                if (h >= 0) {
                    int act = ws->hot[wi][h].action;
                    if (act == kActVolume || act == kActBrightness) {
                        ws->drag = h;
                        ws->dragWnd = wi;
                        SetCapture(hwnd);
                        WidgetSlide(ws, wi, h, lp);
                    } else {
                        ws->pressed = h;
                        ws->pressedWnd = wi;
                    }
                }
            }
            return 0;
        case WM_LBUTTONUP:
            if (ws && wi >= 0) {
                if (ws->drag >= 0) {
                    if (ws->dragWnd == wi) {
                        WidgetSlide(ws, wi, ws->drag, lp);
                    }
                    ws->drag = -1;
                    ReleaseCapture();
                } else if (ws->pressed >= 0 && ws->pressedWnd == wi) {
                    int h = WidgetHitTest(ws, wi, lp);
                    int act = h == ws->pressed ? ws->hot[wi][h].action : kActNone;
                    ws->pressed = -1;
                    if (act >= kActMenuApple && act <= kActMenuHelp) {
                        ShowMenuBarMenu(ws, hwnd, act, ws->hot[wi][h].r);
                    } else if (act != kActNone) {
                        RunWidgetAction(act);
                    }
                }
            }
            return 0;
        case WM_CAPTURECHANGED:
            if (ws) {
                ws->drag = -1;
            }
            return 0;
        case kWmWidgetRefresh:
            if (ws) {
                UpdateWidgets(ws, false);
            }
            return 0;
        case kWmWidgetFallback:
            RunWidgetAction((int)wp);
            return 0;
        case kWmAppBar:
            if (ws && hwnd == ws->top && ws->appbar) {
                if (wp == ABN_FULLSCREENAPP) {
                    // A full-screen app (video, game): step back behind it.
                    ws->fullscreen = lp != 0;
                    if (ws->fullscreen) {
                        SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
                                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                        PlaceClockZOrder(hwnd);
                    } else {
                        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                    }
                } else if (wp == ABN_POSCHANGED) {
                    ws->barH = 0;
                    UpdateWidgets(ws, true);
                }
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// Like macOS, no window goes under the menu bar: a normal window whose
// title bar ends up beneath it is moved down to just below it.
void KeepBelowMenuBar(WidgetsState* ws, HWND w) {
    if (!ws->appbar || ws->fullscreen || !ws->barH || !w || !IsWindowVisible(w) ||
        IsIconic(w) || IsZoomed(w) || GetAncestor(w, GA_ROOT) != w) {
        return;
    }
    LONG_PTR st = GetWindowLongPtrW(w, GWL_STYLE);
    LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
    if ((st & WS_CAPTION) != WS_CAPTION || (st & WS_CHILD) || (ex & WS_EX_TOOLWINDOW) ||
        (ex & WS_EX_TOPMOST)) {
        return;
    }
    bool desktop = false;
    if (IsShellSurface(w, &desktop)) {
        return;
    }
    RECT bar{}, r{};
    if (!GetWindowRect(ws->top, &bar) || !GetWindowRect(w, &r)) {
        return;
    }
    const LONG barBottom = ws->barTop + ws->barH;
    // Only windows whose top sits under the bar on the same screen.
    if (r.top >= barBottom || r.bottom <= barBottom + 40 || r.right <= bar.left ||
        r.left >= bar.right || r.top < ws->barTop - 200) {
        return;
    }
    SetWindowPos(w, nullptr, r.left, barBottom, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
}

void CALLBACK MenuBarForegroundProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject,
                                    LONG, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || !g_widgets) {
        return;
    }
    KeepBelowMenuBar(g_widgets, hwnd);
    if (event == EVENT_SYSTEM_FOREGROUND && UpdateActiveApp(hwnd)) {
        UpdateWidgets(g_widgets, false);
    }
}

LRESULT CALLBACK ClockWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    auto* cs = (ClockWndState*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    switch (msg) {
        case WM_NCCREATE: {
            auto* cc = (CREATESTRUCTW*)lp;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)cc->lpCreateParams);
            break;
        }
        case WM_TIMER:
            if (cs) {
                if (g_s.desktopClock) {
                    try {
                        UpdateClockWindow(hwnd, cs, false);
                    } catch (...) {
                    }
                }
                if (g_widgets) {
                    try {
                        UpdateWidgets(g_widgets, false);
                    } catch (...) {
                    }
                }
            }
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
        case WM_SETTINGCHANGE:
        case WM_TIMECHANGE:
            if (cs) {
                cs->sampleCountdown = 0;
                if (g_s.desktopClock) {
                    UpdateClockWindow(hwnd, cs, true);
                }
                if (g_widgets) {
                    UpdateWidgets(g_widgets, true);
                }
            }
            if (msg == WM_DPICHANGED) {
                return 0;
            }
            break;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            g_clockWnd = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void ClockThreadProc() {
    ClockWndState cs;
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = ClockWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = kClockClass;
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kClockClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, g_hInst, &cs);
    if (!hwnd) {
        DiagLog(L"Clock: window failed %u", GetLastError());
        UnregisterClassW(kClockClass, g_hInst);
        return;
    }
    WidgetsState ws;
    if (g_s.desktopWidgets) {
        WNDCLASSEXW wwc{sizeof(wwc)};
        wwc.lpfnWndProc = WidgetWndProc;
        wwc.hInstance = g_hInst;
        wwc.lpszClassName = kWidgetClass;
        RegisterClassExW(&wwc);
        // Not WS_EX_TRANSPARENT: the widgets take clicks. Fully clear pixels
        // still let clicks through to the desktop.
        const DWORD ex = WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
        ws.left = CreateWindowExW(ex, kWidgetClass, L"", WS_POPUP, 0, 0, 1, 1,
                                  nullptr, nullptr, g_hInst, nullptr);
        ws.right = CreateWindowExW(ex, kWidgetClass, L"", WS_POPUP, 0, 0, 1, 1,
                                   nullptr, nullptr, g_hInst, nullptr);
        ws.top = CreateWindowExW(ex, kWidgetClass, L"", WS_POPUP, 0, 0, 1, 1,
                                 nullptr, nullptr, g_hInst, nullptr);
        if (ws.left && ws.right && ws.top) {
            g_widgets = &ws;
            g_widgetMsgWnd = ws.left;
            StartLiveStatus();
        } else {
            DiagLog(L"Widgets: window failed %u", GetLastError());
        }
    }
    g_clockWnd = hwnd;
    if (g_s.desktopClock) {
        UpdateClockWindow(hwnd, &cs, true);
    }
    HWINEVENTHOOK fgHook = nullptr, moveHook = nullptr;
    if (g_widgets) {
        UpdateActiveApp(GetForegroundWindow());
        fgHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                 MenuBarForegroundProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        moveHook = SetWinEventHook(EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND, nullptr,
                                   MenuBarForegroundProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        UpdateWidgets(g_widgets, true);
    }
    SetTimer(hwnd, 1, 1000, nullptr);
    DiagLog(L"Clock: ready (clock=%d widgets=%d)", g_s.desktopClock, g_widgets != nullptr);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    g_widgetMsgWnd = nullptr;
    if (fgHook) {
        UnhookWinEvent(fgHook);
    }
    if (moveHook) {
        UnhookWinEvent(moveHook);
    }
    StopLiveStatus();
    MenuBarRemoveAppBar(&ws);
    g_widgets = nullptr;
    if (ws.left) {
        DestroyWindow(ws.left);
    }
    if (ws.right) {
        DestroyWindow(ws.right);
    }
    if (ws.top) {
        DestroyWindow(ws.top);
    }
    UnregisterClassW(kWidgetClass, g_hInst);
    UnregisterClassW(kClockClass, g_hInst);
}

void StartDesktopClock() {
    if ((!g_s.desktopClock && !g_s.desktopWidgets) || g_clockThread.joinable()) {
        return;
    }
    g_clockThread = std::thread(ClockThreadProc);
}

void StopDesktopClock() {
    if (!g_clockThread.joinable()) {
        return;
    }
    // The window may not exist yet: wait for it briefly.
    for (int i = 0; i < 100 && !g_clockWnd; i++) {
        Sleep(10);
    }
    if (HWND w = g_clockWnd) {
        PostMessageW(w, WM_CLOSE, 0, 0);
    }
    g_clockThread.join();
}

////////////////////////////////////////////////////////////////////////////////

BOOL Wh_ModInit() {
    LoadSettings();
    DiagLog(L"Init: mag=%.2f labels=%d", g_s.magnification, g_s.labels);

    if (!LoadTaskbarSymbols()) {
        return FALSE;
    }

    g_runMsg = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&LabelWndProc, &g_hInst);

    Gdiplus::GdiplusStartupInput gdipInput;
    Gdiplus::GdiplusStartup(&g_gdipToken, &gdipInput, nullptr);

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = LabelWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = kLabelClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);

    return TRUE;
}

void Wh_ModAfterInit() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_scanThread = CreateThread(nullptr, 0, ScanThreadProc, nullptr, 0, nullptr);
    StartDesktopClock();
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    StopDesktopClock();
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_scanThread) {
        WaitForSingleObject(g_scanThread, INFINITE);
        CloseHandle(g_scanThread);
        g_scanThread = nullptr;
    }
    RestoreAutoHide();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    {
        std::lock_guard<std::mutex> lock(g_scanLock);
        DestroyAllDocks();
    }
    StopIconWorker();
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    UnregisterClassW(kLabelClass, g_hInst);
    if (g_gdipToken) {
        Gdiplus::GdiplusShutdown(g_gdipToken);
        g_gdipToken = 0;
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed");
    {
        std::lock_guard<std::mutex> lock(g_scanLock);
        DestroyAllDocks();
        StopDesktopClock();
        LoadSettings();
        if (!g_s.autoHide) {
            RestoreAutoHide();
        }
        g_dockUnhidePending = true;
    }
    // Icons are made with the settings (plates): make them again.
    {
        std::lock_guard<std::mutex> lock(g_iconLock);
        g_iconQueue.clear();
        g_iconCache.clear();
    }
    ScanTaskbars();
    StartDesktopClock();
}

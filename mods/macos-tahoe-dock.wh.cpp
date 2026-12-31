// ==WindhawkMod==
// @id              macos-tahoe-dock
// @name            macOS Tahoe Desktop (Liquid Glass Dock + Widgets)
// @description     Turns Windows 11 into a macOS 26 Tahoe style desktop: Liquid Glass dock with magnification and bounce, big desktop clock, menu bar, Control Center and desktop widgets
// @version         1.0.0
// @author          imammuttaqin5213-debug
// @github          https://github.com/imammuttaqin5213-debug
// @include         explorer.exe
// @license         GPL-3.0
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lgdiplus -lgdi32 -luser32 -ladvapi32 -lshell32 -luuid -lwlanapi -lpowrprof -lversion -lbluetoothapis -lshlwapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# macOS Tahoe Desktop (Liquid Glass)

![macOS Tahoe Desktop: Liquid Glass dock, the open notch with Now Playing, calendar and Mirror, desktop clock, menu bar, Control Center and widgets](https://raw.githubusercontent.com/imammuttaqin5213-debug/windhawk-mods/screenshots/macos-tahoe-desktop-v7.jpg)

![Mac startup screen: the Apple logo and a progress bar on black](https://raw.githubusercontent.com/imammuttaqin5213-debug/windhawk-mods/screenshots/macos-tahoe-startup.jpg)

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
* **Clicking the app in front** leaves it there, like macOS, instead of
  minimizing it (the Windows behavior can be turned back on).
* **Drag icons left and right** to reorder them; the dock holds still while
  an icon is being dragged.
* **Slides down while an app is in use** and comes back on the desktop (can
  be turned off).
* **Sharp HD app icons**, just the app logos (optional squircle plates).
* **Trash** at the right end of the dock, after a separator: it looks full
  when the Recycle Bin has items and opens it on click. **Empty Trash...** is
  in the Finder menu (can be turned off).
* **Full-screen apps**: maximized apps use the whole screen; the dock
  slides away under them, or floats on top if app hiding is turned off.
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
* **Menus like macOS** drop from the menu bar, drawn by the mod instead of
  Windows' panels: **Wi-Fi** (on/off, known and other networks, join with a
  password right in the menu), **Bluetooth** (on/off, paired devices),
  **Battery**, **Control Center** and a **calendar**.
* **Spotlight**: a search field under the clock. Click it and type to find
  apps (Store apps included), search the web or the files on this PC; arrow
  keys and Enter to open, Esc to close.
* **Notch** at the top center, ringed by a soft white light: it grows when pointed
  at, with today's date, **Now Playing** controls and system buttons. While music plays, the pill shows
  a note and moving level bars; with **Spotify** it shows the Spotify logo,
  and when nothing plays one tap opens Spotify.
  The notch also holds one-click system buttons that work in place, with
  no Settings page: **Windows Update** (checks, downloads and installs in
  the background; a red dot when updates wait, and when a restart is
  needed a second click restarts), the **keyboard language** (switches to
  the next one), a full **screenshot** (saved to Pictures and copied),
  clipboard history, a **5 minute timer** counting down in the notch, and
  **microphone mute**. An orange or green dot on the notch shows while an
  app uses the microphone or camera.
* **Mac startup screen**: once each time you sign in (also after a restart),
  the Apple logo and a filling progress bar on black, fading into the desktop.
* **Notifications in the notch**: app notifications (messages, mail, reminders)
  drop out of the notch like on a Mac, with the app's icon or the sender's
  picture, the app name, title and text, instead of the Windows banner in the
  corner. Click one to open the app; they also stay in the notification center.
  Optionally each one plays a sound file of your choice.
* **Window buttons like a Mac**: red, yellow and green circles over the buttons
  of every app, with the x, - and arrows when pointed at. At the left
  with the name in the middle in plain title bars; apps with their own tabs or
  menus at the left keep them at the right.
* **App switcher**: Alt+Tab shows one large icon per open app on a glass
  panel, like Command+Tab; up and down pick another window of the same app.
* **Quick Look**: Space previews the file selected in File Explorer (pictures,
  videos, music, PDF, text); the arrow keys move to the next file.
* **Launchpad**: all apps on full-screen pages over the blurred desktop,
  with a search field; page dots, scrolling or swiping turn the pages, Esc
  closes. **Mission Control**: every open window side by side as live
  previews; click one to go to it. Both open from the bottom-left and
  bottom-right corners of the screen (hot corners) or from Spotlight.
* **Notification Center**: click the date and time to slide in glass cards
  with today's date and month and **Now Playing** (title, artist, previous /
  play / next for any app that plays media).
* **Springy boxes**: widgets, buttons and the Control Center wobble softly
  when pointed at or pressed (can be turned off).
* **Control Center** (top right), laid out like the macOS 26 one: Wi-Fi (the
  name opens its menu), Bluetooth, nearby sharing, Now Playing, Focus, Task
  View, screen mirroring, **draggable brightness and volume sliders**, sound
  output and a row of buttons you choose in **Edit Controls**. Each opens a
  panel of its own instead of Windows' Settings: Do Not Disturb with an end
  time, nearby sharing, output devices, second screen, calculator, timer,
  screenshot and system usage.
* **Widget grid** (bottom left): volume and radios, battery, uptime, month
  calendar, system usage and status. Clicks open the matching menu or
  panel.
* Widget labels in English or Indonesian.

## Recommended setup (to look like the screenshots)
1. Windows Settings > Personalization > Taskbar: Search **Hide**, Widgets
   **Off**. The mod centers the dock and handles taskbar auto-hide itself.
2. Windows Settings > Personalization > Colors: **Dark** mode.
3. Optional, for translucent app windows: install the
   **Translucent Windows** mod from the Windhawk catalog and set
   *Background effects* to **Acrylic blur**.
4. Optional, for the macOS minimize animation: install
   **macOS minimize animation** from the Windhawk catalog and turn off its
   *Unhide taskbar or Dock during animation* and *Animate window restore (open)*
   options. With either on, a window brought back from the dock can minimize
   again right away. This mod shows the dock itself.
5. Optional, for a Finder-like Explorer: install **Windows 11 File
   Explorer Styler** and pick the **OS26 Liquid Glass** theme.
6. Optional: a macOS cursor theme, such as apple_cursor by ful1e5.
7. Use a dark wallpaper (for example a dark purple / indigo abstract one).

Do not enable it together with another dock mod or a Taskbar Styler theme that
changes the taskbar background.

## Compared with other mods
Several mods cover parts of this: MacOS Style Dock (dock with icon tiles,
bounce, running dots, Recycle Bin, auto-hide), Mac OS 27 Finder Bar (menu bar,
Wi-Fi / Bluetooth / battery menus, Control Center, quick actions), MacOS
Widgets, Mac Island & Dock, Dynamic Island for Windows, Spotlight Launcher and
Desktop Clock & Weather. What this mod adds:
* a Liquid Glass dock tint that adapts to what's behind it;
* joining a new Wi-Fi network with its password right in the menu;
* Windows Update from the notch, with a restart prompt when one is needed;
* a Spotlight panel that opens in place under the desktop clock;
* the Mac startup screen;
* all of it as one theme with one look and one settings page, each part
  switchable off.

## Notes
* Brightness control works on laptops with an internal display.
* Some controls change Windows settings that stay changed after the mod is
  turned off, as if you had changed them in Settings: the Dark mode switch
  (app and system theme), the brightness slider (the active power plan's
  brightness for the current power source), joining a Wi-Fi network (saves its
  profile) and the Wi-Fi / Bluetooth switches.
* *Auto-hide taskbar* turns on Windows' own taskbar auto-hide (that is what
  lets maximized apps use the whole screen); your previous state is put back
  when the mod is turned off. If the mod is turned off or removed while
  Explorer isn't running, auto-hide stays on: turn it off in Settings >
  Personalization > Taskbar.
* Turning Wi-Fi / Bluetooth on or off may need the radio permission; if it is
  refused, the matching Settings page opens instead.
* Notifications in the notch reuse parts of
  [Compact Notifications](https://windhawk.net/mods/compact-notifications) by
  Wheatlay (GPL-3.0): how the Windows banner window is found and moved off the
  screen, and how new toasts are read from the notification database. This mod
  is GPL-3.0 as well.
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
- dockTrash: true
  $name: Trash at the end of the dock
  $description: Like macOS, past a separator. Click it to open the Recycle Bin; it looks full when there is something in it.
- clickMinimizes: false
  $name: Clicking the app in front minimizes it
  $description: The Windows behavior. Off, like macOS, clicking the dock icon of the app already in front leaves it there.
- autoHideTaskbar: true
  $name: Maximized apps fill the whole screen
  $description: Turns on Windows taskbar auto-hide so apps use the full screen height. The previous setting comes back when the mod is turned off.
- keepDockVisible: true
  $name: Keep the dock visible
  $description: The dock never slides away; it floats over full-screen apps like on macOS. Off = the dock hides and slides in when the pointer reaches the bottom edge.
- dockHideWithApps: true
  $name: Hide the dock while an app is in use
  $description: With the dock kept visible, it still slides down while an app is in use and comes back on the desktop or when the pointer reaches the bottom edge.
- keepSearch: false
  $name: Keep Search, Task View and Widgets buttons
  $description: Off = the dock only holds Start and apps.
- keepAlignment: false
  $name: Do not center the dock
- standardIcons: false
  $name: Use standard Windows icons (instead of HD icons)
- iconPlates: false
  $name: Squircle plates behind the icons (off shows just the app logos)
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
- spotlight: true
  $name: Spotlight search on the desktop
  $description: A macOS style search field in the middle of the desktop, below the clock. Click it (or the search icon in the menu bar) for a Spotlight panel. Type to find apps, then search files or the web.
- trafficLights: true
  $name: Mac window buttons
  $description: Red, yellow and green circles over the close, minimize and maximize buttons of every app's window. At the left like on a Mac where the title bar has room; apps with their own tabs or menus there keep them at the right.
- notch: true
  $name: Notch at the top center
  $description: A small floating glass capsule; point at it for today's date, Now Playing (Spotify) and one-click system buttons (Windows Update in the background, next keyboard language, full screenshot, clipboard history, a 5 minute timer in the notch, microphone mute). An orange or green dot shows while an app uses the microphone or camera.
- notchNotifications: true
  $name: Notifications in the notch
  $description: App notifications drop out of the notch like on a Mac (the app's icon or the sender's picture, the app name, title and text) instead of the Windows banner in the corner. Click one to open its app. They still go to the notification center, and the apps' sounds and notification settings (banners off, Do not disturb) are kept.
- notificationSound: ""
  $name: Notification sound (file)
  $description: A sound file (MP3 or WAV, full path) played for every notification shown in the notch. Empty = only the Windows sound. To hear only this one, set the Windows "Notification" sound to (None) in Settings > System > Sound > More sound settings > Sounds.
- bootSound: ""
  $name: Startup sound (file)
  $description: A WAV or MP3 file played with the Mac startup screen, heard even when the device volume is low or muted (empty = none)
- explorerGlass: true
  $name: See-through File Explorer
  $description: File Explorer windows always get the clear glass of the widgets. Windows' own blur turns into a flat dark color now and then; this doesn't
- hotCorners: true
  $name: Hot corners (Launchpad, Mission Control)
  $description: Rest the pointer in the bottom-left corner of the screen for Launchpad (all apps on pages, with search) or in the bottom-right corner for Mission Control (all open windows side by side). Both also open from Spotlight ("launchpad", "mission control").
- altTab: true
  $name: Mac app switcher (Alt+Tab)
  $description: Alt+Tab shows one large icon per open app on a glass panel, like Command+Tab on a Mac. Tab or the left and right arrows move along, up and down pick another window of the same app, Esc cancels. Full-screen games keep Windows' own switcher.
- quickLook: true
  $name: Quick Look (Space in File Explorer)
  $description: Select a file in File Explorer and press Space to see it without opening it - pictures, videos, music, PDF and text; other files show their details. The arrow keys move to the next file, the wheel scrolls text and turns PDF pages, Space or Esc closes. With the app lock on, File Explorer has to be unlocked first.
- appLock: false
  $name: App lock
  $description: Every installed app (browsers, chat apps, games, editors..., plus File Explorer and Notepad; Windows' other own apps such as Settings, Task Manager and Terminal are left open) asks for the password below on a dark glass screen before it shows. An opened app isn't asked for again until it's closed (minimizing or locking the PC doesn't count). The eye button shows the password as typed, and a Caps Lock warning shows while it's on. Cancel (or Esc) closes the app. After 5 wrong tries it waits 30 seconds.
- appLockPassword: ""
  $name: App lock password
  $description: Your own password for the app lock (empty = the lock is off). It is kept in the mod's settings, so it guards against other people using this PC, not against an administrator. Forgot it? Disable the mod in Windhawk, or start Windows in Safe Mode.
- appLockFree: ""
  $name: Programs left open
  $description: More programs the app lock leaves open, by their program file names, separated by commas (for example obs64.exe, steam.exe). Tools and companion apps such as PowerToys, FanControl, AMD Software, Espanso, Grammarly, OneDrive, WinRAR, Spotify, Discord and Microsoft Edge are already left open.
- appLockOnly: ""
  $name: Apps to lock (only these)
  $description: Program file names separated by commas (for example chrome.exe, steam.exe). When this is filled, ONLY these apps ask for the password and every other app stays open, tools and Windows' own apps included. Empty = every app is locked except the ones in "Programs left open". Easy way - open App Lock Settings (local/AppLockSettings.cmd) and tick the apps.
- appLockMinutes: 0
  $name: Lock again after (minutes in the background)
  $description: 0 (default) = an opened app stays open, minimized too, until it's closed. Otherwise it also asks again after being out of front this long.
- jellyEffect: true
  $name: Springy boxes
  $description: Widget boxes and buttons bulge and wobble when you point at or press them, like Liquid Glass.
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
- bootScreen: true
  $name: Mac startup screen
  $description: Once each time you sign in, a black screen with the Apple logo and a filling progress bar covers the desktop while it loads, then fades away. Click to skip.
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

#include <map>
#include <set>
#include <windhawk_utils.h>

#include <sddl.h>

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
#include <array>
#include <bit>
#include <string>
#include <unordered_map>
#include <vector>

#include <shobjidl.h>
#include <shlobj.h>
#include <mmsystem.h>
#include <dwmapi.h>
#include <psapi.h>
#include <hidusage.h>
#include <hidpi.h>
#include <condition_variable>
#include <deque>
#include <thread>
#include <unordered_set>
#include <optional>
#include <functional>
#include <initializer_list>
#include <chrono>
#include <windowsx.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <wlanapi.h>
#include <bluetoothapis.h>
#include <powrprof.h>
#include <wuapi.h>
#include <exdisp.h>
#include <mfplay.h>
#include <shlwapi.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Media.Capture.h>
#include <winrt/Windows.Media.Capture.Frames.h>
#include <winrt/Windows.Media.MediaProperties.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.ApplicationModel.Appointments.h>
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Data.Pdf.h>
#include <roapi.h>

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
    bool trash = true;
    bool clickMinimizes = false;
    bool appsOnly = true;
    bool centerDock = true;
    bool hdIcons = true;
    bool depth3d = true;
    bool desktopClock = true;
    double clockSize = 1.0;
    int clockTop = 34;
    bool clockClassic = true;
    bool desktopWidgets = true;
    bool iconPlates = false;
    bool autoHide = true;    // Turn on taskbar auto-hide while the mod runs.
    bool keepVisible = true; // ...but never let the dock slide away.
    bool hideWithApps = true;  // ...except while an app is in use.
    bool spotlight = true;     // Search field on the desktop.
    bool trafficLights = true; // Mac circles over the window buttons.
    bool notch = true;         // Glass notch at the top center.
    bool hotCorners = true;    // Bottom corners: Launchpad, Mission Control.
    bool altTab = true;        // Mac app switcher on Alt+Tab.
    bool quickLook = true;     // Space previews a file in File Explorer.
    bool notchNotifs = true;   // App notifications drop out of the notch.
    bool explorerGlass = true;  // File Explorer in the widgets' glass.
    std::wstring bootSound;  // Played with the startup screen (empty: none).
    std::wstring notifSound;   // Played for each of them (empty: none).
    bool appLock = false;      // Apps ask for a password.
    std::wstring appLockPassword;
    std::vector<std::wstring> appLockFree;  // Program file names, lowercase.
    std::vector<std::wstring> appLockOnly;  // When set: only these ask for the password.
    int appLockMinutes = 0;
    bool jelly = true;         // Springy widget boxes.
    bool langId = false;     // Widget labels in Indonesian.
    bool appleLogo = true;   // Menu bar logo: Apple or Windows.
    std::wstring menuText;   // Menu bar title (empty: the app in use).
    bool menuMenus = true;   // File, Edit, View... menus.
    bool menuOnTop = false;  // Menu bar as a top app bar.
    bool bootScreen = true;  // Mac startup screen once per boot.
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

// Where the user dragged the desktop widgets, in DIPs (0, 1: bottom-left grid,
// top-right Control Center, 3: the search field, 4: the clock with hands), and whether
// they are shown. Kept in the mod's own storage, so a restart, a sign-out or a crash keeps them.
float g_widgetOffX[5] = {}, g_widgetOffY[5] = {};
bool g_widgetsShown = true;
extern int g_macStyle;
// Leopard had no desktop widgets: hide them without touching your own switch.
bool WidgetsOn() { return g_widgetsShown && g_macStyle != 3; }

// Writes the mod's storage to the disk now. Windows does it lazily (up to a
// minute later), so a change would be lost if the power went out right after.
void FlushStorage() {
    HKEY k = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SOFTWARE\\Windhawk\\Engine\\ModsWritable\\" WH_MOD_ID, 0, KEY_READ,
                      &k) == ERROR_SUCCESS) {
        RegFlushKey(k);
        RegCloseKey(k);
    }
}

// While a sound is played louder: the volume to show (-1: none), so the
// volume bars and the notch don't jump.
std::atomic<int> g_boostShowVol{-1};
std::atomic<bool> g_boostShowMute{false};
// The open notch panel covers the desktop clock and the search field.
std::atomic<bool> g_notchCovers{false};

void SaveWidgetPrefs() {
    WCHAR b[160];
    swprintf_s(b, L"%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f", g_widgetOffX[0], g_widgetOffY[0],
               g_widgetOffX[1], g_widgetOffY[1], g_widgetOffX[4], g_widgetOffY[4],
               g_widgetOffX[3], g_widgetOffY[3]);
    Wh_SetStringValue(L"widgetPlacement", b);
    Wh_SetStringValue(L"widgetsShown", g_widgetsShown ? L"1" : L"0");
    FlushStorage();
}

void LoadWidgetPrefs() {
    WCHAR v[160] = L"";
    if (Wh_GetStringValue(L"widgetPlacement", v, ARRAYSIZE(v))) {
        float a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0, h = 0;
        int n = swscanf_s(v, L"%f|%f|%f|%f|%f|%f|%f|%f", &a, &b, &c, &d, &e, &f, &g, &h);
        if (n >= 4) {
            g_widgetOffX[0] = a;
            g_widgetOffY[0] = b;
            g_widgetOffX[1] = c;
            g_widgetOffY[1] = d;
            g_widgetOffX[4] = e;
            g_widgetOffY[4] = f;
        }
        if (n >= 8) {
            g_widgetOffX[3] = g;
            g_widgetOffY[3] = h;
        }
    }
    if (Wh_GetStringValue(L"widgetsShown", v, ARRAYSIZE(v))) {
        g_widgetsShown = wcscmp(v, L"0") != 0;
    }
}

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

// System Settings (our own app) writes its choices here. They win over the
// values in Windhawk; App Lock is never read from here.
const wchar_t kOwnKey[] = L"Software\\MacamMac";

bool OwnSetting(PCWSTR name, int* v) {
    DWORD d = 0, n = sizeof(d);
    if (RegGetValueW(HKEY_CURRENT_USER, kOwnKey, name, RRF_RT_REG_DWORD, nullptr, &d, &n) !=
        ERROR_SUCCESS) {
        return false;
    }
    *v = (int)d;
    return true;
}

// Siri has its own switch in System Settings; on unless turned off there.
bool SiriOn() {
    int v = 1;
    OwnSetting(L"siri", &v);
    return v != 0;
}

int IntSetting(PCWSTR name) {
    int v = 0;
    return OwnSetting(name, &v) ? v : Wh_GetIntSetting(name);
}

// Appearance (System Settings): "Icon & widget style" also changes the glass of
// the desktop widgets and of Control Center, and the accent color tints it.
int g_widgetStyle = 0;          // 0 default, 1 dark, 2 clear, 3 tinted.
// macOS style from System Settings: 0 Golden Gate, 1 Tahoe, 2 Sequoia, 3 Leopard.
int g_macStyle = 1;
// Corners and the glass rim per style. Tahoe (the default) is Liquid Glass with a
// clear menu bar; Golden Gate the same glass, more opaque; Sequoia a frosted Dock
// with smaller corners under a solid menu bar; Leopard light, with a flat glossy shelf.
float StyleRound() {
    static const float k[] = {1.0f, 1.0f, 0.72f, 0.12f};
    return k[std::clamp(g_macStyle, 0, 3)];
}
float StyleRim() {
    static const float k[] = {0.6f, 1.0f, 0.3f, 1.0f};
    // Clear glass lives on its bright rim, whatever the macOS look.
    return g_widgetStyle == 2 ? 1.0f : k[std::clamp(g_macStyle, 0, 3)];
}
uint32_t g_widgetAccent = 0x0A84FF;
// The wallpaper, measured by the widgets: whether it is bright, there and under
// the top bar, and its hue (brightest channel 255).
std::atomic<bool> g_wallBright{false}, g_wallTopBright{false};
std::atomic<uint32_t> g_wallHue{0xFFFFFF};
bool g_widgetLight = false;  // Light mode.
struct GlassTone {
    BYTE a, r, g, b;
};
// One palette for the widgets, the panels, the bar and the dock, so that they
// always match. over: on top of windows, where Clear would be hard to read.
bool GlassLight(bool over) {
    if (g_macStyle == 3 && g_widgetStyle != 1) {
        return true;  // Leopard was always light.
    }
    return g_widgetStyle == 1 ? false : g_widgetStyle == 2 && !over ? g_wallBright.load()
                                                                    : g_widgetLight;
}
GlassTone GlassPalette(bool light, bool over) {
    auto mix = [](uint32_t c, double k, int r, int g, int b, BYTE a) {
        auto one = [&](int v, int shift) { return (BYTE)std::lround(v * (1 - k) + (c >> shift & 255) * k); };
        return GlassTone{a, one(r, 16), one(g, 8), one(b, 0)};
    };
    if (g_widgetStyle == 3) {
        // Tinted: a slate-blue glass, the desktop still showing through.
        return light ? GlassTone{190, 214, 228, 236} : GlassTone{176, 52, 82, 98};
    }
    if (g_widgetStyle == 2 && !over) {
        // Clear, as macOS 26 draws it: a frosted white film, the wallpaper showing through.
        return light ? GlassTone{125, 255, 255, 255} : GlassTone{44, 255, 255, 255};
    }
    if (light) {
        return mix(g_wallHue, 0.10, 250, 250, 252, 226);  // White with a breath of the wallpaper.
    }
    if (g_macStyle == 0 && g_widgetStyle != 1) {
        return GlassTone{232, 22, 22, 26};  // Golden Gate: the glass more opaque.
    }
    if (g_macStyle == 2 && g_widgetStyle != 1) {
        return GlassTone{200, 38, 38, 44};  // Sequoia: frosted grey.
    }
    // Dark: deep but still glass, so the rim and sheen keep it glossy rather than matte.
    return g_widgetStyle == 1 ? GlassTone{200, 20, 20, 24} : GlassTone{175, 8, 8, 14};
}

void LoadSettings() {
    ModSettings s;
    LoadWidgetPrefs();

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
        ClampD(IntSetting(L"magnification") / 100.0, 1.0, 3.0);
    s.range = ClampD(IntSetting(L"magnifyRange"), 1, 8);
    s.allowOverflow = IntSetting(L"allowOverflow") != 0;
    s.iconSize = ClampD(IntSetting(L"iconSize"), 0, 96);
    s.iconOffsetY = ClampD(IntSetting(L"iconOffsetY"), -20, 20);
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

    s.glassTint = ClampD(IntSetting(L"glassTint") / 100.0, 0, 1);
    PCWSTR color = Wh_GetStringSetting(L"solidColor");
    ParseColor(color, &s.solidColor);
    Wh_FreeStringSetting(color);
    s.specularRim = IntSetting(L"specularRim") != 0;
    s.cornerRadius = ClampD(IntSetting(L"cornerRadius"), 0, 64);
    s.padX = ClampD(IntSetting(L"dockPaddingX"), 0, 40);
    s.padTop = ClampD(IntSetting(L"dockPaddingTop"), 0, 30);
    s.bottomMargin = ClampD(IntSetting(L"dockBottomMargin"), 0, 30);
    s.separator = IntSetting(L"separator") != 0;
    s.trash = IntSetting(L"dockTrash") != 0;
    s.clickMinimizes = IntSetting(L"clickMinimizes") != 0;
    s.appsOnly = IntSetting(L"keepSearch") == 0;
    s.centerDock = IntSetting(L"keepAlignment") == 0;
    s.hdIcons = IntSetting(L"standardIcons") == 0;
    s.depth3d = IntSetting(L"flatGlass") == 0;
    s.desktopClock = IntSetting(L"desktopClock") != 0;
    s.desktopWidgets = IntSetting(L"hideDesktopWidgets") == 0;
    s.iconPlates = IntSetting(L"iconPlates") != 0;
    s.autoHide = IntSetting(L"autoHideTaskbar") != 0;
    s.keepVisible = IntSetting(L"keepDockVisible") != 0;
    s.hideWithApps = IntSetting(L"dockHideWithApps") != 0;
    s.spotlight = IntSetting(L"spotlight") != 0;
    s.trafficLights = IntSetting(L"trafficLights") != 0;
    s.notch = IntSetting(L"notch") != 0;
    s.jelly = IntSetting(L"jellyEffect") != 0;
    s.hotCorners = IntSetting(L"hotCorners") != 0;
    s.altTab = IntSetting(L"altTab") != 0;
    s.quickLook = IntSetting(L"quickLook") != 0;
    s.notchNotifs = IntSetting(L"notchNotifications") != 0;
    s.appLock = Wh_GetIntSetting(L"appLock") != 0;
    s.appLockMinutes = std::clamp(Wh_GetIntSetting(L"appLockMinutes"), 0, 24 * 60);
    {
        PCWSTR v = Wh_GetStringSetting(L"appLockFree");
        std::wstring all = v ? v : L"";
        Wh_FreeStringSetting(v);
        for (size_t i = 0; i <= all.size();) {
            size_t j = all.find_first_of(L",;", i);
            if (j == std::wstring::npos) {
                j = all.size();
            }
            std::wstring n = all.substr(i, j - i);
            while (!n.empty() && iswspace(n.back())) {
                n.pop_back();
            }
            while (!n.empty() && (iswspace(n.front()) || n.front() == L'"')) {
                n.erase(0, 1);
            }
            while (!n.empty() && n.back() == L'"') {
                n.pop_back();
            }
            for (auto& c : n) {
                c = towlower(c);
            }
            if (const size_t sl = n.find_last_of(L"\\/"); sl != std::wstring::npos) {
                n = n.substr(sl + 1);  // A full path works too.
            }
            if (!n.empty() && !n.ends_with(L".exe")) {
                n += L".exe";
            }
            if (!n.empty()) {
                s.appLockFree.push_back(n);
            }
            i = j + 1;
        }
    }
    {
        PCWSTR v = Wh_GetStringSetting(L"appLockOnly");
        std::wstring all = v ? v : L"";
        Wh_FreeStringSetting(v);
        for (size_t i = 0; i <= all.size();) {
            size_t j = all.find_first_of(L",;", i);
            if (j == std::wstring::npos) {
                j = all.size();
            }
            std::wstring n = all.substr(i, j - i);
            while (!n.empty() && iswspace(n.back())) {
                n.pop_back();
            }
            while (!n.empty() && (iswspace(n.front()) || n.front() == L'\"')) {
                n.erase(0, 1);
            }
            while (!n.empty() && n.back() == L'\"') {
                n.pop_back();
            }
            for (auto& c : n) {
                c = towlower(c);
            }
            if (const size_t sl = n.find_last_of(L"\\/"); sl != std::wstring::npos) {
                n = n.substr(sl + 1);  // A full path works too.
            }
            if (!n.empty() && !n.ends_with(L".exe")) {
                n += L".exe";
            }
            if (!n.empty()) {
                s.appLockOnly.push_back(n);
            }
            i = j + 1;
        }
    }
    {
        PCWSTR v = Wh_GetStringSetting(L"appLockPassword");
        s.appLockPassword = v ? v : L"";
        Wh_FreeStringSetting(v);
#ifdef APPLOCK_TEST_PW
        s.appLock = true;
        s.appLockPassword = APPLOCK_TEST_PW;
#endif
    }
    {
        s.explorerGlass = IntSetting(L"explorerGlass") != 0;
        PCWSTR v = Wh_GetStringSetting(L"bootSound");
        s.bootSound = v ? v : L"";
        Wh_FreeStringSetting(v);
    }
    {
        PCWSTR v = Wh_GetStringSetting(L"notificationSound");
        s.notifSound = v ? v : L"";
        Wh_FreeStringSetting(v);
        // Quotes around a pasted path are fine.
        std::erase(s.notifSound, L'"');
    }
    {
        PCWSTR lang = Wh_GetStringSetting(L"widgetLanguage");
        s.langId = wcscmp(lang, L"id") == 0;
        Wh_FreeStringSetting(lang);
        PCWSTR logo = Wh_GetStringSetting(L"menuBarLogo");
        s.appleLogo = wcscmp(logo, L"windows") != 0;
        Wh_FreeStringSetting(logo);
        if (int v; OwnSetting(L"menuBarWindowsLogo", &v)) {
            s.appleLogo = v == 0;
        }
        PCWSTR title = Wh_GetStringSetting(L"menuBarText");
        s.menuText = title ? title : L"";
        Wh_FreeStringSetting(title);
        if (s.menuText.size() > 40) {
            s.menuText.resize(40);
        }
        s.menuMenus = IntSetting(L"menuBarMenus") != 0;
        s.menuOnTop = IntSetting(L"menuBarOnTop") != 0;
        s.bootScreen = IntSetting(L"bootScreen") != 0;
    }
    {
        int size = IntSetting(L"clockSize");
        s.clockSize = size > 0 ? ClampD(size / 100.0, 0.4, 2.5) : 1.0;
        s.clockTop = std::clamp(IntSetting(L"clockTop"), 0, 600);
        PCWSTR style = Wh_GetStringSetting(L"clockStyle");
        s.clockClassic = wcscmp(style, L"liquid") != 0;
        Wh_FreeStringSetting(style);
    }

    PCWSTR indicator = Wh_GetStringSetting(L"indicator");
    s.dotIndicator = wcscmp(indicator, L"native") != 0;
    Wh_FreeStringSetting(indicator);
    if (int v; OwnSetting(L"nativeIndicator", &v)) {
        s.dotIndicator = v == 0;
    }
    s.dotSize = ClampD(IntSetting(L"dotSize"), 2, 10);

    s.hideHover = IntSetting(L"hideHoverHighlight") != 0;
    s.bounceLaunch = IntSetting(L"bounceOnLaunch") != 0;
    s.launchBounces = (int)ClampD(IntSetting(L"launchBounces"), 1, 30);
    s.bounceAttention = IntSetting(L"bounceOnAttention") != 0;
    s.bounceHeight = ClampD(IntSetting(L"bounceHeight"), 2, 60);
    s.popIn = IntSetting(L"popIn") != 0;
    s.clickEffect = IntSetting(L"clickEffect") != 0;
    s.labels = IntSetting(L"labels") != 0;

    PCWSTR tray = Wh_GetStringSetting(L"trayStyle");
    if (wcscmp(tray, L"plain") == 0) {
        s.tray = TrayStyle::Plain;
    } else if (wcscmp(tray, L"hidden") == 0) {
        s.tray = TrayStyle::Hidden;
    } else {
        s.tray = TrayStyle::Pill;
    }
    Wh_FreeStringSetting(tray);

    s.speed = ClampD(IntSetting(L"animationSpeed") / 100.0, 0.25, 4.0);
    {
        int v = 0;
        g_widgetStyle = OwnSetting(L"iconStyle", &v) ? std::clamp(v, 0, 3) : 0;
        g_macStyle = OwnSetting(L"macStyle", &v) ? std::clamp(v, 0, 3) : 1;
        if (g_macStyle == 3) {
            // Leopard (2007) had no desktop widgets, notch or search field on the desktop;
            // Spotlight lived in the menu bar only. Your own switches come back with the other styles.
            s.spotlight = false;
            s.notch = false;
            s.notchNotifs = false;
        }
        DWORD a = 0, n = sizeof(a);
        if (RegGetValueW(HKEY_CURRENT_USER, kOwnKey, L"accentColor", RRF_RT_REG_DWORD, nullptr,
                         &a, &n) == ERROR_SUCCESS) {
            g_widgetAccent = (uint32_t)a & 0xFFFFFF;
        }
    }
    g_s = s;
}

////////////////////////////////////////////////////////////////////////////////
// Small helpers

// Diagnostics, to the Windhawk log.
void DiagLog(PCWSTR fmt, ...) {
    WCHAR buf[1024];
    va_list args;
    va_start(args, fmt);
    _vsnwprintf_s(buf, ARRAYSIZE(buf), _TRUNCATE, fmt, args);
    va_end(args);
    Wh_Log(L"%s", buf);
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
    // Clear glass follows Appearance, like the widgets.
    if (g_s.glassColor == 3) {
        if (g_macStyle == 3 && g_widgetStyle != 1) {
            return true;  // Leopard's shelf is light glass.
        }
        return g_widgetStyle == 1 || g_widgetStyle == 2 ? GlassLight(false) : IsLightTheme();
    }
    return g_s.glassColor == 1 || (g_s.glassColor == 2 && IsLightTheme()) || (g_macStyle == 3 && g_widgetStyle != 1);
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

size_t g_taskbarElementOffset = 0x10;

// The offset of the taskbar element in TaskbarHost, read from the start of
// TaskbarHost::FrameHeight (as in the Taskbar height and icon size mods).
void DetectTaskbarElementOffset() {
#if defined(_M_X64)
    // 48:83EC 28 | sub rsp,28
    // 48:83C1 48 | add rcx,48
    const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight;
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
        b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        g_taskbarElementOffset = b[7];
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
    }
#elif defined(_M_ARM64)
    // pacibsp / stp fp, lr, [sp, #-0x10]! / mov fp, sp / ldr x8, [x0, #0x10]!
    const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight;
    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
        p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
        g_taskbarElementOffset = (p[3] >> 12) & 0xFF;
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
    }
#else
#error "Unsupported architecture"
#endif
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
    bool mac = false;  // Our own drawing: no plate behind it.
};

constexpr int kHdIconPx = 128;  // Sharp even fully magnified.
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
// A worker thread kept in a global that is never destroyed: when Explorer
// exits, Windhawk doesn't call Wh_ModUninit and the global destructors run
// after the other threads are gone, where ~thread() on a joinable thread
// would call std::terminate().
struct ModThread {
    std::optional<std::thread> t;
    bool joinable() const { return t && t->joinable(); }
    template <class F>
    void start(F f) {
        t.emplace(std::move(f));
    }
    void join() {
        if (joinable()) {
            t->join();
        }
        t.reset();
    }
};

[[clang::no_destroy]] ModThread g_iconThread;
bool g_iconStop = false;

std::wstring LockFaceExe(std::wstring const& exe);

// An app id that is a program's path, also in the taskbar's short form with a
// known folder's id in front; empty for any other id.
std::wstring AppIdPath(std::wstring const& id) {
    if (id.size() > 3 && id[1] == L':') {
        return id;
    }
    const size_t end = id.find(L'}');
    if (id.empty() || id[0] != L'{' || end == std::wstring::npos || end + 2 >= id.size()) {
        return L"";
    }
    GUID g;
    PWSTR dir = nullptr;
    std::wstring r;
    if (SUCCEEDED(CLSIDFromString(id.substr(0, end + 1).c_str(), &g)) &&
        SUCCEEDED(SHGetKnownFolderPath(g, 0, nullptr, &dir)) && dir) {
        r = std::wstring(dir) + id.substr(end + 1);
    }
    CoTaskMemFree(dir);
    return r;
}

// Our own apps and icons: %ProgramFiles%\Macam Mac. Empty when not installed.
std::wstring const& MacDir() {
    static const std::wstring dir = [] {
        PWSTR p = nullptr;
        std::wstring d;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_ProgramFiles, 0, nullptr, &p)) && p) {
            d = std::wstring(p) + L"\\Macam Mac\\";
        }
        CoTaskMemFree(p);
        return d;
    }();
    return dir;
}

// An app window: one with a caption, or one of our own apps, which draw theirs.
bool AppFrame(HWND h, LONG_PTR st) {
    return (st & WS_CAPTION) == WS_CAPTION || GetPropW(h, L"MacamMacApp");
}

bool OpenMacApp(PCWSTR exe, std::wstring const& arg) {
    const std::wstring path = MacDir() + exe;
    if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return false;
    }
    return (INT_PTR)ShellExecuteW(nullptr, L"open", path.c_str(), (L"\"" + arg + L"\"").c_str(),
                                  nullptr, SW_SHOWNORMAL) > 32;
}

// A page of System Settings; Windows' own page when the app isn't there.
void OpenSettingsPage(PCWSTR page, PCWSTR windows) {
    if (!OpenMacApp(L"System Settings.exe", page)) {
        ShellExecuteW(nullptr, L"open", windows, nullptr, nullptr, SW_SHOWNORMAL);
    }
}

void OpenFinder(PCWSTR place, PCWSTR windows) {
    if (!OpenMacApp(L"Finder.exe", place)) {
        ShellExecuteW(nullptr, L"open", windows, nullptr, nullptr, SW_SHOWNORMAL);
    }
}

// The macOS style icon for an app, from icons\map.txt ("part of the id=icon").
bool LoadMacIcon(std::wstring const& id, HdIcon& ic) {
    int on = 1, look = 0;
    OwnSetting(L"macIcons", &on);
    OwnSetting(L"iconStyle", &look);
    if (look == 3) {
        look = 0;  // Tinted tints the glass only; the icons keep their own colours.
    }
    if (!on) {
        return false;
    }
    FILE* f = _wfopen((MacDir() + L"icons\\map.txt").c_str(), L"rb");
    if (!f) {
        return false;
    }
    std::wstring name;
    char line[512];
    while (name.empty() && fgets(line, sizeof(line), f)) {
        std::string t = line;
        while (!t.empty() && (unsigned char)t.back() <= ' ') {
            t.pop_back();
        }
        const size_t eq = t.rfind('=');
        if (t.empty() || t[0] == '#' || eq == std::string::npos || eq == 0) {
            continue;
        }
        const std::wstring part(t.begin(), t.begin() + eq);
        if (StrStrIW(id.c_str(), part.c_str())) {
            name.assign(t.begin() + eq + 1, t.end());
        }
    }
    fclose(f);
    if (name.empty() || name.find_first_of(L"\\/.:") != std::wstring::npos) {
        return false;
    }
    static const PCWSTR kLooks[] = {L"", L"dark\\", L"clear\\", L"tinted\\"};
    const std::wstring file =
        MacDir() + L"icons\\" + kLooks[std::clamp(look, 0, 3)] + name + L".png";
    Gdiplus::Bitmap src(file.c_str());
    if (src.GetLastStatus() != Gdiplus::Ok) {
        return false;
    }
    const int n = kHdIconPx;
    Gdiplus::Bitmap to(n, n, PixelFormat32bppPARGB);
    {
        Gdiplus::Graphics g(&to);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        g.DrawImage(&src, 0, 0, n, n);
    }
    Gdiplus::BitmapData d{};
    Gdiplus::Rect all(0, 0, n, n);
    if (to.LockBits(&all, Gdiplus::ImageLockModeRead, PixelFormat32bppPARGB, &d) != Gdiplus::Ok) {
        return false;
    }
    ic.px.resize((size_t)n * n * 4);
    for (int y = 0; y < n; y++) {
        memcpy(&ic.px[(size_t)y * n * 4], (uint8_t*)d.Scan0 + (ptrdiff_t)y * d.Stride, n * 4);
    }
    to.UnlockBits(&d);
    ic.w = ic.h = n;
    ic.failed = false;
    ic.mac = true;
    return true;
}

std::shared_ptr<HdIcon> LoadHdIcon(std::wstring const& aumid) {
    auto r = std::make_shared<HdIcon>();
    if (LoadMacIcon(aumid, *r)) {
        return r;
    }
    std::wstring path = L"shell:AppsFolder\\" + aumid;
    IShellItemImageFactory* factory = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                           kIID_ShellItemImageFactory,
                                           (void**)&factory)) ||
        !factory) {
        factory = nullptr;
        // Apps without a registered id are known by their exe path. A helper
        // inside its app's folder (Windhawk's window) gets the app's icon.
        std::wstring file = AppIdPath(aumid);
        if (!file.empty()) {
            file = LockFaceExe(file);
        }
        if (file.empty() ||
            FAILED(SHCreateItemFromParsingName(file.c_str(), nullptr,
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
    float satSum = 0, lumSum = 0;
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
            lumSum += 0.3f * r + 0.59f * g + 0.11f * b;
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
    // Only a real full-bleed tile keeps its own background.
    const bool tile = opaque > n * n * 0.80;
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
    // Like macOS 26: an icon that isn't a tile sits, in full color, on a
    // light squircle; an all-white logo gets a dark one so it stays visible.
    const bool lightPlate = !(lumSum / counted > 0.8f && satSum / counted < 0.15f);
    const float gs = 0.72f, g0 = c - n * gs / 2;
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
                float v = lightPlate ? 0.985f - 0.075f * t : 0.25f - 0.07f * t;
                r = g = b = v;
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
                        // Premultiplied glyph in its own colors.
                        r = acc[2] + r * (1 - a);
                        g = acc[1] + g * (1 - a);
                        b = acc[0] + b * (1 - a);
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
            if (icon && g_s.iconPlates && !icon->mac) {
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
        g_iconThread.start(IconWorker);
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

// Trash can for the end of the dock: a see-through ribbed bin, with crumpled
// paper in it when the Recycle Bin isn't empty.
HdIcon MakeTrashIcon(bool full) {
    using namespace Gdiplus;
    const int n = kHdIconPx;
    HdIcon ic;
    Bitmap bmp(n, n, PixelFormat32bppPARGB);
    {
        Graphics g(&bmp);
        g.SetSmoothingMode(SmoothingModeAntiAlias8x8);
        g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        g.Clear(Color(0, 0, 0, 0));
        const float f = n / 128.0f;
        auto P = [&](float x, float y) { return PointF(x * f, y * f); };
        GraphicsPath body;
        body.AddLine(P(22, 31), P(106, 31));
        body.AddLine(P(106, 31), P(98, 112));
        body.AddBezier(P(98, 112), P(97.5f, 118), P(94, 121), P(88, 121));
        body.AddLine(P(88, 121), P(40, 121));
        body.AddBezier(P(40, 121), P(34, 121), P(30.5f, 118), P(30, 112));
        body.CloseFigure();
        auto paper = [&](std::initializer_list<PointF> pts, BYTE a) {
            std::vector<PointF> v(pts);
            SolidBrush b(Color(a, 248, 248, 250));
            g.FillPolygon(&b, v.data(), (INT)v.size());
            Pen e(Color(a / 2, 150, 152, 160), 1.2f * f);
            g.DrawPolygon(&e, v.data(), (INT)v.size());
        };
        Region clip(&body);
        if (full) {
            g.SetClip(&clip);
            paper({P(30, 60), P(60, 46), P(78, 64), P(64, 96), P(36, 92)}, 255);
            paper({P(62, 70), P(96, 52), P(102, 90), P(80, 112), P(58, 100)}, 255);
            paper({P(34, 96), P(58, 88), P(70, 118), P(40, 121)}, 255);
            g.ResetClip();
        }
        LinearGradientBrush glass(P(0, 31), P(0, 121), Color(full ? 120 : 150, 236, 239, 246),
                                  Color(full ? 95 : 120, 188, 194, 208));
        g.FillPath(&glass, &body);
        g.SetClip(&clip);
        for (int i = 0; i <= 8; i++) {
            float t = i / 8.0f;
            float xt = 28 + t * 72, xb = 35 + t * 58;
            Pen light(Color(90, 255, 255, 255), 2.4f * f);
            Pen dark(Color(46, 40, 44, 56), 1.0f * f);
            g.DrawLine(&light, P(xt, 34), P(xb, 121));
            g.DrawLine(&dark, P(xt + 1.8f, 34), P(xb + 1.5f, 121));
        }
        g.ResetClip();
        Pen edge(Color(170, 255, 255, 255), 1.6f * f);
        g.DrawPath(&edge, &body);
        if (full) {
            paper({P(38, 30), P(46, 10), P(66, 16), P(70, 30)}, 255);
            paper({P(60, 30), P(74, 6), P(94, 14), P(90, 30)}, 255);
        }
        GraphicsPath rim;
        RectF rr(16 * f, 23 * f, 96 * f, 12 * f);
        float d = 12 * f;
        rim.AddArc(rr.X, rr.Y, d, d, 180, 90);
        rim.AddArc(rr.X + rr.Width - d, rr.Y, d, d, 270, 90);
        rim.AddArc(rr.X + rr.Width - d, rr.Y + rr.Height - d, d, d, 0, 90);
        rim.AddArc(rr.X, rr.Y + rr.Height - d, d, d, 90, 90);
        rim.CloseFigure();
        LinearGradientBrush rb(P(0, 23), P(0, 35), Color(250, 252, 252, 253),
                               Color(240, 196, 201, 212));
        g.FillPath(&rb, &rim);
        Pen rimEdge(Color(130, 110, 116, 128), 1.0f * f);
        g.DrawPath(&rimEdge, &rim);
    }
    Rect all(0, 0, n, n);
    BitmapData bd;
    if (bmp.LockBits(&all, ImageLockModeRead, PixelFormat32bppPARGB, &bd) == Ok) {
        ic.px.resize((size_t)n * n * 4);
        for (int y = 0; y < n; y++) {
            memcpy(&ic.px[(size_t)y * n * 4], (uint8_t*)bd.Scan0 + (size_t)y * bd.Stride,
                   (size_t)n * 4);
        }
        bmp.UnlockBits(&bd);
        ic.w = ic.h = n;
        ic.failed = false;
    }
    return ic;
}

////////////////////////////////////////////////////////////////////////////////
// Dock state

const ULONG_PTR kKeyTag = 0x4D544B31;  // Marks the keys sent from here.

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
    UIElement::DragStarting_revoker noDrag;
    double dragX = 0;  // Part of dx: shown away from its own slot (DragLayout).
    bool present = false;
    bool inDock = false;
    bool oddIcon = false;
    std::wstring hdFor;  // App id whose HD icon is shown.
    winrt::weak_ref<Controls::Image> hdImg;  // The taskbar icon we replaced.
    bool hdStale = false;  // Windows' own icon for this app isn't known yet.
};

enum class DragStage { None, Follow, Focus, Move, Settle };

struct DockCtx {
    HWND hwnd = nullptr;
    double created = 0;

    winrt::weak_ref<FrameworkElement> frame, rootGrid, repeater, tray;
    winrt::weak_ref<Shapes::Rectangle> bgFill;

    Controls::Canvas canvas{nullptr};
    Controls::Border dockGlass{nullptr}, dockSheen{nullptr};
    Controls::Border trayGlass{nullptr}, traySheen{nullptr};
    Controls::Canvas pills{nullptr};  // A glass button behind each icon.
    Shapes::Rectangle separator{nullptr};
    // Trash at the end of the dock.
    Controls::Image trash{nullptr};
    Shapes::Rectangle trashSep{nullptr};
    Media::Imaging::WriteableBitmap trashBmp[2]{nullptr, nullptr};
    int trashFull = -1;
    ULONGLONG trashCheck = 0;
    double trashX = 0, trashHalf = 0, trashPress = 1, trashPressTarget = 1;
    bool trashShown = false, trashDown = false;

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
    // An icon being dragged to a new place: the dock holds still meanwhile.
    bool btnDown = false, dragging = false;
    POINT btnAt{};
    // The dock's own icon dragging (see DragLayout).
    DragStage dragStage = DragStage::None;
    std::wstring dragId;
    std::vector<std::wstring> dragOrder;       // The order shown.
    std::map<std::wstring, double> dragPos;    // Where each icon is shown.
    double dragGrab = 0, dragSince = 0, dragFocusAt = 0;
    int dragSentAt = -1;  // Slot the icon had when the last move key was sent.
    HWND dragFront = nullptr;  // Window in front before the press.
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
// Never destroyed: at Explorer's exit its XAML objects must not be released
// off the UI thread. Wh_ModUninit empties it (DestroyAllDocks).
[[clang::no_destroy]] std::vector<std::unique_ptr<DockCtx>> g_ctxs;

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

// Puts one property back to what it was before the mod changed it.
void RestoreOne(DockCtx* c, DependencyObject const& obj, DependencyProperty const& dp) {
    void* key = winrt::get_abi(obj);
    for (auto& s : c->saved) {
        if (s.objKey != key || s.dp != dp || !s.obj.get()) {
            continue;
        }
        try {
            if (!s.original || s.original == DependencyProperty::UnsetValue()) {
                obj.ClearValue(dp);
            } else {
                obj.SetValue(dp, s.original);
            }
        } catch (...) {
        }
        return;
    }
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
        // Clear glass: a smoky dark tint, the desktop still shows through
        // and the bright rim and sheen keep it glossy.
        Media::AcrylicBrush b;
        b.BackgroundSource(Media::AcrylicBackgroundSource::HostBackdrop);
        double tint = 0.30 + g_s.glassTint * 0.5, lum = 0.06;
        const GlassTone p = GlassPalette(light, false);
        wu::Color c{0xFF, p.r, p.g, p.b};
        if (g_widgetStyle == 2) {
            tint = light ? 0.30 : 0.16;
            lum = light ? 0.30 : 0.10;
        } else if (g_widgetStyle == 1 || g_widgetStyle == 3) {
            tint = p.a / 255.0 * 0.8;  // Dark and Tinted: see-through glass, not a flat panel.
            lum = 0.32;
        } else if (light) {
            tint = p.a / 255.0 * 0.85;
            lum = 0.45;
        }
        // Golden Gate's glass is more opaque; Sequoia's Dock is frosted, not clear.
        if (g_widgetStyle != 2 && (g_macStyle == 0 || g_macStyle == 2)) {
            tint = std::max(tint, g_macStyle == 0 ? 0.8 : 0.78);
            lum = std::max(lum, 0.75);
        }
        // The Liquid Glass slider (Clear to Tinted): past the default 20% it thickens every look.
        if (g_s.glassTint > 0.2) {
            const double k = (g_s.glassTint - 0.2) / 0.8;
            tint += (0.95 - tint) * k;
            lum += (0.8 - lum) * k;
        }
        b.TintColor(c);
        b.TintOpacity(tint);
        b.TintLuminosityOpacity(winrt::box_value(lum).as<wf::IReference<double>>());
        c.A = light ? 0xB4 : 0x80;
        b.FallbackColor(c);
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

// A small glass button, like File Explorer's toolbar buttons: light fill, the
// edge bright in two opposite corners.
Controls::Border MakePill() {
    Media::LinearGradientBrush rim;
    rim.StartPoint({0, 0});
    rim.EndPoint({1, 1});
    rim.GradientStops().Append(Stop({0x80, 0xFF, 0xFF, 0xFF}, 0));
    rim.GradientStops().Append(Stop({0x30, 0xFF, 0xFF, 0xFF}, 0.55));
    rim.GradientStops().Append(Stop({0x80, 0xFF, 0xFF, 0xFF}, 1));
    Controls::Border p;
    p.Background(Media::SolidColorBrush({0x25, 0xFF, 0xFF, 0xFF}));
    p.BorderBrush(rim);
    p.BorderThickness({1, 1, 1, 1});
    return p;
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
    if (g_macStyle == 3) {
        return Media::SolidColorBrush(wu::Color{0xFF, 0x6C, 0xC8, 0xFF});  // Leopard's blue lights.
    }
    return Media::SolidColorBrush(c->light ? wu::Color{0xFF, 0x3A, 0x3A, 0x3C}
                                           : wu::Color{0xFF, 0xE5, 0xE5, 0xEA});
}

void ApplyMaterials(DockCtx* c) {
    // Sequoia's Dock is plain frosted glass, without the Liquid Glass shine.
    bool sheen = g_s.specularRim && g_s.material != DockMaterial::Solid && g_macStyle != 2;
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
    if (c->trashSep) {
        c->trashSep.Fill(Media::SolidColorBrush(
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
        // The taskbar starts its own drag from code; calling it off leaves the
        // pointer to ours (see DragLayout).
        if (!st.noDrag) {
            st.noDrag = item.DragStarting(
                winrt::auto_revoke, [](UIElement const&, DragStartingEventArgs const& e) {
                    e.Cancel(true);
                });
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
    // The taskbar reuses its buttons. What it put there itself is this app's
    // own icon: remember it as the one to go back to. Our picture of the app
    // that used the button before is never left (or brought back) on it.
    auto src = img.Source();
    auto it = c->hdBitmaps.find(aumid);
    if (it != c->hdBitmaps.end() && it->second && st.hdFor == aumid && src == it->second) {
        return;
    }
    bool ours = false;
    for (auto const& [id, b] : c->hdBitmaps) {
        if (b && src == b) {
            ours = true;
            break;
        }
    }
    auto setOriginal = [&](wf::IInspectable const& v) {
        for (auto& s : c->saved) {
            if (s.objKey == winrt::get_abi(img.as<DependencyObject>()) &&
                s.dp == Controls::Image::SourceProperty() && s.obj.get()) {
                s.original = v;
                break;
            }
        }
    };
    if (src && !ours) {
        setOriginal(src);
        st.hdStale = false;
    } else if (ours && !st.hdFor.empty() && st.hdFor != aumid) {
        setOriginal(nullptr);
        st.hdStale = true;
    }
    auto restoreOwn = [&] {
        if (ours) {
            // Empty for a moment if its own icon isn't known: better than
            // another app's.
            RestoreOne(c, img, Controls::Image::SourceProperty());
        }
        st.hdFor.clear();
        st.hdImg = winrt::make_weak(img);
    };
    Media::Imaging::WriteableBitmap bmp{nullptr};
    if (it != c->hdBitmaps.end()) {
        bmp = it->second;
    } else {
        auto ic = RequestHdIcon(aumid);
        if (!ic) {
            restoreOwn();
            return;  // Still loading.
        }
        if (!ic->failed && ic->w > 0) {
            bmp = MakeHdBitmap(*ic);
        }
        c->hdBitmaps.emplace(aumid, bmp);
        DiagLog(L"HD icon %s: %dx%d", aumid.c_str(), ic->w, ic->h);
    }
    if (!bmp) {
        // The shell may not have been ready (right after sign-in): ask again
        // a few times.
        struct Retry {
            int n = 0;
            ULONGLONG at = 0;
        };
        [[clang::no_destroy]] static std::map<std::wstring, Retry> retry;
        Retry& r = retry[aumid];
        const ULONGLONG now = GetTickCount64();
        if (!r.at) {
            r.at = now;
        }
        if (r.n < 6 && now - r.at > 3000) {
            r.n++;
            r.at = now;
            c->hdBitmaps.erase(aumid);
            std::lock_guard<std::mutex> lock(g_iconLock);
            g_iconCache.erase(aumid);
        }
        // Nothing of its own at all: Windows' plain program icon.
        if (st.hdStale) {
            WCHAR sys[MAX_PATH] = L"";
            GetSystemDirectoryW(sys, MAX_PATH);
            const std::wstring plain = std::wstring(sys) + L"\\rundll32.exe";
            auto pb = c->hdBitmaps.find(plain);
            if (pb == c->hdBitmaps.end()) {
                auto pi = RequestHdIcon(plain);
                if (pi && !pi->failed && pi->w > 0) {
                    pb = c->hdBitmaps.emplace(plain, MakeHdBitmap(*pi)).first;
                }
            }
            if (pb != c->hdBitmaps.end() && pb->second) {
                if (src != pb->second) {
                    SetSaved(c, img, Controls::Image::SourceProperty(), pb->second);
                }
                st.hdFor = aumid;
                st.hdImg = winrt::make_weak(img);
                return;
            }
        }
        restoreOwn();
        return;
    }
    if (src != bmp) {
        SetSaved(c, img, Controls::Image::SourceProperty(), bmp);
    }
    st.hdFor = aumid;
    st.hdImg = winrt::make_weak(img);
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
        // No Windows mark in the dock: the Apple menu bar logo has its place.
        if (cls == L"Taskbar.ExperienceToggleButton" &&
            Automation::AutomationProperties::GetAutomationId(child) == L"StartButton") {
            HideExtra(c, child);
            continue;
        }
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

bool OverTrash(DockCtx* c) {
    return c->trashShown && std::fabs(c->mouseX - c->trashX) <= c->trashHalf;
}

////////////////////////////////////////////////////////////////////////////////
// Background worker: one thread for slow work off the UI threads (opening the
// Recycle Bin, Now Playing), started in Wh_ModInit and joined in
// Wh_ModUninit, so no mod code runs after unload. It also watches the Recycle
// Bin for changes, so the dock's trash icon needs no polling.

const wchar_t kBgClass[] = L"WindhawkMacTahoeBg";
const UINT kWmBgTask = WM_APP + 70, kWmBgTrash = WM_APP + 71;

struct BgWorker {
    ModThread thread;
    std::mutex lock;
    std::deque<std::function<void()>> tasks;
    std::atomic<HWND> hwnd{nullptr};
};
[[clang::no_destroy]] BgWorker g_bg;
std::atomic<int> g_trashFull{-1};  // -1 unknown, 0 empty, 1 full.

// Runs f on the worker. Returns false if the worker isn't running.
bool BgPost(std::function<void()> f) {
    HWND h = g_bg.hwnd;
    if (!h) {
        return false;
    }
    {
        std::lock_guard<std::mutex> lock(g_bg.lock);
        g_bg.tasks.push_back(std::move(f));
    }
    PostMessageW(h, kWmBgTask, 0, 0);
    return true;
}

void BgQueryTrash() {
    SHQUERYRBINFO q{sizeof(q)};
    g_trashFull = SUCCEEDED(SHQueryRecycleBinW(nullptr, &q)) && q.i64NumItems > 0 ? 1 : 0;
}

LRESULT CALLBACK BgWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case kWmBgTask: {
            std::deque<std::function<void()>> tasks;
            {
                std::lock_guard<std::mutex> lock(g_bg.lock);
                tasks.swap(g_bg.tasks);
            }
            for (auto& t : tasks) {
                try {
                    t();
                } catch (...) {
                }
            }
            return 0;
        }
        case kWmBgTrash:
            SetTimer(hwnd, 1, 700, nullptr);  // Changes come in bursts.
            return 0;
        case WM_TIMER:
            KillTimer(hwnd, 1);
            BgQueryTrash();
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void BgThreadProc(HANDLE ready) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = BgWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = kBgClass;
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowExW(0, kBgClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr,
                                g_hInst, nullptr);
    g_bg.hwnd = hwnd;
    SetEvent(ready);  // Tasks can be posted from now on (they wait in the queue).
    PIDLIST_ABSOLUTE bin = nullptr;
    ULONG reg = 0;
    if (hwnd && SUCCEEDED(SHGetSpecialFolderLocation(nullptr, CSIDL_BITBUCKET, &bin)) && bin) {
        SHChangeNotifyEntry e{bin, TRUE};
        reg = SHChangeNotifyRegister(hwnd, SHCNRF_ShellLevel | SHCNRF_InterruptLevel,
                                     SHCNE_ALLEVENTS, kWmBgTrash, 1, &e);
    }
    BgQueryTrash();
    if (hwnd) {
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            DispatchMessageW(&msg);
        }
    }
    g_bg.hwnd = nullptr;
    if (reg) {
        SHChangeNotifyDeregister(reg);
    }
    CoTaskMemFree(bin);
    {
        std::lock_guard<std::mutex> lock(g_bg.lock);
        g_bg.tasks.clear();
    }
    UnregisterClassW(kBgClass, g_hInst);
    winrt::uninit_apartment();
}

void StartBgWorker() {
    if (g_bg.thread.joinable()) {
        return;
    }
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_bg.thread.start([ready] { BgThreadProc(ready); });
    if (ready) {
        // Set right after the window is made, before any slow work.
        WaitForSingleObject(ready, INFINITE);
        CloseHandle(ready);
    }
}

void StopBgWorker() {
    if (!g_bg.thread.joinable()) {
        return;
    }
    if (HWND h = g_bg.hwnd) {
        PostMessageW(h, WM_CLOSE, 0, 0);
    }
    g_bg.thread.join();
}

void OpenRecycleBin() {
    auto open = [] {
        OpenFinder(L"trash", L"shell:RecycleBinFolder");
    };
    if (!BgPost(open)) {
        open();
    }
}

// Shows the empty or the full trash.
void UpdateTrashIcon(DockCtx* c, bool force) {
    if (!c->trash) {
        return;
    }
    ULONGLONG now = GetTickCount64();
    if (!force && now - c->trashCheck < 3000) {
        return;
    }
    c->trashCheck = now;
    int full = g_trashFull == 1 ? 1 : 0;  // Kept current by the worker.
    if (full == c->trashFull) {
        return;
    }
    c->trashFull = full;
    if (!c->trashBmp[full]) {
        c->trashBmp[full] = MakeHdBitmap(MakeTrashIcon(full));
    }
    c->trash.Source(c->trashBmp[full]);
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
            } else if (OverTrash(c)) {
                c->trashDown = true;
                if (g_s.clickEffect) {
                    c->trashPressTarget = 0.86;
                }
                changed = true;
            }
        }
    } else if (!down && c->mouseDown && c->trashDown) {
        c->trashDown = false;
        c->trashPressTarget = 1;
        if (c->hovering && !HitItem(c, c->mouseX) && OverTrash(c)) {
            OpenRecycleBin();
        }
        changed = true;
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

void SendKeyChord(std::initializer_list<WORD> keys) {
    std::vector<INPUT> in;
    auto add = [&](WORD vk, DWORD flags) {
        INPUT i{};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = vk;
        i.ki.wScan = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
        i.ki.dwFlags = flags | (vk == VK_LEFT || vk == VK_RIGHT || vk == VK_LWIN
                                    ? KEYEVENTF_EXTENDEDKEY : 0);
        i.ki.dwExtraInfo = kKeyTag;
        in.push_back(i);
    };
    for (WORD k : keys) {
        add(k, 0);
    }
    for (auto k = std::rbegin(keys); k != std::rend(keys); ++k) {
        add(*k, KEYEVENTF_KEYUP);
    }
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

// The dock drags icons itself: Windows' own dragging ignores the drop when
// Explorer runs elevated, and doesn't know where the dock draws the icons. Windows
// is told with its keyboard shortcut (Win+T, then Alt+Shift+Left/Right), so the
// new order is kept as usual.
// Sets every app's dragX for this frame. `slot` gives the place of an app in
// the shown row; `x` is the cursor in canvas coordinates. Windows is only
// asked to move the icon after the drop; until it has, the icons are drawn
// where they will end up.
template <typename Slot>
void DragLayout(DockCtx* c, std::vector<ItemState*> const& apps, Slot slot, double x,
                bool down, double now, double dt) {
    for (auto* s : apps) {
        s->dragX = 0;
    }
    if (c->dragStage == DragStage::None) {
        return;
    }
    std::vector<std::wstring> ids;
    for (auto* s : apps) {
        auto item = s->item.get();
        ids.emplace_back(
            item ? std::wstring(Automation::AutomationProperties::GetAutomationId(item)) : L"");
    }
    auto indexOf = [](std::vector<std::wstring> const& v, std::wstring const& id) {
        return (int)(std::find(v.begin(), v.end(), id) - v.begin());
    };
    const int n = (int)ids.size();
    auto enter = [&](DragStage stage) {
        c->dragStage = stage;
        c->dragSince = now;
    };
    // Give the keyboard back and show what Windows really has.
    auto finish = [&] {
        if (GetForegroundWindow() == c->hwnd) {
            HWND w = c->dragFront;
            SetForegroundWindow(IsWindow(w) && IsWindowVisible(w) && !IsIconic(w)
                                    ? w : GetShellWindow());
        }
        c->dragOrder = ids;
        enter(DragStage::Settle);
    };

    if (c->dragOrder.size() != ids.size() ||
        !std::is_permutation(ids.begin(), ids.end(), c->dragOrder.begin())) {
        finish();  // An app came or went meanwhile.
    }
    const int real = indexOf(ids, c->dragId);
    const int want = indexOf(c->dragOrder, c->dragId);
    if (c->dragStage != DragStage::Settle && (real >= n || want >= n)) {
        finish();
    }

    switch (c->dragStage) {
        case DragStage::Follow: {
            const double at = ClampD(x - c->dragGrab, slot(0), slot(n - 1));
            c->dragPos[c->dragId] = at;
            int to = want;
            for (int i = 0; i < n; i++) {
                if (std::fabs(at - slot(i)) < std::fabs(at - slot(to))) {
                    to = i;
                }
            }
            if (to != want) {
                c->dragOrder.erase(c->dragOrder.begin() + want);
                c->dragOrder.insert(c->dragOrder.begin() + to, c->dragId);
            }
            if (!down) {
                if (to == real) {
                    finish();
                } else {
                    SendKeyChord({VK_LWIN, 'T'});
                    enter(DragStage::Focus);
                }
            }
            break;
        }
        case DragStage::Focus:
            if (GetForegroundWindow() == c->hwnd && now - c->dragSince > 0.06) {
                c->dragSentAt = -1;
                c->dragFocusAt = now;
                enter(DragStage::Move);
            } else if (now - c->dragSince > 0.8) {
                finish();
            }
            break;
        case DragStage::Move: {
            // The keys go to the window in front: only ever to the taskbar.
            if (real == want || GetForegroundWindow() != c->hwnd ||
                now - c->dragSince > 0.8) {
                finish();
                break;
            }
            if (real == c->dragSentAt) {
                break;  // Windows is still at it.
            }
            for (int vk : {VK_SHIFT, VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN}) {
                if (GetAsyncKeyState(vk) & 0x8000) {
                    return;
                }
            }
            auto button = apps[real]->item.get().try_as<Controls::Control>();
            if (!button) {
                finish();
                break;
            }
            // Win+T sets the focus to the first icon a little later, so ours has
            // to have stayed for a moment: the keys move whatever has it.
            auto focused = Input::FocusManager::GetFocusedElement(button.XamlRoot());
            if (!focused || focused != button.as<wf::IInspectable>()) {
                button.Focus(FocusState::Keyboard);
                c->dragFocusAt = now;
                break;
            }
            if (now - c->dragFocusAt < 0.1) {
                break;
            }
            SendKeyChord({VK_MENU, VK_SHIFT, (WORD)(want > real ? VK_RIGHT : VK_LEFT)});
            c->dragSentAt = real;
            c->dragSince = now;
            break;
        }
        default:
            break;
    }

    bool still = true;
    for (int i = 0; i < n; i++) {
        const double target = slot(indexOf(c->dragOrder, ids[i]));
        double& pos = c->dragPos.try_emplace(ids[i], slot(i)).first->second;
        if (c->dragStage != DragStage::Follow || ids[i] != c->dragId) {
            pos += (target - pos) * Smooth(18.0, dt);
            if (std::fabs(target - pos) < 0.3) {
                pos = target;
            } else {
                still = false;
            }
        }
        apps[i]->dragX = pos - slot(i);
    }
    if (c->dragStage == DragStage::Settle && still) {
        c->dragStage = DragStage::None;
        c->dragPos.clear();
    }
}

// Starts dragging the icon that was pressed (at x), if it can be told apart.
void BeginIconDrag(DockCtx* c, std::vector<ItemState*> const& apps, double x) {
    auto pressed = c->items.find(c->pressKey);
    ItemState* hit = pressed == c->items.end() ? nullptr : &pressed->second;
    WCHAR cls[32] = L"";
    GetClassNameW(c->hwnd, cls, ARRAYSIZE(cls));
    if (!hit || hit->kind != ItemKind::App || c->dragStage != DragStage::None ||
        wcscmp(cls, L"Shell_TrayWnd") != 0) {
        return;
    }
    std::vector<std::wstring> ids;
    std::wstring id;
    for (auto* s : apps) {
        auto item = s->item.get();
        std::wstring v(item ? Automation::AutomationProperties::GetAutomationId(item)
                            : winrt::hstring());
        if (v.empty() || std::find(ids.begin(), ids.end(), v) != ids.end()) {
            return;
        }
        if (s == hit) {
            id = v;
        }
        ids.push_back(std::move(v));
    }
    if (id.empty()) {
        return;
    }
    hit->pressTarget = 1;
    c->pressKey = nullptr;
    c->dragId = id;
    c->dragOrder = std::move(ids);
    c->dragPos.clear();
    c->dragGrab = x - (hit->center + hit->dx);
    c->dragStage = DragStage::Follow;
}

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
                // A slot left empty by an icon being dragged to a new place
                // doesn't split the dock; real groups are much farther apart.
                if (s->left - (prev->left + prev->width) >
                    std::max(24.0, prev->width * 1.6)) {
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
        c->pills.Visibility(Visibility::Collapsed);
        c->separator.Visibility(Visibility::Collapsed);
        if (c->trash) {
            c->trash.Visibility(Visibility::Collapsed);
            c->trashSep.Visibility(Visibility::Collapsed);
        }
        c->trashShown = false;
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
                              3 + g_s.iconOffsetY;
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

    // Trash at the far end past a separator, like macOS.
    const bool trashOn = c->trash != nullptr;
    const double trashC = last->center + S * 1.5;
    const double endC = trashOn ? trashC : last->center;
    c->restL = cc + (first->center - cc) * grow - S2 / 2 - g_s.padX;
    c->restR = cc + (endC - cc) * grow + S2 / 2 + g_s.padX;

    // A hidden tray stays hidden: Windows rebuilds or re-shows it (new tray
    // icons, theme or DPI changes), so check it on every pass.
    if (g_s.tray == TrayStyle::Hidden) {
        auto tr = c->tray.get();
        if (!tr) {
            tr = FindByClass(root, L"SystemTray.SystemTrayFrame");
            c->tray = winrt::make_weak(tr);
        }
        if (tr && (tr.Opacity() != 0.0 || tr.IsHitTestVisible())) {
            tr.Opacity(0.0);
            tr.IsHitTestVisible(false);
        }
    }
    // Centered on the screen like the macOS Dock, clear of the tray.
    double shift = 0.0;
    if (g_s.centerDock) {
        // The glass is drawn around the first and last icon centers, so
        // center those (button widths differ: Start is wider than apps).
        const double midC =
            cc + ((first->center + endC) / 2 - cc) * grow;
        shift = root.ActualWidth() / 2 - midC;
        double limitR = root.ActualWidth() - 8;
        // A hidden tray still takes its space but shows nothing: ignore it.
        auto tray = g_s.tray == TrayStyle::Hidden ? nullptr : c->tray.get();
        if (tray && tray.ActualWidth() > 0) {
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

    // Dragging an icon (button held and moved): no magnification, so the
    // icons stand where Windows places them and the drop lands right.
    {
        std::vector<ItemState*> apps;
        for (auto* s : cluster) {
            if (s->kind == ItemKind::App) {
                apps.push_back(s);
            }
        }
        int vk = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
        bool down = (GetAsyncKeyState(vk) & 0x8000) != 0;
        POINT pt{};
        GetCursorPos(&pt);
        if (down && !c->btnDown) {
            c->btnAt = pt;
            c->dragging = false;
            HWND front = GetForegroundWindow();
            if (front != c->hwnd) {
                c->dragFront = front;
            }
        } else if (down && c->hovering && !c->dragging &&
                   (std::abs(pt.x - c->btnAt.x) > GetSystemMetrics(SM_CXDRAG) * 2 ||
                    std::abs(pt.y - c->btnAt.y) > GetSystemMetrics(SM_CYDRAG) * 2)) {
            c->dragging = true;
            BeginIconDrag(c, apps, c->mouseX - (pt.x - c->btnAt.x) / DpiOf(c));
        } else if (!down && c->dragging) {
            c->dragging = false;
            animating = true;
        }
        c->btnDown = down;
        DragLayout(
            c, apps,
            [&](int i) { return cc + (apps[i]->center - cc) * grow + c->shift; },
            (pt.x - IslandOrigin(c).x) / DpiOf(c) - rootPos.X, down, now, dt);
        if (c->dragging || c->dragStage != DragStage::None) {
            animating = true;
        }
    }
    // Hover intensity.
    double target = c->hovering && !c->dragging && c->dragStage == DragStage::None &&
                            M > 1.001 ? 1.0 : 0.0;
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
        if (s->kind != ItemKind::App) {
            s->dragX = 0;
        }
        s->dx = (baseCenter - s->center) + a * (M - 1) * k * BellIntegral(u, R) + s->dragX;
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

    double trashVis = 0, trashMag = 1;
    if (trashOn) {
        const double base = cc + (trashC - cc) * grow + c->shift;
        const double u = base - mx;
        trashMag = 1 + a * (M - 1) * Bell(u, R);
        trashVis = base + a * (M - 1) * k * BellIntegral(u, R);
        c->trashPress += (c->trashPressTarget - c->trashPress) * Smooth(30.0 * speed, dt);
        if (std::fabs(c->trashPress - c->trashPressTarget) < 0.002) {
            c->trashPress = c->trashPressTarget;
        } else {
            animating = true;
        }
        const double sz = I * b * trashMag * c->trashPress;
        c->trash.Visibility(Visibility::Visible);
        SetCanvasRect(c->trash, trashVis - sz / 2, iconBottom - sz, sz, sz);
        c->trashX = trashVis;
        c->trashHalf = S2 / 2 + I * b * (trashMag - 1) / 2;
        c->trashShown = true;
    }

    // Dock body.
    c->dockL = first->center + first->dx - first->dragX - first->half - g_s.padX;
    c->dockR = trashOn ? trashVis + c->trashHalf + g_s.padX
                       : last->center + last->dx - last->dragX + last->half + g_s.padX;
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
        g_s.cornerRadius > 0 ? g_s.cornerRadius : std::round(dockH * 0.36 * StyleRound());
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

    // Glass buttons behind the icons; they grow and bounce with them.
    c->pills.Visibility(Visibility::Visible);
    uint32_t pill = 0;
    const double pillPad = std::max(1.0, g_s.padTop - 2);
    auto placePill = [&](double center, double half, double h, double bounceY) {
        if (pill == c->pills.Children().Size()) {
            c->pills.Children().Append(MakePill());
        }
        auto p = c->pills.Children().GetAt(pill++).as<Controls::Border>();
        const double w = 2 * half - 4;
        const double top = iconBottom - h - pillPad, height = c->dockB - 3 - top;
        p.Visibility(Visibility::Visible);
        SetCanvasRect(p, center - w / 2, top - bounceY, w, height);
        SetCorner(p, std::min(w, height) * 0.36);
    };
    for (auto* s : cluster) {
        if (!s->oddIcon) {
            placePill(s->center + s->dx, s->half, s->iconH * b * s->scale, s->bounceY);
        }
    }
    if (trashOn) {
        placePill(trashVis, c->trashHalf, I * b * trashMag, 0);
    }
    for (; pill < c->pills.Children().Size(); pill++) {
        c->pills.Children().GetAt(pill).Visibility(Visibility::Collapsed);
    }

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
    if (trashOn && c->trashSep) {
        double x1 = last->center + last->dx - last->dragX + last->iconW * b * last->scale / 2;
        double x2 = trashVis - I * b * trashMag / 2;
        double sh = dockH * 0.56;
        c->trashSep.Visibility(Visibility::Visible);
        SetCanvasRect(c->trashSep, std::round((x1 + x2) / 2), c->dockT + (dockH - sh) / 2, 1, sh);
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
                // Our capsule replaces Windows' own name box: never show both.
                if (Controls::ToolTipService::GetToolTip(item)) {
                    Controls::ToolTipService::SetToolTip(item, nullptr);
                }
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
        } else if (trashOn && OverTrash(c) && !c->trashDown) {
            double dpi = DpiOf(c);
            EnsureLabelWindow(c);
            std::wstring name = Tr(L"Trash", L"Sampah");
            if (name != c->labelText || !c->labelBmp) {
                RenderLabel(c, name, dpi);
            }
            POINT origin = IslandOrigin(c);
            double topY = iconBottom - iconH * b * trashMag;
            double rise = (1 - c->labelAlpha) * 4;
            c->labelX = origin.x + (rootPos.X + trashVis) * dpi;
            c->labelY = origin.y + (rootPos.Y + topY - 2 + rise) * dpi;
            labelTarget = 1;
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
    c->pills = nullptr;
    c->separator = nullptr;
    c->trash = nullptr;
    c->trashSep = nullptr;
    c->trashBmp[0] = nullptr;
    c->trashBmp[1] = nullptr;
    c->trashFull = -1;
    c->trashShown = false;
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

    c->pills = Controls::Canvas();
    c->canvas.Children().Append(c->pills);
    c->separator = Shapes::Rectangle();
    c->separator.RadiusX(0.5);
    c->separator.RadiusY(0.5);
    c->separator.Visibility(Visibility::Collapsed);
    c->canvas.Children().Append(c->separator);
    if (g_s.trash) {
        c->trashSep = Shapes::Rectangle();
        c->trashSep.RadiusX(0.5);
        c->trashSep.RadiusY(0.5);
        c->trashSep.Visibility(Visibility::Collapsed);
        c->canvas.Children().Append(c->trashSep);
        c->trash = Controls::Image();
        c->trash.Stretch(Media::Stretch::Uniform);
        c->trash.IsHitTestVisible(false);
        c->trash.Visibility(Visibility::Collapsed);
        c->canvas.Children().Append(c->trash);
        UpdateTrashIcon(c, true);
    }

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
                UpdateTrashIcon(c, false);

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

// Mod storage is shared by all users of the computer: values about the
// user's own session or taskbar get the user's SID in their name.
std::wstring UserValueName(PCWSTR base) {
    static const std::wstring sid = [] {
        std::wstring r;
        HANDLE token = nullptr;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
            return r;
        }
        BYTE buf[256];
        DWORD len = 0;
        if (GetTokenInformation(token, TokenUser, buf, sizeof(buf), &len)) {
            LPWSTR str = nullptr;
            if (ConvertSidToStringSidW(((TOKEN_USER*)buf)->User.Sid, &str)) {
                r = str;
                LocalFree(str);
            }
        }
        CloseHandle(token);
        return r;
    }();
    return std::wstring(base) + L"_" + sid;
}
// The dock may already be hidden when it should stay visible (mod loaded with
// auto-hide on, or the setting just turned on): show it once.
std::atomic<bool> g_dockUnhidePending{true};

// With auto-hide on, apps use the full screen; these keep the dock itself on
// screen anyway, floating over them like the macOS Dock.
// An app window is in use (not the desktop, the taskbar or our own windows).
// Cloaked windows are not on screen (hidden shell hosts such as the touch
// keyboard's, or apps on another virtual desktop).
bool IsCloaked(HWND w) {
    using Fn = HRESULT(WINAPI*)(HWND, DWORD, PVOID, DWORD);
    static Fn fn = [] {
        HMODULE m = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        return m ? (Fn)GetProcAddress(m, "DwmGetWindowAttribute") : nullptr;
    }();
    DWORD cloaked = 0;
    return fn && SUCCEEDED(fn(w, 14 /* DWMWA_CLOAKED */, &cloaked, sizeof(cloaked))) &&
           cloaked;
}

bool AppInUse() {
    HWND fg = GetForegroundWindow();
    if (!fg || IsIconic(fg) || !IsWindowVisible(fg) || IsCloaked(fg)) {
        return false;
    }
    RECT r;
    if (!GetWindowRect(fg, &r) || r.right - r.left < 8 || r.bottom - r.top < 8) {
        return false;
    }
    WCHAR cls[64] = L"";
    GetClassNameW(fg, cls, ARRAYSIZE(cls));
    // Shell surfaces: the desktop, the taskbar and its flyouts, the touch
    // keyboard and other shell hosts (CoreWindow; Store apps show up as
    // ApplicationFrameWindow instead), and our own windows.
    static PCWSTR const kShell[] = {
        L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow", L"XamlExplorerHostIslandWindow",
        L"ApplicationManager_DesktopShellWindow", L"TopLevelWindowForOverflowXamlIsland",
        L"NotifyIconOverflowWindow",
        L"WindhawkMacTahoeDesktopClock", L"WindhawkMacTahoeDesktopWidget",
        L"WindhawkMacTahoeDockLabel", L"WindhawkMacTahoeSpotlight", L"WindhawkMacTahoePopover", L"WindhawkMacTahoeShot",
        L"WindhawkMacTahoeNotch", L"#32768",
    };
    for (PCWSTR c : kShell) {
        if (wcscmp(cls, c) == 0) {
            return false;
        }
    }
    return true;
}

bool KeepDockShown() {
    if (!g_s.autoHide || !g_s.keepVisible || g_unloading) {
        return false;
    }
    return !g_s.hideWithApps || !AppInUse();
}

using TrayUI__Hide_t = void(WINAPI*)(void* pThis);
TrayUI__Hide_t TrayUI__Hide_Original;
// The primary taskbar's objects, seen as the taskbar hides and shows itself:
// used to slide the dock in or out on the taskbar's own thread.
std::atomic<void*> g_trayUI{nullptr}, g_trayUIHost{nullptr};
void WINAPI TrayUI__Hide_Hook(void* pThis) {
    g_trayUI = pThis;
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

using TrayUI_Unhide_t = void(WINAPI*)(void* pThis, int trayUnhideFlags, int unhideRequest);
TrayUI_Unhide_t TrayUI_Unhide_Original;
void WINAPI TrayUI_Unhide_Hook(void* pThis, int trayUnhideFlags, int unhideRequest) {
    g_trayUIHost = pThis;
    TrayUI_Unhide_Original(pThis, trayUnhideFlags, unhideRequest);
}

// Slides the primary dock in (show) or out, on the taskbar's thread. False
// when the taskbar's objects haven't been seen yet.
bool SlideDock(HWND tray, bool show) {
    void* obj = show ? g_trayUIHost.load() : g_trayUI.load();
    if (!obj || (show ? !TrayUI_Unhide_Original : !TrayUI__Hide_Original)) {
        return false;
    }
    return RunFromWindowThread(
        tray,
        show ? (RunProc)[](void*) {
            if (void* p = g_trayUIHost.load()) {
                TrayUI_Unhide_Original(p, 0, 0);
            }
        }
             : (RunProc)[](void*) {
                   if (void* p = g_trayUI.load()) {
                       TrayUI__Hide_Original(p);
                   }
               },
        nullptr);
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
    // Back on the desktop after using an app: bring the dock back up.
    static bool appWasInUse = false;
    if (g_s.keepVisible && g_s.hideWithApps) {
        bool inUse = AppInUse();
        if (appWasInUse && !inUse) {
            g_dockUnhidePending = true;
        } else if (!appWasInUse && inUse) {
            // An app came up: slide the dock down unless the pointer is on it.
            if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
                RECT r;
                POINT pt;
                if (GetWindowRect(tray, &r) && GetCursorPos(&pt) && !PtInRect(&r, pt)) {
                    SlideDock(tray, false);
                }
            }
        }
        appWasInUse = inUse;
    }
    // Kept on while the mod runs (Windows can turn it off by itself, for
    // example when displays change); the setting turns this off.
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    if (!tray || !GetWindowThreadProcessId(tray, &pid) || pid != GetCurrentProcessId()) {
        return;
    }
    LPARAM state = (LPARAM)AppBarState(tray, ABM_GETSTATE, 0);
    if (!g_autoHideSet) {
        // Saved, so the user's state is put back even after an unclean exit
        // (see LoadSavedAutoHide).
        const std::wstring name = UserValueName(L"autoHidePrev");
        int saved = Wh_GetIntValue(name.c_str(), -1);
        g_autoHidePrev = saved >= 0 ? (LPARAM)saved : state;
        if (saved < 0) {
            Wh_SetIntValue(name.c_str(), (int)state);
        }
        g_autoHideSet = true;
    }
    if (!(state & ABS_AUTOHIDE)) {
        // Hiding is blocked by the hooks when the dock should stay visible.
        AppBarState(tray, ABM_SETSTATE, state | ABS_AUTOHIDE);
        DiagLog(L"Auto-hide turned on");
        g_dockUnhidePending = false;
    } else if (g_dockUnhidePending.exchange(false) && KeepDockShown()) {
        // Already auto-hide, the dock may be slid away: bring it up.
        if (SlideDock(tray, true)) {
            DiagLog(L"Dock shown");
        } else {
            g_dockUnhidePending = true;  // Once the taskbar has shown itself.
        }
    }
}

void RestoreAutoHide() {
    if (!g_autoHideSet) {
        return;
    }
    if (!(g_autoHidePrev & ABS_AUTOHIDE)) {
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid = 0;
        if (!tray || !GetWindowThreadProcessId(tray, &pid) || pid != GetCurrentProcessId()) {
            return;  // No taskbar yet: the saved state is kept for later.
        }
        AppBarState(tray, ABM_SETSTATE, g_autoHidePrev);
    }
    g_autoHideSet = false;
    Wh_DeleteValue(UserValueName(L"autoHidePrev").c_str());
}

// Left over from a run that ended without unloading (crash): with auto-hide
// turned off in the settings, put the user's state back. Called from the scan
// thread until the taskbar exists; true when there's nothing left to do.
bool LoadSavedAutoHide() {
    if (g_s.autoHide) {
        return true;
    }
    int saved = Wh_GetIntValue(UserValueName(L"autoHidePrev").c_str(), -1);
    if (saved < 0) {
        return true;
    }
    g_autoHidePrev = (LPARAM)saved;
    g_autoHideSet = true;
    RestoreAutoHide();
    return !g_autoHideSet;
}

DWORD WINAPI ScanThreadProc(LPVOID) {
    bool savedDone = false;
    do {
        ScanTaskbars();
        {
            std::lock_guard<std::mutex> lock(g_scanLock);
            if (!savedDone) {
                savedDone = LoadSavedAutoHide();
            }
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

// Like macOS, clicking the dock icon of the app in front leaves it there:
// the taskbar switches to it without the minimize (setting clickMinimizes).
using CTaskBand_SwitchTo_t = HRESULT(WINAPI*)(void* pThis, void* taskItem, BOOL noMinimize);
CTaskBand_SwitchTo_t CTaskBand_SwitchTo_Original;
HRESULT WINAPI CTaskBand_SwitchTo_Hook(void* pThis, void* taskItem, BOOL noMinimize) {
    if (!g_s.clickMinimizes && !g_unloading) {
        noMinimize = TRUE;
    }
    return CTaskBand_SwitchTo_Original(pThis, taskItem, noMinimize);
}

// The build text Windows paints in the corner of the desktop on Insider and
// evaluation builds ("Windows 11 ... Insider Preview / Build ..."): not drawn,
// as on a Mac. Only that text, and only on the desktop.
bool IsDesktopWatermark(HDC dc, PCWSTR text, int len) {
    if (!text || g_unloading) {
        return false;
    }
    std::wstring t = len < 0 ? std::wstring(text) : std::wstring(text, (size_t)len);
    const bool match = t.find(L"Insider Preview") != std::wstring::npos ||
                       t.find(L"Evaluation copy") != std::wstring::npos ||
                       (t.find(L"Build ") != std::wstring::npos &&
                        (t.find(L"release") != std::wstring::npos ||
                         t.find(L"ge_") != std::wstring::npos));
    if (!match) {
        return false;
    }
    HWND w = dc ? WindowFromDC(dc) : nullptr;
    if (!w) {
        return true;  // Painted into a memory bitmap for the desktop.
    }
    WCHAR cls[64] = L"";
    GetClassNameW(w, cls, ARRAYSIZE(cls));
    return wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
           wcscmp(cls, L"SHELLDLL_DefView") == 0;
}

using DrawTextW_t = decltype(&DrawTextW);
DrawTextW_t DrawTextW_Original;
int WINAPI DrawTextW_Hook(HDC dc, LPCWSTR text, int len, LPRECT rc, UINT fmt) {
    if (!(fmt & DT_CALCRECT) && IsDesktopWatermark(dc, text, len)) {
        return 1;
    }
    return DrawTextW_Original(dc, text, len, rc, fmt);
}

using DrawTextExW_t = decltype(&DrawTextExW);
DrawTextExW_t DrawTextExW_Original;
int WINAPI DrawTextExW_Hook(HDC dc, LPWSTR text, int len, LPRECT rc, UINT fmt,
                            LPDRAWTEXTPARAMS dtp) {
    if (!(fmt & DT_CALCRECT) && IsDesktopWatermark(dc, text, len)) {
        return 1;
    }
    return DrawTextExW_Original(dc, text, len, rc, fmt, dtp);
}

using ExtTextOutW_t = decltype(&ExtTextOutW);
ExtTextOutW_t ExtTextOutW_Original;
BOOL WINAPI ExtTextOutW_Hook(HDC dc, int x, int y, UINT opts, const RECT* rc, LPCWSTR text,
                             UINT len, const INT* dx) {
    if (!(opts & ETO_GLYPH_INDEX) && len > 12 && IsDesktopWatermark(dc, text, (int)len)) {
        return TRUE;
    }
    return ExtTextOutW_Original(dc, x, y, opts, rc, text, len, dx);
}

void HookDesktopWatermark() {
    Wh_SetFunctionHook((void*)DrawTextW, (void*)DrawTextW_Hook, (void**)&DrawTextW_Original);
    Wh_SetFunctionHook((void*)DrawTextExW, (void*)DrawTextExW_Hook,
                       (void**)&DrawTextExW_Original);
    Wh_SetFunctionHook((void*)ExtTextOutW, (void*)ExtTextOutW_Hook,
                       (void**)&ExtTextOutW_Original);
}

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
        {{LR"(public: virtual void __cdecl TrayUI::Unhide(enum TrayCommon::TrayUnhideFlags,enum TrayCommon::UnhideRequest))"},
         &TrayUI_Unhide_Original,
         TrayUI_Unhide_Hook,
         true},
        // Optional: a click on the app in front keeps it there.
        {{LR"(public: virtual long __cdecl CTaskBand::SwitchTo(struct ITaskItem *,int))"},
         &CTaskBand_SwitchTo_Original,
         CTaskBand_SwitchTo_Hook,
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
const wchar_t kNotchClass[] = L"WindhawkMacTahoeNotch";
std::atomic<bool> g_shellReady{false};  // Desktop windows are up (startup screen).
[[clang::no_destroy]] ModThread g_clockThread;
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
        if (wcscmp(cls, kClockClass) != 0 && wcscmp(cls, kWidgetClass) != 0 &&
            wcscmp(cls, kNotchClass) != 0) {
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
        // Plain digits stand on the wallpaper itself, so it decides, not the theme.
        look.light = g_s.clockClassic ? cs->darkGlass : glass.light;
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
    if (!IsWindowVisible(hwnd) && !g_notchCovers) {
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
    int wifiSignal = -1;  // 0..100 of the current network, -1 unknown.
    std::wstring ssid;
    int bt = -1;  // -1 no radio, 0 off, 1 on.
    bool darkMode = true;
    int updates = -1;     // Windows updates waiting; -1 not known yet.
    bool reboot = false;  // An update waits for a restart.
    bool mic = false, cam = false;  // In use by an app right now.
    bool micMuted = false;          // Default microphone muted.
    std::wstring lang;    // Keyboard language (EN, ID ...) when more than one.
};

std::mutex g_liveLock;
std::atomic<ULONGLONG> g_updNextCheck{0};
LiveStatus g_live;
[[clang::no_destroy]] ModThread g_liveThread;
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
    kActSearchVoice,
    kActWidgetsToggle,  // Button in the menu bar: show or hide both widgets.
    kActWifiMenu,  // Menus from the menu bar.
    kActBtMenu,
    kActNotif,  // Notification Center, from the date in the menu bar.
    // Menu bar menus.
    kActMenuApple,
    kActMenuApp,
    kActMenuFile,
    kActMenuEdit,
    kActMenuView,
    kActMenuGo,
    kActMenuWindow,
    kActMenuHelp,
    // Menu bar status icons.
    kActUpdate,
    kActLang,
    kActPrivacy,
    kActMicMute,  // Worker commands.
    kActUpdateNow,
    // Only in the Control Center opened from the menu bar.
    kActFocus,
    kActMirror,
    kActAirDrop,
    kActShot,
    kActMediaPrev,
    kActMediaToggle,
    kActMediaNext,
    // Round buttons in the Control Center reference layout.
    kActCalculator,
    kActTimer,
    kActStage,         // Stage Manager: the Task View.
    kActEditControls,  // Windows quick settings, where its buttons are edited.
    kActOutput,        // Windows' sound output picker.
};

const GUID kVideoSubgroup = {0x7516b95f, 0xf776, 0x4464,
                             {0x8c, 0x53, 0x06, 0x16, 0x7f, 0x40, 0xcc, 0x99}};
const GUID kVideoBrightness = {0xaded5e82, 0xb909, 0x4619,
                               {0x99, 0x49, 0xf5, 0xd7, 0x1d, 0xac, 0x0b, 0xcb}};

// Microphone or camera in use: Windows notes when each app started and
// stopped using it; a start without a stop means right now.
bool CapabilityInUse(PCWSTR cap) {
    std::wstring base =
        std::wstring(L"Software\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\") +
        cap;
    auto scan = [](HKEY parent, auto& self, int depth) -> bool {
        WCHAR name[512];
        for (DWORD i = 0;; i++) {
            DWORD n = ARRAYSIZE(name);
            if (RegEnumKeyExW(parent, i, name, &n, nullptr, nullptr, nullptr, nullptr) !=
                ERROR_SUCCESS) {
                return false;
            }
            HKEY k;
            if (RegOpenKeyExW(parent, name, 0, KEY_READ, &k) != ERROR_SUCCESS) {
                continue;
            }
            ULONGLONG start = 0, stop = 1;
            DWORD sz = sizeof(start);
            bool hasStart = RegGetValueW(k, nullptr, L"LastUsedTimeStart", RRF_RT_REG_QWORD,
                                         nullptr, &start, &sz) == ERROR_SUCCESS;
            sz = sizeof(stop);
            bool hasStop = RegGetValueW(k, nullptr, L"LastUsedTimeStop", RRF_RT_REG_QWORD,
                                        nullptr, &stop, &sz) == ERROR_SUCCESS;
            bool on = hasStart && hasStop && start != 0 && stop == 0;
            if (!on && depth == 0 && _wcsicmp(name, L"NonPackaged") == 0) {
                on = self(k, self, 1);
            }
            RegCloseKey(k);
            if (on) {
                return true;
            }
        }
    };
    bool on = false;
    for (HKEY root : {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE}) {
        HKEY k;
        if (RegOpenKeyExW(root, base.c_str(), 0, KEY_READ, &k) == ERROR_SUCCESS) {
            on = scan(k, scan, 0);
            RegCloseKey(k);
        }
        if (on) {
            break;
        }
    }
    return on;
}

// Keyboard language of the app in front, when more than one is installed.
std::wstring LayoutLang(HKL hkl) {
    WCHAR loc[LOCALE_NAME_MAX_LENGTH] = L"", iso[16] = L"";
    if (!LCIDToLocaleName(MAKELCID(LOWORD((UINT_PTR)hkl), SORT_DEFAULT), loc,
                          ARRAYSIZE(loc), 0) ||
        !GetLocaleInfoEx(loc, LOCALE_SISO639LANGNAME, iso, ARRAYSIZE(iso))) {
        return L"";
    }
    std::wstring r = iso;
    for (auto& c : r) {
        c = towupper(c);
    }
    return r;
}

std::wstring KeyboardLang() {
    if (GetKeyboardLayoutList(0, nullptr) < 2) {
        return L"";
    }
    HWND fg = GetForegroundWindow();
    return LayoutLang(GetKeyboardLayout(fg ? GetWindowThreadProcessId(fg, nullptr) : 0));
}

// Switches the app in front to the next keyboard language, in place.
std::wstring NextKeyboardLang() {
    HKL list[32];
    int n = GetKeyboardLayoutList(ARRAYSIZE(list), list);
    if (n < 2) {
        return L"";
    }
    HWND fg = GetForegroundWindow();
    HKL cur = GetKeyboardLayout(fg ? GetWindowThreadProcessId(fg, nullptr) : 0);
    int at = 0;
    for (int i = 0; i < n; i++) {
        if (list[i] == cur) {
            at = i;
        }
    }
    HKL next = list[(at + 1) % n];
    if (fg) {
        PostMessageW(fg, WM_INPUTLANGCHANGEREQUEST, 0, (LPARAM)next);
    }
    return LayoutLang(next);
}

// Asks Windows Update to look for updates now, then download and install
// them, all in the background (no window).
void StartWindowsUpdate() {
    static const CLSID kClsid = {0xbfe18e9c, 0x6d87, 0x4450,
                                 {0xb3, 0x7c, 0xe0, 0x2f, 0x0b, 0x37, 0x38, 0x03}};
    static const IID kIid = {0x673425bf, 0xc082, 0x4c7c,
                             {0xbd, 0xfd, 0x56, 0x94, 0x64, 0xb8, 0xe0, 0xce}};
    IAutomaticUpdates* au = nullptr;
    if (SUCCEEDED(CoCreateInstance(kClsid, nullptr, CLSCTX_ALL, kIid, (void**)&au)) && au) {
        au->DetectNow();
        au->Release();
    }
    WCHAR sys[MAX_PATH];
    GetSystemDirectoryW(sys, MAX_PATH);
    for (PCWSTR step : {L"StartScan", L"StartDownload", L"StartInstall"}) {
        std::wstring cmd = std::wstring(L"\"") + sys + L"\\UsoClient.exe\" " + step;
        STARTUPINFOW si{sizeof(si)};
        PROCESS_INFORMATION pi{};
        if (CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW,
                           nullptr, nullptr, &si, &pi)) {
            // Each step only queues work for the update service.
            WaitForSingleObject(pi.hProcess, 15000);
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
        }
    }
}

// Restart now (an update waits for it).
void RestartForUpdate() {
    WCHAR sys[MAX_PATH];
    GetSystemDirectoryW(sys, MAX_PATH);
    std::wstring cmd = std::wstring(L"\"") + sys + L"\\shutdown.exe\" /r /t 0";
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr,
                       nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

// Updates waiting, from what Windows Update already found (no download, so
// it's quick). -1 when it can't tell.
int PendingUpdates() {
    static const CLSID kClsid = {0x4cb43d7f, 0x7eee, 0x4906,
                                 {0x86, 0x98, 0x60, 0xda, 0x1c, 0x38, 0xf2, 0xfe}};
    static const IID kIid = {0x816858a4, 0x260d, 0x4260,
                             {0x93, 0x3a, 0x25, 0x85, 0xf1, 0xab, 0xc7, 0x6b}};
    int count = -1;
    IUpdateSession* ses = nullptr;
    if (FAILED(CoCreateInstance(kClsid, nullptr, CLSCTX_INPROC_SERVER, kIid, (void**)&ses)) ||
        !ses) {
        return -1;
    }
    IUpdateSearcher* srch = nullptr;
    if (SUCCEEDED(ses->CreateUpdateSearcher(&srch)) && srch) {
        srch->put_Online(VARIANT_FALSE);
        BSTR q = SysAllocString(L"IsInstalled=0 and IsHidden=0 and Type='Software'");
        ISearchResult* res = nullptr;
        if (SUCCEEDED(srch->Search(q, &res)) && res) {
            IUpdateCollection* coll = nullptr;
            LONG n = 0;
            if (SUCCEEDED(res->get_Updates(&coll)) && coll && SUCCEEDED(coll->get_Count(&n))) {
                count = (int)n;
            }
            if (coll) {
                coll->Release();
            }
            res->Release();
        }
        SysFreeString(q);
        srch->Release();
    }
    ses->Release();
    return count;
}

bool UpdateRebootPending() {
    HKEY k;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate\\Auto Update\\RebootRequired",
                      0, KEY_READ, &k) == ERROR_SUCCESS) {
        RegCloseKey(k);
        return true;
    }
    return false;
}

// Wi-Fi strength in four steps, as the icon shows it (1 weak .. 4 full).
int WifiLevel(int pct) {
    return pct < 0 ? 4 : pct >= 75 ? 4 : pct >= 50 ? 3 : pct >= 25 ? 2 : 1;
}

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
    int lastSignal = -1;
    int updates = -1;
    bool reboot = false;
    g_updNextCheck = GetTickCount64() + 20000;  // Not while Explorer starts.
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
            g_boostShowVol = -1;  // Set by hand during a sound: that stays.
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
                // Only the setting for the current power source, like the
                // brightness slider in Windows' quick settings.
                SYSTEM_POWER_STATUS ps{};
                if (GetSystemPowerStatus(&ps) && ps.ACLineStatus == 0) {
                    PowerWriteDCValueIndex(nullptr, scheme, &kVideoSubgroup, &kVideoBrightness, v);
                } else {
                    PowerWriteACValueIndex(nullptr, scheme, &kVideoSubgroup, &kVideoBrightness, v);
                }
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
            } else if (cmd == kActUpdateNow) {
                StartWindowsUpdate();
            } else if (cmd == kActMicMute) {
                winrt::com_ptr<IMMDeviceEnumerator> en;
                winrt::com_ptr<IMMDevice> dev;
                winrt::com_ptr<IAudioEndpointVolume> mv;
                if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                               __uuidof(IMMDeviceEnumerator), en.put_void())) &&
                    SUCCEEDED(en->GetDefaultAudioEndpoint(eCapture, eCommunications, dev.put())) &&
                    SUCCEEDED(dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                                            mv.put_void()))) {
                    BOOL m = FALSE;
                    mv->GetMute(&m);
                    mv->SetMute(!m, nullptr);
                }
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
            if (const int keep = g_boostShowVol; keep >= 0) {
                st.volume = keep;
                st.muted = g_boostShowMute;
            }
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
                        // Windows' own reading, as in the Wi-Fi menu and Settings.
                        st.wifiSignal = std::min<int>(
                            (int)ca->wlanAssociationAttributes.wlanSignalQuality, 100);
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
            if (st.wifiSignal < 0 && st.wifiConnected) {
                st.wifiSignal = lastSignal;
            }
            lastSignal = st.wifiSignal;
        } else {
            st.wifiSignal = lastSignal;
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

        st.mic = CapabilityInUse(L"microphone");
        {
            winrt::com_ptr<IMMDeviceEnumerator> en;
            winrt::com_ptr<IMMDevice> dev;
            winrt::com_ptr<IAudioEndpointVolume> mv;
            BOOL m = FALSE;
            if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                           __uuidof(IMMDeviceEnumerator), en.put_void())) &&
                SUCCEEDED(en->GetDefaultAudioEndpoint(eCapture, eCommunications, dev.put())) &&
                SUCCEEDED(dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                                        mv.put_void())) &&
                SUCCEEDED(mv->GetMute(&m))) {
                st.micMuted = m != FALSE;
            }
        }
        st.cam = CapabilityInUse(L"webcam");
        st.lang = KeyboardLang();
        if (GetTickCount64() >= g_updNextCheck) {
            g_updNextCheck = GetTickCount64() + 20 * 60 * 1000;
            int n = PendingUpdates();
            if (n >= 0) {
                updates = n;
            }
            reboot = UpdateRebootPending();
        } else if (round % 20 == 0) {
            reboot = UpdateRebootPending();
        }
        st.updates = updates;
        st.reboot = reboot;

        bool changed;
        {
            std::lock_guard<std::mutex> lock(g_liveLock);
            changed = g_live.mic != st.mic || g_live.cam != st.cam ||
                      g_live.micMuted != st.micMuted || g_live.lang != st.lang ||
                      g_live.updates != st.updates || g_live.reboot != st.reboot ||
                      g_live.volume != st.volume || g_live.muted != st.muted ||
                      g_live.brightness != st.brightness || g_live.wifi != st.wifi ||
                      g_live.wifiConnected != st.wifiConnected || g_live.ssid != st.ssid ||
                      WifiLevel(g_live.wifiSignal) != WifiLevel(st.wifiSignal) ||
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
    g_liveThread.start(LiveStatusWorker);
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
    std::vector<WHot> hot[5];  // left, right, top, Spotlight, clock with hands.
    int hover[5] = {-1, -1, -1, -1, -1};
    HWND center = nullptr;  // Spotlight search field.
    HWND face = nullptr;    // Clock with hands.
    std::wstring faceKey;
    std::wstring centerKey;
    // Springy boxes: one spring per clickable spot, and the last plain image
    // of each widget window so frames can be redrawn without re-rendering.
    struct Spring {
        float x = 1, v = 0, target = 1;
    };
    std::vector<Spring> springs[5];  // Clickable spots, then outer boxes.
    std::vector<Gdiplus::RectF> panels[5];  // Outer boxes that also spring.
    int panelHover[5] = {-1, -1, -1, -1, -1};
    int panelDown[5] = {-1, -1, -1, -1, -1};
    ClockImage base[5];
    POINT basePos[5] = {};
    bool jellyTimer[5] = {};
    ULONGLONG jellyTick[5] = {};
    int pressed = -1, pressedWnd = -1;
    int drag = -1, dragWnd = -1;
    // Dragging the two desktop widgets around with the pointer.
    bool pressWidget = false, movingWidget = false, dragMoved = false;
    POINT dragCursor{};
    float dragOffX = 0, dragOffY = 0;  // The widget's move when it was grabbed.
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

// The dock's glass edge over a shape (pixels): sheen on the top edge, a glow
// at the bottom, a bright outer rim and a faint inner edge. inner: the shape
// one pixel in; without it the inner edge is the rim's inside half, clipped.
void WGlassEdgeAt(Gdiplus::Graphics& g, Gdiplus::GraphicsPath& body, Gdiplus::GraphicsPath* inner,
                  Gdiplus::RectF r, float s, float alpha = 1) {
    using namespace Gdiplus;
    auto vgrad = [&](RectF b, std::initializer_list<std::pair<int, float>> st) {
        std::vector<Color> cs;
        std::vector<REAL> at;
        for (auto [a, o] : st) {
            cs.push_back(Color((BYTE)std::lround(a * std::clamp(alpha, 0.0f, 1.0f)), 255, 255, 255));
            at.push_back(o);
        }
        auto br = std::make_unique<LinearGradientBrush>(
            RectF(b.X, b.Y - 1, b.Width, b.Height + 2), cs[0], cs.back(),
            LinearGradientModeVertical);
        br->SetInterpolationColors(cs.data(), at.data(), (INT)cs.size());
        return br;
    };
    auto sheen = vgrad(r, {{0x3C, 0}, {0x10, 0.30f}, {0, 0.50f}, {0, 0.72f}, {0x1C, 1}});
    g.FillPath(sheen.get(), &body);
    const float px = std::max(1.0f, s);  // 1 DIP, never under a pixel.
    auto ib = vgrad(r, {{0x50, 0}, {0, 0.35f}, {0, 0.65f}, {0x38, 1}});
    if (inner) {
        Pen ip(ib.get(), px);
        g.DrawPath(&ip, inner);
    } else {
        Region old;
        g.GetClip(&old);
        g.SetClip(&body, CombineModeIntersect);
        Pen ip(ib.get(), 4 * px);
        g.DrawPath(&ip, &body);
        g.SetClip(&old);
    }
    auto rb = vgrad(r, {{0xC8, 0}, {0x40, 0.45f}, {0x80, 1}});
    Pen rim(rb.get(), px);
    g.DrawPath(&rim, &body);
}

void WGlassEdge(Gdiplus::Graphics& g, Gdiplus::RectF r, float rr, float s, float alpha = 1) {
    using namespace Gdiplus;
    GraphicsPath body, inner;
    WRounded(body, r, rr);
    const float px = std::max(1.0f, s);
    GraphicsPath* in = nullptr;
    if (r.Width > 4 * px && r.Height > 4 * px) {
        WRounded(inner, RectF(r.X + px, r.Y + px, r.Width - 2 * px, r.Height - 2 * px),
                 std::max(0.0f, rr - px));
        in = &inner;
    }
    WGlassEdgeAt(g, body, in, r, s, alpha);
}

// A filled box (DIPs) with the dock's glass edge.
void WGlass(WPaint& w, float x, float y, float wd, float ht, float r, Gdiplus::Color c,
            float alpha = 1) {
    WFill(w, x, y, wd, ht, r, c);
    WGlassEdge(*w.g, Gdiplus::RectF(x * w.s, y * w.s, wd * w.s, ht * w.s), r * w.s, w.s, alpha);
}

// The Wi-Fi fan with its arcs lit up to the strength, like macOS.
void WWifi(WPaint& w, float cx, float cy, float size, int pct, Gdiplus::Color c) {
    static const wchar_t kFan[] = {0xE872, 0xE873, 0xE874, 0xE701};
    const int level = WifiLevel(pct);
    if (level < 4) {
        WGlyph(w, 0xE701, cx, cy, size, Gdiplus::Color(85, c.GetR(), c.GetG(), c.GetB()));
    }
    WGlyph(w, kFan[level - 1], cx, cy, size, c);
}

// Horizontal level bar (0..100).
void WBar(WPaint& w, float x, float y, float wd, float ht, int pct, Gdiplus::Color fill) {
    WFill(w, x, y, wd, ht, ht / 2, Gdiplus::Color(46, 255, 255, 255));
    if (pct >= 0) {
        float fw = std::max(ht, wd * std::clamp(pct, 0, 100) / 100.0f);
        WFill(w, x, y, fw, ht, ht / 2, fill);
    }
}

// What this thread is drawing now: a light widget, something over windows.
thread_local bool t_light = false, t_over = false;
bool LightNow() {
    return t_light;
}
struct WInk {
    Gdiplus::Color dark, light;
    operator Gdiplus::Color() const { return LightNow() ? light : dark; }
};
const WInk kWWhite{{240, 255, 255, 255}, {242, 28, 28, 32}};
const WInk kWDim{{135, 255, 255, 255}, {170, 50, 50, 57}};
const WInk kWFaint{{80, 255, 255, 255}, {115, 50, 50, 57}};
const Gdiplus::Color kWRed(255, 255, 69, 58);
const Gdiplus::Color kWBlue(255, 10, 132, 255);
const BYTE kGlassA = 175;  // Shared glass opacity.
const WInk kWInk{{230, 28, 28, 34}, {245, 255, 255, 255}};

// Everything drawn while one of these lives follows Appearance.
struct WidgetTheme {
    const bool light = t_light, over = t_over;
    explicit WidgetTheme(bool overWindows = false) : WidgetTheme(overWindows, GlassLight(overWindows)) {}
    WidgetTheme(bool overWindows, bool lightNow) {
        t_over = overWindows;
        t_light = lightNow;
    }
    ~WidgetTheme() {
        t_light = light;
        t_over = over;
    }
};
// Faint white buttons on a card: dark ones in Light mode.
Gdiplus::Color WTint(BYTE a) {
    return LightNow() ? Gdiplus::Color(a, 20, 20, 26) : Gdiplus::Color(a, 255, 255, 255);
}

// Canvas with dark glass tiles (soft shadows, translucent fill, top sheen,
// hairline rim). tiles are in DIPs relative to the canvas.
std::unique_ptr<Gdiplus::Bitmap> WGlassCanvas(int w, int h, float s,
                                              std::vector<Gdiplus::RectF> const& tiles,
                                              float radius, BYTE fillA,
                                              float wideRadius = 0,  // For tiles over 150 wide.
                                              bool widget = false) {  // Follows Appearance.
    using namespace Gdiplus;
    auto rad = [&](RectF const& t) { return (wideRadius && t.Width > 150 ? wideRadius : radius) * StyleRound() * s; };
    std::vector<float> sh;
    {
        GraphicsPath sp;
        for (auto t : tiles) {
            WRounded(sp, RectF(t.X * s, (t.Y + 3) * s, t.Width * s, t.Height * s),
                     rad(t));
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
        WRounded(body, r, rad(t));
        g.SetCompositingMode(CompositingModeSourceCopy);
        // The dock's clear glass: smoky tint, sheen on the top edge and a glow
        // at the bottom, a bright outer rim and a faint inner edge.
        const GlassTone tone = widget ? GlassPalette(LightNow(), t_over) : GlassTone{kGlassA, 8, 8, 14};
        SolidBrush fill(Color(tone.a, tone.r, tone.g, tone.b));
        g.FillPath(&fill, &body);
        g.SetCompositingMode(CompositingModeSourceOver);
        WGlassEdge(g, r, rad(t), s, StyleRim());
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
    Gdiplus::Color c = LightNow() ? Gdiplus::Color(30, 20, 20, 26) : Gdiplus::Color(34, 255, 255, 255);
    if (h.shape == 1) {
        WCircle(w, h.r.X + h.r.Width / 2, h.r.Y + h.r.Height / 2, h.r.Width, c);
    } else if (h.shape == 0) {
        WFill(w, h.r.X, h.r.Y, h.r.Width, h.r.Height, h.radius * StyleRound(), c);
    }
}

wchar_t BatteryGlyph(int pct, bool charging) {
    int lvl = std::clamp((pct + 5) / 10, 0, 10);
    return (wchar_t)((charging ? 0xEBAB : 0xEBA0) + lvl);
}

// Widget sizes (DIPs), measured from the reference desktop.
const float kTileW = 112, kTileH = 92, kTileGap = 8, kTileR = 20;
const float kShadowPad = 12;
// Control Center: a grid of 4 columns and 6 rows, and the Edit button.
const float kCcU = 50, kCcGap = 10, kCcEditH = 19;
const float kCcW = 4 * kCcU + 3 * kCcGap, kCcH = 6 * kCcU + 5 * kCcGap + 13 + kCcEditH;
const float kCcZoom = 0.86f;  // Its size on the desktop.
const float kLeftZoom = 0.9f;  // The left grid's size on the desktop.

// The macOS city clock: a square face with hands, on the widgets' glass.
const float kFaceSize = 150;

// Short name of the local city, like CUP for Cupertino.
PCWSTR CityCode(LONG bias) {
    WCHAR geo[8] = L"";
    GetUserDefaultGeoName(geo, ARRAYSIZE(geo));
    if (wcscmp(geo, L"ID") == 0) {
        return bias == -420 ? L"JKT" : bias == -480 ? L"DPS" : bias == -540 ? L"DJJ" : L"";
    }
    return L"";
}

bool RenderClockFace(SYSTEMTIME const& now, float scale, ClockImage* out) {
    using namespace Gdiplus;
    WidgetTheme wt;   // Light or Dark, as Appearance says.
    const float P = kShadowPad, h = kFaceSize / 2, cx = P + h, cy = P + h;
    // Drawn bigger and averaged down: smoother edges than GDI+ gives by itself.
    const int k4 = 4, size = (int)std::ceil((kFaceSize + 2 * P) * scale), W = size * k4;
    const float s = scale * k4;
    const Color dim = LightNow() ? Color(165, 28, 28, 32) : Color(150, 255, 255, 255), orange(255, 255, 159, 10),
                white = LightNow() ? Color(255, 28, 28, 32) : Color(255, 255, 255, 255);  // Solid: the hands overlap.
    const Color mark = LightNow() ? Color(225, 28, 28, 32) : Color(235, 255, 255, 255),
                small = LightNow() ? Color(120, 28, 28, 32) : Color(105, 255, 255, 255);
    // Everything but the hands stays the same: drawn once per size, zone and look.
    static std::unique_ptr<Bitmap>& face = *new std::unique_ptr<Bitmap>;
    static float made = 0;
    static LONG madeBias = 0;
    static int madeStyle = -1;
    static uint32_t madeAccent = 0;
    const int style = g_widgetStyle * 2 + LightNow();
    const uint32_t accent = g_widgetAccent ^ g_wallHue << 7 ^ (uint32_t)g_macStyle << 29;
    TIME_ZONE_INFORMATION tz{};
    GetTimeZoneInformation(&tz);
    auto line = [&](Graphics& g, Color c, float width, float deg, float from, float to,
                    LineCap cap) {
        const float a = deg * 3.14159265f / 180, dx = std::sin(a), dy = -std::cos(a);
        // Whole screen pixels wide, so the straight marks are sharp.
        Pen pen(c, std::max(1.0f, std::round(width * h * scale)) * k4);
        pen.SetStartCap(cap);
        pen.SetEndCap(cap);
        g.DrawLine(&pen, (cx + dx * from * h) * s, (cy + dy * from * h) * s,
                   (cx + dx * to * h) * s, (cy + dy * to * h) * s);
    };
    if (!face || made != s || madeBias != tz.Bias || madeStyle != style || madeAccent != accent) {
        face = WGlassCanvas(W, W, s, {RectF(P, P, kFaceSize, kFaceSize)}, kTileR, 128, 0, true);
        Graphics g(face.get());
        WPaint w = WBegin(&g, s);
        for (int i = 0; i < 60; i++) {
            // The marks follow the square: their ends lie on two squares.
            const float a = i * 3.14159265f / 30;
            const float k = 1 / std::max(std::fabs(std::sin(a)), std::fabs(std::cos(a)));
            if (i % 15 == 0) {
                line(g, mark, 0.028f, i * 6.0f, 0.72f, 0.92f, LineCapFlat);
            } else if (i % 5 == 0) {
                line(g, mark, 0.028f, i * 6.0f, 0.635f * k, 0.92f * k,
                     LineCapFlat);
            } else {
                line(g, small, 0.02f, i * 6.0f, 0.82f * k, 0.92f * k,
                     LineCapFlat);
            }
        }
        auto text = [&](PCWSTR t, float x, float y, float size, Color c) {
            WText(w, t, cx + x * h - 30, cy + y * h - 15, 60, 30, size * h, FontStyleBold, c, 1,
                  true);
        };
        text(L"12", 0, -0.54f, 0.29f, kWWhite);
        text(L"3", 0.575f, 0, 0.29f, kWWhite);
        text(L"6", 0, 0.545f, 0.29f, kWWhite);
        text(L"9", -0.575f, 0, 0.29f, kWWhite);
        text(CityCode(tz.Bias), 0, -0.275f, 0.21f, dim);
        text(L"+0", 0, 0.285f, 0.21f, dim);  // Hours from here: it's the local time.
        made = s;
        madeBias = tz.Bias;
        madeStyle = style;
        madeAccent = accent;
    }
    std::unique_ptr<Bitmap> bmp(face->Clone(0, 0, W, W, PixelFormat32bppPARGB));
    if (!bmp) {
        return false;
    }
    Graphics g(bmp.get());
    WPaint w = WBegin(&g, s);
    const float sec = now.wSecond * 6.0f, min = now.wMinute * 6.0f + now.wSecond * 0.1f,
                hour = (now.wHour % 12) * 30.0f + now.wMinute * 0.5f;
    for (auto [deg, len] : {std::pair{hour, 0.52f}, std::pair{min, 0.88f}}) {
        line(g, white, 0.032f, deg, 0, 0.2f, LineCapFlat);
        line(g, white, 0.075f, deg, 0.19f, len, LineCapRound);
    }
    WCircle(w, cx, cy, 0.13f * h, white);
    line(g, orange, 0.022f, sec, -0.16f, 0.92f, LineCapFlat);
    WCircle(w, cx, cy, 0.08f * h, orange);
    g.Flush(FlushIntentionSync);
    Rect all(0, 0, W, W);
    BitmapData d;
    if (bmp->LockBits(&all, ImageLockModeRead, PixelFormat32bppPARGB, &d) != Ok) {
        return false;
    }
    out->w = out->h = size;
    out->px.assign((size_t)size * size, 0);
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            unsigned sum[4] = {};
            for (int v = 0; v < k4; v++) {
                const BYTE* p = (const BYTE*)d.Scan0 + (y * k4 + v) * d.Stride + x * k4 * 4;
                for (int n = 0; n < k4 * 4; n++) {
                    sum[n & 3] += p[n];
                }
            }
            BYTE* o = (BYTE*)&out->px[(size_t)y * size + x];
            for (int c = 0; c < 4; c++) {
                o[c] = (BYTE)((sum[c] + k4 * k4 / 2) / (k4 * k4));
            }
        }
    }
    bmp->UnlockBits(&d);
    return true;
}

// Left: 2 x 3 grid of small widgets.
bool RenderLeftGrid(SysStats const& st, LiveStatus const& lv, SYSTEMTIME const& now,
                    float s, std::vector<WHot>* hot, int hover, ClockImage* out) {
    hot->clear();
    using namespace Gdiplus;
    WidgetTheme wt;   // Light or Dark, as Appearance says.
    s *= kLeftZoom;  // Everything below is in the sizes of the full one.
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
    auto bmp = WGlassCanvas(W, H, s, tiles, kTileR, 128, 0, true);
    Graphics g(bmp.get());
    WPaint w = WBegin(&g, s);
    WCHAR buf[96];

    // 1. Controls: volume capsule, Wi-Fi and Bluetooth buttons.
    {
        float x = tiles[0].X, y = tiles[0].Y;
        float cx = x + 14, cy = y + 11, cw = 30, ch = 70;
        WGlass(w, cx, cy, cw, ch, cw / 2, WTint(52));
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
            WCircle(w, bx, by, 32, on ? kWWhite : WTint(52));
            if (act == kActWifi && lv.wifiConnected) {
                WWifi(w, bx, by, 13, lv.wifiSignal, on ? kWInk : kWWhite);
            } else {
                WGlyph(w, glyph, bx, by, 13, on ? kWInk : kWWhite);
            }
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
                WText(w, buf, cx - 2, cy, cw + 4, rh, 7, FontStyleBold, kWWhite.dark, 1);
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
            WGlass(w, x + 12, ry, 22, 22, 11, WTint(46));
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
            if (ls[i].act == kActWifi && lv.wifiConnected) {
                WWifi(w, x + 17, ry + 8, 9.5f, lv.wifiSignal, kWWhite);
            } else {
                WGlyph(w, ls[i].glyph, x + 17, ry + 8, 9.5f, ls[i].on ? kWWhite : kWFaint);
            }
            WText(w, ls[i].name, x + 28, ry, 44, 16, 8.5f, FontStyleRegular, kWDim);
            WText(w, ls[i].value.c_str(), x + 62, ry, kTileW - 62 - 10, 16, 8.5f,
                  FontStyleBold, ls[i].on ? kWWhite : kWDim, 2);
        }
    }
    WHighlight(w, *hot, hover);
    for (WHot& h : *hot) {  // Spots in the window's real (zoomed) sizes.
        for (RectF* r : {&h.r, &h.track}) {
            *r = {r->X * kLeftZoom, r->Y * kLeftZoom, r->Width * kLeftZoom, r->Height * kLeftZoom};
        }
        h.radius *= kLeftZoom;
    }
    return WidgetToImage(bmp.get(), out);
}

// What's playing, for the Control Center opened from the menu bar.
struct CcMedia {
    bool has = false, playing = false;
    std::wstring title, artist;
    std::shared_ptr<Gdiplus::Bitmap> art;  // Cover from the player (may be empty).
};
// What the media worker last read, for the desktop widget (clock thread).
CcMedia CurrentCcMedia();
// That one is open: the desktop widget steps aside, so it isn't seen twice.
bool g_ccOpen = false;

// Icons of the Control Center that no font glyph matches, drawn around 0,0 in
// DIPs.
struct WIconAt {
    Gdiplus::Graphics* g;
    Gdiplus::GraphicsState state;
    WIconAt(WPaint& w, float cx, float cy) : g(w.g), state(w.g->Save()) {
        g->TranslateTransform(cx * w.s, cy * w.s);
        g->ScaleTransform(w.s, w.s);
    }
    ~WIconAt() { g->Restore(state); }
    void Line(Gdiplus::Color c, float width, float x0, float y0, float x1, float y1) {
        Gdiplus::Pen p(c, width);
        p.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapFlat);
        g->DrawLine(&p, x0, y0, x1, y1);
    }
    void Arc(Gdiplus::Color c, float width, float cx, float cy, float r, float from, float sweep) {
        Gdiplus::Pen p(c, width);
        p.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapFlat);
        g->DrawArc(&p, cx - r, cy - r, r * 2, r * 2, from, sweep);
    }
    void Dot(Gdiplus::Color c, float cx, float cy, float r) {
        Gdiplus::SolidBrush b(c);
        g->FillEllipse(&b, cx - r, cy - r, r * 2, r * 2);
    }
    void Box(Gdiplus::Color c, float x, float y, float wd, float ht, float r, float width = 0) {
        Gdiplus::GraphicsPath p;
        WRounded(p, Gdiplus::RectF(x, y, wd, ht), r);
        if (width > 0) {
            Gdiplus::Pen pen(c, width);
            g->DrawPath(&pen, &p);
        } else {
            Gdiplus::SolidBrush b(c);
            g->FillPath(&b, &p);
        }
    }
    void Triangle(Gdiplus::Color c, Gdiplus::PointF p0, Gdiplus::PointF p1, Gdiplus::PointF p2) {
        // The pen rounds the corners.
        const Gdiplus::PointF pts[] = {p0, p1, p2};
        Gdiplus::SolidBrush b(c);
        Gdiplus::Pen pen(c, 1.2f);
        pen.SetLineJoin(Gdiplus::LineJoinRound);
        g->FillPolygon(&b, pts, 3);
        g->DrawPolygon(&pen, pts, 3);
    }
};

void WSun(WPaint& w, float cx, float cy, bool bright) {
    WIconAt i(w, cx, cy);
    i.Dot(kWWhite, 0, 0, bright ? 2.7f : 2.4f);
    const float r0 = bright ? 4.3f : 4.4f, r1 = bright ? 5.4f : 4.5f;
    for (int k = 0; k < 8; k++) {
        const float a = 3.14159265f * k / 4, x = cosf(a), y = sinf(a);
        i.Line(kWWhite, 0.9f, x * r0, y * r0, x * r1, y * r1);
    }
}

void WBluetooth(WPaint& w, float cx, float cy, Gdiplus::Color c) {
    WIconAt i(w, cx, cy);
    const Gdiplus::PointF rune[] = {{-4.8f, -4.8f}, {4.8f, 4.8f}, {0, 9.6f},
                                    {0, -9.6f},     {4.8f, -4.8f}, {-4.8f, 4.8f}};
    Gdiplus::Pen pen(c, 1.9f);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapFlat);
    i.g->DrawLines(&pen, rune, 6);
}

// A bolder Wi-Fi fan than the font's, lit up to the strength (0: none).
void WWifiBold(WPaint& w, float cx, float cy, int level, Gdiplus::Color c) {
    WIconAt i(w, cx, cy + 4.8f);
    const Gdiplus::Color faint(80, c.GetR(), c.GetG(), c.GetB());
    i.Dot(level >= 1 ? c : faint, 0, -0.6f, 1.7f);
    for (int k = 0; k < 3; k++) {
        Gdiplus::Pen pen(level >= k + 2 ? c : faint, 1.9f);
        const float r = 4.2f + 3.2f * k;
        i.g->DrawArc(&pen, -r, -r, r * 2, r * 2, 226, 88);
    }
}

void WSpeaker(WPaint& w, float cx, float cy, int waves) {
    WIconAt i(w, cx, cy);
    const Gdiplus::PointF body[] = {{-3.2f, -1.5f}, {-1.4f, -1.5f}, {1.5f, -3.9f},
                                    {1.5f, 3.9f},   {-1.4f, 1.5f},  {-3.2f, 1.5f}};
    Gdiplus::SolidBrush b(kWWhite);
    Gdiplus::Pen pen(kWWhite, 0.9f);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    i.g->FillPolygon(&b, body, 6);
    i.g->DrawPolygon(&pen, body, 6);
    for (int k = 0; k < waves; k++) {
        i.Arc(kWWhite, 1.0f, 1.2f, 0, 2.7f + 2.1f * k, -38, 76);
    }
}

// Rings open at the bottom around a dot (AirDrop) or over a triangle (AirPlay).
void WRings(WPaint& w, float cx, float cy, float r, bool airPlay, Gdiplus::Color c) {
    WIconAt i(w, cx, cy);
    const float th = r * 0.15f;
    for (int k = 0; k < 3; k++) {
        const float rr = r * (0.36f + 0.28f * k);
        i.Arc(c, th, 0, 0, rr, 128, 284);
    }
    if (airPlay) {
        i.Triangle(c, {0, r * 0.22f}, {-r * 0.52f, r * 0.86f}, {r * 0.52f, r * 0.86f});
    } else {
        i.Dot(c, 0, 0, r * 0.14f);
    }
}

void WMoon(WPaint& w, float cx, float cy, float r, Gdiplus::Color c) {
    WIconAt i(w, cx, cy);
    // The outer circle without the one that covers its top right.
    Gdiplus::GraphicsPath p;
    p.AddArc(-r, -r, r * 2, r * 2, 10, 250);
    const float q = r * 0.82f;
    p.AddArc(-r * 0.17f + r * 0.48f - q, -r * 0.31f - q, q * 2, q * 2, 237, -195);
    p.CloseFigure();
    Gdiplus::SolidBrush b(c);
    i.g->FillPath(&b, &p);
}

void WStage(WPaint& w, float cx, float cy) {
    WIconAt i(w, cx, cy);
    for (int k = 0; k < 3; k++) {
        i.Box(kWWhite, -12.4f, -8 + k * 6.1f, 3.9f, 3.9f, 0.9f);
    }
    i.Box(kWWhite, -4.6f, -7.2f, 16, 14.4f, 2.6f, 1.7f);
}

void WMirror(WPaint& w, float cx, float cy) {
    WIconAt i(w, cx, cy);
    // Only the part of the back screen that the front one leaves free.
    Gdiplus::Pen back(Gdiplus::Color(150, 255, 255, 255), 1.6f);
    back.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapFlat);
    Gdiplus::GraphicsPath p;
    p.AddLine(-9.4f, 4.0f, -9.6f, 4.0f);
    p.AddArc(-12.0f, -1.2f, 5.2f, 5.2f, 90, 90);
    p.AddArc(-12.0f, -8.6f, 5.2f, 5.2f, 180, 90);
    p.AddArc(1.6f, -8.6f, 5.2f, 5.2f, 270, 76);
    i.g->DrawPath(&back, &p);
    i.Box(kWWhite, -6.9f, -4.6f, 18, 14, 2.8f, 1.7f);
}

// Half light, half dark, with a disc in the middle that's the other way round.
void WAppearance(WPaint& w, float cx, float cy, Gdiplus::Color c) {
    WIconAt i(w, cx, cy);
    const float r = 10, q = 5;
    i.Arc(c, 1.7f, 0, 0, r, 0, 360);
    Gdiplus::GraphicsPath p(Gdiplus::FillModeAlternate);
    p.AddArc(-r, -r, r * 2, r * 2, 90, 180);
    p.CloseFigure();
    p.AddArc(-q, -q, q * 2, q * 2, 90, 180);
    p.CloseFigure();
    p.AddArc(-q, -q, q * 2, q * 2, 270, 180);
    p.CloseFigure();
    Gdiplus::SolidBrush b(c);
    i.g->FillPath(&b, &p);
}

void WCalculator(WPaint& w, float cx, float cy, Gdiplus::Color c) {
    WIconAt i(w, cx, cy);
    Gdiplus::GraphicsPath p(Gdiplus::FillModeAlternate);
    WRounded(p, Gdiplus::RectF(-8.2f, -11, 16.4f, 22), 2.8f);
    WRounded(p, Gdiplus::RectF(-5.6f, -8.4f, 11.2f, 4), 1);
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            p.AddEllipse(-5.5f + col * 4.2f, -1.9f + row * 3.8f, 2.6f, 2.6f);
        }
    }
    Gdiplus::SolidBrush b(c);
    i.g->FillPath(&b, &p);
}

void WTimer(WPaint& w, float cx, float cy, Gdiplus::Color c) {
    WIconAt i(w, cx, cy);
    i.Arc(c, 1.7f, 0, 0, 9.6f, -90, 312);
    i.Line(c, 1.7f, 0, -9.6f, 0, -6);
    i.Triangle(c, {-5.2f, -5.2f}, {1.5f, -0.4f}, {-0.4f, 1.5f});
}

// Capture: a camera inside the corners of a frame.
void WCapture(WPaint& w, float cx, float cy, Gdiplus::Color c) {
    WIconAt i(w, cx, cy);
    Gdiplus::Pen pen(c, 1.7f);
    pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapFlat);
    const float r = 10.2f, d = 5.6f, len = 5.4f;
    for (int k = 0; k < 4; k++) {
        Gdiplus::GraphicsPath p;
        p.AddLine(-r, -r + len, -r, -r + d / 2);
        p.AddArc(-r, -r, d, d, 180, 90);
        p.AddLine(-r + d / 2, -r, -r + len, -r);
        i.g->DrawPath(&pen, &p);
        i.g->RotateTransform(90);
    }
    Gdiplus::GraphicsPath cam(Gdiplus::FillModeAlternate);
    const float lens = 2.9f;
    WRounded(cam, Gdiplus::RectF(-6.6f, -3.9f, 13.2f, 9.4f), 1.9f);
    cam.AddEllipse(-lens, 0.7f - lens, lens * 2, lens * 2);
    cam.AddEllipse(-1.7f, -1.0f, 3.4f, 3.4f);
    Gdiplus::SolidBrush b(c);
    i.g->FillPath(&b, &cam);
    const Gdiplus::PointF top[] = {{-3.4f, -3.8f}, {-2.1f, -5.7f}, {2.1f, -5.7f}, {3.4f, -3.8f}};
    i.g->FillPolygon(&b, top, 4);
}

// 0 previous, 1 play or pause, 2 next.
void WMediaButton(WPaint& w, float cx, float cy, int which, bool playing, Gdiplus::Color c) {
    WIconAt i(w, cx, cy);
    if (which == 1) {
        if (playing) {
            i.Box(c, -5.2f, -6.6f, 3.8f, 13.2f, 1.2f);
            i.Box(c, 1.4f, -6.6f, 3.8f, 13.2f, 1.2f);
        } else {
            i.Triangle(c, {-5.4f, -6.8f}, {7.0f, 0}, {-5.4f, 6.8f});
        }
        return;
    }
    const float d = which == 2 ? 1.0f : -1.0f;
    for (float x : {-7.4f, 0.8f}) {
        i.Triangle(c, {x * d, -3.8f}, {(x + 6.6f) * d, 0}, {x * d, 3.8f});
    }
}

// Album cover, or a note on clear glass without one.
void WCover(WPaint& w, Gdiplus::Bitmap* art, float x, float y, float d) {
    using namespace Gdiplus;
    const float r = d * 0.24f;
    if (!art) {
        WGlass(w, x, y, d, d, r, WTint(52));
        WGlyph(w, 0xE8D6, x + d / 2, y + d / 2, d * 0.46f, Color(200, 255, 255, 255));
        return;
    }
    // A brush instead of a clip: its edges are smooth.
    const float aw = (float)art->GetWidth(), ah = (float)art->GetHeight();
    const float k = d * w.s / std::max(1.0f, std::min(aw, ah));
    TextureBrush b(art, WrapModeTileFlipXY);
    b.TranslateTransform(x * w.s + (d * w.s - aw * k) / 2, y * w.s + (d * w.s - ah * k) / 2);
    b.ScaleTransform(k, k);
    GraphicsPath p;
    WRounded(p, RectF(x * w.s, y * w.s, d * w.s, d * w.s), r * w.s);
    const InterpolationMode was = w.g->GetInterpolationMode();
    w.g->SetInterpolationMode(InterpolationModeHighQualityBicubic);
    w.g->FillPath(&b, &p);
    w.g->SetInterpolationMode(was);
}

// Nearby sharing (what AirDrop is on Windows): 0 off, 1 my own devices, 2
// everyone nearby.
int NearbyMode() {
    DWORD v = 0, n = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\CDP",
                 L"NearShareChannelUserAuthzPolicy", RRF_RT_REG_DWORD, nullptr, &v, &n);
    return (int)std::min<DWORD>(v, 2);
}

// The buttons the bottom row can hold. Which ones it does is a bit mask.
const int kCcButtonCount = 8;
const int kCcButtonActs[kCcButtonCount] = {kActDarkMode, kActCalculator, kActTimer, kActShot,
                                           kActMicMute, kActBattery, kActTaskMgr, kActCalendar};
int CcButtons() {
    return Wh_GetIntValue(UserValueName(L"ccButtons").c_str(), 0b1111) & 0xFF;
}
PCWSTR CcButtonName(int i) {
    PCWSTR const n[] = {Tr(L"Appearance", L"Tampilan"), Tr(L"Calculator", L"Kalkulator"), L"Timer",
                        Tr(L"Screenshot", L"Tangkap"), Tr(L"Microphone", L"Mikrofon"),
                        Tr(L"Battery", L"Baterai"), Tr(L"System", L"Sistem"),
                        Tr(L"Calendar", L"Kalender")};
    return n[i];
}
void DrawCcButton(WPaint& w, int i, float cx, float cy, Gdiplus::Color c) {
    void (*const own[])(WPaint&, float, float, Gdiplus::Color) = {WAppearance, WCalculator, WTimer,
                                                                  WCapture};
    const wchar_t glyphs[] = {0xE720, 0xE83F, 0xE9D9, 0xE787};
    if (i < 4) {
        own[i](w, cx, cy, c);
    } else {
        WGlyph(w, glyphs[i - 4], cx, cy, 20, c);
    }
}
extern std::atomic<bool> g_focusOn;
bool TimerRunning();

// The glass modules, in the order of the reference. The grid is 4 columns.
enum { kCtWifi, kCtMedia, kCtBt, kCtDrop, kCtFocus, kCtStage, kCtMirror, kCtDisplay, kCtSound,
       kCtRound, kCtEdit = kCtRound + 4, kCtCount };
std::vector<Gdiplus::RectF> CcTiles(float zoom = kCcZoom) {
    const float u = kCcU, g = kCcGap, P = kShadowPad / kCcZoom;
    auto cell = [&](int col, int row, int cols, int rows) {
        return Gdiplus::RectF(P + col * (u + g), P + row * (u + g),
                              cols * u + (cols - 1) * g, rows * u + (rows - 1) * g);
    };
    std::vector<Gdiplus::RectF> t = {
        cell(0, 0, 2, 1), cell(2, 0, 2, 2), cell(0, 1, 1, 1), cell(1, 1, 1, 1),
        cell(0, 2, 2, 1), cell(2, 2, 1, 1), cell(3, 2, 1, 1), cell(0, 3, 4, 1),
        cell(0, 4, 4, 1), cell(0, 5, 1, 1), cell(1, 5, 1, 1), cell(2, 5, 1, 1),
        cell(3, 5, 1, 1),
    };
    t.emplace_back(P + (kCcW - 80) / 2, P + kCcH - kCcEditH, 80.0f, kCcEditH);
    for (auto& r : t) {
        r = {r.X * zoom, r.Y * zoom, r.Width * zoom, r.Height * zoom};
    }
    return t;
}

// Right: Control Center, laid out like the macOS 26 one. The menu bar button
// opens the same thing. Same glass and colors as the other widgets.
bool RenderControlCenter(LiveStatus const& lv, CcMedia const& media, float s,
                         std::vector<WHot>* hot, int hover, ClockImage* out, BYTE fillA = 128) {
    hot->clear();
    using namespace Gdiplus;
    WidgetTheme wt(fillA > 200);   // Light or Dark, as Appearance says.
    const float u = kCcU;
    const int W = (int)std::ceil((kCcW * kCcZoom + 2 * kShadowPad) * s);
    const int H = (int)std::ceil((kCcH * kCcZoom + 2 * kShadowPad) * s);
    s *= kCcZoom;  // Everything below is in the sizes of the full one.
    std::vector<RectF> t = CcTiles(1);
    // No glass for the places left free.
    std::vector<RectF> glass = t;
    const int used = std::popcount((unsigned)CcButtons());
    glass.erase(glass.begin() + kCtRound + std::min(used, 4), glass.begin() + kCtEdit);
    const Color off = WTint(52);
        auto bmp = WGlassCanvas(W, H, s, glass, u / 2, fillA, u * 0.4f, true);
    Graphics g(bmp.get());
    WPaint w = WBegin(&g, s);
    if (auto semi = ClockFamily({L"Segoe UI Variable Text Semibold", L"Segoe UI Semibold"})) {
        w.display = std::move(semi);  // The titles are lighter than bold.
    }
    auto title = [&](PCWSTR v, float x, float cy, float wd) {
        WText(w, v, x, cy - 8, wd, 16, 10, FontStyleRegular, kWWhite, 0, true);
    };
    auto add = [&](RectF r, int act, int shape, float radius = 0) {
        WHot h;
        h.r = r;
        h.action = act;
        h.shape = shape;
        h.radius = radius;
        hot->push_back(h);
    };
    auto mid = [&](int i) { return PointF(t[i].X + t[i].Width / 2, t[i].Y + t[i].Height / 2); };

    {   // Wi-Fi: the round button switches it, the name opens its menu.
        const RectF r = t[kCtWifi];
        const float cx = r.X + 25, cy = r.Y + u / 2;
        add(RectF(cx - 14.5f, cy - 14.5f, 29, 29), kActWifi, 1);
        add(RectF(cx + 16, r.Y + 5, r.Width - 49, u - 10), kActWifiMenu, 0, 12);
        WCircle(w, cx, cy, 29, lv.wifi == 1 ? kWWhite : off);
        WWifiBold(w, cx, cy, lv.wifiConnected ? WifiLevel(lv.wifiSignal) : 0,
                  lv.wifi == 1 ? kWInk : kWWhite);
        title(L"Wi-Fi", r.X + 43, r.Y + 18.5f, r.Width - 50);
        PCWSTR sub = lv.wifi == 0 ? Tr(L"Off", L"Mati")
                     : !lv.wifiConnected ? Tr(L"Not connected", L"Tidak terhubung")
                     : lv.ssid.empty() ? Tr(L"Connected", L"Terhubung") : lv.ssid.c_str();
        WText(w, sub, r.X + 43, r.Y + 24, r.Width - 51, 15, 9, FontStyleRegular, kWDim);
    }
    {   // Bluetooth and AirDrop: the whole button turns white.
        const bool bt = lv.bt == 1, drop = (NearbyMode() != 0);
        const PointF a = mid(kCtBt), b = mid(kCtDrop);
        add(t[kCtBt], kActBluetooth, 1);
        if (bt) {
            WCircle(w, a.X, a.Y, u, kWWhite);
        }
        WBluetooth(w, a.X, a.Y, bt ? kWInk : kWWhite);
        add(t[kCtDrop], kActAirDrop, 1);
        if (drop) {
            WCircle(w, b.X, b.Y, u, kWWhite);
        }
        WRings(w, b.X, b.Y, 11, false, drop ? kWInk : kWWhite);
    }
    {   // Now Playing.
        const RectF r = t[kCtMedia];
        WCover(w, media.art.get(), r.X + 11, r.Y + 11, 34);
        const float tw = r.Width - 20;
        if (media.has) {
            title(media.title.empty() ? Tr(L"Unknown", L"Tanpa judul") : media.title.c_str(),
                  r.X + 11, r.Y + 57, tw);
            WText(w, media.artist.c_str(), r.X + 11, r.Y + 62.5f, tw, 15, 9, FontStyleRegular, kWDim);
        } else {
            title(Tr(L"Not Playing", L"Tidak Diputar"), r.X + 11, r.Y + 57, tw);
        }
        for (int i = 0; i < 3; i++) {
            const float cx = r.X + 24 + i * 31, cy = r.Y + 91;
            add(RectF(cx - 13, cy - 13, 26, 26), kActMediaPrev + i, 1);
            WMediaButton(w, cx, cy, i, media.playing, media.has ? kWWhite : kWDim);
        }
    }
    {   // Focus, Stage Manager and Screen Mirroring.
        const RectF r = t[kCtFocus];
        add(r, kActFocus, 0, u / 2);
        WCircle(w, r.X + 25, r.Y + u / 2, 29, g_focusOn ? kWWhite : off);
        WMoon(w, r.X + 25, r.Y + u / 2, 7.2f, g_focusOn ? kWInk : kWWhite);
        title(Tr(L"Focus", L"Fokus"), r.X + 43, r.Y + u / 2, r.Width - 50);
        const PointF a = mid(kCtStage), b = mid(kCtMirror);
        add(t[kCtStage], kActStage, 1);
        WStage(w, a.X, a.Y);
        add(t[kCtMirror], kActMirror, 1);
        WMirror(w, b.X, b.Y);
    }
    auto slider = [&](RectF r, PCWSTR name, int act, int pct, float right) {
        title(name, r.X + 12, r.Y + 15, r.Width - 24);
        const float x = r.X + 29, cy = r.Y + 33, wd = r.Width - 29 - right, ht = 6.5f;
        add(RectF(x - 6, cy - 11, wd + 12, 22), act, 2);
        hot->back().track = RectF(x, cy - ht / 2, wd, ht);
        WFill(w, x, cy - ht / 2, wd, ht, ht / 2, off);
        WFill(w, x, cy - ht / 2, std::max(ht, wd * std::clamp(pct, 0, 100) / 100.0f), ht, ht / 2,
              kWWhite);
        return cy;
    };
    {
        const RectF r = t[kCtDisplay];
        const float cy = slider(r, Tr(L"Display", L"Layar"), kActBrightness, lv.brightness, 29);
        WSun(w, r.X + 17, cy, false);
        WSun(w, r.X + r.Width - 17, cy, true);
    }
    {
        const RectF r = t[kCtSound];
        const float cy = slider(r, Tr(L"Sound", L"Suara"), kActVolume, lv.muted ? 0 : lv.volume, 57);
        WSpeaker(w, r.X + 17.5f, cy, 0);
        WSpeaker(w, r.X + r.Width - 46, cy, 2);
        const float cx = r.X + r.Width - 21;
        add(RectF(cx - 10, cy - 10, 20, 20), kActOutput, 1);
        WCircle(w, cx, cy, 20, off);
        WRings(w, cx, cy, 5.6f, true, kWWhite);
    }
    {
        const int mask = CcButtons();
        for (int i = 0, at = 0; i < kCcButtonCount && at < 4; i++) {
            if (!(mask >> i & 1)) {
                continue;
            }
            const PointF c = mid(kCtRound + at);
            add(t[kCtRound + at++], kCcButtonActs[i], 1);
            const bool on = (kCcButtonActs[i] == kActTimer && TimerRunning()) ||
                            (kCcButtonActs[i] == kActMicMute && lv.micMuted);
            if (on) {
                WCircle(w, c.X, c.Y, u, kWWhite);
            }
            DrawCcButton(w, i, c.X, c.Y, on ? kWInk : kWWhite);
        }
    }
    {
        const RectF r = t[kCtEdit];
        add(r, kActEditControls, 0, r.Height / 2);
        WText(w, Tr(L"Edit Controls", L"Edit Kontrol"), r.X, r.Y - 0.5f, r.Width, r.Height, 9.5f,
              FontStyleRegular, kWWhite, 1, true);
    }
    WHighlight(w, *hot, hover);
    for (WHot& h : *hot) {
        for (RectF* r : {&h.r, &h.track}) {
            *r = {r->X * kCcZoom, r->Y * kCcZoom, r->Width * kCcZoom, r->Height * kCcZoom};
        }
        h.radius *= kCcZoom;
    }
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
        kClockClass, kWidgetClass, kNotchClass, kLabelClass, L"#32768", L"Shell_TrayWnd",
        L"WindhawkMacTahoeSpotlight", L"WindhawkMacTahoePopover", L"WindhawkMacTahoeShot",
        L"WindhawkMacTahoeOverlay", L"WindhawkMacTahoeAppLock", L"WindhawkMacTahoeLights",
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
    // A helper program inside its app's folder (Windhawk's window) goes by the
    // app's name.
    path = LockFaceExe(path);
    exe = path.substr(path.find_last_of(L"\\/") + 1);
    lower = path;
    for (auto& c : lower) {
        c = towlower(c);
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

PCWSTR const* OwnViews(std::wstring const& app);

bool RenderTopBar(SysStats const& st, LiveStatus const& lv, SYSTEMTIME const& now,
                  int monW, float s, std::vector<WHot>* hot, int hover, ClockImage* out) {
    hot->clear();
    using namespace Gdiplus;
    // Over an app like the panels; on the bare desktop as the wallpaper needs.
    const bool app = g_s.menuOnTop && !g_menuOnDesktop;
    WidgetTheme wt(app, app || g_macStyle == 3 ? GlassLight(true) : g_wallTopBright.load());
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
    // Sequoia and Leopard keep a solid bar on the desktop too; Tahoe and Golden Gate are clear.
    if (!app && (g_macStyle == 2 || g_macStyle == 3)) {
        if (g_macStyle == 3) {  // Leopard: a light grey gradient bar.
            LinearGradientBrush back(PointF(0, 0), PointF(0, (REAL)H), Color(245, 246, 246, 246),
                                     Color(245, 214, 214, 214));
            g.FillRectangle(&back, 0, 0, W, H);
        } else {
            SolidBrush back(LightNow() ? Color(190, 236, 236, 240) : Color(175, 30, 30, 36));
            g.FillRectangle(&back, 0, 0, W, H);
        }
        SolidBrush line(LightNow() ? Color(55, 0, 0, 0) : Color(40, 255, 255, 255));
        g.FillRectangle(&line, 0.0f, (float)H - std::max(1.0f, s * 0.6f), (float)W, std::max(1.0f, s * 0.6f));
    }
    if (app) {
        const GlassTone c = GlassPalette(LightNow(), true);
        SolidBrush back(LightNow() || g_widgetStyle == 3 || g_widgetStyle == 1
                            ? Color(236, c.r, c.g, c.b)
                            : Color(222, 16, 17, 21));
        g.FillRectangle(&back, 0, 0, W, H);
        SolidBrush line(LightNow() ? Color(40, 0, 0, 0) : Color(40, 255, 255, 255));
        g.FillRectangle(&line, 0.0f, (float)H - std::max(1.0f, s * 0.6f), (float)W,
                        std::max(1.0f, s * 0.6f));
    }
    // Clickable spots get an invisible fill (alpha 1) so the window takes
    // clicks there; everywhere else clicks reach the desktop.
    auto addHot = [&](float hx, float hw, int act) {
        WHot h;
        h.r = RectF(hx, 0, hw, hDip);
        h.action = act;
        h.radius = 7;
        hot->push_back(h);
        WFill(w, hx, 0, hw, hDip, 0, Color(1, 0, 0, 0));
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
        h.r = RectF(0, 0, ax + aw + 7, hDip);
        h.action = g_s.menuMenus ? kActMenuApple : kActPowerMenu;
        h.radius = 7;
        hot->push_back(h);
        WFill(w, 0, 0, ax + aw + 7, hDip, 0, Color(1, 0, 0, 0));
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
            const bool own = !g_menuOnDesktop && g_menuTarget &&
                             GetPropW(g_menuTarget, L"MacamMacApp");
            const bool finder = g_menuOnDesktop || (own && g_menuApp == L"Finder");
            if ((m.desktopOnly && !finder) || (m.act == kActMenuView && own && !finder &&
                                                !OwnViews(g_menuApp))) {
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
        addHot(rx - tw - 8, tw + 14, kActNotif);
        WText(w, dt.c_str(), rx - tw - 4, 0, tw + 8, hDip, 10.5f, FontStyleRegular, kWWhite, 2);
        rx -= tw + 22;
    }
    auto icon = [&](int act) {
        addHot(rx - 13.5f, 27, act);
        float cx = rx;
        rx -= 27;
        return cx;
    };
    DrawControlCenterIcon(w, icon(kActQuick), cy, kWWhite);
    WGlyph(w, 0xE721, icon(kActSearch), cy, 11.5f, kWWhite);
    if (!lv.lang.empty()) {
        const float cx = icon(kActLang), bw = 17, bh = 12.5f;
        WFill(w, cx - bw / 2, cy - bh / 2, bw, bh, 3, kWWhite);
        WText(w, lv.lang.substr(0, 2).c_str(), cx - bw / 2, cy - bh / 2, bw, bh, 8.5f,
              FontStyleBold, kWInk, 1);
    }
    {
        float cx = icon(kActWifiMenu);
        // The strength of the current network is always visible, like in macOS.
        if (lv.wifiConnected) {
            WWifi(w, cx, cy, 11.5f, lv.wifiSignal, kWWhite);
        } else {
            WGlyph(w, 0xE701, cx, cy, 11.5f, kWFaint);
        }
    }
    {
        // Widgets button: shows or hides both desktop widgets.
        const float cx = icon(kActWidgetsToggle), d = 4.6f, gap = 1.5f;
        const Color c = g_widgetsShown ? kWWhite : kWFaint;
        for (int i = 0; i < 4; i++) {
            WFill(w, cx - d - gap / 2 + (i % 2) * (d + gap), cy - d - gap / 2 + (i / 2) * (d + gap),
                  d, d, 1.4f, c);
        }
    }
    if (st.battery >= 0) {
        WGlyph(w, BatteryGlyph(st.battery, st.charging), icon(kActBattery), cy, 13, kWWhite);
    }
    WHighlight(w, *hot, hover);
    return WidgetToImage(bmp.get(), out);
}

// The panels opened over the desktop widgets are the same see-through glass: a
// widget under one would show through and make it darker than the widgets. The
// covered part of the widget is left out instead.
enum { kOverPop = 0, kOverSpot, kOverNotch };
struct GlassOver {
    std::vector<RECT> boxes;  // Rounded boxes, in screen pixels.
    int radius = 0;
};
[[clang::no_destroy]] GlassOver g_over3[3];

void CutUnderPanels(uint32_t* px, int w, int h, POINT pos) {
    for (auto const& o : g_over3) {
        for (RECT const& g : o.boxes) {
            const int r = std::max(1, o.radius);
            for (int y = std::max<int>(0, g.top - pos.y); y < std::min<int>(h, g.bottom - pos.y);
                 y++) {
                // Rounded corners: the row starts further in near the ends.
                const int sy = y + pos.y;
                const int d = std::max<int>(r - (sy - g.top), r - (g.bottom - 1 - sy));
                const int in = d > 0 ? r - (int)std::sqrt((double)std::max(0, r * r - d * d)) : 0;
                const int x0 = std::max<int>(0, g.left + in - pos.x),
                          x1 = std::min<int>(w, g.right - in - pos.x);
                if (x1 > x0) {
                    memset(px + (size_t)y * w + x0, 0, (size_t)(x1 - x0) * 4);
                }
            }
        }
    }
}

void ShowWidgetImage(HWND hwnd, ClockImage const& img, POINT pos, bool widget = false) {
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
        if (widget) {
            CutUnderPanels((uint32_t*)bits, img.w, img.h, pos);
        }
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

const UINT kWmTileMenu = WM_APP + 44;  // wParam: the window to move.
const UINT kWmAppBar = WM_APP + 43;  // App bar notifications (menu bar).

// Spotlight: a glass search field like the one macOS shows in the middle of
// the screen.
const float kSpotW = 360, kSpotH = 38;

void SiriOrb(WPaint& w, float cx, float cy, float d, float phase);

bool RenderSpotlight(float s, std::vector<WHot>* hot, int hover, ClockImage* out) {
    hot->clear();
    using namespace Gdiplus;
    WidgetTheme wt;
    const float P = kShadowPad;
    const int W = (int)std::ceil((kSpotW + 2 * P) * s), H = (int)std::ceil((kSpotH + 2 * P) * s);
    auto bmp = WGlassCanvas(W, H, s, {RectF(P, P, kSpotW, kSpotH)}, kSpotH / 2, 128, 0, true);
    Graphics g(bmp.get());
    WPaint w = WBegin(&g, s);
    WHot h;
    h.r = RectF(P, P, kSpotW, kSpotH);
    h.action = kActSearch;
    h.radius = kSpotH / 2;
    hot->push_back(h);
    // The assistant lives in this field: its mark shows here all the time.
    const bool siriOn = SiriOn();
    if (siriOn) {
        SiriOrb(w, P + 22, P + kSpotH / 2, 20, 0);
    } else {
        WGlyph(w, 0xE721, P + 22, P + kSpotH / 2, 13, kWDim);
    }
    WText(w, siriOn ? Tr(L"Ask or search", L"Tanya atau cari") : Tr(L"Search", L"Cari"), P + 40, P,
          kSpotW - 56, kSpotH, 12.5f, FontStyleRegular, kWDim);
    if (siriOn) {
        WGlyph(w, 0xE720, P + kSpotW - 24, P + kSpotH / 2, 13, kWDim);
        WHot mic;  // The microphone: open and listen at once.
        mic.r = RectF(P + kSpotW - 40, P + (kSpotH - 32) / 2, 32, 32);
        mic.action = kActSearchVoice;
        mic.shape = 1;
        hot->push_back(mic);
    }
    WHighlight(w, *hot, hover);
    return WidgetToImage(bmp.get(), out);
}

// Springy boxes: a pointed or pressed spot bulges out and wobbles back,
// drawn as a slightly bigger copy of itself over the plain image.
// Draws spot r a little bigger (k) over img, clearing the plain one first so
// see-through glass doesn't show it twice.
bool g_spotOpen = false;  // The Spotlight panel is up: the pill steps aside.

void JellyBulge(ClockImage* img, Gdiplus::RectF r, float k, float s) {
    using namespace Gdiplus;
    ClockImage src = *img;
    Bitmap from(src.w, src.h, src.w * 4, PixelFormat32bppPARGB, (BYTE*)src.px.data());
    Bitmap to(img->w, img->h, img->w * 4, PixelFormat32bppPARGB, (BYTE*)img->px.data());
    Graphics g(&to);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
    g.SetCompositingQuality(CompositingQualityHighQuality);
    const float x = r.X * s, y = r.Y * s, wd = r.Width * s, ht = r.Height * s;
    const float cx = x + wd / 2, cy = y + ht / 2;
    g.SetCompositingMode(CompositingModeSourceCopy);
    SolidBrush clear(Color(0, 0, 0, 0));
    g.FillRectangle(&clear, x, y, wd, ht);
    g.SetCompositingMode(CompositingModeSourceOver);
    g.DrawImage(&from, RectF(cx - wd * k / 2, cy - ht * k / 2, wd * k, ht * k), x, y, wd, ht,
                UnitPixel);
}

// Springy boxes: pointed or pressed spots bulge out and wobble back, then the
// outer boxes around them do the same.
void ComposeJelly(WidgetsState* ws, int wi, ClockImage* frame) {
    *frame = ws->base[wi];
    if (!g_s.jelly || frame->px.empty()) {
        return;
    }
    auto const& hot = ws->hot[wi];
    auto const& panels = ws->panels[wi];
    auto const& sp = ws->springs[wi];
    for (size_t i = 0; i < sp.size(); i++) {
        if (sp[i].x <= 1.001f) {
            continue;
        }
        if (i < hot.size()) {
            Gdiplus::RectF r = hot[i].r;
            r.Inflate(2, 2);
            JellyBulge(frame, r, sp[i].x, ws->s);
        }
    }
    for (size_t j = 0; j < panels.size() && hot.size() + j < sp.size(); j++) {
        float k = sp[hot.size() + j].x;
        if (k > 1.001f) {
            Gdiplus::RectF r = panels[j];
            r.Inflate(1, 1);
            JellyBulge(frame, r, k, ws->s);
        }
    }
}

void ShowWidgetFrame(WidgetsState* ws, int wi, HWND hwnd, ClockImage&& img, POINT pos) {
    ws->base[wi] = std::move(img);
    ws->basePos[wi] = pos;
    ws->springs[wi].resize(ws->hot[wi].size() + ws->panels[wi].size());
    ClockImage frame;
    ComposeJelly(ws, wi, &frame);
    ShowWidgetImage(hwnd, frame, pos, true);
}

HWND WidgetHwnd(WidgetsState* ws, int wi) {
    return wi == 0 ? ws->left : wi == 1 ? ws->right : wi == 2 ? ws->top
           : wi == 3 ? ws->center : ws->face;
}

// The widgets on the desktop that can be dragged and hidden.
bool IsDesktopWidget(int wi) {
    return wi == 0 || wi == 1 || wi == 3 || wi == 4;
}

const UINT_PTR kJellyTimerId = 7;

// New targets for the springs of a widget window: the pointed spot bulges a
// little, a pressed one more.
void JellyTargets(WidgetsState* ws, int wi, int pressed) {
    if (!g_s.jelly || wi == 2) {
        return;
    }
    auto& sp = ws->springs[wi];
    auto const& hot = ws->hot[wi];
    auto const& panels = ws->panels[wi];
    sp.resize(hot.size() + panels.size());
    bool moving = false;
    for (size_t i = 0; i < sp.size(); i++) {
        float t = 1;
        if (i < hot.size()) {
            int act = hot[i].action;
            if (act != kActVolume && act != kActBrightness) {
                if ((int)i == pressed) {
                    t = 1.075f;
                    sp[i].v += 1.2f;
                } else if ((int)i == ws->hover[wi]) {
                    t = 1.03f;
                }
            }
        } else {
            // Outer boxes: a smaller, slower-looking bulge (they're big).
            int j = (int)(i - hot.size());
            if (j == ws->panelDown[wi]) {
                t = 1.022f;
                if (sp[i].target < 1.02f) {
                    sp[i].v += 0.45f;
                }
            } else if (j == ws->panelHover[wi]) {
                t = 1.01f;
            }
        }
        sp[i].target = t;
        moving |= std::fabs(sp[i].x - t) > 0.001f || std::fabs(sp[i].v) > 0.01f;
    }
    if (moving && !ws->jellyTimer[wi]) {
        ws->jellyTimer[wi] = true;
        ws->jellyTick[wi] = GetTickCount64();
        SetTimer(WidgetHwnd(ws, wi), kJellyTimerId, 15, nullptr);
    }
}

// The outer box under a point (client pixels), or -1.
int PanelHitTest(WidgetsState* ws, int wi, LPARAM lp) {
    float x = GET_X_LPARAM(lp) / ws->s, y = GET_Y_LPARAM(lp) / ws->s;
    auto const& panels = ws->panels[wi];
    for (int i = 0; i < (int)panels.size(); i++) {
        auto const& r = panels[i];
        if (x >= r.X && x < r.X + r.Width && y >= r.Y && y < r.Y + r.Height) {
            return i;
        }
    }
    return -1;
}

// One animation frame: an underdamped spring, so it wobbles before settling.
void JellyStep(WidgetsState* ws, int wi) {
    HWND hwnd = WidgetHwnd(ws, wi);
    ULONGLONG now = GetTickCount64();
    float dt = std::clamp((now - ws->jellyTick[wi]) / 1000.0f, 0.001f, 0.05f);
    ws->jellyTick[wi] = now;
    bool moving = false;
    for (auto& sp : ws->springs[wi]) {
        // Small sub-steps keep the spring stable.
        for (int k = 0; k < 4; k++) {
            float h = dt / 4;
            float a = -560.0f * (sp.x - sp.target) - 15.0f * sp.v;
            sp.v += a * h;
            sp.x += sp.v * h;
        }
        if (std::fabs(sp.x - sp.target) < 0.0008f && std::fabs(sp.v) < 0.01f) {
            sp.x = sp.target;
            sp.v = 0;
        } else {
            moving = true;
        }
    }
    if ((IsDesktopWidget(wi) && !WidgetsOn()) || (wi == 1 && g_ccOpen) || (wi == 3 && g_notchCovers)) {
        KillTimer(hwnd, kJellyTimerId);  // Hidden meanwhile: don't bring it back.
        ws->jellyTimer[wi] = false;
        return;
    }
    ClockImage frame;
    ComposeJelly(ws, wi, &frame);
    if (!frame.px.empty() && !(wi == 3 && g_spotOpen)) {
        ShowWidgetImage(hwnd, frame, ws->basePos[wi], true);
    }
    if (!moving) {
        KillTimer(hwnd, kJellyTimerId);
        ws->jellyTimer[wi] = false;
    }
}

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

void NotchZOrder();

// Where a desktop widget's window goes without being moved by the user
// (0: bottom left, 1: top right, under the menu bar, 4: above the first).
POINT WidgetHome(int wi, RECT const& mon, float s, int w, int h) {
    const int pad = (int)std::lround(kShadowPad * s);
    if (wi == 3) {
        // The search field: centered, under the big clock.
        int clockBottom = mon.top + (int)std::lround(240 * s);
        RECT cr;
        if (g_s.desktopClock && g_clockWnd && IsWindowVisible(g_clockWnd) &&
            GetWindowRect(g_clockWnd, &cr)) {
            clockBottom = cr.bottom;
        }
        return {(mon.left + mon.right - w) / 2, clockBottom + (int)std::lround(6 * s)};
    }
    if (wi == 4) {
        const float grid = (3 * kTileH + 2 * kTileGap) * kLeftZoom + kTileGap;
        return {mon.left + (int)std::lround(56 * s) - pad,
                mon.bottom - (int)std::lround((56 + grid) * s) + pad - h};
    }
    return wi == 0 ? POINT{mon.left + (int)std::lround(56 * s) - pad,
                           mon.bottom - (int)std::lround(56 * s) + pad - h}
                   : POINT{mon.right - (int)std::lround(12 * s) + pad - w,
                           mon.top + (int)std::lround(32 * s) - pad};
}

// With the user's move, always whole on the screen and below the menu bar (a
// widget can't get lost past an edge or after a resolution change).
POINT WidgetPlace(int wi, RECT const& mon, float s, int w, int h, float offX, float offY) {
    POINT p = WidgetHome(wi, mon, s, w, h);
    const int pad = (int)std::lround(kShadowPad * s), m = (int)std::lround(6 * s);
    const int minX = mon.left + m - pad, maxX = mon.right - m + pad - w;
    const int minY = mon.top + (int)std::lround(30 * s) - pad, maxY = mon.bottom - m + pad - h;
    p.x = std::clamp<int>(p.x + (int)std::lround(offX * s), minX, std::max(minX, maxX));
    p.y = std::clamp<int>(p.y + (int)std::lround(offY * s), minY, std::max(minY, maxY));
    return p;
}

void MeasureWallpaper() {
    static FILETIME seen{};
    PWSTR dir = nullptr;
    std::wstring path;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &dir))) {
        path = std::wstring(dir) + L"\\Microsoft\\Windows\\Themes\\TranscodedWallpaper";
    }
    CoTaskMemFree(dir);
    WIN32_FILE_ATTRIBUTE_DATA d{};
    if (path.empty() || !GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &d) ||
        CompareFileTime(&d.ftLastWriteTime, &seen) == 0) {
        return;
    }
    Gdiplus::Bitmap src(path.c_str());
    if (src.GetLastStatus() != Gdiplus::Ok) {
        return;  // Being written: the next second.
    }
    seen = d.ftLastWriteTime;
    const int W = 32, H = 20;
    Gdiplus::Bitmap to(W, H, PixelFormat32bppRGB);
    Gdiplus::Graphics g(&to);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBilinear);
    g.DrawImage(&src, 0, 0, W, H);
    double sum[3]{}, top = 0;
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            Gdiplus::Color c;
            to.GetPixel(x, y, &c);
            sum[0] += c.GetR();
            sum[1] += c.GetG();
            sum[2] += c.GetB();
            top += y ? 0 : (c.GetR() * 0.3 + c.GetG() * 0.59 + c.GetB() * 0.11) / W;
        }
    }
    const double most = std::max({sum[0], sum[1], sum[2], 1.0});
    auto hue = [&](int i) { return (uint32_t)std::lround(sum[i] / most * 255); };
    g_wallHue = hue(0) << 16 | hue(1) << 8 | hue(2);
    g_wallBright = (sum[0] * 0.3 + sum[1] * 0.59 + sum[2] * 0.11) / (W * H) > 150;
    g_wallTopBright = top > 150;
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

    MeasureWallpaper();
    // Appearance: Light, Dark or Auto (the mod writes the theme by the hour).
    // The widgets draw their glass and text to match, and redraw when it flips.
    {
        DWORD lt = 0, n = sizeof(lt);
        g_widgetLight = RegGetValueW(
                            HKEY_CURRENT_USER,
                            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &lt, &n) ==
                            ERROR_SUCCESS &&
                        lt != 0;
    }
    WCHAR common[260];
    swprintf_s(common, L"%u|%ld,%ld,%ld,%ld|b%d%d%d|c%d m%d d%d|v%d%d br%d|w%d%d%d%s|bt%d|dk%d|L%d%d%06x%d%d%06x%d|",
               dpi, mon.left, mon.top, mon.right, mon.bottom, st.battery, st.charging,
               st.saver, st.cpu, st.mem, st.disk, lv.volume, lv.muted, lv.brightness,
               lv.wifi, lv.wifiConnected, WifiLevel(lv.wifiSignal), lv.ssid.c_str(), lv.bt,
               lv.darkMode, (int)g_widgetLight, g_widgetStyle, g_widgetAccent,
               (int)g_wallBright, (int)g_wallTopBright, g_wallHue.load(), g_macStyle);

    // Left grid: bottom-left, its bottom close to the dock's.
    if (!WidgetsOn()) {
        ShowWindow(ws->left, SW_HIDE);
    } else {
        WCHAR k[300];
        swprintf_s(k, L"%s%u-%u-%u|%llu|h%d", common, now.wYear, now.wMonth, now.wDay,
                   st.uptimeMin, ws->hover[0]);
        if (force || ws->leftKey != k) {
            ClockImage img;
            if (RenderLeftGrid(st, lv, now, s, &ws->hot[0], ws->hover[0], &img)) {
                POINT pos = WidgetPlace(0, mon, s, img.w, img.h, g_widgetOffX[0], g_widgetOffY[0]);
                ws->panels[0] = {Gdiplus::RectF(kShadowPad * kLeftZoom, kShadowPad * kLeftZoom,
                                                (2 * kTileW + kTileGap) * kLeftZoom,
                                                (3 * kTileH + 2 * kTileGap) * kLeftZoom)};
                ShowWidgetFrame(ws, 0, ws->left, std::move(img), pos);
                ws->leftKey = k;
            }
        }
    }
    // Control Center: top-right, under the top bar.
    if (!WidgetsOn() || g_ccOpen) {
        ShowWindow(ws->right, SW_HIDE);
    } else {
        const CcMedia media = CurrentCcMedia();
        // A title can be any length: no fixed buffer.
        const std::wstring k = std::wstring(common) + L"|h" + std::to_wstring(ws->hover[1]) + L"|" +
                               media.title + L"|" + media.artist + L"|" +
                               std::to_wstring(media.has + media.playing * 2 + !!media.art * 4 +
                                               NearbyMode() * 8 + g_focusOn * 32 +
                                               TimerRunning() * 64 + lv.micMuted * 128 +
                                               CcButtons() * 256);
        if (force || ws->rightKey != k) {
            ClockImage img;
            if (RenderControlCenter(lv, media, s, &ws->hot[1], ws->hover[1], &img)) {
                POINT pos = WidgetPlace(1, mon, s, img.w, img.h, g_widgetOffX[1], g_widgetOffY[1]);
                ws->panels[1] = CcTiles();
                ShowWidgetFrame(ws, 1, ws->right, std::move(img), pos);
                ws->rightKey = k;
            }
        }
    }
    // Clock with hands: a new picture every second.
    if (!WidgetsOn()) {
        ShowWindow(ws->face, SW_HIDE);
        ws->faceKey.clear();
    } else if (ws->face && !(ws->movingWidget && GetCapture() == ws->face)) {
        WCHAR k[176];
        swprintf_s(k, L"%u|%ld,%ld,%ld,%ld|%u:%u:%u|L%d%d%06x%06x%d", dpi, mon.left, mon.top, mon.right,
                   mon.bottom, now.wHour, now.wMinute, now.wSecond, (int)g_widgetLight,
                   g_widgetStyle, g_widgetAccent, g_wallHue.load(), g_macStyle);
        if (force || ws->faceKey != k) {
            ClockImage img;
            if (RenderClockFace(now, s, &img)) {
                POINT pos = WidgetPlace(4, mon, s, img.w, img.h, g_widgetOffX[4], g_widgetOffY[4]);
                ws->panels[4] = {Gdiplus::RectF(kShadowPad, kShadowPad, kFaceSize, kFaceSize)};
                ShowWidgetFrame(ws, 4, ws->face, std::move(img), pos);
                ws->faceKey = k;
            }
        }
    }
    // Top bar.
    {
        CheckActiveAppGone();
        WCHAR k[400];
        swprintf_s(k, L"%s%u-%u-%u %u:%u|h%d|%s|%d|u%d%d|p%d%d|%s", common, now.wYear,
                   now.wMonth, now.wDay, now.wHour, now.wMinute, ws->hover[2],
                   g_menuApp.c_str(), g_menuOnDesktop, lv.updates, lv.reboot, lv.mic, lv.cam,
                   lv.lang.c_str());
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
    // Spotlight: centered, under the big clock (or high up without it).
    if (ws->center) {
        if (!g_s.spotlight || g_spotOpen || g_notchCovers) {
            ShowWindow(ws->center, SW_HIDE);
            ws->centerKey.clear();
        } else {
            int clockBottom = mon.top + (int)std::lround(240 * s);
            RECT cr;
            if (g_s.desktopClock && g_clockWnd && IsWindowVisible(g_clockWnd) &&
                GetWindowRect(g_clockWnd, &cr)) {
                clockBottom = cr.bottom;
            }
            WCHAR k[300];
            swprintf_s(k, L"%s|%d|h%d", common, clockBottom, ws->hover[3]);
            if (force || ws->centerKey != k) {
                ClockImage img;
                if (RenderSpotlight(s, &ws->hot[3], ws->hover[3], &img)) {
                    POINT pos = WidgetPlace(3, mon, s, img.w, img.h, g_widgetOffX[3],
                                            g_widgetOffY[3]);
                    ShowWidgetFrame(ws, 3, ws->center, std::move(img), pos);
                    ws->centerKey = k;
                }
            }
            PlaceClockZOrder(ws->center);
        }
    }
    PlaceClockZOrder(ws->left);
    PlaceClockZOrder(ws->right);
    PlaceClockZOrder(ws->face);
    if (ws->appbar && !ws->fullscreen) {
        if (!(GetWindowLongPtrW(ws->top, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
            SetWindowPos(ws->top, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    } else {
        PlaceClockZOrder(ws->top);
    }
    NotchZOrder();
}


WidgetsState* g_widgets = nullptr;  // Owned by the clock thread.

// Tells where an open panel's glass is (empty: closed), and draws the widgets
// it lies over, or lay over before, again.
void SetGlassOver(int slot, std::vector<RECT> boxes, int radius) {
    auto& o = g_over3[slot];
    if (o.radius == radius && o.boxes.size() == boxes.size() &&
        std::equal(boxes.begin(), boxes.end(), o.boxes.begin(),
                   [](RECT const& a, RECT const& b) { return EqualRect(&a, &b); })) {
        return;
    }
    std::vector<RECT> touched = o.boxes;
    touched.insert(touched.end(), boxes.begin(), boxes.end());
    o.boxes = std::move(boxes);
    o.radius = radius;
    WidgetsState* ws = g_widgets;
    if (!ws) {
        return;
    }
    for (int wi : {0, 1, 3, 4}) {
        HWND h = WidgetHwnd(ws, wi);
        if (!h || !IsWindowVisible(h) || ws->base[wi].px.empty()) {
            continue;
        }
        const POINT p = ws->basePos[wi];
        const RECT wr{p.x, p.y, p.x + ws->base[wi].w, p.y + ws->base[wi].h};
        RECT both;
        if (std::any_of(touched.begin(), touched.end(),
                        [&](RECT const& r) { return IntersectRect(&both, &r, &wr); })) {
            ClockImage frame;
            ComposeJelly(ws, wi, &frame);
            ShowWidgetImage(h, frame, p, true);
        }
    }
}

// Boxes given in DIPs from a window at pos.
void SetGlassOver(int slot, POINT pos, float s, std::vector<Gdiplus::RectF> const& boxes,
                  float radius) {
    std::vector<RECT> px;
    for (auto const& b : boxes) {
        px.push_back({pos.x + (int)std::lround(b.X * s), pos.y + (int)std::lround(b.Y * s),
                      pos.x + (int)std::lround((b.X + b.Width) * s),
                      pos.y + (int)std::lround((b.Y + b.Height) * s)});
    }
    SetGlassOver(slot, std::move(px), (int)std::lround(radius * s));
}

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

void LaunchAppArg(std::wstring const& arg) {
    if (arg.find(L"windows.immersivecontrolpanel") != std::wstring::npos &&
        OpenMacApp(L"System Settings.exe", L"general")) {
        return;
    }
    ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(), nullptr, SW_SHOWNORMAL);
}

std::wstring KnownDir(REFKNOWNFOLDERID id) {
    PWSTR p = nullptr;
    std::wstring d;
    if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &p)) && p) {
        d = p;
    }
    CoTaskMemFree(p);
    return d;
}

// The newest entries of Windows' list of recent files, as their shortcuts.
std::vector<std::wstring> RecentFiles(size_t max) {
    std::vector<std::pair<ULONGLONG, std::wstring>> all;
    const std::wstring dir = KnownDir(FOLDERID_Recent) + L"\\";
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"*.lnk").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!wcsstr(fd.cFileName, L"ms-")) {  // Not the entries of Windows' own pages.
                all.push_back({((ULONGLONG)fd.ftLastWriteTime.dwHighDateTime << 32) |
                                   fd.ftLastWriteTime.dwLowDateTime,
                               dir + fd.cFileName});
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    std::sort(all.rbegin(), all.rend());
    std::vector<std::wstring> r;
    for (size_t i = 0; i < all.size() && i < max; i++) {
        r.push_back(all[i].second);
    }
    return r;
}

// Puts a window in a part of its screen: x, y, w, h in halves (0, 1, 2);
// w 0: centered at its own size.
bool LightFrame(HWND h, RECT* r);
void TileWindow(HWND h, int x, int y, int w, int ht) {
    if (!IsWindow(h)) {
        return;
    }
    if (IsZoomed(h)) {
        ShowWindow(h, SW_RESTORE);
    }
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi);
    const RECT& a = mi.rcWork;
    RECT o{}, v{};
    GetWindowRect(h, &o);
    v = o;
    if (GetPropW(h, L"MacamMacApp")) {
        const int m = MulDiv(26, GetDpiForWindow(h), 96);  // The room for its shadow.
        InflateRect(&v, -m, -m);
    } else {
        // Windows' windows have see-through borders around the visible frame.
        LightFrame(h, &v);
    }
    const int W = a.right - a.left, H = a.bottom - a.top;
    RECT t;
    if (!w) {
        const int vw = std::min<int>(v.right - v.left, W), vh = std::min<int>(v.bottom - v.top, H);
        t.left = a.left + (W - vw) / 2;
        t.top = a.top + (H - vh) / 2;
        t.right = t.left + vw;
        t.bottom = t.top + vh;
    } else {
        t = {a.left + W * x / 2, a.top + H * y / 2, a.left + W * (x + w) / 2,
             a.top + H * (y + ht) / 2};
    }
    SetWindowPos(h, nullptr, t.left - (v.left - o.left), t.top - (v.top - o.top),
                 (t.right - t.left) + (o.right - o.left) - (v.right - v.left),
                 (t.bottom - t.top) + (o.bottom - o.top) - (v.bottom - v.top),
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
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
// Spotlight: a search panel like on macOS and iPad. Type to find apps (all
// of them, Store apps included, from the Apps folder), then search the web
// or the files on this PC. Runs on the clock thread.
const wchar_t kSpotClass[] = L"WindhawkMacTahoeSpotlight";
const GUID kFOLDERID_AppsFolderX = {
    0x1e87508d, 0x89c2, 0x42f0, {0x8a, 0x7e, 0x64, 0x5a, 0x0f, 0x50, 0xca, 0x58}};
const GUID kBHID_EnumItemsX = {
    0x94f60519, 0x2850, 0x4924, {0xaa, 0x5a, 0xd1, 0x5e, 0x84, 0x86, 0x80, 0x39}};
const GUID kIID_IShellItemX = {
    0x43826d1e, 0xe718, 0x42ee, {0xbc, 0x55, 0xa1, 0xe2, 0x61, 0xc3, 0x7b, 0xfe}};
const GUID kIID_IEnumShellItemsX = {
    0x70629033, 0xe363, 0x4a28, {0xa5, 0x67, 0x0d, 0xb7, 0x80, 0x06, 0xe6, 0xd7}};
// Same size as the search field on the desktop: it opens right in place.
const float kSpotPanelW = kSpotW, kSpotFieldH = kSpotH, kSpotRowH = 40;
const int kSpotMaxApps = 6;

struct SpotApp {
    std::wstring name, lower, target;
};

struct SpotRow {
    int kind = 0;  // 0 app, 1 web, 2 files.
    std::wstring title, sub, target;
};

// A Siri-style command understood in the Spotlight field (see SiriParse).
enum SiriKind {
    kSiriNone = 0,
    kSiriApp,
    kSiriSong,
    kSiriMedia,
    kSiriVolume,
    kSiriWifi,
    kSiriBt,
    kSiriDark,
    kSiriShot,
    kSiriLock,
    kSiriSettings,
    kSiriInfo,
    kSiriUrl,     // A web page, a search or a folder (target).
    kSiriTimer,   // Countdown in the notch (arg seconds).
    kSiriPower,   // 0 sleep, 1 restart, 2 shut down.
    kSiriBright,  // Brightness 0..100, -2 up, -3 down.
    kSiriEvent,   // Add an event (target title, when).
    kSiriLaunchpad,
    kSiriMission,
    kSiriEventClear,
};

struct SiriCmd {
    int kind = kSiriNone;
    int arg = 0;
    std::wstring text, target;
    ULONGLONG when = 0;  // Events: the start (UTC file time).
};

struct SpotState {
    HWND hwnd = nullptr;
    std::wstring query;
    SiriCmd siri;
    ULONGLONG siriRun = 0;  // When Enter started the command (0: not yet).
    int voice = 0;          // 1 listening, 2 writing it down, 5 AI thinking; 3/4/6 a message.
    std::wstring answer;    // The AI's answer, shown in the panel.
    float voiceLevel = 0;   // Loudness now, 0..1, for the bars.
    std::vector<SpotRow> rows;
    int sel = 0, hover = -1;
    bool caret = true;
    float s = 1;
    POINT pos{};
    std::vector<SpotApp> apps;
    ULONGLONG appsTick = 0;
    std::unordered_map<std::wstring, std::shared_ptr<HdIcon>> icons;
};
SpotState g_spot;

std::wstring LowerStr(std::wstring v) {
    for (auto& c : v) {
        c = towlower(c);
    }
    return v;
}

void SpotLoadApps() {
    const ULONGLONG now = GetTickCount64();
    if (!g_spot.apps.empty() && now - g_spot.appsTick < 5 * 60 * 1000) {
        return;
    }
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    std::vector<SpotApp> apps;
    IShellItem* folder = nullptr;
    if (SUCCEEDED(SHGetKnownFolderItem(kFOLDERID_AppsFolderX, KF_FLAG_DEFAULT, nullptr,
                                       kIID_IShellItemX, (void**)&folder)) &&
        folder) {
        IEnumShellItems* en = nullptr;
        if (SUCCEEDED(folder->BindToHandler(nullptr, kBHID_EnumItemsX, kIID_IEnumShellItemsX,
                                            (void**)&en)) &&
            en) {
            IShellItem* item = nullptr;
            while (apps.size() < 3000 && en->Next(1, &item, nullptr) == S_OK && item) {
                PWSTR name = nullptr, parse = nullptr;
                if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) &&
                    SUCCEEDED(item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &parse)) &&
                    name && parse && *name && *parse) {
                    SpotApp a;
                    a.name = name;
                    a.lower = LowerStr(a.name);
                    a.target = parse;
                    // Uninstallers and readmes aren't what anyone looks for.
                    if (a.lower.find(L"uninstall") == std::wstring::npos) {
                        apps.push_back(std::move(a));
                    }
                }
                CoTaskMemFree(name);
                CoTaskMemFree(parse);
                item->Release();
                item = nullptr;
            }
            en->Release();
        }
        folder->Release();
    }
    if (SUCCEEDED(co)) {
        CoUninitialize();
    }
    // Only the first of a name is shown: ours before the one Windows has.
    auto theirs = [](SpotApp const& a) { return a.target.find(L"\\Macam Mac\\") == a.target.npos; };
    std::sort(apps.begin(), apps.end(), [&](SpotApp const& a, SpotApp const& b) {
        return a.lower != b.lower ? a.lower < b.lower : theirs(a) < theirs(b);
    });
    g_spot.apps = std::move(apps);
    g_spot.appsTick = now;
}

std::wstring SiriClean(std::wstring q);

void SpotFindRows() {
    g_spot.rows.clear();
    g_spot.sel = 0;
    std::wstring q = SiriClean(g_spot.query);  // "Spotify." from voice typing finds Spotify
    if (q.empty()) {
        return;
    }
    const std::wstring lq = LowerStr(q);
    // Best first: the name starts with it, then a word does, then anywhere.
    std::vector<std::pair<int, SpotApp const*>> found;
    for (auto const& a : g_spot.apps) {
        size_t at = a.lower.find(lq);
        if (at == std::wstring::npos) {
            continue;
        }
        int score = at == 0 ? 0 : (iswalnum(a.lower[at - 1]) ? 2 : 1);
        found.push_back({score, &a});
    }
    std::stable_sort(found.begin(), found.end(), [](auto const& x, auto const& y) {
        if (x.first != y.first) {
            return x.first < y.first;
        }
        return x.second->name.size() < y.second->name.size();
    });
    std::unordered_set<std::wstring> seen;
    for (auto const& f : found) {
        if ((int)g_spot.rows.size() >= kSpotMaxApps) {
            break;
        }
        if (!seen.insert(f.second->lower).second) {
            continue;
        }
        SpotRow r;
        r.kind = 0;
        r.title = f.second->name;
        r.sub = Tr(L"Application", L"Aplikasi");
        r.target = f.second->target;
        g_spot.rows.push_back(std::move(r));
    }
    SpotRow web;
    web.kind = 1;
    web.title = std::wstring(Tr(L"Search the web for “", L"Cari di web “")) + q + L"”";
    web.sub = L"Web";
    web.target = q;
    g_spot.rows.push_back(web);
    SpotRow files;
    files.kind = 2;
    files.title = std::wstring(Tr(L"Search files for “", L"Cari file “")) + q + L"”";
    files.sub = Tr(L"This PC", L"PC ini");
    files.target = q;
    g_spot.rows.push_back(files);
}

std::wstring UrlEncode(std::wstring const& v) {
    int n = WideCharToMultiByte(CP_UTF8, 0, v.c_str(), (int)v.size(), nullptr, 0, nullptr,
                                nullptr);
    std::string u(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, v.c_str(), (int)v.size(), u.data(), n, nullptr, nullptr);
    std::wstring out;
    for (unsigned char c : u) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out += (wchar_t)c;
        } else if (c == ' ') {
            out += L'+';
        } else {
            WCHAR b[4];
            swprintf_s(b, L"%%%02X", c);
            out += b;
        }
    }
    return out;
}

void CloseSpotlight() {
    if (g_spot.hwnd) {
        HWND h = g_spot.hwnd;
        g_spot.hwnd = nullptr;
        DestroyWindow(h);
        SetGlassOver(kOverSpot, {}, 0);
    }
    if (g_spotOpen) {
        g_spotOpen = false;
        if (g_widgets) {
            g_widgets->centerKey.clear();
            UpdateWidgets(g_widgets, false);
        }
    }
}

void SpotLaunch(int i) {
    if (i < 0 || i >= (int)g_spot.rows.size()) {
        return;
    }
    SpotRow r = g_spot.rows[i];
    CloseSpotlight();
    if (r.kind == 0) {
        std::wstring arg = L"shell:AppsFolder\\" + r.target;
        LaunchAppArg(arg);
    } else if (r.kind == 1) {
        std::wstring url = L"https://www.google.com/search?q=" + UrlEncode(r.target);
        ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    } else {
        WCHAR home[MAX_PATH] = L"";
        GetEnvironmentVariableW(L"USERPROFILE", home, MAX_PATH);
        std::wstring ms = L"search-ms:query=" + UrlEncode(r.target) +
                          L"&crumb=location:" + UrlEncode(home);
        ShellExecuteW(nullptr, L"open", ms.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    }
}

// Siri in the Spotlight field: plain commands, in Indonesian or English,
// run right here without an AI service ("buka whatsapp", "putar lagu ...",
// "volume 50", "matikan wifi", "mode gelap", "jam berapa" ...).
std::wstring SiriTrim(std::wstring v) {
    while (!v.empty() && iswspace(v.back())) {
        v.pop_back();
    }
    while (!v.empty() && iswspace(v.front())) {
        v.erase(0, 1);
    }
    return v;
}

// The words after one of the prefixes ("buka " ...), from the original text.
bool SiriAfter(std::wstring const& lq, std::wstring const& q,
               std::initializer_list<PCWSTR> prefixes, std::wstring* rest) {
    for (PCWSTR pre : prefixes) {
        size_t n = wcslen(pre);
        if (lq.size() > n && lq.compare(0, n, pre) == 0) {
            *rest = SiriTrim(q.substr(n));
            if (!rest->empty()) {
                return true;
            }
        }
    }
    return false;
}

bool SiriIs(std::wstring const& lq, std::initializer_list<PCWSTR> words) {
    for (PCWSTR w : words) {
        if (lq == w) {
            return true;
        }
    }
    return false;
}

bool SiriHas(std::wstring const& lq, PCWSTR word) {
    return lq.find(word) != std::wstring::npos;
}

SpotApp const* SiriFindApp(std::wstring const& name) {
    const std::wstring ln = LowerStr(name);
    SpotApp const* best = nullptr;
    int bestScore = 99;
    for (auto const& a : g_spot.apps) {
        size_t at = a.lower.find(ln);
        if (at == std::wstring::npos) {
            continue;
        }
        int score = a.lower == ln ? 0 : at == 0 ? 1 : (iswalnum(a.lower[at - 1]) ? 3 : 2);
        if (!best || score < bestScore ||
            (score == bestScore && a.name.size() < best->name.size())) {
            best = &a;
            bestScore = score;
        }
    }
    return best;
}

// Events for the notch calendar: read from the Windows calendar when it can
// be, plus the ones added with the assistant ("acara rapat jam 15"), kept in
// the mod's storage. Times are UTC file times.
struct DayEvent {
    ULONGLONG ft = 0;
    std::wstring title;
    bool allDay = false;
};
std::mutex g_evLock;
std::vector<DayEvent> g_evStore, g_evLocal;
bool g_evStoreOk = false;

ULONGLONG NowFt() {
    FILETIME f;
    GetSystemTimeAsFileTime(&f);
    return ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime;
}

// Local time of day as a UTC file time, days from today.
ULONGLONG LocalFt(int days, int hh, int mm) {
    SYSTEMTIME lt;
    GetLocalTime(&lt);
    lt.wHour = (WORD)hh;
    lt.wMinute = (WORD)mm;
    lt.wSecond = 0;
    lt.wMilliseconds = 0;
    SYSTEMTIME ut;
    TzSpecificLocalTimeToSystemTime(nullptr, &lt, &ut);
    FILETIME f;
    SystemTimeToFileTime(&ut, &f);
    return ((((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime) +
            (ULONGLONG)(LONGLONG)days * 864000000000ULL);
}

SYSTEMTIME FtToLocal(ULONGLONG v) {
    FILETIME f{(DWORD)v, (DWORD)(v >> 32)};
    SYSTEMTIME ut{}, lt{};
    FileTimeToSystemTime(&f, &ut);
    SystemTimeToTzSpecificLocalTime(nullptr, &ut, &lt);
    return lt;
}

// Kept per user, one value per event ("ft|title") plus a count, so that
// every storage (registry or portable INI) holds them.
const int kEvMax = 200;

void SaveLocalEvents() {
    const ULONGLONG old = NowFt() - 864000000000ULL;  // Older than a day: dropped.
    std::vector<DayEvent> keep;
    {
        std::lock_guard<std::mutex> lock(g_evLock);
        for (auto const& e : g_evLocal) {
            if (e.ft > old && (int)keep.size() < kEvMax) {
                keep.push_back(e);
            }
        }
        g_evLocal = keep;
    }
    const std::wstring countName = UserValueName(L"evCount");
    const int before = std::max(0, Wh_GetIntValue(countName.c_str(), 0));
    for (int i = 0; i < (int)keep.size(); i++) {
        std::wstring t = keep[i].title;
        std::replace(t.begin(), t.end(), L'\n', L' ');
        std::replace(t.begin(), t.end(), L'\r', L' ');
        if (t.size() > 200) {
            t.resize(200);
        }
        std::wstring v = std::to_wstring(keep[i].ft) + L"|" + t;
        Wh_SetStringValue(UserValueName((L"ev" + std::to_wstring(i)).c_str()).c_str(), v.c_str());
    }
    for (int i = (int)keep.size(); i < before; i++) {
        Wh_DeleteValue(UserValueName((L"ev" + std::to_wstring(i)).c_str()).c_str());
    }
    Wh_SetIntValue(countName.c_str(), (int)keep.size());
    FlushStorage();
}

void LoadLocalEvents() {
    const ULONGLONG old = NowFt() - 864000000000ULL;
    std::vector<DayEvent> out;
    const int n = std::clamp(Wh_GetIntValue(UserValueName(L"evCount").c_str(), 0), 0, kEvMax);
    for (int i = 0; i < n; i++) {
        WCHAR buf[512] = L"";
        Wh_GetStringValue(UserValueName((L"ev" + std::to_wstring(i)).c_str()).c_str(), buf,
                          ARRAYSIZE(buf));
        std::wstring l = buf;
        size_t bar = l.find(L'|');
        if (bar == std::wstring::npos) {
            continue;
        }
        DayEvent e;
        e.ft = wcstoull(l.c_str(), nullptr, 10);
        e.title = l.substr(bar + 1);
        if (e.ft > old && !e.title.empty()) {
            out.push_back(std::move(e));
        }
    }
    // The single-value format of earlier versions: read once, then dropped.
    {
        static WCHAR buf[16384];
        buf[0] = 0;
        if (Wh_GetStringValue(L"localEvents", buf, ARRAYSIZE(buf)) && buf[0]) {
            for (PCWSTR line = buf; *line;) {
                PCWSTR end = wcschr(line, L'\n');
                std::wstring l(line, end ? end - line : wcslen(line));
                size_t bar = l.find(L'|');
                if (bar != std::wstring::npos) {
                    DayEvent e;
                    e.ft = wcstoull(l.c_str(), nullptr, 10);
                    e.title = l.substr(bar + 1);
                    if (e.ft > old && !e.title.empty()) {
                        out.push_back(std::move(e));
                    }
                }
                if (!end) {
                    break;
                }
                line = end + 1;
            }
            Wh_DeleteValue(L"localEvents");
            std::sort(out.begin(), out.end(),
                      [](DayEvent const& x, DayEvent const& y) { return x.ft < y.ft; });
            {
                std::lock_guard<std::mutex> lock(g_evLock);
                g_evLocal = out;
            }
            SaveLocalEvents();
            return;
        }
    }
    std::lock_guard<std::mutex> lock(g_evLock);
    g_evLocal = std::move(out);
}

// All known events, sorted.
std::vector<DayEvent> AllEvents() {
    std::lock_guard<std::mutex> lock(g_evLock);
    std::vector<DayEvent> v = g_evLocal;
    v.insert(v.end(), g_evStore.begin(), g_evStore.end());
    std::sort(v.begin(), v.end(), [](auto const& a, auto const& b) { return a.ft < b.ft; });
    return v;
}

// On the background worker: today's and tomorrow's events from the Windows
// calendar (when Windows lets this process read it).
void EvReadStore() {
    using namespace winrt::Windows::ApplicationModel::Appointments;
    std::vector<DayEvent> v;
    bool ok = false;
    try {
        auto store =
            AppointmentManager::RequestStoreAsync(AppointmentStoreAccessType::AllCalendarsReadOnly)
                .get();
        if (store) {
            FindAppointmentsOptions opt;
            opt.FetchProperties().Append(AppointmentProperties::Subject());
            opt.FetchProperties().Append(AppointmentProperties::AllDay());
            opt.FetchProperties().Append(AppointmentProperties::StartTime());
            opt.FetchProperties().Append(AppointmentProperties::Duration());
            opt.MaxCount(40);
            const ULONGLONG start = LocalFt(0, 0, 0);
            FILETIME sf{(DWORD)start, (DWORD)(start >> 32)};
            auto list = store.FindAppointmentsAsync(winrt::clock::from_file_time(sf),
                                                    std::chrono::hours(48), opt)
                            .get();
            for (auto const& a : list) {
                DayEvent e;
                FILETIME f = winrt::clock::to_file_time(a.StartTime());
                e.ft = ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime;
                e.title = a.Subject();
                e.allDay = a.AllDay();
                v.push_back(std::move(e));
            }
            ok = true;
        }
    } catch (...) {
    }
    std::lock_guard<std::mutex> lock(g_evLock);
    g_evStore = std::move(v);
    g_evStoreOk = ok;
}

// Known web sites for "buka youtube" and the like.
PCWSTR SiriSite(std::wstring const& ln) {
    static const struct {
        PCWSTR name, url;
    } kSites[] = {
        {L"youtube", L"https://www.youtube.com"},
        {L"google", L"https://www.google.com"},
        {L"gmail", L"https://mail.google.com"},
        {L"google maps", L"https://maps.google.com"},
        {L"maps", L"https://maps.google.com"},
        {L"peta", L"https://maps.google.com"},
        {L"google drive", L"https://drive.google.com"},
        {L"drive", L"https://drive.google.com"},
        {L"instagram", L"https://www.instagram.com"},
        {L"ig", L"https://www.instagram.com"},
        {L"facebook", L"https://www.facebook.com"},
        {L"fb", L"https://www.facebook.com"},
        {L"tiktok", L"https://www.tiktok.com"},
        {L"twitter", L"https://x.com"},
        {L"x", L"https://x.com"},
        {L"github", L"https://github.com"},
        {L"netflix", L"https://www.netflix.com"},
        {L"shopee", L"https://shopee.co.id"},
        {L"tokopedia", L"https://www.tokopedia.com"},
        {L"claude", L"https://claude.ai"},
        {L"chatgpt", L"https://chatgpt.com"},
        {L"wikipedia", L"https://id.wikipedia.org"},
        {L"whatsapp web", L"https://web.whatsapp.com"},
        {L"spotify web", L"https://open.spotify.com"},
    };
    for (auto const& k : kSites) {
        if (ln == k.name) {
            return k.url;
        }
    }
    return nullptr;
}

// Folders for "buka unduhan" and the like.
PCWSTR SiriFolder(std::wstring ln) {
    if (ln.rfind(L"folder ", 0) == 0) {
        ln = ln.substr(7);
    }
    static const struct {
        PCWSTR name, target;
    } kFolders[] = {
        {L"unduhan", L"shell:Downloads"},     {L"download", L"shell:Downloads"},
        {L"downloads", L"shell:Downloads"},   {L"dokumen", L"shell:Personal"},
        {L"documents", L"shell:Personal"},    {L"gambar", L"shell:My Pictures"},
        {L"foto", L"shell:My Pictures"},      {L"pictures", L"shell:My Pictures"},
        {L"musik", L"shell:My Music"},        {L"music", L"shell:My Music"},
        {L"video", L"shell:My Video"},        {L"videos", L"shell:My Video"},
        {L"desktop", L"shell:Desktop"},       {L"tempat sampah", L"shell:RecycleBinFolder"},
        {L"sampah", L"shell:RecycleBinFolder"}, {L"recycle bin", L"shell:RecycleBinFolder"},
        {L"screenshot", L"shell:My Pictures\\Screenshots"},
    };
    for (auto const& k : kFolders) {
        if (ln == k.name) {
            return k.target;
        }
    }
    return nullptr;
}

// Strips a trailing " di youtube" / " on google" style suffix.
bool SiriCutSuffix(std::wstring& v, std::initializer_list<PCWSTR> suffixes) {
    std::wstring lv = LowerStr(v);
    for (PCWSTR suf : suffixes) {
        size_t n = wcslen(suf);
        if (lv.size() > n && lv.compare(lv.size() - n, n, suf) == 0) {
            v = SiriTrim(v.substr(0, v.size() - n));
            return !v.empty();
        }
    }
    return false;
}

// Spoken or typed politely: "Tolong bukakan Spotify dong." -> "bukakan Spotify".
// Voice typing ends sentences with a full stop, which made "spotify." look like a web site.
std::wstring SiriClean(std::wstring q) {
    q = SiriTrim(q);
    while (!q.empty() && wcschr(L".,!?;:。", q.back())) {
        q = SiriTrim(q.substr(0, q.size() - 1));
    }
    // Whisper writes "bukakan" apart; "kan" was then read as part of the app name.
    for (PCWSTR split : {L"buka kan ", L"Buka kan ", L"buka in ", L"Buka in "}) {
        if (q.rfind(split, 0) == 0) {
            q = L"bukakan " + SiriTrim(q.substr(wcslen(split)));
        }
    }
    for (bool again = true; again;) {
        again = false;
        const std::wstring lq = LowerStr(q);
        for (PCWSTR pre : {L"tolong ", L"coba ", L"hei ", L"hey ", L"halo ", L"siri ",
                           L"ok ", L"oke ", L"please ", L"bisa ", L"bisakah "}) {
            size_t n = wcslen(pre);
            if (lq.size() > n && lq.compare(0, n, pre) == 0) {
                q = SiriTrim(q.substr(n));
                again = true;
                break;
            }
        }
        if (!again) {
            again = SiriCutSuffix(q, {L" dong", L" ya", L" yah", L" sekarang", L" please",
                                      L" untuk saya", L" buat aku", L" buat saya", L" sih"});
        }
    }
    return q;
}

// An app for a spoken name: "aplikasi spotify nya" still finds Spotify.
SpotApp const* SiriFindAppLoose(std::wstring name) {
    for (PCWSTR pre : {L"aplikasi ", L"app ", L"apps ", L"program "}) {
        if (LowerStr(name).rfind(pre, 0) == 0) {
            name = SiriTrim(name.substr(wcslen(pre)));
        }
    }
    SiriCutSuffix(name, {L"nya", L" aplikasi", L" app"});
    while (!name.empty()) {
        if (SpotApp const* a = SiriFindApp(name)) {
            return a;
        }
        size_t sp = name.find_last_of(L' ');  // Drop the last word and try again.
        if (sp == std::wstring::npos) {
            break;
        }
        name = SiriTrim(name.substr(0, sp));
    }
    return nullptr;
}

SiriCmd SiriParse(std::wstring const& query) {
    SiriCmd c;
    const std::wstring q = SiriClean(query);
    const std::wstring lq = LowerStr(q);
    std::wstring rest;
    if (lq.empty()) {
        return c;
    }
    // Music.
    if (SiriIs(lq, {L"jeda", L"pause", L"stop", L"berhenti", L"jeda lagu", L"jeda musik",
                    L"hentikan lagu", L"hentikan musik", L"stop music"})) {
        c = {kSiriMedia, VK_MEDIA_PLAY_PAUSE, Tr(L"Pausing the music", L"Menjeda musik")};
        return c;
    }
    if (SiriIs(lq, {L"putar", L"play", L"lanjutkan", L"lanjut", L"resume", L"putar musik",
                    L"putar lagu", L"lanjutkan lagu", L"lanjutkan musik"})) {
        c = {kSiriMedia, VK_MEDIA_PLAY_PAUSE, Tr(L"Playing the music", L"Memutar musik")};
        return c;
    }
    if (SiriIs(lq, {L"lagu berikutnya", L"berikutnya", L"selanjutnya", L"lagu selanjutnya",
                    L"next", L"next song", L"skip", L"lewati", L"ganti lagu"})) {
        c = {kSiriMedia, VK_MEDIA_NEXT_TRACK, Tr(L"Next song", L"Lagu berikutnya")};
        return c;
    }
    if (SiriIs(lq, {L"lagu sebelumnya", L"sebelumnya", L"previous", L"previous song",
                    L"prev", L"lagu tadi"})) {
        c = {kSiriMedia, VK_MEDIA_PREV_TRACK, Tr(L"Previous song", L"Lagu sebelumnya")};
        return c;
    }
    // YouTube: "putar X di youtube", "cari X di youtube", "youtube X".
    {
        std::wstring v;
        if ((SiriAfter(lq, q, {L"putar ", L"putarkan ", L"puterin ", L"cari ", L"tonton ",
                               L"play ", L"search ", L"watch "},
                       &v) &&
             SiriCutSuffix(v, {L" di youtube", L" on youtube", L" youtube", L" di yt"})) ||
            SiriAfter(lq, q, {L"youtube ", L"yt ", L"cari di youtube ", L"search youtube "},
                      &v)) {
            std::wstring enc = UrlEncode(v);
            c.kind = kSiriUrl;
            c.target = L"https://www.youtube.com/results?search_query=" + enc;
            c.text = std::wstring(Tr(L"Searching YouTube for “", L"Mencari di YouTube “")) + v +
                     L"”";
            return c;
        }
    }
    // Weather.
    if (SiriIs(lq, {L"cuaca", L"cuaca hari ini", L"cuaca sekarang", L"weather",
                    L"bagaimana cuaca", L"gimana cuaca", L"cuaca besok"})) {
        c.kind = kSiriUrl;
        c.target = L"https://www.google.com/search?q=" + UrlEncode(lq);
        c.text = Tr(L"Checking the weather", L"Melihat cuaca");
        return c;
    }
    if (SiriAfter(lq, q, {L"cuaca di ", L"cuaca ", L"weather in ", L"weather "}, &rest)) {
        c.kind = kSiriUrl;
        c.target = L"https://www.google.com/search?q=" + UrlEncode(L"cuaca " + rest);
        c.text = std::wstring(Tr(L"Weather in ", L"Cuaca di ")) + rest;
        return c;
    }
    if (SiriIs(lq, {L"launchpad", L"buka launchpad", L"semua aplikasi", L"daftar aplikasi",
                    L"all apps", L"show all apps", L"lihat semua aplikasi"})) {
        c = {kSiriLaunchpad, 0, L"Launchpad"};
        return c;
    }
    if (SiriIs(lq, {L"mission control", L"buka mission control", L"semua jendela",
                    L"lihat semua jendela", L"all windows", L"show all windows"})) {
        c = {kSiriMission, 0, L"Mission Control"};
        return c;
    }
    // Events: "acara hari ini", "acara rapat jam 15", "hapus acara".
    if (SiriIs(lq, {L"acara hari ini", L"jadwal hari ini", L"acara", L"jadwal",
                    L"agenda", L"agenda hari ini", L"ada acara apa", L"today's events"})) {
        std::wstring t;
        const SYSTEMTIME today = FtToLocal(NowFt());
        for (auto const& e : AllEvents()) {
            SYSTEMTIME lt = FtToLocal(e.ft);
            if (lt.wYear != today.wYear || lt.wMonth != today.wMonth || lt.wDay != today.wDay) {
                continue;
            }
            WCHAR one[160];
            if (e.allDay) {
                swprintf_s(one, L"%s%s", t.empty() ? L"" : L" · ", e.title.c_str());
            } else {
                swprintf_s(one, L"%s%02d.%02d %s", t.empty() ? L"" : L" · ", lt.wHour,
                           lt.wMinute, e.title.c_str());
            }
            t += one;
        }
        if (t.empty()) {
            t = Tr(L"Nothing for today", L"Tidak ada acara hari ini");
        }
        c = {kSiriInfo, 0, t};
        return c;
    }
    if (SiriIs(lq, {L"hapus acara", L"hapus semua acara", L"hapus jadwal", L"clear events"})) {
        c = {kSiriEventClear, 0, Tr(L"Events cleared", L"Acara dihapus")};
        return c;
    }
    {
        std::wstring v;
        if (SiriAfter(lq, q, {L"tambah acara ", L"catat acara ", L"acara ", L"jadwalkan ",
                              L"jadwal ", L"ingatkan ", L"ingatkan aku ", L"agenda ",
                              L"add event "},
                      &v)) {
            std::wstring lv = LowerStr(v);
            size_t j = lv.rfind(L" jam ");
            size_t jl = 5;
            if (j == std::wstring::npos) {
                j = lv.rfind(L" pukul ");
                jl = 7;
            }
            if (j == std::wstring::npos) {
                j = lv.rfind(L" at ");
                jl = 4;
            }
            if (j != std::wstring::npos) {
                std::wstring title = SiriTrim(v.substr(0, j));
                std::wstring tp = lv.substr(j + jl);
                const bool besok = SiriHas(lv, L"besok") || SiriHas(lv, L"tomorrow");
                for (PCWSTR w2 : {L" besok", L"besok ", L" tomorrow", L"tomorrow "}) {
                    std::wstring lt2 = LowerStr(title);
                    size_t k = lt2.find(w2);
                    if (k != std::wstring::npos) {
                        title.erase(k, wcslen(w2));
                    }
                }
                title = SiriTrim(title);
                int hh = -1, mm = 0;
                size_t i = 0;
                while (i < tp.size() && !iswdigit(tp[i])) {
                    i++;
                }
                if (i < tp.size()) {
                    hh = _wtoi(tp.c_str() + i);
                    while (i < tp.size() && iswdigit(tp[i])) {
                        i++;
                    }
                    if (i + 1 < tp.size() && (tp[i] == L':' || tp[i] == L'.') &&
                        iswdigit(tp[i + 1])) {
                        mm = _wtoi(tp.c_str() + i + 1);
                    }
                }
                if ((SiriHas(tp, L"sore") || SiriHas(tp, L"malam") || SiriHas(tp, L"pm")) &&
                    hh >= 1 && hh < 12) {
                    hh += 12;
                }
                if ((SiriHas(tp, L"pagi") || SiriHas(tp, L"am")) && hh == 12) {
                    hh = 0;
                }
                if (!title.empty() && hh >= 0 && hh < 24 && mm >= 0 && mm < 60) {
                    int day = besok ? 1 : 0;
                    ULONGLONG when = LocalFt(day, hh, mm);
                    if (!besok && when <= NowFt()) {
                        day = 1;
                        when = LocalFt(1, hh, mm);
                    }
                    WCHAR t[200];
                    swprintf_s(t, Tr(L"Added: “%s” %s %02d.%02d", L"Dicatat: “%s” %s %02d.%02d"),
                               title.c_str(),
                               day ? Tr(L"tomorrow", L"besok") : Tr(L"today", L"hari ini"), hh,
                               mm);
                    c = {kSiriEvent, 0, t, title, when};
                    return c;
                }
            }
        }
    }
    // Timer: "timer 5 menit", "ingatkan 10 menit lagi", "timer 30 detik".
    if (SiriIs(lq, {L"timer", L"set timer", L"pasang timer", L"mulai timer"})) {
        c = {kSiriTimer, 300, Tr(L"5-minute timer started", L"Timer 5 menit dimulai")};
        return c;
    }
    {
        std::wstring t;
        if (SiriAfter(lq, lq, {L"timer ", L"set timer ", L"pasang timer ", L"atur timer ",
                               L"mulai timer ", L"ingatkan ", L"hitung mundur ",
                               L"set a timer for ", L"set a timer ", L"remind me in "},
                      &t)) {
            size_t i = 0;
            while (i < t.size() && !iswdigit(t[i])) {
                i++;
            }
            int n = i < t.size() ? _wtoi(t.c_str() + i) : 0;
            int unit = 60;
            PCWSTR uid = L"menit", uen = L"minute";
            if (SiriHas(t, L"detik") || SiriHas(t, L"sec")) {
                unit = 1;
                uid = L"detik";
                uen = L"second";
            } else if (SiriHas(t, L"jam") || SiriHas(t, L"hour")) {
                unit = 3600;
                uid = L"jam";
                uen = L"hour";
            }
            if (n > 0 && n * unit <= 24 * 3600) {
                WCHAR txt[96];
                if (wcscmp(Tr(L"en", L"id"), L"id") == 0) {
                    swprintf_s(txt, L"Timer %d %s dimulai \u00B7 lihat di notch", n, uid);
                } else {
                    swprintf_s(txt, L"%d-%s timer started \u00B7 see the notch", n, uen);
                }
                c = {kSiriTimer, n * unit, txt};
                return c;
            }
        }
    }
    // Power.
    if (SiriIs(lq, {L"tidur", L"sleep", L"mode tidur", L"tidurkan laptop", L"tidurkan",
                    L"sleep mode"})) {
        c = {kSiriPower, 0, Tr(L"Going to sleep", L"Laptop akan tidur")};
        return c;
    }
    if (SiriIs(lq, {L"restart", L"restart laptop", L"mulai ulang", L"nyalakan ulang",
                    L"restart komputer", L"reboot"})) {
        c = {kSiriPower, 1, Tr(L"Restart the computer?", L"Mulai ulang laptop?")};
        return c;
    }
    if (SiriIs(lq, {L"shutdown", L"shut down", L"matikan laptop", L"matikan komputer",
                    L"matikan pc", L"turn off the computer", L"power off"})) {
        c = {kSiriPower, 2, Tr(L"Shut down the computer?", L"Matikan laptop?")};
        return c;
    }
    // Brightness.
    {
        std::wstring nb;
        if (SiriAfter(lq, lq, {L"kecerahan ", L"brightness ", L"atur kecerahan ",
                               L"kecerahan layar ", L"set brightness "},
                      &nb)) {
            if (nb.rfind(L"ke ", 0) == 0) {
                nb = SiriTrim(nb.substr(3));
            }
            if (!nb.empty() && iswdigit(nb[0])) {
                int v = std::clamp(_wtoi(nb.c_str()), 0, 100);
                WCHAR t[64];
                swprintf_s(t, Tr(L"Brightness set to %d%%", L"Kecerahan diatur ke %d%%"), v);
                c = {kSiriBright, v, t};
                return c;
            }
        }
    }
    if (SiriIs(lq, {L"terangkan layar", L"terangkan", L"layar lebih terang", L"brighter",
                    L"naikkan kecerahan", L"tambah kecerahan"})) {
        c = {kSiriBright, -2, Tr(L"Brighter", L"Layar diterangkan")};
        return c;
    }
    if (SiriIs(lq, {L"redupkan layar", L"redupkan", L"layar lebih redup", L"dimmer",
                    L"turunkan kecerahan", L"kurangi kecerahan", L"gelapkan layar"})) {
        c = {kSiriBright, -3, Tr(L"Dimmer", L"Layar diredupkan")};
        return c;
    }
    // Battery.
    if (SiriIs(lq, {L"baterai", L"baterai berapa", L"sisa baterai", L"battery",
                    L"berapa baterai", L"cek baterai", L"batre"})) {
        SYSTEM_POWER_STATUS ps{};
        GetSystemPowerStatus(&ps);
        WCHAR t[96];
        if (ps.BatteryLifePercent > 100) {
            wcscpy_s(t, Tr(L"No battery found", L"Baterai tidak terbaca"));
        } else if (ps.ACLineStatus == 1) {
            swprintf_s(t, Tr(L"Battery %d%% \u00B7 charging", L"Baterai %d%% \u00B7 sedang diisi"),
                       ps.BatteryLifePercent);
        } else {
            swprintf_s(t, Tr(L"Battery %d%%", L"Baterai %d%%"), ps.BatteryLifePercent);
        }
        c = {kSiriInfo, 0, t};
        return c;
    }
    // Web search: "cari X", "google X", "cari X di google".
    {
        std::wstring v;
        if (SiriAfter(lq, q, {L"cari di google ", L"googling ", L"google ", L"cari ",
                              L"carikan ", L"search for ", L"search ", L"cari tahu "},
                      &v)) {
            SiriCutSuffix(v, {L" di google", L" on google", L" di internet"});
            c.kind = kSiriUrl;
            c.target = L"https://www.google.com/search?q=" + UrlEncode(v);
            c.text = std::wstring(Tr(L"Searching Google for “", L"Mencari di Google “")) + v +
                     L"”";
            return c;
        }
    }
    if (SiriAfter(lq, q, {L"putar lagu ", L"putarkan lagu ", L"puterin lagu ", L"putar ",
                          L"putarkan ", L"puterin ", L"mainkan ", L"play "},
                  &rest)) {
        c.kind = kSiriSong;
        c.target = rest;
        c.text = std::wstring(Tr(L"Playing “", L"Memutar “")) + rest +
                 Tr(L"” on Spotify", L"” di Spotify");
        return c;
    }
    // Volume.
    std::wstring num;
    if (SiriAfter(lq, lq, {L"volume ", L"suara ", L"atur volume ", L"set volume ",
                           L"volume ke ", L"atur suara "},
                  &num)) {
        if (num.rfind(L"ke ", 0) == 0) {
            num = SiriTrim(num.substr(3));
        }
        if (!num.empty() && iswdigit(num[0])) {
            int v = std::clamp(_wtoi(num.c_str()), 0, 100);
            WCHAR t[64];
            swprintf_s(t, Tr(L"Volume set to %d%%", L"Volume diatur ke %d%%"), v);
            c = {kSiriVolume, v, t};
            return c;
        }
    }
    if (SiriIs(lq, {L"keraskan", L"keraskan suara", L"besarkan suara", L"naikkan volume",
                    L"volume naik", L"louder", L"volume up", L"tambah volume"})) {
        c = {kSiriVolume, -2, Tr(L"Turning it up", L"Suara dikeraskan")};
        return c;
    }
    if (SiriIs(lq, {L"kecilkan", L"pelankan", L"kecilkan suara", L"pelankan suara",
                    L"turunkan volume", L"volume turun", L"quieter", L"volume down",
                    L"kurangi volume"})) {
        c = {kSiriVolume, -3, Tr(L"Turning it down", L"Suara dipelankan")};
        return c;
    }
    if (SiriIs(lq, {L"bisukan", L"mute", L"senyap", L"diam", L"matikan suara"})) {
        c = {kSiriVolume, 0, Tr(L"Sound off", L"Suara dibisukan")};
        return c;
    }
    // Radios.
    const bool on = SiriHas(lq, L"nyala") || SiriHas(lq, L"hidup") || SiriHas(lq, L"aktifkan") ||
                    SiriHas(lq, L" on") || lq.rfind(L"on ", 0) == 0 ||
                    lq.rfind(L"turn on", 0) == 0;
    const bool off = SiriHas(lq, L"mati") || SiriHas(lq, L"nonaktif") || SiriHas(lq, L" off") ||
                     lq.rfind(L"turn off", 0) == 0;
    if ((SiriHas(lq, L"wifi") || SiriHas(lq, L"wi-fi")) && on != off) {
        c = {kSiriWifi, on ? 1 : 0,
             on ? Tr(L"Turning Wi-Fi on", L"Menyalakan Wi-Fi")
                : Tr(L"Turning Wi-Fi off", L"Mematikan Wi-Fi")};
        return c;
    }
    if (SiriHas(lq, L"bluetooth") && on != off) {
        c = {kSiriBt, on ? 1 : 0,
             on ? Tr(L"Turning Bluetooth on", L"Menyalakan Bluetooth")
                : Tr(L"Turning Bluetooth off", L"Mematikan Bluetooth")};
        return c;
    }
    // Look, screen, lock.
    if (SiriIs(lq, {L"mode gelap", L"dark mode", L"gelap", L"tema gelap"})) {
        c = {kSiriDark, 1, Tr(L"Dark mode", L"Mode gelap")};
        return c;
    }
    if (SiriIs(lq, {L"mode terang", L"light mode", L"terang", L"tema terang"})) {
        c = {kSiriDark, 0, Tr(L"Light mode", L"Mode terang")};
        return c;
    }
    if (SiriIs(lq, {L"screenshot", L"tangkapan layar", L"ss", L"foto layar",
                    L"ambil screenshot", L"take a screenshot"})) {
        c = {kSiriShot, 0, Tr(L"Taking a screenshot", L"Mengambil tangkapan layar")};
        return c;
    }
    if (SiriIs(lq, {L"kunci layar", L"kunci", L"lock", L"lock screen", L"kunci laptop"})) {
        c = {kSiriLock, 0, Tr(L"Locking the screen", L"Mengunci layar")};
        return c;
    }
    if (SiriIs(lq, {L"pengaturan", L"settings", L"setelan", L"buka pengaturan",
                    L"open settings"})) {
        c = {kSiriSettings, 0, Tr(L"Opening Settings", L"Membuka Pengaturan")};
        return c;
    }
    // Questions answered right here.
    if (SiriIs(lq, {L"jam berapa", L"jam berapa sekarang", L"sekarang jam berapa", L"jam",
                    L"what time is it", L"time"})) {
        SYSTEMTIME st;
        GetLocalTime(&st);
        WCHAR t[64];
        swprintf_s(t, Tr(L"It's %02d:%02d", L"Sekarang pukul %02d.%02d"), st.wHour, st.wMinute);
        c = {kSiriInfo, 0, t};
        return c;
    }
    if (SiriIs(lq, {L"tanggal berapa", L"hari apa", L"hari ini hari apa", L"tanggal",
                    L"what day is it", L"date", L"hari ini tanggal berapa"})) {
        SYSTEMTIME st;
        GetLocalTime(&st);
        static PCWSTR const kDayId[] = {L"Minggu", L"Senin", L"Selasa", L"Rabu",
                                        L"Kamis",  L"Jumat", L"Sabtu"};
        static PCWSTR const kDayEn[] = {L"Sunday",   L"Monday", L"Tuesday", L"Wednesday",
                                        L"Thursday", L"Friday", L"Saturday"};
        static PCWSTR const kMonId[] = {L"Januari", L"Februari", L"Maret",     L"April",
                                        L"Mei",     L"Juni",     L"Juli",      L"Agustus",
                                        L"September", L"Oktober", L"November", L"Desember"};
        static PCWSTR const kMonEn[] = {L"January", L"February", L"March",     L"April",
                                        L"May",     L"June",     L"July",      L"August",
                                        L"September", L"October", L"November", L"December"};
        WCHAR t[96];
        if (wcscmp(Tr(L"en", L"id"), L"id") == 0) {
            swprintf_s(t, L"%s, %d %s %d", kDayId[st.wDayOfWeek], st.wDay, kMonId[st.wMonth - 1],
                       st.wYear);
        } else {
            swprintf_s(t, L"%s, %s %d, %d", kDayEn[st.wDayOfWeek], kMonEn[st.wMonth - 1],
                       st.wDay, st.wYear);
        }
        c = {kSiriInfo, 0, t};
        return c;
    }
    // Apps, folders and web sites.
    if (SiriAfter(lq, q, {L"buka ", L"bukain ", L"bukakan ", L"open ", L"jalankan ",
                          L"launch ", L"start "},
                  &rest)) {
        const std::wstring lr = LowerStr(rest);
        if (PCWSTR folder = SiriFolder(lr)) {
            c.kind = kSiriUrl;
            c.target = folder;
            c.text = std::wstring(Tr(L"Opening ", L"Membuka ")) + rest;
            return c;
        }
        SpotApp const* a = SiriFindAppLoose(rest);
        // A close app match wins; otherwise a known site; then any app.
        if (a && a->lower.rfind(lr, 0) == 0) {
            c.kind = kSiriApp;
            c.target = a->target;
            c.text = std::wstring(Tr(L"Opening ", L"Membuka ")) + a->name;
            return c;
        }
        std::wstring site = lr;
        SiriCutSuffix(site, {L" di browser", L" di chrome", L" web"});
        if (PCWSTR url = SiriSite(site)) {
            c.kind = kSiriUrl;
            c.target = url;
            c.text = std::wstring(Tr(L"Opening ", L"Membuka ")) + rest;
            return c;
        }
        if (site.find(L'.') != std::wstring::npos && site.find(L' ') == std::wstring::npos) {
            c.kind = kSiriUrl;
            c.target = site.rfind(L"http", 0) == 0 ? site : L"https://" + site;
            c.text = std::wstring(Tr(L"Opening ", L"Membuka ")) + site;
            return c;
        }
        if (a) {
            c.kind = kSiriApp;
            c.target = a->target;
            c.text = std::wstring(Tr(L"Opening ", L"Membuka ")) + a->name;
            return c;
        }
    }
    return c;
}

void NotchStartTimer(ULONGLONG ms);
void NotchRedraw();
void OpenLaunchpad();
void OpenMission();
void EnableShutdownPrivilege();
bool ConfirmPower(PCWSTR text);

void SiriRun(SiriCmd const& c) {
    switch (c.kind) {
        case kSiriUrl:
            ShellExecuteW(nullptr, L"open", c.target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            break;
        case kSiriLaunchpad:
            OpenLaunchpad();
            break;
        case kSiriMission:
            OpenMission();
            break;
        case kSiriTimer:
            NotchStartTimer((ULONGLONG)c.arg * 1000);
            break;
        case kSiriEvent: {
            {
                std::lock_guard<std::mutex> lock(g_evLock);
                g_evLocal.push_back({c.when, c.target, false});
                std::sort(g_evLocal.begin(), g_evLocal.end(),
                          [](auto const& a, auto const& b) { return a.ft < b.ft; });
            }
            SaveLocalEvents();
            NotchRedraw();
            break;
        }
        case kSiriEventClear:
            {
                std::lock_guard<std::mutex> lock(g_evLock);
                g_evLocal.clear();
            }
            SaveLocalEvents();
            NotchRedraw();
            break;
        case kSiriPower:
            if (c.arg == 0) {
                EnableShutdownPrivilege();
                SetSuspendState(FALSE, FALSE, FALSE);
            } else if (ConfirmPower(c.arg == 1 ? Tr(L"Restart the computer now?",
                                                    L"Mulai ulang laptop sekarang?")
                                               : Tr(L"Shut down the computer now?",
                                                    L"Matikan laptop sekarang?"))) {
                ShellExecuteW(nullptr, L"open", L"shutdown.exe",
                              c.arg == 1 ? L"/r /t 0" : L"/s /t 0", nullptr, SW_HIDE);
            }
            break;
        case kSiriBright: {
            int v = c.arg;
            if (v < 0) {
                int now;
                {
                    std::lock_guard<std::mutex> lock(g_liveLock);
                    now = g_live.brightness < 0 ? 50 : g_live.brightness;
                }
                v = std::clamp(now + (v == -2 ? 15 : -15), 0, 100);
            }
            {
                std::lock_guard<std::mutex> lock(g_liveLock);
                g_live.brightness = v;
            }
            {
                std::lock_guard<std::mutex> lock(g_liveWaitLock);
                g_livePendingBrightness = v;
            }
            g_liveWait.notify_all();
            break;
        }
        case kSiriApp: {
            std::wstring arg = L"shell:AppsFolder\\" + c.target;
            LaunchAppArg(arg);
            break;
        }
        case kSiriSong: {
            std::wstring enc = UrlEncode(c.target);
            for (size_t i = 0; (i = enc.find(L'+', i)) != std::wstring::npos;) {
                enc.replace(i, 1, L"%20");
            }
            std::wstring uri = L"spotify:search:" + enc;
            if ((INT_PTR)ShellExecuteW(nullptr, L"open", uri.c_str(), nullptr, nullptr,
                                       SW_SHOWNORMAL) <= 32) {
                std::wstring web = L"https://open.spotify.com/search/" + enc;
                ShellExecuteW(nullptr, L"open", web.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
            break;
        }
        case kSiriMedia:
            PressKeys({(WORD)c.arg});
            break;
        case kSiriVolume: {
            int v = c.arg;
            if (v < 0) {
                int now;
                {
                    std::lock_guard<std::mutex> lock(g_liveLock);
                    now = g_live.volume < 0 ? 50 : g_live.volume;
                }
                v = std::clamp(now + (v == -2 ? 10 : -10), 0, 100);
            }
            {
                std::lock_guard<std::mutex> lock(g_liveWaitLock);
                g_livePendingVolume = v;
            }
            g_liveWait.notify_all();
            break;
        }
        case kSiriWifi:
        case kSiriBt:
        case kSiriDark: {
            int cur;
            {
                std::lock_guard<std::mutex> lock(g_liveLock);
                cur = c.kind == kSiriWifi ? g_live.wifi
                      : c.kind == kSiriBt ? g_live.bt
                                          : (g_live.darkMode ? 1 : 0);
            }
            if (cur != c.arg) {
                QueueLiveCommand(c.kind == kSiriWifi ? kActWifi
                                 : c.kind == kSiriBt ? kActBluetooth
                                                     : kActDarkMode);
            }
            break;
        }
        case kSiriShot:
            Sleep(350);  // The panel is gone from the screen first.
            PressKeys({VK_LWIN, VK_SNAPSHOT});
            break;
        case kSiriLock:
            LockWorkStation();
            break;
        case kSiriSettings:
            OpenSettingsPage(L"general", L"ms-settings:");
            break;
    }
}

// The assistant's mark: a soft orb of three colored lights circling slowly
// (faster while a command runs).
const Gdiplus::Color kSiriClay(255, 94, 92, 230), kSiriClayLight(255, 170, 150, 255);

void SiriOrb(WPaint& w, float cx, float cy, float d, float phase) {
    using namespace Gdiplus;
    const float r = d / 2, rot = phase * 0.6f;
    GraphicsPath clip;
    clip.AddEllipse((cx - r) * w.s, (cy - r) * w.s, d * w.s, d * w.s);
    GraphicsState gs = w.g->Save();
    w.g->SetClip(&clip, CombineModeIntersect);
    SolidBrush base(Color(255, 40, 30, 90));
    w.g->FillEllipse(&base, (cx - r) * w.s, (cy - r) * w.s, d * w.s, d * w.s);
    const Color lights[3] = {Color(220, 64, 156, 255), Color(220, 255, 80, 170),
                             Color(220, 140, 90, 255)};
    for (int i = 0; i < 3; i++) {
        const float a = rot + i * 2.0944f;
        const float lx = cx + std::cos(a) * r * 0.38f, ly = cy + std::sin(a) * r * 0.38f;
        GraphicsPath lp;
        lp.AddEllipse((lx - r * 0.75f) * w.s, (ly - r * 0.75f) * w.s, r * 1.5f * w.s,
                      r * 1.5f * w.s);
        PathGradientBrush pb(&lp);
        pb.SetCenterColor(lights[i]);
        Color edge(0, lights[i].GetR(), lights[i].GetG(), lights[i].GetB());
        int n = 1;
        pb.SetSurroundColors(&edge, &n);
        w.g->FillPath(&pb, &lp);
    }
    GraphicsPath gp;
    gp.AddEllipse((cx - r * 0.45f) * w.s, (cy - r * 0.45f) * w.s, r * 0.9f * w.s, r * 0.9f * w.s);
    PathGradientBrush glow(&gp);
    glow.SetCenterColor(Color(200, 255, 255, 255));
    Color gedge(0, 255, 255, 255);
    int gn = 1;
    glow.SetSurroundColors(&gedge, &gn);
    w.g->FillPath(&glow, &gp);
    w.g->Restore(gs);
    Pen ring(Color(90, 255, 255, 255), std::max(1.0f, 0.8f * w.s));
    w.g->DrawEllipse(&ring, (cx - r + 0.4f) * w.s, (cy - r + 0.4f) * w.s, (d - 0.8f) * w.s,
                     (d - 0.8f) * w.s);
}

std::shared_ptr<HdIcon> SpotIcon(std::wstring const& target) {
    auto it = g_spot.icons.find(target);
    if (it != g_spot.icons.end()) {
        return it->second;
    }
    if (g_spot.icons.size() > 300) {
        g_spot.icons.clear();
    }
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    std::shared_ptr<HdIcon> ic;
    try {
        ic = LoadHdIcon(target);
    } catch (...) {
    }
    if (SUCCEEDED(co)) {
        CoUninitialize();
    }
    g_spot.icons[target] = ic;
    return ic;
}

const float kSiriReplyH = 74;

// shortcut: lines guessed from the length (~6.4 px a character at 13 px); measure if it clips.
int SpotAnswerLines() {
    const int perLine = (int)((kSpotPanelW - 40) / 6.4f);
    return std::clamp((int)(g_spot.answer.size() + perLine - 1) / perLine, 1, 9);
}

float SpotPanelH() {
    float h = kSpotFieldH;
    if (!g_spot.answer.empty() && !g_spot.voice) {
        return h + 18 + SpotAnswerLines() * 19 + 16;
    }
    if (g_spot.siri.kind || g_spot.voice) {
        return h + kSiriReplyH;
    }
    if (!g_spot.rows.empty()) {
        h += 8 + g_spot.rows.size() * kSpotRowH + 8;
    }
    return h;
}

void SpotRender() {
    if (!g_spot.hwnd) {
        return;
    }
    using namespace Gdiplus;
    WidgetTheme wt(true);
    const float s = g_spot.s, P = kShadowPad;
    const float ph = SpotPanelH();
    const int W = (int)std::ceil((kSpotPanelW + 2 * P) * s), H = (int)std::ceil((ph + 2 * P) * s);
    auto bmp = WGlassCanvas(W, H, s, {RectF(P, P, kSpotPanelW, ph)}, kSpotFieldH / 2, 128, 0, true);
    Graphics g(bmp.get());
    WPaint w = WBegin(&g, s);
    // Search field; a command turns it into Siri (orb and colored rim).
    const bool siri = g_spot.siri.kind != kSiriNone || g_spot.voice;
    const float phase = (float)(GetTickCount64() % 100000) / 1000.0f * (g_spot.siriRun ? 6 : 1.6f);
    if (siri) {
        GraphicsPath rim;
        WRounded(rim, RectF((P + 1) * s, (P + 1) * s, (kSpotPanelW - 2) * s, (kSpotFieldH - 2) * s),
                 (kSpotFieldH - 2) / 2 * s);
        LinearGradientBrush gb(PointF(P * s, 0), PointF((P + kSpotPanelW) * s, 0),
                               kSiriClayLight, kSiriClay);
        Pen pen(&gb, 2 * s);
        g.DrawPath(&pen, &rim);
        SiriOrb(w, P + 22, P + kSpotFieldH / 2, 20, phase);
    } else if (SiriOn()) {
        SiriOrb(w, P + 22, P + kSpotFieldH / 2, 20, phase);
    } else {
        WGlyph(w, 0xE721, P + 22, P + kSpotFieldH / 2, 13, kWDim);
    }
    // Microphone: the dock's own recorder (voice\dock_voice.py).
    if (SiriOn()) {
        WGlyph(w, 0xE720, P + kSpotPanelW - 24, P + kSpotFieldH / 2, 13,
               siri ? kSiriClayLight : kWDim);
    }
    const float tx = P + 40, tw = kSpotPanelW - 84;
    if (g_spot.voice == 5 && !g_spot.query.empty()) {
        WText(w, g_spot.query.c_str(), tx, P, tw, kSpotFieldH, 12.5f, FontStyleRegular, kWDim);
    } else if (g_spot.voice) {
        PCWSTR say = g_spot.voice == 1   ? Tr(L"Listening…", L"Mendengarkan…")
                     : g_spot.voice == 2 ? Tr(L"Writing it down…", L"Memproses…")
                     : g_spot.voice == 5 ? Tr(L"Thinking…", L"Berpikir…")
                     : g_spot.voice == 3 ? Tr(L"Didn't hear anything", L"Tidak terdengar suara")
                     : g_spot.voice == 6 ? Tr(L"The AI didn't answer", L"AI tidak menjawab")
                                         : Tr(L"The recorder isn't running", L"Perekam belum jalan");
        WText(w, say, tx, P, tw, kSpotFieldH, 12.5f, FontStyleRegular,
              g_spot.voice <= 2 || g_spot.voice == 5 ? kWWhite : kWDim);
    } else if (g_spot.query.empty()) {
        WText(w, Tr(L"Ask or search", L"Tanya atau cari"), tx, P, tw, kSpotFieldH,
              12.5f, FontStyleRegular, kWFaint);
    } else {
        WText(w, g_spot.query.c_str(), tx, P, tw, kSpotFieldH, 12.5f, FontStyleRegular, kWWhite);
    }
    if (g_spot.caret && !g_spot.voice) {
        float cw = 0;
        if (!g_spot.query.empty()) {
            Font f(w.text.get(), 12.5f * s, FontStyleRegular, UnitPixel);
            StringFormat fmt(StringFormat::GenericTypographic());
            fmt.SetFormatFlags(fmt.GetFormatFlags() | StringFormatFlagsMeasureTrailingSpaces);
            RectF bb;
            g.MeasureString(g_spot.query.c_str(), -1, &f, PointF(0, 0), &fmt, &bb);
            cw = std::min(bb.Width / s, tw - 4);
        }
        WFill(w, tx + cw + 1, P + 10, 1.5f, kSpotFieldH - 20, 0.75f, kWBlue);
    }
    if (g_spot.voice) {
        // Recorder: bars that follow the voice, in the assistant's clay colors.
        const float y = P + kSpotFieldH, cy = y + kSiriReplyH / 2, n = 23, bw = 4, gap = 4;
        const float x0 = P + (kSpotPanelW - (n * bw + (n - 1) * gap)) / 2;
        const float t = (float)(GetTickCount64() % 100000) / 1000.0f;
        LinearGradientBrush gb(PointF(x0 * s, 0), PointF((x0 + n * (bw + gap)) * s, 0),
                               kSiriClayLight, kSiriClay);
        for (int i = 0; i < (int)n; i++) {
            const float mid = 1 - std::fabs(i - (n - 1) / 2) / ((n - 1) / 2);  // tall middle
            float a = g_spot.voice == 1 ? 0.12f + g_spot.voiceLevel * (0.35f + 0.65f * mid)
                    : g_spot.voice == 2 || g_spot.voice == 5 ? 0.25f + 0.2f * mid : 0.08f;
            a *= 0.75f + 0.25f * std::sin(t * 9 + i * 0.7f);
            const float bh = std::max(4.0f, a * (kSiriReplyH - 24));
            GraphicsPath bar;
            WRounded(bar, RectF((x0 + i * (bw + gap)) * s, (cy - bh / 2) * s, bw * s, bh * s),
                     bw / 2 * s);
            g.FillPath(&gb, &bar);
        }
    } else if (!g_spot.answer.empty()) {
        const float y = P + kSpotFieldH;
        WFill(w, P + 16, y, kSpotPanelW - 32, 1, 0, WTint(40));
        Font f(w.text.get(), 13 * s, FontStyleRegular, UnitPixel);
        SolidBrush b(kWWhite);
        StringFormat fmt;
        fmt.SetTrimming(StringTrimmingEllipsisWord);
        g.DrawString(g_spot.answer.c_str(), -1, &f,
                     RectF((P + 20) * s, (y + 12) * s, (kSpotPanelW - 40) * s,
                           (SpotAnswerLines() * 19 + 6) * s),
                     &fmt, &b);
    } else if (siri) {
        const float y = P + kSpotFieldH;
        WText(w, g_spot.siri.text.c_str(), P + 20, y + 8, kSpotPanelW - 40, 32, 15,
              FontStyleRegular, kWWhite, 1);
        const float bw = 120, bx = P + (kSpotPanelW - bw) / 2, by = y + 48;
        if (g_spot.siriRun) {
            float t = std::min(1.0f, (GetTickCount64() - g_spot.siriRun) / 550.0f);
            WFill(w, bx, by, bw, 4, 2, WTint(50));
            LinearGradientBrush gb(PointF(bx * s, 0), PointF((bx + bw) * s, 0),
                                   kSiriClayLight, kSiriClay);
            GraphicsPath bar;
            WRounded(bar, RectF(bx * s, by * s, std::max(4.0f, bw * t) * s, 4 * s), 2 * s);
            g.FillPath(&gb, &bar);
        } else {
            WText(w, Tr(L"Press Enter", L"Tekan Enter"), P + 20, by - 8, kSpotPanelW - 40, 20,
                  10.5f, FontStyleRegular, kWDim, 1);
        }
    }
    // Results.
    if (!siri && !g_spot.rows.empty()) {
        WFill(w, P + 16, P + kSpotFieldH, kSpotPanelW - 32, 1, 0, WTint(40));
        float y = P + kSpotFieldH + 8;
        for (int i = 0; i < (int)g_spot.rows.size(); i++, y += kSpotRowH) {
            auto const& r = g_spot.rows[i];
            if (i == g_spot.sel) {
                WFill(w, P + 6, y + 2, kSpotPanelW - 12, kSpotRowH - 4, 9, kWBlue);
            } else if (i == g_spot.hover) {
                WFill(w, P + 6, y + 2, kSpotPanelW - 12, kSpotRowH - 4, 9,
                      WTint(30));
            }
            const float icx = P + 30, icy = y + kSpotRowH / 2;
            bool drawn = false;
            if (r.kind == 0) {
                auto ic = SpotIcon(r.target);
                if (ic && !ic->failed && ic->w > 0) {
                    Bitmap ib(ic->w, ic->h, ic->w * 4, PixelFormat32bppPARGB,
                              (BYTE*)ic->px.data());
                    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
                    g.DrawImage(&ib, RectF((icx - 13) * s, (icy - 13) * s, 26 * s, 26 * s));
                    drawn = true;
                }
            }
            if (!drawn) {
                wchar_t gl = r.kind == 1 ? 0xE774 : r.kind == 2 ? 0xE8B7 : 0xE71D;
                WGlyph(w, gl, icx, icy, 14, kWWhite);
            }
            WText(w, r.title.c_str(), P + 52, y, kSpotPanelW - 52 - 104, kSpotRowH, 12,
                  FontStyleRegular, kWWhite);
            WText(w, r.sub.c_str(), P + kSpotPanelW - 110, y, 96, kSpotRowH, 10,
                  FontStyleRegular, i == g_spot.sel ? kWWhite : kWDim, 2);
        }
    }
    ClockImage img;
    if (WidgetToImage(bmp.get(), &img)) {
        ShowWidgetImage(g_spot.hwnd, img, g_spot.pos);
        SetGlassOver(kOverSpot, g_spot.pos, s, {RectF(P, P, kSpotPanelW, ph)}, kSpotFieldH / 2);
    }
}

int SpotRowAt(LPARAM lp) {
    const float s = g_spot.s, P = kShadowPad;
    float x = GET_X_LPARAM(lp) / s, y = GET_Y_LPARAM(lp) / s;
    if (x < P + 8 || x > P + kSpotPanelW - 8) {
        return -1;
    }
    float top = P + kSpotFieldH + 8;
    if (y < top) {
        return -1;
    }
    int i = (int)((y - top) / kSpotRowH);
    return i < (int)g_spot.rows.size() ? i : -1;
}

void SpotQueryChanged() {
    g_spot.answer.clear();
    SpotFindRows();
    g_spot.siri = SiriParse(g_spot.query);
    g_spot.siriRun = 0;
    g_spot.hover = -1;
    g_spot.caret = true;
    SetTimer(g_spot.hwnd, 1, 530, nullptr);
    SpotRender();
}

// The mic: voice\dock_voice.py (in the background, with Whisper) records one command and
// sends the words back here (kVoiceMsg, WM_COPYDATA). Windows' own speech recognition
// knows English only on this PC.
const UINT kVoiceMsg = WM_APP + 0x5A1;
const ULONG_PTR kVoiceText = 0x55565458;

void SpotVoiceNote(int kind) {  // 3: nothing heard, 4: recorder not running
    g_spot.voice = kind;
    KillTimer(g_spot.hwnd, 4);
    SetTimer(g_spot.hwnd, 3, 2600, nullptr);
    SpotRender();
}

const ULONG_PTR kAiCmd = 0x41494331, kAiAnswer = 0x41494132;

// What the dock's own commands don't cover goes to the AI (voice\\dock_voice.py):
// the query and the app names in voice\\dock-ask.txt, then its event.
// Returns false when it isn't running (the caller searches the web instead).
// The query and the app names, one per line (the recorder reads the names too).
bool SpotWriteAsk(std::wstring const& query) {
    // shortcut: fixed folder (this project's voice\\); make it a setting if it moves.
    WCHAR path[MAX_PATH];
    ExpandEnvironmentStringsW(L"%USERPROFILE%\\Documents\\MACAM-MACAM\\WindhawkMacDock\\voice\\dock-ask.txt", path,
                              MAX_PATH);
    std::wstring body = L"\uFEFF" + query + L"\n";
    for (auto const& a : g_spot.apps) {
        body += a.name + L"\n";
    }
    HANDLE f = CreateFileW(path, GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD wrote = 0;
    WriteFile(f, body.data(), (DWORD)(body.size() * sizeof(wchar_t)), &wrote, nullptr);
    CloseHandle(f);
    return true;
}

bool SpotAsk() {
    HANDLE ev = OpenEventW(EVENT_MODIFY_STATE, FALSE, L"Local\\DockAskListen");
    if (!ev) {
        return false;
    }
    if (!SpotWriteAsk(SiriClean(g_spot.query))) {
        CloseHandle(ev);
        return false;
    }
    SetEvent(ev);
    CloseHandle(ev);
    g_spot.answer.clear();
    g_spot.rows.clear();
    g_spot.voice = 5;
    g_spot.voiceLevel = 0;
    SetTimer(g_spot.hwnd, 4, 33, nullptr);
    SetTimer(g_spot.hwnd, 5, 25000, nullptr);  // No answer by then: say so.
    SpotRender();
    return true;
}

void SpotStartVoice() {
    if (!g_spot.hwnd || !SiriOn()) {
        return;
    }
    g_spot.query.clear();
    g_spot.rows.clear();
    g_spot.siri = SiriCmd{};
    g_spot.siriRun = 0;
    g_spot.voiceLevel = 0;
    HANDLE ev = OpenEventW(EVENT_MODIFY_STATE, FALSE, L"Local\\DockVoiceListen");
    if (!ev) {
        SpotVoiceNote(4);
        return;
    }
    SpotWriteAsk(L"");  // Gemini hears the recording knowing the app names.
    SetEvent(ev);
    CloseHandle(ev);
    g_spot.voice = 1;
    KillTimer(g_spot.hwnd, 3);
    SetTimer(g_spot.hwnd, 4, 33, nullptr);  // Bars move.
    SpotRender();
}

LRESULT CALLBACK SpotWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE && hwnd == g_spot.hwnd) {
                // Clicked elsewhere: close, like macOS.
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
            }
            return 0;
        case WM_CLOSE:
            if (hwnd == g_spot.hwnd) {
                CloseSpotlight();
            } else {
                DestroyWindow(hwnd);
            }
            return 0;
        case WM_TIMER:
            if (hwnd == g_spot.hwnd && wp == 2) {
                // Siri running a command: animate, then do it.
                const ULONGLONG ms = GetTickCount64() - g_spot.siriRun;
                const bool info = g_spot.siri.kind == kSiriInfo;
                if (ms >= (info ? 2600u : 560u)) {
                    KillTimer(hwnd, 2);
                    SiriCmd c = g_spot.siri;
                    CloseSpotlight();
                    SiriRun(c);
                } else {
                    SpotRender();
                }
            } else if (hwnd == g_spot.hwnd && wp == 3) {  // A recorder message is done.
                KillTimer(hwnd, 3);
                g_spot.voice = 0;
                SpotRender();
            } else if (hwnd == g_spot.hwnd && wp == 5) {
                KillTimer(hwnd, 5);
                if (g_spot.voice == 5) {
                    SpotVoiceNote(6);
                }
            } else if (hwnd == g_spot.hwnd && wp == 4) {
                if (g_spot.voice == 1 || g_spot.voice == 2 || g_spot.voice == 5) {
                    g_spot.voiceLevel *= 0.85f;
                    SpotRender();
                } else {
                    KillTimer(hwnd, 4);
                }
            } else if (hwnd == g_spot.hwnd) {
                g_spot.caret = !g_spot.caret;
                SpotRender();
            }
            return 0;
        case kVoiceMsg:
            if (hwnd == g_spot.hwnd && (g_spot.voice == 1 || g_spot.voice == 2)) {
                if (wp == 1) {
                    g_spot.voiceLevel = std::max(g_spot.voiceLevel, std::clamp((int)lp, 0, 100) / 100.0f);
                } else if (wp == 2) {
                    g_spot.voice = 2;
                } else if (wp == 3) {
                    SpotVoiceNote(3);
                }
            }
            return 0;
        case WM_COPYDATA: {
            auto const* cd = (COPYDATASTRUCT const*)lp;
            if (hwnd == g_spot.hwnd && cd && (g_spot.voice == 5 || g_spot.voice == 2) &&
                (cd->dwData == kAiCmd || cd->dwData == kAiAnswer)) {
                std::wstring t((PCWSTR)cd->lpData, std::min<size_t>(cd->cbData / 2, 600));
                KillTimer(hwnd, 4);
                KillTimer(hwnd, 5);
                g_spot.voice = 0;
                if (cd->dwData == kAiCmd) {
                    // The AI's command, run like a typed one.
                    g_spot.query = t.substr(0, 120);
                    SpotQueryChanged();
                    if (g_spot.siri.kind || (!g_spot.rows.empty() && g_spot.rows[0].kind == 0)) {
                        g_spot.sel = 0;
                        PostMessageW(hwnd, WM_KEYDOWN, VK_RETURN, 0);
                        return TRUE;
                    }
                }
                g_spot.answer = t;
                g_spot.rows.clear();
                g_spot.siri = SiriCmd{};
                SpotRender();
                return TRUE;
            }
            if (hwnd != g_spot.hwnd || !cd || cd->dwData != kVoiceText || !g_spot.voice ||
                g_spot.voice > 2) {
                return FALSE;
            }
            std::wstring t((PCWSTR)cd->lpData, std::min<size_t>(cd->cbData / 2, 120));
            KillTimer(hwnd, 4);
            g_spot.voice = 0;
            g_spot.query = t;
            SpotQueryChanged();
            // A command or an app it names runs at once; anything else goes to the AI.
            if (g_spot.siri.kind || (!g_spot.rows.empty() && g_spot.rows[0].kind == 0)) {
                g_spot.sel = 0;
                PostMessageW(hwnd, WM_KEYDOWN, VK_RETURN, 0);
            } else {
                SpotAsk();
            }
            return TRUE;
        }
        case WM_KEYDOWN:
            if (hwnd != g_spot.hwnd) {
                break;
            }
            switch (wp) {
                case VK_ESCAPE:
                    if (g_spot.query.empty()) {
                        CloseSpotlight();
                    } else {
                        g_spot.query.clear();
                        SpotQueryChanged();
                    }
                    return 0;
                case VK_DOWN:
                    if (!g_spot.rows.empty()) {
                        g_spot.sel = (g_spot.sel + 1) % (int)g_spot.rows.size();
                        SpotRender();
                    }
                    return 0;
                case VK_UP:
                    if (!g_spot.rows.empty()) {
                        g_spot.sel = (g_spot.sel + (int)g_spot.rows.size() - 1) %
                                     (int)g_spot.rows.size();
                        SpotRender();
                    }
                    return 0;
                case VK_RETURN:
                    if (g_spot.siri.kind) {
                        if (!g_spot.siriRun) {
                            g_spot.siriRun = GetTickCount64();
                            SetTimer(hwnd, 2, 16, nullptr);
                            SpotRender();
                        }
                    } else if (g_spot.voice == 5) {
                        return 0;  // Already asking.
                    } else if (g_spot.sel >= 0 && g_spot.sel < (int)g_spot.rows.size() &&
                               g_spot.rows[g_spot.sel].kind == 1 && SpotAsk()) {
                        return 0;
                    } else {
                        SpotLaunch(g_spot.sel);
                    }
                    return 0;
            }
            break;
        case WM_CHAR:
            if (hwnd != g_spot.hwnd) {
                break;
            }
            g_spot.voice = 0;  // Typing takes over from the recorder.
            if (wp == 8) {  // Backspace (Ctrl+Backspace: everything).
                if (GetKeyState(VK_CONTROL) < 0) {
                    g_spot.query.clear();
                } else if (!g_spot.query.empty()) {
                    g_spot.query.pop_back();
                    if (!g_spot.query.empty() && IS_HIGH_SURROGATE(g_spot.query.back())) {
                        g_spot.query.pop_back();
                    }
                }
                SpotQueryChanged();
            } else if (wp == 0x16) {  // Ctrl+V.
                if (OpenClipboard(hwnd)) {
                    if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) {
                        if (auto* t = (PCWSTR)GlobalLock(h)) {
                            for (const wchar_t* c = t; *c && g_spot.query.size() < 120; c++) {
                                g_spot.query += (*c == L'\r' || *c == L'\n' || *c == L'\t')
                                                    ? L' '
                                                    : *c;
                            }
                            GlobalUnlock(h);
                        }
                    }
                    CloseClipboard();
                }
                SpotQueryChanged();
            } else if (wp >= 32 && wp != 127 && g_spot.query.size() < 120) {
                g_spot.query += (wchar_t)wp;
                SpotQueryChanged();
            }
            return 0;
        case WM_MOUSEMOVE:
            if (hwnd == g_spot.hwnd) {
                int i = SpotRowAt(lp);
                if (i != g_spot.hover) {
                    g_spot.hover = i;
                    SpotRender();
                }
            }
            return 0;
        case WM_LBUTTONUP:
            if (hwnd == g_spot.hwnd) {
                const float x = GET_X_LPARAM(lp) / g_spot.s, y = GET_Y_LPARAM(lp) / g_spot.s;
                const float P = kShadowPad;
                if (y >= P && y < P + kSpotFieldH && x >= P + kSpotPanelW - 46 &&
                    x <= P + kSpotPanelW) {
                    SpotStartVoice();
                    return 0;
                }
                if (g_spot.siri.kind && y >= P + kSpotFieldH) {
                    SendMessageW(hwnd, WM_KEYDOWN, VK_RETURN, 0);
                    return 0;
                }
                int i = SpotRowAt(lp);
                if (i >= 0) {
                    SpotLaunch(i);
                }
            }
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(hwnd, &pt);
                const float P = kShadowPad;
                bool inField = pt.y / g_spot.s < P + kSpotFieldH &&
                               pt.x / g_spot.s < P + kSpotPanelW - 46;
                SetCursor(LoadCursorW(nullptr, inField ? IDC_IBEAM : IDC_HAND));
                return TRUE;
            }
            break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void OpenSpotlight() {
    if (g_spot.hwnd) {
        SetForegroundWindow(g_spot.hwnd);
        return;
    }
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(PrimaryMonitor(), &mi)) {
        return;
    }
    SpotLoadApps();
    g_spot.query.clear();
    g_spot.rows.clear();
    g_spot.siri = SiriCmd{};
    g_spot.siriRun = 0;
    g_spot.voice = 0;
    g_spot.sel = 0;
    g_spot.hover = -1;
    g_spot.caret = true;
    g_spot.s = PrimaryDpi() / 96.0f;
    const RECT& m = mi.rcMonitor;
    const int W = (int)std::ceil((kSpotPanelW + 2 * kShadowPad) * g_spot.s);
    g_spot.pos = {(m.left + m.right - W) / 2,
                  m.top + (m.bottom - m.top) * 22 / 100 - (int)std::lround(kShadowPad * g_spot.s)};
    // Open right over the desktop search field when it's there.
    RECT pill;
    if (g_widgets && g_widgets->center && IsWindowVisible(g_widgets->center) &&
        GetWindowRect(g_widgets->center, &pill)) {
        g_spot.pos = {pill.left, pill.top};
    }
    g_spot.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kSpotClass,
                                  L"Spotlight", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, g_hInst,
                                  nullptr);
    if (!g_spot.hwnd) {
        return;
    }
    SpotRender();
    g_spotOpen = true;
    if (g_widgets && g_widgets->center) {
        ShowWindow(g_widgets->center, SW_HIDE);
    }
    SetForegroundWindow(g_spot.hwnd);
    SetFocus(g_spot.hwnd);
    SetTimer(g_spot.hwnd, 1, 530, nullptr);
}

// Launchpad and Mission Control: one full-screen window over a blurred,
// darkened picture of the screen. Launchpad shows every app on pages (with a
// search field); Mission Control shows the open windows side by side as live
// previews (DWM thumbnails). Runs on the clock thread.
const wchar_t kOverClass[] = L"WindhawkMacTahoeOverlay";
enum { kOvLaunchpad = 1, kOvMission = 2 };
const int kLpCols = 7, kLpRows = 4;
// The kinds of apps above the icons, with the words that tell them.
struct LpKind {
    PCWSTR name, words;
};
const LpKind kLpKinds[] = {
    {L"All", L""},
    {L"Productivity",
     L"word|excel|powerpoint|outlook|notepad|calendar|to do|onenote|teams|office|sticky|claude|"
     L"chatgpt|codex|copilot|reminders|notes|stickies|textedit|contacts|journal|"
     L"voice memos|weather|freeform|tips|mail|access|news|onedrive|power automate|"
     L"chrome|edge|brave|safari|firefox|opera"},
    {L"Creativity",
     L"canva|capcut|photo|photos|preview|photo booth|paint|clipchamp|adobe|premiere|after effects|obs|blender|figma|"
     L"camera|audacity|snip|snipping|scratch"},
    {L"Developer Tools",
     L"terminal|remote terminal|powershell|command prompt|wsl|kali|ubuntu|git|python|idle|node|"
     L"visual studio|code|qoder|orca|freebuff|script editor|antigravity|developer|roblox studio|deepai|dev home"},
    {L"Entertainment", L"spotify|music|netflix|media|vlc|movies|tv|youtube|video|quicktime|quicktime player|loklok"},
    {L"Social",
     L"whatsapp|discord|telegram|instagram|facebook|tiktok|zoom|messenger|phone link"},
    {L"Games", L"roblox|game|games|xbox|steam|epic|minecraft|solitaire|valorant|chess|bluestacks|tlauncher|"
     L"super bear adventure"},
    {L"Utilities",
     L"windhawk|fan|fancontrol|virtualbox|avast|settings|calculator|clock|recorder|magnifier|"
     L"narrator|keyboard|security|driver|amd|cleanup|defragment|registry|finder|activity monitor|"
     L"digital color meter|system information|disk utility|console|screenshot|grapher|font book|"
     L"image capture|print center|audio midi setup|colorsync utility|voiceover utility|"
     L"bluetooth file exchange|screen sharing|command palette|powertoys|control panel|file explorer|"
     L"event viewer|services|task manager|task scheduler|computer management|performance monitor|"
     L"resource monitor|system configuration|windows tools|windows backup|recovery drive|"
     L"memory diagnostic|iscsi|odbc|run|quick assist|defender|rav|vpn|voice access|live captions|"
     L"winrar|winrust|zippex|character map|espanso|qbittorrent|get help|get started|feedback hub|"
     L"vision assist|store"},
    {L"Other", L""},
};

// The first kind with a whole word in the app's name (both lowercase), times
// 256, plus that word's place in the list: apps of one sort (the terminals,
// the Pythons) sort next to each other. The narrow kinds go first, so
// "Terminal Preview" is a developer tool and "Voice access" a utility, not
// Creativity ("preview") or Productivity ("access").
int LpRank(std::wstring const& name) {
    static const int kOrder[] = {3, 6, 5, 4, 7, 1, 2};  // Dev, Games, Social, Entertainment, Utilities, Productivity, Creativity.
    for (int i : kOrder) {
        std::wstring const words = kLpKinds[i].words;
        int n = 0;
        for (size_t a = 0; a < words.size(); n++) {
            const size_t b = std::min(words.find(L'|', a), words.size());
            const std::wstring w = words.substr(a, b - a);
            for (size_t p = name.find(w); p != std::wstring::npos; p = name.find(w, p + 1)) {
                if ((p == 0 || !iswalnum(name[p - 1])) &&
                    (p + w.size() == name.size() || !iswalnum(name[p + w.size()]))) {
                    return i * 256 + n;
                }
            }
            a = b + 1;
        }
    }
    return ((int)ARRAYSIZE(kLpKinds) - 1) * 256;
}
int LpKindOf(std::wstring const& name) { return LpRank(name) / 256; }

struct OverWin {
    HWND hwnd = nullptr;
    std::wstring title;
    Gdiplus::RectF dst;  // DIPs.
    HTHUMBNAIL thumb = nullptr;
};

struct OverState {
    HWND hwnd = nullptr;
    int mode = 0;
    float s = 1;
    RECT mon{};
    std::unique_ptr<Gdiplus::Bitmap> bg;  // Small copy of the screen, drawn big: blurred.
    std::wstring query;
    std::vector<int> shown;  // Indexes into g_spot.apps.
    int kind = 0;  // Index in kLpKinds.
    std::vector<std::pair<int, Gdiplus::RectF>> pills;
    HBITMAP shot = nullptr;  // The screen as it was, around the panel.
    int page = 0, hover = -1, wheel = 0;
    // Two-finger swipe: the pages follow the fingers (DIPs, + = toward the next page).
    float drag = 0;
    bool swiping = false, swipeUsed = false;
    ULONGLONG lastSwipe = 0;
    // Fingers read straight from the precision touchpad (two or more swipe).
    bool rawOn = false, rawHadPrev = false, rawActive = false;
    RAWINPUTDEVICE rawPrev{};
    float rawLastX = 0;
    ULONGLONG rawAt = 0;
    // Launchpad drawn from ready-made layers, so swiping only moves pictures:
    // the blurred backdrop once, and each page of icons once.
    HBITMAP base = nullptr, frame = nullptr;
    std::map<int, HBITMAP> pageBmp;
    ULONGLONG openedAt = 0;
    std::vector<Gdiplus::RectF> cells;  // Current page (DIPs).
    std::vector<Gdiplus::RectF> dots;
    std::vector<OverWin> wins;
};
[[clang::no_destroy]] OverState g_over;

struct DwmFns {
    decltype(&DwmRegisterThumbnail) reg = nullptr;
    decltype(&DwmUnregisterThumbnail) unreg = nullptr;
    decltype(&DwmUpdateThumbnailProperties) update = nullptr;
};
DwmFns const& Dwm() {
    static DwmFns f = [] {
        DwmFns r;
        HMODULE m = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (m) {
            r.reg = (decltype(r.reg))GetProcAddress(m, "DwmRegisterThumbnail");
            r.unreg = (decltype(r.unreg))GetProcAddress(m, "DwmUnregisterThumbnail");
            r.update = (decltype(r.update))GetProcAddress(m, "DwmUpdateThumbnailProperties");
        }
        return r;
    }();
    return f;
}

// Touchpad contacts for the Launchpad window while it's open. Another
// registration of this process (if any) is put back on close.
void LpRawRegister(bool on) {
    if (on) {
        UINT n = 0;
        GetRegisteredRawInputDevices(nullptr, &n, sizeof(RAWINPUTDEVICE));
        std::vector<RAWINPUTDEVICE> v(n);
        if (n && GetRegisteredRawInputDevices(v.data(), &n, sizeof(RAWINPUTDEVICE)) == (UINT)-1) {
            n = 0;
        }
        g_over.rawHadPrev = false;
        for (UINT i = 0; i < n; i++) {
            if (v[i].usUsagePage == 0x0D && v[i].usUsage == 0x05) {
                g_over.rawPrev = v[i];
                g_over.rawHadPrev = true;
            }
        }
        RAWINPUTDEVICE r{0x0D, 0x05, RIDEV_INPUTSINK, g_over.hwnd};
        g_over.rawOn = RegisterRawInputDevices(&r, 1, sizeof(r));
    } else if (g_over.rawOn) {
        RAWINPUTDEVICE r = g_over.rawHadPrev ? g_over.rawPrev
                                             : RAWINPUTDEVICE{0x0D, 0x05, RIDEV_REMOVE, nullptr};
        RegisterRawInputDevices(&r, 1, sizeof(r));
        g_over.rawOn = false;
    }
}

void LpCacheFree();

void CloseOverlay() {
    if (!g_over.hwnd) {
        return;
    }
    for (auto& w : g_over.wins) {
        if (w.thumb && Dwm().unreg) {
            Dwm().unreg(w.thumb);
        }
    }
    g_over.wins.clear();
    LpRawRegister(false);
    LpCacheFree();
    HWND h = g_over.hwnd;
    g_over.hwnd = nullptr;
    DestroyWindow(h);
    g_over.bg.reset();
}

void LpCacheClear();

void LpFilter() {
    LpCacheClear();
    g_over.shown.clear();
    const std::wstring lq = LowerStr(SiriTrim(g_over.query));
    std::unordered_set<std::wstring> seen;
    for (int i = 0; i < (int)g_spot.apps.size(); i++) {
        auto const& a = g_spot.apps[i];
        if ((!lq.empty() && a.lower.find(lq) == std::wstring::npos) ||
            (g_over.kind && LpKindOf(a.lower) != g_over.kind) || !seen.insert(a.lower).second) {
            continue;
        }
        g_over.shown.push_back(i);
    }
    if (lq.empty()) {
        // Kind by kind (the order of the pills), and one sort of app together.
        std::stable_sort(g_over.shown.begin(), g_over.shown.end(), [](int a, int b) {
            return LpRank(g_spot.apps[a].lower) < LpRank(g_spot.apps[b].lower);
        });
    }
    const int per = kLpCols * kLpRows;
    const int pages = std::max(1, ((int)g_over.shown.size() + per - 1) / per);
    g_over.page = std::clamp(g_over.page, 0, pages - 1);
}

int LpPages() {
    const int per = kLpCols * kLpRows;
    return std::max(1, ((int)g_over.shown.size() + per - 1) / per);
}

void LpLaunch(int i) {
    if (i < 0 || i >= (int)g_over.shown.size()) {
        return;
    }
    std::wstring arg = L"shell:AppsFolder\\" + g_spot.apps[g_over.shown[i]].target;
    CloseOverlay();
    LaunchAppArg(arg);
}

// Mission Control: the windows an app shows (like the taskbar's), side by side.
void McLayout() {
    using namespace Gdiplus;
    const float s = g_over.s;
    const float Wd = (g_over.mon.right - g_over.mon.left) / s,
                Hd = (g_over.mon.bottom - g_over.mon.top) / s;
    const int n = (int)g_over.wins.size();
    if (!n) {
        return;
    }
    const float ax = 50, ay = 70, aw = Wd - 100, ah = Hd - 160;
    int bestC = 1;
    float best = 0;
    for (int c = 1; c <= n; c++) {
        int r = (n + c - 1) / c;
        float cw = aw / c, ch = ah / r;
        float sc = std::min(cw / 16.0f, ch / 10.0f);
        if (sc > best) {
            best = sc;
            bestC = c;
        }
    }
    const int cols = bestC, rows = (n + cols - 1) / cols;
    const float cw = aw / cols, ch = ah / rows;
    for (int i = 0; i < n; i++) {
        auto& w = g_over.wins[i];
        RECT wr{};
        GetWindowRect(w.hwnd, &wr);
        float ww = std::max(1.0f, (wr.right - wr.left) / s),
              wh = std::max(1.0f, (wr.bottom - wr.top) / s);
        const int r = i / cols, c = i % cols;
        // The last row centered.
        const int inRow = r == rows - 1 ? n - r * cols : cols;
        const float rx = ax + (aw - inRow * cw) / 2 + c * cw, ry = ay + r * ch;
        float sc = std::min({(cw - 40) / ww, (ch - 56) / wh, 0.8f});
        float tw = ww * sc, th = wh * sc;
        w.dst = RectF(rx + (cw - tw) / 2, ry + (ch - 30 - th) / 2, tw, th);
        if (w.thumb && Dwm().update) {
            DWM_THUMBNAIL_PROPERTIES tp{};
            tp.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY |
                         DWM_TNP_SOURCECLIENTAREAONLY;
            tp.rcDestination = {(LONG)std::lround(w.dst.X * s), (LONG)std::lround(w.dst.Y * s),
                                (LONG)std::lround((w.dst.X + w.dst.Width) * s),
                                (LONG)std::lround((w.dst.Y + w.dst.Height) * s)};
            tp.fVisible = TRUE;
            tp.opacity = 255;
            tp.fSourceClientAreaOnly = FALSE;
            Dwm().update(w.thumb, &tp);
        }
    }
}

BOOL CALLBACK McEnum(HWND h, LPARAM) {
    if (!IsWindowVisible(h) || IsIconic(h) || IsCloaked(h) || GetWindow(h, GW_OWNER)) {
        return TRUE;
    }
    const LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE), st = GetWindowLongPtrW(h, GWL_STYLE);
    if ((ex & WS_EX_TOOLWINDOW) || !AppFrame(h, st)) {
        return TRUE;
    }
    WCHAR cls[64] = L"";
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") || !wcsncmp(cls, L"WindhawkMac", 11)) {
        return TRUE;
    }
    RECT r{};
    GetWindowRect(h, &r);
    if (r.right - r.left < 60 || r.bottom - r.top < 40) {
        return TRUE;
    }
    OverWin w;
    w.hwnd = h;
    WCHAR t[256] = L"";
    GetWindowTextW(h, t, ARRAYSIZE(t));
    w.title = t;
    g_over.wins.push_back(std::move(w));
    return TRUE;
}

// ---- Launchpad: cached layers -------------------------------------------

struct LpGeom {
    float s, Wd, Hd, cw, ch, x0, y0, d;
    float px, py, pw, pd;  // The panel (DIPs).
    int W, H, ty, ph, lx, lw;  // The strip the pages slide in (pixels).
};

LpGeom LpGeo() {
    LpGeom G{};
    G.s = g_over.s;
    G.W = g_over.mon.right - g_over.mon.left;
    G.H = g_over.mon.bottom - g_over.mon.top;
    G.Wd = G.W / G.s;
    G.Hd = G.H / G.s;
    // Full screen: the icons fill the middle of the screen, the backdrop all of it.
    G.pw = std::min(1240.0f, G.Wd - 160);
    G.pd = G.Hd - 110;
    G.px = (G.Wd - G.pw) / 2;
    G.py = 40;
    G.cw = (G.pw - 40) / kLpCols;
    G.ch = (G.pd - 134) / kLpRows;
    G.x0 = G.px + 20;
    G.y0 = G.py + 104;
    G.d = std::min(84.0f, G.ch - 44);
    G.ty = (int)((G.y0 - 4) * G.s);
    G.ph = std::max(1, (int)((G.ch * kLpRows + 4) * G.s));
    G.lx = (int)(G.px * G.s) + 1;
    G.lw = std::max(1, (int)(G.pw * G.s) - 2);
    return G;
}

HBITMAP LpDib(int w, int h, void** bits) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;  // Top-down.
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    return CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, bits, nullptr, 0);
}

Gdiplus::RectF LpCell(LpGeom const& G, int k) {
    const float cx = G.x0 + (k % kLpCols) * G.cw, cy = G.y0 + (k / kLpCols) * G.ch;
    return Gdiplus::RectF(cx + (G.cw - G.d - 16) / 2, cy, G.d + 16, G.d + 34);
}

// One page of icons with their names, on a clear picture.
HBITMAP LpBuildPage(int pg) {
    using namespace Gdiplus;
    const LpGeom G = LpGeo();
    void* bits = nullptr;
    HBITMAP hb = LpDib(G.lw, G.ph, &bits);
    if (!hb || !bits) {
        return nullptr;
    }
    memset(bits, 0, (size_t)G.lw * G.ph * 4);
    {
        Bitmap bm(G.lw, G.ph, G.lw * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        Graphics g(&bm);
        g.TranslateTransform((REAL)-G.lx, (REAL)-G.ty);
        WPaint w = WBegin(&g, G.s);
        const int per = kLpCols * kLpRows, first = pg * per;
        for (int k = 0; k < per && first + k < (int)g_over.shown.size(); k++) {
            auto const& a = g_spot.apps[g_over.shown[first + k]];
            const float cx = G.x0 + (k % kLpCols) * G.cw, cy = G.y0 + (k / kLpCols) * G.ch;
            auto ic = SpotIcon(a.target);
            if (ic && !ic->failed && ic->w > 0) {
                Bitmap ib(ic->w, ic->h, ic->w * 4, PixelFormat32bppPARGB, (BYTE*)ic->px.data());
                g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
                g.DrawImage(&ib, RectF((cx + (G.cw - G.d) / 2) * G.s, (cy + 6) * G.s, G.d * G.s,
                                       G.d * G.s));
            } else {
                WGlass(w, cx + (G.cw - G.d) / 2, cy + 6, G.d, G.d, G.d * 0.22f,
                      Color(60, 255, 255, 255));
                WGlyph(w, 0xE71D, cx + G.cw / 2, cy + 6 + G.d / 2, G.d * 0.3f, kWWhite);
            }
            std::wstring nm = a.name;
            if (nm.size() > 18) {
                nm = nm.substr(0, 17) + L"…";
            }
            WText(w, nm.c_str(), cx + 4, cy + G.d + 10, G.cw - 8, 18, 10, FontStyleRegular,
                  kWWhite, 1);
        }
    }
    GdiFlush();
    return hb;
}

void LpCacheClear() {
    for (auto& [k, hb] : g_over.pageBmp) {
        DeleteObject(hb);
    }
    g_over.pageBmp.clear();
}

void LpCacheFree() {
    LpCacheClear();
    if (g_over.shot) {
        DeleteObject(g_over.shot);
        g_over.shot = nullptr;
    }
    if (g_over.base) {
        DeleteObject(g_over.base);
        g_over.base = nullptr;
    }
    if (g_over.frame) {
        DeleteObject(g_over.frame);
        g_over.frame = nullptr;
    }
}

HBITMAP LpPage(int pg) {
    if (pg < 0 || pg >= LpPages()) {
        return nullptr;
    }
    auto it = g_over.pageBmp.find(pg);
    if (it != g_over.pageBmp.end()) {
        return it->second;
    }
    // Only the pages near the one shown are kept.
    for (auto i = g_over.pageBmp.begin(); i != g_over.pageBmp.end();) {
        if (std::abs(i->first - g_over.page) > 2) {
            DeleteObject(i->second);
            i = g_over.pageBmp.erase(i);
        } else {
            ++i;
        }
    }
    HBITMAP hb = LpBuildPage(pg);
    if (hb) {
        g_over.pageBmp[pg] = hb;
    }
    return hb;
}

constexpr UINT_PTR kLpBuildTimer = 8;

// While nothing moves: the pages next to the one shown are made ready, so a
// swipe never waits for icons.
void LpBuildTick() {
    if (g_over.swiping || g_over.drag != 0) {
        return;  // Not while moving; next time.
    }
    for (int d : {1, -1, 2, -2}) {
        const int pg = g_over.page + d;
        if (pg >= 0 && pg < LpPages() && !g_over.pageBmp.contains(pg)) {
            LpPage(pg);
            return;
        }
    }
    KillTimer(g_over.hwnd, kLpBuildTimer);
}

void LpBuildBase() {
    using namespace Gdiplus;
    const LpGeom G = LpGeo();
    void* bits = nullptr;
    g_over.base = LpDib(G.W, G.H, &bits);
    g_over.frame = LpDib(G.W, G.H, &bits);
    if (!g_over.base || !g_over.frame) {
        return;
    }
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(dc, g_over.base);
    {
        if (g_over.shot) {
            HDC from = CreateCompatibleDC(dc);
            HGDIOBJ was = SelectObject(from, g_over.shot);
            BitBlt(dc, 0, 0, G.W, G.H, from, 0, 0, SRCCOPY);
            SelectObject(from, was);
            DeleteDC(from);
        }
        Graphics g(dc);
        // The whole screen behind it, blurred and darker.
        if (g_over.bg) {
            ImageAttributes ia;
            ia.SetWrapMode(WrapModeTileFlipXY);
            g.SetInterpolationMode(InterpolationModeHighQualityBilinear);
            g.DrawImage(g_over.bg.get(), Rect(0, 0, G.W, G.H), 0, 0,
                        (INT)g_over.bg->GetWidth(), (INT)g_over.bg->GetHeight(), UnitPixel, &ia);
        }
        SolidBrush dim(Color(140, 20, 20, 30));
        g.FillRectangle(&dim, 0, 0, G.W, G.H);
    }
    SelectObject(dc, old);
    DeleteDC(dc);
}

// A frame: backdrop, the page(s) where the fingers put them, search field and dots.
void LpPaintFast(HDC dc) {
    using namespace Gdiplus;
    const LpGeom G = LpGeo();
    if (!g_over.base) {
        LpBuildBase();
    }
    if (!g_over.base || !g_over.frame) {
        return;
    }
    HDC mem = CreateCompatibleDC(dc);
    HDC src = CreateCompatibleDC(dc);
    HGDIOBJ oldMem = SelectObject(mem, g_over.frame);
    HGDIOBJ oldSrc = SelectObject(src, g_over.base);
    BitBlt(mem, 0, 0, G.W, G.H, src, 0, 0, SRCCOPY);
    const float dr = g_over.drag;
    // Hover under the icon (only when still).
    g_over.cells.clear();
    if (dr == 0) {
        const int per = kLpCols * kLpRows, first = g_over.page * per;
        for (int k = 0; k < per && first + k < (int)g_over.shown.size(); k++) {
            g_over.cells.push_back(LpCell(G, k));
        }
        if (g_over.hover >= 0 && g_over.hover < (int)g_over.cells.size()) {
            Graphics g(mem);
            WPaint w = WBegin(&g, G.s);
            auto const& c = g_over.cells[g_over.hover];
            WFill(w, c.X, c.Y, c.Width, c.Height, 16, Color(40, 255, 255, 255));
        }
    }
    auto blend = [&](int pg, float oxDip) {
        HBITMAP hb = LpPage(pg);
        if (!hb) {
            return;
        }
        const int ox = (int)std::lround(oxDip * G.s);
        const int x0 = std::max(0, ox), x1 = std::min(G.lw, ox + G.lw);
        if (x1 <= x0) {
            return;
        }
        SelectObject(src, hb);
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        GdiAlphaBlend(mem, G.lx + x0, G.ty, x1 - x0, G.ph, src, x0 - ox, 0, x1 - x0, G.ph, bf);
    };
    blend(g_over.page, -dr);
    if (dr > 0.5f) {
        blend(g_over.page + 1, G.pw - dr);
    } else if (dr < -0.5f) {
        blend(g_over.page - 1, -G.pw - dr);
    }
    {
        Graphics g(mem);
        WPaint w = WBegin(&g, G.s);
        // "Applications" is also the search field.
        const float fx = G.px + 24, fy = G.py + 16;
        WGlyph(w, 0xE721, fx + 10, fy + 17, 15, kWDim);
        WText(w, g_over.query.empty() ? L"Applications" : g_over.query.c_str(), fx + 30, fy,
              G.pw - 90, 34, 17, FontStyleRegular, g_over.query.empty() ? kWDim : kWWhite);
        g_over.pills.clear();
        float x = G.px + 22;
        for (int i = 0; i < (int)ARRAYSIZE(kLpKinds); i++) {
            const float pw = 22 + wcslen(kLpKinds[i].name) * 6.7f;
            RectF pill(x, G.py + 60, pw, 26);
            WFill(w, pill.X, pill.Y, pill.Width, pill.Height, 13,
                  i == g_over.kind ? Color(110, 255, 255, 255) : Color(30, 255, 255, 255));
            WText(w, kLpKinds[i].name, pill.X, pill.Y, pill.Width, pill.Height, 9.5f,
                  i == g_over.kind ? FontStyleBold : FontStyleRegular, kWWhite, 1);
            g_over.pills.push_back({i, pill});
            x += pw + 7;
        }
        if (g_over.shown.empty()) {
            WText(w, Tr(L"No results", L"Tidak ditemukan"), 0, G.Hd / 2 - 20, G.Wd, 40, 16,
                  FontStyleBold, kWDim, 1);
        }
        g_over.dots.clear();
        const int pages = LpPages();
        if (pages > 1) {
            // The lit dot slides along with the pages.
            const float at = std::clamp(g_over.page + dr / G.pw, 0.0f, (float)(pages - 1));
            const float dy = G.py + G.pd - 16, dx0 = G.Wd / 2 - (pages - 1) * 9.0f;
            for (int i = 0; i < pages; i++) {
                const float dx = dx0 + i * 18;
                const float lit = std::clamp(1 - std::abs(at - i), 0.0f, 1.0f);
                WCircle(w, dx, dy, 8, Color((BYTE)(100 + 155 * lit), 255, 255, 255));
                g_over.dots.push_back(RectF(dx - 9, dy - 9, 18, 18));
            }
        }
    }
    BitBlt(dc, 0, 0, G.W, G.H, mem, 0, 0, SRCCOPY);
    SelectObject(src, oldSrc);
    SelectObject(mem, oldMem);
    DeleteDC(src);
    DeleteDC(mem);
    if (dr == 0 && !g_over.swiping) {
        SetTimer(g_over.hwnd, kLpBuildTimer, 30, nullptr);
    }
}

void OverPaint(HDC dc) {
    if (g_over.mode == kOvLaunchpad) {
        LpPaintFast(dc);
        return;
    }
    using namespace Gdiplus;
    const float s = g_over.s;
    const int W = g_over.mon.right - g_over.mon.left, H = g_over.mon.bottom - g_over.mon.top;
    const float Wd = W / s, Hd = H / s;
    Bitmap buf(W, H, PixelFormat32bppPARGB);
    Graphics g(&buf);
    WPaint w = WBegin(&g, s);
    if (g_over.bg) {
        ImageAttributes ia;
        ia.SetWrapMode(WrapModeTileFlipXY);
        g.SetInterpolationMode(InterpolationModeHighQualityBilinear);
        g.DrawImage(g_over.bg.get(), Rect(0, 0, W, H), 0, 0, (INT)g_over.bg->GetWidth(),
                    (INT)g_over.bg->GetHeight(), UnitPixel, &ia);
    }
    SolidBrush dim(Color(110, 0, 0, 0));
    g.FillRectangle(&dim, 0, 0, W, H);
    if (g_over.wins.empty()) {
        WText(w, Tr(L"No open windows", L"Tidak ada jendela terbuka"), 0, Hd / 2 - 20, Wd,
              40, 16, FontStyleBold, kWDim, 1);
    }
    for (int i = 0; i < (int)g_over.wins.size(); i++) {
        auto const& ow = g_over.wins[i];
        const RectF& r = ow.dst;
        if (i == g_over.hover) {
            Pen pen(Color(255, 10, 132, 255), 3 * s);
            GraphicsPath hp;
            WRounded(hp, RectF((r.X - 5) * s, (r.Y - 5) * s, (r.Width + 10) * s,
                               (r.Height + 10) * s),
                     10 * s);
            g.DrawPath(&pen, &hp);
        }
        std::wstring t = ow.title;
        if (t.size() > 40) {
            t = t.substr(0, 39) + L"…";
        }
        const float lw = std::min(r.Width + 40, 300.0f);
        WFill(w, r.X + r.Width / 2 - lw / 2, r.Y + r.Height + 10, lw, 22, 11,
              Color(kGlassA, 16, 17, 21));
        WText(w, t.c_str(), r.X + r.Width / 2 - lw / 2 + 8, r.Y + r.Height + 10, lw - 16, 22,
              9.5f, FontStyleBold, kWWhite, 1);
    }
    Graphics out(dc);
    out.SetCompositingMode(CompositingModeSourceCopy);
    out.DrawImage(&buf, 0, 0);
}

int OverHit(LPARAM lp) {
    const float x = GET_X_LPARAM(lp) / g_over.s, y = GET_Y_LPARAM(lp) / g_over.s;
    if (g_over.mode == kOvLaunchpad) {
        for (int i = 0; i < (int)g_over.cells.size(); i++) {
            if (g_over.cells[i].Contains(x, y)) {
                return i;
            }
        }
        for (int i = 0; i < (int)g_over.dots.size(); i++) {
            if (g_over.dots[i].Contains(x, y)) {
                return 1000 + i;
            }
        }
        for (auto const& [kind, r] : g_over.pills) {
            if (r.Contains(x, y)) {
                return 2000 + kind;
            }
        }
    } else {
        for (int i = 0; i < (int)g_over.wins.size(); i++) {
            auto r = g_over.wins[i].dst;
            r.Inflate(6, 6);
            r.Height += 30;
            if (r.Contains(x, y)) {
                return i;
            }
        }
    }
    return -1;
}

constexpr UINT_PTR kLpSwipeTimer = 7;

void LpTurn(int d) {
    int p = std::clamp(g_over.page + d, 0, LpPages() - 1);
    if (p != g_over.page) {
        const float Wd = LpGeo().pw;
        // Slides in from the side it came from.
        g_over.drag += (p - g_over.page) * -Wd;
        g_over.page = p;
        g_over.hover = -1;
        SetTimer(g_over.hwnd, kLpSwipeTimer, 15, nullptr);
        InvalidateRect(g_over.hwnd, nullptr, FALSE);
    }
}

// Touchpad scrolling arrives as many small wheel steps (a mouse wheel sends 120s).
void LpSwipeDip(float step);

void LpSwipe(int delta) {
    LpSwipeDip(delta * 0.9f);
}

void LpSwipeDip(float step) {
    const ULONGLONG now = GetTickCount64();
    if (!g_over.swiping || now - g_over.lastSwipe > 220) {
        g_over.swiping = true;
        g_over.swipeUsed = false;
    }
    g_over.lastSwipe = now;
    if (g_over.swipeUsed) {
        return;  // One page per swipe: the rest of it (and its inertia) is ignored.
    }
    const float Wd = LpGeo().pw;
    const bool edge = (g_over.drag + step > 0 && g_over.page + 1 >= LpPages()) ||
                      (g_over.drag + step < 0 && g_over.page <= 0);
    if (edge) {
        step *= 0.3f;  // Rubber band at the first and last page.
    }
    g_over.drag = std::clamp(g_over.drag + step, -Wd * 0.5f, Wd * 0.5f);
    if (!edge && std::abs(g_over.drag) > Wd * 0.16f) {
        g_over.swipeUsed = true;
        LpTurn(g_over.drag > 0 ? 1 : -1);
        return;
    }
    SetTimer(g_over.hwnd, kLpSwipeTimer, 15, nullptr);
    InvalidateRect(g_over.hwnd, nullptr, FALSE);
}

// Fingers on the touchpad: with two or more down, their sideways movement
// drags the pages; lifting them lets the page settle.
void LpRawFingers(int n, float x, float range) {
    const ULONGLONG now = GetTickCount64();
    if (n >= 2 && range > 0) {
        g_over.rawAt = now;
        if (!g_over.rawActive) {
            g_over.rawActive = true;
            g_over.rawLastX = x;
            g_over.swiping = true;
            g_over.swipeUsed = false;
            g_over.lastSwipe = now;
            return;
        }
        const float Wd = (g_over.mon.right - g_over.mon.left) / g_over.s;
        const float dx = (x - g_over.rawLastX) / range * Wd * 1.4f;
        g_over.rawLastX = x;
        g_over.lastSwipe = now;
        if (dx != 0) {
            LpSwipeDip(-dx);  // Fingers to the left: the next page comes in.
        }
    } else if (g_over.rawActive) {
        g_over.rawActive = false;
        g_over.swiping = false;
        g_over.lastSwipe = 0;
        SetTimer(g_over.hwnd, kLpSwipeTimer, 15, nullptr);
    }
}

// Mac trackpad gestures that Windows doesn't have, read from the touchpad's
// contacts: fingers closing (Launchpad) or opening (the desktop) with four or
// five down, and a click held still (Quick Look, for a Force Click).
const UINT kWmTouch = WM_APP + 82;  // To the clock window; wParam: below.
enum { kTouchPinch = 1, kTouchSpread, kTouchHold };
std::atomic<HWND> g_touchWnd{nullptr};

struct TouchState {
    int fingers = 0;
    float cx = 0, cy = 0, spread = 0;  // When this many fingers came down.
    float last = 0;                    // The spread one report ago.
    ULONGLONG since = 0;
    bool done = false;  // One gesture until every finger is up.
    bool held = false, holdDone = false;
    float hx = 0, hy = 0;
    ULONGLONG holdAt = 0;
};

// width: the touchpad's, in the points' units. Returns the gesture just made.
int TouchStep(TouchState& t, std::vector<std::pair<float, float>> const& pts, bool click,
              float width, ULONGLONG now) {
    const int n = (int)pts.size();
    float cx = 0, cy = 0, spread = 0;
    for (auto [x, y] : pts) {
        cx += x / n;
        cy += y / n;
    }
    for (auto [x, y] : pts) {
        spread += std::hypot(x - cx, y - cy) / n;
    }
    if (!click || n != 1) {
        t.held = false;
    } else if (!t.held) {
        t.held = true;
        t.holdDone = false;
        t.hx = cx;
        t.hy = cy;
        t.holdAt = now;
    } else if (!t.holdDone) {
        if (std::hypot(cx - t.hx, cy - t.hy) > width * 0.015f) {
            t.holdDone = true;  // Dragging something.
        } else if (now - t.holdAt >= 550) {
            t.holdDone = true;
            return kTouchHold;
        }
    }
    if (!n) {
        t.done = false;
    }
    if (n != t.fingers) {
        // Fingers land and lift one by one: measured again from here. Between
        // four and five, what was pinched so far still counts.
        const bool keep = n >= 4 && t.fingers >= 4 && t.last > 0;
        t.spread = keep ? spread * t.spread / t.last : spread;
        t.fingers = n;
        t.cx = cx;
        t.cy = cy;
        t.last = spread;
        t.since = now;
        return 0;
    }
    t.last = spread;
    if (n < 4 || t.done || now - t.since < 40 || t.spread <= 0) {
        return 0;
    }
    const float moved = std::hypot(cx - t.cx, cy - t.cy), change = spread - t.spread;
    // More closing than travelling, or it's one of Windows' swipes.
    if (std::abs(change) < width * 0.035f || std::abs(change) < moved * 0.6f) {
        return 0;
    }
    if (change < 0 ? spread > t.spread * 0.8f : spread < t.spread * 1.25f) {
        return 0;
    }
    t.done = true;
    return change < 0 ? kTouchPinch : kTouchSpread;
}

void LpRawInput(HRAWINPUT h) {
    struct HidFns {
        decltype(&HidP_GetCaps) caps = nullptr;
        decltype(&HidP_GetValueCaps) valueCaps = nullptr;
        decltype(&HidP_GetUsageValue) value = nullptr;
        decltype(&HidP_GetUsages) usages = nullptr;
    };
    static HidFns hid = [] {
        HidFns f;
        HMODULE m = LoadLibraryExW(L"hid.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (m) {
            f.caps = (decltype(f.caps))GetProcAddress(m, "HidP_GetCaps");
            f.valueCaps = (decltype(f.valueCaps))GetProcAddress(m, "HidP_GetValueCaps");
            f.value = (decltype(f.value))GetProcAddress(m, "HidP_GetUsageValue");
            f.usages = (decltype(f.usages))GetProcAddress(m, "HidP_GetUsages");
        }
        return f;
    }();
    if (!hid.caps || !hid.valueCaps || !hid.value || !hid.usages) {
        return;
    }
    UINT sz = 0;
    if (GetRawInputData(h, RID_INPUT, nullptr, &sz, sizeof(RAWINPUTHEADER)) != 0 || !sz) {
        return;
    }
    std::vector<BYTE> buf(sz);
    if (GetRawInputData(h, RID_INPUT, buf.data(), &sz, sizeof(RAWINPUTHEADER)) != sz) {
        return;
    }
    auto* ri = (RAWINPUT*)buf.data();
    if (ri->header.dwType != RIM_TYPEHID) {
        return;
    }
    struct Dev {
        std::vector<BYTE> pp;
        std::vector<HIDP_VALUE_CAPS> vc;
        float range = 0;
    };
    static std::map<HANDLE, Dev> devs;
    auto& d = devs[ri->header.hDevice];
    if (d.pp.empty()) {
        UINT n = 0;
        GetRawInputDeviceInfoW(ri->header.hDevice, RIDI_PREPARSEDDATA, nullptr, &n);
        if (!n || n > 1 << 20) {
            return;
        }
        d.pp.resize(n);
        if (GetRawInputDeviceInfoW(ri->header.hDevice, RIDI_PREPARSEDDATA, d.pp.data(), &n) ==
            (UINT)-1) {
            d.pp.clear();
            return;
        }
        HIDP_CAPS caps{};
        if (hid.caps((PHIDP_PREPARSED_DATA)d.pp.data(), &caps) != HIDP_STATUS_SUCCESS) {
            return;
        }
        d.vc.resize(caps.NumberInputValueCaps);
        USHORT nv = caps.NumberInputValueCaps;
        if (!nv || hid.valueCaps(HidP_Input, d.vc.data(), &nv,
                                 (PHIDP_PREPARSED_DATA)d.pp.data()) != HIDP_STATUS_SUCCESS) {
            d.vc.clear();
            return;
        }
        d.vc.resize(nv);
        for (auto const& v : d.vc) {
            const USAGE u = v.IsRange ? v.Range.UsageMin : v.NotRange.Usage;
            if (v.UsagePage == 0x01 && u == 0x30 && v.LogicalMax > v.LogicalMin) {
                d.range = (float)(v.LogicalMax - v.LogicalMin);
                break;
            }
        }
    }
    if (d.vc.empty() || d.range <= 0) {
        return;
    }
    auto pp = (PHIDP_PREPARSED_DATA)d.pp.data();
    const ULONG len = ri->data.hid.dwSizeHid;
    for (DWORD r = 0; r < ri->data.hid.dwCount; r++) {
        auto rep = (PCHAR)ri->data.hid.bRawData + r * len;
        ULONG count = 0;
        const bool haveCount =
            hid.value(HidP_Input, 0x0D, 0, 0x54, &count, pp, rep, len) == HIDP_STATUS_SUCCESS;
        if (haveCount && count == 0) {
            continue;  // The rest of a frame already read (hybrid reporting).
        }
        float sum = 0;
        int down = 0;
        std::vector<std::pair<float, float>> pts;
        for (auto const& v : d.vc) {
            const USAGE u = v.IsRange ? v.Range.UsageMin : v.NotRange.Usage;
            if (v.UsagePage != 0x01 || u != 0x30) {
                continue;
            }
            ULONG x = 0;
            if (hid.value(HidP_Input, 0x01, v.LinkCollection, 0x30, &x, pp, rep, len) !=
                HIDP_STATUS_SUCCESS) {
                continue;
            }
            USAGE us[16];
            ULONG un = ARRAYSIZE(us);
            bool tip = false;
            if (hid.usages(HidP_Input, 0x0D, v.LinkCollection, us, &un, pp, rep, len) ==
                HIDP_STATUS_SUCCESS) {
                for (ULONG k = 0; k < un; k++) {
                    tip |= us[k] == 0x42;  // Tip switch: the finger touches.
                }
            }
            if (tip) {
                sum += (float)x;
                down++;
                ULONG y = 0;
                hid.value(HidP_Input, 0x01, v.LinkCollection, 0x31, &y, pp, rep, len);
                pts.emplace_back((float)x, (float)y);
            }
        }
        USAGE btn[4];
        ULONG bn = ARRAYSIZE(btn);
        const bool click = hid.usages(HidP_Input, 0x09, 0, btn, &bn, pp, rep, len) ==
                               HIDP_STATUS_SUCCESS && bn > 0;
        static TouchState touch;
        if (const int g = TouchStep(touch, pts, click, d.range, GetTickCount64())) {
            PostMessageW(g_touchWnd, kWmTouch, g, 0);
        }
        if (g_over.mode == kOvLaunchpad && !touch.done) {
            LpRawFingers(down, down ? sum / down : 0, d.range);
        }
    }
}

void LpSwipeTick() {
    const ULONGLONG now = GetTickCount64();
    const bool fingers = g_over.swiping && now - g_over.lastSwipe < 120 && !g_over.swipeUsed;
    if (g_over.swiping && now - g_over.lastSwipe > 220) {
        g_over.swiping = false;
    }
    static ULONGLONG last = 0;
    const float dt = (float)std::clamp<ULONGLONG>(now - last, 1, 60);
    last = now;
    if (!fingers) {
        // Eases into place in about a quarter second, however slow the frames.
        g_over.drag *= std::pow(0.80f, dt / 15.0f);
        if (std::abs(g_over.drag) < 0.6f) {
            g_over.drag = 0;
        }
    }
    if (g_over.drag == 0 && !g_over.swiping) {
        KillTimer(g_over.hwnd, kLpSwipeTimer);
    }
    InvalidateRect(g_over.hwnd, nullptr, FALSE);
}

LRESULT CALLBACK OverWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            if (hwnd == g_over.hwnd) {
                OverPaint(dc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_PRINTCLIENT:
            if (hwnd == g_over.hwnd) {
                OverPaint((HDC)wp);
            }
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE && hwnd == g_over.hwnd &&
                GetTickCount64() - g_over.openedAt > 800) {
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
            }
            return 0;
        case WM_CLOSE:
            if (hwnd == g_over.hwnd) {
                CloseOverlay();
            } else {
                DestroyWindow(hwnd);
            }
            return 0;
        case WM_CHAR:
            if (g_over.mode == kOvLaunchpad) {
                if (wp == VK_BACK) {
                    if (!g_over.query.empty()) {
                        g_over.query.pop_back();
                    }
                } else if (wp >= 32 && g_over.query.size() < 60) {
                    g_over.query += (wchar_t)wp;
                } else {
                    return 0;
                }
                g_over.page = 0;
                g_over.hover = -1;
                LpFilter();
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) {
                if (g_over.mode == kOvLaunchpad && !g_over.query.empty()) {
                    g_over.query.clear();
                    LpFilter();
                    InvalidateRect(hwnd, nullptr, FALSE);
                } else {
                    CloseOverlay();
                }
            } else if (g_over.mode == kOvLaunchpad) {
                if (wp == VK_RETURN) {
                    LpLaunch(g_over.page * kLpCols * kLpRows);
                } else if (wp == VK_RIGHT || wp == VK_NEXT) {
                    LpTurn(1);
                } else if (wp == VK_LEFT || wp == VK_PRIOR) {
                    LpTurn(-1);
                }
            }
            return 0;
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
            if (g_over.mode == kOvLaunchpad) {
                int d = GET_WHEEL_DELTA_WPARAM(wp);
                if (GetTickCount64() - g_over.rawAt < 500) {
                    return 0;  // The same swipe, already read from the touchpad.
                }
                if (msg == WM_MOUSEHWHEEL || d % WHEEL_DELTA != 0) {
                    LpSwipe(msg == WM_MOUSEWHEEL ? -d : d);
                    return 0;
                }
                g_over.wheel += -d;
                if (std::abs(g_over.wheel) >= WHEEL_DELTA) {
                    LpTurn(g_over.wheel > 0 ? 1 : -1);
                    g_over.wheel = 0;
                }
            }
            return 0;
        case WM_INPUT:
            if (hwnd == g_over.hwnd) {
                LpRawInput((HRAWINPUT)lp);
            }
            return DefWindowProcW(hwnd, msg, wp, lp);
        case WM_TIMER:
            if (wp == kLpBuildTimer && hwnd == g_over.hwnd) {
                LpBuildTick();
                return 0;
            }
            if (wp == kLpSwipeTimer && hwnd == g_over.hwnd) {
                LpSwipeTick();
            }
            return 0;
        case WM_MOUSEMOVE: {
            int h = OverHit(lp);
            if (h >= 1000) {
                h = -1;
            }
            if (h != g_over.hover) {
                g_over.hover = h;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            int h = OverHit(lp);
            if (g_over.mode == kOvLaunchpad) {
                if (h >= 2000) {
                    g_over.kind = h - 2000;
                    g_over.page = 0;
                    g_over.drag = 0;
                    g_over.hover = -1;
                    LpFilter();
                    InvalidateRect(hwnd, nullptr, FALSE);
                } else if (h >= 1000) {
                    LpTurn(h - 1000 - g_over.page);
                } else if (h >= 0) {
                    LpLaunch(g_over.page * kLpCols * kLpRows + h);
                } else {
                    const LpGeom G = LpGeo();
                    const float x = GET_X_LPARAM(lp) / G.s, y = GET_Y_LPARAM(lp) / G.s;
                    if (x < G.px || x > G.px + G.pw || y < G.py || y > G.py + G.pd) {
                        CloseOverlay();  // Beside the panel.
                    }
                }
            } else {
                if (h >= 0 && h < (int)g_over.wins.size()) {
                    HWND target = g_over.wins[h].hwnd;
                    if (IsIconic(target)) {
                        ShowWindow(target, SW_RESTORE);
                    }
                    SetForegroundWindow(target);
                }
                CloseOverlay();
            }
            return 0;
        }
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_ARROW));
            return TRUE;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void OpenOverlay(int mode) {
    if (g_over.hwnd) {
        int was = g_over.mode;
        CloseOverlay();
        if (was == mode) {
            return;  // Same corner or command again: toggles off.
        }
    }
    CloseSpotlight();
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(PrimaryMonitor(), &mi)) {
        return;
    }
    g_over = OverState{};
    g_over.mode = mode;
    g_over.mon = mi.rcMonitor;
    g_over.s = PrimaryDpi() / 96.0f;
    const int W = mi.rcMonitor.right - mi.rcMonitor.left, H = mi.rcMonitor.bottom - mi.rcMonitor.top;
    // The screen as it is, small: drawn full size it's a soft blur.
    {
        HDC screen = GetDC(nullptr);
        HDC mem = CreateCompatibleDC(screen);
        const int sw = std::max(1, W / 14), sh = std::max(1, H / 14);
        HBITMAP hb = CreateCompatibleBitmap(screen, sw, sh);
        HGDIOBJ old = SelectObject(mem, hb);
        SetStretchBltMode(mem, HALFTONE);
        StretchBlt(mem, 0, 0, sw, sh, screen, mi.rcMonitor.left, mi.rcMonitor.top, W, H,
                   SRCCOPY | CAPTUREBLT);
        SelectObject(mem, old);
        g_over.bg.reset(Gdiplus::Bitmap::FromHBITMAP(hb, nullptr));
        DeleteObject(hb);
        if (mode == kOvLaunchpad) {
            g_over.shot = CreateCompatibleBitmap(screen, W, H);
            old = SelectObject(mem, g_over.shot);
            BitBlt(mem, 0, 0, W, H, screen, mi.rcMonitor.left, mi.rcMonitor.top,
                   SRCCOPY | CAPTUREBLT);
            SelectObject(mem, old);
        }
        DeleteDC(mem);
        ReleaseDC(nullptr, screen);
    }
    if (mode == kOvLaunchpad) {
        SpotLoadApps();
        LpFilter();
    } else {
        EnumWindows(McEnum, 0);
    }
    g_over.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kOverClass,
                                  mode == kOvLaunchpad ? L"Launchpad" : L"Mission Control",
                                  WS_POPUP, mi.rcMonitor.left, mi.rcMonitor.top, W, H, nullptr,
                                  nullptr, g_hInst, nullptr);
    if (!g_over.hwnd) {
        g_over.bg.reset();
        LpCacheFree();
        return;
    }
    if (mode == kOvLaunchpad) {
        LpRawRegister(true);
    }
    if (mode == kOvMission && Dwm().reg) {
        for (auto& w : g_over.wins) {
            Dwm().reg(g_over.hwnd, w.hwnd, &w.thumb);
        }
        McLayout();
    }
    g_over.openedAt = GetTickCount64();
    {
        // A hot corner fires while another app is in front: an empty input
        // lets Windows hand the overlay the focus.
        ShowWindow(g_over.hwnd, SW_SHOW);
        BringWindowToTop(g_over.hwnd);
        INPUT input{};
        SendInput(1, &input, sizeof(INPUT));
        SetForegroundWindow(g_over.hwnd);
    }
    SetFocus(g_over.hwnd);
    InvalidateRect(g_over.hwnd, nullptr, FALSE);
}

void OpenLaunchpad() {
    OpenOverlay(kOvLaunchpad);
}

void OpenMission() {
    OpenOverlay(kOvMission);
}

// ---------------------------------------------------------------------------
// App lock: every app asks for the password set in the settings before it
// shows (once, until it's closed or it stays in the
// background longer than the set time). A dark glass screen covers it.
// ---------------------------------------------------------------------------

const wchar_t kLockClass[] = L"WindhawkMacTahoeAppLock";

struct AppLockState {
    HWND hwnd = nullptr;
    HWND target = nullptr;   // The locked app's window.
    std::wstring key;        // Its exe (lowercase).
    std::wstring exe, name;
    std::wstring typed;
    RECT mon{};
    float s = 1;
    std::unique_ptr<Gdiplus::Bitmap> bg;
    bool wrong = false, hoverGo = false, hoverCancel = false;
    ULONGLONG shakeAt = 0, waitUntil = 0;
    int fails = 0;
    struct Opened {
        ULONGLONG front = 0, seen = 0;  // Last time in front / with a window.
        DWORD pid = 0;                  // Store apps: open while this runs.
        DWORD owner = 0;                // The process it was unlocked in...
        ULONGLONG started = 0;          // ...and when that started.
    };
    std::map<std::wstring, Opened> open;  // Unlocked apps.
    DWORD pid = 0;
    bool store = false;
    bool reveal = false, hoverEye = false;
    int retries = 0;  // A Store app's frame shows before its content.
    int regrabs = 0;  // Focus taken back from the locked app itself.
    int focusWaits = 0;
    HWND pending = nullptr;  // A window in front that wasn't ready to check yet.
    std::vector<std::pair<HWND, ULONGLONG>> shown;  // New windows, checked a moment later.
    UINT_PTR shownTimer = 0;
    bool unlocking = false;
};
[[clang::no_destroy]] AppLockState g_lock;

#ifdef APPLOCK_TEST_PW
void LockLog(PCWSTR fmt, ...) {
    wchar_t buf[600];
    va_list a;
    va_start(a, fmt);
    _vsnwprintf_s(buf, ARRAYSIZE(buf), _TRUNCATE, fmt, a);
    va_end(a);
    FILE* f = nullptr;
    if (_wfopen_s(&f, L"C:/Users/Public/applock-test.log", L"a, ccs=UTF-8") == 0 && f) {
        fputws(buf, f);
        fputwc(10, f);
        fclose(f);
    }
}
#else
#define LockLog(...) ((void)0)
#endif

constexpr UINT_PTR kLockAnimTimer = 1, kLockCheckTimer = 2, kLockFocusTimer = 3;

// "\Device\HarddiskVolume3\..." to "C:\...".
std::wstring DosPathOf(std::wstring const& nt) {
    wchar_t drive[3] = L"A:";
    wchar_t dev[MAX_PATH];
    for (wchar_t c = L'A'; c <= L'Z'; c++) {
        drive[0] = c;
        if (QueryDosDeviceW(drive, dev, MAX_PATH)) {
            const size_t n = wcslen(dev);
            if (nt.size() > n && _wcsnicmp(nt.c_str(), dev, n) == 0 && nt[n] == 92) {
                return std::wstring(drive) + nt.substr(n);
            }
        }
    }
    return L"";
}

std::wstring ProcessPath(DWORD pid) {
    std::wstring r;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (h) {
        wchar_t buf[MAX_PATH * 2];
        DWORD n = ARRAYSIZE(buf);
        if (QueryFullProcessImageNameW(h, 0, buf, &n)) {
            r.assign(buf, n);
        }
        CloseHandle(h);
    }
    if (r.empty() && pid) {
        // Apps running as administrator can't be opened from here; the system
        // still gives their program's path by process id.
        struct {
            HANDLE id;
            struct {
                USHORT Length, MaximumLength;
                PWSTR Buffer;
            } name;
        } info{};
        std::vector<wchar_t> buf(1024);
        info.id = (HANDLE)(ULONG_PTR)pid;
        info.name.Buffer = buf.data();
        info.name.MaximumLength = (USHORT)(buf.size() * sizeof(wchar_t));
        using Query_t = LONG(NTAPI*)(ULONG, PVOID, ULONG, PULONG);
        static auto query = (Query_t)GetProcAddress(GetModuleHandleW(L"ntdll.dll"),
                                                    "NtQuerySystemInformation");
        // 88 = SystemProcessIdInformation.
        if (query && query(88, &info, sizeof(info), nullptr) >= 0 && info.name.Length) {
            r = DosPathOf(std::wstring(info.name.Buffer, info.name.Length / sizeof(wchar_t)));
        }
    }
    return r;
}

ULONGLONG ProcessStarted(DWORD pid) {
    FILETIME c{}, x, k, u;
    if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        if (!GetProcessTimes(h, &c, &x, &k, &u)) {
            c = {};
        }
        CloseHandle(h);
    }
    return ((ULONGLONG)c.dwHighDateTime << 32) | c.dwLowDateTime;
}

// The unlocked apps are kept in the mod's storage, so an Explorer restart
// doesn't ask again for apps that stayed open. Each one counts only while the
// very process it was unlocked in runs: after the PC restarts, all ask.
void LockSaveOpen() {
    std::wstring v;
    for (auto const& [key, o] : g_lock.open) {
        if (o.started) {
            v += std::to_wstring(o.owner) + L"|" + std::to_wstring(o.started) +
                 (o.pid ? L"|1|" : L"|0|") + key + L"\n";
        }
    }
    Wh_SetStringValue(L"appLockOpen", v.c_str());
}

void LockLoadOpen() {
    std::vector<wchar_t> buf(32768);
    Wh_GetStringValue(L"appLockOpen", buf.data(), buf.size());
    const ULONGLONG now = GetTickCount64();
    for (wchar_t *ctx = nullptr, *line = wcstok_s(buf.data(), L"\n", &ctx); line;
         line = wcstok_s(nullptr, L"\n", &ctx)) {
        unsigned long owner = 0;
        unsigned long long started = 0;
        int store = 0, at = 0;
        if (swscanf_s(line, L"%lu|%llu|%d|%n", &owner, &started, &store, &at) != 3 || !at ||
            !started || ProcessStarted(owner) != started ||
            _wcsicmp(ProcessPath(owner).c_str(), line + at)) {
            continue;
        }
        g_lock.open[line + at] = {now, now, store ? owner : 0, owner, started};
    }
}

BOOL CALLBACK LockFindCore(HWND child, LPARAM lp) {
    wchar_t cls[64];
    DWORD pid = 0, own = 0;
    GetWindowThreadProcessId(child, &pid);
    GetWindowThreadProcessId(GetParent(child), &own);
    if (GetClassNameW(child, cls, 64) && wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 &&
        pid != own) {
        *(DWORD*)lp = pid;
        return FALSE;
    }
    return TRUE;
}

// The app behind a window (lowercase exe path); empty if it isn't locked.
std::wstring LockKeyOf(HWND hwnd, std::wstring* exeOut = nullptr, DWORD* pidOut = nullptr,
                        bool* frameOut = nullptr) {
    if (!hwnd || !IsWindowVisible(hwnd)) {
        return L"";
    }
    // Click-through overlays (game and GPU overlays) aren't apps the user opened.
    if (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TRANSPARENT) {
        LockLog(L"  keyof: transparent");
        return L"";
    }
    // Finder opened by another app to pick files to upload: the user asked for no password.
    if (GetPropW(hwnd, L"MacamPicker")) {
        LockLog(L"  keyof: file picker");
        return L"";
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) {
        // Explorer itself: only File Explorer windows; never the shell or this mod.
        wchar_t cls[64];
        if (!GetClassNameW(hwnd, cls, 64) || wcscmp(cls, L"CabinetWClass") != 0) {
            return L"";
        }
    }
    std::wstring path = ProcessPath(pid);
    LockLog(L"  keyof pid=%u path=%s", pid, path.c_str());
    std::wstring low = path;
    std::transform(low.begin(), low.end(), low.begin(), ::towlower);
    const size_t sl = low.find_last_of(L'\\');
    const std::wstring file = sl == std::wstring::npos ? low : low.substr(sl + 1);
    if (file == L"applicationframehost.exe") {
        // Store apps: the app is the CoreWindow's process inside the frame.
        if (frameOut) {
            *frameOut = true;
        }
        DWORD inner = 0;
        EnumChildWindows(hwnd, LockFindCore, (LPARAM)&inner);
        if (!inner) {
            return L"";
        }
        pid = inner;
        path = ProcessPath(inner);
        low = path;
        std::transform(low.begin(), low.end(), low.begin(), ::towlower);
    }
    // The Windows shell, sign-in, UAC and system prompts are never locked:
    // locking them could shut the user out of the PC.
    static const wchar_t* const kSystem[] = {
        L"\\shellexperiencehost.exe", L"\\startmenuexperiencehost.exe", L"\\searchhost.exe",
        L"\\searchapp.exe",           L"\\textinputhost.exe",           L"\\lockapp.exe",
        L"\\logonui.exe",             L"\\consent.exe",                 L"\\credentialuibroker.exe",
        L"\\shellhost.exe",           L"\\screenclippinghost.exe",      L"\\pickerhost.exe",
        L"\\dwm.exe",                 L"\\csrss.exe",                   L"\\sihost.exe",
        L"\\applicationframehost.exe"};
    if (low.empty()) {
        return L"";
    }
    for (auto* x : kSystem) {
        if (low.ends_with(x)) {
            return L"";
        }
    }
    // Windows' own apps are left open: everything in the Windows folder
    // (Settings, Task Manager, File Explorer, Command Prompt, Registry
    // Editor...) and Windows' inbox Store apps (Terminal, Notepad, Calculator,
    // Paint, Photos, Store...).
    static const std::wstring windir = [] {
        wchar_t w[MAX_PATH] = L"";
        GetWindowsDirectoryW(w, MAX_PATH);
        std::wstring s = w;
        std::transform(s.begin(), s.end(), s.begin(), ::towlower);
        return s + L"\\";
    }();
    // Our own apps: System Settings stays open like Windows' own, Finder is
    // locked whenever File Explorer is, since it shows the same files.
    static const std::wstring macdir = [] {
        std::wstring d = MacDir();
        std::transform(d.begin(), d.end(), d.begin(), ::towlower);
        return d;
    }();
    if (!macdir.empty() && low == macdir + L"system settings.exe") {
        return L"";
    }
    const bool macFinder = !macdir.empty() && low == macdir + L"finder.exe";
    // "Apps to lock (only these)": when the list is filled, only the apps in it
    // ask for the password and every other app stays open. Tools and Windows'
    // own apps can be locked too when the user picks them.
    if (!g_s.appLockOnly.empty()) {
        const size_t psl = low.find_last_of(L'\\');
        const std::wstring name = psl == std::wstring::npos ? low : low.substr(psl + 1);
        bool listed = false;
        for (auto const& n : g_s.appLockOnly) {
            if (name == n || (macFinder && n == L"explorer.exe")) {
                listed = true;
                break;
            }
        }
        if (!listed) {
            return L"";
        }
        if (exeOut) {
            *exeOut = path;
        }
        if (pidOut) {
            *pidOut = pid;
        }
        return low;
    }
    // Except File Explorer and Notepad, which are locked like other apps.
    const bool alwaysLock = low.ends_with(L"notepad.exe") || low.ends_with(L"explorer.exe") ||
                            macFinder;
    if (alwaysLock) {
        if (exeOut) {
            *exeOut = path;
        }
        if (pidOut) {
            *pidOut = pid;
        }
        return low;
    }
    // Tools and companion apps (system utilities, drivers' control panels,
    // security, sync and helper apps) are left open, and so are the programs
    // named in the settings.
    {
        static const wchar_t* const kToolDirs[] = {
            L"\\powertoys\\", L"\\fancontrol\\", L"\\amd\\", L"\\ati technologies\\",
            L"\\nvidia corporation\\", L"\\realtek\\", L"\\intel\\", L"\\espanso\\",
            L"\\grammarly\\", L"\\microsoft onedrive\\", L"\\reasonlabs\\", L"\\winrar\\",
            L"\\zippex\\", L"\\7-zip\\", L"\\wsl\\wslsettings\\",
            L"\\discord\\"};
        for (auto* d : kToolDirs) {
            if (low.find(d) != std::wstring::npos) {
                return L"";
            }
        }
        static const wchar_t* const kToolFiles[] = {L"\\wsl.exe", L"\\spotify.exe",
                                                    L"\\msedge.exe"};
        for (auto* f : kToolFiles) {
            if (low.ends_with(f)) {
                return L"";
            }
        }
        const std::wstring fileName = low.substr(low.find_last_of(L'\\') + 1);
        for (auto const& n : g_s.appLockFree) {
            if (fileName == n) {
                return L"";
            }
        }
    }
    if (windir.size() > 3 && low.starts_with(windir)) {
        return L"";
    }
    // Ours that stand in for Windows' Calculator, Clock and Task Manager, open
    // above too. Notes, Reminders and Calendar hold what the user wrote.
    if (!macdir.empty() && (low == macdir + L"calculator.exe" || low == macdir + L"clock.exe" ||
                            low == macdir + L"activity monitor.exe")) {
        return L"";
    }
    if (const size_t wa = low.find(L"\\windowsapps\\"); wa != std::wstring::npos) {
        const std::wstring pkg = low.substr(wa + 13);
        static const wchar_t* const kInbox[] = {L"microsoft.windows", L"microsoftwindows.",
                                                L"microsoft.paint_", L"microsoft.screensketch_",
                                                L"microsoft.zunemusic_", L"microsoft.zunevideo_",
                                                L"microsoft.getstarted_", L"microsoft.gethelp_",
                                                L"microsoft.todos_", L"microsoft.bingweather_",
                                                L"microsoft.bingnews_", L"microsoft.xboxgamingoverlay_",
                                                L"microsoft.powerautomatedesktop_",
                                                L"microsoftcorporationii.quickassist_",
                                                // Tools and companions from the Store.
                                                L"microsoft.commandpalette_",
                                                L"microsoft.sechealthui_",
                                                L"microsoft.6365217ce6eb4_",
                                                L"microsoft.yourphone_",
                                                L"pythonsoftwarefoundation.pythonmanager_",
                                                L"spotifyab.spotifymusic_"};
        for (auto* x : kInbox) {
            if (pkg.starts_with(x)) {
                return L"";
            }
        }
    }
    if (exeOut) {
        *exeOut = path;
    }
    if (pidOut) {
        *pidOut = pid;
    }
    return low;
}

void LockCapture() {
    const int W = g_lock.mon.right - g_lock.mon.left, H = g_lock.mon.bottom - g_lock.mon.top;
    // Very small: drawn full size, nothing of the app can be read.
    const int sw = std::max(1, W / 48), sh = std::max(1, H / 48);
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    HBITMAP hb = CreateCompatibleBitmap(screen, sw, sh);
    HGDIOBJ old = SelectObject(mem, hb);
    SetStretchBltMode(mem, HALFTONE);
    StretchBlt(mem, 0, 0, sw, sh, screen, g_lock.mon.left, g_lock.mon.top, W, H, SRCCOPY);
    SelectObject(mem, old);
    g_lock.bg.reset(Gdiplus::Bitmap::FromHBITMAP(hb, nullptr));
    DeleteObject(hb);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

Gdiplus::RectF LockField() {
    const float Wd = (g_lock.mon.right - g_lock.mon.left) / g_lock.s,
                Hd = (g_lock.mon.bottom - g_lock.mon.top) / g_lock.s;
    return Gdiplus::RectF(Wd / 2 - 140, Hd / 2 + 60, 280, 40);
}

Gdiplus::RectF LockEyeRect() {
    auto f = LockField();
    return Gdiplus::RectF(f.X + f.Width - f.Height - 34, f.Y + 4, 32, f.Height - 8);
}

Gdiplus::RectF LockCancelRect() {
    auto f = LockField();
    return Gdiplus::RectF(f.X + 70, f.Y + 78, 140, 30);
}

void LockPaint(HDC dc) {
    using namespace Gdiplus;
    const float s = g_lock.s;
    const int W = g_lock.mon.right - g_lock.mon.left, H = g_lock.mon.bottom - g_lock.mon.top;
    const float Wd = W / s, Hd = H / s;
    Bitmap buf(W, H, PixelFormat32bppPARGB);
    Graphics g(&buf);
    WPaint w = WBegin(&g, s);
    if (g_lock.bg) {
        ImageAttributes ia;
        ia.SetWrapMode(WrapModeTileFlipXY);
        g.SetInterpolationMode(InterpolationModeHighQualityBilinear);
        g.DrawImage(g_lock.bg.get(), Rect(0, 0, W, H), 0, 0, (INT)g_lock.bg->GetWidth(),
                    (INT)g_lock.bg->GetHeight(), UnitPixel, &ia);
    }
    // Dark clear glass, like the dock.
    SolidBrush dim(Color(205, 8, 8, 14));
    g.FillRectangle(&dim, 0, 0, W, H);
    const float cy = Hd / 2;
    // App icon on a glass plate.
    const float d = 96;
    WGlass(w, Wd / 2 - d / 2 - 14, cy - 150, d + 28, d + 28, 30, Color(38, 255, 255, 255));
    auto ic = SpotIcon(g_lock.exe);
    if (ic && !ic->failed && ic->w > 0) {
        Bitmap ib(ic->w, ic->h, ic->w * 4, PixelFormat32bppPARGB, (BYTE*)ic->px.data());
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.DrawImage(&ib, RectF((Wd / 2 - d / 2) * s, (cy - 136) * s, d * s, d * s));
    } else {
        WGlyph(w, 0xE71D, Wd / 2, cy - 136 + d / 2, 34, kWWhite);
    }
    // Lock badge.
    WGlass(w, Wd / 2 + d / 2 - 15, cy - 136 + d - 21, 34, 34, 17, Color(235, 16, 17, 21));
    WGlyph(w, 0xE72E, Wd / 2 + d / 2 + 2, cy - 136 + d - 4, 14, kWWhite);
    WText(w, g_lock.name.c_str(), 0, cy - 22, Wd, 34, 20, FontStyleBold, kWWhite, 1);
    std::wstring sub = Tr(L"is locked. Enter the password to open it.",
                          L"terkunci. Masukkan kata sandi untuk membukanya.");
    const ULONGLONG now = GetTickCount64();
    if (now < g_lock.waitUntil) {
        wchar_t t[96];
        swprintf_s(t, Tr(L"Too many tries. Try again in %llu s.",
                         L"Terlalu banyak percobaan. Coba lagi dalam %llu dtk."),
                   (g_lock.waitUntil - now + 999) / 1000);
        sub = t;
    } else if (g_lock.wrong) {
        sub = Tr(L"Wrong password.", L"Kata sandi salah.");
    }
    WText(w, sub.c_str(), 0, cy + 14, Wd, 24, 11, FontStyleRegular,
          g_lock.wrong || now < g_lock.waitUntil ? Color(255, 255, 105, 97) : kWDim, 1);
    // Password field (shakes when wrong).
    RectF f = LockField();
    const float t = (now - g_lock.shakeAt) / 1000.0f;
    if (t < 0.5f) {
        f.X += std::sin(t * 60) * 14 * (1 - t / 0.5f);
    }
    WGlass(w, f.X, f.Y, f.Width, f.Height, f.Height / 2, Color(48, 255, 255, 255));
    if (g_lock.typed.empty()) {
        WText(w, Tr(L"Password", L"Kata Sandi"), f.X + 20, f.Y, f.Width - 60, f.Height, 11.5f,
              FontStyleRegular, kWDim);
    } else if (g_lock.reveal) {
        std::wstring shown = g_lock.typed;
        if (shown.size() > 22) {
            shown = L"…" + shown.substr(shown.size() - 21);  // The end, where it's typed.
        }
        WText(w, shown.c_str(), f.X + 20, f.Y, f.Width - 100, f.Height, 12, FontStyleRegular,
              kWWhite);
        SecureZeroMemory(shown.data(), shown.size() * sizeof(wchar_t));
    } else {
        const int n = (int)std::min<size_t>(g_lock.typed.size(), 16);
        for (int i = 0; i < n; i++) {
            WCircle(w, f.X + 26 + i * 12, f.Y + f.Height / 2, 7, kWWhite);
        }
    }
    {
        // Show / hide what's typed.
        const auto e = LockEyeRect();
        const float ex = e.X + e.Width / 2 - (f.X - LockField().X) * 0, ey = e.Y + e.Height / 2;
        if (g_lock.hoverEye) {
            WCircle(w, ex + (f.X - LockField().X), ey, e.Height, Color(40, 255, 255, 255));
        }
        WGlyph(w, g_lock.reveal ? 0xED1A : 0xE890, ex + (f.X - LockField().X), ey, 13,
               g_lock.reveal ? kWWhite : kWDim);
    }
    if (GetKeyState(VK_CAPITAL) & 1) {
        const auto lf = LockField();
        WText(w, Tr(L"\x21EA  Caps Lock is on", L"\x21EA  Caps Lock menyala"), lf.X,
              lf.Y + lf.Height + 8, lf.Width, 22, 10.5f, FontStyleBold,
              Color(255, 255, 196, 64), 1);
    }
    // Go button.
    const float gx = f.X + f.Width - f.Height / 2, gy = f.Y + f.Height / 2;
    WGlass(w, gx - (f.Height - 10) / 2, gy - (f.Height - 10) / 2, f.Height - 10,
           f.Height - 10, (f.Height - 10) / 2,
            g_lock.typed.empty() ? Color(50, 255, 255, 255)
                                 : (g_lock.hoverGo ? Color(255, 60, 160, 255) : kWBlue));
    WGlyph(w, 0xE72A, gx, gy, 12, kWWhite);
    // Cancel.
    RectF c = LockCancelRect();
    if (g_lock.hoverCancel) {
        WGlass(w, c.X, c.Y, c.Width, c.Height, c.Height / 2, Color(40, 255, 255, 255));
    }
    WText(w, Tr(L"Cancel", L"Batal"), c.X, c.Y, c.Width, c.Height, 11, FontStyleRegular, kWDim,
          1);
    Graphics out(dc);
    out.SetCompositingMode(CompositingModeSourceCopy);
    out.DrawImage(&buf, 0, 0);
}

BOOL CALLBACK LockMinimizeEnum(HWND hwnd, LPARAM) {
    // Only real app windows: a minimized tool window or popup has no taskbar
    // button to hide in and would stay as a stub in the bottom-left corner.
    const LONG_PTR st = GetWindowLongPtrW(hwnd, GWL_STYLE),
                   ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (IsWindowVisible(hwnd) && !IsIconic(hwnd) && !GetWindow(hwnd, GW_OWNER) &&
        (st & WS_MINIMIZEBOX) && AppFrame(hwnd, st) && !(ex & WS_EX_TOOLWINDOW) &&
        LockKeyOf(hwnd) == g_lock.key) {
        ShowWindow(hwnd, SW_MINIMIZE);
    }
    return TRUE;
}

// Cancel quits the app: each of its windows is asked to close, as its own
// close button does (an app still asks to save, and keeps running in the tray
// if it does so on close). A window that's still there a moment later (one
// that refused, or an app run as administrator) is minimized.
std::wstring g_lockQuitKey;

BOOL CALLBACK LockQuitEnum(HWND hwnd, LPARAM lp) {
    if (IsWindowVisible(hwnd) && !GetWindow(hwnd, GW_OWNER) && LockKeyOf(hwnd) == g_lockQuitKey) {
        if (lp) {
            PostMessageW(hwnd, WM_SYSCOMMAND, SC_CLOSE, 0);
        } else if (!IsIconic(hwnd)) {
            const LONG_PTR st = GetWindowLongPtrW(hwnd, GWL_STYLE),
                           ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
            if ((st & WS_MINIMIZEBOX) && AppFrame(hwnd, st) &&
                !(ex & WS_EX_TOOLWINDOW)) {
                ShowWindow(hwnd, SW_MINIMIZE);
            }
        }
    }
    return TRUE;
}

void CALLBACK LockQuitCheck(HWND, UINT, UINT_PTR id, DWORD) {
    KillTimer(nullptr, id);
    // Unless it was opened with the password meanwhile.
    if (!g_lockQuitKey.empty() && !g_lock.open.contains(g_lockQuitKey) &&
        !(g_lock.hwnd && g_lock.key == g_lockQuitKey)) {
        EnumWindows(LockQuitEnum, 0);
    }
    g_lockQuitKey.clear();
}

void LockClose(bool unlocked, bool quit = false) {
    LockLog(L"close unlocked=%d hwnd=%p", unlocked, g_lock.hwnd);
    if (!g_lock.hwnd) {
        return;
    }
    HWND h = g_lock.hwnd;
    g_lock.hwnd = nullptr;
    g_lock.bg.reset();
    SecureZeroMemory(g_lock.typed.data(), g_lock.typed.size() * sizeof(wchar_t));
    g_lock.typed.clear();
    g_lock.reveal = false;
    if (unlocked) {
        const ULONGLONG now = GetTickCount64();
        auto& o = g_lock.open[g_lock.key];
        o.front = o.seen = now;
        o.pid = g_lock.store ? g_lock.pid : 0;
        o.owner = g_lock.pid;
        o.started = ProcessStarted(g_lock.pid);
        LockSaveOpen();
        DestroyWindow(h);
        if (IsWindow(g_lock.target)) {
            if (IsIconic(g_lock.target)) {
                ShowWindow(g_lock.target, SW_RESTORE);
            }
            SetForegroundWindow(g_lock.target);
        }
    } else if (quit && !g_lock.key.empty()) {
        // Cancel: the app is closed.
        g_lockQuitKey = g_lock.key;
        EnumWindows(LockQuitEnum, 1);
        DestroyWindow(h);
        SetTimer(nullptr, 0, 1500, LockQuitCheck);
    } else {
        // Not opened: the app goes away (minimized) so nothing of it shows.
        EnumWindows(LockMinimizeEnum, 0);
        DestroyWindow(h);
    }
    g_lock.target = nullptr;
}

bool LockPasswordOk() {
    const std::wstring& a = g_lock.typed;
    const std::wstring& b = g_s.appLockPassword;
    unsigned diff = (unsigned)(a.size() ^ b.size());
    for (size_t i = 0; i < a.size(); i++) {
        diff |= (unsigned)(a[i] ^ (i < b.size() ? b[i] : 0));
    }
    return diff == 0 && !b.empty();
}

void LockSubmit() {
    const ULONGLONG now = GetTickCount64();
    if (g_lock.typed.empty() || now < g_lock.waitUntil) {
        return;
    }
    LockLog(L"submit len=%d ok=%d", (int)g_lock.typed.size(), (int)LockPasswordOk());
    if (LockPasswordOk()) {
        g_lock.fails = 0;
        LockClose(true);
        return;
    }
    g_lock.wrong = true;
    g_lock.shakeAt = now;
    SecureZeroMemory(g_lock.typed.data(), g_lock.typed.size() * sizeof(wchar_t));
    g_lock.typed.clear();
    if (++g_lock.fails >= 5) {
        g_lock.fails = 0;
        g_lock.waitUntil = now + 30000;
    }
    SetTimer(g_lock.hwnd, kLockAnimTimer, 16, nullptr);
    InvalidateRect(g_lock.hwnd, nullptr, FALSE);
}

void LockTakeFocus();

LRESULT CALLBACK LockWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            if (hwnd == g_lock.hwnd) {
                LockPaint(dc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE && hwnd == g_lock.hwnd && !g_lock.unlocking) {
                // Decided a moment later, once it's clear what took the focus.
                SetTimer(hwnd, kLockFocusTimer, 80, nullptr);
            }
            return 0;
        case WM_CLOSE:
            if (hwnd == g_lock.hwnd) {
                LockClose(false, true);
            } else {
                DestroyWindow(hwnd);
            }
            return 0;
        case WM_CHAR:
            if (wp == VK_BACK) {
                if (!g_lock.typed.empty()) {
                    g_lock.typed.pop_back();
                }
            } else if (wp == VK_RETURN) {
                LockSubmit();
                return 0;
            } else if (wp >= 32 && wp != 127 && g_lock.typed.size() < 128) {
                g_lock.typed += (wchar_t)wp;
                g_lock.wrong = false;
            } else {
                return 0;
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_KEYDOWN:
        case WM_KEYUP:
            if (wp == VK_ESCAPE && msg == WM_KEYDOWN) {
                LockClose(false, true);
            } else if (wp == VK_CAPITAL) {
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_TIMER:
            if (wp == kLockFocusTimer) {
                KillTimer(hwnd, kLockFocusTimer);
                if (hwnd != g_lock.hwnd) {
                    return 0;
                }
                HWND fg = GetForegroundWindow();
                if (fg == hwnd) {
                    return 0;
                }
                if (fg && !IsWindowVisible(fg) && g_lock.focusWaits++ < 15) {
                    // Not shown yet: can't tell whose it is. Look again shortly.
                    SetTimer(hwnd, kLockFocusTimer, 100, nullptr);
                    return 0;
                }
                DWORD fpid = 0;
                GetWindowThreadProcessId(fg, &fpid);
                LockLog(L"focus lost to %p pid=%u key=%s regrabs=%d", fg, fpid,
                        LockKeyOf(fg).c_str(), g_lock.regrabs);
                // The locked app itself took the focus (a splash screen, its main
                // window, a dialog) or nothing has it: the lock stays and asks.
                if (!fg || LockKeyOf(fg) == g_lock.key ||
                    (g_lock.pid && fpid == g_lock.pid)) {
                    if (g_lock.regrabs++ < 40) {
                        LockTakeFocus();
                    }
                    return 0;
                }
                // Another app or the dock was picked: the locked one is hidden again.
                LockClose(false);
                return 0;
            }
            if (wp == kLockAnimTimer) {
                const ULONGLONG now = GetTickCount64();
                if (now - g_lock.shakeAt > 600 && now >= g_lock.waitUntil) {
                    KillTimer(hwnd, kLockAnimTimer);
                }
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEMOVE: {
            const float x = GET_X_LPARAM(lp) / g_lock.s, y = GET_Y_LPARAM(lp) / g_lock.s;
            auto f = LockField();
            const bool go = std::hypot(x - (f.X + f.Width - f.Height / 2),
                                       y - (f.Y + f.Height / 2)) < f.Height / 2;
            const bool cancel = LockCancelRect().Contains(x, y);
            const bool eye = LockEyeRect().Contains(x, y);
            if (go != g_lock.hoverGo || cancel != g_lock.hoverCancel || eye != g_lock.hoverEye) {
                g_lock.hoverGo = go;
                g_lock.hoverCancel = cancel;
                g_lock.hoverEye = eye;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (g_lock.hoverEye) {
                g_lock.reveal = !g_lock.reveal;
                InvalidateRect(hwnd, nullptr, FALSE);
            } else if (g_lock.hoverGo) {
                LockSubmit();
            } else if (g_lock.hoverCancel) {
                LockClose(false, true);
            }
            return 0;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, g_lock.hoverGo || g_lock.hoverCancel || g_lock.hoverEye
                                               ? IDC_HAND
                                                                                : IDC_ARROW));
            return TRUE;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void LockTakeFocus() {
    // An empty input lets Windows hand the lock screen the focus.
    INPUT input{};
    SendInput(1, &input, sizeof(INPUT));
    BringWindowToTop(g_lock.hwnd);
    BOOL ok = SetForegroundWindow(g_lock.hwnd);
    SetFocus(g_lock.hwnd);
    LockLog(L"takefocus ok=%d fg=%p", ok, GetForegroundWindow());
}


// ---- App lock: the app a window belongs to, as Start shows it -------------
// Name and icon on the lock come from the app's Start entry (the same ones
// Launchpad shows), found like the taskbar does: by the window's or process'
// app ID, then by the program the entry starts, then by the program being in
// a folder inside that one's folder (updaters keep versions in subfolders).

struct LockFaceEntry {
    std::wstring name, parse, parseLow, target, targetDir;
};

struct LockFaceIndex {
    std::vector<LockFaceEntry> apps;
    ULONGLONG tick = 0;
};

LockFaceIndex g_face;

const GUID kIID_IShellItem2X = {
    0x7e9fb0d3, 0x919f, 0x4307, {0xab, 0x2e, 0x9b, 0x18, 0x60, 0x31, 0x0c, 0x93}};
const PROPERTYKEY kPKEY_LinkTargetX = {
    {0xb9b4b3fc, 0x2b51, 0x4a42, {0xb5, 0xd8, 0x32, 0x41, 0x46, 0xaf, 0xcf, 0x25}}, 2};
const PROPERTYKEY kPKEY_AppUserModelIdX = {
    {0x9f4c2855, 0x9f79, 0x4b39, {0xa8, 0xd0, 0xe1, 0xd4, 0x2d, 0xe1, 0xd5, 0xf3}}, 5};
const GUID kIID_IPropertyStoreX = {
    0x886d8eeb, 0x8cf2, 0x4446, {0x8d, 0x02, 0xcd, 0xba, 0x1d, 0xbd, 0xcf, 0x99}};

std::vector<LockFaceEntry> LockFaceRead() {
    std::vector<LockFaceEntry> apps;
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    IShellItem* folder = nullptr;
    if (SUCCEEDED(SHGetKnownFolderItem(kFOLDERID_AppsFolderX, KF_FLAG_DEFAULT, nullptr,
                                       kIID_IShellItemX, (void**)&folder)) &&
        folder) {
        IEnumShellItems* en = nullptr;
        if (SUCCEEDED(folder->BindToHandler(nullptr, kBHID_EnumItemsX, kIID_IEnumShellItemsX,
                                            (void**)&en)) &&
            en) {
            IShellItem* item = nullptr;
            while (apps.size() < 3000 && en->Next(1, &item, nullptr) == S_OK && item) {
                PWSTR name = nullptr, parse = nullptr, target = nullptr;
                if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) &&
                    SUCCEEDED(item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &parse)) &&
                    name && parse && *name && *parse) {
                    LockFaceEntry e;
                    e.name = name;
                    e.parse = parse;
                    e.parseLow = LowerStr(e.parse);
                    IShellItem2* i2 = nullptr;
                    if (SUCCEEDED(item->QueryInterface(kIID_IShellItem2X, (void**)&i2)) && i2) {
                        if (SUCCEEDED(i2->GetString(kPKEY_LinkTargetX, &target)) && target) {
                            e.target = LowerStr(target);
                        }
                        i2->Release();
                    }
                    // Only programs count as the target (not pages or folders).
                    if (e.target.size() < 6 || !e.target.ends_with(L".exe") ||
                        e.target.find(L':') != 1) {
                        e.target.clear();
                    } else {
                        e.targetDir = e.target.substr(0, e.target.find_last_of(L'\\'));
                    }
                    if (LowerStr(e.name).find(L"uninstall") == std::wstring::npos) {
                        apps.push_back(std::move(e));
                    }
                }
                CoTaskMemFree(name);
                CoTaskMemFree(parse);
                CoTaskMemFree(target);
                item->Release();
                item = nullptr;
            }
            en->Release();
        }
        folder->Release();
    }
    if (SUCCEEDED(co)) {
        CoUninitialize();
    }
    return apps;
}

std::mutex g_faceLock;
std::vector<LockFaceEntry> g_faceNew;  // Read by the worker, taken over by the clock thread.
std::atomic<bool> g_faceBusy{false};

// Never waits: reading the list takes seconds, and the app would stay readable
// meanwhile. The list at hand is used while a newer one is read.
void LockFaceLoad() {
    const ULONGLONG now = GetTickCount64();
    {
        std::lock_guard<std::mutex> lock(g_faceLock);
        if (!g_faceNew.empty()) {
            g_face.apps = std::move(g_faceNew);
            g_faceNew.clear();
            g_face.tick = now;
        }
    }
    if ((!g_face.apps.empty() && now - g_face.tick < 2 * 60 * 1000) || g_faceBusy.exchange(true)) {
        return;
    }
    if (!BgPost([] {
            auto apps = LockFaceRead();
            {
                std::lock_guard<std::mutex> lock(g_faceLock);
                g_faceNew = std::move(apps);
            }
            g_faceBusy = false;
        })) {
        g_faceBusy = false;
    }
}

std::wstring LockWindowAppId(HWND h) {
    std::wstring id;
    IPropertyStore* ps = nullptr;
    if (h && SUCCEEDED(SHGetPropertyStoreForWindow(h, kIID_IPropertyStoreX, (void**)&ps)) && ps) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(ps->GetValue(kPKEY_AppUserModelIdX, &v)) && v.vt == VT_LPWSTR &&
            v.pwszVal) {
            id = v.pwszVal;
        }
        PropVariantClear(&v);
        ps->Release();
    }
    return id;
}

std::wstring LockProcessAppId(DWORD pid) {
    std::wstring id;
    using Fn = LONG(WINAPI*)(HANDLE, UINT32*, PWSTR);
    static Fn fn = (Fn)GetProcAddress(GetModuleHandleW(L"kernel32.dll"),
                                      "GetApplicationUserModelId");
    if (!fn || !pid) {
        return id;
    }
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (p) {
        wchar_t buf[512];
        UINT32 n = ARRAYSIZE(buf);
        if (fn(p, &n, buf) == ERROR_SUCCESS) {
            id = buf;
        }
        CloseHandle(p);
    }
    return id;
}

// A folder too common to say which app a program in it belongs to.
bool LockFaceCommonDir(std::wstring const& d) {
    static const std::vector<std::wstring> roots = [] {
        std::vector<std::wstring> v;
        for (auto id : {&FOLDERID_ProgramFiles, &FOLDERID_ProgramFilesX86,
                        &FOLDERID_UserProgramFiles, &FOLDERID_LocalAppData,
                        &FOLDERID_RoamingAppData, &FOLDERID_Profile, &FOLDERID_Windows,
                        &FOLDERID_ProgramData}) {
            PWSTR s = nullptr;
            if (SUCCEEDED(SHGetKnownFolderPath(*id, 0, nullptr, &s)) && s) {
                v.push_back(LowerStr(s));
            }
            CoTaskMemFree(s);
        }
        return v;
    }();
    if (d.size() <= 3) {
        return true;  // A drive's root.
    }
    for (auto const& r : roots) {
        if (d == r || (d.starts_with(r + L"\\") && r.find(L"\\windows") != std::wstring::npos)) {
            return true;
        }
    }
    return false;
}

// Picks the entry when exactly one app is meant (shortcuts to one program
// with different names, such as cmd.exe, say nothing).
const LockFaceEntry* LockFaceOne(std::vector<const LockFaceEntry*> const& c) {
    if (c.empty()) {
        return nullptr;
    }
    for (auto* e : c) {
        if (_wcsicmp(e->name.c_str(), c[0]->name.c_str()) != 0) {
            return nullptr;
        }
    }
    return c[0];
}

const LockFaceEntry* LockFaceFind(HWND target, DWORD pid, std::wstring const& exe) {
    LockFaceLoad();
    // 1. App ID: the process' (Store and packaged apps), then the window's.
    for (std::wstring id : {LockProcessAppId(pid), LockWindowAppId(target)}) {
        id = LowerStr(id);
        if (id.empty()) {
            continue;
        }
        for (auto const& e : g_face.apps) {
            if (e.parseLow == id) {
                return &e;
            }
        }
    }
    const std::wstring low = LowerStr(exe);
    if (low.empty()) {
        return nullptr;
    }
    // File Explorer: its own entry (it names no program, and other shortcuts
    // such as folders start explorer.exe too).
    if (low.ends_with(L"\\explorer.exe")) {
        for (auto const& e : g_face.apps) {
            if (e.parseLow == L"microsoft.windows.explorer") {
                return &e;
            }
        }
        return nullptr;
    }
    // 2. The very program an entry starts.
    std::vector<const LockFaceEntry*> c;
    for (auto const& e : g_face.apps) {
        if (!e.target.empty() && e.target == low) {
            c.push_back(&e);
        }
    }
    if (!c.empty()) {
        return LockFaceOne(c);  // Ambiguous: no guess.
    }
    // 3. In a folder inside an entry's program folder: the deepest such
    // folder; among entries there, one starting a program named like this one
    // wins, else it has to be the only app there.
    const std::wstring file = low.substr(low.find_last_of(L'\\') + 1);
    size_t best = 0;
    for (auto const& e : g_face.apps) {
        if (e.targetDir.empty() || LockFaceCommonDir(e.targetDir) ||
            !low.starts_with(e.targetDir + L"\\") ||
            low.find(L'\\', e.targetDir.size() + 1) == std::wstring::npos) {
            continue;  // Not in a folder below it.
        }
        if (e.targetDir.size() > best) {
            best = e.targetDir.size();
            c.clear();
        }
        if (e.targetDir.size() == best) {
            c.push_back(&e);
        }
    }
    if (c.empty()) {
        return nullptr;
    }
    std::vector<const LockFaceEntry*> same;
    for (auto* e : c) {
        if (e->target.ends_with(L"\\" + file)) {
            same.push_back(e);
        }
    }
    return LockFaceOne(same.empty() ? c : same);
}

// The app a program belongs to, for its face (icon and name) on the lock: a
// helper program kept in a folder inside its app's own folder (such as
// Windhawk/UI/VSCodium.exe, which shows Windhawk's window) is shown as the
// app whose folder it's in, when that folder has a program named like it.
std::wstring LockFaceExe(std::wstring const& exe) {
    std::wstring dir = exe.substr(0, exe.find_last_of(L'\\'));
    for (int up = 0; up < 2; up++) {
        const size_t sl = dir.find_last_of(L'\\');
        if (sl == std::wstring::npos || sl < 3) {
            break;
        }
        dir.resize(sl);
        const std::wstring folder = dir.substr(dir.find_last_of(L'\\') + 1);
        if (folder.empty()) {
            break;
        }
        const std::wstring cand = dir + L"\\" + folder + L".exe";
        const DWORD a = GetFileAttributesW(cand.c_str());
        if (a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY) &&
            _wcsicmp(cand.c_str(), exe.c_str()) != 0) {
            return cand;
        }
    }
    return exe;
}

void LockShow(HWND target, std::wstring const& key, std::wstring const& exe, DWORD pid,
              bool store) {
    if (g_lock.hwnd) {
        if (key == g_lock.key) {
            // Same app (its splash screen, then its main window...): keep asking.
            g_lock.target = target;
            if (g_lock.regrabs++ < 40) {
                LockTakeFocus();
            }
            return;
        }
        LockClose(false);
    }
    HMONITOR mon = MonitorFromWindow(target, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) {
        return;
    }
    g_lock.target = target;
    g_lock.key = key;
    g_lock.pid = pid;
    g_lock.store = store;
    g_lock.reveal = false;
    g_lock.hoverEye = false;
    // Name and icon as Start shows the app (or else as the program says).
    if (const LockFaceEntry* fe = LockFaceFind(target, pid, exe)) {
        g_lock.exe = fe->parse;
        g_lock.name = fe->name;
    } else {
        g_lock.exe = LockFaceExe(exe);
        g_lock.name = TrimName(FileDescriptionOf(g_lock.exe));
        if (g_lock.exe != exe) {
            if (const LockFaceEntry* pe = LockFaceFind(nullptr, 0, g_lock.exe)) {
                g_lock.exe = pe->parse;
                g_lock.name = pe->name;
            }
        }
    }
    if (g_lock.name.empty()) {
        const size_t sl = g_lock.exe.find_last_of(L'\\');
        g_lock.name = g_lock.exe.substr(sl + 1);
        if (g_lock.name.size() > 4 && _wcsicmp(g_lock.name.c_str() + g_lock.name.size() - 4,
                                               L".exe") == 0) {
            g_lock.name.resize(g_lock.name.size() - 4);
        }
    }
    g_lock.mon = mi.rcMonitor;
    UINT dpi = GetDpiForWindow(target);
    g_lock.s = (dpi ? dpi : PrimaryDpi()) / 96.0f;
    g_lock.typed.clear();
    g_lock.wrong = false;
    g_lock.hoverGo = g_lock.hoverCancel = false;
    LockCapture();
    const int W = mi.rcMonitor.right - mi.rcMonitor.left,
              H = mi.rcMonitor.bottom - mi.rcMonitor.top;
    g_lock.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kLockClass, L"App Lock",
                                  WS_POPUP, mi.rcMonitor.left, mi.rcMonitor.top, W, H, nullptr,
                                  nullptr, g_hInst, nullptr);
    if (!g_lock.hwnd) {
        g_lock.bg.reset();
        return;
    }
    g_lock.unlocking = true;  // Ignore the deactivation while taking the focus.
    g_lock.regrabs = 0;
    g_lock.focusWaits = 0;
    ShowWindow(g_lock.hwnd, SW_SHOW);
    LockTakeFocus();
    g_lock.unlocking = false;
    if (GetTickCount64() < g_lock.waitUntil) {
        SetTimer(g_lock.hwnd, kLockAnimTimer, 250, nullptr);
    }
    InvalidateRect(g_lock.hwnd, nullptr, FALSE);
}

void AppLockCheck(HWND fg) {
    {
        wchar_t c[64] = L"";
        if (fg) {
            GetClassNameW(fg, c, 64);
        }
        LockLog(L"check fg=%p cls=%s lockwnd=%p", fg, c, g_lock.hwnd);
    }
    if (!g_s.appLock || g_s.appLockPassword.empty() || !fg || fg == g_lock.hwnd) {
        return;
    }
    std::wstring exe;
    DWORD apid = 0;
    bool frame = false;
    std::wstring key = LockKeyOf(fg, &exe, &apid, &frame);
    if (key.empty()) {
        if ((frame || !IsWindowVisible(fg)) && g_lock.retries < 12) {
            // A Store app coming back from minimized (its content joins the
            // frame a moment later), or an app that takes the focus before its
            // window shows (Terminal, Task Manager): look again.
            g_lock.retries++;
            g_lock.pending = fg;
            SetTimer(nullptr, 0, 150, [](HWND, UINT, UINT_PTR id, DWORD) {
                KillTimer(nullptr, id);
                // The same window again, unless another app came to front since
                // (a lock screen in front counts as still waiting on it).
                HWND f = GetForegroundWindow();
                HWND p = g_lock.pending;
                g_lock.pending = nullptr;
                const bool same = p && IsWindow(p) && (f == p || (g_lock.hwnd && f == g_lock.hwnd));
                AppLockCheck(same ? p : f);
            });
        }
        return;
    }
    LockLog(L"  key=%s open=%d", key.c_str(), (int)g_lock.open.contains(key));
    g_lock.retries = 0;
    auto it = g_lock.open.find(key);
    if (it != g_lock.open.end()) {
        it->second.front = it->second.seen = GetTickCount64();
        return;
    }
    LockShow(fg, key, exe, apid, frame);
}

void CALLBACK AppLockForegroundProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject, LONG,
                                    DWORD, DWORD) {
    if (idObject == OBJID_WINDOW) {
        g_lock.retries = 0;
        AppLockCheck(hwnd);
    }
}

// A locked app's window that shows up behind other windows (started with
// Windows, or by another app, without taking the focus) would be readable
// there: it's minimized; opening it then asks for the password.
void CALLBACK AppLockShownTick(HWND, UINT, UINT_PTR, DWORD) {
    const ULONGLONG now = GetTickCount64();
    const HWND fg = GetForegroundWindow();
    std::vector<std::pair<HWND, ULONGLONG>> keep;
    for (auto const& [w, at] : g_lock.shown) {
        if (now - at < 700) {
            keep.push_back({w, at});  // Give it time to take the focus itself.
            continue;
        }
        if (w == fg && !g_lock.hwnd && IsWindowVisible(w) && !IsIconic(w)) {
            g_lock.retries = 0;
            AppLockCheck(w);  // In front without having been asked (see above).
            continue;
        }
        if (!IsWindow(w) || !IsWindowVisible(w) || IsIconic(w) || w == fg ||
            GetWindow(w, GW_OWNER)) {
            continue;
        }
        const LONG_PTR st = GetWindowLongPtrW(w, GWL_STYLE),
                       ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
        {
            wchar_t c[64] = L"";
            GetClassNameW(w, c, 64);
            LockLog(L"shown %p cls=%s st=%llx ex=%llx", w, c, (unsigned long long)st,
                    (unsigned long long)ex);
        }
        if (!(st & WS_MINIMIZEBOX) || !AppFrame(w, st) ||
            (ex & WS_EX_TOOLWINDOW)) {
            continue;
        }
        const std::wstring key = LockKeyOf(w);
        if (key.empty() || g_lock.open.contains(key) || (g_lock.hwnd && key == g_lock.key) ||
            key == LockKeyOf(fg)) {
            continue;
        }
        LockLog(L"behind: minimized %s", key.c_str());
        ShowWindow(w, SW_MINIMIZE);
    }
    g_lock.shown.swap(keep);
    if (g_lock.shown.empty() && g_lock.shownTimer) {
        KillTimer(nullptr, g_lock.shownTimer);
        g_lock.shownTimer = 0;
    }
}

void CALLBACK AppLockShowProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject, LONG idChild,
                              DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd ||
        GetAncestor(hwnd, GA_ROOT) != hwnd || hwnd == g_lock.hwnd) {
        return;
    }
    // A window that was in front before it showed (a slow start) is checked
    // now that it can be seen.
    if (!g_lock.hwnd && hwnd == GetForegroundWindow()) {
        g_lock.retries = 0;
        AppLockCheck(hwnd);
    }
    if (g_lock.shown.size() < 200) {
        g_lock.shown.push_back({hwnd, GetTickCount64()});
    }
    if (!g_lock.shownTimer) {
        g_lock.shownTimer = SetTimer(nullptr, 0, 250, AppLockShownTick);
    }
}

BOOL CALLBACK LockAliveEnum(HWND hwnd, LPARAM lp) {
    // Minimized windows are still visible windows: minimized apps stay open.
    if (IsWindowVisible(hwnd)) {
        auto* alive = (std::set<std::wstring>*)lp;
        std::wstring k = LockKeyOf(hwnd);
        if (!k.empty()) {
            alive->insert(k);
        }
    }
    return TRUE;
}

bool ProcessRunning(DWORD pid) {
    HANDLE h = pid ? OpenProcess(SYNCHRONIZE, FALSE, pid) : nullptr;
    if (!h) {
        return false;
    }
    const bool run = WaitForSingleObject(h, 0) == WAIT_TIMEOUT;
    CloseHandle(h);
    return run;
}

// Every few seconds: apps that were closed (no window for a while, or for a
// Store app its process ended) ask for the password again; with a time set,
// also apps left in the background longer than it.
void CALLBACK AppLockTick(HWND, UINT, UINT_PTR, DWORD) {
    const bool gone = g_lock.hwnd && !IsWindow(g_lock.target);
    if (g_lock.open.empty() && !gone) {
        return;
    }
    std::set<std::wstring> alive;
    EnumWindows(LockAliveEnum, (LPARAM)&alive);
    if (gone && !alive.contains(g_lock.key)) {
        LockClose(false);  // The app closed behind the lock: nothing left to ask for.
    }
    const size_t before = g_lock.open.size();
    const std::wstring front = LockKeyOf(GetForegroundWindow());
    const ULONGLONG now = GetTickCount64();
    for (auto it = g_lock.open.begin(); it != g_lock.open.end();) {
        auto& o = it->second;
        if (it->first == front) {
            o.front = now;
        }
        if (alive.contains(it->first) || (o.pid && ProcessRunning(o.pid))) {
            o.seen = now;
        }
        // A few seconds' grace: some apps swap their window while starting.
        const bool closed = now - o.seen > 10000;
        const bool stale =
            g_s.appLockMinutes > 0 && now - o.front > (ULONGLONG)g_s.appLockMinutes * 60000;
        if (closed || stale) {
            it = g_lock.open.erase(it);
        } else {
            ++it;
        }
    }
    if (g_lock.open.size() != before) {
        LockSaveOpen();
    }
}

// Hot corners: the pointer resting in the bottom-left corner opens Launchpad,
// in the bottom-right corner Mission Control.
void CALLBACK HotCornerProc(HWND, UINT, UINT_PTR, DWORD) {
    static int corner = 0;
    static ULONGLONG since = 0;
    static bool fired = false;
    QUERY_USER_NOTIFICATION_STATE qs = QUNS_ACCEPTS_NOTIFICATIONS;
    SHQueryUserNotificationState(&qs);
    if (!g_s.hotCorners || qs == QUNS_RUNNING_D3D_FULL_SCREEN || qs == QUNS_PRESENTATION_MODE) {
        corner = 0;
        return;
    }
    MONITORINFO mi{sizeof(mi)};
    POINT p;
    if (!GetCursorPos(&p) || !GetMonitorInfoW(PrimaryMonitor(), &mi)) {
        return;
    }
    const RECT& m = mi.rcMonitor;
    // A corner zone of about 10 x 10 points, so a quick flick of the pointer finds it.
    const int z = (int)std::lround(10 * PrimaryDpi() / 96.0);
    int c = 0;
    if (p.y >= m.bottom - z && p.x <= m.left + z - 1) {
        c = 1;
    } else if (p.y >= m.bottom - z && p.x >= m.right - z) {
        c = 2;
    }
    const ULONGLONG now = GetTickCount64();
    if (!c) {
        corner = 0;
        fired = false;
        return;
    }
    if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {
        return;
    }
    if (c != corner) {
        corner = c;
        since = now;
        fired = false;
        return;
    }
    if (!fired && now - since >= 100) {
        fired = true;
        OpenOverlay(c == 1 ? kOvLaunchpad : kOvMission);
    }
}

// Menus like the ones that drop from the macOS menu bar: Wi-Fi, Bluetooth,
// battery, Control Center and the calendar. Drawn by the mod instead of
// opening Windows' own panels. Runs on the clock thread.
const wchar_t kPopClass[] = L"WindhawkMacTahoePopover";
enum PopKind {
    kPopNone = 0,
    kPopWifi,
    kPopBt,
    kPopBattery,
    kPopCc,
    kPopCal,
    kPopNotif,
    kPopMenu,
    kPopConfirm,
    // The Control Center's own panels, from here on.
    kPopFocus,
    kPopDrop,
    kPopSound,
    kPopScreens,
    kPopCalc,
    kPopTimer,
    kPopShot,
    kPopSys,
    kPopEdit
};

// A row of a menu bar menu, drawn in the same glass as the widgets.
struct PopMenuRow {
    std::wstring text;
    int cmd = 0;
    bool enabled = true;
    bool sep = false;
};
enum PopCmd {
    kPcNone = 0,
    kPcWifiToggle,
    kPcBtToggle,
    kPcNet,
    kPcJoin,
    kPcCancel,
    kPcWifiSettings,
    kPcBtSettings,
    kPcBatterySettings,
    kPcDateSettings,
    kPcCalPrev,
    kPcCalNext,
    kPcCalToday,
    kPcMediaPrev,
    kPcMediaToggle,
    kPcMediaNext,
    kPcOpenCal,
    kPcOpenBattery,
    kPcOpenTaskMgr,
    kPaBack,
    kPaFocus,  // arg: minutes, 0 until turned off, -1 off.
    kPaNearby,
    kPaOutput,
    kPaScreens,
    kPaCast,
    kPaCalc,  // arg: the key.
    kPaTimerSet,
    kPaTimerGo,
    kPaTimerReset,
    kPaShot,
    kPaEdit,
};

struct PopNet {
    std::string raw;  // SSID bytes.
    std::wstring ssid, profileName;
    int signal = 0;
    bool secure = false, connected = false, profile = false;
    DOT11_AUTH_ALGORITHM auth = DOT11_AUTH_ALGO_80211_OPEN;
    DOT11_CIPHER_ALGORITHM cipher = DOT11_CIPHER_ALGO_NONE;
};

struct PopDev {
    std::wstring name;
    bool connected = false;
    ULONG cod = 0;
};

struct PopItem {
    Gdiplus::RectF r;
    int cmd = kPcNone, arg = 0;
    float radius = 8;
};

struct PopState {
    HWND hwnd = nullptr;
    int kind = kPopNone;
    float s = 1;
    POINT anchor{};
    // Menu bar menus: rows, the app they go to, and where they open.
    std::vector<PopMenuRow> menuRows;
    HWND menuTarget = nullptr;
    int menuX = 0, menuY = 0;
    // Power confirmation, in the same glass as the widgets.
    std::wstring confirmText;
    bool confirmOk = false, confirmDone = false;
    bool underBar = true;
    std::vector<PopItem> items;
    std::vector<WHot> ccHot;
    int hover = -1, pressed = -1, drag = -1;
    // Wi-Fi.
    HANDLE wlan = nullptr;
    GUID itf{};
    bool hasItf = false;
    std::vector<PopNet> nets;
    int ask = -1;  // Network asking for its password.
    std::wstring pass, status, joining, madeProfile;
    ULONGLONG joinTick = 0;
    bool caret = true;
    // Bluetooth.
    std::vector<PopDev> devs;
    // Calendar.
    int calYear = 0, calMonth = 0;
    // Notification Center: its widget cards, and how far it slid in.
    std::vector<Gdiplus::RectF> cards;
    float slide = 1;
    // Closed by a click elsewhere: the same click must not open it again.
    int closedKind = kPopNone;
    ULONGLONG closedTick = 0;
};
PopState g_pop;

void PopForgetPassword() {
    if (!g_pop.pass.empty()) {
        SecureZeroMemory(g_pop.pass.data(), g_pop.pass.size() * sizeof(wchar_t));
        g_pop.pass.clear();
    }
}

void SetCcOpen(bool open) {
    if (g_ccOpen != open) {
        g_ccOpen = open;
        if (g_widgets && IsWindow(g_widgets->right)) {
            UpdateWidgets(g_widgets, true);
        }
    }
}

void ClosePopover() {
    SetCcOpen(false);
    if (g_pop.hwnd) {
        HWND h = g_pop.hwnd;
        g_pop.hwnd = nullptr;
        DestroyWindow(h);
        SetGlassOver(kOverPop, {}, 0);
    }
    PopForgetPassword();
    g_pop.ask = -1;
    g_pop.kind = kPopNone;
    if (g_pop.wlan) {
        WlanCloseHandle(g_pop.wlan, nullptr);
        g_pop.wlan = nullptr;
    }
}

std::wstring PopSsid(DOT11_SSID const& ssid) {
    ULONG n = std::min<ULONG>(ssid.uSSIDLength, 32);
    WCHAR name[40] = L"";
    int len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (LPCCH)ssid.ucSSID, (int)n,
                                  name, 39);
    if (len <= 0) {
        len = MultiByteToWideChar(CP_ACP, 0, (LPCCH)ssid.ucSSID, (int)n, name, 39);
    }
    return len > 0 ? std::wstring(name, len) : std::wstring();
}

void PopLoadNets(bool scan) {
    if (!g_pop.wlan) {
        DWORD ver = 0;
        if (WlanOpenHandle(2, nullptr, &ver, &g_pop.wlan) != ERROR_SUCCESS) {
            g_pop.wlan = nullptr;
            return;
        }
    }
    PWLAN_INTERFACE_INFO_LIST list = nullptr;
    if (WlanEnumInterfaces(g_pop.wlan, nullptr, &list) != ERROR_SUCCESS || !list) {
        return;
    }
    std::vector<PopNet> nets;
    g_pop.hasItf = list->dwNumberOfItems > 0;
    if (g_pop.hasItf) {
        g_pop.itf = list->InterfaceInfo[0].InterfaceGuid;
        if (scan) {
            WlanScan(g_pop.wlan, &g_pop.itf, nullptr, nullptr, nullptr);
        }
        PWLAN_AVAILABLE_NETWORK_LIST nl = nullptr;
        if (WlanGetAvailableNetworkList(g_pop.wlan, &g_pop.itf, 0, nullptr, &nl) ==
                ERROR_SUCCESS &&
            nl) {
            for (DWORD i = 0; i < nl->dwNumberOfItems; i++) {
                auto const& n = nl->Network[i];
                if (!n.dot11Ssid.uSSIDLength || n.dot11BssType != dot11_BSS_type_infrastructure) {
                    continue;  // Hidden or ad hoc.
                }
                std::wstring ssid = PopSsid(n.dot11Ssid);
                if (ssid.empty()) {
                    continue;
                }
                auto it = std::find_if(nets.begin(), nets.end(),
                                       [&](PopNet const& x) { return x.ssid == ssid; });
                if (it == nets.end()) {
                    PopNet x;
                    x.raw.assign((const char*)n.dot11Ssid.ucSSID,
                                 std::min<ULONG>(n.dot11Ssid.uSSIDLength, 32));
                    x.ssid = ssid;
                    x.secure = n.bSecurityEnabled;
                    x.auth = n.dot11DefaultAuthAlgorithm;
                    x.cipher = n.dot11DefaultCipherAlgorithm;
                    nets.push_back(std::move(x));
                    it = nets.end() - 1;
                }
                it->signal = std::max<int>(it->signal, (int)n.wlanSignalQuality);
                if (n.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED) {
                    it->connected = true;
                }
                if (n.strProfileName[0]) {
                    it->profile = true;
                    if (it->profileName.empty() ||
                        (n.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED)) {
                        it->profileName = n.strProfileName;
                    }
                }
            }
            WlanFreeMemory(nl);
        }
    }
    WlanFreeMemory(list);
    std::stable_sort(nets.begin(), nets.end(), [](PopNet const& a, PopNet const& b) {
        if (a.connected != b.connected) {
            return a.connected;
        }
        return a.signal > b.signal;
    });
    // Keep the network asking for a password where it is.
    std::wstring asked = g_pop.ask >= 0 && g_pop.ask < (int)g_pop.nets.size()
                             ? g_pop.nets[g_pop.ask].ssid
                             : L"";
    g_pop.nets = std::move(nets);
    g_pop.ask = -1;
    if (!asked.empty()) {
        for (int i = 0; i < (int)g_pop.nets.size(); i++) {
            if (g_pop.nets[i].ssid == asked) {
                g_pop.ask = i;
            }
        }
        if (g_pop.ask < 0) {
            PopForgetPassword();
        }
    }
    // A join in progress: done, or given up after a while.
    if (!g_pop.joining.empty()) {
        bool ok = std::any_of(g_pop.nets.begin(), g_pop.nets.end(), [](PopNet const& n) {
            return n.connected && n.ssid == g_pop.joining;
        });
        if (ok) {
            g_pop.joining.clear();
            g_pop.madeProfile.clear();
            g_pop.status.clear();
        } else if (GetTickCount64() - g_pop.joinTick > 15000) {
            if (!g_pop.madeProfile.empty() && g_pop.hasItf) {
                // The password was wrong: don't keep a profile that can't work.
                WlanDeleteProfile(g_pop.wlan, &g_pop.itf, g_pop.madeProfile.c_str(), nullptr);
            }
            g_pop.status = Tr(L"Couldn't join the network.", L"Tidak dapat bergabung ke jaringan.");
            g_pop.joining.clear();
            g_pop.madeProfile.clear();
        }
    }
}

std::wstring XmlEscape(std::wstring const& v) {
    std::wstring o;
    for (wchar_t c : v) {
        switch (c) {
            case L'&': o += L"&amp;"; break;
            case L'<': o += L"&lt;"; break;
            case L'>': o += L"&gt;"; break;
            case L'"': o += L"&quot;"; break;
            case L'\'': o += L"&apos;"; break;
            default: o += c;
        }
    }
    return o;
}

// Joins a network: with its saved profile, or with a new one made from the
// password typed in the menu.
void PopJoin(int i) {
    if (i < 0 || i >= (int)g_pop.nets.size() || !g_pop.wlan || !g_pop.hasItf) {
        return;
    }
    PopNet const n = g_pop.nets[i];
    std::wstring profile = n.profileName;
    if (!n.profile) {
        PCWSTR auth = nullptr, enc = L"AES";
        switch (n.auth) {
            case DOT11_AUTH_ALGO_80211_OPEN:
                if (n.secure) {
                    auth = nullptr;  // WEP: too old to offer.
                } else {
                    auth = L"open";
                    enc = L"none";
                }
                break;
            case DOT11_AUTH_ALGO_RSNA_PSK:
                auth = L"WPA2PSK";
                break;
            case DOT11_AUTH_ALGO_WPA_PSK:
                auth = L"WPAPSK";
                enc = n.cipher == DOT11_CIPHER_ALGO_TKIP ? L"TKIP" : L"AES";
                break;
            case DOT11_AUTH_ALGO_WPA3_SAE:
                auth = L"WPA3SAE";
                break;
            default:
                break;
        }
        if (!auth) {
            // Enterprise sign-in and the like: Windows' own sign-in.
            ClosePopover();
            OpenTarget(L"ms-availablenetworks:");
            return;
        }
        bool open = wcscmp(auth, L"open") == 0;
        if (!open && g_pop.ask != i) {
            g_pop.ask = i;  // Ask for the password first.
            PopForgetPassword();
            g_pop.status.clear();
            return;
        }
        if (!open && (g_pop.pass.size() < 8 || g_pop.pass.size() > 63)) {
            g_pop.status = Tr(L"The password needs 8 to 63 characters.",
                              L"Kata sandi harus 8 sampai 63 karakter.");
            return;
        }
        std::wstring hex;
        for (unsigned char c : n.raw) {
            WCHAR b[3];
            swprintf_s(b, L"%02X", c);
            hex += b;
        }
        std::wstring xml =
            L"<?xml version=\"1.0\"?><WLANProfile "
            L"xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\"><name>" +
            XmlEscape(n.ssid) + L"</name><SSIDConfig><SSID><hex>" + hex + L"</hex><name>" +
            XmlEscape(n.ssid) +
            L"</name></SSID></SSIDConfig><connectionType>ESS</connectionType>"
            L"<connectionMode>auto</connectionMode><MSM><security><authEncryption>"
            L"<authentication>" +
            auth + L"</authentication><encryption>" + enc +
            L"</encryption><useOneX>false</useOneX></authEncryption>";
        if (!open) {
            xml += L"<sharedKey><keyType>passPhrase</keyType><protected>false</protected>"
                   L"<keyMaterial>" +
                   XmlEscape(g_pop.pass) + L"</keyMaterial></sharedKey>";
        }
        xml += L"</security></MSM></WLANProfile>";
        DWORD reason = 0;
        DWORD r = WlanSetProfile(g_pop.wlan, &g_pop.itf, 0, xml.c_str(), nullptr, TRUE,
                                 nullptr, &reason);
        SecureZeroMemory(xml.data(), xml.size() * sizeof(wchar_t));
        PopForgetPassword();
        if (r != ERROR_SUCCESS) {
            g_pop.status = Tr(L"Couldn't join the network.", L"Tidak dapat bergabung ke jaringan.");
            return;
        }
        profile = n.ssid;
        g_pop.madeProfile = n.ssid;
    }
    WLAN_CONNECTION_PARAMETERS cp{};
    cp.wlanConnectionMode = wlan_connection_mode_profile;
    cp.strProfile = profile.c_str();
    cp.dot11BssType = dot11_BSS_type_infrastructure;
    if (WlanConnect(g_pop.wlan, &g_pop.itf, &cp, nullptr) == ERROR_SUCCESS) {
        g_pop.joining = n.ssid;
        g_pop.joinTick = GetTickCount64();
        g_pop.status = Tr(L"Joining...", L"Menghubungkan...");
    } else {
        g_pop.status = Tr(L"Couldn't join the network.", L"Tidak dapat bergabung ke jaringan.");
    }
    g_pop.ask = -1;
}

void PopLoadDevices() {
    g_pop.devs.clear();
    BLUETOOTH_DEVICE_SEARCH_PARAMS sp{sizeof(sp)};
    sp.fReturnAuthenticated = TRUE;
    sp.fReturnRemembered = TRUE;
    sp.fReturnConnected = TRUE;
    sp.fIssueInquiry = FALSE;
    BLUETOOTH_DEVICE_INFO di{sizeof(di)};
    HBLUETOOTH_DEVICE_FIND f = BluetoothFindFirstDevice(&sp, &di);
    if (!f) {
        return;
    }
    do {
        if (di.szName[0] && g_pop.devs.size() < 8) {
            PopDev d;
            d.name = di.szName;
            d.connected = di.fConnected;
            d.cod = di.ulClassofDevice;
            g_pop.devs.push_back(std::move(d));
        }
        di = BLUETOOTH_DEVICE_INFO{sizeof(di)};
    } while (BluetoothFindNextDevice(f, &di));
    BluetoothFindDeviceClose(f);
    std::stable_sort(g_pop.devs.begin(), g_pop.devs.end(),
                     [](PopDev const& a, PopDev const& b) { return a.connected > b.connected; });
}

wchar_t PopDeviceGlyph(ULONG cod) {
    switch ((cod >> 8) & 0x1F) {
        case 1: return 0xE7F8;  // Computer.
        case 2: return 0xE8EA;  // Phone.
        case 4: return 0xE7F6;  // Audio.
        case 5: return (cod & 0x40) ? 0xE765 : (cod & 0x80) ? 0xE962 : 0xE7FC;
    }
    return 0xE702;
}

int PopDaysIn(int y, int m) {
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    return m == 2 && leap ? 29 : d[m - 1];
}

int PopWeekday(int y, int m, int day) {  // 0 Sunday.
    SYSTEMTIME st{};
    st.wYear = (WORD)y;
    st.wMonth = (WORD)m;
    st.wDay = (WORD)day;
    FILETIME ft;
    if (SystemTimeToFileTime(&st, &ft) && FileTimeToSystemTime(&ft, &st)) {
        return st.wDayOfWeek;
    }
    return 0;
}

// Now Playing for the Notification Center: read and controlled on a short
// worker thread (the media session API mustn't block the clock thread).
const UINT kWmPopMedia = WM_APP + 61;
struct NcMedia {
    bool has = false, playing = false;
    std::wstring title, artist, app, album;
    // Album art (cover from the player), kept while the song stays the same.
    std::shared_ptr<Gdiplus::Bitmap> art;
    // Song position in seconds, as of posTick (it runs on while playing).
    double pos = 0, len = 0;
    ULONGLONG posTick = 0;
};

// The cover from the media session, scaled to a small square bitmap.
std::shared_ptr<Gdiplus::Bitmap> NcLoadArt(
    winrt::Windows::Storage::Streams::IRandomAccessStreamReference const& ref) {
    if (!ref) {
        return nullptr;
    }
    using namespace winrt::Windows::Storage::Streams;
    auto stream = ref.OpenReadAsync().get();
    uint64_t size = stream.Size();
    if (!size || size > 8u * 1024 * 1024) {
        return nullptr;
    }
    DataReader rd(stream);
    rd.LoadAsync((uint32_t)size).get();
    std::vector<uint8_t> buf((size_t)size);
    rd.ReadBytes(buf);
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, buf.size());
    if (!mem) {
        return nullptr;
    }
    memcpy(GlobalLock(mem), buf.data(), buf.size());
    GlobalUnlock(mem);
    IStream* st = nullptr;
    if (FAILED(CreateStreamOnHGlobal(mem, TRUE, &st)) || !st) {
        GlobalFree(mem);
        return nullptr;
    }
    std::shared_ptr<Gdiplus::Bitmap> out;
    {
        Gdiplus::Bitmap src(st);
        if (src.GetLastStatus() == Gdiplus::Ok && src.GetWidth() && src.GetHeight()) {
            // Center square crop, 160 px.
            const int n = 160;
            out = std::make_shared<Gdiplus::Bitmap>(n, n, PixelFormat32bppPARGB);
            Gdiplus::Graphics g(out.get());
            g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
            g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
            UINT w = src.GetWidth(), h = src.GetHeight(), m = std::min(w, h);
            g.DrawImage(&src, Gdiplus::Rect(0, 0, n, n), (INT)(w - m) / 2, (INT)(h - m) / 2,
                        (INT)m, (INT)m, Gdiplus::UnitPixel);
        }
    }
    st->Release();
    return out;
}
std::mutex g_ncLock;
[[clang::no_destroy]] NcMedia g_ncMedia;

CcMedia CurrentCcMedia() {
    std::lock_guard<std::mutex> lock(g_ncLock);
    return {g_ncMedia.has, g_ncMedia.playing, g_ncMedia.title, g_ncMedia.artist, g_ncMedia.art};
}
std::atomic<bool> g_ncBusy{false};
std::atomic<int> g_ncNext{0};  // Pressed while busy: done right after.

std::wstring NcAppName(std::wstring id) {
    auto bang = id.rfind(L'!');
    if (bang != std::wstring::npos) {
        id = id.substr(bang + 1);
    }
    if (id.size() > 4 && _wcsicmp(id.c_str() + id.size() - 4, L".exe") == 0) {
        id.resize(id.size() - 4);
    }
    return id;
}

bool NcIsSpotify(NcMedia const& m) {
    std::wstring a = m.app;
    for (auto& c : a) {
        c = towlower(c);
    }
    return a.find(L"spotify") != std::wstring::npos;
}

// The Spotify mark: a green disc with three curved bars.
void DrawSpotifyLogo(WPaint& w, float cx, float cy, float d, Gdiplus::Color disc,
                     Gdiplus::Color bars) {
    using namespace Gdiplus;
    const float s = w.s;
    WCircle(w, cx, cy, d, disc);
    for (int i = 0; i < 3; i++) {
        float bw = d * (0.60f - i * 0.10f), y = cy - d * 0.15f + i * d * 0.165f,
              h = d * 0.11f, th = d * (0.085f - i * 0.012f);
        Pen p(bars, th * s);
        p.SetStartCap(LineCapRound);
        p.SetEndCap(LineCapRound);
        float x0 = cx - bw / 2 + i * d * 0.01f, x1 = cx + bw / 2 + i * d * 0.02f;
        w.g->DrawBezier(&p, PointF(x0 * s, (y + h * 0.35f) * s),
                        PointF((x0 + bw * 0.3f) * s, (y - h * 0.75f) * s),
                        PointF((x1 - bw * 0.3f) * s, (y - h * 0.6f) * s),
                        PointF(x1 * s, (y + h * 0.75f) * s));
    }
}

const Gdiplus::Color kSpotifyGreen(255, 30, 215, 96);

// Opens Spotify, or its Store page when it isn't installed.
void OpenSpotify() {
    if ((INT_PTR)ShellExecuteW(nullptr, L"open", L"spotify:", nullptr, nullptr,
                               SW_SHOWNORMAL) <= 32) {
        ShellExecuteW(nullptr, L"open", L"ms-windows-store://pdp/?ProductId=9NCBCSZSJRSB",
                      nullptr, nullptr, SW_SHOWNORMAL);
    }
}

void NcMediaWork(HWND notify, int cmd) {  // cmd: 0 read, 1 previous, 2 play/pause, 3 next.
    if (g_ncBusy.exchange(true)) {
        if (cmd) {
            g_ncNext = cmd;
        }
        return;
    }
    if (!cmd) {
        cmd = g_ncNext.exchange(0);
    }
    bool posted = BgPost([notify, cmd] {
        HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        NcMedia m;
        try {
            using namespace winrt::Windows::Media::Control;
            auto mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            if (auto ses = mgr.GetCurrentSession()) {
                if (cmd == 1) {
                    ses.TrySkipPreviousAsync().get();
                } else if (cmd == 2) {
                    ses.TryTogglePlayPauseAsync().get();
                } else if (cmd == 3) {
                    ses.TrySkipNextAsync().get();
                }
                if (cmd) {
                    Sleep(300);  // Let the player catch up before reading.
                }
                auto props = ses.TryGetMediaPropertiesAsync().get();
                m.has = true;
                m.title = props.Title();
                m.artist = props.Artist();
                m.album = props.AlbumTitle();
                m.app = NcAppName(std::wstring(ses.SourceAppUserModelId()));
                m.playing = ses.GetPlaybackInfo().PlaybackStatus() ==
                            GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                // Cover: only read again when the song changes.
                {
                    std::lock_guard<std::mutex> lock(g_ncLock);
                    if (g_ncMedia.title == m.title && g_ncMedia.artist == m.artist) {
                        m.art = g_ncMedia.art;
                    }
                }
                if (!m.art) {
                    try {
                        m.art = NcLoadArt(props.Thumbnail());
                    } catch (...) {
                    }
                }
                try {
                    auto tl = ses.GetTimelineProperties();
                    using namespace std::chrono;
                    double pos = duration<double>(tl.Position()).count();
                    double end = duration<double>(tl.EndTime() - tl.StartTime()).count();
                    if (m.playing) {
                        // The position is as of LastUpdatedTime: catch up.
                        double since = duration<double>(winrt::clock::now() -
                                                        tl.LastUpdatedTime()).count();
                        if (since > 0 && since < 3600) {
                            pos += since;
                        }
                    }
                    m.pos = std::clamp(pos, 0.0, std::max(end, 0.0));
                    m.len = std::max(end, 0.0);
                    m.posTick = GetTickCount64();
                } catch (...) {
                }
            }
        } catch (...) {
        }
        {
            std::lock_guard<std::mutex> lock(g_ncLock);
            g_ncMedia = std::move(m);
        }
        if (SUCCEEDED(co)) {
            CoUninitialize();
        }
        if (IsWindow(notify)) {
            PostMessageW(notify, kWmPopMedia, 0, 0);
        }
        g_ncBusy = false;
        if (g_ncNext) {
            NcMediaWork(notify, 0);
        }
    });
    if (!posted) {
        g_ncBusy = false;
    }
}

// A media button. Play with nothing to play opens Spotify.
void MediaButton(HWND notify, int act) {
    bool has;
    {
        std::lock_guard<std::mutex> lock(g_ncLock);
        has = g_ncMedia.has;
    }
    if (!has && act == kActMediaToggle) {
        OpenSpotify();
    } else {
        NcMediaWork(notify, act - kActMediaPrev + 1);
    }
}

void PopRender();
void PopSwitch(int kind);
void OpenPopover(int kind, bool activate = true);

////////////////////////////////////////////////////////////////////////////////
// The Control Center's own panels, so its buttons don't send you to Windows'
// apps and Settings. Everything here runs on the clock thread unless noted.

// A basic calculator that knows × and ÷ go before + and −.
struct Calc {
    std::wstring entry = L"0";
    std::vector<double> vals;
    std::vector<wchar_t> ops;
    wchar_t pending = 0;  // The operator pressed last, still replaceable.
    bool fresh = true;    // The next digit starts a new number.

    static std::wstring Show(double v) {
        if (!std::isfinite(v)) {
            return L"Error";
        }
        WCHAR b[40];
        swprintf_s(b, L"%.10g", v == 0 ? 0.0 : v);
        return b;
    }
    static int Rank(wchar_t op) { return op == L'+' || op == L'-' ? 1 : 2; }
    void Reduce() {
        const double b = vals.back();
        vals.pop_back();
        double& a = vals.back();
        const wchar_t op = ops.back();
        ops.pop_back();
        a = op == L'+' ? a + b : op == L'-' ? a - b : op == L'*' ? a * b : a / b;
    }
    void NextNumber() {  // The pending operator stays: work out what it lets.
        if (!pending) {
            return;
        }
        while (!ops.empty() && Rank(ops.back()) >= Rank(pending)) {
            Reduce();
        }
        ops.push_back(pending);
        pending = 0;
    }
    void Press(wchar_t c) {
        if (c == L'C' || entry == L"Error") {
            *this = Calc{};
            if (c == L'C') {
                return;
            }
        }
        const double v = _wtof(entry.c_str());
        if ((c >= L'0' && c <= L'9') || c == L'.') {
            NextNumber();
            if (fresh) {
                entry = L"0";
                fresh = false;
            }
            if (c == L'.' ? entry.find_first_of(L".e") != std::wstring::npos : entry.size() >= 14) {
                return;
            }
            entry = entry == L"0" && c != L'.' ? std::wstring(1, c) : entry + c;
        } else if (c == L'<') {
            if (!fresh) {
                entry.pop_back();
                if (entry.empty() || entry == L"-") {
                    entry = L"0";
                }
            }
        } else if (c == L'n' || c == L'%') {
            NextNumber();
            entry = Show(c == L'n' ? -v : v / 100);
            fresh = c == L'%';
        } else if (c == L'=') {
            if (!pending) {
                vals.push_back(v);
            }
            while (!ops.empty()) {
                Reduce();
            }
            const std::wstring r = Show(vals.back());
            *this = Calc{};
            entry = r;
        } else {
            if (!pending) {
                vals.push_back(v);
            }
            pending = c;
            fresh = true;
        }
    }
};

struct PanelOutput {
    std::wstring id, name;
    bool current = false;
};
struct PanelProc {
    std::wstring name;
    SIZE_T bytes = 0;
};
struct PanelState {
    bool fromCc = false;  // Shows a way back.
    Calc calc;
    // Timer.
    int timerSet = 5 * 60;      // Seconds.
    ULONGLONG timerEnd = 0;     // Running until this tick.
    ULONGLONG timerLeft = 0;    // Paused with this many ms to go.
    int rings = 0;              // Beeps still to come.
    ULONGLONG lastRing = 0;
    ULONGLONG focusTick = 0;
    std::wstring shotNote;
};
[[clang::no_destroy]] PanelState g_panel;
// Read on the background worker.
std::mutex g_panelLock;
[[clang::no_destroy]] std::vector<PanelOutput> g_panelOutputs;
[[clang::no_destroy]] std::vector<PanelProc> g_panelProcs;
std::atomic<bool> g_focusOn{false};
std::atomic<bool> g_panelBusy{false};

bool TimerRunning() { return g_panel.timerEnd != 0; }

// Left on the timer, in seconds.
int TimerSeconds() {
    if (g_panel.timerEnd) {
        const ULONGLONG now = GetTickCount64();
        return g_panel.timerEnd > now ? (int)((g_panel.timerEnd - now + 999) / 1000) : 0;
    }
    return g_panel.timerLeft ? (int)((g_panel.timerLeft + 999) / 1000) : g_panel.timerSet;
}

// Windows' Do Not Disturb. No public API: the interface its own quick settings
// use. -1 reads, 0 and 1 set. Any thread with COM.
bool QuietHours(int set, bool* on) {
    struct IQuietHours : IUnknown {
        virtual HRESULT STDMETHODCALLTYPE GetProfile(LPWSTR* id) = 0;
        virtual HRESULT STDMETHODCALLTYPE SetProfile(LPCWSTR id) = 0;
    };
    static const CLSID cls = {0xf53321fa, 0x34f8, 0x4b7f, {0xb9, 0xa3, 0x36, 0x18, 0x77, 0xcb, 0x94, 0xcf}};
    static const IID iid = {0x6bff4732, 0x81ec, 0x4ffb, {0xae, 0x67, 0xb6, 0xc1, 0xbc, 0x29, 0x63, 0x1f}};
    IQuietHours* q = nullptr;
    if (FAILED(CoCreateInstance(cls, nullptr, CLSCTX_LOCAL_SERVER | CLSCTX_INPROC_SERVER, iid,
                                (void**)&q)) || !q) {
        return false;
    }
    bool ok = true;
    if (set >= 0) {
        ok = SUCCEEDED(q->SetProfile(set ? L"Microsoft.QuietHoursProfile.PriorityOnly"
                                         : L"Microsoft.QuietHoursProfile.Unrestricted"));
    }
    LPWSTR id = nullptr;
    if (SUCCEEDED(q->GetProfile(&id)) && id) {
        *on = wcscmp(id, L"Microsoft.QuietHoursProfile.Unrestricted") != 0;
        CoTaskMemFree(id);
    } else {
        ok = false;
    }
    q->Release();
    return ok;
}

// Runs f on the background worker with COM, then draws the open panel again.
void PanelWork(std::function<void()> f) {
    BgPost([f] {
        const HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        f();
        if (SUCCEEDED(co)) {
            CoUninitialize();
        }
        if (HWND h = g_pop.hwnd) {
            PostMessageW(h, kWmPopMedia, 0, 0);
        }
    });
}

void FocusWork(int set) {
    PanelWork([set] {
        bool on = false;
        if (QuietHours(set, &on)) {
            g_focusOn = on;
        }
    });
}

// Seconds since 1970, to keep the end of Focus over a restart of Explorer.
int UnixNow() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    return (int)((FtToU64(ft) - 116444736000000000ULL) / 10000000ULL);
}
std::wstring FocusEndName() { return UserValueName(L"focusEnd"); }

void FocusSet(bool on, int minutes) {  // minutes 0: until turned off.
    g_focusOn = on;
    if (on && minutes) {
        Wh_SetIntValue(FocusEndName().c_str(), UnixNow() + minutes * 60);
    } else {
        Wh_DeleteValue(FocusEndName().c_str());
    }
    FlushStorage();
    FocusWork(on);
}

// Outputs --------------------------------------------------------------------

void ReadOutputs() {  // Worker.
    winrt::com_ptr<IMMDeviceEnumerator> en;
    winrt::com_ptr<IMMDeviceCollection> all;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), en.put_void())) ||
        FAILED(en->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, all.put()))) {
        return;
    }
    auto idOf = [](IMMDevice* d) {
        LPWSTR id = nullptr;
        std::wstring r;
        if (d && SUCCEEDED(d->GetId(&id)) && id) {
            r = id;
            CoTaskMemFree(id);
        }
        return r;
    };
    winrt::com_ptr<IMMDevice> def;
    en->GetDefaultAudioEndpoint(eRender, eMultimedia, def.put());
    const std::wstring defId = idOf(def.get());
    std::vector<PanelOutput> out;
    UINT n = 0;
    all->GetCount(&n);
    for (UINT i = 0; i < n && i < 8; i++) {
        winrt::com_ptr<IMMDevice> d;
        winrt::com_ptr<IPropertyStore> ps;
        if (FAILED(all->Item(i, d.put())) || FAILED(d->OpenPropertyStore(STGM_READ, ps.put()))) {
            continue;
        }
        static const PROPERTYKEY name = {
            {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
        PanelOutput o;
        o.id = idOf(d.get());
        o.current = o.id == defId;
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(ps->GetValue(name, &v)) && v.vt == VT_LPWSTR && v.pwszVal) {
            o.name = v.pwszVal;
        }
        PropVariantClear(&v);
        out.push_back(std::move(o));
    }
    std::lock_guard<std::mutex> lock(g_panelLock);
    g_panelOutputs = std::move(out);
}

// Makes a device the default output. No public API: the interface the Windows
// sound panel uses. Worker.
void SetOutput(std::wstring const& id) {
    struct IPolicyConfig : IUnknown {
        // Ten calls before the one needed, never used.
        virtual HRESULT STDMETHODCALLTYPE U0() = 0;
        virtual HRESULT STDMETHODCALLTYPE U1() = 0;
        virtual HRESULT STDMETHODCALLTYPE U2() = 0;
        virtual HRESULT STDMETHODCALLTYPE U3() = 0;
        virtual HRESULT STDMETHODCALLTYPE U4() = 0;
        virtual HRESULT STDMETHODCALLTYPE U5() = 0;
        virtual HRESULT STDMETHODCALLTYPE U6() = 0;
        virtual HRESULT STDMETHODCALLTYPE U7() = 0;
        virtual HRESULT STDMETHODCALLTYPE U8() = 0;
        virtual HRESULT STDMETHODCALLTYPE U9() = 0;
        virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(LPCWSTR id, ERole role) = 0;
    };
    static const CLSID cls = {0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
    static const IID iid = {0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
    IPolicyConfig* pc = nullptr;
    if (SUCCEEDED(CoCreateInstance(cls, nullptr, CLSCTX_ALL, iid, (void**)&pc)) && pc) {
        for (ERole r : {eConsole, eMultimedia, eCommunications}) {
            pc->SetDefaultEndpoint(id.c_str(), r);
        }
        pc->Release();
    }
}

// Apps by memory. Worker.
void ReadProcs() {
    std::vector<DWORD> ids(2048);
    DWORD got = 0;
    if (!K32EnumProcesses(ids.data(), (DWORD)(ids.size() * sizeof(DWORD)), &got)) {
        return;
    }
    std::unordered_map<std::wstring, SIZE_T> sum;
    for (DWORD i = 0; i < got / sizeof(DWORD); i++) {
        HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, ids[i]);
        if (!p) {
            continue;
        }
        WCHAR path[MAX_PATH * 2];
        DWORD n = ARRAYSIZE(path);
        PROCESS_MEMORY_COUNTERS_EX mc{};
        if (QueryFullProcessImageNameW(p, 0, path, &n) &&
            K32GetProcessMemoryInfo(p, (PROCESS_MEMORY_COUNTERS*)&mc, sizeof(mc))) {
            sum[path] += mc.PrivateUsage;
        }
        CloseHandle(p);
    }
    std::vector<std::pair<std::wstring, SIZE_T>> all(sum.begin(), sum.end());
    const size_t n = std::min<size_t>(6, all.size());
    std::partial_sort(all.begin(), all.begin() + n, all.end(),
                      [](auto const& a, auto const& b) { return a.second > b.second; });
    std::vector<PanelProc> out;
    for (size_t i = 0; i < n; i++) {
        std::wstring name = TrimName(FileDescriptionOf(all[i].first));
        if (name.empty()) {
            name = all[i].first.substr(all[i].first.find_last_of(L'\\') + 1);
        }
        out.push_back({std::move(name), all[i].second});
    }
    std::lock_guard<std::mutex> lock(g_panelLock);
    g_panelProcs = std::move(out);
}

// Nearby sharing: 0 off, 1 my own devices, 2 everyone nearby.
void SetNearbyMode(DWORD mode) {
    const wchar_t key[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\CDP";
    RegSetKeyValueW(HKEY_CURRENT_USER, key, L"NearShareChannelUserAuthzPolicy", REG_DWORD, &mode,
                    sizeof(mode));
    if (mode) {
        RegSetKeyValueW(HKEY_CURRENT_USER, key, L"CdpSessionUserAuthzPolicy", REG_DWORD, &mode,
                        sizeof(mode));
    }
}

int ConnectedScreens() {
    UINT32 np = 0, nm = 0;
    if (GetDisplayConfigBufferSizes(QDC_ALL_PATHS, &np, &nm) != ERROR_SUCCESS) {
        return 1;
    }
    std::vector<DISPLAYCONFIG_PATH_INFO> paths(np);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(nm);
    if (QueryDisplayConfig(QDC_ALL_PATHS, &np, paths.data(), &nm, modes.data(), nullptr) !=
        ERROR_SUCCESS) {
        return 1;
    }
    std::unordered_set<UINT64> seen;
    for (UINT32 i = 0; i < np; i++) {
        auto const& t = paths[i].targetInfo;
        if (t.targetAvailable) {
            seen.insert((UINT64)t.adapterId.LowPart << 32 | t.id);
        }
    }
    return std::max(1, (int)seen.size());
}

DISPLAYCONFIG_TOPOLOGY_ID ScreenLayout() {
    UINT32 np = 0, nm = 0;
    DISPLAYCONFIG_TOPOLOGY_ID id = DISPLAYCONFIG_TOPOLOGY_INTERNAL;
    if (GetDisplayConfigBufferSizes(QDC_DATABASE_CURRENT, &np, &nm) == ERROR_SUCCESS) {
        std::vector<DISPLAYCONFIG_PATH_INFO> paths(np);
        std::vector<DISPLAYCONFIG_MODE_INFO> modes(nm);
        QueryDisplayConfig(QDC_DATABASE_CURRENT, &np, paths.data(), &nm, modes.data(), &id);
    }
    return id;
}

// Screenshots.
struct ShotState {
    HWND hwnd = nullptr;
    HBITMAP full = nullptr, dim = nullptr, work = nullptr;
    RECT mon{};
    POINT a{}, b{};
    bool down = false;
};
ShotState g_shot;
const wchar_t kShotClass[] = L"WindhawkMacTahoeShot";

HBITMAP GrabScreen(RECT const& r) {
    HDC screen = GetDC(nullptr), mem = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateCompatibleBitmap(screen, r.right - r.left, r.bottom - r.top);
    if (mem && bmp) {
        HGDIOBJ old = SelectObject(mem, bmp);
        BitBlt(mem, 0, 0, r.right - r.left, r.bottom - r.top, screen, r.left, r.top, SRCCOPY);
        SelectObject(mem, old);
    }
    if (mem) {
        DeleteDC(mem);
    }
    ReleaseDC(nullptr, screen);
    return bmp;
}

// Saves part of bmp to Pictures\Screenshots and copies it.
void SaveShot(HBITMAP bmp, RECT r) {
    const int w = r.right - r.left, h = r.bottom - r.top;
    HDC screen = GetDC(nullptr), from = CreateCompatibleDC(screen), to = CreateCompatibleDC(screen);
    HBITMAP part = CreateCompatibleBitmap(screen, w, h);
    HGDIOBJ o1 = SelectObject(from, bmp), o2 = SelectObject(to, part);
    BitBlt(to, 0, 0, w, h, from, r.left, r.top, SRCCOPY);
    SelectObject(from, o1);
    SelectObject(to, o2);
    DeleteDC(from);
    DeleteDC(to);
    ReleaseDC(nullptr, screen);
    bool ok = false;
    LPWSTR dir = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Screenshots, KF_FLAG_CREATE, nullptr, &dir)) && dir) {
        SYSTEMTIME t;
        GetLocalTime(&t);
        WCHAR name[80];
        swprintf_s(name, L"\\Screenshot %04u-%02u-%02u %02u.%02u.%02u.%03u.png", t.wYear, t.wMonth,
                   t.wDay, t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
        const CLSID png = {0x557cf406, 0x1a04, 0x11d3, {0x9a, 0x73, 0x00, 0x00, 0xf8, 0x1e, 0xf3, 0x2e}};
        Gdiplus::Bitmap img(part, nullptr);
        ok = img.Save((std::wstring(dir) + name).c_str(), &png, nullptr) == Gdiplus::Ok;
    }
    CoTaskMemFree(dir);
    bool copied = false;
    if (OpenClipboard(g_clockWnd)) {
        EmptyClipboard();
        copied = SetClipboardData(CF_BITMAP, part) != nullptr;  // Windows owns it now.
        CloseClipboard();
    }
    if (!copied) {
        DeleteObject(part);
    }
    g_panel.shotNote = ok ? Tr(L"Saved in Pictures > Screenshots.", L"Tersimpan di Gambar > Screenshots.")
                          : Tr(L"The picture couldn't be saved.", L"Gambar tidak bisa disimpan.");
}

void ShotClose() {
    if (HWND h = g_shot.hwnd) {
        g_shot.hwnd = nullptr;
        DestroyWindow(h);
    }
    for (HBITMAP* b : {&g_shot.full, &g_shot.dim, &g_shot.work}) {
        if (*b) {
            DeleteObject(*b);
            *b = nullptr;
        }
    }
    g_shot.down = false;
}

RECT ShotRect() {
    return {std::min(g_shot.a.x, g_shot.b.x), std::min(g_shot.a.y, g_shot.b.y),
            std::max(g_shot.a.x, g_shot.b.x), std::max(g_shot.a.y, g_shot.b.y)};
}

LRESULT CALLBACK ShotWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (hwnd != g_shot.hwnd) {
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    switch (msg) {
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_CROSS));
            return TRUE;
        case WM_ERASEBKGND:
            return 1;
        case WM_LBUTTONDOWN:
            g_shot.a = g_shot.b = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            g_shot.down = true;
            SetCapture(hwnd);
            return 0;
        case WM_MOUSEMOVE:
            if (g_shot.down) {
                g_shot.b = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP:
            if (g_shot.down) {
                g_shot.down = false;
                ReleaseCapture();
                RECT r = ShotRect(), all;
                GetClientRect(hwnd, &all);
                IntersectRect(&r, &r, &all);
                if (r.right - r.left < 4 || r.bottom - r.top < 4) {
                    InvalidateRect(hwnd, nullptr, FALSE);
                    return 0;  // Just a click: still choosing.
                }
                SaveShot(g_shot.full, r);
                ShotClose();
                OpenPopover(kPopShot, false);
            }
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) {
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
            }
            return 0;
        case WM_RBUTTONUP:
            PostMessageW(hwnd, WM_CLOSE, 0, 0);
            return 0;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) {
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
            }
            return 0;
        case WM_CLOSE:
            ShotClose();
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            const int w = g_shot.mon.right - g_shot.mon.left, h = g_shot.mon.bottom - g_shot.mon.top;
            HDC src = CreateCompatibleDC(dc), mem = CreateCompatibleDC(dc);
            HGDIOBJ o1 = SelectObject(src, g_shot.dim), o2 = SelectObject(mem, g_shot.work);
            BitBlt(mem, 0, 0, w, h, src, 0, 0, SRCCOPY);
            const RECT r = ShotRect();
            if (g_shot.down && r.right > r.left && r.bottom > r.top) {
                SelectObject(src, g_shot.full);
                BitBlt(mem, r.left, r.top, r.right - r.left, r.bottom - r.top, src, r.left, r.top,
                       SRCCOPY);
                RECT f{r.left - 1, r.top - 1, r.right + 1, r.bottom + 1};
                FrameRect(mem, &f, (HBRUSH)GetStockObject(WHITE_BRUSH));
            }
            BitBlt(dc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
            SelectObject(src, o1);
            SelectObject(mem, o2);
            DeleteDC(src);
            DeleteDC(mem);
            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void TakeShot(bool area) {
    ClosePopover();
    ShotClose();
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(PrimaryMonitor(), &mi)) {
        return;
    }
    const RECT m = mi.rcMonitor;
    const int w = m.right - m.left, h = m.bottom - m.top;
    Sleep(120);  // The panel leaves the screen first.
    g_shot.mon = m;
    g_shot.full = GrabScreen(m);
    if (!g_shot.full) {
        return;
    }
    if (!area) {
        SaveShot(g_shot.full, {0, 0, w, h});
        ShotClose();
        OpenPopover(kPopShot, false);
        return;
    }
    g_shot.dim = GrabScreen(m);
    g_shot.work = GrabScreen(m);
    HDC mem = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(mem, g_shot.dim);
    {
        Gdiplus::Graphics g(mem);
        Gdiplus::SolidBrush b(Gdiplus::Color(120, 0, 0, 0));
        g.FillRectangle(&b, 0, 0, w, h);
        const float s = PrimaryDpi() / 96.0f;
        WPaint p = WBegin(&g, s);
        WText(p, Tr(L"Drag over the part to capture. Esc cancels.",
                    L"Seret untuk memilih bagian layar. Esc untuk batal."),
              0, h / s / 2 - 15, w / s, 30, 15, Gdiplus::FontStyleBold, kWWhite, 1);
    }
    SelectObject(mem, old);
    DeleteDC(mem);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = ShotWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = kShotClass;
    RegisterClassExW(&wc);  // Fails harmlessly the second time.
    g_shot.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kShotClass, L"Screenshot",
                                  WS_POPUP, m.left, m.top, w, h, nullptr, nullptr, g_hInst, nullptr);
    if (!g_shot.hwnd) {
        ShotClose();
        return;
    }
    ShowWindow(g_shot.hwnd, SW_SHOW);
    SetForegroundWindow(g_shot.hwnd);
}

// Which panel a Control Center or widget button opens (kPopNone: none).
int PanelOf(int act) {
    switch (act) {
        case kActFocus: return kPopFocus;
        case kActAirDrop: return kPopDrop;
        case kActOutput: return kPopSound;
        case kActMirror: return kPopScreens;
        case kActCalculator: return kPopCalc;
        case kActTimer: return kPopTimer;
        case kActShot: return kPopShot;
        case kActTaskMgr: return kPopSys;
        case kActEditControls: return kPopEdit;
    }
    return kPopNone;
}

void PanelRead(int kind) {  // Fresh readings for the open panel.
    if (kind == kPopFocus) {
        FocusWork(-1);
    } else if ((kind == kPopSound || kind == kPopSys) && !g_panelBusy.exchange(true)) {
        PanelWork([kind] {
            kind == kPopSound ? ReadOutputs() : ReadProcs();
            g_panelBusy = false;
        });
    }
}

// Every quarter second: the timer and the end of Focus.
void CALLBACK PanelTick(HWND, UINT, UINT_PTR, DWORD) {
    const ULONGLONG now = GetTickCount64();
    if (g_panel.timerEnd && now >= g_panel.timerEnd) {
        g_panel.timerEnd = g_panel.timerLeft = 0;
        g_panel.rings = 12;
        if (g_pop.hwnd && g_pop.kind == kPopTimer) {
            PopRender();
        } else {
            OpenPopover(kPopTimer, false);
        }
    }
    if (g_panel.rings > 0 && now - g_panel.lastRing >= 1500) {
        g_panel.lastRing = now;
        g_panel.rings--;
        MessageBeep(MB_ICONASTERISK);
    }
    if (now - g_panel.focusTick >= 5000) {
        g_panel.focusTick = now;
        const int end = Wh_GetIntValue(FocusEndName().c_str(), 0);
        if (end && UnixNow() >= end) {
            FocusSet(false, 0);
        } else {
            FocusWork(-1);
        }
    }
}

bool PanelCommand(int cmd, int arg) {
    switch (cmd) {
        case kPaBack:
            PopSwitch(kPopCc);
            return true;
        case kPaFocus:
            FocusSet(arg >= 0, std::max(arg, 0));
            break;
        case kPaNearby:
            SetNearbyMode((DWORD)arg);
            break;
        case kPaOutput: {
            std::wstring id;
            {
                std::lock_guard<std::mutex> lock(g_panelLock);
                if (arg < (int)g_panelOutputs.size()) {
                    id = g_panelOutputs[arg].id;
                }
            }
            if (!id.empty()) {
                PanelWork([id] {
                    SetOutput(id);
                    ReadOutputs();
                });
            }
            break;
        }
        case kPaScreens:
            if (ConnectedScreens() > 1) {
                SetDisplayConfig(0, nullptr, 0, nullptr, SDC_APPLY | (UINT32)arg);
            }
            break;
        case kPaCast:
            ClosePopover();
            PressKeys({VK_LWIN, 'K'});
            return true;
        case kPaCalc:
            g_panel.calc.Press((wchar_t)arg);
            break;
        case kPaTimerSet:
            g_panel.timerSet = std::clamp(arg, 60, 24 * 3600);
            g_panel.timerEnd = g_panel.timerLeft = 0;
            g_panel.rings = 0;
            break;
        case kPaTimerGo: {
            const ULONGLONG now = GetTickCount64();
            if (g_panel.rings) {
                g_panel.rings = 0;
            } else if (g_panel.timerEnd) {
                g_panel.timerLeft = g_panel.timerEnd > now ? g_panel.timerEnd - now : 1;
                g_panel.timerEnd = 0;
            } else {
                g_panel.timerEnd =
                    now + (g_panel.timerLeft ? g_panel.timerLeft : g_panel.timerSet * 1000ULL);
                g_panel.timerLeft = 0;
            }
            break;
        }
        case kPaTimerReset:
            g_panel.timerEnd = g_panel.timerLeft = 0;
            g_panel.rings = 0;
            break;
        case kPaShot:
            TakeShot(arg == 1);
            return true;
        case kPaEdit: {
            const int m = CcButtons(), bit = 1 << arg;
            // Four places: one has to go before another comes in.
            if ((m & bit) || std::popcount((unsigned)m) < 4) {
                Wh_SetIntValue(UserValueName(L"ccButtons").c_str(), m ^ bit);
                FlushStorage();
            }
            break;
        }
        default:
            return false;
    }
    PopRender();
    return true;
}

// Lays the menu out; draws it too when w is given. Returns the height.
float PopLayout(WPaint* w, float W) {
    using namespace Gdiplus;
    const float P = kShadowPad, X = P;
    auto& items = g_pop.items;
    items.clear();
    LiveStatus lv;
    {
        std::lock_guard<std::mutex> lock(g_liveLock);
        lv = g_live;
    }
    float y = P + 6;
    auto add = [&](float x, float yy, float wd, float ht, int cmd, int arg, float rad) {
        items.push_back({RectF(x, yy, wd, ht), cmd, arg, rad});
        int idx = (int)items.size() - 1;
        if (w && idx == g_pop.hover) {
            WFill(*w, x, yy, wd, ht, rad, WTint(34));
        }
        return idx;
    };
    auto text = [&](PCWSTR t, float x, float yy, float wd, float ht, float size, int style,
                    Color c, int align = 0) {
        if (w) {
            WText(*w, t, x, yy, wd, ht, size, style, c, align);
        }
    };
    auto glyph = [&](wchar_t gl, float cx, float cy, float size, Color c) {
        if (w) {
            WGlyph(*w, gl, cx, cy, size, c);
        }
    };
    auto circle = [&](float cx, float cy, float d, Color c) {
        if (w) {
            WCircle(*w, cx, cy, d, c);
        }
    };
    auto sep = [&]() {
        y += 5;
        if (w) {
            WFill(*w, X + 12, y, W - 24, 1, 0, WTint(38));
        }
        y += 6;
    };
    auto toggle = [&](bool on, int cmd) {
        const float tx = X + W - 14 - 34, ty = y + 7;
        add(tx - 4, ty - 4, 42, 28, cmd, 0, 14);
        if (w) {
            WFill(*w, tx, ty, 34, 20, 10, on ? kWBlue : WTint(70));
            WCircle(*w, on ? tx + 24 : tx + 10, ty + 10, 16, Color(255, 255, 255, 255));
        }
    };
    auto header = [&](PCWSTR title) {
        text(title, X + 14, y, W - 80, 34, 13, FontStyleBold, kWWhite);
    };
    auto section = [&](PCWSTR t) {
        text(t, X + 14, y, W - 28, 22, 10.5f, FontStyleBold, kWDim);
        y += 22;
    };
    auto link = [&](PCWSTR t, int cmd) {
        add(X + 6, y, W - 12, 28, cmd, 0, 7);
        text(t, X + 14, y, W - 28, 28, 12, FontStyleRegular, kWWhite);
        y += 30;
    };
    const Color offDot(56, 255, 255, 255);

    if (g_pop.kind == kPopWifi) {
        header(L"Wi-Fi");
        toggle(lv.wifi == 1, kPcWifiToggle);
        y += 34;
        if (lv.wifi == 1) {
            sep();
            auto netRow = [&](int i) {
                PopNet const& n = g_pop.nets[i];
                add(X + 6, y, W - 12, 34, kPcNet, i, 8);
                circle(X + 28, y + 17, 26, n.connected ? kWBlue : offDot);
                if (w) {
                    WWifi(*w, X + 28, y + 17, 11, n.signal, kWWhite);
                }
                text(n.ssid.c_str(), X + 50, y, W - 100, 34, 12,
                     n.connected ? FontStyleBold : FontStyleRegular, kWWhite);
                if (n.secure) {
                    glyph(0xE72E, X + W - 26, y + 17, 10, kWDim);
                }
                y += 34;
                if (g_pop.ask == i) {
                    // Password field and buttons, inside the menu like macOS.
                    if (w) {
                        WFill(*w, X + 50, y + 2, W - 64, 28, 7, WTint(46));
                        std::wstring dots(g_pop.pass.size(), L'\x2022');
                        if (dots.empty()) {
                            WText(*w, Tr(L"Password", L"Kata Sandi"), X + 58, y + 2, W - 80, 28,
                                  12, FontStyleRegular, kWFaint);
                        } else {
                            WText(*w, dots.c_str(), X + 58, y + 2, W - 80, 28, 12,
                                  FontStyleRegular, kWWhite);
                        }
                        if (g_pop.caret) {
                            float cx = X + 58 + std::min<float>(dots.size() * 6.6f, W - 84);
                            WFill(*w, cx, y + 8, 1.5f, 16, 0.5f, kWBlue);
                        }
                    }
                    y += 36;
                    add(X + W - 14 - 64, y, 64, 24, kPcJoin, i, 7);
                    if (w) {
                        WFill(*w, X + W - 14 - 64, y, 64, 24, 7, kWBlue);
                    }
                    text(Tr(L"Join", L"Gabung"), X + W - 14 - 64, y, 64, 24, 11.5f,
                         FontStyleRegular, kWWhite, 1);
                    add(X + W - 14 - 136, y, 64, 24, kPcCancel, i, 7);
                    if (w) {
                        WFill(*w, X + W - 14 - 136, y, 64, 24, 7, WTint(46));
                    }
                    text(Tr(L"Cancel", L"Batal"), X + W - 14 - 136, y, 64, 24, 11.5f,
                         FontStyleRegular, kWWhite, 1);
                    y += 32;
                }
            };
            int known = 0, other = 0;
            for (int i = 0; i < (int)g_pop.nets.size(); i++) {
                if (g_pop.nets[i].connected || g_pop.nets[i].profile) {
                    if (known++ == 0) {
                        section(Tr(L"Known Networks", L"Jaringan Dikenal"));
                    }
                    if (known <= 5) {
                        netRow(i);
                    }
                }
            }
            for (int i = 0; i < (int)g_pop.nets.size(); i++) {
                if (!g_pop.nets[i].connected && !g_pop.nets[i].profile) {
                    if (other++ == 0) {
                        if (known) {
                            y += 4;
                        }
                        section(Tr(L"Other Networks", L"Jaringan Lain"));
                    }
                    if (other <= 7) {
                        netRow(i);
                    }
                }
            }
            if (g_pop.nets.empty()) {
                text(Tr(L"Looking for networks...", L"Mencari jaringan..."), X + 14, y,
                     W - 28, 28, 11.5f, FontStyleRegular, kWDim);
                y += 28;
            }
            if (!g_pop.status.empty()) {
                text(g_pop.status.c_str(), X + 14, y, W - 28, 22, 11, FontStyleRegular, kWDim);
                y += 22;
            }
        }
        sep();
        link(Tr(L"Wi-Fi Settings...", L"Pengaturan Wi-Fi..."), kPcWifiSettings);
    } else if (g_pop.kind == kPopBt) {
        header(L"Bluetooth");
        if (lv.bt >= 0) {
            toggle(lv.bt == 1, kPcBtToggle);
        }
        y += 34;
        sep();
        if (lv.bt < 0) {
            text(Tr(L"Bluetooth isn't available.", L"Bluetooth tidak tersedia."), X + 14, y,
                 W - 28, 28, 11.5f, FontStyleRegular, kWDim);
            y += 30;
        } else if (lv.bt == 1) {
            section(Tr(L"Devices", L"Perangkat"));
            for (auto const& d : g_pop.devs) {
                circle(X + 28, y + 17, 26, d.connected ? kWBlue : offDot);
                glyph(PopDeviceGlyph(d.cod), X + 28, y + 17, 11, kWWhite);
                text(d.name.c_str(), X + 50, y, W - 150, 34, 12, FontStyleRegular, kWWhite);
                if (d.connected) {
                    text(Tr(L"Connected", L"Terhubung"), X + W - 100, y, 86, 34, 10.5f,
                         FontStyleRegular, kWDim, 2);
                }
                y += 34;
            }
            if (g_pop.devs.empty()) {
                text(Tr(L"No devices", L"Tidak ada perangkat"), X + 14, y, W - 28, 28, 11.5f,
                     FontStyleRegular, kWDim);
                y += 28;
            }
            sep();
        }
        link(Tr(L"Bluetooth Settings...", L"Pengaturan Bluetooth..."), kPcBtSettings);
    } else if (g_pop.kind == kPopBattery) {
        SYSTEM_POWER_STATUS ps{};
        GetSystemPowerStatus(&ps);
        header(Tr(L"Battery", L"Baterai"));
        WCHAR buf[96];
        if (ps.BatteryLifePercent <= 100) {
            swprintf_s(buf, L"%u%%", ps.BatteryLifePercent);
            text(buf, X + W - 80, y, 66, 34, 13, FontStyleRegular, kWDim, 2);
        }
        y += 34;
        sep();
        bool ac = ps.ACLineStatus == 1;
        swprintf_s(buf, L"%s: %s", Tr(L"Power Source", L"Sumber Daya"),
                   ac ? Tr(L"Power Adapter", L"Adaptor Daya") : Tr(L"Battery", L"Baterai"));
        text(buf, X + 14, y, W - 28, 24, 12, FontStyleRegular, kWWhite);
        y += 24;
        if (ac) {
            text(ps.BatteryLifePercent >= 100 ? Tr(L"Fully charged", L"Terisi penuh")
                                              : Tr(L"Charging", L"Mengisi daya"),
                 X + 14, y, W - 28, 22, 11, FontStyleRegular, kWDim);
            y += 22;
        } else if (ps.BatteryLifeTime != (DWORD)-1) {
            swprintf_s(buf, Tr(L"%lu:%02lu remaining", L"Sisa %lu:%02lu"),
                       ps.BatteryLifeTime / 3600, (ps.BatteryLifeTime / 60) % 60);
            text(buf, X + 14, y, W - 28, 22, 11, FontStyleRegular, kWDim);
            y += 22;
        }
        swprintf_s(buf, L"%s: %s", Tr(L"Low Power Mode", L"Mode Daya Rendah"),
                   ps.SystemStatusFlag ? Tr(L"On", L"Aktif") : Tr(L"Off", L"Mati"));
        text(buf, X + 14, y, W - 28, 22, 11, FontStyleRegular, kWDim);
        y += 22;
        sep();
        link(Tr(L"Battery Settings...", L"Pengaturan Baterai..."), kPcBatterySettings);
    } else if (g_pop.kind >= kPopFocus) {
        // The Control Center's own panels.
        auto button = [&](PCWSTR t, float bx, float by, float bw, float bh, int cmd, int arg,
                          int look, float size = 12) {  // look: 0 grey, 1 white, 2 blue.
            const float r = std::min(bh / 2, 14.0f);
            if (w) {
                WFill(*w, bx, by, bw, bh, r,
                      look == 2 ? kWBlue : look ? kWWhite : WTint(46));
            }
            add(bx, by, bw, bh, cmd, arg, r);
            text(t, bx, by, bw, bh, size, FontStyleRegular, look == 1 ? kWInk : kWWhite, 1);
        };
        auto choice = [&](wchar_t gl, PCWSTR name, PCWSTR sub, int cmd, int arg, bool on,
                          bool enabled = true) {
            if (enabled) {
                add(X + 6, y, W - 12, 38, cmd, arg, 9);
            }
            circle(X + 29, y + 19, 28, on ? kWWhite : offDot);
            glyph(gl, X + 29, y + 19, 12, on ? kWInk : enabled ? kWWhite : kWFaint);
            text(name, X + 52, sub ? y + 3 : y, W - 66, sub ? 18 : 38, 12, FontStyleRegular,
                 enabled ? kWWhite : kWFaint);
            if (sub) {
                text(sub, X + 52, y + 19, W - 66, 16, 10, FontStyleRegular, kWDim);
            }
            y += 38;
        };
        auto note = [&](PCWSTR t) {
            y += 4;
            text(t, X + 14, y, W - 28, 20, 10.5f, FontStyleRegular, kWDim);
            y += 22;
        };
        PCWSTR const titles[] = {Tr(L"Focus", L"Fokus"), L"AirDrop", Tr(L"Sound", L"Suara"),
                                 Tr(L"Screen Mirroring", L"Pencerminan Layar"),
                                 Tr(L"Calculator", L"Kalkulator"), L"Timer",
                                 Tr(L"Screenshot", L"Tangkapan Layar"), Tr(L"System", L"Sistem"),
                                 Tr(L"Edit Controls", L"Edit Kontrol")};
        if (g_panel.fromCc) {
            add(X + 8, y + 5, 24, 24, kPaBack, 0, 12);
            glyph(0xE76B, X + 20, y + 17, 10, kWWhite);
        }
        text(titles[g_pop.kind - kPopFocus], X + (g_panel.fromCc ? 36 : 14), y, W - 90, 34, 13,
             FontStyleBold, kWWhite);
        WCHAR buf[128];
        if (g_pop.kind == kPopFocus) {
            const bool on = g_focusOn;
            const int end = Wh_GetIntValue(FocusEndName().c_str(), 0);
            toggle(on, kPaFocus);
            items.back().arg = on ? -1 : 0;
            y += 34;
            sep();
            choice(0xE708, Tr(L"Do Not Disturb", L"Jangan Ganggu"),
                   Tr(L"Until turned off", L"Sampai dimatikan"), kPaFocus, 0, on && !end);
            for (int m : {30, 60, 120}) {
                swprintf_s(buf, m < 60 ? Tr(L"For %d minutes", L"Selama %d menit")
                                : m == 60 ? Tr(L"For %d hour", L"Selama %d jam")
                                          : Tr(L"For %d hours", L"Selama %d jam"),
                           m < 60 ? m : m / 60);
                choice(0xE823, buf, nullptr, kPaFocus, m, false);
            }
            if (on && end) {
                swprintf_s(buf, Tr(L"Ends in %d min", L"Berakhir %d menit lagi"),
                           std::max(1, (end - UnixNow() + 59) / 60));
                note(buf);
            } else {
                note(Tr(L"Notifications stay quiet while it's on.",
                        L"Notifikasi diam selama menyala."));
            }
            return y + 4 - P;
        }
        y += 34;
        if (g_pop.kind == kPopDrop) {
            sep();
            const int m = NearbyMode();
            choice(0xE711, Tr(L"Receiving Off", L"Penerimaan Mati"), nullptr, kPaNearby, 0, m == 0);
            choice(0xE77B, Tr(L"My Devices Only", L"Perangkat Saya Saja"),
                   Tr(L"Signed in with your account", L"Yang masuk dengan akunmu"), kPaNearby, 1,
                   m == 1);
            choice(0xE716, Tr(L"Everyone Nearby", L"Semua Orang di Sekitar"),
                   Tr(L"They can see this PC and send to it", L"Bisa melihat dan mengirim ke PC ini"),
                   kPaNearby, 2, m == 2);
            note(Tr(L"To send: right-click a file > Share.", L"Kirim: klik kanan file > Bagikan."));
        } else if (g_pop.kind == kPopSound) {
            sep();
            section(Tr(L"Output", L"Keluaran"));
            std::lock_guard<std::mutex> lock(g_panelLock);
            for (int i = 0; i < (int)g_panelOutputs.size(); i++) {
                choice(0xE767, g_panelOutputs[i].name.c_str(), nullptr, kPaOutput, i,
                       g_panelOutputs[i].current);
            }
            if (g_panelOutputs.empty()) {
                note(Tr(L"Looking for devices...", L"Mencari perangkat..."));
            }
        } else if (g_pop.kind == kPopScreens) {
            sep();
            const bool two = ConnectedScreens() > 1;
            const auto cur = ScreenLayout();
            const struct {
                wchar_t gl;
                PCWSTR name;
                int topo;
                DISPLAYCONFIG_TOPOLOGY_ID id;
            } rows[] = {
                {0xE7F8, Tr(L"This Screen Only", L"Layar Ini Saja"), SDC_TOPOLOGY_INTERNAL,
                 DISPLAYCONFIG_TOPOLOGY_INTERNAL},
                {0xE8C8, Tr(L"Mirror", L"Cerminkan"), SDC_TOPOLOGY_CLONE, DISPLAYCONFIG_TOPOLOGY_CLONE},
                {0xE740, Tr(L"Extend", L"Perluas"), SDC_TOPOLOGY_EXTEND, DISPLAYCONFIG_TOPOLOGY_EXTEND},
                {0xE7F4, Tr(L"Second Screen Only", L"Layar Kedua Saja"), SDC_TOPOLOGY_EXTERNAL,
                 DISPLAYCONFIG_TOPOLOGY_EXTERNAL}};
            for (auto const& r : rows) {
                choice(r.gl, r.name, nullptr, kPaScreens, r.topo, two ? cur == r.id : &r == rows, two);
            }
            if (!two) {
                note(Tr(L"Connect a second screen to use these.",
                        L"Sambungkan layar kedua untuk memakainya."));
            }
            sep();
            // Wireless screens can only be joined from Windows' own list.
            link(Tr(L"Wireless Screen...", L"Layar Nirkabel..."), kPaCast);
        } else if (g_pop.kind == kPopCalc) {
            std::wstring shown = g_panel.calc.entry;
            if (g_s.langId) {
                std::replace(shown.begin(), shown.end(), L'.', L',');
            }
            if (w) {
                const float size = shown.size() > 12 ? 20.0f : shown.size() > 8 ? 26.0f : 34.0f;
                WText(*w, shown.c_str(), X + 14, y - 4, W - 28, 48, size, FontStyleRegular, kWWhite, 2,
                      true);
            }
            y += 50;
            const wchar_t keys[] = L"Cn%/789*456-123+<0.=";
            PCWSTR const names[] = {L"C", L"\x00B1", L"%", L"\x00F7", L"7", L"8", L"9", L"\x00D7",
                                    L"4", L"5", L"6", L"\x2212", L"1", L"2", L"3", L"+",
                                    L"", L"0", g_s.langId ? L"," : L".", L"="};
            const float gap = 8, bw = (W - 28 - 3 * gap) / 4, bh = 38;
            for (int i = 0; i < 20; i++) {
                const float bx = X + 14 + (i % 4) * (bw + gap), by = y + (i / 4) * (bh + gap);
                const bool op = i % 4 == 3, held = op && g_panel.calc.pending == keys[i];
                button(names[i], bx, by, bw, bh, kPaCalc, keys[i], held ? 1 : op ? 2 : 0, 16);
                if (i == 16) {
                    glyph(0xE750, bx + bw / 2, by + bh / 2, 14, kWWhite);
                }
            }
            y += 5 * bh + 4 * gap + 10;
        } else if (g_pop.kind == kPopTimer) {
            const int left = TimerSeconds();
            const bool idle = !g_panel.timerEnd && !g_panel.timerLeft;
            if (left >= 3600) {
                swprintf_s(buf, L"%d:%02d:%02d", left / 3600, left / 60 % 60, left % 60);
            } else {
                swprintf_s(buf, L"%02d:%02d", left / 60, left % 60);
            }
            if (w) {
                WText(*w, g_panel.rings ? Tr(L"Time's Up", L"Waktu Habis") : buf, X + 50, y, W - 100,
                      60, g_panel.rings ? 26 : 44, FontStyleRegular, kWWhite, 1, true);
            }
            if (idle && !g_panel.rings) {
                button(L"\x2212", X + 14, y + 15, 32, 32, kPaTimerSet, g_panel.timerSet - 60, 0, 16);
                button(L"+", X + W - 46, y + 15, 32, 32, kPaTimerSet, g_panel.timerSet + 60, 0, 16);
            }
            y += 66;
            if (!idle && w) {
                const ULONGLONG now = GetTickCount64();
                const ULONGLONG ms = !g_panel.timerEnd ? g_panel.timerLeft
                                     : g_panel.timerEnd > now ? g_panel.timerEnd - now : 0;
                WBar(*w, X + 14, y, W - 28, 5, (int)(ms / 10 / g_panel.timerSet), kWWhite);
            }
            y += 14;
            const int presets[] = {1, 5, 10, 15, 30, 60};
            const float gap = 6, bw = (W - 28 - 5 * gap) / 6;
            for (int i = 0; i < 6; i++) {
                swprintf_s(buf, L"%d", presets[i]);
                button(buf, X + 14 + i * (bw + gap), y, bw, 28, kPaTimerSet, presets[i] * 60,
                       g_panel.timerSet == presets[i] * 60 ? 1 : 0);
            }
            y += 30;
            text(Tr(L"minutes", L"menit"), X + 14, y, W - 28, 16, 9.5f, FontStyleRegular, kWDim, 1);
            y += 22;
            const float half = (W - 36) / 2;
            button(Tr(L"Reset", L"Atur Ulang"), X + 14, y, half, 32, kPaTimerReset, 0, 0);
            button(g_panel.rings ? Tr(L"Stop", L"Berhenti")
                   : g_panel.timerEnd ? Tr(L"Pause", L"Jeda")
                   : g_panel.timerLeft ? Tr(L"Resume", L"Lanjut")
                                       : Tr(L"Start", L"Mulai"),
                   X + 22 + half, y, half, 32, kPaTimerGo, 0, 2);
            y += 40;
        } else if (g_pop.kind == kPopShot) {
            sep();
            choice(0xE7F4, Tr(L"Entire Screen", L"Seluruh Layar"), nullptr, kPaShot, 0, false);
            choice(0xE7A8, Tr(L"Selected Area", L"Bagian yang Dipilih"), nullptr, kPaShot, 1, false);
            note(g_panel.shotNote.empty() ? Tr(L"Goes to Pictures > Screenshots.",
                                               L"Disimpan di Gambar > Screenshots.")
                                          : g_panel.shotNote.c_str());
        } else if (g_pop.kind == kPopSys) {
            sep();
            const SysStats st = g_widgets ? g_widgets->stats : SysStats{};
            auto meter = [&](PCWSTR name, int pct, PCWSTR detail) {
                text(name, X + 14, y, 120, 18, 11.5f, FontStyleRegular, kWWhite);
                text(detail, X + 120, y, W - 134, 18, 10.5f, FontStyleRegular, kWDim, 2);
                if (w) {
                    WBar(*w, X + 14, y + 20, W - 28, 5, pct, kWWhite);
                }
                y += 34;
            };
            swprintf_s(buf, L"%d%%", st.cpu);
            meter(L"CPU", st.cpu, buf);
            swprintf_s(buf, Tr(L"%.1f of %.1f GB", L"%.1f dari %.1f GB"), st.memUsedGb, st.memTotalGb);
            meter(Tr(L"Memory", L"Memori"), st.mem, buf);
            swprintf_s(buf, Tr(L"%.0f GB free", L"Sisa %.0f GB"), st.diskFreeGb);
            meter(L"Disk", st.disk, buf);
            sep();
            section(Tr(L"Most Memory", L"Paling Banyak Memori"));
            std::lock_guard<std::mutex> lock(g_panelLock);
            for (auto const& p : g_panelProcs) {
                const double mb = p.bytes / 1048576.0;
                text(p.name.c_str(), X + 14, y, W - 110, 22, 11.5f, FontStyleRegular, kWWhite);
                if (mb >= 1024) {
                    swprintf_s(buf, L"%.1f GB", mb / 1024);
                } else {
                    swprintf_s(buf, L"%.0f MB", mb);
                }
                text(buf, X + W - 94, y, 80, 22, 10.5f, FontStyleRegular, kWDim, 2);
                y += 22;
            }
            if (g_panelProcs.empty()) {
                note(Tr(L"Reading...", L"Membaca..."));
            }
            y += 4;
        } else if (g_pop.kind == kPopEdit) {
            text(Tr(L"Up to four for the bottom row.", L"Paling banyak empat untuk baris bawah."), X + 14,
                 y - 4, W - 28, 20, 10.5f, FontStyleRegular, kWDim);
            y += 26;
            const int m = CcButtons();
            const float cw = (W - 20) / 4;
            for (int i = 0; i < kCcButtonCount; i++) {
                const float cx = X + 10 + (i % 4 + 0.5f) * cw, cy = y + (i / 4) * 74 + 22;
                const bool on = m >> i & 1;
                add(cx - cw / 2 + 2, cy - 25, cw - 4, 68, kPaEdit, i, 12);
                circle(cx, cy, 42, on ? kWWhite : offDot);
                if (w) {
                    DrawCcButton(*w, i, cx, cy, on ? kWInk : kWWhite);
                }
                text(CcButtonName(i), cx - cw / 2, cy + 23, cw, 16, 9.5f, FontStyleRegular, kWWhite, 1);
            }
            y += 74 * 2;
        }
    } else if (g_pop.kind == kPopCal) {
        SYSTEMTIME now;
        GetLocalTime(&now);
        SYSTEMTIME first{};
        first.wYear = (WORD)g_pop.calYear;
        first.wMonth = (WORD)g_pop.calMonth;
        first.wDay = 1;
        WCHAR title[64] = L"";
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &first, L"MMMM yyyy", title,
                        ARRAYSIZE(title), nullptr);
        int t = add(X + 8, y + 3, W - 90, 28, kPcCalToday, 0, 7);
        (void)t;
        text(title, X + 14, y, W - 90, 34, 14, FontStyleBold, kWWhite);
        add(X + W - 66, y + 5, 24, 24, kPcCalPrev, 0, 12);
        glyph(0xE76B, X + W - 54, y + 17, 10, kWWhite);
        add(X + W - 38, y + 5, 24, 24, kPcCalNext, 0, 12);
        glyph(0xE76C, X + W - 26, y + 17, 10, kWWhite);
        y += 38;
        const float cw = (W - 24) / 7;
        PCWSTR days = g_s.langId ? L"MSSRKJS" : L"SMTWTFS";
        for (int c = 0; c < 7; c++) {
            wchar_t d[2] = {days[c], 0};
            text(d, X + 12 + c * cw, y, cw, 18, 10, FontStyleBold, kWDim, 1);
        }
        y += 22;
        int start = PopWeekday(g_pop.calYear, g_pop.calMonth, 1);
        int count = PopDaysIn(g_pop.calYear, g_pop.calMonth);
        int rows = (start + count + 6) / 7;
        for (int i = 0; i < rows * 7; i++) {
            int day = i - start + 1;
            if (day < 1 || day > count) {
                continue;
            }
            float cx = X + 12 + (i % 7) * cw + cw / 2, cy = y + (i / 7) * 30 + 15;
            bool today = day == now.wDay && g_pop.calMonth == now.wMonth &&
                         g_pop.calYear == now.wYear;
            if (today) {
                circle(cx, cy, 26, kWRed);
            }
            WCHAR n[4];
            swprintf_s(n, L"%d", day);
            text(n, cx - cw / 2, cy - 15, cw, 30, 12, today ? FontStyleBold : FontStyleRegular,
                 (i % 7 == 0 && !today) ? kWDim : kWWhite, 1);
        }
        y += rows * 30 + 2;
        sep();
        WCHAR longDate[96] = L"";
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_LONGDATE, &now, nullptr, longDate,
                        ARRAYSIZE(longDate), nullptr);
        text(longDate, X + 14, y, W - 28, 26, 11.5f, FontStyleRegular, kWDim);
        y += 28;
        sep();
        link(Tr(L"Date & Time Settings...", L"Pengaturan Tanggal & Waktu..."), kPcDateSettings);
    } else if (g_pop.kind == kPopNotif) {
        // Widgets, each a glass card of its own, like macOS.
        g_pop.cards.clear();
        SYSTEMTIME now;
        GetLocalTime(&now);
        const float gap = 12;
        y = P;
        {  // Calendar.
            g_pop.cards.push_back(RectF(X, y, W, 150));
            add(X, y, W, 150, kPcOpenCal, 0, 20);
            WCHAR wd[32] = L"", mo[48] = L"", buf[8];
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &now, L"dddd", wd, ARRAYSIZE(wd),
                            nullptr);
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &now, L"MMMM yyyy", mo,
                            ARRAYSIZE(mo), nullptr);
            std::wstring up = wd;
            for (auto& ch : up) {
                ch = towupper(ch);
            }
            text(up.c_str(), X + 16, y + 14, 112, 16, 10.5f, FontStyleBold, kWRed);
            swprintf_s(buf, L"%u", now.wDay);
            if (w) {
                WText(*w, buf, X + 13, y + 30, 112, 58, 46, FontStyleRegular, kWWhite, 0, true);
            }
            text(mo, X + 16, y + 90, 112, 16, 11, FontStyleRegular, kWDim);
            text(Tr(L"No events today", L"Tidak ada acara"), X + 16, y + 116, 112, 18, 10,
                 FontStyleRegular, kWFaint);
            const float gx = X + 136, cw = (W - 136 - 14) / 7;
            PCWSTR days = g_s.langId ? L"MSSRKJS" : L"SMTWTFS";
            for (int c = 0; c < 7; c++) {
                wchar_t d[2] = {days[c], 0};
                text(d, gx + c * cw, y + 12, cw, 16, 9, FontStyleBold, kWDim, 1);
            }
            int start = PopWeekday(now.wYear, now.wMonth, 1);
            int count = PopDaysIn(now.wYear, now.wMonth);
            int rows = (start + count + 6) / 7;
            float rh = std::min(19.0f, 112.0f / rows);
            for (int i = 0; i < rows * 7; i++) {
                int day = i - start + 1;
                if (day < 1 || day > count) {
                    continue;
                }
                float cx = gx + (i % 7) * cw + cw / 2, cy = y + 34 + (i / 7) * rh + rh / 2;
                bool today = day == now.wDay;
                if (today) {
                    circle(cx, cy, 17, kWRed);
                }
                WCHAR n[4];
                swprintf_s(n, L"%d", day);
                text(n, cx - cw / 2, cy - rh / 2, cw, rh, 9.5f,
                     today ? FontStyleBold : FontStyleRegular, kWWhite, 1);
            }
        }
        y += 150 + gap;
        {  // Now Playing.
            NcMedia m;
            {
                std::lock_guard<std::mutex> lock(g_ncLock);
                m = g_ncMedia;
            }
            g_pop.cards.push_back(RectF(X, y, W, 92));
            if (w && (NcIsSpotify(m) || !m.has)) {
                DrawSpotifyLogo(*w, X + 40, y + 46, 48,
                                m.has ? kSpotifyGreen : WTint(60),
                                Color(255, 18, 18, 18));
            } else {
                if (w) {
                    WFill(*w, X + 14, y + 20, 52, 52, 12, WTint(44));
                }
                glyph(0xE8D6, X + 40, y + 46, 20, m.playing ? kWWhite : kWDim);
            }
            if (m.has) {
                text(m.app.c_str(), X + 78, y + 14, W - 196, 16, 9.5f, FontStyleBold, kWDim);
                text(m.title.empty() ? Tr(L"Unknown", L"Tanpa judul") : m.title.c_str(), X + 78,
                     y + 30, W - 196, 22, 13, FontStyleBold, kWWhite);
                text(m.artist.c_str(), X + 78, y + 52, W - 196, 18, 11, FontStyleRegular, kWDim);
                struct {
                    int cmd;
                    wchar_t gl;
                    float cx;
                } btn[] = {{kPcMediaPrev, 0xE892, X + W - 104},
                           {kPcMediaToggle, m.playing ? (wchar_t)0xE769 : (wchar_t)0xE768,
                            X + W - 68},
                           {kPcMediaNext, 0xE893, X + W - 32}};
                for (auto const& b2 : btn) {
                    add(b2.cx - 16, y + 30, 32, 32, b2.cmd, 0, 16);
                    glyph(b2.gl, b2.cx, y + 46, 13, kWWhite);
                }
            } else {
                text(Tr(L"Nothing playing", L"Tidak ada yang diputar"), X + 78, y, W - 92, 92, 12,
                     FontStyleRegular, kWDim);
            }
        }
        y += 92;
        return y - P;
    }
    return y + 4 - P;
}

POINT PopPlace(int wpx, int hpx) {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(PrimaryMonitor(), &mi);
    RECT const& m = mi.rcMonitor;
    const float s = g_pop.s;
    const int pad = (int)std::lround(kShadowPad * s);
    POINT p;
    if (g_pop.kind == kPopNotif) {
        // Slides in from the right edge, under the menu bar.
        float t = std::clamp(g_pop.slide, 0.0f, 1.0f);
        float e = 1 - (1 - t) * (1 - t) * (1 - t);
        p.x = m.right - (int)std::lround(10 * s) + pad - wpx +
              (int)std::lround((1 - e) * (wpx * 0.6f + 20 * s));
        p.y = m.top + (int)std::lround(32 * s) - pad;
        return p;
    }
    p.x = g_pop.anchor.x - wpx / 2;
    p.y = g_pop.underBar ? m.top + (int)std::lround(32 * s) - pad : g_pop.anchor.y - pad;
    p.x = std::clamp<int>(p.x, m.left + (int)std::lround(6 * s) - pad,
                          std::max<int>(m.left, m.right - (int)std::lround(6 * s) + pad - wpx));
    p.y = std::clamp<int>(p.y, m.top, std::max<int>(m.top, m.bottom - hpx));
    return p;
}

// Lays a menu bar menu out in glass; draws it when w is given. Returns the
// height. Rows carry "label\tshortcut".
float PopMenuLayout(WPaint* w, float W) {
    using namespace Gdiplus;
    const float P = kShadowPad;
    g_pop.items.clear();
    float y = P + 6;
    for (auto const& row : g_pop.menuRows) {
        if (row.sep) {
            if (w) {
                WFill(*w, P + 10, y + 4, W - 20, 1, 0, WTint(38));
            }
            y += 9;
            continue;
        }
        PopItem it;
        it.r = RectF(P + 6, y, W - 12, 26);
        it.cmd = row.cmd;
        it.radius = 6;
        g_pop.items.push_back(it);
        const int idx = (int)g_pop.items.size() - 1;
        if (w) {
            if (idx == g_pop.hover) {
                WFill(*w, P + 6, y, W - 12, 26, 6, WTint(34));
            }
            std::wstring text = row.text, key;
            auto tab = text.find(L'\t');
            if (tab != std::wstring::npos) {
                key = text.substr(tab + 1);
                text.resize(tab);
            }
            const Color c = row.enabled ? kWWhite : kWFaint;
            const float kw = key.empty() ? 0 : 80;
            WText(*w, text.c_str(), P + 16, y, W - 32 - kw, 26, 12.5f, FontStyleRegular, c);
            if (!key.empty()) {
                WText(*w, key.c_str(), P + W - 16 - 80, y, 80, 26, 10.5f, FontStyleRegular,
                      kWDim, 2);
            }
        }
        y += 26;
    }
    return y + 4 - P;
}

// The power question (restart, shut down, sign out) as a glass card, like the
// widgets. Buttons: 1 OK, 2 Cancel.
float PopConfirmLayout(WPaint* w, float W) {
    using namespace Gdiplus;
    const float P = kShadowPad;
    const float H = 156;
    g_pop.items.clear();
    if (w) {
        WText(*w, L"macOS Tahoe Desktop", P + 18, P + 10, W - 36, 20, 10.5f,
              FontStyleBold, kWDim);
        Font f(w->text.get(), 12.5f * w->s, FontStyleRegular, UnitPixel);
        SolidBrush b(kWWhite);
        StringFormat fmt;
        fmt.SetAlignment(StringAlignmentNear);
        fmt.SetLineAlignment(StringAlignmentNear);
        fmt.SetTrimming(StringTrimmingEllipsisWord);
        w->g->DrawString(g_pop.confirmText.c_str(), -1, &f,
                         RectF((P + 18) * w->s, (P + 38) * w->s, (W - 36) * w->s,
                               58 * w->s),
                         &fmt, &b);
    }
    PopItem ok;
    ok.r = RectF(P + W - 196, P + H - 46, 84, 30);
    ok.cmd = 1;
    ok.radius = 8;
    g_pop.items.push_back(ok);
    PopItem cancel;
    cancel.r = RectF(P + W - 104, P + H - 46, 84, 30);
    cancel.cmd = 2;
    cancel.radius = 8;
    g_pop.items.push_back(cancel);
    if (w) {
        for (int i = 0; i < 2; i++) {
            auto const& it = g_pop.items[i];
            Color fill = i == 0 ? kWBlue : WTint(46);
            if (i == g_pop.hover) {
                fill = i == 0 ? Color(255, 40, 150, 255) : WTint(80);
            }
            WFill(*w, it.r.X, it.r.Y, it.r.Width, it.r.Height, it.radius, fill);
            WText(*w, i == 0 ? L"OK" : L"Cancel", it.r.X, it.r.Y, it.r.Width, it.r.Height,
                  12, FontStyleRegular, i == 0 ? kWWhite.dark : Color(kWWhite), 1);
        }
    }
    return H;
}

void PopRender() {
    if (!g_pop.hwnd) {
        return;
    }
    using namespace Gdiplus;
    WidgetTheme wt(true);
    const float s = g_pop.s, P = kShadowPad;
    ClockImage img;
    if (g_pop.kind == kPopMenu) {
        const float W = 292;
        const float H = PopMenuLayout(nullptr, W);
        const int pw = (int)std::ceil((W + 2 * P) * s), ph = (int)std::ceil((H + 2 * P) * s);
        auto bmp = WGlassCanvas(pw, ph, s, {RectF(P, P, W, H)}, 10, 128, 0, true);
        Graphics g(bmp.get());
        WPaint w = WBegin(&g, s);
        PopMenuLayout(&w, W);
        if (!WidgetToImage(bmp.get(), &img)) {
            return;
        }
        const int pad = (int)std::lround(P * s);
        POINT pos{g_pop.menuX - pad, g_pop.menuY - pad};
        MONITORINFO mi{sizeof(mi)};
        if (GetMonitorInfoW(PrimaryMonitor(), &mi)) {
            pos.x = std::clamp<int>(pos.x, mi.rcMonitor.left,
                                    std::max<int>(mi.rcMonitor.left,
                                                  mi.rcMonitor.right - img.w));
            pos.y = std::clamp<int>(pos.y, mi.rcMonitor.top,
                                    std::max<int>(mi.rcMonitor.top,
                                                  mi.rcMonitor.bottom - img.h));
        }
        ShowWidgetImage(g_pop.hwnd, img, pos);
        SetGlassOver(kOverPop, pos, s, {RectF(P, P, W, H)}, 10);
        return;
    }
    if (g_pop.kind == kPopConfirm) {
        const float W = 340;
        const float H = 156;
        const int pw = (int)std::ceil((W + 2 * P) * s), ph = (int)std::ceil((H + 2 * P) * s);
        auto bmp = WGlassCanvas(pw, ph, s, {RectF(P, P, W, H)}, 14, 128, 0, true);
        Graphics g(bmp.get());
        WPaint w = WBegin(&g, s);
        PopConfirmLayout(&w, W);
        if (!WidgetToImage(bmp.get(), &img)) {
            return;
        }
        MONITORINFO mi{sizeof(mi)};
        if (!GetMonitorInfoW(PrimaryMonitor(), &mi)) {
            return;
        }
        POINT pos{(mi.rcMonitor.left + mi.rcMonitor.right - img.w) / 2,
                  (mi.rcMonitor.top + mi.rcMonitor.bottom - img.h) / 2};
        ShowWidgetImage(g_pop.hwnd, img, pos);
        SetGlassOver(kOverPop, pos, s, {RectF(P, P, W, H)}, 14);
        return;
    }
    if (g_pop.kind == kPopCc) {
        LiveStatus lv;
        {
            std::lock_guard<std::mutex> lock(g_liveLock);
            lv = g_live;
        }
        if (!RenderControlCenter(lv, CurrentCcMedia(), s, &g_pop.ccHot, g_pop.hover, &img,
                                 242)) {  // Denser: it opens over windows with text.
            return;
        }
        // Where the desktop Control Center sits, which is hidden meanwhile.
        MONITORINFO mi{sizeof(mi)};
        if (GetMonitorInfoW(PrimaryMonitor(), &mi)) {
            const int pad = (int)std::lround(kShadowPad * s);
            POINT pos{mi.rcMonitor.right - (int)std::lround(12 * s) + pad - img.w,
                      mi.rcMonitor.top + (int)std::lround(32 * s) - pad};
            ShowWidgetImage(g_pop.hwnd, img, pos);
            SetGlassOver(kOverPop, pos, s, CcTiles(), kCcU * kCcZoom / 2);
        }
        return;
    } else {
        const float W = g_pop.kind == kPopCal ? 284 : g_pop.kind == kPopNotif ? 340
                        : g_pop.kind == kPopCalc ? 240 : 300;
        const float H = PopLayout(nullptr, W);
        const int pw = (int)std::ceil((W + 2 * P) * s), ph = (int)std::ceil((H + 2 * P) * s);
        const bool nc = g_pop.kind == kPopNotif;
        // The glass of the desktop widgets (they fill at 128), denser for the
        // panels that open over windows with text.
        auto bmp = WGlassCanvas(pw, ph, s, nc ? g_pop.cards : std::vector<RectF>{RectF(P, P, W, H)},
                                nc ? 20 : 14, nc ? 128 : 242, 0, true);
        Graphics g(bmp.get());
        WPaint w = WBegin(&g, s);
        PopLayout(&w, W);
        if (!WidgetToImage(bmp.get(), &img)) {
            return;
        }
        const POINT pos = PopPlace(img.w, img.h);
        ShowWidgetImage(g_pop.hwnd, img, pos);
        SetGlassOver(kOverPop, pos, s,
                     nc ? g_pop.cards : std::vector<RectF>{RectF(P, P, W, H)}, nc ? 20 : 14);
    }
}

int PopHit(LPARAM lp) {
    float x = GET_X_LPARAM(lp) / g_pop.s, y = GET_Y_LPARAM(lp) / g_pop.s;
    if (g_pop.kind == kPopCc) {
        for (int i = (int)g_pop.ccHot.size() - 1; i >= 0; i--) {
            auto const& r = g_pop.ccHot[i].r;
            if (x >= r.X && x < r.X + r.Width && y >= r.Y && y < r.Y + r.Height) {
                return i;
            }
        }
        return -1;
    }
    for (int i = (int)g_pop.items.size() - 1; i >= 0; i--) {
        auto const& r = g_pop.items[i].r;
        if (x >= r.X && x < r.X + r.Width && y >= r.Y && y < r.Y + r.Height) {
            return i;
        }
    }
    return -1;
}

void PopSlide(int idx, LPARAM lp) {
    if (idx < 0 || idx >= (int)g_pop.ccHot.size()) {
        return;
    }
    WHot const& h = g_pop.ccHot[idx];
    float x = GET_X_LPARAM(lp) / g_pop.s, y = GET_Y_LPARAM(lp) / g_pop.s;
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
    PopRender();
    if (g_widgets) {
        UpdateWidgets(g_widgets, false);
    }
}

void RunMenuCommand(UINT cmd, HWND target);

void PopSwitch(int kind) {
    g_pop.kind = kind;
    g_pop.hover = -1;
    g_pop.items.clear();
    g_pop.ccHot.clear();
    g_pop.status.clear();
    g_pop.ask = -1;
    PopForgetPassword();
    KillTimer(g_pop.hwnd, 2);
    KillTimer(g_pop.hwnd, 3);
    g_pop.slide = 1;
    SetCcOpen(kind == kPopCc);
    if (kind == kPopCc) {
        NcMediaWork(g_pop.hwnd, 0);
        SetTimer(g_pop.hwnd, 2, 2000, nullptr);
    }
    if (kind == kPopNotif) {
        g_pop.slide = 0;
        SetTimer(g_pop.hwnd, 3, 15, nullptr);
        NcMediaWork(g_pop.hwnd, 0);
        SetTimer(g_pop.hwnd, 2, 2000, nullptr);
    }
    if (kind == kPopWifi) {
        PopLoadNets(true);
        SetTimer(g_pop.hwnd, 2, 3000, nullptr);
    } else if (kind == kPopBt) {
        PopLoadDevices();
        SetTimer(g_pop.hwnd, 2, 4000, nullptr);
    } else if (kind >= kPopFocus) {
        PanelRead(kind);
        if (kind == kPopShot && g_panel.fromCc) {
            g_panel.shotNote.clear();
        }
        SetTimer(g_pop.hwnd, 2, kind == kPopTimer ? 250 : 2000, nullptr);
    } else if (kind == kPopCal) {
        SYSTEMTIME now;
        GetLocalTime(&now);
        g_pop.calYear = now.wYear;
        g_pop.calMonth = now.wMonth;
    }
    PopRender();
}

void PopCommand(int cmd, int arg) {
    if (PanelCommand(cmd, arg)) {
        return;
    }
    switch (cmd) {
        case kPcWifiToggle:
            QueueLiveCommand(kActWifi);
            g_pop.nets.clear();
            g_pop.ask = -1;
            PopForgetPassword();
            break;
        case kPcBtToggle:
            QueueLiveCommand(kActBluetooth);
            break;
        case kPcNet:
            if (arg >= 0 && arg < (int)g_pop.nets.size()) {
                if (g_pop.nets[arg].connected) {
                    break;  // Already on it.
                }
                if (g_pop.ask == arg) {
                    break;  // Typing the password.
                }
                PopJoin(arg);
            }
            break;
        case kPcJoin:
            PopJoin(arg);
            break;
        case kPcCancel:
            g_pop.ask = -1;
            g_pop.status.clear();
            PopForgetPassword();
            break;
        case kPcWifiSettings:
            ClosePopover();
            OpenSettingsPage(L"wifi", L"ms-settings:network-wifi");
            return;
        case kPcBtSettings:
            ClosePopover();
            OpenSettingsPage(L"bluetooth", L"ms-settings:bluetooth");
            return;
        case kPcBatterySettings:
            ClosePopover();
            OpenSettingsPage(L"battery", L"ms-settings:batterysaver");
            return;
        case kPcDateSettings:
            ClosePopover();
            OpenSettingsPage(L"datetime", L"ms-settings:dateandtime");
            return;
        case kPcCalPrev:
        case kPcCalNext: {
            int m = g_pop.calYear * 12 + (g_pop.calMonth - 1) + (cmd == kPcCalNext ? 1 : -1);
            g_pop.calYear = m / 12;
            g_pop.calMonth = m % 12 + 1;
            break;
        }
        case kPcCalToday: {
            SYSTEMTIME now;
            GetLocalTime(&now);
            g_pop.calYear = now.wYear;
            g_pop.calMonth = now.wMonth;
            break;
        }
        case kPcMediaPrev:
        case kPcMediaToggle:
        case kPcMediaNext:
            NcMediaWork(g_pop.hwnd, cmd - kPcMediaPrev + 1);
            break;
        case kPcOpenCal:
            PopSwitch(kPopCal);
            return;
        case kPcOpenBattery:
            PopSwitch(kPopBattery);
            return;
        case kPcOpenTaskMgr:
            PopSwitch(kPopSys);
            return;
    }
    PopRender();
}

void PopCcAction(int act) {
    if (const int kind = PanelOf(act)) {
        g_panel.fromCc = true;
        PopSwitch(kind);
        return;
    }
    switch (act) {
        case kActWifi:
        case kActBluetooth:
        case kActDarkMode:
        case kActMicMute:
            QueueLiveCommand(act);  // Redrawn when the change lands.
            break;
        case kActBattery:
        case kActSaver:
            PopSwitch(kPopBattery);
            break;
        case kActWifiMenu:
            PopSwitch(kPopWifi);
            break;
        case kActBtMenu:
            PopSwitch(kPopBt);
            break;
        case kActMediaPrev:
        case kActMediaToggle:
        case kActMediaNext:
            MediaButton(g_pop.hwnd, act);
            break;
        case kActCalendar:
            PopSwitch(kPopCal);
            break;
        case kActStage:
            ClosePopover();
            OpenMission();
            break;
    }
}

// The System Settings page (and Windows' own, without it) for a Control Center module.
std::optional<std::pair<PCWSTR, PCWSTR>> CcSettingsPage(int act) {
    switch (act) {
        case kActWifi: case kActWifiMenu: case kActWifiSettings:
            return std::pair{L"wifi", L"ms-settings:network-wifi"};
        case kActBluetooth: case kActBtMenu: case kActBtSettings:
            return std::pair{L"bluetooth", L"ms-settings:bluetooth"};
        case kActDarkMode: return std::pair{L"appearance", L"ms-settings:colors"};
        case kActSaver: case kActBattery: return std::pair{L"battery", L"ms-settings:batterysaver"};
        case kActVolume: case kActOutput: case kActMediaPrev: case kActMediaToggle: case kActMediaNext:
            return std::pair{L"sound", L"ms-settings:sound"};
        case kActMicMute: return std::pair{L"privacy.microphone", L"ms-settings:privacy-microphone"};
        case kActBrightness: case kActMirror: return std::pair{L"displays", L"ms-settings:display"};
        case kActFocus: return std::pair{L"focus", L"ms-settings:quiethours"};
        case kActAirDrop: return std::pair{L"airdrop", L"ms-settings:crossdevice"};
        case kActStage: return std::pair{L"dock", L"ms-settings:multitasking"};
        case kActCalendar: return std::pair{L"datetime", L"ms-settings:dateandtime"};
        case kActEditControls: return std::pair{L"menubar", L"ms-settings:taskbar"};
        default: return std::nullopt;
    }
}

LRESULT CALLBACK PopWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (hwnd != g_pop.hwnd) {
        if (msg == WM_CLOSE) {
            DestroyWindow(hwnd);
            return 0;
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    switch (msg) {
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) {
                // Clicked elsewhere: close, like macOS.
                g_pop.closedKind = g_pop.kind;
                g_pop.closedTick = GetTickCount64();
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
            }
            return 0;
        case WM_CLOSE:
            g_pop.confirmDone = true;
            ClosePopover();
            return 0;
        case WM_TIMER:
            if (wp == 1) {
                g_pop.caret = !g_pop.caret;
                if (g_pop.ask >= 0) {
                    PopRender();
                }
            } else if (wp == 2) {
                if (g_pop.kind == kPopWifi) {
                    PopLoadNets(false);
                } else if (g_pop.kind == kPopBt) {
                    PopLoadDevices();
                } else if (g_pop.kind == kPopNotif || g_pop.kind == kPopCc) {
                    NcMediaWork(hwnd, 0);
                } else {
                    PanelRead(g_pop.kind);
                }
                PopRender();
            } else if (wp == 3) {
                g_pop.slide += 0.08f;
                if (g_pop.slide >= 1) {
                    g_pop.slide = 1;
                    KillTimer(hwnd, 3);
                }
                PopRender();
            }
            return 0;
        case kWmPopMedia:
            PopRender();
            return 0;
        case WM_MOUSEMOVE: {
            if (g_pop.drag >= 0) {
                PopSlide(g_pop.drag, lp);
                return 0;
            }
            int h = PopHit(lp);
            if (h != g_pop.hover) {
                g_pop.hover = h;
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                PopRender();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (g_pop.hover != -1) {
                g_pop.hover = -1;
                PopRender();
            }
            return 0;
        case WM_LBUTTONDOWN: {
            int h = PopHit(lp);
            g_pop.pressed = h;
            if (g_pop.kind == kPopCc && h >= 0) {
                int act = g_pop.ccHot[h].action;
                if (act == kActVolume || act == kActBrightness) {
                    g_pop.drag = h;
                    g_pop.pressed = -1;
                    SetCapture(hwnd);
                    PopSlide(h, lp);
                }
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (g_pop.drag >= 0) {
                PopSlide(g_pop.drag, lp);
                g_pop.drag = -1;
                ReleaseCapture();
                return 0;
            }
            int h = PopHit(lp);
            int pressed = g_pop.pressed;
            g_pop.pressed = -1;
            if (h < 0 || h != pressed) {
                return 0;
            }
            if (g_pop.kind == kPopConfirm) {
                g_pop.confirmOk = h == 0;
                g_pop.confirmDone = true;
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
                return 0;
            }
            if (g_pop.kind == kPopMenu) {
                const int cmd = h < (int)g_pop.items.size() ? g_pop.items[h].cmd : 0;
                HWND target = g_pop.menuTarget;
                ClosePopover();
                if (cmd != 0) {
                    // The popup had the focus; the command goes to the app.
                    HWND back = target ? target : FindWindowW(L"Progman", nullptr);
                    if (back) {
                        SetForegroundWindow(back);
                        Sleep(40);
                    }
                    DiagLog(L"Menu bar: command %d", cmd);
                    RunMenuCommand((UINT)cmd, target);
                }
            } else if (g_pop.kind == kPopCc) {
                PopCcAction(g_pop.ccHot[h].action);
            } else if (h < (int)g_pop.items.size()) {
                PopItem it = g_pop.items[h];
                PopCommand(it.cmd, it.arg);
            }
            return 0;
        }
        case WM_RBUTTONUP: {
            const int h = g_pop.kind == kPopCc ? PopHit(lp) : -1;
            if (h >= 0 && h < (int)g_pop.ccHot.size()) {
                if (const auto page = CcSettingsPage(g_pop.ccHot[h].action)) {
                    ClosePopover();
                    OpenSettingsPage(page->first, page->second);
                }
            }
            return 0;
        }
        case WM_CAPTURECHANGED:
            g_pop.drag = -1;
            return 0;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) {
                if (g_pop.ask >= 0) {
                    PopCommand(kPcCancel, 0);
                } else {
                    ClosePopover();
                }
                return 0;
            }
            if (wp == VK_RETURN && g_pop.ask >= 0) {
                PopCommand(kPcJoin, g_pop.ask);
                return 0;
            }
            break;
        case WM_CHAR:
            if (g_pop.kind == kPopCalc) {
                const wchar_t c = wp == 13 ? L'=' : wp == 8 ? L'<' : wp == L',' ? L'.'
                                  : wp == L'c' ? L'C' : (wchar_t)wp;
                if (wcschr(L"0123456789.+-*/%=<C", c) && c) {
                    PopCommand(kPaCalc, c);
                }
                return 0;
            }
            if (g_pop.ask < 0) {
                return 0;
            }
            if (wp == 8) {
                if (!g_pop.pass.empty()) {
                    g_pop.pass.pop_back();
                }
            } else if (wp == 0x16) {  // Ctrl+V.
                if (OpenClipboard(hwnd)) {
                    if (HANDLE hc = GetClipboardData(CF_UNICODETEXT)) {
                        if (auto* t = (PCWSTR)GlobalLock(hc)) {
                            for (const wchar_t* c = t; *c >= 32 && g_pop.pass.size() < 63; c++) {
                                g_pop.pass += *c;
                            }
                            GlobalUnlock(hc);
                        }
                    }
                    CloseClipboard();
                }
            } else if (wp >= 32 && wp != 127 && g_pop.pass.size() < 63) {
                g_pop.pass += (wchar_t)wp;
            }
            g_pop.caret = true;
            g_pop.status.clear();
            PopRender();
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                SetCursor(LoadCursorW(nullptr, g_pop.hover >= 0 ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// Without activate it doesn't take the focus from what the user is doing.
void OpenPopover(int kind, bool activate) {
    if (g_pop.hwnd) {
        int was = g_pop.kind;
        ClosePopover();
        if (was == kind) {
            return;  // A second click on the same item closes it.
        }
    } else if (g_pop.closedKind == kind && GetTickCount64() - g_pop.closedTick < 400) {
        g_pop.closedKind = kPopNone;  // This click just closed it.
        return;
    }
    CloseSpotlight();
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(PrimaryMonitor(), &mi)) {
        return;
    }
    g_pop.s = PrimaryDpi() / 96.0f;
    g_panel.fromCc = false;
    GetCursorPos(&g_pop.anchor);
    if (!activate) {
        g_pop.anchor = {mi.rcMonitor.right, mi.rcMonitor.top};  // The top right corner.
    }
    g_pop.underBar = g_pop.anchor.y < mi.rcMonitor.top + (int)std::lround(40 * g_pop.s);
    g_pop.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kPopClass,
                                 L"Menu", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, g_hInst,
                                 nullptr);
    if (!g_pop.hwnd) {
        return;
    }
    g_pop.joining.clear();
    g_pop.madeProfile.clear();
    PopSwitch(kind);
    if (activate) {
        SetForegroundWindow(g_pop.hwnd);
        SetFocus(g_pop.hwnd);
    }
    SetTimer(g_pop.hwnd, 1, 530, nullptr);
}

// A menu bar menu, in the same glass as the widgets (Windows' own popup menu
// can't be coloured). The rows were filled in by ShowMenuBarMenu.
void OpenMenuPopover() {
    if (g_pop.hwnd) {
        ClosePopover();
    }
    CloseSpotlight();
    g_pop.s = PrimaryDpi() / 96.0f;
    g_pop.kind = kPopMenu;
    g_pop.hover = -1;
    g_pop.items.clear();
    g_pop.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kPopClass,
                                 L"Menu", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, g_hInst,
                                 nullptr);
    if (!g_pop.hwnd) {
        return;
    }
    PopRender();
    SetForegroundWindow(g_pop.hwnd);
    SetFocus(g_pop.hwnd);
}

// The power question in the widget glass, with a small modal loop.
void OpenConfirmPopover(PCWSTR text) {
    if (g_pop.hwnd) {
        ClosePopover();
    }
    CloseSpotlight();
    g_pop.s = PrimaryDpi() / 96.0f;
    g_pop.kind = kPopConfirm;
    g_pop.hover = -1;
    g_pop.items.clear();
    g_pop.confirmText = text ? text : L"";
    g_pop.confirmOk = false;
    g_pop.confirmDone = false;
    g_pop.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kPopClass,
                                 L"Confirm", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                                 g_hInst, nullptr);
    if (!g_pop.hwnd) {
        return;
    }
    PopRender();
    SetForegroundWindow(g_pop.hwnd);
    SetFocus(g_pop.hwnd);
}

void RunWidgetAction(int act) {
    DiagLog(L"Widgets: action %d", act);
    if (const int kind = PanelOf(act)) {
        OpenPopover(kind);
        return;
    }
    switch (act) {
        case kActWifi:
        case kActBluetooth:
        case kActDarkMode:
        case kActMicMute:
            QueueLiveCommand(act);
            break;
        case kActSaver:
        case kActBattery:
            OpenPopover(kPopBattery);
            break;
        case kActWifiMenu:
            OpenPopover(kPopWifi);
            break;
        case kActNotif:
            OpenPopover(kPopNotif);
            break;
        case kActBtMenu:
            OpenPopover(kPopBt);
            break;
        case kActCalendar:
            OpenPopover(kPopCal);
            break;
        case kActQuick:
            OpenPopover(kPopCc);
            break;
        case kActWidgetsToggle:
            g_widgetsShown = !g_widgetsShown;
            SaveWidgetPrefs();
            if (g_widgets) {
                UpdateWidgets(g_widgets, true);
            }
            break;
        case kActStart:
            PressKeys({VK_LWIN});
            break;
        case kActPowerMenu:
            PressKeys({VK_LWIN, 'X'});
            break;
        case kActSearchVoice:
            OpenSpotlight();
            SpotStartVoice();
            break;
        case kActSearch:
            OpenSpotlight();
            break;
        case kActWifiSettings:
            OpenSettingsPage(L"wifi", L"ms-settings:network-wifi");
            break;
        case kActBtSettings:
            OpenSettingsPage(L"bluetooth", L"ms-settings:bluetooth");
            break;
        case kActUpdate: {
            LiveStatus lv;
            {
                std::lock_guard<std::mutex> lock(g_liveLock);
                lv = g_live;
            }
            // One click: check, download and install now (Settings shows
            // the progress). With a restart waiting, open the page to restart.
            OpenTarget(lv.reboot ? L"ms-settings:windowsupdate"
                                 : L"ms-settings:windowsupdate-action");
            g_updNextCheck = GetTickCount64() + 90 * 1000;
            break;
        }
        case kActLang:
            PressKeys({VK_LWIN, VK_SPACE});
            break;
        case kActStage:
            OpenMission();
            break;
        case kActMediaPrev:
        case kActMediaToggle:
        case kActMediaNext:
            MediaButton(IsWindow(g_pop.hwnd) ? g_pop.hwnd : nullptr, act);
            break;
        case kActPrivacy: {
            bool cam;
            {
                std::lock_guard<std::mutex> lock(g_liveLock);
                cam = g_live.cam;
            }
            OpenSettingsPage(cam ? L"privacy.webcam" : L"privacy.microphone",
                             cam ? L"ms-settings:privacy-webcam" : L"ms-settings:privacy-microphone");
            break;
        }
    }
}

// Menu bar menus. Commands go to the app in use with the standard Windows
// shortcuts, or open Windows features.
enum MenuCmd : UINT {
    kCmdNone = 0,
    kCmdAbout,
    kCmdStartMenu,
    kCmdLaunchpad,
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
    kCmdEmptyTrash,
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
    kCmdRecent,
    kCmdRecentClear,
    kCmdHideOthers,
    kCmdShowHidden,
    kCmdNewFolder,
    kCmdGetInfo,
    kCmdToTrash,
    kCmdAsIcons,
    kCmdAsList,
    kCmdGoBack,
    kCmdGoRecents,
    kCmdGoApps,
    kCmdGoPictures,
    kCmdNewItem,
    kCmdView1,  // Ctrl+1 to Ctrl+4 in our own apps.
    kCmdView2,
    kCmdView3,
    kCmdView4,
    kCmdTileFirst = 100,    // + index in kTiles
    kCmdRecentFirst = 200,  // + index in g_recentMenu
};

struct TileCmd {
    PCWSTR name;
    int x, y, w, h;
};
const TileCmd kTiles[] = {
    {L"Fill", 0, 0, 2, 2},       {L"Center", 0, 0, 0, 0},      {L"", 0, 0, 0, 0},
    {L"Left", 0, 0, 1, 2},       {L"Right", 1, 0, 1, 2},       {L"Top", 0, 0, 2, 1},
    {L"Bottom", 0, 1, 2, 1},     {L"", 0, 0, 0, 0},            {L"Top Left", 0, 0, 1, 1},
    {L"Top Right", 1, 0, 1, 1},  {L"Bottom Left", 0, 1, 1, 1}, {L"Bottom Right", 1, 1, 1, 1},
};
[[clang::no_destroy]] std::vector<std::wstring> g_recentMenu;

// The four views of one of our own apps; null when it has none.
PCWSTR const* OwnViews(std::wstring const& app) {
    static const PCWSTR kCalc[] = {L"Basic", L"Scientific", L"Programmer", L"Convert"};
    static const PCWSTR kCal[] = {L"by Day", L"by Week", L"by Month", L"by Year"};
    static const PCWSTR kClock[] = {L"World Clock", L"Alarms", L"Stopwatch", L"Timers"};
    static const PCWSTR kAct[] = {L"CPU", L"Memory", L"Disk", L"Network"};
    return app == L"Calculator"         ? kCalc
           : app == L"Calendar"         ? kCal
           : app == L"Clock"            ? kClock
           : app == L"Activity Monitor" ? kAct
                                        : nullptr;
}

void AddTileRows() {
    for (int i = 0; i < (int)ARRAYSIZE(kTiles); i++) {
        const bool sep = !kTiles[i].name[0];
        g_pop.menuRows.push_back({kTiles[i].name, sep ? 0 : (int)kCmdTileFirst + i, true, sep});
    }
}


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
    OpenConfirmPopover(text);
    if (!g_pop.hwnd) {
        return MessageBoxW(nullptr, text, L"macOS Tahoe Desktop",
                           MB_OKCANCEL | MB_ICONQUESTION | MB_TOPMOST | MB_SETFOREGROUND) == IDOK;
    }
    MSG msg;
    while (!g_pop.confirmDone && g_pop.hwnd) {
        if (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                PostQuitMessage((int)msg.wParam);  // The mod is stopping.
                g_pop.confirmOk = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        } else {
            Sleep(10);
        }
    }
    const bool ok = g_pop.confirmOk;
    ClosePopover();
    return ok;
}

void RunMenuCommand(UINT cmd, HWND target) {
    if (cmd >= kCmdRecentFirst && cmd - kCmdRecentFirst < g_recentMenu.size()) {
        OpenTarget(g_recentMenu[cmd - kCmdRecentFirst].c_str());
        return;
    }
    if (cmd >= kCmdTileFirst && cmd - kCmdTileFirst < ARRAYSIZE(kTiles)) {
        TileCmd const& t = kTiles[cmd - kCmdTileFirst];
        TileWindow(target, t.x, t.y, t.w, t.h);
        return;
    }
    switch (cmd) {
        case kCmdRecent: {
            // In the place of the Apple menu, which has just closed.
            g_recentMenu = RecentFiles(12);
            g_pop.menuRows.clear();
            for (size_t i = 0; i < g_recentMenu.size(); i++) {
                std::wstring n = g_recentMenu[i].substr(g_recentMenu[i].find_last_of(L'\\') + 1);
                n = n.substr(0, n.size() - 4);
                if (n.size() > 42) {
                    n = n.substr(0, 40) + L"\u2026";
                }
                g_pop.menuRows.push_back({n, (int)(kCmdRecentFirst + i), true, false});
            }
            if (g_recentMenu.empty()) {
                g_pop.menuRows.push_back({L"No Recent Items", 0, false, false});
            } else {
                g_pop.menuRows.push_back({L"", 0, true, true});
                g_pop.menuRows.push_back({L"Clear Menu", kCmdRecentClear, true, false});
            }
            OpenMenuPopover();
            break;
        }
        case kCmdRecentClear:
            SHAddToRecentDocs(SHARD_PIDL, nullptr);
            break;
        case kCmdHideOthers:
            PressKeys({VK_LWIN, VK_HOME});
            break;
        case kCmdShowHidden:
            PressKeys({VK_LWIN, VK_SHIFT, 'M'});
            break;
        case kCmdNewItem:
            PressKeys({VK_CONTROL, 'N'});
            break;
        case kCmdView1:
        case kCmdView2:
        case kCmdView3:
        case kCmdView4:
            PressKeys({VK_CONTROL, (WORD)('1' + (cmd - kCmdView1))});
            break;
        case kCmdNewFolder:
            PressKeys({VK_CONTROL, VK_SHIFT, 'N'});
            break;
        case kCmdGetInfo:
            PressKeys({VK_CONTROL, 'I'});
            break;
        case kCmdToTrash:
            PressKeys({VK_DELETE});
            break;
        case kCmdAsIcons:
            PressKeys({VK_CONTROL, '1'});
            break;
        case kCmdAsList:
            PressKeys({VK_CONTROL, '2'});
            break;
        case kCmdGoBack:
            PressKeys({VK_BACK});
            break;
        case kCmdGoRecents:
            OpenFinder(L"recents", L"shell:Recent");
            break;
        case kCmdGoApps:
            OpenFinder(L"apps", L"shell:AppsFolder");
            break;
        case kCmdGoPictures:
            OpenFinder(KnownDir(FOLDERID_Pictures).c_str(), L"shell:My Pictures");
            break;
        case kCmdAbout:
            OpenSettingsPage(L"about", L"ms-settings:about");
            break;
        case kCmdStartMenu:
            PressKeys({VK_LWIN});
            break;
        case kCmdLaunchpad:
            OpenLaunchpad();
            break;
        case kCmdSettings:
            OpenSettingsPage(L"general", L"ms-settings:");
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
            if (ConfirmPower(Tr(L"Restart the computer now?", L"Mulai ulang laptop sekarang?"))) {
                ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/r /t 0", nullptr, SW_HIDE);
            }
            break;
        case kCmdShutDown:
            if (ConfirmPower(Tr(L"Shut down the computer now?", L"Matikan laptop sekarang?"))) {
                ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/s /t 0", nullptr, SW_HIDE);
            }
            break;
        case kCmdLock:
            LockWorkStation();
            break;
        case kCmdLogOut:
            if (ConfirmPower(Tr(L"Sign out now? Unsaved work in open apps may be lost.",
                                L"Keluar sekarang? Pekerjaan yang belum disimpan bisa hilang."))) {
                ExitWindowsEx(EWX_LOGOFF, SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_FLAG_PLANNED);
            }
            break;
        case kCmdExplorer:
            OpenFinder(L"recents", L"explorer.exe");
            break;
        case kCmdRecycleBin:
            OpenFinder(L"trash", L"shell:RecycleBinFolder");
            break;
        case kCmdEmptyTrash:
            // Windows asks to confirm, like the Finder does.
            SHEmptyRecycleBinW(nullptr, nullptr, 0);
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
            OpenFinder(KnownDir(FOLDERID_Desktop).c_str(), L"shell:Desktop");
            break;
        case kCmdGoDocuments:
            OpenFinder(KnownDir(FOLDERID_Documents).c_str(), L"shell:Personal");
            break;
        case kCmdGoDownloads:
            OpenFinder(KnownDir(FOLDERID_Downloads).c_str(), L"shell:Downloads");
            break;
        case kCmdGoHome:
            OpenFinder(KnownDir(FOLDERID_Profile).c_str(), L"shell:Profile");
            break;
        case kCmdGoThisPC:
            OpenFinder(L"pc", L"shell:MyComputerFolder");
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
            OpenSpotlight();
            break;
        case kCmdWindowsHelp:
            OpenTarget(L"https://support.microsoft.com/windows");
            break;
    }
}

// The user's name as Windows shows it.
std::wstring const& UserShown() {
    static const std::wstring name = [] {
        WCHAR b[256] = L"";
        ULONG n = ARRAYSIZE(b);
        using Get = BOOLEAN(WINAPI*)(int, LPWSTR, PULONG);
        HMODULE dll = LoadLibraryExW(L"secur32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        auto get = dll ? (Get)GetProcAddress(dll, "GetUserNameExW") : nullptr;
        if (!get || !get(3, b, &n) || !b[0]) {  // 3: the display name
            DWORD m = ARRAYSIZE(b);
            if (!GetUserNameW(b, &m)) {
                b[0] = 0;
            }
        }
        return std::wstring(b);
    }();
    return name;
}

// Opens a menu bar menu under its title (r: the title's spot, in DIPs).
void ShowMenuBarMenu(WidgetsState* ws, HWND bar, int act, Gdiplus::RectF r) {
    const bool desk = g_menuOnDesktop || !IsWindow(g_menuTarget);
    HWND target = desk ? nullptr : g_menuTarget;
    const std::wstring app = g_menuApp;
    // Our own apps have the menus they have on a Mac.
    const bool own = target && GetPropW(target, L"MacamMacApp");
    const bool finder = own && app == L"Finder";
    g_pop.menuRows.clear();
    auto add = [&](UINT id, std::wstring const& text, bool enabled = true) {
        g_pop.menuRows.push_back({text, (int)id, enabled, false});
    };
    auto sep = [&] { g_pop.menuRows.push_back({L"", 0, true, true}); };
    switch (act) {
        case kActMenuApple:
            add(kCmdAbout, L"About This PC");
            sep();
            add(kCmdSettings, L"System Settings...");
            add(kCmdStore, L"App Store...");
            sep();
            add(kCmdRecent, L"Recent Items\t\u203A");
            sep();
            add(kCmdForceQuit, L"Force Quit...\tCtrl+Shift+Esc");
            sep();
            add(kCmdSleep, L"Sleep");
            add(kCmdRestart, L"Restart...");
            add(kCmdShutDown, L"Shut Down...");
            sep();
            add(kCmdLock, L"Lock Screen\tWin+L");
            add(kCmdLogOut, L"Log Out " + UserShown() + L"...");
            break;
        case kActMenuApp:
            if (desk) {
                add(kCmdSettings, L"Settings...");
                sep();
                add(kCmdEmptyTrash, L"Empty Trash...");
                sep();
                add(kCmdShowHidden, L"Show All\tShift+Win+M");
            } else {
                if (finder) {
                    add(kCmdSettings, L"Settings...");
                    add(kCmdEmptyTrash, L"Empty Trash...");
                    sep();
                }
                add(kCmdHideApp, L"Hide " + app);
                add(kCmdHideOthers, L"Hide Others\tWin+Home");
                add(kCmdShowHidden, L"Show All\tShift+Win+M");
                sep();
                add(kCmdQuitApp, L"Quit " + app + L"\tAlt+F4");
            }
            break;
        case kActMenuFile:
            if (desk) {
                add(kCmdExplorer, L"New Finder Window");
                add(kCmdRecycleBin, L"Open Trash");
            } else if (finder) {
                add(kCmdNewFolder, L"New Folder\tCtrl+Shift+N");
                sep();
                add(kCmdGetInfo, L"Get Info\tCtrl+I");
                add(kCmdToTrash, L"Move to Trash\tDel");
                sep();
                add(kCmdFind, L"Find\tCtrl+F");
                add(kCmdClose, L"Close Window\tCtrl+W");
            } else if (own) {
                if (PCWSTR n = app == L"Notes"       ? L"New Note\tCtrl+N"
                               : app == L"Reminders" ? L"New Reminder\tCtrl+N"
                               : app == L"Calendar"  ? L"New Event\tCtrl+N"
                               : app == L"Clock"     ? L"New\tCtrl+N"
                                                     : nullptr) {
                    add(kCmdNewItem, n);
                    sep();
                }
                add(kCmdClose, L"Close\tCtrl+W");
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
            if (finder) {
                add(kCmdAsIcons, L"as Icons\tCtrl+1");
                add(kCmdAsList, L"as List\tCtrl+2");
                sep();
                add(kCmdReload, L"Refresh\tF5");
                break;
            }
            if (PCWSTR const* v = own ? OwnViews(app) : nullptr) {
                for (int i = 0; i < 4; i++) {
                    add(kCmdView1 + i, std::wstring(v[i]) + L"\tCtrl+" + std::to_wstring(i + 1));
                }
                break;
            }
            add(kCmdZoomIn, L"Zoom In\tCtrl++", !desk);
            add(kCmdZoomOut, L"Zoom Out\tCtrl+-", !desk);
            add(kCmdActualSize, L"Actual Size\tCtrl+0", !desk);
            sep();
            add(kCmdReload, L"Reload\tF5");
            add(kCmdFullScreen, L"Enter Full Screen\tF11", !desk);
            break;
        case kActMenuGo:
            if (finder) {
                add(kCmdGoBack, L"Back\tBackspace");
                sep();
            }
            add(kCmdGoRecents, L"Recents");
            add(kCmdGoApps, L"Applications");
            add(kCmdGoDesktop, L"Desktop");
            add(kCmdGoDocuments, L"Documents");
            add(kCmdGoDownloads, L"Downloads");
            add(kCmdGoPictures, L"Images");
            add(kCmdGoHome, L"Home");
            add(kCmdGoThisPC, L"This PC");
            sep();
            add(kCmdLaunchpad, L"Launchpad");
            add(kCmdRecycleBin, L"Trash");
            break;
        case kActMenuWindow:
            add(kCmdMinimize, L"Minimize", !desk);
            add(kCmdZoom, L"Zoom", !desk);
            sep();
            if (!desk) {
                AddTileRows();
                sep();
            }
            add(kCmdShowAll, L"Mission Control\tWin+Tab");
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
    g_pop.menuTarget = target;
    g_pop.menuX = pt.x;
    g_pop.menuY = pt.y;
    // The pointer left during the menu: drop the stale highlight.
    ws->hover[2] = -1;
    UpdateWidgets(ws, false);
    OpenMenuPopover();
}

int WidgetIndex(WidgetsState* ws, HWND hwnd) {
    return hwnd == ws->left     ? 0
           : hwnd == ws->right  ? 1
           : hwnd == ws->top    ? 2
           : hwnd == ws->center ? 3
           : hwnd == ws->face   ? 4
                                : -1;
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
                if (ws->movingWidget) {
                    SetCursor(LoadCursorW(nullptr, IDC_SIZEALL));
                    return TRUE;
                }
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
                // Hold on a widget and move: it follows the pointer and its
                // place is kept for the next start.
                if (ws->pressWidget && IsDesktopWidget(wi) &&
                    (GetKeyState(VK_LBUTTON) & 0x8000)) {
                    POINT cur;
                    GetCursorPos(&cur);
                    if (!ws->movingWidget &&
                        std::abs(cur.x - ws->dragCursor.x) + std::abs(cur.y - ws->dragCursor.y) > 12 * ws->s) {
                        ws->movingWidget = true;
                        ws->dragMoved = true;
                        ws->drag = -1;
                        ws->pressed = -1;  // Moved: not a click on what's under it.
                        ws->panelDown[wi] = -1;
                    }
                    MONITORINFO mi{sizeof(mi)};
                    if (ws->movingWidget && GetMonitorInfoW(PrimaryMonitor(), &mi)) {
                        const int w = ws->base[wi].w, h = ws->base[wi].h;
                        const POINT home = WidgetHome(wi, mi.rcMonitor, ws->s, w, h);
                        const POINT pos = WidgetPlace(
                            wi, mi.rcMonitor, ws->s, w, h,
                            ws->dragOffX + (cur.x - ws->dragCursor.x) / ws->s,
                            ws->dragOffY + (cur.y - ws->dragCursor.y) / ws->s);
                        g_widgetOffX[wi] = (pos.x - home.x) / ws->s;
                        g_widgetOffY[wi] = (pos.y - home.y) / ws->s;
                        ws->basePos[wi] = pos;
                        ShowWidgetImage(hwnd, ws->base[wi], pos, true);
                        return 0;
                    }
                }
                if (ws->drag >= 0 && ws->dragWnd == wi) {
                    WidgetSlide(ws, wi, ws->drag, lp);
                    return 0;
                }
                int h = WidgetHitTest(ws, wi, lp);
                int ph = PanelHitTest(ws, wi, lp);
                if (h != ws->hover[wi] || ph != ws->panelHover[wi]) {
                    bool redraw = h != ws->hover[wi];
                    ws->hover[wi] = h;
                    ws->panelHover[wi] = ph;
                    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                    TrackMouseEvent(&tme);
                    if (redraw) {
                        UpdateWidgets(ws, false);
                    }
                    JellyTargets(ws, wi, -1);
                }
            }
            return 0;
        case WM_MOUSELEAVE:
            if (ws && wi >= 0 && (ws->hover[wi] != -1 || ws->panelHover[wi] != -1 ||
                                  ws->panelDown[wi] != -1)) {
                bool redraw = ws->hover[wi] != -1;
                ws->hover[wi] = -1;
                ws->panelHover[wi] = -1;
                ws->panelDown[wi] = -1;
                if (redraw) {
                    UpdateWidgets(ws, false);
                }
                JellyTargets(ws, wi, -1);
            }
            return 0;
        case WM_LBUTTONDOWN:
            if (ws && wi >= 0) {
                ws->pressWidget = IsDesktopWidget(wi);
                ws->dragMoved = false;
                GetCursorPos(&ws->dragCursor);
                if (IsDesktopWidget(wi)) {
                    ws->dragOffX = g_widgetOffX[wi];
                    ws->dragOffY = g_widgetOffY[wi];
                    SetCapture(hwnd);  // Fast moves leave the window at once.
                }
                ws->panelDown[wi] = PanelHitTest(ws, wi, lp);
                if (ws->panelDown[wi] >= 0) {
                    JellyTargets(ws, wi, -1);
                }
                int h = WidgetHitTest(ws, wi, lp);
                if (h >= 0) {
                    int act = ws->hot[wi][h].action;
                    if (act == kActVolume || act == kActBrightness) {
                        ws->drag = h;
                        ws->dragWnd = wi;
                        ws->pressWidget = false;  // The slider moves, not the widget.
                        SetCapture(hwnd);
                        WidgetSlide(ws, wi, h, lp);
                    } else {
                        ws->pressed = h;
                        ws->pressedWnd = wi;
                        JellyTargets(ws, wi, h);
                    }
                }
            }
            return 0;
        case kWmTileMenu: {
            POINT pt;
            GetCursorPos(&pt);
            g_pop.menuRows.clear();
            AddTileRows();
            g_pop.menuTarget = (HWND)wp;
            g_pop.menuX = pt.x;
            g_pop.menuY = pt.y + 6;
            OpenMenuPopover();
            return 0;
        }
        case WM_RBUTTONUP:
            // Right click on the Apple logo: what the Start button gave.
            if (ws && wi == 2) {
                const int h = WidgetHitTest(ws, wi, lp);
                if (h >= 0 && ws->hot[wi][h].action == kActMenuApple) {
                    PressKeys({VK_LWIN, 'X'});
                }
            }
            // Right click on a widget or status icon: its page in System Settings.
            if (ws && wi >= 0) {
                const int h = WidgetHitTest(ws, wi, lp);
                if (h >= 0) {
                    if (const auto page = CcSettingsPage(ws->hot[wi][h].action)) {
                        OpenSettingsPage(page->first, page->second);
                    }
                }
            }
            return 0;
        case WM_LBUTTONUP:
            if (ws && ws->movingWidget) {
                ws->movingWidget = false;
                ws->pressWidget = false;
                ws->dragMoved = false;
                ReleaseCapture();
                SaveWidgetPrefs();
                JellyTargets(ws, wi, -1);
                return 0;
            }
            if (ws && IsDesktopWidget(wi) && ws->drag < 0 && GetCapture() == hwnd) {
                ReleaseCapture();
            }
            if (ws) {
                ws->pressWidget = false;
                ws->dragMoved = false;
            }
            if (ws && wi >= 0 && ws->panelDown[wi] >= 0) {
                ws->panelDown[wi] = -1;
                JellyTargets(ws, wi, -1);
            }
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
                    JellyTargets(ws, wi, -1);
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
                if (ws->movingWidget) {
                    ws->movingWidget = false;
                    SaveWidgetPrefs();  // Cut short (another window came up): keep it.
                }
                ws->drag = -1;
                ws->pressWidget = false;
            }
            return 0;
        case kWmWidgetRefresh:
            if (ws) {
                UpdateWidgets(ws, false);
            }
            if (g_pop.hwnd) {
                if (g_pop.kind == kPopBt) {
                    PopLoadDevices();
                }
                PopRender();
            }
            return 0;
        case kWmWidgetFallback:
            RunWidgetAction((int)wp);
            return 0;
        case WM_TIMER:
            if (ws && wi >= 0 && wp == kJellyTimerId) {
                JellyStep(ws, wi);
                return 0;
            }
            break;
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

void ApplyExplorerGlass(HWND h);

void CALLBACK MenuBarForegroundProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject,
                                    LONG, DWORD, DWORD) {
    ApplyExplorerGlass(hwnd);
    if (idObject != OBJID_WINDOW || !g_widgets) {
        return;
    }
    KeepBelowMenuBar(g_widgets, hwnd);
    if (event == EVENT_SYSTEM_FOREGROUND && UpdateActiveApp(hwnd)) {
        UpdateWidgets(g_widgets, false);
    }
}

const UINT kWmSwitch = WM_APP + 80, kWmQuickLook = WM_APP + 81;
void SwCommand(int cmd);
void QlAsk(HWND top);
HWND FilesInFront();
extern std::atomic<bool> g_qlShown;

void TouchGesture(int g) {
    QUERY_USER_NOTIFICATION_STATE qs = QUNS_ACCEPTS_NOTIFICATIONS;
    SHQueryUserNotificationState(&qs);
    if (g_lock.hwnd || qs == QUNS_RUNNING_D3D_FULL_SCREEN || qs == QUNS_PRESENTATION_MODE) {
        return;
    }
    if (g == kTouchPinch) {
        if (!g_over.hwnd) {
            OpenLaunchpad();
        }
    } else if (g == kTouchSpread) {
        if (g_over.hwnd) {
            CloseOverlay();
        } else {
            PressKeys({VK_LWIN, 'D'});
        }
    } else if (g_s.quickLook && !g_qlShown) {
        // Only on the file list itself, not on the title bar or a scroll bar.
        POINT p;
        WCHAR cls[64] = L"";
        const HWND top = FilesInFront();
        if (top && GetCursorPos(&p) &&
            GetClassNameW(WindowFromPoint(p), cls, ARRAYSIZE(cls)) &&
            !wcscmp(cls, L"DirectUIHWND")) {
            QlAsk(top);
        }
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
        case kWmSwitch:
            SwCommand((int)wp);
            return 0;
        case kWmQuickLook:
            QlAsk((HWND)wp);
            return 0;
        case WM_INPUT:
            LpRawInput((HRAWINPUT)lp);
            break;
        case kWmTouch:
            TouchGesture((int)wp);
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            g_clockWnd = nullptr;
            if (g_touchWnd.exchange(nullptr)) {
                RAWINPUTDEVICE r{0x0D, 0x05, RIDEV_REMOVE, nullptr};
                RegisterRawInputDevices(&r, 1, sizeof(r));
            }
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

////////////////////////////////////////////////////////////////////////////////
// Notch: a black notch joined to the top edge of the screen, like the camera
// notch on a MacBook and the notch apps for it. Small and quiet when closed
// (it widens for a live activity: music, charging, the timer); pointed at, it
// springs open into a panel with Now Playing (cover, progress, controls), the
// date, the battery and one-click system buttons.

const float kNotchW = 120, kNotchH = 28, kNotchWideW = 196;
const float kNotchOpenW = 500, kNotchOpenH = 126;
const float kNotchGap = 0;  // Joined to the top edge.
const UINT_PTR kNotchAnimTimer = 1, kNotchMediaTimer = 2, kNotchBarsTimer = 3, kNotchShotTimer = 4;
const ULONGLONG kNotchTimerMs = 5 * 60 * 1000;

enum NotchAct {
    kNaNone = 0,
    kNaCalendar,
    kNaPrev,
    kNaToggle,
    kNaNext,
    kNaShot,
    kNaCamera,
    kNaClipboard,
    kNaSpotify,
    kNaUpdate,
    kNaLang,
    kNaPrivacy,
    kNaShelfClear,
    kNaPage0,
    kNaPage1,
    kNaPage2,
    kNaMirror,
    kNaPin,
    kNaShare,
    kNaShelf = 100,  // + item index.
};

// The shelf: files dropped on the notch, kept (as links to where they are)
// until dragged out again, like the shelf of the Mac notch apps.
struct ShelfItem {
    std::wstring path, name;
    std::shared_ptr<Gdiplus::Bitmap> icon;
};
[[clang::no_destroy]] std::vector<ShelfItem> g_shelf;
const float kShelfH = 66;
const size_t kShelfMax = 24;

// Notifications shown in the notch. Windows keeps every toast in its
// notification database (wpndatabase.db, SQLite): a worker reads the new ones
// with the system's winsqlite3.dll, and the Windows banner window (a core
// window of ShellExperienceHost titled "New notification") is moved off the
// screen while the notch shows them. Parts of this (the banner window titles
// and process check, the off-screen position, the database queries) come from
// the "Compact Notifications" mod by Wheatlay (GPL-3.0).
struct NotifItem {
    std::wstring aumid, title, body, pic;  // pic: the sender's picture (local file).
    bool silent = false;                   // The toast asks for no sound.
};
std::mutex g_notifLock;
std::deque<NotifItem> g_notifQ;
std::atomic<HWND> g_notifWnd{nullptr};
std::atomic<bool> g_notifDbOk{false};
std::atomic<bool> g_notifRing{false};  // A new toast wants the sound.
HANDLE g_notifStop = nullptr, g_notifThread = nullptr;
HWINEVENTHOOK g_notifHook = nullptr;
const float kNotifW = 380, kNotifH = 88;
const UINT kWmNotif = WM_APP + 79;

struct NotchState {
    HWND hwnd = nullptr;
    float t = 0, v = 0;  // 0 closed .. 1 open, with a spring.
    float wide = 0;      // Closed notch widened for a live activity (0..1).
    float nf = 0;        // Closed notch grown into a notification (0..1).
    ULONGLONG nfUntil = 0;
    NotifItem nfItem;
    std::wstring nfApp;
    std::shared_ptr<HdIcon> nfIcon;
    std::shared_ptr<Gdiplus::Bitmap> nfPic;
    bool open = false;
    bool animating = false;
    bool idleOpen = false;  // Open and still: slow pointer checks only.
    ULONGLONG tick = 0, outSince = 0;
    int hover = -1, pressed = -1;
    std::vector<WHot> hot;
    int phase = 0;  // Level bars.
    ULONGLONG timerEnd = 0;     // Countdown running until this tick.
    ULONGLONG doneUntil = 0;    // "Done" shown until this tick.
    ULONGLONG updBusyUntil = 0; // Update check started: busy until.
    ULONGLONG chargeUntil = 0;  // Charger just plugged in: shown until.
    int lastAc = -1;            // Power source seen last (for the charging activity).
    int shownSecond = -1;
    float s = 1;
    RECT box{};  // The notch on screen, for pointer checks.
    // HUD in the notch: 1 volume, 2 brightness, 3 next song, 4 previous song.
    int hudKind = 0, hudVal = 0;
    ULONGLONG hudUntil = 0;
    int lastVol = -1, lastBright = -1;
    bool lastMuted = false;
    int wheelAcc = 0, hwheelAcc = 0;
    ULONGLONG hwheelTick = 0, lastSkip = 0;
    bool down = false;  // Left button held on the notch.
    POINT downPt{};
    bool dragOver = false;    // Files dragged over the notch.
    bool draggingOut = false; // A shelf file being dragged out.
    bool raised = false;      // Brought over the apps by the pointer at the top edge.
    bool oleOk = false;
    int page = 0;      // 0 music and buttons, 1 shelf.
    float pageT = 0;   // Eases toward page.
    bool pinned = false;        // Kept open (the lock).
    ULONGLONG alertUntil = 0;   // An event starting now.
    std::wstring alertText;
    ULONGLONG evChecked = 0;    // Events up to this time were announced.
    ULONGLONG evReadTick = 0;   // Windows calendar read last.
    RECT shareScr{};            // The Share zone on screen.
    winrt::event_token shareToken{};
};
[[clang::no_destroy]] NotchState g_notch;

const UINT kWmMirror = WM_APP + 77, kWmShare = WM_APP + 78;

// Mirror: the camera, live in the round button.
struct MirrorState {
    std::mutex lock;
    std::vector<uint32_t> px;
    int n = 0;
    std::atomic<bool> fresh{false};
    std::atomic<bool> on{false}, failed{false};
    winrt::Windows::Media::Capture::MediaCapture cap{nullptr};
    winrt::Windows::Media::Capture::Frames::MediaFrameReader reader{nullptr};
};
[[clang::no_destroy]] MirrorState g_mirror;

void MirrorFrame(winrt::Windows::Media::Capture::Frames::MediaFrameReader const& r, HWND notify) {
    using namespace winrt::Windows::Graphics::Imaging;
    auto f = r.TryAcquireLatestFrame();
    if (!f) {
        return;
    }
    auto vf = f.VideoMediaFrame();
    if (!vf) {
        return;
    }
    auto sb = vf.SoftwareBitmap();
    if (!sb) {
        return;
    }
    if (sb.BitmapPixelFormat() != BitmapPixelFormat::Bgra8) {
        sb = SoftwareBitmap::Convert(sb, BitmapPixelFormat::Bgra8, BitmapAlphaMode::Ignore);
    }
    const int w = sb.PixelWidth(), h = sb.PixelHeight();
    if (w <= 0 || h <= 0) {
        return;
    }
    winrt::Windows::Storage::Streams::Buffer buf((uint32_t)(w * h * 4));
    sb.CopyToBuffer(buf);
    if (buf.Length() < (uint32_t)(w * h * 4)) {
        return;
    }
    const uint32_t* src = (const uint32_t*)buf.data();
    const int n = 160, m = std::min(w, h), ox = (w - m) / 2, oy = (h - m) / 2;
    std::vector<uint32_t> px((size_t)n * n);
    for (int y = 0; y < n; y++) {
        const int sy = oy + y * m / n;
        for (int x = 0; x < n; x++) {
            const int sx = ox + (n - 1 - x) * m / n;  // Mirrored, like a mirror.
            px[(size_t)y * n + x] = src[(size_t)sy * w + sx] | 0xFF000000u;
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_mirror.lock);
        g_mirror.px.swap(px);
        g_mirror.n = n;
    }
    if (!g_mirror.fresh.exchange(true)) {
        PostMessageW(notify, kWmMirror, 0, 0);
    }
}

void MirrorStopWork() {
    winrt::Windows::Media::Capture::Frames::MediaFrameReader rd{nullptr};
    winrt::Windows::Media::Capture::MediaCapture cap{nullptr};
    {
        std::lock_guard<std::mutex> lock(g_mirror.lock);
        rd = std::move(g_mirror.reader);
        cap = std::move(g_mirror.cap);
        g_mirror.px.clear();
        g_mirror.n = 0;
    }
    try {
        if (rd) {
            rd.StopAsync().get();
            rd.Close();
        }
        if (cap) {
            cap.Close();
        }
    } catch (...) {
    }
}

void MirrorStartWork(HWND notify) {
    using namespace winrt::Windows::Media::Capture;
    using namespace winrt::Windows::Media::Capture::Frames;
    try {
        auto groups = MediaFrameSourceGroup::FindAllAsync().get();
        MediaFrameSourceGroup grp{nullptr};
        MediaFrameSourceInfo info{nullptr};
        for (auto const& g : groups) {
            for (auto const& si : g.SourceInfos()) {
                if (si.SourceKind() == MediaFrameSourceKind::Color) {
                    grp = g;
                    info = si;
                    break;
                }
            }
            if (grp) {
                break;
            }
        }
        if (!grp) {
            throw winrt::hresult_error(E_FAIL);
        }
        MediaCapture cap{nullptr};
        for (auto mode : {MediaCaptureSharingMode::ExclusiveControl,
                          MediaCaptureSharingMode::SharedReadOnly}) {
            try {
                MediaCapture c;
                MediaCaptureInitializationSettings st;
                st.SourceGroup(grp);
                st.SharingMode(mode);
                st.StreamingCaptureMode(StreamingCaptureMode::Video);
                st.MemoryPreference(MediaCaptureMemoryPreference::Cpu);
                c.InitializeAsync(st).get();
                cap = c;
                break;
            } catch (...) {
            }
        }
        if (!cap) {
            throw winrt::hresult_error(E_FAIL);
        }
        auto srcFrames = cap.FrameSources().Lookup(info.Id());
        auto reader = cap.CreateFrameReaderAsync(srcFrames).get();
        reader.AcquisitionMode(MediaFrameReaderAcquisitionMode::Realtime);
        reader.FrameArrived([notify](MediaFrameReader const& r, auto const&) {
            try {
                MirrorFrame(r, notify);
            } catch (...) {
            }
        });
        reader.StartAsync().get();
        {
            std::lock_guard<std::mutex> lock(g_mirror.lock);
            g_mirror.cap = cap;
            g_mirror.reader = reader;
        }
        if (!g_mirror.on) {
            MirrorStopWork();  // Turned off meanwhile.
        }
    } catch (...) {
        g_mirror.on = false;
        g_mirror.failed = true;
        PostMessageW(notify, kWmMirror, 0, 0);
    }
}

void MirrorSet(bool on) {
    if (g_mirror.on == on) {
        return;
    }
    g_mirror.on = on;
    if (on) {
        g_mirror.failed = false;
        HWND h = g_notch.hwnd;
        if (!BgPost([h] { MirrorStartWork(h); })) {
            g_mirror.on = false;
        }
    } else {
        BgPost([] { MirrorStopWork(); });
    }
}

bool ShelfVisible() {
    return !g_shelf.empty() || g_notch.dragOver;
}

float NotchOpenH() {
    return kNotchOpenH;
}

void NotchAnimate();

void NotchSetPage(int page) {
    page = std::clamp(page, 0, 2);
    if (g_notch.page != page) {
        g_notch.page = page;
        g_notch.hover = -1;
        NotchAnimate();
    }
}

// A live activity is showing in the closed notch (it is wider then).
bool NotchActivity(NcMedia const& m) {
    const ULONGLONG now = GetTickCount64();
    return (m.has && m.playing) || g_notch.timerEnd > now || g_notch.doneUntil > now ||
           g_notch.chargeUntil > now || g_notch.hudUntil > now || g_notch.alertUntil > now;
}

float NotifTarget() {
    return !g_notch.open && g_notch.nfUntil > GetTickCount64() ? 1.0f : 0.0f;
}

void NotchAnimate();

// The app name for a notification: as the Start menu lists it, else from its id.
std::wstring NotifAppName(std::wstring const& aumid) {
    SpotLoadApps();
    for (auto const& a : g_spot.apps) {
        if (_wcsicmp(a.target.c_str(), aumid.c_str()) == 0) {
            return a.name;
        }
    }
    std::wstring n = aumid;
    size_t k = n.find_last_of(L"!\\/");
    if (k != std::wstring::npos) {
        n = n.substr(k + 1);
    }
    if (n.size() > 4 && _wcsicmp(n.c_str() + n.size() - 4, L".exe") == 0) {
        n.resize(n.size() - 4);
    }
    k = n.find_last_of(L'.');
    if (k != std::wstring::npos && k + 1 < n.size()) {
        n = n.substr(k + 1);
    }
    if (!n.empty()) {
        n[0] = towupper(n[0]);
    }
    return n;
}

// Shows the next waiting notification in the (closed) notch.
void NotchZOrder();

// A sound must be heard even when the device volume is low: the master
// volume is raised for it and put back a few seconds later.
float AudioMasterVolume() {
    winrt::com_ptr<IMMDeviceEnumerator> en;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), en.put_void()))) {
        return -1;
    }
    winrt::com_ptr<IMMDevice> dev;
    if (FAILED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, dev.put()))) {
        return -1;
    }
    winrt::com_ptr<IAudioEndpointVolume> vol;
    if (FAILED(dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                             vol.put_void()))) {
        return -1;
    }
    float v = 1;
    return FAILED(vol->GetMasterVolumeLevelScalar(&v)) ? -1 : v;
}

bool AudioSetMasterVolume(float v) {
    winrt::com_ptr<IMMDeviceEnumerator> en;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), en.put_void()))) {
        return false;
    }
    winrt::com_ptr<IMMDevice> dev;
    if (FAILED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, dev.put()))) {
        return false;
    }
    winrt::com_ptr<IAudioEndpointVolume> vol;
    if (FAILED(dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                             vol.put_void()))) {
        return false;
    }
    return SUCCEEDED(vol->SetMasterVolumeLevelScalar(std::clamp(v, 0.0f, 1.0f), nullptr));
}

// Reads the master mute state. Returns true on success.
bool AudioMasterMute(bool* out) {
    if (!out) {
        return false;
    }
    winrt::com_ptr<IMMDeviceEnumerator> en;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), en.put_void()))) {
        return false;
    }
    winrt::com_ptr<IMMDevice> dev;
    if (FAILED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, dev.put()))) {
        return false;
    }
    winrt::com_ptr<IAudioEndpointVolume> vol;
    if (FAILED(dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                             vol.put_void()))) {
        return false;
    }
    BOOL m = FALSE;
    if (FAILED(vol->GetMute(&m))) {
        return false;
    }
    *out = (m == TRUE);
    return true;
}

bool AudioSetMute(bool mute) {
    winrt::com_ptr<IMMDeviceEnumerator> en;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), en.put_void()))) {
        return false;
    }
    winrt::com_ptr<IMMDevice> dev;
    if (FAILED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, dev.put()))) {
        return false;
    }
    winrt::com_ptr<IAudioEndpointVolume> vol;
    if (FAILED(dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                             vol.put_void()))) {
        return false;
    }
    return SUCCEEDED(vol->SetMute(mute, nullptr));
}

// Sounds that must be heard (the startup chime, notifications) are played by
// one worker: it raises the volume, plays, and puts the volume back. Sounds
// close together share one raise, so the volume put back is always the user's.
// It is also kept in the storage until then: if the power goes out or Explorer
// ends meanwhile, the next start puts it back.
struct LoudSound {
    std::wstring file;  // Empty: only raise it (Windows plays the sound).
    DWORD ms = 3500;
    bool wait = false;  // The audio device may still be starting.
};

std::mutex g_loudLock;
std::condition_variable g_loudCv;
[[clang::no_destroy]] std::deque<LoudSound> g_loudQ;
std::atomic<bool> g_loudStop{false};
[[clang::no_destroy]] ModThread g_loudThread;

// Not in every SDK's headers.
struct IAudioMeter : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
};
const GUID kIID_AudioMeter = {
    0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};

// True while something else (music, a video) is playing.
bool AudioBusy() {
    winrt::com_ptr<IMMDeviceEnumerator> en;
    winrt::com_ptr<IMMDevice> dev;
    winrt::com_ptr<IAudioMeter> meter;
    float peak = 0;
    return SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                      __uuidof(IMMDeviceEnumerator), en.put_void())) &&
           SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, dev.put())) &&
           SUCCEEDED(dev->Activate(kIID_AudioMeter, CLSCTX_ALL, nullptr,
                                   meter.put_void())) &&
           SUCCEEDED(meter->GetPeakValue(&peak)) && peak > 0.002f;
}

void LoudWorker() {
    // MCI can't play from a multithreaded apartment.
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    using Mci = MCIERROR(WINAPI*)(LPCWSTR, LPWSTR, UINT, HWND);
    HMODULE mm = LoadLibraryExW(L"winmm.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    Mci mci = mm ? (Mci)GetProcAddress(mm, "mciSendStringW") : nullptr;
    const std::wstring store = UserValueName(L"volumeBack");
    float old = -1, raised = -1;
    bool oldMute = false;
    ULONGLONG until = 0;
    auto putBack = [&] {
        if (old >= 0) {
            bool mute = false;
            AudioMasterMute(&mute);
            // Changed by hand during the sound: the user's choice stays.
            if (std::fabs(AudioMasterVolume() - raised) < 0.02f && !mute) {
                AudioSetMasterVolume(old);
                if (oldMute) {
                    AudioSetMute(true);
                }
            }
            Wh_DeleteValue(store.c_str());
            FlushStorage();
        }
        old = raised = -1;
        g_boostShowVol = -1;
    };
    // Left raised by the last run: put back first.
    WCHAR kept[40] = L"";
    if (Wh_GetStringValue(store.c_str(), kept, ARRAYSIZE(kept)) && kept[0]) {
        float v = 0, r = 0;
        int m = 0;
        if (swscanf_s(kept, L"%f|%d|%f", &v, &m, &r) == 3) {
            for (int i = 0; i < 40 && !g_loudStop && AudioMasterVolume() < 0; i++) {
                Sleep(250);
            }
            old = std::clamp(v, 0.0f, 1.0f);
            oldMute = m != 0;
            raised = r;
            putBack();
        } else {
            Wh_DeleteValue(store.c_str());
        }
    }
    for (;;) {
        LoudSound snd;
        bool play = false;
        {
            std::unique_lock<std::mutex> lock(g_loudLock);
            auto ready = [] { return g_loudStop || !g_loudQ.empty(); };
            if (until) {
                const ULONGLONG now = GetTickCount64();
                if (until > now) {
                    g_loudCv.wait_for(lock, std::chrono::milliseconds(until - now), ready);
                }
            } else {
                g_loudCv.wait(lock, ready);
            }
            if (g_loudStop) {
                break;
            }
            if (!g_loudQ.empty()) {
                snd = std::move(g_loudQ.front());
                g_loudQ.pop_front();
                play = true;
            }
        }
        if (!play) {
            if (GetTickCount64() >= until) {
                until = 0;
                putBack();
                if (mci) {
                    mci(L"close whnotif", nullptr, 0, nullptr);
                }
            }
            continue;
        }
        if (old < 0) {
            float v = AudioMasterVolume();
            for (int i = 0; i < 80 && v < 0 && snd.wait && !g_loudStop; i++) {
                Sleep(250);
                v = AudioMasterVolume();
            }
            if (v >= 0) {
                bool mute = false;
                AudioMasterMute(&mute);
                // Music is playing: loud enough to hear, without blasting it.
                const float want = !mute && AudioBusy() ? 0.5f : 1.0f;
                if (mute || v < want) {
                    raised = std::max(v, want);
                    WCHAR b[40];
                    swprintf_s(b, L"%.4f|%d|%.4f", v, (int)mute, raised);
                    Wh_SetStringValue(store.c_str(), b);
                    FlushStorage();
                    g_boostShowMute = mute;
                    g_boostShowVol = (int)std::lround(v * 100);
                    old = v;
                    oldMute = mute;
                    AudioSetMasterVolume(raised);
                    if (mute) {
                        AudioSetMute(false);
                    }
                }
            }
        }
        DWORD ms = snd.ms;
        MCIERROR err = 0;
        if (mci && !snd.file.empty() &&
            GetFileAttributesW(snd.file.c_str()) != INVALID_FILE_ATTRIBUTES) {
            mci(L"close whnotif", nullptr, 0, nullptr);
            const std::wstring open =
                L"open \"" + snd.file + L"\" type mpegvideo alias whnotif";
            err = mci(open.c_str(), nullptr, 0, nullptr);
            if (err == 0) {
                WCHAR len[32] = L"";
                mci(L"set whnotif time format milliseconds", nullptr, 0, nullptr);
                mci(L"status whnotif length", len, ARRAYSIZE(len), nullptr);
                ms = (DWORD)std::clamp(_wtoi(len) + 500, 1500, 15000);
                err = mci(L"play whnotif from 0", nullptr, 0, nullptr);
            }
        }
        DiagLog(L"Sound: file=%d err=%u ms=%u volume %.2f -> %.2f", !snd.file.empty(),
                (UINT)err, ms, old, raised);
        until = std::max(until, GetTickCount64() + ms);
    }
    putBack();
    if (mci) {
        mci(L"close whnotif", nullptr, 0, nullptr);
    }
    if (SUCCEEDED(co)) {
        CoUninitialize();
    }
}

void PlayLoud(std::wstring file, DWORD ms, bool wait) {
    std::lock_guard<std::mutex> lock(g_loudLock);
    if (g_loudStop) {
        return;
    }
    if (g_loudQ.size() < 4) {
        g_loudQ.push_back({std::move(file), ms, wait});
    }
    if (!g_loudThread.joinable()) {
        g_loudThread.start(LoudWorker);
    }
    g_loudCv.notify_all();
}

void StopLoud() {
    {
        std::lock_guard<std::mutex> lock(g_loudLock);
        g_loudStop = true;
        g_loudQ.clear();
    }
    g_loudCv.notify_all();
    g_loudThread.join();
}

// A volume left raised by a run that was cut short is put back at the start.
void FixLeftVolume() {
    WCHAR kept[40] = L"";
    if (Wh_GetStringValue(UserValueName(L"volumeBack").c_str(), kept, ARRAYSIZE(kept)) &&
        kept[0]) {
        std::lock_guard<std::mutex> lock(g_loudLock);
        if (!g_loudThread.joinable()) {
            g_loudThread.start(LoudWorker);
        }
    }
}

// The chosen notification sound (MP3 or WAV), or room for Windows' own one.
void NotifPlaySound(NotifItem const& it) {
    if (!it.silent) {
        PlayLoud(g_s.notifSound, 3500, false);
    }
}

bool NotchNextNotif() {
    NotifItem it;
    {
        std::lock_guard<std::mutex> lock(g_notifLock);
        if (g_notifQ.empty()) {
            return false;
        }
        it = std::move(g_notifQ.front());
        g_notifQ.pop_front();
    }
    g_notch.nfItem = it;
    g_notch.nfApp = NotifAppName(it.aumid);
    g_notch.nfIcon = SpotIcon(it.aumid);
    g_notch.nfPic.reset();
    if (!it.pic.empty() && GetFileAttributesW(it.pic.c_str()) != INVALID_FILE_ATTRIBUTES) {
        std::shared_ptr<Gdiplus::Bitmap> b(Gdiplus::Bitmap::FromFile(it.pic.c_str()));
        if (b && b->GetLastStatus() == Gdiplus::Ok && b->GetWidth() > 0) {
            g_notch.nfPic = b;
        }
    }
    g_notch.nfUntil = GetTickCount64() + 6000;
    NotchZOrder();
    NotchAnimate();
    return true;
}

// Click on a notification: opens its app.
void NotifOpen() {
    std::wstring arg = L"shell:AppsFolder\\" + g_notch.nfItem.aumid;
    g_notch.nfUntil = 0;
    NotchAnimate();
    if (!g_notch.nfItem.aumid.empty()) {
        LaunchAppArg(arg);
    }
}

// The notification database through the system's SQLite.
struct NfSql {
    int (*open)(const char*, void**, int, const char*) = nullptr;
    int (*prepare)(void*, const char*, int, void**, const char**) = nullptr;
    int (*step)(void*) = nullptr;
    const void* (*blob)(void*, int) = nullptr;
    int (*bytes)(void*, int) = nullptr;
    long long (*i64)(void*, int) = nullptr;
    int (*finalize)(void*) = nullptr;
    int (*close)(void*) = nullptr;
};

bool NfSqlLoad(NfSql& q) {
    HMODULE m = LoadLibraryExW(L"winsqlite3.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!m) {
        return false;
    }
    *(FARPROC*)&q.open = GetProcAddress(m, "sqlite3_open_v2");
    *(FARPROC*)&q.prepare = GetProcAddress(m, "sqlite3_prepare_v2");
    *(FARPROC*)&q.step = GetProcAddress(m, "sqlite3_step");
    *(FARPROC*)&q.blob = GetProcAddress(m, "sqlite3_column_blob");
    *(FARPROC*)&q.bytes = GetProcAddress(m, "sqlite3_column_bytes");
    *(FARPROC*)&q.i64 = GetProcAddress(m, "sqlite3_column_int64");
    *(FARPROC*)&q.finalize = GetProcAddress(m, "sqlite3_finalize");
    *(FARPROC*)&q.close = GetProcAddress(m, "sqlite3_close");
    return q.open && q.prepare && q.step && q.blob && q.bytes && q.i64 && q.finalize && q.close;
}

std::wstring NfWide(std::string const& u) {
    if (u.empty()) {
        return {};
    }
    int n = MultiByteToWideChar(CP_UTF8, 0, u.data(), (int)u.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, u.data(), (int)u.size(), w.data(), n);
    return w;
}

std::wstring NfUnescape(std::wstring v) {
    std::wstring o;
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i] == L'&') {
            size_t e = v.find(L';', i);
            if (e != std::wstring::npos && e - i < 10) {
                std::wstring ent = v.substr(i + 1, e - i - 1);
                wchar_t c = 0;
                if (ent == L"amp") c = L'&';
                else if (ent == L"lt") c = L'<';
                else if (ent == L"gt") c = L'>';
                else if (ent == L"quot") c = L'"';
                else if (ent == L"apos") c = L'\'';
                else if (!ent.empty() && ent[0] == L'#') {
                    c = (wchar_t)(ent.size() > 1 && (ent[1] == L'x' || ent[1] == L'X')
                                      ? wcstoul(ent.c_str() + 2, nullptr, 16)
                                      : wcstoul(ent.c_str() + 1, nullptr, 10));
                }
                if (c) {
                    o += c;
                    i = e;
                    continue;
                }
            }
        }
        o += (v[i] == L'\r' || v[i] == L'\n' || v[i] == L'\t') ? L' ' : v[i];
    }
    return o;
}

// The value of attribute `name` inside one tag.
std::wstring NfAttr(std::wstring const& tag, PCWSTR name) {
    std::wstring key = std::wstring(name) + L"=\"";
    size_t a = tag.find(key);
    if (a == std::wstring::npos) {
        return {};
    }
    a += key.size();
    size_t b = tag.find(L'"', a);
    return b == std::wstring::npos ? std::wstring() : NfUnescape(tag.substr(a, b - a));
}

// Title, text and the sender's picture from a toast's XML.
bool NfParse(std::wstring const& x, NotifItem& it) {
    size_t end = x.find(L"</binding>");
    std::vector<std::wstring> texts;
    size_t pos = 0;
    while ((pos = x.find(L"<text", pos)) != std::wstring::npos && pos < end) {
        size_t gt = x.find(L'>', pos);
        if (gt == std::wstring::npos) {
            break;
        }
        std::wstring tag = x.substr(pos, gt - pos);
        if (x[gt - 1] == L'/') {
            pos = gt;
            continue;
        }
        size_t close = x.find(L"</text>", gt);
        if (close == std::wstring::npos) {
            break;
        }
        std::wstring v = NfUnescape(x.substr(gt + 1, close - gt - 1));
        if (tag.find(L"attribution") == std::wstring::npos && !v.empty()) {
            texts.push_back(v);
        }
        pos = close;
    }
    if (texts.empty()) {
        return false;
    }
    it.silent = x.find(L"silent=\"true\"") != std::wstring::npos;
    it.title = texts[0];
    for (size_t i = 1; i < texts.size(); i++) {
        it.body += (i > 1 ? L"  " : L"") + texts[i];
    }
    pos = 0;
    while ((pos = x.find(L"<image", pos)) != std::wstring::npos && pos < end) {
        size_t gt = x.find(L'>', pos);
        if (gt == std::wstring::npos) {
            break;
        }
        std::wstring tag = x.substr(pos, gt - pos);
        pos = gt;
        if (NfAttr(tag, L"placement") != L"appLogoOverride") {
            continue;
        }
        std::wstring src = NfAttr(tag, L"src");
        if (src.rfind(L"file:///", 0) == 0) {
            src = src.substr(8);
        }
        std::wstring path;
        for (size_t i = 0; i < src.size(); i++) {
            if (src[i] == L'%' && i + 2 < src.size()) {
                path += (wchar_t)wcstoul(src.substr(i + 1, 2).c_str(), nullptr, 16);
                i += 2;
            } else {
                path += src[i] == L'/' ? L'\\' : src[i];
            }
        }
        if (path.size() > 2 && path[1] == L':') {
            it.pic = path;
        }
        break;
    }
    return true;
}

// Whether Windows would show a banner for this app: notifications and the
// app's banners on.
int NfBannerAllowed(std::wstring const& aumid) {
    DWORD v = 1, n = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications",
                     L"ToastEnabled", RRF_RT_REG_DWORD, nullptr, &v, &n) == ERROR_SUCCESS &&
        !v) {
        return 0;
    }
    std::wstring key =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings\\" + aumid;
    int result = 2;
    for (PCWSTR name : {L"Enabled", L"ShowBanner"}) {
        v = 1;
        n = sizeof(v);
        if (RegGetValueW(HKEY_CURRENT_USER, key.c_str(), name, RRF_RT_REG_DWORD, nullptr, &v,
                         &n) == ERROR_SUCCESS &&
            !v) {
            if (name[0] == L'E') {
                return 0;  // Notifications off for the app.
            }
            result = 1;  // Banners off: the notification center only, still with a sound.
        }
    }
    // Do not disturb, presentations and full-screen games: no banner.
    QUERY_USER_NOTIFICATION_STATE qs = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&qs)) && qs != QUNS_ACCEPTS_NOTIFICATIONS &&
        qs != QUNS_APP) {
        return 0;
    }
    return result;
}

DWORD WINAPI NotifWorker(LPVOID) {
    NfSql q;
    if (!NfSqlLoad(q)) {
        return 0;
    }
    WCHAR la[MAX_PATH];
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", la, MAX_PATH)) {
        return 0;
    }
    std::wstring wpath = std::wstring(la) + L"\\Microsoft\\Windows\\Notifications\\wpndatabase.db";
    int n = WideCharToMultiByte(CP_UTF8, 0, wpath.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string path(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wpath.c_str(), -1, path.data(), n, nullptr, nullptr);
    void* db = nullptr;
    long long last = -1;  // ArrivalTime of the newest toast seen.
    while (WaitForSingleObject(g_notifStop, 700) == WAIT_TIMEOUT) {
        if (!db && q.open(path.c_str(), &db, 1 /* SQLITE_OPEN_READONLY */, nullptr) != 0) {
            if (db) {
                q.close(db);
                db = nullptr;
            }
            continue;
        }
        std::string sql =
            last < 0 ? "SELECT MAX(ArrivalTime) FROM Notification"
                     : "SELECT n.ArrivalTime, n.Payload, h.PrimaryId FROM Notification n JOIN "
                       "NotificationHandler h ON h.RecordId = n.HandlerId WHERE n.Type = 'toast' "
                       "AND n.ArrivalTime > " + std::to_string(last) + " ORDER BY n.ArrivalTime";
        void* st = nullptr;
        if (q.prepare(db, sql.c_str(), -1, &st, nullptr) != 0 || !st) {
            q.close(db);
            db = nullptr;
            continue;
        }
        const bool first = last < 0;
        bool posted = false;
        while (q.step(st) == 100 /* SQLITE_ROW */) {
            long long t = q.i64(st, 0);
            if (first) {
                last = std::max(t, 0LL);
                break;
            }
            last = std::max(last, t);
            auto blob = [&](int c) {
                auto d = (const char*)q.blob(st, c);
                int b = q.bytes(st, c);
                return d && b > 0 ? std::string(d, b) : std::string();
            };
            NotifItem it;
            it.aumid = NfWide(blob(2));
            const int allow = it.aumid.empty() ? 0 : NfBannerAllowed(it.aumid);
            if (!allow) {
                continue;
            }
            const std::wstring payload = NfWide(blob(1));
            if (payload.find(L"silent=\"true\"") == std::wstring::npos) {
                g_notifRing = true;
                posted = true;
            }
            if (allow < 2 || !NfParse(payload, it)) {
                continue;
            }
            std::lock_guard<std::mutex> lock(g_notifLock);
            if (g_notifQ.size() < 6) {
                g_notifQ.push_back(std::move(it));
                posted = true;
            }
        }
        if (first && last < 0) {
            last = 0;
        }
        q.finalize(st);
        g_notifDbOk = true;
        if (posted) {
            if (HWND h = g_notifWnd.load()) {
                PostMessageW(h, kWmNotif, 0, 0);
            }
        }
    }
    if (db) {
        q.close(db);
    }
    return 0;
}

// The Windows banner: moved off the screen while the notch shows notifications.
bool NfIsBanner(HWND h) {
    WCHAR cls[40], title[64];
    if (!GetClassNameW(h, cls, ARRAYSIZE(cls)) || wcscmp(cls, L"Windows.UI.Core.CoreWindow") ||
        !InternalGetWindowText(h, title, ARRAYSIZE(title))) {
        return false;
    }
    static const PCWSTR kTitles[] = {L"New notification", L"Pemberitahuan baru",
                                     L"Neue Benachrichtigung", L"Nouvelle notification",
                                     L"Nueva notificación", L"Nuova notifica",
                                     L"Nova notificação", L"Nieuwe melding"};
    bool known = false;
    for (PCWSTR t : kTitles) {
        known = known || !wcscmp(title, t);
    }
    if (!known) {
        return false;
    }
    static DWORD sehPid = 0;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid && pid == sehPid) {
        return true;
    }
    bool seh = false;
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR img[MAX_PATH];
        DWORD n = MAX_PATH;
        if (QueryFullProcessImageNameW(p, 0, img, &n)) {
            PCWSTR b = wcsrchr(img, L'\\');
            seh = !_wcsicmp(b ? b + 1 : img, L"ShellExperienceHost.exe");
        }
        CloseHandle(p);
    }
    if (seh) {
        sehPid = pid;
    }
    return seh;
}

void NfHideBanner(HWND h) {
    const int off = GetSystemMetrics(SM_XVIRTUALSCREEN) + GetSystemMetrics(SM_CXVIRTUALSCREEN) + 200;
    RECT rc;
    if (g_notifDbOk && GetWindowRect(h, &rc) && rc.left < off - 4) {
        SetWindowPos(h, nullptr, off, rc.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void CALLBACK NfBannerProc(HWINEVENTHOOK, DWORD, HWND h, LONG obj, LONG child, DWORD, DWORD) {
    if (obj == OBJID_WINDOW && child == CHILDID_SELF && h && NfIsBanner(h)) {
        NfHideBanner(h);
    }
}

void NotifStart(HWND notch) {
    if (!g_s.notchNotifs || g_notifThread) {
        return;
    }
    g_notifWnd = notch;
    g_notifStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_notifThread = CreateThread(nullptr, 0, NotifWorker, nullptr, 0, nullptr);
    g_notifHook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
                                  NfBannerProc, 0, 0,
                                  WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
}

void NotifStop() {
    if (g_notifHook) {
        UnhookWinEvent(g_notifHook);
        g_notifHook = nullptr;
    }
    g_notifWnd = nullptr;
    if (g_notifThread) {
        SetEvent(g_notifStop);
        WaitForSingleObject(g_notifThread, INFINITE);
        CloseHandle(g_notifThread);
        g_notifThread = nullptr;
    }
    if (g_notifStop) {
        CloseHandle(g_notifStop);
        g_notifStop = nullptr;
    }
    g_notifDbOk = false;
    std::lock_guard<std::mutex> lock(g_notifLock);
    g_notifQ.clear();
}

// The notch at progress e (0..1): size in DIPs.
void NotchSize(float e, float* w, float* h) {
    const float cw0 = kNotchW + (kNotchWideW - kNotchW) * g_notch.wide;
    const float cw = cw0 + (kNotifW - cw0) * g_notch.nf;
    const float ch = kNotchH + (kNotifH - kNotchH) * g_notch.nf;
    *w = cw + (kNotchOpenW - cw) * e;
    *h = ch + (NotchOpenH() - ch) * e;
}

// The notch outline: square to the top edge, flared "shoulders" that melt into
// it, and rounded lower corners.
void NotchPath(Gdiplus::GraphicsPath& p, float X, float W, float H, float ear, float r, float s) {
    using namespace Gdiplus;
    r = std::min(r, std::min(H - ear, W / 2) - 0.5f);
    r = std::max(r, 1.0f);
    const float L = X, R = X + W;
    p.StartFigure();
    p.AddBezier(PointF((L - ear) * s, 0), PointF((L - ear * 0.35f) * s, 0),
                PointF(L * s, ear * 0.35f * s), PointF(L * s, ear * s));
    p.AddLine(PointF(L * s, ear * s), PointF(L * s, (H - r) * s));
    p.AddArc(L * s, (H - 2 * r) * s, 2 * r * s, 2 * r * s, 180, -90);
    p.AddLine(PointF((L + r) * s, H * s), PointF((R - r) * s, H * s));
    p.AddArc((R - 2 * r) * s, (H - 2 * r) * s, 2 * r * s, 2 * r * s, 90, -90);
    p.AddLine(PointF(R * s, (H - r) * s), PointF(R * s, ear * s));
    p.AddBezier(PointF(R * s, ear * s), PointF(R * s, ear * 0.35f * s),
                PointF((R + ear * 0.35f) * s, 0), PointF((R + ear) * s, 0));
    p.CloseFigure();
}

void FmtTime(WCHAR* buf, size_t n, double sec) {
    int t = (int)std::max(0.0, sec);
    swprintf_s(buf, n, L"%d:%02d", t / 60, t % 60);
}

// The cover (or the player's mark) in a rounded square.
void NotchArt(WPaint& w, NcMedia const& m, float x, float y, float d, float r, float a,
              Gdiplus::Color pink) {
    using namespace Gdiplus;
    auto fade = [a](Color c) {
        return Color((BYTE)std::lround(c.GetA() * std::clamp(a, 0.0f, 1.0f)), c.GetR(), c.GetG(),
                     c.GetB());
    };
    if (m.art) {
        GraphicsPath clip;
        WRounded(clip, RectF(x * w.s, y * w.s, d * w.s, d * w.s), r * w.s);
        GraphicsState gs = w.g->Save();
        w.g->SetClip(&clip, CombineModeIntersect);
        ImageAttributes ia;
        ColorMatrix cm = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0},
                           {0, 0, 0, std::clamp(a, 0.0f, 1.0f), 0}, {0, 0, 0, 0, 1}}};
        ia.SetColorMatrix(&cm);
        w.g->SetInterpolationMode(InterpolationModeHighQualityBicubic);
        w.g->DrawImage(m.art.get(), RectF(x * w.s, y * w.s, d * w.s, d * w.s), 0, 0,
                       (REAL)m.art->GetWidth(), (REAL)m.art->GetHeight(), UnitPixel, &ia);
        w.g->Restore(gs);
        return;
    }
    if (NcIsSpotify(m) || !m.has) {
        WFill(w, x, y, d, d, r, fade(Color(255, 24, 24, 24)));
        DrawSpotifyLogo(w, x + d / 2, y + d / 2, d * 0.62f,
                        fade(m.has ? kSpotifyGreen : Color(90, 255, 255, 255)),
                        fade(Color(255, 18, 18, 18)));
        return;
    }
    WFill(w, x, y, d, d, r, fade(pink));
    WGlyph(w, 0xE8D6, x + d / 2, y + d / 2, d * 0.3f, fade(kWWhite));
}

void NotchDraw(WPaint& w, float X, float W, float H, float e) {
    using namespace Gdiplus;
    g_notch.hot.clear();
    NcMedia m;
    {
        std::lock_guard<std::mutex> lock(g_ncLock);
        m = g_ncMedia;
    }
    auto fade = [](Color c, float a) {
        return Color((BYTE)std::lround(c.GetA() * std::clamp(a, 0.0f, 1.0f)), c.GetR(), c.GetG(),
                     c.GetB());
    };
    const Color pink(255, 252, 60, 98), orange(255, 255, 159, 10), green(255, 48, 209, 88);
    const bool spotify = NcIsSpotify(m);
    const Color accent = spotify ? kSpotifyGreen : pink;
    const ULONGLONG nowTick = GetTickCount64();
    const bool timing = g_notch.timerEnd > nowTick, done = g_notch.doneUntil > nowTick;
    const bool charging = g_notch.chargeUntil > nowTick;
    LiveStatus lv;
    {
        std::lock_guard<std::mutex> lock(g_liveLock);
        lv = g_live;
    }
    SYSTEM_POWER_STATUS ps{};
    GetSystemPowerStatus(&ps);
    const int batt = ps.BatteryLifePercent <= 100 ? ps.BatteryLifePercent : -1;

    // ---- Closed: a notification dropped out of the notch.
    const float na = std::clamp(1 - e * 2.5f, 0.0f, 1.0f) *
                     std::clamp(g_notch.nf * 1.6f - 0.6f, 0.0f, 1.0f);
    if (na > 0.02f && !g_notch.nfItem.aumid.empty()) {
        auto const& it = g_notch.nfItem;
        const float d = 42, ix = X + 18, iy = kNotchH + 6;
        bool drawn = false;
        if (g_notch.nfPic) {
            GraphicsPath clip;
            clip.AddEllipse(ix * w.s, iy * w.s, d * w.s, d * w.s);
            GraphicsState gs = w.g->Save();
            w.g->SetClip(&clip, CombineModeIntersect);
            ImageAttributes ia;
            ColorMatrix cm = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0},
                               {0, 0, 0, na, 0}, {0, 0, 0, 0, 1}}};
            ia.SetColorMatrix(&cm);
            w.g->SetInterpolationMode(InterpolationModeHighQualityBicubic);
            w.g->DrawImage(g_notch.nfPic.get(), RectF(ix * w.s, iy * w.s, d * w.s, d * w.s), 0, 0,
                           (REAL)g_notch.nfPic->GetWidth(), (REAL)g_notch.nfPic->GetHeight(),
                           UnitPixel, &ia);
            w.g->Restore(gs);
            drawn = true;
            // The app's own icon as a small badge, like macOS.
            auto ic = g_notch.nfIcon;
            if (ic && !ic->failed && ic->w > 0) {
                Bitmap ib(ic->w, ic->h, ic->w * 4, PixelFormat32bppPARGB, (BYTE*)ic->px.data());
                w.g->DrawImage(&ib, RectF((ix + d - 15) * w.s, (iy + d - 15) * w.s, 18 * w.s,
                                          18 * w.s), 0, 0, (REAL)ic->w, (REAL)ic->h, UnitPixel,
                               &ia);
            }
        } else if (auto ic = g_notch.nfIcon; ic && !ic->failed && ic->w > 0) {
            Bitmap ib(ic->w, ic->h, ic->w * 4, PixelFormat32bppPARGB, (BYTE*)ic->px.data());
            ImageAttributes ia;
            ColorMatrix cm = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0},
                               {0, 0, 0, na, 0}, {0, 0, 0, 0, 1}}};
            ia.SetColorMatrix(&cm);
            w.g->SetInterpolationMode(InterpolationModeHighQualityBicubic);
            w.g->DrawImage(&ib, RectF(ix * w.s, iy * w.s, d * w.s, d * w.s), 0, 0, (REAL)ic->w,
                           (REAL)ic->h, UnitPixel, &ia);
            drawn = true;
        }
        if (!drawn) {
            WFill(w, ix, iy, d, d, 10, fade(Color(255, 10, 132, 255), na));
            wchar_t ch[2] = {g_notch.nfApp.empty() ? L'?' : (wchar_t)towupper(g_notch.nfApp[0]), 0};
            WText(w, ch, ix, iy, d, d, 16, FontStyleBold, fade(kWWhite, na), 1);
        }
        const float tx = ix + d + 12, tw = X + W - 16 - tx;
        WText(w, g_notch.nfApp.c_str(), tx, kNotchH + 2, tw - 50, 16, 9, FontStyleRegular,
              fade(Color(255, 160, 160, 168), na));
        WText(w, Tr(L"now", L"sekarang"), tx, kNotchH + 2, tw, 16, 9, FontStyleRegular,
              fade(Color(255, 160, 160, 168), na), 2);
        std::wstring title = it.title.empty() ? g_notch.nfApp : it.title;
        WText(w, title.c_str(), tx, kNotchH + 18, tw, 18, 11, FontStyleBold, fade(kWWhite, na));
        WText(w, it.body.c_str(), tx, kNotchH + 37, tw, 18, 10, FontStyleRegular,
              fade(Color(255, 220, 220, 226), na));
    }

    // ---- Closed: a live activity on the two sides of the notch.
    const float ca = (1 - e * 2.5f) * g_notch.wide * (1 - g_notch.nf);
    const float cy = kNotchH / 2;
    const bool hud = g_notch.hudUntil > nowTick;
    if (ca > 0.01f) {
        if (g_notch.alertUntil > nowTick) {
            WGlyph(w, 0xE787, X + 18, cy, 10, fade(kWBlue, ca));
            WText(w, g_notch.alertText.c_str(), X + 30, 0, W - 44, kNotchH, 9.5f, FontStyleBold,
                  fade(kWWhite, ca), 2);
        } else if (hud) {
            const int k = g_notch.hudKind;
            if (k == 1 || k == 2) {
                const int v = g_notch.hudVal;
                wchar_t gl = k == 2 ? (wchar_t)0xE706
                             : v == 0 ? (wchar_t)0xE74F
                             : v < 34 ? (wchar_t)0xE993
                             : v < 67 ? (wchar_t)0xE994
                                      : (wchar_t)0xE995;
                WGlyph(w, gl, X + 18, cy, 10.5f, fade(kWWhite, ca));
                const float bx = X + 34, bw = W - 34 - 16;
                WFill(w, bx, cy - 2, bw, 4, 2, fade(Color(60, 255, 255, 255), ca));
                if (v > 0) {
                    WFill(w, bx, cy - 2, std::max(4.0f, bw * v / 100.0f), 4, 2,
                          fade(kWWhite, ca));
                }
            } else {
                const bool next = k == 3;
                WGlyph(w, next ? 0xE893 : 0xE892, X + 18, cy, 10, fade(kSpotifyGreen, ca));
                WText(w, next ? Tr(L"Next", L"Berikutnya") : Tr(L"Previous", L"Sebelumnya"),
                      X + 30, 0, W - 44, kNotchH, 10, FontStyleBold, fade(kWWhite, ca), 2);
            }
        } else if (charging) {
            WGlyph(w, 0xEBB5, X + 18, cy, 10, fade(green, ca));
            WCHAR buf[16];
            swprintf_s(buf, L"%d%%", std::max(batt, 0));
            WText(w, buf, X + W - 60, 0, 46, kNotchH, 10, FontStyleBold, fade(green, ca), 2);
        } else if (timing || done) {
            WGlyph(w, done ? 0xE73E : 0xE916, X + 18, cy, 9.5f, fade(orange, ca));
            WCHAR buf[16];
            if (done) {
                wcscpy_s(buf, Tr(L"Done", L"Selesai"));
            } else {
                unsigned secs = (unsigned)((g_notch.timerEnd - nowTick + 999) / 1000);
                swprintf_s(buf, L"%u:%02u", secs / 60, secs % 60);
            }
            WText(w, buf, X + W - 70, 0, 56, kNotchH, 10, FontStyleBold, fade(orange, ca), 2);
        } else if (m.has && m.playing) {
            NotchArt(w, m, X + 9, 4, 18, 5, ca, pink);
            static const float kLv[4][4] = {{0.5f, 1, 0.7f, 0.4f}, {1, 0.6f, 0.4f, 0.8f},
                                            {0.7f, 0.4f, 1, 0.6f}, {0.4f, 0.8f, 0.6f, 1}};
            for (int i = 0; i < 4; i++) {
                float bh = 4 + 9 * kLv[g_notch.phase % 4][i];
                WFill(w, X + W - 30 + i * 4.5f, cy - bh / 2, 2.6f, bh, 1.3f, fade(kSpotifyGreen, ca));
            }
        }
    }
    // Microphone or camera in use: a dot on the right side, like on an iPhone.
    const Color micColor = orange, camColor = green;
    const float da = 1 - e * 2.5f;
    if (da > 0) {
        WCircle(w, X + W / 2, cy, 7.5f, fade(Color(255, 24, 24, 28), da));
        WCircle(w, X + W / 2, cy, 3.6f, fade(Color(255, 18, 26, 58), da));
        WCircle(w, X + W / 2 - 0.8f, cy - 0.8f, 1.2f, fade(Color(120, 120, 140, 220), da));
    }
    if (da > 0 && (lv.mic || lv.cam)) {
        float dx = X + W - (ca > 0.01f ? 40 : 14);
        if (lv.mic && lv.cam) {
            WCircle(w, dx - 8, cy, 6, fade(camColor, da));
            WCircle(w, dx, cy, 6, fade(micColor, da));
        } else {
            WCircle(w, dx, cy, 6, fade(lv.cam ? camColor : micColor, da));
        }
    }

    // ---- Open: tabs on top, then pages that slide sideways.
    float oa = (e - 0.55f) / 0.45f;
    if (oa <= 0) {
        return;
    }
    int addPage = -1;  // -1: the header, always there.
    const bool pageStill = std::fabs(g_notch.pageT - g_notch.page) < 0.01f;
    auto add = [&](float x, float y, float ww, float hh, int act, float r, int shape = 0) {
        if (addPage >= 0 && (!pageStill || addPage != g_notch.page)) {
            return;
        }
        WHot h;
        h.r = RectF(x, y, ww, hh);
        h.action = act;
        h.radius = r;
        h.shape = shape;
        g_notch.hot.push_back(h);
    };
    SYSTEMTIME now;
    GetLocalTime(&now);
    // Tabs: the notch, the tray.
    {
        float tx = X + 16;
        const struct {
            int page, act;
            wchar_t gl;
            PCWSTR label;
            float wd;
        } tabs[] = {{0, kNaPage0, 0xE80F, L"Notch", 62},
                    {1, kNaPage1, 0xE7B8, Tr(L"Tray", L"Rak"), 50}};
        for (auto const& t : tabs) {
            const float on = 1 - std::clamp(std::fabs(g_notch.pageT - t.page), 0.0f, 1.0f);
            if (on > 0.01f) {
                WGlass(w, tx, 6, t.wd, 20, 10, fade(Color((BYTE)(44 * on), 255, 255, 255), oa),
                       on * oa);
            }
            const Color c = on > 0.5f ? kWWhite : kWDim;
            WGlyph(w, t.gl, tx + 12, 16, 9, fade(c, oa));
            WText(w, t.label, tx + 21, 6, t.wd - 21, 20, 9.5f, FontStyleBold, fade(c, oa));
            add(tx, 6, t.wd, 20, t.act, 10);
            if (t.page == 1 && !g_shelf.empty()) {
                WCHAR cnt[8];
                swprintf_s(cnt, L"%d", (int)std::min<size_t>(g_shelf.size(), 99));
                WCircle(w, tx + t.wd + 6, 11, 12, fade(kWBlue, oa));
                WText(w, cnt, tx + t.wd, 5, 12, 12, 7, FontStyleBold, fade(kWWhite, oa), 1);
            }
            tx += t.wd + 6;
        }
        // Settings: the quick buttons.
        const float gx = X + W - 26;
        const bool gOn = g_notch.page == 2;
        if (gOn) {
            WGlass(w, gx - 11, 5, 22, 22, 11, fade(Color(44, 255, 255, 255), oa), oa);
        }
        WGlyph(w, 0xE713, gx, 16, 10.5f, fade(gOn ? kWWhite : kWDim, oa));
        add(gx - 11, 5, 22, 22, kNaPage2, 11, 1);
        // Volume / brightness while changed.
        if (hud && (g_notch.hudKind == 1 || g_notch.hudKind == 2)) {
            const int v = g_notch.hudVal;
            const float pw = 96, px = gx - 22 - pw;
            WGlass(w, px, 8, pw, 16, 8, fade(Color(40, 255, 255, 255), oa), oa);
            WGlyph(w, g_notch.hudKind == 2 ? 0xE706 : (v == 0 ? 0xE74F : 0xE995), px + 11, 16, 8,
                   fade(kWWhite, oa));
            WFill(w, px + 21, 14.5f, pw - 30, 3, 1.5f, fade(Color(60, 255, 255, 255), oa));
            if (v > 0) {
                WFill(w, px + 21, 14.5f, std::max(3.0f, (pw - 30) * v / 100.0f), 3, 1.5f,
                      fade(kWWhite, oa));
            }
        }
    }
    const float y0 = 34;
    for (int pg = 0; pg < 3; pg++) {
        const float off = (pg - g_notch.pageT) * W;
        if (std::fabs(off) >= W) {
            continue;
        }
        addPage = pg;
        const float Xp = X + off;
        if (pg == 0) {
            // Music.
            const float ax = Xp + 16, ay = y0 + 2, ad = 76;
            NotchArt(w, m, ax, ay, ad, 14, oa, pink);
            add(ax, ay, ad, ad, kNaSpotify, 14);
            if (m.has) {
                const float bx = ax + ad - 17, by = ay + ad - 17;
                if (spotify) {
                    WCircle(w, bx + 8, by + 8, 21, fade(Color(255, 0, 0, 0), oa));
                    DrawSpotifyLogo(w, bx + 8, by + 8, 17, fade(kSpotifyGreen, oa),
                                    fade(Color(255, 0, 0, 0), oa));
                } else {
                    WFill(w, bx - 1, by - 1, 19, 19, 5, fade(pink, oa));
                    WGlyph(w, 0xE8D6, bx + 8.5f, by + 8.5f, 8, fade(kWWhite, oa));
                }
            }
            const float tx = ax + ad + 12, tw = 112;
            if (m.has) {
                WText(w, m.title.empty() ? Tr(L"Unknown", L"Tanpa judul") : m.title.c_str(), tx,
                      ay + 4, tw, 16, 10.5f, FontStyleBold, fade(kWWhite, oa));
                WText(w, (m.album.empty() ? m.app : m.album).c_str(), tx, ay + 20, tw, 14, 8.5f,
                      FontStyleRegular, fade(kWWhite, oa));
                WText(w, m.artist.c_str(), tx, ay + 33, tw, 14, 8.5f, FontStyleRegular,
                      fade(kWDim, oa));
            } else {
                WText(w, L"Spotify", tx, ay + 4, tw, 16, 10.5f, FontStyleBold, fade(kWWhite, oa));
                WText(w, Tr(L"Nothing playing", L"Tidak ada lagu"), tx, ay + 20, tw, 14, 8.5f,
                      FontStyleRegular, fade(kWDim, oa));
            }
            const float by = ay + 60;
            const struct {
                int act;
                wchar_t gl;
                float cx, size;
            } btn[] = {{kNaPrev, 0xE892, tx + 7, 9},
                       {kNaToggle, m.playing ? (wchar_t)0xE769 : (wchar_t)0xE768, tx + 33, 11},
                       {kNaNext, 0xE893, tx + 59, 9}};
            for (auto const& bt : btn) {
                add(bt.cx - 12, by - 11, 24, 22, bt.act, 11, 1);
                WGlyph(w, bt.gl, bt.cx, by, bt.size,
                       fade(m.has || bt.act == kNaToggle ? kWWhite : kWFaint, oa));
            }
            // Calendar: the month, a strip of days, today in blue.
            const float cx0 = Xp + 228;
            add(cx0 - 6, y0, 176, 84, kNaCalendar, 12);
            WCHAR mon[16] = L"";
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &now, L"MMM", mon, ARRAYSIZE(mon),
                            nullptr);
            WText(w, mon, cx0, y0 + 2, 52, 28, 17, FontStyleBold, fade(kWWhite, oa));
            FILETIME ft;
            SystemTimeToFileTime(&now, &ft);
            for (int d = -2; d <= 2; d++) {
                ULARGE_INTEGER u{{ft.dwLowDateTime, ft.dwHighDateTime}};
                u.QuadPart += (LONGLONG)d * 864000000000LL;
                FILETIME f2{u.LowPart, u.HighPart};
                SYSTEMTIME st;
                FileTimeToSystemTime(&f2, &st);
                WCHAR wd[16] = L"", num[8];
                GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"ddd", wd, ARRAYSIZE(wd),
                                nullptr);
                for (auto* c = wd; *c; c++) {
                    *c = towupper(*c);
                }
                if (d) {
                    wd[1] = 0;
                }
                swprintf_s(num, L"%02d", st.wDay);
                const float dx = cx0 + 54 + (d + 2) * 24;
                const Color dc = d ? kWFaint : kWBlue;
                WText(w, wd, dx - 4, y0 + 1, 30, 10, 6.5f, FontStyleBold, fade(dc, oa), 1);
                WText(w, num, dx - 4, y0 + 10, 30, 20, d ? 9.5f : 13, d ? FontStyleRegular : FontStyleBold,
                      fade(d ? kWDim : kWBlue, oa), 1);
            }
            {
                const SYSTEMTIME today = FtToLocal(NowFt());
                const ULONGLONG nowFt = NowFt();
                std::vector<DayEvent> todays;
                for (auto const& ev : AllEvents()) {
                    SYSTEMTIME lt = FtToLocal(ev.ft);
                    if (lt.wYear == today.wYear && lt.wMonth == today.wMonth &&
                        lt.wDay == today.wDay &&
                        (ev.allDay || ev.ft + 30ULL * 60 * 10000000 >= nowFt)) {
                        todays.push_back(ev);
                    }
                }
                if (todays.empty()) {
                    WGlyph(w, 0xE787, cx0 + 82, y0 + 46, 10, fade(kWFaint, oa));
                    WText(w, Tr(L"Nothing for today", L"Tidak ada acara hari ini"), cx0, y0 + 54,
                          166, 16, 8.5f, FontStyleRegular, fade(kWDim, oa), 1);
                } else {
                    for (int k = 0; k < (int)std::min<size_t>(todays.size(), 2); k++) {
                        auto const& ev = todays[k];
                        const float ly = y0 + 40 + k * 17;
                        WFill(w, cx0 + 4, ly + 3, 3, 11, 1.5f, fade(kWBlue, oa));
                        WCHAR tm[16];
                        if (ev.allDay) {
                            wcscpy_s(tm, Tr(L"All day", L"Seharian"));
                        } else {
                            SYSTEMTIME lt = FtToLocal(ev.ft);
                            swprintf_s(tm, L"%02d.%02d", lt.wHour, lt.wMinute);
                        }
                        WText(w, tm, cx0 + 12, ly, 44, 17, 8.5f, FontStyleBold,
                              fade(kWDim, oa));
                        WText(w, ev.title.c_str(), cx0 + 52, ly, 112, 17, 9, FontStyleBold,
                              fade(kWWhite, oa));
                    }
                    if (todays.size() > 2) {
                        WCHAR mr[32];
                        swprintf_s(mr, Tr(L"+%d more", L"+%d lagi"), (int)todays.size() - 2);
                        WText(w, mr, cx0 + 12, y0 + 74, 120, 14, 7.5f, FontStyleRegular,
                              fade(kWFaint, oa));
                    }
                }
            }
            // Mirror: the camera, to check how you look.
            const float md = 70, mx = Xp + W - 16 - md, my = y0 + 4;
            WGlass(w, mx, my, md, md, md / 2, fade(Color(60, 255, 255, 255), oa), oa);
            bool live = false;
            if (g_mirror.on) {
                std::vector<uint32_t> px;
                int n;
                {
                    std::lock_guard<std::mutex> lock(g_mirror.lock);
                    px = g_mirror.px;
                    n = g_mirror.n;
                }
                if (n > 0 && px.size() == (size_t)n * n) {
                    Bitmap cam(n, n, n * 4, PixelFormat32bppRGB, (BYTE*)px.data());
                    GraphicsPath cp;
                    cp.AddEllipse(mx * w.s, my * w.s, md * w.s, md * w.s);
                    GraphicsState gs = w.g->Save();
                    w.g->SetClip(&cp, CombineModeIntersect);
                    w.g->SetInterpolationMode(InterpolationModeHighQualityBilinear);
                    w.g->DrawImage(&cam, RectF(mx * w.s, my * w.s, md * w.s, md * w.s));
                    w.g->Restore(gs);
                    live = true;
                } else {
                    WText(w, Tr(L"Starting\u2026", L"Memuat\u2026"), mx, my + md / 2 - 7, md, 14, 8,
                          FontStyleBold, fade(kWDim, oa), 1);
                    live = true;
                }
            }
            if (!live) {
                WGlyph(w, 0xE722, mx + md / 2, my + md / 2 - 7, 13, fade(kWWhite, oa));
                WText(w, Tr(L"Mirror", L"Cermin"), mx, my + md / 2 + 5, md, 14, 8,
                      FontStyleBold, fade(kWWhite, oa), 1);
            }
            add(mx, my, md, md, kNaMirror, md / 2, 1);
        } else if (pg == 1) {
            // Tray: files dropped here, dragged out again later; Share on the right.
            const float slot = 58, zw = 96, zx = Xp + W - 16 - zw, zy = y0 + 2, zh = 80;
            {
                WFill(w, zx, zy, zw, zh, 14, fade(Color(255, 14, 40, 78), oa));
                WCircle(w, zx + zw / 2, zy + 28, 32, fade(kWBlue, oa));
                WGlyph(w, 0xE72D, zx + zw / 2, zy + 28, 12, fade(kWWhite, oa));
                WText(w, Tr(L"Share", L"Bagikan"), zx, zy + 48, zw, 14, 9, FontStyleBold,
                      fade(kWWhite, oa), 1);
                WText(w, Tr(L"Drop to share", L"Lepas untuk kirim"), zx, zy + 62, zw, 12, 7,
                      FontStyleRegular, fade(kWDim, oa), 1);
                add(zx, zy, zw, zh, kNaShare, 14);
                const float sc = w.s;
                g_notch.shareScr = {g_notch.box.left + (LONG)((zx - X) * sc),
                                    g_notch.box.top + (LONG)(zy * sc),
                                    g_notch.box.left + (LONG)((zx - X + zw) * sc),
                                    g_notch.box.top + (LONG)((zy + zh) * sc)};
            }
            const float areaW = W - 32 - zw - 8;
            const int cols = (int)((areaW - 38) / slot);
            if (g_shelf.empty() || g_notch.dragOver) {
                Pen dash(fade(Color(g_notch.dragOver ? 170 : 70, 255, 255, 255), oa), 1.2f * w.s);
                dash.SetDashStyle(DashStyleDash);
                GraphicsPath dp;
                WRounded(dp, RectF((Xp + 16) * w.s, (y0 + 2) * w.s, areaW * w.s, 80 * w.s),
                         14 * w.s);
                w.g->DrawPath(&dash, &dp);
            }
            if (g_shelf.empty()) {
                const Color tc = g_notch.dragOver ? kWWhite : kWDim;
                WGlyph(w, 0xE896, Xp + 16 + areaW / 2, y0 + 24, 15, fade(tc, oa));
                WText(w, Tr(L"Drop files here", L"Lepas file di sini"), Xp + 16, y0 + 36, areaW,
                      18, 10.5f, FontStyleBold, fade(tc, oa), 1);
                WText(w, Tr(L"Drag them out again to any folder or app",
                            L"Seret keluar lagi ke folder atau aplikasi mana pun"),
                      Xp + 16, y0 + 54, areaW, 16, 8, FontStyleRegular, fade(kWFaint, oa), 1);
            } else {
                const bool more = (int)g_shelf.size() > cols;
                const int n = std::min((int)g_shelf.size(), more ? cols - 1 : cols);
                for (int k = 0; k < n; k++) {
                    auto const& it = g_shelf[k];
                    const float sx = Xp + 16 + k * slot, sy = y0 + 6;
                    add(sx, sy - 2, slot - 4, 66, kNaShelf + k, 10);
                    const float icx = sx + (slot - 4) / 2;
                    if (it.icon) {
                        ImageAttributes ia;
                        ColorMatrix cm = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0},
                                           {0, 0, 0, std::clamp(oa, 0.0f, 1.0f), 0},
                                           {0, 0, 0, 0, 1}}};
                        ia.SetColorMatrix(&cm);
                        w.g->SetInterpolationMode(InterpolationModeHighQualityBicubic);
                        w.g->DrawImage(it.icon.get(),
                                       RectF((icx - 20) * w.s, (sy + 2) * w.s, 40 * w.s, 40 * w.s),
                                       0, 0, (REAL)it.icon->GetWidth(),
                                       (REAL)it.icon->GetHeight(), UnitPixel, &ia);
                    } else {
                        WGlyph(w, 0xE8A5, icx, sy + 22, 18, fade(kWWhite, oa));
                    }
                    std::wstring nm = it.name;
                    if (nm.size() > 10) {
                        nm = nm.substr(0, 9) + L"…";
                    }
                    WText(w, nm.c_str(), sx - 2, sy + 46, slot, 13, 7.5f, FontStyleRegular,
                          fade(kWWhite, oa), 1);
                }
                if (more) {
                    WCHAR mr[16];
                    swprintf_s(mr, L"+%d", (int)g_shelf.size() - n);
                    WText(w, mr, Xp + 16 + n * slot, y0 + 8, slot - 4, 40, 11, FontStyleBold,
                          fade(kWDim, oa), 1);
                }
                const float bx = zx - 8 - 30, by = y0 + 22;
                WCircle(w, bx + 15, by + 15, 30, fade(Color(40, 255, 255, 255), oa));
                WGlyph(w, 0xE74D, bx + 15, by + 15, 11, fade(kWWhite, oa));
                add(bx, by, 30, 30, kNaShelfClear, 15, 1);
            }
        } else {
            // Quick buttons.
            const int act[6] = {kNaUpdate, kNaLang, kNaShot, kNaClipboard, kNaCamera, kNaPrivacy};
            static PCWSTR const kLblEn[6] = {L"Update", L"Language", L"Screenshot", L"Clipboard",
                                             L"Timer", L"Microphone"};
            static PCWSTR const kLblId[6] = {L"Update", L"Bahasa", L"Foto layar", L"Klip",
                                             L"Timer", L"Mikrofon"};
            const float slot = (W - 32) / 6, d = 40;
            for (int i = 0; i < 6; i++) {
                const float cx = Xp + 16 + slot * (i + 0.5f), cyy = y0 + 8 + d / 2;
                WCircle(w, cx, cyy, d, fade(Color(255, 34, 34, 38), oa));
                add(cx - d / 2, cyy - d / 2, d, d, act[i], d / 2, 1);
                switch (act[i]) {
                    case kNaUpdate:
                        WGlyph(w, lv.reboot ? 0xE777 : 0xE895, cx, cyy, 12,
                               fade(g_notch.updBusyUntil > nowTick ? kWBlue : kWWhite, oa));
                        if (g_notch.updBusyUntil > nowTick) {
                            WCircle(w, cx + 14, cyy - 14, 8, fade(kWBlue, oa));
                        } else if (lv.reboot || lv.updates > 0) {
                            WCircle(w, cx + 14, cyy - 14, 8, fade(lv.reboot ? micColor : kWRed, oa));
                        }
                        break;
                    case kNaLang:
                        if (lv.lang.empty()) {
                            WGlyph(w, 0xE774, cx, cyy, 12, fade(kWWhite, oa));
                        } else {
                            WText(w, lv.lang.c_str(), cx - d / 2, cyy - d / 2, d, d, 9.5f,
                                  FontStyleBold, fade(kWWhite, oa), 1);
                        }
                        break;
                    case kNaShot:
                        WGlyph(w, 0xE722, cx, cyy, 12, fade(kWWhite, oa));
                        break;
                    case kNaClipboard:
                        WGlyph(w, 0xE77F, cx, cyy, 12, fade(kWWhite, oa));
                        break;
                    case kNaCamera:
                        if (timing) {
                            WCircle(w, cx, cyy, d, fade(orange, oa));
                            WGlyph(w, 0xE71A, cx, cyy, 11, fade(kWInk, oa));
                        } else {
                            WGlyph(w, 0xE916, cx, cyy, 12, fade(kWWhite, oa));
                        }
                        break;
                    case kNaPrivacy:
                        if (lv.micMuted) {
                            WCircle(w, cx, cyy, d, fade(kWRed, oa));
                            WGlyph(w, 0xEC54, cx, cyy, 12, fade(kWWhite, oa));
                        } else {
                            WGlyph(w, 0xE720, cx, cyy, 12, fade(lv.mic ? micColor : kWWhite, oa));
                        }
                        break;
                }
                WText(w, Tr(kLblEn[i], kLblId[i]), cx - slot / 2, cyy + d / 2 + 4, slot, 13, 8,
                      FontStyleRegular, fade(kWDim, oa), 1);
            }
        }
    }
    addPage = -1;
    {
        const float lx = X + W - 16, ly = H - 11;
        WGlyph(w, g_notch.pinned ? 0xE72E : 0xE785, lx, ly, 7.5f,
               fade(g_notch.pinned ? kWWhite : kWFaint, oa));
        add(lx - 10, ly - 9, 20, 18, kNaPin, 9, 1);
    }
    if (oa >= 1) {
        WHighlight(w, g_notch.hot, g_notch.hover);
    }
}

void NotchRender() {
    if (!g_notch.hwnd) {
        return;
    }
    using namespace Gdiplus;
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(PrimaryMonitor(), &mi)) {
        return;
    }
    const float s = PrimaryDpi() / 96.0f, P = kShadowPad;
    g_notch.s = s;
    float e = std::clamp(g_notch.t, 0.0f, 1.08f);
    float W, H;
    NotchSize(e, &W, &H);
    // Closed it needs little room.
    const bool small = e <= 0 && g_notch.nf <= 0;
    const float WW = small ? kNotchWideW + 2 * P + 40 : kNotchOpenW * 1.08f + 2 * P + 40,
                HH = small ? kNotchH + 2 * P : kNotchOpenH * 1.08f + P + 10;
    const int pw = (int)std::ceil(WW * s), ph = (int)std::ceil(HH * s);
    const float X = (WW - W) / 2;
    const float ec = std::clamp(e, 0.0f, 1.0f);
    const float er = std::max(ec, g_notch.nf * 0.85f);
    const float ear = 7 + 7 * er, R = 9 + 21 * er;
    Bitmap bmp(pw, ph, PixelFormat32bppPARGB);
    Graphics g(&bmp);
    g.SetSmoothingMode(SmoothingModeAntiAlias8x8);
    g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    // A soft shadow under the open panel.
    if (ec > 0.05f) {
        for (int i = 6; i >= 1; i--) {
            GraphicsPath sp;
            float gr = i * 2.2f;
            NotchPath(sp, X - gr, W + 2 * gr, H + gr * 1.4f, ear, R + gr, s);
            SolidBrush sb(Color((BYTE)((16 - i * 2.4f) * ec), 0, 0, 0));
            g.FillPath(&sb, &sp);
        }
    }
    // The same dark glass as the widgets: tint, a soft top sheen and a thin rim.
    GraphicsPath body;
    NotchPath(body, X, W, H, ear, R, s);
    g.SetCompositingMode(CompositingModeSourceCopy);
    // Closed it's black like the real one; open it has the widgets' glass.
    SolidBrush fill(Color((BYTE)std::lround(255 + (kGlassA - 255) * ec), (BYTE)(8 * ec),
                          (BYTE)(8 * ec), (BYTE)(14 * ec)));
    g.FillPath(&fill, &body);
    g.SetCompositingMode(CompositingModeSourceOver);
    if (ec > 0.02f) {
        WGlassEdgeAt(g, body, nullptr, RectF(X * s, 0, W * s, H * s), s, ec);
    }
    {
        WPaint w = WBegin(&g, s);
        g.SetClip(&body);
        NotchDraw(w, X, W, H, ec);
        g.ResetClip();
    }
    ClockImage img;
    if (!WidgetToImage(&bmp, &img)) {
        return;
    }
    POINT pos{(mi.rcMonitor.left + mi.rcMonitor.right - pw) / 2, mi.rcMonitor.top};
    g_notch.box = {pos.x + (int)std::lround(X * s), pos.y,
                   pos.x + (int)std::lround((X + W) * s), pos.y + (int)std::lround(H * s)};
    // The clock and the search field don't show through the open panel.
    if (const bool covers = ec > 0.06f; covers != g_notchCovers) {
        g_notchCovers = covers;
        HWND clock = g_s.desktopClock ? g_clockWnd.load() : nullptr;
        if (clock) {
            ShowWindow(clock, covers ? SW_HIDE : SW_SHOWNOACTIVATE);
            if (!covers) {
                PlaceClockZOrder(clock);
            }
        }
        if (g_widgets) {
            UpdateWidgets(g_widgets, false);
        }
    }
    ShowWidgetImage(g_notch.hwnd, img, pos);
    SetGlassOver(kOverNotch,
                 ec > 0.06f ? std::vector<RECT>{g_notch.box} : std::vector<RECT>{},
                 (int)std::lround(R * s));
}

void NotchZOrder() {
    HWND n = g_notch.hwnd;
    WidgetsState* ws = g_widgets;
    if (!n || !ws) {
        return;
    }
    // Open (or brought up at the top edge): over everything until it closes.
    bool top = (ws->appbar && !ws->fullscreen) || g_notch.open || g_notch.raised ||
               g_notch.nfUntil > GetTickCount64() || g_notch.nf > 0.01f;
    bool isTop = (GetWindowLongPtrW(n, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    if (top) {
        if (!isTop || GetWindow(n, GW_HWNDNEXT) != ws->top) {
            SetWindowPos(n, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
        return;
    }
    if (isTop) {
        SetWindowPos(n, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    // Over our other desktop windows (menu bar, clock), under every app.
    HWND desktop = FindWindowW(L"Progman", nullptr);
    if (!desktop) {
        return;
    }
    HWND above = GetWindow(desktop, GW_HWNDPREV), last = desktop;
    for (int guard = 0; above && guard < 12; guard++) {
        WCHAR cls[64] = L"";
        GetClassNameW(above, cls, ARRAYSIZE(cls));
        if (wcscmp(cls, kClockClass) != 0 && wcscmp(cls, kWidgetClass) != 0 &&
            wcscmp(cls, kNotchClass) != 0) {
            break;
        }
        last = above;
        above = GetWindow(above, GW_HWNDPREV);
    }
    if (last == n) {
        return;  // Already on top of our stack.
    }
    SetWindowPos(n, above ? above : HWND_TOP, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                     SWP_NOSENDCHANGING);
}

void NotchAnimate() {
    if (!g_notch.animating || g_notch.idleOpen) {
        g_notch.animating = true;
        g_notch.idleOpen = false;
        g_notch.tick = GetTickCount64();
        SetTimer(g_notch.hwnd, kNotchAnimTimer, 15, nullptr);
    }
}

void NotchSetOpen(bool open) {
    if (g_notch.open == open) {
        return;
    }
    g_notch.open = open;
    g_notch.hover = -1;
    g_notch.pressed = -1;
    if (open) {
        // Open: over everything (the clock, apps); back down once closed.
        if (!(GetWindowLongPtrW(g_notch.hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
            SetWindowPos(g_notch.hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            g_notch.raised = true;
        }
        NcMediaWork(g_notch.hwnd, 0);
    }
    NotchAnimate();
}

bool NotchPointerInside() {
    POINT pt;
    GetCursorPos(&pt);
    RECT r = g_notch.box;
    InflateRect(&r, (int)(4 * g_notch.s), (int)(4 * g_notch.s));
    return PtInRect(&r, pt) != 0;
}

int NotchHit(LPARAM lp) {
    float x = GET_X_LPARAM(lp) / g_notch.s, y = GET_Y_LPARAM(lp) / g_notch.s - kNotchGap;
    for (int i = (int)g_notch.hot.size() - 1; i >= 0; i--) {
        auto const& r = g_notch.hot[i].r;
        if (x >= r.X && x < r.X + r.Width && y >= r.Y && y < r.Y + r.Height) {
            return i;
        }
    }
    return -1;
}

void NotchShowHud(int kind, int val, ULONGLONG ms = 1600) {
    g_notch.hudKind = kind;
    g_notch.hudVal = val;
    g_notch.hudUntil = GetTickCount64() + ms;
    if (!g_notch.open && g_notch.wide < 1) {
        NotchAnimate();
    } else if (!g_notch.animating || g_notch.idleOpen) {
        NotchRender();
    }
}

void NotchStartTimer(ULONGLONG ms) {
    if (!g_notch.hwnd) {
        return;
    }
    g_notch.timerEnd = GetTickCount64() + ms;
    g_notch.doneUntil = 0;
    NotchAnimate();
    NotchRender();
}

// Scrolling over the notch: the volume, five steps a wheel notch.
void NotchVolumeBy(int pct) {
    int v;
    {
        std::lock_guard<std::mutex> lock(g_liveLock);
        int now = g_live.volume < 0 ? 50 : (g_live.muted ? 0 : g_live.volume);
        v = std::clamp(now + pct, 0, 100);
        g_live.volume = v;
        g_live.muted = v == 0;
    }
    {
        std::lock_guard<std::mutex> lock(g_liveWaitLock);
        g_livePendingVolume = v;
    }
    g_liveWait.notify_all();
    g_notch.lastVol = v;
    g_notch.lastMuted = v == 0;
    NotchShowHud(1, v);
}

void NotchSkip(bool next) {
    const ULONGLONG now = GetTickCount64();
    if (now - g_notch.lastSkip < 700) {
        return;
    }
    g_notch.lastSkip = now;
    NcMediaWork(g_notch.hwnd, next ? kNaNext - kNaPrev + 1 : 1);
    NotchShowHud(next ? 3 : 4, 0, 1200);
}

void NotchRedraw() {
    if (g_notch.hwnd && (!g_notch.animating || g_notch.idleOpen)) {
        NotchRender();
    }
}

struct ShareBox {
    winrt::Windows::Foundation::Collections::IVector<winrt::Windows::Storage::IStorageItem> items;
};

// Share files with the Windows share panel (nearby devices, mail, apps).
void NotchShare(std::vector<std::wstring> paths) {
    HWND h = g_notch.hwnd;
    if (paths.empty() || !h) {
        return;
    }
    BgPost([paths, h] {
        using namespace winrt::Windows::Storage;
        try {
            auto items = winrt::single_threaded_vector<IStorageItem>();
            for (auto const& p : paths) {
                try {
                    DWORD a = GetFileAttributesW(p.c_str());
                    if (a == INVALID_FILE_ATTRIBUTES) {
                        continue;
                    }
                    if (a & FILE_ATTRIBUTE_DIRECTORY) {
                        items.Append(StorageFolder::GetFolderFromPathAsync(p).get());
                    } else {
                        items.Append(StorageFile::GetFileFromPathAsync(p).get());
                    }
                } catch (...) {
                }
            }
            if (!items.Size()) {
                return;
            }
            auto* box = new ShareBox{items};
            if (!PostMessageW(h, kWmShare, 0, (LPARAM)box)) {
                delete box;
            }
        } catch (...) {
        }
    });
}

void NotchShowShare(HWND hwnd, LPARAM lp) {
    using namespace winrt::Windows::ApplicationModel::DataTransfer;
    using namespace winrt::Windows::Storage;
    std::unique_ptr<ShareBox> items((ShareBox*)lp);
    static const GUID kIID_DtmInterop = {
        0x3a3dcd6c, 0x3eab, 0x43dc, {0xbc, 0xde, 0x45, 0x67, 0x1c, 0xe8, 0x00, 0xc8}};
    IDataTransferManagerInterop* interop = nullptr;
    try {
        winrt::hstring cls = L"Windows.ApplicationModel.DataTransfer.DataTransferManager";
        if (FAILED(RoGetActivationFactory((HSTRING)winrt::get_abi(cls), kIID_DtmInterop,
                                          (void**)&interop)) ||
            !interop) {
            return;
        }
        DataTransferManager dtm{nullptr};
        if (SUCCEEDED(interop->GetForWindow(hwnd, winrt::guid_of<DataTransferManager>(),
                                            winrt::put_abi(dtm))) &&
            dtm) {
            if (g_notch.shareToken.value) {
                dtm.DataRequested(g_notch.shareToken);
            }
            auto list = items->items;
            g_notch.shareToken = dtm.DataRequested(
                [list](DataTransferManager const&, DataRequestedEventArgs const& e) {
                    auto d = e.Request().Data();
                    d.Properties().Title(Tr(L"Share files", L"Bagikan file"));
                    d.SetStorageItems(list);
                });
            NotchSetOpen(false);
            interop->ShowShareUIForWindow(hwnd);
        }
    } catch (...) {
    }
    if (interop) {
        interop->Release();
    }
}

// ---- Shelf

const GUID kIID_ImageFactoryX = {
    0xbcc18b79, 0xba16, 0x442f, {0x80, 0xc4, 0x8a, 0x59, 0xc3, 0x0c, 0x46, 0x3b}};
const GUID kBHID_DataObjectX = {
    0xb8c0bd9f, 0xed24, 0x455c, {0x83, 0xe6, 0xd5, 0x39, 0x0c, 0x4f, 0xe8, 0xc4}};
const GUID kCLSID_DragDropHelperX = {
    0x4657278a, 0x411b, 0x11d2, {0x83, 0x9a, 0x00, 0xc0, 0x4f, 0xd9, 0x18, 0xd0}};
const GUID kIID_IDropTargetHelperX = {
    0x4657278b, 0x411b, 0x11d2, {0x83, 0x9a, 0x00, 0xc0, 0x4f, 0xd9, 0x18, 0xd0}};

// The file's thumbnail or icon, as Explorer shows it.
std::shared_ptr<Gdiplus::Bitmap> ShelfIcon(std::wstring const& path, int size = 64) {
    IShellItemImageFactory* f = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, kIID_ImageFactoryX,
                                           (void**)&f)) ||
        !f) {
        return nullptr;
    }
    HBITMAP hb = nullptr;
    HRESULT hr = f->GetImage(SIZE{size, size}, SIIGBF_RESIZETOFIT, &hb);
    f->Release();
    if (FAILED(hr) || !hb) {
        return nullptr;
    }
    BITMAP bm{};
    GetObjectW(hb, sizeof(bm), &bm);
    const int w = bm.bmWidth, h = bm.bmHeight;
    std::shared_ptr<Gdiplus::Bitmap> out;
    if (w > 0 && h > 0 && w <= 8192 && h <= 8192) {
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        std::vector<uint32_t> px((size_t)w * h);
        HDC dc = GetDC(nullptr);
        int got = GetDIBits(dc, hb, 0, h, px.data(), &bi, DIB_RGB_COLORS);
        ReleaseDC(nullptr, dc);
        if (got) {
            bool alpha = false;
            for (uint32_t v : px) {
                if (v >> 24) {
                    alpha = true;
                    break;
                }
            }
            if (!alpha) {
                for (auto& v : px) {
                    v |= 0xFF000000u;
                }
            }
            out = std::make_shared<Gdiplus::Bitmap>(w, h, PixelFormat32bppPARGB);
            Gdiplus::Rect all(0, 0, w, h);
            Gdiplus::BitmapData bd;
            if (out->LockBits(&all, Gdiplus::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) ==
                Gdiplus::Ok) {
                for (int y = 0; y < h; y++) {
                    memcpy((uint8_t*)bd.Scan0 + (size_t)y * bd.Stride, &px[(size_t)y * w],
                           (size_t)w * 4);
                }
                out->UnlockBits(&bd);
            } else {
                out = nullptr;
            }
        }
    }
    DeleteObject(hb);
    return out;
}

void ShelfAdd(std::wstring const& path) {
    for (auto const& it : g_shelf) {
        if (_wcsicmp(it.path.c_str(), path.c_str()) == 0) {
            return;
        }
    }
    if (g_shelf.size() >= kShelfMax) {
        g_shelf.erase(g_shelf.begin());
    }
    ShelfItem it;
    it.path = path;
    PCWSTR slash = wcsrchr(path.c_str(), L'\\');
    if (PCWSTR fs = wcsrchr(path.c_str(), L'/'); fs && (!slash || fs > slash)) {
        slash = fs;
    }
    it.name = slash ? slash + 1 : path;
    try {
        it.icon = ShelfIcon(path);
    } catch (...) {
    }
    g_shelf.push_back(std::move(it));
}

// Drag a shelf file out to a folder or an app. A file moved away leaves the
// shelf; a copy or a link keeps it there.
void ShelfDragOut(int i) {
    if (i < 0 || i >= (int)g_shelf.size()) {
        return;
    }
    const std::wstring path = g_shelf[i].path;
    IShellItem* item = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, kIID_IShellItemX,
                                           (void**)&item)) ||
        !item) {
        return;
    }
    IDataObject* obj = nullptr;
    item->BindToHandler(nullptr, kBHID_DataObjectX, IID_IDataObject, (void**)&obj);
    item->Release();
    if (!obj) {
        return;
    }
    DWORD eff = DROPEFFECT_NONE;
    g_notch.draggingOut = true;
    SHDoDragDrop(g_notch.hwnd, obj, nullptr, DROPEFFECT_COPY | DROPEFFECT_MOVE | DROPEFFECT_LINK,
                 &eff);
    g_notch.draggingOut = false;
    obj->Release();
    if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        std::erase_if(g_shelf, [&](ShelfItem const& it) { return it.path == path; });
    }
    NotchRender();
}

struct NotchDropTarget : IDropTarget {
    LONG ref = 1;
    bool ok = false;
    IDropTargetHelper* helper = nullptr;

    ~NotchDropTarget() {
        if (helper) {
            helper->Release();
        }
    }
    STDMETHODIMP QueryInterface(REFIID riid, void** pp) override {
        if (riid == IID_IUnknown || riid == IID_IDropTarget) {
            *pp = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *pp = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&ref); }
    STDMETHODIMP_(ULONG) Release() override {
        LONG r = InterlockedDecrement(&ref);
        if (!r) {
            delete this;
        }
        return r;
    }
    DWORD Effect(DWORD allowed) const {
        if (!ok) {
            return DROPEFFECT_NONE;
        }
        if (allowed & DROPEFFECT_COPY) {
            return DROPEFFECT_COPY;
        }
        return allowed & DROPEFFECT_LINK;
    }
    STDMETHODIMP DragEnter(IDataObject* obj, DWORD, POINTL pt, DWORD* eff) override {
        FORMATETC fe{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        ok = !g_notch.draggingOut && obj && obj->QueryGetData(&fe) == S_OK;
        *eff = Effect(*eff);
        if (ok) {
            g_notch.dragOver = true;
            g_notch.outSince = 0;
            NotchSetPage(1);
            if (!g_notch.open) {
                NotchSetOpen(true);
            } else {
                NotchRender();
            }
        }
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->DragEnter(g_notch.hwnd, obj, &p, *eff);
        }
        return S_OK;
    }
    STDMETHODIMP DragOver(DWORD, POINTL pt, DWORD* eff) override {
        *eff = Effect(*eff);
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->DragOver(&p, *eff);
        }
        return S_OK;
    }
    STDMETHODIMP DragLeave() override {
        if (helper) {
            helper->DragLeave();
        }
        if (g_notch.dragOver) {
            g_notch.dragOver = false;
            NotchRender();
        }
        return S_OK;
    }
    STDMETHODIMP Drop(IDataObject* obj, DWORD, POINTL pt, DWORD* eff) override {
        *eff = Effect(*eff);
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->Drop(obj, &p, *eff);
        }
        g_notch.dragOver = false;
        if (ok && obj) {
            FORMATETC fe{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
            STGMEDIUM med{};
            if (SUCCEEDED(obj->GetData(&fe, &med))) {
                HDROP drop = (HDROP)med.hGlobal;
                UINT n = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
                POINT dp{pt.x, pt.y};
                const bool share = g_notch.page == 1 && PtInRect(&g_notch.shareScr, dp);
                std::vector<std::wstring> files;
                for (UINT i = 0; i < n && i < kShelfMax; i++) {
                    WCHAR file[MAX_PATH * 2] = L"";
                    if (DragQueryFileW(drop, i, file, ARRAYSIZE(file))) {
                        if (share) {
                            files.push_back(file);
                        } else {
                            ShelfAdd(file);
                        }
                    }
                }
                ReleaseStgMedium(&med);
                if (share) {
                    NotchShare(files);
                }
            }
        }
        g_notch.outSince = 0;
        NotchRender();
        return S_OK;
    }
};

void NotchAction(int act) {
    if (act >= kNaShelf) {
        int i = act - kNaShelf;
        if (i < (int)g_shelf.size()) {
            ShellExecuteW(nullptr, L"open", g_shelf[i].path.c_str(), nullptr, nullptr,
                          SW_SHOWNORMAL);
        }
        return;
    }
    switch (act) {
        case kNaShelfClear:
            g_shelf.clear();
            NotchRender();
            return;
        case kNaPage0:
        case kNaPage1:
            NotchSetPage(act == kNaPage1 ? 1 : 0);
            return;
        case kNaPage2:
            NotchSetPage(g_notch.page == 2 ? 0 : 2);
            return;
        case kNaMirror:
            MirrorSet(!g_mirror.on);
            NotchRender();
            return;
        case kNaPin:
            g_notch.pinned = !g_notch.pinned;
            NotchRender();
            return;
        case kNaShare: {
            std::vector<std::wstring> paths;
            for (auto const& it : g_shelf) {
                paths.push_back(it.path);
            }
            NotchShare(paths);
            return;
        }
        case kNaCalendar:
            NotchSetOpen(false);
            OpenPopover(kPopCal);
            break;
        case kNaPrev:
        case kNaToggle:
        case kNaNext: {
            bool has;
            {
                std::lock_guard<std::mutex> lock(g_ncLock);
                has = g_ncMedia.has;
            }
            if (!has && act == kNaToggle) {
                NotchSetOpen(false);
                OpenSpotify();
            } else if (has) {
                NcMediaWork(g_notch.hwnd, act - kNaPrev + 1);
            }
            break;
        }
        case kNaSpotify:
            NotchSetOpen(false);
            OpenSpotify();
            break;
        case kNaUpdate: {
            // All in place: no Settings page.
            const ULONGLONG now = GetTickCount64();
            bool reboot;
            {
                std::lock_guard<std::mutex> lock(g_liveLock);
                reboot = g_live.reboot;
            }
            if (reboot) {
                NotchSetOpen(false);
                if (ConfirmPower(L"Restart now to finish installing updates?")) {
                    RestartForUpdate();
                }
            } else {
                g_notch.updBusyUntil = now + 3 * 60 * 1000;
                g_updNextCheck = now + 60 * 1000;
                // On the background worker: the update steps take a while
                // and would hold up the live-status readings.
                if (!BgPost([] { StartWindowsUpdate(); })) {
                    QueueLiveCommand(kActUpdateNow);
                }
            }
            NotchRender();
            break;
        }
        case kNaLang: {
            std::wstring next = NextKeyboardLang();
            if (!next.empty()) {
                std::lock_guard<std::mutex> lock(g_liveLock);
                g_live.lang = next;
            }
            NotchRender();
            break;
        }
        case kNaPrivacy:
            {
                std::lock_guard<std::mutex> lock(g_liveLock);
                g_live.micMuted = !g_live.micMuted;  // Shown now; the worker confirms.
            }
            QueueLiveCommand(kActMicMute);
            NotchRender();
            break;
        case kNaShot:
            // A full screenshot (saved to Pictures\Screenshots and copied),
            // once the notch is out of the way.
            NotchSetOpen(false);
            SetTimer(g_notch.hwnd, kNotchShotTimer, 450, nullptr);
            break;
        case kNaCamera:
            if (g_notch.timerEnd > GetTickCount64()) {
                g_notch.timerEnd = 0;  // Stop.
            } else {
                g_notch.timerEnd = GetTickCount64() + kNotchTimerMs;
                g_notch.doneUntil = 0;
            }
            NotchRender();
            break;
        case kNaClipboard:
            NotchSetOpen(false);
            PressKeys({VK_LWIN, 'V'});
            break;
    }
}

LRESULT CALLBACK NotchWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == kWmNotif) {
        if (g_notifRing.exchange(false)) {
            NotifPlaySound(NotifItem{});
        }
        if (!g_notch.open && g_notch.nfUntil <= GetTickCount64()) {
            NotchNextNotif();
        }
        return 0;
    }
    if (hwnd != g_notch.hwnd) {
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    switch (msg) {
        case WM_NCHITTEST: {
            // The empty room around the closed notch isn't part of it.
            const POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            return g_notch.t > 0 || g_notch.nf > 0 || PtInRect(&g_notch.box, pt) ? HTCLIENT
                                                                                  : HTTRANSPARENT;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT && g_notch.hover >= 0) {
                SetCursor(LoadCursorW(nullptr, IDC_HAND));
                return TRUE;
            }
            break;
        case WM_MOUSEWHEEL: {
            g_notch.wheelAcc += GET_WHEEL_DELTA_WPARAM(wp);
            int pct = g_notch.wheelAcc * 5 / WHEEL_DELTA;
            if (pct) {
                g_notch.wheelAcc -= pct * WHEEL_DELTA / 5;
                NotchVolumeBy(pct);
            }
            return 0;
        }
        case WM_MOUSEHWHEEL: {
            // Two fingers sideways on the touchpad: next or previous song.
            const ULONGLONG now = GetTickCount64();
            if (now - g_notch.hwheelTick > 400) {
                g_notch.hwheelAcc = 0;
            }
            g_notch.hwheelTick = now;
            g_notch.hwheelAcc += GET_WHEEL_DELTA_WPARAM(wp);
            if (g_notch.open) {
                if (std::abs(g_notch.hwheelAcc) >= WHEEL_DELTA) {
                    NotchSetPage(g_notch.page + (g_notch.hwheelAcc > 0 ? 1 : -1));
                    g_notch.hwheelAcc = 0;
                }
            } else if (std::abs(g_notch.hwheelAcc) >= 2 * WHEEL_DELTA) {
                NotchSkip(g_notch.hwheelAcc > 0);
                g_notch.hwheelAcc = 0;
            }
            return 0;
        }
        case WM_RBUTTONUP: {
            int h = g_notch.t > 0.95f ? NotchHit(lp) : -1;
            if (h >= 0 && h < (int)g_notch.hot.size() && g_notch.hot[h].action >= kNaShelf) {
                size_t i = g_notch.hot[h].action - kNaShelf;
                if (i < g_shelf.size()) {
                    g_shelf.erase(g_shelf.begin() + i);
                    g_notch.hover = -1;
                    NotchRender();
                }
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (g_notch.down) {
                const int dx = GET_X_LPARAM(lp) - g_notch.downPt.x;
                const int dy = GET_Y_LPARAM(lp) - g_notch.downPt.y;
                const int p = g_notch.pressed;
                if (p >= 0 && p < (int)g_notch.hot.size() &&
                    g_notch.hot[p].action >= kNaShelf &&
                    std::abs(dx) + std::abs(dy) > (int)(6 * g_notch.s)) {
                    g_notch.down = false;
                    g_notch.pressed = -1;
                    ReleaseCapture();
                    ShelfDragOut(g_notch.hot[p].action - kNaShelf);
                    return 0;
                }
            }
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);
            if (!NotchPointerInside()) {
                return 0;  // On the shadow, not the glass.
            }
            g_notch.outSince = 0;
            if (!g_notch.open) {
                if (g_notch.nfUntil > GetTickCount64()) {
                    // Pointed at: the notification stays a little longer.
                    g_notch.nfUntil = std::max(g_notch.nfUntil, GetTickCount64() + 2500);
                } else {
                    NotchSetOpen(true);
                }
                return 0;
            }
            int h = g_notch.t > 0.95f ? NotchHit(lp) : -1;
            if (h != g_notch.hover) {
                g_notch.hover = h;
                if (!g_notch.animating || g_notch.idleOpen) {
                    NotchRender();
                }
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (g_notch.hover != -1) {
                g_notch.hover = -1;
                if (!g_notch.animating || g_notch.idleOpen) {
                    NotchRender();
                }
            }
            return 0;
        case WM_LBUTTONDOWN:
            g_notch.pressed = g_notch.t > 0.95f ? NotchHit(lp) : -1;
            g_notch.down = true;
            g_notch.downPt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            SetCapture(hwnd);
            return 0;
        case WM_LBUTTONUP: {
            const bool wasDown = g_notch.down;
            g_notch.down = false;
            if (GetCapture() == hwnd) {
                ReleaseCapture();
            }
            int h = g_notch.t > 0.95f ? NotchHit(lp) : -1;
            int p = g_notch.pressed;
            g_notch.pressed = -1;
            // A sideways swipe with the button held: next / previous song.
            if (wasDown) {
                const int dx = GET_X_LPARAM(lp) - g_notch.downPt.x;
                const int dy = GET_Y_LPARAM(lp) - g_notch.downPt.y;
                if (std::abs(dx) > (int)(40 * g_notch.s) && std::abs(dx) > 2 * std::abs(dy)) {
                    // The content follows the pointer: left shows the shelf.
                    NotchSetPage(g_notch.page + (dx < 0 ? 1 : -1));
                    return 0;
                }
            }
            if (h >= 0 && h == p && h < (int)g_notch.hot.size()) {
                NotchAction(g_notch.hot[h].action);
            } else if (!g_notch.open && g_notch.nfUntil > GetTickCount64()) {
                NotifOpen();
            } else if (!g_notch.open && NotchPointerInside()) {
                NotchSetOpen(true);
            }
            return 0;
        }
        case WM_TIMER:
            if (wp == kNotchAnimTimer) {
                ULONGLONG now = GetTickCount64();
                // Close once the pointer has been away a moment.
                if (g_notch.open && !NotchPointerInside() && !g_notch.dragOver &&
                    !g_notch.pinned && GetCapture() != hwnd) {
                    if (!g_notch.outSince) {
                        g_notch.outSince = now;
                    } else if (now - g_notch.outSince > 350) {
                        g_notch.open = false;
                        g_notch.hover = -1;
                        NotchAnimate();
                    }
                } else {
                    g_notch.outSince = 0;
                }
                float dt = std::clamp((now - g_notch.tick) / 1000.0f, 0.001f, 0.05f);
                g_notch.tick = now;
                float target = g_notch.open ? 1.0f : 0.0f;
                for (int k = 0; k < 4; k++) {
                    float h = dt / 4;
                    // A little bouncier opening, a calm close.
                    float damp = g_notch.open ? 19.0f : 26.0f;
                    float a = 280.0f * (target - g_notch.t) - damp * g_notch.v;
                    g_notch.v += a * h;
                    g_notch.t += g_notch.v * h;
                }
                g_notch.t = std::max(g_notch.t, 0.0f);
                // Live activity: the closed notch eases wider or back.
                bool act;
                {
                    std::lock_guard<std::mutex> lock(g_ncLock);
                    act = NotchActivity(g_ncMedia);
                }
                float wt = act ? 1.0f : 0.0f;
                g_notch.wide += (wt - g_notch.wide) * std::min(1.0f, dt * 9);
                if (std::fabs(g_notch.wide - wt) < 0.003f) {
                    g_notch.wide = wt;
                }
                const float nt = NotifTarget();
                g_notch.nf += (nt - g_notch.nf) * std::min(1.0f, dt * 10);
                if (std::fabs(g_notch.nf - nt) < 0.003f) {
                    g_notch.nf = nt;
                }
                const float pt = (float)g_notch.page;
                g_notch.pageT += (pt - g_notch.pageT) * std::min(1.0f, dt * 13);
                if (std::fabs(g_notch.pageT - pt) < 0.004f) {
                    g_notch.pageT = pt;
                }
                bool settled = std::fabs(g_notch.t - target) < 0.002f &&
                               std::fabs(g_notch.v) < 0.01f && g_notch.wide == wt &&
                               g_notch.nf == nt &&
                               g_notch.pageT == pt;
                if (settled) {
                    g_notch.t = target;
                    g_notch.v = 0;
                }
                if (!g_notch.idleOpen) {
                    NotchRender();
                }
                if (settled && !g_notch.open && g_notch.nf == 0 && !g_notch.nfUntil) {
                    NotchZOrder();
                }
                if (settled && !g_notch.open) {
                    MirrorSet(false);
                    g_notch.raised = false;
                    g_notch.page = 0;
                    g_notch.pageT = 0;
                    KillTimer(hwnd, kNotchAnimTimer);
                    g_notch.animating = false;
                    g_notch.idleOpen = false;
                    NotchZOrder();
                } else if (settled && !g_notch.idleOpen) {
                    // Open and still: only watch for the pointer leaving.
                    g_notch.idleOpen = true;
                    SetTimer(hwnd, kNotchAnimTimer, 80, nullptr);
                }
            } else if (wp == kNotchMediaTimer) {
                NcMediaWork(hwnd, 0);
                if (!g_notch.animating || g_notch.idleOpen) {
                    NotchRender();  // Update and privacy state.
                }
            } else if (wp == kNotchBarsTimer) {
                bool playing;
                {
                    std::lock_guard<std::mutex> lock(g_ncLock);
                    playing = g_ncMedia.has && g_ncMedia.playing;
                }
                const ULONGLONG now = GetTickCount64();
                bool redraw = false;
                if (g_notch.timerEnd && now >= g_notch.timerEnd) {
                    g_notch.timerEnd = 0;
                    g_notch.doneUntil = now + 6000;
                    MessageBeep(MB_ICONASTERISK);
                    redraw = true;
                }
                int sec = (int)(now / 1000);
                if ((g_notch.timerEnd || g_notch.doneUntil) &&
                    sec != g_notch.shownSecond) {
                    g_notch.shownSecond = sec;
                    if (g_notch.doneUntil && now >= g_notch.doneUntil) {
                        g_notch.doneUntil = 0;
                    }
                    redraw = true;
                }
                if (playing && !g_notch.timerEnd && !g_notch.doneUntil) {
                    g_notch.phase++;
                    redraw = true;
                }
                // Charger plugged in: a short charging activity.
                SYSTEM_POWER_STATUS ps{};
                if (GetSystemPowerStatus(&ps) && ps.ACLineStatus <= 1) {
                    if (g_notch.lastAc == 0 && ps.ACLineStatus == 1) {
                        g_notch.chargeUntil = now + 3500;
                    }
                    g_notch.lastAc = ps.ACLineStatus;
                }
                if (g_notch.nfUntil && now >= g_notch.nfUntil) {
                    g_notch.nfUntil = 0;
                    NotchAnimate();
                }
                if (!g_notch.open && !g_notch.nfUntil) {
                    NotchNextNotif();
                }
                if (g_notch.chargeUntil && now >= g_notch.chargeUntil) {
                    g_notch.chargeUntil = 0;
                }
                {
                    bool act;
                    {
                        std::lock_guard<std::mutex> lock(g_ncLock);
                        act = NotchActivity(g_ncMedia);
                    }
                    if ((act ? 1.0f : 0.0f) != g_notch.wide || NotifTarget() != g_notch.nf) {
                        NotchAnimate();
                    }
                }
                if (g_notch.open && playing) {
                    redraw = true;  // Song progress.
                }
                // Events: read the Windows calendar now and then; announce one
                // that starts now.
                if (!g_notch.evReadTick || now - g_notch.evReadTick > 5 * 60 * 1000) {
                    g_notch.evReadTick = now;
                    BgPost([] { EvReadStore(); });
                }
                {
                    const ULONGLONG nf = NowFt();
                    if (!g_notch.evChecked) {
                        g_notch.evChecked = nf;
                    }
                    for (auto const& ev : AllEvents()) {
                        if (!ev.allDay && ev.ft > g_notch.evChecked && ev.ft <= nf) {
                            g_notch.alertText = ev.title;
                            g_notch.alertUntil = now + 12000;
                            MessageBeep(MB_ICONASTERISK);
                            NotchAnimate();
                        }
                    }
                    g_notch.evChecked = nf;
                    if (g_notch.alertUntil && now >= g_notch.alertUntil) {
                        g_notch.alertUntil = 0;
                        redraw = true;
                    }
                }
                // Volume or brightness changed (keys, Quick Settings ...): the HUD.
                {
                    int vol, br;
                    bool mu;
                    {
                        std::lock_guard<std::mutex> lock(g_liveLock);
                        vol = g_live.volume;
                        mu = g_live.muted;
                        br = g_live.brightness;
                    }
                    if (vol >= 0) {
                        if (g_notch.lastVol >= 0 &&
                            (vol != g_notch.lastVol || mu != g_notch.lastMuted)) {
                            NotchShowHud(1, mu ? 0 : vol);
                        }
                        g_notch.lastVol = vol;
                        g_notch.lastMuted = mu;
                    }
                    if (br >= 0) {
                        if (g_notch.lastBright >= 0 && br != g_notch.lastBright) {
                            NotchShowHud(2, br);
                        }
                        g_notch.lastBright = br;
                    }
                    if (g_notch.hudUntil && now >= g_notch.hudUntil) {
                        g_notch.hudUntil = 0;
                        redraw = true;
                    }
                }
                // Pointer at the very top edge over the notch (dragging a file,
                // say): bring the notch over the apps; back under once done.
                {
                    POINT cp;
                    GetCursorPos(&cp);
                    const RECT b = g_notch.box;
                    const bool atEdge = cp.y <= b.top + 2 && cp.x >= b.left && cp.x < b.right;
                    const bool isTop =
                        (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
                    if (atEdge && !isTop) {
                        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                        g_notch.raised = true;
                    } else if (g_notch.raised && !g_notch.open && !g_notch.animating &&
                               !g_notch.dragOver && !NotchPointerInside()) {
                        g_notch.raised = false;
                        NotchZOrder();
                    }
                }
                if (redraw && (!g_notch.animating || g_notch.idleOpen)) {
                    NotchRender();
                }
            } else if (wp == kNotchShotTimer) {
                KillTimer(hwnd, kNotchShotTimer);
                PressKeys({VK_LWIN, VK_SNAPSHOT});
            }
            return 0;
        case kWmPopMedia:
            if (!g_notch.animating || g_notch.idleOpen) {
                NotchRender();
            }
            return 0;
        case kWmMirror:
            g_mirror.fresh = false;
            if (g_mirror.failed) {
                // No camera this way: the Camera app instead.
                g_mirror.failed = false;
                OpenTarget(L"microsoft.windows.camera:");
            }
            if (g_notch.open && (!g_notch.animating || g_notch.idleOpen)) {
                NotchRender();
            }
            return 0;
        case kWmShare:
            NotchShowShare(hwnd, lp);
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            NotchRender();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void CreateNotch() {
    if (!g_s.notch || g_notch.hwnd) {
        return;
    }
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = NotchWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = kNotchClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    g_notch = NotchState{};
    g_notch.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                   kNotchClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                                   g_hInst, nullptr);
    if (!g_notch.hwnd) {
        return;
    }
    NotchRender();
    NotchZOrder();
    LoadLocalEvents();
    // Files can be dropped on the notch (OLE, on this thread).
    g_notch.oleOk = SUCCEEDED(OleInitialize(nullptr));
    if (g_notch.oleOk) {
        auto* dt = new NotchDropTarget;
        CoCreateInstance(kCLSID_DragDropHelperX, nullptr, CLSCTX_INPROC_SERVER,
                         kIID_IDropTargetHelperX, (void**)&dt->helper);
        RegisterDragDrop(g_notch.hwnd, dt);
        dt->Release();
    }
    SetTimer(g_notch.hwnd, kNotchMediaTimer, 2500, nullptr);
    SetTimer(g_notch.hwnd, kNotchBarsTimer, 160, nullptr);
    NcMediaWork(g_notch.hwnd, 0);
    NotifStart(g_notch.hwnd);
}

void DestroyNotch() {
    NotifStop();
    g_notchCovers = false;
    g_over3[kOverNotch] = {};
    if (g_mirror.on) {
        g_mirror.on = false;
        // Closed right here: the worker may be gone already.
        try {
            std::lock_guard<std::mutex> lock(g_mirror.lock);
            if (g_mirror.reader) {
                g_mirror.reader.Close();
                g_mirror.reader = nullptr;
            }
            if (g_mirror.cap) {
                g_mirror.cap.Close();
                g_mirror.cap = nullptr;
            }
        } catch (...) {
        }
    }
    if (g_notch.hwnd) {
        if (g_notch.oleOk) {
            RevokeDragDrop(g_notch.hwnd);
        }
        DestroyWindow(g_notch.hwnd);
        g_notch.hwnd = nullptr;
    }
    if (g_notch.oleOk) {
        g_notch.oleOk = false;
        OleUninitialize();
    }
    // Pictures go before GDI+ does.
    g_shelf.clear();
    {
        std::lock_guard<std::mutex> lock(g_ncLock);
        g_ncMedia.art = nullptr;
    }
    UnregisterClassW(kNotchClass, g_hInst);
}

////////////////////////////////////////////////////////////////////////////////
// App switcher (Alt+Tab) and Quick Look (Space in File Explorer).
// A thread of its own watches the keys and only passes them on, so a slow
// preview never delays typing. The switcher runs on the clock thread, the
// preview on its own.

const wchar_t kSwitchClass[] = L"WindhawkMacTahoeSwitcher";
const wchar_t kLookClass[] = L"WindhawkMacTahoeQuickLook";
enum { kSwNext = 1, kSwPrev, kSwWinNext, kSwWinPrev, kSwCommit, kSwCancel };

struct SwApp {
    std::wstring key, path, name;
    std::vector<HWND> wins;  // Most recently used first.
    int cur = 0;
    bool picked = false;  // The user is going through its windows.
};
struct SwState {
    HWND hwnd = nullptr;
    std::vector<SwApp> apps;
    int sel = 0;
    float s = 1, cell = 84;
    POINT pos{}, mouse{};
};
[[clang::no_destroy]] SwState g_sw;
const float kSwPad = 18, kSwH = 136;

BOOL CALLBACK SwEnum(HWND h, LPARAM lp) {
    const LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    if (!IsWindowVisible(h) || IsCloaked(h) || (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) ||
        (GetWindow(h, GW_OWNER) && !(ex & WS_EX_APPWINDOW)) || !GetWindowTextLengthW(h)) {
        return TRUE;
    }
    WCHAR cls[64] = L"";
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
        !wcscmp(cls, L"Windows.UI.Core.CoreWindow")) {
        return TRUE;
    }
    DWORD pid = 0, inner = 0;
    GetWindowThreadProcessId(h, &pid);
    if (!wcscmp(cls, L"ApplicationFrameWindow")) {
        EnumChildWindows(h, LockFindCore, (LPARAM)&inner);
    }
    SwApp a;
    a.path = ProcessPath(inner ? inner : pid);
    a.key = LockWindowAppId(h);
    if (a.key.empty()) {
        a.key = LockProcessAppId(inner ? inner : pid);
    }
    if (a.key.empty()) {
        a.key = a.path;
    }
    auto& apps = *(std::vector<SwApp>*)lp;
    for (auto& o : apps) {
        if (_wcsicmp(o.key.c_str(), a.key.c_str()) == 0) {
            o.wins.push_back(h);
            return TRUE;
        }
    }
    a.name = AppNameFor(h);
    a.wins.push_back(h);
    apps.push_back(std::move(a));
    return TRUE;
}

void SwClose() {
    if (HWND h = g_sw.hwnd) {
        g_sw.hwnd = nullptr;
        DestroyWindow(h);
    }
    g_sw.apps.clear();
}

void SwRender() {
    using namespace Gdiplus;
    const int n = (int)g_sw.apps.size();
    if (!g_sw.hwnd || !n) {
        return;
    }
    const float s = g_sw.s, P = kShadowPad, cell = g_sw.cell, pw = n * cell + 2 * kSwPad;
    const int W = (int)std::ceil((pw + 2 * P) * s), H = (int)std::ceil((kSwH + 2 * P) * s);
    // Less see-through than the widgets: it has to read over any window.
    auto bmp = WGlassCanvas(W, H, s, {RectF(P, P, pw, kSwH)}, 28, 205);
    Graphics g(bmp.get());
    WPaint w = WBegin(&g, s);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    for (int i = 0; i < n; i++) {
        auto const& a = g_sw.apps[i];
        const float x = P + kSwPad + i * cell, y = P + kSwPad;
        if (i == g_sw.sel) {
            WGlass(w, x, y - 4, cell, cell, 18, Color(56, 255, 255, 255));
        }
        auto ic = SpotIcon(a.key);
        if (!ic || ic->failed || ic->w <= 0) {
            ic = SpotIcon(a.path);
        }
        const float d = cell - 20;
        if (ic && !ic->failed && ic->w > 0) {
            Bitmap ib(ic->w, ic->h, ic->w * 4, PixelFormat32bppPARGB, (BYTE*)ic->px.data());
            g.DrawImage(&ib, RectF((x + 10) * s, (y + 6) * s, d * s, d * s));
        } else {
            WGlyph(w, 0xE71D, x + cell / 2, y + 6 + d / 2, d / 2, kWWhite);
        }
    }
    auto const& a = g_sw.apps[g_sw.sel];
    std::wstring t = a.name;
    if (a.wins.size() > 1) {
        // A locked app doesn't show what its windows are called.
        const std::wstring lock = g_s.appLock ? LockKeyOf(a.wins[a.cur]) : L"";
        WCHAR title[200] = L"";
        if (a.picked && (lock.empty() || g_lock.open.contains(lock))) {
            GetWindowTextW(a.wins[a.cur], title, ARRAYSIZE(title));
        }
        if (title[0]) {
            t = title;
        }
        t += L"  \x2193 " + std::to_wstring(a.cur + 1) + L"/" + std::to_wstring(a.wins.size());
    }
    // Under its icon, but never past the panel's sides.
    const float tw = std::min(pw - 24, 320.0f);
    const float tx = std::clamp(P + kSwPad + (g_sw.sel + 0.5f) * cell - tw / 2, P + 12,
                                P + pw - 12 - tw);
    WText(w, t.c_str(), tx, P + kSwH - 34, tw, 22, 13, FontStyleRegular, kWWhite, 1);
    ClockImage img;
    if (WidgetToImage(bmp.get(), &img)) {
        ShowWidgetImage(g_sw.hwnd, img, g_sw.pos);
    }
}

void SwOpen() {
    g_sw.apps.clear();
    EnumWindows(SwEnum, (LPARAM)&g_sw.apps);
    auto& apps = g_sw.apps;
    if (apps.empty()) {
        return;
    }
    // Always-on-top windows come first in the list whatever was used last: the
    // app in front goes first.
    const HWND fg = GetAncestor(GetForegroundWindow(), GA_ROOTOWNER);
    auto front = std::find_if(apps.begin(), apps.end(), [&](SwApp const& a) {
        return std::find(a.wins.begin(), a.wins.end(), fg) != a.wins.end();
    });
    // The first step then lands on the app before this one, or, from the
    // desktop, on the app used last.
    g_sw.sel = (int)apps.size() - 1;
    if (front != apps.end()) {
        std::rotate(apps.begin(), front, front + 1);
        g_sw.sel = 0;
    }
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(PrimaryMonitor(), &mi);
    const RECT& m = mi.rcMonitor;
    g_sw.s = PrimaryDpi() / 96.0f;
    const float maxW = (m.right - m.left) / g_sw.s * 0.94f - 2 * kSwPad;
    g_sw.cell = std::min(84.0f, maxW / apps.size());
    const float pw = apps.size() * g_sw.cell + 2 * (kSwPad + kShadowPad);
    g_sw.pos = {(LONG)((m.left + m.right - pw * g_sw.s) / 2),
                (LONG)((m.top + m.bottom - (kSwH + 2 * kShadowPad) * g_sw.s) / 2)};
    GetCursorPos(&g_sw.mouse);
    g_sw.hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, kSwitchClass,
        L"App switcher", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, g_hInst, nullptr);
    if (g_sw.hwnd) {
        // A quick Alt+Tab just switches, without the panel flashing up.
        SetTimer(g_sw.hwnd, 1, 110, nullptr);
    }
}

void SwCommit() {
    HWND h = nullptr;
    if (g_sw.hwnd && g_sw.sel < (int)g_sw.apps.size()) {
        h = g_sw.apps[g_sw.sel].wins[g_sw.apps[g_sw.sel].cur];
    }
    SwClose();
    if (!h || !IsWindow(h)) {
        return;
    }
    if (IsIconic(h)) {
        ShowWindowAsync(h, SW_RESTORE);
    }
    const HWND top = GetLastActivePopup(h);
    INPUT input{};  // An empty input lets Windows hand over the focus.
    SendInput(1, &input, sizeof(INPUT));
    if (!SetForegroundWindow(top)) {
        SwitchToThisWindow(top, TRUE);
    }
}

void SwCommand(int cmd) {
    if (cmd == kSwCommit) {
        SwCommit();
        return;
    }
    if (cmd == kSwCancel) {
        SwClose();
        return;
    }
    if (!g_sw.hwnd) {
        SwOpen();
        if (!g_sw.hwnd) {
            return;
        }
    }
    const int n = (int)g_sw.apps.size();
    if (cmd == kSwNext || cmd == kSwPrev) {
        g_sw.sel = (g_sw.sel + (cmd == kSwNext ? 1 : n - 1)) % n;
    } else {
        auto& a = g_sw.apps[g_sw.sel];
        const int k = (int)a.wins.size();
        a.cur = (a.cur + (cmd == kSwWinNext ? 1 : k - 1)) % k;
        a.picked = true;
    }
    if (IsWindowVisible(g_sw.hwnd)) {
        SwRender();
    }
}

LRESULT CALLBACK SwWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_TIMER:
            if (hwnd != g_sw.hwnd) {
                return 0;
            }
            // Alt was let go where the keys can't be seen (a UAC prompt).
            if (!(GetAsyncKeyState(VK_MENU) & 0x8000)) {
                SwCommit();
            } else if (!IsWindowVisible(hwnd)) {
                SwRender();
            }
            return 0;
        case WM_MOUSEMOVE:
        case WM_LBUTTONUP: {
            POINT p;
            GetCursorPos(&p);
            // The panel opening under a resting pointer picks nothing.
            if (msg == WM_MOUSEMOVE && p.x == g_sw.mouse.x && p.y == g_sw.mouse.y) {
                return 0;
            }
            g_sw.mouse = p;
            const int i = (int)std::floor((GET_X_LPARAM(lp) / g_sw.s - kShadowPad - kSwPad) /
                                          g_sw.cell);
            if (i < 0 || i >= (int)g_sw.apps.size()) {
                return 0;
            }
            if (i != g_sw.sel) {
                g_sw.sel = i;
                SwRender();
            }
            if (msg == WM_LBUTTONUP) {
                SwCommit();
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ---- Quick Look ------------------------------------------------------------

enum { kQlIcon = 0, kQlImage, kQlText, kQlPdf };
const float kQlTitle = 40;
struct QlState {
    HWND target = nullptr;  // The File Explorer window it belongs to.
    std::wstring path, name, info;
    int kind = kQlIcon;
    float s = 1;
    std::shared_ptr<Gdiplus::Bitmap> img;
    std::wstring text;
    int scroll = 0, textH = 0;
    winrt::Windows::Data::Pdf::PdfDocument pdf{nullptr};
    int page = 0, maxW = 0, maxH = 0, hover = 0, wheel = 0;
    IMFPMediaPlayer* player = nullptr;
    HWND video = nullptr;
    ULONGLONG playAt = 0;
};
[[clang::no_destroy]] QlState g_ql;  // Quick Look thread only.
std::atomic<HWND> g_qlWnd{nullptr};
std::atomic<bool> g_qlShown{false};

// The file selected in an Explorer window's current tab; empty when there is
// none on disk.
std::wstring QlSelection(HWND top) {
    std::wstring r;
    const HWND tab = FindWindowExW(top, nullptr, L"ShellTabWindowClass", nullptr);
    winrt::com_ptr<IShellWindows> wins;
    long n = 0;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_IShellWindows,
                                wins.put_void())) ||
        FAILED(wins->get_Count(&n))) {
        return r;
    }
    for (long i = 0; i < n; i++) {
        VARIANT v{};
        v.vt = VT_I4;
        v.lVal = i;
        winrt::com_ptr<IDispatch> d;
        winrt::com_ptr<IWebBrowserApp> app;
        winrt::com_ptr<IServiceProvider> sp;
        winrt::com_ptr<IShellBrowser> br;
        winrt::com_ptr<IShellView> view;
        winrt::com_ptr<IFolderView2> fv;
        winrt::com_ptr<IShellItemArray> sel;
        winrt::com_ptr<IShellItem> item;
        SHANDLE_PTR h = 0;
        HWND bh = nullptr;
        if (FAILED(wins->Item(v, d.put())) || !d ||
            FAILED(d->QueryInterface(IID_IWebBrowserApp, app.put_void())) ||
            FAILED(app->get_HWND(&h)) || (HWND)h != top ||
            FAILED(d->QueryInterface(IID_IServiceProvider, sp.put_void())) ||
            FAILED(sp->QueryService(SID_STopLevelBrowser, IID_IShellBrowser, br.put_void())) ||
            FAILED(br->GetWindow(&bh)) || (tab && bh != tab)) {
            continue;
        }
        PWSTR p = nullptr;
        if (SUCCEEDED(br->QueryActiveShellView(view.put())) && view &&
            SUCCEEDED(view->QueryInterface(IID_IFolderView2, fv.put_void())) &&
            fv->GetSelection(FALSE, sel.put()) == S_OK && sel &&
            SUCCEEDED(sel->GetItemAt(0, item.put())) &&
            SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &p)) && p) {
            r = p;
        }
        CoTaskMemFree(p);
        break;
    }
    return r;
}

// The start of a text file; false when it isn't text after all.
bool QlReadText(std::wstring const& path, std::wstring* out) {
    // shortcut: shows the first 64 KB, page through the file if longer ones matter.
    std::string b(64 * 1024, 0);
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD got = 0;
    const bool ok = ReadFile(f, b.data(), (DWORD)b.size(), &got, nullptr);
    CloseHandle(f);
    if (!ok) {
        return false;
    }
    const bool cut = got == b.size();
    b.resize(got);
    if (b.starts_with("\xFF\xFE")) {
        out->assign((const wchar_t*)(b.data() + 2), (b.size() - 2) / 2);
    } else {
        if (b.find('\0') != std::string::npos) {
            return false;
        }
        if (b.starts_with("\xEF\xBB\xBF")) {
            b.erase(0, 3);
        }
        // The cut can fall inside a character.
        for (int i = 0; cut && i < 4 && !b.empty() && (b.back() & 0x80); i++) {
            b.pop_back();
        }
        UINT cp = CP_UTF8;
        int n = MultiByteToWideChar(cp, MB_ERR_INVALID_CHARS, b.data(), (int)b.size(), nullptr, 0);
        if (!n && !b.empty()) {
            cp = CP_ACP;
            n = MultiByteToWideChar(cp, 0, b.data(), (int)b.size(), nullptr, 0);
        }
        out->assign(n, 0);
        MultiByteToWideChar(cp, 0, b.data(), (int)b.size(), out->data(), n);
    }
    if (cut) {
        *out += L"\n\x2026";
    }
    return true;
}

std::shared_ptr<Gdiplus::Bitmap> QlPdfPage() {
    auto page = g_ql.pdf.GetPage(g_ql.page);
    const auto sz = page.Size();
    const double k = std::min(g_ql.maxW / sz.Width, g_ql.maxH / sz.Height);
    winrt::Windows::Data::Pdf::PdfPageRenderOptions o;
    o.DestinationWidth((uint32_t)std::max(1.0, sz.Width * k));
    o.DestinationHeight((uint32_t)std::max(1.0, sz.Height * k));
    winrt::Windows::Storage::Streams::InMemoryRandomAccessStream st;
    page.RenderToStreamAsync(st, o).get();
    winrt::Windows::Storage::Streams::DataReader rd(st.GetInputStreamAt(0));
    const uint32_t n = (uint32_t)st.Size();
    rd.LoadAsync(n).get();
    std::vector<uint8_t> px(n);
    rd.ReadBytes(px);
    IStream* is = SHCreateMemStream(px.data(), n);
    if (!is) {
        return nullptr;
    }
    auto b = std::make_shared<Gdiplus::Bitmap>(is);
    is->Release();
    return b->GetLastStatus() == Gdiplus::Ok ? b : nullptr;
}

void QlClear() {
    if (g_ql.player) {
        g_ql.player->Shutdown();
        g_ql.player->Release();
        g_ql.player = nullptr;
    }
    if (g_ql.video) {
        DestroyWindow(g_ql.video);
        g_ql.video = nullptr;
    }
    g_ql.img = nullptr;
    g_ql.pdf = nullptr;
    g_ql.text.clear();
    g_ql.kind = kQlIcon;
    g_ql.page = g_ql.scroll = g_ql.textH = g_ql.wheel = 0;
}

void QlHide() {
    g_qlShown = false;
    if (HWND h = g_qlWnd) {
        KillTimer(h, 1);
        ShowWindow(h, SW_HIDE);
    }
    QlClear();
    g_ql.path.clear();
}

HFONT QlFont() {
    return CreateFontW(-(int)std::lround(13 * g_ql.s), 0, 0, 0, FW_NORMAL, 0, 0, 0,
                       DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Consolas");
}
const UINT kQlTextFmt = DT_WORDBREAK | DT_EXPANDTABS | DT_NOPREFIX | DT_EDITCONTROL;

void QlLoad(std::wstring const& path) {
    QlClear();
    g_ql.path = path;
    g_ql.name = path.substr(path.find_last_of(L'\\') + 1);
    if (g_ql.name.empty()) {
        g_ql.name = path;  // A drive.
    }
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(g_ql.target, MONITOR_DEFAULTTOPRIMARY), &mi);
    const UINT dpi = GetDpiForWindow(g_ql.target);
    const float s = g_ql.s = (dpi ? dpi : PrimaryDpi()) / 96.0f;
    const int bar = (int)std::lround(kQlTitle * s);
    g_ql.maxW = (mi.rcWork.right - mi.rcWork.left) * 7 / 10;
    g_ql.maxH = (mi.rcWork.bottom - mi.rcWork.top) * 8 / 10 - bar;

    WIN32_FILE_ATTRIBUTE_DATA fa{};
    GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa);
    const bool dir = fa.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
    // Not downloaded yet (OneDrive): looking at it shouldn't download it.
    const bool away =
        fa.dwFileAttributes & (FILE_ATTRIBUTE_OFFLINE | 0x00400000 /* RECALL_ON_DATA_ACCESS */);
    SHFILEINFOW fi{};
    SHGetFileInfoW(path.c_str(), 0, &fi, sizeof(fi), SHGFI_TYPENAME);
    g_ql.info = fi.szTypeName;
    if (!dir) {
        WCHAR sz[40] = L"";
        StrFormatByteSizeW(((LONGLONG)fa.nFileSizeHigh << 32) | fa.nFileSizeLow, sz, 40);
        g_ql.info += std::wstring(L"  \x00B7  ") + sz;
    }
    FILETIME lt;
    SYSTEMTIME st;
    WCHAR date[80] = L"";
    if (FileTimeToLocalFileTime(&fa.ftLastWriteTime, &lt) && FileTimeToSystemTime(&lt, &st) &&
        GetDateFormatEx(g_s.langId ? L"id-ID" : L"en-US", 0, &st, L"d MMM yyyy", date, 80,
                        nullptr)) {
        g_ql.info += std::wstring(L"  \x00B7  ") + date;
    }

    const std::wstring low = LowerStr(g_ql.name);
    const size_t dot = low.find_last_of(L'.');
    const std::wstring ext = dot == std::wstring::npos ? L"" : low.substr(dot);
    PERCEIVED type = PERCEIVED_TYPE_UNKNOWN;
    PERCEIVEDFLAG flag;
    if (!dir && !ext.empty()) {
        AssocGetPerceivedType(ext.c_str(), &type, &flag, nullptr);
    }
    static const wchar_t* const kText[] = {
        L".txt",  L".md",   L".json", L".lua", L".luau", L".py",   L".js",  L".ts",  L".tsx",
        L".jsx",  L".css",  L".html", L".xml", L".yml",  L".yaml", L".ini", L".log", L".csv",
        L".c",    L".h",    L".cpp",  L".cs",  L".java", L".ps1",  L".sh",  L".bat", L".srt",
        L".sql",  L".toml", L".cfg",  L".conf", L".rs",  L".go",   L".php", L".svg"};
    const bool texty = type == PERCEIVED_TYPE_TEXT ||
                       std::any_of(std::begin(kText), std::end(kText),
                                   [&](const wchar_t* x) { return ext == x; });
    int W = (int)(480 * s), H = (int)(152 * s);
    if (dir || away) {
        // The card with its details.
    } else if (texty && QlReadText(path, &g_ql.text)) {
        g_ql.kind = kQlText;
        W = std::min(g_ql.maxW, (int)(720 * s));
        RECT r{0, 0, W - (int)(40 * s), 0};
        HDC dc = GetDC(nullptr);
        HFONT f = QlFont();
        HGDIOBJ old = SelectObject(dc, f);
        DrawTextW(dc, g_ql.text.c_str(), -1, &r, kQlTextFmt | DT_CALCRECT);
        SelectObject(dc, old);
        DeleteObject(f);
        ReleaseDC(nullptr, dc);
        g_ql.textH = r.bottom + (int)(32 * s);
        H = std::clamp(g_ql.textH, (int)(160 * s), g_ql.maxH);
    } else if (ext == L".pdf") {
        try {
            auto file = winrt::Windows::Storage::StorageFile::GetFileFromPathAsync(path).get();
            g_ql.pdf = winrt::Windows::Data::Pdf::PdfDocument::LoadFromFileAsync(file).get();
            g_ql.img = QlPdfPage();
        } catch (...) {
        }
        g_ql.kind = g_ql.img ? kQlPdf : kQlIcon;
    } else if (type == PERCEIVED_TYPE_IMAGE || type == PERCEIVED_TYPE_VIDEO) {
        g_ql.img = ShelfIcon(path, std::max(g_ql.maxW, g_ql.maxH));
        g_ql.kind = g_ql.img ? kQlImage : kQlIcon;
    }
    const bool video = type == PERCEIVED_TYPE_VIDEO && g_ql.kind == kQlImage;
    const bool audio = type == PERCEIVED_TYPE_AUDIO && !away;
    if (g_ql.img) {
        const double iw = std::max(1u, g_ql.img->GetWidth()),
                     ih = std::max(1u, g_ql.img->GetHeight());
        double k = std::min(g_ql.maxW / iw, g_ql.maxH / ih);
        if (!video) {  // A video's picture only gives the shape.
            k = std::min(k, 1.0);
        }
        W = std::max((int)(iw * k), (int)(360 * s));
        H = std::max((int)(ih * k), (int)(160 * s));
    }
    if (g_ql.kind == kQlIcon) {
        g_ql.img = ShelfIcon(path, (int)(96 * s));
    }
    const RECT& wa = mi.rcWork;
    const HWND hwnd = g_qlWnd;
    H += bar;
    SetWindowPos(hwnd, HWND_TOPMOST, (wa.left + wa.right - W) / 2, (wa.top + wa.bottom - H) / 2, W,
                 H, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    if (video || audio) {
        using Make_t = HRESULT(STDAPICALLTYPE*)(LPCWSTR, BOOL, MFP_CREATION_OPTIONS,
                                                IMFPMediaPlayerCallback*, HWND, IMFPMediaPlayer**);
        static Make_t make = (Make_t)GetProcAddress(
            LoadLibraryExW(L"mfplay.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32),
            "MFPCreateMediaPlayer");
        if (video) {
            g_ql.video = CreateWindowExW(0, L"Static", L"", WS_CHILD | WS_VISIBLE | SS_BLACKRECT, 0,
                                         bar, W, H - bar, hwnd, nullptr, g_hInst, nullptr);
        }
        if (make && SUCCEEDED(make(path.c_str(), TRUE, MFP_OPTION_NONE, nullptr, g_ql.video,
                                   &g_ql.player))) {
            g_ql.playAt = GetTickCount64();
        } else if (g_ql.video) {
            DestroyWindow(g_ql.video);
            g_ql.video = nullptr;
        }
    }
    InvalidateRect(hwnd, nullptr, FALSE);
}

// 1 the close button, 2 the Open button, 0 anything else.
int QlHit(HWND hwnd, LPARAM lp) {
    RECT c;
    GetClientRect(hwnd, &c);
    const float x = GET_X_LPARAM(lp) / g_ql.s, y = GET_Y_LPARAM(lp) / g_ql.s;
    if (y >= kQlTitle) {
        return 0;
    }
    return x < 40 ? 1 : x > c.right / g_ql.s - 80 ? 2 : 0;
}

void QlPaint(HWND hwnd, HDC dc) {
    using namespace Gdiplus;
    RECT c;
    GetClientRect(hwnd, &c);
    HDC mem = CreateCompatibleDC(dc);
    HBITMAP hb = CreateCompatibleBitmap(dc, c.right, c.bottom);
    HGDIOBJ old = SelectObject(mem, hb);
    const float s = g_ql.s, Wd = c.right / s;
    const int bar = (int)std::lround(kQlTitle * s);
    {
        Graphics g(mem);
        g.Clear(Color(255, 16, 17, 21));
        WPaint w = WBegin(&g, s);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        if (g_ql.kind == kQlIcon) {
            const float mid = (kQlTitle + c.bottom / s) / 2;
            if (g_ql.img) {
                const float iw = (float)g_ql.img->GetWidth(), ih = (float)g_ql.img->GetHeight();
                const float k = std::min(1.0f, 96 * s / std::max(iw, ih));
                g.DrawImage(g_ql.img.get(), RectF(72 * s - iw * k / 2, mid * s - ih * k / 2,
                                                  iw * k, ih * k));
            }
            WText(w, g_ql.name.c_str(), 136, mid - 26, Wd - 152, 26, 16, FontStyleBold, kWWhite);
            WText(w, g_ql.info.c_str(), 136, mid + 2, Wd - 152, 22, 11.5f, FontStyleRegular,
                  kWDim);
        } else if (g_ql.img && !g_ql.video) {
            const float iw = (float)g_ql.img->GetWidth(), ih = (float)g_ql.img->GetHeight();
            const float aw = (float)c.right, ah = (float)(c.bottom - bar);
            const float k = std::min({1.0f, aw / iw, ah / ih});
            g.DrawImage(g_ql.img.get(), RectF((aw - iw * k) / 2, bar + (ah - ih * k) / 2, iw * k,
                                              ih * k));
        }
    }
    if (g_ql.kind == kQlText) {
        HFONT f = QlFont();
        const int save = SaveDC(mem);
        SelectObject(mem, f);
        SetBkMode(mem, TRANSPARENT);
        SetTextColor(mem, RGB(228, 228, 234));
        RECT r{(int)(20 * s), bar + (int)(12 * s) - g_ql.scroll, c.right - (int)(20 * s), c.bottom};
        IntersectClipRect(mem, 0, bar, c.right, c.bottom);
        DrawTextW(mem, g_ql.text.c_str(), -1, &r, kQlTextFmt);
        RestoreDC(mem, save);
        DeleteObject(f);
    }
    {
        Graphics g(mem);
        WPaint w = WBegin(&g, s);
        WFill(w, 0, 0, Wd, kQlTitle, 0, Color(255, 40, 41, 58));
        WGlass(w, 11, kQlTitle / 2 - 10, 20, 20, 10, Color(g_ql.hover == 1 ? 90 : 40, 255, 255, 255));
        WGlyph(w, 0xE711, 21, kQlTitle / 2, 9, kWWhite);
        std::wstring t = g_ql.name;
        if (g_ql.kind == kQlPdf) {
            t += L"   " + std::to_wstring(g_ql.page + 1) + L" / " +
                 std::to_wstring(g_ql.pdf.PageCount());
        }
        WText(w, t.c_str(), 84, 0, Wd - 168, kQlTitle, 12.5f, FontStyleBold, kWWhite, 1);
        WGlass(w, Wd - 72, 8, 62, 24, 12, Color(g_ql.hover == 2 ? 90 : 40, 255, 255, 255));
        WText(w, Tr(L"Open", L"Buka"), Wd - 72, 8, 62, 24, 11.5f, FontStyleRegular, kWWhite, 1);
    }
    BitBlt(dc, 0, 0, c.right, c.bottom, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old);
    DeleteObject(hb);
    DeleteDC(mem);
}

LRESULT CALLBACK QlWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            QlPaint(hwnd, dc);
            EndPaint(hwnd, &ps);
            if (g_ql.player && g_ql.video) {
                g_ql.player->UpdateVideo();
            }
            return 0;
        }
        case kWmQuickLook: {  // wParam: the File Explorer window; 0 closes.
            if (!wp || g_qlShown) {
                QlHide();
                return 0;
            }
            const std::wstring p = QlSelection((HWND)wp);
            if (!p.empty() && GetForegroundWindow() == (HWND)wp) {
                g_ql.target = (HWND)wp;
                g_qlShown = true;
                QlLoad(p);
                SetTimer(hwnd, 1, 120, nullptr);
            }
            return 0;
        }
        case WM_TIMER: {
            // The arrow keys still go to File Explorer: the preview follows its
            // selection, and goes away when another window comes to the front
            // (the app lock too).
            if (GetForegroundWindow() != g_ql.target) {
                QlHide();
                return 0;
            }
            const std::wstring p = QlSelection(g_ql.target);
            if (!p.empty() && p != g_ql.path) {
                QlLoad(p);
                return 0;
            }
            MFP_MEDIAPLAYER_STATE st;
            if (g_ql.video && GetTickCount64() - g_ql.playAt > 2500 &&
                SUCCEEDED(g_ql.player->GetState(&st)) && st == MFP_MEDIAPLAYER_STATE_EMPTY) {
                // Windows can't play it: its picture instead of a black box.
                DestroyWindow(g_ql.video);
                g_ql.video = nullptr;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            const int d = GET_WHEEL_DELTA_WPARAM(wp);
            if (g_ql.kind == kQlText) {
                RECT c;
                GetClientRect(hwnd, &c);
                const int most = g_ql.textH - (c.bottom - (int)(kQlTitle * g_ql.s));
                g_ql.scroll = std::clamp(g_ql.scroll - (int)(d * 0.6f * g_ql.s), 0,
                                         std::max(0, most));
            } else if (g_ql.kind == kQlPdf) {
                g_ql.wheel += d;
                const int step = -g_ql.wheel / WHEEL_DELTA;
                g_ql.wheel += step * WHEEL_DELTA;
                const int to = std::clamp(g_ql.page + step, 0, (int)g_ql.pdf.PageCount() - 1);
                if (to == g_ql.page) {
                    return 0;
                }
                g_ql.page = to;
                try {
                    if (auto b = QlPdfPage()) {
                        g_ql.img = b;
                    }
                } catch (...) {
                }
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        case WM_MOUSEMOVE: {
            const int h = QlHit(hwnd, lp);
            if (h != g_ql.hover) {
                g_ql.hover = h;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&t);
            return 0;
        }
        case WM_MOUSELEAVE:
            g_ql.hover = 0;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_LBUTTONUP: {
            const int h = QlHit(hwnd, lp);
            if (h) {
                const std::wstring p = g_ql.path;
                QlHide();
                if (h == 2) {
                    OpenTarget(p.c_str());
                }
            } else if (g_ql.player) {
                MFP_MEDIAPLAYER_STATE st;
                if (SUCCEEDED(g_ql.player->GetState(&st))) {
                    st == MFP_MEDIAPLAYER_STATE_PLAYING ? g_ql.player->Pause()
                                                        : g_ql.player->Play();
                }
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// Asked for from the keys thread; answered here, on the clock thread, because
// it knows what's locked: File Explorer has to be unlocked first.
void QlAsk(HWND top) {
    if (g_lock.hwnd) {
        return;
    }
    if (g_s.appLock && !g_s.appLockPassword.empty()) {
        const std::wstring key = LockKeyOf(top);
        if (!key.empty() && !g_lock.open.contains(key)) {
            return;
        }
    }
    if (HWND q = g_qlWnd) {
        PostMessageW(q, kWmQuickLook, (WPARAM)top, 0);
    }
}

// ---- Keys ------------------------------------------------------------------

bool IsExplorerWindow(HWND h);

// The File Explorer window in front when its file list has the keyboard (not
// the search or address field, the folder tree or a name being typed).
HWND FilesInFront() {
    const HWND fg = GetForegroundWindow();
    GUITHREADINFO gi{sizeof(gi)};
    WCHAR cls[64] = L"";
    if (!IsExplorerWindow(fg) || !GetGUIThreadInfo(0, &gi) || !gi.hwndFocus ||
        (gi.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE)) ||
        !GetClassNameW(gi.hwndFocus, cls, ARRAYSIZE(cls)) || wcscmp(cls, L"DirectUIHWND") ||
        !GetClassNameW(GetParent(gi.hwndFocus), cls, ARRAYSIZE(cls)) ||
        wcscmp(cls, L"SHELLDLL_DefView")) {
        return nullptr;
    }
    return fg;
}

LRESULT CALLBACK KeyHookProc(int code, WPARAM wp, LPARAM lp) {
    static bool switching = false;
    static ULONGLONG typed = 0;
    static DWORD held = 0;
    auto* k = (KBDLLHOOKSTRUCT*)lp;
    const HWND clock = g_clockWnd;
    if (code != HC_ACTION || !clock || k->dwExtraInfo == kKeyTag) {
        return CallNextHookEx(nullptr, code, wp, lp);
    }
    const DWORD vk = k->vkCode;
    const bool up = k->flags & LLKHF_UP, alt = k->flags & LLKHF_ALTDOWN;
    const bool isAlt = vk == VK_LMENU || vk == VK_RMENU || vk == VK_MENU;
    auto down = [](int v) { return (GetAsyncKeyState(v) & 0x8000) != 0; };
    if (switching && (isAlt ? up : !alt)) {
        switching = false;
        PostMessageW(clock, kWmSwitch, kSwCommit, 0);
    }
    if (up) {
        if (vk == held) {
            held = 0;
        }
        return CallNextHookEx(nullptr, code, wp, lp);
    }
    if (alt && vk == VK_TAB && g_s.altTab && !down(VK_CONTROL)) {
        if (!switching) {
            // Windows' own switcher knows how to leave a full-screen game.
            QUERY_USER_NOTIFICATION_STATE qs = QUNS_ACCEPTS_NOTIFICATIONS;
            SHQueryUserNotificationState(&qs);
            if (qs == QUNS_RUNNING_D3D_FULL_SCREEN) {
                return CallNextHookEx(nullptr, code, wp, lp);
            }
            switching = true;
            // With Tab taken away, Alt alone would open the app's menu: an
            // unused key in between prevents that.
            INPUT in[2]{};
            in[0].type = in[1].type = INPUT_KEYBOARD;
            in[0].ki.wVk = in[1].ki.wVk = 0xE8;
            in[0].ki.dwExtraInfo = in[1].ki.dwExtraInfo = kKeyTag;
            in[1].ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(2, in, sizeof(INPUT));
        }
        PostMessageW(clock, kWmSwitch, down(VK_SHIFT) ? kSwPrev : kSwNext, 0);
        return 1;
    }
    if (switching) {
        int cmd = 0;
        switch (vk) {
            case VK_RIGHT: cmd = kSwNext; break;
            case VK_LEFT: cmd = kSwPrev; break;
            case VK_DOWN: cmd = kSwWinNext; break;
            case VK_UP: cmd = kSwWinPrev; break;
            case VK_ESCAPE: cmd = kSwCancel; break;
        }
        if (cmd) {
            switching = cmd != kSwCancel;
            PostMessageW(clock, kWmSwitch, cmd, 0);
            return 1;
        }
    }
    const ULONGLONG now = GetTickCount64();
    if (g_s.quickLook && (vk == VK_SPACE || (vk == VK_ESCAPE && g_qlShown)) && !alt &&
        !down(VK_CONTROL) && !down(VK_SHIFT) && !down(VK_LWIN) && !down(VK_RWIN)) {
        // A space right after a letter is part of a name being typed to find it.
        if (const HWND top = now - typed > 1000 ? FilesInFront() : nullptr) {
            if (held == vk) {
                return 1;  // Kept down: repeats do nothing.
            }
            held = vk;
            if (g_qlShown) {
                PostMessageW(g_qlWnd, kWmQuickLook, 0, 0);
            } else {
                PostMessageW(clock, kWmQuickLook, (WPARAM)top, 0);
            }
            return 1;
        }
    }
    if ((vk >= '0' && vk <= 'Z') || (vk == VK_SPACE && now - typed <= 1000)) {
        typed = now;
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

[[clang::no_destroy]] ModThread g_keyThread, g_lookThread;
std::atomic<DWORD> g_keyTid{0}, g_lookTid{0};

void KeyThreadProc() {
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyHookProc, g_hInst, 0);
    if (!hook) {
        DiagLog(L"Keys: hook failed %u", GetLastError());
    }
    g_keyTid = GetCurrentThreadId();
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        DispatchMessageW(&msg);
    }
    if (hook) {
        UnhookWindowsHookEx(hook);
    }
}

void LookThreadProc() {
    const HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.style = CS_DROPSHADOW;
    wc.lpfnWndProc = QlWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = kLookClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, kLookClass,
                                L"Quick Look", WS_POPUP | WS_CLIPCHILDREN, 0, 0, 1, 1, nullptr,
                                nullptr, g_hInst, nullptr);
    using Attr_t = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
    if (auto attr = (Attr_t)GetProcAddress(
            LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32),
            "DwmSetWindowAttribute")) {
        const int round = 2;
        attr(hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &round, sizeof(round));
    }
    g_qlWnd = hwnd;
    g_lookTid = GetCurrentThreadId();
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        DispatchMessageW(&msg);
    }
    QlHide();
    g_ql = QlState{};
    g_qlWnd = nullptr;
    DestroyWindow(hwnd);
    UnregisterClassW(kLookClass, g_hInst);
    if (SUCCEEDED(co)) {
        CoUninitialize();
    }
}

void StartKeys() {
    if (g_s.quickLook && !g_lookThread.joinable()) {
        g_lookThread.start(LookThreadProc);
    }
    if ((g_s.quickLook || g_s.altTab) && !g_keyThread.joinable()) {
        g_keyThread.start(KeyThreadProc);
    }
}

void StopKeys() {
    for (auto [t, tid] :
         {std::pair{&g_keyThread, &g_keyTid}, std::pair{&g_lookThread, &g_lookTid}}) {
        if (t->joinable()) {
            while (!*tid) {  // Still starting.
                Sleep(5);
            }
            PostThreadMessageW(*tid, WM_QUIT, 0, 0);
            t->join();
            *tid = 0;
        }
    }
}

std::atomic<bool> g_clockStop{false};
std::atomic<DWORD> g_clockTid{0};

void ClockThreadProc() {
    // A message queue right away, so a stop request can always reach us.
    MSG peek;
    PeekMessageW(&peek, nullptr, 0, 0, PM_NOREMOVE);
    g_clockTid = GetCurrentThreadId();
    ClockWndState cs;
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = ClockWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = kClockClass;
    RegisterClassExW(&wc);
    // Spotlight and the menus: registered here, as the thread unregisters
    // them when it ends (settings changes restart it).
    for (auto const& [proc, cls] : {std::pair<WNDPROC, PCWSTR>{SpotWndProc, kSpotClass},
                                    std::pair<WNDPROC, PCWSTR>{PopWndProc, kPopClass},
                                    std::pair<WNDPROC, PCWSTR>{OverWndProc, kOverClass},
                                    std::pair<WNDPROC, PCWSTR>{LockWndProc, kLockClass},
                                    std::pair<WNDPROC, PCWSTR>{SwWndProc, kSwitchClass}}) {
        WNDCLASSEXW pc{sizeof(pc)};
        pc.lpfnWndProc = proc;
        pc.hInstance = g_hInst;
        pc.lpszClassName = cls;
        pc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        RegisterClassExW(&pc);
    }
    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kClockClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, g_hInst, &cs);
    if (!hwnd) {
        DiagLog(L"Clock: window failed %u", GetLastError());
        UnregisterClassW(kClockClass, g_hInst);
        UnregisterClassW(kSpotClass, g_hInst);
        UnregisterClassW(kPopClass, g_hInst);
        UnregisterClassW(kOverClass, g_hInst);
        UnregisterClassW(kLockClass, g_hInst);
        UnregisterClassW(kSwitchClass, g_hInst);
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
        ws.center = CreateWindowExW(ex, kWidgetClass, L"", WS_POPUP, 0, 0, 1, 1,
                                    nullptr, nullptr, g_hInst, nullptr);
        ws.face = CreateWindowExW(ex, kWidgetClass, L"", WS_POPUP, 0, 0, 1, 1,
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
    {
        RAWINPUTDEVICE r{0x0D, 0x05, RIDEV_INPUTSINK, hwnd};
        if (RegisterRawInputDevices(&r, 1, sizeof(r))) {
            g_touchWnd = hwnd;
        }
    }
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
        CreateNotch();
    }
    const UINT_PTR hotTimer = SetTimer(nullptr, 0, 60, HotCornerProc);
    const UINT_PTR panelTimer = g_widgets ? SetTimer(nullptr, 0, 250, PanelTick) : 0;
    // App lock: also checks the app already in front (after a restart or
    // sign-in, apps that start with Windows ask too).
    HWINEVENTHOOK lockHook = nullptr, lockShowHook = nullptr;
    UINT_PTR lockTimer = 0;
    if (g_s.appLock && !g_s.appLockPassword.empty()) {
        lockHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                   AppLockForegroundProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        lockShowHook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr,
                                       AppLockShowProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        lockTimer = SetTimer(nullptr, 0, 3000, AppLockTick);
        LockFaceLoad();
        if (g_lock.open.empty()) {
            LockLoadOpen();
        }
        AppLockCheck(GetForegroundWindow());
    }
    g_shellReady = true;
    SetTimer(hwnd, 1, 1000, nullptr);
    DiagLog(L"Clock: ready (clock=%d widgets=%d)", g_s.desktopClock, g_widgets != nullptr);
    MSG msg;
    // Checked once: after this, a stop request arrives as WM_CLOSE / WM_QUIT,
    // which the loop always handles.
    if (!g_clockStop) {
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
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
    if (ws.center) {
        DestroyWindow(ws.center);
    }
    if (ws.face) {
        DestroyWindow(ws.face);
    }
    KillTimer(nullptr, hotTimer);
    if (panelTimer) {
        KillTimer(nullptr, panelTimer);
    }
    ShotClose();
    UnregisterClassW(kShotClass, g_hInst);
    if (lockHook) {
        UnhookWinEvent(lockHook);
    }
    if (lockShowHook) {
        UnhookWinEvent(lockShowHook);
    }
    if (g_lock.shownTimer) {
        KillTimer(nullptr, g_lock.shownTimer);
        g_lock.shownTimer = 0;
    }
    g_lock.shown.clear();
    if (lockTimer) {
        KillTimer(nullptr, lockTimer);
    }
    if (g_lock.hwnd) {
        HWND lh = g_lock.hwnd;
        g_lock.hwnd = nullptr;
        DestroyWindow(lh);
    }
    g_lock.bg.reset();
    CloseOverlay();
    SwClose();
    UnregisterClassW(kSwitchClass, g_hInst);
    UnregisterClassW(kOverClass, g_hInst);
    UnregisterClassW(kLockClass, g_hInst);
    DestroyNotch();
    CloseSpotlight();
    UnregisterClassW(kSpotClass, g_hInst);
    ClosePopover();
    UnregisterClassW(kPopClass, g_hInst);
    UnregisterClassW(kWidgetClass, g_hInst);
    g_clockWnd = nullptr;
    if (IsWindow(hwnd)) {
        DestroyWindow(hwnd);
    }
    UnregisterClassW(kClockClass, g_hInst);
}

void StartDesktopClock() {
    if ((!g_s.desktopClock && !g_s.desktopWidgets) || g_clockThread.joinable()) {
        return;
    }
    g_clockThread.start(ClockThreadProc);
}

void StopDesktopClock() {
    if (!g_clockThread.joinable()) {
        return;
    }
    // Close the clock window if it's up; before that, a quit message to the
    // thread itself (it checks g_clockStop before its message loop).
    g_clockStop = true;
    for (int i = 0; i < 500; i++) {
        if (HWND w = g_clockWnd) {
            PostMessageW(w, WM_CLOSE, 0, 0);
            break;
        }
        DWORD tid = g_clockTid;
        if (tid && PostThreadMessageW(tid, WM_QUIT, 0, 0)) {
            break;
        }
        Sleep(10);
    }
    g_clockThread.join();
    g_clockTid = 0;
    g_clockStop = false;
}

////////////////////////////////////////////////////////////////////////////////

// Folder windows can run in explorer.exe processes of their own; the mod
// (dock, menu bar, widgets, auto-hide) belongs only in the one that owns the
// taskbar. A second copy would draw a second menu bar and undo the taskbar
// auto-hide when its folder window closes.
////////////////////////////////////////////////////////////////////////////////
// Boot screen: once per Windows start, when the shell first loads, a Mac
// style startup screen covers the desktop: black, the white Apple logo and a
// thin progress bar that fills, then it fades into the desktop. A click
// skips it.

const wchar_t kBootClass[] = L"WindhawkMacTahoeBoot";
[[clang::no_destroy]] ModThread g_bootThread;
std::atomic<HWND> g_bootWnd{nullptr};

struct BootState {
    ULONGLONG start = 0;
    float progress = 0;  // 0..1
    ULONGLONG readyAt = 0;  // When the desktop was found ready.
    ULONGLONG created = 0;  // Window up; the animation starts once seen.
    bool seen = false;
    float readyFrom = 0;    // Progress then.
    BYTE alpha = 255;
    bool leaving = false;
    ULONGLONG leaveAt = 0;
};
BootState g_boot;

// The Apple logo, aw wide, its top-left at (ax, ay), in pixels.
void ApplePaths(Gdiplus::GraphicsPath& body, Gdiplus::GraphicsPath& leaf, float ax, float ay,
                float aw) {
    using namespace Gdiplus;
    auto P = [&](float u, float v) { return PointF(ax + u * aw, ay + v * aw); };
    body.AddBezier(P(0.5f, 0.30f), P(0.62f, 0.22f), P(0.86f, 0.20f), P(0.95f, 0.38f));
    body.AddBezier(P(0.95f, 0.38f), P(0.78f, 0.47f), P(0.76f, 0.73f), P(0.99f, 0.83f));
    body.AddBezier(P(0.99f, 0.83f), P(0.93f, 0.99f), P(0.83f, 1.11f), P(0.72f, 1.11f));
    body.AddBezier(P(0.72f, 1.11f), P(0.62f, 1.11f), P(0.58f, 1.05f), P(0.5f, 1.05f));
    body.AddBezier(P(0.5f, 1.05f), P(0.42f, 1.05f), P(0.38f, 1.11f), P(0.28f, 1.11f));
    body.AddBezier(P(0.28f, 1.11f), P(0.13f, 1.11f), P(0.0f, 0.87f), P(0.0f, 0.62f));
    body.AddBezier(P(0.0f, 0.62f), P(0.0f, 0.33f), P(0.18f, 0.21f), P(0.32f, 0.22f));
    body.AddBezier(P(0.32f, 0.22f), P(0.40f, 0.23f), P(0.45f, 0.27f), P(0.5f, 0.30f));
    body.CloseFigure();
    leaf.AddBezier(P(0.50f, 0.20f), P(0.50f, 0.09f), P(0.58f, 0.01f), P(0.71f, -0.01f));
    leaf.AddBezier(P(0.71f, -0.01f), P(0.72f, 0.11f), P(0.63f, 0.20f), P(0.50f, 0.20f));
    leaf.CloseFigure();
}

// Progress over time like a Mac starting up: quick at first, a pause or two,
// then the rest (ms -> 0..1).
float BootCurve(ULONGLONG ms) {
    struct K {
        float t, p;
    } static const k[] = {{0, 0},         {700, 0},       {1100, 0.07f},  {1500, 0.12f},
                          {2300, 0.15f},  {2700, 0.31f},  {3000, 0.36f},  {3600, 0.38f},
                          {4100, 0.57f},  {4500, 0.63f},  {5200, 0.70f},  {5800, 0.86f}};
    float t = (float)ms;
    for (size_t i = 1; i < ARRAYSIZE(k); i++) {
        if (t <= k[i].t) {
            float u = (t - k[i - 1].t) / (k[i].t - k[i - 1].t);
            u = u * u * (3 - 2 * u);
            return k[i - 1].p + (k[i].p - k[i - 1].p) * u;
        }
    }
    // Then creeps on slowly until the desktop is ready.
    return std::min(0.93f, 0.86f + (t - 5800) / 60000.0f);
}

void BootPaint(HWND hwnd, HDC dc) {
    using namespace Gdiplus;
    RECT rc;
    GetClientRect(hwnd, &rc);
    const int W = rc.right, H = rc.bottom;
    Bitmap bmp(W, H, PixelFormat32bppPARGB);
    {
        Graphics g(&bmp);
        g.Clear(Color(255, 0, 0, 0));
        g.SetSmoothingMode(SmoothingModeAntiAlias8x8);
        g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        // On the primary monitor, sized from its height like on a MacBook.
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(PrimaryMonitor(), &mi);
        POINT org{0, 0};
        ClientToScreen(hwnd, &org);
        const float mx = (float)(mi.rcMonitor.left - org.x), my = (float)(mi.rcMonitor.top - org.y);
        const float mw = (float)(mi.rcMonitor.right - mi.rcMonitor.left),
                    mh = (float)(mi.rcMonitor.bottom - mi.rcMonitor.top);
        const float logoH = mh * 0.088f, aw = logoH / 1.12f;
        const float cx = mx + mw / 2, logoTop = my + mh * 0.5f - logoH * 0.78f;
        // Logo fades in during the first moment.
        ULONGLONG ms = GetTickCount64() - g_boot.start;
        const BYTE la = 255;  // Shown at once, like a Mac.
        GraphicsPath body, leaf;
        ApplePaths(body, leaf, cx - aw / 2, logoTop + aw * 0.01f, aw);
        SolidBrush white(Color(la, 255, 255, 255));
        g.FillPath(&white, &body);
        g.FillPath(&white, &leaf);
        // Progress bar: thin, rounded, dark track and white fill.
        const float bw = std::round(logoH * 1.8f), bh = std::max(4.0f, std::round(mh * 0.0042f));
        const float bx = std::round(cx - bw / 2), by = std::round(logoTop + logoH * 1.8f);
        if (ms > 700) {
            const BYTE ba = 255;
            GraphicsPath track;
            WRounded(track, RectF(bx, by, bw, bh), bh / 2);
            SolidBrush tb(Color(ba, 58, 58, 60));
            g.FillPath(&tb, &track);
            float fw = std::max(bh, bw * g_boot.progress);
            if (g_boot.progress > 0.002f) {
                GraphicsPath fill;
                WRounded(fill, RectF(bx, by, fw, bh), bh / 2);
                SolidBrush fb(Color(ba, 255, 255, 255));
                g.FillPath(&fb, &fill);
            }
        }
    }
    Graphics out(dc);
    out.DrawImage(&bmp, 0, 0, W, H);
}

// True once the user's desktop is what's on screen: while Windows still
// shows its sign-in "Welcome" screen, the input desktop is Winlogon's.
bool UserDesktopShown() {
    HDESK d = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!d) {
        return false;
    }
    WCHAR name[64] = L"";
    DWORD need = 0;
    bool ok = GetUserObjectInformationW(d, UOI_NAME, name, sizeof(name), &need) &&
              _wcsicmp(name, L"Default") == 0;
    CloseDesktop(d);
    return ok;
}

LRESULT CALLBACK BootWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            BootPaint(hwnd, dc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_SETCURSOR:
            SetCursor(nullptr);  // No pointer on the startup screen.
            return TRUE;
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_KEYDOWN:
            if (!g_boot.leaving) {
                g_boot.leaving = true;
                g_boot.leaveAt = GetTickCount64();
            }
            return 0;
        case WM_TIMER: {
            ULONGLONG now = GetTickCount64();
            if (!g_boot.seen) {
                // Hold the start until the sign-in screen is gone, so the
                // whole animation is seen (give up after a minute).
                if (UserDesktopShown()) {
                    g_boot.seen = true;
                    g_boot.start = now;
                    if (!g_s.bootSound.empty()) {
                        PlayLoud(g_s.bootSound, 5000, true);  // With the logo.
                    }
                } else if (now - g_boot.created > 60000) {
                    DestroyWindow(hwnd);
                    return 0;
                } else {
                    g_boot.start = now;
                    return 0;
                }
            }
            ULONGLONG ms = now - g_boot.start;
            // The bar follows the startup: it waits near the end until the
            // desktop is up (or 12 s), then fills and the screen fades out.
            if (!g_boot.readyAt && ms >= 3000 && (g_shellReady || ms >= 12000)) {
                g_boot.readyAt = now;
                g_boot.readyFrom = BootCurve(ms);
            }
            if (g_boot.readyAt) {
                float u = std::min(1.0f, (now - g_boot.readyAt) / 900.0f);
                u = 1 - (1 - u) * (1 - u);
                g_boot.progress = std::max(g_boot.readyFrom, BootCurve(ms));
                g_boot.progress += (1 - g_boot.progress) * u;
                if (!g_boot.leaving && now - g_boot.readyAt >= 900 + 350) {
                    g_boot.leaving = true;
                    g_boot.leaveAt = now;
                }
            } else {
                g_boot.progress = BootCurve(ms);
            }
            if (g_boot.leaving) {
                ULONGLONG f = now - g_boot.leaveAt;
                int a = 255 - (int)(f * 255 / 600);
                if (a <= 0 || ms > 25000) {
                    DestroyWindow(hwnd);
                    return 0;
                }
                SetLayeredWindowAttributes(hwnd, 0, (BYTE)a, LWA_ALPHA);
            } else {
                // Stay above everything while the shell comes up.
                SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            g_bootWnd = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void BootThreadProc() {
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = BootWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = kBootClass;
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    RegisterClassExW(&wc);
    const int x = GetSystemMetrics(SM_XVIRTUALSCREEN), y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    const int w = GetSystemMetrics(SM_CXVIRTUALSCREEN), h = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    g_boot = BootState{};
    g_boot.start = g_boot.created = GetTickCount64();
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED, kBootClass,
                                L"", WS_POPUP, x, y, w, h, nullptr, nullptr, g_hInst, nullptr);
    if (hwnd) {
        g_bootWnd = hwnd;
        SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
        UpdateWindow(hwnd);
        SetTimer(hwnd, 1, 16, nullptr);
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            DispatchMessageW(&msg);
        }
    }
    UnregisterClassW(kBootClass, g_hInst);
}

// Once per sign-in: the first time the shell loads in a new logon session
// (each start, also with Fast Startup, has its own id). The last session's id
// is kept in the mod's storage, so Explorer restarts don't show it again.
bool BootScreenDue() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return false;
    }
    TOKEN_STATISTICS ts{};
    DWORD len = 0;
    bool ok = GetTokenInformation(token, TokenStatistics, &ts, sizeof(ts), &len);
    CloseHandle(token);
    if (!ok) {
        return false;
    }
    LUID last{};
    const std::wstring name = UserValueName(L"bootSession");
    if (Wh_GetBinaryValue(name.c_str(), &last, sizeof(last)) == sizeof(last) &&
        last.LowPart == ts.AuthenticationId.LowPart &&
        last.HighPart == ts.AuthenticationId.HighPart) {
        return false;
    }
    Wh_SetBinaryValue(name.c_str(), &ts.AuthenticationId, sizeof(ts.AuthenticationId));
    return true;
}

void StartBootScreen() {
    if (!g_s.bootScreen || g_bootThread.joinable() || !BootScreenDue()) {
        return;
    }
    g_bootThread.start(BootThreadProc);
}

void StopBootScreen() {
    if (!g_bootThread.joinable()) {
        return;
    }
    if (HWND h = g_bootWnd) {
        PostMessageW(h, WM_CLOSE, 0, 0);
    }
    g_bootThread.join();
}

////////////////////////////////////////////////////////////////////////////////
// Window buttons like a Mac's: red, yellow and green circles drawn over the
// minimize, maximize and close buttons of every app. Each is a small window
// kept right above its app's window that lets clicks through, so the app's own
// buttons keep doing the work (snap layouts included).
// A title bar drawn by Windows has nothing but the name on it: there the whole
// bar is covered, with the circles at the left and the name in the middle, like
// on a Mac, and a second, invisible window takes the clicks. Apps with their
// own tabs or menus at the left keep the circles at the right.
// Everything here runs on its own thread: an app that doesn't answer only
// delays this.

const wchar_t kLightClass[] = L"WindhawkMacTahoeLights";
enum { kLtMin, kLtMax, kLtClose };

// Where the buttons are and the title bar's color.
struct LightLook {
    bool mac = false;      // The circles go at the left.
    int l[3]{}, r[3]{};    // The buttons, from the frame's right edge (<= 0; l == r: none).
    int left = 0, h = 0;   // What is covered: from left (< 0) to the edge, h tall.
    std::vector<uint32_t> strip;  // The color, row by row.
};

struct Light : LightLook {
    HWND target = nullptr, wnd = nullptr;
    HWND hit = nullptr;    // Takes the clicks when the circles are at the left.
    std::wstring app, title;
    RECT frame{};          // The app's visible frame, as last seen.
    bool zoomed = false, shown = false, active = false, hover = false;
    UINT dpi = 96;
    ULONGLONG probeAt = 0;   // Look for the buttons then (0: done).
    ULONGLONG settleAt = 0;  // Opened just now: its color still changes until then.
    int misses = 0;
    bool parked = false;     // Minimized: kept ready for when it comes back.
    bool seen = false;       // The color is really this one's, not remembered.
    bool told = false;       // Buttons placed from Windows' bounds, not hit tests.
};

struct LightsState {
    std::vector<std::unique_ptr<Light>> all;
    // What each app looked like, to cover its buttons the moment it opens.
    std::map<std::wstring, LightLook> looks;
    UINT_PTR syncTimer = 0;
    ULONGLONG checkAt = 0, colorAt = 0;
    POINT cursor{};
};
// Only touched by the thread below.
LightsState* g_lights = nullptr;
[[clang::no_destroy]] ModThread g_lightsThread;
std::atomic<DWORD> g_lightsTid{0};

int LightHit(HWND h, int x, int y) {
    DWORD_PTR hit = 0;
    return SendMessageTimeoutW(h, WM_NCHITTEST, 0, MAKELPARAM(x, y),
                               SMTO_ABORTIFHUNG | SMTO_BLOCK, 60, &hit)
               ? (int)hit
               : -1;
}

bool LightAttr(HWND h, DWORD attr, RECT* r) {
    static auto fn = (HRESULT(WINAPI*)(HWND, DWORD, PVOID, DWORD))GetProcAddress(
        LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32),
        "DwmGetWindowAttribute");
    return fn && SUCCEEDED(fn(h, attr, r, sizeof(*r)));
}
bool LightFrame(HWND h, RECT* r) {
    return LightAttr(h, 9 /* DWMWA_EXTENDED_FRAME_BOUNDS */, r);
}

// Windows animates a picture of the window with its own buttons on it: opening,
// closing and resizing happen at once instead. (The macOS minimize animation mod
// draws the circles on its picture, see kLightsFor.)
const wchar_t kLightsFor[] = L"MacLightsFor";

void LightCalm(HWND h, BOOL calm = TRUE) {
    static auto attr = (HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD))GetProcAddress(
        LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32),
        "DwmSetWindowAttribute");
    if (attr) {
        attr(h, 3 /* DWMWA_TRANSITIONS_FORCEDISABLED */, &calm, sizeof(calm));
    }
}

// The screen's scale: old apps that Windows enlarges report 96 of their own.
UINT LightDpi(HWND h) {
    static auto fn = (HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*))GetProcAddress(
        LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "GetDpiForMonitor");
    UINT x = 96, y = 96;
    return fn && SUCCEEDED(fn(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), 0, &x, &y)) ? x : 96;
}

// Store apps draw their title bar themselves, so what is at its left can't be
// asked. The height of the bar when it's known to have only the name, else 0.
// shortcut: only Calculator, add others here once their bar was looked at.
int LightStoreBar(HWND h) {
    const HWND core = FindWindowExW(h, nullptr, L"Windows.UI.Core.CoreWindow", nullptr);
    const HWND body = FindWindowExW(h, nullptr, L"ApplicationFrameInputSinkWindow", nullptr);
    RECT r;
    DWORD pid = 0;
    if (!core || !body || !GetWindowThreadProcessId(core, &pid) || !GetWindowRect(body, &r)) {
        return 0;
    }
    const std::wstring path = ProcessPath(pid);
    return _wcsicmp(path.c_str() + path.rfind(L'\\') + 1, L"CalculatorApp.exe") == 0 ? r.top : 0;
}

// Asks the app where its buttons are. Works for system title bars and for apps
// that draw their own (browsers, Electron, Store apps).
bool LightProbe(Light& t) {
    t.mac = false;
    if (!LightFrame(t.target, &t.frame) || IsHungAppWindow(t.target)) {
        return false;
    }
    t.dpi = LightDpi(t.target);
    t.zoomed = IsZoomed(t.target);
    const float s = t.dpi / 96.0f;
    const int y = t.frame.top + (int)(14 * s), step = std::max(2, (int)(3 * s));
    const int codes[] = {HTMINBUTTON, HTMAXBUTTON, HTCLOSE};
    for (int i = 0; i < 3; i++) {
        t.l[i] = t.r[i] = 0;
    }
    t.told = false;
    RECT b{}, w{};
    bool bounds = false;
    int native = 0;  // Where Windows' own buttons begin.
    if (LightAttr(t.target, 5 /* DWMWA_CAPTION_BUTTON_BOUNDS */, &b) && b.right - b.left > 20 * s &&
        GetWindowRect(t.target, &w) && b.right <= w.right - w.left) {
        native = std::min<int>(0, w.left + b.left - t.frame.right);
        bounds = b.bottom - b.top > 16 * s;
    }
    POINT client{};
    ClientToScreen(t.target, &client);
    if (const int store = LightStoreBar(t.target)) {
        client.y = store;
    }
    const int bar = client.y - t.frame.top;
    if (native == 0 && bar >= 22 * s) {
        native = -(int)(141 * s);  // Not told (Store and enlarged apps): three of 47.
    }
    t.mac = bar >= 22 * s && bar < 60 * s && t.frame.right - t.frame.left > 190 * s &&
            LightHit(t.target, t.frame.right - (int)(24 * s), y) == HTCLOSE;
    if (t.mac) {
        // Only the close button's place is needed, the last of equal ones.
        const int count = std::max(1, (int)(-native / (47 * s) + 0.5f));
        t.l[kLtClose] = native / count;
        t.left = native - step;
        // A menu bar counts as part of the frame: the title bar ends above it.
        MENUBARINFO mb{sizeof(mb)};
        t.h = GetMenuBarInfo(t.target, OBJID_MENU, 0, &mb) && mb.rcBar.bottom > mb.rcBar.top
                  ? mb.rcBar.top - t.frame.top
                  : bar;
        return t.h >= 16 * s;
    }
    const int from = -std::min<int>((int)(230 * s), t.frame.right - t.frame.left);
    for (int dx = -2, past = 0; dx > from && past < 12 * s; dx -= step) {
        const int hit = LightHit(t.target, t.frame.right + dx, y);
        if (hit < 0) {
            return false;
        }
        bool any = false;
        for (int i = 0; i < 3; i++) {
            if (hit == codes[i]) {
                if (t.l[i] == t.r[i]) {
                    t.r[i] = dx + 1;
                }
                t.l[i] = dx - 1;
                any = true;
            }
        }
        past = any || t.l[kLtClose] == 0 ? 0 : past + step;
    }
    if (t.l[kLtClose] == t.r[kLtClose]) {
        // File Explorer draws its own buttons and calls them client area:
        // take Windows' word for where they are, three equal ones.
        if (!bounds || native >= 0) {
            return false;
        }
        const int bw = -native / 3;
        for (int i = 0; i < 3; i++) {
            t.l[i] = native + i * bw;
            t.r[i] = native + (i + 1) * bw;
        }
        t.r[kLtClose] = 0;
        t.left = native - step;
        t.h = b.bottom - (t.frame.top - w.top);
        t.told = true;
        return t.h >= 16 * s && t.h < 80 * s;
    }
    t.left = std::min({t.l[0], t.l[1], t.l[2]}) - step;
    // Windows draws its own buttons wider than they answer to clicks.
    if (native < 0 && -t.left < -native * 0.88f) {
        t.left = native - step;
    }
    const int cx = t.frame.right + (t.l[kLtClose] + t.r[kLtClose]) / 2;
    t.h = (int)(14 * s);
    while (t.h < 60 * s && LightHit(t.target, cx, t.frame.top + t.h) == HTCLOSE) {
        t.h += step;
    }
    return true;
}

const float kLightsW = 78;  // The circles at the left, with their margins.

// What the picture covers, on the screen.
RECT LightRect(Light const& t) {
    return {t.mac ? t.frame.left : t.frame.right + t.left, t.frame.top, t.frame.right,
            t.frame.top + t.h};
}

// Where the title bar's color is read, from the right edge: beside the buttons,
// or inside the hidden close button, left of its x, where no name reaches.
int LightPeek(Light const& t) {
    return t.mac ? t.l[kLtClose] + (int)(4 * t.dpi / 96) : t.left - 2;
}

bool LightAlike(std::vector<uint32_t> const& a, std::vector<uint32_t> const& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); i++) {
        for (int sh = 0; sh < 24; sh += 8) {
            if (std::abs((int)(a[i] >> sh & 255) - (int)(b[i] >> sh & 255)) > 2) {
                return false;
            }
        }
    }
    return true;
}

// The title bar's color just left of the buttons, when nothing covers it.
// True when it changed.
bool LightSample(Light& t) {
    t.seen = false;
    const int x = t.frame.right + LightPeek(t);
    const POINT mid{x, t.frame.top + t.h / 2};
    if (const HWND at = GetAncestor(WindowFromPoint(mid), GA_ROOT);
        at != t.target && (!at || at != t.hit)) {
        return false;
    }
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(bi.bmiHeader), 1, -t.h, 1, 32};
    void* bits = nullptr;
    std::vector<uint32_t> strip;
    HDC screen = GetDC(nullptr), mem = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bmp && bits) {
        HGDIOBJ old = SelectObject(mem, bmp);
        if (BitBlt(mem, 0, 0, 1, t.h, screen, x, t.frame.top, SRCCOPY)) {
            GdiFlush();
            strip.assign((uint32_t*)bits, (uint32_t*)bits + t.h);
            for (auto& c : strip) {
                c |= 0xFF000000;
            }
        }
        SelectObject(mem, old);
    }
    if (bmp) {
        DeleteObject(bmp);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    t.seen = !strip.empty();
    if (!t.seen || LightAlike(strip, t.strip)) {
        return false;
    }
    t.strip = std::move(strip);
    return true;
}

// The picture: the title bar's own color over the old buttons, then circles.
void LightImage(Light const& t, LONG_PTR style, ClockImage* img) {
    using namespace Gdiplus;
    const float s = t.dpi / 96.0f;
    const RECT box = LightRect(t);
    const int W = box.right - box.left, H = t.h;
    const int hole = t.mac ? W + LightPeek(t) : -9;  // LightSample looks through here.
    img->w = W;
    img->h = H;
    img->px.resize((size_t)W * H);
    const float rad = t.zoomed ? 0 : 8 * s;  // Windows 11 rounds the corner.
    const int edge = t.zoomed ? 0 : 1;       // And draws a thin border.
    for (int y = 0; y < H; y++) {
        const uint32_t c = t.strip[std::min<size_t>(y, t.strip.size() - 1)];
        for (int x = 0; x < W; x++) {
            float a = y < edge || x >= W - edge || (t.mac && x < edge) || std::abs(x - hole) < 2
                          ? 0.0f
                          : 1.0f;
            const float dx = t.mac && x < W / 2 ? edge + rad - (x + 0.5f)
                                                : x + 0.5f - (W - edge - rad),
                        dy = edge + rad - (y + 0.5f);
            if (a > 0 && dx > 0 && dy > 0) {
                a = std::clamp(rad - std::hypot(dx, dy) + 0.5f, 0.0f, 1.0f);
            }
            uint32_t v = (uint32_t)(a * 255) << 24;
            for (int sh = 0; sh < 24; sh += 8) {
                v |= (uint32_t)((c >> sh & 255) * a) << sh;
            }
            img->px[(size_t)y * W + x] = v;
        }
    }
    const uint32_t mc = t.strip[std::min<size_t>(H / 2, t.strip.size() - 1)];
    const bool dark = (mc >> 16 & 255) * 3 + (mc >> 8 & 255) * 6 + (mc & 255) < 1280;
    const Color off = dark ? Color(255, 92, 92, 97) : Color(255, 205, 205, 208);
    Bitmap bmp(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)img->px.data());
    Graphics g(&bmp);
    g.SetSmoothingMode(SmoothingModeAntiAlias8x8);
    g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
    const bool has[] = {t.mac || t.l[0] != t.r[0], t.mac || t.l[1] != t.r[1], true};
    float at[3];
    for (int i = 0; i < 3; i++) {
        at[i] = (t.l[i] + t.r[i]) / 2.0f + W;
    }
    if (t.mac) {
        // Left like a Mac, in Windows' order: minimize, maximize, close.
        at[kLtMin] = 19 * s;
        at[kLtMax] = 39 * s;
        at[kLtClose] = 59 * s;
        // The name in the middle, or after the circles when there's no room.
        WPaint w = WBegin(&g, s);
        Font f(w.text.get(), 12 * s, FontStyleBold, UnitPixel);
        RectF bb;
        g.MeasureString(t.title.c_str(), -1, &f, PointF(0, 0), &bb);
        const float x0 = kLightsW * s, tw = std::min(bb.Width + 2 * s, W + t.l[kLtClose] - x0);
        const float x = std::max(x0, (W - tw) / 2);
        const int ink = dark ? 255 : 0;
        WText(w, t.title.c_str(), x / s, 0, tw / s, H / s, 12, FontStyleBold,
              Color(t.active ? 215 : 110, ink, ink, ink), 1);
    } else if (has[kLtMax]) {
        // Closer together than Windows' wide buttons, each still over its own.
        at[kLtClose] = std::max(at[kLtMax] + 21 * s, t.l[kLtClose] + W + 4 * s);
        if (has[kLtMin]) {
            at[kLtMin] = std::min(at[kLtMax] - 21 * s, t.r[kLtMin] + W - 4 * s);
        }
    }
    const Color on[] = {Color(255, 254, 188, 46), Color(255, 40, 200, 64), Color(255, 255, 95, 87)};
    const bool can[] = {(style & WS_MINIMIZEBOX) != 0, (style & WS_MAXIMIZEBOX) != 0, true};
    const float d = 13.5f * s, cy = t.mac ? H / 2.0f : std::min(H / 2.0f, 22 * s);
    for (int i = 0; i < 3; i++) {
        if (!has[i]) {
            continue;
        }
        const bool lit = can[i] && (t.active || t.hover);
        SolidBrush b(lit ? on[i] : off);
        g.FillEllipse(&b, at[i] - d / 2, cy - d / 2, d, d);
        Pen ring(Color(36, 0, 0, 0), 0.75f * s);
        g.DrawEllipse(&ring, at[i] - d / 2 + 0.4f * s, cy - d / 2 + 0.4f * s, d - 0.8f * s,
                      d - 0.8f * s);
        if (!t.hover || !can[i]) {
            continue;
        }
        const float q = 2.7f * s;
        Pen pen(Color(165, 40, 10, 0), 1.35f * s);
        pen.SetStartCap(LineCapRound);
        pen.SetEndCap(LineCapRound);
        if (i == kLtClose) {
            g.DrawLine(&pen, at[i] - q, cy - q, at[i] + q, cy + q);
            g.DrawLine(&pen, at[i] - q, cy + q, at[i] + q, cy - q);
        } else if (i == kLtMin) {
            g.DrawLine(&pen, at[i] - q * 1.25f, cy, at[i] + q * 1.25f, cy);
        } else {
            SolidBrush ink(Color(165, 0, 40, 0));
            const float k = q * 1.15f, n = q * 1.2f;
            const PointF a[] = {{at[i] - k, cy - k}, {at[i] - k + n, cy - k}, {at[i] - k, cy - k + n}};
            const PointF c[] = {{at[i] + k, cy + k}, {at[i] + k - n, cy + k}, {at[i] + k, cy + k - n}};
            g.FillPolygon(&ink, a, 3);
            g.FillPolygon(&ink, c, 3);
        }
    }
}

void LightDraw(Light& t) {
    if (t.strip.empty() || t.left >= 0) {
        return;
    }
    if (t.mac) {
        WCHAR b[200] = L"";
        InternalGetWindowText(t.target, b, ARRAYSIZE(b));  // Never waits for the app.
        t.title = b;
    }
    ClockImage img;
    LightImage(t, GetWindowLongPtrW(t.target, GWL_STYLE), &img);
    const RECT box = LightRect(t);
    ShowWidgetImage(t.wnd, img, {box.left, box.top});
    if (t.mac && t.hit) {
        // Clicks: the circles, and the place of the hidden buttons, which would
        // still close the app unseen. Elsewhere they reach the title bar.
        const int dots = (int)(kLightsW * t.dpi / 96), old = img.w + t.left;
        for (int y = 0; y < img.h; y++) {
            for (int x = 0; x < img.w; x++) {
                img.px[(size_t)y * img.w + x] = x < dots || x > old ? 0x01000000 : 0;
            }
        }
        ShowWidgetImage(t.hit, img, {box.left, box.top});
    }
}

// Puts w right above the window under it.
void LightPlace(HWND w, HWND under) {
    if (GetWindow(w, GW_HWNDNEXT) == under) {
        return;
    }
    auto top = [](HWND h) { return (GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0; };
    const bool tt = top(under);
    HWND prev = GetWindow(under, GW_HWNDPREV);
    if (!tt && top(w)) {
        SetWindowPos(w, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        prev = GetWindow(under, GW_HWNDPREV);
    }
    const HWND after = tt ? (prev ? prev : HWND_TOPMOST) : (prev && !top(prev) ? prev : HWND_TOP);
    if (after != w) {
        SetWindowPos(w, after, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

void LightPlace(Light& t) {
    LightPlace(t.wnd, t.target);
    if (t.mac && t.hit) {
        LightPlace(t.hit, t.wnd);
    }
}

void LightHide(Light& t) {
    if (t.shown) {
        t.shown = false;
        ShowWindow(t.wnd, SW_HIDE);
        if (t.hit) {
            ShowWindow(t.hit, SW_HIDE);
        }
    }
}

void LightFree(Light& t) {
    RemovePropW(t.wnd, kLightsFor);
    DestroyWindow(t.wnd);
    if (t.hit) {
        DestroyWindow(t.hit);
    }
}

bool LightWanted(HWND h) {
    if (!IsWindowVisible(h) || IsIconic(h)) {
        return false;
    }
    const LONG_PTR st = GetWindowLongPtrW(h, GWL_STYLE);
    if ((st & WS_CAPTION) != WS_CAPTION || !(st & (WS_SYSMENU | WS_MINIMIZEBOX)) ||
        (GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TOOLWINDOW)) {
        return false;
    }
    WCHAR cls[64] = L"";
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    bool desktop = false;
    return wcsncmp(cls, L"WindhawkMac", 11) != 0 && !IsShellSurface(h, &desktop) && !IsCloaked(h);
}

Light* LightOf(HWND target) {
    for (auto& t : g_lights->all) {
        if (t->target == target) {
            return t.get();
        }
    }
    return nullptr;
}

std::wstring LightKey(Light const& t) {
    const LONG_PTR st = GetWindowLongPtrW(t.target, GWL_STYLE) & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX);
    WCHAR b[48];
    swprintf_s(b, L"|%x|%d|%u|%d", (UINT)st, t.zoomed, t.dpi, t.active);
    return t.app + b;
}

// Also kept between restarts: an app just starting is slow to answer.
LightLook const* LightKnown(std::wstring const& key) {
    auto& looks = g_lights->looks;
    if (auto it = looks.find(key); it != looks.end()) {
        return it->second.h ? &it->second : nullptr;
    }
    LightLook& k = looks[key];  // Unknown (h 0) unless it was saved.
    int b[512];
    const size_t n = Wh_GetBinaryValue(key.c_str(), b, sizeof(b)) / sizeof(int);
    if (n > 9 && b[8] > 0 && b[8] < 400 && n == 9u + b[8] && b[7] < 0 && b[7] > -2000) {
        k.mac = b[0] != 0;
        std::copy(b + 1, b + 4, k.l);
        std::copy(b + 4, b + 7, k.r);
        k.left = b[7];
        k.h = b[8];
        k.strip.assign((uint32_t*)b + 9, (uint32_t*)b + n);
        return &k;
    }
    return nullptr;
}

void LightLearn(std::wstring const& key, LightLook const& t) {
    LightLook const* k = LightKnown(key);
    if (t.strip.size() != (size_t)t.h ||
        (k && k->mac == t.mac && k->left == t.left && k->h == t.h &&
         !memcmp(k->l, t.l, sizeof(t.l)) && !memcmp(k->r, t.r, sizeof(t.r)) &&
         LightAlike(k->strip, t.strip))) {
        return;
    }
    if (g_lights->looks.size() > 400) {
        g_lights->looks.clear();
    }
    g_lights->looks[key] = t;
    std::vector<int> b{t.mac, t.l[0], t.l[1], t.l[2], t.r[0], t.r[1], t.r[2], t.left, t.h};
    b.insert(b.end(), t.strip.begin(), t.strip.end());
    Wh_SetBinaryValue(key.c_str(), b.data(), b.size() * sizeof(int));
}

void LightReveal(Light& t) {
    if (t.mac && !t.hit) {
        t.hit = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kLightClass,
                                L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, g_hInst, nullptr);
        SetWindowLongPtrW(t.hit, GWLP_USERDATA, (LONG_PTR)t.target);
    } else if (!t.mac && t.hit) {
        ShowWindow(t.hit, SW_HIDE);
    }
    LightPlace(t);
    LightDraw(t);
    t.shown = true;
    LightPlace(t);
}

// Covers the buttons right away with what is known of the app.
bool LightRecall(Light& t) {
    RECT f;
    if (!LightFrame(t.target, &f) || IsIconic(t.target)) {
        return false;
    }
    t.frame = f;
    t.zoomed = IsZoomed(t.target);
    t.dpi = LightDpi(t.target);
    t.active = GetForegroundWindow() == t.target;
    LightLook const* k = LightKnown(LightKey(t));
    if (!k) {
        t.active = !t.active;
        k = LightKnown(LightKey(t));
        t.active = !t.active;
    }
    if (!k) {
        return false;
    }
    (LightLook&)t = *k;
    LightReveal(t);
    return true;
}

// Looks for the buttons and shows the circles; again later when it can't yet.
void LightFind(Light& t) {
    const ULONGLONG now = GetTickCount64();
    t.probeAt = 0;
    Light n = t;
    // A window still starting up can answer for only some of its buttons:
    // wait for every one its style promises instead of showing half of them.
    const LONG style = GetWindowLongW(t.target, GWL_STYLE);
    const bool found = LightProbe(n);
    const bool partial = found && !n.mac && !n.told && t.misses < 40 &&
                         (((style & WS_MINIMIZEBOX) && n.l[0] == n.r[0]) ||
                          ((style & WS_MAXIMIZEBOX) && n.l[1] == n.r[1]));
    if (!found || partial) {
        LightHide(t);
        ++t.misses;
        t.probeAt = now + (t.misses < 30 ? 40 : t.misses < 40 ? 250 : t.misses < 45 ? 1000 : 10000);
        return;
    }
    t.misses = 0;
    const bool same = t.shown && n.mac == t.mac && n.left == t.left && n.h == t.h &&
                      n.zoomed == t.zoomed && n.dpi == t.dpi && !memcmp(n.l, t.l, sizeof(n.l)) &&
                      !memcmp(n.r, t.r, sizeof(n.r));
    if (!same) {
        t = std::move(n);
        LightSample(t);
    }
    if (t.strip.empty()) {
        t.probeAt = now + 60;  // Covered: its color can't be seen yet.
        return;
    }
    if (!same) {
        t.active = GetForegroundWindow() == t.target;
        LightReveal(t);
    }
}

// A window that just came up: no waiting, so its own buttons aren't seen.
void LightOpen(HWND h) {
    Light* old = LightOf(h);
    if ((old && !old->parked) || !LightWanted(h)) {
        return;
    }
    if (old) {
        old->parked = false;
        old->settleAt = GetTickCount64() + 450;
        if (LightRecall(*old)) {
            old->probeAt = GetTickCount64() + 350;
        } else {
            LightFind(*old);
        }
        return;
    }
    auto n = std::make_unique<Light>();
    n->target = h;
    n->wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                             kLightClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, g_hInst,
                             nullptr);
    if (!n->wnd) {
        return;
    }
    LightCalm(n->wnd);
    LightCalm(h);
    SetPropW(n->wnd, kLightsFor, h);
    WCHAR cls[64] = L"";
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    DWORD pid = 0;
    HWND core = FindWindowExW(h, nullptr, L"Windows.UI.Core.CoreWindow", nullptr);
    GetWindowThreadProcessId(core ? core : h, &pid);
    const std::wstring path = ProcessPath(pid);
    n->app = L"light|" + path.substr(path.rfind(L'\\') + 1) + L"|" + cls;
    Light& t = *n;
    g_lights->all.push_back(std::move(n));
    const ULONGLONG now = GetTickCount64();
    t.settleAt = now + 450;  // The opening animation blends its colors.
    if (LightRecall(t)) {
        t.probeAt = now + 350;  // Make sure it's still like that.
    } else {
        LightFind(t);
    }
}

void LightsSync() {
    std::vector<HWND> want;
    EnumWindows(
        [](HWND h, LPARAM p) -> BOOL {
            auto& v = *(std::vector<HWND>*)p;
            if (LightWanted(h)) {
                v.push_back(h);
            }
            return v.size() < 40;
        },
        (LPARAM)&want);
    auto& all = g_lights->all;
    for (size_t i = all.size(); i-- > 0;) {
        if (std::find(want.begin(), want.end(), all[i]->target) == want.end() &&
            !(all[i]->parked && IsIconic(all[i]->target))) {
            LightFree(*all[i]);
            all.erase(all.begin() + i);
        }
    }
    const HWND fg = GetForegroundWindow();
    for (HWND h : want) {
        Light* t = LightOf(h);
        if (!t || t->parked) {
            LightOpen(h);
            continue;
        }
        LightCalm(h);  // Others (the minimize animation) turn it back on.
        if (const bool a = fg == h; a != t->active) {
            t->active = a;
            if (t->shown) {
                // The bar's other color, when it was seen before.
                if (LightLook const* k = LightKnown(LightKey(*t)); k && k->h == t->h) {
                    t->strip = k->strip;
                }
                LightDraw(*t);
            }
        }
        if (t->shown) {
            LightPlace(*t);
        }
    }
}

void LightsTick() {
    const ULONGLONG now = GetTickCount64();
    const HWND fg = GetForegroundWindow();
    const bool check = now >= g_lights->checkAt, color = g_lights->colorAt && now >= g_lights->colorAt;
    if (check) {
        g_lights->checkAt = now + 1000;
        LightsSync();
    }
    if (color) {
        g_lights->colorAt = 0;
    }
    POINT pt;
    GetCursorPos(&pt);
    const bool moved = pt.x != g_lights->cursor.x || pt.y != g_lights->cursor.y;
    g_lights->cursor = pt;
    for (auto& p : g_lights->all) {
        Light& t = *p;
        if (t.parked) {
            continue;
        }
        if (t.probeAt && now >= t.probeAt) {
            LightFind(t);
            continue;
        }
        if (!t.shown) {
            continue;
        }
        if (check && t.target == fg && !t.told) {
            // Gone (a video went full screen) or moved: look again.
            const int x = t.frame.right + (t.l[kLtClose] + t.r[kLtClose]) / 2;
            const int hit = LightHit(t.target, x, t.frame.top + (int)(14 * t.dpi / 96.0f));
            if (hit >= 0 && hit != HTCLOSE) {
                LightHide(t);
                t.probeAt = now + 200;
                continue;
            }
        }
        bool renamed = false;
        if (check && t.mac) {
            WCHAR b[200] = L"";
            InternalGetWindowText(t.target, b, ARRAYSIZE(b));
            renamed = t.title != b;
        }
        const bool settling = t.settleAt && now < t.settleAt;
        // A remembered color is right already; a new one follows the animation.
        const bool known = settling && LightKnown(LightKey(t));
        if (((check || color || t.settleAt) && !known && LightSample(t)) || renamed) {
            LightDraw(t);
        }
        if (!settling && (t.settleAt || check || color)) {
            t.settleAt = 0;
        }
        if (!settling && t.seen && (check || color)) {
            t.seen = false;
            LightLearn(LightKey(t), t);
        }
        if (moved) {
            RECT r = LightRect(t);
            if (t.mac) {
                r.right = r.left + (LONG)(kLightsW * t.dpi / 96);
            }
            const HWND at = PtInRect(&r, pt) ? GetAncestor(WindowFromPoint(pt), GA_ROOT) : nullptr;
            const bool over = at && at == (t.mac ? t.hit : t.target);
            if (over != t.hover) {
                t.hover = over;
                LightDraw(t);
            }
        }
    }
}

void CALLBACK LightsEvent(HWINEVENTHOOK, DWORD event, HWND h, LONG obj, LONG child, DWORD, DWORD) {
    if (obj != OBJID_WINDOW || child != 0 || !h || !g_lights) {
        return;
    }
    if (event == EVENT_OBJECT_CREATE) {
        if ((GetWindowLongPtrW(h, GWL_STYLE) & (WS_CAPTION | WS_CHILD)) == WS_CAPTION) {
            LightCalm(h);  // Before it's first shown.
        }
        return;
    }
    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        Light* t = LightOf(h);
        RECT f;
        if (!t || !t->shown || !LightFrame(h, &f)) {
            if (!t || t->parked) {
                LightOpen(h);
            }
            return;
        }
        if (IsIconic(h) || (GetWindowLongPtrW(h, GWL_STYLE) & WS_CAPTION) != WS_CAPTION) {
            LightHide(*t);
            t->probeAt = GetTickCount64() + 100;
            return;
        }
        const bool sized = f.right - f.left != t->frame.right - t->frame.left;
        if ((bool)IsZoomed(h) != t->zoomed || LightDpi(h) != t->dpi) {
            t->settleAt = GetTickCount64() + 450;
            if (LightRecall(*t)) {
                t->probeAt = GetTickCount64() + 350;
            } else {
                LightFind(*t);
            }
            return;
        }
        if (sized) {
            t->probeAt = GetTickCount64() + 250;  // Still where they were?
        }
        t->frame = f;
        if (t->mac && sized) {
            LightDraw(*t);
            return;
        }
        const RECT box = LightRect(*t);
        for (HWND w : {t->wnd, t->mac ? t->hit : nullptr}) {
            if (w) {
                SetWindowPos(w, nullptr, box.left, box.top, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
        return;
    }
    if (event == EVENT_SYSTEM_MINIMIZESTART) {
        if (Light* t = LightOf(h)) {
            LightHide(*t);
            t->parked = true;
        }
        return;
    }
    if (event == EVENT_OBJECT_HIDE ||
        event == EVENT_OBJECT_DESTROY) {
        auto& all = g_lights->all;
        for (size_t i = 0; i < all.size(); i++) {
            if (all[i]->target == h) {
                LightFree(*all[i]);
                all.erase(all.begin() + i);
                break;
            }
        }
        return;
    }
    if (event == EVENT_OBJECT_SHOW || event == EVENT_SYSTEM_MINIMIZEEND ||
        event == EVENT_OBJECT_UNCLOAKED) {
        LightOpen(h);
    }
    if (event == EVENT_SYSTEM_FOREGROUND) {
        LightOpen(h);
        LightsSync();
        g_lights->colorAt = GetTickCount64() + 180;  // The title bar changes color.
        return;
    }
    if (!g_lights->syncTimer) {  // Bursts: once, a moment later.
        g_lights->syncTimer = SetTimer(nullptr, 0, 30, [](HWND, UINT, UINT_PTR id, DWORD) {
            KillTimer(nullptr, id);
            g_lights->syncTimer = 0;
            LightsSync();
        });
    }
}

// The circles at the left, and the empty place of the old buttons, which drags
// the window like the rest of the title bar.
LRESULT CALLBACK LightWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    static int down = -1;  // The circle pressed, 3: dragging.
    static POINT grab{};
    Light* t = g_lights ? LightOf((HWND)GetWindowLongPtrW(hwnd, GWLP_USERDATA)) : nullptr;
    if (!t || t->hit != hwnd) {
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    auto circle = [&] {
        const float x = GET_X_LPARAM(lp) * 96.0f / t->dpi;
        return x >= kLightsW || x < 0 || GET_Y_LPARAM(lp) < 0 || GET_Y_LPARAM(lp) > t->h ? 3
               : x < 29                                                                   ? kLtMin
               : x < 49                                                                   ? kLtMax
                                                                                          : kLtClose;
    };
    const LONG_PTR st = GetWindowLongPtrW(t->target, GWL_STYLE);
    auto zoom = [&] {
        if (st & WS_MAXIMIZEBOX) {
            PostMessageW(t->target, WM_SYSCOMMAND, IsZoomed(t->target) ? SC_RESTORE : SC_MAXIMIZE, 0);
        }
    };
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_RBUTTONUP:
            if (WidgetsState* ws = g_widgets; ws && ws->top && circle() == kLtMax) {
                PostMessageW(ws->top, kWmTileMenu, (WPARAM)t->target, 0);
            }
            return 0;
        case WM_LBUTTONDOWN: {
            down = circle();
            SetCapture(hwnd);
            if (down == 3) {
                SetForegroundWindow(t->target);
                POINT pt;
                GetCursorPos(&pt);
                RECT r;
                GetWindowRect(t->target, &r);
                grab = {pt.x - r.left, pt.y - r.top};
            }
            return 0;
        }
        case WM_MOUSEMOVE:
            if (down == 3 && !IsZoomed(t->target)) {
                POINT pt;
                GetCursorPos(&pt);
                SetWindowPos(t->target, nullptr, pt.x - grab.x, pt.y - grab.y, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
            }
            return 0;
        case WM_CAPTURECHANGED:
            down = -1;
            return 0;
        case WM_LBUTTONUP: {
            const int was = down;
            const HWND target = t->target;
            ReleaseCapture();
            if (was != circle()) {
                return 0;  // Slid off it: changed their mind.
            }
            if (was == kLtClose) {
                PostMessageW(target, WM_SYSCOMMAND, SC_CLOSE, 0);
            } else if (was == kLtMin && (st & WS_MINIMIZEBOX)) {
                PostMessageW(target, WM_SYSCOMMAND, SC_MINIMIZE, 0);
            } else if (was == kLtMax) {
                zoom();
            }
            return 0;
        }
        case WM_LBUTTONDBLCLK:
            if (circle() == 3) {
                zoom();
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void LightsThreadProc() {
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = LightWndProc;
    wc.hInstance = g_hInst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kLightClass;
    RegisterClassExW(&wc);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);  // To keep up with drags.
    LightsState state;
    g_lights = &state;
    std::vector<HWINEVENTHOOK> hooks;
    for (auto [a, b] : {std::pair<DWORD, DWORD>{EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
                        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
                        {EVENT_OBJECT_CREATE, EVENT_OBJECT_REORDER},
                        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
                        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED}}) {
        hooks.push_back(SetWinEventHook(a, b, nullptr, LightsEvent, 0, 0,
                                        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNTHREAD));
    }
    const UINT_PTR tick =
        SetTimer(nullptr, 0, 60, [](HWND, UINT, UINT_PTR, DWORD) { LightsTick(); });
    g_lightsTid = GetCurrentThreadId();
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        DispatchMessageW(&msg);
    }
    KillTimer(nullptr, tick);
    for (HWINEVENTHOOK h : hooks) {
        if (h) {
            UnhookWinEvent(h);
        }
    }
    EnumWindows(
        [](HWND h, LPARAM) -> BOOL {
            if ((GetWindowLongPtrW(h, GWL_STYLE) & WS_CAPTION) == WS_CAPTION) {
                LightCalm(h, FALSE);
            }
            return TRUE;
        },
        0);
    for (auto& t : state.all) {
        LightFree(*t);
    }
    g_lights = nullptr;
    UnregisterClassW(kLightClass, g_hInst);
}

void StartLights() {
    if (g_s.trafficLights && !g_lightsThread.joinable()) {
        g_lightsThread.start(LightsThreadProc);
    }
}

void StopLights() {
    if (!g_lightsThread.joinable()) {
        return;
    }
    while (!g_lightsTid) {  // Still starting.
        Sleep(5);
    }
    PostThreadMessageW(g_lightsTid, WM_QUIT, 0, 0);
    g_lightsThread.join();
    g_lightsTid = 0;
}

bool IsShellProcess() {
    PCWSTR cmd = GetCommandLineW();
    if (wcsstr(cmd, L"/factory,") || wcsstr(cmd, L"-Embedding")) {
        return false;
    }
    if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        DWORD pid = 0;
        GetWindowThreadProcessId(tray, &pid);
        return pid == GetCurrentProcessId();
    }
    // No taskbar yet: this process is starting the shell, unless it was
    // started with a folder to open.
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(cmd, &argc);
    if (argv) {
        LocalFree(argv);
    }
    return argc <= 1;
}

////////////////////////////////////////////////////////////////////////////////
// File Explorer glass: the blur Windows offers for whole windows falls back to
// a flat dark color at times (even with transparency turned on), so the window
// looked see-through only sometimes. A plain tinted layer is always
// see-through; whatever blur is asked for File Explorer becomes that.

struct AccentPolicyX {
    int state, flags;
    DWORD color;  // AABBGGRR.
    int anim;
};
struct CompAttrX {
    DWORD attr;
    PVOID data;
    SIZE_T size;
};
using SetComp_t = BOOL(WINAPI*)(HWND, CompAttrX*);
SetComp_t SetComp_Original;
const DWORD kAccentAttr = 19;
// A tinted see-through layer in this color (without the flag, 2, Windows fills
// it with the accent color): the widgets' tint.
AccentPolicyX g_explorerAccent{2, 2, 0x992E1F1E, 0};

bool IsExplorerWindow(HWND h) {
    WCHAR c[32] = L"";
    return h && GetClassNameW(h, c, ARRAYSIZE(c)) && wcscmp(c, L"CabinetWClass") == 0;
}

BOOL WINAPI SetComp_Hook(HWND h, CompAttrX* d) {
    if (d && d->attr == kAccentAttr && g_s.explorerGlass && !g_unloading && IsExplorerWindow(h)) {
        AccentPolicyX a = g_explorerAccent;
        CompAttrX mine{kAccentAttr, &a, sizeof(a)};
        return SetComp_Original(h, &mine);
    }
    return SetComp_Original(h, d);
}

// Put on again when the window comes to the front, in case something took it
// away meanwhile.
void ApplyExplorerGlass(HWND h) {
    DWORD pid = 0;
    if (!g_s.explorerGlass || !SetComp_Original || !IsExplorerWindow(h) ||
        !GetWindowThreadProcessId(h, &pid) || pid != GetCurrentProcessId()) {
        return;
    }
    AccentPolicyX a = g_explorerAccent;
    CompAttrX mine{kAccentAttr, &a, sizeof(a)};
    SetComp_Original(h, &mine);
    // Not extended: an extended frame turns the toolbar area black when its
    // controls are see-through.
    const MARGINS m{0, 0, 0, 0};
    using Ext_t = HRESULT(WINAPI*)(HWND, const MARGINS*);
    static Ext_t ext = (Ext_t)GetProcAddress(
        LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32),
        "DwmExtendFrameIntoClientArea");
    if (ext) {
        ext(h, &m);
    }
}

void HookExplorerGlass() {
    if (void* f = (void*)GetProcAddress(GetModuleHandleW(L"user32.dll"),
                                        "SetWindowCompositionAttribute")) {
        Wh_SetFunctionHook(f, (void*)SetComp_Hook, (void**)&SetComp_Original);
    }
}

// An explorer.exe besides the shell's that only holds folder windows (some ways
// of opening one, and Control Panel, start it): just the glass is needed there.
bool g_glassOnly = false;

BOOL Wh_ModInit() {
    if (!IsShellProcess()) {
        LoadSettings();
        if (!g_s.explorerGlass) {
            return FALSE;
        }
        g_glassOnly = true;
        HookExplorerGlass();
        return TRUE;
    }
    LoadSettings();
    DiagLog(L"Init: mag=%.2f labels=%d", g_s.magnification, g_s.labels);

    if (!LoadTaskbarSymbols()) {
        return FALSE;
    }
    HookDesktopWatermark();
    HookExplorerGlass();

    g_runMsg = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&LabelWndProc, &g_hInst);

    Gdiplus::GdiplusStartupInput gdipInput;
    Gdiplus::GdiplusStartup(&g_gdipToken, &gdipInput, nullptr);
    StartBgWorker();
    FixLeftVolume();
    StartBootScreen();

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = LabelWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = kLabelClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);

    return TRUE;
}

HANDLE g_ownStop = nullptr, g_ownThread = nullptr;
DWORD WINAPI OwnSettingsThread(void*);

void Wh_ModAfterInit() {
    if (g_glassOnly) {
        return;
    }
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_scanThread = CreateThread(nullptr, 0, ScanThreadProc, nullptr, 0, nullptr);
    StartDesktopClock();
    StartKeys();
    StartLights();
    g_ownStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_ownStop) {
        g_ownThread = CreateThread(nullptr, 0, OwnSettingsThread, nullptr, 0, nullptr);
    }
}

void Wh_ModBeforeUninit() {
    if (g_ownThread) {
        SetEvent(g_ownStop);
        WaitForSingleObject(g_ownThread, INFINITE);
        CloseHandle(g_ownThread);
        g_ownThread = nullptr;
    }
    if (g_ownStop) {
        CloseHandle(g_ownStop);
        g_ownStop = nullptr;
    }
    g_unloading = true;
    if (g_glassOnly) {
        return;
    }
    StopLights();
    StopKeys();
    StopDesktopClock();
    StopLoud();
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

// Every thread that uses them has ended: free what the desktop globals hold
// (GDI+ bitmaps, the camera) while GDI+ and COM are still up. The globals
// themselves have no destructors (they would run at Explorer exit).
void ReleaseDesktopGlobals() {
    g_lock.bg.reset();
    g_lock.open.clear();
    g_notch = NotchState{};
    {
        std::lock_guard<std::mutex> lock(g_ncLock);
        g_ncMedia = NcMedia{};
    }
    std::vector<ShelfItem>().swap(g_shelf);
    g_over = OverState{};
    {
        std::lock_guard<std::mutex> lock(g_mirror.lock);
        g_mirror.reader = nullptr;
        g_mirror.cap = nullptr;
        std::vector<uint32_t>().swap(g_mirror.px);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    if (g_glassOnly) {
        return;
    }
    StopBootScreen();
    {
        std::lock_guard<std::mutex> lock(g_scanLock);
        DestroyAllDocks();
    }
    StopIconWorker();
    StopBgWorker();
    ReleaseDesktopGlobals();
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

// Follows the choices made in System Settings, and switches Light and Dark by
// the hour when "Auto" is chosen.
std::mutex g_settingsLock;

void ApplySettings();

std::wstring OwnValues() {
    static const PCWSTR kNames[] = {
        L"magnification", L"iconSize", L"glassTint", L"dockTrash", L"clickMinimizes",
        L"desktopClock", L"hideDesktopWidgets", L"keepDockVisible", L"dockHideWithApps",
        L"spotlight", L"trafficLights", L"notch", L"jellyEffect", L"hotCorners", L"altTab",
        L"quickLook", L"notchNotifications", L"explorerGlass", L"menuBarMenus", L"menuBarOnTop",
        L"menuBarWindowsLogo", L"nativeIndicator", L"clockSize", L"bounceOnLaunch", L"labels",
        L"animationSpeed", L"macIcons", L"iconStyle", L"accentColor", L"macStyle", L"siri"};
    std::wstring r;
    for (PCWSTR n : kNames) {
        int v = 0;
        r += OwnSetting(n, &v) ? std::to_wstring(v) + L"," : L"-,";
    }
    return r;
}

void AutoTheme() {
    int on = 0;
    if (!OwnSetting(L"autoTheme", &on) || !on) {
        return;
    }
    SYSTEMTIME t;
    GetLocalTime(&t);
    const DWORD light = t.wHour >= 6 && t.wHour < 18;
    const PCWSTR key = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
    DWORD now = 0, n = sizeof(now);
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &now,
                     &n) == ERROR_SUCCESS &&
        now == light) {
        return;
    }
    RegSetKeyValueW(HKEY_CURRENT_USER, key, L"AppsUseLightTheme", REG_DWORD, &light, sizeof(light));
    RegSetKeyValueW(HKEY_CURRENT_USER, key, L"SystemUsesLightTheme", REG_DWORD, &light,
                    sizeof(light));
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)L"ImmersiveColorSet",
                        SMTO_ABORTIFHUNG, 500, nullptr);
}

DWORD WINAPI OwnSettingsThread(void*) {
    HKEY key = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kOwnKey, 0, nullptr, 0, KEY_NOTIFY, nullptr, &key,
                        nullptr) != ERROR_SUCCESS) {
        return 0;
    }
    HANDLE changed = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    std::wstring seen = OwnValues();
    HANDLE both[] = {g_ownStop, changed};
    bool armed = false;
    for (;;) {
        AutoTheme();
        if (!armed) {
            armed = RegNotifyChangeKeyValue(key, FALSE, REG_NOTIFY_CHANGE_LAST_SET, changed,
                                            TRUE) == ERROR_SUCCESS;
        }
        const DWORD w = WaitForMultipleObjects(2, both, FALSE, 60000);
        if (w == WAIT_OBJECT_0 || w == WAIT_FAILED) {
            break;
        }
        if (w != WAIT_OBJECT_0 + 1) {
            continue;
        }
        armed = false;
        // Several values may be written together.
        if (WaitForSingleObject(g_ownStop, 200) == WAIT_OBJECT_0) {
            break;
        }
        std::wstring now = OwnValues();
        if (now != seen) {
            seen = now;
            ApplySettings();
        }
    }
    CloseHandle(changed);
    RegCloseKey(key);
    return 0;
}

void Wh_ModSettingsChanged() {
    ApplySettings();
}

void ApplySettings() {
    std::lock_guard<std::mutex> one(g_settingsLock);
    Wh_Log(L"Settings changed");
    if (g_glassOnly) {
        LoadSettings();
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_scanLock);
        DestroyAllDocks();
        StopLights();
        StopKeys();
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
    StartKeys();
    StartLights();
}

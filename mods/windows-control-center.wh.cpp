// ==WindhawkMod==
// @id              windows-control-center
// @name            Windows Control Center
// @description     An iOS-style control center and notification panel for Windows. Swipe or scroll down from the top edge to open a full-screen liquid-glass panel with quick tiles, volume and brightness sliders, now playing and notifications.
// @version         1.1
// @license         MIT
// @author          itzderix
// @github          https://github.com/itzderix
// @include         windhawk.exe
// @compilerOptions -lgdi32 -lgdiplus -lole32 -loleaut32 -luuid -liphlpapi -ldxva2 -lshell32 -ladvapi32 -luser32 -lmsimg32 -lwlanapi -lhid -lcfgmgr32 -lpowrprof -lshlwapi -lruntimeobject -lwbemuuid -lbthprops
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModReadme==
/*
# Windows Control Center

![Screenshot 1](https://raw.githubusercontent.com/itzderix/screenshots/main/Screenshot%202026-12-24%20024150.png)

![Screenshot 2](https://raw.githubusercontent.com/itzderix/screenshots/main/Screenshot%202026-12-24%20024212.png)

An iOS / Android style control center and notification panel for Windows, drawn
as see-through liquid glass.

## How it differs from similar mods
* **[Mac OS 27 Finder Bar](https://windhawk.net/mods/mac-os-27-finder-bar)** has
a glass Control Center with Wi-Fi network lists, Bluetooth, media, display and
sound controls, optional tiles and a notifications panel. It opens from a menu
bar that is always on screen.
* **[Mac Island & Dock](https://windhawk.net/mods/mac-island-dock)** has a
control center, notification list and Now Playing, opened from an island at the
top of the screen, and can join Wi-Fi networks.
* **[Wireless Quick Settings](https://windhawk.net/mods/wireless-quick-settings)**
is a tray flyout with Wi-Fi and Bluetooth lists: joining and disconnecting
networks, pairing, and connecting Bluetooth audio. The pop-ups here cover much
of the same ground.

This mod adds no menu bar, island or tray icon: nothing is on screen until you
open a full-screen overlay with a gesture, scroll or desktop double-click. It
has its own tile grid, tile groups and edit mode. The Wi-Fi and Bluetooth
pop-ups let you pick a connection without leaving that overlay.

## Features
* **Open:** swipe down with two fingers on the touchpad, scroll at the top edge
of the screen, or double-click the empty desktop.
* **Close:** swipe up, press `Esc`, or click empty space.
* **Panels:** swipe left / right to switch between Control Center and
Notifications (or merge them in edit mode).
* **Tiles:** click to toggle, hold for the matching Windows settings page.
Active tiles light up in color.
* **Wi-Fi name:** when the slot to the right of the Wi-Fi tile inside its group
is empty, the connected network name is shown there.
* **Sliders:** click or drag volume and brightness. Click the icon to mute /
toggle auto brightness. The volume icon shows a speaker, a headset (3.5 mm jack)
or Bluetooth depending on where the sound goes.
* **Flashlight:** closes the control center and turns the screen white. Click
the white screen (or press a key) to turn it off, the control center comes back
in place.
* **Rearrange:** right-click and drag tiles (left-click and drag in edit mode).
Drop onto the middle of another tile to group. Inside a group a tile can be
dropped on any slot, also an empty one. The tile you drag leaves no ghost copy
behind.
* **Edit mode (pencil):** remove, resize and add tiles, tile names, panel merge,
background transparency and blur.
* **Power tiles:** Shut down, Restart and Sleep (shut down and restart ask for
confirmation).
* **Right-click:** Wi-Fi or Bluetooth opens a pop-up list; the speed text in
the header shows data usage.
* **Disconnect:** every connected Wi-Fi network or Bluetooth device in the
pop-up has a Disconnect button (Bluetooth Low Energy devices are listed, but
can only be disconnected in Windows settings).
* **Stop / Refresh:** buttons at the top of both pop-ups. Refresh searches
again. Stop ends the "searching" state and ignores new results (the Wi-Fi
list is frozen until Refresh).
* **Data usage:** the Wi-Fi pop-up shows today's and this calendar month's
use of the current network, as counted by Windows.
* **Mouse wheel on the side margins:** with the pointer left or right of the
tiles, scroll forward to move right and backward to move left, like a
touchpad swipe.
* **Dark toggle** under the battery, **Adaptive icons** in edit mode, background
app count in the header.
* **Now Playing:** album art / video thumbnail (read from the Windows media
session, like the Android media session metadata) as a soft gradient across the
top, plus play / pause / next / previous.
* **Notifications:** click to open the app, swipe away to dismiss.
* With Adaptive icons on, icons turn dark over bright areas.

## What this mod changes on your system
Changes made with these tiles last only while the mod runs:

* Do Not Disturb, Game Mode and dark mode (registry values).
* Night light (its undocumented CloudStore `Data` value).
* Automatic brightness, and brightness if the normal brightness call fails
  (written into the current power plan).
* Energy saver (through an undocumented Windows notification state).

The original values are restored when the mod is disabled or updated. After a
restart, sign-out, shutdown or crash, they are restored the next time the mod
starts. For example, dark mode turned on from the panel is gone after a reboot.

Wi-Fi and Bluetooth radios, airplane mode, hotspot, volume and microphone stay
as you set them.

The pop-ups also make changes that **stay after the mod is disabled or
removed**, as they would if made in Windows settings:

* **Joining a Wi-Fi network** saves a profile for your user account, with the
password and automatic connection. Entering a password again for a saved
network replaces its profile. A new profile is deleted only if the connection
fails within 20 seconds. Remove it under Settings > Network & internet > Wi-Fi
> Manage known networks.
* **Choosing a nearby Bluetooth device** pairs it. Remove it in Bluetooth
settings.

Connecting and disconnecting Bluetooth devices does not enable, disable or
install any device service.

The mod uses a low-level mouse hook to detect scrolling at the top edge and
desktop double-clicks. To check for desktop icons, it writes a small temporary
buffer into the Explorer process.

## Limitations
* Listing Wi-Fi networks may need Location to be turned on in Windows.
* The Wi-Fi pop-up joins open and WPA/WPA2/WPA3-Personal networks. Enterprise
and WEP networks are added through Windows settings.
* The Bluetooth pop-up can connect paired audio devices. Other devices connect
by themselves or through Bluetooth settings, and a newly paired device may need
to be finished there.
* "Hide default Windows Quick Settings / Notification Center" may only work for
  the Notification Center on an English Windows, because it is recognized by
  its window title.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- triggerHeight: 8
  $name: Trigger zone height (px)
  $description: How close to the top edge of the screen the cursor must be for a scroll or swipe to open the control center.
- scrollDirection: any
  $name: Mouse-wheel direction that opens it
  $description: Closing uses the opposite direction. Touchpad swipes always use down = open, up = close.
  $options:
  - any: Any direction
  - down: Scroll down only
  - up: Scroll up only
- openPanel: control
  $name: Which panel opens first
  $description: Choose what opens when you scroll at the top edge. The split options work like an Android notch.
  $options:
  - control: Always the Control Center
  - rightControl: Right half of the screen = Control Center, left half = Notifications
  - leftControl: Left half of the screen = Control Center, right half = Notifications
- touchpadSwipe: true
  $name: Two-finger touchpad swipes
  $description: Swipe down to open, up to close, left or right to switch between Control Center and Notifications (endlessly).
- touchpadZone: edge
  $name: Where a touchpad swipe-down opens it
  $options:
  - edge: Cursor on the top edge of the screen or on the empty desktop
  - anywhere: Anywhere (also triggers while scrolling pages down)
- touchpadInvert: false
  $name: Swap touchpad swipe directions
  $description: Turn this on if you want swipe up to open and swipe down to close.
- doubleTapDesktop: true
  $name: Double-click an empty desktop area to open
- gridColumns: 6
  $name: Tile grid columns
- tileSize: 150
  $name: Tile size (px at 1080p height)
  $description: Maximum size of one grid cell. Smaller values give a more compact, centered panel.
- cornerRadius: 50
  $name: Corner roundness (0-50)
  $description: Radius as a percentage of the tile size. 50 makes tiles fully round (pill / circle).
- shadowStrength: 3
  $name: Shadow strength (0-10)
  $description: Drop shadow under every glass pane. 0 disables it.
- refraction: 6
  $name: Glass refraction strength (0-10)
  $description: How strongly the rim of each pane bends the background. 6 is the physical default, 0 disables refraction (and the see-through frosted interior).
- liveRefraction: false
  $name: Live refraction (follows moving content behind the panel)
  $description: Re-captures the desktop behind the panel a few times per second. To avoid the panel refracting itself it has to be excluded from screen captures while this is on, so screenshots and recordings will NOT show the control center. Leave it off if you want to screenshot the panel.
- blurStrength: 1
  $name: Background blur strength (0-10)
  $description: Also adjustable with the range slider in edit mode (the slider value is reset when you change settings here).
- tintOpacity: 0
  $name: Background dark tint (0-255)
  $description: Lower values make the whole panel more see-through. Also adjustable with the range slider in edit mode.
- showNetworkSpeed: true
  $name: Show network speed
  $description: Shows the download and upload speed in the header and the Network tile.
- use24Hour: false
  $name: Use 24-hour clock
- hideFromScreenshots: false
  $name: Hide from screenshots and screen recordings
  $description: When ON the control center never appears in screen captures. When OFF it can be captured (unless Live refraction is enabled).
- hideDefaultNotifications: false
  $name: Hide default Windows toast notifications
  $description: Moves Windows' own toast pop-ups off-screen. They are still captured into the Notifications panel.
- hideDefaultControlCenter: false
  $name: Hide default Windows Quick Settings / Notification Center
  $description: Moves the built-in Quick Settings and Notification Center flyouts off-screen when they open (Win+A, Win+N, tray click).
*/
// ==/WindhawkModSettings==
// clang-format on

// clang-format off
#include <windows.h>
#include <commctrl.h>
#include <devicetopology.h>
#include <endpointvolume.h>
#include <highlevelmonitorconfigurationapi.h>
#include <iphlpapi.h>
#include <ks.h>
#include <ksproxy.h>
#include <mmdeviceapi.h>
#include <physicalmonitorenumerationapi.h>
#include <propidl.h>
#include <sddl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <tlhelp32.h>
#include <uiautomation.h>
#include <wincodec.h>
#include <windowsx.h>
#include <wlanapi.h>
#include <cfgmgr32.h>
#include <bluetoothapis.h>
#include <hidsdi.h>
#include <powrprof.h>
#include <shlwapi.h>
#include <wbemidl.h>
#undef GetCurrentTime
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.Networking.NetworkOperators.h>
#include <winrt/Windows.Storage.Streams.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <deque>
#include <functional>
#include <cmath>
#include <cstdint>
#include <map>
#include <string>
#include <tuple>
#include <vector>
using std::max;
using std::min;
#include <gdiplus.h>
#include <windhawk_utils.h>
using namespace Gdiplus;
// clang-format on

// ---------------------------------------------------------------- settings
struct Settings {
    int trigger = 30, dir = 0, cols = 6, blur = 1, tint = 0,
        radius = 50, tile = 150, openMode = 0;
    int shadow = 3, refr = 6, liveHz = 2, tpZone = 0;
    bool h24 = false, hideToast = false, hideCC = false, noCapture = false,
         dtap = true;
    bool tpSwipe = true, tpInvert = false, netSpeed = true, live = false,
         names = false, merge = false, darkUI = false, adaptive = false;
    int tileClear = 75;  // tile transparency in %
    std::wstring font = L"SF Pro Display";
};
static Settings S;
static bool g_fontDirty = true;
static bool g_cacheDirty = true;
// copies of the settings that the mouse-hook thread reads
static std::atomic<int> h_trigger{8}, h_dir{0};
static std::atomic<bool> h_tpSwipe{true}, h_tpInvert{false}, h_dtap{true};
// values of the settings page, to detect which one the user changed
static int g_setTint = -1, g_setBlur = -1;
// stored values are per Windows user (mod storage is machine-wide)
static std::wstring UserSid() {
    std::wstring sid;
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return sid;
    alignas(TOKEN_USER) BYTE buf[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD len = 0;
    LPWSTR text = nullptr;
    if (GetTokenInformation(token, TokenUser, buf, sizeof buf, &len) &&
        ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buf)->User.Sid,
                               &text)) {
        sid = text;
        LocalFree(text);
    }
    CloseHandle(token);
    return sid;
}
static std::wstring UKey(const wchar_t* name) {
    static const std::wstring sid = UserSid();
    return std::wstring(name) + L"_" + sid;
}
static int UGet(const wchar_t* name, int def) {
    return Wh_GetIntValue(UKey(name).c_str(), def);
}
static void USet(const wchar_t* name, int v) {
    Wh_SetIntValue(UKey(name).c_str(), v);
}

static void LoadSettings() {
    S.trigger = max(1, Wh_GetIntSetting(L"triggerHeight"));
    S.cols = std::clamp(Wh_GetIntSetting(L"gridColumns"), 4, 12);
    S.tile = std::clamp(Wh_GetIntSetting(L"tileSize"), 80, 300);
    S.radius = std::clamp(Wh_GetIntSetting(L"cornerRadius"), 0, 50);
    S.blur = std::clamp(Wh_GetIntSetting(L"blurStrength"), 0, 10);
    S.tint = std::clamp(Wh_GetIntSetting(L"tintOpacity"), 0, 255);
    S.shadow = std::clamp(Wh_GetIntSetting(L"shadowStrength"), 0, 10);
    S.refr = std::clamp(Wh_GetIntSetting(L"refraction"), 0, 10);
    S.live = Wh_GetIntSetting(L"liveRefraction") != 0;
    S.h24 = Wh_GetIntSetting(L"use24Hour") != 0;
    S.dtap = Wh_GetIntSetting(L"doubleTapDesktop") != 0;
    S.noCapture = Wh_GetIntSetting(L"hideFromScreenshots") != 0;
    S.hideToast = Wh_GetIntSetting(L"hideDefaultNotifications") != 0;
    S.hideCC = Wh_GetIntSetting(L"hideDefaultControlCenter") != 0;
    auto dirSetting = WindhawkUtils::StringSetting::make(L"scrollDirection");
    PCWSTR d = dirSetting.get();
    S.dir = !wcscmp(d, L"down") ? 1 : !wcscmp(d, L"up") ? 2 : 0;
    auto openSetting = WindhawkUtils::StringSetting::make(L"openPanel");
    PCWSTR op = openSetting.get();
    S.openMode = !wcscmp(op, L"rightControl")  ? 1
                 : !wcscmp(op, L"leftControl") ? 2
                                                       : 0;
    S.tpSwipe = Wh_GetIntSetting(L"touchpadSwipe") != 0;
    auto zoneSetting = WindhawkUtils::StringSetting::make(L"touchpadZone");
    S.tpZone = !wcscmp(zoneSetting.get(), L"anywhere") ? 1 : 0;
    S.tpInvert = Wh_GetIntSetting(L"touchpadInvert") != 0;
    S.netSpeed = Wh_GetIntSetting(L"showNetworkSpeed") != 0;
    g_setTint = S.tint;
    g_setBlur = S.blur;
    int ot = UGet(L"uiTint", -1),
        ob = UGet(L"uiBlur", -1);  // set by the edit-mode sliders
    if (ot >= 0)
        S.tint = std::clamp(ot, 0, 255);
    if (ob >= 0)
        S.blur = std::clamp(ob, 0, 10);
    S.merge = UGet(L"uiMerge", 0) != 0;  // edit-mode toggle, off by default
    S.names = UGet(L"uiNames", 0) != 0;
    S.darkUI = UGet(L"uiDark", 0) != 0;
    S.adaptive = UGet(L"uiAdaptive", 0) != 0;
    S.tileClear = std::clamp(UGet(L"uiTile", 75), 0, 100);
    h_trigger = S.trigger;
    h_dir = S.dir;
    h_tpSwipe = S.tpSwipe;
    h_tpInvert = S.tpInvert;
    h_dtap = S.dtap;
    g_fontDirty = true;
    g_cacheDirty = true;
}

// ---------------------------------------------------------------- tiles
enum Kind { K_TOGGLE, K_ACTION, K_SLIDER, K_STATUS, K_GROUP, K_MEDIA };
struct Def {
    const wchar_t *id, *name, *settings;
    int kind, w, h;
};
static const Def DEFS[] = {
    {L"wifi", L"Wi-Fi", L"ms-settings:network-wifi", K_TOGGLE, 2, 1},
    {L"bluetooth", L"Bluetooth", L"ms-settings:bluetooth", K_TOGGLE, 1, 1},
    {L"airplane", L"Airplane", L"ms-settings:network-airplanemode", K_TOGGLE, 1,
     1},
    {L"netspeed", L"Network", L"ms-settings:network-status", K_STATUS, 2, 1},
    {L"volume", L"Volume", L"ms-settings:sound", K_SLIDER, 1, 2},
    {L"brightness", L"Brightness", L"ms-settings:display", K_SLIDER, 1, 2},
    {L"mute", L"Mute", L"ms-settings:sound", K_TOGGLE, 1, 1},
    {L"mic", L"Mic off", L"ms-settings:privacy-microphone", K_TOGGLE, 1, 1},
    {L"dnd", L"Do Not Disturb", L"ms-settings:notifications", K_TOGGLE, 2, 1},
    {L"flashlight", L"Flashlight", L"ms-settings:display", K_TOGGLE, 1, 1},
    {L"hotspot", L"Hotspot", L"ms-settings:network-mobilehotspot", K_TOGGLE, 1,
     1},
    {L"captions", L"Captions", L"ms-settings:easeofaccess-captions", K_ACTION,
     1, 1},
    {L"voicetyping", L"Voice typing", L"ms-settings:speech", K_ACTION, 1, 1},
    {L"phonelink", L"Phone Link", L"ms-settings:mobile-devices", K_ACTION, 1,
     1},
    {L"settings", L"Settings", L"ms-settings:", K_ACTION, 1, 1},
    {L"clipboard", L"Clipboard", L"ms-settings:clipboard", K_ACTION, 1, 1},
    {L"nearby", L"Nearby share", L"ms-settings:crossdevice", K_ACTION, 1, 1},
    {L"calculator", L"Calculator", L"ms-settings:", K_ACTION, 1, 1},
    {L"gamemode", L"Game Mode", L"ms-settings:gaming-gamemode", K_TOGGLE, 1, 1},
    {L"camera", L"Camera / QR", L"ms-settings:privacy-webcam", K_ACTION, 1, 1},
    {L"power", L"Energy saver", L"ms-settings:batterysaver", K_TOGGLE, 1, 1},
    {L"cast", L"Cast", L"ms-settings:connecteddevices", K_ACTION, 1, 1},
    {L"nightlight", L"Night light", L"ms-settings:nightlight", K_TOGGLE, 1, 1},
    {L"darkmode", L"Dark mode", L"ms-settings:colors", K_TOGGLE, 1, 1},
    {L"snip", L"Screenshot", L"ms-settings:easeofaccess-keyboard", K_ACTION, 1,
     1},
    {L"lock", L"Lock", L"ms-settings:signinoptions", K_ACTION, 1, 1},
    {L"shutdown", L"Shut down", L"ms-settings:powersleep", K_ACTION, 1, 1},
    {L"restart", L"Restart", L"ms-settings:powersleep", K_ACTION, 1, 1},
    {L"sleep", L"Sleep", L"ms-settings:powersleep", K_ACTION, 1, 1},
    {L"media", L"Now Playing", L"ms-settings:sound", K_MEDIA, 2, 2},
};
static const Def* FindDef(const std::wstring& id) {
    for (auto& d : DEFS)
        if (id == d.id)
            return &d;
    return nullptr;
}
// only simple toggle / action tiles may live inside a group
static bool CanGroup(const Def* d) {
    return d && (d->kind == K_TOGGLE || d->kind == K_ACTION);
}
// every tile that is switched on turns iOS blue
struct Look {
    Color fill, ink;
};
static Look OnLookLight(const std::wstring& id) {
    const Color white(255, 255, 255, 255);
    const Color whiteTile(
        248, 255, 255,
        255);  // lit tile: white glass, coloured icon (like Do Not Disturb)
    if (id == L"bluetooth" || id == L"gamemode")
        return {whiteTile, Color(255, 10, 132, 255)};  // blue icon
    if (id == L"mic")
        return {whiteTile, Color(255, 255, 69, 58)};  // red icon
    if (id == L"darkmode")
        return {whiteTile, Color(255, 10, 132, 255)};  // blue icon
    if (id == L"flashlight")
        return {Color(238, 255, 159, 10), white};  // amber
    if (id == L"hotspot")
        return {Color(238, 48, 209, 88), white};  // green
    if (id == L"power" || id == L"airplane" || id == L"dnd" ||
        id == L"nightlight")                          // yellow
        return {whiteTile, Color(255, 255, 196, 0)};  // white tile, yellow icon
    return {Color(238, 10, 132, 255), white};
}

static Look OnLook(const std::wstring& id) {
    Look l = OnLookLight(id);
    if (!S.darkUI)
        return l;
    bool whiteInk =
        l.ink.GetR() == 255 && l.ink.GetG() == 255 && l.ink.GetB() == 255;
    Color ink = whiteInk
                    ? Color(255, l.fill.GetR(), l.fill.GetG(), l.fill.GetB())
                    : l.ink;
    return {Color(238, 0, 0, 0), ink};
}

// a panel item is either a single tile or a user-editable group (m = member
// tile ids)
struct Item {
    std::wstring id;
    int w, h;
    std::vector<std::wstring> m;
    std::vector<int> s;
};  // s = slot of every member inside the group grid
static std::vector<Item> g_items;
static bool IsGrp(const Item& it) {
    return !it.m.empty();
}
static void GroupDims(int n, int& cols, int& rows) {
    cols = n <= 1 ? 1 : (n <= 4 ? 2 : 3);
    rows = max(1, (n + cols - 1) / cols);
}
static void SetGroupSize(Item& it) {
    int c, r;
    GroupDims((int)it.m.size(), c, r);
    it.w = c;
    it.h = r;
}
// Every member of a group sits in a numbered slot (row by row) of the group's
// grid. Slots may stay empty, so a tile can be put anywhere inside a group,
// e.g. into the bottom row of a group that holds three tiles.
static void FixSlots(Item& it) {
    int n = (int)it.m.size();
    if (n == 0) {
        it.s.clear();
        return;
    }
    int c, r;
    GroupDims(n, c, r);
    int slots = c * r;
    bool ok = (int)it.s.size() == n;
    if (ok) {
        std::vector<char> used(slots, 0);
        for (int v : it.s) {
            if (v < 0 || v >= slots || used[v]) {
                ok = false;
                break;
            }
            used[v] = 1;
        }
    }
    if (!ok) {
        it.s.resize(n);
        for (int i = 0; i < n; i++)
            it.s[i] = i;
    }
}
static bool SlotTaken(const Item& it, int slot) {
    for (int v : it.s)
        if (v == slot)
            return true;
    return false;
}
// adds a member; prefer = wanted slot (used when it is free), otherwise the
// first free slot
static void GroupAdd(Item& g, const std::wstring& id, int prefer = -1) {
    FixSlots(g);
    int on = (int)g.m.size(), oc, orr, nc, nr;
    GroupDims(on, oc, orr);
    GroupDims(on + 1, nc, nr);
    if (nc != oc || nr != orr) {  // the grid grows: every tile keeps its place
        for (auto& v : g.s)
            v = (v % oc) + (v / oc) * nc;
        prefer = -1;
    }
    int slots = nc * nr;
    std::vector<char> used(slots, 0);
    for (int v : g.s)
        if (v >= 0 && v < slots)
            used[v] = 1;
    int slot = (prefer >= 0 && prefer < slots && !used[prefer]) ? prefer : -1;
    for (int i = 0; slot < 0 && i < slots; i++)
        if (!used[i])
            slot = i;
    g.m.push_back(id);
    g.s.push_back(slot < 0 ? 0 : slot);
    SetGroupSize(g);
}
// removes a member; when the grid shrinks the remaining tiles are packed in
// their visual order
static void GroupRemoveAt(Item& g, int i) {
    FixSlots(g);
    int on = (int)g.m.size(), oc, orr, nc, nr;
    GroupDims(on, oc, orr);
    GroupDims(on - 1, nc, nr);
    g.m.erase(g.m.begin() + i);
    g.s.erase(g.s.begin() + i);
    if (nc != oc || nr != orr) {
        int n1 = (int)g.m.size();
        std::vector<int> ord(n1);
        for (int k = 0; k < n1; k++)
            ord[k] = k;
        std::sort(ord.begin(), ord.end(),
                  [&](int a, int b) { return g.s[a] < g.s[b]; });
        std::vector<int> ns(n1);
        for (int k = 0; k < n1; k++)
            ns[ord[k]] = k;
        g.s = ns;
    }
}
// Default layout: Wi-Fi sits top-left of the connectivity group and the slot to
// its right stays empty, because that is where the network name is shown.
static const wchar_t* DEFAULT_LAYOUT =
    L"grp_conn:2x2[wifi@0,airplane@2,hotspot@3];media:2x2;volume:1x2;"
    L"brightness:1x2;"
    L"grp_audio:2x1[dnd,mic];grp_display:2x1[darkmode,nightlight];bluetooth:"
    L"1x1;flashlight:1x1;"
    L"grp_power:2x2[shutdown,restart,sleep,lock];"
    L"grp_tools:2x2[clipboard,calculator,snip,camera];power:1x1;gamemode:1x1;phonelink:"
    L"1x1;"
    L"settings:1x1;nearby:1x1;cast:1x1;captions:1x1;voicetyping:1x1";

static bool InAnyGroup(const std::wstring& id) {
    for (auto& it : g_items)
        for (auto& m : it.m)
            if (m == id)
                return true;
    return false;
}
static bool OnPanel(const wchar_t* id) {
    for (auto& it : g_items) {
        if (it.id == id)
            return true;
        for (auto& m : it.m)
            if (m == id)
                return true;
    }
    return false;
}
static bool Available(const Def& d) {
    return !OnPanel(d.id) && (S.netSpeed || wcscmp(d.id, L"netspeed"));
}
static int FindItem(const std::wstring& id) {
    for (size_t i = 0; i < g_items.size(); i++)
        if (g_items[i].id == id)
            return (int)i;
    return -1;
}
static std::wstring NewGid() {
    for (int n = 1;; n++) {
        std::wstring id = L"grp_u" + std::to_wstring(n);
        if (FindItem(id) < 0)
            return id;
    }
}
static Item MakeGroup(const std::wstring& a, const std::wstring& b) {
    Item g{NewGid(), 1, 1, {a, b}};
    g.s = {0, 1};
    SetGroupSize(g);
    return g;
}
// a group with fewer than two members stops being a group
static void NormalizeGroup(const std::wstring& gid) {
    int gi = FindItem(gid);
    if (gi < 0)
        return;
    if (g_items[gi].m.empty())
        g_items.erase(g_items.begin() + gi);
    else if (g_items[gi].m.size() == 1) {
        std::wstring only = g_items[gi].m[0];
        g_items[gi] = Item{only, 1, 1};
    } else {
        FixSlots(g_items[gi]);
        SetGroupSize(g_items[gi]);
    }
}

static void ParseLayout(const wchar_t* s) {
    g_items.clear();
    std::wstring all = s;
    size_t pos = 0;
    while (pos <= all.size()) {
        size_t e = all.find(L';', pos);
        if (e == std::wstring::npos)
            e = all.size();
        std::wstring tok = all.substr(pos, e - pos);
        pos = e + 1;
        size_t c = tok.find(L':');
        if (c == std::wstring::npos)
            continue;
        std::wstring id = tok.substr(0, c);
        size_t lb = tok.find(L'[');
        std::wstring dims = tok.substr(
            c + 1, (lb == std::wstring::npos ? tok.size() : lb) - c - 1);
        size_t x = dims.find(L'x');
        if (x == std::wstring::npos)
            continue;
        int w = std::clamp(_wtoi(dims.substr(0, x).c_str()), 1, 4);
        int h = std::clamp(_wtoi(dims.substr(x + 1).c_str()), 1, 4);
        bool dup = false;
        for (auto& it : g_items)
            if (it.id == id)
                dup = true;
        if (dup)
            continue;
        if (lb != std::wstring::npos) {
            size_t rb = tok.find(L']', lb);
            std::wstring ms = tok.substr(
                lb + 1, (rb == std::wstring::npos ? tok.size() : rb) - lb - 1);
            std::vector<std::wstring> mem;
            std::vector<int> slots;
            size_t q = 0;
            while (q <= ms.size()) {
                size_t k = ms.find(L',', q);
                if (k == std::wstring::npos)
                    k = ms.size();
                std::wstring mname = ms.substr(q, k - q);
                q = k + 1;
                int slot = (int)mem.size();  // "name@slot"; without a slot the
                                             // members fill the group in order
                size_t at = mname.find(L'@');
                if (at != std::wstring::npos) {
                    slot = _wtoi(mname.c_str() + at + 1);
                    mname = mname.substr(0, at);
                }
                if (CanGroup(FindDef(mname)) && !InAnyGroup(mname) &&
                    std::find(mem.begin(), mem.end(), mname) == mem.end()) {
                    mem.push_back(mname);
                    slots.push_back(slot);
                }
            }
            if (mem.empty())
                continue;
            if (mem.size() == 1) {
                g_items.push_back(Item{mem[0], 1, 1});
                continue;
            }
            Item gi{id, 1, 1, mem, slots};
            FixSlots(gi);
            SetGroupSize(gi);
            g_items.push_back(gi);
        } else {
            const Def* d = FindDef(id);
            if (!d)
                continue;
            if (d->kind == K_MEDIA) {
                w = d->w;
                h = d->h;
            }
            g_items.push_back(Item{id, w, h});
        }
    }
    // a tile that lives inside a group must not also appear on its own
    for (size_t i = 0; i < g_items.size();) {
        if (g_items[i].m.empty() && InAnyGroup(g_items[i].id))
            g_items.erase(g_items.begin() + i);
        else
            i++;
    }
}
static void LoadLayout() {
    wchar_t buf[4096] = {};
    Wh_GetStringValue(UKey(L"layout4").c_str(), buf, 4095);
    ParseLayout(buf[0] ? buf : DEFAULT_LAYOUT);
    if (g_items.empty())
        ParseLayout(DEFAULT_LAYOUT);
}
static void SaveLayout() {
    std::wstring s;
    for (auto& it : g_items) {
        if (!s.empty())
            s += L';';
        s +=
            it.id + L":" + std::to_wstring(it.w) + L"x" + std::to_wstring(it.h);
        if (!it.m.empty()) {
            s += L'[';
            for (size_t i = 0; i < it.m.size(); i++) {
                if (i)
                    s += L',';
                s += it.m[i];
                if (i < it.s.size())
                    s += L"@" + std::to_wstring(it.s[i]);
            }
            s += L']';
        }
    }
    Wh_SetStringValue(UKey(L"layout4").c_str(), s.c_str());
}

// ---------------------------------------------------------------- state
struct Notif {
    std::wstring app, title, body;
    SYSTEMTIME t;
    uint32_t uid = 0;
    float off = 0;          // horizontal swipe offset
    int dying = 0;          // -1 / +1 while flying off screen
    int delay = 0;          // animation ticks to wait before moving
    bool clearing = false;  // part of "clear all"
    float lift = 0;         // glides up after a card above is removed
};
static std::vector<Notif> g_notifs;
static uint32_t g_uidCounter;
static uint32_t g_wsUid,
    g_gCard;  // card being swiped by the wheel / under the touchpad gesture
static float g_wsAcc;
static DWORD g_wsT;
static bool g_wsDone;
static std::map<std::wstring, int> g_state;
static std::map<std::wstring, DWORD>
    g_iconAnim;         // start tick of the pop animation of an icon
static int g_brTries;
static std::wstring
    g_ssid;  // from WlanQueryInterface
static std::wstring
    g_profName;  // fallback: name of the connected Wi-Fi network profile (works
                 // without location access)
static std::wstring WifiName() {
    return g_ssid.empty() ? g_profName : g_ssid;
}
static int
    g_brightMode;  // 0 unknown, 1 WMI (laptop), 2 DDC/CI (external monitor)
static DWORD g_lastSlow;  // last time the slow background queries were started
static int g_volPrev = 50;  // volume level to go back to when unmuting
static int St(const wchar_t* id, int def = 0) {
    auto it = g_state.find(id);
    return it == g_state.end() ? def : it->second;
}
static bool IsOn(const Def* d) {
    return d && d->kind == K_TOGGLE && St(d->id) != 0;
}

struct Media {
    bool has = false, playing = false;
    std::wstring title, artist, app, thumbPath, exePath;
};
static Media g_media;
static bool g_mediaBusy;
static Bitmap* g_thumbImg;  // 256x256 square crop of the album art / app icon
static Bitmap* g_thumbSpr;  // cached circular sprite
static int g_thumbSprD;
static bool g_thumbArt;  // true: real album art / video thumbnail, false: only
                         // the icon of the app
static Color g_thumbAvg(255, 10, 132, 255);  // average colour of the image
static int g_thumbVer;        // bumped whenever the image changes
static unsigned g_thumbHash;  // hash of the album art file that is currently
                              // shown (0 = none)
static int g_artRetry;  // how many quick re-reads are left to catch album art
                        // that arrives late
static Bitmap*
    g_mediaGrad;  // cached gradient of the album art for the Now Playing tile
static int g_mgW, g_mgH, g_mgVer;

static std::atomic<HWND> g_hwnd;
static HANDLE g_thread;
static HHOOK g_hook;
static HWINEVENTHOOK g_evh[3];
static std::atomic<bool> g_quit;
static ULONG_PTR g_gdiTok;

static std::atomic<bool> g_visible;
static bool g_edit, g_activated;
static std::atomic<HMONITOR> g_monHandle;  // monitor the panel is on
static int g_mode;                // 0 control, 1 notifications
static float g_anim, g_animFrom;  // 0..1
static int g_animTarget;
static DWORD g_animStart, g_openTick, g_lastMove;
static int g_openDir;  // +1 opened by scroll up, -1 by scroll down
static RECT g_mon;
static int W, H, g_sp;  // g_sp = height of the fixed header band
static float g_nscroll;
static float g_xoff, g_yoff, g_escroll,
    g_emax;  // horizontal offset applied to everything drawn in the page layer
             // (panel switching)
static HDC g_bgDC, g_pageDC, g_hdrDC, g_oldDC, g_presDC;
static HBITMAP g_bgBmp, g_pageBmp, g_hdrBmp, g_oldBmp, g_presBmp;
static void *g_pageBits, *g_hdrBits, *g_oldBits;
static Bitmap *g_pageGB, *g_hdrGB, *g_oldGB;
static HWND g_flash;        // full-screen white window, shown while the control
                            // center is closed and the torch is on
static bool g_torch;        // flashlight state
static bool g_flashOnHide;  // the panel is being closed because of the torch:
                            // keep the torch alive with the white window
static bool g_instantOpen;  // next ShowOverlay skips the slide / fade-in
                            // animation (panel returns in place)
static bool
    g_hiding;  // guard: FinishHide must never run twice at the same time
static DWORD g_flashTick;  // when the white window appeared (it ignores input
                           // for a moment)
static std::vector<BYTE>
    g_lum;  // brightness (0..255) of the backdrop, 1/8 size, used to pick dark
            // or light icons
static int g_lumW, g_lumH;

// panel switch (wheel or drag)
static bool g_swActive, g_swAuto, g_swDragging, g_swWasEdit, g_pageDrag;
static int g_swDir, g_lastSwDir,
    g_lastZoneDir;  // g_lastSwDir: direction of the last committed panel switch
                    // (0 = none since opening)
static float g_swOff, g_swFrom, g_swTo, g_swPrevScroll, g_swVel;
static DWORD g_swT0, g_lastMoveT;
static int g_lastMoveX;

// notification swipe
static uint32_t g_nDragId;
static bool g_nSwiping;

static bool g_noHits;
static bool g_rDrag;       // right button is held (rearranging tiles)
static bool g_bgSlide;     // dragging one of the edit-mode background sliders
static DWORD g_userTick;   // last mouse / touchpad input
static std::atomic<DWORD> g_closeTick;  // when the panel was last hidden
static std::vector<uint32_t> g_raw8,
    g_raw4;  // raw desktop grabs (1/8 and 1/4 size)
static int g_rawW8, g_rawH8, g_rawW4, g_rawH4;

enum {
    WM_APP_SHOW = WM_APP + 1,
    WM_APP_WHEEL,
    WM_APP_JOB,
    WM_APP_NOTIF,
    WM_APP_HWHEEL,
    WM_APP_SETTINGS,
    WM_APP_CLICK,
    WM_APP_SWIPE,
    WM_APP_TOAST
};
enum {
    T_ANIM = 1,
    T_STATS,
    T_LONG,
    T_SW,
    T_NOTIF,
    T_REQ,
    T_MEDIA,
    T_MQ,
    T_LIVE,
    T_SLHOLD,
    T_SLANIM,
    T_ICON,
    T_BR,
    T_FLASHBACK,
    T_WIFI,
    T_TIP,
    T_POP,
    T_POPANIM,
    T_CONNECT
};
enum {
    HIT_TILE = 1,
    HIT_GEAR,
    HIT_PENCIL,
    HIT_MORE,
    HIT_RESIZE,
    HIT_REMOVE,
    HIT_ADD,
    HIT_NOTIF,
    HIT_CLEAR,
    HIT_GMEMBER,
    HIT_MPREV,
    HIT_MPLAY,
    HIT_MNEXT,
    HIT_RESET,
    HIT_DONE,
    HIT_DISSOLVE,
    HIT_BATTERY,
    HIT_SL_TINT,
    HIT_SL_BLUR,
    HIT_NAMES,
    HIT_SLICON,
    HIT_MERGE,
    HIT_WIFITXT,
    HIT_DARKUI,
    HIT_ADAPT,
    HIT_NETNAME,
    HIT_NETDATA,
    HIT_BGAPPS,
    HIT_SL_TILE
};
struct Hit {
    RECT r;
    int type;
    int idx;
    int sub;
    int pos;
};
static std::vector<Hit> g_hits;

// icon pop animation (bounce when a tile is switched on or off)
static void StartIconAnim(const std::wstring& id) {
    g_iconAnim[id] = GetTickCount();
    if (g_hwnd)
        SetTimer(g_hwnd, T_ICON, 16, nullptr);
}
static float IconAnimK(const std::wstring& id) {
    auto it = g_iconAnim.find(id);
    if (it == g_iconAnim.end())
        return 1.f;
    float t = (GetTickCount() - it->second) / 480.f;
    if (t >= 1.f)
        return 1.f;
    return 1.f + 0.38f * sinf(t * 7.f) * (1.f - t) * (1.f - t);
}
// ---------------------------------------------------------------- helpers
static DWORD RegGetDword(HKEY root,
                         const wchar_t* key,
                         const wchar_t* name,
                         DWORD def) {
    DWORD v = def, sz = 4, type = 0;
    HKEY k;
    if (RegOpenKeyExW(root, key, 0, KEY_READ, &k) == 0) {
        if (RegQueryValueExW(k, name, 0, &type, (BYTE*)&v, &sz) != 0 ||
            type != REG_DWORD)
            v = def;
        RegCloseKey(k);
    }
    return v;
}
static bool RegSetDwordV(HKEY root,
                         const wchar_t* key,
                         const wchar_t* name,
                         DWORD v) {
    HKEY k;
    if (RegCreateKeyExW(root, key, 0, 0, 0, KEY_SET_VALUE, 0, &k, 0) != 0)
        return false;
    LONG r = RegSetValueExW(k, name, 0, REG_DWORD, (BYTE*)&v, 4);
    RegCloseKey(k);
    return r == 0;
}
static const wchar_t* K_NOTIF =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";
static const wchar_t* K_THEME =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
static const wchar_t* K_NL =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\CloudStore\\Store\\DefaultA"
    L"ccount\\Current\\"
    L"default$windows.data.bluelightreduction.bluelightreductionstate\\"
    L"windows.data.bluelightreduction.bluelightreductionstate";

// Night light: the state lives in a binary blob. byte 18 is 0x15 when on and
// 0x13 when off, the "on" blob carries two extra bytes (0x10 0x00) at offset
// 23, and bytes 10..14 hold a varint timestamp that Windows uses to notice the
// change.
static bool NLRead(std::vector<BYTE>& d) {
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, K_NL, 0, KEY_QUERY_VALUE, &k) != 0)
        return false;
    DWORD sz = 0, type = 0;
    bool ok = false;
    if (RegQueryValueExW(k, L"Data", 0, &type, nullptr, &sz) == 0 &&
        type == REG_BINARY && sz >= 25) {
        d.resize(sz);
        ok = RegQueryValueExW(k, L"Data", 0, &type, d.data(), &sz) == 0;
        d.resize(sz);
    }
    RegCloseKey(k);
    return ok;
}
static bool NLIsOn() {
    std::vector<BYTE> d;
    return NLRead(d) && d.size() > 18 && d[18] == 0x15;
}
static bool NLToggle() {
    std::vector<BYTE> d;
    if (!NLRead(d))
        return false;
    bool on = d[18] == 0x15;
    if (on) {
        d[18] = 0x13;
        if (d.size() >= 25 && d[23] == 0x10 && d[24] == 0x00)
            d.erase(d.begin() + 23, d.begin() + 25);
    } else {
        d[18] = 0x15;
        BYTE ins[2] = {0x10, 0x00};
        d.insert(d.begin() + 23, ins, ins + 2);
    }
    if (d.size() > 15 && d[8] == 0x2A &&
        d[9] == 0x06) {  // refresh the timestamp
        FILETIME ft;
        GetSystemTimeAsFileTime(&ft);
        ULONGLONG t = (((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime);
        t = (t - 116444736000000000ULL) / 10000000ULL;
        for (int i = 0; i < 5; i++) {
            BYTE b = (BYTE)(t & 0x7F);
            t >>= 7;
            if (i < 4)
                b |= 0x80;
            d[10 + i] = b;
        }
    }
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, K_NL, 0, KEY_SET_VALUE, &k) != 0)
        return false;
    LONG r =
        RegSetValueExW(k, L"Data", 0, REG_BINARY, d.data(), (DWORD)d.size());
    RegCloseKey(k);
    return r == 0 && NLIsOn() == !on;
}

static void Open(const wchar_t* what, const wchar_t* args = nullptr) {
    ShellExecuteW(nullptr, L"open", what, args, nullptr, SW_SHOWNORMAL);
}
static void SendCombo(std::vector<WORD> keys) {
    std::vector<INPUT> in;
    for (WORD k : keys) {
        INPUT i = {};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = k;
        in.push_back(i);
    }
    for (int j = (int)keys.size() - 1; j >= 0; j--) {
        INPUT i = {};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = keys[j];
        i.ki.dwFlags = KEYEVENTF_KEYUP;
        in.push_back(i);
    }
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}
static void MediaKey(WORD vk) {
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = vk;
    in[0].ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
    in[1] = in[0];
    in[1].ki.dwFlags = KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

static std::wstring SystemFile(const wchar_t* name) {
    wchar_t dir[MAX_PATH] = {};
    GetSystemDirectoryW(dir, MAX_PATH);
    return std::wstring(dir) + L"\\" + name;
}

// Background jobs ------------------------------------------------------
// One mod-owned thread (MTA) does everything that can block.  Results are posted
// back to the UI thread as text.  Every asynchronous call has a time limit.
enum {
    J_SSID = 1,
    J_RADIOS,
    J_RADIOSET,
    J_BRIGHT_Q,
    J_HOTSPOT,
    J_AIRPLANE,
    J_MEDIA,
    J_APPLAUNCH,
    J_ABR_Q,
    J_NETPROF,
    J_USAGE,
    J_AUDIOKIND,
    J_BGAPPS,
    J_APPLIST
};
constexpr int J_POPUSAGE = 1000;
constexpr int J_BTLIST = 1001;
constexpr int J_BTCONN = 1002;
// Slow work has its own queue, so it cannot hold up the other jobs.
enum { L_MAIN, L_USAGE, L_BTLIST, L_BTSLOW, L_COUNT };
struct JobLane {
    CONDITION_VARIABLE cv = CONDITION_VARIABLE_INIT;
    std::deque<std::function<void()>> jobs;
    HANDLE thread = nullptr;
};
static SRWLOCK g_jobLock = SRWLOCK_INIT;
static JobLane g_lanes[L_COUNT];
static bool g_jobStop;

static void Post(std::function<void()> fn, int lane = L_MAIN) {
    AcquireSRWLockExclusive(&g_jobLock);
    g_lanes[lane].jobs.push_back(std::move(fn));
    ReleaseSRWLockExclusive(&g_jobLock);
    WakeConditionVariable(&g_lanes[lane].cv);
}
static void Reply(int kind, const std::wstring& out) {
    if (!g_hwnd || g_quit)
        return;
    auto* s = new std::wstring(out);
    if (!PostMessageW(g_hwnd, WM_APP_JOB, kind, (LPARAM)s))
        delete s;
}
// runs fn on the worker; the reply is sent even when fn throws
static void Job(int kind, std::function<std::wstring()> fn,
                int lane = L_MAIN) {
    Post([kind, fn] {
        std::wstring out;
        try {
            out = fn();
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"job %d failed: 0x%08X", kind, (unsigned)e.code().value);
        } catch (...) {
            Wh_Log(L"job %d failed", kind);
        }
        Reply(kind, out);
    }, lane);
}
static DWORD WINAPI WorkerProc(LPVOID param) {
    JobLane& lane = *(JobLane*)param;
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    for (;;) {
        AcquireSRWLockExclusive(&g_jobLock);
        while (lane.jobs.empty() && !g_jobStop)
            SleepConditionVariableSRW(&lane.cv, &g_jobLock, INFINITE, 0);
        if (g_jobStop) {
            ReleaseSRWLockExclusive(&g_jobLock);
            break;
        }
        std::function<void()> fn = std::move(lane.jobs.front());
        lane.jobs.pop_front();
        ReleaseSRWLockExclusive(&g_jobLock);
        try {
            fn();
        } catch (...) {
            Wh_Log(L"job failed");
        }
    }
    CoUninitialize();
    return 0;
}
static void StartWorker() {
    g_jobStop = false;
    for (auto& l : g_lanes)
        l.thread = CreateThread(nullptr, 0, WorkerProc, &l, 0, nullptr);
}
static void StopWorker() {
    AcquireSRWLockExclusive(&g_jobLock);
    g_jobStop = true;
    for (auto& l : g_lanes)
        l.jobs.clear();
    ReleaseSRWLockExclusive(&g_jobLock);
    for (auto& l : g_lanes) {
        if (!l.thread)
            continue;
        WakeAllConditionVariable(&l.cv);
        WaitForSingleObject(l.thread, INFINITE);
        CloseHandle(l.thread);
        l.thread = nullptr;
    }
}

template <typename T>
static auto Await(T const& op, int ms = 5000) {
    if (op.wait_for(std::chrono::milliseconds(ms)) ==
        winrt::Windows::Foundation::AsyncStatus::Started) {
        op.Cancel();
        throw winrt::hresult_error(HRESULT_FROM_WIN32(ERROR_TIMEOUT));
    }
    return op.GetResults();
}

namespace WDR = winrt::Windows::Devices::Radios;
namespace WNC = winrt::Windows::Networking::Connectivity;
namespace WNO = winrt::Windows::Networking::NetworkOperators;
namespace WMC = winrt::Windows::Media::Control;
namespace WSS = winrt::Windows::Storage::Streams;

// network names ---------------------------------------------------------
static void QuerySsid() {
    Job(J_SSID, [] {
        std::wstring ssid;
        HANDLE h = nullptr;
        DWORD ver = 0;
        if (WlanOpenHandle(2, nullptr, &ver, &h) != ERROR_SUCCESS)
            return ssid;
        PWLAN_INTERFACE_INFO_LIST ifs = nullptr;
        if (WlanEnumInterfaces(h, nullptr, &ifs) == ERROR_SUCCESS) {
            for (DWORD i = 0; i < ifs->dwNumberOfItems && ssid.empty(); i++) {
                WLAN_CONNECTION_ATTRIBUTES* a = nullptr;
                DWORD sz = 0;
                if (WlanQueryInterface(
                        h, &ifs->InterfaceInfo[i].InterfaceGuid,
                        wlan_intf_opcode_current_connection, nullptr, &sz,
                        (PVOID*)&a, nullptr) != ERROR_SUCCESS)
                    continue;
                if (a->isState == wlan_interface_state_connected) {
                    const DOT11_SSID& s =
                        a->wlanAssociationAttributes.dot11Ssid;
                    wchar_t name[64] = {};
                    MultiByteToWideChar(CP_UTF8, 0, (const char*)s.ucSSID,
                                        s.uSSIDLength, name, 63);
                    ssid = name;
                }
                WlanFreeMemory(a);
            }
            WlanFreeMemory(ifs);
        }
        WlanCloseHandle(h, nullptr);
        return ssid;
    });
}
// works without location access, unlike the SSID query above
static void QueryNetProfile() {
    Job(J_NETPROF, [] {
        auto p = WNC::NetworkInformation::GetInternetConnectionProfile();
        if (!p || !p.IsWlanConnectionProfile())
            return std::wstring();
        return std::wstring(p.ProfileName());
    });
}
static void QueryUsage(int kind = J_USAGE) {
    Job(kind, [kind] {
        std::wstring out;
        auto p = WNC::NetworkInformation::GetInternetConnectionProfile();
        if (!p)
            return out;
        out = L"P=" + std::wstring(p.ProfileName()) + L"\n";
        SYSTEMTIME st;
        GetLocalTime(&st);
        st.wHour = st.wMinute = st.wSecond = st.wMilliseconds = 0;
        SYSTEMTIME utc;
        FILETIME midnight, nowFt;
        TzSpecificLocalTimeToSystemTime(nullptr, &st, &utc);
        SystemTimeToFileTime(&utc, &midnight);
        GetSystemTimeAsFileTime(&nowFt);
        auto ticks = [](FILETIME f) {
            return (int64_t)(((uint64_t)f.dwHighDateTime << 32) |
                             f.dwLowDateTime);
        };
        using winrt::Windows::Foundation::DateTime;
        using winrt::Windows::Foundation::TimeSpan;
        DateTime now{TimeSpan{ticks(nowFt)}};
        SYSTEMTIME first = st, firstUtc;
        first.wDay = 1;
        FILETIME monthStart;
        TzSpecificLocalTimeToSystemTime(nullptr, &first, &firstUtc);
        SystemTimeToFileTime(&firstUtc, &monthStart);
        const int64_t day = 864000000000LL;
        struct {
            const wchar_t* tag;
            int64_t from;
        } ranges[] = {{L"Today", ticks(midnight)},
                      {L"Last 7 days", ticks(nowFt) - 7 * day},
                      {L"Last 30 days", ticks(nowFt) - 30 * day},
                      {L"This month", ticks(monthStart)}};
        WNC::NetworkUsageStates states{WNC::TriStates::DoNotCare,
                                       WNC::TriStates::DoNotCare};
        for (auto& r : ranges) {
            // the pop-up only shows two of the ranges
            if (kind != J_USAGE && wcscmp(r.tag, L"Today") &&
                wcscmp(r.tag, L"This month"))
                continue;
            try {  // one slow range must not lose the others
                auto list = Await(p.GetNetworkUsageAsync(
                                      DateTime{TimeSpan{r.from}}, now,
                                      WNC::DataUsageGranularity::Total, states),
                                  15000);
                uint64_t rx = 0, tx = 0;
                for (auto const& u : list) {
                    rx += u.BytesReceived();
                    tx += u.BytesSent();
                }
                out += L"U=" + std::wstring(r.tag) + L"|" +
                       std::to_wstring(rx) + L"|" + std::to_wstring(tx) +
                       L"\n";
            } catch (...) {
                Wh_Log(L"usage query failed: %s", r.tag);
            }
        }
        return out;
    }, L_USAGE);
}

// radios and hotspot ------------------------------------------------------
static WNO::NetworkOperatorTetheringManager Tethering() {
    auto p = WNC::NetworkInformation::GetInternetConnectionProfile();
    if (!p)
        throw winrt::hresult_error(E_FAIL);
    return WNO::NetworkOperatorTetheringManager::CreateFromConnectionProfile(p);
}
// Wi-Fi radio through the WLAN API (does not depend on the WinRT radio calls)
// set: -1 query, 0 off, 1 on. Returns -1 on failure, else 0 = off, 1 = on.
static int WlanRadio(int set) {
    HANDLE h = nullptr;
    DWORD ver = 0;
    if (WlanOpenHandle(2, nullptr, &ver, &h) != ERROR_SUCCESS)
        return -1;
    int result = -1;
    bool failed = false;
    PWLAN_INTERFACE_INFO_LIST ifs = nullptr;
    if (WlanEnumInterfaces(h, nullptr, &ifs) == ERROR_SUCCESS) {
        for (DWORD i = 0; i < ifs->dwNumberOfItems; i++) {
            const GUID* id = &ifs->InterfaceInfo[i].InterfaceGuid;
            WLAN_RADIO_STATE* rs = nullptr;
            DWORD sz = 0;
            if (WlanQueryInterface(h, id, wlan_intf_opcode_radio_state, nullptr,
                                   &sz, (PVOID*)&rs, nullptr) != ERROR_SUCCESS)
                continue;
            if (result < 0)
                result = 0;
            for (DWORD k = 0; k < rs->dwNumberOfPhys; k++) {
                WLAN_PHY_RADIO_STATE st = rs->PhyRadioState[k];
                if (set >= 0) {
                    st.dot11SoftwareRadioState =
                        set ? dot11_radio_state_on : dot11_radio_state_off;
                    DWORD e = WlanSetInterface(h, id,
                                               wlan_intf_opcode_radio_state,
                                               sizeof st, &st, nullptr);
                    if (e != ERROR_SUCCESS) {
                        Wh_Log(L"WlanSetInterface failed: %u", e);
                        failed = true;
                    }
                }
                if (st.dot11SoftwareRadioState == dot11_radio_state_on &&
                    st.dot11HardwareRadioState != dot11_radio_state_off)
                    result = 1;
            }
            WlanFreeMemory(rs);
        }
        WlanFreeMemory(ifs);
    }
    WlanCloseHandle(h, nullptr);
    return failed ? -1 : result;
}
static void QueryRadios() {
    Job(J_RADIOS, [] {
        std::wstring out;
        int wifi = WlanRadio(-1);
        if (wifi >= 0)
            out += wifi ? L"RADIO:WiFi=On\n" : L"RADIO:WiFi=Off\n";
        try {
            Await(WDR::Radio::RequestAccessAsync());
            for (auto const& r : Await(WDR::Radio::GetRadiosAsync())) {
                const wchar_t* k =
                    r.Kind() == WDR::RadioKind::WiFi && wifi < 0 ? L"WiFi"
                    : r.Kind() == WDR::RadioKind::Bluetooth      ? L"Bluetooth"
                                                                 : nullptr;
                if (k)
                    out += std::wstring(L"RADIO:") + k + L"=" +
                           (r.State() == WDR::RadioState::On ? L"On" : L"Off") +
                           L"\n";
            }
        } catch (...) {
            Wh_Log(L"WinRT radio query failed");
        }
        try {
            out += Tethering().TetheringOperationalState() ==
                           WNO::TetheringOperationalState::On
                       ? L"HOTSPOT=1\n"
                       : L"HOTSPOT=0\n";
        } catch (...) {
        }
        return out;
    });
}
static void SetRadio(const wchar_t* kind,
                     bool on) {  // kind: WiFi, Bluetooth or All
    std::wstring k = kind;
    Job(J_RADIOSET, [k, on] {
        if (k != L"Bluetooth" && WlanRadio(on ? 1 : 0) >= 0 && k == L"WiFi")
            return std::wstring();
        Await(WDR::Radio::RequestAccessAsync());
        for (auto const& r : Await(WDR::Radio::GetRadiosAsync())) {
            if (k == L"All" ||
                (k == L"WiFi" && r.Kind() == WDR::RadioKind::WiFi) ||
                (k == L"Bluetooth" && r.Kind() == WDR::RadioKind::Bluetooth))
                Await(r.SetStateAsync(on ? WDR::RadioState::On
                                         : WDR::RadioState::Off));
        }
        return std::wstring();
    });
}
static void ToggleHotspot() {
    Job(J_HOTSPOT, [] {
        auto tm = Tethering();
        if (tm.TetheringOperationalState() ==
            WNO::TetheringOperationalState::On)
            Await(tm.StopTetheringAsync(), 20000);
        else
            Await(tm.StartTetheringAsync(), 20000);
        return std::wstring();
    });
}

// power plan ------------------------------------------------------------
static const GUID P_VIDEO = {0x7516b95f, 0xf776, 0x4464,
    {0x8c, 0x53, 0x06, 0x16, 0x7f, 0x40, 0xcc, 0x99}};
static const GUID P_BRIGHTNESS = {0xaded5e82, 0xb909, 0x4619,
    {0x99, 0x49, 0xf5, 0xd7, 0x1d, 0xac, 0x0b, 0xcb}};
static const GUID P_ADAPT = {0xfbd9aa66, 0x9553, 0x4097,
    {0xba, 0x44, 0xed, 0x6e, 0x9d, 0x65, 0xea, 0xb8}};

static bool ActiveScheme(GUID* g) {
    GUID* p = nullptr;
    if (PowerGetActiveScheme(nullptr, &p) != ERROR_SUCCESS || !p)
        return false;
    *g = *p;
    LocalFree(p);
    return true;
}
// ---- original values ----------------------------------------------------
// Saved in mod storage before the first change, so they survive a killed
// process. Restored on unload and on the next start.
static const wchar_t* K_GAMEBAR = L"Software\\Microsoft\\GameBar";
struct RegOrig {
    const wchar_t *tag, *key, *name;
};
static std::vector<RegOrig> RegOrigs() {
    return {{L"o_dnd", K_NOTIF, L"NOC_GLOBAL_SETTING_TOASTS_ENABLED"},
            {L"o_game", K_GAMEBAR, L"AutoGameModeEnabled"},
            {L"o_apps", K_THEME, L"AppsUseLightTheme"},
            {L"o_sys", K_THEME, L"SystemUsesLightTheme"}};
}
static int SGet(const std::wstring& n) {
    return Wh_GetIntValue(UKey(n.c_str()).c_str(), 0);
}
static void SSet(const std::wstring& n, int v) {
    Wh_SetIntValue(UKey(n.c_str()).c_str(), v);
}
static void SDel(const std::wstring& n) {
    Wh_DeleteValue(UKey(n.c_str()).c_str());
}
static void BackupReg(const wchar_t* tag) {
    for (auto& r : RegOrigs()) {
        std::wstring t = r.tag;
        if (t != tag || SGet(t))
            continue;
        DWORD v = 0, sz = 4;
        LONG res = RegGetValueW(HKEY_CURRENT_USER, r.key, r.name,
                                RRF_RT_REG_DWORD, nullptr, &v, &sz);
        if (res != ERROR_SUCCESS && res != ERROR_FILE_NOT_FOUND)
            return;
        SSet(t + L"_v", (int)v);
        SSet(t, res == ERROR_SUCCESS ? 1 : 2);  // 2 = did not exist
    }
}
static void BackupNightLight() {
    std::vector<BYTE> d;
    if (!SGet(L"o_night") && NLRead(d))
        SSet(L"o_night", NLIsOn() ? 2 : 1);
}
static std::wstring OrigSchemes() {
    wchar_t buf[2048] = {};
    Wh_GetStringValue(UKey(L"o_schemes").c_str(), buf, 2047);
    return buf;
}
static void BackupVideo(const GUID& scheme, const GUID& setting) {
    wchar_t s[40] = {}, p[40] = {};
    StringFromGUID2(scheme, s, 40);
    StringFromGUID2(setting, p, 40);
    std::wstring pair = std::wstring(s) + p;
    if (SGet(pair))
        return;
    DWORD ac = 0, dc = 0;
    if (PowerReadACValueIndex(nullptr, &scheme, &P_VIDEO, &setting,
                              &ac) != ERROR_SUCCESS ||
        PowerReadDCValueIndex(nullptr, &scheme, &P_VIDEO, &setting,
                              &dc) !=
            ERROR_SUCCESS)
        return;
    SSet(pair + L"_ac", (int)ac);
    SSet(pair + L"_dc", (int)dc);
    SSet(pair, 1);
    Wh_SetStringValue(UKey(L"o_schemes").c_str(),
                      (OrigSchemes() + pair + L";").c_str());
}
// Energy saver: Windows has no public API. This is the internal state its own
// toggle uses (WNF_PO_ENERGY_SAVER_OVERRIDE, 1 = on, 2 = off).
static const ULONGLONG WNF_ENERGY_SAVER = 0x41C6013DA3BC3075ULL;
static int ReadEnergySaver() {  // 1 on, 0 off, -1 unknown
    typedef LONG(NTAPI * Query)(const ULONGLONG*, const void*, const void*,
                                ULONG*, void*, ULONG*);
    static auto query = (Query)(void*)GetProcAddress(
        GetModuleHandleW(L"ntdll.dll"), "NtQueryWnfStateData");
    DWORD value = 0;
    ULONG stamp = 0, size = sizeof value;
    if (!query || query(&WNF_ENERGY_SAVER, nullptr, nullptr, &stamp, &value,
                        &size) != 0 || size != sizeof value || value > 2)
        return -1;
    return value == 1;
}
static bool WriteEnergySaver(bool on) {
    typedef LONG(NTAPI * Update)(const ULONGLONG*, const void*, ULONG,
                                 const void*, const void*, ULONG, ULONG);
    static auto update = (Update)(void*)GetProcAddress(
        GetModuleHandleW(L"ntdll.dll"), "NtUpdateWnfStateData");
    DWORD value = on ? 1 : 2;
    LONG status = update ? update(&WNF_ENERGY_SAVER, &value, sizeof value,
                                  nullptr, nullptr, 0, 0)
                         : -1;
    Wh_Log(L"energy saver %d: status 0x%08X", on, (unsigned)status);
    return status == 0;
}
static void RestoreOriginals() {
    if (int was = SGet(L"o_es")) {
        WriteEnergySaver(was == 2);
        SDel(L"o_es");
    }
    bool theme = false;
    for (auto& r : RegOrigs()) {
        std::wstring t = r.tag;
        int state = SGet(t);
        if (!state)
            continue;
        if (state == 1)
            RegSetDwordV(HKEY_CURRENT_USER, r.key, r.name, SGet(t + L"_v"));
        else
            RegDeleteKeyValueW(HKEY_CURRENT_USER, r.key, r.name);
        theme = theme || r.key == K_THEME;
        SDel(t);
        SDel(t + L"_v");
    }
    if (theme) {
        DWORD_PTR res;
        SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                            (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 200,
                            &res);
    }
    if (int n = SGet(L"o_night")) {
        if (NLIsOn() != (n == 2))
            NLToggle();
        SDel(L"o_night");
    }
    // brightness values first, so reactivating a plan below applies them
    std::wstring list = OrigSchemes();
    size_t pos = 0, end;
    while ((end = list.find(L';', pos)) != std::wstring::npos) {
        std::wstring pair = list.substr(pos, end - pos);
        pos = end + 1;
        GUID scheme = {}, setting = {}, active = {};
        if (pair.size() == 76 &&
            SUCCEEDED(CLSIDFromString(pair.substr(0, 38).c_str(), &scheme)) &&
            SUCCEEDED(CLSIDFromString(pair.substr(38).c_str(), &setting)) &&
            SGet(pair)) {
            PowerWriteACValueIndex(nullptr, &scheme, &P_VIDEO, &setting,
                                   SGet(pair + L"_ac"));
            PowerWriteDCValueIndex(nullptr, &scheme, &P_VIDEO, &setting,
                                   SGet(pair + L"_dc"));
            if (ActiveScheme(&active) && active == scheme)
                PowerSetActiveScheme(nullptr, &scheme);
        }
        SDel(pair);
        SDel(pair + L"_ac");
        SDel(pair + L"_dc");
    }
    SDel(L"o_schemes");
}

static void WriteVideoSetting(const GUID& setting, DWORD v) {
    GUID s = {};
    if (!ActiveScheme(&s))
        return;
    BackupVideo(s, setting);
    PowerWriteACValueIndex(nullptr, &s, &P_VIDEO, &setting, v);
    PowerWriteDCValueIndex(nullptr, &s, &P_VIDEO, &setting, v);
    PowerSetActiveScheme(nullptr, &s);
}
// Energy saver has no switch API: write its WNF override state
static void SetEnergySaver(bool on) {
    Post([on] {
        int was = ReadEnergySaver();
        if (was >= 0 && !SGet(L"o_es"))
            SSet(L"o_es", was ? 2 : 1);
        WriteEnergySaver(on);
    });
}
// Automatic (adaptive) brightness: the "Change brightness automatically" power
// setting
static void QueryAutoBright() {
    Job(J_ABR_Q, [] {
        GUID s = {};
        DWORD v = 0;
        SYSTEM_POWER_STATUS ps = {};
        GetSystemPowerStatus(&ps);
        if (!ActiveScheme(&s) ||
            (ps.ACLineStatus == 0
                 ? PowerReadDCValueIndex(nullptr, &s, &P_VIDEO, &P_ADAPT, &v)
                 : PowerReadACValueIndex(nullptr, &s, &P_VIDEO, &P_ADAPT,
                                         &v)) != ERROR_SUCCESS)
            return std::wstring();
        return std::wstring(v ? L"1" : L"0");
    });
}
static void SetAutoBright(bool on) {
    Post([on] { WriteVideoSetting(P_ADAPT, on ? 1 : 0); });
}

// brightness: DDC/CI (external monitor), then WMI (laptop panel) ---------
static bool DxBrightness(HMONITOR hm, int* val, bool set) {
    DWORD n = 0;
    if (!GetNumberOfPhysicalMonitorsFromHMONITOR(hm, &n) || !n)
        return false;
    std::vector<PHYSICAL_MONITOR> pm(n);
    if (!GetPhysicalMonitorsFromHMONITOR(hm, n, pm.data()))
        return false;
    bool ok = false;
    DWORD mn, cur, mx;
    if (GetMonitorBrightness(pm[0].hPhysicalMonitor, &mn, &cur, &mx)) {
        if (set)
            ok = SetMonitorBrightness(pm[0].hPhysicalMonitor,
                                      mn + (mx - mn) * (*val) / 100) != 0;
        else {
            *val = mx > mn ? (int)((cur - mn) * 100 / (mx - mn)) : 0;
            ok = true;
        }
    }
    DestroyPhysicalMonitors(n, pm.data());
    return ok;
}
// reads (set < 0) or writes the panel brightness through WMI
static bool WmiBrightness(int set, int* out) {
    IWbemLocator* loc = nullptr;
    IWbemServices* svc = nullptr;
    IEnumWbemClassObject* en = nullptr;
    IWbemClassObject *obj = nullptr, *cls = nullptr, *inSig = nullptr,
                     *in = nullptr;
    BSTR ns = SysAllocString(L"ROOT\\WMI");
    BSTR wql = SysAllocString(L"WQL");
    BSTR query = SysAllocString(
        set < 0 ? L"SELECT * FROM WmiMonitorBrightness"
                : L"SELECT * FROM WmiMonitorBrightnessMethods");
    BSTR clsName = SysAllocString(L"WmiMonitorBrightnessMethods");
    BSTR method = SysAllocString(L"WmiSetBrightness");
    bool ok = false;
    ULONG got = 0;
    if (SUCCEEDED(CoCreateInstance(CLSID_WbemLocator, nullptr,
                                   CLSCTX_INPROC_SERVER, IID_IWbemLocator,
                                   (void**)&loc)) &&
        SUCCEEDED(loc->ConnectServer(ns, nullptr, nullptr, nullptr,
                                     WBEM_FLAG_CONNECT_USE_MAX_WAIT, nullptr,
                                     nullptr, &svc)) &&
        SUCCEEDED(CoSetProxyBlanket(svc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE,
                                    nullptr, RPC_C_AUTHN_LEVEL_CALL,
                                    RPC_C_IMP_LEVEL_IMPERSONATE, nullptr,
                                    EOAC_NONE)) &&
        SUCCEEDED(svc->ExecQuery(wql, query,
                                 WBEM_FLAG_FORWARD_ONLY |
                                     WBEM_FLAG_RETURN_IMMEDIATELY,
                                 nullptr, &en)) &&
        SUCCEEDED(en->Next(5000, 1, &obj, &got)) && got) {
        VARIANT v;
        VariantInit(&v);
        if (set < 0) {
            if (SUCCEEDED(
                    obj->Get(L"CurrentBrightness", 0, &v, nullptr, nullptr))) {
                *out = v.vt == VT_UI1 ? v.bVal : v.lVal;
                ok = true;
            }
        } else if (SUCCEEDED(obj->Get(L"__PATH", 0, &v, nullptr, nullptr)) &&
                   v.vt == VT_BSTR &&
                   SUCCEEDED(svc->GetObject(clsName, 0, nullptr, &cls,
                                            nullptr)) &&
                   SUCCEEDED(cls->GetMethod(method, 0, &inSig, nullptr)) &&
                   SUCCEEDED(inSig->SpawnInstance(0, &in))) {
            VARIANT t, b;
            VariantInit(&t);
            VariantInit(&b);
            t.vt = VT_I4;
            t.lVal = 1;
            b.vt = VT_UI1;
            b.bVal = (BYTE)set;
            in->Put(L"Timeout", 0, &t, 0);
            in->Put(L"Brightness", 0, &b, 0);
            ok = SUCCEEDED(svc->ExecMethod(v.bstrVal, method, 0, nullptr, in,
                                           nullptr, nullptr));
        }
        VariantClear(&v);
    }
    for (IUnknown* u : {(IUnknown*)in, (IUnknown*)inSig, (IUnknown*)cls,
                        (IUnknown*)obj, (IUnknown*)en, (IUnknown*)svc,
                        (IUnknown*)loc})
        if (u)
            u->Release();
    for (BSTR s : {ns, wql, query, clsName, method})
        SysFreeString(s);
    return ok;
}
static void QueryBrightness() {
    HMONITOR hm = g_monHandle;
    Job(J_BRIGHT_Q, [hm] {
        int v = 0;
        if (DxBrightness(hm, &v, false))
            return L"DDC=" + std::to_wstring(v);
        if (WmiBrightness(-1, &v))
            return L"BRIGHT=" + std::to_wstring(v);
        return std::wstring();
    });
}
static void SetBrightness(int mode, int v) {
    HMONITOR hm = g_monHandle;
    Post([hm, mode, v] {
        int x = v, dummy = 0;
        if (mode == 2)
            DxBrightness(hm, &x, true);
        else if (!WmiBrightness(v, &dummy))
            WriteVideoSetting(P_BRIGHTNESS, v);
    });
}

// Installed apps (name, AppUserModelID) from the Start apps folder --------
static std::vector<std::pair<std::wstring, std::wstring>> EnumApps() {
    std::vector<std::pair<std::wstring, std::wstring>> apps;
    IShellItem* folder = nullptr;
    if (FAILED(SHCreateItemFromParsingName(L"shell:AppsFolder", nullptr,
                                           IID_IShellItem, (void**)&folder)))
        return apps;
    IEnumShellItems* en = nullptr;
    if (SUCCEEDED(folder->BindToHandler(nullptr, BHID_EnumItems,
                                        IID_IEnumShellItems, (void**)&en))) {
        IShellItem* item = nullptr;
        while (!g_quit && en->Next(1, &item, nullptr) == S_OK) {
            LPWSTR name = nullptr, id = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) &&
                SUCCEEDED(
                    item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &id)))
                apps.push_back({name, id});
            CoTaskMemFree(name);
            CoTaskMemFree(id);
            item->Release();
        }
        en->Release();
    }
    folder->Release();
    return apps;
}
static std::wstring ExeOfPid(DWORD pid) {
    std::wstring r;
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t path[MAX_PATH] = {};
        DWORD n = MAX_PATH;
        if (QueryFullProcessImageNameW(p, 0, path, &n))
            r = path;
        CloseHandle(p);
    }
    return r;
}
struct FindApp {
    std::wstring name;
    HWND found;
};
static BOOL CALLBACK FindAppWindow(HWND h, LPARAM l) {
    FindApp* f = (FindApp*)l;
    if (!IsWindowVisible(h))
        return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    std::wstring exe = ExeOfPid(pid);
    exe = exe.substr(exe.find_last_of(L'\\') + 1);
    exe = exe.substr(0, exe.find_last_of(L'.'));
    wchar_t title[256] = {};
    GetWindowTextW(h, title, 256);
    if (!_wcsicmp(exe.c_str(), f->name.c_str()) ||
        !_wcsicmp(title, f->name.c_str())) {
        f->found = h;
        return FALSE;
    }
    return TRUE;
}
// find the app a notification came from (exact display name only) and bring it
// to the front
static void LaunchApp(const std::wstring& app) {
    if (app.empty() || app == L"Notification")
        return;
    Job(J_APPLAUNCH, [app] {
        for (auto& a : EnumApps())
            if (!_wcsicmp(a.first.c_str(), app.c_str()))
                return L"APPID=" + a.second;
        FindApp f{app, nullptr};
        EnumWindows(FindAppWindow, (LPARAM)&f);
        if (f.found)
            return L"HWND=" + std::to_wstring((INT_PTR)f.found);
        return std::wstring();
    });
}

// Now playing -------------------------------------------------------------
// the cover art is kept in the mod's own storage folder
static std::wstring ThumbPath() {
    wchar_t dir[MAX_PATH] = {};
    if (!Wh_GetModStoragePath(dir, MAX_PATH))
        return L"";
    SHCreateDirectoryExW(nullptr, dir, nullptr);
    return std::wstring(dir) + L"\\thumb_" + UKey(L"u") + L".bin";
}
static std::wstring OneLine(std::wstring s) {
    for (auto& c : s)
        if (c == L'\r' || c == L'\n')
            c = L' ';
    return s;
}
static bool SaveThumb(WSS::IRandomAccessStreamReference const& ref,
                      const std::wstring& path) {
    auto stream = Await(ref.OpenReadAsync());
    WSS::DataReader reader(stream.GetInputStreamAt(0));
    reader.InputStreamOptions(WSS::InputStreamOptions::Partial);
    std::vector<uint8_t> data;
    while (data.size() < 16u * 1024 * 1024) {
        // some players report a size of 0, so read until nothing comes back
        uint32_t n = Await(reader.LoadAsync(64 * 1024));
        if (!n)
            break;
        size_t at = data.size();
        data.resize(at + n);
        reader.ReadBytes(
            winrt::array_view<uint8_t>(data.data() + at, data.data() + at + n));
    }
    if (data.empty())
        return false;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return false;
    DWORD w = 0;
    bool ok = WriteFile(f, data.data(), (DWORD)data.size(), &w, nullptr) &&
              w == data.size();
    CloseHandle(f);
    return ok;
}
static std::wstring ExeForApp(const std::wstring& id) {
    std::wstring n = id.substr(0, id.find(L'!'));
    n = n.substr(n.find_last_of(L'\\') + 1);
    if (n.size() < 4 || _wcsicmp(n.c_str() + n.size() - 4, L".exe"))
        n += L".exe";
    std::wstring r;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return r;
    PROCESSENTRY32W e = {sizeof e};
    for (BOOL ok = Process32FirstW(snap, &e); ok && r.empty();
         ok = Process32NextW(snap, &e))
        if (!_wcsicmp(e.szExeFile, n.c_str()))
            r = ExeOfPid(e.th32ProcessID);
    CloseHandle(snap);
    return r;
}
static std::wstring ReadMedia(const std::wstring& tp) {
    DeleteFileW(tp.c_str());
    auto mgr = Await(
        WMC::GlobalSystemMediaTransportControlsSessionManager::RequestAsync());
    auto s = mgr.GetCurrentSession();
    if (!s)
        return L"";
    auto p = Await(s.TryGetMediaPropertiesAsync());
    bool playing =
        s.GetPlaybackInfo().PlaybackStatus() ==
        WMC::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
    std::wstring id(s.SourceAppUserModelId());
    std::wstring out = L"M_HAS=1\n";
    out += playing ? L"M_PLAY=1\n" : L"M_PLAY=0\n";
    out += L"M_TITLE=" + OneLine(std::wstring(p.Title())) + L"\n";
    out += L"M_ARTIST=" + OneLine(std::wstring(p.Artist())) + L"\n";
    out += L"M_APP=" + id + L"\n";
    bool thumb = false;
    try {
        if (p.Thumbnail())
            thumb = SaveThumb(p.Thumbnail(), tp);
        else
            out += L"M_NOTHUMB=1\n";
    } catch (...) {
        out += L"M_ERR=thumbnail\n";
    }
    if (thumb)
        out += L"M_THUMB=" + tp + L"\n";
    else {
        std::wstring exe = ExeForApp(id);
        if (!exe.empty())
            out += L"M_EXE=" + exe + L"\n";
    }
    return out;
}
static void StartMedia() {
    if (g_mediaBusy)
        return;
    g_mediaBusy = true;
    std::wstring tp = ThumbPath();
    Job(J_MEDIA, [tp] { return ReadMedia(tp); });
}

// Real airplane mode through the Windows Radio Management service ---------
static const GUID C_RadioMgr = {
    0x581333F6,
    0x28DB,
    0x41BE,
    {0xBC, 0x7A, 0xFF, 0x20, 0x1F, 0x12, 0xF3, 0xF6}};
static const GUID I_RadioMgr = {
    0xDB3AFBFB,
    0x08E6,
    0x46C6,
    {0xAA, 0x70, 0xBF, 0x9A, 0x34, 0xC3, 0x0A, 0xB7}};
struct IRadioMgr : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsRMSupported(DWORD*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetUIRadioInstances(void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSystemRadioState(int*, int*, int*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetSystemRadioState(int) = 0;
};
// param: -1 query only, 0 airplane off, 1 airplane on
static void StartAirplane(int set) {
    Job(J_AIRPLANE, [set] {
        std::wstring out = set < 0 ? L"AP=UNKNOWN"
                           : set   ? L"AP=FAIL1"
                                   : L"AP=FAIL0";
        IRadioMgr* rm = nullptr;
        if (SUCCEEDED(CoCreateInstance(C_RadioMgr, nullptr, CLSCTX_ALL,
                                       I_RadioMgr, (void**)&rm)) &&
            rm) {
            if (set >= 0)
                rm->SetSystemRadioState(
                    set ? 0 : 1);  // 0 = radios off = airplane on
            int on = 1, r2 = 0, why = 0;
            if (SUCCEEDED(rm->GetSystemRadioState(&on, &r2, &why)))
                out = on ? L"AP=0" : L"AP=1";
            rm->Release();
        }
        return out;
    });
}

// Audio ---------------------------------------------------------------
static const GUID C_MMDevEnum = {
    0xBCDE0395,
    0xE52F,
    0x467C,
    {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
static const GUID I_MMDevEnum = {
    0xA95664D2,
    0x9614,
    0x4F35,
    {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
static const GUID I_EPVol = {0x5CDF2C82,
                             0x841E,
                             0x4546,
                             {0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A}};
static const GUID I_DevTopo = {
    0x2A07407E,
    0x6497,
    0x4A18,
    {0x97, 0x87, 0x32, 0xF7, 0x9B, 0xD0, 0xD9, 0x8F}};
// PKEY_AudioEndpoint_FormFactor: 1 speakers, 3 headphones, 5 headset, 9 HDMI
// ...
static const PROPERTYKEY PK_FormFactor = {
    {0x1da5d803,
     0xd492,
     0x4edd,
     {0x8c, 0x23, 0xe0, 0xc0, 0xff, 0xee, 0x7f, 0x0e}},
    0};
static IAudioEndpointVolume* GetEP(EDataFlow flow) {
    IMMDeviceEnumerator* en = nullptr;
    IMMDevice* dev = nullptr;
    IAudioEndpointVolume* ep = nullptr;
    if (SUCCEEDED(CoCreateInstance(C_MMDevEnum, nullptr, CLSCTX_ALL,
                                   I_MMDevEnum, (void**)&en))) {
        if (SUCCEEDED(en->GetDefaultAudioEndpoint(flow, eMultimedia, &dev))) {
            dev->Activate(I_EPVol, CLSCTX_ALL, nullptr, (void**)&ep);
            dev->Release();
        }
        en->Release();
    }
    return ep;
}
static void AudioRead(EDataFlow flow, int* vol, int* mute) {
    IAudioEndpointVolume* ep = GetEP(flow);
    if (!ep) {
        *vol = -1;
        *mute = 0;
        return;
    }
    float v = 0;
    BOOL m = FALSE;
    ep->GetMasterVolumeLevelScalar(&v);
    ep->GetMute(&m);
    *vol = (int)lroundf(v * 100);
    *mute = m;
    ep->Release();
}
// volume 0 mutes, anything above 0 unmutes
static void AudioSetVol(int pct) {
    if (IAudioEndpointVolume* ep = GetEP(eRender)) {
        ep->SetMasterVolumeLevelScalar(pct / 100.f, nullptr);
        ep->SetMute(pct <= 0 ? TRUE : FALSE, nullptr);
        ep->Release();
    }
}
static void AudioSetMute(EDataFlow flow, bool m) {
    if (IAudioEndpointVolume* ep = GetEP(flow)) {
        ep->SetMute(m, nullptr);
        ep->Release();
    }
}

// Where does the sound go? 0 = speakers, 1 = Bluetooth device, 2 = headset /
// headphones on the 3.5 mm (aux) jack. Bluetooth is detected in three
// independent ways (any one is enough, because Bluetooth headphones also report
// the "headphones" form factor and would otherwise be taken for a wired
// headset):
//  1. the adapter behind the endpoint (device topology) is a Bluetooth device,
//  2. the device tree of the endpoint (parent / grandparent) contains a BTH*
//  enumerator,
//  3. the name of the endpoint says Bluetooth / Hands-Free.
// Anything else that reports a headphones / headset form factor is a wired
// headset.
static const PROPERTYKEY PK_InstanceId = {
    {0x78c34fc8,
     0x104a,
     0x4aca,
     {0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57}},
    256};
static const PROPERTYKEY PK_DevFriendly = {
    {0xa45c254e,
     0xdf1c,
     0x4efd,
     {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
    14};
static std::wstring LowerW(std::wstring s) {
    for (auto& ch : s)
        ch = (wchar_t)towlower(ch);
    return s;
}
static std::wstring PropStr(IPropertyStore* ps, const PROPERTYKEY& k) {
    std::wstring out;
    PROPVARIANT pv;
    PropVariantInit(&pv);
    if (SUCCEEDED(ps->GetValue(k, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal)
        out = pv.pwszVal;
    PropVariantClear(&pv);
    return out;
}
static bool InstanceChainHasBth(const std::wstring& inst) {
    std::wstring s = inst;
    DEVINST dn = 0;
    if (CM_Locate_DevNodeW(&dn, &s[0], 0) != CR_SUCCESS)
        return false;
    for (int lvl = 0; lvl < 4; lvl++) {
        wchar_t id[400] = {};
        if (CM_Get_Device_IDW(dn, id, 400, 0) == CR_SUCCESS &&
            LowerW(id).find(L"bth") != std::wstring::npos)
            return true;
        DEVINST p = 0;
        if (CM_Get_Parent(&p, dn, 0) != CR_SUCCESS)
            break;
        dn = p;
    }
    return false;
}
// The audio endpoint of a Bluetooth headset shares its "container id" with the
// Bluetooth device node (BTHENUM\DEV_*), whatever the endpoint itself is
// called. Built-in speakers and wired jacks never share it.
static const PROPERTYKEY PK_ContainerId = {
    {0x8c7ed206,
     0x3f8a,
     0x4827,
     {0xb3, 0xab, 0xae, 0x9e, 0x1f, 0xae, 0xfc, 0x6c}},
    2};
static const DEVPROPKEY DPK_Container = {
    {0x8c7ed206,
     0x3f8a,
     0x4827,
     {0xb3, 0xab, 0xae, 0x9e, 0x1f, 0xae, 0xfc, 0x6c}},
    2};
static bool ContainerIsBluetoothRaw(const GUID& cid) {
    const wchar_t* enums[] = {L"BTHENUM", L"BTHLE", L"BTHLEDEVICE",
                              L"BTHHFENUM"};
    for (const wchar_t* en : enums) {
        ULONG len = 0;
        if (CM_Get_Device_ID_List_SizeW(&len, en, 1 /*ENUMERATOR*/) != CR_SUCCESS ||
            len < 2)
            continue;
        std::vector<wchar_t> buf(len + 2, 0);
        if (CM_Get_Device_ID_ListW(en, buf.data(), len, 1) != CR_SUCCESS)
            continue;
        for (wchar_t* q = buf.data(); *q; q += wcslen(q) + 1) {
            DEVINST dn = 0;
            if (CM_Locate_DevNodeW(&dn, q, 0) != CR_SUCCESS)
                continue;
            GUID g = {};
            ULONG sz = sizeof g;
            DEVPROPTYPE type = 0;
            if (CM_Get_DevNode_PropertyW(dn, &DPK_Container, &type, (PBYTE)&g,
                                         &sz, 0) == CR_SUCCESS &&
                sz == sizeof g && memcmp(&g, &cid, sizeof g) == 0)
                return true;
        }
    }
    return false;
}
static bool ContainerIsBluetooth(const GUID& cid) {
    static GUID last = {};
    static bool lastRes = false;
    static DWORD lastTick = 0;
    if (lastTick && memcmp(&last, &cid, sizeof cid) == 0 &&
        GetTickCount() - lastTick < 30000)
        return lastRes;
    lastRes = ContainerIsBluetoothRaw(cid);
    last = cid;
    lastTick = GetTickCount() | 1;
    return lastRes;
}
static int AudioDeviceKind() {
    int kind = 0;
    IMMDeviceEnumerator* en = nullptr;
    IMMDevice* dev = nullptr;
    if (SUCCEEDED(CoCreateInstance(C_MMDevEnum, nullptr, CLSCTX_ALL,
                                   I_MMDevEnum, (void**)&en)) &&
        en) {
        if (SUCCEEDED(
                en->GetDefaultAudioEndpoint(eRender, eMultimedia, &dev)) &&
            dev) {
            bool bt = false;
            int form = 0;
            IDeviceTopology* topo = nullptr;
            if (SUCCEEDED(dev->Activate(I_DevTopo, CLSCTX_ALL, nullptr,
                                        (void**)&topo)) &&
                topo) {
                IConnector* con = nullptr;
                if (SUCCEEDED(topo->GetConnector(0, &con)) && con) {
                    LPWSTR id = nullptr;
                    if (SUCCEEDED(con->GetDeviceIdConnectedTo(&id)) && id) {
                        bt = LowerW(id).find(L"bth") != std::wstring::npos;
                        CoTaskMemFree(id);
                    }
                    con->Release();
                }
                topo->Release();
            }
            IPropertyStore* ps = nullptr;
            std::wstring devName;
            if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &ps)) && ps) {
                devName = PropStr(ps, PK_DevFriendly);
                if (!bt) {
                    PROPVARIANT cv;
                    PropVariantInit(&cv);
                    if (SUCCEEDED(ps->GetValue(PK_ContainerId, &cv)) &&
                        cv.vt == VT_CLSID && cv.puuid)
                        bt = ContainerIsBluetooth(*cv.puuid);
                    PropVariantClear(&cv);
                }
                if (!bt) {
                    std::wstring inst = PropStr(ps, PK_InstanceId);
                    if (!inst.empty())
                        bt = InstanceChainHasBth(inst);
                }
                if (!bt) {
                    std::wstring nm = LowerW(PropStr(ps, PK_DevFriendly));
                    bt = nm.find(L"bluetooth") != std::wstring::npos ||
                         nm.find(L"hands-free") != std::wstring::npos ||
                         nm.find(L"handsfree") != std::wstring::npos ||
                         nm.find(L"a2dp") != std::wstring::npos;
                }
                PROPVARIANT pv;
                PropVariantInit(&pv);
                if (SUCCEEDED(ps->GetValue(PK_FormFactor, &pv)) &&
                    pv.vt == VT_UI4)
                    form = (int)pv.ulVal;
                PropVariantClear(&pv);
                ps->Release();
            }
            kind =
                bt ? 1
                   : ((form == 3 || form == 5) ? 2
                                               : 0);  // 3 headphones, 5 headset
            static int lastKind = -1;
            if (kind != lastKind) {
                lastKind = kind;
                Wh_Log(
                    L"audio output: kind=%d (0 speakers, 1 bluetooth, 2 aux) "
                    L"form=%d name=%s",
                    kind, form, devName.c_str());
            }
            dev->Release();
        }
        en->Release();
    }
    return kind;
}

// Network speed ---------------------------------------------------------
static ULONG64 g_pIn, g_pOut;
static ULONGLONG g_pTick;
static DWORD g_pIdx;
static double g_rx, g_tx;
static std::wstring g_netLabel = L"Offline";
static int g_netType;
static std::wstring Rate(double b) {
    wchar_t t[48];
    if (b < 1024)
        swprintf(t, 48, L"%.0f B/s", b);
    else if (b < 1048576)
        swprintf(t, 48, L"%.1f KB/s", b / 1024);
    else
        swprintf(t, 48, L"%.1f MB/s", b / 1048576);
    return t;
}
static void UpdateNet() {
    DWORD idx = 0;
    if (GetBestInterface(0x08080808, &idx) != NO_ERROR) {
        g_netLabel = L"Offline";
        g_rx = g_tx = 0;
        g_netType = 0;
        return;
    }
    MIB_IFROW row = {};
    row.dwIndex = idx;
    if (GetIfEntry(&row) != NO_ERROR)
        return;
    ULONGLONG now = GetTickCount64();
    if (idx == g_pIdx && g_pTick && now > g_pTick) {
        double dt = (now - g_pTick) / 1000.0;
        g_rx = (DWORD)(row.dwInOctets - (DWORD)g_pIn) /
               dt;  // 32-bit counters, wrap-safe
        g_tx = (DWORD)(row.dwOutOctets - (DWORD)g_pOut) / dt;
    } else
        g_rx = g_tx = 0;
    g_pIdx = idx;
    g_pIn = row.dwInOctets;
    g_pOut = row.dwOutOctets;
    g_pTick = now;
    g_netType = row.dwType;
    if (row.dwType == 71) {
        std::wstring nm = WifiName();
        g_netLabel = nm.empty() ? L"Wi-Fi" : L"Wi-Fi \u2014 " + nm;
    } else if (row.dwType == 6) {
        wchar_t t[64];
        double sp = row.dwSpeed;
        if (sp >= 1e9)
            swprintf(t, 64, L"Ethernet \u2014 %.0f Gbps", sp / 1e9);
        else
            swprintf(t, 64, L"Ethernet \u2014 %.0f Mbps", sp / 1e6);
        g_netLabel = t;
    } else {
        wchar_t d[MAXLEN_PHYSADDR + 1] = {};
        MultiByteToWideChar(CP_ACP, 0, (const char*)row.bDescr, -1, d,
                            MAXLEN_PHYSADDR);
        g_netLabel = d[0] ? d : L"Network";
    }
}

// ---- apps running without a visible window (outside the Windows folder)
static std::vector<std::wstring> g_bgApps;
static BOOL CALLBACK CollectWindowPids(HWND h, LPARAM l) {
    if (IsWindowVisible(h) && GetWindowTextLengthW(h)) {
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        ((std::vector<DWORD>*)l)->push_back(pid);
    }
    return TRUE;
}
static std::wstring CountBackgroundApps() {
    std::vector<DWORD> shown;
    EnumWindows(CollectWindowPids, (LPARAM)&shown);
    wchar_t win[MAX_PATH] = {};
    GetSystemWindowsDirectoryW(win, MAX_PATH);
    DWORD mySession = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &mySession);
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return L"";
    std::vector<std::wstring> all, visible;
    PROCESSENTRY32W e = {sizeof e};
    for (BOOL ok = Process32FirstW(snap, &e); ok;
         ok = Process32NextW(snap, &e)) {
        DWORD ses = 0;
        if (!ProcessIdToSessionId(e.th32ProcessID, &ses) || ses != mySession)
            continue;
        HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                               e.th32ProcessID);
        if (!p)
            continue;
        wchar_t path[MAX_PATH] = {};
        DWORD n = MAX_PATH;
        BOOL got = QueryFullProcessImageNameW(p, 0, path, &n);
        CloseHandle(p);
        if (!got || !_wcsnicmp(path, win, wcslen(win)) ||
            !_wcsicmp(e.szExeFile, L"windhawk.exe"))
            continue;
        if (std::find(shown.begin(), shown.end(), e.th32ProcessID) !=
            shown.end())
            visible.push_back(e.szExeFile);
        all.push_back(e.szExeFile);
    }
    CloseHandle(snap);
    std::sort(all.begin(), all.end());
    all.erase(std::unique(all.begin(), all.end()), all.end());
    std::wstring out;
    for (auto& a : all)
        if (std::find(visible.begin(), visible.end(), a) == visible.end())
            out += a + L"\n";
    return out;
}

static void QueryAudioKind() {
    Job(J_AUDIOKIND, [] { return std::to_wstring(AudioDeviceKind()); });
}

// ---------------------------------------------------------------- state
// refresh
static DWORD g_esClick;  // Windows needs a moment to switch energy saver
static void RefreshStates() {
    if (!g_esClick || GetTickCount() - g_esClick > 3000) {
        int es = ReadEnergySaver();
        if (es >= 0)
            g_state[L"power"] = es;
    }
    // cheap, always fresh
    int v, m;
    AudioRead(eRender, &v, &m);
    g_state[L"volume"] = v;
    g_state[L"mute"] = m;
    QueryAudioKind();
    if (v > 0 && !m)
        g_volPrev = v;
    AudioRead(eCapture, &v, &m);
    g_state[L"mic"] = m;
    g_state[L"dnd"] = RegGetDword(HKEY_CURRENT_USER, K_NOTIF,
                                  L"NOC_GLOBAL_SETTING_TOASTS_ENABLED", 1) == 0;
    g_state[L"gamemode"] =
        RegGetDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\GameBar",
                    L"AutoGameModeEnabled", 1) != 0;
    g_state[L"darkmode"] =
        RegGetDword(HKEY_CURRENT_USER, K_THEME, L"AppsUseLightTheme", 1) == 0;
    g_state[L"nightlight"] = NLIsOn();
    g_state[L"flashlight"] = g_torch ? 1 : 0;
    UpdateNet();
    Job(J_BGAPPS, CountBackgroundApps);
    // slower queries: at most every 15
    // seconds
    DWORD now = GetTickCount();
    if (g_lastSlow && now - g_lastSlow < 15000)
        return;
    g_lastSlow = now;
    QueryBrightness();
    StartAirplane(-1);
    QuerySsid();
    QueryNetProfile();
    QueryRadios();
    QueryAutoBright();
}

static void Render();
static void HideOverlay(bool immediate);
static bool g_sliderDrag;
static int g_slIdx = -1;
// the slider shows a value that glides to the real one (time based, so it stays
// smooth even when frames are dropped)
struct SlAnim {
    float from, to;
    DWORD t0, dur;
};
static std::map<std::wstring, SlAnim> g_sl;
static float SlCur(const SlAnim& a) {
    float t = std::clamp(
        (float)(GetTickCount() - a.t0) / (float)max(1u, (unsigned)a.dur), 0.f,
        1.f);
    float e = 1.f - powf(1.f - t, 3.f);
    return a.from + (a.to - a.from) * e;
}
static bool SlBusyA(const SlAnim& a) {
    return GetTickCount() - a.t0 < a.dur + 900;
}  // moving, plus a short hold for the percent text
static bool SliderBusy(const std::wstring& id) {
    auto f = g_sl.find(id);
    return f != g_sl.end() && SlBusyA(f->second);
}
static float SliderDisp(const std::wstring& id, int target) {
    if (target < 0)
        return -1.f;
    auto f = g_sl.find(id);
    if (f == g_sl.end()) {
        g_sl[id] = SlAnim{(float)target, (float)target, 0, 1};
        return (float)target;
    }
    SlAnim& a = f->second;
    if (fabsf(a.to - target) > 0.01f) {
        float cur = SlCur(a);
        a = SlAnim{cur, (float)target, GetTickCount(),
                   g_sliderDrag ? 200u : 460u};
        if (g_hwnd)
            SetTimer(g_hwnd, T_SLANIM, 16, nullptr);
    }
    return SlCur(a);
}  // item index of the slider that is being dragged
static RECT g_slRect;  // its rectangle

static void ClearThumb() {
    delete g_thumbImg;
    g_thumbImg = nullptr;
    delete g_thumbSpr;
    g_thumbSpr = nullptr;
    delete g_mediaGrad;
    g_mediaGrad = nullptr;
    g_thumbSprD = 0;
    g_thumbArt = false;
    g_thumbVer++;
}
static void SetThumbSource(Bitmap* src, bool art) {  // takes ownership
    ClearThumb();
    if (!src)
        return;
    if (src->GetLastStatus() == Ok) {
        int sw = (int)src->GetWidth(), sh = (int)src->GetHeight(),
            s = min(sw, sh);
        if (s > 0) {
            Bitmap* sq = new Bitmap(256, 256, PixelFormat32bppPARGB);
            {
                Graphics gg(sq);
                gg.SetInterpolationMode(InterpolationModeHighQualityBicubic);
                gg.SetPixelOffsetMode(PixelOffsetModeHalf);
                ImageAttributes wrap;
                wrap.SetWrapMode(WrapModeTileFlipXY);
                gg.DrawImage(src, Rect(0, 0, 256, 256), (sw - s) / 2,
                             (sh - s) / 2, s, s, UnitPixel, &wrap);
            }
            g_thumbImg = sq;
            g_thumbArt = art;
            // average colour (only pixels that are not transparent), used when
            // there is no album art
            Bitmap tiny(8, 8, PixelFormat32bppARGB);
            {
                Graphics tg(&tiny);
                tg.SetInterpolationMode(InterpolationModeHighQualityBilinear);
                tg.Clear(Color(0, 0, 0, 0));
                tg.DrawImage(sq, Rect(0, 0, 8, 8), 0, 0, 256, 256, UnitPixel);
            }
            int r = 0, gr = 0, b = 0, n = 0;
            for (int y = 0; y < 8; y++)
                for (int x = 0; x < 8; x++) {
                    Color c;
                    tiny.GetPixel(x, y, &c);
                    if (c.GetA() > 40) {
                        r += c.GetR();
                        gr += c.GetG();
                        b += c.GetB();
                        n++;
                    }
                }
            g_thumbAvg =
                n ? Color(255, (BYTE)(r / n), (BYTE)(gr / n), (BYTE)(b / n))
                  : Color(255, 10, 132, 255);
        }
    }
    delete src;
}
// icon of an app from the shell, as large as 256 px (works for packaged apps
// and normal exe files)
static const GUID I_ShellItemImg = {
    0xbcc18b79,
    0xba16,
    0x442f,
    {0x80, 0xc4, 0x8a, 0x59, 0xc3, 0x0c, 0x46, 0x3b}};
static Bitmap* ShellIconBitmap(const std::wstring& parsing) {
    IShellItemImageFactory* f = nullptr;
    if (FAILED(SHCreateItemFromParsingName(parsing.c_str(), nullptr,
                                           I_ShellItemImg, (void**)&f)) ||
        !f)
        return nullptr;
    Bitmap* out = nullptr;
    HBITMAP hb = nullptr;
    SIZE sz = {256, 256};
    if (SUCCEEDED(
            f->GetImage(sz, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hb)) &&
        hb) {
        BITMAP bm = {};
        if (GetObjectW(hb, sizeof bm, &bm) && bm.bmWidth > 0 &&
            bm.bmHeight > 0) {
            int w = bm.bmWidth, h = bm.bmHeight;
            BITMAPINFO bi = {};
            bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bi.bmiHeader.biWidth = w;
            bi.bmiHeader.biHeight = -h;
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 32;
            bi.bmiHeader.biCompression = BI_RGB;
            std::vector<BYTE> buf((size_t)w * h * 4);
            HDC dc = GetDC(nullptr);
            if (GetDIBits(dc, hb, 0, h, buf.data(), &bi, DIB_RGB_COLORS) == h) {
                // make sure the pixels really are premultiplied, otherwise
                // blending overflows into dark fringes
                bool anyA = false, straight = false;
                for (size_t i = 0; i < buf.size(); i += 4) {
                    BYTE a = buf[i + 3];
                    if (a)
                        anyA = true;
                    if (buf[i] > a || buf[i + 1] > a || buf[i + 2] > a)
                        straight = true;
                }
                for (size_t i = 0; i < buf.size(); i += 4) {
                    if (!anyA)
                        buf[i + 3] = 255;
                    else if (straight)
                        for (int k = 0; k < 3; k++)
                            buf[i + k] = (BYTE)(buf[i + k] * buf[i + 3] / 255);
                }
                Bitmap* b = new Bitmap(w, h, PixelFormat32bppPARGB);
                BitmapData bd;
                Rect rc(0, 0, w, h);
                if (b->LockBits(&rc, ImageLockModeWrite, PixelFormat32bppPARGB,
                                &bd) == Ok) {
                    for (int y = 0; y < h; y++)
                        memcpy((BYTE*)bd.Scan0 + (size_t)y * bd.Stride,
                               buf.data() + (size_t)y * w * 4, (size_t)w * 4);
                    b->UnlockBits(&bd);
                    out = b;
                } else
                    delete b;
            }
            ReleaseDC(nullptr, dc);
        }
        DeleteObject(hb);
    }
    f->Release();
    return out;
}
static Bitmap* AppIconBitmap(const Media& m) {
    Bitmap* b = nullptr;
    if (!m.app.empty())
        b = ShellIconBitmap(L"shell:AppsFolder\\" + m.app);
    if (!b && !m.exePath.empty())
        b = ShellIconBitmap(m.exePath);
    return b;
}

// quick hash of a file: tells a new album art / video thumbnail from the one
// that is already loaded
static unsigned FileHash(const std::wstring& path) {
    HANDLE f =
        CreateFileW(path.c_str(), GENERIC_READ,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return 0;
    unsigned h = 2166136261u;
    BYTE buf[4096];
    DWORD n = 0, total = 0;
    while (ReadFile(f, buf, sizeof buf, &n, nullptr) && n) {
        for (DWORD i = 0; i < n; i++)
            h = (h ^ buf[i]) * 16777619u;
        total += n;
    }
    CloseHandle(f);
    return total ? (h | 1u) : 0;
}
// Fallback decoder: the Windows Imaging Component. GDI+ only knows BMP / GIF /
// JPEG / PNG / TIFF, but players (browsers, YouTube Music, ...) sometimes
// publish their cover as WebP or another newer format. WIC decodes whatever
// codec Windows has installed (WebP, HEIF, AVIF ...). The GUIDs are written out
// here so no extra import library is needed.
static const GUID C_WicFactory = {
    0xcacaf262,
    0x9370,
    0x4615,
    {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
static const GUID I_WicFactory = {
    0xec5ec8a9,
    0xc395,
    0x4314,
    {0x9c, 0x77, 0x54, 0xd7, 0xa9, 0x35, 0xff, 0x70}};
static const GUID G_WicPBGRA = {
    0x6fddc324,
    0x4e03,
    0x4bfe,
    {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x10}};
static Bitmap* DecodeWithWic(const BYTE* data, UINT sz) {
    IWICImagingFactory* fac = nullptr;
    if (FAILED(CoCreateInstance(C_WicFactory, nullptr, CLSCTX_INPROC_SERVER,
                                I_WicFactory, (void**)&fac)) ||
        !fac)
        return nullptr;
    Bitmap* out = nullptr;
    IWICStream* st = nullptr;
    if (SUCCEEDED(fac->CreateStream(&st)) && st &&
        SUCCEEDED(st->InitializeFromMemory((BYTE*)data, sz))) {
        IWICBitmapDecoder* dec = nullptr;
        if (SUCCEEDED(fac->CreateDecoderFromStream(
                st, nullptr, WICDecodeMetadataCacheOnDemand, &dec)) &&
            dec) {
            IWICBitmapFrameDecode* fr = nullptr;
            if (SUCCEEDED(dec->GetFrame(0, &fr)) && fr) {
                IWICFormatConverter* cv = nullptr;
                if (SUCCEEDED(fac->CreateFormatConverter(&cv)) && cv) {
                    if (SUCCEEDED(cv->Initialize(
                            fr, G_WicPBGRA, WICBitmapDitherTypeNone, nullptr,
                            0.0, WICBitmapPaletteTypeCustom))) {
                        UINT w = 0, h = 0;
                        cv->GetSize(&w, &h);
                        if (w > 0 && h > 0 && w <= 8192 && h <= 8192) {
                            Bitmap* b = new Bitmap((INT)w, (INT)h,
                                                   PixelFormat32bppPARGB);
                            BitmapData bd;
                            Rect rc(0, 0, (INT)w, (INT)h);
                            if (b->LockBits(&rc, ImageLockModeWrite,
                                            PixelFormat32bppPARGB, &bd) == Ok) {
                                UINT stride = (UINT)(bd.Stride < 0 ? -bd.Stride
                                                                   : bd.Stride);
                                HRESULT hr =
                                    cv->CopyPixels(nullptr, stride, stride * h,
                                                   (BYTE*)bd.Scan0);
                                b->UnlockBits(&bd);
                                if (SUCCEEDED(hr))
                                    out = b;
                                else
                                    delete b;
                            } else
                                delete b;
                        }
                    }
                    cv->Release();
                }
                fr->Release();
            }
            dec->Release();
        }
    }
    if (st)
        st->Release();
    fac->Release();
    return out;
}
// Decodes an image file through an in-memory copy, so the file is never locked
// and a half written file can be retried. (GDI+ keeps Bitmap::FromFile files
// locked while the bitmap lives.) GDI+ is tried first, WIC is the fallback for
// formats GDI+ cannot read.
static Bitmap* LoadImageCopy(const std::wstring& path) {
    HANDLE f =
        CreateFileW(path.c_str(), GENERIC_READ,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return nullptr;
    DWORD sz = GetFileSize(f, nullptr);
    if (sz == 0 || sz == INVALID_FILE_SIZE || sz > 32u * 1024u * 1024u) {
        CloseHandle(f);
        return nullptr;
    }
    std::vector<BYTE> data(sz);
    DWORD n = 0;
    bool ok = ReadFile(f, data.data(), sz, &n, nullptr) && n == sz;
    CloseHandle(f);
    if (!ok)
        return nullptr;
    Bitmap* out = nullptr;
    if (IStream* st = SHCreateMemStream(data.data(), sz)) {
        Bitmap* tmp = Bitmap::FromStream(st);
        if (tmp && tmp->GetLastStatus() == Ok && tmp->GetWidth() > 0 &&
            tmp->GetHeight() > 0) {
            int w = (int)tmp->GetWidth(), h = (int)tmp->GetHeight();
            out = new Bitmap(w, h, PixelFormat32bppPARGB);
            {
                Graphics g(out);
                g.SetCompositingMode(CompositingModeSourceCopy);
                g.DrawImage(tmp, Rect(0, 0, w, h), 0, 0, w, h, UnitPixel);
            }
        }
        delete tmp;
        st->Release();
    }
    if (!out || out->GetLastStatus() != Ok) {
        delete out;
        out = DecodeWithWic(data.data(), sz);
        if (out)
            Wh_Log(
                L"media: thumbnail decoded with WIC (GDI+ could not read it)");
    }
    return out;
}
// ---- Wi-Fi list and data usage menus
#ifndef WLAN_AVAILABLE_NETWORK_CONNECTED
#define WLAN_AVAILABLE_NETWORK_CONNECTED 0x00000001
#define WLAN_AVAILABLE_NETWORK_HAS_PROFILE 0x00000002
#endif
static int PopupAtCursor(HMENU m) {
    POINT p;
    GetCursorPos(&p);
    SetForegroundWindow(g_hwnd);
    int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, p.x, p.y, 0,
                             g_hwnd, nullptr);
    DestroyMenu(m);
    return cmd;
}
static std::wstring Bytes(double b) {
    wchar_t t[32];
    if (b >= 1073741824.0)
        swprintf(t, 32, L"%.2f GB", b / 1073741824.0);
    else
        swprintf(t, 32, L"%.1f MB", b / 1048576.0);
    return t;
}
static void ShowUsageMenu(const std::wstring& out) {
    HMENU m = CreatePopupMenu();
    size_t p = 0;
    bool any = false;
    while ((p = out.find(L"U=", p)) != std::wstring::npos) {
        p += 2;
        size_t a = out.find(L'|', p),
               b = a == std::wstring::npos ? a : out.find(L'|', a + 1);
        if (b == std::wstring::npos)
            break;
        double rx = _wtof(out.c_str() + a + 1), tx = _wtof(out.c_str() + b + 1);
        std::wstring t = out.substr(p, a - p) + L":  " + Bytes(rx + tx) +
                         L"   (\u2193 " + Bytes(rx) + L"  \u2191 " + Bytes(tx) +
                         L")";
        AppendMenuW(m, MF_STRING, 2, t.c_str());
        any = true;
    }
    if (!any)
        AppendMenuW(m, MF_STRING | MF_GRAYED, 0, L"Usage not available");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 1, L"Data usage settings");
    if (PopupAtCursor(m) == 1) {
        HideOverlay(true);
        Open(L"ms-settings:datausage");
    }
}
static std::wstring
    g_iconTried;  // app whose icon was already looked up (a failed lookup is
                  // not repeated)
static void SetAppList(const std::wstring& out);
// Windows needs a few seconds to switch the radio: ignore old readings that
// contradict the last click during that time
static bool g_wifiWant;
static DWORD g_wifiClick;  // 0 = no click pending
static void PopupUsage(const std::wstring& out);
static void PopupBt(int kind, const std::wstring& out);
static void OnJobDone(int kind, const std::wstring& out) {
    switch (kind) {
        case J_SSID:
            g_ssid = out;
            UpdateNet();
            break;
        case J_NETPROF:
            g_profName = out;
            UpdateNet();
            break;
        case J_RADIOS: {
            size_t pos = 0;
            while (pos < out.size()) {
                size_t e = out.find(L'\n', pos);
                if (e == std::wstring::npos)
                    e = out.size();
                std::wstring line = out.substr(pos, e - pos);
                pos = e + 1;
                while (!line.empty() &&
                       (line.back() == L'\r' || line.back() == L' '))
                    line.pop_back();
                if (line.compare(0, 6, L"RADIO:") == 0) {
                    size_t eq = line.find(L'=');
                    std::wstring k = line.substr(6, eq - 6),
                                 v = line.substr(eq + 1);
                    if (k == L"WiFi") {
                        if (!g_wifiClick || (v == L"On") == g_wifiWant ||
                            GetTickCount() - g_wifiClick > 8000)
                            g_state[L"wifi"] = v == L"On";
                    }
                    else if (k == L"Bluetooth")
                        g_state[L"bluetooth"] = v == L"On";
                } else if (line.compare(0, 8, L"HOTSPOT=") == 0) {
                    g_state[L"hotspot"] = _wtoi(line.c_str() + 8) == 1;
                }
            }
            break;
        }
        case J_BRIGHT_Q: {
            bool ddc = out.compare(0, 4, L"DDC=") == 0;
            if (ddc || out.compare(0, 7, L"BRIGHT=") == 0) {
                g_brightMode = ddc ? 2 : 1;
                if (!g_sliderDrag)
                    g_state[L"brightness"] =
                        std::clamp(_wtoi(out.c_str() + (ddc ? 4 : 7)), 0, 100);
            }
            break;
        }
        case J_ABR_Q:
            if (!out.empty())
                g_state[L"autobright"] = out == L"1";
            break;
        case J_AUDIOKIND:
            if (!out.empty())
                g_state[L"audiodev"] = _wtoi(out.c_str());
            break;
        case J_BGAPPS: {
            g_bgApps.clear();
            size_t pos = 0, e;
            while ((e = out.find(L'\n', pos)) != std::wstring::npos) {
                g_bgApps.push_back(out.substr(pos, e - pos));
                pos = e + 1;
            }
            break;
        }
        case J_APPLIST:
            SetAppList(out);
            break;
        case J_BTLIST:
        case J_BTCONN:
            PopupBt(kind, out);
            break;
        case J_POPUSAGE:
            PopupUsage(out);
            break;
        case J_USAGE:
            if (g_visible)
                ShowUsageMenu(out);
            break;
        case J_AIRPLANE:
            if (out == L"AP=FAIL0" || out == L"AP=FAIL1") {
                // radio manager unavailable: airplane on = every radio off
                SetRadio(L"All", out == L"AP=FAIL0");
            } else if (out == L"AP=0" || out == L"AP=1") {
                g_state[L"airplane"] = out == L"AP=1";
                QueryRadios();
                if (g_hwnd)
                    SetTimer(g_hwnd, T_REQ, 1800, nullptr);
            }
            break;
        case J_RADIOSET:
        case J_HOTSPOT:
            QueryRadios();
            break;
        case J_APPLAUNCH: {
            size_t p = out.find(L"APPID=");
            if (p != std::wstring::npos) {
                size_t e = out.find_first_of(L"\r\n", p);
                std::wstring id = out.substr(p + 6, e == std::wstring::npos
                                                        ? std::wstring::npos
                                                        : e - p - 6);
                Open((L"shell:AppsFolder\\" + id).c_str());
                break;
            }
            p = out.find(L"HWND=");
            if (p != std::wstring::npos) {
                HWND hw = (HWND)(INT_PTR)_wtoi64(out.c_str() + p + 5);
                if (IsWindow(hw)) {
                    if (IsIconic(hw))
                        ShowWindowAsync(hw, SW_RESTORE);
                    INPUT input{};  // allows to take the focus
                    SendInput(1, &input, sizeof(INPUT));
                    SetForegroundWindow(hw);
                }
            }
            break;
        }
        case J_MEDIA: {
            g_mediaBusy = false;
            Media m;
            std::wstring diag;
            size_t pos = 0;
            while (pos < out.size()) {
                size_t e = out.find(L'\n', pos);
                if (e == std::wstring::npos)
                    e = out.size();
                std::wstring line = out.substr(pos, e - pos);
                pos = e + 1;
                while (!line.empty() &&
                       (line.back() == L'\r' || line.back() == L' '))
                    line.pop_back();
                size_t eq = line.find(L'=');
                if (eq == std::wstring::npos)
                    continue;
                std::wstring k = line.substr(0, eq), v = line.substr(eq + 1);
                if (k == L"M_HAS")
                    m.has = v == L"1";
                else if (k == L"M_PLAY")
                    m.playing = v == L"1";
                else if (k == L"M_TITLE")
                    m.title = v;
                else if (k == L"M_ARTIST")
                    m.artist = v;
                else if (k == L"M_APP")
                    m.app = v;
                else if (k == L"M_THUMB")
                    m.thumbPath = v;
                else if (k == L"M_EXE")
                    m.exePath = v;
                else if (k == L"M_ERR" || k == L"M_NOTHUMB")
                    diag += k + L"=" + v + L"; ";
            }
            if (m.title.empty())
                m.has = false;
            if (!m.has)
                m.playing = false;  // no session: never show a pause icon
            bool changed = m.title != g_media.title ||
                           m.artist != g_media.artist || m.app != g_media.app ||
                           m.has != g_media.has;
            g_media = m;
            if (!m.has) {
                ClearThumb();
                g_thumbHash = 0;
                g_iconTried.clear();
                g_artRetry = 0;
            } else {
                if (changed)
                    g_artRetry = 5;  // players publish the cover a moment after
                                     // the title: look again shortly
                unsigned hash = m.thumbPath.empty() ? 0 : FileHash(m.thumbPath);
                {
                    static std::wstring lastDiag;
                    std::wstring dg = diag + (hash ? L"thumbnail file ok"
                                                   : L"no thumbnail file");
                    if (dg != lastDiag) {
                        lastDiag = dg;
                        Wh_Log(L"media: %s [%s]", dg.c_str(), m.app.c_str());
                    }
                }
                if (hash && hash != g_thumbHash) {
                    // album art / video thumbnail: new or changed (also
                    // replaces the app icon that was shown before it arrived)
                    Bitmap* b = LoadImageCopy(m.thumbPath);
                    if (b && b->GetLastStatus() == Ok) {
                        g_thumbHash = hash;
                        g_iconTried = m.app;
                        SetThumbSource(b, true);
                    } else {  // the picture could not be decoded: show the app
                              // icon instead
                        delete b;
                        Wh_Log(L"media: thumbnail could not be decoded");
                        if (!g_thumbImg) {
                            g_iconTried = m.app;
                            SetThumbSource(AppIconBitmap(m), false);
                        }
                    }
                } else if (!hash) {
                    if (changed || (!g_thumbImg && g_iconTried != m.app)) {
                        // no art (yet): high-resolution icon of the app that
                        // plays the sound
                        g_thumbHash = 0;
                        g_iconTried = m.app;
                        SetThumbSource(AppIconBitmap(m), false);
                    }
                }
                if (g_artRetry > 0 && g_hwnd) {
                    g_artRetry--;
                    SetTimer(g_hwnd, T_MQ, 1500, nullptr);
                }
            }
            break;
        }
    }
    if (g_visible && !g_swActive)
        Render();
}

// ---------------------------------------------------------------- flashlight
// Tapping the flashlight tile closes the control center and a full-screen white
// window takes over. Clicking the white window (or pressing a key) turns the
// torch off and the control center comes back in place, without its slide-in
// animation.
static LRESULT CALLBACK FlashProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_KEYDOWN:
            if (GetTickCount() - g_flashTick < 350)
                return 0;  // ignore the tail of the click that switched the
                           // torch on
            g_torch = false;
            g_state[L"flashlight"] = 0;
            ShowWindow(h, SW_HIDE);  // gone from the screen before the control
                                     // center grabs the desktop again
            DestroyWindow(h);
            if (g_hwnd)
                SetTimer(
                    g_hwnd, T_FLASHBACK, 120,
                    nullptr);  // bring the control center back (see WM_TIMER)
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_ACTIVATE;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_ARROW));
            return TRUE;
        case WM_ERASEBKGND: {
            RECT rc;
            GetClientRect(h, &rc);
            FillRect((HDC)w, &rc, (HBRUSH)GetStockObject(WHITE_BRUSH));
            return 1;
        }
        case WM_DESTROY:
            g_flash = nullptr;
            break;
    }
    return DefWindowProcW(h, m, w, l);
}
static void ShowFlashWindow() {
    if (g_flash)
        return;
    g_flash = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW, L"WHCC_Flash", L"", WS_POPUP,
        g_mon.left, g_mon.top, g_mon.right - g_mon.left,
        g_mon.bottom - g_mon.top, nullptr, nullptr, GetModuleHandleW(nullptr),
        nullptr);
    if (!g_flash) {
        g_torch = false;
        g_state[L"flashlight"] = 0;
        return;
    }
    g_flashTick = GetTickCount();
    SetWindowPos(g_flash, HWND_TOPMOST, g_mon.left, g_mon.top,
                 g_mon.right - g_mon.left, g_mon.bottom - g_mon.top,
                 SWP_SHOWWINDOW);
    UpdateWindow(g_flash);
    SetForegroundWindow(g_flash);
}

// ---------------------------------------------------------------- tile actions
static void Toggle(const wchar_t* id) {
    g_state[id] = !St(id);
}

// mute: the slider drops to 0, unmute brings the earlier level back
static void ToggleMuteRender() {
    bool mute = !St(L"mute");
    int vol = St(L"volume");
    if (mute) {
        if (vol > 0)
            g_volPrev = vol;
        g_state[L"mute"] = 1;
        AudioSetMute(eRender, true);
    } else {
        g_state[L"mute"] = 0;
        if (vol <= 0) {
            g_state[L"volume"] = g_volPrev;
            AudioSetVol(g_volPrev);  // also unmutes
        } else
            AudioSetMute(eRender, false);
    }
}
static void ToggleAutoBright() {
    Toggle(L"autobright");
    SetAutoBright(St(L"autobright") != 0);
}

// shut down / restart ask first, a mis-click must not power the PC off
static bool ConfirmPower(const wchar_t* question) {
    return MessageBoxW(nullptr, question, L"Windows Control Center",
                       MB_YESNO | MB_ICONQUESTION | MB_TOPMOST |
                           MB_SETFOREGROUND | MB_DEFBUTTON2) == IDYES;
}
static void SleepPc() {
    HANDLE token;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES,
                         &token)) {
        TOKEN_PRIVILEGES tp = {};
        tp.PrivilegeCount = 1;
        tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
        if (LookupPrivilegeValueW(nullptr, L"SeShutdownPrivilege",
                                  &tp.Privileges[0].Luid)) {
            AdjustTokenPrivileges(token, FALSE, &tp, 0, nullptr, nullptr);
        }
        CloseHandle(token);
    }
    SetSuspendState(FALSE, FALSE, FALSE);  // FALSE = sleep, not hibernate
}

static void Activate(const std::wstring& id) {
    StartIconAnim(id);
    if (id == L"wifi") {
        Toggle(L"wifi");
        g_wifiWant = St(L"wifi") != 0;
        g_wifiClick = GetTickCount() | 1;
        SetRadio(L"WiFi", g_wifiWant);
        SetTimer(g_hwnd, T_REQ, 8500, nullptr);  // then show the real state
        SetTimer(g_hwnd, T_WIFI, 4000, nullptr);
    } else if (id == L"bluetooth") {
        Toggle(L"bluetooth");
        SetRadio(L"Bluetooth", St(L"bluetooth"));
    } else if (id == L"airplane") {
        Toggle(L"airplane");
        bool ap = St(L"airplane");
        g_wifiClick = 0;
        g_state[L"wifi"] = !ap;
        g_state[L"bluetooth"] =
            !ap;  // optimistic, corrected after the radios are re-read
        StartAirplane(ap ? 1 : 0);
    } else if (id == L"hotspot") {
        Toggle(L"hotspot");
        ToggleHotspot();
    } else if (id == L"netspeed") {
        HideOverlay(true);
        Open(L"ms-settings:network-status");
    } else if (id == L"mute")
        ToggleMuteRender();
    else if (id == L"mic") {
        Toggle(L"mic");
        AudioSetMute(eCapture, St(L"mic"));
    } else if (id == L"dnd") {
        Toggle(L"dnd");
        BackupReg(L"o_dnd");
        RegSetDwordV(HKEY_CURRENT_USER, K_NOTIF,
                     L"NOC_GLOBAL_SETTING_TOASTS_ENABLED", St(L"dnd") ? 0 : 1);
    } else if (id == L"gamemode") {
        Toggle(L"gamemode");
        BackupReg(L"o_game");
        RegSetDwordV(HKEY_CURRENT_USER, L"Software\\Microsoft\\GameBar",
                     L"AutoGameModeEnabled", St(L"gamemode"));
    } else if (id == L"darkmode") {
        Toggle(L"darkmode");
        BackupReg(L"o_apps");
        BackupReg(L"o_sys");
        DWORD light = St(L"darkmode") ? 0 : 1;
        RegSetDwordV(HKEY_CURRENT_USER, K_THEME, L"AppsUseLightTheme", light);
        RegSetDwordV(HKEY_CURRENT_USER, K_THEME, L"SystemUsesLightTheme",
                     light);
        DWORD_PTR r;
        SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                            (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 200,
                            &r);
    } else if (id == L"nightlight") {
        BackupNightLight();
        if (NLToggle())
            g_state[L"nightlight"] = NLIsOn();
        else {
            HideOverlay(true);
            Open(L"ms-settings:nightlight");
        }  // no night light data yet: open its settings
    } else if (id == L"power") {
        Toggle(L"power");
        g_esClick = GetTickCount() | 1;
        SetEnergySaver(St(L"power") != 0);
        g_brTries = 4;  // energy saver dims the screen
        SetTimer(g_hwnd, T_BR, 1200, nullptr);
    } else if (id == L"flashlight") {
        // the control center closes and the full-screen white window takes over
        // (FinishHide shows it)
        g_torch = true;
        g_state[L"flashlight"] = 1;
        g_flashOnHide = true;
        HideOverlay(true);
    } else {
        // pure launchers: hide the overlay first so the launched UI is visible
        HideOverlay(true);
        Sleep(120);
        if (id == L"captions")
            SendCombo({VK_LWIN, VK_CONTROL, 'L'});
        else if (id == L"voicetyping")
            SendCombo({VK_LWIN, 'H'});
        else if (id == L"clipboard")
            SendCombo({VK_LWIN, 'V'});
        else if (id == L"cast")
            SendCombo({VK_LWIN, 'K'});
        else if (id == L"phonelink")
            Open(L"shell:AppsFolder\\Microsoft.YourPhone_8wekyb3d8bbwe!App");
        else if (id == L"settings")
            Open(L"ms-settings:");
        else if (id == L"nearby")
            Open(L"ms-settings:crossdevice");
        else if (id == L"calculator")
            Open(SystemFile(L"calc.exe").c_str());
        else if (id == L"camera")
            Open(L"microsoft.windows.camera:");
        else if (id == L"snip")
            Open(L"ms-screenclip:");
        else if (id == L"lock")
            LockWorkStation();
        else if (id == L"sleep")
            SleepPc();
        else if (id == L"shutdown") {
            if (ConfirmPower(L"Shut down this PC?"))
                ShellExecuteW(nullptr, L"open", SystemFile(L"shutdown.exe").c_str(), L"/s /t 0",
                              nullptr, SW_HIDE);
        } else if (id == L"restart") {
            if (ConfirmPower(L"Restart this PC?"))
                ShellExecuteW(nullptr, L"open", SystemFile(L"shutdown.exe").c_str(), L"/r /t 0",
                              nullptr, SW_HIDE);
        }
    }
}

// ---------------------------------------------------------------- fonts
enum { R_TXT = 0, R_BOLD = 1, R_LIGHT = 2 };
static std::wstring g_fnText = L"Segoe UI",
                                          g_fnLight = L"Segoe UI Light";
static bool FontOK(const std::wstring& n) {
    FontFamily f(n.c_str());
    return f.IsAvailable();
}
static void ResolveFonts() {
    g_fontDirty = false;
    std::vector<std::wstring> base = {S.font,
                                      L"SF Pro Display",
                                      L"SF Pro Text",
                                      L"Inter",
                                      L"Segoe UI Variable Display",
                                      L"Segoe UI"};
    std::vector<std::wstring> light = {
        S.font + L" Light", L"SF Pro Display Light", L"Inter Light",
        L"Segoe UI Variable Display Light", L"Segoe UI Light"};
    g_fnText = L"Segoe UI";
    g_fnLight = L"Segoe UI Light";
    for (auto& n : base)
        if (!n.empty() && FontOK(n)) {
            g_fnText = n;
            break;
        }
    for (auto& n : light)
        if (n.size() > 6 && FontOK(n)) {
            g_fnLight = n;
            break;
        }
}

// ---------------------------------------------------------------- drawing
// helpers
static void RRPath(GraphicsPath& p,
                   float x,
                   float y,
                   float w,
                   float h,
                   float r) {
    r = min(r, min(w, h) / 2);
    if (r < 0.005f) {
        p.AddRectangle(RectF(x, y, w, h));
        return;
    }
    p.AddArc(x, y, 2 * r, 2 * r, 180, 90);
    p.AddArc(x + w - 2 * r, y, 2 * r, 2 * r, 270, 90);
    p.AddArc(x + w - 2 * r, y + h - 2 * r, 2 * r, 2 * r, 0, 90);
    p.AddArc(x, y + h - 2 * r, 2 * r, 2 * r, 90, 90);
    p.CloseFigure();
}
static Color Al(Color c, float k) {
    return Color((BYTE)std::clamp((int)(c.GetA() * k), 0, 255), c.GetR(),
                 c.GetG(), c.GetB());
}
static float Scale() {
    return H / 1080.f;
}

// The brightness of the backdrop is averaged over the whole screen: when it is
// bright, every icon and text turns dark.
static bool g_inTile;
static bool BgBright(float x, float y, float w, float h) {
    if (g_inTile && S.tileClear <= 25)
        return false;
    if (g_torch)
        return true;
    if (!S.adaptive || g_lum.empty() || W < 1 || H < 1)
        return false;
    int x0 = std::clamp((int)((x + g_xoff) * g_lumW / W), 0, g_lumW - 1);
    int y0 = std::clamp((int)((y + g_yoff) * g_lumH / H), 0, g_lumH - 1);
    int x1 = std::clamp((int)((x + g_xoff + w) * g_lumW / W), x0, g_lumW - 1);
    int y1 = std::clamp((int)((y + g_yoff + h) * g_lumH / H), y0, g_lumH - 1);
    unsigned long long sum = 0, n = 0;
    for (int j = y0; j <= y1; j++)
        for (int i = x0; i <= x1; i++, n++)
            sum += g_lum[(size_t)j * g_lumW + i];
    return sum > n * 128;
}
// white-ish ink becomes near-black on a bright background (alpha is kept)
static Color AutoInk(Color c, bool bright) {
    if (!bright || c.GetR() < 200 || c.GetG() < 200 || c.GetB() < 200)
        return c;
    return Color(c.GetA(), 28, 30, 38);
}

static FontFamily* FamilyFor(int role) {
    static FontFamily *fa = nullptr, *fb = nullptr;
    static std::wstring na, nb;
    bool light = role == R_LIGHT;
    FontFamily*& p = light ? fb : fa;
    std::wstring& nm = light ? nb : na;
    const std::wstring& want = light ? g_fnLight : g_fnText;
    if (!p || nm != want) {
        delete p;
        p = new FontFamily(want.c_str());
        nm = want;
    }
    return p;
}
static void Txt(Graphics& g,
                const std::wstring& s,
                int role,
                float px,
                int style,
                Color c,
                float x,
                float y,
                float w,
                float h,
                StringAlignment ha = StringAlignmentNear,
                StringAlignment va = StringAlignmentCenter,
                bool wrap = false) {
    if (role == R_BOLD)
        style |= FontStyleBold;
    FontFamily& ff = *FamilyFor(role);
    Font f(&ff, px, style, UnitPixel);
    StringFormat sf;
    sf.SetAlignment(ha);
    sf.SetLineAlignment(va);
    sf.SetTrimming(StringTrimmingEllipsisCharacter);
    if (!wrap)
        sf.SetFormatFlags(StringFormatFlagsNoWrap);
    SolidBrush b(c);
    g.DrawString(s.c_str(), -1, &f, RectF(x, y, w, h), &sf, &b);
}
static float TextW(Graphics& g, const std::wstring& s, int role, float px) {
    FontFamily& ff = *FamilyFor(role);
    Font f(&ff, px, role == R_BOLD ? FontStyleBold : FontStyleRegular,
           UnitPixel);
    RectF bb;
    g.MeasureString(s.c_str(), -1, &f, PointF(0, 0), &bb);
    return bb.Width;
}
// like Txt, but shrinks the font (down to 60%) so the text fits the box
static void FitTxt(Graphics& g,
                   const std::wstring& s,
                   int role,
                   float px,
                   Color c,
                   float x,
                   float y,
                   float w,
                   float h,
                   StringAlignment ha = StringAlignmentNear,
                   StringAlignment va = StringAlignmentCenter) {
    float tw = TextW(g, s, role, px);
    if (tw > w && w > 1)
        px = max(px * w / tw, px * 0.6f);
    Txt(g, s, role, px, FontStyleRegular, c, x, y, w, h, ha, va);
}
static RECT RectOf(float x, float y, float w, float h) {
    return RECT{(LONG)x, (LONG)y, (LONG)(x + w), (LONG)(y + h)};
}
static void AddHit(float x,
                   float y,
                   float w,
                   float h,
                   int type,
                   int idx,
                   int sub = 0,
                   int pos = 0) {
    if (g_noHits)
        return;
    g_hits.push_back({RectOf(x, y + g_yoff, w, h), type, idx, sub, pos});
}

// ---------------------------------------------------------------- sprite
// caches Glass panes and icons are rendered once into premultiplied-alpha
// bitmaps and then simply blitted.
static std::map<std::tuple<int, int, int, ARGB, int, int>,
                                      Bitmap*> g_glassCache;
static std::map<std::tuple<std::wstring, int, ARGB, bool>,
                                      Bitmap*> g_iconCache;
static float g_cacheSc;
static std::vector<uint32_t>
    g_ref;  // lightly blurred, tinted desktop copy (1/4 size) used for
            // refraction and the see-through interior
static int g_refW, g_refH;

static std::vector<uint32_t> g_rawFull;
static void ClearGlass() {
    for (auto& kv : g_glassCache)
        delete kv.second;
    g_glassCache.clear();
}
static void ClearCaches() {
    ClearGlass();
    for (auto& kv : g_iconCache)
        delete kv.second;
    g_iconCache.clear();
    delete g_thumbSpr;
    g_thumbSpr = nullptr;
    g_thumbSprD = 0;
    delete g_mediaGrad;
    g_mediaGrad = nullptr;
}
static void DrawSprite(Graphics& g, Bitmap* s, int x, int y, float op) {
    INT sw = (INT)s->GetWidth(), sh = (INT)s->GetHeight();
    Rect d(x, y, sw, sh);
    if (op >= 0.99f) {
        g.DrawImage(s, d, 0, 0, sw, sh, UnitPixel);
    } else {
        ColorMatrix cm = {{{1, 0, 0, 0, 0},
                           {0, 1, 0, 0, 0},
                           {0, 0, 1, 0, 0},
                           {0, 0, 0, op, 0},
                           {0, 0, 0, 0, 1}}};
        ImageAttributes ia;
        ia.SetColorMatrix(&cm);
        g.DrawImage(s, d, 0, 0, sw, sh, UnitPixel, &ia);
    }
}

// bilinear sample of one colour channel (shift 16 = R, 8 = G, 0 = B) of the
// refraction source
static float RefCh(float gx, float gy, int shift) {
    float fx = gx * g_refW / (float)W - 0.5f,
          fy = gy * g_refH / (float)H - 0.5f;
    int x0 = (int)floorf(fx), y0 = (int)floorf(fy);
    float tx = fx - x0, ty = fy - y0;
    auto px = [&](int x, int y) {
        x = std::clamp(x, 0, g_refW - 1);
        y = std::clamp(y, 0, g_refH - 1);
        return (float)((g_ref[(size_t)y * g_refW + x] >> shift) & 255);
    };
    float a = px(x0, y0) * (1 - tx) + px(x0 + 1, y0) * tx;
    float b = px(x0, y0 + 1) * (1 - tx) + px(x0 + 1, y0 + 1) * tx;
    return a * (1 - ty) + b * ty;
}

// Surface slope of a circular glass bevel at normalised distance t from the rim
// (t = 0 at the rim, 1 where the flat top begins). Steep at the edge, flat in
// the middle.
static float BevelSlope(float t) {
    float cl = std::clamp(t, 0.001f, 0.999f);
    float u = 1.f - cl;
    return u / sqrtf(1.f - u * u);
}

// A see-through glass pane: soft shadow, a refracting rim, a lightly frosted
// see-through interior (a window onto the less blurred desktop), optional tint,
// soft top highlight, bottom glow and a rim that is bright top-left /
// bottom-right.
// Refraction: SDF of the rounded rectangle -> outward normal (the SDF gradient)
// -> slope(t) of the bevel -> Snell's law (n1 sin a1 = n2 sin a2, glass
// IOR 1.5) gives the offset -> the desktop copy is sampled at the pixel
// displaced inwards, once per colour channel with slightly different IORs
// (chromatic aberration). sx, sy are the screen position of the pane: the
// sprite is cached per position, so a pane that moves (dragging, panel
// switching) is re-refracted against the background at its new place.
static Bitmap* GlassSprite(int w,
                           int h,
                           float r,
                           Color accent,
                           int pad,
                           int sx,
                           int sy,
                           bool flat = false) {
    bool refract = !flat && S.refr > 0 && !g_ref.empty();
    if (!refract)
        sx = sy = flat ? -100000 : 0;
    else {  // refraction is sampled on a coarse position grid so scrolling /
            // dragging can reuse cached sprites
        sx -= ((sx % 16) + 16) % 16;
        sy -= ((sy % 16) + 16) % 16;
    }
    auto key =
        std::make_tuple(w, h, (int)lroundf(r * 4), accent.GetValue(), sx, sy);
    auto it = g_glassCache.find(key);
    if (it != g_glassCache.end())
        return it->second;
    float sc = Scale();
    Bitmap* bmp = new Bitmap(w + 2 * pad, h + 2 * pad, PixelFormat32bppPARGB);
    {
        Graphics g(bmp);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.Clear(Color(0, 0, 0, 0));
        float P = (float)pad;
        GraphicsPath p;
        RRPath(p, P, P, (float)w, (float)h, r);
        // shadow (light and tight; strength is a setting)
        if (S.shadow > 0) {
            BYTE sa = (BYTE)std::clamp((int)lroundf(S.shadow * 1.2f), 1, 40);
            for (int i = 0; i < 4; i++) {
                float e = (i + 1) * 2.4f * sc;
                SolidBrush sb(Color(sa, 0, 0, 0));
                GraphicsPath q;
                RRPath(q, P - e, P - e + 4 * sc, w + 2 * e, h + 2 * e, r + e);
                g.FillPath(&sb, &q);
            }
        }
        // hollow out the interior so the glass stays transparent
        g.SetCompositingMode(CompositingModeSourceCopy);
        SolidBrush clr(Color(0, 0, 0, 0));
        g.FillPath(&clr, &p);
        g.SetCompositingMode(CompositingModeSourceOver);
        // Snell's-law refraction of the desktop copy near the rim + see-through
        // frosted interior
        if (refract && w > 8 && h > 8) {
            float bevel = min(min((float)w, (float)h) * 0.30f, 36.f * sc);
            float strength = S.refr / 6.f;  // 6 = physical default
            const float IOR = 1.5f,
                        DISP = 0.03f;  // glass index, per-channel dispersion
            const float k0 = (1.f - 1.f / IOR) * 0.5f;
            const float IA = 0.40f;  // opacity of the see-through interior (the
                                     // desktop behind shows through)
            Bitmap rb(w, h, PixelFormat32bppPARGB);
            BitmapData bd;
            Rect rc(0, 0, w, h);
            if (rb.LockBits(&rc, ImageLockModeWrite, PixelFormat32bppPARGB,
                            &bd) == Ok) {
                float hw = w * 0.5f, hh = h * 0.5f;
                for (int j = 0; j < h; j++) {
                    BYTE* row = (BYTE*)bd.Scan0 + (size_t)j * bd.Stride;
                    for (int i = 0; i < w; i++) {
                        BYTE* px = row + i * 4;
                        px[0] = px[1] = px[2] = px[3] = 0;
                        // signed distance function of the rounded rectangle
                        float ppx = i + 0.5f - hw, ppy = j + 0.5f - hh;
                        float qx = fabsf(ppx) - (hw - r),
                              qy = fabsf(ppy) - (hh - r);
                        float mq = max(qx, qy);
                        if (mq < r - bevel) {
                            // flat top of the glass: a lightly frosted window
                            // onto the (less blurred) desktop behind it
                            int rx = std::clamp(
                                (int)(((float)(sx + i)) * g_refW / (float)W), 0,
                                g_refW - 1);
                            int ry = std::clamp(
                                (int)(((float)(sy + j)) * g_refH / (float)H), 0,
                                g_refH - 1);
                            uint32_t v = g_ref[(size_t)ry * g_refW + rx];
                            float lb =
                                min(255.f, (float)(v & 255) * 1.10f + 5.f);
                            float lg = min(
                                255.f, (float)((v >> 8) & 255) * 1.10f + 5.f);
                            float lr = min(
                                255.f, (float)((v >> 16) & 255) * 1.10f + 5.f);
                            px[0] = (BYTE)(lb * IA);
                            px[1] = (BYTE)(lg * IA);
                            px[2] = (BYTE)(lr * IA);
                            px[3] = (BYTE)(IA * 255.f);
                            continue;
                        }
                        float ox = max(qx, 0.f), oy = max(qy, 0.f);
                        float len = sqrtf(ox * ox + oy * oy);
                        float d = -(len + min(mq, 0.f) -
                                    r);  // distance to the rim, positive inside
                        if (d <= -0.5f)
                            continue;
                        // outward normal = gradient of the SDF
                        float nx, ny;
                        if (len > 0.0001f) {
                            nx = (ppx < 0 ? -1.f : 1.f) * ox / len;
                            ny = (ppy < 0 ? -1.f : 1.f) * oy / len;
                        } else if (qx > qy) {
                            nx = ppx < 0 ? -1.f : 1.f;
                            ny = 0;
                        } else {
                            nx = 0;
                            ny = ppy < 0 ? -1.f : 1.f;
                        }
                        float t = std::clamp(d / bevel, 0.f, 1.f);
                        float rd = BevelSlope(t) * k0 * bevel *
                                   strength;  // refraction offset in pixels
                        rd = min(rd, bevel * 1.1f);
                        float cov = std::clamp(d + 0.5f, 0.f, 1.f);
                        float a =
                            (IA + (0.72f - IA) * powf(1.f - t, 0.8f)) * cov;
                        float gx = (float)(sx + i) + 0.5f,
                              gy = (float)(sy + j) + 0.5f;
                        // three passes with slightly different IORs: R bends
                        // most, B least
                        float rr = RefCh(gx - nx * rd * (1.f + DISP),
                                         gy - ny * rd * (1.f + DISP), 16);
                        float gg = RefCh(gx - nx * rd, gy - ny * rd, 8);
                        float bb = RefCh(gx - nx * rd * (1.f - DISP),
                                         gy - ny * rd * (1.f - DISP), 0);
                        float it1 = 1.f - t;
                        float glow = 14.f * it1 * it1 * it1;
                        rr = std::clamp(rr * 1.10f + 5.f + glow, 0.f, 255.f);
                        gg = std::clamp(gg * 1.10f + 5.f + glow, 0.f, 255.f);
                        bb = std::clamp(bb * 1.10f + 5.f + glow, 0.f, 255.f);
                        px[0] = (BYTE)(bb * a);
                        px[1] = (BYTE)(gg * a);
                        px[2] = (BYTE)(rr * a);
                        px[3] = (BYTE)(a * 255.f);
                    }
                }
                rb.UnlockBits(&bd);
                g.DrawImage(&rb, Rect(pad, pad, w, h), 0, 0, w, h, UnitPixel);
            }
        }
        // tint
        bool tinted = accent.GetA() > 0 && (accent.GetValue() & 0xFFFFFF) != 0;
        if (accent.GetA() > 0) {
            SolidBrush ab(accent);
            g.FillPath(&ab, &p);
        }
        // body
        LinearGradientBrush lb(RectF(P, P - 1, (float)w, h + 2.f),
                               Color(tinted ? 52 : 10, 255, 255, 255),
                               Color(tinted ? 10 : 2, 255, 255, 255),
                               LinearGradientModeVertical);
        g.FillPath(&lb, &p);
        // soft highlights: plain rectangles that fade to nothing, clipped to
        // the pane
        float in = 2.5f * sc;
        if (h > 12 && w > 12) {
            GraphicsPath clip;
            RRPath(clip, P + in, P + in, w - 2 * in, h - 2 * in,
                   max(0.f, r - in));
            g.SetClip(&clip);
            RectF top(P + in, P + in, w - 2 * in, h * 0.5f);
            LinearGradientBrush hb(top, Color(36, 255, 255, 255),
                                   Color(0, 255, 255, 255),
                                   LinearGradientModeVertical);
            g.FillRectangle(&hb, top);
            float ly = P + h * 0.64f, lh = P + h - in - ly;
            if (lh > 2) {
                RectF bot(P + in, ly, w - 2 * in, lh);
                LinearGradientBrush gb(bot, Color(0, 255, 255, 255),
                                       Color(14, 255, 255, 255),
                                       LinearGradientModeVertical);
                g.FillRectangle(&gb, bot);
            }
            g.ResetClip();
        }
        // rim light
        LinearGradientBrush rb2(PointF(P, P), PointF(P + w, P + h),
                                Color(0, 0, 0, 0), Color(0, 0, 0, 0));
        Color cols[3] = {Color(235, 255, 255, 255), Color(50, 255, 255, 255),
                         Color(160, 255, 255, 255)};
        REAL pos[3] = {0.f, 0.5f, 1.f};
        rb2.SetInterpolationColors(cols, pos, 3);
        Pen rim(&rb2, max(1.2f, 1.6f * sc));
        g.DrawPath(&rim, &p);
        GraphicsPath inner;
        float i2 = 2.4f * sc;
        RRPath(inner, P + i2, P + i2, w - 2 * i2, h - 2 * i2, max(0.f, r - i2));
        Pen ip(Color(14, 255, 255, 255), max(1.f, 1.1f * sc));
        g.DrawPath(&ip, &inner);
    }
    g_glassCache[key] = bmp;
    return bmp;
}
// ---- hover spotlight: every glass pane that is drawn is remembered so its
// edge can light up
struct Pane {
    float x, y, w, h, r;
};
static std::vector<Pane> g_panes;
static size_t g_headerPanes;
static POINT g_hover = {-10000, -10000};

static void Glass(Graphics& g,
                  float x,
                  float y,
                  float w,
                  float h,
                  float r,
                  float op,
                  Color accent,
                  bool flat = false) {
    if (w < 2 || h < 2)
        return;
    if (!g_noHits)
        g_panes.push_back({x + g_xoff, y + g_yoff, w, h, r});
    if (S.darkUI && accent.GetA() == 0)
        accent = Color(170, 0, 0, 0);
    float sc = Scale();
    if (g_cacheDirty || fabsf(sc - g_cacheSc) > 0.001f) {
        ClearCaches();
        g_cacheSc = sc;
        g_cacheDirty = false;
    }
    if (g_glassCache.size() > 450)
        ClearGlass();  // positions change while dragging, keep the cache
                       // bounded
    int pad = (int)(30 * sc);
    int iw = (int)lroundf(w), ih = (int)lroundf(h), ix = (int)lroundf(x),
        iy = (int)lroundf(y);
    // the graphics object carries the horizontal page offset; refraction needs
    // the real screen position
    Bitmap* s = GlassSprite(iw, ih, r, accent, pad, ix + (int)lroundf(g_xoff),
                            iy + (int)lroundf(g_yoff), flat);
    if (g_inTile && S.tileClear < 75) {
        int fa = static_cast<int>(235.0f * (75 - S.tileClear) / 75.0f * op);
        SolidBrush solid(S.darkUI ? Color((BYTE)fa, 0, 0, 0)
                                  : Color((BYTE)fa, 58, 60, 72));
        GraphicsPath back;
        RRPath(back, (float)ix, (float)iy, (float)iw, (float)ih, r);
        g.FillPath(&solid, &back);
    }
    if (g_inTile && S.tileClear > 75 && accent.GetA() == 0)
        op *= 1.f - (S.tileClear - 75) / 35.f;
    DrawSprite(g, s, ix - pad, iy - pad, op);
}
// album art / app icon cut into a circle
static void DrawCircleImage(Graphics& g, float x, float y, float d, float op) {
    if (!g_thumbImg)
        return;
    int di = max(8, (int)lroundf(d));
    if (!g_thumbSpr || g_thumbSprD != di) {
        delete g_thumbSpr;
        g_thumbSpr = new Bitmap(di, di, PixelFormat32bppPARGB);
        Graphics gg(g_thumbSpr);
        gg.SetSmoothingMode(SmoothingModeAntiAlias);
        gg.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        gg.SetPixelOffsetMode(PixelOffsetModeHalf);
        gg.Clear(Color(0, 0, 0, 0));
        if (g_thumbArt) {  // album art: round
            TextureBrush tb(g_thumbImg, WrapModeTileFlipXY);
            tb.ScaleTransform(di / 256.f, di / 256.f);
            gg.FillEllipse(&tb, 0.f, 0.f, (REAL)di, (REAL)di);
        } else {  // app icon: shown as it is, no circle crop and no ring
            ImageAttributes ia;
            ia.SetWrapMode(WrapModeTileFlipXY);
            gg.DrawImage(g_thumbImg, Rect(0, 0, di, di), 0, 0, 256, 256,
                         UnitPixel, &ia);
        }
        g_thumbSprD = di;
    }
    DrawSprite(g, g_thumbSpr, (int)lroundf(x), (int)lroundf(y), op);
}
// Soft gradient of the album art / video thumbnail / app colour: strong at the
// top of the tile and fading out towards the bottom. The picture is shrunk to a
// tiny bitmap and scaled back up, which blurs it into smooth colour fields, and
// it is darkened slightly so white text stays readable on top.
static Bitmap* MediaGradient(int w, int h, float r) {
    if (w < 8 || h < 8 || !g_thumbImg)
        return nullptr;
    if (g_mediaGrad && g_mgW == w && g_mgH == h && g_mgVer == g_thumbVer)
        return g_mediaGrad;
    delete g_mediaGrad;
    g_mediaGrad = nullptr;
    Bitmap* b = new Bitmap(w, h, PixelFormat32bppPARGB);
    {
        Graphics g(b);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.Clear(Color(0, 0, 0, 0));
        GraphicsPath p;
        RRPath(p, 0.f, 0.f, (float)w, (float)h, max(0.f, r));
        g.SetClip(&p);
        if (g_thumbArt) {
            Bitmap tiny(24, 24, PixelFormat32bppPARGB);
            {
                Graphics tg(&tiny);
                tg.SetInterpolationMode(InterpolationModeHighQualityBilinear);
                tg.DrawImage(g_thumbImg, Rect(0, 0, 24, 24), 0, 0, 256, 256,
                             UnitPixel);
            }
            ImageAttributes ia;
            ia.SetWrapMode(WrapModeTileFlipXY);
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            g.SetPixelOffsetMode(PixelOffsetModeHalf);
            float s = (float)max(w, h);
            g.DrawImage(&tiny, RectF((w - s) / 2.f, 0.f, s, s), 0.f, 0.f, 24.f,
                        24.f, UnitPixel, &ia);
        } else {
            SolidBrush sb(g_thumbAvg);
            g.FillRectangle(&sb, 0, 0, w, h);
        }
    }
    BitmapData bd;
    Rect rc(0, 0, w, h);
    if (b->LockBits(&rc, ImageLockModeRead | ImageLockModeWrite,
                    PixelFormat32bppPARGB, &bd) == Ok) {
        for (int yy = 0; yy < h; yy++) {
            float t = (float)yy / (float)h;
            float k = powf(std::clamp(1.f - t / 0.95f, 0.f, 1.f), 1.3f) *
                      0.95f;  // 0.95 at the top, 0 at 95 % of the height
            BYTE* row = (BYTE*)bd.Scan0 + (size_t)yy * bd.Stride;
            for (int xx = 0; xx < w; xx++) {
                BYTE* px = row + xx * 4;
                px[0] = (BYTE)(px[0] * k * 0.88f);
                px[1] = (BYTE)(px[1] * k * 0.88f);
                px[2] = (BYTE)(px[2] * k * 0.88f);
                px[3] = (BYTE)(px[3] * k);
            }
        }
        b->UnlockBits(&bd);
    }
    g_mediaGrad = b;
    g_mgW = w;
    g_mgH = h;
    g_mgVer = g_thumbVer;
    return b;
}

// ---------------------------------------------------------------- soft, curvy
// vector icons All icons are drawn on a -1..1 grid. Round caps / joins
// everywhere, and filled shapes are also stroked with a round-joined pen (width
// sw) so every corner is softened.
static void DrawIconRaw(Graphics& g,
                        const std::wstring& id,
                        float cx,
                        float cy,
                        float px,
                        Color c,
                        bool on) {
    GraphicsContainer ct = g.BeginContainer();
    g.TranslateTransform(cx, cy);
    float s = px * 0.56f;
    g.ScaleTransform(s, s);
    Pen pen(c, 0.2f);
    pen.SetStartCap(LineCapRound);
    pen.SetEndCap(LineCapRound);
    pen.SetLineJoin(LineJoinRound);
    SolidBrush br(c);
    auto dot = [&](float x, float y, float r) {
        g.FillEllipse(&br, x - r, y - r, 2 * r, 2 * r);
    };
    auto line = [&](float x1, float y1, float x2, float y2) {
        g.DrawLine(&pen, x1, y1, x2, y2);
    };
    auto fillStroke = [&](GraphicsPath& p, float sw = 0.2f) {
        g.FillPath(&br, &p);
        Pen sp(c, sw);
        sp.SetLineJoin(LineJoinRound);
        g.DrawPath(&sp, &p);
    };

    if (id == L"wifi") {
        for (int i = 0; i < 3; i++) {
            float r = 0.5f + i * 0.42f;
            g.DrawArc(&pen, -r, 0.55f - r, 2 * r, 2 * r, 230.f, 80.f);
        }
        dot(0, 0.55f, 0.18f);
    } else if (id == L"ethernet") {
        GraphicsPath p;
        RRPath(p, -0.8f, -0.85f, 1.6f, 1.05f, 0.4f);
        g.DrawPath(&pen, &p);
        line(0, 0.2f, 0, 0.55f);
        line(-0.8f, 0.55f, 0.8f, 0.55f);
        line(-0.8f, 0.55f, -0.8f, 0.85f);
        line(0.8f, 0.55f, 0.8f, 0.85f);
    } else if (id == L"bluetooth") {
        PointF pts[] = {{-0.55f, -0.42f}, {0.5f, 0.45f},  {0.02f, 0.92f},
                        {0.02f, -0.92f},  {0.5f, -0.45f}, {-0.55f, 0.42f}};
        g.DrawLines(&pen, pts, 6);
    } else if (id == L"airplane") {
        // slim airliner silhouette pointing to the upper right
        g.RotateTransform(45.f);
        g.ScaleTransform(0.92f, 0.92f);
        PointF pts[] = {{0.f, -1.0f},    {0.12f, -0.9f},   {0.14f, -0.22f},
                        {0.98f, 0.34f},  {0.98f, 0.54f},   {0.14f, 0.26f},
                        {0.12f, 0.62f},  {0.42f, 0.84f},   {0.42f, 0.98f},
                        {0.f, 0.86f},    {-0.42f, 0.98f},  {-0.42f, 0.84f},
                        {-0.12f, 0.62f}, {-0.14f, 0.26f},  {-0.98f, 0.54f},
                        {-0.98f, 0.34f}, {-0.14f, -0.22f}, {-0.12f, -0.9f}};
        GraphicsPath p;
        p.AddPolygon(pts, 18);
        fillStroke(p, 0.12f);
    } else if (id == L"netspeed") {
        line(-0.42f, 0.8f, -0.42f, -0.8f);
        PointF u[] = {{-0.82f, -0.4f}, {-0.42f, -0.82f}, {-0.02f, -0.4f}};
        g.DrawLines(&pen, u, 3);
        line(0.42f, -0.8f, 0.42f, 0.8f);
        PointF d[] = {{0.02f, 0.4f}, {0.42f, 0.82f}, {0.82f, 0.4f}};
        g.DrawLines(&pen, d, 3);
    } else if (id == L"volume" || id == L"mutespk") {
        PointF pts[] = {{-0.95f, -0.3f}, {-0.5f, -0.3f}, {0.05f, -0.8f},
                        {0.05f, 0.8f},   {-0.5f, 0.3f},  {-0.95f, 0.3f}};
        GraphicsPath p;
        p.AddPolygon(pts, 6);
        fillStroke(p);
        if (id == L"volume") {
            g.DrawArc(&pen, -0.4f, -0.5f, 1.0f, 1.0f, -50.f, 100.f);
            g.DrawArc(&pen, -0.8f, -0.9f, 1.8f, 1.8f, -45.f, 90.f);
        } else {
            line(0.45f, -0.32f, 1.0f, 0.32f);
            line(1.0f, -0.32f, 0.45f, 0.32f);
        }
    } else if (id == L"headset") {
        // headband with two filled ear cups (sound plays through headphones / a
        // headset on the aux jack)
        g.DrawArc(&pen, -0.82f, -0.95f, 1.64f, 1.64f, 180.f, 180.f);
        GraphicsPath l;
        RRPath(l, -1.0f, -0.05f, 0.44f, 0.86f, 0.22f);
        GraphicsPath r;
        RRPath(r, 0.56f, -0.05f, 0.44f, 0.86f, 0.22f);
        fillStroke(l);
        fillStroke(r);
    } else if (id == L"brightness") {
        dot(0, 0, 0.4f);
        for (int i = 0; i < 8; i++) {
            float a = i * 0.785398f;
            line(cosf(a) * 0.68f, sinf(a) * 0.68f, cosf(a) * 0.95f,
                 sinf(a) * 0.95f);
        }
    } else if (id == L"mic") {
        GraphicsPath p;
        RRPath(p, -0.3f, -0.95f, 0.6f, 1.2f, 0.3f);
        g.FillPath(&br, &p);
        g.DrawArc(&pen, -0.62f, -0.45f, 1.24f, 1.1f, 0.f, 180.f);
        line(0, 0.65f, 0, 0.95f);
        if (on)
            line(-0.8f, -0.8f, 0.8f, 0.9f);
    } else if (id == L"dnd") {
        const float R1 = 0.9f, R2 = 0.78f, d = 0.5f;
        float x = (d * d + R1 * R1 - R2 * R2) / (2 * d),
              y = sqrtf(R1 * R1 - x * x);
        float a1 = atan2f(y, x) * 57.29578f, a2 = atan2f(y, x - d) * 57.29578f;
        g.RotateTransform(-30.f);
        GraphicsPath p;
        p.AddArc(-R1, -R1, 2 * R1, 2 * R1, a1, 360 - 2 * a1);
        p.AddArc(d - R2, -R2, 2 * R2, 2 * R2, 360 - a2, 2 * a2 - 360);
        p.CloseFigure();
        fillStroke(p);
    } else if (id == L"flashlight") {
        PointF hd[] = {
            {-0.6f, -0.95f}, {0.6f, -0.95f}, {0.38f, -0.3f}, {-0.38f, -0.3f}};
        GraphicsPath h;
        h.AddPolygon(hd, 4);
        fillStroke(h);
        GraphicsPath b;
        RRPath(b, -0.38f, -0.2f, 0.76f, 1.15f, 0.3f);
        GraphicsPath hole;
        RRPath(hole, -0.1f, 0.05f, 0.2f, 0.4f, 0.1f);
        b.AddPath(&hole, FALSE);
        g.FillPath(&br, &b);
    } else if (id == L"hotspot") {
        dot(0, 0, 0.22f);
        g.DrawArc(&pen, -0.55f, -0.55f, 1.1f, 1.1f, -40.f, 80.f);
        g.DrawArc(&pen, -0.55f, -0.55f, 1.1f, 1.1f, 140.f, 80.f);
        g.DrawArc(&pen, -1.0f, -1.0f, 2.0f, 2.0f, -40.f, 80.f);
        g.DrawArc(&pen, -1.0f, -1.0f, 2.0f, 2.0f, 140.f, 80.f);
    } else if (id == L"captions") {
        GraphicsPath p;
        RRPath(p, -0.95f, -0.7f, 1.9f, 1.4f, 0.55f);
        g.DrawPath(&pen, &p);
        line(-0.5f, -0.12f, -0.05f, -0.12f);
        line(0.15f, -0.12f, 0.5f, -0.12f);
        line(-0.5f, 0.28f, 0.0f, 0.28f);
        line(0.2f, 0.28f, 0.5f, 0.28f);
    } else if (id == L"voicetyping") {
        GraphicsPath p;
        RRPath(p, -0.3f, -0.95f, 0.6f, 1.2f, 0.3f);
        g.FillPath(&br, &p);
        g.DrawArc(&pen, -0.62f, -0.45f, 1.24f, 1.1f, 0.f, 180.f);
        line(0, 0.65f, 0, 0.95f);
    } else if (id == L"phonelink") {
        PointF mon[] = {{0.08f, 0.36f},
                        {-0.94f, 0.36f},
                        {-0.94f, -0.76f},
                        {0.82f, -0.76f},
                        {0.82f, -0.38f}};
        g.DrawLines(&pen, mon, 5);
        line(-0.42f, 0.36f, -0.42f, 0.8f);
        line(-0.7f, 0.82f, -0.08f, 0.82f);
        GraphicsPath p;
        RRPath(p, 0.3f, -0.08f, 0.68f, 1.04f, 0.2f);
        g.DrawPath(&pen, &p);
        dot(0.64f, 0.68f, 0.09f);
    } else if (id == L"settings") {
        // gear: 8 rounded teeth around a body with a round hole
        const int T = 8;
        PointF pts[T * 4];
        const float ri = 0.64f, ro = 0.84f, d1 = 0.30f, d2 = 0.17f;
        for (int i = 0; i < T; i++) {
            float a = i * 6.2831853f / T;
            pts[i * 4 + 0] = PointF(cosf(a - d1) * ri, sinf(a - d1) * ri);
            pts[i * 4 + 1] = PointF(cosf(a - d2) * ro, sinf(a - d2) * ro);
            pts[i * 4 + 2] = PointF(cosf(a + d2) * ro, sinf(a + d2) * ro);
            pts[i * 4 + 3] = PointF(cosf(a + d1) * ri, sinf(a + d1) * ri);
        }
        GraphicsPath p;
        p.AddPolygon(pts, T * 4);
        p.AddEllipse(-0.33f, -0.33f, 0.66f, 0.66f);
        fillStroke(p, 0.14f);
    } else if (id == L"clipboard") {
        GraphicsPath p;
        RRPath(p, -0.7f, -0.8f, 1.4f, 1.75f, 0.42f);
        g.DrawPath(&pen, &p);
        GraphicsPath cl;
        RRPath(cl, -0.36f, -1.0f, 0.72f, 0.42f, 0.2f);
        g.FillPath(&br, &cl);
        line(-0.35f, 0.05f, 0.35f, 0.05f);
        line(-0.35f, 0.45f, 0.15f, 0.45f);
    } else if (id == L"nearby") {
        line(-0.65f, 0, 0.6f, -0.65f);
        line(-0.65f, 0, 0.6f, 0.65f);
        dot(-0.65f, 0, 0.3f);
        dot(0.6f, -0.65f, 0.3f);
        dot(0.6f, 0.65f, 0.3f);
    } else if (id == L"calculator") {
        GraphicsPath p;
        RRPath(p, -0.72f, -0.95f, 1.44f, 1.9f, 0.4f);
        g.DrawPath(&pen, &p);
        GraphicsPath sc;
        RRPath(sc, -0.44f, -0.68f, 0.88f, 0.34f, 0.17f);
        g.FillPath(&br, &sc);
        dot(-0.3f, 0.1f, 0.13f);
        dot(0.3f, 0.1f, 0.13f);
        dot(-0.3f, 0.55f, 0.13f);
        dot(0.3f, 0.55f, 0.13f);
    } else if (id == L"gamemode") {
        // game controller: outlined body, d-pad on the left, two buttons on the
        // right
        GraphicsPath p;
        RRPath(p, -1.0f, -0.62f, 2.0f, 1.24f, 0.62f);
        g.DrawPath(&pen, &p);
        line(-0.62f, 0.f, -0.28f, 0.f);
        line(-0.45f, -0.17f, -0.45f, 0.17f);  // d-pad
        dot(0.3f, -0.12f, 0.11f);
        dot(0.52f, 0.14f, 0.11f);  // buttons
    } else if (id == L"camera") {
        // camera: filled body with a viewfinder bump, a ring-shaped lens and a
        // flash dot
        GraphicsPath bump;
        RRPath(bump, -0.45f, -0.84f, 0.9f, 0.56f, 0.24f);
        fillStroke(bump, 0.1f);
        GraphicsPath body;
        RRPath(body, -0.98f, -0.46f, 1.96f, 1.42f, 0.42f);
        body.AddEllipse(-0.46f, -0.17f, 0.92f, 0.92f);  // lens opening
        fillStroke(body, 0.1f);
        dot(0.f, 0.29f, 0.25f);    // lens centre
        dot(0.7f, -0.14f, 0.07f);  // flash
    } else if (id == L"power") {
        PointF pts[] = {{0.2f, -1.0f}, {-0.6f, 0.1f},  {-0.05f, 0.1f},
                        {-0.2f, 1.0f}, {0.6f, -0.15f}, {0.05f, -0.15f}};
        GraphicsPath p;
        p.AddPolygon(pts, 6);
        fillStroke(p);
    } else if (id == L"shutdown") {
        // power symbol: an open ring with a bar through the gap
        g.DrawArc(&pen, -0.78f, -0.68f, 1.56f, 1.56f, -50.f, 280.f);
        line(0, -0.98f, 0, -0.08f);
    } else if (id == L"restart") {
        // circular arrow
        g.DrawArc(&pen, -0.78f, -0.78f, 1.56f, 1.56f, -40.f, 290.f);
        const float endA = 250.f * 0.0174533f;
        float ex = cosf(endA) * 0.78f, ey = sinf(endA) * 0.78f;
        float tx = -sinf(endA),
              ty = cosf(endA);  // direction of travel at the end of the arc
        float tipx = ex + tx * 0.16f, tipy = ey + ty * 0.16f;
        for (int sgn = -1; sgn <= 1; sgn += 2) {
            float a = sgn * 0.75f;
            float bx = tx * cosf(a) - ty * sinf(a),
                  by = tx * sinf(a) + ty * cosf(a);
            line(tipx, tipy, tipx - bx * 0.42f, tipy - by * 0.42f);
        }
    } else if (id == L"sleep") {
        // "zZ"
        PointF big[] = {
            {-0.92f, -0.05f}, {-0.1f, -0.05f}, {-0.92f, 0.85f}, {-0.1f, 0.85f}};
        g.DrawLines(&pen, big, 4);
        PointF small[] = {
            {0.2f, -0.9f}, {0.8f, -0.9f}, {0.2f, -0.28f}, {0.8f, -0.28f}};
        g.DrawLines(&pen, small, 4);
    } else if (id == L"cast") {
        GraphicsPath p;
        RRPath(p, -0.95f, -0.85f, 1.9f, 1.25f, 0.45f);
        g.DrawPath(&pen, &p);
        line(0, 0.4f, 0, 0.8f);
        line(-0.45f, 0.85f, 0.45f, 0.85f);
    } else if (id == L"nightlight") {
        // half sun on the horizon
        line(-0.95f, 0.5f, 0.95f, 0.5f);
        g.DrawArc(&pen, -0.5f, 0.0f, 1.0f, 1.0f, 180.f, 180.f);
        for (int i = 0; i < 3; i++) {
            float a = (-135.f + i * 45.f) * 0.0174533f;
            line(cosf(a) * 0.72f, 0.5f + sinf(a) * 0.72f, cosf(a) * 0.98f,
                 0.5f + sinf(a) * 0.98f);
        }
        line(-0.55f, 0.85f, 0.55f, 0.85f);
    } else if (id == L"darkmode") {
        g.DrawEllipse(&pen, -0.8f, -0.8f, 1.6f, 1.6f);
        g.FillPie(&br, -0.8f, -0.8f, 1.6f, 1.6f, -90.f, 180.f);
    } else if (id == L"snip") {
        PointF a[] = {{-0.9f, -0.35f}, {-0.9f, -0.9f}, {-0.35f, -0.9f}};
        PointF b[] = {{0.35f, -0.9f}, {0.9f, -0.9f}, {0.9f, -0.35f}};
        PointF d[] = {{0.9f, 0.35f}, {0.9f, 0.9f}, {0.35f, 0.9f}};
        PointF e[] = {{-0.35f, 0.9f}, {-0.9f, 0.9f}, {-0.9f, 0.35f}};
        g.DrawLines(&pen, a, 3);
        g.DrawLines(&pen, b, 3);
        g.DrawLines(&pen, d, 3);
        g.DrawLines(&pen, e, 3);
        dot(0, 0, 0.16f);
    } else if (id == L"lock") {
        GraphicsPath p;
        RRPath(p, -0.75f, -0.1f, 1.5f, 1.1f, 0.4f);
        p.AddEllipse(-0.13f, 0.28f, 0.26f, 0.26f);
        g.FillPath(&br, &p);
        g.DrawArc(&pen, -0.45f, -0.95f, 0.9f, 0.9f, 180.f, 180.f);
        line(-0.45f, -0.5f, -0.45f, -0.1f);
        line(0.45f, -0.5f, 0.45f, -0.1f);
    } else if (id == L"prev" || id == L"next") {
        if (id == L"next")
            g.ScaleTransform(-1.f, 1.f);
        GraphicsPath bar;
        RRPath(bar, -0.92f, -0.75f, 0.24f, 1.5f, 0.12f);
        g.FillPath(&br, &bar);
        PointF tri[] = {{0.85f, -0.8f}, {-0.5f, 0.f}, {0.85f, 0.8f}};
        GraphicsPath p;
        p.AddPolygon(tri, 3);
        fillStroke(p);
    } else if (id == L"play") {
        PointF tri[] = {{-0.6f, -0.85f}, {0.85f, 0.f}, {-0.6f, 0.85f}};
        GraphicsPath p;
        p.AddPolygon(tri, 3);
        fillStroke(p);
    } else if (id == L"pause") {
        GraphicsPath a;
        RRPath(a, -0.62f, -0.8f, 0.46f, 1.6f, 0.22f);
        GraphicsPath b;
        RRPath(b, 0.16f, -0.8f, 0.46f, 1.6f, 0.22f);
        g.FillPath(&br, &a);
        g.FillPath(&br, &b);
    } else if (id == L"note") {
        dot(-0.38f, 0.62f, 0.3f);
        dot(0.5f, 0.42f, 0.3f);
        line(-0.1f, 0.62f, -0.1f, -0.7f);
        line(0.78f, 0.42f, 0.78f, -0.9f);
        line(-0.1f, -0.7f, 0.78f, -0.9f);
    } else if (id == L"bell") {
        g.DrawArc(&pen, -0.55f, -0.8f, 1.1f, 1.1f, 180.f, 180.f);
        line(-0.55f, -0.25f, -0.62f, 0.45f);
        line(0.55f, -0.25f, 0.62f, 0.45f);
        line(-0.82f, 0.48f, 0.82f, 0.48f);
        dot(0.f, 0.82f, 0.17f);
    } else if (id == L"x") {
        line(-0.6f, -0.6f, 0.6f, 0.6f);
        line(0.6f, -0.6f, -0.6f, 0.6f);
    } else if (id == L"resize") {
        g.RotateTransform(45.f);  // diagonal double arrow
        line(-0.8f, 0, 0.8f, 0);
        PointF l[] = {{-0.4f, -0.4f}, {-0.8f, 0}, {-0.4f, 0.4f}};
        PointF r[] = {{0.4f, -0.4f}, {0.8f, 0}, {0.4f, 0.4f}};
        g.DrawLines(&pen, l, 3);
        g.DrawLines(&pen, r, 3);
    } else if (id == L"ungroup") {
        const float o = 0.12f, sz = 0.62f;
        GraphicsPath a;
        RRPath(a, -0.95f, -0.95f, sz + o, sz + o, 0.28f);
        GraphicsPath b;
        RRPath(b, 0.95f - sz - o, -0.95f, sz + o, sz + o, 0.28f);
        GraphicsPath d;
        RRPath(d, -0.95f, 0.95f - sz - o, sz + o, sz + o, 0.28f);
        GraphicsPath e;
        RRPath(e, 0.95f - sz - o, 0.95f - sz - o, sz + o, sz + o, 0.28f);
        g.FillPath(&br, &a);
        g.FillPath(&br, &b);
        g.FillPath(&br, &d);
        g.FillPath(&br, &e);
    } else if (id == L"pencil") {
        PointF pts[] = {{-0.8f, 0.8f},
                        {-0.7f, 0.35f},
                        {0.4f, -0.75f},
                        {0.8f, -0.35f},
                        {-0.35f, 0.75f}};
        GraphicsPath p;
        p.AddPolygon(pts, 5);
        fillStroke(p);
    } else if (id == L"more") {
        dot(0, -0.62f, 0.19f);
        dot(0, 0, 0.19f);
        dot(0, 0.62f, 0.19f);
    } else {
        g.DrawEllipse(&pen, -0.7f, -0.7f, 1.4f, 1.4f);
    }
    g.EndContainer(ct);
}
static void DrawIcon(Graphics& g,
                     const std::wstring& id,
                     float cx,
                     float cy,
                     float px,
                     Color c,
                     bool on = false,
                     float k = 1.f) {
    if (c.GetA() == 0)
        return;
    int pxi = max(6, (int)lroundf(px));
    int D = (int)(pxi * 1.5f) + 6;
    auto key = std::make_tuple(id, pxi, c.GetValue(), on);
    Bitmap* b;
    auto it = g_iconCache.find(key);
    if (it != g_iconCache.end())
        b = it->second;
    else {
        // supersampled: the icon is drawn 4x larger and then filtered down,
        // which removes the stair-steps of thin lines, arcs and diagonal edges
        const int SS = 4;
        b = new Bitmap(D, D, PixelFormat32bppPARGB);
        Bitmap big(D * SS, D * SS, PixelFormat32bppPARGB);
        {
            Graphics bg(&big);
            bg.SetSmoothingMode(SmoothingModeHighQuality);
            bg.SetPixelOffsetMode(PixelOffsetModeHighQuality);
            bg.Clear(Color(0, 0, 0, 0));
            DrawIconRaw(bg, id, D * SS / 2.f, D * SS / 2.f, (float)pxi * SS, c,
                        on);
        }
        {
            Graphics gg(b);
            gg.SetCompositingMode(CompositingModeSourceCopy);
            gg.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            gg.SetPixelOffsetMode(PixelOffsetModeHighQuality);
            gg.Clear(Color(0, 0, 0, 0));
            ImageAttributes ia;
            ia.SetWrapMode(WrapModeTileFlipXY);
            gg.DrawImage(&big, Rect(0, 0, D, D), 0, 0, D * SS, D * SS,
                         UnitPixel, &ia);
        }
        g_iconCache[key] = b;
    }
    if (fabsf(k - 1.f) < 0.01f)
        DrawSprite(g, b, (int)lroundf(cx) - D / 2, (int)lroundf(cy) - D / 2,
                   1.f);
    else {
        InterpolationMode im = g.GetInterpolationMode();
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        float d = D * k;
        g.DrawImage(b, RectF(cx - d / 2, cy - d / 2, d, d), 0.f, 0.f, (REAL)D,
                    (REAL)D, UnitPixel);
        g.SetInterpolationMode(im);
    }
}
// border in colour c, filled part in fill (green)
static void DrawBattery(Graphics& g,
                        float cx,
                        float cy,
                        float px,
                        int pct,
                        Color c,
                        Color fill) {
    GraphicsContainer ct = g.BeginContainer();
    g.TranslateTransform(cx, cy);
    float s = px * 0.6f;
    g.ScaleTransform(s, s);
    Pen pen(c, 0.14f);
    pen.SetLineJoin(LineJoinRound);
    SolidBrush br(c);
    SolidBrush fb(fill);
    GraphicsPath body;
    RRPath(body, -0.95f, -0.45f, 1.75f, 0.9f, 0.4f);
    g.DrawPath(&pen, &body);
    GraphicsPath nub;
    RRPath(nub, 0.88f, -0.16f, 0.14f, 0.32f, 0.06f);
    g.FillPath(&br, &nub);
    float fw = 1.45f * std::clamp(pct, 0, 100) / 100.f;
    if (fw > 0.05f) {
        GraphicsPath f;
        RRPath(f, -0.82f, -0.32f, fw, 0.64f, 0.28f);
        g.FillPath(&fb, &f);
    }
    g.EndContainer(ct);
}

// ---------------------------------------------------------------- layout
struct Placed {
    int idx, c, r;
};
static void Pack(int cols, std::vector<Placed>& out, int& rows) {
    std::vector<std::vector<char>> occ;
    rows = 0;
    for (int i = 0; i < (int)g_items.size(); i++) {
        if (!S.netSpeed && g_items[i].id == L"netspeed")
            continue;  // network speed switched off
        int w = min(g_items[i].w, cols), h = g_items[i].h;
        for (int r = 0;; r++) {
            if ((int)occ.size() < r + h)
                occ.resize(r + h, std::vector<char>(cols, 0));
            bool placed = false;
            for (int c = 0; c + w <= cols && !placed; c++) {
                bool fit = true;
                for (int dy = 0; dy < h && fit; dy++)
                    for (int dx = 0; dx < w; dx++)
                        if (occ[r + dy][c + dx]) {
                            fit = false;
                            break;
                        }
                if (!fit)
                    continue;
                for (int dy = 0; dy < h; dy++)
                    for (int dx = 0; dx < w; dx++)
                        occ[r + dy][c + dx] = 1;
                out.push_back({i, c, r});
                rows = max(rows, r + h);
                placed = true;
            }
            if (placed)
                break;
        }
    }
}
// shared geometry of the (centered, size-capped) tile grid
static void GridGeom(float sc, int& rows, float& cell, float& gx) {
    std::vector<Placed> pl;
    Pack(S.cols, pl, rows);
    rows = max(rows, 4);
    float HH = 204 * sc, footer = g_edit ? 190 * sc : 60 * sc, margin = 60 * sc;
    cell = floorf(min(min((W - 2 * margin) / S.cols, (H - HH - footer) / rows),
                      S.tile * sc));
    gx = (W - cell * S.cols) / 2;
}

// drag state
static bool g_down, g_moved, g_longFired;
static POINT g_start, g_cur;
static Hit g_pressHit;
static int g_dragIdx = -1;
static int g_dragMember = -1;  // position inside the dragged group, or -1 when
                               // a whole item is dragged
static int g_sliderVal;
static bool g_resizing;
static int g_resIdx, g_resX0, g_resY0;

static float TileRadius(float w, float h) {
    return min(w, h) * S.radius / 100.f;
}
static float ModuleRadius(
    float w,
    float h) {  // groups / media: rounded square, pill when it is wide
    return (h * 1.6f > w) ? min(w, h) * S.radius * 0.6f / 100.f
                          : min(w, h) * S.radius / 100.f;
}

static void Reorder(int from, int toIdx) {
    if (from == toIdx || from < 0 || toIdx < 0)
        return;
    Item it = g_items[from];
    g_items.erase(g_items.begin() + from);
    g_items.insert(g_items.begin() + toIdx, it);
    SaveLayout();
}

// ---- drag & drop resolution: reorder, group, ungroup, move to any slot inside
// a group kind: 1 reorder, 2 join a group (pos = wanted slot or -1), 3 leave
// the group before item, 4 leave the group after its own place, 5 move inside
// the own group to slot pos (swaps with the tile that sits there)
struct Drop {
    int kind = 0, item = -1, pos = -1;
    RECT r = {};
};
static RECT TileRectOf(int idx) {
    for (auto& h : g_hits)
        if (h.type == HIT_TILE && h.idx == idx)
            return h.r;
    return RECT{};
}
// geometry of the slot grid of a group (identical to DrawGroup)
static void GroupGeom(const Item& it,
                      const RECT& r,
                      int& cols,
                      int& rows,
                      float& x0,
                      float& y0,
                      float& cw,
                      float& ch) {
    GroupDims((int)it.m.size(), cols, rows);
    float w = (float)(r.right - r.left), h = (float)(r.bottom - r.top);
    float pad = min(w, h) * 0.05f;
    x0 = r.left + pad;
    y0 = r.top + pad;
    cw = (w - 2 * pad) / (float)cols;
    ch = (h - 2 * pad) / (float)rows;
}
// slot under the point (clamped to the grid, so every point inside the group
// belongs to some slot)
static int SlotAt(const Item& it, const RECT& r, POINT p) {
    int cols, rows;
    float x0, y0, cw, ch;
    GroupGeom(it, r, cols, rows, x0, y0, cw, ch);
    if (cw < 1.f || ch < 1.f)
        return -1;
    int c = std::clamp((int)floorf((p.x - x0) / cw), 0, cols - 1);
    int rr = std::clamp((int)floorf((p.y - y0) / ch), 0, rows - 1);
    return rr * cols + c;
}
static RECT SlotRectOf(const Item& it, const RECT& r, int slot) {
    int cols, rows;
    float x0, y0, cw, ch;
    GroupGeom(it, r, cols, rows, x0, y0, cw, ch);
    int c = slot % cols, rr = slot / cols;
    return RectOf(x0 + c * cw, y0 + rr * ch, cw, ch);
}
static Drop ResolveDrop(POINT p) {
    Drop d;
    if (g_dragIdx < 0 || g_dragIdx >= (int)g_items.size())
        return d;
    bool srcMember = g_dragMember >= 0;
    bool sOk = true;
    if (!srcMember) {
        const Item& s = g_items[g_dragIdx];
        sOk = !IsGrp(s) && CanGroup(FindDef(s.id));
    }
    for (int k = (int)g_hits.size() - 1; k >= 0; k--) {
        const Hit& h = g_hits[k];
        if ((h.type != HIT_TILE && h.type != HIT_GMEMBER) || !PtInRect(&h.r, p))
            continue;
        if (h.idx < 0 || h.idx >= (int)g_items.size())
            continue;
        const Item& t = g_items[h.idx];
        if (h.idx == g_dragIdx) {
            if (!srcMember || !IsGrp(t))
                continue;
            // hovering the own group: the tile goes to the slot under the
            // pointer (empty slots included)
            RECT gr = TileRectOf(h.idx);
            int slot = SlotAt(t, gr, p);
            if (slot < 0 ||
                (g_dragMember < (int)t.s.size() && t.s[g_dragMember] == slot))
                return d;
            d.kind = 5;
            d.item = h.idx;
            d.pos = slot;
            d.r = SlotRectOf(t, gr, slot);
            return d;
        }
        if (h.type ==
            HIT_GMEMBER) {  // a member of another group: join that group
            d.item = h.idx;
            d.r = TileRectOf(h.idx);
            d.kind = sOk ? 2 : 1;
            return d;
        }
        bool tOk = IsGrp(t) || CanGroup(FindDef(t.id));
        d.item = h.idx;
        d.r = h.r;
        if (IsGrp(t) &&
            sOk) {  // an empty slot of another group: take exactly that slot
            int slot = SlotAt(t, h.r, p);
            if (slot >= 0 && !SlotTaken(t, slot)) {
                d.kind = 2;
                d.pos = slot;
                d.r = SlotRectOf(t, h.r, slot);
                return d;
            }
        }
        float cx = (h.r.left + h.r.right) / 2.f,
              cy = (h.r.top + h.r.bottom) / 2.f;
        float rw = (float)(h.r.right - h.r.left),
              rh = (float)(h.r.bottom - h.r.top);
        bool center =
            fabsf(p.x - cx) < rw * 0.3f && fabsf(p.y - cy) < rh * 0.3f;
        if (tOk && sOk && center)
            d.kind = 2;
        else
            d.kind = srcMember ? 3 : 1;
        return d;
    }
    if (srcMember)
        d.kind = 4;
    return d;
}
static void ApplyDrop(const Drop& d) {
    if (g_dragIdx < 0 || g_dragIdx >= (int)g_items.size())
        return;
    int from = g_dragIdx;
    std::wstring tgtId = (d.item >= 0 && d.item < (int)g_items.size())
                             ? g_items[d.item].id
                             : L"";
    if (g_dragMember >= 0) {
        Item& G = g_items[from];
        if (g_dragMember >= (int)G.m.size() || d.kind == 0)
            return;
        FixSlots(G);
        if (d.kind == 5) {  // free placement inside the group: empty slot =
                            // move, occupied slot = swap
            if (d.item != from || d.pos < 0)
                return;
            int me = g_dragMember, other = -1;
            for (int i = 0; i < (int)G.m.size(); i++)
                if (i != me && G.s[i] == d.pos)
                    other = i;
            if (other >= 0)
                std::swap(G.s[me], G.s[other]);
            else
                G.s[me] = d.pos;
            SaveLayout();
            return;
        }
        std::wstring gid = G.id;
        std::wstring mid = G.m[g_dragMember];
        GroupRemoveAt(G, g_dragMember);
        int ti = FindItem(tgtId);
        if (d.kind == 2 && ti >= 0) {
            if (IsGrp(g_items[ti]))
                GroupAdd(g_items[ti], mid, d.pos);
            else
                g_items[ti] = MakeGroup(g_items[ti].id, mid);
        } else if (d.kind == 3 && ti >= 0) {
            g_items.insert(g_items.begin() + ti, Item{mid, 1, 1});
        } else {
            int gi = FindItem(gid);
            g_items.insert(
                g_items.begin() + (gi < 0 ? (int)g_items.size() : gi + 1),
                Item{mid, 1, 1});
        }
        NormalizeGroup(gid);
        SaveLayout();
        return;
    }
    Item src = g_items[from];
    if (d.kind == 1) {
        if (d.item >= 0)
            Reorder(from, d.item);
        return;
    }
    if (d.kind == 2) {
        int ti = FindItem(tgtId);
        if (ti < 0 || ti == from)
            return;
        if (IsGrp(g_items[ti]))
            GroupAdd(g_items[ti], src.id, d.pos);
        else
            g_items[ti] = MakeGroup(g_items[ti].id, src.id);
        int si = FindItem(src.id);
        if (si >= 0)
            g_items.erase(g_items.begin() + si);
        SaveLayout();
    }
}

// Volume / brightness slider. Click the icon: mute (volume) or automatic
// brightness (brightness). Press and hold the tile for 1.5 s, then drag to
// change the value.
static void DrawSlider(Graphics& g,
                       int idx,
                       float x,
                       float y,
                       float w,
                       float h,
                       bool ghost) {
    const Item& it = g_items[idx];
    float op = ghost ? 0.4f : 1.f;
    bool dragging = g_sliderDrag && g_slIdx == idx;
    int v = dragging ? g_sliderVal : St(it.id.c_str(), -1);
    if (!dragging && it.id == L"volume" && St(L"mute") && v >= 0)
        v = 0;
    float vd = SliderDisp(it.id, v);
    bool showPct =
        dragging || SliderBusy(it.id);  // the percent is only visible while the
                                        // level is being adjusted
    bool vert = h >= w;
    float r = TileRadius(w, h);
    Glass(g, x, y, w, h, r, op, Color(0, 0, 0, 0));
    GraphicsPath p;
    RRPath(p, x, y, w, h, r);
    std::wstring icon = it.id;
    if (it.id == L"volume") {
        if (St(L"mute") || v == 0)
            icon = L"mutespk";
        else {  // follows the output device: speakers (speaker), Bluetooth, or
                // a headset on the aux jack
            int dk = St(L"audiodev");
            if (dk == 1)
                icon = L"bluetooth";
            else if (dk == 2)
                icon = L"headset";
        }
    }
    if (vd > 0.2f) {
        GraphicsContainer c = g.BeginContainer();
        g.SetClip(&p);
        RectF fr =
            vert ? RectF(x, y + h * (1 - vd / 100.f), w, h * vd / 100.f + 1)
                 : RectF(x, y, w * vd / 100.f, h);
        if (fr.Width > 0 && fr.Height > 0) {
            LinearGradientBrush fb(
                fr,
                S.darkUI ? Color((BYTE)(238 * op), 72, 72, 80)
                         : Color((BYTE)(238 * op), 255, 255, 255),
                S.darkUI ? Color((BYTE)(205 * op), 52, 52, 60)
                         : Color((BYTE)(205 * op), 255, 246, 236),
                vert ? LinearGradientModeVertical
                     : LinearGradientModeHorizontal);
            g.FillRectangle(&fb, fr);
        }
        g.EndContainer(c);
    }
    bool bright = BgBright(x, y, w, h);
    float ic = min(w, h) * 0.34f;
    float ix = vert ? x + w / 2 : x + min(w, h) * 0.5f;
    float iy = vert ? y + h - w * 0.5f : y + h / 2;
    bool inFill =
        !S.darkUI && v >= 0 &&
        (vert ? (h * vd / 100.f) > w * 0.8f : (w * vd / 100.f) > h * 0.8f);
    Color icc = inFill ? Color(255, 52, 42, 52)
                       : AutoInk(Color(255, 255, 255, 255), bright);
    if (it.id == L"volume")
        icc = Color(255, 10, 132, 255);  // blue
    if (it.id == L"brightness")
        icc = (inFill || bright) ? Color(255, 230, 138, 0)
                                 : Color(255, 255, 214, 10);  // yellow sun
    DrawIcon(g, icon, ix, iy, ic, icc, false, IconAnimK(it.id));
    if (it.id == L"brightness" &&
        St(L"autobright"))  // small "A" = automatic brightness is on
        Txt(g, L"A", R_BOLD, ic * 0.55f, FontStyleRegular, icc, ix + ic * 0.5f,
            iy - ic * 1.0f, ic * 0.7f, ic * 0.7f, StringAlignmentCenter);
    if (!ghost)
        AddHit(ix - ic * 0.8f, iy - ic * 0.8f, ic * 1.6f, ic * 1.6f, HIT_SLICON,
               idx);
    if (v >= 0) {
        std::wstring t =
            showPct ? std::to_wstring((int)lroundf(vd)) + L"%" : std::wstring();
        bool topCovered = !S.darkUI && vert && vd > 86.f;
        Color pc = topCovered ? Color(235, 52, 42, 52)
                              : AutoInk(Color(225, 255, 255, 255), bright);
        if (vert)
            Txt(g, t, R_BOLD, w * 0.2f, FontStyleRegular, pc, x, y + h * 0.04f,
                w, w * 0.4f, StringAlignmentCenter);
        else
            Txt(g, t, R_BOLD, h * 0.28f, FontStyleRegular, pc, x, y,
                w - h * 0.35f, h, StringAlignmentFar);
    } else {
        Txt(g, L"N/A", R_TXT, min(w, h) * 0.2f, FontStyleRegular,
            AutoInk(Color(170, 255, 255, 255), bright), x, y + h * 0.04f, w,
            w * 0.4f, StringAlignmentCenter);
    }
}

static std::wstring IconFor(const std::wstring& id, bool on) {
    if (id == L"mute")
        return on ? L"mutespk" : L"volume";
    return id;
}

// round glass button, with its label underneath when tile names are switched on
// (iOS style)
static void DrawBubble(Graphics& g,
                       const std::wstring& id,
                       const std::wstring& icon,
                       const std::wstring& name,
                       float x,
                       float y,
                       float w,
                       float h,
                       bool on,
                       bool ghost) {
    Look lk = OnLook(id);
    bool lit = on;
    float op = ghost ? 0.4f : 1.f;
    Color acc = lit ? lk.fill : Color(0, 0, 0, 0);
    float bs = S.names ? min(w, h * 0.78f) * 0.92f : min(w, h) * 0.92f;
    float bx = x + (w - bs) / 2,
          by = S.names ? y + h * 0.02f : y + (h - bs) / 2;
    Color ink =
        lit ? lk.ink
            : AutoInk(Color(255, 255, 255, 255), BgBright(bx, by, bs, bs));
    if (ghost)
        ink = Al(ink, 0.5f);
    Glass(g, bx, by, bs, bs, bs * S.radius / 100.f, op, acc);
    DrawIcon(g, icon, bx + bs / 2, by + bs / 2, bs * 0.46f, ink, on,
             IconAnimK(id));
    if (!S.names)
        return;
    float ly = by + bs + h * 0.02f;
    Color base = lit ? Color(255, 255, 255, 255)
                     : AutoInk(Color(205, 255, 255, 255),
                               BgBright(x, ly, w, y + h - ly));
    Color lc = ghost ? Al(base, 0.5f) : base;
    FitTxt(g, name, lit ? R_BOLD : R_TXT, min(w, h) * 0.125f, lc, x - 4, ly,
           w + 8, y + h - ly, StringAlignmentCenter, StringAlignmentNear);
}

static void DrawWide(Graphics& g,
                     const std::wstring& id,
                     const std::wstring& icon,
                     const std::wstring& name,
                     const std::wstring& line2,
                     float x,
                     float y,
                     float w,
                     float h,
                     bool on,
                     bool ghost) {
    Look lk = OnLook(id);
    bool lit = on;
    float op = ghost ? 0.4f : 1.f;
    Color acc = lit ? lk.fill : Color(0, 0, 0, 0);
    bool bright = !lit && BgBright(x, y, w, h);
    Color ink = lit ? lk.ink : AutoInk(Color(255, 255, 255, 255), bright);
    Color sub =
        lit ? Al(lk.ink, 0.8f) : AutoInk(Color(205, 255, 255, 255), bright);
    if (ghost) {
        ink = Al(ink, 0.5f);
        sub = Al(sub, 0.5f);
    }
    Glass(g, x, y, w, h, TileRadius(w, h), op, acc);
    DrawIcon(g, icon, x + h * 0.5f, y + h / 2, h * 0.32f, ink, on,
             IconAnimK(id));
    if (S.names) {
        FitTxt(g, name, R_BOLD, h * 0.18f, ink, x + h * 0.86f, y + h * 0.14f,
               w - h * 1.0f, h * 0.42f);
        if (!line2.empty())
            FitTxt(g, line2, R_TXT, h * 0.15f, sub, x + h * 0.86f,
                   y + h * 0.52f, w - h * 1.0f, h * 0.34f);
    } else if (!line2.empty()) {  // names off: only the status text, centred
                                  // next to the icon
        FitTxt(g, line2, R_BOLD, h * 0.19f, ink, x + h * 0.86f, y, w - h * 1.0f,
               h);
    }
}

// grouped module: one glass container with several round buttons inside
// (members can be dragged around / out). A member that is being dragged is not
// drawn at its old place (its hit area stays, so the slot is still a drop
// target); only the floating copy under the pointer is visible.
static void DrawGroup(Graphics& g,
                      int idx,
                      float x,
                      float y,
                      float w,
                      float h,
                      bool ghost) {
    const Item& it = g_items[idx];
    int n = (int)it.m.size();
    if (n < 1)
        return;
    float op = ghost ? 0.4f : 1.f;
    Glass(g, x, y, w, h, ModuleRadius(w, h), op, Color(0, 0, 0, 0));
    float pad = min(w, h) * 0.05f;
    int cols, rows;
    GroupDims(n, cols, rows);
    float cw = (w - 2 * pad) / (float)cols, ch = (h - 2 * pad) / (float)rows;
    for (int i = 0; i < n; i++) {
        const Def* md = FindDef(it.m[i]);
        if (!md)
            continue;
        int sl = i < (int)it.s.size()
                     ? it.s[i]
                     : i;  // slot of this member inside the group grid
        if (sl < 0 || sl >= cols * rows)
            sl = i;
        int mc = sl % cols,
            mr = sl / cols;  // column / row of the member (kept as ints: no
                             // integer division inside a float expression)
        float mx = x + pad + (float)mc * cw, my = y + pad + (float)mr * ch;
        bool on = IsOn(md);
        bool gh = ghost || (g_moved && g_dragIdx == idx && g_dragMember == i);
        if (!gh)
            DrawBubble(g, md->id, IconFor(md->id, on), md->name, mx, my, cw, ch,
                       on, false);  // no ghost copy of the dragged tile
        AddHit(mx, my, cw, ch, HIT_GMEMBER, idx, (int)(md - DEFS), i);
        // Wi-Fi: when the slot(s) to the right of the Wi-Fi button are empty,
        // show the network name there (like iQOO)
        if (!gh && !wcscmp(md->id, L"wifi")) {
            int nfree = 0;
            for (int s2 = sl + 1; s2 < (mr + 1) * cols; s2++) {
                if (SlotTaken(it, s2))
                    break;
                nfree++;
            }
            if (nfree > 0) {
                float bsz =
                    S.names ? min(cw, ch * 0.78f) * 0.92f : min(cw, ch) * 0.92f;
                float cyc = S.names ? my + ch * 0.02f + bsz / 2 : my + ch / 2;
                float tx = mx + cw + bsz * 0.02f, tw = cw * nfree - bsz * 0.1f;
                std::wstring wn = WifiName();
                std::wstring l1 =
                    (on && !wn.empty()) ? wn : std::wstring(L"Wi-Fi");
                std::wstring l2 =
                    on ? (wn.empty() ? std::wstring(L"Not connected")
                                     : std::wstring(L"Connected"))
                       : std::wstring(L"Off");
                bool br = BgBright(tx, my, tw, ch);
                Color c1 = AutoInk(Color(255, 255, 255, 255), br);
                Color c2 = AutoInk(Color(190, 255, 255, 255), br);
                FitTxt(g, l1, R_BOLD, bsz * 0.21f, c1, tx, cyc - bsz * 0.32f,
                       tw, bsz * 0.32f, StringAlignmentNear,
                       StringAlignmentFar);
                FitTxt(g, l2, R_TXT, bsz * 0.16f, c2, tx, cyc + bsz * 0.02f, tw,
                       bsz * 0.26f, StringAlignmentNear, StringAlignmentNear);
                AddHit(tx, my, tw, ch, HIT_WIFITXT, idx, (int)(md - DEFS), i);
            }
        }
    }
}

// now playing module
static void DrawMedia(Graphics& g,
                      float x,
                      float y,
                      float w,
                      float h,
                      bool ghost) {
    float op = ghost ? 0.4f : 1.f;
    float rad = ModuleRadius(w, h);
    Glass(g, x, y, w, h, rad, op, Color(0, 0, 0, 0));
    bool has = g_media.has && !g_media.title.empty();
    // gradient of the album art / thumbnail (or the colour of the app icon)
    // from the top of the tile
    bool grad = false;
    if (has && g_thumbImg) {
        float in = 2.f * Scale();
        int gw = (int)lroundf(w - 2 * in), gh = (int)lroundf(h - 2 * in);
        if (Bitmap* gs = MediaGradient(gw, gh, rad - in)) {
            DrawSprite(g, gs, (int)lroundf(x + in), (int)lroundf(y + in), op);
            grad = true;
        }
    }
    bool bright =
        grad ? false
             : BgBright(x, y, w,
                        h);  // the gradient is dark enough for white text
    float gk = ghost ? 0.5f : 1.f;
    float pad = w * 0.075f, d = h * 0.30f;
    float tx = x + pad, ty = y + pad;
    if (has && g_thumbImg)
        DrawCircleImage(g, tx, ty, d, op);
    else {
        Glass(g, tx, ty, d, d, d / 2, op, Color(0, 0, 0, 0));
        DrawIcon(g, L"note", tx + d / 2, ty + d / 2, d * 0.42f,
                 Al(AutoInk(Color(255, 255, 255, 255), bright), gk));
    }
    std::wstring title = has ? g_media.title : L"Not playing";
    Color tc = Al(AutoInk(Color(255, 255, 255, 255), bright), gk);
    Color sc2 = Al(AutoInk(Color(190, 255, 255, 255), bright), gk);
    float ty2 = ty + d + h * 0.03f;
    FitTxt(g, title, R_BOLD, h * 0.085f, tc, x + pad, ty2, w - 2 * pad,
           h * 0.11f);
    if (has && !g_media.artist.empty())
        FitTxt(g, g_media.artist, R_TXT, h * 0.07f, sc2, x + pad,
               ty2 + h * 0.105f, w - 2 * pad, h * 0.09f);
    float cy = y + h - pad - h * 0.13f, is = h * 0.12f;
    Color cc =
        Al(AutoInk(Color(255, 255, 255, 255), bright),
           gk);  // the controls keep their full colour when nothing is playing
    // the icon only shows "pause" while something is really playing; with no
    // session it is always "play"
    bool playingNow = has && g_media.playing;
    DrawIcon(g, L"prev", x + w * 0.2f, cy, is, cc);
    DrawIcon(g, playingNow ? L"pause" : L"play", x + w * 0.5f, cy, is * 1.2f,
             cc);
    DrawIcon(g, L"next", x + w * 0.8f, cy, is, cc);
    float hs = is * 1.3f;
    AddHit(x + w * 0.2f - hs, cy - hs, 2 * hs, 2 * hs, HIT_MPREV, 0);
    AddHit(x + w * 0.5f - hs, cy - hs, 2 * hs, 2 * hs, HIT_MPLAY, 0);
    AddHit(x + w * 0.8f - hs, cy - hs, 2 * hs, 2 * hs, HIT_MNEXT, 0);
}

static void
DrawTile(Graphics& g, int idx, float x, float y, float w, float h, bool ghost) {
    const Item& it = g_items[idx];
    if (IsGrp(it)) {
        DrawGroup(g, idx, x, y, w, h, ghost);
        return;
    }
    const Def* d = FindDef(it.id);
    if (!d)
        return;
    if (d->kind == K_SLIDER) {
        DrawSlider(g, idx, x, y, w, h, ghost);
        return;
    }
    if (d->kind == K_MEDIA) {
        DrawMedia(g, x, y, w, h, ghost);
        return;
    }
    bool on = IsOn(d);
    std::wstring name = d->name, line2, icon = it.id;
    if (it.id == L"wifi") {
        std::wstring wn = WifiName();
        line2 = on ? (wn.empty() ? L"Not connected" : wn)
                   : L"Off";  // the name of the connected network
    } else if (it.id == L"netspeed") {
        name = g_netLabel;
        line2 = L"\u2193 " + Rate(g_rx) + L"   \u2191 " + Rate(g_tx);
        icon = g_netType == 6 ? L"ethernet" : L"netspeed";
    } else if (it.id == L"dnd")
        line2 = on ? L"On" : L"Off";
    else
        icon = IconFor(it.id, on);
    if (w > h * 1.4f)
        DrawWide(g, it.id, icon, name, line2, x, y, w, h, on, ghost);
    else
        DrawBubble(g, it.id, icon, name, x, y, w, h, on, ghost);
}

static void Header(Graphics& g, float sc) {
    int rows0;
    float cell0, gx0;
    GridGeom(sc, rows0, cell0, gx0);
    (void)rows0;
    (void)cell0;
    float m = max(40 * sc, gx0);
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t tm[32];
    if (S.h24)
        swprintf(tm, 32, L"%02d:%02d", t.wHour, t.wMinute);
    else
        swprintf(tm, 32, L"%d:%02d", t.wHour % 12 == 0 ? 12 : t.wHour % 12,
                 t.wMinute);
    bool brL = BgBright(m, 14 * sc, 900 * sc, 150 * sc);
    Color white = AutoInk(Color(255, 255, 255, 255), brL);
    Color white190 = AutoInk(Color(190, 255, 255, 255), brL);
    Color white230 = AutoInk(Color(230, 255, 255, 255), brL);
    Txt(g, tm, R_BOLD, 96 * sc, FontStyleRegular, white, m, 14 * sc, 340 * sc,
        120 * sc);
    wchar_t d1[64], d2[64];
    GetDateFormatW(LOCALE_USER_DEFAULT, 0, &t, L"MMM d", d1, 64);
    GetDateFormatW(LOCALE_USER_DEFAULT, 0, &t, L"dddd", d2, 64);
    float tw = TextW(g, tm, R_BOLD, 96 * sc) - 10 * sc;
    Txt(g, d1, R_BOLD, 30 * sc, FontStyleRegular, white, m + tw + 14 * sc,
        38 * sc, 260 * sc, 40 * sc);
    Txt(g, d2, R_TXT, 24 * sc, FontStyleRegular, white190, m + tw + 14 * sc,
        76 * sc, 260 * sc, 36 * sc);
    // network row: the connected Wi-Fi network name (or Ethernet) plus the
    // speed
    float nameW = TextW(g, g_netLabel, R_TXT, 22 * sc) + 12 * sc;
    std::wstring data =
        S.netSpeed ? L"\u2193 " + Rate(g_rx) + L"  \u2191 " + Rate(g_tx)
                   : std::wstring(L"Data usage");
    DrawIcon(g, g_netType == 6 ? L"ethernet" : L"wifi", m + 14 * sc, 138 * sc,
             22 * sc, white230);
    Txt(g, g_netLabel, R_TXT, 22 * sc, FontStyleRegular, white230, m + 40 * sc,
        122 * sc, nameW, 32 * sc);
    Txt(g, data, R_TXT, 22 * sc, FontStyleRegular, white230,
        m + 60 * sc + nameW, 122 * sc, 420 * sc, 32 * sc);
    AddHit(m, 122 * sc, 40 * sc + nameW, 32 * sc, HIT_NETNAME, 0);
    AddHit(m + 60 * sc + nameW, 122 * sc, 320 * sc, 32 * sc, HIT_NETDATA, 0);
    {  // background apps: green pill with an app-grid icon, count and arrow
        std::wstring n = std::to_wstring(g_bgApps.size());
        float nw = TextW(g, n, R_BOLD, 24 * sc);
        float px = m, py = 158 * sc, ph = 36 * sc, pw = nw + 68 * sc;
        GraphicsPath pill;
        RRPath(pill, px, py, pw, ph, ph / 2);
        SolidBrush green(Color(255, 112, 217, 141));
        g.FillPath(&green, &pill);
        SolidBrush ink(Color(255, 255, 255, 255));
        float ix = px + 13 * sc, iy = py + 10 * sc, s = 7 * sc, st = 9 * sc;
        const float sq[3][2] = {{0, 0}, {0, 1}, {1, 1}};
        for (auto& q : sq) {
            GraphicsPath box;
            RRPath(box, ix + q[0] * st, iy + q[1] * st, s, s, 1.8f * sc);
            g.FillPath(&ink, &box);
        }
        float dx = ix + st + s / 2, dy = iy + s / 2, d = 5 * sc;
        PointF diamond[4] = {PointF(dx, dy - d), PointF(dx + d, dy),
                             PointF(dx, dy + d), PointF(dx - d, dy)};
        g.FillPolygon(&ink, diamond, 4);
        Txt(g, n, R_BOLD, 24 * sc, FontStyleRegular,
            Color(255, 255, 255, 255), px + 38 * sc, py, nw + 6 * sc, ph);
        Pen arrow(Color(255, 255, 255, 255), 2.4f * sc);
        arrow.SetStartCap(LineCapRound);
        arrow.SetEndCap(LineCapRound);
        float ax = px + 46 * sc + nw, ay = py + ph / 2;
        g.DrawLine(&arrow, ax, ay - 6 * sc, ax + 6 * sc, ay);
        g.DrawLine(&arrow, ax + 6 * sc, ay, ax, ay + 6 * sc);
        AddHit(px, py, pw, ph, HIT_BGAPPS, 0);
    }
    // the edit (pencil) button only belongs to the control center: it fades
    // while the panels switch
    float pa = 1.f;
    if (g_swActive) {
        float p = std::clamp(g_swOff / (float)max(1, W), 0.f, 1.f);
        pa = g_mode == 1 ? 1.f - p : p;
    } else
        pa = g_mode == 1 ? 0.f : 1.f;
    // buttons
    float bs = 56 * sc, gap = 14 * sc, bx = W - m - bs, by = 34 * sc;
    struct B {
        const wchar_t* ic;
        int type;
        bool act;
    } bt[3] = {{L"more", HIT_MORE, false},
               {L"pencil", HIT_PENCIL, g_edit},
               {L"settings", HIT_GEAR, false}};
    for (int i = 0; i < 3; i++) {
        float x = bx - (i == 2 ? (1.f + pa) : (float)i) * (bs + gap);
        float k = bt[i].type == HIT_PENCIL ? pa : 1.f;
        if (k < 0.01f)
            continue;
        bool b = BgBright(x, by, bs, bs);
        Glass(g, x, by, bs, bs, bs / 2, k,
              bt[i].act ? Color(200, 255, 255, 255) : Color(0, 0, 0, 0));
        Color ic = bt[i].act ? Color(255, 52, 40, 52)
                             : AutoInk(Color(255, 255, 255, 255), b);
        DrawIcon(g, bt[i].ic, x + bs / 2, by + bs / 2, 24 * sc, Al(ic, k));
        if (k > 0.99f)
            AddHit(x, by, bs, bs, bt[i].type, 0);
    }
    // battery (click = Windows battery settings): white border, green inside
    SYSTEM_POWER_STATUS ps = {};
    if (GetSystemPowerStatus(&ps) && ps.BatteryLifePercent <= 100) {
        std::wstring bat = std::to_wstring((int)ps.BatteryLifePercent) + L"%" +
                           (ps.ACLineStatus == 1 ? L" \u26A1" : L"");
        float right = W - m, ty = by + bs + 14 * sc;
        float bw = TextW(g, bat, R_TXT, 22 * sc);
        Color bc =
            AutoInk(Color(230, 255, 255, 255),
                    BgBright(right - bw - 62 * sc, ty, bw + 84 * sc, 32 * sc));
        Txt(g, bat, R_TXT, 22 * sc, FontStyleRegular, bc, right - bw - 20 * sc,
            ty, bw + 20 * sc, 32 * sc, StringAlignmentFar);
        DrawBattery(g, right - bw - 34 * sc, ty + 16 * sc, 24 * sc,
                    (int)ps.BatteryLifePercent, bc, Color(255, 48, 209, 88));
        AddHit(right - bw - 62 * sc, ty - 4 * sc, bw + 84 * sc, 40 * sc,
               HIT_BATTERY, 0);
    }
    {  // glass dark mode switch under the battery
        float tw = 72 * sc, th = 32 * sc, tx = W - m - tw,
              ty = by + bs + 54 * sc, d = th - 8 * sc;
        Glass(g, tx, ty, tw, th, th / 2, 1.f,
              S.darkUI ? Color(230, 10, 132, 255) : Color(0, 0, 0, 0));
        SolidBrush knob(Color(240, 255, 255, 255));
        g.FillEllipse(&knob, S.darkUI ? tx + tw - d - 4 * sc : tx + 4 * sc,
                      ty + 4 * sc, d, d);
        Txt(g, L"Dark", R_TXT, 20 * sc, FontStyleRegular,
            AutoInk(Color(230, 255, 255, 255),
                    BgBright(tx - 80 * sc, ty, 70 * sc, th)),
            tx - 90 * sc, ty, 80 * sc, th, StringAlignmentFar);
        AddHit(tx, ty, tw, th, HIT_DARKUI, 0);
    }
}

// ---- edit-mode range slider: a glass track with stops, a soft white filled
// part and a glass thumb
static const int BLUR_STEPS[6] = {0, 1, 2, 4, 7, 10};
static float StepPad() {
    return 22 * Scale();
}
static void DrawStepSlider(Graphics& g,
                           float x,
                           float y,
                           float w,
                           float h,
                           const std::wstring& label,
                           const std::wstring& val,
                           int idx,
                           float sc,
                           int stops = 5) {
    idx = std::clamp(idx, 0, stops - 1);
    Txt(g, label, R_BOLD, 17 * sc, FontStyleRegular,
        AutoInk(Color(255, 255, 255, 255), BgBright(x, y, w, h)), x + 6 * sc, y,
        w * 0.65f, h * 0.36f);
    Txt(g, val, R_TXT, 17 * sc, FontStyleRegular,
        AutoInk(Color(205, 255, 255, 255), BgBright(x, y, w, h)), x + w * 0.5f,
        y, w * 0.5f - 6 * sc, h * 0.36f, StringAlignmentFar);
    float pad = StepPad(), x0 = x + pad, x1 = x + w - pad, cy = y + h * 0.70f;
    float th = 16 * sc, dr = 4.5f * sc, tr = 15 * sc;
    float pxk[6];
    for (int k = 0; k < stops; k++)
        pxk[k] = x0 + (x1 - x0) * k / (float)(stops - 1);
    // glass track
    Glass(g, x0 - tr, cy - th / 2, (x1 - x0) + 2 * tr, th, th / 2, 1.f,
          Color(0, 0, 0, 0));
    // filled part: a soft frosted white strip inside the glass
    float fi = 2.5f * sc;
    GraphicsPath fp;
    RRPath(fp, x0 - tr + fi, cy - th / 2 + fi, (pxk[idx] - x0) + tr - fi,
           th - 2 * fi, (th - 2 * fi) / 2);
    SolidBrush fb(Color(112, 255, 255, 255));
    g.FillPath(&fb, &fp);
    // stops
    for (int k = 0; k < stops; k++) {
        if (k == idx)
            continue;
        SolidBrush db(Color(k < idx ? 215 : 100, 255, 255, 255));
        g.FillEllipse(&db, pxk[k] - dr, cy - dr, 2 * dr, 2 * dr);
    }
    // glass thumb
    Glass(g, pxk[idx] - tr, cy - tr, 2 * tr, 2 * tr, tr, 1.f,
          Color(46, 255, 255, 255));
}

// notification layout helpers (shared with the wheel handler)
static float NColW(float sc) {
    return min(W * 0.55f, 760 * sc);
}
static float NTop(float sc) {
    return 274 * sc;
}
static float NViewH(float sc) {
    return H - NTop(sc) - 120 * sc;
}
static float NMax(float sc) {
    return max(0.f, g_notifs.size() * (124 * sc) - NViewH(sc));
}

// icon of the app a notification came from, looked up by its name in the Start
// apps list (cached)
static std::map<std::wstring, Bitmap*> g_appIcons;
static std::map<std::wstring, std::wstring> g_appIds;  // name -> app id
static DWORD g_appListTick;
static void RequestAppList() {
    if (g_appListTick && GetTickCount() - g_appListTick < 60000)
        return;
    g_appListTick = GetTickCount() | 1;
    Job(J_APPLIST, [] {
        std::wstring out;
        for (auto& a : EnumApps())
            out += a.first + L"\t" + a.second + L"\n";
        return out;
    });
}
static void SetAppList(const std::wstring& out) {
    size_t pos = 0, e;
    while ((e = out.find(L'\n', pos)) != std::wstring::npos) {
        size_t t = out.find(L'\t', pos);
        if (t != std::wstring::npos && t < e)
            g_appIds[LowerW(out.substr(pos, t - pos))] =
                out.substr(t + 1, e - t - 1);
        pos = e + 1;
    }
}
static std::map<std::wstring, DWORD> g_iconMiss;  // failed lookups, retried
static Bitmap* NotifIcon(const std::wstring& app) {
    if (app.empty() || app == L"Notification")
        return nullptr;
    auto it = g_appIcons.find(app);
    if (it != g_appIcons.end())
        return it->second;
    auto miss = g_iconMiss.find(app);
    if (miss != g_iconMiss.end() && GetTickCount() - miss->second < 10000)
        return nullptr;
    std::wstring key = LowerW(app), appId;
    auto id = g_appIds.find(key);
    if (id != g_appIds.end())
        appId = id->second;
    else if (key.size() >= 4) {  // partial name, only if exactly one app fits
        int hits = 0;
        for (auto& a : g_appIds)
            if (a.first.size() >= 4 &&
                (a.first.find(key) != std::wstring::npos ||
                 key.find(a.first) != std::wstring::npos)) {
                appId = a.second;
                hits++;
            }
        if (hits != 1)
            appId.clear();
    }
    Bitmap* b = nullptr;
    if (!appId.empty())
        b = ShellIconBitmap(L"shell:AppsFolder\\\\" + appId);
    if (!b) {  // icon of a running program with that name
        std::wstring exe = ExeForApp(app);
        if (!exe.empty())
            b = ShellIconBitmap(exe);
    }
    if (b) {
        g_appIcons[app] = b;
        g_iconMiss.erase(app);
    } else {
        g_iconMiss[app] = GetTickCount();
        RequestAppList();
        Wh_Log(L"no icon for notification app: %s", app.c_str());
    }
    return b;
}

static void DrawNotifCard(Graphics& g,
                          int i,
                          float x,
                          float y,
                          float colw,
                          float cardH,
                          float sc) {
    const Notif& n = g_notifs[i];
    y += n.lift;
    float k = std::clamp(1.f - fabsf(n.off) / (colw * 0.75f), 0.f, 1.f);
    bool nb = BgBright(x, y, colw, cardH);
    Glass(g, x, y, colw, cardH, cardH * S.radius / 100.f * 0.6f, k,
          S.darkUI ? Color(190, 0, 0, 0) : Color(38, 255, 255, 255), true);
    float is = 56 * sc, ix = x + 24 * sc, iy = y + (cardH - is) / 2;
    if (Bitmap* icon = NotifIcon(n.app)) {
        ColorMatrix cm = {{{1, 0, 0, 0, 0},
                           {0, 1, 0, 0, 0},
                           {0, 0, 1, 0, 0},
                           {0, 0, 0, k, 0},
                           {0, 0, 0, 0, 1}}};
        ImageAttributes ia;
        ia.SetColorMatrix(&cm);
        ia.SetWrapMode(WrapModeTileFlipXY);
        InterpolationMode im = g.GetInterpolationMode();
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.DrawImage(icon, RectF(ix, iy, is, is), 0.f, 0.f,
                    (REAL)icon->GetWidth(), (REAL)icon->GetHeight(), UnitPixel,
                    &ia);
        g.SetInterpolationMode(im);
    } else {
        SolidBrush bg(Al(Color(255, 10, 132, 255), k));
        g.FillEllipse(&bg, ix, iy, is, is);
        DrawIcon(g, L"bell", ix + is / 2, iy + is / 2, is * 0.55f,
                 Al(Color(255, 255, 255, 255), k));
    }
    float tx = x + 100 * sc, tw = colw - 124 * sc;
    wchar_t ts[16];
    swprintf(ts, 16, L"%02d:%02d", n.t.wHour, n.t.wMinute);
    Txt(g, n.app, R_TXT, 16 * sc, FontStyleRegular,
        Al(AutoInk(Color(170, 255, 255, 255), nb), k), tx, y + 10 * sc,
        tw - 90 * sc, 26 * sc);
    Txt(g, ts, R_TXT, 16 * sc, FontStyleRegular,
        Al(AutoInk(Color(150, 255, 255, 255), nb), k), x + colw - 104 * sc,
        y + 10 * sc, 80 * sc, 26 * sc, StringAlignmentFar);
    Txt(g, n.title, R_BOLD, 21 * sc, FontStyleRegular,
        Al(AutoInk(Color(255, 255, 255, 255), nb), k), tx, y + 36 * sc, tw,
        30 * sc);
    Txt(g, n.body, R_TXT, 18 * sc, FontStyleRegular,
        Al(AutoInk(Color(215, 255, 255, 255), nb), k), tx, y + 66 * sc, tw,
        40 * sc, StringAlignmentNear, StringAlignmentNear, true);
    AddHit(x, y, colw, cardH, HIT_NOTIF, i);
}
static void DrawControl(Graphics& g, float sc) {
    float oy =
        (g_edit || S.merge) ? g_escroll : 0.f;  // edit mode can scroll down
    g_yoff = -oy;
    if (oy != 0.f)
        g.TranslateTransform(0.f, -oy);
    int cols = S.cols;
    std::vector<Placed> pl;
    int rows0;
    Pack(cols, pl, rows0);
    int rows;
    float cell, gx;
    GridGeom(sc, rows, cell, gx);
    float margin = max(40 * sc, gx);
    float gap = cell * 0.1f, gy = 204 * sc;
    for (auto& p : pl) {
        const Item& itm = g_items[p.idx];
        float x = gx + p.c * cell + gap / 2, y = gy + p.r * cell + gap / 2;
        float w = min(itm.w, cols) * cell - gap, h = itm.h * cell - gap;
        bool ghost = g_moved && g_dragIdx == p.idx && g_dragMember < 0;
        AddHit(x, y, w, h, HIT_TILE,
               p.idx);  // whole tile first, members / buttons on top of it
        // A tile that is being dragged is not drawn at its old place: no ghost
        // / watermark copy is left behind. Its hit area above stays, so the
        // empty place still works as a drop target.
        if (ghost)
            continue;
        g_inTile = true;
        DrawTile(g, p.idx, x, y, w, h, false);
        g_inTile = false;
        if (g_edit) {
            bool grp = IsGrp(itm);
            const Def* d = grp ? nullptr : FindDef(itm.id);
            float bs = 30 * sc;
            Glass(g, x - bs * 0.25f, y - bs * 0.25f, bs, bs, bs / 2, 1.f,
                  Color(235, 255, 99, 90));
            DrawIcon(g, L"x", x + bs * 0.25f, y + bs * 0.25f, 14 * sc,
                     Color(255, 255, 255, 255));
            AddHit(x - bs * 0.25f, y - bs * 0.25f, bs, bs, HIT_REMOVE, p.idx);
            if (grp) {  // dissolve the group back into single tiles
                Glass(g, x + w - bs * 0.75f, y - bs * 0.25f, bs, bs, bs / 2,
                      1.f, Color(235, 255, 159, 10));
                DrawIcon(g, L"ungroup", x + w - bs * 0.25f, y + bs * 0.25f,
                         14 * sc, Color(255, 255, 255, 255));
                AddHit(x + w - bs * 0.75f, y - bs * 0.25f, bs, bs, HIT_DISSOLVE,
                       p.idx);
            } else if (d && d->kind != K_MEDIA) {  // drag this corner handle to
                                                   // resize freely
                float rx = x + w - bs * 0.75f, ry = y + h - bs * 0.75f;
                Glass(g, rx, ry, bs, bs, bs / 2, 1.f, Color(235, 10, 132, 255));
                DrawIcon(g, L"resize", rx + bs / 2, ry + bs / 2, 14 * sc,
                         Color(255, 255, 255, 255));
                AddHit(rx, ry, bs, bs, HIT_RESIZE, p.idx);
            }
        }
    }
    // drag preview + drop target
    if (g_moved && g_dragIdx >= 0 && g_dragIdx < (int)g_items.size()) {
        Drop dp = ResolveDrop(g_cur);
        if (dp.kind == 1 || dp.kind == 2 || dp.kind == 3 || dp.kind == 5) {
            float hw = (float)(dp.r.right - dp.r.left),
                  hh = (float)(dp.r.bottom - dp.r.top);
            GraphicsPath pth;
            RRPath(pth, (float)dp.r.left, (float)dp.r.top + oy, hw, hh,
                   TileRadius(hw, hh));
            if (dp.kind == 2 ||
                dp.kind == 5) {  // group / free slot: glowing white
                SolidBrush fb(Color(60, 255, 255, 255));
                g.FillPath(&fb, &pth);
                Pen pn(Color(255, 255, 255, 255), 3 * sc);
                g.DrawPath(&pn, &pth);
            } else {
                Pen pn(Color(255, 10, 132, 255), 3 * sc);
                g.DrawPath(&pn, &pth);
            }
        }
        for (auto& p : pl)
            if (p.idx == g_dragIdx) {
                const Item& itm = g_items[p.idx];
                float w = min(itm.w, cols) * cell - gap, h = itm.h * cell - gap;
                bool savedNo = g_noHits;
                g_noHits = true;
                if (g_dragMember >= 0) {
                    if (g_dragMember < (int)itm.m.size()) {
                        const Def* md = FindDef(itm.m[g_dragMember]);
                        if (md) {
                            bool on = IsOn(md);
                            float bsz = cell * 0.95f;
                            DrawBubble(g, md->id, IconFor(md->id, on), md->name,
                                       g_cur.x - bsz / 2,
                                       g_cur.y + oy - bsz / 2, bsz, bsz, on,
                                       false);
                        }
                    }
                } else
                    DrawTile(g, p.idx, g_cur.x - w / 2, g_cur.y + oy - h / 2, w,
                             h, false);
                g_noHits = savedNo;
            }
    }
    if (g_edit) {
        float y = gy + rows * cell + 14 * sc;
        Txt(g,
            L"Tap to add a tile  \u2022  drag a tile onto another to group  "
            L"\u2022  drag the blue corner to resize",
            R_TXT, 20 * sc, FontStyleRegular,
            AutoInk(Color(190, 255, 255, 255),
                    BgBright(margin, y, 900 * sc, 30 * sc)),
            margin, y, 900 * sc, 30 * sc);
        // reset + done + tile names buttons
        float pw = 170 * sc, ph = 44 * sc, px = margin, py = y + 34 * sc;
        Glass(g, px, py, pw, ph, ph / 2, 1.f, Color(210, 255, 69, 58));
        Txt(g, L"Reset layout", R_BOLD, 18 * sc, FontStyleRegular,
            Color(255, 255, 255, 255), px, py, pw, ph, StringAlignmentCenter);
        AddHit(px, py, pw, ph, HIT_RESET, 0);
        Glass(g, px + pw + 12 * sc, py, pw, ph, ph / 2, 1.f, Color(0, 0, 0, 0));
        Txt(g, L"Done", R_BOLD, 18 * sc, FontStyleRegular,
            AutoInk(Color(255, 255, 255, 255),
                    BgBright(px + pw + 12 * sc, py, pw, ph)),
            px + pw + 12 * sc, py, pw, ph, StringAlignmentCenter);
        AddHit(px + pw + 12 * sc, py, pw, ph, HIT_DONE, 0);
        float nbx = px + 2 * (pw + 12 * sc), nbw = 200 * sc;
        Glass(g, nbx, py, nbw, ph, ph / 2, 1.f,
              S.names ? Color(200, 10, 132, 255) : Color(0, 0, 0, 0));
        Txt(g, S.names ? L"Tile names: On" : L"Tile names: Off", R_BOLD,
            18 * sc, FontStyleRegular, Color(255, 255, 255, 255), nbx, py, nbw,
            ph, StringAlignmentCenter);
        AddHit(nbx, py, nbw, ph, HIT_NAMES, 0);
        float mbx = nbx + nbw + 12 * sc, mbw = 240 * sc;
        Glass(g, mbx, py, mbw, ph, ph / 2, 1.f,
              S.merge ? Color(200, 10, 132, 255) : Color(0, 0, 0, 0));
        Txt(g, S.merge ? L"Merge panels: On" : L"Merge panels: Off", R_BOLD,
            18 * sc, FontStyleRegular, Color(255, 255, 255, 255), mbx, py, mbw,
            ph, StringAlignmentCenter);
        AddHit(mbx, py, mbw, ph, HIT_MERGE, 0);
        float abx = mbx + mbw + 12 * sc;
        Glass(g, abx, py, mbw, ph, ph / 2, 1.f,
              S.adaptive ? Color(200, 10, 132, 255) : Color(0, 0, 0, 0));
        Txt(g, S.adaptive ? L"Adaptive icons: On" : L"Adaptive icons: Off",
            R_BOLD, 18 * sc, FontStyleRegular, Color(255, 255, 255, 255), abx,
            py, mbw, ph, StringAlignmentCenter);
        AddHit(abx, py, mbw, ph, HIT_ADAPT, 0);
        // background transparency + blur range sliders
        float shh = 62 * sc, swd = 250 * sc, sgap = 18 * sc;
        float sx = abx + mbw + 24 * sc, sy = py + ph / 2 - shh / 2,
              rowBottom = py + ph;
        if (sx + 3 * swd + 2 * sgap >
            W - margin) {  // not enough room beside the buttons: put them on
                           // their own row
            sx = px;
            sy = py + ph + 14 * sc;
            swd =
                std::clamp((W - 2 * margin - 2 * sgap) / 3, 160 * sc, 250 * sc);
            rowBottom = sy + shh;
        }
        for (int k = 0; k < 3; k++) {
            float bx = sx + k * (swd + sgap);
            int idx;
            wchar_t vb[24];
            if (k == 0) {
                idx = std::clamp((int)lroundf((1.f - S.tint / 255.f) * 4.f), 0,
                                 4);
                swprintf(vb, 24, L"%d%%", idx * 25);
            } else if (k == 1) {
                idx = 0;
                for (int s2 = 1; s2 < 6; s2++)
                    if (abs(BLUR_STEPS[s2] - S.blur) <
                        abs(BLUR_STEPS[idx] - S.blur))
                        idx = s2;
                swprintf(vb, 24, L"%d", S.blur);
            } else {
                idx = std::clamp(S.tileClear / 25, 0, 4);
                swprintf(vb, 24, L"%d%%", idx * 25);
            }
            DrawStepSlider(g, bx, sy, swd, shh,
                           k == 0   ? L"Background"
                           : k == 1 ? L"Blur"
                                    : L"Tiles",
                           vb, idx, sc, k == 1 ? 6 : 5);
            AddHit(bx, sy, swd, shh,
                   k == 0   ? HIT_SL_TINT
                   : k == 1 ? HIT_SL_BLUR
                            : HIT_SL_TILE,
                   0);
        }
        float cx = margin, cy = rowBottom + 16 * sc, cw = 190 * sc,
              ch = 52 * sc;
        bool any = false;
        for (auto& d : DEFS) {
            if (!Available(d))
                continue;
            any = true;
            if (cx + cw > W - margin) {
                cx = margin;
                cy += ch + 10 * sc;
            }
            Glass(g, cx, cy, cw, ch, ch / 2, 1.f, Color(0, 0, 0, 0));
            DrawIcon(
                g, d.kind == K_MEDIA ? L"note" : d.id, cx + ch / 2, cy + ch / 2,
                22 * sc,
                AutoInk(Color(255, 255, 255, 255), BgBright(cx, cy, cw, ch)));
            FitTxt(g, d.name, R_TXT, 18 * sc,
                   AutoInk(Color(255, 255, 255, 255), BgBright(cx, cy, cw, ch)),
                   cx + ch, cy, cw - ch - 8 * sc, ch);
            int di = (int)(&d - DEFS);
            AddHit(cx, cy, cw, ch, HIT_ADD, di);
            cx += cw + 10 * sc;
        }
        if (!any)
            Txt(g, L"All tiles are on the panel.", R_TXT, 18 * sc,
                FontStyleRegular, Color(150, 255, 255, 255), margin, cy,
                500 * sc, 40 * sc);
        {
            float bottom = cy + (any ? ch : 40 * sc) + 40 * sc;
            g_emax = max(0.f, bottom - (float)H);
            g_escroll = min(g_escroll, g_emax);
        }
    } else if (S.merge) {
        // notifications come down under the tiles; the whole page scrolls
        float colw = NColW(sc), cx2 = (W - colw) / 2;
        float y0 = gy + rows * cell + 24 * sc;
        float cardH = 112 * sc, cgap = 12 * sc;
        Txt(g, L"Notifications", R_BOLD, 28 * sc, FontStyleRegular,
            AutoInk(Color(255, 255, 255, 255),
                    BgBright(cx2, y0, colw, 44 * sc)),
            cx2, y0, colw, 44 * sc);
        float ty = y0 + 56 * sc;
        if (!g_notifs.empty()) {
            float bs = 40 * sc, bx2 = cx2 + colw - bs;
            Glass(g, bx2, y0 + 2 * sc, bs, bs, bs / 2, 1.f, Color(0, 0, 0, 0));
            DrawIcon(
                g, L"x", bx2 + bs / 2, y0 + 2 * sc + bs / 2, 16 * sc,
                AutoInk(Color(255, 255, 255, 255), BgBright(bx2, y0, bs, bs)));
            AddHit(bx2, y0 + 2 * sc, bs, bs, HIT_CLEAR, 0);
        }
        float bottom = ty;
        if (g_notifs.empty()) {
            Txt(g, L"No notifications yet", R_TXT, 22 * sc, FontStyleRegular,
                AutoInk(Color(170, 255, 255, 255),
                        BgBright(cx2, ty, colw, 40 * sc)),
                cx2, ty, colw, 40 * sc, StringAlignmentCenter);
            bottom = ty + 40 * sc;
        }
        for (size_t i = 0; i < g_notifs.size(); i++) {
            float cy2 = ty + i * (cardH + cgap);
            DrawNotifCard(g, (int)i, cx2 + g_notifs[i].off, cy2, colw, cardH,
                          sc);
            bottom = cy2 + cardH;
        }
        g_emax = max(0.f, bottom + 50 * sc - (float)H);
        g_escroll = min(g_escroll, g_emax);
    } else {
        Txt(g,
            L"Swipe sideways for notifications  \u2022  right-click and drag "
            L"tiles to rearrange  \u2022  hold a tile for its settings",
            R_TXT, 17 * sc, FontStyleRegular,
            AutoInk(Color(110, 255, 255, 255),
                    BgBright(0, H - 44 * sc, (float)W, 30 * sc)),
            0, H - 44 * sc, (float)W, 30 * sc, StringAlignmentCenter);
    }
    if (!g_edit && !S.merge) {
        g_emax = 0;
        g_escroll = 0;
    }
    g_yoff = 0;
}

static void DrawNotifs(Graphics& g, float sc) {
    float colw = NColW(sc), cx = (W - colw) / 2;
    float top = NTop(sc), cardH = 112 * sc, gap = 12 * sc;
    bool brT = BgBright(0, 202 * sc, (float)W, 50 * sc);
    Txt(g, L"Notifications", R_BOLD, 34 * sc, FontStyleRegular,
        AutoInk(Color(255, 255, 255, 255), brT), 0, 202 * sc, (float)W, 50 * sc,
        StringAlignmentCenter);
    if (!g_notifs.empty()) {  // clear-all button, bottom centre
        float bs = 50 * sc, bx = (W - bs) / 2, by = H - 112 * sc;
        Glass(g, bx, by, bs, bs, bs / 2, 1.f, Color(0, 0, 0, 0));
        DrawIcon(g, L"x", bx + bs / 2, by + bs / 2, 20 * sc,
                 AutoInk(Color(255, 255, 255, 255), BgBright(bx, by, bs, bs)));
        AddHit(bx, by, bs, bs, HIT_CLEAR, 0);
    }
    float viewH = NViewH(sc);
    g_nscroll = std::clamp(g_nscroll, 0.f, NMax(sc));
    if (g_notifs.empty()) {
        bool br = BgBright(0, H * 0.4f, (float)W, 90 * sc);
        Txt(g, L"No notifications yet", R_TXT, 26 * sc, FontStyleRegular,
            AutoInk(Color(170, 255, 255, 255), br), 0, H * 0.4f, (float)W,
            40 * sc, StringAlignmentCenter);
    }
    g.SetClip(RectF(0, top - 10 * sc, (float)W, viewH + 10 * sc));
    for (size_t i = 0; i < g_notifs.size(); i++) {
        float y = top + i * (cardH + gap) - g_nscroll;
        if (y + cardH < top - 10 * sc || y > top + viewH)
            continue;
        DrawNotifCard(g, (int)i, cx + g_notifs[i].off, y, colw, cardH, sc);
    }
    g.ResetClip();
    Txt(g,
        L"Click a notification to open its app  \u2022  swipe to dismiss  "
        L"\u2022  swipe sideways to return",
        R_TXT, 17 * sc, FontStyleRegular,
        AutoInk(Color(110, 255, 255, 255),
                BgBright(0, H - 44 * sc, (float)W, 30 * sc)),
        0, H - 44 * sc, (float)W, 30 * sc, StringAlignmentCenter);
}

// ---------------------------------------------------------------- backdrop
// (iOS style blur)
static void BlurPass(std::vector<uint32_t>& a,
                     int w,
                     int h,
                     int r,
                     bool horiz) {
    std::vector<uint32_t> o(a.size());
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            unsigned sr = 0, sg = 0, sb = 0, n = 0;
            for (int k = -r; k <= r; k++) {
                int xx = horiz ? std::clamp(x + k, 0, w - 1) : x;
                int yy = horiz ? y : std::clamp(y + k, 0, h - 1);
                uint32_t p = a[yy * w + xx];
                sr += (p >> 16) & 255;
                sg += (p >> 8) & 255;
                sb += p & 255;
                n++;
            }
            o[y * w + x] =
                0xFF000000u | ((sr / n) << 16) | ((sg / n) << 8) | (sb / n);
        }
    a.swap(o);
}
static void FreeBuffers() {
    delete g_pageGB;
    g_pageGB = nullptr;
    delete g_hdrGB;
    g_hdrGB = nullptr;
    delete g_oldGB;
    g_oldGB = nullptr;
    if (g_bgDC) {
        DeleteDC(g_bgDC);
        g_bgDC = nullptr;
    }
    if (g_pageDC) {
        DeleteDC(g_pageDC);
        g_pageDC = nullptr;
    }
    if (g_hdrDC) {
        DeleteDC(g_hdrDC);
        g_hdrDC = nullptr;
    }
    if (g_presDC) {
        DeleteDC(g_presDC);
        g_presDC = nullptr;
    }
    if (g_oldDC) {
        DeleteDC(g_oldDC);
        g_oldDC = nullptr;
    }
    if (g_bgBmp) {
        DeleteObject(g_bgBmp);
        g_bgBmp = nullptr;
    }
    if (g_pageBmp) {
        DeleteObject(g_pageBmp);
        g_pageBmp = nullptr;
    }
    if (g_hdrBmp) {
        DeleteObject(g_hdrBmp);
        g_hdrBmp = nullptr;
    }
    if (g_presBmp) {
        DeleteObject(g_presBmp);
        g_presBmp = nullptr;
    }
    if (g_oldBmp) {
        DeleteObject(g_oldBmp);
        g_oldBmp = nullptr;
    }
    g_pageBits = g_hdrBits = g_oldBits = nullptr;
    std::vector<uint32_t>().swap(g_ref);
    std::vector<uint32_t>().swap(g_raw8);
    std::vector<uint32_t>().swap(g_raw4);
    std::vector<uint32_t>().swap(g_rawFull);
    std::vector<BYTE>().swap(g_lum);
}
static HBITMAP MakeDIB(HDC dc, int w, int h, void** bits) {
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    return CreateDIBSection(dc, &bi, DIB_RGB_COLORS, bits, nullptr, 0);
}
// second page layer: used while two panels are on screen during a switch
static void EnsureOld() {
    if (g_oldDC)
        return;
    HDC scr = GetDC(nullptr);
    g_oldDC = CreateCompatibleDC(scr);
    g_oldBmp = MakeDIB(scr, W, H, &g_oldBits);
    SelectObject(g_oldDC, g_oldBmp);
    g_oldGB = new Bitmap(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)g_oldBits);
    ReleaseDC(nullptr, scr);
}

// Grabs the desktop once at 1/4 size (area-averaged by the GPU-composited
// screen blit) and derives a 1/8 copy from it. The raw copies are kept so blur
// / tint can be re-applied instantly.
static void GrabDesktop(HDC scr) {
    int rw = max(16, W / 4), rh = max(16, H / 4);
    void* bits;
    HDC dc = CreateCompatibleDC(scr);
    HBITMAP bmp = MakeDIB(scr, rw, rh, &bits);
    HGDIOBJ old = SelectObject(dc, bmp);
    SetStretchBltMode(dc, HALFTONE);
    SetBrushOrgEx(dc, 0, 0, nullptr);
    StretchBlt(dc, 0, 0, rw, rh, scr, g_mon.left, g_mon.top, W, H,
               SRCCOPY | CAPTUREBLT);
    GdiFlush();
    g_raw4.assign((uint32_t*)bits, (uint32_t*)bits + (size_t)rw * rh);
    g_rawW4 = rw;
    g_rawH4 = rh;
    SelectObject(dc, old);
    DeleteDC(dc);
    DeleteObject(bmp);
    if (S.blur != 0)
        std::vector<uint32_t>().swap(g_rawFull);
    else {  // the full-size copy is only used without blur
        void* fb;
        HDC fdc = CreateCompatibleDC(scr);
        HBITMAP fbmp = MakeDIB(scr, W, H, &fb);
        HGDIOBJ fold = SelectObject(fdc, fbmp);
        BitBlt(fdc, 0, 0, W, H, scr, g_mon.left, g_mon.top,
               SRCCOPY | CAPTUREBLT);
        GdiFlush();
        g_rawFull.assign((uint32_t*)fb, (uint32_t*)fb + (size_t)W * H);
        SelectObject(fdc, fold);
        DeleteDC(fdc);
        DeleteObject(fbmp);
    }
    int sw = rw / 2, sh = rh / 2;
    g_rawW8 = sw;
    g_rawH8 = sh;
    g_raw8.assign((size_t)sw * sh, 0xFF000000u);
    for (int y = 0; y < sh; y++)
        for (int x = 0; x < sw; x++) {
            unsigned r = 0, g = 0, b = 0;
            for (int k = 0; k < 4; k++) {
                uint32_t p =
                    g_raw4[(size_t)(y * 2 + (k >> 1)) * rw + x * 2 + (k & 1)];
                r += (p >> 16) & 255;
                g += (p >> 8) & 255;
                b += p & 255;
            }
            g_raw8[(size_t)y * sw + x] =
                0xFF000000u | ((r / 4) << 16) | ((g / 4) << 8) | (b / 4);
        }
}
// torch on while the panel is open (kept for safety, the flashlight tile
// normally closes the panel instead): the whole backdrop is a bright white
// screen, icons and text turn dark automatically
static void ApplyTorchBackdrop() {
    if (!g_bgDC)
        return;
    {
        Graphics g(g_bgDC);
        SolidBrush wb(Color(255, 246, 246, 250));
        g.FillRectangle(&wb, 0, 0, W, H);
    }
    GdiFlush();
    g_lumW = max(1, g_rawW8);
    g_lumH = max(1, g_rawH8);
    g_lum.assign((size_t)g_lumW * g_lumH, 255);
    if (S.refr > 0 && g_rawW4 > 0 && g_rawH4 > 0) {
        g_refW = g_rawW4;
        g_refH = g_rawH4;
        g_ref.assign((size_t)g_refW * g_refH, 0xFFF6F6FAu);
    } else
        std::vector<uint32_t>().swap(g_ref);
}
// blur + tint the raw grabs into the backdrop and the refraction source (cheap:
// re-run when sliders move)
static void ApplyBackdrop() {
    if (!g_bgDC || g_raw8.empty())
        return;
    if (g_torch) {
        ApplyTorchBackdrop();
        return;
    }
    int sw = g_rawW8, sh = g_rawH8;
    std::vector<uint32_t> px = g_raw8;
    for (int i = 0; i < 3; i++) {
        BlurPass(px, sw, sh, S.blur, true);
        BlurPass(px, sw, sh, S.blur, false);
    }
    {
        Bitmap small(sw, sh, sw * 4, PixelFormat32bppRGB, (BYTE*)px.data());
        Graphics g(g_bgDC);
        g.SetInterpolationMode(InterpolationModeBilinear);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        ImageAttributes ia;
        ia.SetWrapMode(WrapModeTileFlipXY);
        g.DrawImage(&small, Rect(0, 0, W, H), 0, 0, sw, sh, UnitPixel, &ia);
        if (S.blur == 0 && g_rawFull.size() == (size_t)W * H) {
            Bitmap full(W, H, W * 4, PixelFormat32bppRGB,
                        (BYTE*)g_rawFull.data());
            g.DrawImage(&full, Rect(0, 0, W, H), 0, 0, W, H, UnitPixel);
        }
        SolidBrush tint(Color(S.tint, 14, 16, 26));
        g.FillRectangle(&tint, 0, 0, W, H);
        SolidBrush black(Color(190, 0, 0, 0));
        if (S.darkUI)
            g.FillRectangle(&black, 0, 0, W, H);
    }
    GdiFlush();
    // brightness map of the finished backdrop (blurred copy mixed with the dark
    // tint), used to pick icon colours
    {
        float ta = S.tint / 255.f;
        g_lumW = sw;
        g_lumH = sh;
        g_lum.resize((size_t)sw * sh);
        for (size_t i = 0; i < g_lum.size(); i++) {
            uint32_t v = px[i];
            float L = 0.2126f * ((v >> 16) & 255) + 0.7152f * ((v >> 8) & 255) +
                      0.0722f * (v & 255);
            L = L * (1 - ta) + 16.3f * ta;
            if (S.darkUI)
                L *= 0.25f;
            g_lum[i] = (BYTE)std::clamp((int)L, 0, 255);
        }
    }
    if (S.refr > 0 && !g_raw4.empty()) {
        if (S.blur == 0 && g_rawFull.size() == (size_t)W * H) {
            g_refW = W;
            g_refH = H;
            g_ref = g_rawFull;
        } else {
            g_refW = g_rawW4;
            g_refH = g_rawH4;
            g_ref = g_raw4;
            BlurPass(g_ref, g_refW, g_refH, 1, true);
            BlurPass(g_ref, g_refW, g_refH, 1, false);
        }
        float ta = S.tint / 255.f;
        for (auto& v : g_ref) {
            float r = (float)((v >> 16) & 255), gg = (float)((v >> 8) & 255),
                  b = (float)(v & 255);
            r = r * (1 - ta) + 14 * ta;
            gg = gg * (1 - ta) + 16 * ta;
            b = b * (1 - ta) + 26 * ta;
            if (S.darkUI) {
                r *= 0.25f;
                gg *= 0.25f;
                b *= 0.25f;
            }
            v = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)gg << 8) |
                (uint32_t)b;
        }
    } else
        std::vector<uint32_t>().swap(g_ref);
}
static void BuildBackdrop() {
    FreeBuffers();
    g_sp = (int)(198 * Scale());
    HDC scr = GetDC(nullptr);
    void* bits;
    // transparent layers, drawn with GDI+ straight into their pixel memory
    g_pageDC = CreateCompatibleDC(scr);
    g_pageBmp = MakeDIB(scr, W, H, &g_pageBits);
    SelectObject(g_pageDC, g_pageBmp);
    g_pageGB =
        new Bitmap(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)g_pageBits);
    g_hdrDC = CreateCompatibleDC(scr);
    g_hdrBmp = MakeDIB(scr, W, g_sp, &g_hdrBits);
    SelectObject(g_hdrDC, g_hdrBmp);
    g_hdrGB =
        new Bitmap(W, g_sp, W * 4, PixelFormat32bppPARGB, (BYTE*)g_hdrBits);
    g_presDC = CreateCompatibleDC(scr);
    g_presBmp = MakeDIB(scr, W, H, &bits);
    SelectObject(g_presDC, g_presBmp);
    g_bgDC = CreateCompatibleDC(scr);
    g_bgBmp = MakeDIB(scr, W, H, &bits);
    SelectObject(g_bgDC, g_bgBmp);
    GrabDesktop(scr);
    ApplyBackdrop();
    ReleaseDC(nullptr, scr);
}
// real-time refraction: re-grab what is behind the panel (the panel itself is
// excluded from capture)
static void LiveRefresh() {
    if (!g_visible || !S.live || S.refr <= 0 || g_animTarget == 0 ||
        g_anim < 1.f || g_down || g_swActive)
        return;
    if (!g_iconAnim.empty() || GetTickCount() - g_userTick < 700)
        return;  // never capture while the user interacts
    static std::vector<uint32_t> prev;
    HDC scr = GetDC(nullptr);
    GrabDesktop(scr);
    ReleaseDC(nullptr, scr);
    if (prev == g_raw4)
        return;  // nothing changed behind the panel: skip the expensive rebuild
    prev = g_raw4;
    ApplyBackdrop();
    ClearGlass();
    Render();
}
// the sliders have 5 stops: transparency 0 / 25 / 50 / 75 / 100 %, blur 1 / 3 /
// 5 / 8 / 10
static void BgSliderFromX(int x) {
    const RECT& r = g_pressHit.r;
    float pad = StepPad(), x0 = r.left + pad, x1 = r.right - pad;
    float v = std::clamp((x - x0) / max(1.f, x1 - x0), 0.f, 1.f);
    int k = (int)lroundf(v * (g_pressHit.type == HIT_SL_BLUR ? 5.f : 4.f));
    if (g_pressHit.type == HIT_SL_TILE) {
        if (S.tileClear != k * 25) {
            S.tileClear = k * 25;
            Render();
        }
        return;
    }
    int nt = S.tint, nb = S.blur;
    if (g_pressHit.type == HIT_SL_TINT)
        nt = (int)lroundf(255.f * (1.f - k / 4.f));
    else
        nb = BLUR_STEPS[k];
    if (nt == S.tint && nb == S.blur)
        return;
    S.tint = nt;
    S.blur = nb;
    ApplyBackdrop();
    ClearGlass();
    Render();
}

// ---------------------------------------------------------------- scene /
// present
static void SetupG(Graphics& g) {
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    g.SetInterpolationMode(InterpolationModeNearestNeighbor);
}
static void RenderHeader() {
    ZeroMemory(g_hdrBits, (size_t)W * g_sp * 4);
    Graphics g(g_hdrGB);
    SetupG(g);
    Header(g, Scale());
}
// draws one page (control center or notifications) into a transparent layer,
// shifted sideways by xoff. The glass sprites are refracted at the shifted
// screen position. Returns the clamped notification scroll.
static float RenderPage(Bitmap* gb,
                        void* bits,
                        int mode,
                        bool edit,
                        float nscroll,
                        float xoff) {
    int sm = g_mode;
    bool se = g_edit;
    float sn = g_nscroll, sx = g_xoff;
    g_mode = mode;
    g_edit = edit;
    g_nscroll = nscroll;
    g_xoff = xoff;
    ZeroMemory(bits, (size_t)W * H * 4);
    {
        Graphics g(gb);
        SetupG(g);
        if (xoff != 0.f)
            g.TranslateTransform(xoff, 0.f);
        float sc = Scale();
        if (mode == 0)
            DrawControl(g, sc);
        else
            DrawNotifs(g, sc);
    }
    float out = g_nscroll;
    g_mode = sm;
    g_edit = se;
    g_nscroll = sn;
    g_xoff = sx;
    return out;
}
static void RenderScene() {
    if (!g_pageGB || !g_hdrGB || !g_bgDC || !g_hwnd)
        return;
    if (g_fontDirty)
        ResolveFonts();
    g_hits.clear();
    g_panes.clear();
    g_xoff = 0;
    RenderHeader();
    g_headerPanes = g_panes.size();
    g_nscroll =
        RenderPage(g_pageGB, g_pageBits, g_mode, g_edit, g_nscroll, 0.f);
    GdiFlush();
}
// During a panel switch the two pages are only slid / faded as bitmaps (cheap),
// just the header is redrawn because the settings button slides into the place
// of the pencil.
static void RenderSwitchFrame() {
    if (!g_hdrGB)
        return;
    bool savedNo = g_noHits;
    g_noHits = true;
    RenderHeader();
    g_noHits = savedNo;
    GdiFlush();
}
static void PushDC(HDC src, BYTE alpha) {
    HDC scr = GetDC(nullptr);
    POINT p0 = {0, 0}, dst = {g_mon.left, g_mon.top};
    SIZE sz = {W, H};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, alpha, 0};
    UpdateLayeredWindow(g_hwnd, scr, &dst, &sz, src, &p0, 0, &bf, ULW_ALPHA);
    ReleaseDC(nullptr, scr);
}
static void Blend(HDC dst,
                  int dx,
                  int dy,
                  int w,
                  int h,
                  HDC src,
                  int sx,
                  int sy,
                  BYTE alpha = 255) {
    if (w <= 0 || h <= 0 || alpha == 0)
        return;
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    AlphaBlend(dst, dx, dy, w, h, src, sx, sy, w, h, bf);
}
// ---- SPOT BEGIN
static void DrawSpotlight() {
    if (g_swActive || g_anim < 1.f)
        return;
    float sc = Scale(), R = 210 * sc, mx = (float)g_hover.x,
          my = (float)g_hover.y;
    if (mx < -R || my < -R)
        return;
    Graphics g(g_presDC);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    GraphicsPath light;
    light.AddEllipse(mx - R, my - R, 2 * R, 2 * R);
    PathGradientBrush glow(&light);
    glow.SetCenterPoint(PointF(mx, my));
    INT n = 1;
    Color edge(0, 255, 255, 255);
    glow.SetSurroundColors(&edge, &n);
    for (size_t i = 0; i < g_panes.size(); i++) {
        const Pane& p = g_panes[i];
        if (mx < p.x - R || mx > p.x + p.w + R || my < p.y - R ||
            my > p.y + p.h + R)
            continue;
        GraphicsState state = g.Save();
        if (i >= g_headerPanes)
            g.SetClip(RectF(0, (float)g_sp, (float)W, (float)(H - g_sp)));
        GraphicsPath shape;
        RRPath(shape, p.x, p.y, p.w, p.h, p.r);
        if (mx >= p.x && mx < p.x + p.w && my >= p.y &&
            my < p.y + p.h) {  // soft light inside the hovered pane
            glow.SetCenterColor(Color(22, 255, 255, 255));
            g.FillPath(&glow, &shape);
        }
        glow.SetCenterColor(Color(120, 255, 255, 255));
        Pen rim(&glow, max(1.2f, 1.8f * sc));
        g.DrawPath(&rim, &shape);
        g.Restore(state);
    }
}
// ---- SPOT END
// ---- tile name tooltip: glass pill after resting on a tile for 1.5 s
static std::wstring g_tipKey;  // tile under the cursor
static RECT g_tipRect;
static bool g_tipShow;
static int HitTest(int x, int y);
static void Present();
static const Def* TipTile(int x, int y, RECT* r) {
    int i = HitTest(x, y);
    if (i < 0)
        return nullptr;
    const Hit& h = g_hits[i];
    *r = h.r;
    if (h.type == HIT_GMEMBER)
        return &DEFS[h.sub];
    if (h.type == HIT_TILE && h.idx >= 0 && h.idx < (int)g_items.size())
        return FindDef(g_items[h.idx].id);  // null for a group
    return nullptr;
}
static void TipHide() {
    KillTimer(g_hwnd, T_TIP);
    g_tipKey.clear();
    bool was = g_tipShow;
    g_tipShow = false;
    if (was && g_visible)
        Present();
}
static void TipMove(int x, int y) {
    RECT r = {};
    const Def* d = nullptr;
    if (g_visible && !g_down && !g_rDrag && !g_edit && !g_swActive)
        d = TipTile(x, y, &r);
    if (!d) {
        if (!g_tipKey.empty())
            TipHide();
        return;
    }
    if (g_tipKey == d->id)
        return;  // still on the same tile
    TipHide();
    g_tipKey = d->id;
    SetTimer(g_hwnd, T_TIP, 1000, nullptr);
}
static void TipTimer() {
    KillTimer(g_hwnd, T_TIP);
    const Def* d = TipTile(g_hover.x, g_hover.y, &g_tipRect);
    if (d && g_tipKey == d->id && !g_down && !g_edit && !g_swActive) {
        g_tipShow = true;
        Present();
    }
}
static void DrawTooltip() {
    if (!g_tipShow || g_swActive || g_edit || g_anim < 1.f)
        return;
    const Def* d = FindDef(g_tipKey);
    if (!d)
        return;
    Graphics g(g_presDC);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    float sc = Scale(), px = 19 * sc, h = 42 * sc, gap = 8 * sc;
    float w = TextW(g, d->name, R_TXT, px) + 34 * sc;
    float x = (g_tipRect.left + g_tipRect.right - w) / 2;
    x = std::clamp(x, gap, max(gap, W - w - gap));
    float y = g_tipRect.top - h - gap;  // above the tile, below if no room
    if (y < gap)
        y = g_tipRect.bottom + gap;
    GraphicsPath pill;
    RRPath(pill, x, y, w, h, h / 2);
    SolidBrush back(Color(150, 22, 24, 34));  // keeps the text readable
    g.FillPath(&back, &pill);
    bool noHits = g_noHits;
    float xo = g_xoff, yo = g_yoff;
    g_noHits = true;
    g_xoff = g_yoff = 0;
    Glass(g, x, y, w, h, h / 2, 1.f, Color(38, 255, 255, 255), true);
    g_noHits = noHits;
    g_xoff = xo;
    g_yoff = yo;
    Pen rim(Color(110, 255, 255, 255), max(1.f, 1.2f * sc));
    g.DrawPath(&rim, &pill);
    Txt(g, d->name, R_TXT, px, FontStyleRegular, Color(255, 255, 255, 255), x,
        y, w, h, StringAlignmentCenter, StringAlignmentCenter);
}
// ---- Wi-Fi / Bluetooth glass pop-up
struct PopItem {
    std::wstring name, profile;
    std::vector<BYTE> ssid;
    int signal = 0;
    bool on = false, saved = false, secure = false, le = false;
    int auth = 0, cipher = 0;
    BLUETOOTH_ADDRESS addr = {};
};
struct WifiPopup {
    bool open = false, closing = false, pressed = false, showPass = false;
    bool bt = false, btOff = false, scanning = false;
    float anim = 0;
    DWORD animStart = 0;
    POINT from = {};
    std::vector<PopItem> nets;
    DWORD err = 0;
    GUID guid = {};
    float scroll = 0, scrollMax = 0;
    bool stopped = false;
    DWORD scanStart = 0;
    RECT stopBtn = {}, refreshBtn = {};
    std::vector<std::pair<RECT, int>> disc;  // Disconnect buttons
    std::wstring sel;           // network whose password box is open
    std::wstring pass, noteFor, note;
    RECT card = {}, list = {}, footer = {}, connect = {}, eye = {};
    std::vector<std::pair<RECT, int>> rows;  // index into nets, -1 = location
};
static WifiPopup g_pop;
// data usage is kept between openings (empty until the first reply)
static std::wstring g_useToday, g_useMonth, g_useNet;
static DWORD g_useTick;
static bool g_useBusy;
static std::atomic<int> g_btGen;  // bumped to drop an older Bluetooth search
static void QueryPopupUsage() {
    if (g_useBusy || (g_useTick && GetTickCount() - g_useTick < 10000))
        return;
    g_useBusy = true;
    QueryUsage(J_POPUSAGE);
}
static void ResetUsage() {
    g_useToday.clear();
    g_useMonth.clear();
    g_useTick = 0;
}
// a Wi-Fi connection attempt goes on even when the pop-up is closed
static struct {
    std::wstring name;
    GUID guid = {};
    DWORD start = 0;
    bool created = false;
} g_conn;
static SRWLOCK g_btLock = SRWLOCK_INIT;
static std::vector<PopItem> g_btShared;  // written by the worker thread
static bool g_btRadioOff;

static void HideOverlay(bool immediate);
static void Present();

// ---- Wi-Fi
static void ScanWifi(bool rescan) {
    g_pop.nets.clear();
    g_pop.err = ERROR_NOT_FOUND;
    HANDLE h = nullptr;
    DWORD ver = 0;
    if (WlanOpenHandle(2, nullptr, &ver, &h) != ERROR_SUCCESS)
        return;
    PWLAN_INTERFACE_INFO_LIST ifs = nullptr;
    if (WlanEnumInterfaces(h, nullptr, &ifs) == ERROR_SUCCESS &&
        ifs->dwNumberOfItems) {
        g_pop.guid = ifs->InterfaceInfo[0].InterfaceGuid;
        if (rescan)
            WlanScan(h, &g_pop.guid, nullptr, nullptr, nullptr);
        PWLAN_AVAILABLE_NETWORK_LIST list = nullptr;
        g_pop.err =
            WlanGetAvailableNetworkList(h, &g_pop.guid, 0, nullptr, &list);
        for (DWORD i = 0;
             g_pop.err == ERROR_SUCCESS && i < list->dwNumberOfItems; i++) {
            const WLAN_AVAILABLE_NETWORK& a = list->Network[i];
            wchar_t name[64] = {};
            MultiByteToWideChar(CP_UTF8, 0, (const char*)a.dot11Ssid.ucSSID,
                                a.dot11Ssid.uSSIDLength, name, 63);
            if (!name[0])
                continue;
            PopItem* n = nullptr;
            for (auto& e : g_pop.nets)
                if (e.name == name)
                    n = &e;
            if (!n) {
                PopItem it;
                it.name = name;
                it.ssid.assign(a.dot11Ssid.ucSSID,
                               a.dot11Ssid.ucSSID + a.dot11Ssid.uSSIDLength);
                it.signal = (int)a.wlanSignalQuality;
                it.secure = a.bSecurityEnabled != 0;
                it.auth = (int)a.dot11DefaultAuthAlgorithm;
                it.cipher = (int)a.dot11DefaultCipherAlgorithm;
                g_pop.nets.push_back(it);
                n = &g_pop.nets.back();
            }
            if (a.dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE) {
                n->profile = a.strProfileName;
                n->saved = true;
            }
            if (a.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED)
                n->on = n->saved = true;
        }
        if (list)
            WlanFreeMemory(list);
    }
    if (ifs)
        WlanFreeMemory(ifs);
    WlanCloseHandle(h, nullptr);
    std::sort(g_pop.nets.begin(), g_pop.nets.end(),
              [](const PopItem& a, const PopItem& b) {
                  if (a.on != b.on)
                      return a.on;
                  if (a.saved != b.saved)
                      return a.saved;
                  return a.signal > b.signal;
              });
}

static std::wstring XmlText(const std::wstring& s) {
    std::wstring o;
    for (wchar_t c : s) {
        if (c == L'&')
            o += L"&amp;";
        else if (c == L'<')
            o += L"&lt;";
        else if (c == L'>')
            o += L"&gt;";
        else if (c == L'"')
            o += L"&quot;";
        else if (c == L'\'')
            o += L"&apos;";
        else
            o += c;
    }
    return o;
}
// auth numbers: 1 open, 4 WPA, 7 WPA2, 9 WPA3, 10 OWE. Enterprise and WEP need
// more than a password, so they are left to Windows.
static bool CanJoinHere(const PopItem& n) {
    if (!n.secure)
        return true;
    return n.auth == 4 || n.auth == 7 || n.auth == 9;
}
static std::wstring ProfileXml(const PopItem& n, const std::wstring& pass) {
    std::wstring hex;
    for (BYTE b : n.ssid) {
        wchar_t t[3];
        swprintf(t, 3, L"%02X", b);
        hex += t;
    }
    const wchar_t* auth = !n.secure     ? (n.auth == 10 ? L"OWE" : L"open")
                          : n.auth == 9 ? L"WPA3SAE"
                          : n.auth == 7 ? L"WPA2PSK"
                                        : L"WPAPSK";
    const wchar_t* enc = !n.secure ? (n.auth == 10 ? L"AES" : L"none")
                         : n.cipher == 2 ? L"TKIP"
                                         : L"AES";
    std::wstring x =
        L"<?xml version=\"1.0\"?><WLANProfile xmlns=\"http://www.microsoft.com/"
        L"networking/WLAN/profile/v1\"><name>" +
        XmlText(n.name) + L"</name><SSIDConfig><SSID><hex>" + hex +
        L"</hex></SSID></SSIDConfig><connectionType>ESS</connectionType>"
        L"<connectionMode>auto</connectionMode><MSM><security><authEncryption>"
        L"<authentication>" +
        auth + L"</authentication><encryption>" + enc +
        L"</encryption><useOneX>false</useOneX></authEncryption>";
    if (n.secure)
        x += L"<sharedKey><keyType>passPhrase</keyType><protected>false"
             L"</protected><keyMaterial>" +
             XmlText(pass) + L"</keyMaterial></sharedKey>";
    x += L"</security></MSM></WLANProfile>";
    return x;
}
static void Note(const std::wstring& name, const wchar_t* text) {
    g_pop.noteFor = name;
    g_pop.note = text;
}
static void WipePass() {
    if (!g_pop.pass.empty())
        SecureZeroMemory(&g_pop.pass[0], g_pop.pass.size() * sizeof(wchar_t));
    g_pop.pass.clear();
}
static void ConnectWifi(const PopItem n, bool withPass) {
    HANDLE h = nullptr;
    DWORD ver = 0;
    if (WlanOpenHandle(2, nullptr, &ver, &h) != ERROR_SUCCESS)
        return;
    std::wstring profile = n.profile.empty() ? n.name : n.profile;
    bool ok = true, created = false;
    if (withPass || !n.saved) {
        std::wstring xml = ProfileXml(n, g_pop.pass);
        DWORD reason = 0;
        DWORD e = WlanSetProfile(h, &g_pop.guid, 2 /* this user only */,
                                 xml.c_str(), nullptr, TRUE, nullptr, &reason);
        SecureZeroMemory(&xml[0], xml.size() * sizeof(wchar_t));
        ok = e == ERROR_SUCCESS;
        created = ok && !n.saved;
        profile = n.name;
    }
    if (ok) {
        WLAN_CONNECTION_PARAMETERS cp = {};
        cp.wlanConnectionMode = wlan_connection_mode_profile;
        cp.strProfile = profile.c_str();
        cp.dot11BssType = dot11_BSS_type_any;
        ok = WlanConnect(h, &g_pop.guid, &cp, nullptr) == ERROR_SUCCESS;
        if (!ok && created)
            WlanDeleteProfile(h, &g_pop.guid, profile.c_str(), nullptr);
    }
    WlanCloseHandle(h, nullptr);
    WipePass();
    g_pop.sel.clear();
    if (ok) {
        g_conn.name = profile;
        g_conn.guid = g_pop.guid;
        g_conn.start = GetTickCount();
        g_conn.created = created;
        Note(n.name, L"Connecting...");
        SetTimer(g_hwnd, T_CONNECT, 1000, nullptr);
    } else
        Note(n.name, L"Windows refused that connection");
}
static void CheckConnect() {
    HANDLE h = nullptr;
    DWORD ver = 0;
    if (WlanOpenHandle(2, nullptr, &ver, &h) != ERROR_SUCCESS)
        return;
    WLAN_CONNECTION_ATTRIBUTES* a = nullptr;
    DWORD size = 0;
    bool done = WlanQueryInterface(h, &g_conn.guid,
                                   wlan_intf_opcode_current_connection, nullptr,
                                   &size, (PVOID*)&a, nullptr) ==
                    ERROR_SUCCESS &&
                a->isState == wlan_interface_state_connected &&
                g_conn.name == a->strProfileName;
    if (a)
        WlanFreeMemory(a);
    bool late = GetTickCount() - g_conn.start > 20000;
    if (done || late) {
        KillTimer(g_hwnd, T_CONNECT);
        if (!done && g_conn.created)  // do not keep a wrong password
            WlanDeleteProfile(h, &g_conn.guid, g_conn.name.c_str(), nullptr);
        if (done)
            Note(L"", L"");
        else {
            Note(g_conn.name, L"Couldn't connect. Check the password");
            g_pop.sel = g_conn.name;
        }
        QuerySsid();
        QueryNetProfile();
        if (g_pop.open && !g_pop.bt) {
            ScanWifi(false);
            Present();
        }
    }
    WlanCloseHandle(h, nullptr);
}

// ---- Bluetooth
#ifndef BLUETOOTH_SERVICE_ENABLE
#define BLUETOOTH_SERVICE_DISABLE 0x00
#define BLUETOOTH_SERVICE_ENABLE 0x01
#endif
static HANDLE BtRadio() {
    BLUETOOTH_FIND_RADIO_PARAMS p = {sizeof p};
    HANDLE radio = nullptr;
    HBLUETOOTH_RADIO_FIND f = BluetoothFindFirstRadio(&p, &radio);
    if (!f)
        return nullptr;
    BluetoothFindRadioClose(f);
    return radio;
}
// inquiry = also search for new devices nearby (takes a few seconds)
static void QueryBt(bool inquiry) {
    int gen = g_btGen;
    Job(J_BTLIST, [inquiry, gen] {
        if (inquiry && gen != g_btGen)
            return std::wstring();  // stopped before it started
        std::vector<PopItem> found;
        HANDLE radio = BtRadio();
        if (radio) {
            BLUETOOTH_DEVICE_SEARCH_PARAMS sp = {sizeof sp};
            sp.fReturnAuthenticated = sp.fReturnRemembered =
                sp.fReturnConnected = TRUE;
            sp.fReturnUnknown = inquiry;
            sp.fIssueInquiry = inquiry;
            sp.cTimeoutMultiplier = inquiry ? 3 : 0;
            sp.hRadio = radio;
            BLUETOOTH_DEVICE_INFO di = {sizeof di};
            HBLUETOOTH_DEVICE_FIND f = BluetoothFindFirstDevice(&sp, &di);
            if (f) {
                do {
                    if (!di.szName[0])
                        continue;
                    PopItem it;
                    it.name = di.szName;
                    it.addr = di.Address;
                    it.on = di.fConnected != 0;
                    it.saved = di.fAuthenticated || di.fRemembered;
                    found.push_back(it);
                } while (BluetoothFindNextDevice(f, &di));
                BluetoothFindDeviceClose(f);
            }
            CloseHandle(radio);
            // the classic search above does not return Low Energy devices
            try {
                namespace WDB = winrt::Windows::Devices::Bluetooth;
                namespace WDE = winrt::Windows::Devices::Enumeration;
                auto sel =
                    WDB::BluetoothLEDevice::GetDeviceSelectorFromConnectionStatus(
                        WDB::BluetoothConnectionStatus::Connected);
                for (auto const& d :
                     Await(WDE::DeviceInformation::FindAllAsync(sel))) {
                    std::wstring name(d.Name());
                    if (name.empty())
                        continue;
                    bool have = false;
                    for (auto& f : found)
                        if (f.name == name) {
                            if (!f.on)
                                f.on = f.saved = f.le = true;
                            have = true;
                        }
                    if (!have) {
                        PopItem it;
                        it.name = name;
                        it.on = it.saved = it.le = true;
                        found.push_back(it);
                    }
                }
            } catch (...) {
                Wh_Log(L"Low Energy device query failed");
            }
        }
        if (inquiry && gen != g_btGen)
            return std::wstring();  // stopped while searching
        AcquireSRWLockExclusive(&g_btLock);
        g_btRadioOff = !radio;
        for (auto& old : g_btShared) {  // keep what an earlier search found
            bool have = false;
            for (auto& n : found)
                have |= n.addr.ullLong == old.addr.ullLong;
            if (!have && !old.saved && !inquiry)
                found.push_back(old);
        }
        g_btShared = found;
        ReleaseSRWLockExclusive(&g_btLock);
        return std::wstring(inquiry ? L"SEARCHED" : L"");
    }, inquiry ? L_BTSLOW : L_BTLIST);
}
// The container ID ties a paired device to its audio endpoints.
static bool BtContainer(BLUETOOTH_ADDRESS addr, GUID& out) {
    namespace WDB = winrt::Windows::Devices::Bluetooth;
    namespace WDE = winrt::Windows::Devices::Enumeration;
    wchar_t want[18];
    swprintf(want, 18, L"%02x:%02x:%02x:%02x:%02x:%02x", addr.rgBytes[5],
             addr.rgBytes[4], addr.rgBytes[3], addr.rgBytes[2],
             addr.rgBytes[1], addr.rgBytes[0]);
    auto props = winrt::single_threaded_vector<winrt::hstring>(
        {L"System.Devices.Aep.DeviceAddress",
         L"System.Devices.Aep.ContainerId"});
    auto list = Await(WDE::DeviceInformation::FindAllAsync(
        WDB::BluetoothDevice::GetDeviceSelectorFromPairingState(true), props,
        WDE::DeviceInformationKind::AssociationEndpoint));
    for (auto const& d : list) {
        auto a = d.Properties().TryLookup(L"System.Devices.Aep.DeviceAddress");
        auto c = d.Properties().TryLookup(L"System.Devices.Aep.ContainerId");
        if (!a || !c ||
            _wcsicmp(winrt::unbox_value<winrt::hstring>(a).c_str(), want))
            continue;
        winrt::guid id = winrt::unbox_value<winrt::guid>(c);
        memcpy(&out, &id, sizeof out);
        return true;
    }
    return false;
}

// Asks the Bluetooth audio driver to connect or disconnect the device once,
// as the Sound control panel does. No installed service is changed.
// Returns false for devices without audio, or when the driver refuses.
static bool BtAudioCommand(BLUETOOTH_ADDRESS addr, bool connect) {
    const GUID btAudio = {
        0x7fa06c40, 0xb8f6, 0x4c7e,
        {0x85, 0x56, 0xe8, 0xc3, 0x3a, 0x12, 0xe5, 0x4d}};
    const PROPERTYKEY containerKey = {
        {0x8c7ed206, 0x3f8a, 0x4827,
         {0xb3, 0xab, 0xae, 0x9e, 0x1f, 0xae, 0xfc, 0x6c}},
        2};
    GUID container;
    if (!BtContainer(addr, container))
        return false;
    winrt::com_ptr<IMMDeviceEnumerator> en;
    winrt::com_ptr<IMMDeviceCollection> ends;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                CLSCTX_INPROC_SERVER,
                                __uuidof(IMMDeviceEnumerator),
                                en.put_void())) ||
        FAILED(en->EnumAudioEndpoints(
            eAll, DEVICE_STATE_ACTIVE | DEVICE_STATE_UNPLUGGED, ends.put())))
        return false;
    UINT count = 0;
    ends->GetCount(&count);
    bool sent = false;
    for (UINT i = 0; i < count; i++) {
        winrt::com_ptr<IMMDevice> end, filter;
        winrt::com_ptr<IPropertyStore> store;
        if (FAILED(ends->Item(i, end.put())) ||
            FAILED(end->OpenPropertyStore(STGM_READ, store.put())))
            continue;
        PROPVARIANT v;
        PropVariantInit(&v);
        bool match = SUCCEEDED(store->GetValue(containerKey, &v)) &&
                     v.vt == VT_CLSID && v.puuid &&
                     IsEqualGUID(*v.puuid, container);
        PropVariantClear(&v);
        winrt::com_ptr<IDeviceTopology> topology;
        winrt::com_ptr<IConnector> connector;
        LPWSTR id = nullptr;
        if (!match ||
            FAILED(end->Activate(__uuidof(IDeviceTopology),
                                 CLSCTX_INPROC_SERVER, nullptr,
                                 topology.put_void())) ||
            FAILED(topology->GetConnector(0, connector.put())) ||
            FAILED(connector->GetDeviceIdConnectedTo(&id)) || !id)
            continue;
        winrt::com_ptr<IKsControl> control;
        if (SUCCEEDED(en->GetDevice(id, filter.put())) &&
            SUCCEEDED(filter->Activate(__uuidof(IKsControl),
                                       CLSCTX_INPROC_SERVER, nullptr,
                                       control.put_void()))) {
            KSPROPERTY p = {};
            p.Set = btAudio;
            p.Id = connect ? 0 : 1;  // one-shot reconnect / disconnect
            p.Flags = KSPROPERTY_TYPE_GET;
            ULONG got = 0;
            sent |= SUCCEEDED(
                control->KsProperty(&p, sizeof p, nullptr, 0, &got));
        }
        CoTaskMemFree(id);
    }
    return sent;
}

// pairs a new device; connects audio devices without touching their services
static void ConnectBt(const PopItem n) {
    Note(n.name, n.saved ? L"Connecting..." : L"Pairing...");
    Job(J_BTCONN, [n] {
        bool paired = false, fresh = false;
        HANDLE radio = BtRadio();
        BLUETOOTH_DEVICE_INFO di = {sizeof di};
        di.Address = n.addr;
        if (radio && BluetoothGetDeviceInfo(radio, &di) == ERROR_SUCCESS) {
            paired = di.fAuthenticated;
            if (!paired) {  // Windows shows a code if one is needed
                DWORD e = BluetoothAuthenticateDeviceEx(
                    nullptr, radio, &di, nullptr,
                    MITMProtectionNotRequiredGeneralBonding);
                paired = fresh =
                    e == ERROR_SUCCESS || e == ERROR_NO_MORE_ITEMS;
            }
        }
        if (radio)
            CloseHandle(radio);
        if (!paired)
            return L"0" + n.name;
        bool sent = false;
        try {
            sent = BtAudioCommand(n.addr, true);
        } catch (...) {
            Wh_Log(L"Bluetooth audio connect failed");
        }
        return (sent ? L"1" : fresh ? L"P" : L"S") + n.name;
    }, L_BTSLOW);
}
// drops the link only: the device stays paired and its services stay enabled
static void DisconnectBt(const PopItem n) {
    Note(n.name, L"Disconnecting...");
    Job(J_BTCONN, [n] {
        bool ok = false;
        try {
            ok = BtAudioCommand(n.addr, false);
        } catch (...) {
            Wh_Log(L"Bluetooth audio disconnect failed");
        }
        if (!ok) {  // not an audio device
            const DWORD ioctlDisconnect = 0x41000C;
            if (HANDLE radio = BtRadio()) {
                ULONGLONG addr = n.addr.ullLong;
                DWORD got = 0;
                ok = DeviceIoControl(radio, ioctlDisconnect, &addr,
                                     sizeof addr, nullptr, 0, &got,
                                     nullptr) != 0;
                CloseHandle(radio);
            }
        }
        return (ok ? L"D" : L"F") + n.name;
    }, L_BTLIST);
}
static void PopupBt(int kind, const std::wstring& out) {
    if (kind == J_BTCONN) {
        if (!out.empty())
            Note(out.substr(1),
                 out[0] == L'1'   ? L"Connection requested"
                 : out[0] == L'D' ? L"Disconnected"
                 : out[0] == L'F' ? L"Couldn't disconnect"
                 : out[0] == L'P' ? L"Paired. Check Bluetooth settings"
                 : out[0] == L'S' ? L"Connect it in Bluetooth settings"
                                  : L"Couldn't connect. Is it switched on?");
        QueryBt(false);
        return;
    }
    if (out == L"SEARCHED")
        g_pop.scanning = false;
    if (!g_pop.open || !g_pop.bt)
        return;
    AcquireSRWLockShared(&g_btLock);
    g_pop.nets = g_btShared;
    g_pop.btOff = g_btRadioOff;
    ReleaseSRWLockShared(&g_btLock);
    std::stable_sort(g_pop.nets.begin(), g_pop.nets.end(),
                     [](const PopItem& a, const PopItem& b) {
                         if (a.on != b.on)
                             return a.on;
                         return a.saved && !b.saved;
                     });
}

// ---- disconnect / stop / refresh
static void DisconnectWifi(const std::wstring& name) {
    HANDLE h = nullptr;
    DWORD ver = 0;
    if (WlanOpenHandle(2, nullptr, &ver, &h) != ERROR_SUCCESS)
        return;
    bool ok = WlanDisconnect(h, &g_pop.guid, nullptr) == ERROR_SUCCESS;
    WlanCloseHandle(h, nullptr);
    if (ok) {
        KillTimer(g_hwnd, T_CONNECT);
        for (auto& n : g_pop.nets)
            if (n.name == name)
                n.on = false;
        ResetUsage();
        SetTimer(g_hwnd, T_WIFI, 1500, nullptr);  // update the tile text
    }
    Note(name, ok ? L"Disconnected" : L"Couldn't disconnect");
}
static void StopSearch() {
    if (g_pop.bt)
        ++g_btGen;
    g_pop.scanning = false;
    g_pop.stopped = true;
}
static void RefreshSearch() {
    g_pop.stopped = false;
    g_pop.scanning = true;
    g_pop.scanStart = GetTickCount();
    g_pop.scroll = 0;
    Note(L"", L"");
    if (g_pop.bt) {
        ++g_btGen;
        // forget nearby devices from the earlier search
        AcquireSRWLockExclusive(&g_btLock);
        g_btShared.erase(
            std::remove_if(g_btShared.begin(), g_btShared.end(),
                           [](const PopItem& n) { return !n.saved; }),
            g_btShared.end());
        g_pop.nets = g_btShared;
        ReleaseSRWLockExclusive(&g_btLock);
        QueryBt(false);
        QueryBt(true);
    } else {
        ScanWifi(true);
        g_useTick = 0;
        QueryPopupUsage();
    }
}

// ---- open / close
static void CloseWifiPopup() {  // at once
    g_pop.open = false;
    g_pop.pressed = false;
    WipePass();
    KillTimer(g_hwnd, T_POP);
    KillTimer(g_hwnd, T_POPANIM);
}
static void ClosePopupAnimated() {
    if (g_pop.closing)
        return;
    g_pop.closing = true;
    g_pop.animStart = GetTickCount() - (DWORD)((1.f - g_pop.anim) * 180);
    KillTimer(g_hwnd, T_POP);
    SetTimer(g_hwnd, T_POPANIM, 15, nullptr);
}
static void PopupAnim() {
    float t = (GetTickCount() - g_pop.animStart) /
              (g_pop.closing ? 180.f : 280.f);
    t = min(t, 1.f);
    g_pop.anim = g_pop.closing ? 1.f - t : t;
    if (t >= 1.f) {
        KillTimer(g_hwnd, T_POPANIM);
        if (g_pop.closing)
            CloseWifiPopup();
    }
    Present();
}
static void OpenPopup(bool bt, const RECT& tile) {
    CloseWifiPopup();
    g_pop = WifiPopup();
    g_pop.open = true;
    g_pop.bt = bt;
    g_pop.from = POINT{(tile.left + tile.right) / 2,
                       (tile.top + tile.bottom) / 2};
    g_pop.animStart = GetTickCount();
    g_pop.scanning = true;
    g_pop.scanStart = GetTickCount();
    if (bt) {
        ++g_btGen;
        // show the devices from last time at once, then update them
        AcquireSRWLockShared(&g_btLock);
        g_pop.nets = g_btShared;
        g_pop.btOff = g_btRadioOff;
        ReleaseSRWLockShared(&g_btLock);
        QueryBt(false);
        QueryBt(true);
    } else {
        ScanWifi(true);
        QueryPopupUsage();
    }
    SetTimer(g_hwnd, T_POP, 3000, nullptr);
    SetTimer(g_hwnd, T_POPANIM, 15, nullptr);
    Present();
}
static void PopupRefresh() {
    if (g_pop.bt)
        QueryBt(false);
    else {
        if (!g_pop.stopped)
            ScanWifi(false);
        if (g_pop.scanning && GetTickCount() - g_pop.scanStart >= 4000)
            g_pop.scanning = false;
        QueryPopupUsage();
    }
    Present();
}
static void PopupUsage(const std::wstring& out) {
    g_useBusy = false;
    g_useTick = GetTickCount() | 1;
    std::wstring net;
    if (out.compare(0, 2, L"P=") == 0)
        net = out.substr(2, out.find(L'\n') - 2);
    if (net != g_useNet) {  // numbers of another network are not reused
        g_useToday.clear();
        g_useMonth.clear();
        g_useNet = net;
    }
    auto total = [&](const wchar_t* tag) -> std::wstring {
        std::wstring key = std::wstring(L"U=") + tag + L"|";
        size_t p = out.find(key);
        if (p == std::wstring::npos)
            return L"--";
        p += key.size();
        size_t bar = out.find(L'|', p);
        if (bar == std::wstring::npos)
            return L"--";
        return Bytes(_wtof(out.c_str() + p) + _wtof(out.c_str() + bar + 1));
    };
    // a failed query keeps the last good number
    auto keep = [](std::wstring& dst, const std::wstring& v) {
        if (v != L"--" || dst.empty())
            dst = v;
    };
    keep(g_useToday, total(L"Today"));
    keep(g_useMonth, total(L"This month"));
}

// ---- drawing
static void WifiFan(Graphics& g, float cx, float cy, float s, int level,
                    Color ink) {
    float by = cy + s * 0.42f;  // the fan opens upwards from this point
    for (int i = 3; i >= 1; i--) {
        float r = s * 0.3f * i;
        Pen pen(Color(i < level ? 255 : 80, ink.GetR(), ink.GetG(), ink.GetB()),
                s * 0.13f);
        pen.SetStartCap(LineCapRound);
        pen.SetEndCap(LineCapRound);
        g.DrawArc(&pen, cx - r, by - r, 2 * r, 2 * r, 225.f, 90.f);
    }
    SolidBrush dot(ink);
    float d = s * 0.2f;
    g.FillEllipse(&dot, cx - d / 2, by - d * 0.7f, d, d);
}
static void BtMark(Graphics& g, float cx, float cy, float s, Color ink) {
    Pen p(ink, s * 0.1f);
    p.SetStartCap(LineCapRound);
    p.SetEndCap(LineCapRound);
    p.SetLineJoin(LineJoinRound);
    float a = s * 0.26f, b = s * 0.5f;
    PointF pts[6] = {PointF(cx - a, cy - a), PointF(cx + a, cy + a),
                     PointF(cx, cy + b),     PointF(cx, cy - b),
                     PointF(cx + a, cy - a), PointF(cx - a, cy + a)};
    g.DrawLines(&p, pts, 6);
}
static void SmallLock(Graphics& g, float x, float y, float s, Color ink) {
    SolidBrush b(ink);
    Pen p(ink, max(1.f, s * 0.16f));
    g.DrawArc(&p, x + s * 0.2f, y, s * 0.6f, s * 0.7f, 180.f, 180.f);
    g.FillRectangle(&b, x, y + s * 0.38f, s, s * 0.7f);
}

static void PaintCard(Graphics& g, float x, float y, float w, float h) {
    float sc = Scale(), r = 100 * sc;
    bool bright = BgBright(x, y, w, h) && !S.darkUI;
    Color white = AutoInk(Color(255, 255, 255, 255), bright);
    Color grey = AutoInk(Color(175, 255, 255, 255), bright);
    Color soft = AutoInk(Color(30, 255, 255, 255), bright);
    Pen line(AutoInk(Color(45, 255, 255, 255), bright), max(1.f, sc));
    SolidBrush hi(soft);

    GraphicsPath shape;
    RRPath(shape, x, y, w, h, r);
    bool noHits = g_noHits, inTile = g_inTile;
    float xo = g_xoff, yo = g_yoff;
    g_noHits = true;
    g_inTile = true;  // follows the "Tiles" slider like every other tile
    g_xoff = g_yoff = 0;
    Glass(g, x, y, w, h, r, 1.f, Color(0, 0, 0, 0));
    g_noHits = noHits;
    g_inTile = inTile;
    g_xoff = xo;
    g_yoff = yo;

    float headH = 100 * sc, footH = 94 * sc, useH = g_pop.bt ? 0 : 104 * sc;
    float listH = h - headH - footH - useH;
    const wchar_t* title = g_pop.bt ? L"Bluetooth" : L"Wi-Fi";
    float tw = TextW(g, title, R_TXT, 24 * sc);
    float tx = x + (w - tw - 52 * sc) / 2;
    if (g_pop.bt)
        BtMark(g, tx + 17 * sc, y + headH / 2, 34 * sc, white);
    else
        WifiFan(g, tx + 17 * sc, y + headH / 2, 34 * sc, 4, white);
    Txt(g, title, R_TXT, 24 * sc, FontStyleRegular, white, tx + 50 * sc, y,
        tw + 10 * sc, headH);
    g.DrawLine(&line, x, y + headH, x + w, y + headH);
    auto pill = [&](const RECT& rc, const wchar_t* text, bool enabled) {
        float px = (float)rc.left, py = (float)rc.top;
        float pw = (float)(rc.right - rc.left);
        float ph = (float)(rc.bottom - rc.top);
        GraphicsPath p;
        RRPath(p, px, py, pw, ph, ph / 2);
        if (enabled && PtInRect(&rc, g_hover))
            g.FillPath(&hi, &p);
        g.DrawPath(&line, &p);
        Txt(g, text, R_TXT, 17 * sc, FontStyleRegular, enabled ? white : grey,
            px, py, pw, ph, StringAlignmentCenter);
    };
    bool canStop = g_pop.bt ? g_pop.scanning : !g_pop.stopped;
    g_pop.stopBtn = RectOf(x + 34 * sc, y + 31 * sc, 88 * sc, 38 * sc);
    g_pop.refreshBtn =
        RectOf(x + w - 122 * sc, y + 31 * sc, 88 * sc, 38 * sc);
    pill(g_pop.stopBtn, L"Stop", canStop);
    pill(g_pop.refreshBtn, L"Refresh", true);

    g_pop.list = RectOf(x, y + headH, w, listH);
    g_pop.rows.clear();
    g_pop.disc.clear();
    g_pop.connect = RECT{};
    g_pop.eye = RECT{};
    GraphicsState st = g.Save();
    g.SetClip(RectF(x, y + headH, w, listH));
    float cy = y + headH + 8 * sc - g_pop.scroll, top = cy;
    auto section = [&](const wchar_t* t) {
        Txt(g, t, R_TXT, 18 * sc, FontStyleRegular, grey, x + 30 * sc, cy,
            w - 60 * sc, 46 * sc);
        cy += 46 * sc;
    };
    auto addRow = [&](float rh, int idx) {
        RECT rc = RectOf(x, cy, w, rh), vis;
        if (IntersectRect(&vis, &rc, &g_pop.list)) {
            g_pop.rows.push_back({vis, idx});
            if (PtInRect(&vis, g_hover))
                g.FillRectangle(&hi, x, cy, w, rh);
        }
    };
    int lastSaved = -1;
    for (size_t i = 0; i < g_pop.nets.size(); i++) {
        const PopItem& n = g_pop.nets[i];
        int saved = n.saved;
        if (saved != lastSaved)
            section(g_pop.bt ? (saved ? L"My devices" : L"Nearby devices")
                             : (saved ? L"Saved networks" : L"Other networks"));
        lastSaved = saved;
        float rh = 76 * sc;
        addRow(rh, (int)i);
        if (g_pop.bt)
            BtMark(g, x + 46 * sc, cy + rh / 2, 30 * sc, white);
        else {
            int level = n.signal > 75 ? 4 : n.signal > 50 ? 3
                        : n.signal > 25 ? 2 : 1;
            WifiFan(g, x + 46 * sc, cy + rh / 2 - 2 * sc, 32 * sc, level,
                    white);
            if (n.secure)
                SmallLock(g, x + 56 * sc, cy + rh / 2 + 3 * sc, 9 * sc, white);
        }
        bool canDrop = n.on && !n.le;
        float nx = x + 80 * sc, nw = w - (canDrop ? 240 : 110) * sc;
        if (canDrop) {
            RECT b = RectOf(x + w - 152 * sc, cy + 19 * sc, 126 * sc, 38 * sc);
            RECT vis;
            if (IntersectRect(&vis, &b, &g_pop.list)) {
                pill(b, L"Disconnect", true);
                g_pop.disc.push_back({vis, (int)i});
            }
        }
        std::wstring sub = g_pop.noteFor == n.name ? g_pop.note
                           : n.on                  ? L"Connected"
                                                   : L"";
        if (!sub.empty()) {
            FitTxt(g, n.name, R_TXT, 22 * sc, white, nx, cy + 10 * sc, nw,
                   32 * sc);
            FitTxt(g, sub, R_TXT, 17 * sc, grey, nx, cy + 40 * sc, nw,
                   26 * sc);
        } else
            FitTxt(g, n.name, R_TXT, 22 * sc, white, nx, cy, nw, rh);
        cy += rh;
        if (!g_pop.bt && g_pop.sel == n.name) {  // password box and button
            float fx = x + 40 * sc, fw = w - 208 * sc, fh = 52 * sc;
            float bx = fx + fw + 12 * sc, bw = 116 * sc;
            GraphicsPath field, button;
            RRPath(field, fx, cy, fw, fh, fh / 2);
            g.FillPath(&hi, &field);
            g.DrawPath(&line, &field);
            std::wstring shown =
                g_pop.showPass ? g_pop.pass
                               : std::wstring(g_pop.pass.size(), L'\u2022');
            // keep the end of a long password in view
            float room = fw - 92 * sc;
            while (shown.size() > 1 &&
                   TextW(g, shown, R_TXT, 20 * sc) > room)
                shown.erase(shown.begin());
            Txt(g, g_pop.pass.empty() ? L"Password" : shown, R_TXT, 20 * sc,
                FontStyleRegular, g_pop.pass.empty() ? grey : white,
                fx + 18 * sc, cy, room + 10 * sc, fh);
            g_pop.eye = RectOf(fx + fw - 70 * sc, cy, 62 * sc, fh);
            Txt(g, g_pop.showPass ? L"Hide" : L"Show", R_TXT, 16 * sc,
                FontStyleRegular, grey, fx + fw - 70 * sc, cy, 56 * sc, fh,
                StringAlignmentFar);
            RRPath(button, bx, cy, bw, fh, fh / 2);
            SolidBrush blue(Color(g_pop.pass.empty() ? 130 : 235, 10, 132, 255));
            g.FillPath(&blue, &button);
            Txt(g, L"Connect", R_TXT, 20 * sc, FontStyleRegular,
                Color(255, 255, 255, 255), bx, cy, bw, fh,
                StringAlignmentCenter);
            RECT b = RectOf(bx, cy, bw, fh), f = RectOf(x, cy, w, fh);
            IntersectRect(&g_pop.connect, &b, &g_pop.list);
            if (!IntersectRect(&b, &f, &g_pop.list))
                g_pop.eye = RECT{};
            cy += fh + 16 * sc;
        }
        g.DrawLine(&line, nx, cy, x + w, cy);
    }
    if (g_pop.nets.empty()) {
        bool denied = !g_pop.bt && g_pop.err == ERROR_ACCESS_DENIED;
        if (denied)
            addRow(listH - 16 * sc, -1);
        const wchar_t* msg =
            denied                       ? L"Turn on Location to list networks"
            : g_pop.bt && g_pop.btOff    ? L"Bluetooth is off"
            : g_pop.bt && g_pop.scanning ? L"Searching..."
            : g_pop.bt                   ? L"No devices found"
            : g_pop.scanning             ? L"Searching..."
                                         : L"No networks found";
        Txt(g, msg, R_TXT, 20 * sc, FontStyleRegular, grey, x, y + headH, w,
            listH, StringAlignmentCenter);
    } else if (g_pop.scanning) {
        section(L"Searching...");
    }
    g.Restore(st);
    g_pop.scrollMax = max(0.f, cy - top + 16 * sc - listH);

    float uy = y + headH + listH;
    g.DrawLine(&line, x, uy, x + w, uy);
    if (!g_pop.bt) {  // data usage of the current connection
        auto column = [&](float left, const std::wstring& v,
                          const wchar_t* label) {
            std::wstring num = v.empty() ? L"..." : v, unit;
            size_t sp = num.find(L' ');
            if (sp != std::wstring::npos) {
                unit = num.substr(sp + 1);
                num.resize(sp);
            }
            float nw = TextW(g, num, R_TXT, 32 * sc);
            Txt(g, num, R_TXT, 32 * sc, FontStyleRegular, white, left,
                uy + 18 * sc, nw + 8 * sc, 42 * sc);
            Txt(g, unit, R_TXT, 16 * sc, FontStyleRegular, white,
                left + nw + 6 * sc, uy + 28 * sc, 40 * sc, 30 * sc);
            Txt(g, label, R_TXT, 17 * sc, FontStyleRegular, grey, left,
                uy + 62 * sc, w / 2 - 50 * sc, 26 * sc);
        };
        column(x + 72 * sc, g_useToday, L"Used today");
        column(x + w / 2 + 42 * sc, g_useMonth, L"Used this month");
    }

    float fy = uy + useH;
    g_pop.footer = RectOf(x, fy, w, footH);
    if (useH > 0)
        g.DrawLine(&line, x, fy, x + w, fy);
    if (PtInRect(&g_pop.footer, g_hover)) {
        st = g.Save();
        g.SetClip(&shape);
        g.FillRectangle(&hi, x, fy, w, footH);
        g.Restore(st);
    }
    Txt(g, g_pop.bt ? L"More Bluetooth settings" : L"More Wi-Fi settings",
        R_TXT, 22 * sc, FontStyleRegular, white, x, fy, w, footH,
        StringAlignmentCenter);
}

// how far the pop-up has taken over, 0..1
static float PopupCover() {
    if (!g_pop.open)
        return 0.f;
    float u = 1.f - g_pop.anim;
    return 1.f - u * u * u;
}
static void DrawPopup() {
    if (!g_pop.open || g_swActive || g_anim < 1.f)
        return;
    float sc = Scale(), k = PopupCover();
    float w = 460 * sc, h = 668 * sc;
    float x = floorf((W - w) / 2), y = floorf((H - h) / 2);
    g_pop.card = RectOf(x, y, w, h);
    int pad = (int)(40 * sc);
    int bw = (int)w + 2 * pad, bh = (int)h + 2 * pad;

    // the card is painted off screen, then scaled and faded as one picture
    void* bits = nullptr;
    HDC dc = CreateCompatibleDC(g_presDC);
    HBITMAP bmp = MakeDIB(g_presDC, bw, bh, &bits);
    if (!dc || !bmp) {
        if (bmp)
            DeleteObject(bmp);
        if (dc)
            DeleteDC(dc);
        return;
    }
    HGDIOBJ old = SelectObject(dc, bmp);
    {
        Bitmap surface(bw, bh, bw * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        Graphics g(&surface);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.TranslateTransform(-(x - pad), -(y - pad));
        PaintCard(g, x, y, w, h);
    }
    GdiFlush();
    // grows out of the tile with a slight overshoot
    float p = g_pop.anim - 1.f;
    float back = 1.f + 2.4f * p * p * p + 1.4f * p * p;
    float s = g_pop.closing ? 0.35f + 0.65f * k : 0.35f + 0.65f * back;
    float cx = g_pop.from.x + (W / 2.f - g_pop.from.x) * k;
    float cy = g_pop.from.y + (H / 2.f - g_pop.from.y) * k;
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, (BYTE)std::clamp(k * 255.f, 0.f, 255.f),
                        AC_SRC_ALPHA};
    AlphaBlend(g_presDC, (int)lroundf(cx - bw * s / 2),
               (int)lroundf(cy - bh * s / 2), (int)lroundf(bw * s),
               (int)lroundf(bh * s), dc, 0, 0, bw, bh, bf);
    SelectObject(dc, old);
    DeleteObject(bmp);
    DeleteDC(dc);
}

// ---- input
static void SubmitPassword() {
    for (auto& n : g_pop.nets)
        if (n.name == g_pop.sel) {
            if (g_pop.pass.size() < (n.auth == 9 ? 1u : 8u)) {
                Note(n.name, L"Password needs at least 8 characters");
                return;
            }
            ConnectWifi(n, true);
            return;
        }
}
static void PopupClick(POINT p) {
    if (!PtInRect(&g_pop.card, p)) {
        ClosePopupAnimated();
        return;
    }
    if (PtInRect(&g_pop.footer, p)) {
        bool bt = g_pop.bt;
        CloseWifiPopup();
        HideOverlay(true);
        Open(bt ? L"ms-settings:bluetooth" : L"ms-settings:network-wifi");
        return;
    }
    if (PtInRect(&g_pop.stopBtn, p)) {
        StopSearch();
        return;
    }
    if (PtInRect(&g_pop.refreshBtn, p)) {
        RefreshSearch();
        return;
    }
    for (auto& d : g_pop.disc) {
        if (!PtInRect(&d.first, p) || d.second >= (int)g_pop.nets.size())
            continue;
        const PopItem n = g_pop.nets[d.second];
        if (g_pop.bt)
            DisconnectBt(n);
        else
            DisconnectWifi(n.name);
        return;
    }
    if (PtInRect(&g_pop.eye, p)) {
        g_pop.showPass = !g_pop.showPass;
        return;
    }
    if (PtInRect(&g_pop.connect, p)) {
        SubmitPassword();
        return;
    }
    for (auto& row : g_pop.rows) {
        if (!PtInRect(&row.first, p))
            continue;
        if (row.second < 0) {
            CloseWifiPopup();
            HideOverlay(true);
            Open(L"ms-settings:privacy-location");
            return;
        }
        if (row.second >= (int)g_pop.nets.size())
            return;
        const PopItem n = g_pop.nets[row.second];
        if (n.on)
            return;
        if (g_pop.bt) {
            ConnectBt(n);
            return;
        }
        WipePass();
        // a saved network that just failed asks for the password again
        bool retry = g_pop.noteFor == n.name &&
                     g_pop.note.compare(0, 16, L"Couldn't connect") == 0;
        if (n.saved && !retry) {
            ConnectWifi(n, false);
        } else if (!CanJoinHere(n)) {
            Note(n.name, L"Needs a sign-in: use More Wi-Fi settings");
        } else if (!n.secure) {
            ConnectWifi(n, false);
        } else {
            g_pop.sel = n.name;
            // show the box even for a row at the bottom of the list
            float below = (float)(row.first.top + 150 * Scale()) -
                          g_pop.list.bottom;
            if (below > 0)
                g_pop.scroll += below;
        }
        return;
    }
}
static void TypeChar(wchar_t c) {
    if (g_pop.sel.empty())
        return;
    if (c == L'\r') {
        SubmitPassword();
    } else if (c == L'\b') {
        if (!g_pop.pass.empty())
            g_pop.pass.pop_back();
    } else if (c == 22) {  // Ctrl+V
        if (OpenClipboard(g_hwnd)) {
            HANDLE d = GetClipboardData(CF_UNICODETEXT);
            const wchar_t* s = d ? (const wchar_t*)GlobalLock(d) : nullptr;
            for (int i = 0; s && s[i] >= 32 && g_pop.pass.size() < 63; i++)
                g_pop.pass += s[i];
            if (s)
                GlobalUnlock(d);
            CloseClipboard();
        }
    } else if (c >= 32 && g_pop.pass.size() < 63) {
        g_pop.pass += c;
    }
}

// while the pop-up is open it takes all mouse, wheel and key input
static bool PopupMessage(UINT m, WPARAM w, LPARAM l) {
    POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
    int wheel = 0;
    switch (m) {
        case WM_MOUSEMOVE:
            g_hover = p;
            break;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
            g_pop.pressed = true;
            return true;
        case WM_LBUTTONUP:
            if (g_pop.pressed && !g_pop.closing) {
                g_pop.pressed = false;
                PopupClick(p);
            }
            break;
        case WM_RBUTTONDOWN:
        case WM_RBUTTONDBLCLK:
        case WM_APP_HWHEEL:
        case WM_MOUSEHWHEEL:
            return true;
        case WM_RBUTTONUP:
            if (!PtInRect(&g_pop.card, p))
                ClosePopupAnimated();
            return true;
        case WM_APP_WHEEL:
            wheel = (short)w;
            break;
        case WM_MOUSEWHEEL:
            wheel = GET_WHEEL_DELTA_WPARAM(w);
            break;
        case WM_KEYDOWN:
            if (w == VK_ESCAPE)
                ClosePopupAnimated();
            return true;
        case WM_CHAR:
            if (!g_pop.closing)
                TypeChar((wchar_t)w);
            break;
        default:
            return false;
    }
    g_pop.scroll =
        std::clamp(g_pop.scroll - wheel * 0.6f, 0.f, g_pop.scrollMax);
    if (g_pop.open)
        Present();
    return true;
}

static void Present() {
    if (!g_pageDC || !g_hdrDC || !g_presDC || !g_hwnd)
        return;
    BYTE a = (BYTE)std::clamp((int)(g_anim * 255), 0, 255);
    float sc = Scale();
    int sp = g_sp;
    int yo = g_anim < 1.f ? (int)lroundf((1.f - g_anim) * 60 * sc)
                          : 0;  // content slides down into place
    bool sw = g_swActive && g_oldDC;
    if (sw)
        RenderSwitchFrame();
    BitBlt(g_presDC, 0, 0, W, H, g_bgDC, 0, 0, SRCCOPY);
    BYTE keep = (BYTE)std::clamp(
        (int)lroundf(255.f * (1.f - PopupCover())), 0, 255);
    Blend(g_presDC, 0, 0, W, sp - yo, g_hdrDC, 0, yo, keep);
    int dy = sp - yo, ph = H - sp;
    if (sw) {
        float p = std::clamp(g_swOff / (float)max(1, W), 0.f, 1.f);
        int o = (int)lroundf(g_swOff);
        int xoNew = g_swDir * (W - o);  // new panel slides in over the old one
        int xoOld =
            (int)lroundf(-(float)g_swDir * o *
                         0.3f);  // old one drifts a little and fades out
        BYTE ao = (BYTE)std::clamp((int)lroundf(255.f * (1.f - p)), 0, 255);
        BYTE an =
            (BYTE)std::clamp((int)lroundf(255.f * min(1.f, p * 2.2f)), 0, 255);
        auto bx = [&](HDC src, int xo, BYTE al) {
            int dx = max(xo, 0), sx = max(-xo, 0), wv = W - abs(xo);
            Blend(g_presDC, dx, dy, wv, ph, src, sx, sp, al);
        };
        bx(g_oldDC, xoOld, ao);
        bx(g_pageDC, xoNew, an);
    } else {
        Blend(g_presDC, 0, dy, W, ph, g_pageDC, 0, sp, keep);
    }
    if (!g_pop.open) {
        DrawSpotlight();
        DrawTooltip();
    }
    DrawPopup();
    PushDC(g_presDC, a);
}
static void Render() {
    RenderScene();
    Present();
}

// ---------------------------------------------------------------- show / hide
static void FinishHide() {
    if (g_hiding)
        return;  // hiding the window triggers WM_ACTIVATE, which would call
                 // this again: run only once
    g_hiding = true;
    g_visible = false;  // set first, so WM_ACTIVATE (sent by ShowWindow below)
                        // sees a panel that is already closed
    KillTimer(g_hwnd, T_ANIM);
    KillTimer(g_hwnd, T_STATS);
    KillTimer(g_hwnd, T_LONG);
    KillTimer(g_hwnd, T_SW);
    KillTimer(g_hwnd, T_NOTIF);
    KillTimer(g_hwnd, T_REQ);
    KillTimer(g_hwnd, T_MEDIA);
    KillTimer(g_hwnd, T_MQ);
    KillTimer(g_hwnd, T_LIVE);
    KillTimer(g_hwnd, T_SLHOLD);
    KillTimer(g_hwnd, T_SLANIM);
    KillTimer(g_hwnd, T_ICON);
    KillTimer(g_hwnd, T_BR);
    CloseWifiPopup();
    TipHide();
    g_tipShow = false;
    ShowWindow(g_hwnd, SW_HIDE);
    FreeBuffers();
    g_anim = 0;
    g_down = false;
    g_moved = false;
    g_sliderDrag = false;
    g_activated = false;
    g_swActive = false;
    g_swAuto = false;
    g_swDragging = false;
    g_pageDrag = false;
    g_resizing = false;
    g_rDrag = false;
    g_dragIdx = -1;
    g_dragMember = -1;
    g_bgSlide = false;
    g_slIdx = -1;
    g_xoff = 0;
    g_nDragId = 0;
    g_nSwiping = false;
    g_closeTick = GetTickCount();
    g_notifs.erase(std::remove_if(g_notifs.begin(), g_notifs.end(),
                                  [](const Notif& n) { return n.dying != 0; }),
                   g_notifs.end());
    for (auto& n : g_notifs)
        n.off = 0;
    g_wsUid = 0;
    g_gCard = 0;
    // torch: when the flashlight tile closed the panel the white window takes
    // over, otherwise (the panel closed for any other reason) the torch is
    // switched off
    bool showFlash = g_torch && g_flashOnHide;
    if (g_torch && !showFlash) {
        g_torch = false;
        g_state[L"flashlight"] = 0;
    }
    g_flashOnHide = false;
    g_hiding = false;
    if (showFlash)
        ShowFlashWindow();
}
static void HideOverlay(bool immediate) {
    if (!g_visible)
        return;
    if (GetCapture() == g_hwnd)
        ReleaseCapture();
    if (immediate) {
        FinishHide();
        return;
    }
    CloseWifiPopup();
    g_animTarget = 0;
    g_animStart = GetTickCount();
    g_animFrom = g_anim;
    SetTimer(g_hwnd, T_ANIM, 15, nullptr);
}
static void ShowOverlay(POINT pt, int openDir) {
    if (!g_visible) {
        if (g_flash) {
            g_torch = false;
            g_state[L"flashlight"] = 0;
            DestroyWindow(g_flash);
        }  // opening the panel turns the torch off
        HMONITOR hm = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = {sizeof mi};
        GetMonitorInfoW(hm, &mi);
        g_mon = mi.rcMonitor;
        g_monHandle = hm;
        W = g_mon.right - g_mon.left;
        H = g_mon.bottom - g_mon.top;
        BuildBackdrop();
        g_cacheDirty = true;  // the refracted desktop copy changed, so every
                              // glass sprite is rebuilt
        // which panel opens first (Android-style split on either side of the
        // notch)
        bool leftHalf = pt.x < g_mon.left + W / 2;
        g_mode = 0;
        if (S.openMode == 1)
            g_mode = leftHalf
                         ? 1
                         : 0;  // right = control center, left = notifications
        else if (S.openMode == 2)
            g_mode = leftHalf
                         ? 0
                         : 1;  // left = control center, right = notifications
        if (S.merge)
            g_mode = 0;
        g_edit = false;
        g_nscroll = 0;
        g_escroll = 0;
        g_sl.clear();
        g_anim = 0;
        g_dragIdx = -1;
        g_dragMember = -1;
        g_swActive = false;
        g_swAuto = false;
        if (g_instantOpen) {
            g_anim = 1.f;
            g_mode = 0;
        }  // coming back from the torch: control center, in place, no slide-in
        g_swDragging = false;
        g_pageDrag = false;
        g_resizing = false;
        g_slIdx = -1;
        g_xoff = 0;
        g_openDir = openDir;
        g_openTick = GetTickCount();
        g_lastSwDir = 0;
        g_lastZoneDir = 0;
        // Excluded from screen captures only when the user asked for it ("Hide
        // from screenshots") or when live refraction is on (it re-grabs the
        // desktop and must not capture the panel itself). Otherwise the panel
        // can be screenshotted and recorded normally.
        bool excl = S.noCapture || (S.live && S.refr > 0);
        SetWindowDisplayAffinity(
            g_hwnd, excl ? 0x11 /*WDA_EXCLUDEFROMCAPTURE*/ : 0 /*WDA_NONE*/);
        RefreshStates();
        SetWindowPos(g_hwnd, HWND_TOPMOST, g_mon.left, g_mon.top, W, H,
                     SWP_NOACTIVATE);
        g_visible = true;
        Render();
        ShowWindow(g_hwnd, SW_SHOWNA);
        INPUT input{};  // allows to take the focus, so that Esc works
        SendInput(1, &input, sizeof(INPUT));
        SetForegroundWindow(g_hwnd);
        SetFocus(g_hwnd);
        StartMedia();
        SetTimer(g_hwnd, T_MEDIA, 6000, nullptr);
        if (S.live && S.refr > 0)
            SetTimer(g_hwnd, T_LIVE, 1000 / S.liveHz, nullptr);
    }
    g_instantOpen = false;
    g_flashOnHide = false;
    g_animTarget = 1;
    g_animStart = GetTickCount();
    g_animFrom = g_anim;
    SetTimer(g_hwnd, T_ANIM, 15, nullptr);
    SetTimer(g_hwnd, T_STATS, 1000, nullptr);
}

// ---------------------------------------------------------------- input
static void SliderFromPoint(int x, int y) {
    if (g_slIdx < 0 || g_slIdx >= (int)g_items.size())
        return;
    const RECT& r = g_slRect;
    float w = (float)(r.right - r.left), hh = (float)(r.bottom - r.top);
    if (w < 1 || hh < 1)
        return;
    float v = hh >= w ? 1 - (y - r.top) / hh : (x - r.left) / w;
    g_sliderVal = std::clamp((int)lroundf(v * 100), 0, 100);
    const std::wstring& id = g_items[g_slIdx].id;
    g_state[id] = g_sliderVal;
    if (id == L"volume") {
        AudioSetVol(g_sliderVal);
        g_state[L"mute"] = g_sliderVal == 0 ? 1 : 0;
        if (g_sliderVal > 0)
            g_volPrev = g_sliderVal;
    }
}
static void FinishSlider() {
    if (g_slIdx < 0 || g_slIdx >= (int)g_items.size())
        return;
    const std::wstring& id = g_items[g_slIdx].id;
    if (id == L"brightness") {
        SetBrightness(g_brightMode, g_sliderVal);
    }
}
static int HitTest(int x, int y) {
    POINT p = {x, y};
    for (int i = (int)g_hits.size() - 1; i >= 0; i--) {
        int t = g_hits[i].type;
        bool header = t == HIT_GEAR || t == HIT_PENCIL || t == HIT_MORE ||
                      t == HIT_BATTERY || (t >= HIT_DARKUI && t <= HIT_BGAPPS);
        if ((y >= g_sp || header) && PtInRect(&g_hits[i].r, p))
            return i;
    }
    return -1;
}
static Notif* NotifById(uint32_t uid) {
    for (auto& n : g_notifs)
        if (uid && n.uid == uid)
            return &n;
    return nullptr;
}
static uint32_t CardAt(POINT p) {  // p in panel coordinates
    for (int i = (int)g_hits.size() - 1; i >= 0; i--)
        if (g_hits[i].type == HIT_NOTIF && PtInRect(&g_hits[i].r, p) &&
            g_hits[i].idx < (int)g_notifs.size())
            return g_notifs[g_hits[i].idx].uid;
    return 0;
}
// amount > 0 moves the card right. Returns true when the input was used on a
// card.
static bool WheelNotif(int amount, POINT p) {
    DWORD now = GetTickCount();
    if (now - g_wsT > 300) {
        g_wsUid = 0;
        g_wsAcc = 0;
        g_wsDone = false;
    }
    if (!g_wsUid) {
        g_wsUid = CardAt(p);
        if (!g_wsUid)
            return false;
    }
    g_wsT = now;
    Notif* n = NotifById(g_wsUid);
    if (g_wsDone || !n || n->dying)
        return true;  // one card per scroll gesture
    g_wsAcc += amount;
    n->off = g_wsAcc / 120.f * NColW(Scale()) * 0.3f;
    if (fabsf(g_wsAcc) >= 120) {
        n->dying = g_wsAcc > 0 ? 1 : -1;
        g_wsDone = true;
    }
    SetTimer(g_hwnd, T_NOTIF, 15, nullptr);
    return true;
}
// clear all: the cards slide right and fade out one after another
static void ClearAllNotifs() {
    int k = 0;
    for (auto& n : g_notifs) {
        n.dying = 1;
        n.clearing = true;
        n.delay = min(k++, 8) * 3;
    }
    if (!g_notifs.empty())
        SetTimer(g_hwnd, T_NOTIF, 15, nullptr);
}
static void ShowMore() {
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 1, L"Reset tile layout");
    AppendMenuW(m, MF_STRING, 2, L"Clear notifications");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 3, L"Close");
    POINT p;
    GetCursorPos(&p);
    SetForegroundWindow(g_hwnd);
    int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, p.x, p.y, 0,
                             g_hwnd, nullptr);
    DestroyMenu(m);
    if (cmd == 1) {
        ParseLayout(DEFAULT_LAYOUT);
        SaveLayout();
    } else if (cmd == 2)
        ClearAllNotifs();
    else if (cmd == 3)
        HideOverlay(false);
}

static void RightClick(const Hit& h) {
    if (g_edit)
        return;
    std::wstring id;
    if (h.type == HIT_GMEMBER)
        id = DEFS[h.sub].id;
    else if (h.type == HIT_TILE && h.idx >= 0 && h.idx < (int)g_items.size())
        id = g_items[h.idx].id;
    if (id == L"wifi" || id == L"bluetooth")
        OpenPopup(id == L"bluetooth", h.r);
    else if (id == L"netspeed" || h.type == HIT_NETDATA) {
        QueryUsage();
    }
}
static void OnClick(const Hit& h) {
    switch (h.type) {
        case HIT_GEAR:
            HideOverlay(true);
            Open(L"ms-settings:");
            break;
        case HIT_BATTERY:
            HideOverlay(true);
            Open(L"ms-settings:batterysaver");
            break;
        case HIT_PENCIL:
            g_edit = !g_edit;
            g_escroll = 0;
            break;
        case HIT_MORE:
            ShowMore();
            break;
        case HIT_TILE:
            if (!g_edit && h.idx >= 0 && h.idx < (int)g_items.size() &&
                !IsGrp(g_items[h.idx])) {
                const Def* d = FindDef(g_items[h.idx].id);
                if (d && d->kind != K_MEDIA && d->kind != K_SLIDER)
                    Activate(g_items[h.idx].id);
            }
            break;
        case HIT_SLICON:  // volume icon = mute / unmute, brightness icon =
                          // automatic brightness
            if (!g_edit && h.idx >= 0 && h.idx < (int)g_items.size()) {
                StartIconAnim(g_items[h.idx].id);
                if (g_items[h.idx].id == L"volume")
                    ToggleMuteRender();
                else if (g_items[h.idx].id == L"brightness")
                    ToggleAutoBright();
            }
            break;
        case HIT_GMEMBER:
            if (!g_edit)
                Activate(DEFS[h.sub].id);
            break;
        case HIT_WIFITXT:
            if (!g_edit)
                Activate(L"wifi");
            break;  // the network name next to the Wi-Fi button toggles Wi-Fi
                    // too
        case HIT_REMOVE:
            g_items.erase(g_items.begin() + h.idx);
            SaveLayout();
            break;
        case HIT_DISSOLVE: {
            if (h.idx >= 0 && h.idx < (int)g_items.size() &&
                IsGrp(g_items[h.idx])) {
                std::vector<std::wstring>
                    mem;  // members leave the group in their visual order
                {
                    Item gc = g_items[h.idx];
                    FixSlots(gc);
                    std::vector<int> ord(gc.m.size());
                    for (size_t k = 0; k < ord.size(); k++)
                        ord[k] = (int)k;
                    std::sort(ord.begin(), ord.end(),
                              [&](int a, int b) { return gc.s[a] < gc.s[b]; });
                    for (int k : ord)
                        mem.push_back(gc.m[k]);
                }
                g_items.erase(g_items.begin() + h.idx);
                int at = h.idx;
                for (auto& mid : mem)
                    g_items.insert(g_items.begin() + at++, Item{mid, 1, 1});
                SaveLayout();
            }
            break;
        }
        case HIT_RESIZE:
            break;  // handled by dragging
        case HIT_ADD:
            g_items.push_back(
                Item{DEFS[h.idx].id, DEFS[h.idx].w, DEFS[h.idx].h});
            SaveLayout();
            break;
        case HIT_RESET:
            ParseLayout(DEFAULT_LAYOUT);
            SaveLayout();
            break;
        case HIT_DONE:
            g_edit = false;
            g_escroll = 0;
            break;
        case HIT_NAMES:
            S.names = !S.names;
            USet(L"uiNames",
                           S.names ? 1 : 0);  // remembered, off by default
            break;
        case HIT_MERGE:
            S.merge = !S.merge;
            USet(L"uiMerge",
                           S.merge ? 1 : 0);  // remembered, off by default
            g_mode = 0;
            g_escroll = 0;
            break;
        case HIT_DARKUI:
        case HIT_ADAPT: {
            bool& v = h.type == HIT_DARKUI ? S.darkUI : S.adaptive;
            v = !v;
            USet(h.type == HIT_DARKUI ? L"uiDark" : L"uiAdaptive",
                           v ? 1 : 0);
            ApplyBackdrop();
            ClearGlass();
            break;
        }
        case HIT_BGAPPS: {
            HMENU menu = CreatePopupMenu();
            for (auto& a : g_bgApps)
                AppendMenuW(menu, MF_STRING, 1, a.c_str());
            PopupAtCursor(menu);
            break;
        }
        case HIT_CLEAR:
            ClearAllNotifs();
            break;
        case HIT_NOTIF:
            if (h.idx >= 0 && h.idx < (int)g_notifs.size()) {
                std::wstring app = g_notifs[h.idx].app;
                g_notifs.erase(g_notifs.begin() + h.idx);
                HideOverlay(true);
                LaunchApp(app);
            }
            break;
        case HIT_MPREV:
            MediaKey(VK_MEDIA_PREV_TRACK);
            SetTimer(g_hwnd, T_MQ, 700, nullptr);
            break;
        case HIT_MPLAY:
            MediaKey(VK_MEDIA_PLAY_PAUSE);
            if (g_media.has)
                g_media.playing =
                    !g_media.playing;  // only flip the icon when there really
                                       // is a session
            SetTimer(g_hwnd, T_MQ, 900, nullptr);
            break;
        case HIT_MNEXT:
            MediaKey(VK_MEDIA_NEXT_TRACK);
            SetTimer(g_hwnd, T_MQ, 700, nullptr);
            break;
    }
    if (g_visible)
        Render();  // nothing to draw when the click closed the panel
}

// panel switching: both panels are drawn live every frame (RenderSwitchFrame)
// at an offset that depends on g_swOff (0..W), which is driven by the wheel /
// touchpad (animated) or by the mouse (follows the cursor). There are only two
// panels, so switching always toggles to the other one: you can keep swiping in
// either direction forever. The old page's state is remembered so it can be
// drawn (and restored if the swipe is cancelled).
static void BeginSwitch(int dir) {
    EnsureOld();
    GdiFlush();
    BitBlt(g_oldDC, 0, 0, W, H, g_pageDC, 0, 0,
           SRCCOPY);  // snapshot of the page we are leaving
    g_swWasEdit = g_edit;
    g_swPrevScroll = g_nscroll;
    g_edit = false;
    g_escroll = 0;
    g_mode ^= 1;
    if (g_mode == 1)
        g_nscroll = 0;
    RenderScene();  // the page we are entering (rendered once)
    g_swDir = dir;
    g_swOff = 0;
    g_swActive = true;
    g_swAuto = false;
}
static void StartAutoSwitch(float to) {
    g_swAuto = true;
    g_swFrom = g_swOff;
    g_swTo = to;
    g_swT0 = GetTickCount();
    SetTimer(g_hwnd, T_SW, 15, nullptr);
}
static void EndSwitch(bool commit) {
    KillTimer(g_hwnd, T_SW);
    g_swActive = false;
    g_swAuto = false;
    g_swDragging = false;
    if (commit)
        g_lastSwDir = g_swDir;
    if (!commit) {  // slid back: restore the page we started from
        g_mode ^= 1;
        g_edit = g_swWasEdit;
        g_nscroll = g_swPrevScroll;
    }
    RenderScene();  // the page at its final, unshifted position (also rebuilds
                    // the hit areas)
    Present();
}
static void StartWheelSwitch(int dir) {
    BeginSwitch(dir);
    StartAutoSwitch((float)W);
    Present();
}

// sign of the wheel delta while two fingers move DOWN on the touchpad (fallback
// path for touchpads that deliver ordinary mouse-wheel messages)
static int DownSign() {
    return S.tpInvert ? -1 : 1;
}

// Set once the precision touchpad has reported through raw input. The raw path
// then owns all touchpad gestures, and wheel messages that come from the
// touchpad (non-multiples of 120) are ignored.
static std::atomic<bool> g_ptpActive;
static std::atomic<DWORD> g_rawTick;
static bool FromTouchpad() {
    return g_ptpActive && GetTickCount() - g_rawTick < 1500;
}

static void OnWheel(int delta, POINT pt) {
    if (g_animTarget == 0 || !delta)
        return;  // closing
    if ((delta % 120) && FromTouchpad())
        return;
    DWORD now = GetTickCount();
    int x = pt.x - g_mon.left, y = pt.y - g_mon.top;
    float gx, cell;
    int rows;
    GridGeom(Scale(), rows, cell, gx);
    float edge = g_mode == 1 ? (W - NColW(Scale())) / 2 : gx;
    bool side = x < edge || x > W - edge;
    // a new gesture starts after a short pause (touchpads send many small
    // deltas, plus inertia)
    static DWORD lastT;
    static int acc;
    static bool armed = true, moved = false;
    if (now - lastT > 350) {
        acc = 0;
        armed = true;
        moved = false;
    }
    lastT = now;
    if (acc != 0 && (delta > 0) != (acc > 0))
        acc = 0;
    acc += delta;
    int sgn = delta > 0 ? 1 : -1;  // +1 = wheel up
    int closeSgn =
        g_openDir ? -g_openDir : 1;  // close = opposite of the opening scroll
    // a touchpad swipe up always closes
    bool closeDir =
        sgn == closeSgn || ((delta % 120) != 0 && sgn == -DownSign());
    bool settled = g_anim >= 1.f && now - g_openTick >= 700 && !g_swActive;
    bool enough = abs(acc) >= 100;
    // top edge: only the closing direction does something
    if (y < S.trigger) {
        if (armed && enough && closeDir && settled) {
            armed = false;
            HideOverlay(false);
        }
        return;
    }
    // still opening: never start a second animation on top of the first one
    if (!settled)
        return;
    if ((g_mode == 1 || S.merge) && !g_edit) {
        POINT cp = {x, y};
        if (FromTouchpad() && CardAt(cp))
            return;  // the raw touchpad path moves the card
        if (WheelNotif(-delta, cp))
            return;  // wheel down = right, wheel up = left
    }
    if (side && !S.merge) {
        if (armed && enough) {
            armed = false;
            acc = 0;
            // on either side margin: scroll forward = move right (the next
            // panel enters from the right), backward = move left
            StartWheelSwitch(sgn > 0 ? 1 : -1);
        }
        return;
    }
    if (g_mode == 0 &&
        (g_edit ||
         S.merge)) {  // edit mode and the merged page scroll instead of closing
        float prevE = g_escroll;
        g_escroll = std::clamp(g_escroll - delta * 0.6f, 0.f, g_emax);
        if (g_escroll != prevE) {
            moved = true;
            Render();
        } else if (!g_edit && armed && !moved && enough && closeDir) {
            armed = false;
            HideOverlay(false);
        }
        return;
    }
    if (g_mode == 1) {
        float sc = Scale(), prev = g_nscroll;
        g_nscroll = std::clamp(g_nscroll - delta * 0.6f, 0.f, NMax(sc));
        if (g_nscroll != prev)
            moved = true;
        else if (armed && !moved && enough && closeDir) {
            armed = false;
            HideOverlay(false);
            return;
        }
        Render();
    } else if (armed && enough && closeDir) {
        armed = false;
        HideOverlay(false);
    }
}
// two-finger left / right swipe (wheel fallback): always toggles to the other
// panel (endless)
static void OnHWheel(int delta) {
    if (g_visible && g_animTarget == 1 && g_anim >= 1.f && !g_swActive &&
        !g_edit && (g_mode == 1 || S.merge)) {
        POINT cp;
        GetCursorPos(&cp);
        cp.x -= g_mon.left;
        cp.y -= g_mon.top;
        if (FromTouchpad() && CardAt(cp))
            return;
        if (WheelNotif(delta, cp))
            return;
    }
    if (S.merge)
        return;
    if (g_animTarget == 0 || !delta)
        return;
    if ((delta % 120) && FromTouchpad())
        return;
    DWORD now = GetTickCount();
    static DWORD lastT;
    static int acc;
    static bool armed = true;
    if (now - lastT > 350) {
        acc = 0;
        armed = true;
    }
    lastT = now;
    if (acc != 0 && (delta > 0) != (acc > 0))
        acc = 0;
    acc += delta;
    if (!armed || abs(acc) < 100)
        return;
    if (g_anim < 1.f || now - g_openTick < 400 || g_swActive)
        return;
    armed = false;
    acc = 0;
    int dir = ((delta > 0) != S.tpInvert)
                  ? 1
                  : -1;  // 1 = new page enters from the right
    StartWheelSwitch(dir);
}

// ---------------------------------------------------------------- precision
// touchpad (raw HID input) Windows does not pass precision-touchpad scrolling
// to low-level mouse hooks, so the touchpad is read directly: the HID report
// carries the position of every finger. The swipe direction is the real finger
// direction and does not depend on the "scroll direction" setting of Windows.
struct TPt {
    float x, y;
};
struct PtpDev {
    std::vector<BYTE> pre;  // preparsed HID data
    bool ok = false;
    std::vector<USHORT>
        links;             // link collection of every finger slot in the report
    float rx = 1, ry = 1;  // logical range of X and Y
};
static std::map<HANDLE, PtpDev> g_ptp;
static PtpDev* GetPtp(HANDLE dev) {
    auto it = g_ptp.find(dev);
    if (it != g_ptp.end())
        return it->second.ok ? &it->second : nullptr;
    PtpDev& d = g_ptp[dev];
    UINT n = 0;
    if (GetRawInputDeviceInfoW(dev, RIDI_PREPARSEDDATA, nullptr, &n) != 0 || !n)
        return nullptr;
    d.pre.resize(n);
    if (GetRawInputDeviceInfoW(dev, RIDI_PREPARSEDDATA, d.pre.data(), &n) ==
        (UINT)-1)
        return nullptr;
    HIDP_CAPS caps = {};
    PHIDP_PREPARSED_DATA pp = (PHIDP_PREPARSED_DATA)d.pre.data();
    if (HidP_GetCaps(pp, &caps) != HIDP_STATUS_SUCCESS ||
        caps.UsagePage != 0x0D || caps.Usage != 0x05)
        return nullptr;
    USHORT cnt = caps.NumberInputValueCaps;
    if (!cnt)
        return nullptr;
    std::vector<HIDP_VALUE_CAPS> vc(cnt);
    if (HidP_GetValueCaps(HidP_Input, vc.data(), &cnt, pp) != HIDP_STATUS_SUCCESS)
        return nullptr;
    int reportId =
        -1;  // the report that carries the contact count is the touch report
    for (USHORT i = 0; i < cnt; i++)
        if (!vc[i].IsRange && vc[i].UsagePage == 0x0D &&
            vc[i].NotRange.Usage == 0x54) {
            reportId = vc[i].ReportID;
            break;
        }
    if (reportId < 0)
        return nullptr;
    for (USHORT i = 0; i < cnt; i++) {
        const HIDP_VALUE_CAPS& v = vc[i];
        if (v.IsRange || v.UsagePage != 0x01 || v.ReportID != reportId)
            continue;
        if (v.NotRange.Usage == 0x30) {
            if (std::find(d.links.begin(), d.links.end(), v.LinkCollection) ==
                d.links.end())
                d.links.push_back(v.LinkCollection);
            if (v.LogicalMax > 0)
                d.rx = (float)v.LogicalMax;
        } else if (v.NotRange.Usage == 0x31) {
            if (v.LogicalMax > 0)
                d.ry = (float)v.LogicalMax;
        }
    }
    std::sort(d.links.begin(), d.links.end());
    d.ok = !d.links.empty();
    return d.ok ? &d : nullptr;
}

// gesture state (two fingers on the touchpad)
static bool g_gActive, g_gFired, g_gStartAtEnd;
static float g_gx0, g_gy0, g_gLy;
static bool IsBlankDesktop(POINT pt);
static bool TouchpadMayOpen(POINT pt) {
    if (S.tpZone == 1)
        return true;
    HMONITOR hm = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {sizeof mi};
    if (GetMonitorInfoW(hm, &mi) && pt.y < mi.rcMonitor.top + S.trigger)
        return true;
    return IsBlankDesktop(pt);
}
// called once per complete touchpad frame with every finger that is touching
// the pad
static void TouchFrame(const std::vector<TPt>& f, float rx, float ry) {
    if (!S.tpSwipe)
        return;
    int n = (int)f.size();
    DWORD now = GetTickCount();
    g_ptpActive = true;
    if (n >= 1)
        g_rawTick = now;
    if (g_pop.open)
        return;  // no panel gestures behind the pop-up
    if (n != 2) {
        g_gActive = false;
        return;
    }
    float cx = (f[0].x + f[1].x) / (2 * rx),
          cy = (f[0].y + f[1].y) / (2 * ry);  // centre of the two fingers, 0..1
    if (!g_gActive) {
        g_gActive = true;
        g_gFired = false;
        g_gCard = 0;
        if (g_visible && !g_swActive && !g_edit && (g_mode == 1 || S.merge)) {
            POINT cp;
            GetCursorPos(&cp);
            cp.x -= g_mon.left;
            cp.y -= g_mon.top;
            g_gCard = CardAt(cp);
        }
        g_gx0 = cx;
        g_gy0 = cy;
        g_gLy = cy;
        g_gStartAtEnd = g_mode == 0 ? (!S.merge || g_escroll >= g_emax - 1.f)
                                    : g_nscroll >= NMax(Scale()) - 1.f;
        return;
    }
    float dx = cx - g_gx0, dy = cy - g_gy0;
    if (g_gCard && g_visible) {  // two fingers over a notification: it follows
                                 // them sideways
        float mv = fabsf(dx) > fabsf(dy) ? dx : dy;
        Notif* c = NotifById(g_gCard);
        if (!g_gFired && c && !c->dying && fabsf(mv) > 0.015f) {
            g_wsUid = g_gCard;
            g_wsT = now;
            c->off = mv / 0.10f * NColW(Scale()) * 0.3f;
            if (fabsf(mv) > 0.10f) {
                c->dying = mv > 0 ? 1 : -1;
                g_gFired = true;
            }
            SetTimer(g_hwnd, T_NOTIF, 15, nullptr);
        }
        g_gLy = cy;
        return;
    }
    bool settled = g_visible && g_animTarget == 1 && g_anim >= 1.f &&
                   now - g_openTick >= 500 && !g_swActive;
    // notifications follow the fingers while they scroll
    if (settled && g_mode == 1) {
        float d = (cy - g_gLy) * (S.tpInvert ? -1.f : 1.f);
        float prev = g_nscroll;
        g_nscroll = std::clamp(g_nscroll - d * H * 1.6f, 0.f, NMax(Scale()));
        static DWORD lastR;
        if (g_nscroll != prev && now - lastR >= 16) {
            lastR = now;
            Render();
        }
    } else if (settled && g_mode == 0 && (g_edit || S.merge)) {
        float d = (cy - g_gLy) * (S.tpInvert ? -1.f : 1.f);
        float prev = g_escroll;
        g_escroll = std::clamp(g_escroll - d * H * 1.6f, 0.f, g_emax);
        static DWORD lastE;
        if (g_escroll != prev && now - lastE >= 16) {
            lastE = now;
            Render();
        }
    }
    g_gLy = cy;
    if (g_gFired)
        return;
    bool vert = fabsf(dy) > 0.10f && fabsf(dy) > fabsf(dx) * 1.3f;
    bool horz = fabsf(dx) > 0.10f && fabsf(dx) > fabsf(dy) * 1.3f;
    bool down =
        (dy > 0) != S.tpInvert;  // fingers moved towards the user = "down"
    if (vert) {
        if (!g_visible) {
            if (!down)
                return;  // swiping up with nothing open is a normal page scroll
            g_gFired = true;  // decide once per gesture
            POINT pt;
            GetCursorPos(&pt);
            if (now - g_closeTick > 400 && TouchpadMayOpen(pt))
                ShowOverlay(pt, 1);
        } else if (settled && !down && !g_edit && g_gStartAtEnd) {
            g_gFired = true;
            HideOverlay(false);
        }
    } else if (horz && settled && !S.merge) {
        g_gFired = true;
        StartWheelSwitch(
            dx < 0
                ? 1
                : -1);  // fingers left = the other panel enters from the right
    }
}
static void OnRawInput(HRAWINPUT hri) {
    if (!S.tpSwipe)
        return;
    UINT sz = 0;
    if (GetRawInputData(hri, RID_INPUT, nullptr, &sz, sizeof(RAWINPUTHEADER)) !=
            0 ||
        !sz)
        return;
    std::vector<BYTE> buf(sz);
    if (GetRawInputData(hri, RID_INPUT, buf.data(), &sz,
                        sizeof(RAWINPUTHEADER)) != sz)
        return;
    RAWINPUT* ri = (RAWINPUT*)buf.data();
    if (ri->header.dwType != RIM_TYPEHID)
        return;
    PtpDev* d = GetPtp(ri->header.hDevice);
    if (!d)
        return;
    static int remaining = 0;
    static std::vector<TPt> frame;
    ULONG rsz = ri->data.hid.dwSizeHid;
    for (DWORD i = 0; i < ri->data.hid.dwCount; i++) {
        PCHAR rep = (PCHAR)(ri->data.hid.bRawData + (size_t)i * rsz);
        ULONG cc = 0;
        PHIDP_PREPARSED_DATA pp = (PHIDP_PREPARSED_DATA)d->pre.data();
        if (HidP_GetUsageValue(HidP_Input, 0x0D, 0, 0x54, &cc, pp, rep, rsz) !=
            HIDP_STATUS_SUCCESS)
            continue;
        if (cc > 0) {
            remaining = (int)cc;
            frame.clear();
        }  // first report of a frame: contact count
        else if (remaining <= 0) {
            frame.clear();
            TouchFrame(frame, d->rx, d->ry);
            continue;
        }  // nobody on the pad
        int valid = min(remaining, (int)d->links.size());
        remaining -= valid;
        for (int k = 0; k < valid; k++) {
            USHORT link = d->links[k];
            ULONG x = 0, y = 0;
            if (HidP_GetUsageValue(HidP_Input, 0x01, link, 0x30, &x, pp, rep,
                                   rsz) != HIDP_STATUS_SUCCESS)
                continue;
            if (HidP_GetUsageValue(HidP_Input, 0x01, link, 0x31, &y, pp, rep,
                                   rsz) != HIDP_STATUS_SUCCESS)
                continue;
            USHORT us[16];
            ULONG ul = 16;
            bool tip = true;  // if the tip switch cannot be read, trust the
                              // contact count
            if (HidP_GetUsages(HidP_Input, 0x0D, link, us, &ul, pp, rep,
                               rsz) == HIDP_STATUS_SUCCESS) {
                tip = false;
                for (ULONG q = 0; q < ul; q++)
                    if (us[q] == 0x42)
                        tip = true;
            }
            if (tip)
                frame.push_back({(float)x, (float)y});
        }
        if (remaining <= 0)
            TouchFrame(frame, d->rx, d->ry);
    }
}

static Notif* FindN(uint32_t uid) {
    if (!uid)
        return nullptr;
    for (auto& n : g_notifs)
        if (n.uid == uid)
            return &n;
    return nullptr;
}
static bool SameHit(const Hit& a, const Hit& b) {
    return a.type == b.type && a.idx == b.idx && a.sub == b.sub &&
           a.pos == b.pos;
}

// windows that were moved away, so that they can be put back
struct Moved {
    RECT r;
    int kind;  // 1 toast, 2 shell flyout
};
static std::map<HWND, Moved> g_movedWindows;

static void OffScreen(HWND h, int kind) {
    RECT r;
    if (!GetWindowRect(h, &r) || r.left <= -20000)
        return;
    g_movedWindows[h] = Moved{r, kind};
    SetWindowPos(h, nullptr, -32000, -32000, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_ASYNCWINDOWPOS);
}
static void RestoreOffScreen(bool toasts, bool flyouts) {
    for (auto it = g_movedWindows.begin(); it != g_movedWindows.end();) {
        if (it->second.kind == 1 ? !toasts : !flyouts) {
            ++it;
            continue;
        }
        RECT now;
        if (GetWindowRect(it->first, &now) && now.left <= -20000) {
            SetWindowPos(it->first, nullptr, it->second.r.left,
                         it->second.r.top, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                             SWP_ASYNCWINDOWPOS);
        }
        it = g_movedWindows.erase(it);
    }
}

static void UpdateLocationHook();
static void OnDesktopClick(POINT pt, DWORD time);
static bool IsBlankDesktop(POINT pt);
static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_MOUSEMOVE || (m >= WM_LBUTTONDOWN && m <= WM_MOUSEHWHEEL) ||
        m == WM_APP_WHEEL || m == WM_APP_HWHEEL || m == WM_INPUT)
        g_userTick = GetTickCount();
    if ((m > WM_MOUSEMOVE && m <= WM_MOUSEHWHEEL) || m == WM_APP_WHEEL ||
        m == WM_APP_HWHEEL || m == WM_KEYDOWN)
        TipHide();
    if (g_pop.open && g_visible && PopupMessage(m, w, l))
        return 0;
    switch (m) {
        case WM_APP_SHOW: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            ShowOverlay(p, w == 1 ? 1 : -1);
            return 0;
        }
        case WM_APP_WHEEL:
            if (g_visible)
                OnWheel((short)w, POINT{GET_X_LPARAM(l), GET_Y_LPARAM(l)});
            return 0;
        case WM_APP_SETTINGS:
        {
            // drop an edit-mode value only when its own setting changed
            int tint = std::clamp(Wh_GetIntSetting(L"tintOpacity"), 0, 255);
            int blur = std::clamp(Wh_GetIntSetting(L"blurStrength"), 0, 10);
            if (tint != g_setTint) {
                Wh_DeleteValue(UKey(L"uiTint").c_str());
            }
            if (blur != g_setBlur) {
                Wh_DeleteValue(UKey(L"uiBlur").c_str());
            }
            LoadSettings();
            RestoreOffScreen(!S.hideToast, !S.hideCC);
            UpdateLocationHook();
            return 0;
        }
        case WM_APP_CLICK: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            OnDesktopClick(p, (DWORD)w);
            return 0;
        }
        case WM_APP_SWIPE: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            if (!g_visible && IsBlankDesktop(p))
                ShowOverlay(p, w == 1 ? 1 : -1);
            return 0;
        }
        case WM_APP_TOAST:  // a window was identified as a toast
            if (S.hideToast && IsWindow((HWND)w))
                OffScreen((HWND)w, 1);
            return 0;
        case WM_APP_HWHEEL:
            if (g_visible)
                OnHWheel((short)w);
            return 0;
        case WM_INPUT:
            OnRawInput((HRAWINPUT)l);
            break;           // DefWindowProc must still see it
        case WM_MOUSEWHEEL:  // wheel messages that the low-level hook did not
                             // see while the panel is open
            if (g_visible) {
                POINT p;
                GetCursorPos(&p);
                OnWheel(GET_WHEEL_DELTA_WPARAM(w), p);
            }
            return 0;
        case WM_MOUSEHWHEEL:
            if (g_visible)
                OnHWheel(GET_WHEEL_DELTA_WPARAM(w));
            return 0;
        case WM_APP_JOB: {
            std::wstring* s = (std::wstring*)l;
            OnJobDone((int)w, *s);
            delete s;
            return 0;
        }
        case WM_APP_NOTIF: {
            Notif* n = (Notif*)l;
            bool dup = !g_notifs.empty() && g_notifs[0].title == n->title &&
                       g_notifs[0].body == n->body;
            if (!dup) {
                n->uid = ++g_uidCounter;
                g_notifs.insert(g_notifs.begin(), *n);
                if (g_notifs.size() > 60)
                    g_notifs.pop_back();
            }
            delete n;
            if (g_visible && !g_swActive)
                Render();
            return 0;
        }
        case WM_TIMER:
            if (w == T_ANIM) {
                float dur = g_animTarget ? 240.f : 170.f;
                float t =
                    std::clamp((GetTickCount() - g_animStart) / dur, 0.f, 1.f);
                float e = 1 - powf(1 - t, 3);
                g_anim = g_animFrom + (g_animTarget - g_animFrom) * e;
                if (t >= 1) {
                    g_anim = (float)g_animTarget;
                    KillTimer(h, T_ANIM);
                    if (!g_animTarget) {
                        FinishHide();
                        return 0;
                    }
                }
                Present();
            } else if (w == T_FLASHBACK) {
                // the torch was switched off: the control center returns in
                // place (no slide-in) on the torch monitor
                KillTimer(h, T_FLASHBACK);
                if (!g_visible && !g_flash) {
                    POINT cp = {g_mon.left + (g_mon.right - g_mon.left) / 2,
                                g_mon.top + 5};
                    g_instantOpen = true;
                    ShowOverlay(cp, 1);
                }
            } else if (w == T_STATS) {
                UpdateNet();
                {
                    static int n;
                    if (++n % 5 == 1)
                        QueryAudioKind();
                }  // headphones can be plugged in while it is open
                if (!g_down && !g_swActive)
                    Render();
            } else if (w == T_LIVE) {
                LiveRefresh();
            } else if (w == T_SW) {
                if (g_swAuto) {
                    float dist = fabsf(g_swTo - g_swFrom);
                    float dur = 140.f + 240.f * dist / max(1.f, (float)W);
                    float t =
                        std::clamp((GetTickCount() - g_swT0) / dur, 0.f, 1.f);
                    float e = 1 - powf(1 - t, 3);
                    g_swOff = g_swFrom + (g_swTo - g_swFrom) * e;
                    if (t >= 1) {
                        g_swOff = g_swTo;
                        EndSwitch(g_swTo > 0.f);
                        return 0;
                    }
                    Present();
                } else
                    KillTimer(h, T_SW);
            } else if (w == T_NOTIF) {
                bool any = false;
                float colw = NColW(Scale());
                static LARGE_INTEGER last, freq;
                LARGE_INTEGER now;
                QueryPerformanceCounter(&now);
                if (!freq.QuadPart)
                    QueryPerformanceFrequency(&freq);
                float dt =
                    (now.QuadPart - last.QuadPart) * 1000.f / freq.QuadPart;
                float k = dt < 100.f ? dt / 15.6f : 1.f;
                last = now;
                for (size_t i = 0; i < g_notifs.size();) {
                    Notif& n = g_notifs[i];
                    if (g_nSwiping && n.uid == g_nDragId) {
                        i++;
                        continue;
                    }
                    if (n.lift > 0) {
                        n.lift *= powf(0.75f, k);
                        if (n.lift < 1.f)
                            n.lift = 0;
                        else
                            any = true;
                    }
                    if (n.delay > 0) {
                        n.delay -= max(1, (int)lroundf(k));
                        any = true;
                        i++;
                        continue;
                    }
                    if (!n.dying && n.uid == g_wsUid &&
                        GetTickCount() - g_wsT < 150) {
                        any = true;
                        i++;
                        continue;
                    }
                    if (n.dying) {
                        n.off += k * n.dying * (n.clearing ? 0.5f : 1.f) *
                                 (colw * 0.06f + fabsf(n.off) * 0.18f);
                        if (fabsf(n.off) > colw * 1.05f) {
                            g_notifs.erase(g_notifs.begin() + i);
                            for (size_t j = i; j < g_notifs.size(); j++)
                                g_notifs[j].lift += 124 * Scale();
                            any = true;
                            continue;
                        }
                        any = true;
                    } else if (n.off != 0) {
                        n.off *= powf(0.7f, k);
                        if (fabsf(n.off) < 1.f)
                            n.off = 0;
                        else
                            any = true;
                    }
                    i++;
                }
                if (!any)
                    KillTimer(h, T_NOTIF);
                if (!g_swActive)
                    Render();
            } else if (w == T_SLANIM) {
                bool moving = false, anim = false;
                DWORD now = GetTickCount();
                for (auto& kv : g_sl) {
                    if (SlBusyA(kv.second))
                        moving = true;
                    if (now - kv.second.t0 < kv.second.dur)
                        anim = true;
                }
                if (!moving)
                    KillTimer(h, T_SLANIM);
                else
                    SetTimer(h, T_SLANIM, anim ? 16 : 120, nullptr);
                if (g_visible && !g_swActive)
                    Render();
            } else if (w == T_ICON) {
                DWORD now = GetTickCount();
                for (auto it = g_iconAnim.begin(); it != g_iconAnim.end();) {
                    if (now - it->second > 500)
                        it = g_iconAnim.erase(it);
                    else
                        ++it;
                }
                if (g_iconAnim.empty())
                    KillTimer(h, T_ICON);
                if (g_visible && !g_swActive)
                    Render();
            } else if (w == T_BR) {
                QueryBrightness();  // it can change on its own
                if (--g_brTries <= 0)
                    KillTimer(h, T_BR);
                if (g_visible && !g_swActive)
                    Render();
            } else if (w == T_TIP) {
                TipTimer();
            } else if (w == T_POP) {
                PopupRefresh();
            } else if (w == T_POPANIM) {
                PopupAnim();
            } else if (w == T_CONNECT) {
                CheckConnect();
            } else if (w == T_WIFI) {
                KillTimer(h, T_WIFI);
                QuerySsid();
                QueryNetProfile();
            } else if (w == T_REQ) {
                KillTimer(h, T_REQ);
                QueryRadios();
            } else if (w == T_MEDIA) {
                StartMedia();
            } else if (w == T_MQ) {
                KillTimer(h, T_MQ);
                StartMedia();
            } else if (w == T_SLHOLD) {
                // held for 1.5 s on a volume / brightness tile: from now on it
                // follows the pointer
                KillTimer(h, T_SLHOLD);
                if (g_down && !g_moved && !g_edit &&
                    (g_pressHit.type == HIT_TILE ||
                     g_pressHit.type == HIT_SLICON) &&
                    g_pressHit.idx >= 0 &&
                    g_pressHit.idx < (int)g_items.size()) {
                    const Def* d = IsGrp(g_items[g_pressHit.idx])
                                       ? nullptr
                                       : FindDef(g_items[g_pressHit.idx].id);
                    if (d && d->kind == K_SLIDER) {
                        g_slIdx = g_pressHit.idx;
                        g_slRect = TileRectOf(g_slIdx);
                        g_sliderDrag = true;
                        SliderFromPoint(g_cur.x, g_cur.y);
                        Render();
                    }
                }
            } else if (w == T_LONG) {
                KillTimer(h, T_LONG);
                if (g_down && !g_moved &&
                    (g_pressHit.type == HIT_TILE ||
                     g_pressHit.type == HIT_GMEMBER) &&
                    !g_edit) {
                    std::wstring settings;
                    if (g_pressHit.type == HIT_GMEMBER)
                        settings = DEFS[g_pressHit.sub].settings;
                    else {
                        const Def* d = FindDef(g_items[g_pressHit.idx].id);
                        if (!d)
                            return 0;
                        settings = d->settings;
                    }
                    g_longFired = true;
                    ReleaseCapture();
                    g_down = false;
                    HideOverlay(true);
                    Open(settings.c_str());
                }
            }
            return 0;
        case WM_LBUTTONDOWN: {
            if (g_swActive || g_rDrag)
                return 0;
            SetCapture(h);
            g_down = true;
            g_moved = false;
            g_longFired = false;
            g_sliderDrag = false;
            g_nSwiping = false;
            g_nDragId = 0;
            g_pageDrag = false;
            g_swDragging = false;
            g_resizing = false;
            g_dragMember = -1;
            g_bgSlide = false;
            g_slIdx = -1;
            g_start = g_cur = POINT{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            g_swVel = 0;
            g_lastMoveT = GetTickCount();
            g_lastMoveX = g_start.x;
            int i = HitTest(g_start.x, g_start.y);
            if (i < 0) {
                g_pressHit = {};
                g_pressHit.type = 0;
                g_pageDrag = true;
                return 0;
            }
            g_pressHit = g_hits[i];
            if (g_pressHit.type == HIT_SL_TINT ||
                g_pressHit.type == HIT_SL_BLUR ||
                g_pressHit.type == HIT_SL_TILE) {
                g_bgSlide = true;
                BgSliderFromX(g_start.x);
                return 0;
            }
            if (g_pressHit.type == HIT_RESIZE) {
                g_resizing = true;
                g_resIdx = g_pressHit.idx;
                for (auto& hh : g_hits)
                    if (hh.type == HIT_TILE && hh.idx == g_resIdx) {
                        g_resX0 = hh.r.left;
                        g_resY0 = hh.r.top;
                        break;
                    }
                return 0;
            }
            if (g_pressHit.type == HIT_SLICON) {
                // tap = mute / auto brightness (on release); dragging from the
                // icon moves the slider
            } else if (g_pressHit.type == HIT_TILE) {
                const Item& it = g_items[g_pressHit.idx];
                const Def* d = IsGrp(it) ? nullptr : FindDef(it.id);
                if (d && d->kind == K_SLIDER && !g_edit) {
                    g_slIdx = g_pressHit.idx;
                    g_slRect = g_pressHit.r;
                    g_sliderDrag = true;
                    SliderFromPoint(g_start.x, g_start.y);
                    Render();
                } else if (d)
                    SetTimer(h, T_LONG, 550, nullptr);
            } else if (g_pressHit.type == HIT_GMEMBER) {
                SetTimer(h, T_LONG, 550, nullptr);
            } else if (g_pressHit.type == HIT_NOTIF &&
                       g_pressHit.idx < (int)g_notifs.size()) {
                g_nDragId = g_notifs[g_pressHit.idx].uid;
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            g_hover = POINT{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            TRACKMOUSEEVENT tme = {sizeof tme, TME_LEAVE, h, 0};
            TrackMouseEvent(&tme);
            TipMove(g_hover.x, g_hover.y);
            static DWORD lastSpot;
            if (!g_down && g_visible && GetTickCount() - lastSpot >= 14) {
                lastSpot = GetTickCount();
                Present();
            }
        }
            if (g_down) {
                g_cur = POINT{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
                DWORD now = GetTickCount();
                bool due = now - g_lastMove >=
                           14;  // redraw at most ~70 times a second
                if (g_pageDrag) {
                    int dx = g_cur.x - g_start.x, dy = g_cur.y - g_start.y;
                    if (!g_swDragging && !S.merge && abs(dx) > 14 &&
                        abs(dx) > abs(dy)) {
                        // drag left = next page from the right, drag right =
                        // from the left (endless, 2 pages)
                        int dir = dx < 0 ? 1 : -1;
                        if (dir) {
                            BeginSwitch(dir);
                            g_swDragging = true;
                            g_lastMove = 0;
                            due = true;
                        }
                    }
                    if (g_swDragging) {
                        int dt = (int)(now - g_lastMoveT);
                        if (dt > 0) {
                            float v = (float)(g_cur.x - g_lastMoveX) / dt *
                                      (g_swDir > 0 ? -1.f : 1.f);
                            g_swVel = g_swVel * 0.6f + v * 0.4f;
                            g_lastMoveT = now;
                            g_lastMoveX = g_cur.x;
                        }
                        if (due) {
                            g_lastMove = now;
                            g_swOff = std::clamp(
                                (float)(g_swDir > 0 ? -dx : dx), 0.f, (float)W);
                            Present();
                        }
                    }
                } else if (g_bgSlide) {
                    if (due) {
                        g_lastMove = now;
                        BgSliderFromX(g_cur.x);
                    }
                } else if (g_sliderDrag) {
                    if (due) {
                        g_lastMove = now;
                        SliderFromPoint(g_cur.x, g_cur.y);
                        Render();
                    }
                } else if (g_resizing) {
                    if (due && g_resIdx >= 0 &&
                        g_resIdx < (int)g_items.size()) {
                        g_lastMove = now;
                        float sc = Scale(), cell, gx;
                        int rows;
                        GridGeom(sc, rows, cell, gx);
                        float gap = cell * 0.1f;
                        int nw = std::clamp(
                            (int)lroundf((g_cur.x - g_resX0 + gap) / cell), 1,
                            min(4, S.cols));
                        int nh = std::clamp(
                            (int)lroundf((g_cur.y - g_resY0 + gap) / cell), 1,
                            4);
                        g_items[g_resIdx].w = nw;
                        g_items[g_resIdx].h =
                            nh;  // neighbours reflow to make room
                        Render();
                    }
                } else if (g_pressHit.type == HIT_TILE ||
                           g_pressHit.type == HIT_GMEMBER ||
                           g_pressHit.type == HIT_SLICON) {
                    // moving before the 1.5 s hold ends: rearrange the tile
                    // instead of changing the slider
                    if (!g_moved && (abs(g_cur.x - g_start.x) > 10 ||
                                     abs(g_cur.y - g_start.y) > 10)) {
                        if (g_pressHit.type == HIT_SLICON && !g_edit &&
                            !g_rDrag) {
                            g_slIdx = g_pressHit.idx;
                            g_slRect = TileRectOf(g_slIdx);
                            g_sliderDrag = true;
                            KillTimer(h, T_LONG);
                            SliderFromPoint(g_cur.x, g_cur.y);
                            Render();
                        } else if (g_edit ||
                                   g_rDrag) {  // tiles are rearranged with the
                                               // right button (left button in
                                               // edit mode)
                            g_moved = true;
                            g_dragIdx = g_pressHit.idx;
                            KillTimer(h, T_LONG);
                            g_dragMember = g_pressHit.type == HIT_GMEMBER
                                               ? g_pressHit.pos
                                               : -1;
                        } else
                            KillTimer(h, T_LONG);
                    }
                    if (g_moved && due) {
                        g_lastMove = now;
                        Render();
                    }
                } else if (g_pressHit.type == HIT_NOTIF && g_nDragId) {
                    int dx = g_cur.x - g_start.x;
                    if (!g_nSwiping && abs(dx) > 8)
                        g_nSwiping = true;
                    if (g_nSwiping) {
                        if (Notif* n = FindN(g_nDragId))
                            n->off = (float)dx;
                        if (due) {
                            g_lastMove = now;
                            Render();
                        }
                    }
                }
            }
            return 0;
        case WM_MOUSELEAVE:
            TipHide();
            g_hover = POINT{-10000, -10000};
            if (g_visible)
                Present();
            return 0;
        case WM_LBUTTONUP: {
            if (!g_down)
                return 0;
            g_down = false;
            ReleaseCapture();
            KillTimer(h, T_LONG);
            KillTimer(h, T_SLHOLD);
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            if (g_swDragging) {
                g_pageDrag = false;
                bool commit = g_swOff > W * 0.22f ||
                              (g_swVel > 0.6f && g_swOff > 40.f * Scale());
                StartAutoSwitch(commit ? (float)W : 0.f);
                return 0;
            }
            g_pageDrag = false;
            if (g_bgSlide) {
                BgSliderFromX(p.x);
                g_bgSlide = false;
                USet(
                    L"uiTint",
                    S.tint);  // remembered until the mod settings are changed
                USet(L"uiBlur", S.blur);
                USet(L"uiTile", S.tileClear);
                return 0;
            }
            if (g_resizing) {
                g_resizing = false;
                SaveLayout();
                Render();
                return 0;
            }
            if (g_sliderDrag) {
                SliderFromPoint(p.x, p.y);
                g_sliderDrag = false;
                FinishSlider();
                g_slIdx = -1;
                Render();
                return 0;
            }
            if (g_nSwiping) {
                g_nSwiping = false;
                if (Notif* n = FindN(g_nDragId)) {
                    n->off = (float)(p.x - g_start.x);
                    if (fabsf(n->off) > NColW(Scale()) * 0.28f)
                        n->dying = n->off > 0 ? 1 : -1;
                }
                g_nDragId = 0;
                SetTimer(h, T_NOTIF, 15, nullptr);
                Render();
                return 0;
            }
            g_nDragId = 0;
            if (g_moved) {
                Drop dp = ResolveDrop(p);
                ApplyDrop(dp);
                g_moved = false;
                g_dragIdx = -1;
                g_dragMember = -1;
                Render();
                return 0;
            }
            if (g_longFired)
                return 0;
            if (g_pressHit.type == 0) {
                HideOverlay(false);
                return 0;
            }  // empty background click closes
            int i = HitTest(p.x, p.y);
            if (i >= 0 && SameHit(g_hits[i], g_pressHit))
                OnClick(g_hits[i]);
            return 0;
        }
        case WM_RBUTTONDOWN: {
            if (g_swActive || g_down)
                return 0;
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            int i = HitTest(p.x, p.y);
            if (i < 0)
                return 0;
            const Hit hh = g_hits[i];
            if (hh.type != HIT_TILE && hh.type != HIT_GMEMBER &&
                hh.type != HIT_SLICON)
                return 0;
            SetCapture(h);
            g_down = true;
            g_rDrag = true;
            g_moved = false;
            g_longFired = false;
            g_sliderDrag = false;
            g_pageDrag = false;
            g_swDragging = false;
            g_resizing = false;
            g_bgSlide = false;
            g_dragMember = -1;
            g_slIdx = -1;
            g_start = g_cur = p;
            g_pressHit = hh;
            return 0;
        }
        case WM_RBUTTONUP: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            if (g_rDrag) {
                g_rDrag = false;
                g_down = false;
                ReleaseCapture();
                if (g_moved) {
                    Drop dp = ResolveDrop(p);
                    ApplyDrop(dp);
                    g_moved = false;
                    g_dragIdx = -1;
                    g_dragMember = -1;
                    Render();
                } else
                    RightClick(g_pressHit);
                return 0;
            }
            {
                int i = HitTest(p.x, p.y);
                if (i < 0)
                    HideOverlay(false);
                else
                    RightClick(g_hits[i]);
            }
            return 0;
        }
        case WM_KEYDOWN:
            if (w == VK_ESCAPE) {
                if (g_edit) {
                    g_edit = false;
                    g_escroll = 0;
                    Render();
                } else
                    HideOverlay(false);
            }
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(w) == WA_INACTIVE) {
                if (g_activated && g_visible && !g_down && !g_hiding)
                    HideOverlay(true);
            } else
                g_activated = true;
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_ACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(h, &ps);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

// ---------------------------------------------------------------- global hooks
// A buffer inside Explorer for LVM_HITTEST. It is kept until unload, so that a
// late reply can never write into freed memory.
static HANDLE g_desktopProcess;
static void* g_desktopBuffer;
static DWORD g_desktopPid;

static void FreeDesktopBuffer() {
    if (g_desktopProcess) {
        if (g_desktopBuffer) {
            VirtualFreeEx(g_desktopProcess, g_desktopBuffer, 0, MEM_RELEASE);
        }
        CloseHandle(g_desktopProcess);
    }
    g_desktopProcess = nullptr;
    g_desktopBuffer = nullptr;
    g_desktopPid = 0;
}

static bool IsBlankListPoint(HWND list, POINT pt) {
    DWORD pid = 0;
    GetWindowThreadProcessId(list, &pid);
    if (pid != g_desktopPid) {
        FreeDesktopBuffer();
        g_desktopProcess =
            OpenProcess(PROCESS_VM_OPERATION | PROCESS_VM_WRITE, FALSE, pid);
        if (!g_desktopProcess) {
            return false;
        }
        g_desktopBuffer =
            VirtualAllocEx(g_desktopProcess, nullptr, sizeof(LVHITTESTINFO),
                           MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        g_desktopPid = pid;
    }
    if (!g_desktopBuffer) {
        return false;
    }
    LVHITTESTINFO info = {};
    info.pt = pt;
    ScreenToClient(list, &info.pt);
    if (!WriteProcessMemory(g_desktopProcess, g_desktopBuffer, &info,
                            sizeof(info), nullptr)) {
        return false;
    }
    DWORD_PTR result = 0;
    if (!SendMessageTimeoutW(list, LVM_HITTEST, 0, (LPARAM)g_desktopBuffer,
                             SMTO_ABORTIFHUNG, 50, &result)) {
        return false;
    }
    return (int)result < 0;
}
// true when the point is on the wallpaper / an empty part of the desktop (not
// on a window or an icon)
static bool IsBlankDesktop(POINT pt) {
    HWND wnd = WindowFromPoint(pt);
    if (!wnd)
        return false;
    HWND root = GetAncestor(wnd, GA_ROOT);
    wchar_t rc[64] = {};
    if (!root || !GetClassNameW(root, rc, 64) ||
        (wcscmp(rc, L"Progman") && wcscmp(rc, L"WorkerW")))
        return false;
    wchar_t c[64] = {};
    GetClassNameW(wnd, c, 64);
    if (!wcscmp(c, L"SysListView32"))  // UI thread only
        return IsBlankListPoint(wnd, pt);
    return true;
}

static int g_tpAcc;      // hook thread
static DWORD g_tpTick;   // hook thread
static DWORD g_dtTick;   // UI thread
static POINT g_dtPt;     // UI thread
static bool g_dtBlank;   // UI thread

// double-click on an empty part of the desktop (runs on the UI thread; `time`
// is the time stamp of the mouse event)
static void OnDesktopClick(POINT pt, DWORD time) {
    if (!S.dtap || g_visible)
        return;
    int dx = abs(pt.x - g_dtPt.x), dy = abs(pt.y - g_dtPt.y);
    if (g_dtBlank && time - g_dtTick <= GetDoubleClickTime() &&
        dx <= GetSystemMetrics(SM_CXDOUBLECLK) &&
        dy <= GetSystemMetrics(SM_CYDOUBLECLK)) {
        g_dtTick = 0;
        g_dtBlank = false;
        ShowOverlay(pt, S.tpInvert ? -1 : 1);
    } else {
        g_dtBlank = IsBlankDesktop(pt);
        g_dtTick = time;
        g_dtPt = pt;
    }
}

// nothing in here may block: it delays the mouse of the whole system
static LRESULT CALLBACK MouseLL(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && g_hwnd) {
        MSLLHOOKSTRUCT* ms = (MSLLHOOKSTRUCT*)l;
        LPARAM at = MAKELPARAM((short)ms->pt.x, (short)ms->pt.y);
        if (w == WM_MOUSEWHEEL || w == WM_MOUSEHWHEEL) {
            short delta = (short)HIWORD(ms->mouseData);
            HMONITOR hm = MonitorFromPoint(ms->pt, MONITOR_DEFAULTTONEAREST);
            if (g_visible) {  // wheel input on the panel's monitor belongs to
                              // the panel
                if (hm != g_monHandle)
                    return CallNextHookEx(nullptr, code, w, l);
                PostMessageW(g_hwnd,
                             w == WM_MOUSEWHEEL ? WM_APP_WHEEL : WM_APP_HWHEEL,
                             (WPARAM)(unsigned short)delta, at);
                return 1;
            }
            bool cool =
                GetTickCount() - g_closeTick <
                500;  // ignore the tail of the swipe that just closed it
            bool fromPad =
                (delta % 120) != 0 &&
                FromTouchpad();  // the raw touchpad path handles these
            if (w == WM_MOUSEWHEEL && !cool && !fromPad) {
                MONITORINFO mi = {sizeof mi};
                int dir = h_dir;
                if (GetMonitorInfoW(hm, &mi) &&
                    ms->pt.y < mi.rcMonitor.top + h_trigger &&
                    (dir == 0 || (dir == 1 && delta < 0) ||
                     (dir == 2 && delta > 0))) {
                    PostMessageW(g_hwnd, WM_APP_SHOW, delta > 0 ? 1 : 2, at);
                    return 1;
                }
                // touchpads that are not "precision" touchpads: two fingers
                // swiping down on the empty desktop. A mouse wheel sends whole
                // notches (multiples of 120) and is ignored.
                if (h_tpSwipe && !g_ptpActive && (delta % 120) != 0) {
                    DWORD now = GetTickCount();
                    if (now - g_tpTick > 400)
                        g_tpAcc = 0;
                    g_tpTick = now;
                    int down = h_tpInvert ? -1 : 1;
                    if ((delta > 0 ? 1 : -1) != down)
                        g_tpAcc = 0;
                    else
                        g_tpAcc += abs(delta);
                    if (g_tpAcc >= 240) {
                        g_tpAcc = 0;
                        PostMessageW(g_hwnd, WM_APP_SWIPE, down > 0 ? 1 : 2,
                                     at);
                    }
                }
            }
        } else if (w == WM_LBUTTONDOWN && h_dtap && !g_visible) {
            PostMessageW(g_hwnd, WM_APP_CLICK, ms->time, at);
        }
    }
    return CallNextHookEx(nullptr, code, w, l);
}

// Toast capture (UI Automation) + hiding of default shell UI -------------
static const GUID C_UIA = {0xff48dba4,
                           0x60ef,
                           0x4201,
                           {0xaa, 0x87, 0x54, 0x10, 0x3e, 0xef, 0x59, 0x4e}};
static const GUID I_UIA = {0x30cbe57d,
                           0xd9d0,
                           0x452a,
                           {0xab, 0x13, 0x7a, 0xc5, 0xac, 0x48, 0x25, 0xee}};

// The toast window is recognized by the XAML class of its content, which does
// not depend on the display language.
static IUIAutomationElement* FindToastView(IUIAutomation* ui,
                                           IUIAutomationElement* root) {
    VARIANT v;
    v.vt = VT_BSTR;
    v.bstrVal = SysAllocString(L"FlexibleToastView");
    IUIAutomationCondition* cond = nullptr;
    IUIAutomationElement* found = nullptr;
    if (SUCCEEDED(ui->CreatePropertyCondition(UIA_ClassNamePropertyId, v,
                                              &cond)) &&
        cond) {
        root->FindFirst(TreeScope_Subtree, cond, &found);
        cond->Release();
    }
    VariantClear(&v);
    return found;
}
struct ToastJob {
    HWND hw;
    bool englishTitle;  // the window title already says it is a toast
};
static DWORD WINAPI CaptureToast(LPVOID p) {
    ToastJob job = *(ToastJob*)p;
    delete (ToastJob*)p;
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    std::vector<std::wstring> texts;
    std::wstring sender;
    for (int attempt = 0; attempt < 3 && texts.empty() && !g_quit; attempt++) {
        Sleep(attempt == 0 ? 350 : 400);
        IUIAutomation* ui = nullptr;
        if (FAILED(CoCreateInstance(C_UIA, nullptr, CLSCTX_INPROC_SERVER, I_UIA,
                                    (void**)&ui)) ||
            !ui)
            break;
        IUIAutomationElement* root = nullptr;
        if (SUCCEEDED(ui->ElementFromHandle(job.hw, &root)) && root) {
            IUIAutomationElement* toast = FindToastView(ui, root);
            if (toast && g_hwnd)
                PostMessageW(g_hwnd, WM_APP_TOAST, (WPARAM)job.hw, 0);
            IUIAutomationElement* from =
                toast ? toast : (job.englishTitle ? root : nullptr);
            IUIAutomationCondition* cond = nullptr;
            ui->CreateTrueCondition(&cond);
            IUIAutomationElementArray* arr = nullptr;
            if (from && cond &&
                SUCCEEDED(from->FindAll(TreeScope_Descendants, cond, &arr)) &&
                arr) {
                int n = 0;
                arr->get_Length(&n);
                for (int i = 0; i < n && i < 40; i++) {
                    IUIAutomationElement* e = nullptr;
                    if (FAILED(arr->GetElement(i, &e)) || !e)
                        continue;
                    CONTROLTYPEID ct = 0;
                    e->get_CurrentControlType(&ct);
                    BSTR name = nullptr;
                    if (ct == UIA_TextControlTypeId &&
                        SUCCEEDED(e->get_CurrentName(&name)) && name) {
                        std::wstring s = name;
                        BSTR aid = nullptr;
                        if (SUCCEEDED(e->get_CurrentAutomationId(&aid)) && aid) {
                            if (!wcscmp(aid, L"SenderName"))
                                sender = s;
                            SysFreeString(aid);
                        }
                        if (!s.empty() && std::find(texts.begin(), texts.end(),
                                                    s) == texts.end())
                            texts.push_back(s);
                    }
                    if (name)
                        SysFreeString(name);
                    e->Release();
                }
                arr->Release();
            }
            if (cond)
                cond->Release();
            if (toast)
                toast->Release();
            root->Release();
        }
        ui->Release();
    }
    CoUninitialize();
    if (!texts.empty() && g_hwnd && !g_quit) {
        Notif* n = new Notif();
        GetLocalTime(&n->t);
        if (texts.size() >= 3) {
            n->app = texts[0];
            n->title = texts[1];
            for (size_t i = 2; i < texts.size(); i++)
                n->body += (i > 2 ? L"\n" : L"") + texts[i];
        } else if (texts.size() == 2) {
            n->app = L"Notification";
            n->title = texts[0];
            n->body = texts[1];
        } else {
            n->app = L"Notification";
            n->title = texts[0];
        }
        if (!sender.empty() && n->app != sender) {
            if (n->app == L"Notification")
                n->app = sender;
        }
        if (!PostMessageW(g_hwnd, WM_APP_NOTIF, 0, (LPARAM)n))
            delete n;
    }
    return 0;
}

// threads that read toasts; joined at unload (used on the UI thread only)
static std::vector<HANDLE> g_toastThreads;
static void ReapToastThreads(DWORD wait) {
    for (size_t i = 0; i < g_toastThreads.size();) {
        if (WaitForSingleObject(g_toastThreads[i], wait) == WAIT_OBJECT_0) {
            CloseHandle(g_toastThreads[i]);
            g_toastThreads.erase(g_toastThreads.begin() + i);
        } else
            i++;
    }
}

// 1 toast, 2 shell flyout, 3 shell window that may be a toast
static int Classify(HWND h, const wchar_t* cls) {
    if (!wcscmp(cls, L"ControlCenterWindow") ||
        !wcscmp(cls, L"NotificationCenterWindow"))
        return 2;
    if (!wcscmp(cls, L"Windows.UI.Core.CoreWindow") ||
        !wcscmp(cls, L"XamlExplorerHostIslandWindow")) {
        wchar_t t[128] = {};
        GetWindowTextW(h, t, 128);
        if (!wcscmp(t, L"New notification"))
            return 1;
        if (!wcscmp(t, L"Notification Center") ||
            !wcscmp(t, L"Action center") || !wcscmp(t, L"Quick settings") ||
            !wcscmp(t, L"Quick Settings"))
            return 2;
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        std::wstring exe = ExeOfPid(pid);
        exe = exe.substr(exe.find_last_of(L'\\') + 1);
        if (!_wcsicmp(exe.c_str(), L"ShellExperienceHost.exe"))
            return 3;
    }
    return 0;
}
static void CALLBACK
WinEv(HWINEVENTHOOK, DWORD ev, HWND hw, LONG obj, LONG, DWORD, DWORD) {
    if (!hw || obj != OBJID_WINDOW || g_quit)
        return;
    bool moved = ev == EVENT_OBJECT_LOCATIONCHANGE;
    if (moved) {  // only keeps already hidden windows off-screen
        auto it = g_movedWindows.find(hw);
        if (it != g_movedWindows.end() &&
            (it->second.kind == 1 ? S.hideToast : S.hideCC))
            OffScreen(hw, it->second.kind);
    }
    wchar_t cls[64];
    if (!GetClassNameW(hw, cls, 64))
        return;
    int k = Classify(hw, cls);
    if (!k)
        return;
    if (k == 2) {
        if (S.hideCC)
            OffScreen(hw, 2);
        return;
    }
    if (!moved) {
        static DWORD lastTick;
        static HWND lastWnd;
        if (hw != lastWnd || GetTickCount() - lastTick > 1200) {
            lastTick = GetTickCount();
            lastWnd = hw;
            ReapToastThreads(0);
            ToastJob* job = new ToastJob{hw, k == 1};
            HANDLE t = CreateThread(nullptr, 0, CaptureToast, job, 0, nullptr);
            if (t)
                g_toastThreads.push_back(t);
            else
                delete job;
        }
    }
    if (k == 1 && S.hideToast)
        OffScreen(hw, 1);
}

// the global location hook is only needed while something is being hidden
static void UpdateLocationHook() {
    bool need = S.hideToast || S.hideCC;
    if (need && !g_evh[2])
        g_evh[2] = SetWinEventHook(
            EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
            WinEv, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    else if (!need && g_evh[2]) {
        UnhookWinEvent(g_evh[2]);
        g_evh[2] = nullptr;
    }
}

// ---------------------------------------------------------------- thread /
// lifecycle
// The mouse hook has its own thread, so that drawing and slow device calls
// on the UI thread never delay the mouse.
static HANDLE g_hookThread;
static DWORD g_hookThreadId;

static DWORD WINAPI HookThread(LPVOID ready) {
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);  // create the queue
    g_hook =
        SetWindowsHookExW(WH_MOUSE_LL, MouseLL, GetModuleHandleW(nullptr), 0);
    SetEvent((HANDLE)ready);
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        DispatchMessageW(&msg);
    }
    if (g_hook)
        UnhookWindowsHookEx(g_hook);
    g_hook = nullptr;
    return 0;
}
static void StartHookThread() {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready)
        return;
    g_hookThread =
        CreateThread(nullptr, 0, HookThread, ready, 0, &g_hookThreadId);
    if (g_hookThread)
        WaitForSingleObject(ready, INFINITE);
    CloseHandle(ready);
}
static void StopHookThread() {
    if (!g_hookThread)
        return;
    PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_hookThread, 2000);
    CloseHandle(g_hookThread);
    g_hookThread = nullptr;
}

static HANDLE g_uiReady;

static DWORD WINAPI UIThread(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);  // create the queue
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    GdiplusStartupInput gi;
    GdiplusStartup(&g_gdiTok, &gi, nullptr);
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"WHCC_TopEdge";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    WNDCLASSW flash = {};
    flash.lpfnWndProc = FlashProc;
    flash.hInstance = wc.hInstance;
    flash.lpszClassName = L"WHCC_Flash";
    flash.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    flash.hCursor = wc.hCursor;
    RegisterClassW(&flash);
    g_hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                             wc.lpszClassName, L"Windows Control Center",
                             WS_POPUP, 0, 0, 100, 100, nullptr, nullptr,
                             wc.hInstance, nullptr);
    SetEvent(g_uiReady);  // set whether or not the window was created
    LoadLayout();
    StartWorker();
    // precision touchpad: raw HID input, delivered even while another window
    // has the focus
    RAWINPUTDEVICE rid = {};
    rid.usUsagePage = 0x0D;
    rid.usUsage = 0x05;
    rid.dwFlags = RIDEV_INPUTSINK;
    rid.hwndTarget = g_hwnd;
    RegisterRawInputDevices(&rid, 1, sizeof(rid));
    StartHookThread();
    g_evh[0] =
        SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, WinEv, 0,
                        0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    g_evh[1] = SetWinEventHook(EVENT_OBJECT_UNCLOAKED, EVENT_OBJECT_UNCLOAKED,
                               nullptr, WinEv, 0, 0,
                               WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    UpdateLocationHook();
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    rid.dwFlags = RIDEV_REMOVE;
    rid.hwndTarget = nullptr;
    RegisterRawInputDevices(&rid, 1, sizeof(rid));
    StopHookThread();
    for (auto& hk : g_evh)
        if (hk) {
            UnhookWinEvent(hk);
            hk = nullptr;
        }
    StopWorker();
    ReapToastThreads(1000);
    RestoreOffScreen(true, true);
    if (g_flash)
        DestroyWindow(g_flash);
    UnregisterClassW(L"WHCC_Flash", wc.hInstance);
    FreeDesktopBuffer();
    g_torch = false;
    FreeBuffers();
    ClearCaches();
    ClearThumb();
    for (auto& kv : g_appIcons)
        delete kv.second;
    g_appIcons.clear();
    g_ptp.clear();
    g_ptpActive = false;
    g_hwnd = nullptr;
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    GdiplusShutdown(g_gdiTok);
    CoUninitialize();
    return 0;
}

BOOL WhTool_ModInit() {
    RestoreOriginals();  // left over from a crash or forced shutdown
    LoadSettings();
    g_uiReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_uiReady)
        return FALSE;
    g_thread = CreateThread(nullptr, 0, UIThread, nullptr, 0, nullptr);
    return g_thread != nullptr;
}

void WhTool_ModUninit() {
    g_quit = true;
    if (g_thread) {
        WaitForSingleObject(g_uiReady, INFINITE);
        if (g_hwnd) {
            // the default handler destroys the window on its own thread
            PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
        } else {
            // no window was created: end the message loop directly
            PostThreadMessageW(GetThreadId(g_thread), WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
    }
    if (g_uiReady)
        CloseHandle(g_uiReady);
    RestoreOriginals();
}

void WhTool_ModSettingsChanged() {
    if (g_hwnd)
        PostMessageW(g_hwnd, WM_APP_SETTINGS, 0,
                     0);  // settings page wins over the edit-mode sliders
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

// ==WindhawkMod==
// @id              wireless-quick-settings
// @name            Wireless Quick Settings
// @description     Control Wi-Fi and Bluetooth from a system tray flyout
// @version         1.2.0
// @author          0Allu
// @github          https://github.com/0Allu
// @homepage        https://github.com/0Allu/wireless-quick-settings
// @donateUrl       https://ko-fi.com/0allu
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -lshell32 -lgdi32 -luser32 -ldwmapi -ladvapi32 -lmsimg32 -lgdiplus -ld2d1 -ldwrite -lwlanapi -lruntimeobject -lshlwapi -lsetupapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Wireless Quick Settings

Wi-Fi and Bluetooth quick settings for Windows 11, in a system tray flyout. Turn
either radio on or off, join a network, and connect or disconnect Bluetooth
headphones and speakers without opening Settings.

![Wireless Quick Settings demo](https://raw.githubusercontent.com/0Allu/wireless-quick-settings/main/assets/wireless-quick-settings-demo-1.2.0-2.png)

Click the tray icon to open or close the flyout. If the icon is hidden, open the
tray overflow menu and drag it onto the taskbar. Middle-click it to open Windows
Quick Settings.

## Features

* Tiles that turn Wi-Fi and Bluetooth on or off
* Wi-Fi networks with signal strength and security
* Join open, saved and password-protected (WPA2 and WPA3 Personal) networks, and disconnect from them
* Right-click a network to forget it, open its properties or turn automatic connecting on or off
* Paired Bluetooth devices with connection state and battery level
* Pair with nearby Bluetooth devices from the list, including PIN entry
* Connect and disconnect Bluetooth headphones, earbuds and speakers
* Automatic connecting for the audio devices you choose, at sign-in, after sleep and when Bluetooth turns on
* Right-click a Bluetooth device to turn automatic connecting on or off, remove it or open its properties
* One-click Connect and Disconnect buttons on each row
* Cancel a connection or pairing before it finishes
* Airplane mode, Wi-Fi, Bluetooth and mobile hotspot switches in the tray icon's menu, along with Cast and Project
* Tray icon that shows Wi-Fi signal strength, or your own icons
* Compact mode
* Moves notifications out of the way while the flyout is open
* Light, dark and system themes, and an optional accent-colored background
* Background transparency, blur and animations

Networks that need a sign-in, such as work or school networks, open the Windows
network list instead. Non-audio Bluetooth devices connect by themselves or from
Bluetooth settings.

## Custom tray icons

Set **Custom tray icon** to an icon file, or to a folder with an icon for each
state. Name the files like this:

![Tray icons and their file names](https://raw.githubusercontent.com/0Allu/wireless-quick-settings/main/assets/custom-tray-icon-names-1.2.0.png)

`.ico`, `.svg`, `.png`, `.jpg`, `.bmp` and `.gif` files work. If a signal strength
is missing, the closest one is used.

## Hide the Windows network icon

To avoid two network icons, install
[Taskbar tray system icon tweaks](https://windhawk.net/mods/taskbar-tray-system-icon-tweaks)
and enable **Hide network icon** in its settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- compactMode: false
  $name: Compact mode
  $description: Shorter rows, narrower margins and a narrower window, with no title or footer.
- theme: system
  $name: Theme
  $options:
  - system: Follow Windows
  - dark: Dark
  - light: Light
- visualStyle: windows11
  $name: Visual style
  $description: Windows 11 has rounded corners and sits a little above the taskbar. Windows 10 has square corners and gray colors, sits on the taskbar and fades in. Both work with any theme. Window corners can override either style's corners.
  $options:
  - windows11: Windows 11
  - windows10: Windows 10
- accentBackground: false
  $name: Accent color background
  $description: Match the taskbar's accent color when "Show accent color on Start and taskbar" is on in Windows. Otherwise the theme colors are used.
- backgroundOpacity: 85
  $name: Background opacity
  $description: 0 to 100 percent. Text and controls stay opaque.
- backgroundEffect: blur
  $name: Background effect
  $description: Applies when opacity is below 100. Frosted glass is easier to read over bright backgrounds.
  $options:
  - glass: Frosted glass
  - blur: Blur
  - none: No blur
- cornerRadius: auto
  $name: Window corners
  $description: How rounded the corners of the flyout, its buttons and its highlights are. "Match the visual style" gives the Windows 11 style 8-pixel corners and the Windows 10 style square ones. Any other choice applies to both visual styles. Corners above 8 pixels keep Windows' 8-pixel shadow.
  $options:
  - auto: Match the visual style
  - "0": Square
  - "4": Small (4 px)
  - "8": Windows 11 (8 px)
  - "12": Large (12 px)
  - "16": Larger (16 px)
- accentTiles: true
  $name: Accent color on Wi-Fi and Bluetooth buttons
  $description: Fill buttons that are on with the accent color. Otherwise only the icon, outline and underline use it.
- windowBorder: true
  $name: Window border
  $description: Show the thin Windows outline around the flyout.
- animations: true
  $name: Enable animations
  $description: Opening, closing, hover and scrolling. Follows the Windows animation setting.
- closeWhenFocusIsLost: false
  $name: Close when focus is lost
  $description: Close the flyout when another window takes the keyboard focus.
- closeOnOutsideClick: true
  $name: Close on outside click
  $description: Close the flyout when you click outside it, even if it never had focus. Clicking the tray icon still opens and closes it as usual.
- closeOnAppSwitch: false
  $name: Close on app switch
  $description: Close when another window comes to the front after opening, for example with Alt+Tab or Start. It stays open if it couldn't take focus when it opened.
- closeButton: true
  $name: Close button
  $description: Without it, close the flyout from the tray icon or with Esc.
- quickButtons: true
  $name: Connect buttons on rows
  $description: One click to connect or disconnect. Rows no longer open when clicked; right-click one for other options.
- scanNetworks: true
  $name: Look for Wi-Fi networks automatically
  $description: Keep scanning while the Wi-Fi list is open. Otherwise use the refresh button.
- searchDevices: true
  $name: Look for Bluetooth devices automatically
  $description: Keep searching while the Bluetooth list is open. Otherwise use the refresh button.
- moveNotifications: true
  $name: Move notifications out of the way
  $description: Applies to notifications that would cover the open flyout.
- openList: last
  $name: List shown on opening
  $options:
  - last: The one shown last time
  - wifi: Wi-Fi networks
  - bluetooth: Bluetooth devices
- trayIcon: status
  $name: Tray icon
  $options:
  - status: Network status, like the Windows network icon
  - bluetooth: Bluetooth
- customTrayIcon: ""
  $name: Custom tray icon
  $description: Full path to an .ico, .svg or image file, or to a folder with an icon for each state. Name those wifi-1 (weakest signal) to wifi-4, wired, connecting, offline and bluetooth, like wifi-4.ico. Only the icon being shown is kept in memory. If it's blank or can't be read, the default icon shows.
- maxVisibleItems: "6"
  $name: List height
  $description: Rows shown before the list scrolls, limited by screen space.
  $options:
  - "3": "3"
  - "4": "4"
  - "5": "5"
  - "6": "6"
  - "7": "7"
  - "8": "8"
  - "9": "9"
  - "10": "10"
  - "11": "11"
  - "12": "12"
- hiddenNetworks: [""]
  $name: Hidden networks
  $description: Network names (SSIDs) to hide, up to 256. Not case-sensitive.
- hiddenDevices: [""]
  $name: Hidden Bluetooth devices
  $description: Device names to hide, up to 256. Not case-sensitive.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <d2d1.h>
#include <d2d1_3.h>
#include <dwrite.h>
#include <wlanapi.h>
#include <netlistmgr.h>
#include <mmdeviceapi.h>
#include <devicetopology.h>
#include <ks.h>
#include <propsys.h>
#include <tlhelp32.h>
#include <setupapi.h>
#include <devpropdef.h>
#include <dispatcherqueue.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>
#include <cwctype>
#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.Networking.NetworkOperators.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>

namespace {

namespace bluetooth = winrt::Windows::Devices::Bluetooth;
namespace connectivity = winrt::Windows::Networking::Connectivity;
namespace enumeration = winrt::Windows::Devices::Enumeration;
namespace foundation = winrt::Windows::Foundation;
namespace operators = winrt::Windows::Networking::NetworkOperators;
namespace radios = winrt::Windows::Devices::Radios;

// PKEY_Device_ContainerId: every part of one physical device shares it, so it
// ties a Bluetooth device to its audio endpoints.
constexpr PROPERTYKEY kDeviceContainerId = {
    {0x8c7ed206, 0x3f8a, 0x4827,
     {0xb3, 0xab, 0xae, 0x9e, 0x1f, 0xae, 0xfc, 0x6c}},
    2};

// KSPROPSETID_BtAudio. Getting one of its properties makes the Windows
// Bluetooth audio driver reconnect to, or disconnect from, the device once.
// This is what the Sound control panel's Connect command uses.
constexpr GUID kBluetoothAudioProperties = {
    0x7fa06c40, 0xb8f6, 0x4c7e, {0x85, 0x56, 0xe8, 0xc3, 0x3a, 0x12, 0xe5, 0x4d}};
constexpr ULONG kOneshotReconnect = 0;
constexpr ULONG kOneshotDisconnect = 1;

constexpr CLSID kCLSID_NetworkListManager = {
    0xdcb00c01, 0x570f, 0x4a9b, {0x8d, 0x69, 0x19, 0x9f, 0xdb, 0xa5, 0x72, 0x3b}};
constexpr IID kIID_INetworkListManager = {
    0xdcb00000, 0x570f, 0x4a9b, {0x8d, 0x69, 0x19, 0x9f, 0xdb, 0xa5, 0x72, 0x3b}};

// DEVPKEY_Device_ContainerId, the same property for SetupAPI.
constexpr DEVPROPKEY kDeviceContainerProperty = {
    {0x8c7ed206, 0x3f8a, 0x4827, {0xb3, 0xab, 0xae, 0x9e, 0x1f, 0xae, 0xfc, 0x6c}}, 2};

// WlanUIEditProfile, from wlanui.dll. MinGW's declaration of its last
// parameter is wrong.
using WlanUIEditProfileFunction = DWORD(WINAPI*)(DWORD version, LPCWSTR profile, GUID* adapter,
                                                 HWND owner, WL_DISPLAY_PAGES page,
                                                 PVOID reserved, PWLAN_REASON_CODE reason);

// The Radio Management service's interface, which the airplane mode switch in
// Quick Settings uses. Windows has no public API for airplane mode. The
// "system radio state" is the opposite: it is on while airplane mode is off.
struct IRadioManager : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsRMSupported(DWORD* supported) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetUIRadioInstances(IUnknown** instances) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSystemRadioState(BOOL* enabled, BOOL* switchOn,
                                                          DWORD* changeReason) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetSystemRadioState(BOOL enabled) = 0;
    virtual HRESULT STDMETHODCALLTYPE Refresh() = 0;
    virtual HRESULT STDMETHODCALLTYPE OnHardwareSliderChange(BOOL switchOn, BOOL changing) = 0;
};
constexpr CLSID kCLSID_RadioManagementAPI = {
    0x581333f6, 0x28db, 0x41be, {0xbc, 0x7a, 0xff, 0x20, 0x1f, 0x12, 0xf3, 0xf6}};
constexpr IID kIID_IRadioManager = {
    0xdb3afbfb, 0x08e6, 0x46c6, {0xaa, 0x70, 0xbf, 0x9a, 0x34, 0xc3, 0x0a, 0xb7}};

// The battery level some Bluetooth devices report, in percent.
constexpr PCWSTR kBatteryProperty = L"{104EA319-6EE2-4701-BD47-8DDBF425BBE5} 2";

// DOT11_AUTH_ALGORITHM values. Older headers lack the WPA3 ones.
constexpr int kAuthOpen = 1;
constexpr int kAuthWpaPsk = 4;
constexpr int kAuthRsnaPsk = 7;
constexpr int kAuthWpa3Sae = 9;
constexpr int kAuthOwe = 10;
constexpr int kCipherTkip = 2;

#ifndef NOTIFYICON_VERSION_4
#define NOTIFYICON_VERSION_4 4
#endif
#ifndef NIF_GUID
#define NIF_GUID 0x00000020
#endif
#ifndef NIF_SHOWTIP
#define NIF_SHOWTIP 0x00000080
#endif
#ifndef NIN_SELECT
#define NIN_SELECT (WM_USER + 0)
#endif
#ifndef NINF_KEY
#define NINF_KEY 0x1
#endif
#ifndef NIN_KEYSELECT
#define NIN_KEYSELECT (NIN_SELECT | NINF_KEY)
#endif
#ifndef EM_SETCUEBANNER
#define EM_SETCUEBANNER 0x1501
#endif

constexpr UINT WM_APP_TRAY = WM_APP + 1;
constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 2;
constexpr UINT WM_APP_SHOW_FLYOUT = WM_APP + 3;
constexpr UINT WM_APP_STATE_CHANGED = WM_APP + 4;
constexpr UINT WM_APP_OUTSIDE_CLICK = WM_APP + 5;
constexpr UINT_PTR TIMER_FRAME = 1;
constexpr UINT_PTR TIMER_REFRESH = 2;
constexpr UINT_PTR TIMER_CHECK_FOCUS = 3;
constexpr UINT_PTR TIMER_TRIM = 4;
constexpr UINT_PTR TIMER_SCAN = 5;
constexpr UINT_PTR TIMER_RECONNECT = 6;
constexpr UINT_PTR TIMER_APP_SWITCH = 7;
constexpr UINT APP_SWITCH_INTERVAL = 100;
constexpr ULONGLONG APP_SWITCH_OPEN_GRACE = 350;
constexpr ULONGLONG APP_SWITCH_TRAY_GRACE = 350;
constexpr UINT TRAY_ICON_ID = 0x5143;
// Generated once for this mod. Never regenerate it on startup or on updates.
constexpr GUID FLYOUT_TRAY_GUID = {
    0x3f1c8e52, 0x9a47, 0x4d2b,
    {0xb6, 0xe1, 0x58, 0xc0, 0xa7, 0xd9, 0x4f, 0x13}};

constexpr UINT MENU_CAST = 1;
constexpr UINT MENU_WIFI = 2;
constexpr UINT MENU_BLUETOOTH = 3;
constexpr UINT MENU_NETWORK_SETTINGS = 4;
constexpr UINT MENU_BLUETOOTH_SETTINGS = 5;
constexpr UINT MENU_ITEM_CONNECT = 6;
constexpr UINT MENU_ITEM_DISCONNECT = 7;
constexpr UINT MENU_ITEM_FORGET = 8;
constexpr UINT MENU_ITEM_SETTINGS = 9;
constexpr UINT MENU_AIRPLANE = 10;
constexpr UINT MENU_ITEM_PROPERTIES = 11;
constexpr UINT MENU_ITEM_REMOVE = 12;
constexpr UINT MENU_ITEM_PAIR = 13;
constexpr UINT MENU_HOTSPOT = 14;
constexpr UINT MENU_PROJECT = 15;
constexpr UINT MENU_NEARBY_SETTINGS = 16;
constexpr UINT MENU_ITEM_CANCEL = 17;
constexpr UINT MENU_ITEM_AUTO_CONNECT = 18;

constexpr ULONGLONG CONNECT_TIMEOUT = 45000;
constexpr ULONGLONG DEVICE_TIMEOUT = 25000;
constexpr ULONGLONG RADIO_TIMEOUT = 12000;
constexpr ULONGLONG PAIR_TIMEOUT = 120000; // Someone may have to type a PIN.
constexpr ULONGLONG TILE_ERROR_TIME = 6000;
constexpr UINT RECONNECT_INTERVAL = 5000;
constexpr int RECONNECT_CHECKS = 12;

struct Settings {
    std::wstring theme = L"system";
    bool compactMode = false;
    bool windowBorder = true;
    bool accentTiles = true;
    bool closeWhenFocusIsLost = false;
    int cornerRadius = -1; // In pixels at 100% scaling; -1 follows the visual style.
    bool windows10Style = false;
    bool closeOnOutsideClick = true;
    bool closeOnAppSwitch = false;
    bool closeButton = true;
    bool quickButtons = true;
    bool moveNotifications = true;
    bool scanNetworks = true;
    bool searchDevices = true;
    bool animations = true;
    bool accentBackground = false;
    int backgroundOpacity = 85;
    std::wstring backgroundEffect = L"blur";
    std::wstring openList = L"last";
    bool bluetoothTrayIcon = false;
    std::wstring customTrayIcon; // A cleaned-up path; empty for none.
    int maxVisibleItems = 6;
    std::vector<std::wstring> hiddenNetworks;
    std::vector<std::wstring> hiddenDevices;
};

struct Theme {
    COLORREF background;
    COLORREF panel;
    COLORREF text;
    COLORREF secondaryText;
    COLORREF accent;
    COLORREF accentText;
    COLORREF critical;
};

// ---------------------------------------------------------------------------
// What the worker thread knows about the radios, networks and devices. The UI
// thread reads copies of it.

enum class RadioStatus { Missing, Off, On, Disabled };

struct WifiNetwork {
    std::wstring key;      // "w:" and the SSID in hex; unique per network.
    std::wstring ssid;     // For display.
    std::string ssidBytes; // As broadcast.
    std::wstring profile;  // The saved profile, if any.
    std::optional<bool> autoConnect; // The profile's, where it can be changed.
    int signal = 0;        // 0 to 100.
    int auth = 0;          // DOT11_AUTH_ALGORITHM.
    int cipher = 0;        // DOT11_CIPHER_ALGORITHM.
    bool secured = false;
    bool connected = false;
};

struct PairedDevice {
    std::wstring key; // "b:" and the association endpoint ID.
    std::wstring id;
    std::wstring name;
    GUID container{};
    PCWSTR glyph = L"\uE702";
    int battery = -1;
    bool connected = false;
    bool audio = false; // Its audio endpoints can reconnect and disconnect it.
    bool nearby = false; // Found nearby and not paired; its key starts "n:".
};

struct ConnectivityState {
    bool loaded = false;
    RadioStatus wifi = RadioStatus::Missing;
    RadioStatus bluetooth = RadioStatus::Missing;
    bool wifiConnecting = false;
    std::wstring wifiNetwork; // The connected network's name.
    int wifiSignal = 0;
    bool otherConnection = false; // Online through something other than Wi-Fi.
    GUID wifiAdapter{};           // The Wi-Fi interface, while there is one.
    // Windows 11 24H2 and later only list networks for apps allowed to use
    // the location.
    bool wifiBlocked = false;
    // Missing if Windows has no airplane mode, On while it is on.
    RadioStatus airplaneMode = RadioStatus::Missing;
    std::vector<WifiNetwork> networks;
    std::vector<PairedDevice> devices;
    // Nearby devices that can be paired, searched for while the Bluetooth list
    // is open.
    std::vector<PairedDevice> nearby;
    bool searching = false; // The first search has not finished.
};

enum class TaskKind {
    SetWifi, SetBluetooth, SetAirplaneMode, SetHotspot, Scan,
    ConnectNetwork, CancelNetwork, DisconnectNetwork, ForgetNetwork,
    SetAutoConnect, ConnectDevice, DisconnectDevice, RemoveDevice, PairDevice,
};

struct Task {
    TaskKind kind;
    bool on = false;
    WifiNetwork network;
    std::wstring previousProfile; // The network to go back to on canceling.
    std::wstring password;
    bool autoConnect = true;
    PairedDevice device;
};

// The outcome of a task that failed, or of a connection attempt that Windows
// reported as failed. `key` names the row or tile it belongs to.
struct TaskResult {
    std::wstring key;
    std::wstring message;
    // Windows reports its own attempts too. Those are ignored unless the
    // flyout started one for the same network.
    bool onlyIfPending;
};

Settings g_settings;
Theme g_theme;
bool g_lightTheme;

HANDLE g_thread;
HANDLE g_windowReadyEvent;
std::atomic<HWND> g_hWnd;
UINT g_taskbarCreatedMessage;

// Shared between the UI and worker threads, under g_sharedLock.
SRWLOCK g_sharedLock = SRWLOCK_INIT;
[[clang::no_destroy]] std::deque<Task> g_tasks;
[[clang::no_destroy]] ConnectivityState g_sharedState;
[[clang::no_destroy]] std::vector<TaskResult> g_results;
HANDLE g_workerThread;
HANDLE g_workerWake;
std::atomic<bool> g_workerStop;
std::atomic<bool> g_refreshDevices;   // Re-read the Bluetooth devices too.
std::atomic<bool> g_statePosted;
std::atomic<bool> g_flyoutVisible;    // Refresh more often while it shows.

// The UI thread's copy.
[[clang::no_destroy]] ConnectivityState g_state;

void WakeWorker(bool devices) {
    if (devices) g_refreshDevices.store(true);
    if (g_workerWake) SetEvent(g_workerWake);
}

void QueueTask(Task task) {
    AcquireSRWLockExclusive(&g_sharedLock);
    g_tasks.push_back(std::move(task));
    ReleaseSRWLockExclusive(&g_sharedLock);
    WakeWorker(true);
}

void PostResult(std::wstring key, std::wstring message, bool onlyIfPending = false) {
    AcquireSRWLockExclusive(&g_sharedLock);
    g_results.push_back({std::move(key), std::move(message), onlyIfPending});
    ReleaseSRWLockExclusive(&g_sharedLock);
    HWND window = g_hWnd.load();
    if (window && !g_statePosted.exchange(true)) {
        PostMessageW(window, WM_APP_STATE_CHANGED, 0, 0);
    }
}

int ClampInt(int value, int minimum, int maximum) {
    return value < minimum ? minimum : (value > maximum ? maximum : value);
}

float Clamp01(float value) {
    return value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
}

std::wstring TrimSetting(const wchar_t* value) {
    std::wstring text = value ? value : L"";
    size_t first = text.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) return {};
    return text.substr(first, text.find_last_not_of(L" \t\r\n") - first + 1);
}

// Removes the spaces and the one pair of quotes around a pasted path, as
// "Copy as path" adds, and expands variables such as %USERPROFILE%.
std::wstring CustomTrayIconPath(const std::wstring& setting) {
    std::wstring path = TrimSetting(setting.c_str());
    if (path.size() >= 2 && path.front() == L'"' && path.back() == L'"') {
        path = TrimSetting(path.substr(1, path.size() - 2).c_str());
    }
    if (path.find(L'%') != std::wstring::npos) {
        DWORD length = ExpandEnvironmentStringsW(path.c_str(), nullptr, 0);
        std::wstring expanded(length, L'\0');
        if (length && ExpandEnvironmentStringsW(path.c_str(), expanded.data(), length) == length) {
            expanded.resize(length - 1);
            path = std::move(expanded);
        }
    }
    return path;
}

void LoadSettings() {
    WindhawkUtils::StringSetting theme = WindhawkUtils::StringSetting::make(L"theme");
    g_settings.theme = theme.get();
    if (g_settings.theme != L"dark" && g_settings.theme != L"light") {
        g_settings.theme = L"system";
    }
    g_settings.compactMode = Wh_GetIntSetting(L"compactMode") != 0;
    g_settings.windowBorder = Wh_GetIntSetting(L"windowBorder") != 0;
    // Windows rounds windows by 4 or 8 pixels; the mod draws larger corners.
    WindhawkUtils::StringSetting corners = WindhawkUtils::StringSetting::make(L"cornerRadius");
    if (!corners.get()[0] || wcscmp(corners.get(), L"auto") == 0) {
        g_settings.cornerRadius = -1;
    } else {
        int radius = _wtoi(corners.get());
        g_settings.cornerRadius = radius <= 0 ? 0 : radius <= 4 ? 4 : radius <= 8 ? 8
                                : radius <= 12 ? 12 : 16;
    }
    WindhawkUtils::StringSetting style = WindhawkUtils::StringSetting::make(L"visualStyle");
    g_settings.windows10Style = wcscmp(style.get(), L"windows10") == 0;
    g_settings.closeWhenFocusIsLost = Wh_GetIntSetting(L"closeWhenFocusIsLost") != 0;
    g_settings.closeOnOutsideClick = Wh_GetIntSetting(L"closeOnOutsideClick") != 0;
    g_settings.closeOnAppSwitch = Wh_GetIntSetting(L"closeOnAppSwitch") != 0;
    g_settings.closeButton = Wh_GetIntSetting(L"closeButton") != 0;
    g_settings.accentTiles = Wh_GetIntSetting(L"accentTiles") != 0;
    g_settings.quickButtons = Wh_GetIntSetting(L"quickButtons") != 0;
    g_settings.moveNotifications = Wh_GetIntSetting(L"moveNotifications") != 0;
    g_settings.scanNetworks = Wh_GetIntSetting(L"scanNetworks") != 0;
    g_settings.searchDevices = Wh_GetIntSetting(L"searchDevices") != 0;
    g_settings.animations = Wh_GetIntSetting(L"animations") != 0;
    g_settings.accentBackground = Wh_GetIntSetting(L"accentBackground") != 0;
    g_settings.backgroundOpacity = ClampInt(Wh_GetIntSetting(L"backgroundOpacity"), 0, 100);
    WindhawkUtils::StringSetting effect =
        WindhawkUtils::StringSetting::make(L"backgroundEffect");
    g_settings.backgroundEffect = effect.get();
    if (g_settings.backgroundEffect != L"glass" && g_settings.backgroundEffect != L"none") {
        g_settings.backgroundEffect = L"blur";
    }
    WindhawkUtils::StringSetting openList = WindhawkUtils::StringSetting::make(L"openList");
    g_settings.openList = openList.get();
    if (g_settings.openList != L"wifi" && g_settings.openList != L"bluetooth") {
        g_settings.openList = L"last";
    }
    WindhawkUtils::StringSetting trayIcon = WindhawkUtils::StringSetting::make(L"trayIcon");
    g_settings.bluetoothTrayIcon = wcscmp(trayIcon.get(), L"bluetooth") == 0;
    WindhawkUtils::StringSetting customIcon =
        WindhawkUtils::StringSetting::make(L"customTrayIcon");
    g_settings.customTrayIcon = CustomTrayIconPath(customIcon.get());
    WindhawkUtils::StringSetting pageSize =
        WindhawkUtils::StringSetting::make(L"maxVisibleItems");
    g_settings.maxVisibleItems = ClampInt(_wtoi(pageSize.get()), 3, 12);

    // The settings API has no array length query. Scan a bounded range so a
    // blank entry does not hide valid entries placed after it.
    for (auto [list, name] : {std::pair{&g_settings.hiddenNetworks, L"hiddenNetworks[%d]"},
                              std::pair{&g_settings.hiddenDevices, L"hiddenDevices[%d]"}}) {
        list->clear();
        for (int i = 0; i < 256; ++i) {
            auto entry = WindhawkUtils::StringSetting::make(name, i);
            std::wstring value = TrimSetting(entry.get());
            if (!value.empty()) list->push_back(std::move(value));
        }
    }
}

bool IsHidden(const std::vector<std::wstring>& hidden, const std::wstring& name) {
    return std::any_of(hidden.begin(), hidden.end(), [&](const std::wstring& entry) {
        return _wcsicmp(entry.c_str(), name.c_str()) == 0;
    });
}

// ---------------------------------------------------------------------------
// Worker thread. Everything here can block for a while (radio changes, scans,
// Bluetooth enumeration), so none of it runs on the UI thread. The thread is
// in a multithreaded COM apartment, so it can wait on WinRT operations.

HANDLE g_wlan;
GUID g_wlanInterface;
bool g_hasWlanInterface;
// When the last two Wi-Fi scans finished, as system time. Windows lists
// networks for minutes after they disappear, so one that neither scan heard is
// left out.
std::atomic<ULONGLONG> g_lastScanDone;
std::atomic<ULONGLONG> g_previousScanDone;
constexpr ULONGLONG SCAN_LENGTH = 8 * 10000000ULL; // Longer than a scan takes.
std::atomic<bool> g_scanWanted; // The Wi-Fi list is open and scans automatically.
std::atomic<bool> g_scanAlone;  // No scan follows this one, so it counts alone.
ULONGLONG g_scanRequested;      // Worker only.

ULONGLONG SystemTimeNow() {
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    return (static_cast<ULONGLONG>(now.dwHighDateTime) << 32) | now.dwLowDateTime;
}
// A profile this mod saved for a connection attempt that has not succeeded
// yet. It is deleted if the attempt fails, so a mistyped password is not kept.
std::wstring g_createdProfile;
[[clang::no_destroy]] std::optional<radios::Radio> g_wifiRadio;
[[clang::no_destroy]] std::optional<radios::Radio> g_bluetoothRadio;
[[clang::no_destroy]] radios::Radio::StateChanged_revoker g_wifiRadioRevoker;
[[clang::no_destroy]] radios::Radio::StateChanged_revoker g_bluetoothRadioRevoker;
ULONGLONG g_radiosTime;
[[clang::no_destroy]] std::vector<PairedDevice> g_lastDevices;
struct BatteryReading {
    GUID container;
    int level;
    ULONGLONG time;
};
[[clang::no_destroy]] std::vector<BatteryReading> g_batteryCache;

// Raw notifications from WLAN AutoConfig, which calls back on its own threads.
// The worker turns them into results.
struct ConnectionOutcome {
    std::string ssid;
    std::wstring profile;
    bool succeeded;
};
SRWLOCK g_outcomeLock = SRWLOCK_INIT;
[[clang::no_destroy]] std::vector<ConnectionOutcome> g_outcomes;

std::wstring DecodeSsid(const std::string& bytes) {
    if (bytes.empty()) return {};
    for (UINT codePage : {static_cast<UINT>(CP_UTF8), static_cast<UINT>(CP_ACP)}) {
        DWORD flags = codePage == CP_UTF8 ? MB_ERR_INVALID_CHARS : 0;
        int length = MultiByteToWideChar(codePage, flags, bytes.data(),
                                         static_cast<int>(bytes.size()), nullptr, 0);
        if (length > 0) {
            std::wstring text(length, L'\0');
            MultiByteToWideChar(codePage, flags, bytes.data(), static_cast<int>(bytes.size()),
                                text.data(), length);
            return text;
        }
    }
    return {};
}

std::wstring HexBytes(const std::string& bytes) {
    static const wchar_t digits[] = L"0123456789ABCDEF";
    std::wstring text;
    for (unsigned char c : bytes) {
        text += digits[c >> 4];
        text += digits[c & 15];
    }
    return text;
}

std::wstring NetworkKey(const std::string& ssidBytes) {
    return L"w:" + HexBytes(ssidBytes);
}

void WINAPI WlanNotificationCallback(PWLAN_NOTIFICATION_DATA data, PVOID) {
    if (!data) return;
    if (data->NotificationSource == WLAN_NOTIFICATION_SOURCE_ACM &&
        data->NotificationCode == wlan_notification_acm_connection_complete &&
        data->pData && data->dwDataSize >= sizeof(WLAN_CONNECTION_NOTIFICATION_DATA)) {
        auto* info = static_cast<WLAN_CONNECTION_NOTIFICATION_DATA*>(data->pData);
        ConnectionOutcome outcome;
        outcome.ssid.assign(reinterpret_cast<const char*>(info->dot11Ssid.ucSSID),
                            std::min<ULONG>(info->dot11Ssid.uSSIDLength, DOT11_SSID_MAX_LENGTH));
        outcome.profile = info->strProfileName;
        outcome.succeeded = info->wlanReasonCode == WLAN_REASON_CODE_SUCCESS;
        AcquireSRWLockExclusive(&g_outcomeLock);
        g_outcomes.push_back(std::move(outcome));
        ReleaseSRWLockExclusive(&g_outcomeLock);
    }
    // Windows' own scans count too.
    if (data->NotificationSource == WLAN_NOTIFICATION_SOURCE_ACM &&
        data->NotificationCode == wlan_notification_acm_scan_complete) {
        ULONGLONG now = SystemTimeNow();
        ULONGLONG last = g_lastScanDone.exchange(now);
        g_previousScanDone.store(g_scanAlone.exchange(false) ? now : last);
    }
    WakeWorker(false);
}

// Retried until it works, because the mod can start before WLAN AutoConfig is
// ready when Windows starts.
void OpenWlan() {
    DWORD version = 0;
    static bool logged;
    if (WlanOpenHandle(2, nullptr, &version, &g_wlan) != ERROR_SUCCESS) {
        g_wlan = nullptr;
        if (!logged) Wh_Log(L"WirelessQuickSettings: WLAN AutoConfig unavailable");
        logged = true;
        return;
    }
    logged = false;
    // Earlier scans were not seen, so networks only they heard count as old.
    ULONGLONG now = SystemTimeNow();
    g_lastScanDone.store(now);
    g_previousScanDone.store(now);
    DWORD result = WlanRegisterNotification(
        g_wlan, WLAN_NOTIFICATION_SOURCE_ACM | WLAN_NOTIFICATION_SOURCE_MSM, TRUE,
        WlanNotificationCallback, nullptr, nullptr, nullptr);
    if (result != ERROR_SUCCESS) {
        Wh_Log(L"WirelessQuickSettings: WLAN notifications unavailable, error %lu", result);
    }
}

void CloseWlan() {
    if (!g_wlan) return;
    WlanRegisterNotification(g_wlan, WLAN_NOTIFICATION_SOURCE_NONE, TRUE, nullptr,
                             nullptr, nullptr, nullptr);
    WlanCloseHandle(g_wlan, nullptr);
    g_wlan = nullptr;
}

// Radio objects are kept so that each is subscribed to once. A change made
// anywhere, such as in Quick Settings, refreshes the flyout and icon.
void TrackRadio(std::optional<radios::Radio>& slot, radios::Radio::StateChanged_revoker& revoker,
                const std::optional<radios::Radio>& found) {
    if (!found) {
        revoker.revoke();
        slot.reset();
        return;
    }
    // Windows hands out a new object for the same radio each time.
    if (slot && slot->Name() == found->Name()) return;
    revoker.revoke();
    slot = found;
    revoker = slot->StateChanged(winrt::auto_revoke,
        [](radios::Radio const&, foundation::IInspectable const&) { WakeWorker(true); });
}

// Created and used only by the worker thread.
IRadioManager* g_radioManager;
bool g_radioManagerTried;

IRadioManager* RadioManager() {
    if (!g_radioManager && !g_radioManagerTried) {
        g_radioManagerTried = true;
        DWORD supported = 0;
        if (FAILED(CoCreateInstance(kCLSID_RadioManagementAPI, nullptr, CLSCTX_ALL,
                                    kIID_IRadioManager,
                                    reinterpret_cast<void**>(&g_radioManager))) ||
            !g_radioManager) {
            g_radioManager = nullptr;
            Wh_Log(L"WirelessQuickSettings: airplane mode is not available");
        } else if (FAILED(g_radioManager->IsRMSupported(&supported)) || !supported) {
            g_radioManager->Release();
            g_radioManager = nullptr;
            Wh_Log(L"WirelessQuickSettings: airplane mode is not supported");
        }
    }
    return g_radioManager;
}

RadioStatus ReadAirplaneMode() {
    IRadioManager* manager = RadioManager();
    BOOL radiosOn = TRUE, switchOn = TRUE;
    DWORD reason = 0;
    if (!manager || FAILED(manager->GetSystemRadioState(&radiosOn, &switchOn, &reason))) {
        return RadioStatus::Missing;
    }
    return radiosOn ? RadioStatus::Off : RadioStatus::On;
}

std::wstring SetAirplaneMode(bool on) {
    IRadioManager* manager = RadioManager();
    HRESULT result = manager ? manager->SetSystemRadioState(on ? FALSE : TRUE) : E_NOINTERFACE;
    if (SUCCEEDED(result)) return {};
    Wh_Log(L"WirelessQuickSettings: airplane mode change failed: 0x%08lX",
           static_cast<unsigned long>(result));
    return on ? L"Couldn't turn on airplane mode" : L"Couldn't turn off airplane mode";
}

// Missing without the mobile hotspot API. Disabled when it can't be switched
// because there is no internet connection to share or a change is in progress.
RadioStatus ReadHotspot() {
    try {
        auto profile = connectivity::NetworkInformation::GetInternetConnectionProfile();
        if (!profile || operators::NetworkOperatorTetheringManager::
                            GetTetheringCapabilityFromConnectionProfile(profile) !=
                        operators::TetheringCapability::Enabled) {
            return RadioStatus::Disabled;
        }
        switch (operators::NetworkOperatorTetheringManager::CreateFromConnectionProfile(profile)
                    .TetheringOperationalState()) {
            case operators::TetheringOperationalState::On: return RadioStatus::On;
            case operators::TetheringOperationalState::Off: return RadioStatus::Off;
            default: return RadioStatus::Disabled;
        }
    } catch (...) {
        return RadioStatus::Missing;
    }
}

// For the UI thread, which can't make COM calls while it handles an
// input-synchronous call.
RadioStatus ReadHotspotElsewhere() {
    auto status = std::make_shared<std::atomic<int>>(-1);
    std::thread([status] {
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            status->store(static_cast<int>(ReadHotspot()));
            winrt::uninit_apartment();
        } catch (...) {
            status->store(static_cast<int>(RadioStatus::Missing));
        }
    }).detach();
    for (int i = 0; i < 100 && status->load() < 0; ++i) Sleep(10);
    return status->load() < 0 ? RadioStatus::Missing : static_cast<RadioStatus>(status->load());
}

// Kept by the worker thread until the change finishes.
foundation::IAsyncOperation<operators::NetworkOperatorTetheringOperationResult> g_hotspotChange{nullptr};

void SetHotspot(bool on) {
    try {
        auto profile = connectivity::NetworkInformation::GetInternetConnectionProfile();
        if (!profile) {
            Wh_Log(L"WirelessQuickSettings: no internet connection to share");
            return;
        }
        auto manager = operators::NetworkOperatorTetheringManager::CreateFromConnectionProfile(profile);
        g_hotspotChange = on ? manager.StartTetheringAsync() : manager.StopTetheringAsync();
        g_hotspotChange.Completed([manager](auto const& operation, foundation::AsyncStatus status) {
            try {
                if (status == foundation::AsyncStatus::Completed) {
                    auto result = operation.GetResults();
                    if (result.Status() == operators::TetheringOperationStatus::Success) return;
                    Wh_Log(L"WirelessQuickSettings: mobile hotspot change failed, status %d: %ls",
                           static_cast<int>(result.Status()), result.AdditionalErrorMessage().c_str());
                } else {
                    Wh_Log(L"WirelessQuickSettings: mobile hotspot change failed, async status %d",
                           static_cast<int>(status));
                }
            } catch (...) {
                Wh_Log(L"WirelessQuickSettings: mobile hotspot change failed");
            }
        });
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"WirelessQuickSettings: mobile hotspot change failed: 0x%08X",
               static_cast<unsigned>(error.code()));
    }
}

void ReleaseRadios() {
    if (g_radioManager) {
        g_radioManager->Release();
        g_radioManager = nullptr;
    }
    g_radioManagerTried = false;
    g_wifiRadioRevoker.revoke();
    g_bluetoothRadioRevoker.revoke();
    g_wifiRadio.reset();
    g_bluetoothRadio.reset();
}

void RefreshRadios(bool force) {
    ULONGLONG now = GetTickCount64();
    if (!force && g_radiosTime && now - g_radiosTime < 15000 &&
        g_wifiRadio && g_bluetoothRadio) {
        return;
    }
    g_radiosTime = now;
    try {
        static bool accessRequested = false;
        if (!accessRequested) {
            accessRequested = true;
            auto access = radios::Radio::RequestAccessAsync().get();
            if (access != radios::RadioAccessStatus::Allowed) {
                Wh_Log(L"WirelessQuickSettings: radio access status %d", static_cast<int>(access));
            }
        }
        std::optional<radios::Radio> wifi, bluetoothRadio;
        for (auto const& radio : radios::Radio::GetRadiosAsync().get()) {
            if (radio.Kind() == radios::RadioKind::WiFi && !wifi) wifi = radio;
            if (radio.Kind() == radios::RadioKind::Bluetooth && !bluetoothRadio) bluetoothRadio = radio;
        }
        TrackRadio(g_wifiRadio, g_wifiRadioRevoker, wifi);
        TrackRadio(g_bluetoothRadio, g_bluetoothRadioRevoker, bluetoothRadio);
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"WirelessQuickSettings: radios unavailable: 0x%08X",
               static_cast<unsigned>(error.code()));
    } catch (...) {
        Wh_Log(L"WirelessQuickSettings: radios unavailable");
    }
}

RadioStatus StatusOfRadio(const std::optional<radios::Radio>& radio) {
    if (!radio) return RadioStatus::Missing;
    try {
        switch (radio->State()) {
            case radios::RadioState::On: return RadioStatus::On;
            case radios::RadioState::Off: return RadioStatus::Off;
            case radios::RadioState::Disabled: return RadioStatus::Disabled;
            default: return RadioStatus::Missing;
        }
    } catch (...) {
        return RadioStatus::Missing;
    }
}

// The Wi-Fi radio's state from WLAN AutoConfig, used when Windows has no radio
// object for it.
RadioStatus WlanRadioStatus() {
    DWORD size = 0;
    WLAN_RADIO_STATE* radio = nullptr;
    if (WlanQueryInterface(g_wlan, &g_wlanInterface, wlan_intf_opcode_radio_state, nullptr,
                           &size, reinterpret_cast<void**>(&radio), nullptr) != ERROR_SUCCESS ||
        !radio) {
        return RadioStatus::On;
    }
    RadioStatus status = RadioStatus::Off;
    for (DWORD i = 0; i < radio->dwNumberOfPhys; ++i) {
        const auto& phy = radio->PhyRadioState[i];
        if (phy.dot11HardwareRadioState == dot11_radio_state_off) {
            status = RadioStatus::Disabled;
        } else if (phy.dot11SoftwareRadioState == dot11_radio_state_on &&
                   status != RadioStatus::Disabled) {
            status = RadioStatus::On;
        }
    }
    WlanFreeMemory(radio);
    return status;
}

bool SetWlanRadio(bool on) {
    DWORD size = 0;
    WLAN_RADIO_STATE* radio = nullptr;
    if (WlanQueryInterface(g_wlan, &g_wlanInterface, wlan_intf_opcode_radio_state, nullptr,
                           &size, reinterpret_cast<void**>(&radio), nullptr) != ERROR_SUCCESS ||
        !radio) {
        return false;
    }
    bool changed = false;
    for (DWORD i = 0; i < radio->dwNumberOfPhys; ++i) {
        WLAN_PHY_RADIO_STATE state{};
        state.dwPhyIndex = radio->PhyRadioState[i].dwPhyIndex;
        state.dot11SoftwareRadioState = on ? dot11_radio_state_on : dot11_radio_state_off;
        DWORD result = WlanSetInterface(g_wlan, &g_wlanInterface, wlan_intf_opcode_radio_state,
                                        sizeof(state), &state, nullptr);
        if (result == ERROR_SUCCESS) {
            changed = true;
        } else {
            Wh_Log(L"WirelessQuickSettings: WLAN radio change failed, error %lu", result);
        }
    }
    WlanFreeMemory(radio);
    return changed;
}

std::wstring ReadProfile(const std::wstring& name, DWORD* flags) {
    LPWSTR text = nullptr;
    *flags = 0;
    if (WlanGetProfile(g_wlan, &g_wlanInterface, name.c_str(), nullptr, &text, flags,
                       nullptr) != ERROR_SUCCESS || !text) {
        return {};
    }
    std::wstring xml = text;
    WlanFreeMemory(text);
    return xml;
}

constexpr PCWSTR kAutoMode = L"<connectionMode>auto</connectionMode>";
constexpr PCWSTR kManualMode = L"<connectionMode>manual</connectionMode>";

std::optional<bool> ReadAutoConnect(const std::wstring& profile) {
    DWORD flags;
    std::wstring xml = ReadProfile(profile, &flags);
    if (flags & WLAN_PROFILE_GROUP_POLICY) return {};
    if (xml.find(kAutoMode) != std::wstring::npos) return true;
    if (xml.find(kManualMode) != std::wstring::npos) return false;
    return {};
}

void ReadWifi(ConnectivityState& state) {
    g_hasWlanInterface = false;
    state.networks.clear();
    if (!g_wlan) OpenWlan();
    if (!g_wlan) return;
    WLAN_INTERFACE_INFO_LIST* interfaces = nullptr;
    if (WlanEnumInterfaces(g_wlan, nullptr, &interfaces) != ERROR_SUCCESS || !interfaces) {
        // The service restarted, so this handle no longer works. Open a new
        // one next time.
        CloseWlan();
        return;
    }
    if (interfaces->dwNumberOfItems) {
        // Like the Windows flyout, show the first adapter.
        const WLAN_INTERFACE_INFO& info = interfaces->InterfaceInfo[0];
        g_wlanInterface = info.InterfaceGuid;
        g_hasWlanInterface = true;
        state.wifiConnecting = info.isState == wlan_interface_state_associating ||
                               info.isState == wlan_interface_state_discovering ||
                               info.isState == wlan_interface_state_authenticating;
    }
    WlanFreeMemory(interfaces);
    if (!g_hasWlanInterface) return;

    std::string connectedSsid;
    DWORD size = 0;
    WLAN_CONNECTION_ATTRIBUTES* connection = nullptr;
    if (WlanQueryInterface(g_wlan, &g_wlanInterface, wlan_intf_opcode_current_connection,
                           nullptr, &size, reinterpret_cast<void**>(&connection),
                           nullptr) == ERROR_SUCCESS && connection) {
        if (connection->isState == wlan_interface_state_connected) {
            const DOT11_SSID& ssid = connection->wlanAssociationAttributes.dot11Ssid;
            connectedSsid.assign(reinterpret_cast<const char*>(ssid.ucSSID),
                                 std::min<ULONG>(ssid.uSSIDLength, DOT11_SSID_MAX_LENGTH));
            state.wifiNetwork = DecodeSsid(connectedSsid);
            state.wifiSignal = static_cast<int>(connection->wlanAssociationAttributes.wlanSignalQuality);
        }
        WlanFreeMemory(connection);
    }

    // When each network was last heard, taken from the newest beacon of its
    // access points.
    std::vector<std::pair<std::string, ULONGLONG>> heard;
    ULONGLONG previousScan = g_previousScanDone.load();
    WLAN_BSS_LIST* stations = nullptr;
    if (previousScan &&
        WlanGetNetworkBssList(g_wlan, &g_wlanInterface, nullptr, dot11_BSS_type_infrastructure,
                              FALSE, nullptr, &stations) == ERROR_SUCCESS && stations) {
        for (DWORD i = 0; i < stations->dwNumberOfItems; ++i) {
            const WLAN_BSS_ENTRY& station = stations->wlanBssEntries[i];
            std::string bytes(reinterpret_cast<const char*>(station.dot11Ssid.ucSSID),
                              std::min<ULONG>(station.dot11Ssid.uSSIDLength, DOT11_SSID_MAX_LENGTH));
            auto known = std::find_if(heard.begin(), heard.end(),
                                      [&](const auto& item) { return item.first == bytes; });
            if (known == heard.end()) {
                heard.emplace_back(bytes, station.ullHostTimestamp);
            } else {
                known->second = std::max(known->second, station.ullHostTimestamp);
            }
        }
        WlanFreeMemory(stations);
    }
    auto gone = [&](const std::string& bytes) {
        auto known = std::find_if(heard.begin(), heard.end(),
                                  [&](const auto& item) { return item.first == bytes; });
        return known != heard.end() && known->second + SCAN_LENGTH < previousScan;
    };

    WLAN_AVAILABLE_NETWORK_LIST* list = nullptr;
    DWORD listed = WlanGetAvailableNetworkList(g_wlan, &g_wlanInterface, 0, nullptr, &list);
    if (listed == ERROR_ACCESS_DENIED) {
        static bool logged = false;
        if (!logged) Wh_Log(L"WirelessQuickSettings: Wi-Fi networks need location access");
        logged = true;
        state.wifiBlocked = true;
    }
    if (listed != ERROR_SUCCESS || !list) return;
    for (DWORD i = 0; i < list->dwNumberOfItems; ++i) {
        const WLAN_AVAILABLE_NETWORK& entry = list->Network[i];
        if (entry.dot11BssType != dot11_BSS_type_infrastructure || !entry.dot11Ssid.uSSIDLength) {
            continue; // Hidden networks have no name to show.
        }
        std::string bytes(reinterpret_cast<const char*>(entry.dot11Ssid.ucSSID),
                          std::min<ULONG>(entry.dot11Ssid.uSSIDLength, DOT11_SSID_MAX_LENGTH));
        bool connected = (entry.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED) ||
                         (!connectedSsid.empty() && bytes == connectedSsid);
        if (!connected && gone(bytes)) continue;
        // Windows lists a network once per saved profile, and once more
        // without one. Merge them, keeping the profile.
        std::wstring key = NetworkKey(bytes);
        auto existing = std::find_if(state.networks.begin(), state.networks.end(),
                                     [&](const WifiNetwork& network) { return network.key == key; });
        WifiNetwork* network;
        if (existing == state.networks.end()) {
            state.networks.emplace_back();
            network = &state.networks.back();
            network->key = key;
            network->ssidBytes = bytes;
            network->ssid = DecodeSsid(bytes);
            network->auth = entry.dot11DefaultAuthAlgorithm;
            network->cipher = entry.dot11DefaultCipherAlgorithm;
            network->secured = entry.bSecurityEnabled != FALSE;
        } else {
            network = &*existing;
        }
        network->signal = std::max(network->signal, static_cast<int>(entry.wlanSignalQuality));
        if ((entry.dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE) && network->profile.empty()) {
            network->profile = entry.strProfileName;
        }
        if (connected) network->connected = true;
    }
    WlanFreeMemory(list);
    for (auto& network : state.networks) {
        if (!network.profile.empty()) network.autoConnect = ReadAutoConnect(network.profile);
    }
    std::stable_sort(state.networks.begin(), state.networks.end(),
                     [](const WifiNetwork& a, const WifiNetwork& b) {
        if (a.connected != b.connected) return a.connected;
        return a.signal > b.signal;
    });
}

// Whether the computer is online through an adapter other than Wi-Fi, such as
// Ethernet. The tray icon then shows that instead of a missing Wi-Fi network.
bool ReadOtherConnection() {
    INetworkListManager* manager = nullptr;
    if (FAILED(CoCreateInstance(kCLSID_NetworkListManager, nullptr, CLSCTX_ALL,
                                kIID_INetworkListManager,
                                reinterpret_cast<void**>(&manager))) || !manager) {
        return false;
    }
    bool found = false;
    IEnumNetworkConnections* connections = nullptr;
    if (SUCCEEDED(manager->GetNetworkConnections(&connections)) && connections) {
        INetworkConnection* connection = nullptr;
        ULONG fetched = 0;
        while (!found && connections->Next(1, &connection, &fetched) == S_OK && connection) {
            NLM_CONNECTIVITY connectivity = NLM_CONNECTIVITY_DISCONNECTED;
            GUID adapter{};
            if (SUCCEEDED(connection->GetConnectivity(&connectivity)) &&
                (connectivity & (NLM_CONNECTIVITY_IPV4_INTERNET | NLM_CONNECTIVITY_IPV6_INTERNET)) &&
                SUCCEEDED(connection->GetAdapterId(&adapter)) &&
                !(g_hasWlanInterface && IsEqualGUID(adapter, g_wlanInterface))) {
                found = true;
            }
            connection->Release();
            connection = nullptr;
        }
        connections->Release();
    }
    manager->Release();
    return found;
}

std::optional<uint32_t> ReadNumber(foundation::IInspectable const& value) {
    if (!value) return std::nullopt;
    if (auto number = value.try_as<foundation::IReference<uint8_t>>()) return number.Value();
    if (auto number = value.try_as<foundation::IReference<uint16_t>>()) return number.Value();
    if (auto number = value.try_as<foundation::IReference<uint32_t>>()) return number.Value();
    if (auto number = value.try_as<foundation::IReference<int32_t>>()) {
        return static_cast<uint32_t>(std::max(0, number.Value()));
    }
    return std::nullopt;
}

// The glyph Windows would show for a device, from its Bluetooth class of
// device or, for Bluetooth LE, its appearance.
PCWSTR DeviceGlyph(int major, int minor, int category, int subcategory) {
    switch (major) {
        case 1: return L"\uE7F8"; // Computer.
        case 2: return L"\uE8EA"; // Phone.
        case 4:                   // Audio and video.
            switch (minor) {
                case 2: return L"\uE95B";  // Hands-free headset.
                case 4: return L"\uE720";  // Microphone.
                case 5: case 7: case 8: case 10: return L"\uE7F5"; // Speakers.
                default: return L"\uE7F6"; // Headphones.
            }
        case 5: // Peripheral.
            if ((minor & 0x0F) == 1 || (minor & 0x0F) == 2) return L"\uE7FC";
            if (minor & 0x10) return L"\uE765";
            if (minor & 0x20) return L"\uE962";
            break;
    }
    switch (category) {
        case 1: return L"\uE8EA";
        case 2: return L"\uE7F8";
        case 3: return L"\uE916";
        case 10: return L"\uE8D6";
        case 15:
            if (subcategory == 1) return L"\uE765";
            if (subcategory == 2) return L"\uE962";
            if (subcategory == 3 || subcategory == 4) return L"\uE7FC";
            break;
    }
    return L"\uE702";
}

std::vector<GUID> ReadAudioContainers() {
    std::vector<GUID> containers;
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
                                __uuidof(IMMDeviceEnumerator),
                                reinterpret_cast<void**>(&enumerator))) || !enumerator) {
        return containers;
    }
    IMMDeviceCollection* endpoints = nullptr;
    UINT count = 0;
    if (SUCCEEDED(enumerator->EnumAudioEndpoints(eAll, DEVICE_STATE_ACTIVE | DEVICE_STATE_UNPLUGGED,
                                                 &endpoints)) && endpoints) {
        endpoints->GetCount(&count);
        for (UINT i = 0; i < count; ++i) {
            IMMDevice* endpoint = nullptr;
            if (FAILED(endpoints->Item(i, &endpoint)) || !endpoint) continue;
            IPropertyStore* store = nullptr;
            if (SUCCEEDED(endpoint->OpenPropertyStore(STGM_READ, &store)) && store) {
                PROPVARIANT value;
                PropVariantInit(&value);
                if (SUCCEEDED(store->GetValue(kDeviceContainerId, &value)) &&
                    value.vt == VT_CLSID && value.puuid) {
                    containers.push_back(*value.puuid);
                }
                PropVariantClear(&value);
                store->Release();
            }
            endpoint->Release();
        }
        endpoints->Release();
    }
    enumerator->Release();
    return containers;
}

int ReadBattery(const GUID& container) {
    ULONGLONG now = GetTickCount64();
    for (const auto& reading : g_batteryCache) {
        if (IsEqualGUID(reading.container, container) && now - reading.time < 60000) {
            return reading.level;
        }
    }
    int level = -1;
    try {
        WCHAR text[64];
        StringFromGUID2(container, text, ARRAYSIZE(text));
        std::wstring query = L"System.Devices.ContainerId:=\"" + std::wstring(text) + L"\"";
        auto properties = winrt::single_threaded_vector<winrt::hstring>({kBatteryProperty});
        auto nodes = enumeration::DeviceInformation::FindAllAsync(
            query, properties, enumeration::DeviceInformationKind::Device).get();
        for (auto const& node : nodes) {
            auto value = ReadNumber(node.Properties().TryLookup(kBatteryProperty));
            if (value && *value <= 100) {
                level = static_cast<int>(*value);
                break;
            }
        }
    } catch (...) {
    }
    g_batteryCache.erase(std::remove_if(g_batteryCache.begin(), g_batteryCache.end(),
        [&](const BatteryReading& reading) {
            return IsEqualGUID(reading.container, container) || now - reading.time > 600000;
        }), g_batteryCache.end());
    g_batteryCache.push_back({container, level, now});
    return level;
}

void ReadDevices(std::vector<PairedDevice>& devices) {
    devices.clear();
    std::vector<GUID> audio = ReadAudioContainers();
    PCWSTR names[] = {
        L"System.Devices.Aep.IsConnected",
        L"System.Devices.Aep.ContainerId",
        L"System.Devices.Aep.Bluetooth.Cod.Major",
        L"System.Devices.Aep.Bluetooth.Cod.Minor",
        L"System.Devices.Aep.Bluetooth.Le.Appearance.Category",
        L"System.Devices.Aep.Bluetooth.Le.Appearance.Subcategory",
    };
    try {
        auto properties = winrt::single_threaded_vector<winrt::hstring>();
        for (PCWSTR name : names) properties.Append(name);
        // These selectors turn off device inquiry. Without that, the query
        // waits about 30 seconds for devices nearby to answer.
        winrt::hstring selectors[] = {
            bluetooth::BluetoothDevice::GetDeviceSelectorFromPairingState(true),
            bluetooth::BluetoothLEDevice::GetDeviceSelectorFromPairingState(true),
        };
        for (const auto& selector : selectors) {
            auto found = enumeration::DeviceInformation::FindAllAsync(
                selector, properties, enumeration::DeviceInformationKind::AssociationEndpoint).get();
            for (auto const& info : found) {
                PairedDevice device;
                device.id = info.Id();
                device.name = info.Name();
                if (device.name.empty()) continue;
                auto values = info.Properties();
                auto connected = values.TryLookup(names[0]).try_as<foundation::IReference<bool>>();
                device.connected = connected && connected.Value();
                if (auto container = values.TryLookup(names[1]).try_as<foundation::IReference<winrt::guid>>()) {
                    winrt::guid value = container.Value();
                    memcpy(&device.container, &value, sizeof(GUID));
                }
                int major = static_cast<int>(ReadNumber(values.TryLookup(names[2])).value_or(0));
                int minor = static_cast<int>(ReadNumber(values.TryLookup(names[3])).value_or(0));
                int category = static_cast<int>(ReadNumber(values.TryLookup(names[4])).value_or(0));
                int subcategory = static_cast<int>(ReadNumber(values.TryLookup(names[5])).value_or(0));
                device.glyph = DeviceGlyph(major, minor, category, subcategory);
                device.audio = std::any_of(audio.begin(), audio.end(), [&](const GUID& id) {
                    return IsEqualGUID(id, device.container);
                });
                // A dual-mode device is paired over both transports. Show it once.
                auto twin = std::find_if(devices.begin(), devices.end(), [&](const PairedDevice& other) {
                    return IsEqualGUID(other.container, device.container) &&
                           !IsEqualGUID(device.container, GUID{});
                });
                if (twin != devices.end()) {
                    twin->connected |= device.connected;
                    continue;
                }
                device.key = L"b:" + device.id;
                devices.push_back(std::move(device));
            }
        }
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"WirelessQuickSettings: Bluetooth devices unavailable: 0x%08X",
               static_cast<unsigned>(error.code()));
    } catch (...) {
        Wh_Log(L"WirelessQuickSettings: Bluetooth devices unavailable");
    }
    for (auto& device : devices) {
        if (device.connected) device.battery = ReadBattery(device.container);
    }
    std::stable_sort(devices.begin(), devices.end(), [](const PairedDevice& a, const PairedDevice& b) {
        if (a.connected != b.connected) return a.connected;
        return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
    });
}

std::wstring XmlEscape(const std::wstring& text) {
    std::wstring result;
    for (wchar_t c : text) {
        switch (c) {
            case L'&': result += L"&amp;"; break;
            case L'<': result += L"&lt;"; break;
            case L'>': result += L"&gt;"; break;
            case L'"': result += L"&quot;"; break;
            case L'\'': result += L"&apos;"; break;
            default: result += c;
        }
    }
    return result;
}

bool IsNetworkKey(const std::wstring& key) {
    return key.size() == 64 && std::all_of(key.begin(), key.end(), [](wchar_t c) {
        return std::iswxdigit(c) != 0;
    });
}

// A profile for a network that has none, in the form the Windows flyout saves.
// Empty for security types this mod does not set up.
std::wstring ProfileXml(const WifiNetwork& network, const std::wstring& password,
                        bool autoConnect) {
    PCWSTR authentication = nullptr;
    PCWSTR encryption = L"AES";
    bool sharedKey = false;
    switch (network.auth) {
        case kAuthOpen:
            if (network.secured) return {}; // WEP.
            authentication = L"open";
            encryption = L"none";
            break;
        case kAuthWpaPsk:
            authentication = L"WPAPSK";
            if (network.cipher == kCipherTkip) encryption = L"TKIP";
            sharedKey = true;
            break;
        case kAuthRsnaPsk:
            authentication = L"WPA2PSK";
            if (network.cipher == kCipherTkip) encryption = L"TKIP";
            sharedKey = true;
            break;
        case kAuthWpa3Sae:
            authentication = L"WPA3SAE";
            sharedKey = true;
            break;
        case kAuthOwe:
            authentication = L"OWE";
            break;
        default:
            return {};
    }
    std::wstring name = XmlEscape(network.ssid.empty() ? HexBytes(network.ssidBytes) : network.ssid);
    std::wstring xml =
        L"<?xml version=\"1.0\"?>"
        L"<WLANProfile xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\">"
        L"<name>" + name + L"</name>"
        L"<SSIDConfig><SSID><hex>" + HexBytes(network.ssidBytes) + L"</hex>"
        L"<name>" + name + L"</name></SSID></SSIDConfig>"
        L"<connectionType>ESS</connectionType>"
        L"<connectionMode>" + std::wstring(autoConnect ? L"auto" : L"manual") + L"</connectionMode>"
        L"<MSM><security><authEncryption>"
        L"<authentication>" + authentication + L"</authentication>"
        L"<encryption>" + encryption + L"</encryption>"
        L"<useOneX>false</useOneX></authEncryption>";
    if (sharedKey) {
        xml += L"<sharedKey><keyType>";
        // WPA and WPA2 also take the raw 256-bit key. WPA3 only takes a password.
        bool rawKey = network.auth != kAuthWpa3Sae && IsNetworkKey(password);
        xml += rawKey ? L"networkKey" : L"passPhrase";
        xml += L"</keyType><protected>false</protected><keyMaterial>" + XmlEscape(password) +
               L"</keyMaterial></sharedKey>";
    }
    xml += L"</security></MSM></WLANProfile>";
    return xml;
}

void DeleteCreatedProfile() {
    if (g_createdProfile.empty()) return;
    if (g_wlan && g_hasWlanInterface) {
        WlanDeleteProfile(g_wlan, &g_wlanInterface, g_createdProfile.c_str(), nullptr);
    }
    g_createdProfile.clear();
}

std::wstring ConnectNetwork(const Task& task) {
    if (!g_wlan || !g_hasWlanInterface) return L"Wi-Fi isn't available.";
    std::wstring profile = task.network.profile;
    if (profile.empty()) {
        std::wstring xml = ProfileXml(task.network, task.password, task.autoConnect);
        if (xml.empty()) return L"Connect to this network from Windows.";
        DeleteCreatedProfile();
        WLAN_REASON_CODE reason = WLAN_REASON_CODE_SUCCESS;
        DWORD result = WlanSetProfile(g_wlan, &g_wlanInterface, 0, xml.c_str(), nullptr, TRUE,
                                      nullptr, &reason);
        if (result != ERROR_SUCCESS) {
            Wh_Log(L"WirelessQuickSettings: saving a profile failed, error %lu, reason %lu", result, reason);
            return reason == WLAN_REASON_CODE_SUCCESS
                ? L"Windows couldn't save this network."
                : L"The network security key isn't valid.";
        }
        profile = task.network.ssid.empty() ? HexBytes(task.network.ssidBytes) : task.network.ssid;
        g_createdProfile = profile;
    }
    WLAN_CONNECTION_PARAMETERS parameters{};
    parameters.wlanConnectionMode = wlan_connection_mode_profile;
    parameters.strProfile = profile.c_str();
    parameters.dot11BssType = dot11_BSS_type_infrastructure;
    DWORD result = WlanConnect(g_wlan, &g_wlanInterface, &parameters, nullptr);
    if (result != ERROR_SUCCESS) {
        Wh_Log(L"WirelessQuickSettings: connecting failed, error %lu", result);
        if (g_createdProfile == profile) DeleteCreatedProfile();
        return L"Couldn't connect to this network.";
    }
    // WLAN AutoConfig reports the outcome later; see ProcessOutcomes.
    return {};
}

// Saves the profile again with the other mode. Its key stays encrypted, which
// Windows accepts on the computer that encrypted it.
std::wstring SetAutoConnect(const std::wstring& profile, bool on) {
    PCWSTR failed = L"Couldn't change this network.";
    if (!g_wlan || !g_hasWlanInterface) return failed;
    DWORD flags;
    std::wstring xml = ReadProfile(profile, &flags);
    std::wstring from = on ? kManualMode : kAutoMode;
    size_t mode = xml.find(from);
    if (mode == std::wstring::npos) return xml.empty() ? failed : L"";
    xml.replace(mode, from.size(), on ? kAutoMode : kManualMode);
    // Only applies when connecting automatically.
    std::wstring autoSwitch = L"<autoSwitch>true<";
    size_t found = on ? std::wstring::npos : xml.find(autoSwitch);
    if (found != std::wstring::npos) xml.replace(found, autoSwitch.size(), L"<autoSwitch>false<");
    WLAN_REASON_CODE reason = WLAN_REASON_CODE_SUCCESS;
    DWORD result = WlanSetProfile(g_wlan, &g_wlanInterface, flags & WLAN_PROFILE_USER, xml.c_str(),
                                  nullptr, TRUE, nullptr, &reason);
    if (result == ERROR_SUCCESS) return {};
    Wh_Log(L"WirelessQuickSettings: changing a profile failed, error %lu, reason %lu", result, reason);
    return failed;
}

// Stops connecting and goes back to the network that was connected before.
// Forgets the network if it was only just saved.
void CancelNetwork(const Task& task) {
    if (!g_wlan || !g_hasWlanInterface) return;
    DWORD result = ERROR_NOT_FOUND;
    if (!task.previousProfile.empty()) {
        WLAN_CONNECTION_PARAMETERS parameters{};
        parameters.wlanConnectionMode = wlan_connection_mode_profile;
        parameters.strProfile = task.previousProfile.c_str();
        parameters.dot11BssType = dot11_BSS_type_infrastructure;
        result = WlanConnect(g_wlan, &g_wlanInterface, &parameters, nullptr);
    }
    if (result != ERROR_SUCCESS) result = WlanDisconnect(g_wlan, &g_wlanInterface, nullptr);
    if (result != ERROR_SUCCESS) {
        Wh_Log(L"WirelessQuickSettings: canceling failed, error %lu", result);
    }
    if (g_createdProfile == (task.network.ssid.empty() ? HexBytes(task.network.ssidBytes)
                                                       : task.network.ssid)) {
        DeleteCreatedProfile();
    }
}

void ProcessOutcomes() {
    AcquireSRWLockExclusive(&g_outcomeLock);
    std::vector<ConnectionOutcome> outcomes = std::move(g_outcomes);
    g_outcomes.clear();
    ReleaseSRWLockExclusive(&g_outcomeLock);
    for (const auto& outcome : outcomes) {
        bool created = !g_createdProfile.empty() && outcome.profile == g_createdProfile;
        if (outcome.succeeded) {
            if (created) g_createdProfile.clear(); // Keep it: the key was right.
            continue;
        }
        if (created) DeleteCreatedProfile();
        PostResult(NetworkKey(outcome.ssid), created
            ? L"Couldn't connect. Check the security key."
            : L"Couldn't connect to this network.", true);
    }
}

std::wstring SetRadio(bool wifi, bool on) {
    RefreshRadios(true);
    auto& radio = wifi ? g_wifiRadio : g_bluetoothRadio;
    if (radio) {
        try {
            auto status = radio->SetStateAsync(on ? radios::RadioState::On
                                                  : radios::RadioState::Off).get();
            if (status == radios::RadioAccessStatus::Allowed) return {};
            Wh_Log(L"WirelessQuickSettings: radio change refused, status %d", static_cast<int>(status));
        } catch (winrt::hresult_error const& error) {
            Wh_Log(L"WirelessQuickSettings: radio change failed: 0x%08X",
                   static_cast<unsigned>(error.code()));
        } catch (...) {
        }
    }
    if (wifi && g_wlan && g_hasWlanInterface && SetWlanRadio(on)) return {};
    return on ? L"Couldn't turn on" : L"Couldn't turn off";
}

// Asks the Bluetooth audio driver behind each of the device's audio endpoints
// to connect or disconnect. Windows has no public API that does this for
// other kinds of devices.
std::wstring SendAudioCommand(const PairedDevice& device, bool connect) {
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
                                __uuidof(IMMDeviceEnumerator),
                                reinterpret_cast<void**>(&enumerator))) || !enumerator) {
        return L"Windows audio isn't available.";
    }
    std::vector<std::wstring> filters;
    IMMDeviceCollection* endpoints = nullptr;
    UINT count = 0;
    if (SUCCEEDED(enumerator->EnumAudioEndpoints(eAll, DEVICE_STATE_ACTIVE | DEVICE_STATE_UNPLUGGED,
                                                 &endpoints)) && endpoints) {
        endpoints->GetCount(&count);
    }
    for (UINT i = 0; i < count; ++i) {
        IMMDevice* endpoint = nullptr;
        if (FAILED(endpoints->Item(i, &endpoint)) || !endpoint) continue;
        bool match = false;
        IPropertyStore* store = nullptr;
        if (SUCCEEDED(endpoint->OpenPropertyStore(STGM_READ, &store)) && store) {
            PROPVARIANT value;
            PropVariantInit(&value);
            match = SUCCEEDED(store->GetValue(kDeviceContainerId, &value)) &&
                    value.vt == VT_CLSID && value.puuid &&
                    IsEqualGUID(*value.puuid, device.container);
            PropVariantClear(&value);
            store->Release();
        }
        IDeviceTopology* topology = nullptr;
        if (match && SUCCEEDED(endpoint->Activate(__uuidof(IDeviceTopology), CLSCTX_INPROC_SERVER,
                                                  nullptr, reinterpret_cast<void**>(&topology))) &&
            topology) {
            IConnector* connector = nullptr;
            LPWSTR filter = nullptr;
            if (SUCCEEDED(topology->GetConnector(0, &connector)) && connector &&
                SUCCEEDED(connector->GetDeviceIdConnectedTo(&filter)) && filter) {
                if (std::find(filters.begin(), filters.end(), filter) == filters.end()) {
                    filters.push_back(filter);
                }
                CoTaskMemFree(filter);
            }
            if (connector) connector->Release();
            topology->Release();
        }
        endpoint->Release();
    }
    if (endpoints) endpoints->Release();

    bool sent = false;
    for (const auto& id : filters) {
        IMMDevice* filter = nullptr;
        IKsControl* control = nullptr;
        if (SUCCEEDED(enumerator->GetDevice(id.c_str(), &filter)) && filter &&
            SUCCEEDED(filter->Activate(__uuidof(IKsControl), CLSCTX_INPROC_SERVER, nullptr,
                                       reinterpret_cast<void**>(&control))) && control) {
            KSPROPERTY property{};
            property.Set = kBluetoothAudioProperties;
            property.Id = connect ? kOneshotReconnect : kOneshotDisconnect;
            property.Flags = KSPROPERTY_TYPE_GET;
            ULONG returned = 0;
            HRESULT result = control->KsProperty(&property, sizeof(property), nullptr, 0, &returned);
            // A device has several filters, and only those of the Bluetooth
            // audio driver support the property.
            if (SUCCEEDED(result)) {
                sent = true;
            } else {
                Wh_Log(L"WirelessQuickSettings: Bluetooth audio command failed: 0x%08lX",
                       static_cast<unsigned long>(result));
            }
        }
        if (control) control->Release();
        if (filter) filter->Release();
    }
    enumerator->Release();
    if (sent) return {};
    return connect ? L"Couldn't connect. Try Bluetooth settings."
                   : L"Couldn't disconnect. Try Bluetooth settings.";
}

// Unpairs the device, as Remove device in Bluetooth settings does.
std::wstring RemovePairedDevice(const PairedDevice& device) {
    try {
        auto info = enumeration::DeviceInformation::CreateFromIdAsync(
            device.id, {}, enumeration::DeviceInformationKind::AssociationEndpoint).get();
        auto status = info.Pairing().UnpairAsync().get().Status();
        if (status == enumeration::DeviceUnpairingResultStatus::Unpaired ||
            status == enumeration::DeviceUnpairingResultStatus::AlreadyUnpaired) {
            return {};
        }
        Wh_Log(L"WirelessQuickSettings: unpairing failed, status %d", static_cast<int>(status));
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"WirelessQuickSettings: unpairing failed: 0x%08X", static_cast<unsigned>(error.code()));
    } catch (...) {
    }
    return L"Couldn't remove this device.";
}

// ---------------------------------------------------------------------------
// Nearby devices and pairing.

// What the watchers found, by association endpoint ID. Their handlers run on
// thread pool threads.
struct NearbyEntry {
    enumeration::DeviceInformation info{nullptr};
    ULONGLONG lastSeen = 0;
    ULONGLONG goneSince = 0; // Low energy devices drop out and come back.
};

struct NearbySearch {
    enumeration::DeviceWatcher watcher{nullptr};
    enumeration::DeviceWatcher::Added_revoker added;
    enumeration::DeviceWatcher::Updated_revoker updated;
    enumeration::DeviceWatcher::Removed_revoker removed;
    enumeration::DeviceWatcher::EnumerationCompleted_revoker completed;
};

constexpr PCWSTR kNearbyProperties[] = {
    L"System.Devices.Aep.Bluetooth.Cod.Major",
    L"System.Devices.Aep.Bluetooth.Cod.Minor",
    L"System.Devices.Aep.Bluetooth.Le.Appearance.Category",
    L"System.Devices.Aep.Bluetooth.Le.Appearance.Subcategory",
};
// Windows reports a device as removed seconds after its last answer, even if
// it is still there. The next search, 50 seconds later, finds it again.
constexpr ULONGLONG NEARBY_GRACE = 60000;
constexpr ULONGLONG NEARBY_LOW_ENERGY_FIRST = 15000;
constexpr ULONGLONG NEARBY_CLASSIC_LINGER = 5000; // A name can arrive a little later.
constexpr ULONGLONG NEARBY_CLASSIC_ASKING = 14000; // How long classic devices are asked.
constexpr ULONGLONG NEARBY_PAIR_WAIT = 40000;
constexpr PCWSTR kNearbyAddressType = L"System.Devices.Aep.Bluetooth.Le.AddressType";

SRWLOCK g_nearbyLock = SRWLOCK_INIT;
[[clang::no_destroy]] std::unordered_map<std::wstring, NearbyEntry> g_nearbyFound;
std::atomic<bool> g_searchWanted;   // The Bluetooth list is open. Set by the UI.
std::atomic<bool> g_searchRefresh;  // The refresh button asked for a new search.
std::atomic<bool> g_searchOnce;     // Only search once per refresh.
std::atomic<bool> g_searchClassicNow;        // A pairing is waiting for the classic search.
std::atomic<ULONGLONG> g_searchClassicStart; // When the current classic search began.
std::atomic<int> g_searchPass;      // Handlers of an older pass do nothing.
std::atomic<ULONGLONG> g_searchClassicDone;  // When it finished asking.
// Used only by the worker.
[[clang::no_destroy]] std::vector<NearbySearch> g_searches;
ULONGLONG g_searchStart;
ULONGLONG g_searchFailedAt;
ULONGLONG g_searchBegan;
int g_searchLooks; // Rounds since the search began.
std::atomic<bool> g_searchIdle; // Searched once and stopped. Its results stay.

// The device's address: an association endpoint ID ends in the adapter's
// address, a dash, and the device's.
std::wstring EndpointAddress(const std::wstring& id) {
    size_t dash = id.rfind(L'-');
    return dash == std::wstring::npos ? id : id.substr(dash + 1);
}

// A device without a name can have its address as its name.
bool LooksLikeAddress(const std::wstring& name) {
    int digits = 0;
    for (wchar_t c : name) {
        if (iswxdigit(c)) {
            ++digits;
        } else if (c != L':' && c != L'-' && c != L' ') {
            return false;
        }
    }
    return digits >= 12;
}

void StopNearbySearch(bool forget) {
    ++g_searchPass;
    for (auto& search : g_searches) {
        search.added.revoke();
        search.updated.revoke();
        search.removed.revoke();
        search.completed.revoke();
        try {
            auto status = search.watcher.Status();
            if (status == enumeration::DeviceWatcherStatus::Started ||
                status == enumeration::DeviceWatcherStatus::EnumerationCompleted) {
                search.watcher.Stop();
            }
        } catch (...) {
        }
    }
    g_searches.clear();
    if (forget) {
        AcquireSRWLockExclusive(&g_nearbyLock);
        g_nearbyFound.clear();
        ReleaseSRWLockExclusive(&g_nearbyLock);
    }
}

void ForgetNearbyNotSeenSince(ULONGLONG time) {
    AcquireSRWLockExclusive(&g_nearbyLock);
    for (auto it = g_nearbyFound.begin(); it != g_nearbyFound.end();) {
        it = it->second.lastSeen < time ? g_nearbyFound.erase(it) : std::next(it);
    }
    ReleaseSRWLockExclusive(&g_nearbyLock);
}

void AddNearbyWatcher(bool lowEnergy) {
    int pass = g_searchPass.load();
    try {
        auto properties = winrt::single_threaded_vector<winrt::hstring>();
        for (PCWSTR name : kNearbyProperties) properties.Append(name);
        properties.Append(kNearbyAddressType);
        NearbySearch search;
        search.watcher = enumeration::DeviceInformation::CreateWatcher(
            lowEnergy ? bluetooth::BluetoothLEDevice::GetDeviceSelectorFromPairingState(false)
                      : bluetooth::BluetoothDevice::GetDeviceSelectorFromPairingState(false),
            properties, enumeration::DeviceInformationKind::AssociationEndpoint);
        search.added = search.watcher.Added(winrt::auto_revoke,
            [pass](auto&&, enumeration::DeviceInformation const& info) {
                if (pass != g_searchPass.load()) return;
                AcquireSRWLockExclusive(&g_nearbyLock);
                NearbyEntry& entry = g_nearbyFound[std::wstring(info.Id())];
                entry.info = info;
                entry.lastSeen = GetTickCount64();
                entry.goneSince = 0;
                ReleaseSRWLockExclusive(&g_nearbyLock);
                WakeWorker(false);
            });
        search.updated = search.watcher.Updated(winrt::auto_revoke,
            [pass](auto&&, enumeration::DeviceInformationUpdate const& update) {
                if (pass != g_searchPass.load()) return;
                // Most updates are only a new signal strength.
                auto changes = update.Properties();
                bool shown = changes.HasKey(L"System.ItemNameDisplay") ||
                             changes.HasKey(L"System.Devices.Aep.CanPair") ||
                             changes.HasKey(L"System.Devices.Aep.IsPaired");
                AcquireSRWLockExclusive(&g_nearbyLock);
                auto found = g_nearbyFound.find(std::wstring(update.Id()));
                if (found != g_nearbyFound.end()) {
                    found->second.info.Update(update);
                    found->second.lastSeen = GetTickCount64();
                }
                ReleaseSRWLockExclusive(&g_nearbyLock);
                if (shown) WakeWorker(false);
            });
        search.removed = search.watcher.Removed(winrt::auto_revoke,
            [pass](auto&&, enumeration::DeviceInformationUpdate const& update) {
                if (pass != g_searchPass.load()) return;
                AcquireSRWLockExclusive(&g_nearbyLock);
                auto found = g_nearbyFound.find(std::wstring(update.Id()));
                if (found != g_nearbyFound.end() && !found->second.goneSince) {
                    found->second.goneSince = GetTickCount64();
                }
                ReleaseSRWLockExclusive(&g_nearbyLock);
            });
        // The classic watcher starts last, so it decides when the round ends.
        if (!lowEnergy) {
            search.completed = search.watcher.EnumerationCompleted(winrt::auto_revoke,
                [pass](auto&&, auto&&) {
                    if (pass == g_searchPass.load()) g_searchClassicDone.store(GetTickCount64());
                });
        }
        search.watcher.Start();
        g_searches.push_back(std::move(search));
        if (!lowEnergy) g_searchClassicStart.store(GetTickCount64());
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"WirelessQuickSettings: looking for Bluetooth devices failed: 0x%08X",
               static_cast<unsigned>(error.code()));
        StopNearbySearch(false);
        g_searchFailedAt = GetTickCount64();
    } catch (...) {
        StopNearbySearch(false);
        g_searchFailedAt = GetTickCount64();
    }
}

// While Bluetooth asks classic devices to answer, it hears almost nothing from
// low energy ones, so each round listens for low energy devices alone first.
// It then asks for 30 seconds, repeating the request because devices often
// miss one. Devices not seen in the last round are removed.
void StartNearbySearch() {
    StopNearbySearch(false);
    ForgetNearbyNotSeenSince(g_searchStart);
    g_searchStart = GetTickCount64();
    g_searchClassicDone.store(0);
    g_searchClassicStart.store(0);
    g_searchClassicNow.store(false);
    AddNearbyWatcher(true);
}

// Searches in rounds while the Bluetooth list is open, as Windows does.
void ManageNearbySearch(bool radioOn) {
    bool fresh = g_searchRefresh.exchange(false);
    ULONGLONG now = GetTickCount64();
    ULONGLONG classicDone = g_searchClassicDone.load();
    bool again = classicDone && now - classicDone >= NEARBY_CLASSIC_LINGER;
    if (!g_searchWanted.load() || !radioOn) {
        if (!g_searches.empty() || g_searchIdle) StopNearbySearch(true);
        g_searchIdle = false;
        return;
    }
    if (fresh) {
        g_searchIdle = false;
    } else if (g_searchIdle) {
        return;
    }
    if (g_searches.empty() && !fresh && g_searchFailedAt &&
        GetTickCount64() - g_searchFailedAt < 30000) {
        return;
    }
    bool listened = now - g_searchStart >= NEARBY_LOW_ENERGY_FIRST;
    if (g_searches.empty() || fresh) {
        g_searchBegan = now;
        g_searchLooks = 1;
        StartNearbySearch();
    } else if (again) {
        ++g_searchLooks;
        StartNearbySearch();
    } else if (g_searchOnce.load() && g_searchLooks >= 2 && listened &&
               !g_searchClassicStart.load()) {
        // A single search listens, asks and listens again, which takes about a
        // minute.
        StopNearbySearch(false);
        ForgetNearbyNotSeenSince(g_searchBegan);
        g_searchIdle = true;
    } else if (g_searches.size() == 1 && (g_searchClassicNow.load() || listened)) {
        AddNearbyWatcher(false);
    }
}

void ReadNearby(ConnectivityState& state) {
    struct Found {
        std::wstring id, name;
        bool lowEnergy;
        PCWSTR glyph;
    };
    std::vector<Found> found;
    ULONGLONG now = GetTickCount64();
    AcquireSRWLockExclusive(&g_nearbyLock);
    for (auto it = g_nearbyFound.begin(); it != g_nearbyFound.end();) {
        // A search started with the refresh button keeps its results until the
        // next one.
        if (!g_searchOnce.load() && it->second.goneSince &&
            now - it->second.goneSince > NEARBY_GRACE) {
            it = g_nearbyFound.erase(it);
            continue;
        }
        try {
            const auto& info = it->second.info;
            auto pairing = info.Pairing();
            if (pairing.CanPair() && !pairing.IsPaired()) {
                auto values = info.Properties();
                int numbers[4];
                for (int i = 0; i < 4; ++i) {
                    numbers[i] = static_cast<int>(
                        ReadNumber(values.TryLookup(kNearbyProperties[i])).value_or(0));
                }
                found.push_back({it->first, std::wstring(info.Name()),
                                 it->first.rfind(L"BluetoothLE#", 0) == 0,
                                 DeviceGlyph(numbers[0], numbers[1], numbers[2], numbers[3])});
            }
        } catch (...) {
        }
        ++it;
    }
    ReleaseSRWLockExclusive(&g_nearbyLock);

    std::vector<std::wstring> pairedAddresses;
    for (const auto& device : state.devices) pairedAddresses.push_back(EndpointAddress(device.id));
    // A device with both classic and low energy Bluetooth shows up twice,
    // often with a name on only one of them. Show it once, and pair it over
    // classic Bluetooth, which also pairs the low energy side.
    for (const auto& item : found) {
        std::wstring address = EndpointAddress(item.id);
        if (std::find(pairedAddresses.begin(), pairedAddresses.end(), address) !=
            pairedAddresses.end()) {
            continue;
        }
        std::wstring key = L"n:" + address;
        auto twin = std::find_if(state.nearby.begin(), state.nearby.end(),
            [&](const PairedDevice& other) { return other.key == key; });
        if (twin == state.nearby.end()) {
            PairedDevice device;
            device.key = key;
            device.id = item.id;
            device.name = item.name;
            device.glyph = item.glyph;
            device.nearby = true;
            state.nearby.push_back(std::move(device));
            continue;
        }
        if (twin->name.empty()) twin->name = item.name;
        if (wcscmp(twin->glyph, L"\uE702") == 0) twin->glyph = item.glyph;
        if (!item.lowEnergy) twin->id = item.id;
    }
    // The low energy side of a device paired over classic Bluetooth often has
    // the same name, or the same name after "LE_".
    state.nearby.erase(std::remove_if(state.nearby.begin(), state.nearby.end(),
        [&](const PairedDevice& device) {
            if (device.name.empty() || LooksLikeAddress(device.name)) return true;
            return std::any_of(state.devices.begin(), state.devices.end(),
                [&](const PairedDevice& paired) {
                    return device.name == paired.name || device.name == L"LE_" + paired.name;
                });
        }), state.nearby.end());
    std::sort(state.nearby.begin(), state.nearby.end(),
        [](const PairedDevice& a, const PairedDevice& b) {
            return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
        });
}

// What a device asks while it pairs, shown in its row. Guarded by
// g_sharedLock.
struct PairingPrompt {
    std::wstring key;
    enumeration::DevicePairingKinds kind = enumeration::DevicePairingKinds::None;
    std::wstring pin;
};

[[clang::no_destroy]] PairingPrompt g_sharedPrompt;
[[clang::no_destroy]] std::wstring g_promptPin; // The PIN typed in, under g_sharedLock.
HANDLE g_promptAnswered;
std::atomic<int> g_promptAnswer; // 1: go ahead, 2: don't.
std::atomic<bool> g_pairCancel;
std::atomic<bool> g_pairing;

void PostPrompt(PairingPrompt prompt) {
    AcquireSRWLockExclusive(&g_sharedLock);
    g_sharedPrompt = std::move(prompt);
    ReleaseSRWLockExclusive(&g_sharedLock);
    HWND window = g_hWnd.load();
    if (window && !g_statePosted.exchange(true)) {
        PostMessageW(window, WM_APP_STATE_CHANGED, 0, 0);
    }
}

// Runs on a thread pool thread and waits there for an answer from the row.
void AnswerPairing(const std::wstring& key,
                   enumeration::DevicePairingRequestedEventArgs const& args) {
    using enumeration::DevicePairingKinds;
    DevicePairingKinds kind = args.PairingKind();
    // Clicking Pair already confirmed it.
    if (kind == DevicePairingKinds::ConfirmOnly) {
        args.Accept();
        return;
    }
    g_promptAnswer.store(0);
    if (g_promptAnswered) ResetEvent(g_promptAnswered);
    PostPrompt({key, kind, std::wstring(args.Pin())});
    // The device checks the PIN typed on it.
    if (kind == DevicePairingKinds::DisplayPin) {
        args.Accept();
        return;
    }
    while (g_promptAnswered && WaitForSingleObject(g_promptAnswered, 200) == WAIT_TIMEOUT) {
        if (g_pairCancel.load() || g_workerStop.load()) return;
    }
    if (g_promptAnswer.load() != 1) return;
    PostPrompt({key});
    if (kind == DevicePairingKinds::ProvidePin) {
        AcquireSRWLockShared(&g_sharedLock);
        std::wstring pin = g_promptPin;
        ReleaseSRWLockShared(&g_sharedLock);
        args.Accept(pin);
    } else {
        args.Accept();
    }
}

struct PairRequest {
    std::wstring id;
    std::wstring key;
};

// Returns an error message if it failed without being canceled.
std::wstring PairWithDevice(const PairRequest& request, bool* paired) {
    using enumeration::DevicePairingKinds;
    using enumeration::DevicePairingResultStatus;
    *paired = false;
    try {
        auto info = enumeration::DeviceInformation::CreateFromIdAsync(
            request.id, {}, enumeration::DeviceInformationKind::AssociationEndpoint).get();
        auto custom = info.Pairing().Custom();
        std::wstring key = request.key;
        auto requested = custom.PairingRequested(winrt::auto_revoke,
            [key](auto&&, enumeration::DevicePairingRequestedEventArgs const& args) {
                try {
                    AnswerPairing(key, args);
                } catch (...) {
                    Wh_Log(L"WirelessQuickSettings: answering a pairing request failed");
                }
            });
        auto operation = custom.PairAsync(
            DevicePairingKinds::ConfirmOnly | DevicePairingKinds::DisplayPin |
                DevicePairingKinds::ProvidePin | DevicePairingKinds::ConfirmPinMatch,
            enumeration::DevicePairingProtectionLevel::Default);
        // An operation accepts only one completion handler and wait_for sets
        // one per call, so it can't be called in a loop.
        auto done = std::make_shared<winrt::handle>(CreateEventW(nullptr, TRUE, FALSE, nullptr));
        if (!*done) return L"Couldn't pair.";
        operation.Completed([done](auto&&, auto&&) { SetEvent(done->get()); });
        bool canceled = false;
        while (WaitForSingleObject(done->get(), 200) == WAIT_TIMEOUT) {
            if (!canceled && (g_pairCancel.load() || g_workerStop.load())) {
                operation.Cancel();
                canceled = true;
            }
        }
        bool declined = canceled || g_pairCancel.load() || g_promptAnswer.load() == 2;
        if (operation.Status() != foundation::AsyncStatus::Completed) {
            return declined ? std::wstring() : L"Couldn't pair. Make sure it's in pairing mode.";
        }
        DevicePairingResultStatus status = operation.GetResults().Status();
        if (status == DevicePairingResultStatus::Paired ||
            status == DevicePairingResultStatus::AlreadyPaired) {
            *paired = true;
            return {};
        }
        Wh_Log(L"WirelessQuickSettings: pairing failed, status %d", static_cast<int>(status));
        if (declined) return {};
        switch (status) {
            case DevicePairingResultStatus::AuthenticationFailure:
            case DevicePairingResultStatus::AuthenticationTimeout:
                return L"Couldn't pair. Check the PIN and try again.";
            case DevicePairingResultStatus::RequiredHandlerNotRegistered:
                return L"Pair this device from Bluetooth settings.";
            default:
                return L"Couldn't pair. Make sure it's in pairing mode.";
        }
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"WirelessQuickSettings: pairing failed: 0x%08X", static_cast<unsigned>(error.code()));
    } catch (...) {
    }
    return L"Couldn't pair. Make sure it's in pairing mode.";
}

// A device with classic and low energy Bluetooth is paired over classic, which
// also pairs low energy. A speaker paired over low energy alone has no sound.
// The classic side only shows up once Bluetooth has asked classic devices to
// answer, so wait for that. A device with a random address has no classic
// side. Returns false if the pairing was canceled.
bool WaitForClassicSide(PairRequest& request) {
    if (request.id.rfind(L"BluetoothLE#", 0) != 0) return true;
    std::wstring address = EndpointAddress(request.id);
    ULONGLONG began = GetTickCount64();
    while (GetTickCount64() - began < NEARBY_PAIR_WAIT) {
        if (g_pairCancel.load() || g_workerStop.load() || !g_searchWanted.load()) return false;
        std::wstring classic;
        bool randomAddress = false;
        AcquireSRWLockShared(&g_nearbyLock);
        for (const auto& [id, entry] : g_nearbyFound) {
            if (EndpointAddress(id) != address) continue;
            try {
                if (id.rfind(L"Bluetooth#", 0) == 0) {
                    if (entry.info.Pairing().CanPair()) classic = id;
                } else if (id == request.id) {
                    auto type = entry.info.Properties().TryLookup(kNearbyAddressType);
                    randomAddress = ReadNumber(type).value_or(0) == 1;
                }
            } catch (...) {
            }
        }
        ReleaseSRWLockShared(&g_nearbyLock);
        if (!classic.empty()) request.id = classic;
        if (!classic.empty() || randomAddress) return true;
        ULONGLONG asking = g_searchClassicStart.load();
        if (asking && GetTickCount64() - asking >= NEARBY_CLASSIC_ASKING) return true;
        if (g_searchIdle.load()) return true; // The search has already asked and stopped.
        if (!asking && !g_searchClassicNow.exchange(true)) WakeWorker(false);
        Sleep(200);
    }
    return true;
}

// Pairing can wait a while for a PIN, so it has its own thread and the lists
// keep updating.
DWORD WINAPI PairThread(LPVOID parameter) {
    std::unique_ptr<PairRequest> request(static_cast<PairRequest*>(parameter));
    std::wstring message = L"Couldn't pair.";
    bool paired = false;
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        message = WaitForClassicSide(*request) ? PairWithDevice(*request, &paired)
                                               : std::wstring();
        winrt::uninit_apartment();
    } catch (...) {
        Wh_Log(L"WirelessQuickSettings: pairing thread COM initialization failed");
    }
    PostPrompt({});
    if (paired) {
        // From now on it shows with the paired devices.
        std::wstring address = EndpointAddress(request->id);
        AcquireSRWLockExclusive(&g_nearbyLock);
        for (auto it = g_nearbyFound.begin(); it != g_nearbyFound.end();) {
            it = EndpointAddress(it->first) == address ? g_nearbyFound.erase(it) : std::next(it);
        }
        ReleaseSRWLockExclusive(&g_nearbyLock);
    } else if (!message.empty()) {
        PostResult(request->key, message, true);
    }
    g_pairing.store(false);
    WakeWorker(true);
    return 0;
}

void RunTask(const Task& task) {
    std::wstring message;
    std::wstring key;
    switch (task.kind) {
        case TaskKind::SetWifi:
            key = L"radio:wifi";
            message = SetRadio(true, task.on);
            break;
        case TaskKind::SetBluetooth:
            key = L"radio:bluetooth";
            message = SetRadio(false, task.on);
            break;
        case TaskKind::SetAirplaneMode:
            key = L"radio:airplane";
            message = SetAirplaneMode(task.on);
            break;
        case TaskKind::SetHotspot:
            SetHotspot(task.on);
            return;
        case TaskKind::Scan:
            g_scanAlone.store(!g_scanWanted.load());
            if (g_wlan && g_hasWlanInterface) WlanScan(g_wlan, &g_wlanInterface, nullptr, nullptr, nullptr);
            g_scanRequested = GetTickCount64();
            return;
        case TaskKind::ConnectNetwork:
            key = task.network.key;
            message = ConnectNetwork(task);
            break;
        case TaskKind::CancelNetwork:
            CancelNetwork(task);
            return;
        case TaskKind::DisconnectNetwork:
            key = task.network.key;
            if (!g_wlan || !g_hasWlanInterface ||
                WlanDisconnect(g_wlan, &g_wlanInterface, nullptr) != ERROR_SUCCESS) {
                message = L"Couldn't disconnect.";
            }
            break;
        case TaskKind::ForgetNetwork:
            key = task.network.key;
            if (!g_wlan || !g_hasWlanInterface || task.network.profile.empty() ||
                WlanDeleteProfile(g_wlan, &g_wlanInterface, task.network.profile.c_str(),
                                  nullptr) != ERROR_SUCCESS) {
                message = L"Couldn't forget this network.";
            }
            break;
        case TaskKind::SetAutoConnect:
            key = task.network.key;
            message = SetAutoConnect(task.network.profile, task.autoConnect);
            break;
        case TaskKind::ConnectDevice:
        case TaskKind::DisconnectDevice:
            key = task.device.key;
            message = SendAudioCommand(task.device, task.kind == TaskKind::ConnectDevice);
            break;
        case TaskKind::RemoveDevice:
            key = task.device.key;
            message = RemovePairedDevice(task.device);
            break;
        case TaskKind::PairDevice: {
            key = task.device.key;
            // A canceled pairing can take a moment to end.
            for (int i = 0; i < 100 && g_pairCancel.load() && g_pairing.load(); ++i) Sleep(100);
            if (g_pairing.exchange(true)) {
                message = L"Finish pairing the other device first.";
                break;
            }
            g_pairCancel.store(false);
            g_promptAnswer.store(0);
            auto* request = new PairRequest{task.device.id, task.device.key};
            HANDLE thread = CreateThread(nullptr, 0, PairThread, request, 0, nullptr);
            if (thread) {
                CloseHandle(thread);
            } else {
                delete request;
                g_pairing.store(false);
                message = L"Couldn't pair.";
            }
            break;
        }
    }
    // The row's action may have been canceled in the meantime.
    if (!message.empty()) {
        PostResult(key, message, task.kind != TaskKind::ForgetNetwork &&
                                 task.kind != TaskKind::SetAutoConnect);
    }
}

void PublishState(bool devices) {
    ConnectivityState state;
    state.loaded = true;
    ReadWifi(state);
    RefreshRadios(false);
    state.wifi = g_hasWlanInterface
        ? (g_wifiRadio ? StatusOfRadio(g_wifiRadio) : WlanRadioStatus())
        : RadioStatus::Missing;
    state.bluetooth = StatusOfRadio(g_bluetoothRadio);
    ManageNearbySearch(state.bluetooth == RadioStatus::On);
    if (state.wifi != RadioStatus::On) {
        state.networks.clear();
        state.wifiNetwork.clear();
        state.wifiConnecting = false;
    }
    state.otherConnection = ReadOtherConnection();
    if (g_hasWlanInterface) state.wifiAdapter = g_wlanInterface;
    state.airplaneMode = ReadAirplaneMode();
    static bool devicesRead = false;
    if (devices || !devicesRead) {
        devicesRead = true;
        if (state.bluetooth == RadioStatus::Missing) {
            g_lastDevices.clear();
        } else {
            ReadDevices(g_lastDevices);
        }
    }
    state.devices = g_lastDevices;
    if (state.bluetooth != RadioStatus::On) {
        for (auto& device : state.devices) device.connected = false;
    }
    if (!g_searches.empty() || g_searchIdle) {
        ReadNearby(state);
        state.searching = !g_searchIdle && (g_searchOnce.load() ||
                          (g_searchLooks == 1 && !g_searchClassicDone.load()));
    }

    AcquireSRWLockExclusive(&g_sharedLock);
    g_sharedState = std::move(state);
    ReleaseSRWLockExclusive(&g_sharedLock);
    HWND window = g_hWnd.load();
    if (window && !g_statePosted.exchange(true)) {
        PostMessageW(window, WM_APP_STATE_CHANGED, 0, 0);
    }
}

DWORD WINAPI WorkerProc(LPVOID) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
        Wh_Log(L"WirelessQuickSettings: worker COM initialization failed");
        return 1;
    }
    OpenWlan();
    ULONGLONG lastDevices = 0;
    ULONGLONG started = GetTickCount64();
    while (!g_workerStop.load()) {
        bool visible = g_flyoutVisible.load();
        // WLAN AutoConfig may not be ready soon after startup.
        bool starting = !g_wlan && GetTickCount64() - started < 120000;
        DWORD wait = WaitForSingleObject(g_workerWake, visible ? 2000 : starting ? 3000 : 30000);
        if (g_workerStop.load()) break;
        // Notifications come in bursts. Let a burst finish, then refresh once.
        if (wait == WAIT_OBJECT_0) Sleep(60);

        for (;;) {
            AcquireSRWLockExclusive(&g_sharedLock);
            std::optional<Task> task;
            if (!g_tasks.empty()) {
                task = std::move(g_tasks.front());
                g_tasks.pop_front();
            }
            ReleaseSRWLockExclusive(&g_sharedLock);
            if (!task) break;
            RunTask(*task);
            if (g_workerStop.load()) break;
        }
        ProcessOutcomes();

        ULONGLONG now = GetTickCount64();
        // Like the Windows network list, keep scanning while the list shows.
        if (g_scanWanted.load() && g_wlan && g_hasWlanInterface &&
            now - g_scanRequested >= 10000) {
            WlanScan(g_wlan, &g_wlanInterface, nullptr, nullptr, nullptr);
            g_scanRequested = now;
        }
        bool devices = g_refreshDevices.exchange(false) || wait == WAIT_TIMEOUT ||
                       now - lastDevices > (visible ? 2000 : 30000);
        if (devices) lastDevices = now;
        PublishState(devices);
    }
    StopNearbySearch(true);
    DeleteCreatedProfile();
    CloseWlan();
    ReleaseRadios();
    g_hotspotChange = nullptr;
    winrt::uninit_apartment();
    return 0;
}

void StartWorker() {
    g_workerStop.store(false);
    g_workerWake = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    if (!g_workerWake) return;
    // Never closed, because a pairing thread can outlive the worker.
    if (!g_promptAnswered) g_promptAnswered = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_workerThread = CreateThread(nullptr, 0, WorkerProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"WirelessQuickSettings: worker thread failed, error %lu", GetLastError());
    }
}

void StopWorker() {
    g_workerStop.store(true);
    if (g_workerWake) SetEvent(g_workerWake);
    if (g_workerThread) {
        // A radio or Bluetooth call can take a while. The tool process exits
        // right after this, so do not wait forever.
        if (WaitForSingleObject(g_workerThread, 4000) == WAIT_OBJECT_0) {
            CloseHandle(g_workerThread);
        } else {
            Wh_Log(L"WirelessQuickSettings: worker did not stop in time");
        }
        g_workerThread = nullptr;
    }
    if (g_workerWake) {
        CloseHandle(g_workerWake);
        g_workerWake = nullptr;
    }
}

// ---------------------------------------------------------------------------
// UI state.

enum class Page { Wifi, Bluetooth };

enum class Hit {
    None, Close, Toggle, Chevron, Scan, Row, Quick, Primary, Secondary, Checkbox,
    Settings, ScrollBar,
};

struct HitArea {
    Hit kind = Hit::None;
    int item = -1; // A tile (0 Wi-Fi, 1 Bluetooth), or an index into the list.
    bool operator==(const HitArea& other) const {
        return kind == other.kind && item == other.item;
    }
};

struct RowLayout {
    int item = -1;
    RECT rect{};     // The row's surface, expanded part included.
    RECT icon{}, name{}, status{};
    RECT quick{};    // The one-click Connect or Disconnect button.
    std::wstring quickText;
    bool expanded = false;
    RECT note{};     // Text left of the buttons, in the expanded part.
    RECT checkbox{}, checkboxLabel{}, edit{}, primary{}, secondary{};
    std::wstring primaryText, secondaryText;
};

struct Layout {
    int width = 0, height = 0;
    RECT title{}, close{};
    RECT tiles[2]{}, toggles[2]{}, chevrons[2]{};
    // The part that scrolls. Its height does not depend on its contents, so
    // the flyout stays the same size.
    RECT list{};
    int scrollMax = 0;
    RECT scrollTrack{}, scrollThumb{};
    RECT section{}, scan{};
    std::wstring sectionText;
    // The second heading, for networks to connect to or devices to pair with,
    // and the line under it while there are none.
    RECT available{}, availableMessage{};
    std::wstring availableText;
    bool noneAvailable = false;
    std::vector<RowLayout> rows;
    RECT message{};
    RECT footerLine{}, settings{};
};

struct PendingAction {
    std::wstring key;
    bool connect;
    ULONGLONG since;
    bool remove = false; // Unpairing a device; done once it is gone.
    std::wstring previous; // The network connected before this one.
    bool automatic = false; // Not started by the user, so a failure is not shown.
};

struct RadioBusy {
    bool active = false;
    bool target = false;
    ULONGLONG since = 0;
};

Page g_page = Page::Wifi;
int g_scrollY;      // The current scroll position.
int g_scrollTarget; // The position it is scrolling to.
float g_scrollExact;
int g_scrollDrag = -1; // Where the scroll bar's thumb is held, or -1.
[[clang::no_destroy]] std::wstring g_scrollToKey; // The row to bring into view.
int g_availableRows = 12;
[[clang::no_destroy]] std::vector<std::wstring> g_listOrder; // See ListKeys.
bool g_listHeld; // The pointer is on a row, so rows keep their places.
std::wstring g_expandedKey;
std::wstring g_entryKey;    // The row asking for a network key or a PIN.
[[clang::no_destroy]] PairingPrompt g_prompt; // The UI's copy.
bool g_searchAsked; // The refresh button was used to search for devices.
bool g_scanAsked;   // Or for networks.
bool g_autoConnect = true;  // The expanded row's "Connect automatically".
[[clang::no_destroy]] std::vector<PendingAction> g_pending;
[[clang::no_destroy]] std::unordered_map<std::wstring, std::wstring> g_rowErrors;
// When connecting to each device was canceled, by key.
[[clang::no_destroy]] std::unordered_map<std::wstring, ULONGLONG> g_canceledDevices;
// See ReconnectDevices.
int g_reconnectChecks;
[[clang::no_destroy]] std::unordered_set<std::wstring> g_reconnectDone;
RadioStatus g_lastBluetooth = RadioStatus::Missing; // The last state other than Missing.
RadioBusy g_radioBusy[2];
[[clang::no_destroy]] std::wstring g_tileErrors[2];
ULONGLONG g_tileErrorTime[2];
ULONGLONG g_scanSince;
std::wstring g_trayIconKey;
std::wstring g_trayTip;

HICON g_trayIcon;
HFONT g_titleFont;
HFONT g_bodyFont;
HFONT g_smallFont;
HFONT g_symbolFont;
HFONT g_iconFont;  // List icons.
HFONT g_badgeFont; // The lock over a network's signal icon.
HFONT g_entryFont; // The key entry box, which Windows draws.
PCWSTR g_symbolFace = L"Segoe MDL2 Assets";
ULONG_PTR g_gdiplusToken;
Gdiplus::Font* g_titleTypography;
Gdiplus::Font* g_bodyTypography;
Gdiplus::Font* g_smallTypography;

int g_dpi = 96;
HitArea g_hover;
HitArea g_pressed;
bool g_mouseTracking;
bool g_trayVersion4;
bool g_trayUsesGuid = true;
bool g_showRequestPending;
bool g_closeRequestPending;
bool g_trayPressKnown;
bool g_trayPressWasVisible;
ULONGLONG g_trayPressTime;
bool g_showingFlyout;
bool g_menuOpen;
bool g_transparencyFailed;
bool g_cornerBackdropFailed; // The blur behind larger corners; see CornerBackdrop.

HWND g_entry;
HWND g_entryEdit;
constexpr PCWSTR ENTRY_CLASS = L"WindhawkWirelessQuickSettingsEntry";

// Animation. Times are AnimationClock() values, in microseconds.
std::unordered_map<std::wstring, float> g_hoverAmounts;
bool g_motionEnabled;
float g_frameSeconds = 0.016f;
ULONGLONG g_lastPaintTime;
ULONGLONG g_openTime;
ULONGLONG g_closeTime;
bool g_openWarmup;
bool g_closeQueued;
ULONGLONG g_frameRenderTime;
ULONGLONG g_pacedSince;
RECT g_restRect{};
RECT g_slideClip{};
int g_slideTravel;
bool g_slideFromAbove;
float g_slideStart;
// Where the fade started, and how far it has come. Only the Windows 10 style fades.
float g_fadeStart = 1.0f;
float g_fadeOpacity = 1.0f;
float g_slideOffset;
int g_paintMatte = -1; // -1: opaque, 0/1: black/white alpha-recovery pass.
bool g_frameAnimating;
UINT g_paintTimerInterval;

int Scale(int value) {
    return MulDiv(value, g_dpi, 96);
}

const WifiNetwork* FindNetwork(const std::wstring& key) {
    for (const auto& network : g_state.networks) {
        if (network.key == key) return &network;
    }
    return nullptr;
}

const PairedDevice* FindDevice(const std::wstring& key) {
    for (const auto& device : g_state.devices) {
        if (device.key == key) return &device;
    }
    for (const auto& device : g_state.nearby) {
        if (device.key == key) return &device;
    }
    return nullptr;
}

bool IsNearbyKey(const std::wstring& key) {
    return key.rfind(L"n:", 0) == 0;
}

// Whether a device that is pairing is waiting for an answer in its row.
bool Asking() {
    return g_prompt.kind != enumeration::DevicePairingKinds::None;
}

// Keys of the networks or devices in the open list. Rows keep the order they
// were first shown in, so a row cannot move just as it is clicked. Connected
// ones go first, as in Windows, and devices to pair go last.
const PendingAction* FindPending(const std::wstring& key) {
    for (const auto& pending : g_pending) {
        if (pending.key == key) return &pending;
    }
    return nullptr;
}

// Automatic searching is off and the refresh button has not been used yet.
bool WaitingForRefresh() {
    return g_page == Page::Wifi ? !g_settings.scanNetworks && !g_scanAsked
                                : !g_settings.searchDevices && !g_searchAsked;
}

std::vector<std::wstring> ListKeys() {
    std::vector<std::wstring> keys, others, nearby;
    if (g_page == Page::Wifi) {
        for (const auto& network : g_state.networks) {
            if (IsHidden(g_settings.hiddenNetworks, network.ssid)) continue;
            if (network.connected) {
                keys.push_back(network.key);
            } else if (!WaitingForRefresh() || FindPending(network.key)) {
                // Scans by Windows don't count as using the refresh button.
                others.push_back(network.key);
            }
        }
    } else {
        for (const auto& device : g_state.devices) {
            if (IsHidden(g_settings.hiddenDevices, device.name)) continue;
            (device.connected ? keys : others).push_back(device.key);
        }
        for (const auto& device : g_state.nearby) {
            if (!IsHidden(g_settings.hiddenDevices, device.name)) nearby.push_back(device.key);
        }
    }
    auto listed = [](const std::vector<std::wstring>& list, const std::wstring& key) {
        return std::find(list.begin(), list.end(), key) != list.end();
    };
    for (const auto* group : {&others, &nearby}) {
        size_t start = keys.size();
        for (const auto& key : g_listOrder) {
            if (listed(*group, key)) keys.push_back(key);
        }
        // Each group is sorted by signal strength or name. A row found later
        // goes where that order puts it among the rows already shown.
        auto rank = [&](const std::wstring& key) {
            return std::find(group->begin(), group->end(), key) - group->begin();
        };
        for (const auto& key : *group) {
            if (listed(keys, key)) continue;
            auto after = std::find_if(keys.begin() + start, keys.end(),
                [&](const std::wstring& other) { return rank(other) > rank(key); });
            keys.insert(after, key);
        }
    }
    if (!g_listHeld) return keys;
    // Rows keep their places while the pointer is on one. New ones go last so
    // nothing moves.
    std::vector<std::wstring> held;
    for (const auto& key : g_listOrder) {
        if (listed(keys, key)) held.push_back(key);
    }
    for (const auto& key : keys) {
        if (!listed(held, key)) held.push_back(key);
    }
    return held;
}

void SetPending(const std::wstring& key, bool connect, bool remove = false) {
    g_rowErrors.erase(key);
    for (auto& pending : g_pending) {
        if (pending.key == key) {
            pending = {key, connect, GetTickCount64(), remove, {}};
            return;
        }
    }
    g_pending.push_back({key, connect, GetTickCount64(), remove, {}});
}

bool Connecting(const std::wstring& key) {
    const PendingAction* pending = FindPending(key);
    return pending && pending->connect;
}

bool RadioOn(int tile) {
    RadioStatus status = tile == 0 ? g_state.wifi : g_state.bluetooth;
    return status == RadioStatus::On;
}

// ---------------------------------------------------------------------------
// Window appearance.

enum class AccentState : int {
    Disabled = 0,
    BlurBehind = 3,
    AcrylicBlurBehind = 4,
};

struct AccentPolicy {
    AccentState state;
    DWORD flags;
    DWORD gradientColor;
    DWORD animationId;
};

struct WindowCompositionAttributeData {
    int attribute;
    void* data;
    SIZE_T size;
};

bool Translucent() {
    return g_settings.backgroundOpacity < 100 && !g_transparencyFailed;
}

// Whether Windows blurs what is behind the flyout.
bool BackdropBlurred() {
    return Translucent() && g_settings.backgroundEffect != L"none";
}

// The radius of the window corners, in pixels at 100% scaling. Windows blurs
// a window's backdrop in the window's own shape, rounded by at most 8 pixels,
// so larger corners get their blur from a CornerBackdrop. Without one, the
// blur would show past them, so they stop at 8 pixels.
int WindowCornerRadius() {
    if (g_settings.cornerRadius < 0) return g_settings.windows10Style ? 0 : 8;
    return BackdropBlurred() && g_cornerBackdropFailed ? std::min(g_settings.cornerRadius, 8)
                                                       : g_settings.cornerRadius;
}

// Corner radius for the surfaces inside the window that light up: rows,
// buttons and tiles. `value` is their radius at 8-pixel window corners, as in
// Windows 11. Smaller window corners shrink them in proportion, down to
// square; larger ones round them only half as fast, so they don't turn into
// pills: 1.5 times as round at 16 pixels.
int SurfaceRadius(int value) {
    int corners = WindowCornerRadius();
    return MulDiv(Scale(value), corners <= 8 ? 2 * corners : 8 + corners, 16);
}

// Windows rounds windows by at most 8 pixels. Larger corners are drawn by the
// mod, smoothed, which needs a window with per-pixel transparency. Windows
// still rounds the window by 8 pixels, for its shadow, but the mod draws the
// border, so that it follows the corners.
bool DrawsOwnCorners() {
    return WindowCornerRadius() > 8 && g_gdiplusToken && !g_transparencyFailed;
}

// Whether the flyout is drawn with per-pixel transparency: for a translucent
// background, or for corners the mod draws.
bool LayeredFlyout() {
    return (g_settings.backgroundOpacity < 100 || DrawsOwnCorners()) && !g_transparencyFailed;
}

// Whether the mod draws the window border instead of Windows. Windows' border
// stays opaque on a see-through flyout, so it stands out from the background.
bool DrawsOwnBorder() {
    return g_settings.windowBorder && g_gdiplusToken && LayeredFlyout();
}

// Windows blurs the backdrop of a window only in the window's own shape,
// rounded by at most 8 pixels, and ignores a window region. For larger
// corners, the blur comes from a separate window just below the flyout
// instead. It holds a composition visual of the blurred backdrop, clipped to
// the flyout's corners and smoothed, which Windows draws on the GPU, as it
// does Acrylic. It lets clicks through, to whatever is behind the flyout's
// transparent corners.
bool UsesCornerBackdrop() {
    return DrawsOwnCorners() && BackdropBlurred() && !g_cornerBackdropFailed;
}

// Missing from MinGW's headers.
struct ICompositorDesktopInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(
        HWND window, BOOL topmost, void** target) = 0;
    virtual HRESULT STDMETHODCALLTYPE EnsureOnThread(DWORD threadId) = 0;
};

constexpr PCWSTR CORNER_BACKDROP_CLASS = L"WindhawkWirelessQuickSettingsBackdrop";

struct CornerBackdrop {
    HWND window = nullptr;
    winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget target{nullptr};
    winrt::Windows::UI::Composition::SpriteVisual visual{nullptr};
    winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry shape{nullptr};
    // Frosted glass: a layer of the theme's background over the blur.
    winrt::Windows::UI::Composition::SpriteVisual tint{nullptr};
    winrt::Windows::UI::Composition::CompositionColorBrush tintBrush{nullptr};
    // What it last showed, so that a frame that changes nothing costs nothing.
    RECT bounds{};
    POINT origin{};
    SIZE size{};
    float radius = -1.0f;
    float opacity = -1.0f;
    COLORREF tintColor = CLR_INVALID;
    float tintAmount = -1.0f;
};

// Allocated, and freed by the UI thread when it ends: composition objects must
// never be released by a process-exit destructor.
struct CornerBackdropHost {
    ABI::Windows::System::IDispatcherQueueController* queue = nullptr;
    winrt::Windows::UI::Composition::Compositor compositor{nullptr};
    CornerBackdrop flyout;
};
CornerBackdropHost* g_cornerBackdrop;

void HideCornerBackdrop() {
    if (g_cornerBackdrop && g_cornerBackdrop->flyout.window &&
        IsWindowVisible(g_cornerBackdrop->flyout.window)) {
        ShowWindow(g_cornerBackdrop->flyout.window, SW_HIDE);
    }
}

void DestroyCornerBackdrop(CornerBackdrop& backdrop) {
    backdrop.target = nullptr;
    backdrop.tint = nullptr;
    backdrop.tintBrush = nullptr;
    backdrop.visual = nullptr;
    backdrop.shape = nullptr;
    if (backdrop.window) DestroyWindow(backdrop.window);
    backdrop = {};
}

// Composition needs a dispatcher queue on the thread that uses it.
bool EnsureCompositor() {
    if (g_cornerBackdropFailed) return false;
    if (g_cornerBackdrop) return true;
    using CreateQueue = HRESULT(WINAPI*)(DispatcherQueueOptions,
                                          ABI::Windows::System::IDispatcherQueueController**);
    HMODULE messaging = LoadLibraryExW(L"CoreMessaging.dll", nullptr,
                                       LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto createQueue = messaging ? reinterpret_cast<CreateQueue>(
        GetProcAddress(messaging, "CreateDispatcherQueueController")) : nullptr;
    if (!createQueue) return false;
    auto host = std::make_unique<CornerBackdropHost>();
    DispatcherQueueOptions options{sizeof(options), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE};
    if (FAILED(createQueue(options, &host->queue))) return false;
    try {
        host->compositor = winrt::Windows::UI::Composition::Compositor();
    } catch (...) {
        host->queue->Release();
        return false;
    }
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = DefWindowProcW;
    windowClass.hInstance = GetModuleHandleW(nullptr);
    windowClass.lpszClassName = CORNER_BACKDROP_CLASS;
    if (!RegisterClassExW(&windowClass) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        host->compositor = nullptr;
        host->queue->Release();
        return false;
    }
    g_cornerBackdrop = host.release();
    return true;
}

bool CreateCornerBackdrop(CornerBackdrop& backdrop) {
    namespace wuc = winrt::Windows::UI::Composition;
    backdrop.window = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED |
            WS_EX_TRANSPARENT | WS_EX_NOREDIRECTIONBITMAP,
        CORNER_BACKDROP_CLASS, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!backdrop.window) return false;
    SetLayeredWindowAttributes(backdrop.window, 0, 255, LWA_ALPHA);
    // Square, without a border or a shadow of its own: the flyout has those.
    DWORD square = 1; // DWMWCP_DONOTROUND
    DwmSetWindowAttribute(backdrop.window, 33, &square, sizeof(square));
    COLORREF noBorder = 0xFFFFFFFE; // DWMWA_COLOR_NONE
    DwmSetWindowAttribute(backdrop.window, 34, &noBorder, sizeof(noBorder));
    DWMNCRENDERINGPOLICY policy = DWMNCRP_DISABLED;
    DwmSetWindowAttribute(backdrop.window, DWMWA_NCRENDERING_POLICY, &policy, sizeof(policy));
    BOOL hostBackdrop = TRUE; // DWMWA_USE_HOSTBACKDROPBRUSH
    DwmSetWindowAttribute(backdrop.window, 17, &hostBackdrop, sizeof(hostBackdrop));
    try {
        wuc::Compositor compositor = g_cornerBackdrop->compositor;
        static const GUID interopId = {0x29E691FA, 0x4567, 0x4DCA,
                                       {0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07}};
        ICompositorDesktopInterop* interop = nullptr;
        winrt::check_hresult(static_cast<IUnknown*>(winrt::get_abi(compositor))
                                 ->QueryInterface(interopId, reinterpret_cast<void**>(&interop)));
        HRESULT result = interop->CreateDesktopWindowTarget(
            backdrop.window, FALSE, winrt::put_abi(backdrop.target));
        interop->Release();
        winrt::check_hresult(result);
        backdrop.visual = compositor.CreateSpriteVisual();
        backdrop.visual.Brush(compositor.CreateHostBackdropBrush());
        backdrop.shape = compositor.CreateRoundedRectangleGeometry();
        backdrop.visual.Clip(compositor.CreateGeometricClip(backdrop.shape));
        backdrop.tintBrush = compositor.CreateColorBrush();
        backdrop.tint = compositor.CreateSpriteVisual();
        backdrop.tint.RelativeSizeAdjustment({1.0f, 1.0f});
        backdrop.tint.Brush(backdrop.tintBrush);
        backdrop.visual.Children().InsertAtTop(backdrop.tint);
        backdrop.target.Root(backdrop.visual);
    } catch (...) {
        DestroyCornerBackdrop(backdrop);
        return false;
    }
    return true;
}

void ApplyWindowFrame(HWND hWnd);
void ApplyTransparencyStyle(HWND hWnd);

// Without the blur for larger corners, the corners stop at 8 pixels, and
// Windows blurs the flyout again.
void FailCornerBackdrop(HWND flyout) {
    Wh_Log(L"WirelessQuickSettings: blur for large corners unavailable; corners stop at 8 pixels");
    g_cornerBackdropFailed = true;
    ApplyTransparencyStyle(flyout);
    ApplyWindowFrame(flyout);
    InvalidateRect(flyout, nullptr, FALSE);
}

// The backdrop, made the first time the flyout needs one. Null when there is
// none, nor should be.
CornerBackdrop* FlyoutCornerBackdrop(HWND flyout) {
    if (!g_cornerBackdrop) {
        if (!UsesCornerBackdrop() || !IsWindowVisible(flyout)) return nullptr;
        if (!EnsureCompositor()) {
            FailCornerBackdrop(flyout);
            return nullptr;
        }
    }
    return &g_cornerBackdrop->flyout;
}

// Puts the blur right below `flyout`, whose window shows `bounds` on screen.
// Those are the part of the whole flyout, `size` large, that starts at
// `origin` within it: a flyout sliding in from the taskbar shows only part.
void PlaceCornerBackdrop(HWND flyout, const RECT& bounds, POINT origin, SIZE size,
                         float opacity) {
    CornerBackdrop* found = FlyoutCornerBackdrop(flyout);
    if (!found) return;
    CornerBackdrop& backdrop = *found;
    if (!UsesCornerBackdrop() || !IsWindowVisible(flyout) || IsRectEmpty(&bounds)) {
        HideCornerBackdrop();
        return;
    }
    if (!backdrop.window && !CreateCornerBackdrop(backdrop)) {
        FailCornerBackdrop(flyout);
        return;
    }
    float radius = WindowCornerRadius() * g_dpi / 96.0f;
    try {
        if (size.cx != backdrop.size.cx || size.cy != backdrop.size.cy ||
            radius != backdrop.radius) {
            winrt::Windows::Foundation::Numerics::float2 extent{
                static_cast<float>(size.cx), static_cast<float>(size.cy)};
            backdrop.visual.Size(extent);
            backdrop.shape.Size(extent);
            backdrop.shape.CornerRadius({radius, radius});
            backdrop.size = size;
            backdrop.radius = radius;
        }
        if (origin.x != backdrop.origin.x || origin.y != backdrop.origin.y) {
            backdrop.visual.Offset({static_cast<float>(-origin.x),
                                    static_cast<float>(-origin.y), 0.0f});
            backdrop.origin = origin;
        }
        if (opacity != backdrop.opacity) {
            backdrop.visual.Opacity(opacity);
            backdrop.opacity = opacity;
        }
        // Plain blur shows the blurred backdrop as it is. Frosted glass, like
        // Acrylic, lays the theme's background over it too, so that a bright
        // or busy background can't wash out the text. The flyout paints its
        // own translucent background on top.
        COLORREF tintColor = g_theme.background;
        float tintAmount = g_settings.backgroundEffect == L"glass" ? 0.5f : 0.0f;
        if (tintColor != backdrop.tintColor) {
            backdrop.tintBrush.Color({255, GetRValue(tintColor), GetGValue(tintColor),
                                      GetBValue(tintColor)});
            backdrop.tintColor = tintColor;
        }
        if (tintAmount != backdrop.tintAmount) {
            backdrop.tint.Opacity(tintAmount);
            backdrop.tintAmount = tintAmount;
        }
    } catch (...) {
    }
    // Directly below the flyout, so that nothing comes between the two.
    bool placed = IsWindowVisible(backdrop.window) && EqualRect(&bounds, &backdrop.bounds) &&
                  GetWindow(flyout, GW_HWNDNEXT) == backdrop.window;
    if (!placed) {
        SetWindowPos(backdrop.window, flyout, bounds.left, bounds.top,
                     bounds.right - bounds.left, bounds.bottom - bounds.top,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
        backdrop.bounds = bounds;
    }
}

// For the flyout shown whole, where its window is.
void SyncCornerBackdrop(HWND flyout) {
    RECT bounds{};
    if (!GetWindowRect(flyout, &bounds)) {
        HideCornerBackdrop();
        return;
    }
    PlaceCornerBackdrop(flyout, bounds, {},
                        {bounds.right - bounds.left, bounds.bottom - bounds.top}, 1.0f);
}

void FreeCornerBackdrop() {
    if (!g_cornerBackdrop) return;
    DestroyCornerBackdrop(g_cornerBackdrop->flyout);
    g_cornerBackdrop->compositor = nullptr;
    if (g_cornerBackdrop->queue) g_cornerBackdrop->queue->Release();
    delete g_cornerBackdrop;
    g_cornerBackdrop = nullptr;
    UnregisterClassW(CORNER_BACKDROP_CLASS, GetModuleHandleW(nullptr));
}

void ApplyBackdropBlur(HWND hWnd) {
    using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(
        HWND, const WindowCompositionAttributeData*);
    static auto setWindowCompositionAttribute =
        reinterpret_cast<SetWindowCompositionAttribute_t>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute"));
    if (!setWindowCompositionAttribute) return;

    // A CornerBackdrop blurs the backdrop instead.
    bool blur = BackdropBlurred() && !UsesCornerBackdrop();
    AccentPolicy policy{};
    WindowCompositionAttributeData data{19, &policy, sizeof(policy)};  // WCA_ACCENT_POLICY.
    if (blur && g_settings.backgroundEffect == L"glass") {
        // A nearly clear tint (alpha 1; 0 would turn the effect off). The
        // flyout paints its own translucent background on top.
        policy.state = AccentState::AcrylicBlurBehind;
        policy.flags = 2;
        policy.gradientColor = 0x01000000 | (g_theme.background & 0x00FFFFFF);
        if (setWindowCompositionAttribute(hWnd, &data)) return;
        Wh_Log(L"WirelessQuickSettings: frosted glass backdrop unavailable; using plain blur");
        policy = {};
    }
    policy.state = blur ? AccentState::BlurBehind : AccentState::Disabled;
    if (!setWindowCompositionAttribute(hWnd, &data) && blur) {
        Wh_Log(L"WirelessQuickSettings: backdrop blur unavailable");
    }
}

// Windows 11 rounds the window on request and outlines it with a thin border
// unless told not to.
void ApplyWindowFrame(HWND hWnd) {
    // DWMWA_WINDOW_CORNER_PREFERENCE: DWMWCP_DONOTROUND, DWMWCP_ROUNDSMALL or
    // DWMWCP_ROUND.
    int radius = WindowCornerRadius();
    DWORD corner = radius == 0 ? 1 : radius == 4 ? 3 : 2;
    DwmSetWindowAttribute(hWnd, 33, &corner, sizeof(corner));
    // DWMWA_BORDER_COLOR: DWMWA_COLOR_DEFAULT or DWMWA_COLOR_NONE.
    COLORREF color = g_settings.windowBorder && !DrawsOwnBorder() ? 0xFFFFFFFF : 0xFFFFFFFE;
    DwmSetWindowAttribute(hWnd, 34, &color, sizeof(color));
}

void ApplyTransparencyStyle(HWND hWnd) {
    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    LONG_PTR next = LayeredFlyout() ? style | WS_EX_LAYERED : style & ~WS_EX_LAYERED;
    if (style != next) {
        SetLastError(0);
        if (!SetWindowLongPtrW(hWnd, GWL_EXSTYLE, next) && GetLastError()) {
            g_transparencyFailed = true;
            Wh_Log(L"WirelessQuickSettings: could not enable background transparency");
            ApplyWindowFrame(hWnd); // Windows draws the border again.
        }
        SetWindowPos(hWnd, nullptr, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
    ApplyBackdropBlur(hWnd);
}

bool WindowsUsesLightTheme() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    LSTATUS result = RegGetValueW(
        HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return result == ERROR_SUCCESS && value != 0;
}

bool TaskbarUsesLightTheme() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return value != 0;
}

// AccentPalette holds eight RGBA entries, from the lightest shade to the
// darkest. Windows 11 controls use shade 1 on dark surfaces and 4 on light.
bool ReadAccentShade(int index, COLORREF* color) {
    BYTE palette[32];
    DWORD size = sizeof(palette);
    LSTATUS result = RegGetValueW(
        HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
        L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette, &size);
    if (result != ERROR_SUCCESS || size < sizeof(palette)) return false;
    const BYTE* shade = palette + index * 4;
    *color = RGB(shade[0], shade[1], shade[2]);
    return true;
}

// The color of Start and the taskbar, while Windows shows the accent color on
// them. Windows only offers that in dark mode, but the registry value can
// outlast a switch to light mode, so check both.
bool ReadTaskbarAccent(COLORREF* color) {
    DWORD prevalence = 0, size = sizeof(prevalence);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"ColorPrevalence", RRF_RT_REG_DWORD, nullptr, &prevalence,
                     &size) != ERROR_SUCCESS || !prevalence || TaskbarUsesLightTheme()) {
        return false;
    }
    // ABGR, so the low three bytes are a COLORREF. It is the palette's
    // darker shade at index 4.
    DWORD value = 0;
    size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
                     L"StartColorMenu", RRF_RT_REG_DWORD, nullptr, &value,
                     &size) == ERROR_SUCCESS) {
        *color = value & 0x00FFFFFF;
        return true;
    }
    return ReadAccentShade(4, color);
}

int ColorLuma(COLORREF color) {
    return (GetRValue(color) * 299 + GetGValue(color) * 587 + GetBValue(color) * 114) / 1000;
}

void ClearTextCache();
COLORREF MixColor(COLORREF from, COLORREF to, float amount);

void UpdateTheme() {
    ClearTextCache();
    COLORREF taskbar = 0;
    bool accentBackground = g_settings.accentBackground && ReadTaskbarAccent(&taskbar);
    // On the accent color, the theme follows its brightness so the text stays
    // readable, the way the taskbar's own text does.
    bool light = accentBackground
        ? ColorLuma(taskbar) > 140
        : g_settings.theme == L"light" ||
          (g_settings.theme == L"system" && WindowsUsesLightTheme());
    g_lightTheme = light;

    DWORD colorization = 0;
    BOOL opaque = FALSE;
    COLORREF accent = RGB(0, 120, 212);
    if (SUCCEEDED(DwmGetColorizationColor(&colorization, &opaque))) {
        accent = RGB((colorization >> 16) & 0xFF, (colorization >> 8) & 0xFF,
                     colorization & 0xFF);
    }
    // Windows 10 controls use the base accent color in both themes.
    ReadAccentShade(g_settings.windows10Style ? 3 : light ? 4 : 1, &accent);
    COLORREF accentText = ColorLuma(accent) > 150 ? RGB(0, 0, 0) : RGB(255, 255, 255);

    if (g_settings.windows10Style) {
        // The neutral grays of the Windows 10 flyouts.
        if (light) {
            g_theme = {RGB(230, 230, 230), RGB(242, 242, 242), RGB(0, 0, 0),
                       RGB(95, 95, 95), accent, accentText, RGB(196, 43, 28)};
        } else {
            g_theme = {RGB(31, 31, 31), RGB(43, 43, 43), RGB(255, 255, 255),
                       RGB(170, 170, 170), accent, accentText, RGB(255, 153, 164)};
        }
    } else if (light) {
        g_theme = {RGB(247, 248, 250), RGB(255, 255, 255), RGB(27, 31, 38),
                   RGB(98, 105, 117), accent, accentText, RGB(196, 43, 28)};
    } else {
        g_theme = {RGB(27, 29, 34), RGB(38, 41, 48), RGB(242, 244, 248),
                   RGB(159, 168, 183), accent, accentText, RGB(255, 153, 164)};
    }
    if (accentBackground) {
        // The panels stand out from the background by about as much as the
        // theme's own gray ones do.
        g_theme.background = taskbar;
        g_theme.panel = MixColor(taskbar, RGB(255, 255, 255), light ? 0.4f : 0.07f);
    }
}

void DeleteFonts() {
    ClearTextCache();
    delete g_titleTypography;
    delete g_bodyTypography;
    delete g_smallTypography;
    g_titleTypography = g_bodyTypography = g_smallTypography = nullptr;
    for (HFONT* font : {&g_titleFont, &g_bodyFont, &g_smallFont, &g_symbolFont,
                        &g_iconFont, &g_badgeFont, &g_entryFont}) {
        if (*font) {
            DeleteObject(*font);
            *font = nullptr;
        }
    }
}

Gdiplus::Font* CreateTypographyFont(PCWSTR preferredFamily, float pixels) {
    Gdiplus::FontFamily family(preferredFamily);
    Gdiplus::Font* font = nullptr;
    if (family.GetLastStatus() == Gdiplus::Ok &&
        family.IsStyleAvailable(Gdiplus::FontStyleRegular)) {
        font = new Gdiplus::Font(&family, pixels, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        if (font->GetLastStatus() == Gdiplus::Ok) return font;
        delete font;
    }
    font = new Gdiplus::Font(L"Segoe UI", pixels, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    if (font->GetLastStatus() == Gdiplus::Ok) return font;
    delete font;
    return nullptr; // DrawLabel falls back to GDI.
}

int CALLBACK FontFound(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM found) {
    *reinterpret_cast<bool*>(found) = true;
    return 0;
}

bool FontInstalled(PCWSTR face) {
    LOGFONTW request{};
    request.lfCharSet = DEFAULT_CHARSET;
    lstrcpynW(request.lfFaceName, face, LF_FACESIZE);
    bool found = false;
    HDC dc = GetDC(nullptr);
    EnumFontFamiliesExW(dc, &request, FontFound, reinterpret_cast<LPARAM>(&found), 0);
    ReleaseDC(nullptr, dc);
    return found;
}

HFONT CreateUiFont(int pixels, int weight, PCWSTR face, DWORD quality = ANTIALIASED_QUALITY) {
    return CreateFontW(-pixels, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, quality,
                       DEFAULT_PITCH | FF_DONTCARE, face);
}

void CreateFonts(HWND hWnd) {
    DeleteFonts();
    g_dpi = static_cast<int>(GetDpiForWindow(hWnd));
    if (!g_dpi) g_dpi = 96;

    // Windows 10 does not come with the Windows 11 icon font. Its own has the
    // same icons at the same code points.
    // The Windows 10 style uses that font, and Segoe UI, on Windows 11 too.
    bool windows10 = g_settings.windows10Style;
    g_symbolFace = !windows10 && FontInstalled(L"Segoe Fluent Icons") ? L"Segoe Fluent Icons"
                                                                      : L"Segoe MDL2 Assets";
    bool variableText = !windows10 && FontInstalled(L"Segoe UI Variable Text");
    PCWSTR textFamily = windows10 ? L"Segoe UI" : L"Segoe UI Variable Text";
    g_titleFont = CreateUiFont(MulDiv(15, g_dpi, 72), FW_SEMIBOLD, L"Segoe UI");
    g_bodyFont = CreateUiFont(MulDiv(10, g_dpi, 72), FW_NORMAL, L"Segoe UI");
    g_smallFont = CreateUiFont(MulDiv(9, g_dpi, 72), FW_NORMAL, L"Segoe UI");
    g_symbolFont = CreateUiFont(MulDiv(16, g_dpi, 96), FW_NORMAL, g_symbolFace);
    g_iconFont = CreateUiFont(MulDiv(20, g_dpi, 96), FW_NORMAL, g_symbolFace);
    g_badgeFont = CreateUiFont(MulDiv(10, g_dpi, 96), FW_NORMAL, g_symbolFace);
    // The entry box is an ordinary opaque window, so it can have ClearType.
    g_entryFont = CreateUiFont(MulDiv(14, g_dpi, 96), FW_NORMAL,
                               variableText ? L"Segoe UI Variable Text" : L"Segoe UI",
                               CLEARTYPE_QUALITY);
    if (g_gdiplusToken) {
        float density = g_dpi / 96.0f;
        g_titleTypography = CreateTypographyFont(L"Segoe UI Semibold", 20.0f * density);
        g_bodyTypography = CreateTypographyFont(textFamily, 14.0f * density);
        g_smallTypography = CreateTypographyFont(textFamily, 12.0f * density);
    }
}

// ---------------------------------------------------------------------------
// Drawing primitives.

COLORREF MixColor(COLORREF from, COLORREF to, float amount) {
    amount = Clamp01(amount);
    return RGB(
        static_cast<int>(GetRValue(from) + (GetRValue(to) - GetRValue(from)) * amount),
        static_cast<int>(GetGValue(from) + (GetGValue(to) - GetGValue(from)) * amount),
        static_cast<int>(GetBValue(from) + (GetBValue(to) - GetBValue(from)) * amount));
}

COLORREF IconColor() {
    return g_lightTheme ? MixColor(g_theme.text, g_theme.secondaryText, 0.35f)
                        : g_theme.secondaryText;
}

// Share of the text color laid over a hovered surface. It increases as the
// background opacity drops, so the highlight stays visible.
float HoverStrength() {
    float opacity = Translucent() ? g_settings.backgroundOpacity / 100.0f : 1.0f;
    float opaque = g_lightTheme ? 0.055f : 0.05f;
    float clear = g_lightTheme ? 0.11f : 0.085f;
    return clear + (opaque - clear) * opacity;
}

// A surface color for the current paint pass: the base color at the
// background opacity, with `highlight` (1 for a full hover) laid over it.
COLORREF SurfaceColor(COLORREF base, float highlight) {
    if (g_paintMatte >= 0) {
        base = MixColor(g_paintMatte ? RGB(255, 255, 255) : RGB(0, 0, 0), base,
                        g_settings.backgroundOpacity / 100.0f);
    }
    return highlight > 0.0f ? MixColor(base, g_theme.text, HoverStrength() * highlight) : base;
}

void FillSolidRect(HDC dc, const RECT& rect, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(dc, &rect, brush);
    DeleteObject(brush);
}

void DrawRoundedRect(HDC dc, const RECT& rect, int radius, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    HPEN pen = CreatePen(PS_NULL, 0, color);
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, pen);
    RoundRect(dc, rect.left, rect.top, rect.right, rect.bottom, radius, radius);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void AddRoundedRect(Gdiplus::GraphicsPath& path, const RECT& rect, float radius,
                    bool roundLeft, bool roundRight) {
    float x = static_cast<float>(rect.left), y = static_cast<float>(rect.top);
    float w = static_cast<float>(rect.right - rect.left);
    float h = static_cast<float>(rect.bottom - rect.top);
    float d = std::min({radius * 2.0f, w, h});
    if (d <= 0.0f) {
        path.AddRectangle(Gdiplus::RectF(x, y, w, h));
        return;
    }
    if (roundLeft) path.AddArc(x, y, d, d, 180.0f, 90.0f);
    else path.AddLine(x, y, x, y);
    if (roundRight) {
        path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
        path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    } else {
        path.AddLine(x + w, y, x + w, y + h);
    }
    if (roundLeft) path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    else path.AddLine(x, y + h, x, y + h);
    path.CloseFigure();
}

// An antialiased rounded rectangle, which can be square on one side.
void FillRounded(HDC dc, const RECT& rect, int radius, COLORREF color,
                 bool roundLeft = true, bool roundRight = true, BYTE alpha = 255) {
    if (rect.right <= rect.left || rect.bottom <= rect.top) return;
    if (radius <= 0 && alpha == 255) {
        FillSolidRect(dc, rect, color);
        return;
    }
    if (g_gdiplusToken) {
        Gdiplus::Graphics graphics(dc);
        if (graphics.GetLastStatus() == Gdiplus::Ok) {
            graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
            Gdiplus::GraphicsPath path;
            AddRoundedRect(path, rect, static_cast<float>(radius), roundLeft, roundRight);
            Gdiplus::SolidBrush brush(Gdiplus::Color(alpha, GetRValue(color), GetGValue(color),
                                                     GetBValue(color)));
            if (graphics.FillPath(&brush, &path) == Gdiplus::Ok) return;
        }
    }
    DrawRoundedRect(dc, rect, radius * 2, color);
}

void StrokeRounded(HDC dc, const RECT& rect, int radius, COLORREF color, float width,
                   bool roundLeft = true, bool roundRight = true, BYTE alpha = 255) {
    if (!g_gdiplusToken) return;
    Gdiplus::Graphics graphics(dc);
    if (graphics.GetLastStatus() != Gdiplus::Ok) return;
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    RECT inner = rect;
    int inset = static_cast<int>(width / 2.0f + 0.5f);
    InflateRect(&inner, -inset, -inset);
    Gdiplus::GraphicsPath path;
    AddRoundedRect(path, inner, static_cast<float>(radius), roundLeft, roundRight);
    Gdiplus::Pen pen(Gdiplus::Color(alpha, GetRValue(color), GetGValue(color), GetBValue(color)),
                     width);
    graphics.DrawPath(&pen, &path);
}

// Windows 10 buttons, tiles and checkboxes get a 2-pixel border, 40% of the
// text color, while the pointer is on them, and lose it again while pressed.
void DrawHoverBorder(HDC dc, const RECT& rect, int radius, float hover, bool pressed,
                     bool roundLeft = true, bool roundRight = true) {
    if (!g_settings.windows10Style || hover <= 0.0f || pressed || IsRectEmpty(&rect)) return;
    StrokeRounded(dc, rect, radius, MixColor(g_theme.background, g_theme.text, 0.4f),
                  std::max(1.0f, 2.0f * g_dpi / 96.0f), roundLeft, roundRight,
                  static_cast<BYTE>(255.0f * Clamp01(hover)));
}

void DrawSurface(HDC dc, const RECT& rect, int radius, COLORREF color, float highlight = 0.0f,
                 bool roundLeft = true, bool roundRight = true) {
    FillRounded(dc, rect, radius, SurfaceColor(color, highlight), roundLeft, roundRight);
}

// The background of a window drawn with per-pixel transparency, over the
// matte, with its corners. Larger corners than Windows draws are smoothed,
// and get a border like the one Windows draws: Fluent's surface stroke, a
// 40% overlay of a mid gray. It is as translucent as the background.
void DrawWindowSurface(HDC dc, const RECT& client) {
    float radius = WindowCornerRadius() * g_dpi / 96.0f;
    RECT surface = client;
    if (DrawsOwnBorder()) {
        FillRounded(dc, client, static_cast<int>(std::lround(radius)),
                    SurfaceColor(MixColor(g_theme.background, RGB(117, 117, 117), 0.4f), 0.0f));
        InflateRect(&surface, -1, -1);
        radius -= 1.0f;
    }
    FillRounded(dc, surface, static_cast<int>(std::lround(radius)),
                SurfaceColor(g_theme.background, 0.0f));
}

struct CachedLabel {
    std::wstring text;
    HFONT font = nullptr;
    UINT format = 0;
    COLORREF color = 0;
    int width = 0, height = 0;
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    ~CachedLabel() {
        if (dc && previous) SelectObject(dc, previous);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
    }
};
struct LabelCache {
    std::vector<std::unique_ptr<CachedLabel>> labels;
    size_t bytes = 0;
};
std::optional<LabelCache> g_textCache;
constexpr int TEXT_SUPERSAMPLE = 6;

void ClearTextCache() {
    GdiFlush();
    g_textCache.reset();
}

// Average the supersampled coverage mask, then construct premultiplied BGRA.
// The same coverage is used against both mattes, without colored ClearType fringes.
DWORD TextCoveragePixel(const BYTE* scan, int stride, int x, int y, COLORREF color) {
    unsigned sum = 0;
    for (int dy = 0; dy < TEXT_SUPERSAMPLE; ++dy) {
        const BYTE* row = scan + static_cast<std::ptrdiff_t>(y * TEXT_SUPERSAMPLE + dy) * stride;
        for (int dx = 0; dx < TEXT_SUPERSAMPLE; ++dx) {
            sum += row[(x * TEXT_SUPERSAMPLE + dx) * 4];
        }
    }
    constexpr unsigned samples = TEXT_SUPERSAMPLE * TEXT_SUPERSAMPLE;
    DWORD alpha = (sum + samples / 2) / samples;
    return (alpha << 24) |
        (((GetRValue(color) * alpha + 127) / 255) << 16) |
        (((GetGValue(color) * alpha + 127) / 255) << 8) |
        ((GetBValue(color) * alpha + 127) / 255);
}

bool DrawSmoothLabel(HDC dc, const std::wstring& text, const RECT& rect, HFONT font,
                     Gdiplus::Font* typography, COLORREF color, UINT format) {
    int width = rect.right - rect.left, height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0 || text.empty()) return true;
    if (width > 4096 || height > 1024 || static_cast<size_t>(width) * height > 262144)
        return false;
    auto blend = [&](const CachedLabel& label) {
        BLENDFUNCTION operation{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        return AlphaBlend(dc, rect.left, rect.top, width, height, label.dc, 0, 0, width, height,
                          operation) != FALSE;
    };
    if (!g_textCache) g_textCache.emplace();
    LabelCache& cache = *g_textCache;
    for (const auto& label : cache.labels) {
        if (label->font == font && label->format == format && label->color == color &&
            label->width == width && label->height == height && label->text == text)
            return blend(*label);
    }

    Gdiplus::Bitmap mask(width * TEXT_SUPERSAMPLE, height * TEXT_SUPERSAMPLE,
                         PixelFormat32bppARGB);
    if (mask.GetLastStatus() != Gdiplus::Ok) return false;
    {
        Gdiplus::Graphics graphics(&mask);
        graphics.SetPageUnit(Gdiplus::UnitPixel);
        graphics.Clear(Gdiplus::Color(255, 0, 0, 0));
        graphics.ScaleTransform(static_cast<float>(TEXT_SUPERSAMPLE),
                                static_cast<float>(TEXT_SUPERSAMPLE));
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        Gdiplus::StringFormat layout(Gdiplus::StringFormat::GenericTypographic());
        layout.SetFormatFlags(Gdiplus::StringFormatFlagsNoFitBlackBox |
            ((format & DT_SINGLELINE) ? Gdiplus::StringFormatFlagsNoWrap : 0));
        layout.SetAlignment((format & DT_CENTER) ? Gdiplus::StringAlignmentCenter :
            (format & DT_RIGHT) ? Gdiplus::StringAlignmentFar : Gdiplus::StringAlignmentNear);
        layout.SetLineAlignment((format & DT_VCENTER) ? Gdiplus::StringAlignmentCenter :
            Gdiplus::StringAlignmentNear);
        layout.SetTrimming((format & DT_END_ELLIPSIS) ? Gdiplus::StringTrimmingEllipsisCharacter :
            Gdiplus::StringTrimmingNone);
        Gdiplus::SolidBrush brush(Gdiplus::Color(255, 255, 255, 255));
        Gdiplus::RectF bounds(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height));
        if (graphics.DrawString(text.c_str(), static_cast<int>(text.size()), typography,
                                bounds, &layout, &brush) != Gdiplus::Ok) return false;
        graphics.Flush(Gdiplus::FlushIntentionSync);
    }

    auto label = std::make_unique<CachedLabel>();
    label->text = text; label->font = font; label->format = format; label->color = color;
    label->width = width; label->height = height;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    label->bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    label->dc = CreateCompatibleDC(nullptr);
    if (!label->bitmap || !bits || !label->dc) return false;
    HGDIOBJ previous = SelectObject(label->dc, label->bitmap);
    if (!previous || previous == HGDI_ERROR) return false;
    label->previous = previous;

    Gdiplus::Rect area(0, 0, width * TEXT_SUPERSAMPLE, height * TEXT_SUPERSAMPLE);
    Gdiplus::BitmapData data{};
    if (mask.LockBits(&area, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &data) !=
        Gdiplus::Ok) return false;
    auto* pixels = static_cast<DWORD*>(bits);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            pixels[static_cast<size_t>(y) * width + x] = TextCoveragePixel(
                static_cast<const BYTE*>(data.Scan0), data.Stride, x, y, color);
        }
    }
    mask.UnlockBits(&data);

    size_t bytes = static_cast<size_t>(width) * height * sizeof(DWORD);
    GdiFlush();
    while (!cache.labels.empty() &&
           (cache.labels.size() >= 160 || cache.bytes + bytes > 8 * 1024 * 1024)) {
        const auto& oldest = cache.labels.front();
        cache.bytes -= static_cast<size_t>(oldest->width) * oldest->height * sizeof(DWORD);
        cache.labels.erase(cache.labels.begin());
    }
    cache.bytes += bytes;
    cache.labels.push_back(std::move(label));
    return blend(*cache.labels.back());
}

void DrawLabel(HDC dc, const std::wstring& text, RECT rect, HFONT font, COLORREF color,
               UINT format) {
    Gdiplus::Font* typography = font == g_titleFont ? g_titleTypography :
        font == g_bodyFont ? g_bodyTypography :
        font == g_smallFont ? g_smallTypography : nullptr;
    if (typography && typography->GetLastStatus() == Gdiplus::Ok &&
        DrawSmoothLabel(dc, text, rect, font, typography, color, format)) return;
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetTextColor(dc, color);
    SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, text.c_str(), -1, &rect, format | DT_NOPREFIX);
    SelectObject(dc, oldFont);
}

void DrawGlyph(HDC dc, PCWSTR glyph, const RECT& rect, COLORREF color, HFONT font = nullptr) {
    DrawLabel(dc, glyph, rect, font ? font : g_symbolFont, color,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

float EaseTowards(float current, float target, float speed) {
    if (!g_motionEnabled) return target;
    float next = current + (target - current) * (1.0f - std::exp(-speed * g_frameSeconds));
    return std::abs(target - next) < 0.001f ? target : next;
}

// The animated hover amount of one element, from 0 to 1. Updated once per
// frame, on the first of the two transparency passes.
float HoverAmount(const std::wstring& id, bool hovered) {
    // Windows 10 switches hover on and off at once.
    if (g_settings.windows10Style) return hovered ? 1.0f : 0.0f;
    float& amount = g_hoverAmounts[id];
    if (g_paintMatte != 1) {
        float target = hovered ? 1.0f : 0.0f;
        g_frameAnimating |= std::abs(amount - target) >= 0.001f;
        amount = EaseTowards(amount, target, 18.0f);
    }
    return amount;
}

bool Hovered(Hit kind, int item = -1) {
    return g_hover.kind == kind && g_hover.item == item;
}

bool Pressed(Hit kind, int item = -1) {
    return g_pressed.kind == kind && g_pressed.item == item && g_hover == g_pressed;
}

// ---------------------------------------------------------------------------
// Layout.

bool IsCompact() {
    return g_settings.compactMode;
}

int PopupWidth() {
    return Scale(IsCompact() ? 360 : 400);
}

int RowHeight() {
    return Scale(IsCompact() ? 48 : 58);
}

int VisibleRows() {
    return std::max(1, std::min(g_settings.maxVisibleItems, g_availableRows));
}

// The margin around the tiles and the rows. Compact mode keeps it tight.
int Edge() {
    return Scale(IsCompact() ? 6 : 12);
}

int HeaderHeight() {
    return Scale(IsCompact() ? 6 : 44);
}

int TileHeight() {
    return Scale(IsCompact() ? 52 : 62);
}

int TileGap() {
    return Scale(IsCompact() ? 6 : 8);
}

// Below the list: the settings link, or in compact mode, a margin that leaves
// as much room under the last row as beside it, with the 2 a row ends short.
// The space under the list. Windows 10 rows run edge to edge, so its list
// reaches the bottom, or the footer, with none.
int ListGap() {
    return g_settings.windows10Style ? 0 : Scale(4);
}

int FooterHeight() {
    return IsCompact() ? ListGap() : ListGap() + Scale(44);
}

int ExpandedHeight(const std::wstring& key) {
    if (key == g_entryKey) return Scale(IsCompact() ? 80 : 88);
    return Scale(IsCompact() ? 42 : 46);
}

int SectionHeight() {
    return Scale(IsCompact() ? 28 : 32);
}

int SectionGap() {
    return Scale(IsCompact() ? 2 : 4);
}

// The height of a heading and the chosen number of rows.
int ListHeight() {
    return SectionHeight() + SectionGap() + VisibleRows() * RowHeight();
}

// How many rows fit on screen with the rest of the flyout.
int RowsForHeight(int available) {
    int fixed = HeaderHeight() + TileHeight() + TileGap() + SectionHeight() + SectionGap() +
                FooterHeight();
    return ClampInt((available - fixed) / RowHeight(), 1, 12);
}

bool NeedsKey(const WifiNetwork& network) {
    return network.profile.empty() &&
           (network.auth == kAuthWpaPsk || network.auth == kAuthRsnaPsk ||
            network.auth == kAuthWpa3Sae);
}

// Networks that need a sign-in or old WEP security are left to Windows.
bool HandledByWindows(const WifiNetwork& network) {
    if (!network.profile.empty()) return false;
    if (network.auth == kAuthOpen) return network.secured;
    return !NeedsKey(network) && network.auth != kAuthOwe;
}

void LayoutExpansion(RowLayout& row, const std::wstring& key, int top) {
    // From the flyout's margin, so full-width Windows 10 rows move nothing.
    // The buttons line up with the ones on the rows.
    int left = Edge() + Scale(16);
    int right = PopupWidth() - Edge() - Scale(8);
    int buttonHeight = Scale(IsCompact() ? 28 : 32);
    int buttonWidth = Scale(IsCompact() ? 96 : 112);
    int gap = Scale(8);
    auto buttons = [&](int buttonTop, bool two) {
        row.primary = {right - buttonWidth, buttonTop, right, buttonTop + buttonHeight};
        if (two) {
            row.secondary = row.primary;
            OffsetRect(&row.primary, -(buttonWidth + gap), 0);
        }
    };
    int buttonTop = top + (Scale(IsCompact() ? 42 : 46) - buttonHeight) / 2 - Scale(2);

    if (Connecting(key) && !(Asking() && g_prompt.key == key)) {
        buttons(buttonTop, false);
        row.secondary = row.primary;
        row.primary = {};
        row.secondaryText = L"Cancel";
        return;
    }
    if (g_page == Page::Wifi) {
        const WifiNetwork* network = FindNetwork(key);
        if (!network) return;
        if (key == g_entryKey) {
            row.edit = {left, top, right, top + buttonHeight};
            buttons(top + buttonHeight + Scale(10), true);
            row.primaryText = L"Next";
            row.secondaryText = L"Cancel";
            return;
        }
        if (network->connected) {
            buttons(buttonTop, false);
            row.secondary = row.primary;
            row.primary = {};
            row.secondaryText = L"Disconnect";
            return;
        }
        buttons(buttonTop, false);
        row.primaryText = L"Connect";
        if (HandledByWindows(*network)) {
            row.note = {left, row.primary.top, row.primary.left - gap, row.primary.bottom};
        } else if (network->profile.empty()) {
            // A saved network keeps the choice it was saved with.
            int box = Scale(20);
            int boxTop = row.primary.top + (buttonHeight - box) / 2;
            row.checkbox = {left, boxTop, left + box, boxTop + box};
            row.checkboxLabel = {row.checkbox.right + Scale(10), row.primary.top,
                                 row.primary.left - gap, row.primary.bottom};
        }
        return;
    }

    const PairedDevice* device = FindDevice(key);
    if (!device) return;
    if (device->nearby) {
        using enumeration::DevicePairingKinds;
        DevicePairingKinds asked = g_prompt.key == key ? g_prompt.kind : DevicePairingKinds::None;
        if (asked == DevicePairingKinds::ProvidePin) {
            row.edit = {left, top, right, top + buttonHeight};
            buttons(top + buttonHeight + Scale(10), true);
            row.primaryText = L"Pair";
            row.secondaryText = L"Cancel";
        } else if (asked == DevicePairingKinds::ConfirmPinMatch) {
            // The PIN, left of the buttons.
            buttons(buttonTop, true);
            row.primaryText = L"Confirm";
            row.secondaryText = L"Cancel";
            row.note = {left, row.primary.top, row.primary.left - gap, row.primary.bottom};
        } else if (asked == DevicePairingKinds::DisplayPin) {
            buttons(buttonTop, false);
            row.secondary = row.primary;
            row.primary = {};
            row.secondaryText = L"Cancel";
            row.note = {left, row.secondary.top, row.secondary.left - gap, row.secondary.bottom};
        } else {
            buttons(buttonTop, false);
            row.primaryText = L"Pair";
        }
        return;
    }
    buttons(buttonTop, false);
    if (!device->audio) {
        row.secondary = row.primary;
        row.primary = {};
        row.secondaryText = L"Settings";
        row.note = {left, row.secondary.top, row.secondary.left - gap, row.secondary.bottom};
    } else if (device->connected) {
        row.secondary = row.primary;
        row.primary = {};
        row.secondaryText = L"Disconnect";
    } else {
        row.primaryText = L"Connect";
    }
}

// The width of the text as DrawLabel draws it in the body font, for highlights
// that fit a label. Measured with GDI+ where possible, as DrawLabel does.
int BodyTextWidth(const std::wstring& text) {
    HDC dc = GetDC(nullptr);
    if (!dc) return 0;
    int width = 0;
    if (g_bodyTypography && g_bodyTypography->GetLastStatus() == Gdiplus::Ok) {
        Gdiplus::Graphics graphics(dc);
        graphics.SetPageUnit(Gdiplus::UnitPixel);
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        Gdiplus::StringFormat layout(Gdiplus::StringFormat::GenericTypographic());
        layout.SetFormatFlags(Gdiplus::StringFormatFlagsNoFitBlackBox |
                              Gdiplus::StringFormatFlagsNoWrap);
        Gdiplus::RectF bounds;
        if (graphics.MeasureString(text.c_str(), static_cast<int>(text.size()),
                                   g_bodyTypography, Gdiplus::PointF(0.0f, 0.0f), &layout,
                                   &bounds) == Gdiplus::Ok) {
            width = static_cast<int>(std::ceil(bounds.Width));
        }
    }
    if (!width) {
        HGDIOBJ oldFont = SelectObject(dc, g_bodyFont);
        SIZE size{};
        GetTextExtentPoint32W(dc, text.c_str(), static_cast<int>(text.size()), &size);
        SelectObject(dc, oldFont);
        width = size.cx;
    }
    ReleaseDC(nullptr, dc);
    return width;
}

bool WifiBlocked() {
    return g_page == Page::Wifi && g_state.wifi == RadioStatus::On && g_state.wifiBlocked;
}

PCWSTR SettingsLinkText() {
    if (WifiBlocked()) return L"Location settings";
    return g_page == Page::Wifi ? L"More Wi-Fi settings" : L"More Bluetooth settings";
}

// The text of the button on a collapsed row. Empty if it has none.
std::wstring QuickActionText(const std::wstring& key) {
    if (Connecting(key)) return L"Cancel";
    bool connected;
    if (g_page == Page::Wifi) {
        const WifiNetwork* network = FindNetwork(key);
        if (!network) return {};
        connected = network->connected;
    } else {
        const PairedDevice* device = FindDevice(key);
        if (device && device->nearby) return L"Pair";
        if (!device || !device->audio) return {};
        connected = device->connected;
    }
    return connected ? L"Disconnect" : L"Connect";
}

// Moves the list's contents to the scroll position. The rows were laid out
// from the top of the list down to contentEnd.
void ScrollLayout(Layout& layout, const std::vector<std::wstring>& keys, int contentEnd) {
    const RECT& list = layout.list;
    int view = list.bottom - list.top;
    int content = contentEnd - list.top;
    layout.scrollMax = std::max(0, content - view);
    if (!g_scrollToKey.empty()) {
        for (const auto& row : layout.rows) {
            if (keys[row.item] != g_scrollToKey) continue;
            if (row.rect.bottom - g_scrollTarget > list.bottom) {
                g_scrollTarget = row.rect.bottom - list.bottom;
            }
            if (row.rect.top - g_scrollTarget < list.top) g_scrollTarget = row.rect.top - list.top;
            g_scrollToKey.clear();
            break;
        }
    }
    g_scrollTarget = ClampInt(g_scrollTarget, 0, layout.scrollMax);
    g_scrollY = ClampInt(g_scrollY, 0, layout.scrollMax);
    int dy = -g_scrollY;
    for (RECT* rect : {&layout.section, &layout.scan, &layout.available, &layout.availableMessage,
                       &layout.message}) {
        OffsetRect(rect, 0, dy);
    }
    if (IsCompact()) OffsetRect(&layout.settings, 0, dy);
    for (auto& row : layout.rows) {
        for (RECT* rect : {&row.rect, &row.icon, &row.name, &row.status, &row.quick, &row.note,
                           &row.checkbox, &row.checkboxLabel, &row.edit, &row.primary,
                           &row.secondary}) {
            OffsetRect(rect, 0, dy);
        }
    }
    if (layout.scrollMax > 0) {
        // To the right of the rows, so showing it moves nothing.
        layout.scrollTrack = {list.right - Scale(IsCompact() ? 8 : 11), list.top, list.right,
                              list.bottom};
        int thumb = std::max(Scale(24), MulDiv(view, view, content));
        int top = list.top + MulDiv(view - thumb, g_scrollY, layout.scrollMax);
        layout.scrollThumb = {layout.scrollTrack.left, top, layout.scrollTrack.right, top + thumb};
    }
}

Layout BuildLayout() {
    Layout layout;
    bool compact = IsCompact();
    int width = PopupWidth();
    layout.width = width;
    int y = 0;

    // Compact mode has no title, and its close button goes next to the tiles.
    if (!compact) {
        layout.title = {Scale(16), Scale(7), width - Scale(60), Scale(35)};
        if (g_settings.closeButton) {
            layout.close = {width - Scale(52), Scale(6), width - Scale(20), Scale(38)};
        }
    }
    y = HeaderHeight();

    int edge = Edge();
    int tileHeight = TileHeight();
    int tilesRight = width - edge;
    if (compact && g_settings.closeButton) {
        int closeWidth = Scale(28), closeHeight = Scale(32);
        int top = y + (tileHeight - closeHeight) / 2;
        layout.close = {width - edge - closeWidth, top, width - edge, top + closeHeight};
        tilesRight = layout.close.left - Scale(4);
    }
    int middle = width / 2;
    int tilesMiddle = (edge + tilesRight) / 2;
    layout.tiles[0] = {edge, y, tilesMiddle - Scale(4), y + tileHeight};
    layout.tiles[1] = {tilesMiddle + Scale(4), y, tilesRight, y + tileHeight};
    for (int i = 0; i < 2; ++i) {
        RECT tile = layout.tiles[i];
        int chevron = Scale(compact ? 42 : 50);
        layout.toggles[i] = {tile.left, tile.top, tile.right - chevron, tile.bottom};
        layout.chevrons[i] = {tile.right - chevron, tile.top, tile.right, tile.bottom};
    }
    y += tileHeight + TileGap();

    layout.list = {0, y, width, y + ListHeight()};
    int sectionHeight = SectionHeight();
    // Text and buttons line up with the row icons and the row buttons.
    int inset = compact ? Scale(16) : Scale(24);
    int buttonsRight = width - (compact ? Scale(14) : Scale(20));
    // In compact mode, the settings button replaces the footer. It goes on the
    // first heading, left of the refresh button if that heading has one.
    auto heading = [&](RECT* rect, bool scan) {
        *rect = {inset, y, width - inset, y + sectionHeight};
        RECT button = {buttonsRight - Scale(32), y + (sectionHeight - Scale(28)) / 2,
                       buttonsRight, y + (sectionHeight + Scale(28)) / 2};
        if (scan) layout.scan = button;
        if (compact && IsRectEmpty(&layout.settings)) {
            if (scan) OffsetRect(&button, -(Scale(32) + Scale(4)), 0);
            layout.settings = button;
        }
        y += sectionHeight + SectionGap();
    };

    std::vector<std::wstring> keys = ListKeys();
    int count = static_cast<int>(keys.size());
    // What is in use comes first: the connected network, without a heading, or
    // the paired devices. The rest follows under its own heading, which has
    // the refresh button.
    bool wifiPage = g_page == Page::Wifi;
    bool splitList = RadioOn(wifiPage ? 0 : 1);
    int firstOther = count;
    if (splitList) {
        auto first = std::find_if(keys.begin(), keys.end(), [&](const std::wstring& key) {
            if (!wifiPage) return IsNearbyKey(key);
            const WifiNetwork* network = FindNetwork(key);
            return network && !network->connected;
        });
        firstOther = static_cast<int>(first - keys.begin());
    }
    PCWSTR otherHeading = wifiPage ? L"Wi-Fi networks" : L"Available devices";
    layout.availableText = otherHeading;
    bool otherOnTop = splitList && firstOther == 0;
    if (otherOnTop || !wifiPage || !splitList) {
        layout.sectionText = otherOnTop || wifiPage ? otherHeading : L"Paired devices";
        heading(&layout.section, otherOnTop || wifiPage);
    }
    if (count == 0) {
        layout.message = {inset, y, width - inset, layout.list.bottom};
        y = layout.message.bottom;
    }
    for (int i = 0; i < count; ++i) {
        if (splitList && i == firstOther && i != 0) {
            y += Scale(compact ? 4 : 6);
            heading(&layout.available, true);
        }
        RowLayout row;
        row.item = i;
        row.expanded = keys[i] == g_expandedKey;
        int height = RowHeight() + (row.expanded ? ExpandedHeight(keys[i]) : 0);
        // In the Windows 10 style, rows reach from edge to edge and touch, as
        // in its lists.
        int rowInset = g_settings.windows10Style ? 0 : edge;
        int rowGap = g_settings.windows10Style ? 0 : Scale(2);
        row.rect = {rowInset, y, width - rowInset, y + height - rowGap};
        int line = RowHeight();
        int iconSize = Scale(compact ? 32 : 36);
        int iconLeft = compact ? Scale(14) : Scale(20);
        row.icon = {iconLeft, y + (line - iconSize) / 2, iconLeft + iconSize,
                    y + (line + iconSize) / 2};
        int textLeft = row.icon.right + Scale(compact ? 10 : 12);
        int nameHeight = Scale(compact ? 20 : 22);
        int statusHeight = Scale(compact ? 17 : 19);
        int textTop = y + (line - nameHeight - statusHeight) / 2 - Scale(1);
        row.name = {textLeft, textTop, width - inset, textTop + nameHeight};
        row.status = {textLeft, textTop + nameHeight, width - inset,
                      textTop + nameHeight + statusHeight};
        if (row.expanded) {
            LayoutExpansion(row, keys[i], y + line);
        } else if (g_settings.quickButtons) {
            row.quickText = QuickActionText(keys[i]);
        }
        if (!row.quickText.empty()) {
            int buttonWidth = Scale(compact ? 92 : 100);
            int buttonHeight = Scale(compact ? 28 : 30);
            int buttonTop = y + (line - buttonHeight) / 2;
            row.quick = {buttonsRight - buttonWidth, buttonTop, buttonsRight,
                         buttonTop + buttonHeight};
            row.name.right = row.status.right = row.quick.left - Scale(10);
        }
        layout.rows.push_back(std::move(row));
        y += height;
    }
    // The second heading shows even when there is nothing under it. Compact
    // mode says so on the same line.
    if (splitList && firstOther == count && count > 0) {
        y += Scale(compact ? 4 : 6);
        heading(&layout.available, true);
        layout.noneAvailable = true;
        if (!compact) {
            layout.availableMessage = {Scale(24), y, width - Scale(24), y + Scale(40)};
            y = layout.availableMessage.bottom;
        }
    }

    ScrollLayout(layout, keys, y);
    if (compact) {
        layout.height = layout.list.bottom + FooterHeight();
        return layout;
    }
    y = layout.list.bottom + ListGap();
    layout.footerLine = {0, y, width, y + std::max(1, Scale(1))};
    int footer = Scale(44);
    int linkHeight = Scale(34);
    int linkTop = y + (footer - linkHeight) / 2;
    // Each link's highlight fits its label, with the label's own padding.
    int padding = Scale(12) * 2 + Scale(2);
    int settingsRight = std::min(Scale(12) + BodyTextWidth(SettingsLinkText()) + padding,
                                 middle + Scale(40));
    layout.settings = {Scale(12), linkTop, settingsRight, linkTop + linkHeight};
    y += footer;
    layout.height = y;
    return layout;
}

HitArea HitTest(const Layout& layout, POINT point) {
    auto in = [&](const RECT& rect) { return PtInRect(&rect, point) != FALSE; };
    if (in(layout.close)) return {Hit::Close};
    for (int i = 0; i < 2; ++i) {
        if (in(layout.toggles[i])) return {Hit::Toggle, i};
        if (in(layout.chevrons[i])) return {Hit::Chevron, i};
    }
    if (in(layout.scrollTrack)) return {Hit::ScrollBar};
    // Only the visible part of the list can be clicked.
    bool inList = in(layout.list);
    if (inList && RadioOn(g_page == Page::Wifi ? 0 : 1) && in(layout.scan)) return {Hit::Scan};
    for (const auto& row : layout.rows) {
        if (!inList) break;
        if (!in(row.rect)) continue;
        if (row.expanded) {
            if (in(row.primary)) return {Hit::Primary, row.item};
            if (in(row.secondary)) return {Hit::Secondary, row.item};
            RECT check = row.checkbox;
            UnionRect(&check, &check, &row.checkboxLabel);
            if (!IsRectEmpty(&row.checkbox) && in(check)) return {Hit::Checkbox, row.item};
            if (in(row.edit)) return {Hit::None};
            if (point.y >= row.rect.top + RowHeight()) return {Hit::None};
        }
        if (in(row.quick)) return {Hit::Quick, row.item};
        return {Hit::Row, row.item};
    }
    if ((inList || !IsCompact()) && in(layout.settings)) return {Hit::Settings};
    return {};
}

// ---------------------------------------------------------------------------
// Rendering.

PCWSTR SignalGlyph(int signal) {
    return signal >= 75 ? L"\uE701" : signal >= 50 ? L"\uE874" :
           signal >= 25 ? L"\uE873" : L"\uE872";
}

std::wstring TileStatus(int tile) {
    bool wifi = tile == 0;
    if (!g_state.loaded) return L"\u2026";
    ULONGLONG now = GetTickCount64();
    if (!g_tileErrors[tile].empty() && now - g_tileErrorTime[tile] < TILE_ERROR_TIME) {
        return g_tileErrors[tile];
    }
    if (g_radioBusy[tile].active) {
        return g_radioBusy[tile].target ? L"Turning on\u2026" : L"Turning off\u2026";
    }
    RadioStatus status = wifi ? g_state.wifi : g_state.bluetooth;
    if (status == RadioStatus::Missing) return L"Unavailable";
    if (status != RadioStatus::On) return L"Off";
    if (wifi) {
        if (!g_state.wifiNetwork.empty()) return g_state.wifiNetwork;
        return g_state.wifiConnecting ? L"Connecting\u2026" : L"Not connected";
    }
    int connected = 0;
    const PairedDevice* first = nullptr;
    for (const auto& device : g_state.devices) {
        if (!device.connected) continue;
        if (!first) first = &device;
        ++connected;
    }
    if (connected == 1) return first->name;
    if (connected > 1) return std::to_wstring(connected) + L" connected";
    return L"Not connected";
}

// A thin bar that runs along `rect` while something is in progress, like the
// indeterminate progress bar of Windows 11.
void DrawProgress(HDC dc, const RECT& rect, COLORREF color) {
    g_frameAnimating = true;
    int width = rect.right - rect.left;
    if (width <= 0) return;
    ULONGLONG now = GetTickCount64();
    float t = static_cast<float>(now % 1600) / 1600.0f;
    int segment = std::max(Scale(24), width * 3 / 10);
    int start = rect.left - segment + static_cast<int>((width + segment) * t);
    RECT bar = {std::max<int>(rect.left, start), rect.top,
                std::min<int>(rect.right, start + segment), rect.bottom};
    if (bar.right > bar.left) FillRounded(dc, bar, (rect.bottom - rect.top) / 2, color);
}

void DrawTile(HDC dc, const Layout& layout, int tile) {
    bool wifi = tile == 0;
    RadioStatus status = wifi ? g_state.wifi : g_state.bluetooth;
    bool available = g_state.loaded && status != RadioStatus::Missing;
    bool on = status == RadioStatus::On;
    if (g_radioBusy[tile].active) on = g_radioBusy[tile].target;
    bool selected = (g_page == Page::Wifi) == wifi;
    int radius = SurfaceRadius(6);
    float toggleHover = HoverAmount(L"toggle" + std::to_wstring(tile),
                                    available && Hovered(Hit::Toggle, tile));
    float chevronHover = HoverAmount(L"chevron" + std::to_wstring(tile),
                                     Hovered(Hit::Chevron, tile));
    const RECT& toggle = layout.toggles[tile];
    const RECT& chevron = layout.chevrons[tile];

    bool lit = on && available;
    bool filled = lit && g_settings.accentTiles;
    COLORREF text, secondary, base;
    COLORREF iconInk;
    if (filled) {
        // A switched-on tile is a solid accent control at any background
        // opacity, like the Windows 11 Quick Settings tiles.
        COLORREF hoverInk = g_lightTheme ? RGB(255, 255, 255) : RGB(0, 0, 0);
        float pressedToggle = Pressed(Hit::Toggle, tile) ? 0.12f : 0.0f;
        float pressedChevron = Pressed(Hit::Chevron, tile) ? 0.12f : 0.0f;
        FillRounded(dc, toggle, radius,
                    MixColor(g_theme.accent, hoverInk, 0.1f * toggleHover + pressedToggle),
                    true, false);
        FillRounded(dc, chevron, radius,
                    MixColor(g_theme.accent, hoverInk, 0.1f * chevronHover + pressedChevron),
                    false, true);
        RECT divider = {chevron.left, chevron.top + Scale(14), chevron.left + std::max(1, Scale(1)),
                        chevron.bottom - Scale(14)};
        FillSolidRect(dc, divider, MixColor(g_theme.accent, g_theme.accentText, 0.3f));
        text = g_theme.accentText;
        secondary = MixColor(g_theme.accentText, g_theme.accent, 0.25f);
        base = g_theme.accent;
        iconInk = text;
    } else if (!g_settings.accentTiles) {
        // An outline around the flyout's own background. A tile that is on has
        // an accent-colored icon, outline and underline.
        DrawSurface(dc, toggle, radius, g_theme.background,
                    toggleHover + (Pressed(Hit::Toggle, tile) ? 1.0f : 0.0f), true, false);
        DrawSurface(dc, chevron, radius, g_theme.background,
                    chevronHover + (Pressed(Hit::Chevron, tile) ? 1.0f : 0.0f), false, true);
        COLORREF outline = lit ? MixColor(g_theme.accent, g_theme.background, 0.2f)
                               : SurfaceColor(g_theme.background, 3.0f);
        StrokeRounded(dc, layout.tiles[tile], radius, outline, std::max(1.0f, g_dpi / 96.0f));
        RECT divider = {chevron.left, chevron.top + Scale(14), chevron.left + std::max(1, Scale(1)),
                        chevron.bottom - Scale(14)};
        FillSolidRect(dc, divider, outline);
        text = available ? g_theme.text : g_theme.secondaryText;
        secondary = g_theme.secondaryText;
        base = g_theme.background;
        iconInk = lit ? g_theme.accent : g_theme.secondaryText;
    } else {
        DrawSurface(dc, toggle, radius, g_theme.panel,
                    toggleHover + (Pressed(Hit::Toggle, tile) ? 1.0f : 0.0f), true, false);
        DrawSurface(dc, chevron, radius, g_theme.panel,
                    chevronHover + (Pressed(Hit::Chevron, tile) ? 1.0f : 0.0f), false, true);
        RECT divider = {chevron.left, chevron.top + Scale(14), chevron.left + std::max(1, Scale(1)),
                        chevron.bottom - Scale(14)};
        FillSolidRect(dc, divider, SurfaceColor(g_theme.panel, 3.0f));
        text = available ? g_theme.text : g_theme.secondaryText;
        secondary = g_theme.secondaryText;
        base = g_theme.panel;
        iconInk = text;
    }
    DrawHoverBorder(dc, toggle, radius, toggleHover, Pressed(Hit::Toggle, tile), true, false);
    DrawHoverBorder(dc, chevron, radius, chevronHover, Pressed(Hit::Chevron, tile), false, true);

    bool compact = IsCompact();
    // Compact tiles keep the glyph's size but trim the space around it.
    int iconSize = Scale(compact ? 24 : 36);
    RECT icon = {toggle.left + Scale(compact ? 4 : 8), toggle.top + (toggle.bottom - toggle.top - iconSize) / 2,
                 toggle.left + Scale(compact ? 4 : 8) + iconSize,
                 toggle.top + (toggle.bottom - toggle.top + iconSize) / 2};
    PCWSTR glyph = wifi ? (on && !g_state.wifiNetwork.empty() ? SignalGlyph(g_state.wifiSignal)
                                                              : L"\uE701")
                        : L"\uE702";
    if (wifi && on && !g_state.wifiNetwork.empty() && glyph[0] != L'\uE701') {
        DrawGlyph(dc, L"\uE701", icon, MixColor(iconInk, base, 0.6f));
    }
    DrawGlyph(dc, glyph, icon, iconInk);
    if (lit && !filled && !g_radioBusy[tile].active) {
        int width = Scale(compact ? 12 : 14);
        int middle = (icon.left + icon.right) / 2;
        int bottom = toggle.bottom - Scale(compact ? 6 : 7);
        RECT underline = {middle - width / 2, bottom - Scale(3), middle - width / 2 + width, bottom};
        FillRounded(dc, underline, Scale(2), g_theme.accent);
    }

    int textLeft = icon.right + Scale(compact ? 4 : 6);
    int lineHeight = Scale(compact ? 19 : 21);
    int top = toggle.top + (toggle.bottom - toggle.top) / 2 - lineHeight;
    int textRight = toggle.right - Scale(compact ? 4 : 6);
    RECT title = {textLeft, top, textRight, top + lineHeight};
    RECT subtitle = {textLeft, top + lineHeight, textRight,
                     top + lineHeight + Scale(compact ? 18 : 19)};
    DrawLabel(dc, wifi ? L"Wi-Fi" : L"Bluetooth", title, g_bodyFont, text,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    bool error = !g_tileErrors[tile].empty() &&
                 GetTickCount64() - g_tileErrorTime[tile] < TILE_ERROR_TIME;
    DrawLabel(dc, TileStatus(tile), subtitle, g_smallFont,
              error && !filled ? g_theme.critical : secondary,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if (g_radioBusy[tile].active) {
        RECT bar = {toggle.left + Scale(10), toggle.bottom - Scale(5),
                    chevron.right - Scale(10), toggle.bottom - Scale(2)};
        DrawProgress(dc, bar, filled ? g_theme.accentText : g_theme.accent);
    }

    DrawGlyph(dc, selected ? L"\uE70D" : L"\uE76C", chevron, text);
}

void DrawButton(HDC dc, const RECT& rect, const std::wstring& text, bool accent, Hit kind,
                int item, bool enabled = true) {
    if (IsRectEmpty(&rect)) return;
    float hover = HoverAmount(L"button" + std::to_wstring(static_cast<int>(kind)) + L":" +
                              std::to_wstring(item), enabled && Hovered(kind, item));
    bool pressed = enabled && Pressed(kind, item);
    int radius = SurfaceRadius(4);
    COLORREF ink;
    if (accent) {
        COLORREF hoverInk = g_lightTheme ? RGB(255, 255, 255) : RGB(0, 0, 0);
        COLORREF fill = enabled
            ? MixColor(g_theme.accent, hoverInk, 0.1f * hover + (pressed ? 0.12f : 0.0f))
            : MixColor(g_theme.accent, g_theme.panel, 0.55f);
        FillRounded(dc, rect, radius, fill);
        ink = enabled ? g_theme.accentText : MixColor(g_theme.accentText, fill, 0.4f);
    } else {
        DrawSurface(dc, rect, radius, g_theme.panel, 1.2f + hover - (pressed ? 0.6f : 0.0f));
        ink = enabled ? g_theme.text : g_theme.secondaryText;
    }
    DrawHoverBorder(dc, rect, radius, hover, pressed);
    DrawLabel(dc, text, rect, g_bodyFont, ink, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void DrawCheckbox(HDC dc, const RowLayout& row, bool checked) {
    float hover = HoverAmount(L"checkbox", Hovered(Hit::Checkbox, row.item));
    int radius = SurfaceRadius(4);
    if (checked) {
        COLORREF hoverInk = g_lightTheme ? RGB(255, 255, 255) : RGB(0, 0, 0);
        FillRounded(dc, row.checkbox, radius, MixColor(g_theme.accent, hoverInk, 0.1f * hover));
        DrawGlyph(dc, L"\uE73E", row.checkbox, g_theme.accentText, g_badgeFont);
    } else {
        DrawSurface(dc, row.checkbox, radius, g_theme.panel, hover);
        StrokeRounded(dc, row.checkbox, radius, g_theme.secondaryText,
                      std::max(1.0f, g_dpi / 96.0f));
    }
    DrawHoverBorder(dc, row.checkbox, radius, hover, Pressed(Hit::Checkbox, row.item));
    DrawLabel(dc, L"Connect automatically", row.checkboxLabel, g_bodyFont, g_theme.text,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}

// The frame for the entry box, which is a separate window on top.
void DrawEntryFrame(HDC dc, const RowLayout& row) {
    if (IsRectEmpty(&row.edit)) return;
    FillRounded(dc, row.edit, SurfaceRadius(4), g_lightTheme ? RGB(255, 255, 255) : RGB(31, 33, 38));
    StrokeRounded(dc, row.edit, SurfaceRadius(4), MixColor(g_theme.secondaryText, g_theme.panel, 0.45f),
                  std::max(1.0f, g_dpi / 96.0f));
    RECT underline = {row.edit.left + Scale(2), row.edit.bottom - Scale(2),
                      row.edit.right - Scale(2), row.edit.bottom};
    FillRounded(dc, underline, Scale(1), g_theme.accent);
}

// Returns the color of the row's surface, to cut badges out of icons with.
COLORREF DrawRowBase(HDC dc, const RowLayout& row, const std::wstring& key) {
    // The row stays lit while the pointer is on its button. With buttons on
    // the rows, a row only opens to ask for a network key, so it is lit but
    // does not look pressed.
    bool clickable = !g_settings.quickButtons || row.expanded;
    float hover = HoverAmount(L"row:" + key, Hovered(Hit::Row, row.item) ||
                                             Hovered(Hit::Quick, row.item));
    float pressed = clickable && Pressed(Hit::Row, row.item) ? 0.6f : 0.0f;
    COLORREF base = row.expanded ? g_theme.panel : g_theme.background;
    float highlight = (row.expanded ? hover * 0.6f : hover) + pressed;
    DrawSurface(dc, row.rect, SurfaceRadius(8), base, highlight);
    return SurfaceColor(base, highlight);
}

void DrawRowProgress(HDC dc, const RowLayout& row) {
    // It stops short of the row's button.
    int right = IsRectEmpty(&row.quick) ? row.rect.right - Scale(16) : row.status.right;
    RECT bar = {row.name.left, row.rect.top + RowHeight() - Scale(6), right,
                row.rect.top + RowHeight() - Scale(3)};
    DrawProgress(dc, bar, g_theme.accent);
}

void DrawNetworkRow(HDC dc, const RowLayout& row, const WifiNetwork& network) {
    COLORREF surface = DrawRowBase(dc, row, network.key);
    // The full signal glyph, faint, under the bars that show its strength.
    COLORREF base = row.expanded ? g_theme.panel : g_theme.background;
    PCWSTR bars = SignalGlyph(network.signal);
    if (bars[0] != L'\uE701') {
        DrawGlyph(dc, L"\uE701", row.icon, MixColor(g_theme.text, base, 0.72f), g_iconFont);
    }
    DrawGlyph(dc, bars, row.icon, g_theme.text, g_iconFont);
    if (network.secured) {
        int size = Scale(14);
        RECT lock = {row.icon.right - size + Scale(2), row.icon.bottom - size - Scale(2),
                     row.icon.right + Scale(2), row.icon.bottom - Scale(2)};
        // Cut the lock out of the signal arcs, as Windows does.
        RECT gap = lock;
        InflateRect(&gap, -Scale(2), -Scale(1));
        FillRounded(dc, gap, Scale(3), surface);
        DrawGlyph(dc, L"\uE72E", lock, g_theme.text, g_badgeFont);
    }

    DrawLabel(dc, network.ssid, row.name, g_bodyFont, g_theme.text,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    const PendingAction* pending = FindPending(network.key);
    auto error = g_rowErrors.find(network.key);
    std::wstring status;
    COLORREF statusColor = g_theme.secondaryText;
    if (pending) {
        status = pending->connect ? L"Connecting\u2026" : L"Disconnecting\u2026";
    } else if (error != g_rowErrors.end()) {
        status = error->second;
        statusColor = g_theme.critical;
    } else if (network.key == g_entryKey) {
        status = L"Enter the network security key";
    } else if (network.connected) {
        status = network.secured ? L"Connected, secured" : L"Connected";
    } else if (!network.profile.empty()) {
        // Connected to before.
        status = network.secured ? L"Saved, secured" : L"Saved";
    } else {
        status = network.secured ? L"Secured" : L"Open";
    }
    DrawLabel(dc, status, row.status, g_smallFont, statusColor,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if (pending) DrawRowProgress(dc, row);
    DrawButton(dc, row.quick, row.quickText, false, Hit::Quick, row.item,
               !pending || pending->connect);
    if (!row.expanded) return;

    DrawEntryFrame(dc, row);
    if (!IsRectEmpty(&row.checkbox)) DrawCheckbox(dc, row, g_autoConnect);
    if (!IsRectEmpty(&row.note)) {
        DrawLabel(dc, L"Opens the Windows network list", row.note, g_smallFont,
                  g_theme.secondaryText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    bool idle = !pending;
    DrawButton(dc, row.primary, row.primaryText, true, Hit::Primary, row.item, idle);
    DrawButton(dc, row.secondary, row.secondaryText, false, Hit::Secondary, row.item,
               idle || row.secondaryText == L"Cancel");
}

std::wstring PairingStatus(const std::wstring& key) {
    using enumeration::DevicePairingKinds;
    if (g_prompt.key == key) {
        switch (g_prompt.kind) {
            case DevicePairingKinds::ConfirmPinMatch: return L"Check that the device shows this PIN";
            case DevicePairingKinds::DisplayPin: return L"Enter this PIN on the device";
            case DevicePairingKinds::ProvidePin: return L"Enter the PIN for this device";
            default: break;
        }
    }
    return L"Pairing\u2026";
}

void DrawNearbyRow(HDC dc, const RowLayout& row, const PairedDevice& device) {
    DrawRowBase(dc, row, device.key);
    DrawGlyph(dc, device.glyph, row.icon, IconColor(), g_iconFont);
    DrawLabel(dc, device.name, row.name, g_bodyFont, g_theme.text,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    const PendingAction* pending = FindPending(device.key);
    auto error = g_rowErrors.find(device.key);
    std::wstring status = L"Ready to pair";
    COLORREF statusColor = g_theme.secondaryText;
    if (pending) {
        status = PairingStatus(device.key);
    } else if (error != g_rowErrors.end()) {
        status = error->second;
        statusColor = g_theme.critical;
    }
    DrawLabel(dc, status, row.status, g_smallFont, statusColor,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if (pending) DrawRowProgress(dc, row);
    // Only one device can pair at a time.
    bool pairing = std::any_of(g_pending.begin(), g_pending.end(),
        [](const PendingAction& action) { return IsNearbyKey(action.key); });
    DrawButton(dc, row.quick, row.quickText, false, Hit::Quick, row.item,
               pending || (!pairing && RadioOn(1)));
    if (!row.expanded) return;
    if (!IsRectEmpty(&row.note) && g_prompt.key == device.key) {
        DrawLabel(dc, g_prompt.pin, row.note, g_titleFont, g_theme.text,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    DrawEntryFrame(dc, row);
    bool asked = g_prompt.key == device.key && Asking();
    DrawButton(dc, row.primary, row.primaryText, true, Hit::Primary, row.item,
               asked || (!pairing && RadioOn(1)));
    DrawButton(dc, row.secondary, row.secondaryText, false, Hit::Secondary, row.item);
}

void DrawDeviceRow(HDC dc, const RowLayout& row, const PairedDevice& device) {
    if (device.nearby) {
        DrawNearbyRow(dc, row, device);
        return;
    }
    DrawRowBase(dc, row, device.key);
    DrawGlyph(dc, device.glyph, row.icon, device.connected ? g_theme.text : IconColor(), g_iconFont);
    DrawLabel(dc, device.name, row.name, g_bodyFont, g_theme.text,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    const PendingAction* pending = FindPending(device.key);
    auto error = g_rowErrors.find(device.key);
    std::wstring status;
    COLORREF statusColor = g_theme.secondaryText;
    if (pending) {
        status = pending->remove ? L"Removing\u2026"
               : pending->connect ? L"Connecting\u2026" : L"Disconnecting\u2026";
    } else if (error != g_rowErrors.end()) {
        status = error->second;
        statusColor = g_theme.critical;
    } else if (device.connected) {
        status = L"Connected";
        if (device.battery >= 0) {
            status += L"  \u00B7  " + std::to_wstring(device.battery) + L"% battery";
        }
    } else {
        status = L"Paired";
    }
    DrawLabel(dc, status, row.status, g_smallFont, statusColor,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if (pending) DrawRowProgress(dc, row);
    DrawButton(dc, row.quick, row.quickText, false, Hit::Quick, row.item,
               pending ? pending->connect : RadioOn(1));
    if (!row.expanded) return;
    if (!IsRectEmpty(&row.note)) {
        DrawLabel(dc, L"Connects by itself, or from Settings", row.note, g_smallFont,
                  g_theme.secondaryText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    bool idle = !pending && RadioOn(1);
    DrawButton(dc, row.primary, row.primaryText, true, Hit::Primary, row.item, idle);
    DrawButton(dc, row.secondary, row.secondaryText, false, Hit::Secondary, row.item,
               idle || row.secondaryText == L"Settings" || row.secondaryText == L"Cancel");
}

// Shown when there is nothing to list under the second heading.
std::wstring NothingAvailableMessage() {
    if (g_page == Page::Wifi) {
        if (g_scanSince) return L"Looking for networks\u2026";
        return WaitingForRefresh() ? L"Click refresh to look for networks."
                                   : L"No other networks found.";
    }
    if (g_state.searching) return L"Looking for devices\u2026";
    if (WaitingForRefresh()) return L"Click refresh to look for devices.";
    return L"Put a device in pairing mode to see it here.";
}

std::wstring EmptyListMessage() {
    if (!g_state.loaded) return L"Loading\u2026";
    if (g_page == Page::Wifi) {
        switch (g_state.wifi) {
            case RadioStatus::Missing: return L"No Wi-Fi adapter found.";
            case RadioStatus::On:
                if (WifiBlocked()) {
                    return L"Windows only shows Wi-Fi networks to apps that can use your "
                           L"location. Turn on location access for desktop apps to see them.";
                }
                if (g_scanSince) return L"Looking for networks\u2026";
                return WaitingForRefresh() ? L"Click refresh to look for networks."
                                           : L"No networks found.";
            default: return L"Wi-Fi is turned off.";
        }
    }
    switch (g_state.bluetooth) {
        case RadioStatus::Missing: return L"No Bluetooth adapter found.";
        case RadioStatus::On:
            if (!g_state.devices.empty() || !g_state.nearby.empty()) {
                return L"All devices are hidden.";
            }
            return NothingAvailableMessage();
        default: return L"Bluetooth is turned off.";
    }
}

void DrawFooterLink(HDC dc, const RECT& rect, const std::wstring& text, Hit kind,
                    UINT alignment) {
    float hover = HoverAmount(L"footer" + std::to_wstring(static_cast<int>(kind)), Hovered(kind));
    DrawSurface(dc, rect, SurfaceRadius(4), g_theme.background,
                hover + (Pressed(kind) ? 0.6f : 0.0f));
    DrawHoverBorder(dc, rect, SurfaceRadius(4), hover, Pressed(kind));
    RECT label = rect;
    InflateRect(&label, -Scale(12), 0);
    DrawLabel(dc, text, label, g_bodyFont, g_theme.text,
              alignment | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}

void RenderContents(HDC dc, const RECT& client, const Layout& layout) {
    if (g_paintMatte >= 0) {
        FillSolidRect(dc, client, g_paintMatte ? RGB(255, 255, 255) : RGB(0, 0, 0));
        DrawWindowSurface(dc, client);
    } else {
        FillSolidRect(dc, client, g_theme.background);
    }

    if (!IsRectEmpty(&layout.title)) {
        DrawLabel(dc, L"Wireless", layout.title, g_titleFont, g_theme.text,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
    if (!IsRectEmpty(&layout.close)) {
        float closeHover = HoverAmount(L"close", Hovered(Hit::Close));
        DrawSurface(dc, layout.close, SurfaceRadius(4), g_theme.background,
                    closeHover + (Pressed(Hit::Close) ? 0.6f : 0.0f));
        DrawHoverBorder(dc, layout.close, SurfaceRadius(4), closeHover, Pressed(Hit::Close));
        DrawGlyph(dc, L"\uE8BB", layout.close, IconColor());
    }

    DrawTile(dc, layout, 0);
    DrawTile(dc, layout, 1);

    bool wifiPage = g_page == Page::Wifi;
    int outsideList = SaveDC(dc);
    IntersectClipRect(dc, layout.list.left, layout.list.top, layout.list.right, layout.list.bottom);
    if (!IsRectEmpty(&layout.section)) {
        DrawLabel(dc, layout.sectionText, layout.section, g_smallFont, g_theme.secondaryText,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
    if (!IsRectEmpty(&layout.available)) {
        DrawLabel(dc, layout.availableText, layout.available, g_smallFont, g_theme.secondaryText,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
    if (!IsRectEmpty(&layout.availableMessage)) {
        DrawLabel(dc, NothingAvailableMessage(), layout.availableMessage, g_smallFont,
                  g_theme.secondaryText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    if (RadioOn(wifiPage ? 0 : 1) && !IsRectEmpty(&layout.scan)) {
        bool sayNone = layout.noneAvailable && IsRectEmpty(&layout.availableMessage);
        std::wstring status;
        if (wifiPage) {
            if (g_scanSince) {
                status = L"Scanning\u2026";
            } else if (sayNone) {
                status = WaitingForRefresh() ? L"Refresh" : L"No other networks";
            }
        } else if (g_state.searching) {
            status = L"Searching\u2026";
        } else if (sayNone) {
            status = WaitingForRefresh() ? L"Refresh" : L"No devices found";
        }
        if (!status.empty()) {
            int right = layout.scan.left;
            if (IsCompact() && !IsRectEmpty(&layout.settings)) right = layout.settings.left;
            RECT text = {layout.section.left, layout.scan.top, right - Scale(4),
                         layout.scan.bottom};
            DrawLabel(dc, status, text, g_smallFont, g_theme.secondaryText,
                      DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        }
        float hover = HoverAmount(L"scan", Hovered(Hit::Scan));
        DrawSurface(dc, layout.scan, SurfaceRadius(4), g_theme.background,
                    hover + (Pressed(Hit::Scan) ? 0.6f : 0.0f));
        DrawHoverBorder(dc, layout.scan, SurfaceRadius(4), hover, Pressed(Hit::Scan));
        DrawGlyph(dc, L"\uE72C", layout.scan, IconColor());
    }
    if (IsCompact() && !IsRectEmpty(&layout.settings)) {
        float hover = HoverAmount(L"settings", Hovered(Hit::Settings));
        DrawSurface(dc, layout.settings, SurfaceRadius(4), g_theme.background,
                    hover + (Pressed(Hit::Settings) ? 0.6f : 0.0f));
        DrawHoverBorder(dc, layout.settings, SurfaceRadius(4), hover, Pressed(Hit::Settings));
        DrawGlyph(dc, L"\uE713", layout.settings, IconColor());
    }

    if (!IsRectEmpty(&layout.message)) {
        DrawLabel(dc, EmptyListMessage(), layout.message, g_bodyFont, g_theme.secondaryText,
                  DT_CENTER | DT_VCENTER | DT_WORDBREAK);
    }
    std::vector<std::wstring> keys = ListKeys();
    for (const auto& row : layout.rows) {
        if (row.item < 0 || row.item >= static_cast<int>(keys.size())) continue;
        if (row.rect.bottom <= layout.list.top || row.rect.top >= layout.list.bottom) continue;
        if (wifiPage) {
            if (const WifiNetwork* network = FindNetwork(keys[row.item])) {
                DrawNetworkRow(dc, row, *network);
            }
        } else if (const PairedDevice* device = FindDevice(keys[row.item])) {
            DrawDeviceRow(dc, row, *device);
        }
    }
    RestoreDC(dc, outsideList);

    if (!IsRectEmpty(&layout.scrollThumb)) {
        // Thin until the pointer is on it, as in Windows.
        bool held = g_scrollDrag >= 0;
        float hover = HoverAmount(L"scrollbar", held || Hovered(Hit::ScrollBar));
        RECT thumb = layout.scrollThumb;
        thumb.right -= Scale(3);
        thumb.left = thumb.right - Scale(2) - static_cast<int>(Scale(3) * hover);
        FillRounded(dc, thumb, Scale(3), MixColor(g_theme.secondaryText, g_theme.background,
                                                  held ? 0.1f : 0.35f));
    }

    if (IsCompact()) return;
    FillSolidRect(dc, layout.footerLine, SurfaceColor(g_theme.background, 2.0f));
    DrawFooterLink(dc, layout.settings, SettingsLinkText(), Hit::Settings, DT_LEFT);
}

// ---------------------------------------------------------------------------
// Painting and flyout motion.

struct PixelBuffer {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    DWORD* pixels = nullptr;
    int width = 0, height = 0;
    void Reset() {
        if (dc && previous) SelectObject(dc, previous);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
        dc = nullptr; bitmap = nullptr; previous = nullptr; pixels = nullptr;
        width = height = 0;
    }
    bool Ensure(int w, int h) {
        if (dc && width == w && height == h) return true;
        Reset();
        if (w <= 0 || h <= 0) return false;
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = w;
        info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        dc = CreateCompatibleDC(nullptr);
        if (!bitmap || !bits || !dc) { Reset(); return false; }
        previous = SelectObject(dc, bitmap);
        if (!previous || previous == HGDI_ERROR) { previous = nullptr; Reset(); return false; }
        pixels = static_cast<DWORD*>(bits);
        width = w; height = h;
        return true;
    }
};
PixelBuffer g_blackFrame, g_whiteFrame;

DWORD RecoverPixelAlpha(DWORD black, DWORD white) {
    // Only surfaces differ between the two mattes; anything else is opaque.
    if ((black & 0x00FFFFFFu) == (white & 0x00FFFFFFu)) {
        return 0xFF000000u | (black & 0x00FFFFFFu);
    }
    int transparency = 0;
    for (int shift : {0, 8, 16}) {
        int difference = static_cast<int>((white >> shift) & 255) -
                         static_cast<int>((black >> shift) & 255);
        transparency = std::max(transparency, difference);
    }
    DWORD alpha = 255 - ClampInt(transparency, 0, 255);
    DWORD result = alpha << 24;
    for (int shift : {0, 8, 16}) {
        result |= std::min<DWORD>((black >> shift) & 255UL, alpha) << shift;
    }
    return result;
}

void SetPaintTimer(HWND hWnd, UINT interval) {
    if (g_paintTimerInterval == interval) return;
    if (!interval) {
        KillTimer(hWnd, TIMER_FRAME);
        g_paintTimerInterval = 0;
    } else if (SetTimer(hWnd, TIMER_FRAME, interval, nullptr)) {
        g_paintTimerInterval = interval;
    }
}

void UpdatePaintTimer(HWND hWnd) {
    if (!IsWindowVisible(hWnd)) return;
    bool moving = g_openTime || g_closeTime;
    // Progress bars also run with animations off, but more slowly.
    bool busy = g_frameAnimating;
    SetPaintTimer(hWnd, moving || (busy && g_motionEnabled) ? 16 : busy ? 100 : 0);
}

// Microseconds from a steady high-resolution clock.
ULONGLONG AnimationClock() {
    static const LONGLONG frequency = [] {
        LARGE_INTEGER value;
        QueryPerformanceFrequency(&value);
        return value.QuadPart;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return static_cast<ULONGLONG>(counter.QuadPart / frequency * 1000000 +
                                  counter.QuadPart % frequency * 1000000 / frequency);
}

// Call after presenting a frame. While something moves, wait for the
// compositor to show this frame and then ask for the next one. The timer is
// too coarse to follow the display's refresh rate.
void PaceAnimation(HWND hWnd) {
    if (g_openWarmup) {
        // The first frame after opening is slow, and was presented fully
        // transparent. Start the animation only now.
        g_openWarmup = false;
        if (g_openTime) g_openTime = AnimationClock();
    }
    if (!g_motionEnabled || !(g_frameAnimating || g_openTime || g_closeTime) ||
        !IsWindowVisible(hWnd)) {
        g_pacedSince = 0;
        return;
    }
    ULONGLONG now = AnimationClock();
    if (!g_pacedSince) g_pacedSince = now;
    if (now - g_pacedSince < 2000000 && SUCCEEDED(DwmFlush())) {
        InvalidateRect(hWnd, nullptr, FALSE);
    }
}

// Windows 11's entrance curve, cubic-bezier(0, 0, 0, 1). Its exit curve is
// the same motion run backwards.
float EntranceEase(float progress) {
    float t = std::cbrt(progress);
    return t * t * (3.0f - 2.0f * t);
}

struct FlyoutFrame {
    float offset; // Distance from the resting place, towards the taskbar.
    float opacity;
    bool finished;
};

// The taskbar flyouts of Windows 11 slide all the way out from the taskbar's
// edge and back again, without fading. Those of Windows 10 fade in while they
// slide a short distance, and close without an animation (see HideFlyout).
FlyoutFrame FlyoutFrameAt(ULONGLONG now) {
    bool closing = g_closeTime != 0;
    bool windows10 = g_settings.windows10Style;
    ULONGLONG start = closing ? g_closeTime : g_openTime;
    float offset = closing ? static_cast<float>(g_slideTravel) : 0.0f;
    if (!start || !g_motionEnabled) return {offset, 1.0f, true};
    float duration = closing ? 167000.0f : windows10 ? 370000.0f : 250000.0f;
    float progress = now > start ? Clamp01(static_cast<float>(now - start) / duration) : 0.0f;
    float eased = closing ? 1.0f - EntranceEase(1.0f - progress)
        : windows10 ? 1.0f - std::pow(1.0f - progress, 5.0f)
        : EntranceEase(progress);
    return {g_slideStart + (offset - g_slideStart) * eased,
            g_fadeStart + (1.0f - g_fadeStart) * eased, progress >= 1.0f};
}

// The part of the flyout that shows when it is `offset` pixels away from its
// resting place, and where that part starts within the flyout.
RECT FlyoutBounds(float offset, POINT* origin) {
    int shift = static_cast<int>(std::lround(offset));
    RECT whole = g_restRect;
    OffsetRect(&whole, 0, g_slideFromAbove ? -shift : shift);
    RECT shown = whole;
    if (!IntersectRect(&shown, &whole, &g_slideClip)) shown = whole;
    *origin = {shown.left - whole.left, shown.top - whole.top};
    return shown;
}

POINT PlaceFlyoutFrame(HWND hWnd, const FlyoutFrame& frame) {
    POINT origin{};
    RECT bounds = FlyoutBounds(frame.offset, &origin);
    SetWindowPos(hWnd, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
                 bounds.bottom - bounds.top, SWP_NOZORDER | SWP_NOACTIVATE);
    g_slideOffset = frame.offset;
    g_fadeOpacity = frame.opacity;
    return origin;
}

void RestFlyoutWindow(HWND hWnd) {
    UINT flags = SWP_NOOWNERZORDER | SWP_NOACTIVATE;
    if (IsRectEmpty(&g_restRect)) flags |= SWP_NOMOVE | SWP_NOSIZE;
    SetWindowPos(hWnd, HWND_TOPMOST, g_restRect.left, g_restRect.top,
                 g_restRect.right - g_restRect.left, g_restRect.bottom - g_restRect.top, flags);
}

void PositionEntry(HWND owner);

void SettleFlyout(HWND hWnd) {
    g_openTime = 0;
    g_openWarmup = false;
    g_slideOffset = 0.0f;
    g_fadeOpacity = 1.0f;
    RestFlyoutWindow(hWnd);
    PositionEntry(hWnd);
    InvalidateRect(hWnd, nullptr, FALSE);
}

void CompleteHide(HWND hWnd);
void HideFlyout(HWND hWnd);

void FinishFlyoutMotion(HWND hWnd) {
    if (g_closeTime) {
        CompleteHide(hWnd);
    } else if (g_openTime) {
        SettleFlyout(hWnd);
    }
}

void RunQueuedClose(HWND hWnd) {
    if (g_closeQueued && !g_openTime) {
        g_closeQueued = false;
        HideFlyout(hWnd);
    }
}

RECT FlyoutContentRect(HWND hWnd) {
    RECT rect{};
    if (g_openTime || g_closeTime) {
        rect.right = g_restRect.right - g_restRect.left;
        rect.bottom = g_restRect.bottom - g_restRect.top;
    } else {
        GetClientRect(hWnd, &rect);
    }
    return rect;
}

bool FlyoutOpen(HWND hWnd) {
    return IsWindowVisible(hWnd) && !g_closeTime;
}

void UpdateMotionPreference(HWND hWnd) {
    BOOL enabled = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0);
    g_motionEnabled = g_settings.animations && enabled;
    if (!g_motionEnabled) FinishFlyoutMotion(hWnd);
}

void RenderFrame(HDC dc, const RECT& client) {
    Layout layout = BuildLayout();
    RenderContents(dc, client, layout);
}

bool PaintTransparentFlyout(HWND window, const RECT& client, ULONGLONG now, bool reuse = false) {
    if (!reuse) {
        g_frameRenderTime = 0;
        if (!g_blackFrame.Ensure(client.right, client.bottom) ||
            !g_whiteFrame.Ensure(client.right, client.bottom)) return false;
        // GDI does not preserve alpha. Draw the same scene against black and
        // white mattes to recover per-pixel coverage.
        g_paintMatte = 0;
        RenderFrame(g_blackFrame.dc, client);
        g_paintMatte = 1;
        RenderFrame(g_whiteFrame.dc, client);
        g_paintMatte = -1;
        GdiFlush();
        size_t count = static_cast<size_t>(client.right) * client.bottom;
        for (size_t i = 0; i < count; ++i) {
            g_blackFrame.pixels[i] = RecoverPixelAlpha(g_blackFrame.pixels[i],
                                                       g_whiteFrame.pixels[i]);
        }
        g_frameRenderTime = now;
    }
    POINT origin{};
    SIZE size{client.right, client.bottom};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!g_openTime && !g_closeTime) {
        BOOL drawn = UpdateLayeredWindow(window, nullptr, nullptr, &size, g_blackFrame.dc,
                                         &origin, 0, &blend, ULW_ALPHA);
        SyncCornerBackdrop(window);
        return drawn != FALSE;
    }
    FlyoutFrame frame = FlyoutFrameAt(now);
    RECT bounds = FlyoutBounds(frame.offset, &origin);
    POINT position{bounds.left, bounds.top};
    size = {bounds.right - bounds.left, bounds.bottom - bounds.top};
    // The first frame after opening stays invisible; see PaceAnimation.
    blend.SourceConstantAlpha = g_openWarmup ? 0 : static_cast<BYTE>(255.0f * Clamp01(frame.opacity));
    BOOL result = UpdateLayeredWindow(window, nullptr, &position, &size, g_blackFrame.dc,
                                     &origin, 0, &blend, ULW_ALPHA);
    PlaceCornerBackdrop(window, bounds, origin, {client.right, client.bottom},
                        blend.SourceConstantAlpha / 255.0f);
    g_slideOffset = frame.offset;
    g_fadeOpacity = frame.opacity;
    if (g_openTime && frame.finished && !g_openWarmup) SettleFlyout(window);
    return result != FALSE;
}

void HandlePointerMove(HWND hWnd, POINT point);

// Moves the list one step towards its scroll target. Called once per frame.
void AdvanceListScroll(HWND hWnd) {
    if (g_scrollY == g_scrollTarget) return;
    if (std::lround(g_scrollExact) != g_scrollY) g_scrollExact = static_cast<float>(g_scrollY);
    float target = static_cast<float>(g_scrollTarget);
    g_scrollExact = EaseTowards(g_scrollExact, target, 16.0f);
    if (std::abs(g_scrollExact - target) < 0.5f) g_scrollExact = target;
    g_scrollY = static_cast<int>(std::lround(g_scrollExact));
    g_frameAnimating |= g_scrollY != g_scrollTarget;
    PositionEntry(hWnd);
    // A different row is under the pointer now.
    POINT cursor = {};
    GetCursorPos(&cursor);
    ScreenToClient(hWnd, &cursor);
    HandlePointerMove(hWnd, cursor);
}

void PaintFlyout(HWND hWnd) {
    ULONGLONG now = AnimationClock();
    if (g_openWarmup && g_openTime) g_openTime = now;
    if (g_closeTime && FlyoutFrameAt(now).finished) {
        ValidateRect(hWnd, nullptr);
        CompleteHide(hWnd);
        return;
    }
    bool transparent = LayeredFlyout();
    if (transparent && g_closeTime && g_frameRenderTime && g_blackFrame.dc) {
        // A closing flyout reuses its last frame, which is cheap to move.
        RECT content = FlyoutContentRect(hWnd);
        if (g_blackFrame.width == content.right && g_blackFrame.height == content.bottom &&
            PaintTransparentFlyout(hWnd, content, now, true)) {
            ValidateRect(hWnd, nullptr);
            PaceAnimation(hWnd);
            return;
        }
    }
    g_frameAnimating = false;
    g_frameSeconds = g_lastPaintTime
        ? std::min(0.05f, static_cast<float>(now - g_lastPaintTime) / 1000000.0f) : 0.016f;
    g_lastPaintTime = now;
    AdvanceListScroll(hWnd);
    if (g_hoverAmounts.size() > 512) g_hoverAmounts.clear();
    POINT origin{};
    bool arrived = false;
    if (!transparent && (g_openTime || g_closeTime)) {
        FlyoutFrame frame = FlyoutFrameAt(now);
        origin = PlaceFlyoutFrame(hWnd, frame);
        arrived = g_openTime && frame.finished && !g_openWarmup;
    }
    PAINTSTRUCT paint;
    HDC windowDc = BeginPaint(hWnd, &paint);
    RECT client = FlyoutContentRect(hWnd);
    if (client.right <= 0 || client.bottom <= 0) { EndPaint(hWnd, &paint); return; }
    if (transparent) {
        if (PaintTransparentFlyout(hWnd, client, now)) {
            UpdatePaintTimer(hWnd);
            EndPaint(hWnd, &paint);
            RunQueuedClose(hWnd);
            PaceAnimation(hWnd);
            return;
        }
        Wh_Log(L"WirelessQuickSettings: transparent rendering failed, error %lu", GetLastError());
        g_transparencyFailed = true;
        ApplyTransparencyStyle(hWnd);
        ApplyWindowFrame(hWnd);
    }
    HideCornerBackdrop();
    g_paintMatte = -1;
    HDC dc = CreateCompatibleDC(windowDc);
    HBITMAP bitmap = CreateCompatibleBitmap(windowDc, client.right, client.bottom);
    if (!dc || !bitmap) {
        if (dc) DeleteDC(dc);
        if (bitmap) DeleteObject(bitmap);
        EndPaint(hWnd, &paint);
        return;
    }
    HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
    RenderFrame(dc, client);
    BitBlt(windowDc, 0, 0, client.right - origin.x, client.bottom - origin.y, dc,
           origin.x, origin.y, SRCCOPY);
    SelectObject(dc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(dc);
    UpdatePaintTimer(hWnd);
    EndPaint(hWnd, &paint);
    if (arrived) SettleFlyout(hWnd);
    RunQueuedClose(hWnd);
    PaceAnimation(hWnd);
}

bool GetTrayIconRect(RECT* rect) {
    NOTIFYICONIDENTIFIER identifier = {};
    identifier.cbSize = sizeof(identifier);
    identifier.hWnd = g_hWnd.load();
    identifier.uID = TRAY_ICON_ID;
    if (g_trayUsesGuid) identifier.guidItem = FLYOUT_TRAY_GUID;
    return SUCCEEDED(Shell_NotifyIconGetRect(&identifier, rect));
}

void PositionFlyout(HWND hWnd) {
    RECT anchor = {};
    if (!GetTrayIconRect(&anchor)) {
        POINT cursor = {};
        GetCursorPos(&cursor);
        anchor = {cursor.x, cursor.y, cursor.x + 1, cursor.y + 1};
    }
    HMONITOR monitor = MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info = {sizeof(info)};
    GetMonitorInfoW(monitor, &info);

    // The taskbar flyouts of Windows 10 sit directly on the taskbar. Those of
    // Windows 11 keep the same gap from the screen's edge as from the taskbar.
    int gap = g_settings.windows10Style ? 0 : Scale(12);
    g_availableRows = RowsForHeight(info.rcWork.bottom - info.rcWork.top - 2 * gap);
    Layout layout = BuildLayout();
    int width = layout.width;
    int height = layout.height;
    int x = (anchor.left + anchor.right - width) / 2;
    int y = anchor.top - height - gap;
    if (y < info.rcWork.top) y = anchor.bottom + gap;
    x = ClampInt(x, info.rcWork.left + gap,
                 std::max<int>(info.rcWork.left + gap, info.rcWork.right - width - gap));
    y = ClampInt(y, info.rcWork.top, std::max(info.rcWork.top, info.rcWork.bottom - height));

    // The flyout slides out from the taskbar's edge and is cut off there.
    g_restRect = {x, y, x + width, y + height};
    g_slideFromAbove = y + height / 2 > (anchor.top + anchor.bottom) / 2;
    int edge = g_slideFromAbove
        ? std::max<int>(info.rcWork.top, std::min<int>(y, anchor.bottom))
        : std::min<int>(info.rcWork.bottom, std::max<int>(y + height, anchor.top));
    g_slideClip = {LONG_MIN / 2, LONG_MIN / 2, LONG_MAX / 2, LONG_MAX / 2};
    (g_slideFromAbove ? g_slideClip.top : g_slideClip.bottom) = edge;
    // Windows cannot round the corners of a window only a few pixels tall,
    // so a strip of the flyout stays put.
    // A closed flyout is past that edge: all of it in the Windows 11 style, a
    // short way in the Windows 10 style.
    int hidden = g_slideFromAbove ? y + height - edge : edge - y;
    int travel = g_settings.windows10Style ? Scale(50) : hidden;
    g_slideTravel = std::max(std::min(travel, hidden - Scale(20)), 0);
    if (g_openTime || g_closeTime) return;

    RECT current = {};
    if (!GetWindowRect(hWnd, &current) || current.left != x || current.top != y ||
        current.right - current.left != width || current.bottom - current.top != height) {
        SetWindowPos(hWnd, HWND_TOPMOST, x, y, width, height, SWP_NOOWNERZORDER | SWP_NOACTIVATE);
    }
    PositionEntry(hWnd);
}

// ---------------------------------------------------------------------------
// The network security key entry. A separate owned popup keeps the native
// edit control visible over the layered window.

void DestroyEntry(HWND owner, bool returnFocus) {
    g_entryKey.clear();
    if (!g_entry) return;
    HWND entry = g_entry;
    g_entry = nullptr;
    g_entryEdit = nullptr;
    DestroyWindow(entry);
    if (returnFocus && IsWindowVisible(owner)) SetFocus(owner);
}

RECT EntryRect() {
    Layout layout = BuildLayout();
    for (const auto& row : layout.rows) {
        if (IsRectEmpty(&row.edit)) continue;
        // The list can't clip a window, so hide it when it is scrolled partly
        // out.
        bool shows = row.edit.top >= layout.list.top && row.edit.bottom <= layout.list.bottom;
        return shows ? row.edit : RECT{};
    }
    return {};
}

void PositionEntry(HWND owner) {
    if (!g_entry) return;
    RECT rect = EntryRect();
    if (IsRectEmpty(&rect) || g_openTime || g_closeTime) {
        ShowWindow(g_entry, SW_HIDE);
        return;
    }
    // Inside its frame, clear of the border and underline.
    InflateRect(&rect, -Scale(8), -Scale(4));
    rect.bottom -= Scale(1);
    POINT origin{rect.left, rect.top};
    ClientToScreen(owner, &origin);
    SetWindowPos(g_entry, HWND_TOPMOST, origin.x, origin.y, rect.right - rect.left,
                 rect.bottom - rect.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    RECT client{};
    GetClientRect(g_entry, &client);
    HDC dc = GetDC(g_entryEdit);
    int lineHeight = Scale(20);
    if (dc) {
        HGDIOBJ old = SelectObject(dc, g_entryFont);
        TEXTMETRICW metrics{};
        if (GetTextMetricsW(dc, &metrics)) lineHeight = metrics.tmHeight + Scale(2);
        SelectObject(dc, old);
        ReleaseDC(g_entryEdit, dc);
    }
    int top = std::max(0, (static_cast<int>(client.bottom) - lineHeight) / 2);
    SetWindowPos(g_entryEdit, nullptr, 0, top, client.right, lineHeight,
                 SWP_NOZORDER | SWP_NOACTIVATE);
}

LRESULT CALLBACK EntryProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    HWND owner = GetWindow(window, GW_OWNER);
    switch (message) {
        case WM_SETFOCUS:
            if (g_entryEdit) SetFocus(g_entryEdit);
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE && g_settings.closeWhenFocusIsLost) {
                SetTimer(owner, TIMER_CHECK_FOCUS, 150, nullptr);
            }
            break;
        case WM_CTLCOLOREDIT: {
            HDC dc = reinterpret_cast<HDC>(wParam);
            COLORREF fill = g_lightTheme ? RGB(255, 255, 255) : RGB(31, 33, 38);
            SetTextColor(dc, g_theme.text);
            SetBkColor(dc, fill);
            SetDCBrushColor(dc, fill);
            return reinterpret_cast<LRESULT>(GetStockObject(DC_BRUSH));
        }
        case WM_ERASEBKGND: {
            RECT rect{};
            GetClientRect(window, &rect);
            HDC dc = reinterpret_cast<HDC>(wParam);
            SetDCBrushColor(dc, g_lightTheme ? RGB(255, 255, 255) : RGB(31, 33, 38));
            FillRect(dc, &rect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
            return 1;
        }
        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

// Asks for a network security key, or for a device's PIN.
void BeginEntry(HWND owner, const std::wstring& key, bool pin = false) {
    DestroyEntry(owner, false);
    g_entryKey = key;
    g_expandedKey = key;
    g_scrollToKey = key;
    HINSTANCE instance = GetModuleHandleW(nullptr);
    PCWSTR cue = pin ? L"PIN" : L"Network security key";
    g_entry = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, ENTRY_CLASS, cue, WS_POPUP,
                              0, 0, 10, 10, owner, nullptr, instance, nullptr);
    if (!g_entry) {
        g_entryKey.clear();
        return;
    }
    g_entryEdit = CreateWindowExW(0, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | (pin ? 0 : ES_PASSWORD) | ES_AUTOHSCROLL, 0, 0, 10, 10, g_entry,
        nullptr, instance, nullptr);
    if (!g_entryEdit) {
        DestroyEntry(owner, false);
        return;
    }
    SendMessageW(g_entryEdit, EM_SETLIMITTEXT, pin ? 16 : 64, 0);
    SendMessageW(g_entryEdit, WM_SETFONT, reinterpret_cast<WPARAM>(g_entryFont), TRUE);
    SendMessageW(g_entryEdit, EM_SETCUEBANNER, TRUE, reinterpret_cast<LPARAM>(cue));
    PositionFlyout(owner);
    PositionEntry(owner);
    SetFocus(g_entryEdit);
}

std::wstring EntryText() {
    if (!g_entryEdit) return {};
    int length = GetWindowTextLengthW(g_entryEdit);
    std::wstring text(length + 1, L'\0');
    GetWindowTextW(g_entryEdit, text.data(), length + 1);
    text.resize(length);
    return text;
}

// ---------------------------------------------------------------------------
// Actions.

void KeepNotificationsAway();

void ResizeFlyout(HWND hWnd) {
    if (FlyoutOpen(hWnd) && !g_openTime) {
        PositionFlyout(hWnd);
        KeepNotificationsAway(); // A taller flyout can overlap one.
    }
    InvalidateRect(hWnd, nullptr, FALSE);
}

void OpenSystemPage(PCWSTR uri) {
    ShellExecuteW(nullptr, L"open", uri, nullptr, nullptr, SW_SHOWNORMAL);
}

// The device's node in Device Manager. A device keeps a node for every
// adapter it was paired through; only the current adapter's is present.
std::wstring DeviceInstanceId(const GUID& container) {
    std::wstring found;
    for (PCWSTR enumerator : {L"BTHENUM", L"BTHLE"}) {
        HDEVINFO set = SetupDiGetClassDevsW(nullptr, enumerator, nullptr,
                                            DIGCF_ALLCLASSES | DIGCF_PRESENT);
        if (set == INVALID_HANDLE_VALUE) continue;
        SP_DEVINFO_DATA data = {sizeof(data)};
        for (DWORD i = 0; found.empty() && SetupDiEnumDeviceInfo(set, i, &data); ++i) {
            WCHAR id[400] = {};
            DEVPROPTYPE type = 0;
            GUID value{};
            // The device itself, not one of the services it offers.
            if (SetupDiGetDeviceInstanceIdW(set, &data, id, ARRAYSIZE(id), nullptr) &&
                wcsstr(id, L"\\DEV_") &&
                SetupDiGetDevicePropertyW(set, &data, &kDeviceContainerProperty, &type,
                                          reinterpret_cast<PBYTE>(&value), sizeof(value),
                                          nullptr, 0) &&
                type == DEVPROP_TYPE_GUID && IsEqualGUID(value, container)) {
                found = id;
            }
        }
        SetupDiDestroyDeviceInfoList(set);
        if (!found.empty()) break;
    }
    return found;
}

// The device's properties in Device Manager, or Bluetooth settings.
void OpenDeviceProperties(HWND hWnd, const PairedDevice& device) {
    std::wstring id = DeviceInstanceId(device.container);
    if (id.empty()) {
        OpenSystemPage(L"ms-settings:bluetooth");
    } else {
        std::wstring arguments = L"devmgr.dll,DeviceProperties_RunDLL /DeviceID " + id;
        ShellExecuteW(nullptr, L"open", L"rundll32.exe", arguments.c_str(), nullptr,
                      SW_SHOWNORMAL);
    }
    HideFlyout(hWnd);
}

struct ProfileDialog {
    std::wstring profile;
    GUID adapter;
};

// The Wireless Network Properties dialog stays open until it is closed, so it
// has its own thread.
DWORD WINAPI ProfileDialogThread(LPVOID parameter) {
    std::unique_ptr<ProfileDialog> dialog(static_cast<ProfileDialog*>(parameter));
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    HMODULE module = LoadLibraryExW(L"wlanui.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto edit = module ? reinterpret_cast<WlanUIEditProfileFunction>(
                             GetProcAddress(module, "WlanUIEditProfile"))
                       : nullptr;
    WLAN_REASON_CODE reason = 0;
    if (!edit) {
        Wh_Log(L"WirelessQuickSettings: the network properties dialog is not available");
    } else if (DWORD result = edit(1, dialog->profile.c_str(), &dialog->adapter, nullptr,
                                   WLConnectionPage, nullptr, &reason)) {
        Wh_Log(L"WirelessQuickSettings: network properties failed: %lu, reason %lu", result, reason);
    }
    if (module) FreeLibrary(module);
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}

void OpenNetworkProperties(HWND hWnd, const WifiNetwork& network) {
    if (network.profile.empty()) return;
    auto* dialog = new ProfileDialog{network.profile, g_state.wifiAdapter};
    HANDLE thread = CreateThread(nullptr, 0, ProfileDialogThread, dialog, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        delete dialog;
    }
    HideFlyout(hWnd);
}

// Asks first, as Bluetooth settings does: a removed device has to be paired
// again before it can be used.
void RemoveDevice(HWND hWnd, const PairedDevice& device) {
    if (FindPending(device.key)) return;
    std::wstring question = L"Remove " + device.name + L"?" + L"\n\n" +
                            L"You'll need to pair it again to use it.";
    g_menuOpen = true;
    KillTimer(hWnd, TIMER_CHECK_FOCUS);
    int answer = MessageBoxW(hWnd, question.c_str(), L"Remove device",
                             MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
    g_menuOpen = false;
    if (!IsWindow(hWnd)) return;
    if (g_settings.closeWhenFocusIsLost && FlyoutOpen(hWnd)) {
        SetTimer(hWnd, TIMER_CHECK_FOCUS, 150, nullptr);
    }
    if (answer != IDYES) return;
    const PairedDevice* current = FindDevice(device.key);
    if (!current) return; // Gone while the question was open.
    Task task{TaskKind::RemoveDevice};
    task.device = *current;
    QueueTask(std::move(task));
    SetPending(current->key, false, true);
    InvalidateRect(hWnd, nullptr, FALSE);
}

// The Wi-Fi list scans for networks and the Bluetooth list searches for nearby
// devices while open. Either can be turned off, and then only the refresh
// button searches.
void ScanNetworks(HWND hWnd) {
    g_scanSince = GetTickCount64();
    SetTimer(hWnd, TIMER_SCAN, 6000, nullptr);
    QueueTask({TaskKind::Scan});
}

void UpdateNearbySearch() {
    g_scanWanted.store(g_flyoutVisible.load() && g_page == Page::Wifi && g_settings.scanNetworks);
    if (!g_flyoutVisible.load() || g_page != Page::Bluetooth) g_searchAsked = false;
    if (!g_flyoutVisible.load() || g_page != Page::Wifi) g_scanAsked = false;
    g_searchOnce.store(!g_settings.searchDevices);
    bool wanted = g_flyoutVisible.load() && g_page == Page::Bluetooth &&
                  (g_settings.searchDevices || g_searchAsked);
    if (g_searchWanted.exchange(wanted) != wanted) WakeWorker(false);
}

// Opens the row of a device that asks something while pairing, and closes it
// again afterwards.
void ShowPrompt(HWND hWnd, PairingPrompt prompt) {
    if (prompt.key == g_prompt.key && prompt.kind == g_prompt.kind && prompt.pin == g_prompt.pin) {
        return;
    }
    if (Asking()) {
        if (g_entryKey == g_prompt.key) DestroyEntry(hWnd, true);
        if (g_expandedKey == g_prompt.key) g_expandedKey.clear();
    }
    g_prompt = std::move(prompt);
    if (!Asking()) return;
    if (g_page != Page::Bluetooth) return;
    std::vector<std::wstring> keys = ListKeys();
    if (std::find(keys.begin(), keys.end(), g_prompt.key) == keys.end()) return;
    g_scrollToKey = g_prompt.key;
    if (g_prompt.kind == enumeration::DevicePairingKinds::ProvidePin) {
        BeginEntry(hWnd, g_prompt.key, true);
    } else {
        DestroyEntry(hWnd, true);
        g_expandedKey = g_prompt.key;
    }
}

void AnswerPrompt(HWND hWnd, bool accept, const std::wstring& pin = {}) {
    AcquireSRWLockExclusive(&g_sharedLock);
    g_promptPin = pin;
    if (g_sharedPrompt.key == g_prompt.key) {
        g_sharedPrompt.kind = enumeration::DevicePairingKinds::None;
    }
    ReleaseSRWLockExclusive(&g_sharedLock);
    g_promptAnswer.store(accept ? 1 : 2);
    if (g_promptAnswered) SetEvent(g_promptAnswered);
    ShowPrompt(hWnd, {g_prompt.key});
    ResizeFlyout(hWnd);
}

// A canceled pairing reports nothing, so its row goes back to Pair right away.
void CancelPairing(HWND hWnd) {
    g_pairCancel.store(true);
    if (Asking()) AnswerPrompt(hWnd, false);
    g_pending.erase(std::remove_if(g_pending.begin(), g_pending.end(),
        [](const PendingAction& pending) { return IsNearbyKey(pending.key); }),
        g_pending.end());
    InvalidateRect(hWnd, nullptr, FALSE);
}

void PairNearbyDevice(HWND hWnd, const PairedDevice& device) {
    if (!RadioOn(1)) return;
    // One at a time, as in Windows.
    for (const auto& pending : g_pending) {
        if (IsNearbyKey(pending.key)) return;
    }
    Task task{TaskKind::PairDevice};
    task.device = device;
    QueueTask(std::move(task));
    SetPending(device.key, true);
    InvalidateRect(hWnd, nullptr, FALSE);
}

void SetPage(HWND hWnd, Page page) {
    if (g_page != page) {
        if (Asking()) CancelPairing(hWnd);
        DestroyEntry(hWnd, true);
        g_expandedKey.clear();
        g_listOrder.clear();
        g_listHeld = false;
        g_scrollY = g_scrollTarget = 0;
        g_scrollToKey.clear();
    }
    g_page = page;
    UpdateNearbySearch();
    Wh_SetIntValue(L"lastList", page == Page::Bluetooth ? 1 : 0);
    if (page == Page::Wifi && RadioOn(0) && g_settings.scanNetworks) ScanNetworks(hWnd);
    ResizeFlyout(hWnd);
}

void ToggleRadio(HWND hWnd, int tile) {
    RadioStatus status = tile == 0 ? g_state.wifi : g_state.bluetooth;
    if (!g_state.loaded || status == RadioStatus::Missing || g_radioBusy[tile].active) return;
    bool target = status != RadioStatus::On;
    g_radioBusy[tile] = {true, target, GetTickCount64()};
    g_tileErrors[tile].clear();
    Task task{tile == 0 ? TaskKind::SetWifi : TaskKind::SetBluetooth};
    task.on = target;
    QueueTask(std::move(task));
    InvalidateRect(hWnd, nullptr, FALSE);
}

void ToggleAirplaneMode(HWND hWnd) {
    if (g_state.airplaneMode == RadioStatus::Missing) return;
    bool on = g_state.airplaneMode != RadioStatus::On;
    Task task{TaskKind::SetAirplaneMode};
    task.on = on;
    QueueTask(std::move(task));
    // Show the change right away. The worker reads the state back afterwards.
    g_state.airplaneMode = on ? RadioStatus::On : RadioStatus::Off;
    InvalidateRect(hWnd, nullptr, FALSE);
}

void ConnectNetwork(HWND hWnd, const WifiNetwork& network, const std::wstring& password) {
    if (network.connected || FindPending(network.key)) return;
    if (HandledByWindows(network)) {
        OpenSystemPage(L"ms-availablenetworks:");
        HideFlyout(hWnd);
        return;
    }
    if (NeedsKey(network) && g_entryKey != network.key) {
        g_rowErrors.erase(network.key);
        BeginEntry(hWnd, network.key);
        InvalidateRect(hWnd, nullptr, FALSE);
        return;
    }
    if (NeedsKey(network)) {
        // WPA passphrases are 8 to 63 characters; a raw key is 64 hex digits.
        if (password.size() < 8 || (password.size() > 63 && !IsNetworkKey(password))) {
            g_rowErrors[network.key] = L"The key must have 8 to 63 characters.";
            InvalidateRect(hWnd, nullptr, FALSE);
            if (g_entryEdit) {
                SetFocus(g_entryEdit);
                SendMessageW(g_entryEdit, EM_SETSEL, 0, -1);
            }
            return;
        }
    }
    Task task{TaskKind::ConnectNetwork};
    task.network = network;
    task.password = password;
    task.autoConnect = g_autoConnect;
    QueueTask(std::move(task));
    SetPending(network.key, true);
    for (const auto& other : g_state.networks) {
        if (other.connected) g_pending.back().previous = other.key;
    }
    DestroyEntry(hWnd, true);
    ResizeFlyout(hWnd);
}

void DisconnectNetwork(HWND hWnd, const WifiNetwork& network) {
    if (FindPending(network.key)) return;
    Task task{TaskKind::DisconnectNetwork};
    task.network = network;
    QueueTask(std::move(task));
    SetPending(network.key, false);
    InvalidateRect(hWnd, nullptr, FALSE);
}

std::wstring ReconnectValue(const std::wstring& key) {
    return L"reconnect " + key;
}

bool Reconnects(const std::wstring& key) {
    return Wh_GetIntValue(ReconnectValue(key).c_str(), 0) != 0;
}

void SetReconnects(const std::wstring& key, bool on) {
    if (on) {
        Wh_SetIntValue(ReconnectValue(key).c_str(), 1);
    } else {
        Wh_DeleteValue(ReconnectValue(key).c_str());
    }
}

void SendDeviceCommand(HWND hWnd, const PairedDevice& device, bool connect) {
    if (FindPending(device.key) || !RadioOn(1)) return;
    if (!device.audio) {
        OpenSystemPage(L"ms-settings:bluetooth");
        HideFlyout(hWnd);
        return;
    }
    g_canceledDevices.erase(device.key);
    g_reconnectDone.insert(device.key);
    Task task{connect ? TaskKind::ConnectDevice : TaskKind::DisconnectDevice};
    task.device = device;
    QueueTask(std::move(task));
    SetPending(device.key, connect);
    InvalidateRect(hWnd, nullptr, FALSE);
}

void CancelConnecting(HWND hWnd, const std::wstring& key) {
    if (!Connecting(key)) return;
    // Drop it if it has not started yet.
    AcquireSRWLockExclusive(&g_sharedLock);
    std::erase_if(g_tasks, [&](const Task& task) {
        return task.network.key == key || task.device.key == key;
    });
    ReleaseSRWLockExclusive(&g_sharedLock);
    if (IsNearbyKey(key)) {
        CancelPairing(hWnd);
        ResizeFlyout(hWnd);
        return;
    }
    std::wstring previous = FindPending(key)->previous;
    std::erase_if(g_pending, [&](const PendingAction& pending) { return pending.key == key; });
    if (g_page == Page::Wifi) {
        Task task{TaskKind::CancelNetwork};
        if (const WifiNetwork* network = FindNetwork(key)) task.network = *network;
        const WifiNetwork* back = FindNetwork(previous);
        if (back && !back->profile.empty()) {
            task.previousProfile = back->profile;
            if (!back->connected) SetPending(previous, true);
        }
        QueueTask(std::move(task));
    } else if (const PairedDevice* device = FindDevice(key)) {
        Task task{TaskKind::DisconnectDevice};
        task.device = *device;
        QueueTask(std::move(task));
        g_canceledDevices[key] = GetTickCount64();
        g_reconnectDone.insert(key);
    }
    ResizeFlyout(hWnd);
}

// Devices set to connect automatically are tried for a minute after sign-in,
// wakeup or Bluetooth turning on, because Windows can't tell when one is
// nearby. A device is skipped until the next time once it has connected, or
// once the user connects, disconnects or cancels it from the list.
void StartReconnecting(HWND hWnd) {
    g_reconnectChecks = RECONNECT_CHECKS;
    g_reconnectDone.clear();
    SetTimer(hWnd, TIMER_RECONNECT, RECONNECT_INTERVAL, nullptr);
    WakeWorker(true);
}

void ReconnectDevices(HWND hWnd) {
    if (--g_reconnectChecks <= 0) KillTimer(hWnd, TIMER_RECONNECT);
    if (g_state.loaded && RadioOn(1)) {
        for (const auto& device : g_state.devices) {
            if (!device.audio || device.connected || FindPending(device.key) ||
                g_reconnectDone.count(device.key) || !Reconnects(device.key)) {
                continue;
            }
            Task task{TaskKind::ConnectDevice};
            task.device = device;
            QueueTask(std::move(task));
            SetPending(device.key, true);
            g_pending.back().automatic = true;
        }
    }
    WakeWorker(true);
    InvalidateRect(hWnd, nullptr, FALSE);
}

void TrackReconnecting(HWND hWnd, const ConnectivityState& previous) {
    if (g_state.bluetooth == RadioStatus::On &&
        (g_lastBluetooth == RadioStatus::Off || g_lastBluetooth == RadioStatus::Disabled)) {
        StartReconnecting(hWnd);
    }
    if (g_state.bluetooth != RadioStatus::Missing) g_lastBluetooth = g_state.bluetooth;
    for (const auto& device : g_state.devices) {
        if (!device.connected) continue;
        for (const auto& before : previous.devices) {
            if (before.key == device.key && !before.connected) g_reconnectDone.insert(device.key);
        }
    }
}

// Windhawk starts the mod at sign-in, but also when the mod is turned on or
// updated. The shell's age tells these apart.
bool JustSignedIn() {
    DWORD process = 0;
    HWND shell = GetShellWindow();
    if (!shell) return true; // The shell has not started yet.
    GetWindowThreadProcessId(shell, &process);
    HANDLE handle = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, process);
    if (!handle) return false;
    FILETIME created{}, unused, now;
    BOOL known = GetProcessTimes(handle, &created, &unused, &unused, &unused);
    CloseHandle(handle);
    if (!known) return false;
    GetSystemTimeAsFileTime(&now);
    auto ticks = [](const FILETIME& time) {
        return static_cast<ULONGLONG>(time.dwHighDateTime) << 32 | time.dwLowDateTime;
    };
    return ticks(now) < ticks(created) + 5ull * 60 * 10000000;
}

// Windows can't cancel connecting to a device. A device that connects soon
// after a cancel is disconnected again.
void DisconnectCanceledDevices(HWND hWnd) {
    ULONGLONG now = GetTickCount64();
    std::erase_if(g_canceledDevices, [&](const auto& canceled) {
        return now - canceled.second > DEVICE_TIMEOUT;
    });
    for (const auto& device : g_state.devices) {
        if (device.connected && g_canceledDevices.count(device.key)) {
            SendDeviceCommand(hWnd, device, false);
        }
    }
}

void ActivateRow(HWND hWnd, int item, Hit kind) {
    std::vector<std::wstring> keys = ListKeys();
    if (item < 0 || item >= static_cast<int>(keys.size())) return;
    const std::wstring& key = keys[item];
    if (kind == Hit::Row) {
        // A device's question stays until it is answered.
        if (Asking() && g_prompt.key == key) return;
        // The buttons on the rows do what the opened rows would offer.
        if (g_settings.quickButtons && g_expandedKey != key) return;
        if (g_expandedKey == key) {
            g_expandedKey.clear();
        } else {
            g_expandedKey = key;
            g_scrollToKey = key;
            g_autoConnect = true;
        }
        if (g_entryKey != g_expandedKey) DestroyEntry(hWnd, true);
        ResizeFlyout(hWnd);
        return;
    }
    if (kind == Hit::Checkbox) {
        g_autoConnect = !g_autoConnect;
        InvalidateRect(hWnd, nullptr, FALSE);
        return;
    }
    if (Connecting(key) && !(Asking() && g_prompt.key == key)) {
        // The second click of a double click on Connect isn't meant for Cancel.
        if (GetTickCount64() - FindPending(key)->since >= GetDoubleClickTime()) {
            CancelConnecting(hWnd, key);
        }
        return;
    }
    if (kind == Hit::Quick) {
        if (g_page == Page::Bluetooth) {
            const PairedDevice* device = FindDevice(key);
            if (device && device->nearby) {
                PairNearbyDevice(hWnd, *device);
            } else if (device) {
                SendDeviceCommand(hWnd, *device, !device->connected);
            }
            return;
        }
        const WifiNetwork* network = FindNetwork(key);
        if (!network) return;
        if (network->connected) {
            DisconnectNetwork(hWnd, *network);
            return;
        }
        // Connects automatically from then on, as Windows does by default. A
        // network that needs a key opens its row to ask for it.
        bool otherRowChoice = g_autoConnect;
        g_autoConnect = true;
        ConnectNetwork(hWnd, *network, {});
        if (g_expandedKey != key) g_autoConnect = otherRowChoice;
        return;
    }
    if (g_page == Page::Wifi) {
        const WifiNetwork* network = FindNetwork(key);
        if (!network) return;
        if (key == g_entryKey) {
            if (kind == Hit::Primary) {
                ConnectNetwork(hWnd, *network, EntryText());
            } else {
                DestroyEntry(hWnd, true);
                g_rowErrors.erase(key);
                ResizeFlyout(hWnd);
            }
            return;
        }
        if (kind == Hit::Primary) ConnectNetwork(hWnd, *network, {});
        if (kind == Hit::Secondary) DisconnectNetwork(hWnd, *network);
        return;
    }
    const PairedDevice* device = FindDevice(key);
    if (!device) return;
    if (device->nearby) {
        if (Asking() && g_prompt.key == key) {
            if (kind == Hit::Secondary) {
                CancelPairing(hWnd);
            } else if (g_prompt.kind != enumeration::DevicePairingKinds::ProvidePin) {
                AnswerPrompt(hWnd, true);
            } else if (std::wstring pin = EntryText(); !pin.empty()) {
                AnswerPrompt(hWnd, true, pin);
            } else if (g_entryEdit) {
                SetFocus(g_entryEdit);
            }
            return;
        }
        if (kind == Hit::Primary) PairNearbyDevice(hWnd, *device);
        return;
    }
    if (kind == Hit::Primary) SendDeviceCommand(hWnd, *device, true);
    if (kind == Hit::Secondary) SendDeviceCommand(hWnd, *device, false);
}

// The wheel and keys scroll smoothly over several frames.
void ScrollList(HWND hWnd, int pixels) {
    g_scrollTarget = ClampInt(g_scrollTarget + pixels, 0, BuildLayout().scrollMax);
    InvalidateRect(hWnd, nullptr, FALSE);
}

// Keeps the same spot of the scroll bar's thumb under the pointer, without
// animation.
void DragScrollBar(HWND hWnd, int pointerY) {
    Layout layout = BuildLayout();
    int room = (layout.list.bottom - layout.list.top) -
               (layout.scrollThumb.bottom - layout.scrollThumb.top);
    if (room <= 0) return;
    int position = MulDiv(pointerY - g_scrollDrag - layout.list.top, layout.scrollMax, room);
    g_scrollY = g_scrollTarget = ClampInt(position, 0, layout.scrollMax);
    PositionEntry(hWnd);
    InvalidateRect(hWnd, nullptr, FALSE);
}

// Starts dragging the thumb. If the press is beside it, the thumb moves to the
// pointer first.
void PressScrollBar(HWND hWnd, int pointerY) {
    Layout layout = BuildLayout();
    const RECT& thumb = layout.scrollThumb;
    bool onThumb = pointerY >= thumb.top && pointerY < thumb.bottom;
    g_scrollDrag = onThumb ? pointerY - thumb.top : (thumb.bottom - thumb.top) / 2;
    DragScrollBar(hWnd, pointerY);
}

void Activate(HWND hWnd, const HitArea& hit) {
    switch (hit.kind) {
        case Hit::Close:
            HideFlyout(hWnd);
            break;
        case Hit::Toggle:
            ToggleRadio(hWnd, hit.item);
            break;
        case Hit::Chevron:
            SetPage(hWnd, hit.item == 0 ? Page::Wifi : Page::Bluetooth);
            break;
        case Hit::Scan:
            if (g_page == Page::Bluetooth) {
                g_state.searching = true;
                g_searchAsked = true;
                g_searchRefresh.store(true);
                UpdateNearbySearch();
                WakeWorker(false);
            } else {
                g_scanAsked = true;
                ScanNetworks(hWnd);
            }
            InvalidateRect(hWnd, nullptr, FALSE);
            break;
        case Hit::Row:
        case Hit::Quick:
        case Hit::Primary:
        case Hit::Secondary:
        case Hit::Checkbox:
            ActivateRow(hWnd, hit.item, hit.kind);
            break;
        case Hit::Settings:
            OpenSystemPage(WifiBlocked() ? L"ms-settings:privacy-location"
                           : g_page == Page::Wifi ? L"ms-settings:network-wifi"
                                                  : L"ms-settings:bluetooth");
            HideFlyout(hWnd);
            break;
        case Hit::ScrollBar:
        case Hit::None:
            break;
    }
}

void ShowItemMenu(HWND hWnd, int item, POINT screen) {
    std::vector<std::wstring> keys = ListKeys();
    if (item < 0 || item >= static_cast<int>(keys.size())) return;
    std::wstring key = keys[item];
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    bool idle = !FindPending(key);
    if (g_page == Page::Wifi) {
        const WifiNetwork* network = FindNetwork(key);
        if (!network) {
            DestroyMenu(menu);
            return;
        }
        if (network->connected) {
            AppendMenuW(menu, MF_STRING | (idle ? 0 : MF_GRAYED), MENU_ITEM_DISCONNECT, L"Disconnect");
        } else if (Connecting(key)) {
            AppendMenuW(menu, MF_STRING, MENU_ITEM_CANCEL, L"Cancel");
        } else {
            AppendMenuW(menu, MF_STRING | (idle ? 0 : MF_GRAYED), MENU_ITEM_CONNECT, L"Connect");
        }
        if (!network->profile.empty()) {
            AppendMenuW(menu, MF_STRING | (network->autoConnect ? 0 : MF_GRAYED) |
                              (network->autoConnect.value_or(false) ? MF_CHECKED : 0),
                        MENU_ITEM_AUTO_CONNECT, L"Connect automatically");
            AppendMenuW(menu, MF_STRING | (idle ? 0 : MF_GRAYED), MENU_ITEM_FORGET, L"Forget");
            AppendMenuW(menu, MF_STRING, MENU_ITEM_PROPERTIES, L"Properties");
        }
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, MENU_ITEM_SETTINGS, L"Wi-Fi settings");
    } else {
        const PairedDevice* device = FindDevice(key);
        if (!device) {
            DestroyMenu(menu);
            return;
        }
        if (device->nearby) {
            bool pairing = std::any_of(g_pending.begin(), g_pending.end(),
                [](const PendingAction& action) { return IsNearbyKey(action.key); });
            if (Connecting(key)) {
                AppendMenuW(menu, MF_STRING, MENU_ITEM_CANCEL, L"Cancel");
            } else {
                AppendMenuW(menu, MF_STRING | (!pairing && RadioOn(1) ? 0 : MF_GRAYED),
                            MENU_ITEM_PAIR, L"Pair");
            }
        } else {
            if (device->audio) {
                UINT flags = MF_STRING | (idle && RadioOn(1) ? 0 : MF_GRAYED);
                if (device->connected) {
                    AppendMenuW(menu, flags, MENU_ITEM_DISCONNECT, L"Disconnect");
                } else if (Connecting(key)) {
                    AppendMenuW(menu, MF_STRING, MENU_ITEM_CANCEL, L"Cancel");
                } else {
                    AppendMenuW(menu, flags, MENU_ITEM_CONNECT, L"Connect");
                }
                AppendMenuW(menu, MF_STRING | (Reconnects(key) ? MF_CHECKED : 0),
                            MENU_ITEM_AUTO_CONNECT, L"Connect automatically");
            }
            AppendMenuW(menu, MF_STRING | (idle ? 0 : MF_GRAYED), MENU_ITEM_REMOVE,
                        L"Remove device");
            AppendMenuW(menu, MF_STRING, MENU_ITEM_PROPERTIES, L"Device properties");
        }
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, MENU_ITEM_SETTINGS, L"Bluetooth settings");
    }
    g_menuOpen = true;
    KillTimer(hWnd, TIMER_CHECK_FOCUS);
    SetForegroundWindow(hWnd);
    UINT command = static_cast<UINT>(TrackPopupMenuEx(
        menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON, screen.x, screen.y, hWnd, nullptr));
    DestroyMenu(menu);
    g_menuOpen = false;
    if (!IsWindow(hWnd)) return;
    if (g_settings.closeWhenFocusIsLost && FlyoutOpen(hWnd)) {
        SetTimer(hWnd, TIMER_CHECK_FOCUS, 150, nullptr);
    }
    // The list may have changed while the menu was open.
    if (command == MENU_ITEM_SETTINGS) {
        OpenSystemPage(g_page == Page::Wifi ? L"ms-settings:network-wifi" : L"ms-settings:bluetooth");
        HideFlyout(hWnd);
        return;
    }
    if (command == MENU_ITEM_CANCEL) {
        CancelConnecting(hWnd, key);
        return;
    }
    if (g_page == Page::Wifi) {
        const WifiNetwork* network = FindNetwork(key);
        if (!network) return;
        if (command == MENU_ITEM_CONNECT) {
            g_expandedKey = key;
            g_scrollToKey = key;
            g_autoConnect = true;
            ConnectNetwork(hWnd, *network, {});
            ResizeFlyout(hWnd);
        } else if (command == MENU_ITEM_DISCONNECT) {
            DisconnectNetwork(hWnd, *network);
        } else if (command == MENU_ITEM_AUTO_CONNECT && network->autoConnect) {
            g_rowErrors.erase(key);
            Task task{TaskKind::SetAutoConnect};
            task.network = *network;
            task.autoConnect = !*network->autoConnect;
            QueueTask(std::move(task));
        } else if (command == MENU_ITEM_FORGET) {
            Task task{TaskKind::ForgetNetwork};
            task.network = *network;
            QueueTask(std::move(task));
        } else if (command == MENU_ITEM_PROPERTIES) {
            OpenNetworkProperties(hWnd, *network);
        }
        return;
    }
    const PairedDevice* device = FindDevice(key);
    if (!device) return;
    if (command == MENU_ITEM_CONNECT) SendDeviceCommand(hWnd, *device, true);
    if (command == MENU_ITEM_DISCONNECT) SendDeviceCommand(hWnd, *device, false);
    if (command == MENU_ITEM_AUTO_CONNECT) SetReconnects(key, !Reconnects(key));
    if (command == MENU_ITEM_REMOVE) RemoveDevice(hWnd, *device);
    if (command == MENU_ITEM_PROPERTIES) OpenDeviceProperties(hWnd, *device);
    if (command == MENU_ITEM_PAIR) PairNearbyDevice(hWnd, *device);
}

// ---------------------------------------------------------------------------
// Tray icon.

struct GlyphLayer {
    PCWSTR glyph;
    float opacity;
};

// Draws glyphs as an icon the way the taskbar draws its own: with
// DirectWrite, at regular weight, with grayscale antialiasing. Later layers
// go over earlier ones. The ink is the color at the given opacity.
HICON CreateGlyphIcon(int pixels, const std::vector<GlyphLayer>& layers, COLORREF color,
                      float opacity) {
    // Created once and kept for the life of the process.
    static ID2D1Factory* d2d = [] {
        ID2D1Factory* factory = nullptr;
        D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &factory);
        return factory;
    }();
    static IDWriteFactory* dwrite = [] {
        IDWriteFactory* factory = nullptr;
        DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                            reinterpret_cast<IUnknown**>(&factory));
        return factory;
    }();
    if (!d2d || !dwrite) return nullptr;

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = pixels;
    info.bmiHeader.biHeight = -pixels;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    HDC dc = CreateCompatibleDC(nullptr);
    if (!bitmap || !bits || !dc) {
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
        return nullptr;
    }
    HGDIOBJ previous = SelectObject(dc, bitmap);

    // White on black: the brightness of each pixel is the glyphs' coverage.
    bool drawn = false;
    ID2D1DCRenderTarget* target = nullptr;
    IDWriteTextFormat* format = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    // Drawn without the graphics card, which would take tens of megabytes for
    // the same pixels.
    D2D1_RENDER_TARGET_PROPERTIES properties = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96.0f, 96.0f);
    RECT area{0, 0, pixels, pixels};
    if (SUCCEEDED(d2d->CreateDCRenderTarget(&properties, &target)) &&
        SUCCEEDED(target->BindDC(dc, &area)) &&
        SUCCEEDED(dwrite->CreateTextFormat(g_symbolFace, nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                                           DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                           static_cast<float>(pixels), L"", &format)) &&
        SUCCEEDED(target->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f), &brush))) {
        format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        target->BeginDraw();
        target->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f));
        for (const auto& layer : layers) {
            brush->SetOpacity(layer.opacity);
            target->DrawText(layer.glyph, static_cast<UINT32>(wcslen(layer.glyph)), format,
                             D2D1::RectF(0.0f, 0.0f, static_cast<float>(pixels),
                                         static_cast<float>(pixels)),
                             brush, D2D1_DRAW_TEXT_OPTIONS_NO_SNAP);
        }
        drawn = SUCCEEDED(target->EndDraw());
    }
    if (brush) brush->Release();
    if (format) format->Release();
    if (target) target->Release();
    SelectObject(dc, previous);
    DeleteDC(dc);
    if (!drawn) {
        DeleteObject(bitmap);
        return nullptr;
    }

    // Icon pixels have straight alpha. Premultiplying them as well would dim
    // every partly covered pixel twice and make the strokes look thin.
    auto pixelsOut = static_cast<DWORD*>(bits);
    DWORD ink = (static_cast<DWORD>(GetRValue(color)) << 16) |
                (static_cast<DWORD>(GetGValue(color)) << 8) | GetBValue(color);
    for (size_t i = 0; i < static_cast<size_t>(pixels) * pixels; ++i) {
        DWORD p = pixelsOut[i];
        DWORD coverage = std::max({(p >> 16) & 255u, (p >> 8) & 255u, p & 255u});
        auto alpha = static_cast<DWORD>(coverage * opacity + 0.5f);
        pixelsOut[i] = alpha ? (alpha << 24) | ink : 0;
    }
    std::vector<BYTE> maskBits(((pixels + 15) / 16) * 2 * pixels, 0);
    HBITMAP mask = CreateBitmap(pixels, pixels, 1, 1, maskBits.data());
    HICON icon = nullptr;
    if (mask) {
        ICONINFO iconInfo{};
        iconInfo.fIcon = TRUE;
        iconInfo.hbmColor = bitmap;
        iconInfo.hbmMask = mask;
        icon = CreateIconIndirect(&iconInfo);
        DeleteObject(mask);
    }
    DeleteObject(bitmap);
    return icon;
}

// A square 32-bit top-down bitmap to draw an icon into, and its pixels.
HBITMAP CreateIconBitmap(int pixels, DWORD** bits) {
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), pixels, -pixels, 1, 32, BI_RGB};
    void* memory = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &memory, nullptr, 0);
    *bits = static_cast<DWORD*>(memory);
    if (bitmap && !memory) {
        DeleteObject(bitmap);
        return nullptr;
    }
    return bitmap;
}

// An icon of a bitmap from CreateIconBitmap, in straight (not premultiplied)
// alpha as icons take it. Null when every pixel is transparent. The bitmap
// stays the caller's.
HICON IconFromColorBitmap(HBITMAP bitmap, const DWORD* bits, int pixels) {
    GdiFlush();
    if (std::none_of(bits, bits + static_cast<size_t>(pixels) * pixels,
                     [](DWORD value) { return (value >> 24) != 0; })) {
        return nullptr;
    }
    std::vector<BYTE> maskBits(((pixels + 15) / 16) * 2 * pixels, 0);
    HBITMAP mask = CreateBitmap(pixels, pixels, 1, 1, maskBits.data());
    if (!mask) return nullptr;
    ICONINFO iconInfo{};
    iconInfo.fIcon = TRUE;
    iconInfo.hbmColor = bitmap;
    iconInfo.hbmMask = mask;
    HICON icon = CreateIconIndirect(&iconInfo);
    DeleteObject(mask);
    return icon;
}

// Draws an SVG with Direct2D, which Windows 10 1703 and later have, scaled
// to fit the square and centered. The SVG is laid out at its own size, or
// the icon's when it gives none, and then scaled: Direct2D does not change
// the attributes of a loaded SVG reliably, so the file is left as it is.
HICON LoadSvgIcon(const std::wstring& path, int pixels) {
    IStream* stream = nullptr;
    if (FAILED(SHCreateStreamOnFileEx(path.c_str(), STGM_READ | STGM_SHARE_DENY_NONE,
                                      FILE_ATTRIBUTE_NORMAL, FALSE, nullptr, &stream))) {
        return nullptr;
    }
    DWORD* bits = nullptr;
    HBITMAP bitmap = CreateIconBitmap(pixels, &bits);
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ previous = dc && bitmap ? SelectObject(dc, bitmap) : nullptr;
    ID2D1Factory* factory = nullptr;
    ID2D1DCRenderTarget* target = nullptr;
    ID2D1DeviceContext5* context = nullptr;
    ID2D1SvgDocument* document = nullptr;
    ID2D1SvgElement* root = nullptr;
    bool drawn = false;
    float side = static_cast<float>(pixels);
    // Drawn without the graphics card: starting that up for every icon takes far
    // longer than the drawing, and tens of megabytes.
    D2D1_RENDER_TARGET_PROPERTIES properties = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    RECT area{0, 0, pixels, pixels};
    if (previous &&
        SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &factory)) &&
        SUCCEEDED(factory->CreateDCRenderTarget(&properties, &target)) &&
        SUCCEEDED(target->BindDC(dc, &area)) &&
        SUCCEEDED(target->QueryInterface(__uuidof(ID2D1DeviceContext5),
                                         reinterpret_cast<void**>(&context))) &&
        SUCCEEDED(context->CreateSvgDocument(stream, D2D1::SizeF(side, side), &document))) {
        // The size the SVG asks for, in pixels. A viewBox maps into it.
        float width = side, height = side;
        document->GetRoot(&root);
        D2D1_SVG_LENGTH length{};
        if (root &&
            SUCCEEDED(root->GetAttributeValue(L"width", D2D1_SVG_ATTRIBUTE_POD_TYPE_LENGTH,
                                              &length, sizeof(length))) &&
            length.units == D2D1_SVG_LENGTH_UNITS_NUMBER && length.value > 0.0f) {
            width = length.value;
        }
        if (root &&
            SUCCEEDED(root->GetAttributeValue(L"height", D2D1_SVG_ATTRIBUTE_POD_TYPE_LENGTH,
                                              &length, sizeof(length))) &&
            length.units == D2D1_SVG_LENGTH_UNITS_NUMBER && length.value > 0.0f) {
            height = length.value;
        }
        float scale = std::min(side / width, side / height);
        document->SetViewportSize(D2D1::SizeF(width, height));
        target->BeginDraw();
        target->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
        target->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale) *
                             D2D1::Matrix3x2F::Translation((side - width * scale) / 2.0f,
                                                           (side - height * scale) / 2.0f));
        context->DrawSvgDocument(document);
        drawn = SUCCEEDED(target->EndDraw());
    }
    if (root) root->Release();
    if (document) document->Release();
    if (context) context->Release();
    if (target) target->Release();
    if (factory) factory->Release();
    stream->Release();
    if (previous) SelectObject(dc, previous);
    if (dc) DeleteDC(dc);
    HICON icon = nullptr;
    if (drawn) {
        // Direct2D draws premultiplied colors; icons take straight ones.
        GdiFlush();
        for (size_t i = 0; i < static_cast<size_t>(pixels) * pixels; ++i) {
            DWORD alpha = bits[i] >> 24;
            if (!alpha || alpha == 255) continue;
            auto straight = [&](int shift) {
                return std::min<DWORD>(255, (((bits[i] >> shift) & 255) * 255 + alpha / 2) /
                                                alpha) << shift;
            };
            bits[i] = (alpha << 24) | straight(16) | straight(8) | straight(0);
        }
        icon = IconFromColorBitmap(bitmap, bits, pixels);
    }
    if (bitmap) DeleteObject(bitmap);
    return icon;
}

// Any other image GDI+ reads, such as PNG, JPEG, BMP or GIF, scaled to fit
// the square and centered.
HICON LoadPictureIcon(const std::wstring& path, int pixels) {
    if (!g_gdiplusToken) return nullptr;
    Gdiplus::Bitmap source(path.c_str());
    UINT width = source.GetWidth(), height = source.GetHeight();
    if (source.GetLastStatus() != Gdiplus::Ok || !width || !height) return nullptr;
    DWORD* bits = nullptr;
    HBITMAP bitmap = CreateIconBitmap(pixels, &bits);
    if (!bitmap) return nullptr;
    bool drawn = false;
    {
        // GDI+ draws into the bitmap's own pixels, in straight alpha.
        Gdiplus::Bitmap square(pixels, pixels, pixels * 4, PixelFormat32bppARGB,
                               reinterpret_cast<BYTE*>(bits));
        Gdiplus::Graphics graphics(&square);
        graphics.Clear(Gdiplus::Color(0, 0, 0, 0));
        graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        float scale = std::min(static_cast<float>(pixels) / width,
                               static_cast<float>(pixels) / height);
        float drawnWidth = width * scale, drawnHeight = height * scale;
        // Without this, the scaling fades the picture's edges.
        Gdiplus::ImageAttributes edges;
        edges.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
        drawn = graphics.DrawImage(&source,
                    Gdiplus::RectF((pixels - drawnWidth) / 2.0f, (pixels - drawnHeight) / 2.0f,
                                   drawnWidth, drawnHeight),
                    0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height),
                    Gdiplus::UnitPixel, &edges) == Gdiplus::Ok;
        graphics.Flush(Gdiplus::FlushIntentionSync);
    }
    HICON icon = drawn ? IconFromColorBitmap(bitmap, bits, pixels) : nullptr;
    DeleteObject(bitmap);
    return icon;
}

// The user's own tray icon, `pixels` square, or null when the file can't be
// used. Icon files hold sizes of their own; Windows picks the closest.
HICON LoadCustomTrayIcon(const std::wstring& path, int pixels) {
    if (path.empty()) return nullptr;
    PCWSTR extension = PathFindExtensionW(path.c_str());
    if (_wcsicmp(extension, L".ico") == 0) {
        return static_cast<HICON>(LoadImageW(nullptr, path.c_str(), IMAGE_ICON, pixels, pixels,
                                             LR_LOADFROMFILE));
    }
    if (_wcsicmp(extension, L".svg") == 0) return LoadSvgIcon(path, pixels);
    return LoadPictureIcon(path, pixels);
}

// The custom icon for a state named by TrayGlyphs, or null. A folder has a file
// for each state. A missing signal strength takes the closest one, the
// stronger of two, and "connecting" takes "offline". The others have no
// stand-in, as any other icon would show the wrong state.
HICON CustomTrayIcon(int pixels, const std::wstring& state) {
    static constexpr PCWSTR EXTENSIONS[] = {L".ico", L".svg", L".png", L".bmp",
                                            L".gif", L".jpg", L".jpeg"};
    const std::wstring& path = g_settings.customTrayIcon;
    if (path.empty()) return nullptr;
    HICON icon = nullptr;
    if (PathIsDirectoryW(path.c_str())) {
        std::vector<std::wstring> names{state};
        if (state == L"wifi-1") names = {state, L"wifi-2", L"wifi-3", L"wifi-4"};
        if (state == L"wifi-2") names = {state, L"wifi-3", L"wifi-1", L"wifi-4"};
        if (state == L"wifi-3") names = {state, L"wifi-4", L"wifi-2", L"wifi-1"};
        if (state == L"wifi-4") names = {state, L"wifi-3", L"wifi-2", L"wifi-1"};
        if (state == L"connecting") names.push_back(L"offline");
        for (const auto& name : names) {
            for (PCWSTR extension : EXTENSIONS) {
                std::wstring file = path + L"\\" + name + extension;
                if (!icon && PathFileExistsW(file.c_str())) icon = LoadCustomTrayIcon(file, pixels);
            }
        }
    } else {
        icon = LoadCustomTrayIcon(path, pixels);
    }
    if (!icon) {
        Wh_Log(L"WirelessQuickSettings: no usable custom tray icon for '%s' in '%s'",
               state.c_str(), path.c_str());
    }
    return icon;
}

// What the tray icon shows, like the Windows network icon: Wi-Fi signal
// strength, a wired connection, or no connection. The key names the state, and
// the files in a folder of custom icons.
std::vector<GlyphLayer> TrayGlyphs(std::wstring* key) {
    if (g_settings.bluetoothTrayIcon) {
        *key = L"bluetooth";
        return {{L"\uE702", 1.0f}};
    }
    if (g_state.wifi == RadioStatus::On && !g_state.wifiNetwork.empty()) {
        PCWSTR bars = SignalGlyph(g_state.wifiSignal);
        *key = bars[0] == L'\uE701' ? L"wifi-4" : bars[0] == L'\uE874' ? L"wifi-3"
             : bars[0] == L'\uE873' ? L"wifi-2" : L"wifi-1";
        if (bars[0] == L'\uE701') return {{L"\uE701", 1.0f}};
        return {{L"\uE701", 0.35f}, {bars, 1.0f}};
    }
    if (g_state.otherConnection) {
        *key = L"wired";
        return {{L"\uE839", 1.0f}};
    }
    if (g_state.wifi == RadioStatus::On && g_state.wifiConnecting) {
        *key = L"connecting";
        return {{L"\uE701", 0.35f}};
    }
    // Windows 11 shows a globe with a "no" sign. Windows 10's icon font lacks
    // that glyph; there, the sign goes on faint signal bars.
    *key = L"offline";
    if (wcscmp(g_symbolFace, L"Segoe Fluent Icons") == 0) return {{L"\uF384", 1.0f}};
    return {{L"\uE701", 0.35f}, {L"\uE871", 1.0f}};
}

std::wstring TrayTip() {
    std::wstring tip;
    switch (g_state.wifi) {
        case RadioStatus::Missing:
            tip = g_state.otherConnection ? L"Connected" : L"No Wi-Fi adapter";
            break;
        case RadioStatus::On:
            tip = !g_state.wifiNetwork.empty()
                ? L"Wi-Fi: " + g_state.wifiNetwork
                : g_state.otherConnection ? L"Wi-Fi: Not connected (wired connection)"
                                          : L"Wi-Fi: Not connected";
            break;
        default:
            tip = L"Wi-Fi: Off";
    }
    if (g_state.bluetooth != RadioStatus::Missing) {
        tip += L"\nBluetooth: ";
        tip += g_state.bluetooth == RadioStatus::On ? TileStatus(1) : L"Off";
    }
    if (tip.size() > 127) tip.resize(127);
    return tip;
}

// The user's own icon for the state, or else the glyphs in the colors of the
// taskbar's own icons: white on a dark taskbar, and on a light one, black at
// the opacity of Windows' primary text.
HICON CreateTrayIcon(int pixels, const std::wstring& state,
                     const std::vector<GlyphLayer>& layers) {
    if (HICON custom = CustomTrayIcon(pixels, state)) return custom;
    return TaskbarUsesLightTheme() ? CreateGlyphIcon(pixels, layers, RGB(0, 0, 0), 0.894f)
                                   : CreateGlyphIcon(pixels, layers, RGB(255, 255, 255), 1.0f);
}

void UpdateTrayIcon(HWND hWnd, bool force) {
    std::wstring key;
    std::vector<GlyphLayer> layers = TrayGlyphs(&key);
    const std::wstring state = key;
    std::wstring tip = g_state.loaded ? TrayTip() : L"Wireless Quick Settings";
    key += TaskbarUsesLightTheme() ? L":light" : L":dark";
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    UINT trayDpi = taskbar ? GetDpiForWindow(taskbar) : 96;
    if (!trayDpi) trayDpi = 96;
    int pixels = std::max(16, GetSystemMetricsForDpi(SM_CXSMICON, trayDpi));
    key += L":" + std::to_wstring(pixels);
    bool iconChanged = force || key != g_trayIconKey;
    if (!iconChanged && tip == g_trayTip) return;

    NOTIFYICONDATAW data = {};
    data.cbSize = sizeof(data);
    data.hWnd = hWnd;
    data.uID = TRAY_ICON_ID;
    if (g_trayUsesGuid) data.guidItem = FLYOUT_TRAY_GUID;
    data.uFlags = NIF_TIP | NIF_SHOWTIP | (g_trayUsesGuid ? NIF_GUID : 0);
    wcscpy_s(data.szTip, tip.c_str());
    HICON icon = nullptr;
    if (iconChanged) {
        icon = CreateTrayIcon(pixels, state, layers);
        if (icon) {
            data.uFlags |= NIF_ICON;
            data.hIcon = icon;
        }
    }
    if (g_hWnd.load() == hWnd && !Shell_NotifyIconW(NIM_MODIFY, &data)) {
        Wh_Log(L"WirelessQuickSettings: tray icon update failed");
    }
    if (icon) {
        if (g_trayIcon) DestroyIcon(g_trayIcon);
        g_trayIcon = icon;
        g_trayIconKey = key;
    }
    g_trayTip = tip;
}

enum class TrayAction { None, Open, Menu, QuickSettings };

TrayAction GetTrayAction(UINT event, bool version4) {
    if (event == WM_MBUTTONUP) return TrayAction::QuickSettings;
    if (version4) {
        if (event == NIN_SELECT || event == NIN_KEYSELECT) return TrayAction::Open;
        if (event == WM_CONTEXTMENU) return TrayAction::Menu;
    } else {
        if (event == WM_LBUTTONUP) return TrayAction::Open;
        if (event == WM_RBUTTONUP) return TrayAction::Menu;
    }
    return TrayAction::None;
}

void AddTrayIcon(HWND hWnd) {
    // Windows can announce a new taskbar while the old icon still exists.
    // Remove whatever is registered first, so a second icon cannot appear
    // under the other identity.
    NOTIFYICONDATAW stale = {};
    stale.cbSize = sizeof(stale);
    stale.hWnd = hWnd;
    stale.uID = TRAY_ICON_ID;
    Shell_NotifyIconW(NIM_DELETE, &stale);
    stale.uFlags = NIF_GUID;
    stale.guidItem = FLYOUT_TRAY_GUID;
    Shell_NotifyIconW(NIM_DELETE, &stale);

    g_trayVersion4 = false;
    g_trayUsesGuid = true;
    if (!g_trayIcon) {
        std::wstring key;
        std::vector<GlyphLayer> layers = TrayGlyphs(&key);
        g_trayIcon = CreateTrayIcon(16, key, layers);
    }
    NOTIFYICONDATAW data = {};
    data.cbSize = sizeof(data);
    data.hWnd = hWnd;
    data.uID = TRAY_ICON_ID;
    data.guidItem = FLYOUT_TRAY_GUID;
    data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_GUID | NIF_SHOWTIP;
    data.uCallbackMessage = WM_APP_TRAY;
    data.hIcon = g_trayIcon ? g_trayIcon : LoadIconW(nullptr, IDI_APPLICATION);
    wcscpy_s(data.szTip, g_trayTip.empty() ? L"Wireless Quick Settings" : g_trayTip.c_str());
    if (!Shell_NotifyIconW(NIM_ADD, &data)) {
        // A GUID can remain associated with an earlier Windhawk executable path.
        // Keep the same identity mode for all later operations on this icon.
        data.uFlags &= ~NIF_GUID;
        data.guidItem = {};
        g_trayUsesGuid = false;
        if (!Shell_NotifyIconW(NIM_ADD, &data)) {
            Wh_Log(L"WirelessQuickSettings: tray icon registration failed");
            return;
        }
        Wh_Log(L"WirelessQuickSettings: tray icon registered using window/ID fallback");
    }
    data.uVersion = NOTIFYICON_VERSION_4;
    g_trayVersion4 = Shell_NotifyIconW(NIM_SETVERSION, &data) != FALSE;
    // The icon may have been made before the taskbar's DPI was known.
    g_trayIconKey.clear();
    UpdateTrayIcon(hWnd, true);
}

void RemoveTrayIcon(HWND hWnd) {
    NOTIFYICONDATAW data = {};
    data.cbSize = sizeof(data);
    data.hWnd = hWnd;
    data.uID = TRAY_ICON_ID;
    data.uFlags = g_trayUsesGuid ? NIF_GUID : 0;
    if (g_trayUsesGuid) data.guidItem = FLYOUT_TRAY_GUID;
    Shell_NotifyIconW(NIM_DELETE, &data);
}

bool QuickSettingsOpen() {
    return IsWindowVisible(FindWindowW(L"ControlCenterWindow", nullptr));
}

// Presses Win+A, which opens or closes Quick Settings. A link can only open it.
void ToggleQuickSettings() {
    INPUT keys[4] = {};
    for (INPUT& key : keys) key.type = INPUT_KEYBOARD;
    keys[0].ki.wVk = keys[3].ki.wVk = VK_LWIN;
    keys[1].ki.wVk = keys[2].ki.wVk = 'A';
    keys[2].ki.dwFlags = keys[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(4, keys, sizeof(INPUT));
}

// The strip of the screen that the taskbar takes up, if `point` is in it.
bool TaskbarStripAt(POINT point, RECT* strip, bool* horizontal) {
    MONITORINFO info = {sizeof(info)};
    if (!GetMonitorInfoW(MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST), &info)) return false;
    *strip = info.rcMonitor;
    *horizontal = point.y >= info.rcWork.bottom || point.y < info.rcWork.top;
    if (point.y >= info.rcWork.bottom) {
        strip->top = info.rcWork.bottom;
    } else if (point.y < info.rcWork.top) {
        strip->bottom = info.rcWork.top;
    } else if (point.x >= info.rcWork.right) {
        strip->left = info.rcWork.right;
    } else if (point.x < info.rcWork.left) {
        strip->right = info.rcWork.left;
    } else {
        return false;
    }
    return true;
}

void ShowTrayMenu(HWND hWnd, int x, int y) {
    if (g_menuOpen) return;
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    if (g_state.airplaneMode != RadioStatus::Missing) {
        AppendMenuW(menu, MF_STRING | (g_state.airplaneMode == RadioStatus::On ? MF_CHECKED : 0),
                    MENU_AIRPLANE, L"Airplane mode");
    }
    if (g_state.wifi != RadioStatus::Missing) {
        AppendMenuW(menu, MF_STRING | (g_radioBusy[0].active ? MF_GRAYED : 0), MENU_WIFI,
                    RadioOn(0) ? L"Turn off Wi-Fi" : L"Turn on Wi-Fi");
    }
    if (g_state.bluetooth != RadioStatus::Missing) {
        AppendMenuW(menu, MF_STRING | (g_radioBusy[1].active ? MF_GRAYED : 0), MENU_BLUETOOTH,
                    RadioOn(1) ? L"Turn off Bluetooth" : L"Turn on Bluetooth");
    }
    // Read now, because Windows doesn't report when the hotspot changes.
    RadioStatus hotspot = g_state.wifi == RadioStatus::Missing ? RadioStatus::Missing
                                                               : ReadHotspotElsewhere();
    if (hotspot != RadioStatus::Missing) {
        bool usable = hotspot == RadioStatus::On || (hotspot == RadioStatus::Off && RadioOn(0));
        AppendMenuW(menu, MF_STRING | (hotspot == RadioStatus::On ? MF_CHECKED : 0) |
                    (usable ? 0 : MF_GRAYED), MENU_HOTSPOT, L"Mobile hotspot");
    }
    if (GetMenuItemCount(menu) > 0) AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, MENU_CAST, L"Cast\tWin+K");
    AppendMenuW(menu, MF_STRING, MENU_PROJECT, L"Project\tWin+P");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, MENU_NETWORK_SETTINGS, L"Network and internet settings");
    AppendMenuW(menu, MF_STRING, MENU_BLUETOOTH_SETTINGS, L"Bluetooth and devices settings");
    AppendMenuW(menu, MF_STRING, MENU_NEARBY_SETTINGS, L"Nearby sharing settings");

    // Keep the menu clear of the taskbar, which Windows draws in front of
    // menus while the Start menu is open.
    TPMPARAMS avoid = {sizeof(avoid)};
    bool horizontal = true;
    bool onTaskbar = TaskbarStripAt({x, y}, &avoid.rcExclude, &horizontal);
    UINT flags = TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON;
    if (onTaskbar) flags |= horizontal ? TPM_VERTICAL : TPM_HORIZONTAL;
    g_menuOpen = true;
    SetForegroundWindow(hWnd);
    UINT command = static_cast<UINT>(TrackPopupMenuEx(menu, flags, x, y, hWnd,
                                                      onTaskbar ? &avoid : nullptr));
    PostMessageW(hWnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
    g_menuOpen = false;

    switch (command) {
        case MENU_AIRPLANE:
            ToggleAirplaneMode(hWnd);
            break;
        case MENU_WIFI:
            ToggleRadio(hWnd, 0);
            break;
        case MENU_BLUETOOTH:
            ToggleRadio(hWnd, 1);
            break;
        case MENU_HOTSPOT: {
            Task task{TaskKind::SetHotspot};
            task.on = hotspot != RadioStatus::On;
            QueueTask(std::move(task));
            break;
        }
        case MENU_NETWORK_SETTINGS:
            OpenSystemPage(L"ms-settings:network");
            break;
        case MENU_BLUETOOTH_SETTINGS:
            OpenSystemPage(L"ms-settings:bluetooth");
            break;
        case MENU_CAST:
            OpenSystemPage(L"ms-actioncenter:controlcenter/cast");
            break;
        case MENU_PROJECT:
            OpenSystemPage(L"ms-settings-displays-topology:projection");
            break;
        case MENU_NEARBY_SETTINGS:
            OpenSystemPage(L"ms-settings:crossdevice");
            break;
    }
}

// ---------------------------------------------------------------------------
// Showing and hiding.

// Windows shows notifications in a layer above every window but its own, so
// they would cover the flyout. Quick Settings is in that layer and covers them
// instead. While the flyout is open, a notification over it is moved off
// screen, and moved back once the flyout has closed.
//
// Windows reuses a notification's window: it places it for each new
// notification, and shrinks it away when one ends. One that Windows has
// placed again in the meantime is left where Windows put it.
constexpr int NOTIFICATION_AWAY = -32000;

struct MovedNotification {
    HWND window;
    POINT home;
};
[[clang::no_destroy]] std::vector<MovedNotification> g_movedNotifications;
HWINEVENTHOOK g_notificationHook;
DWORD g_notificationProcessId;  // ShellExperienceHost of this session.

// The title Windows gives a notification's window, in the display language.
// Other windows of the process, such as Quick Settings and the clock, open
// in the same corner and must stay where they are.
const std::wstring& NotificationTitle() {
    [[clang::no_destroy]] static const std::wstring title = [] {
        WCHAR windows[MAX_PATH] = {};
        GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
        std::wstring source = L"@{" + std::wstring(windows) +
            L"\\SystemResources\\Windows.UI.ShellCommon\\Windows.UI.ShellCommon.pri"
            L"? ms-resource:///ActionCenter/AC_ToastCenter_Title}";
        WCHAR text[256] = {};
        if (SUCCEEDED(SHLoadIndirectString(source.c_str(), text, ARRAYSIZE(text), nullptr)) &&
            text[0]) {
            return std::wstring(text);
        }
        return std::wstring(L"New notification");
    }();
    return title;
}

bool IsNotificationWindow(HWND window) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (!processId || processId != g_notificationProcessId) return false;
    WCHAR className[32] = {};
    if (!GetClassNameW(window, className, ARRAYSIZE(className)) ||
        wcscmp(className, L"Windows.UI.Core.CoreWindow") != 0) {
        return false;
    }
    // Reads the title without sending a message, which could wait on a busy
    // process.
    WCHAR title[128] = {};
    InternalGetWindowText(window, title, ARRAYSIZE(title));
    return NotificationTitle() == title;
}

DWORD FindNotificationProcess() {
    DWORD session = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session)) return 0;
    DWORD found = 0;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W entry = {sizeof(entry)};
    for (BOOL more = Process32FirstW(snapshot, &entry); more && !found;
         more = Process32NextW(snapshot, &entry)) {
        DWORD processSession = 0;
        if (_wcsicmp(entry.szExeFile, L"ShellExperienceHost.exe") == 0 &&
            ProcessIdToSessionId(entry.th32ProcessID, &processSession) &&
            processSession == session) {
            found = entry.th32ProcessID;
        }
    }
    CloseHandle(snapshot);
    return found;
}

// Moves another process's window without waiting for it, so a busy shell
// cannot hold up the flyout.
constexpr UINT NOTIFICATION_MOVE_FLAGS = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                                         SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS;

void KeepNotificationAway(HWND window) {
    RECT rect;
    if (!IsWindowVisible(window) || !GetWindowRect(window, &rect)) return;
    auto moved = std::find_if(g_movedNotifications.begin(), g_movedNotifications.end(),
                              [&](const MovedNotification& item) { return item.window == window; });
    if (moved != g_movedNotifications.end()) {
        if (rect.left == NOTIFICATION_AWAY && rect.top == NOTIFICATION_AWAY) return;
        g_movedNotifications.erase(moved); // Windows has placed it again.
    }
    RECT overlap;
    if (!IntersectRect(&overlap, &rect, &g_restRect) || !IsNotificationWindow(window)) return;
    if (SetWindowPos(window, nullptr, NOTIFICATION_AWAY, NOTIFICATION_AWAY, 0, 0,
                     NOTIFICATION_MOVE_FLAGS)) {
        g_movedNotifications.push_back({window, {rect.left, rect.top}});
    }
}

void CALLBACK NotificationEvent(HWINEVENTHOOK, DWORD event, HWND window, LONG object,
                                LONG child, DWORD, DWORD) {
    if ((event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_LOCATIONCHANGE) && window &&
        object == OBJID_WINDOW && child == CHILDID_SELF &&
        GetAncestor(window, GA_ROOT) == window) {
        KeepNotificationAway(window);
    }
}

void KeepNotificationsAway() {
    if (!g_settings.moveNotifications) return;
    // Only the notifications' process is watched. Watching every process would
    // also report each pointer move.
    if (!g_notificationHook) {
        g_notificationProcessId = FindNotificationProcess();
        if (!g_notificationProcessId) return;
        g_notificationHook = SetWinEventHook(
            EVENT_OBJECT_SHOW, EVENT_OBJECT_LOCATIONCHANGE, nullptr, NotificationEvent,
            g_notificationProcessId, 0, WINEVENT_OUTOFCONTEXT);
    }
    // Notifications that are already showing. They are not listed with other
    // windows, but can be found under the flyout.
    int step = Scale(40);
    for (int y = g_restRect.top + step / 2; y < g_restRect.bottom; y += step) {
        for (int x = g_restRect.left + step / 2; x < g_restRect.right; x += step) {
            HWND window = GetAncestor(WindowFromPoint({x, y}), GA_ROOT);
            if (window && window != g_hWnd.load()) KeepNotificationAway(window);
        }
    }
}

void ReturnNotifications() {
    if (g_notificationHook) {
        UnhookWinEvent(g_notificationHook);
        g_notificationHook = nullptr;
    }
    for (const MovedNotification& moved : g_movedNotifications) {
        RECT rect;
        if (IsWindow(moved.window) && GetWindowRect(moved.window, &rect) &&
            rect.left == NOTIFICATION_AWAY && rect.top == NOTIFICATION_AWAY) {
            SetWindowPos(moved.window, nullptr, moved.home.x, moved.home.y, 0, 0,
                         NOTIFICATION_MOVE_FLAGS);
        }
    }
    g_movedNotifications.clear();
}

// Closing on an outside click. A low-level mouse hook on a thread of its own
// sees clicks that never reach the flyout, and a busy UI thread can't slow
// down the mouse. The hook only posts button presses; the UI thread decides.
constexpr UINT WM_HOOK_UPDATE = WM_APP + 1; // Thread message: hook or unhook.
// Zero while not watching. Each opening gets a new value, so a click posted
// for an earlier flyout can't close a newly opened one.
std::atomic<UINT_PTR> g_outsideClickEpoch;
UINT_PTR g_nextOutsideClickEpoch; // UI thread only.
HANDLE g_hookThread;
DWORD g_hookThreadId;

LRESULT CALLBACK OutsideClickHook(int code, WPARAM message, LPARAM data) {
    if (code == HC_ACTION &&
        (message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN ||
         message == WM_MBUTTONDOWN || message == WM_XBUTTONDOWN)) {
        UINT_PTR epoch = g_outsideClickEpoch.load();
        HWND window = g_hWnd.load();
        if (epoch && window) {
            auto* mouse = reinterpret_cast<const MSLLHOOKSTRUCT*>(data);
            PostMessageW(window, WM_APP_OUTSIDE_CLICK, static_cast<WPARAM>(epoch),
                         MAKELPARAM(mouse->pt.x, mouse->pt.y));
        }
    }
    return CallNextHookEx(nullptr, code, message, data);
}

DWORD WINAPI HookThreadProc(LPVOID ready) {
    MSG message;
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // Create the queue.
    SetEvent(static_cast<HANDLE>(ready));
    HHOOK hook = nullptr;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (message.message != WM_HOOK_UPDATE) continue;
        if (g_outsideClickEpoch.load() && !hook) {
            hook = SetWindowsHookExW(WH_MOUSE_LL, OutsideClickHook, GetModuleHandleW(nullptr), 0);
            if (!hook) {
                Wh_Log(L"WirelessQuickSettings: outside click hook unavailable, error %lu",
                       GetLastError());
            }
        } else if (!g_outsideClickEpoch.load() && hook) {
            UnhookWindowsHookEx(hook);
            hook = nullptr;
        }
    }
    if (hook) UnhookWindowsHookEx(hook);
    return 0;
}

void StartHookThread() {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) return;
    g_hookThread = CreateThread(nullptr, 0, HookThreadProc, ready, 0, &g_hookThreadId);
    if (g_hookThread) {
        WaitForSingleObject(ready, INFINITE);
    } else {
        g_hookThreadId = 0;
        Wh_Log(L"WirelessQuickSettings: hook thread failed, error %lu", GetLastError());
    }
    CloseHandle(ready);
}

void StopHookThread() {
    if (!g_hookThread) return;
    PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_hookThread, INFINITE);
    CloseHandle(g_hookThread);
    g_hookThread = nullptr;
    g_hookThreadId = 0;
}

void SetOutsideClickWatch(bool enabled) {
    if (!enabled) {
        if (!g_outsideClickEpoch.exchange(0)) return;
    } else {
        if (!g_hookThreadId) return;
        if (!g_outsideClickEpoch.load()) {
            if (++g_nextOutsideClickEpoch == 0) ++g_nextOutsideClickEpoch;
            g_outsideClickEpoch.store(g_nextOutsideClickEpoch);
        }
    }
    if (g_hookThreadId && !PostThreadMessageW(g_hookThreadId, WM_HOOK_UPDATE, 0, 0)) {
        Wh_Log(L"WirelessQuickSettings: could not update the outside click hook, error %lu",
               GetLastError());
        if (enabled) g_outsideClickEpoch.store(0);
    }
}

void HideFlyout(HWND hWnd);

// A click on the tray icon is left to the icon's own toggle, or a closing
// click could open the flyout again.
void HandleOutsideClick(HWND hWnd, UINT_PTR epoch, POINT point) {
    if (!epoch || epoch != g_outsideClickEpoch.load() || !g_settings.closeOnOutsideClick ||
        !FlyoutOpen(hWnd) || g_closeQueued || g_showingFlyout || g_showRequestPending ||
        g_menuOpen || g_scrollDrag >= 0 || GetCapture() == hWnd) {
        return;
    }
    // A layered window lets clicks through where it is fully transparent.
    RECT flyout{};
    if (GetWindowRect(hWnd, &flyout) && PtInRect(&flyout, point)) return;
    HWND hit = WindowFromPoint(point);
    if (hit && (hit == hWnd || IsChild(hWnd, hit) || GetAncestor(hit, GA_ROOTOWNER) == hWnd)) {
        return;
    }
    RECT icon{};
    if (GetTrayIconRect(&icon) && PtInRect(&icon, point)) return;
    HideFlyout(hWnd);
}

// Closing on an app switch. The window in front when the flyout opened may
// not be the flyout: Windows can refuse to activate it, for example over a
// fullscreen app. Only a later change of the window in front counts.
struct AppSwitchWatch {
    bool active = false;
    HWND baseline = nullptr;
    ULONGLONG settleUntil = 0;
};
AppSwitchWatch g_appSwitch;

// The window in front, as the flyout itself if it or its entry box is.
HWND FrontWindow(HWND hWnd) {
    HWND foreground = GetForegroundWindow();
    if (!foreground) return nullptr;
    if (foreground == hWnd || IsChild(hWnd, foreground) ||
        GetAncestor(foreground, GA_ROOTOWNER) == hWnd) {
        return hWnd;
    }
    HWND root = GetAncestor(foreground, GA_ROOT);
    return root ? root : foreground;
}

void SetAppSwitchWatch(HWND hWnd, bool enabled) {
    KillTimer(hWnd, TIMER_APP_SWITCH);
    g_appSwitch = {};
    if (!enabled || !FlyoutOpen(hWnd) || g_closeQueued) return;
    g_appSwitch = {true, FrontWindow(hWnd), GetTickCount64() + APP_SWITCH_OPEN_GRACE};
    if (!SetTimer(hWnd, TIMER_APP_SWITCH, APP_SWITCH_INTERVAL, nullptr)) {
        g_appSwitch.active = false;
        Wh_Log(L"WirelessQuickSettings: app switch timer failed, error %lu", GetLastError());
    }
}

void RememberTrayPress(HWND hWnd);

// Pressing the tray icon brings the taskbar to the front first. The icon's
// own toggle handles that press.
bool PressingTrayIcon(HWND hWnd, ULONGLONG now) {
    if (g_trayPressKnown && now - g_trayPressTime < APP_SWITCH_TRAY_GRACE) return true;
    bool left = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    bool other = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0 ||
                 (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;
    if (!left && !other) return false;
    POINT cursor{};
    RECT icon{};
    if (!GetCursorPos(&cursor) || !GetTrayIconRect(&icon) || !PtInRect(&icon, cursor)) {
        return false;
    }
    if (left && (!g_trayPressKnown || now - g_trayPressTime >= APP_SWITCH_TRAY_GRACE)) {
        RememberTrayPress(hWnd);
    }
    return true;
}

void CheckAppSwitch(HWND hWnd) {
    if (!g_appSwitch.active || !g_settings.closeOnAppSwitch || !FlyoutOpen(hWnd) ||
        g_closeQueued || g_showingFlyout || g_showRequestPending) {
        return;
    }
    HWND current = FrontWindow(hWnd);
    if (!current) return; // Windows can briefly report no window in front.
    ULONGLONG now = GetTickCount64();
    bool busy = g_menuOpen || g_scrollDrag >= 0 || GetCapture() == hWnd;
    if (now < g_appSwitch.settleUntil || current == hWnd ||
        (current != g_appSwitch.baseline && !busy && PressingTrayIcon(hWnd, now))) {
        g_appSwitch.baseline = current;
        return;
    }
    // Waits until the menu or drag ends, rather than forgetting the switch.
    if (busy) return;
    if (!g_appSwitch.baseline) {
        g_appSwitch.baseline = current;
        return;
    }
    if (current != g_appSwitch.baseline) HideFlyout(hWnd);
}

void ShowFlyout(HWND hWnd) {
    if (g_showingFlyout) return;
    g_showingFlyout = true;
    KillTimer(hWnd, TIMER_CHECK_FOCUS);
    g_closeQueued = false;
    bool opening = !FlyoutOpen(hWnd);
    bool turning = false;
    if (opening) {
        if (g_settings.openList == L"wifi") {
            g_page = Page::Wifi;
        } else if (g_settings.openList == L"bluetooth") {
            g_page = Page::Bluetooth;
        } else {
            g_page = Wh_GetIntValue(L"lastList", 0) == 1 ? Page::Bluetooth : Page::Wifi;
        }
        g_expandedKey.clear();
        g_listOrder.clear();
        g_listHeld = false;
        g_scrollY = g_scrollTarget = 0;
        g_scrollToKey.clear();
        g_rowErrors.clear();
        g_flyoutVisible.store(true);
        WakeWorker(true);
        UpdateNearbySearch();
        if (g_page == Page::Wifi && RadioOn(0) && g_settings.scanNetworks) ScanNetworks(hWnd);
        UpdateMotionPreference(hWnd);
        // A flyout that is still closing reverses from where it is.
        turning = g_closeTime != 0;
        g_closeTime = 0;
        g_openTime = g_motionEnabled ? AnimationClock() : 0;
        g_openWarmup = g_openTime && !turning;
        KillTimer(hWnd, TIMER_TRIM);
        g_pacedSince = 0;
        g_lastPaintTime = 0;
        g_hover = {};
        g_pressed = {};
        g_hoverAmounts.clear();
    }
    PositionFlyout(hWnd);
    KeepNotificationsAway();
    if (opening && g_openTime) {
        g_slideStart = turning ? g_slideOffset : static_cast<float>(g_slideTravel);
        g_fadeStart = turning ? g_fadeOpacity : g_settings.windows10Style ? 0.8f : 1.0f;
    }
    if (opening && LayeredFlyout()) {
        // A hidden layered window keeps its last frame, and its backdrop
        // effect appears the moment the window is shown. Present the first
        // frame before showing the window, so neither can flash.
        RECT client = FlyoutContentRect(hWnd);
        if (client.right > 0 && client.bottom > 0) {
            PaintTransparentFlyout(hWnd, client, g_openTime);
        }
    } else if (opening && g_openTime) {
        PlaceFlyoutFrame(hWnd, FlyoutFrameAt(g_openTime));
    }
    ShowWindow(hWnd, SW_SHOWNORMAL);
    SetOutsideClickWatch(g_settings.closeOnOutsideClick);
    SetTimer(hWnd, TIMER_REFRESH, 1000, nullptr);
    SetPaintTimer(hWnd, 16);
    BOOL foreground = SetForegroundWindow(hWnd);
    if (foreground) {
        SetFocus(hWnd);
    } else if (g_settings.closeWhenFocusIsLost) {
        SetTimer(hWnd, TIMER_CHECK_FOCUS, 150, nullptr);
    }
    InvalidateRect(hWnd, nullptr, FALSE);
    UpdateWindow(hWnd);
    g_showingFlyout = false;
    SetAppSwitchWatch(hWnd, g_settings.closeOnAppSwitch);
}

void QueueFlyoutAction(HWND hWnd, bool close) {
    KillTimer(hWnd, TIMER_CHECK_FOCUS);
    if (!g_showRequestPending) {
        g_showRequestPending = true;
        g_closeRequestPending = close;
        // Return to the shell callback before showing/activating the popup.
        if (!PostMessageW(hWnd, WM_APP_SHOW_FLYOUT, 0, 0)) {
            g_showRequestPending = false;
        }
    }
}

void RememberTrayPress(HWND hWnd) {
    g_trayPressKnown = true;
    g_trayPressWasVisible = FlyoutOpen(hWnd);
    g_trayPressTime = GetTickCount64();
}

void QueueTrayToggle(HWND hWnd, bool keyboard) {
    // The taskbar can take focus and dismiss the popup before mouse-up.
    // Use its visibility at mouse-down, so a closing click cannot reopen it.
    bool close = !keyboard && g_trayPressKnown ? g_trayPressWasVisible : FlyoutOpen(hWnd);
    g_trayPressKnown = false;
    if (g_openTime || g_closeTime) {
        if (g_openTime) {
            KillTimer(hWnd, TIMER_CHECK_FOCUS);
            if (SetForegroundWindow(hWnd)) {
                SetFocus(hWnd);
            } else if (g_settings.closeWhenFocusIsLost) {
                SetTimer(hWnd, TIMER_CHECK_FOCUS, 150, nullptr);
            }
        }
        return;
    }
    QueueFlyoutAction(hWnd, close);
}

void TrimFlyoutMemory() {
    g_blackFrame.Reset();
    g_whiteFrame.Reset();
    ClearTextCache();
}

void CompleteHide(HWND hWnd) {
    SetAppSwitchWatch(hWnd, false);
    SetOutsideClickWatch(false);
    SetPaintTimer(hWnd, 0);
    g_openTime = 0;
    g_closeTime = 0;
    g_openWarmup = false;
    g_closeQueued = false;
    ShowWindow(hWnd, SW_HIDE);
    HideCornerBackdrop();
    RestFlyoutWindow(hWnd);
    ReturnNotifications();
    g_flyoutVisible.store(false);
    UpdateNearbySearch();
    // The device's question can no longer be answered.
    if (Asking()) CancelPairing(hWnd);
    // Reopening soon is much cheaper with the buffers and text cached, so keep
    // them for a while.
    if (!SetTimer(hWnd, TIMER_TRIM, 10000, nullptr)) TrimFlyoutMemory();
}

void HideFlyout(HWND hWnd) {
    SetAppSwitchWatch(hWnd, false);
    SetOutsideClickWatch(false);
    DestroyEntry(hWnd, false);
    g_showRequestPending = false;
    KillTimer(hWnd, TIMER_CHECK_FOCUS);
    KillTimer(hWnd, TIMER_REFRESH);
    KillTimer(hWnd, TIMER_SCAN);
    g_scanSince = 0;
    g_pressed = {};
    g_scrollDrag = -1;
    g_listHeld = false;
    if (GetCapture() == hWnd) ReleaseCapture();
    if (g_closeTime) return;
    // The taskbar flyouts of Windows 10 close without an animation.
    if (!g_motionEnabled || !IsWindowVisible(hWnd) || g_openWarmup ||
        g_settings.windows10Style) {
        CompleteHide(hWnd);
        return;
    }
    // A flyout that is still opening closes once it is fully open.
    if (g_openTime) {
        g_closeQueued = true;
        return;
    }
    g_slideStart = 0.0f;
    g_fadeStart = 1.0f;
    g_closeTime = AnimationClock();
    g_pacedSince = 0;
    SetPaintTimer(hWnd, 16);
    InvalidateRect(hWnd, nullptr, FALSE);
}

// ---------------------------------------------------------------------------
// State from the worker.

void ResolvePending() {
    ULONGLONG now = GetTickCount64();
    for (auto it = g_pending.begin(); it != g_pending.end();) {
        bool done = false;
        std::wstring failure;
        bool network = it->key.rfind(L"w:", 0) == 0;
        if (IsNearbyKey(it->key)) {
            // Done once it shows with the paired devices instead.
            done = !FindDevice(it->key);
            if (!done && now - it->since > PAIR_TIMEOUT) {
                failure = L"Couldn't pair. Make sure it's in pairing mode.";
                g_pairCancel.store(true);
            }
        } else if (network) {
            const WifiNetwork* found = FindNetwork(it->key);
            bool connected = found && found->connected;
            done = connected == it->connect;
            if (!done && now - it->since > CONNECT_TIMEOUT) {
                failure = it->connect ? L"Couldn't connect to this network." : L"Couldn't disconnect.";
            }
        } else {
            const PairedDevice* found = FindDevice(it->key);
            done = !found || (!it->remove && found->connected == it->connect);
            if (!found && it->remove) SetReconnects(it->key, false);
            if (!done && now - it->since > DEVICE_TIMEOUT) {
                failure = it->remove ? L"Couldn't remove this device."
                        : it->connect ? L"Couldn't connect. Make sure it's on and nearby."
                                      : L"Couldn't disconnect.";
            }
        }
        if (done || !failure.empty()) {
            if (!failure.empty() && !it->automatic) g_rowErrors[it->key] = failure;
            it = g_pending.erase(it);
        } else {
            ++it;
        }
    }
    for (int tile = 0; tile < 2; ++tile) {
        RadioBusy& busy = g_radioBusy[tile];
        if (!busy.active) continue;
        RadioStatus status = tile == 0 ? g_state.wifi : g_state.bluetooth;
        if ((status == RadioStatus::On) == busy.target || status == RadioStatus::Missing) {
            busy.active = false;
        } else if (now - busy.since > RADIO_TIMEOUT) {
            busy.active = false;
            g_tileErrors[tile] = busy.target ? L"Couldn't turn on" : L"Couldn't turn off";
            g_tileErrorTime[tile] = now;
        }
    }
}

// Pending actions time out and tile errors go away even when nothing else
// changes. Returns whether that changes what the flyout shows.
bool ExpireTimedState() {
    bool changed = !g_pending.empty() || g_radioBusy[0].active || g_radioBusy[1].active;
    ResolvePending();
    ULONGLONG now = GetTickCount64();
    for (int tile = 0; tile < 2; ++tile) {
        if (!g_tileErrors[tile].empty() && now - g_tileErrorTime[tile] >= TILE_ERROR_TIME) {
            g_tileErrors[tile].clear();
            changed = true;
        }
    }
    return changed;
}

bool OnRow(const HitArea& hit) {
    return hit.item >= 0 && hit.kind != Hit::Toggle && hit.kind != Hit::Chevron;
}

// While the pointer is on the list, a row whose network or device is gone
// stays, so the rows below it don't move. It goes right away if an action on
// it was waiting for that.
void KeepHeldRows(const ConnectivityState& previous) {
    for (const auto& key : g_listOrder) {
        if (FindPending(key)) continue;
        if (g_page == Page::Wifi) {
            if (FindNetwork(key)) continue;
            for (const auto& network : previous.networks) {
                if (network.key != key) continue;
                g_state.networks.push_back(network);
                g_state.networks.back().connected = false;
            }
        } else if (!FindDevice(key)) {
            for (const auto& device : previous.nearby) {
                if (device.key == key) g_state.nearby.push_back(device);
            }
        }
    }
}

void ApplyState(HWND hWnd) {
    g_statePosted.store(false);
    std::vector<TaskResult> results;
    ConnectivityState previous = g_state;
    AcquireSRWLockShared(&g_sharedLock);
    g_state = g_sharedState;
    PairingPrompt prompt = g_sharedPrompt;
    ReleaseSRWLockShared(&g_sharedLock);
    // Rows moved by this update could be clicked by mistake, so they wait
    // until the pointer leaves the row it is on.
    g_listHeld = g_listHeld && OnRow(g_hover) && RadioOn(g_page == Page::Wifi ? 0 : 1);
    if (g_listHeld) KeepHeldRows(previous);
    AcquireSRWLockExclusive(&g_sharedLock);
    results = std::move(g_results);
    g_results.clear();
    ReleaseSRWLockExclusive(&g_sharedLock);

    for (const auto& result : results) {
        // The menu shows the real airplane mode state, and a failure is
        // logged.
        if (result.key == L"radio:airplane") continue;
        int tile = result.key == L"radio:wifi" ? 0 : result.key == L"radio:bluetooth" ? 1 : -1;
        if (tile >= 0) {
            g_radioBusy[tile].active = false;
            g_tileErrors[tile] = result.message;
            g_tileErrorTime[tile] = GetTickCount64();
            continue;
        }
        const PendingAction* action = FindPending(result.key);
        if (result.onlyIfPending && !action) continue;
        bool automatic = action && action->automatic;
        g_pending.erase(std::remove_if(g_pending.begin(), g_pending.end(),
            [&](const PendingAction& pending) { return pending.key == result.key; }),
            g_pending.end());
        if (!automatic) g_rowErrors[result.key] = result.message;
    }
    ResolvePending();
    TrackReconnecting(hWnd, previous);
    DisconnectCanceledDevices(hWnd);
    ShowPrompt(hWnd, std::move(prompt));

    // Clear references to networks or devices that are gone.
    std::vector<std::wstring> keys = ListKeys();
    g_listOrder = keys;
    auto listed = [&](const std::wstring& key) {
        return std::find(keys.begin(), keys.end(), key) != keys.end();
    };
    if (!g_expandedKey.empty() && !listed(g_expandedKey)) {
        g_expandedKey.clear();
        DestroyEntry(hWnd, true);
    }
    UpdateTrayIcon(hWnd, false);
    if (IsWindowVisible(hWnd)) {
        if (!g_closeTime) ResizeFlyout(hWnd);
        InvalidateRect(hWnd, nullptr, FALSE);
    }
}

void HandlePointerMove(HWND hWnd, POINT point) {
    if (g_scrollDrag >= 0) {
        DragScrollBar(hWnd, point.y);
        return;
    }
    Layout layout = BuildLayout();
    HitArea hit = HitTest(layout, point);
    if (OnRow(hit) && !g_listHeld) {
        g_listOrder = ListKeys();
        g_listHeld = true;
    }
    if (!(hit == g_hover)) {
        g_hover = hit;
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    if (!g_mouseTracking) {
        TRACKMOUSEEVENT tracking = {sizeof(tracking), TME_LEAVE, hWnd, 0};
        TrackMouseEvent(&tracking);
        g_mouseTracking = true;
    }
}

LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    // While the flyout opens or closes, painting places its backdrop.
    if (message == WM_WINDOWPOSCHANGED && !g_openTime && !g_closeTime) {
        SyncCornerBackdrop(hWnd);
    }
    if (message == g_taskbarCreatedMessage && g_taskbarCreatedMessage) {
        AddTrayIcon(hWnd);
        return 0;
    }

    switch (message) {
        case WM_CREATE: {
            Gdiplus::GdiplusStartupInput startup;
            if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &startup, nullptr) != Gdiplus::Ok) {
                g_gdiplusToken = 0;
                Wh_Log(L"WirelessQuickSettings: typography initialization failed; using GDI text");
            }
            CreateFonts(hWnd);
            UpdateTheme();
            ApplyTransparencyStyle(hWnd);
            ApplyWindowFrame(hWnd);
            UpdateMotionPreference(hWnd);
            return 0;
        }

        case WM_APP_TRAY: {
            UINT event = g_trayVersion4 ? LOWORD(lParam) : static_cast<UINT>(lParam);
            if (event == WM_LBUTTONDOWN || event == WM_LBUTTONDBLCLK) {
                RememberTrayPress(hWnd);
            }
            static bool quickSettingsWereOpen;
            if (event == WM_MBUTTONDOWN) quickSettingsWereOpen = QuickSettingsOpen();
            TrayAction action = GetTrayAction(event, g_trayVersion4);
            if (action == TrayAction::Open) {
                QueueTrayToggle(hWnd, event == NIN_KEYSELECT);
            } else if (action == TrayAction::QuickSettings) {
                if (FlyoutOpen(hWnd)) HideFlyout(hWnd);
                // The press itself can close Quick Settings.
                if (!quickSettingsWereOpen || QuickSettingsOpen()) ToggleQuickSettings();
            } else if (action == TrayAction::Menu) {
                g_trayPressKnown = false;
                // The tray callback's WM_CONTEXTMENU coordinates are not
                // reliable. Anchor keyboard menus at the icon and others at
                // the cursor.
                POINT cursor = {};
                GetCursorPos(&cursor);
                RECT iconRect = {};
                if (GetKeyState(VK_RBUTTON) >= 0 && GetTrayIconRect(&iconRect)) {
                    cursor = {iconRect.left, iconRect.bottom};
                }
                ShowTrayMenu(hWnd, cursor.x, cursor.y);
            }
            return 0;
        }

        case WM_APP_SHOW_FLYOUT:
            if (g_showRequestPending) {
                g_showRequestPending = false;
                if (g_closeRequestPending) {
                    HideFlyout(hWnd);
                } else {
                    ShowFlyout(hWnd);
                }
            }
            return 0;

        case WM_APP_STATE_CHANGED:
            ApplyState(hWnd);
            return 0;

        case WM_APP_OUTSIDE_CLICK:
            HandleOutsideClick(hWnd, static_cast<UINT_PTR>(wParam),
                               {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
            return 0;

        case WM_APP_RELOAD_SETTINGS:
            FinishFlyoutMotion(hWnd);
            DestroyEntry(hWnd, false);
            LoadSettings();
            g_transparencyFailed = false;
            UpdateTheme();
            CreateFonts(hWnd);
            ApplyTransparencyStyle(hWnd);
            ApplyWindowFrame(hWnd);
            UpdateMotionPreference(hWnd);
            UpdateTrayIcon(hWnd, true);
            UpdateNearbySearch();
            SetOutsideClickWatch(g_settings.closeOnOutsideClick && FlyoutOpen(hWnd));
            SetAppSwitchWatch(hWnd, g_settings.closeOnAppSwitch);
            if (IsWindowVisible(hWnd)) PositionFlyout(hWnd);
            if (!g_settings.moveNotifications) {
                ReturnNotifications();
            } else if (IsWindowVisible(hWnd)) {
                KeepNotificationsAway();
            }
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case WM_TIMER:
            if (wParam == TIMER_TRIM) {
                KillTimer(hWnd, TIMER_TRIM);
                if (!IsWindowVisible(hWnd)) TrimFlyoutMemory();
                return 0;
            }
            if (wParam == TIMER_APP_SWITCH) {
                CheckAppSwitch(hWnd);
                return 0;
            }
            if (wParam == TIMER_RECONNECT) {
                ResolvePending();
                ReconnectDevices(hWnd);
                return 0;
            }
            if (wParam == TIMER_SCAN) {
                KillTimer(hWnd, TIMER_SCAN);
                g_scanSince = 0;
                InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            if (wParam == TIMER_CHECK_FOCUS) {
                KillTimer(hWnd, TIMER_CHECK_FOCUS);
                HWND foreground = GetForegroundWindow();
                bool ownsFocus = foreground == hWnd ||
                    (foreground && GetAncestor(foreground, GA_ROOTOWNER) == hWnd);
                if (!g_showingFlyout && !g_showRequestPending && !g_menuOpen &&
                    g_settings.closeWhenFocusIsLost && FlyoutOpen(hWnd) && !ownsFocus &&
                    GetCapture() != hWnd) {
                    HideFlyout(hWnd);
                }
                return 0;
            }
            if (wParam == TIMER_FRAME && IsWindowVisible(hWnd)) {
                // Finish the motion if paint messages stop coming, so the
                // flyout can't get stuck half way.
                ULONGLONG sliding = g_closeTime ? g_closeTime : g_openTime;
                if (sliding && AnimationClock() - sliding > 1000000) FinishFlyoutMotion(hWnd);
                InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            if (wParam == TIMER_REFRESH) {
                if (FlyoutOpen(hWnd) && ExpireTimedState()) InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            break;

        case WM_PAINT:
            if (IsWindowVisible(hWnd)) {
                PaintFlyout(hWnd);
            } else {
                ValidateRect(hWnd, nullptr);
            }
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_MOUSEMOVE:
            HandlePointerMove(hWnd, {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
            return 0;

        case WM_MOUSELEAVE:
            g_mouseTracking = false;
            g_hover = {};
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            HitArea hit = HitTest(BuildLayout(), point);
            // Clicking anywhere but the row asking for a key closes its entry.
            // A device's PIN entry stays until it is answered.
            if (g_entry && !(Asking() && g_entryKey == g_prompt.key)) {
                std::vector<std::wstring> keys = ListKeys();
                bool entryRow = hit.item >= 0 && hit.item < static_cast<int>(keys.size()) &&
                                keys[hit.item] == g_entryKey &&
                                (hit.kind == Hit::Primary || hit.kind == Hit::Secondary);
                if (!entryRow && hit.kind != Hit::None && hit.kind != Hit::ScrollBar) {
                    DestroyEntry(hWnd, false);
                    ResizeFlyout(hWnd);
                    hit = HitTest(BuildLayout(), point);
                }
            }
            // Typing still goes to the key entry while it is open.
            SetFocus(g_entryEdit ? g_entryEdit : hWnd);
            g_pressed = hit;
            g_hover = hit;
            if (hit.kind != Hit::None) SetCapture(hWnd);
            if (hit.kind == Hit::ScrollBar) PressScrollBar(hWnd, point.y);
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }

        case WM_LBUTTONUP: {
            HitArea pressed = g_pressed;
            g_pressed = {};
            g_scrollDrag = -1;
            if (GetCapture() == hWnd) ReleaseCapture();
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (pressed.kind != Hit::None && HitTest(BuildLayout(), point) == pressed) {
                Activate(hWnd, pressed);
            }
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }

        case WM_CAPTURECHANGED:
            if (reinterpret_cast<HWND>(lParam) != hWnd) {
                g_pressed = {};
                g_scrollDrag = -1;
            }
            return 0;

        case WM_RBUTTONUP: {
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            HitArea hit = HitTest(BuildLayout(), point);
            if (hit.item >= 0 && hit.kind != Hit::Toggle && hit.kind != Hit::Chevron) {
                POINT screen = point;
                ClientToScreen(hWnd, &screen);
                ShowItemMenu(hWnd, hit.item, screen);
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            // A touchpad sends fractions of a wheel notch.
            ScrollList(hWnd, -MulDiv(GET_WHEEL_DELTA_WPARAM(wParam), RowHeight(), WHEEL_DELTA));
            return 0;
        }

        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                if (Asking() && g_expandedKey == g_prompt.key) {
                    CancelPairing(hWnd);
                } else if (!g_expandedKey.empty()) {
                    DestroyEntry(hWnd, true);
                    g_expandedKey.clear();
                    ResizeFlyout(hWnd);
                } else {
                    HideFlyout(hWnd);
                }
                return 0;
            }
            if (wParam == VK_PRIOR || wParam == VK_NEXT) {
                int page = ListHeight() - RowHeight();
                ScrollList(hWnd, wParam == VK_NEXT ? page : -page);
                return 0;
            }
            break;

        case WM_ACTIVATE:
            if (LOWORD(wParam) != WA_INACTIVE) {
                KillTimer(hWnd, TIMER_CHECK_FOCUS);
            } else if (!g_showingFlyout && !g_showRequestPending && !g_menuOpen &&
                       g_settings.closeWhenFocusIsLost && IsWindowVisible(hWnd)) {
                // Activation can arrive before the tray's mouse-down callback,
                // so note the press here.
                POINT cursor = {};
                RECT iconRect = {};
                if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) && GetCursorPos(&cursor) &&
                    GetTrayIconRect(&iconRect) && PtInRect(&iconRect, cursor)) {
                    RememberTrayPress(hWnd);
                }
                // Check the foreground window again once the shell settles.
                SetTimer(hWnd, TIMER_CHECK_FOCUS, 150, nullptr);
            }
            break;

        case WM_SETTINGCHANGE:
            UpdateMotionPreference(hWnd);
            if (lParam && wcscmp(reinterpret_cast<PCWSTR>(lParam), L"ImmersiveColorSet") == 0) {
                if (g_settings.theme == L"system" || g_settings.accentBackground) UpdateTheme();
                ApplyBackdropBlur(hWnd);
                UpdateTrayIcon(hWnd, true);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            break;

        case WM_DWMCOLORIZATIONCOLORCHANGED:
            UpdateTheme();
            // The background can change too, and with it the frosted glass tint.
            if (g_settings.accentBackground) ApplyBackdropBlur(hWnd);
            InvalidateRect(hWnd, nullptr, FALSE);
            break;

        case WM_POWERBROADCAST:
            // Not sent when the computer wakes without a user, such as for
            // maintenance.
            if (wParam == PBT_APMRESUMESUSPEND) StartReconnecting(hWnd);
            break;

        case WM_DISPLAYCHANGE:
            UpdateTrayIcon(hWnd, true);
            if (IsWindowVisible(hWnd)) PositionFlyout(hWnd);
            break;

        case WM_DPICHANGED: {
            DestroyEntry(hWnd, false);
            g_dpi = HIWORD(wParam);
            CreateFonts(hWnd);
            UpdateTrayIcon(hWnd, true);
            if (IsWindowVisible(hWnd)) PositionFlyout(hWnd);
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }

        case WM_DESTROY:
            SetAppSwitchWatch(hWnd, false);
            SetOutsideClickWatch(false);
            DestroyEntry(hWnd, false);
            g_blackFrame.Reset();
            g_whiteFrame.Reset();
            KillTimer(hWnd, TIMER_FRAME);
            KillTimer(hWnd, TIMER_REFRESH);
            KillTimer(hWnd, TIMER_CHECK_FOCUS);
            KillTimer(hWnd, TIMER_SCAN);
            KillTimer(hWnd, TIMER_TRIM);
            KillTimer(hWnd, TIMER_RECONNECT);
            g_showRequestPending = false;
            ReturnNotifications();
            RemoveTrayIcon(hWnd);
            DeleteFonts();
            if (g_gdiplusToken) {
                Gdiplus::GdiplusShutdown(g_gdiplusToken);
                g_gdiplusToken = 0;
            }
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hWnd, message, wParam, lParam);
}

constexpr PCWSTR WINDOW_CLASS_NAME = L"WindhawkWirelessQuickSettings";

DWORD WINAPI ThreadProc(LPVOID) {
    if (!SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) {
        Wh_Log(L"WirelessQuickSettings: per-monitor DPI setup failed, error %lu", GetLastError());
    }
    HRESULT comResult = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(comResult)) {
        SetEvent(g_windowReadyEvent);
        return 1;
    }
    g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    // No CS_DROPSHADOW: that shadow stays behind when the flyout slides open,
    // and Windows 11 gives a rounded window a shadow of its own.
    windowClass.style = CS_DBLCLKS;
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = GetModuleHandleW(nullptr);
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.lpszClassName = WINDOW_CLASS_NAME;
    if (!RegisterClassExW(&windowClass)) {
        Wh_Log(L"WirelessQuickSettings: RegisterClassExW failed, error %lu", GetLastError());
        SetEvent(g_windowReadyEvent);
        CoUninitialize();
        return 1;
    }

    WNDCLASSEXW entryClass{};
    entryClass.cbSize = sizeof(entryClass);
    entryClass.lpfnWndProc = EntryProc;
    entryClass.hInstance = windowClass.hInstance;
    entryClass.hCursor = LoadCursorW(nullptr, IDC_IBEAM);
    entryClass.lpszClassName = ENTRY_CLASS;
    if (!RegisterClassExW(&entryClass)) {
        Wh_Log(L"WirelessQuickSettings: key entry unavailable, error %lu", GetLastError());
    }

    HWND hWnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, WINDOW_CLASS_NAME,
                                L"Wireless", WS_POPUP, 0, 0, 400, 400, nullptr, nullptr,
                                windowClass.hInstance, nullptr);
    if (!hWnd) {
        Wh_Log(L"WirelessQuickSettings: CreateWindowExW failed, error %lu", GetLastError());
        UnregisterClassW(ENTRY_CLASS, windowClass.hInstance);
        UnregisterClassW(WINDOW_CLASS_NAME, windowClass.hInstance);
        SetEvent(g_windowReadyEvent);
        CoUninitialize();
        return 1;
    }

    g_hWnd.store(hWnd);
    AddTrayIcon(hWnd);
    StartWorker();
    StartHookThread();
    if (JustSignedIn()) StartReconnecting(hWnd);
    // Computers with modern standby send WM_POWERBROADCAST only on request.
    HPOWERNOTIFY powerNotification =
        RegisterSuspendResumeNotification(hWnd, DEVICE_NOTIFY_WINDOW_HANDLE);
    SetEvent(g_windowReadyEvent);

    MSG message;
    BOOL result;
    while ((result = GetMessageW(&message, nullptr, 0, 0)) != 0) {
        if (result == -1) {
            Wh_Log(L"WirelessQuickSettings: GetMessage failed, error %lu", GetLastError());
            break;
        }
        if (message.hwnd == g_entryEdit && message.message == WM_KEYDOWN) {
            if (message.wParam == VK_RETURN || message.wParam == VK_ESCAPE) {
                std::vector<std::wstring> keys = ListKeys();
                auto key = std::find(keys.begin(), keys.end(), g_entryKey);
                if (key != keys.end()) {
                    ActivateRow(hWnd, static_cast<int>(key - keys.begin()),
                                message.wParam == VK_RETURN ? Hit::Primary : Hit::Secondary);
                } else {
                    DestroyEntry(hWnd, true);
                }
                continue;
            }
            if (message.wParam == 'A' && (GetKeyState(VK_CONTROL) & 0x8000)) {
                SendMessageW(g_entryEdit, EM_SETSEL, 0, -1);
                continue;
            }
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    // The worker posts to the window; stop it while the window still exists.
    StopHookThread();
    StopWorker();
    if (powerNotification) UnregisterSuspendResumeNotification(powerNotification);
    if (IsWindow(hWnd)) DestroyWindow(hWnd);
    g_hWnd.store(nullptr);
    FreeCornerBackdrop();
    UnregisterClassW(ENTRY_CLASS, windowClass.hInstance);
    UnregisterClassW(WINDOW_CLASS_NAME, windowClass.hInstance);
    if (g_trayIcon) {
        DestroyIcon(g_trayIcon);
        g_trayIcon = nullptr;
    }
    CoUninitialize();
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    LoadSettings();
    g_windowReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_windowReadyEvent) {
        Wh_Log(L"WirelessQuickSettings: CreateEvent failed, error %lu", GetLastError());
        return FALSE;
    }
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, nullptr);
    if (!g_thread) {
        Wh_Log(L"WirelessQuickSettings: CreateThread failed, error %lu", GetLastError());
        CloseHandle(g_windowReadyEvent);
        g_windowReadyEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_windowReadyEvent) WaitForSingleObject(g_windowReadyEvent, 5000);
    if (HWND hWnd = g_hWnd.load()) PostMessageW(hWnd, WM_APP_RELOAD_SETTINGS, 0, 0);
}

void WhTool_ModUninit() {
    if (g_windowReadyEvent) WaitForSingleObject(g_windowReadyEvent, 5000);
    if (HWND hWnd = g_hWnd.load()) PostMessageW(hWnd, WM_CLOSE, 0, 0);
    if (g_thread) {
        DWORD result = WaitForSingleObject(g_thread, 8000);
        if (result != WAIT_OBJECT_0) {
            // The caller immediately exits this dedicated tool process. Keep
            // handles alive until then: the UI thread might still use them.
            Wh_Log(L"WirelessQuickSettings: UI shutdown did not complete; exiting the dedicated tool process");
            return;
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_windowReadyEvent) {
        CloseHandle(g_windowReadyEvent);
        g_windowReadyEvent = nullptr;
    }
}

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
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
        if (wcscmp(argv[i], L"-service") == 0 || wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) isCurrentToolModProcess = true;
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) return FALSE;

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex = CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }
        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }
        if (!WhTool_ModInit()) ExitProcess(1);

        IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);
        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;
        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) return FALSE;

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) return;

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR commandLine[MAX_PATH + 2 +
                      (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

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
        LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes,
        WINBOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment,
        LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation, PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule, "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine, nullptr, nullptr,
                                 FALSE, NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi,
                                 nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) return;
    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) return;
    WhTool_ModUninit();
    ExitProcess(0);
}

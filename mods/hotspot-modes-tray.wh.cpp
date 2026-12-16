// ==WindhawkMod==
// @id              hotspot-modes-tray
// @name            Hotspot Modes Tray
// @description     Tray button for Mobile Hotspot with two modes: Share internet, or Private network (works offline, keeps the laptop off Wi-Fi networks)
// @version         1.1.0
// @author          arfan
// @github          https://github.com/marfanwicaksono
// @homepage        https://github.com/marfanwicaksono/hotspot-modes-tray
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32 -lgdi32 -ladvapi32 -lwlanapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hotspot Modes Tray

A tray icon (bottom right of the taskbar) that controls Mobile Hotspot.

## Modes
* **Share internet**: a normal hotspot that shares the laptop's internet connection.
  Green dot on the icon.
* **Private network**: works with no internet at all. The hotspot is bound to a
  loopback adapter, and the laptop is kept off every Wi-Fi network (if it
  auto-connects, it is disconnected right away). Devices reach the laptop at
  192.168.137.1. Blue dot on the icon.

The Wi-Fi radio is turned on automatically when needed, because the hotspot is
broadcast by the Wi-Fi radio. It can't run if Wi-Fi is switched off by a
hardware switch or key.

## Requirements
* Windows 10 or 11, and a Wi-Fi adapter that supports Mobile Hotspot (Settings >
  Network & internet > Mobile hotspot must exist and turn on).
* Share internet needs no setup.
* Private network needs a loopback adapter, installed once (below).

## One-time setup for Private network
Windows only starts a hotspot when it's attached to a network adapter. Offline,
a loopback adapter plays that role. Installing it needs administrator rights,
but no commands:

1. Press Win+R, run `hdwwiz`, click Next.
2. Choose **Install the hardware that I manually select from a list (Advanced)**.
3. Pick **Network adapters**, then manufacturer **Microsoft**, then
   **Microsoft KM-TEST Loopback Adapter**, and finish the wizard.

The mod finds this adapter by itself. Don't give it an IP address, gateway or
DNS: none of that is needed.

## Controls
* **Left click** or **Ctrl+Alt+H**: turn off, or turn on in the "click" mode
* **Right click**: pick a mode, see devices, copy the password, open settings
* **Windhawk**: the mod can start a mode when it loads and stop the hotspot when
  you disable it (see settings)

If the icon is hidden, show it in Settings > Personalization > Taskbar > Other
system tray icons (it's listed as Windows Explorer).

## Good to know
* **Use the tray icon, not Quick Settings, to turn it on offline.** Windows
  greys out the Quick Settings hotspot tile when there's no internet. Turning the
  hotspot off from Quick Settings is fine; the mod notices.
* **Private network blocks Wi-Fi by disconnecting.** The mod runs without
  administrator rights, so it can't block networks outright. If the laptop
  auto-joins a network, it's disconnected right away, so Wi-Fi may show as
  connected for a moment. A wired (Ethernet) connection isn't touched.
* **Leaving Private network reconnects Wi-Fi** to the strongest saved network
  that's set to connect automatically.
* **Reaching the laptop from a phone.** Windows usually treats the hotspot
  network as Public, so the firewall can block shared folders or a local server
  at 192.168.137.1. Allow your app through Windows Firewall for Public networks.
* **Restarting Explorer** turns the hotspot off when "Turn hotspot off when the
  mod is disabled" is on. Set "When the mod loads" to the last used mode to turn
  it back on by itself.
* Don't run this together with another tool that controls Mobile Hotspot.

## Troubleshooting
* **"No KM-TEST loopback adapter found"**: do the setup above. If you renamed
  the adapter and also set a name in the mod's settings, they must match.
* **"No internet connection to share"**: the laptop is offline. Use Private
  network instead.
* **"Wi-Fi is turned off"**: the mod couldn't turn the Wi-Fi radio on, usually
  because of a hardware switch or key. Turn Wi-Fi on and try again.
* For anything else, open the mod's **Logs** tab in Windhawk and include the log
  when reporting a problem.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- onEnable: nothing
  $name: When the mod loads
  $description: Runs when you enable the mod and every time Explorer starts (for example at sign-in)
  $options:
  - nothing: Do nothing
  - last: Turn on in the last used mode
  - share: Turn on in Share internet mode
  - private: Turn on in Private network mode
- stopOnDisable: true
  $name: Turn hotspot off when the mod is disabled
  $description: Also applies when Explorer exits or restarts
- clickMode: last
  $name: Left click / hotkey turns on in
  $options:
  - last: Last used mode
  - share: Share internet
  - private: Private network
- upstream: ""
  $name: Loopback adapter name (optional)
  $description: Leave empty to find the KM-TEST loopback adapter automatically. To use a different adapter for Private network mode, enter its name as shown in Network Connections (ncpa.cpl).
- keepAlive: false
  $name: Keep alive
  $description: If the hotspot goes off while a mode is active, start it again (at most every 30 seconds). Turn off from the tray icon to stop it.
- disableIdleTimeout: true
  $name: Disable the "no devices connected" auto-off timeout
- pollSeconds: 5
  $name: Status refresh interval (seconds)
- ssid: ""
  $name: Network name (optional)
  $description: Applied the next time the hotspot starts. Leave empty to keep the current one.
- passphrase: ""
  $name: Password (optional, 8 to 63 characters)
- band: keep
  $name: Wi-Fi band
  $options:
  - keep: Keep current setting
  - auto: Any available
  - ghz24: 2.4 GHz
  - ghz5: 5 GHz
- notifications: true
  $name: Show notifications
- hotkey: true
  $name: Enable Ctrl+Alt hotkey
- hotkeyKey: H
  $name: Hotkey key (Ctrl+Alt+this key)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <objbase.h>
#include <wlanapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cwctype>
#include <deque>
#include <functional>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Networking.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.Networking.NetworkOperators.h>

namespace WN = winrt::Windows::Networking;
namespace WNC = winrt::Windows::Networking::Connectivity;
namespace WNO = winrt::Windows::Networking::NetworkOperators;
namespace WDR = winrt::Windows::Devices::Radios;

// ===================================================================
// Modes and settings
// ===================================================================

enum Mode : int { ModeNone = 0, ModeShare = 1, ModePrivate = 2 };

static const wchar_t* ModeName(int m) {
    switch (m) {
        case ModeShare: return L"Share internet";
        case ModePrivate: return L"Private network";
        default: return L"";
    }
}

enum class BandChoice { Keep, Auto, Ghz24, Ghz5 };

struct Settings {
    std::wstring onEnable = L"nothing";  // nothing | last | share | private
    bool stopOnDisable = true;
    std::wstring clickMode = L"last";  // last | share | private
    std::wstring upstream;
    bool keepAlive = false;
    bool disableIdleTimeout = true;
    int pollSeconds = 5;
    std::wstring ssid;
    std::wstring passphrase;
    BandChoice band = BandChoice::Keep;
    bool notifications = true;
    bool hotkey = true;
    wchar_t hotkeyKey = L'H';
};

static std::mutex g_settingsMutex;
static Settings g_settings;

static std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) return L"";
    size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}

static std::wstring Upper(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) { return (wchar_t)towupper(c); });
    return s;
}

static bool EqualsI(const std::wstring& a, const std::wstring& b) {
    return !a.empty() && _wcsicmp(a.c_str(), b.c_str()) == 0;
}

static bool ContainsI(const std::wstring& haystack, const std::wstring& needle) {
    return Upper(haystack).find(Upper(needle)) != std::wstring::npos;
}

static std::wstring GetStringSetting(PCWSTR name) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring r = v ? v : L"";
    Wh_FreeStringSetting(v);
    return Trim(r);
}

static void LoadSettings() {
    Settings s;
    s.onEnable = GetStringSetting(L"onEnable");
    s.stopOnDisable = Wh_GetIntSetting(L"stopOnDisable") != 0;
    s.clickMode = GetStringSetting(L"clickMode");
    s.upstream = GetStringSetting(L"upstream");
    s.keepAlive = Wh_GetIntSetting(L"keepAlive") != 0;
    s.disableIdleTimeout = Wh_GetIntSetting(L"disableIdleTimeout") != 0;
    s.pollSeconds = std::clamp(Wh_GetIntSetting(L"pollSeconds"), 2, 300);
    s.ssid = GetStringSetting(L"ssid");
    s.passphrase = GetStringSetting(L"passphrase");

    std::wstring band = GetStringSetting(L"band");
    if (band == L"auto") s.band = BandChoice::Auto;
    else if (band == L"ghz24") s.band = BandChoice::Ghz24;
    else if (band == L"ghz5") s.band = BandChoice::Ghz5;
    else s.band = BandChoice::Keep;

    s.notifications = Wh_GetIntSetting(L"notifications") != 0;
    s.hotkey = Wh_GetIntSetting(L"hotkey") != 0;
    std::wstring key = GetStringSetting(L"hotkeyKey");
    s.hotkeyKey = key.empty() ? L'H' : (wchar_t)towupper(key[0]);

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = s;
}

static Settings GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ===================================================================
// Shared state
// ===================================================================

enum class HsState { Unknown, Off, On, Transition, Unavailable };

struct HsStatus {
    HsState state = HsState::Unknown;
    std::wstring ssid;
    std::wstring passphrase;
    std::wstring error;
    unsigned clientCount = 0;
    unsigned maxClients = 0;
    std::vector<std::wstring> clients;
    std::wstring toast;  // one-shot notification text
};

constexpr UINT WM_APP_TRAY = WM_APP + 1;
constexpr UINT WM_APP_STATUS = WM_APP + 2;
constexpr UINT WM_APP_RELOAD = WM_APP + 3;
constexpr UINT kTrayId = 1;
constexpr UINT_PTR kPollTimer = 1;
constexpr int kHotkeyId = 1;
constexpr ULONGLONG kKeepAliveBackoffMs = 30000;
constexpr wchar_t kWindowClass[] = L"WindhawkHotspotModesTray";

static std::atomic<HWND> g_hwnd{nullptr};
static HANDLE g_stopEvent = nullptr;
static HANDLE g_uiThread = nullptr;

static std::atomic<int> g_activeMode{ModeNone};   // mode of the running hotspot
static std::atomic<int> g_desiredMode{ModeNone};  // what the user asked for (for keep alive)
static std::atomic<int> g_lastMode{ModeShare};    // remembered between sessions
static std::atomic<bool> g_busy{false};
static std::atomic<bool> g_refreshPending{false};
static std::atomic<ULONGLONG> g_lastStartAttempt{0};

static std::mutex g_statusMutex;
static HsStatus g_status;
static std::wstring g_lastError;  // guarded by g_statusMutex

static HANDLE g_wlan = nullptr;
static std::atomic<bool> g_owner{false};  // true only in the Explorer process that owns the taskbar

static void SetActiveMode(int m) {
    g_activeMode = m;
    Wh_SetIntValue(L"activeMode", m);
    if (m != ModeNone) {
        g_lastMode = m;
        Wh_SetIntValue(L"lastMode", m);
    }
}

static void NotifyUi() {
    if (HWND h = g_hwnd.load()) PostMessageW(h, WM_APP_STATUS, 0, 0);
}

static void PublishStatus(HsStatus st) {
    {
        std::lock_guard<std::mutex> lock(g_statusMutex);
        if (st.state == HsState::On) g_lastError.clear();
        if (st.error.empty()) st.error = g_lastError;
        g_status = std::move(st);
    }
    NotifyUi();
}

static void PublishTransition() {
    {
        std::lock_guard<std::mutex> lock(g_statusMutex);
        g_status.state = HsState::Transition;
        g_status.toast.clear();
    }
    NotifyUi();
}

static HsStatus TakeStatus() {
    std::lock_guard<std::mutex> lock(g_statusMutex);
    HsStatus copy = g_status;
    g_status.toast.clear();
    return copy;
}

// ===================================================================
// Background worker (all blocking calls happen here)
// ===================================================================

class Worker {
public:
    void Start() {
        m_thread = std::thread([this] { Run(); });
    }

    void Post(std::function<void()> fn) {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            if (m_stop) return;
            m_queue.push_back(std::move(fn));
        }
        m_cv.notify_one();
    }

    // drain = finish queued tasks before exiting
    void Stop(bool drain) {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            if (!drain) m_queue.clear();
            m_stop = true;
        }
        m_cv.notify_all();
        if (m_thread.joinable()) m_thread.join();
    }

private:
    void Run() {
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
        } catch (...) {
        }
        for (;;) {
            std::function<void()> fn;
            {
                std::unique_lock<std::mutex> lock(m_mutex);
                m_cv.wait(lock, [this] { return m_stop || !m_queue.empty(); });
                if (m_queue.empty()) break;  // stopping and nothing left
                fn = std::move(m_queue.front());
                m_queue.pop_front();
            }
            try {
                fn();
            } catch (winrt::hresult_error const& e) {
                Wh_Log(L"Worker error: %s", e.message().c_str());
            } catch (...) {
                Wh_Log(L"Worker: unknown exception");
            }
        }
        winrt::uninit_apartment();
    }

    std::thread m_thread;
    std::mutex m_mutex;
    std::condition_variable m_cv;
    std::deque<std::function<void()>> m_queue;
    bool m_stop = false;
};

static Worker g_worker;

// ===================================================================
// Wi-Fi radio and client connection control
// ===================================================================

static void EnableWifiRadio() {
    try {
        WDR::Radio::RequestAccessAsync().get();
        for (auto const& radio : WDR::Radio::GetRadiosAsync().get()) {
            if (radio.Kind() == WDR::RadioKind::WiFi && radio.State() != WDR::RadioState::On) {
                Wh_Log(L"Turning Wi-Fi radio on");
                radio.SetStateAsync(WDR::RadioState::On).get();
                Sleep(3000);
            }
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Could not turn on Wi-Fi radio: %s", e.message().c_str());
    }
}

// Disconnect the laptop from any normal Wi-Fi network (not the hotspot itself).
static void DisconnectWifiClients() {
    if (!g_wlan || !g_owner) return;
    PWLAN_INTERFACE_INFO_LIST list = nullptr;
    if (WlanEnumInterfaces(g_wlan, nullptr, &list) != ERROR_SUCCESS || !list) return;

    for (DWORD i = 0; i < list->dwNumberOfItems; i++) {
        WLAN_INTERFACE_INFO& info = list->InterfaceInfo[i];
        if (ContainsI(info.strInterfaceDescription, L"Direct")) continue;  // hotspot virtual adapter
        if (info.isState != wlan_interface_state_connected) continue;

        DWORD size = 0;
        PWLAN_CONNECTION_ATTRIBUTES conn = nullptr;
        if (WlanQueryInterface(g_wlan, &info.InterfaceGuid, wlan_intf_opcode_current_connection, nullptr, &size,
                               (PVOID*)&conn, nullptr) == ERROR_SUCCESS &&
            conn) {
            bool infrastructure = conn->wlanAssociationAttributes.dot11BssType == dot11_BSS_type_infrastructure;
            std::wstring profile = conn->strProfileName;
            WlanFreeMemory(conn);
            if (!infrastructure) continue;

            DWORD r = WlanDisconnect(g_wlan, &info.InterfaceGuid, nullptr);
            Wh_Log(L"Private mode: disconnected from \"%s\" (result %u)", profile.c_str(), r);
        }
    }
    WlanFreeMemory(list);
}

static bool IsAutoConnectProfile(const GUID& ifGuid, const wchar_t* profile) {
    LPWSTR xml = nullptr;
    DWORD flags = 0, access = 0;
    if (WlanGetProfile(g_wlan, &ifGuid, profile, nullptr, &xml, &flags, &access) != ERROR_SUCCESS || !xml)
        return false;
    bool autoMode = wcsstr(xml, L"<connectionMode>auto</connectionMode>") != nullptr;
    WlanFreeMemory(xml);
    return autoMode;
}

// After Private mode, Windows treats our disconnect as a manual one and won't rejoin
// on its own. Scan and connect to the strongest saved network set to connect automatically.
static bool ReconnectWifi() {
    if (!g_wlan || !g_owner) return false;
    PWLAN_INTERFACE_INFO_LIST list = nullptr;
    if (WlanEnumInterfaces(g_wlan, nullptr, &list) != ERROR_SUCCESS || !list) return false;

    std::vector<GUID> interfaces;
    for (DWORD i = 0; i < list->dwNumberOfItems; i++) {
        WLAN_INTERFACE_INFO& info = list->InterfaceInfo[i];
        if (ContainsI(info.strInterfaceDescription, L"Direct")) continue;
        if (info.isState == wlan_interface_state_connected) {
            WlanFreeMemory(list);
            return true;  // already connected
        }
        interfaces.push_back(info.InterfaceGuid);
        WlanScan(g_wlan, &info.InterfaceGuid, nullptr, nullptr, nullptr);
    }
    WlanFreeMemory(list);
    if (interfaces.empty()) return false;

    Sleep(4000);  // let the scan finish

    bool started = false;
    for (const GUID& ifGuid : interfaces) {
        PWLAN_AVAILABLE_NETWORK_LIST nets = nullptr;
        if (WlanGetAvailableNetworkList(g_wlan, &ifGuid, 0, nullptr, &nets) != ERROR_SUCCESS || !nets) continue;

        std::wstring bestProfile;
        DOT11_BSS_TYPE bestType = dot11_BSS_type_infrastructure;
        ULONG bestSignal = 0;
        for (DWORD n = 0; n < nets->dwNumberOfItems; n++) {
            WLAN_AVAILABLE_NETWORK& net = nets->Network[n];
            if (!(net.dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE) || !net.bNetworkConnectable) continue;
            if (net.strProfileName[0] == L'\0') continue;
            if (net.dot11BssType != dot11_BSS_type_infrastructure) continue;
            if (!IsAutoConnectProfile(ifGuid, net.strProfileName)) continue;
            if (bestProfile.empty() || net.wlanSignalQuality > bestSignal) {
                bestProfile = net.strProfileName;
                bestType = net.dot11BssType;
                bestSignal = net.wlanSignalQuality;
            }
        }
        WlanFreeMemory(nets);
        if (bestProfile.empty()) continue;

        WLAN_CONNECTION_PARAMETERS params = {};
        params.wlanConnectionMode = wlan_connection_mode_profile;
        params.strProfile = bestProfile.c_str();
        params.dot11BssType = bestType;
        DWORD r = WlanConnect(g_wlan, &ifGuid, &params, nullptr);
        Wh_Log(L"Reconnecting Wi-Fi to \"%s\" (signal %u%%, result %u)", bestProfile.c_str(), bestSignal, r);
        if (r == ERROR_SUCCESS) started = true;
    }
    return started;
}

static VOID WINAPI WlanNotificationCallback(PWLAN_NOTIFICATION_DATA data, PVOID) {
    if (!data || data->NotificationSource != WLAN_NOTIFICATION_SOURCE_ACM) return;
    if (data->NotificationCode != wlan_notification_acm_connection_complete) return;
    if (!g_owner || g_activeMode != ModePrivate) return;
    g_worker.Post([] {
        if (g_activeMode == ModePrivate) DisconnectWifiClients();
    });
}

static void OpenWlan() {
    DWORD version = 0;
    if (WlanOpenHandle(2, nullptr, &version, &g_wlan) != ERROR_SUCCESS) {
        g_wlan = nullptr;
        Wh_Log(L"WlanOpenHandle failed");
        return;
    }
    WlanRegisterNotification(g_wlan, WLAN_NOTIFICATION_SOURCE_ACM, FALSE, WlanNotificationCallback, nullptr, nullptr,
                             nullptr);
}

static void CloseWlan() {
    if (!g_wlan) return;
    WlanRegisterNotification(g_wlan, WLAN_NOTIFICATION_SOURCE_NONE, FALSE, nullptr, nullptr, nullptr, nullptr);
    WlanCloseHandle(g_wlan, nullptr);
    g_wlan = nullptr;
}

// ===================================================================
// Connection profiles
// ===================================================================

static const wchar_t kNetClassKey[] =
    L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}";
static const wchar_t kNetworkKey[] =
    L"SYSTEM\\CurrentControlSet\\Control\\Network\\{4D36E972-E325-11CE-BFC1-08002BE10318}\\";

static std::wstring RegString(HKEY root, const std::wstring& subKey, PCWSTR value) {
    wchar_t buf[512];
    DWORD size = sizeof(buf);
    if (RegGetValueW(root, subKey.c_str(), value, RRF_RT_REG_SZ, nullptr, buf, &size) == ERROR_SUCCESS)
        return buf;
    return L"";
}

static std::map<std::wstring, std::wstring> LoadAdapterDescriptions() {
    std::map<std::wstring, std::wstring> result;
    HKEY hk;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, kNetClassKey, 0, KEY_READ, &hk) != ERROR_SUCCESS) return result;
    wchar_t name[256];
    for (DWORD i = 0;; i++) {
        DWORD len = ARRAYSIZE(name);
        LONG r = RegEnumKeyExW(hk, i, name, &len, nullptr, nullptr, nullptr, nullptr);
        if (r == ERROR_NO_MORE_ITEMS) break;
        if (r != ERROR_SUCCESS) continue;
        std::wstring id = RegString(hk, name, L"NetCfgInstanceId");
        if (!id.empty()) result[Upper(id)] = RegString(hk, name, L"DriverDesc");
    }
    RegCloseKey(hk);
    return result;
}

static std::wstring GuidString(winrt::guid const& g) {
    GUID raw;
    memcpy(&raw, &g, sizeof(raw));
    wchar_t buf[64] = {};
    StringFromGUID2(raw, buf, ARRAYSIZE(buf));
    return Upper(buf);
}

// Loopback adapter profile (Private network mode)
static WNC::ConnectionProfile GetLoopbackProfile(const Settings& s, std::wstring& err) {
    auto descriptions = LoadAdapterDescriptions();
    for (auto const& p : WNC::NetworkInformation::GetConnectionProfiles()) {
        auto adapter = p.NetworkAdapter();
        if (!adapter) continue;
        std::wstring guid = GuidString(adapter.NetworkAdapterId());
        std::wstring friendly =
            RegString(HKEY_LOCAL_MACHINE, std::wstring(kNetworkKey) + guid + L"\\Connection", L"Name");
        auto it = descriptions.find(guid);
        std::wstring desc = it != descriptions.end() ? it->second : L"";

        bool match = s.upstream.empty()
                         ? ContainsI(desc, L"KM-TEST")  // not other "loopback" adapters (e.g. Npcap)
                         : (EqualsI(friendly, s.upstream) || EqualsI(desc, s.upstream) ||
                            EqualsI(std::wstring(p.ProfileName().c_str()), s.upstream));
        if (match) return p;
    }
    err = s.upstream.empty() ? L"No KM-TEST loopback adapter found (see the mod's setup steps)"
                             : L"Adapter \"" + s.upstream + L"\" not found (see the mod's setup steps)";
    return nullptr;
}

// Internet profile (Share internet mode)
static WNC::ConnectionProfile GetInternetProfile() {
    auto p = WNC::NetworkInformation::GetInternetConnectionProfile();
    if (p && p.GetNetworkConnectivityLevel() == WNC::NetworkConnectivityLevel::InternetAccess) return p;
    return nullptr;
}

// Any profile, just to read the hotspot state
static WNO::NetworkOperatorTetheringManager GetStatusManager(const Settings& s) {
    std::wstring ignored;
    WNC::ConnectionProfile p = GetLoopbackProfile(s, ignored);
    if (!p) p = GetInternetProfile();
    if (!p) {
        for (auto const& candidate : WNC::NetworkInformation::GetConnectionProfiles()) {
            if (candidate.NetworkAdapter()) {
                p = candidate;
                break;
            }
        }
    }
    if (!p) return nullptr;
    return WNO::NetworkOperatorTetheringManager::CreateFromConnectionProfile(p);
}

// ===================================================================
// Text helpers
// ===================================================================

static std::wstring StatusText(WNO::TetheringOperationStatus s) {
    using S = WNO::TetheringOperationStatus;
    switch (s) {
        case S::Success: return L"success";
        case S::WiFiDeviceOff: return L"Wi-Fi is turned off";
        case S::MobileBroadbandDeviceOff: return L"mobile broadband device is off";
        case S::EntitlementCheckTimeout: return L"entitlement check timed out";
        case S::EntitlementCheckFailure: return L"entitlement check failed";
        case S::OperationInProgress: return L"another operation is in progress";
        case S::BluetoothDeviceOff: return L"Bluetooth is off";
        case S::NetworkLimitedConnectivity: return L"network has limited connectivity";
        default: return L"error code " + std::to_wstring((int)s);
    }
}

static std::wstring HResultText(winrt::hresult_error const& e) {
    std::wstring msg = Trim(e.message().c_str());
    if (!msg.empty()) return msg;
    wchar_t buf[32];
    swprintf(buf, ARRAYSIZE(buf), L"0x%08X", (unsigned)e.code().value);
    return buf;
}

static void ApplyAccessPointConfig(WNO::NetworkOperatorTetheringManager const& mgr, const Settings& s) {
    if (s.ssid.empty() && s.passphrase.empty() && s.band == BandChoice::Keep) return;

    auto cfg = mgr.GetCurrentAccessPointConfiguration();
    bool changed = false;

    if (!s.ssid.empty() && s.ssid != cfg.Ssid().c_str()) {
        cfg.Ssid(s.ssid);
        changed = true;
    }
    if (s.passphrase.size() >= 8 && s.passphrase.size() <= 63 && s.passphrase != cfg.Passphrase().c_str()) {
        cfg.Passphrase(s.passphrase);
        changed = true;
    }
    if (s.band != BandChoice::Keep) {
        auto band = s.band == BandChoice::Ghz24  ? WNO::TetheringWiFiBand::TwoPointFourGigahertz
                    : s.band == BandChoice::Ghz5 ? WNO::TetheringWiFiBand::FiveGigahertz
                                                 : WNO::TetheringWiFiBand::Auto;
        try {
            if (cfg.Band() != band) {
                cfg.Band(band);
                changed = true;
            }
        } catch (...) {
            Wh_Log(L"Band selection is not supported on this system");
        }
    }

    if (changed) mgr.ConfigureAccessPointAsync(cfg).get();
}

// ===================================================================
// Hotspot operations (worker thread only)
// ===================================================================

static void DoStart(int mode, bool fromKeepAlive);

static void DoRefresh(std::wstring toast = L"") {
    HsStatus st;
    st.toast = std::move(toast);
    Settings s = GetSettings();

    try {
        auto mgr = GetStatusManager(s);
        if (!mgr) {
            st.state = HsState::Unavailable;
            st.error = L"No network adapter available";
        } else {
            switch (mgr.TetheringOperationalState()) {
                case WNO::TetheringOperationalState::On: st.state = HsState::On; break;
                case WNO::TetheringOperationalState::Off: st.state = HsState::Off; break;
                case WNO::TetheringOperationalState::InTransition: st.state = HsState::Transition; break;
                default: st.state = HsState::Unknown; break;
            }
            st.clientCount = mgr.ClientCount();
            st.maxClients = mgr.MaxClientCount();
            auto cfg = mgr.GetCurrentAccessPointConfiguration();
            st.ssid = cfg.Ssid().c_str();
            st.passphrase = cfg.Passphrase().c_str();

            if (st.state == HsState::On) {
                for (auto const& c : mgr.GetTetheringClients()) {
                    std::wstring mac = c.MacAddress().c_str();
                    std::wstring host;
                    for (auto const& h : c.HostNames()) {
                        if (h.Type() == WN::HostNameType::DomainName) {
                            host = h.DisplayName().c_str();
                            break;
                        }
                        if (host.empty()) host = h.DisplayName().c_str();
                    }
                    st.clients.push_back(host.empty() ? mac : host + L"  (" + mac + L")");
                }
            }
        }
    } catch (winrt::hresult_error const& e) {
        st.state = HsState::Unavailable;
        st.error = HResultText(e);
    }

    HsState state = st.state;

    if (!g_busy && state == HsState::Off) {
        int desired = g_desiredMode;
        if (s.keepAlive && desired != ModeNone && GetTickCount64() - g_lastStartAttempt > kKeepAliveBackoffMs) {
            PublishStatus(std::move(st));
            Wh_Log(L"Keep alive: restarting %s", ModeName(desired));
            DoStart(desired, true);
            return;
        }
        // Turned off from somewhere else (e.g. Quick Settings): forget the mode.
        if (g_activeMode != ModeNone) SetActiveMode(ModeNone);
        if (!s.keepAlive) g_desiredMode = ModeNone;
    }

    // Safety net in case a connection notification was missed.
    if (!g_busy && state == HsState::On && g_activeMode == ModePrivate) DisconnectWifiClients();

    PublishStatus(std::move(st));
}

static bool StopTetheringNow(std::wstring& err) {
    try {
        auto mgr = GetStatusManager(GetSettings());
        if (mgr && mgr.TetheringOperationalState() != WNO::TetheringOperationalState::Off) {
            auto r = mgr.StopTetheringAsync().get();
            if (r.Status() != WNO::TetheringOperationStatus::Success) {
                err = StatusText(r.Status());
                return false;
            }
        }
        return true;
    } catch (winrt::hresult_error const& e) {
        err = HResultText(e);
        return false;
    }
}

static void DoStart(int mode, bool fromKeepAlive) {
    g_busy = true;
    g_lastStartAttempt = GetTickCount64();
    g_desiredMode = mode;
    PublishTransition();

    Settings s = GetSettings();
    std::wstring err, toast;

    try {
        auto current = GetStatusManager(s);
        bool alreadyOn = current && current.TetheringOperationalState() == WNO::TetheringOperationalState::On;

        if (alreadyOn && g_activeMode == mode) {
            // Nothing to do.
        } else {
            if (alreadyOn) {
                std::wstring stopErr;
                StopTetheringNow(stopErr);
                Sleep(1500);
            }

            EnableWifiRadio();

            WNC::ConnectionProfile profile{nullptr};
            if (mode == ModePrivate) {
                profile = GetLoopbackProfile(s, err);
                if (profile) {
                    g_activeMode = ModePrivate;  // lets the watchdog act right away
                    DisconnectWifiClients();
                    Sleep(1000);
                }
            } else {
                g_activeMode = ModeNone;  // stop the Private watchdog before reconnecting
                profile = GetInternetProfile();
                if (!profile && ReconnectWifi()) {
                    for (int i = 0; i < 20 && !profile; i++) {
                        Sleep(1000);
                        profile = GetInternetProfile();
                    }
                }
                if (!profile) err = L"No internet connection to share. Use Private network instead.";
            }

            if (profile) {
                auto mgr = WNO::NetworkOperatorTetheringManager::CreateFromConnectionProfile(profile);
                if (s.disableIdleTimeout) {
                    try {
                        WNO::NetworkOperatorTetheringManager::DisableNoConnectionsTimeoutAsync().get();
                    } catch (...) {
                    }
                }
                ApplyAccessPointConfig(mgr, s);
                auto result = mgr.StartTetheringAsync().get();
                if (result.Status() == WNO::TetheringOperationStatus::Success) {
                    SetActiveMode(mode);
                    std::wstring ssid = mgr.GetCurrentAccessPointConfiguration().Ssid().c_str();
                    toast = std::wstring(fromKeepAlive ? L"Restarted: " : L"On: ") + ModeName(mode) + L"\nNetwork: " + ssid;
                    if (mode == ModePrivate) toast += L"\nLaptop is at 192.168.137.1";
                } else {
                    err = StatusText(result.Status());
                    std::wstring extra = Trim(result.AdditionalErrorMessage().c_str());
                    if (!extra.empty()) err += L" (" + extra + L")";
                }
            }
        }
    } catch (winrt::hresult_error const& e) {
        err = HResultText(e);
    }

    if (!err.empty()) {
        Wh_Log(L"Start failed: %s", err.c_str());
        SetActiveMode(ModeNone);
        {
            std::lock_guard<std::mutex> lock(g_statusMutex);
            g_lastError = err;
        }
        if (!fromKeepAlive) toast = L"Couldn't start hotspot: " + err;
    }

    g_busy = false;
    DoRefresh(toast);
}

static void DoStop(bool quiet) {
    g_busy = true;
    g_desiredMode = ModeNone;
    PublishTransition();

    int previous = g_activeMode;
    std::wstring err;
    StopTetheringNow(err);
    SetActiveMode(ModeNone);
    if (previous == ModePrivate) ReconnectWifi();

    g_busy = false;
    if (quiet) {
        DoRefresh();
    } else {
        DoRefresh(err.empty() ? L"Hotspot is off. Wi-Fi can connect to networks again."
                              : L"Couldn't stop hotspot: " + err);
    }
}

static void QueueRefresh() {
    if (g_refreshPending.exchange(true)) return;
    g_worker.Post([] {
        g_refreshPending = false;
        DoRefresh();
    });
}

static void RequestStart(int mode) {
    g_desiredMode = mode;
    g_worker.Post([mode] { DoStart(mode, false); });
}

static void RequestStop() {
    g_desiredMode = ModeNone;
    g_worker.Post([] { DoStop(false); });
}

static int ParseMode(const std::wstring& s) {
    if (s == L"share") return ModeShare;
    if (s == L"private") return ModePrivate;
    if (s == L"last") return g_lastMode != ModeNone ? (int)g_lastMode : (int)ModeShare;
    return ModeNone;
}

// ===================================================================
// Tray icon drawing
// ===================================================================

enum IconIndex { IconShare, IconPrivate, IconOnOther, IconOff, IconBusy, IconError, IconCount };
static HICON g_icons[IconCount] = {};

static bool IsLightTaskbar() {
    DWORD v = 0, size = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &size) == ERROR_SUCCESS)
        return v != 0;
    return false;
}

static HICON CreateStateIcon(int size, COLORREF fg, float fgAlpha, bool badge, COLORREF badgeColor) {
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP color = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!color || !bits) return nullptr;

    auto* px = static_cast<uint32_t*>(bits);
    const float S = (float)size;
    const float cx = 0.50f * S, cy = 0.80f * S;
    const float dotR = 0.085f * S, thick = 0.10f * S;
    const float radii[3] = {0.24f * S, 0.43f * S, 0.62f * S};
    const float bx = 0.82f * S, by = 0.82f * S, br = 0.17f * S, gap = 0.06f * S;
    const int SS = 4;

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            float fgCov = 0, badgeCov = 0;
            for (int sy = 0; sy < SS; sy++) {
                for (int sx = 0; sx < SS; sx++) {
                    float fx = x + (sx + 0.5f) / SS;
                    float fy = y + (sy + 0.5f) / SS;
                    if (badge) {
                        float d = hypotf(fx - bx, fy - by);
                        if (d <= br) { badgeCov += 1; continue; }
                        if (d <= br + gap) continue;
                    }
                    float dx = fx - cx, dy = fy - cy;
                    float d = hypotf(dx, dy);
                    bool in = d <= dotR;
                    if (!in && dy < 0 && fabsf(dx) <= -dy) {
                        for (float r : radii) {
                            if (fabsf(d - r) <= thick * 0.5f) { in = true; break; }
                        }
                    }
                    if (in) fgCov += 1;
                }
            }
            fgCov /= SS * SS;
            badgeCov /= SS * SS;
            float a1 = fgCov * fgAlpha, a2 = badgeCov, a = a1 + a2;
            uint32_t out = 0;
            if (a > 0) {
                auto mix = [&](BYTE c1, BYTE c2) { return (uint32_t)std::lround((a1 * c1 + a2 * c2) / a); };
                uint32_t r = mix(GetRValue(fg), GetRValue(badgeColor));
                uint32_t g = mix(GetGValue(fg), GetGValue(badgeColor));
                uint32_t b = mix(GetBValue(fg), GetBValue(badgeColor));
                uint32_t alpha = (uint32_t)std::lround(std::min(a, 1.0f) * 255);
                out = (alpha << 24) | (r << 16) | (g << 8) | b;
            }
            px[y * size + x] = out;
        }
    }

    std::vector<BYTE> maskBits(((size + 15) / 16) * 2 * size, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, maskBits.data());

    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmMask = mask;
    ii.hbmColor = color;
    HICON icon = CreateIconIndirect(&ii);
    DeleteObject(mask);
    DeleteObject(color);
    return icon;
}

static void DestroyIcons() {
    for (auto& i : g_icons) {
        if (i) DestroyIcon(i);
        i = nullptr;
    }
}

static void BuildIcons() {
    DestroyIcons();
    int size = GetSystemMetricsForDpi(SM_CXSMICON, GetDpiForSystem());
    COLORREF fg = IsLightTaskbar() ? RGB(28, 28, 28) : RGB(255, 255, 255);
    g_icons[IconShare] = CreateStateIcon(size, fg, 1.0f, true, RGB(16, 185, 80));
    g_icons[IconPrivate] = CreateStateIcon(size, fg, 1.0f, true, RGB(56, 132, 255));
    g_icons[IconOnOther] = CreateStateIcon(size, fg, 1.0f, false, 0);
    g_icons[IconOff] = CreateStateIcon(size, fg, 0.45f, false, 0);
    g_icons[IconBusy] = CreateStateIcon(size, fg, 0.75f, true, RGB(245, 166, 35));
    g_icons[IconError] = CreateStateIcon(size, fg, 0.45f, true, RGB(232, 72, 72));
}

// ===================================================================
// Tray UI (UI thread only)
// ===================================================================

static HsStatus g_ui;
static bool g_trayAdded = false;
static UINT g_wmTaskbarCreated = 0;

static HICON IconFor(const HsStatus& st) {
    if (g_busy || st.state == HsState::Transition) return g_icons[IconBusy];
    switch (st.state) {
        case HsState::On:
            if (g_activeMode == ModeShare) return g_icons[IconShare];
            if (g_activeMode == ModePrivate) return g_icons[IconPrivate];
            return g_icons[IconOnOther];
        case HsState::Unavailable: return g_icons[IconError];
        default: return g_icons[IconOff];
    }
}

static std::wstring StateLine(const HsStatus& st) {
    if (g_busy || st.state == HsState::Transition) return L"Working...";
    switch (st.state) {
        case HsState::On: {
            std::wstring m = ModeName(g_activeMode);
            return L"On" + (m.empty() ? std::wstring() : L": " + m) + L" (" + std::to_wstring(st.clientCount) +
                   L"/" + std::to_wstring(st.maxClients) + L" devices)";
        }
        case HsState::Off: return L"Hotspot is off";
        case HsState::Unavailable: return L"Hotspot unavailable";
        default: return L"Checking status...";
    }
}

static int ClickMode() {
    return ParseMode(GetSettings().clickMode.empty() ? L"last" : GetSettings().clickMode);
}

static std::wstring BuildTooltip(const HsStatus& st) {
    std::wstring tip = L"Hotspot\n" + StateLine(st);
    if (st.state == HsState::On && !st.ssid.empty()) tip += L"\n" + st.ssid;
    if (st.state == HsState::Off) tip += std::wstring(L"\nClick for ") + ModeName(ClickMode());
    if (st.state == HsState::Unavailable && !st.error.empty()) tip += L"\n" + st.error;
    return tip;
}

static void TrayUpdate(bool add) {
    HWND hwnd = g_hwnd;
    if (!hwnd) return;
    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = hwnd;
    nid.uID = kTrayId;
    nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    nid.uCallbackMessage = WM_APP_TRAY;
    nid.hIcon = IconFor(g_ui);
    lstrcpynW(nid.szTip, BuildTooltip(g_ui).c_str(), ARRAYSIZE(nid.szTip));

    if (!add && g_trayAdded && Shell_NotifyIconW(NIM_MODIFY, &nid)) return;

    Shell_NotifyIconW(NIM_DELETE, &nid);
    g_trayAdded = Shell_NotifyIconW(NIM_ADD, &nid) != FALSE;
    if (g_trayAdded) {
        nid.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &nid);
    }
}

static void TrayRemove() {
    HWND hwnd = g_hwnd;
    if (!hwnd || !g_trayAdded) return;
    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = hwnd;
    nid.uID = kTrayId;
    Shell_NotifyIconW(NIM_DELETE, &nid);
    g_trayAdded = false;
}

static void ShowToast(const std::wstring& title, const std::wstring& text) {
    HWND hwnd = g_hwnd;
    if (!hwnd || !g_trayAdded) return;
    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = hwnd;
    nid.uID = kTrayId;
    nid.uFlags = NIF_INFO;
    nid.dwInfoFlags = NIIF_INFO | NIIF_RESPECT_QUIET_TIME;
    lstrcpynW(nid.szInfoTitle, title.c_str(), ARRAYSIZE(nid.szInfoTitle));
    lstrcpynW(nid.szInfo, text.c_str(), ARRAYSIZE(nid.szInfo));
    Shell_NotifyIconW(NIM_MODIFY, &nid);
}

static void CopyToClipboard(HWND hwnd, const std::wstring& text) {
    if (!OpenClipboard(hwnd)) return;
    EmptyClipboard();
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    if (HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
        if (void* p = GlobalLock(h)) {
            memcpy(p, text.c_str(), bytes);
            GlobalUnlock(h);
            if (!SetClipboardData(CF_UNICODETEXT, h)) GlobalFree(h);
        } else {
            GlobalFree(h);
        }
    }
    CloseClipboard();
}

static void Toggle() {
    if (g_busy || g_ui.state == HsState::Transition) return;
    if (g_ui.state == HsState::On) RequestStop();
    else RequestStart(ClickMode());
}

static void RegisterToggleHotkey(HWND hwnd, const Settings& s) {
    UnregisterHotKey(hwnd, kHotkeyId);
    if (!s.hotkey) return;
    UINT vk = iswalnum(s.hotkeyKey) ? (UINT)s.hotkeyKey : (UINT)(VkKeyScanW(s.hotkeyKey) & 0xFF);
    if (!RegisterHotKey(hwnd, kHotkeyId, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, vk))
        Wh_Log(L"Could not register Ctrl+Alt+%c (already in use?)", s.hotkeyKey);
}

enum MenuId : UINT {
    ID_SHARE = 100,
    ID_PRIVATE,
    ID_OFF,
    ID_COPY_PASSWORD,
    ID_COPY_BOTH,
    ID_REFRESH,
    ID_OPEN_SETTINGS,
    ID_OPEN_NCPA,
    ID_CLIENT_BASE = 1000,
};

static void ShowContextMenu(HWND hwnd, POINT pt) {
    const HsStatus& st = g_ui;
    Settings s = GetSettings();
    bool on = st.state == HsState::On;
    bool busy = g_busy || st.state == HsState::Transition;
    int active = on ? (int)g_activeMode : (int)ModeNone;

    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, StateLine(st).c_str());
    if (!st.ssid.empty()) AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, (L"Network: " + st.ssid).c_str());
    if (!st.error.empty()) {
        std::wstring e = st.error.size() > 80 ? st.error.substr(0, 77) + L"..." : st.error;
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, (L"Last error: " + e).c_str());
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    UINT dis = busy ? MF_GRAYED : 0;
    AppendMenuW(menu, MF_STRING | dis | (active == ModeShare ? MF_CHECKED : 0), ID_SHARE, L"Share internet");
    AppendMenuW(menu, MF_STRING | dis | (active == ModePrivate ? MF_CHECKED : 0), ID_PRIVATE,
                L"Private network (no internet, stay off Wi-Fi)");
    std::wstring offText = L"Turn off";
    if (s.hotkey) offText += std::wstring(L"\tCtrl+Alt+") + s.hotkeyKey;
    AppendMenuW(menu, MF_STRING | ((on && !busy) ? 0 : MF_GRAYED), ID_OFF, offText.c_str());
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    HMENU devices = CreatePopupMenu();
    if (st.clients.empty()) {
        AppendMenuW(devices, MF_STRING | MF_GRAYED, 0, L"No devices connected");
    } else {
        for (size_t i = 0; i < st.clients.size() && i < 64; i++)
            AppendMenuW(devices, MF_STRING, ID_CLIENT_BASE + (UINT)i, st.clients[i].c_str());
    }
    std::wstring devicesText = L"Connected devices (" + std::to_wstring(st.clients.size()) + L")";
    AppendMenuW(menu, MF_POPUP | (on ? 0 : MF_GRAYED), (UINT_PTR)devices, devicesText.c_str());

    UINT copyFlags = MF_STRING | (st.passphrase.empty() ? MF_GRAYED : 0);
    AppendMenuW(menu, copyFlags, ID_COPY_PASSWORD, L"Copy password");
    AppendMenuW(menu, copyFlags, ID_COPY_BOTH, L"Copy network name and password");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, ID_REFRESH, L"Refresh status");
    AppendMenuW(menu, MF_STRING, ID_OPEN_SETTINGS, L"Mobile hotspot settings...");
    AppendMenuW(menu, MF_STRING, ID_OPEN_NCPA, L"Network connections...");

    SetForegroundWindow(hwnd);
    UINT align = GetSystemMetrics(SM_MENUDROPALIGNMENT) ? TPM_RIGHTALIGN : TPM_LEFTALIGN;
    UINT cmd = (UINT)TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | align,
                                      pt.x, pt.y, hwnd, nullptr);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);

    switch (cmd) {
        case 0: break;
        case ID_SHARE: RequestStart(ModeShare); break;
        case ID_PRIVATE: RequestStart(ModePrivate); break;
        case ID_OFF: RequestStop(); break;
        case ID_COPY_PASSWORD: CopyToClipboard(hwnd, st.passphrase); break;
        case ID_COPY_BOTH: CopyToClipboard(hwnd, L"Network: " + st.ssid + L"\r\nPassword: " + st.passphrase); break;
        case ID_REFRESH: QueueRefresh(); break;
        case ID_OPEN_SETTINGS:
            ShellExecuteW(nullptr, L"open", L"ms-settings:network-mobilehotspot", nullptr, nullptr, SW_SHOWNORMAL);
            break;
        case ID_OPEN_NCPA: ShellExecuteW(nullptr, L"open", L"ncpa.cpl", nullptr, nullptr, SW_SHOWNORMAL); break;
        default:
            if (cmd >= ID_CLIENT_BASE && cmd - ID_CLIENT_BASE < st.clients.size())
                CopyToClipboard(hwnd, st.clients[cmd - ID_CLIENT_BASE]);
            break;
    }
}

static void OnStatusUpdate() {
    HsStatus st = TakeStatus();
    HsState prevState = g_ui.state;
    std::vector<std::wstring> prevClients = g_ui.clients;
    g_ui = std::move(st);
    TrayUpdate(false);

    if (!GetSettings().notifications) return;
    if (!g_ui.toast.empty()) {
        ShowToast(L"Hotspot", g_ui.toast);
    } else if (prevState == HsState::On && g_ui.state == HsState::On) {
        for (auto const& c : g_ui.clients) {
            if (std::find(prevClients.begin(), prevClients.end(), c) == prevClients.end()) {
                ShowToast(L"Device connected", c);
                break;
            }
        }
    }
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == g_wmTaskbarCreated && g_wmTaskbarCreated) {
        BuildIcons();
        TrayUpdate(true);
        return 0;
    }

    switch (msg) {
        case WM_APP_TRAY:
            switch (LOWORD(lParam)) {
                case NIN_SELECT:
                case NIN_KEYSELECT:
                    Toggle();
                    break;
                case WM_CONTEXTMENU: {
                    POINT pt = {(short)LOWORD(wParam), (short)HIWORD(wParam)};
                    ShowContextMenu(hwnd, pt);
                    break;
                }
            }
            return 0;

        case WM_APP_STATUS:
            OnStatusUpdate();
            return 0;

        case WM_APP_RELOAD: {
            Settings s = GetSettings();
            RegisterToggleHotkey(hwnd, s);
            SetTimer(hwnd, kPollTimer, s.pollSeconds * 1000, nullptr);
            QueueRefresh();
            return 0;
        }

        case WM_TIMER:
            if (wParam == kPollTimer) {
                if (!g_trayAdded) TrayUpdate(true);
                QueueRefresh();
            }
            return 0;

        case WM_HOTKEY:
            if (wParam == kHotkeyId) Toggle();
            return 0;

        case WM_SETTINGCHANGE:
            if (lParam && lstrcmpiW((LPCWSTR)lParam, L"ImmersiveColorSet") == 0) {
                BuildIcons();
                TrayUpdate(false);
            }
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static DWORD WINAPI UiThreadProc(LPVOID) {
    // Only the Explorer process that owns the taskbar shows the icon.
    for (;;) {
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (tray) {
            DWORD pid = 0;
            GetWindowThreadProcessId(tray, &pid);
            if (pid != GetCurrentProcessId()) {
                Wh_Log(L"Not the taskbar process, staying idle");
                return 0;
            }
            break;
        }
        if (WaitForSingleObject(g_stopEvent, 500) == WAIT_OBJECT_0) return 0;
    }
    g_owner = true;

    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    HINSTANCE hInst = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&WndProc, &hInst);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kWindowClass;
    RegisterClassExW(&wc);

    g_wmTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kWindowClass, L"Hotspot Modes", WS_POPUP, 0, 0, 0, 0, nullptr,
                                nullptr, hInst, nullptr);
    if (!hwnd) {
        Wh_Log(L"CreateWindow failed: %u", GetLastError());
        UnregisterClassW(kWindowClass, hInst);
        if (SUCCEEDED(hrCom)) CoUninitialize();
        return 0;
    }
    g_hwnd = hwnd;

    BuildIcons();
    TrayUpdate(true);

    Settings s = GetSettings();
    RegisterToggleHotkey(hwnd, s);
    SetTimer(hwnd, kPollTimer, s.pollSeconds * 1000, nullptr);

    int startMode = ParseMode(s.onEnable);
    if (startMode != ModeNone) RequestStart(startMode);
    else QueueRefresh();

    for (;;) {
        DWORD r = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE, QS_ALLINPUT);
        if (r == WAIT_OBJECT_0) break;
        MSG msg;
        bool quit = false;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) { quit = true; break; }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit) break;
    }

    KillTimer(hwnd, kPollTimer);
    UnregisterHotKey(hwnd, kHotkeyId);
    TrayRemove();
    g_hwnd = nullptr;
    DestroyWindow(hwnd);
    UnregisterClassW(kWindowClass, hInst);
    DestroyIcons();
    if (SUCCEEDED(hrCom)) CoUninitialize();
    return 0;
}

// ===================================================================
// Windhawk entry points
// ===================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"Init");
    LoadSettings();

    int last = Wh_GetIntValue(L"lastMode", ModeShare);
    g_lastMode = (last == ModePrivate) ? ModePrivate : ModeShare;
    g_activeMode = Wh_GetIntValue(L"activeMode", ModeNone);  // resumes Private watchdog after Explorer restart
    g_desiredMode = (int)g_activeMode;

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_worker.Start();
    OpenWlan();
    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");

    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, INFINITE);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }

    bool stop = g_owner && GetSettings().stopOnDisable && g_activeMode != ModeNone;
    if (stop) g_worker.Post([] { DoStop(true); });

    g_worker.Stop(/*drain=*/stop);
    CloseWlan();

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (HWND h = g_hwnd.load()) PostMessageW(h, WM_APP_RELOAD, 0, 0);
}

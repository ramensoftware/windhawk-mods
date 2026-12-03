// ==WindhawkMod==
// @id              bt-battery-taskbar-widget
// @name            Bluetooth Battery Widget
// @description     Displays real-time battery percentage of Bluetooth headphones, mice, keyboards, and controllers on the taskbar with an animated Liquid Glass popup.
// @version         1.0.0
// @author          AlysonSB
// @github          https://github.com/alysonsb
// @include         windhawk.exe
// @compilerOptions -lsetupapi -lgdi32 -luser32 -ldwmapi -lshell32 -lcfgmgr32 -lbthprops -lcomctl32 -lgdiplus -lole32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Bluetooth Battery Widget

Displays the real-time battery percentage of connected Bluetooth devices (headphones, mice, keyboards, and game controllers) on the taskbar or other screen positions on Windows 11.

![Bluetooth Battery Widget](https://github.com/alysonsb/windhawk-mods/blob/main/bt-battery-taskbar-widget.jpg.png)

- **Real-time detection**: Updates automatically as soon as a device connects or disconnects.
- **Connection animation**: Displays an animated Liquid Glass card when a peripheral connects.
- **Left-click on widget**: Opens or closes the animated Liquid Glass popup.
- **Click icon inside popup**: Cycles the device icon (Headphones / Mouse / Keyboard / Controller) and saves your choice.
- **Hover**: Shows the full name and battery level of each connected device.
- **Right-click on widget**: Opens Windows Bluetooth settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showHeadphones: true
  $name: Show Headphones / Headsets
  $description: Display battery percentage for Bluetooth headphones and headsets.
- showMouse: true
  $name: Show Mouse
  $description: Display battery percentage for Bluetooth mice.
- showKeyboard: true
  $name: Show Keyboard
  $description: Display battery percentage for Bluetooth keyboards.
- showOther: true
  $name: Show Others (Controllers, etc.)
  $description: Display other Bluetooth devices that report battery levels (e.g., Xbox/DualSense controllers).
- showConnectAnim: true
  $name: Show animation on device connect
  $description: Display an animated Liquid Glass card with a progress bar when a Bluetooth device connects.
- showWhenEmpty: false
  $name: Show indicator when no devices are connected
  $description: Display "--%" when no battery-reporting Bluetooth device is detected.
- widgetStyle: bordered
  $name: Taskbar widget layout
  $description: Choose the visual style of the indicator on the taskbar.
  $options:
  - bordered: Bordered (default)
  - borderless: Borderless (background only)
  - pills: Individual pills
  - text_only: Transparent (icons and text only)
- popupIconShape: rounded
  $name: Popup icon shape
  $description: Choose the highlight background shape for icons inside the popup.
  $options:
  - rounded: Rounded square
  - circle: Circle
  - none: None (icon only)
- popupShowBorder: true
  $name: Show popup border
  $description: Enable or disable the outer border of the Liquid Glass popup.
- position: taskbar_tray
  $name: Indicator position
  $description: Choose where the battery indicator will be displayed.
  $options:
  - taskbar_tray: Taskbar (next to the system tray/clock)
  - taskbar_after_weather: Taskbar (left, after weather)
  - taskbar_left: Taskbar (far left)
  - top_right: Top of screen (right corner)
  - top_left: Top of screen (left corner)
  - bottom_right: Above taskbar (right corner)
  - custom: Custom position (X / Y)
- offsetX: 0
  $name: Horizontal fine-tuning (Offset X in px)
  $description: Move the indicator left (negative) or right (positive).
- offsetY: 0
  $name: Vertical fine-tuning (Offset Y in px)
  $description: Move the indicator up (negative) or down (positive).
- customX: 100
  $name: Custom X position
  $description: Used only when position is set to "Custom position".
- customY: 100
  $name: Custom Y position
  $description: Used only when position is set to "Custom position".
- refreshIntervalSec: 10
  $name: Fallback refresh interval (seconds)
  $description: Periodically refreshes the battery percentage in addition to instant detection (minimum 2s).
- lowBatteryThreshold: 20
  $name: Low battery alert (%)
  $description: Highlights in red when any device reaches or drops below this percentage.
- fontSize: 12
  $name: Font size
  $description: Size of the text displayed in the taskbar widget.
- backgroundOpacity: 215
  $name: Background opacity (50 to 255)
  $description: Controls the background transparency of the taskbar widget.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <commctrl.h>
#include <dbt.h>
#include <setupapi.h>
#include <cfgmgr32.h>
#include <devpropdef.h>
#include <bluetoothapis.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <objbase.h>
#include <gdiplus.h>

#include <algorithm>
#include <atomic>
#include <cwctype>
#include <map>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <thread>
#include <vector>

static const DEVPROPKEY kPropBluetoothBattery = {
    {0x104EA319, 0x6EE2, 0x4701, {0xBD, 0x47, 0x8D, 0xDB, 0xF4, 0x25, 0xBB, 0xE5}}, 2
};
static const DEVPROPKEY kPropDeviceFriendlyName = {
    {0xA45C254E, 0xDF1C, 0x4EFD, {0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0}}, 14
};
static const DEVPROPKEY kPropDeviceDesc = {
    {0xA45C254E, 0xDF1C, 0x4EFD, {0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0}}, 2
};
static const DEVPROPKEY kPropDeviceClass = {
    {0xA45C254E, 0xDF1C, 0x4EFD, {0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0}}, 9
};
static const DEVPROPKEY kPropDeviceIsConnected = {
    {0x83DA6326, 0x97A6, 0x4088, {0x94, 0x53, 0xA1, 0x92, 0x3F, 0x57, 0x3B, 0x29}}, 15
};
static const DEVPROPKEY kPropBluetoothClassOfDevice = {
    {0x2BD67D8B, 0x8BEB, 0x48D5, {0x87, 0xE0, 0x6C, 0xDA, 0x34, 0x28, 0x04, 0x0A}}, 10
};

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif
#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif
#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif
#ifndef DWMSBT_TRANSIENTWINDOW
#define DWMSBT_TRANSIENTWINDOW 3
#endif
#ifndef DWMWA_COLOR_NONE
#define DWMWA_COLOR_NONE 0xFFFFFFFE
#endif

constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 1;
constexpr UINT_PTR TIMER_REFRESH_ID = 1001;
constexpr UINT_PTR TIMER_POS_ID = 1002;
constexpr UINT_PTR TIMER_DEBOUNCE_FAST_ID = 1003;
constexpr UINT_PTR TIMER_DEBOUNCE_LATE_ID = 1004;
constexpr UINT_PTR TIMER_POPUP_ANIM_ID = 2001;
constexpr UINT_PTR TIMER_TOAST_ANIM_ID = 3001;

enum class DeviceCategory {
    Headphones = 0,
    Mouse = 1,
    Keyboard = 2,
    Other = 3
};

struct BatteryDevice {
    std::wstring name;
    DeviceCategory category;
    int percentage;
};

struct ModSettings {
    bool showHeadphones = true;
    bool showMouse = true;
    bool showKeyboard = true;
    bool showOther = true;
    bool showConnectAnim = true;
    bool showWhenEmpty = false;
    std::wstring widgetStyle = L"bordered";
    std::wstring popupIconShape = L"rounded";
    bool popupShowBorder = true;
    std::wstring position = L"taskbar_tray";
    int offsetX = 0;
    int offsetY = 0;
    int customX = 100;
    int customY = 100;
    int refreshIntervalSec = 10;
    int lowBatteryThreshold = 20;
    int fontSize = 12;
    int backgroundOpacity = 215;
};

struct PopupAnimState {
    bool active = false;
    bool opening = false;
    ULONGLONG startTick = 0;
    DWORD durationMs = 170;
    int x = 0;
    int startY = 0;
    int targetY = 0;
    int width = 320;
    int height = 140;
    int slideDelta = 18;
};

struct ToastAnimState {
    bool active = false;
    ULONGLONG startTick = 0;
    int x = 0;
    int startY = 0;
    int targetY = 0;
    int width = 310;
    int height = 104;
    float barProgress = 0.0f;
    BatteryDevice device;
};

struct BadgeHitBox {
    RECT rc;
    std::wstring deviceKey;
};

static std::mutex g_mutex;
static ModSettings g_settings;
static std::vector<BatteryDevice> g_devices;
static std::set<std::wstring> g_knownConnectedKeys;
static bool g_initialScanDone = false;
static std::map<std::wstring, DeviceCategory> g_iconOverrides;
static std::vector<BadgeHitBox> g_badgeHitBoxes;
static int g_hoveredBadgeIdx = -1;
static bool g_trackingPopupMouse = false;
static std::atomic<bool> g_stop{false};
[[clang::no_destroy]] static std::optional<std::thread> g_uiThread;
static std::atomic<HWND> g_hwnd{nullptr};
static bool g_hiddenByFullscreen = false;
static HWND g_popupHwnd = nullptr;
static HWND g_toastHwnd = nullptr;
static HWINEVENTHOOK g_winEventHook = nullptr;
static RECT g_lastTaskbarRc = {0, 0, 0, 0};
static PopupAnimState g_popupAnim;
static ToastAnimState g_toastAnim;
static HWND g_tooltip = nullptr;
static std::wstring g_lastTooltipText;
static ULONGLONG g_popupClosedTick = 0;
static const wchar_t* kWndClassName = L"WindhawkBtBatteryWidgetWnd";
static const wchar_t* kPopupClassName = L"WindhawkBtBatteryPopupWnd";
static const wchar_t* kToastClassName = L"WindhawkBtBatteryToastWnd";

static void ApplyWindowStyleAndPosition(HWND hwnd);
static void ShowConnectToast(const BatteryDevice& dev);

static HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetCurrentModuleHandle),
        &module);
    return module;
}

static UINT GetWindowDpiSafe(HWND hwnd) {
    if (hwnd) {
        UINT dpi = GetDpiForWindow(hwnd);
        if (dpi > 0) return dpi;
    }
    UINT sysDpi = GetDpiForSystem();
    return sysDpi > 0 ? sysDpi : 96;
}

static int ScaleDpi(int val, UINT dpi) {
    return MulDiv(val, static_cast<int>(dpi), 96);
}

static float ScaleDpiF(float val, UINT dpi) {
    return val * (static_cast<float>(dpi) / 96.0f);
}

static RECT GetMonitorWorkAreaForWindow(HWND hwnd) {
    HMONITOR hMon = hwnd
        ? MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY)
        : MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMon, &mi)) {
        return mi.rcWork;
    }
    return RECT{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
}

static bool IsFullscreenOrBusyActive() {
    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&state))) {
        return state == QUNS_BUSY ||
               state == QUNS_RUNNING_D3D_FULL_SCREEN ||
               state == QUNS_PRESENTATION_MODE;
    }
    return false;
}

static std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) {
        return static_cast<wchar_t>(std::towlower(c));
    });
    return s;
}

static std::wstring ToUpper(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) {
        return static_cast<wchar_t>(std::towupper(c));
    });
    return s;
}

static void KeepWidgetOnTop() {
    HWND hwnd = g_hwnd.load();
    if (!hwnd) return;

    if (IsFullscreenOrBusyActive()) {
        if (IsWindowVisible(hwnd)) {
            g_hiddenByFullscreen = true;
            ShowWindow(hwnd, SW_HIDE);
        }
        return;
    }

    if (g_hiddenByFullscreen) {
        g_hiddenByFullscreen = false;
        ApplyWindowStyleAndPosition(hwnd);
        return;
    }

    if (IsWindowVisible(hwnd)) {
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND, LONG, LONG, DWORD, DWORD) {
    if (event == EVENT_SYSTEM_FOREGROUND ||
        event == EVENT_SYSTEM_MINIMIZESTART ||
        event == EVENT_SYSTEM_MINIMIZEEND ||
        event == EVENT_SYSTEM_MOVESIZEEND) {
        KeepWidgetOnTop();
    }
}

static void LoadIconOverrides() {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_iconOverrides.clear();

    int count = Wh_GetIntValue(L"IconOverrideCount", 0);
    if (count < 0) count = 0;
    if (count > 512) count = 512;

    for (int i = 0; i < count; ++i) {
        wchar_t nameKey[64] = {};
        wchar_t catKey[64] = {};
        swprintf_s(nameKey, L"IconOverride%dName", i);
        swprintf_s(catKey, L"IconOverride%dCategory", i);

        wchar_t nameBuf[256] = {};
        size_t len = Wh_GetStringValue(nameKey, nameBuf, ARRAYSIZE(nameBuf));
        int catVal = Wh_GetIntValue(catKey, -1);

        if (len > 0 && nameBuf[0] != L'\0' && catVal >= 0 && catVal <= 3) {
            g_iconOverrides[ToLower(nameBuf)] = static_cast<DeviceCategory>(catVal);
        }
    }
}

static void SaveIconOverrides() {
    std::map<std::wstring, DeviceCategory> snapshot;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        snapshot = g_iconOverrides;
    }

    int idx = 0;
    for (const auto& kv : snapshot) {
        wchar_t nameKey[64] = {};
        wchar_t catKey[64] = {};
        swprintf_s(nameKey, L"IconOverride%dName", idx);
        swprintf_s(catKey, L"IconOverride%dCategory", idx);

        Wh_SetStringValue(nameKey, kv.first.c_str());
        Wh_SetIntValue(catKey, static_cast<int>(kv.second));
        ++idx;
    }
    Wh_SetIntValue(L"IconOverrideCount", idx);
}

static void LoadSettings() {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_settings.showHeadphones = Wh_GetIntSetting(L"showHeadphones") != 0;
    g_settings.showMouse = Wh_GetIntSetting(L"showMouse") != 0;
    g_settings.showKeyboard = Wh_GetIntSetting(L"showKeyboard") != 0;
    g_settings.showOther = Wh_GetIntSetting(L"showOther") != 0;
    g_settings.showConnectAnim = Wh_GetIntSetting(L"showConnectAnim") != 0;
    g_settings.showWhenEmpty = Wh_GetIntSetting(L"showWhenEmpty") != 0;

    auto style = WindhawkUtils::StringSetting::make(L"widgetStyle");
    g_settings.widgetStyle = style.get()[0] ? style.get() : L"bordered";

    auto shape = WindhawkUtils::StringSetting::make(L"popupIconShape");
    g_settings.popupIconShape = shape.get()[0] ? shape.get() : L"rounded";

    g_settings.popupShowBorder = Wh_GetIntSetting(L"popupShowBorder") != 0;

    auto pos = WindhawkUtils::StringSetting::make(L"position");
    g_settings.position = pos.get()[0] ? pos.get() : L"taskbar_tray";

    g_settings.offsetX = Wh_GetIntSetting(L"offsetX");
    g_settings.offsetY = Wh_GetIntSetting(L"offsetY");
    g_settings.customX = Wh_GetIntSetting(L"customX");
    g_settings.customY = Wh_GetIntSetting(L"customY");

    int interval = Wh_GetIntSetting(L"refreshIntervalSec");
    g_settings.refreshIntervalSec = (interval < 2) ? 2 : interval;

    g_settings.lowBatteryThreshold = Wh_GetIntSetting(L"lowBatteryThreshold");
    int fSize = Wh_GetIntSetting(L"fontSize");
    g_settings.fontSize = (fSize < 8) ? 8 : (fSize > 32 ? 32 : fSize);

    int opacity = Wh_GetIntSetting(L"backgroundOpacity");
    g_settings.backgroundOpacity = (opacity < 50) ? 50 : (opacity > 255 ? 255 : opacity);
}

static bool ContainsAny(const std::wstring& text, const std::vector<std::wstring>& words) {
    for (const auto& w : words) {
        if (text.find(w) != std::wstring::npos) return true;
    }
    return false;
}

static std::wstring CleanDeviceName(std::wstring name) {
    const std::vector<std::wstring> suffixes = {
        L" Hands-Free AG Audio",
        L" Hands-Free HF Audio",
        L" Hands-Free AG",
        L" Hands-Free HF",
        L" Hands-Free",
        L" Stereo"
    };
    for (const auto& suf : suffixes) {
        if (name.size() > suf.size()) {
            size_t pos = name.rfind(suf);
            if (pos != std::wstring::npos && pos + suf.size() == name.size()) {
                name.erase(pos);
            }
        }
    }
    return name;
}

static std::set<std::wstring> GetConnectedClassicBtMacs() {
    std::set<std::wstring> macs;
    BLUETOOTH_DEVICE_SEARCH_PARAMS searchParams = {};
    searchParams.dwSize = sizeof(searchParams);
    searchParams.fReturnAuthenticated = FALSE;
    searchParams.fReturnRemembered = FALSE;
    searchParams.fReturnUnknown = FALSE;
    searchParams.fReturnConnected = TRUE;
    searchParams.fIssueInquiry = FALSE;
    searchParams.cTimeoutMultiplier = 0;

    BLUETOOTH_DEVICE_INFO devInfo = {};
    devInfo.dwSize = sizeof(devInfo);

    HBLUETOOTH_DEVICE_FIND hFind = BluetoothFindFirstDevice(&searchParams, &devInfo);
    if (hFind) {
        do {
            if (devInfo.fConnected) {
                wchar_t macBuf[16] = {};
                swprintf_s(macBuf, L"%02X%02X%02X%02X%02X%02X",
                           devInfo.Address.rgBytes[5], devInfo.Address.rgBytes[4],
                           devInfo.Address.rgBytes[3], devInfo.Address.rgBytes[2],
                           devInfo.Address.rgBytes[1], devInfo.Address.rgBytes[0]);
                macs.insert(macBuf);
            }
        } while (BluetoothFindNextDevice(hFind, &devInfo));
        BluetoothFindDeviceClose(hFind);
    }
    return macs;
}

static bool IsBleNodeConnected(DEVINST devInst) {
    DEVINST nodeCur = devInst;
    for (int depth = 0; depth < 3; ++depth) {
        DEVPROPTYPE propType = 0;
        DEVPROP_BOOLEAN isConn = DEVPROP_FALSE;
        ULONG propSize = sizeof(isConn);
        if (CM_Get_DevNode_PropertyW(nodeCur, &kPropDeviceIsConnected, &propType,
                                     reinterpret_cast<PBYTE>(&isConn), &propSize, 0) == CR_SUCCESS &&
            propType == DEVPROP_TYPE_BOOLEAN) {
            return isConn != DEVPROP_FALSE;
        }
        DEVINST nodeParent = 0;
        if (CM_Get_Parent(&nodeParent, nodeCur, 0) != CR_SUCCESS) {
            break;
        }
        nodeCur = nodeParent;
    }
    return false;
}

static std::wstring GetDeviceStringProperty(HDEVINFO devInfo, PSP_DEVINFO_DATA devData, const DEVPROPKEY& key) {
    DEVPROPTYPE propType = 0;
    DWORD requiredSize = 0;
    SetupDiGetDevicePropertyW(devInfo, devData, &key, &propType, nullptr, 0, &requiredSize, 0);
    if (requiredSize == 0 || propType != DEVPROP_TYPE_STRING) {
        return L"";
    }
    std::wstring buf(requiredSize / sizeof(wchar_t), L'\0');
    if (SetupDiGetDevicePropertyW(devInfo, devData, &key, &propType,
                                  reinterpret_cast<PBYTE>(buf.data()), requiredSize, nullptr, 0)) {
        while (!buf.empty() && buf.back() == L'\0') buf.pop_back();
        return buf;
    }
    return L"";
}

static DeviceCategory ClassifyDevice(const std::wstring& name, const std::wstring& devClass, DWORD cod, bool hasCod) {
    std::wstring lowerName = ToLower(name);

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_iconOverrides.find(lowerName);
        if (it != g_iconOverrides.end()) {
            return it->second;
        }
    }

    std::wstring lowerClass = ToLower(devClass);

    if (hasCod) {
        DWORD major = (cod >> 8) & 0x1F;
        if (major == 0x04) {
            return DeviceCategory::Headphones;
        }
        if (major == 0x05) {
            DWORD minorTop = (cod >> 6) & 0x03;
            if (minorTop == 0x02) return DeviceCategory::Mouse;
            if (minorTop == 0x01) return DeviceCategory::Keyboard;
        }
    }

    if (ContainsAny(lowerName, {L"mouse", L"logi m", L"m196", L"m240", L"m350", L"m550", L"m650", L"m720", L"mx master", L"mx anywhere", L"viper", L"deathadder", L"basilisk", L"orochi", L"trackball", L"pebble mouse"}) ||
        lowerClass == L"mouse") {
        return DeviceCategory::Mouse;
    }
    if (ContainsAny(lowerName, {L"keyboard", L"logi k", L"k250", L"k380", L"k400", L"k580", L"k780", L"k850", L"keychron", L"mx keys", L"mx mech", L"anne pro", L"rk61", L"nuphy", L"numpad", L"pebble keys"}) ||
        lowerClass == L"keyboard") {
        return DeviceCategory::Keyboard;
    }
    if (ContainsAny(lowerName, {L"headset", L"headphone", L"earbud", L"airpod", L"buds", L"hands-free", L"jbl", L"qcy", L"edifier", L"wh-", L"wf-", L"hyperx", L"bose", L"anker", L"soundcore", L"beats", L"w800"}) ||
        lowerClass == L"media" || lowerClass == L"audioendpoint" || lowerClass == L"system") {
        return DeviceCategory::Headphones;
    }

    return DeviceCategory::Other;
}

static void ScanEnumeratorNodes(const wchar_t* enumerator,
                                const std::set<std::wstring>& connectedMacs,
                                std::map<std::wstring, BatteryDevice>& uniqueDevices) {
    HDEVINFO devInfo = SetupDiGetClassDevsW(nullptr, enumerator, nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT);
    if (devInfo == INVALID_HANDLE_VALUE) {
        return;
    }

    SP_DEVINFO_DATA devData = {};
    devData.cbSize = sizeof(SP_DEVINFO_DATA);

    for (DWORD i = 0; SetupDiEnumDeviceInfo(devInfo, i, &devData); ++i) {
        DEVPROPTYPE propType = 0;
        BYTE rawBuf[8] = {};
        DWORD reqSize = 0;

        if (!SetupDiGetDevicePropertyW(devInfo, &devData, &kPropBluetoothBattery, &propType,
                                       rawBuf, sizeof(rawBuf), &reqSize, 0)) {
            continue;
        }

        int battery = -1;
        if (propType == DEVPROP_TYPE_BYTE && reqSize >= 1) {
            battery = static_cast<int>(rawBuf[0]);
        } else if (propType == DEVPROP_TYPE_UINT32 && reqSize >= 4) {
            battery = static_cast<int>(*reinterpret_cast<DWORD*>(rawBuf));
        }

        if (battery < 0 || battery > 100) {
            continue;
        }

        wchar_t instIdBuf[MAX_DEVICE_ID_LEN] = {};
        if (CM_Get_Device_IDW(devData.DevInst, instIdBuf, MAX_DEVICE_ID_LEN, 0) != CR_SUCCESS) {
            continue;
        }
        std::wstring instId = ToUpper(instIdBuf);

        bool isConnectedNow = false;
        if (instId.find(L"BTHENUM\\") == 0) {
            for (const auto& mac : connectedMacs) {
                if (instId.find(mac) != std::wstring::npos) {
                    isConnectedNow = true;
                    break;
                }
            }
        } else {
            isConnectedNow = IsBleNodeConnected(devData.DevInst);
        }

        if (!isConnectedNow) {
            continue;
        }

        std::wstring name = GetDeviceStringProperty(devInfo, &devData, kPropDeviceFriendlyName);
        if (name.empty()) {
            name = GetDeviceStringProperty(devInfo, &devData, kPropDeviceDesc);
        }
        if (name.empty()) {
            name = L"Bluetooth";
        }
        name = CleanDeviceName(name);

        std::wstring devClass = GetDeviceStringProperty(devInfo, &devData, kPropDeviceClass);

        DWORD cod = 0;
        DEVPROPTYPE codType = 0;
        bool hasCod = SetupDiGetDevicePropertyW(devInfo, &devData, &kPropBluetoothClassOfDevice, &codType,
                                                reinterpret_cast<PBYTE>(&cod), sizeof(cod), &reqSize, 0) &&
                      codType == DEVPROP_TYPE_UINT32;

        DeviceCategory cat = ClassifyDevice(name, devClass, cod, hasCod);

        std::wstring key = ToLower(name);
        auto it = uniqueDevices.find(key);
        if (it == uniqueDevices.end() || (it->second.category == DeviceCategory::Other && cat != DeviceCategory::Other)) {
            uniqueDevices[key] = BatteryDevice{name, cat, battery};
        }
    }

    SetupDiDestroyDeviceInfoList(devInfo);
}

static std::vector<BatteryDevice> ScanBluetoothBatteries() {
    std::map<std::wstring, BatteryDevice> uniqueDevices;
    std::set<std::wstring> connectedMacs = GetConnectedClassicBtMacs();

    ScanEnumeratorNodes(L"BTHENUM", connectedMacs, uniqueDevices);
    ScanEnumeratorNodes(L"BTHLE", connectedMacs, uniqueDevices);
    ScanEnumeratorNodes(L"BTHLEDEVICE", connectedMacs, uniqueDevices);

    std::vector<BatteryDevice> result;
    for (auto& kv : uniqueDevices) {
        result.push_back(std::move(kv.second));
    }
    return result;
}

static bool IsCategoryAllowed(DeviceCategory cat, const ModSettings& cfg) {
    switch (cat) {
        case DeviceCategory::Headphones: return cfg.showHeadphones;
        case DeviceCategory::Mouse:      return cfg.showMouse;
        case DeviceCategory::Keyboard:   return cfg.showKeyboard;
        case DeviceCategory::Other:      return cfg.showOther;
    }
    return false;
}

static std::vector<BatteryDevice> GetVisibleDevices(int& outLowThreshold) {
    std::lock_guard<std::mutex> lock(g_mutex);
    outLowThreshold = g_settings.lowBatteryThreshold;
    std::vector<BatteryDevice> list;
    for (const auto& d : g_devices) {
        if (IsCategoryAllowed(d.category, g_settings)) {
            list.push_back(d);
        }
    }
    return list;
}

static std::wstring BuildTooltipText() {
    std::lock_guard<std::mutex> lock(g_mutex);
    std::wstring tip;
    for (const auto& d : g_devices) {
        if (!IsCategoryAllowed(d.category, g_settings)) continue;
        if (!tip.empty()) tip += L"\r\n";
        tip += d.name;
        tip += L": ";
        tip += std::to_wstring(d.percentage);
        tip += L"%";
    }
    if (tip.empty()) {
        tip = L"No Bluetooth devices connected";
    }
    return tip;
}

static void UpdateTooltip(HWND hwnd) {
    if (!g_tooltip) return;
    std::wstring tip = BuildTooltipText();
    if (tip == g_lastTooltipText) return;
    g_lastTooltipText = tip;

    TOOLINFOW tiInfo = {};
    tiInfo.cbSize = sizeof(tiInfo);
    tiInfo.hwnd = hwnd;
    tiInfo.uId = reinterpret_cast<UINT_PTR>(hwnd);
    tiInfo.lpszText = const_cast<LPWSTR>(g_lastTooltipText.c_str());
    SendMessageW(g_tooltip, TTM_UPDATETIPTEXTW, 0, reinterpret_cast<LPARAM>(&tiInfo));
}

static void CycleDeviceCategory(const std::wstring& deviceKey) {
    bool updated = false;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (auto& d : g_devices) {
            if (ToLower(d.name) == deviceKey) {
                int nextIdx = (static_cast<int>(d.category) + 1) % 4;
                DeviceCategory newCat = static_cast<DeviceCategory>(nextIdx);
                d.category = newCat;
                g_iconOverrides[deviceKey] = newCat;
                updated = true;
                break;
            }
        }
    }
    if (!updated) return;

    SaveIconOverrides();
    HWND hwnd = g_hwnd.load();
    if (hwnd) {
        ApplyWindowStyleAndPosition(hwnd);
    }
    if (g_popupHwnd && IsWindowVisible(g_popupHwnd)) {
        InvalidateRect(g_popupHwnd, nullptr, TRUE);
    }
}

// ---------- Vector Icon Rendering ----------

static void AddRoundedRectPath(Gdiplus::GraphicsPath& path, Gdiplus::RectF rect, float radius) {
    float d = radius * 2.0f;
    if (d > rect.Width) d = rect.Width;
    if (d > rect.Height) d = rect.Height;
    path.AddArc(rect.X, rect.Y, d, d, 180.0f, 90.0f);
    path.AddArc(rect.X + rect.Width - d, rect.Y, d, d, 270.0f, 90.0f);
    path.AddArc(rect.X + rect.Width - d, rect.Y + rect.Height - d, d, d, 0.0f, 90.0f);
    path.AddArc(rect.X, rect.Y + rect.Height - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

static void DrawCategoryVectorIcon(Gdiplus::Graphics& g, DeviceCategory cat, Gdiplus::RectF bounds, Gdiplus::Color color) {
    float cx = bounds.X + bounds.Width * 0.5f;
    float cy = bounds.Y + bounds.Height * 0.5f;
    float s = std::min(bounds.Width, bounds.Height);
    float stroke = std::max(1.35f, s * 0.085f);

    Gdiplus::Pen pen(color, stroke);
    pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    Gdiplus::SolidBrush brush(color);

    switch (cat) {
        case DeviceCategory::Headphones: {
            float r = s * 0.34f;
            g.DrawArc(&pen, cx - r, cy - r * 0.95f, r * 2.0f, r * 2.0f, 180.0f, 180.0f);

            float cupW = s * 0.19f;
            float cupH = s * 0.34f;
            float cupY = cy + s * 0.02f;
            Gdiplus::GraphicsPath leftCup, rightCup;
            AddRoundedRectPath(leftCup, Gdiplus::RectF(cx - r - cupW * 0.35f, cupY, cupW, cupH), cupW * 0.45f);
            AddRoundedRectPath(rightCup, Gdiplus::RectF(cx + r - cupW * 0.65f, cupY, cupW, cupH), cupW * 0.45f);
            g.FillPath(&brush, &leftCup);
            g.FillPath(&brush, &rightCup);
            break;
        }
        case DeviceCategory::Mouse: {
            float mw = s * 0.50f;
            float mh = s * 0.74f;
            Gdiplus::RectF body(cx - mw * 0.5f, cy - mh * 0.5f, mw, mh);
            Gdiplus::GraphicsPath bodyPath;
            AddRoundedRectPath(bodyPath, body, mw * 0.48f);
            g.DrawPath(&pen, &bodyPath);

            float wheelW = std::max(1.8f, s * 0.11f);
            float wheelH = s * 0.18f;
            Gdiplus::GraphicsPath wheelPath;
            AddRoundedRectPath(wheelPath, Gdiplus::RectF(cx - wheelW * 0.5f, body.Y + mh * 0.18f, wheelW, wheelH), wheelW * 0.5f);
            g.FillPath(&brush, &wheelPath);
            break;
        }
        case DeviceCategory::Keyboard: {
            float kw = s * 0.80f;
            float kh = s * 0.52f;
            Gdiplus::RectF body(cx - kw * 0.5f, cy - kh * 0.5f, kw, kh);
            Gdiplus::GraphicsPath bodyPath;
            AddRoundedRectPath(bodyPath, body, s * 0.10f);
            g.DrawPath(&pen, &bodyPath);

            float dot = std::max(1.6f, s * 0.085f);
            float row1Y = body.Y + kh * 0.28f;
            float row2Y = body.Y + kh * 0.52f;
            for (int k = 0; k < 4; ++k) {
                float kx = body.X + kw * (0.18f + k * 0.20f);
                g.FillEllipse(&brush, kx - dot * 0.5f, row1Y - dot * 0.5f, dot, dot);
                g.FillEllipse(&brush, kx - dot * 0.5f, row2Y - dot * 0.5f, dot, dot);
            }
            float spW = kw * 0.44f;
            float spH = std::max(1.5f, s * 0.075f);
            Gdiplus::GraphicsPath spPath;
            AddRoundedRectPath(spPath, Gdiplus::RectF(cx - spW * 0.5f, body.Y + kh * 0.74f - spH * 0.5f, spW, spH), spH * 0.5f);
            g.FillPath(&brush, &spPath);
            break;
        }
        case DeviceCategory::Other: {
            float gw = s * 0.80f;
            float gh = s * 0.50f;
            Gdiplus::RectF body(cx - gw * 0.5f, cy - gh * 0.5f, gw, gh);
            Gdiplus::GraphicsPath bodyPath;
            AddRoundedRectPath(bodyPath, body, gh * 0.46f);
            g.DrawPath(&pen, &bodyPath);

            float dCx = body.X + gw * 0.28f;
            float dArm = s * 0.09f;
            g.DrawLine(&pen, dCx - dArm, cy, dCx + dArm, cy);
            g.DrawLine(&pen, dCx, cy - dArm, dCx, cy + dArm);

            float bDot = std::max(1.8f, s * 0.09f);
            float bCx = body.X + gw * 0.72f;
            g.FillEllipse(&brush, bCx - bDot * 1.3f, cy - bDot * 0.5f, bDot, bDot);
            g.FillEllipse(&brush, bCx + bDot * 0.3f, cy - bDot * 0.5f, bDot, bDot);
            break;
        }
    }
}

static void ApplyLiquidGlassDwm(HWND targetHwnd, bool showBorder) {
    BOOL darkMode = TRUE;
    DwmSetWindowAttribute(targetHwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &darkMode, sizeof(darkMode));

    DWORD corner = DWMWCP_ROUND;
    DwmSetWindowAttribute(targetHwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));

    DWORD backdrop = DWMSBT_TRANSIENTWINDOW;
    DwmSetWindowAttribute(targetHwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop, sizeof(backdrop));

    COLORREF borderColor = showBorder ? RGB(84, 96, 112) : DWMWA_COLOR_NONE;
    DwmSetWindowAttribute(targetHwnd, DWMWA_BORDER_COLOR, &borderColor, sizeof(borderColor));

    MARGINS margins = {-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(targetHwnd, &margins);
}

// ---------- Animated Connect Toast ----------

static void PaintConnectToast(HWND hwnd, HDC hdcScreen) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    UINT dpi = GetWindowDpiSafe(hwnd);

    std::wstring iconShape;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        iconShape = g_settings.popupIconShape;
    }

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC memDC = CreateCompatibleDC(hdcScreen);
    HBITMAP hBmp = CreateDIBSection(memDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HBITMAP oldBmp = static_cast<HBITMAP>(SelectObject(memDC, hBmp));

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

        g.Clear(Gdiplus::Color(40, 16, 22, 28));

        Gdiplus::LinearGradientBrush glossBrush(
            Gdiplus::PointF(0.0f, 0.0f),
            Gdiplus::PointF(0.0f, static_cast<float>(h) * 0.45f),
            Gdiplus::Color(30, 255, 255, 255),
            Gdiplus::Color(0, 255, 255, 255)
        );
        g.FillRectangle(&glossBrush, 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) * 0.45f);

        const auto& dev = g_toastAnim.device;
        const float padX = ScaleDpiF(18.0f, dpi);

        Gdiplus::FontFamily ffUi(L"Segoe UI");
        Gdiplus::Font statusFont(&ffUi, ScaleDpiF(12.0f, dpi), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font nameFont(&ffUi, ScaleDpiF(16.0f, dpi), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font pctFont(&ffUi, ScaleDpiF(14.0f, dpi), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);

        Gdiplus::StringFormat leftFmt(Gdiplus::StringFormat::GenericTypographic());
        leftFmt.SetAlignment(Gdiplus::StringAlignmentNear);
        leftFmt.SetLineAlignment(Gdiplus::StringAlignmentNear);
        leftFmt.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        leftFmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

        Gdiplus::StringFormat rightFmt(Gdiplus::StringFormat::GenericTypographic());
        rightFmt.SetAlignment(Gdiplus::StringAlignmentFar);
        rightFmt.SetLineAlignment(Gdiplus::StringAlignmentNear);

        float badgeSz = ScaleDpiF(58.0f, dpi);
        Gdiplus::RectF badgeRect(padX, ScaleDpiF(22.0f, dpi), badgeSz, badgeSz);
        if (iconShape != L"none") {
            Gdiplus::SolidBrush badgeFill(Gdiplus::Color(115, 28, 118, 125));
            Gdiplus::Pen badgeBorder(Gdiplus::Color(150, 95, 235, 190), ScaleDpiF(1.4f, dpi));
            if (iconShape == L"circle") {
                g.FillEllipse(&badgeFill, badgeRect);
                g.DrawEllipse(&badgeBorder, badgeRect);
            } else {
                Gdiplus::GraphicsPath badgePath;
                AddRoundedRectPath(badgePath, badgeRect, ScaleDpiF(14.0f, dpi));
                g.FillPath(&badgeFill, &badgePath);
                g.DrawPath(&badgeBorder, &badgePath);
            }
        }

        float iconInset = ScaleDpiF(11.0f, dpi);
        Gdiplus::RectF iconBounds(badgeRect.X + iconInset, badgeRect.Y + iconInset,
                                  badgeRect.Width - iconInset * 2.0f, badgeRect.Height - iconInset * 2.0f);
        DrawCategoryVectorIcon(g, dev.category, iconBounds, Gdiplus::Color(255, 195, 255, 240));

        float rightX = padX + ScaleDpiF(72.0f, dpi);
        float rightW = static_cast<float>(w) - rightX - padX;

        float dotSz = ScaleDpiF(8.0f, dpi);
        Gdiplus::SolidBrush dotBrush(Gdiplus::Color(255, 68, 225, 138));
        g.FillEllipse(&dotBrush, rightX, ScaleDpiF(22.0f, dpi), dotSz, dotSz);

        Gdiplus::SolidBrush statusBrush(Gdiplus::Color(240, 110, 240, 170));
        g.DrawString(L"Connected", -1, &statusFont,
                     Gdiplus::RectF(rightX + ScaleDpiF(13.0f, dpi), ScaleDpiF(18.0f, dpi),
                                  rightW - ScaleDpiF(55.0f, dpi), ScaleDpiF(18.0f, dpi)),
                     &leftFmt, &statusBrush);

        std::wstring pctStr = std::to_wstring(dev.percentage) + L"%";
        Gdiplus::SolidBrush pctBrush(Gdiplus::Color(255, 245, 250, 255));
        g.DrawString(pctStr.c_str(), -1, &pctFont,
                     Gdiplus::RectF(rightX, ScaleDpiF(17.0f, dpi), rightW, ScaleDpiF(20.0f, dpi)),
                     &rightFmt, &pctBrush);

        Gdiplus::SolidBrush nameBrush(Gdiplus::Color(255, 250, 252, 255));
        g.DrawString(dev.name.c_str(), -1, &nameFont,
                     Gdiplus::RectF(rightX, ScaleDpiF(41.0f, dpi), rightW, ScaleDpiF(24.0f, dpi)),
                     &leftFmt, &nameBrush);

        float barH = ScaleDpiF(6.0f, dpi);
        float barY = ScaleDpiF(72.0f, dpi);
        Gdiplus::RectF trackRect(rightX, barY, rightW, barH);
        Gdiplus::GraphicsPath trackPath;
        AddRoundedRectPath(trackPath, trackRect, barH * 0.5f);
        Gdiplus::SolidBrush trackBrush(Gdiplus::Color(75, 255, 255, 255));
        g.FillPath(&trackBrush, &trackPath);

        float targetRatio = std::max(0.0f, std::min(1.0f, static_cast<float>(dev.percentage) / 100.0f));
        float curRatio = targetRatio * g_toastAnim.barProgress;
        float fillW = std::max(barH, rightW * curRatio);
        Gdiplus::RectF fillRect(rightX, barY, fillW, barH);
        Gdiplus::GraphicsPath fillPath;
        AddRoundedRectPath(fillPath, fillRect, barH * 0.5f);
        Gdiplus::SolidBrush fillBrush(Gdiplus::Color(255, 58, 214, 148));
        g.FillPath(&fillBrush, &fillPath);
    }

    BitBlt(hdcScreen, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(hBmp);
    DeleteDC(memDC);
}

static void StepToastAnimation(HWND hwnd) {
    if (!g_toastAnim.active) {
        KillTimer(hwnd, TIMER_TOAST_ANIM_ID);
        return;
    }

    ULONGLONG elapsed = GetTickCount64() - g_toastAnim.startTick;
    constexpr ULONGLONG kInMs = 280;
    constexpr ULONGLONG kBarMs = 550;
    constexpr ULONGLONG kHoldEndMs = 3100;
    constexpr ULONGLONG kTotalMs = 3420;

    if (elapsed >= kTotalMs) {
        g_toastAnim.active = false;
        KillTimer(hwnd, TIMER_TOAST_ANIM_ID);
        ShowWindow(hwnd, SW_HIDE);
        KeepWidgetOnTop();
        return;
    }

    float barT = std::min(1.0f, static_cast<float>(elapsed) / static_cast<float>(kBarMs));
    g_toastAnim.barProgress = 1.0f - (1.0f - barT) * (1.0f - barT) * (1.0f - barT);

    int curY = g_toastAnim.targetY;
    BYTE alpha = 255;

    if (elapsed < kInMs) {
        float t = static_cast<float>(elapsed) / static_cast<float>(kInMs);
        float eased = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
        curY = g_toastAnim.startY + static_cast<int>((g_toastAnim.targetY - g_toastAnim.startY) * eased);
        alpha = static_cast<BYTE>(eased * 255.0f);
    } else if (elapsed > kHoldEndMs) {
        float t = static_cast<float>(elapsed - kHoldEndMs) / static_cast<float>(kTotalMs - kHoldEndMs);
        float eased = t * t;
        curY = g_toastAnim.targetY + static_cast<int>((g_toastAnim.startY - g_toastAnim.targetY) * eased);
        alpha = static_cast<BYTE>((1.0f - eased) * 255.0f);
    }

    SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
    SetWindowPos(hwnd, HWND_TOPMOST, g_toastAnim.x, curY, g_toastAnim.width, g_toastAnim.height,
                 SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOZORDER);
    InvalidateRect(hwnd, nullptr, FALSE);
}

static LRESULT CALLBACK ToastWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            PaintConnectToast(hwnd, hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_TIMER: {
            if (wParam == TIMER_TOAST_ANIM_ID) {
                StepToastAnimation(hwnd);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            g_toastAnim.active = false;
            KillTimer(hwnd, TIMER_TOAST_ANIM_ID);
            ShowWindow(hwnd, SW_HIDE);
            KeepWidgetOnTop();
            return 0;
        }
        case WM_DESTROY: {
            KillTimer(hwnd, TIMER_TOAST_ANIM_ID);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void EnsureToastCreated(HINSTANCE hInst) {
    if (g_toastHwnd) return;

    g_toastHwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE,
        kToastClassName,
        L"BT Battery Connected Toast",
        WS_POPUP,
        0, 0, 310, 104,
        nullptr, nullptr, hInst, nullptr
    );
    if (!g_toastHwnd) return;

    bool showBorder = true;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        showBorder = g_settings.popupShowBorder;
    }
    ApplyLiquidGlassDwm(g_toastHwnd, showBorder);
}

static void ShowConnectToast(const BatteryDevice& dev) {
    if (IsFullscreenOrBusyActive()) {
        return;
    }

    EnsureToastCreated(GetCurrentModuleHandle());
    if (!g_toastHwnd) return;

    bool showBorder = true;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        showBorder = g_settings.popupShowBorder;
    }
    ApplyLiquidGlassDwm(g_toastHwnd, showBorder);

    HWND mainHwnd = g_hwnd.load();
    UINT dpi = GetWindowDpiSafe(mainHwnd ? mainHwnd : g_toastHwnd);
    RECT workRc = GetMonitorWorkAreaForWindow(mainHwnd ? mainHwnd : g_toastHwnd);

    int toastW = ScaleDpi(310, dpi);
    int toastH = ScaleDpi(104, dpi);
    int margin = ScaleDpi(14, dpi);
    int slideDelta = ScaleDpi(24, dpi);

    int x = (workRc.left + workRc.right - toastW) / 2;
    int y = workRc.bottom - toastH - margin;

    if (mainHwnd && IsWindowVisible(mainHwnd)) {
        RECT wRc = {};
        GetWindowRect(mainHwnd, &wRc);
        x = (wRc.left + wRc.right) / 2 - toastW / 2;
        y = wRc.top - toastH - margin;
        if (y < workRc.top + margin) {
            y = wRc.bottom + margin;
            slideDelta = -slideDelta;
        }
    }

    if (x + toastW > workRc.right - margin) x = workRc.right - toastW - margin;
    if (x < workRc.left + margin) x = workRc.left + margin;
    if (y + toastH > workRc.bottom - margin) y = workRc.bottom - toastH - margin;
    if (y < workRc.top + margin) y = workRc.top + margin;

    g_toastAnim.active = true;
    g_toastAnim.startTick = GetTickCount64();
    g_toastAnim.x = x;
    g_toastAnim.startY = y + slideDelta;
    g_toastAnim.targetY = y;
    g_toastAnim.width = toastW;
    g_toastAnim.height = toastH;
    g_toastAnim.barProgress = 0.0f;
    g_toastAnim.device = dev;

    SetLayeredWindowAttributes(g_toastHwnd, 0, 0, LWA_ALPHA);
    SetWindowPos(g_toastHwnd, HWND_TOPMOST, x, g_toastAnim.startY, toastW, toastH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_toastHwnd, nullptr, TRUE);
    SetTimer(g_toastHwnd, TIMER_TOAST_ANIM_ID, 15, nullptr);
}

// ---------- Animated Liquid Glass Popup ----------

static void PaintLiquidGlassPopup(HWND hwnd, HDC hdcScreen) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    UINT dpi = GetWindowDpiSafe(hwnd);

    std::wstring iconShape;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        iconShape = g_settings.popupIconShape;
    }

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC memDC = CreateCompatibleDC(hdcScreen);
    HBITMAP hBmp = CreateDIBSection(memDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HBITMAP oldBmp = static_cast<HBITMAP>(SelectObject(memDC, hBmp));

    g_badgeHitBoxes.clear();

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

        g.Clear(Gdiplus::Color(35, 18, 22, 28));

        Gdiplus::LinearGradientBrush glossBrush(
            Gdiplus::PointF(0.0f, 0.0f),
            Gdiplus::PointF(0.0f, static_cast<float>(h) * 0.42f),
            Gdiplus::Color(28, 255, 255, 255),
            Gdiplus::Color(0, 255, 255, 255)
        );
        g.FillRectangle(&glossBrush, 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) * 0.42f);

        int lowThreshold = 20;
        std::vector<BatteryDevice> devices = GetVisibleDevices(lowThreshold);

        if (devices.empty()) {
            Gdiplus::FontFamily ff(L"Segoe UI");
            Gdiplus::Font msgFont(&ff, ScaleDpiF(15.0f, dpi), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
            Gdiplus::SolidBrush textBrush(Gdiplus::Color(230, 225, 230, 238));
            Gdiplus::StringFormat sf;
            sf.SetAlignment(Gdiplus::StringAlignmentCenter);
            sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            float pad = ScaleDpiF(12.0f, dpi);
            g.DrawString(L"No connected devices", -1, &msgFont,
                         Gdiplus::RectF(pad, pad, static_cast<float>(w) - pad * 2.0f, static_cast<float>(h) - pad * 2.0f),
                         &sf, &textBrush);
        } else {
            const float padX = ScaleDpiF(22.0f, dpi);
            const float padY = ScaleDpiF(18.0f, dpi);
            const float rowH = ScaleDpiF(104.0f, dpi);

            Gdiplus::FontFamily ffUi(L"Segoe UI");
            Gdiplus::Font pctFont(&ffUi, ScaleDpiF(36.0f, dpi), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
            Gdiplus::Font nameFont(&ffUi, ScaleDpiF(14.0f, dpi), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
            Gdiplus::Font hintFont(&ffUi, ScaleDpiF(11.0f, dpi), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);

            Gdiplus::StringFormat fmtCenter;
            fmtCenter.SetAlignment(Gdiplus::StringAlignmentCenter);
            fmtCenter.SetLineAlignment(Gdiplus::StringAlignmentCenter);

            Gdiplus::StringFormat leftFmt(Gdiplus::StringFormat::GenericTypographic());
            leftFmt.SetAlignment(Gdiplus::StringAlignmentNear);
            leftFmt.SetLineAlignment(Gdiplus::StringAlignmentNear);
            leftFmt.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
            leftFmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

            float badgeSz = ScaleDpiF(58.0f, dpi);
            float iconInset = ScaleDpiF(11.0f, dpi);

            for (size_t i = 0; i < devices.size(); ++i) {
                const auto& d = devices[i];
                float topY = padY + static_cast<float>(i) * rowH;
                bool isLow = d.percentage <= lowThreshold;
                bool isHovered = (static_cast<int>(i) == g_hoveredBadgeIdx);

                if (i > 0) {
                    Gdiplus::Pen sepPen(Gdiplus::Color(40, 255, 255, 255), 1.0f);
                    float sepY = topY - ScaleDpiF(8.0f, dpi);
                    g.DrawLine(&sepPen, padX, sepY, static_cast<float>(w) - padX, sepY);
                }

                Gdiplus::RectF badgeRect(padX, topY + ScaleDpiF(14.0f, dpi), badgeSz, badgeSz);
                RECT hitRc = {
                    static_cast<LONG>(badgeRect.X),
                    static_cast<LONG>(badgeRect.Y),
                    static_cast<LONG>(badgeRect.X + badgeRect.Width),
                    static_cast<LONG>(badgeRect.Y + badgeRect.Height)
                };
                g_badgeHitBoxes.push_back(BadgeHitBox{hitRc, ToLower(d.name)});

                if (iconShape != L"none" || isHovered) {
                    BYTE fillAlpha = (iconShape == L"none") ? 55 : (isHovered ? 145 : 95);
                    BYTE borderAlpha = (iconShape == L"none") ? 110 : (isHovered ? 210 : 85);
                    Gdiplus::SolidBrush badgeFill(isLow ? Gdiplus::Color(fillAlpha, 165, 45, 45) : Gdiplus::Color(fillAlpha, 36, 98, 152));
                    Gdiplus::Pen badgeBorder(isLow ? Gdiplus::Color(borderAlpha, 255, 140, 130) : Gdiplus::Color(borderAlpha, 130, 205, 255),
                                             isHovered ? ScaleDpiF(1.5f, dpi) : 1.0f);

                    if (iconShape == L"circle") {
                        g.FillEllipse(&badgeFill, badgeRect);
                        g.DrawEllipse(&badgeBorder, badgeRect);
                    } else {
                        Gdiplus::GraphicsPath badgePath;
                        AddRoundedRectPath(badgePath, badgeRect, ScaleDpiF(13.0f, dpi));
                        g.FillPath(&badgeFill, &badgePath);
                        g.DrawPath(&badgeBorder, &badgePath);
                    }
                }

                Gdiplus::Color iconColor = isLow ? Gdiplus::Color(255, 255, 150, 145) : Gdiplus::Color(255, 135, 205, 255);
                Gdiplus::RectF iconBounds(badgeRect.X + iconInset, badgeRect.Y + iconInset,
                                          badgeRect.Width - iconInset * 2.0f, badgeRect.Height - iconInset * 2.0f);
                DrawCategoryVectorIcon(g, d.category, iconBounds, iconColor);

                float rightX = padX + ScaleDpiF(74.0f, dpi);
                float rightW = static_cast<float>(w) - rightX - padX;

                std::wstring pctStr = std::to_wstring(d.percentage) + L"%";
                Gdiplus::SolidBrush pctBrush(isLow ? Gdiplus::Color(255, 255, 118, 110) : Gdiplus::Color(255, 250, 252, 255));
                g.DrawString(pctStr.c_str(), -1, &pctFont,
                             Gdiplus::RectF(rightX, topY + ScaleDpiF(2.0f, dpi), rightW, ScaleDpiF(44.0f, dpi)),
                             &leftFmt, &pctBrush);

                Gdiplus::SolidBrush nameBrush(Gdiplus::Color(225, 205, 212, 222));
                g.DrawString(d.name.c_str(), -1, &nameFont,
                             Gdiplus::RectF(rightX, topY + ScaleDpiF(46.0f, dpi), rightW, ScaleDpiF(22.0f, dpi)),
                             &leftFmt, &nameBrush);

                float barH = ScaleDpiF(6.0f, dpi);
                float barY = topY + ScaleDpiF(75.0f, dpi);
                Gdiplus::RectF trackRect(rightX, barY, rightW, barH);
                Gdiplus::GraphicsPath trackPath;
                AddRoundedRectPath(trackPath, trackRect, barH * 0.5f);
                Gdiplus::SolidBrush trackBrush(Gdiplus::Color(75, 255, 255, 255));
                g.FillPath(&trackBrush, &trackPath);

                float fillRatio = std::max(0.0f, std::min(1.0f, static_cast<float>(d.percentage) / 100.0f));
                float fillW = std::max(barH, rightW * fillRatio);
                Gdiplus::RectF fillRect(rightX, barY, fillW, barH);
                Gdiplus::GraphicsPath fillPath;
                AddRoundedRectPath(fillPath, fillRect, barH * 0.5f);
                Gdiplus::SolidBrush fillBrush(isLow ? Gdiplus::Color(255, 255, 95, 86) : Gdiplus::Color(255, 36, 152, 255));
                g.FillPath(&fillBrush, &fillPath);
            }

            Gdiplus::SolidBrush hintBrush(Gdiplus::Color(135, 200, 210, 222));
            g.DrawString(L"Click an icon to change", -1, &hintFont,
                         Gdiplus::RectF(padX, static_cast<float>(h) - ScaleDpiF(24.0f, dpi),
                                      static_cast<float>(w) - padX * 2.0f, ScaleDpiF(18.0f, dpi)),
                         &fmtCenter, &hintBrush);
        }
    }

    BitBlt(hdcScreen, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(hBmp);
    DeleteDC(memDC);
}

static void StartPopupCloseAnimation(HWND hwnd) {
    if (!hwnd || !IsWindowVisible(hwnd)) return;
    if (g_popupAnim.active && !g_popupAnim.opening) return;

    KeepWidgetOnTop();

    RECT curRc = {};
    GetWindowRect(hwnd, &curRc);

    g_popupClosedTick = GetTickCount64();
    g_popupAnim.active = true;
    g_popupAnim.opening = false;
    g_popupAnim.startTick = g_popupClosedTick;
    g_popupAnim.durationMs = 135;
    g_popupAnim.x = curRc.left;
    g_popupAnim.startY = curRc.top;
    g_popupAnim.targetY = curRc.top + g_popupAnim.slideDelta;
    g_popupAnim.width = curRc.right - curRc.left;
    g_popupAnim.height = curRc.bottom - curRc.top;

    SetTimer(hwnd, TIMER_POPUP_ANIM_ID, 15, nullptr);
}

static void StepPopupAnimation(HWND hwnd) {
    if (!g_popupAnim.active) {
        KillTimer(hwnd, TIMER_POPUP_ANIM_ID);
        return;
    }

    ULONGLONG elapsed = GetTickCount64() - g_popupAnim.startTick;
    float t = static_cast<float>(elapsed) / static_cast<float>(g_popupAnim.durationMs);
    if (t >= 1.0f) t = 1.0f;

    float eased = g_popupAnim.opening
        ? (1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t))
        : (t * t);

    int curY = g_popupAnim.startY + static_cast<int>((g_popupAnim.targetY - g_popupAnim.startY) * eased);
    BYTE alpha = g_popupAnim.opening
        ? static_cast<BYTE>(eased * 255.0f)
        : static_cast<BYTE>((1.0f - eased) * 255.0f);

    SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
    SetWindowPos(hwnd, HWND_TOPMOST, g_popupAnim.x, curY, g_popupAnim.width, g_popupAnim.height,
                 SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOZORDER);

    if (t >= 1.0f) {
        g_popupAnim.active = false;
        KillTimer(hwnd, TIMER_POPUP_ANIM_ID);
        if (!g_popupAnim.opening) {
            ShowWindow(hwnd, SW_HIDE);
            KeepWidgetOnTop();
        }
    }
}

static int HitTestBadge(POINT pt) {
    for (size_t i = 0; i < g_badgeHitBoxes.size(); ++i) {
        if (PtInRect(&g_badgeHitBoxes[i].rc, pt)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

static LRESULT CALLBACK PopupWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            PaintLiquidGlassPopup(hwnd, hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEMOVE: {
            if (!g_trackingPopupMouse) {
                TRACKMOUSEEVENT tme = {};
                tme.cbSize = sizeof(tme);
                tme.dwFlags = TME_LEAVE;
                tme.hwndTrack = hwnd;
                TrackMouseEvent(&tme);
                g_trackingPopupMouse = true;
            }
            POINT pt = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            int hitIdx = HitTestBadge(pt);
            if (hitIdx != g_hoveredBadgeIdx) {
                g_hoveredBadgeIdx = hitIdx;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE: {
            g_trackingPopupMouse = false;
            if (g_hoveredBadgeIdx != -1) {
                g_hoveredBadgeIdx = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_SETCURSOR: {
            if (LOWORD(lParam) == HTCLIENT) {
                SetCursor(LoadCursorW(nullptr, g_hoveredBadgeIdx != -1 ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;
        }
        case WM_LBUTTONUP: {
            POINT pt = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            int hitIdx = HitTestBadge(pt);
            if (hitIdx >= 0 && hitIdx < static_cast<int>(g_badgeHitBoxes.size())) {
                CycleDeviceCategory(g_badgeHitBoxes[hitIdx].deviceKey);
            }
            return 0;
        }
        case WM_TIMER: {
            if (wParam == TIMER_POPUP_ANIM_ID) {
                StepPopupAnimation(hwnd);
            }
            return 0;
        }
        case WM_ACTIVATE: {
            if (LOWORD(wParam) == WA_INACTIVE) {
                StartPopupCloseAnimation(hwnd);
            }
            return 0;
        }
        case WM_KEYDOWN: {
            if (wParam == VK_ESCAPE) {
                StartPopupCloseAnimation(hwnd);
            }
            return 0;
        }
        case WM_DESTROY: {
            KillTimer(hwnd, TIMER_POPUP_ANIM_ID);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void EnsurePopupCreated(HINSTANCE hInst) {
    if (g_popupHwnd) return;

    g_popupHwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED,
        kPopupClassName,
        L"BT Battery Details",
        WS_POPUP,
        0, 0, 320, 140,
        nullptr, nullptr, hInst, nullptr
    );
    if (!g_popupHwnd) return;

    bool showBorder = true;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        showBorder = g_settings.popupShowBorder;
    }
    ApplyLiquidGlassDwm(g_popupHwnd, showBorder);
}

static void ToggleLiquidGlassPopup(HWND widgetHwnd) {
    if (GetTickCount64() - g_popupClosedTick < 260) {
        return;
    }

    EnsurePopupCreated(GetCurrentModuleHandle());
    if (!g_popupHwnd) return;

    if (IsWindowVisible(g_popupHwnd) && (!g_popupAnim.active || g_popupAnim.opening)) {
        StartPopupCloseAnimation(g_popupHwnd);
        return;
    }

    bool showBorder = true;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        showBorder = g_settings.popupShowBorder;
    }
    ApplyLiquidGlassDwm(g_popupHwnd, showBorder);

    if (g_toastHwnd && IsWindowVisible(g_toastHwnd)) {
        g_toastAnim.active = false;
        KillTimer(g_toastHwnd, TIMER_TOAST_ANIM_ID);
        ShowWindow(g_toastHwnd, SW_HIDE);
    }

    UINT dpi = GetWindowDpiSafe(widgetHwnd);
    RECT workRc = GetMonitorWorkAreaForWindow(widgetHwnd);

    int lowThreshold = 20;
    std::vector<BatteryDevice> devices = GetVisibleDevices(lowThreshold);
    int count = devices.empty() ? 1 : static_cast<int>(devices.size());

    int popupW = ScaleDpi(320, dpi);
    int popupH = devices.empty() ? ScaleDpi(86, dpi) : ScaleDpi(44 + count * 104, dpi);
    int margin = ScaleDpi(12, dpi);
    int slideDelta = ScaleDpi(18, dpi);

    RECT widgetRc = {};
    GetWindowRect(widgetHwnd, &widgetRc);

    int x = (widgetRc.left + widgetRc.right) / 2 - popupW / 2;
    int y = widgetRc.top - popupH - margin;

    if (y < workRc.top + margin) {
        y = widgetRc.bottom + margin;
        slideDelta = -slideDelta;
    }
    if (x + popupW > workRc.right - margin) {
        x = workRc.right - popupW - margin;
    }
    if (x < workRc.left + margin) {
        x = workRc.left + margin;
    }
    if (y + popupH > workRc.bottom - margin) {
        y = workRc.bottom - popupH - margin;
    }
    if (y < workRc.top + margin) {
        y = workRc.top + margin;
    }

    g_hoveredBadgeIdx = -1;
    g_popupAnim.active = true;
    g_popupAnim.opening = true;
    g_popupAnim.startTick = GetTickCount64();
    g_popupAnim.durationMs = 175;
    g_popupAnim.x = x;
    g_popupAnim.startY = y + slideDelta;
    g_popupAnim.targetY = y;
    g_popupAnim.width = popupW;
    g_popupAnim.height = popupH;
    g_popupAnim.slideDelta = slideDelta;

    SetLayeredWindowAttributes(g_popupHwnd, 0, 0, LWA_ALPHA);
    SetWindowPos(g_popupHwnd, HWND_TOPMOST, x, g_popupAnim.startY, popupW, popupH, SWP_SHOWWINDOW);
    SetForegroundWindow(g_popupHwnd);
    InvalidateRect(g_popupHwnd, nullptr, TRUE);
    SetTimer(g_popupHwnd, TIMER_POPUP_ANIM_ID, 15, nullptr);
}

// ---------- Taskbar Layered Widget ----------

static void RenderWidgetLayered(HWND hwnd, int x, int y, int width, int height,
                                const std::vector<BatteryDevice>& devices, const ModSettings& cfg, UINT dpi) {
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    HDC hdcScreen = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(hdcScreen);
    void* bits = nullptr;
    HBITMAP hBmp = CreateDIBSection(memDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HBITMAP oldBmp = static_cast<HBITMAP>(SelectObject(memDC, hBmp));

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));

        float fw = static_cast<float>(width);
        float fh = static_cast<float>(height);
        BYTE bgAlpha = static_cast<BYTE>(cfg.backgroundOpacity);

        if (cfg.widgetStyle == L"bordered" || cfg.widgetStyle == L"borderless") {
            Gdiplus::RectF bgRect(0.5f, 0.5f, fw - 1.5f, fh - 1.5f);
            Gdiplus::GraphicsPath bgPath;
            AddRoundedRectPath(bgPath, bgRect, ScaleDpiF(8.0f, dpi));
            Gdiplus::SolidBrush bgBrush(Gdiplus::Color(bgAlpha, 26, 28, 32));
            g.FillPath(&bgBrush, &bgPath);

            if (cfg.widgetStyle == L"bordered") {
                Gdiplus::Pen borderPen(Gdiplus::Color(150, 74, 80, 90), 1.0f);
                g.DrawPath(&borderPen, &bgPath);
            }
        }

        Gdiplus::FontFamily ffUi(L"Segoe UI");
        float fontPx = static_cast<float>(ScaleDpi(cfg.fontSize, dpi));
        Gdiplus::Font pctFont(&ffUi, fontPx, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);

        Gdiplus::StringFormat fmtLeft(Gdiplus::StringFormat::GenericTypographic());
        fmtLeft.SetAlignment(Gdiplus::StringAlignmentNear);
        fmtLeft.SetLineAlignment(Gdiplus::StringAlignmentCenter);

        if (devices.empty()) {
            Gdiplus::SolidBrush textBrush(Gdiplus::Color(235, 220, 225, 232));
            Gdiplus::StringFormat fmtC;
            fmtC.SetAlignment(Gdiplus::StringAlignmentCenter);
            fmtC.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            g.DrawString(L"--%", -1, &pctFont, Gdiplus::RectF(0.0f, 0.0f, fw, fh), &fmtC, &textBrush);
        } else {
            float iconSize = std::max(ScaleDpiF(14.0f, dpi), fontPx * 1.15f);
            float curX = (cfg.widgetStyle == L"pills") ? 1.0f : ScaleDpiF(10.0f, dpi);
            float iconGap = ScaleDpiF(5.0f, dpi);

            for (size_t i = 0; i < devices.size(); ++i) {
                const auto& d = devices[i];
                bool isLow = d.percentage <= cfg.lowBatteryThreshold;
                std::wstring pctStr = std::to_wstring(d.percentage) + L"%";

                Gdiplus::RectF txtBox;
                g.MeasureString(pctStr.c_str(), -1, &pctFont, Gdiplus::PointF(0.0f, 0.0f), &fmtLeft, &txtBox);
                float txtW = txtBox.Width + 2.0f;

                if (cfg.widgetStyle == L"pills") {
                    float pillPadX = ScaleDpiF(8.0f, dpi);
                    float pillW = pillPadX + iconSize + iconGap + txtW + pillPadX;
                    Gdiplus::RectF pillRect(curX, 1.0f, pillW, fh - 2.0f);
                    Gdiplus::GraphicsPath pillPath;
                    AddRoundedRectPath(pillPath, pillRect, (fh - 2.0f) * 0.5f);

                    Gdiplus::SolidBrush pillFill(Gdiplus::Color(bgAlpha, 26, 28, 32));
                    Gdiplus::Pen pillBorder(isLow ? Gdiplus::Color(170, 255, 105, 97) : Gdiplus::Color(145, 78, 86, 98), 1.0f);
                    g.FillPath(&pillFill, &pillPath);
                    g.DrawPath(&pillBorder, &pillPath);

                    Gdiplus::Color fgColor = isLow ? Gdiplus::Color(255, 255, 110, 102) : Gdiplus::Color(255, 244, 246, 250);
                    Gdiplus::RectF iconRc(curX + pillPadX, (fh - iconSize) * 0.5f, iconSize, iconSize);
                    DrawCategoryVectorIcon(g, d.category, iconRc, fgColor);

                    Gdiplus::SolidBrush txtBrush(fgColor);
                    g.DrawString(pctStr.c_str(), -1, &pctFont,
                                 Gdiplus::RectF(curX + pillPadX + iconSize + iconGap, 0.0f, txtW + 4.0f, fh),
                                 &fmtLeft, &txtBrush);

                    curX += pillW + ScaleDpiF(6.0f, dpi);
                } else {
                    Gdiplus::Color fgColor = isLow ? Gdiplus::Color(255, 255, 110, 102) : Gdiplus::Color(255, 244, 246, 250);
                    Gdiplus::RectF iconRc(curX, (fh - iconSize) * 0.5f, iconSize, iconSize);
                    DrawCategoryVectorIcon(g, d.category, iconRc, fgColor);

                    Gdiplus::SolidBrush txtBrush(fgColor);
                    g.DrawString(pctStr.c_str(), -1, &pctFont,
                                 Gdiplus::RectF(curX + iconSize + iconGap, 0.0f, txtW + 4.0f, fh),
                                 &fmtLeft, &txtBrush);

                    curX += iconSize + iconGap + txtW + ScaleDpiF(12.0f, dpi);
                }
            }
        }
    }

    POINT ptDst = {x, y};
    SIZE szWnd = {width, height};
    POINT ptSrc = {0, 0};
    BLENDFUNCTION bf = {};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;

    UpdateLayeredWindow(hwnd, hdcScreen, &ptDst, &szWnd, memDC, &ptSrc, 0, &bf, ULW_ALPHA);

    SelectObject(memDC, oldBmp);
    DeleteObject(hBmp);
    DeleteDC(memDC);
    ReleaseDC(nullptr, hdcScreen);
}

static void ApplyWindowStyleAndPosition(HWND hwnd) {
    UpdateTooltip(hwnd);

    if (IsFullscreenOrBusyActive()) {
        if (IsWindowVisible(hwnd)) {
            g_hiddenByFullscreen = true;
            ShowWindow(hwnd, SW_HIDE);
        }
        return;
    }
    g_hiddenByFullscreen = false;

    int lowThreshold = 20;
    std::vector<BatteryDevice> devices = GetVisibleDevices(lowThreshold);

    ModSettings cfg;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        cfg = g_settings;
    }

    if (devices.empty() && !cfg.showWhenEmpty) {
        ShowWindow(hwnd, SW_HIDE);
        return;
    }

    HWND hTaskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    UINT dpi = GetWindowDpiSafe(hTaskbar ? hTaskbar : hwnd);

    float fontPx = static_cast<float>(ScaleDpi(cfg.fontSize, dpi));
    float iconSize = std::max(ScaleDpiF(14.0f, dpi), fontPx * 1.15f);
    int width = ScaleDpi(56, dpi);
    int height = static_cast<int>(std::max(fontPx, iconSize)) + ScaleDpi(12, dpi);

    HDC hdcTemp = GetDC(nullptr);
    {
        Gdiplus::Graphics gMeasure(hdcTemp);
        Gdiplus::FontFamily ffUi(L"Segoe UI");
        Gdiplus::Font pctFont(&ffUi, fontPx, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::StringFormat fmtLeft(Gdiplus::StringFormat::GenericTypographic());
        fmtLeft.SetAlignment(Gdiplus::StringAlignmentNear);
        fmtLeft.SetLineAlignment(Gdiplus::StringAlignmentCenter);

        if (!devices.empty()) {
            float iconGap = ScaleDpiF(5.0f, dpi);
            float totalW = (cfg.widgetStyle == L"pills") ? 2.0f : ScaleDpiF(20.0f, dpi);
            for (size_t i = 0; i < devices.size(); ++i) {
                std::wstring pctStr = std::to_wstring(devices[i].percentage) + L"%";
                Gdiplus::RectF txtBox;
                gMeasure.MeasureString(pctStr.c_str(), -1, &pctFont, Gdiplus::PointF(0.0f, 0.0f), &fmtLeft, &txtBox);
                float txtW = txtBox.Width + 2.0f;

                if (cfg.widgetStyle == L"pills") {
                    totalW += ScaleDpiF(8.0f, dpi) + iconSize + iconGap + txtW + ScaleDpiF(8.0f, dpi);
                    if (i + 1 < devices.size()) totalW += ScaleDpiF(6.0f, dpi);
                } else {
                    totalW += iconSize + iconGap + txtW;
                    if (i + 1 < devices.size()) totalW += ScaleDpiF(12.0f, dpi);
                }
            }
            width = static_cast<int>(totalW) + 2;
        }
    }
    ReleaseDC(nullptr, hdcTemp);

    RECT trayRc = {0, 0, 0, 0};
    if (hTaskbar) {
        GetWindowRect(hTaskbar, &trayRc);
        g_lastTaskbarRc = trayRc;
        int maxH = (trayRc.bottom - trayRc.top) - ScaleDpi(8, dpi);
        if (maxH > ScaleDpi(20, dpi) && height > maxH) {
            height = maxH;
        }
    }

    RECT workRc = GetMonitorWorkAreaForWindow(hTaskbar ? hTaskbar : hwnd);
    int margin = ScaleDpi(14, dpi);
    int x = workRc.left + ScaleDpi(100, dpi);
    int y = workRc.top + ScaleDpi(100, dpi);

    if (cfg.position == L"taskbar_tray" && hTaskbar) {
        HWND hNotify = FindWindowExW(hTaskbar, nullptr, L"TrayNotifyWnd", nullptr);
        RECT rcNotify = trayRc;
        if (hNotify) {
            GetWindowRect(hNotify, &rcNotify);
        }
        x = rcNotify.left - width - ScaleDpi(8, dpi);
        y = trayRc.top + ((trayRc.bottom - trayRc.top) - height) / 2;
    } else if (cfg.position == L"taskbar_after_weather" && hTaskbar) {
        x = trayRc.left + ScaleDpi(178, dpi);
        y = trayRc.top + ((trayRc.bottom - trayRc.top) - height) / 2;
    } else if (cfg.position == L"taskbar_left" && hTaskbar) {
        x = trayRc.left + ScaleDpi(12, dpi);
        y = trayRc.top + ((trayRc.bottom - trayRc.top) - height) / 2;
    } else if (cfg.position == L"top_right") {
        x = workRc.right - width - margin;
        y = workRc.top + margin;
    } else if (cfg.position == L"top_left") {
        x = workRc.left + margin;
        y = workRc.top + margin;
    } else if (cfg.position == L"bottom_right") {
        int bottomRef = hTaskbar ? trayRc.top : workRc.bottom;
        x = workRc.right - width - margin;
        y = bottomRef - height - ScaleDpi(10, dpi);
    } else {
        x = cfg.customX;
        y = cfg.customY;
    }

    x += ScaleDpi(cfg.offsetX, dpi);
    y += ScaleDpi(cfg.offsetY, dpi);

    RenderWidgetLayered(hwnd, x, y, width, height, devices, cfg, dpi);
    UINT flags = SWP_NOACTIVATE | (IsWindowVisible(hwnd) ? 0 : SWP_SHOWWINDOW);
    SetWindowPos(hwnd, HWND_TOPMOST, x, y, width, height, flags);

    if (g_popupHwnd && IsWindowVisible(g_popupHwnd)) {
        InvalidateRect(g_popupHwnd, nullptr, TRUE);
    }
}

static void RefreshBatteriesAndRedraw(HWND hwnd) {
    auto scanned = ScanBluetoothBatteries();
    std::vector<BatteryDevice> newlyConnected;
    bool allowToast = false;

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        allowToast = g_settings.showConnectAnim;
        std::set<std::wstring> currentKeys;

        for (const auto& d : scanned) {
            std::wstring key = ToLower(d.name);
            currentKeys.insert(key);
            if (g_initialScanDone &&
                g_knownConnectedKeys.find(key) == g_knownConnectedKeys.end() &&
                IsCategoryAllowed(d.category, g_settings)) {
                newlyConnected.push_back(d);
            }
        }

        g_knownConnectedKeys = std::move(currentKeys);
        g_initialScanDone = true;
        g_devices = std::move(scanned);
    }

    ApplyWindowStyleAndPosition(hwnd);

    if (allowToast && !newlyConnected.empty()) {
        ShowConnectToast(newlyConnected.front());
    }
}

static LRESULT CALLBACK WidgetWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_WINDOWPOSCHANGING: {
            WINDOWPOS* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            if (wp && !(wp->flags & SWP_NOZORDER)) {
                wp->hwndInsertAfter = HWND_TOPMOST;
            }
            return 0;
        }
        case WM_DEVICECHANGE: {
            if (wParam == DBT_DEVNODES_CHANGED ||
                wParam == DBT_DEVICEARRIVAL ||
                wParam == DBT_DEVICEREMOVECOMPLETE) {
                SetTimer(hwnd, TIMER_DEBOUNCE_FAST_ID, 500, nullptr);
                SetTimer(hwnd, TIMER_DEBOUNCE_LATE_ID, 1800, nullptr);
            }
            return TRUE;
        }
        case WM_TIMER: {
            if (wParam == TIMER_REFRESH_ID) {
                RefreshBatteriesAndRedraw(hwnd);
            } else if (wParam == TIMER_POS_ID) {
                HWND hTaskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
                RECT curTrayRc = {0, 0, 0, 0};
                if (hTaskbar && GetWindowRect(hTaskbar, &curTrayRc) && !EqualRect(&curTrayRc, &g_lastTaskbarRc)) {
                    ApplyWindowStyleAndPosition(hwnd);
                } else {
                    KeepWidgetOnTop();
                }
            } else if (wParam == TIMER_DEBOUNCE_FAST_ID) {
                KillTimer(hwnd, TIMER_DEBOUNCE_FAST_ID);
                RefreshBatteriesAndRedraw(hwnd);
            } else if (wParam == TIMER_DEBOUNCE_LATE_ID) {
                KillTimer(hwnd, TIMER_DEBOUNCE_LATE_ID);
                RefreshBatteriesAndRedraw(hwnd);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            ToggleLiquidGlassPopup(hwnd);
            return 0;
        }
        case WM_RBUTTONUP: {
            ShellExecuteW(nullptr, L"open", L"ms-settings:bluetooth", nullptr, nullptr, SW_SHOWNORMAL);
            return 0;
        }
        case WM_APP_RELOAD_SETTINGS: {
            int intervalSec = 10;
            bool showBorder = true;
            {
                std::lock_guard<std::mutex> lock(g_mutex);
                intervalSec = g_settings.refreshIntervalSec;
                showBorder = g_settings.popupShowBorder;
            }
            if (g_popupHwnd) {
                ApplyLiquidGlassDwm(g_popupHwnd, showBorder);
            }
            if (g_toastHwnd) {
                ApplyLiquidGlassDwm(g_toastHwnd, showBorder);
            }
            SetTimer(hwnd, TIMER_REFRESH_ID, static_cast<UINT>(intervalSec * 1000), nullptr);
            RefreshBatteriesAndRedraw(hwnd);
            return 0;
        }
        case WM_DESTROY: {
            KillTimer(hwnd, TIMER_REFRESH_ID);
            KillTimer(hwnd, TIMER_POS_ID);
            KillTimer(hwnd, TIMER_DEBOUNCE_FAST_ID);
            KillTimer(hwnd, TIMER_DEBOUNCE_LATE_ID);
            if (g_toastHwnd) {
                DestroyWindow(g_toastHwnd);
                g_toastHwnd = nullptr;
            }
            if (g_popupHwnd) {
                DestroyWindow(g_popupHwnd);
                g_popupHwnd = nullptr;
            }
            if (g_tooltip) {
                DestroyWindow(g_tooltip);
                g_tooltip = nullptr;
            }
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void UiThreadMain() {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    Gdiplus::GdiplusStartupInput gdipInput;
    ULONG_PTR gdipToken = 0;
    Gdiplus::GdiplusStartup(&gdipToken, &gdipInput, nullptr);

    INITCOMMONCONTROLSEX icex = {};
    icex.dwSize = sizeof(icex);
    icex.dwICC = ICC_WIN95_CLASSES;
    InitCommonControlsEx(&icex);

    HINSTANCE hInst = GetCurrentModuleHandle();

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = WidgetWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kWndClassName;
    wc.hCursor = LoadCursorW(nullptr, IDC_HAND);
    if (!RegisterClassExW(&wc)) {
        Gdiplus::GdiplusShutdown(gdipToken);
        if (SUCCEEDED(hrCom)) CoUninitialize();
        return;
    }

    WNDCLASSEXW wcPop = {};
    wcPop.cbSize = sizeof(WNDCLASSEXW);
    wcPop.lpfnWndProc = PopupWndProc;
    wcPop.hInstance = hInst;
    wcPop.lpszClassName = kPopupClassName;
    wcPop.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassExW(&wcPop)) {
        UnregisterClassW(kWndClassName, hInst);
        Gdiplus::GdiplusShutdown(gdipToken);
        if (SUCCEEDED(hrCom)) CoUninitialize();
        return;
    }

    WNDCLASSEXW wcToast = {};
    wcToast.cbSize = sizeof(WNDCLASSEXW);
    wcToast.lpfnWndProc = ToastWndProc;
    wcToast.hInstance = hInst;
    wcToast.lpszClassName = kToastClassName;
    wcToast.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassExW(&wcToast)) {
        UnregisterClassW(kPopupClassName, hInst);
        UnregisterClassW(kWndClassName, hInst);
        Gdiplus::GdiplusShutdown(gdipToken);
        if (SUCCEEDED(hrCom)) CoUninitialize();
        return;
    }

    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE,
        kWndClassName,
        L"BT Battery Widget",
        WS_POPUP,
        0, 0, 10, 10,
        nullptr, nullptr, hInst, nullptr
    );

    if (!hwnd) {
        UnregisterClassW(kToastClassName, hInst);
        UnregisterClassW(kPopupClassName, hInst);
        UnregisterClassW(kWndClassName, hInst);
        Gdiplus::GdiplusShutdown(gdipToken);
        if (SUCCEEDED(hrCom)) CoUninitialize();
        return;
    }

    g_hwnd.store(hwnd);

    g_winEventHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND,
        EVENT_SYSTEM_MINIMIZEEND,
        nullptr,
        WinEventProc,
        0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS
    );

    g_tooltip = CreateWindowExW(
        WS_EX_TOPMOST,
        TOOLTIPS_CLASSW,
        nullptr,
        WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        hwnd, nullptr, hInst, nullptr
    );
    if (g_tooltip) {
        SendMessageW(g_tooltip, TTM_SETMAXTIPWIDTH, 0, 400);
        SendMessageW(g_tooltip, TTM_SETDELAYTIME, TTDT_INITIAL, 250);

        TOOLINFOW tiInfo = {};
        tiInfo.cbSize = sizeof(tiInfo);
        tiInfo.uFlags = TTF_SUBCLASS | TTF_IDISHWND;
        tiInfo.hwnd = hwnd;
        tiInfo.uId = reinterpret_cast<UINT_PTR>(hwnd);
        tiInfo.lpszText = const_cast<LPWSTR>(L"");
        SendMessageW(g_tooltip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&tiInfo));
    }

    int intervalSec = 10;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        intervalSec = g_settings.refreshIntervalSec;
    }

    SetTimer(hwnd, TIMER_REFRESH_ID, static_cast<UINT>(intervalSec * 1000), nullptr);
    SetTimer(hwnd, TIMER_POS_ID, 2000, nullptr);
    RefreshBatteriesAndRedraw(hwnd);

    MSG msg;
    while (!g_stop && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_winEventHook) {
        UnhookWinEvent(g_winEventHook);
        g_winEventHook = nullptr;
    }

    g_hwnd.store(nullptr);
    if (IsWindow(hwnd)) {
        DestroyWindow(hwnd);
    }

    g_lastTooltipText.clear();
    UnregisterClassW(kToastClassName, hInst);
    UnregisterClassW(kPopupClassName, hInst);
    UnregisterClassW(kWndClassName, hInst);
    Gdiplus::GdiplusShutdown(gdipToken);
    if (SUCCEEDED(hrCom)) {
        CoUninitialize();
    }
}

BOOL WhTool_ModInit() {
    LoadIconOverrides();
    LoadSettings();
    g_initialScanDone = false;
    g_knownConnectedKeys.clear();
    g_stop = false;
    g_uiThread.emplace(UiThreadMain);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
    HWND hwnd = g_hwnd.load();
    if (hwnd) {
        PostMessageW(hwnd, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit() {
    g_stop = true;
    HWND hwnd = g_hwnd.load();
    if (hwnd) {
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
    }
    if (g_uiThread) {
        if (g_uiThread->joinable()) {
            g_uiThread->join();
        }
        g_uiThread.reset();
    }
}

// =====================================================================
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
HANDLE g_hToolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    bool isService = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isService = true;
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

    if (isService) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_hToolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_hToolModProcessMutex) {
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

    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return;
    }

    WCHAR windhawkPath[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, windhawkPath, ARRAYSIZE(windhawkPath))) {
        Wh_Log(L"GetModuleFileNameW failed");
        return;
    }

    WCHAR* pSlash = wcsrchr(windhawkPath, L'\\');
    if (!pSlash) {
        Wh_Log(L"wcsrchr failed");
        return;
    }

    *pSlash = L'\0';

    WCHAR currentDir[MAX_PATH];
    if (!GetCurrentDirectoryW(ARRAYSIZE(currentDir), currentDir)) {
        Wh_Log(L"GetCurrentDirectoryW failed");
        return;
    }

    SetCurrentDirectoryW(windhawkPath);

    STARTUPINFO si = {
        .cb = sizeof(si),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    std::wstring commandLine =
        std::wstring(L"\"") + windhawkPath + L"\" -tool-mod \"" WH_MOD_ID L"\"";

    HMODULE hKernelBase = GetModuleHandleW(L"kernelbase.dll");
    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation, PHANDLE hNewToken);
    auto pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(hKernelBase, "CreateProcessInternalW");

    BOOL created;
    if (pCreateProcessInternalW) {
        created = pCreateProcessInternalW(
            nullptr, nullptr, commandLine.data(), nullptr, nullptr, FALSE,
            NORMAL_PRIORITY_CLASS, nullptr, windhawkPath, &si, &pi, nullptr);
    } else {
        created = CreateProcessW(nullptr, commandLine.data(), nullptr, nullptr,
                                 FALSE, NORMAL_PRIORITY_CLASS, nullptr,
                                 windhawkPath, &si, &pi);
    }

    SetCurrentDirectoryW(currentDir);

    if (!created) {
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

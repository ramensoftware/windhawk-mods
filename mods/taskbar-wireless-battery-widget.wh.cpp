// ==WindhawkMod==
// @id              taskbar-wireless-battery-widget
// @name            Taskbar Wireless Battery Widget
// @description     Show wireless device battery levels as part of the taskbar itself, or as tray icons. Based on BatteryHub's device support.
// @version         1.1
// @author          m417z
// @github          https://github.com/m417z
// @twitter         https://twitter.com/m417z
// @homepage        https://m417z.com/
// @include         windhawk.exe
// @include         explorer.exe
// @license         GPL-3.0-or-later
// @compilerOptions -lhid -lsetupapi -lcfgmgr32 -lole32 -loleaut32 -lcomctl32 -lgdi32 -lruntimeobject -lshell32 -ladvapi32 -lws2_32
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0 or later.
//
// For bug reports and feature requests, please open an issue here:
// https://github.com/ramensoftware/windhawk-mods/issues
//
// For pull requests, development takes place here:
// https://github.com/m417z/my-windhawk-mods

// ==WindhawkModReadme==
/*
# Taskbar Wireless Battery Widget

![Screenshot](https://i.imgur.com/CM06OIH.png)

Display battery levels for supported wireless mice, keyboards, headsets and
controllers in the Windows 11 taskbar, or as one system tray icon per device.
Hover for details, including the estimated time remaining. In the taskbar, click
the battery levels to open a panel with the details of all devices, and
right-click them to refresh or show/hide individual devices. Click a tray icon
for the same menu.
Configure the display mode, refresh interval, low-battery threshold, font size and
device spacing in Windhawk. Windhawk manages startup and enabling/disabling the mod.

In taskbar mode, the battery levels are part of the primary taskbar, at the left
of its notification area, or above it on a vertical taskbar. On Windows 10, or
with a taskbar that isn't the Windows 11 one, tray icons are shown instead.

The devices are queried in a dedicated Windhawk process, and Explorer only shows
the battery levels in the taskbar. The mod doesn't run together with the
standalone BatteryHub app (formerly Wireless Battery) or its Chinese adaptation,
so that the devices aren't queried twice. Exit the standalone app before
enabling the mod. If the display does not start, exit that app and
disable/re-enable the mod. While the mod is enabled, the standalone app doesn't
start.

Two other mods cover parts of this one: [BT Battery
Monitor](https://windhawk.net/mods/bt-battery-monitor) shows Bluetooth battery
levels in the tray, and [Logitech Battery
Tray](https://windhawk.net/mods/logitech-battery-tray) shows Logitech devices
in the taskbar, through G HUB and HID++. This mod also reads the Bluetooth
levels that Windows exposes and speaks HID++ itself, and adds vendor protocols
for many other brands. If Bluetooth or Logitech devices are all you need, one
of those mods may be enough. Enabled together with this mod, they show the same
devices twice.

## Device support and limitations

- The device drivers are ported from [BatteryHub](https://git.krisgfx.com/krisgfx/Wireless-Device-Battery-Monitor),
  reviewed up to its commit [c745b8f](https://git.krisgfx.com/krisgfx/Wireless-Device-Battery-Monitor/commit/c745b8f81357fd368a506d3080117f50b14d82f7)
  (December 23, 2026). Brand support does not mean every model is supported,
  and not every BatteryHub driver is included (see below).
- Vendor-specific battery queries send HID output/feature reports, or serial
  commands for supported ATK, Razer and Sony headsets, to peripherals and read
  their replies.
  These community-derived protocols have not been verified on every supported
  model. Queries can conflict with vendor utilities that access a device
  exclusively.
- Periodic queries can wake a device right after it goes to sleep, or keep its
  lights from turning off. Add such a device to the **Devices to exclude**
  setting to stop querying it. Hiding a device in the menu only hides it from
  the display.
- Drawing tablets are never queried for a standard HID battery level.
- SMAILWOLF, MCHOSE, AJAZZ, EWEADN and other brands share a receiver with the
  hardware ID A8A5:2255. One version of it reports the battery level, e.g. for
  the SMAILWOLF RS7 and the MCHOSE G7. The other one, e.g. of the SMAILWOLF RS6
  and M3, always reports 100%, so mice that use it aren't shown.
- Bluetooth PlayStation controllers are only read after another app (e.g. Steam)
  has switched them to full reports. The mod doesn't do that itself, because it
  breaks DirectInput for other apps until the controller is turned off and on.
- The Logitech G435 is only read when enabled in settings, on its newer
  LIGHTSPEED dongle (046D:0ADF). Its level is estimated from the battery
  voltage and reads high while charging, and charging is inferred from a rising
  voltage.
- Sony Bluetooth headphones and earbuds, such as the WH-1000XM3, are only
  asked for their battery level when enabled in settings, at most every 5
  minutes, over the Bluetooth channel of the Sony Headphones Connect app. They
  may not answer while that app on a phone is connected to them. Their answer is
  shown instead of the level from Windows, if there is one. The WH-1000XM6 isn't
  asked; its level is read from Windows.
- Standard Bluetooth battery readings depend on what Windows exposes.
- A phone's battery is read from the status file of Microsoft Phone Link, when
  Phone Link is set up. The phone itself isn't contacted.
- In taskbar mode low battery is indicated by red text; notification balloons
  are available in tray mode. Sleep/last-known readings are dimmed.
- The estimated time remaining, or until fully charged, is based on how fast
  the battery level changed, measured from one level change to the next. It's
  shown once the measurements span at least 10 minutes, and gaps of more than
  30 minutes without a reading, e.g. while the device or the computer sleeps,
  aren't counted. The rates are kept for each device, so after a restart the
  estimate is shown right away. Devices that only report coarse levels get no
  estimate.

## Differences from BatteryHub

- Battery queries are only sent to product IDs known to use each protocol,
  including on vendor IDs that several brands share and that BatteryHub queries
  as a whole (Glorious, Hitscan, G-Wolves, Kysona and its partner brands,
  LAMZU, ZOWIE). Logitech, Razer and Corsair vendor IDs belong to one brand
  each, so their devices are recognized by the HID collections of their
  protocol (HID++, Razer's 91-byte feature report, Corsair Bragi) instead.
- Not included: drivers that switch a device to another mode or need
  keep-alive traffic (e.g. Razer Barracuda X (2022), Razer BlackShark V2 Pro
  (2023), Logitech G435 on its older dongle, Turtle Beach), drivers that hold
  Bluetooth connections (Galaxy Buds, Nothing Ear, Soundcore headphones, Steam
  Controller, GameSir Cyclone Pro), Google Fast Pair earbud details, the
  HeadsetControl integration, BatteryHub's optional auto-detection of shared
  protocol families, its list of receivers from device requests, most of which
  are untested, and drivers that query many products of a shared vendor ID or
  haven't been reviewed for the mod yet (e.g. other Keychron mice, Jabra,
  8BitDo, NuPhy, most Royal Kludge and VGN devices).
- Some headsets that BatteryHub reads through HeadsetControl are read by the
  mod itself: Logitech G PRO X 3 LIGHTSPEED and G930, Lenovo Wireless VoIP
  Headset, FIFINE HT6, and SteelSeries Arctis 7P, Arctis 9 (later revision)
  and Arctis Nova 7P V2.
- Keychron mice on the Link-KM receiver (3434:D026), such as the M5, and the
  M5 on its USB cable (3434:D068) are read by the mod itself. BatteryHub reads
  that receiver only for the Nape Pro trackball, the BM25 and the M6, and not
  that cable.
- Some devices are asked less often: the Razer BlackShark V3 / V3 X rate limit
  (one query per 5 minutes) also counts failed queries, and the receivers of ATK,
  VGN, VXE and IQUNIX keyboards and of the AJAZZ AK992 are asked every 10
  minutes, also after a failed query.
- The Logitech G435 on its newer dongle is read only when enabled in settings,
  at most every 10 minutes (sooner after a read without an answer) while an app
  uses its audio, and the dongle's mode is set back after each read. Its
  voltage curve, measured down to the headset's shutdown, reads lower than
  BatteryHub's near empty.
- Sony Bluetooth headphones are read only when enabled in settings.
- AirPods are read by the mod's own receiver, which is off by default (see
  below).
- The phone's battery is read from Phone Link's card by its layout and icons
  rather than its English and Japanese text, so it works with any Windows
  display language and regional format.
- The taskbar widget is part of the taskbar's layout, not a window placed over
  the taskbar, so the task buttons and the tray make room for it.
- BatteryHub's app features, such as battery history, alert rules, renaming
  and updates, aren't included.

## Optional AirPods reception

AirPods BLE reception is **off by default**. Enable it in settings if needed.
It passively receives nearby Apple proximity broadcasts while enabled, without
changing pairing or audio settings. Battery levels are approximate, in steps
of about 10%; open the charging case near the computer to obtain case readings.

Only AirPods and Beats models that are paired with this PC are shown, with the
strongest recent broadcast of each model. Broadcast ownership cannot be
verified, so a nearby pair of the same model that belongs to someone else can
be shown instead. Readings older than 30 seconds are marked as historical at
the next refresh, and entries expire after about two minutes without a
broadcast. Raw Bluetooth addresses and encrypted payloads are not written to
disk.

## Styling with Windows 11 Taskbar Styler

The taskbar widget can be styled with [Windows 11 Taskbar
Styler](https://windhawk.net/mods/windows-11-taskbar-styler). It's a `Button`
named `WirelessBatteryWidget`, with a `StackPanel` named `Device` for each
device. A device has a `FontIcon` named `DeviceIcon`, a `TextBlock` named
`LevelText` and a `FontIcon` named `ChargingIcon`. For example, the target
`Button#WirelessBatteryWidget > * > TextBlock#LevelText` matches the battery
levels.

## Credits and license

The mod was [originally
submitted](https://github.com/ramensoftware/windhawk-mods/pull/7789) by
[TotallyWireless](https://github.com/TotallyWireless).

GNU GPL v3.0 or later. Based on [BatteryHub](https://git.krisgfx.com/krisgfx/Wireless-Device-Battery-Monitor) (formerly Wireless
Battery) and the [Chinese / G87 adaptation](https://git.krisgfx.com/krisgfx/Wireless-Device-Battery-Monitor/commit/d70a1b54f71c1f52e02b2e771d0071f14a3e0ede).
The original port to a Windhawk mod was done by [yaoiyiXu](https://github.com/yaoiyiXu)
in [windhawk-mods#7564](https://github.com/ramensoftware/windhawk-mods/pull/7564).
AirPods protocol reference: [SpriteOvO/AirPodsDesktop](https://github.com/SpriteOvO/AirPodsDesktop)
(GPL-3.0-or-later). Logitech G435 voltage curve:
[minchiki/g435-hub](https://github.com/minchiki/g435-hub) (MIT), and dongle
replies: [DsGrilo/G435-Battery-app](https://github.com/DsGrilo/G435-Battery-app)
(MIT). Sony headphones protocol: [Gadgetbridge](https://codeberg.org/Freeyourgadget/Gadgetbridge).
The dedicated host follows the official Windhawk "Mods as tools" example.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- displayMode: taskbar
  $name: Display mode
  $options:
  - taskbar: Taskbar icons and battery levels
  - tray: One tray icon per device
- pollSeconds: 60
  $name: Device refresh interval (seconds, 10-600)
- warningPercent: 15
  $name: Low-battery threshold (0-50)
- fontSize: 13
  $name: Battery font size (10-24)
- deviceGap: 14
  $name: Device spacing (4-40)
- hideSleeping: false
  $name: Hide sleeping devices and last-known readings
- timeRemaining: true
  $name: Show the estimated time remaining
  $description: >-
    In tooltips, the devices panel and the menu, based on how fast the battery
    level changed while the device was in use.
- enableAirPods: false
  $name: Receive nearby AirPods battery broadcasts
  $description: >-
    Approximate readings for AirPods paired with this PC; a nearby pair of the
    same model can be shown instead.
- enableG435: false
  $name: Read the Logitech G435 over its LIGHTSPEED dongle
  $description: >-
    The newer dongle (046D:0ADF) only. The level is estimated from the battery
    voltage, and the headset is read at most every 10 minutes while an app uses
    its audio.
- enableSonyHeadphones: false
  $name: Read Sony Bluetooth headphones and earbuds
  $description: >-
    For models that Windows shows no battery level for, such as the
    WH-1000XM3, and for the levels of each earbud and the case. All connected
    models except the WH-1000XM6 are asked, also those that Windows shows a
    level for, at most every 5 minutes, over the Bluetooth channel of the Sony
    Headphones Connect app.
- ignoredDevices: [""]
  $name: Devices to exclude
  $description: >-
    Battery queries are never sent to these devices. Each entry is a hex
    VID:PID pair, for example 28BD:0947 for a device with the hardware ID
    VID_28BD&PID_0947 (Device Manager, device properties, Details tab).
    Devices read from Windows or Phone Link (standard Bluetooth battery
    levels, Xbox controllers, phones) aren't affected; hide them in the menu
    instead.
*/
// ==/WindhawkModSettings==

// The device drivers are ported from BatteryHub (git.krisgfx.com/krisgfx/Wireless-Device-Battery-Monitor),
// reviewed up to commit c745b8f81357fd368a506d3080117f50b14d82f7 (2026-12-23). Differences from upstream:
//  * Vendor protocols are only sent to known product IDs (Glorious, Hitscan, G-Wolves, Kysona, LAMZU,
//    ZOWIE DW, AJ179, AJ-series), and the Darmoshark Nordic receiver also needs its product name.
//  * Upstream drivers that are not included:
//    - mode switches or keep-alive traffic: barracuda_pro, logitech_g435_0acb,
//      turtlebeach, plantronics, finalmouse, eightbitdo, wobkey, scuf, zhuaudio; in razer_headset the
//      Barracuda X (2022), BlackShark V2 Pro (2023), BlackShark V2 Pro for Xbox and V2 HyperSpeed (and the
//      Kraken V4 family, read with the same requests); in gamesir the Cyclone 2 (and the G7 Pro and G7 Pro 8K,
//      read by the same code); in misc_mice the Wraith W1 (and Incott, which shares its ids); in playstation
//      the optional switch to full reports;
//    - many products of a shared vendor id: keychron, jabra, mchose (5253), rawm, raigor, sonix, via_dongle,
//      vgn_client, autodetect / headset_chips (shared protocol families on unknown product ids), and
//      known_receivers (mostly untested ids). The ids of known_receivers that owners confirmed are in kysona
//      (HATOR Pulsar 3 PRO, ENDORFY LIV Plus on 3738:00AE) and atk_keyboard (IQUNIX 320F:5048);
//    - Bluetooth connections or BLE infrastructure: galaxy_buds, nothing_ear, steam_controller, gamesir_ble,
//      soundcore, moto_buds, marshall, jbl_speaker, armorx, airpods_aap, huawei_freebuds,
//      fastpair / ble_adverts, and headsetcontrol (external tool);
//    - not reviewed yet: beitong, chimera, darkrim, eweadn, fantech, flydigi, gamesir_sapjoy,
//      maono, moondrop, niceboy, nuphy, nuphy_halo96, pressplay_icarus, redragon_evision, royal_kludge,
//      scyrox, semico, sinowealth_receiver, vgn, zenith; in misc_mice the Delux M800 and ARDOR Fury V2;
//    - other: logitech_g435_jieli (an estimate from Bluetooth and audio activity), zebronics (only run on
//      Linux upstream), graphite (reads the headset's memory), unsupported (devices without a battery
//      reading, listed in the menu).
//  * Left out of included drivers: the Rongyuan mouse model read (it reroutes the receiver to the mouse);
//    the IO Aurora Pro on 3554:FB40, the 25A7 receivers FA09, FA0A, FA34, FA48, FA49, FA4A and FA55, and the
//    Razer Nari Essential (their levels are not confirmed); and the ATK serial dongles 3206:0861 / 0871 / 0881
//    (they need an encrypted handshake).
//  * The dongles of mchose_v9turbo are read by hub_5565_headsets.
//  * Headsets that upstream reads only through HeadsetControl are read with its protocols: Logitech G PRO X 3
//    LIGHTSPEED (in logitech_centurion) and G930, Lenovo Wireless VoIP Headset, FIFINE HT6, and the
//    SteelSeries Arctis 7P (12D5), Arctis 9 (12C4) and Arctis Nova 7P V2 (2298).
//  * Keychron mice on the Link-KM receiver 3434:D026 and the M5 (1K) on its cable (D068) are read with the B5 03
//    and B3 06 requests that upstream sends on the Type-C Link-KM (D029); upstream reads D026 only for the
//    Nape Pro, BM25 and M6, and not D068.
//  * logitech reads the MX Master 4 like other mice, and has no charging curve for the PRO X Wireless.
//  * logitech_g435_0adf only runs when enabled in the settings. It sets the dongle's remote mode back after a
//    read, and doesn't read when the headset isn't linked or the mode isn't known. It reads the headset at most
//    every 10 minutes (sooner after a read without an answer) and only while its audio is in use, uses
//    minchiki/g435-hub's voltage curve and infers charging like logitech_g435_0acb.
//  * sony_headphones only runs when enabled in the settings. It sends nothing after an unknown init reply, keys
//    the headphones like the Bluetooth fallback, and skips the devices to exclude and those without an audio
//    profile (PlayStation controllers).
//  * The BlackShark V3 / V3 X rate limit also applies to queries that fail, and atk_keyboard does not ask a
//    receiver again 30 s after a failed query.
//  * ajazz_ak992 asks the receiver at most every 10 minutes rather than every poll, waits up to 1 s for a reply
//    rather than 600 ms, and once the keyboard has answered, lists it as asleep while it doesn't.
//  * generic doesn't list Bluetooth devices that aren't connected.
//  * A device missing from a poll is not asked again at once; its last value stays shown for one more poll.
//  * The Phone Link card is read from its layout, percent text and battery icon instead of its English and
//    Japanese text, so any display language and regional format works.
//  * The full-charge state, the per-bud Fast Pair details and the app features (history, alerts, renaming,
//    updates) are not included; the display and the AirPods reader are the mod's own.

// Driver namespaces isolate file-local helpers from the original translation units.

#include <windows.h>
#include <windhawk_utils.h>
#include <initguid.h>
#include <hidsdi.h>
#include <hidpi.h>
#include <algorithm>
#include <appmodel.h>
#include <array>
#include <atomic>
#include <audiopolicy.h>
#include <batclass.h>
#include <cfgmgr32.h>
#include <cmath>
#include <commctrl.h>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <cwctype>
#include <dbt.h>
#include <devguid.h>
#include <devpkey.h>
#include <hidclass.h>
#include <initializer_list>
#include <map>
#include <memory>
#include <mmdeviceapi.h>
#include <mutex>
#include <optional>
#include <roapi.h>
#include <sddl.h>
#include <set>
#include <setupapi.h>
#include <shellapi.h>
#include <span>
#include <string>
#include <thread>
#include <tlhelp32.h>
#include <utility>
#include <vector>
#include <ws2bth.h>
#include <xinput.h>

#undef GetCurrentTime  // a windows.h macro, which breaks Storyboard::GetCurrentTime
#include <winrt/Windows.Devices.Bluetooth.Advertisement.h>
#include <winrt/Windows.Devices.Power.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Gaming.Input.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

enum class DeviceKind { Other, Mouse, Headset, Keyboard, Gamepad, Phone, Microphone };

// One battery-powered device, as seen during a single poll.
struct DeviceStatus {
    std::wstring key;          // stable identity across polls (used for the tray icon id)
    std::wstring name;         // human readable name
    std::wstring via;          // "2.4 GHz receiver", "Bluetooth", "USB cable", ...
    DeviceKind kind = DeviceKind::Other;
    int  percent    = -1;      // 0..100, or -1 when unknown right now
    std::wstring levelText;    // set when the device only reports coarse levels ("Low", "Full"...)
    std::wstring detailText;   // optional per-component battery information for tooltips/console
    bool charging   = false;
    bool asleep     = false;   // receiver answered but the device is sleeping (keep last value)
    bool connected  = true;    // false: receiver present, device switched off (hidden)
    int  millivolts = 0;       // battery voltage when reported (0 = unknown)
    int  graceSec   = 0;       // keep showing the last value this long if the device stops answering
};

// Queries every supported device. Blocking (can take a second or two); call from a worker thread.
std::vector<DeviceStatus> PollAllDevices(HANDLE stopEvent = nullptr);

// Thin Win32 HID layer shared by all drivers.
//
// Report buffers follow hidapi conventions so protocol code from other projects maps 1:1:
//  * Write/SetFeature: data[0] is the report ID (0 when the device does not number its reports);
//    the buffer is zero-padded to the report length.
//  * Read: a leading 0 report ID is stripped, so data[0] is the first payload byte for
//    unnumbered reports and the report ID for numbered ones.
struct HidColl {
    std::wstring path;
    USHORT vid = 0, pid = 0, version = 0;
    int iface = -1;  // USB interface number (MI_xx in the path), -1 when unknown
    HIDP_CAPS caps{};
    USHORT page() const { return caps.UsagePage; }
    USHORT usage() const { return caps.Usage; }
    USHORT inLen() const { return caps.InputReportByteLength; }
    USHORT outLen() const { return caps.OutputReportByteLength; }
    USHORT featLen() const { return caps.FeatureReportByteLength; }
};

std::vector<HidColl> EnumHid();

class HidDev {
public:
    HidDev() = default;
    ~HidDev() { Close(); }
    HidDev(const HidDev&) = delete;
    HidDev& operator=(const HidDev&) = delete;

    bool Open(const HidColl& c);            // read/write, overlapped
    bool OpenReadOnly(const HidColl& c);    // read only, overlapped: for push-only collections another app may hold
    bool OpenFeatureOnly(const HidColl& c);  // zero access: enough for feature reports, works on mice/keyboards
    void Close();
    bool ok() const { return h_ != INVALID_HANDLE_VALUE; }
    const HidColl& coll() const { return c_; }

    bool Write(const std::vector<BYTE>& data, int timeoutMs = 500);
    bool Write(std::initializer_list<BYTE> data, int timeoutMs = 500) { return Write(std::vector<BYTE>(data), timeoutMs); }
    // Reads one input report into `buf` (resized to fit). Returns the byte count, -1 on timeout, or
    // kReadError when the read itself fails, e.g. after the device is unplugged.
    int Read(std::vector<BYTE>& buf, int timeoutMs);
    static constexpr int kReadError = -2;
    // For collections without an interrupt OUT pipe (WriteFile fails there): arms a read, sends
    // `data` with HidD_SetOutputReport, and returns the first input report like Read() does.
    int SetOutputAndRead(const std::vector<BYTE>& data, std::vector<BYTE>& buf, int timeoutMs);
    void Flush();  // discard queued input reports

    bool SetFeature(const std::vector<BYTE>& data);
    bool GetFeature(BYTE reportId, std::vector<BYTE>& out);  // out[0] = report ID
    bool GetFeatureByte(BYTE reportId, BYTE& value);  // numbered 2-byte report on a read handle
    bool GetInputReport(BYTE reportId, std::vector<BYTE>& out);  // current input report via the control pipe; out[0] = report ID

private:
    HANDLE h_ = INVALID_HANDLE_VALUE;
    bool overlapped_ = false;
    HidColl c_;
};

std::wstring HidProduct(const HidColl& c);
std::wstring Hex4(USHORT v);
int Clamp100(int v);
int MapTo100(int v, int lo, int hi);  // linear map lo..hi -> 0..100, clamped
// Piecewise-linear interpolation through (mv[i], pct[i]); tables sorted by descending voltage.
int Interpolate(int mv, const int* mvTable, const int* pctTable, int n);
DeviceKind GuessKind(const std::wstring& name);
// Device type from the top-level collections a device exposes (mouse > gamepad > keyboard).
DeviceKind KindFromCollections(const std::vector<HidColl>& all, USHORT vid, USHORT pid);

// One request / reply exchange for drivers: writes `req` (report ID first) and hands each input report
// that arrives before the deadline to `accept` until it returns true. False on a failed write or when
// nothing was accepted in time.
template <class Accept>
bool AskHid(HidDev& d, const std::vector<BYTE>& req, int timeoutMs, Accept accept, bool flush = true) {
    if (flush) d.Flush();
    if (!d.Write(req)) return false;
    ULONGLONG end = GetTickCount64() + (ULONGLONG)timeoutMs;
    std::vector<BYTE> r;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0) return false;
        if (d.Read(r, left) < 0) return false;
        if (accept(r)) return true;
    }
}

// A request of `len` bytes: `head` followed by zeros.
inline std::vector<BYTE> HidFrame(std::initializer_list<BYTE> head, size_t len) {
    std::vector<BYTE> f(head);
    if (f.size() < len) f.resize(len, 0);
    return f;
}

// Each driver looks at the enumerated HID collections, talks to the devices it recognises and
// appends what it finds. A driver claims a device (vendor/product id) once it has handled it so
// that the generic fallbacks further down the chain do not report it twice.
struct PollContext {
    std::vector<HidColl> colls;
    std::set<std::pair<USHORT, USHORT>> claimed;
    std::vector<DeviceStatus> out;
    std::set<std::wstring> btContainers;  // container ids of Bluetooth devices already listed (skipped by PollGenericHid)

    bool IsClaimed(USHORT vid, USHORT pid) const { return claimed.count({ vid, pid }) != 0; }
    void Claim(USHORT vid, USHORT pid) { claimed.insert({ vid, pid }); }
    void Add(const DeviceStatus& s, USHORT vid, USHORT pid) {
        out.push_back(s);
        Claim(vid, pid);
    }
    // `base`, or `base#2`, `base#3`, ... when a connected device already uses it (identical receivers).
    std::wstring StableKey(const std::wstring& base) const {
        auto taken = [&](const std::wstring& k) {
            for (const auto& s : out)
                if (s.key == k && s.connected) return true;
            return false;
        };
        if (!taken(base)) return base;
        for (int n = 2;; ++n)
            if (!taken(base + L"#" + std::to_wstring(n))) return base + L"#" + std::to_wstring(n);
    }
    // Distinct (vid, pid) pairs for a vendor that are not claimed yet.
    std::vector<std::pair<USHORT, USHORT>> Products(USHORT vid) const {
        std::set<std::pair<USHORT, USHORT>> s;
        for (const auto& c : colls)
            if (c.vid == vid && !IsClaimed(c.vid, c.pid)) s.insert({ c.vid, c.pid });
        return { s.begin(), s.end() };
    }
    // Collections of one product, optionally filtered.
    template <class Pred>
    std::vector<const HidColl*> Find(USHORT vid, USHORT pid, Pred pred) const {
        std::vector<const HidColl*> r;
        for (const auto& c : colls)
            if (c.vid == vid && c.pid == pid && pred(c)) r.push_back(&c);
        return r;
    }
};

// G-Wolves model names (shared by the Glorious- and Kysona-protocol drivers).
const wchar_t* GWolvesModelName(USHORT pid);
bool GWolvesIsCable(USHORT pid);

// Vendor drivers (run in this order).
void PollGlorious(PollContext& ctx);          // also Hitscan, G-Wolves XVI, WLMouse YING
void PollGloriousModelI2(PollContext& ctx);   // Glorious Model I 2 / O 2 / D 2 Wireless (passive)
void PollAula(PollContext& ctx);              // AULA / MCHOSE / Redragon keyboards, AULA SC580 (before Kysona, same vendor id)
void PollAulaMouse(PollContext& ctx);         // AULA X9 Ultra and V9 mice (320F:22A0), X9 (320F:22BA)
void PollAulaHeadset(PollContext& ctx);       // AULA A7Pro headset
void PollDareu(PollContext& ctx);             // DAREU EM901X / A84 / A950 Wing, Togran, Sharkoon SGM50W, iRocks M31R
void PollPiao(PollContext& ctx);              // IPI PIAO mouse (372E:1014 receiver, wired 1015 / 1028 / 1056)
void PollDarmoshark(PollContext& ctx);        // Darmoshark M3 / M3S
void PollDarmosharkNrf(PollContext& ctx);     // Darmoshark M3S Pro / M3 PRO (Nordic receivers)
void PollWaizowlOgm(PollContext& ctx);        // WAIZOWL OGM Wireless
void PollAtkSerial(PollContext& ctx);         // ATK N9 Pro / N9 Ultra headsets (virtual COM port)
void PollAtkMercury(PollContext& ctx);        // ATK Mercury I / M1 headset
void PollAtkKeyboard(PollContext& ctx);       // ATK / VGN / VXE Evision keyboards, ATK Z87, AJAZZ AK992
void PollPulsar(PollContext& ctx);            // Pulsar X2 V3 and other Sonix-based Pulsar mice, PRO Dongle
void PollAtkBitmouse(PollContext& ctx);       // ATK / VXE NearLink and 8K Nano dongles
void PollHub5565Headsets(PollContext& ctx);   // MCHOSE X9 / V9 Turbo+, ATK N9 V2, VXE V1, Havit H2039BG headsets
void PollHecateG5mPro(PollContext& ctx);      // HECATE G5M PRO Dual 8K
void PollKysona(PollContext& ctx);            // also Pulsar, ATK / VXE, Hitscan Hyperlight, HECATE, HATOR
void PollKeychron(PollContext& ctx);          // Keychron mice on the Link-KM, Ultra-Link 8K and TurboLink 8K receivers, M5 cable
void PollIChipKeyboard(PollContext& ctx);     // Yunzii B87 and other keyboards on the I-CHIP receiver
void PollCherry(PollContext& ctx);            // CHERRY MX 3.0S Wireless, CHERRY XTRFY
void PollCrociris(PollContext& ctx);          // CROCIRIS X7 series mice (36F9:AA20)
void PollXiberia(PollContext& ctx);           // XIBERIA K03S headset
void PollArbiter(PollContext& ctx);           // Arbiter Studio Akitsu (373E, before LAMZU)
void PollLamzu(PollContext& ctx);             // LAMZU mice on vendor ids 373E / 37B0
void PollEndgame(PollContext& ctx);           // Endgame Gear 4K mice
void PollEndgameWe(PollContext& ctx);         // Endgame Gear XM2we
void PollVaxee(PollContext& ctx);             // VAXEE receivers, ZYGEN NP-01S V2
void PollWlmouse(PollContext& ctx);           // WLMouse Beast / Sword
void PollNinjutso(PollContext& ctx);          // Ninjutso Sora V2 / Ten
void PollSprime(PollContext& ctx);            // Sprime PM1
void PollPwnage(PollContext& ctx);            // Pwnage PUC Pro Symm 3
void PollBloody(PollContext& ctx);            // Bloody R72 / R73 / R76 / R77 mice
void PollAkko(PollContext& ctx);              // Akko V9 Dash Pro / Dash V9 Ultra
void PollAkkoKeyboard(PollContext& ctx);      // Akko / ROYALAXE keyboards (25A7:2420)
void PollRongyuan(PollContext& ctx);          // Rongyuan receivers (Attack Shark, Ajazz keyboards, ...)
void PollVgnTurbo(PollContext& ctx);          // VGN Dragonfly Turbo mice (391D "kc2" receivers)
void PollAulaF99Max(PollContext& ctx);        // AULA F99 MAX (05AC:024F)
void PollSonixFefc(PollContext& ctx);         // AJAZZ AK820 MAX / AULA F87 Pro V2C on the SONiX 0C45:FEFC receiver
void PollAjazzAj200p(PollContext& ctx);       // AJAZZ AJ200 / AJ200P NL AI mice (363C receivers)
void PollHecateG5(PollContext& ctx);          // HECATE G5 Max headset
void PollFnatic(PollContext& ctx);            // FNATIC BOLT (2F0E:0203 receiver / 0204 cable)
void PollSolakaka(PollContext& ctx);          // Solakaka SM809 Pro (passive reports)
void PollEweadnX23(PollContext& ctx);         // EWEADN X23 Pro (04F3:026F receiver, passive reports)
void PollSonyInzone(PollContext& ctx);        // Sony INZONE H9 II / H5 / Buds (HID), H9 / H7 (serial port)
void PollPlayStationLink(PollContext& ctx);   // PULSE Explore earbuds on the PlayStation Link adapter
void PollFractal(PollContext& ctx);           // Fractal Design Scape
void PollJbl(PollContext& ctx);               // JBL Quantum headsets
void PollIkf(PollContext& ctx);               // iKF headsets
void PollRog(PollContext& ctx);               // ASUS ROG keyboards, mice and headsets
void PollZowie(PollContext& ctx);             // BenQ ZOWIE EC-CW / DW / U2 mice
void PollMchoseA5(PollContext& ctx);          // MCHOSE A5 Pro / Pro Max
void PollRapoo(PollContext& ctx);             // Rapoo VT gaming mice (mostly passive battery reports)
void PollAreson(PollContext& ctx);            // Areson receivers (Redragon M913 / M915RGB-WL, Xtrfy M4)
void PollMchoseG3(PollContext& ctx);          // MCHOSE G3 V2
void PollMsi(PollContext& ctx);               // MSI wireless mice
void PollMachenike(PollContext& ctx);         // Machenike L7 Arctic / L7 Mix
void PollMchoseModern(PollContext& ctx);      // MCHOSE K7 V2 Ultra+ and other Nordic mice
void PollXiaomi(PollContext& ctx);            // Xiaomi Mi Mouse 4 Pro
void PollMchoseHeadset(PollContext& ctx);     // MCHOSE V9 Pro 2 headset
void PollMchoseV9Pro(PollContext& ctx);       // MCHOSE V9 / V9 PRO / S9 PRO / G9 PRO headsets (291D:385D)
void PollMchoseKeyboard(PollContext& ctx);    // MCHOSE keyboards on the 3837:3033 / 300D receivers
void PollMl903Nearlink(PollContext& ctx);     // Thunderobot ML903
void PollDexp(PollContext& ctx);              // DEXP GS Flare
void PollGamebooster(PollContext& ctx);       // GAMEBOOSTER GB-WM18W, FURYCUBE G11
void PollMiscMice(PollContext& ctx);          // Motospeed X6, Xenta and YJX receivers, Ajazz AJ179 and AJ159/AJ-series
void PollRazerHeadsets(PollContext& ctx);     // Razer BlackShark V3 / V2 Pro (2020), Barracuda X (2021) / X Chroma, Nari
void PollRazerKrakenV3Pro(PollContext& ctx);  // Razer Kraken V3 Pro (dongle's virtual COM port)
void PollHyperX(PollContext& ctx);
void PollLogitechG735(PollContext& ctx);      // Logitech G735 (046D:0AD8)
void PollLogitechCenturion(PollContext& ctx); // Logitech G PRO X 2 / X 3 / G522 / ASTRO A20 X (Centurion)
void PollLogitechG321(PollContext& ctx);      // Logitech G321 LIGHTSPEED
void PollLogitechG435(PollContext& ctx);      // Logitech G435 (046D:0ADF), when enabled in the settings
void PollLogitechG930(PollContext& ctx);      // Logitech G930 (046D:0A1F)
void PollAstro(PollContext& ctx);             // ASTRO / Logitech A50 and A20 headsets
void PollLogitech(PollContext& ctx);
void PollRazer(PollContext& ctx);
void PollSteelSeriesElite(PollContext& ctx);  // SteelSeries Arctis Nova Elite
void PollSteelSeriesOmni(PollContext& ctx);   // SteelSeries Arctis Nova Pro Omni
void PollSteelSeries(PollContext& ctx);
void PollAudeze(PollContext& ctx);            // Audeze Maxwell / Maxwell 2
void PollEndorfy(PollContext& ctx);           // ENDORFY Viro Wireless, LIV Plus Wireless, Celeris 1800
void PollRoccat(PollContext& ctx);            // ROCCAT Syn Max Air headset, Kone Pro Air mouse
void PollAkg(PollContext& ctx);               // AKG N9 Hybrid
void PollNzxt(PollContext& ctx);              // NZXT Lift Elite Wireless
void PollFifine(PollContext& ctx);            // FIFINE HT6 headset
void PollLenovoVoip(PollContext& ctx);        // Lenovo Wireless VoIP Headset
void PollCorsair(PollContext& ctx);
void PollCoolerMaster(PollContext& ctx);
void PollPlayStation(PollContext& ctx);
void PollSwitchPro(PollContext& ctx);         // Switch Pro-compatible controllers (passive)
void PollGameSir(PollContext& ctx);           // Nova Lite / Nova 2 / Nova 2 Lite / Nova Lite 2
void PollMojhon(PollContext& ctx);            // MOJHON gamepads (E2B7:122C)
void PollSonyPulse3d(PollContext& ctx);       // Sony PULSE 3D, Gold / Platinum Wireless (passive)
void StopSonyPulse3d();                       // ends the PULSE 3D listeners (polling thread only)
void PollPhoneLink(PollContext& ctx);         // phone battery from Microsoft Phone Link
void PollAlienware(PollContext& ctx);         // Alienware AW920H headset
void PollHidBatteryClass(PollContext& ctx);   // QCY H3 Pro (Windows HID battery class)
void PollSonyHeadphones(PollContext& ctx);    // Sony WH / WF Bluetooth headphones (RFCOMM), when enabled in the settings
// Fallbacks.
void PollBluetooth(PollContext& ctx);
void PollGenericHid(PollContext& ctx);
void PollAirPods(PollContext& ctx);
void PollXInput(PollContext& ctx);

// The taskbar widget, "[icon] 30%  [icon] 93%", is part of Explorer's taskbar XAML, while the devices
// are polled in the dedicated Windhawk process, so that a stuck device query never blocks Explorer.
// The polling process sends the widget's content with WM_COPYDATA to a message-only window, which
// Explorer creates while the widget is attached. Explorer shows the devices panel on a click, posts
// right-clicks back to the polling process's window for its menu, and asks it for the content when it
// creates the receiver.
namespace WidgetIpc {
constexpr const wchar_t* kToolWindowClass = L"TaskbarWirelessBatteryWnd";
constexpr const wchar_t* kReceiverClass = L"TaskbarWirelessBatteryXaml";
constexpr ULONG_PTR kCopyDataId = 0x57424D31;  // "WBM1"
constexpr UINT kMenuMessage = WM_APP + 3;
constexpr UINT kResendMessage = WM_APP + 4;

enum ItemFlags : UINT32 { kCharging = 1, kDim = 2, kLow = 4, kBluetooth = 8 };

struct Item {
    INT32 kind;             // DeviceKind
    INT32 percent;          // -1 = unknown
    UINT32 flags;           // ItemFlags; kBluetooth picks the Bluetooth icon for an unknown device type
    wchar_t text[24];       // shown instead of the percentage when set (coarse levels like "Low")
    wchar_t name[128];
    wchar_t status[128];    // e.g. "85%, charging, full in about 40 min"
    wchar_t details[128];   // optional, e.g. per-component levels
    wchar_t via[32];        // connection, e.g. "Bluetooth"
};

// Sent without the unused items.
struct Payload {
    UINT32 visible;         // 0 when tray icons are shown instead
    INT32 fontSize, gap;
    UINT32 count;
    Item items[32];
};
}  // namespace WidgetIpc

// Live, read-only BLE reception; no pairing, settings or audio changes.
void StartAirPods();
void StopAirPods();
void SetAirPodsRefreshEvent(void* event);
void RefreshAirPods(std::vector<DeviceStatus>& devices);

// Independent decoder of Apple proximity advertisements. Layout reference:
// SpriteOvO/AirPodsDesktop, Source/Core/AppleCP.h and AppleCP.cpp (GPL-3.0-or-later).
namespace airpods {
struct Battery {
    int left = -1, right = -1, box = -1;  // single-battery models use `left`
    bool leftCharging = false, rightCharging = false, boxCharging = false;
    bool single = false;
    uint16_t model = 0;
};

struct Model { uint16_t id; const wchar_t* name; bool single; };  // single: headphones, neckbands and speakers

inline const Model* FindModel(uint16_t id) {
    static const Model kModels[] = {
        { 0x0220, L"AirPods 1", false },
        { 0x0F20, L"AirPods 2", false },
        { 0x1320, L"AirPods 3", false },
        { 0x1920, L"AirPods 4", false },
        { 0x1B20, L"AirPods 4 ANC", false },
        { 0x0E20, L"AirPods Pro", false },
        { 0x1420, L"AirPods Pro 2", false },
        { 0x2420, L"AirPods Pro 2 USB-C", false },
        { 0x2720, L"AirPods Pro 3", false },
        { 0x0A20, L"AirPods Max", true },
        { 0x1F20, L"AirPods Max USB-C", true },
        { 0x2D20, L"AirPods Max 2", true },
        { 0x0320, L"Powerbeats 3", true },
        { 0x0520, L"BeatsX", true },
        { 0x0620, L"Beats Solo 3", true },
        { 0x0920, L"Beats Studio 3", true },
        { 0x0C20, L"Beats Solo Pro", true },
        { 0x0D20, L"Powerbeats 4", true },
        { 0x1020, L"Beats Flex", true },
        { 0x1720, L"Beats Studio Pro", true },
        { 0x2520, L"Beats Solo 4", true },
        { 0x1A20, L"Beats Pill (2024)", true },
    };
    for (const auto& m : kModels)
        if (m.id == id) return &m;
    return nullptr;
}

inline const wchar_t* ModelName(uint16_t model) {
    const Model* m = FindModel(model);
    return m ? m->name : nullptr;
}

inline int Percent(unsigned nibble) { return nibble <= 10 ? int(nibble * 10) : -1; }

inline bool DecodeProximity(const uint8_t* data, size_t size, Battery& result) {
    if (size != 27 || data[0] != 0x07 || data[1] != 0x19 || data[2] != 0x01) return false;
    Battery next;
    next.model = (uint16_t(data[3]) << 8) | data[4];
    const Model* model = FindModel(next.model);
    if (!model) return false;
    if (model->single) {
        // The battery is in the low nibble of byte 6; the unused nibbles are 0, not 15.
        unsigned level = data[6] & 0x0F;
        bool charging = (data[7] & 0x10) != 0;
        if (level == 0 && (data[6] >> 4) >= 1 && (data[6] >> 4) <= 10) {
            level = data[6] >> 4;
            charging = (data[7] & 0x20) != 0;
        }
        next.single = true;
        next.left = Percent(level);
        next.leftCharging = charging;
        if (next.left < 0) return false;
        result = next;
        return true;
    }
    // Low nibble and bit 4 describe the broadcasting bud; status bit 5 identifies its side.
    const bool fromLeft = (data[5] & 0x20) != 0;
    const int current = Percent(data[6] & 0x0F), other = Percent(data[6] >> 4);
    next.left = fromLeft ? current : other;
    next.right = fromLeft ? other : current;
    next.box = Percent(data[7] & 0x0F);
    next.leftCharging = next.left >= 0 && (data[7] & (fromLeft ? 0x10 : 0x20)) != 0;
    next.rightCharging = next.right >= 0 && (data[7] & (fromLeft ? 0x20 : 0x10)) != 0;
    next.boxCharging = next.box >= 0 && (data[7] & 0x40) != 0;
    if (next.left < 0 && next.right < 0 && next.box < 0) return false;
    result = next;
    return true;
}

// Apple manufacturer data is a sequence of type-length-value messages; the proximity message (type 07)
// can follow another one.
inline bool Decode(const uint8_t* data, size_t size, Battery& result) {
    for (size_t i = 0; data && i + 1 < size; i += 2 + size_t(data[i + 1])) {
        const size_t length = 2 + size_t(data[i + 1]);
        if (i + length > size) break;
        if (data[i] == 0x07 && DecodeProximity(data + i, length, result)) return true;
    }
    return false;
}
} // namespace airpods

// Passive Rapoo status reports, including the report ID (hidapi/Win32 convention).
// Kept independent of Win32 so captured frames can be checked without a mouse.
namespace Rapoo {

enum class Connection { Unknown, Receiver, Bluetooth, Cable };
enum class Profile { Nordic54L, LegacyVT3Pro };

struct Battery {
    int percent = -1;
    bool charging = false;
    Connection connection = Connection::Unknown;
    std::uint16_t mousePid = 0;
};

inline bool DecodeBattery(const std::uint8_t* data, std::size_t size, Battery& out,
                          Profile profile = Profile::Nordic54L) {
    if (!data || !size) return false;
    Battery result;
    unsigned state = 0, percent = 0;
    if (profile == Profile::Nordic54L && data[0] == 0x07) {
        // Nordic 54L: mode, DPI gear, X/Y DPI, battery state, percentage.
        if (size < 9 || (data[1] & 0x0F) > 2) return false;
        switch (data[1] & 0x0F) {
        case 0: result.connection = Connection::Receiver; break;
        case 1: result.connection = Connection::Bluetooth; break;
        case 2: result.connection = Connection::Cable; break;
        }
        state = data[7];
        percent = data[8];
        if (size >= 15) result.mousePid = (std::uint16_t)(data[13] | (data[14] << 8));
    } else if (profile == Profile::LegacyVT3Pro && data[0] == 0xBB) {
        // VT3 Pro firmware: BB B0 mode DPI-lo DPI-hi battery-state percentage.
        if (size < 7 || data[1] != 0xB0) return false;
        state = data[5];
        percent = data[6];
    } else {
        return false;
    }
    // 0 = invalid/transition. Some older firmware uses 7F instead of a level while charging.
    if (state != 1 && state != 2) return false;
    if (percent > 100 && !(profile == Profile::LegacyVT3Pro && state == 2 && percent == 0x7F)) return false;
    result.charging = state == 2;
    if (percent <= 100) result.percent = (int)percent;
    out = result;
    return true;
}

}  // namespace Rapoo

namespace ModConfig {
inline std::atomic<int> pollMs{60000}, warning{15}, fontSize{13}, gap{14};
inline std::atomic<bool> taskbar{true}, hideSleeping{false}, timeRemaining{true}, airpodsEnabled{false}, g435Enabled{false},
    sonyEnabled{false};
inline void* bleEvent = nullptr;
inline std::mutex ignoredMutex;
inline std::set<std::pair<USHORT, USHORT>> ignored;  // vendor and product ids, guarded by ignoredMutex
inline bool ReadTaskbarMode() { return wcscmp(WindhawkUtils::StringSetting::make(L"displayMode"), L"tray") != 0; }
inline void Load() {
    pollMs = std::clamp(Wh_GetIntSetting(L"pollSeconds"), 10, 600) * 1000;
    warning = std::clamp(Wh_GetIntSetting(L"warningPercent"), 0, 50);
    fontSize = std::clamp(Wh_GetIntSetting(L"fontSize"), 10, 24);
    gap = std::clamp(Wh_GetIntSetting(L"deviceGap"), 4, 40);
    hideSleeping = !!Wh_GetIntSetting(L"hideSleeping");
    timeRemaining = !!Wh_GetIntSetting(L"timeRemaining");
    airpodsEnabled = !!Wh_GetIntSetting(L"enableAirPods");
    g435Enabled = !!Wh_GetIntSetting(L"enableG435");
    sonyEnabled = !!Wh_GetIntSetting(L"enableSonyHeadphones");
    taskbar = ReadTaskbarMode();
    std::set<std::pair<USHORT, USHORT>> devices;
    for (int i = 0;; i++) {
        auto entry = WindhawkUtils::StringSetting::make(L"ignoredDevices[%d]", i);
        if (!*entry.get()) break;
        unsigned vid = 0, pid = 0;
        wchar_t extra;  // matched only when there are trailing characters
        if (swscanf(entry.get(), L" %x : %x %lc", &vid, &pid, &extra) == 2 && vid <= 0xFFFF && pid <= 0xFFFF)
            devices.insert({ (USHORT)vid, (USHORT)pid });
        else
            Wh_Log(L"Invalid device to exclude: %s", entry.get());
    }
    std::lock_guard<std::mutex> lock(ignoredMutex);
    ignored = std::move(devices);
}
inline bool IsIgnored(USHORT vid, USHORT pid) {
    std::lock_guard<std::mutex> lock(ignoredMutex);
    return ignored.count({ vid, pid }) != 0;
}
}
namespace ModHost {
extern std::atomic<bool> stopRequested;
extern std::atomic<HWND> window;
// Single-instance mutexes of the standalone apps: upstream BatteryHub and the Chinese adaptation.
inline const wchar_t* const kStandaloneMutexes[] = { L"Local\\WirelessBatteryTray", L"Local\\TaskbarWirelessBatteryTray" };
}

std::vector<HidColl> EnumHid() {
    std::vector<HidColl> out;
    GUID hidGuid;
    HidD_GetHidGuid(&hidGuid);
    HDEVINFO di = SetupDiGetClassDevsW(&hidGuid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (di == INVALID_HANDLE_VALUE) return out;
    SP_DEVICE_INTERFACE_DATA ifd{ sizeof(ifd) };
    for (DWORD i = 0; SetupDiEnumDeviceInterfaces(di, nullptr, &hidGuid, i, &ifd); i++) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailW(di, &ifd, nullptr, 0, &need, nullptr);
        if (!need) continue;
        std::vector<BYTE> buf(need);
        auto det = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buf.data());
        det->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
        if (!SetupDiGetDeviceInterfaceDetailW(di, &ifd, det, need, nullptr, nullptr)) continue;
        HANDLE h = CreateFileW(det->DevicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE && GetLastError() != ERROR_SHARING_VIOLATION) continue;
        HidColl c;
        c.path = det->DevicePath;
        std::wstring lower = c.path;
        for (auto& ch : lower) ch = towlower(ch);
        if (h != INVALID_HANDLE_VALUE) {
            HIDD_ATTRIBUTES a{ sizeof(a) };
            if (HidD_GetAttributes(h, &a)) { c.vid = a.VendorID; c.pid = a.ProductID; c.version = a.VersionNumber; }
            PHIDP_PREPARSED_DATA pp;
            if (HidD_GetPreparsedData(h, &pp)) { HidP_GetCaps(pp, &c.caps); HidD_FreePreparsedData(pp); }
            CloseHandle(h);
        } else {
            // Exclusive lock held by a vendor UWP app (e.g. Astro Command Center): recover VID/PID from path.
            size_t v = lower.find(L"vid_");
            size_t p = lower.find(L"pid_");
            if (v != std::wstring::npos) c.vid = (USHORT)wcstoul(lower.c_str() + v + 4, nullptr, 16);
            if (p != std::wstring::npos) c.pid = (USHORT)wcstoul(lower.c_str() + p + 4, nullptr, 16);
            if (!c.vid || !c.pid) continue;
        }
        size_t mi = lower.find(L"&mi_");
        if (mi != std::wstring::npos) c.iface = (int)wcstol(lower.c_str() + mi + 4, nullptr, 16);
        out.push_back(std::move(c));
    }
    SetupDiDestroyDeviceInfoList(di);
    return out;
}

// ---- HidDev -----------------------------------------------------------------------------------

bool HidDev::Open(const HidColl& c) {
    Close();
    c_ = c;
    h_ = CreateFileW(c.path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
                     FILE_FLAG_OVERLAPPED, nullptr);
    overlapped_ = true;
    return ok();
}

bool HidDev::OpenReadOnly(const HidColl& c) {
    Close();
    c_ = c;
    h_ = CreateFileW(c.path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    overlapped_ = true;
    return ok();
}

bool HidDev::OpenFeatureOnly(const HidColl& c) {
    Close();
    c_ = c;
    h_ = CreateFileW(c.path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    overlapped_ = false;
    return ok();
}

void HidDev::Close() {
    if (h_ != INVALID_HANDLE_VALUE) CloseHandle(h_);
    h_ = INVALID_HANDLE_VALUE;
}

bool HidDev::Write(const std::vector<BYTE>& data, int timeoutMs) {
    if (!ok() || !overlapped_ || !c_.outLen() || data.empty()) return false;
    std::vector<BYTE> buf(c_.outLen(), 0);
    memcpy(buf.data(), data.data(), std::min(buf.size(), data.size()));
    OVERLAPPED ov{};
    ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    DWORD n = 0;
    bool done = false;
    if (WriteFile(h_, buf.data(), (DWORD)buf.size(), nullptr, &ov) || GetLastError() == ERROR_IO_PENDING) {
        if (WaitForSingleObject(ov.hEvent, (DWORD)timeoutMs) == WAIT_OBJECT_0) {
            done = GetOverlappedResult(h_, &ov, &n, FALSE) != FALSE;
        } else {
            CancelIo(h_);
            done = GetOverlappedResult(h_, &ov, &n, TRUE) != FALSE;
        }
    }
    CloseHandle(ov.hEvent);
    return done;
}

int HidDev::Read(std::vector<BYTE>& buf, int timeoutMs) {
    if (!ok() || !overlapped_ || !c_.inLen()) return -1;
    std::vector<BYTE> tmp(c_.inLen(), 0);
    OVERLAPPED ov{};
    ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    DWORD got = 0;
    bool done = false, timedOut = false;
    if (ReadFile(h_, tmp.data(), (DWORD)tmp.size(), nullptr, &ov) || GetLastError() == ERROR_IO_PENDING) {
        if (timeoutMs > 0 && WaitForSingleObject(ov.hEvent, (DWORD)timeoutMs) == WAIT_OBJECT_0) {
            done = GetOverlappedResult(h_, &ov, &got, FALSE) != FALSE;
        } else {
            CancelIo(h_);
            done = GetOverlappedResult(h_, &ov, &got, TRUE) != FALSE;  // it may have completed meanwhile
            timedOut = true;
        }
    }
    CloseHandle(ov.hEvent);
    if (!done) return timedOut ? -1 : kReadError;
    if (got == 0) return -1;
    size_t off = tmp[0] == 0 ? 1 : 0;  // hidapi semantics: drop the "no report ID" byte
    buf.assign(tmp.begin() + off, tmp.begin() + got);
    return (int)buf.size();
}

int HidDev::SetOutputAndRead(const std::vector<BYTE>& data, std::vector<BYTE>& buf, int timeoutMs) {
    if (!ok() || !overlapped_ || !c_.inLen() || !c_.outLen() || data.empty()) return -1;
    std::vector<BYTE> out(c_.outLen(), 0);
    memcpy(out.data(), data.data(), std::min(out.size(), data.size()));
    std::vector<BYTE> tmp(c_.inLen(), 0);
    OVERLAPPED ov{};
    ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    DWORD got = 0;
    bool done = false;
    if (ReadFile(h_, tmp.data(), (DWORD)tmp.size(), nullptr, &ov) || GetLastError() == ERROR_IO_PENDING) {
        bool sent = HidD_SetOutputReport(h_, out.data(), (ULONG)out.size()) != FALSE;
        if (sent && timeoutMs > 0 && WaitForSingleObject(ov.hEvent, (DWORD)timeoutMs) == WAIT_OBJECT_0) {
            done = GetOverlappedResult(h_, &ov, &got, FALSE) != FALSE;
        } else {
            CancelIo(h_);
            done = GetOverlappedResult(h_, &ov, &got, TRUE) != FALSE && sent;
        }
    }
    CloseHandle(ov.hEvent);
    if (!done || got == 0) return -1;
    size_t off = tmp[0] == 0 ? 1 : 0;
    buf.assign(tmp.begin() + off, tmp.begin() + got);
    return (int)buf.size();
}

void HidDev::Flush() {
    if (ok()) HidD_FlushQueue(h_);
}

bool HidDev::SetFeature(const std::vector<BYTE>& data) {
    if (!ok() || !c_.featLen()) return false;
    std::vector<BYTE> buf(c_.featLen(), 0);
    memcpy(buf.data(), data.data(), std::min(buf.size(), data.size()));
    return HidD_SetFeature(h_, buf.data(), (ULONG)buf.size()) != FALSE;
}

bool HidDev::GetFeature(BYTE reportId, std::vector<BYTE>& out) {
    if (!ok() || !c_.featLen()) return false;
    out.assign(c_.featLen(), 0);
    out[0] = reportId;
    return HidD_GetFeature(h_, out.data(), (ULONG)out.size()) != FALSE;
}

bool HidDev::GetInputReport(BYTE reportId, std::vector<BYTE>& out) {
    if (!ok() || !c_.inLen()) return false;
    out.assign(c_.inLen(), 0);
    out[0] = reportId;
    return HidD_GetInputReport(h_, out.data(), (ULONG)out.size()) != FALSE;
}

bool HidDev::GetFeatureByte(BYTE reportId, BYTE& value) {
    if (!ok() || !overlapped_ || !reportId || c_.featLen() < 2) return false;
    BYTE report[] = { reportId, 0xFF };
    OVERLAPPED ov{};
    ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ov.hEvent) return false;
    DWORD received = 0;
    BOOL done = DeviceIoControl(h_, IOCTL_HID_GET_FEATURE, report, sizeof(report), report, sizeof(report), &received, &ov);
    if (!done && GetLastError() == ERROR_IO_PENDING) {
        if (WaitForSingleObject(ov.hEvent, 200) != WAIT_OBJECT_0) CancelIoEx(h_, &ov);
        done = GetOverlappedResult(h_, &ov, &received, TRUE);
    }
    CloseHandle(ov.hEvent);
    if (!done || received != sizeof(report) || report[0] != reportId) return false;
    value = report[1];
    return true;
}

// ---- helpers ----------------------------------------------------------------------------------

std::wstring HidProduct(const HidColl& c) {
    HANDLE h = CreateFileW(c.path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return L"";
    wchar_t name[128] = {};
    if (!HidD_GetProductString(h, name, sizeof(name) - sizeof(wchar_t))) name[0] = 0;
    CloseHandle(h);
    std::wstring s = name;
    while (!s.empty() && iswspace(s.back())) s.pop_back();
    return s;
}

std::wstring Hex4(USHORT v) {
    wchar_t b[8];
    swprintf(b, 8, L"%04X", v);
    return b;
}

int Clamp100(int v) { return v < 0 ? 0 : (v > 100 ? 100 : v); }

int MapTo100(int v, int lo, int hi) {
    if (hi <= lo) return Clamp100(v);
    return Clamp100((v - lo) * 100 / (hi - lo));
}

int Interpolate(int mv, const int* mvTable, const int* pctTable, int n) {
    if (mv >= mvTable[0]) return pctTable[0];
    for (int i = 1; i < n; i++) {
        if (mv >= mvTable[i]) {
            int span = mvTable[i - 1] - mvTable[i];
            return pctTable[i] + (pctTable[i - 1] - pctTable[i]) * (mv - mvTable[i]) / (span ? span : 1);
        }
    }
    return pctTable[n - 1];
}

DeviceKind GuessKind(const std::wstring& name) {
    std::wstring n = name;
    for (auto& ch : n) ch = towlower(ch);
    auto has = [&](const wchar_t* s) { return n.find(s) != std::wstring::npos; };
    if (has(L"mouse") || has(L"mice") || has(L"trackball")) return DeviceKind::Mouse;
    if (has(L"keyboard") || has(L"keys")) return DeviceKind::Keyboard;
    if (has(L"controller") || has(L"gamepad") || has(L"xbox") || has(L"dualsense") || has(L"dualshock") || has(L"joy-con"))
        return DeviceKind::Gamepad;
    if (has(L"head") || has(L"buds") || has(L"pods") || has(L"ear") || has(L"wh-") || has(L"wf-") || has(L"audio") ||
        has(L"speaker") || has(L"arctis") || has(L"cloud") || has(L"void") || has(L"virtuoso"))
        return DeviceKind::Headset;
    return DeviceKind::Other;
}

DeviceKind KindFromCollections(const std::vector<HidColl>& all, USHORT vid, USHORT pid) {
    bool mouse = false, pad = false, kbd = false;
    for (const auto& c : all) {
        if (c.vid != vid || c.pid != pid || c.page() != 0x01) continue;
        mouse |= c.usage() == 0x02;
        pad |= c.usage() == 0x04 || c.usage() == 0x05;
        kbd |= c.usage() == 0x06;
    }
    if (mouse) return DeviceKind::Mouse;
    if (pad) return DeviceKind::Gamepad;
    if (kbd) return DeviceKind::Keyboard;
    return DeviceKind::Other;
}

namespace wb_driver_airpods {
namespace {
using namespace winrt::Windows::Devices::Bluetooth::Advertisement;

struct Seen { airpods::Battery battery; ULONGLONG when = 0; INT16 rssi = -127; };
struct State {
    std::mutex mutex;
    std::map<UINT64, Seen> seen;
    HANDLE refresh = nullptr;
    bool pending = false;
    ULONGLONG signalled = 0;
};

void OnReceived(State& state, const BluetoothLEAdvertisementReceivedEventArgs& args) {
    const INT16 rssi = args.RawSignalStrengthInDBm();
    if (rssi < -85) return;
    for (const auto& item : args.Advertisement().GetManufacturerDataByCompanyId(0x004C)) {
        auto buffer = item.Data();
        airpods::Battery battery;
        if (buffer.Length() < 27 || !airpods::Decode(buffer.data(), buffer.Length(), battery)) continue;
        const UINT64 address = args.BluetoothAddress();
        const auto now = GetTickCount64();
        std::lock_guard<std::mutex> lock(state.mutex);
        for (auto it = state.seen.begin(); it != state.seen.end();)
            if (now - it->second.when > 120000) it = state.seen.erase(it); else ++it;
        if (state.seen.size() >= 32 && !state.seen.count(address)) continue;
        auto previous = state.seen.find(address);
        bool changed = previous == state.seen.end();
        if (!changed) {
            const auto& old = previous->second.battery;
            changed = old.model != battery.model || old.left != battery.left || old.right != battery.right ||
                old.box != battery.box || old.leftCharging != battery.leftCharging ||
                old.rightCharging != battery.rightCharging || old.boxCharging != battery.boxCharging ||
                now - previous->second.when > 30000;
        }
        state.seen[address] = {battery, now, rssi};
        state.pending = state.pending || changed;
        // One UI refresh at most every 3 seconds; no disk logs or raw packet retention.
        if (state.pending && state.refresh && now - state.signalled >= 3000) {
            SetEvent(state.refresh); state.signalled = now; state.pending = false;
        }
    }
}

struct Receiver {
    std::shared_ptr<State> state = std::make_shared<State>();
    BluetoothLEAdvertisementWatcher watcher{ nullptr };
    winrt::event_token token{};
    ULONGLONG attempted = 0;

    void stop() {
        if (!watcher) return;
        try {
            watcher.Stop();
            watcher.Received(token);
        } catch (...) {
        }
        watcher = nullptr;
    }
    void start() {
        if (watcher) {
            try {
                if (watcher.Status() == BluetoothLEAdvertisementWatcherStatus::Started) return;
            } catch (...) {
            }
            stop();
        }
        const auto now = GetTickCount64();
        if (attempted && now - attempted < 10000) return;
        attempted = now;
        try {
            watcher = BluetoothLEAdvertisementWatcher();
            watcher.ScanningMode(BluetoothLEScanningMode::Passive);
            // Matched by the Bluetooth service, so that other advertisements aren't delivered to this
            // process. The proximity message fills a whole legacy advertisement, so it always comes first.
            const uint8_t proximityPrefix[] = { 0x07, 0x19, 0x01 };
            winrt::Windows::Storage::Streams::DataWriter writer;
            writer.WriteBytes(proximityPrefix);
            watcher.AdvertisementFilter().Advertisement().ManufacturerData().Append(
                BluetoothLEManufacturerData(0x004C, writer.DetachBuffer()));
            token = watcher.Received([state = state](const auto&, const BluetoothLEAdvertisementReceivedEventArgs& args) {
                try {
                    OnReceived(*state, args);
                } catch (...) {
                }
            });
            watcher.Start();
        } catch (...) {
            stop();
        }
    }
};

Receiver& GetReceiver() { static auto* r = new Receiver; return *r; }

std::wstring Level(int pct, bool charging) {
    if (pct < 0) return L"Unknown";
    return L"~" + std::to_wstring(pct) + L"%" + (charging ? L" (charging)" : L"");
}

struct Paired { std::wstring name; bool connected = false; };

// Apple audio models paired with this PC, by advertisement model id. Their Bluetooth service nodes
// carry the model as the PID: "BTHENUM\{uuid}_VID&0001004C_PID&2014\..." (AirPods Pro 2).
std::map<uint16_t, Paired> PairedAppleModels() {
    static const DEVPROPKEY kIsConnected = { { 0x83DA6326, 0x97A6, 0x4088, { 0x94, 0x53, 0xA1, 0x92, 0x3F, 0x57, 0x3B, 0x29 } }, 15 };
    struct Node { std::wstring name; bool connected = false; uint16_t model = 0; };
    std::map<std::wstring, Node> byContainer;
    HDEVINFO di = SetupDiGetClassDevsW(nullptr, L"BTHENUM", nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT);
    if (di == INVALID_HANDLE_VALUE) return {};
    SP_DEVINFO_DATA dd{ sizeof(dd) };
    for (DWORD i = 0; SetupDiEnumDeviceInfo(di, i, &dd); i++) {
        wchar_t inst[512];
        if (!SetupDiGetDeviceInstanceIdW(di, &dd, inst, 512, nullptr)) continue;
        GUID container{};
        DEVPROPTYPE t;
        if (!SetupDiGetDevicePropertyW(di, &dd, &DEVPKEY_Device_ContainerId, &t, (PBYTE)&container, sizeof(container), nullptr, 0)) continue;
        wchar_t g[64];
        StringFromGUID2(container, g, 64);
        Node& n = byContainer[g];
        std::wstring id = inst;
        for (auto& ch : id) ch = towupper(ch);
        size_t v = id.find(L"_VID&0001004C_PID&");
        if (v != std::wstring::npos) {
            unsigned pid = wcstoul(id.c_str() + v + 18, nullptr, 16);
            n.model = (uint16_t)(((pid & 0xFF) << 8) | ((pid >> 8) & 0xFF));  // advertisement byte order
        }
        if (!wcsncmp(inst, L"BTHENUM\\DEV_", 12)) {
            wchar_t buf[256] = {};
            if (SetupDiGetDevicePropertyW(di, &dd, &DEVPKEY_Device_FriendlyName, &t, (PBYTE)buf, sizeof(buf) - sizeof(wchar_t), nullptr, 0) &&
                t == DEVPROP_TYPE_STRING)
                n.name = buf;
            DEVPROP_BOOLEAN conn = DEVPROP_FALSE;
            if (SetupDiGetDevicePropertyW(di, &dd, &kIsConnected, &t, (PBYTE)&conn, sizeof(conn), nullptr, 0) && t == DEVPROP_TYPE_BOOLEAN)
                n.connected = conn != DEVPROP_FALSE;
        }
    }
    SetupDiDestroyDeviceInfoList(di);
    std::map<uint16_t, Paired> out;
    for (const auto& [cid, n] : byContainer) {
        if (!n.model || !airpods::FindModel(n.model)) continue;
        auto it = out.find(n.model);
        if (it == out.end() || (n.connected && !it->second.connected)) out[n.model] = { n.name, n.connected };
    }
    return out;
}

std::map<uint16_t, Paired> g_paired;  // worker thread only, refreshed by every full poll
} // namespace

void SetAirPodsRefreshEvent(void* event) {
    auto s = GetReceiver().state;
    std::lock_guard<std::mutex> lock(s->mutex); s->refresh = (HANDLE)event;
}

// Receives only while a supported model is paired, since only paired models are shown.
void StartAirPods() {
    g_paired = PairedAppleModels();
    if (g_paired.empty()) GetReceiver().stop(); else GetReceiver().start();
}
void StopAirPods() {
    SetAirPodsRefreshEvent(nullptr);
    GetReceiver().stop();
}

void PollAirPods(PollContext& ctx) {
    if (g_paired.empty()) return;
    auto s = GetReceiver().state;
    std::lock_guard<std::mutex> lock(s->mutex);
    const auto now = GetTickCount64();
    // Rotating BLE addresses cannot prove ownership. Only models paired with this PC are used, with
    // the strongest recent broadcast of each, labelled as unverified (it can come from someone else's
    // AirPods of the same model). Broadcasts arrive every 1-2 s, so the strongest one heard in the last
    // 10 s wins, and an address that went quiet yields to a weaker active one; without any, the latest.
    constexpr ULONGLONG kActiveMs = 10000;
    std::map<uint16_t, Seen> strongest;
    for (const auto& [address, seen] : s->seen) {
        if (now - seen.when > 120000 || !g_paired.count(seen.battery.model)) continue;
        auto it = strongest.find(seen.battery.model);
        if (it == strongest.end()) {
            strongest[seen.battery.model] = seen;
            continue;
        }
        const Seen& best = it->second;
        const bool active = now - seen.when < kActiveMs, bestActive = now - best.when < kActiveMs;
        if ((active && !bestActive) ||
            (active && bestActive && (seen.rssi > best.rssi || (seen.rssi == best.rssi && seen.when > best.when))) ||
            (!active && !bestActive && seen.when > best.when))
            it->second = seen;
    }
    for (const auto& [model, seen] : strongest) {
        const auto& b = seen.battery;
        const Paired& paired = g_paired[model];
        DeviceStatus status;
        status.key = L"airpods-nearby:" + Hex4(model);
        status.name = paired.name.empty() ? airpods::ModelName(model) : paired.name;
        status.kind = DeviceKind::Headset;
        status.via = L"Apple BLE";
        bool onlyBox = false;
        if (b.single) {
            status.percent = b.left;
            status.charging = b.leftCharging;
            status.detailText = L"Nearby broadcast, ownership unverified";
        } else {
            // The lower discharging bud is the one in use; charging only when every bud with a reading is.
            int discharging = -1, charging = -1;
            for (auto [pct, chg] : { std::pair{ b.left, b.leftCharging }, std::pair{ b.right, b.rightCharging } }) {
                int& lowest = chg ? charging : discharging;
                if (pct >= 0 && (lowest < 0 || pct < lowest)) lowest = pct;
            }
            onlyBox = discharging < 0 && charging < 0;
            status.percent = discharging >= 0 ? discharging : charging >= 0 ? charging : b.box;
            status.charging = discharging < 0 && (charging >= 0 || b.boxCharging);
            status.detailText = L"Left: " + Level(b.left, b.leftCharging) + L"; right: " + Level(b.right, b.rightCharging) +
                L"; case: " + Level(b.box, b.boxCharging) + L"; nearby broadcast, ownership unverified";
        }
        status.levelText = (onlyBox ? L"Case ~" : L"~") + std::to_wstring(status.percent) + L"%";
        if (now - seen.when > 30000) {
            status.asleep = true; status.percent = -1;
            status.levelText.clear(); status.detailText += L"; last known";
        }
        ctx.out.push_back(status);
    }
}

void RefreshAirPods(std::vector<DeviceStatus>& devices) {
    devices.erase(std::remove_if(devices.begin(), devices.end(), [](const DeviceStatus& s) {
        return s.key.compare(0, 15, L"airpods-nearby:") == 0;
    }), devices.end());
    PollContext ctx;
    wb_driver_airpods::PollAirPods(ctx);
    devices.insert(devices.end(), ctx.out.begin(), ctx.out.end());
}

}

void PollAirPods(PollContext& ctx) { if (ModConfig::airpodsEnabled) wb_driver_airpods::PollAirPods(ctx); }

void StartAirPods() {
    if (ModConfig::airpodsEnabled) {
        wb_driver_airpods::SetAirPodsRefreshEvent(ModConfig::bleEvent); wb_driver_airpods::StartAirPods();
    } else { wb_driver_airpods::StopAirPods(); }
}
void StopAirPods() { wb_driver_airpods::StopAirPods(); }
void SetAirPodsRefreshEvent(void* e) { ModConfig::bleEvent = e; wb_driver_airpods::SetAirPodsRefreshEvent(e); }
void RefreshAirPods(std::vector<DeviceStatus>& v) {
    if (ModConfig::airpodsEnabled) wb_driver_airpods::RefreshAirPods(v);
    else {
        wb_driver_airpods::StopAirPods();
        v.erase(std::remove_if(v.begin(), v.end(), [](const DeviceStatus& d) { return d.key.rfind(L"airpods-nearby:", 0) == 0; }), v.end());
    }
}

namespace wb_driver_ajazz_aula_receivers {
// AJAZZ AJ200 / AJ200P receivers, the SONiX FEFC keyboard receiver and VGN Dragonfly Turbo mice. Untested here.

// AJAZZ AJ200 / AJ200P "NL AI" mice on their 2.4 GHz receivers (VID 363C, e.g. 363C:ED0A). Protocol as documented
// by OpenMouse mouse-protocol (AGPL-3.0, docs/ajazz-aj200p.md and src/ajazz/aj200p.ts; hardware-checked there on
// the ED1C receiver only). Vendor collection FFA0:0002, 128-byte input and output reports:
//   request  0B 13 00 ...                13 = read identity and battery
//   reply    0A|0B 13 LEN 00 <payload>   00 = ok; payload [13] charging, [14] level %, [16] 1 = wireless
void PollAjazzAj200p(PollContext& ctx) {
    constexpr USHORT kVid = 0x363C;
    const USHORT receivers[] = { 0xED00, 0xED05, 0xED08, 0xED0A, 0xED0C, 0xED1C, 0xED1E, 0xED26,
                                 0xFC08, 0xFC0A, 0xFC0C, 0xFC1C, 0xFC1E, 0xFC26 };
    for (USHORT pid : receivers) {
        if (ctx.IsClaimed(kVid, pid)) continue;
        auto colls = ctx.Find(kVid, pid, [](const HidColl& c) {
            return c.page() == 0xFFA0 && c.usage() == 0x0002 && c.inLen() == 128 && c.outLen() == 128;
        });
        if (colls.empty()) continue;
        DeviceStatus s;
        s.key = L"aj200p:" + Hex4(pid);
        s.name = HidProduct(*colls[0]);
        if (s.name.empty()) s.name = L"AJAZZ AJ200 mouse";
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 1800;
        s.connected = false;
        for (const HidColl* c : colls) {
            HidDev d;
            if (!d.Open(*c)) continue;
            if (AskHid(d, { 0x0B, 0x13, 0x00 }, 500, [&](const std::vector<BYTE>& r) {
                    if (r.size() < 21 || (r[0] != 0x0A && r[0] != 0x0B) || r[1] != 0x13 || r[2] < 18 || r[3] != 0) return false;
                    if (r[18] < 1 || r[18] > 100) return false;
                    s.percent = r[18];
                    s.charging = r[20] != 1 && r[17] == 1;
                    s.connected = true;
                    return true;
                }))
                break;
        }
        ctx.Add(s, kVid, pid);
    }
}

// AJAZZ AK820 MAX, AULA F87 Pro V2C and other keyboards on the SONiX 2.4 GHz receiver 0C45:FEFC. Protocol as
// documented by HaloBattery (MIT, providers/aula.py: recovered from AULA HUB and confirmed on an F87 Pro V2C on
// this receiver). Vendor collection FF80:0001, 33-byte reports (report ID 0 + 32 bytes):
//   request  AA 10 00 ...
//   reply    55 10 .. ... LL ...     LL (byte 25 of the 32) = level 1..100
// No charging state. A keyboard that is off or asleep does not answer; it is then not listed (the last level
// is kept, dimmed).
void PollSonixFefc(PollContext& ctx) {
    constexpr USHORT kVid = 0x0C45, kPid = 0xFEFC;
    if (ctx.IsClaimed(kVid, kPid)) return;
    auto colls = ctx.Find(kVid, kPid, [](const HidColl& c) {
        return c.page() == 0xFF80 && c.usage() == 0x0001 && c.inLen() == 33 && c.outLen() == 33;
    });
    for (const HidColl* c : colls) {
        HidDev d;
        if (!d.Open(*c)) continue;
        int level = -1;
        auto accept = [&](const std::vector<BYTE>& r) {
            if (r.size() <= 25 || r[0] != 0x55 || r[1] != 0x10 || r[25] < 1 || r[25] > 100) return false;
            level = r[25];
            return true;
        };
        if (!AskHid(d, { 0x00, 0xAA, 0x10 }, 750, accept) && !AskHid(d, { 0x00, 0xAA, 0x10 }, 750, accept)) continue;
        DeviceStatus s;
        s.key = L"aula-hub:fefc";
        std::wstring name = HidProduct(*c), lower = name;
        for (auto& ch : lower) ch = (wchar_t)towlower(ch);
        bool generic = name.empty() || lower.find(L"2.4g") != std::wstring::npos || lower.find(L"dongle") != std::wstring::npos ||
                       lower.find(L"receiver") != std::wstring::npos;
        s.name = generic ? L"Wireless keyboard" : name;
        s.kind = DeviceKind::Keyboard;
        s.via = L"2.4 GHz receiver";
        s.percent = level;
        s.graceSec = 1800;
        ctx.Add(s, kVid, kPid);
        return;
    }
}

// AULA F99 MAX on the 05AC:024F 2.4 GHz dongle, an id other keyboards' dongles share. Protocol from MyFinder
// (github.com/wushuai0802/myfinder-device-battery, issue #1158, captured on an F99 MAX: product string
// "F99 MAX Dongle", interface 3, firmware reports itself as 0C45:800A). Vendor collection FF60:0061, 33-byte
// reports (report ID 0 + 32 bytes), two exchanges:
//   request  00 AA 10 18 00 00 00 00 ...            reply 55 10 18 00 ... 45 0C 0A 80 ... LL CH ...
//   request  00 AA 10 18 18 00 00 01 ...            reply 55 10 18 18 18 00 00 01 ...
// LL = byte 25 of the 32-byte payload (1..100), CH = byte 26 (1 = charging). The identity bytes 45 0C 0A 80 tell
// this firmware apart from a SONiX reply. The second exchange carries no battery data but is part of the query.
// 2.4 GHz only, and only for the exact F99 MAX product string.
namespace {

bool QueryAulaF99Max(HidDev& d, int& level, bool& charging) {
    bool gotBattery = AskHid(d, HidFrame({ 0x00, 0xAA, 0x10, 0x18, 0x00, 0x00, 0x00, 0x00 }, 33), 750,
                            [&](const std::vector<BYTE>& r) {
                                if (r.size() != 32 || r[0] != 0x55 || r[1] != 0x10 || r[2] != 0x18 || r[3] != 0x00) return false;
                                if (r[12] != 0x45 || r[13] != 0x0C || r[14] != 0x0A || r[15] != 0x80) return false;
                                if (r[25] < 1 || r[25] > 100 || r[26] > 1) return false;
                                level = r[25];
                                charging = r[26] == 1;
                                return true;
                            });
    if (!gotBattery) return false;
    return AskHid(d, HidFrame({ 0x00, 0xAA, 0x10, 0x18, 0x18, 0x00, 0x00, 0x01 }, 33), 750,
                  [](const std::vector<BYTE>& r) {
                      return r.size() == 32 && r[0] == 0x55 && r[1] == 0x10 && r[2] == 0x18 && r[3] == 0x18 &&
                             r[4] == 0x00 && r[5] == 0x00 && r[6] == 0x01;
                  });
}

}  // namespace

void PollAulaF99Max(PollContext& ctx) {
    constexpr USHORT kVid = 0x05AC, kPid = 0x024F;
    if (ctx.IsClaimed(kVid, kPid)) return;
    auto colls = ctx.Find(kVid, kPid, [](const HidColl& c) {
        return c.iface == 3 && c.page() == 0xFF60 && c.usage() == 0x0061 && c.inLen() == 33 && c.outLen() == 33;
    });
    for (const HidColl* c : colls) {
        std::wstring product = HidProduct(*c), lower = product;
        for (auto& ch : lower) ch = (wchar_t)towlower(ch);
        if (lower != L"f99 max dongle") continue;
        HidDev d;
        if (!d.Open(*c)) continue;
        int level = -1;
        bool charging = false;
        // The keyboard only answers while it is awake on 2.4 GHz; the first request can go unanswered
        // while the link wakes up, so the whole two-frame exchange is retried once.
        if (!QueryAulaF99Max(d, level, charging) && !QueryAulaF99Max(d, level, charging)) continue;
        DeviceStatus s;
        s.key = L"aula-f99max:" + Hex4(kVid) + L":" + Hex4(kPid);
        s.name = L"AULA F99 MAX";
        s.kind = DeviceKind::Keyboard;
        s.via = L"2.4 GHz receiver";
        s.percent = level;
        s.charging = charging;
        s.graceSec = 1800;
        ctx.Add(s, kVid, kPid);
        return;
    }
}

// VGN Dragonfly Turbo mice on their 2.4 GHz receivers (VID 391D, VGN HUB's "kc2" family). Protocol from MyFinder
// (github.com/wushuai0802/myfinder-device-battery, engine/providers/vgn_kc2.py, from VGN HUB's driver), as ported in
// VGN HUB. Vendor collection FFC1:0001, numbered 64-byte reports:
//   request  B3 06 00 ...      device info (read only)
//   reply    B4 06 ... [20]    bits 0..6 = level %, 0 = asleep. No charging state.
void PollVgnTurbo(PollContext& ctx) {
    constexpr USHORT kVid = 0x391D;
    struct Mouse { USHORT pid; const wchar_t* name; };
    const Mouse mice[] = {
        { 0x1A20, L"VGN Dragonfly 3 Turbo" },        { 0x1A21, L"VGN Dragonfly 3 Turbo+" },
        { 0x1A22, L"VGN Dragonfly F1 V5 Turbo" },    { 0x1A23, L"VGN Dragonfly F1 V5 Turbo+" },
        { 0x1A35, L"VGN Dragonfly 3 MINI Turbo" },   { 0x1A36, L"VGN Dragonfly 3 MINI Turbo+" },
        { 0x1A3B, L"VGN Dragonfly F1 V5 Air Turbo" }, { 0x1A3C, L"VGN Dragonfly F1 V5 Air Turbo+" },
        { 0x1A3E, L"VGN Dragonfly 3 RT+" },
    };
    for (const Mouse& m : mice) {
        if (ctx.IsClaimed(kVid, m.pid)) continue;
        auto colls = ctx.Find(kVid, m.pid, [](const HidColl& c) {
            return c.page() == 0xFFC1 && c.usage() == 0x0001 && c.inLen() == 64 && c.outLen() == 64;
        });
        if (colls.empty()) continue;
        HidDev d;
        if (!d.Open(*colls[0])) continue;
        DeviceStatus s;
        s.key = L"vgn:" + Hex4(m.pid);
        s.name = m.name;
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 1800;
        s.connected = false;
        AskHid(d, { 0xB3, 0x06 }, 600, [&](const std::vector<BYTE>& r) {
            if (r.size() < 21 || r[0] != 0xB4 || r[1] != 0x06) return false;
            int level = r[20] & 0x7F;
            if (level < 1 || level > 100) return false;
            s.percent = level;
            s.connected = true;
            return true;
        });
        ctx.Add(s, kVid, m.pid);
    }
}

}

void PollAjazzAj200p(PollContext& ctx) { wb_driver_ajazz_aula_receivers::PollAjazzAj200p(ctx); }
void PollSonixFefc(PollContext& ctx) { wb_driver_ajazz_aula_receivers::PollSonixFefc(ctx); }
void PollVgnTurbo(PollContext& ctx) { wb_driver_ajazz_aula_receivers::PollVgnTurbo(ctx); }
void PollAulaF99Max(PollContext& ctx) { wb_driver_ajazz_aula_receivers::PollAulaF99Max(ctx); }
namespace wb_driver_akg {
// AKG N9 Hybrid on its USB-C dongle (0ECB:20D9, Harman vendor id).
// The dongle is an Airoha part and speaks Airoha's RACE protocol on the vendor collection FF13:0001
// (interface 3), wrapped the same way as the Audeze Maxwell:
//   request:  62-byte output report 06: [06][07][80][05 5A 03 00 D6 0C 00]
//             = RACE command (05 5A), length 3, id 0x0CD6 (battery), agent 00; byte 1 = the 7 RACE bytes
//   answer:   62-byte input report 07, fetched with GetInputReport: [07][valid length][80] followed by
//             RACE bytes; the rest of the report is left over from earlier answers. A RACE frame can be split
//             over several reports. The dongle acknowledges with 05 5B .. D6 0C, then replies
//             [05 5D 05 00 D6 0C][status 00][agent][percent].
//             With the headset off there is no battery reply (only notifications 2C80 / 2CB1).
// Checked on an AKG N9 Hybrid playing music on the dongle: 05 5D 05 00 D6 0C 00 00 32 = 50 %, the level the
// AKG Headphones app showed at the same time. The dongle also keeps sending other RACE notifications (ids
// 0901, 2C80, 2C82, 2CB1) that are not needed here.
// From a user who debugged it on real hardware:
//   * queued unsolicited reports 07 are drained (until byte 1 is 0) before the query, so they are not
//     taken for the answer;
//   * the valid bytes of each report are put back together, and the 5D reply only counts after its 5B ack;
//   * one retry, and a grace period so the reading survives multipoint / Bluetooth source switches;
//   * a frame whose length bytes do not match (e.g. 06 08 80 ...) locks the dongle until it is replugged,
//     so the request is built from its RACE bytes and checked before it is sent.
// Only this single read-only query is sent. No charging flag is known.
namespace {

constexpr USHORT kVid = 0x0ECB, kN9HybridDongle = 0x20D9;
constexpr USHORT kBatteryId = 0x0CD6;
constexpr int kReportLen = 62;

// Report 06 carrying one RACE frame: [06][RACE byte count][80][05 5A <len LE16> <payload>].
std::vector<BYTE> BuildRequest() {
    const BYTE payload[] = { (BYTE)kBatteryId, (BYTE)(kBatteryId >> 8), 0x00 };  // id, agent
    std::vector<BYTE> race = { 0x05, 0x5A, (BYTE)sizeof(payload), 0x00 };
    race.insert(race.end(), std::begin(payload), std::end(payload));
    std::vector<BYTE> req(kReportLen, 0);
    req[0] = 0x06;
    req[1] = (BYTE)race.size();
    req[2] = 0x80;
    std::copy(race.begin(), race.end(), req.begin() + 3);
    return req;
}

// True only for a report 06 whose wrapper count and RACE length agree with each other and the report size.
bool WellFormed(const std::vector<BYTE>& req) {
    if (req.size() != (size_t)kReportLen || req[0] != 0x06 || req[2] != 0x80) return false;
    size_t n = req[1];
    if (n < 4 || 3 + n > req.size() || req[3] != 0x05) return false;
    size_t raceLen = req[5] | (req[6] << 8);
    return raceLen + 4 == n;
}

// RACE frames put back together from the valid bytes of successive reports 07.
struct Stream {
    std::vector<BYTE> bytes;
    bool acked = false;
    int level = -1;

    void Add(const std::vector<BYTE>& r) {
        if (r.size() < 4 || r[0] != 0x07 || r[1] == 0) return;
        size_t end = (std::min)(r.size(), (size_t)3 + r[1]);
        bytes.insert(bytes.end(), r.begin() + 3, r.begin() + end);
        Parse();
    }

    void Parse() {
        for (;;) {
            if (bytes.empty()) return;
            if (bytes[0] != 0x05) { bytes.erase(bytes.begin()); continue; }  // resync on the next frame start
            if (bytes.size() < 4) return;
            size_t len = bytes[2] | (bytes[3] << 8);
            if (len > 256) { bytes.erase(bytes.begin()); continue; }  // not a frame header
            if (bytes.size() < 4 + len) return;                     // rest of the frame still to come
            BYTE type = bytes[1];
            USHORT id = len >= 2 ? (USHORT)(bytes[4] | (bytes[5] << 8)) : 0;
            if (id == kBatteryId && type == 0x5B) acked = true;
            if (id == kBatteryId && type == 0x5D && acked && len >= 5 && bytes[6] == 0x00 && bytes[8] <= 100)
                level = bytes[8];
            bytes.erase(bytes.begin(), bytes.begin() + 4 + len);
        }
    }
};

// Empties the queue of unsolicited reports 07 (valid length 0 = nothing left). Bounded.
void Drain(HidDev& d) {
    for (int i = 0; i < 32; i++) {
        std::vector<BYTE> r;
        if (!d.GetInputReport(0x07, r) || r.size() < 2 || r[1] == 0) return;
    }
}

int Exchange(HidDev& d, const std::vector<BYTE>& req) {
    Drain(d);
    if (!d.Write(req)) return -1;
    Stream s;
    ULONGLONG end = GetTickCount64() + 600;  // the reply shows up within ~100 ms while the headset is on
    while (GetTickCount64() < end) {
        Sleep(15);
        std::vector<BYTE> r;
        if (!d.GetInputReport(0x07, r)) continue;
        s.Add(r);
        if (s.level >= 0) return s.level;
    }
    return -1;
}

int ReadLevel(const HidColl& c) {
    const std::vector<BYTE> req = BuildRequest();
    if (!WellFormed(req) || c.outLen() != req.size()) return -1;  // never send a frame the dongle could choke on
    HidDev d;
    if (!d.Open(c)) return -1;
    for (int attempt = 0; attempt < 2; attempt++) {
        int level = Exchange(d, req);
        if (level >= 0) return level;
    }
    return -1;
}

}  // namespace

void PollAkg(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kN9HybridDongle)) return;
    for (const HidColl* c : ctx.Find(kVid, kN9HybridDongle, [](const HidColl& c) {
             return c.iface == 3 && c.page() == 0xFF13 && c.usage() == 0x0001 && c.inLen() == 62 && c.outLen() == 62;
         })) {
        int level = ReadLevel(*c);
        if (level < 0) continue;
        DeviceStatus s;
        s.key = L"akg:" + Hex4(kN9HybridDongle);
        s.name = L"AKG N9 Hybrid";
        s.kind = DeviceKind::Headset;
        s.via = L"USB dongle";
        s.percent = level;
        s.graceSec = 600;  // multipoint / Bluetooth source switches leave the dongle without answers for a while
        ctx.Add(s, kVid, kN9HybridDongle);
        break;
    }
}

}

void PollAkg(PollContext& ctx) { wb_driver_akg::PollAkg(ctx); }
namespace wb_driver_akko {
// Akko V9 Dash Pro (38EE:000C) and Akko Dash V9 Ultra (38EE:000F, "Akko 8K Receiver") over 2.4 GHz.
// Uses the same 64-byte vendor channel on usage page FF1C, usage 0092 as Evision / CHERRY / ATK devices
// (protocol originally from B1Chat/BatteryWatch, MIT; verified with both receivers):
//   frame:  [0] report ID 4, [1..2] checksum (LE) = sum(bytes[3..end]) & 0xFFFF, [3] type, [4..] payload
//   query:  type 0x1A, payload 03 00 00 55 (read-only status request)
//   reply:  [0] 4, [3] 0x1A, [8] battery percent (0..100), [9] non-zero while charging
namespace {

constexpr USHORT kVid = 0x38EE;
constexpr USHORT kPage = 0xFF1C;
constexpr USHORT kUsage = 0x0092;
constexpr size_t kLen = 64;
constexpr BYTE kReportId = 0x04;
constexpr BYTE kStatusType = 0x1A;

struct Model {
    USHORT pid;
    const wchar_t* name;
    const wchar_t* key;
};

constexpr Model kModels[] = {
    { 0x000C, L"Akko V9 Dash Pro", L"akko:38ee:000c" },
    { 0x000F, L"Akko Dash V9 Ultra", L"akko:38ee:000f" },
};

std::vector<BYTE> BuildQuery() {
    std::vector<BYTE> f(kLen, 0);
    f[0] = kReportId;
    f[3] = kStatusType;
    f[4] = 0x03;
    f[7] = 0x55;
    unsigned sum = 0;
    for (size_t i = 3; i < f.size(); ++i) sum += f[i];
    f[1] = (BYTE)(sum & 0xFF);
    f[2] = (BYTE)((sum >> 8) & 0xFF);
    return f;
}

bool IsStatusReply(const std::vector<BYTE>& r) {
    return r.size() >= 10 && r[0] == kReportId && r[3] == kStatusType && r[8] <= 100;
}

bool Query(const HidColl& c, std::vector<BYTE>& reply) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    const std::vector<BYTE> query = BuildQuery();
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!d.Write(query, 300)) return false;
        const ULONGLONG end = GetTickCount64() + 400;
        for (;;) {
            const LONGLONG left = (LONGLONG)end - (LONGLONG)GetTickCount64();
            if (left <= 0) break;
            std::vector<BYTE> r;
            if (d.Read(r, (int)left) < 0) break;
            if (IsStatusReply(r)) {
                reply = std::move(r);
                return true;
            }
        }
    }
    return false;
}

}  // namespace

void PollAkko(PollContext& ctx) {
    for (const Model& model : kModels) {
        if (ctx.IsClaimed(kVid, model.pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, model.pid, [](const HidColl& c) {
                 return c.page() == kPage && c.usage() == kUsage && c.inLen() == kLen && c.outLen() == kLen;
             })) {
            std::vector<BYTE> reply;
            if (!Query(*c, reply)) continue;

            DeviceStatus s;
            s.key = model.key;
            s.name = model.name;
            s.kind = DeviceKind::Mouse;
            s.via = L"2.4 GHz receiver";
            s.percent = reply[8];
            s.charging = reply[9] != 0;
            s.graceSec = 1800;
            ctx.Add(s, kVid, model.pid);
            break;
        }
    }
}

}

void PollAkko(PollContext& ctx) { wb_driver_akko::PollAkko(ctx); }
namespace wb_driver_akko_keyboard {
// Akko "2.4G Wireless Keyboard" receiver (25A7:2420, product string "2.4G Wireless Device") and the keyboards
// behind it, e.g. ROYALAXE R87, R100, Y98. It has no vendor collection: the battery is asked for through the
// keyboard collection of interface 0 (0001:0006), which has one unnumbered 64-byte feature report. Windows keeps
// keyboard collections for the system, so the handle is opened without read/write access.
//
// Two firmware families answer on this id, so two read-only exchanges are tried in turn:
//  1. Status query 83, for the "yc300" keyboard behind a ROYALAXE R87 (s0ng1v/Octans, GPL-3.0, engine/prototable.h;
//     reply layout from wushuai0802/myfinder-device-battery, engine/providers/akko_yzw.py). Untested.
//       SET_FEATURE [83][00 x6][7C][00 ...]                        7C = ~83
//       GET_FEATURE [00][level][charging][01][00][01]              keyboard linked
//                   all zeros                                      not linked, or the other family
//  2. The reads of Akko's web driver (web.akkogear.com, device type "DeviceYZW"; from battery-hub/battery-hub,
//     src/main/hid/drivers/table.js, MIT), confirmed on hardware by BatteryHub. No charging flag.
//       SET_FEATURE [FD][00 ...]   GET_FEATURE [AA][55][01]             a keyboard is on 2.4 GHz
//       SET_FEATURE [FB][00 ...]   GET_FEATURE [01][level][00][01]      awake
//                                              [01][level][01][01]      idle, last level
//                                              [00][level][01][00]      asleep or away, last level
namespace {

constexpr USHORT kVid = 0x25A7, kPid = 0x2420;
constexpr size_t kLen = 65;  // report id 0 + 64-byte payload

enum class Result { Answered, Silent, Failed };
enum class Answer { Level, Asleep, None };

struct Reading {
    int percent = -1;
    bool charging = false;
};

bool IsLevel(int v) { return v >= 1 && v <= 100; }

// Sets feature report 0 to `payload` and reads it back up to 4 times, 20 ms apart. Answered: a read was neither all
// zeros nor an echo of the request. Silent: every read was. Failed: the report could not be set or read.
Result Exchange(HidDev& d, const std::vector<BYTE>& payload, std::vector<BYTE>& reply) {
    std::vector<BYTE> req(kLen, 0);
    std::copy(payload.begin(), payload.end(), req.begin() + 1);
    if (!d.SetFeature(req)) return Result::Failed;
    for (int i = 0; i < 4; ++i) {
        Sleep(20);
        std::vector<BYTE> r;
        if (!d.GetFeature(0x00, r) || r.size() != kLen) return Result::Failed;
        reply.assign(r.begin() + 1, r.end());
        if (std::any_of(reply.begin(), reply.end(), [](BYTE b) { return b != 0; }) &&
            !std::equal(reply.begin(), reply.end(), req.begin() + 1))
            return Result::Answered;
    }
    return Result::Silent;
}

// Exchange 1. False when the keyboard doesn't answer it. An answer of another shape is Answer::None, and nothing
// more is sent to such a keyboard.
bool ReadStatus(HidDev& d, Reading& out, Answer& answer) {
    std::vector<BYTE> r;
    if (Exchange(d, { 0x83, 0, 0, 0, 0, 0, 0, 0x7C }, r) != Result::Answered) return false;
    answer = Answer::None;
    if (!IsLevel(r[1])) return true;
    if (r[3] == 0x01 && r[4] == 0x00 && r[5] == 0x01) {
        out.percent = r[1];
        out.charging = r[2] != 0;
        answer = Answer::Level;
    } else if (!r[0] && !r[3] && !r[4] && !r[5]) {
        answer = Answer::Asleep;
    }
    return true;
}

// Exchange 2. False when the receiver doesn't answer FD, in which case FB isn't sent.
bool ReadBattery(HidDev& d, Reading& out, Answer& answer) {
    std::vector<BYTE> r;
    if (Exchange(d, { 0xFD }, r) != Result::Answered || r[0] != 0xAA || r[1] != 0x55) return false;
    answer = Answer::None;
    const Result result = Exchange(d, { 0xFB }, r);
    if (result == Result::Silent) answer = Answer::Asleep;
    if (result != Result::Answered || r[0] > 1 || r[2] > 1 || r[3] > 1 || !IsLevel(r[1])) return true;
    out.percent = r[1];
    answer = r[0] == 1 && r[2] == 0 ? Answer::Level : Answer::Asleep;
    return true;
}

// Set once FD / FB gave a frame: 83 is left out until the receiver stops answering FD.
bool g_webDriverReads = false;

}  // namespace

void PollAkkoKeyboard(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kPid)) return;
    for (const HidColl* c : ctx.Find(kVid, kPid, [](const HidColl& c) {
             return c.iface == 0 && c.page() == 0x0001 && c.usage() == 0x0006 && c.featLen() == kLen;
         })) {
        HidDev d;
        if (!d.OpenFeatureOnly(*c)) continue;
        Reading reading;
        Answer answer = Answer::None;
        if (g_webDriverReads || !ReadStatus(d, reading, answer)) {
            g_webDriverReads = ReadBattery(d, reading, answer);
        }
        if (answer == Answer::None) break;

        DeviceStatus s;
        s.key = L"akko:25a7:2420";
        s.name = L"Akko wireless keyboard";
        s.kind = DeviceKind::Keyboard;
        s.via = L"2.4 GHz receiver";
        s.percent = reading.percent;
        s.charging = reading.charging;
        s.asleep = answer == Answer::Asleep;
        s.graceSec = 1800;
        ctx.Add(s, kVid, kPid);
        break;
    }
}

}

void PollAkkoKeyboard(PollContext& ctx) { wb_driver_akko_keyboard::PollAkkoKeyboard(ctx); }
namespace wb_driver_alienware {
// Alienware AW920H Tri-Mode Wireless Gaming Headset on its 2.4 GHz dongle (413C:A515).
// Protocol from Alienware Command Center: the packet log its AlienFX SubAgent writes and the
// GetRFBatteryStatus / IsChecksumOk methods of its AW920H plugin (HeadsetDevice.cs in
// AW920H_VID_413C_PID_A515.dll; it sends the same query once a minute). Checked on an AW920H:
//  * Collection: interface 5, usage page FF13:0001; output report 06 / input report 07, 62 bytes each.
//  * Request: HidD_SetOutputReport [06][C0][0A][00 ...].
//  * Reply, read with HidD_GetInputReport 07 every ~15 ms: [07][C0][0A][09][00][linked][percent]
//    [charging][critical][..][..][critical percent][charge mode][checksum]:
//    [13] = XOR of bytes 3..12, and Command Center also rejects a reply whose [6] is 0.
//    [7] = 1 while charging ([12] = 0 normal, 1 / 2 quick charge). [8] = 1 when the battery is
//    critical; the level is then taken from [11] instead of [6].
//    [07][00][80] means "no answer yet"; the dongle answers after 2-3 reads (30-100 ms) while the
//    headset is on, and keeps answering 00 80 while it is off.
//    Example: 07 C0 0A 09 00 01 5F 00 00 1C 10 5F 02 06 = 95%, not charging.
//  * About 1 query in 100 is dropped and never answered (measured: none of those answered within 3 s),
//    so the query is resent; Command Center likewise retries. A headset that still does not answer is
//    left out of the results so the tray keeps its last level for graceSec instead of flickering.
// The Alienware Pro Wireless Gaming Headset's dongle (413C:A529) has the same collection (interface 5,
// FF13:0001, 62-byte reports), so it gets the same query. That is inferred from the layout, not confirmed on
// one; a reply without the right header and checksum is ignored.
// In Bluetooth mode (413C:A514) Windows keeps the level itself, so PollBluetooth covers it.
namespace {
constexpr USHORT kVendor = 0x413C;
struct Dongle {
    USHORT pid;
    const wchar_t* name;
};
constexpr Dongle kDongles[] = {
    { 0xA515, L"Alienware AW920H" },
    { 0xA529, L"Alienware Pro Wireless Headset" },  // untested
};
constexpr BYTE kRequestId = 0x06, kReplyId = 0x07;
constexpr BYTE kBatteryCmd0 = 0xC0, kBatteryCmd1 = 0x0A;
constexpr int kAttempts = 3;
constexpr int kAttemptMs = 180;     // a normal reply takes 30-100 ms
constexpr int kTotalTimeoutMs = 600;

bool IsVendorCollection(const HidColl& c) {
    return c.iface == 5 && c.page() == 0xFF13 && c.usage() == 0x0001 && c.inLen() == 62 && c.outLen() == 62;
}

struct Battery {
    int percent = -1;  // -1: no valid reply (headset off or out of range)
    bool charging = false;
};

// Decodes a battery reply the way Command Center does; false when `r` is not a valid one.
bool DecodeBattery(const std::vector<BYTE>& r, Battery& b) {
    if (r.size() < 14 || r[0] != kReplyId || r[1] != kBatteryCmd0 || r[2] != kBatteryCmd1 || r[3] != 0x09) return false;
    BYTE x = 0;
    for (int i = 3; i <= 12; i++) x ^= r[i];
    if (x != r[13] || r[6] == 0) return false;
    int pct = r[8] == 1 ? r[11] : r[6];
    if (pct > 100) return false;
    b.percent = pct;
    b.charging = r[7] == 1;
    return true;
}

Battery QueryBattery(HidDev& d) {
    std::vector<BYTE> req(62, 0);
    req[0] = kRequestId;
    req[1] = kBatteryCmd0;
    req[2] = kBatteryCmd1;
    // Sends the output report the way Command Center does (HidD_SetOutputReport). The reply is
    // normally fetched over the control pipe below, but take it if it also arrives as an interrupt report.
    std::vector<BYTE> r;
    Battery b;
    ULONGLONG deadline = GetTickCount64() + kTotalTimeoutMs;
    for (int attempt = 0; attempt < kAttempts && GetTickCount64() < deadline; attempt++) {
        if (d.SetOutputAndRead(req, r, 20) > 0 && DecodeBattery(r, b)) return b;
        ULONGLONG attemptEnd = (std::min)(deadline, GetTickCount64() + kAttemptMs);
        do {
            Sleep(15);
            if (d.GetInputReport(kReplyId, r) && DecodeBattery(r, b)) return b;
        } while (GetTickCount64() < attemptEnd);
    }
    return Battery{};
}
}  // namespace

void PollAlienware(PollContext& ctx) {
    for (const Dongle& dongle : kDongles) {
        if (ctx.IsClaimed(kVendor, dongle.pid)) continue;
        for (const HidColl* c : ctx.Find(kVendor, dongle.pid, IsVendorCollection)) {
            HidDev d;
            if (!d.Open(*c)) continue;
            Battery b = QueryBattery(d);
            if (b.percent < 0) {
                // Headset off, out of range, or every query dropped: leave it out (the tray keeps the last
                // level for graceSec, then removes it) and keep the generic fallbacks off this dongle.
                ctx.Claim(kVendor, dongle.pid);
                break;
            }
            DeviceStatus s;
            s.key = L"alienware:" + Hex4(dongle.pid);
            s.name = dongle.name;
            s.kind = DeviceKind::Headset;
            s.via = L"2.4 GHz dongle";
            s.percent = b.percent;
            s.charging = b.charging;
            s.graceSec = 180;
            ctx.Add(s, kVendor, dongle.pid);
            break;
        }
    }
}

}

void PollAlienware(PollContext& ctx) { wb_driver_alienware::PollAlienware(ctx); }
namespace wb_driver_arbiter {
// Arbiter Studio Akitsu wireless mice on the shared DriverCore vendor id 373E:
//   * Akitsu (PAW3395):        0009 USB cable, 000A 8K receiver
//   * Akitsu 3950 (PAW3950):   0038 USB cable, 0039 8K receiver
//   * Akitsu Medium (PAW3950): 0066 USB cable, 0067 8K receiver (both verified on hardware)
// LAMZU mice share this vendor id (LAMZU driver), so only these product ids are queried.
// Protocol and model ids from Arbiter Web HUB (webapp.arbiterstudio.com/Config/env-models.json,
// "IsNewProtocol" getBatPer() in the DriverCore bundle; the LAMZU and WLMouse drivers send the same query):
//   Vendor collection FFFF:0000 (65-byte feature report 0):
//   SET_FEATURE [00][00][00][02][02][00][83][00 ...], wait ~100 ms, GET_FEATURE report 0 ->
//   [00][status][..][..][02][..][83][charging][percent] (or without the leading report id byte).
//   status A1 / A2 = answered, A0 = mouse asleep; charging 1 = on the cable; percent 0 on a receiver
//   means the mouse is switched off or not linked. Read-only: no settings or mode writes are sent.
namespace {

constexpr USHORT kVid = 0x373E;

// Cables come before receivers: when both the USB cable and the 8K receiver are plugged in, an
// answering cable claims its paired receiver so the mouse is listed once.
struct Model { USHORT pid; bool receiver; const wchar_t* name; USHORT receiverPid; };
const Model kModels[] = {
    { 0x0009, false, L"Arbiter Studio Akitsu", 0x000A },
    { 0x0038, false, L"Arbiter Studio Akitsu 3950", 0x0039 },
    { 0x0066, false, L"Arbiter Studio Akitsu Medium", 0x0067 },
    { 0x000A, true, L"Arbiter Studio Akitsu", 0 },
    { 0x0039, true, L"Arbiter Studio Akitsu 3950", 0 },
    { 0x0067, true, L"Arbiter Studio Akitsu Medium", 0 },
};

enum class Reply { Battery, Asleep, None };

Reply Decode(const std::vector<BYTE>& r, int& pct, bool& charging) {
    BYTE status = 0, chg = 0, level = 0;
    if (r.size() >= 9 && r[4] == 0x02 && r[6] == 0x83) {
        status = r[1];
        chg = r[7];
        level = r[8];
    } else if (r.size() >= 8 && r[3] == 0x02 && r[5] == 0x83) {
        status = r[0];
        chg = r[6];
        level = r[7];
    } else {
        return Reply::None;
    }
    if (status == 0xA0) return Reply::Asleep;
    if (status != 0xA1 && status != 0xA2) return Reply::None;
    if (level > 100) return Reply::None;
    pct = level;
    charging = chg == 0x01;
    return Reply::Battery;
}

Reply Query(HidDev& d, int& pct, bool& charging) {
    std::vector<BYTE> req(65, 0);  // [0] = report id 0
    req[3] = 0x02;
    req[4] = 0x02;
    req[6] = 0x83;
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!d.SetFeature(req)) return Reply::None;
        for (int read = 0; read < 3; ++read) {
            Sleep(read == 0 ? 100 : 60);
            std::vector<BYTE> r;
            if (!d.GetFeature(0x00, r)) return Reply::None;
            Reply rep = Decode(r, pct, charging);
            if (rep != Reply::None) return rep;
        }
    }
    return Reply::None;
}

}  // namespace

void PollArbiter(PollContext& ctx) {
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(kVid, m.pid)) continue;
        auto colls = ctx.Find(kVid, m.pid, [](const HidColl& c) { return c.page() == 0xFFFF && c.featLen() == 65; });
        if (colls.empty()) continue;
        std::stable_sort(colls.begin(), colls.end(), [](const HidColl* a, const HidColl* b) {
            return (a->usage() == 0) > (b->usage() == 0);
        });
        bool handled = false;
        for (const HidColl* c : colls) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            int pct = -1;
            bool charging = false;
            Reply rep = Query(d, pct, charging);
            if (rep == Reply::None) continue;
            DeviceStatus s;
            // Share one key between cable and receiver so plugging in the cable updates the existing
            // entry in place instead of leaving the receiver entry dimmed for graceSec.
            USHORT keyPid = m.receiverPid ? m.receiverPid : m.pid;
            s.key = L"arbiter:" + Hex4(kVid) + L":" + Hex4(keyPid);
            s.name = m.name;
            s.kind = DeviceKind::Mouse;
            s.via = m.receiver ? L"2.4 GHz receiver" : L"USB cable";
            if (m.receiver || !ctx.Find(kVid, m.receiverPid, [](const HidColl& col) {
                    return col.page() == 0xFFFF && col.featLen() == 65;
                }).empty()) {
                s.graceSec = 1800;
            }
            if (rep == Reply::Asleep) {
                s.asleep = true;
            } else {
                s.connected = pct > 0 || !m.receiver;  // 0 from a dongle = mouse off or out of range
                if (s.connected) s.percent = pct;
                s.charging = charging;
            }
            ctx.Add(s, kVid, m.pid);
            if (m.receiverPid) ctx.Claim(kVid, m.receiverPid);
            handled = true;
            break;
        }
        // Claim present Akitsu hardware even when silent so no later driver reports it under another
        // name, and so the app keeps the last reading across sleep via graceSec.
        if (!handled) ctx.Claim(kVid, m.pid);
    }
}

}

void PollArbiter(PollContext& ctx) { wb_driver_arbiter::PollArbiter(ctx); }
namespace wb_driver_areson {
// Redragon wireless mice on Areson/CompX 2.4 GHz receivers (vendor 25A7), e.g. M913 Impact Elite
// and M915RGB-WL. The battery is not pushed; it has to be asked for with a read-only "GetPower"
// command, so nothing is ever written to the mouse (no LED, DPI or configuration report):
//   request  SET_FEATURE on the FF02:0002 collection of interface 1, 17 bytes:
//            [08][04][00 ...][checksum]  checksum = 0x55 - sum(bytes 0..15)
//   reply    input report on the FF01:0000 collection of interface 1:
//            [09][04][00][..][..][..][level][charging][00 ...][checksum]
//            the whole frame sums to 0x55 (mod 256); level is 0..10 -> 0..100%
//            (the official software showed 80% for level 8); charging is any non-zero byte.
// Sources:
//  * https://github.com/Qehbr/m913-ctl (M913 Linux driver: 17-byte frames, 0x55 checksum)
//  * https://github.com/Doomguy-BFG9000/redragon-m913-battery-tray (M913 battery reader)
//  * BatteryHub's capture of the official Redragon software against an M915RGB-WL on the 25A7:FA07
//    receiver, which is what pinned down the two collections and the reply layout above.
// Only the FA07/FA08/FA99 product ids are handled: the FA7B/FA7C family reports the level on a
// different scale, and reporting it here would show a wrong percentage. FA99 is the Xtrfy M4 RGB
// Wireless (BatteryHub device request #2448, untested): its dump lists the same two collections,
// if1 FF02:0002 with a 17-byte feature report and if1 FF01:0000 with 17-byte input reports.
namespace {

// One GetPower exchange. percent is 0..100, or -1 when the mouse never answered.
// `flexible` also accepts the sibling Fantech reply layout (level 0..100 directly), used by some
// 25A7 receivers such as the Xtrfy M4 (FA99): the level is then at byte 5/6 instead of byte 6 in
// tens. Both variants answer the same read-only 08 04 request, so nothing new is sent to the mouse.
struct Power {
    int percent = -1;
    bool charging = false;
};

bool QueryPower(HidDev& cmd, HidDev& reply, Power& out, bool flexible) {
    std::vector<BYTE> req(17, 0);
    req[0] = 0x08;  // report id
    req[1] = 0x04;  // GetPower
    int sum = 0;
    for (int i = 0; i < 16; i++) sum += req[i];
    req[16] = (BYTE)(0x55 - sum);
    for (int attempt = 0; attempt < 2; attempt++) {
        if (attempt) Sleep(200);
        reply.Flush();  // a report queued before the request would be mistaken for the answer
        if (!cmd.SetFeature(req)) return false;  // receiver gone; retrying will not help
        std::vector<BYTE> r;
        if (reply.Read(r, 1800) < 17) continue;  // asleep or out of range
        unsigned total = 0;
        for (BYTE b : r) total += b;
        if ((total & 0xFF) == 0x55 && r[0] == 0x09 && r[1] == 0x04 && r[2] == 0x00 && r[6] <= 10) {
            out.percent = Clamp100(r[6] * 10);  // Areson: level in tens (0..10)
            out.charging = r[7] != 0;
            return true;
        }
        if (flexible) {
            // Fantech-style reply: the command byte can be at index 0 or 1, and the level is
            // a plain percentage. Accepted only for products we know need it (FA99).
            auto plausible = [&](size_t level, size_t charge) {
                if (r.size() <= charge) return false;
                int p = r[level], c = r[charge];
                if (p < 1 || p > 100 || c > 1) return false;
                out.percent = p;
                out.charging = c != 0;
                return true;
            };
            if (r[0] == 0x04 && plausible(5, 6)) return true;
            if (r[0] == 0x04 && plausible(4, 5)) return true;
            if (r[1] == 0x04 && plausible(6, 7)) return true;
        }
        continue;
    }
    return false;
}

// Appends the mouse behind one receiver. Returns false (claiming nothing) when it does not answer,
// so a sleeping mouse simply keeps its last reading instead of clearing it.
bool Probe(PollContext& ctx, const HidColl& cmdColl, const HidColl& replyColl, USHORT vid, USHORT pid) {
    HidDev cmd;
    if (!cmd.OpenFeatureOnly(cmdColl)) return false;  // zero access is enough for feature reports
    HidDev reply;
    if (!reply.Open(replyColl)) return false;
    Power p;
    if (!QueryPower(cmd, reply, p, pid == 0xFA99)) return false;

    DeviceStatus s;
    s.key = L"areson:" + Hex4(vid) + L":" + Hex4(pid);
    s.name = pid == 0xFA99 ? L"Xtrfy M4 RGB Wireless" : L"Redragon wireless mouse";
    s.kind = DeviceKind::Mouse;
    s.via = L"2.4 GHz receiver";
    s.percent = p.percent;
    s.charging = p.charging;
    s.graceSec = 1800;  // existing UI keeps the last reading, dimmed, while the mouse sleeps
    ctx.Add(s, vid, pid);
    return true;
}

}  // namespace

void PollAreson(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(0x25A7)) {
        if (pid != 0xFA07 && pid != 0xFA08 && pid != 0xFA99) continue;  // FA7B/FA7C report the level on another scale
        bool done = false;
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) {
                 return c.iface == 1 && c.page() == 0xFF02 && c.usage() == 0x0002 && c.featLen() >= 17;
             })) {
            for (const HidColl* i : ctx.Find(vid, pid, [](const HidColl& c) {
                     return c.iface == 1 && c.page() == 0xFF01 && c.usage() == 0x0000 && c.inLen() >= 17;
                 })) {
                if (Probe(ctx, *c, *i, vid, pid)) done = true;
                if (done) break;
            }
            if (done) break;
        }
    }
}

}

void PollAreson(PollContext& ctx) { wb_driver_areson::PollAreson(ctx); }
namespace wb_driver_astro {
// Logitech / ASTRO wireless headsets (A50 X, A50 Gen 5, A50 Gen 4, A50 Gen 3, A20 Gen 1/2).
//
// 1. ASTRO A50 X (046D:0B0B) and A50 Gen 5 (046D:0B1C):
//    Vendor HID collection on usage page FF32 / usage 0074 (interface 8), 64-byte reports, ID 02:
//      request: [02][0C][03][00][06][0C][00...]
//      reply:   [02][0C][len][00][06][handle][percent][...][charging]
//    (Protocol from Sapd/HeadsetControl logitech_astro_a50.hpp.)
//
// 2. ASTRO A50 Gen 4 ("Mimas"), A50 Gen 3 ("Europa") and A20 ("Aquarius"), VID 9886:
//    * Gen 4 base stations: 002C (PlayStation/PC), 002D / 002A (Xbox/PC)
//    * Gen 3 base stations: 0015, 0014, 0018, 001D, 0026
//    * A20 transmitters:    0037, 0038, 0039, 0043, 0044, 0045
//    Vendor HID collection on usage page FF32 or FF31, usage 0074 (interface 6), 64-byte reports,
//    report ID 02:
//      request: [02][cmd]
//      reply:   [02][status][len][payload...]   (status 02 = OK, 00 = accepted, 01 = error)
//    cmd 0x54 (headset status) -> payload[0]: bit 0 (0x01) = docked, bit 1 (0x02) = live 2.4 GHz link
//    cmd 0x7C (battery status) -> payload[0]: bit 7 (0x80) = charging, bits 0..6 = battery % (0..100)
//    (Protocol from tdryer/eh-fifty, nichtlegacy/AstroBar, Sapd/HeadsetControl logitech_astro_a50_gen4.hpp.)
//
//    A50 Gen 3 (9886:0015, base TXDP01) answers 0x54 but rejects 0x7C (status 01, "HID_E..." text).
//    Its battery is in the "current UI" read instead: request [02][72][01][01], reply data is four
//    [02][field][value][00] groups; the field-04 group (data[12..15]) holds battery % in bits 0..6 and
//    charging in bit 7. On Gen 4, 0x72 is a different read (the game/chat balance in eh-fifty), so it
//    is only used after 0x7C fails.
//    (Protocol from BenStein1/OpenAstroCC A50-PROTOCOL.md, tested on 9886:0015.)
//
//    Coexistence with Astro Command Center (Microsoft Store / UWP):
//    The UWP app opens FF32:0074 with FileAccessMode.ReadWrite, placing an exclusive kernel lock
//    (ShareMode = 0) on the collection while open. Open() then fails, so PollAstro keeps the headset
//    visible (with its last cached reading) and resumes live polling as soon as Astro Command Center
//    is closed.
namespace {

constexpr USHORT kVidAstro = 0x9886;
constexpr USHORT kVidLogitech = 0x046D;

struct LegacyModel { USHORT pid; const wchar_t* name; };
constexpr LegacyModel kLegacyModels[] = {
    // A50 Gen 4 (Mimas)
    { 0x002C, L"ASTRO A50 Gen 4" },
    { 0x002D, L"ASTRO A50 Gen 4" },
    { 0x002A, L"ASTRO A50 Gen 4" },
    // A50 Gen 3 (Europa)
    { 0x0015, L"ASTRO A50 Gen 3" },
    { 0x0014, L"ASTRO A50 Gen 3" },
    { 0x0018, L"ASTRO A50 Gen 3" },
    { 0x001D, L"ASTRO A50 Gen 3" },
    { 0x0026, L"ASTRO A50 Gen 3" },
    // A20 Wireless (Aquarius)
    { 0x0037, L"ASTRO A20 Wireless" },
    { 0x0038, L"ASTRO A20 Wireless" },
    { 0x0039, L"ASTRO A20 Wireless" },
    { 0x0043, L"ASTRO A20 Wireless" },
    { 0x0044, L"ASTRO A20 Wireless" },
    { 0x0045, L"ASTRO A20 Wireless" },
};

struct CachedState {
    int percent = -1;
    bool charging = false;
    bool docked = false;
};
std::map<USHORT, CachedState> g_cache;

// Gen 4 bases declare report ID 02, so the frame [02][cmd] is written as-is. Some Gen 3 base
// firmware (9886:0015, TXDP01) declares no report ID: Windows then rejects a buffer starting with
// 02, and the same frame has to be sent behind a 00 report-ID byte. Remember what works per PID.
enum class Framing { Unknown, ReportId02, NoReportId };
std::map<USHORT, Framing> g_framing;

enum class QResult { Ok, Error, NoReply, WriteFailed };

std::vector<BYTE> LegacyFrame(Framing f, BYTE cmd, const std::vector<BYTE>& payload = {}) {
    std::vector<BYTE> v;
    if (f == Framing::NoReportId) v.push_back(0x00);
    v.push_back(0x02);
    v.push_back(cmd);
    if (!payload.empty()) {
        v.push_back((BYTE)payload.size());
        v.insert(v.end(), payload.begin(), payload.end());
    }
    return v;
}

// reply: the whole frame starting at [02][status][len]...
QResult QueryOnce(HidDev& d, Framing f, BYTE cmd, const std::vector<BYTE>& payload, std::vector<BYTE>& reply) {
    d.Flush();
    if (!d.Write(LegacyFrame(f, cmd, payload))) return QResult::WriteFailed;
    ULONGLONG end = GetTickCount64() + 500;
    std::vector<BYTE> r;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (d.Read(r, left) < 4) break;
        if (r[0] != 0x02) continue;
        if (r[1] == 0x01) return QResult::Error;  // understood, but refused (unknown command / not linked)
        if (r[1] == 0x02) {
            reply = r;
            return QResult::Ok;
        }
    }
    return QResult::NoReply;
}

QResult QueryLegacy(HidDev& d, USHORT pid, BYTE cmd, const std::vector<BYTE>& payload, std::vector<BYTE>& reply) {
    Framing known = g_framing.count(pid) ? g_framing[pid] : Framing::Unknown;
    Framing order[2] = { Framing::ReportId02, Framing::NoReportId };
    if (known == Framing::NoReportId) std::swap(order[0], order[1]);
    QResult last = QResult::NoReply;
    for (Framing f : order) {
        last = QueryOnce(d, f, cmd, payload, reply);
        if (last == QResult::Ok || last == QResult::Error) {
            g_framing[pid] = f;
            return last;
        }
        if (known != Framing::Unknown) break;  // framing already proven: a miss is a real miss
    }
    return last;
}

QResult QueryLegacy(HidDev& d, USHORT pid, BYTE cmd, BYTE& value) {
    std::vector<BYTE> r;
    QResult res = QueryLegacy(d, pid, cmd, {}, r);
    if (res == QResult::Ok) value = r[3];
    return res;
}

// Gen 3 battery from the 0x72 "current UI" read: data[12..15] = [02][04][battery][00].
bool QueryGen3Battery(HidDev& d, USHORT pid, BYTE& value) {
    std::vector<BYTE> r;
    if (QueryLegacy(d, pid, 0x72, { 0x01 }, r) != QResult::Ok) return false;
    if ((r[2] & 0x3F) < 16 || r.size() < 3 + 16) return false;
    const BYTE* data = r.data() + 3;
    if (data[12] != 0x02 || data[13] != 0x04 || (data[14] & 0x7F) > 100) return false;
    value = data[14];
    return true;
}

bool PollLegacyCollection(const HidColl& c, const wchar_t* name, DeviceStatus& s) {
    s.key = L"astro:" + Hex4(c.pid);
    s.name = name;
    s.kind = DeviceKind::Headset;
    s.via = L"USB base station";
    s.graceSec = 1800;

    HidDev d;
    if (d.Open(c)) {
        // 0x54 (dock / link status) is optional: some Gen 3 firmware may not answer it.
        BYTE st = 0;
        bool haveStatus = QueryLegacy(d, c.pid, 0x54, st) == QResult::Ok;
        bool docked = haveStatus && (st & 0x01) != 0;
        if (haveStatus) {
            s.connected = docked || (st & 0x02) != 0;
            if (!s.connected) return true;
        }

        BYTE bat = 0;
        QResult rb = QueryLegacy(d, c.pid, 0x7C, bat);
        if (rb == QResult::Error && haveStatus && QueryGen3Battery(d, c.pid, bat)) rb = QResult::Ok;  // A50 Gen 3
        if (rb == QResult::Ok && (bat & 0x7F) <= 100) {
            int pct = bat & 0x7F;
            s.connected = true;
            s.percent = pct;
            s.charging = (bat & 0x80) != 0 || (docked && pct < 100);
            if (docked) s.detailText = L"docked";
            g_cache[c.pid] = { s.percent, s.charging, docked };
            return true;
        }
        if (rb == QResult::Error && !haveStatus) {  // base answered: headset off or out of range
            s.connected = false;
            return true;
        }
        return haveStatus;
    }

    // Exclusive lock held by Astro Command Center (UWP): keep the headset visible with cached reading.
    s.connected = true;
    auto it = g_cache.find(c.pid);
    if (it != g_cache.end() && it->second.percent >= 0) {
        s.percent = it->second.percent;
        s.charging = it->second.charging;
        s.detailText = it->second.docked ? L"docked, Astro Command Center" : L"Astro Command Center";
    } else {
        s.detailText = L"Astro Command Center";
    }
    return true;
}

bool IsLegacyVendorColl(const HidColl& c) {
    return (c.page() == 0xFF32 || c.page() == 0xFF31 || c.page() == 0xFF00) && c.inLen() >= 64 && c.outLen() >= 64;
}

}  // namespace

void PollAstro(PollContext& ctx) {
    // 1. ASTRO A50 X (046D:0B0B) and A50 Gen 5 (046D:0B1C)
    for (const auto& c : ctx.colls) {
        if (c.vid != kVidLogitech || (c.pid != 0x0B0B && c.pid != 0x0B1C) ||
            ctx.IsClaimed(c.vid, c.pid) || c.page() != 0xFF32 || c.usage() != 0x0074 ||
            c.inLen() != 64 || c.outLen() != 64) continue;
        HidDev d;
        if (!d.Open(c)) continue;
        d.Flush();
        // No payload: read battery only; never change audio or headset settings.
        std::vector<BYTE> request(64, 0);
        request[0] = 0x02;
        request[1] = 0x0C;
        request[2] = 3;
        request[4] = 0x06;
        request[5] = 0x0C;
        if (!d.Write(request)) continue;
        const auto deadline = GetTickCount64() + 1000;
        for (int attempt = 0; attempt < 8; ++attempt) {
            const auto now = GetTickCount64();
            if (now >= deadline) break;
            std::vector<BYTE> reply;
            int n = d.Read(reply, (int)(deadline - now));
            if (n < 0) break;
            // Ignore unsolicited volume/mix events and malformed or partial frames.
            if (n < 9 || reply.size() < 9 || reply[0] != 0x02 || reply[1] != 0x0C ||
                reply[2] < 6 || (size_t)reply[2] + 3 > reply.size() ||
                (int)reply[2] + 3 > n || reply[3] != 0 || reply[4] != 0x06 ||
                (reply[5] != 0 && reply[5] != 0x0C) || reply[6] > 100) continue;
            DeviceStatus s;
            s.key = ctx.StableKey(L"astro:" + Hex4(c.pid));
            s.name = c.pid == 0x0B0B ? L"ASTRO A50 X" : L"ASTRO A50 Gen 5";
            s.kind = DeviceKind::Headset;
            s.via = L"USB base station";
            s.percent = reply[6];
            s.charging = reply[8] != 0;
            ctx.Add(s, c.vid, c.pid);
            break;
        }
    }

    // 2. ASTRO A50 Gen 4 / Gen 3 and A20 Wireless (VID 9886)
    for (const LegacyModel& m : kLegacyModels) {
        if (ctx.IsClaimed(kVidAstro, m.pid)) continue;
        for (const HidColl* c : ctx.Find(kVidAstro, m.pid, [](const HidColl& c) {
                 bool validPage = IsLegacyVendorColl(c);
                 bool lockedVendorIf = c.page() == 0 && (c.iface == 6 || c.iface == -1);
                 return validPage || lockedVendorIf;
             })) {
            DeviceStatus s;
            if (PollLegacyCollection(*c, m.name, s)) {
                ctx.Add(s, kVidAstro, m.pid);
                break;
            }
        }
    }
}

}

void PollAstro(PollContext& ctx) { wb_driver_astro::PollAstro(ctx); }
namespace wb_driver_atk_bitmouse {
// ATK / VXE NearLink mice on the "NK mouse NANO dongle" 373B:1216 (VXE R1 NK and siblings). This dongle
// has no 17-byte report 08 collection for the Kysona protocol; it speaks ATK's BITMOUSE protocol on
// vendor collection FF05:0001 instead.
//   Output report 08, 64 bytes: [08][checksum][72][02][00][01][cmd][01][00 ...],
//   checksum = sum(bytes 2..63) & 0xFF; target 01 = the mouse behind the dongle.
//   cmd 07 = battery level, cmd 0F = charging flag.
//   Reply on the same collection: [08][72][status][seq][00][cmd][01][value]...; status FF = error.
//   No reply = the mouse is asleep or switched off (moving it brings the reading back).
// From github.com/HeyOkay/HaloBattery PR #350 (providers/atk_bitmouse.py; verified by a VXE R1 owner on
// Windows: the level matches ATK's app, charging follows the cable) and github.com/qwr79/mouse-battery.
//
// ATK Zero uses the same 64-byte framing on FF05:0001, with target 00 for the 1154 cable or 01 for
// the 124F / 1155 8K receivers. Only status 00 is fresh. Command 07 reads the level on either link,
// and command 08 reports charging (02) on the cable. The receivers only relay the battery query.
// Reference: github.com/Fan4Metal/mouse_tray/blob/master/mouse_tray/drivers/chipset/nordic54.py
//
// ATK "8K Nano Dongle" 373B:1178 (NK mouse 8K NANO dongle) is a Holtek receiver with a different protocol on
// vendor collection FF10:0001 (65-byte input/output, 9-byte feature report, no report ids):
//   Feature report 00, 8 bytes: [82][00 x7] (GetConfigData).
//   Reply as an input report: [82][rate][dpi stage][light mode][brightness][speed][color][reserved]
//   [battery][link]...; battery bit 7 = charging, bits 0..6 = percent; link 0 = no mouse paired/awake.
// From ATK HUB (v3-hub.atkgear.com 3.2.33, static/AtkRadioGroup-*.js): the Holtek mouse controller lists
// productId 4472 (0x1178), usagePage 0xFF10 usage 1, "ATK 8K Nano Dongle", and reads battery and link state
// with GetConfigData (0x82) sent as feature report 0, the reply matched on its first byte.

namespace {

const USHORT kVid = 0x373B;
const USHORT kNanoDongle = 0x1216;
const USHORT kR1SePlusDongle = 0x133F;  // VXE R1 SE Plus on its 1K receiver
const USHORT kNkCable = 0x124C;  // VXE R1 NK on its USB-C cable (PR #100)
const USHORT kNano8kDongle = 0x1178;
const USHORT kZeroCable = 0x1154;

enum class BitmouseLink { NearLink, ZeroCable, ZeroReceiver };

// Sends command `cmd` and returns its one-byte payload, or -1 when there is no valid reply.
int Query(HidDev& d, BYTE cmd, BitmouseLink link = BitmouseLink::NearLink) {
    const bool zero = link != BitmouseLink::NearLink;
    std::vector<BYTE> req(64, 0);
    req[0] = 0x08;
    req[2] = 0x72;
    req[3] = 0x02;  // request length
    req[5] = link == BitmouseLink::ZeroCable ? 0x00 : 0x01;
    req[6] = cmd;
    req[7] = 0x01;  // expected reply length
    unsigned sum = 0;
    for (size_t i = 2; i < req.size(); i++) sum += req[i];
    req[1] = zero ? 0x7D : (BYTE)(sum & 0xFF);
    d.Flush();
    ULONGLONG end = GetTickCount64() + 500;
    if (!d.Write(req)) return -1;
    if (!zero) end = GetTickCount64() + 700;  // retain the NearLink reply window
    std::vector<BYTE> r;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0) return -1;
        if (d.Read(r, left) < 0) return -1;
        if (r.size() < 8 || r[0] != 0x08 || r[1] != 0x72) continue;
        if (r[5] != cmd || (zero && r[6] != 0x01)) continue;  // a reply to another request
        if (zero ? r[2] != 0x00 : r[2] == 0xFF) return -1;
        return r[7];
    }
}

void PollZero(PollContext& ctx) {
    bool reported = false;
    // Prefer the cable for a fresh reading while charging and use the same battery history on either link.
    for (USHORT pid : { kZeroCable, (USHORT)0x124F, (USHORT)0x1155 }) {
        if (ctx.IsClaimed(kVid, pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, pid, [](const HidColl& c) {
                 return c.page() == 0xFF05 && c.usage() == 0x0001 && c.outLen() == 64 && c.inLen() == 64;
             })) {
            ctx.Claim(kVid, pid);  // keep later drivers off this collection, even when asleep
            if (reported) break;
            HidDev d;
            if (!d.Open(*c)) continue;

            const bool wired = pid == kZeroCable;
            const BitmouseLink link = wired ? BitmouseLink::ZeroCable : BitmouseLink::ZeroReceiver;
            const int level = Query(d, 0x07, link);
            if (level < 0 || level > 100) continue;

            DeviceStatus s;
            s.key = L"atkzero:" + Hex4(kZeroCable);
            s.name = L"ATK Zero";
            s.kind = DeviceKind::Mouse;
            s.via = wired ? L"USB cable" : L"2.4 GHz receiver";
            s.graceSec = 1800;
            s.percent = level;
            s.charging = wired && Query(d, 0x08, link) == 0x02;
            ctx.Add(s, kVid, pid);
            reported = true;
            break;
        }
    }
}

// 8K Nano dongle: GetConfigData (0x82) as feature report 0; the reply arrives as an input report
// starting with 0x82. Returns false when nothing valid came back.
bool QueryNano8kConfig(HidDev& d, std::vector<BYTE>& r) {
    d.Flush();
    if (!d.SetFeature({0x00, 0x82})) return false;
    ULONGLONG end = GetTickCount64() + 700;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0) return false;
        if (d.Read(r, left) < 10) return false;
        if (r[0] == 0x82) return true;  // other input reports (e.g. 0x12 DPI / rate notifications) are skipped
    }
}

void PollNano8k(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kNano8kDongle)) return;
    for (const HidColl* c : ctx.Find(kVid, kNano8kDongle, [](const HidColl& c) {
             return c.page() == 0xFF10 && c.usage() == 0x0001 && c.featLen() >= 9 && c.inLen() >= 11;
         })) {
        HidDev d;
        if (!d.Open(*c)) continue;
        std::vector<BYTE> r;
        if (!QueryNano8kConfig(d, r)) continue;
        // The dongle speaks this protocol: keep later drivers from probing it with other frames.
        if (r[9] == 0) {
            ctx.Claim(kVid, kNano8kDongle);  // no mouse linked (off or asleep)
            return;
        }
        int level = r[8] & 0x7F;
        if (level < 1 || level > 100) {
            ctx.Claim(kVid, kNano8kDongle);
            return;
        }
        DeviceStatus s;
        s.key = L"atknano8k:" + Hex4(kNano8kDongle);
        s.name = L"ATK 8K Nano mouse";  // the dongle is shared by several ATK / VXE models
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 1800;
        s.percent = level;
        s.charging = (r[8] & 0x80) != 0;
        ctx.Add(s, kVid, kNano8kDongle);
        return;
    }
}

}  // namespace

void PollAtkBitmouse(PollContext& ctx) {
    PollZero(ctx);
    PollNano8k(ctx);
    // The VXE R1 NK on its USB-C cable (373B:124C, PR #100) answers the same NearLink frames, target 01, on
    // the same FF05:0001 collection. The cable is tried first so an idle dongle cannot hand back a stale
    // reading while the mouse is wired; both report under the dongle's key, so charging is one entry.
    for (USHORT pid : { kNkCable, kNanoDongle, kR1SePlusDongle }) {
        if (ctx.IsClaimed(kVid, pid)) continue;
        const bool wired = pid == kNkCable;
        bool added = false;
        for (const HidColl* c : ctx.Find(kVid, pid, [](const HidColl& c) {
                 return c.page() == 0xFF05 && c.usage() == 0x0001 && c.outLen() >= 64 && c.inLen() >= 8;
             })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            int level = Query(d, 0x07);
            if (level < 1 || level > 100) continue;  // asleep / off, or no valid reading
            DeviceStatus s;
            s.key = L"atknk:" + Hex4(wired ? kNanoDongle : pid);
            std::wstring product = wired ? HidProduct(*c) : L"";
            if (pid == kR1SePlusDongle) product = L"VXE R1 SE Plus";
            s.name = product.empty() ? L"ATK / VXE NK mouse" : product;  // the dongle is shared by several models
            s.kind = DeviceKind::Mouse;
            s.via = wired ? L"USB cable" : L"2.4 GHz receiver";
            s.graceSec = 1800;  // the dongle stops answering while the mouse sleeps: keep the last value
            s.percent = level;
            s.charging = wired || Query(d, 0x0F) == 1;
            ctx.Add(s, kVid, pid);
            added = true;
            break;
        }
        if (added && wired) ctx.Claim(kVid, kNanoDongle);  // the mouse is listed once, from its cable
    }
}

}

void PollAtkBitmouse(PollContext& ctx) { wb_driver_atk_bitmouse::PollAtkBitmouse(ctx); }
namespace wb_driver_atk_keyboard {
// Evision keyboards on the shared 2.4 GHz receiver (320F:5088) or USB cable (320F:5055): ATK V75X and the
// VGN / VXE keyboards that VGN HUB drives the same way.
// ATK V75X: ported from HaloBattery (github.com/HeyOkay/HaloBattery, providers/atk_keyboard.py, MIT; confirmed
// there by its author on both), from ATK HUB 3.2.29's Evision keyboard driver (keyboard-info.util-*.js).
// VGN / VXE: VGN HUB (drive.vgnlab.com.cn, assets/index-*.js) lists these product names on 320F:5088 / 5055,
// FF1C:0092, report 4, type "weisheng"; its getElectricQuantity() sends [04][00 00][1A][06] and reads the
// level from the same byte, and it checks that the reply echoes the first bytes of the request. myfinder-device-
// battery (engine/upstream-protocols.md, "VGN 2.4G keyboard receiver") read 93% this way on a VGN receiver
// (VGN HUB showed 94%) and saw the reply arrive about 1 s after the request, so up to 2.5 s is waited.
//   Output report 04 on FF1C:0092, 31 payload bytes: [04][seq lo][seq hi][1A][00, or 06 for VGN][00 ...]
//   Input report 04: [04][seq lo][seq hi][1A][..][00 00][..][percent][state: 0 on battery, 1/2 charging]
// These ids are shared by many Evision keyboards, so the product name is checked as well, and the keyboard is
// named after it (the receiver's name without "2.4G Dongle").
// The receiver is also sold under the generic name "Wireless Gaming Keyboard" (Feker Alice80 and others); the same
// request and reply were confirmed on a Feker Alice80 on that receiver (seq echoed, command 1A, level at byte 8),
// and its backlight still timed out while it was asked every minute. Such keyboards are shown under that name.
// HaloBattery only asks over the receiver while the keyboard is being typed on, so a sleeping keyboard is
// not woken. This app does not watch keyboard input, so it asks at most every 10 minutes over the receiver
// instead (every poll on the cable, which powers the keyboard anyway).
// The ATK Z87 receiver (373B:1012, "ATK Z87 Dongle") answers the same request without the VGN byte; a reply
// with FF in place of 1A means the keyboard is asleep.
// The AJAZZ AK992 receiver (320F:50C3, interface 1) answers it the same way: ported from BatteryHub's
// ajazz_ak992, where it was verified on this receiver. Its product string is the generic "2.4G Receiver", so the
// keyboard is only listed once it has answered since the receiver was plugged in.

namespace {

constexpr USHORT kVid = 0x320F, kReceiver = 0x5088, kCable = 0x5055;
constexpr ULONGLONG kReceiverIntervalMs = 10 * 60 * 1000;

struct Model {
    const wchar_t* product;  // product string of the receiver or the cable
    bool vgn;                // asked the way VGN HUB asks
};
const Model kModels[] = {
    { L"ATK V75X 2.4G Dongle", false },     { L"ATK V75X", false },
    { L"VGN S99 2.4G Dongle", true },       { L"VGN S99", true },
    { L"VGN V98pro V2 2.4G Dongle", true }, { L"VGN V98pro V2", true },
    { L"VGN V98 PRO 2.4G Dongle", true },   { L"VGN V98pro", true },
    { L"VGN N75 PRO 2.4G Dongle", true },   { L"VGN N75 PRO", true },
    { L"VGN VXE75 V2 2.4G Dongle", true },  { L"VGN VXE75 V2", true },
    { L"VGN VXE75 2.4G Dongle", true },     { L"VGN VXE75", true },
    { L"VXE V87 2.4G Dongle", true },       { L"VXE V87", true },
    { L"VXE V87 RGB", true },
    { L"Wireless Gaming Keyboard", false },  // generic receiver name (Feker Alice80 and others)
    // Wobkey Rainy 75, first hardware: the same Evision controller under Wobkey's name, on the
    // cable id (320F:5055) rather than the 36B0 ids of the Rainy75 V2. It answered
    // 0x1A with the level in r[8] on hardware while plugged in.
    { L"Rainy 75", false },
};

const Model* FindModel(std::wstring& name) {
    while (!name.empty() && name.back() == L' ') name.pop_back();
    for (const Model& m : kModels)
        if (_wcsicmp(name.c_str(), m.product) == 0) return &m;
    return nullptr;
}

std::wstring KeyboardName(const std::wstring& product) {
    const size_t n = wcslen(L" 2.4G Dongle");
    if (product.size() > n && _wcsicmp(product.c_str() + product.size() - n, L" 2.4G Dongle") == 0)
        return product.substr(0, product.size() - n);
    return product;
}

bool ReadBattery(const HidColl& c, bool vgn, int& percent, bool& charging) {
    static USHORT seq = 0;
    seq = (USHORT)(seq % 0xFFFF + 1);
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    std::vector<BYTE> req(32, 0);
    req[0] = 0x04;
    req[1] = (BYTE)(seq & 0xFF);
    req[2] = (BYTE)(seq >> 8);
    req[3] = 0x1A;
    req[4] = vgn ? 0x06 : 0x00;
    if (!d.Write(req)) return false;
    ULONGLONG end = GetTickCount64() + 2500;
    std::vector<BYTE> r;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int n = d.Read(r, 100);
        if (n == HidDev::kReadError) return false;
        if (n < 10 || r[0] != 0x04 || r[1] != (BYTE)(seq & 0xFF) || r[2] != (BYTE)(seq >> 8) || r[3] != 0x1A || r[5] || r[6])
            continue;
        if (r[8] > 100 || r[9] > 2) return false;
        percent = r[8];
        charging = r[9] == 1 || r[9] == 2;
        return true;
    }
    return false;
}

constexpr USHORT kZ87Vid = 0x373B, kZ87Receiver = 0x1012;
// `echoes`: the reply repeats the request id, and its byte 9 is the charging state.
bool ReadReceiverBattery(const HidColl& c, bool echoes, USHORT& seq, int& percent, bool& charging) {
    seq = (USHORT)(seq % 0xFFFF + 1);
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    std::vector<BYTE> req(32, 0);  // HidDev pads to the output report length (64 on these receivers).
    req[0] = 0x04;
    req[1] = (BYTE)(seq & 0xFF);
    req[2] = (BYTE)(seq >> 8);
    req[3] = 0x1A;
    ULONGLONG end = GetTickCount64() + 1000;
    if (!d.Write(req)) return false;
    std::vector<BYTE> r;
    for (;;) {
        ULONGLONG now = GetTickCount64();
        if (now >= end) return false;
        int n = d.Read(r, (int)(end - now));
        if (n < 0) return false;
        if (n < 4 || r[0] != 0x04 || (echoes && (r[1] != req[1] || r[2] != req[2]))) continue;
        if (c.vid == kZ87Vid && r[3] == 0xFF) return false;  // sleeping keyboard
        if (n < 10 || r[3] != 0x1A || r[5] || r[6]) continue;
        if (r[8] > 100 || (echoes && r[9] > 2)) return false;
        percent = r[8];
        charging = echoes && r[9] != 0;
        return true;
    }
}

// Receivers of a single keyboard model, asked without the VGN byte.
struct ReceiverKeyboard {
    USHORT vid, pid;
    int iface;               // -1: any interface
    const wchar_t* product;  // product string of the receiver, null when it doesn't identify the keyboard
    const wchar_t* key;
    const wchar_t* name;
    bool echoes = true;  // see ReadReceiverBattery
};
const ReceiverKeyboard kReceiverKeyboards[] = {
    { kZ87Vid, kZ87Receiver, -1, L"ATK Z87 Dongle", L"atk_keyboard:1012", L"ATK Z87" },
    { kZ87Vid, 0x305F, -1, L"ATK V100 2.4G Dongle", L"atk_keyboard:305F", L"ATK V100" },
    { 0x320F, 0x50C3, 1, nullptr, L"ajazz-ak992:320F:50C3", L"AJAZZ AK992" },
    // Read by an owner: 04 00 00 1A 00 00 00 01 3A 01 = 58% (BatteryHub issue #4854).
    { 0x320F, 0x5048, -1, nullptr, L"iqunix:320F:5048", L"IQUNIX keyboard", false },
};

// Each receiver keeps its own cache, separate from the VGN / VXE / Feker / V75X path.
void PollReceiverKeyboards(PollContext& ctx) {
    struct Cache {
        USHORT sequence = 0;
        ULONGLONG nextAsk = 0;
        int percent = -1;
        bool charging = false;
        bool answered = false;
    };
    static Cache caches[std::size(kReceiverKeyboards)];
    for (size_t i = 0; i < std::size(kReceiverKeyboards); i++) {
        const ReceiverKeyboard& kb = kReceiverKeyboards[i];
        Cache& cache = caches[i];
        if (ctx.IsClaimed(kb.vid, kb.pid)) continue;
        const HidColl* found = nullptr;
        for (const HidColl* c : ctx.Find(kb.vid, kb.pid, [&](const HidColl& c) {
                 return (kb.iface < 0 || c.iface == kb.iface) && c.page() == 0xFF1C && c.usage() == 0x0092 &&
                        c.inLen() == 64 && c.outLen() == 64;
             })) {
            if (kb.product) {
                std::wstring name = HidProduct(*c);
                while (!name.empty() && name.back() == L' ') name.pop_back();
                if (_wcsicmp(name.c_str(), kb.product) != 0) continue;
            }
            found = c;
            break;
        }
        if (!found) {
            cache = {};  // Reconnects should not inherit an old receiver reading.
            continue;
        }
        ULONGLONG now = GetTickCount64();
        if (now >= cache.nextAsk) {
            cache.nextAsk = now + kReceiverIntervalMs;
            if (ReadReceiverBattery(*found, kb.echoes, cache.sequence, cache.percent, cache.charging)) {
                cache.answered = true;
            } else {
                cache.percent = -1;
                cache.charging = false;
            }
        }
        if (!kb.product && !cache.answered) continue;
        DeviceStatus s;
        s.key = kb.key;
        s.name = kb.name;
        s.kind = DeviceKind::Keyboard;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 1800;
        s.percent = cache.percent;
        s.charging = cache.charging;
        s.asleep = s.percent < 0;
        ctx.Add(s, kb.vid, kb.pid);
    }
}

}  // namespace

void PollAtkKeyboard(PollContext& ctx) {
    PollReceiverKeyboards(ctx);
    static ULONGLONG lastAsk = 0;
    static int lastPercent = -1;
    static bool lastCharging = false;
    for (USHORT pid : { kCable, kReceiver }) {  // the cable wins when both are connected
        if (ctx.IsClaimed(kVid, pid)) continue;
        bool cable = pid == kCable;
        for (const HidColl* c : ctx.Find(kVid, pid, [](const HidColl& c) { return c.page() == 0xFF1C && c.usage() == 0x0092; })) {
            std::wstring product = HidProduct(*c);
            const Model* model = FindModel(product);
            if (!model) continue;
            DeviceStatus s;
            s.key = L"atk_keyboard:5088";  // one entry for the keyboard on either connection
            s.name = KeyboardName(model->product);
            s.kind = DeviceKind::Keyboard;
            s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
            s.graceSec = 1800;
            ULONGLONG now = GetTickCount64();
            if (cable) {  // the receiver keeps its own reading, and is asked right after the cable is unplugged
                lastAsk = 0;
                lastPercent = -1;
                lastCharging = false;
            }
            bool ask = cable || !lastAsk || now - lastAsk >= kReceiverIntervalMs;
            int percent = -1;
            bool charging = false;
            if (ask) {
                if (!cable) lastAsk = now;
                if (ReadBattery(*c, model->vgn, percent, charging) && !cable) {
                    lastPercent = percent;
                    lastCharging = charging;
                }
            }
            if (ask && percent < 0) {
                s.asleep = true;  // no reply: asleep, off or busy; keep the last value
            } else {
                s.percent = ask ? percent : lastPercent;
                s.charging = ask ? charging : lastCharging;
                if (s.percent < 0) s.asleep = true;
            }
            ctx.Add(s, kVid, pid);
            if (cable) ctx.Claim(kVid, kReceiver);
            return;
        }
    }
}

}

void PollAtkKeyboard(PollContext& ctx) { wb_driver_atk_keyboard::PollAtkKeyboard(ctx); }

namespace wb_driver_atk_mercury {
// ATK Mercury I / M1 headset on its 373B:107C 2.4 GHz receiver. The receiver exposes a
// 64-byte feature-report mailbox on FF22:0001 (mi_00/col02). Each command is sent with
// SetFeature, followed by a 300 ms wait and GetFeature. The protocol and addresses come from
// Joule PR #79: https://github.com/DillanCidral/Joule/pull/79
// Both commands are reads: AA 01 returns the firmware signature, AA 03 00 01 04 <address, big endian>
// returns the 4-byte value at that address (AA 03 04 <value, little endian>).
namespace {

constexpr USHORT kVid = 0x373B, kPid = 0x107C, kReceiverVersion = 0x0005;
constexpr DWORD kPowerPointerAddress = 0x0100FE94;
constexpr DWORD kExpectedPowerPointer = 0x0100FE5C;
constexpr DWORD kCapacityAddress = 0x0100FE78;

bool IsMercuryCollection(const HidColl& c) {
    std::wstring path = c.path;
    std::transform(path.begin(), path.end(), path.begin(), towlower);
    return c.version == kReceiverVersion && c.page() == 0xFF22 && c.usage() == 0x0001 &&
           c.featLen() == 64 && path.find(L"&mi_00&col02") != std::wstring::npos;
}

bool Query(HidDev& d, const std::vector<BYTE>& request, std::vector<BYTE>& reply) {
    if (request.size() != 64 || !d.SetFeature(request)) return false;
    Sleep(300);
    return d.GetFeature(request[0], reply) && reply.size() == 64;
}

bool KnownFirmwareReply(const std::vector<BYTE>& reply) {
    static const BYTE joule[] = { 0xAA, 0x01, 0x00, 0x00, 0x00, 0x07 };
    static const BYTE mercuryM1[] = {
        0xAA, 0x01, 0x00, 0x00, 0x01, 0x03, 0xFF, 0x25, 0x05, 0x08, 0x11, 0x34
    };
    return reply.size() == 64 &&
           (std::equal(std::begin(joule), std::end(joule), reply.begin()) ||
            std::equal(std::begin(mercuryM1), std::end(mercuryM1), reply.begin()));
}

std::vector<BYTE> MemoryRequest(DWORD address) {
    std::vector<BYTE> request(64, 0);
    request[0] = 0xAA;
    request[1] = 0x03;
    request[3] = 0x01;
    request[4] = 0x04;
    request[5] = (BYTE)(address >> 24);
    request[6] = (BYTE)(address >> 16);
    request[7] = (BYTE)(address >> 8);
    request[8] = (BYTE)address;
    return request;
}

bool ParseMemoryReply(const std::vector<BYTE>& reply, DWORD& value) {
    if (reply.size() != 64 || reply[0] != 0xAA || reply[1] != 0x03 || reply[2] != 0x04)
        return false;
    value = (DWORD)reply[3] | ((DWORD)reply[4] << 8) | ((DWORD)reply[5] << 16) |
            ((DWORD)reply[6] << 24);
    return true;
}

bool ReadBattery(const HidColl& c, int& percent) {
    HidDev d;
    if (!d.OpenFeatureOnly(c)) return false;

    std::vector<BYTE> request(64, 0), reply;
    request[0] = 0xAA;
    request[1] = 0x01;
    if (!Query(d, request, reply) || !KnownFirmwareReply(reply)) return false;

    DWORD value = 0;
    if (!Query(d, MemoryRequest(kPowerPointerAddress), reply) ||
        !ParseMemoryReply(reply, value) || value != kExpectedPowerPointer)
        return false;

    if (!Query(d, MemoryRequest(kCapacityAddress), reply) ||
        !ParseMemoryReply(reply, value) || value > 100)
        return false;
    percent = (int)value;
    return true;
}

}  // namespace

void PollAtkMercury(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kPid)) return;

    bool present = false;
    for (const HidColl& c : ctx.colls)
        present |= c.vid == kVid && c.pid == kPid;
    if (!present) return;

    // This VID:PID belongs to the headset receiver even if its firmware or collection layout is
    // unknown. Keep later drivers from sending an unrelated protocol to it.
    ctx.Claim(kVid, kPid);
    for (const HidColl* c : ctx.Find(kVid, kPid, IsMercuryCollection)) {
        int percent = -1;
        if (!ReadBattery(*c, percent)) continue;

        DeviceStatus s;
        s.key = L"atk_mercury:107C";
        s.name = L"ATK Mercury I / M1";
        s.kind = DeviceKind::Headset;
        s.via = L"2.4 GHz receiver";
        s.percent = percent;
        ctx.Add(s, kVid, kPid);
        return;
    }
}

}

void PollAtkMercury(PollContext& ctx) { wb_driver_atk_mercury::PollAtkMercury(ctx); }
namespace wb_driver_atk_serial {
// ATK N9 Pro (VID 373B: dongle 11CB, wired 11CA) and first-generation N9 Ultra (dongle 1204,
// wired 1203) headsets. Unlike other headsets they are not queried over HID but over a USB
// virtual COM port (9600 8N1), with 64-byte frames:
//   request [len = 2][cmd][sub][0...]        reply [len][cmd][sub][data...]
//   cmd 00 sub 04 = status  -> data[1] == 1 when the headset is connected to the dongle
//   cmd 00 sub 03 = battery -> data[1] = percent (bits 0-6), charging (bit 7)
// Protocol from ATK's own configuration software (ATK HUB, "n9-pro" model; ATK HUB 3.2.31 maps
// the N9 Ultra ids to the same model and serial settings, see
// github.com/wushuai0802/myfinder-device-battery engine/upstream-protocols.md). The N9 Ultra
// reports its level in 10 % steps. The newer N9 V2 headsets use a different (HID) protocol.
// If the ATK desktop app is running it holds the port and the headset is skipped.

namespace {

struct Model { USHORT pid; const wchar_t* name; bool wired; };

constexpr Model kModels[] = {
    { 0x11CB, L"ATK N9 Pro", false },
    { 0x11CA, L"ATK N9 Pro", true },
    { 0x1204, L"ATK N9 Ultra", false },
    { 0x1203, L"ATK N9 Ultra", true },
};

struct Port { std::wstring name; const Model* model; };

std::vector<Port> FindPorts() {
    std::vector<Port> out;
    HDEVINFO di = SetupDiGetClassDevsW(&GUID_DEVCLASS_PORTS, nullptr, nullptr, DIGCF_PRESENT);
    if (di == INVALID_HANDLE_VALUE) return out;
    SP_DEVINFO_DATA dd{ sizeof(dd) };
    for (DWORD i = 0; SetupDiEnumDeviceInfo(di, i, &dd); i++) {
        wchar_t inst[512];
        if (!SetupDiGetDeviceInstanceIdW(di, &dd, inst, 512, nullptr)) continue;
        std::wstring id = inst;
        for (auto& ch : id) ch = towupper(ch);
        const Model* model = nullptr;
        for (const Model& m : kModels)
            if (id.find(L"VID_373B&PID_" + Hex4(m.pid)) != std::wstring::npos) model = &m;
        if (!model) continue;
        HKEY k = SetupDiOpenDevRegKey(di, &dd, DICS_FLAG_GLOBAL, 0, DIREG_DEV, KEY_READ);
        if (k == INVALID_HANDLE_VALUE) continue;
        wchar_t name[32] = {};
        DWORD sz = sizeof(name) - sizeof(wchar_t), type = 0;
        if (RegQueryValueExW(k, L"PortName", nullptr, &type, (BYTE*)name, &sz) == ERROR_SUCCESS && type == REG_SZ)
            out.push_back({ name, model });
        RegCloseKey(k);
    }
    SetupDiDestroyDeviceInfoList(di);
    return out;
}

class Serial {
public:
    explicit Serial(const std::wstring& port) {
        h_ = CreateFileW((L"\\\\.\\" + port).c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h_ == INVALID_HANDLE_VALUE) return;
        DCB dcb{ sizeof(dcb) };
        GetCommState(h_, &dcb);
        dcb.BaudRate = CBR_9600;
        dcb.ByteSize = 8;
        dcb.Parity = NOPARITY;
        dcb.StopBits = ONESTOPBIT;
        dcb.fBinary = TRUE;
        dcb.fOutxCtsFlow = dcb.fOutxDsrFlow = FALSE;
        dcb.fDtrControl = DTR_CONTROL_ENABLE;
        dcb.fRtsControl = RTS_CONTROL_ENABLE;
        dcb.fOutX = dcb.fInX = FALSE;
        COMMTIMEOUTS to{};
        to.ReadIntervalTimeout = 50;
        to.ReadTotalTimeoutConstant = 300;
        to.WriteTotalTimeoutConstant = 300;
        if (!SetCommState(h_, &dcb) || !SetCommTimeouts(h_, &to)) Close();
        else PurgeComm(h_, PURGE_RXCLEAR | PURGE_TXCLEAR);
    }
    ~Serial() { Close(); }
    bool ok() const { return h_ != INVALID_HANDLE_VALUE; }

    // Sends command (cmd, sub) and returns the data bytes of the matching 64-byte reply frame.
    bool Command(BYTE cmd, BYTE sub, std::vector<BYTE>& data) {
        BYTE frame[64] = { 2, cmd, sub };
        DWORD n = 0;
        if (!WriteFile(h_, frame, sizeof(frame), &n, nullptr) || n != sizeof(frame)) return false;
        std::vector<BYTE> buf;
        ULONGLONG end = GetTickCount64() + 800;
        while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
            BYTE chunk[128];
            if (!ReadFile(h_, chunk, sizeof(chunk), &n, nullptr)) return false;
            buf.insert(buf.end(), chunk, chunk + n);
            while (buf.size() >= 64) {  // the headset also pushes unsolicited frames; skip those
                if (buf[1] == cmd && buf[2] == sub) {
                    data.assign(buf.begin() + 3, buf.begin() + 64);
                    return true;
                }
                buf.erase(buf.begin(), buf.begin() + 64);
            }
        }
        return false;
    }

private:
    void Close() {
        if (h_ != INVALID_HANDLE_VALUE) CloseHandle(h_);
        h_ = INVALID_HANDLE_VALUE;
    }
    HANDLE h_ = INVALID_HANDLE_VALUE;
};

}  // namespace

void PollAtkSerial(PollContext& ctx) {
    for (const Port& p : FindPorts()) {
        USHORT pid = p.model->pid;
        if (ctx.IsClaimed(0x373B, pid)) continue;
        if (ModConfig::IsIgnored(0x373B, pid)) continue;
        Serial port(p.name);
        if (!port.ok()) continue;  // in use (ATK app open) or not a working port
        std::vector<BYTE> data;
        if (!port.Command(0x00, 0x04, data)) continue;
        DeviceStatus s;
        s.key = L"atk-serial:" + Hex4(pid);
        s.name = p.model->name;
        s.kind = DeviceKind::Headset;
        s.via = p.model->wired ? L"USB cable" : L"2.4 GHz receiver";
        s.connected = data[1] == 1;
        if (s.connected && port.Command(0x00, 0x03, data)) {
            s.percent = Clamp100(data[1] & 0x7F);
            s.charging = (data[1] & 0x80) != 0;
        }
        ctx.Add(s, 0x373B, pid);
    }
}

}

void PollAtkSerial(PollContext& ctx) { wb_driver_atk_serial::PollAtkSerial(ctx); }

namespace wb_driver_audeze {
// Audeze Maxwell headsets (VID 3329) on the USB dongle or the USB-C cable.
// Ported from HaloBattery (github.com/HeyOkay/HaloBattery, providers/audeze.py, MIT; the dongle 4B19 and the
// cable 4B1A were tested there on hardware), whose packets come from HeadsetControl
// (lib/devices/audeze_maxwell.hpp). The Xbox dongle 4B18 and the Xbox cable 4B1E were tested with BatteryHub;
// captured frames and the protocol notes are in its docs/audeze_maxwell.md.
//   Vendor collection FF13:0001. Request: 62-byte output report 06; answer: 62-byte input report 07,
//   fetched with GetInputReport. The answer is a rolling buffer of recent replies, so it is scanned for the
//   battery marker D6 0C 00 00 <percent>.
//   Byte 1 of an answer is the length of the new data in it, and 0 means "nothing new yet" whatever the other
//   bytes hold (HeadsetControl, lib/devices/audeze_maxwell_device.hpp). The headset answers after 60-120 ms, so
//   three reads 60 ms apart are always made, and while no battery marker has come the dongle is read up to 10
//   times (about 0.6 s) before this poll gives up.
// Only the single battery query (attribute 0x0CD6) is sent, which HaloBattery measured to be enough on the
// dongle and the cable. HaloBattery falls back to HeadsetControl's 14-packet initialisation, which contains
// one packet it could not confirm to be a pure read, so that fallback is deliberately left out here.
// With no headset linked the dongle names itself "... Dongle" ("Audeze Maxwell XBOX Dongle" for the Xbox one)
// and keeps answering with a stale value, so it is not asked then. There is no charging flag: a Maxwell always
// charges on its USB-C cable, so the cable answering means charging.
// Stuck dongle: a dongle can stop passing requests to the headset while audio keeps playing. It then answers
// every request with an empty frame (07 00 80 00 ...) until it is unplugged and plugged back in; no request is
// known to bring it back. Seen on the Xbox dongle 4B18 (HaloBattery PR #107, and in BatteryHub testing), on
// a Maxwell 2 dongle (HeadsetControl issue #573) and likely in HeadsetControl issue #460. One such poll is shown
// as asleep (a headset that is just waking up); from the second in a row the dongle is shown with no level and
// the advice to replug it, instead of "asleep" forever.
namespace {

constexpr USHORT kVid = 0x3329;
struct Model { USHORT pid; bool cable; const wchar_t* name; };
const Model kModels[] = { { 0x4B1A, true, L"Audeze Maxwell" }, { 0x4B1E, true, L"Audeze Maxwell" },  // cables first: the direct connection wins
                          { 0x4B19, false, L"Audeze Maxwell" }, { 0x4B18, false, L"Audeze Maxwell" },
                          { 0x4B29, false, L"Audeze Maxwell 2" }, { 0x4B28, false, L"Audeze Maxwell 2" },
                          // the same FF13:0001 collection, untested
                          { 0x4BA9, false, L"Audeze Maxwell 2" }, { 0x4BA8, false, L"Audeze Maxwell 2" } };
constexpr int kReads = 3;       // always made: the answer can arrive a little later; the newest frame counts
constexpr int kMaxReads = 10;   // while no battery marker has come
constexpr int kStuckPolls = 2;  // polls in a row with only empty frames before a dongle counts as stuck

// The acknowledgement 5B 03 00 D6 0C <status 00> is not a level, although it looks like the marker with 0% when
// zero padding follows it in a frame of its own; the result is 5D 05 00 D6 0C 00 00 <percent>.
bool IsAcknowledgement(const std::vector<BYTE>& b, size_t i) {
    return i >= 3 && b[i - 3] == 0x5B && b[i - 2] == 0x03 && b[i - 1] == 0x00;
}

// Only the new data (the byte 1 count, from byte 3 on) is scanned: the tail can hold an old battery reply.
int FindLevel(const std::vector<BYTE>& b) {
    if (b.size() < 4) return -1;
    size_t end = (std::min)(b.size(), (size_t)3 + b[1]);
    for (size_t i = 3; i + 4 < end; i++)
        if (b[i] == 0xD6 && b[i + 1] == 0x0C && b[i + 2] == 0x00 && b[i + 3] == 0x00 && b[i + 4] <= 100 &&
            !IsAcknowledgement(b, i))
            return b[i + 4];
    return -1;
}

// Input report 07 whose length byte says it carries nothing new.
bool IsEmptyFrame(const std::vector<BYTE>& r) { return r.size() >= 3 && r[0] == 0x07 && r[1] == 0x00; }

struct Reading {
    int level = -1;
    bool silent = false;  // the dongle answered, but every frame was empty
};

Reading ReadLevel(const HidColl& c) {
    Reading out;
    HidDev d;
    if (!d.Open(c)) return out;
    std::vector<BYTE> req(62, 0);
    BYTE q[] = { 0x06, 0x07, 0x80, 0x05, 0x5A, 0x03, 0x00, 0xD6, 0x0C };
    std::copy(std::begin(q), std::end(q), req.begin());
    if (!d.Write(req)) return out;
    int frames = 0, empty = 0;
    for (int i = 0; i < kMaxReads; i++) {  // up to ~0.6 s for a late answer
        if (i >= kReads && (out.level >= 0 || frames == 0)) break;  // answered, or the dongle cannot be read
        Sleep(60);
        std::vector<BYTE> r;
        if (!d.GetInputReport(0x07, r)) continue;
        frames++;
        if (IsEmptyFrame(r)) empty++;
        int l = FindLevel(r);
        if (l >= 0) out.level = l;
    }
    out.silent = out.level < 0 && frames > 0 && empty == frames;
    return out;
}

}  // namespace

void PollAudeze(PollContext& ctx) {
    static std::map<USHORT, ULONGLONG> firstSeen;  // a headset reports 0% for a moment right after power-on
    static std::map<USHORT, int> silentPolls;      // polls in a row with only empty frames (stuck dongle)
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(kVid, m.pid)) continue;
        auto colls = ctx.Find(kVid, m.pid, [](const HidColl& c) { return c.page() == 0xFF13 && c.usage() == 0x0001 && c.inLen() > 0; });
        if (colls.empty()) {
            firstSeen.erase(m.pid);
            silentPolls.erase(m.pid);
            continue;
        }
        std::wstring product = HidProduct(*colls[0]);
        std::wstring lower = product;
        for (auto& ch : lower) ch = (wchar_t)towlower(ch);
        if (!m.cable && lower.size() >= 6 && lower.compare(lower.size() - 6, 6, L"dongle") == 0) {
            ctx.Claim(kVid, m.pid);  // no headset linked: nothing to read (and the stored value is stale)
            firstSeen.erase(m.pid);
            silentPolls.erase(m.pid);
            continue;
        }
        Reading r = ReadLevel(*colls[0]);
        int& silent = silentPolls[m.pid];
        silent = r.silent ? silent + 1 : 0;
        ULONGLONG now = GetTickCount64();
        if (!firstSeen.count(m.pid)) firstSeen[m.pid] = now;
        DeviceStatus s;
        s.key = L"audeze:maxwell";  // dongle and cable are one headset
        s.name = m.name;
        s.kind = DeviceKind::Headset;
        s.via = m.cable ? L"USB cable" : L"2.4 GHz dongle";
        s.graceSec = 300;
        if (!m.cable && silent >= kStuckPolls) {
            s.detailText = L"unplug the dongle and plug it back in";  // stuck: only a replug brings the answers back
        } else if (r.level < 0 || (r.level == 0 && now - firstSeen[m.pid] < 90000)) {
            s.asleep = true;  // no reading yet (or the power-on 0%): keep the last value
        } else {
            s.percent = r.level;
            s.charging = m.cable;
        }
        ctx.Add(s, kVid, m.pid);
        for (const Model& o : kModels) ctx.Claim(kVid, o.pid);  // one entry for the headset
        return;
    }
}

}

void PollAudeze(PollContext& ctx) { wb_driver_audeze::PollAudeze(ctx); }
namespace wb_driver_aula {
// AULA F75 / F87 Pro / F99, MCHOSE (K99 V2, G75 Pro, X75 ...) and Redragon Horus Pro (K618RGB-PRO)
// wireless keyboards on the "BY" 2.4 GHz receivers: 3554:FA09 (Compx, shared by these brands) and MCHOSE's
// own 41E4:2001.
// MCHOSE K87 / K99 receivers also come as 05AC:024F (Apple's vendor id), the id SONiX dongles use.
// M HUB lists 1452/591 among its devices; the MCHOSE ones are told apart by layout:
// the BY collection on interface 1 (FF02:0002, 20-byte input and output reports) next to an
// FF04:0002 feature collection, where the SONiX dongles only have FF60:0061 on interface 3.
// Only that exact layout is probed on this id (BatteryHub issue #1417, MCHOSE K87).
// The receiver exposes a 20-byte vendor collection (usage page FF02 or FF04, usage 02). Battery is a
// 20-byte output report 0x13 carrying command 0x4A and a trailing sum checksum. The reply is
// another 0x13 frame whose command byte, with its top bit masked, is 0x4A. Its payload starts at
// byte 5: the level (1..100), then the state byte (low nibble: full, high nibble: charging; AULA
// reports 0x01 on battery and 0x10 with the cable in).
// The receiver also pushes unrelated 0x13 frames (a 0x0A status among them), so the report id
// alone does not identify the reply. MCHOSE firmware leaves the reply's trailer at 0 instead of a
// checksum; such a reply is accepted only as a single-packet frame (byte 2 = 1 packet, byte 3 = index 0).
// A keyboard that is dozing or has just switched to 2.4 GHz leaves the first request unanswered
// (one F75 capture timed out at exactly 1 s), so the request is resent every ~1.3 s within one
// 4-second deadline, the documented exception for slow links. Byte 2 alternates between 00 (PyFlat,
// sanshoku captures on the F75) and 01 (the "packet count" the Womier L65 tool sends on the same
// receiver); the reply is identified by command and checksum either way.
// Receivers named "2.4G Wireless Receiver" / "MCHOSE 2.4G Wireless" are first asked for their
// six-byte model code (command 0x05, read-only), as MCHOSE's M HUB does, to tell an MCHOSE model
// apart; MCHOSE models then get M HUB's exact battery frame (13 4A 01 ...).
// 41E4:2004 (MCHOSE G98 V2) is the same BY protocol on the same FF02:0002 20/20 collection. While its
// cable is in, byte 6 is 0x10 and the level is a placeholder: 70 on battery became a fixed 50 for the
// whole charge and 72 on unplug (measured by its owner, 2026-12-10).
// The 3837, 258A and 379A receivers have the same FF02:0002 20/20 collection, and only that exact
// collection is asked. Untested.
// AULA protocol from github.com/PyFlat/Device-Battery-Info (PR 6), github.com/deepan-alve/womier-l65-linux
// (windows/l65w.ps1) and github.com/ushineko/sanshoku issue 36.
// MCHOSE receiver ids, model codes and frames from the official M HUB web driver
// (www.mchose.com.cn, assets/main-DQZs6ZzX.js: HidIndexDeviceFilters, getDevName, keyboardPwds,
// getPassWord, getBattery, getBatteryParser; vendorId 1452 / productId 591 with usage page FF00
// or FF04, getDevName "K87" / "K99" on 591, wireless report id 19 = 0x13), as also documented in
// github.com/wushuai0802/myfinder-device-battery (engine/upstream-protocols.md, sections
// "MCHOSE BY keyboard receiver 3554:FA09" and "MCHOSE 41E4:2001 and other 41E4 identities").
//
// AULA HERO 68 Air (and possibly other AULA keyboards) on the "8K Wireless Receiver" (VID 372E,
// PID 106C) speaks a different, acknowledged protocol on usage page FF60 / usage 61 (interface 2):
//  * 20-byte reports: 09 66, three control bytes, 14 payload bytes, checksum.
//    Byte 3 (low 7 bits) is the frame index 1..5, byte 4 (low 7 bits) the frame type:
//    0E data, 00 ACK, 08 trailer from the host, 07 trailer from the keyboard. The top bits of
//    bytes 2, 3 and 4 form a 3-bit counter that advances with every frame a side sends.
//    Data frame checksum: byte 19 = sum of bytes 1..18.
//  * A message is always 4 data frames (56 bytes) plus a trailer. Host trailer: byte 12 =
//    0xFF - sum of the 56 message bytes, byte 13 = sum of bytes 1..12.
//  * Every data and trailer frame is acknowledged by the other side: bytes 2..4 echoed with the
//    type bits cleared (counter bit kept), byte 5 = sum of bytes 1..4. Unacknowledged frames are
//    resent by the keyboard every ~100 ms.
//  * Battery request: message 09 87 00 00 01 00. Reply: 87 00 00 01 00 02 <level> <flags>; the 02
//    is constant (it does not change with charging). The keyboard also pushes FE 05 <level> <flags>
//    on its own. <flags> is 0x10 while charging on the cable and 0x00 on battery.
// From a USB capture of AULA Hub (BatteryHub issue #201); read-only.
//
// AULA SC580 / SC580X mouse: USB cable 088D:062E, 2.4 GHz receiver 089D:062F. The vendor collection is
// usage page FF02 / usage 0000 with 33-byte reports (report id 0 + 32-byte payload):
//  * payload: [0] command, [1] status (0 in requests), [2] packets (01), [3] data length,
//    [4..30] data, [31] = sum of bytes 4..30.
//  * Command 0x30 (GetDeviceInfo, read-only) is what the vendor app polls for the battery. The reply
//    echoes the command; status 0 OK, 1 busy (retry after 300 ms), 2 mouse offline (asleep or out of
//    range of the receiver), 3 data error (retry). Reply data (from byte 4): "M137" identity,
//    firmware (2), sensor id, unknown, charge state (0 on battery, 1 charging, 2 full), level 0..100,
//    online flag.
//  * sc580ctl notes that the receiver can answer a write with the reply to the previous write, so a reply
//    to another command means "send again".
//  * Observed on 089D:062F: the receiver answers 0x30 within a few ms from its own copy of the mouse
//    state, and pushes D1 <online> <level> <charging> whenever the link goes down or comes back.
//  * Observed with the cable in: the cable interface answers charge state 1 with level 100 regardless
//    of the real charge, and the receiver reports the mouse offline (it switches to the wired link).
// Protocol from github.com/Crucialjun/omarchy-aula-SC580 (PROTOCOL.md, bin/sc580ctl; MIT), reverse
// engineered from the vendor's CBMouse.exe (class CDevDM, MS.ini Protocol=3) and verified on an SC580.
// Tested here on an SC580 over the cable and the receiver.

namespace {

struct Receiver {
    USHORT vid, pid;
};
const Receiver kReceivers[] = {
    { 0x3554, 0xFA09 }, { 0x3554, 0xFB40 }, { 0x41E4, 0x2001 }, { 0x41E4, 0x2004 }, { 0x05AC, 0x024F },
    { 0x3554, 0xFA08 }, { 0x3837, 0x201B }, { 0x258A, 0x01BB }, { 0x258A, 0x0150 }, { 0x258A, 0x0148 },
    { 0x258A, 0x0233 }, { 0x258A, 0x01E4 }, { 0x379A, 0xA009 }, { 0x379A, 0xA006 },
};

// Fallback names for receivers known to belong to one keyboard.
struct ReceiverName {
    USHORT vid, pid;
    const wchar_t* name;
};
const ReceiverName kReceiverNames[] = {
    { 0x3837, 0x201B, L"MCHOSE G87 V2" },
    { 0x258A, 0x01BB, L"MCHOSE Z75S" },
    { 0x258A, 0x0150, L"Royal Kludge RK-S98" },
    { 0x258A, 0x0148, L"Royal Kludge RK-M75" },
    { 0x258A, 0x0233, L"Wireless keyboard" },
    { 0x258A, 0x01E4, L"LORGAR KBP70TKLW" },
    { 0x379A, 0xA009, L"HELLYBERRY HK75PW" },
    { 0x379A, 0xA006, L"HELLYBERRY HK75WL" },
};

const wchar_t* FallbackName(USHORT vid, USHORT pid) {
    for (const ReceiverName& r : kReceiverNames)
        if (r.vid == vid && r.pid == pid) return r.name;
    return nullptr;
}

// 05AC:024F is shared with SONiX dongles, so only the MCHOSE layout is accepted there.
bool IsAppleId(USHORT vid, USHORT pid) { return vid == 0x05AC && pid == 0x024F; }

bool IsByCollection(const HidColl& c) {
    if (c.vid == 0x3837 || c.vid == 0x258A || c.vid == 0x379A)
        return c.page() == 0xFF02 && c.usage() == 0x0002 && c.inLen() == 20 && c.outLen() == 20;
    if (!IsAppleId(c.vid, c.pid))
        return (c.page() == 0xFF02 || c.page() == 0xFF04) && c.usage() == 0x0002 && c.outLen() >= 20 && c.inLen() >= 20;
    return c.iface == 1 && c.page() == 0xFF02 && c.usage() == 0x0002 && c.inLen() == 20 && c.outLen() == 20;
}

// The MCHOSE 05AC:024F receiver also has the FF04:0002 feature collection on interface 1.
bool HasMchoseLayout(const PollContext& ctx, USHORT vid, USHORT pid) {
    return !ctx.Find(vid, pid, [](const HidColl& c) {
                   return c.iface == 1 && c.page() == 0xFF04 && c.usage() == 0x0002 && c.featLen() > 0 &&
                          c.inLen() == 0 && c.outLen() == 0;
               }).empty();
}

// M HUB's keyboardPwds table: the six-byte model code returned by command 0x05.
struct Model {
    BYTE code[6];
    const wchar_t* name;
};
const Model kModels[] = {
    { { 0x03, 0x00, 0x00, 0x00, 0x02, 0x1C }, L"MCHOSE G87" },
    { { 0x03, 0x00, 0x00, 0x00, 0x00, 0x77 }, L"MCHOSE K99" },
    { { 0x03, 0x00, 0x00, 0x00, 0x01, 0xDF }, L"MCHOSE K99 V2" },
    { { 0x03, 0x00, 0x00, 0x00, 0x01, 0x32 }, L"MCHOSE G98" },
    { { 0x03, 0x00, 0x00, 0x00, 0x00, 0xD6 }, L"MCHOSE X75" },
    { { 0x0A, 0x00, 0x00, 0x00, 0x00, 0x03 }, L"MCHOSE G98 Pro" },
    { { 0x03, 0x00, 0x00, 0x00, 0x01, 0xC6 }, L"MCHOSE X75 V2" },
    { { 0x03, 0x00, 0x00, 0x00, 0x01, 0x15 }, L"MCHOSE G75 Pro" },
    { { 0x0A, 0x00, 0x00, 0x00, 0x00, 0x18 }, L"MCHOSE G98 V2" },
    { { 0x0A, 0x00, 0x00, 0x00, 0x00, 0x2B }, L"MCHOSE UT98" },
    { { 0x0A, 0x00, 0x00, 0x00, 0x00, 0x01 }, L"MCHOSE Z75" },
    { { 0x0A, 0x00, 0x00, 0x00, 0x00, 0x09 }, L"MCHOSE Z75S" },
    { { 0x03, 0x00, 0x00, 0x00, 0x01, 0xC7 }, L"MCHOSE KX75" },
    { { 0x03, 0x00, 0x00, 0x00, 0x01, 0x74 }, L"MCHOSE GX87" },
    { { 0x03, 0x00, 0x00, 0x00, 0x01, 0xED }, L"MCHOSE GX87 V2" },
    { { 0x03, 0x00, 0x00, 0x00, 0x01, 0x35 }, L"MCHOSE K87" },
    { { 0x03, 0x00, 0x00, 0x00, 0x03, 0x35 }, L"MCHOSE G75 V2" },
    { { 0x0A, 0x00, 0x00, 0x00, 0x00, 0x34 }, L"MCHOSE G87 V2" },
    { { 0x03, 0x00, 0x00, 0x00, 0x00, 0x6A }, L"Redragon Horus Pro" },
    { { 0x03, 0x00, 0x00, 0x00, 0x03, 0xDA }, L"Redragon Horus Pro V2" },
};

BYTE Sum(const std::vector<BYTE>& b, size_t n) {
    unsigned s = 0;
    for (size_t i = 0; i < n; i++) s += b[i];
    return (BYTE)(s & 0xFF);
}

bool SendRequest(HidDev& d, BYTE cmd, BYTE packets) {
    std::vector<BYTE> req(20, 0);
    req[0] = 0x13;
    req[1] = cmd;
    req[2] = packets;
    req[19] = Sum(req, 19);
    return d.Write(req);
}

// Sends 13 <cmd> ... and waits for the matching reply, resending every 1.3 s within `totalMs`.
bool Exchange(HidDev& d, BYTE cmd, std::vector<BYTE>& r, int totalMs) {
    const ULONGLONG start = GetTickCount64(), end = start + totalMs;  // single absolute deadline
    const int kResendMs = 1300;
    int sent = 0;
    d.Flush();
    for (;;) {
        LONGLONG now = (LONGLONG)GetTickCount64();
        if (now >= (LONGLONG)end) return false;
        if (now >= (LONGLONG)start + (LONGLONG)sent * kResendMs) {
            if (!SendRequest(d, cmd, (BYTE)(sent & 1))) return false;
            ++sent;
        }
        LONGLONG nextSend = (LONGLONG)start + (LONGLONG)sent * kResendMs;
        int wait = (int)(std::min<LONGLONG>(nextSend, (LONGLONG)end) - now);
        if (wait < 1) wait = 1;
        ULONGLONG before = GetTickCount64();
        int n = d.Read(r, wait);
        // A read that fails at once is an I/O error (receiver unplugged), not a timeout: stop.
        if (n < 0 && (int)(GetTickCount64() - before) + 20 < wait) return false;
        if (n < 20) continue;  // timeout (resend or give up above) or a short unrelated report
        if (r[0] != 0x13) continue;
        if ((r[1] & 0x7F) != cmd) continue;  // the receiver also pushes unrelated 0x13 frames
        if (std::all_of(r.begin() + 4, r.begin() + 19, [](BYTE b) { return b == 0; })) continue;  // echo of a request
        bool checksum = r[19] == Sum(r, 19);
        bool mchose = r[19] == 0 && r[2] == 1 && r[3] == 0;  // MCHOSE leaves the trailer at 0
        if (!checksum && !mchose) continue;
        return true;
    }
}

// M HUB reads the model code from bytes 5..10. One user capture (myfinder-device-battery issue 476)
// had it one byte earlier, so byte 4 is tried too. A code that matches neither leaves the model unknown.
const wchar_t* IdentifyModel(HidDev& d) {
    std::vector<BYTE> r;
    if (!Exchange(d, 0x05, r, 1300)) return nullptr;
    for (size_t off : { (size_t)5, (size_t)4 })
        for (const auto& m : kModels)
            if (std::memcmp(&r[off], m.code, 6) == 0) return m.name;
    return nullptr;
}

// --- HERO 68 Air / 8K Wireless Receiver (372E:106C) ---

constexpr BYTE kHeroId = 0x09, kHeroMagic = 0x66;
constexpr BYTE kHeroData = 0x0E, kHeroAck = 0x00, kHeroTrailerHost = 0x08, kHeroTrailerDev = 0x07;
constexpr int kHeroDeadlineMs = 1000;  // the whole exchange takes ~30 ms when the keyboard is awake
constexpr int kHeroResendMs = 150;     // resend a frame the keyboard has not acknowledged yet

BYTE SumRange(const std::vector<BYTE>& b, size_t from, size_t to) {
    unsigned s = 0;
    for (size_t i = from; i < to; i++) s += b[i];
    return (BYTE)(s & 0xFF);
}

// Bytes 0..4 of a frame; the 3-bit counter lives in the top bits of bytes 2, 3 and 4.
std::vector<BYTE> HeroHeader(int counter, BYTE index, BYTE type) {
    std::vector<BYTE> f(20, 0);
    f[0] = kHeroId;
    f[1] = kHeroMagic;
    f[2] = (BYTE)(0x05 | ((counter & 4) ? 0x80 : 0));
    f[3] = (BYTE)(index | ((counter & 2) ? 0x80 : 0));
    f[4] = (BYTE)(type | ((counter & 1) ? 0x80 : 0));
    return f;
}

std::vector<BYTE> HeroDataFrame(int counter, BYTE index, const std::vector<BYTE>& msg) {
    std::vector<BYTE> f = HeroHeader(counter, index, kHeroData);
    for (int i = 0; i < 14; i++) f[5 + i] = msg[(index - 1) * 14 + i];
    f[19] = SumRange(f, 1, 19);
    return f;
}

std::vector<BYTE> HeroTrailer(int counter, const std::vector<BYTE>& msg) {
    std::vector<BYTE> f = HeroHeader(counter, 5, kHeroTrailerHost);
    f[12] = (BYTE)(0xFF - SumRange(msg, 0, msg.size()));
    f[13] = SumRange(f, 1, 13);
    return f;
}

std::vector<BYTE> HeroAck(const std::vector<BYTE>& r) {
    std::vector<BYTE> f(20, 0);
    f[0] = kHeroId;
    f[1] = kHeroMagic;
    f[2] = r[2];
    f[3] = r[3];
    f[4] = (BYTE)(r[4] & 0x80);
    f[5] = SumRange(f, 1, 5);
    return f;
}

bool IsAckFor(const std::vector<BYTE>& r, const std::vector<BYTE>& f) {
    return (r[4] & 0x7F) == kHeroAck && r[2] == f[2] && r[3] == f[3] && (r[4] & 0x80) == (f[4] & 0x80) &&
            r[5] == SumRange(r, 1, 5);
}

class HeroLink {
public:
    explicit HeroLink(HidDev& d) : d_(d), end_(GetTickCount64() + kHeroDeadlineMs) {}

    // Sends the 4 data frames and the trailer, each one only after the previous was acknowledged.
    bool SendMessage(const std::vector<BYTE>& msg) {
        int counter = 1;  // AULA Hub starts a session at 1 as well
        for (BYTE i = 1; i <= 4; i++, counter = (counter + 1) & 7)
            if (!SendFrame(HeroDataFrame(counter, i, msg))) return false;
        return SendFrame(HeroTrailer(counter, msg));
    }

    // Reads (and acknowledges) the keyboard's frames until the reply has been received in full.
    bool WaitForBattery() {
        std::vector<BYTE> r;
        while (!(level_ >= 0 && replyDone_)) {
            if (!ReadFrame(r, Remaining())) break;
        }
        return level_ >= 0;
    }

    int level() const { return level_; }
    bool charging() const { return flags_ >= 0 && (flags_ & 0x10) != 0; }

private:
    int Remaining() const {
        LONGLONG left = (LONGLONG)end_ - (LONGLONG)GetTickCount64();
        return left > 0 ? (int)left : 0;
    }

    bool SendFrame(const std::vector<BYTE>& f) {
        std::vector<BYTE> r;
        while (Remaining() > 0) {
            if (!d_.Write(f)) return false;
            ULONGLONG resendAt = GetTickCount64() + kHeroResendMs;
            for (;;) {
                LONGLONG wait = std::min<LONGLONG>((LONGLONG)resendAt - (LONGLONG)GetTickCount64(), Remaining());
                if (wait <= 0) break;
                if (!ReadFrame(r, (int)wait)) {
                    if (ioError_) return false;
                    break;
                }
                if (IsAckFor(r, f)) return true;
            }
        }
        return false;
    }

    // Reads one HERO frame, acknowledges keyboard data/trailer frames and picks up the battery.
    // Returns false on timeout or I/O error.
    bool ReadFrame(std::vector<BYTE>& r, int waitMs) {
        for (;;) {
            if (waitMs <= 0) return false;
            ULONGLONG before = GetTickCount64();
            int n = d_.Read(r, waitMs);
            int took = (int)(GetTickCount64() - before);
            // A read that fails at once is an I/O error (receiver unplugged), not a timeout: stop.
            if (n < 0 && took + 20 < waitMs) {
                ioError_ = true;
                return false;
            }
            if (n < 0) return false;
            waitMs -= took;
            if (n < 20 || r[0] != kHeroId || r[1] != kHeroMagic) continue;  // unrelated report
            BYTE type = r[4] & 0x7F;
            if (type == kHeroData) {
                if (r[19] != SumRange(r, 1, 19)) continue;  // damaged: no ACK, the keyboard resends
                d_.Write(HeroAck(r));
                if ((r[3] & 0x7F) == 1) Inspect(r);
            } else if (type == kHeroTrailerDev) {
                d_.Write(HeroAck(r));
                if (inReply_) replyDone_ = true;
                inReply_ = false;
            }
            return true;
        }
    }

    // First data frame of a keyboard message: payload starts at byte 5.
    void Inspect(const std::vector<BYTE>& r) {
        inReply_ = false;
        if (r[5] == 0x87 && r[11] >= 1 && r[11] <= 100) {  // reply to our request
            level_ = r[11];
            flags_ = r[12];
            inReply_ = true;
        } else if (r[5] == 0xFE && r[6] == 0x05 && r[7] >= 1 && r[7] <= 100 && level_ < 0) {
            level_ = r[7];  // pushed by the keyboard on its own; keep waiting for the real reply
            flags_ = r[8];
        }
    }

    HidDev& d_;
    ULONGLONG end_;
    int level_ = -1, flags_ = -1;  // flags: the byte after the level, 0x10 while charging
    bool inReply_ = false, replyDone_ = false, ioError_ = false;
};

bool QueryHeroBattery(HidDev& d, int& level, bool& charging) {
    std::vector<BYTE> msg(56, 0);
    msg[0] = 0x09;
    msg[1] = 0x87;  // battery
    msg[4] = 0x01;
    d.Flush();
    HeroLink link(d);
    if (!link.SendMessage(msg)) return false;
    if (!link.WaitForBattery()) return false;
    level = link.level();
    charging = link.charging();
    return true;
}

// Other keyboards share these receiver ids: the Redragon K673 comes on 3554:FA09 as well, ignores
// these frames, and every request wakes it right after it has gone to sleep (BatteryHub issue #191). A
// receiver that has never answered since it was plugged in is therefore asked less and less often
// once it has stayed silent for a while (5, 10, 20, 40 minutes, then hourly). One answer brings
// back the normal per-poll query; unplugging the receiver starts over.
struct ReceiverState {
    bool answered = false;
    int misses = 0, backoffs = 0;
    ULONGLONG firstMiss = 0, nextTry = 0;
};
constexpr int kMissesBeforeBackoff = 3;
constexpr ULONGLONG kBackoffAfterMs = 5 * 60 * 1000;  // keep asking for 5 minutes: the keyboard may be switched on late
constexpr ULONGLONG kFirstBackoffMs = 5 * 60 * 1000;
constexpr ULONGLONG kMaxBackoffMs = 60 * 60 * 1000;

// --- SC580 / SC580X mouse (cable 088D:062E, receiver 089D:062F) ---

struct MouseId {
    USHORT vid, pid;
    bool cable;
};
const MouseId kSc580[] = { { 0x088D, 0x062E, true }, { 0x089D, 0x062F, false } };

constexpr BYTE kScGetInfo = 0x30;
constexpr BYTE kScOk = 0, kScBusy = 1, kScOffline = 2, kScDataError = 3;
constexpr int kScDeadlineMs = 1000;  // the cable answers within a few ms, the receiver within ~100 ms
constexpr int kScResendMs = 250;

enum class ScResult { Ok, Offline, Failed };

// Sends 30 00 01 00 ... and waits for an OK reply, resending on busy / stale replies within one deadline.
ScResult Sc580Info(HidDev& d, std::vector<BYTE>& data) {
    std::vector<BYTE> req(33, 0);  // report id 0 + 32-byte payload; the checksum over empty data is 0
    req[1] = kScGetInfo;
    req[3] = 0x01;
    const ULONGLONG end = GetTickCount64() + kScDeadlineMs;
    auto left = [&] { return (int)std::max<LONGLONG>((LONGLONG)end - (LONGLONG)GetTickCount64(), 0); };
    d.Flush();
    std::vector<BYTE> r;
    while (left() > 0) {
        if (!d.Write(req)) return ScResult::Failed;
        ULONGLONG resendAt = GetTickCount64() + kScResendMs;
        bool resend = false;
        while (!resend) {
            int wait = (int)std::min<LONGLONG>((LONGLONG)resendAt - (LONGLONG)GetTickCount64(), left());
            if (wait <= 0) break;
            ULONGLONG before = GetTickCount64();
            int n = d.Read(r, wait);
            // A read that fails at once is an I/O error (device unplugged), not a timeout: stop.
            if (n < 0 && (int)(GetTickCount64() - before) + 20 < wait) return ScResult::Failed;
            if (n < 32) continue;
            if (r[0] == 0xD1 || r[0] == 0xD2) continue;  // pushed power / DPI notifications
            if (r[0] != kScGetInfo) {                   // the receiver's reply to an earlier request
                resend = true;
                continue;
            }
            switch (r[1]) {
            case kScOk:
                if (r[31] != SumRange(r, 4, 31)) continue;
                data.assign(r.begin() + 4, r.begin() + 31);
                return ScResult::Ok;
            case kScOffline:
                return ScResult::Offline;
            case kScBusy:
                Sleep((DWORD)std::min(300, left()));
                resend = true;
                break;
            case kScDataError:
            default:
                resend = true;
                break;
            }
        }
    }
    return ScResult::Failed;
}

void PollSc580(PollContext& ctx) {
    const std::wstring key = L"aula:sc580";  // one entry when the mouse charges on the cable next to its receiver
    for (const auto& m : kSc580) {
        if (ctx.IsClaimed(m.vid, m.pid)) continue;
        bool listed = false;
        for (const auto& o : ctx.out) listed |= o.key == key;
        if (listed) {  // the cable answered first: leave the receiver alone
            ctx.Claim(m.vid, m.pid);
            continue;
        }
        for (const HidColl* c : ctx.Find(m.vid, m.pid, [](const HidColl& c) {
                 return c.page() == 0xFF02 && c.usage() == 0x0000 && c.outLen() >= 33 && c.inLen() >= 33;
             })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            std::vector<BYTE> data;
            ScResult res = Sc580Info(d, data);
            if (res == ScResult::Failed) continue;
            ctx.Claim(m.vid, m.pid);
            // The receiver answers status 2 (and pushes D1 00) as soon as the mouse dozes (seen 20-60 s after
            // it was last moved) or is switched off, and status 0 again right after it wakes. That is reported as an
            // asleep entry so the tray keeps the last level: leaving it out made the mouse disappear once
            // graceSec ran out, e.g. after the PC spent longer than that in Modern Standby.
            bool offline = res == ScResult::Offline || data[10] == 0;
            if (!offline && data[9] > 100) break;
            DeviceStatus s;
            s.key = key;
            s.name = L"AULA SC580";
            s.kind = DeviceKind::Mouse;
            s.via = m.cable ? L"USB cable" : L"2.4 GHz receiver";
            if (offline) {
                s.asleep = true;
            } else if (data[8] == 1) {
                // While charging the mouse reports a fixed 100 (seen going 89 -> 100 the moment the cable
                // went in, and back to 94 when it came out), so the level is unknown: the tray shows the
                // last real level with the charging mark. Charge state 2 (full) keeps its 100.
                s.charging = true;
            } else {
                s.percent = data[9];
            }
            s.graceSec = 1800;  // only used when the receiver stops answering altogether
            ctx.out.push_back(s);
            break;
        }
    }
}

}  // namespace

void PollAula(PollContext& ctx) {
    PollSc580(ctx);

    static ReceiverState states[std::size(kReceivers)];
    for (size_t i = 0; i < std::size(kReceivers); i++) {
        USHORT vid = kReceivers[i].vid, pid = kReceivers[i].pid;
        ReceiverState& st = states[i];
        if (ctx.Find(vid, pid, [](const HidColl&) { return true; }).empty()) st = ReceiverState();  // unplugged
        if (ctx.IsClaimed(vid, pid)) continue;
        if (!st.answered && st.nextTry && GetTickCount64() < st.nextTry) continue;
        bool tried = false, answered = false;
        if (IsAppleId(vid, pid) && !HasMchoseLayout(ctx, vid, pid)) continue;  // a SONiX dongle
        for (const HidColl* c : ctx.Find(vid, pid, IsByCollection)) {
            HidDev d;
            if (!d.Open(*c)) continue;
            // The generic receiver names carry a model code (M HUB asks no other 3554 / 41E4 device).
            std::wstring product = HidProduct(*c);
            bool generic = product.find(L"2.4G Wireless Receiver") != std::wstring::npos ||
                           product.find(L"MCHOSE 2.4G Wireless") != std::wstring::npos;
            // M HUB names a 05AC:024F keyboard from its product string ("K87", "K99"), so ask for the
            // model code there whatever the name is.
            const wchar_t* model = generic || IsAppleId(vid, pid) ? IdentifyModel(d) : nullptr;
            bool mchose = vid == 0x41E4 || IsAppleId(vid, pid) || model != nullptr;
            std::vector<BYTE> r;
            tried = true;
            // Byte 2 alternates 00 / 01 on resends; M HUB sends 01, the AULA references 00.
            if (!Exchange(d, 0x4A, r, 4000)) continue;
            int level = r[5];
            if (level < 1 || level > 100) continue;
            answered = true;
            DeviceStatus s;
            s.key = L"aula:" + Hex4(vid) + L":" + Hex4(pid);
            if (model)
                s.name = model;
            else if (const wchar_t* fallback = FallbackName(vid, pid))
                s.name = fallback;
            else if (IsAppleId(vid, pid) && !generic && !product.empty())
                s.name = product;  // a product string that names the keyboard, as M HUB's getDevName uses
            else
                s.name = mchose ? L"MCHOSE wireless keyboard" : L"AULA wireless keyboard";
            s.kind = DeviceKind::Keyboard;
            s.via = L"2.4 GHz receiver";
            s.charging = (r[6] >> 4) == 1;  // high nibble: AULA's 0x10 cable flag, M HUB's chargeStatus
            // With the cable in, the level stays where it was when charging began (an F84 read 17% for as
            // long as it was wired), so it is not shown: the last known level is kept with the charging
            // mark. 100 with the cable in is shown, as fully charged. The G98 V2 (41E4:2004) answers a
            // fixed 50 for the whole charge.
            if (!s.charging || level == 100) s.percent = level;
            // An idle keyboard sometimes misses the 4 s deadline (4 of 15 polls on an F75 that was awake);
            // keep the last value instead of dropping the keyboard until the next poll.
            s.graceSec = 1800;
            ctx.Add(s, vid, pid);
            break;
        }
        if (answered) {
            st.answered = true;
        } else if (tried && !st.answered) {
            ULONGLONG now = GetTickCount64();
            if (!st.misses++) st.firstMiss = now;
            if (st.misses >= kMissesBeforeBackoff && now - st.firstMiss >= kBackoffAfterMs) {
                int doublings = std::min(st.backoffs++, 4);
                st.nextTry = now + std::min(kFirstBackoffMs << doublings, kMaxBackoffMs);
            }
        }
    }

    for (auto [vid, pid] : ctx.Products(0x372E)) {
        if (pid != 0x106C) continue;  // HERO 68 Air "8K Wireless Receiver"; other 372E products are unknown
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) {
                 return c.page() == 0xFF60 && c.usage() == 0x0061 && c.outLen() >= 20 && c.inLen() >= 20;
             })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            int level = -1;
            bool charging = false;
            if (!QueryHeroBattery(d, level, charging)) continue;
            DeviceStatus s;
            s.key = L"aula:" + Hex4(vid) + L":" + Hex4(pid);
            s.name = L"AULA wireless keyboard";
            s.kind = DeviceKind::Keyboard;
            s.via = L"2.4 GHz receiver";
            s.percent = level;
            s.charging = charging;
            ctx.Add(s, vid, pid);
            break;
        }
    }
}

}

void PollAula(PollContext& ctx) { wb_driver_aula::PollAula(ctx); }

namespace wb_driver_aula_headset {
// AULA A7Pro 2.4 GHz receiver (38A6:0001, interface 0, FF90:0001, 64-byte reports).
// AULA Audio Center 1.0.1.0 sends the read-only battery query 55 65 01, padded with zeros.
// Verified on hardware via interrupt I/O. Reply bytes 2/3 are battery percent and power state:
// 00 with the cable connected, 02 on battery. At 100% with the cable connected the charge light is
// off, so 00 identifies external power rather than active charging; it is not reported as charging at 100%.
namespace {

constexpr USHORT kVid = 0x38A6, kPid = 0x0001;
constexpr BYTE kReport = 0x55, kBattery = 0x65;
constexpr int kReportLength = 64;

bool IsBatteryCollection(const HidColl& c) {
    return c.iface == 0 && c.page() == 0xFF90 && c.usage() == 0x0001 &&
           c.inLen() == kReportLength && c.outLen() == kReportLength && c.featLen() == 0;
}

bool ReadBattery(const HidColl& c, int& percent, bool& externalPower) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    const ULONGLONG deadline = GetTickCount64() + 750;
    if (!d.Write({kReport, kBattery, 0x01}, 200)) return false;

    std::vector<BYTE> r;
    for (ULONGLONG now = GetTickCount64(); now < deadline; now = GetTickCount64()) {
        if (d.Read(r, static_cast<int>(deadline - now)) < 0) break;
        if (r.size() != kReportLength || r[0] != kReport || r[1] != kBattery || r[2] > 100 ||
            (r[3] != 0x00 && r[3] != 0x02))
            continue;
        percent = r[2];
        externalPower = r[3] == 0x00;
        return true;
    }
    return false;
}

}  // namespace

void PollAulaHeadset(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kPid)) return;
    for (const HidColl* c : ctx.Find(kVid, kPid, IsBatteryCollection)) {
        // AULA also uses this VID:PID and collection layout for the A700 (BatteryHub issue #3436).
        if (HidProduct(*c) != L"AULA-A7Pro") continue;
        int percent = -1;
        bool externalPower = false;
        if (!ReadBattery(*c, percent, externalPower)) continue;

        DeviceStatus s;
        s.key = L"aula:a7pro";
        s.name = L"AULA A7Pro";
        s.kind = DeviceKind::Headset;
        s.via = L"2.4 GHz receiver";
        s.percent = percent;
        s.charging = externalPower && percent < 100;
        ctx.Add(s, kVid, kPid);
        break;
    }
}

}

void PollAulaHeadset(PollContext& ctx) { wb_driver_aula_headset::PollAulaHeadset(ctx); }
namespace wb_driver_aula_mouse {
// AULA X9 Ultra, verified on receiver 320F:22A0, FF1C:0092, 64-byte reports.
// This receiver ID is shared with V9 mice, so do not infer the model from the ID.
// The AULA X9 on receiver 320F:22BA has the same collection, untested.
// Protocol reference: https://github.com/HeyOkay/HaloBattery/issues/325 and
// https://github.com/ahmedkhursheed23/HaloBattery/blob/main/providers/lofree.py
// Independently verified: START 01, battery 1A, END 02, report ID 04.
// Battery reply byte 8 = percent, byte 9 = 0 battery / 1 charging / 2 full.
// The receiver caches the level. A pushed AA link-down frame marks it asleep;
// lack of a heartbeat is NOT proof of disconnection. Zero is an uninitialised cache.
// Only read-state transactions; no settings, pairing or firmware commands.

namespace AulaMouseProtocol {
inline std::vector<unsigned char> Request(unsigned char cmd) {
    std::vector<unsigned char> r(64, 0);
    r[0] = 4;
    r[3] = cmd;
    return r;
}
inline bool IsHeartbeat(const std::vector<unsigned char>& r) {
    return r.size() >= 9 && r[0] == 4 && r[1] == 0xAA && r[2] == 0 && r[3] == 0xAA &&
           (r[8] == 0 || r[8] == 0xFF);
}
inline bool IsReply(const std::vector<unsigned char>& r, unsigned char cmd) {
    return r.size() >= 8 && r[0] == 4 && r[1] == 0 && r[2] == 0 && r[3] == cmd &&
           r[4] == 0 && r[5] == 0 && r[6] == 0 && r[7] == 0;
}
inline bool ParseBattery(const std::vector<unsigned char>& r, int& percent, bool& charging) {
    if (r.size() < 10 || !IsReply(r, 0x1A) || r[8] == 0 || r[8] > 100 || r[9] > 2) return false;
    percent = r[8];
    charging = r[9] != 0;
    return true;
}
}  // namespace AulaMouseProtocol

namespace {
constexpr USHORT kVid = 0x320F;
struct Receiver { USHORT pid; const wchar_t* product; const wchar_t* name; const wchar_t* key; };
constexpr Receiver kReceivers[] = {
    { 0x22A0, L"AULA-8K Dongle", L"AULA wireless mouse (X9 / V9)", L"aula_mouse:320F:22A0" },
    { 0x22BA, L"AULA-X9", L"AULA X9", L"aula_mouse:320F:22BA" },
};

bool WaitReply(HidDev& d, BYTE cmd, ULONGLONG end, std::vector<BYTE>& reply, bool& linkDown) {
    while (GetTickCount64() < end) {
        const LONGLONG left = (LONGLONG)end - (LONGLONG)GetTickCount64();
        if (left <= 0) break;
        std::vector<BYTE> r;
        int n = d.Read(r, left > 100 ? 100 : (int)left);
        if (n == HidDev::kReadError) break;
        if (n < 0) continue;
        if (AulaMouseProtocol::IsHeartbeat(r)) {
            linkDown = r[8] == 0;
            continue;
        }
        if (AulaMouseProtocol::IsReply(r, cmd) && (cmd != 0x1A || r.size() >= 10)) {
            reply = std::move(r);
            return true;
        }
    }
    return false;
}

bool ReadBattery(const HidColl& c, int& percent, bool& charging, bool& linkDown) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    // Entire transaction, including cleanup, is bounded to one second.
    const ULONGLONG end = GetTickCount64() + 1000;
    std::vector<BYTE> reply;
    if (!d.Write(AulaMouseProtocol::Request(1), 150)) return false;
    bool started = WaitReply(d, 1, end - 550, reply, linkDown);
    bool valid = false;
    if (started && d.Write(AulaMouseProtocol::Request(0x1A), 150) &&
        WaitReply(d, 0x1A, end - 200, reply, linkDown)) {
        valid = AulaMouseProtocol::ParseBattery(reply, percent, charging);
    }
    // End even after a missing acknowledgement, to leave no transaction open.
    if (d.Write(AulaMouseProtocol::Request(2), 100))
        WaitReply(d, 2, end, reply, linkDown);
    return valid;
}
}  // namespace

void PollAulaMouse(PollContext& ctx) {
    for (const Receiver& receiver : kReceivers) {
        if (ctx.IsClaimed(kVid, receiver.pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, receiver.pid, [](const HidColl& c) {
                 return c.iface == 1 && c.page() == 0xFF1C && c.usage() == 0x0092 &&
                        c.inLen() == 64 && c.outLen() == 64;
             })) {
            if (HidProduct(*c) != receiver.product) continue;
            DeviceStatus s;
            s.key = receiver.key;
            s.name = receiver.name;
            s.kind = DeviceKind::Mouse;
            s.via = L"2.4 GHz receiver";
            s.graceSec = 1800;
            bool linkDown = false;
            int percent = -1;
            bool charging = false;
            if (ReadBattery(*c, percent, charging, linkDown) && !linkDown) {
                s.percent = percent;
                s.charging = charging;
            } else {
                s.asleep = true;
            }
            ctx.Add(s, kVid, receiver.pid);
            break;
        }
    }
}

}

void PollAulaMouse(PollContext& ctx) { wb_driver_aula_mouse::PollAulaMouse(ctx); }
namespace wb_driver_bloody {
// Bloody Wireless M-Esport mice (R72 / R73 / R76 / R77 series, VID 1956). Protocol and model table from the vendor's
// editor (Bloody Wireless M-Esport Editor, ESAPI.dll and VendorConfig.ini). Read on an R72 Ultra over its receiver
// (1956:3031) by BatteryHub; the cables and the charging flags are untested.
//  * Command collection FF02:0001: 9-byte feature report, 65-byte input reports. The 8 bytes after the report id sum
//    to FF.
//      80 ... 7F       firmware version; input reply [80] [fw hi] [fw lo] [00] [model id] [linked] ...
//      80 FF ... 80    sends the current status as a burst of input reports on the other collection
//  * Status collection FF01:0001: 8-byte input reports with id 06:
//      06 56 [level %, FF = unknown] [charging] ...
//      06 58 [charging on the dock] ...
//      06 55 BB ...    end of the burst
namespace {

constexpr USHORT kVid = 0x1956;
constexpr USHORT kReceivers[] = {
    0x3031,  // R72 / R73 / R76 / R77
    0x3064,  // R72 / R73 Duo, +60E
    0x3088,  // R72 / R73 / R76 Duo3
    0x2088,  // R73-61F
};

struct Model {
    BYTE id;
    USHORT cablePid;
    const wchar_t* name;
};
constexpr Model kModels[] = {
    { 0x01, 0x3065, L"Bloody R72 Ultra" },
    { 0x02, 0x3066, L"Bloody R72 Pro" },
    { 0x03, 0x3067, L"Bloody R73 Ultra" },
    { 0x04, 0x3068, L"Bloody R73 Pro" },
    { 0x0B, 0x3046, L"Bloody R72 Ultra Duo" },
    { 0x0C, 0x3047, L"Bloody R72 Pro Duo" },
    { 0x0F, 0x3050, L"Bloody R73 Ultra Duo" },
    { 0x10, 0x3051, L"Bloody R73 Pro Duo" },
    { 0x15, 0x3078, L"Bloody R72 Ultra Duo3" },
    { 0x16, 0x3079, L"Bloody R72 Pro Duo3" },
    { 0x17, 0x3080, L"Bloody R73 Ultra Duo3" },
    { 0x18, 0x3081, L"Bloody R73 Pro Duo3" },
    { 0x19, 0x3117, L"Bloody R76 Ultra Duo3" },
    { 0x1A, 0x3118, L"Bloody R76 Pro Duo3" },
    { 0x1C, 0x3154, L"Bloody R72A2 Ultra" },
    { 0x32, 0x3082, L"Bloody R72 Ultra3" },
    { 0x33, 0x3083, L"Bloody R72 Pro3" },
    { 0x34, 0x3084, L"Bloody R73 Ultra3" },
    { 0x35, 0x3085, L"Bloody R73 Pro3" },
    { 0x36, 0x3115, L"Bloody R76 Ultra3" },
    { 0x37, 0x3116, L"Bloody R76 Pro3" },
    { 0x38, 0x3139, L"Bloody R77 Ultra3" },
    { 0x40, 0x2149, L"Bloody R73-61F Ultra" },
    { 0x41, 0x2150, L"Bloody R73-61F Pro" },
    { 0x42, 0x1149, L"Bloody R72 Ultra+60E" },
    { 0x43, 0x1150, L"Bloody R72 Pro+60E" },
    { 0x44, 0x3165, L"Bloody R72 Ultra3" },
    { 0x45, 0x3172, L"Bloody R72 Ultra Duo" },
};

// Asks the receiver for its mouse. False when it doesn't answer.
bool QueryMouse(HidDev& d, BYTE& modelId, bool& linked) {
    d.Flush();
    if (!d.SetFeature({ 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F })) return false;
    const ULONGLONG end = GetTickCount64() + 250;
    std::vector<BYTE> r;
    for (;;) {
        const int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0 || d.Read(r, left) < 0) return false;
        if (r.size() < 6 || r[0] != 0x80) continue;
        modelId = r[4];
        linked = r[5] != 0;
        return true;
    }
}

// Requests a status burst and reads it for up to 500 ms. False when it holds no level.
bool ReadStatus(HidDev& command, HidDev& status, int& percent, bool& charging) {
    status.Flush();
    if (!command.SetFeature({ 0x00, 0x80, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80 })) return false;
    const ULONGLONG end = GetTickCount64() + 500;
    bool battery = false, cable = false, dock = false;
    std::vector<BYTE> r;
    for (;;) {
        const int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0 || status.Read(r, left) < 0) break;
        if (r.size() < 4 || r[0] != 0x06) continue;
        if (r[1] == 0x56) {
            battery = true;
            if (r[2] <= 100) {
                percent = r[2];
                cable = r[3] != 0;
            }
        } else if (r[1] == 0x58) {
            dock = r[2] != 0;
        } else if (r[1] == 0x55 && r[2] == 0xBB && battery) {
            break;
        }
    }
    charging = cable || dock;
    return percent >= 0;
}

// `model` is the mouse on its cable, or null for a receiver.
void PollProduct(PollContext& ctx, USHORT pid, const Model* model) {
    if (ctx.IsClaimed(kVid, pid)) return;
    auto commands = ctx.Find(kVid, pid, [](const HidColl& c) {
        return c.page() == 0xFF02 && c.usage() == 0x0001 && c.featLen() == 9 && c.inLen() == 65;
    });
    auto statuses = ctx.Find(kVid, pid, [](const HidColl& c) {
        return c.page() == 0xFF01 && c.usage() == 0x0001 && c.inLen() == 8;
    });
    if (commands.empty() || statuses.empty()) return;
    HidDev command, status;
    if (!command.Open(*commands[0]) || !status.OpenReadOnly(*statuses[0])) return;

    const bool cable = model != nullptr;
    if (!cable) {
        BYTE id = 0;
        bool linked = false;
        if (!QueryMouse(command, id, linked)) return;
        ctx.Claim(kVid, pid);
        if (!linked) return;  // the mouse is asleep or off
        for (const Model& m : kModels)
            if (m.id == id) model = &m;
    }

    DeviceStatus s;
    s.key = L"bloody:" + Hex4(model ? model->cablePid : pid);  // the same for a mouse on its receiver and its cable
    for (const DeviceStatus& o : ctx.out)
        if (o.key == s.key) return;  // listed on its cable
    if (!ReadStatus(command, status, s.percent, s.charging)) return;
    s.name = model ? model->name : L"Bloody wireless mouse";
    s.kind = DeviceKind::Mouse;
    s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
    s.graceSec = 1800;
    ctx.Add(s, kVid, pid);
}

}  // namespace

void PollBloody(PollContext& ctx) {
    if (ctx.Products(kVid).empty()) return;
    for (const Model& m : kModels) PollProduct(ctx, m.cablePid, &m);
    for (USHORT pid : kReceivers) PollProduct(ctx, pid, nullptr);
}

}

void PollBloody(PollContext& ctx) { wb_driver_bloody::PollBloody(ctx); }
namespace wb_driver_cherry {
// CHERRY MX 3.0S Wireless on its 2.4 GHz dongle (USB 046A:00EA, "MX 3.0S Dongle") or on the USB
// cable (046A:00E3, "MX 3.0S Wireless Keyboard"). Over Bluetooth Windows' own level is used instead.
// CHERRY MX-LP 2.1 Compact Wireless uses the same query on its 2.4 GHz dongle (046A:01B7)
// and USB cable (046A:01B2).
//
// The PIXIU 75 receiver (01E4) is the one BatteryWatch verified. The other dongles and cables in kModels come from
// BatteryHub device requests that show the same FF1C:0092 64-byte collection; not tested on hardware.
//
// Both expose a 64-byte vendor channel on usage page FF1C, usage 0092 (a second FF1C:0092
// collection with 9-byte reports is not used). The framing and the battery command come from the
// community tool B1Chat/BatteryWatch (MIT), which verified them on the CHERRY PIXIU 75 receiver
// (046A:01E4); the CHERRY MX 3.0S Wireless uses the same usage page, usage and report size.
//
//   frame:  [0] report ID 4, [1..2] checksum (LE) = sum(bytes[3..end]) & 0xFFFF, [3] type, [4..] payload
//   query:  type 0x1A, payload 03 00 00 55 (read-only status request)
//   reply:  [0] 4, [3] 0x1A, [8] battery percent, [9] non-zero while USB powered
//
// On a real MX-LP 2.1 receiver, an acknowledgement (type 0xAA) preceded the status reply (type 0x1A),
// which contained 0x21 in byte 8 (33%). The MX 3.0S receiver was also verified on hardware.
// The MX-LP 2.1 cable returned the same level and set byte 9 to 0x01 while USB powered.
// The MX 3.0S cable (00E3) uses the same channel layout and is assumed to answer the same query.

namespace {

constexpr USHORT kVid = 0x046A;  // CHERRY
constexpr USHORT kPage = 0xFF1C;
constexpr USHORT kUsage = 0x0092;
constexpr size_t kLen = 64;  // report length including the report ID
constexpr BYTE kReportId = 0x04;
constexpr BYTE kStatusType = 0x1A;

struct Model {
    const wchar_t* key;
    const wchar_t* name;
    USHORT receiverPid;
    USHORT cablePid;
};
constexpr Model kModels[] = {
    { L"cherry:mx30s", L"CHERRY MX 3.0S Wireless", 0x00EA, 0x00E3 },
    { L"cherry:mxlp21", L"CHERRY MX-LP 2.1 Compact Wireless", 0x01B7, 0x01B2 },
    { L"cherry:pixiu75", L"CHERRY PIXIU 75", 0x01E4, 0 },
    { L"cherry:pixiu75p", L"CHERRY PIXIU 75 Pokemon", 0x01F9, 0 },
    { L"cherry:pixiu98", L"CHERRY PIXIU 98", 0x01E8, 0 },
    { L"cherry:mx83", L"CHERRY MX 8.3", 0x01DB, 0x01DA },
    { L"cherry:mx82", L"CHERRY MX 8.2 TKL Wireless", 0x00EC, 0x00E5 },
    { L"cherry:mx82xaga", L"CHERRY MX 8.2 Xaga TKL Wireless", 0x01C3, 0x01C2 },
    { L"cherry:mx20s", L"CHERRY MX 2.0S Wireless", 0x01AC, 0 },
    { L"cherry:mx20spro", L"CHERRY MX 2.0S Pro", 0x01E0, 0 },
    { L"cherry:mx30sp", L"CHERRY MX 3.0S Pokemon", 0x01CF, 0x01CE },
    { L"cherry:mx30spro", L"CHERRY MX 3.0S Pro RGB Wireless", 0x0305, 0 },
    { L"cherry:mx101", L"CHERRY MX 10.1", 0x01F1, 0 },
};

struct Transport {
    USHORT pid;
    const wchar_t* via;
};

// The one and only frame this driver ever sends.
std::vector<BYTE> BuildQuery() {
    std::vector<BYTE> f(kLen, 0);
    f[0] = kReportId;
    f[3] = kStatusType;
    f[4] = 0x03;
    f[7] = 0x55;
    unsigned sum = 0;
    for (size_t i = 3; i < f.size(); ++i) sum += f[i];
    f[1] = (BYTE)(sum & 0xFF);
    f[2] = (BYTE)((sum >> 8) & 0xFF);
    return f;
}

bool IsStatusReply(const std::vector<BYTE>& r) { return r.size() >= 10 && r[0] == kReportId && r[3] == kStatusType; }

}  // namespace

// Sends the status query on one collection. Returns false when nothing usable answered.
static bool Query(const HidColl& c, std::vector<BYTE>& reply) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    const std::vector<BYTE> query = BuildQuery();

    // The dongle only answers while the keyboard is awake: two tries, well under a second in all.
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!d.Write(query, 300)) return false;
        const ULONGLONG end = GetTickCount64() + 400;
        for (;;) {
            const LONGLONG left = (LONGLONG)end - (LONGLONG)GetTickCount64();
            if (left <= 0) break;
            std::vector<BYTE> r;
            if (d.Read(r, (int)left) < 0) break;
            if (IsStatusReply(r)) {
                reply = std::move(r);
                return true;
            }
        }
    }
    return false;
}

static void PollCherryXtrfy(PollContext& ctx);  // Cherry XTRFY 1K Mouse Receiver, below

static void PollCherryKeyboard(PollContext& ctx, const Model& model) {
    // Prefer the cable when available and report at most one entry for this model.
    const Transport transports[] = {
        { model.cablePid, L"USB cable" },
        { model.receiverPid, L"2.4 GHz receiver" },
    };
    for (const Transport& transport : transports) {
        if (!transport.pid || ctx.IsClaimed(kVid, transport.pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, transport.pid, [](const HidColl& c) {
                 return c.page() == kPage && c.usage() == kUsage && c.inLen() == kLen && c.outLen() == kLen;
             })) {
            std::vector<BYTE> reply;
            if (!Query(*c, reply)) continue;  // keyboard off or asleep: show nothing (last value is kept for a while)

            DeviceStatus s;
            s.key = model.key;
            s.name = model.name;
            s.kind = DeviceKind::Keyboard;
            s.via = transport.via;
            if (reply[8] <= 100) {
                s.percent = reply[8];
                s.charging = reply[9] != 0;  // USB powered, i.e. plugged in
            } else {
                s.asleep = true;  // answered without a usable level
            }
            s.graceSec = 1800;  // the dongle stops answering while the keyboard sleeps
            ctx.Add(s, kVid, transport.pid);
            return;
        }
    }
}

void PollCherry(PollContext& ctx) {
    for (const Model& model : kModels) PollCherryKeyboard(ctx, model);
    PollCherryXtrfy(ctx);
}

// ---------------------------------------------------------------------------
// Cherry XTRFY 1K Mouse Receiver (046A:0330) and the mouse paired to it.
//
// The receiver exposes a 17-byte vendor channel on usage page FF02, usage 0002 (in 17 / out 17).
// It speaks the shared CompX framing also used by the Corsair Sabre V2 Pro (1B1C:2B2A) and the
// Areson receivers: 17-byte frames, report ID 08, checksum = 0x55 - sum of the first 16 bytes.
// Two read-only commands are sent, nothing else:
//   query:  [08][cmd][00 ...][checksum]
//     03 = link status -> [6] non-zero while the mouse is connected
//     04 = GetPower    -> [6] percent, [7] charging, [8..9] millivolts (big endian)
//   reply:  arrives on the same collection.
// Captured live from a Cherry XTRFY 1K Mouse Receiver with the mouse at 95% / 4084 mV:
//   08 04 00 00 00 02 5f 00 0f f4 00 00 00 00 00 00 e5
namespace {

constexpr USHORT kXtrfyPid = 0x0330;
constexpr size_t kXtrfyLen = 17;
constexpr BYTE kXtrfyReportId = 0x08;
constexpr BYTE kXtrfyLink = 0x03;
constexpr BYTE kXtrfyPower = 0x04;

std::vector<BYTE> XtrfyQuery(BYTE cmd) {
    std::vector<BYTE> f(kXtrfyLen, 0);
    f[0] = kXtrfyReportId;
    f[1] = cmd;
    unsigned sum = 0;
    for (size_t i = 0; i + 1 < f.size(); ++i) sum += f[i];
    f[kXtrfyLen - 1] = (BYTE)(0x55 - sum);
    return f;
}

bool XtrfyChecksumOk(const std::vector<BYTE>& r) {
    if (r.size() != kXtrfyLen) return false;
    unsigned sum = 0;
    for (size_t i = 0; i + 1 < r.size(); ++i) sum += r[i];
    return (BYTE)(0x55 - sum) == r[kXtrfyLen - 1];
}

// One command/reply exchange on the FF02:0002 collection. Fills `r` when a well-formed reply to
// exactly this command arrived.
bool XtrfyExchange(HidDev& d, BYTE cmd, std::vector<BYTE>& r) {
    d.Flush();
    if (!d.Write(XtrfyQuery(cmd), 300)) return false;
    const ULONGLONG end = GetTickCount64() + 500;
    for (;;) {
        const LONGLONG left = (LONGLONG)end - (LONGLONG)GetTickCount64();
        if (left <= 0) return false;
        std::vector<BYTE> frame;
        if (d.Read(frame, (int)left) < 0) return false;
        if (frame.size() == kXtrfyLen && frame[0] == kXtrfyReportId && frame[1] == cmd && XtrfyChecksumOk(frame)) {
            r = std::move(frame);
            return true;
        }
    }
}

}  // namespace

static void PollCherryXtrfy(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kXtrfyPid)) return;
    for (const HidColl* c : ctx.Find(kVid, kXtrfyPid, [](const HidColl& c) {
             return c.page() == 0xFF02 && c.usage() == 0x0002 && c.inLen() == kXtrfyLen && c.outLen() == kXtrfyLen;
         })) {
        HidDev d;
        if (!d.Open(*c)) return;
        DeviceStatus s;
        std::vector<BYTE> r;
        bool answered = false;
        // Check whether the mouse is switched on and linked before asking it for power.
        if (XtrfyExchange(d, kXtrfyLink, r)) {
            answered = true;
            s.connected = r[6] != 0;
        }
        if ((!answered || s.connected) && XtrfyExchange(d, kXtrfyPower, r)) {
            answered = true;
            s.connected = true;
            if (r[6] <= 100) s.percent = r[6];
            s.charging = r[7] != 0;
            s.millivolts = (r[8] << 8) | r[9];
        } else if (answered && s.connected) {
            s.asleep = true;  // linked, but no usable power reply
        }
        if (!answered) return;  // silent: mouse switched off or asleep; the last value is kept
        if (!s.connected) { ctx.Claim(kVid, kXtrfyPid); return; }
        s.key = L"cherry:xtrfy";
        s.name = L"Cherry XTRFY wireless mouse";
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 1800;  // the UI keeps the last reading, dimmed, while the mouse sleeps
        ctx.Add(s, kVid, kXtrfyPid);
        return;
    }
}

}

void PollCherry(PollContext& ctx) { wb_driver_cherry::PollCherry(ctx); }
namespace wb_driver_coolermaster {
// Cooler Master wireless mice (VID 2516): MM712 (cable 0169) and MM731 (cable 0167). Both pair with
// the same "Cooler Master Mice Dongle" (01B7). Vendor interface 3, usage page FF0A, no report id;
// 32-byte reports on the dongle, 64-byte reports over the cable.
//   Request: [46][81][00] -> status report [47][81][model] ... [10] percent, [11] charging (0 = no),
//            [12] link (0 cable, 1 dongle). The mouse also sends it on its own when the level changes.
//   [2] tells the models apart on the shared dongle: 50 = MM712; 70 seen in an MM731 status report.
//   A sleeping or switched-off mouse does not answer; the last value is kept (graceSec).
// MM712 verified on hardware (2516:01B7). MM731: same protocol family per MM731-Controller; its battery
// bytes and model byte are not verified.
// Protocol: github.com/syntactic-spice/coolermaster-usb-protocol (docs/PROTOCOL.md) and
// github.com/riVFerd/MM731-Controller.
namespace {

const USHORT kDongle = 0x01B7;
const USHORT kMM712Cable = 0x0169;
const USHORT kMM731Cable = 0x0167;

const wchar_t* ModelName(USHORT pid, BYTE model) {
    if (pid == kMM712Cable || (pid == kDongle && model == 0x50)) return L"Cooler Master MM712";
    if (pid == kMM731Cable || (pid == kDongle && model == 0x70)) return L"Cooler Master MM731";
    return L"Cooler Master wireless mouse";
}

// Sends the status request and waits for the 47 81 reply.
bool QueryStatus(HidDev& d, std::vector<BYTE>& r) {
    d.Flush();
    if (!d.Write({ 0x00, 0x46, 0x81, 0x00 })) return false;
    ULONGLONG end = GetTickCount64() + 500;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0 || d.Read(r, left) < 13) return false;
        if (r[0] == 0x47 && r[1] == 0x81) return true;
    }
}

}  // namespace

void PollCoolerMaster(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(0x2516)) {  // sorted: the cable ids come before the dongle
        if (pid != kDongle && pid != kMM712Cable && pid != kMM731Cable) continue;
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) { return c.iface == 3 && c.page() == 0xFF0A; })) {
            HidDev d;
            std::vector<BYTE> r;
            if (!d.Open(*c) || !QueryStatus(d, r)) continue;
            DeviceStatus s;
            s.key = L"coolermaster:" + Hex4(pid);
            s.name = ModelName(pid, r[2]);
            s.kind = DeviceKind::Mouse;
            s.via = r[12] == 0 ? L"USB cable" : L"2.4 GHz receiver";
            if (r[10] >= 1 && r[10] <= 100) s.percent = r[10];
            s.charging = r[11] != 0;
            s.graceSec = 1800;
            // With the cable and the dongle both plugged in the mouse shows up twice; keep one.
            bool dup = false;
            for (auto& o : ctx.out) {
                if (o.name != s.name) continue;
                dup = true;
                o.charging |= s.charging;
            }
            if (dup) ctx.Claim(vid, pid);
            else ctx.Add(s, vid, pid);
            break;
        }
    }
}

}

void PollCoolerMaster(PollContext& ctx) { wb_driver_coolermaster::PollCoolerMaster(ctx); }

namespace wb_driver_corsair {
// Corsair wireless headsets, mice and keyboards (VID 1B1C).
//  * Void / Void Pro / Void Elite / HS70 / HS80 family: output C9 64 -> input report 64: [2] % (bit 7 = mic up),
//    [4] status (0 offline, 1-2 ok, 4-5 charging); the receiver has other input reports too (66 = firmware).
//    From github.com/Sapd/HeadsetControl and Linux's hid-corsair-void.
//  * "Bragi" devices (Virtuoso, Void V2, HS80 MAX, Slipstream mice/keyboards): wire bytes
//    02 <target> 02 <property> = GET; reply [1] source, [2] 02, [3] status (0 ok), [4..7] value LE.
//    Property 0F = battery (0..1000), 10 = charge state (1 charging, 3 full), 12 = product id (as in OpenRGB). Target 08 is the device
//    or receiver itself, 09+ are devices paired to a receiver. GET is read-only; we never switch the
//    device into software mode.
//    Slot routing: https://github.com/ckb-next/ckb-next/blob/master/src/daemon/usb_bragi.c
//    and https://github.com/ckb-next/ckb-next/blob/master/src/daemon/keymap.c (process_input_urb).
//    Requests use 08 | child id; replies identify that child as source 0..7.
//    A receiver holds up to seven children (ids 1-7, targets 09..0F); its property 36 is a bitmask of the
//    connected ones (bit i = child i), as ckb-next's bragi_update_dongle_subdevs reads it. A headset
//    receiver such as the HS80 RGB Wireless (0A6B) can carry a Slipstream mouse in a later slot.
//  * Compx mice (e.g. Corsair Sabre V2 Pro Ultralight Wireless, 1B1C:2B2A):
//    17-byte report ID 08, command 03 = online status, command 04 = battery.
//    Byte 6 = percent, byte 7 = charging, bytes 8-9 = millivolts, byte 16 = checksum.
//    Uses HID collection FF02:0002. Protocol reference: HeyOkay/HaloBattery
//    protocol documentation; shared framing also used by the existing Kysona driver.

namespace {

const USHORT kVoidPids[] = { 0x1B1C, 0x1B27, 0x0A14, 0x0A16, 0x0A17, 0x0A1D, 0x0A1A, 0x1B2A, 0x1B23,
                             0x1B29, 0x0A55, 0x0A51, 0x0A52, 0x0A38, 0x0A4F, 0x0A2B, 0x0A75, 0x0A56 };
// 2B22: the Scimitar Elite Wireless SE on its own USB cable (target 08 = the mouse itself; listed but
// untested on the cable).
// 1BDC / 1BA6: more Slipstream receivers with the same unnumbered GET.
const USHORT kBragiPids[] = { 0x2A08, 0x2A02, 0x0A97, 0x0A64, 0x0A62, 0x0A3E, 0x0A3D, 0x2B00, 0x2B22, 0x1BDC, 0x1BA6 };

// Corsair mice using the Compx battery protocol.
struct CorsairCompxModel { USHORT pid; const wchar_t* name; };
const CorsairCompxModel kCorsairCompxModels[] = {
    { 0x2B2A, L"Corsair Sabre V2 Pro Ultralight" },
    { 0x2B34, L"Corsair Sabre v2 PRO WIRELESS MG" },  // untested
    { 0x2B35, L"Corsair Sabre v2 PRO WIRELESS CF" },  // untested
    { 0x2B28, L"Corsair Sabre v2 Pro Ultralight" },   // untested
};
const CorsairCompxModel* FindCorsairCompxModel(USHORT pid) {
    for (const auto& m : kCorsairCompxModels) if (m.pid == pid) return &m;
    return nullptr;
}

bool Contains(const USHORT* b, size_t n, USHORT v) { return std::find(b, b + n, v) != b + n; }
bool PollVoid(const HidColl& c, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    std::vector<BYTE> r;
    if (!d.Write({ 0xC9, 0x64 })) return false;
    ULONGLONG end = GetTickCount64() + 1000;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0 || d.Read(r, left) < 0) return false;
        if (r.size() >= 5 && r[0] == 0x64) break;
    }
    BYTE st = r[4];
    s.key = L"corsair:" + Hex4(c.pid);
    s.name = HidProduct(c);
    if (s.name.empty()) s.name = L"Corsair wireless headset";
    s.kind = DeviceKind::Headset;
    s.via = L"2.4 GHz receiver";
    s.connected = st != 0;
    s.charging = st == 4 || st == 5;
    if (st == 1 || st == 2 || s.charging) s.percent = Clamp100(r[2] & 0x7F);
    return true;
}
class Bragi {
public:
    explicit Bragi(const HidColl& c) : numbered_(c.outLen() == 64) { ok_ = d_.Open(c); }
    bool ok() const { return ok_; }
    // Returns true and sets `value` on success; `status` holds the reply status (0 = ok, 5 = no such property).
    // Two framings exist. "Prefixed" (older Bragi): 02 <target> 02 <prop>, reply 02 <source> 02 <status> <value>.
    // "Plain" (newer Slipstream receivers such as 1B1C:2B00, e.g. Scimitar Elite SE Wireless):
    // 00 <target> 02 <prop> (report ID 0), reply <source> 02 <status> <value>. The first framing that answers
    // is remembered for this handle.
    bool Get(BYTE target, BYTE prop, unsigned& value, int timeoutMs = 300) {
        if (mode_ != Plain && GetFramed(false, target, prop, value, timeoutMs)) { mode_ = Prefixed; return true; }
        if (mode_ == Prefixed) return false;
        if (GetFramed(true, target, prop, value, timeoutMs)) { mode_ = Plain; return true; }
        return false;
    }
private:
    bool GetFramed(bool plain, BYTE target, BYTE prop, unsigned& value, int timeoutMs) {
        std::vector<BYTE> req;
        if (plain) req = { 0x00, target, 0x02, prop };
        else req = numbered_ ? std::vector<BYTE>{ 0x02, target, 0x02, prop } : std::vector<BYTE>{ 0x00, 0x02, target, 0x02, prop };
        d_.Flush();
        if (!d_.Write(req)) return false;
        BYTE source = target & 0x07;  // receiver = 0, paired slots 09/0A/0B = 1/2/3
        size_t o = plain ? 0 : 1;  // offset of the source byte in the reply
        ULONGLONG end = GetTickCount64() + timeoutMs;
        std::vector<BYTE> r;
        for (;;) {
            int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
            if (left <= 0) return false;
            int n = d_.Read(r, left);
            if (n < 0) return false;
            if ((size_t)n < o + 7) continue;
            if (r[o + 1] != 0x02 || r[o] != source) continue;  // notification or another app's reply
            if (r[o + 2] != 0x00) return false;
            value = r[o + 3] | (r[o + 4] << 8) | (r[o + 5] << 16) | ((unsigned)r[o + 6] << 24);
            return true;
        }
    }
    enum Mode { Unknown, Prefixed, Plain };
    HidDev d_;
    bool numbered_;
    bool ok_ = false;
    Mode mode_ = Unknown;
};

// Devices seen behind a receiver, identified by the product ID they report (property 12).
struct PairedModel { USHORT pid; const wchar_t* name; DeviceKind kind; };
const PairedModel kPairedModels[] = {
    { 0x1B7E, L"Corsair Dark Core RGB Pro SE", DeviceKind::Mouse },  // tested on Slipstream receiver 1BDC
};
// Corsair headsets use product ids 0Axx, newer ones 2Axx (Virtuoso MAX for Xbox 2A01 behind receiver 2A03).
bool IsHeadsetPid(unsigned pid) { return (pid >> 8) == 0x0A || (pid >> 8) == 0x2A; }
const PairedModel* FindPaired(unsigned pid) {
    for (const auto& m : kPairedModels) if (m.pid == pid) return &m;
    return nullptr;
}

constexpr BYTE kPropChildren = 0x36;  // receiver: bitmask of connected children (bit i = child i)

// The targets to ask on a receiver: the children its bitmask names, or children 1-3 when it does not
// answer property 36. Target 08 (the device itself, wired / Bluetooth) is always asked last.
std::vector<BYTE> Targets(bool haveBits, unsigned bits) {
    std::vector<BYTE> t;
    for (int i = 1; i <= 7; i++)
        if (haveBits ? ((bits >> i) & 1) != 0 : i <= 3) t.push_back((BYTE)(0x08 | i));
    t.push_back(0x08);
    return t;
}

// Corsair Compx battery protocol (17-byte reports).
BYTE CorsairCompxChecksum(const BYTE* b) {
    unsigned sum = 0;
    for (int i = 0; i < 16; i++) sum += b[i];
    return (BYTE)(0x55 - sum);
}
bool CorsairCompxQuery(HidDev& d, BYTE cmd, std::vector<BYTE>& r) {
    std::vector<BYTE> req(17, 0);
    req[0] = 0x08;
    req[1] = cmd;
    req[16] = CorsairCompxChecksum(req.data());
    d.Flush();
    if (!d.Write(req)) return false;
    ULONGLONG end = GetTickCount64() + 500;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0 || d.Read(r, left) < 17) return false;
        if (r[0] == 0x08 && r[1] == cmd && r[16] == CorsairCompxChecksum(r.data()))
            return true;
    }
}
bool PollCorsairCompx(PollContext& ctx, const HidColl& c, USHORT vid, USHORT pid, const CorsairCompxModel& model) {
    HidDev d;
    if (!d.Open(c)) return false;
    DeviceStatus s;
    std::vector<BYTE> r;
    bool answered = false;
    // Check whether the mouse is connected to the receiver.
    if (CorsairCompxQuery(d, 0x03, r)) { answered = true; s.connected = r[6] != 0; }
    // If command 03 is unsupported, try the battery query directly.
    if ((!answered || s.connected) && CorsairCompxQuery(d, 0x04, r)) {
        answered = true;
        s.connected = true;
        if (r[6] <= 100) s.percent = r[6];
        s.charging = r[7] != 0;
        s.millivolts = (r[8] << 8) | r[9];
    } else if (answered && s.connected) {
        // The receiver reports the mouse online, but the battery query failed.
        s.asleep = true;
    }
    if (!answered) return false;
    if (!s.connected) { ctx.Claim(vid, pid); return true; }
    s.key = L"corsair:" + Hex4(pid);
    s.name = model.name;
    s.kind = DeviceKind::Mouse;
    s.via = L"2.4 GHz receiver";
    s.graceSec = 1800;
    ctx.Add(s, vid, pid);
    return true;
}

}  // namespace
void PollCorsair(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(0x1B1C)) {
        if (Contains(kVoidPids, std::size(kVoidPids), pid)) {
            for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) { return (c.page() == 0xFFC5 || c.page() == 0xFF00) && c.outLen() > 0; })) {
                DeviceStatus s;
                if (PollVoid(*c, s)) { ctx.Add(s, vid, pid); break; }
            }
            continue;
        }
        // Corsair mice using the Compx battery protocol.
        if (const CorsairCompxModel* model = FindCorsairCompxModel(pid)) {
            for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) {
                return c.page() == 0xFF02 && c.usage() == 0x0002 && c.outLen() >= 17 && c.inLen() >= 17;
            })) {
                if (PollCorsairCompx(ctx, *c, vid, pid, *model)) break;
            }
            continue;
        }
        bool knownBragi = Contains(kBragiPids, std::size(kBragiPids), pid);
        auto colls = ctx.Find(vid, pid, [knownBragi](const HidColl& c) {
            bool sizes = (c.outLen() == 64 || c.outLen() == 65) && (c.inLen() == 64 || c.inLen() == 65);
            return sizes && (c.page() == 0xFF42 || (knownBragi && c.page() >= 0xFF00) || (knownBragi && c.iface == 4));
        });
        for (const HidColl* c : colls) {
            Bragi b(*c);
            if (!b.ok()) continue;
            bool any = false;
            std::wstring product = HidProduct(*c);
            // Paired devices behind a receiver first, then the device itself (wired / Bluetooth).
            unsigned bits = 0;
            bool haveBits = b.Get(0x08, kPropChildren, bits) && (bits & 0xFE) != 0;
            for (BYTE target : Targets(haveBits, bits)) {
                if (target == 0x08 && any) break;
                unsigned level = 0;
                bool ok = b.Get(target, 0x0F, level);
                for (int retry = 0; ok && (level == 0 || level > 1000) && retry < 2; retry++) ok = b.Get(target, 0x0F, level);
                if (!ok || level > 1000) continue;
                DeviceStatus s;
                s.key = L"corsair:" + Hex4(pid) + L":" + std::to_wstring(target);
                s.name = product.empty() ? L"Corsair wireless device" : product;
                s.kind = GuessKind(s.name);
                // A receiver names itself, not the device behind it, and has mouse collections of its own.
                // Property 12 is the paired device's product id (read-only); see IsHeadsetPid.
                unsigned devPid = 0;
                bool otherDevice = false;  // a paired device that is not a headset (Slipstream mouse / keyboard)
                bool receiver = product.empty() || product.find(L"Receiver") != std::wstring::npos;
                if (target != 0x08 && b.Get(target, 0x12, devPid) && devPid) {
                    if (const PairedModel* m = FindPaired(devPid)) {
                        s.name = m->name;
                        s.kind = m->kind;
                    } else if (IsHeadsetPid(devPid)) {
                        s.kind = DeviceKind::Headset;
                        if (receiver) s.name = L"Corsair wireless headset";
                    } else {
                        otherDevice = true;
                        // The receiver's own name ("... SLIPSTREAM WIRELESS USB Receiver") is not the device's.
                        if (receiver) s.name = L"Corsair wireless device";
                        if (s.kind == DeviceKind::Headset) s.kind = DeviceKind::Other;
                    }
                }
                // Corsair headsets and their receivers use product ids 0Axx (HS80 RGB receiver 0A6B names
                // itself "... Wireless Gaming Receiver", and its collections look like a keyboard).
                // A mouse or keyboard behind a headset receiver keeps an unknown kind: those collections say nothing.
                bool headsetReceiver = (pid >> 8) == 0x0A;
                if (s.kind == DeviceKind::Other && headsetReceiver && !otherDevice) s.kind = DeviceKind::Headset;
                if (s.kind == DeviceKind::Other && !(headsetReceiver && otherDevice)) s.kind = KindFromCollections(ctx.colls, vid, pid);
                if (otherDevice && receiver && s.kind == DeviceKind::Mouse) s.name = L"Corsair wireless mouse";
                if (otherDevice && receiver && s.kind == DeviceKind::Keyboard) s.name = L"Corsair wireless keyboard";
                s.via = target == 0x08 ? L"USB / Bluetooth" : L"Corsair receiver";
                s.percent = Clamp100((int)(level + 5) / 10);
                unsigned charge = 0;
                if (b.Get(target, 0x10, charge)) s.charging = charge == 1 || charge == 3;
                ctx.out.push_back(s);
                any = true;
            }
            if (any) { ctx.Claim(vid, pid); break; }
        }
    }
}

}

void PollCorsair(PollContext& ctx) { wb_driver_corsair::PollCorsair(ctx); }

namespace wb_driver_crociris {
// CROCIRIS X7 series wireless mice through their 8K receiver (36F9:AA20, "X7 Receiver 8K").
// CROCIRIS is XIBERIA's mouse brand; the X7 and X7 Ultra Max ship with this receiver.
//
// Protocol read from the vendor's own WebHID driver (hub.crociris.com, its index-*.js bundle: the
// "LE" codec with encodeMouseFrame/parseMouseFrame) and confirmed on hardware, showing 97% while
// the mouse was linked through its receiver:
//   vendor collection FF0A:0001, report id 0, 64 bytes of report data (65 with the leading id byte)
//   request: AA <cmd> <len> 00 <payload...>   zero padded to the report length
//   reply:   55 <cmd> <len> 00 <payload...>
//   cmd 0x12 = GetDeviceStatus, empty payload, read-only
//   reply payload[0] = charging (1 = yes), payload[1] = battery percent, payload[2] = full,
//   payload[3] & 0x0F = link mode (1 = the mouse is linked through this receiver)
// While the mouse sleeps the receiver keeps answering, but reports 0 for the level. A powered mouse
// is never at 0%, so 0 is treated as a missing reading: the last value is kept, dimmed, until a
// plausible level arrives.
namespace {

constexpr USHORT kVid = 0x36F9;
constexpr USHORT kReceiver = 0xAA20;
constexpr BYTE kRequestHeader = 0xAA;
constexpr BYTE kReplyHeader = 0x55;
constexpr BYTE kGetDeviceStatus = 0x12;
constexpr int kPollBudgetMs = 1000;

// HidDev::Read drops a leading 0 report id, so the reply starts at r[0] = 0x55 and payload[0] is r[4].
bool ReadBattery(const HidColl& c, int& percent, bool& charging) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    std::vector<BYTE> req(c.outLen(), 0);
    req[0] = 0x00;  // unnumbered report: the buffer still starts with the id byte
    req[1] = kRequestHeader;
    req[2] = kGetDeviceStatus;
    req[3] = 0x00;  // payload length
    req[4] = 0x00;
    if (!d.Write(req)) return false;

    const ULONGLONG end = GetTickCount64() + kPollBudgetMs;
    std::vector<BYTE> r;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int n = d.Read(r, 100);
        if (n < 6 || r[0] != kReplyHeader || r[1] != kGetDeviceStatus) continue;
        const int len = r[2];
        if (len < 2 || n < 4 + len) continue;
        if (r[4] > 1 || r[5] == 0 || r[5] > 100) continue;  // charging flag or level not plausible
        charging = r[4] == 1;
        percent = r[5];
        return true;
    }
    return false;
}

}  // namespace

void PollCrociris(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kReceiver)) return;
    // The mouse sleeps on its own schedule; keep the last reading for the next poll.
    static int lastPercent = -1;
    static bool lastCharging = false;

    for (const HidColl* c : ctx.Find(kVid, kReceiver, [](const HidColl& c) {
             return c.page() == 0xFF0A && c.usage() == 0x0001 && c.inLen() >= 6 && c.outLen() >= 5;
         })) {
        int percent = -1;
        bool charging = false;
        const bool answered = ReadBattery(*c, percent, charging);
        if (!answered) {
            percent = lastPercent;
            charging = lastCharging;
        } else if (percent >= 0) {
            lastPercent = percent;
            lastCharging = charging;
        }

        DeviceStatus s;
        s.key = L"crociris:x7";
        s.name = HidProduct(*c);
        if (s.name.empty()) s.name = L"CROCIRIS X7";
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        s.percent = percent;
        s.charging = charging;
        s.asleep = !answered;
        s.graceSec = 1800;
        ctx.Add(s, kVid, kReceiver);
        return;
    }
}

}

void PollCrociris(PollContext& ctx) { wb_driver_crociris::PollCrociris(ctx); }
namespace wb_driver_dareu {
// DAREU EM901X receiver (260D:1074) and USB cable (260D:1090), verified on hardware.
// Battery query from the official EM901X AIM-WL driver v1.0 (GetPower / SendCommand); protocol analysis:
// github.com/wushuai0802/myfinder-device-battery/blob/main/engine/upstream-protocols.md
// Unlike the Kysona transport, Feature 08 is sent on FF02:0002 and Input 09 arrives on
// the sibling FF01:0000 collection. Only command 04 is needed; no initialization/settings.
// Reply: [09][04][status=0]...[6=percent][7=charging]. No reply checksum rule is established.
// Sharkoon Skiller SGM50W (260D:1125, BatteryHub issue #1377): Sharkoon's firmware updater for it is a Compx tool
// (DeviceVidPid=260d1124, the ID it flashes over the cable) and the device exposes the same FF02:0002 feature-17 /
// FF01:0000 input-17 pair, so the same query is sent. Not tested on hardware.
// iRocks M31R (14A5:C009, Discord request): its dump lists the same Compx collections (FF02:0002 feature 17,
// FF01:0000 input 17, plus FF03:0000 8/0 and FF04:0002 feature 8), so the same query is sent. Interface
// numbers were not in the report, so any interface is accepted there. Not tested on hardware: the level is
// read as a percentage like the EM901X; older Areson receivers send 0..10 in this byte instead.
//
// DAREU A84 keyboard (260D:0022, SONiX chip). From the official "DAREU A84 THREE MODE MECHANICAL
// KEYBOARD V1.6" driver (dareu.com/pages/keyboard-driver): its launcher (DeviceDriver.exe, config
// `vid="260D" pid="0022"`) opens the device's interface 0 (path containing "mi_00", the keyboard
// collection with the 65-byte feature report) and, on a timer, sends one command only:
//   SetFeature [00][04 F6 00 ...] (65 bytes), then GetFeature report 0, three reads discarded,
//   then up to three reads until byte 15 is non-zero; byte 5 is the level in percent.
// That is the launcher's only HID command, used just for its battery icon. No charging flag is read.

// DAREU Togran protocol on receivers 260D:1131 and 260D:0042, A980 Pro cable 260D:1148 and EK75 Pro
// cable 260D:0046 (verified on hardware), read from DAREU's own driver (dr.dareu.com, js/device/ohiddevice.js)
// feature report 0A (65 bytes) on consumer-control: [0A][slot<<4][len][class][cmd], reply echoes class/cmd
// slot 0 class 00/A0 lists paired devices, slot n class 07/80 gives [7]=status [8]=level [9]=max, status 1 = charging
static bool TogranQuery(HidDev& dev, BYTE slot, BYTE len, BYTE cls, BYTE cmd, std::vector<BYTE>& r) {
    std::vector<BYTE> req(65, 0);
    req[0] = 0x0A;
    req[1] = (BYTE)(slot << 4);
    req[2] = len;
    req[3] = cls;
    req[4] = cmd;
    if (!dev.SetFeature(req)) return false;
    for (int tries = 0; tries < 15; tries++) {
        Sleep(30);
        if (!dev.GetFeature(0x0A, r) || r.size() < 11) return false;
        if ((r[1] & 0x0F) == 2 && r[3] == cls && r[4] == cmd) return true;
    }
    return false;
}

static void AddTogranBattery(PollContext& ctx, HidDev& dev, BYTE slot, USHORT pid, USHORT devicePid) {
    std::vector<BYTE> b;
    if (!TogranQuery(dev, slot, 4, 0x07, 0x80, b)) return;
    BYTE maxLevel = b[9] ? b[9] : 100;
    if (b[8] > maxLevel) return;
    DeviceStatus s;
    USHORT stablePid = (devicePid == 0x0046 && pid == 0x0046) ? 0x0042 : pid;
    s.key = L"dareu:260D:" + Hex4(stablePid) + (stablePid == devicePid ? L"" : L":" + Hex4(devicePid));
    s.name = devicePid == 0x1148   ? L"DAREU A980 Pro"
             : devicePid == 0x0046 ? L"DAREU EK75 Pro"
                                   : L"DAREU " + Hex4(devicePid);
    s.kind = devicePid == 0x0046 ? DeviceKind::Keyboard : DeviceKind::Mouse;
    s.via = slot ? L"2.4 GHz receiver" : L"USB cable";
    s.percent = (int)b[8] * 100 / maxLevel;
    s.charging = b[7] == 1;
    ctx.Add(s, 0x260D, pid);
    if (devicePid == 0x0046 && pid == 0x0046) ctx.Claim(0x260D, 0x0042);
}

// receivers 1131 and 0042 list paired devices by slot, cables answer on slot 0.
static void PollDareuTogran(PollContext& ctx) {
    for (USHORT pid : { USHORT(0x1131), USHORT(0x0046), USHORT(0x0042), USHORT(0x1148) }) {
        if (ctx.IsClaimed(0x260D, pid)) continue;
        auto colls = ctx.Find(0x260D, pid, [](const HidColl& c) {
            return c.page() == 0x000C && c.usage() == 1 && c.featLen() == 65;
        });
        if (colls.size() != 1) continue;
        HidDev dev;
        if (!dev.OpenFeatureOnly(*colls[0])) continue;
        if (pid == 0x1148 || pid == 0x0046) {
            AddTogranBattery(ctx, dev, 0, pid, pid);
            continue;
        }
        std::vector<BYTE> r;
        if (!TogranQuery(dev, 0, 6, 0x00, 0xA0, r)) continue;
        int count = r[7];
        for (int slot = 1; slot <= count && slot <= 5; slot++) {
            const BYTE* e = &r[8 + (slot - 1) * 3];
            if (e[0]) AddTogranBattery(ctx, dev, (BYTE)slot, pid, (USHORT)((e[1] << 8) | e[2]));
        }
    }
}

namespace {

void PollDareuA84(PollContext& ctx) {
    const USHORT vid = 0x260D, pid = 0x0022;
    if (ctx.IsClaimed(vid, pid)) return;
    auto colls = ctx.Find(vid, pid, [](const HidColl& c) {
        return c.iface == 0 && c.page() == 0x01 && c.usage() == 0x06 && c.featLen() == 65;
    });
    if (colls.size() != 1) return;
    HidDev d;
    if (!d.OpenFeatureOnly(*colls[0])) return;
    std::vector<BYTE> req(65, 0), r;
    req[1] = 0x04;
    req[2] = 0xF6;
    if (!d.SetFeature(req)) return;
    Sleep(10);
    for (int i = 0; i < 3; i++) {  // the official driver discards these reads
        d.GetFeature(0, r);
        Sleep(10);
    }
    for (int i = 0; i < 3; i++) {
        if (i) Sleep(10);
        if (!d.GetFeature(0, r) || r.size() < 16 || r[15] == 0) continue;
        if (r[5] > 100) return;
        DeviceStatus s;
        s.key = L"dareu:" + Hex4(vid) + L":" + Hex4(pid);
        s.name = L"DAREU A84";
        s.kind = DeviceKind::Keyboard;
        s.via = L"HID";
        s.percent = r[5];
        ctx.Add(s, vid, pid);
        return;
    }
}

// DAREU A950 Wing: USB cable 260D:1196, 2.4 GHz 8K receiver 260D:1154 (verified on hardware).
// Compx 17-byte output report on FF02:0002; reply gives percent, charging flag and millivolts.
void PollDareuA950Wing(PollContext& ctx) {
    const USHORT vid = 0x260D;
    const USHORT kCablePid = 0x1196;
    const USHORT kReceiverPid = 0x1154;
    // Cable comes before receiver; an answering cable claims the receiver so the mouse is listed once.
    for (USHORT pid : { kCablePid, kReceiverPid }) {
        if (ctx.IsClaimed(vid, pid)) continue;
        auto colls = ctx.Find(vid, pid, [](const HidColl& c) {
            return c.iface == 1 && c.page() == 0xFF02 && c.usage() == 2 && c.inLen() == 17 && c.outLen() == 17;
        });
        if (colls.size() != 1) continue;

        HidDev dev;
        if (!dev.Open(*colls[0])) continue;
        std::vector<BYTE> req(17, 0), r;
        req[0] = 0x08;
        req[1] = 0x04;
        req[16] = 0x49;
        dev.Flush();
        if (!dev.Write(req)) continue;
        ULONGLONG end = GetTickCount64() + 1000;
        for (int reports = 0; reports < 32; reports++) {
            int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
            if (left <= 0 || dev.Read(r, left) < 0) break;
            if (r.size() != 17 || r[0] != 0x08 || r[1] != 0x04 || r[6] > 100) continue;
            BYTE sum = 0;
            for (BYTE b : r) sum += b;
            if (sum != 0x55) continue;
            DeviceStatus s;
            s.key = L"dareu:260D:" + Hex4(kReceiverPid);
            s.name = L"DAREU A950 Wing";
            s.kind = DeviceKind::Mouse;
            s.via = pid == kCablePid ? L"USB cable" : L"2.4 GHz receiver";
            s.percent = r[6];
            s.charging = r[7] != 0;
            s.millivolts = (r[8] << 8) | r[9];
            s.graceSec = 1800;
            ctx.Add(s, vid, pid);
            if (pid == kCablePid) ctx.Claim(vid, kReceiverPid);
            break;
        }
    }
}

}  // namespace

void PollDareu(PollContext& ctx) {
    PollDareuTogran(ctx);
    PollDareuA84(ctx);
    PollDareuA950Wing(ctx);
    struct Compx {
        USHORT vid, pid;
        const wchar_t* name;
        bool cable, anyInterface;
        bool tensPossible = false;  // Areson's own mice send 0..10 here: such a level is not shown
    };
    static const Compx kCompx[] = {
        { 0x260D, 0x1090, L"DAREU EM901X", true, false },
        { 0x260D, 0x1074, L"DAREU EM901X", false, false },
        { 0x260D, 0x1125, L"Sharkoon Skiller SGM50W", false, false },
        { 0x14A5, 0xC009, L"iRocks M31R", false, true },
        { 0x047D, 0x80D6, L"Kensington SlimBlade Pro", false, false },
        { 0x3299, 0x006A, L"Endorfy Lix Plus", false, false },
        { 0x3299, 0x006C, L"Endorfy LIX Plus Onix", false, false },
        { 0x3299, 0x006E, L"Endorfy 2.4G receiver", false, false },
        { 0x260D, 0x1062, L"DAREU 260D receiver", false, false },
        { 0x260D, 0x1079, L"DAREU 260D receiver", false, false },
        { 0x260D, 0x2017, L"DAREU 260D receiver", false, true },
        // The same two 17-byte collections, untested.
        { 0x260D, 0x1026, L"DAREU 260D receiver", false, false },
        { 0x260D, 0x2013, L"DAREU EH755", false, true },
        { 0x3299, 0x0074, L"Endorfy 2.4G receiver", false, false },
        { 0x3299, 0x5406, L"SPC Gear LIX Plus Wireless", false, false },
        { 0x33E4, 0x00AA, L"G-Wolves Hati S", false, false },
        { 0x33E4, 0x001A, L"G-Wolves HSK Plus ACE", false, false },
        { 0x292B, 0xF112, L"Studio Pro WHG03P", false, true },
        { 0x3554, 0xFD01, L"Lenovo Legion R360", false, true },
        { 0x3554, 0xFD13, L"Carbon Wireless", false, true },
        { 0x25A7, 0xFA92, L"Xtrfy MZ1 Wireless", false, false, true },
        { 0x25A7, 0xFA93, L"2.4 GHz wireless mouse", false, false, true },
    };
    // Prefer a valid cable reading over potentially cached receiver telemetry.
    bool em901xRead = false;
    for (const Compx& m : kCompx) {
        const USHORT vid = m.vid, pid = m.pid;
        if (ctx.IsClaimed(vid, pid) || (em901xRead && pid == 0x1074)) continue;
        auto inputs = ctx.Find(vid, pid, [&m](const HidColl& c) {
            return (m.anyInterface || c.iface == 1) && c.page() == 0xFF01 && c.usage() == 0 && c.inLen() == 17;
        });
        auto features = ctx.Find(vid, pid, [&m](const HidColl& c) {
            return (m.anyInterface || c.iface == 1) && c.page() == 0xFF02 && c.usage() == 2 && c.featLen() == 17;
        });
        // Do not pair arbitrary collections when multiple devices share a product ID.
        if (inputs.size() != 1 || features.size() != 1) continue;

        HidDev input, feature;
        if (!input.Open(*inputs[0]) || !feature.OpenFeatureOnly(*features[0])) continue;
        std::vector<BYTE> req(17, 0), r;
        req[0] = 0x08;
        req[1] = 0x04;
        req[16] = 0x49;  // 0x55 minus the sum of bytes 0..15
        input.Flush();
        if (!feature.SetFeature(req)) continue;
        ULONGLONG end = GetTickCount64() + 1000;
        for (int reports = 0; reports < 32; reports++) {
            int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
            if (left <= 0 || input.Read(r, left) < 0) break;
            if (r.size() != 17 || r[0] != 0x09 || r[1] != 0x04 || r[2] != 0 || r[6] > 100) continue;
            if (m.tensPossible && r[6] <= 10) break;
            DeviceStatus s;
            s.key = L"dareu:" + Hex4(vid) + L":" + Hex4(pid);
            s.name = m.name;
            s.kind = DeviceKind::Mouse;
            s.via = m.cable ? L"USB cable" : L"2.4 GHz receiver";
            s.percent = r[6];
            s.charging = r[7] != 0;
            ctx.Add(s, vid, pid);
            em901xRead = vid == 0x260D && pid != 0x1125 && pid != 0x1026 && pid != 0x2013;
            break;
        }
    }
}

}

void PollDareu(PollContext& ctx) { wb_driver_dareu::PollDareu(ctx); }
namespace wb_driver_darmoshark {
// Darmoshark M3 and M3S over their Telink receivers. Protocol reference:
// https://github.com/Barba2k2/darmoshark-m3-configurator/blob/main/PROTOCOL.md
// Feature report 51: opcode 03 reads the receiver's bond (vid, pid, link state of the paired mouse),
// opcode 06 the protocol version, work mode and battery. An input report 54 E4 02 means no link.
namespace {
constexpr USHORT kVid = 0x248A;
struct Model {
    USHORT receiver;
    USHORT mouse;
    const wchar_t* name;
};

constexpr Model kModels[] = {
    {0xFF30, 0xFF12, L"Darmoshark M3"},
    {0xFF31, 0xFF18, L"Darmoshark M3S"},
};
constexpr BYTE kFeature = 0x51;
constexpr BYTE kBond = 0x03;
constexpr BYTE kIdentify = 0x06;
constexpr ULONGLONG kReceiverTimeoutMs = 1000;
constexpr ULONGLONG kFirstAttemptMs = 300;
constexpr ULONGLONG kQueryTimeoutMs = 500;

USHORT ReadId(const std::vector<BYTE>& reply, size_t offset) {
    return static_cast<USHORT>(reply[offset] | (reply[offset + 1] << 8));
}

bool Query(HidDev& device, BYTE opcode, std::vector<BYTE>& reply, ULONGLONG receiverDeadline) {
    const auto start = GetTickCount64();
    if (start >= receiverDeadline) return false;
    const auto deadline = (std::min)(receiverDeadline, start + kQueryTimeoutMs);

    device.Flush();
    if (GetTickCount64() >= deadline || !device.SetFeature({kFeature, opcode})) return false;

    std::vector<BYTE> input;
    for (auto now = GetTickCount64(); now < deadline; now = GetTickCount64()) {
        const auto waitMs = static_cast<int>((std::min)(20ULL, deadline - now));
        if (device.Read(input, waitMs) >= 3 &&
            input[0] == 0x54 && input[1] == 0xE4 && input[2] == 2) return false;
        if (GetTickCount64() >= deadline) return false;
        if (device.GetFeature(kFeature, reply) && reply.size() >= 12 &&
            reply[0] == kFeature && reply[1] == opcode) return GetTickCount64() < deadline;
    }
    return false;
}

int ReadBattery(HidDev& device, USHORT mouse, ULONGLONG deadline) {
    // The bond query replaces any previous battery reply in the receiver's
    // feature buffer before we request another one.
    std::vector<BYTE> reply;
    if (!Query(device, kBond, reply, deadline) ||
        ReadId(reply, 3) != kVid || ReadId(reply, 5) != mouse || !reply[7]) return -1;
    if (!Query(device, kIdentify, reply, deadline) || reply[2] != 1 ||
        ReadId(reply, 4) != kVid || ReadId(reply, 6) != mouse || reply[11] > 100) return -1;
    return reply[11];
}

void PollModel(PollContext& ctx, const Model& model) {
    if (ctx.IsClaimed(kVid, model.receiver)) return;
    for (const HidColl* coll : ctx.Find(kVid, model.receiver, [](const HidColl& c) {
             return c.iface == 1 && c.page() == 0x008C && c.usage() == 1 &&
                    c.inLen() == 33 && c.outLen() == 33 && c.featLen() == 1001;
         })) {
        const auto deadline = GetTickCount64() + kReceiverTimeoutMs;
        HidDev device;
        if (!device.Open(*coll)) continue;

        // Leave time to reread the bond and retry if the first battery request goes unanswered.
        const auto firstDeadline = (std::min)(deadline, GetTickCount64() + kFirstAttemptMs);
        int percent = ReadBattery(device, model.mouse, firstDeadline);
        if (percent < 0 && GetTickCount64() < deadline) percent = ReadBattery(device, model.mouse, deadline);
        if (percent < 0) continue;

        DeviceStatus status;
        status.key = ctx.StableKey(L"darmoshark:" + Hex4(model.receiver));
        status.name = model.name;
        status.kind = DeviceKind::Mouse;
        status.via = L"2.4 GHz receiver";
        status.percent = percent;
        ctx.Add(status, kVid, model.receiver);
        return;
    }
}
}  // namespace

void PollDarmoshark(PollContext& ctx) {
    for (const auto& model : kModels) {
        PollModel(ctx, model);
    }
}

// Darmoshark M3S Pro on its Nordic "1K NRF Receiver" (1915:0723), verified on hardware.
// Protocol read from a USB capture of Darmoshark's software. Vendor collection: interface 3,
// usage page FF0A, 64-byte reports without a report id. All 64 bytes of a frame sum to 0xA1 (mod 256).
//   Request  [41][00][81][01] 0 ... [csum]
//   Reply    [41][00][8C][01][..][..][percent] ...
// The M3 Pro Max on the same 1915:0723 receiver answers with 8E instead of 8C and the level in the same byte
// (BatteryHub issue #4422, confirmed on hardware).
namespace {
constexpr USHORT kNrfVid = 0x1915;
constexpr USHORT kNrfReceiver = 0x0723;
constexpr size_t kNrfFrame = 64;
constexpr BYTE kNrfSum = 0xA1;
constexpr ULONGLONG kNrfTimeoutMs = 600;

BYTE NrfChecksum(const std::vector<BYTE>& frame) {
    unsigned sum = 0;
    for (size_t i = 0; i + 1 < kNrfFrame; ++i) sum += frame[i];
    return static_cast<BYTE>((kNrfSum - sum) & 0xFF);
}

// op 0x41 asks over a receiver, 0x01 on the M3 PRO's own cable (072D), whose reply has not been seen to carry
// the trailing checksum (as read off Darmoshark's software in a USB capture). reply[5] != 0 = charging.
bool NrfReadBattery(HidDev& device, int& percent, bool& charging, BYTE op = 0x41, BYTE* replyType = nullptr) {
    std::vector<BYTE> request(kNrfFrame + 1, 0);  // [0] = report id 0
    request[1] = op;
    request[3] = 0x81;
    request[4] = 0x01;
    request[kNrfFrame] = NrfChecksum(std::vector<BYTE>(request.begin() + 1, request.end()));

    device.Flush();
    if (!device.Write(request)) return false;

    const auto deadline = GetTickCount64() + kNrfTimeoutMs;
    std::vector<BYTE> reply;
    for (auto now = GetTickCount64(); now < deadline; now = GetTickCount64()) {
        const auto waitMs = static_cast<int>((std::min)(100ULL, deadline - now));
        const int n = device.Read(reply, waitMs);
        if (n == HidDev::kReadError) return false;
        if (n < static_cast<int>(kNrfFrame)) continue;
        if (reply[0] != op || reply[3] != 0x01) continue;
        if (reply[2] != 0x8C && !(op == 0x41 && reply[2] == 0x8E)) continue;
        if (op == 0x41 && reply[kNrfFrame - 1] != NrfChecksum(reply)) continue;
        if (reply[6] > 100 || (op == 0x01 && reply[6] == 0)) continue;
        percent = reply[6];
        charging = reply[5] != 0;
        if (replyType) *replyType = reply[2];
        return true;
    }
    return false;
}
}  // namespace

void PollDarmosharkNrf(PollContext& ctx) {
    // M3S Pro on the Nordic 1K receiver (0723, interface 3), and the M3 PRO on its receivers 0725 / 0734 and its
    // USB cable 072D, which share one entry (the cable is asked first and claims the receivers).
    struct Link { USHORT pid; BYTE op; bool m3pro; };
    for (const Link& l : { Link{ 0x072D, 0x01, true }, Link{ kNrfReceiver, 0x41, false }, Link{ 0x0725, 0x41, true }, Link{ 0x0734, 0x41, true } }) {
        if (ctx.IsClaimed(kNrfVid, l.pid)) continue;
        for (const HidColl* coll : ctx.Find(kNrfVid, l.pid, [&l](const HidColl& c) {
                 return (l.pid != kNrfReceiver || c.iface == 3) && c.page() == 0xFF0A && c.usage() == 1 &&
                        c.inLen() == 65 && c.outLen() == 65;
             })) {
            // 1915 is Nordic's vendor id, which other brands' receivers use too.
            if (l.pid == kNrfReceiver && HidProduct(*coll) != L"1K NRF Receiver") continue;
            HidDev device;
            int percent = 0;
            bool charging = false;
            BYTE replyType = 0;
            if (!device.Open(*coll) || !NrfReadBattery(device, percent, charging, l.op, &replyType)) continue;
            const bool m3ProMax = !l.m3pro && replyType == 0x8E;

            DeviceStatus status;
            status.key = l.m3pro ? L"darmoshark:m3pro" : L"darmoshark:" + Hex4(kNrfVid) + L":" + Hex4(kNrfReceiver);
            status.name = l.m3pro ? L"Darmoshark M3 PRO" : m3ProMax ? L"Darmoshark M3 Pro Max" : L"Darmoshark M3S Pro";
            status.kind = DeviceKind::Mouse;
            status.via = l.op == 0x01 ? L"USB cable" : L"2.4 GHz receiver";
            status.percent = percent;
            status.charging = l.m3pro && charging;
            status.graceSec = l.m3pro ? 1800 : 0;
            ctx.Add(status, kNrfVid, l.pid);
            if (l.op == 0x01) {
                ctx.Claim(kNrfVid, 0x0725);
                ctx.Claim(kNrfVid, 0x0734);
            }
            break;
        }
    }
}

void PollWaizowlOgm(PollContext& ctx) {
    // The same query as the M3S Pro's, as sent by WAIZOWL's web driver (https://owlnest.waizowl.com/).
    constexpr USHORT kOgm = 0x0727;
    if (ctx.IsClaimed(kNrfVid, kOgm)) return;
    for (const HidColl* coll : ctx.Find(kNrfVid, kOgm, [](const HidColl& c) {
             return c.iface == 3 && c.page() == 0xFF0A && c.usage() == 1 &&
                    c.inLen() == 65 && c.outLen() == 65;
         })) {
        HidDev device;
        int percent = 0;
        bool charging = false;
        if (!device.Open(*coll) || !NrfReadBattery(device, percent, charging)) continue;

        DeviceStatus status;
        status.key = L"waizowl:" + Hex4(kNrfVid) + L":" + Hex4(kOgm);
        status.name = L"WAIZOWL OGM Wireless";
        status.kind = DeviceKind::Mouse;
        status.via = L"2.4 GHz receiver";
        status.percent = percent;
        ctx.Add(status, kNrfVid, kOgm);
        return;
    }
}

}

void PollDarmoshark(PollContext& ctx) { wb_driver_darmoshark::PollDarmoshark(ctx); }
void PollDarmosharkNrf(PollContext& ctx) { wb_driver_darmoshark::PollDarmosharkNrf(ctx); }
void PollWaizowlOgm(PollContext& ctx) { wb_driver_darmoshark::PollWaizowlOgm(ctx); }
namespace wb_driver_dexp {
// DEXP GS Flare mouse on its receiver (32C2:0027). Protocol from USB captures of the vendor's app and the app's own
// parser (BatteryHub issue #4205), untested. Vendor collection FF0F:0001, report id 0E:
//   request  0E 20 00 ...                                (16 bytes)
//   reply    0E 20 .. .. .. .. .. .. [level] [link] ...  (32 bytes)
//            level: bit 7 = charging, bits 0..6 = %; link: bit 7 = the mouse is linked
// The receiver also sends the reply by itself when the mouse links or unlinks.
void PollDexp(PollContext& ctx) {
    constexpr USHORT kVid = 0x32C2, kPid = 0x0027;
    if (ctx.IsClaimed(kVid, kPid)) return;
    for (const HidColl* c : ctx.Find(kVid, kPid, [](const HidColl& c) {
             return c.page() == 0xFF0F && c.usage() == 0x0001 && c.inLen() == 32 && c.outLen() == 16;
         })) {
        HidDev d;
        if (!d.Open(*c)) continue;
        DeviceStatus s;
        s.key = L"dexp:0027";
        s.name = L"DEXP GS Flare";
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        if (!AskHid(d, { 0x0E, 0x20 }, 1000, [&](const std::vector<BYTE>& r) {
                if (r.size() < 10 || r[0] != 0x0E || r[1] != 0x20) return false;
                s.connected = (r[9] & 0x80) != 0;
                if (s.connected && (r[8] & 0x7F) <= 100) {
                    s.percent = r[8] & 0x7F;
                    s.charging = (r[8] & 0x80) != 0;
                }
                return true;
            }))
            continue;
        ctx.Add(s, kVid, kPid);
        break;
    }
}

}

void PollDexp(PollContext& ctx) { wb_driver_dexp::PollDexp(ctx); }
namespace wb_driver_endgame {
// Endgame Gear 4K wireless mice (OP1w 4k v1/v2, XM2w 4k v1/v2) on the shared 4K dongle 3367:1970.
// Protocol from github.com/johanneszab/vole (re/PROTOCOL.md, verified on OP1w 4k v1 and v2 with
// dongle FW 1.01) and github.com/Janlhin/Endgame_Gear_Web_Configurator (src/session.ts, transport.ts):
//   Config channel = vendor collection FF01:0002, feature report A1 (64 bytes, no checksum):
//     [A1][cmd][target][payload len][00 ...], payload from byte 16.
//   SET_FEATURE the request, wait ~150 ms, GET_FEATURE report A1. Reply byte 1 is the status:
//     01 ok, 03 busy (read again), 08 / 11 mouse asleep or out of range.
//   B4 (battery):    reply[16] = percent. No charging flag is decoded for this family.
//   0E (mouse info): reply[16..17] = 67 33 (VID), reply[18..19] = mouse PID, little endian.
//   0F (probe):      after a failed command the dongle stays silent until a 0F gets through, so we
//                    send it only on failure (sending it every poll keeps the mouse from sleeping).
// Only these read commands are used; the write / reset / re-pair commands are never sent.
// The older XM2we / OP1we "WE" family uses a different 17-byte protocol and is not handled here.
namespace {

const USHORT kVid = 0x3367;
const USHORT kDongle4K = 0x1970;

const wchar_t* MouseName(USHORT pid) {
    switch (pid) {
        case 0x1972: return L"Endgame Gear OP1w 4k";
        case 0x1984: return L"Endgame Gear OP1w 4k v2";
        case 0x1968: return L"Endgame Gear XM2w 4k";
        case 0x1982: return L"Endgame Gear XM2w 4k v2";
        default: return nullptr;
    }
}

// Sends one command and returns the reply (out[0] = A1). Returns the status byte, or -1 on I/O error.
int Command(HidDev& d, BYTE cmd, BYTE target, std::vector<BYTE>& r) {
    std::vector<BYTE> req(64, 0);
    req[0] = 0xA1;
    req[1] = cmd;
    req[2] = target;
    if (!d.SetFeature(req)) return -1;
    for (int attempt = 0; attempt < 3; ++attempt) {
        Sleep(150 + attempt * 100);
        if (!d.GetFeature(0xA1, r) || r.size() < 20 || r[0] != 0xA1) return -1;
        if (r[1] != 0x03) return r[1];  // 03 = busy, read again
    }
    return 0x03;
}

}  // namespace

void PollEndgame(PollContext& ctx) {
    static std::map<std::wstring, const wchar_t*> lastName;  // by dongle path: the mouse only identifies itself while awake
    if (ctx.IsClaimed(kVid, kDongle4K)) return;
    for (const HidColl* c : ctx.Find(kVid, kDongle4K, [](const HidColl& c) { return c.page() == 0xFF01 && c.usage() == 0x0002 && c.featLen() >= 64; })) {
        HidDev d;
        if (!d.OpenFeatureOnly(*c)) continue;
        std::vector<BYTE> r;
        int st = Command(d, 0xB4, 0x00, r);
        if (st != 0x01) {
            std::vector<BYTE> p;
            if (Command(d, 0x0F, 0x0F, p) != 0x01) Command(d, 0x0F, 0x01, p);
            st = Command(d, 0xB4, 0x00, r);
        }
        bool awake = st == 0x01 && r[16] <= 100;
        bool asleep = st == 0x08 || st == 0x11;
        if (!awake && !asleep) continue;

        DeviceStatus s;
        s.key = L"endgame:" + Hex4(kDongle4K);
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        s.asleep = asleep;  // 08 / 11: the mouse sleeps or is off; shown dimmed with the last known value
        if (awake) {
            s.percent = r[16];
            std::vector<BYTE> info;
            if (Command(d, 0x0E, 0x00, info) == 0x01 && info[16] == 0x67 && info[17] == 0x33) {
                const wchar_t* n = MouseName((USHORT)(info[18] | (info[19] << 8)));
                if (n) lastName[c->path] = n;
            }
        }
        auto it = lastName.find(c->path);
        s.name = it != lastName.end() ? it->second : L"Endgame Gear 4k wireless mouse";
        ctx.Add(s, kVid, kDongle4K);
        break;
    }
}

}

void PollEndgame(PollContext& ctx) { wb_driver_endgame::PollEndgame(ctx); }
namespace wb_driver_endgame_we {
// Endgame Gear XM2we on its original 2.4 GHz receiver (3367:1961), not the newer 4K dongle (Endgame driver).
// Ported from HaloBattery (github.com/HeyOkay/HaloBattery, providers/endgame_we.py, MIT; verified there on
// hardware), itself from github.com/okms/xm2we-linux (PROTOCOL.md: framing, battery).
//   Request: 17-byte feature report 08 on FF02:0002: [08][op][00 x14][checksum], sum of all 17 bytes = 0x55.
//   Reply:   17-byte input report 09 on FF01:0000 of the same receiver: [09][op][00 00 00][size][payload].
//   op 04 = battery: payload [percent][charging 0/1]; op 03 = radio link: payload [1 = mouse linked].
// Only these two status queries are sent; no configuration or EEPROM writes.
namespace {

constexpr USHORT kVid = 0x3367;
constexpr USHORT kPids[] = { 0x1960, 0x1961 };
constexpr BYTE kBattery = 0x04, kLink = 0x03;

std::vector<BYTE> Frame(BYTE op) {
    std::vector<BYTE> d(17, 0);
    d[0] = 0x08;
    d[1] = op;
    unsigned sum = 0;
    for (int i = 0; i < 16; i++) sum += d[i];
    d[16] = (BYTE)(0x55 - sum);
    return d;
}

bool Payload(const std::vector<BYTE>& r, int n, BYTE op, std::vector<BYTE>& out) {
    if (n < 17 || r.size() < 17 || r[0] != 0x09 || r[1] != op || r[2] || r[3] || r[4]) return false;
    unsigned sum = 0;
    for (int i = 0; i < 17; i++) sum += r[i];
    if ((sum & 0xFF) != 0x55) return false;
    int size = r[5];
    if (size < 1 || size > 10) return false;
    out.assign(r.begin() + 6, r.begin() + 6 + size);
    return true;
}

bool Query(HidDev& feat, HidDev& in, BYTE op, std::vector<BYTE>& out) {
    in.Flush();
    if (!feat.SetFeature(Frame(op))) return false;
    ULONGLONG end = GetTickCount64() + 400;
    std::vector<BYTE> r;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0) return false;
        int n = in.Read(r, left);
        if (n < 0) return false;
        if (Payload(r, n, op, out)) return true;
    }
}

// The receiver part of a collection path: the two collections of one receiver differ only in "&colNN"
// and the last "&NNNN" of the instance part.
std::wstring ReceiverKey(const std::wstring& path) {
    std::wstring p = path;
    for (auto& ch : p) ch = (wchar_t)towlower(ch);
    size_t a = p.find(L'#'), b = a == std::wstring::npos ? a : p.find(L'#', a + 1);
    size_t e = b == std::wstring::npos ? b : p.find(L'#', b + 1);
    if (e == std::wstring::npos) return p;
    std::wstring hw = p.substr(a + 1, b - a - 1), inst = p.substr(b + 1, e - b - 1);
    size_t col = hw.find(L"&col");
    if (col != std::wstring::npos) hw.erase(col, 6);
    size_t amp = inst.rfind(L'&');
    if (amp != std::wstring::npos) inst.erase(amp);
    return hw + L"#" + inst;
}

}  // namespace

void PollEndgameWe(PollContext& ctx) {
    for (USHORT pid : kPids) {
        if (ctx.IsClaimed(kVid, pid)) continue;
        auto ins = ctx.Find(kVid, pid, [](const HidColl& c) { return c.page() == 0xFF01 && c.usage() == 0x0000 && c.inLen() >= 17; });
        for (const HidColl* f : ctx.Find(kVid, pid, [](const HidColl& c) { return c.page() == 0xFF02 && c.usage() == 0x0002 && c.featLen() >= 17; })) {
            const HidColl* inColl = nullptr;
            for (const HidColl* i : ins)
                if (ReceiverKey(i->path) == ReceiverKey(f->path)) inColl = i;
            if (!inColl) continue;  // without the reply collection nothing is sent
            HidDev feat, in;
            if (!feat.OpenFeatureOnly(*f) || !in.Open(*inColl)) continue;
            std::vector<BYTE> battery, link;
            bool gotBattery = Query(feat, in, kBattery, battery);  // battery first: the link can drop as the charger goes in
            bool gotLink = Query(feat, in, kLink, link);
            if (!gotBattery || battery[0] > 100) continue;
            DeviceStatus s;
            s.key = L"endgame:" + Hex4(pid);
            s.name = L"Endgame Gear XM2we";
            s.kind = DeviceKind::Mouse;
            s.via = L"2.4 GHz receiver";
            s.graceSec = 1800;
            bool charging = battery.size() > 1 && battery[1] == 1;
            if (charging || (gotLink && link[0] == 1)) {
                s.percent = battery[0];
                s.charging = charging;
            } else {
                s.asleep = true;  // the receiver answered, the mouse is not linked: keep the last value
            }
            ctx.Add(s, kVid, pid);
            return;
        }
    }
}

}

void PollEndgameWe(PollContext& ctx) { wb_driver_endgame_we::PollEndgameWe(ctx); }
namespace wb_driver_endorfy {
// ENDORFY Viro Wireless headset (3738:0072), LIV Plus Wireless mouse (Compx 3299:00A7)
// and Celeris 1800 keyboard (3738:00BB), all on their 2.4 GHz receivers.
// No ENDORFY source documents this dongle. Its HID layout is the stock Airoha USB dongle one: a single
// vendor collection FF13:0001 on interface 3 with 62-byte input and output reports (report 06 out,
// report 07 in), next to the telephony and consumer collections. That is the layout the Audeze Maxwell,
// Skullcandy PLYR, Alienware AW920H and HyperX Cloud III dongles show, so it is read with Airoha's
// generic RACE "get battery" query, the one other Airoha 2.4 GHz dongles answer:
//  * HaloBattery (github.com/HeyOkay/HaloBattery, MIT): providers/skullcandy.py, taken from the Headroom
//    project (patalbansishashank/Headroom, bin/headroom_race.py, recovered from the Airoha SDK sources
//    Skull-HQ ships, confirmed on 34F0:5310 and on a Skull-HQ capture of 34F0:3210), and
//    providers/audeze.py (from HeadsetControl, lib/devices/audeze_maxwell.hpp), which sends the same packet.
//  * Request, output report 06, 62 bytes: 06 07 80 05 5A 03 00 D6 0C 00
//      [06][frame length][recipient 0x80 = the headset behind the dongle]
//      [RACE frame 05 5A <u16le len = 3> <u16le opcode 0x0CD6> <role 00 = agent>]
//  * Reply, input report 07 read with GetInputReport: [07][length][recipient] then RACE frames
//    05 <type> <u16le len> <u16le opcode> <payload>. The battery is the 0x5D indication of opcode 0x0CD6
//    with payload [status 0][role][percent]; it can follow the 0x5B acknowledgement in the same report.
//    There is no charging flag.
// The query only reads. If the headset is off, or the dongle does not answer this query, nothing is
// shown and the dongle is claimed so no other driver writes to it.
namespace {

constexpr USHORT kVid = 0x3738, kViroDongle = 0x0072;
constexpr USHORT kLivVid = 0x3299, kLivDongle = 0x00A7;
constexpr USHORT kCelerisDongle = 0x00BB;
constexpr BYTE kOutId = 0x06, kInId = 0x07;
constexpr size_t kReportLen = 62;
constexpr BYTE kRaceHead = 0x05, kRaceIndication = 0x5D;
constexpr USHORT kOpBattery = 0x0CD6;
constexpr int kReads = 12, kReadDelayMs = 60;  // the answer arrives within ~40 ms on other Airoha dongles

BYTE CompxChecksum(const BYTE* b) {
    unsigned sum = 0;
    for (int i = 0; i < 16; i++) sum += b[i];
    return (BYTE)(0x55 - sum);
}

bool CompxQuery(HidDev& d, BYTE cmd, std::vector<BYTE>& r) {
    std::vector<BYTE> req(17, 0);
    req[0] = 0x08;
    req[1] = cmd;
    req[16] = CompxChecksum(req.data());
    d.Flush();
    if (!d.Write(req)) return false;
    ULONGLONG end = GetTickCount64() + 500;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0 || d.Read(r, left) < 17) return false;
        if (r[0] == 0x08 && r[1] == cmd && r[16] == CompxChecksum(r.data())) return true;
    }
}

// Celeris 1800's 2.4 GHz receiver uses the read-only EVision keyboard battery request.
// Report 04 echoes the 16-bit request id and command 1A; bytes 8 and 9 are level and charge state.
bool ReadCelerisBattery(HidDev& d, DeviceStatus& s) {
    static USHORT nextId = (USHORT)GetTickCount64();
    if (!nextId) nextId = 1;
    for (int attempt = 0; attempt < 2; ++attempt) {
        USHORT id = nextId++;
        if (!nextId) nextId = 1;
        std::vector<BYTE> req(64, 0);
        req[0] = 0x04;
        req[1] = (BYTE)id;
        req[2] = (BYTE)(id >> 8);
        req[3] = 0x1A;
        d.Flush();
        if (!d.Write(req)) continue;
        ULONGLONG end = GetTickCount64() + 500;
        std::vector<BYTE> r;
        while (true) {
            int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
            if (left <= 0 || d.Read(r, left) < 10) break;
            if (r[0] != 0x04 || r[1] != (BYTE)id || r[2] != (BYTE)(id >> 8) || r[3] != 0x1A) continue;
            if (r[4] || r[5] || r[6] || r[7] || r[8] > 100 || r[9] > 2) continue;
            s.percent = r[8];
            s.charging = r[9] != 0;
            return true;
        }
    }
    return false;
}

bool IsVendorCollection(const HidColl& c) {
    return c.page() == 0xFF13 && c.usage() == 0x0001 && c.inLen() == kReportLen && c.outLen() == kReportLen;
}

// The percent carried by an input report 07, or -1 when it holds no battery indication.
int BatteryPercent(const std::vector<BYTE>& r) {
    if (r.size() < 9 || r[0] != kInId) return -1;
    size_t i = 3;
    while (i + 6 <= r.size()) {
        if (r[i] != kRaceHead) { i++; continue; }
        size_t len = r[i + 2] | (r[i + 3] << 8);
        if (len < 2 || i + 4 + len > r.size()) break;
        USHORT op = (USHORT)(r[i + 4] | (r[i + 5] << 8));
        if (r[i + 1] == kRaceIndication && op == kOpBattery && len >= 5 && r[i + 6] == 0 && r[i + 8] <= 100)
            return r[i + 8];
        i += 4 + len;
    }
    return -1;
}

int ReadLevel(const HidColl& c) {
    HidDev d;
    if (!d.Open(c)) return -1;
    // Report 07 still holds the previous answer, so a read identical to it is not taken as the new one
    // (except the last read, so a steady level is still shown).
    std::vector<BYTE> before;
    if (!d.GetInputReport(kInId, before)) before.clear();
    std::vector<BYTE> req(kReportLen, 0);
    const BYTE ask[] = { kOutId, 0x07, 0x80, kRaceHead, 0x5A, 0x03, 0x00, 0xD6, 0x0C, 0x00 };
    std::copy(std::begin(ask), std::end(ask), req.begin());
    if (!d.Write(req)) return -1;
    for (int i = 0; i < kReads; i++) {
        Sleep(kReadDelayMs);
        std::vector<BYTE> r;
        if (!d.GetInputReport(kInId, r)) continue;
        if (!before.empty() && r == before && i + 1 < kReads) continue;
        int level = BatteryPercent(r);
        if (level >= 0) return level;
    }
    return -1;
}

}  // namespace

void PollEndorfy(PollContext& ctx) {
    // LIV Plus Wireless on its Compx 2.4 GHz receiver (the USB cable and Bluetooth use
    // different identities and are left to the generic HID / Windows battery paths).
    if (!ctx.IsClaimed(kLivVid, kLivDongle)) {
        for (const HidColl* c : ctx.Find(kLivVid, kLivDongle, [](const HidColl& c) {
                 return c.page() == 0xFF02 && c.usage() == 0x0002 && c.inLen() >= 17 && c.outLen() >= 17;
             })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            DeviceStatus s;
            std::vector<BYTE> r;
            bool answered = CompxQuery(d, 0x03, r);
            if (answered) s.connected = r[6] != 0;
            if (!answered || s.connected) {
                if (CompxQuery(d, 0x04, r)) {
                    answered = true;
                    s.connected = true;
                    if (r[6] <= 100) s.percent = r[6];
                    s.charging = r[7] != 0;
                    s.millivolts = (r[8] << 8) | r[9];
                } else if (answered && s.connected) {
                    s.asleep = true;
                }
            }
            if (!answered) continue;
            if (!s.connected) { ctx.Claim(kLivVid, kLivDongle); break; }
            s.key = L"endorfy:liv-plus";
            s.name = L"ENDORFY LIV Plus Wireless";
            s.kind = DeviceKind::Mouse;
            s.via = L"2.4 GHz receiver";
            s.graceSec = 1800;
            ctx.Add(s, kLivVid, kLivDongle);
            break;
        }
    }

    // Celeris 1800 2.4 GHz receiver (3738:00BB), FF1C:0092 vendor collection.
    if (!ctx.IsClaimed(kVid, kCelerisDongle)) {
        for (const HidColl* c : ctx.Find(kVid, kCelerisDongle, [](const HidColl& c) {
                 return c.page() == 0xFF1C && c.usage() == 0x0092 && c.inLen() == 64 && c.outLen() == 64;
             })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            DeviceStatus s;
            if (!ReadCelerisBattery(d, s)) continue;
            s.key = L"endorfy:celeris-1800";
            s.name = L"ENDORFY Celeris 1800";
            s.kind = DeviceKind::Keyboard;
            s.via = L"2.4 GHz receiver";
            s.graceSec = 1800;
            ctx.Add(s, kVid, kCelerisDongle);
            break;
        }
    }

    // 00EE (Onyx White) and 00F0 (Alt Gray) are color variants, untested.
    for (USHORT viro : { kViroDongle, (USHORT)0x00EE, (USHORT)0x00F0 }) {
        if (ctx.IsClaimed(kVid, viro)) continue;
        const auto colls = ctx.Find(kVid, viro, IsVendorCollection);
        if (colls.empty()) continue;
        const HidColl* c = colls[0];
        int level = ReadLevel(*c);
        ctx.Claim(kVid, viro);
        if (level < 0) continue;  // headset off or no answer: leave it out, the tray keeps the last level for graceSec
        DeviceStatus s;
        s.key = L"endorfy:viro";
        s.name = L"ENDORFY Viro Wireless";
        s.kind = DeviceKind::Headset;
        s.via = L"2.4 GHz dongle";
        s.percent = level;
        s.graceSec = 180;
        ctx.Add(s, kVid, viro);
        return;
    }
}

}

void PollEndorfy(PollContext& ctx) { wb_driver_endorfy::PollEndorfy(ctx); }
namespace wb_driver_fifine {
// FIFINE HT6 headset on its 2.4 GHz dongle (3142:00C3). Vendor collection FF90:0001, 64-byte output /
// input report 55:
//   request  55 65 01 00 (state)
//   reply    55 65 <level %> <status> ..   status 03 = charging, 1A = link to the headset lost
//            55 0A ..                      headset off or out of range
// The dongle also sends unsolicited reports, which are skipped. Protocol from HeadsetControl (GPL-3.0,
// lib/devices/fifine_ht6.hpp, from a capture of FIFINE's SoundLink app). Untested here.
namespace {

constexpr USHORT kVid = 0x3142, kHt6Dongle = 0x00C3;

}  // namespace

void PollFifine(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kHt6Dongle)) return;
    auto colls = ctx.Find(kVid, kHt6Dongle, [](const HidColl& c) {
        return c.page() == 0xFF90 && c.usage() == 0x0001 && c.outLen() >= 4 && c.inLen() >= 4;
    });
    if (colls.empty()) return;
    DeviceStatus s;
    s.key = L"fifine:" + Hex4(kHt6Dongle);
    s.name = L"FIFINE HT6";
    s.kind = DeviceKind::Headset;
    s.via = L"2.4 GHz receiver";
    s.graceSec = 60;
    s.connected = false;
    for (const HidColl* c : colls) {
        HidDev d;
        if (!d.Open(*c)) continue;
        std::vector<BYTE> reply;
        bool answered = AskHid(d, { 0x55, 0x65, 0x01, 0x00 }, 1000, [&](const std::vector<BYTE>& r) {
            if (r.size() < 4 || r[0] != 0x55 || (r[1] != 0x65 && r[1] != 0x0A && r[3] != 0x1A)) return false;
            reply = r;
            return true;
        });
        if (!answered) continue;
        if (reply[1] == 0x65 && reply[3] != 0x1A && reply[2] <= 100) {
            s.percent = reply[2];
            s.charging = reply[3] == 0x03;
            s.connected = true;
        }
        break;
    }
    ctx.Add(s, kVid, kHt6Dongle);
}

}

void PollFifine(PollContext& ctx) { wb_driver_fifine::PollFifine(ctx); }
namespace wb_driver_fnatic_eweadn_x23 {
// FNATIC BOLT and EWEADN X23 Pro.

// FNATIC BOLT on its wireless receiver (2F0E:0203) or USB cable (2F0E:0204); from USBPcap captures. A read-only 0C query on the receiver's interface 1 (vendor collection
// 00FF:0001, 65-byte reports) answers 0C LL (level %). The cable's own 0C reply can say 100 % all along, so it is
// never asked: with the cable plugged in the mouse is shown on the cable, charging (inferred, not a hardware flag),
// with the receiver's level, or the last receiver level for up to 15 minutes.
void PollFnatic(PollContext& ctx) {
    constexpr USHORT kVid = 0x2F0E, kReceiver = 0x0203, kCable = 0x0204;
    static int lastLevel = -1;
    static ULONGLONG lastAt = 0;
    auto any = [](const HidColl&) { return true; };
    bool cable = !ctx.Find(kVid, kCable, any).empty(), dongle = !ctx.Find(kVid, kReceiver, any).empty();
    if (!cable && !dongle) return;
    if ((cable && ctx.IsClaimed(kVid, kCable)) || (dongle && ctx.IsClaimed(kVid, kReceiver))) return;
    int level = -1;
    if (dongle) {
        for (const HidColl* c : ctx.Find(kVid, kReceiver, [](const HidColl& c) {
                 return c.iface == 1 && c.page() == 0x00FF && c.usage() == 0x0001 && c.inLen() == 65 && c.outLen() == 65;
             })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            if (AskHid(d, { 0x00, 0x0C }, 1200, [&](const std::vector<BYTE>& r) {
                    if (r.size() != 64 || r[0] != 0x0C || r[1] > 100) return false;
                    level = r[1];
                    return true;
                }))
                break;
        }
    }
    ULONGLONG now = GetTickCount64();
    if (level >= 0) {
        lastLevel = level;
        lastAt = now;
    } else if (lastLevel >= 0 && now - lastAt <= 15 * 60 * 1000) {
        level = lastLevel;
    } else {
        lastLevel = -1;
    }
    DeviceStatus s;
    s.key = L"fnatic:bolt";
    s.name = L"FNATIC BOLT";
    s.kind = DeviceKind::Mouse;
    s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
    s.graceSec = 60;
    s.percent = level;
    s.charging = cable && level != 100;
    if (!cable && level < 0) s.connected = false;
    ctx.Add(s, kVid, cable ? kCable : kReceiver);
    if (cable) ctx.Claim(kVid, kCable);
    if (dongle) ctx.Claim(kVid, kReceiver);
}

// EWEADN X23 Pro on its 2.4 GHz receiver (04F3:026F, "X23 Pro Receiver"). Protocol as documented by
// eweadn-battery-tray (MIT, github.com/17iii/eweadn-battery-tray, EweadnBattery.cs), verified on real 04F3:026F
// hardware: the 000A:0000 collection (32-byte input report) pushes
// 04 01 02 02 LL ... (LL = level %) about every 5 s with nothing written. No charging flag. The handle stays open
// between polls so the reports queue up.
void PollEweadnX23(PollContext& ctx) {
    constexpr USHORT kVid = 0x04F3, kPid = 0x026F;
    static std::map<std::wstring, std::unique_ptr<HidDev>> open;
    if (ctx.IsClaimed(kVid, kPid)) return;
    auto colls = ctx.Find(kVid, kPid, [](const HidColl& c) { return c.page() == 0x000A && c.inLen() == 32; });
    if (colls.empty()) {
        open.clear();
        return;
    }
    DeviceStatus s;
    s.key = L"eweadn:026f";
    s.name = L"EWEADN X23 Pro";
    s.kind = DeviceKind::Mouse;
    s.via = L"2.4 GHz receiver";
    s.graceSec = 1800;
    s.connected = false;
    for (const HidColl* c : colls) {
        auto& d = open[c->path];
        bool fresh = !d;
        if (fresh) {
            d = std::make_unique<HidDev>();
            if (!d->OpenReadOnly(*c)) { open.erase(c->path); continue; }
        }
        // A handle open since the last poll has queued every report: nothing there means the mouse is off.
        ULONGLONG end = GetTickCount64() + (fresh ? 6000 : 0);
        std::vector<BYTE> r;
        int level = -1;
        int n;
        // Drain what queued since the last poll (the newest counts), then wait for one if nothing was there.
        // Windows queues up to 32 reports; the cap keeps a device that never pauses from holding up the poll.
        for (int reads = 0; reads < 64 && (n = d->Read(r, 30)) >= 0; reads++)
            if (r.size() >= 5 && r[0] == 0x04 && (r[1] | r[2] | r[3]) && r[4] <= 100) level = r[4];
        while (level < 0 && n != HidDev::kReadError) {
            int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
            if (left <= 0 || (n = d->Read(r, left)) < 0) break;
            if (r.size() >= 5 && r[0] == 0x04 && (r[1] | r[2] | r[3]) && r[4] <= 100) level = r[4];
        }
        if (n == HidDev::kReadError) open.erase(c->path);  // e.g. replugged: reopened at the next poll
        if (level >= 0) {
            s.percent = level;
            s.connected = true;
            break;
        }
    }
    ctx.Add(s, kVid, kPid);
}

}

void PollFnatic(PollContext& ctx) { wb_driver_fnatic_eweadn_x23::PollFnatic(ctx); }
void PollEweadnX23(PollContext& ctx) { wb_driver_fnatic_eweadn_x23::PollEweadnX23(ctx); }
namespace wb_driver_fractal {
// Fractal Design Scape headset (VID 36BC): 2.4 GHz dongle (PID 0001) or the headset itself on its
// USB-C cable (PID 2001). Both expose a 64-byte vendor collection on usage page FF00 / usage 01.
//
// Requests are output report 0x02: [0x02][device type][command]. The reply is an input report 0x02
// echoing the device type and command, followed by the payload.
//   GET_DEVICE_STATE = 0x21, sent to device type 0x11 (dongle) or 0xF1 (headset).
//   Dongle reply:  payload byte 3 = 1 when the headset is linked to it.
//   Headset reply: payload byte 14 = battery level in percent. Through the dongle the request is
//                  relayed to the headset over the air; on the cable it is answered directly.
// Byte offsets count from the device type (WebHID's DataView, which excludes the report id), so the
// hidapi-style buffer below is shifted by one.
//
// Source: Fractal's own WebHID configurator, Adjust Pro (adjust.fractal-design.com): classes
// BTDongle / Headset, getUpdatedDeviceState(), constants P911.REPORT_ID = 2,
// DEVICE_TYPE_FACTORY_DONGLE = 17, DEVICE_TYPE_FACTORY_HEADSET = 241, GET_DEVICE_STATE_CMD = 33.
// Adjust Pro does not read a charging flag. Payload byte 22 reads 1 with the headset on its USB cable
// and 0 over the air (checked on a Scape, firmware as shipped in 2026); it is used as the charging bit.
// The headset unlinks from the dongle while it sits on its charging stand, so it then shows as off.
namespace {

constexpr BYTE kReportId = 0x02;
constexpr BYTE kTypeDongle = 0x11;
constexpr BYTE kTypeHeadset = 0xF1;
constexpr BYTE kGetDeviceState = 0x21;

// Sends GET_DEVICE_STATE to `type` and waits for its reply (one absolute 1 s deadline).
bool GetState(HidDev& d, BYTE type, std::vector<BYTE>& r) {
    d.Flush();
    if (!d.Write({ kReportId, type, kGetDeviceState })) return false;
    ULONGLONG end = GetTickCount64() + 1000;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0) return false;
        int n = d.Read(r, left);
        if (n < 0) return false;
        if (n >= 24 && r[0] == kReportId && r[1] == type && r[2] == kGetDeviceState) return true;
    }
}

}  // namespace

void PollFractal(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(0x36BC)) {
        if (pid != 0x0001 && pid != 0x2001) continue;
        bool cable = pid == 0x2001;
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) {
                 return c.page() == 0xFF00 && c.usage() == 0x0001 && c.outLen() >= 4 && c.inLen() >= 24;
             })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            DeviceStatus s;
            s.key = L"fractal:scape";  // same entry on the dongle and on the cable
            s.name = L"Fractal Scape";
            s.kind = DeviceKind::Headset;
            s.via = cable ? L"USB cable" : L"2.4 GHz dongle";
            std::vector<BYTE> r;
            if (!cable) {
                if (!GetState(d, kTypeDongle, r)) continue;
                if (r[4] != 1) {  // dongle answers, headset off, out of range or on its stand
                    s.connected = false;
                    ctx.Add(s, vid, pid);
                    break;
                }
            }
            if (!GetState(d, kTypeHeadset, r) || r[15] > 100) continue;
            s.percent = r[15];
            s.charging = r[23] == 1;
            ctx.Add(s, vid, pid);
            break;
        }
    }
}

}

void PollFractal(PollContext& ctx) { wb_driver_fractal::PollFractal(ctx); }
namespace wb_driver_gamebooster {
// GAMEBOOSTER GB-WM18W mouse on its receiver (36A4:4001) or cable (B6A4:4000), and other mice with the same exchange.
// Protocol from the vendor's app, confirmed on both links (BatteryHub issue #4261). Vendor collection FF01:0001,
// 41-byte feature report 06:
//   request  06 00 [selector] 81 [seq] 00 00 00 03 00 ...
//   reply    06 00 [selector] 81 [seq] 00 00 00 03 [link] [level] ...
//            link: 1 while the mouse is linked to the receiver, 0 on the cable; level: bit 7 = charging, bits 0..6 = %
// The reply takes about 80 ms, and byte 8 is 0 until it is there. While the mouse sleeps or is off, the receiver
// answers with an empty report.
// FURYCUBE G11 (B832:0011): the same exchange with selector 10, and its app waits 310 ms (BatteryHub issue #4588).
namespace {

struct Model {
    USHORT vid, pid;
    const wchar_t* name;
    bool cable;
    BYTE selector = 0;
};
constexpr Model kModels[] = {
    { 0x36A4, 0x4001, L"GAMEBOOSTER GB-WM18W", false },
    { 0x36A4, 0x4000, L"GAMEBOOSTER GB-WM18W", true },  // untested
    { 0xB6A4, 0x4001, L"GAMEBOOSTER GB-WM18W", false },  // untested
    { 0xB6A4, 0x4000, L"GAMEBOOSTER GB-WM18W", true },
    // The same collection, untested. The even ids are taken as cables, like the ones above.
    { 0xB6A4, 0x40C1, L"AULA SC580 EVO", false },
    { 0xB6A4, 0x40A1, L"Fantech KANATA Wireless WG9RD", false },
    { 0xB6A4, 0x4091, L"EWEADN G2 SE", false },
    { 0xB6A4, 0x4101, L"SXS W909", false },
    { 0xB6A4, 0x4100, L"W908 wireless mouse", true },
    { 0x36A4, 0x4081, L"GPW-II wireless mouse", false },
    { 0x36A4, 0x4080, L"EGA M15", true },
    { 0xB832, 0x0011, L"FURYCUBE G11", false, 0x10 },
    { 0xB832, 0x0010, L"FURYCUBE G11", true, 0x10 },
};
constexpr int kFeatLen = 41;

enum class Reply { None, Empty, Status };

Reply QueryStatus(HidDev& d, BYTE selector, BYTE& link, BYTE& level) {
    static BYTE seq = 0;
    const int attempts = selector ? 3 : 5, waitMs = selector ? 310 : 80;
    Reply result = Reply::None;
    for (int attempt = 0; attempt < attempts; ++attempt) {
        if (++seq == 0) seq = 1;
        std::vector<BYTE> req(kFeatLen, 0);
        req[0] = 0x06;
        req[2] = selector;
        req[3] = 0x81;
        req[4] = seq;
        req[8] = 3;
        if (!d.SetFeature(req)) return result;
        Sleep(waitMs);
        std::vector<BYTE> r;
        if (!d.GetFeature(0x06, r) || r.size() < 12 || r[0] != 0x06) continue;
        if (std::all_of(r.begin() + 1, r.end(), [](BYTE b) { return b == 0; })) {
            result = Reply::Empty;
            continue;
        }
        if (r[2] != selector || r[3] != 0x81 || r[4] != seq || r[8] == 0) continue;
        link = r[9];
        level = r[10];
        return Reply::Status;
    }
    return result;
}

}  // namespace

void PollGamebooster(PollContext& ctx) {
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(m.vid, m.pid)) continue;
        for (const HidColl* c : ctx.Find(m.vid, m.pid, [](const HidColl& c) {
                 return c.page() == 0xFF01 && c.usage() == 0x0001 && c.featLen() == kFeatLen;
             })) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            BYTE link = 0, level = 0;
            const Reply reply = QueryStatus(d, m.selector, link, level);
            if (reply == Reply::None) continue;
            DeviceStatus s;
            s.key = L"gamebooster:" + Hex4(m.vid) + L":" + Hex4(m.pid);
            s.name = m.name;
            s.kind = DeviceKind::Mouse;
            s.via = m.cable ? L"USB cable" : L"2.4 GHz receiver";
            if (reply == Reply::Empty) {
                s.asleep = true;
            } else if (!m.cable && link == 0) {
                s.connected = false;
            } else {
                s.percent = Clamp100(level & 0x7F);
                s.charging = (level & 0x80) != 0;
            }
            ctx.Add(s, m.vid, m.pid);
            break;
        }
    }
}

}

void PollGamebooster(PollContext& ctx) { wb_driver_gamebooster::PollGamebooster(ctx); }
namespace wb_driver_gamesir {
// GameSir Nova Lite / Nova 2 / Nova 2 Lite on the 2.4 GHz receiver (3537:1098) or a USB cable.
// XInput reports these as a wired pad, so the battery is read from the vendor collection
// (usage page FF7A, 64-byte reports, no report ID) with the "device info" query GameSir's own
// client uses:
//   Request: 01 01
//   Reply:   [0]=01, [1..5] receiver address, [10..11] receiver firmware, [18] battery:
//            0..100 percent, FF = charging (no percentage while on the cable)
// Unsolicited "F4 00" state frames arrive on the same collection and are skipped.
// Nova Vision (1141 cable / 10BD wireless) and T3XS (105A / 10BE) answer the same query, with bit 7 of [18] =
// charging and the low 7 bits = percent. Cyclone 3 (10ED / 10EF) and N3S (10E8 / 10E9) have a "base info" query on
// FF7A instead:
//   Request: 20 00 04 24
//   Reply:   20 00 23 ..., [21] = percent, [22] = 1 while on USB or the dock
// Both are from GameSir's client (BatteryHub issue #2787), untested.
// Protocol reference: github.com/WWWyyy452/GamesirBatteryTray and
// github.com/AJAY0406/Gamesir-Nova-2-Lite-Battery-Detection (both MIT).

namespace {

const USHORT kVid = 0x3537;

// 1098: receiver with a controller linked (it re-enumerates under another id when the pad is off).
// 100F: Nova 2 Lite on a cable.
bool IsNova(USHORT pid) { return pid == 0x1098 || pid == 0x100F || pid == 0x1040; }  // 1040: Nova Lite 2 receiver (same FF7A collection; untested)
bool IsNovaBit7(USHORT pid) { return pid == 0x1141 || pid == 0x10BD || pid == 0x105A || pid == 0x10BE; }
bool IsCyclone3(USHORT pid) { return pid == 0x10ED || pid == 0x10EF || pid == 0x10E8 || pid == 0x10E9; }
bool IsNovaCable(USHORT pid) { return pid == 0x100F || pid == 0x1141 || pid == 0x105A; }

const wchar_t* NovaName(USHORT pid) {
    if (pid == 0x1141 || pid == 0x10BD) return L"GameSir Nova Vision";
    if (pid == 0x105A || pid == 0x10BE) return L"GameSir T3XS";
    return L"GameSir Nova";
}

void PollCyclone3(PollContext& ctx, USHORT vid, USHORT pid) {
    for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) { return c.page() == 0xFF7A && c.outLen() >= 6 && c.inLen() >= 36; })) {
        HidDev d;
        if (!d.Open(*c)) continue;
        d.Flush();
        if (!d.Write({ 0x00, 0x20, 0x00, 0x04, 0x24 })) continue;
        std::vector<BYTE> r;
        bool found = false;
        ULONGLONG end = GetTickCount64() + 800;
        while (!found && (LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
            int n = d.Read(r, 200);
            if (n == HidDev::kReadError) break;
            if (n < 35) continue;
            found = r[0] == 0x20 && r[1] == 0x00 && r[2] == 0x23 && r[21] <= 100;
        }
        if (!found) continue;
        DeviceStatus s;
        s.key = L"gamesir:" + Hex4(pid);
        s.name = (pid == 0x10E8 || pid == 0x10E9) ? L"GameSir N3S" : L"GameSir Cyclone 3";
        s.kind = DeviceKind::Gamepad;
        s.via = L"2.4 GHz receiver or USB";
        s.percent = r[21];
        s.charging = r[22] == 1;
        ctx.Add(s, vid, pid);
        break;
    }
}

}  // namespace

void PollGameSir(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(kVid)) {
        if (IsCyclone3(pid)) {
            PollCyclone3(ctx, vid, pid);
            continue;
        }
        const bool bit7 = IsNovaBit7(pid);
        if (!IsNova(pid) && !bit7) continue;
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) { return c.page() == 0xFF7A && c.outLen() >= 3; })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            d.Flush();
            if (!d.Write({ 0x00, 0x01, 0x01 })) continue;
            std::vector<BYTE> r;
            bool found = false;
            ULONGLONG end = GetTickCount64() + 800;
            while (!found && (LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
                int n = d.Read(r, 200);
                if (n == HidDev::kReadError) break;
                if (n < 19) continue;
                if (r[0] != 0x01) continue;  // state frame (F4 00 ...) or anything else
                found = true;
            }
            if (!found) continue;
            const int level = bit7 ? r[18] & 0x7F : r[18];
            if (level > 100 && (bit7 || level != 0xFF)) continue;
            DeviceStatus s;
            s.key = L"gamesir:" + Hex4(pid);
            s.name = NovaName(pid);
            s.kind = DeviceKind::Gamepad;
            s.via = IsNovaCable(pid) ? L"USB cable" : L"2.4 GHz receiver";
            s.charging = bit7 ? (r[18] & 0x80) != 0 : level == 0xFF;
            if (level <= 100) s.percent = level;  // otherwise it stays -1: the last known value is kept
            ctx.Add(s, vid, pid);
            break;
        }
    }
}

}

void PollGameSir(PollContext& ctx) { wb_driver_gamesir::PollGameSir(ctx); }

namespace wb_driver_generic {
// Fallbacks that work for any vendor:
//  * HID devices exposing a standard battery usage (Generic Device Controls "Battery Strength",
//    Battery System "Absolute State Of Charge") in a feature or input report.
//  * Bluetooth devices: Windows keeps the level it reads over HFP (classic) or the GATT Battery
//    Service (LE) in a device property, the same value Settings > Bluetooth & devices shows.

// Plausibility rules for battery levels read through the generic paths (the HID battery usage and
// Windows' Bluetooth battery property), where the device itself is not known to any driver.
namespace battery_sanity {

// A device that answers at all is not at a true 0%: at an empty battery a mouse, keyboard or headset
// stops working long before it could report it. A 0 there comes from a battery field the device
// declares but never fills in (BatteryHub issue #9: a Promate SamoTri mouse always showed 0%). It is
// shown as "no reading" instead of a false empty battery. A device charging at 0% is plausible and kept.
inline int GenericLevel(int percent, bool charging) {
    if (percent < 0 || percent > 100) return -1;
    if (percent == 0 && !charging) return -1;
    return percent;
}

// A HID battery value as a percentage, or -1. Apple devices (USB vendor id 05AC, Bluetooth vendor id 004C) report
// a plain percentage while declaring a 0-255 range; Linux handles them with HID_BATTERY_QUIRK_PERCENT.
inline int ScaleHidBattery(USHORT vid, ULONG val, LONG logicalMin, LONG logicalMax) {
    if ((vid == 0x05AC || vid == 0x004C) && val <= 100) return (int)val;
    if (logicalMax > logicalMin) return Clamp100((int)(((LONG)val - logicalMin) * 100 / (logicalMax - logicalMin)));
    return val <= 100 ? (int)val : -1;
}

}  // namespace battery_sanity

namespace {

bool IsBatteryUsage(USHORT page, USAGE usage) {
    return (page == 0x06 && usage == 0x20) || (page == 0x85 && usage == 0x65);
}

const DEVPROPKEY kBtBattery = { { 0x104EA319, 0x6EE2, 0x4701, { 0xBD, 0x47, 0x8D, 0xDB, 0xF4, 0x25, 0xBB, 0xE5 } }, 2 };
const DEVPROPKEY kIsConnected = { { 0x83DA6326, 0x97A6, 0x4088, { 0x94, 0x53, 0xA1, 0x92, 0x3F, 0x57, 0x3B, 0x29 } }, 15 };
const DEVPROPKEY kClassOfDevice = { { 0x2BD67D8B, 0x8BEB, 0x48D5, { 0x87, 0xE0, 0x6C, 0xDA, 0x34, 0x28, 0x04, 0x0A } }, 10 };

DeviceKind KindFromClassOfDevice(UINT32 cod) {
    UINT32 major = (cod >> 8) & 0x1F, minor = (cod >> 2) & 0x3F;
    if (major == 0x02) return DeviceKind::Phone;
    if (major == 0x04) return DeviceKind::Headset;
    if (major == 0x05) {
        if ((minor & 0x0F) == 0x01 || (minor & 0x0F) == 0x02) return DeviceKind::Gamepad;
        if ((minor >> 4) == 1) return DeviceKind::Keyboard;
        if ((minor >> 4) == 2) return DeviceKind::Mouse;
    }
    return DeviceKind::Other;
}

std::wstring StrProp(HDEVINFO di, SP_DEVINFO_DATA* dd, const DEVPROPKEY& key) {
    DEVPROPTYPE t;
    wchar_t buf[256] = {};
    if (SetupDiGetDevicePropertyW(di, dd, &key, &t, (PBYTE)buf, sizeof(buf) - sizeof(wchar_t), nullptr, 0) && t == DEVPROP_TYPE_STRING)
        return buf;
    return L"";
}

// Container properties like the category are string lists; only the first entry matters here.
std::wstring FirstStringProp(HDEVINFO di, SP_DEVINFO_DATA* dd, const DEVPROPKEY& key) {
    DEVPROPTYPE t;
    wchar_t buf[256] = {};
    if (SetupDiGetDevicePropertyW(di, dd, &key, &t, (PBYTE)buf, sizeof(buf) - sizeof(wchar_t), nullptr, 0) &&
        (t == DEVPROP_TYPE_STRING_LIST || t == DEVPROP_TYPE_STRING))
        return buf;
    return L"";
}

// LE devices (BTHLE\DEV_...) usually have no Class of Device, but Windows still files them under a
// category for Settings > Bluetooth & devices.
DeviceKind KindFromCategory(const std::wstring& c) {
    if (c == L"Communication.Phone" || c.rfind(L"Communication.Phone.", 0) == 0) return DeviceKind::Phone;
    if (c == L"Input.Keyboard") return DeviceKind::Keyboard;
    if (c == L"Input.Mouse") return DeviceKind::Mouse;
    if (c == L"Input.Gaming") return DeviceKind::Gamepad;
    if (c.rfind(L"Communication.Headset", 0) == 0 || c == L"Audio.Headphones") return DeviceKind::Headset;
    return DeviceKind::Other;
}

// Bluetooth LE keyboards that also expose a mouse collection (for the knob or macros), so
// KindFromCollections would call them a mouse. Matched on the exact HID vid/pid seen on the LE link:
// 3151:4013 Attack Shark K86 (Rongyuan firmware), 19F5:324A NuPhy WH80, 0C45:FEFE AJAZZ V83 Pro and
// MINI60HE MAX-1 (both reuse their 2.4 GHz dongle's ids over Bluetooth).
DeviceKind KindFromBleIds(USHORT vid, USHORT pid) {
    if (vid == 0x3151 && pid == 0x4013) return DeviceKind::Keyboard;
    if (vid == 0x19F5 && pid == 0x324A) return DeviceKind::Keyboard;
    if (vid == 0x0C45 && pid == 0xFEFE) return DeviceKind::Keyboard;
    return DeviceKind::Other;
}

// Same trap as above, but keyed off the collection layout instead of a fixed vid/pid list: a keyboard
// with a knob or macro keys exposes one extra mouse collection, and KindFromCollections sees the
// mouse first. A real mouse that emulates a few keyboard keys still has a single keyboard collection,
// so two or more keyboard collections (usage page 0x01 / usage 0x06) mean this is a keyboard.
DeviceKind KindFromDuplicateKeyboardCollections(const std::vector<HidColl>& all, USHORT vid, USHORT pid) {
    int keyboards = 0;
    for (const auto& c : all) {
        if (c.vid != vid || c.pid != pid || c.page() != 0x01) continue;
        if (c.usage() == 0x06 && ++keyboards >= 2) return DeviceKind::Keyboard;
    }
    return DeviceKind::Other;
}

// Whether `btName` is the Bluetooth name of a device listed as `vendorName`, ignoring case. Renaming a Bluetooth
// device often keeps the model and adds an owner: "Jabra Evolve3 85 - Office".
bool IsSameDeviceName(const std::wstring& vendorName, const std::wstring& btName) {
    if (vendorName.empty() || _wcsnicmp(vendorName.c_str(), btName.c_str(), vendorName.size()) != 0) return false;
    return btName.size() == vendorName.size() || btName.compare(vendorName.size(), 3, L" - ") == 0;
}

// Bluetooth entries are identified by their container id (two Xbox controllers can share a name);
// devices reported by other drivers, which can also say via "Bluetooth", are matched by name.
bool IsDuplicateBluetoothDevice(const DeviceStatus& candidate, const std::vector<DeviceStatus>& existing) {
    for (const auto& other : existing) {
        if (other.key == candidate.key) return true;
        if (other.key.rfind(L"bt:", 0) != 0 && IsSameDeviceName(other.name, candidate.name)) return true;
    }
    return false;
}

std::wstring StripServiceSuffix(std::wstring n) {
    for (const wchar_t* suf : { L" Hands-Free AG", L" Hands-Free", L" Avrcp Transport", L" Stereo", L" Audio Gateway" }) {
        size_t l = wcslen(suf);
        if (n.size() > l && n.compare(n.size() - l, l, suf) == 0) return n.substr(0, n.size() - l);
    }
    return n;
}

// Container id ("{...}") of the physical device an HID interface belongs to, formatted like
// PollBluetooth's keys, or "" if unknown.
std::wstring ContainerOf(const std::wstring& path) {
    HDEVINFO di = SetupDiCreateDeviceInfoList(nullptr, nullptr);
    if (di == INVALID_HANDLE_VALUE) return L"";
    std::wstring result;
    SP_DEVICE_INTERFACE_DATA ifd{ sizeof(ifd) };
    SP_DEVINFO_DATA dd{ sizeof(dd) };
    GUID g{};
    DEVPROPTYPE t;
    if (SetupDiOpenDeviceInterfaceW(di, path.c_str(), 0, &ifd) &&
        SetupDiGetDeviceInterfaceDetailW(di, &ifd, nullptr, 0, nullptr, &dd) == FALSE && dd.DevInst &&
        SetupDiGetDevicePropertyW(di, &dd, &DEVPKEY_Device_ContainerId, &t, (PBYTE)&g, sizeof(g), nullptr, 0) &&
        t == DEVPROP_TYPE_GUID) {
        wchar_t buf[64];
        StringFromGUID2(g, buf, 64);
        result = buf;
    }
    SetupDiDestroyDeviceInfoList(di);
    return result;
}

// Charging state from the USB HID Battery System page (0x85) in the report that carried the level:
// 0x44 Charging, 0x45 Discharging, 0x46 Fully Charged, 0xD0 AC Present, declared either as buttons or
// as 1-bit / 8-bit values. Devices without these usages are left as not charging.
void ReadHidCharge(HIDP_REPORT_TYPE type, PHIDP_PREPARSED_DATA pp, std::vector<BYTE>& report, DeviceStatus& s) {
    bool charging = false, full = false, ac = false, discharging = false;
    PCHAR buf = (PCHAR)report.data();
    ULONG len = (ULONG)report.size();
    ULONG max = HidP_MaxUsageListLength(type, 0x85, pp);
    if (max) {
        std::vector<USAGE> on(max);
        ULONG count = max;
        if (HidP_GetUsages(type, 0x85, 0, on.data(), &count, pp, buf, len) == HIDP_STATUS_SUCCESS) {
            for (ULONG i = 0; i < count; i++) {
                charging |= on[i] == 0x44;
                discharging |= on[i] == 0x45;
                full |= on[i] == 0x46;
                ac |= on[i] == 0xD0;
            }
        }
    }
    USHORT n = 0;
    if (HidP_GetValueCaps(type, nullptr, &n, pp) == HIDP_STATUS_BUFFER_TOO_SMALL && n) {
        std::vector<HIDP_VALUE_CAPS> vc(n);
        if (HidP_GetValueCaps(type, vc.data(), &n, pp) == HIDP_STATUS_SUCCESS) {
            for (const auto& v : vc) {
                USAGE u = v.IsRange ? v.Range.UsageMin : v.NotRange.Usage;
                if (v.UsagePage != 0x85 || (u != 0x44 && u != 0x45 && u != 0x46 && u != 0xD0)) continue;
                ULONG val = 0;
                if (HidP_GetUsageValue(type, 0x85, v.LinkCollection, u, &val, pp, buf, len) != HIDP_STATUS_SUCCESS || !val) continue;
                charging |= u == 0x44;
                discharging |= u == 0x45;
                full |= u == 0x46;
                ac |= u == 0xD0;
            }
        }
    }
    s.charging = charging || full || (ac && !discharging);
}

bool IsBluetoothHid(std::wstring path) {
    for (auto& ch : path) ch = (wchar_t)towlower(ch);
    return path.find(L"{00001124-0000-1000-8000-00805f9b34fb}") != std::wstring::npos ||
           path.find(L"{00001812-0000-1000-8000-00805f9b34fb}") != std::wstring::npos;
}

}  // namespace

void PollGenericHid(PollContext& ctx) {
    // Drawing tablets and pen displays (any collection on the Digitizers page 0D) are never read:
    // polling one for a battery report flipped the Y axis of an XP-Pen Deco Fun S (BatteryHub issue #232).
    std::set<std::pair<USHORT, USHORT>> digitizers;
    for (const auto& c : ctx.colls)
        if (c.page() == 0x0D) digitizers.insert({ c.vid, c.pid });
    for (const auto& c : ctx.colls) {
        if (ctx.IsClaimed(c.vid, c.pid)) continue;
        if (c.page() == 0x84 || c.page() == 0x85) continue;  // UPS / power supplies
        if (digitizers.count({ c.vid, c.pid })) continue;
        if (!c.caps.NumberFeatureValueCaps && !c.caps.NumberInputValueCaps) continue;
        // Same physical device already shown with Windows' Bluetooth level (its HID field can read 0).
        if (!ctx.btContainers.empty() && ctx.btContainers.count(ContainerOf(c.path))) continue;
        HANDLE h = CreateFileW(c.path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;
        PHIDP_PREPARSED_DATA pp;
        if (!HidD_GetPreparsedData(h, &pp)) { CloseHandle(h); continue; }

        int pct = -1;
        DeviceStatus s;
        for (HIDP_REPORT_TYPE type : { HidP_Feature, HidP_Input }) {
            USHORT n = type == HidP_Feature ? c.caps.NumberFeatureValueCaps : c.caps.NumberInputValueCaps;
            USHORT len = type == HidP_Feature ? c.featLen() : c.inLen();
            if (!n || !len) continue;
            std::vector<HIDP_VALUE_CAPS> vc(n);
            if (HidP_GetValueCaps(type, vc.data(), &n, pp) != HIDP_STATUS_SUCCESS) continue;
            for (USHORT i = 0; i < n && pct < 0; i++) {
                const auto& v = vc[i];
                USAGE u = v.IsRange ? v.Range.UsageMin : v.NotRange.Usage;
                if (!IsBatteryUsage(v.UsagePage, u)) continue;
                std::vector<BYTE> buf(len, 0);
                buf[0] = v.ReportID;
                BOOL got = type == HidP_Feature ? HidD_GetFeature(h, buf.data(), len) : HidD_GetInputReport(h, buf.data(), len);
                if (!got) continue;
                ULONG val = 0;
                if (HidP_GetUsageValue(type, v.UsagePage, v.LinkCollection, u, &val, pp, (PCHAR)buf.data(), len) != HIDP_STATUS_SUCCESS)
                    continue;
                pct = battery_sanity::ScaleHidBattery(c.vid, val, v.LogicalMin, v.LogicalMax);
                // Apple devices on Bluetooth set Fully Charged (85:46) while running on battery.
                if (pct >= 0 && c.vid != 0x004C) ReadHidCharge(type, pp, buf, s);
            }
            if (pct >= 0) break;
        }
        HidD_FreePreparsedData(pp);
        CloseHandle(h);
        if (pct < 0) continue;
        s.name = HidProduct(c);
        if (s.name.empty()) s.name = L"Wireless device";
        s.key = L"hid:" + Hex4(c.vid) + L":" + Hex4(c.pid);
        s.via = IsBluetoothHid(c.path) ? L"Bluetooth" : L"HID";
        s.kind = KindFromCollections(ctx.colls, c.vid, c.pid);
        if (s.kind == DeviceKind::Other) s.kind = GuessKind(s.name);
        s.percent = battery_sanity::GenericLevel(pct, s.charging);  // a declared but unused field reads 0
        ctx.Add(s, c.vid, c.pid);
    }
}

void PollBluetooth(PollContext& ctx) {
    HDEVINFO di = SetupDiGetClassDevsW(nullptr, nullptr, nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT);
    if (di == INVALID_HANDLE_VALUE) return;

    struct Found { int pct; std::wstring name; bool connected; };
    std::map<std::wstring, std::wstring> containerName;  // container id -> name of the main BT device node
    std::map<std::wstring, UINT32> containerCod;         // container id -> class of device
    std::map<std::wstring, std::wstring> containerCat;   // container id -> device container category
    std::map<std::wstring, bool> containerConn;          // container id -> main BT device node connected
    std::map<std::wstring, Found> battery;
    SP_DEVINFO_DATA dd{ sizeof(dd) };
    for (DWORD i = 0; SetupDiEnumDeviceInfo(di, i, &dd); i++) {
        wchar_t inst[512];
        if (!SetupDiGetDeviceInstanceIdW(di, &dd, inst, 512, nullptr)) continue;
        if (wcsncmp(inst, L"BTHENUM\\", 8) && wcsncmp(inst, L"BTHLE\\", 6) && wcsncmp(inst, L"BTHLEDEVICE\\", 12)) continue;

        GUID container{};
        DEVPROPTYPE t;
        std::wstring cid = inst;
        if (SetupDiGetDevicePropertyW(di, &dd, &DEVPKEY_Device_ContainerId, &t, (PBYTE)&container, sizeof(container), nullptr, 0)) {
            wchar_t g[64];
            StringFromGUID2(container, g, 64);
            cid = g;
        }
        std::wstring name = StrProp(di, &dd, DEVPKEY_Device_FriendlyName);
        if (name.empty()) name = StrProp(di, &dd, DEVPKEY_Device_DeviceDesc);
        if (!wcsncmp(inst, L"BTHENUM\\DEV_", 12) || !wcsncmp(inst, L"BTHLE\\DEV_", 10)) {
            containerName[cid] = name;
            UINT32 cod = 0;
            if (SetupDiGetDevicePropertyW(di, &dd, &kClassOfDevice, &t, (PBYTE)&cod, sizeof(cod), nullptr, 0) && t == DEVPROP_TYPE_UINT32)
                containerCod[cid] = cod;
            std::wstring cat = FirstStringProp(di, &dd, DEVPKEY_DeviceContainer_Category);
            if (!cat.empty()) containerCat[cid] = cat;
            DEVPROP_BOOLEAN conn;
            // Classic and LE nodes can share one container: it is connected when either one is.
            if (SetupDiGetDevicePropertyW(di, &dd, &kIsConnected, &t, (PBYTE)&conn, sizeof(conn), nullptr, 0) &&
                t == DEVPROP_TYPE_BOOLEAN)
                containerConn[cid] = containerConn[cid] || conn != DEVPROP_FALSE;
        }

        BYTE pct = 0;
        if (!SetupDiGetDevicePropertyW(di, &dd, &kBtBattery, &t, &pct, sizeof(pct), nullptr, 0) || t != DEVPROP_TYPE_BYTE) continue;
        // The service node's own connected flag is only a fallback: headphones keep their level on the
        // Hands-Free node, which reads as disconnected while audio runs over A2DP. The main device node
        // decides below when there is one.
        DEVPROP_BOOLEAN conn = DEVPROP_TRUE;
        if (!SetupDiGetDevicePropertyW(di, &dd, &kIsConnected, &t, (PBYTE)&conn, sizeof(conn), nullptr, 0) ||
            t != DEVPROP_TYPE_BOOLEAN)
            conn = DEVPROP_TRUE;
        ULONG st = 0, prob = 0;
        if (CM_Get_DevNode_Status(&st, &prob, dd.DevInst, 0) == CR_SUCCESS && (st & DN_HAS_PROBLEM)) continue;
        if (pct > 100) continue;
        auto prev = battery.find(cid);
        if (prev != battery.end() && prev->second.connected && conn == DEVPROP_FALSE) continue;  // prefer a live node
        battery[cid] = { pct, StripServiceSuffix(name), conn != DEVPROP_FALSE };
    }
    SetupDiDestroyDeviceInfoList(di);

    // Physical devices a driver above already reported over a HID interface on the Bluetooth link
    // itself (e.g. Logitech HID++ names the LIFT "Logitech LIFT VERTICAL ERGONOMIC MOUSE" while
    // Bluetooth calls it "LIFT", so a name check misses it).
    std::set<std::wstring> reported;
    std::map<std::wstring, std::pair<USHORT, USHORT>> hidIds;  // container id -> HID vid/pid on that device
    for (const auto& c : ctx.colls) {
        std::wstring cont = ContainerOf(c.path);
        hidIds[cont] = { c.vid, c.pid };
        if (ctx.IsClaimed(c.vid, c.pid)) reported.insert(cont);
    }

    for (auto& [cid, f] : battery) {
        if (reported.count(cid)) continue;
        auto mc = containerConn.find(cid);
        if (mc != containerConn.end() ? !mc->second : !f.connected) continue;
        DeviceStatus s;
        s.key = L"bt:" + cid;
        auto it = containerName.find(cid);
        s.name = (it != containerName.end() && !it->second.empty()) ? it->second : f.name;
        if (s.name.empty()) s.name = L"Bluetooth device";
        if (IsDuplicateBluetoothDevice(s, ctx.out)) continue;
        s.via = L"Bluetooth";
        s.percent = battery_sanity::GenericLevel(f.pct, false);  // Windows reports 0 for a level it never got
        auto cod = containerCod.find(cid);
        s.kind = cod != containerCod.end() ? KindFromClassOfDevice(cod->second) : DeviceKind::Other;
        if (s.kind == DeviceKind::Other) {
            auto cat = containerCat.find(cid);
            if (cat != containerCat.end()) s.kind = KindFromCategory(cat->second);
        }
        // Bluetooth LE devices have no class of device; their HID collections tell a mouse from a keyboard.
        auto ids = hidIds.find(cid);
        if (s.kind == DeviceKind::Other && ids != hidIds.end()) s.kind = KindFromBleIds(ids->second.first, ids->second.second);
        if (s.kind == DeviceKind::Other && ids != hidIds.end()) s.kind = KindFromCollections(ctx.colls, ids->second.first, ids->second.second);
        if (s.kind == DeviceKind::Mouse && ids != hidIds.end()) {
            // A mouse collection next to two keyboard collections is a keyboard, not a mouse.
            DeviceKind strong = KindFromDuplicateKeyboardCollections(ctx.colls, ids->second.first, ids->second.second);
            if (strong != DeviceKind::Other) s.kind = strong;
        }
        if (s.kind == DeviceKind::Other) s.kind = GuessKind(s.name);
        {
            // Marshall Major IV announces itself as "MAJOR IV": a proper name and a headset icon.
            std::wstring n = s.name;
            for (auto& ch : n) ch = (wchar_t)towlower(ch);
            if (n == L"major iv" || n == L"marshall major iv" || n == L"major 4" || n == L"marshall major 4") {
                s.name = L"Marshall Major IV";
                s.kind = DeviceKind::Headset;
            }
        }
        ctx.out.push_back(s);
        ctx.btContainers.insert(cid);
    }
}

}

void PollBluetooth(PollContext& ctx) { wb_driver_generic::PollBluetooth(ctx); }

void PollGenericHid(PollContext& ctx) { wb_driver_generic::PollGenericHid(ctx); }

namespace wb_driver_glorious {
// Glorious (VID 258A), Hitscan (VID 3770), G-Wolves (VID 33E4) and WLMouse (VID 36A7) wireless mice using
// the same supplier protocol (G-Wolves calls it "XVI"; its other models use the Kysona protocol instead):
// Request: 64-byte feature report (id 0), bytes [3]=02 [4]=02 [6]=83.
// Reply:   [1]=status, [4]=02, [6]=83, [7]=charging (1), [8]=percent.
// Status A1 = awake, A4 = asleep, A0 = waking up, others = unreachable.
// Protocol: github.com/ikajdan/glorious-indicator, github.com/louis4craft/glorious-ctl,
// Hitscan's web configurator (control.hitscan.com) and G-Wolves' (mouse.xyz, Config/env-models.json).
// WLMouse's YING IDs: gm.wlmouse.gg/Config/env-models.json. The 1K dongle is shared with other
// models; only the YING 8K receiver and its battery collection are matched here.
// Model names, cable product ids and protocols from G-Wolves' own device list (mouse.xyz/Config/env-models.json).
// 33E4:3854 is a dongle shared by many models, so it has no specific name.
// Product ids from Hitscan's configurator: 3770:0300 receiver, 0136 / 0194 cables.
const wchar_t* GWolvesModelName(USHORT pid) {
    switch (pid) {
        case 0x3808: case 0x3817: return L"G-Wolves HTM Plus";
        case 0x6808: case 0x6817: return L"G-Wolves HSK Pro 2.0";
        case 0x5608: case 0x5617: case 0x5618: case 0x5619: return L"G-Wolves HTXU";
        case 0x3608: case 0x3617: case 0x3619: return L"G-Wolves Fenrir Pro";
        case 0x3908: case 0x3917: return L"G-Wolves VUK";
        case 0x7904: case 0x7913: return L"G-Wolves HT-S2";
        case 0x3708: case 0x3717: return L"G-Wolves Fenrir Max";
        case 0x5308: case 0x5317: return L"G-Wolves HTS Ultra";
        case 0x7704: case 0x7713: return L"G-Wolves HTR";
        case 0x3508: case 0x3517: return L"G-Wolves Fenrir";
        case 0x7908: case 0x7917: return L"G-Wolves HT-S2 Pro";
        case 0x5808: case 0x5817: return L"G-Wolves HSK Pro";
        case 0x2708: case 0x2717: case 0x2719: return L"G-Wolves HTX Mini";
        case 0x5408: case 0x5417: case 0x5418: case 0x5419: return L"G-Wolves HTS Plus";
        case 0x5708: case 0x5717: return L"G-Wolves HTX";
        case 0x5908: case 0x5917: return L"G-Wolves HSK Plus";
        case 0x7204: case 0x7203: return L"G-Wolves HSK Lite";
        case 0x7708: case 0x7717: return L"G-Wolves HTR Pro";
        case 0x5804: case 0x5803: return L"G-Wolves HSK Pro ACE";
        case 0x5404: case 0x5403: return L"G-Wolves HTS Plus ACE";
        case 0x5704: case 0x5703: return L"G-Wolves HTX ACE";
        case 0x5904: case 0x5903: return L"G-Wolves HSK Plus ACE";
        case 0x4718: case 0x4719: return L"G-Wolves Lycan";
        case 0x4219: return L"G-Wolves WARG";
        case 0x5219: return L"G-Wolves HTS Plus Pro";
        case 0x3519: return L"G-Wolves Fenrir Asym";
        case 0x2619: return L"G-Wolves HTX Mini Asym";
        case 0x1619: return L"G-Wolves Fenrir Max Asym";
        case 0x2119: return L"G-Wolves VUK Mini";
        default: return L"G-Wolves wireless mouse";
    }
}

bool GWolvesIsCable(USHORT pid) {
    static const USHORT wired[] = { 0x1619, 0x2119, 0x2619, 0x2708, 0x2719, 0x3508, 0x3519, 0x3608, 0x3619, 0x3708, 0x3808, 0x3908,
                                    0x4219, 0x4718, 0x4719, 0x5219, 0x5308, 0x5404, 0x5408, 0x5418, 0x5419, 0x5608, 0x5618, 0x5619,
                                    0x5704, 0x5708, 0x5804, 0x5808, 0x5904, 0x5908, 0x6808, 0x7204, 0x7704, 0x7708, 0x7904, 0x7908 };
    for (USHORT w : wired)
        if (w == pid) return true;
    return false;
}

namespace {

// G-Wolves models with "XVI" set in the device list; the others use the Kysona protocol.
bool GWolvesIsXvi(USHORT pid) {
    static const USHORT xvi[] = { 0x2708, 0x2717, 0x3508, 0x3517, 0x3608, 0x3617, 0x3708, 0x3717, 0x3808, 0x3817, 0x3908,
                                  0x3917, 0x5308, 0x5317, 0x5403, 0x5404, 0x5408, 0x5417, 0x5608, 0x5617, 0x5703, 0x5704,
                                  0x5708, 0x5717, 0x5803, 0x5804, 0x5808, 0x5817, 0x5903, 0x5904, 0x5908, 0x5917, 0x6808,
                                  0x6817, 0x7203, 0x7204, 0x7704, 0x7708, 0x7713, 0x7717, 0x7904, 0x7908, 0x7913, 0x7917 };
    return std::find(std::begin(xvi), std::end(xvi), pid) != std::end(xvi);
}

struct Vendor {
    USHORT vid;
    const wchar_t* keyPrefix;
    int replyDelayMs;
    bool (*known)(USHORT pid);  // products that use this protocol
    const wchar_t* (*name)(USHORT pid);
    bool (*isCable)(USHORT pid);
    bool (*matches)(const HidColl&) = nullptr;
};

const wchar_t* GloriousName(USHORT pid) {
    switch (pid) {
        case 0x2022: case 0x2011: return L"Glorious Model O Wireless";
        case 0x2023: case 0x2012: return L"Glorious Model D Wireless";
        case 0x2024: case 0x2013: return L"Glorious Model O- Wireless";
        case 0x2025: case 0x2014: return L"Glorious Model D- Wireless";
        case 0x2033: return L"Glorious Model O 2 Wireless";
        case 0x2034: case 0x2036: case 0x201A: return L"Glorious Model D 2 PRO";
        default: return nullptr;  // another brand on the same Sinowealth chip (e.g. Redragon keyboards)
    }
}
bool GloriousKnown(USHORT pid) { return GloriousName(pid) != nullptr; }
bool GloriousCable(USHORT pid) { return pid == 0x2011 || pid == 0x2012 || pid == 0x2013 || pid == 0x2014 || pid == 0x201A; }

const wchar_t* HitscanName(USHORT pid) {
    switch (pid) {
        case 0x0136: return L"Hitscan Hyperlight X";
        case 0x0194: return L"Hitscan Hyperlight N";
        default: return L"Hitscan Hyperlight";
    }
}
bool HitscanKnown(USHORT pid) { return pid == 0x0300 || pid == 0x0136 || pid == 0x0194; }
bool HitscanCable(USHORT pid) { return pid == 0x0136 || pid == 0x0194; }

const Vendor kVendors[] = {
    { 0x258A, L"glorious:", 50, GloriousKnown, GloriousName, GloriousCable },
    { 0x3770, L"hitscan:", 200, HitscanKnown, HitscanName, HitscanCable },
    { 0x33E4, L"gwolves:", 100, GWolvesIsXvi, GWolvesModelName, GWolvesIsCable },
    { 0x36A7, L"wlmouse:", 100, [](USHORT pid) { return pid == 0xA874; }, [](USHORT) { return L"WLMouse YING"; },
      [](USHORT) { return false; }, [](const HidColl& c) { return c.page() == 0xFFFF && c.usage() == 0; } },
};

}  // namespace

void PollGlorious(PollContext& ctx) {
    for (const Vendor& v : kVendors) {
        for (auto [vid, pid] : ctx.Products(v.vid)) {
            if (!v.known(pid)) continue;
            for (const HidColl* c : ctx.Find(vid, pid, [&v](const HidColl& c) {
                     return c.featLen() == 65 && (!v.matches || v.matches(c));
                 })) {
                HidDev d;
                if (!d.OpenFeatureOnly(*c)) continue;
                std::vector<BYTE> r;
                bool ok = false;
                for (int attempt = 0; attempt < 2; attempt++) {
                    std::vector<BYTE> w(65, 0);
                    w[3] = 0x02; w[4] = 0x02; w[6] = 0x83;
                    if (!d.SetFeature(w)) break;
                    Sleep(v.replyDelayMs);
                    if (!d.GetFeature(0, r) || r.size() < 9) break;
                    if (r[6] != 0x83 || (r[1] & 0xF0) != 0xA0) break;  // not this protocol
                    if (r[1] == 0xA0 && attempt == 0) { Sleep(400); continue; }  // waking up: ask again
                    ok = true;
                    break;
                }
                if (!ok) continue;
                DeviceStatus s;
                s.key = v.keyPrefix + Hex4(pid);
                s.name = v.name(pid);
                s.kind = DeviceKind::Mouse;
                s.via = v.isCable(pid) ? L"USB cable" : L"2.4 GHz receiver";
                s.charging = v.isCable(pid) || r[7] == 0x01;
                if (r[1] == 0xA1 && r[8] <= 100) s.percent = Clamp100(r[8] ? r[8] : 1);
                else s.asleep = true;
                ctx.Add(s, vid, pid);
                break;
            }
        }
    }
}

}

void PollGlorious(PollContext& ctx) { wb_driver_glorious::PollGlorious(ctx); }

const wchar_t* GWolvesModelName(USHORT p) { return wb_driver_glorious::GWolvesModelName(p); }
bool GWolvesIsCable(USHORT p) { return wb_driver_glorious::GWolvesIsCable(p); }

namespace wb_driver_glorious_model_i2 {
// Glorious Model I 2 Wireless (receiver 093A:821D) and its siblings. The receiver sends the level by itself every
// 20-40 s, as input report 06 FB [level %] ... on the vendor collection FF00:FF00 (interface 1), and answers no
// query. One read-only handle per receiver stays open between polls, so that the reports queue up.
// The cable (093A:821A) sends nothing: while it is present the mouse is shown as charging, with the last level.
// Protocol from github.com/tvollstaedt/glorious-i2-battery. Bluetooth uses another layout.
namespace {

constexpr USHORT kVid = 0x093A, kCable = 0x821A;

struct Receiver {
    USHORT pid;
    const wchar_t* name;
};
constexpr Receiver kReceivers[] = {
    { 0x821D, L"Glorious Model I 2 Wireless" },
    // The same collection, untested.
    { 0x822D, L"Glorious Model O 2 Wireless" },
    { 0x822A, L"Glorious Model O 2 Wireless" },
    { 0x824D, L"Glorious Model D 2 Wireless" },
    { 0x826D, L"Glorious Model O 2 Mini Wireless" },
};

struct Listener {
    std::unique_ptr<HidDev> dev;
    int percent = -1;
    ULONGLONG lastFrameAt = 0;
};
std::map<std::wstring, Listener> g_listeners;  // by collection path

}  // namespace

void PollGloriousModelI2(PollContext& ctx) {
    std::set<std::wstring> present;
    for (const Receiver& receiver : kReceivers) {
        if (ctx.IsClaimed(kVid, receiver.pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, receiver.pid, [](const HidColl& c) {
                 return c.iface == 1 && c.page() == 0xFF00 && c.usage() == 0xFF00 && c.inLen() == 8;
             })) {
            present.insert(c->path);
            Listener& l = g_listeners[c->path];
            const bool fresh = !l.dev;
            if (fresh) {
                l.dev = std::make_unique<HidDev>();
                if (!l.dev->OpenReadOnly(*c)) {
                    g_listeners.erase(c->path);
                    continue;
                }
            }
            // Take what queued since the last poll. The time limit also applies to a collection that keeps
            // sending reports.
            const ULONGLONG until = GetTickCount64() + 1000;
            std::vector<BYTE> r;
            while (GetTickCount64() < until) {
                const int n = l.dev->Read(r, 30);
                if (n == HidDev::kReadError) {  // e.g. replugged: reopened at the next poll
                    l.dev.reset();
                    break;
                }
                if (n < 0) break;
                if (r.size() < 3 || r[0] != 0x06 || r[1] != 0xFB || r[2] > 100) continue;
                l.percent = r[2];
                l.lastFrameAt = GetTickCount64();
            }
            if (l.percent < 0) continue;
            const bool cable = !ctx.Find(kVid, kCable, [](const HidColl&) { return true; }).empty();
            if (!cable && GetTickCount64() - l.lastFrameAt > 90000) continue;  // the mouse is off
            DeviceStatus s;
            s.key = L"glorious:" + Hex4(receiver.pid);
            s.name = receiver.name;
            s.kind = DeviceKind::Mouse;
            s.via = L"2.4 GHz receiver";
            s.percent = l.percent;
            s.charging = cable;
            s.graceSec = 1800;
            ctx.Add(s, kVid, receiver.pid);
            break;
        }
    }
    std::erase_if(g_listeners, [&](const auto& l) { return !present.count(l.first); });
}

}

void PollGloriousModelI2(PollContext& ctx) { wb_driver_glorious_model_i2::PollGloriousModelI2(ctx); }
namespace wb_driver_hecate_g5m_pro {
// HECATE G5M PRO Dual 8K mouse (35BB:D3F9 receiver, D3F8 cable), on the vendor collection FFA0:0002, 64-byte reports.
// Checked against HECATE Connect by BatteryHub, firmware 2.2.0.0:
//   request  A0 02 00 ...
//   reply    A1 02 ... [26] 02 25 01 50 02 26 01 01    80% on the receiver
//                      [26] 02 25 01 BC 02 26 01 03    charging on the cable, no level
//                      [26] 02 25 01 64 02 26 01 03    fully charged, on the cable
// The receiver stays enumerated but stops answering while the cable is plugged in. After a wireless reconnect the
// first reply can be a false 100%, replaced within two seconds.
void PollHecateG5mPro(PollContext& ctx) {
    constexpr USHORT kVid = 0x35BB, kCable = 0xD3F8, kReceiver = 0xD3F9;
    static bool reconnecting = false;
    static ULONGLONG confirmAt = 0;
    DeviceStatus s;
    USHORT link = 0;
    for (USHORT pid : { kCable, kReceiver }) {
        if (ctx.IsClaimed(kVid, pid)) continue;
        auto colls = ctx.Find(kVid, pid, [](const HidColl& c) {
            return c.page() == 0xFFA0 && c.usage() == 0x0002 && c.inLen() == 64 && c.outLen() == 64;
        });
        if (colls.empty()) continue;
        ctx.Claim(kVid, pid);
        if (link && !s.asleep) break;
        HidDev d;
        if (!d.Open(*colls[0])) continue;
        link = pid;
        s.asleep = !AskHid(d, { 0xA0, 0x02 }, pid == kCable ? 250 : 500, [&](const std::vector<BYTE>& r) {
            if (r.size() != 64 || r[0] != 0xA1 || r[1] != 0x02 || r[26] != 0x02 || r[27] != 0x25 || r[28] != 1) return false;
            const bool powered = pid == kCable && r[30] == 0x02 && r[31] == 0x26 && r[32] == 1 && r[33] == 3;
            if (r[29] <= 100) {
                if (pid == kCable && r[29] == 100 && !powered) return false;
                s.percent = r[29];
                return true;
            }
            s.charging = powered && r[29] == 0xBC;
            return s.charging;
        });
    }
    if (!link) return;
    const ULONGLONG now = GetTickCount64();
    if (link == kCable || s.asleep) {
        reconnecting = true;
        confirmAt = 0;
    } else if (reconnecting && s.percent == 100 && (!confirmAt || now < confirmAt)) {
        if (!confirmAt) confirmAt = now + 2000;
        s.percent = -1;
    } else {
        reconnecting = false;
    }
    s.key = L"hecate:g5mpro:dual8k";
    s.name = L"HECATE G5M PRO Dual 8K";
    s.kind = DeviceKind::Mouse;
    s.via = link == kCable ? L"USB cable" : L"2.4 GHz receiver";
    s.graceSec = 1800;
    ctx.Add(s, kVid, link);
}

}

void PollHecateG5mPro(PollContext& ctx) { wb_driver_hecate_g5m_pro::PollHecateG5mPro(ctx); }
namespace wb_driver_hecate_mojhon {
// HECATE G5 Max headset and MOJHON gamepads. Untested here.

// HECATE G5 Max Wireless headset on its 2.4 GHz receiver (35BB:A00B) or USB cable (35BB:A211). Protocol
// captured from HECATE's software by a user and verified on the headset over both connections. Vendor collections FF02:0002 with 64-byte reports:
//   receiver  D0 35 BB 01 00 ...  ->  D0 35 BB 0A 00 01 LL CH
//   cable     E0 35 BB 01 00 ...  ->  E0 35 BB 07 00 01 LL CH     LL = level %, CH = charging
// The cable is asked first; both connections are one headset.
void PollHecateG5(PollContext& ctx) {
    constexpr USHORT kVid = 0x35BB;
    struct Link { USHORT pid; BYTE report, kind; const wchar_t* via; };
    for (const Link& l : { Link{ 0xA211, 0xE0, 0x07, L"USB cable" }, Link{ 0xA00B, 0xD0, 0x0A, L"2.4 GHz receiver" } }) {
        if (ctx.IsClaimed(kVid, l.pid)) continue;
        bool listed = false;
        for (const auto& o : ctx.out) listed |= o.key == L"hecate:g5max";
        if (listed) { ctx.Claim(kVid, l.pid); continue; }
        auto colls = ctx.Find(kVid, l.pid, [](const HidColl& c) {
            return c.page() == 0xFF02 && c.usage() == 0x0002 && c.inLen() == 64 && c.outLen() == 64;
        });
        if (colls.empty()) continue;
        DeviceStatus s;
        s.key = L"hecate:g5max";
        s.name = L"HECATE G5 Max";
        s.kind = DeviceKind::Headset;
        s.via = l.via;
        s.graceSec = 600;
        s.connected = false;
        for (const HidColl* c : colls) {
            HidDev d;
            if (!d.Open(*c)) continue;
            if (AskHid(d, { l.report, 0x35, 0xBB, 0x01 }, 800, [&](const std::vector<BYTE>& r) {
                    if (r.size() < 8 || r[0] != l.report || r[1] != 0x35 || r[2] != 0xBB || r[3] != l.kind || r[4] != 0x00 ||
                        r[5] != 0x01 || r[6] < 1 || r[6] > 100)
                        return false;
                    s.percent = r[6];
                    s.charging = r[7] != 0;
                    s.connected = true;
                    return true;
                }))
                break;
        }
        ctx.Add(s, kVid, l.pid);
    }
}

// MOJHON (BIGBIGWON) gamepads on their 2.4 GHz receiver or cable (E2B7:122C, e.g. Storm 2 / "GALE2"). Protocol
// from VigilWatt (MIT, github.com/evren-oct/vigil-watt, docs/hardware/brands/mojhon.md, from USB captures of
// the maker's app). Vendor collection FFAB, 64-byte frames (65 with report ID 0):
//   request  A5 04 04 SS             read register 04; SS = sum of the bytes before it
//   reply    A5 NN 04 LL CC .. SS    NN = frame length, LL = level %, CC = 01 charging
// The BLITZ 2 receiver (413D:2104) sends the same frames on FF7A:0001 (BatteryHub issue #4875, confirmed on hardware).
// No reply: the pad is off (the receiver stays enumerated).
static void PollMojhonPad(PollContext& ctx, USHORT vid, USHORT pid, USHORT page, const wchar_t* key, const wchar_t* name,
                          bool unproven = false) {
    if (ctx.IsClaimed(vid, pid)) return;
    auto colls = ctx.Find(vid, pid, [page](const HidColl& c) { return c.page() == page && c.inLen() == 65 && c.outLen() == 65; });
    if (colls.empty()) return;
    HidDev d;
    if (!d.Open(*colls[0])) return;
    DeviceStatus s;
    s.key = key;
    s.name = name;
    s.kind = DeviceKind::Gamepad;
    s.via = L"2.4 GHz receiver";
    s.graceSec = 300;
    s.connected = false;
    AskHid(d, { 0x00, 0xA5, 0x04, 0x04, 0xAD }, 800, [&](const std::vector<BYTE>& r) {
        if (r.size() < 2) return false;
        size_t len = r[1];
        if (r[0] != 0xA5 || len < 5 || len > r.size() || r[2] != 0x04 || r[3] > 100) return false;
        BYTE sum = 0;
        for (size_t i = 0; i + 1 < len; i++) sum = (BYTE)(sum + r[i]);
        if (sum != r[len - 1]) return false;
        s.percent = r[3];
        s.charging = len > 5 && r[4] == 0x01;
        s.connected = true;
        return true;
    });
    if (unproven && !s.connected) return;  // not answered: leave the id to the fallbacks
    ctx.Add(s, vid, pid);
}

void PollMojhon(PollContext& ctx) {
    PollMojhonPad(ctx, 0xE2B7, 0x122C, 0xFFAB, L"mojhon:122c", L"MOJHON gamepad");
    PollMojhonPad(ctx, 0x413D, 0x2104, 0xFF7A, L"mojhon:2104", L"MOJHON BLITZ 2");
    // The same collection as the BLITZ 2, untested.
    PollMojhonPad(ctx, 0x413D, 0x2204, 0xFF7A, L"mojhon:2204", L"MOJHON gamepad", true);
    PollMojhonPad(ctx, 0x413D, 0x2106, 0xFF7A, L"mojhon:2106", L"MOJHON gamepad", true);
    PollMojhonPad(ctx, 0x3537, 0x2106, 0xFF7A, L"mojhon:3537:2106", L"MOJHON gamepad", true);
}

}

void PollHecateG5(PollContext& ctx) { wb_driver_hecate_mojhon::PollHecateG5(ctx); }
void PollMojhon(PollContext& ctx) { wb_driver_hecate_mojhon::PollMojhon(ctx); }
namespace wb_driver_hid_battery_class {
// USB devices whose HID battery Windows exposes as a battery device (GUID_DEVICE_BATTERY, "HID battery"),
// read with the documented battery IOCTLs. Only the ids listed here are read, so a UPS or a laptop battery is
// never taken for a device.
//   QCY H3 Pro in USB mode (3654:4A55): its report shows HidBatt beside the audio and media-key interfaces.
// Not confirmed on hardware.

namespace {

const GUID kBatteryClass = { 0x72631e54, 0x78a4, 0x11d0, { 0xbc, 0xf7, 0x00, 0xaa, 0x00, 0xb7, 0xb3, 0x2a } };

struct Model {
    USHORT vid, pid;
    const wchar_t* name;
    DeviceKind kind;
};
const Model kModels[] = {
    { 0x3654, 0x4A55, L"QCY H3 Pro", DeviceKind::Headset },
};

std::vector<std::wstring> BatteryPaths() {
    std::vector<std::wstring> out;
    HDEVINFO di = SetupDiGetClassDevsW(&kBatteryClass, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (di == INVALID_HANDLE_VALUE) return out;
    SP_DEVICE_INTERFACE_DATA ifd{ sizeof(ifd) };
    for (DWORD i = 0; SetupDiEnumDeviceInterfaces(di, nullptr, &kBatteryClass, i, &ifd); i++) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailW(di, &ifd, nullptr, 0, &need, nullptr);
        if (need < sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W)) continue;
        std::vector<DWORD> buf((need + 3) / 4);
        auto* det = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buf.data());
        det->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
        if (SetupDiGetDeviceInterfaceDetailW(di, &ifd, det, need, nullptr, nullptr)) out.push_back(det->DevicePath);
    }
    SetupDiDestroyDeviceInfoList(di);
    return out;
}

bool IsOf(std::wstring path, USHORT vid, USHORT pid) {
    for (auto& ch : path) ch = towlower(ch);
    wchar_t want[32];
    swprintf(want, 32, L"vid_%04x&pid_%04x", vid, pid);
    return path.find(want) != std::wstring::npos;
}

bool Read(const std::wstring& path, int& percent, bool& charging) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    bool ok = false;
    DWORD n = 0, wait = 0;
    ULONG tag = 0;
    if (DeviceIoControl(h, IOCTL_BATTERY_QUERY_TAG, &wait, sizeof(wait), &tag, sizeof(tag), &n, nullptr) && tag) {
        BATTERY_QUERY_INFORMATION q{};
        q.BatteryTag = tag;
        q.InformationLevel = BatteryInformation;
        BATTERY_INFORMATION info{};
        BATTERY_WAIT_STATUS ws{};
        ws.BatteryTag = tag;
        BATTERY_STATUS st{};
        if (DeviceIoControl(h, IOCTL_BATTERY_QUERY_INFORMATION, &q, sizeof(q), &info, sizeof(info), &n, nullptr) &&
            DeviceIoControl(h, IOCTL_BATTERY_QUERY_STATUS, &ws, sizeof(ws), &st, sizeof(st), &n, nullptr) &&
            info.FullChargedCapacity > 0 && info.FullChargedCapacity != BATTERY_UNKNOWN_CAPACITY && st.Capacity != BATTERY_UNKNOWN_CAPACITY) {
            unsigned long long p = ((unsigned long long)st.Capacity * 100 + info.FullChargedCapacity / 2) / info.FullChargedCapacity;
            percent = (int)(p > 100 ? 100 : p);
            charging = (st.PowerState & BATTERY_CHARGING) != 0;
            ok = true;
        }
    }
    CloseHandle(h);
    return ok;
}

}  // namespace

void PollHidBatteryClass(PollContext& ctx) {
    std::vector<std::wstring> paths;
    bool listed = false;
    for (const Model& m : kModels) {
        // The battery list is read only while the device is plugged in.
        if (ctx.IsClaimed(m.vid, m.pid) || ctx.Find(m.vid, m.pid, [](const HidColl&) { return true; }).empty()) continue;
        if (!listed) { paths = BatteryPaths(); listed = true; }
        for (const std::wstring& p : paths) {
            int percent = -1;
            bool charging = false;
            if (!IsOf(p, m.vid, m.pid) || !Read(p, percent, charging)) continue;
            DeviceStatus s;
            wchar_t key[40];
            swprintf(key, 40, L"hidbatt:%04x:%04x", m.vid, m.pid);
            s.key = key;
            s.name = m.name;
            s.kind = m.kind;
            s.via = L"USB cable";
            s.percent = percent;
            s.charging = charging;
            ctx.Add(s, m.vid, m.pid);
            break;
        }
    }
}

}

void PollHidBatteryClass(PollContext& ctx) { wb_driver_hid_battery_class::PollHidBatteryClass(ctx); }
namespace wb_driver_hub_5565_headsets {
// Headsets whose 2.4 GHz dongle answers the "55 65" battery read on the vendor collection FF90:0001
// (report 55, 64 bytes each way):
//   * MCHOSE X9 (3837:6045) and V9 Turbo+ (3837:600A). Protocol from HeadsetControl (GPL-3.0,
//     lib/devices/mchose_x9.hpp, from a USB capture of M HUB); the V9 Turbo+ answered 55 65 64 02 (100 %,
//     matching M HUB) in HaloBattery (MIT) issue #193 / PR #215.
//   * ATK N9 V2 Ultimate / PRO / Ultra (373B:1262 / 12D4 / 12D6). Protocol from BrimDeck (Brands/AtkHeadsets.cs,
//     after Voltide's MIT provider, checked there on an Ultimate dongle).
//   * VXE V1 (10D6:0016) and Havit H2039BG (10D6:B011), experimental. Both dongles show the same vendor
//     collection (FF90:0001, 64/64, next to FF82:0001 64/64) as the ATK N9 V2 (VXE is ATK's brand), but
//     other Actions 10D6 dongles with that collection (10D6:4801 / 4802) accept 55 65 and never reply, so
//     these two are only listed once a valid 55 xx reply comes back; silence adds and claims nothing.
//   * Dark Project HS5 V2 (10D6:B011, USB product string "DP-HS-1015"). On hardware, the same
//     request returned 55 65 01 LL (e.g. 55 65 01 1C at 28%); the third byte echoes the request
//     and the fourth is the level. No charging flag was observed. The receiver stays enumerated
//     when the headset is off and stops answering the battery query.
//
//   request  55 65 01 00 ...
//   reply    55 65 LL SS      LL = level %, SS = 02 on battery, 03 charging, 04 full, 1A headset gone
//            55 0A ...        headset off
//
// Only this read is sent.
namespace {

struct Model {
    USHORT vid, pid;
    const wchar_t* key;
    const wchar_t* name;
    bool needsReply = false;  // list only after a valid reply (unconfirmed dongles)
};

const Model kModels[] = {
    { 0x3837, 0x6045, L"mchose:x9", L"MCHOSE X9" },
    { 0x3837, 0x600A, L"mchose:v9turbo", L"MCHOSE V9 Turbo+" },
    { 0x3837, 0x6009, L"mchose:6009", L"MCHOSE V9 Turbo Headset", true },
    { 0x3837, 0x600D, L"mchose:600d", L"MCHOSE V9 Turbo", true },
    { 0x373B, 0x1262, L"atkn9:1262", L"ATK N9 V2 Ultimate" },
    { 0x373B, 0x12D4, L"atkn9:12d4", L"ATK N9 V2 PRO" },
    { 0x373B, 0x12D6, L"atkn9:12d6", L"ATK N9 V2 Ultra" },
    { 0x10D6, 0x0016, L"vxe:v1", L"VXE V1", true },
    { 0x10D6, 0xB011, L"havit:h2039bg", L"Havit H2039BG", true },
};

}  // namespace

void PollHub5565Headsets(PollContext& ctx) {
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(m.vid, m.pid)) continue;
        auto colls = ctx.Find(m.vid, m.pid, [](const HidColl& c) {
            return c.page() == 0xFF90 && c.usage() == 0x0001 && c.inLen() == 64 && c.outLen() == 64;
        });
        if (colls.empty()) continue;
        bool darkProject = false;
        if (m.vid == 0x10D6 && m.pid == 0xB011) {
            auto receiver = std::find_if(colls.begin(), colls.end(), [](const HidColl* c) {
                return HidProduct(*c) == L"DP-HS-1015";
            });
            if (receiver != colls.end()) {
                darkProject = true;
                colls = { *receiver };
            }
        }
        DeviceStatus s;
        s.key = m.key;
        s.name = darkProject ? L"Dark Project HS5 V2" : m.name;
        s.kind = DeviceKind::Headset;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 600;
        s.connected = false;
        bool answered = false;
        for (const HidColl* c : colls) {
            HidDev d;
            if (!d.Open(*c)) continue;
            answered = AskHid(d, { 0x55, 0x65, 0x01 }, darkProject ? 1000 : 1500, [&](const std::vector<BYTE>& r) {
                if (r.size() < 2 || r[0] != 0x55) return false;
                if (r[1] == 0x0A) return true;  // headset off
                if (r[1] != 0x65 || r.size() < 4) return false;
                if (darkProject) {
                    if (r.size() != 64 || r[2] != 0x01 || r[3] < 1 || r[3] > 100) return false;
                    s.connected = true;
                    s.percent = r[3];
                    return true;
                }
                BYTE level = r[2], state = r[3];
                if (state == 0x1A) return true;  // headset gone
                if (state == 0x04) {
                    s.connected = true;
                    s.percent = level <= 100 && level > 0 ? level : 100;
                    return true;
                }
                if ((state == 0x02 || state == 0x03) && level <= 100) {
                    s.connected = true;
                    s.percent = level;
                    s.charging = state == 0x03;
                    return true;
                }
                return false;
            });
            if (answered) break;
        }
        if (m.needsReply && !answered && !darkProject) continue;
        ctx.Add(s, m.vid, m.pid);
    }
}

}

void PollHub5565Headsets(PollContext& ctx) { wb_driver_hub_5565_headsets::PollHub5565Headsets(ctx); }
namespace wb_driver_hyperx {
// HyperX wireless headsets and Pulsefire Haste 2 / Dart mice (HP VID 03F0, older Kingston VID 0951).
// Protocols: Pulsefire Haste 2 Core Wireless (03F0:0AB5), Haste 2 Wireless (03F0:0F98, cable 03F0:0D97) and Haste 2
// Mini (03F0:0DA0) verified on hardware, see HasteWireless;
// Cloud III Wireless verified on hardware (03F0:0C9D) and github.com/Medprj/HyperXWM;
// Cloud III S from github.com/LennardKittner/HyperHeadset; Cloud Stinger Core from
// github.com/davidsantanaalves/HyperBatteryMonitor (also Cloud Core Wireless DTS 0951:173F, verified on hardware);
// Cloud II Wireless (Kingston) framing and the report-6 pre-read from
// github.com/auto94/HyperX-Cloud-2-Battery-Monitor;
// Pulsefire Dart (0951:16E1, read on hardware) follows the reverse-engineering notes in
// github.com/santeri3700/hyperx_pulsefire_dart_reverse_engineering (CC0), also implemented in
// github.com/radoslavchobanov/PlasmaNGenuity (MIT), see PulsefireDart;
// the others follow github.com/Sapd/HeadsetControl.

namespace {

// Writes `req` and returns the first input report accepted by `match` within `timeoutMs`.
template <class Match>
bool Query(HidDev& d, const std::vector<BYTE>& req, std::vector<BYTE>& resp, int timeoutMs, Match match) {
    if (!d.Write(req)) return false;
    ULONGLONG end = GetTickCount64() + timeoutMs;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0 || d.Read(resp, left) < 0) return false;
        if (match(resp)) return true;
    }
}

DeviceStatus Base(USHORT pid, const wchar_t* name) {
    DeviceStatus s;
    s.key = L"hyperx:" + Hex4(pid);
    s.name = name;
    s.kind = DeviceKind::Headset;
    s.via = L"2.4 GHz receiver";
    return s;
}

// Cloud III Wireless: report 66 <cmd>; 82 -> [2] connected, 8A -> [2] charging, 89 -> [2..3] mV, [4] %.
bool Cloud3(const HidColl& c, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return false;
    auto q = [&](BYTE cmd, std::vector<BYTE>& r) {
        return Query(d, { 0x66, cmd }, r, 800, [cmd](const std::vector<BYTE>& r) { return r.size() >= 5 && r[0] == 0x66 && r[1] == cmd; });
    };
    std::vector<BYTE> r;
    if (!q(0x82, r)) return false;
    // 0AC1 Cloud Flight 2: the same 62-byte FF13:0001 collection, untested.
    bool core = c.pid == 0x069F || c.pid == 0x0995 || c.pid == 0x0795;
    // 0795 is the second id the Cloud II Core Wireless shows (e.g. while charging): one entry for both.
    s = Base(c.pid == 0x0795 ? 0x0995 : c.pid, core ? L"HyperX Cloud II Core Wireless" : c.pid == 0x0AC1 ? L"HyperX Cloud Flight 2 Wireless" : L"HyperX Cloud III Wireless");
    s.connected = r[2] != 0;
    if (s.connected) {
        if (q(0x8A, r)) s.charging = r[2] == 1;
        if (q(0x89, r) && r[4] <= 100) { s.percent = r[4]; s.millivolts = (r[2] << 8) | r[3]; }
    }
    return true;
}

// Cloud II Wireless (HP): report 06 FF BB <cmd>; 02 -> [7] %, 03 -> [4] charging.
bool Cloud2(const HidColl& c, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return false;
    auto q = [&](BYTE cmd, std::vector<BYTE>& r) {
        return Query(d, { 0x06, 0xFF, 0xBB, cmd }, r, 1000,
                     [cmd](const std::vector<BYTE>& r) { return r.size() >= 8 && r[0] == 0x06 && r[1] == 0xFF && r[2] == 0xBB && r[3] == cmd; });
    };
    std::vector<BYTE> r;
    if (!q(0x02, r) || r[7] > 100) return false;
    s = Base(c.pid, L"HyperX Cloud II Wireless");
    s.percent = r[7];
    s.millivolts = (r[5] << 8) | r[6];
    if (q(0x03, r)) s.charging = r[4] == 1;
    return true;
}

// Cloud II Wireless (Kingston 0951:1718) and Cloud Flight S (0951:16EA/16EB):
// fixed 62-byte frame, reply 0B 00 BB <cmd>.
// The Cloud II Kingston dongle only answers on its FF13:0001 collection, drops the write unless a
// report-6 input report has been read from the control pipe on the same handle first, and accepts a
// single write per handle (all three observed on hardware 2026-11-21, 0951:1718). That is the same
// pre-read as github.com/auto94/HyperX-Cloud-2-Battery-Monitor (MainForm.cpp), so only the level is
// queried there: charging and voltage are not decoded for this dongle.
bool Cloud2Kingston(const HidColl& c, DeviceStatus& s) {
    const bool cloud2 = c.pid == 0x1718;
    HidDev d;
    if (!d.Open(c)) return false;
    auto q = [&](BYTE cmd, std::vector<BYTE>& r) {
        if (cloud2) {  // prime the dongle: without it the write is dropped
            std::vector<BYTE> echo;
            d.GetInputReport(0x06, echo);
        }
        std::vector<BYTE> req = { 0x06, 0x00, 0x02, 0x00, 0x9A, 0x00, 0x00, 0x68, 0x4A, 0x8E, 0x0A, 0x00, 0x00, 0x00, 0xBB, cmd, 0x00 };
        return Query(d, req, r, 1000, [cmd](const std::vector<BYTE>& r) { return r.size() >= 8 && r[0] == 0x0B && r[2] == 0xBB && r[3] == cmd; });
    };
    std::vector<BYTE> r;
    if (!q(0x02, r) || r[7] > 100) return false;
    s = Base(c.pid, (c.pid == 0x16EA || c.pid == 0x16EB) ? L"HyperX Cloud Flight S" : L"HyperX Cloud II Wireless");
    s.percent = r[7];
    if (!cloud2 && q(0x03, r)) s.charging = r[4] == 1;
    return true;
}

// Cloud Alpha Wireless: 21 BB <cmd>; 03 -> [3]==1 offline, 0C -> [3]==1 charging, 0B -> [3] %.
bool CloudAlpha(const HidColl& c, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return false;
    auto q = [&](BYTE cmd, std::vector<BYTE>& r) {
        return Query(d, { 0x21, 0xBB, cmd }, r, 1000, [cmd](const std::vector<BYTE>& r) { return r.size() >= 4 && r[0] == 0x21 && r[2] == cmd; });
    };
    std::vector<BYTE> r;
    if (!q(0x03, r)) return false;
    s = Base(c.pid, L"HyperX Cloud Alpha Wireless");
    s.connected = r[3] != 0x01;
    if (!s.connected) return true;
    if (q(0x0C, r)) s.charging = r[3] == 0x01;
    if (q(0x0B, r) && r[3] <= 100) s.percent = r[3];
    return true;
}

// Cloud Alpha 2 Wireless: [cmd][sub]; reply [cmd+1][sub]...; 52 01 -> [2] connected, 50 02 -> [2] %, [3] charging.
bool CloudAlpha2(const HidColl& c, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return false;
    auto q = [&](BYTE cmd, BYTE sub, std::vector<BYTE>& r) {
        return Query(d, { cmd, sub }, r, 1000, [cmd, sub](const std::vector<BYTE>& r) { return r.size() >= 8 && r[0] == cmd + 1 && r[1] == sub; });
    };
    std::vector<BYTE> r;
    if (!q(0x52, 0x01, r)) return false;
    s = Base(c.pid, L"HyperX Cloud Alpha 2 Wireless");
    s.connected = r[2] != 0;
    if (s.connected && q(0x50, 0x02, r) && r[2] <= 100) {
        s.percent = r[2];
        s.charging = r[3] == 0x01;
        s.millivolts = r[6] | (r[7] << 8);
    }
    return true;
}

// Original Pulsefire Haste Wireless (not Haste 2): NGENUITY2 64-byte vendor output/input reports.
// Source: github.com/OpenMouse-Project/mouse-protocol (src/hyperx/index.ts and src/drivers/hyperx/hid.ts),
// building on github.com/evan-razzaque/open-pulsefire-haste. Only the GET_BATTERY (0x51) opcode is sent.
// HID buffers include the unnumbered report ID 0; the payload starts with 0x51, reply echoes it.
// 03F0:028E = 2.4 GHz receiver, 03F0:048E = cable / wired mode.
bool HasteOriginal(const HidColl& c, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return false;
    std::vector<BYTE> r;
    if (!Query(d, { 0x00, 0x51 }, r, 800, [](const std::vector<BYTE>& r) {
            return r.size() >= 6 && r[0] == 0x51;
        })) return false;

    s = Base(c.pid, L"HyperX Pulsefire Haste Wireless");
    s.kind = DeviceKind::Mouse;
    s.via = c.pid == 0x028E ? L"2.4 GHz receiver" : L"USB cable";
    // 0 and FF mean unavailable on this protocol, notably in wired mode.
    if (r[4] >= 1 && r[4] <= 100) {
        s.percent = r[4];
        s.charging = r[5] == 0x01 || r[5] == 0x02;
    }
    return true;
}

// Pulsefire Haste 2 (Core) Wireless: NGENUITY's read-only battery query, the same 52 01 / 50 02 pair as
// Cloud Alpha 2, on the dongle's vendor collection (interface 2). 64-byte reports.
// From github.com/PMarinov1994/ngenuity-linux-cli (Haste 2 Wireless). Verified on a Core Wireless (03F0:0AB5), on
// a Haste 2 Wireless (03F0:0F98, MI_02 FF00:0001, 64-byte reports; level matched NGENUITY, BatteryHub PR #312)
// and on a Haste 2 Mini (03F0:0DA0, level matches NGENUITY). 03F0:0D97 is the Haste 2 Wireless on its USB cable
// (BatteryHub issue #376, read on hardware): same queries, the mouse is always linked.
constexpr USHORT kHaste2Dongle = 0x0F98;
constexpr USHORT kHaste2Cable = 0x0D97;
std::map<USHORT, ULONGLONG> g_hasteLinkUpAt;  // per dongle id: when its mouse linked, 0 while it is not linked
bool g_hastePolled = false;                   // set after the first PollHyperX

bool HasteWireless(const HidColl& c, DeviceStatus& s) {
    const bool wired = c.pid == kHaste2Cable;
    HidDev d;
    if (!d.Open(c)) return false;
    auto q = [&](BYTE cmd, BYTE sub, std::vector<BYTE>& r) {
        return Query(d, { cmd, sub }, r, 1000, [cmd, sub](const std::vector<BYTE>& r) { return r.size() >= 8 && r[0] == cmd + 1 && r[1] == sub; });
    };
    // While the dongle wakes the mouse over the air it answers the battery query with an FF .. report and
    // sends no battery reply until the query is repeated (BatteryHub issue #376): ask up to 4 times.
    auto battery = [&](std::vector<BYTE>& r) {
        for (int i = 0; i < 4; i++) {
            bool waking = false;
            bool got = Query(d, { 0x50, 0x02 }, r, 1000, [&waking](const std::vector<BYTE>& r) {
                if (!r.empty() && r[0] == 0xFF) return waking = true;
                return r.size() >= 8 && r[0] == 0x51 && r[1] == 0x02;
            });
            if (got && !waking) return r[2] <= 100;
            if (!got) return false;
            Sleep(30);
        }
        return false;
    };
    std::vector<BYTE> r;
    // After a reconnect the dongle floods the channel with unrelated reports (44 xx, 45 xx, FB xx) and the
    // link reply can miss the time limit, so a missing link reply is not an error: the battery query decides.
    // On the cable the mouse is always there, whatever the link byte says.
    bool linkKnown = q(0x52, 0x01, r);
    bool linked = wired || !linkKnown || r[2] != 0;
    bool gotBattery = linked && battery(r);
    if (!linkKnown && !gotBattery) return false;

    // For about 5 s after it powers on the mouse reports 40% instead of its real level (measured 2026-11-17 on
    // a Core Wireless: 40% for 2-5 s, then 70%). A reading inside that settle window is not trusted. The first
    // poll after the app starts assumes the mouse has been on for a while.
    const ULONGLONG kSettleMs = 6000;
    ULONGLONG now = GetTickCount64();
    const USHORT id = wired ? kHaste2Dongle : c.pid;  // one mouse on both links
    ULONGLONG& linkUpAt = g_hasteLinkUpAt[id];
    if (!linked) linkUpAt = 0;
    else if (linkUpAt == 0) linkUpAt = g_hastePolled ? now : now - kSettleMs;
    bool settled = now - linkUpAt >= kSettleMs;

    s = Base(id, c.pid == 0x0AB5 ? L"HyperX Pulsefire Haste 2 Core Wireless"
                 : c.pid == 0x0DA0 ? L"HyperX Pulsefire Haste 2 Mini"
                 : c.pid == 0x06BF ? L"HyperX Pulsefire Saga Pro"
                 : c.pid == 0x0CBD ? L"HyperX Pulsefire Haste 2 Pro"
                 : L"HyperX Pulsefire Haste 2 Wireless");
    s.kind = DeviceKind::Mouse;
    if (wired) s.via = L"USB cable";
    s.connected = linked;
    if (gotBattery && settled) {  // an unsettled reading stays unknown, so the tray keeps the last value dimmed
        s.percent = r[2];
        s.charging = r[3] == 0x01 || r[3] == 0x02;
        s.millivolts = r[6] | (r[7] << 8);
    }
    return true;
}

// Pulsefire Dart (Kingston dongle 0951:16E1, vendor collection FF00 on interface 2): the "heartbeat"
// query, a 64-byte zero-padded output report whose first byte is the command 0x51 (sent here with report ID 0).
// The documented reply is the input report 51 00 00 03 <battery 0..100 %> <1 = charging> ...; bytes [6..10] are
// undocumented, so no voltage is reported. The dongle can also answer 51 00 02 EC 05 00 ...: on a real 16E1 dongle
// (2026-11-21) it did so in stretches of half a minute to minutes while NGENUITY showed 69%, trigger unknown. That
// 05 is not a level (reading it as one showed 5%), so only the 00 00 03 layout gives a level; any other heartbeat
// reply lists the mouse as asleep with an unknown level, and the tray keeps the last reading.
// Source: community reverse engineering from NGENUITY captures (see the credits at the top of the driver). Read on a
// real 16E1 dongle on Windows: the collection is MI_02 FF00:0001 with 65-byte input/output/feature reports, and
// the documented reply gave 69%, the level NGENUITY showed at the same time; charging not yet observed. The cable
// variant (0951:16E2, FF13) is not handled.
bool PulsefireDart(const HidColl& c, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return false;
    std::vector<BYTE> r;
    auto heartbeat = [](const std::vector<BYTE>& r) { return r.size() >= 6 && r[0] == 0x51; };
    if (!Query(d, { 0x00, 0x51 }, r, 1000, heartbeat)) return false;
    s = Base(c.pid, L"HyperX Pulsefire Dart");
    s.kind = DeviceKind::Mouse;
    if (r[1] != 0x00 || r[2] != 0x00 || r[3] != 0x03 || r[4] > 100) {
        s.asleep = true;  // answered without a level (e.g. 51 00 02 EC 05): keep the last reading
        return true;
    }
    s.percent = r[4];
    s.charging = r[5] == 0x01;
    return true;
}

// Cloud Flight: 21 FF 05 -> [3..4] mV (above 0x100B means charging).
bool CloudFlight(const HidColl& c, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return false;
    std::vector<BYTE> r;
    if (!Query(d, { 0x21, 0xFF, 0x05 }, r, 1000, [](const std::vector<BYTE>& r) { return r.size() >= 5; })) return false;
    int mv = (r[3] << 8) | r[4];
    s = Base(c.pid, L"HyperX Cloud Flight");
    s.millivolts = mv;
    if (mv > 0x100B) {
        s.charging = true;
    } else if (mv <= 3648) {
        s.percent = Clamp100((int)(0.00125 * mv));
    } else if (mv > 3975) {
        s.percent = 100;
    } else {
        double v = mv;
        s.percent = Clamp100((int)std::lround(0.00000002547505 * std::pow(v, 4) - 0.0003900299 * std::pow(v, 3) +
                                              2.238321 * v * v - 5706.256 * v + 5452299.0));
    }
    return true;
}

// Cloud III S Wireless: report 0C [02 03 01 00 <cmd>]; reply [5] = cmd, [6] = value (FF = invalid).
//   02 -> [6] == 2 connected, 06 -> [6] %, 48 -> [6] 0 discharging / 1 charging / 2 full.
// From github.com/LennardKittner/HyperHeadset (cloud_iii_s_wireless.rs).
bool Cloud3S(const HidColl& c, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return false;
    auto q = [&](BYTE cmd, std::vector<BYTE>& r) {
        return Query(d, { 0x0C, 0x02, 0x03, 0x01, 0x00, cmd }, r, 1000,
                     [cmd](const std::vector<BYTE>& r) { return r.size() >= 7 && r[0] == 0x0C && r[5] == cmd && r[6] != 0xFF; });
    };
    std::vector<BYTE> r;
    if (!q(0x02, r)) return false;
    s = Base(c.pid, c.pid == 0x03C6 ? L"HyperX Cloud Stinger 3 Wireless" : L"HyperX Cloud III S Wireless");
    s.connected = r[6] == 2;
    if (!s.connected) return true;
    if (q(0x06, r) && r[6] <= 100) s.percent = r[6];
    if (q(0x48, r)) s.charging = r[6] == 1 || r[6] == 2;
    return true;
}

// Cloud Stinger Core Wireless (+ 7.1): feature report FF on the FF00:0001 collection (MI_03 Col03).
// From github.com/davidsantanaalves/HyperBatteryMonitor (Devices/CloudStingerCoreWirelessDevice.cs, MIT);
// the PlayStation receiver 03F0:0A93 was verified on hardware there (PR #6: 52 queries, codes 03/05/06).
// SetFeature(command), wait 20 ms, GetFeature(FF):
//   connection: reply [11] == 1 means the headset is on (3 when off; header FF 0C 05 on 0951:170B).
//   battery:    reply FF 12 05, [9] = 03 discharging / 05 charging / 06 full, [11..12] = battery mV (LE).
// All five receivers (03F0:0A93, 03F0:0A8E, 0951:170B, 0951:1713, 0951:173F) can return a stale previous
// report with header FF 01 00 at 20 ms before the fresh reply arrives (observed at 40 ms on 0951:170B,
// where reading the stale connection reply as battery produced 0x0E01 = 3585 mV / 5% or dropped the reading).
// Replies are therefore polled up to 10 x 20 ms until a fresh connection or FF 12 05 battery frame arrives.
// Hardware verified: 0951:170B (discharging, charging, off), 0951:1713, 0951:173F (Cloud Core Wireless DTS,
// using the Stinger Core mV curve), and 03F0:0A8E (HyperBatteryMonitor PR #16).
bool StingerCore(const HidColl& c, DeviceStatus& s) {
    static const std::vector<BYTE> kConnection = { 0xFF, 0x07, 0x00, 0xFD, 0x04, 0x00, 0x00, 0x02, 0x82, 0x03,
                                                   0x05, 0x29, 0x0F, 0x00, 0x00, 0x03, 0x68, 0x10, 0x00, 0x00 };
    static const std::vector<BYTE> kBattery = { 0xFF, 0x07, 0x00, 0xFD, 0x04, 0x0C, 0xF1, 0x02, 0x01, 0x04, 0xF0, 0x0C };
    // mV -> % in 10% steps, from the same source (separate curves while charging and on battery).
    static const int kPct[] = { 100, 90, 80, 70, 60, 50, 40, 30, 20, 10, 0 };
    static const int kChargingMv[] = { 4130, 4090, 4050, 4000, 3967, 3946, 3930, 3916, 3871, 3831, 3400 };
    static const int kDischargingMv[] = { 4121, 4042, 3954, 3905, 3838, 3785, 3763, 3738, 3700, 3651, 3517 };

    HidDev d;
    if (!d.Open(c)) return false;
    auto exchange = [&](const std::vector<BYTE>& cmd, std::vector<BYTE>& r, bool (*good)(const std::vector<BYTE>&)) {
        if (!d.SetFeature(cmd)) return false;
        for (int i = 0; i < 10; i++) {
            Sleep(20);
            if (!d.GetFeature(0xFF, r) || r.size() < 13) return false;
            if (good(r)) return true;
        }
        return false;
    };
    auto fresh = [](const std::vector<BYTE>& r) {
        return !(r[1] == 0x01 && r[2] == 0x00) && !(r[1] == 0x12 && r[2] == 0x05);
    };
    auto battery = [](const std::vector<BYTE>& r) { return r[0] == 0xFF && r[1] == 0x12 && r[2] == 0x05; };

    std::vector<BYTE> r;
    // Some receivers only expose FF 01 00 on connection reads, so keep the last one after 10 retries.
    if (!exchange(kConnection, r, fresh) && !(r.size() >= 13 && r[1] == 0x01 && r[2] == 0x00)) return false;
    s = Base(c.pid, c.pid == 0x173F ? L"HyperX Cloud Core Wireless"
                  : c.pid == 0x0A8E ? L"HyperX Cloud Stinger Core Wireless DTS"
                  : L"HyperX Cloud Stinger Core Wireless");
    s.connected = r[11] == 0x01;
    if (!s.connected || !exchange(kBattery, r, battery)) return true;
    BYTE code = r[9];
    if (code != 0x03 && code != 0x05 && code != 0x06) return true;
    s.millivolts = r[11] | (r[12] << 8);
    s.charging = code == 0x05;
    s.percent = code == 0x06 ? 100 : Interpolate(s.millivolts, code == 0x05 ? kChargingMv : kDischargingMv, kPct, 11);
    return true;
}

// When a HyperX Cloud Stinger 2 Wireless receiver (03F0:0D93) may be queried. Users reported the headset dropping
// its link, sometimes until the receiver was replugged, when the receiver was queried often, e.g. a few seconds
// after a USB arrival or resume, right while it was pairing. This gate keeps every query round at least kMinGapMs
// apart, gives a newly plugged receiver kSettleMs before the first query, and backs off after failed rounds.
namespace stinger2 {

constexpr std::uint64_t kMinGapMs = 60 * 1000;          // at most one query round a minute
constexpr std::uint64_t kSettleMs = 15 * 1000;          // a receiver that just appeared is left alone this long
constexpr std::uint64_t kBackoffBaseMs = 2 * 60 * 1000;  // after a failed round: 2, 4, 8, 16, 30 min
constexpr std::uint64_t kBackoffMaxMs = 30 * 60 * 1000;

class Gate {
public:
    // Call on every poll that sees the receiver. appRunning is false on the app's first poll, when the receiver
    // has presumably been plugged in for a while and need not settle.
    void Seen(std::uint64_t now, bool appRunning) {
        if (seen_) return;
        seen_ = true;
        notBefore_ = appRunning ? now + kSettleMs : now;
    }
    bool MayQuery(std::uint64_t now) const {
        return seen_ && now >= notBefore_ && now >= retryAt_ && (!queried_ || now - lastQuery_ >= kMinGapMs);
    }
    bool BackingOff(std::uint64_t now) const { return failures_ > 0 && now < retryAt_; }
    void Begin(std::uint64_t now) {
        queried_ = true;
        lastQuery_ = now;
    }
    void Succeeded() {
        failures_ = 0;
        retryAt_ = 0;
    }
    void Failed(std::uint64_t now) {
        int shift = std::min(failures_, 4);
        ++failures_;
        retryAt_ = now + std::min(kBackoffBaseMs << shift, kBackoffMaxMs);
    }

private:
    bool seen_ = false, queried_ = false;
    std::uint64_t notBefore_ = 0, lastQuery_ = 0, retryAt_ = 0;
    int failures_ = 0;
};

}  // namespace stinger2

// Cloud Stinger 2 Wireless (03F0:0D93): the Cloud II Wireless read-only request 06 FF BB <cmd> on the FF90:0303
// collection (MI_03 Col03); 01 -> [4] 1 = headset linked, 02 -> [7] %, 03 -> [4] 1 charging / 2 full.
// Bytes from github.com/esdedev/nogenuity (docs/PROTOCOL.md and the 0D93 hid.log in issue #22, where 02 answered
// 06 FF BB 02 00 0F 12 3E = 62%). Unlike the Cloud II, the link state is asked first, so nothing goes to the
// headset while it is off, and the charge state only once a level came back. Not verified on hardware here.
bool QueryStinger2(const HidColl& c, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return false;
    auto q = [&](BYTE cmd, std::vector<BYTE>& r) {
        return Query(d, { 0x06, 0xFF, 0xBB, cmd }, r, 1000,
                     [cmd](const std::vector<BYTE>& r) { return r.size() >= 8 && r[0] == 0x06 && r[1] == 0xFF && r[2] == 0xBB && r[3] == cmd; });
    };
    std::vector<BYTE> r;
    if (!q(0x01, r)) return false;
    s = Base(c.pid, L"HyperX Cloud Stinger 2 Wireless");
    s.connected = r[4] == 0x01;
    if (!s.connected) return true;
    if (q(0x02, r) && r[7] <= 100) s.percent = r[7];
    if (s.percent >= 0 && q(0x03, r)) s.charging = r[4] == 0x01 || r[4] == 0x02;
    return true;
}

// The Stinger 2 receiver is claimed whenever it is present, so the generic HID fallback never probes its
// collections, and it is only queried when stinger2::Gate allows it. Between rounds the last reading is
// reported again; while backing off after a failure it is reported as asleep, which keeps the last level dimmed.
void PollStinger2(PollContext& ctx) {
    constexpr USHORT kVid = 0x03F0, kPid = 0x0D93;
    struct Receiver {
        stinger2::Gate gate;
        DeviceStatus last;
        bool haveLast = false;
    };
    static std::map<std::wstring, Receiver> receivers;  // by HID path: a replugged receiver starts over
    static bool polled = false;
    const bool appRunning = polled;
    polled = true;

    if (ctx.IsClaimed(kVid, kPid)) return;
    bool present = false;
    for (const auto& c : ctx.colls) present |= c.vid == kVid && c.pid == kPid;
    auto colls = ctx.Find(kVid, kPid, [](const HidColl& c) { return c.page() == 0xFF90 && c.usage() == 0x0303; });
    for (auto it = receivers.begin(); it != receivers.end();) {
        bool still = false;
        for (const HidColl* c : colls) still |= c->path == it->first;
        it = still ? std::next(it) : receivers.erase(it);
    }
    if (!present) return;
    ctx.Claim(kVid, kPid);
    if (colls.empty()) return;

    const HidColl& c = *colls.front();
    Receiver& rx = receivers[c.path];
    const ULONGLONG now = GetTickCount64();
    rx.gate.Seen(now, appRunning);
    auto reportLast = [&](bool stale) {
        if (!rx.haveLast) return;
        DeviceStatus s = rx.last;
        if (stale && s.connected) {
            s.asleep = true;
            s.percent = -1;
        }
        ctx.Add(s, kVid, kPid);
    };
    if (!rx.gate.MayQuery(now)) {
        reportLast(rx.gate.BackingOff(now));
        return;
    }
    rx.gate.Begin(now);
    DeviceStatus s;
    bool answered = QueryStinger2(c, s);
    if (answered && (!s.connected || s.percent >= 0)) {
        rx.gate.Succeeded();
        rx.last = s;
        rx.haveLast = true;
        ctx.Add(s, kVid, kPid);
        return;
    }
    rx.gate.Failed(now);
    if (answered) ctx.Add(s, kVid, kPid);  // linked, level missing: shown without a level
    else reportLast(true);
}

struct Model {
    USHORT vid;
    std::vector<USHORT> pids;
    bool (*accept)(const HidColl&);  // which collection carries the protocol
    bool (*poll)(const HidColl&, DeviceStatus&);
};

const Model kModels[] = {
    { 0x03F0, { 0x0FCC, 0x05B7, 0x0C9D, 0x0AC1 }, [](const HidColl& c) { return c.outLen() == 62 && c.inLen() == 62; }, Cloud3 },
    // Cloud II Core Wireless: same 66 <cmd> protocol as Cloud III Wireless, 64-byte reports (HyperHeadset).
    // 0795: the same headset's second id (as listed by HyperHeadset and HaloBattery).
    { 0x03F0, { 0x069F, 0x0995, 0x0795 }, [](const HidColl& c) { return c.page() >= 0xFF00 && c.outLen() >= 62 && c.inLen() >= 62; }, Cloud3 },
    // Cloud III S: report 0C lives on the 64/64-byte collection, which Windows lists under usage page 01C0
    // (not a vendor page). The FF13 (62-byte) and FFC0 (32-byte) collections don't carry it.
    // Cloud Stinger 3 Wireless (03C6) answers the same exchange (confirmed on the headset by a user).
    { 0x03F0, { 0x06BE, 0x02CC, 0x03C6 }, [](const HidColl& c) { return c.outLen() == 64 && c.inLen() == 64; }, Cloud3S },
    // 0D93 (Cloud Stinger 2 Wireless) is not here: PollStinger2 rate-limits it.
    { 0x03F0, { 0x0696, 0x018B, 0x0C8C }, [](const HidColl& c) { return c.page() == 0xFF90 && c.usage() == 0x0303; }, Cloud2 },  // 0C8C: Cloud Flight for PS, untested
    { 0x0951, { 0x1718 }, [](const HidColl& c) { return c.outLen() == 62; }, Cloud2Kingston },
    // Cloud Flight S (0951:16EA / 16EB) shares the Cloud II Wireless read-only protocol.
    // 0951:16EA: FF13:0001 on interface 5, 62-byte input/output (BatteryHub issue #348).
    // Protocol: LennardKittner/HyperHeadset (MIT); hardware confirmation pending.
    { 0x0951, { 0x16EA, 0x16EB }, [](const HidColl& c) {
        return c.page() == 0xFF13 && c.usage() == 0x0001 && c.inLen() == 62 && c.outLen() == 62;
    }, Cloud2Kingston },
    { 0x03F0, { 0x098D }, [](const HidColl& c) { return c.page() >= 0xFF00 && c.outLen() >= 3; }, CloudAlpha },
    { 0x03F0, { 0x08BE }, [](const HidColl& c) { return c.page() == 0xFF13 && c.usage() == 0xFF00; }, CloudAlpha2 },
    // Original Pulsefire Haste Wireless, both 2.4 GHz dongle and USB cable: 64-byte unnumbered vendor reports.
    { 0x03F0, { 0x028E, 0x048E }, [](const HidColl& c) {
        return c.page() == 0xFF00 && c.usage() == 0x0001 && c.inLen() >= 65 && c.outLen() >= 65;
    }, HasteOriginal },
    // Pulsefire Haste 2 Wireless dongle (0F98) and cable (0D97, listed first so the cable wins when both are
    // present), Haste 2 Core Wireless (0AB5) and Haste 2 Mini (0DA0) dongles; all read on hardware.
    // Pulsefire Saga Pro (06BF): the same NGENUITY "universal" 50 02 read (ngenuity-linux-cli's device table;
    // tested on hardware by a user).
    { 0x03F0, { 0x0AB5, kHaste2Cable, kHaste2Dongle, 0x0DA0, 0x06BF }, [](const HidColl& c) { return c.page() >= 0xFF00 && c.outLen() >= 2 && c.inLen() >= 8; }, HasteWireless },
    // Pulsefire Haste 2 Pro: the Haste 2 dongle's FF00:0001 collection, untested.
    { 0x03F0, { 0x0CBD }, [](const HidColl& c) { return c.page() == 0xFF00 && c.usage() == 0x0001 && c.inLen() == 64 && c.outLen() == 64; }, HasteWireless },
    // Pulsefire Dart dongle (Kingston): vendor collection FF00:0001 on MI_02, 65-byte reports on Windows.
    { 0x0951, { 0x16E1 }, [](const HidColl& c) {
        return c.page() == 0xFF00 && c.outLen() >= 2 && c.inLen() >= 6;
    }, PulsefireDart },
    { 0x0951, { 0x16C4, 0x1723, 0x1749 }, [](const HidColl& c) { return c.page() >= 0xFF00 && c.outLen() >= 3; }, CloudFlight },
    { 0x03F0, { 0x0E90 }, [](const HidColl& c) { return c.page() >= 0xFF00 && c.outLen() >= 3; }, CloudFlight },  // Cloud Flight (HP)
    // Cloud Stinger Core Wireless: PlayStation receivers (HP 0A93, Kingston 1713), the HP DTS receiver (0A8E), the
    // original Kingston receiver, and the Cloud Core Wireless DTS receiver (Kingston 173F)
    // 0B93: another PlayStation receiver of the same headset, untested.
    { 0x03F0, { 0x0A93, 0x0A8E, 0x0B93 }, [](const HidColl& c) { return c.page() == 0xFF00 && c.usage() == 0x0001 && c.featLen() >= 32; }, StingerCore },
    { 0x0951, { 0x170B, 0x1713, 0x173F }, [](const HidColl& c) { return c.page() == 0xFF00 && c.usage() == 0x0001 && c.featLen() >= 32; }, StingerCore },
};

}  // namespace

void PollHyperX(PollContext& ctx) {
    PollStinger2(ctx);
    for (const auto& m : kModels) {
        for (USHORT pid : m.pids) {
            if (ctx.IsClaimed(m.vid, pid)) continue;
            for (const HidColl* c : ctx.Find(m.vid, pid, m.accept)) {
                DeviceStatus s;
                if (m.poll(*c, s)) {
                    ctx.Add(s, m.vid, pid);
                    // Mouse on its cable: the dongle would only list it again (switched off), under the same key.
                    if (m.vid == 0x03F0 && pid == kHaste2Cable) ctx.Claim(0x03F0, kHaste2Dongle);
                    break;
                }
            }
        }
    }
    g_hastePolled = true;
}

}

void PollHyperX(PollContext& ctx) { wb_driver_hyperx::PollHyperX(ctx); }

namespace wb_driver_ichip_keyboard {
// Keyboards on the I-CHIP receiver 056D:C077 (Yunzii B87, read on hardware by BatteryHub; MageGee Light87). The
// receiver keeps the last level the keyboard reported. Vendor collection FF00:0001, 64-byte reports with id 0A:
//   request  0A 05 00 ...
//   reply    0A 05 ... [14] level %, [15] voltage in 0.1 V
// Protocol from github.com/jordan-lee-code/yunzii-applet (battery_reader.py).
void PollIChipKeyboard(PollContext& ctx) {
    constexpr USHORT kVid = 0x056D, kPid = 0xC077;
    if (ctx.IsClaimed(kVid, kPid)) return;
    for (const HidColl* c : ctx.Find(kVid, kPid, [](const HidColl& c) {
             return c.iface == 1 && c.page() == 0xFF00 && c.usage() == 0x0001 && c.inLen() == 64 && c.outLen() == 64 &&
                    c.featLen() == 0;
         })) {
        HidDev d;
        if (!d.Open(*c)) continue;
        DeviceStatus s;
        if (!AskHid(d, { 0x0A, 0x05 }, 500, [&](const std::vector<BYTE>& r) {
                if (r.size() < 16 || r[0] != 0x0A || r[1] != 0x05 || r[14] < 1 || r[14] > 100) return false;
                s.percent = r[14];
                s.millivolts = r[15] * 100;
                return true;
            }))
            continue;
        s.key = L"ichip:056D:C077";
        s.name = HidProduct(*c);
        std::wstring lower = s.name;
        for (auto& ch : lower) ch = (wchar_t)towlower(ch);
        if (s.name.empty() || lower.find(L"receiver") != std::wstring::npos) s.name = L"I-CHIP wireless keyboard";
        s.kind = DeviceKind::Keyboard;
        s.via = L"2.4 GHz receiver";
        ctx.Add(s, kVid, kPid);
        break;
    }
}

}

void PollIChipKeyboard(PollContext& ctx) { wb_driver_ichip_keyboard::PollIChipKeyboard(ctx); }
namespace wb_driver_ikf {
// iKF headsets on their receivers (VID 38B1). iKF Hub uses one battery query for all models; read on an iKF-V11 Pro
// (3411) by BatteryHub, the others are untested. Vendor collection FF00:0001, 64-byte reports:
//   request  02 55 80 00 06 00 FF [seq] 02 FA 0C AA 00 ...
//   reply    03 55 80 00 08 00 FF [seq] [payload length] 0C [level %] .. .. AA 00 ...
// No charging flag.
namespace {

constexpr USHORT kVid = 0x38B1;

struct Model {
    USHORT pid;
    const wchar_t* name;
};
constexpr Model kModels[] = {
    { 0x3411, L"iKF-V11 Pro" },
    { 0x3412, L"iKF-King G" },
    { 0x3418, L"iKF-\u5F71\u523A Pro" },
    { 0x3419, L"iKF-V11 Pro 2.0" },
    { 0x341A, L"iKF-V11 Turbo" },
};

// The level in a reply, or -1.
int ParseLevel(const std::vector<BYTE>& r) {
    if (r.size() < 12 || r[0] != 0x03 || r[1] != 0x55 || !(r[2] & 0x80) || r[6] != 0xFF) return -1;
    const size_t end = 9 + (size_t)r[8];
    if (r[8] < 2 || end >= r.size() || r[end] != 0xAA || r[9] != 0x0C || r[10] > 100) return -1;
    return r[10];
}

}  // namespace

void PollIkf(PollContext& ctx) {
    static BYTE seq = 0;
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(kVid, m.pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, m.pid, [](const HidColl& c) {
                 return c.page() == 0xFF00 && c.usage() == 0x0001 && c.inLen() == 64 && c.outLen() == 64;
             })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            DeviceStatus s;
            for (int attempt = 0; attempt < 2 && s.percent < 0; ++attempt) {
                AskHid(d, { 0x02, 0x55, 0x80, 0x00, 0x06, 0x00, 0xFF, seq++, 0x02, 0xFA, 0x0C, 0xAA }, 800,
                       [&](const std::vector<BYTE>& r) { return (s.percent = ParseLevel(r)) >= 0; });
            }
            if (s.percent < 0) continue;
            s.key = L"ikf:" + Hex4(m.pid);
            s.name = m.name;
            s.kind = DeviceKind::Headset;
            s.via = L"2.4 GHz receiver";
            s.graceSec = 1800;
            ctx.Add(s, kVid, m.pid);
            break;
        }
    }
}

}

void PollIkf(PollContext& ctx) { wb_driver_ikf::PollIkf(ctx); }
namespace wb_driver_jbl {
// Quantum 350 (0ECB:206B): JBL QuantumENGINE 2.9.4 registers BatteryLevelProp (HIDV1 GET 49)
// and HIDV1WirelessConnectionStateProp (GET 68) for Q350TV1. Each returns one payload byte.
// The Windows collection is documented in BatteryHub issue #259.
//
// Quantum 610 Wireless (0ECB:205C, ID from JBL's QuantumUSBAudio.inf as listed in
// https://github.com/sidmax7/QuantumEngine quantum-linux/crates/jbl-quantum/src/models.rs): the same HIDV1
// GET 49 (battery, 0-100) and GET 68 (link, 01 = headset connected) on HID interface 5, captured on a real
// 610 dongle in https://github.com/Tymon3310/jbl-quantum-linux/blob/main/docs/QUANTUM610_PACKETS.md.
// The firmware answers an unimplemented report id with the previous implemented one, so the reply's
// first byte must match the id asked for (GetFeatureByte checks it). Only GETs are sent.
//
// Quantum 360 Wireless (0ECB:2115, same ID source; dongle listed with the HIDV1 dongle models in
// https://github.com/Tymon3310/jbl-quantum-linux/blob/main/docs/QUANTUM_LINEUP.md). Not HIDV3: its
// Windows dump in BatteryHub issue #183 has no FF12 collection, only the 350's layout of a Generic
// Desktop usage 0 collection (interface 5, 64-byte feature = the 63-byte HIDV1 reports) next to a
// telephony one. Same read-only GET 68 / GET 49.
//
// Quantum 810 Wireless (0ECB:2069 2.4 GHz dongle, HID product string "JBL Quantum810 Wireless Chat"):
// github.com/sidmax7/QuantumEngine (MIT / Apache-2.0), tested on this dongle, reads the battery with GET 49 and the
// link with GET 68 (quantum-linux/crates/jbl-quantum/src/protocol.rs), the same HIDV1 reports as the 610.
// A Windows `--dump` of a real 810 dongle (2026-11-20) shows a single HID collection on interface 5, FF13:0001
// (input 2, output 62, feature 64 bytes), and no FF12 collection; the level read there (75%) matched JBL
// QuantumENGINE.
//
// JBL Quantum 520 / 650 / 850 / 950 (and X variants) headsets, vendor 0ECB, "HIDV3" protocol on the
// vendor collection with usage page FF12 (64-byte reports: input 86, output 87, feature 88).
//   request (feature 88): [88][00 DD][01 00][01][00][02 00][feature lo][feature hi]
//            identifier DD00 = the device itself, command 0001 = get device info, 1 packet, index 0,
//            payload = the 2-byte feature id
//   reply   (input 86):   [86][00 DD][01 00][01][00][len lo][len hi][status lo][status hi]
//                         [feature lo][feature hi][size lo][size hi][value...]
//            status bit 15 set = error
// Battery = feature 000D, one byte: bit 7 charging, bits 0..6 percent.
// Read from JBL QuantumENGINE 2.9.4 (HIDV3Device / PowerFeature.Battery.HIDV3Left) and checked
// against a Quantum 650 Wireless on its 2.4 GHz dongle; the other models use the same code path there.
namespace {

constexpr USHORT kVid = 0x0ECB;
constexpr USHORT kBatteryFeature = 0x000D;

struct Model { USHORT pid; const wchar_t* name; bool dongle; };
constexpr Model kModels[] = {
    { 0x2125, L"JBL Quantum 650 Wireless", true },  { 0x2126, L"JBL Quantum 650 Wireless", false },
    { 0x213B, L"JBL Quantum 650X Wireless", true }, { 0x213D, L"JBL Quantum 650X Wireless", false },
    { 0x2127, L"JBL Quantum 950 Wireless", true },  { 0x2128, L"JBL Quantum 950 Wireless", false },
    { 0x213E, L"JBL Quantum 950X Wireless", true }, { 0x2140, L"JBL Quantum 950X Wireless", false },
    { 0x218D, L"JBL Quantum 520 Wireless", true },  { 0x218E, L"JBL Quantum 520 Wireless", false },
    { 0x21A7, L"JBL Quantum 520X Wireless", true }, { 0x21A9, L"JBL Quantum 520X Wireless", false },
    { 0x219A, L"JBL Quantum 850 Wireless", true },  { 0x219B, L"JBL Quantum 850 Wireless", false },
};

// With the headset switched off the dongle does not answer at all, so a timeout means "not there".
bool GetBattery(HidDev& d, BYTE& info) {
    d.Flush();
    if (!d.SetFeature({ 0x88, 0x00, 0xDD, 0x01, 0x00, 0x01, 0x00, 0x02, 0x00, (BYTE)kBatteryFeature,
                        (BYTE)(kBatteryFeature >> 8) }))
        return false;
    ULONGLONG end = GetTickCount64() + 800;
    std::vector<BYTE> r;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (d.Read(r, left) < 16) return false;
        // Only the reply to "get device info" sent to the device itself.
        if (r[0] != 0x86 || r[1] != 0x00 || r[2] != 0xDD || r[3] != 0x01 || r[4] != 0x00 || r[5] != 0x01) continue;
        if (r[10] & 0x80) return false;  // error status (bit 15)
        if (r[11] != (BYTE)kBatteryFeature || r[12] != (BYTE)(kBatteryFeature >> 8)) continue;
        if (r[13] == 0 && r[14] == 0) continue;  // empty feature value
        info = r[15];
        return (info & 0x7F) <= 100;
    }
    return false;
}

// HIDV1 headsets: GET 68 (wireless link) and GET 49 (battery percent), one payload byte each.
struct Hidv1Model { USHORT pid; int iface; USHORT page; const wchar_t* name; };  // page 0 = any collection
constexpr Hidv1Model kHidv1Models[] = {
    { 0x206B, 3, 0x0001, L"JBL Quantum 350 Wireless" },
    { 0x205C, 5, 0, L"JBL Quantum 610 Wireless" },
    { 0x2115, 5, 0x0001, L"JBL Quantum 360 Wireless" },
    { 0x2069, 5, 0, L"JBL Quantum 810 Wireless" },  // its interface 5 collection is FF13:0001
    { 0x2088, 5, 0, L"JBL Quantum 910 Wireless" },  // FF13:0001 on interface 5, tested in BatteryHub issue #4222
    // Quantum 800 (203E): QuantumENGINE's Q800 HIDV1 uses the same GET 68 / GET 49 on interface 5, FF00:0001
    // (read on hardware by a user). No charging state.
    { 0x203E, 5, 0, L"JBL Quantum 800" },
    { 0x203C, 5, 0, L"JBL Quantum 600 Wireless" },
};

void PollHidv1(PollContext& ctx) {
    for (const Hidv1Model& m : kHidv1Models) {
        if (ctx.IsClaimed(kVid, m.pid)) continue;
        for (const auto* c : ctx.Find(kVid, m.pid, [&m](const HidColl& c) {
                 return c.iface == m.iface && c.featLen() >= 2 &&
                        (m.page == 0 || (c.page() == m.page && c.usage() == 0));
             })) {
            HidDev d;
            BYTE linked = 0, percent = 0;
            // The Quantum 800 declares 64-byte feature reports: fall back to a full-length GET.
            auto get = [&d](BYTE id, BYTE& v) {
                if (d.GetFeatureByte(id, v)) return true;
                std::vector<BYTE> r;
                if (!d.GetFeature(id, r) || r.size() < 2 || r[0] != id) return false;
                v = r[1];
                return true;
            };
            if (!d.OpenReadOnly(*c) || !get(0x68, linked) || linked != 1 || !get(0x49, percent) || percent > 100) continue;
            DeviceStatus s;
            s.key = L"jbl:" + Hex4(m.pid);
            s.name = m.name;
            s.kind = DeviceKind::Headset;
            s.via = L"2.4 GHz receiver";
            s.percent = percent;
            ctx.Add(s, kVid, m.pid);
            break;
        }
    }
}

}  // namespace

void PollJbl(PollContext& ctx) {
    PollHidv1(ctx);
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(kVid, m.pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, m.pid, [](const HidColl& c) {
                 return c.page() == 0xFF12 && c.featLen() >= 11 && c.inLen() >= 16;
             })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            BYTE info = 0;
            if (!GetBattery(d, info)) continue;
            DeviceStatus s;
            s.key = L"jbl:" + Hex4(m.pid);
            s.name = m.name;
            s.kind = DeviceKind::Headset;
            s.via = m.dongle ? L"2.4 GHz receiver" : L"USB cable";
            s.percent = info & 0x7F;
            s.charging = (info & 0x80) != 0;
            ctx.Add(s, kVid, m.pid);
            break;
        }
    }
}

}

void PollJbl(PollContext& ctx) { wb_driver_jbl::PollJbl(ctx); }
namespace wb_driver_keychron {
// Keychron mice on Keychron's 2.4 GHz receivers or their USB cable, with Keychron Launcher's "8k" protocol on the
// vendor collection FFC1:0001, numbered 64-byte reports:
//   request  B3 06 00 ...      the mouse's base info (read only)
//   reply    B4 06 ... [20]    bits 0..6 = level %, bit 7 = charging
//   request  B5 03 00 ...      the receiver's slots (read only)
//   reply    B6 03 ...         three slots at [3] / [8] / [13]: vid LE16, pid LE16, status (1 = connected)
// As upstream's keychron driver does, a receiver is only sent B3 06 while a slot holds a connected mouse: a
// keyboard paired to it never answers, and while the mouse sleeps or uses its cable or Bluetooth, its slot's
// status is 0 and the receiver answers B6 E4.
//  * Link-KM (3434:D026) and the M5 (1K) on its cable (3434:D068): checked on an M5 in windhawk-mods#8421, whose
//    slot holds the cable's product id. The D026 exchange matches the one documented by HaloBattery
//    (providers/keychron.py) and recorded by ImperaLuna/Nova. Over Bluetooth the M5 has the cable's ids, without
//    the FFC1 collection.
//  * BM25 on its cable (3434:D062) and on the Link-KM, and M6 (slot id D060 or D064) on the Link-KM: read on
//    hardware by BatteryHub.
//  * Ultra-Link 8K (D028), Link-KM for mice (D029) and TurboLink 8K (D05A): confirmed by owners of an M5 8K on
//    D028 (BatteryHub issue #12) and a G6 HE 8K on D05A (BatteryHub issue #18), and by upstream on an M6 on D029.
namespace {

constexpr USHORT kVid = 0x3434, kM5Cable = 0xD068, kBm25Cable = 0xD062;
constexpr USHORT kSlotQ6Ultra8k = 0x1260;  // keyboard

// By the product id in a receiver slot or of a cable. The M5 is named as Windows names it over Bluetooth, so that
// the display matches the two.
const wchar_t* MouseName(USHORT pid) {
    switch (pid) {
        case 0xD060: case 0xD064: return L"Keychron M6";  // M6 / M6S
        case kBm25Cable: return L"Keychron BM25";
        case kM5Cable: return L"Keychron M5";
    }
    return L"Keychron mouse";
}

// Asks the receiver's slots for a connected mouse and sets `mouse` to the pid of the first one.
bool ConnectedMouse(HidDev& d, USHORT& mouse) {
    bool found = false;
    AskHid(d, { 0xB5, 0x03 }, 600, [&](const std::vector<BYTE>& r) {
        if (r.size() < 18 || r[0] != 0xB6 || r[1] != 0x03) return false;
        for (int off : { 3, 8, 13 }) {
            USHORT vid = (USHORT)(r[off] | (r[off + 1] << 8)), pid = (USHORT)(r[off + 2] | (r[off + 3] << 8));
            if (found || !vid || !r[off + 4] || pid == kSlotQ6Ultra8k) continue;
            mouse = pid;
            found = true;
        }
        return true;
    });
    return found;
}

}  // namespace

void PollKeychron(PollContext& ctx) {
    for (USHORT pid : { kM5Cable, kBm25Cable, (USHORT)0xD026, (USHORT)0xD028, (USHORT)0xD029, (USHORT)0xD05A }) {
        if (ctx.IsClaimed(kVid, pid)) continue;
        auto colls = ctx.Find(kVid, pid, [](const HidColl& c) {
            return c.page() == 0xFFC1 && c.usage() == 0x0001 && c.inLen() == 64 && c.outLen() == 64;
        });
        if (colls.empty()) continue;
        ctx.Claim(kVid, pid);
        HidDev d;
        if (!d.Open(*colls[0])) continue;
        bool cable = pid == kM5Cable || pid == kBm25Cable;
        USHORT mouse = pid;
        if (!cable && !ConnectedMouse(d, mouse)) continue;
        DeviceStatus s;
        s.key = L"keychron:" + Hex4(mouse);  // the same for a mouse on its receiver and its cable
        if (std::any_of(ctx.out.begin(), ctx.out.end(), [&](const DeviceStatus& o) { return o.key == s.key; }))
            continue;  // listed on its cable
        s.name = MouseName(mouse);
        s.kind = DeviceKind::Mouse;
        s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
        if (!cable) s.graceSec = 1800;
        bool answered = AskHid(d, { 0xB3, 0x06 }, 600, [&](const std::vector<BYTE>& r) {
            if (r.size() < 21 || r[0] != 0xB4 || r[1] != 0x06) return false;
            int level = r[20] & 0x7F;
            if (level < 1 || level > 100) return false;
            s.percent = level;
            s.charging = (r[20] & 0x80) != 0;
            return true;
        });
        if (answered) ctx.out.push_back(s);
    }
}

}

void PollKeychron(PollContext& ctx) { wb_driver_keychron::PollKeychron(ctx); }
namespace wb_driver_kysona {
// Kysona, Pulsar and ATK / VXE wireless mice (VID 3554, ATK dongles 373B), G-Wolves models on this protocol
// (VID 33E4, e.g. Fenrir Asym) and the original Hitscan
// Hyperlight (VID 3770, verified on the 1K receiver 3770:0200), Pulsar's newer XS-1 generation
// (VID 3710, verified on the 8K Dongle 3710:5406) and Redragon's Compx-based mice (M916 Pro 1K,
// M913 tri-mode, G49: receiver 3554:F55D / F5D5, cable F55E; verified on an M916 Pro 1K through
// the F55D receiver). They share one protocol:
// 17-byte output/input report id 08: [08][cmd][0 x14][checksum], checksum = 0x55 - sum(bytes 0..15).
//   cmd 03 = online status -> reply [6] = 1 when the mouse is connected to the dongle
//   cmd 04 = battery       -> reply [6] = percent, [7] = charging, [8..9] = millivolts
//   cmd 10 = ReadCIDMID    -> reply [2] = 0 (ok), [6] = customer id, [7] = model id. Only asked on Pulsar's
//            vendor id, whose shared dongles ("8K Dongle Gen.2") do not name the mouse; see PulsarModelName.
//            Command number from Pulsar's web driver (bbb.pulsar.gg/cMouse) and github.com/DenzoNL/lamzuctl.
// ATK VXE Dragonfly R1 family (receivers 3554:F58A / F58E / F505 and 373B:1085, cables 3554:F58C /
// F58F / F506 and 373B:1272) uses the same protocol on vendor collection FF02:0002; its receivers expose
// several other 17-byte vendor collections (FF03..FF06), so FF02:0002 is tried first. IDs from upstream
// (verified on F505). The R1 Pro cable 373B:1272 is from issue #364; the R1 SE+ receiver 373B:1085 /
// cable 3554:F58F pair is from a user's --dump taken while charging.
// ATK's 8K receivers named "Wireless mouse 8k dongle-L" use it on FF02:0002 too: 373B:1278 (A9 / Ghost
// Ultimate, BatteryHub issues #492 and #4283), 11D9 (A9 Air, F1 Ultimate 2.0; its cable 11E4, BatteryHub
// issue #3481) and 11FE (A9 Ultra Max 2, my-windhawk-mods#129). 111A (A9 Ultra, BatteryHub device request
// #3178, untested) lists the same collections.
// Other Compx receivers BatteryHub reads with it: 3554:F512, shared by the Chimera V2, Talan Aero and Nova
// Ergo (BatteryHub issue #112), F503 (VGN, issue #3218), F527 (Zaopin, upstream's docs/zaopin_8k_receiver.md),
// the SCYROX 8K dongle F5F7 and V6 cable F5F6 (BatteryHub PR #145; a VARO V1 on F5F7 reads as asleep, issue
// #2929) and MADLIONS' 373B:1040 ("MAD 8K DONGLE", issues #85 and #205).
// Teevolution Terra: 1K receiver 3554:F520 and cable F522 (checked on the mouse in windhawk-mods#9426), and the
// "RapidSync" 8K receiver F523 (HaloBattery issue #300), on FF02:0002.
// VXE Mad R: 1K receiver 373B:104D and cable 103F, read on hardware by BatteryHub.
// ENDORFY LIV Plus Wireless: also on receiver 3738:00AE, frames 03 / 04 captured from ENDORFY's app (BatteryHub
// issue #4413).
// HECATE (Edifier) mice: dongle 35BB:D3FB, mouse over cable D3FA / D3FC / D3FD (HECATE Connect's
// Config.ini). HECATE headsets on 35BB speak something else and are never sent these frames.
// Reference: Linux drivers/hid/hid-kysona.c (Lode Willems) and the hid-pulsar patch discussion;
// Redragon ids from github.com/EliottV17/redragon-battery-omarchy and github.com/pingpingjinping/g49-web-control.
namespace {

// Products that use this protocol: the ids above, the devices of Linux drivers/hid/hid-pulsar.c and
// the G-Wolves models without "XVI" in mouse.xyz/Config/env-models.json.
bool IsKnown(USHORT vid, USHORT pid) {
    switch (vid) {
        case 0x3554:
            switch (pid) {
                case 0xF507: case 0xF508: case 0xF509:  // Pulsar
                case 0xF57C: case 0xF57D: case 0xF5D5:  // Kysona M600 / M600 V2, Redragon
                case 0xF55D: case 0xF55E:               // Redragon
                case 0xF58A: case 0xF58C: case 0xF58E: case 0xF58F: case 0xF505: case 0xF506:  // VXE R1
                case 0xFB43: case 0xFB44:               // Attack Shark R11 Ultra
                case 0xF512: case 0xF503: case 0xF527:  // Chimera V2 / Talan Aero / Nova Ergo, VGN, Zaopin
                case 0xF5F7: case 0xF5F6:               // SCYROX 8K dongle, V6 cable
                case 0xF520: case 0xF522: case 0xF523:  // Teevolution Terra
                    return true;
                default:
                    return false;
            }
        case 0x373B:
            switch (pid) {
                case 0x1085: case 0x1272:  // VXE R1 SE+ receiver, R1 Pro cable
                case 0x1278: case 0x11D9: case 0x11FE: case 0x111A:  // 8K receivers
                case 0x11E4:  // F1 Ultimate 2.0 cable
                case 0x1040:  // MADLIONS 8K receiver
                case 0x104D: case 0x103F:  // VXE Mad R 1K receiver, cable
                    return true;
                default:
                    return false;
            }
        case 0x3770: return pid == 0x0200;  // Hitscan Hyperlight
        case 0x3710: return pid == 0x5406 || pid == 0x3510;  // Pulsar XS-1 8K Dongle, X2N CrazyLight cable
        case 0x35BB: return pid == 0xD3FA || pid == 0xD3FB || pid == 0xD3FC || pid == 0xD3FD;  // HECATE mice
        // HATOR Quasar 3 PRO / Ultra / Ultima, Pulsar 3 PRO; the other 379A ids are Rongyuan receivers and keyboards.
        case 0x379A: return pid == 0x3328 || pid == 0x0CEC || pid == 0x3319 || pid == 0x3904;
        case 0x3738: return pid == 0x00AE;  // ENDORFY LIV Plus Wireless
        case 0x33E4:
            switch (pid) {
                case 0x1619: case 0x2119: case 0x2619: case 0x2719: case 0x3519: case 0x3619: case 0x3854: case 0x4219:
                case 0x4718: case 0x4719: case 0x5219: case 0x5418: case 0x5419: case 0x5618: case 0x5619:
                    return true;
                default:
                    return false;
            }
        default:
            return false;
    }
}

// Redragon uses Compx's own ids, and its receiver only calls itself "2.4G Wireless Receiver".
bool IsRedragon(USHORT vid, USHORT pid) { return vid == 0x3554 && (pid == 0xF55D || pid == 0xF5D5 || pid == 0xF55E); }

// R1 variants pair a receiver with a cable, sometimes under a different vendor id. A cable reports
// under its receiver's key, so charging updates the same entry instead of adding a second one during
// the receiver's grace period (#2259). F58A/F58C is verified; the SE+ pair comes from a user's --dump
// taken while the mouse was charging; F505/F506 follows the order PR #69 lists them in.
struct R1Link {
    USHORT rxVid, rxPid;  // receiver, also the canonical key
    USHORT txVid, txPid;  // USB cable
};
constexpr R1Link kR1Links[] = {
    { 0x3554, 0xF58A, 0x3554, 0xF58C },  // R1
    { 0x3554, 0xF58A, 0x373B, 0x1272 },  // R1 Pro (issue #364)
    { 0x373B, 0x1085, 0x3554, 0xF58F },  // R1 SE+
    { 0x3554, 0xF505, 0x3554, 0xF506 },  // 4K receiver
};

bool IsVxeR1(USHORT vid, USHORT pid) {
    if (vid == 0x3554 && pid == 0xF58E) return true;  // receiver from #69, no confirmed cable pair
    for (const auto& l : kR1Links)
        if ((vid == l.rxVid && pid == l.rxPid) || (vid == l.txVid && pid == l.txPid)) return true;
    return false;
}

// Attack Shark R11 Ultra (PR #3297): receiver 3554:FB44 and cable 3554:FB43, same protocol; one entry.
bool IsR11Ultra(USHORT vid, USHORT pid) { return vid == 0x3554 && (pid == 0xFB43 || pid == 0xFB44); }

// Teevolution Terra: 1K receiver 3554:F520, 8K receiver F523 and cable F522; one entry.
bool IsTerra(USHORT vid, USHORT pid) { return vid == 0x3554 && (pid == 0xF520 || pid == 0xF522 || pid == 0xF523); }

// VXE Mad R: 1K receiver 373B:104D and cable 103F; one entry.
bool IsMadR(USHORT vid, USHORT pid) { return vid == 0x373B && (pid == 0x104D || pid == 0x103F); }

std::pair<USHORT, USHORT> KeyIds(USHORT vid, USHORT pid) {
    if (IsR11Ultra(vid, pid)) return { 0x3554, 0xFB44 };
    if (IsTerra(vid, pid)) return { 0x3554, 0xF520 };
    if (IsMadR(vid, pid)) return { 0x373B, 0x104D };
    for (const auto& l : kR1Links)
        if ((vid == l.rxVid && pid == l.rxPid) || (vid == l.txVid && pid == l.txPid)) return { l.rxVid, l.rxPid };
    return { vid, pid };
}

bool IsVxeCable(USHORT vid, USHORT pid) {
    for (const auto& l : kR1Links)
        if (vid == l.txVid && pid == l.txPid) return true;
    return false;
}

bool IsCable(USHORT vid, USHORT pid) {
    // Pulsar numbers its dongles 5xxx (5406, 5407, 5501...) and the mice on their cable 3xxx / 7xxx / 9xxx
    // (pid lists in bbb.pulsar.gg/cMouse/cfg.json; 3510 = X2N CrazyLight verified).
    bool pulsar_cable = vid == 0x3710 && (pid >> 12) != 5;
    return (vid == 0x33E4 && GWolvesIsCable(pid)) || (vid == 0x35BB && (pid == 0xD3FA || pid == 0xD3FC || pid == 0xD3FD)) ||
           pulsar_cable || (vid == 0x3554 && (pid == 0xF55E || pid == 0xF507 || pid == 0xF57D || pid == 0xFB43 || pid == 0xF5F6 || pid == 0xF522)) ||
           (vid == 0x373B && (pid == 0x11E4 || pid == 0x103F)) || IsVxeCable(vid, pid);
}

BYTE Checksum(const BYTE* b) {
    unsigned sum = 0;
    for (int i = 0; i < 16; i++) sum += b[i];
    return (BYTE)(0x55 - sum);
}

// Sends `cmd` and waits for its checksummed reply.
bool Query(HidDev& d, BYTE cmd, std::vector<BYTE>& r) {
    std::vector<BYTE> req(17, 0);
    req[0] = 0x08;
    req[1] = cmd;
    req[16] = Checksum(req.data());
    d.Flush();
    if (!d.Write(req)) return false;
    ULONGLONG end = GetTickCount64() + 500;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0 || d.Read(r, left) < 17) return false;
        if (r[0] == 0x08 && r[1] == cmd && r[16] == Checksum(r.data())) return true;
    }
}

std::wstring CleanName(std::wstring n, USHORT vid, USHORT pid) {
    if (vid == 0x33E4) return GWolvesModelName(pid);
    if (IsRedragon(vid, pid)) return L"Redragon wireless mouse";  // shared by several models
    if (IsVxeR1(vid, pid)) return L"VXE Dragonfly R1";  // the receivers call themselves "VXE NordicMouse 1K Dongle" etc.
    if (IsR11Ultra(vid, pid)) return L"Attack Shark R11 Ultra";
    if (IsTerra(vid, pid)) return L"Teevo Terra Pro";  // F520 and F522 call themselves this, F523 "RapidSync"
    if (IsMadR(vid, pid)) return L"VXE Mad R";
    // Shared receivers that only call themselves "2.4G Wireless Receiver" / "Compx 2.4G Wireless 8K Receiver".
    if (vid == 0x3554 && (pid == 0xF512 || pid == 0xF527)) return L"Wireless mouse";
    if (vid == 0x373B && pid == 0x1040) return L"MADLIONS mouse";  // "MAD 8K DONGLE"
    for (const wchar_t* suffix : { L" Dongle", L" Receiver", L" 2.4G", L" Wireless Receiver" }) {
        size_t l = wcslen(suffix);
        if (n.size() > l && n.compare(n.size() - l, l, suffix) == 0) n = n.substr(0, n.size() - l);
    }
    if (vid == 0x3770) return L"Hitscan Hyperlight";  // the receiver only calls itself "Hitscan USB Receiver"
    if (vid == 0x35BB) return L"HECATE mouse";
    if (vid == 0x3738) return L"ENDORFY LIV Plus Wireless";
    if (vid == 0x379A && pid == 0x3904) return L"HATOR Pulsar 3 PRO";
    if (vid == 0x379A) return pid == 0x3328 ? L"HATOR Quasar 3 PRO" : pid == 0x0CEC ? L"HATOR Quasar 3 Ultra" : L"HATOR Quasar 3 Ultima";
    // ATK's 8K receivers are shared by several models and only call themselves "Wireless mouse 8k dongle-L".
    if (vid == 0x373B && (n.empty() || _wcsnicmp(n.c_str(), L"Wireless mouse", 14) == 0)) return L"ATK wireless mouse";
    if (n.empty()) n = L"Wireless mouse";
    return n;
}

// Model names of Pulsar's XS-1 generation mice (X2 / X2H / X2N / X3 / Xlite CrazyLight, the signature
// editions, ...). Their dongles are shared (3710:5406 calls itself "8K Dongle Gen.2"), so the model is
// only known from the customer / model id the mouse reports to ReadCIDMID.
// Table from Pulsar's web driver, https://bbb.pulsar.gg/cMouse/devicename.json (cid 87, entry = MID - 1);
// colourways and editions of one shape are folded into the shape's name. MIDs it lists as a placeholder
// ("Pulsar device") are left out. Verified on an X2N CrazyLight Mini (MID 26)
// through 3710:5406 and on its cable (3710:3510, which names itself "X2N CrazyLight").
const wchar_t* PulsarModelName(unsigned cid, unsigned mid) {
    struct Model { const wchar_t* name; unsigned char mids[24]; };
    static const Model kModels[] = {
        { L"Pulsar X2 CrazyLight Mini",
          { 1, 2, 3, 4, 5, 6, 9, 10, 12, 13, 14, 15, 16, 43, 44, 82, 85, 86, 95, 96, 130, 131, 132 } },
        { L"Pulsar X2 CrazyLight Medium", { 27, 70, 79, 80, 81, 83, 84, 87, 88, 89, 90, 109 } },
        { L"Pulsar X2 CrazyLight 5th Anniversary Edition", { 41 } },
        { L"Pulsar X2 CrazyLight WildScape Desert Edition", { 42 } },
        { L"Pulsar X2 CrazyLight 2 Mini", { 139, 146 } },
        { L"Pulsar X2 CrazyLight 2 Medium", { 140, 147 } },
        { L"Pulsar X2H CrazyLight Mini", { 23, 24, 97, 117 } },
        { L"Pulsar X2H CrazyLight Medium", { 29, 76, 98, 119 } },
        { L"Pulsar X2N CrazyLight Mini", { 25, 26, 105 } },
        { L"Pulsar X2N CrazyLight Medium", { 77, 78, 106 } },
        { L"Pulsar X2F CrazyLight", { 126 } },
        { L"Pulsar X3 CrazyLight Mini", { 19, 20, 102 } },
        { L"Pulsar X3 CrazyLight Medium", { 72, 73, 103 } },
        { L"Pulsar X3 LHD CrazyLight Mini", { 21, 22 } },
        { L"Pulsar X3 LHD CrazyLight Medium", { 74, 75, 104 } },
        { L"Pulsar Xlite CrazyLight Mini", { 17, 18, 116 } },
        { L"Pulsar Xlite CrazyLight Medium", { 34, 71, 118 } },
        { L"Pulsar X2 Mini By You XS-1", { 28 } },
        { L"Pulsar X2H Medium By You XS-1", { 30 } },
        { L"Pulsar X2A Medium By You XS-1", { 31 } },
        { L"Pulsar X2A Mini By You XS-1", { 32 } },
        { L"Pulsar Xlite Mini By You XS-1", { 33 } },
        { L"Pulsar Xlite Large By You XS-1", { 35 } },
        { L"Pulsar Lab. X2F", { 36, 67 } },
        { L"Pulsar eS FS-1", { 91, 127, 128, 129 } },
        { L"Pulsar Feinmann F01", { 101 } },
        { L"Pulsar TenZ", { 7, 8, 37, 40 } },
        { L"Pulsar TenZ 2.0", { 107, 123 } },
        { L"Pulsar TenZ Signature Edition 2.0", { 110, 122 } },
        { L"Pulsar ZywOo The Chosen Mouse Gen.2", { 68, 69, 100 } },
        { L"Pulsar ZywOo The Chosen Mouse Gen.3", { 133, 134, 135, 136 } },
        { L"Pulsar JV-X", { 38 } },
        { L"Pulsar Susanto-X", { 39 } },
        { L"Pulsar Susanto-X 2.0", { 112, 120, 124, 125 } },
        { L"Pulsar BUZZ-X", { 92 } },
        { L"Pulsar STA-X", { 93 } },
        { L"Pulsar CARPE-X", { 94 } },
        { L"Pulsar Jinggg-X", { 99 } },
        { L"Pulsar X VSPO!",
          { 11, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66 } },
    };
    if (cid != 87 || mid == 0) return nullptr;
    for (const Model& m : kModels)
        for (unsigned char id : m.mids)
            if (id == mid) return m.name;
    return nullptr;
}

// The last answer is kept so the name does not fall back to the dongle's while the mouse sleeps. A
// dongle whose awake mouse ignores the request is not asked again: every miss costs the full reply timeout.
std::wstring PulsarModel(HidDev& d, USHORT pid, bool awake) {
    static std::map<USHORT, std::wstring> known;
    static std::set<USHORT> silent;
    std::vector<BYTE> r;
    if (awake && !silent.count(pid)) {
        if (!Query(d, 0x10, r)) {
            silent.insert(pid);
        } else if (r[2] == 0 && r[5] >= 2) {
            const wchar_t* model = PulsarModelName(r[6], r[7]);
            known[pid] = model ? model : L"";
        }
    }
    return known[pid];
}

// A mouse moved between dongle and cable answers under two ids with different names (SCYROX 8K
// dongle, SCYROX V6 cable). While a Kysona device is live, the ids that went silent or answered
// "not connected" are reported as off, so the tray hides them instead of holding them dimmed as
// asleep. shortcut: also hides a second, sleeping Kysona mouse.
using KysonaEntries = std::map<std::wstring, DeviceStatus>;

// live: added this poll. off: answered "not connected" this poll. lastLive: live last poll, updated here.
void HideSilentKysona(const KysonaEntries& live, KysonaEntries off, KysonaEntries& lastLive,
                      std::vector<DeviceStatus>& out) {
    if (live.empty()) return;  // nothing live: keep holding the last values (the mouse sleeps)
    for (auto& [key, s] : lastLive)
        if (!live.count(key)) off.emplace(key, s);
    for (auto& [key, s] : off) {
        if (live.count(key)) continue;
        s.connected = false;
        s.percent = -1;
        s.charging = false;
        out.push_back(s);
    }
    lastLive = live;
}

}  // namespace

void PollKysona(PollContext& ctx) {
    std::vector<std::wstring> seenNames;
    KysonaEntries live, off;  // off: answered "not connected" this poll
    static KysonaEntries lastLive;
    for (USHORT vendor : { (USHORT)0x3554, (USHORT)0x373B, (USHORT)0x3770, (USHORT)0x33E4, (USHORT)0x3710, (USHORT)0x35BB, (USHORT)0x379A, (USHORT)0x3738 }) {
        for (auto [vid, pid] : ctx.Products(vendor)) {
            if (!IsKnown(vid, pid)) continue;
            // Kysona exposes a dedicated 17-byte collection; ATK / VXE receivers put report 08 in a
            // vendor collection that also carries larger reports. The checksummed reply filters out
            // anything that does not speak this protocol.
            auto colls = ctx.Find(vid, pid, [](const HidColl& c) {
                return (c.outLen() == 17 && c.inLen() == 17) || (c.page() >= 0xFF00 && c.outLen() >= 17 && c.inLen() >= 17);
            });
            std::stable_sort(colls.begin(), colls.end(), [](const HidColl* a, const HidColl* b) {
                return (a->page() == 0xFF02 && a->usage() == 0x0002) > (b->page() == 0xFF02 && b->usage() == 0x0002);
            });
            for (const HidColl* c : colls) {
                HidDev d;
                if (!d.Open(*c)) continue;
                std::vector<BYTE> r;
                DeviceStatus s;
                bool answered = false, battery = false;
                if (Query(d, 0x03, r)) {
                    answered = true;
                    s.connected = r[6] != 0;
                }
                if ((!answered || s.connected) && Query(d, 0x04, r)) {
                    answered = battery = true;
                    s.connected = true;
                    if (r[6] <= 100) s.percent = r[6];
                    s.charging = r[7] != 0;
                    s.millivolts = (r[8] << 8) | r[9];
                } else if (answered && s.connected) {
                    s.asleep = true;  // the receiver says online but the mouse did not answer: keep the last value
                }
                if (!answered) continue;
                auto [keyVid, keyPid] = KeyIds(vid, pid);
                s.key = L"kysona:" + Hex4(keyVid) + L":" + Hex4(keyPid);
                if (vid == 0x3710) s.name = PulsarModel(d, pid, battery);
                if (s.name.empty()) s.name = CleanName(HidProduct(*c), vid, pid);
                // Every IsKnown id is a mouse, even where the receiver also exposes a keyboard collection for
                // its control keys (BatteryHub issue #4283).
                s.kind = DeviceKind::Mouse;
                s.via = IsCable(vid, pid) ? L"USB cable" : L"2.4 GHz receiver";
                s.graceSec = 1800;
                // The dongle also says "not connected" while the mouse sleeps. Report nothing, so the
                // tray keeps the last value dimmed for graceSec instead of hiding the mouse.
                if (!s.connected) {
                    ctx.Claim(vid, pid);
                    off[s.key] = s;
                    break;  // the other collections of this receiver would say the same
                }
                // A mouse plugged in for charging can show up twice (cable + dongle); keep one.
                bool dup = false;
                for (auto& n : seenNames) dup |= n == s.name;
                if (dup) {
                    ctx.Claim(vid, pid);
                    for (auto& o : ctx.out)
                        if (o.name == s.name && s.charging) o.charging = true;
                } else {
                    seenNames.push_back(s.name);
                    ctx.Add(s, vid, pid);
                    live[s.key] = s;
                }
                break;
            }
        }
    }
    HideSilentKysona(live, off, lastLive, ctx.out);
}

}

void PollKysona(PollContext& ctx) { wb_driver_kysona::PollKysona(ctx); }

namespace wb_driver_lamzu {
// LAMZU wireless mice on their own vendor ids 373E and 37B0 (Maya X, Maya, Tachi, Inca, Paro, Thorn,
// Atlantis Mini/OG Champion, Orcus ...). The Atlantis on Compx 3554 uses the Kysona driver instead.
// Protocol from LAMZU's Aurora web driver (lamzu.net, "IsNewProtocol" models):
//   SET_FEATURE report 0, 64 bytes: [00][00][02][02][00][83][00 ...]
//   ~100 ms later GET_FEATURE report 0: [A1][..][..][02][..][83][charging][percent] after the report
//   id byte (the web driver accepts the reply with or without that byte, so we do too).
//   charging 1 = on the cable; percent 0 means the mouse is not linked to the dongle.
// Model ids from lamzu.net/Config/env-models.json. Several newer models share one dongle id, so those
// dongles get a generic name. Other brands use the same DriverCore vendor ids (Arbiter Studio on 373E),
// so only these product ids are queried.
namespace {

const wchar_t* ModelName(USHORT vid, USHORT pid) {
    struct M { USHORT vid; USHORT pids[3]; const wchar_t* name; };
    static const M kModels[] = {
        { 0x373E, { 0x001C, 0x001D, 0x001E }, L"LAMZU Maya X" },
        { 0x373E, { 0x0016, 0, 0 }, L"LAMZU Maya X V2" },
        { 0x37B0, { 0x001F, 0, 0 }, L"LAMZU Maya X V2" },
        { 0x37B0, { 0x0005, 0x000B, 0x000C }, L"LAMZU Tachi" },
        { 0x37B0, { 0x001C, 0x001E, 0 }, L"LAMZU Tachi Lite" },
        { 0x37B0, { 0x0009, 0x000F, 0x0010 }, L"LAMZU Inca" },
        { 0x37B0, { 0x0011, 0x0013, 0x0015 }, L"LAMZU Maya" },
        { 0x37B0, { 0x0007, 0x000D, 0x000E }, L"LAMZU Paro" },
        { 0x37B0, { 0x0017, 0x0019, 0x001B }, L"LAMZU Thorn" },
        { 0x37B0, { 0x0021, 0x0003, 0x0023 }, L"LAMZU Thorn V2" },
        { 0x37B0, { 0x0030, 0x0032, 0x0040 }, L"LAMZU Thorn V2" },
        { 0x37B0, { 0x0025, 0x0027, 0 }, L"LAMZU Atlantis OG Champion" },
        { 0x37B0, { 0x0028, 0x002B, 0x002A }, L"LAMZU Atlantis Mini" },
        { 0x37B0, { 0x003E, 0x003F, 0 }, L"LAMZU Atlantis Mini" },
        { 0x37B0, { 0x002C, 0x0052, 0 }, L"LAMZU Maya M" },
        { 0x37B0, { 0x003A, 0x003B, 0x0044 }, L"LAMZU Maya X" },
        { 0x37B0, { 0x003C, 0x0050, 0 }, L"LAMZU Maya" },
        { 0x37B0, { 0x0042, 0x0056, 0 }, L"LAMZU Orcus" },
        { 0x37B0, { 0x0046, 0x0054, 0 }, L"LAMZU Mini" },
    };
    for (const auto& m : kModels)
        if (m.vid == vid)
            for (USHORT p : m.pids)
                if (p && p == pid) return m.name;
    return nullptr;
}

// Wired product ids: the mouse itself on the USB cable.
bool IsCable(USHORT vid, USHORT pid) {
    if (vid == 0x373E) return pid == 0x001C;
    switch (pid) {
        case 0x0005: case 0x0007: case 0x0009: case 0x0011: case 0x0017: case 0x001C: case 0x001F: case 0x0021:
        case 0x0025: case 0x0028: case 0x002C: case 0x0030: case 0x0034: case 0x0038: case 0x003A: case 0x003C:
        case 0x003E: case 0x0040: case 0x0042: case 0x0044: case 0x0046: case 0x0050: case 0x0052: case 0x0056:
            return true;
        default:
            return false;
    }
}

}  // namespace

void PollLamzu(PollContext& ctx) {
    for (USHORT vendor : { (USHORT)0x373E, (USHORT)0x37B0 }) {
        for (auto [vid, pid] : ctx.Products(vendor)) {
            if (!ModelName(vid, pid) && !IsCable(vid, pid)) continue;
            for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) { return c.featLen() == 65; })) {
                HidDev d;
                if (!d.OpenFeatureOnly(*c)) continue;
                std::vector<BYTE> req(65, 0);  // [0] = report id 0
                req[3] = 0x02;
                req[4] = 0x02;
                req[6] = 0x83;
                if (!d.SetFeature(req)) continue;
                Sleep(100);
                std::vector<BYTE> r;
                if (!d.GetFeature(0x00, r) || r.size() < 10) continue;
                int chg, pct;
                if (r[1] == 0xA1 && r[4] == 0x02 && r[6] == 0x83) { chg = r[7]; pct = r[8]; }
                else if (r[0] == 0xA1 && r[3] == 0x02 && r[5] == 0x83) { chg = r[6]; pct = r[7]; }
                else continue;
                if (pct > 100) continue;
                DeviceStatus s;
                s.key = L"lamzu:" + Hex4(vid) + L":" + Hex4(pid);
                const wchar_t* name = ModelName(vid, pid);
                s.name = name ? name : L"LAMZU wireless mouse";
                s.kind = DeviceKind::Mouse;
                bool cable = IsCable(vid, pid);
                s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
                s.connected = pct > 0 || cable;  // 0 from a dongle = mouse off or out of range
                if (pct > 0) s.percent = pct;
                s.charging = chg == 1;
                ctx.Add(s, vid, pid);
                break;
            }
        }
    }
}

}

void PollLamzu(PollContext& ctx) { wb_driver_lamzu::PollLamzu(ctx); }

namespace wb_driver_lenovo_voip {
// Lenovo Wireless VoIP Headset on its USB receiver (17EF:A07D). Vendor collection FF07:0222 (interface 3),
// 61-byte reports:
//   request  feature report 24 01 (status)
//   reply    input report   27 01 <error> .. .. .. .. <level %>   error != 0: headset not connected
// No charging flag. Protocol from HeadsetControl (GPL-3.0, lib/devices/lenovo_wireless_voip.hpp).
// Untested here.
namespace {

constexpr USHORT kVid = 0x17EF, kReceiver = 0xA07D;

}  // namespace

void PollLenovoVoip(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kReceiver)) return;
    auto colls = ctx.Find(kVid, kReceiver, [](const HidColl& c) {
        return c.page() == 0xFF07 && c.usage() == 0x0222 && c.featLen() >= 2 && c.inLen() >= 8;
    });
    if (colls.empty()) return;
    DeviceStatus s;
    s.key = L"lenovo-voip:" + Hex4(kReceiver);
    s.name = L"Lenovo Wireless VoIP Headset";
    s.kind = DeviceKind::Headset;
    s.via = L"USB receiver";
    s.graceSec = 60;
    s.connected = false;
    for (const HidColl* c : colls) {
        HidDev d;
        if (!d.Open(*c)) continue;
        d.Flush();
        if (!d.SetFeature({ 0x24, 0x01 })) continue;
        std::vector<BYTE> r;
        ULONGLONG end = GetTickCount64() + 1000;
        for (;;) {
            int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
            if (left <= 0 || d.Read(r, left) < 0) break;
            if (r.size() >= 8 && r[0] == 0x27 && r[1] == 0x01) {
                if (!r[2] && r[7] <= 100) {
                    s.percent = r[7];
                    s.connected = true;
                }
                break;
            }
        }
        if (s.connected) break;
    }
    ctx.Add(s, kVid, kReceiver);
}

}

void PollLenovoVoip(PollContext& ctx) { wb_driver_lenovo_voip::PollLenovoVoip(ctx); }

namespace wb_driver_logitech {
// Logitech HID++ (VID 046D): Unifying / Bolt / Lightspeed / Nano receivers, wired or Bluetooth
// devices, and G headsets. Features are discovered through the root feature, so devices are
// supported without a per-model table.
//
// Message: [report][device index][feature index][function << 4 | sw id][params...]
//   report 0x10 = short (7 bytes), 0x11 = long (20 bytes)
//   HID++ 2.0 error: [.., 0xFF, feature, fn|sw, code]   HID++ 1.0 error: [.., 0x8F, sub id, address, code]
// Battery features: 0x1004 unified battery, 0x1000 battery level, 0x1001 battery voltage,
// 0x1F20 ADC measurement (headsets). HID++ 1.0 devices: registers 0x0D and 0x07.
// References: Logitech HID++ 2.0 specification drafts, github.com/pwr-Solaar/Solaar,
// github.com/Sapd/HeadsetControl (headset voltage calibration); PRO X Wireless: G HUB's power model
// for 046D:0ABA (pro_headset/pro_x_wireless_headset_battery.xml), checked against G HUB (BatteryHub #3434).

namespace {

// Products HID++ has read a battery from. They stay claimed when a later read fails (a sleepy Bluetooth keyboard can
// miss one), so that PollBluetooth doesn't list the same device a second time under its Windows container id.
std::set<USHORT> g_hidppSeen;

constexpr BYTE kSwId = 0x0B;  // our software id; replies to other apps (G HUB uses 0xD) carry theirs

// LIGHTSPEED dongles that speak only HID++ 2.0 and relay a single paired device: the dongle itself
// answers the ping on index 0xFF (it has no battery feature) and the mouse is on index 1.
// 046D:C54F = PRO X3 SUPERSTRIKE dongle (Solaar PR #3352, "PASSTHROUGH_DONGLE_IDS").
bool IsPassthroughDongle(USHORT pid) { return pid == 0xC54F; }

// The X3 SUPERSTRIKE, G305 X and Alto Keys have the same FF43:0301 / 0302 collections on their cable, and are
// addressed like any other cabled device. Untested.
bool HasPassthroughCollections(USHORT pid) {
    return IsPassthroughDongle(pid) || pid == 0xC0A9 || pid == 0xC0A4 || pid == 0xC36D;
}

class Hidpp {
public:
    bool Open(const HidColl* shortC, const HidColl* longC) {
        if (shortC) hasShort_ = s_.Open(*shortC);
        if (longC) hasLong_ = l_.Open(*longC);
        return hasShort_ || hasLong_;
    }
    bool hasLong() const { return hasLong_; }

    // Sends a request and waits for its reply. Returns 1 = reply (params in `p`), 0 = error reply
    // (code in `err`), -1 = no answer. `timedOut` is set when the request was sent and nothing came in time.
    int Request(BYTE idx, BYTE b2, BYTE b3, std::initializer_list<BYTE> params, std::vector<BYTE>& p, BYTE& err,
                bool forceShort = false, int timeoutMs = 500, bool* timedOut = nullptr) {
        bool useLong = hasLong_ && !forceShort;
        if (!useLong && !hasShort_) return -1;
        std::vector<BYTE> msg(useLong ? 20 : 7, 0);
        msg[0] = useLong ? 0x11 : 0x10;
        msg[1] = idx;
        msg[2] = b2;
        msg[3] = b3;
        size_t i = 4;
        for (BYTE v : params) if (i < msg.size()) msg[i++] = v;
        l_.Flush();
        s_.Flush();
        if (!(useLong ? l_ : s_).Write(msg)) return -1;

        ULONGLONG end = GetTickCount64() + timeoutMs;
        std::vector<BYTE> r;
        while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
            for (HidDev* d : { &l_, &s_ }) {
                while (d->ok() && (LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
                    int n = d->Read(r, 15);
                    if (n == HidDev::kReadError) return -1;  // the device is gone
                    if (n < 7) break;
                    if ((r[0] != 0x10 && r[0] != 0x11) || r[1] != idx) continue;
                    if (r[2] == b2 && r[3] == b3) {
                        p.assign(r.begin() + 4, r.end());
                        return 1;
                    }
                    if ((r[2] == 0xFF || r[2] == 0x8F) && r[3] == b2 && r[4] == b3) {
                        err = r[5];
                        return 0;
                    }
                }
            }
        }
        if (timedOut) *timedOut = true;
        return -1;
    }

    // HID++ 2.0 call: feature index + function number.
    int Call(BYTE idx, BYTE feature, BYTE fn, std::initializer_list<BYTE> params, std::vector<BYTE>& p) {
        BYTE err = 0;
        return Request(idx, feature, (BYTE)((fn << 4) | kSwId), params, p, err) == 1 ? 1 : 0;
    }

    BYTE FeatureIndex(BYTE idx, USHORT featureId) {
        std::vector<BYTE> p;
        if (Call(idx, 0x00, 0, { (BYTE)(featureId >> 8), (BYTE)featureId }, p) && !p.empty()) return p[0];
        return 0;
    }

private:
    HidDev s_, l_;
    bool hasShort_ = false, hasLong_ = false;
};

// Voltage -> % for a typical Li-ion cell (mice/keyboards).
int LiIonPercent(int mv) {
    static const int v[] = { 4186, 4067, 3989, 3922, 3859, 3811, 3778, 3751, 3717, 3671, 3646, 3579, 3500 };
    static const int p[] = { 100, 90, 80, 70, 60, 50, 40, 30, 20, 10, 5, 2, 0 };
    return Interpolate(mv, v, p, 13);
}

// Voltage -> % for G headsets (HeadsetControl and G HUB power models).
int HeadsetPercent(USHORT pid, int mv) {
    static const int g533v[] = { 4200, 3850, 3790, 3750, 3680, 3330 }, g533p[] = { 100, 50, 30, 20, 5, 0 };
    static const int g535v[] = { 4175, 3817, 3766, 3730, 3664, 3310 }, g535p[] = { 100, 50, 30, 20, 5, 0 };
    static const int g633v[] = { 4100, 3950, 3850, 3750, 3650, 3500, 3300, 3150 }, g633p[] = { 100, 80, 60, 40, 20, 10, 5, 0 };
    // G733 046D:0AB5: sample G HUB's g733_0ab5/battery_0ab5.xml discharge curve
    // at 5% intervals of remaining energy (the model records discharged mWh).
    static const int g733v[] = { 4175, 4127, 4086, 4054, 4001, 3968, 3944, 3914, 3875, 3840, 3818,
                                 3800, 3783, 3771, 3759, 3744, 3725, 3695, 3675, 3630, 3341 };
    static const int g733p[] = { 100, 95, 90, 85, 80, 75, 70, 65, 60, 55, 50, 45, 40, 35, 30, 25, 20, 15, 10, 5, 0 };
    static const int gprov[] = { 4150, 3830, 3780, 3740, 3670, 3320 }, gprop[] = { 100, 50, 30, 20, 5, 0 };
    static const int proxv[] = { 4102, 4046, 3993, 3950, 3915, 3877, 3838, 3809, 3789, 3772, 3758, 3747, 3736, 3722, 3707, 3687, 3661, 3644, 3548, 3426, 3293 }, proxp[] = { 100, 95, 90, 85, 80, 75, 70, 65, 60, 55, 50, 45, 40, 35, 30, 25, 20, 15, 10, 5, 0 };
    static const int defv[] = { 4100, 3850, 3780, 3730, 3650, 3300 }, defp[] = { 100, 50, 30, 20, 5, 0 };
    switch (pid) {
        case 0x0A66: return Interpolate(mv, g533v, g533p, 6);
        case 0x0AC4: return Interpolate(mv, g535v, g535p, 6);
        case 0x0A5C: case 0x0A89: case 0x0A5B: case 0x0A87: case 0x0AFE: return Interpolate(mv, g633v, g633p, 8);
        case 0x0AB5: return Interpolate(mv, g733v, g733p, 21);
        case 0x0AAA: case 0x0ABA: return Interpolate(mv, proxv, proxp, 21);
        case 0x0AA7: case 0x0AFB: return Interpolate(mv, gprov, gprop, 6);
        default: return Interpolate(mv, defv, defp, 6);
    }
}

DeviceKind KindFromType(BYTE t) {
    switch (t) {
        case 0x00: case 0x02: return DeviceKind::Keyboard;
        case 0x03: case 0x04: case 0x05: return DeviceKind::Mouse;
        case 0x08: return DeviceKind::Headset;
        case 0x0B: case 0x0C: return DeviceKind::Gamepad;
        default: return DeviceKind::Other;
    }
}

// Fills battery fields from whichever battery feature the device has. Returns false if none.
bool ReadBattery20(Hidpp& h, BYTE idx, USHORT pid, DeviceStatus& s) {
    std::vector<BYTE> p;
    if (BYTE f = h.FeatureIndex(idx, 0x1004)) {  // UNIFIED_BATTERY: get_status (fn 1)
        if (h.Call(idx, f, 1, {}, p) && p.size() >= 3) {
            int soc = p[0], level = p[1], st = p[2];
            if (soc > 0 && soc <= 100) {
                s.percent = soc;
            } else if (level) {
                s.percent = (level & 8) ? 100 : (level & 4) ? 60 : (level & 2) ? 20 : 5;
                s.levelText = (level & 8) ? L"Full" : (level & 4) ? L"Good" : (level & 2) ? L"Low" : L"Critical";
            }
            s.charging = st == 1 || st == 2 || st == 3;
            return true;
        }
    }
    if (BYTE f = h.FeatureIndex(idx, 0x1000)) {  // BATTERY_STATUS: GetBatteryLevelStatus (fn 0)
        if (h.Call(idx, f, 0, {}, p) && p.size() >= 3) {
            int st = p[2];
            s.charging = st >= 1 && st <= 4;
            s.percent = p[0] <= 100 ? p[0] : -1;
            if (s.percent == 0 && st == 3) s.percent = 100;
            return true;
        }
    }
    if (BYTE f = h.FeatureIndex(idx, 0x1001)) {  // BATTERY_VOLTAGE: GetBatteryInfo (fn 0)
        if (h.Call(idx, f, 0, {}, p) && p.size() >= 3) {
            s.millivolts = (p[0] << 8) | p[1];
            s.charging = (p[2] & 0x80) != 0;
            if (s.millivolts) s.percent = LiIonPercent(s.millivolts);
            return true;
        }
    }
    if (BYTE f = h.FeatureIndex(idx, 0x1F20)) {  // ADC_MEASUREMENT (headsets)
        if (h.Call(idx, f, 0, {}, p) && p.size() >= 3) {
            s.millivolts = (p[0] << 8) | p[1];
            s.charging = p[2] == 0x03;
            if (s.millivolts) s.percent = HeadsetPercent(pid, s.millivolts);
            return true;
        }
    }
    return false;
}

void ReadNameAndType20(Hidpp& h, BYTE idx, DeviceStatus& s) {
    BYTE f = h.FeatureIndex(idx, 0x0005);  // DEVICE_NAME
    if (!f) return;
    std::vector<BYTE> p;
    if (h.Call(idx, f, 0, {}, p) && !p.empty()) {
        int len = p[0];
        std::string name;
        while ((int)name.size() < len) {
            if (!h.Call(idx, f, 1, { (BYTE)name.size() }, p) || p.empty()) break;
            size_t before = name.size();
            for (BYTE ch : p) {
                if ((int)name.size() >= len || !ch) break;
                name += (char)ch;
            }
            if (name.size() == before) break;
        }
        if (!name.empty()) {
            std::wstring w(name.begin(), name.end());
            s.name = (w.rfind(L"Logitech", 0) == 0 || w.rfind(L"G ", 0) == 0 || w.rfind(L"MX", 0) == 0) ? w : L"Logitech " + w;
        }
    }
    if (h.Call(idx, f, 2, {}, p) && !p.empty()) s.kind = KindFromType(p[0]);
}

// DEVICE_INFORMATION (0x0003) getDeviceInfo: [entity count][unit id x4][transport x2][model id x6]...
// The unit id identifies the physical device, so a mouse keeps one entry whether it is reached
// through its receiver or directly over its charging cable (where it shows up under another
// product id and device index). Returns an empty string if the device does not report one.
std::wstring ReadUnitId20(Hidpp& h, BYTE idx) {
    BYTE f = h.FeatureIndex(idx, 0x0003);
    if (!f) return L"";
    std::vector<BYTE> p;
    if (!h.Call(idx, f, 0, {}, p) || p.size() < 5) return L"";
    if (!p[1] && !p[2] && !p[3] && !p[4]) return L"";
    return Hex4((USHORT)((p[1] << 8) | p[2])) + Hex4((USHORT)((p[3] << 8) | p[4]));
}

// HID++ 1.0 devices: register 0x0D (battery %) or 0x07 (battery level 1..7).
bool ReadBattery10(Hidpp& h, BYTE idx, DeviceStatus& s) {
    std::vector<BYTE> p;
    BYTE err;
    if (h.Request(idx, 0x81, 0x0D, {}, p, err, true) == 1 && p.size() >= 3 && p[0] && p[0] <= 100) {
        s.percent = p[0];
        s.charging = p[2] >= 0x21 && p[2] <= 0x26;
        return true;
    }
    if (h.Request(idx, 0x81, 0x07, {}, p, err, true) == 1 && p.size() >= 2 && p[0]) {
        static const int pct[] = { 0, 5, 10, 20, 35, 50, 75, 100 };
        s.percent = pct[p[0] > 7 ? 7 : p[0]];
        s.levelText = p[0] >= 7 ? L"Full" : p[0] >= 5 ? L"Good" : p[0] >= 3 ? L"Low" : L"Critical";
        s.charging = p[1] >= 0x21 && p[1] <= 0x26;
        return true;
    }
    return false;
}

// Identifies the physical device a HID collection belongs to, so two receivers with the same
// product id (e.g. two LIGHTSPEED C547 dongles) are polled separately. A collection path looks like
//   \\?\hid#vid_046d&pid_c547&mi_02&col01#8&2a2b3c4d&0&0000#{guid}
// and the collections of one interface differ only in "&colNN" and the last "&NNNN" of the
// instance part. Returns an empty string for a path of another shape (all such paths then share
// one group).
std::wstring PhysicalKey(const HidColl& c) {
    std::wstring p = c.path;
    for (auto& ch : p) ch = towlower(ch);
    size_t a = p.find(L'#');
    size_t b = a == std::wstring::npos ? a : p.find(L'#', a + 1);
    size_t e = b == std::wstring::npos ? b : p.find(L'#', b + 1);
    if (e == std::wstring::npos) return L"";
    std::wstring hw = p.substr(a + 1, b - a - 1), inst = p.substr(b + 1, e - b - 1);
    size_t col = hw.find(L"&col");
    if (col != std::wstring::npos) hw.erase(col, 6);
    size_t amp = inst.rfind(L'&');
    if (amp != std::wstring::npos) inst.erase(amp);
    return hw + L"#" + inst;
}

// Polls one physical device (receiver, cable or Bluetooth link) given its HID++ collections.
// `suffix` keeps the fallback keys of identical receivers apart. Returns true if it reported a device.
bool PollLogitechDevice(PollContext& ctx, USHORT pid, const std::vector<const HidColl*>& shorts,
                        const std::vector<const HidColl*>& longs, const std::wstring& suffix) {
    if (shorts.empty() && longs.empty()) return false;
    Hidpp h;
    if (!h.Open(shorts.empty() ? nullptr : shorts[0], longs.empty() ? nullptr : longs[0])) return false;

    std::wstring product = HidProduct(longs.empty() ? *shorts[0] : *longs[0]);
    bool isReceiver = product.find(L"Receiver") != std::wstring::npos || product.find(L"USB Receiver") != std::wstring::npos;

    // A device answering a HID++ 2.0 ping at index 0xFF is connected directly (USB cable,
    // Bluetooth, or a receiver-less headset); otherwise it is a receiver with paired devices.
    std::vector<BYTE> p;
    BYTE err = 0;
    std::vector<BYTE> indices;
    // A Bluetooth HID path (HOGP service 1812, classic HID 1124) is always a direct link. A sleepy
    // Bluetooth mouse can miss the 400 ms ping; probing it as a receiver then answers on every
    // index and lists the same mouse six times.
    std::wstring path = (longs.empty() ? shorts[0] : longs[0])->path;
    for (auto& ch : path) ch = towlower(ch);
    bool bluetooth = path.find(L"{00001812-") != std::wstring::npos || path.find(L"{00001124-") != std::wstring::npos;
    const bool passthrough = IsPassthroughDongle(pid);
    if (passthrough)
        indices = { 1 };
    else if (bluetooth ||
             (!isReceiver && h.Request(0xFF, 0x00, 0x10 | kSwId, { 0, 0, 0x5A }, p, err, false, 400) == 1 && p.size() >= 3 && p[0] >= 2))
        indices = { 0xFF };
    else
        indices = { 1, 2, 3, 4, 5, 6 };

    bool any = false;
    // Keyboards on a C534 receiver can take over a second to wake (BatteryHub issue #4116). One extra ping per
    // receiver and poll bounds the added delay.
    bool wakeRetry = pid == 0xC534;
    for (BYTE idx : indices) {
        DeviceStatus s;
        s.key = L"logi:" + Hex4(pid) + suffix + L":" + std::to_wstring(idx);
        s.name = (idx == 0xFF && !product.empty()) ? product : L"Logitech wireless device";
        s.via = idx == 0xFF ? L"USB / Bluetooth" : L"Logitech receiver";
        s.graceSec = idx == 0xFF ? 0 : 1800;  // receiver devices drop off the link while sleeping
        s.kind = passthrough ? DeviceKind::Mouse : GuessKind(s.name);

        // Logi Bolt (BLE-based) keyboards/mice can take ~600-800 ms to wake from BLE peripheral
        // latency on the initial ping when idle, whereas empty or offline receiver slots immediately
        // return a 0x8F error from the receiver in ~20 ms.
        int pingTimeoutMs = (idx == 0xFF) ? 400 : 1000;
        bool timedOut = false;
        int r = h.Request(idx, 0x00, 0x10 | kSwId, { 0, 0, 0x5A }, p, err, false, pingTimeoutMs, &timedOut);
        if (wakeRetry && idx != 0xFF && timedOut) {
            wakeRetry = false;
            r = h.Request(idx, 0x00, 0x10 | kSwId, { 0, 0, 0x5A }, p, err, false, pingTimeoutMs);
        }
        bool found = false;
        if (r == 1 && p.size() >= 3 && p[0] >= 2) {
            ReadNameAndType20(h, idx, s);
            found = ReadBattery20(h, idx, pid, s);
            std::wstring unit = found ? ReadUnitId20(h, idx) : L"";
            if (!unit.empty()) {
                s.key = L"logi:unit:" + unit;
                // Unplugging the cable hands a receiver device back to its receiver; keep the
                // entry for a minute so it does not blink out while the link comes back. Over Bluetooth a
                // sleeping device misses reads for minutes, as on a receiver.
                if (idx == 0xFF) s.graceSec = bluetooth ? 1800 : 60;
            }
            if (found && s.kind == DeviceKind::Other && longs.size() && longs[0]->page() == 0xFF43) s.kind = DeviceKind::Headset;
        } else if (r == 0 && err == 0x01) {  // "invalid sub id": a HID++ 1.0 device
            found = ReadBattery10(h, idx, s);
        }
        if (found) {
            if (s.kind == DeviceKind::Other) s.kind = GuessKind(s.name);
            ctx.out.push_back(s);
            any = true;
        }
    }
    return any;
}

}  // namespace

void PollLogitech(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(0x046D)) {
        const bool passthrough = HasPassthroughCollections(pid);
        // The SUPERSTRIKE receiver exposes HID++ on FF43:0301 (short) and FF43:0302 (long).
        auto allShorts = ctx.Find(vid, pid, [passthrough](const HidColl& c) {
            return c.outLen() == 7 &&
                   ((c.page() == 0xFF00 && c.usage() == 0x0001) ||
                    (passthrough && c.page() == 0xFF43 && c.usage() == 0x0301));
        });
        auto allLongs = ctx.Find(vid, pid, [passthrough](const HidColl& c) {
            return c.outLen() == 20 &&
                   ((c.page() == 0xFF00 && c.usage() == 0x0002) ||
                    (c.page() == 0xFF43 && (c.usage() == 0x0202 || (passthrough && c.usage() == 0x0302))));
        });

        // One group per physical device: its short and long HID++ collections.
        std::vector<std::wstring> groups;
        for (const auto* list : { &allShorts, &allLongs })
            for (const HidColl* c : *list) {
                std::wstring k = PhysicalKey(*c);
                if (std::find(groups.begin(), groups.end(), k) == groups.end()) groups.push_back(k);
            }

        bool any = false;
        for (size_t g = 0; g < groups.size(); ++g) {
            std::vector<const HidColl*> shorts, longs;
            for (const HidColl* c : allShorts) if (PhysicalKey(*c) == groups[g]) shorts.push_back(c);
            for (const HidColl* c : allLongs) if (PhysicalKey(*c) == groups[g]) longs.push_back(c);
            // The first device keeps the plain key; a second identical receiver gets "#2", ...
            std::wstring suffix = g ? L"#" + std::to_wstring(g + 1) : L"";
            if (PollLogitechDevice(ctx, pid, shorts, longs, suffix)) any = true;
        }
        if (any) g_hidppSeen.insert(pid);
        if (g_hidppSeen.count(pid)) ctx.Claim(vid, pid);
    }
}

}

void PollLogitech(PollContext& ctx) { wb_driver_logitech::PollLogitech(ctx); }


namespace wb_driver_logitech_centurion {
// Logitech G PRO X 2 LIGHTSPEED (046D:0AF7), G PRO X 3 LIGHTSPEED (046D:0B45), G522 LIGHTSPEED
// (046D:0B18), G325 LIGHTSPEED (046D:0B21) and ASTRO A20 X (046D:0B35) headsets over their 2.4 GHz
// receivers.
//
// Not HID++ on FF43: Logitech's "Centurion" transport on the vendor collection FFA0:0001, 64-byte
// output / input report 51 (PRO X 3, G522, G325 and A20 X: prefix 50 23). Protocol as documented by
// HeadsetControl (GPL-3.0, lib/devices/logitech_gpro_x2_lightspeed.hpp, logitech_gpro_x3_lightspeed.hpp,
// logitech_g522_lightspeed.hpp, logitech_astro_a20x.hpp and protocols/logitech_centurion_protocol.hpp),
// Solaar (its PRO X 2 device dump), HaloBattery (MIT, providers/logitech_centurion.py, confirmed on
// hardware in its issue #103).
//
//   frame   <prefix> LL 00 <payload>                 LL = payload length + 1
//   direct  payload <feature index> <function | 01> <params>; the reply echoes the index, data at 2
//   bridge  payload <bridge> 11 <size hi> <size lo> 00 <headset feature index> <function | 01> <params>
//           the receiver acknowledges (<bridge> 11), the headset answers
//           <bridge> 10 .. .. 00 <index> <function> <data>   (<index> FF = rejected)
//   event   <bridge> 00 00 00                        headset disconnected
//
// Root (index 0) function 0 with feature 0003 gives the receiver's bridge index; through the bridge,
// Root function 0 with 0104 gives the headset's battery feature index; its function 0 answers
// [level %] [..] [state], state 1 / 2 = charging, 3 = charged. PRO X 2 firmware without 0104 gets
// HeadsetControl's fixed request 51 08 00 03 1A 00 03 00 04 0A instead (never sent to the other models).
// On the G325 function 0 reports 10% steps, and function 1 returns the cell voltage: [mV hi] [mV lo] ..
// (read on hardware: 0E 5A = 3674 mV at 10%). The level is taken from the voltage while discharging only,
// because the terminal voltage rises with the charge current.
// Only these reads are sent; no setting is changed. Untested here.
namespace {

constexpr USHORT kVid = 0x046D;
constexpr int kWaitMs = 1500;

struct Model {
    USHORT pid;
    std::vector<BYTE> prefix;
    const wchar_t* name;
    bool legacy;               // the PRO X 2's fixed battery request as a fallback
    bool readVoltage = false;  // take the level from the voltage while discharging
};

const Model kModels[] = {
    { 0x0AF7, { 0x51 }, L"Logitech G PRO X 2 LIGHTSPEED", true },
    { 0x0B45, { 0x50, 0x23 }, L"Logitech G PRO X 3 LIGHTSPEED", false },
    { 0x0B18, { 0x50, 0x23 }, L"Logitech G522 LIGHTSPEED", false },
    { 0x0B21, { 0x50, 0x23 }, L"Logitech G325 LIGHTSPEED", false, true },
    { 0x0B35, { 0x50, 0x23 }, L"Logitech ASTRO A20 X", false },
};

// Voltage -> % for a single Li-ion cell (the discharge table of the Logitech HID++ driver).
int LiIonPercent(int mv) {
    static const int v[] = { 4186, 4067, 3989, 3922, 3859, 3811, 3778, 3751, 3717, 3671, 3646, 3579, 3500 };
    static const int p[] = { 100, 90, 80, 70, 60, 50, 40, 30, 20, 10, 5, 2, 0 };
    return Interpolate(mv, v, p, (int)std::size(v));
}

std::vector<BYTE> Frame(const std::vector<BYTE>& pre, const std::vector<BYTE>& payload) {
    std::vector<BYTE> f(64, 0);
    size_t h = pre.size();
    std::copy(pre.begin(), pre.end(), f.begin());
    f[h] = (BYTE)(payload.size() + 1);
    size_t n = std::min(payload.size(), 62 - h);
    std::copy(payload.begin(), payload.begin() + n, f.begin() + h + 2);
    return f;
}

// The payload of a received frame, or false.
bool Payload(const std::vector<BYTE>& pre, const std::vector<BYTE>& r, std::vector<BYTE>& p) {
    size_t h = pre.size();
    if (r.size() < h + 3 || !std::equal(pre.begin(), pre.end(), r.begin())) return false;
    size_t len = r[h];
    if (len <= 1 || len + h >= r.size()) return false;
    p.assign(r.begin() + h + 2, r.begin() + h + 1 + len);
    return true;
}

enum class Err { None, Offline, NotSupported, Failed };

Err AskDirect(HidDev& d, const std::vector<BYTE>& pre, BYTE index, std::vector<BYTE> params, std::vector<BYTE>& data) {
    std::vector<BYTE> p = { index, 0x01 };
    p.insert(p.end(), params.begin(), params.end());
    bool ok = AskHid(d, Frame(pre, p), kWaitMs, [&](const std::vector<BYTE>& r) {
        std::vector<BYTE> pl;
        if (!Payload(pre, r, pl) || pl.size() < 2 || pl[0] != index) return false;
        data.assign(pl.begin() + 2, pl.end());
        return true;
    });
    return ok ? Err::None : Err::Failed;
}

Err AskBridged(HidDev& d, const std::vector<BYTE>& pre, BYTE bridge, BYTE index, BYTE function, std::vector<BYTE> params,
               std::vector<BYTE>& data) {
    size_t size = 3 + params.size();
    std::vector<BYTE> p = { bridge, 0x11, (BYTE)((size >> 8) & 0x0F), (BYTE)size, 0x00, index,
                            (BYTE)((function << 4) | 0x01) };
    p.insert(p.end(), params.begin(), params.end());
    bool acked = false;
    Err result = Err::Failed;
    AskHid(d, Frame(pre, p), kWaitMs, [&](const std::vector<BYTE>& r) {
        std::vector<BYTE> pl;
        if (!Payload(pre, r, pl)) return false;
        if (pl.size() >= 4 && pl[0] == 0xFF && pl[1] == bridge && pl[2] == 0x11) { result = Err::Offline; return true; }
        if (pl.size() < 2 || pl[0] != bridge) return false;
        if (pl[1] == 0x00) {
            if (pl.size() >= 4 && pl[3] == 0x00) { result = Err::Offline; return true; }
            return false;
        }
        if ((pl[1] >> 4) != 0x1) return false;
        if ((pl[1] & 0x0F) == 0x01) { acked = true; return false; }
        if ((pl[1] & 0x0F) != 0x00 || pl.size() < 7 || pl[4] != 0x00) return false;
        if (pl[5] == index) {
            data.assign(pl.begin() + 7, pl.end());
            result = Err::None;
            return true;
        }
        if (pl[5] == 0xFF && pl[6] == index) { result = Err::Offline; return true; }
        return false;
    });
    // Acknowledged by the receiver but never answered by the headset: off or out of range.
    if (result == Err::Failed && acked) result = Err::Offline;
    return result;
}

Err AskLegacy(HidDev& d, int& level, bool& charging) {
    int skips = 0;
    Err result = Err::Failed;
    AskHid(d, { 0x51, 0x08, 0x00, 0x03, 0x1A, 0x00, 0x03, 0x00, 0x04, 0x0A }, kWaitMs, [&](const std::vector<BYTE>& r) {
        if (r.size() < 2 || r[0] != 0x51) return false;
        if (r[1] == 0x05 && r.size() >= 7 && r[6] == 0x00) { result = Err::Offline; return true; }
        if (r[1] == 0x03 || r[1] == 0x05) return ++skips >= 4;
        if (r[1] == 0x0B && r.size() >= 13 && r[8] == 0x04 && r[10] <= 100) {
            level = r[10];
            charging = r[12] == 0x02;
            result = Err::None;
            return true;
        }
        return false;
    });
    return result;
}

// Bridge and battery feature index per collection path, kept while they keep working (0 = look it up).
std::map<std::wstring, std::pair<BYTE, BYTE>> g_indexes;

Err Read(const HidColl& c, const Model& m, DeviceStatus& s) {
    HidDev d;
    if (!d.Open(c)) return Err::Failed;
    auto& idx = g_indexes[c.path];
    std::vector<BYTE> data;
    if (!idx.first) {
        if (AskDirect(d, m.prefix, 0x00, { 0x00, 0x03 }, data) != Err::None || data.empty() || !data[0]) return Err::Failed;
        idx.first = data[0];
    }
    if (!idx.second) {
        Err e = AskBridged(d, m.prefix, idx.first, 0x00, 0, { 0x01, 0x04 }, data);
        if (e == Err::None) e = (!data.empty() && data[0]) ? Err::None : Err::NotSupported;
        if (e == Err::NotSupported && m.legacy) {
            int level = -1;
            bool charging = false;
            e = AskLegacy(d, level, charging);
            if (e == Err::None) { s.percent = level; s.charging = charging; }
            return e;
        }
        if (e != Err::None) return e;
        idx.second = data[0];
    }
    Err e = AskBridged(d, m.prefix, idx.first, idx.second, 0, {}, data);
    if (e != Err::None) {
        idx.second = 0;  // look the feature up again next time
        return e;
    }
    if (data.empty() || data[0] > 100) return Err::Failed;
    BYTE state = data.size() > 2 ? data[2] : 0;
    s.percent = data[0];
    s.charging = state == 1 || state == 2;
    if (m.readVoltage && AskBridged(d, m.prefix, idx.first, idx.second, 1, {}, data) == Err::None && data.size() >= 2) {
        const int mv = (data[0] << 8) | data[1];
        if (mv >= 2500 && mv <= 4500) {
            s.millivolts = mv;
            if (!s.charging && state != 3) s.percent = LiIonPercent(mv);
        }
    }
    return Err::None;
}

}  // namespace

void PollLogitechCenturion(PollContext& ctx) {
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(kVid, m.pid)) continue;
        auto colls = ctx.Find(kVid, m.pid, [](const HidColl& c) {
            return c.page() == 0xFFA0 && c.usage() == 0x0001 && c.inLen() >= 64 && c.outLen() >= 64;
        });
        if (colls.empty()) continue;
        DeviceStatus s;
        s.key = L"logi-centurion:" + Hex4(m.pid);
        s.name = m.name;
        s.kind = DeviceKind::Headset;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 60;
        bool read = false;
        for (const HidColl* c : colls)
            if (Read(*c, m, s) == Err::None) { read = true; break; }
        if (!read) { s.connected = false; s.percent = -1; }
        ctx.Add(s, kVid, m.pid);
    }
}

// Logitech G321 LIGHTSPEED headset (046D:0B39) over its 2.4 GHz receiver. The receiver has no HID++
// collections; the battery is asked on the vendor collection FF00:0212 of interface 3 (numbered reports,
// 67-byte feature / 61-byte input), which relays the request to the headset:
//   request  feature report 24 2B 00 ..
//   reply    input report   27 2B 00 0B <peer address x6> <version x4> <percent 0..100>
// No reply: headset off or out of range. The reply has no charging flag. Protocol from G321 Studio
// (MIT, github.com/gleyssonsc/g321-studio, LightspeedConnection.cs); tested on hardware
// (on battery, charging, off).
void PollLogitechG321(PollContext& ctx) {
    constexpr USHORT kPid = 0x0B39;
    if (ctx.IsClaimed(kVid, kPid)) return;
    auto colls = ctx.Find(kVid, kPid, [](const HidColl& c) {
        return c.iface == 3 && c.page() == 0xFF00 && c.usage() == 0x0212 && c.featLen() >= 3 && c.inLen() > 14;
    });
    if (colls.empty()) return;
    DeviceStatus s;
    s.key = L"logi-g321:" + Hex4(kPid);
    s.name = L"Logitech G321 LIGHTSPEED";
    s.kind = DeviceKind::Headset;
    s.via = L"2.4 GHz receiver";
    s.graceSec = 60;
    s.connected = false;
    for (const HidColl* c : colls) {
        HidDev d;
        if (!d.Open(*c)) continue;
        d.Flush();
        if (!d.SetFeature({ 0x24, 0x2B, 0x00 })) continue;
        std::vector<BYTE> r;
        ULONGLONG end = GetTickCount64() + 800;
        for (;;) {
            int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
            if (left <= 0 || d.Read(r, left) < 0) break;
            if (r.size() > 14 && r[0] == 0x27 && r[1] == 0x2B && r[2] == 0x00 && r[3] == 0x0B && r[14] <= 100) {
                s.percent = r[14];
                s.connected = true;
                break;
            }
        }
        if (s.connected) break;
    }
    ctx.Add(s, kVid, kPid);
}

}

void PollLogitechCenturion(PollContext& ctx) { wb_driver_logitech_centurion::PollLogitechCenturion(ctx); }
void PollLogitechG321(PollContext& ctx) { wb_driver_logitech_centurion::PollLogitechG321(ctx); }
namespace wb_driver_logitech_g435 {
// Logitech G435 headset on its newer LIGHTSPEED dongle (046D:0ADF). Not HID++: the vendor collection
// FF00:0001 (unnumbered 64-byte reports) carries frames <cmd> <body length> <CRC lo> <CRC hi> <body...>,
// zero-padded, with a CRC-16/XMODEM over the whole frame (CRC field zeroed). A read session:
//   84 01, 85 01, 80 <OTA IOCTL_READ_MAX_LEN>          open, as captured
//   80 50 41 <category> <seq> <length field> <command>  "PA" command for the radio SoC, and its reply:
//     GET_CONNECT_STATUS  0E E6         E6 <status>, bit 3 = the headset is linked
//     REMOTE_GET_MODE     0E E0         E0 <mode>
//     REMOTE_SET_MODE     0E E1 <mode>  status only
//     GET_BATTERY         06 00 31      06 <seq | 80> 00 <mV lo> <mV hi>
//   85 02                                               close
// Input reports are <length> <frames>, followed by leftovers of earlier reports. A frame is 50 49 <type> <seq>
// <timestamp, 4 bytes> <reply length, 2 bytes little-endian> <reply>.
// GET_BATTERY reaches the headset only in remote mode 1; in mode 0, which the dongle starts in, the dongle
// answers it itself. The mode only selects where the dongle routes commands, and it is set back after the
// read. There is no charging flag.
// Protocol: github.com/portyporty/g435-battery-percentage, via BatteryHub. The input reports and the connect
// status are from github.com/DsGrilo/G435-Battery-app (MIT), which has captures of this dongle. The voltage
// curve and the charging rule are from github.com/minchiki/g435-hub (MIT), measured on the older 0ACB dongle.
// Untested here.
namespace {

constexpr USHORT kVid = 0x046D, kPid = 0x0ADF;
constexpr BYTE kCatOta = 0x06, kCatWireless = 0x0E, kGetMode = 0xE0, kSetMode = 0xE1, kGetConnectStatus = 0xE6;
// Each read reaches the headset over the radio, which may keep it from switching itself off when idle.
constexpr ULONGLONG kReadIntervalMs = 10 * 60 * 1000;
// After a read without an answer the interval is 1, 2, 4, 8, then 10 minutes.
constexpr ULONGLONG kFirstRetryMs = 60 * 1000;
const std::vector<BYTE> kSessionInit = { 0x50, 0x41, 0x06, 0x01, 0x0D, 0x00, 0x25, 0x34, 0x12, 0x5A,
                                         0x5A, 0x01, 0x00, 0x00, 0x00, 0xF0, 0x00, 0x00, 0x00 };
// PKEY_Device_ContainerId
const PROPERTYKEY kContainerId = { { 0x8C7ED206, 0x3F8A, 0x4827, { 0xB3, 0xAB, 0xAE, 0x9E, 0x1F, 0xAE, 0xFC, 0x6C } }, 2 };

// Output report: report ID 0 and the 64-byte frame.
std::vector<BYTE> Frame(BYTE cmd, const std::vector<BYTE>& body) {
    std::vector<BYTE> f(65, 0);
    f[1] = cmd;
    f[2] = (BYTE)body.size();
    std::copy_n(body.begin(), std::min<size_t>(body.size(), 60), f.begin() + 5);
    USHORT crc = 0;
    for (size_t i = 1; i < f.size(); i++) {
        crc ^= (USHORT)(f[i] << 8);
        for (int b = 0; b < 8; b++) crc = (crc & 0x8000) ? (USHORT)((crc << 1) ^ 0x1021) : (USHORT)(crc << 1);
    }
    f[3] = (BYTE)crc;
    f[4] = (BYTE)(crc >> 8);
    return f;
}

// Sends a frame and waits `waitMs`, the pause the captured session has after it. False if the write fails.
bool Send(HidDev& d, BYTE cmd, const std::vector<BYTE>& body, int waitMs) {
    d.Flush();
    if (!d.Write(Frame(cmd, body))) return false;
    Sleep(waitMs);
    return true;
}

// Returns the first value `parse` finds (>= 0) in the replies of an input report, or -1.
template <class Parse>
int ParseReport(std::span<const BYTE> r, Parse parse) {
    if (r.empty()) return -1;
    r = r.subspan(1, std::min<size_t>(r[0], r.size() - 1));
    while (r.size() >= 10 && r[0] == 0x50 && r[1] == 0x49) {
        size_t len = r[8] | (r[9] << 8);
        if (len > r.size() - 10) break;
        int v = parse(r.subspan(10, len));
        if (v >= 0) return v;
        r = r.subspan(10 + len);
    }
    return -1;
}

// Sends a frame and returns the first value `parse` finds (>= 0) in a reply within `waitMs`, or -1.
template <class Parse>
int Ask(HidDev& d, BYTE cmd, const std::vector<BYTE>& body, int waitMs, Parse parse) {
    int v = -1;
    AskHid(d, Frame(cmd, body), waitMs, [&](const std::vector<BYTE>& r) { return (v = ParseReport(r, parse)) >= 0; });
    return v;
}

int ParseMillivolts(std::span<const BYTE> reply) {
    if (reply.size() < 5 || reply[0] != kCatOta || reply[2]) return -1;
    int mv = reply[3] | (reply[4] << 8);
    return mv >= 2500 && mv <= 4500 ? mv : -1;
}

// The headset's battery voltage, or -1 when it's off or out of range, or the dongle's mode can't be read.
int ReadMillivolts(HidDev& d) {
    if (!Send(d, 0x84, { 0x01 }, 50)) return -1;
    struct Session {
        HidDev& d;
        ~Session() { Send(d, 0x85, { 0x02 }, 50); }
    } session{ d };
    Send(d, 0x85, { 0x01 }, 50);
    Send(d, 0x80, kSessionInit, 450);
    BYTE seq = 2;
    auto pa = [&](BYTE category, BYTE len, std::initializer_list<BYTE> command) {
        std::vector<BYTE> body = { 0x50, 0x41, category, seq, len };
        body.insert(body.end(), command);
        seq = (BYTE)(seq % 127 + 1);
        return body;
    };
    auto get = [&](BYTE command) {
        return Ask(d, 0x80, pa(kCatWireless, 1, { command }), 600, [&](std::span<const BYTE> reply) {
            return reply.size() >= 2 && reply[0] == command ? reply[1] : -1;
        });
    };
    int status = get(kGetConnectStatus);
    if (status >= 0 && !(status & 0x08)) return -1;
    int mode = get(kGetMode);
    if (mode < 0) return -1;  // it couldn't be set back
    if (mode != 1) {
        Send(d, 0x80, pa(kCatWireless, 2, { kSetMode, 0x01 }), 120);
        Send(d, 0x80, pa(kCatWireless, 1, { kGetMode }), 120);
    }
    int mv = Ask(d, 0x80, pa(kCatOta, 1, { 0x00, 0x31 }), 250, ParseMillivolts);
    if (mode != 1) Send(d, 0x80, pa(kCatWireless, 2, { kSetMode, (BYTE)mode }), 120);
    return mv;
}

// Voltage -> %, calibrated below 3800 mV by discharging a G435 until it switched itself off (3300 mV).
int Percent(int mv) {
    static const int v[] = { 4200, 4150, 4100, 4050, 4000, 3950, 3900, 3850, 3800, 3750, 3720,
                             3705, 3700, 3690, 3675, 3650, 3600, 3550, 3500, 3450, 3400, 3300 };
    static const int p[] = { 100, 95, 90, 85, 80, 75, 70, 62, 55, 41, 34, 29, 27, 17, 11, 9, 7, 5, 4, 2, 1, 0 };
    return Interpolate(mv, v, p, 22);
}

// A rise of at least 30 mV between readings at most 2 hours apart counts as charging, until the voltage
// falls more than 15 mV below its peak since.
struct ChargeInference {
    int lastMv = -1, peakMv = 0;
    ULONGLONG lastAt = 0;
    bool charging = false;

    bool Observe(int mv, ULONGLONG now) {
        bool neighbor = lastMv >= 0 && now - lastAt <= 2ull * 60 * 60 * 1000;
        charging = neighbor && (charging ? mv >= peakMv - 15 : mv - lastMv >= 30);
        peakMv = charging ? std::max(peakMv, mv) : 0;
        lastMv = mv;
        lastAt = now;
        return charging;
    }
};

bool DeviceContainer(const std::wstring& path, GUID& out) {
    wchar_t inst[MAX_DEVICE_ID_LEN];
    ULONG size = sizeof(inst), guidSize = sizeof(out);
    DEVPROPTYPE t;
    DEVINST dn;
    return CM_Get_Device_Interface_PropertyW(path.c_str(), &DEVPKEY_Device_InstanceId, &t, (PBYTE)inst, &size, 0) == CR_SUCCESS &&
           CM_Locate_DevNodeW(&dn, inst, CM_LOCATE_DEVNODE_NORMAL) == CR_SUCCESS &&
           CM_Get_DevNode_PropertyW(dn, &DEVPKEY_Device_ContainerId, &t, (PBYTE)&out, &guidSize, 0) == CR_SUCCESS &&
           t == DEVPROP_TYPE_GUID;
}

// True while an app streams to or from an audio endpoint of the device in `container`, and when no
// endpoint of it is found.
bool AudioInUse(const GUID& container) {
    struct Com {
        HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        ~Com() { if (SUCCEEDED(hr)) CoUninitialize(); }
    } com;
    winrt::com_ptr<IMMDeviceEnumerator> enumerator;
    winrt::com_ptr<IMMDeviceCollection> endpoints;
    UINT count = 0;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER, __uuidof(IMMDeviceEnumerator),
                                enumerator.put_void())) ||
        FAILED(enumerator->EnumAudioEndpoints(eAll, DEVICE_STATE_ACTIVE, endpoints.put())) || FAILED(endpoints->GetCount(&count)))
        return true;
    bool found = false;
    for (UINT i = 0; i < count; i++) {
        winrt::com_ptr<IMMDevice> endpoint;
        winrt::com_ptr<IPropertyStore> props;
        PROPVARIANT id;
        PropVariantInit(&id);
        bool match = SUCCEEDED(endpoints->Item(i, endpoint.put())) && SUCCEEDED(endpoint->OpenPropertyStore(STGM_READ, props.put())) &&
                     SUCCEEDED(props->GetValue(kContainerId, &id)) && id.vt == VT_CLSID && id.puuid && *id.puuid == container;
        PropVariantClear(&id);
        if (!match) continue;
        found = true;
        winrt::com_ptr<IAudioSessionManager2> manager;
        winrt::com_ptr<IAudioSessionEnumerator> sessions;
        int n = 0;
        if (FAILED(endpoint->Activate(__uuidof(IAudioSessionManager2), CLSCTX_INPROC_SERVER, nullptr, manager.put_void())) ||
            FAILED(manager->GetSessionEnumerator(sessions.put())) || FAILED(sessions->GetCount(&n)))
            continue;
        for (int k = 0; k < n; k++) {
            winrt::com_ptr<IAudioSessionControl> session;
            AudioSessionState state;
            if (SUCCEEDED(sessions->GetSession(k, session.put())) && SUCCEEDED(session->GetState(&state)) &&
                state == AudioSessionStateActive)
                return true;
        }
    }
    return !found;
}

struct State {
    ULONGLONG readAt = 0;  // the last read, answered or not
    int failures = 0;      // reads in a row without an answer
    DeviceStatus last;
    ChargeInference charge;

    ULONGLONG IntervalMs() const {
        return failures ? std::min(kFirstRetryMs << std::min(failures - 1, 4), kReadIntervalMs) : kReadIntervalMs;
    }
};

}  // namespace

void PollLogitechG435(PollContext& ctx) {
    static State st;
    if (ctx.IsClaimed(kVid, kPid)) return;
    auto colls = ctx.Find(kVid, kPid, [](const HidColl& c) {
        return c.page() == 0xFF00 && c.usage() == 0x0001 && c.inLen() == 65 && c.outLen() == 65;
    });
    if (!ModConfig::g435Enabled || colls.empty()) {
        st = State();  // read at once when the dongle or the setting is back
        return;
    }
    const HidColl& c = *colls[0];
    const ULONGLONG now = GetTickCount64();
    if (st.readAt) {
        if (now - st.readAt < st.IntervalMs()) {
            ctx.Add(st.last, kVid, kPid);
            return;
        }
        GUID container;
        if (DeviceContainer(c.path, container) && !AudioInUse(container)) {
            DeviceStatus s = st.last;  // shown as the last known level
            s.percent = -1;
            s.charging = false;
            s.asleep = true;
            ctx.Add(s, kVid, kPid);
            return;
        }
    }
    DeviceStatus s;
    s.key = L"g435:" + Hex4(kPid);
    s.name = L"Logitech G435";
    s.kind = DeviceKind::Headset;
    s.via = L"2.4 GHz receiver";
    HidDev d;
    int mv = d.Open(c) ? ReadMillivolts(d) : -1;
    if (mv >= 0) {
        s.millivolts = mv;
        s.percent = Percent(mv);
        s.charging = st.charge.Observe(mv, now);
        st.failures = 0;
    } else {
        s.connected = false;  // headset off or out of range
        st.failures++;
    }
    st.readAt = now;
    st.last = s;
    ctx.Add(s, kVid, kPid);
}

}

void PollLogitechG435(PollContext& ctx) { wb_driver_logitech_g435::PollLogitechG435(ctx); }
namespace wb_driver_logitech_g930 {
// Logitech G930 headset on its 2.4 GHz dongle (046D:0A1F). Not HID++: the battery is asked with feature
// report FF on the vendor collection FF00:0001:
//   request  FF 09 00 FD F4 10 05 B1 BF A0 04, then the report is read back three times, 100 ms apart
//   reply    byte 13 = raw level, 44 (empty) .. 91 (full)
// No charging flag. Protocol from HeadsetControl (GPL-3.0, lib/devices/logitech_g930.hpp) and
// github.com/Roliga/g930-battery-percentage. Untested here.
namespace {

constexpr USHORT kVid = 0x046D, kPid = 0x0A1F;

}  // namespace

void PollLogitechG930(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kPid)) return;
    auto colls = ctx.Find(kVid, kPid, [](const HidColl& c) {
        return c.page() == 0xFF00 && c.usage() == 0x0001 && c.featLen() >= 14;
    });
    if (colls.empty()) return;
    DeviceStatus s;
    s.key = L"logi-g930:" + Hex4(kPid);
    s.name = L"Logitech G930";
    s.kind = DeviceKind::Headset;
    s.via = L"2.4 GHz receiver";
    s.graceSec = 60;
    s.connected = false;
    for (const HidColl* c : colls) {
        HidDev d;
        if (!d.Open(*c) || !d.SetFeature({ 0xFF, 0x09, 0x00, 0xFD, 0xF4, 0x10, 0x05, 0xB1, 0xBF, 0xA0, 0x04 })) continue;
        std::vector<BYTE> r;
        bool got = true;
        for (int i = 0; i < 3 && got; i++) {
            if (i) Sleep(100);
            got = d.GetFeature(0xFF, r);
        }
        // A raw 0 is taken as no headset: the sources don't say how the dongle answers with the headset off.
        if (!got || !r[13]) continue;
        s.percent = MapTo100(r[13], 44, 91);
        s.connected = true;
        break;
    }
    ctx.Add(s, kVid, kPid);
}

}

void PollLogitechG930(PollContext& ctx) { wb_driver_logitech_g930::PollLogitechG930(ctx); }
namespace wb_driver_logitech_g735 {
// Logitech G735 headset on its LIGHTSPEED dongle (046D:0AD8). The dongle has no classic HID++
// collections (no 7/20-byte FF00/FF43 reports); the headset is reached through the vendor collection
// FF03:0001, report F2 (271 bytes in and out), which wraps Centurion-style HID++ 2.0 messages:
//   request  F2 01 05 1E FA 82 40 CE 00 00 00 20 00 00 00 00 | idx  fn<<4|sw  params...
//   reply    F2 00 00 0C 1E 82 40 00 00 F2 00 len 00 00 00 00 | idx  fn<<4|sw  data...
//   error    ...                                              | FF   idx       fn<<4|sw  code
// Root (index 0) getFeature(0x0104 CenturionBatterySoc) gives the battery feature index (2 on the
// tested unit, version 3); its function 0 returns [level %][next level %][charging state], charging
// state 1 or 2 = charging (same layout as HeadsetControl's Centurion parser). Error 5 = no such feature.
// Source: USB-level capture of G HUB 2026.11 talking to the headset (G HUB showed 40 %, the reply
// said 41), then reproduced with these two read-only requests only. Our software id 0xB keeps
// replies apart from G HUB (0xD) and other apps (0xF). Both requests share one deadline.
namespace {

constexpr USHORT kVid = 0x046D;
constexpr USHORT kPid = 0x0AD8;
constexpr BYTE kReport = 0xF2;
constexpr BYTE kSwId = 0x0B;
constexpr size_t kPayload = 16;  // offset of the HID++ message inside the report
constexpr int kDeadlineMs = 1000;
const BYTE kHeader[kPayload] = { 0xF2, 0x01, 0x05, 0x1E, 0xFA, 0x82, 0x40, 0xCE, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00 };

// 1 = reply (data after idx and fn|sw in `data`), 0 = HID++ error, -1 = no answer before `end`.
int Call(HidDev& d, ULONGLONG end, BYTE idx, BYTE fn, std::initializer_list<BYTE> params, std::vector<BYTE>& data) {
    std::vector<BYTE> req(kHeader, kHeader + kPayload);
    const BYTE fnsw = (BYTE)((fn << 4) | kSwId);
    req.push_back(idx);
    req.push_back(fnsw);
    req.insert(req.end(), params.begin(), params.end());
    d.Flush();
    if (!d.Write(req, 250)) return -1;
    std::vector<BYTE> r;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0) return -1;
        int n = d.Read(r, left);
        if (n < 0) return -1;
        if (n < (int)kPayload + 4 || r[0] != kReport || r[1] != 0x00) continue;
        const BYTE* m = r.data() + kPayload;
        if (m[0] == idx && m[1] == fnsw) {
            data.assign(r.begin() + kPayload + 2, r.begin() + n);
            return 1;
        }
        if (m[0] == 0xFF && m[1] == idx && m[2] == fnsw) return 0;
    }
}

}  // namespace

void PollLogitechG735(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kPid)) return;
    auto colls = ctx.Find(kVid, kPid, [](const HidColl& c) {
        return c.page() == 0xFF03 && c.usage() == 0x0001 && c.inLen() == 271 && c.outLen() == 271;
    });
    if (colls.empty()) return;
    HidDev d;
    if (!d.Open(*colls[0])) return;

    DeviceStatus s;
    s.key = L"g735:" + Hex4(kPid);
    s.name = L"Logitech G735";
    s.kind = DeviceKind::Headset;
    s.via = L"2.4 GHz receiver";

    const ULONGLONG end = GetTickCount64() + kDeadlineMs;
    std::vector<BYTE> p;
    // Root getFeature(0x0104); the dongle answers for an absent headset with an error or not at all.
    BYTE idx = (Call(d, end, 0x00, 0, { 0x01, 0x04 }, p) == 1 && !p.empty()) ? p[0] : 0;
    if (idx && Call(d, end, idx, 0, {}, p) == 1 && !p.empty() && p[0] <= 100) {
        s.percent = p[0];
        s.charging = p.size() >= 3 && (p[2] == 1 || p[2] == 2);
    } else {
        s.connected = false;  // headset off or out of range
    }
    ctx.Add(s, kVid, kPid);
}

}

void PollLogitechG735(PollContext& ctx) { wb_driver_logitech_g735::PollLogitechG735(ctx); }
namespace wb_driver_machenike {
// Machenike L7 Arctic / L7 Mix. Read-state protocol from the official L7 Mix
// app 1.0.0.8 (DeviceDriver.exe), verified on an L7 Arctic over receiver and cable.
// Feature report 51, command 06, 21 bytes: [4..7] 8A 24 4E FF (L7 signature), [10] mode/link,
// [11] %, [12] charging. No setting, mode, macro or firmware commands are sent.
namespace {
constexpr USHORT kVendor = 0x248A, kReceiver = 0xFF4C, kCable = 0xFF4E;
constexpr USHORT kStatusLength = 21;

bool IsStatusCollection(const HidColl& c, bool cable) {
    return c.iface == (cable ? 2 : 1) && c.page() == 0x008C && c.usage() == 1 &&
           c.inLen() == 33 && c.outLen() == 33 && c.featLen() == 1001;
}

bool DecodeStatus(const std::vector<BYTE>& r, bool cable, DeviceStatus& s) {
    if (r.size() != kStatusLength || r[0] != 0x51 || r[1] != 0x06 ||
        r[4] != 0x8A || r[5] != 0x24 || r[6] != 0x4E || r[7] != 0xFF ||
        (r[10] & 7) != (cable ? 0 : 1)) return false;
    // The wireless link bit is clear on the cable too; the USB connection itself is authoritative there.
    bool connected = cable || (r[10] & 8) != 0;
    if (connected && (r[11] > 100 || r[12] > 1)) return false;
    s.connected = connected;
    s.percent = connected ? r[11] : -1;  // 0% is valid, not an offline sentinel
    s.charging = connected && r[12] == 1;
    return true;
}

bool QueryStatus(HidDev& d, bool cable, DeviceStatus& s) {
    std::vector<BYTE> request(kStatusLength, 0);
    request[0] = 0x51;
    request[1] = 0x06;
    ULONGLONG deadline = GetTickCount64() + 200;
    if (!d.SetFeature(request)) return false;
    // Allow the reply to replace the receiver's previous feature response. An open vendor app
    // can leave unrelated replies here, so accept only this command's validated status frame.
    // At least 12 reads even when the timer tick or a busy CPU stretches each Sleep past 10 ms.
    for (int attempt = 0; attempt < 12 || GetTickCount64() < deadline; ++attempt) {
        Sleep(10);
        std::vector<BYTE> r;
        if (d.GetFeature(0x51, r) && DecodeStatus(r, cable, s)) return true;
    }
    return false;
}
}  // namespace

void PollMachenike(PollContext& ctx) {
    bool haveCable = false;
    // A live cable reading takes precedence over the dongle's cached/disconnected mouse state.
    for (USHORT pid : { kCable, kReceiver }) {
        if (ctx.IsClaimed(kVendor, pid)) continue;
        bool cable = pid == kCable;
        for (const HidColl* c : ctx.Find(kVendor, pid, [cable](const HidColl& c) { return IsStatusCollection(c, cable); })) {
            if (HidProduct(*c) != L"L7 Mix") continue;
            // Reserve even on I/O failure, so that no later driver for the shared 248A vendor id
            // sends its different command to the L7's collections.
            ctx.Claim(kVendor, pid);
            if (haveCable) break;
            HidColl status = *c;
            // 1001 is the largest report on this collection (macro data). Report 51 is 21 bytes;
            // use its exact length in the common HID layer, as the official application does.
            status.caps.FeatureReportByteLength = kStatusLength;
            HidDev d;
            if (!d.OpenFeatureOnly(status)) break;
            DeviceStatus s;
            if (!QueryStatus(d, cable, s)) break;
            s.key = L"machenike:l7";  // keep the same tray entry when switching cable/receiver
            s.name = L"Machenike L7 Arctic / L7 Mix";
            s.kind = DeviceKind::Mouse;
            s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
            s.graceSec = cable ? 0 : 1800;
            haveCable = cable;
            ctx.Add(s, kVendor, pid);
            break;  // one exact status collection and one bounded query per product
        }
    }
}

}

void PollMachenike(PollContext& ctx) { wb_driver_machenike::PollMachenike(ctx); }
namespace wb_driver_mchose_a5 {
// MCHOSE first-generation A5 mice (VID 2023): A5 Pro and A5 Pro Max. These predate M HUB and use
// a different chip and protocol from MCHOSE's 5253 / 3837 families:
//   2023:F013  1K 2.4 GHz receiver (shared by A5 Pro and A5 Pro Max; product string "MCHOSE A5 2.4G")
//   2023:F015  4K 2.4 GHz receiver (shared as well)
//   2023:F017  A5 Pro on its USB cable
//   2023:F018  A5 Pro Max 1K receiver (Klegus/mchose-macos table)
//   2023:F019  A5 Pro Max on its USB cable
// Transport: 64-byte feature reports (65 with the report id) on the vendor collection, usage page
// FFFF (interface 2), report id 0. Only the battery read is sent:
//   request: [00 report id][00 00][route 02 = mouse][len 02][page 00][cmd 83][00 ...]
//   reply:   read back with a get-feature on report id 0:
//            [00 report id][A1 success][..][..][..][page 00][cmd 83][charging][level]
//            (0xA1 = OK, 0xA3 = unsupported; page and command are echoed)
// The mouse only answers while it is awake, so the reference writes once, waits 34 ms, then reads
// back up to eight times with one re-send in the middle; a silent receiver means the mouse is
// asleep or off.
// Sources:
//   - github.com/z750sasr/mchose-a5-pro-max-web-driver (MIT), docs/PROTOCOL.md: VID 2023, PIDs
//     F019 / F013 / F015, usage page FFFF, 64-byte feature reports, route / length / page / command
//     layout, A1 reply marker echoing page and command, page 00 carries the battery.
//   - github.com/HeyOkay/HaloBattery (MIT), providers/mchose.py: battery command 0x83 on page 0,
//     charging in reply byte 6 and level in byte 7 (after the A1 marker), the 34 ms / 8-read loop;
//     confirmed on a real A5 Pro Max on the F013 receiver (HaloBattery issue #149).
//   - github.com/Klegus/mchose-macos (MIT), README + mchose_config.py: the A5 Pro / A5 Pro Max id
//     table (F013, F015, F017, F018, F019, all VID 2023), interface 2 / usage page FFFF, 65-byte
//     feature reports with report id 0, 0xA1 = OK; reverse-engineered from MCHOSE's DriverCore.exe
//     and tested on an A5 Pro with the 4K receiver.
//   - github.com/OpenMouse-Project/mouse-protocol, docs/mchose-a5-gen1.md (documentation only):
//     the vendor's model table pairs F013 / F015 receivers with the F019 wired mouse.
// Not tested here on real hardware. F017 and F018 come from the Klegus table only.
// VID 2023 is not used by any other driver (Glorious' 0x2023 is a product id under VID 258A).

namespace {

const USHORT kVid = 0x2023;
const BYTE kReportId = 0x00;
const BYTE kRouteMouse = 0x02;
const BYTE kPage = 0x00;
const BYTE kCmdBattery = 0x83;
const BYTE kOk = 0xA1;

struct Model {
    USHORT pid;
    const wchar_t* name;
    bool cable;
};

const Model kModels[] = {
    { 0xF013, L"MCHOSE A5 Pro / Pro Max", false },
    { 0xF015, L"MCHOSE A5 Pro / Pro Max", false },
    { 0xF017, L"MCHOSE A5 Pro", true },
    { 0xF018, L"MCHOSE A5 Pro Max", false },
    { 0xF019, L"MCHOSE A5 Pro Max", true },
};

std::vector<BYTE> Request(size_t len) {
    std::vector<BYTE> req(len, 0);
    req[0] = kReportId;
    req[3] = kRouteMouse;
    req[4] = 2;  // payload length, as in the reference
    req[5] = kPage;
    req[6] = kCmdBattery;
    return req;
}

// r[0] is the report id on Windows; the A1 marker follows. Returns true for a battery reply.
bool Parse(const std::vector<BYTE>& r, int& level, bool& charging) {
    if (r.size() < 9) return false;
    if (r[0] != kOk && r[1] != kOk) return false;
    size_t at = r[1] == kOk ? 1 : 0;
    if (r[at + 4] != kPage || r[at + 5] != kCmdBattery) return false;
    BYTE lv = r[at + 7];
    if (lv == 0xFF) return false;
    level = lv > 100 ? 100 : lv;  // the reference clamps to 100
    charging = r[at + 6] != 0;
    return true;
}

// 1 = battery read, 0 = collection works but the mouse did not answer, -1 = could not talk to it.
int Query(const HidColl& c, int& level, bool& charging) {
    HidDev d;
    if (!d.OpenFeatureOnly(c)) return -1;
    std::vector<BYTE> req = Request(c.featLen());
    if (!d.SetFeature(req)) return -1;
    Sleep(34);
    for (int attempt = 0; attempt < 8; attempt++) {
        if (attempt == 3) {
            if (!d.SetFeature(req)) return -1;
            Sleep(34);
        }
        std::vector<BYTE> r;
        if (d.GetFeature(kReportId, r) && Parse(r, level, charging)) return 1;
        Sleep(30);
    }
    return 0;
}

}  // namespace

void PollMchoseA5(PollContext& ctx) {
    static std::set<USHORT> answered;  // a silent receiver is only shown as asleep once its mouse has answered
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(kVid, m.pid)) continue;
        auto colls = ctx.Find(kVid, m.pid, [](const HidColl& c) { return c.page() == 0xFFFF && c.featLen() >= 65; });
        // interface 2 first: that is where the references talk to it
        std::stable_sort(colls.begin(), colls.end(), [](const HidColl* a, const HidColl* b) { return (a->iface == 2) > (b->iface == 2); });
        int state = -1, level = 0;
        bool charging = false;
        for (const HidColl* c : colls) {
            int st = Query(*c, level, charging);
            if (st > state) state = st;
            if (st == 1) break;
        }
        if (state < 0) continue;
        DeviceStatus s;
        s.key = L"mchose-a5:" + Hex4(m.pid);
        s.name = m.name;
        s.kind = DeviceKind::Mouse;
        s.via = m.cable ? L"USB cable" : L"2.4 GHz receiver";
        if (state == 1) {
            answered.insert(m.pid);
            s.percent = level;
            s.charging = charging;
        } else {
            if (m.cable || !answered.count(m.pid)) continue;
            s.asleep = true;
        }
        ctx.Add(s, kVid, m.pid);
    }
}

}

void PollMchoseA5(PollContext& ctx) { wb_driver_mchose_a5::PollMchoseA5(ctx); }
namespace wb_driver_mchose_g3 {
// MCHOSE G3 V2 wireless mouse (VID 3837): 2.4 GHz receiver 3837:4245 and USB cable 3837:418C, on
// vendor collection FF01:0010 (65-byte input/output reports).
// Protocol from github.com/Jstdi001/MCHOSE-Monitor (MIT, docs/HID_PROTOCOL.md: battery query, one of
// the two read-only queries that tool sends), verified on MCHOSE G3 V2:
//   Output report (report ID 0, 64-byte payload zero-padded):
//     [00][55 30 A5 0B 2E 01 01 01 00 00 ...]
//   Input reply (after stripping leading 0 report ID):
//     [0] = AA, [1] = 30, [8] = percent (1..100), [9] = charging (1 = charging)

namespace {

constexpr USHORT kMchoseVid = 0x3837;
constexpr USHORT kG3V2WiredPid = 0x418C;
constexpr USHORT kG3V2WirelessPid = 0x4245;

bool QueryG3V2(const HidColl& c, int& percent, bool& charging) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    if (!d.Write({ 0x00, 0x55, 0x30, 0xA5, 0x0B, 0x2E, 0x01, 0x01, 0x01, 0x00, 0x00 })) return false;

    std::vector<BYTE> r;
    ULONGLONG end = GetTickCount64() + 1000;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        int n = d.Read(r, left);
        if (n < 0) break;
        if (n >= 10 && r[0] == 0xAA && r[1] == 0x30) {
            if (r[8] < 1 || r[8] > 100) return false;
            percent = r[8];
            charging = r[9] == 1;
            return true;
        }
    }
    return false;
}

}  // namespace

void PollMchoseG3(PollContext& ctx) {
    // Prefer wired over 2.4 GHz when both are connected at the same time.
    bool found = false;
    for (USHORT pid : { kG3V2WiredPid, kG3V2WirelessPid }) {
        if (ctx.IsClaimed(kMchoseVid, pid)) continue;
        for (const HidColl* c : ctx.Find(kMchoseVid, pid, [](const HidColl& c) {
                 return c.page() == 0xFF01 && c.usage() == 0x0010 && c.outLen() >= 65 && c.inLen() >= 65;
             })) {
            if (found) {
                ctx.Claim(kMchoseVid, pid);
                break;
            }
            int pct = -1;
            bool chg = false;
            if (!QueryG3V2(*c, pct, chg)) continue;

            DeviceStatus s;
            s.key = L"mchose:g3v2";
            s.name = HidProduct(*c);
            if (s.name.empty()) s.name = L"MCHOSE G3 V2";
            s.kind = DeviceKind::Mouse;
            s.via = pid == kG3V2WiredPid ? L"USB cable" : L"2.4 GHz receiver";
            s.percent = pct;
            s.charging = chg;
            s.graceSec = 1800;
            ctx.Add(s, kMchoseVid, pid);
            found = true;
            break;
        }
    }
}

}

void PollMchoseG3(PollContext& ctx) { wb_driver_mchose_g3::PollMchoseG3(ctx); }
namespace wb_driver_mchose_headset {
// MCHOSE wireless headsets on the "MC" protocol (VID 3837). Supports the MCHOSE V9 Pro 2
// (2.4 GHz dongle 3837:6011) on vendor collection FF07:0222 (report ID 0x55, 63-byte input/output reports).
// The MCHOSE R9 (3837:6013) uses the same protocol in M HUB and has the same collection; untested.
//
// Protocol from MCHOSE's own M HUB driver (cdn.mchose.com.cn customPage bundle: buildMCFrame,
// createReadBatteryCommand, parseBatteryResponse; MC_HEADSET_REPORT_ID = 85), verified on a V9 Pro 2:
//   Frame (after the report ID): [0] AA start, [1] 01 version, [2] flags (1 = XOR checksum), [3] length
//   (sub-command + body), [4..5] message type (00 01 request/response, 00 04 notify), [6] sub-command,
//   [7..] body, then one checksum byte (0 when flags is 0).
//   Read battery: [55][AA 01 00 01 00 01 0B 00 ...] (read-only). The reply, and the headset's own
//   battery notification (sub-command 0x22), carry body[0] = 0 when the headset is off or asleep,
//   otherwise body[1] = charging (bit 7) | percent (bits 0..6).
namespace {

constexpr USHORT kMchoseVid = 0x3837;
constexpr USHORT kV9Pro2Pid = 0x6011, kR9Pid = 0x6013;
constexpr BYTE kReportId = 0x55;
constexpr BYTE kStart = 0xAA;
constexpr BYTE kVersion = 0x01;
constexpr BYTE kReadBattery = 0x0B;
constexpr BYTE kNotifyBattery = 0x22;

enum class Reply { None, Off, Level };

// Checks one input report (r[0] = report ID) for an MC battery reply or battery notification.
Reply ParseBattery(const std::vector<BYTE>& r, int& percent, bool& charging) {
    if (r.size() < 9 || r[0] != kReportId) return Reply::None;
    const BYTE* f = r.data() + 1;
    size_t n = r.size() - 1;
    if (f[0] != kStart || f[1] != kVersion || f[4] != 0x00) return Reply::None;
    bool reply = f[5] == 0x01 && f[6] == kReadBattery;
    bool notify = f[5] == 0x04 && f[6] == kNotifyBattery;
    if (!reply && !notify) return Reply::None;

    size_t len = f[3];  // sub-command + body
    if (len < 3 || 6 + len >= n) return Reply::None;
    BYTE check = 0;
    if (f[2] == 1) {
        check = f[2] ^ f[3] ^ f[4] ^ f[5];
        for (size_t i = 0; i < len; i++) check ^= f[6 + i];
    }
    if (f[6 + len] != check) return Reply::None;

    const BYTE* body = f + 7;
    if (body[0] == 0) return Reply::Off;
    percent = body[1] & 0x7F;
    charging = (body[1] & 0x80) != 0;
    return percent <= 100 ? Reply::Level : Reply::None;
}

Reply QueryV9Pro2(const HidColl& c, int& percent, bool& charging) {
    HidDev d;
    if (!d.Open(c)) return Reply::None;
    d.Flush();
    // Request frame: start, version, flags 0, length 1, type 00 01, sub-command, checksum 0.
    if (!d.Write({ kReportId, kStart, kVersion, 0x00, 0x01, 0x00, 0x01, kReadBattery, 0x00 })) return Reply::None;

    std::vector<BYTE> r;
    ULONGLONG end = GetTickCount64() + 1000;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (d.Read(r, left) < 0) break;
        Reply got = ParseBattery(r, percent, charging);
        if (got != Reply::None) return got;
    }
    return Reply::None;
}

}  // namespace

void PollMchoseHeadset(PollContext& ctx) {
    for (USHORT pid : { kV9Pro2Pid, kR9Pid }) {
        if (ctx.IsClaimed(kMchoseVid, pid)) continue;
        for (const HidColl* c : ctx.Find(kMchoseVid, pid, [](const HidColl& c) {
                 return c.page() == 0xFF07 && c.usage() == 0x0222 && c.outLen() >= 64 && c.inLen() >= 64;
             })) {
            int pct = -1;
            bool chg = false;
            Reply got = QueryV9Pro2(*c, pct, chg);
            if (got == Reply::None) continue;

            DeviceStatus s;
            s.key = pid == kR9Pid ? L"mchose:r9" : L"mchose:v9pro2";
            s.name = HidProduct(*c);
            if (s.name.empty()) s.name = pid == kR9Pid ? L"MCHOSE R9" : L"MCHOSE V9 Pro 2";
            s.kind = DeviceKind::Headset;
            s.via = L"2.4 GHz receiver";
            if (got == Reply::Off) {
                s.asleep = true;  // the dongle answered, the headset is off or asleep: keep the last value
            } else {
                s.percent = pct;
                s.charging = chg;
            }
            s.graceSec = 1800;
            ctx.Add(s, kMchoseVid, pid);
            break;
        }
    }
}

}

void PollMchoseHeadset(PollContext& ctx) { wb_driver_mchose_headset::PollMchoseHeadset(ctx); }
namespace wb_driver_mchose_keyboard {
// MCHOSE keyboards on the current common 2.4 GHz receiver, VID 3837 PID 3033 (product string
// "MCHOSE <model> 2.4G"; the G75 V2, G87 V2, K99 V3 and K87S all ship with it). M HUB pairs this
// receiver with two different protocols depending on the keyboard: the G75 V2 / G87 V2 / K99 V3
// speak "GLW" frames on the id-less 64-byte collection 0001:0000 (the FF31:0074 collection answers
// the same frames as a fallback), while the K87S speaks the "QHW" report-0x4D protocol behind
// different report descriptors. This driver implements GLW only: a QHW receiver never answers
// these frames, so it stays hidden instead of showing a phantom entry.
//   request: 64-byte output report without a report id:
//            [0]=0x55 flag [1]=command [2]=0x00 [3]=checksum [4]=size [5]=offset lo [6]=offset hi
//            [7]=0x00, zero padded; checksum = (size + offset + payload) & 0xFF, reads have no payload
//   reply:   input report with the same header, flag 0xAA, payload from byte 8 on
//   battery: "func config" read (command 0x05, offset 0, size 56): payload[32] bit 7 = charging,
//            bits 0..6 = battery percent (85 % while discharging on the test G75 V2)
// Protocol from MCHOSE's own M HUB web driver (cdn.mchose.com.cn customPage bundle, "Channel:Keyboard"
// GLW class: _simpleGetCommand / getFuncConfig / parseBaseFuncConfigStruct), confirmed on a real
// MCHOSE G75 V2 receiver (3837:3033): getInfo answers with a build-date string ("Jan 12 2026..."
// "...2.4G Dongle"), the func-config checksum matches byte for byte, and the battery byte follows
// the keyboard. The battery pushes (FA FB 07 <percent> <charge>) that M HUB also listens for were
// never observed on this receiver, so the value is polled instead.
// Like the ATK keyboard, the receiver is asked at most every 10 minutes rather than every poll:
// the keyboard decides on its own when to sleep, and the app should not keep it awake.
// The MCHOSE Mix 87-III (3837:300D, Discord request, hardware untested) lists the same id-less
// 64-byte 0001:0000 collection on interface 1, so it is asked with the same read-only GLW frame;
// a keyboard that never answers it stays hidden.
// The G87 V2, K99 V3 and G75 V2 (8K) have the same collection on their USB cables (2015 / 2020 / 2021). Untested.

namespace {

constexpr USHORT kVid = 0x3837;
struct Target {
    USHORT pid;
    const wchar_t* fallbackName;
    bool cable = false;
};
const Target kTargets[] = {
    { 0x3033, L"MCHOSE keyboard" },
    { 0x300D, L"MCHOSE Mix 87-III" },  // hardware untested
    { 0x2015, L"MCHOSE G87 V2", true },
    { 0x2020, L"MCHOSE K99 V3", true },
    { 0x2021, L"MCHOSE G75 V2", true },
};
constexpr BYTE kFlag = 0x55;          // request flag; replies use 0xAA
constexpr BYTE kCmdFuncConfig = 0x05;
constexpr size_t kPayload = 8;        // payload starts at byte 8 of the reply
constexpr size_t kBattery = 32;       // battery byte inside the func-config payload
constexpr ULONGLONG kAskIntervalMs = 10 * 60 * 1000;

std::wstring DisplayName(const HidColl& c, const wchar_t* fallback) {
    std::wstring name = HidProduct(c);
    const wchar_t* suffix = L" 2.4G";  // "MCHOSE G75 V2 2.4G" -> "MCHOSE G75 V2"
    const size_t n = wcslen(suffix);
    if (name.size() > n && name.compare(name.size() - n, n, suffix) == 0) name.resize(name.size() - n);
    return name.empty() ? std::wstring(fallback) : name;
}

bool ParseFuncConfig(const std::vector<BYTE>& r, int& percent, bool& charging) {
    if (r.size() < kPayload + kBattery + 1) return false;
    if (r[0] != 0xAA || r[1] != kCmdFuncConfig || r[5] || r[6]) return false;  // offset 0
    size_t size = r[4];
    if (size < kBattery + 1 || kPayload + size > r.size()) return false;
    int sum = r[4] + r[5] + r[6] + r[7];
    for (size_t i = 0; i < size; i++) sum += r[kPayload + i];
    if ((sum & 0xFF) != r[3]) return false;
    percent = r[kPayload + kBattery] & 0x7F;
    charging = (r[kPayload + kBattery] >> 7) != 0;
    return percent <= 100;
}

bool QueryBattery(const HidColl& c, int& percent, bool& charging) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    for (int attempt = 0; attempt < 2; attempt++) {
        if (attempt) Sleep(150);
        // Read command, 56 bytes at offset 0: [report id 0] flag, command, 0x00, checksum, size, offset.
        if (!d.Write({ 0x00, kFlag, kCmdFuncConfig, 0x00, 56, 56, 0x00, 0x00, 0x00 })) continue;
        ULONGLONG end = GetTickCount64() + 500;
        std::vector<BYTE> r;
        while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
            int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
            if (d.Read(r, left) < 0) break;
            if (ParseFuncConfig(r, percent, charging)) return true;
        }
    }
    return false;
}

struct State {
    ULONGLONG lastAsk = 0;
    int lastPercent = -1;
    bool lastCharging = false;
};

void PollTarget(PollContext& ctx, const Target& t, State& st) {
    if (ctx.IsClaimed(kVid, t.pid)) return;
    std::vector<const HidColl*> cs = ctx.Find(kVid, t.pid, [](const HidColl& c) {
        return c.inLen() == 65 && c.outLen() == 65 &&
               ((c.page() == 0x0001 && c.usage() == 0x0000) ||  // M HUB's filter for this receiver
                (c.page() == 0xFF31 && c.usage() == 0x0074));   // answers the same frames
    });
    if (cs.empty()) {
        st = State();  // unplugged: ask at once when it comes back
        return;
    }

    const ULONGLONG now = GetTickCount64();
    const bool ask = !st.lastAsk || now - st.lastAsk >= kAskIntervalMs;
    int percent = -1;
    bool charging = false;
    if (ask) {
        st.lastAsk = now;
        for (const HidColl* c : cs) {
            if (QueryBattery(*c, percent, charging)) break;
        }
    }
    if (percent < 0 && !ask) {  // between asks: keep showing the previous reading
        percent = st.lastPercent;
        charging = st.lastCharging;
    }
    if (percent < 0 && st.lastPercent < 0) return;  // never answered: QHW receiver (K87S) or dead link
    if (percent >= 0) {
        st.lastPercent = percent;
        st.lastCharging = charging;
    }

    DeviceStatus s;
    s.key = L"mchose:3837:" + Hex4(t.pid);
    s.name = DisplayName(*cs.front(), t.fallbackName);
    s.kind = DeviceKind::Keyboard;
    s.via = t.cable ? L"USB cable" : L"2.4 GHz receiver";
    s.graceSec = 1800;
    if (percent >= 0) {
        s.percent = Clamp100(percent);
        s.charging = charging;
    } else {
        s.asleep = true;  // asked but no reply: keyboard off, asleep or busy; keep the last value
    }
    ctx.Add(s, kVid, t.pid);
}

}  // namespace

void PollMchoseKeyboard(PollContext& ctx) {
    static State states[std::size(kTargets)];
    for (size_t i = 0; i < std::size(kTargets); i++) PollTarget(ctx, kTargets[i], states[i]);
}

}

void PollMchoseKeyboard(PollContext& ctx) { wb_driver_mchose_keyboard::PollMchoseKeyboard(ctx); }
namespace wb_driver_mchose_modern {
// MCHOSE "new" mice (VID 3837): the K7 V2 Ultra+ on its 2.4 GHz receiver (3837:1014) or on its USB
// cable (3837:4028), plus the other Nordic models M HUB groups with the receiver (ids 0x1018,
// 0x1016, 0x102C, 0x102D). Both the receiver and the cable product expose vendor collection
// FF01:0001 (64-byte input/output reports) and answer the same 64-byte "device info" frame:
//   request: output report id 0x4D:
//            [4D][01][flags 01 = read][len 00][cmd lo][cmd hi][biz][seq][xor of bytes 2..7]
//            command 0x0900 = read device info, which carries the battery
//   reply:   input report id 0x4D, same header, then len bytes of data and a checksum:
//            [4D][01][flags][len][cmd lo][cmd hi][biz][seq][data ...][xor of bytes 2..7+len]
//            data[0..1] = vendor id (3837), data[2..3] = paired model id, data[10] = link status
//            (0 = not linked, 1 = connected over the USB cable, 2 = linked to the receiver),
//            data[11] = charge status (1 = charging), data[12] = battery percent, data[13] = game mode
//            With the mouse switched off the receiver still answers, but with len = 1 and a single
//            0xFF in place of the model id (4D 01 01 01 00 09 00 00 FF 00 ...): no battery data, so
//            the device is reported as asleep rather than dropped. Verified on the K7 V2 Ultra+.
// Protocol from MCHOSE's own M HUB web driver (cdn.mchose.com.cn, assets/main-DQZs6ZzX.js:
// getCommandBuffer, mcReadCommand, readDeviceInfo with commandId 0x0900, deviceInfoToObj), and the
// same frame is documented in github.com/HifumiDaisuki01/MchoseBatteryTray (PROTOCOL.md,
// ModernRequest/ParseModern). Confirmed on a real K7 V2 Ultra+ receiver (3837:1014): 29% reported,
// matching M HUB, and on the same mouse plugged in by cable (3837:4028): 25% with charge status 1.
// The G3 V2 driver speaks a different protocol on FF01:0010; this one needs FF01:0001
// and report 0x4D, which the 0x1014 receiver does not expose through the feature-report path.
// K87 V3 keyboard receiver 3837:1015 uses the same command on FF80:0001, with a 20-byte payload
// and paired model 2023. Hardware reports and protocol discovery: HOSTErss, BatteryHub PR #2934.
// The G98 V3 pairs on the same receiver with model 2025 and the identical payload layout
// (BatteryHub issue #4656, confirmed on hardware).
// Keyboard queries are spaced three minutes apart to avoid repeatedly waking an idle keyboard.

namespace {

const USHORT kVid = 0x3837;
// Receiver ids from M HUB's newMouseWirelessPids; 0x4028 is the K7 V2 Ultra+ on its USB cable.
// Only 0x1014 (receiver) and 0x4028 (cable) were tested, the rest is what M HUB groups with them.
struct Target {
    USHORT pid;
    const wchar_t* via;
    bool keyboard = false;
};
const Target kTargets[] = {
    { 0x1014, L"2.4 GHz receiver" },
    { 0x1018, L"2.4 GHz receiver" },
    { 0x1016, L"2.4 GHz receiver" },
    { 0x102C, L"2.4 GHz receiver" },
    { 0x102D, L"2.4 GHz receiver" },
    { 0x101D, L"2.4 GHz receiver" },  // V7 Pro, untested
    { 0x4028, L"USB cable" },
    { 0x4031, L"USB cable" },  // A7 V3 Pro (BatteryHub issue #5081)
    { 0x1015, L"2.4 GHz receiver", true },
};

const BYTE kReport = 0x4D;
const USHORT kCmdDeviceInfo = 0x0900;
const size_t kData = 8;  // first byte of the data block in both the request and the reply

BYTE Xor(const std::vector<BYTE>& b, size_t from, size_t to) {  // both ends inclusive
    BYTE x = 0;
    for (size_t i = from; i <= to && i < b.size(); i++) x ^= b[i];
    return x;
}

// Returns 1 for a status frame, 0 for a valid frame that says the mouse is not linked, -1 otherwise.
int ParseInfo(const std::vector<BYTE>& r, bool keyboard, int& percent, bool& charging) {
    if (r.size() < kData + 2 || r[0] != kReport) return -1;
    if ((USHORT)(r[4] | (r[5] << 8)) != kCmdDeviceInfo) return -1;
    const size_t len = r[3];
    if (kData + len >= r.size()) return -1;
    // While the mouse is off or asleep the receiver answers with the header only, a single 0xFF in
    // place of the model id and a zeroed data area (4D 01 01 01 00 09 00 00 FF 00 ...), so anything
    // shorter than the 14-byte device-info payload means "not linked" rather than "bad checksum".
    if (len < 14) return keyboard ? (len == 1 && r[kData] == 0xFF ? 0 : -1) : 0;
    if (r[kData + len] != Xor(r, 2, 7 + len)) return -1;
    if ((USHORT)(r[kData] | (r[kData + 1] << 8)) != kVid) return -1;
    if (keyboard && (len < 20 || (r[kData + 2] != 0x23 && r[kData + 2] != 0x25) || r[kData + 3] != 0x20))
        return -1;  // paired model 2023 = K87 V3, 2025 = G98 V3, same layout
    if (r[kData + 10] == 0) return 0;  // not linked: the mouse is off or asleep
    if (r[kData + 12] > 100) return -1;
    percent = r[kData + 12];
    charging = r[kData + 11] == 1;
    return 1;
}

struct KeyboardPoll {
    ULONGLONG nextAsk = 0;
    DeviceStatus status;
};
std::map<std::wstring, KeyboardPoll> g_keyboards;  // removed when the receiver disappears

int QueryInfo(HidDev& d, const HidColl& c, bool keyboard, int& percent, bool& charging) {
    // One deadline includes writes, retry delays and unrelated input reports, rather than giving
    // each retry a fresh second. This is an active query, so a silent collection gets at most 1 s.
    const ULONGLONG deadline = GetTickCount64() + 1000;
    for (int attempt = 0; attempt < 3; attempt++) {
        int left = (int)((LONGLONG)deadline - (LONGLONG)GetTickCount64());
        if (attempt) {
            if (left <= 150) break;
            Sleep(150);
            left = (int)((LONGLONG)deadline - (LONGLONG)GetTickCount64());
        }
        if (left <= 0) break;
        std::vector<BYTE> req(c.outLen(), 0);
        req[0] = kReport;
        req[1] = 0x01;
        req[2] = 0x01;
        req[4] = (BYTE)(kCmdDeviceInfo & 0xFF);
        req[5] = (BYTE)(kCmdDeviceInfo >> 8);
        req[kData] = Xor(req, 2, 7);
        if (!d.Write(req, std::min(left, 250))) continue;
        const ULONGLONG end = std::min(deadline, GetTickCount64() + 250);
        std::vector<BYTE> r;
        while ((left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64())) > 0) {
            if (d.Read(r, left) < 0) break;
            int state = ParseInfo(r, keyboard, percent, charging);
            if (state >= 0) return state;
        }
    }
    return -1;
}

}  // namespace

void PollMchoseModern(PollContext& ctx) {
    std::set<std::wstring> present;
    for (const HidColl& c : ctx.colls)
        if (c.vid == kVid && c.pid == 0x1015) present.insert(c.path);
    for (auto it = g_keyboards.begin(); it != g_keyboards.end();)
        it = present.count(it->first) ? std::next(it) : g_keyboards.erase(it);
    for (const Target& t : kTargets) {
        if (ctx.IsClaimed(kVid, t.pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, t.pid, [&t](const HidColl& c) {
                 if (t.keyboard)
                     return c.page() == 0xFF80 && c.usage() == 1 && c.outLen() == 64 && c.inLen() == 64;
                 return (c.page() == 0xFF01 || c.page() == 0xFF0B) && c.outLen() >= 64 && c.inLen() >= 21;
             })) {
            if (t.keyboard) {
                auto it = g_keyboards.find(c->path);
                if (it != g_keyboards.end() && GetTickCount64() < it->second.nextAsk) {
                    ctx.Add(it->second.status, kVid, t.pid);
                    break;
                }
            }
            HidDev d;
            if (!d.Open(*c)) continue;
            d.Flush();
            int percent = -1;
            bool charging = false;
            int state = QueryInfo(d, *c, t.keyboard, percent, charging);
            if (state < 0 && !t.keyboard) continue;
            DeviceStatus s;
            s.key = L"mchose:" + Hex4(kVid) + L":" + Hex4(t.pid);
            s.name = HidProduct(*c);
            if (s.name.empty()) s.name = t.keyboard ? L"MCHOSE keyboard" : L"MCHOSE mouse";
            if (t.keyboard && s.name.size() > 5 && s.name.compare(s.name.size() - 5, 5, L" 2.4G") == 0)
                s.name.resize(s.name.size() - 5);
            s.kind = t.keyboard ? DeviceKind::Keyboard : DeviceKind::Mouse;
            s.via = t.via;
            s.graceSec = 1800;
            if (state == 1) {
                s.percent = Clamp100(percent);
                s.charging = charging;
            } else {
                s.asleep = true;
            }
            if (t.keyboard) g_keyboards[c->path] = { GetTickCount64() + 3 * 60 * 1000, s };
            ctx.Add(s, kVid, t.pid);
            break;
        }
    }
}

}

void PollMchoseModern(PollContext& ctx) { wb_driver_mchose_modern::PollMchoseModern(ctx); }
namespace wb_driver_mchose_v9pro {
// MCHOSE first-generation wireless headsets (V9 / V9 PRO / S9 PRO / G9 PRO / X9) on their 2.4 GHz
// dongle, VID 291D PID 385D (Sonix/CMedia "BLK" protocol; the dongle enumerates as a USB audio card
// with a vendor HID interface). The V9 PRO dongle answers on the FF90:0001 collection (65-byte
// reports, report id 0x55):
//   request (64 bytes with the report id): [55][65][01][00 x61]  (read-only battery query)
//   reply:   [55][65][level][state] with state 2 = discharging, 3 = charging, 4 = full,
//            26 (0x1A) = headset off/asleep; the headset also pushes the same frame shape
//            (report id 0x55, byte 1 = 0x65) as an unsolicited battery notification.
// Protocol from MCHOSE's own M HUB web driver (cdn.mchose.com.cn customPage/prod/assets
// main-DIt5vAcV.js: AUDIO_PROTOCOL_PROFILE.BLK, BLK_BATTERY_REPORT_ID = 85,
// BLK_BATTERY_COMMAND_ID = 101, audio.blk.readBattery, parseBatteryResponse), registered there for
// "MCHOSE V9 PRO--10525--14429" (10525 = 0x291D, 14429 = 0x385D). Confirmed on a real MCHOSE V9 PRO
// dongle: the FF90 collection answered 55 65 28 02 = 40%, discharging. Headset firmware 0024 / dongle firmware
// 0012 sends state 0 on battery: 55 65 28 00 while M HUB showed 40%.
// The dongle sometimes lets a query go unanswered, and with the headset off it sends 55 0A instead (as the
// X9 / V9 Turbo+ dongles do, see wb_driver_hub_5565_headsets). Either way the dongle is still there: the
// entry is kept as asleep with its last value, so the 2.4 GHz connection stays listed after the grace
// period while the headset is idle or on its cable. One query is resent before giving up.
namespace {

constexpr USHORT kVid = 0x291D;
constexpr USHORT kPid = 0x385D;
constexpr BYTE kReportId = 0x55;
constexpr BYTE kReadBattery = 0x65;
constexpr BYTE kStateUnset = 0;  // on battery, on some firmware
constexpr BYTE kStateDischarge = 2;
constexpr BYTE kStateCharging = 3;
constexpr BYTE kStateFull = 4;
constexpr BYTE kStateSleep = 26;
constexpr BYTE kHeadsetOff = 0x0A;  // 55 0A: headset off

enum class Reply { None, Off, Level };

// One input report (r[0] = report ID) carrying the BLK battery frame, queried or pushed.
Reply ParseBattery(const std::vector<BYTE>& r, int& percent, bool& charging) {
    if (r.size() >= 2 && r[0] == kReportId && r[1] == kHeadsetOff) return Reply::Off;
    if (r.size() < 4 || r[0] != kReportId || r[1] != kReadBattery) return Reply::None;
    const BYTE state = r[3];
    if (state == kStateSleep) return Reply::Off;
    const bool unset = state == kStateUnset && r[2] >= 1;
    if (!unset && state != kStateDischarge && state != kStateCharging && state != kStateFull) return Reply::None;
    if (r[2] > 100) return Reply::None;
    percent = r[2];
    charging = state == kStateCharging;
    return Reply::Level;
}

// Reply::None with `opened` set means the dongle is there but did not answer.
Reply QueryBattery(const HidColl& c, int& percent, bool& charging, bool& opened) {
    HidDev d;
    opened = d.Open(c);
    if (!opened) return Reply::None;
    for (int attempt = 0; attempt < 2; attempt++) {
        d.Flush();
        if (!d.Write({kReportId, kReadBattery, 0x01})) return Reply::None;  // zero-padded to 64 bytes
        std::vector<BYTE> r;
        ULONGLONG end = GetTickCount64() + 1000;
        while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
            int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
            if (d.Read(r, left) < 0) break;
            Reply got = ParseBattery(r, percent, charging);
            if (got != Reply::None) return got;
        }
    }
    return Reply::None;
}

}  // namespace

void PollMchoseV9Pro(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kPid)) return;
    for (const HidColl* c : ctx.Find(kVid, kPid, [](const HidColl& c) {
             return c.page() == 0xFF90 && c.usage() == 0x0001 && c.outLen() >= 64 && c.inLen() >= 64;
         })) {
        int pct = -1;
        bool chg = false, opened = false;
        Reply got = QueryBattery(*c, pct, chg, opened);
        if (!opened) continue;

        DeviceStatus s;
        s.key = L"mchose:v9pro1";
        s.name = HidProduct(*c);
        if (s.name.empty()) s.name = L"MCHOSE V9 PRO";
        s.kind = DeviceKind::Headset;
        s.via = L"2.4 GHz receiver";
        if (got != Reply::Level) {
            s.asleep = true;  // headset off, asleep or not answering this time: keep the last value
        } else {
            s.percent = pct;
            s.charging = chg;
        }
        s.graceSec = 1800;
        ctx.Add(s, kVid, kPid);
        break;
    }
}

}

void PollMchoseV9Pro(PollContext& ctx) { wb_driver_mchose_v9pro::PollMchoseV9Pro(ctx); }
namespace wb_driver_misc_mice {
// Smaller mouse brands, each with a community-documented battery protocol:
//  * Motospeed X6 and other mice on Realtek receivers (VID 0BDA, interface 4): output report B5 [06],
//    reply report B4, byte 20 = level (+128 while charging). The cable (FFF1) reports no battery.
//    From github.com/Jacobz888/LGSTrayBattery-MotospeedX6.
//  * Xenta receivers (Delux M900 Pro, Attack Shark X6 / X8 / X11 / G3 Pro / V3 Pro / V6, ..., Inphic; VID 1D57):
//    the receiver broadcasts input report 03 on usage page 000A every ~2 s: [03][model][40 or 41][state]
//    [percent], state 2 = full, 3 = charging (percent frozen). From github.com/AeonArcHQ/omarchy-delux-m900.
//    The "2.4G 8K HS Receiver" variant of FA65 sends the same frames on FF00:0001 ("03 08 40 01 41" = 65% on
//    battery, read from an Attack Shark X8 Pro).
//    The collection is push-only (no output or feature report), so it is opened read-only: a read/write
//    open fails while a vendor app holds it without sharing write access.
//  * Ajazz AJ179 family (receiver 249A:5C2F, cables 248A:5C2E / 5D2E / 5E2E, interface 2): unnumbered
//    32-byte report, command 10 (device info, answered by the receiver): reply [10][00 = ok]...,
//    [4..7] model id, [12] charging, [13] percent, [14] mouse connected (receiver), [31] = sum([4..30]).
//    From github.com/Rockeyxx/aj179-linux (docs/PROTOCOL.md).
//  * AJAZZ AJ-series mice on the SONiX vendor id 3151 (AJ159 PRO receiver 402D, verified upstream;
//    AJ159 APEX 8K receiver 5007, verified by ajazz-control-center). The dongle exposes a 65-byte
//    feature collection on usage page FFFF / usage 02. A SET_FEATURE status poll (report 0x00, opcode
//    0xF7, zero payload) brings the 2.4 GHz telemetry link up; ~30 ms later GET_FEATURE report 0x05
//    carries the charge in byte 3 (0..100). A frame with a non-zero byte 1 or 2 is transient reconnect
//    garbage and is rejected. From github.com/Aiacos/ajazz-control-center (docs/protocols/mouse/aj_series.md).
//  * YJX-CHIP mice (receiver A8A5:2255, cable A8A4:2255), sold by many brands: SMAILWOLF RS7, MCHOSE G7,
//    AJAZZ AJ139 V2 MC, ... Collection FF01:0010, unnumbered 64-byte reports: request [55][30][A5]..., reply
//    [AA][30]..., [8] percent, [9] non-zero on USB power. A sleeping mouse doesn't answer.
//    From github.com/ryan-mant/AreYouLowBattery (docs/protocol-yjx-a8a5.md, read on an RS7),
//    github.com/werquess/ajazz-aj139-macos (PROTOCOL.md) and HaloBattery issue #8 (read on a G7).
//    Receivers that number these reports F0 (SMAILWOLF RS6, EWEADN E9, E11 and X23 SE) answer a constant 100%,
//    also while charging (ferloom/Wireless-Device-Battery-Monitor PR #816, BatteryHub issue #5116), so they
//    aren't asked. The SMAILWOLF M3 series has the same collections.
namespace {

template <class Match>
bool ReadUntil(HidDev& d, std::vector<BYTE>& r, int timeoutMs, Match match) {
    ULONGLONG end = GetTickCount64() + timeoutMs;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (d.Read(r, left) < 0) return false;
        if (match(r)) return true;
    }
    return false;
}

void PollMotospeed(PollContext& ctx) {
    for (USHORT pid : { (USHORT)0xFFE0, (USHORT)0xFFE1, (USHORT)0xFFE5, (USHORT)0xFFE6, (USHORT)0xFFE7, (USHORT)0xFFF2, (USHORT)0xFFF1 }) {
        if (ctx.IsClaimed(0x0BDA, pid)) continue;
        for (const HidColl* c : ctx.Find(0x0BDA, pid, [](const HidColl& c) { return c.iface == 4 && c.outLen() >= 21; })) {
            DeviceStatus s;
            s.key = L"motospeed:" + Hex4(pid);
            const bool other = pid == 0xFFE6 || pid == 0xFFE7;  // other mice on the same receiver, untested
            s.name = pid == 0xFFE6 ? L"L7 Mix 8K" : pid == 0xFFE7 ? L"AGM535R" : L"Motospeed X6";
            s.kind = DeviceKind::Mouse;
            if (pid == 0xFFF1) {  // plugged in: charging, no battery reading over the cable
                s.via = L"USB cable";
                s.charging = true;
                ctx.Add(s, 0x0BDA, pid);
                break;
            }
            HidDev d;
            if (!d.Open(*c)) continue;
            d.Flush();
            if (!d.Write({ 0xB5, 0x06 })) continue;
            std::vector<BYTE> r;
            if (!ReadUntil(d, r, 1500, [](const std::vector<BYTE>& r) { return r.size() > 20 && r[0] == 0xB4; })) continue;
            int raw = r[20];
            if (other && ((raw & 0x7F) < 1 || (raw & 0x7F) > 100)) continue;
            s.via = L"2.4 GHz receiver";
            s.charging = raw >= 128;
            s.percent = Clamp100(s.charging ? raw - 128 : raw);
            ctx.Add(s, 0x0BDA, pid);
            break;
        }
    }
}

// Xenta receiver (1D57:FA60, FA61, FA65; cable FA55 / 2155 / 212C), used by Delux, Attack Shark and Inphic mice.
// The receiver broadcasts [03][model][event][state][level] every ~2 s; nothing is sent to it. The handle
// stays open between polls so these frames queue up. A reading counts once two frames agree, because
// every link-up starts with a false 100% (github.com/qu1ncky/BatteryTray, XentaReceiverProvider).
struct XentaModel { BYTE code; const wchar_t* name; bool tens; };
const XentaModel kXentaModels[] = {
    // Inphic HUB model table (hub.inphic.cn); 73 was read from an IN10 MAX on 1D57:FA65.
    { 0x73, L"Inphic IN10R MAX", false },
    { 0x74, L"Inphic IN10 MAX", false },
    { 0x3D, L"Delux M900 Pro", false },
    { 0x30, L"Delux M900 Pro", false },
    { 0x50, L"Delux M900 Pro", false },
    { 0x55, L"Attack Shark X11", false },
    // X11 SE / Pro and the X8 family: model codes from BatteryTray's Xenta table (src/providers/xenta.rs).
    { 0x07, L"Attack Shark X11 SE", false },
    { 0xBE, L"Attack Shark X11 Pro", false },
    { 0x02, L"Attack Shark X8 SE", false },
    { 0x06, L"Attack Shark X8 Plus", false },
    { 0x08, L"Attack Shark X8 Pro", false },
    { 0x4E, L"Attack Shark X3 Max", false },
    { 0xE5, L"Attack Shark V3 Pro", false },
    { 0x24, L"Attack Shark V6", false },
    // "03 0E 40 01 4F" on 1D57:FA60, "03 0E 40 03 51" on the cable 1D57:212C.
    { 0x0E, L"Attack Shark G3 Pro", false },
    { 0x10, L"Attack Shark X6 / R1", true },  // level reported in tens (0-10)
    { 0xB3, L"Press Play Atlas", true },
    // IO Nova SE: 03 47 40 01 64 on its dongle, the same frames on its own cable 1D57:2015 (USB captures).
    { 0x47, L"IO Nova SE", false },
};

bool IsXentaCollection(const HidColl& c) {
    if (c.page() == 0x000A) return c.inLen() >= 5;
    return c.pid == 0xFA65 && c.page() == 0xFF00 && c.usage() == 0x0001 && c.inLen() == 5 && c.outLen() == 0;
}

bool IsXentaFrame(const std::vector<BYTE>& r) {
    return r.size() >= 5 && r[0] == 0x03 && (r[2] == 0x40 || r[2] == 0x41);
}

struct XentaListener {
    std::unique_ptr<HidDev> dev;
    std::vector<BYTE> last, prev;  // the two most recent battery frames
    ULONGLONG lastFrameAt = 0;
};
std::map<std::wstring, XentaListener> g_xenta;  // by collection path

void PollXenta(PollContext& ctx) {
    // 2015: the IO Nova SE on its USB cable, which sends the receiver's frames itself (interface 2, 000A).
    // 212C: the Attack Shark G3 Pro on its USB cable (interface 2, 000A, level frozen while charging).
    const USHORT pids[] = { 0xFA60, 0xFA61, 0xFA65, 0xFA55, 0x2155, 0x2015, 0x212C };
    std::set<std::wstring> present;
    for (USHORT pid : pids) {
        if (ctx.IsClaimed(0x1D57, pid)) continue;
        for (const HidColl* c : ctx.Find(0x1D57, pid, IsXentaCollection)) {
            present.insert(c->path);
            XentaListener& l = g_xenta[c->path];
            bool fresh = !l.dev;
            if (fresh) {
                l.dev = std::make_unique<HidDev>();
                if (!l.dev->OpenReadOnly(*c)) { g_xenta.erase(c->path); continue; }
            }
            // Take everything queued since the last poll; a new listener waits for two frames. The time limit
            // also applies to a collection that keeps sending reports.
            const ULONGLONG until = GetTickCount64() + (fresh ? 5000 : 1000);
            std::vector<BYTE> r;
            int got = 0;
            while (true) {
                LONGLONG left = (LONGLONG)until - (LONGLONG)GetTickCount64();
                if (left <= 0) break;
                int n = l.dev->Read(r, fresh && got < 2 ? (int)left : (int)std::min<LONGLONG>(30, left));
                if (n == HidDev::kReadError) {  // e.g. replugged: reopened at the next poll
                    l.dev.reset();
                    break;
                }
                if (n < 5) break;
                if (!IsXentaFrame(r)) continue;
                l.prev = l.last;
                l.last.assign(r.begin(), r.begin() + 5);
                l.lastFrameAt = GetTickCount64();
                got++;
            }
            if (l.last.empty() || GetTickCount64() - l.lastFrameAt > 15000) continue;  // mouse off: no frames
            bool cable = pid == 0xFA55 || pid == 0x2155 || pid == 0x2015 || pid == 0x212C;
            BYTE code = l.last[1], st = l.last[3], level = l.last[4];
            const XentaModel* model = nullptr;
            for (const auto& m : kXentaModels)
                if (m.code == code) model = &m;
            DeviceStatus s;
            s.key = L"xenta:" + Hex4(pid);
            s.name = model ? model->name : L"Wireless mouse";
            s.kind = DeviceKind::Mouse;
            s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
            bool agreed = l.prev == l.last;
            if (pid == 0xFA65 && (code == 0x30 || code == 0x50)) {  // Delux reports its level while charging
                if (st == 0x02) s.percent = 100;
                else if (st == 0x03) {
                    s.charging = true;
                    if (level <= 100) s.percent = level;
                } else if (agreed && st == 0x01 && level >= 1 && level <= 100) {
                    s.percent = level;
                }
            } else if (cable || st == 0x02 || st == 0x03) {
                s.charging = true;  // the level is frozen on external power
                if (st == 0x02 && !cable) s.percent = 100;
                if (pid == 0x2015 && level >= 1 && level <= 100) s.percent = level;  // sent by the mouse itself
            } else if (agreed) {
                if (model && model->tens) {
                    if (level >= 1 && level <= 10) s.percent = level * 10;
                } else if (st == 0x01 && level >= 1 && level <= 100) {
                    s.percent = level;
                }
            }
            if (s.percent < 0 && !s.charging) s.asleep = true;  // shown with the last known value
            ctx.Add(s, 0x1D57, pid);
            break;
        }
    }
    for (auto it = g_xenta.begin(); it != g_xenta.end();)  // forget receivers that were unplugged
        it = present.count(it->first) ? std::next(it) : g_xenta.erase(it);
}

void PollAjazz(PollContext& ctx) {
    const std::pair<USHORT, USHORT> products[] = { { 0x249A, 0x5C2F }, { 0x248A, 0x5C2E }, { 0x248A, 0x5D2E }, { 0x248A, 0x5E2E } };
    for (auto [vid, pid] : products) {
        if (ctx.IsClaimed(vid, pid)) continue;
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) { return c.iface == 2 && c.outLen() == 33 && c.inLen() == 33; })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            d.Flush();
            if (!d.Write({ 0x00, 0x10 })) continue;  // report id 0, command 10, zero payload (checksum 0)
            std::vector<BYTE> r;
            bool ok = ReadUntil(d, r, 1500, [](const std::vector<BYTE>& r) {
                if (r.size() < 32 || r[0] != 0x10 || r[1] != 0x00) return false;
                unsigned sum = 0;
                for (int i = 4; i <= 30; i++) sum += r[i];
                return (BYTE)sum == r[31];
            });
            if (!ok || r[13] > 100) continue;
            DeviceStatus s;
            s.key = L"ajazz:" + Hex4(vid) + L":" + Hex4(pid);
            std::string model;
            for (int i = 4; i < 8 && r[i] >= 0x20 && r[i] < 0x7F; i++) model += (char)r[i];
            s.name = model.size() == 4 && model[0] == 'M' ? L"Ajazz AJ" + std::wstring(model.begin() + 1, model.end()) : L"Ajazz mouse";
            s.kind = DeviceKind::Mouse;
            bool receiver = vid == 0x249A;
            s.via = receiver ? L"2.4 GHz receiver" : L"USB cable";
            s.connected = !receiver || r[14] != 0;
            s.charging = r[12] != 0;
            if (s.connected) s.percent = r[13];
            ctx.Add(s, vid, pid);
            break;
        }
    }
}

void PollAjazzAjSeries(PollContext& ctx) {
    for (USHORT pid : { (USHORT)0x402D, (USHORT)0x5007 }) {
        if (ctx.IsClaimed(0x3151, pid)) continue;
        for (const HidColl* c : ctx.Find(0x3151, pid, [](const HidColl& c) {
                 return c.page() == 0xFFFF && c.usage() == 0x02 && c.featLen() >= 65;
             })) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            std::vector<BYTE> req(c->featLen(), 0);
            req[0] = 0x00;  // unnumbered report
            req[1] = 0xF7;  // status poll: brings the 2.4 GHz telemetry link up
            if (!d.SetFeature(req)) continue;
            Sleep(30);
            std::vector<BYTE> r;
            if (!d.GetFeature(0x05, r) || r.size() < 4) continue;
            if (r[0] != 0x05 || r[1] != 0 || r[2] != 0) continue;  // malformed / reconnect frame
            int pct = r[3];
            if (pct > 100) continue;
            DeviceStatus s;
            s.key = L"ajazzaj:" + Hex4(0x3151) + L":" + Hex4(pid);
            s.name = HidProduct(*c);
            if (s.name.empty()) s.name = L"AJAZZ mouse";
            s.kind = DeviceKind::Mouse;
            s.via = L"2.4 GHz receiver";
            s.connected = pct > 0;  // 0 means the link is up but the mouse is off
            if (s.connected) s.percent = pct;
            ctx.Add(s, 0x3151, pid);
            break;
        }
    }
}

bool ReadYjx(const HidColl& c, int& percent, bool& charging) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    std::vector<BYTE> r;
    auto ask = [&](std::initializer_list<BYTE> request) {
        return d.Write(request) && ReadUntil(d, r, 700, [](const std::vector<BYTE>& r) {
            return r.size() > 9 && r[0] == 0xAA && r[1] == 0x30 && r[8] <= 100;
        });
    };
    // The first form was answered by an RS7 and a G7, the second one by an RS7 and an AJ139 V2 MC.
    if (!ask({ 0x00, 0x55, 0x30, 0xA5, 0x0B, 0x2E, 0x01, 0x01, 0x01 }) && !ask({ 0x00, 0x55, 0x30, 0xA5, 0x2E, 0x2E })) return false;
    percent = r[8];
    charging = r[9] != 0;
    return true;
}

void PollYjx(PollContext& ctx) {
    constexpr USHORT kReceiverVid = 0xA8A5, kCableVid = 0xA8A4, kPid = 0x2255;
    auto find = [&ctx](USHORT vid) {
        return ctx.Find(vid, kPid, [](const HidColl& c) {
            // 65 = unnumbered reports; the F0 ones are 64 bytes long.
            return c.page() == 0xFF01 && c.usage() == 0x0010 && c.outLen() == 65 && c.inLen() == 65;
        });
    };
    // The receiver goes first: an AJ139 can report 100% as soon as its cable is plugged in.
    std::vector<const HidColl*> colls = find(kReceiverVid);
    const std::vector<const HidColl*> cables = find(kCableVid);
    colls.insert(colls.end(), cables.begin(), cables.end());
    for (const HidColl* c : colls) {
        const bool receiver = c->vid == kReceiverVid;
        int percent;
        bool charging;
        if (!ReadYjx(*c, percent, charging)) continue;
        const bool off = receiver && percent == 0;
        if (off && !cables.empty()) continue;
        DeviceStatus s;
        s.key = L"yjx:" + Hex4(kPid);  // one entry for the receiver and the cable
        s.name = HidProduct(*c);
        if (s.name.empty() || _wcsicmp(s.name.c_str(), L"USB Receiver") == 0 || _wcsicmp(s.name.c_str(), L"USB Mouse") == 0)
            s.name = L"Wireless mouse";
        s.kind = DeviceKind::Mouse;
        s.via = receiver ? L"2.4 GHz receiver" : L"USB cable";
        s.graceSec = 1800;
        s.connected = !off;
        if (s.connected) s.percent = percent;
        s.charging = charging || !cables.empty();
        ctx.Add(s, c->vid, c->pid);
        break;
    }
}

}  // namespace

void PollMiscMice(PollContext& ctx) {
    PollMotospeed(ctx);
    PollXenta(ctx);
    PollAjazz(ctx);
    PollAjazzAjSeries(ctx);
    PollYjx(ctx);
}

}

void PollMiscMice(PollContext& ctx) { wb_driver_misc_mice::PollMiscMice(ctx); }

namespace wb_driver_ml903_nearlink {
// Thunderobot ML903 mouse on its NearLink receiver (369B:0024, read on hardware by BatteryHub; 0114 and 0134 are
// untested). Vendor collection FFA0:0002, 64-byte reports:
//   request  A0 02 00 ...
//   reply    A1 02 ... [20] 02 25 [level %]
void PollMl903Nearlink(PollContext& ctx) {
    constexpr USHORT kVid = 0x369B;
    for (USHORT pid : { (USHORT)0x0024, (USHORT)0x0114, (USHORT)0x0134 }) {
        if (ctx.IsClaimed(kVid, pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, pid, [](const HidColl& c) {
                 return c.page() == 0xFFA0 && c.usage() == 0x0002 && c.inLen() == 64 && c.outLen() == 64;
             })) {
            DeviceStatus s;
            s.key = L"thunderobot:" + Hex4(pid);
            s.name = L"Thunderobot ML903";
            s.kind = DeviceKind::Mouse;
            s.via = L"NearLink receiver";
            s.graceSec = 1800;
            HidDev d;
            s.asleep = !d.Open(*c) || !AskHid(d, { 0xA0, 0x02 }, 1000, [&](const std::vector<BYTE>& r) {
                if (r.size() != 64 || r[0] != 0xA1 || r[1] != 0x02 || r[20] != 0x02 || r[21] != 0x25 || r[22] > 100)
                    return false;
                s.percent = r[22];
                return true;
            });
            ctx.Add(s, kVid, pid);
            break;
        }
    }
}

}

void PollMl903Nearlink(PollContext& ctx) { wb_driver_ml903_nearlink::PollMl903Nearlink(ctx); }
namespace wb_driver_msi {
// MSI wireless mice on their 2.4 GHz dongles.
//
// Protocol (taken from MSI Center's own Gaming Gear module, checked against real mice):
//   Output report (report ID 0, 64-byte payload zero-padded): [00][0F 20 00 ...]
//   Input reply (after stripping the leading 0 report ID):
//     [0] = 0F, [1] = 20, [14] = battery: bit 7 = charging, bits 0..6 = percent (0..100)
// A level of 0 while not charging is treated as "asleep" and the last known value is kept: MSI
// Center's log shows readings of 0 between normal ones, most likely while the mouse is off or asleep.
// MSI Center also sends 41 80 ("remote control") first. That switches the mouse into a software
// control mode, so it is deliberately not sent here: the 0F 20 query is enough.
// Unknown requests are answered with FF AA 00 00 plus an echo of the request, so a dongle that is
// never asked (see the passive GM41 below) stays silent.
//
// VERSA 300 ELITE WIRELESS (0DB0:9E22) and CLUTCH GM31 Lightweight Wireless (receiver 0DB0:0D3C,
// USB cable 0DB0:0D3B) both answer the query above, on collection FF0D:00B0 and FF00:0001.
// The GM31 was confirmed against MSI Center on a live mouse: the pushed frame
// 0F 20 00 00 23 05 7A 91 00 00 00 00 05 80 56 xx reads 0x56 = 86 %, the level MSI Center shows.
//
// CLUTCH GM41 Lightweight Wireless (receiver 0DB0:0D4C, USB cable 0DB0:0D4B) has no query: its
// collection (FF10:0006) only pushes A0 <raw> 07 <flags> 94 00 94 while the mouse moves, and <raw>
// falls as the battery drains. Sources: DARL0K/Wireless-Device-Battery-Monitor PR #1 and
// liamgibsonn/mouse-protocol PR #1 (USBPcap captures of MSI Center), so both GM41 ids and the
// cable ids here are untested.
namespace {

constexpr USHORT kMsiVid = 0x0DB0;

// Query: the dongle is asked for a status frame. Passive: the dongle pushes and cannot be asked.
enum class Mode { Query, Passive };

struct Model {
    USHORT pid;
    bool cable;
    Mode mode;
    USHORT page;
    USHORT usage;
    const wchar_t* name;
};

const Model kModels[] = {
    { 0x9E22, false, Mode::Query,   0xFF0D, 0x00B0, L"MSI VERSA 300 ELITE WIRELESS" },
    { 0x0D3C, false, Mode::Query,   0xFF00, 0x0001, L"MSI Clutch GM31 Lightweight Wireless" },
    { 0x0D3B, true,  Mode::Query,   0xFF00, 0x0001, L"MSI Clutch GM31 Lightweight Wireless" },
    { 0x0D4C, false, Mode::Passive, 0xFF10, 0x0006, L"MSI Clutch GM41 Lightweight Wireless" },
    { 0x0D4B, true,  Mode::Passive, 0xFF10, 0x0006, L"MSI Clutch GM41 Lightweight Wireless" },
};

bool Matches(const Model& m, const HidColl& c) {
    if (c.iface != 1 || c.page() != m.page || c.usage() != m.usage) return false;
    return m.mode == Mode::Query ? c.outLen() >= 65 && c.inLen() >= 65 : c.inLen() >= 7;
}

bool QueryStatus(const HidColl& c, int& percent, bool& charging) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    if (!d.Write({ 0x00, 0x0F, 0x20 })) return false;

    std::vector<BYTE> r;
    ULONGLONG end = GetTickCount64() + 1000;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        int n = d.Read(r, left);
        if (n < 0) break;
        if (n >= 15 && r[0] == 0x0F && r[1] == 0x20) {
            int level = r[14] & 0x7F;
            if (level > 100) return false;
            percent = level;
            charging = (r[14] & 0x80) != 0;
            return true;
        }
    }
    return false;
}

// Linear fit through (0x4D, 57 %), (0x48, 54 %) and (0x45, 53 %): about 0.51 % per step.
int Gm41RawToPercent(int raw) { return Clamp100((raw * 51 + 1760 + 50) / 100); }

std::wstring Hex2(BYTE v) {
    const wchar_t* d = L"0123456789ABCDEF";
    return { d[v >> 4], d[v & 15] };
}

// The GM41 only reports while the mouse is moving, so this listens longer than a query waits;
// a sleeping mouse simply yields nothing and the app keeps its last value.
bool ListenGm41(const HidColl& c, int& percent, int& raw, BYTE& flags) {
    HidDev d;
    if (!d.OpenReadOnly(c)) return false;

    std::vector<BYTE> r;
    ULONGLONG end = GetTickCount64() + 2000;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        int n = d.Read(r, left);
        if (n < 0) break;
        if (n < 7 || r[0] != 0xA0 || r[2] != 0x07) continue;
        raw = r[1];
        flags = r[3];
        percent = Gm41RawToPercent(raw);
        return true;
    }
    return false;
}

}  // namespace

void PollMsi(PollContext& ctx) {
    if (ctx.IsClaimed(kMsiVid, 0x9E22)) return;
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(kMsiVid, m.pid)) continue;
        for (const HidColl* c : ctx.Find(kMsiVid, m.pid, [&m](const HidColl& c) { return Matches(m, c); })) {
            int pct = -1;
            int raw = 0;
            BYTE flags = 0;
            bool chg = false;
            bool ok = m.mode == Mode::Query ? QueryStatus(*c, pct, chg) : ListenGm41(*c, pct, raw, flags);
            if (!ok) break;

            DeviceStatus s;
            s.key = L"msi:" + Hex4(m.pid);
            s.name = m.name;  // the Clutch dongles report a serial number as their product string
            s.kind = DeviceKind::Mouse;
            s.via = m.cable ? L"USB cable" : L"2.4 GHz receiver";
            if (m.mode == Mode::Passive) s.detailText = L"approximate (raw 0x" + Hex2((BYTE)raw) + L", flags 0x" + Hex2(flags) + L")";
            if (pct == 0 && !chg) {
                s.asleep = true;
            } else {
                s.percent = pct;
                s.charging = chg;
            }
            s.graceSec = 1800;
            ctx.Add(s, kMsiVid, m.pid);
            break;
        }
    }
}

}

void PollMsi(PollContext& ctx) { wb_driver_msi::PollMsi(ctx); }
namespace wb_driver_ninjutso {
// Ninjutso mice:
//  * Sora V2, on its 1K receiver (1915:AE1C) or the USB cable (1915:AE11): NinjaForce bundled
//    out/renderer/assets/createSoraV2-DL6g5ddD.js, createSorav2.readState(). Feature report 05,
//    command 15: [9] battery (0 means 100%), [10] charging, [12] online. Indices include the report ID,
//    as in WebHID's returned DataView. On the cable the same query answers with [12] = 0 (tested on a
//    Sora V2), so the mouse counts as connected there, as with the Sprime PM1.
//    The "0 means 100%" rule is applied on the cable too; a full battery on the cable has not been captured yet.
//    The Sora V2 8K (1915:AE8A, AE8C, AE12, AE14, AE16, untested) shows the same FFA0:0001
//    collection. Which of its ids are cables is not known, so a set charging flag also counts as connected.
//  * Ten / Ten Air (093A:EB01 receiver, 093A:E020 USB cable): NinjaForce (https://www.ninjaforce.co/)
//    and https://github.com/DrStopor/ninjutso-battery-tray. Feature report 06 (16 bytes) on
//    FF01:0001; commands 0x13 (online), 0x12 (battery %), 0x11 (charging), value at byte 8.
//    Verified on Ninjutso Ten Air (093A:EB01 and 093A:E020).
//  * Sora V3 (093A:EB02 receiver, 093A:E010 USB cable): the same feature report 06 commands. HaloBattery
//    (docs/protocols.md, "Ninjutso Sora V3") had both connections checked by an owner against NinjaForce.
//    NinjaForce asks 0x13 (online) on the receivers only, so the cable is not asked. Untested here.
namespace {

bool QueryTen(HidDev& d, BYTE cmd, BYTE& value) {
    std::vector<BYTE> q(16, 0), r;
    q[0] = 0x06;
    q[1] = cmd;
    q[4] = 1;
    if (!d.SetFeature(q)) return false;
    for (int attempt = 0; attempt < 3; ++attempt) {
        Sleep(30);
        if (d.GetFeature(0x06, r) && r.size() == 16 && r[0] == 0x06 && r[1] == cmd) {
            value = r[8];
            return true;
        }
    }
    return false;
}

void PollTen(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(0x093A)) {
        const bool soraV3 = pid == 0xEB02 || pid == 0xE010;
        const bool cable = pid == 0xE020 || pid == 0xE010;
        if (pid != 0xEB01 && pid != 0xE020 && !soraV3) continue;
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) {
                 return c.page() == 0xFF01 && c.usage() == 1 && c.featLen() == 16;
             })) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            BYTE online = 0, percent = 0, charging = 0;
            if (pid != 0xE010 && (!QueryTen(d, 0x13, online) || online != 1)) continue;
            if (!QueryTen(d, 0x12, percent) || percent > 100 || !QueryTen(d, 0x11, charging)) continue;
            DeviceStatus s;
            s.key = L"ninjutso-ten:" + Hex4(pid);
            s.name = HidProduct(*c);
            if (s.name.empty()) s.name = soraV3 ? L"Ninjutso Sora V3" : L"Ninjutso Ten / Ten Air";
            s.kind = DeviceKind::Mouse;
            s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
            s.percent = percent;
            s.charging = charging != 0;
            ctx.Add(s, vid, pid);
            break;
        }
    }
}

}  // namespace

void PollNinjutso(PollContext& ctx) {
    constexpr USHORT vid = 0x1915, receiverPid = 0xAE1C, cablePid = 0xAE11;
    for (USHORT pid : { receiverPid, cablePid, (USHORT)0xAE8A, (USHORT)0xAE8C, (USHORT)0xAE12, (USHORT)0xAE14, (USHORT)0xAE16 }) {
        const bool is8k = pid != receiverPid && pid != cablePid;
        if (ctx.IsClaimed(vid, pid)) continue;
        bool cable = pid == cablePid;
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) {
                 return c.page() == 0xFFA0 && c.usage() == 1 && c.featLen() >= 32;
             })) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            std::vector<BYTE> req(32, 0);
            req[0] = 0x05;
            req[1] = 0x15;
            req[4] = 1;
            DeviceStatus s;
            bool answered = false;
            for (int attempt = 0; attempt < 4; ++attempt) {
                if (attempt) Sleep(90);
                if (!d.SetFeature(req)) break;
                Sleep(15);
                std::vector<BYTE> r;
                if (!d.GetFeature(0x05, r) || r.size() < 13 || r[0] != 0x05 || r[1] != 0x15 || r[9] > 100) continue;
                answered = true;
                s.connected = cable || r[12] != 0 || (is8k && r[10] != 0);
                s.percent = s.connected ? (r[9] == 0 ? 100 : r[9]) : -1;
                s.charging = s.connected && r[10] != 0;
                if (s.connected) break;
            }
            if (!answered) continue;
            s.key = L"ninjutso:" + Hex4(vid) + L":" + Hex4(pid);
            s.name = is8k ? L"Ninjutso Sora V2 8K" : L"Ninjutso Sora V2";
            s.kind = DeviceKind::Mouse;
            s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
            ctx.Add(s, vid, pid);
            break;
        }
    }
    PollTen(ctx);
}

}

void PollNinjutso(PollContext& ctx) { wb_driver_ninjutso::PollNinjutso(ctx); }
namespace wb_driver_nzxt {
// NZXT Lift Elite Wireless on its dongle (1E71:2101) or USB cable (1E71:2129), without NZXT CAM.
// Ported from HaloBattery (github.com/HeyOkay/HaloBattery, providers/nzxt.py, MIT; confirmed there on the
// reporter's mouse), which decoded it from USB captures of NZXT CAM 4.76.5.
// 64-byte reports on the vendor collection FFCA:0001. 4E is the report id, so the request is 64 bytes in
// all (HaloBattery writes exactly these 64); a 65-byte [00][4E ...] buffer is cut to 64 bytes with report id
// 00, which the mouse rejects (as in HaloBattery issue #148). Only an unnumbered 65-byte collection gets 00.
//   request: 4E 02 81 00 B0 00 ...   (02 = the mouse, 81 = read a property, B0 = telemetry)
//   reply:   4E 02 97 ...; bytes 17-18 = percent (little endian), bytes 8-9 = cell mV (big endian),
//            byte 22 bit 0 = on the charging cable. The dongle first acks with 4E E5, which is skipped.
// Only this read is sent. While NZXT CAM is open the dongle stops answering; the last value is kept.
namespace {

constexpr USHORT kVid = 0x1E71, kReceiver = 0x2101, kCable = 0x2129;

bool ReadTelemetry(const HidColl& c, int& percent, int& mv, bool& charging) {
    HidDev d;
    if (!d.Open(c)) return false;
    d.Flush();
    std::vector<BYTE> req = { 0x4E, 0x02, 0x81, 0x00, 0xB0 };  // report 4E, zero-padded to the report length
    if (c.outLen() == 65) req.insert(req.begin(), 0x00);       // unnumbered collection: report id 0 first
    req.resize(c.outLen() == 65 ? 65 : 64, 0);
    if (!d.Write(req)) return false;
    std::vector<BYTE> r;
    for (int i = 0; i < 10; i++) {
        int n = d.Read(r, 150);
        if (n < 0) return false;
        if (n < 27 || r[0] != 0x4E) continue;
        if (r[1] == 0xE5) continue;  // the dongle's acknowledgement
        if (r[1] != 0x02 || r[2] != 0x97) continue;
        int level = r[17] | (r[18] << 8);
        if (level > 100) return false;  // not a percentage: refuse rather than show it
        percent = level;
        mv = (r[8] << 8) | r[9];
        charging = (r[22] & 0x01) != 0;
        return true;
    }
    return false;
}

}  // namespace

void PollNzxt(PollContext& ctx) {
    // One entry for the mouse on both ids; the cable reading wins when both answer (it is the one charging).
    bool any = false, have = false;
    int percent = -1, mv = 0;
    bool charging = false;
    for (USHORT pid : { kCable, kReceiver }) {
        if (ctx.IsClaimed(kVid, pid)) continue;
        auto colls = ctx.Find(kVid, pid, [](const HidColl& c) { return c.page() == 0xFFCA && c.usage() == 0x0001; });
        if (colls.empty()) continue;
        any = true;
        ctx.Claim(kVid, pid);
        for (const HidColl* c : colls) {
            int p = -1, v = 0;
            bool ch = false;
            if (have || !ReadTelemetry(*c, p, v, ch)) continue;
            percent = p;
            mv = v;
            charging = ch;
            have = true;
        }
    }
    if (!any) return;
    DeviceStatus s;
    s.key = L"nzxt:2101";
    s.name = L"NZXT Lift Elite";
    s.kind = DeviceKind::Mouse;
    s.via = L"2.4 GHz receiver";
    s.graceSec = 1800;
    if (have) {
        s.percent = percent;
        s.charging = charging;
        if (mv >= 3000 && mv <= 4500) s.millivolts = mv;
    } else {
        s.asleep = true;  // mouse off, or NZXT CAM holds the dongle: keep the last value
    }
    ctx.out.push_back(s);
}

}

void PollNzxt(PollContext& ctx) { wb_driver_nzxt::PollNzxt(ctx); }
namespace wb_driver_phonelink {
// Microsoft Phone Link stores the phone card of the Start menu, an Adaptive Card, in its package folder.
// The card's text is localized, so the reading comes from the card's layout, its percent text and its
// battery icon. Malformed or ambiguous cards are rejected.
// The file is an undocumented Phone Link implementation detail.
// Read-only, no device or network access.

namespace PhoneLink {
struct Reading {
    std::wstring name;
    int percent = -1;
    bool charging = false;
};

// One of the package's battery icons (Assets\Widgets\MobBattery*.png), which the card embeds as a data URI.
struct BatteryIcon {
    std::string png;
    int step = -1;  // the level in tens, as Phone Link rounds it: (percent + 5) / 10
    bool charging = false;
};
namespace Detail {
struct Value {
    wchar_t kind = 0;
    std::wstring text;
    std::map<std::wstring, Value> object;
    std::vector<Value> array;
};
// The card is an undocumented format. Bound nesting and size, reject malformed JSON,
// and inspect fields on their owning object rather than searching notification text.
class Parser {
    const std::wstring& input;
    size_t at = 0, nodes = 0;

    void Space() {
        while (at < input.size() &&
               (input[at] == L' ' || input[at] == L'\r' || input[at] == L'\n' || input[at] == L'\t'))
            ++at;
    }

    bool Take(wchar_t c) {
        Space();
        if (at == input.size() || input[at] != c) return false;
        ++at;
        return true;
    }

    // Returns whether at least one digit was skipped.
    bool SkipDigits() {
        size_t start = at;
        while (at < input.size() && input[at] >= L'0' && input[at] <= L'9') ++at;
        return at != start;
    }

    bool String(std::wstring& out) {
        if (!Take(L'"')) return false;
        while (at < input.size()) {
            wchar_t c = input[at++];
            if (c == L'"') return true;
            if (c < 32) return false;
            if (c != L'\\') {
                out += c;
                continue;
            }
            if (at == input.size()) return false;
            c = input[at++];
            switch (c) {
                case L'"':
                case L'\\':
                case L'/': out += c; break;
                case L'b': out += L'\b'; break;
                case L'f': out += L'\f'; break;
                case L'n': out += L'\n'; break;
                case L'r': out += L'\r'; break;
                case L't': out += L'\t'; break;
                case L'u': {
                    unsigned v = 0;
                    for (int i = 0; i < 4; ++i) {
                        if (at == input.size()) return false;
                        wchar_t h = input[at++];
                        unsigned n;
                        if (h >= L'0' && h <= L'9') n = h - L'0';
                        else if (h >= L'a' && h <= L'f') n = h - L'a' + 10;
                        else if (h >= L'A' && h <= L'F') n = h - L'A' + 10;
                        else return false;
                        v = v * 16 + n;
                    }
                    out += static_cast<wchar_t>(v);
                    break;
                }
                default: return false;
            }
        }
        return false;
    }

    bool Read(Value& v, int depth) {
        Space();
        if (depth > 64 || ++nodes > 20000 || at == input.size()) return false;
        wchar_t c = input[at];
        v.kind = c;
        if (c == L'"') return String(v.text);
        if (c == L'{') {
            ++at;
            if (Take(L'}')) return true;
            do {
                std::wstring key;
                Value child;
                if (!String(key) || !Take(L':') || !Read(child, depth + 1) || v.object.count(key)) return false;
                v.object.emplace(std::move(key), std::move(child));
                if (Take(L'}')) return true;
            } while (Take(L','));
            return false;
        }
        if (c == L'[') {
            ++at;
            if (Take(L']')) return true;
            do {
                Value child;
                if (!Read(child, depth + 1)) return false;
                v.array.push_back(std::move(child));
                if (Take(L']')) return true;
            } while (Take(L','));
            return false;
        }
        for (const wchar_t* literal : {L"true", L"false", L"null"}) {
            size_t n = wcslen(literal);
            if (input.compare(at, n, literal) == 0) {
                at += n;
                return true;
            }
        }
        if (c == L'-') ++at;
        if (at == input.size()) return false;
        if (input[at] == L'0') {
            ++at;
        } else {
            if (input[at] < L'1' || input[at] > L'9') return false;
            SkipDigits();
        }
        if (at < input.size() && input[at] == L'.') {
            ++at;
            if (!SkipDigits()) return false;
        }
        if (at < input.size() && (input[at] == L'e' || input[at] == L'E')) {
            ++at;
            if (at < input.size() && (input[at] == L'+' || input[at] == L'-')) ++at;
            if (!SkipDigits()) return false;
        }
        return true;
    }

public:
    explicit Parser(const std::wstring& s) : input(s) {}

    bool Parse(Value& v) {
        if (input.size() > 4 * 1024 * 1024 || !Read(v, 0)) return false;
        Space();
        return at == input.size();
    }
};

inline const std::wstring* Field(const Value& v, const wchar_t* key) {
    auto i = v.object.find(key);
    return i != v.object.end() && i->second.kind == L'"' ? &i->second.text : nullptr;
}
} // namespace Detail

// The number of a percent formatted by .NET's "P0" in any culture: ASCII digits next to a percent sign,
// possibly separated by spaces or direction marks ("71%", "71 %", "%71", "71\u066A"). -1 unless the
// text holds exactly one such number, up to 100.
inline int FindPercent(const std::wstring& text) {
    auto isDigit = [](wchar_t c) { return c >= L'0' && c <= L'9'; };
    auto isGap = [](wchar_t c) {
        return c == L' ' || c == L'\u00A0' || c == L'\u202F' || c == L'\u200E' || c == L'\u200F' || c == L'\u061C';
    };
    auto isSign = [](wchar_t c) { return c == L'%' || c == L'\u066A' || c == L'\uFE6A' || c == L'\uFF05'; };
    int value = -1, count = 0;
    for (size_t i = 0; i < text.size();) {
        if (!isDigit(text[i])) {
            ++i;
            continue;
        }
        size_t end = i;
        while (end < text.size() && isDigit(text[end])) ++end;
        size_t after = end, before = i;
        while (after < text.size() && isGap(text[after])) ++after;
        while (before > 0 && isGap(text[before - 1])) --before;
        if ((after < text.size() && isSign(text[after])) || (before > 0 && isSign(text[before - 1]))) {
            ++count;
            value = end - i <= 3 ? std::stoi(text.substr(i, end - i)) : 101;
        }
        i = end;
    }
    return count == 1 && value <= 100 ? value : -1;
}

inline bool DecodeBase64(const std::wstring& in, size_t from, std::string& out) {
    out.clear();
    unsigned acc = 0;
    int bits = 0;
    for (size_t i = from; i < in.size() && in[i] != L'='; ++i) {
        wchar_t c = in[i];
        unsigned v;
        if (c >= L'A' && c <= L'Z') v = c - L'A';
        else if (c >= L'a' && c <= L'z') v = c - L'a' + 26;
        else if (c >= L'0' && c <= L'9') v = c - L'0' + 52;
        else if (c == L'+') v = 62;
        else if (c == L'/') v = 63;
        else return false;
        acc = ((acc << 6) | v) & 0xFFFFFF;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out += static_cast<char>((acc >> bits) & 0xFF);
        }
    }
    return !out.empty();
}

namespace Detail {
inline const Value* Child(const Value& v, const wchar_t* key) {
    auto i = v.object.find(key);
    return i != v.object.end() ? &i->second : nullptr;
}

constexpr wchar_t kPngDataUri[] = L"data:image/png;base64,";

struct Layout {
    std::vector<std::pair<const std::wstring*, const std::wstring*>> images;  // tooltip, PNG data URI
    std::map<std::wstring, int> percents;  // container tooltip -> percent of its only TextBlock
};

// Walks only the layout fields (body, items, columns), never actions or metadata.
inline void Collect(const Value& v, Layout& layout) {
    if (v.kind == L'[') {
        for (const auto& child : v.array) Collect(child, layout);
        return;
    }
    const auto* type = Field(v, L"type");
    if (!type) return;
    const auto* tooltip = Field(v, L"tooltip");
    if (*type == L"Image") {
        const auto* url = Field(v, L"url");
        if (tooltip && url && url->rfind(kPngDataUri, 0) == 0) layout.images.push_back({ tooltip, url });
        return;
    }
    if (*type != L"AdaptiveCard" && *type != L"Container" && *type != L"ColumnSet" && *type != L"Column") return;
    const auto* items = Child(v, L"items");
    if (*type == L"Container" && tooltip && items && items->array.size() == 1) {
        const auto* itemType = Field(items->array[0], L"type");
        const auto* text = Field(items->array[0], L"text");
        int percent = itemType && *itemType == L"TextBlock" && text ? FindPercent(*text) : -1;
        if (percent >= 0) layout.percents.emplace(*tooltip, percent);
    }
    for (const wchar_t* field : { L"body", L"items", L"columns" })
        if (const auto* child = Child(v, field)) Collect(*child, layout);
}
} // namespace Detail

// Phone Link writes either the expanded card, or the card's template with the values in "$data".
inline bool Parse(const std::wstring& json, const std::vector<BatteryIcon>& icons, Reading& out) {
    using namespace Detail;
    Value root;
    if (!Parser(json).Parse(root) || root.kind != L'{') return false;
    Reading parsed;
    int step = -1;
    if (const auto* data = Child(root, L"$data")) {
        // The battery glyph is Segoe Fluent's MobBattery0-10, MobBatteryCharging0-10 or MobBatterySaver0-10,
        // or MobBatteryUnknown (U+EC02) while the phone is disconnected.
        const auto* device = Child(*data, L"device");
        const auto* indicators = device ? Child(*device, L"indicators") : nullptr;
        const auto* glyph = indicators ? Field(*indicators, L"batteryIcon") : nullptr;
        const auto* text = indicators ? Field(*indicators, L"batteryPercent") : nullptr;
        if (!glyph || glyph->size() != 1 || (*glyph)[0] < 0xEBA0 || (*glyph)[0] > 0xEBC0 || !text) return false;
        step = ((*glyph)[0] - 0xEBA0) % 11;
        parsed.charging = (*glyph)[0] >= 0xEBAB && (*glyph)[0] <= 0xEBB5;
        parsed.percent = FindPercent(*text);
        if (const auto* name = Field(*device, L"name")) parsed.name = *name;
    } else {
        Layout layout;
        Collect(root, layout);
        // The battery icon is the image that is one of the package's battery icons, or failing that, the image
        // that shares its tooltip with the percent text.
        const std::wstring* tooltip = nullptr;
        int matches = 0;
        for (const auto& [imageTooltip, url] : layout.images) {
            std::string png;
            if (icons.empty() || !DecodeBase64(*url, wcslen(kPngDataUri), png)) continue;
            auto icon = std::find_if(icons.begin(), icons.end(), [&](const BatteryIcon& i) { return i.png == png; });
            if (icon == icons.end()) continue;
            step = icon->step;
            parsed.charging = icon->charging;
            tooltip = imageTooltip;
            ++matches;
        }
        if (matches == 0) {
            for (const auto& [imageTooltip, url] : layout.images) {
                if (layout.percents.count(*imageTooltip)) {
                    tooltip = imageTooltip;
                    ++matches;
                }
            }
        }
        if (matches != 1) return false;
        // Actionable indicators have no percent text, and their tooltip holds the percent, except at 100% while
        // not charging ("Battery fully charged").
        auto percent = layout.percents.find(*tooltip);
        parsed.percent = percent != layout.percents.end() ? percent->second : FindPercent(*tooltip);
        if (parsed.percent < 0 && step == 10) parsed.percent = 100;
        // The phone's name is the card's only top-level text.
        if (const auto* body = Child(root, L"body")) {
            const std::wstring* name = nullptr;
            int texts = 0;
            for (const auto& item : body->array) {
                const auto* type = Field(item, L"type");
                const auto* text = Field(item, L"text");
                if (type && *type == L"TextBlock" && text) {
                    name = text;
                    ++texts;
                }
            }
            if (texts == 1) parsed.name = *name;
        }
    }
    if (parsed.percent < 0 || (step >= 0 && (parsed.percent + 5) / 10 != step)) return false;
    if (parsed.name.empty()) parsed.name = L"Phone";
    out = std::move(parsed);
    return true;
}
} // namespace PhoneLink

namespace {

// A card that has not been rewritten for this long is shown dimmed, as a last known value.
constexpr ULONGLONG kStaleSec = 3 * 60 * 60;

constexpr wchar_t kPackageFamily[] = L"Microsoft.YourPhone_8wekyb3d8bbwe";

bool ReadFileBytes(const std::wstring& path, std::string& bytes, FILETIME* written = nullptr) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(h, &size) && size.QuadPart > 0 && size.QuadPart < 4 * 1024 * 1024 &&
              (!written || GetFileTime(h, nullptr, nullptr, written));
    if (ok) {
        bytes.resize((size_t)size.QuadPart);
        DWORD got = 0;
        ok = ReadFile(h, bytes.data(), (DWORD)bytes.size(), &got, nullptr) && got == bytes.size();
    }
    CloseHandle(h);
    return ok;
}

bool ReadUtf8File(const std::wstring& path, std::wstring& out, FILETIME& written) {
    std::string bytes;
    if (!ReadFileBytes(path, bytes, &written)) return false;
    int n = MultiByteToWideChar(CP_UTF8, 0, bytes.data(), (int)bytes.size(), nullptr, 0);
    if (n <= 0) return false;
    out.resize(n);
    MultiByteToWideChar(CP_UTF8, 0, bytes.data(), (int)bytes.size(), out.data(), n);
    return true;
}

// The battery icons of the installed Phone Link package, loaded again when the package changes.
const std::vector<PhoneLink::BatteryIcon>& BatteryIcons() {
    static std::wstring loadedPackage;
    static std::vector<PhoneLink::BatteryIcon> icons;

    std::wstring package;
    UINT32 count = 0, length = 0;
    if (GetPackagesByPackageFamily(kPackageFamily, &count, nullptr, &length, nullptr) == ERROR_INSUFFICIENT_BUFFER && count) {
        std::vector<PWSTR> names(count);
        std::vector<wchar_t> buffer(length);
        if (GetPackagesByPackageFamily(kPackageFamily, &count, names.data(), &length, buffer.data()) == ERROR_SUCCESS && count)
            package = names[0];
    }
    if (package == loadedPackage) return icons;
    icons.clear();
    loadedPackage.clear();
    UINT32 pathLength = 0;
    if (package.empty() || GetPackagePathByFullName(package.c_str(), &pathLength, nullptr) != ERROR_INSUFFICIENT_BUFFER) return icons;
    std::wstring dir(pathLength, L'\0');
    if (GetPackagePathByFullName(package.c_str(), &pathLength, dir.data()) != ERROR_SUCCESS) return icons;
    dir.resize(wcslen(dir.c_str()));
    dir += L"\\Assets\\Widgets\\";

    // MobBattery<step>_<theme>.png, MobBatteryCharging<step>_<theme>.png and MobBatterySaver<step>_<theme>.png.
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((dir + L"MobBattery*.png").c_str(), &fd);
    if (find == INVALID_HANDLE_VALUE) return icons;
    do {
        std::wstring kind = fd.cFileName + wcslen(L"MobBattery");
        PhoneLink::BatteryIcon icon;
        if (kind.rfind(L"Charging", 0) == 0) {
            icon.charging = true;
            kind.erase(0, wcslen(L"Charging"));
        } else if (kind.rfind(L"Saver", 0) == 0) {
            kind.erase(0, wcslen(L"Saver"));
        }
        wchar_t* end = nullptr;
        icon.step = (int)wcstol(kind.c_str(), &end, 10);
        if (end == kind.c_str() || *end != L'_' || icon.step < 0 || icon.step > 10) continue;
        if (ReadFileBytes(dir + fd.cFileName, icon.png)) icons.push_back(std::move(icon));
    } while (FindNextFileW(find, &fd));
    FindClose(find);
    if (!icons.empty()) loadedPackage = package;
    return icons;
}
}  // namespace

void PollPhoneLink(PollContext& ctx) {
    wchar_t base[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", base, MAX_PATH);
    if (!n || n >= MAX_PATH) return;
    std::wstring path = std::wstring(base) + L"\\Packages\\" + kPackageFamily + L"\\LocalState\\StartMenu\\StartMenuCompanion.json";

    std::wstring json;
    FILETIME written{};

    if (!ReadUtf8File(path, json, written))
        return;

    PhoneLink::Reading reading;
    if (!PhoneLink::Parse(json, BatteryIcons(), reading))
        return;

    FILETIME now{};
    GetSystemTimeAsFileTime(&now);
    ULARGE_INTEGER a{}, b{};
    a.LowPart = now.dwLowDateTime, a.HighPart = now.dwHighDateTime;
    b.LowPart = written.dwLowDateTime, b.HighPart = written.dwHighDateTime;
    ULONGLONG ageSec = a.QuadPart > b.QuadPart ? (a.QuadPart - b.QuadPart) / 10000000ull : 0;

    DeviceStatus s;
    s.key = L"phonelink";
    s.name = reading.name;
    s.via = L"Phone Link";
    s.kind = DeviceKind::Phone;
    s.percent = reading.percent;
    s.charging = reading.charging;
    s.asleep = ageSec > kStaleSec;

    ctx.out.push_back(s);
}

}

void PollPhoneLink(PollContext& ctx) { wb_driver_phonelink::PollPhoneLink(ctx); }
namespace wb_driver_piao {
// IPI PIAO / PIAO-2.4G wireless mouse (and its wired siblings) on vendor 372E.
//  * 372E:1014  PIAO-2.4G wireless receiver (product "IPI_PIAO", wireless)
//  * 372E:1056  IPI PIAO wired          (4117 is 0x1015, 4136 is 0x1028, 4182 is 0x1056)
// The protocol is the same feature-report family as EWEADN's "beiying" SDK, confirmed both by
// capture on real hardware and by IPI's official web driver at
// https://shan.ipigame.cn/devices (app-Cn5AWPhI.js device table):
//   product_name "IPI_PIAO", vendor_id 14126 (0x372E), product_id 4116 (0x1014),
//   report_id_tx 3, send_payload_length 63, type_protocol "ms_pix_v1", type_channel
//   "feature_report", type_connection "wireless".
// Requests are 64-byte feature reports, report id 3, usage page FF00 / usage 1:
//   request  [03][sum][50][00][00][cmd][sub][00...]   sum = (sum of bytes 1..63) & 0xFF
//   reply    [03][50][status][len][00][cmd_echo][sub_echo][data...]
//             status 0 = OK, 2 = mouse asleep/link idle. Unlike EWEADN (where byte 5 is
//             the sub), PIAO echoes the command at byte 5 and the sub at byte 6, so the
//             battery value starts at byte 7.
//  * 47 00 (checkWirelessOnline): data[0] != 0 means the receiver link is alive.
//  * 4F 81 (getBasics): data[0] bit 7 = charging, bits 0-6 = battery percent; raw 0xE4 (228)
//             is 100% + charging, as the official driver shows it. While the mouse sleeps
//             this answers status=2 with no data.
// Only these read commands are sent; nothing is written to the mouse configuration.
namespace {
constexpr USHORT kVid = 0x372E;
constexpr BYTE kReportId = 0x03;
constexpr int kLen = 64;

// true when pid is one of the PIAO ids; wireless flag set for the 1014 receiver.
bool IsPiao(USHORT pid, bool& wireless) {
    switch (pid) {
    case 0x1014: wireless = true;  return true;   // PIAO-2.4G receiver
    case 0x1015: wireless = false; return true;   // wired
    case 0x1028: wireless = false; return true;   // wired
    case 0x1056: wireless = false; return true;   // wired
    default: return false;
    }
}

bool Query(HidDev& d, BYTE cmd, BYTE sub, std::vector<BYTE>& data) {
    std::vector<BYTE> req(kLen, 0);
    req[0] = kReportId;
    req[2] = 0x50;  // CMD_TYPE
    req[5] = cmd;
    req[6] = sub;
    unsigned sum = 0;
    for (size_t i = 1; i < req.size(); ++i) sum += req[i];
    req[1] = static_cast<BYTE>(sum & 0xFF);
    if (!d.SetFeature(req)) return false;
    // PIAO's radio wakes on any feature query; a sleeping mouse needs a few frames before
    // it answers getBasics. Retry a bit longer and poke the link command in between.
    for (int attempt = 0; attempt < 6; ++attempt) {
        if (attempt == 3 && cmd == 0x4F) {
            std::vector<BYTE> wake(64, 0);
            wake[0] = kReportId; wake[2] = 0x50; wake[5] = 0x47; wake[6] = 0x00;
            unsigned s2 = 0; for (size_t i = 1; i < wake.size(); ++i) s2 += wake[i];
            wake[1] = static_cast<BYTE>(s2 & 0xFF);
            (void)d.SetFeature(wake);  // poke the link to wake the mouse
        }
        Sleep(120);
        std::vector<BYTE> reply;
        if (!d.GetFeature(kReportId, reply) || reply.size() < 8) continue;
        if (reply[0] != kReportId) continue;
        if (reply[2] != 0 || reply[4] != 0) continue;
        // PIAO uses two reply layouts, both seen on real hardware / in IPI's web driver:
        //   link/status frame (47 00): [03][50][00][len][00][cmd][sub][data...]
        //   value frame   (4F 81):     [03][50][00][len][00][sub_lo][data...]
        // EWEADN echoes the full sub at byte 5. Accept whichever lines up.
        size_t offset = 0;
        // The 47 00 link frame echoes only the command at byte 5 (byte 6 is a counter),
        // so accept byte 5 == cmd on its own; data follows at byte 7.
        if (reply[5] == cmd) offset = 7;
        else if (reply[5] == sub || reply[5] == static_cast<BYTE>(sub & 0x0F) ||
                 reply[5] == static_cast<BYTE>(sub & 0x7F)) offset = 6; // sub echoed (possibly low byte)
        if (!offset) continue;
        size_t len = reply[3];
        if (len == 0 || offset + len > reply.size()) continue;
        data.assign(reply.begin() + offset, reply.begin() + offset + len);
        return true;
    }
    return false;
}
}  // namespace

void PollPiao(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(kVid)) {
        bool wireless = false;
        if (!IsPiao(pid, wireless)) continue;  // other 372E products (EWEADN, AULA) speak other protocols
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) {
                 return c.page() == 0xFF00 && c.usage() == 1 && c.featLen() == kLen;
             })) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            DeviceStatus s;
            s.key = L"piao:" + Hex4(vid) + L":" + Hex4(pid);
            s.name = L"IPI PIAO wireless mouse";
            s.kind = DeviceKind::Mouse;
            s.via = wireless ? L"2.4 GHz receiver" : L"USB cable";
            s.graceSec = 600;
            std::vector<BYTE> data;
            if (wireless) {
                if (!Query(d, 0x47, 0x00, data)) continue;
                if (data.empty() || data[0] == 0) {  // mouse off or asleep
                    s.connected = false;
                    ctx.Add(s, vid, pid);
                    break;
                }
            }
            if (!Query(d, 0x4F, 0x81, data) || data.empty()) {
                // Receiver is linked but the mouse is asleep (getBasics answers status=2).
                // Keep the device visible as asleep so it is recognised and its last level can be retained.
                s.percent = -1;
                s.asleep = true;
                ctx.Add(s, vid, pid);
                break;
            }
            const int level = data[0] & 0x7F;
            if (level > 100) continue;
            s.percent = level;
            s.charging = (data[0] & 0x80) != 0;
            ctx.Add(s, vid, pid);
            break;
        }
    }
}

}

void PollPiao(PollContext& ctx) { wb_driver_piao::PollPiao(ctx); }
namespace wb_driver_playstation {
// Sony DualShock 4 / DualSense / DualSense Edge (VID 054C), USB or Bluetooth.
// The battery is part of the regular input report:
//   DualShock 4: USB report 01 byte 30, Bluetooth report 11 byte 32: bits 0-3 level, bit 4 cable
//   DualSense:   USB report 01 byte 53, Bluetooth report 31 byte 54: bits 0-3 level (0-10), bits 4-7 state
// Over Bluetooth both controllers send a reduced report (01, no battery) until a feature report such as
// the calibration report (05) is read. That read switches the pad to full reports for every program, and
// games, joy.cpl and browsers that expect the reduced report stop seeing input (only Steam copes), so it
// is never sent here. If something else (Steam, a game) has switched the pad, the full report is read as
// is. Nothing is ever written to the controller.
// Layout reference: Linux drivers/hid/hid-playstation.c.
namespace {

bool IsDs4(USHORT pid) { return pid == 0x05C4 || pid == 0x09CC || pid == 0x0BA0; }
bool IsDualSense(USHORT pid) { return pid == 0x0CE6 || pid == 0x0DF2; }

}  // namespace

void PollPlayStation(PollContext& ctx) {
    for (const auto& c : ctx.colls) {
        if (c.vid != 0x054C || !(IsDs4(c.pid) || IsDualSense(c.pid))) continue;
        if (c.page() != 0x01 || c.usage() != 0x05) continue;  // the gamepad collection
        HidDev d;
        if (!d.OpenReadOnly(c)) continue;
        bool bt = c.inLen() > 64;
        std::vector<BYTE> r;
        int pct = -1;
        bool charging = false, found = false;
        ULONGLONG end = GetTickCount64() + 500;
        while (!found && (LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
            int n = d.Read(r, 100);
            if (n == HidDev::kReadError) break;
            if (n < 10) continue;
            if (IsDs4(c.pid)) {
                size_t at = r[0] == 0x01 ? 30 : r[0] == 0x11 ? 32 : 0;
                if (!at || r.size() <= at || (r[0] == 0x01 && bt)) continue;
                int level = r[at] & 0x0F;
                bool cable = (r[at] & 0x10) != 0;
                if (c.pid == 0x0BA0 && r[at] == 0) break;  // wireless adapter without a controller
                pct = cable ? (level >= 11 ? 100 : Clamp100(level * 10)) : Clamp100(level * 10 + 5);
                charging = cable && level < 11;
                // A real DS4 on USB is powered by that cable, so its cable bit is always set. Pads that only
                // emulate a DS4 over their own 2.4 GHz dongle (GameSir Cyclone 2 in DS4 mode) leave the whole
                // byte at 0, which read as a constant 5%: their level is unknown.
                if (!bt && c.pid != 0x0BA0 && !cable) { pct = -1; charging = false; }
                found = true;
            } else {
                size_t at = r[0] == 0x01 ? 53 : r[0] == 0x31 ? 54 : 0;
                if (!at || r.size() <= at || (r[0] == 0x01 && bt)) continue;
                int level = r[at] & 0x0F, state = r[at] >> 4;
                pct = Clamp100(level * 10 + 5);
                charging = state == 0x1;
                if (state == 0x2) { pct = 100; charging = true; }
                found = true;
            }
        }
        if (!found) continue;
        DeviceStatus s;
        UINT h = 2166136261u;
        for (wchar_t ch : c.path) { h ^= ch; h *= 16777619u; }
        s.key = L"ps:" + Hex4(c.pid) + L":" + std::to_wstring(h);
        s.name = IsDs4(c.pid) ? L"DualShock 4" : c.pid == 0x0DF2 ? L"DualSense Edge" : L"DualSense";
        s.kind = DeviceKind::Gamepad;
        s.via = bt ? L"Bluetooth" : (c.pid == 0x0BA0 ? L"Wireless adapter" : L"USB cable");
        s.percent = pct;
        s.charging = charging;
        ctx.out.push_back(s);
        ctx.Claim(c.vid, c.pid);
    }
}

}

void PollPlayStation(PollContext& ctx) { wb_driver_playstation::PollPlayStation(ctx); }

namespace wb_driver_playstation_link {
// PlayStation PULSE Explore earbuds on the PlayStation Link USB adapter (054C:0ECC).
// Read-only: the same feature reports the PlayStation Link PC app polls, on the vendor collection
// with usage page FF01, usage 0020 (64-byte feature reports, interface 3):
//   82: link state, byte 1 = 01 while a device is connected, 00 otherwise
//   A0: name of the connected device, ASCII from byte 1 ("PULSE Explore")
//   B0: device status; fails while nothing is connected. Byte 55 holds the earbud levels as two
//       nibbles on a 0-15 scale: low nibble = left, high nibble = right.
// Decoded from USB captures of the PlayStation Link app (version on Windows, November 2026) and
// checked on one pair of PULSE Explore earbuds: AE = L 93% R 67%, FF = L 100% R 100%, matching
// what the app showed. Charging state, the case level and buds-in-case readings are not decoded.
// The PULSE Elite headset uses the same adapter, but its status layout is unverified, so other
// device names are left alone.

namespace {

constexpr USHORT kVid = 0x054C, kPid = 0x0ECC;
constexpr size_t kLevelsByte = 55;

int NibbleToPercent(int n) { return (n * 100 + 7) / 15; }  // rounded: 14 -> 93, 10 -> 67

std::wstring AsciiName(const std::vector<BYTE>& r) {
    std::wstring s;
    for (size_t i = 1; i < r.size() && r[i] >= 0x20 && r[i] < 0x7F; i++) s += (wchar_t)r[i];
    return s;
}

}  // namespace

void PollPlayStationLink(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kPid)) return;
    auto filter = [](const HidColl& c) { return c.page() == 0xFF01 && c.usage() == 0x0020 && c.featLen() >= 64; };
    for (const HidColl* c : ctx.Find(kVid, kPid, filter)) {
        HidDev d;
        if (!d.OpenFeatureOnly(*c)) continue;
        DeviceStatus s;
        s.key = L"pslink:" + Hex4(kPid);
        s.name = L"PULSE Explore";
        s.kind = DeviceKind::Headset;
        s.via = L"PlayStation Link adapter";

        std::vector<BYTE> link, name, status;
        if (!d.GetFeature(0x82, link) || link.size() < 2) continue;
        if (link[1] == 0x00 || !d.GetFeature(0xA0, name) || !d.GetFeature(0xB0, status) ||
            status.size() <= kLevelsByte || status[0] != 0xB0) {
            s.connected = false;  // adapter present, earbuds off or in the case: hidden
            ctx.Add(s, kVid, kPid);
            return;
        }
        if (AsciiName(name) != L"PULSE Explore") return;  // another PlayStation Link device: layout unknown

        BYTE levels = status[kLevelsByte];
        int left = NibbleToPercent(levels & 0x0F);
        int right = NibbleToPercent(levels >> 4);
        s.percent = std::min(left, right);
        s.detailText = L"L " + std::to_wstring(left) + L"%, R " + std::to_wstring(right) + L"%";
        ctx.Add(s, kVid, kPid);
        return;
    }
}

}

void PollPlayStationLink(PollContext& ctx) { wb_driver_playstation_link::PollPlayStationLink(ctx); }
namespace wb_driver_pulsar {
// Pulsar X2 V3 / X2 V3 eS and other Sonix-based Pulsar mice on vendor id 3710:
//   X2 V3:    USB cable 3402 ("X2 v3"), 1K dongle 5402 (confirmed by a user, BatteryHub issue #54)
//   X2 V3 eS: USB cable 3406, 8K dongle 5403
// Both dongles are shared with other Pulsar mice (Xlite V4, X3), so on a dongle the mouse gets a
// generic name. These do not speak the 17-byte report 08 protocol of the Kysona driver.
// Protocol from github.com/darthsoup/PulsarBattery (Sonix64Protocol.cs / Sonix64Backend.cs) and
// github.com/bluesceada/pulsar-mouse-linux (drivers/xlite_v4_wireless.py, verified on 5402 with an X3):
//   Feature report 0, 64-byte packet: [00][category][register][sub][00 ...][sum lo][sum hi],
//   sum = 16-bit sum of packet bytes 0..61 (little endian in bytes 62..63).
//   Battery read = 08 81 01. SET_FEATURE, then GET_FEATURE every ~50 ms until the reply echoes the
//   command: [status][08][81][01][..][..][percent] (packet byte 6, FF = no reading).
//   Status 01 = answered, 02 = still pending. 05 means "mouse not linked / asleep" in
//   pulsar-mouse-linux but "pending" in PulsarBattery, so we keep polling on 05 and only treat it as
//   "mouse off" if it is still the last answer when we give up.
//   The vendor collection (FFFF:0001) is on interfaces 2 and 3; interface 2 rejects SET_FEATURE, so
//   higher interfaces are tried first.
//   On the cable the mouse is charging; 0% from a dongle means the mouse is off or out of range.
//   On the 1K dongle 5402 two more reads come from BatteryHub PR #164 (Pulsar Fusion2 captures in
//   pulsar-mouse-linux): 08 83 01 -> packet byte 6 = 1 while the mouse is on its charging cable, and
//   01 84 04 -> bytes 6..9 = VID / PID (LE) of the paired mouse, used to name it (3710:3401 Xlite v4,
//   3710:3409 X3).
//   The 1K dongle has its own exchange (PollOneK below), checked on an Xlite v4, Windows 11:
//   - 05 is final there: the mouse is asleep and the request is never answered. It is shown as asleep
//     (last value dimmed) rather than as switched off.
//   - A request sent while another is pending on 02 is dropped, and resending them can leave every read
//     relayed to the mouse stuck on 02. So nothing is sent while the dongle shows 02, a pending request
//     is never re-sent, and one 1 s deadline covers all reads of a poll.
//   - The dongle is claimed whether or not it answers, so no other driver probes it: Kysona's 17-byte
//     report 08 probe leaves every read on 02 until the dongle is replugged and the mouse power-cycled.
// Feinmann FO1 8K (`3710:5404`, BatteryHub issue #3753) uses the same Sonix feature-report
// battery query `08 81 01` on interface 3 (FFFF:0001, 65/65/65 bytes).
// Captured and verified on real hardware in
// github.com/packerlschupfer/pulsar-mouse-linux (drivers/feinmann8k.py).
// The similarly named Feinmann F01 Noctua Edition uses a DIFFERENT Nordic protocol.
// Pulsar PRO Dongle (3710:5405) uses a B4 status request/reply on its 65-byte Generic Desktop
// collection. USBPcap captures provided in BatteryHub issue #911 show a zeroed B4 output report followed
// by a B4 input report with 84 40 at bytes 4..5, byte 1 matching the web utility's 100% reading and
// byte 6 changing from 0 to 1 on USB power: https://github.com/krisgfx9/Wireless-Device-Battery-Monitor/issues/911.
// Captures show byte 4 varies (including 73, 81, 82, 84, and 85; the wired mouse also showed 86).
// It is not a fixed discriminator; validate the B4 report using byte 5 and the battery fields.
// The output report only requests status; it does not change device settings.
// The same B4 exchange is visible on the wired ZYWOO mouse (3710:7401).
namespace {

const USHORT kVid = 0x3710;

struct Product { USHORT pid; bool cable; const wchar_t* name; };
const Product kProducts[] = {
    { 0x3402, true, L"Pulsar X2 V3" },
    { 0x3406, true, L"Pulsar X2 V3 eS" },
    { 0x5402, false, nullptr },  // 1K dongle
    { 0x5403, false, nullptr },  // 8K dongle
    { 0x5404, false, L"Pulsar Feinmann FO1" },  // dedicated Feinmann 8K dongle (#3753)
    { 0x7401, true, nullptr },   // ZYWOO The Chosen X mouse over USB
    { 0x5405, false, nullptr },  // PRO Dongle
};

std::map<std::wstring, std::unique_ptr<HidDev>> g_b4Devices;
std::set<USHORT> g_knownB4Products;

// Decodes a B4 input report from the PRO Dongle (3710:5405) or wired ZYWOO mouse (3710:7401).
bool DecodeB4Battery(const std::vector<BYTE>& r, int& pct, bool& charging) {
    if (r.size() < 7 || r[0] != 0xB4 || r[1] > 100 || r[5] != 0x40 || r[6] > 1)
        return false;
    pct = r[1];
    charging = r[6] != 0;
    return true;
}

// Sends a B4 request to the PRO Dongle (3710:5405) or wired ZYWOO mouse (3710:7401) and waits for
// a reply. Returns false on timeout or I/O error. On success, `pct` and `charging` hold its status.
bool QueryB4Battery(HidDev& d, const HidColl& c, int& pct, bool& charging) {
    if (!d.ok() && !d.Open(c)) return false;

    const ULONGLONG deadline = GetTickCount64() + 1000;
    std::vector<BYTE> request(65, 0);
    request[1] = 0xB4;
    std::vector<BYTE> r;
    int n = d.Write(request, 1000) ? d.Read(r, (int)(deadline - std::min(deadline, GetTickCount64()))) : -1;
    if (n < 0) {
        d.Close();
        return false;
    }
    for (int attempt = 0; attempt < 5; ++attempt) {
        if (DecodeB4Battery(r, pct, charging)) return true;
        const ULONGLONG now = GetTickCount64();
        if (now >= deadline) break;
        const int timeoutMs = (int)std::min<ULONGLONG>(50, deadline - now);
        n = d.Read(r, timeoutMs);
        if (n < 0) {
            d.Close();
            return false;
        }
    }
    d.Close();
    return false;
}

enum class Reply { Battery, Offline, None };

// Reads the battery percent into `pct`. Offline = the dongle answered that the mouse is not linked.
Reply ReadBattery(HidDev& d, int& pct) {
    std::vector<BYTE> req(65, 0);  // [0] = report id 0, then the 64-byte packet
    BYTE* p = req.data() + 1;
    p[1] = 0x08;
    p[2] = 0x81;
    p[3] = 0x01;
    unsigned sum = 0;
    for (int i = 0; i < 62; i++) sum += p[i];
    p[62] = (BYTE)(sum & 0xFF);
    p[63] = (BYTE)(sum >> 8);
    bool sawOffline = false;
    for (int attempt = 0; attempt < 3; ++attempt) {
        if (!d.SetFeature(req)) return Reply::None;
        for (int read = 0; read < 6; ++read) {
            Sleep(50);
            std::vector<BYTE> r;
            if (!d.GetFeature(0x00, r) || r.size() < 65) return Reply::None;
            const BYTE* w = r.data() + 1;
            if (w[1] != 0x08 || w[2] != 0x81 || w[3] != 0x01) continue;  // not our reply (yet)
            if (w[0] == 0x01) {
                if (w[6] > 100) return Reply::None;  // FF = no reading
                pct = w[6];
                return Reply::Battery;
            }
            sawOffline = w[0] == 0x05;  // 02 (or 05) = pending: keep polling
        }
    }
    return sawOffline ? Reply::Offline : Reply::None;
}

// Cabled PIDs the 1K dongle has been seen reporting for the mouse it carries (PR #164, pulsar-mouse-linux).
const wchar_t* PairedMouseName(USHORT vid, USHORT pid) {
    if (vid != kVid) return nullptr;
    switch (pid) {
        case 0x3401: return L"Pulsar Xlite v4";
        case 0x3409: return L"Pulsar X3";
        default: return nullptr;
    }
}

// --- 1K dongle 5402 ---

constexpr USHORT kOneKPid = 0x5402;
constexpr int kOneKDeadlineMs = 1000;
constexpr int kOneKPollMs = 10;
constexpr int kOneKStalePolls = 5;      // polls showing an older answer before the request counts as lost
constexpr int kOneKStaleResends = 2;    // resends allowed per request
constexpr int kOneKResendRoomMs = 350;  // no resend this close to the deadline: it would be left pending

enum class Link { Ok, NoLink, NoReply, IoError };

bool Echoes(const std::vector<BYTE>& r, const std::vector<BYTE>& req) {
    return r.size() >= 5 && req.size() >= 5 && r[2] == req[2] && r[3] == req[3] && r[4] == req[4];
}

class OneKDongle {
public:
    OneKDongle(HidDev& d, ULONGLONG deadline) : d_(d), deadline_(deadline) {}

    // On Link::Ok `w` holds the 64-byte reply packet (without the report id).
    Link Read(BYTE cat, BYTE reg, BYTE sub, std::vector<BYTE>& w) {
        std::vector<BYTE> req(65, 0);
        BYTE* p = req.data() + 1;
        p[1] = cat;
        p[2] = reg;
        p[3] = sub;
        unsigned sum = 0;
        for (int i = 0; i < 62; i++) sum += p[i];
        p[62] = (BYTE)(sum & 0xFF);
        p[63] = (BYTE)(sum >> 8);
        std::vector<BYTE> prev = prev_;
        prev_ = req;
        std::vector<BYTE> r;
        // The reply buffer is the dongle's: a request of an earlier poll (or of another program) may still
        // be pending there. Wait for it rather than send on top of it.
        if (!idle_) {
            for (;;) {
                if (!d_.GetFeature(0x00, r) || r.size() < 65) return Link::IoError;
                if (r[1] != 0x02) break;
                if (GetTickCount64() >= deadline_) return Link::NoReply;
                Sleep(kOneKPollMs);
            }
        }
        idle_ = false;
        if (!d_.SetFeature(req)) return Link::IoError;
        int sends = 1, stale = 0;
        bool shown = false;
        for (;;) {
            if (!d_.GetFeature(0x00, r) || r.size() < 65) return Link::IoError;
            if (Echoes(r, req)) {
                stale = 0;
                if (r[1] == 0x01) {
                    idle_ = true;
                    w.assign(r.begin() + 1, r.end());
                    return Link::Ok;
                }
                if (r[1] == 0x05) {
                    idle_ = true;
                    return Link::NoLink;
                }
                shown = true;  // pending: wait, never re-send
            } else if (r[1] == 0x01 && (shown || Echoes(r, prev))) {
                // The buffer went back to an older answer: the dongle lost the request.
                if (++stale >= kOneKStalePolls && sends <= kOneKStaleResends &&
                    GetTickCount64() + kOneKResendRoomMs < deadline_) {
                    if (!d_.SetFeature(req)) return Link::IoError;
                    sends++;
                    stale = 0;
                }
            } else {
                stale = 0;
            }
            if (GetTickCount64() >= deadline_) return Link::NoReply;
            Sleep(kOneKPollMs);
        }
    }

private:
    HidDev& d_;
    ULONGLONG deadline_;
    std::vector<BYTE> prev_;
    bool idle_ = false;  // the last read ended on a final status, so nothing of ours is pending
};

void PollOneK(PollContext& ctx) {
    bool present = false;
    for (const HidColl& c : ctx.colls) present |= c.vid == kVid && c.pid == kOneKPid;
    if (!present) return;
    ctx.Claim(kVid, kOneKPid);  // even when it does not answer: no other driver's probe may reach it
    for (const HidColl* c : ctx.Find(kVid, kOneKPid, [](const HidColl& c) {
             return c.iface == 3 && c.page() == 0xFFFF && c.usage() == 0x0001 && c.featLen() == 65;
         })) {
        HidDev d;
        if (!d.OpenFeatureOnly(*c)) continue;
        OneKDongle dongle(d, GetTickCount64() + kOneKDeadlineMs);
        std::vector<BYTE> w;
        Link bat = dongle.Read(0x08, 0x81, 0x01, w);
        if (bat == Link::IoError) continue;
        DeviceStatus s;
        s.key = L"pulsar:" + Hex4(kOneKPid);
        s.name = L"Pulsar wireless mouse";
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 1800;
        if (bat == Link::Ok && w[6] >= 1 && w[6] <= 100) {
            s.percent = w[6];
            if (dongle.Read(0x08, 0x83, 0x01, w) == Link::Ok) s.charging = w[6] == 1;
        } else if (bat == Link::Ok) {
            s.connected = false;  // 0 or FF: no mouse paired or in range
        } else {
            s.asleep = true;  // 05 (asleep) or no answer in time: keep the last value
        }
        // Answered by the dongle itself, so it names the mouse while it sleeps too.
        if (bat != Link::NoReply && dongle.Read(0x01, 0x84, 0x04, w) == Link::Ok)
            if (const wchar_t* m = PairedMouseName((USHORT)(w[6] | (w[7] << 8)), (USHORT)(w[8] | (w[9] << 8))))
                s.name = m;
        ctx.Add(s, kVid, kOneKPid);
        break;
    }
}

}  // namespace

void PollPulsar(PollContext& ctx) {
    std::set<std::wstring> presentB4Devices;
    std::set<USHORT> enumeratedB4Products;
    for (const HidColl& c : ctx.colls)
        if (c.vid == kVid && (c.pid == 0x5405 || c.pid == 0x7401)) enumeratedB4Products.insert(c.pid);

    for (const Product& prod : kProducts) {
        if (ctx.IsClaimed(kVid, prod.pid)) continue;
        if (prod.pid == kOneKPid) {
            PollOneK(ctx);
            continue;
        }
        if (prod.pid == 0x5405 || prod.pid == 0x7401) {
            const bool directMouse = prod.pid == 0x7401;  // B4: 7401 is wired ZYWOO; 5405 is the PRO Dongle.
            bool matchingCollection = false;
            bool reported = false;
            for (const HidColl* c : ctx.Find(kVid, prod.pid, [](const HidColl& c) {
                     return c.page() == 0x0001 && c.usage() == 0x0000 && c.inLen() == 65 && c.outLen() == 65;
                 })) {
                matchingCollection = true;
                presentB4Devices.insert(c->path);
                auto& slot = g_b4Devices[c->path];
                const bool fresh = !slot;
                if (fresh) {
                    slot = std::make_unique<HidDev>();
                    if (!slot->Open(*c)) {
                        g_b4Devices.erase(c->path);
                        continue;
                    }
                }
                int pct = -1;
                bool charging = false;
                if (!QueryB4Battery(*slot, *c, pct, charging)) continue;
                g_knownB4Products.insert(prod.pid);
                DeviceStatus s;
                s.key = L"pulsar:" + Hex4(prod.pid);
                const std::wstring productName = directMouse ? HidProduct(*c) : L"";
                s.name = productName.empty() ? L"Pulsar wireless mouse" : productName;
                s.kind = DeviceKind::Mouse;
                s.via = directMouse ? L"USB cable" : L"2.4 GHz receiver";
                s.percent = pct;
                s.charging = charging;
                s.graceSec = 1800;
                ctx.Add(s, kVid, prod.pid);
                reported = true;
                break;
            }
            if (matchingCollection && !reported && !directMouse && g_knownB4Products.count(prod.pid)) {
                // The receiver is present but a previously detected wireless mouse did not answer.
                DeviceStatus s;
                s.key = L"pulsar:" + Hex4(prod.pid);
                s.name = L"Pulsar wireless mouse";
                s.kind = DeviceKind::Mouse;
                s.via = L"2.4 GHz receiver";
                s.asleep = true;
                s.graceSec = 1800;
                ctx.Add(s, kVid, prod.pid);
            }
            continue;
        }
        auto colls = ctx.Find(kVid, prod.pid, [&prod](const HidColl& c) {
            if (c.featLen() < 65) return false;
            if (prod.pid != 0x5404) return true;
            // The FO1 dongle exposes two FFFF collections; only interface 3 is the
            // documented 64-byte feature-report control channel.
            return c.iface == 3 && c.page() == 0xFFFF && c.usage() == 0x0001 &&
                   c.inLen() == 65 && c.outLen() == 65;
        });
        std::sort(colls.begin(), colls.end(), [](const HidColl* a, const HidColl* b) { return a->iface > b->iface; });
        for (const HidColl* c : colls) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            int pct = -1;
            Reply rep = ReadBattery(d, pct);
            if (rep == Reply::None) continue;
            DeviceStatus s;
            s.key = L"pulsar:" + Hex4(prod.pid);
            s.kind = DeviceKind::Mouse;
            if (prod.cable) {
                s.name = prod.name;
                s.via = L"USB cable";
                s.charging = true;
            } else {
                std::wstring n = HidProduct(*c);
                bool generic = n.empty() || n.find(L"Dongle") != std::wstring::npos ||
                               n.find(L"Receiver") != std::wstring::npos;
                // 5404 is specific to Feinmann FO1; 5402/5403 are shared receivers.
                s.name = prod.name ? prod.name : (generic ? L"Pulsar wireless mouse" : n);
                s.via = L"2.4 GHz receiver";
                s.connected = rep == Reply::Battery && pct > 0;
            }
            if (rep == Reply::Battery && (pct > 0 || prod.cable)) s.percent = pct;
            ctx.Add(s, kVid, prod.pid);
            break;
        }
    }
    // 484D:1002 "Pulsar Dongle": the FO1 dongle's layout under another vendor id, so the same query on interface 3.
    // Untested.
    if (!ctx.IsClaimed(0x484D, 0x1002)) {
        for (const HidColl* c : ctx.Find(0x484D, 0x1002, [](const HidColl& c) {
                 return c.iface == 3 && c.page() == 0xFFFF && c.usage() == 0x0001 && c.inLen() == 65 &&
                        c.outLen() == 65 && c.featLen() == 65;
             })) {
            HidDev d;
            int pct = -1;
            if (!d.OpenFeatureOnly(*c) || ReadBattery(d, pct) != Reply::Battery || pct < 1) continue;
            DeviceStatus s;
            s.key = L"pulsar:484D:1002";
            s.name = L"Pulsar wireless mouse";
            s.kind = DeviceKind::Mouse;
            s.via = L"2.4 GHz receiver";
            s.percent = pct;
            s.graceSec = 1800;
            ctx.Add(s, 0x484D, 0x1002);
            break;
        }
    }
    for (auto it = g_b4Devices.begin(); it != g_b4Devices.end();)
        it = presentB4Devices.count(it->first) ? std::next(it) : g_b4Devices.erase(it);

    for (USHORT pid : g_knownB4Products) {
        if (enumeratedB4Products.count(pid)) continue;
        DeviceStatus s;
        s.key = L"pulsar:" + Hex4(pid);
        s.name = pid == 0x7401 ? L"Pulsar ZYWOO The Chosen X" : L"Pulsar wireless mouse";
        s.kind = DeviceKind::Mouse;
        s.via = pid == 0x7401 ? L"USB cable" : L"2.4 GHz receiver";
        s.connected = false;
        ctx.Add(s, kVid, pid);
    }
}

}

void PollPulsar(PollContext& ctx) { wb_driver_pulsar::PollPulsar(ctx); }
namespace wb_driver_pwnage {
// Pwnage PUC Pro Symm 3 mouse on its receiver (3662:2012). Protocol from Pwnage's Drivers Hub web app
// (pwnage.com/pages/drivers-hub), confirmed with a USB capture (BatteryHub issue #4974). Vendor collection FF02:0002,
// 17-byte reports with id 08 and a checksum in the last byte:
//   request  08 04 00 ... 49
//   reply    08 04 00 [address 00 00] [length 02] [level %] [charging] ... [checksum]
void PollPwnage(PollContext& ctx) {
    constexpr USHORT kVid = 0x3662, kPid = 0x2012;
    // Byte 16 makes the sum of the whole report 55.
    auto checksum = [](const std::vector<BYTE>& r) {
        unsigned sum = 0;
        for (int i = 0; i < 16; ++i) sum += r[i];
        return (BYTE)(0x55 - sum);
    };
    if (ctx.IsClaimed(kVid, kPid)) return;
    for (const HidColl* c : ctx.Find(kVid, kPid, [](const HidColl& c) {
             return c.iface == 1 && c.page() == 0xFF02 && c.usage() == 0x0002 && c.inLen() == 17 && c.outLen() == 17;
         })) {
        HidDev d;
        if (!d.Open(*c)) continue;
        std::vector<BYTE> req(17, 0);
        req[0] = 0x08;
        req[1] = 0x04;
        req[16] = checksum(req);
        DeviceStatus s;
        if (!AskHid(d, req, 1000, [&](const std::vector<BYTE>& r) {
                if (r.size() != 17 || r[0] != 0x08 || r[1] != 0x04 || r[2] || r[3] || r[4] || r[5] != 2 ||
                    r[16] != checksum(r) || r[6] > 100 || r[7] > 1)
                    return false;
                s.percent = r[6];
                s.charging = r[7] != 0;
                return true;
            }))
            continue;
        s.key = L"pwnage:2012";
        s.name = L"Pwnage PUC Pro Symm 3";
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 1800;
        ctx.Add(s, kVid, kPid);
        break;
    }
}

}

void PollPwnage(PollContext& ctx) { wb_driver_pwnage::PollPwnage(ctx); }
namespace wb_driver_rapoo {
// Rapoo VT gaming mice. Battery is pushed periodically; no commands or handshake are needed.
// Sources:
//  * Official Rapoo Hub (https://hub.rapoo.cn/), VT_nrf54L input-report decoder
//    and hardware manifests: report 07 on FF00:0002, state at byte 7, percent at byte 8,
//    optional mouse PID at 13..14. Connection is the low nibble of byte 1 (0 RF / 1 BT / 2 USB).
//  * https://github.com/PyFlat/Device-Battery-Info (RapooProtocol.cs): older 7-byte BB B0
//    reports on FF00:0002, state at byte 5, percent at byte 6; charging can report 7F (unknown).
//  * VT1 Pro Max (receiver 1233, cable 4433): USBPcap captures from the owner in BatteryHub issue #136
//    show the same passive 7-byte report on interface 1 / FF00:0002, sent without any request:
//    receiver `BB B0 71 84 03 01 64` every ~3.2 s (Rapoo app: 100%), cable while charging
//    `BB B0 71 84 03 02 5F` (state 2 = charging, 95%).
//  * VT3 Pro Max (receiver 24AE:1244, BatteryHub issue #2258): same passive seven-byte BB B0
//    status reports on FF00:0002. Source: https://github.com/zbndev/rapoo_battery
// Legacy BB semantics are restricted to known product IDs; other Telink firmware differs.
//  * VT9 PRO receiver 24AE:1205 (BatteryHub issue #4287, captured by its owner: BB B0 41 40 06 01 28 = 40 %). The
//    other ids in IsLegacyVT3Pro marked untested have the same 7-byte FF00:0002 collection; they are only listened to.
//  * VT3 Max Gen 2 receiver 1417 on another firmware revision (BatteryHub issue #1396) exposes a 13-byte
//    FF00:0002 collection. Rapoo Hub's VT_nrf54L decoder reads report 07 at any length and only
//    takes the optional fields when present, so state/percent at bytes 7/8 still fit; the mouse
//    PID at 13..14 does not, so identity falls back to the receiver PID (same rapoo:4617 key).
//    The VT2 Max receiver 1423 and the VT7 Max cable 4616 show the same 13-byte collection, untested.
//  * Rapoo Gaming Device 24AE:1214 (Discord report) lists the same layout as that 1417 revision:
//    FF00:000E and FF00:0002, no firmware collection (plus FF0B:0104), so its 13-byte FF00:0002 is
//    read the same way. The frames must still pass every check of the Nordic decoder; untested.

namespace {

// Selected names from Rapoo's manifests. Support is determined by the collection and valid
// status frame, so other models on the same protocol work without extending this table.
struct Model { USHORT cable, receiver; const wchar_t* name; };
const Model kModels[] = {
    { 0x4610, 0x1410, L"Rapoo VT0" },
    { 0x4620, 0x1420, L"Rapoo VT0 Max" },
    { 0x4615, 0x1415, L"Rapoo VT1" },
    { 0x4644, 0x1444, L"Rapoo VT1 Max" },
    { 0x4622, 0x1422, L"Rapoo VT2" },
    { 0x4623, 0x1423, L"Rapoo VT2 Max" },
    { 0x4612, 0x1412, L"Rapoo VT3" },
    { 0x4617, 0x1417, L"Rapoo VT3 Max (Gen 2)" },
    { 0x4B06, 0x1B06, L"Rapoo VT3 Max V2" },
    { 0x4611, 0x1411, L"Rapoo VT3S" },
    { 0x4621, 0x1421, L"Rapoo VT3S Max" },
    { 0x4613, 0x1413, L"Rapoo VT7" },
    { 0x4616, 0x1416, L"Rapoo VT7 Max" },
    { 0x4614, 0x1414, L"Rapoo VT9 (Gen 2)" },
    { 0x4618, 0x1418, L"Rapoo VT9 Max" },
    { 0x4415, 0x1215, L"Rapoo VT3 Pro" },
    { 0x4433, 0x1233, L"Rapoo VT1 Pro Max" },
    // Receivers without a known cable id: the receiver is the identity.
    { 0x185A, 0x185A, L"Rapoo VT9 PRO" },
    { 0x1200, 0x1200, L"Rapoo VT9 Air" },
    { 0x1205, 0x1205, L"Rapoo VT9 PRO" },
    { 0x1211, 0x1211, L"Rapoo VT9 PRO" },
};

const Model* FindModel(USHORT pid) {
    for (const auto& model : kModels)
        if (pid == model.cable || pid == model.receiver) return &model;
    return nullptr;
}

// Mice confirmed to send the 7-byte BB B0 status report.
bool IsLegacyVT3Pro(USHORT pid) {
    return pid == 0x1215 || pid == 0x4415 ||  // VT3 Pro
           pid == 0x1233 || pid == 0x4433 ||  // VT1 Pro Max (issue #136 captures)
           pid == 0x1244 ||                    // VT3 Pro Max receiver (issue #2258)
           // VT9 PRO on its older 1K receiver: BB B0 42 40 06 01 LL every ~3 s (level matched Rapoo's software at
           // 21 % and 37 % on a user's mouse); the VT9 Air's 1200 sends the same frame (mouse_tool,
           // github.com/wjyugutou/mouse_tool, native/src/devices/vt9_air.rs).
           pid == 0x185A || pid == 0x1200 || pid == 0x1205 ||
           // the same collection, untested
           pid == 0x1211 || pid == 0x1214 || pid == 0x1227 || pid == 0x1230 || pid == 0x1231 || pid == 0x1235 ||
           pid == 0x1213 || pid == 0x1845 || pid == 0x184B || pid == 0x1861 ||
           pid == 0x1601 || pid == 0x1844 || pid == 0x1846 || pid == 0x1847 || pid == 0x1849 || pid == 0x1851 ||
           pid == 0x1870 || pid == 0x1871;
}

// Keep open handles between polls (like PollXenta) so Windows buffers passive status reports
// arriving during the 60 s refresh interval instead of missing mice whose push interval is >5 s.
std::map<std::wstring, std::unique_ptr<HidDev>> g_rapoo;  // by collection path

bool DrainQueued(HidDev& d, Rapoo::Battery& battery, Rapoo::Profile profile) {
    bool got = false;
    for (int i = 0; i < 64; i++) {
        std::vector<BYTE> r;
        if (d.Read(r, 30) < 0) break;
        if (Rapoo::DecodeBattery(r.data(), r.size(), battery, profile)) got = true;
    }
    return got;
}

bool WaitBattery(HidDev& d, Rapoo::Battery& battery, Rapoo::Profile profile, ULONGLONG end) {
    do {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        std::vector<BYTE> r;
        if (left <= 0 || d.Read(r, left) < 0) return false;
        if (Rapoo::DecodeBattery(r.data(), r.size(), battery, profile)) return true;
    } while (GetTickCount64() < end);
    return false;
}

bool ReadBattery(std::unique_ptr<HidDev>& slot, const HidColl& c, Rapoo::Battery& battery,
                 Rapoo::Profile profile, bool fresh) {
    if (!fresh && DrainQueued(*slot, battery, profile)) return true;
    // A passive report can take several seconds (VT1 Pro Max ~4 s; VT9 Gen 2 ~5-10 s on first open),
    // so wait up to 5 s when no queued packet was buffered yet. One deadline covers unrelated packets.
    ULONGLONG start = GetTickCount64();
    ULONGLONG end = start + 5000;
    if (WaitBattery(*slot, battery, profile, end)) return true;
    // If a persistent handle failed immediately (e.g. receiver reset between polls), reopen once.
    if (!fresh && GetTickCount64() - start < 50) {
        slot->Close();
        if (slot->Open(c)) return WaitBattery(*slot, battery, profile, end);
    }
    return false;
}

}  // namespace

void PollRapoo(PollContext& ctx) {
    std::set<std::wstring> present;
    for (auto [vid, pid] : ctx.Products(0x24AE)) {
        for (const HidColl* c : ctx.Find(vid, pid, [pid](const HidColl& c) {
                 // The other vendor collections are for configuration/firmware, not battery.
                 return c.page() == 0xFF00 && c.usage() == 0x0002 &&
                        (c.inLen() == 16 || c.inLen() == 19 || (c.inLen() == 13 && (pid == 0x1417 || pid == 0x1214 || pid == 0x1423 || pid == 0x4616)) ||
                         (c.inLen() == 7 && IsLegacyVT3Pro(pid)));
             })) {
            present.insert(c->path);
            auto& slot = g_rapoo[c->path];
            bool fresh = !slot;
            if (fresh) {
                slot = std::make_unique<HidDev>();
                if (!slot->Open(*c)) {
                    g_rapoo.erase(c->path);
                    continue;
                }
            }
            Rapoo::Battery battery;
            auto profile = c->inLen() == 7 ? Rapoo::Profile::LegacyVT3Pro : Rapoo::Profile::Nordic54L;
            if (!ReadBattery(slot, *c, battery, profile, fresh)) continue;

            const Model* model = FindModel(battery.mousePid ? battery.mousePid : pid);
            USHORT identity = model ? (model->cable ? model->cable : model->receiver)
                                    : (battery.mousePid ? battery.mousePid : pid);
            DeviceStatus s;
            s.key = L"rapoo:" + Hex4(identity);
            s.name = model ? model->name : HidProduct(*c);
            // No confirmed cable PID for the 1244 receiver; keep its own identity/key.
            if (pid == 0x1244) s.name = L"Rapoo VT3 Pro Max";
            if (s.name.empty() || s.name == L"Rapoo Gaming Device") s.name = L"Rapoo wireless mouse";
            s.kind = DeviceKind::Mouse;
            if (battery.connection == Rapoo::Connection::Cable ||
                (battery.connection == Rapoo::Connection::Unknown && model && pid == model->cable &&
                 model->cable != model->receiver))
                s.via = L"USB cable";
            else if (battery.connection == Rapoo::Connection::Bluetooth)
                s.via = L"Bluetooth";
            else
                s.via = L"2.4 GHz receiver";
            s.percent = battery.percent;
            s.charging = battery.charging;
            s.graceSec = 1800;  // existing UI keeps the last reading, dimmed, while the mouse sleeps

            // A charging mouse can report through both cable and receiver. Keep a single entry,
            // preferring the cable's state but keeping any available percentage. Claim both
            // products before generic fallbacks.
            auto existing = std::find_if(ctx.out.begin(), ctx.out.end(), [&](const DeviceStatus& other) {
                return other.key == s.key;
            });
            if (existing == ctx.out.end()) ctx.Add(s, vid, pid);
            else {
                if (s.via == L"USB cable") {
                    int receiverPercent = existing->percent;
                    *existing = s;
                    if (existing->percent < 0) existing->percent = receiverPercent;
                } else if (existing->percent < 0 && s.percent >= 0) {
                    existing->percent = s.percent;
                }
                ctx.Claim(vid, pid);
            }
            break;
        }
    }
    for (auto it = g_rapoo.begin(); it != g_rapoo.end();)
        it = present.count(it->first) ? std::next(it) : g_rapoo.erase(it);

    // VT3SE on its 2.4 GHz dongle (24AE:189F, "Rapoo Gaming Device") is asked instead of pushing:
    //   SetFeature  00 | 80 01 00 00 00 00 00 7E   (interface 2, FF02:0001; 7E = FF - (80 + 01))
    //   Input       06 56 PP 00 00 00 00 00        (interface 1, FF01:0001; PP = level 0..100 %)
    // From a USB capture of Rapoo's software and live readings on a VT3SE. Only this read is sent; no reply = asleep or off.
    // The other ids have the same two collections, untested.
    struct Asked { USHORT vid, pid; const wchar_t* key; const wchar_t* name; };
    static const Asked kAsked[] = {
        { 0x24AE, 0x189F, L"rapoo:vt3se", L"Rapoo VT3SE" },
        { 0x24AE, 0x189E, L"rapoo:189E", L"Rapoo VT9SE PLUS" },
        { 0x24AE, 0x1856, L"rapoo:1856", L"Rapoo wireless mouse" },
        { 0x24AE, 0x1869, L"rapoo:1869", L"Rapoo wireless mouse" },
        { 0x1956, 0x3001, L"rapoo:1956:3001", L"Wireless gaming mouse" },
    };
    for (const Asked& asked : kAsked) {
        const USHORT vid = asked.vid, pid = asked.pid;
        if (ctx.IsClaimed(vid, pid)) continue;
        auto inputs = ctx.Find(vid, pid, [](const HidColl& c) { return c.page() == 0xFF01 && c.usage() == 0x0001 && c.inLen() >= 8; });
        auto triggers = ctx.Find(vid, pid, [](const HidColl& c) { return c.page() == 0xFF02 && c.usage() == 0x0001 && c.featLen() == 9; });
        int percent = -1;
        for (const HidColl* in : inputs) {
            for (const HidColl* tr : triggers) {
                HidDev rx, tx;
                if (!rx.OpenReadOnly(*in) && !rx.Open(*in)) continue;
                if (!tx.OpenFeatureOnly(*tr) && !tx.Open(*tr)) continue;
                rx.Flush();
                if (!tx.SetFeature({ 0x00, 0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E })) continue;
                ULONGLONG end = GetTickCount64() + 2000;
                std::vector<BYTE> r;
                for (;;) {
                    int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
                    if (left <= 0 || rx.Read(r, left) < 0) break;
                    if (r.size() >= 3 && r[0] == 0x06 && r[1] == 0x56 && r[2] <= 100) { percent = r[2]; break; }
                }
                if (percent >= 0) break;
            }
            if (percent >= 0) break;
        }
        if (percent >= 0) {
            DeviceStatus s;
            s.key = asked.key;
            s.name = asked.name;
            s.kind = DeviceKind::Mouse;
            s.via = L"2.4 GHz receiver";
            s.percent = percent;
            s.graceSec = 1800;
            ctx.Add(s, vid, pid);
        }
    }
}

}

void PollRapoo(PollContext& ctx) { wb_driver_rapoo::PollRapoo(ctx); }

namespace wb_driver_razer {
// Razer wireless mice, keyboards and dongles (VID 1532).
// 90-byte feature report (report id 0):
//   [0] status  [1] transaction id  [2..3] remaining packets  [4] protocol type  [5] data size
//   [6] command class  [7] command id  [8..87] arguments  [88] crc (xor of 2..87)  [89] reserved
// Battery: class 07 id 80 -> args[1] = 0..255. Charging: class 07 id 84 -> args[1] = 1.
// Reply status: 01 busy, 02 ok, 03 failed, 04 timeout, 05 not supported.
// Use documented keyboard transaction ids; probe the known ids for other models.
// Reference: github.com/openrazer/openrazer (protocol documentation in its driver sources).
namespace {

BYTE KeyboardBatteryTid(USHORT pid) {
    // OpenRazer razerkbd_driver.c: razer_attr_read_charge_level / charge_status.
    switch (pid) {
        case 0x025C: case 0x0271: case 0x0290: case 0x0296:
        case 0x02BA: case 0x02C9: case 0x02D2: case 0x02D5: return 0x9F;  // wireless keyboards
        case 0x0258: case 0x0292: case 0x0298: case 0x02B9:
        case 0x02CD: case 0x02D4: case 0x02D7: return 0x1F;  // wired keyboards / Joro
        case 0x025A: return 0x3F;  // BlackWidow V3 Pro wired
        default: return 0;
    }
}

enum class Rz { Ok, Offline, Unsupported, NoReply };

Rz Command(HidDev& d, BYTE tid, BYTE cls, BYTE id, BYTE size, std::vector<BYTE>& args, BYTE firstArg = 0) {
    std::vector<BYTE> rep(91, 0);  // [0] = report id 0, then the 90-byte report
    BYTE* r = rep.data() + 1;
    r[1] = tid;
    r[5] = size;
    r[6] = cls;
    r[7] = id;
    r[8] = firstArg;
    BYTE crc = 0;
    for (int i = 2; i < 88; i++) crc ^= r[i];
    r[88] = crc;
    std::vector<BYTE> resp;
    bool send = true;
    Rz res = Rz::NoReply;
    const bool slotQuery = cls == 0x00 && id == 0xBF;
    for (int attempt = 0; attempt < (slotQuery ? 4 : 8); attempt++) {
        if (send && !d.SetFeature(rep)) return Rz::NoReply;
        // The slot list is local to the receiver. A long wait lets Synapse replace the reply.
        Sleep(slotQuery || KeyboardBatteryTid(d.coll().pid) ? 5 : (attempt == 0 ? 15 : 40));
        send = true;
        res = Rz::NoReply;
        if (!d.GetFeature(0, resp) || resp.size() < 91) continue;
        const BYTE* a = resp.data() + 1;
        BYTE replyCrc = 0;
        for (int i = 2; i < 88; i++) replyCrc ^= a[i];
        // Synapse shares the feature-report mailbox. A different reply needs a fresh request.
        if (a[1] != tid || a[2] || a[3] || a[4] || a[5] != size || a[6] != cls || a[7] != id ||
            a[88] != replyCrc) continue;
        if (a[0] == 0x01) { send = false; continue; }  // busy: wait for this request to finish
        if (a[0] == 0x02) { args.assign(a + 8, a + 88); return Rz::Ok; }
        if (a[0] == 0x04) { res = Rz::Offline; continue; }  // retry a transient receiver timeout
        if (a[0] == 0x05 || a[0] == 0x03) return Rz::Unsupported;
    }
    return res;
}

std::wstring CleanName(std::wstring n) {
    for (const wchar_t* suffix : { L" Dongle", L" (Wired)", L" (Wireless)", L" Wireless Receiver", L" Receiver", L" HyperSpeed Dongle" }) {
        size_t l = wcslen(suffix);
        if (n.size() > l && n.compare(n.size() - l, l, suffix) == 0) n = n.substr(0, n.size() - l);
    }
    if (n.empty()) n = L"Razer device";
    return n;
}

// Exact keyboard/keypad/laptop and mouse/receiver IDs from OpenRazer (no PID-range assumptions).
// https://github.com/openrazer/openrazer/blob/cd5c4243bfafb08df7e2d2963367c3c150626eac/driver/razerkbd_driver.h
// https://github.com/openrazer/openrazer/blob/cd5c4243bfafb08df7e2d2963367c3c150626eac/driver/razermouse_driver.h
constexpr USHORT kKeyboardPids[] = {
    0x010D, 0x010E, 0x010F, 0x0111, 0x0113, 0x0118, 0x011A, 0x011B, 0x011C, 0x0201,
    0x0202, 0x0203, 0x0204, 0x0205, 0x0207, 0x0208, 0x0209, 0x020F, 0x0210, 0x0211,
    0x0214, 0x0216, 0x0217, 0x021A, 0x021E, 0x021F, 0x0220, 0x0221, 0x0224, 0x0225,
    0x0226, 0x0227, 0x0228, 0x022A, 0x022B, 0x022C, 0x022D, 0x022F, 0x0232, 0x0233,
    0x0234, 0x0235, 0x0237, 0x0239, 0x023A, 0x023B, 0x023F, 0x0240, 0x0241, 0x0243,
    0x0244, 0x0245, 0x0246, 0x024A, 0x024B, 0x024C, 0x024D, 0x024E, 0x0252, 0x0253,
    0x0255, 0x0256, 0x0257, 0x0258, 0x0259, 0x025A, 0x025C, 0x025D, 0x025E, 0x0266,
    0x0268, 0x0269, 0x026A, 0x026B, 0x026C, 0x026D, 0x026E, 0x026F, 0x0270, 0x0271,
    0x0276, 0x0279, 0x027A, 0x0282, 0x0287, 0x028A, 0x028B, 0x028C, 0x028D, 0x028F,
    0x0290, 0x0292, 0x0293, 0x0294, 0x0295, 0x0296, 0x0298, 0x029D, 0x029E, 0x029F,
    0x02A0, 0x02A1, 0x02A2, 0x02A3, 0x02A5, 0x02A6, 0x02A7, 0x02B0, 0x02B6, 0x02B8,
    0x02B9, 0x02BA, 0x02C5, 0x02C6, 0x02C7, 0x02C9 /* BlackWidow V4 Low-profile HyperSpeed */, 0x02CD,
    0x02CF, 0x02D2, 0x02D4, 0x02D5, 0x02D7, 0x02E0, 0x02E1, 0x02EA, 0x0A24,
};

constexpr USHORT kMousePids[] = {
    0x0013, 0x0015, 0x0016, 0x001F, 0x0020, 0x0024, 0x0025, 0x0029, 0x002E, 0x002F,
    0x0032, 0x0034, 0x0036, 0x0037, 0x0038, 0x0039, 0x003E, 0x003F, 0x0040, 0x0041,
    0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0048, 0x004C, 0x004F, 0x0050, 0x0053,
    0x0054, 0x0059, 0x005A, 0x005B, 0x005C, 0x005E, 0x005F, 0x0060, 0x0062, 0x0064,
    0x0065, 0x0067, 0x006A, 0x006B, 0x006C, 0x006E, 0x006F, 0x0070, 0x0071, 0x0072,
    0x0073, 0x0077, 0x0078, 0x007A, 0x007B, 0x007C, 0x007D, 0x0080, 0x0083, 0x0084,
    0x0085, 0x0086, 0x0088, 0x008A, 0x008C, 0x008D, 0x008F, 0x0090, 0x0091, 0x0094,
    0x0095, 0x0096, 0x0098, 0x0099, 0x009A, 0x009C, 0x009E, 0x009F, 0x00A1, 0x00A3,
    0x00A5, 0x00A6, 0x00A7, 0x00A8, 0x00AA, 0x00AB, 0x00AF, 0x00B0, 0x00B2, 0x00B3,
    0x00B4, 0x00B6, 0x00B7, 0x00B8, 0x00B9, 0x00BE, 0x00BF, 0x00C0, 0x00C1, 0x00C2,
    0x00C3, 0x00C4, 0x00C5, 0x00C7, 0x00C8, 0x00CB, 0x00CC, 0x00CD, 0x00D0, 0x00D1,
    0x00D3, 0x00D4, 0x00D6, 0x00D7, 0x00DA, 0x00DB, 0x00DE, 0x00DF, 0x00E0, 0x00E5,
    0x00E6,
};

DeviceKind Kind(const std::vector<HidColl>& colls, USHORT vid, USHORT pid) {
    // Both keyboards and mice can expose keyboard AND mouse collections for macros/buttons.
    if (vid == 0x1532) {
        for (USHORT p : kKeyboardPids) if (p == pid) return DeviceKind::Keyboard;
        for (USHORT p : kMousePids) if (p == pid) return DeviceKind::Mouse;
    }
    return KindFromCollections(colls, vid, pid);
}

struct ReceiverSlot {
    USHORT pid;
    BYTE tid;
    bool active;
};

bool ReadReceiverSlots(HidDev& d, std::array<ReceiverSlot, 2>& slots) {
    // HyperSpeed Multi-Device slot list (capture in OpenRazer issue #1892).
    // Each entry is [active, PID high, PID low]. The mouse uses 1F and the keyboard uses 9F.
    std::vector<BYTE> args;
    if (Command(d, 0x1F, 0x00, 0xBF, 0x31, args, 0x10) != Rz::Ok || args[0] != slots.size())
        return false;
    if (args[1] > 1 || args[4] > 1) return false;
    slots = {{
        { static_cast<USHORT>((args[2] << 8) | args[3]), 0x1F, args[1] == 1 },
        { static_cast<USHORT>((args[5] << 8) | args[6]), 0x9F, args[4] == 1 },
    }};
    // A vacant slot falls back to the normal single-device path.
    return slots[0].pid && slots[0].pid != 0xFFFF && slots[1].pid && slots[1].pid != 0xFFFF &&
           slots[0].pid != slots[1].pid;
}

std::wstring SlotName(const PollContext& ctx, USHORT pid, DeviceKind kind) {
    for (const auto& c : ctx.colls) {
        if (c.vid != 0x1532 || c.pid != pid) continue;
        std::wstring name = HidProduct(c);
        if (!name.empty()) return CleanName(name);
    }
    // A child on the shared receiver has no USB product string of its own.
    switch (pid) {
        case 0x00A8: return L"Razer Naga V2 Pro";
        case 0x00DF: return L"Razer Viper V3 Pro SE";
        case 0x0296: return L"Razer DeathStalker V2 Pro Tenkeyless";
        case 0x02D5: return L"Razer BlackWidow V4 Tenkeyless HyperSpeed";
    }
    return std::wstring(kind == DeviceKind::Mouse ? L"Razer Mouse (" : L"Razer Keyboard (") + Hex4(pid) + L")";
}

void SetBatteryReading(DeviceStatus& s, HidDev& d, BYTE tid, Rz res, const std::vector<BYTE>& args) {
    s.connected = res == Rz::Ok;
    if (!s.connected) return;
    s.percent = Clamp100((args[1] * 100 + 127) / 255);
    std::vector<BYTE> ch;
    if (Command(d, tid, 0x07, 0x84, 0x02, ch) == Rz::Ok) s.charging = ch[1] == 1;
}

}  // namespace

void PollRazer(PollContext& ctx) {
    struct LastReading { std::wstring path; DeviceStatus status; };
    static std::map<USHORT, LastReading> lastGood;
    for (auto it = lastGood.begin(); it != lastGood.end();) {
        bool present = false;
        for (const auto& c : ctx.colls)
            if (c.path == it->second.path) { present = true; break; }
        if (present) { ++it; continue; }
        // A removed receiver is different from a mouse sleeping behind it.
        DeviceStatus gone = it->second.status;
        gone.connected = false;
        gone.percent = -1;
        gone.charging = false;
        ctx.out.push_back(gone);
        it = lastGood.erase(it);
    }
    const auto firstRazer = ctx.out.size();
    auto addReading = [&](const DeviceStatus& s, USHORT vid, USHORT pid) {
        // The same device can answer through its cable, its receiver or a shared receiver.
        auto existing = std::find_if(ctx.out.begin() + firstRazer, ctx.out.end(),
                                     [&](const DeviceStatus& o) { return o.key == s.key || o.name == s.name; });
        if (existing == ctx.out.end()) {
            ctx.Add(s, vid, pid);
        } else {
            ctx.Claim(vid, pid);
            if (s.percent >= 0 && existing->percent < 0) {  // a live reading wins over an asleep one
                existing->connected = true;
                existing->percent = s.percent;
                existing->asleep = false;
            }
            existing->charging |= s.charging;
        }
    };
    for (auto [vid, pid] : ctx.Products(0x1532)) {
        DeviceKind kind = Kind(ctx.colls, vid, pid);
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) { return c.featLen() == 91; })) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            std::vector<BYTE> args;
            std::array<ReceiverSlot, 2> slots;
            if ((kind == DeviceKind::Mouse || kind == DeviceKind::Keyboard) && ReadReceiverSlots(d, slots)) {
                for (const auto& slot : slots) {
                    auto res = slot.active ? Command(d, slot.tid, 0x07, 0x80, 0x02, args) : Rz::Offline;
                    if (res != Rz::Ok && res != Rz::Offline) continue;
                    DeviceStatus s;
                    s.key = L"razer:" + Hex4(slot.pid);
                    s.kind = slot.tid == 0x1F ? DeviceKind::Mouse : DeviceKind::Keyboard;
                    s.name = SlotName(ctx, slot.pid, s.kind);
                    s.via = L"Razer receiver";
                    s.graceSec = 120;
                    SetBatteryReading(s, d, slot.tid, res, args);
                    addReading(s, vid, pid);
                }
                ctx.Claim(vid, pid);
                break;
            }

            Rz res = Rz::NoReply;
            BYTE tid = 0;
            bool sawOffline = false;
            BYTE keyboardTid = KeyboardBatteryTid(pid);
            std::vector<BYTE> tids = keyboardTid ? std::vector<BYTE>{ keyboardTid } :
                                                  std::vector<BYTE>{ 0x1F, 0x3F, 0xFF, 0x08, 0x9F };
            for (BYTE t : tids) {
                Rz r = Command(d, t, 0x07, 0x80, 0x02, args);
                if (r == Rz::Ok) { res = r; tid = t; break; }
                sawOffline |= r == Rz::Offline;  // may also mean "wrong transaction id": keep trying
            }
            if (res != Rz::Ok && sawOffline) res = Rz::Offline;
            if (res != Rz::Ok && res != Rz::Offline) continue;

            DeviceStatus s;
            s.key = L"razer:" + Hex4(pid);
            s.name = CleanName(HidProduct(*c));
            s.kind = kind;
            if (s.kind == DeviceKind::Other) s.kind = GuessKind(s.name);
            s.via = L"Razer receiver";
            // The Viper V2 Pro changes PID between its cable (00A5) and its receiver (00A6, BatteryHub PR #1422):
            // one key, so its entry survives a cable change.
            if (pid == 0x00A5 || pid == 0x00A6) {
                s.key = L"razer:00A6";
                if (pid == 0x00A5) s.via = L"USB cable";
            }
            s.graceSec = 120;  // retain the last reading briefly when Synapse prevents a valid reply
            SetBatteryReading(s, d, tid, res, args);
            if (res == Rz::Offline) {
                // Receiver timeouts cannot distinguish sleep from the power switch (BatteryHub PR #3787).
                // Keep a previously seen mouse dimmed while its receiver remains plugged in.
                s.asleep = s.kind == DeviceKind::Mouse && lastGood.count(pid) != 0;
                s.connected = s.asleep;
            } else if (s.kind == DeviceKind::Mouse) {
                lastGood[pid] = { c->path, s };
            }
            addReading(s, vid, pid);
            // A mouse can be paired to the keyboard's receiver and answers there under transaction id 0x1F (0x3F on
            // older mice). It's asked only when no Razer mouse has a USB device of its own, which is read there.
            auto separateMouse = [&](USHORT keyboardPid) {
                for (const auto& col : ctx.colls) {
                    if (col.vid != 0x1532 || col.pid == keyboardPid) continue;
                    if (Kind(ctx.colls, col.vid, col.pid) == DeviceKind::Mouse) return true;
                }
                return false;
            };
            if (keyboardTid == 0x9F && !separateMouse(pid)) {
                for (BYTE mt : { (BYTE)0x1F, (BYTE)0x3F }) {
                    std::vector<BYTE> margs;
                    Rz mr = Command(d, mt, 0x07, 0x80, 0x02, margs);
                    if (mr == Rz::Offline || mr == Rz::NoReply) break;
                    if (mr != Rz::Ok || margs.size() < 2) continue;
                    DeviceStatus m;
                    m.key = L"razer:" + Hex4(pid) + (mt == 0x1F ? L":1F" : L":3F");
                    m.name = L"Razer mouse";
                    m.kind = DeviceKind::Mouse;
                    m.via = L"Razer receiver";
                    m.graceSec = 120;
                    m.percent = Clamp100((margs[1] * 100 + 127) / 255);
                    std::vector<BYTE> ch;
                    if (Command(d, mt, 0x07, 0x84, 0x02, ch) == Rz::Ok && ch.size() > 1) m.charging = ch[1] == 1;
                    addReading(m, vid, pid);
                    break;
                }
            }
            break;
        }
    }
}

}

void PollRazer(PollContext& ctx) { wb_driver_razer::PollRazer(ctx); }

namespace wb_driver_razer_headset {
// Razer BlackShark headsets with their own vendor protocol (not the 90-byte Razer feature report).
//
// BlackShark V3 / V3 Pro (1532:0576/0577 V3 Pro, 0579/057A V3, 0A4E/0A55 V3 Pro for Xbox, 101B V3 Pro for
// PlayStation receiver), interface 5; V3 X further down. The other console editions have the same FF14:0001
// collection there, untested.
// 64-byte output report 02: [02][00][60][00 00][00][size][00 00][dir][class][sub][argc][args]..
// [62] = XOR of bytes 0..61. GET battery = class 21 -> reply args [level %][charging]; class 2A ->
// args [cable]. The receiver answers level FF while the headset is off.
// The headset drops its 2.4 GHz link if the battery is queried every few seconds, so it is asked at
// most once every 5 minutes and the last reading is reused in between.
// Protocol from OpenRazer PR #2794 (docs/v3_pro_protocol.md) and github.com/ReedME/omarchy-blackshark-v3.
//
// BlackShark V2 Pro (2020), receiver 1532:0528, and Barracuda X (2021), receiver 1532:0536, use the
// Avnera battery query via 64-byte feature report FF on interface 3, FF00:0001.
// The Barracuda X reply header, voltage and percentage were confirmed on its 2.4 GHz receiver.
// Request from https://github.com/openrazer/openrazer/issues/1280#issuecomment-1094116217.
// Reply and power states documented in https://github.com/HeyOkay/HaloBattery/blob/main/providers/blackshark2020.py.
namespace {

constexpr ULONGLONG kMinIntervalMs = 5 * 60 * 1000;

std::vector<BYTE> Packet(BYTE dir, BYTE cls) {
    std::vector<BYTE> b(64, 0);
    b[0] = 0x02;
    b[2] = 0x60;
    b[6] = 0x04;  // data size: dir, class, sub, argc
    b[9] = dir;
    b[10] = cls;
    BYTE crc = 0;
    for (int i = 0; i < 62; i++) crc ^= b[i];
    b[62] = crc;
    return b;
}

bool Get(HidDev& d, BYTE cls, std::vector<BYTE>& reply) {
    if (!d.Write(Packet(0x80, cls))) return false;
    ULONGLONG end = GetTickCount64() + 600;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (d.Read(reply, left) < 15) return false;
        if (reply[0] == 0x02 && reply[2] == 0x60 && reply[10] == cls) return true;
    }
    return false;
}

struct Cached { ULONGLONG at = 0; DeviceStatus status; bool valid = false; };
std::map<USHORT, Cached> g_cache;

const wchar_t* Name(USHORT pid) {
    if (pid == 0x0A4E || pid == 0x0A55) return L"Razer BlackShark V3 Pro for Xbox";
    if (pid == 0x101B || pid == 0x101C) return L"Razer BlackShark V3 Pro for PlayStation";
    if (pid == 0x0A51 || pid == 0x0A58) return L"Razer BlackShark V3 for Xbox";
    if (pid == 0x101E) return L"Razer BlackShark V3 for PlayStation";
    return (pid == 0x0576 || pid == 0x0577) ? L"Razer BlackShark V3 Pro" : L"Razer BlackShark V3";
}
// The lower id of each pair is the USB cable, the higher one the wireless receiver (0579 cable / 057A receiver),
// except for the PlayStation V3 Pro.
bool Cable(USHORT pid) { return pid == 0x0576 || pid == 0x0579 || pid == 0x0A4E || pid == 0x0A51 || pid == 0x101C; }

// ---- Barracuda X Chroma: MediaTek vendor HID of the BlackShark V2 HyperSpeed -------------------------
// Based on justik13/razer-blackshark-v2-hyperspeed-webhid (MIT).
// HID report: [02][00][60|seq][00 00 00][04][00][00][80][cmd][00][00]...[xor][00].
// Only GET 0x21 (battery) and GET 0x2A (charging) are issued; no settings are modified.

std::vector<BYTE> HsQueryFrame(BYTE cmd, BYTE seq) {
    std::vector<BYTE> b(64, 0);
    b[0] = 0x02; // report ID, excluded from WebHID payload, included in Win32 Write
    b[2] = seq;
    b[6] = 0x04; // GET request length
    b[9] = 0x80; // route from RF dongle to headset
    b[10] = cmd;
    BYTE checksum = 0;
    for (int i = 0; i < 62; ++i) checksum ^= b[i];
    b[62] = checksum;
    return b;
}

// The Win32 HID layer returns the report ID in r[0] for numbered reports.
// WebHID's payload offsets are therefore shifted by one here.
bool ParseHsReply(const std::vector<BYTE>& r, BYTE cmd, BYTE seq, int& value) {
    if (r.size() < 64 || r[0] != 0x02 || r[2] != seq || r[10] != cmd || r[12] < 1) return false;
    BYTE checksum = 0;
    for (int i = 1; i < 62; ++i) checksum ^= r[i];
    if (checksum != r[62]) return false;
    // Chroma uses the fixed 0x60 transaction ID. Check the whole reply header to
    // reject stale events, receiver replies and error status (no headset online).
    if (r[1] != 0x02 || r[3] != 0 || r[4] != 0 || r[5] != 0 ||
        r[6] != 0x05 || r[7] != 0 || r[8] != 0x80 || r[9] != 0x80 ||
        r[11] != 0x01 || r[12] != 0x01) return false;
    value = r[13];
    return true;
}

int HsQuery(HidDev& d, BYTE cmd) {
    const BYTE seq = 0x60;
    d.Flush();
    if (!d.Write(HsQueryFrame(cmd, seq))) return -1;
    const ULONGLONG end = GetTickCount64() + 650;
    std::vector<BYTE> r;
    while (GetTickCount64() < end) {
        int remaining = static_cast<int>(end - GetTickCount64());
        if (d.Read(r, remaining) < 0) break;
        int value = -1;
        if (ParseHsReply(r, cmd, seq, value)) return value;
    }
    return -1;
}

// Barracuda X Chroma (1532:0574): verified 0x60 / GET 21, 2A protocol.
// Device captures: tochtlani/synapseless PROTOCOL.md and itayavra/batterywatch#55.
// The receiver exposes FF14:0001 on interface 3. The headset does not answer when off.
void PollBarracudaXChroma(PollContext& ctx) {
    constexpr USHORT vid = 0x1532, pid = 0x0574;
    if (ctx.IsClaimed(vid, pid)) return;
    auto colls = ctx.Find(vid, pid, [](const HidColl& c) {
        return c.iface == 3 && c.page() == 0xFF14 && c.usage() == 0x0001 &&
               c.outLen() >= 64 && c.inLen() >= 64;
    });
    for (const HidColl* c : colls) {
        HidDev d;
        if (!d.Open(*c)) continue;
        const int level = HsQuery(d, 0x21);
        if (level < 0 || level > 100) continue;
        const int charge = HsQuery(d, 0x2A);
        DeviceStatus s;
        s.key = L"barracuda:" + Hex4(pid);
        s.name = L"Razer Barracuda X Chroma";
        s.kind = DeviceKind::Headset;
        s.via = L"2.4 GHz receiver";
        s.percent = level;
        s.charging = charge == 1;
        ctx.Add(s, vid, pid);
        return;
    }
}

void PollRazerAvneraHeadset(PollContext& ctx, USHORT pid, const wchar_t* name, const wchar_t* key, int iface = 3,
                            bool nari = false) {
    constexpr USHORT vid = 0x1532;
    constexpr int reportLen = 64, maxReads = 5;
    constexpr BYTE reply[] = { 0xFF, 0x0F, 0x05, 0xFE, 0x12, 0x04, 0x1F, 0x08, 0x05 };
    constexpr BYTE stale[] = { 0xFF, 0x01, 0x00, 0xFE, 0x12, 0x04, 0x1F, 0x08, 0x05 };
    if (ctx.IsClaimed(vid, pid)) return;
    auto colls = ctx.Find(vid, pid, [iface](const HidColl& c) {
        return c.iface == iface && c.page() == 0xFF00 && c.usage() == 0x0001 && c.featLen() == reportLen;
    });
    for (const HidColl* c : colls) {
        HidDev d;
        if (!d.OpenFeatureOnly(*c)) continue;
        if (!d.SetFeature({ 0xFF, 0x0A, 0x00, 0xFD, 0x04, 0x12, 0xF1, 0x02, 0x05 })) continue;

        std::vector<BYTE> r;
        for (int read = 0; read < maxReads; ++read) {
            Sleep(100);  // Synapse waits about 100 ms for the receiver to fetch headset status.
            if (!d.GetFeature(0xFF, r) || r.size() != reportLen) continue;
            const bool fresh = std::equal(std::begin(reply), std::end(reply), r.begin());
            // Give an in-flight request time to replace the old payload before reporting offline.
            const bool offline = read == maxReads - 1 && std::equal(std::begin(stale), std::end(stale), r.begin());
            if (!fresh && !offline) continue;

            DeviceStatus s;
            s.key = key;
            s.name = name;
            s.kind = DeviceKind::Headset;
            s.via = L"2.4 GHz receiver";
            s.millivolts = fresh ? (r[12] << 8) | r[13] : 0;
            s.connected = s.millivolts != 0;
            if (s.connected) {
                // The Nari has its cable state in byte 9: 03 on battery, 05 charging, 06 charged (NariMeter).
                s.charging = r[11] == 0x09 || (nari && r[9] == 0x05);
                // A BlackShark receiver can jump to 80% as soon as charging starts, even from 10%.
                if (!s.charging && r[14] <= 100) s.percent = r[14];
            }
            ctx.Add(s, vid, pid);
            return;
        }
    }
}

// BlackShark V3 X (1532:057D HyperSpeed dongle, 057C cable): a different protocol on interface 0. The 0A5B (Xbox)
// and 1021 (PlayStation) receivers have the same feature collection, untested.
// 64-byte feature report 07: [07][status][txid][00 00 00][argc][class][cmd][args].. [62] = XOR of 3..60.
// Battery = class 07 cmd 80 -> args[1] is the level %; cmd 84 -> args[1] is charging.
// Status 02 = success, 01 = busy; anything else (e.g. headset off) is a failure.
// Protocol from OpenRazer PR #2899, verified upstream on a 057D dongle.
bool V3xGet(HidDev& d, BYTE cmd, BYTE& value) {
    static BYTE txid = 0x40;
    for (int attempt = 0; attempt < 4; attempt++) {
        std::vector<BYTE> req(64, 0);
        req[0] = 0x07;
        req[2] = ++txid;
        req[6] = 0x02;
        req[7] = 0x07;
        req[8] = cmd;
        BYTE crc = 0;
        for (int i = 3; i <= 60; i++) crc ^= req[i];
        req[62] = crc;
        if (!d.SetFeature(req)) return false;
        Sleep(60);
        std::vector<BYTE> r;
        if (!d.GetFeature(0x07, r) || r.size() < 63) continue;
        if (r[2] != txid || r[7] != 0x07 || r[8] != cmd || r[6] < 2) continue;
        if (r[1] != 0x02 && r[1] != 0x01) return false;
        value = r[10];
        return true;
    }
    return false;
}

void PollBlackSharkV3X(PollContext& ctx) {
    for (USHORT pid : { (USHORT)0x057D, (USHORT)0x057C, (USHORT)0x0A5B, (USHORT)0x1021 }) {
        if (ctx.IsClaimed(0x1532, pid)) continue;
        auto colls = ctx.Find(0x1532, pid, [](const HidColl& c) { return c.iface == 0 && c.featLen() >= 64; });
        if (colls.empty()) continue;
        ctx.Claim(0x1532, pid);  // also when it doesn't answer, so that the generic Razer driver leaves it alone
        Cached& cache = g_cache[pid];
        if (cache.at && GetTickCount64() - cache.at < kMinIntervalMs) {
            if (cache.valid) ctx.Add(cache.status, 0x1532, pid);
            continue;
        }
        cache = { GetTickCount64() };  // a failed attempt counts too
        HidDev d;
        if (!d.OpenFeatureOnly(*colls[0])) continue;
        BYTE level = 0, charging = 0;
        if (!V3xGet(d, 0x80, level) || level > 100) continue;
        V3xGet(d, 0x84, charging);
        DeviceStatus s;
        s.key = L"blackshark:" + Hex4(pid);
        s.name = pid == 0x0A5B ? L"Razer BlackShark V3 X for Xbox"
               : pid == 0x1021 ? L"Razer BlackShark V3 X for PlayStation" : L"Razer BlackShark V3 X";
        s.kind = DeviceKind::Headset;
        s.via = pid == 0x057C ? L"USB cable" : L"2.4 GHz receiver";
        s.percent = level;
        s.charging = charging == 1;
        cache.status = s;
        cache.valid = true;
        ctx.Add(s, 0x1532, pid);
    }
}

}  // namespace

void PollRazerHeadsets(PollContext& ctx) {
    PollBarracudaXChroma(ctx);
    PollRazerAvneraHeadset(ctx, 0x0528, L"Razer BlackShark V2 Pro (2020)", L"blackshark:0528");
    PollRazerAvneraHeadset(ctx, 0x0536, L"Razer Barracuda X (2021)", L"barracuda:0536");
    // Razer Nari (051C): the same status request on interface 5, from the Synapse capture in
    // Modzeleczek/RazerNariBatteryLevel and BrimDeck (Apache-2.0, RazerHeadsets.cs);
    // the level comes in coarse steps (100 / 80 / 50 / 30 / 10). Untested here.
    PollRazerAvneraHeadset(ctx, 0x051C, L"Razer Nari", L"razer:nari:051c", 5, true);
    PollRazerAvneraHeadset(ctx, 0x051A, L"Razer Nari Ultimate", L"razer:nari:051a", 5, true);  // same layout, untested
    PollBlackSharkV3X(ctx);
    for (USHORT pid : { (USHORT)0x0576, (USHORT)0x0577, (USHORT)0x0579, (USHORT)0x057A, (USHORT)0x0A4E,
                        (USHORT)0x0A55, (USHORT)0x101B, (USHORT)0x0A51, (USHORT)0x0A58, (USHORT)0x101C,
                        (USHORT)0x101E }) {
        if (ctx.IsClaimed(0x1532, pid)) continue;
        auto colls = ctx.Find(0x1532, pid, [](const HidColl& c) { return c.iface == 5 && c.outLen() >= 64 && c.inLen() >= 15; });
        if (colls.empty()) continue;
        ctx.Claim(0x1532, pid);  // also when it doesn't answer, so that the generic Razer driver leaves it alone
        Cached& cache = g_cache[pid];
        if (cache.at && GetTickCount64() - cache.at < kMinIntervalMs) {
            if (cache.valid) ctx.Add(cache.status, 0x1532, pid);
            continue;
        }
        cache = { GetTickCount64() };  // a failed attempt counts too
        HidDev d;
        if (!d.Open(*colls[0])) continue;
        // Handshake the headset expects before reads (init, charging state on both links).
        d.Write(Packet(0x00, 0x02));
        d.Write(Packet(0x00, 0x2A));
        d.Write(Packet(0x80, 0x2A));
        Sleep(250);
        d.Flush();
        std::vector<BYTE> r;
        if (!Get(d, 0x21, r)) continue;
        DeviceStatus s;
        s.key = L"blackshark:" + Hex4(pid);
        s.name = Name(pid);
        s.kind = DeviceKind::Headset;
        s.via = Cable(pid) ? L"USB cable" : L"2.4 GHz receiver";
        if (r[13] > 100) {
            s.connected = false;
        } else {
            std::vector<BYTE> cableState;
            const bool cableCharging = Get(d, 0x2A, cableState) && cableState[13] == 1;
            s.percent = r[13];
            s.charging = r[14] != 0 || cableCharging;
        }
        cache.status = s;
        cache.valid = true;
        ctx.Add(s, 0x1532, pid);
    }
}

}

void PollRazerHeadsets(PollContext& ctx) { wb_driver_razer_headset::PollRazerHeadsets(ctx); }

namespace wb_driver_razer_kraken_v3pro {
// Razer Kraken V3 Pro headset over its HyperSpeed dongle (1532:052C).
//
// Not the Razer HID protocol: the dongle's HID interface has media keys only; its settings channel is the
// USB CDC serial port (interface 4, "USB Serial Device (COMn)"). Protocol as documented by
// razer-peripherals-protocol (github.com/immortalbob/razer-peripherals-protocol, razer-kraken-v3-pro.md,
// from USB captures of Synapse, observed on Windows with the inbox usbser driver) and OmaKraken (MIT,
// github.com/Dankestrick/OmaKraken). HCI-style frames at 9600 8N1:
//
//   request  01 F3 FF 18 02 20 24 00 ... 00            28 bytes: vendor command FFF3, read (20), command 24
//   reply    04 0E 1C 01 F3 FF 00 02 20 24 V0 V1 V2 V3  31 bytes; V0 bit 2 = charging, V3 = level % (10 % steps)
//   events   04 FF 01 E8 / E9                          headset link up / down
//
// A headset that is off gives no reply at all. Only this read is sent. The port can have one owner only,
// so nothing is opened while Razer Synapse runs (it would lose the headset otherwise). Untested here.
namespace {

constexpr USHORT kVid = 0x1532, kPid = 0x052C;

std::vector<std::wstring> FindPorts() {
    std::vector<std::wstring> out;
    HDEVINFO di = SetupDiGetClassDevsW(&GUID_DEVCLASS_PORTS, nullptr, nullptr, DIGCF_PRESENT);
    if (di == INVALID_HANDLE_VALUE) return out;
    SP_DEVINFO_DATA dd{ sizeof(dd) };
    for (DWORD i = 0; SetupDiEnumDeviceInfo(di, i, &dd); i++) {
        wchar_t inst[512];
        if (!SetupDiGetDeviceInstanceIdW(di, &dd, inst, 512, nullptr)) continue;
        std::wstring id = inst;
        for (auto& ch : id) ch = towupper(ch);
        if (id.find(L"VID_1532&PID_052C") == std::wstring::npos) continue;
        HKEY k = SetupDiOpenDevRegKey(di, &dd, DICS_FLAG_GLOBAL, 0, DIREG_DEV, KEY_READ);
        if (k == INVALID_HANDLE_VALUE) continue;
        wchar_t name[32] = {};
        DWORD sz = sizeof(name) - sizeof(wchar_t), type = 0;
        if (RegQueryValueExW(k, L"PortName", nullptr, &type, (BYTE*)name, &sz) == ERROR_SUCCESS && type == REG_SZ) out.push_back(name);
        RegCloseKey(k);
    }
    SetupDiDestroyDeviceInfoList(di);
    return out;
}

bool SynapseRunning() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return true;
    PROCESSENTRY32W e{ sizeof(e) };
    bool found = false;
    for (BOOL more = Process32FirstW(snap, &e); more && !found; more = Process32NextW(snap, &e)) {
        std::wstring n = e.szExeFile;
        for (auto& ch : n) ch = towlower(ch);
        found = n.rfind(L"razer synapse", 0) == 0;
    }
    CloseHandle(snap);
    return found;
}

// Finds the status reply in the byte stream; true with (level, charging).
bool FindStatus(const std::vector<BYTE>& buf, int& level, bool& charging) {
    size_t i = 0;
    while (i < buf.size()) {
        if (buf[i] != 0x04) { i++; continue; }
        if (i + 2 >= buf.size()) return false;
        size_t end = i + 3 + buf[i + 2];
        if (end > buf.size()) return false;
        const BYTE* p = buf.data() + i;
        if (end - i >= 14 && p[1] == 0x0E && p[2] == 0x1C && p[3] == 0x01 && p[4] == 0xF3 && p[5] == 0xFF && p[7] == 0x02 &&
            p[8] == 0x20 && p[9] == 0x24 && p[13] <= 100) {
            level = p[13];
            charging = (p[10] & 0x04) != 0;
            return true;
        }
        i = end;
    }
    return false;
}

}  // namespace

void PollRazerKrakenV3Pro(PollContext& ctx) {
    // The dongle's HID interface shows it is plugged in; only then are serial ports looked up.
    if (ctx.IsClaimed(kVid, kPid) || ctx.Find(kVid, kPid, [](const HidColl&) { return true; }).empty() || SynapseRunning()) return;
    for (const std::wstring& port : FindPorts()) {
        HANDLE h = CreateFileW((L"\\\\.\\" + port).c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;
        DCB dcb{ sizeof(dcb) };
        GetCommState(h, &dcb);
        dcb.BaudRate = CBR_9600;
        dcb.ByteSize = 8;
        dcb.Parity = NOPARITY;
        dcb.StopBits = ONESTOPBIT;
        dcb.fBinary = TRUE;
        dcb.fOutxCtsFlow = dcb.fOutxDsrFlow = FALSE;
        dcb.fOutX = dcb.fInX = FALSE;
        COMMTIMEOUTS to{};
        to.ReadIntervalTimeout = 50;
        to.ReadTotalTimeoutConstant = 200;
        to.WriteTotalTimeoutConstant = 300;
        BYTE req[28] = { 0x01, 0xF3, 0xFF, 0x18, 0x02, 0x20, 0x24 };
        DWORD n = 0;
        bool ok = SetCommState(h, &dcb) && SetCommTimeouts(h, &to);
        if (ok) PurgeComm(h, PURGE_RXCLEAR | PURGE_TXCLEAR);
        if (!ok || !WriteFile(h, req, sizeof(req), &n, nullptr) || n != sizeof(req)) {
            CloseHandle(h);
            continue;
        }
        std::vector<BYTE> buf;
        int level = -1;
        bool charging = false, found = false;
        ULONGLONG end = GetTickCount64() + 700;
        while (!found && (LONGLONG)end - (LONGLONG)GetTickCount64() > 0 && buf.size() < 4096) {
            BYTE chunk[128];
            if (!ReadFile(h, chunk, sizeof(chunk), &n, nullptr)) break;
            buf.insert(buf.end(), chunk, chunk + n);
            found = FindStatus(buf, level, charging);
        }
        CloseHandle(h);
        DeviceStatus s;
        s.key = L"razer:kraken-v3-pro";
        s.name = L"Razer Kraken V3 Pro";
        s.kind = DeviceKind::Headset;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 300;
        if (found) {
            s.percent = level;
            s.charging = charging;
        } else {
            s.connected = false;  // no reply: the headset is off
        }
        ctx.Add(s, kVid, kPid);
        return;
    }
}

}

void PollRazerKrakenV3Pro(PollContext& ctx) { wb_driver_razer_kraken_v3pro::PollRazerKrakenV3Pro(ctx); }
namespace wb_driver_roccat {
// ROCCAT Syn Max Air headset (1E7D:3A3F) on its 2.4 GHz receiver, a Turtle Beach "Stellar Wireless" platform
// sold under the ROCCAT brand (the Stealth 600 / 700 Gen 2 family uses the same receiver layout).
// Protocol captured with USBPcap from ROCCAT Swarm (firmware 1.08).
//   The receiver's vendor collection FF00:0001 (interface 0) has 64-byte unnumbered input and output reports and
//   relays one request to the headset, the same request Swarm sends every 6 s:
//     request  8A 07 06 01
//     reply    8A 83 06 02 LL 00 V1 V1 V2 V2 CC
//              LL     coarse level 0..5 (what Swarm displays; 6 while charging)
//              V1 V1  cell voltage in mV, little-endian, 20 mV resolution (50 0F = 3920 mV)
//              V2 V2  second (filtered) voltage
//              CC     01 while charging / on the dock
//   Byte 0 is a tag the headset echoes, so the reply can be told from the unsolicited E0..E6 event reports
//   (mic arm, wheels) the headset pushes on the same collection. No reply within 1.5 s: headset switched off or
//   asleep while the receiver stays enumerated.
// Percent comes from a voltage curve measured on one unit over a full discharge under typical load (audio and
// RGB on): 14.5 h from 4080 mV to 3660 mV, about 16 h in total, which matches the manufacturer's rating. While
// charging the terminal voltage jumps by 200-300 mV within minutes and says little about the state of charge, so
// only the device's own level is shown then. Nothing on the headset is changed; the request is read-only.

namespace {

constexpr USHORT kVid = 0x1E7D;
constexpr USHORT kSynMaxAir = 0x3A3F;

// Discharging under load: voltage (mV) -> percent, measured on hardware.
struct Point { int mv, pct; };
const Point kDischarge[] = { { 4080, 100 }, { 4040, 97 }, { 4000, 92 }, { 3960, 86 }, { 3920, 78 }, { 3900, 74 },
                             { 3880, 70 },  { 3840, 66 }, { 3820, 63 }, { 3800, 60 }, { 3780, 53 }, { 3760, 45 },
                             { 3740, 34 },  { 3720, 26 }, { 3700, 20 }, { 3680, 15 }, { 3660, 11 }, { 3640, 7 },
                             { 3600, 3 },   { 3500, 0 } };

}  // namespace

int RoccatSynPercentFromMillivolts(int mv) {
    const size_t n = sizeof(kDischarge) / sizeof(kDischarge[0]);
    if (mv >= kDischarge[0].mv) return kDischarge[0].pct;
    if (mv <= kDischarge[n - 1].mv) return kDischarge[n - 1].pct;
    for (size_t i = 0; i + 1 < n; i++) {
        const Point& a = kDischarge[i];
        const Point& b = kDischarge[i + 1];
        if (mv <= a.mv && mv >= b.mv) return b.pct + (mv - b.mv) * (a.pct - b.pct) / (a.mv - b.mv);
    }
    return 0;
}

// Decodes the 8A 83 06 02 ... status reply (hidapi-style buffer, r[0] == 0x8A). False when it is not one.
bool RoccatSynDecode(const std::vector<BYTE>& r, DeviceStatus& s) {
    if (r.size() < 10 || r[0] != 0x8A || r[1] != 0x83 || r[2] != 0x06) return false;
    const int level = r[4];
    const int mv = r[6] | (r[7] << 8);
    const bool charging = r.size() > 10 && r[10] == 0x01;
    s.kind = DeviceKind::Headset;
    s.millivolts = mv;
    s.charging = charging;
    s.connected = true;
    if (charging) {
        // Terminal voltage says little while charging: show the device's own coarse level.
        s.percent = -1;
        s.levelText = mv >= 4180 ? L"Full" : L"Charging";
        s.detailText = std::to_wstring(mv) + L" mV, level " + std::to_wstring(level < 5 ? level : 5) + L"/5";
    } else {
        s.percent = RoccatSynPercentFromMillivolts(mv);
        s.detailText = std::to_wstring(mv) + L" mV, level " + std::to_wstring(level < 5 ? level : 5) + L"/5";
    }
    return true;
}

namespace {

// Sends the status request and waits for the reply with our tag, skipping the headset's event reports.
bool Query(HidDev& d, std::vector<BYTE>& reply) {
    d.Flush();
    if (!d.Write({ 0x00, 0x8A, 0x07, 0x06, 0x01 })) return false;
    const ULONGLONG deadline = GetTickCount64() + 1500;
    for (;;) {
        ULONGLONG now = GetTickCount64();
        if (now >= deadline) return false;
        std::vector<BYTE> r;
        if (d.Read(r, (int)(deadline - now)) <= 0) return false;
        if (!r.empty() && r[0] == 0x8A) {
            reply = r;
            return true;
        }
    }
}

// ROCCAT Kone Pro Air: its 2.4 GHz dongle (2C8E, vendor page FF00) and the mouse on its cable (2C92, FF13 on
// interface 1), 64-byte unnumbered frames. Request 90 0A; answer 90 0A 04 00 00 LL (level %), 90 0A 03 .. =
// asleep. Request from eruption (roccat_kone_pro_air.rs) and OpenMouse mouse-protocol
// (docs/roccat-kone-pro-air-testing.md, whose capture matched byte 5 with Swarm's battery log). Not confirmed on hardware.
void PollKoneProAir(PollContext& ctx) {
    struct Link { USHORT pid, page; int iface; bool cable; };
    for (const Link& l : { Link{ 0x2C8E, 0xFF00, -1, false }, Link{ 0x2C92, 0xFF13, 1, true } }) {
        if (ctx.IsClaimed(0x1E7D, l.pid)) continue;
        auto colls = ctx.Find(0x1E7D, l.pid, [&l](const HidColl& c) {
            return c.page() == l.page && (l.iface < 0 || c.iface == l.iface) && c.inLen() == 65 && c.outLen() == 65;
        });
        if (colls.empty()) continue;
        HidDev d;
        if (!d.Open(*colls[0])) continue;
        DeviceStatus s;
        s.key = L"roccat:kone-pro-air";
        s.name = L"ROCCAT Kone Pro Air";
        s.kind = DeviceKind::Mouse;
        s.via = l.cable ? L"USB cable" : L"2.4 GHz receiver";
        s.graceSec = 1800;
        s.connected = false;
        d.Flush();
        if (d.Write({ 0x00, 0x90, 0x0A })) {
            std::vector<BYTE> r;
            ULONGLONG end = GetTickCount64() + 600;
            for (;;) {
                int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
                if (left <= 0 || d.Read(r, left) < 0) break;
                if (r.size() >= 6 && r[0] == 0x90 && r[1] == 0x0A && r[2] == 0x04 && r[5] >= 1 && r[5] <= 100) {
                    s.percent = r[5];
                    s.connected = true;
                    s.charging = l.cable;
                    break;
                }
            }
        }
        if (!s.connected && l.cable) continue;
        // The mouse on its cable beside its dongle is one entry, shown as charging.
        bool merged = false;
        for (auto& o : ctx.out)
            if (o.key == s.key) {
                if (s.connected) o = s;
                merged = true;
            }
        if (merged) ctx.Claim(0x1E7D, l.pid);
        else ctx.Add(s, 0x1E7D, l.pid);
    }
}

// ROCCAT Kone XP Air battery reply, in the 30-byte feature report 06 on FF03:FF00:
//   request  06 <target> <cmd> 07 <len=0>
//   reply    06 <target> <cmd> <status> <len> <data...>   (data starts at byte 5)
// Command 44 with status 08: data byte 1 = 0 on the cable / charging and 1 over the 2.4 GHz link, byte 2 = level
// in percent (the firmware rounds it to 10).
namespace roccat_xp_air {

constexpr BYTE kReportId = 0x06, kCmdBattery = 0x44, kOpRead = 0x07, kStatusOk = 0x08;

bool ParseBatteryReply(const std::vector<BYTE>& reply, int& percent, bool& charging) {
    if (reply.size() < 8 || reply[0] != kReportId || reply[2] != kCmdBattery || reply[3] != kStatusOk) return false;
    if (reply[6] > 1 || reply[7] > 100) return false;
    percent = reply[7];
    charging = reply[6] == 0;
    return true;
}

}  // namespace roccat_xp_air

// ROCCAT Kone XP Air: cable 1E7D:2CB2 (target 0) and dongle 1E7D:2CB6 (target 1), 30-byte feature
// report 06 on FF03:FF00 (interface 2). Protocol from konexp docs/PROTOCOL-XP-AIR.md, confirmed on
// hardware. The dongle answers 0c to every request until Swarm's link check ran; Swarm also writes
// 4e ("software active") afterwards, which this driver does not send because it is not a read.
// The Turtle Beach Kone XP Air dongle 10F5:5017 (BatteryHub issue #4984, confirmed on hardware) speaks the same protocol,
// but its answers come late: the feature report holds an older reply for up to a second.
bool XpAirRead(HidDev& d, BYTE target, BYTE cmd, BYTE op, std::vector<BYTE>& reply) {
    std::vector<BYTE> req(30, 0);
    req[0] = roccat_xp_air::kReportId;
    req[1] = target;
    req[2] = cmd;
    req[3] = op;
    req[4] = 0;  // no request payload
    d.Flush();
    if (!d.SetFeature(req)) return false;
    Sleep(90);
    return d.GetFeature(roccat_xp_air::kReportId, reply) && reply.size() >= 5 &&
           reply[0] == roccat_xp_air::kReportId;
}

// Link check, read-only half of Swarm's open sequence: target 0, command 0, op 04 then 05, each
// polled until the status leaves 00. Op 05 with status 08 and byte 13 = 01 means the mouse is linked.
bool XpAirLink(HidDev& d) {
    bool linked = false;
    for (BYTE op : { (BYTE)0x04, (BYTE)0x05 }) {
        std::vector<BYTE> reply;
        bool answered = false;
        for (int attempt = 0; attempt < 20; attempt++) {
            if (!XpAirRead(d, 0, 0x00, op, reply)) return false;
            if (reply[3] != 0) {
                answered = true;
                break;
            }
            Sleep(50);
        }
        if (!answered || reply[3] != roccat_xp_air::kStatusOk) return false;
        if (op == 0x05) linked = reply.size() > 13 && reply[13] == 0x01;
    }
    return linked;
}

// One request on the Turtle Beach dongle: reads until the reply to this command has arrived.
bool XpAirReadLate(HidDev& d, BYTE target, BYTE cmd, BYTE op, std::vector<BYTE>& reply) {
    if (!XpAirRead(d, target, cmd, op, reply)) return false;
    const ULONGLONG end = GetTickCount64() + 1000;
    while (reply[2] != cmd || reply[3] == 0) {
        if (GetTickCount64() >= end) return false;
        Sleep(25);
        if (!d.GetFeature(roccat_xp_air::kReportId, reply) || reply.size() < 5) return false;
    }
    return true;
}

void PollKoneXpAirTurtleBeach(PollContext& ctx) {
    constexpr USHORT vid = 0x10F5, pid = 0x5017;
    if (ctx.IsClaimed(vid, pid)) return;
    auto colls = ctx.Find(vid, pid, [](const HidColl& c) {
        return c.page() == 0xFF03 && c.usage() == 0xFF00 && c.featLen() == 30;
    });
    if (colls.empty()) return;
    HidDev d;
    if (!d.Open(*colls[0]) && !d.OpenFeatureOnly(*colls[0])) return;
    std::vector<BYTE> reply;
    // Swarm's link check, as on the ROCCAT dongle. Its answer isn't needed.
    for (BYTE op : { (BYTE)0x04, (BYTE)0x05 }) XpAirReadLate(d, 0, 0x00, op, reply);
    for (BYTE target : { (BYTE)1, (BYTE)0 }) {
        DeviceStatus s;
        if (!XpAirReadLate(d, target, roccat_xp_air::kCmdBattery, roccat_xp_air::kOpRead, reply) ||
            !roccat_xp_air::ParseBatteryReply(reply, s.percent, s.charging))
            continue;
        s.key = L"turtlebeach:kone-xp-air";
        s.name = L"Turtle Beach Kone XP Air";
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 1800;
        ctx.Add(s, vid, pid);
        return;
    }
}

void PollKoneXpAir(PollContext& ctx) {
    struct Link { USHORT pid; BYTE target; bool cable; };
    for (const Link& l : { Link{ 0x2CB2, 0, true }, Link{ 0x2CB6, 1, false } }) {
        if (ctx.IsClaimed(kVid, l.pid)) continue;
        auto colls = ctx.Find(kVid, l.pid, [](const HidColl& c) {
            return c.iface == 2 && c.page() == 0xFF03 && c.usage() == 0xFF00 && c.featLen() == 30;
        });
        if (colls.empty()) continue;
        HidDev d;
        if (!d.Open(*colls[0]) && !d.OpenFeatureOnly(*colls[0])) continue;
        if (!l.cable && !XpAirLink(d)) continue;  // unlinked dongle: every answer is status 0c
        std::vector<BYTE> reply;
        if (!XpAirRead(d, l.target, roccat_xp_air::kCmdBattery, roccat_xp_air::kOpRead, reply)) continue;
        int percent = -1;
        bool charging = false;
        if (!roccat_xp_air::ParseBatteryReply(reply, percent, charging)) continue;
        DeviceStatus s;
        s.key = L"roccat:kone-xp-air";
        s.name = L"ROCCAT Kone XP Air";
        s.kind = DeviceKind::Mouse;
        s.via = l.cable ? L"USB cable" : L"2.4 GHz receiver";
        s.percent = percent;
        s.charging = charging || l.cable;
        s.graceSec = 1800;
        // The mouse on its cable beside its dongle is one entry, shown as charging.
        bool merged = false;
        for (auto& o : ctx.out)
            if (o.key == s.key) {
                if (l.cable || !o.charging) o = s;
                merged = true;
            }
        if (merged) ctx.Claim(kVid, l.pid);
        else ctx.Add(s, kVid, l.pid);
    }
}

}  // namespace

void PollRoccat(PollContext& ctx) {
    PollKoneProAir(ctx);
    PollKoneXpAir(ctx);
    PollKoneXpAirTurtleBeach(ctx);
    if (ctx.IsClaimed(kVid, kSynMaxAir)) return;
    auto colls = ctx.Find(kVid, kSynMaxAir, [](const HidColl& c) {
        return c.page() == 0xFF00 && c.usage() == 0x0001 && c.inLen() >= 64 && c.outLen() >= 64;
    });
    if (colls.empty()) return;
    DeviceStatus s;
    s.key = L"roccat:" + Hex4(kSynMaxAir);
    s.name = L"ROCCAT Syn Max Air";
    s.kind = DeviceKind::Headset;
    s.via = L"2.4 GHz receiver";
    s.graceSec = 60;
    HidDev d;
    std::vector<BYTE> reply;
    if (d.Open(*colls[0]) && Query(d, reply) && RoccatSynDecode(reply, s)) {
        ctx.Add(s, kVid, kSynMaxAir);
        return;
    }
    // Receiver present, headset switched off or asleep (or Swarm holding the collection): hidden until it answers.
    s.connected = false;
    ctx.Add(s, kVid, kSynMaxAir);
}

}

void PollRoccat(PollContext& ctx) { wb_driver_roccat::PollRoccat(ctx); }
namespace wb_driver_rog {
// ASUS ROG wireless keyboards, mice, the ROG Pelta / Delta II headsets and Cetra Open earbuds (VID 0B05),
// including the ROG Omni Receiver (0B05:1ACE).
// Query: [report id][12][sub]   sub 01 = keyboard battery, sub 07 = mouse battery.
// Reply: [report id][12][sub]...  keyboard: [6] % (Falchion: [11]), [9] == 1 charging
//                                 mouse:    [5] level (x25 on older 0-4 gauges), [10] charging
// [1..2] == FF AA means the device behind the receiver did not answer (asleep / off).
// Offsets count the report id byte. Only query commands are sent.
// Protocol and model table from github.com/SteveWang92/peripheral-battery-tray (rog-battery,
// MIT, itself based on G-Helper) and github.com/1gcat/BatteryTool.
namespace {

enum class Kind { Keyboard, Mouse };

struct Model {
    USHORT pid;
    const wchar_t* name;
    Kind kind;
    BYTE reportId;       // 0 = unnumbered
    int iface;           // USB interface (-1 = any vendor-page collection)
    const wchar_t* col;  // required collection tag in the path ("col02"), or nullptr
    int offset;          // battery byte
    int scale;           // battery multiplier
};

constexpr Kind KB = Kind::Keyboard, MS = Kind::Mouse;

const Model kModels[] = {
    // Keyboards (Omni = col02 report 02, receiver/wired = interface 1 unnumbered)
    { 0x1A85, L"ROG Azoth", KB, 2, 2, L"col02", 6, 1 },
    { 0x1A85, L"ROG Azoth", KB, 0, 1, nullptr, 6, 1 },
    { 0x1A83, L"ROG Azoth", KB, 0, 1, nullptr, 6, 1 },
    { 0x1C10, L"ROG Azoth 96 HE", KB, 0, 1, nullptr, 6, 1 },
    { 0x1B42, L"ROG Azoth Extreme", KB, 2, 2, L"col02", 6, 1 },
    { 0x1B3F, L"ROG Azoth Extreme", KB, 0, 1, nullptr, 6, 1 },
    { 0x1CF1, L"ROG Azoth Extreme SE", KB, 2, 2, L"col02", 6, 1 },
    { 0x1CEF, L"ROG Azoth Extreme SE", KB, 0, 1, nullptr, 6, 1 },
    { 0x1C25, L"ROG Azoth X", KB, 0, 1, nullptr, 6, 1 },
    { 0x1C24, L"ROG Azoth X", KB, 0, 1, nullptr, 6, 1 },
    { 0x193E, L"ROG Falchion", KB, 0, 1, nullptr, 11, 1 },
    { 0x193C, L"ROG Falchion", KB, 0, 1, nullptr, 11, 1 },
    { 0x1B04, L"ROG Falchion RX", KB, 0, -1, nullptr, 11, 1 },
    { 0x1B06, L"ROG Falchion RX Low Profile", KB, 2, 2, L"col02", 11, 1 },
    { 0x1AB0, L"ROG Strix Scope II 96", KB, 2, 2, L"col02", 6, 1 },
    { 0x1AAE, L"ROG Strix Scope II 96", KB, 0, 1, nullptr, 6, 1 },
    { 0x1B7A, L"ROG Strix Scope II 96 RX", KB, 2, 2, L"col02", 6, 1 },
    { 0x1B78, L"ROG Strix Scope II 96 RX", KB, 0, 1, nullptr, 6, 1 },
    { 0x1A07, L"ROG Strix Scope RX TKL", KB, 0, -1, nullptr, 6, 1 },
    // Mice (Omni = col03 report 03, receiver/wired = interface 0 unnumbered)
    { 0x18E5, L"ROG Chakram", MS, 0, 0, nullptr, 5, 25 },
    { 0x18E3, L"ROG Chakram", MS, 0, 0, nullptr, 5, 25 },
    { 0x1A1A, L"ROG Chakram X", MS, 0, 0, nullptr, 5, 1 },
    { 0x1A18, L"ROG Chakram X", MS, 0, 0, nullptr, 5, 1 },
    { 0x18A0, L"ROG Gladius II Wireless", MS, 0, 2, nullptr, 5, 25 },
    { 0x197F, L"ROG Gladius III Wireless", MS, 0, 0, nullptr, 5, 1 },
    { 0x197D, L"ROG Gladius III Wireless", MS, 0, 0, nullptr, 5, 1 },
    { 0x1A72, L"ROG Gladius III Aimpoint", MS, 3, 2, L"col03", 5, 1 },
    { 0x1A72, L"ROG Gladius III Aimpoint", MS, 0, 0, nullptr, 5, 1 },
    { 0x1A70, L"ROG Gladius III Aimpoint", MS, 0, 0, nullptr, 5, 1 },
    { 0x1B0C, L"ROG Gladius III Aimpoint EVA-02", MS, 0, 0, nullptr, 5, 1 },
    { 0x1B0A, L"ROG Gladius III Aimpoint EVA-02", MS, 0, 0, nullptr, 5, 1 },
    { 0x1A94, L"ROG Harpe Ace Aim Lab Edition", MS, 3, 2, L"col03", 5, 1 },
    { 0x1A94, L"ROG Harpe Ace Aim Lab Edition", MS, 0, 0, nullptr, 5, 1 },
    { 0x1A92, L"ROG Harpe Ace Aim Lab Edition", MS, 0, 0, nullptr, 5, 1 },
    { 0x1B68, L"ROG Harpe Ace Extreme", MS, 3, 2, L"col03", 5, 1 },
    { 0x1B69, L"ROG Harpe Ace Extreme", MS, 3, 2, L"col03", 5, 1 },
    { 0x1B67, L"ROG Harpe Ace Extreme", MS, 0, 0, nullptr, 5, 1 },
    { 0x1B65, L"ROG Harpe Ace Mini", MS, 3, 2, L"col03", 5, 1 },
    { 0x1B63, L"ROG Harpe Ace Mini", MS, 0, 0, nullptr, 5, 1 },
    { 0x1AD0, L"ROG Harpe II Ace", MS, 3, 2, L"col03", 5, 1 },
    { 0x1C69, L"ROG Harpe II Ace", MS, 0, 0, nullptr, 5, 1 },
    { 0x1960, L"ROG Keris Wireless", MS, 0, 0, nullptr, 5, 25 },
    { 0x195E, L"ROG Keris Wireless", MS, 0, 0, nullptr, 5, 25 },
    { 0x1A59, L"ROG Keris Wireless EVA Edition", MS, 0, 0, nullptr, 5, 25 },
    { 0x1A57, L"ROG Keris Wireless EVA Edition", MS, 0, 0, nullptr, 5, 25 },
    { 0x1A68, L"ROG Keris Wireless Aimpoint", MS, 3, 2, L"col03", 5, 1 },
    { 0x1A6A, L"ROG Keris Wireless Aimpoint", MS, 3, 2, L"col03", 5, 1 },
    { 0x1A68, L"ROG Keris Wireless Aimpoint", MS, 0, 0, nullptr, 5, 1 },
    { 0x1A66, L"ROG Keris Wireless Aimpoint", MS, 0, 0, nullptr, 5, 1 },
    { 0x1B1A, L"ROG Keris II Ace", MS, 3, 2, L"col03", 5, 1 },
    { 0x1B18, L"ROG Keris II Ace", MS, 3, 2, L"col03", 5, 1 },
    { 0x1B16, L"ROG Keris II Ace", MS, 0, 0, nullptr, 5, 1 },
    { 0x1C0E, L"ROG Keris II Origin", MS, 3, 2, L"col03", 5, 1 },
    { 0x1C0C, L"ROG Keris II Origin", MS, 0, 0, nullptr, 5, 1 },
    { 0x1D4E, L"ROG Keris II Origin KJP", MS, 3, 2, L"col03", 5, 1 },
    { 0x1D4C, L"ROG Keris II Origin KJP", MS, 0, 0, nullptr, 5, 1 },
    { 0x1908, L"ROG Pugio II", MS, 0, 0, nullptr, 5, 25 },
    { 0x1906, L"ROG Pugio II", MS, 0, 0, nullptr, 5, 25 },
    { 0x1979, L"ROG Spatha X", MS, 0, 0, nullptr, 5, 1 },
    { 0x1977, L"ROG Spatha X", MS, 0, 0, nullptr, 5, 1 },
    { 0x18B4, L"ROG Strix Carry", MS, 0, 1, nullptr, 7, 25 },
    { 0x1949, L"ROG Strix Impact II Wireless", MS, 0, 0, nullptr, 5, 25 },
    { 0x1947, L"ROG Strix Impact II Wireless", MS, 0, 0, nullptr, 5, 25 },
    { 0x1AD7, L"ROG Strix Impact III Wireless", MS, 3, 2, L"col03", 5, 1 },
    // TUF / TX mice from G-Helper's model files (GPL-3.0, app/Peripherals/Mouse/Models):
    // the same 00 12 07 read on interface 0, level in percent. Untested here.
    { 0x19F4, L"TUF Gaming M4 Wireless", MS, 0, 0, nullptr, 5, 1 },
    { 0x1A8D, L"TX Gaming Mouse", MS, 0, 0, nullptr, 5, 1 },
    { 0x1AF5, L"TX Gaming Mouse Mini", MS, 0, 0, nullptr, 5, 1 },
    { 0x1AF3, L"TX Gaming Mouse Mini", MS, 0, 0, nullptr, 5, 1 },
    { 0x1C57, L"TUF Gaming Mini Miku Edition", MS, 0, 0, nullptr, 5, 1 },
    { 0x1C56, L"TUF Gaming Mini Miku Edition", MS, 0, 0, nullptr, 5, 1 },
};

bool PathHas(const std::wstring& path, const wchar_t* tag) {
    std::wstring p = path;
    for (auto& ch : p) ch = towlower(ch);
    return p.find(tag) != std::wstring::npos;
}

enum class Reply { Ok, Asleep, None };

Reply Query(HidDev& d, BYTE rid, BYTE cmd, BYTE sub, std::vector<BYTE>& reply) {
    d.Flush();
    if (!d.Write({ rid, cmd, sub })) return Reply::None;
    ULONGLONG end = GetTickCount64() + 500;
    std::vector<BYTE> r;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (d.Read(r, left) < 11) return Reply::None;
        if (rid == 0) r.insert(r.begin(), 0x00);  // restore the report id slot so offsets match
        if (r.size() < 12) continue;
        if (r[1] == 0xFF && r[2] == 0xAA) return Reply::Asleep;
        if (r[1] == cmd && r[2] == sub) { reply = r; return Reply::Ok; }
    }
    return Reply::None;
}

// Reads one model's battery through an open collection. Returns false if it did not answer.
bool ReadModel(HidDev& d, const Model& m, DeviceStatus& s) {
    std::vector<BYTE> r;
    Reply res = Query(d, m.reportId, 0x12, m.kind == KB ? 0x01 : 0x07, r);
    if (res == Reply::None) return false;
    s.key = L"rog:" + Hex4(m.pid) + (m.kind == KB ? L":kb" : L":ms");
    s.name = m.name;
    s.kind = m.kind == KB ? DeviceKind::Keyboard : DeviceKind::Mouse;
    s.via = m.reportId ? L"ROG Omni Receiver" : L"2.4 GHz receiver / USB";
    if (res == Reply::Asleep) {
        s.asleep = true;
    } else if (m.kind == KB) {
        if (r[m.offset] <= 100) s.percent = r[m.offset];
        s.charging = r[9] == 1;
    } else {
        int v = r[m.offset] * m.scale;
        if (v > 0 && v <= 100) s.percent = v;
        else s.asleep = true;  // 0 means unavailable, not empty
        s.charging = r[10] != 0;
    }
    return true;
}

void AddOnce(PollContext& ctx, size_t firstRog, const DeviceStatus& s) {
    for (size_t i = firstRog; i < ctx.out.size(); ++i) {
        DeviceStatus& existing = ctx.out[i];
        if (existing.name != s.name || existing.kind != s.kind) continue;
        // Prefer a live reading (e.g. USB cable while charging) over an asleep Omni Receiver slot,
        // keeping the existing key so history and aliases stay unified across link changes.
        if ((existing.asleep || existing.percent < 0) && !s.asleep && s.percent >= 0) {
            existing.connected = true;
            existing.percent = s.percent;
            existing.asleep = false;
            existing.via = s.via;
        }
        existing.charging |= s.charging;
        return;
    }
    ctx.out.push_back(s);
}

// ROG Omni Receiver (0B05:1ACE): ask it which devices are paired ([01 A0 00] on col01 lists their
// product ids in 4-byte slots from byte 5), then read each one on its own channel of the receiver.
void PollOmni(PollContext& ctx, size_t firstRog) {
    if (ctx.IsClaimed(0x0B05, 0x1ACE)) return;
    // Container IDs alone can be shared by unrelated USB devices. For this interface,
    // the Windows HID path's device instance (without the collection-specific suffix)
    // distinguishes physical receivers, even when VID/PID are identical.
    auto receiverKey = [](std::wstring path) -> std::wstring {
        for (auto& ch : path) ch = towlower(ch);
        const std::wstring prefix = L"\\\\?\\hid#vid_0b05&pid_1ace&mi_02&col";
        if (path.compare(0, prefix.size(), prefix) != 0) return {};
        size_t first = path.find(L'#', prefix.size());
        if (first != prefix.size() + 2) return {};
        size_t last = path.find(L'#', first + 1);
        if (last == std::wstring::npos || last == first + 1) return {};
        std::wstring instance = path.substr(first + 1, last - first - 1);
        size_t suffix = instance.rfind(L'&');
        if (suffix != std::wstring::npos && instance.size() - suffix == 5 &&
            instance.find_first_not_of(L"0123456789abcdef", suffix + 1) == std::wstring::npos) {
            instance.resize(suffix);
        }
        return instance;
    };
    auto colls = ctx.Find(0x0B05, 0x1ACE, [](const HidColl& c) {
        return c.iface == 2 && c.outLen() >= 12 &&
               (PathHas(c.path, L"col01") || PathHas(c.path, L"col02") || PathHas(c.path, L"col03"));
    });
    std::map<std::wstring, std::vector<const HidColl*>> receivers;
    for (const HidColl* c : colls) {
        auto key = receiverKey(c->path);
        if (!key.empty()) receivers[key].push_back(c);
    }
    bool queried = false;
    for (const auto& entry : receivers) {
        const auto& group = entry.second;
        std::vector<BYTE> r;
        bool paired = false;
        for (const HidColl* c : group) {
            if (!PathHas(c->path, L"col01")) continue;
            HidDev d;
            if (d.Open(*c) && Query(d, 0x01, 0xA0, 0x00, r) == Reply::Ok) {
                paired = true;
                break;
            }
        }
        if (!paired) continue;
        queried = true;
        for (size_t at = 5; at + 1 < r.size(); at += 4) {
            USHORT pid = (USHORT)(r[at] | (r[at + 1] << 8));
            if (!pid) break;
            for (const Model& m : kModels) {
                if (m.pid != pid || !m.reportId) continue;
                for (const HidColl* c : group) {
                    if (!PathHas(c->path, m.col)) continue;
                    HidDev dev;
                    DeviceStatus s;
                    if (dev.Open(*c) && ReadModel(dev, m, s)) { AddOnce(ctx, firstRog, s); break; }
                }
                break;
            }
        }
    }
    // Claim the shared product only after every physical receiver has been attempted.
    if (queried) ctx.Claim(0x0B05, 0x1ACE);
}

// ROG Azoth 96 HE (0B05:1C10) on the SpeedNova 8K receiver (0B05:1AD0). The receiver's own pid is
// the Harpe II Ace mouse channel, so the keyboard is read here without claiming that pid. Keyboard
// query [02][12][01] on the col02 collection: [6] battery %, [9] == 1 charging. An FF AA answer means
// the keyboard is asleep, but the receiver gives the same answer when nothing is paired, so asleep is
// only shown once the keyboard has answered awake in this session (same rule as the receiver's mice).
void PollAzothDongle(PollContext& ctx, size_t firstRog) {
    static bool awake = false;
    auto colls = ctx.Find(0x0B05, 0x1AD0, [](const HidColl& c) {
        return c.iface == 2 && c.outLen() >= 12 && PathHas(c.path, L"col02");
    });
    // Several col02 instances exist; one of them can answer asleep while another answers with the
    // battery, so a real answer wins over any asleep answer.
    bool sawAsleep = false;
    for (const HidColl* c : colls) {
        HidDev d;
        std::vector<BYTE> r;
        if (!d.Open(*c)) continue;
        Reply res = Query(d, 0x02, 0x12, 0x01, r);
        if (res == Reply::Asleep) sawAsleep = true;
        if (res != Reply::Ok) continue;
        awake = true;
        DeviceStatus s;
        s.key = L"rog:1C10:kb";
        s.name = L"ROG Azoth 96 HE";
        s.kind = DeviceKind::Keyboard;
        s.via = L"2.4 GHz receiver";
        if (r[6] <= 100) s.percent = r[6];
        s.charging = r[9] == 1;
        AddOnce(ctx, firstRog, s);
        return;
    }
    if (sawAsleep && awake) {
        DeviceStatus s;
        s.key = L"rog:1C10:kb";
        s.name = L"ROG Azoth 96 HE";
        s.kind = DeviceKind::Keyboard;
        s.via = L"2.4 GHz receiver";
        s.asleep = true;
        AddOnce(ctx, firstRog, s);
    }
}

// ROG Pelta (0B05:1B84) and ROG Delta II (0B05:1AFA, 1E6B) headsets. Vendor collection FF00:0001 on
// interface 3, report id CC, 64 bytes each way.
//   CC 12 07 -> CC 12 07 00 00 [5] sleep min [6] battery % (FE = unknown) [7] low-battery alert %
//   CC 12 08 -> CC 12 08 00 00 [5] 1 = charging
// A sleeping or switched-off headset answers with FF AA in [5..6] or [1..2].
// The Pelta's USB cable (1B82) speaks the same protocol (pelta-control): it is listed first and shares the dongle's entry, so a headset charging on the cable shows once.
struct HeadsetModel {
    USHORT pid;
    const wchar_t* name;
    USHORT keyPid;  // entry the reading is shown under
    bool cable;
};

const HeadsetModel kHeadsets[] = {
    { 0x1B82, L"ROG Pelta", 0x1B84, true },
    { 0x1B84, L"ROG Pelta", 0x1B84, false },
    { 0x1AFA, L"ROG Delta II", 0x1AFA, false },
    { 0x1E6B, L"ROG Delta II", 0x1E6B, false },  // "ROG DELTA II-PBZ (2.4GHz)" dongle
};

Reply PeltaQuery(HidDev& d, BYTE cmd, std::vector<BYTE>& reply) {
    d.Flush();
    // The first answer after the headset reconnects can take ~750 ms.
    ULONGLONG end = GetTickCount64() + 1200;
    std::vector<BYTE> r;
    int n = d.SetOutputAndRead({ 0xCC, 0x12, cmd }, r, 1200);
    if (n < 0 && d.Write({ 0xCC, 0x12, cmd })) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left > 0) n = d.Read(r, left);
    }
    while (n >= 8) {
        if (r[0] == 0xCC && r[1] == 0xFF && r[2] == 0xAA) return Reply::Asleep;
        if (r[0] == 0xCC && r[1] == 0x12) {
            if (r[5] == 0xFF && r[6] == 0xAA) return Reply::Asleep;
            if (r[2] == cmd) { reply = r; return Reply::Ok; }
        }
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0) break;
        n = d.Read(r, left);
    }
    return Reply::None;
}

void PollPelta(PollContext& ctx) {
    for (const HeadsetModel& hs : kHeadsets) {
        if (ctx.IsClaimed(0x0B05, hs.pid)) continue;
        bool listed = false;
        for (const auto& o : ctx.out) listed |= o.key == L"rog:" + Hex4(hs.keyPid) + L":hs";
        if (listed) { ctx.Claim(0x0B05, hs.pid); continue; }  // already read over the cable
        auto colls = ctx.Find(0x0B05, hs.pid, [](const HidColl& c) {
            return c.iface == 3 && c.page() == 0xFF00 && c.usage() == 0x0001 && c.inLen() >= 8 && c.outLen() >= 8;
        });
        for (const HidColl* c : colls) {
            HidDev d;
            std::vector<BYTE> r;
            if (!d.Open(*c)) continue;
            Reply res = PeltaQuery(d, 0x07, r);
            if (res == Reply::None) continue;
            DeviceStatus s;
            s.key = L"rog:" + Hex4(hs.keyPid) + L":hs";
            s.name = hs.name;
            s.kind = DeviceKind::Headset;
            s.via = hs.cable ? L"USB cable" : L"2.4 GHz receiver";
            if (res == Reply::Asleep) {
                s.asleep = true;
            } else {
                if (r[6] <= 100) s.percent = r[6];
                else s.asleep = true;  // FE = level not known yet
                std::vector<BYTE> ch;
                if (PeltaQuery(d, 0x08, ch) == Reply::Ok) s.charging = ch[5] == 1;
                if (hs.cable) s.charging = true;  // on the cable it is on power
            }
            ctx.out.push_back(s);
            ctx.Claim(0x0B05, hs.pid);
            break;
        }
    }
}

// ROG Cetra Open Wireless (0B05:1CAC) earbuds on their SpeedNova USB-C dongle. Same vendor
// collection and report as the Pelta (FF00:0001, interface 3, report id CC, 64 bytes), but the
// battery is behind sub 12 (sub 07 answers with unrelated data on this dongle):
//   CC 12 12 -> CC 12 12 00 00 [5] left % [6] right % [7] case %
// Verified upstream on hardware against Armoury Crate. The case level is the last one the case
// reported. A level of 0 is treated as not reported. With both earbuds in the closed case the
// dongle answers FF AA, shown as asleep.
void PollCetraOpen(PollContext& ctx) {
    constexpr USHORT pid = 0x1CAC;
    if (ctx.IsClaimed(0x0B05, pid)) return;
    auto colls = ctx.Find(0x0B05, pid, [](const HidColl& c) {
        return c.iface == 3 && c.page() == 0xFF00 && c.usage() == 0x0001 && c.inLen() >= 8 && c.outLen() >= 8;
    });
    for (const HidColl* c : colls) {
        HidDev d;
        std::vector<BYTE> r;
        if (!d.Open(*c)) continue;
        Reply res = PeltaQuery(d, 0x12, r);
        if (res == Reply::None) continue;
        DeviceStatus s;
        s.key = L"rog:" + Hex4(pid) + L":hs";
        s.name = L"ROG Cetra Open Wireless";
        s.kind = DeviceKind::Headset;
        s.via = L"2.4 GHz receiver";
        auto level = [&](int at) { return r.size() > (size_t)at && r[at] > 0 && r[at] <= 100 ? (int)r[at] : -1; };
        int left = res == Reply::Ok ? level(5) : -1;
        int right = res == Reply::Ok ? level(6) : -1;
        int box = res == Reply::Ok ? level(7) : -1;
        if (left < 0 && right < 0) {
            s.asleep = true;
        } else {
            s.percent = left < 0 ? right : right < 0 ? left : (left < right ? left : right);
            auto part = [&](const wchar_t* label, int v) {
                if (v < 0) return;
                if (!s.detailText.empty()) s.detailText += L", ";
                s.detailText += label + std::to_wstring(v) + L"%";
            };
            part(L"L ", left);
            part(L"R ", right);
            part(L"case ", box);
        }
        ctx.out.push_back(s);
        ctx.Claim(0x0B05, pid);
        break;
    }
}

}  // namespace

void PollRog(PollContext& ctx) {
    const size_t firstRog = ctx.out.size();  // one entry per device name (wired + receiver both present while charging)
    PollPelta(ctx);
    PollCetraOpen(ctx);
    PollOmni(ctx, firstRog);
    PollAzothDongle(ctx, firstRog);
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(0x0B05, m.pid)) continue;
        auto colls = ctx.Find(0x0B05, m.pid, [&](const HidColl& c) {
            if (c.outLen() < 12 || c.page() < 0xFF00) return false;
            if (m.iface >= 0 && c.iface != m.iface) return false;
            return !m.col || PathHas(c.path, m.col);
        });
        for (const HidColl* c : colls) {
            HidDev d;
            DeviceStatus s;
            if (!d.Open(*c) || !ReadModel(d, m, s)) continue;
            // A receiver channel (e.g. the SpeedNova 8K receiver 1AD0) answers "asleep" when nothing is
            // paired to it too, so a model is only shown there once it has really answered.
            static std::set<USHORT> awake;
            if (m.reportId && s.asleep && !awake.count(m.pid)) continue;
            if (m.reportId && !s.asleep) awake.insert(m.pid);
            AddOnce(ctx, firstRog, s);
            ctx.Claim(0x0B05, m.pid);
            break;
        }
    }
}

}

void PollRog(PollContext& ctx) { wb_driver_rog::PollRog(ctx); }

namespace wb_driver_rongyuan {
// Rongyuan 2.4 GHz receivers, used by Attack Shark, Ajazz and many other mice and keyboards (and
// some MSI devices). One feature report returns both the keyboard and the mouse slot:
//   request [00 F7 00 ...] on interface 2, vendor collection FFFF:0002
//   reply   [00][ok][keyboard %][mouse %][keyboard offline][mouse offline]...
// Receiver list and protocol from github.com/qu1ncky/BatteryTray (RongyuanDongleProvider, MIT),
// itself taken from the official ATTACK SHARK web driver.
// The status report carries no model name, so names come from the receiver's product string with
// the link words stripped ("AJAZZ 2.4G 8K" -> "AJAZZ wireless mouse"). 3151:402D is shared by
// several mice (Attack Shark R3, AJAZZ AJ179 Pro, ...); it is only called "Attack Shark R3" when
// the product string names no other brand.

namespace {

const UINT kReceivers[] = {
    0x046A012F, 0x0DB0197E, 0x0DB08E9A, 0x145F0376, 0x145F038D, 0x14A5C045, 0x25AA2008, 0x25AA4008, 0x25AA4018, 0x31514011,
    0x31514014, 0x31514017, 0x31514021, 0x31514027, 0x3151402D, 0x31514038, 0x31515006, 0x31515007, 0x31515008,
    0x31515020, 0x31515026, 0x3151502B, 0x31515031, 0x31515037, 0x31515038, 0x3151503D, 0x3151503F, 0x31515040,
    0x31515042, 0x31515045, 0x3151504B, 0x3151504E, 0x31515050, 0x31515052, 0x31515055, 0x3151505A, 0x342DE3E0,
    0x342DE3E1, 0x342DE3E2, 0x342DE3E6, 0x342DE3E7, 0x342DE3E8, 0x342DE3F5, 0x342DE3F6, 0x342DE3F7, 0x342DE3FB,
    0x342DE3FC, 0x342DE3FD, 0x347AA302, 0x347AA305, 0x374AA205, 0x374AA217, 0x374AA220, 0x374AA223, 0x374AA226,
    0x374AA229, 0x374AA234, 0x374AA237, 0x374AA251, 0x374AA263, 0x374AA268, 0x374AA272, 0x374AA311, 0x374AA314,
    0x374AA319, 0x374AA322, 0x374AA281, 0x374AA334, 0x374AA329, 0x374AA340, 0x374AA355, 0x379A1804, 0x379A1806, 0x379A1807, 0x38A90002,
    0x38EE0000, 0x38EE0002, 0x38EE0004, 0x38EE0039,
    0x391D1A04, 0x391D1A08, 0x391D1A0E, 0x391D1A13, 0x391D1A25, 0x391D1A2B, 0x391D1A34, 0x391D2017, 0x391D2A05,
};

bool IsReceiver(USHORT vid, USHORT pid) {
    UINT key = ((UINT)vid << 16) | pid;
    return std::find(std::begin(kReceivers), std::end(kReceivers), key) != std::end(kReceivers);
}

// Product string without link or device-type words: "AJAZZ 2.4G 8K" -> "AJAZZ", "2.4G Wireless Receiver" -> "",
// "Akko 2.4G Wireless Keyboard" -> "Akko" (the caller appends " wireless keyboard" / " wireless mouse").
std::wstring Brand(const std::wstring& product) {
    std::wistringstream in(product);
    std::wstring word, out;
    while (in >> word) {
        std::wstring u = word;
        for (auto& ch : u) ch = (wchar_t)std::towupper(ch);
        if (u == L"2.4G" || u == L"2.4GHZ" || u == L"8K" || u == L"4K" || u == L"2K" || u == L"1K" || u == L"RECEIVER" ||
            u == L"WIRELESS" || u == L"DONGLE" || u == L"USB" || u == L"KEYBOARD" || u == L"MOUSE")
            continue;
        out += (out.empty() ? L"" : L" ") + word;
    }
    return out;
}

bool QueryStatus(HidDev& d, std::vector<BYTE>& reply) {
    for (int attempt = 0; attempt < 3; attempt++) {
        if (attempt) Sleep(100);
        std::vector<BYTE> cmd(d.coll().featLen(), 0);
        cmd[1] = 0xF7;
        if (!d.SetFeature(cmd)) return false;
        Sleep(20);
        if (d.GetFeature(0, reply) && reply.size() >= 7 && (reply[2] | reply[3] | reply[4] | reply[5] | reply[6]) != 0) return true;
    }
    return false;
}

}  // namespace

void PollRongyuan(PollContext& ctx) {
    std::vector<std::pair<USHORT, USHORT>> products;
    for (const auto& c : ctx.colls)
        if (IsReceiver(c.vid, c.pid) && !ctx.IsClaimed(c.vid, c.pid) &&
            std::find(products.begin(), products.end(), std::make_pair(c.vid, c.pid)) == products.end())
            products.push_back({ c.vid, c.pid });

    for (auto [vid, pid] : products) {
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) { return c.iface == 2 && c.page() == 0xFFFF && c.usage() == 0x0002 && c.featLen() >= 7; })) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            std::vector<BYTE> r;
            if (!QueryStatus(d, r)) continue;
            std::wstring product = HidProduct(*c);
            bool generic = product.empty() || product.find(L"Receiver") != std::wstring::npos || product.find(L"2.4G") != std::wstring::npos;
            bool any = false;
            // Slot layout: [2] keyboard %, [3] mouse %, [4] keyboard offline, [5] mouse offline.
            for (int slot = 0; slot < 2; slot++) {
                bool keyboard = slot == 0;
                if (r[keyboard ? 4 : 5] != 0) continue;  // nothing connected in this slot
                BYTE level = r[keyboard ? 2 : 3];
                DeviceStatus s;
                s.key = L"rongyuan:" + Hex4(vid) + L":" + Hex4(pid) + (keyboard ? L":kb" : L":ms");
                std::wstring brand = Brand(product), upper = brand;
                for (auto& ch : upper) ch = (wchar_t)std::towupper(ch);
                bool otherBrand = !brand.empty() && upper.find(L"ATTACK SHARK") == std::wstring::npos;
                if (vid == 0x3151 && pid == 0x402D && !keyboard && !otherBrand) s.name = L"Attack Shark R3";
                else if (vid == 0x3151 && pid == 0x5038 && keyboard) s.name = L"MonsGeek keyboard";  // receiver says "MonsGeek 2.4G Wireless Keyboard"
                else if (generic && !brand.empty()) s.name = brand + (keyboard ? L" wireless keyboard" : L" wireless mouse");
                else if (vid == 0x3151 && pid == 0x5006 && keyboard && product.find(L"Akko") != std::wstring::npos)
                    s.name = L"Akko Air 01";
                else if (generic) s.name = keyboard ? L"Wireless keyboard" : L"Wireless mouse";
                else s.name = product;
                s.kind = keyboard ? DeviceKind::Keyboard : DeviceKind::Mouse;
                s.via = L"2.4 GHz receiver";

                // Retain the last battery reading while this keyboard is sleeping: the receiver then sets the
                // keyboard offline flag ([4]), so without a grace period the keyboard would vanish a few minutes
                // after the last key press. Hardware-tested: MonsGeek 3151:5038, Akko 5075B Plus V2 3151:4011.
                if (vid == 0x3151 && (pid == 0x5038 || pid == 0x4011) && keyboard) {
                    s.graceSec = 1800;
                }
                // Same for the mouse on 3151:402D (Attack Shark R3, AJAZZ AJ179 PRO, ...): it sleeps after ~20 s idle
                // and the receiver then sets the mouse offline flag ([5] = 01) while still reporting the battery level,
                // so the mouse would drop out of the list on most polls. Observed on an AJAZZ AJ179 PRO.
                if (vid == 0x3151 && pid == 0x402D && !keyboard) {
                    s.graceSec = 1800;
                }

                if (level >= 1 && level <= 100) s.percent = level;
                ctx.out.push_back(s);
                any = true;
            }
            ctx.Claim(vid, pid);
            (void)any;
            break;
        }
    }
}

}

void PollRongyuan(PollContext& ctx) { wb_driver_rongyuan::PollRongyuan(ctx); }

namespace wb_driver_solakaka {
// Solakaka SM809 Pro mouse on its receiver (04F3:026F) or cable (04F3:026E), read on hardware by BatteryHub. Both send
// this 32-byte input report on 000A:0000 by themselves about every 5 s, and nothing is sent to them:
//   04 [active] 01 01 [level %] [charging] 00 00 ...
// active: 1 while the mouse uses this link. The receiver keeps repeating the last level with 0 while the mouse is off
// or on its cable. The handles stay open between polls, so that the reports queue up.
// Other mice share the receiver's id. Their reports don't have the 01 01.
namespace {

constexpr USHORT kVid = 0x04F3, kReceiver = 0x026F, kCable = 0x026E;

struct Frame {
    bool active = false, charging = false;
    int percent = -1;
};

bool Decode(const std::vector<BYTE>& r, Frame& f) {
    if (r.size() < 12 || r[0] != 0x04 || r[1] > 1 || r[2] != 0x01 || r[3] != 0x01 || r[4] > 100 || r[5] > 1) return false;
    f = { r[1] == 1, r[5] == 1, r[4] };
    return true;
}

std::map<std::wstring, std::unique_ptr<HidDev>> g_open;  // by collection path

}  // namespace

void PollSolakaka(PollContext& ctx) {
    std::set<std::wstring> present;
    for (USHORT pid : { kCable, kReceiver }) {
        if (ctx.IsClaimed(kVid, pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, pid, [](const HidColl& c) {
                 return c.page() == 0x000A && c.usage() == 0x0000 && c.inLen() == 32;
             })) {
            present.insert(c->path);
            auto& d = g_open[c->path];
            const bool fresh = !d;
            if (fresh) {
                d = std::make_unique<HidDev>();
                if (!d->OpenReadOnly(*c)) {
                    g_open.erase(c->path);
                    continue;
                }
            }
            // Take what queued since the last poll, the newest report counts. A new handle waits for one report.
            const ULONGLONG until = GetTickCount64() + (fresh ? 6000 : 1000);
            Frame f;
            bool got = false, other = false;
            std::vector<BYTE> r;
            while (!other) {
                const LONGLONG left = (LONGLONG)until - (LONGLONG)GetTickCount64();
                if (left <= 0) break;
                const int n = d->Read(r, fresh && !got ? (int)left : (int)std::min<LONGLONG>(30, left));
                if (n == HidDev::kReadError) {  // e.g. replugged: reopened at the next poll
                    d.reset();
                    break;
                }
                if (n < 0) break;
                if (Decode(r, f)) got = true;
                else other = !r.empty() && r[0] == 0x04;
            }
            if (!got) continue;
            ctx.Claim(kVid, pid);
            if (!f.active) break;
            DeviceStatus s;
            s.key = L"solakaka:sm809pro";
            s.name = L"Solakaka SM809 Pro";
            s.kind = DeviceKind::Mouse;
            s.via = pid == kCable ? L"USB cable" : L"2.4 GHz receiver";
            s.percent = f.percent;
            s.charging = f.charging;
            s.graceSec = 1800;
            ctx.Add(s, kVid, pid);
            if (pid == kCable) ctx.Claim(kVid, kReceiver);
            break;
        }
    }
    std::erase_if(g_open, [&](const auto& d) { return !present.count(d.first); });
}

}

void PollSolakaka(PollContext& ctx) { wb_driver_solakaka::PollSolakaka(ctx); }
namespace wb_driver_sony_headphones {
// Sony Bluetooth headphones and earbuds (WH-1000XM3 / XM4 / XM5, WF-1000XM3 / XM4 / XM5, LinkBuds, ...), when
// enabled in the settings. Windows shows no battery level for many of them, so they are asked over the RFCOMM
// service of the Sony Headphones Connect app, {96cc203e-5068-46ad-b32d-e316f5e069ba}, or
// {956c7b26-d49a-4ba8-b03f-b17d393cb6e2} on newer models. Only connected devices with Sony's vendor id on an
// audio profile node are tried, which leaves out PlayStation controllers.
// Frame: 3E <type> <seq> <payload length, 4 bytes big-endian> <payload> <checksum> 3C
//   checksum = low 8 bits of the sum of the bytes from <type> to the end of <payload>; inside the frame
//   3C / 3D / 3E are escaped as 3D followed by (byte & EF)
//   type 01 = ACK (no payload, seq = 1 - the acknowledged seq; the next command uses its seq), 0C = command
// Read-only requests (payloads):
//   00 00       init; the reply 01 ... is 4 bytes long on protocol V1 (WH-1000XM3: 01 00 40 10), 8 on V2
//   10 <type>   V1 battery, reply 11 <type> ...; type 00 = headphones, 01 = earbuds, 02 = case
//   06 00       V2 supported functions, reply 07 00 <n> and n pairs of <function> <priority>; functions 20 / 28 =
//               headphones battery (type 00 / 08), 21 / 29 = earbuds (01 / 09), 22 / 2A = case (02 / 0A)
//   22 <type>   V2 battery, reply 23 <type> ...
//   The battery reply continues with <level> <charging>, or for earbuds <left> <charging> <right> <charging>
//   (level 0 = earbud not connected, charging = 1).
// Only the types the headphones list are asked on V2: over-ear models can answer an earbuds request with made-up
// levels. Models that don't list any are asked by their name, headphones first or earbuds first.
// The WH-1000XM6 answers with a false right earbud; Windows shows its level.
// Protocol: Gadgetbridge (service/devices/sony/headphones) and the MDR v2 notes of sonymdr_open, via BatteryHub.
// Untested here.
namespace {

const GUID kServiceV1 = { 0x96cc203e, 0x5068, 0x46ad, { 0xb3, 0x2d, 0xe3, 0x16, 0xf5, 0xe0, 0x69, 0xba } };
const GUID kServiceV2 = { 0x956c7b26, 0xd49a, 0x4ba8, { 0xb0, 0x3f, 0xb1, 0x7d, 0x39, 0x3c, 0xb6, 0xe2 } };
const DEVPROPKEY kIsConnected = { { 0x83DA6326, 0x97A6, 0x4088, { 0x94, 0x53, 0xA1, 0x92, 0x3F, 0x57, 0x3B, 0x29 } }, 15 };

constexpr BYTE kStart = 0x3E, kEnd = 0x3C, kEscape = 0x3D, kTypeAck = 0x01, kTypeCommand = 0x0C;

struct Message {
    BYTE type = 0, seq = 0;
    std::vector<BYTE> payload;
};

std::vector<BYTE> Encode(BYTE type, BYTE seq, const std::vector<BYTE>& payload) {
    std::vector<BYTE> raw = { type, seq };
    DWORD n = (DWORD)payload.size();
    for (int shift = 24; shift >= 0; shift -= 8) raw.push_back((BYTE)(n >> shift));
    raw.insert(raw.end(), payload.begin(), payload.end());
    BYTE sum = 0;
    for (BYTE b : raw) sum = (BYTE)(sum + b);
    raw.push_back(sum);
    std::vector<BYTE> out = { kStart };
    for (BYTE b : raw) {
        if (b == kStart || b == kEnd || b == kEscape) {
            out.push_back(kEscape);
            out.push_back((BYTE)(b & 0xEF));
        } else {
            out.push_back(b);
        }
    }
    out.push_back(kEnd);
    return out;
}

// Takes the first complete, valid frame out of `buf`, dropping anything before it. False while no complete
// frame is buffered.
bool TakeMessage(std::vector<BYTE>& buf, Message& msg) {
    for (;;) {
        size_t start = 0;
        while (start < buf.size() && buf[start] != kStart) start++;
        buf.erase(buf.begin(), buf.begin() + start);
        if (buf.empty()) return false;
        size_t end = 1;
        while (end < buf.size() && buf[end] != kEnd && buf[end] != kStart) end++;
        if (end >= buf.size()) return false;
        if (buf[end] == kStart) {  // truncated frame: resync on the next start byte
            buf.erase(buf.begin(), buf.begin() + end);
            continue;
        }
        std::vector<BYTE> raw;
        bool bad = false;
        for (size_t i = 1; i < end; i++) {
            if (buf[i] == kEscape) {
                if (++i >= end) { bad = true; break; }
                raw.push_back((BYTE)(buf[i] | 0x10));
            } else {
                raw.push_back(buf[i]);
            }
        }
        buf.erase(buf.begin(), buf.begin() + end + 1);
        if (bad || raw.size() < 7) continue;
        DWORD n = ((DWORD)raw[2] << 24) | ((DWORD)raw[3] << 16) | ((DWORD)raw[4] << 8) | raw[5];
        if (n != raw.size() - 7) continue;
        BYTE sum = 0;
        for (size_t i = 0; i + 1 < raw.size(); i++) sum = (BYTE)(sum + raw[i]);
        if (sum != raw.back()) continue;
        msg.type = raw[0];
        msg.seq = raw[1];
        msg.payload.assign(raw.begin() + 6, raw.end() - 1);
        return true;
    }
}

struct Battery {
    int level = -1;  // headphones, or the lower earbud
    int left = -1, right = -1, caseLevel = -1;
    bool charging = false, dual = false;
};

enum class Part { Single, Dual, Case };

int Level(BYTE v) { return v <= 100 ? v : -1; }

// Applies a battery reply payload (<reply id> <type> ...) to `b`. False when it holds no level.
bool ParseBattery(const std::vector<BYTE>& p, Part part, Battery& b) {
    if (part == Part::Dual) {
        if (p.size() < 6) return false;
        b.dual = true;
        b.left = p[2] ? Level(p[2]) : -1;
        b.right = p[4] ? Level(p[4]) : -1;
        b.charging = p[3] == 1 || p[5] == 1;
        b.level = b.left < 0 || b.right < 0 ? std::max(b.left, b.right) : std::min(b.left, b.right);
        return b.level >= 0;
    }
    if (p.size() < 4) return false;
    if (part == Part::Case) {
        b.caseLevel = p[2] ? Level(p[2]) : -1;
        return b.caseLevel >= 0;
    }
    b.level = Level(p[2]);
    b.charging = p[3] == 1;
    return b.level >= 0;
}

struct Headphones {
    std::wstring name, container;
    ULONGLONG addr = 0;
};

std::wstring Upper(std::wstring s) {
    for (auto& ch : s) ch = (wchar_t)towupper(ch);
    return s;
}

// Whether an uppercase instance id is the profile node of an A2DP sink (110B) or a Hands-Free device (111E).
bool IsAudioProfileNode(const std::wstring& id) {
    return id.starts_with(L"BTHENUM\\{0000110B-") || id.starts_with(L"BTHENUM\\{0000111E-");
}

// Connected Bluetooth audio devices with Sony's vendor id, except the devices to exclude. Profile nodes look like
// BTHENUM\{uuid}_VID&0002054C_PID&0CD3\...&<address>_C00000000 (0001054C on models with a Bluetooth SIG vendor id,
// such as the WF-C510), the device node like BTHENUM\DEV_<address>\....
std::vector<Headphones> FindConnected() {
    std::vector<Headphones> out;
    HDEVINFO di = SetupDiGetClassDevsW(nullptr, L"BTHENUM", nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT);
    if (di == INVALID_HANDLE_VALUE) return out;
    std::map<std::wstring, USHORT> sony;  // address -> product id
    SP_DEVINFO_DATA dd{ sizeof(dd) };
    wchar_t inst[512];
    for (DWORD i = 0; SetupDiEnumDeviceInfo(di, i, &dd); i++) {
        if (!SetupDiGetDeviceInstanceIdW(di, &dd, inst, 512, nullptr)) continue;
        std::wstring id = Upper(inst);
        if (!IsAudioProfileNode(id)) continue;
        size_t vid = id.find(L"_VID&0002054C_PID&");
        if (vid == std::wstring::npos) vid = id.find(L"_VID&0001054C_PID&");
        size_t tail = id.rfind(L"_C00000000");
        if (vid == std::wstring::npos || tail == std::wstring::npos || tail < 12) continue;
        sony[id.substr(tail - 12, 12)] = (USHORT)wcstoul(id.c_str() + vid + 18, nullptr, 16);
    }
    for (DWORD i = 0; SetupDiEnumDeviceInfo(di, i, &dd); i++) {
        if (!SetupDiGetDeviceInstanceIdW(di, &dd, inst, 512, nullptr) || _wcsnicmp(inst, L"BTHENUM\\DEV_", 12)) continue;
        std::wstring hex = Upper(std::wstring(inst + 12, wcsnlen(inst + 12, 12)));
        auto it = sony.find(hex);
        if (it == sony.end() || ModConfig::IsIgnored(0x054C, it->second)) continue;
        wchar_t* end = nullptr;
        ULONGLONG addr = wcstoull(hex.c_str(), &end, 16);
        if (!addr || *end) continue;
        DEVPROPTYPE t;
        DEVPROP_BOOLEAN conn = DEVPROP_FALSE;
        if (!SetupDiGetDevicePropertyW(di, &dd, &kIsConnected, &t, (PBYTE)&conn, sizeof(conn), nullptr, 0) ||
            t != DEVPROP_TYPE_BOOLEAN || conn == DEVPROP_FALSE)
            continue;  // a device that isn't connected would be paged until the connection times out
        GUID container{};
        if (!SetupDiGetDevicePropertyW(di, &dd, &DEVPKEY_Device_ContainerId, &t, (PBYTE)&container, sizeof(container), nullptr, 0) ||
            t != DEVPROP_TYPE_GUID)
            continue;
        wchar_t g[64];
        StringFromGUID2(container, g, 64);
        wchar_t name[256] = {};
        if (!SetupDiGetDevicePropertyW(di, &dd, &DEVPKEY_Device_FriendlyName, &t, (PBYTE)name, sizeof(name) - sizeof(wchar_t), nullptr, 0) ||
            t != DEVPROP_TYPE_STRING)
            SetupDiGetDevicePropertyW(di, &dd, &DEVPKEY_Device_DeviceDesc, &t, (PBYTE)name, sizeof(name) - sizeof(wchar_t), nullptr, 0);
        if (Upper(name).find(L"WH-1000XM6") != std::wstring::npos) continue;
        out.push_back({ *name ? name : L"Sony headphones", g, addr });
    }
    SetupDiDestroyDeviceInfoList(di);
    return out;
}

// Waits until `s` is readable, or connected when `forWrite`. False on timeout or error.
bool WaitSocket(SOCKET s, bool forWrite, int timeoutMs) {
    fd_set set, err;
    FD_ZERO(&set);
    FD_ZERO(&err);
    FD_SET(s, &set);
    FD_SET(s, &err);
    timeval tv{ timeoutMs / 1000, (timeoutMs % 1000) * 1000 };
    int r = select(0, forWrite ? nullptr : &set, forWrite ? &set : nullptr, &err, &tv);
    return r > 0 && FD_ISSET(s, &set) && !FD_ISSET(s, &err);
}

bool SendAll(SOCKET s, const std::vector<BYTE>& data) {
    size_t off = 0;
    while (off < data.size()) {
        if (!WaitSocket(s, true, 1000)) return false;
        int n = send(s, (const char*)data.data() + off, (int)(data.size() - off), 0);
        if (n <= 0) return false;
        off += (size_t)n;
    }
    return true;
}

class Session {
public:
    explicit Session(SOCKET s) : s_(s), deadline_(GetTickCount64() + 4000) {}

    // Sends a command and waits for the reply whose payload starts with `prefix`, within `timeoutMs` and the
    // session's time limit.
    bool Ask(const std::vector<BYTE>& payload, std::initializer_list<BYTE> prefix, int timeoutMs, Message& reply) {
        if (!SendAll(s_, Encode(kTypeCommand, seq_, payload))) return false;
        ULONGLONG until = std::min(GetTickCount64() + (ULONGLONG)timeoutMs, deadline_);
        Message m;
        while (Next(m, until)) {
            if (m.type == kTypeAck) {
                seq_ = m.seq;
                continue;
            }
            if (m.type != kTypeCommand) continue;
            SendAll(s_, Encode(kTypeAck, (BYTE)(1 - m.seq), {}));
            if (m.payload.size() >= prefix.size() && std::equal(prefix.begin(), prefix.end(), m.payload.begin())) {
                reply = std::move(m);
                return true;
            }
        }
        return false;
    }

private:
    bool Next(Message& m, ULONGLONG until) {
        for (;;) {
            if (TakeMessage(buf_, m)) return true;
            ULONGLONG now = GetTickCount64();
            if (now >= until || buf_.size() > 8192 || !WaitSocket(s_, false, (int)(until - now))) return false;
            char chunk[512];
            int n = recv(s_, chunk, sizeof(chunk), 0);
            if (n <= 0) return false;
            buf_.insert(buf_.end(), chunk, chunk + n);
        }
    }

    SOCKET s_;
    ULONGLONG deadline_;
    BYTE seq_ = 0;
    std::vector<BYTE> buf_;
};

// The battery types of protocol V2 that the headphones list as supported functions.
struct Types {
    std::optional<BYTE> single, dual, box;
};

Types ParseFunctions(const std::vector<BYTE>& p) {
    Types t;
    if (p.size() < 3) return t;
    for (size_t i = 3; i + 1 < p.size() && i < 3 + 2 * (size_t)p[2]; i += 2) {
        switch (p[i]) {
            case 0x20: t.single = (BYTE)0x00; break;
            case 0x28: t.single = (BYTE)0x08; break;
            case 0x21: t.dual = (BYTE)0x01; break;
            case 0x29: t.dual = (BYTE)0x09; break;
            case 0x22: t.box = (BYTE)0x02; break;
            case 0x2A: t.box = (BYTE)0x0A; break;
        }
    }
    return t;
}

// Reads the battery over one service, headphones before earbuds when `overEar`. False when the service is missing or
// busy (the phone app can hold it on multipoint headphones), or the headphones don't answer.
bool ReadBattery(ULONGLONG addr, const GUID& service, bool overEar, Battery& b) {
    b = Battery();
    SOCKET s = socket(AF_BTH, SOCK_STREAM, BTHPROTO_RFCOMM);
    if (s == INVALID_SOCKET) return false;
    u_long nonBlocking = 1;
    ioctlsocket(s, FIONBIO, &nonBlocking);
    SOCKADDR_BTH sa{};
    sa.addressFamily = AF_BTH;
    sa.btAddr = addr;
    sa.serviceClassId = service;  // the RFCOMM channel is looked up over SDP
    bool ok = false;
    if (connect(s, (sockaddr*)&sa, sizeof(sa)) == 0 || (WSAGetLastError() == WSAEWOULDBLOCK && WaitSocket(s, true, 4000))) {
        Session ses(s);
        Message m;
        // Without a known init reply the protocol version is unknown, and nothing else is sent.
        if (ses.Ask({ 0x00, 0x00 }, { 0x01 }, 1200, m) && (m.payload.size() == 4 || m.payload.size() == 8)) {
            const bool v2 = m.payload.size() == 8;
            const BYTE request = v2 ? 0x22 : 0x10;
            auto ask = [&](BYTE type, Part part, int timeoutMs) {
                if (part != Part::Case) b = Battery();
                return ses.Ask({ request, type }, { (BYTE)(request + 1), type }, timeoutMs, m) && ParseBattery(m.payload, part, b);
            };
            auto single = [&](BYTE type) { return ask(type, Part::Single, 1200); };
            auto dual = [&](BYTE type, std::optional<BYTE> box) {
                if (!ask(type, Part::Dual, 1200)) return false;
                if (box) ask(*box, Part::Case, 800);
                return true;
            };
            Types types;
            if (v2 && ses.Ask({ 0x06, 0x00 }, { 0x07, 0x00 }, 1200, m)) types = ParseFunctions(m.payload);
            if (!v2) {
                ok = single(0x00) || dual(0x01, (BYTE)0x02);
            } else if (types.dual) {
                ok = dual(*types.dual, types.box);
            } else if (types.single) {
                ok = single(*types.single) || (*types.single && single(0x00));
            } else if (overEar) {
                ok = single(0x00) || single(0x08) || dual(0x01, (BYTE)0x0A) || dual(0x09, (BYTE)0x0A);
            } else {
                ok = dual(0x01, (BYTE)0x0A) || dual(0x09, (BYTE)0x0A) || single(0x00) || single(0x08);
            }
        }
    }
    closesocket(s);
    return ok;
}

// At most one session per device every 5 minutes, with the last reading reused in between: a session is traffic
// on the audio link, and the level changes slowly. A device that doesn't answer is left alone for 5, 10, 20, then
// 30 minutes. A device that disconnects is forgotten, so it's asked as soon as it reconnects.
class Gate {
public:
    bool MayOpen(ULONGLONG addr, ULONGLONG now) const {
        auto it = devices_.find(addr);
        return it == devices_.end() || now >= it->second.next;
    }
    void Succeeded(ULONGLONG addr, ULONGLONG now, const DeviceStatus& s) { devices_[addr] = { now + kMinGapMs, 0, s }; }
    void Failed(ULONGLONG addr, ULONGLONG now) {
        Entry& e = devices_[addr];
        e.next = now + std::min(kMinGapMs << std::min(e.failures, 3), kBackoffMaxMs);
        e.failures++;
        e.last.reset();
    }
    const DeviceStatus* Last(ULONGLONG addr) const {
        auto it = devices_.find(addr);
        return it != devices_.end() && it->second.last ? &*it->second.last : nullptr;
    }
    void Keep(const std::vector<Headphones>& connected) {
        std::erase_if(devices_, [&](const auto& d) {
            return std::none_of(connected.begin(), connected.end(), [&](const Headphones& h) { return h.addr == d.first; });
        });
    }

private:
    static constexpr ULONGLONG kMinGapMs = 5 * 60 * 1000, kBackoffMaxMs = 30 * 60 * 1000;
    struct Entry {
        ULONGLONG next = 0;
        int failures = 0;
        std::optional<DeviceStatus> last;
    };
    std::map<ULONGLONG, Entry> devices_;
};

std::wstring Pct(int v) { return v >= 0 ? std::to_wstring(v) + L"%" : L"-"; }

}  // namespace

void PollSonyHeadphones(PollContext& ctx) {
    static Gate gate;
    if (!ModConfig::sonyEnabled) {
        gate = Gate();
        return;
    }
    std::vector<Headphones> list = FindConnected();
    gate.Keep(list);
    if (list.empty()) return;
    static const bool winsock = [] {
        WSADATA wsa;
        return WSAStartup(MAKEWORD(2, 2), &wsa) == 0;
    }();
    if (!winsock) return;
    auto add = [&](const DeviceStatus& s, const Headphones& h) {
        ctx.out.push_back(s);
        ctx.btContainers.insert(h.container);
    };
    for (const Headphones& h : list) {
        const ULONGLONG now = GetTickCount64();
        if (!gate.MayOpen(h.addr, now)) {
            if (const DeviceStatus* last = gate.Last(h.addr)) add(*last, h);
            continue;
        }
        Battery b;
        const std::wstring name = Upper(h.name);
        const bool overEar = name.find(L"WH-") != std::wstring::npos || name.find(L"ULT") != std::wstring::npos;
        if (!ReadBattery(h.addr, kServiceV1, overEar, b) && !ReadBattery(h.addr, kServiceV2, overEar, b)) {
            gate.Failed(h.addr, now);
            continue;
        }
        DeviceStatus s;
        s.key = L"bt:" + h.container;  // the key and name of the Bluetooth fallback, which then skips them
        s.name = h.name;
        s.via = L"Bluetooth";
        s.kind = DeviceKind::Headset;
        s.percent = b.level;
        s.charging = b.charging;
        if (b.dual) {
            s.detailText = L"L " + Pct(b.left) + L", R " + Pct(b.right);
            if (b.caseLevel >= 0) s.detailText += L", case " + Pct(b.caseLevel);
        }
        s.graceSec = 180;  // a busy channel (the phone app on multipoint headphones) shouldn't make them flicker
        gate.Succeeded(h.addr, now, s);
        add(s, h);
    }
}

}

void PollSonyHeadphones(PollContext& ctx) { wb_driver_sony_headphones::PollSonyHeadphones(ctx); }

namespace wb_driver_sony_inzone {
// Sony INZONE headsets, all speaking the Sony HCI command layer (see SonyHci below):
//   H9 II (054C:0FA8), H5 (054C:0EBF) and the INZONE Buds dongle (054C:0EC2): over HID, report 02
//   (64 bytes) on the vendor collection with usage page FF04.
//   H9 / H7, first generation (054C:0E53): over the dongle's USB serial port, 460800 8N1. INZONE
//   Hub keeps that port open while it runs, so the headset is only read while INZONE Hub is closed;
//   in between the last level stays on screen, dimmed, for up to an hour.
// Battery = event 04, type 01 (GET) to the headset (addr 0x41).
//   Headsets: reply payload [charging][percent], percent FF = headset off.
//   Buds:     reply payload [status][percent] for the left bud, right bud, then case; percent FF =
//             bud is in the case. With both buds in the case the dongle does not respond. No
//             charging flag.
// Protocol from github.com/Sapd/HeadsetControl (sony_inzone_protocol.hpp, sony_inzone_buds.hpp)
// and INZONE Hub 1.0.20 (serial transport of the first-generation dongle).
// Buds reply layout and left-first order from github.com/kinako19/inzone-buds-battery-tray and
// github.com/takamachi66/inzone-buds-battery-tray (docs/protocol*.md).

// Sony INZONE "HCI" packets: a Sony command layer shared by every INZONE headset dongle. Kept
// independent of Win32 so captured packets can be checked without the headset.
//
//   command: [01][00 FC][len = 8+n][96 C3][addr][event][type][tid lo][tid hi][payload n][sum]
//            sum = byte sum from 96 (offset 4) to the last payload byte
//   event:   [04][FF][len = 8+n][00][96 C3][addr][event][type][tid lo][tid hi][payload n][sum]
//            sum = byte sum from 00 (offset 3) to the last payload byte
//   addr:    high nibble = destination, low nibble = source (1 = PC, 2 = dongle, 4 = headset)
//   type:    01 GET, 02 SET, 10 RET (reply), 20 / A0 notification
//
// The transport differs per dongle:
//   H9 II, H5, Buds: HID report 02 on usage page FF04, [02][packet length][packet], 64 bytes.
//   H9 / H7 (first generation, 054C:0E53): the dongle's USB serial port, 460800 8N1, bare packets.
//
// Battery = event 04, GET to the headset (addr 0x41); the reply payload is [charging][percent] on
// headsets, percent FF = headset off.
// Packet layout from INZONE Hub 1.0.20 (HciPacket, HciCommandPacket, HciEventPacket,
// SerialPortWrapper, HeadsetParam.BatteryInfo) and github.com/Sapd/HeadsetControl
// (sony_inzone_protocol.hpp). Serial transport checked on an INZONE H9 (first generation).
namespace SonyHci {

constexpr std::uint8_t kBatteryInfo = 0x04;
constexpr std::uint8_t kGet = 0x01;
constexpr std::uint8_t kRet = 0x10;
constexpr std::uint8_t kNotifyActive = 0xA0;

struct Event {
    std::uint8_t id = 0, type = 0;
    std::uint16_t tid = 0;
    std::vector<std::uint8_t> payload;
};

// The 12-byte battery GET command (no payload) from the PC to the headset.
inline std::vector<std::uint8_t> BatteryGet(std::uint16_t tid) {
    std::vector<std::uint8_t> p = { 0x01, 0x00, 0xFC, 8, 0x96, 0xC3, 0x41, kBatteryInfo, kGet,
                                    (std::uint8_t)tid, (std::uint8_t)(tid >> 8), 0 };
    unsigned sum = 0;
    for (std::size_t i = 4; i < p.size() - 1; i++) sum += p[i];
    p.back() = (std::uint8_t)sum;
    return p;
}

// One event packet of n bytes starting at its packet type (04). Only packets addressed to the PC
// with a valid checksum are accepted.
inline bool ParseEvent(const std::uint8_t* f, std::size_t n, Event& e) {
    if (n < 12) return false;
    if (f[0] != 0x04 || f[1] != 0xFF || f[3] != 0x00 || f[4] != 0x96 || f[5] != 0xC3) return false;
    if ((f[6] >> 4) != 0x1) return false;  // must be addressed to the PC
    unsigned sum = 0;
    for (std::size_t i = 3; i < n - 1; i++) sum += f[i];
    if ((std::uint8_t)sum != f[n - 1]) return false;
    e.id = f[7];
    e.type = f[8];
    e.tid = (std::uint16_t)(f[9] | (f[10] << 8));
    e.payload.assign(f + 11, f + n - 1);
    return true;
}

// Takes the next valid event packet off the front of a serial byte stream. Returns false when the
// buffer holds no complete event yet; command packets (the dongle's own traffic), corrupt events
// and stray bytes are dropped on the way.
inline bool NextSerialEvent(std::vector<std::uint8_t>& buf, Event& e) {
    while (!buf.empty()) {
        std::size_t total;
        if (buf[0] == 0x04) {
            if (buf.size() < 3) return false;
            total = 3 + (std::size_t)buf[2];
        } else if (buf[0] == 0x01) {
            if (buf.size() < 4) return false;
            total = 4 + (std::size_t)buf[3];
        } else {
            buf.erase(buf.begin());
            continue;
        }
        if (buf.size() < total) return false;
        bool ok = buf[0] == 0x04 && ParseEvent(buf.data(), total, e);
        buf.erase(buf.begin(), buf.begin() + total);
        if (ok) return true;
    }
    return false;
}

}  // namespace SonyHci

namespace {

using SonyHci::Event;

// HID input report: [02][packet length][packet].
bool ParseEvent(const std::vector<BYTE>& b, Event& e) {
    if (b.size() < 15 || b[0] != 0x02) return false;
    int len = b[1];
    if (len < 12 || len > 62 || (int)b.size() < len + 2) return false;
    return SonyHci::ParseEvent(b.data() + 2, len, e);
}

USHORT NextTid() {
    static USHORT tid = 1;
    if (++tid <= 1) tid = 2;  // tid 1 is used by the dongle's own notifications
    return tid;
}

bool IsBatteryReply(const Event& e, USHORT tid, size_t minPayload) {
    if (e.id != SonyHci::kBatteryInfo || e.tid != tid || e.payload.size() < minPayload) return false;
    return e.type == SonyHci::kRet || e.type == SonyHci::kNotifyActive;  // RET or active notification
}

enum class Reply { Ok, NoReply, Failed };

// NoReply/Failed are identical for headset
// For buds, NoReply can imply both buds are in the case
Reply GetBattery(HidDev& d, size_t minPayload, std::vector<BYTE>& payload) {
    USHORT tid = NextTid();
    std::vector<BYTE> req(64, 0);
    std::vector<BYTE> packet = SonyHci::BatteryGet(tid);
    req[0] = 0x02;
    req[1] = (BYTE)packet.size();
    std::copy(packet.begin(), packet.end(), req.begin() + 2);
    d.Flush();
    if (!d.Write(req)) return Reply::Failed;
    ULONGLONG end = GetTickCount64() + 1500;
    std::vector<BYTE> r;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (d.Read(r, left) < 15) return Reply::NoReply;
        Event e;
        if (!ParseEvent(r, e) || !IsBatteryReply(e, tid, minPayload)) continue;
        payload = std::move(e.payload);
        return Reply::Ok;
    }
    return Reply::NoReply;
}

int Level(BYTE value) { return value <= 100 ? value : -1; }

std::wstring Pct(int value) { return value >= 0 ? std::to_wstring(value) + L"%" : L"-"; }

// Headset battery reply [charging][percent] -> status; percent FF = headset off.
void SetHeadsetBattery(DeviceStatus& s, const std::vector<BYTE>& p) {
    bool offline = p[1] == 0xFF;
    s.connected = !offline;
    s.percent = offline ? -1 : (p[1] <= 100 ? p[1] : -1);
    s.charging = p[0] != 0;
}

// COM port names of the first-generation H9 / H7 dongle (054C:0E53, interface 06).
std::vector<std::wstring> FindSerialDongles() {
    std::vector<std::wstring> out;
    HDEVINFO di = SetupDiGetClassDevsW(&GUID_DEVCLASS_PORTS, nullptr, nullptr, DIGCF_PRESENT);
    if (di == INVALID_HANDLE_VALUE) return out;
    SP_DEVINFO_DATA dd{ sizeof(dd) };
    for (DWORD i = 0; SetupDiEnumDeviceInfo(di, i, &dd); i++) {
        wchar_t inst[512];
        if (!SetupDiGetDeviceInstanceIdW(di, &dd, inst, 512, nullptr)) continue;
        std::wstring id = inst;
        for (auto& ch : id) ch = towupper(ch);
        if (id.find(L"VID_054C&PID_0E53") == std::wstring::npos) continue;
        HKEY k = SetupDiOpenDevRegKey(di, &dd, DICS_FLAG_GLOBAL, 0, DIREG_DEV, KEY_READ);
        if (k == INVALID_HANDLE_VALUE) continue;
        wchar_t name[32] = {};
        DWORD sz = sizeof(name) - sizeof(wchar_t), type = 0;
        if (RegQueryValueExW(k, L"PortName", nullptr, &type, (BYTE*)name, &sz) == ERROR_SUCCESS && type == REG_SZ)
            out.push_back(name);
        RegCloseKey(k);
    }
    SetupDiDestroyDeviceInfoList(di);
    return out;
}

// Battery GET over the serial port. False when the port is in use (INZONE Hub open), or nothing
// answered.
bool GetSerialBattery(const std::wstring& port, std::vector<BYTE>& payload) {
    HANDLE h = CreateFileW((L"\\\\.\\" + port).c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    bool ok = false;
    DCB dcb{};
    dcb.DCBlength = sizeof(dcb);
    COMMTIMEOUTS to{};
    to.ReadIntervalTimeout = MAXDWORD;  // with the multiplier below: return as soon as bytes arrive
    to.ReadTotalTimeoutMultiplier = MAXDWORD;
    to.ReadTotalTimeoutConstant = 300;
    to.WriteTotalTimeoutConstant = 1000;
    if (GetCommState(h, &dcb)) {
        dcb.BaudRate = 460800;
        dcb.ByteSize = 8;
        dcb.Parity = NOPARITY;
        dcb.StopBits = ONESTOPBIT;
        dcb.fBinary = TRUE;
        dcb.fOutxCtsFlow = dcb.fOutxDsrFlow = FALSE;
        dcb.fDtrControl = DTR_CONTROL_ENABLE;
        dcb.fRtsControl = RTS_CONTROL_ENABLE;
        dcb.fOutX = dcb.fInX = FALSE;
        ok = SetCommState(h, &dcb) && SetCommTimeouts(h, &to);
    }
    USHORT tid = NextTid();
    if (ok) {
        PurgeComm(h, PURGE_RXCLEAR | PURGE_TXCLEAR);
        std::vector<BYTE> req = SonyHci::BatteryGet(tid);
        DWORD n = 0;
        ok = WriteFile(h, req.data(), (DWORD)req.size(), &n, nullptr) && n == req.size();
    }
    bool found = false;
    std::vector<BYTE> buf;
    ULONGLONG end = GetTickCount64() + 1500;
    while (ok && !found && (LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        BYTE chunk[256];
        DWORD n = 0;
        if (!ReadFile(h, chunk, sizeof(chunk), &n, nullptr)) break;
        buf.insert(buf.end(), chunk, chunk + n);
        Event e;
        while (!found && SonyHci::NextSerialEvent(buf, e)) {
            if (!IsBatteryReply(e, tid, 2)) continue;  // other notifications from the dongle
            payload = std::move(e.payload);
            found = true;
        }
    }
    CloseHandle(h);
    return found;
}

}  // namespace

void PollSonyInzone(PollContext& ctx) {
    // minPayload: headsets reply [charging][percent];
    // buds reply 3x [status][percent] for both buds + case.
    struct Model { USHORT pid; const wchar_t* name; bool buds; size_t minPayload; };
    for (const Model& m : { Model{ 0x0FA8, L"Sony INZONE H9 II", false, 2 },
                            Model{ 0x0EBF, L"Sony INZONE H5", false, 2 },
                            Model{ 0x0EC2, L"Sony INZONE Buds", true, 6 } }) {
        if (ctx.IsClaimed(0x054C, m.pid)) continue;
        auto status = [&] {
            DeviceStatus s;
            s.key = L"inzone:" + Hex4(m.pid);
            s.name = m.name;
            s.kind = DeviceKind::Headset;
            s.via = L"2.4 GHz receiver";
            return s;
        };
        bool added = false, noReply = false;
        auto filter = [](const HidColl& c) { return c.page() == 0xFF04 && c.outLen() >= 64; };
        for (const HidColl* c : ctx.Find(0x054C, m.pid, filter)) {
            HidDev d;
            if (!d.Open(*c)) continue;
            std::vector<BYTE> p;
            Reply reply = GetBattery(d, m.minPayload, p);
            if (reply == Reply::NoReply) noReply = true;
            if (reply != Reply::Ok) continue;
            DeviceStatus s = status();
            if (m.buds) {
                int left = Level(p[1]);
                int right = Level(p[3]);
                int caseLevel = Level(p[5]);
                s.percent = left < 0 || right < 0 ? std::max(left, right) : std::min(left, right);
                s.connected = s.percent >= 0;
                if (s.connected) {
                    s.detailText = L"L " + Pct(left) + L", R " + Pct(right);
                    if (caseLevel >= 0) s.detailText += L", case " + Pct(caseLevel);
                }
            } else {
                SetHeadsetBattery(s, p);
            }
            ctx.Add(s, 0x054C, m.pid);
            added = true;
            break;
        }
        // Buds: the dongle took the request but no collection answered, which is what it does with both
        // buds in the case. Add them as not connected (hidden) rather than treating the dongle as missing.
        if (m.buds && noReply && !added) {
            DeviceStatus s = status();
            s.connected = false;
            ctx.Add(s, 0x054C, m.pid);
        }
    }

    // First-generation H9 / H7: same packets over the dongle's serial port. Both headsets share the
    // dongle id and the windows device name ("INZONE H9 / INZONE H7"), so the name covers both.
    if (!ctx.IsClaimed(0x054C, 0x0E53) && !ModConfig::IsIgnored(0x054C, 0x0E53)) {
        for (const std::wstring& port : FindSerialDongles()) {
            std::vector<BYTE> p;
            if (!GetSerialBattery(port, p)) continue;  // INZONE Hub has the port, or no answer
            DeviceStatus s;
            s.key = L"inzone:0E53";
            s.name = L"Sony INZONE H9 / H7";
            s.kind = DeviceKind::Headset;
            s.via = L"2.4 GHz receiver";
            SetHeadsetBattery(s, p);
            // While INZONE Hub holds the port nothing is reported; keep the last level (dimmed) meanwhile.
            s.graceSec = 3600;
            ctx.Add(s, 0x054C, 0x0E53);
            break;
        }
    }
}

}

void PollSonyInzone(PollContext& ctx) { wb_driver_sony_inzone::PollSonyInzone(ctx); }

namespace wb_driver_sony_pulse3d {
// Sony PlayStation wireless headsets whose 2.4 GHz dongle pushes the same 8-byte B0 status report on the
// vendor collection FF01:0020: PULSE 3D (CFI-ZWH1) on 054C:0D5E, Gold wireless headset (CUHYA-0080) on
// 12BA:0035 and Platinum wireless headset on 12BA:0050.
//
// Protocol from HeadsetControl (lib/devices/sony_pulse_3d.hpp) for the PULSE 3D and from
// hid-playstation-headset (counter185, GPL-2.0, README) for the Gold / Platinum receivers (the Gold's collection
// and reports were checked on a CUHYA-0080). The dongle never answers a query; it pushes B0 only
// when something changes (power, a button, volume, the charger, a battery step about hourly):
//
//   B0 VV CC LL FF .. 11 00   LL = 0..100, or 0x80 while charging; FF bit 0x08 = headset connected
//
// Windows drops input reports that arrive while no handle is open, so one small thread per dongle keeps
// the collection open read-only and records each status; polls only read what it recorded. The thread
// ends when the dongle is gone, when polling stops, or when no poll has seen it for two poll intervals (at
// least two minutes). Nothing is ever sent; at start the current input report B0 is asked for once over
// the control pipe (a read).

namespace {

struct Model {
    USHORT vid, pid;
    const wchar_t* key;
    const wchar_t* name;
    bool unproven = false;  // listed only once a status has been received
};

const Model kModels[] = {
    { 0x054C, 0x0D5E, L"sony:pulse3d", L"Sony PULSE 3D" },
    { 0x12BA, 0x0035, L"sony:gold-wireless", L"Sony Gold Wireless" },
    { 0x12BA, 0x0050, L"sony:platinum-wireless", L"Sony Platinum Wireless" },
    // INZONE dongles that show the PULSE 3D collections, untested.
    { 0x054C, 0x0E4C, L"sony:inzone-h9-ps", L"Sony INZONE H9 / H7", true },
    { 0x054C, 0x0EC0, L"sony:inzone-h5-ps", L"Sony INZONE H5", true },
};
constexpr size_t kCount = sizeof(kModels) / sizeof(kModels[0]);

struct Slot {
    bool haveStatus = false;
    int level = -1;
    bool charging = false, connected = true;
    std::wstring path;  // collection the listener holds; empty: none
    unsigned generation = 0;
    ULONGLONG seen = 0;
};

std::mutex g_mutex;
Slot g_slots[kCount];
// Polling thread only. Never destroyed: a std::thread still joinable at exit would terminate the process.
[[clang::no_destroy]] std::optional<std::thread> g_listeners[kCount];

void Remember(size_t i, const std::vector<BYTE>& r) {
    if (r.size() < 8 || r[0] != 0xB0) return;
    std::lock_guard<std::mutex> lock(g_mutex);
    Slot& s = g_slots[i];
    s.haveStatus = true;
    s.connected = (r[4] & 0x08) != 0;
    s.charging = r[3] == 0x80;
    if (r[3] <= 100) s.level = r[3];  // a charging report carries no level: keep the last one
}

bool Wanted(size_t i, unsigned generation) {
    const ULONGLONG idleMs = std::max<ULONGLONG>(120000, 2ULL * ModConfig::pollMs.load());
    std::lock_guard<std::mutex> lock(g_mutex);
    const Slot& s = g_slots[i];
    return s.generation == generation && !s.path.empty() && GetTickCount64() - s.seen < idleMs;
}

void Listen(size_t i, unsigned generation, HidColl c) {
    {
        HidDev d;
        if (d.OpenReadOnly(c)) {
            std::vector<BYTE> r;
            if (d.GetInputReport(0xB0, r)) Remember(i, r);
            int fails = 0;
            while (fails < 10 && Wanted(i, generation)) {
                ULONGLONG started = GetTickCount64();
                if (d.Read(r, 2000) >= 0) {
                    fails = 0;
                    Remember(i, r);
                } else if (GetTickCount64() - started < 1000) {  // failed at once: the handle is dead
                    fails++;
                    Sleep(500);
                } else {
                    fails = 0;
                }
            }
        }
    }
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_slots[i].generation == generation) g_slots[i].path.clear();
}

void EnsureListener(size_t i, const HidColl& c) {
    unsigned generation;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        Slot& s = g_slots[i];
        s.seen = GetTickCount64();
        if (s.path == c.path) return;
        generation = ++s.generation;
        s.path = c.path;
    }
    // A previous listener sees the new generation and ends within its 2 s read.
    if (g_listeners[i]) g_listeners[i]->join();
    try {
        g_listeners[i].emplace(Listen, i, generation, c);
    } catch (...) {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (g_slots[i].generation == generation) g_slots[i].path.clear();
    }
}

void StopListener(size_t i, bool forget) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_slots[i].path.clear();
    if (forget) g_slots[i] = Slot{ false, -1, false, true, L"", g_slots[i].generation, 0 };
}

}  // namespace

void StopSonyPulse3d() {
    for (size_t i = 0; i < kCount; i++) StopListener(i, false);
    for (auto& t : g_listeners) {
        if (!t) continue;
        t->join();
        t.reset();
    }
}

void PollSonyPulse3d(PollContext& ctx) {
    for (size_t i = 0; i < kCount; i++) {
        const Model& m = kModels[i];
        if (ctx.IsClaimed(m.vid, m.pid)) {
            StopListener(i, false);
            continue;
        }
        auto colls = ctx.Find(m.vid, m.pid, [](const HidColl& c) { return c.page() == 0xFF01 && c.usage() == 0x0020 && c.inLen() >= 8; });
        if (colls.empty()) {
            StopListener(i, true);
            continue;
        }
        EnsureListener(i, *colls[0]);
        DeviceStatus s;
        bool haveStatus;
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            haveStatus = g_slots[i].haveStatus;
            if (m.unproven && !haveStatus) continue;
            s.connected = g_slots[i].connected;
            s.percent = g_slots[i].level;
            s.charging = g_slots[i].charging;
        }
        if (!haveStatus) {  // not even known whether the headset is on
            ctx.Claim(m.vid, m.pid);
            continue;
        }
        s.key = m.key;
        s.name = m.name;
        s.kind = DeviceKind::Headset;
        s.via = L"Wireless adapter";
        s.graceSec = 3600;  // the headset only sends a battery step about once an hour
        ctx.Add(s, m.vid, m.pid);
    }
}

}

void PollSonyPulse3d(PollContext& ctx) { wb_driver_sony_pulse3d::PollSonyPulse3d(ctx); }
void StopSonyPulse3d() { wb_driver_sony_pulse3d::StopSonyPulse3d(); }
namespace wb_driver_sprime {
// Sprime PM1 wireless mouse (Nordic vendor id 1915), on its 2.4 GHz receiver or the USB cable.
// Protocol from Sprime's web driver (sprime.pro): the same feature report 05, command 15 status
// query as the Ninjutso Sora V2.
//   SET_FEATURE report 5, 31 payload bytes: [05][15][00][00][01][00 ...]
//   GET_FEATURE report 5: [05][15] .. [9] percent, [10] charging, [11] fully charged, [12] online.
//   Indices include the report ID, as in WebHID's returned DataView.
// Product ids from the web driver's WebHID filters: mouse on the cable AC11 (black) / AC12 (white) /
// AC13 (red); receivers AC1C and AD8C. The bootloader (AC0B) is never touched.
namespace {

bool IsCable(USHORT pid) { return pid == 0xAC11 || pid == 0xAC12 || pid == 0xAC13; }
bool IsReceiver(USHORT pid) { return pid == 0xAC1C || pid == 0xAD8C; }

}  // namespace

void PollSprime(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(0x1915)) {
        if (!IsCable(pid) && !IsReceiver(pid)) continue;
        for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) {
                 return c.page() == 0xFFA0 && c.usage() == 1 && c.featLen() >= 32;
             })) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            std::vector<BYTE> req(32, 0);
            req[0] = 0x05;  // report id
            req[1] = 0x15;  // status query
            req[4] = 0x01;
            bool cable = IsCable(pid);
            DeviceStatus s;
            bool answered = false;
            for (int attempt = 0; attempt < 4; ++attempt) {
                if (attempt) Sleep(90);
                if (!d.SetFeature(req)) break;
                Sleep(15);
                std::vector<BYTE> r;
                if (!d.GetFeature(0x05, r) || r.size() < 13 || r[0] != 0x05 || r[1] != 0x15 || r[9] > 100) continue;
                answered = true;
                bool full = r[11] != 0;
                s.connected = cable || r[12] != 0;  // receiver present, mouse off or out of range
                s.percent = !s.connected ? -1 : full ? 100 : r[9];
                s.charging = s.connected && r[10] != 0 && !full;
                if (s.connected) break;
            }
            if (!answered) continue;
            s.key = L"sprime:" + Hex4(vid) + L":" + Hex4(pid);
            s.name = L"Sprime PM1";
            s.kind = DeviceKind::Mouse;
            s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
            ctx.Add(s, vid, pid);
            break;
        }
    }
}

}

void PollSprime(PollContext& ctx) { wb_driver_sprime::PollSprime(ctx); }
namespace wb_driver_steelseries {
// SteelSeries wireless headsets and mice (VID 1038).
// Headset protocols follow github.com/Sapd/HeadsetControl, mouse protocols github.com/flozz/rivalcfg.
namespace {

bool In(USHORT pid, std::initializer_list<USHORT> list) { return std::find(list.begin(), list.end(), pid) != list.end(); }
bool In(USHORT pid, const std::vector<USHORT>& list) { return std::find(list.begin(), list.end(), pid) != list.end(); }

bool WriteRead(HidDev& d, std::vector<BYTE> req, std::vector<BYTE>& resp, int timeoutMs = 1000) {
    d.Flush();
    return d.Write(req) && d.Read(resp, timeoutMs) > 0;
}

DeviceStatus Headset(USHORT pid, const wchar_t* name) {
    DeviceStatus s;
    s.key = L"steelseries:" + Hex4(pid);
    s.name = name;
    s.kind = DeviceKind::Headset;
    s.via = L"2.4 GHz receiver";
    return s;
}

// ---- headsets ----------------------------------------------------------------------------------

// Arctis 1 / 1 Xbox / 7X / 7P: 06 12 -> [2]==01 offline, [3] %.
bool Arctis1(HidDev& d, USHORT pid, DeviceStatus& s) {
    std::vector<BYTE> r;
    if (!WriteRead(d, { 0x06, 0x12 }, r) || r.size() < 4) return false;
    s = Headset(pid, pid == 0x12D7   ? L"SteelSeries Arctis 7X"
                     : pid == 0x12D5 ? L"SteelSeries Arctis 7P"
                                     : L"SteelSeries Arctis 1 Wireless");
    s.connected = r[2] != 0x01;
    if (s.connected) s.percent = Clamp100(r[3]);
    return true;
}

// Arctis 7 / 7 2019 / Pro 2019: 06 18 -> [2] %.
bool Arctis7(HidDev& d, USHORT pid, DeviceStatus& s) {
    std::vector<BYTE> r;
    if (!WriteRead(d, { 0x06, 0x18 }, r) || r.size() < 3) return false;
    s = Headset(pid, pid == 0x1252 ? L"SteelSeries Arctis Pro" : L"SteelSeries Arctis 7");
    s.percent = Clamp100(r[2]);
    s.connected = r[2] != 0;
    return true;
}

// Arctis 9: 00 20 -> [3] raw (0x64..0x9A), [4]==01 charging.
bool Arctis9(HidDev& d, USHORT pid, DeviceStatus& s) {
    std::vector<BYTE> r;
    if (!WriteRead(d, { 0x00, 0x20 }, r) || r.size() < 5) return false;
    s = Headset(pid, L"SteelSeries Arctis 9");
    s.percent = MapTo100(r[3], 0x64, 0x9A);
    s.charging = r[4] == 0x01;
    return true;
}

// Arctis Pro Wireless: 41 AA -> [0]==02 offline (04 online); 40 AA -> [0] level 0..4.
// Interface 0 does not number its reports (33-byte output report = ID 0 + 32 bytes), so the command
// goes behind a 0 report ID.
bool ArctisProCmd(HidDev& d, BYTE cmd, std::vector<BYTE>& r) {
    if (WriteRead(d, { 0x00, cmd, 0xAA }, r) && !r.empty()) return true;
    return WriteRead(d, { cmd, 0xAA }, r) && !r.empty();  // in case a firmware numbers its reports
}

bool ArctisProWireless(HidDev& d, USHORT pid, DeviceStatus& s) {
    std::vector<BYTE> r;
    if (!ArctisProCmd(d, 0x41, r)) return false;
    s = Headset(pid, L"SteelSeries Arctis Pro Wireless");
    s.connected = r[0] != 0x02;
    if (s.connected && ArctisProCmd(d, 0x40, r) && r[0] <= 4) s.percent = MapTo100(r[0], 0, 4);
    return true;
}

// Arctis Nova Pro Wireless: 06 B0 -> [15] status (01 offline, 02 charging), [6] level 0..8.
bool NovaProWireless(HidDev& d, USHORT pid, DeviceStatus& s) {
    std::vector<BYTE> r;
    if (!WriteRead(d, { 0x06, 0xB0 }, r) || r.size() < 16) return false;
    s = Headset(pid, L"SteelSeries Arctis Nova Pro Wireless");
    s.connected = r[15] != 0x01;
    s.charging = r[15] == 0x02;
    if (s.connected) s.percent = MapTo100(r[6], 0, 8);
    return true;
}

// Nova family: 00 B0 -> status block; layout depends on the model.
bool NovaFamily(HidDev& d, USHORT pid, DeviceStatus& s) {
    std::vector<BYTE> r;
    if (!WriteRead(d, { 0x00, 0xB0 }, r) || r.size() < 7) return false;
    if (In(pid, { 0x220E, 0x2212, 0x2216, 0x2236 })) {  // Arctis 7+
        s = Headset(pid, L"SteelSeries Arctis 7+");
        s.connected = r[1] != 0x01;
        s.percent = MapTo100(r[2], 0, 4);
        s.charging = r[3] == 0x01;
    } else if (In(pid, { 0x2269, 0x226D, 0x2232, 0x2253, 0x2255, 0x2264 })) {  // Nova 3P Wireless, Nova 5 / 5X
        // 2255 and 2264: later Nova 5X revisions, same reply per github.com/elegos/Linux-Arctis-Manager and
        // github.com/loteran/Arctis-Sound-Manager. Untested.
        s = Headset(pid, pid == 0x2232 ? L"SteelSeries Arctis Nova 5"
                       : In(pid, { 0x2253, 0x2255, 0x2264 }) ? L"SteelSeries Arctis Nova 5X"
                                                             : L"SteelSeries Arctis Nova 3P Wireless");
        s.connected = r[1] != 0x02;
        s.percent = Clamp100(r[3]);
        s.charging = r[4] == 0x01;
    } else if (pid == 0x230A || pid == 0x2317) {  // Arctis GameBuds (X): lowest of the buds that are out of the case
        // GameBuds X (2317): the same 00 B0 reply, recorded with both buds out of the case.
        s = Headset(pid, pid == 0x2317 ? L"SteelSeries Arctis GameBuds X" : L"SteelSeries Arctis GameBuds");
        int lvl = -1;
        if (r[3] == 0x03) lvl = r[5];
        if (r[4] == 0x03) lvl = lvl < 0 ? r[6] : std::min<int>(lvl, r[6]);
        s.connected = lvl >= 0;
        s.percent = lvl >= 0 ? Clamp100(lvl) : -1;
    } else {  // Arctis Nova 7 / 7X / 7P and variants
        bool discrete = In(pid, { 0x2202, 0x2206, 0x220A, 0x223A, 0x227A, 0x22A4 });
        s = Headset(pid, L"SteelSeries Arctis Nova 7");
        s.connected = r[3] != 0x00;
        s.charging = r[3] == 0x01 || r[3] == 0x02;
        s.percent = discrete ? MapTo100(r[2], 0, 4) : Clamp100(r[2]);
    }
    if (!s.connected) s.percent = -1;
    return true;
}

// ---- mice --------------------------------------------------------------------------------------

DeviceStatus Mouse(USHORT pid, const wchar_t* name, bool wired) {
    DeviceStatus s;
    s.key = L"steelseries:" + Hex4(pid);
    s.name = name;
    s.kind = DeviceKind::Mouse;
    s.via = wired ? L"USB cable" : L"2.4 GHz receiver";
    return s;
}

// Sends `cmd` and returns the first input report that echoes it. SteelSeries GG keeps its own
// commands going on the same interface and the receiver only answers the latest one, so a single
// query is often lost: it is resent every 100 ms until the echo arrives, within one 1 s deadline.
// Reports that do not echo `cmd` (GG's replies, acknowledgements) are skipped, except 40 FF: the
// receiver's answer while it cannot reach the mouse, which ends the wait at once.
bool QueryEcho(HidDev& d, BYTE cmd, std::vector<BYTE>& r, size_t minLen) {
    d.Flush();
    const ULONGLONG start = GetTickCount64(), end = start + 1000;
    ULONGLONG resend = start;
    for (;;) {
        ULONGLONG now = GetTickCount64();
        if (now >= end) return false;
        if (now >= resend) {
            if (!d.Write({ 0x00, cmd })) return false;
            resend = now + 100;
        }
        int wait = (int)(std::min(resend, end) - now);
        if (wait <= 0 || d.Read(r, wait) < 0) continue;
        if (r.size() >= minLen && r[0] == cmd) return true;
        if (r.size() >= 2 && r[0] == 0x40 && r[1] == 0xFF) return false;
    }
}

// Aerox / Prime Wireless family on interface 3: 92 on the cable, D2 through the 2.4 GHz receiver
// (commands to the receiver carry the 0x40 flag). The reply comes in one of two layouts:
//  * steps: [1] = (level/5 + 1) | charging<<7, and 00 means the mouse is off or asleep.
//  * percent (Aerox 3 Wireless Gen 2): [1] 00 on battery, 01 charging, 02 charged with the cable
//    still in; [2] = 0..100, or FF while the mouse has not measured yet. The receiver answering
//    00 00 means the mouse is off.
// A mouse that is off or asleep is left out of the results, so the last level is kept, dimmed, for
// graceSec.
struct AeroxModel {
    USHORT pid;
    USHORT receiverPid;  // stable identity on both the receiver and the cable
    const wchar_t* name;
    bool wired;
    bool percent;  // Gen 2 layout
};

const AeroxModel kAerox[] = {
    { 0x1838, 0x1838, L"SteelSeries Aerox 3 Wireless", false, false },
    { 0x183A, 0x1838, L"SteelSeries Aerox 3 Wireless", true, false },
    { 0x1878, 0x1878, L"SteelSeries Aerox 3 Wireless CS2 Dragon Lore Edition", false, false },
    { 0x187A, 0x1878, L"SteelSeries Aerox 3 Wireless CS2 Dragon Lore Edition", true, false },
    { 0x1890, 0x1890, L"SteelSeries Aerox 3 Wireless Gen 2", false, true },
    { 0x1892, 0x1890, L"SteelSeries Aerox 3 Wireless Gen 2", true, true },
    { 0x1852, 0x1852, L"SteelSeries Aerox 5 Wireless", false, false },
    { 0x1854, 0x1852, L"SteelSeries Aerox 5 Wireless", true, false },
    // Destiny 2 Lightfall Edition: same Aerox 5 protocol, different USB IDs.
    { 0x185C, 0x185C, L"SteelSeries Aerox 5 Wireless Destiny 2 Lightfall Edition", false, false },
    { 0x185E, 0x185C, L"SteelSeries Aerox 5 Wireless Destiny 2 Lightfall Edition", true, false },
    { 0x1858, 0x1858, L"SteelSeries Aerox 9 Wireless", false, false },
    { 0x185A, 0x1858, L"SteelSeries Aerox 9 Wireless", true, false },
    { 0x1874, 0x1874, L"SteelSeries Aerox 9 Wireless WOW Edition", false, false },  // untested
    { 0x1840, 0x1840, L"SteelSeries Prime Wireless", false, false },
    { 0x1842, 0x1840, L"SteelSeries Prime Wireless", true, false },
    { 0x1848, 0x1848, L"SteelSeries Prime Mini Wireless", false, false },  // receiver tested in BatteryHub issue #4180
    { 0x184A, 0x1848, L"SteelSeries Prime Mini Wireless", true, false },   // cable, untested
    { 0x1860, 0x1860, L"SteelSeries Aerox 5 Wireless Diablo IV Edition", false, false },
};

std::vector<USHORT> AeroxPids() {
    std::vector<USHORT> pids;
    for (const auto& m : kAerox) pids.push_back(m.pid);
    return pids;
}

bool Aerox(HidDev& d, USHORT pid, DeviceStatus& s) {
    auto m = std::find_if(std::begin(kAerox), std::end(kAerox), [&](const AeroxModel& a) { return a.pid == pid; });
    if (m == std::end(kAerox)) return false;
    const BYTE cmd = m->wired ? 0x92 : 0xD2;
    std::vector<BYTE> r;
    if (!QueryEcho(d, cmd, r, m->percent ? 3 : 2)) return false;
    if (m->percent && r[1] > 0x02) return false;  // not a Gen 2 status byte
    bool off = m->percent ? (!m->wired && r[1] == 0x00 && r[2] == 0x00) : (r[1] & 0x7F) == 0;
    if (off) return false;
    s = Mouse(pid, m->name, m->wired);
    s.key = L"steelseries:" + Hex4(m->receiverPid);
    s.graceSec = 1800;
    if (m->percent) {
        s.charging = r[1] != 0x00;
        if (r[2] <= 100) s.percent = r[2];
    } else if ((r[1] & 0x7F) <= 21) {  // only levels 1..21 represent 0..100%
        s.percent = ((r[1] & 0x7F) - 1) * 5;
        s.charging = (r[1] & 0x80) != 0;
    }
    return true;
}

// Rival 3 Wireless (+ Gen 2), Rival 650: AA 01 -> [0] %, [2] charging.
bool Rival(HidDev& d, USHORT pid, DeviceStatus& s) {
    std::vector<BYTE> r;
    if (!WriteRead(d, { 0x00, 0xAA, 0x01 }, r, 300) || r.size() < 3) return false;
    bool rival650 = pid == 0x172B || pid == 0x1726;
    s = Mouse(pid, rival650 ? L"SteelSeries Rival 650 Wireless" : pid == 0x1872 ? L"SteelSeries Rival 3 Wireless Gen 2" : L"SteelSeries Rival 3 Wireless",
              pid == 0x172B);
    if (rival650) s.key = L"steelseries:172B";  // one entry whether it answers on the cable or the receiver
    s.percent = Clamp100(r[0]);
    s.charging = r[2] != 0;
    return true;
}

// Rival Pro (UWB, hot-swappable batteries): 92 -> 92 00 <mouse %> <flag> <spare battery %>.
// From the Rival Pro support pull request on rivalcfg (github.com/flozz/rivalcfg/pull/294).
bool RivalPro(HidDev& d, USHORT pid, DeviceStatus& s) {
    d.Flush();
    if (!d.Write({ 0x00, 0x92 })) return false;
    std::vector<BYTE> r;
    ULONGLONG end = GetTickCount64() + 500;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0 || d.Read(r, left) < 3) return false;
        if (r[0] == 0x92 && r[1] == 0x00) break;
    }
    if (r[2] > 100) return false;
    s = Mouse(pid, L"SteelSeries Rival Pro", false);
    s.via = L"UWB base station";
    s.percent = r[2];
    return true;
}

struct Model {
    std::vector<USHORT> pids;
    bool (*accept)(const HidColl&);
    bool (*poll)(HidDev&, USHORT, DeviceStatus&);
};

bool PageFF43(const HidColl& c) { return c.page() == 0xFF43 && c.usage() == 0x0202; }
bool PageFFC0(const HidColl& c) { return c.page() == 0xFFC0 && c.usage() == 0x0001; }
bool Iface0(const HidColl& c) { return c.iface == 0 && c.outLen() > 0; }
bool Iface2(const HidColl& c) { return c.iface == 2 && c.outLen() > 0; }
bool Iface3(const HidColl& c) { return c.iface == 3 && c.outLen() > 0; }
bool Iface4(const HidColl& c) { return c.iface == 4 && c.outLen() > 0; }

const Model kModels[] = {
    { { 0x12B3, 0x12B6, 0x12D7, 0x12D5 }, PageFF43, Arctis1 },
    { { 0x1260, 0x12AD, 0x1252 }, PageFF43, Arctis7 },
    // 12C4: a later Arctis 9 revision, listed by HeadsetControl as not verified on hardware.
    { { 0x12C2, 0x12C4 }, Iface0, Arctis9 },
    { { 0x1290 }, Iface0, ArctisProWireless },
    // 12E5: another Nova Pro Wireless base station id (listed with 12E0); untested.
    { { 0x12E0, 0x12E5, 0x225D }, Iface4, NovaProWireless },
    { { 0x220E, 0x2212, 0x2216, 0x2236, 0x2269, 0x226D, 0x2232, 0x2253, 0x230A, 0x2317, 0x2202, 0x22A1, 0x227E, 0x2206, 0x2258, 0x229E,
        0x22AD, 0x223A, 0x22A9, 0x227A, 0x22A4, 0x22A5, 0x220A, 0x22A7, 0x2298,
        0x2264, 0x2255, 0x22AB },  // Nova 5X, Nova 7 WOW Edition, untested
      PageFFC0, NovaFamily },
    { AeroxPids(), Iface3, Aerox },
    { { 0x1830, 0x1872 }, Iface3, Rival },
    { { 0x172B, 0x1726 }, Iface0, Rival },  // Rival 650: cable, 2.4 GHz receiver
    { { 0x1880 }, Iface2, RivalPro },
};

}  // namespace

void PollSteelSeries(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(0x1038)) {
        for (const auto& m : kModels) {
            if (!In(pid, m.pids)) continue;
            for (const HidColl* c : ctx.Find(vid, pid, m.accept)) {
                HidDev d;
                DeviceStatus s;
                if (!d.Open(*c) || !m.poll(d, pid, s)) continue;
                // Aerox/Prime and Rival 650 can answer on both products; keep one entry, preferring the cable.
                auto dup = std::find_if(ctx.out.begin(), ctx.out.end(), [&](const DeviceStatus& o) { return o.key == s.key; });
                if (dup == ctx.out.end()) ctx.Add(s, vid, pid);
                else {
                    if (s.via == L"USB cable") *dup = s;
                    ctx.Claim(vid, pid);
                }
                break;
            }
            break;
        }
    }
}

}

void PollSteelSeries(PollContext& ctx) { wb_driver_steelseries::PollSteelSeries(ctx); }

namespace wb_driver_steelseries_elite {
// SteelSeries Arctis Nova Elite (base station 1038:2244), without SteelSeries GG. A different exchange from
// the Nova 7 / Nova Pro family in wb_driver_steelseries.
// Ported from HaloBattery (github.com/HeyOkay/HaloBattery, providers/steelseries_elite.py, MIT; the level and
// charging were confirmed there against SteelSeries GG on a real station), from elegos/Linux-Arctis-Manager
// and loteran/Arctis-Sound-Manager (nova_elite.yaml, made from a USB capture of SteelSeries GG).
//   request: 64-byte output report 01 B0 00 ... to an interface-3 vendor collection (FFC0 first)
//   direct reply 01 B0: [6] headset level, [14] power (01 headset off, 02 on the cable), [15] charging (02)
//   or pushed frames 07 B7 <level> <spare> <charging 02> and 07 B5 <?> <bt> <power>, on either collection.
// Only the status request is sent.
namespace {

constexpr USHORT kVid = 0x1038, kPid = 0x2244;

}  // namespace

void PollSteelSeriesElite(PollContext& ctx) {
    if (ctx.IsClaimed(kVid, kPid)) return;
    auto colls = ctx.Find(kVid, kPid, [](const HidColl& c) { return c.iface == 3 && (c.inLen() > 0 || c.outLen() > 0); });
    if (colls.empty()) return;
    // FFC0 first, then other vendor pages (the station splits interface 3 into two collections).
    std::stable_sort(colls.begin(), colls.end(), [](const HidColl* a, const HidColl* b) {
        auto rank = [](const HidColl* c) { return c->page() == 0xFFC0 ? 0 : c->page() >= 0xFF00 ? 1 : 2; };
        return rank(a) < rank(b);
    });
    std::vector<std::unique_ptr<HidDev>> handles;
    for (const HidColl* c : colls) {
        auto d = std::make_unique<HidDev>();
        if (d->Open(*c)) {
            d->Flush();
            handles.push_back(std::move(d));
        }
    }
    bool sent = false;
    for (auto& d : handles)
        if (d->coll().page() >= 0xFF00 && d->coll().outLen() > 0) {
            std::vector<BYTE> req(64, 0);
            req[0] = 0x01;
            req[1] = 0xB0;
            if (d->Write(req)) { sent = true; break; }  // a collection without report 01 refuses it
        }
    if (!sent) return;
    int level = -1, power = -1;
    bool charging = false;
    ULONGLONG end = GetTickCount64() + 1000;
    std::vector<BYTE> r;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0 && (level < 0 || power < 0)) {
        for (auto& d : handles) {
            int n = d->Read(r, 30);
            if (n == HidDev::kReadError) return;  // the base station is gone
            if (n < 5) continue;
            if (r[0] == 0x01 && r[1] == 0xB0 && n > 15) {  // the direct reply
                if (r[6] <= 100) level = r[6];
                charging = r[15] == 0x02;
                power = r[14];
            } else if (r[0] == 0x07 && r[1] == 0xB7 && r[2] <= 100) {
                level = r[2];
                charging = r[4] == 0x02;
            } else if (r[0] == 0x07 && r[1] == 0xB5) {
                power = r[4];
            }
        }
        if (power == 0x01) break;  // headset off
    }
    if (power == 0x01 || level < 0) return;
    DeviceStatus s;
    s.key = L"steelseries:2244";
    s.name = L"SteelSeries Arctis Nova Elite";
    s.kind = DeviceKind::Headset;
    s.via = L"Base station";
    s.percent = level;
    s.charging = charging || power == 0x02;
    ctx.Add(s, kVid, kPid);
}

// SteelSeries Arctis Nova Pro Omni (base station 1038:2290; 2270 is listed with it): the same 01 B0 status block on
// the FFC0:0001 collection, read differently: [6] headset level (99 = full), [14] 08 = headset linked, [15] 01 = off,
// 02 = charging. From Linux-Arctis-Manager. Untested here.
void PollSteelSeriesOmni(PollContext& ctx) {
    for (USHORT pid : { (USHORT)0x2290, (USHORT)0x2270 }) {
        if (ctx.IsClaimed(kVid, pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, pid, [](const HidColl& c) { return c.page() == 0xFFC0 && c.usage() == 0x0001 && c.outLen() > 0; })) {
            HidDev d;
            if (!d.Open(*c)) continue;
            d.Flush();
            std::vector<BYTE> req(64, 0);
            req[0] = 0x01;
            req[1] = 0xB0;
            if (!d.Write(req)) continue;
            std::vector<BYTE> r;
            bool got = false;
            ULONGLONG end = GetTickCount64() + 1000;
            for (;;) {
                int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
                if (left <= 0 || d.Read(r, left) < 0) break;
                if (r.size() >= 17 && r[0] == 0x01 && r[1] == 0xB0) { got = true; break; }
            }
            if (!got) continue;
            DeviceStatus s;
            s.key = L"steelseries:" + Hex4(pid);
            s.name = L"SteelSeries Arctis Nova Pro Omni";
            s.kind = DeviceKind::Headset;
            s.via = L"Base station";
            s.connected = r[14] == 0x08 && r[15] != 0x01;
            s.charging = r[15] == 0x02;
            if (s.connected) s.percent = r[6] >= 99 ? 100 : r[6];
            ctx.Add(s, kVid, pid);
            break;
        }
    }
}

}

void PollSteelSeriesElite(PollContext& ctx) { wb_driver_steelseries_elite::PollSteelSeriesElite(ctx); }
void PollSteelSeriesOmni(PollContext& ctx) { wb_driver_steelseries_elite::PollSteelSeriesOmni(ctx); }
namespace wb_driver_switch_pro {
// Switch Pro-compatible controllers (057E:2009), including the GameSir Tarantula Pro
// over its 2.4 GHz receiver in Switch mode.
// SDL's SDL_hidapi_switch.c documents byte 2 of full input report 0x30:
// bits 7..5 are the battery level (0..4) and bit 4 indicates charging.
// Steam Input or another host must enable full reports. The driver only listens.

void PollSwitchPro(PollContext& ctx) {
    constexpr USHORT vid = 0x057E;
    constexpr USHORT pid = 0x2009;
    static constexpr const wchar_t* levels[] = {
        L"Empty", L"Critical", L"Low", L"Medium", L"Full",
    };

    for (const HidColl* c : ctx.Find(vid, pid, [](const HidColl& c) {
             return c.page() == 0x01 && (c.usage() == 0x04 || c.usage() == 0x05) && c.inLen() >= 13;
         })) {
        HidDev d;
        if (!d.OpenReadOnly(*c)) continue;

        const ULONGLONG deadline = GetTickCount64() + 350;
        std::vector<BYTE> report;
        for (ULONGLONG now = GetTickCount64(); now < deadline; now = GetTickCount64()) {
            const int size = d.Read(report, (int)(deadline - now));
            if (size < 0) break;
            if (size < 13 || report[0] != 0x30) continue;

            const int level = (report[2] & 0xE0) >> 5;
            if (level > 4) continue;

            // Use the HID path for identity, as in the PlayStation driver.
            UINT pathHash = 2166136261u;
            for (wchar_t ch : c->path) {
                pathHash ^= ch;
                pathHash *= 16777619u;
            }
            DeviceStatus s;
            s.key = L"switchpro:" + std::to_wstring(pathHash);
            s.name = HidProduct(*c);
            if (s.name.empty()) s.name = L"Nintendo Switch Pro Controller";
            s.kind = DeviceKind::Gamepad;
            s.via = L"Switch mode";
            s.percent = 25 * level;
            s.levelText = levels[level];
            s.charging = (report[2] & 0x10) != 0 && level < 4;
            s.graceSec = 300;
            ctx.Add(s, vid, pid);
            break;
        }
    }
}

}

void PollSwitchPro(PollContext& ctx) { wb_driver_switch_pro::PollSwitchPro(ctx); }
namespace wb_driver_vaxee {
// VAXEE 4K and 8K receivers and ZYGEN NP-01S V2 USB cable. Protocol reference:
// https://github.com/stuffz/mouse-battery-monitor/blob/main/docs/VAXEE.md
// Only battery (0B) and charging (10) reads are sent; never configuration writes.
namespace {
constexpr USHORT kVid = 0x3057;
constexpr USHORT kReceiver = 0x1002;
constexpr USHORT kReceiver4K = 0x2001;
constexpr USHORT kReceiver8K = 0x2002;
constexpr USHORT kCable = 0x1011;

bool IsCable(USHORT pid) { return pid == kCable || pid == 0x1013 || pid == 0x1014 || pid == 0x1015; }
bool Supported(USHORT pid) {
    return pid == kReceiver || pid == 0x1007 /* XE-S, untested */ || pid == kReceiver4K || pid == kReceiver8K || IsCable(pid);
}

bool Query(HidDev& d, BYTE command, BYTE& value) {
    std::vector<BYTE> request(64, 0);
    request[0] = 0x0E;
    request[1] = 0xA5;
    request[2] = command;
    request[3] = 0x01;  // READ, not WRITE (02)
    request[4] = 0x01;
    if (!d.SetFeature(request)) return false;
    Sleep(100);
    std::vector<BYTE> reply;
    if (!d.GetFeature(0x0E, reply) || reply.size() < 6 ||
        reply[0] != 0x0E || reply[1] != 0xA5 ||
        reply[2] != command || reply[4] != 1) return false;
    value = reply[5];
    return true;
}
}  // namespace

void PollVaxee(PollContext& ctx) {
    // End the UI's sleeping-device grace period immediately when the physical
    // USB device disappears (including moving the cable from receiver to mouse).
    static std::map<std::wstring, DeviceStatus> lastGood;
    for (auto it = lastGood.begin(); it != lastGood.end();) {
        bool present = false;
        for (const auto& c : ctx.colls)
            if (c.path == it->first) { present = true; break; }
        if (present) { ++it; continue; }
        DeviceStatus gone = it->second;
        gone.connected = false;
        gone.percent = -1;
        gone.charging = false;
        ctx.out.push_back(gone);
        it = lastGood.erase(it);
    }
    for (const auto& product : ctx.Products(kVid)) {
        const USHORT pid = product.second;
        if (!Supported(pid)) continue;
        for (const HidColl* c : ctx.Find(kVid, pid, [](const HidColl& c) {
                 return c.page() == 0xFF05 && c.usage() == 1 && c.featLen() == 64;
             })) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            BYTE battery = 0;
            bool valid = false;
            for (int attempt = 0; attempt < 2 && !valid; ++attempt)
                valid = Query(d, 0x0B, battery) && battery <= 20;
            if (!valid) continue;  // UI keeps the last reading dimmed during the grace period.
            DeviceStatus s;
            // A "gone" entry pushed above for the same mouse on its old port is replaced, not duplicated.
            s.key = ctx.StableKey(L"vaxee:" + Hex4(pid));
            ctx.out.erase(std::remove_if(ctx.out.begin(), ctx.out.end(), [&](const DeviceStatus& o) {
                              return o.key == s.key && !o.connected;
                          }), ctx.out.end());
            s.name = pid == kCable        ? L"ZYGEN NP-01S V2 Wireless"
                     : pid == kReceiver8K ? L"VAXEE 8K Wireless"
                                          : L"VAXEE wireless mouse";
            s.kind = DeviceKind::Mouse;
            s.via = IsCable(pid) ? L"USB cable" : L"2.4 GHz receiver";
            s.percent = battery * 5;
            s.graceSec = 1800;
            BYTE charging = 0;
            if (Query(d, 0x10, charging)) s.charging = charging != 0;
            lastGood[c->path] = s;
            ctx.Add(s, kVid, pid);
            break;
        }
    }
}

}

void PollVaxee(PollContext& ctx) { wb_driver_vaxee::PollVaxee(ctx); }
namespace wb_driver_wlmouse {
// WLMouse (VID 36A7): Beast X 8K, Beast X Mini / Mini Pro, Beast X Pro, Beast MAX, Sword X 8K, Beast G and
// their receivers. The Sword X 8K ids (A878 receiver, A879 cable) and its FFFF:0000 collection come from an
// owner (BatteryHub issue #75). The Beast X V2 8K receiver (A856) comes from an owner (BatteryHub issue #121):
// it exposes the same 65-byte FFFF:0000 collection on interface 2 as the other 8K receivers, so it gets the
// same query (HaloBattery sends it to every 36A7 product id). Its cable id is not known yet.
// Beast G (BatteryHub issue #237): A860 is its 8K receiver and A861 its cable, per the official WL MOUSE HUB
// device list as recorded by github.com/late-autumn-gif/mousedock (docs/device-db/mouse-db.json, same
// Feature 0 / 0x83 battery query), github.com/OpenMouse-Project/mouse-protocol (src/drivers/vendors.ts) and
// github.com/Zelozzzz/dorsal (src/dorsal/models.py).
// Beast X Mini Pro cable (A869) and the WLMouse 1K receiver (A882, shared by several models): read on hardware
// (BatteryHub issue #342). The 1K receiver stays silent while the mouse is paired to its 8K receiver.
// HUAN, HUAN M and STRIDER (A863 / A872 8K receivers, A864 / A859 / A873 cables), the Beast MAX cable A881 and
// the YING cable A875 have the same FFFF:0000 65-byte collection, untested.
// The YING 8K receiver (A874) is handled by the Glorious driver.
// Read-only status query on the vendor collection (usage page FFFF, 65-byte feature report 0):
//   SET_FEATURE [00][00][00][02][02][00][83][00 ...], then GET_FEATURE report 0 until
//   [00][status][00][02][02][00][83][charging][battery%]; status A1 / A2 = answered, A0 = mouse asleep.
//   No checksum. The receiver answers for the mouse; a silent receiver means the mouse is asleep or off.
// From github.com/djnawara/mouse-gauge (verified on a Beast X 8K through its A883 receiver) and
// github.com/Waturus/HaloBattery (providers/wlmouse.py; A880 receiver confirmed on hardware).
// Not handled: A887 / A888 (Beast X 4K / original Beast X). The sources disagree on their protocol
// (an output report 04 query, or a different CRC framing) and one reports they never answer this query.
namespace {

const USHORT kVid = 0x36A7;

// Cables come before receivers: a mouse on its cable with the receiver also plugged in shows up under both
// ids, so a cable that answers claims its receiver (`receiverPid`) and the mouse is listed once.
struct Model { USHORT pid; bool receiver; const wchar_t* name; USHORT receiverPid; };
const Model kModels[] = {
    { 0xA879, false, L"WLMouse Sword X 8K", 0xA878 },
    { 0xA884, false, L"WLMouse Beast X 8K", 0xA883 },
    { 0xA861, false, L"WLMouse Beast G", 0xA860 },
    { 0xA869, false, L"WLMouse Beast X Mini Pro", 0xA868 },  // cable (BatteryHub issue #342)
    { 0xA866, false, L"WLMouse mouse", 0 },
    { 0xA867, false, L"WLMouse mouse", 0 },
    { 0xA871, false, L"WLMouse Beast X Pro", 0xA870 },  // cable; tested on the charging Beast X Pro
    { 0xA886, false, L"WLMouse Beast X Mini", 0xA885 },  // cable (seen on hardware)
    { 0xA864, false, L"WLMouse HUAN", 0xA863 },
    { 0xA859, false, L"WLMouse HUAN M", 0 },
    { 0xA873, false, L"WLMouse STRIDER", 0xA872 },
    { 0xA881, false, L"WLMouse Beast MAX", 0xA880 },
    { 0xA875, false, L"WLMouse YING", 0xA874 },
    { 0xA863, true, L"WLMouse HUAN", 0 },
    { 0xA872, true, L"WLMouse STRIDER", 0 },
    { 0xA856, true, L"WLMouse Beast X V2", 0 },  // 8K receiver; seen with a Beast X V2 Max
    { 0xA860, true, L"WLMouse Beast G", 0 },  // 8K receiver
    { 0xA868, true, L"WLMouse Beast X Mini Pro", 0 },
    { 0xA870, true, L"WLMouse Beast X Pro", 0 },
    { 0xA878, true, L"WLMouse Sword X 8K", 0 },
    { 0xA880, true, L"WLMouse Beast MAX", 0 },
    { 0xA882, true, L"WLMouse mouse", 0 },  // 1K receiver, shared by several models
    { 0xA883, true, L"WLMouse Beast X 8K", 0 },
    { 0xA885, true, L"WLMouse Beast X Mini", 0 },
};

enum class Reply { Battery, Asleep, None };

Reply Query(HidDev& d, int& pct, bool& charging) {
    std::vector<BYTE> req(65, 0);  // [0] = report id 0
    req[3] = 0x02;
    req[4] = 0x02;
    req[6] = 0x83;
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!d.SetFeature(req)) return Reply::None;
        for (int read = 0; read < 6; ++read) {
            Sleep(60);
            std::vector<BYTE> r;
            if (!d.GetFeature(0x00, r) || r.size() < 9) return Reply::None;
            if (r[3] != 0x02 || r[4] != 0x02 || r[6] != 0x83) continue;  // not the reply (yet)
            if (r[1] == 0xA0) return Reply::Asleep;
            if (r[1] != 0xA1 && r[1] != 0xA2) continue;  // still our own request echoed back
            if (r[8] > 100) return Reply::None;
            pct = r[8];
            charging = r[7] == 0x01;
            return Reply::Battery;
        }
    }
    return Reply::None;
}

}  // namespace

void PollWlmouse(PollContext& ctx) {
    for (const Model& m : kModels) {
        if (ctx.IsClaimed(kVid, m.pid)) continue;
        auto colls = ctx.Find(kVid, m.pid, [](const HidColl& c) { return c.page() == 0xFFFF && c.featLen() >= 65; });
        // Usage 0 is the collection that answers in both sources; try it first.
        std::stable_sort(colls.begin(), colls.end(), [](const HidColl* a, const HidColl* b) {
            return (a->usage() == 0) > (b->usage() == 0);
        });
        for (const HidColl* c : colls) {
            HidDev d;
            if (!d.OpenFeatureOnly(*c)) continue;
            int pct = -1;
            bool charging = false;
            Reply rep = Query(d, pct, charging);
            if (rep == Reply::None) continue;
            DeviceStatus s;
            s.key = L"wlmouse:" + Hex4(m.pid);
            s.name = m.name;
            s.kind = DeviceKind::Mouse;
            s.via = m.receiver ? L"2.4 GHz receiver" : L"USB cable";
            if (m.receiver) s.graceSec = 1800;  // a sleeping mouse can leave the receiver silent
            if (rep == Reply::Asleep) {
                s.asleep = true;  // shown with the last known value
            } else {
                s.percent = pct;
                s.charging = charging;
            }
            ctx.Add(s, kVid, m.pid);
            if (m.receiverPid) ctx.Claim(kVid, m.receiverPid);  // same mouse, already listed via its cable
            break;
        }
    }
}

}

void PollWlmouse(PollContext& ctx) { wb_driver_wlmouse::PollWlmouse(ctx); }
namespace wb_driver_xiaomi {
// Xiaomi Mi Mouse 4 Pro on its receiver (2717:50FC), read on hardware by BatteryHub. Vendor collection FF03:0000,
// unnumbered 32-byte reports. The query of Xiaomi's web driver:
//   request  00 16 00 ...
//   reply    16 02 01 [level %] ...   (with a 00 in front in Xiaomi's web driver)
// The charging state isn't known.
void PollXiaomi(PollContext& ctx) {
    constexpr USHORT kVid = 0x2717, kPid = 0x50FC;
    if (ctx.IsClaimed(kVid, kPid)) return;
    for (const HidColl* c : ctx.Find(kVid, kPid, [](const HidColl& c) {
             return c.page() == 0xFF03 && c.usage() == 0x0000 && c.inLen() >= 32;
         })) {
        DeviceStatus s;
        s.key = L"xiaomi:2717:50fc";
        s.name = L"Mi Mouse 4 Pro";
        s.kind = DeviceKind::Mouse;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 1800;
        HidDev d;
        s.asleep = !d.Open(*c) || !AskHid(d, { 0x00, 0x00, 0x16 }, 2000, [&](const std::vector<BYTE>& r) {
            const size_t at = !r.empty() && r[0] == 0x00 ? 1 : 0;
            if (r.size() < at + 4 || r[at] != 0x16 || r[at + 1] != 0x02 || r[at + 2] != 0x01 || r[at + 3] > 100) return false;
            s.percent = r[at + 3];
            return true;
        });
        ctx.Add(s, kVid, kPid);
        break;
    }
}

}

void PollXiaomi(PollContext& ctx) { wb_driver_xiaomi::PollXiaomi(ctx); }
namespace wb_driver_xiberia {
// XIBERIA K03S headset on its receiver (36F9:C001), read on hardware by BatteryHub. Vendor collection FF90:0001,
// 64-byte reports with id 55:
//   request  55 65 01 00 ...
//   reply    55 65 [level %] 02 ...    on battery
//            55 65 [level %] 00 ...    on the cable, where the level isn't confirmed
// The receiver can echo a request, so a reply with state 0 and level 0 or 1 is skipped. Other XIBERIA headsets share the
// id, so the product name is checked.
void PollXiberia(PollContext& ctx) {
    constexpr USHORT kVid = 0x36F9, kPid = 0xC001;
    if (ctx.IsClaimed(kVid, kPid)) return;
    for (const HidColl* c : ctx.Find(kVid, kPid, [](const HidColl& c) {
             return c.iface == 0 && c.page() == 0xFF90 && c.usage() == 0x0001 && c.inLen() == 64 && c.outLen() == 64;
         })) {
        if (HidProduct(*c) != L"XIBERIA K03S Wireless 7.1") continue;
        DeviceStatus s;
        s.key = L"xiberia:k03s:c001";
        s.name = L"XIBERIA K03S";
        s.kind = DeviceKind::Headset;
        s.via = L"2.4 GHz receiver";
        s.graceSec = 1800;
        HidDev d;
        s.asleep = !d.Open(*c) || !AskHid(d, { 0x55, 0x65, 0x01 }, 1000, [&](const std::vector<BYTE>& r) {
            if (r.size() != 64 || r[0] != 0x55 || r[1] != 0x65 || r[2] > 100) return false;
            if (r[3] == 2) s.percent = r[2];
            else if (r[3] == 0 && r[2] > 1) s.charging = true;
            else return false;
            return true;
        });
        ctx.Add(s, kVid, kPid);
        break;
    }
}

}

void PollXiberia(PollContext& ctx) { wb_driver_xiberia::PollXiberia(ctx); }
namespace wb_driver_xinput {
namespace {

using namespace winrt::Windows::Gaming::Input;
using winrt::Windows::System::Power::BatteryStatus;

// Xbox 360 (XUSB) pads only know four battery levels. Many third-party pads in XInput mode (Flydigi Dune
// Fox / Direwolf 3, 8BitDo, GameSir) present themselves as a wired Xbox 360 pad, 045E:028E, or come
// through the Xbox 360 wireless receiver (045E:0719, 02A1). For these, Windows.Gaming.Input's battery
// report holds no measurement (a Flydigi showed a constant 100%), so they are left to the XInput
// fallback, which shows the level as text.
bool IsXusbPad(UINT16 vid, UINT16 pid) {
    return vid == 0x045E && (pid == 0x028E || pid == 0x0719 || pid == 0x02A1);
}

// Controllers that report a real battery through Windows.Gaming.Input: Microsoft's own Xbox One /
// Series pads, GameSir in Xbox (GIP) mode (e.g. G7 Pro on its receiver, 3537:105E) and the 8BitDo
// Ultimate 3 for Xbox (2DC8:2072).
bool WgiHasRealBattery(UINT16 vid, UINT16 pid) {
    return (vid == 0x045E || vid == 0x3537 || (vid == 0x2DC8 && pid == 0x2072)) && !IsXusbPad(vid, pid);
}

bool g_wgiListed = false;

// Adds Xbox controllers with a real percentage. Returns how many were added; `thirdParty` counts
// the non-Microsoft ones among them.
int PollWgi(PollContext& ctx, int& thirdParty) {
    thirdParty = 0;
    const auto claimed = ctx.claimed;  // by the vendor drivers, so that identical controllers are all added
    int added = 0;
    try {
        auto list = RawGameController::RawGameControllers();
        if (!g_wgiListed) {
            g_wgiListed = true;
            Sleep(300);  // the controller list fills in asynchronously after first use
            list = RawGameController::RawGameControllers();
        }
        for (uint32_t i = 0; i < list.Size(); i++) {
            auto raw = list.GetAt(i);
            UINT16 vid = raw.HardwareVendorId(), pid = raw.HardwareProductId();
            if (claimed.count({ vid, pid })) continue;  // a vendor driver already reads this pad
            if (!WgiHasRealBattery(vid, pid)) continue;
            auto report = raw.TryGetBatteryReport();
            if (!report) continue;
            auto rem = report.RemainingCapacityInMilliwattHours(), full = report.FullChargeCapacityInMilliwattHours();
            INT32 r = rem ? rem.Value() : 0, f = full ? full.Value() : 0;
            BatteryStatus st = report.Status();
            if (f <= 0 || st == BatteryStatus::NotPresent) continue;
            DeviceStatus s;
            s.key = L"xbox:" + Hex4(pid) + L":" + std::to_wstring(i);
            s.name = L"Xbox controller";
            if (auto raw2 = raw.try_as<IRawGameController2>()) {
                winrt::hstring name = raw2.DisplayName();
                if (!name.empty()) s.name = name.c_str();
            }
            // GIP reports a generic "Xbox One Game Controller" for third-party pads.
            if (vid == 0x3537) s.name = L"GameSir controller";
            if (vid == 0x2DC8) s.name = L"8BitDo Ultimate 3 Controller for Xbox";
            s.kind = DeviceKind::Gamepad;
            s.via = L"Xbox Wireless / Bluetooth";
            s.percent = Clamp100(r * 100 / f);
            s.charging = st == BatteryStatus::Charging;
            ctx.Add(s, vid, pid);
            added++;
            if (vid != 0x045E) thirdParty++;
        }
    } catch (...) {
        Wh_Log(L"Reading the game controllers failed: %08X", (unsigned)winrt::to_hresult());
    }
    return added;
}

using GetBatteryFn = DWORD(WINAPI*)(DWORD, BYTE, XINPUT_BATTERY_INFORMATION*);
using GetStateFn = DWORD(WINAPI*)(DWORD, XINPUT_STATE*);

struct XInputApi { GetBatteryFn battery = nullptr; GetStateFn state = nullptr; };

const XInputApi& LoadXInput() {
    static XInputApi api = [] {
        XInputApi a;
        if (HMODULE m = LoadLibraryExW(L"xinput1_4.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
            a.battery = (GetBatteryFn)GetProcAddress(m, "XInputGetBatteryInformation");
            a.state = (GetStateFn)GetProcAddress(m, "XInputGetState");
        }
        return a;
    }();
    return api;
}

}  // namespace

void PollXInput(PollContext& ctx) {
    // An Xbox controller on Bluetooth may already be listed with a real percentage.
    bool btXbox = false;
    for (auto& s : ctx.out) btXbox |= s.via == L"Bluetooth" && s.name.find(L"Xbox") != std::wstring::npos;
    int thirdParty = 0;
    int precise = btXbox ? 0 : PollWgi(ctx, thirdParty);
    // GameSir pads answer XInput's headset query with their own battery ("Full") even with nothing
    // plugged in, so skip headsets when every precisely shown controller is third-party.
    bool skipHeadset = precise > 0 && thirdParty == precise;

    const XInputApi& api = LoadXInput();
    if (!api.battery || !api.state) return;
    auto query = [&](DWORD user, BYTE type, XINPUT_BATTERY_INFORMATION& bi) {
        bi = {};
        return api.battery(user, type, &bi) == ERROR_SUCCESS && bi.BatteryType != BATTERY_TYPE_DISCONNECTED &&
               bi.BatteryType != BATTERY_TYPE_WIRED;
    };
    for (DWORD user = 0; user < 4; user++) {
        // The Xbox Wireless adapter answers battery queries for empty slots too (one controller
        // showed up as four "Medium" headsets), so only look at slots with a controller connected.
        XINPUT_STATE state{};
        if (api.state(user, &state) != ERROR_SUCCESS) continue;
        XINPUT_BATTERY_INFORMATION pad{};
        const bool hasPad = query(user, BATTERY_DEVTYPE_GAMEPAD, pad);
        for (BYTE type : { (BYTE)BATTERY_DEVTYPE_GAMEPAD, (BYTE)BATTERY_DEVTYPE_HEADSET }) {
            if (type == BATTERY_DEVTYPE_GAMEPAD && (btXbox || precise > 0)) continue;  // already shown precisely
            if (type == BATTERY_DEVTYPE_HEADSET && skipHeadset) continue;
            XINPUT_BATTERY_INFORMATION bi{};
            if (type == BATTERY_DEVTYPE_GAMEPAD) {
                if (!hasPad) continue;
                bi = pad;
            } else {
                if (!query(user, type, bi)) continue;
                // Without a headset plugged in, the headset query can still answer with an unknown type.
                if (bi.BatteryType == BATTERY_TYPE_UNKNOWN) continue;
                // Xbox One / Series controllers echo their own battery back for the headset query.
                // Headsets on these controllers are powered by the controller, so a mirrored answer
                // is not a headset.
                if (hasPad && bi.BatteryType == pad.BatteryType && bi.BatteryLevel == pad.BatteryLevel) continue;
            }
            DeviceStatus s;
            s.key = L"xinput:" + std::to_wstring(user) + L":" + std::to_wstring(type);
            s.name = type == BATTERY_DEVTYPE_GAMEPAD ? L"Xbox controller " + std::to_wstring(user + 1) : L"Xbox headset";
            s.kind = type == BATTERY_DEVTYPE_GAMEPAD ? DeviceKind::Gamepad : DeviceKind::Headset;
            s.via = L"Xbox Wireless";
            switch (bi.BatteryLevel) {
                case BATTERY_LEVEL_EMPTY:  s.percent = 5;   s.levelText = L"Empty";  break;
                case BATTERY_LEVEL_LOW:    s.percent = 25;  s.levelText = L"Low";    break;
                case BATTERY_LEVEL_MEDIUM: s.percent = 60;  s.levelText = L"Medium"; break;
                default:                   s.percent = 100; s.levelText = L"Full";   break;
            }
            ctx.out.push_back(s);
        }
    }
}

}

void PollXInput(PollContext& ctx) { wb_driver_xinput::PollXInput(ctx); }

namespace wb_driver_zowie {
// BenQ ZOWIE wireless mice (VID 04A5). Zowie ships no software; these vendor commands were
// reverse-engineered by the community. Only the read-only battery commands below are ever sent
// (other EC-CW commands reboot the receiver and unpair the mouse).
//  * EC-CW series (EC1/EC2/EC3-CW): receiver 8006, cable 8005. Unnumbered 64-byte output report
//    [A5 03]; reply [mV lo][mV hi][percent]... mV = 0 when the mouse is not linked.
//    The Enhanced Receiver declares this collection on usage page 00FF instead of FFxx.
//    From github.com/yleshchuk/zowie-battery.
//  * DW series (U2-DW, S2-DW ...): receiver 800A, EC-DW cable 800D. Output report 08 [B4 15] on usage
//    page FF03, reply input report 09 on usage page FF04: mV = ([1] * 256 + [2]) * 10, [4] == C8.
//    From github.com/IgnacioBarb/zowie-battery-tray (MIT).
//  * U2: receiver 8008 (product string "BenQ ZOWIE Gaming Mouse"), same FF03 / FF04 layout and
//    commands as the DW series.
// On the charging dock the mouse charges over contacts, so nothing new shows up on USB; over radio
// only the voltage arrives. Charging is therefore inferred from how the voltage moves (same rules
// as zowie-battery-tray): a rise of 50 mV above the lowest reading means it went on the dock, a
// drop of 20 mV below the highest means it came off.
namespace {

// Voltage -> % anchored on the mouse's own LED thresholds (10 / 25 / 50 %).
int ZowiePercent(int mv) {
    static const int v[] = { 4200, 4000, 3890, 3760, 3680, 3500 };
    static const int p[] = { 100, 75, 50, 25, 10, 0 };
    return Interpolate(mv, v, p, 6);
}

// Charging guess from the voltage trend of one receiver. Only touched by the polling thread.
struct ChargeTrend {
    bool has = false, charging = false;
    int peak = 0, trough = 0;

    bool Update(int mv) {
        if (!has) {
            has = true;
            charging = mv >= 4250;  // a resting Li-ion cell never sits above ~4.2 V
            peak = trough = mv;
        } else if (charging) {
            peak = std::max(peak, mv);
            if (mv <= peak - 20) { charging = false; trough = mv; }
        } else {
            trough = std::min(trough, mv);
            if (mv >= trough + 50) { charging = true; peak = mv; }
        }
        return charging;
    }
};
std::map<USHORT, ChargeTrend> g_trend;

bool PollCw(PollContext& ctx, USHORT pid) {
    for (const HidColl* c : ctx.Find(0x04A5, pid, [](const HidColl& c) {
             return (c.page() >= 0xFF00 || c.page() == 0x00FF) && c.outLen() == 65;
         })) {
        HidDev d;
        if (!d.Open(*c)) continue;
        d.Flush();
        if (!d.Write({ 0x00, 0xA5, 0x03 })) continue;
        std::vector<BYTE> r;
        if (d.Read(r, 1000) < 3) continue;
        int mv = r[0] | (r[1] << 8);
        if (mv != 0 && (mv < 3000 || mv > 4500)) continue;  // not a battery reply
        DeviceStatus s;
        s.key = L"zowie:" + Hex4(pid);
        s.name = L"ZOWIE EC-CW";
        s.kind = DeviceKind::Mouse;
        s.via = pid == 0x8005 ? L"USB cable" : L"2.4 GHz receiver";
        s.charging = pid == 0x8005;
        if (mv == 0) {
            s.connected = false;
        } else {
            s.millivolts = mv;
            s.percent = (r[2] >= 1 && r[2] <= 100) ? r[2] : ZowiePercent(mv);
        }
        ctx.Add(s, 0x04A5, pid);
        return true;
    }
    return false;
}

bool PollDw(PollContext& ctx, USHORT pid) {
    auto cmd = ctx.Find(0x04A5, pid, [](const HidColl& c) { return c.page() == 0xFF03 && c.outLen() == 16; });
    auto rep = ctx.Find(0x04A5, pid, [](const HidColl& c) { return c.page() == 0xFF04 && c.inLen() == 16; });
    if (cmd.empty() || rep.empty()) return false;
    HidDev in, out;
    if (!in.Open(*rep[0]) || !out.Open(*cmd[0])) return false;  // open the reply channel first
    in.Flush();
    if (!out.Write({ 0x08, 0xB4, 0x15 })) return false;
    std::vector<BYTE> r;
    ULONGLONG end = GetTickCount64() + 1500;
    bool ok = false;
    while ((LONGLONG)end - (LONGLONG)GetTickCount64() > 0) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (in.Read(r, left) < 5) break;
        if (r[0] == 0x09) { ok = true; break; }
    }
    if (!ok || r[1] == 0xE6 || r[4] != 0xC8) return false;
    int mv = (r[1] * 256 + r[2]) * 10;
    bool cable = pid != 0x800A && pid != 0x8008;
    DeviceStatus s;
    s.key = L"zowie:" + Hex4(pid);
    s.name = HidProduct(*cmd[0]);
    if (pid == 0x8008) s.name = L"ZOWIE U2";
    else if (s.name.empty() || s.name.find(L"Receiver") != std::wstring::npos) s.name = L"ZOWIE DW mouse";
    s.kind = DeviceKind::Mouse;
    s.via = cable ? L"USB cable" : L"2.4 GHz receiver";
    if (mv == 0) {
        s.connected = false;
    } else {
        s.millivolts = mv;
        s.percent = ZowiePercent(mv);
        s.charging = cable || g_trend[pid].Update(mv);
    }
    ctx.Add(s, 0x04A5, pid);
    return true;
}

}  // namespace

void PollZowie(PollContext& ctx) {
    for (auto [vid, pid] : ctx.Products(0x04A5)) {
        if (pid == 0x8005 || pid == 0x8006) PollCw(ctx, pid);
        else if (pid == 0x800A || pid == 0x800D || pid == 0x8008) PollDw(ctx, pid);
    }
}

}

void PollZowie(PollContext& ctx) { wb_driver_zowie::PollZowie(ctx); }

namespace wb_poll {
// Runs every driver in order. Vendor drivers go first and claim the devices they handle; the
// generic fallbacks then only look at what is left.
std::vector<DeviceStatus> PollAllDevices(HANDLE stopEvent) {
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return {};
    StartAirPods();
    PollContext ctx;
    ctx.colls = EnumHid();
    ctx.colls.erase(std::remove_if(ctx.colls.begin(), ctx.colls.end(),
                                   [](const HidColl& c) { return ModConfig::IsIgnored(c.vid, c.pid); }),
                    ctx.colls.end());
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollGlorious(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollGloriousModelI2(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAula(ctx);  // before Kysona, which shares the 3554 vendor id and would probe it first
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAulaMouse(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAulaHeadset(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollDareu(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollPiao(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollDarmoshark(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollDarmosharkNrf(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollWaizowlOgm(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAtkSerial(ctx);  // before Kysona, which shares the ATK vendor id
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAtkMercury(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAtkKeyboard(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollPulsar(ctx);  // before Kysona, which also reads vendor 3710
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAtkBitmouse(ctx);  // before Kysona, which shares the ATK vendor id
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollHub5565Headsets(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollHecateG5mPro(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollKysona(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollKeychron(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollIChipKeyboard(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollCherry(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollCrociris(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollXiberia(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollArbiter(ctx);  // before LAMZU, which shares the 373E vendor id
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollLamzu(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollEndgame(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollEndgameWe(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollVaxee(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollWlmouse(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollNinjutso(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollSprime(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollPwnage(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollBloody(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAkko(ctx);  // before Rongyuan, same vendor id 38EE
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAkkoKeyboard(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollRongyuan(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollVgnTurbo(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAulaF99Max(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollSonixFefc(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAjazzAj200p(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollHecateG5(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollFnatic(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollSolakaka(ctx);  // before the EWEADN X23, which shares 04F3:026F
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollEweadnX23(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollSonyInzone(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollPlayStationLink(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollFractal(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollJbl(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollIkf(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollRog(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollZowie(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMchoseA5(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollRapoo(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAreson(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMchoseG3(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMsi(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMachenike(ctx);  // before the Ajazz readers in MiscMice, same 248A vendor id
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMchoseModern(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollXiaomi(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMchoseHeadset(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMchoseV9Pro(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMchoseKeyboard(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMl903Nearlink(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollDexp(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollGamebooster(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMiscMice(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollRazerHeadsets(ctx);  // before the generic Razer driver, which shares the vendor id
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollRazerKrakenV3Pro(ctx);  // likewise
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollHyperX(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollLogitechG735(ctx);  // before Logitech, which shares the 046D vendor id
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollLogitechCenturion(ctx);  // likewise
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollLogitechG321(ctx);  // likewise
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollLogitechG435(ctx);  // likewise
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollLogitechG930(ctx);  // likewise
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAstro(ctx);  // before Logitech, which shares the 046D vendor id
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollLogitech(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollRazer(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollSteelSeriesElite(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollSteelSeriesOmni(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollSteelSeries(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAudeze(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollEndorfy(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollRoccat(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAkg(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollNzxt(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollFifine(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollLenovoVoip(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollCorsair(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollCoolerMaster(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollPlayStation(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollSwitchPro(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollGameSir(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollMojhon(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollSonyPulse3d(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollPhoneLink(ctx);  // before the Bluetooth fallback, which can list the phone too
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAlienware(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollHidBatteryClass(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollSonyHeadphones(ctx);  // before the Bluetooth fallback, which skips the headphones it lists
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollBluetooth(ctx);  // before the generic HID check: Windows' own level wins for the same device
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollGenericHid(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollAirPods(ctx);
    if (stopEvent && WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return ctx.out;
    PollXInput(ctx);
    return ctx.out;
}

}

std::vector<DeviceStatus> PollAllDevices(HANDLE stopEvent) { return wb_poll::PollAllDevices(stopEvent); }

namespace wb_app {
// Tray app showing the battery level of wireless mice, headsets and Bluetooth devices (from BatteryHub's main.cpp).
namespace {

constexpr UINT WM_TRAY = WM_APP + 1;
constexpr UINT WM_RESULTS = WM_APP + 2;
constexpr UINT WM_WIDGET_MENU = WidgetIpc::kMenuMessage;
constexpr UINT_PTR TIMER_DEBOUNCE = 1;
constexpr UINT_PTR TIMER_FALLBACK = 2;
constexpr ULONGLONG WIDGET_GRACE_MS = 10000;

constexpr UINT PLACEHOLDER_ID = 1;

enum MenuId : UINT { ID_REFRESH = 100, ID_DEVICE_FIRST = 1000 };

const wchar_t* kAppName = L"Taskbar Wireless Battery Widget";

HWND g_hwnd;
HANDLE g_refreshEvt, g_stopEvt, g_worker, g_airpodsEvt;
UINT g_taskbarCreatedMsg;
bool g_lightTaskbar;
bool g_wantWidget = true;      // user's choice: taskbar widget (default) or tray icons
bool g_useWidget = false;      // what is actually shown right now
HWND g_receiver = nullptr;     // Explorer's widget receiver while the taskbar widget is attached
ULONGLONG g_receiverMissingSince = 0;  // when Reconcile found no receiver, 0 while it exists
bool g_hideLastKnown = false;  // hide (last known) / asleep devices from taskbar and tray

struct TrayEntry {
    UINT uid = 0;
    DeviceStatus st;
    int lastPct = -1;        // last known percentage, kept while the device sleeps
    ULONGLONG lastSeen = 0;
    bool added = false;
    bool lowWarned = false;
    int missStreak = 0;      // consecutive polls the device was missing from
    std::wstring iconSig;    // what the current icon shows, to avoid needless redraws
    HICON icon = nullptr;
    // Readings since the last gap or direction change, for the time remaining.
    bool trendCharging = false;
    int trendLevel = -1;           // furthest level in the trend's direction
    ULONGLONG trendChangedAt = 0;  // when trendLevel was reached, 0 until the level first changes
    ULONGLONG trendReadAt = 0;     // last reading
};
std::map<std::wstring, TrayEntry> g_entries;
bool g_placeholder = false;
HICON g_placeholderIcon = nullptr;

// ---- helpers ----------------------------------------------------------------------------------

UINT StableId(const std::wstring& key) {
    UINT h = 2166136261u;
    for (wchar_t c : key) { h ^= c; h *= 16777619u; }
    return (h & 0x7FFFFFFF) | 0x100;
}

bool ReadLightTaskbar() {
    DWORD v = 0, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS)
        return v != 0;
    return false;
}

// Matches the popup menu to the taskbar's light or dark mode (undocumented uxtheme exports).
void ApplyMenuTheme() {
    static HMODULE uxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!uxtheme) return;
    // Ordinals: 135 SetPreferredAppMode, 136 FlushMenuThemes.
    static auto setPreferredAppMode = (int(WINAPI*)(int))GetProcAddress(uxtheme, MAKEINTRESOURCEA(135));
    static auto flushMenuThemes = (void(WINAPI*)())GetProcAddress(uxtheme, MAKEINTRESOURCEA(136));
    if (!setPreferredAppMode || !flushMenuThemes) return;
    setPreferredAppMode(g_lightTaskbar ? 3 : 2);  // ForceLight : ForceDark
    flushMenuThemes();
}

// Mod storage is shared by all users of a regular Windhawk install, so value names include the user's SID.
std::wstring UserValueName(const wchar_t* name) {
    static const std::wstring suffix = [] {
        std::wstring result;
        HANDLE token;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
            BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
            DWORD size = 0;
            LPWSTR sid = nullptr;
            if (GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size) &&
                ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer)->User.Sid, &sid)) {
                result = L"_";
                result += sid;
                LocalFree(sid);
            }
            CloseHandle(token);
        }
        return result;
    }();
    return name + suffix;
}

// Device keys the user chose to hide, stored in Windhawk mod storage.
std::set<std::wstring> g_hidden;

void LoadHidden() {
    g_hidden.clear();
    std::vector<wchar_t> data(65536, 0);
    Wh_GetStringValue(UserValueName(L"HiddenDevices").c_str(), data.data(), data.size());
    std::wstring text(data.data());
    for (size_t start = 0; start < text.size();) {
        // Accept the old newline format and the spaces written by portable 1.7.3.
        // Keys contain fixed prefixes, hex IDs, numbers and GUIDs, never these separators.
        size_t end = text.find_first_of(L"| \r\n", start);
        if (end != start) g_hidden.insert(text.substr(start, end == std::wstring::npos ? end : end-start));
        if (end == std::wstring::npos) break;
        start = end+1;
    }
}

void SaveHidden() {
    std::wstring text;
    // A single-line separator also works with Windhawk's portable INI storage.
    for (const auto& key : g_hidden) {
        if (!text.empty()) text += L'|';
        text += key;
    }
    Wh_SetStringValue(UserValueName(L"HiddenDevices").c_str(), text.c_str());
}

bool IsHidden(const std::wstring& key) { return g_hidden.count(key) != 0; }

bool IsEntryHidden(const TrayEntry& e) {
    return IsHidden(e.st.key) || (g_hideLastKnown && (e.st.asleep || (e.st.percent < 0 && e.lastPct >= 0)));
}

bool LoadWidgetMode() { return ModConfig::taskbar.load(); }

bool LoadHideLastKnown() { return ModConfig::hideSleeping.load(); }

// ---- time remaining ---------------------------------------------------------------------------
// The rate is measured from one level change to the next, so the partial step before the first change
// doesn't count, and a gap without readings ends the measurement. The measured time and level change are
// summed per device and direction, and kept in mod storage.

constexpr ULONGLONG kTrendGapMs = 30 * 60 * 1000;
constexpr int kTrendBounce = 2;     // a level moving back further ends the trend, e.g. after charging
constexpr double kRateWindow = 20;  // percent; older measurements fade out beyond it
constexpr int kRateExpiryDays = 90;

struct Rate { double seconds = 0, percent = 0; };
struct DeviceRates { Rate discharge, charge; int updatedDay = 0; };  // days since 1970
std::map<std::wstring, DeviceRates> g_rates;

int UnixDay() { return (int)(std::time(nullptr) / (24 * 3600)); }

// "key dischargeSeconds dischargePercent chargeSeconds chargePercent updatedDay", separated by '|'.
void LoadRates() {
    g_rates.clear();
    std::vector<wchar_t> data(65536, 0);
    Wh_GetStringValue(UserValueName(L"BatteryRates").c_str(), data.data(), data.size());
    std::wstring text(data.data());
    for (size_t start = 0; start < text.size();) {
        size_t end = std::min(text.find(L'|', start), text.size());
        std::wstring entry = text.substr(start, end - start);
        start = end + 1;
        size_t space = entry.find(L' ');
        DeviceRates r;
        if (space != std::wstring::npos &&
            swscanf(entry.c_str() + space, L"%lf %lf %lf %lf %d", &r.discharge.seconds, &r.discharge.percent,
                    &r.charge.seconds, &r.charge.percent, &r.updatedDay) == 5)
            g_rates[entry.substr(0, space)] = r;
    }
}

void SaveRates() {
    int today = UnixDay();
    std::wstring text;
    for (const auto& [key, r] : g_rates) {
        if (today - r.updatedDay > kRateExpiryDays) continue;
        wchar_t numbers[128];
        swprintf(numbers, ARRAYSIZE(numbers), L" %.0f %.3f %.0f %.3f %d", r.discharge.seconds, r.discharge.percent,
                 r.charge.seconds, r.charge.percent, r.updatedDay);
        if (!text.empty()) text += L'|';
        text += key + numbers;
    }
    Wh_SetStringValue(UserValueName(L"BatteryRates").c_str(), text.c_str());
}

bool IsTrendReading(const DeviceStatus& s) {
    return s.connected && !s.asleep && s.percent >= 0 && s.levelText.empty();
}

// Adds the entry's current reading to its trend. Returns true when that measured a rate.
bool TrackLevel(TrayEntry& e, ULONGLONG now) {
    const auto& s = e.st;
    if (!ModConfig::timeRemaining || !IsTrendReading(s)) return false;
    int moved = (s.percent - e.trendLevel) * (s.charging ? 1 : -1);
    bool measured = false;
    if (e.trendLevel < 0 || e.trendCharging != s.charging || now - e.trendReadAt > kTrendGapMs ||
        moved < -kTrendBounce) {
        e.trendCharging = s.charging;
        e.trendLevel = s.percent;
        e.trendChangedAt = 0;
    } else if (moved > 0) {
        if (e.trendChangedAt) {
            auto& rates = g_rates[s.key];
            Rate& r = s.charging ? rates.charge : rates.discharge;
            r.seconds += (now - e.trendChangedAt) / 1000.0;
            r.percent += moved;
            if (r.percent > kRateWindow) {
                r.seconds *= kRateWindow / r.percent;
                r.percent = kRateWindow;
            }
            rates.updatedDay = UnixDay();
            measured = true;
        }
        e.trendLevel = s.percent;
        e.trendChangedAt = now;
    }
    e.trendReadAt = now;
    return measured;
}

// Minutes until the battery is empty, or full while charging; -1 without an estimate.
int MinutesRemaining(const TrayEntry& e) {
    const auto& s = e.st;
    if (!ModConfig::timeRemaining || !IsTrendReading(s)) return -1;
    auto it = g_rates.find(s.key);
    if (it == g_rates.end()) return -1;
    const Rate& r = s.charging ? it->second.charge : it->second.discharge;
    int left = s.charging ? 100 - s.percent : s.percent;
    if (r.seconds < 10 * 60 || r.percent < 1 || left <= 0) return -1;
    double step = r.seconds / r.percent;
    // Part of the current step has passed since the level was reached.
    double passed = e.trendChangedAt ? std::min((GetTickCount64() - e.trendChangedAt) / 1000.0, step) : 0;
    double minutes = (left * step - passed) / 60;
    return minutes <= 99 * 60 ? (int)minutes : -1;
}

// "40 min", "2 h 15 min" or "14 h", in coarser steps for longer times.
std::wstring FormatDuration(int minutes) {
    int step = minutes < 60 ? 5 : minutes < 600 ? 15 : 60;
    minutes = std::max(5, (minutes + step / 2) / step * step);
    int h = minutes / 60, m = minutes % 60;
    std::wstring text = h ? std::to_wstring(h) + L" h" : L"";
    if (m) text += (h ? L" " : L"") + std::to_wstring(m) + L" min";
    return text;
}

// ---- icon rendering ---------------------------------------------------------------------------
// Draws the percentage as large digits with a small level bar underneath. GDI text is rendered
// white-on-black into a scratch bitmap and its brightness is used as the alpha channel, which
// gives smooth edges on the transparent icon.

struct Rgb { BYTE r, g, b; };

HICON RenderIcon(const std::wstring& text, int barPct, Rgb textColor, Rgb barColor, bool dim) {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    UINT dpi = taskbar ? GetDpiForWindow(taskbar) : 0;
    const int S = GetSystemMetricsForDpi(SM_CXSMICON, dpi ? dpi : GetDpiForSystem());
    const int barH = std::max(2, S / 8);
    const int textH = S - barH - 1;

    HDC dc = CreateCompatibleDC(nullptr);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    // scratch bitmap for the glyphs
    const int W = S * 3, H = S * 2;
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;
    void* sbits = nullptr;
    HBITMAP scratch = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &sbits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(dc, scratch);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    auto* sp = static_cast<DWORD*>(sbits);

    int bx0 = 0, by0 = 0, bx1 = -1, by1 = -1;
    for (int fh = textH * 2; fh >= 6; fh--) {
        HFONT f = CreateFontW(-fh, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                              ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        HGDIOBJ oldF = SelectObject(dc, f);
        SetTextCharacterExtra(dc, text.size() >= 3 ? -1 : 0);
        memset(sbits, 0, (size_t)W * H * 4);
        TextOutW(dc, 2, 0, text.c_str(), (int)text.size());
        GdiFlush();
        SelectObject(dc, oldF);
        DeleteObject(f);
        bx0 = W; by0 = H; bx1 = -1; by1 = -1;
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                if (sp[y * W + x] & 0xFF) { bx0 = std::min(bx0, x); bx1 = std::max(bx1, x); by0 = std::min(by0, y); by1 = std::max(by1, y); }
        if (bx1 < 0) break;
        if (bx1 - bx0 + 1 <= S && by1 - by0 + 1 <= textH) break;
    }

    // final icon bitmap
    bi.bmiHeader.biWidth = S;
    bi.bmiHeader.biHeight = -S;
    void* ibits = nullptr;
    HBITMAP color = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &ibits, nullptr, 0);
    auto* ip = static_cast<DWORD*>(ibits);
    memset(ip, 0, (size_t)S * S * 4);
    const int alphaScale = dim ? 140 : 255;
    auto put = [&](int x, int y, Rgb c, int a) {
        if (x < 0 || y < 0 || x >= S || y >= S || a <= 0) return;
        a = a * alphaScale / 255;
        ip[y * S + x] = ((DWORD)a << 24) | ((DWORD)c.r << 16) | ((DWORD)c.g << 8) | c.b;  // straight alpha
    };
    if (bx1 >= 0) {
        int gw = bx1 - bx0 + 1, gh = by1 - by0 + 1;
        int ox = (S - gw) / 2, oy = (textH - gh) / 2;
        for (int y = 0; y < gh; y++)
            for (int x = 0; x < gw; x++)
                put(ox + x, oy + y, textColor, sp[(by0 + y) * W + (bx0 + x)] & 0xFF);
    }
    // level bar: faint track + filled part
    int fill = barPct < 0 ? 0 : std::max(barPct > 0 ? 1 : 0, (barPct * S + 50) / 100);
    for (int y = S - barH; y < S; y++)
        for (int x = 0; x < S; x++) {
            if (x < fill) put(x, y, barColor, 255);
            else put(x, y, g_lightTaskbar ? Rgb{ 0, 0, 0 } : Rgb{ 255, 255, 255 }, 70);
        }

    SelectObject(dc, oldBmp);
    DeleteObject(scratch);
    DeleteDC(dc);

    HBITMAP mask = CreateBitmap(S, S, 1, 1, nullptr);
    {
        HDC mdc = CreateCompatibleDC(nullptr);
        HGDIOBJ o = SelectObject(mdc, mask);
        PatBlt(mdc, 0, 0, S, S, BLACKNESS);
        SelectObject(mdc, o);
        DeleteDC(mdc);
    }
    ICONINFO ii{ TRUE, 0, 0, mask, color };
    HICON icon = CreateIconIndirect(&ii);
    DeleteObject(mask);
    DeleteObject(color);
    return icon;
}

Rgb Foreground() { return g_lightTaskbar ? Rgb{ 0, 0, 0 } : Rgb{ 255, 255, 255 }; }

HICON IconFor(int pct, bool charging, bool dim) {
    Rgb fg = Foreground();
    Rgb bar = charging        ? Rgb{ 0, 170, 255 }
            : pct <= ModConfig::warning.load() ? Rgb{ 232, 32, 48 }
            : pct <= 30       ? Rgb{ 255, 150, 0 }
                              : Rgb{ 30, 190, 90 };
    Rgb text = (!charging && pct >= 0 && pct <= ModConfig::warning.load()) ? Rgb{ 240, 50, 60 } : fg;
    std::wstring t = pct < 0 ? L"?" : std::to_wstring(pct);
    return RenderIcon(t, pct, text, bar, dim);
}

// ---- tray management --------------------------------------------------------------------------

void CopyTip(wchar_t* dst, size_t cap, const std::wstring& s) {
    wcsncpy(dst, s.c_str(), cap - 1);
    dst[cap - 1] = 0;
}

std::wstring StatusText(const TrayEntry& e, bool details = true) {
    const auto& s = e.st;
    if (!s.connected) return L"Off / disconnected";
    std::wstring t;
    if (!s.levelText.empty() && s.percent >= 0) t = s.levelText;
    else if (s.percent >= 0) t = std::to_wstring(s.percent) + L"%";
    else if (e.lastPct >= 0) t = std::to_wstring(e.lastPct) + L"% (last known)";
    else t = L"Unknown";
    if (s.charging) t += L", charging";
    if (s.asleep) t += L", asleep";
    if (int minutes = MinutesRemaining(e); minutes >= 0)
        t += s.charging ? L", full in about " + FormatDuration(minutes) : L", about " + FormatDuration(minutes) + L" left";
    if (details && !s.detailText.empty()) t += L"\n" + s.detailText;
    return t;
}

void TrayCall(DWORD msg, UINT uid, HICON icon, const std::wstring& tip, const wchar_t* infoTitle = nullptr,
              const std::wstring& info = L"") {
    NOTIFYICONDATAW nid{ sizeof(nid) };
    nid.hWnd = g_hwnd;
    nid.uID = uid;
    nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    nid.uCallbackMessage = WM_TRAY;
    nid.hIcon = icon;
    CopyTip(nid.szTip, ARRAYSIZE(nid.szTip), tip);
    if (infoTitle) {
        nid.uFlags |= NIF_INFO;
        CopyTip(nid.szInfoTitle, ARRAYSIZE(nid.szInfoTitle), infoTitle);
        CopyTip(nid.szInfo, ARRAYSIZE(nid.szInfo), info);
        nid.dwInfoFlags = NIIF_WARNING;
    }
    Shell_NotifyIconW(msg, &nid);
    if (msg == NIM_ADD) {
        nid.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &nid);
    }
}

void TrayDelete(UINT uid) {
    NOTIFYICONDATAW nid{ sizeof(nid) };
    nid.hWnd = g_hwnd;
    nid.uID = uid;
    Shell_NotifyIconW(NIM_DELETE, &nid);
}

void UpdatePlaceholder() {
    if (g_useWidget) {
        if (g_placeholder) { TrayDelete(PLACEHOLDER_ID); g_placeholder = false; }
        return;
    }
    bool any = false;
    for (auto& [k, e] : g_entries) any |= e.added;
    if (!any && !g_placeholder) {
        if (!g_placeholderIcon) g_placeholderIcon = RenderIcon(L"-", -1, Foreground(), Foreground(), true);
        TrayCall(NIM_ADD, PLACEHOLDER_ID, g_placeholderIcon, L"Taskbar Wireless Battery Widget\nNo readable battery devices found");
        g_placeholder = true;
    } else if (any && g_placeholder) {
        TrayDelete(PLACEHOLDER_ID);
        g_placeholder = false;
    }
}

void ApplyEntry(TrayEntry& e) {
    const auto& s = e.st;
    bool visible = s.connected && !g_useWidget && !IsEntryHidden(e);
    if (!visible) {
        if (e.added) { TrayDelete(e.uid); e.added = false; }
        return;
    }
    int shown = s.percent >= 0 ? s.percent : e.lastPct;
    bool dim = s.percent < 0;
    std::wstring sig = std::to_wstring(shown) + (s.charging ? L"c" : L"") + (dim ? L"d" : L"") + (g_lightTaskbar ? L"l" : L"k");
    if (sig != e.iconSig || !e.icon) {
        if (e.icon) DestroyIcon(e.icon);
        e.icon = IconFor(shown, s.charging, dim);
        e.iconSig = sig;
    }
    std::wstring tip = s.name + L"\n" + StatusText(e);

    const wchar_t* infoTitle = nullptr;
    std::wstring info;
    if (s.charging || shown > ModConfig::warning.load() + 10) e.lowWarned = false;
    if (!s.charging && s.percent >= 0 && s.percent <= ModConfig::warning.load() && !e.lowWarned) {
        e.lowWarned = true;
        infoTitle = L"Low battery";
        info = s.name + L" battery remaining: " +
            (s.levelText.empty() ? std::to_wstring(s.percent) + L"%" : s.levelText);
    }
    TrayCall(e.added ? NIM_MODIFY : NIM_ADD, e.uid, e.icon, tip, infoTitle, info);
    e.added = true;
}

int KindOrder(DeviceKind k) {  // headset first, then mouse, ... (matches the left-to-right layout)
    switch (k) {
        case DeviceKind::Headset:  return 0;
        case DeviceKind::Mouse:    return 1;
        case DeviceKind::Keyboard: return 2;
        case DeviceKind::Gamepad:  return 3;
        case DeviceKind::Microphone: return 4;
        case DeviceKind::Phone:    return 5;
        default:                   return 6;
    }
}

void UpdateWidget() {
    if (!g_receiver) return;
    using namespace WidgetIpc;
    auto payload = std::make_unique<Payload>();
    payload->visible = g_useWidget;
    payload->fontSize = ModConfig::fontSize.load();
    payload->gap = ModConfig::gap.load();
    if (g_useWidget) {
        std::vector<const TrayEntry*> list;
        for (auto& [k, e] : g_entries)
            if (e.st.connected && !IsEntryHidden(e)) list.push_back(&e);
        std::sort(list.begin(), list.end(), [](const TrayEntry* a, const TrayEntry* b) {
            int ka = KindOrder(a->st.kind), kb = KindOrder(b->st.kind);
            return ka != kb ? ka < kb : a->st.name < b->st.name;
        });
        for (auto* e : list) {
            if (payload->count == ARRAYSIZE(payload->items)) break;
            Item& it = payload->items[payload->count++];
            it.kind = (INT32)e->st.kind;
            it.percent = e->st.percent >= 0 ? e->st.percent : e->lastPct;
            if (e->st.percent >= 0) CopyTip(it.text, ARRAYSIZE(it.text), e->st.levelText);
            bool low = !e->st.charging && it.percent >= 0 && it.percent <= ModConfig::warning.load();
            it.flags = (e->st.charging ? kCharging : 0) | (e->st.percent < 0 ? kDim : 0) | (low ? kLow : 0) |
                       (e->st.via == L"Bluetooth" ? kBluetooth : 0);
            CopyTip(it.name, ARRAYSIZE(it.name), e->st.name);
            CopyTip(it.status, ARRAYSIZE(it.status), StatusText(*e, false));
            CopyTip(it.details, ARRAYSIZE(it.details), e->st.detailText);
            CopyTip(it.via, ARRAYSIZE(it.via), e->st.via);
        }
    }
    COPYDATASTRUCT cds{ kCopyDataId, (DWORD)(offsetof(Payload, items) + payload->count * sizeof(Item)), payload.get() };
    // A receiver that is busy, e.g. while Explorer starts, gets the content again when the timer reconciles.
    if (!SendMessageTimeoutW(g_receiver, WM_COPYDATA, (WPARAM)g_hwnd, (LPARAM)&cds, SMTO_ABORTIFHUNG, 1000, nullptr)) {
        g_receiver = nullptr;
        SetTimer(g_hwnd, TIMER_FALLBACK, (UINT)WIDGET_GRACE_MS, nullptr);
    }
}

// Names that several devices share, e.g. "Wireless device" or "Logitech wireless device".
bool IsGenericName(const std::wstring& name) {
    std::wstring n = name;
    for (auto& ch : n) ch = towlower(ch);
    return n.empty() || n.find(L"wireless device") != std::wstring::npos;
}

// Last percentage read while NOT charging, per device name (the name, not the key: a device moved
// from its receiver to a cable gets a new key). Some devices restart their charge estimate when a
// cable goes in (a Logitech G502 X reports ~50% at first and only reaches its real 70-something
// after a while), but a battery does not drop while charging, so until the reading catches up the
// last value from before charging is shown. Coarse and estimated levels (levelText) are left alone.
struct IdleReading { int pct; ULONGLONG at; };
std::map<std::wstring, IdleReading> g_idlePct;
constexpr ULONGLONG kIdlePctMaxAgeMs = 12ull * 60 * 60 * 1000;

void SmoothCharging(DeviceStatus& s) {
    if (s.percent < 0 || !s.levelText.empty() || IsGenericName(s.name)) return;
    ULONGLONG now = GetTickCount64();
    if (!s.charging) {
        g_idlePct[s.name] = { s.percent, now };
        return;
    }
    auto it = g_idlePct.find(s.name);
    if (it == g_idlePct.end() || now - it->second.at > kIdlePctMaxAgeMs) return;
    if (s.percent < it->second.pct) {
        s.percent = it->second.pct;
    } else {
        g_idlePct.erase(it);  // caught up: the device's own reading is trusted again
    }
}

void OnResults(std::vector<DeviceStatus>& results) {
    for (auto& s : results) SmoothCharging(s);
    std::map<std::wstring, bool> seen;
    bool measured = false;
    for (auto& s : results) {
        auto& e = g_entries[s.key];
        if (!e.uid) e.uid = StableId(s.key);
        e.st = s;
        if (s.percent >= 0) e.lastPct = s.percent;
        e.lastSeen = GetTickCount64();
        e.missStreak = 0;
        measured |= TrackLevel(e, e.lastSeen);
        seen[s.key] = true;
        ApplyEntry(e);
    }
    // Devices answering right now, by name: a device plugged in by cable (or on Bluetooth) also
    // has an entry from its receiver, which stops answering then. Generic names are not matched.
    std::set<std::wstring> liveNames;
    for (auto& s : results)
        if (s.connected && !s.asleep && s.percent >= 0 && !IsGenericName(s.name)) liveNames.insert(s.name);
    for (auto it = g_entries.begin(); it != g_entries.end();) {
        auto& e = it->second;
        // Some receivers drop sleeping devices from the link; keep showing the last value for a while
        // (at least two poll intervals), unless the same device is answering another way (then that one
        // is the current value).
        bool inGrace = !seen.count(it->first) && e.st.graceSec > 0 && e.st.connected &&
                       GetTickCount64() - e.lastSeen <
                           std::max<ULONGLONG>((ULONGLONG)e.st.graceSec * 1000, 2ULL * (ULONGLONG)ModConfig::pollMs.load()) &&
                       !liveNames.count(e.st.name);
        if (inGrace) {
            // One missed answer is usually a receiver busy with input reports, not a sleeping device:
            // keep the value solid and only dim it from the second missed poll on.
            if (++e.missStreak >= 2) {
                e.st.percent = -1;
                e.st.asleep = true;
            }
            ApplyEntry(e);
        }
        if (!seen.count(it->first) && !inGrace) {
            if (it->second.added) TrayDelete(it->second.uid);
            if (it->second.icon) DestroyIcon(it->second.icon);
            it = g_entries.erase(it);
        } else {
            ++it;
        }
    }
    if (measured) SaveRates();
    UpdatePlaceholder();
    UpdateWidget();
}

// Makes the actual display match the chosen mode; falls back to tray icons while Explorer has no
// taskbar widget attached (Windows 10, Explorer not ready yet). Explorer can take a while to attach
// it, also after it restarts, so the tray icons only appear when the receiver is still missing after
// a grace period. Called at the start, when Explorer creates a receiver or restarts, and by the
// fallback timer.
void Reconcile() {
    HWND receiver = FindWindowExW(HWND_MESSAGE, nullptr, WidgetIpc::kReceiverClass, nullptr);
    ULONGLONG now = GetTickCount64();
    if (receiver) g_receiverMissingSince = 0;
    else if (!g_receiverMissingSince) g_receiverMissingSince = now;
    ULONGLONG missing = receiver ? 0 : now - g_receiverMissingSince;
    bool use = g_wantWidget && missing < WIDGET_GRACE_MS;
    if (use && !receiver) SetTimer(g_hwnd, TIMER_FALLBACK, (UINT)(WIDGET_GRACE_MS - missing), nullptr);
    else KillTimer(g_hwnd, TIMER_FALLBACK);
    bool changed = use != g_useWidget;
    g_useWidget = use;
    if (changed) {
        for (auto& [k, e] : g_entries) ApplyEntry(e);
        UpdatePlaceholder();
    }
    if (changed || receiver != g_receiver) {
        g_receiver = receiver;
        UpdateWidget();
    }
}

void ReAddAll() {
    g_placeholder = false;
    for (auto& [k, e] : g_entries) { e.added = false; ApplyEntry(e); }
    UpdatePlaceholder();
}

void RedrawAll() {
    if (g_placeholderIcon) {
        DestroyIcon(g_placeholderIcon);
        g_placeholderIcon = nullptr;
        if (g_placeholder) { TrayDelete(PLACEHOLDER_ID); g_placeholder = false; }
    }
    for (auto& [k, e] : g_entries) { e.iconSig.clear(); ApplyEntry(e); }
    UpdatePlaceholder();
}

void ShowMenu() {
    HMENU m = CreatePopupMenu();
    std::vector<std::wstring> keys;  // menu id ID_DEVICE_FIRST + i -> device key
    if (g_entries.empty()) AppendMenuW(m, MF_STRING | MF_GRAYED, 0, L"No readable battery devices found");
    else AppendMenuW(m, MF_STRING | MF_GRAYED, 0, L"Click a device to show or hide it");
    for (auto& [k, e] : g_entries) {
        std::wstring line = e.st.name + L":  " + StatusText(e, false) + L"   [" + e.st.via + L"]";
        AppendMenuW(m, MF_STRING | (IsHidden(k) ? 0 : MF_CHECKED), ID_DEVICE_FIRST + (UINT)keys.size(), line.c_str());
        keys.push_back(k);
    }
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, ID_REFRESH, L"Refresh now");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING | MF_GRAYED, 0, L"Configure display and enable/disable in Windhawk");
    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(g_hwnd);
    UINT cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON, pt.x, pt.y, 0, g_hwnd, nullptr);
    PostMessageW(g_hwnd, WM_NULL, 0, 0);
    DestroyMenu(m);
    switch (cmd) {
        case ID_REFRESH: SetEvent(g_refreshEvt); break;
        default:
            if (cmd >= ID_DEVICE_FIRST && cmd < ID_DEVICE_FIRST + keys.size()) {
                const std::wstring& key = keys[cmd - ID_DEVICE_FIRST];
                if (!g_hidden.erase(key)) g_hidden.insert(key);
                SaveHidden();
                auto it = g_entries.find(key);
                if (it != g_entries.end()) ApplyEntry(it->second);
                UpdatePlaceholder();
                UpdateWidget();
            }
    }
}

// ---- worker thread ----------------------------------------------------------------------------

DWORD WINAPI Worker(LPVOID) {
    // For the WinRT drivers (AirPods, Xbox controllers).
    HRESULT ro = RoInitialize(RO_INIT_MULTITHREADED);
    auto devices = PollAllDevices(g_stopEvt);
    ULONGLONG nextPoll = GetTickCount64() + (DWORD)ModConfig::pollMs.load();
    for (;;) {
        auto* v = new std::vector<DeviceStatus>(devices);
        if (!PostMessageW(g_hwnd, WM_RESULTS, 0, (LPARAM)v)) delete v;
        HANDLE hs[3] = { g_stopEvt, g_refreshEvt, g_airpodsEvt };
        const auto now = GetTickCount64();
        DWORD reason = WaitForMultipleObjects(3, hs, FALSE, now < nextPoll ? (DWORD)(nextPoll - now) : 0);
        if (reason == WAIT_OBJECT_0 || reason == WAIT_FAILED) {
            StopAirPods();
            StopSonyPulse3d();
            // The cached WinRT factories are left to process exit: winrt::clear_factory_cache() crashes when
            // built without -mcx16 (https://github.com/llvm/llvm-project/pull/181356).
            if (SUCCEEDED(ro)) RoUninitialize();
            return 0;
        }
        if (reason == WAIT_OBJECT_0 + 2) {
            RefreshAirPods(devices); // BLE reception must not increase polling of other vendors
        } else {
            devices = PollAllDevices(g_stopEvt);
            nextPoll = GetTickCount64() + (DWORD)ModConfig::pollMs.load();
        }
    }
}

void RefreshSoon(UINT ms) { SetTimer(g_hwnd, TIMER_DEBOUNCE, ms, nullptr); }

LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == g_taskbarCreatedMsg && msg != 0) {  // Explorer restarted
        ReAddAll();
        Reconcile();
        return 0;
    }
    switch (msg) {
        case WM_APP + 80:
            g_hideLastKnown = ModConfig::hideSleeping.load();
            g_wantWidget = ModConfig::taskbar.load();
            RedrawAll(); Reconcile(); UpdateWidget();
            SetEvent(g_refreshEvt);
            return 0;
        case WM_RESULTS: {
            auto* v = reinterpret_cast<std::vector<DeviceStatus>*>(lp);
            OnResults(*v);
            delete v;
            return 0;
        }
        case WM_TRAY:
            switch (LOWORD(lp)) {
                case WM_CONTEXTMENU:
                case NIN_SELECT:
                case NIN_KEYSELECT: ShowMenu(); break;
            }
            return 0;
        case WM_WIDGET_MENU:
            ShowMenu();
            return 0;
        case WidgetIpc::kResendMessage:
            g_receiver = nullptr;
            Reconcile();
            return 0;
        case WM_ENDSESSION:  // sign-out / shutdown / installer restart manager
            if (wp) DestroyWindow(h);
            return 0;
        case WM_DEVICECHANGE:
            if (wp == DBT_DEVICEARRIVAL || wp == DBT_DEVICEREMOVECOMPLETE) RefreshSoon(2500);
            return TRUE;
        case WM_POWERBROADCAST:
            if (wp == PBT_APMRESUMEAUTOMATIC) RefreshSoon(5000);
            return TRUE;
        case WM_TIMER:
            if (wp == TIMER_DEBOUNCE) { KillTimer(h, TIMER_DEBOUNCE); SetEvent(g_refreshEvt); }
            if (wp == TIMER_FALLBACK) { KillTimer(h, TIMER_FALLBACK); Reconcile(); }
            return 0;
        case WM_SETTINGCHANGE:
            if (lp && !lstrcmpW((LPCWSTR)lp, L"ImmersiveColorSet")) {
                bool light = ReadLightTaskbar();
                if (light != g_lightTaskbar) { g_lightTaskbar = light; ApplyMenuTheme(); RedrawAll(); }
            }
            return 0;
        case WM_DESTROY:
            KillTimer(h, TIMER_FALLBACK);
            g_useWidget = false;
            UpdateWidget();
            SetEvent(g_stopEvt);
            // A driver can be stuck in a synchronous HID call; the tool process exits right after uninit.
            if (g_worker) WaitForSingleObject(g_worker, 5000);
            for (auto& [k, e] : g_entries) {
                if (e.added) TrayDelete(e.uid);
                if (e.icon) DestroyIcon(e.icon);
            }
            if (g_placeholder) TrayDelete(PLACEHOLDER_ID);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

}  // namespace

int Run(HINSTANCE inst) {
    // Held so that the standalone apps and the mod never query the devices at the same time.
    std::vector<HANDLE> mutexes;
    auto closeMutexes = [&] {
        for (HANDLE m : mutexes) { ReleaseMutex(m); CloseHandle(m); }
    };
    for (const wchar_t* name : ModHost::kStandaloneMutexes) {
        HANDLE m = CreateMutexW(nullptr, TRUE, name);
        if (!m) { closeMutexes(); return 1; }
        mutexes.push_back(m);
        if (GetLastError() == ERROR_ALREADY_EXISTS) { closeMutexes(); return 0; }
    }

    g_lightTaskbar = ReadLightTaskbar();
    ApplyMenuTheme();
    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSEXW wc{ sizeof(wc) };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.lpszClassName = WidgetIpc::kToolWindowClass;
    RegisterClassExW(&wc);
    // A hidden top-level window (not message-only) so it receives the TaskbarCreated broadcast.
    g_hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, wc.lpszClassName, kAppName, WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, inst, nullptr);
    if (!g_hwnd) { closeMutexes(); return 1; }
    // Explorer posts these, also when Windhawk runs elevated.
    for (UINT msg : { WM_WIDGET_MENU, WidgetIpc::kResendMessage, g_taskbarCreatedMsg })
        if (msg) ChangeWindowMessageFilterEx(g_hwnd, msg, MSGFLT_ALLOW, nullptr);
    ModHost::window = g_hwnd;
    if (ModHost::stopRequested) PostMessageW(g_hwnd, WM_CLOSE, 0, 0);

    DEV_BROADCAST_DEVICEINTERFACE_W filter{ sizeof(filter) };
    filter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
    filter.dbcc_classguid = GUID_DEVINTERFACE_HID;
    HDEVNOTIFY notify = RegisterDeviceNotificationW(g_hwnd, &filter, DEVICE_NOTIFY_WINDOW_HANDLE);

    g_refreshEvt = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_stopEvt = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_airpodsEvt = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    SetAirPodsRefreshEvent(g_airpodsEvt);
    g_wantWidget = LoadWidgetMode();
    g_hideLastKnown = LoadHideLastKnown();
    LoadHidden();
    LoadRates();
    Reconcile();
    UpdatePlaceholder();  // something to click on until the first poll finishes
    g_worker = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);

    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    // drain results posted after shutdown started
    while (PeekMessageW(&m, nullptr, WM_RESULTS, WM_RESULTS, PM_REMOVE)) delete reinterpret_cast<std::vector<DeviceStatus>*>(m.lParam);
    if (notify) UnregisterDeviceNotification(notify);
    closeMutexes();
    // A worker still stuck in a driver call keeps using the events until the process exits.
    if (!g_worker || WaitForSingleObject(g_worker, 0) == WAIT_OBJECT_0) {
        CloseHandle(g_refreshEvt);
        CloseHandle(g_stopEvt);
        CloseHandle(g_airpodsEvt);
    }
    if (g_worker) CloseHandle(g_worker);
    return 0;
}

}

// The UI and device polling are kept on owned threads. Windhawk only controls lifetime/settings.
namespace ModHost {
HANDLE uiThread = nullptr;
DWORD uiThreadId = 0;
std::atomic<bool> stopRequested{false};
std::atomic<HWND> window{nullptr};
HMODULE module = nullptr;

DWORD WINAPI Run(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    int result = wb_app::Run(module);
    window = nullptr;
    UnregisterClassW(WidgetIpc::kToolWindowClass, module);
    Wh_Log(L"Battery UI thread exited, result=%d", result);
    return 0;
}
}

BOOL WhTool_ModInit() {
    for (PCWSTR name : ModHost::kStandaloneMutexes) {
        HANDLE existing = OpenMutexW(SYNCHRONIZE, FALSE, name);
        if (existing) {
            CloseHandle(existing);
            Wh_Log(L"Exit the standalone BatteryHub or Wireless Battery app before enabling this mod.");
            return FALSE;
        }
    }
    ModConfig::Load();
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&ModHost::Run), &ModHost::module)) return FALSE;
    ModHost::stopRequested = false;
    ModHost::uiThread = CreateThread(nullptr, 0, ModHost::Run, nullptr, 0, &ModHost::uiThreadId);
    if (!ModHost::uiThread) return FALSE;
    Wh_Log(L"Taskbar Wireless Battery Widget started, host PID=%lu", GetCurrentProcessId());
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    ModConfig::Load();
    if (HWND window = ModHost::window.load()) PostMessageW(window, WM_APP + 80, 0, 0);
}

void WhTool_ModUninit() {
    if (ModHost::uiThread) {
        ModHost::stopRequested = true;
        if (HWND window = ModHost::window.load()) PostMessageW(window, WM_CLOSE, 0, 0);
        // The UI thread waits up to 5 seconds for the worker; the process exits right after uninit.
        WaitForSingleObject(ModHost::uiThread, 10000);
        CloseHandle(ModHost::uiThread); ModHost::uiThread = nullptr;
    }
}

// ---- Explorer: the taskbar widget ------------------------------------------------------------------
// On the primary Windows 11 taskbar, the widget is a button added at the start of the notification area
// (SystemTrayFrameGrid), at its left or, on a vertical taskbar, at its top, so that the tray and the task
// buttons make room for it.
// The XAML is only accessed on the taskbar's thread: in messages to the subclassed taskbar window, and
// in the receiver window, which is created on that thread. The taskbar's XAML root is found as in
// "Multirow taskbar for Windows 11" by m417z.
namespace wb_taskbar {
namespace {

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using winrt::Windows::Foundation::Point;
using winrt::Windows::Foundation::Rect;
using winrt::Windows::UI::Color;
using winrt::Windows::UI::Xaml::Media::SolidColorBrush;
using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;

void* CTaskBand_ITaskListWndSite_vftable;
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;
void* TaskbarHost_FrameHeight_Original;
using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;
size_t g_taskbarElementOffset;  // of the taskbar element in TaskbarHost

HMODULE g_module, g_taskbarDll;
UINT g_taskbarMsg;  // to the subclassed taskbar window, wParam = TaskbarCommand
enum TaskbarCommand : WPARAM { kAttach, kDetach };
std::atomic<HWND> g_taskbar;
std::atomic<bool> g_unloading;
HANDLE g_stopEvent, g_lostEvent, g_watcher;

// Taskbar thread only. Detach releases the XAML objects; they aren't destroyed at process exit, when the XAML
// core can already be gone.
struct ItemView {
    StackPanel panel{ nullptr };
    StackPanel iconRow{ nullptr };  // the icon and the bolt, above the text in the stacked layout
    FontIcon icon{ nullptr };
    TextBlock text{ nullptr };
    FontIcon bolt{ nullptr };
    ToolTip tip{ nullptr };
};
[[clang::no_destroy]] Panel g_tray{ nullptr };  // SystemTrayFrameGrid
[[clang::no_destroy]] ColumnDefinition g_column{ nullptr };
[[clang::no_destroy]] Button g_button{ nullptr };
[[clang::no_destroy]] StackPanel g_itemsPanel{ nullptr };
[[clang::no_destroy]] std::optional<std::vector<ItemView>> g_views{ std::in_place };
[[clang::no_destroy]] std::optional<std::vector<std::pair<VisualStateGroup, winrt::event_token>>> g_stateGroups;  // of g_tray
// The devices panel, created on the first click.
struct PanelView {
    Flyout flyout{ nullptr };
    StackPanel devices{ nullptr };
    Button settings{ nullptr };
    winrt::event_token settingsToken;
};
[[clang::no_destroy]] std::optional<PanelView> g_panel;
bool g_stacked;  // each device's text below its icon, on a vertical taskbar without labels
winrt::event_token g_clickToken, g_rightTappedToken, g_unloadedToken, g_themeToken;
HWND g_receiver;
HWND g_tool;  // the sender of the last payload
std::unique_ptr<WidgetIpc::Payload> g_payload;
UINT g_retryMs = 1000;
UINT_PTR RetryTimerId() { return (UINT_PTR)&g_retryMs; }  // distinct from Explorer's own timer ids
constexpr UINT_PTR kToolCheckTimer = 1;
constexpr UINT kToolCheckMs = 30000;

const wchar_t* const kIconFont = L"Segoe Fluent Icons, Segoe MDL2 Assets";
const wchar_t* const kBolt = L"\uE945";            // LightningBolt
const wchar_t* const kBatteryUnknown = L"\uE996";  // shown when there is nothing to display

const wchar_t* Glyph(DeviceKind k, bool bluetooth) {
    switch (k) {
        case DeviceKind::Headset:  return L"\uE7F6";  // Headphone
        case DeviceKind::Mouse:    return L"\uE962";  // Mouse
        case DeviceKind::Keyboard: return L"\uE765";  // KeyboardClassic
        case DeviceKind::Gamepad:  return L"\uE7FC";  // Game
        case DeviceKind::Phone:    return L"\uE8EA";  // CellPhone
        case DeviceKind::Microphone: return L"\uE720";  // Microphone
        default:                   return bluetooth ? L"\uE702" : L"\uE772";  // Bluetooth / Devices
    }
}

bool FindTaskbarElementOffset(size_t* offset) {
#if defined(_M_X64)
    // 48:83EC 28 | sub rsp,28
    // 48:83C1 48 | add rcx,48
    const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 && b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        *offset = b[7];
        return true;
    }
#elif defined(_M_ARM64)
    // 7f2303d5 pacibsp
    // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
    // fd030091 mov     fp, sp
    // 080c41f8 ldr     x8, [x0, #0x10]!
    const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD && p[2] == 0x910003FD &&
        (p[3] & 0xFFF00FE0) == 0xF8400C00) {
        *offset = (p[3] >> 12) & 0xFF;
        return true;
    }
#endif
    return false;
}

XamlRoot GetTaskbarXamlRoot(HWND taskbar) {
    HWND taskSw = (HWND)GetPropW(taskbar, L"TaskbandHWND");
    void* taskBand = taskSw ? (void*)GetWindowLongPtrW(taskSw, 0) : nullptr;
    if (!taskBand) return nullptr;
    void* site = taskBand;
    for (int i = 0; *(void**)site != CTaskBand_ITaskListWndSite_vftable; i++) {
        if (i == 20) return nullptr;
        site = (void**)site + 1;
    }
    void* host[2]{};  // std::shared_ptr<TaskbarHost>
    CTaskBand_GetTaskbarHost_Original(site, host);
    if (!host[1]) return nullptr;
    struct Release {
        void* control;
        ~Release() { std__Ref_count_base__Decref_Original(control); }
    } release{ host[1] };
    auto* unknown = host[0] ? *(::IUnknown**)((BYTE*)host[0] + g_taskbarElementOffset) : nullptr;
    FrameworkElement element{ nullptr };
    if (unknown) unknown->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
    return element ? element.XamlRoot() : nullptr;
}

FrameworkElement FindChildByName(DependencyObject parent, const wchar_t* name, int depth = 24) {
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(parent, i);
        auto element = child.try_as<FrameworkElement>();
        if (element && element.Name() == name) return element;
        if (depth > 1)
            if (auto found = FindChildByName(child, name, depth - 1)) return found;
    }
    return nullptr;
}

SolidColorBrush MakeBrush(BYTE a, BYTE r, BYTE g, BYTE b) { return SolidColorBrush(Color{ a, r, g, b }); }

SolidColorBrush LowBatteryBrush(bool light) { return light ? MakeBrush(255, 196, 30, 40) : MakeBrush(255, 255, 90, 90); }

// The default button style, with the transparent background and the subtle hover of the tray buttons.
void ApplyButtonBrushes(bool light) {
    auto resources = g_button.Resources();
    auto put = [&](const wchar_t* key, BYTE alpha) {
        resources.Insert(winrt::box_value(winrt::hstring(key)),
                         light ? MakeBrush(alpha, 0, 0, 0) : MakeBrush(alpha, 255, 255, 255));
    };
    put(L"ButtonBackground", 0);
    put(L"ButtonBackgroundPointerOver", light ? 20 : 26);
    put(L"ButtonBackgroundPressed", light ? 12 : 18);
    put(L"ButtonBorderBrush", 0);
    put(L"ButtonBorderBrushPointerOver", 0);
    put(L"ButtonBorderBrushPressed", 0);
    g_button.Background(MakeBrush(0, 0, 0, 0));
}

// The icon, the text and the bolt in a row, or the icon and the bolt above the text.
void LayoutItem(ItemView& v) {
    v.panel.Children().Clear();
    v.iconRow.Children().Clear();
    if (g_stacked) {
        UIElement row[] = { v.icon, v.bolt };
        v.iconRow.Children().ReplaceAll(row);
        UIElement item[] = { v.iconRow, v.text };
        v.panel.Children().ReplaceAll(item);
    } else {
        UIElement item[] = { v.icon, v.text, v.bolt };
        v.panel.Children().ReplaceAll(item);
    }
    v.panel.Orientation(g_stacked ? Orientation::Vertical : Orientation::Horizontal);
    v.text.Margin(g_stacked ? Thickness{ 0, 1, 0, 0 } : Thickness{ 5, 0, 0, 0 });
}

ItemView CreateItemView() {
    Media::FontFamily icons(kIconFont);
    ItemView v;
    v.panel = StackPanel();
    v.panel.Name(L"Device");
    v.panel.HorizontalAlignment(HorizontalAlignment::Center);
    v.panel.VerticalAlignment(VerticalAlignment::Center);
    v.iconRow = StackPanel();
    v.iconRow.Orientation(Orientation::Horizontal);
    v.iconRow.HorizontalAlignment(HorizontalAlignment::Center);
    v.icon = FontIcon();
    v.icon.Name(L"DeviceIcon");
    v.icon.FontFamily(icons);
    v.icon.FontSize(16);
    v.text = TextBlock();
    v.text.Name(L"LevelText");
    v.text.HorizontalAlignment(HorizontalAlignment::Center);
    v.text.VerticalAlignment(VerticalAlignment::Center);
    v.bolt = FontIcon();
    v.bolt.Name(L"ChargingIcon");
    v.bolt.FontFamily(icons);
    v.bolt.FontSize(11);
    v.bolt.Glyph(kBolt);
    v.bolt.Margin({ 2, 0, 0, 0 });
    LayoutItem(v);
    v.tip = ToolTip();
    v.tip.Placement(Primitives::PlacementMode::Top);
    ToolTipService::SetToolTip(v.panel, v.tip);
    return v;
}

std::wstring Tooltip(const WidgetIpc::Item& it) {
    std::wstring tip = std::wstring(it.name) + L": " + it.status;
    if (it.details[0]) tip += std::wstring(L"\n") + it.details;
    return tip;
}

TextBlock PanelText(const std::wstring& text, double size, double opacity) {
    TextBlock block;
    block.Text(text);
    block.FontSize(size);
    block.Opacity(opacity);
    block.TextWrapping(TextWrapping::Wrap);
    return block;
}

// A row per device: its icon, then its name, status, level, details and connection.
void FillPanel() {
    using namespace WidgetIpc;
    auto rows = g_panel->devices.Children();
    rows.Clear();
    const Payload* p = g_payload.get();
    if (!p || !p->count) {
        rows.Append(PanelText(L"No readable battery devices found", 12, 0.85));
        return;
    }
    bool light = g_button.ActualTheme() == ElementTheme::Light;
    for (UINT32 i = 0; i < p->count; i++) {
        const Item& it = p->items[i];
        Grid row;
        ColumnDefinition iconColumn;
        iconColumn.Width({ 1, GridUnitType::Auto });
        row.ColumnDefinitions().Append(iconColumn);
        row.ColumnDefinitions().Append(ColumnDefinition());
        if (it.flags & kDim) row.Opacity(0.6);
        FontIcon icon;
        icon.FontFamily(Media::FontFamily(kIconFont));
        icon.Glyph(Glyph((DeviceKind)it.kind, it.flags & kBluetooth));
        icon.FontSize(20);
        icon.VerticalAlignment(VerticalAlignment::Top);
        icon.Margin({ 0, 2, 12, 0 });
        StackPanel details;
        details.Spacing(2);
        Grid::SetColumn(details, 1);
        auto name = PanelText(it.name, 13, 1);
        name.FontWeight({ 600 });  // SemiBold
        details.Children().Append(name);
        details.Children().Append(PanelText(it.status, 12, 0.85));
        if (it.percent >= 0) {
            ProgressBar bar;
            bar.Maximum(100);
            bar.Value(it.percent);
            bar.Margin({ 0, 3, 0, 3 });
            if (it.flags & kLow) bar.Foreground(LowBatteryBrush(light));
            details.Children().Append(bar);
        }
        if (it.details[0]) details.Children().Append(PanelText(it.details, 11, 0.7));
        if (it.via[0]) details.Children().Append(PanelText(it.via, 11, 0.7));
        UIElement cells[] = { icon, details };
        row.Children().ReplaceAll(cells);
        rows.Append(row);
    }
}

// Away from the screen edge that the taskbar is at.
Primitives::FlyoutPlacementMode PanelPlacement() {
    using Primitives::FlyoutPlacementMode;
    HWND taskbar = g_taskbar;
    RECT rc;
    MONITORINFO mi{ sizeof(mi) };
    if (!taskbar || !GetWindowRect(taskbar, &rc) ||
        !GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST), &mi))
        return FlyoutPlacementMode::Top;
    const RECT& m = mi.rcMonitor;
    if (rc.right - rc.left < rc.bottom - rc.top)
        return rc.left - m.left < m.right - rc.right ? FlyoutPlacementMode::Right : FlyoutPlacementMode::Left;
    return rc.top - m.top < m.bottom - rc.bottom ? FlyoutPlacementMode::Bottom : FlyoutPlacementMode::Top;
}

// The distance of native flyouts, such as quick settings, from the taskbar.
constexpr float kPanelGap = 12;

// At the button's center along the taskbar, kPanelGap away from the taskbar's edge.
Primitives::FlyoutShowOptions PanelShowOptions() {
    using Primitives::FlyoutPlacementMode;
    FlyoutPlacementMode placement = PanelPlacement();
    // The taskbar's XAML covers the taskbar window.
    Rect r = g_button.TransformToVisual(nullptr).TransformBounds(
        { 0, 0, (float)g_button.ActualWidth(), (float)g_button.ActualHeight() });
    auto root = g_button.XamlRoot().Size();
    Point position;  // relative to the button
    switch (placement) {
        case FlyoutPlacementMode::Top: position = { r.Width / 2, -r.Y - kPanelGap }; break;
        case FlyoutPlacementMode::Bottom: position = { r.Width / 2, root.Height - r.Y + kPanelGap }; break;
        case FlyoutPlacementMode::Left: position = { -r.X - kPanelGap, r.Height / 2 }; break;
        default: position = { root.Width - r.X + kPanelGap, r.Height / 2 }; break;
    }
    Primitives::FlyoutShowOptions options;
    options.Placement(placement);
    options.Position(position);
    return options;
}

PanelView CreatePanel() {
    PanelView v;
    v.devices = StackPanel();
    v.devices.Spacing(12);
    v.settings = Button();
    v.settings.Content(winrt::box_value(L"Bluetooth & devices settings"));
    v.settings.HorizontalAlignment(HorizontalAlignment::Stretch);
    v.settingsToken = v.settings.Click([](auto&&, auto&&) {
        g_panel->flyout.Hide();
        ShellExecuteW(nullptr, nullptr, L"ms-settings:bluetooth", nullptr, nullptr, SW_SHOWNORMAL);
    });
    auto title = PanelText(L"Wireless devices", 15, 1);
    title.FontWeight({ 600 });  // SemiBold
    StackPanel root;
    root.Spacing(12);
    root.Width(320);  // the flyout's scroll viewer doesn't limit the width, which long text wraps at
    UIElement children[] = { title, v.devices, v.settings };
    root.Children().ReplaceAll(children);
    v.flyout = Flyout();
    v.flyout.Content(root);
    v.flyout.ShouldConstrainToRootBounds(false);  // the taskbar's XAML is only as large as the taskbar
    return v;
}

void ShowPanel() {
    try {
        if (!g_panel) g_panel = CreatePanel();
        FillPanel();
        g_panel->flyout.ShowAt(g_button, PanelShowOptions());
    } catch (...) {
        Wh_Log(L"Showing the devices panel failed: %08X", (unsigned)winrt::to_hresult());
    }
}

void Render() {
    if (!g_button) return;
    try {
        using namespace WidgetIpc;
        const Payload* p = g_payload.get();
        if (!p || !p->visible) {
            if (g_panel) g_panel->flyout.Hide();
            g_button.Visibility(Visibility::Collapsed);
            return;
        }
        bool light = g_button.ActualTheme() == ElementTheme::Light;
        ApplyButtonBrushes(light);
        auto red = LowBatteryBrush(light);
        auto blue = light ? MakeBrush(255, 0, 120, 212) : MakeBrush(255, 96, 205, 255);
        size_t count = std::max<UINT32>(p->count, 1);  // without devices, a placeholder to click on
        while (g_views->size() < count) {
            g_views->push_back(CreateItemView());
            g_itemsPanel.Children().Append(g_views->back().panel);
        }
        while (g_views->size() > count) {
            g_itemsPanel.Children().RemoveAtEnd();
            g_views->pop_back();
        }
        g_itemsPanel.Spacing(p->gap);
        std::wstring summary;
        if (!p->count) {
            ItemView& v = (*g_views)[0];
            v.icon.Glyph(kBatteryUnknown);
            v.text.Visibility(Visibility::Collapsed);
            v.bolt.Visibility(Visibility::Collapsed);
            v.panel.Opacity(110.0 / 255);
            summary = L"Taskbar Wireless Battery Widget: no readable battery devices found";
            v.tip.Content(winrt::box_value(winrt::hstring(summary)));
        }
        for (UINT32 i = 0; i < p->count; i++) {
            ItemView& v = (*g_views)[i];
            const Item& it = p->items[i];
            v.icon.Glyph(Glyph((DeviceKind)it.kind, it.flags & kBluetooth));
            v.text.Text(it.text[0] ? std::wstring(it.text) : it.percent >= 0 ? std::to_wstring(it.percent) + L"%" : L"?");
            v.text.FontSize(p->fontSize);
            v.text.Visibility(Visibility::Visible);
            if (it.flags & kLow) v.text.Foreground(red);
            else v.text.ClearValue(TextBlock::ForegroundProperty());
            v.bolt.Foreground(blue);
            v.bolt.Visibility(it.flags & kCharging ? Visibility::Visible : Visibility::Collapsed);
            v.panel.Opacity(it.flags & kDim ? 120.0 / 255 : 1.0);
            std::wstring tip = Tooltip(it);
            v.tip.Content(winrt::box_value(winrt::hstring(tip)));
            if (!summary.empty()) summary += L"\n";
            summary += tip;
        }
        Automation::AutomationProperties::SetName(g_button, summary);
        g_button.Visibility(Visibility::Visible);
        if (g_panel && g_panel->flyout.IsOpen()) FillPanel();
    } catch (...) {
        Wh_Log(L"Updating the taskbar widget failed: %08X", (unsigned)winrt::to_hresult());
    }
}

bool StorePayload(const COPYDATASTRUCT* cds) {
    using WidgetIpc::Payload;
    constexpr size_t header = offsetof(Payload, items);
    if (cds->dwData != WidgetIpc::kCopyDataId || cds->cbData < header || cds->cbData > sizeof(Payload)) return false;
    auto p = std::make_unique<Payload>();
    memcpy(p.get(), cds->lpData, cds->cbData);
    if (p->count > ARRAYSIZE(p->items) || header + p->count * sizeof(WidgetIpc::Item) > cds->cbData) return false;
    auto terminate = [](auto& text) { text[ARRAYSIZE(text) - 1] = 0; };
    for (UINT32 i = 0; i < p->count; i++) {
        WidgetIpc::Item& it = p->items[i];
        terminate(it.text);
        terminate(it.name);
        terminate(it.status);
        terminate(it.details);
        terminate(it.via);
    }
    g_payload = std::move(p);
    return true;
}

LRESULT CALLBACK ReceiverProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_COPYDATA:
            if (!StorePayload((const COPYDATASTRUCT*)lp)) return FALSE;
            g_tool = (HWND)wp;
            // Without the polling process, e.g. after it crashed, the readings it sent would go stale.
            if (g_payload->visible) SetTimer(hwnd, kToolCheckTimer, kToolCheckMs, nullptr);
            else KillTimer(hwnd, kToolCheckTimer);
            Render();
            return TRUE;
        case WM_TIMER:
            if (wp != kToolCheckTimer) return 0;
            if (!IsWindow(g_tool)) {
                KillTimer(hwnd, kToolCheckTimer);
                g_tool = nullptr;
                g_payload.reset();
                Render();
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// The menu is shown by the polling process, which gets the right to take the foreground for it.
void NotifyTool() {
    HWND tool = g_tool ? g_tool : FindWindowW(WidgetIpc::kToolWindowClass, nullptr);
    DWORD pid = 0;
    if (!tool || !GetWindowThreadProcessId(tool, &pid)) return;
    AllowSetForegroundWindow(pid);
    PostMessageW(tool, WidgetIpc::kMenuMessage, 0, 0);
}

bool IsCurrentState(const wchar_t* groupName, const wchar_t* stateName) {
    if (!g_stateGroups) return false;
    for (auto& [group, token] : *g_stateGroups) {
        if (group.Name() == groupName) {
            auto state = group.CurrentState();
            return state && state.Name() == stateName;
        }
    }
    return false;
}

// The vertical taskbar switches the tray to a vertical layout with visual states, also while the widget is
// attached. With labels, the vertical taskbar is wide enough for a row per device.
void ApplyLayout() {
    if (!g_button) return;
    try {
        bool vertical = IsCurrentState(L"OrientationStates", L"VerticalOrientation");
        g_stacked = vertical && !IsCurrentState(L"LayoutStates", L"VerticalLayout");
        g_button.HorizontalAlignment(vertical ? HorizontalAlignment::Stretch : HorizontalAlignment::Left);
        g_button.Padding(vertical ? Thickness{ 0, 8, 0, 8 } : Thickness{ 8, 0, 8, 0 });
        g_button.Margin(vertical ? Thickness{ 4, 0, 4, 0 } : Thickness{ 0, 4, 0, 4 });
        g_itemsPanel.Orientation(vertical ? Orientation::Vertical : Orientation::Horizontal);
        for (ItemView& v : *g_views) LayoutItem(v);
    } catch (...) {
        Wh_Log(L"Updating the taskbar widget layout failed: %08X", (unsigned)winrt::to_hresult());
    }
}

Button CreateButton() {
    Button button;
    button.Name(L"WirelessBatteryWidget");
    button.MinWidth(0);
    button.MinHeight(0);
    button.BorderThickness({ 0, 0, 0, 0 });
    button.CornerRadius({ 4, 4, 4, 4 });
    button.VerticalAlignment(VerticalAlignment::Stretch);
    button.VerticalContentAlignment(VerticalAlignment::Center);
    g_itemsPanel = StackPanel();
    button.Content(g_itemsPanel);
    g_clickToken = button.Click([](auto&&, auto&&) { ShowPanel(); });
    g_rightTappedToken = button.RightTapped([](auto&&, auto&& args) {
        args.Handled(true);  // instead of the taskbar's context menu
        NotifyTool();
    });
    // Explorer can recreate the taskbar's XAML.
    g_unloadedToken = button.Unloaded([](auto&&, auto&&) {
        HWND taskbar = g_taskbar.load();
        if (taskbar && !g_unloading) PostMessageW(taskbar, g_taskbarMsg, kAttach, 0);
    });
    g_themeToken = button.ActualThemeChanged([](auto&&, auto&&) {
        if (g_panel) g_panel->flyout.Hide();  // it takes the taskbar's theme when it opens
        Render();
    });
    return button;
}

void Detach() {
    if (g_receiver) {
        DestroyWindow(g_receiver);
        g_receiver = nullptr;
    }
    if (g_button) {
        try {
            if (g_panel) {
                g_panel->settings.Click(g_panel->settingsToken);
                g_panel->flyout.Hide();
            }
            if (g_stateGroups)
                for (auto& [group, token] : *g_stateGroups) group.CurrentStateChanged(token);
            g_button.Click(g_clickToken);
            g_button.RightTapped(g_rightTappedToken);
            g_button.Unloaded(g_unloadedToken);
            g_button.ActualThemeChanged(g_themeToken);
            uint32_t index = 0;
            if (g_tray.Children().IndexOf(g_button, index)) g_tray.Children().RemoveAt(index);
            auto grid = g_tray.try_as<Grid>();
            if (grid && g_column && grid.ColumnDefinitions().IndexOf(g_column, index)) {
                grid.ColumnDefinitions().RemoveAt(index);
                for (auto child : grid.Children()) {
                    auto element = child.try_as<FrameworkElement>();
                    if (element && Grid::GetColumn(element) > (int)index) Grid::SetColumn(element, Grid::GetColumn(element) - 1);
                }
            }
        } catch (...) {
            Wh_Log(L"Removing the taskbar widget failed: %08X", (unsigned)winrt::to_hresult());
        }
    }
    g_stateGroups.reset();
    g_panel.reset();
    g_views.reset();
    g_itemsPanel = nullptr;
    g_button = nullptr;
    g_column = nullptr;
    g_tray = nullptr;
}

bool Attach(HWND taskbar) {
    auto root = GetTaskbarXamlRoot(taskbar);
    auto content = root ? root.Content().try_as<FrameworkElement>() : nullptr;
    auto tray = content ? FindChildByName(content, L"SystemTrayFrameGrid").try_as<Panel>() : nullptr;
    uint32_t index = 0;
    if (g_button && tray && tray == g_tray && tray.Children().IndexOf(g_button, index)) return true;
    Detach();
    if (!tray) return false;
    auto grid = tray.try_as<Grid>();
    if (grid) {
        if (!grid.ColumnDefinitions().Size()) return false;
        for (auto child : grid.Children()) {
            auto element = child.try_as<FrameworkElement>();
            if (element) Grid::SetColumn(element, Grid::GetColumn(element) + 1);
        }
        g_column = ColumnDefinition();
        g_column.Width({ 1, GridUnitType::Auto });
        grid.ColumnDefinitions().InsertAt(0, g_column);
    } else if (!tray.try_as<StackPanel>()) {
        return false;
    }
    g_tray = tray;
    g_button = CreateButton();
    g_views.emplace();
    g_stateGroups.emplace();
    if (grid) {
        Grid::SetColumn(g_button, 0);
        tray.Children().Append(g_button);
    } else {
        tray.Children().InsertAt(0, g_button);
    }
    for (auto group : VisualStateManager::GetVisualStateGroups(tray)) {
        if (group.Name() == L"OrientationStates" || group.Name() == L"LayoutStates")
            g_stateGroups->emplace_back(group, group.CurrentStateChanged([](auto&&, auto&&) { ApplyLayout(); }));
    }
    ApplyLayout();
    g_receiver = CreateWindowExW(0, WidgetIpc::kReceiverClass, nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, g_module, nullptr);
    // A polling process that already runs is asked for the content; one that starts later finds the receiver.
    if (HWND tool = g_receiver ? FindWindowW(WidgetIpc::kToolWindowClass, nullptr) : nullptr)
        PostMessageW(tool, WidgetIpc::kResendMessage, 0, 0);
    Render();
    Wh_Log(L"Taskbar widget attached");
    return true;
}

void TryAttach(HWND taskbar) {
    bool attached = false;
    try {
        attached = Attach(taskbar);
    } catch (...) {
        Wh_Log(L"Attaching the taskbar widget failed: %08X", (unsigned)winrt::to_hresult());
        Detach();
    }
    if (attached) {
        g_retryMs = 1000;
        return;
    }
    // The taskbar's XAML is not ready yet, or this is not the Windows 11 taskbar.
    SetTimer(taskbar, RetryTimerId(), g_retryMs, nullptr);
    g_retryMs = std::min(g_retryMs * 2, 30000u);
}

LRESULT CALLBACK TaskbarSubclassProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == g_taskbarMsg) {
        if (wp == kDetach) {
            KillTimer(hwnd, RetryTimerId());
            Detach();
        } else if (!g_unloading) {
            TryAttach(hwnd);
        }
        return 0;
    }
    if (msg == WM_TIMER && wp == RetryTimerId()) {
        KillTimer(hwnd, RetryTimerId());
        if (!g_unloading) TryAttach(hwnd);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        KillTimer(hwnd, RetryTimerId());
        Detach();
        g_taskbar = nullptr;
        SetEvent(g_lostEvent);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

bool IsExplorerPath(const wchar_t* path) {
    const wchar_t* name = wcsrchr(path, L'\\');
    return !_wcsicmp(name ? name + 1 : path, L"explorer.exe");
}

bool IsExplorerProcess(DWORD pid) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;
    wchar_t path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    bool result = QueryFullProcessImageNameW(process, 0, path, &size) && IsExplorerPath(path);
    CloseHandle(process);
    return result;
}

// A Shell_TrayWnd window of this process, or with `otherExplorer`, of another explorer.exe process. Other
// apps can create windows of this class too, so FindWindow can return one of theirs.
HWND FindTaskbarWnd(bool otherExplorer) {
    struct Search { bool otherExplorer; HWND found; } search{ otherExplorer, nullptr };
    EnumWindows([](HWND hwnd, LPARAM lp) WINAPI -> BOOL {
        auto& search = *reinterpret_cast<Search*>(lp);
        wchar_t cls[32];
        DWORD pid = 0;
        if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) || _wcsicmp(cls, L"Shell_TrayWnd") ||
            !GetWindowThreadProcessId(hwnd, &pid))
            return TRUE;
        bool current = pid == GetCurrentProcessId();
        if (search.otherExplorer ? current || !IsExplorerProcess(pid) : !current) return TRUE;
        search.found = hwnd;
        return FALSE;
    }, (LPARAM)&search);
    return search.found;
}

// Windhawk can load the mod before Explorer creates the taskbar window, and Explorer can recreate it.
DWORD WINAPI WatchTaskbar(LPVOID) {
    for (;;) {
        if (!g_taskbar) {
            HWND taskbar = FindTaskbarWnd(false);
            if (!taskbar && FindTaskbarWnd(true)) return 0;  // another Explorer process has the taskbar
            if (taskbar && WindhawkUtils::SetWindowSubclassFromAnyThread(taskbar, TaskbarSubclassProc, 0)) {
                g_taskbar = taskbar;
                PostMessageW(taskbar, g_taskbarMsg, kAttach, 0);
            }
        }
        HANDLE events[] = { g_stopEvent, g_lostEvent };
        DWORD wait = WaitForMultipleObjects(2, events, FALSE, g_taskbar ? INFINITE : 1000);
        if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED) return 0;
    }
}

}  // namespace

bool IsExplorer() {
    wchar_t path[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!n || n == ARRAYSIZE(path)) return false;
    return IsExplorerPath(path);
}

BOOL Init() {
    // In tray mode, the tool process shows tray icons and Explorer is left alone.
    if (!ModConfig::ReadTaskbarMode()) return FALSE;
    // Other Explorer processes, e.g. with folder windows in a separate process, have no taskbar.
    if (!FindTaskbarWnd(false) && FindTaskbarWnd(true)) return FALSE;
    g_taskbarDll = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_taskbarDll) return FALSE;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        { { LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})" }, &CTaskBand_ITaskListWndSite_vftable },
        { { LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )" },
          &CTaskBand_GetTaskbarHost_Original },
        { { LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )" }, &TaskbarHost_FrameHeight_Original },
        { { LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))" }, &std__Ref_count_base__Decref_Original },
    };
    if (!WindhawkUtils::HookSymbols(g_taskbarDll, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks)) ||
        !FindTaskbarElementOffset(&g_taskbarElementOffset)) {
        Wh_Log(L"Unsupported taskbar, tray icons are shown instead of the taskbar widget");
        FreeLibrary(g_taskbarDll);
        g_taskbarDll = nullptr;
        return FALSE;
    }
    return TRUE;
}

void AfterInit() {
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&ReceiverProc), &g_module);
    g_taskbarMsg = RegisterWindowMessageW(L"TaskbarWirelessBatteryXaml_" WH_MOD_ID);
    WNDCLASSW wc{};
    wc.lpfnWndProc = ReceiverProc;
    wc.hInstance = g_module;
    wc.lpszClassName = WidgetIpc::kReceiverClass;
    RegisterClassW(&wc);
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_lostEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stopEvent && g_lostEvent) g_watcher = CreateThread(nullptr, 0, WatchTaskbar, nullptr, 0, nullptr);
}

void Uninit() {
    g_unloading = true;
    if (g_watcher) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_watcher, INFINITE);
        CloseHandle(g_watcher);
    }
    if (HWND taskbar = g_taskbar.exchange(nullptr)) {
        SendMessageW(taskbar, g_taskbarMsg, kDetach, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(taskbar, TaskbarSubclassProc);
    }
    if (g_stopEvent) CloseHandle(g_stopEvent);
    if (g_lostEvent) CloseHandle(g_lostEvent);
    UnregisterClassW(WidgetIpc::kReceiverClass, g_module);
    if (g_taskbarDll) FreeLibrary(g_taskbarDll);
}

}  // namespace wb_taskbar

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
//
// The mod is also loaded into Explorer, where the callbacks only show the taskbar widget.

bool g_isExplorer;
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

    if (wb_taskbar::IsExplorer()) {
        g_isExplorer = true;
        return wb_taskbar::Init();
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
    if (g_isExplorer) {
        wb_taskbar::AfterInit();
        return;
    }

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

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    if (g_isExplorer) {
        // Loaded only in taskbar mode. On a switch back to it, Windhawk loads the mod again, as it does for
        // any mod that failed to init when its settings change.
        *bReload = !ModConfig::ReadTaskbarMode();
        return TRUE;
    }

    if (g_isToolModProcessLauncher) {
        return TRUE;
    }

    WhTool_ModSettingsChanged();
    return TRUE;
}

void Wh_ModUninit() {
    if (g_isExplorer) {
        wb_taskbar::Uninit();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

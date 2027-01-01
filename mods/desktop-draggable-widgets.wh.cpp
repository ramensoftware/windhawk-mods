// ==WindhawkMod==
// @id              desktop-draggable-widgets
// @name            JonaOS Draggable Desktop Widgets
// @description     Interactive desktop widgets with shortcuts to Wi-Fi, Hotspot and Bluetooth quick settings, music playback controls, live state indicators, and a one-click system-wide light/dark mode toggle.
// @version         7.9
// @author          Jona like it, code it
// @github          https://github.com/Stunning-dev
// @include         windhawk.exe
// @compilerOptions -DWIN32_LEAN_AND_MEAN -ldwmapi -lgdiplus -lgdi32 -lole32 -loleaut32 -luuid -lruntimeobject -lshell32 -lpropsys -lwlanapi -lbthprops -ladvapi32 -liphlpapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# JonaOS Draggable Desktop Widgets
View your Date and Time easily, Battery and Volume level, access your custom Music folder fast, switch Windows between light and dark mode with a single click, and control Volume by dragging the slider. Dragging moves widgets to any desktop position and positions are remembered. The Mode widget changes the system-wide Windows theme and that choice remains after the mod is disabled, until you change it again. Quick Settings shortcuts need Windows 11 (Windows 10 falls back to full Settings pages), and the panel is primary-monitor only.
![image](https://i.imgur.com/mOe74M9.png)
*Widgets can be placed anywhere on the desktop*

![image](https://i.imgur.com/fiC4MML.gif)
*Show or hide any widget*

![image](https://i.imgur.com/dH0qXDQ.png)
*Choose between Flip-Clock, Classic and Roman numeral clock styles*

![image](https://i.imgur.com/Ud3Onqt.png)
*Choose between Month or Day calendar styles*

![image](https://i.imgur.com/T9ueXuM.gif)
*Music Visualizers animate when audio is detected. Play opens your music folder when no media session is active. Previous and Next follow the exact order currently shown by an open File Explorer window for the configured music folder, including its selected sort and grouping.*

![image](https://i.imgur.com/QsdEEBq.png)
*The Volume and Battery widgets can be made Horizontal, Vertical or Round*

![image](https://i.imgur.com/tdKZtAi.png)
*IwinLight*

![image](https://i.imgur.com/wMXurku.png)
*IwinDark*

![image](https://i.imgur.com/NSQm7Ns.png)
*LiquidGlass*

![image](https://i.imgur.com/UUZWG9p.png)
*WhiteTint*

![image](https://i.imgur.com/uZDwiZR.png)
*Acrylic*

![image](https://i.imgur.com/s8rJTXN.png)
*Yellow*

![image](https://i.imgur.com/urVX94G.png)
*BlackWhite*

![image](https://i.imgur.com/kq1CjNO.png)
*Altblackwhite*

![image](https://i.imgur.com/1o9MbYY.png)
*Dawn*

![image](https://i.imgur.com/PUFU9MY.png)
*Flamingo*

![image](https://i.imgur.com/ugpmURt.png)
*Charcoal*

![image](https://i.imgur.com/GjNYvnX.png)
*Crimsom*

![image](https://i.imgur.com/xQBQLrs.png)
*DeepBlue*

![image](https://i.imgur.com/nJgbsjg.png)
*Indigo*

![image](https://i.imgur.com/h96ViXO.png)
*Spruce*

![image](https://i.imgur.com/mzz6UAn.png)
*PlumCream*

![image](https://i.imgur.com/oJHqtbk.png)
*Army*

![image](https://i.imgur.com/c77zrw0.png)
*PineFrost*

![image](https://i.imgur.com/nodjpJE.png)
*Paste your custom folder path eg(K:Music) to open your Music*

![image](https://i.imgur.com/Eyx3ht4.png)
*Apply your custom color code eg(#178DDC)*

*Liquid Glass captures the desktop behind widgets to create its blurred glass effect. While a capture is in progress, the widget overlay is briefly excluded from screenshots, recordings, and screen sharing; choosing a higher live update rate makes this happen more often.*
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- appearanceTheme: iwinLight
  $name: Appearance theme
  $description: Choose the desktop widget appearance. White tint keeps the original glass look.
  $options:
  - iwinLight: Iwin Light mode
  - iwinDark: Iwin Dark mode
  - liquidGlass: Liquid Glass
  - whiteTint: White tint
  - acrylic: Acrylic
  - yellow: Yellow
  - blackWhite: Black White
  - altblackwhite: Altblackwhite
  - dawn: Dawn
  - flamingo: Flamingo
  - charcoal: Charcoal
  - crimsom: Crimsom
  - teal: Teal
  - deepblue: DeepBlue
  - indigo: Indigo
  - spruce: Spruce
  - plumCream: PlumCream
  - army: Army
  - pineFrost: PineFrost

- volumeWidgetOrientation: horizontal
  $name: Volume widget orientation
  $description: Choose whether the Volume widget is horizontal, vertical, or round.
  $options:
  - horizontal: Horizontal
  - vertical: Vertical
  - round: Round
- batteryWidgetOrientation: horizontal
  $name: Battery widget orientation
  $description: Choose whether the Battery widget is horizontal, vertical, or round.
  $options:
  - horizontal: Horizontal
  - vertical: Vertical
  - round: Round
- searchWidgetOrientation: horizontal
  $name: Windows Search widget orientation
  $description: Choose whether the Windows Search widget is horizontal or vertical.
  $options:
  - horizontal: Horizontal
  - vertical: Vertical
- personalizationWidgetOrientation: horizontal
  $name: Personalization widget orientation
  $description: Choose whether the Personalization widget is horizontal or vertical.
  $options:
  - horizontal: Horizontal
  - vertical: Vertical
- calendarMode: month
  $name: Calendar mode
  $description: Choose the classic month grid or a large day view for today.
  $options:
  - month: Month
  - day: Day
- clockStyle: classicAnalog
  $name: Clock style
  $description: Choose the Clock widget design. Classic Analog is the default.
  $options:
  - flip: Flip Clock
  - roman: Roman Analog
  - classicAnalog: Classic Analog
- showCalendar: true
  $name: Show Calendar widget
- showClock: true
  $name: Show Clock widget
- showMusic: true
  $name: Show Music / Now Playing widget
- showVolume: true
  $name: Show Volume widget
- showBattery: true
  $name: Show Battery widget
- showSearch: true
  $name: Show Windows Search widget
- showPersonalization: true
  $name: Show Personalization widget
- showWifi: true
  $name: Show WiFi widget
- showHotspot: true
  $name: Show Hotspot widget
- showBluetooth: true
  $name: Show Bluetooth widget
- showMode: true
  $name: Show Mode widget
  $description: Click to switch the system-wide Windows theme between light and dark mode. This persistent Windows setting remains after the mod is disabled. The label shows the current mode. Drag to reposition the widget.
- materialCustomColor: ""
  $name: Liquid Glass custom color
  $description: Optional custom color for Liquid Glass accents, icons, sliders, and controls. Use #RRGGBB, RRGGBB, 0xRRGGBB, or #AARRGGBB. This setting applies only to Liquid Glass. Acrylic keeps its built-in colors.
- liquidGlassBlur: 80
  $name: Liquid Glass blur
  $description: Blur applied to the live desktop behind Liquid Glass widgets (0-100).
- liquidGlassRefraction: 0
  $name: Liquid Glass refraction
  $description: How strongly Liquid Glass bends the desktop image at widget edges (0-100).
- liquidGlassUpdateRate: 0
  $name: Liquid Glass update rate
  $description: Live-background refresh rate in frames per second (0-20). 0 updates on events, with a light periodic check.
- calendarCornerRoundness: 34
  $name: Calendar corner roundness
  $description: Corner radius for the Calendar widget in every appearance theme (0-80).
- clockCornerRoundness: 34
  $name: Clock corner roundness
  $description: Corner radius for the Clock widget in every appearance theme (0-80).
- musicCornerRoundness: 34
  $name: Music corner roundness
  $description: Corner radius for the Music widget in every appearance theme (0-80).
- musicFolderPath: ""
  $name: Music folder path
  $description: Paste a folder path here (e.g. D:\Music). Keep this folder open in File Explorer. Previous and Next identify the active file and directly launch the adjacent supported audio or video file in exactly the order currently displayed by Explorer (including its sort and grouping). Leave empty to use the default Music folder.
*/
// ==/WindhawkModSettings==

// WIN32_LEAN_AND_MEAN is supplied in @compilerOptions above because Windhawk
// force-includes windhawk_api.h (and thus windows.h) before this source file.
// That prevents windows.h from pulling in legacy winsock.h first.
#include <winsock2.h>
#include <windhawk_api.h>

#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <endpointvolume.h>
#include <audioclient.h>
#include <mmdeviceapi.h>
#include <propsys.h>
#include <functiondiscoverykeys_devpkey.h>
// Local definition of PKEY_Device_FriendlyName so the linker doesn't need
// an external symbol (avoids "undefined symbol: _PKEY_Device_FriendlyName").
static const PROPERTYKEY kPkeyDeviceFriendlyName = {
    {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
    14
};
#include <wlanapi.h>
#include <bluetoothapis.h>
#include <iphlpapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlguid.h>
#include <servprov.h>
#include <exdisp.h>
#include <shellapi.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>

// Windhawk currently builds with MinGW headers where IAudioMeterInformation
// can be only forward-declared in endpointvolume.h. Complete the COM interface
// so Release() and GetPeakValue() are valid member calls.
#if defined(__MINGW32__)
__CRT_UUID_DECL(IAudioMeterInformation,
                0xC02216F6, 0x8C67, 0x4B5B,
                0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64)

MIDL_INTERFACE("C02216F6-8C67-4B5B-9D00-D008E73E0064")
IAudioMeterInformation : public IUnknown {
public:
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* pfPeak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* pnChannelCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(
        UINT u32ChannelCount, float* afPeakValues) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* pdwHardwareSupportMask) = 0;
};
#endif

#include <algorithm>
#include <cmath>
#include <cwchar>
#include <string>
#include <vector>

using namespace Gdiplus;

namespace {

constexpr int kDesignW = 390;
constexpr int kDesignH = 620;
constexpr UINT_PTR kTickTimer = 1;
constexpr UINT_PTR kVisualizerTimer = 2;
constexpr UINT_PTR kShortcutStateTimer = 3;
constexpr UINT_PTR kLiquidGlassTimer = 4;
constexpr UINT_PTR kLiquidGlassWallpaperTimer = 5;
constexpr DWORD kLiquidGlassWallpaperDelayMs = 250;
constexpr DWORD kTimerMs = 1000;
// 120 ms is smooth enough for the small bar animation while reducing wakeups.
constexpr DWORD kVisualizerTimerMs = 120;
// WLAN, Bluetooth and adapter queries can involve service RPCs. Do not run
// them ten times per second on the widget's UI thread.
constexpr DWORD kShortcutStateTimerMs = 2000;
constexpr UINT kSettingsChangedMessage = WM_APP + 1;
constexpr UINT kVolumeChangedMessage   = WM_APP + 2;
constexpr UINT kAudioDeviceChangedMessage = WM_APP + 3;
constexpr wchar_t kClassName[] = L"WindhawkDesktopGlassWidgets";

enum WidgetId {
    WidgetCalendar,
    WidgetClock,
    WidgetMusic,
    WidgetVolume,
    WidgetBattery,
    WidgetSearch,
    WidgetPersonalization,
    WidgetWifi,
    WidgetHotspot,
    WidgetBluetooth,
    WidgetMode,
    WidgetCount,
};

enum class AppearanceTheme {
    IwinLight,
    IwinDark,
    LiquidGlass,
    WhiteTint,
    Acrylic,
    Yellow,
    BlackWhite,
    Altblackwhite,
    Dawn,
    Flamingo,
    Charcoal,
    Crimsom,
    Teal,
    DeepBlue,
    Indigo,
    Spruce,
    PlumCream,
    Army,
    PineFrost,


};
AppearanceTheme g_appearanceTheme = AppearanceTheme::IwinLight;

struct ThemePalette {
    AppearanceTheme theme;
    const wchar_t* settingValue;
    Color header;
    Color body;
    Color accent;
    Color textOnHeader;
    Color textOnBody;
    Color textOnAccent;
};

constexpr BYTE kSolid = 255;

ThemePalette g_palettes[] = {
    {AppearanceTheme::Acrylic, L"acrylic", Color(215, 0x00, 0x78, 0xD7), Color(120, 0x20, 0x22, 0x28), Color(150, 0x1A, 0x1C, 0x22), Color(kSolid, 0xFF, 0xFF, 0xFF), Color(kSolid, 0xF5, 0xF7, 0xFA), Color(kSolid, 0xF0, 0xF4, 0xF8)},
    {AppearanceTheme::Yellow,      L"yellow",      Color(kSolid, 0x11, 0x12, 0x0D), Color(kSolid, 0xFB, 0xBC, 0x04), Color(kSolid, 0xFB, 0xBC, 0x04), Color(kSolid, 0xFF, 0xFB, 0xF4), Color(kSolid, 0x11, 0x12, 0x0D), Color(kSolid, 0xFF, 0xFB, 0xF4)},
    {AppearanceTheme::BlackWhite, L"blackWhite", Color(kSolid, 0x04, 0x04, 0x08), Color(kSolid, 0xFE, 0xFE, 0xFE), Color(kSolid, 0xFE, 0xFE, 0xFE), Color(kSolid, 0xAA, 0xAD, 0xB1), Color(kSolid, 0x04, 0x04, 0x08), Color(kSolid, 0x04, 0x04, 0x08)},
    {AppearanceTheme::Altblackwhite, L"altblackwhite", Color(kSolid, 0xFE, 0xFE, 0xFE), Color(kSolid, 0x04, 0x04, 0x08), Color(kSolid, 0x04, 0x04, 0x08), Color(kSolid, 0x04, 0x04, 0x08), Color(kSolid, 0xFE, 0xFE, 0xFE), Color(kSolid, 0xFE, 0xFE, 0xFE)},
    {AppearanceTheme::Dawn,   L"dawn",   Color(kSolid, 0xFA, 0xD7, 0x8B), Color(kSolid, 0xFF, 0xF7, 0xE8), Color(kSolid, 0xD8, 0x96, 0x45), Color(kSolid, 0x4A, 0x2D, 0x0D), Color(kSolid, 0x42, 0x30, 0x1A), Color(kSolid, 0xFF, 0xFB, 0xEF)},
    {AppearanceTheme::Flamingo,    L"flamingo",         Color(kSolid, 0xB8, 0x1E, 0x68), Color(kSolid, 0xFF, 0xEB, 0xF5), Color(kSolid, 0xF4, 0x79, 0xB8), Color(kSolid, 0xFF, 0xF7, 0xFC), Color(kSolid, 0x43, 0x12, 0x2B), Color(kSolid, 0xFF, 0xFB, 0xFE)},
    {AppearanceTheme::Charcoal, L"charcoal", Color(kSolid, 0x11, 0x11, 0x11), Color(kSolid, 0xF5, 0xEB, 0xDD), Color(kSolid, 0xF5, 0xEB, 0xDD), Color(kSolid, 0xF5, 0xEB, 0xDD), Color(kSolid, 0x11, 0x11, 0x11), Color(kSolid, 0x11, 0x11, 0x11)},
    {AppearanceTheme::Crimsom,  L"crimsom",  Color(kSolid, 0xFD, 0x18, 0x43), Color(kSolid, 0xFF, 0xF9, 0xFA), Color(kSolid, 0xFF, 0xF9, 0xFA), Color(kSolid, 0xFF, 0xF9, 0xFA), Color(kSolid, 0xFD, 0x18, 0x43), Color(kSolid, 0xFD, 0x18, 0x43)},
    {AppearanceTheme::Teal,      L"teal",      Color(kSolid, 0x00, 0x47, 0x41), Color(kSolid, 0xF0, 0xED, 0xE4), Color(kSolid, 0xF0, 0xED, 0xE4), Color(kSolid, 0xF0, 0xED, 0xE4), Color(kSolid, 0x00, 0x47, 0x41), Color(kSolid, 0x00, 0x47, 0x41)},
    {AppearanceTheme::DeepBlue,     L"deepblue",     Color(kSolid, 0x00, 0x41, 0x6A), Color(kSolid, 0xF0, 0xEA, 0xD6), Color(kSolid, 0xF0, 0xEA, 0xD6), Color(kSolid, 0xF0, 0xEA, 0xD6), Color(kSolid, 0x00, 0x41, 0x6A), Color(kSolid, 0x00, 0x41, 0x6A)},
    {AppearanceTheme::Indigo,    L"indigo",    Color(kSolid, 0x27, 0x18, 0x7E), Color(kSolid, 0xF7, 0xF7, 0xFF), Color(kSolid, 0xF7, 0xF7, 0xFF), Color(kSolid, 0xF7, 0xF7, 0xFF), Color(kSolid, 0x27, 0x18, 0x7E), Color(kSolid, 0x27, 0x18, 0x7E)},
    {AppearanceTheme::Spruce,    L"spruce",    Color(kSolid, 0x00, 0x46, 0x43), Color(kSolid, 0xF0, 0xED, 0xE5), Color(kSolid, 0xF0, 0xED, 0xE5), Color(kSolid, 0xF0, 0xED, 0xE5), Color(kSolid, 0x00, 0x46, 0x43), Color(kSolid, 0x00, 0x46, 0x43)},
    {AppearanceTheme::PlumCream,     L"plumCream",     Color(kSolid, 0x38, 0x19, 0x32), Color(kSolid, 0xFF, 0xF3, 0xE6), Color(kSolid, 0xFF, 0xF3, 0xE6), Color(kSolid, 0xFF, 0xF3, 0xE6), Color(kSolid, 0x38, 0x19, 0x32), Color(kSolid, 0x38, 0x19, 0x32)},
    {AppearanceTheme::Army,    L"army",    Color(kSolid, 0x1A, 0x25, 0x17), Color(kSolid, 0xAC, 0xC8, 0xA2), Color(kSolid, 0xAC, 0xC8, 0xA2), Color(kSolid, 0xAC, 0xC8, 0xA2), Color(kSolid, 0x1A, 0x25, 0x17), Color(kSolid, 0x1A, 0x25, 0x17)},
    {AppearanceTheme::PineFrost,     L"pineFrost",     Color(kSolid, 0x03, 0x32, 0x2E), Color(kSolid, 0xF4, 0xF4, 0xF4), Color(kSolid, 0xF4, 0xF4, 0xF4), Color(kSolid, 0xF4, 0xF4, 0xF4), Color(kSolid, 0x03, 0x32, 0x2E), Color(kSolid, 0x03, 0x32, 0x2E)},
};


// ── Iwin per-widget colour tables ──────────────────────────────────────────
struct IwinPalette {
    // Calendar
    Color calHeader;
    Color calHeaderText;
    Color calBody;
    Color calBodyText;
    // Clock
    Color clockFrame;
    Color clockFace;
    Color clockHands;
    Color clockTicks;
    Color clockNums;
    // Music
    Color musicFrame;
    Color musicBars[7];
    Color musicPlayFrame;
    Color musicPlayGlyph;
    // Volume
    Color volumeFrame;
    Color volumeText;
    Color volumeSlider;
    // Battery
    Color batteryFrame;
    Color batteryText;
    Color batterySlider;
    // Search
    Color searchFrame;
    Color searchText;
    Color searchIcon;
    // Personalization
    Color personalizationFrame;
    Color personalizationText;
    Color personalizationIcon;
    // WiFi
    Color wifiFrame;
    Color wifiText;
    Color wifiIcon;
    // Bluetooth
    Color bluetoothFrame;
    Color bluetoothText;
    Color bluetoothIcon;
    // Hotspot
    Color hotspotFrame;
    Color hotspotText;
    Color hotspotIcon;
};

static const IwinPalette g_iwinLight = {
    // Calendar
    Color(255,0xFF,0x3B,0x30), // calHeader      — Red
    Color(255,0xE5,0xE5,0xEA), // calHeaderText  — Light grey
    Color(255,0xE5,0xE5,0xEA), // calBody        — Light grey
    Color(255,0x1C,0x1C,0x1E), // calBodyText    — Dark grey
    // Clock
    Color(255,0x1C,0x1C,0x1E), // clockFrame     — Dark grey
    Color(255,0xE5,0xE5,0xEA), // clockFace      — Light grey
    Color(255,0x1C,0x1C,0x1E), // clockHands     — Dark grey
    Color(255,0xE5,0xE5,0xEA), // clockTicks     — Light grey
    Color(255,0x1C,0x1C,0x1E), // clockNums      — Dark grey
    // Music
    Color(255,0xE5,0xE5,0xEA), // musicFrame     — Light grey
    {
        Color(255,0xFF,0x3B,0x30), // bar0 Red
        Color(255,0xFF,0x95,0x00), // bar1 Orange
        Color(255,0xFF,0xCC,0x00), // bar2 Yellow
        Color(255,0x34,0xC7,0x59), // bar3 Green
        Color(255,0x00,0x7A,0xFF), // bar4 Blue
        Color(255,0x4B,0x00,0x82), // bar5 Indigo
        Color(255,0x7F,0x00,0xFF), // bar6 Violet
    },
    Color(255,0xFF,0x3B,0x30), // musicPlayFrame — Red
    Color(255,0xE5,0xE5,0xEA), // musicPlayGlyph — Light grey
    // Volume
    Color(255,0xE5,0xE5,0xEA), // volumeFrame
    Color(255,0x1C,0x1C,0x1E), // volumeText
    Color(255,0x00,0x7A,0xFF), // volumeSlider   — Blue
    // Battery
    Color(255,0xE5,0xE5,0xEA), // batteryFrame
    Color(255,0x1C,0x1C,0x1E), // batteryText
    Color(255,0x34,0xC7,0x59), // batterySlider  — Green
    // Search
    Color(255,0xE5,0xE5,0xEA), // searchFrame
    Color(255,0x1C,0x1C,0x1E), // searchText
    Color(255,0x34,0xC7,0x59), // searchIcon     — Green
    // Personalization
    Color(255,0xE5,0xE5,0xEA), // personalizationFrame
    Color(255,0x1C,0x1C,0x1E), // personalizationText
    Color(255,0x00,0x7A,0xFF), // personalizationIcon — Blue
    // WiFi
    Color(255,0xE5,0xE5,0xEA), // wifiFrame
    Color(255,0xFF,0x3B,0x30), // wifiText       — Red
    Color(255,0xFF,0x3B,0x30), // wifiIcon       — Red
    // Bluetooth
    Color(255,0xE5,0xE5,0xEA), // bluetoothFrame
    Color(255,0xFF,0x95,0x00), // bluetoothText  — Orange
    Color(255,0xFF,0x95,0x00), // bluetoothIcon  — Orange
    // Hotspot
    Color(255,0xE5,0xE5,0xEA), // hotspotFrame
    Color(255,0x34,0xC7,0x59), // hotspotText    — Green
    Color(255,0x34,0xC7,0x59), // hotspotIcon    — Green
};

static const IwinPalette g_iwinDark = {
    // Calendar
    Color(255,0x1C,0x1C,0x1E), // calHeader      — Dark grey
    Color(255,0xFF,0x3B,0x30), // calHeaderText  — Red
    Color(255,0x1C,0x1C,0x1E), // calBody        — Dark grey
    Color(255,0xE5,0xE5,0xEA), // calBodyText    — Light grey
    // Clock
    Color(255,0x1C,0x1C,0x1E), // clockFrame     — Dark grey
    Color(255,0x1C,0x1C,0x1E), // clockFace      — Dark grey
    Color(255,0xE5,0xE5,0xEA), // clockHands     — Light grey
    Color(255,0xE5,0xE5,0xEA), // clockTicks     — Light grey
    Color(255,0xE5,0xE5,0xEA), // clockNums      — Light grey
    // Music
    Color(255,0x1C,0x1C,0x1E), // musicFrame     — Dark grey
    {
        Color(255,0xA8,0x56,0xB2), // bar0 Purple
        Color(255,0xA8,0x56,0xB2), // bar1 Purple
        Color(255,0xA8,0x56,0xB2), // bar2 Purple
        Color(255,0xA8,0x56,0xB2), // bar3 Purple
        Color(255,0xA8,0x56,0xB2), // bar4 Purple
        Color(255,0xA8,0x56,0xB2), // bar5 Purple
        Color(255,0xA8,0x56,0xB2), // bar6 Purple
    },
    Color(255,0x34,0xC7,0x59), // musicPlayFrame — Green
    Color(255,0x1C,0x1C,0x1E), // musicPlayGlyph — Dark grey
    // Volume
    Color(255,0x1C,0x1C,0x1E), // volumeFrame
    Color(255,0xE5,0xE5,0xEA), // volumeText
    Color(255,0x00,0x7A,0xFF), // volumeSlider   — Blue
    // Battery
    Color(255,0x1C,0x1C,0x1E), // batteryFrame
    Color(255,0xE5,0xE5,0xEA), // batteryText
    Color(255,0x34,0xC7,0x59), // batterySlider  — Green
    // Search
    Color(255,0x1C,0x1C,0x1E), // searchFrame
    Color(255,0xE5,0xE5,0xEA), // searchText
    Color(255,0x34,0xC7,0x59), // searchIcon     — Green
    // Personalization
    Color(255,0x1C,0x1C,0x1E), // personalizationFrame
    Color(255,0xE5,0xE5,0xEA), // personalizationText
    Color(255,0x00,0x7A,0xFF), // personalizationIcon — Blue
    // WiFi
    Color(255,0x1C,0x1C,0x1E), // wifiFrame
    Color(255,0xE5,0xE5,0xEA), // wifiText
    Color(255,0xFF,0x3B,0x30), // wifiIcon       — Red
    // Bluetooth
    Color(255,0x1C,0x1C,0x1E), // bluetoothFrame
    Color(255,0xE5,0xE5,0xEA), // bluetoothText
    Color(255,0xFF,0x95,0x00), // bluetoothIcon  — Orange
    // Hotspot
    Color(255,0x1C,0x1C,0x1E), // hotspotFrame
    Color(255,0xE5,0xE5,0xEA), // hotspotText
    Color(255,0x34,0xC7,0x59), // hotspotIcon    — Green
};

const IwinPalette* CurrentIwinPalette() {
    if (g_appearanceTheme == AppearanceTheme::IwinLight) return &g_iwinLight;
    if (g_appearanceTheme == AppearanceTheme::IwinDark)  return &g_iwinDark;
    return nullptr;
}

struct Widget {
    int   id;
    RectF rc;
    bool  round;
};

Widget g_widgets[WidgetCount] = {
    {WidgetCalendar,        RectF(0,   0,   350, 180), false},
    {WidgetClock,           RectF(0,   190, 165, 170), false},
    {WidgetMusic,           RectF(180, 190, 165, 170), false},
    {WidgetVolume,          RectF(0,   380, 350, 30),  false},
    {WidgetBattery,         RectF(0,   430, 350, 30),  false},
    {WidgetSearch,          RectF(0,   480, 165, 34),  false},
    {WidgetPersonalization, RectF(185, 480, 165, 34),  false},
    {WidgetWifi,            RectF(0,   530, 160, 53.333333f), false},
    {WidgetHotspot,         RectF(180, 530, 160, 53.333333f), false},
    {WidgetBluetooth,       RectF(0,   603, 160, 53.333333f), false},
    {WidgetMode,            RectF(180, 603, 160, 53.333333f), false},
};


// ── Global state ─────────────────────────────────────────────────────────────

HWND g_hwnd = nullptr;
HANDLE g_uiThread = nullptr;
DWORD g_uiThreadId = 0;
volatile bool g_unloading = false;
ULONG_PTR g_gdiplusToken = 0;
float g_scale = 1.0f;
constexpr float kWidgetSizeScale = 0.75f;
constexpr float kSmallButtonHeight = 34.0f;
constexpr float kSmallButtonFontSize = 15.0f;
// Pill measurements are logical units: 0.75 render scale produces the
// requested 120x40 px pill, 50x20 px toggle, and 16 px knob on screen.
constexpr float kPillShortcutWidth = 160.0f;
constexpr float kPillShortcutHeight = 53.333333f;
constexpr float kPillShortcutGap = 20.0f;
constexpr float kPillToggleWidth = 66.666667f;
constexpr float kPillToggleHeight = 26.666667f;
constexpr float kPillToggleInset = 5.333333f;
constexpr float kPillToggleKnobDiameter = 21.333333f;
constexpr float kPillShortcutFontSize = 13.5f;
constexpr float kPillShortcutIconScale = 0.75f;
// 166.667 logical px * 0.75 = 125 screen px.
constexpr float kRoundMeterDiameter = 166.666667f;
constexpr float kRoundMeterThickness = 40.0f;       // 30 screen px
constexpr float kSliderShellThickness = 40.0f;      // 30 screen px
constexpr float kSliderIndicatorThickness = 13.333333f; // 10 screen px

// Vertical widget dimensions.
// 173.333 logical px * 0.75 = 130 screen px.
// 73.333 logical px * 0.75 = 55 screen px.
constexpr float kVerticalWidgetHeight = 173.333333f;
constexpr float kSearchVerticalWidth = 73.333333f;

enum class SliderOrientation {
    Horizontal,
    Vertical,
    Round,
};

enum class CalendarMode {
    Month,
    Day,
};

enum class ClockStyle {
    Flip,
    Roman,
    ClassicAnalog,
};

enum class LiveState {
    Unknown,
    On,
    Off,
    Unavailable,
};

int g_dragWidget = -1;
PointF g_dragDelta;
PointF g_dragStart;
bool g_dragMoved = false;
bool g_draggingSlider = false;
float g_volumeLevel = 1.0f;
bool g_volumeMuted = false;
float g_batteryLevel = 1.0f;
bool g_onBatteryCapable = false;
bool g_batteryCharging = false;
bool g_batteryFull = false;
int g_liquidGlassBlur = 80;
int g_liquidGlassRefraction = 0;
int g_liquidGlassUpdateRate = 0;
int g_calendarCornerRoundness = 34;
int g_clockCornerRoundness = 34;
int g_musicCornerRoundness = 34;
bool g_liquidGlassCaptureAvailable = false;
ULONGLONG g_lastLiquidGlassDragCapture = 0;
AppearanceTheme _appearanceTheme = AppearanceTheme::LiquidGlass;
SliderOrientation g_volumeWidgetOrientation = SliderOrientation::Horizontal;
SliderOrientation g_batteryWidgetOrientation = SliderOrientation::Horizontal;
bool g_searchWidgetVertical = false;
bool g_personalizationWidgetVertical = false;
CalendarMode g_calendarMode = CalendarMode::Month;
ClockStyle g_clockStyle = ClockStyle::ClassicAnalog;
bool g_widgetEnabled[WidgetCount] = {
    true, true, true, true, true, true, true, true, true, true, true
};
BYTE g_materialAccentR = 0xFE;
BYTE g_materialAccentG = 0xFE;
BYTE g_materialAccentB = 0xFE;
wchar_t g_musicFolderPath[1024] = L"";
LiveState g_wifiState = LiveState::Unavailable;
LiveState g_hotspotState = LiveState::Unavailable;
LiveState g_bluetoothState = LiveState::Unavailable;
LiveState g_darkModeState = LiveState::Unavailable;
wchar_t g_outputDeviceName[128] = L"Output device";
bool g_mediaAudioActive = false;
bool g_mediaControlAvailable = false;
bool g_mediaSessionApiAvailable = false;
bool g_mediaSessionApiInitialized = false;
bool g_mediaSessionAvailable = false;
bool g_mediaSessionPlaying = false;
std::vector<std::wstring> g_musicPlaylist;
std::wstring g_musicCurrentPath;
int g_musicCurrentIndex = -1;
wchar_t g_mediaTitle[96] = L"";
// "Media on " plus the full device name needs more space than either field alone.
wchar_t g_mediaSubtitle[ARRAYSIZE(g_outputDeviceName) + 16] = L"";
int g_lastRenderedMinute = -1;

IMMDeviceEnumerator*          g_audioEnumerator = nullptr;
IMMDevice*                    g_audioDevice = nullptr;
IAudioEndpointVolume*         g_endpointVolume = nullptr;
IAudioMeterInformation*       g_audioMeter = nullptr;
IAudioEndpointVolumeCallback* g_volumeCallback = nullptr;
IMMNotificationClient*        g_audioNotificationClient = nullptr;
// This process exits directly in Wh_ModUninit. Prevent a static destructor
// from releasing a WinRT object after the WinRT apartment has been torn down;
// ShutdownMediaSessionManager releases it explicitly on the UI thread.
[[clang::no_destroy]] winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager
    g_mediaSessionManager{nullptr};

constexpr int kMusicBarCount = 7;
constexpr float kMusicRestHeights[kMusicBarCount] = {24.0f, 52.0f, 34.0f, 68.0f, 46.0f, 58.0f, 28.0f};
float g_musicBarHeights[kMusicBarCount] = {24.0f, 52.0f, 34.0f, 68.0f, 46.0f, 58.0f, 28.0f};
float g_musicBarTargets[kMusicBarCount] = {24.0f, 52.0f, 34.0f, 68.0f, 46.0f, 58.0f, 28.0f};
unsigned int g_musicRandomSeed = 0x6C8E9CF5u;

struct RenderSurface {
    HDC      memDc      = nullptr;
    HBITMAP  bitmap     = nullptr;
    HGDIOBJ  oldBitmap  = nullptr;
    int      width      = 0;
    int      height     = 0;
};

RenderSurface g_renderSurface;
RECT g_lastWindowRect = {};
bool g_hasLastWindowRect = false;

// Every widget keeps only the pixels it needs: the widget itself plus a border
// from which the edge refraction can pull colour. This is deliberately a
// clean-room CPU implementation so the mod remains MIT licensed and continues
// to render through its existing GDI+/layered-window surface.
struct LiquidGlassFrame {
    HDC captureDc = nullptr;
    HBITMAP captureBitmap = nullptr;
    HGDIOBJ oldCaptureBitmap = nullptr;
    void* captureBits = nullptr;
    int captureWidth = 0;
    int captureHeight = 0;
    std::vector<UINT32> captured;
    std::vector<UINT32> softened;
    std::vector<UINT32> blurScratch;
    std::vector<UINT32> pixels;
    int width = 0;
    int height = 0;
    UINT64 capturedHash = 0;
    bool valid = false;
};
LiquidGlassFrame g_liquidGlassFrames[WidgetCount];

// ── Math helpers ─────────────────────────────────────────────────────────────

float Clamp(float value, float minValue, float maxValue) {
    return std::max(minValue, std::min(value, maxValue));
}

float RenderScale() {
    return g_scale * kWidgetSizeScale;
}

int ScaledDesignWidth(float scale) {
    return static_cast<int>(std::ceil(kDesignW * scale));
}

int ScaledDesignHeight(float scale) {
    return static_cast<int>(std::ceil(kDesignH * scale));
}

int ScaledMargin(float scale) {
    return static_cast<int>(20 * scale);
}

RECT DesktopWorkArea() {
    RECT workArea = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    return workArea;
}

SIZE DesktopWorkAreaSize() {
    RECT workArea = DesktopWorkArea();
    return {workArea.right - workArea.left, workArea.bottom - workArea.top};
}

RectF LogicalDesktopBounds() {
    SIZE size = DesktopWorkAreaSize();
    const float renderScale = RenderScale();
    return RectF(0, 0, size.cx / renderScale, size.cy / renderScale);
}

RectF Deflate(RectF rc, float x, float y) {
    rc.X += x; rc.Y += y;
    rc.Width -= x * 2; rc.Height -= y * 2;
    return rc;
}

PointF LogicalPointFromLParam(LPARAM lParam) {
    const float renderScale = RenderScale();
    return PointF(GET_X_LPARAM(lParam) / renderScale, GET_Y_LPARAM(lParam) / renderScale);
}

PointF LogicalPointFromScreen(POINT pt) {
    RECT workArea = DesktopWorkArea();
    const float renderScale = RenderScale();
    return PointF((pt.x - workArea.left) / renderScale, (pt.y - workArea.top) / renderScale);
}

bool PtInRectF(const RectF& rc, PointF pt) {
    return pt.X >= rc.X && pt.X <= rc.X + rc.Width &&
           pt.Y >= rc.Y && pt.Y <= rc.Y + rc.Height;
}

// ── Theme helpers ─────────────────────────────────────────────────────────────

const ThemePalette* CurrentTheme() {
    if (g_appearanceTheme == AppearanceTheme::WhiteTint ||
        g_appearanceTheme == AppearanceTheme::LiquidGlass) {
        return nullptr;
    }
    for (const ThemePalette& palette : g_palettes) {
        if (palette.theme == g_appearanceTheme) {
            return &palette;
        }
    }
    return nullptr;
}

bool IsLiquidGlassTheme() {
    return g_appearanceTheme == AppearanceTheme::LiquidGlass;
}

bool IsWhiteTintTheme() {
    return g_appearanceTheme == AppearanceTheme::WhiteTint;
}

// White Tint has a deliberately pale background. It must never share the
// white-text fallback used by the darker legacy themes.
Color DefaultWidgetTextColor(BYTE alpha = 245) {
    return IsWhiteTintTheme()
        ? Color(alpha, 0x1C, 0x1C, 0x1E)
        : Color(alpha, 255, 255, 255);
}

Color LiquidGlassTextColor(BYTE alpha = 252) {
    return Color(alpha, 255, 255, 255);
}

Color MaterialAccentColor(BYTE alpha = 255) {
    return Color(alpha, g_materialAccentR, g_materialAccentG, g_materialAccentB);
}

Color MaterialThemeHeaderColor(const ThemePalette* theme) {
    // Custom material color is intentionally NOT used by Acrylic.
    // Liquid Glass has no ThemePalette, so it falls back to the custom
    // Liquid Glass accent color below.
    return theme ? theme->header : MaterialAccentColor();
}

Color MaterialIconColor(const ThemePalette* theme, bool liquidGlass, Color fallback) {
    // The custom material color is exclusive to Liquid Glass.
    if (liquidGlass) {
        return MaterialAccentColor();
    }
    return theme ? theme->textOnAccent : fallback;
}

// ── Settings helpers ──────────────────────────────────────────────────────────

void CopyTrimmedPathSetting(PCWSTR value, wchar_t* outBuffer, size_t outBufferSize) {
    outBuffer[0] = L'\0';
    if (!value || outBufferSize == 0) return;
    const wchar_t* start = value;
    while (*start == L' ' || *start == L'\t' || *start == L'"' || *start == L'\'') ++start;
    const wchar_t* end = start + wcslen(start);
    while (end > start && (end[-1] == L' ' || end[-1] == L'\t' || end[-1] == L'"' || end[-1] == L'\'')) --end;
    size_t length = static_cast<size_t>(end - start);
    if (length >= outBufferSize) length = outBufferSize - 1;
    wmemcpy(outBuffer, start, length);
    outBuffer[length] = L'\0';
}

int HexDigitValue(wchar_t ch) {
    if (ch >= L'0' && ch <= L'9') return ch - L'0';
    if (ch >= L'a' && ch <= L'f') return ch - L'a' + 10;
    if (ch >= L'A' && ch <= L'F') return ch - L'A' + 10;
    return -1;
}

bool IsSettingTrimChar(wchar_t ch) {
    return ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n' ||
           ch == L'"' || ch == L'\'';
}

bool ParseMaterialAccentColor(PCWSTR value, BYTE* outR, BYTE* outG, BYTE* outB) {
    if (!value) return false;
    const wchar_t* start = value;
    while (IsSettingTrimChar(*start)) ++start;
    if (*start == L'#') ++start;
    else if (start[0] == L'0' && (start[1] == L'x' || start[1] == L'X')) start += 2;
    wchar_t digits[9] = {};
    int digitCount = 0;
    const wchar_t* cursor = start;
    while (*cursor && HexDigitValue(*cursor) >= 0) {
        if (digitCount >= 8) return false;
        digits[digitCount++] = *cursor++;
    }
    while (IsSettingTrimChar(*cursor)) ++cursor;
    if (*cursor != L'\0' || (digitCount != 6 && digitCount != 8)) return false;
    const int rgbOffset = digitCount == 8 ? 2 : 0;
    int r1=HexDigitValue(digits[rgbOffset]),   r2=HexDigitValue(digits[rgbOffset+1]);
    int g1=HexDigitValue(digits[rgbOffset+2]), g2=HexDigitValue(digits[rgbOffset+3]);
    int b1=HexDigitValue(digits[rgbOffset+4]), b2=HexDigitValue(digits[rgbOffset+5]);
    if (r1<0||r2<0||g1<0||g2<0||b1<0||b2<0) return false;
    *outR = static_cast<BYTE>((r1<<4)|r2);
    *outG = static_cast<BYTE>((g1<<4)|g2);
    *outB = static_cast<BYTE>((b1<<4)|b2);
    return true;
}

void ResetMaterialAccentColor() {
    g_materialAccentR = 0xFE;
    g_materialAccentG = 0xFE;
    g_materialAccentB = 0xFE;
}

bool ReadVerticalOrientationSetting(const wchar_t* name) {
    bool vertical = false;
    PCWSTR value = Wh_GetStringSetting(name);
    if (value) {
        vertical = wcscmp(value, L"vertical") == 0;
        Wh_FreeStringSetting(value);
    }
    return vertical;
}

SliderOrientation ReadSliderOrientationSetting(const wchar_t* name) {
    SliderOrientation orientation = SliderOrientation::Horizontal;
    PCWSTR value = Wh_GetStringSetting(name);
    if (value) {
        if (wcscmp(value, L"vertical") == 0) {
            orientation = SliderOrientation::Vertical;
        } else if (wcscmp(value, L"round") == 0) {
            orientation = SliderOrientation::Round;
        }
        Wh_FreeStringSetting(value);
    }
    return orientation;
}

bool ReadBoolSetting(const wchar_t* name, bool defaultValue = true) {
    int intValue = Wh_GetIntSetting(name);
    if (intValue != 0) return true;

    PCWSTR value = Wh_GetStringSetting(name);
    if (!value) return defaultValue;
    if (value[0] == L'\0') {
        Wh_FreeStringSetting(value);
        return false;
    }
    bool result = defaultValue;
    if (wcscmp(value, L"false") == 0 || wcscmp(value, L"0") == 0 ||
        wcscmp(value, L"off") == 0) {
        result = false;
    } else if (wcscmp(value, L"true") == 0 || wcscmp(value, L"1") == 0 ||
               wcscmp(value, L"on") == 0) {
        result = true;
    }
    Wh_FreeStringSetting(value);
    return result;
}

int ReadBoundedIntSetting(const wchar_t* name, int defaultValue, int minimum, int maximum) {
    // Integer defaults declared in the Windhawk settings block are supplied by
    // Wh_GetIntSetting. Zero remains a deliberate value for blur/refraction.
    const int value = Wh_GetIntSetting(name);
    if (value == 0 && minimum > 0) return defaultValue;
    return std::max(minimum, std::min(maximum, value));
}

bool IsWidgetEnabled(int widgetId) {
    return widgetId >= 0 && widgetId < WidgetCount && g_widgetEnabled[widgetId];
}

bool IsWidgetRoundMeter(int widgetId) {
    switch (widgetId) {
        case WidgetVolume:
            return g_volumeWidgetOrientation == SliderOrientation::Round;
        case WidgetBattery:
            return g_batteryWidgetOrientation == SliderOrientation::Round;
    }
    return false;
}

bool IsPillShortcut(int widgetId) {
    return widgetId == WidgetWifi || widgetId == WidgetHotspot ||
           widgetId == WidgetBluetooth || widgetId == WidgetMode;
}

float WidgetCornerRadius(const Widget& widget) {
    if (widget.round) return std::min(widget.rc.Width, widget.rc.Height) / 2.0f;
    if (IsPillShortcut(widget.id)) return widget.rc.Height / 2.0f;
    int requested = 18;
    switch (widget.id) {
        case WidgetCalendar: requested = g_calendarCornerRoundness; break;
        case WidgetClock:    requested = g_clockCornerRoundness; break;
        case WidgetMusic:    requested = g_musicCornerRoundness; break;
        default: break;
    }
    return std::max(0.0f, std::min(static_cast<float>(requested),
                                   std::min(widget.rc.Width, widget.rc.Height) / 2.0f));
}

bool IsWidgetVertical(int widgetId) {
    switch (widgetId) {
        case WidgetVolume:           return g_volumeWidgetOrientation == SliderOrientation::Vertical;
        case WidgetBattery:          return g_batteryWidgetOrientation == SliderOrientation::Vertical;
        case WidgetSearch:           return g_searchWidgetVertical;
        case WidgetPersonalization:  return g_personalizationWidgetVertical;
    }
    return false;
}

// ── FIX A: Dynamic calendar height ───────────────────────────────────────────
// CalendarRowCount() returns 5 or 6 based on what day-of-week the 1st falls on
// and how many days are in the month.  DynamicCalendarHeight() maps that to a
// pixel height.  UpdateCalendarHeight() is the ONLY calendar-related function
// called from Render() — it adjusts ONLY the Height field and never touches
// any widget's X/Y, so dragged positions are always preserved.

int CalendarRowCount(int year, int month) {
    SYSTEMTIME first = {};
    first.wYear  = static_cast<WORD>(year);
    first.wMonth = static_cast<WORD>(month);
    first.wDay   = 1;
    FILETIME ft = {};
    SystemTimeToFileTime(&first, &ft);
    FileTimeToSystemTime(&ft, &first);
    int firstDow = first.wDayOfWeek;
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (leap) daysInMonth[1] = 29;
    int count = daysInMonth[month - 1];
    int lastCell = firstDow + count - 1;
    return (lastCell / 7) >= 5 ? 6 : 5;
}

float DynamicCalendarHeight() {
    if (g_calendarMode == CalendarMode::Day) return 120.0f;
    SYSTEMTIME st;
    GetLocalTime(&st);
    return CalendarRowCount(st.wYear, st.wMonth) >= 6 ? 200.0f : 180.0f;
}

// Called every Render() tick — adjusts ONLY Height, never X/Y.
void UpdateCalendarHeight() {
    if (IsWidgetEnabled(WidgetCalendar))
        g_widgets[WidgetCalendar].rc.Height = DynamicCalendarHeight();
}

// ── Layout ────────────────────────────────────────────────────────────────────
// ApplyDefaultWidgetLayout() sets every widget's position from scratch.
// It is called ONLY at WM_CREATE, WM_DISPLAYCHANGE, WM_DPICHANGED, and
// kSettingsChangedMessage — never from Render() — so dragged positions
// survive the one-second timer ticks.

RectF RectForOrientation(const RectF& current, bool vertical,
                         float horizontalWidth, float verticalWidth,
                         float horizontalHeight = 30.0f);
RectF RectForSliderOrientation(const RectF& current, SliderOrientation orientation,
                               float horizontalWidth = 350.0f);

void ApplyDefaultWidgetLayout() {
    const float calH    = DynamicCalendarHeight();
    const float kCalGap = 10.0f;
    float y = 0.0f;

    if (IsWidgetEnabled(WidgetCalendar)) {
        g_widgets[WidgetCalendar].rc = RectF(0, y, 350, calH);
        y += calH + kCalGap;
    }

    const bool showClock = IsWidgetEnabled(WidgetClock);
    const bool showMusic = IsWidgetEnabled(WidgetMusic);
    if (showClock && showMusic) {
        g_widgets[WidgetClock].rc = RectF(0,   y, 165, 170);
        g_widgets[WidgetMusic].rc = RectF(180, y, 165, 170);
        y += 180.0f;
    } else if (showClock) {
        g_widgets[WidgetClock].rc = RectF(0, y, 165, 170);
        y += 180.0f;
    } else if (showMusic) {
        g_widgets[WidgetMusic].rc = RectF(0, y, 165, 170);
        y += 180.0f;
    }

    const bool volumeVertical = g_volumeWidgetOrientation == SliderOrientation::Vertical;
    const bool batteryVertical = g_batteryWidgetOrientation == SliderOrientation::Vertical;
    const bool volumeRound = g_volumeWidgetOrientation == SliderOrientation::Round;
    const bool batteryRound = g_batteryWidgetOrientation == SliderOrientation::Round;
    const bool showVolume = IsWidgetEnabled(WidgetVolume);
    const bool showBattery = IsWidgetEnabled(WidgetBattery);
    const float roundD = kRoundMeterDiameter;

    if (!showVolume && !showBattery) {
        // Nothing in this row.
    } else if (showVolume && !showBattery) {
        g_widgets[WidgetVolume].rc = RectForSliderOrientation(
            RectF(0, y, 350, 30), g_volumeWidgetOrientation);
        y += IsWidgetRoundMeter(WidgetVolume) ? roundD + 20.0f :
             IsWidgetVertical(WidgetVolume)  ? kVerticalWidgetHeight + 20.0f : 50.0f;
    } else if (!showVolume && showBattery) {
        g_widgets[WidgetBattery].rc = RectForSliderOrientation(
            RectF(0, y, 350, 30), g_batteryWidgetOrientation);
        y += IsWidgetRoundMeter(WidgetBattery) ? roundD + 20.0f :
             IsWidgetVertical(WidgetBattery)  ? kVerticalWidgetHeight + 20.0f : 50.0f;
    } else if (!volumeVertical && !batteryVertical && !volumeRound && !batteryRound) {
        g_widgets[WidgetVolume].rc  = RectF(0, y, 350, 30);
        y += 50.0f;
        g_widgets[WidgetBattery].rc = RectF(0, y, 350, 30);
        y += 50.0f;
    } else if (volumeVertical && batteryVertical) {
        g_widgets[WidgetVolume].rc  = RectF(0,  y, 70, kVerticalWidgetHeight);
        g_widgets[WidgetBattery].rc = RectF(90, y, 70, kVerticalWidgetHeight);
        y += kVerticalWidgetHeight + 20.0f;
    } else if (volumeRound && batteryRound) {
        g_widgets[WidgetVolume].rc  = RectF(0, y, roundD, roundD);
        g_widgets[WidgetBattery].rc = RectF(roundD + 20.0f, y, roundD, roundD);
        y += roundD + 20.0f;
    } else if (volumeVertical) {
        g_widgets[WidgetVolume].rc  = RectF(0,  y, 70,  kVerticalWidgetHeight);
        g_widgets[WidgetBattery].rc = batteryRound
            ? RectF(90, y, roundD, roundD)
            : RectF(90, y, 260, 30);
        y += kVerticalWidgetHeight + 20.0f;
    } else if (batteryVertical) {
        g_widgets[WidgetVolume].rc = volumeRound
            ? RectF(0, y, roundD, roundD)
            : RectF(0, y, 260, 30);
        g_widgets[WidgetBattery].rc = RectF(280, y, 70,  kVerticalWidgetHeight);
        y += kVerticalWidgetHeight + 20.0f;
    } else if (volumeRound) {
        g_widgets[WidgetVolume].rc  = RectF(0, y, roundD, roundD);
        g_widgets[WidgetBattery].rc = RectF(roundD + 20.0f, y, 350.0f - roundD - 20.0f, 30);
        y += roundD + 20.0f;
    } else {
        g_widgets[WidgetVolume].rc  = RectF(0, y, 350.0f - roundD - 20.0f, 30);
        g_widgets[WidgetBattery].rc = RectF(350.0f - roundD, y, roundD, roundD);
        y += roundD + 20.0f;
    }

    const bool showSearch = IsWidgetEnabled(WidgetSearch);
    const bool showPersonalization = IsWidgetEnabled(WidgetPersonalization);
    if (!showSearch && !showPersonalization) {
        // Nothing in this row.
    } else if (showSearch && !showPersonalization) {
        g_widgets[WidgetSearch].rc = RectForOrientation(
            RectF(0, y, 165, kSmallButtonHeight), g_searchWidgetVertical, 165.0f,
            kSearchVerticalWidth, kSmallButtonHeight);
        y += g_searchWidgetVertical ? kVerticalWidgetHeight + 20.0f : 50.0f;
    } else if (!showSearch && showPersonalization) {
        g_widgets[WidgetPersonalization].rc = RectForOrientation(
            RectF(0, y, 165, kSmallButtonHeight), g_personalizationWidgetVertical, 165.0f,
            kSearchVerticalWidth, kSmallButtonHeight);
        y += g_personalizationWidgetVertical ? kVerticalWidgetHeight + 20.0f : 50.0f;
    } else if (!g_searchWidgetVertical && !g_personalizationWidgetVertical) {
        g_widgets[WidgetSearch].rc          = RectF(0,   y, 165, kSmallButtonHeight);
        g_widgets[WidgetPersonalization].rc = RectF(185, y, 165, kSmallButtonHeight);
        y += 50.0f;
    } else if (g_searchWidgetVertical && g_personalizationWidgetVertical) {
        g_widgets[WidgetSearch].rc          = RectF(0,   y, kSearchVerticalWidth, kVerticalWidgetHeight);
        g_widgets[WidgetPersonalization].rc = RectF(93.333333f, y, kSearchVerticalWidth, kVerticalWidgetHeight);
        y += kVerticalWidgetHeight + 20.0f;
    } else if (g_searchWidgetVertical) {
        g_widgets[WidgetSearch].rc          = RectF(0,   y, kSearchVerticalWidth, kVerticalWidgetHeight);
        g_widgets[WidgetPersonalization].rc = RectF(93.333333f, y, 256.666667f, kSmallButtonHeight);
        y += kVerticalWidgetHeight + 20.0f;
    } else {
        g_widgets[WidgetSearch].rc          = RectF(0,   y, 256.666667f, kSmallButtonHeight);
        g_widgets[WidgetPersonalization].rc = RectF(276.666667f, y, kSearchVerticalWidth, kVerticalWidgetHeight);
        y += kVerticalWidgetHeight + 20.0f;
    }

    int shortcutSlot = 0;
    const int shortcuts[] = {WidgetWifi, WidgetHotspot, WidgetBluetooth, WidgetMode};
    for (int widgetId : shortcuts) {
        if (!IsWidgetEnabled(widgetId)) continue;
        const int column = shortcutSlot % 2;
        const int row = shortcutSlot / 2;
        g_widgets[widgetId].rc = RectF(column * (kPillShortcutWidth + kPillShortcutGap),
                                       y + row * (kPillShortcutHeight + kPillShortcutGap),
                                       kPillShortcutWidth, kPillShortcutHeight);
        ++shortcutSlot;
    }

    RectF desktop = LogicalDesktopBounds();
    const float rightOffset = std::max(0.0f, desktop.Width - static_cast<float>(kDesignW));
    for (Widget& widget : g_widgets) {
        if (!IsWidgetEnabled(widget.id)) continue;
        widget.rc.X += rightOffset;
    }
}

RectF RectForOrientation(const RectF& current, bool vertical,
                          float horizontalWidth, float verticalWidth,
                          float horizontalHeight) {
    return vertical
        ? RectF(current.X, current.Y, verticalWidth, kVerticalWidgetHeight)
        : RectF(current.X, current.Y, horizontalWidth, horizontalHeight);
}

RectF RectForSliderOrientation(const RectF& current, SliderOrientation orientation,
                               float horizontalWidth) {
    if (orientation == SliderOrientation::Vertical) {
        return RectF(current.X, current.Y, 70.0f, kVerticalWidgetHeight);
    }
    if (orientation == SliderOrientation::Round) {
        const float diameter = kRoundMeterDiameter;
        return RectF(current.X, current.Y, diameter, diameter);
    }
    return RectF(current.X, current.Y, horizontalWidth, 30.0f);
}

void ClampWidgetToDesktop(Widget& widget) {
    RectF desktop = LogicalDesktopBounds();
    const float maxX = std::max(0.0f, desktop.Width  - widget.rc.Width);
    const float maxY = std::max(0.0f, desktop.Height - widget.rc.Height);
    widget.rc.X = Clamp(widget.rc.X, 0.0f, maxX);
    widget.rc.Y = Clamp(widget.rc.Y, 0.0f, maxY);
}

void ApplyOrientationResizeIfNeeded(SliderOrientation oldVolumeOrientation,
                                    SliderOrientation oldBatteryOrientation,
                                    bool oldSearchVertical,
                                    bool oldPersonalizationVertical) {
    if (oldVolumeOrientation != g_volumeWidgetOrientation) {
        g_widgets[WidgetVolume].rc = RectForSliderOrientation(
            g_widgets[WidgetVolume].rc, g_volumeWidgetOrientation);
        g_widgets[WidgetVolume].round = g_volumeWidgetOrientation == SliderOrientation::Round;
        ClampWidgetToDesktop(g_widgets[WidgetVolume]);
    }
    if (oldBatteryOrientation != g_batteryWidgetOrientation) {
        g_widgets[WidgetBattery].rc = RectForSliderOrientation(
            g_widgets[WidgetBattery].rc, g_batteryWidgetOrientation);
        g_widgets[WidgetBattery].round = g_batteryWidgetOrientation == SliderOrientation::Round;
        ClampWidgetToDesktop(g_widgets[WidgetBattery]);
    }
    if (oldSearchVertical != g_searchWidgetVertical) {
        g_widgets[WidgetSearch].rc = RectForOrientation(
            g_widgets[WidgetSearch].rc, g_searchWidgetVertical, 165.0f, kSearchVerticalWidth,
            kSmallButtonHeight);
        ClampWidgetToDesktop(g_widgets[WidgetSearch]);
    }
    if (oldPersonalizationVertical != g_personalizationWidgetVertical) {
        g_widgets[WidgetPersonalization].rc = RectForOrientation(
            g_widgets[WidgetPersonalization].rc, g_personalizationWidgetVertical, 165.0f, kSearchVerticalWidth,
            kSmallButtonHeight);
        ClampWidgetToDesktop(g_widgets[WidgetPersonalization]);
    }
}

// ── FIX B: LoadSettings — WhiteTint theme bug fixed ───────────────────
// Previously the "whiteTint" setting value was not explicitly handled,
// so it fell through to the g_palettes loop which does not contain it, and
// g_appearanceTheme silently stayed as LiquidGlass.  The else-if branch below
// corrects that.

void LoadSettings() {
    g_appearanceTheme = AppearanceTheme::IwinLight;
    g_volumeWidgetOrientation = SliderOrientation::Horizontal;
    g_batteryWidgetOrientation = SliderOrientation::Horizontal;
    g_searchWidgetVertical = false;
    g_personalizationWidgetVertical = false;
    g_calendarMode = CalendarMode::Month;
    g_clockStyle = ClockStyle::ClassicAnalog;
    for (int i = 0; i < WidgetCount; ++i) g_widgetEnabled[i] = true;
    ResetMaterialAccentColor();
    g_musicFolderPath[0] = L'\0';
    g_liquidGlassBlur = 80;
    g_liquidGlassRefraction = 0;
    g_liquidGlassUpdateRate = 0;
    g_calendarCornerRoundness = 34;
    g_clockCornerRoundness = 34;
    g_musicCornerRoundness = 34;

    PCWSTR theme = Wh_GetStringSetting(L"appearanceTheme");
    if (theme) {
        if (_wcsicmp(theme, L"liquidGlass") == 0) {
            g_appearanceTheme = AppearanceTheme::LiquidGlass;
        } else if (_wcsicmp(theme, L"whiteTint") == 0 ||
                   _wcsicmp(theme, L"whiteTransparent") == 0) {
            // FIX B: was missing — caused White Tint to silently stay
            // as LiquidGlass because it is not in the g_palettes array.
            g_appearanceTheme = AppearanceTheme::WhiteTint;
        } else if (_wcsicmp(theme, L"iwinLight") == 0 ||
                   _wcsicmp(theme, L"jonaOSLight") == 0) {
            g_appearanceTheme = AppearanceTheme::IwinLight;
        } else if (_wcsicmp(theme, L"iwinDark") == 0 ||
                   _wcsicmp(theme, L"jonaOSDark") == 0) {
            g_appearanceTheme = AppearanceTheme::IwinDark;
        } else if (_wcsicmp(theme, L"acrylicTranslucent") == 0) {
            g_appearanceTheme = AppearanceTheme::Acrylic;
        } else if (_wcsicmp(theme, L"banana") == 0) {
            g_appearanceTheme = AppearanceTheme::Yellow;
        } else if (_wcsicmp(theme, L"monochrome") == 0) {
            g_appearanceTheme = AppearanceTheme::BlackWhite;
        } else if (_wcsicmp(theme, L"altmonochrome") == 0) {
            g_appearanceTheme = AppearanceTheme::Altblackwhite;
        } else if (_wcsicmp(theme, L"honeyDawn") == 0) {
            g_appearanceTheme = AppearanceTheme::Dawn;
        } else if (_wcsicmp(theme, L"pink") == 0) {
            g_appearanceTheme = AppearanceTheme::Flamingo;
        } else if (_wcsicmp(theme, L"charcoalCream") == 0) {
            g_appearanceTheme = AppearanceTheme::Charcoal;
        } else if (_wcsicmp(theme, L"crimsomBlush") == 0) {
            g_appearanceTheme = AppearanceTheme::Crimsom;
        } else if (_wcsicmp(theme, L"deepTeal") == 0) {
            g_appearanceTheme = AppearanceTheme::Teal;
        } else if (_wcsicmp(theme, L"oceanSand") == 0) {
            g_appearanceTheme = AppearanceTheme::DeepBlue;
        } else if (_wcsicmp(theme, L"indigoMist") == 0) {
            g_appearanceTheme = AppearanceTheme::Indigo;
        } else if (_wcsicmp(theme, L"spruceMist") == 0) {
            g_appearanceTheme = AppearanceTheme::Spruce;
        } else if (_wcsicmp(theme, L"forestSage") == 0) {
            g_appearanceTheme = AppearanceTheme::Army;
        } else {
            for (const ThemePalette& palette : g_palettes) {
                if (_wcsicmp(theme, palette.settingValue) == 0) {
                    g_appearanceTheme = palette.theme;
                    break;
                }
            }
        }
        Wh_FreeStringSetting(theme);
    }

    g_liquidGlassBlur = ReadBoundedIntSetting(L"liquidGlassBlur", 80, 0, 100);
    g_liquidGlassRefraction = ReadBoundedIntSetting(L"liquidGlassRefraction", 0, 0, 100);
    g_liquidGlassUpdateRate = ReadBoundedIntSetting(L"liquidGlassUpdateRate", 0, 0, 20);
    g_calendarCornerRoundness = ReadBoundedIntSetting(L"calendarCornerRoundness", 34, 0, 80);
    g_clockCornerRoundness = ReadBoundedIntSetting(L"clockCornerRoundness", 34, 0, 80);
    g_musicCornerRoundness = ReadBoundedIntSetting(L"musicCornerRoundness", 34, 0, 80);

    g_volumeWidgetOrientation     = ReadSliderOrientationSetting(L"volumeWidgetOrientation");
    g_batteryWidgetOrientation    = ReadSliderOrientationSetting(L"batteryWidgetOrientation");
    g_searchWidgetVertical        = ReadVerticalOrientationSetting(L"searchWidgetOrientation");
    g_personalizationWidgetVertical = ReadVerticalOrientationSetting(L"personalizationWidgetOrientation");
    g_widgets[WidgetVolume].round = g_volumeWidgetOrientation == SliderOrientation::Round;
    g_widgets[WidgetBattery].round = g_batteryWidgetOrientation == SliderOrientation::Round;

    PCWSTR calendarMode = Wh_GetStringSetting(L"calendarMode");
    if (calendarMode) {
        if (wcscmp(calendarMode, L"day") == 0) {
            g_calendarMode = CalendarMode::Day;
        }
        Wh_FreeStringSetting(calendarMode);
    }

    PCWSTR clockStyle = Wh_GetStringSetting(L"clockStyle");
    if (clockStyle) {
        if (wcscmp(clockStyle, L"flip") == 0) {
            g_clockStyle = ClockStyle::Flip;
        } else if (wcscmp(clockStyle, L"roman") == 0) {
            g_clockStyle = ClockStyle::Roman;
        } else if (wcscmp(clockStyle, L"classicAnalog") == 0) {
            g_clockStyle = ClockStyle::ClassicAnalog;
        }
        Wh_FreeStringSetting(clockStyle);
    }

    g_widgetEnabled[WidgetCalendar]        = ReadBoolSetting(L"showCalendar", true);
    g_widgetEnabled[WidgetClock]           = ReadBoolSetting(L"showClock", true);
    g_widgetEnabled[WidgetMusic]           = ReadBoolSetting(L"showMusic", true);
    g_widgetEnabled[WidgetVolume]          = ReadBoolSetting(L"showVolume", true);
    g_widgetEnabled[WidgetBattery]         = ReadBoolSetting(L"showBattery", true);
    g_widgetEnabled[WidgetSearch]          = ReadBoolSetting(L"showSearch", true);
    g_widgetEnabled[WidgetPersonalization] = ReadBoolSetting(L"showPersonalization", true);
    g_widgetEnabled[WidgetWifi]            = ReadBoolSetting(L"showWifi", true);
    g_widgetEnabled[WidgetHotspot]         = ReadBoolSetting(L"showHotspot", true);
    g_widgetEnabled[WidgetBluetooth]       = ReadBoolSetting(L"showBluetooth", true);
    g_widgetEnabled[WidgetMode]            = ReadBoolSetting(L"showMode", true);

    PCWSTR materialCustomColor = Wh_GetStringSetting(L"materialCustomColor");
    if (materialCustomColor) {
        BYTE r = 0, g = 0, b = 0;
        if (ParseMaterialAccentColor(materialCustomColor, &r, &g, &b)) {
            g_materialAccentR = r;
            g_materialAccentG = g;
            g_materialAccentB = b;
        }
        Wh_FreeStringSetting(materialCustomColor);
    }

    PCWSTR musicFolderPath = Wh_GetStringSetting(L"musicFolderPath");
    if (musicFolderPath) {
        CopyTrimmedPathSetting(musicFolderPath, g_musicFolderPath, ARRAYSIZE(g_musicFolderPath));
        Wh_FreeStringSetting(musicFolderPath);
    }
}

void SaveWidgetPositions() {
    for (const Widget& widget : g_widgets) {
        if (!IsWidgetEnabled(widget.id)) continue;
        wchar_t key[32];
        // Version the four shortcut positions: 7.3 changed these widgets from
        // 80px round controls to 160px pills, so their old coordinates overlap.
        if (widget.id >= WidgetWifi && widget.id <= WidgetMode)
            swprintf_s(key, L"widgetPosition%d_v2", widget.id);
        else
            swprintf_s(key, L"widgetPosition%d", widget.id);
        wchar_t value[64];
        swprintf_s(value, L"%.2f,%.2f", widget.rc.X, widget.rc.Y);
        Wh_SetStringValue(key, value);
    }
}

void LoadWidgetPositions() {
    for (Widget& widget : g_widgets) {
        wchar_t key[32];
        if (widget.id >= WidgetWifi && widget.id <= WidgetMode)
            swprintf_s(key, L"widgetPosition%d_v2", widget.id);
        else
            swprintf_s(key, L"widgetPosition%d", widget.id);
        wchar_t value[64];
        size_t read = Wh_GetStringValue(key, value, ARRAYSIZE(value));
        if (read == 0) continue;
        float x, y;
        if (swscanf_s(value, L"%f,%f", &x, &y) == 2) {
            widget.rc.X = x;
            widget.rc.Y = y;
            if (IsWidgetEnabled(widget.id)) ClampWidgetToDesktop(widget);
        }
    }
}

bool PtInWidget(const Widget& widget, PointF pt) {
    if (!PtInRectF(widget.rc, pt)) return false;
    if (IsWidgetRoundMeter(widget.id)) {
        const float cx = widget.rc.X + widget.rc.Width  / 2.0f;
        const float cy = widget.rc.Y + widget.rc.Height / 2.0f;
        const float dx = pt.X - cx;
        const float dy = pt.Y - cy;
        const float distance = std::sqrt(dx * dx + dy * dy);
        const float outerRadius = std::min(widget.rc.Width, widget.rc.Height) / 2.0f;
        return distance <= outerRadius;
    }
    if (!widget.round) return true;
    const float cx = widget.rc.X + widget.rc.Width  / 2.0f;
    const float cy = widget.rc.Y + widget.rc.Height / 2.0f;
    const float rx = widget.rc.Width  / 2.0f;
    const float ry = widget.rc.Height / 2.0f;
    const float dx = (pt.X - cx) / rx;
    const float dy = (pt.Y - cy) / ry;
    return dx * dx + dy * dy <= 1.0f;
}

int HitTestWidget(PointF pt) {
    for (int i = WidgetCount - 1; i >= 0; --i) {
        if (!IsWidgetEnabled(g_widgets[i].id)) continue;
        if (PtInWidget(g_widgets[i], pt)) return i;
    }
    return -1;
}

RectF VolumeSliderRect() {
    const Widget& widget = g_widgets[WidgetVolume];
    RectF rc = widget.rc;
    const SliderOrientation orientation = g_volumeWidgetOrientation;
    if (orientation == SliderOrientation::Round) {
        return rc;
    }
    const float shellPadding = 2.0f / RenderScale();
    float thickness = kSliderShellThickness;
    if (orientation == SliderOrientation::Vertical) {
        thickness = std::min(thickness, std::max(1.0f, rc.Width - shellPadding * 2.0f));
        return RectF(rc.X + rc.Width / 2.0f - thickness / 2.0f, rc.Y + 32.0f,
                     thickness, rc.Height - 48.0f);
    }
    thickness = std::min(thickness, std::max(1.0f, rc.Height - shellPadding * 2.0f));
    return RectF(rc.X + 90, rc.Y + (rc.Height - thickness) / 2.0f,
                 std::max(40.0f, rc.Width - 110.0f), thickness);
}

RectF VolumeSliderIndicatorRect() {
    RectF shell = VolumeSliderRect();
    if (g_volumeWidgetOrientation == SliderOrientation::Round) {
        return shell;
    }
    const float thickness = kSliderIndicatorThickness;
    if (g_volumeWidgetOrientation == SliderOrientation::Vertical) {
        return RectF(shell.X + (shell.Width - thickness) / 2.0f, shell.Y,
                     thickness, shell.Height);
    }
    return RectF(shell.X, shell.Y + (shell.Height - thickness) / 2.0f,
                 shell.Width, thickness);
}

bool PtInVolumeSlider(PointF pt) {
    if (g_volumeWidgetOrientation == SliderOrientation::Round) {
        RectF rc = g_widgets[WidgetVolume].rc;
        if (!PtInRectF(rc, pt)) return false;
        const float cx = rc.X + rc.Width  / 2.0f;
        const float cy = rc.Y + rc.Height / 2.0f;
        const float dx = pt.X - cx;
        const float dy = pt.Y - cy;
        const float distance = std::sqrt(dx * dx + dy * dy);
        const float outerRadius = std::min(rc.Width, rc.Height) / 2.0f;
        const float half = kRoundMeterThickness / 2.0f;
        const float shellCenterRadius = outerRadius - half;
        const float innerRadius = std::max(0.0f, shellCenterRadius - half);
        const float outerIndicatorRadius = shellCenterRadius + half;
        return distance >= innerRadius && distance <= outerIndicatorRadius;
    }
    return PtInRectF(VolumeSliderRect(), pt);
}

bool PtInVolumeMuteButton(PointF pt) {
    if (!IsWidgetEnabled(WidgetVolume)) return false;
    RectF rc = g_widgets[WidgetVolume].rc;
    if (!PtInRectF(rc, pt)) return false;
    if (g_volumeWidgetOrientation == SliderOrientation::Round) {
        const float cx = rc.X + rc.Width / 2.0f;
        const float cy = rc.Y + rc.Height / 2.0f;
        const float dx = pt.X - cx;
        const float dy = pt.Y - cy;
        return dx * dx + dy * dy <= 28.0f * 28.0f;
    }
    if (g_volumeWidgetOrientation == SliderOrientation::Vertical) {
        return PtInRectF(RectF(rc.X, rc.Y, rc.Width, 36.0f), pt);
    }
    return PtInRectF(RectF(rc.X, rc.Y, 88.0f, rc.Height), pt);
}

bool PtInMusicPlayButton(PointF pt) {
    if (!IsWidgetEnabled(WidgetMusic)) return false;
    RectF rc = g_widgets[WidgetMusic].rc;
    const float px = rc.X + 82.5f;
    const float py = rc.Y + 125.0f;
    const float dx = pt.X - px;
    const float dy = pt.Y - py;
    return dx * dx + dy * dy <= 22.0f * 22.0f;
}

bool PtInMusicPreviousButton(PointF pt) {
    if (!IsWidgetEnabled(WidgetMusic)) return false;
    RectF rc = g_widgets[WidgetMusic].rc;
    const float px = rc.X + 35.0f;
    const float py = rc.Y + 125.0f;
    const float dx = pt.X - px;
    const float dy = pt.Y - py;
    return dx * dx + dy * dy <= 22.0f * 22.0f;
}

bool PtInMusicNextButton(PointF pt) {
    if (!IsWidgetEnabled(WidgetMusic)) return false;
    RectF rc = g_widgets[WidgetMusic].rc;
    const float px = rc.X + 130.0f;
    const float py = rc.Y + 125.0f;
    const float dx = pt.X - px;
    const float dy = pt.Y - py;
    return dx * dx + dy * dy <= 22.0f * 22.0f;
}

float VolumeLevelFromPoint(PointF pt, bool continuingDrag) {
    if (g_volumeWidgetOrientation == SliderOrientation::Round) {
        RectF rc = g_widgets[WidgetVolume].rc;
        const float cx = rc.X + rc.Width / 2.0f;
        const float cy = rc.Y + rc.Height / 2.0f;
        float degrees = std::atan2(pt.Y - cy, pt.X - cx) * 180.0f / 3.14159265358979323846f;
        degrees += 90.0f;
        if (degrees < 0.0f) degrees += 360.0f;
        float value = degrees / 360.0f;
        if (continuingDrag && std::fabs(value - g_volumeLevel) > 0.5f) {
            value = value > g_volumeLevel ? 0.0f : 1.0f;
        }
        return value;
    }
    RectF slider = VolumeSliderIndicatorRect();
    return g_volumeWidgetOrientation == SliderOrientation::Vertical
        ? 1.0f - (pt.Y - slider.Y) / slider.Height
        : (pt.X - slider.X) / slider.Width;
}

// ── Audio / battery COM helpers (unchanged from original) ─────────────────────

class VolumeEndpointCallback final : public IAudioEndpointVolumeCallback {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_refCount); }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG rc = InterlockedDecrement(&m_refCount);
        if (rc == 0) delete this;
        return rc;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** object) override {
        if (!object) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IAudioEndpointVolumeCallback)) {
            *object = static_cast<IAudioEndpointVolumeCallback*>(this);
            AddRef(); return S_OK;
        }
        *object = nullptr; return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA notify) override {
        if (notify) {
            float level = Clamp(notify->fMasterVolume, 0.0f, 1.0f);
            if (std::fabs(level - g_volumeLevel) > 0.001f) {
                g_volumeLevel = level;
                if (g_hwnd) PostMessageW(g_hwnd, kVolumeChangedMessage, 0, 0);
            }
        }
        return S_OK;
    }
private:
    volatile LONG m_refCount = 1;
};

class AudioNotificationClient final : public IMMNotificationClient {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_refCount); }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG rc = InterlockedDecrement(&m_refCount);
        if (rc == 0) delete this;
        return rc;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** object) override {
        if (!object) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IMMNotificationClient)) {
            *object = static_cast<IMMNotificationClient*>(this);
            AddRef(); return S_OK;
        }
        *object = nullptr; return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (flow == eRender && role == eConsole && g_hwnd)
            PostMessageW(g_hwnd, kAudioDeviceChangedMessage, 0, 0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
private:
    volatile LONG m_refCount = 1;
};

void ReleaseAudioEndpoint() {
    if (g_endpointVolume) {
        if (g_volumeCallback)
            g_endpointVolume->UnregisterControlChangeNotify(g_volumeCallback);
        g_endpointVolume->Release();
        g_endpointVolume = nullptr;
    }
    if (g_audioMeter) {
        g_audioMeter->Release();
        g_audioMeter = nullptr;
    }
    if (g_audioDevice) { g_audioDevice->Release(); g_audioDevice = nullptr; }
}

void ShutdownAudio() {
    ReleaseAudioEndpoint();
    if (g_audioEnumerator) {
        if (g_audioNotificationClient)
            g_audioEnumerator->UnregisterEndpointNotificationCallback(g_audioNotificationClient);
        g_audioEnumerator->Release();
        g_audioEnumerator = nullptr;
    }
    if (g_audioNotificationClient) { g_audioNotificationClient->Release(); g_audioNotificationClient = nullptr; }
    if (g_volumeCallback)          { g_volumeCallback->Release();          g_volumeCallback = nullptr; }
}

bool BindAudioEndpoint() {
    ReleaseAudioEndpoint();
    if (!g_audioEnumerator) {
        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                      __uuidof(IMMDeviceEnumerator),
                                      reinterpret_cast<void**>(&g_audioEnumerator));
        if (FAILED(hr)) return false;
    }
    HRESULT hr = g_audioEnumerator->GetDefaultAudioEndpoint(eRender, eConsole, &g_audioDevice);
    if (FAILED(hr)) return false;
    hr = g_audioDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                                 reinterpret_cast<void**>(&g_endpointVolume));
    if (FAILED(hr)) { ReleaseAudioEndpoint(); return false; }
    hr = g_audioDevice->Activate(__uuidof(IAudioMeterInformation), CLSCTX_ALL, nullptr,
                                 reinterpret_cast<void**>(&g_audioMeter));
    if (FAILED(hr)) g_audioMeter = nullptr;
    if (!g_volumeCallback) g_volumeCallback = new VolumeEndpointCallback();
    if (g_volumeCallback)  g_endpointVolume->RegisterControlChangeNotify(g_volumeCallback);
    return true;
}

void InitAudio() {
    if (!g_audioEnumerator) {
        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                      __uuidof(IMMDeviceEnumerator),
                                      reinterpret_cast<void**>(&g_audioEnumerator));
        if (FAILED(hr)) return;
    }
    if (!g_audioNotificationClient) {
        g_audioNotificationClient = new AudioNotificationClient();
        if (g_audioNotificationClient)
            g_audioEnumerator->RegisterEndpointNotificationCallback(g_audioNotificationClient);
    }
    BindAudioEndpoint();
}

void RefreshOutputDeviceName() {
    wcscpy_s(g_outputDeviceName, ARRAYSIZE(g_outputDeviceName), L"Output device");
    if (!g_audioDevice) return;

    IPropertyStore* properties = nullptr;
    if (FAILED(g_audioDevice->OpenPropertyStore(STGM_READ, &properties)) || !properties)
        return;

    PROPVARIANT value;
    PropVariantInit(&value);
    if (SUCCEEDED(properties->GetValue(kPkeyDeviceFriendlyName, &value)) &&
        value.vt == VT_LPWSTR && value.pwszVal && value.pwszVal[0]) {
        wcsncpy_s(g_outputDeviceName, ARRAYSIZE(g_outputDeviceName), value.pwszVal, _TRUNCATE);
    }
    PropVariantClear(&value);
    properties->Release();
}

bool RefreshVolume() {
    float oldLevel = g_volumeLevel;
    bool oldMuted = g_volumeMuted;
    wchar_t oldDevice[ARRAYSIZE(g_outputDeviceName)];
    wcscpy_s(oldDevice, ARRAYSIZE(oldDevice), g_outputDeviceName);

    if (!g_endpointVolume) BindAudioEndpoint();
    if (g_endpointVolume) {
        float level = 0.0f;
        if (SUCCEEDED(g_endpointVolume->GetMasterVolumeLevelScalar(&level)))
            g_volumeLevel = Clamp(level, 0.0f, 1.0f);
        BOOL muted = FALSE;
        if (SUCCEEDED(g_endpointVolume->GetMute(&muted)))
            g_volumeMuted = muted != FALSE;
    }
    RefreshOutputDeviceName();
    return std::fabs(oldLevel - g_volumeLevel) > 0.001f ||
           oldMuted != g_volumeMuted ||
           wcscmp(oldDevice, g_outputDeviceName) != 0;
}

void SetSystemVolume(float level) {
    level = Clamp(level, 0.0f, 1.0f);
    if (!g_endpointVolume) BindAudioEndpoint();
    if (g_endpointVolume) {
        g_endpointVolume->SetMasterVolumeLevelScalar(level, nullptr);
        if (level > 0.001f) g_endpointVolume->SetMute(FALSE, nullptr);
    }
    g_volumeLevel = level;
    if (level > 0.001f) g_volumeMuted = false;
}

void ToggleSystemMute() {
    if (!g_endpointVolume) BindAudioEndpoint();
    if (g_endpointVolume) {
        BOOL muted = FALSE;
        if (SUCCEEDED(g_endpointVolume->GetMute(&muted))) {
            g_endpointVolume->SetMute(!muted, nullptr);
            g_volumeMuted = !muted;
        }
    }
}

void OpenMusicFolder();
bool IsMusicFolderOpenInExplorer();
bool PlayAdjacentMusicFile(int direction);
bool RefreshMediaSessionState();
bool TryToggleMediaSessionPlayPause();

float NextMusicRandom01() {
    g_musicRandomSeed = g_musicRandomSeed * 1664525u + 1013904223u;
    return static_cast<float>((g_musicRandomSeed >> 8) & 0x00FFFFFFu) / 16777215.0f;
}

bool RefreshMusicVisualizer() {
    // Endpoint changes arrive through kAudioDeviceChangedMessage. Do not tear
    // down and recreate an unavailable endpoint every 80ms.
    float peak = 0.0f;
    const bool audioActive =
        g_audioMeter &&
        SUCCEEDED(g_audioMeter->GetPeakValue(&peak)) &&
        peak > 0.015f;
    const bool oldAudioActive = g_mediaAudioActive;
    g_mediaAudioActive = audioActive;
    const bool mediaSessionChanged = RefreshMediaSessionState();
    // A session is the authoritative control source. The audio meter remains
    // useful as a fallback for players that do not publish a media session.
    g_mediaControlAvailable = g_mediaControlAvailable || audioActive;
    if (audioActive) {
        wcscpy_s(g_mediaTitle, ARRAYSIZE(g_mediaTitle), L"Now playing");
        swprintf_s(g_mediaSubtitle, L"Media on %s", g_outputDeviceName);
    } else {
        g_mediaTitle[0] = L'\0';
        g_mediaSubtitle[0] = L'\0';
    }

    for (int i = 0; i < kMusicBarCount; ++i) {
        if (audioActive) {
            const float minimum = 14.0f + peak * 8.0f;
            const float maximum = 38.0f + peak * 40.0f;
            g_musicBarTargets[i] = minimum + NextMusicRandom01() * (maximum - minimum);
        } else {
            g_musicBarTargets[i] = kMusicRestHeights[i];
        }
    }

    bool changed = false;
    const float smoothing = audioActive ? 0.45f : 0.18f;
    for (int i = 0; i < kMusicBarCount; ++i) {
        const float oldHeight = g_musicBarHeights[i];
        g_musicBarHeights[i] += (g_musicBarTargets[i] - g_musicBarHeights[i]) * smoothing;
        if (std::fabs(g_musicBarHeights[i] - oldHeight) > 0.1f) changed = true;
    }
    return changed || oldAudioActive != audioActive || mediaSessionChanged;
}

void SendMediaVirtualKey(WORD key) {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = key;
    inputs[1] = inputs[0];
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

void HandleMusicPlayPause() {
    // Folder visibility is the first state of the Play button. Query the
    // actual Explorer windows every click: a cached "opened once" flag cannot
    // know that the user later closed the folder.
    if (!IsMusicFolderOpenInExplorer()) {
        OpenMusicFolder();
        return;
    }

    // Once the configured folder is open, Play works as the normal media
    // toggle: it pauses a playing session or resumes a paused one.
    if (TryToggleMediaSessionPlayPause()) {
        RefreshMusicVisualizer();
        return;
    }
    // Retain a fallback for media players which do not expose a GSMTC session.
    SendMediaVirtualKey(VK_MEDIA_PLAY_PAUSE);
}

void HandleMusicPrevious() {
    PlayAdjacentMusicFile(-1);
}

void HandleMusicNext() {
    PlayAdjacentMusicFile(1);
}

bool RefreshBattery() {
    float oldBatteryLevel     = g_batteryLevel;
    bool  oldOnBatteryCapable = g_onBatteryCapable;
    bool  oldCharging         = g_batteryCharging;
    bool  oldFull             = g_batteryFull;
    SYSTEM_POWER_STATUS status = {};
    if (GetSystemPowerStatus(&status)) {
        if (status.BatteryFlag == 128 || status.BatteryLifePercent == 255) {
            g_onBatteryCapable = false;
            g_batteryLevel = 1.0f;
            g_batteryCharging = false;
            g_batteryFull = false;
        } else {
            g_onBatteryCapable = true;
            g_batteryLevel = Clamp(status.BatteryLifePercent / 100.0f, 0.0f, 1.0f);
            g_batteryCharging = status.ACLineStatus == 1 && g_batteryLevel < 0.995f;
            g_batteryFull = status.ACLineStatus == 1 && g_batteryLevel >= 0.995f;
        }
    }
    return oldOnBatteryCapable != g_onBatteryCapable ||
           oldCharging != g_batteryCharging ||
           oldFull != g_batteryFull ||
           std::fabs(oldBatteryLevel - g_batteryLevel) > 0.001f;
}

LiveState QueryWifiState() {
    HANDLE wlan = nullptr;
    DWORD negotiated = 0;
    if (WlanOpenHandle(2, nullptr, &negotiated, &wlan) != ERROR_SUCCESS || !wlan)
        return LiveState::Unavailable;

    LiveState state = LiveState::Unavailable;
    PWLAN_INTERFACE_INFO_LIST interfaces = nullptr;
    if (WlanEnumInterfaces(wlan, nullptr, &interfaces) == ERROR_SUCCESS && interfaces) {
        if (interfaces->dwNumberOfItems == 0) {
            state = LiveState::Unavailable;
        } else {
            state = LiveState::Off;
            for (DWORD i = 0; i < interfaces->dwNumberOfItems; ++i) {
                const WLAN_INTERFACE_INFO& info = interfaces->InterfaceInfo[i];
                DWORD dataSize = 0;
                PVOID data = nullptr;
                WLAN_OPCODE_VALUE_TYPE valueType;
                bool radioOn = info.isState != wlan_interface_state_not_ready;
                if (WlanQueryInterface(wlan, &info.InterfaceGuid, wlan_intf_opcode_radio_state,
                                       nullptr, &dataSize, &data, &valueType) == ERROR_SUCCESS &&
                    data) {
                    PWLAN_RADIO_STATE radio = reinterpret_cast<PWLAN_RADIO_STATE>(data);
                    radioOn = false;
                    for (DWORD phy = 0; phy < radio->dwNumberOfPhys; ++phy) {
                        if (radio->PhyRadioState[phy].dot11SoftwareRadioState == dot11_radio_state_on &&
                            radio->PhyRadioState[phy].dot11HardwareRadioState == dot11_radio_state_on) {
                            radioOn = true;
                            break;
                        }
                    }
                    WlanFreeMemory(data);
                }
                if (radioOn) {
                    state = LiveState::On;
                    break;
                }
            }
        }
        WlanFreeMemory(interfaces);
    }
    WlanCloseHandle(wlan, nullptr);
    return state;
}

LiveState QueryBluetoothState() {
    BLUETOOTH_FIND_RADIO_PARAMS params = {};
    params.dwSize = sizeof(params);
    HANDLE radio = nullptr;
    HBLUETOOTH_RADIO_FIND find = BluetoothFindFirstRadio(&params, &radio);
    if (find) {
        if (radio) CloseHandle(radio);
        BluetoothFindRadioClose(find);
        return LiveState::On;
    }
    return GetLastError() == ERROR_NO_MORE_ITEMS ? LiveState::Off : LiveState::Unavailable;
}

LiveState QueryHotspotState() {
    ULONG size = 0;
    DWORD result = GetAdaptersAddresses(AF_UNSPEC, GAA_FLAG_INCLUDE_ALL_INTERFACES,
                                        nullptr, nullptr, &size);
    if (result != ERROR_BUFFER_OVERFLOW || size == 0) return LiveState::Unavailable;

    std::vector<BYTE> buffer(size);
    IP_ADAPTER_ADDRESSES* adapters =
        reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer.data());
    result = GetAdaptersAddresses(AF_UNSPEC, GAA_FLAG_INCLUDE_ALL_INTERFACES,
                                  nullptr, adapters, &size);
    if (result != ERROR_SUCCESS) return LiveState::Unavailable;

    bool sawHotspotAdapter = false;
    for (IP_ADAPTER_ADDRESSES* adapter = adapters; adapter; adapter = adapter->Next) {
        const wchar_t* name = adapter->FriendlyName;
        const wchar_t* desc = adapter->Description;
        const bool match =
            (name && (wcsstr(name, L"Wi-Fi Direct") || wcsstr(name, L"Mobile Hotspot"))) ||
            (desc && (wcsstr(desc, L"Wi-Fi Direct") || wcsstr(desc, L"Mobile Hotspot")));
        if (!match) continue;

        sawHotspotAdapter = true;
        // The virtual adapter only comes Up (with an IP such as 192.168.137.1)
        // while the hotspot is actually running.
        if (adapter->OperStatus == IfOperStatusUp && adapter->FirstUnicastAddress)
            return LiveState::On;
    }
    return sawHotspotAdapter ? LiveState::Off : LiveState::Unavailable;
}

void ShutdownMediaSessionManager() {
    g_mediaSessionManager = nullptr;
    g_mediaSessionApiAvailable = false;
    g_mediaSessionApiInitialized = false;
    g_mediaSessionAvailable = false;
    g_mediaSessionPlaying = false;
}

void InitMediaSessionManager() {
    if (g_mediaSessionApiInitialized) return;
    g_mediaSessionApiInitialized = true;

    try {
        using namespace winrt::Windows::Media::Control;
        g_mediaSessionManager = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
        g_mediaSessionApiAvailable = static_cast<bool>(g_mediaSessionManager);
    } catch (...) {
        // GSMTC is unavailable on older Windows releases or may be denied by
        // a player. The regular media-key fallback remains available.
    }
}

winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession
GetCurrentMediaSession() {
    if (!g_mediaSessionManager) return nullptr;
    try {
        return g_mediaSessionManager.GetCurrentSession();
    } catch (...) {
        return nullptr;
    }
}

bool GetActiveMediaSessionTitle(std::wstring* title) {
    title->clear();
    InitMediaSessionManager();
    const auto session = GetCurrentMediaSession();
    if (!session) return false;

    try {
        const auto properties = session.TryGetMediaPropertiesAsync().get();
        *title = properties.Title().c_str();
        return !title->empty();
    } catch (...) {
        return false;
    }
}

bool TryToggleMediaSessionPlayPause() {
    const auto session = GetCurrentMediaSession();
    if (!session) return false;
    try {
        return session.TryTogglePlayPauseAsync().get();
    } catch (...) {
        return false;
    }
}

bool RefreshMediaSessionState() {
    const bool oldAvailable = g_mediaSessionAvailable;
    const bool oldPlaying = g_mediaSessionPlaying;
    g_mediaSessionPlaying = false;
    bool hasSession = false;

    InitMediaSessionManager();
    const auto session = GetCurrentMediaSession();
    if (session) {
        hasSession = true;
        try {
            using namespace winrt::Windows::Media::Control;
            g_mediaSessionPlaying =
                session.GetPlaybackInfo().PlaybackStatus() ==
                GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
        } catch (...) {
            hasSession = false;
        }
    }
    g_mediaSessionAvailable = hasSession;
    return oldAvailable != g_mediaSessionAvailable || oldPlaying != g_mediaSessionPlaying;
}

constexpr wchar_t kPersonalizeKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

LiveState QueryDarkModeState() {
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kPersonalizeKey, 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS)
        return LiveState::Unavailable;

    DWORD value = 1;
    DWORD size = sizeof(value);
    DWORD type = 0;
    const LONG result = RegQueryValueExW(
        key, L"AppsUseLightTheme", nullptr, &type,
        reinterpret_cast<LPBYTE>(&value), &size);
    RegCloseKey(key);

    if (result == ERROR_FILE_NOT_FOUND) return LiveState::Off;  // Windows defaults to light.
    if (result != ERROR_SUCCESS || type != REG_DWORD) return LiveState::Unavailable;
    return value == 0 ? LiveState::On : LiveState::Off;
}

void BroadcastThemeChange() {
    // Notify every top-level window without waiting for each process to handle
    // the message. The previous SendMessageTimeout call could wait up to one
    // second, which made a Mode-widget toggle appear sluggish.
    SendNotifyMessageW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                       reinterpret_cast<LPARAM>(L"ImmersiveColorSet"));
}

void OpenUri(const wchar_t* uri);

void ToggleDarkMode() {
    const bool turnOn = QueryDarkModeState() != LiveState::On;
    const DWORD lightThemeValue = turnOn ? 0 : 1;  // 0 = dark, 1 = light

    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kPersonalizeKey, 0, KEY_SET_VALUE, &key) != ERROR_SUCCESS) {
        OpenUri(L"ms-settings:colors");
        return;
    }

    const LONG appsResult = RegSetValueExW(
        key, L"AppsUseLightTheme", 0, REG_DWORD,
        reinterpret_cast<const BYTE*>(&lightThemeValue), sizeof(lightThemeValue));
    const LONG systemResult = RegSetValueExW(
        key, L"SystemUsesLightTheme", 0, REG_DWORD,
        reinterpret_cast<const BYTE*>(&lightThemeValue), sizeof(lightThemeValue));
    RegCloseKey(key);

    if (appsResult != ERROR_SUCCESS || systemResult != ERROR_SUCCESS) {
        OpenUri(L"ms-settings:colors");
        return;
    }

    g_darkModeState = turnOn ? LiveState::On : LiveState::Off;
    BroadcastThemeChange();
}

bool RefreshSlowSystemStates() {
    bool changed = false;
    if (IsWidgetEnabled(WidgetWifi)) {
        const LiveState state = QueryWifiState();
        changed |= state != g_wifiState;
        g_wifiState = state;
    }
    if (IsWidgetEnabled(WidgetHotspot)) {
        const LiveState state = QueryHotspotState();
        changed |= state != g_hotspotState;
        g_hotspotState = state;
    }
    if (IsWidgetEnabled(WidgetBluetooth)) {
        const LiveState state = QueryBluetoothState();
        changed |= state != g_bluetoothState;
        g_bluetoothState = state;
    }
    return changed;
}

void OpenUri(const wchar_t* uri) {
    ShellExecuteW(nullptr, L"open", uri, nullptr, nullptr, SW_SHOWNORMAL);
}

bool TryOpenUri(const wchar_t* uri) {
    return reinterpret_cast<INT_PTR>(
               ShellExecuteW(nullptr, L"open", uri, nullptr, nullptr, SW_SHOWNORMAL)) > 32;
}

void OpenQuickSettingsDirect(const wchar_t* primaryUri,
                             const wchar_t* alternateUri,
                             const wchar_t* fallbackUri) {
    if (!TryOpenUri(primaryUri) &&
        (!alternateUri || !TryOpenUri(alternateUri)) &&
        fallbackUri) {
        OpenUri(fallbackUri);
    }
}

std::wstring ResolveMusicFolderPath() {
    if (g_musicFolderPath[0] != L'\0') {
        const DWORD attributes = GetFileAttributesW(g_musicFolderPath);
        if (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY))
            return g_musicFolderPath;
    }

    wchar_t defaultMusicFolder[MAX_PATH] = L"";
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_MYMUSIC, nullptr,
                                   SHGFP_TYPE_CURRENT, defaultMusicFolder))) {
        return defaultMusicFolder;
    }
    return std::wstring();
}

bool IsSupportedMusicMediaFile(const wchar_t* fileName) {
    const wchar_t* extension = wcsrchr(fileName, L'.');
    if (!extension) return false;
    static const wchar_t* const kSupportedExtensions[] = {
        L".mp3", L".wav", L".flac", L".aac", L".m4a", L".wma", L".ogg", L".opus",
        L".mp4", L".m4v", L".mkv", L".avi", L".mov", L".wmv", L".webm"
    };
    for (const wchar_t* supported : kSupportedExtensions) {
        if (_wcsicmp(extension, supported) == 0) return true;
    }
    return false;
}

const wchar_t* MusicFileName(const std::wstring& path) {
    const size_t separator = path.find_last_of(L"\\/");
    return separator == std::wstring::npos ? path.c_str() : path.c_str() + separator + 1;
}

std::wstring MusicFileTitle(const std::wstring& pathOrTitle) {
    const wchar_t* name = MusicFileName(pathOrTitle);
    std::wstring title(name);
    const size_t extension = title.find_last_of(L'.');
    if (extension != std::wstring::npos) title.erase(extension);
    return title;
}

std::wstring TrimTrailingSeparators(std::wstring path) {
    // Preserve a drive root such as C:\\ while making ordinary folder paths
    // compare identically whether the setting has a final slash or not.
    while (path.size() > 3 && (path.back() == L'\\' || path.back() == L'/'))
        path.pop_back();
    return path;
}

bool IsConfiguredMusicFolder(const std::wstring& explorerFolder,
                             const std::wstring& configuredFolder) {
    return _wcsicmp(TrimTrailingSeparators(explorerFolder).c_str(),
                    TrimTrailingSeparators(configuredFolder).c_str()) == 0;
}

// Do not cache this state. The user can close an Explorer window at any time,
// and the next Play-button click must reopen the configured folder.
bool IsMusicFolderOpenInExplorer() {
    const std::wstring configuredFolder = ResolveMusicFolderPath();
    if (configuredFolder.empty()) return false;

    IShellWindows* shellWindows = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&shellWindows)))) {
        return false;
    }

    bool isOpen = false;
    long windowCount = 0;
    shellWindows->get_Count(&windowCount);
    for (long index = 0; index < windowCount && !isOpen; ++index) {
        VARIANT itemIndex;
        VariantInit(&itemIndex);
        itemIndex.vt = VT_I4;
        itemIndex.lVal = index;

        IDispatch* dispatch = nullptr;
        IWebBrowserApp* browser = nullptr;
        IServiceProvider* serviceProvider = nullptr;
        IShellBrowser* shellBrowser = nullptr;
        IShellView* shellView = nullptr;
        IFolderView2* folderView = nullptr;
        IShellFolder* shellFolder = nullptr;
        IPersistFolder2* persistFolder = nullptr;
        PIDLIST_ABSOLUTE folderPidl = nullptr;

        do {
            if (FAILED(shellWindows->Item(itemIndex, &dispatch)) || !dispatch ||
                FAILED(dispatch->QueryInterface(IID_PPV_ARGS(&browser))) ||
                FAILED(browser->QueryInterface(IID_PPV_ARGS(&serviceProvider))) ||
                FAILED(serviceProvider->QueryService(SID_STopLevelBrowser,
                                                     IID_PPV_ARGS(&shellBrowser))) ||
                FAILED(shellBrowser->QueryActiveShellView(&shellView)) ||
                FAILED(shellView->QueryInterface(IID_PPV_ARGS(&folderView))) ||
                FAILED(folderView->GetFolder(IID_PPV_ARGS(&shellFolder))) ||
                FAILED(shellFolder->QueryInterface(IID_PPV_ARGS(&persistFolder))) ||
                FAILED(persistFolder->GetCurFolder(&folderPidl))) {
                break;
            }

            wchar_t explorerFolder[MAX_PATH] = L"";
            isOpen = SHGetPathFromIDListW(folderPidl, explorerFolder) &&
                     IsConfiguredMusicFolder(explorerFolder, configuredFolder);
        } while (false);

        if (folderPidl) CoTaskMemFree(folderPidl);
        if (persistFolder) persistFolder->Release();
        if (shellFolder) shellFolder->Release();
        if (folderView) folderView->Release();
        if (shellView) shellView->Release();
        if (shellBrowser) shellBrowser->Release();
        if (serviceProvider) serviceProvider->Release();
        if (browser) browser->Release();
        if (dispatch) dispatch->Release();
    }
    shellWindows->Release();
    return isOpen;
}

// Reads one *open File Explorer window* through its actual IFolderView2.
// IFolderView2::Item uses Explorer's displayed item index, so it retains the
// view's current sort column, direction, grouping, and manual arrangement.
bool AppendPlaylistFromExplorerView(IWebBrowserApp* browser,
                                    const std::wstring& configuredFolder) {
    IServiceProvider* serviceProvider = nullptr;
    IShellBrowser* shellBrowser = nullptr;
    IShellView* shellView = nullptr;
    IFolderView2* folderView = nullptr;
    IShellFolder* shellFolder = nullptr;
    IPersistFolder2* persistFolder = nullptr;
    PIDLIST_ABSOLUTE folderPidl = nullptr;
    bool success = false;

    do {
        if (FAILED(browser->QueryInterface(IID_PPV_ARGS(&serviceProvider))) ||
            FAILED(serviceProvider->QueryService(SID_STopLevelBrowser,
                                                 IID_PPV_ARGS(&shellBrowser))) ||
            FAILED(shellBrowser->QueryActiveShellView(&shellView)) ||
            FAILED(shellView->QueryInterface(IID_PPV_ARGS(&folderView))) ||
            FAILED(folderView->GetFolder(IID_PPV_ARGS(&shellFolder))) ||
            FAILED(shellFolder->QueryInterface(IID_PPV_ARGS(&persistFolder))) ||
            FAILED(persistFolder->GetCurFolder(&folderPidl))) {
            break;
        }

        wchar_t explorerFolder[MAX_PATH] = L"";
        if (!SHGetPathFromIDListW(folderPidl, explorerFolder) ||
            !IsConfiguredMusicFolder(explorerFolder, configuredFolder)) {
            break;
        }

        int itemCount = 0;
        if (FAILED(folderView->ItemCount(SVGIO_ALLVIEW, &itemCount)))
            break;

        for (int index = 0; index < itemCount; ++index) {
            PITEMID_CHILD childPidl = nullptr;
            if (FAILED(folderView->Item(index, &childPidl)) || !childPidl)
                continue;

            PIDLIST_ABSOLUTE absolutePidl = ILCombine(folderPidl, childPidl);
            CoTaskMemFree(childPidl);
            if (!absolutePidl)
                continue;

            wchar_t mediaPath[MAX_PATH] = L"";
            const bool isFile = SHGetPathFromIDListW(absolutePidl, mediaPath) &&
                                (GetFileAttributesW(mediaPath) & FILE_ATTRIBUTE_DIRECTORY) == 0;
            CoTaskMemFree(absolutePidl);
            if (isFile && IsSupportedMusicMediaFile(mediaPath))
                g_musicPlaylist.emplace_back(mediaPath);
        }
        success = !g_musicPlaylist.empty();
    } while (false);

cleanup:
    if (folderPidl) CoTaskMemFree(folderPidl);
    if (persistFolder) persistFolder->Release();
    if (shellFolder) shellFolder->Release();
    if (folderView) folderView->Release();
    if (shellView) shellView->Release();
    if (shellBrowser) shellBrowser->Release();
    if (serviceProvider) serviceProvider->Release();
    return success;
}

bool BuildMusicPlaylist() {
    const std::wstring folder = ResolveMusicFolderPath();
    g_musicPlaylist.clear();
    g_musicCurrentIndex = -1;
    if (folder.empty()) return false;

    IShellWindows* shellWindows = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&shellWindows)))) {
        return false;
    }

    long windowCount = 0;
    shellWindows->get_Count(&windowCount);
    for (long index = 0; index < windowCount; ++index) {
        VARIANT itemIndex;
        VariantInit(&itemIndex);
        itemIndex.vt = VT_I4;
        itemIndex.lVal = index;

        IDispatch* dispatch = nullptr;
        if (SUCCEEDED(shellWindows->Item(itemIndex, &dispatch)) && dispatch) {
            IWebBrowserApp* browser = nullptr;
            if (SUCCEEDED(dispatch->QueryInterface(IID_PPV_ARGS(&browser)))) {
                // Do not enumerate or sort the directory ourselves. This is
                // deliberately the exact item order supplied by Explorer.
                if (AppendPlaylistFromExplorerView(browser, folder)) {
                    browser->Release();
                    dispatch->Release();
                    break;
                }
                browser->Release();
            }
            dispatch->Release();
        }
    }
    shellWindows->Release();

    for (size_t i = 0; i < g_musicPlaylist.size(); ++i) {
        if (_wcsicmp(g_musicPlaylist[i].c_str(), g_musicCurrentPath.c_str()) == 0) {
            g_musicCurrentIndex = static_cast<int>(i);
            break;
        }
    }
    return !g_musicPlaylist.empty();
}

void UpdateMusicCurrentFileFromActiveSession() {
    std::wstring activeTitle;
    if (!GetActiveMediaSessionTitle(&activeTitle)) return;
    const std::wstring expectedTitle = MusicFileTitle(activeTitle);
    int matchingIndex = -1;
    for (size_t i = 0; i < g_musicPlaylist.size(); ++i) {
        if (_wcsicmp(MusicFileTitle(g_musicPlaylist[i]).c_str(), expectedTitle.c_str()) == 0) {
            // Do not guess when duplicate filenames would make the target
            // ambiguous; the last widget-launched file remains authoritative.
            if (matchingIndex >= 0) return;
            matchingIndex = static_cast<int>(i);
        }
    }
    if (matchingIndex >= 0) {
        g_musicCurrentIndex = matchingIndex;
        g_musicCurrentPath = g_musicPlaylist[matchingIndex];
    }
}

bool PlayAdjacentMusicFile(int direction) {
    if (!BuildMusicPlaylist()) {
        OpenMusicFolder();
        return false;
    }

    UpdateMusicCurrentFileFromActiveSession();
    const int count = static_cast<int>(g_musicPlaylist.size());
    int index = g_musicCurrentIndex;
    if (index < 0) {
        index = direction < 0 ? count - 1 : 0;
    } else {
        index = (index + direction + count) % count;
    }

    for (int attempt = 0; attempt < count; ++attempt) {
        const std::wstring& path = g_musicPlaylist[index];
        if (reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", path.c_str(),
                                                     nullptr, nullptr, SW_SHOWNORMAL)) > 32) {
            g_musicCurrentIndex = index;
            g_musicCurrentPath = path;
            return true;
        }
        index = (index + direction + count) % count;
    }
    return false;
}

void OpenMusicFolder() {
    const std::wstring folder = ResolveMusicFolderPath();
    if (!folder.empty() && TryOpenUri(folder.c_str())) return;
    ShellExecuteW(nullptr, L"open", L"explorer.exe", L"shell:My Music", nullptr, SW_SHOWNORMAL);
}

void OpenWindowsSearch() {
    INPUT inputs[4] = {};
    inputs[0].type = INPUT_KEYBOARD; inputs[0].ki.wVk = VK_LWIN;
    inputs[1].type = INPUT_KEYBOARD; inputs[1].ki.wVk = 'S';
    inputs[2].type = INPUT_KEYBOARD; inputs[2].ki.wVk = 'S'; inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[3].type = INPUT_KEYBOARD; inputs[3].ki.wVk = VK_LWIN; inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT));
}


// ── GDI+ drawing helpers ──────────────────────────────────────────────────────

void DrawRoundedRectangle(Graphics& g, const RectF& rc, float radius,
                           const Brush& brush, const Pen* pen = nullptr) {
    radius = std::max(0.0f, std::min(radius, std::min(rc.Width, rc.Height) / 2.0f));
    if (radius <= 0.0f) {
        g.FillRectangle(&brush, rc);
        if (pen) g.DrawRectangle(pen, rc);
        return;
    }
    GraphicsPath path;
    const float d = radius * 2.0f;
    path.AddArc(rc.X, rc.Y, d, d, 180, 90);
    path.AddArc(rc.X + rc.Width - d, rc.Y, d, d, 270, 90);
    path.AddArc(rc.X + rc.Width - d, rc.Y + rc.Height - d, d, d, 0, 90);
    path.AddArc(rc.X, rc.Y + rc.Height - d, d, d, 90, 90);
    path.CloseFigure();
    g.FillPath(&brush, &path);
    if (pen) g.DrawPath(pen, &path);
}

void FillEllipseF(Graphics& g, Brush* brush, float x, float y, float w, float h) {
    g.FillEllipse(brush, static_cast<REAL>(x), static_cast<REAL>(y),
                  static_cast<REAL>(w), static_cast<REAL>(h));
}

void DrawEllipseF(Graphics& g, Pen* pen, float x, float y, float w, float h) {
    g.DrawEllipse(pen, static_cast<REAL>(x), static_cast<REAL>(y),
                  static_cast<REAL>(w), static_cast<REAL>(h));
}

void DrawArcF(Graphics& g, Pen* pen, float x, float y, float w, float h,
               float startAngle, float sweepAngle) {
    g.DrawArc(pen, static_cast<REAL>(x), static_cast<REAL>(y),
              static_cast<REAL>(w), static_cast<REAL>(h),
              static_cast<REAL>(startAngle), static_cast<REAL>(sweepAngle));
}

// ── Glass / theme backgrounds ─────────────────────────────────────────────────

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

static UINT32 LiquidPixelAt(const std::vector<UINT32>& pixels, int width, int height, int x, int y) {
    x = std::max(0, std::min(width - 1, x));
    y = std::max(0, std::min(height - 1, y));
    return pixels[static_cast<size_t>(y) * width + x];
}

static void BoxBlurLiquidPixels(std::vector<UINT32>& pixels, std::vector<UINT32>& scratch,
                                int width, int height, int radius) {
    if (radius <= 0 || width < 2 || height < 2) return;
    radius = std::min(radius, 16);
    scratch.resize(pixels.size());
    for (int y = 0; y < height; ++y) {
        int b = 0, g = 0, r = 0, a = 0;
        for (int k = -radius; k <= radius; ++k) {
            UINT32 p = LiquidPixelAt(pixels, width, height, k, y);
            b += p & 0xff; g += (p >> 8) & 0xff; r += (p >> 16) & 0xff; a += (p >> 24) & 0xff;
        }
        const int count = radius * 2 + 1;
        for (int x = 0; x < width; ++x) {
            scratch[static_cast<size_t>(y) * width + x] = (UINT32(a / count) << 24) | (UINT32(r / count) << 16) |
                                                           (UINT32(g / count) << 8) | UINT32(b / count);
            UINT32 remove = LiquidPixelAt(pixels, width, height, x - radius, y);
            UINT32 add = LiquidPixelAt(pixels, width, height, x + radius + 1, y);
            b += int(add & 0xff) - int(remove & 0xff);
            g += int((add >> 8) & 0xff) - int((remove >> 8) & 0xff);
            r += int((add >> 16) & 0xff) - int((remove >> 16) & 0xff);
            a += int((add >> 24) & 0xff) - int((remove >> 24) & 0xff);
        }
    }
    for (int x = 0; x < width; ++x) {
        int b = 0, g = 0, r = 0, a = 0;
        for (int k = -radius; k <= radius; ++k) {
            UINT32 p = LiquidPixelAt(scratch, width, height, x, k);
            b += p & 0xff; g += (p >> 8) & 0xff; r += (p >> 16) & 0xff; a += (p >> 24) & 0xff;
        }
        const int count = radius * 2 + 1;
        for (int y = 0; y < height; ++y) {
            pixels[static_cast<size_t>(y) * width + x] = (UINT32(a / count) << 24) | (UINT32(r / count) << 16) |
                                                         (UINT32(g / count) << 8) | UINT32(b / count);
            UINT32 remove = LiquidPixelAt(scratch, width, height, x, y - radius);
            UINT32 add = LiquidPixelAt(scratch, width, height, x, y + radius + 1);
            b += int(add & 0xff) - int(remove & 0xff);
            g += int((add >> 8) & 0xff) - int((remove >> 8) & 0xff);
            r += int((add >> 16) & 0xff) - int((remove >> 16) & 0xff);
            a += int((add >> 24) & 0xff) - int((remove >> 24) & 0xff);
        }
    }
}

static void BuildLiquidGlassFrame(const Widget& widget, int padding,
                                  int widgetWidth, int widgetHeight, LiquidGlassFrame& out) {
    out.softened = out.captured;
    BoxBlurLiquidPixels(out.softened, out.blurScratch, out.captureWidth, out.captureHeight,
                         g_liquidGlassBlur * 12 / 100);
    out.pixels.resize(static_cast<size_t>(widgetWidth) * widgetHeight);
    if (g_liquidGlassRefraction == 0) {
        for (int y = 0; y < widgetHeight; ++y)
            for (int x = 0; x < widgetWidth; ++x)
                out.pixels[static_cast<size_t>(y) * widgetWidth + x] =
                    LiquidPixelAt(out.softened, out.captureWidth, out.captureHeight, padding + x, padding + y);
        out.width = widgetWidth;
        out.height = widgetHeight;
        out.valid = true;
        return;
    }
    const float band = std::max(2.0f, std::min(widgetWidth, widgetHeight) * 0.42f);
    const float strength = std::min(48.0f, band * g_liquidGlassRefraction / 100.0f * 1.35f);
    for (int y = 0; y < widgetHeight; ++y) {
        for (int x = 0; x < widgetWidth; ++x) {
            float nx = 0.0f, ny = 0.0f, edgeDistance = 0.0f;
            if (widget.round) {
                float dx = x + 0.5f - widgetWidth * 0.5f;
                float dy = y + 0.5f - widgetHeight * 0.5f;
                float len = std::sqrt(dx * dx + dy * dy);
                nx = len > 0.01f ? dx / len : 0.0f;
                ny = len > 0.01f ? dy / len : -1.0f;
                edgeDistance = std::min(widgetWidth, widgetHeight) * 0.5f - len;
            } else {
                float left = static_cast<float>(x), right = static_cast<float>(widgetWidth - 1 - x);
                float top = static_cast<float>(y), bottom = static_cast<float>(widgetHeight - 1 - y);
                edgeDistance = std::min(std::min(left, right), std::min(top, bottom));
                if (edgeDistance == left) nx = -1.0f;
                else if (edgeDistance == right) nx = 1.0f;
                else if (edgeDistance == top) ny = -1.0f;
                else ny = 1.0f;
            }
            float t = std::max(0.0f, std::min(1.0f, 1.0f - edgeDistance / band));
            float offset = strength * t * t;
            int sx = static_cast<int>(std::lround(padding + x + nx * offset));
            int sy = static_cast<int>(std::lround(padding + y + ny * offset));
            out.pixels[static_cast<size_t>(y) * widgetWidth + x] =
                LiquidPixelAt(out.softened, out.captureWidth, out.captureHeight, sx, sy);
        }
    }
    out.width = widgetWidth;
    out.height = widgetHeight;
    out.valid = true;
}

static bool EnsureLiquidCaptureSurface(LiquidGlassFrame& frame, HDC screen, int width, int height) {
    if (frame.captureDc && frame.captureBitmap && frame.captureWidth == width && frame.captureHeight == height)
        return true;
    if (frame.captureDc) {
        if (frame.oldCaptureBitmap) SelectObject(frame.captureDc, frame.oldCaptureBitmap);
        if (frame.captureBitmap) DeleteObject(frame.captureBitmap);
        DeleteDC(frame.captureDc);
        frame.captureDc = nullptr;
    }
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bi.bmiHeader.biWidth = width; bi.bmiHeader.biHeight = -height;
    bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    frame.captureDc = CreateCompatibleDC(screen);
    frame.captureBitmap = frame.captureDc ? CreateDIBSection(frame.captureDc, &bi, DIB_RGB_COLORS,
                                                               &frame.captureBits, nullptr, 0) : nullptr;
    if (!frame.captureBitmap) {
        if (frame.captureDc) DeleteDC(frame.captureDc);
        frame.captureDc = nullptr;
        return false;
    }
    frame.oldCaptureBitmap = SelectObject(frame.captureDc, frame.captureBitmap);
    frame.captureWidth = width;
    frame.captureHeight = height;
    frame.capturedHash = 0;
    frame.valid = false;
    return true;
}

static UINT64 LiquidCaptureHash(const UINT32* pixels, size_t count, int width, int height) {
    UINT64 hash = 1469598103934665603ULL ^ (UINT64(width) << 32) ^ UINT64(height);
    // Sampling keeps comparison cheap; desktop wallpaper changes affect many
    // samples while animation-heavy sources still refresh at the selected rate.
    for (size_t i = 0; i < count; i += 8) hash = (hash ^ (pixels[i] | 0xff000000u)) * 1099511628211ULL;
    return hash;
}

static bool CaptureLiquidGlassFrame(int onlyWidget = -1) {
    if (!g_hwnd || !IsLiquidGlassTheme()) return false;
    // This prevents the layered overlay from appearing in its own BitBlt. It
    // is available on current Windows 10/11; failure intentionally leaves the
    // prior transparent Liquid Glass fallback in place.
    if (!SetWindowDisplayAffinity(g_hwnd, WDA_EXCLUDEFROMCAPTURE)) {
        g_liquidGlassCaptureAvailable = false;
        for (auto& frame : g_liquidGlassFrames) frame.valid = false;
        return false;
    }
    HDC screen = GetDC(nullptr);
    if (!screen) { SetWindowDisplayAffinity(g_hwnd, WDA_NONE); return false; }
    RECT work = DesktopWorkArea();
    const float scale = RenderScale();
    struct PendingFrame { const Widget* widget; LiquidGlassFrame* frame; int pad, width, height; };
    std::vector<PendingFrame> pending;
    bool any = false, changed = false;
    for (const Widget& widget : g_widgets) {
        if (!IsWidgetEnabled(widget.id)) continue;
        if (onlyWidget >= 0 && widget.id != onlyWidget) continue;
        int ww = std::max(1, static_cast<int>(std::ceil(widget.rc.Width * scale)));
        int wh = std::max(1, static_cast<int>(std::ceil(widget.rc.Height * scale)));
        int pad = std::max(12, std::min(64, static_cast<int>(std::ceil((18.0f + g_liquidGlassRefraction * 0.45f) * scale))));
        int cw = ww + pad * 2, ch = wh + pad * 2;
        LiquidGlassFrame& frame = g_liquidGlassFrames[widget.id];
        if (!EnsureLiquidCaptureSurface(frame, screen, cw, ch)) continue;
        int sx = work.left + static_cast<int>(std::floor(widget.rc.X * scale)) - pad;
        int sy = work.top + static_cast<int>(std::floor(widget.rc.Y * scale)) - pad;
        if (BitBlt(frame.captureDc, 0, 0, cw, ch, screen, sx, sy, SRCCOPY)) {
            const UINT32* source = static_cast<const UINT32*>(frame.captureBits);
            const size_t pixelCount = static_cast<size_t>(cw) * ch;
            const UINT64 hash = LiquidCaptureHash(source, pixelCount, cw, ch);
            if (hash != frame.capturedHash || !frame.valid || frame.width != ww || frame.height != wh) {
                frame.captured.resize(pixelCount);
                for (size_t i = 0; i < pixelCount; ++i) frame.captured[i] = source[i] | 0xff000000u;
                frame.capturedHash = hash;
                pending.push_back({&widget, &frame, pad, ww, wh});
            }
            any = true;
        }
    }
    ReleaseDC(nullptr, screen);
    // The overlay is hidden from capture only for the BitBlt batch above.
    // Hashing, blur, refraction and presentation happen after it is visible.
    SetWindowDisplayAffinity(g_hwnd, WDA_NONE);
    for (const PendingFrame& item : pending) {
        BuildLiquidGlassFrame(*item.widget, item.pad, item.width, item.height, *item.frame);
        changed = true;
    }
    g_liquidGlassCaptureAvailable = any;
    return changed;
}

static void DrawLiquidGlassBackdrop(Graphics& g, const Widget& widget) {
    const LiquidGlassFrame& frame = g_liquidGlassFrames[widget.id];
    if (!g_liquidGlassCaptureAvailable || !frame.valid || frame.width < 1 || frame.height < 1) return;
    Bitmap image(frame.width, frame.height, frame.width * 4, PixelFormat32bppPARGB,
                 reinterpret_cast<BYTE*>(const_cast<UINT32*>(frame.pixels.data())));
    GraphicsPath clip;
    if (widget.round) clip.AddEllipse(widget.rc);
    else {
        float radius = WidgetCornerRadius(widget);
        if (radius <= 0.0f) {
            clip.AddRectangle(widget.rc);
        } else {
            float d = radius * 2.0f;
            clip.AddArc(widget.rc.X, widget.rc.Y, d, d, 180, 90);
            clip.AddArc(widget.rc.X + widget.rc.Width - d, widget.rc.Y, d, d, 270, 90);
            clip.AddArc(widget.rc.X + widget.rc.Width - d, widget.rc.Y + widget.rc.Height - d, d, d, 0, 90);
            clip.AddArc(widget.rc.X, widget.rc.Y + widget.rc.Height - d, d, d, 90, 90);
        }
        clip.CloseFigure();
    }
    GraphicsState state = g.Save();
    g.SetClip(&clip);
    g.DrawImage(&image, widget.rc);
    g.Restore(state);
}

void DrawLiquidGlass(Graphics& g, const Widget& widget) {
    DrawLiquidGlassBackdrop(g, widget);
    SolidBrush noBackdrop(Color(1, 255, 255, 255));
    SolidBrush topSheen(Color(18, 255, 255, 255));
    Pen outerEdge(Color(170, 255, 255, 255), 1.25f);
    Pen innerEdge(Color(70,  255, 255, 255), 1.0f);
    Pen coolEdge(MaterialAccentColor(45), 1.0f);
    Pen topGlint(Color(120, 255, 255, 255), 1.0f);

    if (widget.round) {
        g.FillEllipse(&noBackdrop, widget.rc);
        g.DrawEllipse(&outerEdge,  widget.rc);
        RectF innerRc = Deflate(widget.rc, 3, 3);
        g.DrawEllipse(&innerEdge, innerRc);
        RectF glintRc = Deflate(widget.rc, 7, 7);
        DrawArcF(g, &topGlint, glintRc.X, glintRc.Y, glintRc.Width, glintRc.Height, 215.0f, 95.0f);
        DrawArcF(g, &coolEdge, glintRc.X, glintRc.Y, glintRc.Width, glintRc.Height,  35.0f, 105.0f);
        return;
    }
    const float cornerRadius = WidgetCornerRadius(widget);
    DrawRoundedRectangle(g, widget.rc, cornerRadius, noBackdrop, &outerEdge);
    DrawRoundedRectangle(g, Deflate(widget.rc, 3, 3), std::max(0.0f, cornerRadius - 3.0f), noBackdrop, &innerEdge);
    RectF sheenRc = Deflate(widget.rc, 5, 5);
    sheenRc.Height = std::min(28.0f, sheenRc.Height * 0.45f);
    DrawRoundedRectangle(g, sheenRc, std::min(14.0f, sheenRc.Height / 2.0f), topSheen);
    g.DrawLine(&topGlint, widget.rc.X + 20.0f, widget.rc.Y + 2.0f,
               widget.rc.X + widget.rc.Width - 20.0f, widget.rc.Y + 2.0f);
    g.DrawLine(&coolEdge, widget.rc.X + 12.0f, widget.rc.Y + widget.rc.Height - 2.0f,
               widget.rc.X + widget.rc.Width - 12.0f, widget.rc.Y + widget.rc.Height - 2.0f);
}

void DrawGlass(Graphics& g, const Widget& widget) {
    if (IsLiquidGlassTheme()) { DrawLiquidGlass(g, widget); return; }
    if (IsWidgetRoundMeter(widget.id)) return;

    // ── Iwin themes: every widget has its own frame colour ─────────────
    {
        const IwinPalette* jp = CurrentIwinPalette();
        if (jp) {
            Color frameColor;
            switch (widget.id) {
                case WidgetCalendar:        frameColor = jp->calBody;              break;
                case WidgetClock:           frameColor = jp->clockFrame;           break;
                case WidgetMusic:           frameColor = jp->musicFrame;           break;
                case WidgetVolume:          frameColor = jp->volumeFrame;          break;
                case WidgetBattery:         frameColor = jp->batteryFrame;         break;
                case WidgetSearch:          frameColor = jp->searchFrame;          break;
                case WidgetPersonalization: frameColor = jp->personalizationFrame; break;
                case WidgetWifi:            frameColor = jp->wifiFrame;            break;
                case WidgetHotspot:         frameColor = jp->hotspotFrame;         break;
                case WidgetBluetooth:       frameColor = jp->bluetoothFrame;       break;
                case WidgetMode:            frameColor = jp->personalizationFrame; break;
                default:                    frameColor = Color(255,0xE5,0xE5,0xEA); break;
            }
            SolidBrush fill(frameColor);
            const float cornerRadius = WidgetCornerRadius(widget);
            if (widget.round) {
                g.FillEllipse(&fill, widget.rc);
            } else {
                DrawRoundedRectangle(g, widget.rc, cornerRadius, fill);
            }
            // Calendar also needs a distinct header bar on top
            if (widget.id == WidgetCalendar) {
                SolidBrush ribbon(jp->calHeader);
                RectF ribbonRc(widget.rc.X, widget.rc.Y, widget.rc.Width, 40.0f);
                const float headerRadius = std::min(WidgetCornerRadius(widget), ribbonRc.Height / 2.0f);
                DrawRoundedRectangle(g, ribbonRc, headerRadius, ribbon);
                g.FillRectangle(&ribbon, ribbonRc.X, ribbonRc.Y + headerRadius,
                                ribbonRc.Width, ribbonRc.Height - headerRadius);
            }
            return;
        }
    }

    const ThemePalette* theme = CurrentTheme();
    if (theme) {
        SolidBrush fill(widget.id == WidgetCalendar ? theme->body : theme->accent);
        if (widget.round) g.FillEllipse(&fill, widget.rc);
        else DrawRoundedRectangle(g, widget.rc,
                                  WidgetCornerRadius(widget),
                                  fill);
        if (widget.id == WidgetCalendar) {
            SolidBrush ribbon(MaterialThemeHeaderColor(theme));
            RectF ribbonRc(widget.rc.X, widget.rc.Y, widget.rc.Width, 40.0f);
            const float headerRadius = std::min(WidgetCornerRadius(widget), ribbonRc.Height / 2.0f);
            DrawRoundedRectangle(g, ribbonRc, headerRadius, ribbon);
            g.FillRectangle(&ribbon, ribbonRc.X, ribbonRc.Y + headerRadius,
                            ribbonRc.Width, ribbonRc.Height - headerRadius);
        }
        return;
    }
    // WhiteTint path
    SolidBrush glass(Color(112, 255, 255, 255));
    Pen edge(Color(165, 255, 255, 255), 1.2f);
    Pen inner(Color(55,  255, 255, 255), 1.0f);
    if (widget.round) {
        g.FillEllipse(&glass, widget.rc);
        g.DrawEllipse(&edge,  widget.rc);
        RectF innerRc = Deflate(widget.rc, 3, 3);
        g.DrawEllipse(&inner, innerRc);
    } else {
        const float cornerRadius = WidgetCornerRadius(widget);
        DrawRoundedRectangle(g, widget.rc, cornerRadius, glass, &edge);
        SolidBrush sheen(Color(20, 255, 255, 255));
        DrawRoundedRectangle(g, Deflate(widget.rc, 3, 3), std::max(0.0f, cornerRadius - 3.0f), sheen, &inner);
    }
}

void DrawAcrylicGrain(Graphics& g, const Widget& widget) {
    if (g_appearanceTheme != AppearanceTheme::Acrylic) return;
    if (IsWidgetRoundMeter(widget.id)) return;
    GraphicsPath clipPath;
    if (widget.round) {
        clipPath.AddEllipse(widget.rc);
    } else {
        const float d = IsPillShortcut(widget.id) ? widget.rc.Height : 36.0f;
        RectF rc = widget.rc;
        clipPath.AddArc(rc.X, rc.Y, d, d, 180, 90);
        clipPath.AddArc(rc.X + rc.Width - d, rc.Y, d, d, 270, 90);
        clipPath.AddArc(rc.X + rc.Width - d, rc.Y + rc.Height - d, d, d, 0, 90);
        clipPath.AddArc(rc.X, rc.Y + rc.Height - d, d, d, 90, 90);
        clipPath.CloseFigure();
    }
    Region clipRegion(&clipPath);
    g.SetClip(&clipRegion);
    SolidBrush lightSpeckle(Color(16, 255, 255, 255));
    SolidBrush darkSpeckle(Color(12, 0, 0, 0));
    const int left   = static_cast<int>(widget.rc.X);
    const int top    = static_cast<int>(widget.rc.Y);
    const int right  = static_cast<int>(widget.rc.X + widget.rc.Width);
    const int bottom = static_cast<int>(widget.rc.Y + widget.rc.Height);
    for (int y = top; y < bottom; y += 3) {
        for (int x = left; x < right; x += 3) {
            unsigned int h = static_cast<unsigned int>(x) * 374761393u +
                             static_cast<unsigned int>(y) * 668265263u;
            h = (h ^ (h >> 13)) * 1274126177u;
            h ^= (h >> 16);
            if ((h & 0xFF) < 16) {
                Brush* speckle = ((h >> 8) & 1)
                    ? static_cast<Brush*>(&lightSpeckle)
                    : static_cast<Brush*>(&darkSpeckle);
                g.FillRectangle(speckle, static_cast<float>(x),
                                static_cast<float>(y), 1.0f, 1.0f);
            }
        }
    }
    g.ResetClip();
}

// ── Text helper ───────────────────────────────────────────────────────────────

void DrawTextFit(Graphics& g, const wchar_t* text, Font& font, RectF rc,
                 const Brush& brush,
                 StringAlignment horizontal = StringAlignmentCenter,
                 StringAlignment vertical   = StringAlignmentCenter) {
    StringFormat format;
    format.SetAlignment(horizontal);
    format.SetLineAlignment(vertical);
    format.SetTrimming(StringTrimmingEllipsisCharacter);
    format.SetFormatFlags(StringFormatFlagsNoWrap);
    if (IsLiquidGlassTheme()) {
        SolidBrush shadow(Color(75, 0, 0, 0));
        RectF shadowRc(rc.X + 1.0f, rc.Y + 1.0f, rc.Width, rc.Height);
        g.DrawString(text, -1, &font, shadowRc, &format, &shadow);
    }
    g.DrawString(text, -1, &font, rc, &format, &brush);
}

// ── Widget draw functions ─────────────────────────────────────────────────────

void DrawCalendar(Graphics& g, const Widget& widget, FontFamily& family) {
    RectF rc = widget.rc;
    const ThemePalette* theme = CurrentTheme();
    const bool liquidGlass = IsLiquidGlassTheme();
    const IwinPalette* jp = CurrentIwinPalette();
    SolidBrush headerText(jp ? jp->calHeaderText : theme ? theme->textOnHeader : liquidGlass ? LiquidGlassTextColor()     : DefaultWidgetTextColor());
    SolidBrush text      (jp ? jp->calBodyText   : theme ? theme->textOnBody   : liquidGlass ? LiquidGlassTextColor(245)  : DefaultWidgetTextColor(245));
    SolidBrush muted     (jp ? jp->calBodyText   : theme ? theme->textOnBody   : liquidGlass ? LiquidGlassTextColor(205)  : DefaultWidgetTextColor(205));
    SolidBrush red(Color(255, 220, 30, 45));
    Font header (&family, 18, FontStyleRegular, UnitPixel);
    Font dayFont(&family, 14, FontStyleRegular, UnitPixel);
    Font numFont(&family, 15, FontStyleRegular, UnitPixel);

    SYSTEMTIME st;
    GetLocalTime(&st);

    const wchar_t* months[] = {
        L"January", L"February", L"March",     L"April",   L"May",      L"June",
        L"July",    L"August",   L"September", L"October", L"November", L"December"
    };
    const wchar_t* dayNames[] = {
        L"Sunday", L"Monday", L"Tuesday", L"Wednesday", L"Thursday", L"Friday", L"Saturday"
    };
    wchar_t year[8];
    swprintf_s(year, L"%u", st.wYear);

    if (g_calendarMode == CalendarMode::Day) {
        wchar_t dayNumber[8];
        swprintf_s(dayNumber, L"%u", st.wDay);
        Font dayNumberFont(&family, 68, FontStyleRegular, UnitPixel);
        Font monthFont(&family, 28, FontStyleRegular, UnitPixel);
        Font weekdayFont(&family, 20, FontStyleRegular, UnitPixel);
        constexpr float dayModeContentOffsetY = 12.0f;
        DrawTextFit(g, dayNumber, dayNumberFont,
                    RectF(rc.X + 18, rc.Y + 14 + dayModeContentOffsetY, 118,
                          rc.Height - 28.0f - dayModeContentOffsetY / 2.0f), text,
                    StringAlignmentCenter, StringAlignmentCenter);
        DrawTextFit(g, months[st.wMonth - 1], monthFont,
                    RectF(rc.X + 148, rc.Y + 28 + dayModeContentOffsetY, rc.Width - 164, 34), text,
                    StringAlignmentNear, StringAlignmentCenter);
        DrawTextFit(g, dayNames[st.wDayOfWeek], weekdayFont,
                    RectF(rc.X + 148, rc.Y + 64 + dayModeContentOffsetY, rc.Width - 164, 28), text,
                    StringAlignmentNear, StringAlignmentCenter);
        return;
    }

    DrawTextFit(g, months[st.wMonth - 1], header,
                RectF(rc.X + 16, rc.Y + 10, 170, 24), headerText,
                StringAlignmentNear, StringAlignmentCenter);
    DrawTextFit(g, year, header,
                RectF(rc.X + rc.Width - 96, rc.Y + 10, 80, 24), headerText,
                StringAlignmentFar, StringAlignmentCenter);

    const wchar_t* days[] = {L"S", L"M", L"T", L"W", L"T", L"F", L"S"};
    const float colW   = (rc.Width - 32) / 7.0f;
    const float startX = rc.X + 16;
    const float daysY  = rc.Y + 45;
    for (int i = 0; i < 7; ++i)
        DrawTextFit(g, days[i], dayFont, RectF(startX + i * colW, daysY, colW, 18), muted);

    SYSTEMTIME first = st;
    first.wDay = 1;
    FILETIME ft = {};
    SystemTimeToFileTime(&first, &ft);
    FileTimeToSystemTime(&ft, &first);

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (st.wYear % 4 == 0 && st.wYear % 100 != 0) || (st.wYear % 400 == 0);
    if (leap) daysInMonth[1] = 29;

    const int   count    = daysInMonth[st.wMonth - 1];
    const int   firstDow = first.wDayOfWeek;
    const float rowH     = 19.0f;
    const float numsY    = rc.Y + 70;
    for (int day = 1; day <= count; ++day) {
        int cell = firstDow + day - 1;
        int row  = cell / 7;
        int col  = cell % 7;
        RectF cellRc(startX + col * colW, numsY + row * rowH, colW, rowH);
        wchar_t label[4];
        swprintf_s(label, L"%d", day);
        if (day == st.wDay) {
            FillEllipseF(g, &red, cellRc.X + colW / 2 - 9.0f, cellRc.Y + 1.0f, 18.0f, 18.0f);
            SolidBrush todayText(Color(255, 255, 255, 255));
            DrawTextFit(g, label, numFont, cellRc, todayText);
        } else {
            DrawTextFit(g, label, numFont, cellRc, text);
        }
    }
}

struct ClockColors {
    Color face;
    Color text;
    Color ticks;
    Color hands;
    Color tile;
    Color tileBorder;
    bool fillAnalogFace;
};

ClockColors ResolveClockColors() {
    const ThemePalette* theme = CurrentTheme();
    const IwinPalette* jp = CurrentIwinPalette();
    if (jp) {
        return {jp->clockFace, jp->clockNums, jp->clockTicks, jp->clockHands,
                jp->clockFace, jp->clockTicks, true};
    }
    if (theme) {
        const Color header = MaterialThemeHeaderColor(theme);
        return {header, theme->textOnHeader, theme->textOnHeader, theme->textOnHeader,
                header, theme->textOnHeader, true};
    }
    if (IsLiquidGlassTheme()) {
        return {LiquidGlassTextColor(150), LiquidGlassTextColor(), LiquidGlassTextColor(220),
                MaterialAccentColor(), Color(72, 255, 255, 255), MaterialAccentColor(180),
                false};
    }
    if (IsWhiteTintTheme()) {
        const Color dark = DefaultWidgetTextColor();
        return {Color(238, 255, 255, 255), dark, dark, dark,
                Color(220, 255, 255, 255), Color(180, 0x1C, 0x1C, 0x1E),
                true};
    }
    return {Color(230, 255, 255, 255), Color(245, 255, 255, 255),
            Color(255, 255, 210, 38), Color(255, 35, 125, 255),
            Color(70, 255, 255, 255), Color(180, 255, 255, 255),
            false};
}

void GetClockText(const SYSTEMTIME& st, wchar_t* timeText, size_t timeCount,
                  wchar_t* amPm, size_t amPmCount) {
    const int hour12 = st.wHour % 12 == 0 ? 12 : st.wHour % 12;
    swprintf_s(timeText, timeCount, L"%02d:%02d", hour12, st.wMinute);
    swprintf_s(amPm, amPmCount, st.wHour < 12 ? L"AM" : L"PM");
}

void DrawClockAnalog(Graphics& g, const Widget& widget, FontFamily& family,
                     const ClockColors& colors, bool roman) {
    const RectF rc = widget.rc;
    const float cx = rc.X + rc.Width / 2.0f;
    const float cy = rc.Y + rc.Height / 2.0f;
    const float radius = 70.0f;
    Pen dialPen(colors.face, 2.0f);
    Pen hourTick(colors.ticks, 3.0f);
    Pen minuteTick(colors.ticks, 1.2f);
    SolidBrush text(colors.text);
    Font numFont(&family, roman ? 12.0f : 13.0f, FontStyleRegular, UnitPixel);

    if (colors.fillAnalogFace) {
        SolidBrush dialFill(colors.face);
        FillEllipseF(g, &dialFill, cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    }
    DrawEllipseF(g, &dialPen, cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    for (int i = 0; i < 60; ++i) {
        const float angle = (i * 6.0f - 90.0f) * 3.14159265f / 180.0f;
        const bool hour = i % 5 == 0;
        const float outer = radius - 3;
        const float inner = hour ? radius - 17 : radius - 10;
        Pen& pen = hour ? hourTick : minuteTick;
        g.DrawLine(&pen, cx + std::cos(angle) * inner, cy + std::sin(angle) * inner,
                         cx + std::cos(angle) * outer, cy + std::sin(angle) * outer);
    }

    static const wchar_t* romanLabels[] = {
        L"I", L"II", L"III", L"IV", L"V", L"VI", L"VII", L"VIII", L"IX", L"X", L"XI", L"XII"
    };
    for (int n = 1; n <= 12; ++n) {
        const float angle = (n * 30.0f - 90.0f) * 3.14159265f / 180.0f;
        wchar_t arabic[4];
        swprintf_s(arabic, L"%d", n);
        const wchar_t* label = roman ? romanLabels[n - 1] : arabic;
        const float labelHalfWidth = roman ? 15.0f : 11.0f;
        const float labelWidth = roman ? 30.0f : 22.0f;
        DrawTextFit(g, label, numFont,
                    RectF(cx + std::cos(angle) * 49 - labelHalfWidth,
                          cy + std::sin(angle) * 49 - 9, labelWidth, 18), text);
    }

    SYSTEMTIME st;
    GetLocalTime(&st);
    const float minute = static_cast<float>(st.wMinute);
    const float hour = (st.wHour % 12) + minute / 60.0f;
    const float minAngle = (minute * 6.0f - 90.0f) * 3.14159265f / 180.0f;
    const float hourAngle = (hour * 30.0f - 90.0f) * 3.14159265f / 180.0f;
    Pen handPen(colors.hands, 4.0f);
    handPen.SetStartCap(LineCapRound);
    handPen.SetEndCap(LineCapRound);
    g.DrawLine(&handPen, cx, cy, cx + std::cos(hourAngle) * 35, cy + std::sin(hourAngle) * 35);
    g.DrawLine(&handPen, cx, cy, cx + std::cos(minAngle) * 53, cy + std::sin(minAngle) * 53);
    SolidBrush handHub(colors.hands);
    FillEllipseF(g, &handHub, cx - 4.0f, cy - 4.0f, 8.0f, 8.0f);
}

void DrawClockFlip(Graphics& g, const Widget& widget, FontFamily& family,
                   const ClockColors& colors) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    wchar_t timeText[8], amPm[4];
    GetClockText(st, timeText, ARRAYSIZE(timeText), amPm, ARRAYSIZE(amPm));
    const RectF rc = widget.rc;
    wchar_t hourText[3] = {timeText[0], timeText[1], L'\0'};
    wchar_t minuteText[3] = {timeText[3], timeText[4], L'\0'};
    const float tileY = rc.Y + 36.0f;
    RectF hourTile(rc.X + 13.0f, tileY, 58.0f, 62.0f);
    RectF minuteTile(rc.X + 94.0f, tileY, 58.0f, 62.0f);
    SolidBrush tileFill(colors.tile);
    Pen tileEdge(colors.tileBorder, 1.1f);
    Pen seam(Color(95, colors.text.GetR(), colors.text.GetG(), colors.text.GetB()), 1.0f);
    SolidBrush primary(colors.text);
    SolidBrush accent(colors.hands);
    Font tileFont(&family, 36, FontStyleRegular, UnitPixel);
    Font amPmFont(&family, 11, FontStyleBold, UnitPixel);
    Font colonFont(&family, 36, FontStyleBold, UnitPixel);

    DrawRoundedRectangle(g, hourTile, 10.0f, tileFill, &tileEdge);
    DrawRoundedRectangle(g, minuteTile, 10.0f, tileFill, &tileEdge);
    g.DrawLine(&seam, hourTile.X + 5, hourTile.Y + hourTile.Height / 2.0f,
                     hourTile.X + hourTile.Width - 5, hourTile.Y + hourTile.Height / 2.0f);
    g.DrawLine(&seam, minuteTile.X + 5, minuteTile.Y + minuteTile.Height / 2.0f,
                     minuteTile.X + minuteTile.Width - 5, minuteTile.Y + minuteTile.Height / 2.0f);
    DrawTextFit(g, hourText, tileFont, hourTile, primary);
    DrawTextFit(g, minuteText, tileFont, minuteTile, primary);
    DrawTextFit(g, L":", colonFont, RectF(rc.X + 70, tileY + 9, 25, 42), accent);
    RectF badge(rc.X + 61.0f, rc.Y + 11.0f, 43.0f, 18.0f);
    DrawRoundedRectangle(g, badge, 8.0f, tileFill, &tileEdge);
    DrawTextFit(g, amPm, amPmFont, badge, primary);
}

void DrawClock(Graphics& g, const Widget& widget, FontFamily& family) {
    const ClockColors colors = ResolveClockColors();
    switch (g_clockStyle) {
        case ClockStyle::Roman:
            DrawClockAnalog(g, widget, family, colors, true);
            break;
        case ClockStyle::ClassicAnalog:
            DrawClockAnalog(g, widget, family, colors, false);
            break;
        case ClockStyle::Flip:
        default:
            DrawClockFlip(g, widget, family, colors);
            break;
    }
}

void DrawMusicPreviousIcon(Graphics& g, float cx, float cy, Color color) {
    SolidBrush brush(color);
    g.FillRectangle(&brush, cx - 10.0f, cy - 10.0f, 3.0f, 20.0f);
    PointF first[] = {PointF(cx - 5.0f, cy), PointF(cx + 7.0f, cy - 9.0f), PointF(cx + 7.0f, cy + 9.0f)};
    g.FillPolygon(&brush, first, ARRAYSIZE(first));
}

void DrawMusicNextIcon(Graphics& g, float cx, float cy, Color color) {
    SolidBrush brush(color);
    g.FillRectangle(&brush, cx + 7.0f, cy - 10.0f, 3.0f, 20.0f);
    PointF first[] = {PointF(cx + 5.0f, cy), PointF(cx - 7.0f, cy - 9.0f), PointF(cx - 7.0f, cy + 9.0f)};
    g.FillPolygon(&brush, first, ARRAYSIZE(first));
}

void DrawMusic(Graphics& g, const Widget& widget) {
    RectF rc = widget.rc;
    const ThemePalette* theme = CurrentTheme();
    const bool liquidGlass = IsLiquidGlassTheme();
    const IwinPalette* jp = CurrentIwinPalette();
    SolidBrush blue  (MaterialIconColor(theme, liquidGlass, Color(235, 80,  160, 255)));
    SolidBrush cyan  (MaterialIconColor(theme, liquidGlass, Color(235, 60,  220, 240)));
    SolidBrush yellow(theme ? MaterialThemeHeaderColor(theme) : liquidGlass ? LiquidGlassTextColor(240) : Color(255, 255, 210, 38));
    SolidBrush textBrush(jp ? jp->musicPlayFrame : theme ? theme->textOnBody : liquidGlass ? LiquidGlassTextColor() : DefaultWidgetTextColor());
    Font titleFont(L"Segoe UI", 13, FontStyleRegular, UnitPixel);
    Font subFont(L"Segoe UI", 11, FontStyleRegular, UnitPixel);
    if (g_mediaControlAvailable && g_mediaTitle[0]) {
        DrawTextFit(g, g_mediaTitle, titleFont, RectF(rc.X + 10, rc.Y + 10, rc.Width - 20, 20),
                    textBrush);
        DrawTextFit(g, g_mediaSubtitle, subFont, RectF(rc.X + 10, rc.Y + 30, rc.Width - 20, 18),
                    textBrush);
    }
    const float barW  = 9;
    const float gap   = 8;
    const float total = kMusicBarCount * barW + (kMusicBarCount - 1) * gap;
    const float x0    = rc.X + (rc.Width - total) / 2.0f;
    const float baseY = rc.Y + 93;
    for (int i = 0; i < kMusicBarCount; ++i) {
        const float height = Clamp(g_musicBarHeights[i], 12.0f, 78.0f);
        RectF bar(x0 + i * (barW + gap), baseY - height, barW, height);
        if (jp) {
            SolidBrush jbar(jp->musicBars[i]);
            DrawRoundedRectangle(g, bar, 4, jbar);
        } else {
            DrawRoundedRectangle(g, bar, 4, (i % 2) ? cyan : blue);
        }
    }
    const float previousX = rc.X + 35.0f;
    const float px = rc.X + 82.5f;
    const float py = rc.Y + 125;
    const float nextX = rc.X + 130.0f;
    if (jp) {
        SolidBrush jplayFrame(jp->musicPlayFrame);
        FillEllipseF(g, &jplayFrame, previousX - 18.0f, py - 18.0f, 36.0f, 36.0f);
        FillEllipseF(g, &jplayFrame, px - 18.0f, py - 18.0f, 36.0f, 36.0f);
        FillEllipseF(g, &jplayFrame, nextX - 18.0f, py - 18.0f, 36.0f, 36.0f);
    } else {
        FillEllipseF(g, &yellow, previousX - 18.0f, py - 18.0f, 36.0f, 36.0f);
        FillEllipseF(g, &yellow, px - 18.0f, py - 18.0f, 36.0f, 36.0f);
        FillEllipseF(g, &yellow, nextX - 18.0f, py - 18.0f, 36.0f, 36.0f);
    }
    Color playGlyphColor = jp ? jp->musicPlayGlyph : theme ? theme->textOnHeader : liquidGlass ? MaterialAccentColor() : Color(255, 35, 35, 35);
    SolidBrush playGlyph(playGlyphColor);
    const bool playing = g_mediaSessionAvailable ? g_mediaSessionPlaying : g_mediaAudioActive;
    if (playing) {
        DrawRoundedRectangle(g, RectF(px - 8.0f, py - 10.0f, 6.0f, 20.0f), 2.0f, playGlyph);
        DrawRoundedRectangle(g, RectF(px + 3.0f, py - 10.0f, 6.0f, 20.0f), 2.0f, playGlyph);
    } else {
        PointF points[] = {PointF(px - 5, py - 9), PointF(px - 5, py + 9), PointF(px + 10, py)};
        g.FillPolygon(&playGlyph, points, 3);
    }
    DrawMusicPreviousIcon(g, previousX, py, playGlyphColor);
    DrawMusicNextIcon(g, nextX, py, playGlyphColor);
}

void DrawVolumeIcon(Graphics& g, float cx, float cy, Color color);
void DrawBatteryIcon(Graphics& g, float cx, float cy, Color color);

void VolumeLabel(wchar_t* buffer, size_t count) {
    int percent = static_cast<int>(std::round(Clamp(g_volumeLevel, 0.0f, 1.0f) * 100.0f));
    if (g_volumeMuted) {
        swprintf_s(buffer, count, L"Muted");
    } else {
        swprintf_s(buffer, count, L"Volume %d%%", percent);
    }
}

void BatteryLabel(wchar_t* buffer, size_t count) {
    int percent = static_cast<int>(std::round(Clamp(g_batteryLevel, 0.0f, 1.0f) * 100.0f));
    if (!g_onBatteryCapable) {
        swprintf_s(buffer, count, L"Battery unavailable");
    } else if (g_batteryFull) {
        swprintf_s(buffer, count, L"Full %d%%", percent);
    } else if (g_batteryCharging) {
        swprintf_s(buffer, count, L"Charging %d%%", percent);
    } else {
        swprintf_s(buffer, count, L"Battery %d%%", percent);
    }
}

const wchar_t* LiveStateText(LiveState state) {
    switch (state) {
        case LiveState::On: return L"On";
        case LiveState::Off: return L"Off";
        case LiveState::Unavailable: return L"N/A";
        default: return L"...";
    }
}

void DrawSlider(Graphics& g, const Widget& widget, const wchar_t* label,
                float value, Color fillColor, FontFamily& family) {
    RectF rc = widget.rc;
    const ThemePalette* theme = CurrentTheme();
    const bool liquidGlass = IsLiquidGlassTheme();
    const IwinPalette* jp = CurrentIwinPalette();
    Color iwinTextColor = Color(255,0x1C,0x1C,0x1E);
    Color iwinFillColor = fillColor;
    Color iwinShellColor = Color(255,0xE5,0xE5,0xEA);
    if (jp) {
        if (widget.id == WidgetVolume)  { iwinTextColor = jp->volumeText;  iwinFillColor = jp->volumeSlider;  iwinShellColor = jp->volumeFrame;  }
        if (widget.id == WidgetBattery) { iwinTextColor = jp->batteryText; iwinFillColor = jp->batterySlider; iwinShellColor = jp->batteryFrame; }
    }
    Font font(&family, 13, FontStyleRegular, UnitPixel);
    SolidBrush text(jp ? iwinTextColor : theme ? theme->textOnAccent : liquidGlass ? LiquidGlassTextColor() : DefaultWidgetTextColor());
    Color shellColor = jp ? iwinShellColor : theme ? theme->accent : liquidGlass ? LiquidGlassTextColor(90) : Color(105, 255, 255, 255);
    Color activeColor = jp ? iwinFillColor : theme ? MaterialThemeHeaderColor(theme) : liquidGlass ? MaterialAccentColor() : fillColor;
    if (IsWidgetRoundMeter(widget.id)) {
        const float shellThickness = kRoundMeterThickness;
        const float indicatorThickness = kSliderIndicatorThickness;
        RectF shellArcRc = Deflate(rc, shellThickness / 2.0f, shellThickness / 2.0f);
        Pen trackPen(shellColor, shellThickness);
        Pen fillPen(activeColor, indicatorThickness);
        trackPen.SetStartCap(LineCapRound);
        trackPen.SetEndCap(LineCapRound);
        fillPen.SetStartCap(LineCapRound);
        fillPen.SetEndCap(LineCapRound);
        if (!liquidGlass) {
            g.DrawEllipse(&trackPen, shellArcRc);
        }
        const float clampedValue = Clamp(value, 0.0f, 1.0f);
        if (clampedValue >= 0.999f) {
            g.DrawEllipse(&fillPen, shellArcRc);
        } else if (clampedValue > 0.001f) {
            DrawArcF(g, &fillPen, shellArcRc.X, shellArcRc.Y, shellArcRc.Width, shellArcRc.Height,
                     -90.0f, clampedValue * 360.0f);
        }
        const float cx = rc.X + rc.Width / 2.0f;
        const float cy = rc.Y + rc.Height / 2.0f;
        if (widget.id == WidgetVolume) {
            DrawVolumeIcon(g, cx, cy, activeColor);
        } else if (widget.id == WidgetBattery) {
            DrawBatteryIcon(g, cx, cy, activeColor);
        }

        return;
    }
    const bool vertical = IsWidgetVertical(widget.id);
    if (vertical) {
        DrawTextFit(g, label, font, RectF(rc.X + 4, rc.Y + 8, rc.Width - 8, 20), text);
    } else {
        DrawTextFit(g, label, font, RectF(rc.X + 14, rc.Y, 70, rc.Height), text,
                    StringAlignmentNear, StringAlignmentCenter);
    }
    const float shellThickness = kSliderShellThickness;
    const float indicatorThickness = kSliderIndicatorThickness;
    const float shellPadding = 2.0f / RenderScale();
    const float effectiveShellThickness = vertical
        ? std::min(shellThickness, std::max(1.0f, rc.Width - shellPadding * 2.0f))
        : std::min(shellThickness, std::max(1.0f, rc.Height - shellPadding * 2.0f));
    RectF shell = vertical
        ? RectF(rc.X + rc.Width / 2.0f - effectiveShellThickness / 2.0f,
                rc.Y + 32.0f, effectiveShellThickness, rc.Height - 48.0f)
        : RectF(rc.X + 90, rc.Y + (rc.Height - effectiveShellThickness) / 2.0f,
                std::max(40.0f, rc.Width - 110.0f), effectiveShellThickness);
    RectF slider = vertical
        ? RectF(shell.X + (shell.Width - indicatorThickness) / 2.0f,
                shell.Y, indicatorThickness, shell.Height)
        : RectF(shell.X, shell.Y + (shell.Height - indicatorThickness) / 2.0f,
                shell.Width, indicatorThickness);
    if (!liquidGlass) {
        SolidBrush shellBrush(shellColor);
        DrawRoundedRectangle(g, shell, effectiveShellThickness / 2.0f, shellBrush);
    }
    RectF filled = slider;
    if (vertical) {
        filled.Y      += slider.Height * (1.0f - Clamp(value, 0.0f, 1.0f));
        filled.Height *= Clamp(value, 0.0f, 1.0f);
    } else {
        filled.Width  *= Clamp(value, 0.0f, 1.0f);
    }
    SolidBrush fill(activeColor);
    DrawRoundedRectangle(g, filled, indicatorThickness / 2.0f, fill);
    SolidBrush thumb(jp ? iwinTextColor : theme ? theme->textOnAccent : liquidGlass ? LiquidGlassTextColor() : DefaultWidgetTextColor());
    const float thumbDiameter = indicatorThickness;
    if (vertical) {
        FillEllipseF(g, &thumb, slider.X,
                     slider.Y + slider.Height * (1.0f - Clamp(value, 0.0f, 1.0f)) - thumbDiameter / 2.0f,
                     thumbDiameter, thumbDiameter);
    } else {
        FillEllipseF(g, &thumb, slider.X + slider.Width * Clamp(value, 0.0f, 1.0f) - thumbDiameter / 2.0f,
                     slider.Y, thumbDiameter, thumbDiameter);
    }
    if (widget.id == WidgetVolume && !vertical && g_outputDeviceName[0]) {
        Font deviceFont(&family, 10, FontStyleRegular, UnitPixel);
        DrawTextFit(g, g_outputDeviceName, deviceFont,
                    RectF(rc.X + 100.0f, rc.Y, rc.Width - 108.0f, rc.Height),
                    text);
    }
}

void DrawSearchIcon(Graphics& g, const RectF& rc, Color color) {
    Pen pen(color, 3.0f);
    pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
    DrawEllipseF(g, &pen, rc.X + 2.0f, rc.Y + 1.0f, 12.0f, 12.0f);
    g.DrawLine(&pen, rc.X + 13, rc.Y + 13, rc.X + 20, rc.Y + 20);
}

void DrawBrushIcon(Graphics& g, const RectF& rc, Color color) {
    Pen pen(color, 3.0f);
    pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
    g.DrawLine(&pen, rc.X + 14, rc.Y +  2, rc.X +  5, rc.Y + 12);
    g.DrawLine(&pen, rc.X +  5, rc.Y + 12, rc.X + 12, rc.Y + 19);
    g.DrawLine(&pen, rc.X + 12, rc.Y + 19, rc.X + 22, rc.Y + 10);
}

void DrawVolumeIcon(Graphics& g, float cx, float cy, Color color) {
    Pen pen(color, 3.0f);
    pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
    SolidBrush brush(color);
    PointF speaker[] = {
        PointF(cx - 18.0f, cy - 7.0f),
        PointF(cx - 10.0f, cy - 7.0f),
        PointF(cx +  1.0f, cy - 16.0f),
        PointF(cx +  1.0f, cy + 16.0f),
        PointF(cx - 10.0f, cy +  7.0f),
        PointF(cx - 18.0f, cy +  7.0f),
    };
    g.FillPolygon(&brush, speaker, ARRAYSIZE(speaker));
    DrawArcF(g, &pen, cx + 2.0f, cy - 14.0f, 20.0f, 28.0f, -38.0f, 76.0f);
    DrawArcF(g, &pen, cx + 7.0f, cy - 20.0f, 27.0f, 40.0f, -38.0f, 76.0f);
}

void DrawBatteryIcon(Graphics& g, float cx, float cy, Color color) {
    Pen pen(color, 3.0f);
    pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
    SolidBrush brush(color);
    RectF body(cx - 18.0f, cy - 10.0f, 32.0f, 20.0f);
    DrawRoundedRectangle(g, body, 4.0f, SolidBrush(Color(0, 0, 0, 0)), &pen);
    DrawRoundedRectangle(g, RectF(cx + 16.0f, cy - 4.0f, 5.0f, 8.0f), 2.0f, brush);
    DrawRoundedRectangle(g, RectF(cx - 13.0f, cy - 5.0f, 20.0f, 10.0f), 3.0f, brush);
    if (g_batteryCharging) {
        const int luminance = (color.GetR() * 299 + color.GetG() * 587 + color.GetB() * 114) / 1000;
        SolidBrush bolt(luminance < 150 ? Color(255, 255, 255, 255) : Color(255, 0, 0, 0));
        PointF points[] = {
            PointF(cx - 1.0f, cy - 8.0f), PointF(cx + 5.0f, cy - 8.0f),
            PointF(cx + 1.0f, cy - 1.0f), PointF(cx + 6.0f, cy - 1.0f),
            PointF(cx - 4.0f, cy + 8.0f), PointF(cx - 1.0f, cy + 2.0f),
            PointF(cx - 6.0f, cy + 2.0f),
        };
        g.FillPolygon(&bolt, points, ARRAYSIZE(points));
    }
}

void DrawWifiIcon(Graphics& g, float cx, float cy, Color color) {
    Pen pen(color, 3.0f);
    pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
    DrawArcF(g, &pen, cx - 19.0f, cy -  8.0f, 38.0f, 26.0f, 205.0f, 130.0f);
    DrawArcF(g, &pen, cx - 13.0f, cy -  2.0f, 26.0f, 18.0f, 210.0f, 120.0f);
    DrawArcF(g, &pen, cx -  7.0f, cy +  5.0f, 14.0f, 10.0f, 215.0f, 110.0f);
    SolidBrush dot(color);
    FillEllipseF(g, &dot, cx - 3.0f, cy + 17.0f, 6.0f, 6.0f);
}

void DrawHotspotIcon(Graphics& g, float cx, float cy, Color color) {
    Pen pen(color, 3.0f);
    pen.SetStartCap(LineCapRound);
    DrawEllipseF(g, &pen, cx -  3.0f, cy -  3.0f,  6.0f,  6.0f);
    DrawArcF(g, &pen, cx - 15.0f, cy - 15.0f, 30.0f, 30.0f,  40.0f, 100.0f);
    DrawArcF(g, &pen, cx - 15.0f, cy - 15.0f, 30.0f, 30.0f, 220.0f, 100.0f);
    DrawArcF(g, &pen, cx - 23.0f, cy - 23.0f, 46.0f, 46.0f,  35.0f, 110.0f);
    DrawArcF(g, &pen, cx - 23.0f, cy - 23.0f, 46.0f, 46.0f, 215.0f, 110.0f);
}

void DrawBluetoothIcon(Graphics& g, float cx, float cy, Color color) {
    Pen pen(color, 3.0f);
    pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
    PointF top(cx, cy - 20), mid(cx, cy), bottom(cx, cy + 20),
           rightTop(cx + 12, cy - 10), rightBottom(cx + 12, cy + 10);
    g.DrawLine(&pen, top,      bottom);
    g.DrawLine(&pen, top,      rightTop);
    g.DrawLine(&pen, rightTop, mid);
    g.DrawLine(&pen, mid,      rightBottom);
    g.DrawLine(&pen, rightBottom, bottom);
    g.DrawLine(&pen, cx - 12, cy - 10, cx + 12, cy + 10);
    g.DrawLine(&pen, cx - 12, cy + 10, cx + 12, cy - 10);
}

void DrawMoonIcon(Graphics& g, float cx, float cy, Color color) {
    SolidBrush brush(color);
    GraphicsPath outer;
    GraphicsPath cutout;
    outer.AddEllipse(cx - 12.0f, cy - 12.0f, 24.0f, 24.0f);
    cutout.AddEllipse(cx - 2.0f, cy - 16.0f, 22.0f, 22.0f);
    Region crescent(&outer);
    crescent.Exclude(&cutout);
    g.FillRegion(&brush, &crescent);
}

void DrawSunIcon(Graphics& g, float cx, float cy, Color color) {
    Pen ray(color, 3.0f);
    ray.SetStartCap(LineCapRound);
    ray.SetEndCap(LineCapRound);
    SolidBrush center(color);
    FillEllipseF(g, &center, cx - 8.0f, cy - 8.0f, 16.0f, 16.0f);

    constexpr float kInnerRadius = 13.0f;
    constexpr float kOuterRadius = 20.0f;
    constexpr float kPi = 3.14159265358979323846f;
    for (int i = 0; i < 8; ++i) {
        const float angle = (kPi * 2.0f * i) / 8.0f;
        const float dx = std::cos(angle);
        const float dy = std::sin(angle);
        g.DrawLine(&ray, cx + dx * kInnerRadius, cy + dy * kInnerRadius,
                   cx + dx * kOuterRadius, cy + dy * kOuterRadius);
    }
}

void DrawSmallButton(Graphics& g, const Widget& widget, const wchar_t* label,
                     int kind, FontFamily& family) {
    RectF rc = widget.rc;
    const ThemePalette* theme = CurrentTheme();
    const bool liquidGlass = IsLiquidGlassTheme();
    const IwinPalette* jp = CurrentIwinPalette();
    Color iwinTextColor = Color(255,0x1C,0x1C,0x1E);
    Color iwinIconColor = Color(255,0x34,0xC7,0x59);
    if (jp) {
        if (widget.id == WidgetSearch)          { iwinTextColor = jp->searchText;          iwinIconColor = jp->searchIcon;          }
        if (widget.id == WidgetPersonalization) { iwinTextColor = jp->personalizationText; iwinIconColor = jp->personalizationIcon; }
    }
    Color iconColor = jp ? iwinIconColor : MaterialIconColor(theme, liquidGlass, Color(255, 255, 210, 38));
    Font font(&family, kSmallButtonFontSize, FontStyleRegular, UnitPixel);
    SolidBrush text(jp ? iwinTextColor : theme ? theme->textOnAccent : liquidGlass ? LiquidGlassTextColor() : DefaultWidgetTextColor());
    const bool vertical = IsWidgetVertical(widget.id);
    RectF iconRc = vertical
        ? RectF(rc.X + rc.Width / 2.0f - 11.0f, rc.Y + 18.0f, 22, 22)
        : RectF(rc.X + 14, rc.Y + 5, 22, 22);
    if (kind == 0) DrawSearchIcon(g, iconRc, iconColor);
    else           DrawBrushIcon (g, iconRc, iconColor);
    if (vertical)
        DrawTextFit(g, label, font, RectF(rc.X + 4, rc.Y + 47, rc.Width - 8, rc.Height - 54), text);
    else
        DrawTextFit(g, label, font, RectF(rc.X + 42, rc.Y, rc.Width - 48, rc.Height), text);
}

void DrawPillShortcut(Graphics& g, const Widget& widget, const wchar_t* label,
                      int kind, FontFamily& family) {
    RectF rc = widget.rc;
    const ThemePalette* theme = CurrentTheme();
    const bool liquidGlass = IsLiquidGlassTheme();
    const IwinPalette* jp = CurrentIwinPalette();
    Color iwinTextColor = Color(255,0xE5,0xE5,0xEA);
    Color iwinIconColor = Color(255,0xFF,0x3B,0x30);
    if (jp) {
        switch (widget.id) {
            case WidgetWifi:          iwinTextColor = jp->wifiText;          iwinIconColor = jp->wifiIcon;          break;
            case WidgetBluetooth:     iwinTextColor = jp->bluetoothText;     iwinIconColor = jp->bluetoothIcon;     break;
            case WidgetHotspot:       iwinTextColor = jp->hotspotText;       iwinIconColor = jp->hotspotIcon;       break;
            case WidgetMode:          iwinTextColor = jp->personalizationText; iwinIconColor = jp->personalizationIcon; break;
            default: break;
        }
    }
    Color iconColor = jp ? iwinIconColor : MaterialIconColor(theme, liquidGlass, Color(255, 255, 210, 38));
    LiveState state = LiveState::Unavailable;
    if (widget.id == WidgetWifi) state = g_wifiState;
    else if (widget.id == WidgetHotspot) state = g_hotspotState;
    else if (widget.id == WidgetBluetooth) state = g_bluetoothState;
    else if (widget.id == WidgetMode) state = g_darkModeState;

    const float iconCx = rc.X + 25.333333f; // 19 screen px from the left edge.
    const float iconCy = rc.Y + rc.Height / 2.0f;
    GraphicsState iconState = g.Save();
    g.TranslateTransform(iconCx, iconCy);
    g.ScaleTransform(kPillShortcutIconScale, kPillShortcutIconScale);
    g.TranslateTransform(-iconCx, -iconCy);
    if      (kind == 0) DrawWifiIcon          (g, iconCx, iconCy - 4, iconColor);
    else if (kind == 1) DrawHotspotIcon       (g, iconCx, iconCy,     iconColor);
    else if (kind == 2) DrawBluetoothIcon     (g, iconCx, iconCy,     iconColor);
    else if (kind == 3 && state == LiveState::Off)
                         DrawSunIcon           (g, iconCx, iconCy,     iconColor);
    else                DrawMoonIcon          (g, iconCx, iconCy,     iconColor);
    g.Restore(iconState);

    const RectF toggleRc(rc.X + rc.Width - kPillToggleWidth - kPillToggleInset,
                         rc.Y + (rc.Height - kPillToggleHeight) / 2.0f,
                         kPillToggleWidth, kPillToggleHeight);
bool enabled = false;

switch (widget.id) {
    case WidgetWifi:
        enabled = (g_wifiState == LiveState::On);
        break;

    case WidgetHotspot:
        enabled = (g_hotspotState == LiveState::On);
        break;

    case WidgetBluetooth:
        enabled = (g_bluetoothState == LiveState::On);
        break;

    case WidgetMode:
        enabled = (g_darkModeState == LiveState::On);
        break;
}

const Color trackColor =
    enabled ? iconColor
            : Color(185, 112, 112, 118);

const float knobInset =
    (toggleRc.Height - kPillToggleKnobDiameter) / 2.0f;

const float knobX =
    enabled
        ? toggleRc.X + toggleRc.Width -
              kPillToggleKnobDiameter -
              knobInset
        : toggleRc.X + knobInset;
    SolidBrush track(trackColor);
    SolidBrush knob(Color(245, 255, 255, 255));
    DrawRoundedRectangle(g, toggleRc, toggleRc.Height / 2.0f, track);
    FillEllipseF(g, &knob, knobX, toggleRc.Y + knobInset,
                 kPillToggleKnobDiameter, kPillToggleKnobDiameter);

    Font font(&family, kPillShortcutFontSize, FontStyleRegular, UnitPixel);
    SolidBrush text(jp ? iwinTextColor : theme ? theme->textOnAccent : liquidGlass ? LiquidGlassTextColor() : DefaultWidgetTextColor());
    DrawTextFit(g, label, font,
                RectF(rc.X + 43.0f, rc.Y, toggleRc.X - rc.X - 48.0f, rc.Height), text);
}

int CurrentMinuteKey() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    return (st.wDay * 24 * 60) + (st.wHour * 60) + st.wMinute;
}

void DestroyRenderSurface() {
    if (g_renderSurface.memDc) {
        if (g_renderSurface.oldBitmap)
            SelectObject(g_renderSurface.memDc, g_renderSurface.oldBitmap);
        if (g_renderSurface.bitmap)
            DeleteObject(g_renderSurface.bitmap);
        DeleteDC(g_renderSurface.memDc);
    }
    g_renderSurface = {};
}

void DestroyLiquidGlassFrames() {
    for (LiquidGlassFrame& frame : g_liquidGlassFrames) {
        if (frame.captureDc) {
            if (frame.oldCaptureBitmap) SelectObject(frame.captureDc, frame.oldCaptureBitmap);
            if (frame.captureBitmap) DeleteObject(frame.captureBitmap);
            DeleteDC(frame.captureDc);
        }
        frame = {};
    }
}

bool EnsureRenderSurface(HDC screenDc, int width, int height) {
    if (g_renderSurface.memDc && g_renderSurface.bitmap &&
        g_renderSurface.width == width && g_renderSurface.height == height) {
        return true;
    }
    DestroyRenderSurface();
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth       = width;
    bi.bmiHeader.biHeight      = -height;
    bi.bmiHeader.biPlanes      = 1;
    bi.bmiHeader.biBitCount    = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    g_renderSurface.memDc = CreateCompatibleDC(screenDc);
    if (!g_renderSurface.memDc) return false;
    g_renderSurface.bitmap = CreateDIBSection(screenDc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!g_renderSurface.bitmap) { DestroyRenderSurface(); return false; }
    g_renderSurface.oldBitmap = SelectObject(g_renderSurface.memDc, g_renderSurface.bitmap);
    g_renderSurface.width  = width;
    g_renderSurface.height = height;
    return true;
}

void Render() {
    if (!g_hwnd) return;

    // FIX A: Only update the calendar Height — never X/Y — so dragged
    // positions survive every timer tick.
    UpdateCalendarHeight();

    const float renderScale = RenderScale();
    RECT workArea = DesktopWorkArea();
    int w = workArea.right  - workArea.left;
    int h = workArea.bottom - workArea.top;
    if (w <= 0 || h <= 0) return;

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return;
    if (!EnsureRenderSurface(screenDc, w, h)) { ReleaseDC(nullptr, screenDc); return; }

    {
        Graphics g(g_renderSurface.memDc);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
        g.Clear(Color(0, 0, 0, 0));
        g.ScaleTransform(renderScale, renderScale);

        FontFamily family(L"Segoe UI");

        for (const Widget& widget : g_widgets)
            if (IsWidgetEnabled(widget.id)) DrawGlass(g, widget);
        for (const Widget& widget : g_widgets)
            if (IsWidgetEnabled(widget.id)) DrawAcrylicGrain(g, widget);

        wchar_t volumeLabel[64];
        wchar_t batteryLabel[64];
        VolumeLabel(volumeLabel, ARRAYSIZE(volumeLabel));
        BatteryLabel(batteryLabel, ARRAYSIZE(batteryLabel));

        if (IsWidgetEnabled(WidgetCalendar))        DrawCalendar   (g, g_widgets[WidgetCalendar],        family);
        if (IsWidgetEnabled(WidgetClock))           DrawClock      (g, g_widgets[WidgetClock],           family);
        if (IsWidgetEnabled(WidgetMusic))           DrawMusic      (g, g_widgets[WidgetMusic]);
        if (IsWidgetEnabled(WidgetVolume))          DrawSlider     (g, g_widgets[WidgetVolume],  volumeLabel,  g_volumeMuted ? 0.0f : g_volumeLevel,  Color(255, 40,  120, 255), family);
        if (IsWidgetEnabled(WidgetBattery))         DrawSlider     (g, g_widgets[WidgetBattery], batteryLabel, g_batteryLevel, Color(255, 45,  205, 92),  family);
        if (IsWidgetEnabled(WidgetSearch))          DrawSmallButton(g, g_widgets[WidgetSearch],          L"Windows Search", 0, family);
        if (IsWidgetEnabled(WidgetPersonalization)) DrawSmallButton(g, g_widgets[WidgetPersonalization], L"Personalization", 1, family);
        if (IsWidgetEnabled(WidgetWifi))            DrawPillShortcut(g, g_widgets[WidgetWifi],          L"WiFi",        0, family);
        if (IsWidgetEnabled(WidgetHotspot))         DrawPillShortcut(g, g_widgets[WidgetHotspot],       L"Hotspot",     1, family);
        if (IsWidgetEnabled(WidgetBluetooth))       DrawPillShortcut(g, g_widgets[WidgetBluetooth],     L"Bluetooth",   2, family);
        if (IsWidgetEnabled(WidgetMode)) {
            const wchar_t* modeLabel = g_darkModeState == LiveState::On ? L"Dark Mode" :
                                       g_darkModeState == LiveState::Off ? L"Light Mode" : L"Mode";
            DrawPillShortcut(g, g_widgets[WidgetMode], modeLabel, 3, family);
        }
    }

    SIZE  size = {w, h};
    POINT src  = {0, 0};
    POINT pos  = {workArea.left, workArea.top};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_hwnd, screenDc, &pos, &size,
                        g_renderSurface.memDc, &src, 0, &blend, ULW_ALPHA);

    if (!g_hasLastWindowRect ||
        g_lastWindowRect.left   != workArea.left  ||
        g_lastWindowRect.top    != workArea.top   ||
        g_lastWindowRect.right  != workArea.right ||
        g_lastWindowRect.bottom != workArea.bottom) {
        SetWindowPos(g_hwnd, HWND_BOTTOM, workArea.left, workArea.top, w, h,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        g_lastWindowRect      = workArea;
        g_hasLastWindowRect   = true;
    }

    g_lastRenderedMinute = CurrentMinuteKey();
    ReleaseDC(nullptr, screenDc);
}

// The visualizer is the only element that changes at animation speed. Preserve
// the full backing surface drawn by Render(), then repaint and present just the
// Music widget's pixels instead of uploading the desktop-sized bitmap.
void RenderMusicVisualizerFrame() {
    if (!g_hwnd || !IsWidgetEnabled(WidgetMusic) || !g_renderSurface.memDc)
        return;

    const float renderScale = RenderScale();
    RECT workArea = DesktopWorkArea();
    const int w = workArea.right - workArea.left;
    const int h = workArea.bottom - workArea.top;
    if (w <= 0 || h <= 0 || g_renderSurface.width != w || g_renderSurface.height != h)
        return;

    const Widget& music = g_widgets[WidgetMusic];
    {
        Graphics g(g_renderSurface.memDc);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
        g.ScaleTransform(renderScale, renderScale);
        g.SetClip(music.rc);
        // Graphics::Clear can disregard the clip. Source-copy a transparent
        // rectangle so only the Music widget is erased in the backing surface.
        g.SetCompositingMode(CompositingModeSourceCopy);
        SolidBrush clear(Color(0, 0, 0, 0));
        g.FillRectangle(&clear, music.rc);
        g.SetCompositingMode(CompositingModeSourceOver);
        DrawGlass(g, music);
        DrawAcrylicGrain(g, music);
        DrawMusic(g, music);
    }

    RECT dirty = {
        static_cast<LONG>(std::floor(music.rc.X * renderScale)),
        static_cast<LONG>(std::floor(music.rc.Y * renderScale)),
        static_cast<LONG>(std::ceil((music.rc.X + music.rc.Width) * renderScale)),
        static_cast<LONG>(std::ceil((music.rc.Y + music.rc.Height) * renderScale)),
    };
    dirty.left = std::max<LONG>(0, dirty.left);
    dirty.top = std::max<LONG>(0, dirty.top);
    dirty.right = std::min<LONG>(w, dirty.right);
    dirty.bottom = std::min<LONG>(h, dirty.bottom);
    if (dirty.right <= dirty.left || dirty.bottom <= dirty.top) return;

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return;
    SIZE size = {w, h};
    POINT source = {0, 0};
    POINT destination = {workArea.left, workArea.top};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UPDATELAYEREDWINDOWINFO update = {};
    update.cbSize = sizeof(update);
    update.hdcDst = screenDc;
    update.pptDst = &destination;
    update.psize = &size;
    update.hdcSrc = g_renderSurface.memDc;
    update.pptSrc = &source;
    update.pblend = &blend;
    update.dwFlags = ULW_ALPHA;
    update.prcDirty = &dirty;
    UpdateLayeredWindowIndirect(g_hwnd, &update);
    ReleaseDC(nullptr, screenDc);
}

void UpdateScale() {
    const float dpiScale = g_hwnd ? GetDpiForWindow(g_hwnd) / 96.0f : 1.0f;
    const float sw = GetSystemMetrics(SM_CXSCREEN) / dpiScale;
    const float sh = GetSystemMetrics(SM_CYSCREEN) / dpiScale;
    const float fit = (sw >= 1920.0f && sh >= 1080.0f)
        ? 1.0f
        : Clamp(std::min(sw / 1920.0f, sh / 1080.0f), 0.65f, 1.0f);
    g_scale = fit * dpiScale;
}

void HandleClick(int widgetId) {
    switch (widgetId) {
        case WidgetMusic:          OpenMusicFolder(); break;
        case WidgetSearch:         OpenWindowsSearch(); break;
        case WidgetPersonalization: OpenUri(L"ms-settings:personalization"); break;
        case WidgetWifi:
            OpenQuickSettingsDirect(L"ms-actioncenter:controlcenter/wifi",
                                    L"ms-controlcenter:wifi",
                                    L"ms-settings:network-wifi"); break;
        case WidgetHotspot:
            OpenQuickSettingsDirect(L"ms-actioncenter:controlcenter/MobileHotspot",
                                    L"ms-controlcenter:MobileHotspot",
                                    L"ms-settings:network-mobilehotspot"); break;
        case WidgetBluetooth:
            OpenQuickSettingsDirect(L"ms-actioncenter:controlcenter/bluetooth",
                                    L"ms-controlcenter:bluetooth",
                                    L"ms-settings:bluetooth"); break;
        case WidgetMode:
            ToggleDarkMode();
            Render();
            break;
    }
}

void UpdateVisualizerTimer(HWND hwnd) {
    if (IsWidgetEnabled(WidgetMusic))
        SetTimer(hwnd, kVisualizerTimer, kVisualizerTimerMs, nullptr);
    else
        KillTimer(hwnd, kVisualizerTimer);
}

void UpdateLiquidGlassTimer(HWND hwnd) {
    if (IsLiquidGlassTheme()) {
        if (g_liquidGlassUpdateRate > 0)
            SetTimer(hwnd, kLiquidGlassTimer, static_cast<UINT>(1000 / g_liquidGlassUpdateRate), nullptr);
        else
            KillTimer(hwnd, kLiquidGlassTimer);
        CaptureLiquidGlassFrame();
    } else {
        KillTimer(hwnd, kLiquidGlassTimer);
        KillTimer(hwnd, kLiquidGlassWallpaperTimer);
        g_liquidGlassCaptureAvailable = false;
        for (auto& frame : g_liquidGlassFrames) frame.valid = false;
    }
}

// ── WndProc ───────────────────────────────────────────────────────────────────

LRESULT CALLBACK WidgetWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {

        case WM_CREATE: {
            g_hwnd = hwnd;
            MARGINS margins = {-1};
            DwmExtendFrameIntoClientArea(hwnd, &margins);
            SetTimer(hwnd, kTickTimer, kTimerMs, nullptr);
            UpdateVisualizerTimer(hwnd);
            SetTimer(hwnd, kShortcutStateTimer, kShortcutStateTimerMs, nullptr);
            UpdateScale();
            ApplyDefaultWidgetLayout();
            LoadWidgetPositions();
            if (IsWidgetEnabled(WidgetMusic) || IsWidgetEnabled(WidgetVolume)) {
                InitAudio();
                RefreshVolume();
            }
            if (IsWidgetEnabled(WidgetMusic)) {
                InitMediaSessionManager();
                RefreshMusicVisualizer();
            }
            if (IsWidgetEnabled(WidgetBattery)) RefreshBattery();
            RefreshSlowSystemStates();
            if (IsWidgetEnabled(WidgetMode)) g_darkModeState = QueryDarkModeState();
            UpdateLiquidGlassTimer(hwnd);
            Render();
            return 0;
        }

        case WM_TIMER: {
            if (wParam == kTickTimer) {
                bool volumeChanged = IsWidgetEnabled(WidgetVolume) && RefreshVolume();
                bool batteryChanged = IsWidgetEnabled(WidgetBattery) && RefreshBattery();
                if (volumeChanged || batteryChanged ||
                    CurrentMinuteKey() != g_lastRenderedMinute) {
                    Render();
                }
            } else if (wParam == kVisualizerTimer) {
                if (IsWidgetEnabled(WidgetMusic) && RefreshMusicVisualizer()) {
                    RenderMusicVisualizerFrame();
                }
            } else if (wParam == kShortcutStateTimer) {
                if (RefreshSlowSystemStates()) {
                    Render();
                }
            } else if (wParam == kLiquidGlassTimer) {
                if (CaptureLiquidGlassFrame()) Render();
            } else if (wParam == kLiquidGlassWallpaperTimer) {
                KillTimer(hwnd, kLiquidGlassWallpaperTimer);
                if (CaptureLiquidGlassFrame()) Render();
            }
            return 0;
        }

        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            UpdateScale();
            ApplyDefaultWidgetLayout();
            LoadWidgetPositions();
            CaptureLiquidGlassFrame();
            Render();
            return 0;

        case kVolumeChangedMessage:
            Render();
            return 0;

        case kAudioDeviceChangedMessage:
            if (IsWidgetEnabled(WidgetMusic) || IsWidgetEnabled(WidgetVolume)) {
                BindAudioEndpoint();
                if (IsWidgetEnabled(WidgetVolume)) RefreshVolume();
                if (IsWidgetEnabled(WidgetMusic)) RefreshMusicVisualizer();
            }
            Render();
            return 0;

        case WM_SETTINGCHANGE:
            if (wParam == SPI_SETDESKWALLPAPER) {
                SetTimer(hwnd, kLiquidGlassWallpaperTimer, kLiquidGlassWallpaperDelayMs, nullptr);
                return 0;
            }
            if (lParam && wcscmp(reinterpret_cast<PCWSTR>(lParam),
                                 L"ImmersiveColorSet") == 0) {
                const LiveState state = QueryDarkModeState();
                if (state != g_darkModeState) {
                    g_darkModeState = state;
                    Render();
                }
            }
            return 0;

        case kSettingsChangedMessage: {
            const SliderOrientation oldVolumeOrientation = g_volumeWidgetOrientation;
            const SliderOrientation oldBatteryOrientation = g_batteryWidgetOrientation;
            const bool oldSearchVertical          = g_searchWidgetVertical;
            const bool oldPersonalizationVertical = g_personalizationWidgetVertical;
            const bool hadAudioWidgets = IsWidgetEnabled(WidgetMusic) ||
                                         IsWidgetEnabled(WidgetVolume);
            LoadSettings();
            g_musicPlaylist.clear();
            g_musicCurrentPath.clear();
            g_musicCurrentIndex = -1;
            UpdateVisualizerTimer(hwnd);
            const bool hasAudioWidgets = IsWidgetEnabled(WidgetMusic) ||
                                         IsWidgetEnabled(WidgetVolume);
            if (hasAudioWidgets && !hadAudioWidgets) {
                InitAudio();
            } else if (!hasAudioWidgets && hadAudioWidgets) {
                ShutdownAudio();
            }
            if (IsWidgetEnabled(WidgetMusic)) {
                InitMediaSessionManager();
            } else {
                ShutdownMediaSessionManager();
            }
            if (IsWidgetEnabled(WidgetMode))
                g_darkModeState = QueryDarkModeState();
            ApplyDefaultWidgetLayout();
            LoadWidgetPositions();
            ApplyOrientationResizeIfNeeded(oldVolumeOrientation, oldBatteryOrientation,
                                           oldSearchVertical, oldPersonalizationVertical);
            for (Widget& widget : g_widgets)
                if (IsWidgetEnabled(widget.id)) ClampWidgetToDesktop(widget);
            for (LiquidGlassFrame& frame : g_liquidGlassFrames) frame.valid = false;
            UpdateLiquidGlassTimer(hwnd);
            Render();
            return 0;
        }

        case WM_WINDOWPOSCHANGING: {
            // Show Desktop hides the widget through SWP_HIDEWINDOW; strip it
            // before Windows commits the hide.
            WINDOWPOS* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            if (wp && (wp->flags & SWP_HIDEWINDOW)) {
                wp->flags &= ~SWP_HIDEWINDOW;
            }
            return DefWindowProcW(hwnd, msg, wParam, lParam);
        }

        case WM_LBUTTONDOWN: {
            PointF pt = LogicalPointFromLParam(lParam);
            int hit = HitTestWidget(pt);
            if (hit == WidgetVolume && PtInVolumeSlider(pt)) {
                g_draggingSlider = true;
                SetCapture(hwnd);
                SetSystemVolume(VolumeLevelFromPoint(pt, false));
                Render();
                return 0;
            }
            if (hit >= 0) {
                g_dragWidget  = hit;
                g_dragDelta   = PointF(pt.X - g_widgets[hit].rc.X, pt.Y - g_widgets[hit].rc.Y);
                g_dragStart   = pt;
                g_dragMoved   = false;
                SetCapture(hwnd);
            }
            return 0;
        }

        case WM_MOUSEMOVE: {
            PointF pt = LogicalPointFromLParam(lParam);
            if (g_draggingSlider) {
                if (!(wParam & MK_LBUTTON)) {
                    g_draggingSlider = false;
                    ReleaseCapture();
                    return 0;
                }
                SetSystemVolume(VolumeLevelFromPoint(pt, true));
                Render();
                return 0;
            }
            if (g_dragWidget >= 0 && (wParam & MK_LBUTTON)) {
                Widget& widget = g_widgets[g_dragWidget];
                if (std::fabs(pt.X - g_dragStart.X) > 3.0f ||
                    std::fabs(pt.Y - g_dragStart.Y) > 3.0f) {
                    g_dragMoved = true;
                }
                RectF desktop = LogicalDesktopBounds();
                const float maxX = std::max(0.0f, desktop.Width  - widget.rc.Width);
                const float maxY = std::max(0.0f, desktop.Height - widget.rc.Height);
                widget.rc.X = Clamp(pt.X - g_dragDelta.X, 0.0f, maxX);
                widget.rc.Y = Clamp(pt.Y - g_dragDelta.Y, 0.0f, maxY);
                const ULONGLONG now = GetTickCount64();
                const DWORD interval = g_liquidGlassUpdateRate > 0
                    ? static_cast<DWORD>(1000 / g_liquidGlassUpdateRate) : 50;
                if (now - g_lastLiquidGlassDragCapture >= interval) {
                    g_lastLiquidGlassDragCapture = now;
                    CaptureLiquidGlassFrame(g_dragWidget);
                    Render();
                }
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            if (g_dragMoved && g_dragWidget >= 0) {
                SaveWidgetPositions();
                if (CaptureLiquidGlassFrame(g_dragWidget)) Render();
            }
            g_draggingSlider = false;
            g_dragWidget     = -1;
            g_dragMoved      = false;
            return 0;

        case WM_LBUTTONUP: {
            PointF pt          = LogicalPointFromLParam(lParam);
            bool   wasSlider   = g_draggingSlider;
            int    relWidget   = g_dragWidget;
            bool   wasMoved    = g_dragMoved;
            g_draggingSlider   = false;
            if (wasMoved && relWidget >= 0) {
                SaveWidgetPositions();
                CaptureLiquidGlassFrame(relWidget);
                Render();
            }
            g_dragWidget = -1;
            g_dragMoved = false;
            ReleaseCapture();
            if (!wasSlider && !wasMoved && relWidget >= 0 && PtInWidget(g_widgets[relWidget], pt)) {
                if (relWidget == WidgetVolume && PtInVolumeMuteButton(pt)) {
                    ToggleSystemMute();
                    Render();
                } else if (relWidget == WidgetMusic && PtInMusicPlayButton(pt)) {
                    HandleMusicPlayPause();
                    Render();
                } else if (relWidget == WidgetMusic && PtInMusicPreviousButton(pt)) {
                    HandleMusicPrevious();
                    Render();
                } else if (relWidget == WidgetMusic && PtInMusicNextButton(pt)) {
                    HandleMusicNext();
                    Render();
                } else if (relWidget == WidgetMusic) {
                    return 0;
                } else {
                    HandleClick(g_widgets[relWidget].id);
                }
            }
            if (wasMoved && relWidget >= 0)
                SaveWidgetPositions();
            return 0;
        }

        case WM_NCHITTEST: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            return HitTestWidget(LogicalPointFromScreen(pt)) >= 0 ? HTCLIENT : HTTRANSPARENT;
        }

        case WM_QUERYENDSESSION:
            SaveWidgetPositions();
            return TRUE;

        case WM_ENDSESSION:
            if (wParam) SaveWidgetPositions();
            break;

        case WM_DESTROY:
            SaveWidgetPositions();
            KillTimer(hwnd, kTickTimer);
            KillTimer(hwnd, kVisualizerTimer);
            KillTimer(hwnd, kShortcutStateTimer);
            KillTimer(hwnd, kLiquidGlassTimer);
            KillTimer(hwnd, kLiquidGlassWallpaperTimer);
            ShutdownAudio();
            ShutdownMediaSessionManager();
            DestroyRenderSurface();
            DestroyLiquidGlassFrames();
            g_hwnd = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ── UI thread ─────────────────────────────────────────────────────────────────

DWORD WINAPI UiThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    GdiplusStartupInput gdiplusInput;
    GdiplusStartup(&g_gdiplusToken, &gdiplusInput, nullptr);

    HINSTANCE instance = GetModuleHandleW(nullptr);

    WNDCLASSEXW wc = {};
    wc.cbSize        = sizeof(wc);
    wc.hInstance     = instance;
    wc.lpfnWndProc   = WidgetWndProc;
    wc.lpszClassName = kClassName;
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);

    RECT workArea = DesktopWorkArea();
    int w = workArea.right  - workArea.left;
    int h = workArea.bottom - workArea.top;
    int x = workArea.left;
    int y = workArea.top;

    g_hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kClassName,
        L"Windhawk Desktop Glass Widgets",
        WS_POPUP,
        x, y, w, h,
        nullptr, nullptr, instance, nullptr);

    if (g_hwnd) {
        SetWindowPos(g_hwnd, HWND_BOTTOM, x, y, w, h,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
        Render();
    }

    MSG msg;
    while (!g_unloading && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_hwnd) DestroyWindow(g_hwnd);
    UnregisterClassW(kClassName, instance);
    GdiplusShutdown(g_gdiplusToken);
    CoUninitialize();
    return 0;
}

}  // namespace

// ── Windhawk boilerplate ──────────────────────────────────────────────────────

BOOL WhTool_ModInit() {
    g_unloading = false;
    LoadSettings();
    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, &g_uiThreadId);
    return g_uiThread != nullptr;
}

void WhTool_ModUninit() {
    g_unloading = true;
    if (g_uiThreadId) PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 3000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
}

void WhTool_ModSettingsChanged() {
    if (g_hwnd) PostMessageW(g_hwnd, kSettingsChangedMessage, 0, 0);
    else        LoadSettings();
}

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0)
        return FALSE;

    bool isExcluded = false, isToolModProcess = false, isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) { Wh_Log(L"CommandLineToArgvW failed"); return FALSE; }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service")       == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop")  == 0) {
            isExcluded = true; break;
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
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) { Wh_Log(L"CreateMutex failed"); ExitProcess(1); }
        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID); ExitProcess(1);
        }
        if (!WhTool_ModInit()) ExitProcess(1);

        IMAGE_DOS_HEADER* dosHeader  = (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders  =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);
        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint    = (BYTE*)dosHeader + entryPointRVA;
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
            Wh_Log(L"GetModuleFileName failed"); return;
    }

    WCHAR commandLine[MAX_PATH + 2 +
                      (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) { Wh_Log(L"No kernelbase.dll/kernel32.dll"); return; }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        WINBOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION, PHANDLE);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule, "CreateProcessInternalW");
    if (!pCreateProcessInternalW) { Wh_Log(L"No CreateProcessInternalW"); return; }

    STARTUPINFO si { .cb = sizeof(STARTUPINFO), .dwFlags = STARTF_FORCEOFFFEEDBACK };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed"); return;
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


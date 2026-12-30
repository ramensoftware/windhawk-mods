// ==WindhawkMod==
// @id              separate-system-tray-icons
// @name            Separate System Tray Icons
// @description     Separate Windows 11 Quick Settings into tray buttons, with a Battery flyout, display brightness controls, Project and Cast.
// @version         2.0.0
// @author          Asteski
// @license         GPL-3.0
// @github          https://github.com/Asteski
// @include         explorer.exe
// @include         ShellHost.exe
// @include         ShellExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lshell32 -lole32 -loleaut32 -lruntimeobject -luuid -liphlpapi -lwlanapi -lbthprops -ldwmapi -lshlwapi -lpropsys -lgdi32 -lwindowscodecs -lwbemuuid -ladvapi32 -ldwrite
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Separate System Tray Icons

Replaces the grouped Windows 11 system tray button with separate sound,
Bluetooth, network, Control Center, and battery buttons. The original grouped
button is hidden while the mod is active and restored when it is unloaded.

![Demonstration](https://raw.githubusercontent.com/Asteski/Windhawk-Mods/6e4c8414636e04958478b1ced5fe7064684a2ad8/img/separate-system-tray-icons/separate-system-tray-icons-v2.gif)

Buttons use XAML controls with font glyphs and vector artwork, keeping the
icons sharp at different display scales. The button for an open flyout stays
highlighted using the native checked state until the flyout closes or switches.

Buttons:

- Bluetooth -> Bluetooth flyout
- Network -> Network flyout
- Sound -> Sound output by default, Control Center or the legacy volume mixer
- Control Center -> Control Center or a custom action
- Battery -> Battery flyout by default, Control Center or a custom action
- Project -> Windows projection panel
- Cast -> Windows wireless display panel

Use Enter or Space to activate a focused button. Press Shift+F10 or the Menu key
to open its context menu.

## Developer styling

**Advanced > Disable flyout dismissal** keeps flyouts open after outside clicks
for inspection and styling. It is off by default. Control Center and its pages
use a build-dependent native hook; the Battery flyout and XAML menus disable
light-dismiss on their own popups. Click the related tray button again or press
Escape to close a flyout; outside clicks leave it open.
This does not change legacy Win32 menu dismissal.

## Custom actions

Select **Custom action** for Control Center, Battery or a supported
middle-click action. The action formats are adapted from
[Ultimate Custom Tray](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/ultimate-custom-tray.wh.cpp)
by [Salyts](https://github.com/Salyts), under the MIT license.

| Format | Example |
| --- | --- |
| Absolute file or folder path | `"C:\Program Files\app.exe"` |
| Folder or file by name | `~Downloads` |
| Command Prompt | `cmd:control` |
| PowerShell | `ps:Start-Process notepad` |
| Explicit keyboard shortcut | `key:Ctrl+Shift+Esc` |
| Web URL | `web:https://windhawk.net/` |
| Windows Settings page | `ms-settings:bluetooth` |

`powershell:` and `hotkey:` are aliases. Shortcuts support Ctrl, Alt, Shift and
Win keys.

## Credits and overlapping features

**Drag to reorder tray buttons** and **Control Center display brightness**
(DDC/CI and HDR SDR-content brightness) include code adapted from
[Refined Quick Settings, Sound & Separate Tray Icons](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/refined-quick-settings-and-sound.wh.cpp)
by [HeyOkay](https://github.com/HeyOkay), licensed under GPL-3.0-only.

These features keep tray ordering and display brightness available alongside
this mod's separated buttons and Battery flyout. When using Refined too, enable
the separate tray buttons and added brightness row in only one mod.

## Compatibility

This mod supports the primary taskbar on Windows 11 x64. Native flyouts,
battery data and display controls depend on the Windows build, drivers
and hardware. The tray buttons and battery flyout run in Explorer. The
brightness and master volume rows run in the Windows shell host.

If your Windows build does not support `ms-controlcenter:`, choose
**Custom action** and enter `key:Win+A` to open Control Center.

## Taskbar Styler targets

The injected buttons normally use `SystemTray.OmniButton`. If a fallback is
needed, the mod logs the actual control class and keeps the same button names.

| Target | Description |
| --- | --- |
| `SystemTray.OmniButton#SeparateQuickSettingsXamlBluetooth` | Bluetooth button and its native template/hit target. |
| `SystemTray.OmniButton#SeparateQuickSettingsXamlNetwork` | Network button. |
| `SystemTray.OmniButton#SeparateQuickSettingsXamlSound` | Sound button, including wheel and middle-click handling. |
| `SystemTray.OmniButton#SeparateQuickSettingsXamlControlCenter` | Separate Control Center button. The mod hides the original grouped button. |
| `SystemTray.OmniButton#SeparateQuickSettingsXamlBattery` | Separate Battery tray button. Its click action can open the built-in battery flyout. |
| `SystemTray.OmniButton#SeparateQuickSettingsXamlProject` | Optional Project button. |
| `SystemTray.OmniButton#SeparateQuickSettingsXamlCast` | Optional Cast button. |
| `StackPanel#SeparateTrayBatteryContent` | Battery glyph and percentage aligned with the taskbar orientation. |
| `StackPanel#SeparateTrayBatteryContent > Grid#SeparateTrayIconLayers > FontIcon#SeparateTrayIconPrimary` | The complete Classic battery icon in the tray, including its charge level and status indicator. In Modern mode, this target styles the battery outline. |
| `TextBlock#SeparateTrayBatteryPercentage` | Battery percentage text. |
| `StackPanel#SeparateTraySoundContent` | Sound glyph and volume percentage layout. |
| `TextBlock#SeparateTraySoundPercentage` | Volume percentage text, including the percent sign. |
| `Grid#SeparateTrayIconLayers` | Layered glyph host. Battery has its own measured dimensions. Other buttons use a 16-by-16 host. |
| `FontIcon#SeparateTrayIconPrimary` | Main status or output-device glyph. |
| `FontIcon#SeparateTrayIconUnderlay` | Theme-aware grey underlying glyph, where applicable. |
| `FontIcon#SeparateTrayIconOverlay` | Additional status layer, including Bluetooth's unavailable indicator and battery charge-level fill. |
| `Viewbox#SeparateTrayBatteryEnergySaverOverlay` | Scalable Energy saver leaf overlay. |
| `Path#SeparateTrayLeafBody` | Curved leaf from Segoe Fluent Icons E86B, with a theme-aware fill. |
| `Path#SeparateTrayLeafOutline` | Contrasting outline behind the leaf. |
| `MenuFlyoutPresenter#SeparateTrayContextMenuPresenter` | WinUI context menu presenter, named when the menu opens. |

The layer names are shared across buttons. An unqualified layer selector affects
all matching buttons. This example sets the primary glyph size.

```yaml
controlStyles:
  - target: FontIcon#SeparateTrayIconPrimary
    styles:
      - FontSize=16
```

### Control Center brightness row

| Target | Element |
| --- | --- |
| `Grid#SeparateTrayHdrBrightnessRow` | Added brightness row above volume. |
| `Button#SeparateTrayBrightnessIcon` | Sun icon host. |
| `ControlCenter.AsyncSlider#SeparateTrayHdrSdrBrightnessSlider` | Windows brightness slider. The fallback uses `Slider` with the same name. |

### Battery flyout

The four styles share the same flyout in Explorer. The presenter uses
`RenderTransform` and `Clip` during opening and dismissal. For custom
styling, target the inner elements to avoid interfering with the animation.

| Target | Element |
| --- | --- |
| `FlyoutPresenter#SeparateTrayBatteryFlyoutPresenter` | Native flyout surface and border. |
| `Grid#SeparateTrayBatteryFlyoutContent` | Complete battery panel. |
| `Grid#BatteryOverview`, `Grid#BatteryInformation` | Overview and subpage containers. |
| `TextBlock#BatteryPanelHeading`, `TextBlock#BatteryPageHeading` | Overview and subpage headings. |
| `TextBlock#BatteryCharge`, `TextBlock#BatteryStatus` | Percentage and charging/time status. |
| `Path#SettingsBatteryOutline`, `Path#SettingsBatteryFill` | Windows Settings battery layers in Modern mode. |
| `FontIcon#ClassicBatterySymbol` | Classic battery glyph on the overview. |
| `Viewbox#BatteryFlyoutLeaf` | Energy saver leaf on the overview battery. |
| `Slider#PowerModeSlider` | Three-position power mode slider. |
| `Button#BatteryDetailsTile`, `Button#BatteryUsageTile`, `ToggleButton#BatteryEnergySaverTile` | Quick actions in Default and Alternative. |
| `Button#BatteryDetails`, `Button#BatteryUsage` | Footer shortcuts in Compact and Minimal. |
| `Button#OpenPowerReport` | Battery report shortcut in all four styles. |
| `Grid#BatteryDetailRows`, `StackPanel#BatteryUsageRows` | Battery details and Battery usage content. |
| `Button#BatteryPageBack`, `Button#BatteryUsageSort` | Subpage navigation and usage sorting. |
| `Border#BatteryFooter`, `Button#OpenPowerSettings` | Footer surface and Windows settings shortcut. |

### Styling limitations

The mod refreshes glyphs, foreground colors, visibility, overlay font sizes,
and button dimensions as state changes. Styles for those properties can be
overwritten by the next update. Stable names provide selectors, but external
stylers may not observe every dynamically created element. In particular, the
menu presenter receives its name after creation.

*/
// ==/WindhawkModReadme==

/*
Custom-action portions adapted from Ultimate Custom Tray by Salyts:

MIT License

Copyright (c) 2026 Salyts

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

// ==WindhawkModSettings==
/*
- appearance:
    - iconSize: default
      $name: System tray icon size
      $description: "Dynamic follows Windows' native tray glyph size as the taskbar changes. Fixed modes affect this mod's icons, including their glyph layers. Small battery icon only keeps the other icons at default size."
      $options:
      - default: Default
      - small: Small
      - dynamic: Dynamic
      - small_battery: Small battery icon only
    - increaseChevronSize: false
      $name: Increase chevron size
      $description: Increase the chevron glyph to 16 px to match the tray icons' size.
    - lockTrayPositions: false
      $name: Lock tray button positions
      $description: Prevent dragging the buttons added by this mod. The saved order and click actions stay unchanged.
    - iconPaddingHorizontal: 0
      $name: Horizontal padding
      $description: "Extra space on the left and right of each Sound, Bluetooth, Network, Control Center and Battery button, outside its highlight. Range 0-32 DIPs; 0 preserves existing spacing. Glyph and highlight dimensions are unchanged."
    - iconPaddingVertical: 0
      $name: Vertical padding
      $description: "Extra space above and below each Sound, Bluetooth, Network, Control Center and Battery button, outside its highlight. Range 0-32 DIPs; 0 preserves existing spacing. Glyph and highlight dimensions are unchanged."
  $name: Appearance
- visibility:
    - showSoundButton: true
      $name: Sound
    - showBluetoothButton: true
      $name: Bluetooth
    - showNetworkButton: true
      $name: Network
    - showControlCenterButton: true
      $name: Control Center
    - showBatteryButton: true
      $name: Battery
    - showProjectButton: false
      $name: Project
    - showCastButton: false
      $name: Cast
    - disableTroubleshootingOptions: false
      $name: Disable troubleshooting options
      $description: Hide troubleshooting commands from the Bluetooth, network, and sound tray menus.
    - swapTroubleshootingWithBottom: false
      $name: Swap troubleshooting position
      $description: "Move troubleshooting to the bottom of Bluetooth, network, and sound menus, swapping it with the bottom action(s). When troubleshooting is hidden, the other actions still move to the top."
  $name: Visibility
- sound:
    - soundClickAction: sound_output
      $name: Sound click action
      $description: "What happens when the separated sound icon is clicked. Open sound output displays the native Windows flyout."
      $options:
      - quick_settings: Open Control Center
      - sound_output: Open sound output
      - sndvol: Open legacy volume mixer
    - middleClickAction: toggle_mute
      $name: Middle-click action
      $options:
      - toggle_mute: Toggle mute
      - custom: Custom action
    - middleClickCustomAction: ""
      $name: Custom middle-click action
      $description: "Used when Middle-click action is Custom action. Uses the same action formats as Control Center custom actions."
    - volumeWheelStep: "0"
      $name: Volume scroll step
      $description: "Volume change per mouse-wheel notch over Sound, or Control Center when its wheel action is Adjust volume. System default uses Windows' normal volume steps."
      $options:
      - "0": System default
      - "1": 1%
      - "5": 5%
      - "10": 10%
    - switchOutputHotkey: ""
      $name: Switch sound output hotkey
      $description: "Cycle through active output devices in the Sound menu order. Leave empty to disable. Use a shortcut such as Ctrl+Alt+F9."
    - showMasterVolumeInOutputPicker: true
      $name: Show master volume in Sound output
      $description: "Add a master volume slider and mute button above the application sliders in the Windows 11 Sound output flyout. Close and reopen the flyout after changing this option. Do not combine with another mod that inserts a master-volume row into the same flyout."
    - legacyMixerIcons: false
      $name: Legacy mixer icons in Sound output
      $description: Show the current output device on the master slider and a display and speaker icon on System sounds.
      #! $hideIf: {showMasterVolumeInOutputPicker: false}
    - soundIconFollowsOutputDevice: false
      $name: Sound glyph follows output device
      $description: "When enabled, the sound icon uses an output-device glyph for headphones, speakers, display audio, etc. Muted/unavailable audio still uses the normal mute glyph."
    - constantVolumeWidth: false
      $name: Constant width with volume percentage
      $description: "Keep the Sound button width constant when Volume percentage is enabled in its context menu. Right-align the percentage so spare space stays between the glyph and the number."
    - showCurrentlyPlayingInSoundTooltip: true
      $name: Show currently playing in tooltip
    - showLegacyMenuItems: true
      $name: Show legacy sound menu items
      $description: Show Sounds and Open volume mixer in the Sound context menu.
  $name: Sound
- bluetooth:
    - middleClickAction: toggle_bluetooth
      $name: Middle-click action
      $options:
      - toggle_bluetooth: Toggle Bluetooth
      - custom: Custom action
    - middleClickCustomAction: ""
      $name: Custom middle-click action
      $description: "Used when Middle-click action is Custom action. Supports the same action formats as Control Center custom actions."
    - hotkey: ""
      $name: Flyout hotkey
      $description: "Global shortcut to open or dismiss the Bluetooth flyout. Leave empty to disable. Use modifiers such as Ctrl+Win+B."
    - changeGlyphWhenDisabled: true
      $name: Show unavailable Bluetooth indicator
      $description: Change the Bluetooth icon appearance while Bluetooth is off.
    - showConnectedDevicesInTooltip: true
      $name: Show connected devices in tooltip
      $description: Includes each device's battery percentage when Windows provides it.
    - showLegacyMenuItems: true
      $name: Show legacy Bluetooth menu items
      $description: "Show Send a File and Receive a File. When disabled, Connect a new device opens Bluetooth settings and tries to invoke its Add device button."
  $name: Bluetooth
- network:
    - middleClickAction: toggle_wifi
      $name: Middle-click action
      $description: Toggle Wi-Fi turns wireless networking on or off; Ethernet connections are unaffected.
      $options:
      - toggle_wifi: Toggle Wi-Fi
      - custom: Custom action
    - middleClickCustomAction: ""
      $name: Custom middle-click action
      $description: "Used when Middle-click action is Custom action. Supports the same action formats as Control Center custom actions."
    - hotkey: ""
      $name: Flyout hotkey
      $description: "Global shortcut to open or dismiss the Network flyout. Leave empty to disable. Ctrl+Win+N replaces the Windows Narrator settings shortcut."
    - showSignalStrengthInTooltip: true
      $name: Show signal strength in tooltip
    - speedTestUrl: "https://www.speedtest.net/run"
      $name: Speed test custom URL
      $description: Website opened by Perform speed test. Enter a full http:// or https:// address.
  $name: Network
- controlCenter:
    - actionMode: default
      $name: Control Center click action
      $description: "Open Control Center requires a Windows version with the ms-controlcenter URI. On older Windows versions, select Custom action and enter key:Win+A."
      $options:
      - default: Open Control Center
      - custom: Custom action
    - controlCenterAction: ""
      $name: Custom action
      $description: "Used when Custom action is selected. Supports file paths, ~ folders, cmd:, ps:, powershell:, key:, hotkey:, web:, and ms-settings: actions."
    - middleClickCustomAction: ""
      $name: Custom middle-click action
      $description: "Leave empty to do nothing. Supports the same action formats as Control Center custom actions."
    - wheelAction: none
      $name: Mouse wheel action
      $description: "Choose what happens when scrolling over the Control Center icon. Volume uses the Sound volume scroll step. Brightness adjusts the display under the pointer by 5 percentage points per notch where supported."
      $options:
      - none: None
      - volume: Adjust volume
      - brightness: Adjust brightness
    - showDisplayBrightness: true
      $name: Show display brightness slider
      $description: "Add a brightness slider above volume when Windows has no usable brightness slider. Compatible external monitors use DDC/CI or, on HDR displays, Windows' SDR content brightness. HDR peak brightness is unchanged."
    - controlCenterGlyph: F4C3
      $name: Control Center glyph
  $name: Control Center
- battery:
    - actionMode: battery_flyout_winui3
      $name: Battery click action
      $description: "Battery flyout uses the selected style. The native Power & battery page requires a Windows build with that Control Center tile. For older builds, use Custom action with key:Win+A."
      $options:
      - battery_flyout_winui3: Battery flyout
      - default: Open Control Center
      - power_battery: Open Power & battery flyout
      - custom: Custom action
    - customAction: ""
      $name: Custom action
      $description: "Used when Custom action is selected. Leave empty to do nothing. Supports file paths, ~ folders, cmd:, ps:, powershell:, key:, hotkey:, web:, and ms-settings: actions."
    - mainFlyoutStyle: default
      $name: Battery flyout style
      $description: "Compact hides the heading and uses a smaller percentage and battery icon. Minimal keeps them full size. Both put Battery details, Battery usage and Power report in the footer."
      $options:
      - default: Default
      - alternative: Alternative
      - compact: Compact
      - minimal: Minimal
    - iconStyle: modern
      $name: Battery icon style
      $description: "Choose the icon for the tray and battery flyout. Classic uses the earlier monochrome Windows 11 icons with a built-in Energy saver leaf."
      $options:
      - modern: Modern
      - classic: Classic
    - middleClickAction: toggle_energy_saver
      $name: Middle-click action
      $options:
      - toggle_energy_saver: Toggle Energy saver
      - custom: Custom action
    - middleClickCustomAction: ""
      $name: Custom middle-click action
      $description: "Used when Middle-click action is Custom action. Supports the same action formats as Control Center custom actions."
    - hotkey: ""
      $name: Flyout hotkey
      $description: "Global shortcut to open or dismiss the Battery flyout, regardless of Battery click action. Requires a visible Battery tray button. Leave empty to disable. Use modifiers such as Ctrl+Win+A."
    - showPercentage: follow
      $name: Show battery percentage
      $description: "Only the context menu option adds a Battery percentage toggle. It stays in sync with Windows Settings. Always and Never affect only this mod."
      $options:
      - follow: Follow Windows settings
      - always: Always
      - never: Never
      - context_menu: Toggle from context menu
    - matchOtherButtonSize: false
      $name: Match other buttons' size without percentage
      $description: "Use the same button and highlight dimensions as the other tray icons when battery percentage is hidden. When disabled, keep the wider horizontal battery button. Percentage-enabled layout is unchanged."
    - energySaverLeafGlyph: true
      $name: Show Leaf in Energy saver mode
      $description: Show a leaf on the tray and flyout battery icons when Energy saver is active on battery power. Charging indicators take priority when plugged in. The leaf is white in dark mode and black in light mode by default.
      #! $hideIf: {iconStyle: classic}
    - keepOrangeBatteryFill: false
      $name: Keep orange battery fill
      $description: Keep the Windows Energy saver color inside the battery while the leaf is visible and the device is running on battery power.
      #! $hideIf: {iconStyle: classic, energySaverLeafGlyph: false}
    - useGreenLeaf: false
      $name: Use green leaf
      $description: Show a green Energy saver leaf in both light and dark modes.
      #! $hideIf: {iconStyle: classic, energySaverLeafGlyph: false}
  $name: Battery
- project:
    - hideWhenSingleMonitor: false
      $name: Hide Project icon when only one monitor is connected
      $description: "Hide the Project tray button when only one display is available. Connected displays that are turned off in Windows still count, so Project can turn them back on."
    - glyph: EBC6
      $name: Project glyph
      $description: "Segoe Fluent Icons hexadecimal code point, for example E7F4 or EBC6."
  $name: Project
- cast:
    - glyph: F117
      $name: Cast glyph
      $description: Segoe Fluent Icons hexadecimal code point.
  $name: Cast
- advanced:
    - disableFlyoutDismissal: false
      $name: Disable flyout dismissal
      $description: "Developer styling aid: keep Control Center and its pages, the Battery flyout, and XAML context menus open when clicking outside. Click the related tray button again, or press Escape, to close it. Native flyout support depends on the Windows build."
  $name: Advanced
*/
// ==/WindhawkModSettings==

// WIN32_LEAN_AND_MEAN must be a compiler option: Windhawk preincludes windows.h.
#include <winsock2.h>
#include <ws2tcpip.h>
#include <objbase.h>
#include <mmsystem.h>
#include <windhawk_utils.h>
#include <memory>
#include <functional>
#include <winrt/Windows.System.h>

#include <windows.h>
#include <inspectable.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <dwmapi.h>
#include <shlobj.h>
#include <uiautomationclient.h>
#include <tlhelp32.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <functiondiscoverykeys_devpkey.h>
#include <netlistmgr.h>
#include <propsys.h>
#include <propkey.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <commoncontrols.h>
#include <iphlpapi.h>
#include <iprtrmib.h>
#include <wlanapi.h>
#include <bluetoothapis.h>
#include <dbt.h>
#include <wbemidl.h>
#include <climits>
#include <netioapi.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cwchar>
#include <cwctype>
#include <cstring>
#include <new>
#include <unordered_map>
#include <string>
#include <string_view>
#include <vector>
#include <optional>
#include <deque>
#include <mutex>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Automation.Provider.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/base.h>

namespace wf = winrt::Windows::Foundation;
namespace wfc = winrt::Windows::Foundation::Collections;
namespace wmc = winrt::Windows::Media::Control;
namespace wdr = winrt::Windows::Devices::Radios;
namespace wu = winrt::Windows::UI;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxa = winrt::Windows::UI::Xaml::Automation;
namespace wuc = winrt::Windows::UI::Xaml::Controls;
namespace wucp = winrt::Windows::UI::Xaml::Controls::Primitives;
namespace wuxi = winrt::Windows::UI::Xaml::Input;
namespace wuxmk = winrt::Windows::UI::Xaml::Markup;
namespace wuxm = winrt::Windows::UI::Xaml::Media;


enum class BatteryPanelStyle : unsigned { None, Main };
enum class BatteryOverviewStyle : unsigned { Default=1, Alternative, Compact, Minimal };

static constexpr BatteryPanelStyle BatteryPanelForAction(std::wstring_view action) noexcept {
    // Existing installations may still have the retired action saved.
    if (action == L"battery_flyout_history") return BatteryPanelStyle::Main;
    if (action == L"battery_flyout_winui3" || action == L"battery_flyout")
        return BatteryPanelStyle::Main;
    return BatteryPanelStyle::None;
}
static_assert(BatteryPanelForAction(L"battery_flyout_history") == BatteryPanelStyle::Main);
static_assert(BatteryPanelForAction(L"battery_flyout_winui3") == BatteryPanelStyle::Main);
static_assert(BatteryPanelForAction(L"battery_flyout") == BatteryPanelStyle::Main);
static_assert(BatteryPanelForAction(L"custom") == BatteryPanelStyle::None);
static_assert(BatteryPanelForAction(L"default") == BatteryPanelStyle::None);

static std::atomic<BatteryPanelStyle> g_selectedBatteryPanel{BatteryPanelStyle::None};
static std::atomic<BatteryOverviewStyle> g_batteryOverviewStyle{BatteryOverviewStyle::Default};
enum class TrayWheelAction { None, Volume, Brightness };
namespace DisplayBrightness {
    static void QueueWheel(HMONITOR monitor, int steps);
    static void StopWorker();
}
struct Settings {
    bool lockTrayPositions = false;
    bool nativePowerBattery = false;
    bool soundMiddleClickToggleMute = true;
    std::wstring soundMiddleClickAction;
    bool bluetoothMiddleClickToggle = false;
    std::wstring bluetoothMiddleClickAction;
    bool networkMiddleClickToggle = false;
    std::wstring networkMiddleClickAction;
    std::wstring controlCenterMiddleClickAction;
    bool batteryMiddleClickToggle = false;
    std::wstring batteryMiddleClickAction;
    std::wstring soundClickAction = L"sound_output";
    int volumeWheelStep = 0;
    TrayWheelAction controlCenterWheelAction = TrayWheelAction::None;
    bool showLegacySoundMenuItems = true;
    bool showLegacyBluetoothMenuItems = true;
    bool showProjectButton = false;
    bool hideProjectWhenSingleMonitor = false;
    bool showCastButton = false;
    std::wstring controlCenterGlyph = L"F4C3";
    std::wstring projectGlyph = L"EBC6";
    std::wstring castGlyph = L"F117";
    std::wstring controlCenterAction = L"ms-controlcenter:";
    std::wstring batteryAction;
    bool batteryCustomAction = false;
    bool showConnectedDevicesInTooltip = true;
    bool changeBluetoothGlyphWhenDisabled = true;
    bool showSignalStrengthInTooltip = true;
    std::wstring speedTestUrl = L"https://www.speedtest.net/run";
    bool showBluetoothButton = true;
    bool showNetworkButton = true;
    bool showSoundButton = true;
    bool showControlCenterButton = true;
    bool showBatteryButton = true;
    std::wstring trayIconSizeMode = L"default";
    bool classicBatteryIcon = false;
    std::wstring batteryShowPercentage = L"follow";
    bool batteryMatchOtherButtonSize = false;
    bool energySaverLeafGlyph = true;
    bool keepOrangeBatteryFill = false;
    bool useGreenLeaf = false;
    bool showCurrentlyPlayingInSoundTooltip = true;
    bool soundIconFollowsOutputDevice = false;
    bool showVolumePercentage = false;
    bool constantVolumeWidth = false;
    std::wstring buttonOrder = L"sound,bluetooth,network,controlcenter,battery";
    bool disableTroubleshootingOptions = false;
    bool swapTroubleshootingWithBottom = false;
    bool increaseChevronSize = false;
    int iconPaddingHorizontal = 0;
    int iconPaddingVertical = 0;
};

enum class NetworkKind {
    Disconnected,
    Ethernet,
    Wifi,
    WifiConnecting,
    WifiDisconnected,
    WifiDisabled,
};

struct NetworkState {
    NetworkKind kind = NetworkKind::Disconnected;
    ULONG signal = 0;
    std::wstring name;
    bool internetAccess = false;
};

struct SoundState {
    bool available = false;
    bool muted = false;
    float volume = 0.0f;
    std::wstring outputName;
    EndpointFormFactor outputFormFactor = UnknownFormFactor;
};

struct AudioOutputEndpoint {
    std::wstring id;
    std::wstring name;
    bool isDefault = false;
};

static void UpdateDynamicXamlIcons();
static void RefreshTrayCheckedStates();
static void ClearTrayCheckedStates();
static void RequestTrayCheckedRefresh();
enum class ButtonKind;
static void AttachTrayCheckedState(wux::FrameworkElement const&,ButtonKind);
static void PostTrayRefresh(bool radiosChanged);
static void RefreshBatteryMenuItems();
static void RefreshEmbeddedBatteryFlyout();
static void CloseEmbeddedBatteryFlyout();
static void ToggleTrayEnergySaver();
static bool TryApplyNativeNetworkGlyphs();
static bool TryApplyNativeSoundGlyphs();
static bool TryApplyNativeBatteryGlyphs(wuxm::Brush const& fill);
static void ApplyNativeBatteryFont();
static void RequestBluetoothTooltipRefresh();
enum TrayRefreshReason : unsigned {
    RefreshAudio = 1u << 0,
    RefreshAudioDevices = 1u << 1,
    RefreshNetwork = 1u << 2,
    RefreshRadios = 1u << 3,
    RefreshPower = 1u << 4,
    RefreshMedia = 1u << 5,
    RefreshAudioWork = 1u << 6,
    RefreshDisplay = 1u << 7,
    RefreshProjectTargets = 1u << 8,
    RefreshAll = RefreshAudio | RefreshAudioDevices | RefreshNetwork |
                 RefreshRadios | RefreshPower | RefreshMedia | RefreshDisplay,
};
static void RequestTrayRefresh(unsigned reasons);
static void EnsureTrayRefreshWindow();
static void DestroyTrayRefreshWindow();
static void RemoveXamlButtons();
static void StopTrayReorder();
static void EnsureTrayReorder();
static ULONGLONG g_trayDragSuppressUntil=0;
static void StartStatusEvents(HWND hwnd);
static void StopStatusEvents();
static void StopStatusEventsAsync();
static void RestoreGridTrayMutation();
static void RefreshMediaTooltipInfoFromStatusWorker();
static winrt::hstring GetNetworkGlyph(NetworkState const& state);
static NetworkState g_displayNetworkState;

// Status collection can involve RPC to the audio, WLAN and network-list
// services. Keep that work on the status worker; the taskbar UI thread only
// consumes this snapshot while it updates XAML.
struct StatusSnapshot {
    bool bluetoothAvailable = false;
    NetworkState network;
    SoundState sound;
    std::vector<AudioOutputEndpoint> audioOutputs;
    std::optional<DISPLAYCONFIG_TOPOLOGY_ID> projectTopology;
    unsigned projectTargets = 0; // 0 is unknown; 2 means two or more.
    bool ready = false;
};
static SRWLOCK g_statusSnapshotLock = SRWLOCK_INIT;
static StatusSnapshot g_statusSnapshot;
static std::atomic<bool> g_watchProjectTargets{false};

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void*, void*);
using TaskbarHost_FrameHeight_t = int(WINAPI*)(void*);
using Std_Ref_Decref_t = void(WINAPI*)(void*);
using TrayUI_StartTaskbar_t = void(WINAPI*)(void*);

static Settings g_settings;
static HWND g_taskbarWnd = nullptr;
[[clang::no_destroy]] static wux::FrameworkElement g_bluetoothButton{nullptr};
[[clang::no_destroy]] static wux::FrameworkElement g_networkButton{nullptr};
[[clang::no_destroy]] static wux::FrameworkElement g_soundButton{nullptr};
[[clang::no_destroy]] static wux::FrameworkElement g_batteryButton{nullptr};
[[clang::no_destroy]] static wux::FrameworkElement g_compactGroupedButton{nullptr};
[[clang::no_destroy]] static wux::FrameworkElement g_extraButtons[2]{nullptr, nullptr};
static std::wstring g_projectTooltipCache;
static std::wstring g_controlCenterTooltipCache;
static std::wstring g_castTooltipCache;
struct IconLayers {
    wuc::Grid host{nullptr};
    wuc::FontIcon underlay{nullptr};
    wuc::FontIcon primary{nullptr};
    wuc::FontIcon overlay{nullptr};
};

[[clang::no_destroy]] static IconLayers g_bluetoothIcon;
[[clang::no_destroy]] static IconLayers g_networkIcon;
[[clang::no_destroy]] static wf::IInspectable g_nativeNetworkViewModel{nullptr};
static std::atomic<bool> g_nativeNetworkSourceDirty{true};
[[clang::no_destroy]] static wf::IInspectable g_nativeSoundViewModel{nullptr};
[[clang::no_destroy]] static winrt::weak_ref<wux::FrameworkElement> g_nativeBatteryElement;
[[clang::no_destroy]] static wf::IInspectable g_nativeBatteryViewModel{nullptr};
[[clang::no_destroy]] static wuxm::FontFamily g_nativeBatteryFont{nullptr};
static ULONGLONG g_nextNativeBatteryFontSearch = 0;
static double g_nativeBatteryGlyphWidth = NAN;
static double g_nativeBatteryGlyphHeight = NAN;
static double g_nativeBatteryGlyphFontSize = 16;
static bool g_usingNativeBatteryGlyphs = false;
static ULONGLONG g_nextNativeBatterySearch = 0;
[[clang::no_destroy]] static wuxmk::IXamlMetadataProvider g_trayMetadataProvider{nullptr};
static bool g_usingNativeNetworkGlyphs = false;
static bool g_usingNativeSoundGlyphs = false;
static ULONGLONG g_nextNativeSoundSearch = 0;
[[clang::no_destroy]] static IconLayers g_soundIcon;
[[clang::no_destroy]] static IconLayers g_compactGroupedIcon;
[[clang::no_destroy]] static IconLayers g_extraIcons[2];
[[clang::no_destroy]] static IconLayers g_batteryIcon;
[[clang::no_destroy]] static wux::FrameworkElement g_batteryLeafIcon{nullptr};
[[clang::no_destroy]] static wuc::TextBlock g_batteryPercentageText{nullptr};
[[clang::no_destroy]] static wuc::StackPanel g_batteryContent{nullptr};
[[clang::no_destroy]] static wuc::StackPanel g_soundContent{nullptr};
[[clang::no_destroy]] static wuc::TextBlock g_soundPercentageText{nullptr};
static double g_soundPercentageReservedWidth = 0;
static std::atomic<int> g_batteryPercentageEnabled{-1};
static std::wstring g_batteryTooltipCache;


struct MediaTooltipInfo {
    bool hasMedia = false;
    bool paused = false;
    std::wstring appName;
    std::wstring title;
    std::wstring artist;
};

static std::wstring g_bluetoothTooltipCache;
static std::wstring g_networkTooltipCache;
static std::wstring g_soundTooltipCache;
[[clang::no_destroy]] static wuc::MenuFlyout g_activeTrayContextFlyout{nullptr};
[[clang::no_destroy]] static wuc::Panel g_trayPanel{nullptr};
[[clang::no_destroy]] static wux::FrameworkElement g_trayControlCenterButton{nullptr};
[[clang::no_destroy]] static wux::FrameworkElement g_originalGroupedButton{nullptr};
[[clang::no_destroy]] static wux::Style g_nativeGroupedButtonStyle{nullptr};
[[clang::no_destroy]] static wux::Style g_nativeNotifyIconStyle{nullptr};
static wux::Visibility g_originalGroupedVisibility = wux::Visibility::Visible;
static double g_originalGroupedWidth = NAN;
static double g_originalGroupedMinWidth = 0;
static double g_originalGroupedMaxWidth = INFINITY;
// Match the compact tray's individual icon width before any ordinary
// NotifyIconView is available. A visible native icon overrides this fallback.
static double g_trayButtonWidth = 28;
static double g_trayButtonHeight = 32;
static int g_notifyMetricDiagnosticCount = 0;
[[clang::no_destroy]] static wux::DispatcherTimer g_updateTimer{nullptr};
static bool g_updateTimerFast = false;
[[clang::no_destroy]] static wux::DispatcherTimer g_retryTimer{nullptr};
[[clang::no_destroy]] static wux::DispatcherTimer g_metricRefreshTimer{nullptr};
static int g_retryCount = 0;
static std::atomic<bool> g_unloading{false};
static std::atomic<bool> g_disableFlyoutDismissal{false};
static bool g_isSoundOutputHost = false;
namespace NativeFlyoutDismissal {
// A short-lived event authorizes deliberate tray-button dismissal across
// shell-host UI threads. A HWND property cannot identify an app-level
// deactivation callback when the popup HWND belongs to another thread.
static std::wstring ExplicitCloseEventName(DWORD process) {
    return L"Local\\Windhawk.SeparateSystemTrayIcons.ExplicitFlyoutClose."+std::to_wstring(process);
}
using Deactivated_t=void(WINAPI*)(void*);
static Deactivated_t OnDeactivatedOriginal=nullptr;
static constexpr PCWSTR kExplicitCloseProperty=L"SeparateSystemTrayIcons.ExplicitFlyoutClose";
static bool HasExplicitCloseWindow() {
    // Packaged hosts can have a separate named-object namespace. Window
    // properties provide an IPC fallback, checking every UI thread in this
    // process rather than only the thread running OnDeactivated.
    HANDLE snapshot=CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD,0);
    if(snapshot==INVALID_HANDLE_VALUE)return false;
    bool allowed=false;THREADENTRY32 thread{sizeof(thread)};
    if(Thread32First(snapshot,&thread))do {
        if(thread.th32OwnerProcessID!=GetCurrentProcessId())continue;
        EnumThreadWindows(thread.th32ThreadID,[](HWND window,LPARAM data)->BOOL {
            if(GetPropW(window,kExplicitCloseProperty)){*reinterpret_cast<bool*>(data)=true;return FALSE;}return TRUE;
        },reinterpret_cast<LPARAM>(&allowed));
        if(allowed)break;
    }while(Thread32Next(snapshot,&thread));
    CloseHandle(snapshot);return allowed;
}
static bool ExplicitCloseRequested() {
    auto event=OpenEventW(SYNCHRONIZE,FALSE,ExplicitCloseEventName(GetCurrentProcessId()).c_str());
    bool allowed=event && WaitForSingleObject(event,0)==WAIT_OBJECT_0;if(event)CloseHandle(event);
    return allowed || HasExplicitCloseWindow();
}
static void WINAPI OnDeactivatedHook(void* self) {
    if(g_disableFlyoutDismissal && !g_unloading && !ExplicitCloseRequested())return;
    OnDeactivatedOriginal(self);
}
} // namespace NativeFlyoutDismissal
static HWINEVENTHOOK g_foregroundEventHook = nullptr;
static HWINEVENTHOOK g_flyoutVisibilityEventHook=nullptr,g_flyoutCloakEventHook=nullptr;
static void CALLBACK TrayFlyoutVisibilityChanged(HWINEVENTHOOK,DWORD,HWND,LONG,LONG,DWORD,DWORD);
static void StopFlyoutVisibilityEvents() {
    if(g_flyoutVisibilityEventHook){UnhookWinEvent(g_flyoutVisibilityEventHook);g_flyoutVisibilityEventHook=nullptr;}
    if(g_flyoutCloakEventHook){UnhookWinEvent(g_flyoutCloakEventHook);g_flyoutCloakEventHook=nullptr;}
}
static void CALLBACK TrayFlyoutForegroundChanged(HWINEVENTHOOK, DWORD, HWND,
                                                 LONG, LONG, DWORD, DWORD);
static SRWLOCK g_workerThreadsLock = SRWLOCK_INIT;
static std::vector<HANDLE> g_workerThreads;

static HANDLE StartOwnedWorker(std::function<void()> task) {
    struct Work { std::function<void()> task; };
    AcquireSRWLockExclusive(&g_workerThreadsLock);
    if (g_unloading) { ReleaseSRWLockExclusive(&g_workerThreadsLock); return nullptr; }
    auto work = new (std::nothrow) Work{std::move(task)};
    if (!work) { ReleaseSRWLockExclusive(&g_workerThreadsLock); return nullptr; }
    HANDLE thread = CreateThread(nullptr, 0, +[](void* parameter) WINAPI -> DWORD {
        auto work = static_cast<Work*>(parameter);
        try { work->task(); } catch (...) {}
        delete work;
        return 0;
    }, work, CREATE_SUSPENDED, nullptr);
    if (thread) {
        // Retain only workers that are still executing. The tracked duplicate
        // is needed for unload, but completed workers must not accumulate
        // kernel handles for the whole Explorer session.
        std::erase_if(g_workerThreads, [](HANDLE handle) {
            if (WaitForSingleObject(handle, 0) != WAIT_OBJECT_0) return false;
            CloseHandle(handle);
            return true;
        });
        HANDLE tracked = nullptr;
        if (!DuplicateHandle(GetCurrentProcess(), thread, GetCurrentProcess(),
            &tracked, 0, FALSE, DUPLICATE_SAME_ACCESS)) {
            // The worker has not started yet, so it can be discarded without
            // leaving code that unload cannot join.
            TerminateThread(thread, ERROR_NOT_ENOUGH_MEMORY);
            CloseHandle(thread);
            delete work;
            thread = nullptr;
        } else {
            g_workerThreads.push_back(tracked);
            if (ResumeThread(thread) == static_cast<DWORD>(-1)) {
                g_workerThreads.pop_back();
                CloseHandle(tracked);
                TerminateThread(thread, GetLastError());
                CloseHandle(thread);
                delete work;
                thread = nullptr;
            }
        }
    } else delete work;
    ReleaseSRWLockExclusive(&g_workerThreadsLock);
    return thread;
}

static void WaitForOwnedWorkers() {
    std::vector<HANDLE> workers;
    AcquireSRWLockExclusive(&g_workerThreadsLock);
    workers = std::move(g_workerThreads);
    g_workerThreads.clear();
    ReleaseSRWLockExclusive(&g_workerThreadsLock);
    for (auto thread : workers) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
}

static std::vector<std::function<void()>> g_uiEventRevokers;
static std::vector<std::function<void()>> g_nativeNetworkEventRevokers;
static std::vector<std::function<void()>> g_contextMenuEventRevokers;
static std::vector<std::function<void()>> g_timerEventRevokers;
static void RevokeEvents(std::vector<std::function<void()>>& revokers) {
    auto saved = std::move(revokers);
    revokers.clear();
    for (auto& revoke : saved) { try { revoke(); } catch (...) {} }
}
static bool g_dumpedTree = false;
static int g_wifiConnectingFrame = 0;
static SRWLOCK g_mediaTooltipLock = SRWLOCK_INIT;
static MediaTooltipInfo g_mediaTooltipInfo;
static std::atomic<ULONGLONG> g_lastMediaTooltipQueryTick{0};
static std::atomic<bool> g_mediaTooltipQueryInProgress{false};
static bool g_metricRefreshPending = false;
static ULONGLONG g_lastMetricRebuildTick = 0;
[[clang::no_destroy]] static wux::FrameworkElement g_sizeRefreshTrayElement{nullptr};
[[clang::no_destroy]] static wux::FrameworkElement g_sizeRefreshControlCenterButton{nullptr};
static winrt::event_token g_sizeRefreshTrayToken{};
static winrt::event_token g_sizeRefreshControlCenterToken{};

static CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
static TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;
static Std_Ref_Decref_t Std_Ref_Decref_Original = nullptr;
static TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original = nullptr;
static void* CTaskBand_ITaskListWndSite_vftable = nullptr;
static HMODULE g_batterySettingsModule = nullptr;
static HMODULE g_powerProfileModule = nullptr;

static std::wstring GetStringSettingWithDefault(PCWSTR name,
                                                PCWSTR fallback) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = *value ? value : fallback;
    Wh_FreeStringSetting(value);
    return result;
}

static std::wstring LoadButtonOrderSetting() {
    wchar_t stored[2048]{};Wh_GetStringValue(L"trayDragOrder",stored,ARRAYSIZE(stored));
    std::wstring saved=stored;auto split=saved.find(L'\n');if(split!=std::wstring::npos)saved=saved.substr(split+1);
    if(saved.empty())for(int i=0;i<8;++i){auto value=Wh_GetStringSetting(L"buttonOrder[%d]",i);
        if(*value){if(!saved.empty())saved+=L",";saved+=value;}bool end=!*value;Wh_FreeStringSetting(value);if(end)break;}
    std::vector<std::wstring> tokens;size_t at=0;
    while(at<saved.size()){auto comma=saved.find(L',',at);auto token=saved.substr(at,comma==std::wstring::npos ? comma : comma-at);
        for(auto name:{L"sound",L"bluetooth",L"network",L"controlcenter",L"battery",L"project",L"cast"})
            if(token==name && std::find(tokens.begin(),tokens.end(),token)==tokens.end())tokens.push_back(token);
        if(comma==std::wstring::npos)break;at=comma+1;}
    for(auto name:{L"sound",L"bluetooth",L"network",L"controlcenter",L"battery",L"project",L"cast"})
        if(std::find(tokens.begin(),tokens.end(),name)==tokens.end())tokens.push_back(name);
    std::wstring order;for(auto const& token:tokens){if(!order.empty())order+=L",";order+=token;}return order;
}

// Use Windows' own MUI/PRI strings, never an online translation service.
// This also supplies languages that aren't installed on the developer's PC.
enum class NativeTextSource { Core, Shell, Settings, Module, Menu };
struct NativeTextBinding {
    PCWSTR english;
    NativeTextSource source;
    PCWSTR resource;
    UINT id;
};
static const NativeTextBinding kNativeTextBindings[]{
    {L"More power settings", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/BatteryContextMenuPowerSettings", 0},
    {L"{0}: Muted", NativeTextSource::Module, L"SndVolSSO.dll", 2000},
    {L"Bluetooth", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/UnpairedDeviceDiscoveryBluetoothLabel", 0},
    {L"Network", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/AutomationName_NetworkStateButton", 0},
    {L"Sound", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SettingsPageAudio/DisplayName", 0},
    {L"Control Center", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/QuickActions/Resources/ControlCenterTitle/Text", 0},
    {L"Project", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/ChangeDisplayTopologyTitle/Text", 0},
    {L"Cast", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/CastTitle", 0},
    {L"Battery", NativeTextSource::Module, L"powrprof.dll", 201},
    {L"Internet access", NativeTextSource::Module, L"netshell.dll", 1160},
    {L"No internet access", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/NetworkUX/Resources/LimitedConnectivityErrorMessage", 0},
    {L"Ethernet", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SettingsPageNetworkEthernet/DisplayName", 0},
    {L"Connecting", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/Pairing", 0},
    {L"Wi-Fi is turned off", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/NetworkUX/Resources/WiFiIsOff", 0},
    {L"Not connected", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/Disconnected", 0},
    {L"Currently playing", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/Taskbar/Resources/BadgeAccessibility_Playing", 0},
    {L"Paused", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SettingsPage_Devices_YourPhone_Paused", 0},
    {L"Source", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_Connections_Network_Profile_ListSort_Origin", 0},
    {L"Connected device", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_DevicesPrinters_ConnectedDevice", 0},
    {L"Connected devices", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SettingsPagePCSystemDevices/DisplayName", 0},
    {L"No devices connected", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/ActionCenter/Resources/NoDevicesConnected/Text", 0},
    {L"Bluetooth is turned off", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/BluetoothOff/Text", 0},
    {L"Volume", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/AutomationName_VolumeStateButton", 0},
    {L"Muted", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/MicrophoneMutedPrefix", 0},
    {L"No audio output device", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/VolumeToolTipAudioUnavailable", 0},
    {L"Troubleshoot bluetooth problems", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/BluetoothDevicesNotFoundPrompt/Content", 0},
    {L"Bluetooth settings", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SearchResources/SettingsPagePCSystemBluetooth/Description", 0},
    {L"Connect a new device", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_Device_Phone_AddDevice/DisplayName", 0},
    {L"Troubleshoot sound problems", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/VolumeContextMenuTroubleshooter", 0},
    {L"Sound settings", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/VolumeContextMenuSoundSettings", 0},
    {L"Open volume mixer", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/VolumeContextMenuVolumeMixer", 0},
    {L"Sounds", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_Personalize_Themes_Sounds", 0},
    {L"Volume percentage", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/AutomationName_VolumeStateButton", 0},
    {L"Output device", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/QuickActions/Resources/QuickActionAudioOutputTitle/Text", 0},
    {L"No output devices", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/VolumeToolTipAudioUnavailable", 0},
    {L"Troubleshoot network problems", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_Firewall_Troubleshooter/DisplayName", 0},
    {L"Network and Internet settings", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/NetworkContextMenuSettings", 0},
    {L"Firewall protection", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_Connections_WindowsFirewall_Link/DisplayName", 0},
    {L"Perform speed test", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/NetworkContextMenuSpeedTest", 0},
    {L"Task Manager", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/Taskbar/Resources/TaskManagerContextMenuItemText", 0},
    {L"System settings", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/ImeIndicatorContextMenuSettings", 0},
    {L"Display settings", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/WirelessDisplayContextMenuDisplaySettings", 0},
    {L"Battery percentage", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_BatteryPercentageToggle/DisplayName", 0},
    {L"Power and sleep settings", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/BatteryContextMenuPowerSettings", 0},
    {L"Best power efficiency", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/PowerOverlaySliderMostBatteryLifeLabel/Text", 0},
    {L"Balanced", NativeTextSource::Module, L"powrprof.dll", 15},
    {L"Best performance", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/PowerOverlaySliderMostPerformanceLabel/Text", 0},
    {L"Mute", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/MtcUvc/Resources/MuteToggle/[using:Windows.UI.Xaml.Controls]ToolTipService/ToolTip", 0},
    {L"Unmute", NativeTextSource::Module, L"sndvol.exe", 508},
    {L"Master volume", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/AutomationName_VolumeStateButton", 0},
    {L"Charging", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_BatterySaver_BatteryGraphIconTooltip_Charging", 0},
    {L"On battery", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SettingsGroup_PowerAndBattery_DC/DisplayName", 0},
    {L"Unknown display mode", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_Devices_Bluetooth_Narrator_Generic_Unknown", 0},
    {L"PC screen only", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/DisplayTopologyInternal", 0},
    {L"Duplicate", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/DisplayTopologyClone", 0},
    {L"Extend", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/DisplayTopologyExtend", 0},
    {L"Second screen only", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/DisplayTopologyExternal", 0},
    {L"Checked", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/VoiceAccessUserInterface/Resources/Checked", 0},
    {L"Unchecked", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/VoiceAccessUserInterface/Resources/Unchecked", 0},
    {L"Add device", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_Device_Phone_AddDevice/DisplayName", 0},
    {L"On", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/ImeIndicatorContextMenuOn", 0},
    {L"Off", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/ImeIndicatorContextMenuOff", 0},
    {L"Enable", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_Audio_DeviceEnable/Text", 0},
    {L"Disable", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_Audio_DeviceDisable/Text", 0},
    {L"Energy saver", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_EnergySaver_OverrideControl2/DisplayName", 0},
    {L"Airplane mode", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SearchResources/SystemSettings_Radio_IsAirplaneModeEnabled_SettingsApp-2/Description", 0},
    {L"Unknown", NativeTextSource::Settings, L"ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/SystemSettings_Devices_Bluetooth_Narrator_Generic_Unknown", 0},
    {L"Signal strength: {0}", NativeTextSource::Module, L"netshell.dll", 2232},
    {L"Send a File", NativeTextSource::Menu, L"bthprops.cpl", 2144},
    {L"Receive a File", NativeTextSource::Menu, L"bthprops.cpl", 2145},
    {L"Plugged in", NativeTextSource::Module, L"powercfg.cpl", 313},
    {L"Battery: {0}% ({2} h {1} m remaining)", NativeTextSource::Module, L"batmeter.dll", 150},
    {L"Smart charging on", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/BatteryStateToolTipSmartChargingOn", 0},
    {L"Fully smart charged", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/BatteryStateToolTipFullySmartChargedAggregate", 0},
    {L"Slow charger, use a higher-watt charger", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/BatteryToolTipCurrentChargerStateWeak", 0},
    {L"Battery: {0}% (Charging)", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/BatteryStateToolTipCharging", 0},
    {L"Battery: {0}% (Plugged in)", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/BatteryStateToolTipCharging", 0},
    {L"Battery: {0}% (Fully charged)", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/BatteryStateToolTipFullyCharged", 0},
    {L"Energy saver is enabled", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/EnergySaverToolTipOn", 0},
    {L"Connecting to {0}", NativeTextSource::Shell, L"ms-resource://Windows.UI.ShellCommon/DevicesFlowUI/Resources/ConnectingToDevice", 0},
    {L"Power mode", NativeTextSource::Core, L"ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/AutomationName_PowerStateButton", 0},
};
using TrayLocalizedStrings = std::unordered_map<std::wstring, std::wstring>;
[[clang::no_destroy]] static std::shared_ptr<const TrayLocalizedStrings> g_trayLocalizedStrings;
static std::mutex g_trayLocalizationLock;
static LANGID g_trayLocalizationLanguage = 0;
static std::atomic<ULONGLONG> g_trayLocalizationGeneration{0};

static std::wstring NormalizeNativeText(std::wstring text) {
    // Menu accelerators aren't part of the displayed label in our XAML menus.
    std::wstring result;
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == L'&') {
            if (i + 1 < text.size() && text[i + 1] == L'&') ++i;
            else continue;
        }
        result += text[i];
    }
    // Convert numbered Windows resource inserts into our non-printf format.
    // Never pass device names/media titles as a printf or FormatMessage format.
    for (int n = 1; n <= 3; ++n) {
        const std::wstring marker = L"%" + std::to_wstring(n);
        size_t at = 0;
        while ((at = result.find(marker, at)) != std::wstring::npos) {
            size_t end = at + marker.size();
            if (end < result.size() && result[end] == L'!') {
                auto close = result.find(L'!', end + 1);
                if (close == std::wstring::npos) break;
                end = close + 1;
            }
            const auto replacement = L"{" + std::to_wstring(n - 1) + L"}";
            result.replace(at, end - at, replacement);
            at += replacement.size();
        }
    }
    for (size_t at = 0; (at = result.find(L"%%", at)) != std::wstring::npos; ++at)
        result.replace(at, 2, L"%");
    while (!result.empty() && (iswspace(result.back()) || result.back() == L':'))
        result.pop_back();
    return result;
}

static std::wstring LoadNativeTrayText(NativeTextBinding const& binding) {
    wchar_t windows[MAX_PATH]{}, buffer[4096]{};
    if (!GetWindowsDirectoryW(windows, ARRAYSIZE(windows))) return {};
    const std::wstring system = std::wstring(windows) + L"\\System32\\";
    if (binding.source == NativeTextSource::Menu) {
        auto module = LoadLibraryExW((system + binding.resource).c_str(), nullptr,
                                      LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        if (!module) return {};
        HMENU menu = LoadMenuW(module, MAKEINTRESOURCEW(2140));
        if (menu) {
            GetMenuStringW(menu, binding.id, buffer, ARRAYSIZE(buffer), MF_BYCOMMAND);
            DestroyMenu(menu);
        }
        FreeLibrary(module);
        return NormalizeNativeText(buffer);
    }
    std::wstring reference;
    if (binding.source == NativeTextSource::Module) {
        reference = L"@" + system + binding.resource + L",-" + std::to_wstring(binding.id);
    } else {
        PCWSTR relative = binding.source == NativeTextSource::Core
            ? L"\\SystemApps\\MicrosoftWindows.Client.Core_cw5n1h2txyewy\\resources.pri"
            : binding.source == NativeTextSource::Shell
                ? L"\\SystemResources\\Windows.UI.ShellCommon\\Windows.UI.ShellCommon.pri"
                : L"\\SystemResources\\Windows.UI.SettingsAppThreshold\\Windows.UI.SettingsAppThreshold.pri";
        reference = L"@{" + std::wstring(windows) + relative + L"?" + binding.resource + L"}";
    }
    if (FAILED(SHLoadIndirectString(reference.c_str(), buffer, ARRAYSIZE(buffer), nullptr))) return {};
    return NormalizeNativeText(buffer);
}

static void RefreshTrayLocalization() {
    const LANGID language = GetUserDefaultUILanguage();
    std::lock_guard lock(g_trayLocalizationLock);
    if (g_unloading) return;
    if (g_trayLocalizationLanguage == language && std::atomic_load(&g_trayLocalizedStrings)) return;
    auto strings = std::make_shared<TrayLocalizedStrings>();
    // Preserve this mod's established English phrasing. Other display
    // languages use the same resource translations as Windows' own controls.
    if (PRIMARYLANGID(language) != LANG_ENGLISH) {
        for (auto const& binding : kNativeTextBindings) {
            auto value = LoadNativeTrayText(binding);
            if (!value.empty()) strings->insert_or_assign(binding.english, std::move(value));
        }
        auto value = [&](PCWSTR key) {
            auto found = strings->find(key);
            return found == strings->end() ? std::wstring(key) : found->second;
        };
        // These are mod-specific actions. Use localized native nouns and
        // verbs, with a neutral label/action separator instead of assuming
        // English word order (e.g. "Energy saver: Enable").
        for (auto noun : {L"Airplane mode", L"Energy saver"}) {
            (*strings)[L"Enable " + std::wstring(noun)] = value(noun) + L": " + value(L"Enable");
            (*strings)[L"Disable " + std::wstring(noun)] = value(noun) + L": " + value(L"Disable");
        }
        (*strings)[L"No connections available"] = value(L"Not connected");
        (*strings)[L"Volume percentage"] = value(L"Volume") + L" (%)";
        (*strings)[L"Media app"] = value(L"Source");
        auto unmute = value(L"Unmute");
        if (auto at = unmute.find(L"{0}"); at != std::wstring::npos)
            unmute.replace(at, 3, value(L"Volume"));
        (*strings)[L"Unmute"] = std::move(unmute);
        (*strings)[L"Mute volume"] = value(L"Mute");
        (*strings)[L"Unmute volume"] = value(L"Unmute");
    }
    std::atomic_store(&g_trayLocalizedStrings, std::shared_ptr<const TrayLocalizedStrings>(strings));
    ++g_trayLocalizationGeneration;
    g_trayLocalizationLanguage = language;
}

static std::wstring LocalizedText(PCWSTR english) {
    auto strings = std::atomic_load(&g_trayLocalizedStrings);
    if (strings) {
        auto found = strings->find(english);
        if (found != strings->end()) return found->second;
    }
    return english;
}

static void ClearTrayLocalization() {
    std::lock_guard lock(g_trayLocalizationLock);
    std::atomic_store(&g_trayLocalizedStrings, std::shared_ptr<const TrayLocalizedStrings>{});
    g_trayLocalizationLanguage = 0;
}

static std::wstring LocalizedFormat(PCWSTR english,
                                     std::initializer_list<std::wstring> values) {
    const auto format = LocalizedText(english);
    // Single pass: inserted data containing {0}, %1, ampersands or braces
    // remains data, even when the translation reorders the arguments.
    std::wstring result;
    for (size_t i = 0; i < format.size();) {
        if (i + 2 < format.size() && format[i] == L'{' &&
            format[i + 1] >= L'0' && format[i + 1] <= L'9' && format[i + 2] == L'}') {
            const size_t index = format[i + 1] - L'0';
            if (index < values.size()) {
                result += *(values.begin() + index);
                i += 3;
                continue;
            }
        }
        result += format[i++];
    }
    return result;
}

static void LoadTrayHotkeys();

static void LoadSettings() {
    g_disableFlyoutDismissal=Wh_GetIntSetting(L"advanced.disableFlyoutDismissal")!=0;
    LoadTrayHotkeys();
    g_settings.lockTrayPositions = Wh_GetIntSetting(L"appearance.lockTrayPositions") != 0;
    g_settings.increaseChevronSize = Wh_GetIntSetting(L"appearance.increaseChevronSize") != 0;
    g_settings.soundMiddleClickToggleMute =
        GetStringSettingWithDefault(L"sound.middleClickAction", L"toggle_mute") != L"custom";
    g_settings.soundMiddleClickAction = GetStringSettingWithDefault(L"sound.middleClickCustomAction", L"");
    g_settings.bluetoothMiddleClickToggle = GetStringSettingWithDefault(L"bluetooth.middleClickAction", L"custom") != L"custom";
    g_settings.bluetoothMiddleClickAction = GetStringSettingWithDefault(L"bluetooth.middleClickCustomAction", L"");
    g_settings.networkMiddleClickToggle = GetStringSettingWithDefault(L"network.middleClickAction", L"custom") != L"custom";
    g_settings.networkMiddleClickAction = GetStringSettingWithDefault(L"network.middleClickCustomAction", L"");
    g_settings.controlCenterMiddleClickAction = GetStringSettingWithDefault(L"controlCenter.middleClickCustomAction", L"");
    const auto wheelAction = GetStringSettingWithDefault(L"controlCenter.wheelAction", L"none");
    g_settings.controlCenterWheelAction = wheelAction == L"volume" ? TrayWheelAction::Volume :
        wheelAction == L"brightness" ? TrayWheelAction::Brightness : TrayWheelAction::None;
    g_settings.batteryMiddleClickToggle = GetStringSettingWithDefault(L"battery.middleClickAction", L"toggle_energy_saver") != L"custom";
    g_settings.batteryMiddleClickAction = GetStringSettingWithDefault(L"battery.middleClickCustomAction", L"");
    const auto batteryActionMode = GetStringSettingWithDefault(L"battery.actionMode", L"battery_flyout_winui3");
    const auto overviewStyle = GetStringSettingWithDefault(L"battery.mainFlyoutStyle", L"default");
    g_batteryOverviewStyle.store(overviewStyle == L"alternative" ? BatteryOverviewStyle::Alternative :
                                 overviewStyle == L"compact" ? BatteryOverviewStyle::Compact :
                                 overviewStyle == L"minimal" ? BatteryOverviewStyle::Minimal :
                                 BatteryOverviewStyle::Default);
    // Retired or invalid click actions fall back to the configured custom
    // action (empty by default).
    g_settings.nativePowerBattery = batteryActionMode == L"power_battery";
    g_settings.batteryCustomAction = !g_settings.nativePowerBattery && batteryActionMode != L"default" &&
        BatteryPanelForAction(batteryActionMode) == BatteryPanelStyle::None;
    g_settings.showLegacySoundMenuItems = Wh_GetIntSetting(L"sound.showLegacyMenuItems") != 0;
    g_settings.showLegacyBluetoothMenuItems = Wh_GetIntSetting(L"bluetooth.showLegacyMenuItems") != 0;
    g_settings.batteryAction = g_settings.batteryCustomAction
        ? GetStringSettingWithDefault(L"battery.customAction", L"")
        : L"ms-controlcenter:";
    g_settings.soundClickAction =
        GetStringSettingWithDefault(L"sound.soundClickAction", L"sound_output");
    const auto volumeStep = GetStringSettingWithDefault(L"sound.volumeWheelStep", L"0");
    g_settings.volumeWheelStep = volumeStep == L"1" ? 1 :
        volumeStep == L"5" ? 5 : volumeStep == L"10" ? 10 : 0;
    g_settings.controlCenterGlyph =
        GetStringSettingWithDefault(L"controlCenter.controlCenterGlyph", L"F4C3");
    g_settings.projectGlyph = GetStringSettingWithDefault(L"project.glyph", L"EBC6");
    g_settings.castGlyph = GetStringSettingWithDefault(L"cast.glyph", L"F117");
    g_settings.controlCenterAction =
        GetStringSettingWithDefault(L"controlCenter.controlCenterAction",
                                    L"ms-controlcenter:");
    const auto controlCenterActionMode =
        GetStringSettingWithDefault(L"controlCenter.actionMode", L"default");
    g_settings.showProjectButton = Wh_GetIntSetting(L"visibility.showProjectButton") != 0;
    g_settings.hideProjectWhenSingleMonitor =
        Wh_GetIntSetting(L"project.hideWhenSingleMonitor") != 0;
    const bool watchProjectTargets =
        g_settings.showProjectButton && g_settings.hideProjectWhenSingleMonitor;
    if (g_watchProjectTargets.exchange(watchProjectTargets) != watchProjectTargets)
        RequestTrayRefresh(RefreshProjectTargets);
    g_settings.showCastButton = Wh_GetIntSetting(L"visibility.showCastButton") != 0;
    if (controlCenterActionMode != L"custom")
        g_settings.controlCenterAction = L"ms-controlcenter:";
    g_settings.showConnectedDevicesInTooltip = Wh_GetIntSetting(L"bluetooth.showConnectedDevicesInTooltip") != 0;
    g_settings.changeBluetoothGlyphWhenDisabled = Wh_GetIntSetting(L"bluetooth.changeGlyphWhenDisabled") != 0;
    g_settings.showSignalStrengthInTooltip = Wh_GetIntSetting(L"network.showSignalStrengthInTooltip") != 0;
    g_settings.speedTestUrl = GetStringSettingWithDefault(L"network.speedTestUrl", L"https://www.speedtest.net/run");
    g_settings.showBluetoothButton =
        Wh_GetIntSetting(L"visibility.showBluetoothButton") != 0;
    g_settings.showNetworkButton =
        Wh_GetIntSetting(L"visibility.showNetworkButton") != 0;
    g_settings.showSoundButton =
        Wh_GetIntSetting(L"visibility.showSoundButton") != 0;
    g_settings.showControlCenterButton =
        Wh_GetIntSetting(L"visibility.showControlCenterButton") != 0;
    g_settings.showBatteryButton =
        Wh_GetIntSetting(L"visibility.showBatteryButton") != 0;
    g_selectedBatteryPanel.store(g_settings.showBatteryButton
        ? BatteryPanelForAction(batteryActionMode) : BatteryPanelStyle::None);
    // Preserve the existing stored toggle when upgrading from battery-only sizing.
    g_settings.trayIconSizeMode = GetStringSettingWithDefault(L"appearance.iconSize", L"default");
    g_settings.classicBatteryIcon = GetStringSettingWithDefault(L"battery.iconStyle", L"modern") == L"classic";
    g_settings.batteryShowPercentage = GetStringSettingWithDefault(L"battery.showPercentage", L"follow");
    g_settings.batteryMatchOtherButtonSize = Wh_GetIntSetting(L"battery.matchOtherButtonSize") != 0;
    g_settings.energySaverLeafGlyph = Wh_GetIntSetting(L"battery.energySaverLeafGlyph") != 0;
    g_settings.keepOrangeBatteryFill = Wh_GetIntSetting(L"battery.keepOrangeBatteryFill") != 0;
    g_settings.useGreenLeaf = Wh_GetIntSetting(L"battery.useGreenLeaf") != 0;
    g_settings.showCurrentlyPlayingInSoundTooltip =
        Wh_GetIntSetting(L"sound.showCurrentlyPlayingInSoundTooltip") != 0;
    g_settings.constantVolumeWidth = Wh_GetIntSetting(L"sound.constantVolumeWidth") != 0;
    g_settings.showVolumePercentage = Wh_GetIntValue(L"volumePercentageMenuOverride", 0) != 0;
    g_settings.soundIconFollowsOutputDevice =
        Wh_GetIntSetting(L"sound.soundIconFollowsOutputDevice") != 0;
    g_settings.buttonOrder = LoadButtonOrderSetting();
    g_settings.disableTroubleshootingOptions =
        Wh_GetIntSetting(L"visibility.disableTroubleshootingOptions") != 0;
    g_settings.swapTroubleshootingWithBottom =
        Wh_GetIntSetting(L"visibility.swapTroubleshootingWithBottom") != 0;
    g_settings.iconPaddingHorizontal = std::clamp(Wh_GetIntSetting(L"appearance.iconPaddingHorizontal"), 0, 32);
    g_settings.iconPaddingVertical = std::clamp(Wh_GetIntSetting(L"appearance.iconPaddingVertical"), 0, 32);
    Wh_Log(L"Tray button settings: bluetooth=%d network=%d sound=%d order=[%s].",
           g_settings.showBluetoothButton, g_settings.showNetworkButton,
           g_settings.showSoundButton, g_settings.buttonOrder.c_str());
}

static bool IsSystemLightTheme() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    LONG ret = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return ret == ERROR_SUCCESS && value != 0;
}

static wuxm::Brush MakeIconBrush(bool lightTheme = IsSystemLightTheme()) {
    wu::Color color{};
    color.A = 255;
    if (lightTheme) {
        color.R = 0;
        color.G = 0;
        color.B = 0;
    } else {
        color.R = 255;
        color.G = 255;
        color.B = 255;
    }

    return wuxm::SolidColorBrush(color);
}

[[clang::no_destroy]] static wuxm::Brush g_underlayFallback{nullptr};

static wux::FrameworkElement FindChildByName(wux::DependencyObject const& root,
                                             PCWSTR name);

static winrt::weak_ref<wux::FrameworkElement> g_underlaySourceRoot;
static winrt::weak_ref<wux::FrameworkElement> g_underlaySource;
static winrt::weak_ref<wux::FrameworkElement> g_underlayObservedText;

static wux::FrameworkElement NativeTrayUnderlay() {
    // Keep only weak references: native templates are replaced on rebuilds.
    try {
        if (!g_originalGroupedButton) return nullptr;
        if (g_underlaySourceRoot.get() == g_originalGroupedButton) {
            if (auto element = g_underlaySource.get()) {
                // A detached template can stay alive through other Windows
                // references. Weak-reference liveness alone isn't freshness.
                auto parent = element.as<wux::DependencyObject>();
                while (parent) {
                    if (parent == g_originalGroupedButton) return element;
                    parent = wuxm::VisualTreeHelper::GetParent(parent);
                }
            }
        }
        auto element = FindChildByName(g_originalGroupedButton, L"Underlay");
        g_underlaySourceRoot = winrt::make_weak(g_originalGroupedButton);
        g_underlaySource = element ? winrt::make_weak(element)
                           : winrt::weak_ref<wux::FrameworkElement>{};
        auto text = element ? FindChildByName(element, L"InnerTextBlock")
                            : wux::FrameworkElement{nullptr};
        if (!text) text = element;
        if (text && g_underlayObservedText.get() != text) {
            g_underlayObservedText = winrt::make_weak(text);
            // Native adaptive text finishes resizing after the outer taskbar
            // arrange. Refresh when that glyph itself commits its new size.
            auto token = text.SizeChanged([](auto const&, auto const&) {
                if (!g_unloading) PostTrayRefresh(false);
            });
            g_uiEventRevokers.push_back([weak = winrt::make_weak(text), token] {
                if (auto source = weak.get()) source.SizeChanged(token);
            });
        }
        return element;
    } catch (...) {
        return nullptr;
    }
}

static double NativeTrayUnderlayOpacity() {
    if (auto element = NativeTrayUnderlay()) return element.Opacity();
    return 0.2;
}

static wuxm::Brush MakeUnderlayBrush() {
    // Mirror the actual underlay brush; keep brush alpha and element opacity
    // separate so transparency is applied exactly once, as in the template.
    if (auto underlay = NativeTrayUnderlay()) {
        if (auto text = underlay.try_as<wuc::TextBlock>()) {
            if (auto brush = text.Foreground()) return brush;
        }
        if (auto control = underlay.try_as<wuc::Control>()) {
            if (auto brush = control.Foreground()) return brush;
        }
        if (auto text = FindChildByName(underlay, L"InnerTextBlock")
                            .try_as<wuc::TextBlock>()) {
            if (auto brush = text.Foreground()) return brush;
        }
    }
    if (auto native = g_originalGroupedButton.try_as<wuc::Control>()) {
        if (auto brush = native.Foreground()) return brush;
    }
    static bool cachedThemeIsLight = false;
    const bool light = IsSystemLightTheme();
    if (g_underlayFallback && cachedThemeIsLight == light) return g_underlayFallback;
    try {
        auto control = wuxmk::XamlReader::Load(
            LR"(<ContentControl xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" Foreground="{ThemeResource TextFillColorPrimaryBrush}"/>)")
            .as<wuc::ContentControl>();
        if (auto brush = control.Foreground()) {
            cachedThemeIsLight = light;
            g_underlayFallback = brush;
            return g_underlayFallback;
        }
    } catch (...) {}
    wu::Color color{};
    color.A = light ? 0xE4 : 0xFF;
    const BYTE channel = light ? 0x00 : 0xFF;
    color.R = channel;
    color.G = channel;
    color.B = channel;
    cachedThemeIsLight = light;
    g_underlayFallback = wuxm::SolidColorBrush(color);
    return g_underlayFallback;
}

static winrt::hstring GlyphFromHexSetting(std::wstring const& setting,
                                          wchar_t fallbackGlyph) {
    wchar_t const* text = setting.c_str();
    while (*text == L' ' || *text == L'\t' || *text == L'#') {
        ++text;
    }
    if ((text[0] == L'0') && (text[1] == L'x' || text[1] == L'X')) {
        text += 2;
    }

    wchar_t* end = nullptr;
    unsigned long value = wcstoul(text, &end, 16);
    if (end == text || value == 0 || value > 0xFFFF) {
        value = static_cast<unsigned long>(fallbackGlyph);
    }

    wchar_t glyph[2] = {static_cast<wchar_t>(value), 0};
    return winrt::hstring(glyph);
}

static std::wstring ToLower(std::wstring s) {
    for (auto& c : s) {
        c = static_cast<wchar_t>(towlower(c));
    }
    return s;
}

static std::wstring Trim(std::wstring value) {
    size_t start = 0;
    while (start < value.size() && iswspace(value[start])) {
        ++start;
    }

    size_t end = value.size();
    while (end > start && iswspace(value[end - 1])) {
        --end;
    }

    return value.substr(start, end - start);
}

static bool ContainsCI(std::wstring const& value, PCWSTR needle) {
    return ToLower(value).find(ToLower(needle)) != std::wstring::npos;
}

static bool StartsWithCI(std::wstring const& value, PCWSTR prefix) {
    const size_t length = wcslen(prefix);
    return value.size() >= length &&
           _wcsnicmp(value.c_str(), prefix, length) == 0;
}

static bool EndsWithCI(std::wstring const& value, PCWSTR suffix) {
    const size_t length = wcslen(suffix);
    return value.size() >= length &&
           _wcsicmp(value.c_str() + value.size() - length, suffix) == 0;
}

static std::wstring StripQuotes(std::wstring const& value) {
    if (value.size() >= 2 && value.front() == L'"' &&
        value.back() == L'"') {
        return value.substr(1, value.size() - 2);
    }
    return value;
}

static bool GetKnownFolderPath(PCWSTR name, std::wstring& out) {
    // Used by custom actions such as ~Downloads. Resolve through Windows so
    // redirected folders and profiles on other drives remain supported.
    KNOWNFOLDERID folderId{};
    std::wstring lower = ToLower(name);
    if (lower == L"downloads") {
        folderId = FOLDERID_Downloads;
    } else if (lower == L"documents" || lower == L"personal") {
        folderId = FOLDERID_Documents;
    } else if (lower == L"music") {
        folderId = FOLDERID_Music;
    } else if (lower == L"pictures") {
        folderId = FOLDERID_Pictures;
    } else if (lower == L"videos") {
        folderId = FOLDERID_Videos;
    } else if (lower == L"desktop") {
        folderId = FOLDERID_Desktop;
    } else if (lower == L"profile" || lower == L"home") {
        folderId = FOLDERID_Profile;
    } else {
        return false;
    }

    PWSTR raw = nullptr;
    bool ok = SUCCEEDED(SHGetKnownFolderPath(folderId, 0, nullptr, &raw)) &&
              raw;
    if (ok) {
        out = raw;
    }
    if (raw) {
        CoTaskMemFree(raw);
    }
    return ok;
}

static bool TryParseShortcut(std::wstring_view shortcut,
                             UINT* modifiersOut,
                             UINT* vkOut) {
    auto trim = [](std::wstring_view s) {
        size_t start = 0;
        while (start < s.size() && iswspace(s[start])) {
            ++start;
        }

        size_t end = s.size();
        while (end > start && iswspace(s[end - 1])) {
            --end;
        }

        return s.substr(start, end - start);
    };

    std::unordered_map<std::wstring, UINT> modifiersMap = {
        {L"ALT", MOD_ALT},         {L"CTRL", MOD_CONTROL},
        {L"CONTROL", MOD_CONTROL}, {L"SHIFT", MOD_SHIFT},
        {L"WIN", MOD_WIN},
    };
    std::unordered_map<std::wstring, UINT> vkMap = {
        {L"TAB", VK_TAB},             {L"ENTER", VK_RETURN},
        {L"RETURN", VK_RETURN},       {L"SPACE", VK_SPACE},
        {L"ESC", VK_ESCAPE},          {L"ESCAPE", VK_ESCAPE},
        {L"BACKSPACE", VK_BACK},      {L"HOME", VK_HOME},
        {L"END", VK_END},             {L"PAGEUP", VK_PRIOR},
        {L"PAGEDOWN", VK_NEXT},       {L"INSERT", VK_INSERT},
        {L"DELETE", VK_DELETE},       {L"LEFT", VK_LEFT},
        {L"RIGHT", VK_RIGHT},         {L"UP", VK_UP},
        {L"DOWN", VK_DOWN},           {L"VOLUMEMUTE", VK_VOLUME_MUTE},
        {L"VOLUMEUP", VK_VOLUME_UP},  {L"VOLUMEDOWN", VK_VOLUME_DOWN},
        {L"MEDIAPLAYPAUSE", VK_MEDIA_PLAY_PAUSE},
        {L"MEDIANEXT", VK_MEDIA_NEXT_TRACK},
        {L"MEDIAPREV", VK_MEDIA_PREV_TRACK},
        {L"MEDIASTOP", VK_MEDIA_STOP},
    };

    UINT modifiers = 0;
    UINT vk = 0;
    size_t start = 0;
    while (start <= shortcut.size()) {
        size_t plus = shortcut.find(L'+', start);
        std::wstring_view part =
            plus == std::wstring_view::npos
                ? shortcut.substr(start)
                : shortcut.substr(start, plus - start);
        part = trim(part);
        if (part.empty()) {
            return false;
        }

        std::wstring token(part);
        for (auto& ch : token) {
            ch = static_cast<wchar_t>(towupper(ch));
        }

        auto modIt = modifiersMap.find(token);
        if (modIt != modifiersMap.end()) {
            modifiers |= modIt->second;
        } else {
            if (vk != 0) {
                return false;
            }

            if (token.size() == 1 &&
                ((token[0] >= L'A' && token[0] <= L'Z') ||
                 (token[0] >= L'0' && token[0] <= L'9'))) {
                vk = static_cast<UINT>(token[0]);
            } else if (token.size() >= 2 && token[0] == L'F') {
                int fn = _wtoi(token.c_str() + 1);
                if (fn < 1 || fn > 24) {
                    return false;
                }
                vk = VK_F1 + static_cast<UINT>(fn - 1);
            } else {
                auto vkIt = vkMap.find(token);
                if (vkIt != vkMap.end()) {
                    vk = vkIt->second;
                } else {
                    size_t pos = 0;
                    try {
                        unsigned long parsed = std::stoul(token, &pos, 0);
                        if (pos != token.size() || parsed == 0 ||
                            parsed > 0xFF) {
                            return false;
                        }
                        vk = static_cast<UINT>(parsed);
                    } catch (...) {
                        return false;
                    }
                }
            }
        }

        if (plus == std::wstring_view::npos) {
            break;
        }
        start = plus + 1;
    }

    if (vk == 0) {
        return false;
    }

    *modifiersOut = modifiers;
    *vkOut = vk;
    return true;
}

enum class TrayHotkey : size_t { Bluetooth, Network, Battery, SwitchOutput, Count };
static constexpr size_t kTrayHotkeyCount=static_cast<size_t>(TrayHotkey::Count);
static std::atomic<DWORD> g_trayHotkeys[kTrayHotkeyCount]{};
// Published by the UI thread after the real battery button is available.
// The low-level keyboard hook never queries XAML or battery hardware.
static std::atomic<bool> g_batteryFlyoutHotkeyAvailable{false};

static bool HasTrayHotkeys() {
    for (auto const& binding : g_trayHotkeys) if (binding.load()) return true;
    return false;
}

static void LoadTrayHotkeys() {
    constexpr PCWSTR names[]{L"bluetooth.hotkey", L"network.hotkey", L"battery.hotkey", L"sound.switchOutputHotkey"};
    static_assert(ARRAYSIZE(names)==kTrayHotkeyCount);
    DWORD bindings[kTrayHotkeyCount]{};
    for (size_t i = 0; i < ARRAYSIZE(names); ++i) {
        PCWSTR value = Wh_GetStringSetting(names[i]);
        UINT modifiers = 0, vk = 0;
        if (*value) {
            if (TryParseShortcut(value, &modifiers, &vk) && modifiers && vk < 256)
                bindings[i] = (modifiers << 16) | vk;
            else
                Wh_Log(L"Invalid tray hotkey for %s: %s", names[i], value);
        }
        Wh_FreeStringSetting(value);
    }
    // Retain the existing flyout bindings if the output shortcut conflicts.
    for (size_t i=0;i<kTrayHotkeyCount;++i) {
        if (!bindings[i]) continue;
        for (size_t j=0;j<i;++j) {
            if (bindings[i]!=bindings[j]) continue;
            Wh_Log(L"Duplicate tray hotkeys: %s takes precedence over %s.",names[j],names[i]);
            bindings[i]=0;
            break;
        }
    }
    for (size_t i = 0; i < ARRAYSIZE(bindings); ++i) g_trayHotkeys[i] = bindings[i];
}

static bool SendShortcut(UINT modifiers, UINT vk) {
    std::vector<INPUT> inputs;
    inputs.reserve(18);

    auto addKey = [&inputs](WORD key, DWORD flags) {
        INPUT input{};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = key;
        input.ki.dwFlags = flags;
        inputs.push_back(input);
    };

    struct Modifier { UINT flag; WORD key; };
    constexpr Modifier allModifiers[] = {
        {MOD_CONTROL, VK_CONTROL}, {MOD_SHIFT, VK_SHIFT},
        {MOD_ALT, VK_MENU}, {MOD_WIN, VK_LWIN},
    };
    std::vector<WORD> released;
    // Prevent an unrelated held modifier (for example Shift) from changing a
    // built-in shortcut into a different command. Restore it afterwards when
    // the physical key is still down.
    for (auto const& modifier : allModifiers) {
        if (!(modifiers & modifier.flag) &&
            (GetAsyncKeyState(modifier.key) & 0x8000)) {
            addKey(modifier.key, KEYEVENTF_KEYUP);
            released.push_back(modifier.key);
        }
    }

    if (modifiers & MOD_CONTROL) addKey(VK_CONTROL, 0);
    if (modifiers & MOD_SHIFT) addKey(VK_SHIFT, 0);
    if (modifiers & MOD_ALT) addKey(VK_MENU, 0);
    if (modifiers & MOD_WIN) addKey(VK_LWIN, 0);

    addKey(static_cast<WORD>(vk), 0);
    addKey(static_cast<WORD>(vk), KEYEVENTF_KEYUP);

    if (modifiers & MOD_WIN) addKey(VK_LWIN, KEYEVENTF_KEYUP);
    if (modifiers & MOD_ALT) addKey(VK_MENU, KEYEVENTF_KEYUP);
    if (modifiers & MOD_SHIFT) addKey(VK_SHIFT, KEYEVENTF_KEYUP);
    if (modifiers & MOD_CONTROL) addKey(VK_CONTROL, KEYEVENTF_KEYUP);

    for (auto it = released.rbegin(); it != released.rend(); ++it) {
        if (GetAsyncKeyState(*it) & 0x8000) addKey(*it, 0);
    }

    UINT sent = SendInput(static_cast<UINT>(inputs.size()), inputs.data(),
                          sizeof(INPUT));
    return sent == inputs.size();
}

// Shell activation and audio-service RPC must never block Explorer's UI.
static void QueueShellWork(std::function<void()> work, DWORD apartment = COINIT_APARTMENTTHREADED) {
    HANDLE thread = StartOwnedWorker([work = std::move(work), apartment] {
        const HRESULT hr = CoInitializeEx(nullptr, apartment);
        if (FAILED(hr)) {
            Wh_Log(L"Shell worker COM initialization failed: 0x%08X", hr);
            return;
        }
        struct ApartmentCleanup { ~ApartmentCleanup() { CoUninitialize(); } } cleanup;
        if (!g_unloading) work();
    });
    if (thread) CloseHandle(thread);
}

static void ExecuteActionWorker(std::wstring const& action) {
    if (action.empty()) {
        return;
    }

    if (StartsWithCI(action, L"web:")) {
        ShellExecuteW(nullptr, L"open", action.substr(4).c_str(), nullptr,
                      nullptr, SW_SHOWNORMAL);
        return;
    }
    if (StartsWithCI(action, L"ms-settings:") ||
        StartsWithCI(action, L"ms-controlcenter:") ||
        StartsWithCI(action, L"ms-availablenetworks:") ||
        StartsWithCI(action, L"ms-actioncenter:")) {
        const bool flyout = !StartsWithCI(action, L"ms-settings:");
        if (flyout) {
            // Use brokered URI activation first instead of Win32 shell startup
            // feedback. Keep the existing no-picker route for older handlers.
            try {
                using winrt::Windows::System::Launcher;
                if (Launcher::LaunchUriAsync(wf::Uri(action)).get()) {
                    Wh_Log(L"Broker accepted shell flyout %s.", action.c_str());
                    return;
                }
                Wh_Log(L"Broker did not accept %s; trying the no-picker ShellExecute route.", action.c_str());
            } catch (...) {
                Wh_Log(L"Brokered flyout URI activation failed: 0x%08X",
                       winrt::to_hresult());
            }
            if (g_unloading) return;
            // A missing protocol handler must not open the app-selection UI.
            SHELLEXECUTEINFOW info{sizeof(info)};
            info.fMask = SEE_MASK_FLAG_NO_UI;
            info.lpVerb = L"open";
            info.lpFile = action.c_str();
            info.nShow = SW_SHOWNORMAL;
            const BOOL result = ShellExecuteExW(&info);
            Wh_Log(L"Shell flyout URI dispatch: success=%d error=%lu",
                   result, result ? ERROR_SUCCESS : GetLastError());
        } else {
            ShellExecuteW(nullptr, L"open", action.c_str(), nullptr,
                          nullptr, SW_SHOWNORMAL);
        }
        return;
    }
    if (StartsWithCI(action, L"cmd:")) {
        std::wstring args = L"/C " + action.substr(4);
        ShellExecuteW(nullptr, L"open", L"cmd.exe", args.c_str(), nullptr,
                      SW_HIDE);
        return;
    }
    if (StartsWithCI(action, L"ps:") || StartsWithCI(action, L"powershell:")) {
        const size_t prefixLength = StartsWithCI(action, L"ps:") ? 3 : 11;
        std::wstring args =
            L"-NoProfile -ExecutionPolicy Bypass -Command " +
            action.substr(prefixLength);
        ShellExecuteW(nullptr, L"open", L"powershell.exe", args.c_str(),
                      nullptr, SW_HIDE);
        return;
    }
    if (StartsWithCI(action, L"key:") || StartsWithCI(action, L"hotkey:")) {
        std::wstring shortcut =
            StartsWithCI(action, L"key:") ? action.substr(4)
                                           : action.substr(7);
        UINT modifiers = 0;
        UINT vk = 0;
        if (!TryParseShortcut(shortcut, &modifiers, &vk)) {
            Wh_Log(L"Invalid replacement button shortcut action: %s",
                   shortcut.c_str());
            return;
        }
        if (!SendShortcut(modifiers, vk)) {
            Wh_Log(L"Failed to send replacement button shortcut: %s",
                   shortcut.c_str());
        }
        return;
    }
    if (!action.empty() && action.front() == L'~') {
        std::wstring target = action.substr(1);
        std::wstring resolved;
        if (GetKnownFolderPath(target.c_str(), resolved)) {
            ShellExecuteW(nullptr, L"open", resolved.c_str(), nullptr, nullptr,
                          SW_SHOWNORMAL);
            return;
        }
        wchar_t buffer[MAX_PATH * 4]{};
        if (SearchPathW(nullptr, target.c_str(), nullptr, ARRAYSIZE(buffer),
                        buffer, nullptr)) {
            ShellExecuteW(nullptr, L"open", buffer, nullptr, nullptr,
                          SW_SHOWNORMAL);
            return;
        }
        Wh_Log(L"Replacement button ~search target not found: %s",
               target.c_str());
        return;
    }

    std::wstring path = StripQuotes(action);
    ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr,
                  SW_SHOWNORMAL);
    return;
}


static void ExecuteAction(std::wstring const& action,
                          std::function<void()> launched = {}) {
    if (action.empty()) return;
    const auto queuedAt = GetTickCount64();
    QueueShellWork([action, launched = std::move(launched), queuedAt] {
        Wh_Log(L"Shell action worker ready after %llu ms.", GetTickCount64() - queuedAt);
        // Arm focus/dismiss tracking before activation can block on shell
        // initialization or device discovery.
        if (launched && !g_unloading) launched();
        const auto started = GetTickCount64();
        ExecuteActionWorker(action);
        Wh_Log(L"Shell action dispatch completed in %llu ms.",
               GetTickCount64() - started);
    }, (StartsWithCI(action, L"ms-controlcenter:") ||
        StartsWithCI(action, L"ms-availablenetworks:") ||
        StartsWithCI(action, L"ms-actioncenter:")) ? COINIT_MULTITHREADED : COINIT_APARTMENTTHREADED);
}

static void LaunchUri(PCWSTR uri, std::function<void()> launched = {}) {
    ExecuteAction(uri, std::move(launched));
}

// Safe initial routes also cover a click while the startup probe is pending.
// The probe never launches a URI and never runs on Explorer's UI thread.
static std::atomic<PCWSTR> g_bluetoothFlyoutUri{L"ms-actioncenter:controlcenter/bluetooth"};
static std::atomic<PCWSTR> g_soundOutputFlyoutUri{L"ms-actioncenter:controlcenter/volume"};
static std::atomic<PCWSTR> g_castFlyoutUri{L"ms-actioncenter:controlcenter/cast"};
// Pending/Unknown means try the URI without error UI. Only confirmed absence
// disables it, so an early click or transient probe failure isn't lost.
static std::atomic<PCWSTR> g_controlCenterFlyoutUri{L"ms-controlcenter:"};

static winrt::Windows::System::LaunchQuerySupportStatus QueryFlyoutUriSupport(PCWSTR uri) {
    using namespace winrt::Windows::System;
    try {
        return Launcher::QueryUriSupportAsync(wf::Uri(uri),
                                              LaunchQuerySupportType::Uri).get();
    } catch (...) {
        Wh_Log(L"Flyout URI support query failed for %s: 0x%08X",
               uri, winrt::to_hresult());
        return LaunchQuerySupportStatus::Unknown;
    }
}

static void ResolveFlyoutUri(std::atomic<PCWSTR>& cache,
                              PCWSTR preferred, PCWSTR fallback) {
    using Status = winrt::Windows::System::LaunchQuerySupportStatus;
    const auto preferredSupport = QueryFlyoutUriSupport(preferred);
    if (g_unloading) return;
    if (preferredSupport == Status::Available) {
        cache = preferred;
    } else {
        const auto fallbackSupport = QueryFlyoutUriSupport(fallback);
        if (g_unloading) return;
        if (fallbackSupport == Status::Available) {
            cache = fallback;
        } else {
            const auto absent = [](Status status) {
                return status == Status::NotSupported || status == Status::AppNotInstalled;
            };
            // Only suppress activation when Windows confirms both handlers
            // are absent. Transient errors retain the initial legacy route.
            if (absent(preferredSupport) && absent(fallbackSupport)) cache = nullptr;
        }
    }
    PCWSTR selected = cache.load();
    Wh_Log(L"Cached flyout URI for %s: %s", preferred,
           selected ? selected : L"no supported handler");
}

static void ResolveFlyoutUrisAsync() {
    HANDLE worker = StartOwnedWorker([] {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        struct ApartmentCleanup { ~ApartmentCleanup() { winrt::uninit_apartment(); } } cleanup;
        // Control Center has no confirmed older-Windows URI. A negative probe
        // suppresses it; inconclusive results retain the no-UI launch attempt.
        const auto controlCenterSupport = QueryFlyoutUriSupport(L"ms-controlcenter:");
        if (g_unloading) return;
        using Status = winrt::Windows::System::LaunchQuerySupportStatus;
        if (controlCenterSupport == Status::NotSupported ||
            controlCenterSupport == Status::AppNotInstalled)
            g_controlCenterFlyoutUri = nullptr;
        Wh_Log(L"Control Center URI support: %d", static_cast<int>(controlCenterSupport));
        ResolveFlyoutUri(g_bluetoothFlyoutUri, L"ms-controlcenter:bluetooth",
                         L"ms-actioncenter:controlcenter/bluetooth");
        if (!g_unloading)
            ResolveFlyoutUri(g_soundOutputFlyoutUri,
                             L"ms-actioncenter:controlcenter/volume",
                             L"ms-controlcenter:volume");
        if (!g_unloading)
            ResolveFlyoutUri(g_castFlyoutUri, L"ms-controlcenter:cast",
                             L"ms-actioncenter:controlcenter/cast");
    });
    if (worker) CloseHandle(worker);
}

static void LaunchCachedFlyoutUri(std::atomic<PCWSTR> const& cache,
                                  std::function<void()> launched) {
    PCWSTR uri = cache.load();
    if (uri) LaunchUri(uri, std::move(launched));
    else Wh_Log(L"Flyout activation skipped: Windows reports no supported URI handler.");
}

static void OpenBluetooth(std::function<void()> launched = {}) {
    LaunchCachedFlyoutUri(g_bluetoothFlyoutUri, std::move(launched));
}

static void OpenControlCenter(std::function<void()> launched = {}) {
    if (PCWSTR uri = g_controlCenterFlyoutUri.load()) {
        LaunchUri(uri, std::move(launched));
    } else {
        Wh_Log(L"Control Center URI unavailable. "
               L"On older Windows, assign the custom action key:Win+A.");
    }
}

static bool InvokeNamedButton(IUIAutomation* automation,
                              IUIAutomationElement* root, PCWSTR label) {
    VARIANT nameValue{};
    nameValue.vt = VT_BSTR;
    nameValue.bstrVal = SysAllocString(label);
    winrt::com_ptr<IUIAutomationCondition> nameCondition;
    automation->CreatePropertyCondition(UIA_NamePropertyId,
        nameValue, nameCondition.put());
    VariantClear(&nameValue);
    winrt::com_ptr<IUIAutomationElementArray> matches;
    if (nameCondition)
        root->FindAll(TreeScope_Subtree, nameCondition.get(), matches.put());
    int count = 0;
    if (matches) matches->get_Length(&count);
    for (int i = 0; i < count && !g_unloading; ++i) {
        winrt::com_ptr<IUIAutomationElement> button;
        matches->GetElement(i, button.put());
        BOOL enabled = FALSE, offscreen = TRUE;
        CONTROLTYPEID type = 0;
        if (!button) continue;
        button->get_CurrentIsEnabled(&enabled);
        button->get_CurrentIsOffscreen(&offscreen);
        button->get_CurrentControlType(&type);
        if (!enabled || offscreen || type != UIA_ButtonControlTypeId) continue;
        winrt::com_ptr<IUIAutomationInvokePattern> invoke;
        button->GetCurrentPatternAs(UIA_InvokePatternId,
            __uuidof(IUIAutomationInvokePattern), invoke.put_void());
        if (invoke && !g_unloading && SUCCEEDED(invoke->Invoke())) return true;
    }
    return false;
}

static void InvokeSettingsAddDevice() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    struct ApartmentCleanup { ~ApartmentCleanup() { winrt::uninit_apartment(); } } cleanup;
    winrt::com_ptr<IUIAutomation> automation;
    winrt::check_hresult(CoCreateInstance(__uuidof(CUIAutomation), nullptr,
        CLSCTX_INPROC_SERVER, __uuidof(IUIAutomation), automation.put_void()));
    if (auto timeouts = automation.try_as<IUIAutomation2>()) {
        timeouts->put_ConnectionTimeout(1000);
        timeouts->put_TransactionTimeout(1500);
    }
    winrt::com_ptr<IUIAutomationElement> desktop;
    winrt::check_hresult(automation->GetRootElement(desktop.put()));
    const auto deadline = GetTickCount64() + 5000;
    while (!g_unloading && GetTickCount64() < deadline) {
        DWORD settingsPid = 0;
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snapshot != INVALID_HANDLE_VALUE) {
            PROCESSENTRY32W entry{sizeof(entry)};
            if (Process32FirstW(snapshot, &entry)) {
                do {
                    if (_wcsicmp(entry.szExeFile, L"SystemSettings.exe") == 0) {
                        settingsPid = entry.th32ProcessID;
                        break;
                    }
                } while (Process32NextW(snapshot, &entry));
            }
            CloseHandle(snapshot);
        }
        if (settingsPid) {
            VARIANT pidValue{};
            pidValue.vt = VT_I4;
            pidValue.lVal = settingsPid;
            winrt::com_ptr<IUIAutomationCondition> processCondition;
            winrt::com_ptr<IUIAutomationElement> settings;
            automation->CreatePropertyCondition(UIA_ProcessIdPropertyId,
                pidValue, processCondition.put());
            if (processCondition)
                desktop->FindFirst(TreeScope_Subtree, processCondition.get(), settings.put());
            if (settings) {
                // Invoke a real Settings control, never screen coordinates or
                // keyboard tab counts. Labels are a best-effort English fallback.
                const auto localizedAddDevice = LocalizedText(L"Add device");
                if (InvokeNamedButton(automation.get(), settings.get(), localizedAddDevice.c_str())) return;
                for (auto label : {L"Add device", L"Add a device"}) {
                    if (InvokeNamedButton(automation.get(), settings.get(), label)) return;
                }
            }
        }
        Sleep(100);
    }
    Wh_Log(L"Settings Add device control unavailable; Bluetooth settings remain open.");
}

static void OpenAddBluetoothDevice() {
    if (!g_settings.showLegacyBluetoothMenuItems) {
        QueueShellWork([] {
            auto result = ShellExecuteW(nullptr, L"open", L"ms-settings:bluetooth",
                                         nullptr, nullptr, SW_SHOWNORMAL);
            if (reinterpret_cast<INT_PTR>(result) <= 32 || g_unloading) return;
            HANDLE worker = StartOwnedWorker([] {
                try { InvokeSettingsAddDevice(); }
                catch (...) { Wh_Log(L"Settings Add device automation failed: 0x%08X", winrt::to_hresult()); }
            });
            if (worker) CloseHandle(worker);
        });
        return;
    }
    QueueShellWork([] {
        HINSTANCE result = ShellExecuteW(nullptr, L"open", L"DevicePairingWizard.exe",
                                         L"/bluetooth", nullptr, SW_SHOWNORMAL);
        Wh_Log(L"ShellExecuteW(DevicePairingWizard.exe /bluetooth) returned %p", result);
    });
}

static void OpenNetwork(std::function<void()> launched = {}) {
    LaunchUri(L"ms-availablenetworks:", std::move(launched));
}

static void OpenSoundOutput(std::function<void()> launched = {}) {
    // Activate the native Sound output page without injecting keyboard input.
    // Use the shell worker, just like the Bluetooth and network flyouts.
    LaunchCachedFlyoutUri(g_soundOutputFlyoutUri, std::move(launched));
}

static std::atomic<int> g_airplaneModeState{-1};
static std::atomic<bool> g_airplaneModeQueryBusy{false};

static bool QueryAirplaneModeLikelyEnabled() {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    const bool coInitialized = SUCCEEDED(hr);
    if (hr == RPC_E_CHANGED_MODE) hr = S_OK;
    if (FAILED(hr)) return false;
    try {
        auto access = wdr::Radio::RequestAccessAsync().get();
        if (access != wdr::RadioAccessStatus::Allowed) {
            if (coInitialized) CoUninitialize();
            return false;
        }

        auto radios = wdr::Radio::GetRadiosAsync().get();
        bool sawWirelessRadio = false;
        bool sawOnWirelessRadio = false;
        for (auto const& radio : radios) {
            auto kind = radio.Kind();
            if (kind != wdr::RadioKind::WiFi &&
                kind != wdr::RadioKind::Bluetooth &&
                kind != wdr::RadioKind::MobileBroadband) {
                continue;
            }

            sawWirelessRadio = true;
            if (radio.State() == wdr::RadioState::On) {
                sawOnWirelessRadio = true;
            }
        }

        const bool enabled = sawWirelessRadio && !sawOnWirelessRadio;
        if (coInitialized) CoUninitialize();
        return enabled;
    } catch (...) {
        if (coInitialized) CoUninitialize();
        Wh_Log(L"Airplane mode state query failed: 0x%08X", winrt::to_hresult());
        return false;
    }
}

static void RefreshAirplaneModeAsync() {
    if (g_airplaneModeState.load() >= 0 || g_airplaneModeQueryBusy.exchange(true)) return;
    HANDLE thread = StartOwnedWorker([] {
        const bool enabled = QueryAirplaneModeLikelyEnabled();
        g_airplaneModeState.store(enabled ? 1 : 0);
        g_airplaneModeQueryBusy.store(false);
        RequestTrayRefresh(RefreshNetwork);
    });
    if (thread) CloseHandle(thread);
    else g_airplaneModeQueryBusy.store(false);
}

struct RadioChangeWork {
    bool enabled;
};

static DWORD WINAPI SetAirplaneModeLikelyEnabledThreadProc(void* param) {
    const auto work = *static_cast<RadioChangeWork*>(param);
    delete static_cast<RadioChangeWork*>(param);
    const bool enabled = work.enabled;
    bool coInitialized = false;

    try {
        HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        coInitialized = SUCCEEDED(hr);
        if (hr == RPC_E_CHANGED_MODE) hr = S_OK;
        if (FAILED(hr)) winrt::throw_hresult(hr);

        auto access = wdr::Radio::RequestAccessAsync().get();
        if (access == wdr::RadioAccessStatus::Allowed) {
            auto radios = wdr::Radio::GetRadiosAsync().get();
            const auto targetState =
                enabled ? wdr::RadioState::Off : wdr::RadioState::On;
            for (auto const& radio : radios) {
                auto kind = radio.Kind();
                if (kind == wdr::RadioKind::WiFi ||
                    kind == wdr::RadioKind::Bluetooth ||
                    kind == wdr::RadioKind::MobileBroadband) {
                    radio.SetStateAsync(targetState).get();
                }
            }
        }

    } catch (...) {
        // A worker may finish after Windhawk has begun unloading the mod.
    }
    if (coInitialized) CoUninitialize();
    g_airplaneModeState.store(enabled ? 0 : 1);
    RequestTrayRefresh(RefreshRadios | RefreshNetwork | RefreshAudio | RefreshAudioDevices);
    return 0;
}

static void SetAirplaneModeLikelyEnabled(bool enabled) {
    if (g_unloading) return;
    auto* value = new (std::nothrow) RadioChangeWork{enabled};
    HANDLE thread = value ? StartOwnedWorker([value] {
        SetAirplaneModeLikelyEnabledThreadProc(value);
    }) : nullptr;
    if (thread) {
        CloseHandle(thread);
    } else {
        delete value;
    }
}

// Radio state changes run outside the XAML thread and use live device state.
static std::atomic<bool> g_radioToggleBusy{false};
static void ToggleTrayRadio(wdr::RadioKind kind) {
    if (g_unloading || g_radioToggleBusy.exchange(true)) return;
    HANDLE thread = StartOwnedWorker([kind] {
        bool initialized = false;
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            initialized = true;
            {
                const auto access = wdr::Radio::RequestAccessAsync().get();
                if (access == wdr::RadioAccessStatus::Allowed) {
                    auto radios = wdr::Radio::GetRadiosAsync().get();
                    bool anyOn = false;
                    for (auto const& radio : radios)
                        if (radio.Kind() == kind && radio.State() == wdr::RadioState::On) anyOn = true;
                    const auto target = anyOn ? wdr::RadioState::Off : wdr::RadioState::On;
                    for (auto const& radio : radios) {
                        if (g_unloading) break;
                        if (radio.Kind() != kind) continue;
                        const auto result = radio.SetStateAsync(target).get();
                        if (result != wdr::RadioAccessStatus::Allowed)
                            Wh_Log(L"Radio toggle denied: kind=%d status=%d", static_cast<int>(kind), static_cast<int>(result));
                    }
                } else {
                    Wh_Log(L"Radio toggle access denied: kind=%d status=%d", static_cast<int>(kind), static_cast<int>(access));
                }
            }
        } catch (...) {
            Wh_Log(L"Radio toggle failed: %08X", winrt::to_hresult());
        }
        if (initialized) winrt::uninit_apartment();
        g_radioToggleBusy.store(false);
        RequestTrayRefresh(RefreshRadios | RefreshNetwork);
    });
    if (thread) CloseHandle(thread);
    else g_radioToggleBusy.store(false);
}

struct WindowSearchByPid {
    DWORD pid = 0;
    HWND hwnd = nullptr;
};

static BOOL CALLBACK FindVisibleWindowByPidProc(HWND hwnd, LPARAM lParam) {
    auto* search = reinterpret_cast<WindowSearchByPid*>(lParam);
    if (!search || !IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return TRUE;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != search->pid) {
        return TRUE;
    }

    RECT rect{};
    if (!GetWindowRect(hwnd, &rect) ||
        rect.right - rect.left < 100 || rect.bottom - rect.top < 100) {
        return TRUE;
    }

    search->hwnd = hwnd;
    return FALSE;
}

static HWND FindVisibleWindowByPid(DWORD pid) {
    WindowSearchByPid search{};
    search.pid = pid;
    EnumWindows(FindVisibleWindowByPidProc, reinterpret_cast<LPARAM>(&search));
    return search.hwnd;
}

static int ClampInt(int value, int minValue, int maxValue) {
    if (value < minValue) {
        return minValue;
    }
    if (value > maxValue) {
        return maxValue;
    }
    return value;
}

static void PositionWindowNearTaskbar(HWND hwnd, PCWSTR label) {
    if (!hwnd) {
        return;
    }

    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!taskbar) {
        Wh_Log(L"%s placement: Shell_TrayWnd not found.", label);
        return;
    }

    RECT taskbarRect{};
    RECT mixerRect{};
    if (!GetWindowRect(taskbar, &taskbarRect) ||
        !GetWindowRect(hwnd, &mixerRect)) {
        Wh_Log(L"%s placement: failed to read window rectangles.", label);
        return;
    }

    HMONITOR monitor = MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    if (!GetMonitorInfoW(monitor, &monitorInfo)) {
        Wh_Log(L"sndvol placement: GetMonitorInfoW failed.");
        return;
    }

    const int gap = 10;
    const int mixerWidth = mixerRect.right - mixerRect.left;
    const int mixerHeight = mixerRect.bottom - mixerRect.top;
    const int monitorWidth = monitorInfo.rcMonitor.right - monitorInfo.rcMonitor.left;
    const int monitorHeight = monitorInfo.rcMonitor.bottom - monitorInfo.rcMonitor.top;
    const int taskbarWidth = taskbarRect.right - taskbarRect.left;
    const int taskbarHeight = taskbarRect.bottom - taskbarRect.top;

    enum class TaskbarEdge {
        Top,
        Bottom,
        Left,
        Right,
    };

    TaskbarEdge edge = TaskbarEdge::Bottom;
    if (taskbarWidth >= taskbarHeight) {
        const int distanceToTop =
            abs(taskbarRect.top - monitorInfo.rcMonitor.top);
        const int distanceToBottom =
            abs(monitorInfo.rcMonitor.bottom - taskbarRect.bottom);
        edge = distanceToTop <= distanceToBottom ? TaskbarEdge::Top
                                                 : TaskbarEdge::Bottom;
    } else {
        const int distanceToLeft =
            abs(taskbarRect.left - monitorInfo.rcMonitor.left);
        const int distanceToRight =
            abs(monitorInfo.rcMonitor.right - taskbarRect.right);
        edge = distanceToLeft <= distanceToRight ? TaskbarEdge::Left
                                                 : TaskbarEdge::Right;
    }

    int x = taskbarRect.right - mixerWidth - gap;
    int y = taskbarRect.bottom + gap;

    switch (edge) {
        case TaskbarEdge::Top:
            x = taskbarRect.right - mixerWidth - gap;
            y = taskbarRect.bottom + gap;
            break;
        case TaskbarEdge::Bottom:
            x = taskbarRect.right - mixerWidth - gap;
            y = taskbarRect.top - mixerHeight - gap;
            break;
        case TaskbarEdge::Left:
            x = taskbarRect.right + gap;
            y = taskbarRect.bottom - mixerHeight - gap;
            break;
        case TaskbarEdge::Right:
            x = taskbarRect.left - mixerWidth - gap;
            y = taskbarRect.bottom - mixerHeight - gap;
            break;
    }

    x = ClampInt(x, monitorInfo.rcWork.left + gap,
                 monitorInfo.rcWork.right - mixerWidth - gap);
    y = ClampInt(y, monitorInfo.rcWork.top + gap,
                 monitorInfo.rcWork.bottom - mixerHeight - gap);

    SetWindowPos(hwnd, HWND_TOP, x, y, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    Wh_Log(L"%s placement: moved hwnd=%p to %d,%d near taskbar rect=%ld,%ld,%ld,%ld monitor=%ldx%ld.",
           label, hwnd, x, y, taskbarRect.left, taskbarRect.top,
           taskbarRect.right, taskbarRect.bottom, monitorWidth, monitorHeight);
}

struct PositionNearTaskbarRequest {
    HANDLE process = nullptr;
    std::wstring label = L"window";
};

static DWORD WINAPI PositionWindowNearTaskbarThreadProc(void* param) {
    auto* request = static_cast<PositionNearTaskbarRequest*>(param);
    HANDLE process = request ? request->process : nullptr;
    std::wstring label = request ? std::move(request->label) : L"window";
    delete request;
    if (!process) {
        return 0;
    }

    DWORD pid = GetProcessId(process);
    // Keep teardown responsive: placement is cosmetic and must yield quickly
    // once the mod is unloading.
    for (int i = 0; i < 20 && !g_unloading; ++i) {
        const DWORD idle = WaitForInputIdle(process, 100);
        if (idle == 0 || idle == WAIT_FAILED) break;
    }

    HWND hwnd = nullptr;
    for (int i = 0; i < 40 && !hwnd && !g_unloading; ++i) {
        hwnd = FindVisibleWindowByPid(pid);
        if (!hwnd) {
            Sleep(50);
        }
    }

    if (hwnd) {
        PositionWindowNearTaskbar(hwnd, label.c_str());
    } else {
        Wh_Log(L"%s placement: no visible top-level window found for pid=%lu.",
               label.c_str(), pid);
    }

    CloseHandle(process);
    return 0;
}

static void OpenVolumeMixer() {
    QueueShellWork([] {
        SHELLEXECUTEINFOW sei{};
        sei.cbSize = sizeof(sei);
        sei.fMask = SEE_MASK_NOCLOSEPROCESS;
        sei.lpVerb = L"open";
        sei.lpFile = L"sndvol.exe";
        sei.nShow = SW_SHOWNORMAL;

        if (!ShellExecuteExW(&sei)) {
            Wh_Log(L"ShellExecuteExW(sndvol.exe) failed: %lu", GetLastError());
            return;
        }

        Wh_Log(L"ShellExecuteExW(sndvol.exe) process=%p", sei.hProcess);
        if (sei.hProcess) {
            auto* request = new (std::nothrow) PositionNearTaskbarRequest{
                sei.hProcess, L"sndvol"};
            HANDLE thread = request ? StartOwnedWorker([request] { PositionWindowNearTaskbarThreadProc(request); })
                                    : nullptr;
            if (thread) {
                CloseHandle(thread);
            } else {
                Wh_Log(L"sndvol placement: CreateThread failed: %lu",
                       GetLastError());
                delete request;
                CloseHandle(sei.hProcess);
            }
        }
    });
}


static void OpenControlPanelWindow(PCWSTR parameters, PCWSTR label) {
    QueueShellWork([parameters = std::wstring(parameters), label = std::wstring(label)] {
        SHELLEXECUTEINFOW sei{};
        sei.cbSize = sizeof(sei);
        sei.fMask = SEE_MASK_NOCLOSEPROCESS;
        sei.lpVerb = L"open";
        sei.lpFile = L"control.exe";
        sei.lpParameters = parameters.c_str();
        sei.nShow = SW_SHOWNORMAL;

        if (!ShellExecuteExW(&sei)) {
            Wh_Log(L"ShellExecuteExW(control.exe %s) failed: %lu", parameters.c_str(),
                   GetLastError());
            return;
        }

        if (sei.hProcess) {
            auto* request = new (std::nothrow) PositionNearTaskbarRequest{
                sei.hProcess, label};
            HANDLE thread = request ? StartOwnedWorker([request] { PositionWindowNearTaskbarThreadProc(request); })
                                    : nullptr;
            if (thread) {
                CloseHandle(thread);
            } else {
                Wh_Log(L"%s placement: CreateThread failed: %lu", label.c_str(),
                       GetLastError());
                delete request;
                CloseHandle(sei.hProcess);
            }
        }
    });
}


static void OpenSoundsControlPanel() {
    OpenControlPanelWindow(L"mmsys.cpl,,2", L"sounds control panel");
}

static void OpenBluetoothFileTransfer(bool send) {
    QueueShellWork([send] {
        ShellExecuteW(nullptr, L"open", L"fsquirt.exe",
                      send ? L"-send" : L"-receive", nullptr, SW_SHOWNORMAL);
    });
}

static void OpenSound(std::function<void()> launched = {}) {
    if (_wcsicmp(g_settings.soundClickAction.c_str(), L"sound_output") == 0) {
        OpenSoundOutput(std::move(launched));
        return;
    }

    if (_wcsicmp(g_settings.soundClickAction.c_str(), L"sndvol") == 0) {
        OpenVolumeMixer();
        return;
    }

    OpenControlCenter(std::move(launched));
}

static std::wstring GetAudioEndpointFriendlyName(IMMDevice* device) {
    if (!device) {
        return {};
    }

    IPropertyStore* properties = nullptr;
    HRESULT hr = device->OpenPropertyStore(STGM_READ, &properties);
    if (FAILED(hr) || !properties) {
        return {};
    }

    PROPVARIANT value;
    PropVariantInit(&value);
    std::wstring name;
    if (SUCCEEDED(properties->GetValue(PKEY_Device_FriendlyName, &value)) &&
        value.vt == VT_LPWSTR && value.pwszVal) {
        name = value.pwszVal;
    }

    PropVariantClear(&value);
    properties->Release();
    return name;
}

static constexpr PROPERTYKEY kAudioEndpointFormFactorKey = {
    {0x1da5d803,
     0xd492,
     0x4edd,
     {0x8c, 0x23, 0xe0, 0xc0, 0xff, 0xee, 0x7f, 0x0e}},
    0};

static EndpointFormFactor GetAudioEndpointFormFactor(IMMDevice* device) {
    if (!device) {
        return UnknownFormFactor;
    }

    IPropertyStore* properties = nullptr;
    HRESULT hr = device->OpenPropertyStore(STGM_READ, &properties);
    if (FAILED(hr) || !properties) {
        return UnknownFormFactor;
    }

    PROPVARIANT value;
    PropVariantInit(&value);
    EndpointFormFactor formFactor = UnknownFormFactor;
    if (SUCCEEDED(properties->GetValue(kAudioEndpointFormFactorKey,
                                       &value))) {
        if (value.vt == VT_UI4 || value.vt == VT_UINT) {
            formFactor = static_cast<EndpointFormFactor>(value.ulVal);
        } else if (value.vt == VT_I4 || value.vt == VT_INT) {
            formFactor = static_cast<EndpointFormFactor>(value.lVal);
        }
    }

    PropVariantClear(&value);
    properties->Release();
    return formFactor;
}

static SoundState GetSoundState() {
    SoundState state{};

    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool coInitialized = SUCCEEDED(hr);
    if (hr == RPC_E_CHANGED_MODE) {
        hr = S_OK;
    }
    if (FAILED(hr)) {
        return state;
    }

    IMMDeviceEnumerator* enumerator = nullptr;
    hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                          __uuidof(IMMDeviceEnumerator),
                          reinterpret_cast<void**>(&enumerator));
    if (FAILED(hr) || !enumerator) {
        if (coInitialized) {
            CoUninitialize();
        }
        return state;
    }

    IMMDevice* device = nullptr;
    hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
    enumerator->Release();
    if (FAILED(hr) || !device) {
        if (coInitialized) {
            CoUninitialize();
        }
        return state;
    }

    state.outputName = GetAudioEndpointFriendlyName(device);
    state.outputFormFactor = GetAudioEndpointFormFactor(device);

    IAudioEndpointVolume* volume = nullptr;
    hr = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                          reinterpret_cast<void**>(&volume));
    device->Release();
    if (FAILED(hr) || !volume) {
        if (coInitialized) {
            CoUninitialize();
        }
        return state;
    }

    BOOL muted = FALSE;
    float level = 0.0f;
    if (SUCCEEDED(volume->GetMute(&muted)) &&
        SUCCEEDED(volume->GetMasterVolumeLevelScalar(&level))) {
        state.available = true;
        state.muted = muted != FALSE;
        if (level < 0.0f) {
            level = 0.0f;
        } else if (level > 1.0f) {
            level = 1.0f;
        }
        state.volume = level;
    }

    volume->Release();
    if (coInitialized) {
        CoUninitialize();
    }
    return state;
}

static void StepDefaultEndpointVolumeWorker(IAudioEndpointVolume* volume, int steps, int configuredStep) {
    if (!steps) return;
    const bool up = steps > 0;
    if (!volume) return;

    BOOL muted = FALSE;
    HRESULT hr = volume->GetMute(&muted);
    if (SUCCEEDED(hr) && muted) {
        hr = volume->SetMute(FALSE, nullptr);
    }

    if (SUCCEEDED(hr)) {
        float current = 0;
        if (configuredStep > 0 &&
            SUCCEEDED(volume->GetMasterVolumeLevelScalar(&current))) {
            const float step = static_cast<float>(configuredStep) * steps / 100.0f;
            const float target = (std::clamp)(current + step, 0.0f, 1.0f);
            hr = volume->SetMasterVolumeLevelScalar(target, nullptr);
        } else {
            for (int remaining = std::abs(steps); remaining && SUCCEEDED(hr); --remaining)
                hr = up ? volume->VolumeStepUp(nullptr)
                        : volume->VolumeStepDown(nullptr);
        }
    }
    Wh_Log(L"Sound wheel: VolumeStep%s returned 0x%08X", up ? L"Up" : L"Down",
           hr);

}

static void ToggleDefaultEndpointMuteWorker(IAudioEndpointVolume* volume) {
    if (!volume) return;

    BOOL muted = FALSE;
    HRESULT hr = volume->GetMute(&muted);
    if (SUCCEEDED(hr)) {
        hr = volume->SetMute(!muted, nullptr);
    }
    Wh_Log(L"Sound middle-click mute toggle returned 0x%08X", hr);

}

static std::vector<AudioOutputEndpoint> GetActiveAudioOutputEndpoints() {
    std::vector<AudioOutputEndpoint> result;
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const bool coInitialized = SUCCEEDED(hr);
    if (hr == RPC_E_CHANGED_MODE) {
        hr = S_OK;
    }
    if (FAILED(hr)) {
        return result;
    }

    IMMDeviceEnumerator* enumerator = nullptr;
    hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                          __uuidof(IMMDeviceEnumerator),
                          reinterpret_cast<void**>(&enumerator));
    if (FAILED(hr) || !enumerator) {
        if (coInitialized) CoUninitialize();
        return result;
    }

    std::wstring defaultId;
    IMMDevice* defaultDevice = nullptr;
    if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole,
                                                      &defaultDevice)) &&
        defaultDevice) {
        LPWSTR id = nullptr;
        if (SUCCEEDED(defaultDevice->GetId(&id)) && id) {
            defaultId = id;
            CoTaskMemFree(id);
        }
        defaultDevice->Release();
    }

    IMMDeviceCollection* devices = nullptr;
    if (SUCCEEDED(enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE,
                                                  &devices)) &&
        devices) {
        UINT count = 0;
        devices->GetCount(&count);
        for (UINT index = 0; index < count; ++index) {
            IMMDevice* device = nullptr;
            if (FAILED(devices->Item(index, &device)) || !device) {
                continue;
            }

            LPWSTR id = nullptr;
            if (SUCCEEDED(device->GetId(&id)) && id) {
                AudioOutputEndpoint endpoint;
                endpoint.id = id;
                endpoint.name = GetAudioEndpointFriendlyName(device);
                endpoint.isDefault = endpoint.id == defaultId;
                if (endpoint.name.empty()) {
                    endpoint.name = L"Audio output";
                }
                result.push_back(std::move(endpoint));
                CoTaskMemFree(id);
            }
            device->Release();
        }
        devices->Release();
    }

    enumerator->Release();
    if (coInitialized) CoUninitialize();
    return result;
}

// The endpoint-selection API is undocumented but stable across modern
// Windows releases. It is what many volume-control utilities use to change
// the default playback device without opening Settings.
struct IPolicyConfigVista : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT,
                                                       WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, WAVEFORMATEX*,
                                                       WAVEFORMATEX*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT,
                                                           INT64*, INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&,
                                                        PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&,
                                                        const PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR, ERole) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

struct IPolicyConfig : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT,
                                                       WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, WAVEFORMATEX*,
                                                       WAVEFORMATEX*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT,
                                                           INT64*, INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&,
                                                        PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&,
                                                        const PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR, ERole) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

template <typename TPolicy>
static HRESULT SetDefaultAudioOutputWithPolicy(TPolicy* policy,
                                               std::wstring const& id) {
    if (!policy) {
        return E_POINTER;
    }

    HRESULT hr = policy->SetDefaultEndpoint(id.c_str(), eConsole);
    HRESULT hrMultimedia = policy->SetDefaultEndpoint(id.c_str(), eMultimedia);
    HRESULT hrCommunications =
        policy->SetDefaultEndpoint(id.c_str(), eCommunications);
    if (FAILED(hr)) {
        return hr;
    }
    if (FAILED(hrMultimedia)) {
        return hrMultimedia;
    }
    return hrCommunications;
}

static void SetDefaultAudioOutputWorker(std::wstring const& id) {
    if (id.empty()) {
        return;
    }

    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const bool coInitialized = SUCCEEDED(hr);
    if (hr == RPC_E_CHANGED_MODE) hr = S_OK;
    if (FAILED(hr)) return;

    HRESULT finalHr = E_NOINTERFACE;

    const CLSID clsidPolicyConfig =
        {0x870AF99C, 0x171D, 0x4F9E,
         {0xAF, 0x0D, 0xE6, 0x3D, 0xF4, 0x0C, 0x2B, 0xC9}};
    const IID iidPolicyConfig =
        {0xF8679F50, 0x850A, 0x41CF,
         {0x9C, 0x72, 0x43, 0x0F, 0x29, 0x02, 0x90, 0xC8}};
    IPolicyConfig* policy = nullptr;
    hr = CoCreateInstance(clsidPolicyConfig, nullptr, CLSCTX_ALL,
                          iidPolicyConfig,
                          reinterpret_cast<void**>(&policy));
    if (SUCCEEDED(hr) && policy) {
        finalHr = SetDefaultAudioOutputWithPolicy(policy, id);
        Wh_Log(L"Set default audio output with IPolicyConfig [%s]: 0x%08X",
               id.c_str(), finalHr);
        policy->Release();
    } else {
        Wh_Log(L"CoCreateInstance(IPolicyConfig) failed: 0x%08X", hr);
    }

    if (FAILED(finalHr)) {
        const CLSID clsidPolicyConfigVista =
        {0x294935CE, 0xF637, 0x4E7C,
         {0xA4, 0x1B, 0xAB, 0x25, 0x5B, 0xE8, 0x4F, 0xC6}};
        const IID iidPolicyConfigVista =
        {0x568B9108, 0x44BF, 0x40B4,
         {0x90, 0x06, 0x86, 0xAF, 0xE5, 0xB5, 0xA6, 0x20}};
        IPolicyConfigVista* vistaPolicy = nullptr;
        hr = CoCreateInstance(clsidPolicyConfigVista, nullptr, CLSCTX_ALL,
                              iidPolicyConfigVista,
                              reinterpret_cast<void**>(&vistaPolicy));
        if (SUCCEEDED(hr) && vistaPolicy) {
            finalHr = SetDefaultAudioOutputWithPolicy(vistaPolicy, id);
            Wh_Log(L"Set default audio output with IPolicyConfigVista [%s]: 0x%08X",
                   id.c_str(), finalHr);
            vistaPolicy->Release();
        } else {
            Wh_Log(L"CoCreateInstance(IPolicyConfigVista) failed: 0x%08X", hr);
        }
    }

    Wh_Log(L"Set default audio output final [%s]: 0x%08X", id.c_str(),
           finalHr);
    if (coInitialized) CoUninitialize();
}

enum class AudioWorkKind { Volume, Mute, Output, CycleOutput };
struct AudioWork {
    AudioWorkKind kind;
    int steps = 0;
    int configuredStep = 0;
    std::wstring outputId;
};
static std::mutex g_audioWorkLock;
static std::deque<AudioWork> g_audioWork;

static void AppendAudioWork(std::deque<AudioWork>& queue, AudioWork work) {
    if (work.kind == AudioWorkKind::Volume && !queue.empty()) {
        auto& last = queue.back();
        // Preserve direction changes at 0/100%, mute/output boundaries, and
        // the step setting captured at the time of the input.
        if (last.kind == AudioWorkKind::Volume &&
            last.configuredStep == work.configuredStep &&
            (last.steps > 0) == (work.steps > 0) &&
            std::abs(static_cast<long long>(last.steps) + work.steps) <= INT_MAX) {
            last.steps += work.steps;
            return;
        }
    }
    queue.push_back(std::move(work));
}

static void QueueAudioWork(AudioWork work) {
    {
        std::lock_guard lock(g_audioWorkLock);
        if (g_unloading) return;
        AppendAudioWork(g_audioWork, std::move(work));
    }
    RequestTrayRefresh(RefreshAudioWork);
}

static std::deque<AudioWork> TakeAudioWork() {
    std::lock_guard lock(g_audioWorkLock);
    std::deque<AudioWork> work;
    work.swap(g_audioWork);
    return work;
}

// Resolve the next device on the audio worker, after any earlier switch.
static std::wstring NextAudioOutput(const std::vector<AudioOutputEndpoint>& outputs) {
    if (outputs.size() < 2) return {};
    for (size_t i = 0; i < outputs.size(); ++i)
        if (outputs[i].isDefault) return outputs[(i + 1) % outputs.size()].id;
    return outputs.front().id;
}

static void StepDefaultEndpointVolume(int steps) {
    if (!steps) return;
    QueueAudioWork({AudioWorkKind::Volume, steps, g_settings.volumeWheelStep, {}});
}

static void ToggleDefaultEndpointMute() {
    QueueAudioWork({AudioWorkKind::Mute});
}

static void SetDefaultAudioOutput(std::wstring id) {
    if (id.empty()) return;
    QueueAudioWork({AudioWorkKind::Output, 0, 0, std::move(id)});
}

static bool IsPhysicalEthernet(MIB_IF_ROW2 const& row) {
    return row.Type == IF_TYPE_ETHERNET_CSMACD &&
           row.InterfaceAndOperStatusFlags.HardwareInterface &&
           !row.InterfaceAndOperStatusFlags.FilterInterface &&
           row.MediaConnectState == MediaConnectStateConnected;
}

static bool IsBluetoothAvailable() {
    // Radio enumeration reports the user-visible Bluetooth toggle state. The
    // legacy Bluetooth APIs below only answer whether a hardware radio exists.
    try {
        auto radios = wdr::Radio::GetRadiosAsync().get();
        for (auto const& radio : radios) {
            if (radio.Kind() == wdr::RadioKind::Bluetooth) {
                return radio.State() == wdr::RadioState::On;
            }
        }
        return false;
    } catch (...) {
        // Keep the legacy probe as a compatibility fallback for builds where
        // Windows does not expose the Radio API to Explorer.
    }

    BLUETOOTH_FIND_RADIO_PARAMS params{};
    params.dwSize = sizeof(params);

    HANDLE radio = nullptr;
    HBLUETOOTH_RADIO_FIND find = BluetoothFindFirstRadio(&params, &radio);
    if (!find) {
        return false;
    }

    if (radio) {
        CloseHandle(radio);
    }
    BluetoothFindRadioClose(find);
    return true;
}

static bool HasInternetAccess() {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool coInitialized = SUCCEEDED(hr);
    if (hr == RPC_E_CHANGED_MODE) {
        hr = S_OK;
    }
    if (FAILED(hr)) {
        return false;
    }

    INetworkListManager* networkListManager = nullptr;
    hr = CoCreateInstance(CLSID_NetworkListManager, nullptr, CLSCTX_ALL,
                          IID_PPV_ARGS(&networkListManager));
    if (FAILED(hr) || !networkListManager) {
        if (coInitialized) {
            CoUninitialize();
        }
        return false;
    }

    NLM_CONNECTIVITY connectivity = NLM_CONNECTIVITY_DISCONNECTED;
    bool hasInternet =
        SUCCEEDED(networkListManager->GetConnectivity(&connectivity)) &&
        ((connectivity & NLM_CONNECTIVITY_IPV4_INTERNET) ||
         (connectivity & NLM_CONNECTIVITY_IPV6_INTERNET));

    networkListManager->Release();
    if (coInitialized) {
        CoUninitialize();
    }
    return hasInternet;
}

static std::wstring Dot11SsidToString(DOT11_SSID const& ssid) {
    if (ssid.uSSIDLength == 0) {
        return {};
    }

    char const* bytes = reinterpret_cast<char const*>(ssid.ucSSID);
    int byteCount = static_cast<int>(ssid.uSSIDLength);
    int wideCount =
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes, byteCount,
                            nullptr, 0);
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    if (wideCount <= 0) {
        codePage = CP_ACP;
        flags = 0;
        wideCount =
            MultiByteToWideChar(codePage, flags, bytes, byteCount, nullptr, 0);
    }

    if (wideCount <= 0) {
        return {};
    }

    std::wstring result(static_cast<size_t>(wideCount), L'\0');
    MultiByteToWideChar(codePage, flags, bytes, byteCount, result.data(),
                        wideCount);
    return result;
}

static NetworkState GetNetworkState() {
    NetworkState state{};
    state.internetAccess = HasInternetAccess();
    bool sawWifi = false;
    bool sawEnabledWifi = false;

    HANDLE wlan = nullptr;
    DWORD negotiatedVersion = 0;
    if (WlanOpenHandle(2, nullptr, &negotiatedVersion, &wlan) == ERROR_SUCCESS) {
        PWLAN_INTERFACE_INFO_LIST interfaces = nullptr;
        if (WlanEnumInterfaces(wlan, nullptr, &interfaces) == ERROR_SUCCESS &&
            interfaces) {
            for (DWORD i = 0; i < interfaces->dwNumberOfItems; ++i) {
                auto const& iface = interfaces->InterfaceInfo[i];
                sawWifi = true;

                if (iface.isState != wlan_interface_state_not_ready) {
                    sawEnabledWifi = true;
                }

                if (iface.isState == wlan_interface_state_associating ||
                    iface.isState == wlan_interface_state_discovering ||
                    iface.isState == wlan_interface_state_authenticating) {
                    state.kind = NetworkKind::WifiConnecting;
                }

                if (iface.isState != wlan_interface_state_connected) {
                    continue;
                }

                DWORD dataSize = 0;
                WLAN_OPCODE_VALUE_TYPE opcode{};
                PWLAN_CONNECTION_ATTRIBUTES attrs = nullptr;
                if (WlanQueryInterface(
                        wlan, &iface.InterfaceGuid,
                        wlan_intf_opcode_current_connection, nullptr,
                        &dataSize, reinterpret_cast<PVOID*>(&attrs),
                        &opcode) == ERROR_SUCCESS &&
                    attrs) {
                    state.kind = NetworkKind::Wifi;
                    state.signal =
                        attrs->wlanAssociationAttributes.wlanSignalQuality;
                    state.name = Dot11SsidToString(
                        attrs->wlanAssociationAttributes.dot11Ssid);
                    WlanFreeMemory(attrs);
                    break;
                }
            }
            WlanFreeMemory(interfaces);
        }
        WlanCloseHandle(wlan, nullptr);
    }

    // The native tray prefers a connected physical Ethernet interface over
    // associated Wi-Fi. Keep this precedence when native mirroring is absent.
    PMIB_IF_TABLE2 table = nullptr;
    if (GetIfTable2(&table) == NO_ERROR && table) {
        for (ULONG i = 0; i < table->NumEntries; ++i) {
            if (IsPhysicalEthernet(table->Table[i])) {
                state.kind = NetworkKind::Ethernet;
                break;
            }
        }
        FreeMibTable(table);
    }
    if (state.kind == NetworkKind::Ethernet ||
        state.kind == NetworkKind::Wifi ||
        state.kind == NetworkKind::WifiConnecting) {
        return state;
    }

    if (sawWifi) {
        state.kind =
            sawEnabledWifi ? NetworkKind::WifiDisconnected
                           : NetworkKind::WifiDisabled;
    }

    return state;
}

static std::optional<DISPLAYCONFIG_TOPOLOGY_ID> GetProjectTopology() {
    // Display paths can change between sizing and querying. Retry a bounded
    // number of times, on the status worker rather than the taskbar UI thread.
    for (int attempt = 0; attempt < 3; ++attempt) {
        UINT32 pathCount = 0, modeCount = 0;
        if (GetDisplayConfigBufferSizes(QDC_DATABASE_CURRENT, &pathCount,
                                        &modeCount) != ERROR_SUCCESS)
            return std::nullopt;
        std::vector<DISPLAYCONFIG_PATH_INFO> paths((std::max)(pathCount, 1u));
        std::vector<DISPLAYCONFIG_MODE_INFO> modes((std::max)(modeCount, 1u));
        DISPLAYCONFIG_TOPOLOGY_ID topology{};
        LONG result = QueryDisplayConfig(QDC_DATABASE_CURRENT, &pathCount,
            paths.data(), &modeCount, modes.data(), &topology);
        if (result == ERROR_INSUFFICIENT_BUFFER) continue;
        if (result == ERROR_SUCCESS) return topology;
        return std::nullopt;
    }
    return std::nullopt;
}

static bool ShouldShowProjectButton(bool enabled, bool hideWhenSingle, unsigned targets) {
    return enabled && (!hideWhenSingle || targets != 1);
}

static unsigned CountAvailableProjectTargets(
    DISPLAYCONFIG_PATH_INFO const* paths, UINT32 pathCount) {
    const DISPLAYCONFIG_PATH_TARGET_INFO* first = nullptr;
    for (UINT32 i = 0; i < pathCount; ++i) {
        auto const& target = paths[i].targetInfo;
        if (!target.targetAvailable || (target.statusFlags & DISPLAYCONFIG_TARGET_IS_HMD))
            continue;
        if (!first) first = &target;
        else if (first->id != target.id ||
                 first->adapterId.LowPart != target.adapterId.LowPart ||
                 first->adapterId.HighPart != target.adapterId.HighPart)
            return 2;
    }
    return first ? 1u : 0u;
}

static unsigned GetAvailableProjectTargets() {
    // More than one active desktop monitor is sufficient, but a single
    // desktop may have an inactive connected target or be in Duplicate.
    if (GetSystemMetrics(SM_CMONITORS) > 1) return 2;
    for (int attempt = 0; attempt < 3; ++attempt) {
        UINT32 pathCount = 0, modeCount = 0;
        if (GetDisplayConfigBufferSizes(QDC_ALL_PATHS, &pathCount, &modeCount) != ERROR_SUCCESS)
            return 0;
        std::vector<DISPLAYCONFIG_PATH_INFO> paths((std::max)(pathCount, 1u));
        std::vector<DISPLAYCONFIG_MODE_INFO> modes((std::max)(modeCount, 1u));
        LONG result = QueryDisplayConfig(QDC_ALL_PATHS, &pathCount,
            paths.data(), &modeCount, modes.data(), nullptr);
        if (result == ERROR_INSUFFICIENT_BUFFER) continue;
        if (result == ERROR_SUCCESS) return CountAvailableProjectTargets(paths.data(), pathCount);
        return 0;
    }
    return 0;
}

static std::wstring ProjectModeName(std::optional<DISPLAYCONFIG_TOPOLOGY_ID> topology) {
    if (!topology) return LocalizedText(L"Unknown display mode");
    switch (*topology) {
        case DISPLAYCONFIG_TOPOLOGY_INTERNAL: return LocalizedText(L"PC screen only");
        case DISPLAYCONFIG_TOPOLOGY_CLONE: return LocalizedText(L"Duplicate");
        case DISPLAYCONFIG_TOPOLOGY_EXTEND: return LocalizedText(L"Extend");
        case DISPLAYCONFIG_TOPOLOGY_EXTERNAL: return LocalizedText(L"Second screen only");
        default: return LocalizedText(L"Unknown display mode");
    }
}

static StatusSnapshot GetStatusSnapshot() {
    AcquireSRWLockShared(&g_statusSnapshotLock);
    StatusSnapshot snapshot = g_statusSnapshot;
    ReleaseSRWLockShared(&g_statusSnapshotLock);
    return snapshot;
}

static void RefreshStatusSnapshot(unsigned reasons) {
    RefreshTrayLocalization();
    // Preserve domains that didn't change, including their last good value if
    // an individual service query fails. Only the status thread publishes.
    StatusSnapshot snapshot = GetStatusSnapshot();
    if (!snapshot.ready) reasons |= RefreshAll;
    auto refresh = [&](unsigned domain, auto&& collect) {
        if (!(reasons & domain)) return;
        try { collect(); }
        catch (...) {
            Wh_Log(L"Status domain %u refresh failed: 0x%08X", domain, winrt::to_hresult());
        }
    };
    refresh(RefreshRadios, [&] { snapshot.bluetoothAvailable = IsBluetoothAvailable(); });
    refresh(RefreshNetwork, [&] { snapshot.network = GetNetworkState(); });
    refresh(RefreshAudio, [&] { snapshot.sound = GetSoundState(); });
    refresh(RefreshAudioDevices, [&] { snapshot.audioOutputs = GetActiveAudioOutputEndpoints(); });
    refresh(RefreshDisplay, [&] { snapshot.projectTopology = GetProjectTopology(); });
    refresh(RefreshProjectTargets, [&] {
        snapshot.projectTargets = 0;
        if (g_watchProjectTargets.load())
            snapshot.projectTargets = GetAvailableProjectTargets();
    });
    refresh(RefreshMedia, [&] { RefreshMediaTooltipInfoFromStatusWorker(); });
    snapshot.ready = true;
    AcquireSRWLockExclusive(&g_statusSnapshotLock);
    g_statusSnapshot = std::move(snapshot);
    ReleaseSRWLockExclusive(&g_statusSnapshotLock);

}

static BOOL CALLBACK FindTaskbarWndProc(HWND hwnd, LPARAM lp) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) {
        return TRUE;
    }

    WCHAR className[64]{};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
        _wcsicmp(className, L"Shell_TrayWnd") == 0) {
        *reinterpret_cast<HWND*>(lp) = hwnd;
        return FALSE;
    }

    return TRUE;
}

static HWND FindCurrentProcessTaskbarWnd() {
    HWND hwnd = nullptr;
    EnumWindows(FindTaskbarWndProc, reinterpret_cast<LPARAM>(&hwnd));
    return hwnd;
}

enum class TaskbarKind { Unknown, Legacy, Xaml };

static TaskbarKind DetectTaskbarKind(HWND taskbarWnd) {
    if (!taskbarWnd) return TaskbarKind::Unknown;

    TaskbarKind kind = TaskbarKind::Unknown;
    EnumChildWindows(
        taskbarWnd,
        [](HWND hwnd, LPARAM param) -> BOOL {
            auto& kind = *reinterpret_cast<TaskbarKind*>(param);
            wchar_t className[64]{};
            if (!GetClassNameW(hwnd, className, ARRAYSIZE(className)))
                return TRUE;
            if (_wcsicmp(className, L"SysPager") == 0) {
                kind = TaskbarKind::Legacy;
                return FALSE;
            }
            if (_wcsicmp(className,
                         L"Windows.UI.Composition.DesktopWindowContentBridge") == 0)
                kind = TaskbarKind::Xaml;
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&kind));
    return kind;
}

static wux::XamlRoot GetTaskbarXamlRoot(HWND taskbarWnd) {
    if (DetectTaskbarKind(taskbarWnd) != TaskbarKind::Xaml ||
        !CTaskBand_ITaskListWndSite_vftable ||
        !CTaskBand_GetTaskbarHost_Original || !TaskbarHost_FrameHeight_Original) {
        return nullptr;
    }

    HWND taskSwWnd = reinterpret_cast<HWND>(
        GetPropW(taskbarWnd, L"TaskbandHWND"));
    if (!taskSwWnd) {
        Wh_Log(L"GetTaskbarXamlRoot: TaskbandHWND not found.");
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(taskSwWnd, 0));
    if (!taskBand) {
        Wh_Log(L"GetTaskbarXamlRoot: taskBand pointer not found.");
        return nullptr;
    }

    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *reinterpret_cast<void**>(taskBandForTaskListWndSite) !=
                    CTaskBand_ITaskListWndSite_vftable;
         ++i) {
        if (i == 20) {
            Wh_Log(L"GetTaskbarXamlRoot: ITaskListWndSite vftable not found.");
            return nullptr;
        }
        taskBandForTaskListWndSite =
            reinterpret_cast<void**>(taskBandForTaskListWndSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);
    if (!taskbarHostSharedPtr[0]) {
        Wh_Log(L"GetTaskbarXamlRoot: TaskbarHost shared_ptr is empty.");
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original)
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0;
    bool offsetResolved = false;
#if defined(_M_X64) || defined(__x86_64__)
    const BYTE* b = reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
        b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        taskbarElementIUnknownOffset = b[7];
        offsetResolved = true;
    }
#elif defined(_M_ARM64) || defined(__aarch64__)
    const DWORD* p = reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
        p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
        taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        offsetResolved = true;
    }
#endif
    if (!offsetResolved) {
        Wh_Log(L"GetTaskbarXamlRoot: unsupported FrameHeight pattern.");
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original)
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
        return nullptr;
    }

    auto* taskbarElementIUnknown =
        *reinterpret_cast<IUnknown**>(
            reinterpret_cast<BYTE*>(taskbarHostSharedPtr[0]) +
            taskbarElementIUnknownOffset);

    wux::FrameworkElement taskbarElement{nullptr};
    if (taskbarElementIUnknown) {
        taskbarElementIUnknown->QueryInterface(
            winrt::guid_of<wux::FrameworkElement>(),
            winrt::put_abi(taskbarElement));
    }

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original) {
        Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
    }

    return result;
}

static bool ClassNameMatches(wf::IInspectable const& object, PCWSTR expected) {
    if (!object || !expected) {
        return false;
    }

    std::wstring className = winrt::get_class_name(object).c_str();
    return _wcsicmp(className.c_str(), expected) == 0;
}

static wux::FrameworkElement FindChildByName(wux::DependencyObject const& root,
                                             PCWSTR name) {
    if (!root || !name) {
        return nullptr;
    }

    std::vector<wux::DependencyObject> stack;
    stack.push_back(root);

    while (!stack.empty()) {
        auto current = stack.back();
        stack.pop_back();

        if (auto element = current.try_as<wux::FrameworkElement>()) {
            if (_wcsicmp(element.Name().c_str(), name) == 0) {
                return element;
            }
        }

        int childCount = wuxm::VisualTreeHelper::GetChildrenCount(current);
        for (int i = childCount - 1; i >= 0; --i) {
            auto child = wuxm::VisualTreeHelper::GetChild(current, i);
            if (child) {
                stack.push_back(child);
            }
        }
    }

    return nullptr;
}

static bool IsInjectedElement(wux::FrameworkElement const& element);

static double ReadVisibleNativeTrayGlyphSize() {
    try {
        // The usual injection path already retains SystemTrayFrameGrid.
        // Avoid visiting every task button to find it again on each refresh.
        auto tray = g_trayPanel.try_as<wux::FrameworkElement>();
        if (!tray) {
            if (!g_originalGroupedButton || !g_originalGroupedButton.XamlRoot()) return 0;
            auto root = g_originalGroupedButton.XamlRoot().Content();
            tray = FindChildByName(root, L"SystemTrayFrameGrid");
        }
        if (!tray) return 0;
        std::vector<wux::DependencyObject> stack{tray};
        while (!stack.empty()) {
            auto object = stack.back();
            stack.pop_back();
            auto element = object.try_as<wux::FrameworkElement>();
            if (element && (IsInjectedElement(element) || element == g_originalGroupedButton ||
                            element.Visibility() != wux::Visibility::Visible)) continue;
            double size = 0;
            if (auto text = object.try_as<wuc::TextBlock>()) {
                auto glyph = text.Text();
                if (glyph.size() == 1 && glyph[0] >= 0xE000 && glyph[0] <= 0xF8FF)
                    size = text.FontSize();
            } else if (auto icon = object.try_as<wuc::FontIcon>()) {
                if (!icon.Glyph().empty()) size = icon.FontSize();
            }
            if (element && size > 0 && element.ActualWidth() > 0 && element.ActualHeight() > 0) {
                // Compact templates can scale a 16-DIP text element rather
                // than change its FontSize. Measure its rendered scale too.
                auto transform = element.TransformToVisual(tray);
                auto origin = transform.TransformPoint({0, 0});
                auto unit = transform.TransformPoint({1, 0});
                const double scale = std::hypot(unit.X - origin.X, unit.Y - origin.Y);
                const double rendered = size * scale;
                if (std::isfinite(rendered) && rendered >= 8 && rendered <= 24)
                    return rendered < 14 ? 12 : 16;
            }
            for (int i = wuxm::VisualTreeHelper::GetChildrenCount(object) - 1; i >= 0; --i)
                stack.push_back(wuxm::VisualTreeHelper::GetChild(object, i));
        }
    } catch (...) {}
    return 0;
}

static double g_liveNativeTrayGlyphSize = 0;

static double TrayGlyphSize(bool battery = false) {
    auto const& mode = g_settings.trayIconSizeMode;
    if (mode == L"small" || (battery && mode == L"small_battery")) return 12;
    if (mode == L"default" || mode == L"small_battery") return 16;
    if (g_liveNativeTrayGlyphSize > 0) return g_liveNativeTrayGlyphSize;
    // Read the native rendered glyph, rather than estimating compact mode
    // from taskbar height (which is unreliable on vertical/custom taskbars).
    try {
        if (auto native = NativeTrayUnderlay()) {
            double size = 0;
            if (auto text = native.try_as<wuc::TextBlock>()) size = text.FontSize();
            else if (auto icon = native.try_as<wuc::FontIcon>()) size = icon.FontSize();
            else if (auto text = FindChildByName(native, L"InnerTextBlock")
                                     .try_as<wuc::TextBlock>()) size = text.FontSize();
            else if (auto control = native.try_as<wuc::Control>()) size = control.FontSize();
            if (std::isfinite(size) && size >= 8 && size <= 64) return size;
        }
    } catch (...) {}
    return 16;
}

static bool UseSmallBatteryGlyph() {
    return TrayGlyphSize(true) < 16;
}

static void DumpXamlTree(wux::DependencyObject const& root,
                         int depth = 0,
                         int maxDepth = 6) {
    if (!root || depth > maxDepth) {
        return;
    }

    std::wstring indent(depth * 2, L' ');
    auto element = root.try_as<wux::FrameworkElement>();
    Wh_Log(L"%s%s#%s", indent.c_str(),
           winrt::get_class_name(root).c_str(),
           element ? element.Name().c_str() : L"");

    int childCount = 0;
    try {
        childCount = wuxm::VisualTreeHelper::GetChildrenCount(root);
    } catch (...) {
        Wh_Log(L"%s  <children unavailable: 0x%08X>", indent.c_str(),
               winrt::to_hresult());
        return;
    }

    for (int i = 0; i < childCount; ++i) {
        DumpXamlTree(wuxm::VisualTreeHelper::GetChild(root, i), depth + 1,
                     maxDepth);
    }
}

// The normal tray owns its layout-mode padding, template and styles. Observe
// the result instead of imposing horizontal-taskbar highlight heights.
static winrt::weak_ref<wux::FrameworkElement> g_nativeTrayMetricReference;

static void ApplyHoverBackgroundMetrics(wux::FrameworkElement const& button) {
    if (!button || g_unloading) return;
    try {
        auto reference = g_nativeTrayMetricReference.get();
        if (!reference || !reference.XamlRoot() ||
            reference.XamlRoot() != button.XamlRoot()) return;
        auto nativeBackground = FindChildByName(reference, L"BackgroundBorder")
                                    .try_as<wux::FrameworkElement>();
        auto background = FindChildByName(button, L"BackgroundBorder")
                              .try_as<wux::FrameworkElement>();
        if (!nativeBackground || !background) return;
        const double referenceWidth = reference.ActualWidth();
        const double referenceHeight = reference.ActualHeight();
        const double nativeWidth = nativeBackground.ActualWidth();
        const double nativeHeight = nativeBackground.ActualHeight();
        if (referenceWidth <= 0 || referenceHeight <= 0 ||
            nativeWidth <= 0 || nativeHeight <= 0 ||
            button.ActualWidth() <= 0 || button.ActualHeight() <= 0) return;
        auto nativeOrigin = nativeBackground.TransformToVisual(reference)
                                .TransformPoint({0, 0});
        double left = nativeOrigin.X;
        double top = nativeOrigin.Y;
        double right = referenceWidth - left - nativeWidth;
        double bottom = referenceHeight - top - nativeHeight;
        // A hidden/unarranged or animated reference is not a reliable metric.
        if (left < -0.5 || top < -0.5 || right < -0.5 || bottom < -0.5) return;

        if (button == g_batteryButton && g_settings.batteryMatchOtherButtonSize && g_batteryContent &&
            g_batteryContent.Orientation() == wuc::Orientation::Horizontal &&
            g_batteryPercentageText &&
            g_batteryPercentageText.Visibility() != wux::Visibility::Visible) {
            const double scale = button.XamlRoot().RasterizationScale();
            if (scale > 0) right -= 1.0 / scale;
        }

        if ((button == g_batteryButton && g_batteryPercentageText &&
             g_batteryPercentageText.Visibility() == wux::Visibility::Visible) ||
            (button == g_soundButton && g_settings.showVolumePercentage && g_soundContent)) {
            const auto percentageContent = button == g_soundButton ? g_soundContent : g_batteryContent;
            const bool vertical = percentageContent &&
                percentageContent.Orientation() == wuc::Orientation::Vertical;
            // Battery is wider/taller than a normal tray item. Preserve the
            // native highlight's exact cross-axis size, rather than letting
            // a difference in outer battery size stretch or shrink it.
            if (vertical) {
                left += (button.ActualWidth() - referenceWidth) / 2;
                right = button.ActualWidth() - left - nativeWidth;
            } else {
                top += (button.ActualHeight() - referenceHeight) / 2;
                bottom = button.ActualHeight() - top - nativeHeight;
            }
            // Match physical pixel edges at fractional monitor scaling. Snap
            // the border rectangle, not four independent margin lengths.
            auto root = button.XamlRoot().Content();
            const auto origin = button.TransformToVisual(root).TransformPoint({0, 0});
            const double scale = button.XamlRoot().RasterizationScale();
            if (scale > 0) {
                auto snap = [scale](double value) { return std::round(value * scale) / scale; };
                right = button.ActualWidth() - (snap(origin.X + button.ActualWidth() - right) - origin.X);
                bottom = button.ActualHeight() - (snap(origin.Y + button.ActualHeight() - bottom) - origin.Y);
                left = snap(origin.X + left) - origin.X;
                top = snap(origin.Y + top) - origin.Y;
            }
        }

        auto parent = wuxm::VisualTreeHelper::GetParent(background)
                          .try_as<wux::FrameworkElement>();
        if (!parent || parent.ActualWidth() <= 0 || parent.ActualHeight() <= 0) return;
        const auto parentOrigin = parent.TransformToVisual(button).TransformPoint({0, 0});
        const wux::Thickness inset{
            left - parentOrigin.X,
            top - parentOrigin.Y,
            right - (button.ActualWidth() - parentOrigin.X - parent.ActualWidth()),
            bottom - (button.ActualHeight() - parentOrigin.Y - parent.ActualHeight())};

        // Stretch inside the existing template. Its border, visual states and
        // styling remain in charge of painting. Width can grow for battery %.
        auto clearIfLocal = [&](wux::DependencyProperty const& property) {
            if (background.ReadLocalValue(property) != wux::DependencyProperty::UnsetValue())
                background.ClearValue(property);
        };
        clearIfLocal(wux::FrameworkElement::WidthProperty());
        clearIfLocal(wux::FrameworkElement::MinWidthProperty());
        clearIfLocal(wux::FrameworkElement::MaxWidthProperty());
        clearIfLocal(wux::FrameworkElement::HeightProperty());
        clearIfLocal(wux::FrameworkElement::MinHeightProperty());
        clearIfLocal(wux::FrameworkElement::MaxHeightProperty());
        if (background.HorizontalAlignment() != wux::HorizontalAlignment::Stretch)
            background.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        if (background.VerticalAlignment() != wux::VerticalAlignment::Stretch)
            background.VerticalAlignment(wux::VerticalAlignment::Stretch);
        const auto previous = background.Margin();
        if (previous.Left != inset.Left || previous.Top != inset.Top ||
            previous.Right != inset.Right || previous.Bottom != inset.Bottom) {
            background.Margin(inset);
            Wh_Log(L"Native tray highlight insets %.1f,%.1f,%.1f,%.1f -> %s.",
                   left, top, right, bottom, button.Name().c_str());
        }
    } catch (...) {
        Wh_Log(L"Native tray highlight layout unavailable: 0x%08X", winrt::to_hresult());
    }
}

static wux::FrameworkElement FindAncestorFrameworkElement(
    wux::DependencyObject const& start) {
    auto current = start;
    while (current) {
        current = wuxm::VisualTreeHelper::GetParent(current);
        if (auto element = current.try_as<wux::FrameworkElement>()) {
            return element;
        }
    }

    return nullptr;
}

static wux::FrameworkElement FindControlCenterButton(
    wux::DependencyObject const& root) {
    if (!root) {
        return nullptr;
    }

    std::vector<wux::DependencyObject> stack;
    stack.push_back(root);

    while (!stack.empty()) {
        auto current = stack.back();
        stack.pop_back();

        if (auto element = current.try_as<wux::FrameworkElement>()) {
            if (_wcsicmp(element.Name().c_str(), L"ControlCenterButton") == 0 &&
                ClassNameMatches(element, L"SystemTray.OmniButton")) {
                return element;
            }
        }

        int childCount = wuxm::VisualTreeHelper::GetChildrenCount(current);
        for (int i = childCount - 1; i >= 0; --i) {
            auto child = wuxm::VisualTreeHelper::GetChild(current, i);
            if (child) {
                stack.push_back(child);
            }
        }
    }

    return nullptr;
}


static bool IsInjectedElement(wux::FrameworkElement const& element) {
    if (!element) {
        return false;
    }

    const auto name = element.Name();
    return std::wstring_view(name).starts_with(L"SeparateQuickSettingsXaml");
}

static bool GetTaskbarGeometry(RECT* taskbarRect, RECT* hostRect,
                               bool* horizontal, bool* nearFirstEdge) {
    HWND taskbar = g_taskbarWnd ? g_taskbarWnd
                                : FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!taskbar || !GetWindowRect(taskbar, taskbarRect) ||
        !GetWindowRect(taskbar, hostRect)) {
        return false;
    }

    HMONITOR monitor = MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo)) {
        return false;
    }

    const int width = taskbarRect->right - taskbarRect->left;
    const int height = taskbarRect->bottom - taskbarRect->top;
    *horizontal = width >= height;
    if (*horizontal) {
        *nearFirstEdge = abs(taskbarRect->top - monitorInfo.rcMonitor.top) <=
                         abs(monitorInfo.rcMonitor.bottom - taskbarRect->bottom);
    } else {
        *nearFirstEdge = abs(taskbarRect->left - monitorInfo.rcMonitor.left) <=
                         abs(monitorInfo.rcMonitor.right - taskbarRect->right);
    }
    return true;
}

static bool IsTrayLayoutHorizontal() {
    RECT bar{}, host{};
    bool horizontal = true, first = true;
    GetTaskbarGeometry(&bar, &host, &horizontal, &first);
    // A vertical-taskbar mod may transform the XAML tray without immediately
    // changing the hosting HWND's rectangle. Use the arranged tray on screen.
    if (g_trayPanel && g_trayPanel.ActualWidth() > 0 && g_trayPanel.ActualHeight() > 0) {
        auto bounds = g_trayPanel.TransformToVisual(nullptr).TransformBounds(
            {0, 0, static_cast<float>(g_trayPanel.ActualWidth()),
             static_cast<float>(g_trayPanel.ActualHeight())});
        if (bounds.Height > bounds.Width * 1.5f) return false;
        if (bounds.Width > bounds.Height * 1.5f) return true;
    }
    return horizontal;
}

static bool UseSmallTraySpacing() {
    return g_settings.trayIconSizeMode == L"small" ||
        (g_settings.trayIconSizeMode == L"dynamic" && TrayGlyphSize() < 16);
}

static double TrayButtonWidth() {
    // Along the tray's stacking axis, a compact glyph gets 12 DIP between
    // it and the next glyph. Keep native dimensions on the cross axis.
    return UseSmallTraySpacing() && IsTrayLayoutHorizontal()
        ? TrayGlyphSize() + 12 : g_trayButtonWidth;
}

static double BatteryIconOnlyWidth(bool horizontal) {
    if (!horizontal || g_settings.batteryMatchOtherButtonSize)
        return TrayButtonWidth();
    // MobBattery glyphs occupy one em. Use the same 8 DIP inset on both
    // sides, with no allowance for the hidden percentage or its gap.
    if (g_settings.classicBatteryIcon) return TrayGlyphSize(true) + 2 * 8.0;
    return UseSmallBatteryGlyph() ? 31.0 : 36.0;
}

static double TrayButtonHeight() {
    return UseSmallTraySpacing() && !IsTrayLayoutHorizontal()
        ? TrayGlyphSize() + 12 : g_trayButtonHeight;
}

static constexpr bool BatteryPercentageVisible(std::wstring_view mode, bool windowsEnabled) noexcept {
    if (mode == L"always") return true;
    if (mode == L"never") return false;
    return windowsEnabled;
}

static constexpr bool ShowBatteryPercentageContextItem(std::wstring_view mode) noexcept {
    return mode == L"context_menu";
}

static_assert(!ShowBatteryPercentageContextItem(L"follow"));
static_assert(!ShowBatteryPercentageContextItem(L"always"));
static_assert(!ShowBatteryPercentageContextItem(L"never"));
static_assert(ShowBatteryPercentageContextItem(L"context_menu"));
static_assert(!ShowBatteryPercentageContextItem(L""));
static_assert(BatteryPercentageVisible(L"always", false));
static_assert(!BatteryPercentageVisible(L"never", true));
static_assert(BatteryPercentageVisible(L"follow", true) && !BatteryPercentageVisible(L"follow", false));
static_assert(BatteryPercentageVisible(L"context_menu", true) && !BatteryPercentageVisible(L"context_menu", false));

static bool ShouldShowBatteryPercentage() {
    return BatteryPercentageVisible(g_settings.batteryShowPercentage, g_batteryPercentageEnabled.load() == 1);
}

// Resolve Windows' own placement helper without detouring it. The optional
// fallback uses the same local exclusion rectangle and themed spacing.
using NativeTooltipPlacement_t = void(__cdecl*)(
    wuc::ToolTip const&, int, wf::Size, wf::Size, bool, bool);
static std::atomic<NativeTooltipPlacement_t> g_nativeTooltipPlacement{nullptr};
static std::atomic<bool> g_nativeTooltipResolutionAttempted{false};

static void ResolveNativeTooltipPlacement(HMODULE module) {
    if (!module) return;
    if (g_nativeTooltipResolutionAttempted.exchange(true)) return;
    NativeTooltipPlacement_t resolved = nullptr;
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {{
            LR"(void __cdecl TaskbarLocationHelpers::ApplyTaskbarTooltipPlacement(struct winrt::Windows::UI::Xaml::Controls::ToolTip const &,enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size,bool,bool))"
        }, &resolved, nullptr, true},
    };
    WindhawkUtils::HookSymbols(module, taskbarViewHooks, ARRAYSIZE(taskbarViewHooks));
    g_nativeTooltipPlacement.store(resolved);
    Wh_Log(L"Native taskbar tooltip placement helper: %p.", resolved);
}

static void ApplyNativeTrayToolTipPlacement(
    wuc::ToolTip const& tip, wux::FrameworkElement const& targetButton) {
    if (!tip || !targetButton) return;
    RECT taskbarRect{}, hostRect{};
    bool horizontal = true, nearFirstEdge = true;
    if (!GetTaskbarGeometry(&taskbarRect, &hostRect, &horizontal, &nearFirstEdge)) return;

    // Native TaskbarLocation order: Left, Top, Right, Bottom.
    const int location = horizontal ? (nearFirstEdge ? 1 : 3)
                                    : (nearFirstEdge ? 0 : 2);
    const auto placement = horizontal
        ? (nearFirstEdge ? wucp::PlacementMode::Bottom : wucp::PlacementMode::Top)
        : (nearFirstEdge ? wucp::PlacementMode::Right : wucp::PlacementMode::Left);
    const wf::Size actual{
        static_cast<float>(targetButton.ActualWidth()),
        static_cast<float>(targetButton.ActualHeight())};
    if (actual.Width <= 0 || actual.Height <= 0) return;
    wf::Size desired{
        static_cast<float>(targetButton.Width()),
        static_cast<float>(targetButton.Height())};

    wuc::ToolTipService::SetPlacementTarget(targetButton, targetButton);
    wuc::ToolTipService::SetPlacement(targetButton, placement);
    tip.PlacementTarget(targetButton);
    tip.Placement(placement);
    tip.HorizontalOffset(0);
    tip.VerticalOffset(0);

    // Match the native helper's exclusion rectangle. Horizontal taskbars use
    // a square based on the owning row's height; vertical taskbars use the
    // desired width (or actual width when auto-sized) and actual height.
    tip.PlacementRect(winrt::box_value(wf::Rect{
        0, 0,
        horizontal ? actual.Height
                   : (std::isfinite(desired.Width) ? desired.Width : actual.Width),
        actual.Height}).as<wf::IReference<wf::Rect>>());

    auto excludeVerticalTray = [&] {
        if (horizontal || !g_trayPanel ||
            g_trayPanel.XamlRoot() != targetButton.XamlRoot()) return;
        const double width = g_trayPanel.ActualWidth();
        if (!std::isfinite(width) || width <= 0) return;
        // A wide vertical tray can contain several icon columns. Its entire
        // width, rather than just this icon's column, must remain unobscured.
        // Express the tray bounds in the tooltip owner's local coordinates;
        // keep the owner's Y so the tooltip still tracks the hovered row.
        const auto origin = g_trayPanel.TransformToVisual(targetButton)
                                .TransformPoint({0, 0});
        tip.PlacementRect(winrt::box_value(wf::Rect{
            origin.X, 0, static_cast<float>(width), actual.Height})
                .as<wf::IReference<wf::Rect>>());
    };

    if (auto placementHelper = g_nativeTooltipPlacement.load()) {
        try {
            // The optional flags select special button layouts. These tray
            // buttons use the ordinary, non-expanded layout.
            placementHelper(tip, location, desired, actual, false, false);
            excludeVerticalTray();
            return;
        } catch (...) {
            Wh_Log(L"Native tooltip placement failed: 0x%08X; using themed fallback.",
                   winrt::to_hresult());
        }
    }
    try {
        auto resource = wux::Application::Current().Resources()
            .TryLookup(winrt::box_value(L"ToolTipMargin"));
        if (resource) {
            const double margin = winrt::unbox_value<double>(resource);
            if (std::isfinite(margin)) {
                // Windows' orientation helper supplies a positive resource
                // offset in the active axis for both opposing edges.
                if (horizontal) tip.VerticalOffset(margin);
                else tip.HorizontalOffset(margin);
            }
        }
    } catch (...) {
        // Keep the button-local placement and XAML's own spacing when this
        // Windows build has no compatible taskbar margin resource.
    }
    excludeVerticalTray();
}

static void SetTrayToolTip(wux::FrameworkElement const& targetButton,
                           std::wstring const& tooltip) {
    if (!targetButton || tooltip.empty()) {
        return;
    }

    try {
        // Keep the stock tooltip. Shell rejects a standalone XAML Popup in
        // explorer.exe (0x8000FFFF), so this is the supported host surface.
        wuc::ToolTip tip;
        tip.Content(winrt::box_value(tooltip));
        ApplyNativeTrayToolTipPlacement(tip, targetButton);
        {
        auto eventSource = tip;
        auto eventToken = eventSource.Opened([weakTarget = winrt::make_weak(targetButton)](wf::IInspectable const& sender,
                                 wux::RoutedEventArgs const&) {
        if (g_unloading) return;
            if (auto openedTip = sender.try_as<wuc::ToolTip>()) {
                if (auto target = weakTarget.get()) {
                    ApplyNativeTrayToolTipPlacement(openedTip, target);
                    if (target == g_bluetoothButton) RequestBluetoothTooltipRefresh();
                }
            }
        });
        g_uiEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Opened(eventToken);
        });
    }
        wuc::ToolTipService::SetToolTip(targetButton, tip);
        wuxa::AutomationProperties::SetName(targetButton, tooltip);
    } catch (...) {
        Wh_Log(L"SetTrayToolTip failed for %s#%s: 0x%08X",
               winrt::get_class_name(targetButton).c_str(),
               targetButton.Name().c_str(), winrt::to_hresult());
    }
}

static void SetCachedTrayToolTip(wux::FrameworkElement const& targetButton,
                                 std::wstring& cache,
                                 std::wstring const& tooltip) {
    if (!targetButton || tooltip.empty()) {
        return;
    }

    try {
        if (cache == tooltip) {
            return;
        }
        cache = tooltip;
        auto existing = wuc::ToolTipService::GetToolTip(targetButton)
                            .try_as<wuc::ToolTip>();
        if (existing) {
            // Replacing the ToolTip object closes it. Updating its live
            // content preserves the open tooltip while the sound wheel moves
            // the volume, exactly like the native tray sound control.
            existing.Content(winrt::box_value(tooltip));
        } else {
            SetTrayToolTip(targetButton, tooltip);
        }
        wuxa::AutomationProperties::SetName(targetButton, tooltip);
        Wh_Log(L"Updated tray tooltip for %s#%s: [%s]",
               winrt::get_class_name(targetButton).c_str(),
               targetButton.Name().c_str(), tooltip.c_str());
    } catch (...) {
        Wh_Log(L"Updating fixed tooltip failed for %s#%s: 0x%08X",
               winrt::get_class_name(targetButton).c_str(),
               targetButton.Name().c_str(), winrt::to_hresult());
    }
}

static void RemoveInjectedControls(wuc::Panel const& parent) {
    g_batteryFlyoutHotkeyAvailable=false;
    StopTrayReorder();
    ClearTrayCheckedStates();
    if (!parent) {
        return;
    }

    RevokeEvents(g_uiEventRevokers);

    g_underlaySourceRoot = {};

    g_underlaySource = {};

    g_underlayObservedText = {};
    RevokeEvents(g_nativeNetworkEventRevokers);
    g_nativeNetworkSourceDirty = true;
    g_nativeNetworkViewModel = nullptr;
    g_nativeSoundViewModel = nullptr;
    g_nativeBatteryElement = {};
    g_nativeBatteryViewModel = nullptr;
    // FontFamily is an immutable resource reference, not a visual. Retain it
    // across tray rebuilds: the hidden native template may not be realized
    // again soon enough to rediscover its packaged font before first paint.
    g_nextNativeBatteryFontSearch = 0;
    g_usingNativeBatteryGlyphs = false;
    g_nextNativeBatterySearch = 0;
    g_trayMetadataProvider = nullptr;
    g_usingNativeNetworkGlyphs = false;
    g_usingNativeSoundGlyphs = false;
    g_nextNativeSoundSearch = 0;
    try { if (g_activeTrayContextFlyout) g_activeTrayContextFlyout.Hide(); } catch (...) {}
    g_activeTrayContextFlyout = nullptr;
    auto children = parent.Children();
    for (uint32_t i = children.Size(); i > 0; --i) {
        uint32_t index = i - 1;
        auto element = children.GetAt(index).try_as<wux::FrameworkElement>();
        if (IsInjectedElement(element)) {
            children.RemoveAt(index);
        }
    }
    RestoreGridTrayMutation();

    g_bluetoothButton = nullptr;
    g_networkButton = nullptr;
    g_soundButton = nullptr;
    g_batteryButton = nullptr;
    g_batteryIcon = {};
    g_batteryLeafIcon = nullptr;
    g_batteryPercentageText = nullptr;
    g_batteryContent = nullptr;
    g_batteryTooltipCache.clear();
    g_compactGroupedButton = nullptr;
    g_bluetoothIcon = {};
    g_networkIcon = {};
    g_soundIcon = {};
    g_soundContent = nullptr;
    g_soundPercentageText = nullptr;
    g_compactGroupedIcon = {};
    for (auto& button : g_extraButtons) button = nullptr;
    for (auto& icon : g_extraIcons) icon = {};
    g_bluetoothTooltipCache.clear();
    g_networkTooltipCache.clear();
    g_soundTooltipCache.clear();
    g_projectTooltipCache.clear();
    g_controlCenterTooltipCache.clear();
    g_castTooltipCache.clear();
}

struct GridTrayMutation {
    winrt::weak_ref<wuc::Grid> grid;
    std::vector<wuc::ColumnDefinition> columns;
    std::vector<std::pair<winrt::weak_ref<wux::FrameworkElement>, int>> shiftedChildren;
};
[[clang::no_destroy]] static std::optional<GridTrayMutation> g_gridTrayMutation;

static void RestoreGridTrayMutation() {
    if (!g_gridTrayMutation) return;
    try {
        if (auto grid = g_gridTrayMutation->grid.get()) {
            for (auto const& [childRef, column] : g_gridTrayMutation->shiftedChildren) {
                if (auto child = childRef.get()) wuc::Grid::SetColumn(child, column);
            }
            auto columns = grid.ColumnDefinitions();
            for (auto const& inserted : g_gridTrayMutation->columns) {
                for (uint32_t i = 0; i < columns.Size(); ++i) {
                    if (columns.GetAt(i) == inserted) { columns.RemoveAt(i); break; }
                }
            }
        }
    } catch (...) {}
    // Release strong references even if the tree is gone or restoration fails.
    g_gridTrayMutation.reset();
}

static void RestoreOriginalGroupedButton() {
    if (g_originalGroupedButton) {
        try { g_originalGroupedButton.Visibility(g_originalGroupedVisibility); } catch (...) {}
        try { g_originalGroupedButton.Width(g_originalGroupedWidth); } catch (...) {}
        try { g_originalGroupedButton.MinWidth(g_originalGroupedMinWidth); } catch (...) {}
        try { g_originalGroupedButton.MaxWidth(g_originalGroupedMaxWidth); } catch (...) {}
    }
}

static void CaptureOriginalGroupedButton(wux::FrameworkElement const& button) {
    if (!button) {
        return;
    }

    if (!g_originalGroupedButton || g_originalGroupedButton != button) {
        g_originalGroupedButton = button;
        g_originalGroupedVisibility = button.Visibility();
        g_originalGroupedWidth = button.Width();
        g_originalGroupedMinWidth = button.MinWidth();
        g_originalGroupedMaxWidth = button.MaxWidth();

        if (auto control = button.try_as<wuc::Control>()) {
            g_nativeGroupedButtonStyle = control.Style();
            Wh_Log(L"Captured grouped button class=%s style=%p.",
                   winrt::get_class_name(button).c_str(),
                   winrt::get_abi(g_nativeGroupedButtonStyle));
        } else {
            Wh_Log(L"Grouped button is not projected as Windows.UI.Xaml.Controls.Control: %s.",
                   winrt::get_class_name(button).c_str());
        }
    }

}

static void HideOriginalGroupedButton(wux::FrameworkElement const& button) {
    if (!button) return;
    CaptureOriginalGroupedButton(button);
    if (button.Visibility() != wux::Visibility::Collapsed) button.Visibility(wux::Visibility::Collapsed);
    if (button.Width() != 0) button.Width(0);
    if (button.MinWidth() != 0) button.MinWidth(0);
    if (button.MaxWidth() != 0) button.MaxWidth(0);
}

static bool IsUsableTrayButtonDimension(double value) {
    // The normal 48-pixel taskbar reports 32x48 XAML units on this build;
    // the compact taskbar reports smaller values.  Both are valid tray
    // hit-target sizes, so do not reject the default height as a fallback.
    return !std::isnan(value) && value >= 18 && value <= 64;
}

static bool TryCaptureTrayButtonMetricsFromElement(
    wux::FrameworkElement const& reference) {
    if (!reference || IsInjectedElement(reference)) {
        return false;
    }

    double width = reference.ActualWidth();
    double height = reference.ActualHeight();
    bool usedDeclaredSize = false;
    if (!IsUsableTrayButtonDimension(width) ||
        !IsUsableTrayButtonDimension(height)) {
        // During taskbar/XAML rebuilds the icon can exist in the visual tree
        // before its first measure pass.  Its declared Width/Height is still
        // the correct live taskbar metric and becomes available earlier.
        width = reference.Width();
        height = reference.Height();
        usedDeclaredSize = true;
    }
    if (!IsUsableTrayButtonDimension(width) ||
        !IsUsableTrayButtonDimension(height)) {
        return false;
    }

    g_trayButtonWidth = width;
    g_trayButtonHeight = height;
    g_nativeTrayMetricReference = winrt::make_weak(reference);
    Wh_Log(L"Captured single tray button metrics from %s#%s: %.1fx%.1f%s.",
           winrt::get_class_name(reference).c_str(), reference.Name().c_str(),
           g_trayButtonWidth, g_trayButtonHeight,
           usedDeclaredSize ? L" (declared)" : L"");
    return true;
}

// The direct children of SystemTrayFrameGrid are layout stacks.  Their
// dimensions describe the stack, not the individual tray hit target.  Walk
// the visual subtree and prefer the real NotifyIconView used by Windows for
// ordinary tray icons.  This keeps our OmniButtons on the same live size when
// the taskbar switches between its normal and small metrics.
static bool TryCaptureNativeNotifyIconMetrics(
    wux::DependencyObject const& root) {
    if (!root) {
        return false;
    }

    std::vector<wux::DependencyObject> stack;
    stack.push_back(root);
    while (!stack.empty()) {
        auto current = stack.back();
        stack.pop_back();

        auto element = current.try_as<wux::FrameworkElement>();
        if (element && !IsInjectedElement(element)) {
            const auto className = winrt::get_class_name(current);
            const auto name = element.Name();
            const bool isNotifyIcon =
                _wcsicmp(className.c_str(), L"SystemTray.NotifyIconView") == 0 ||
                _wcsicmp(name.c_str(), L"NotifyItemIcon") == 0;
            if (isNotifyIcon && g_notifyMetricDiagnosticCount < 8) {
                Wh_Log(L"NotifyIcon candidate %s#%s actual=%.1fx%.1f declared=%.1fx%.1f.",
                       className.c_str(), name.c_str(), element.ActualWidth(),
                       element.ActualHeight(), element.Width(), element.Height());
                ++g_notifyMetricDiagnosticCount;
            }
            if (isNotifyIcon && TryCaptureTrayButtonMetricsFromElement(element)) {
                if (auto control = element.try_as<wuc::Control>()) {
                    try {
                        auto style = control.Style();
                        if (style) {
                            g_nativeNotifyIconStyle = style;
                            Wh_Log(L"Captured live NotifyIconView style from %s#%s.",
                                   className.c_str(), name.c_str());
                        }
                    } catch (...) {
                        Wh_Log(L"Reading NotifyIconView style failed: 0x%08X",
                               winrt::to_hresult());
                    }
                }
                Wh_Log(L"Using individual native tray icon metrics from %s#%s.",
                       className.c_str(), name.c_str());
                return true;
            }
        }

        const int count = wuxm::VisualTreeHelper::GetChildrenCount(current);
        for (int i = count - 1; i >= 0; --i) {
            auto child = wuxm::VisualTreeHelper::GetChild(current, i);
            if (child) {
                stack.push_back(child);
            }
        }
    }

    return false;
}

static void ApplyTrayButtonMetrics(wux::FrameworkElement const& element);

static void CaptureTrayButtonMetricsFromPanel(
    wuc::Panel const& parentPanel,
    wux::FrameworkElement const& controlCenterButton) {
    if (!parentPanel) {
        return;
    }

    auto children = parentPanel.Children();
    uint32_t controlCenterIndex = children.Size();
    if (controlCenterButton) {
        children.IndexOf(controlCenterButton.as<wux::UIElement>(),
                         controlCenterIndex);
    }

    // Prefer a real individual tray icon anywhere below the frame.  The
    // ordinary notification-area stacks are present in both taskbar sizes,
    // and their NotifyIconView dimensions are the most faithful hit-target
    // reference available to us.
    if (TryCaptureNativeNotifyIconMetrics(parentPanel)) {
        return;
    }

    // Adjacent containers (clock, chevron, empty app-icon stacks) are not
    // individual tray buttons. Retain the last valid metrics if none exist.

    Wh_Log(L"No nearby single tray button metrics found; using fallback %.1fx%.1f.",
           g_trayButtonWidth, g_trayButtonHeight);
}



static void ApplyTrayButtonMetrics(wux::FrameworkElement const& element) {
    if (!element) {
        return;
    }

    // Space outside the native hit target, rather than changing its content
    // padding or template. Battery's measured layout and highlights stay intact.
    // At zero, retain the template/style's existing margin; settings changes
    // recreate the injected controls, so resetting to zero restores that margin.
    if (g_settings.iconPaddingHorizontal || g_settings.iconPaddingVertical) {
        const double x = g_settings.iconPaddingHorizontal;
        const double y = g_settings.iconPaddingVertical;
        element.Margin({x, y, x, y});
    }

    try {
        element.ClearValue(wux::FrameworkElement::WidthProperty());
        element.ClearValue(wux::FrameworkElement::HeightProperty());
        element.ClearValue(wux::FrameworkElement::MaxWidthProperty());
        element.ClearValue(wux::FrameworkElement::MinWidthProperty());
        element.ClearValue(wux::FrameworkElement::MaxHeightProperty());
        element.ClearValue(wux::FrameworkElement::MinHeightProperty());
    } catch (...) {
        Wh_Log(L"ApplyTrayButtonMetrics: ClearValue failed for %s#%s: 0x%08X",
               winrt::get_class_name(element).c_str(), element.Name().c_str(),
               winrt::to_hresult());
    }

    element.Width(TrayButtonWidth());
    element.Height(TrayButtonHeight());
    element.MinWidth(0);
    element.MaxWidth(TrayButtonWidth());
    if (element.Name() == L"SeparateQuickSettingsXamlSound" && g_settings.showVolumePercentage) {
        const bool horizontal = IsTrayLayoutHorizontal();
        element.Width(horizontal ? NAN : TrayButtonWidth());
        element.MaxWidth(horizontal ? INFINITY : TrayButtonWidth());
        if (!horizontal) {
            element.Height(NAN);
            element.MinHeight(TrayButtonHeight());
            element.MaxHeight(INFINITY);
            element.HorizontalAlignment(wux::HorizontalAlignment::Center);
            element.VerticalAlignment(wux::VerticalAlignment::Center);
            return;
        }
    }
    if (element.Name() == L"SeparateQuickSettingsXamlBattery") {
        const bool horizontal = IsTrayLayoutHorizontal();
        const bool percentage = ShouldShowBatteryPercentage();
        // Icon-only layout must not depend on repeated glyph measurements.
        const double iconWidth = BatteryIconOnlyWidth(horizontal);
        element.Width(horizontal && percentage ? NAN : iconWidth);
        element.MinWidth(0);
        element.MaxWidth(percentage ? INFINITY : iconWidth);
        if (!horizontal && percentage) {
            element.Height(NAN);
            element.MinHeight(TrayButtonHeight());
            element.MaxHeight(INFINITY);
            element.HorizontalAlignment(wux::HorizontalAlignment::Center);
            element.VerticalAlignment(wux::VerticalAlignment::Center);
            return;
        }
    }
    element.MinHeight(0);
    element.MaxHeight(TrayButtonHeight());
    element.HorizontalAlignment(wux::HorizontalAlignment::Center);
    element.VerticalAlignment(wux::VerticalAlignment::Center);

    if (auto uiElement = element.try_as<wux::UIElement>()) {
        uiElement.InvalidateMeasure();
        uiElement.InvalidateArrange();
    }
}

static bool ApplyXamlButtons();
static void RefreshInjectedButtonMetrics();

static void ScheduleMetricRefresh() {
    const ULONGLONG now = GetTickCount64();
    if (g_unloading || g_metricRefreshPending ||
        (g_lastMetricRebuildTick && now - g_lastMetricRebuildTick < 1000)) {
        return;
    }

    g_metricRefreshPending = true;
    if (!g_metricRefreshTimer) {
        g_metricRefreshTimer = wux::DispatcherTimer();
        g_metricRefreshTimer.Interval(std::chrono::milliseconds(250));
        {
        auto eventSource = g_metricRefreshTimer;
        auto eventToken = eventSource.Tick([](wf::IInspectable const&,
                                     wf::IInspectable const&) {
        if (g_unloading) return;
            if (g_metricRefreshTimer) {
                g_metricRefreshTimer.Stop();
            }
            g_metricRefreshPending = false;
            g_lastMetricRebuildTick = GetTickCount64();
            // Explorer commits the compact template asynchronously. Rebuild
            // once after it settles, then ignore the layout events produced by
            // that rebuild for a short cooldown.
            Wh_Log(L"Rebuilding the tray once after a size transition.");
            ApplyXamlButtons();
        });
        g_timerEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Tick(eventToken);
        });
    }
    }
    g_metricRefreshTimer.Start();
}

static void RefreshInjectedButtonMetrics() {
    if (!g_trayPanel || !g_trayControlCenterButton) {
        return;
    }

    const double oldWidth = g_trayButtonWidth;
    const double oldHeight = g_trayButtonHeight;
    CaptureTrayButtonMetricsFromPanel(g_trayPanel,
                                      g_trayControlCenterButton);
    if (oldWidth == g_trayButtonWidth && oldHeight == g_trayButtonHeight) {
        return;
    }

    Wh_Log(L"Tray metrics changed %.1fx%.1f -> %.1fx%.1f; updating injected "
           L"buttons.", oldWidth, oldHeight, g_trayButtonWidth,
           g_trayButtonHeight);
    ApplyTrayButtonMetrics(g_bluetoothButton);
    ApplyTrayButtonMetrics(g_networkButton);
    ApplyTrayButtonMetrics(g_soundButton);
    ApplyTrayButtonMetrics(g_compactGroupedButton);
    ApplyTrayButtonMetrics(g_batteryButton);
    ApplyHoverBackgroundMetrics(g_bluetoothButton);
    ApplyHoverBackgroundMetrics(g_networkButton);
    ApplyHoverBackgroundMetrics(g_soundButton);
    ApplyHoverBackgroundMetrics(g_compactGroupedButton);
    ApplyHoverBackgroundMetrics(g_batteryButton);
    for (auto const& button : g_extraButtons) {
        ApplyTrayButtonMetrics(button);
        ApplyHoverBackgroundMetrics(button);
    }
    if (g_trayPanel) {
        g_trayPanel.InvalidateMeasure();
        g_trayPanel.InvalidateArrange();
        g_trayPanel.UpdateLayout();
    }
}

static void AttachTaskbarSizeRefreshHandlers(
    wux::FrameworkElement const& trayElement,
    wux::FrameworkElement const& controlCenterButton) {
    auto lastHorizontal = std::make_shared<bool>(IsTrayLayoutHorizontal());
    auto handler = [lastHorizontal](wf::IInspectable const& sender,
                      wux::SizeChangedEventArgs const& args) {
        const auto oldSize = args.PreviousSize();
        const auto newSize = args.NewSize();
        if (oldSize.Width == newSize.Width && oldSize.Height == newSize.Height) {
            return;
        }

        // Queue cached-state rendering after this arrange pass, including
        // when hit-target metrics are unchanged. Relocation can otherwise
        // leave the battery horizontal until the next power-status update.
        // The grouped container can survive while its adaptive glyph template
        // is replaced. Reacquire the new part in both size directions.
        g_underlaySourceRoot = {};
        g_underlaySource = {};
        PostTrayRefresh(false);

        const bool horizontal = IsTrayLayoutHorizontal();
        const bool sameOrientation = horizontal == *lastHorizontal;
        *lastHorizontal = horizontal;
        if (sameOrientation) {
            if (auto reference = g_nativeTrayMetricReference.get(); reference &&
                reference.ActualWidth() == g_trayButtonWidth &&
                reference.ActualHeight() == g_trayButtonHeight) {
                // Battery percentage changes the tray's extent, not the
                // native hit-target metrics. Rebuilding every button here
                // discards their templates and interrupts hover states.
                return;
            }
        }

        auto element = sender.try_as<wux::FrameworkElement>();
        Wh_Log(L"Taskbar tray size changed on %s#%s %.1fx%.1f -> %.1fx%.1f; scheduling metric refresh.",
               element ? winrt::get_class_name(element).c_str() : L"",
               element ? element.Name().c_str() : L"", oldSize.Width,
               oldSize.Height, newSize.Width, newSize.Height);
        ScheduleMetricRefresh();
    };

    try {
        if (g_sizeRefreshTrayElement) {
            g_sizeRefreshTrayElement.SizeChanged(g_sizeRefreshTrayToken);
            g_sizeRefreshTrayElement = nullptr;
            g_sizeRefreshTrayToken = {};
        }
        if (g_sizeRefreshControlCenterButton) {
            g_sizeRefreshControlCenterButton.SizeChanged(
                g_sizeRefreshControlCenterToken);
            g_sizeRefreshControlCenterButton = nullptr;
            g_sizeRefreshControlCenterToken = {};
        }
        if (trayElement) {
            g_sizeRefreshTrayToken = trayElement.SizeChanged(handler);
            g_sizeRefreshTrayElement = trayElement;
        }
        if (controlCenterButton) {
            g_sizeRefreshControlCenterToken =
                controlCenterButton.SizeChanged(handler);
            g_sizeRefreshControlCenterButton = controlCenterButton;
        }
    } catch (...) {
        Wh_Log(L"AttachTaskbarSizeRefreshHandlers failed: 0x%08X",
               winrt::to_hresult());
    }
}

static void UpdateDynamicXamlIcons();

static bool RefreshTaskbarLayoutIfRebuilt() {
    HWND taskbarWnd = g_taskbarWnd ? g_taskbarWnd : FindCurrentProcessTaskbarWnd();
    if (!taskbarWnd) {
        return false;
    }

    auto xamlRoot = GetTaskbarXamlRoot(taskbarWnd);
    if (!xamlRoot) {
        return false;
    }

    auto root = xamlRoot.Content().try_as<wux::FrameworkElement>();
    if (!root) {
        return false;
    }

    auto currentButton = FindControlCenterButton(root);
    auto currentParent = currentButton
                             ? FindAncestorFrameworkElement(currentButton)
                             : nullptr;
    auto currentPanel = currentParent.try_as<wuc::Panel>();
    if (!currentPanel || !currentButton) {
        return false;
    }

    if (currentPanel == g_trayPanel &&
        currentButton == g_trayControlCenterButton) {
        return false;
    }

    Wh_Log(L"Detected taskbar tray XAML rebuild; reinjecting separated buttons.");
    g_taskbarWnd = taskbarWnd;
    return ApplyXamlButtons();
}

static void EnsureUpdateTimer() {
    EnsureTrayRefreshWindow();
    if (g_updateTimer) {
        return;
    }

    g_updateTimer = wux::DispatcherTimer();
    g_updateTimer.Interval(std::chrono::seconds(60));
    {
        auto eventSource = g_updateTimer;
        auto eventToken = eventSource.Tick([lastFallback = ULONGLONG{0}](wf::IInspectable const&,
                          wf::IInspectable const&) mutable {
        if (g_unloading) return;
        const auto now = GetTickCount64();
        if (!lastFallback || now - lastFallback >= 600000) {
            lastFallback = now;
            UpdateDynamicXamlIcons();
            // SizeChanged and StartTaskbar handle normal rebuilds. Keep this
            // expensive tree walk only as a ten-minute recovery fallback.
            if (!RefreshTaskbarLayoutIfRebuilt()) {
                RefreshInjectedButtonMetrics();
            }
            if (g_originalGroupedButton)
                HideOriginalGroupedButton(g_originalGroupedButton);
        } else if (g_networkIcon.primary &&
                   g_displayNetworkState.kind == NetworkKind::WifiConnecting) {
            // Advancing belongs solely to this 500 ms timer. Rendering a
            // status snapshot must not consume an animation frame.
            if (!TryApplyNativeNetworkGlyphs()) {
                g_usingNativeNetworkGlyphs = false;
                ++g_wifiConnectingFrame;
                g_networkIcon.primary.Glyph(GetNetworkGlyph(g_displayNetworkState));
            }
        }
    });
        g_timerEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Tick(eventToken);
        });
    }
    g_updateTimer.Start();
}

static void UpdateTimerCadence() {
    if (!g_updateTimer) return;
    const bool needFastTimer =
        g_displayNetworkState.kind == NetworkKind::WifiConnecting;
    if (needFastTimer == g_updateTimerFast) return;
    g_updateTimerFast = needFastTimer;
    g_updateTimer.Stop();
    g_updateTimer.Interval(needFastTimer ? std::chrono::milliseconds(500)
                                         : std::chrono::seconds(60));
    g_updateTimer.Start();
}

static winrt::hstring GetNetworkGlyph(NetworkState const& state) {
    switch (state.kind) {
        case NetworkKind::Ethernet:
            return L"\xE839";
        case NetworkKind::Wifi:
            if (state.signal <= 25) {
                return L"\xE872";
            }
            if (state.signal <= 50) {
                return L"\xE873";
            }
            if (state.signal <= 75) {
                return L"\xE874";
            }
            return L"\xE701";
        case NetworkKind::WifiConnecting: {
            static PCWSTR frames[] = {L"\xE873", L"\xEAA5", L"\xEAA8"};
            return frames[g_wifiConnectingFrame % ARRAYSIZE(frames)];
        }
        case NetworkKind::WifiDisconnected:
            return L"\xF384";
        case NetworkKind::WifiDisabled:
            return L"\xF384";
        case NetworkKind::Disconnected:
        default:
            return L"\xF384";
    }
}

static winrt::hstring GetSoundOutputDeviceGlyph(SoundState const& state) {
    if (ContainsCI(state.outputName, L"buds") ||
        ContainsCI(state.outputName, L"earbuds")) {
        return L"\xF4C0";
    }

    switch (state.outputFormFactor) {
        case Headphones:
        case Headset:
        case Handset:
            return L"\xE7F6";
        case DigitalAudioDisplayDevice:
            return L"\xE7F3";
        case Speakers:
        case LineLevel:
        case UnknownDigitalPassthrough:
        case SPDIF:
            return L"\xE7F5";
        default:
            return L"\xE767";
    }
}

static winrt::hstring GetSoundVolumeGlyph(SoundState const& state) {
    if (state.volume <= 0.001f) {
        return L"\xE992";
    }
    if (state.volume < 0.34f) {
        return L"\xE993";
    }
    if (state.volume < 0.67f) {
        return L"\xE994";
    }
    return L"\xE767";
}

static winrt::hstring GetSoundGlyph(SoundState const& state) {
    if (!state.available || state.muted) {
        return L"\xE74F";
    }

    if (g_settings.soundIconFollowsOutputDevice) {
        return GetSoundOutputDeviceGlyph(state);
    }

    return GetSoundVolumeGlyph(state);
}

static std::wstring GetNetworkTooltip(NetworkState const& state) {
    const auto access = LocalizedText(state.internetAccess ? L"Internet access" : L"No internet access");
    switch (state.kind) {
        case NetworkKind::Ethernet:
            return LocalizedText(L"Ethernet") + L"\n" + access;
        case NetworkKind::Wifi: {
            const auto name = state.name.empty() ? std::wstring(L"Wi-Fi") : state.name;
            if (!g_settings.showSignalStrengthInTooltip) return name + L"\n" + access;
            return name + L"\n" + access + L"\n\n" +
                LocalizedFormat(L"Signal strength: {0}", {std::to_wstring(state.signal) + L"%"});
        }
        case NetworkKind::WifiConnecting:
            return LocalizedFormat(L"Connecting to {0}",
                {state.name.empty() ? L"Wi-Fi" : state.name}) + L"\n" + access;
        case NetworkKind::WifiDisconnected:
        case NetworkKind::WifiDisabled:
            return LocalizedText(L"No internet access") + L"\n" + LocalizedText(L"No connections available");
        default:
            return LocalizedText(L"No internet access");
    }
}

namespace bt = winrt::Windows::Devices::Bluetooth;
namespace de = winrt::Windows::Devices::Enumeration;
[[clang::no_destroy]] static wf::IAsyncOperation<de::DeviceInformationCollection> g_btQueries[3]{nullptr, nullptr, nullptr};
static std::wstring g_btConnectedNames;
static size_t g_btConnectedCount = 0;
static ULONGLONG g_btQueryTick = 0;
static bool g_btQueryInvalidated = true;
static bool g_btQueryRequested = false;

// Windows' peripheral battery property, also exposed on headset audio devnodes.
static constexpr auto kBluetoothBatteryProperty = L"{104EA319-6EE2-4701-BD47-8DDBF425BBE5} 2";

static int GetBluetoothBatteryLevel(wf::IInspectable const& value) {
    auto property = value.try_as<wf::IPropertyValue>();
    if (!property) return -1;
    uint32_t level;
    switch (property.Type()) {
        case wf::PropertyType::UInt8: level = property.GetUInt8(); break;
        case wf::PropertyType::UInt16: level = property.GetUInt16(); break;
        case wf::PropertyType::UInt32: level = property.GetUInt32(); break;
        default: return -1;
    }
    return level <= 100 ? static_cast<int>(level) : -1;
}

static std::wstring GetBluetoothContainerKey(wf::IInspectable const& value) {
    auto id = winrt::unbox_value_or<winrt::guid>(value, winrt::guid{});
    return id == winrt::guid{} ? L"" : std::wstring(winrt::to_hstring(id));
}

static std::wstring GetBluetoothTooltip(bool available) {
    if (!available || !g_settings.showConnectedDevicesInTooltip) {
        for (auto& query : g_btQueries) {
            if (query) query.Cancel();
            query = nullptr;
        }
        g_btConnectedNames.clear();
        g_btConnectedCount = 0;
        g_btQueryTick = 0;
        g_btQueryRequested = false;
        return available ? LocalizedText(L"Bluetooth")
                         : LocalizedText(L"Bluetooth") + L": " + LocalizedText(L"Off");
    }
    try {
        if (g_btQueries[0] && g_btQueries[1] && g_btQueries[2] &&
            g_btQueries[0].Status() != wf::AsyncStatus::Started &&
            g_btQueries[1].Status() != wf::AsyncStatus::Started &&
            g_btQueries[2].Status() != wf::AsyncStatus::Started) {
            // A failed enumeration is not evidence that devices disconnected.
            for (size_t index = 0; index < 2; ++index) {
                if (g_btQueries[index].Status() != wf::AsyncStatus::Completed) {
                    winrt::throw_hresult(g_btQueries[index].ErrorCode());
                }
            }
            std::unordered_map<std::wstring, int> batteries;
            if (g_btQueries[2].Status() == wf::AsyncStatus::Completed) {
                for (auto const& device : g_btQueries[2].GetResults()) {
                    auto props = device.Properties();
                    auto key = GetBluetoothContainerKey(props.TryLookup(L"System.Devices.ContainerId"));
                    int level = GetBluetoothBatteryLevel(props.TryLookup(kBluetoothBatteryProperty));
                    if (!key.empty() && level >= 0) {
                        auto [entry, inserted] = batteries.emplace(key, level);
                        // Multiple reporting components: show the lowest reported charge.
                        if (!inserted) entry->second = (std::min)(entry->second, level);
                    }
                }
            }
            g_btQueries[2] = nullptr;
            struct ConnectedDevice { std::wstring name; int battery = -1; };
            std::unordered_map<std::wstring, ConnectedDevice> devices;
            for (size_t index = 0; index < 2; ++index) {
                auto& query = g_btQueries[index];
                if (query.Status() == wf::AsyncStatus::Completed) {
                    for (auto const& device : query.GetResults()) {
                        auto props = device.Properties();
                        auto connected = props.TryLookup(L"System.Devices.Aep.IsConnected");
                        if (!connected || !winrt::unbox_value_or<bool>(connected, false)) continue;
                        auto address = props.TryLookup(L"System.Devices.Aep.DeviceAddress");
                        std::wstring key = address ? winrt::unbox_value_or<winrt::hstring>(address, L"").c_str() : L"";
                        if (key.empty()) key = device.Id().c_str();
                        auto& entry = devices[ToLower(key)];
                        entry.name = device.Name().c_str();
                        int level = GetBluetoothBatteryLevel(props.TryLookup(kBluetoothBatteryProperty));
                        auto container = GetBluetoothContainerKey(props.TryLookup(L"System.Devices.Aep.ContainerId"));
                        auto battery = batteries.find(container);
                        if (level < 0 && battery != batteries.end()) level = battery->second;
                        if (level >= 0) entry.battery = level;
                    }
                } else {
                    Wh_Log(L"Bluetooth connected-endpoint query failed: 0x%08X", query.ErrorCode().value);
                }
                query = nullptr;
            }
            std::wstring connectedNames;
            for (auto const& entry : devices) {
                std::wstring name = entry.second.name;
                for (auto& character : name) {
                    if (character == L'\r' || character == L'\n' ||
                        character == L'\u2028' || character == L'\u2029') {
                        character = L' ';
                    }
                }
                name = Trim(name);
                connectedNames += L"\n- " +
                    (name.empty() ? std::wstring(L"Bluetooth device") : name);
                if (entry.second.battery >= 0) {
                    connectedNames += L" (" + std::to_wstring(entry.second.battery) + L"%)";
                }
            }
            // Publish only a complete snapshot, including a genuinely empty one.
            g_btConnectedNames = std::move(connectedNames);
            g_btConnectedCount = devices.size();
        }
        // Enumeration is requested only when the user opens the tooltip.
        if (!g_btQueries[0] && g_btQueryRequested) {
            g_btQueryRequested = false;
            g_btQueryInvalidated = false;
            auto properties = winrt::single_threaded_vector<winrt::hstring>({
                L"System.Devices.Aep.IsConnected", L"System.Devices.Aep.DeviceAddress",
                L"System.Devices.Aep.ContainerId", kBluetoothBatteryProperty});
            g_btQueries[0] = de::DeviceInformation::FindAllAsync(
                bt::BluetoothDevice::GetDeviceSelectorFromConnectionStatus(bt::BluetoothConnectionStatus::Connected),
                properties, de::DeviceInformationKind::AssociationEndpoint);
            g_btQueries[1] = de::DeviceInformation::FindAllAsync(
                bt::BluetoothLEDevice::GetDeviceSelectorFromConnectionStatus(bt::BluetoothConnectionStatus::Connected),
                properties, de::DeviceInformationKind::AssociationEndpoint);
            g_btQueries[2] = de::DeviceInformation::FindAllAsync(
                L"System.Devices.Present:=System.StructuredQueryType.Boolean#True",
                winrt::single_threaded_vector<winrt::hstring>({
                    L"System.Devices.ContainerId", kBluetoothBatteryProperty}),
                de::DeviceInformationKind::Device);
            g_btQueryTick = GetTickCount64();
        }
    } catch (...) {
        for (auto& query : g_btQueries) query = nullptr;
        g_btQueryTick = GetTickCount64();
        Wh_Log(L"Bluetooth tooltip query failed: 0x%08X", winrt::to_hresult());
    }
    if (g_btConnectedNames.empty()) {
        return LocalizedText(L"Bluetooth") + L"\n\n" + LocalizedText(L"No devices connected");
    }
    return g_btConnectedCount == 1
               ? LocalizedText(L"Bluetooth") + L"\n\n" + LocalizedText(L"Connected device") + L":" + g_btConnectedNames
               : LocalizedText(L"Bluetooth") + L"\n\n" + LocalizedText(L"Connected devices") + L" (" +
                     std::to_wstring(g_btConnectedCount) + L"):" +
                     g_btConnectedNames;
}

static std::wstring GetFriendlyMediaAppName(std::wstring appId) {
    appId = Trim(appId);
    if (appId.empty()) {
        return LocalizedText(L"Media app");
    }

    std::wstring lower = ToLower(appId);
    if (lower.find(L"spotify") != std::wstring::npos) return L"Spotify";
    if (lower.find(L"chrome") != std::wstring::npos) return L"Google Chrome";
    if (lower.find(L"msedge") != std::wstring::npos ||
        lower.find(L"microsoftedge") != std::wstring::npos) {
        return L"Microsoft Edge";
    }
    if (lower.find(L"firefox") != std::wstring::npos) return L"Firefox";
    if (lower.find(L"vlc") != std::wstring::npos) return L"VLC";
    if (lower.find(L"zunemusic") != std::wstring::npos ||
        lower.find(L"mediaplayer") != std::wstring::npos) {
        return L"Media Player";
    }

    size_t bang = appId.find(L'!');
    if (bang != std::wstring::npos) {
        appId.resize(bang);
    }

    size_t slash = appId.find_last_of(L"\\/");
    if (slash != std::wstring::npos && slash + 1 < appId.size()) {
        appId = appId.substr(slash + 1);
    }

    if (EndsWithCI(appId, L".exe")) {
        appId.resize(appId.size() - 4);
    }

    size_t underscore = appId.find(L'_');
    if (underscore != std::wstring::npos) {
        appId.resize(underscore);
    }

    size_t dot = appId.find_last_of(L'.');
    if (dot != std::wstring::npos && dot + 1 < appId.size()) {
        appId = appId.substr(dot + 1);
    }

    appId = Trim(appId);
    if (!appId.empty()) {
        appId[0] = static_cast<wchar_t>(towupper(appId[0]));
    }
    return appId.empty() ? L"Media app" : appId;
}

static void StoreMediaTooltipInfo(MediaTooltipInfo const& info) {
    AcquireSRWLockExclusive(&g_mediaTooltipLock);
    g_mediaTooltipInfo = info;
    ReleaseSRWLockExclusive(&g_mediaTooltipLock);
}

static MediaTooltipInfo LoadMediaTooltipInfo() {
    AcquireSRWLockShared(&g_mediaTooltipLock);
    MediaTooltipInfo info = g_mediaTooltipInfo;
    ReleaseSRWLockShared(&g_mediaTooltipLock);
    return info;
}

static MediaTooltipInfo GetCurrentlyPlayingMediaInfo() {
    if (!g_settings.showCurrentlyPlayingInSoundTooltip) {
        return {};
    }

    const ULONGLONG now = GetTickCount64();
    const ULONGLONG previous = g_lastMediaTooltipQueryTick.load();
    if ((!previous || now - previous >= 1000) &&
        !g_mediaTooltipQueryInProgress.exchange(true)) {
        g_lastMediaTooltipQueryTick.store(now);
        HANDLE thread = StartOwnedWorker([]() {
            MediaTooltipInfo info{};
            bool initialized = false;
            try {
                winrt::init_apartment(winrt::apartment_type::multi_threaded);
                initialized = true;
                auto manager =
                    wmc::GlobalSystemMediaTransportControlsSessionManager::
                        RequestAsync()
                            .get();
                auto session = manager ? manager.GetCurrentSession() : nullptr;
                if (session) {
                    auto playbackInfo = session.GetPlaybackInfo();
                    const auto status =
                        playbackInfo
                            ? playbackInfo.PlaybackStatus()
                            : wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                                  Closed;
                    if (status ==
                            wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                                Playing ||
                        status ==
                            wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                                Paused) {
                        auto properties =
                            session.TryGetMediaPropertiesAsync().get();
                        info.title = Trim(properties.Title().c_str());
                        info.artist = Trim(properties.Artist().c_str());
                        if (info.artist.empty()) {
                            info.artist = Trim(properties.AlbumArtist().c_str());
                        }
                        if (!info.title.empty() || !info.artist.empty()) {
                            info.hasMedia = true;
                            info.paused =
                                status ==
                                wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                                    Paused;
                            info.appName = GetFriendlyMediaAppName(
                                session.SourceAppUserModelId().c_str());
                        }
                    }
                }
            } catch (...) {
                Wh_Log(L"Currently playing tooltip query failed: 0x%08X",
                       winrt::to_hresult());
            }
            if (initialized) winrt::uninit_apartment();
            StoreMediaTooltipInfo(info);
            g_mediaTooltipQueryInProgress.store(false);
        });
        if (thread) CloseHandle(thread);
        else g_mediaTooltipQueryInProgress.store(false);
    }

    return LoadMediaTooltipInfo();
}

static void RefreshMediaTooltipInfoFromStatusWorker() {
    if (!g_settings.showCurrentlyPlayingInSoundTooltip) {
        StoreMediaTooltipInfo({});
        return;
    }
    // The status worker already owns the COM/RPC refresh path. Trigger the
    // existing cached query here so XAML tooltip rendering never creates work.
    GetCurrentlyPlayingMediaInfo();
}

static std::wstring GetMediaTooltipTrackText(MediaTooltipInfo const& media) {
    if (!media.artist.empty() && !media.title.empty()) {
        return media.artist + L" - " + media.title;
    }

    if (!media.title.empty()) {
        return media.title;
    }

    if (!media.artist.empty()) {
        return media.artist;
    }

    return L"Unknown";
}

static std::wstring GetSoundTooltip(SoundState const& state) {
    if (!state.available) {
        return LocalizedText(L"No audio output device");
    }

    int percent = static_cast<int>(state.volume * 100.0f + 0.5f);
    if (percent < 0) {
        percent = 0;
    } else if (percent > 100) {
        percent = 100;
    }

    std::wstring name =
        state.outputName.empty() ? LocalizedText(L"Volume") : state.outputName;
    std::wstring tooltip = state.muted ? LocalizedFormat(L"{0}: Muted", {name})
                                       : name + L": " + std::to_wstring(percent) + L"%";

    MediaTooltipInfo media = LoadMediaTooltipInfo();
    if (media.hasMedia) {
        tooltip += L"\n\n" + LocalizedText(media.paused ? L"Paused" : L"Currently playing") + L":\n";
        tooltip += GetMediaTooltipTrackText(media);
        if (!media.appName.empty()) {
            tooltip += L"\n\n" + LocalizedText(L"Source") + L": ";
            tooltip += media.appName;
        }
    }

    return tooltip;
}

template<typename T, typename G> static void SetTrayGlyph(T const& icon, G const& value) {
    const winrt::hstring glyph{value};
    if (icon && icon.Glyph() != glyph) icon.Glyph(glyph);
}
template<typename T> static void SetTrayVisibility(T const& element, wux::Visibility value) {
    if (element && element.Visibility() != value) element.Visibility(value);
}
template<typename T> static void SetTrayOpacity(T const& element, double value) {
    if (element && element.Opacity() != value) element.Opacity(value);
}
template<typename T> static void SetTrayForeground(T const& element, wuxm::Brush const& brush) {
    if (!element) return;
    auto current = element.Foreground();
    if (current == brush) return;
    auto a = current.template try_as<wuxm::SolidColorBrush>();
    auto b = brush.try_as<wuxm::SolidColorBrush>();
    if (a && b && a.Color() == b.Color() && a.Opacity() == b.Opacity()) return;
    element.Foreground(brush);
}
static std::atomic<int> g_energySaverActive{-1};
static std::atomic<bool> g_modernEnergySaverStatusSeen{false};
static constexpr GUID kPowerSavingStatus{
    0xe00958c0, 0xc213, 0x4ace, {0xac, 0x77, 0xfe, 0xcc, 0xed, 0x2e, 0xee, 0xa5}};
static constexpr GUID kEnergySaverStatus{
    0x550e8400, 0xe29b, 0x41d4, {0xa7, 0x16, 0x44, 0x66, 0x55, 0x44, 0x00, 0x00}};

static int GetEnergySaverDisplayState() {
    const int active = g_energySaverActive.load();
    if (active >= 0) return active;
    SYSTEM_POWER_STATUS status{};
    return GetSystemPowerStatus(&status) ? int(status.SystemStatusFlag == 1) : -1;
}

static bool IsTrayEnergySaverActive(const SYSTEM_POWER_STATUS& status) {
    const int active = g_energySaverActive.load();
    return active >= 0 ? active == 1 : status.SystemStatusFlag == 1;
}

// Same user override published by Windows' Energy saver switch. The last
// override isn't the current status (automatic mode can change that). Use
// power notifications for the UI, never the last command or a Settings
// object whose Release can block indefinitely inside Explorer.
static void ToggleTrayEnergySaver() {
    if (g_unloading) return;
    const int active = GetEnergySaverDisplayState();
    if (active < 0) return;
    using Publish = LONG (NTAPI*)(ULONGLONG, const void*, const void*, ULONG, const void*);
    static const auto publish = reinterpret_cast<Publish>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlPublishWnfStateData"));
    if (!publish) {
        Wh_Log(L"Energy saver override unavailable on this Windows build.");
        return;
    }
    constexpr ULONGLONG userOverride = 0x41C6013DA3BC3075ULL;
    constexpr DWORD forceOn = 1, forceOff = 2;
    const DWORD command = active ? forceOff : forceOn;
    const LONG result = publish(userOverride, nullptr, &command, sizeof(command), nullptr);
    if (result < 0) Wh_Log(L"Energy saver override failed: 0x%08X", static_cast<unsigned>(result));
}

static wuxm::Brush BatteryStatusBrush(PCWSTR resource, wu::Color fallback) {
    try {
        auto value = wux::Application::Current().Resources().TryLookup(winrt::box_value(resource));
        if (auto brush = value.try_as<wuxm::Brush>()) return brush;
    } catch (...) {}
    return wuxm::SolidColorBrush(fallback);
}

static void UpdateTrayPercentageLayout(
    wux::FrameworkElement const& button, wuc::StackPanel const& contentPanel,
    wuc::TextBlock const& percentageText, wux::FrameworkElement const& iconHost,
    bool showPercent, bool horizontal, double iconWidth) {
    if (auto content = contentPanel) {
        auto orientation = horizontal ? wuc::Orientation::Horizontal : wuc::Orientation::Vertical;
        // StackPanel can reserve the trailing gap even when its TextBlock
        // is collapsed. Classic has no SysBatt side bearing to offset it.
        const bool classicIconOnly = button == g_batteryButton &&
            g_settings.classicBatteryIcon && !showPercent;
        const double spacing = horizontal && !classicIconOnly ? 4 : 0;
        // Glyph-layer panels are not the glyph/percentage layout panel.
        // Do not copy their zero inter-layer spacing into the visible row.
        if (content.Orientation() != orientation) content.Orientation(orientation);
        if (content.Spacing() != spacing) content.Spacing(spacing);
        // The fixed icon-only button already gets its inset from the native
        // OmniButton template. Extra content margins consume the glyph's space
        // and clip it inside that fixed width.
        const double inset = showPercent && horizontal ? 8 : 0;
        const auto margin = content.Margin();
        if (margin.Left != inset || margin.Right != inset)
            content.Margin({inset, 0, inset, 0});
    }
    const double buttonWidth = showPercent && horizontal ? NAN : iconWidth;
    const double buttonMaxWidth = showPercent ? INFINITY : iconWidth;
    if (button.MaxWidth() != buttonMaxWidth)
        button.MaxWidth(buttonMaxWidth);
    const double currentWidth = button.Width();
    if (std::isnan(buttonWidth) ? !std::isnan(currentWidth) : currentWidth != buttonWidth)
        button.Width(buttonWidth);
    // Two vertical rows must measure naturally instead of being clipped to
    // the height captured from a single-glyph notification button.
    const bool stackedPercentage = showPercent && !horizontal;
    // Measure only our own stack. Do not change native template ancestors:
    // those participate in the tray's shared layout and visual states.
    double buttonHeight = TrayButtonHeight();
    if (stackedPercentage && contentPanel) {
        contentPanel.Measure({static_cast<float>(buttonWidth), INFINITY});
        double padding = 0;
        if (auto control = button.try_as<wuc::Control>()) {
            const auto p = control.Padding();
            padding = p.Top + p.Bottom;
        }
        // Keep the normal row's surrounding space, then add the percentage
        // row. Merely max(normal row, glyph + text) often keeps the old height
        // unchanged, squeezing both rows into one notification hit target.
        const double extraRow = std::max(0.0,
            static_cast<double>(contentPanel.DesiredSize().Height) -
            static_cast<double>(iconHost.DesiredSize().Height));
        buttonHeight = std::max(TrayButtonHeight(),
            std::max(TrayButtonHeight() + extraRow,
                static_cast<double>(contentPanel.DesiredSize().Height) + padding));
    }
    if (button.MinHeight() != 0) button.MinHeight(0);
    if (button.MaxHeight() != INFINITY) button.MaxHeight(INFINITY);
    if (button.Height() != buttonHeight) {
        button.Height(buttonHeight);
        button.InvalidateMeasure();
        if (g_trayPanel) g_trayPanel.InvalidateMeasure();
        Wh_Log(L"Percentage measured layout: horizontal=%d percentage=%d height=%.1f.",
               horizontal, showPercent, buttonHeight);
    }
    if (auto offset = percentageText.RenderTransform().try_as<wuxm::TranslateTransform>()) {
        const double y = horizontal ? -1 : 0;
        if (offset.Y() != y) offset.Y(y);
    }
}

static void UpdateSoundPercentage(SoundState const& state) {
    if (!g_soundPercentageText || !g_soundContent || !g_soundButton) return;
    const bool showPercent = g_settings.showVolumePercentage;
    const int percent = (std::clamp)(static_cast<int>(state.volume * 100.0f + 0.5f), 0, 100);
    const std::wstring label = state.available ? std::to_wstring(percent) + L"%" : L"";
    if (g_soundPercentageText.Text() != label) g_soundPercentageText.Text(label);
    SetTrayForeground(g_soundPercentageText, MakeIconBrush());
    const bool horizontal = IsTrayLayoutHorizontal();
    // Right-align inside the reserved width so the percent sign stays in place.
    const double textWidth = horizontal && g_settings.constantVolumeWidth
        ? g_soundPercentageReservedWidth : NAN;
    const double currentTextWidth = g_soundPercentageText.Width();
    if (std::isnan(textWidth) ? !std::isnan(currentTextWidth) : currentTextWidth != textWidth)
        g_soundPercentageText.Width(textWidth);
    g_soundPercentageText.TextAlignment(horizontal && g_settings.constantVolumeWidth
        ? wux::TextAlignment::Right : wux::TextAlignment::Center);

    UpdateTrayPercentageLayout(g_soundButton, g_soundContent,
        g_soundPercentageText, g_soundIcon.host, showPercent, horizontal, TrayButtonWidth());
    ApplyHoverBackgroundMetrics(g_soundButton);
}

// Capture either an entire Settings glyph or just the leaf contour of E86B.
// Keep all coordinates in the same font space for the two Settings layers.
struct BatteryGlyphSink : winrt::implements<BatteryGlyphSink, IDWriteGeometrySink> {
    wuxm::PathGeometry fullGlyph{nullptr};
    HRESULT result = S_OK;
    D2D1_FILL_MODE fillMode = D2D1_FILL_MODE_ALTERNATE;
    D2D1_POINT_2F first{}, last{};
    D2D1_BEZIER_SEGMENT segments[96]{};
    unsigned count=0;
    float left=0, top=0, right=0, bottom=0;
    bool found=false;

    template<typename Transform>
    void AppendFigure(wuxm::PathGeometry const& geometry, Transform point) const {
        wuxm::PathFigure figure;
        figure.StartPoint(point(first)); figure.IsClosed(true);
        for(unsigned i=0;i<count;++i) {
            const auto& c=segments[i];
            wuxm::BezierSegment curve;
            curve.Point1(point(c.point1)); curve.Point2(point(c.point2)); curve.Point3(point(c.point3));
            figure.Segments().Append(curve);
        }
        geometry.Figures().Append(figure);
    }
    void Include(D2D1_POINT_2F p) {
        left=std::min(left,p.x); right=std::max(right,p.x);
        top=std::min(top,p.y); bottom=std::max(bottom,p.y);
    }
    void STDMETHODCALLTYPE SetFillMode(D2D1_FILL_MODE mode) noexcept override { fillMode=mode; }
    void STDMETHODCALLTYPE SetSegmentFlags(D2D1_PATH_SEGMENT) noexcept override {}
    void STDMETHODCALLTYPE BeginFigure(D2D1_POINT_2F p,D2D1_FIGURE_BEGIN) noexcept override {
        if(found)return;
        first=last=p; left=right=p.x; top=bottom=p.y; count=0;
    }
    void STDMETHODCALLTYPE AddBeziers(const D2D1_BEZIER_SEGMENT* curves,UINT n) noexcept override {
        if(found)return;
        for(UINT i=0;i<n && count<ARRAYSIZE(segments);++i) {
            const auto& c=curves[i];
            Include(c.point1); Include(c.point2); Include(c.point3);
            segments[count++]=c; last=c.point3;
        }
    }
    void STDMETHODCALLTYPE AddLines(const D2D1_POINT_2F* points,UINT n) noexcept override {
        if(found)return;
        for(UINT i=0;i<n;++i) {
            D2D1_BEZIER_SEGMENT line{last,points[i],points[i]};
            AddBeziers(&line,1);
        }
    }
    void STDMETHODCALLTYPE EndFigure(D2D1_FIGURE_END end) noexcept override {
        if(found)return;
        if (fullGlyph) {
            if (FAILED(result)) return;
            if (end != D2D1_FIGURE_END_CLOSED || !count || count >= ARRAYSIZE(segments)) {
                result=E_FAIL;
                return;
            }
            try {
                // A 60 DIP em has a 46.875 x 26.25 DIP battery body. Keep
                // its baseline fixed for all fills, including the bolt gap.
                AppendFigure(fullGlyph, [](D2D1_POINT_2F p) -> wf::Point {
                    return {p.x-7.5f,p.y+53.5f};
                });
            } catch (...) { result=winrt::to_hresult(); }
            return;
        }
        // At a 2048-unit em the Fluent leaf spans (0,-1600)..(448,-896).
        // Reject unrelated glyphs or replacement fonts, regardless of contour order.
        found=end==D2D1_FIGURE_END_CLOSED && count>3 && count<ARRAYSIZE(segments) &&
              std::abs(left)<16 && std::abs(top+1600)<16 &&
              std::abs(right-448)<16 && std::abs(bottom+896)<16;
    }
    HRESULT STDMETHODCALLTYPE Close() noexcept override {return result;}
};

static winrt::com_ptr<BatteryGlyphSink> ReadBatteryLeafContour() {
    winrt::com_ptr<IDWriteFactory> factory;
    winrt::check_hresult(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),
                                             reinterpret_cast<IUnknown**>(factory.put())));
    winrt::com_ptr<IDWriteFontCollection> fonts;
    winrt::check_hresult(factory->GetSystemFontCollection(fonts.put()));
    UINT32 index=0;
    BOOL exists=FALSE;
    winrt::check_hresult(fonts->FindFamilyName(L"Segoe Fluent Icons",&index,&exists));
    if(!exists)return nullptr;
    winrt::com_ptr<IDWriteFontFamily> family;
    winrt::check_hresult(fonts->GetFontFamily(index,family.put()));
    winrt::com_ptr<IDWriteFont> font;
    winrt::check_hresult(family->GetFirstMatchingFont(DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,DWRITE_FONT_STYLE_NORMAL,font.put()));
    winrt::com_ptr<IDWriteFontFace> face;
    winrt::check_hresult(font->CreateFontFace(face.put()));
    constexpr UINT32 code=0xE86B;
    UINT16 glyph=0;
    winrt::check_hresult(face->GetGlyphIndices(&code,1,&glyph));
    if(!glyph)return nullptr;
    auto sink=winrt::make_self<BatteryGlyphSink>();
    winrt::check_hresult(face->GetGlyphRunOutline(2048,&glyph,nullptr,nullptr,1,FALSE,FALSE,sink.get()));
    if(!sink->found)return nullptr;
    return sink;
}

static wuxm::Geometry MakeBatteryLeafGeometry(const winrt::com_ptr<BatteryGlyphSink>& sink) {
    // Fit the unmodified contour into the 10-DIP overlay at the preview scale.
    auto point=[&](D2D1_POINT_2F p) -> wf::Point {
        constexpr float scale=1.43f/128.f;
        return {5+(p.x-(sink->left+sink->right)*.5f)*scale,
                5+(p.y-(sink->top+sink->bottom)*.5f)*scale};
    };
    wuxm::PathGeometry geometry;
    sink->AppendFigure(geometry,point);
    return geometry;
}

static wux::FrameworkElement CreateBatteryLeaf(PCWSTR name = L"SeparateTrayBatteryEnergySaverOverlay") {
    // The lower path supplies the outside keyline. The upper fill preserves
    // the full width of the narrow tip and stem, even at small tray sizes.
    auto leaf=wuxmk::XamlReader::Load(LR"(
        <Viewbox xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
                 Stretch="Uniform" IsHitTestVisible="False" Visibility="Collapsed"
                 HorizontalAlignment="Center" VerticalAlignment="Center">
            <Canvas Width="10" Height="10">
                <Path Name="SeparateTrayLeafOutline" StrokeThickness="1.6" StrokeLineJoin="Round"/>
                <Path Name="SeparateTrayLeafBody"
                      Data="M2.5,8.9 Q4,8 4.5,7 C1,5 4,3.8 6,1.1 Q9,5 6,7 Q6.8,5.6 6,4.6 Q5.6,8 2.5,8.9 Z"/>
            </Canvas>
        </Viewbox>)").as<wux::FrameworkElement>();
    leaf.Name(name);
    auto body=FindChildByName(leaf,L"SeparateTrayLeafBody").as<wux::Shapes::Path>();
    auto outline=FindChildByName(leaf,L"SeparateTrayLeafOutline").as<wux::Shapes::Path>();
    try {
        if(auto contour=ReadBatteryLeafContour()) {
            // XAML geometry has a single parent. Reuse the points, not the object.
            outline.Data(MakeBatteryLeafGeometry(contour));
            body.Data(MakeBatteryLeafGeometry(contour));
        } else Wh_Log(L"Segoe Fluent E86B leaf unavailable, using fallback.");
    } catch(...) {Wh_Log(L"Leaf outline lookup failed: %08X",winrt::to_hresult());}
    if(!outline.Data())body.StrokeThickness(.8);
    // Keep the 10-unit artboard fixed. Only the rendered leaf grows, so it
    // cannot change the measured width of the battery or its percentage.
    leaf.Width(10); leaf.Height(10);
    leaf.UseLayoutRounding(false);
    leaf.RenderTransformOrigin({.5f,.5f});
    leaf.RenderTransform(wuxm::CompositeTransform());
    return leaf;
}

static void UpdateBatteryLeafColors(wux::FrameworkElement const& leaf, bool lightTheme, bool green) {
    constexpr wu::Color black{255, 0, 0, 0}, white{255, 255, 255, 255};
    constexpr wu::Color charcoal{255, 0x1C, 0x1C, 0x1C}, leafGreen{255, 0x8E, 0xC2, 0x2E};
    const auto outline = lightTheme ? (green ? black : white) : charcoal;
    const auto interior = green ? leafGreen : (lightTheme ? black : white);
    auto body = FindChildByName(leaf, L"SeparateTrayLeafBody").try_as<wux::Shapes::Shape>();
    auto edge = FindChildByName(leaf, L"SeparateTrayLeafOutline").try_as<wux::Shapes::Shape>();
    if (!body || !edge) return;
    auto stroke = edge.Stroke().try_as<wuxm::SolidColorBrush>();
    if (!stroke || stroke.Color() != outline) {
        stroke = wuxm::SolidColorBrush(outline);
        edge.Stroke(stroke);
        edge.Fill(stroke);
        if(!edge.as<wux::Shapes::Path>().Data())body.Stroke(stroke);
    }
    auto fill = body.Fill().try_as<wuxm::SolidColorBrush>();
    if (!fill || fill.Color() != interior) body.Fill(wuxm::SolidColorBrush(interior));
}

static void PlaceBatteryLeaf(wux::FrameworkElement const& leaf, double zoom, double x, double y) {
    auto transform = leaf.RenderTransform().as<wuxm::CompositeTransform>();
    if (transform.ScaleX() != zoom) transform.ScaleX(zoom);
    if (transform.ScaleY() != zoom) transform.ScaleY(zoom);
    if (transform.TranslateX() != x) transform.TranslateX(x);
    if (transform.TranslateY() != y) transform.TranslateY(y);
}

// Each MobBattery family in Segoe Fluent Icons has eleven complete glyphs.
// Never combine these with the wider, separately colored SysBatt layers.
enum class ClassicCharge { Normal, Smart, Slow };
static ClassicCharge ReadClassicCharge();

static constexpr wchar_t ClassicBatteryGlyph(unsigned percent, bool connected,
                                              bool saver, ClassicCharge charge) {
    if (percent > 100) return 0xEC02;  // MobBatteryUnknown
    const unsigned level = (percent + 9) / 10;
    wchar_t first = 0xEBA0;
    if (connected) {
        first = charge == ClassicCharge::Slow ? 0xE413 :
                charge == ClassicCharge::Smart ? 0xE3C1 : 0xEBAB;
    } else if (percent <= 5) {
        first = 0xE408;
    } else if (saver) {
        first = 0xEBB6;
    }
    return static_cast<wchar_t>(first + level);
}

static_assert(ClassicBatteryGlyph(100,false,false,ClassicCharge::Normal)==0xEBAA);
static_assert(ClassicBatteryGlyph(6,false,true,ClassicCharge::Normal)==0xEBB7);
static_assert(ClassicBatteryGlyph(100,true,false,ClassicCharge::Normal)==0xEBB5);
static_assert(ClassicBatteryGlyph(80,true,true,ClassicCharge::Smart)==0xE3C9);
static_assert(ClassicBatteryGlyph(50,true,false,ClassicCharge::Slow)==0xE418);
static_assert(ClassicBatteryGlyph(5,false,true,ClassicCharge::Normal)==0xE409);
static_assert(ClassicBatteryGlyph(255,false,false,ClassicCharge::Normal)==0xEC02);

static constexpr bool BatteryPowerConnected(const SYSTEM_POWER_STATUS& status) {
    return status.ACLineStatus == 1 ||
        (status.BatteryFlag != 255 && (status.BatteryFlag & 8));
}

// The shell can retain its charging glyph briefly after AC is disconnected.
// Only overlay a leaf on the plain SysBatt outline or the manual fallback.
static constexpr bool BatteryLeafVisible(bool saverOnBattery, bool enabled, wchar_t base) {
    return saverOnBattery && enabled && (base == 0 || base == 0xF8D0);
}

static wchar_t NativeBatteryBase() {
    if (!g_usingNativeBatteryGlyphs || !g_batteryIcon.primary) return 0;
    const auto glyph = g_batteryIcon.primary.Glyph();
    return glyph.size() == 1 ? glyph[0] : 0;
}

static std::wstring ClassicBatterySymbol(const SYSTEM_POWER_STATUS& status, bool saver) {
    const bool connected = BatteryPowerConnected(status);
    return std::wstring(1, ClassicBatteryGlyph(status.BatteryLifePercent, connected,
        saver, connected ? ReadClassicCharge() : ClassicCharge::Normal));
}

static void UpdateSeparateBatteryButton() {
    if (!g_batteryButton || !g_batteryIcon.primary) {
        g_batteryFlyoutHotkeyAvailable=false;
        return;
    }
    // Verified against the Windows Settings handler on this build. Read the
    // user's preference directly so external Settings changes aren't gated by
    // an unrelated Energy saver COM operation.
    DWORD preference = 0, preferenceSize = sizeof(preference);
    const auto preferenceError = RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
        L"IsBatteryPercentageEnabled", RRF_RT_REG_DWORD, nullptr,
        &preference, &preferenceSize);
    if (preferenceError == ERROR_SUCCESS || preferenceError == ERROR_FILE_NOT_FOUND)
        g_batteryPercentageEnabled.store(preference != 0 ? 1 : 0);
    SYSTEM_POWER_STATUS status{};
    const bool known = GetSystemPowerStatus(&status) != FALSE;
    const bool present = known && status.BatteryFlag != 255 && !(status.BatteryFlag & 128);
    const bool visible=present && g_settings.showBatteryButton;
    SetTrayVisibility(g_batteryButton, visible
        ? wux::Visibility::Visible : wux::Visibility::Collapsed);
    g_batteryFlyoutHotkeyAvailable=visible && static_cast<bool>(g_batteryButton.XamlRoot());
    if (!present) return;
    const bool percentKnown = status.BatteryLifePercent <= 100;
    const int percent = percentKnown ? status.BatteryLifePercent : 0;
    const bool charging = (status.BatteryFlag & 8) != 0;
    // Active charging stops at full charge or a firmware charge limit.
    // Keep the connected-power artwork visible while AC is online, but
    // retain the actual charging flag for the tooltip's precise wording.
    const bool powerConnected = BatteryPowerConnected(status);
    // Also honor the modern Energy saver status, including AC.
    const bool saver = IsTrayEnergySaverActive(status);
    const bool lightTheme = IsSystemLightTheme();
    auto foreground = MakeIconBrush(lightTheme);
    if (g_settings.classicBatteryIcon) {
        SetTrayGlyph(g_batteryIcon.primary, ClassicBatterySymbol(status, saver));
        SetTrayForeground(g_batteryIcon.primary, foreground);
    } else {
        const int level = (std::clamp)((percent + 9) / 10, 1, 10);
        const bool saverOnBattery = saver && !powerConnected;
        const bool keepSaverFill = saverOnBattery &&
            (!g_settings.energySaverLeafGlyph || g_settings.keepOrangeBatteryFill);
        auto fill = foreground;
        wchar_t base = 0xF8D0;
        wchar_t overlay = static_cast<wchar_t>(0xF8D0 + level);
        // SysBatt Fluent Icons layer mapping from the trashpanda fork.
        if (keepSaverFill) {
            fill = wuxm::SolidColorBrush(wu::Color{255, 234, 163, 0});
        } else if (powerConnected) {
            base = 0xF8DB;
            overlay = level <= 2 ? static_cast<wchar_t>(0xF8D0 + level)
                                 : static_cast<wchar_t>(0xF8DC + level - 3);
            fill = BatteryStatusBrush(L"SystemFillColorSuccessBrush", {255, 15, 123, 15});
        } else if (percent <= 10) {
            fill = BatteryStatusBrush(L"SystemFillColorCriticalBrush", {255, 196, 43, 28});
        } else if (percent <= 20) {
            fill = BatteryStatusBrush(L"SystemFillColorCautionBrush", {255, 157, 93, 0});
        }
        ApplyNativeBatteryFont();
        if (!TryApplyNativeBatteryGlyphs(fill)) {
            g_usingNativeBatteryGlyphs = false;
            SetTrayGlyph(g_batteryIcon.primary, std::wstring(1, base));
            SetTrayForeground(g_batteryIcon.primary, foreground);
            SetTrayGlyph(g_batteryIcon.overlay, std::wstring(1, overlay));
            SetTrayForeground(g_batteryIcon.overlay, fill);
            SetTrayVisibility(g_batteryIcon.overlay, percentKnown && percent > 0
                ? wux::Visibility::Visible : wux::Visibility::Collapsed);
            SetTrayVisibility(g_batteryIcon.underlay, wux::Visibility::Collapsed);
        }
        if (g_batteryLeafIcon) {
            const bool showLeaf = BatteryLeafVisible(saverOnBattery, g_settings.energySaverLeafGlyph,
                                                     saverOnBattery ? NativeBatteryBase() : 0);
            // Preserve the usual battery colors unless the orange fill is requested.
            if (showLeaf && !keepSaverFill) SetTrayForeground(g_batteryIcon.overlay, fill);
            if (showLeaf) {
                const double unit = g_batteryIcon.primary.FontSize() / 16.;
                PlaceBatteryLeaf(g_batteryLeafIcon, unit, -9.65 * unit, -2.17 * unit);
                UpdateBatteryLeafColors(g_batteryLeafIcon, lightTheme, g_settings.useGreenLeaf);
            }
            SetTrayVisibility(g_batteryLeafIcon, showLeaf ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        }
    }
    const bool showPercent = percentKnown && ShouldShowBatteryPercentage();
    // Visibility and text must participate in this measure pass, rather than
    // changing them after the button has already chosen its size.
    const std::wstring label = percentKnown ? std::to_wstring(percent) + L"%" : L"";
    if (g_batteryPercentageText.Text() != label) g_batteryPercentageText.Text(label);
    SetTrayVisibility(g_batteryPercentageText, showPercent ? wux::Visibility::Visible : wux::Visibility::Collapsed);
    const bool horizontal = IsTrayLayoutHorizontal();
    const double iconWidth = BatteryIconOnlyWidth(horizontal);
    UpdateTrayPercentageLayout(g_batteryButton, g_batteryContent,
        g_batteryPercentageText, g_batteryIcon.host, showPercent, horizontal, iconWidth);
    // The asymmetric SysBatt font needs an offset only in Modern mode.
    if (auto offset = g_batteryIcon.host.RenderTransform().try_as<wuxm::TranslateTransform>()) {
        // SysBatt's advance box is asymmetric even when copied from the
        // native text element. Keep its optical correction for icon-only
        // buttons; percentage rows retain their existing baseline alignment.
        // Keep horizontal optical centering unchanged. Vertical battery
        // glyphs use no horizontal translation, with or without percentage.
        const double x = !g_settings.classicBatteryIcon && horizontal && !showPercent ? 2 : 0;
        if (offset.X() != x) offset.X(x);
    }
    SetTrayForeground(g_batteryPercentageText, foreground);
    std::wstring tooltip = LocalizedText(L"Battery");
    if (percentKnown) {
        if (charging)
            tooltip = LocalizedFormat(L"Battery: {0}% (Charging)", {std::to_wstring(percent)});
        else if (status.ACLineStatus == 1)
            tooltip = LocalizedFormat(percent == 100 ? L"Battery: {0}% (Fully charged)"
                                                    : L"Battery: {0}% (Plugged in)", {std::to_wstring(percent)});
        else if (status.BatteryLifeTime != DWORD(-1)) {
            const auto minutes = status.BatteryLifeTime / 60;
            tooltip = LocalizedFormat(L"Battery: {0}% ({2} h {1} m remaining)",
                {std::to_wstring(percent), std::to_wstring(minutes % 60), std::to_wstring(minutes / 60)});
        } else {
            tooltip += L": " + label + L" (" + LocalizedText(L"On battery") + L")";
        }
    }
    if (saver && !charging)
        tooltip += L"\n\n" + LocalizedText(L"Energy saver is enabled");
    SetCachedTrayToolTip(g_batteryButton, g_batteryTooltipCache, tooltip);
    ApplyHoverBackgroundMetrics(g_batteryButton);
}

// Read the shell's own XAML metadata instead of calling private C++ methods
// or depending on build-specific object offsets. All reads run on the tray UI
// thread; the original controls are observed without moving their content.
static wf::IInspectable ReadTrayProperty(wf::IInspectable const& object, PCWSTR name) {
    if (!object) return nullptr;
    try {
        if (auto provider = object.try_as<wux::Data::ICustomPropertyProvider>()) {
            auto property = provider.GetCustomProperty(name);
            if (property && property.CanRead()) return property.GetValue(object);
        }
        if (!g_trayMetadataProvider) {
            auto module = GetModuleHandleW(L"SystemTray.dll");
            auto factoryFn = module ? reinterpret_cast<HRESULT(WINAPI*)(void*, void**)>(
                GetProcAddress(module, "DllGetActivationFactory")) : nullptr;
            if (!factoryFn) return nullptr;
            winrt::hstring typeName = L"SystemTray.XamlMetaDataProvider";
            wf::IActivationFactory factory{nullptr};
            winrt::check_hresult(factoryFn(winrt::get_abi(typeName), winrt::put_abi(factory)));
            g_trayMetadataProvider = factory.ActivateInstance<wf::IInspectable>()
                .as<wuxmk::IXamlMetadataProvider>();
        }
        auto type = g_trayMetadataProvider.GetXamlType(winrt::get_class_name(object));
        if (!type) return nullptr;
        auto member = type.GetMember(name);
        if (member) return member.GetValue(object);
    } catch (...) {}
    return nullptr;
}

static bool IsNativeNetworkModel(wf::IInspectable const& object, int depth = 0) {
    if (!object || depth > 3) return false;
    const auto name = winrt::get_class_name(object);
    if (name == L"SystemTray.NetworkSystemTrayIconDataModel" ||
        name == L"SystemTray.NetworkButton") return true;
    if (!std::wstring_view(name).starts_with(L"SystemTray.")) return false;
    for (auto property : {L"DataModel", L"ContentVM", L"ViewModel"}) {
        auto child = ReadTrayProperty(object, property);
        if (child && child != object && IsNativeNetworkModel(child, depth + 1)) return true;
    }
    return false;
}

static bool ResolveNativeNetworkGlyphs() {
    if (!g_trayControlCenterButton) return false;
    const bool dirty = g_nativeNetworkSourceDirty.exchange(false);
    if (g_nativeNetworkViewModel && !dirty) return true;
    // Re-walk only when Windows replaces the source model or its context.
    struct Candidate { wux::DependencyObject element; bool network; };
    std::vector<Candidate> stack{{g_trayControlCenterButton, false}};
    static int diagnosticCount = 0;
    while (!stack.empty()) {
        auto candidate = stack.back();
        stack.pop_back();
        if (auto element = candidate.element.try_as<wux::FrameworkElement>()) {
            if (IsInjectedElement(element)) continue;
            // The grouped root is deliberately hidden by this mod. Descendant
            // visibility still distinguishes inactive icon templates.
            if (element != g_trayControlCenterButton &&
                element.Visibility() == wux::Visibility::Collapsed) continue;
            const auto klass = winrt::get_class_name(element);
            candidate.network = candidate.network ||
                klass == L"SystemTray.NetworkButton" ||
                klass == L"SystemTray.NetworkIconContent";
            auto viewModel = ReadTrayProperty(element, L"ViewModel");
            auto context = element.DataContext();
            if (!viewModel) viewModel = context;
            candidate.network = candidate.network || IsNativeNetworkModel(viewModel) ||
                                IsNativeNetworkModel(context);
            const auto ownerViewModel = viewModel;
            if (viewModel && winrt::get_class_name(viewModel) != L"SystemTray.TextIconContentViewModel") {
                auto content = ReadTrayProperty(viewModel, L"ContentVM");
                if (content) viewModel = content;
            }
            if (viewModel && winrt::get_class_name(viewModel) == L"SystemTray.TextIconContentViewModel") {
                const bool network = candidate.network || IsNativeNetworkModel(viewModel) ||
                    IsNativeNetworkModel(context);
                if (diagnosticCount < 16) {
                    ++diagnosticCount;
                    Wh_Log(L"Native network candidate: %s#%s model=%s network=%d.",
                           klass.c_str(), element.Name().c_str(),
                           winrt::get_class_name(viewModel).c_str(), network);
                }
                if (network) {
                    auto base = ReadTrayProperty(viewModel, L"BaseText");
                    if (!base || winrt::unbox_value_or<winrt::hstring>(base, L"").empty()) continue;
                    {
                        RevokeEvents(g_nativeNetworkEventRevokers);
                        // Watch the owner as well: its ContentVM can change
                        // without notifying the previous text model.
                        std::vector<wf::IInspectable> models{viewModel};
                        if (ownerViewModel != viewModel) models.push_back(ownerViewModel);
                        for (auto const& model : models) {
                            if (auto changes = model.try_as<wux::Data::INotifyPropertyChanged>()) {
                                const bool owner = model == ownerViewModel && model != viewModel;
                                auto token = changes.PropertyChanged([owner](auto const&, auto const& args) {
                                    auto name = args.PropertyName();
                                    if (owner && (name.empty() || name == L"ContentVM" ||
                                                  name == L"ViewModel" || name == L"DataModel"))
                                        g_nativeNetworkSourceDirty = true;
                                    if (!g_unloading) PostTrayRefresh(false);
                                });
                                g_nativeNetworkEventRevokers.push_back([weak = winrt::make_weak(changes), token] {
                                    if (auto source = weak.get()) source.PropertyChanged(token);
                                });
                            }
                        }
                        auto contextToken = element.DataContextChanged([](auto const&, auto const&) {
                            g_nativeNetworkSourceDirty = true;
                            if (!g_unloading) PostTrayRefresh(false);
                        });
                        g_nativeNetworkEventRevokers.push_back([weak = winrt::make_weak(element), contextToken] {
                            if (auto source = weak.get()) source.DataContextChanged(contextToken);
                        });
                        g_nativeNetworkViewModel = viewModel;
                        Wh_Log(L"Native network glyph source selected: %s#%s.",
                               klass.c_str(), element.Name().c_str());
                    }
                    return true;
                }
            }
        }
        for (int i = wuxm::VisualTreeHelper::GetChildrenCount(candidate.element) - 1; i >= 0; --i)
            stack.push_back({wuxm::VisualTreeHelper::GetChild(candidate.element, i), candidate.network});
    }
    RevokeEvents(g_nativeNetworkEventRevokers);
    g_nativeNetworkViewModel = nullptr;
    if (diagnosticCount < 16) {
        ++diagnosticCount;
        Wh_Log(L"Native network model not available; using manual network glyphs.");
    }
    return false;
}

static bool TryApplyNativeNetworkGlyphs() {
    try {
        if (!g_networkIcon.primary || !ResolveNativeNetworkGlyphs()) return false;
        auto baseValue = ReadTrayProperty(g_nativeNetworkViewModel, L"BaseText");
        if (!baseValue) return false;
        const auto base = winrt::unbox_value_or<winrt::hstring>(baseValue, L"");
        if (base.empty()) return false;
        // Read all layers before updating so a failed read keeps the manual
        // fallback coherent. Empty underlays/overlays are valid native states.
        auto underlayValue = ReadTrayProperty(g_nativeNetworkViewModel, L"UnderlayText");
        auto overlayValue = ReadTrayProperty(g_nativeNetworkViewModel, L"OverlayText");
        if (!underlayValue || !overlayValue) return false;
        const auto underlay = winrt::unbox_value_or<winrt::hstring>(underlayValue, L"");
        const auto overlay = winrt::unbox_value_or<winrt::hstring>(overlayValue, L"");
        SetTrayGlyph(g_networkIcon.primary, base);
        SetTrayForeground(g_networkIcon.primary, MakeIconBrush());
        SetTrayGlyph(g_networkIcon.underlay, underlay);
        SetTrayForeground(g_networkIcon.underlay, MakeUnderlayBrush());
        SetTrayVisibility(g_networkIcon.underlay, underlay.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        SetTrayGlyph(g_networkIcon.overlay, overlay);
        SetTrayForeground(g_networkIcon.overlay, MakeIconBrush());
        SetTrayVisibility(g_networkIcon.overlay, overlay.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        if (!g_usingNativeNetworkGlyphs) Wh_Log(L"Network glyphs now follow native base/underlay/overlay text.");
        g_usingNativeNetworkGlyphs = true;
        return true;
    } catch (...) {
        Wh_Log(L"Native network glyph read failed: 0x%08X; using manual fallback.", winrt::to_hresult());
        g_nativeNetworkSourceDirty = true;
    }
    return false;
}

static bool IsNativeSoundModel(wf::IInspectable const& object, int depth = 0) {
    if (!object || depth > 3) return false;
    const auto name = winrt::get_class_name(object);
    if (name == L"SystemTray.VolumeSystemTrayIconDataModel" ||
        name == L"SystemTray.VolumeButton") return true;
    if (!std::wstring_view(name).starts_with(L"SystemTray.")) return false;
    for (auto property : {L"DataModel", L"ContentVM", L"ViewModel"}) {
        auto child = ReadTrayProperty(object, property);
        if (child && child != object && IsNativeSoundModel(child, depth + 1)) return true;
    }
    return false;
}

static bool ResolveNativeSoundGlyphs() {
    if (g_nativeSoundViewModel) return true;
    const auto now = GetTickCount64();
    if (!g_trayControlCenterButton || now < g_nextNativeSoundSearch) return false;
    g_nextNativeSoundSearch = now + 5000;
    struct Candidate { wux::DependencyObject element; bool sound; };
    std::vector<Candidate> stack{{g_trayControlCenterButton, false}};
    static int diagnosticCount = 0;
    while (!stack.empty()) {
        auto candidate = stack.back();
        stack.pop_back();
        if (auto element = candidate.element.try_as<wux::FrameworkElement>()) {
            if (IsInjectedElement(element)) continue;
            const auto klass = winrt::get_class_name(element);
            candidate.sound = candidate.sound || klass == L"SystemTray.VolumeButton";
            auto viewModel = ReadTrayProperty(element, L"ViewModel");
            auto context = element.DataContext();
            if (!viewModel) viewModel = context;
            if (viewModel && winrt::get_class_name(viewModel) != L"SystemTray.TextIconContentViewModel") {
                auto content = ReadTrayProperty(viewModel, L"ContentVM");
                if (content) viewModel = content;
            }
            if (viewModel && winrt::get_class_name(viewModel) == L"SystemTray.TextIconContentViewModel") {
                const bool sound = candidate.sound || IsNativeSoundModel(viewModel) ||
                    IsNativeSoundModel(context);
                if (diagnosticCount < 16) {
                    ++diagnosticCount;
                    Wh_Log(L"Native sound candidate: %s#%s model=%s sound=%d.",
                           klass.c_str(), element.Name().c_str(),
                           winrt::get_class_name(viewModel).c_str(), sound);
                }
                if (sound) {
                    auto base = ReadTrayProperty(viewModel, L"BaseText");
                    if (!base || winrt::unbox_value_or<winrt::hstring>(base, L"").empty()) continue;
                    if (auto changes = viewModel.try_as<wux::Data::INotifyPropertyChanged>()) {
                        auto token = changes.PropertyChanged([](auto const&, auto const&) {
                            // Post only a UI refresh. Do not enumerate adapters
                            // or touch XAML from the model's notification thread.
                            if (!g_unloading) PostTrayRefresh(false);
                        });
                        g_uiEventRevokers.push_back([weak = winrt::make_weak(changes), token] {
                            if (auto source = weak.get()) source.PropertyChanged(token);
                        });
                    }
                    g_nativeSoundViewModel = viewModel;
                    Wh_Log(L"Native sound glyph source selected: %s#%s.",
                           klass.c_str(), element.Name().c_str());
                    return true;
                }
            }
        }
        for (int i = wuxm::VisualTreeHelper::GetChildrenCount(candidate.element) - 1; i >= 0; --i)
            stack.push_back({wuxm::VisualTreeHelper::GetChild(candidate.element, i), candidate.sound});
    }
    if (diagnosticCount < 16) {
        ++diagnosticCount;
        Wh_Log(L"Native sound model not available; using manual sound glyphs.");
    }
    return false;
}

static bool TryApplyNativeSoundGlyphs() {
    try {
        if (!g_soundIcon.primary || !ResolveNativeSoundGlyphs()) return false;
        auto baseValue = ReadTrayProperty(g_nativeSoundViewModel, L"BaseText");
        if (!baseValue) return false;
        const auto base = winrt::unbox_value_or<winrt::hstring>(baseValue, L"");
        if (base.empty()) return false;
        // Read all layers before updating so a failed read keeps the manual
        // fallback coherent. Empty underlays/overlays are valid native states.
        auto underlayValue = ReadTrayProperty(g_nativeSoundViewModel, L"UnderlayText");
        auto overlayValue = ReadTrayProperty(g_nativeSoundViewModel, L"OverlayText");
        if (!underlayValue || !overlayValue) return false;
        const auto underlay = winrt::unbox_value_or<winrt::hstring>(underlayValue, L"");
        const auto overlay = winrt::unbox_value_or<winrt::hstring>(overlayValue, L"");
        SetTrayGlyph(g_soundIcon.primary, base);
        SetTrayForeground(g_soundIcon.primary, MakeIconBrush());
        SetTrayGlyph(g_soundIcon.underlay, underlay);
        SetTrayForeground(g_soundIcon.underlay, MakeUnderlayBrush());
        SetTrayVisibility(g_soundIcon.underlay, underlay.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        SetTrayGlyph(g_soundIcon.overlay, overlay);
        SetTrayForeground(g_soundIcon.overlay, MakeIconBrush());
        SetTrayVisibility(g_soundIcon.overlay, overlay.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        if (!g_usingNativeSoundGlyphs) Wh_Log(L"Sound glyphs now follow native base/underlay/overlay text.");
        g_usingNativeSoundGlyphs = true;
        return true;
    } catch (...) {
        Wh_Log(L"Native sound glyph read failed: 0x%08X; using manual fallback.", winrt::to_hresult());
    }
    return false;
}

static bool IsNativeBatteryModel(wf::IInspectable const& object, int depth = 0) {
    if (!object || depth > 3) return false;
    const auto name = winrt::get_class_name(object);
    if (name == L"SystemTray.PowerSystemTrayIconDataModel" ||
        name == L"SystemTray.BatteryIconContent") return true;
    if (!std::wstring_view(name).starts_with(L"SystemTray.")) return false;
    for (auto property : {L"DataModel", L"ContentVM", L"ViewModel"}) {
        auto child = ReadTrayProperty(object, property);
        if (child && child != object && IsNativeBatteryModel(child, depth + 1)) return true;
    }
    return false;
}

static void ApplyNativeBatteryFont() {
    if (g_settings.classicBatteryIcon) return;
    // Preserve the native packaged font reference instead of looking up only
    // the globally installed family name. Never move the native visual.
    if (g_trayControlCenterButton &&
        GetTickCount64() >= g_nextNativeBatteryFontSearch) {
        g_nextNativeBatteryFontSearch = GetTickCount64() + 5000;
        struct Candidate { wux::DependencyObject element; bool battery; };
        std::vector<Candidate> stack{{g_trayControlCenterButton, false}};
        while (!stack.empty()) {
            auto candidate = stack.back();
            stack.pop_back();
            auto element = candidate.element.try_as<wux::FrameworkElement>();
            if (element && IsInjectedElement(element)) continue;
            if (element && winrt::get_class_name(element) == L"SystemTray.BatteryIconContent")
                candidate.battery = true;
            if (candidate.battery) {
                wuxm::FontFamily font{nullptr};
                if (auto text = candidate.element.try_as<wuc::TextBlock>()) font = text.FontFamily();
                else if (auto icon = candidate.element.try_as<wuc::FontIcon>()) font = icon.FontFamily();
                if (font) {
                    std::wstring source(font.Source());
                    std::transform(source.begin(), source.end(), source.begin(),
                        [](wchar_t ch) { return static_cast<wchar_t>(towlower(ch)); });
                    if (source.find(L"sysbatt") != std::wstring::npos) {
                        const bool changed = !g_nativeBatteryFont ||
                            g_nativeBatteryFont.Source() != font.Source();
                        g_nativeBatteryFont = font;
                        if (element && element.ActualWidth() > 0 && element.ActualHeight() > 0) {
                            g_nativeBatteryGlyphWidth = element.ActualWidth();
                            g_nativeBatteryGlyphHeight = element.ActualHeight();
                            if (auto text = element.try_as<wuc::TextBlock>())
                                g_nativeBatteryGlyphFontSize = text.FontSize();
                            else if (auto icon = element.try_as<wuc::FontIcon>())
                                g_nativeBatteryGlyphFontSize = icon.FontSize();
                        }
                        if (changed) Wh_Log(L"Native battery font resource selected: %s", font.Source().c_str());
                    }
                }
            }
            for (int i = wuxm::VisualTreeHelper::GetChildrenCount(candidate.element) - 1; i >= 0; --i)
                stack.push_back({wuxm::VisualTreeHelper::GetChild(candidate.element, i), candidate.battery});
        }
    }
    if (g_nativeBatteryFont) {
        for (auto const& glyph : {g_batteryIcon.primary, g_batteryIcon.underlay, g_batteryIcon.overlay})
            if (glyph) {
                glyph.FontFamily(g_nativeBatteryFont);
                const double size = TrayGlyphSize(true);
                if (glyph.FontSize() != size) glyph.FontSize(size);
            }
        // FontIcon's natural advance can differ from the native TextBlock's
        // layout box. Reserve that native box so glyph ink cannot overlap %.
        if (g_batteryIcon.host && g_nativeBatteryGlyphFontSize > 0 &&
            std::isfinite(g_nativeBatteryGlyphWidth) && std::isfinite(g_nativeBatteryGlyphHeight)) {
            const double ratio = TrayGlyphSize(true) /
                g_nativeBatteryGlyphFontSize;
            const double width = g_nativeBatteryGlyphWidth * ratio;
            const double height = g_nativeBatteryGlyphHeight * ratio;
            if (g_batteryIcon.host.Width() != width) g_batteryIcon.host.Width(width);
            if (g_batteryIcon.host.Height() != height) g_batteryIcon.host.Height(height);
        }
    }
}

static bool ResolveNativeBatteryGlyphs() {
    if (g_nativeBatteryViewModel) return true;
    const auto now = GetTickCount64();
    if (!g_trayControlCenterButton || now < g_nextNativeBatterySearch) return false;
    g_nextNativeBatterySearch = now + 5000;
    struct Candidate { wux::DependencyObject element; bool battery; };
    std::vector<Candidate> stack{{g_trayControlCenterButton, false}};
    static int diagnosticCount = 0;
    while (!stack.empty()) {
        auto candidate = stack.back();
        stack.pop_back();
        if (auto element = candidate.element.try_as<wux::FrameworkElement>()) {
            if (IsInjectedElement(element)) continue;
            const auto klass = winrt::get_class_name(element);
            candidate.battery = candidate.battery || klass == L"SystemTray.BatteryIconContent";
            auto viewModel = ReadTrayProperty(element, L"ViewModel");
            auto context = element.DataContext();
            if (!viewModel) viewModel = context;
            if (viewModel && winrt::get_class_name(viewModel) != L"SystemTray.TextIconContentViewModel") {
                auto content = ReadTrayProperty(viewModel, L"ContentVM");
                if (content) viewModel = content;
            }
            if (viewModel && winrt::get_class_name(viewModel) == L"SystemTray.TextIconContentViewModel") {
                const bool battery = candidate.battery || IsNativeBatteryModel(viewModel) ||
                    IsNativeBatteryModel(context);
                if (diagnosticCount < 16) {
                    ++diagnosticCount;
                    Wh_Log(L"Native battery candidate: %s#%s model=%s battery=%d.",
                           klass.c_str(), element.Name().c_str(),
                           winrt::get_class_name(viewModel).c_str(), battery);
                }
                if (battery) {
                    auto base = ReadTrayProperty(viewModel, L"BaseText");
                    if (!base || winrt::unbox_value_or<winrt::hstring>(base, L"").empty()) continue;
                    if (auto changes = viewModel.try_as<wux::Data::INotifyPropertyChanged>()) {
                        auto token = changes.PropertyChanged([](auto const&, auto const&) {
                            // Post only a UI refresh. Do not query power status
                            // or touch XAML from the model's notification thread.
                            if (!g_unloading) PostTrayRefresh(false);
                        });
                        g_uiEventRevokers.push_back([weak = winrt::make_weak(changes), token] {
                            if (auto source = weak.get()) source.PropertyChanged(token);
                        });
                    }
                    g_nativeBatteryElement = winrt::make_weak(element);
                    g_nativeBatteryViewModel = viewModel;
                    Wh_Log(L"Native battery glyph source selected: %s#%s.",
                           klass.c_str(), element.Name().c_str());
                    return true;
                }
            }
        }
        for (int i = wuxm::VisualTreeHelper::GetChildrenCount(candidate.element) - 1; i >= 0; --i)
            stack.push_back({wuxm::VisualTreeHelper::GetChild(candidate.element, i), candidate.battery});
    }
    if (diagnosticCount < 16) {
        ++diagnosticCount;
        Wh_Log(L"Native battery model not available; using manual battery glyphs.");
    }
    return false;
}

static ClassicCharge ReadClassicCharge() {
    // The power flags do not distinguish a charge limit from a full battery.
    // Read the shell's warning and localized smart-charge status instead of
    // assuming that every machine at 80% has a charging limit.
    try {
        if (!ResolveNativeBatteryGlyphs()) return ClassicCharge::Normal;
        for (auto property : {L"BaseText", L"OverlayText"}) {
            auto value = ReadTrayProperty(g_nativeBatteryViewModel, property);
            if (!value) continue;
            const auto glyph = winrt::unbox_value_or<winrt::hstring>(value, L"");
            if (glyph.size() != 1) continue;
            const wchar_t code = glyph[0];
            if ((code >= 0xF849 && code <= 0xF851) ||
                (code >= 0xE413 && code <= 0xE41D)) return ClassicCharge::Slow;
            if ((code >= 0xE3C1 && code <= 0xE3CB) ||
                (code >= 0xE44A && code <= 0xE454)) return ClassicCharge::Smart;
        }
        auto element = g_nativeBatteryElement.get();
        for (int depth = 0; element && depth < 5 && element != g_trayControlCenterButton; ++depth) {
            std::wstring text(wuxa::AutomationProperties::GetName(element));
            text += wuxa::AutomationProperties::GetHelpText(element);
            auto tip = wuc::ToolTipService::GetToolTip(element);
            if (auto control = tip.try_as<wuc::ToolTip>()) tip = control.Content();
            if (auto block = tip.try_as<wuc::TextBlock>()) text += block.Text();
            else if (tip) text += winrt::unbox_value_or<winrt::hstring>(tip, L"");
            if (text.find(LocalizedText(L"Slow charger, use a higher-watt charger")) != std::wstring::npos)
                return ClassicCharge::Slow;
            if (text.find(LocalizedText(L"Smart charging on")) != std::wstring::npos ||
                text.find(LocalizedText(L"Fully smart charged")) != std::wstring::npos)
                return ClassicCharge::Smart;
            element = wuxm::VisualTreeHelper::GetParent(element).try_as<wux::FrameworkElement>();
        }
    } catch (...) {}
    return ClassicCharge::Normal;
}

static bool TryApplyNativeBatteryGlyphs(wuxm::Brush const& fill) {
    try {
        if (!g_batteryIcon.primary || !ResolveNativeBatteryGlyphs()) return false;
        auto baseValue = ReadTrayProperty(g_nativeBatteryViewModel, L"BaseText");
        if (!baseValue) return false;
        const auto base = winrt::unbox_value_or<winrt::hstring>(baseValue, L"");
        if (base.empty()) return false;
        // Read all layers before updating so a failed read keeps the manual
        // fallback coherent. Empty underlays/overlays are valid native states.
        auto underlayValue = ReadTrayProperty(g_nativeBatteryViewModel, L"UnderlayText");
        auto overlayValue = ReadTrayProperty(g_nativeBatteryViewModel, L"OverlayText");
        if (!underlayValue || !overlayValue) return false;
        const auto underlay = winrt::unbox_value_or<winrt::hstring>(underlayValue, L"");
        const auto overlay = winrt::unbox_value_or<winrt::hstring>(overlayValue, L"");
        SetTrayGlyph(g_batteryIcon.primary, base);
        SetTrayForeground(g_batteryIcon.primary, MakeIconBrush());
        SetTrayGlyph(g_batteryIcon.underlay, underlay);
        SetTrayForeground(g_batteryIcon.underlay, MakeUnderlayBrush());
        SetTrayVisibility(g_batteryIcon.underlay, underlay.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        SetTrayGlyph(g_batteryIcon.overlay, overlay);
        // Keep charging/low-battery colors when Windows does not expose an override.
        auto overlayBrush = ReadTrayProperty(g_nativeBatteryViewModel,
            L"IconOverlayForegroundOverride").try_as<wuxm::Brush>();
        SetTrayForeground(g_batteryIcon.overlay, overlayBrush ? overlayBrush : fill);
        SetTrayVisibility(g_batteryIcon.overlay, overlay.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        if (!g_usingNativeBatteryGlyphs) Wh_Log(L"Battery glyphs now follow native base/underlay/overlay text.");
        g_usingNativeBatteryGlyphs = true;
        return true;
    } catch (...) {
        Wh_Log(L"Native battery glyph read failed: 0x%08X; using manual fallback.", winrt::to_hresult());
    }
    return false;
}

static void ApplyTrayGlyphSizes() {
    const double size = TrayGlyphSize();
    static double previousWidth = 0, previousHeight = 0;
    const double width = TrayButtonWidth(), height = TrayButtonHeight();
    if (previousWidth != width || previousHeight != height) {
        previousWidth = width;
        previousHeight = height;
        for (auto const& button : {g_bluetoothButton, g_networkButton, g_soundButton,
                                    g_batteryButton, g_compactGroupedButton}) {
            ApplyTrayButtonMetrics(button);
            ApplyHoverBackgroundMetrics(button);
        }
        for (auto const& button : g_extraButtons) {
            ApplyTrayButtonMetrics(button);
            ApplyHoverBackgroundMetrics(button);
        }
    }
    const auto apply = [size](IconLayers const& icon) {
        for (auto const& glyph : {icon.primary, icon.underlay, icon.overlay})
            if (glyph && glyph.FontSize() != size) glyph.FontSize(size);
        if (icon.host) {
            if (icon.host.Width() != size) icon.host.Width(size);
            if (icon.host.Height() != size) icon.host.Height(size);
        }
    };
    for (auto const& icon : {g_bluetoothIcon, g_networkIcon, g_soundIcon,
                             g_compactGroupedIcon}) apply(icon);
    for (auto const& icon : g_extraIcons) apply(icon);
    const double batterySize = TrayGlyphSize(true);
    for (auto const& glyph : {g_batteryIcon.primary, g_batteryIcon.underlay,
                              g_batteryIcon.overlay})
        if (glyph && glyph.FontSize() != batterySize) glyph.FontSize(batterySize);
}

static void UpdateDynamicXamlIcons() {
    static bool updating = false;
    // COM calls can pump a queued refresh while the taskbar ASTA is busy.
    // Never re-enter XAML mutation partway through an earlier update.
    if (updating) return;
    struct ResetUpdating { bool& value; ~ResetUpdating() { value = false; } } reset{updating};
    updating = true;
    try {
        g_liveNativeTrayGlyphSize = g_settings.trayIconSizeMode == L"dynamic"
            ? ReadVisibleNativeTrayGlyphSize() : 0;
        ApplyTrayGlyphSizes();
        UpdateSeparateBatteryButton();
        RefreshBatteryMenuItems();
        RefreshEmbeddedBatteryFlyout();
        EnsureTrayReorder();
        RefreshTrayCheckedStates();
        auto primaryBrush = MakeIconBrush();
        auto underlayBrush = MakeUnderlayBrush();
        const double underlayOpacity = NativeTrayUnderlayOpacity();
        for (auto const& icon : {g_networkIcon, g_soundIcon, g_batteryIcon,
                                 g_compactGroupedIcon})
            SetTrayOpacity(icon.underlay, underlayOpacity);
        if (g_compactGroupedIcon.primary)
            SetTrayForeground(g_compactGroupedIcon.primary, primaryBrush);
        if (g_compactGroupedIcon.underlay)
            SetTrayForeground(g_compactGroupedIcon.underlay, underlayBrush);
        if (g_compactGroupedIcon.overlay)
            SetTrayForeground(g_compactGroupedIcon.overlay, primaryBrush);
        for (auto const& icon : g_extraIcons)
            SetTrayForeground(icon.primary, primaryBrush);
        const StatusSnapshot snapshot = GetStatusSnapshot();
        if (g_extraButtons[0]) {
            // Keep the existing XAML element and arranged position. Its Auto
            // column uses no space when collapsed; hotplug can reveal it
            // without rebuilding the tray or affecting the native Win+P.
            const bool showProject = ShouldShowProjectButton(g_settings.showProjectButton,
                g_settings.hideProjectWhenSingleMonitor, snapshot.projectTargets);
            SetTrayVisibility(g_extraButtons[0], showProject
                ? wux::Visibility::Visible : wux::Visibility::Collapsed);
            SetCachedTrayToolTip(g_extraButtons[0], g_projectTooltipCache,
                LocalizedText(L"Project") + L"\n\n" + ProjectModeName(snapshot.projectTopology));
        }
        if (g_compactGroupedButton)
            SetCachedTrayToolTip(g_compactGroupedButton, g_controlCenterTooltipCache,
                                 LocalizedText(L"Control Center"));
        if (g_extraButtons[1])
            SetCachedTrayToolTip(g_extraButtons[1], g_castTooltipCache, LocalizedText(L"Cast"));

        if (g_bluetoothIcon.primary) {
            const bool bluetoothAvailable = snapshot.bluetoothAvailable;
            if (g_bluetoothButton) {
                SetTrayVisibility(g_bluetoothButton, wux::Visibility::Visible);
                SetTrayOpacity(g_bluetoothButton, 1.0);
            }
            SetTrayVisibility(g_bluetoothIcon.primary, wux::Visibility::Visible);
            SetTrayOpacity(g_bluetoothIcon.primary,
                (bluetoothAvailable || !g_settings.changeBluetoothGlyphWhenDisabled) ? 1.0 : underlayOpacity);
            // Keep the Bluetooth glyph visible when disabled; the overlay is
            // responsible for marking the unavailable state.
            SetTrayGlyph(g_bluetoothIcon.primary, L"\xE702");
            SetTrayForeground(g_bluetoothIcon.primary, (bluetoothAvailable || !g_settings.changeBluetoothGlyphWhenDisabled)
                                                   ? primaryBrush
                                                   : underlayBrush);
            SetCachedTrayToolTip(
                g_bluetoothButton, g_bluetoothTooltipCache,
                GetBluetoothTooltip(bluetoothAvailable));
            if (g_bluetoothIcon.underlay) {
                SetTrayVisibility(g_bluetoothIcon.underlay, wux::Visibility::Collapsed);
            }
            if (g_bluetoothIcon.overlay) {
                SetTrayGlyph(g_bluetoothIcon.overlay, L"\xE871");
                g_bluetoothIcon.overlay.FontFamily(
                    wuxm::FontFamily(L"Segoe Fluent Icons"));
                g_bluetoothIcon.overlay.FontSize(TrayGlyphSize());
                g_bluetoothIcon.overlay.FontWeight({400});
                SetTrayForeground(g_bluetoothIcon.overlay, primaryBrush);
                SetTrayVisibility(g_bluetoothIcon.overlay,
                    (bluetoothAvailable || !g_settings.changeBluetoothGlyphWhenDisabled) ? wux::Visibility::Collapsed
                                       : wux::Visibility::Visible);
            }
        }

        if (g_networkIcon.primary) {
            NetworkState const& state = snapshot.network;
            if (state.kind != NetworkKind::WifiConnecting ||
                g_displayNetworkState.kind != NetworkKind::WifiConnecting) {
                g_wifiConnectingFrame = 0;
            }
            g_displayNetworkState = state;
            SetCachedTrayToolTip(g_networkButton, g_networkTooltipCache,
                                 GetNetworkTooltip(state));
            if (!TryApplyNativeNetworkGlyphs()) {
                g_usingNativeNetworkGlyphs = false;
                SetTrayGlyph(g_networkIcon.primary, GetNetworkGlyph(state));
                SetTrayForeground(g_networkIcon.primary, primaryBrush);
                if (g_networkIcon.underlay) {
                    SetTrayGlyph(g_networkIcon.underlay, L"\xE701");
                    SetTrayForeground(g_networkIcon.underlay, underlayBrush);
                    SetTrayVisibility(g_networkIcon.underlay,
                        state.kind == NetworkKind::Wifi ||
                                state.kind == NetworkKind::WifiConnecting
                            ? wux::Visibility::Visible
                            : wux::Visibility::Collapsed);
                }
                if (g_networkIcon.overlay) {
                    SetTrayVisibility(g_networkIcon.overlay, wux::Visibility::Collapsed);
                }
            }
        }

        if (g_soundIcon.primary) {
            SoundState const& state = snapshot.sound;
            UpdateSoundPercentage(state);
            const bool useOutputDeviceGlyph =
                g_settings.soundIconFollowsOutputDevice && state.available && !state.muted;
            SetCachedTrayToolTip(g_soundButton, g_soundTooltipCache,
                                 GetSoundTooltip(state));
            if (useOutputDeviceGlyph || !TryApplyNativeSoundGlyphs()) {
                g_usingNativeSoundGlyphs = false;
                SetTrayGlyph(g_soundIcon.primary, useOutputDeviceGlyph
                                          ? GetSoundOutputDeviceGlyph(state)
                                          : GetSoundGlyph(state));
                SetTrayForeground(g_soundIcon.primary, primaryBrush);
                if (g_soundIcon.underlay) {
                    SetTrayGlyph(g_soundIcon.underlay, L"\xEBC5");
                    SetTrayForeground(g_soundIcon.underlay, underlayBrush);
                    SetTrayVisibility(g_soundIcon.underlay,
                        state.available && !state.muted && !useOutputDeviceGlyph
                            ? wux::Visibility::Visible
                            : wux::Visibility::Collapsed);
                }
                if (g_soundIcon.overlay) {
                    SetTrayGlyph(g_soundIcon.overlay, L"\xE74F");
                    SetTrayForeground(g_soundIcon.overlay, primaryBrush);
                    SetTrayVisibility(g_soundIcon.overlay, wux::Visibility::Collapsed);
                }
            }
        }
        UpdateTimerCadence();
    } catch (...) {
        Wh_Log(L"UpdateDynamicXamlIcons error: 0x%08X", winrt::to_hresult());
    }
}

// Workers post native messages only; all XAML work stays on the owning thread.
static SRWLOCK g_refreshLock = SRWLOCK_INIT;
static HWND g_refreshWindow = nullptr;
static bool g_refreshClassRegistered = false;
static unsigned g_refreshPending = 0;
// Protect status-thread publication and refresh-event lifetime. Never join a
// thread while holding this lock: its notification callbacks can acquire it.
static SRWLOCK g_statusEventsLock = SRWLOCK_INIT;
static std::atomic<HANDLE> g_statusRefreshEvent{nullptr};
static std::atomic<unsigned> g_statusRefreshReasons{0};
static constexpr UINT kRefreshMessage = WM_APP + 164;
static constexpr UINT kDestroyRefreshWindowMessage = kRefreshMessage + 2;
static constexpr UINT kRebuildButtonsMessage = kRefreshMessage + 3;
static constexpr UINT kTrayHotkeyMessage = kRefreshMessage + 4;
static constexpr UINT kTrayCheckedStateMessage=kRefreshMessage+6;
static std::atomic<bool> g_trayCheckedStatePending{false};
static void RequestTrayCheckedRefresh() {
    if(g_unloading || g_trayCheckedStatePending.exchange(true))return;
    AcquireSRWLockShared(&g_refreshLock);
    if(g_unloading || !g_refreshWindow || !PostMessageW(g_refreshWindow,kTrayCheckedStateMessage,0,0))g_trayCheckedStatePending=false;
    ReleaseSRWLockShared(&g_refreshLock);
}
// Battery Flyout footer: WM_APP + 169, wParam = its HWND.

// Read-only state used by both the tray icon and the compact flyout.
// The reply is 0 for unavailable, 1 for off, and 2 for on.



static constexpr UINT_PTR kProjectTargetsSettleTimer = 3;
static void ActivateTrayHotkey(size_t index);
static void StartTrayHotkeys();
static void StopTrayHotkeys();
static constexpr PCWSTR kRefreshWindowClass = L"SeparateSystemTrayIcons.Refresh";

static void PostTrayRefresh(bool radiosChanged) {
    AcquireSRWLockExclusive(&g_refreshLock);
    if (!g_unloading && g_refreshWindow) {
        const bool alreadyQueued = g_refreshPending != 0;
        g_refreshPending |= radiosChanged ? 3u : 1u;
        if (!alreadyQueued && !PostMessageW(g_refreshWindow, kRefreshMessage, 0, 0))
            g_refreshPending = 0;
    }
    ReleaseSRWLockExclusive(&g_refreshLock);
}

static void RequestTrayRefresh(unsigned reasons) {
    // Status callbacks can run on arbitrary threads. Signal the collector and
    // keep the current snapshot painted until the replacement is ready.
    AcquireSRWLockShared(&g_statusEventsLock);
    if (!g_unloading) {
        g_statusRefreshReasons.fetch_or(reasons);
        if (HANDLE refreshEvent = g_statusRefreshEvent.load())
            SetEvent(refreshEvent);
    }
    ReleaseSRWLockShared(&g_statusEventsLock);
    PostTrayRefresh((reasons & RefreshRadios) != 0);
}

static void RefreshBluetoothTooltipOnly() {
    if (!g_bluetoothButton) return;
    SetCachedTrayToolTip(g_bluetoothButton, g_bluetoothTooltipCache,
                        GetBluetoothTooltip(GetStatusSnapshot().bluetoothAvailable));
}

static void RequestBluetoothTooltipRefresh() {
    if (g_unloading || !g_refreshWindow || !g_settings.showConnectedDevicesInTooltip) return;
    if (!g_btQueries[0] && (g_btQueryInvalidated || !g_btQueryTick ||
                          GetTickCount64() - g_btQueryTick >= 30000)) {
        g_btQueryRequested = true;
        RefreshBluetoothTooltipOnly();
    }
    if (g_btQueries[0]) SetTimer(g_refreshWindow, 2, 250, nullptr);
}

static LRESULT CALLBACK TrayRefreshWindowProc(HWND hwnd, UINT message,
                                             WPARAM wp, LPARAM lp) {
    if(message==kTrayCheckedStateMessage) {
        g_trayCheckedStatePending=false;
        if(!g_unloading)RefreshTrayCheckedStates();
        return 0;
    }
    if (message == kTrayHotkeyMessage) {
        if (!g_unloading && wp < kTrayHotkeyCount && g_trayHotkeys[wp].load())
            ActivateTrayHotkey(static_cast<size_t>(wp));
        return 0;
    }
    if (message == kRebuildButtonsMessage) {
        if (!g_unloading) ApplyXamlButtons();
        return 0;
    }
    if (message == WM_NCDESTROY) {
        // Runs on the window/hook owner thread, including thread shutdown.
        AcquireSRWLockExclusive(&g_refreshLock);
        const bool current = g_refreshWindow == hwnd;
        if (current) {
            g_refreshWindow = nullptr;
            g_refreshPending = 0;
        }
        ReleaseSRWLockExclusive(&g_refreshLock);
        if(current){StopFlyoutVisibilityEvents();g_trayCheckedStatePending=false;}
        if (current && g_foregroundEventHook) {
            UnhookWinEvent(g_foregroundEventHook);
            g_foregroundEventHook = nullptr;
        }
    }
    if (message == kRefreshMessage + 1) {
        Wh_Log(L"Status event subscriptions ready: 0x%X", static_cast<unsigned>(wp));
        return 0;
    }
    if (message == kDestroyRefreshWindowMessage) {
        // This window belongs to the XAML owner thread, even when the taskbar
        // HWND has disappeared. Complete teardown before acknowledging unload.
        RemoveXamlButtons();
        return 1;
    }
    if (message == WM_POWERBROADCAST) {
        if (wp == PBT_POWERSETTINGCHANGE) {
            auto* setting = reinterpret_cast<POWERBROADCAST_SETTING*>(lp);
            if (setting) {
                const bool modern = IsEqualGUID(setting->PowerSetting, kEnergySaverStatus);
                const bool legacy = IsEqualGUID(setting->PowerSetting, kPowerSavingStatus);
                if ((modern || legacy) && setting->DataLength == sizeof(DWORD)) {
                    DWORD value = 0;
                    memcpy(&value, setting->Data, sizeof(value));
                    if (modern) g_modernEnergySaverStatusSeen.store(true);
                    // Modern Energy saver also operates on AC. Do not let
                    // the legacy battery-only status overwrite its report.
                    if (modern || !g_modernEnergySaverStatusSeen.load()) {
                        g_energySaverActive.store(value != 0 ? 1 : 0);
                        Wh_Log(L"Energy saver active state: %u (%s notification).",
                               value, modern ? L"modern" : L"legacy");
                        PostTrayRefresh(false);
                    }
                }
            }
        }
        RequestTrayRefresh(RefreshPower);
        return TRUE;
    }
    if (message == WM_SETTINGCHANGE) {
        RequestTrayRefresh(RefreshAll);
        return 0;
    }
    if (message == WM_DEVICECHANGE || message == WM_DISPLAYCHANGE) {
        const unsigned project = g_watchProjectTargets.load() ? RefreshProjectTargets : 0;
        unsigned reasons = RefreshDisplay | project;
        if (message == WM_DEVICECHANGE)
            reasons |= RefreshRadios | RefreshNetwork | RefreshAudio | RefreshAudioDevices;
        RequestTrayRefresh(reasons);
        if (project) SetTimer(hwnd, kProjectTargetsSettleTimer, 350, nullptr);
        return message == WM_DEVICECHANGE ? TRUE : 0;
    }
    if (message == WM_TIMER && wp == kProjectTargetsSettleTimer) {
        // Device removal/arrival may precede the settled DisplayConfig paths.
        KillTimer(hwnd, kProjectTargetsSettleTimer);
        if (g_watchProjectTargets.load()) RequestTrayRefresh(RefreshDisplay | RefreshProjectTargets);
        return 0;
    }
    if (message == WM_TIMER && wp == 2) {
        if (g_unloading || GetTickCount64() - g_btQueryTick >= 10000) {
            for (auto& query : g_btQueries) {
                if (query) { try { query.Cancel(); } catch (...) {} }
                query = nullptr;
            }
            g_btQueryRequested = false;
            g_btQueryInvalidated = true;
        } else {
            // Poll only this requested tooltip, not every tray glyph and API.
            RefreshBluetoothTooltipOnly();
        }
        if (!g_btQueries[0]) KillTimer(hwnd, 2);
        return 0;
    }
    if (message == kRefreshMessage || (message == WM_TIMER && wp == 1)) {
        KillTimer(hwnd, 1);
        AcquireSRWLockExclusive(&g_refreshLock);
        const unsigned pending = g_refreshPending;
        g_refreshPending = 0;
        ReleaseSRWLockExclusive(&g_refreshLock);
        if (g_unloading) return 0;
        if (pending & 2) {
            g_airplaneModeState.store(-1);
            // Let an in-flight query finish, then collect the invalidated state.
            // Repeated notifications must not continually cancel its results.
            g_btQueryInvalidated = true;
        }
        RefreshAirplaneModeAsync();
        UpdateDynamicXamlIcons();
        // One follow-up allows Windows' asynchronous state propagation to settle.
        if (message == kRefreshMessage) SetTimer(hwnd, 1, 150, nullptr);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}

static HMODULE GetModModule() {
    HMODULE owner = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<PCWSTR>(&TrayRefreshWindowProc), &owner)) {
        Wh_Log(L"Cannot resolve refresh window module: %lu", GetLastError());
    }
    return owner;
}

static bool IsTrayRefreshWindow(HWND hwnd, HMODULE owner) {
    return owner && hwnd && IsWindow(hwnd) &&
        reinterpret_cast<HMODULE>(GetClassLongPtrW(hwnd, GCLP_HMODULE)) == owner &&
        reinterpret_cast<WNDPROC>(GetClassLongPtrW(hwnd, GCLP_WNDPROC)) == TrayRefreshWindowProc;
}

static void EnsureTrayRefreshWindow() {
    if (g_unloading) return;
    const HMODULE owner = GetModModule();
    if (!owner || IsTrayRefreshWindow(g_refreshWindow, owner)) return;
    // The collector's power/device subscriptions target its original HWND.
    // Retire it off the UI thread; startup waits for its cleanup to finish.
    StopStatusEventsAsync();
    AcquireSRWLockExclusive(&g_refreshLock);
    g_refreshWindow = nullptr;
    g_refreshPending = 0;
    ReleaseSRWLockExclusive(&g_refreshLock);
    if (!g_refreshClassRegistered) {
        WNDCLASSW cls{};
        cls.lpfnWndProc = TrayRefreshWindowProc;
        cls.hInstance = owner;
        cls.lpszClassName = kRefreshWindowClass;
        if (!RegisterClassW(&cls)) {
            Wh_Log(L"Refresh window class registration failed: %lu", GetLastError());
            return;
        }
        g_refreshClassRegistered = true;
    }
    // A hidden top-level window receives display-change broadcasts; a
    // message-only window would miss projection-mode changes.
    HWND hwnd = CreateWindowExW(0, kRefreshWindowClass, L"", 0, 0, 0, 0, 0,
                                nullptr, nullptr, owner, nullptr);
    if (!hwnd) {
        Wh_Log(L"Refresh window creation failed: %lu", GetLastError());
        if (UnregisterClassW(kRefreshWindowClass, owner))
            g_refreshClassRegistered = false;
        return;
    }
    AcquireSRWLockExclusive(&g_refreshLock);
    g_refreshWindow = hwnd;
    ReleaseSRWLockExclusive(&g_refreshLock);
    if (HasTrayHotkeys()) StartTrayHotkeys();
    g_foregroundEventHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        TrayFlyoutForegroundChanged, 0, 0,
        WINEVENT_OUTOFCONTEXT);
    StopFlyoutVisibilityEvents();
    g_flyoutVisibilityEventHook=SetWinEventHook(EVENT_OBJECT_DESTROY,EVENT_OBJECT_HIDE,nullptr,
        TrayFlyoutVisibilityChanged,0,0,WINEVENT_OUTOFCONTEXT);
    g_flyoutCloakEventHook=SetWinEventHook(0x8017 /* EVENT_OBJECT_CLOAKED */,0x8018 /* EVENT_OBJECT_UNCLOAKED */,nullptr,
        TrayFlyoutVisibilityChanged,0,0,WINEVENT_OUTOFCONTEXT);
    RequestTrayCheckedRefresh();
    if (hwnd) StartStatusEvents(hwnd);
}

static void DestroyTrayRefreshWindow() {
    StopFlyoutVisibilityEvents();
    g_trayCheckedStatePending=false;
    if (g_foregroundEventHook) {
        UnhookWinEvent(g_foregroundEventHook);
        g_foregroundEventHook = nullptr;
    }
    AcquireSRWLockExclusive(&g_refreshLock);
    HWND hwnd = g_refreshWindow;
    g_refreshWindow = nullptr;
    g_refreshPending = 0;
    ReleaseSRWLockExclusive(&g_refreshLock);
    const HMODULE owner = GetModModule();
    if (IsTrayRefreshWindow(hwnd, owner)) {
        KillTimer(hwnd, 1);
        KillTimer(hwnd, 2);
        KillTimer(hwnd, kProjectTargetsSettleTimer);
        if (!DestroyWindow(hwnd))
            Wh_Log(L"Refresh window destruction failed: %lu", GetLastError());
    }
    // The HWND can already be gone; the class still belongs to this module.
    if (owner && g_refreshClassRegistered) {
        if (UnregisterClassW(kRefreshWindowClass, owner)) {
            g_refreshClassRegistered = false;
            return;
        }
        const DWORD error = GetLastError();
        if (error != ERROR_CLASS_DOES_NOT_EXIST)
            Wh_Log(L"Refresh window class cleanup failed: %lu", error);
    }
}

struct AudioStatusObserver : winrt::implements<AudioStatusObserver,
        IMMNotificationClient, IAudioEndpointVolumeCallback> {
    HANDLE changed = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    ~AudioStatusObserver() { if (changed) CloseHandle(changed); }
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override {
        RequestTrayRefresh(RefreshAudio); return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole, LPCWSTR) override {
        if (flow == eRender) SetEvent(changed);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { SetEvent(changed); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { SetEvent(changed); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { SetEvent(changed); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        RequestTrayRefresh(RefreshAudio | RefreshAudioDevices); return S_OK;
    }
};

static void WINAPI NetworkInterfaceChanged(void*, PMIB_IPINTERFACE_ROW, MIB_NOTIFICATION_TYPE) {
    RequestTrayRefresh(RefreshNetwork);
}
static void WINAPI WirelessStatusChanged(PWLAN_NOTIFICATION_DATA, void*) {
    RequestTrayRefresh(RefreshNetwork);
}

struct StatusEventWork {
    HWND window;
    HANDLE stop;
    HANDLE refresh;
};
static HANDLE g_statusEventStop = nullptr;
static HANDLE g_statusEventThread = nullptr;
// Protected by g_statusEventsLock. Only the latest replacement is started,
// after the retiring collector has stopped touching shared status caches.
static bool g_statusEventsStopping = false;
static HWND g_statusRestartWindow = nullptr;
static HANDLE g_statusCleanupThread = nullptr;

static DWORD WINAPI StatusEventThread(void* parameter) {
    const auto work = *static_cast<StatusEventWork*>(parameter);
    delete static_cast<StatusEventWork*>(parameter);
    {
    const HRESULT initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HANDLE ipNotification = nullptr, wlan = nullptr;
    HKEY keys[3]{};
    HANDLE keyEvents[3]{CreateEventW(nullptr, FALSE, FALSE, nullptr),
                        CreateEventW(nullptr, FALSE, FALSE, nullptr),
                        CreateEventW(nullptr, FALSE, FALSE, nullptr)};
    HPOWERNOTIFY power[4]{};
    // Receive monitor arrivals even if the desktop stays in PC screen only.
    constexpr GUID monitorInterface{0xe6f07b5f, 0xee97, 0x4a90,
        {0xb0,0x76,0x33,0xf5,0x7b,0xf4,0xea,0xa7}};
    DEV_BROADCAST_DEVICEINTERFACE_W displayFilter{};
    displayFilter.dbcc_size = sizeof(displayFilter);
    displayFilter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
    displayFilter.dbcc_classguid = monitorInterface;
    auto displayNotification = RegisterDeviceNotificationW(
        work.window, &displayFilter, DEVICE_NOTIFY_WINDOW_HANDLE);
    std::vector<std::pair<HANDLE, HDEVNOTIFY>> radios;
    struct RadioStateSubscription {
        wdr::Radio radio;
        wdr::Radio::StateChanged_revoker changed;
    };
    // Keep event sources alive and revoke before releasing them/COM on exit.
    std::vector<RadioStateSubscription> radioStates;
    winrt::com_ptr<IMMDeviceEnumerator> enumerator;
    winrt::com_ptr<IAudioEndpointVolume> volume;
    auto observer = winrt::make_self<AudioStatusObserver>();
    bool audioRegistered = false;
    unsigned sources = 0;
    auto bindVolume = [&] {
        if (volume) {
            volume->UnregisterControlChangeNotify(observer.get());
            volume = nullptr;
        }
        if (enumerator) {
            winrt::com_ptr<IMMDevice> endpoint;
            if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole, endpoint.put())) &&
                SUCCEEDED(endpoint->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                    nullptr, volume.put_void()))) {
                if (FAILED(volume->RegisterControlChangeNotify(observer.get()))) volume = nullptr;
            }
        }
    };
    auto bindRadios = [&] {
        try {
            std::vector<RadioStateSubscription> next;
            for (auto const& radio : wdr::Radio::GetRadiosAsync().get()) {
                if (radio.Kind() != wdr::RadioKind::Bluetooth) continue;
                auto changed = radio.StateChanged(winrt::auto_revoke,
                    [](wdr::Radio const&, wf::IInspectable const&) {
                        // Device arrival can precede the transition to On.
                        // Collect again when the actual radio state changes.
                        RequestTrayRefresh(RefreshRadios);
                    });
                next.push_back({radio, std::move(changed)});
            }
            radioStates.swap(next);
        } catch (...) {
            // Keep existing subscriptions if an adapter enumeration fails.
            Wh_Log(L"Bluetooth state subscription failed: 0x%08X", winrt::to_hresult());
        }
        for (auto [handle, notification] : radios) {
            if (notification) UnregisterDeviceNotification(notification);
            CloseHandle(handle);
        }
        radios.clear();
        BLUETOOTH_FIND_RADIO_PARAMS params{sizeof(params)};
        HANDLE radio = nullptr;
        if (auto find = BluetoothFindFirstRadio(&params, &radio)) {
            do {
                DEV_BROADCAST_HANDLE filter{};
                filter.dbch_size = sizeof(filter);
                filter.dbch_devicetype = DBT_DEVTYP_HANDLE;
                filter.dbch_handle = radio;
                radios.emplace_back(radio, RegisterDeviceNotificationW(work.window,
                    &filter, DEVICE_NOTIFY_WINDOW_HANDLE));
            } while (BluetoothFindNextRadio(find, &radio));
            BluetoothFindRadioClose(find);
        }
    };
    if (SUCCEEDED(initialized)) {
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
            __uuidof(IMMDeviceEnumerator), enumerator.put_void()))) {
            audioRegistered = SUCCEEDED(enumerator->RegisterEndpointNotificationCallback(observer.get()));
            bindVolume();
        }
    }
    if (audioRegistered) sources |= 1;
    if (volume) sources |= 2;
    if (NotifyIpInterfaceChange(AF_UNSPEC, NetworkInterfaceChanged, nullptr, FALSE, &ipNotification) == NO_ERROR)
        sources |= 4;
    DWORD version = 0;
    if (WlanOpenHandle(2, nullptr, &version, &wlan) == ERROR_SUCCESS &&
        WlanRegisterNotification(wlan, WLAN_NOTIFICATION_SOURCE_ACM | WLAN_NOTIFICATION_SOURCE_MSM,
            TRUE, WirelessStatusChanged, nullptr, nullptr, nullptr) == ERROR_SUCCESS) sources |= 8;
    power[0] = RegisterPowerSettingNotification(work.window, &GUID_ACDC_POWER_SOURCE, DEVICE_NOTIFY_WINDOW_HANDLE);
    power[1] = RegisterPowerSettingNotification(work.window, &GUID_BATTERY_PERCENTAGE_REMAINING, DEVICE_NOTIFY_WINDOW_HANDLE);
    power[2] = RegisterPowerSettingNotification(work.window, &kPowerSavingStatus, DEVICE_NOTIFY_WINDOW_HANDLE);
    power[3] = RegisterPowerSettingNotification(work.window, &kEnergySaverStatus, DEVICE_NOTIFY_WINDOW_HANDLE);
    if (power[0] && power[1]) sources |= 16;
    bindRadios();
    for (auto [handle, notification] : radios) if (notification) sources |= 32;
    RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
        0, KEY_NOTIFY, &keys[0]);
    RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Power",
        0, KEY_NOTIFY, &keys[1]);
    RegOpenKeyExW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        0, KEY_NOTIFY, &keys[2]);
    auto armKey = [&](int i) {
        if (keys[i] && keyEvents[i])
            RegNotifyChangeKeyValue(keys[i], TRUE, REG_NOTIFY_CHANGE_LAST_SET, keyEvents[i], TRUE);
    };
    armKey(0); armKey(1); armKey(2);
    if (keys[0] && keys[1]) sources |= 64;
    PostMessageW(work.window, kRefreshMessage + 1, sources, 0);
    RefreshStatusSnapshot(RefreshAll | RefreshProjectTargets);
    PostTrayRefresh(false);
    ULONGLONG lastRecovery = GetTickCount64();
    if (observer->changed && keyEvents[0] && keyEvents[1] && keyEvents[2]) {
        HANDLE waits[]{work.stop, work.refresh, observer->changed,
                       keyEvents[0], keyEvents[1], keyEvents[2]};
        while (true) {
            const ULONGLONG elapsed = GetTickCount64() - lastRecovery;
            const DWORD timeout = elapsed >= 30000 ? 0 : static_cast<DWORD>(30000 - elapsed);
            const DWORD result = WaitForMultipleObjects(6, waits, FALSE, timeout);
            if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) break;
            unsigned reasons = g_statusRefreshReasons.exchange(0);
            if (result == WAIT_OBJECT_0 + 2 ||
                WaitForSingleObject(observer->changed, 0) == WAIT_OBJECT_0) {
                bindVolume();
                reasons |= RefreshAudio | RefreshAudioDevices;
            }
            if (result == WAIT_OBJECT_0 + 3 || result == WAIT_OBJECT_0 + 4) {
                armKey(static_cast<int>(result - WAIT_OBJECT_0 - 3));
                reasons |= RefreshPower;
            }
            if (result == WAIT_OBJECT_0 + 5) {
                // Re-arm before publishing: the UI refresh recolors every glyph
                // and percentage text without re-enumerating status domains.
                armKey(2);
            }
            // Recover radio handles after adapters are unplugged/reconnected.
            if (GetTickCount64() - lastRecovery >= 30000) {
                reasons |= RefreshAll;
                lastRecovery = GetTickCount64();
            }
            if (reasons & RefreshAudioWork) {
                auto pending = TakeAudioWork();
                for (auto const& command : pending) {
                    if (g_unloading) break;
                    try {
                        if (command.kind == AudioWorkKind::Output || command.kind == AudioWorkKind::CycleOutput) {
                            const auto id = command.kind == AudioWorkKind::CycleOutput
                                ? NextAudioOutput(GetActiveAudioOutputEndpoints()) : command.outputId;
                            if (id.empty()) continue;
                            SetDefaultAudioOutputWorker(id);
                            bindVolume();
                            reasons |= RefreshAudioDevices;
                        } else {
                            if (!volume) bindVolume();
                            if (command.kind == AudioWorkKind::Volume)
                                StepDefaultEndpointVolumeWorker(volume.get(), command.steps,
                                                                command.configuredStep);
                            else ToggleDefaultEndpointMuteWorker(volume.get());
                        }
                    } catch (...) {
                        Wh_Log(L"Queued audio command failed: 0x%08X", winrt::to_hresult());
                    }
                }
                reasons = (reasons & ~RefreshAudioWork) | RefreshAudio;
            }
            if (reasons & RefreshRadios) bindRadios();
            if (reasons) RefreshStatusSnapshot(reasons);
            PostTrayRefresh(false);
        }
    }
    // Never hold g_refreshLock while unregistering: APIs may wait for callbacks.
    radioStates.clear();
    if (ipNotification) CancelMibChangeNotify2(ipNotification);
    if (wlan) {
        WlanRegisterNotification(wlan, WLAN_NOTIFICATION_SOURCE_NONE, TRUE,
            nullptr, nullptr, nullptr, nullptr);
        WlanCloseHandle(wlan, nullptr);
    }
    if (volume) volume->UnregisterControlChangeNotify(observer.get());
    if (audioRegistered) enumerator->UnregisterEndpointNotificationCallback(observer.get());
    volume = nullptr; enumerator = nullptr; observer = nullptr;
    for (auto [handle, notification] : radios) {
        if (notification) UnregisterDeviceNotification(notification);
        CloseHandle(handle);
    }
    if (displayNotification) UnregisterDeviceNotification(displayNotification);
    for (auto notification : power) if (notification) UnregisterPowerSettingNotification(notification);
    for (auto key : keys) if (key) RegCloseKey(key);
    for (auto event : keyEvents) if (event) CloseHandle(event);
    if (SUCCEEDED(initialized)) CoUninitialize();
    }
    return 0;
}

static void StartStatusEvents(HWND hwnd) {
    AcquireSRWLockExclusive(&g_statusEventsLock);
    if (hwnd) g_statusRestartWindow = hwnd;
    hwnd = g_statusRestartWindow;
    if (g_statusEventsStopping || g_statusEventStop || g_unloading ||
        !hwnd || !IsWindow(hwnd)) {
        ReleaseSRWLockExclusive(&g_statusEventsLock);
        return;
    }
    HANDLE stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    HANDLE refresh = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!stop || !refresh) {
        if (stop) CloseHandle(stop);
        if (refresh) CloseHandle(refresh);
        ReleaseSRWLockExclusive(&g_statusEventsLock);
        return;
    }
    auto work = new (std::nothrow) StatusEventWork{hwnd, stop, refresh};
    HANDLE thread = work ? CreateThread(nullptr, 0, StatusEventThread, work, 0, nullptr) : nullptr;
    if (thread) {
        g_statusEventStop = stop;
        g_statusRefreshEvent.store(refresh);
        g_statusEventThread = thread;
    }
    else {
        delete work; CloseHandle(stop); CloseHandle(refresh);
    }
    ReleaseSRWLockExclusive(&g_statusEventsLock);
}

static void StopStatusEventsAsync() {
    AcquireSRWLockExclusive(&g_statusEventsLock);
    g_statusRestartWindow = nullptr;
    if (g_statusEventsStopping || !g_statusEventThread || g_unloading) {
        ReleaseSRWLockExclusive(&g_statusEventsLock);
        return;
    }
    const HANDLE thread = g_statusEventThread;
    const HANDLE stop = g_statusEventStop;
    const HANDLE refresh = g_statusRefreshEvent.load();
    if (stop) SetEvent(stop);
    if (refresh) SetEvent(refresh);
    g_statusEventsStopping = true;
    HANDLE cleanup = StartOwnedWorker([thread, stop, refresh] {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
        if (stop) CloseHandle(stop);
        if (refresh) CloseHandle(refresh);
        AcquireSRWLockExclusive(&g_statusEventsLock);
        g_statusEventsStopping = false;
        ReleaseSRWLockExclusive(&g_statusEventsLock);
        StartStatusEvents(nullptr);
    });
    if (cleanup) {
        // Transfer ownership only after the cleanup worker is tracked for unload.
        g_statusEventThread = nullptr;
        g_statusEventStop = nullptr;
        g_statusRefreshEvent.store(nullptr);
        if (g_statusCleanupThread) CloseHandle(g_statusCleanupThread);
        g_statusCleanupThread = cleanup;
    } else {
        // Retain all handles for synchronous unload; never wait on the UI thread.
        g_statusEventsStopping = false;
        Wh_Log(L"Could not start status cleanup worker; recovery deferred until reload.");
    }
    ReleaseSRWLockExclusive(&g_statusEventsLock);
}

static void StopStatusEvents() {
    // Unload sets g_unloading before taking this lock. A startup already in
    // progress must publish its handles first; any later startup is rejected.
    AcquireSRWLockExclusive(&g_statusEventsLock);
    HANDLE stop = std::exchange(g_statusEventStop, nullptr);
    HANDLE thread = std::exchange(g_statusEventThread, nullptr);
    HANDLE cleanup = std::exchange(g_statusCleanupThread, nullptr);
    HANDLE refreshEvent = g_statusRefreshEvent.exchange(nullptr);
    if (stop) SetEvent(stop);
    if (refreshEvent) SetEvent(refreshEvent);
    ReleaseSRWLockExclusive(&g_statusEventsLock);
    if (thread) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
    if (stop) CloseHandle(stop);
    if (refreshEvent) CloseHandle(refreshEvent);
    if (cleanup) {
        WaitForSingleObject(cleanup, INFINITE);
        CloseHandle(cleanup);
    }
}

enum class ButtonKind {
    Bluetooth,
    Network,
    Sound,
    ControlCenter,
    Battery,
    Project,
    Cast,
    Count,
    QuickSettings = ControlCenter, // source compatibility for existing paths
};
static wux::FrameworkElement ButtonElementForKind(ButtonKind kind);
static constexpr size_t kButtonKindCount = static_cast<size_t>(ButtonKind::Count);

static PCWSTR ButtonKindName(ButtonKind kind) {
    switch (kind) {
        case ButtonKind::Bluetooth:
            return L"bluetooth";
        case ButtonKind::Network:
            return L"network";
        case ButtonKind::Sound:
            return L"sound";
        case ButtonKind::ControlCenter:
            return L"controlcenter";
        case ButtonKind::Battery:
            return L"battery";
        case ButtonKind::Project:
            return L"project";
        case ButtonKind::Cast:
            return L"cast";
        default:
            return L"unknown";
    }
}

enum class TrayContextCommand : UINT {
    BluetoothAddDevice = 1,
    BluetoothSendFile,
    BluetoothReceiveFile,
    BluetoothSettings,
    BluetoothTroubleshoot,
    NetworkSpeedTest,
    NetworkSettings,
    NetworkToggleAirplaneMode,
    NetworkFirewallProtection,
    NetworkTroubleshoot,
    SoundSettings,
    SoundMixer,
    SoundSounds,
    SoundTroubleshoot,
    QuickSettingsTaskManager,
    QuickSettingsTaskbarSettings,
    QuickSettingsDisplaySettings,
    QuickSettingsSystemSettings,
    BatteryPowerSettings,
};

static void ExecuteTrayContextCommand(TrayContextCommand command) {
    switch (command) {
        case TrayContextCommand::BluetoothAddDevice:
            OpenAddBluetoothDevice();
            break;
        case TrayContextCommand::BluetoothSendFile:
            OpenBluetoothFileTransfer(true);
            break;
        case TrayContextCommand::BluetoothReceiveFile:
            OpenBluetoothFileTransfer(false);
            break;
        case TrayContextCommand::BluetoothSettings:
            ExecuteAction(L"ms-settings:bluetooth");
            break;
        case TrayContextCommand::BluetoothTroubleshoot:
            ExecuteAction(L"ms-settings:troubleshoot");
            break;
        case TrayContextCommand::NetworkSpeedTest:
            if (g_settings.speedTestUrl.starts_with(L"https://") ||
                g_settings.speedTestUrl.starts_with(L"http://")) {
                ExecuteAction(L"web:" + g_settings.speedTestUrl);
            } else {
                Wh_Log(L"Speed test custom URL is invalid; expected http:// or https://.");
            }
            break;
        case TrayContextCommand::NetworkSettings:
            ExecuteAction(L"ms-settings:network");
            break;
        case TrayContextCommand::NetworkToggleAirplaneMode:
            SetAirplaneModeLikelyEnabled(g_airplaneModeState.load() != 1);
            break;
        case TrayContextCommand::NetworkFirewallProtection:
            ExecuteAction(L"windowsdefender://Network/");
            break;
        case TrayContextCommand::NetworkTroubleshoot:
            ExecuteAction(L"ms-settings:troubleshoot");
            break;
        case TrayContextCommand::SoundSettings:
            ExecuteAction(L"ms-settings:sound");
            break;
        case TrayContextCommand::SoundMixer:
            OpenVolumeMixer();
            break;
        case TrayContextCommand::SoundSounds:
            OpenSoundsControlPanel();
            break;
        case TrayContextCommand::SoundTroubleshoot:
            ExecuteAction(L"ms-settings:troubleshoot");
            break;
        case TrayContextCommand::QuickSettingsTaskManager:
            ExecuteAction(L"taskmgr.exe");
            break;
        case TrayContextCommand::QuickSettingsTaskbarSettings:
            ExecuteAction(L"ms-settings:taskbar");
            break;
        case TrayContextCommand::QuickSettingsDisplaySettings:
            ExecuteAction(L"ms-settings:display");
            break;
        case TrayContextCommand::QuickSettingsSystemSettings:
            ExecuteAction(L"ms-settings:");
            break;
        case TrayContextCommand::BatteryPowerSettings:
            ExecuteAction(L"ms-settings:powersleep");
            break;
        default:
            break;
    }
}

static void AppendWinUiContextItem(
    wfc::IVector<wuc::MenuFlyoutItemBase> const& items, PCWSTR text,
    TrayContextCommand command, PCWSTR glyph = nullptr) {
    if (g_settings.disableTroubleshootingOptions &&
        (command == TrayContextCommand::BluetoothTroubleshoot ||
         command == TrayContextCommand::NetworkTroubleshoot ||
         command == TrayContextCommand::SoundTroubleshoot)) return;
    wuc::MenuFlyoutItem item;
    item.Text(LocalizedText(text));
    if (glyph && *glyph) {
        wuc::FontIcon icon;
        icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
        icon.Glyph(glyph);
        icon.Width(16);
        icon.Height(16);
        icon.FontSize(16);
        item.Icon(icon);
    }
    {
        auto eventSource = item;
        auto eventToken = eventSource.Click([command](wf::IInspectable const&,
                         wux::RoutedEventArgs const&) {
        if (g_unloading) return;
        ExecuteTrayContextCommand(command);
    });
        g_contextMenuEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Click(eventToken);
        });
    }
    items.Append(item);
}

static void AppendWinUiSeparator(
    wfc::IVector<wuc::MenuFlyoutItemBase> const& items) {
    items.Append(wuc::MenuFlyoutSeparator());
}

static void MoveWinUiItemToIndex(
    wfc::IVector<wuc::MenuFlyoutItemBase> const& items,
    PCWSTR text, uint32_t targetIndex) {
    for (uint32_t i = 0; i < items.Size(); ++i) {
        auto item = items.GetAt(i).try_as<wuc::MenuFlyoutItem>();
        auto subItem = items.GetAt(i).try_as<wuc::MenuFlyoutSubItem>();
        if ((!item || item.Text() != LocalizedText(text)) &&
            (!subItem || subItem.Text() != LocalizedText(text))) continue;
        auto value = items.GetAt(i);
        items.RemoveAt(i);
        if (targetIndex > items.Size()) targetIndex = items.Size();
        items.InsertAt(targetIndex, value);
        return;
    }
}

static void MoveWinUiTroubleshootToBottom(
    wfc::IVector<wuc::MenuFlyoutItemBase> const& items,
    PCWSTR text) {
    for (uint32_t i = 0; i < items.Size(); ++i) {
        auto item = items.GetAt(i).try_as<wuc::MenuFlyoutItem>();
        if (!item || item.Text() != LocalizedText(text)) continue;
        auto value = items.GetAt(i);
        items.RemoveAt(i);
        items.Append(value);
        return;
    }
}

static void AppendWinUiBluetoothContextMenu(wuc::MenuFlyout const& flyout) {
    auto items = flyout.Items();
    if (g_settings.swapTroubleshootingWithBottom && g_settings.showLegacyBluetoothMenuItems) {
        AppendWinUiContextItem(items, L"Send a File",
                               TrayContextCommand::BluetoothSendFile, L"\xE724");
        AppendWinUiContextItem(items, L"Receive a File",
                               TrayContextCommand::BluetoothReceiveFile, L"\xE896");
        AppendWinUiSeparator(items);
    } else if (!g_settings.disableTroubleshootingOptions &&
               !g_settings.swapTroubleshootingWithBottom) {
        AppendWinUiContextItem(items, L"Troubleshoot bluetooth problems",
                               TrayContextCommand::BluetoothTroubleshoot,
                               L"\xE90F");
        AppendWinUiSeparator(items);
    }
    AppendWinUiContextItem(items, L"Bluetooth settings",
                           TrayContextCommand::BluetoothSettings, L"\xE713");
    AppendWinUiContextItem(items, L"Connect a new device",
                           TrayContextCommand::BluetoothAddDevice, L"\xE710");
    if (g_settings.swapTroubleshootingWithBottom || g_settings.showLegacyBluetoothMenuItems)
        AppendWinUiSeparator(items);
    if (g_settings.swapTroubleshootingWithBottom) {
        AppendWinUiContextItem(items, L"Troubleshoot bluetooth problems",
                               TrayContextCommand::BluetoothTroubleshoot,
                               L"\xE90F");
    } else if (g_settings.showLegacyBluetoothMenuItems) {
        AppendWinUiContextItem(items, L"Send a File",
                               TrayContextCommand::BluetoothSendFile, L"\xE724");
        AppendWinUiContextItem(items, L"Receive a File",
                               TrayContextCommand::BluetoothReceiveFile, L"\xE896");
    }
    if (g_settings.swapTroubleshootingWithBottom) {
        MoveWinUiTroubleshootToBottom(items, L"Troubleshoot bluetooth problems");
    }
}

static void SetPercentageMenuCheck(wuc::MenuFlyoutItem const& item, bool enabled);

static void AppendSoundPercentageMenuItem(wuc::MenuFlyout const& flyout) {
    auto pending = std::make_shared<bool>(false);
    const auto closed = flyout.Closed([pending](auto const&, auto const&) {
        if (g_unloading || !std::exchange(*pending, false)) return;
        const bool enabled = !g_settings.showVolumePercentage;
        Wh_SetIntValue(L"volumePercentageMenuOverride", enabled ? 1 : 0);
        g_settings.showVolumePercentage = enabled;
        // The taskbar-owned refresh window is destroyed before unload.
        // A posted message cannot retain an untracked mod delegate.
        AcquireSRWLockShared(&g_refreshLock);
        if (!g_unloading && g_refreshWindow)
            PostMessageW(g_refreshWindow, kRebuildButtonsMessage, 0, 0);
        ReleaseSRWLockShared(&g_refreshLock);
    });
    g_contextMenuEventRevokers.push_back([weak = winrt::make_weak(flyout), closed] {
        if (auto source = weak.get()) source.Closed(closed);
    });
    wuc::MenuFlyoutItem item;
    item.Text(LocalizedText(L"Volume percentage"));
    SetPercentageMenuCheck(item, g_settings.showVolumePercentage);
    const auto clicked = item.Click([pending, weak = winrt::make_weak(flyout)](auto const&, auto const&) {
        if (g_unloading) return;
        *pending = true;
        if (auto menu = weak.get()) menu.Hide();
    });
    g_contextMenuEventRevokers.push_back([weak = winrt::make_weak(item), clicked] {
        if (auto source = weak.get()) source.Click(clicked);
    });
    flyout.Items().Append(item);
}

static void AppendWinUiSoundContextMenu(wuc::MenuFlyout const& flyout) {
    auto items = flyout.Items();
    if (g_settings.swapTroubleshootingWithBottom && g_settings.showLegacySoundMenuItems) {
        AppendWinUiContextItem(items, L"Sounds", TrayContextCommand::SoundSounds,
                               L"\xE8D6");
        AppendWinUiSeparator(items);
    } else if (!g_settings.disableTroubleshootingOptions &&
               !g_settings.swapTroubleshootingWithBottom) {
        AppendWinUiContextItem(items, L"Troubleshoot sound problems",
                               TrayContextCommand::SoundTroubleshoot, L"\xE90F");
        AppendWinUiSeparator(items);
    }
    AppendWinUiContextItem(items, L"Sound settings",
                           TrayContextCommand::SoundSettings, L"\xE713");
    if (g_settings.showLegacySoundMenuItems)
        AppendWinUiContextItem(items, L"Open volume mixer",
                               TrayContextCommand::SoundMixer, L"\xE9E9");
    AppendSoundPercentageMenuItem(flyout);
    AppendWinUiSeparator(items);

    wuc::MenuFlyoutSubItem outputSubmenu;
    outputSubmenu.Text(LocalizedText(L"Output device"));
    {
        wuc::FontIcon icon;
        icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
        icon.Glyph(L"\xE995");
        icon.Width(16);
        icon.Height(16);
        icon.FontSize(16);
        outputSubmenu.Icon(icon);
    }
    // Endpoint enumeration is collected by the status worker. Building a
    // context menu must not synchronously RPC into the audio service.
    auto outputs = GetStatusSnapshot().audioOutputs;
    if (outputs.empty()) {
        wuc::MenuFlyoutItem noOutput;
        noOutput.Text(LocalizedText(L"No output devices"));
        noOutput.IsEnabled(false);
        outputSubmenu.Items().Append(noOutput);
    } else {
        for (auto const& output : outputs) {
            wuc::ToggleMenuFlyoutItem outputItem;
            outputItem.Text(output.name);
            outputItem.IsChecked(output.isDefault);
            {
        auto eventSource = outputItem;
        auto eventToken = eventSource.Click([id = output.id](wf::IInspectable const&,
                                              wux::RoutedEventArgs const&) {
        if (g_unloading) return;
                SetDefaultAudioOutput(id);
            });
        g_contextMenuEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Click(eventToken);
        });
    }
            outputSubmenu.Items().Append(outputItem);
        }
    }
    if (!g_settings.swapTroubleshootingWithBottom && g_settings.showLegacySoundMenuItems) {
        AppendWinUiContextItem(items, L"Sounds", TrayContextCommand::SoundSounds,
                               L"\xE8D6");
    }
    items.Append(outputSubmenu);

    if (g_settings.swapTroubleshootingWithBottom) {
        MoveWinUiItemToIndex(items, L"Output device", 0);
        MoveWinUiItemToIndex(items, L"Sounds", 1);
        AppendWinUiContextItem(items, L"Troubleshoot sound problems",
                               TrayContextCommand::SoundTroubleshoot, L"\xE90F");
    }
}

static void AppendWinUiNetworkContextMenu(wuc::MenuFlyout const& flyout) {
    auto items = flyout.Items();
    RefreshAirplaneModeAsync();
    const bool airplaneEnabled = g_airplaneModeState.load() == 1;

    auto appendAirplane = [&]() {
        wuc::MenuFlyoutItem airplaneItem;
        airplaneItem.Text(LocalizedText(airplaneEnabled ? L"Disable Airplane mode"
                                          : L"Enable Airplane mode"));
        {
            wuc::FontIcon icon;
            icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
            icon.Glyph(L"\xE709");
            icon.Width(16);
            icon.Height(16);
            icon.FontSize(16);
            airplaneItem.Icon(icon);
        }
        auto eventSource = airplaneItem;
        auto eventToken = eventSource.Click([](wf::IInspectable const&,
                                               wux::RoutedEventArgs const&) {
            if (g_unloading) return;
            ExecuteTrayContextCommand(TrayContextCommand::NetworkToggleAirplaneMode);
        });
        g_contextMenuEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Click(eventToken);
        });
        items.Append(airplaneItem);
    };

    if (g_settings.swapTroubleshootingWithBottom) {
        appendAirplane();
        AppendWinUiSeparator(items);
    } else if (!g_settings.disableTroubleshootingOptions) {
        AppendWinUiContextItem(items, L"Troubleshoot network problems",
                               TrayContextCommand::NetworkTroubleshoot, L"\xE90F");
        AppendWinUiSeparator(items);
    }
    AppendWinUiContextItem(items, L"Network and Internet settings",
                           TrayContextCommand::NetworkSettings, L"\xE713");
    AppendWinUiContextItem(items, L"Firewall protection",
                           TrayContextCommand::NetworkFirewallProtection,
                           L"\xEA18");
    AppendWinUiSeparator(items);
    AppendWinUiContextItem(items, L"Perform speed test",
                           TrayContextCommand::NetworkSpeedTest, L"\xF42F");

    if (g_settings.swapTroubleshootingWithBottom) {
        AppendWinUiContextItem(items, L"Troubleshoot network problems",
                               TrayContextCommand::NetworkTroubleshoot, L"\xE90F");
        MoveWinUiItemToIndex(items, L"Perform speed test", 0);
        MoveWinUiItemToIndex(items, airplaneEnabled ? L"Disable Airplane mode"
                                                    : L"Enable Airplane mode", 1);
        MoveWinUiTroubleshootToBottom(items, L"Troubleshoot network problems");
    } else {
        appendAirplane();
    }
}

static void AppendWinUiQuickSettingsContextMenu(wuc::MenuFlyout const& flyout) {
    auto items = flyout.Items();
    AppendWinUiContextItem(items, L"Task Manager",
                           TrayContextCommand::QuickSettingsTaskManager,
                           L"\xE9D9");
    AppendWinUiSeparator(items);
    AppendWinUiContextItem(items, L"Taskbar settings",
                           TrayContextCommand::QuickSettingsTaskbarSettings,
                           L"\xE713");
    AppendWinUiContextItem(items, L"System settings",
                           TrayContextCommand::QuickSettingsSystemSettings,
                           L"\xE713");
}

// Private Settings ABI: resolve dynamically and require the exact interface.
// Only percentage changes and the charging time estimate use Settings objects.
struct BatterySettingItem : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Reserved6() = 0;
    virtual HRESULT STDMETHODCALLTYPE Reserved7() = 0;
    virtual HRESULT STDMETHODCALLTYPE Reserved8() = 0;
    virtual HRESULT STDMETHODCALLTYPE Reserved9() = 0;
    virtual HRESULT STDMETHODCALLTYPE Reserved10() = 0;
    virtual HRESULT STDMETHODCALLTYPE Reserved11() = 0;
    virtual HRESULT STDMETHODCALLTYPE Reserved12() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetValue(HSTRING, ::IInspectable**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetValue(HSTRING, ::IInspectable*) = 0;
};
__CRT_UUID_DECL(BatterySettingItem, 0x40c037cc, 0xd8bf, 0x489e,
                0x86, 0x97, 0xd6, 0x6b, 0xaa, 0x32, 0x21, 0xbf)

static winrt::com_ptr<BatterySettingItem> GetBatteryBooleanSetting(PCWSTR settingName) {
    if (!g_batterySettingsModule) {
        g_batterySettingsModule = LoadLibraryExW(
            L"SettingsHandlers_OneCore_BatterySaver.dll", nullptr,
            LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    using GetSetting = HRESULT(WINAPI*)(HSTRING, ::IInspectable**);
    const auto getSetting = g_batterySettingsModule ? reinterpret_cast<GetSetting>(
        GetProcAddress(g_batterySettingsModule, "GetSetting")) : nullptr;
    if (!getSetting) winrt::throw_hresult(E_NOTIMPL);
    winrt::hstring name{settingName};
    winrt::com_ptr<::IInspectable> object;
    winrt::check_hresult(getSetting(
        reinterpret_cast<HSTRING>(winrt::get_abi(name)), object.put()));
    return object.as<BatterySettingItem>();
}

static bool ReadBatteryBooleanSetting(
    winrt::com_ptr<BatterySettingItem> const& setting) {
    winrt::hstring key{L"Value"};
    wf::IInspectable value{nullptr};
    winrt::check_hresult(setting->GetValue(
        reinterpret_cast<HSTRING>(winrt::get_abi(key)),
        reinterpret_cast<::IInspectable**>(winrt::put_abi(value))));
    return winrt::unbox_value<bool>(value);
}

static std::atomic<bool> g_percentageToggleBusy{false};
static winrt::weak_ref<wuc::MenuFlyoutItem> g_energySaverMenuItem;
static winrt::weak_ref<wuc::MenuFlyoutItem> g_batteryPercentageMenuItem;

// Power & battery caches the switch while its page is open. An external
// Settings handler write alone updates the preference but not that switch.
// Use its exact automation ID on the Settings window, without activating it.
static HWND FindPowerSettingsWindow() {
    wchar_t windows[MAX_PATH]{};
    const UINT length = GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
    if (!length || length >= ARRAYSIZE(windows)) return nullptr;
    const auto expected = std::wstring(windows) + L"\\ImmersiveControlPanel\\SystemSettings.exe";
    auto isSettings = [&](HWND hwnd) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        HANDLE proc = pid ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid) : nullptr;
        if (!proc) return false;
        wchar_t path[MAX_PATH]{};
        DWORD size = ARRAYSIZE(path);
        bool match = QueryFullProcessImageNameW(proc, 0, path, &size) &&
                     _wcsicmp(path, expected.c_str()) == 0;
        CloseHandle(proc);
        return match;
    };
    // FindWindowEx can skip immersive windows. Bound both walks in case
    // windows are reordered during a settings page transition.
    wchar_t cls[64]{};
    HWND frame = GetTopWindow(nullptr);
    for (int i = 0; frame && i < 2048 && !g_unloading; ++i, frame = GetWindow(frame, GW_HWNDNEXT)) {
        if (!IsWindowVisible(frame) || !GetClassNameW(frame, cls, ARRAYSIZE(cls))) continue;
        if (wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 && isSettings(frame)) return frame;
        if (wcscmp(cls, L"ApplicationFrameWindow") != 0) continue;
        HWND child = GetTopWindow(frame);
        for (int j = 0; child && j < 32; ++j, child = GetWindow(child, GW_HWNDNEXT)) {
            if (GetClassNameW(child, cls, ARRAYSIZE(cls)) &&
                wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 && isSettings(child)) return child;
        }
    }
    return nullptr;
}

static bool TrySetOpenBatteryPercentageSwitch(bool requested) {
    HWND window = FindPowerSettingsWindow();
    if (!window) return false;
    winrt::com_ptr<IUIAutomation> automation;
    if (FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
                                __uuidof(IUIAutomation), automation.put_void()))) return false;
    if (auto limits = automation.try_as<IUIAutomation2>()) {
        limits->put_ConnectionTimeout(500);
        limits->put_TransactionTimeout(1000);
    }
    winrt::com_ptr<IUIAutomationElement> root, control;
    if (FAILED(automation->ElementFromHandle(window, root.put())) || !root) return false;
    VARIANT id{};
    id.vt = VT_BSTR;
    id.bstrVal = SysAllocString(L"SystemSettings_PowerAndBattery_BatteryPercentageToggle_ToggleSwitch");
    if (!id.bstrVal) return false;
    winrt::com_ptr<IUIAutomationCondition> match;
    automation->CreatePropertyCondition(UIA_AutomationIdPropertyId, id, match.put());
    VariantClear(&id);
    if (!match || FAILED(root->FindFirst(TreeScope_Descendants, match.get(), control.put())) ||
        !control) return false;
    BOOL enabled = FALSE;
    if (FAILED(control->get_CurrentIsEnabled(&enabled))) return false;
    if (!enabled || g_unloading) return true;
    winrt::com_ptr<IUIAutomationTogglePattern> toggle;
    if (FAILED(control->GetCurrentPatternAs(UIA_TogglePatternId,
        __uuidof(IUIAutomationTogglePattern), toggle.put_void())) || !toggle) return false;
    ToggleState current{};
    if (FAILED(toggle->get_CurrentToggleState(&current)) || current == ToggleState_Indeterminate)
        return false;
    // If the UI already shows the target, use the direct setter to reconcile
    // a stale page without toggling it in the wrong direction.
    if ((current == ToggleState_On) == requested) return false;
    return SUCCEEDED(toggle->Toggle());
}

static void QueueBatteryPercentageChange(bool requested) {
    if (g_unloading || g_percentageToggleBusy.exchange(true)) return;
    HANDLE thread = StartOwnedWorker([requested] {
        bool initialized = false;
        try {
            winrt::init_apartment(winrt::apartment_type::single_threaded);
            initialized = true;
            if (!TrySetOpenBatteryPercentageSwitch(requested) && !g_unloading) {
                constexpr PCWSTR name = L"SystemSettings_PowerAndBattery_BatteryPercentageToggle";
                auto setting = GetBatteryBooleanSetting(name);
                auto value = winrt::box_value(requested);
                winrt::hstring key{L"Value"};
                winrt::check_hresult(setting->SetValue(
                    reinterpret_cast<HSTRING>(winrt::get_abi(key)),
                    reinterpret_cast<::IInspectable*>(winrt::get_abi(value))));
                bool enabled = ReadBatteryBooleanSetting(setting);
                for (int attempt = 0; enabled != requested && attempt < 15 && !g_unloading; ++attempt) {
                    Sleep(100);
                    setting = GetBatteryBooleanSetting(name);
                    enabled = ReadBatteryBooleanSetting(setting);
                }
                g_batteryPercentageEnabled.store(enabled ? 1 : 0);
            }
        } catch (...) {
            Wh_Log(L"Battery percentage change failed: 0x%08X", winrt::to_hresult().value);
        }
        if (initialized) winrt::uninit_apartment();
        g_percentageToggleBusy.store(false);
        PostTrayRefresh(false);
        RequestTrayRefresh(RefreshPower);
    });
    if (thread) CloseHandle(thread);
    else g_percentageToggleBusy.store(false);
}

static void AppendWinUiEnergySaverItem(wuc::MenuFlyout const& flyout) {
    wuc::MenuFlyoutItem item;
    item.Text(LocalizedText(L"Enable Energy saver"));
    wuc::FontIcon icon;
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    icon.Glyph(L"\xF1E8");
    icon.Width(16);
    icon.Height(16);
    icon.FontSize(16);
    item.Icon(icon);
    const int state = GetEnergySaverDisplayState();
    item.Text(LocalizedText(state == 1 ? L"Disable Energy saver" : L"Enable Energy saver"));
    item.IsEnabled(state >= 0);
    g_energySaverMenuItem = winrt::make_weak(item);
    {
        auto eventSource = item;
        auto eventToken = eventSource.Click([](auto const&, auto const&) {
        if (g_unloading) return;
        ToggleTrayEnergySaver();
    });
        g_contextMenuEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Click(eventToken);
        });
    }
    flyout.Items().Append(item);
}

static void SetPercentageMenuCheck(wuc::MenuFlyoutItem const& item, bool enabled) {
    // Use the shared icon column; ToggleMenuFlyoutItem reserves a separate one.
    wuc::FontIcon icon;
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    icon.Glyph(enabled ? L"\xE73E" : L"");
    icon.Width(16);
    icon.Height(16);
    icon.FontSize(12);
    item.Icon(icon);
    winrt::Windows::UI::Xaml::Automation::AutomationProperties::SetItemStatus(item, LocalizedText(enabled ? L"Checked" : L"Unchecked"));
}

static void RefreshBatteryMenuItems() {
    if (auto item = g_energySaverMenuItem.get()) {
        const int state = GetEnergySaverDisplayState();
        const winrt::hstring text{LocalizedText(state == 1 ? L"Disable Energy saver" : L"Enable Energy saver")};
        if (item.Text() != text) item.Text(text);
        if (item.IsEnabled() != (state >= 0)) item.IsEnabled(state >= 0);
    }
    if (auto item = g_batteryPercentageMenuItem.get()) {
        const int state = g_batteryPercentageEnabled.load();
        if (item.IsEnabled() != (state >= 0)) item.IsEnabled(state >= 0);
        const winrt::hstring status{LocalizedText(state == 1 ? L"Checked" : L"Unchecked")};
        if (wuxa::AutomationProperties::GetItemStatus(item) != status)
            SetPercentageMenuCheck(item, state == 1);
    }
}

static void AppendWinUiBatteryPercentageItem(wuc::MenuFlyout const& flyout) {
    if (!ShowBatteryPercentageContextItem(g_settings.batteryShowPercentage)) {
        g_batteryPercentageMenuItem = {};
        return;
    }
    // Capture the action represented by the checkmark when clicked. A new
    // Settings object can briefly return a stale value while initializing.
    auto toggleAfterClose = std::make_shared<std::optional<bool>>();
    auto closedToken = flyout.Closed([toggleAfterClose](auto const&, auto const&) {
        // Resizing an open menu's anchor during its closing animation makes
        // the popup briefly move/clip. Commit the setting after it has closed.
        auto requested = std::exchange(*toggleAfterClose, std::nullopt);
        if (requested.has_value() && !g_unloading &&
            ShowBatteryPercentageContextItem(g_settings.batteryShowPercentage))
            QueueBatteryPercentageChange(*requested);
    });
    g_contextMenuEventRevokers.push_back([weak = winrt::make_weak(flyout), closedToken] {
        if (auto source = weak.get()) source.Closed(closedToken);
    });
    wuc::MenuFlyoutItem item;
    item.Text(LocalizedText(L"Battery percentage"));
    const int state = g_batteryPercentageEnabled.load();
    SetPercentageMenuCheck(item, state == 1);
    item.IsEnabled(state >= 0);
    g_batteryPercentageMenuItem = winrt::make_weak(item);
    {
        auto eventSource = item;
        auto eventToken = eventSource.Click([toggleAfterClose, weak = winrt::make_weak(flyout)](auto const&, auto const&) {
            if (g_unloading || g_percentageToggleBusy.load()) return;
            if (auto menu = weak.get()) {
                const int current = g_batteryPercentageEnabled.load();
                if (current < 0) return;
                *toggleAfterClose = current == 0;
                menu.Hide();
            }
        });
        g_contextMenuEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Click(eventToken);
        });
    }
    flyout.Items().Append(item);
}
static void AppendWinUiBatteryContextMenu(wuc::MenuFlyout const& flyout) {
    // Separate user preferences for AC and DC, not legacy power-plan GUIDs.
    using GetMode = DWORD(WINAPI*)(GUID*);
    using SetMode = DWORD(WINAPI*)(const GUID*);
    if (!g_powerProfileModule) {
        g_powerProfileModule = LoadLibraryExW(L"powrprof.dll", nullptr,
                                              LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    const GUID modes[] = {
        {0x961cc777, 0x2547, 0x4f9d, {0x81,0x74,0x7d,0x86,0x18,0x1b,0x8a,0x7a}},
        {},
        {0xded574b5, 0x45a0, 0x4f42, {0x87,0x37,0x46,0x34,0x5c,0x09,0xc2,0x38}},
    };
    const PCWSTR labels[] = {L"Best power efficiency", L"Balanced", L"Best performance"};
    wuc::MenuFlyoutSubItem powerMode;
    powerMode.Text(LocalizedText(L"Power mode"));
    wuc::FontIcon powerIcon;
    powerIcon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    powerIcon.Glyph(L"\xEC48");
    powerIcon.Width(16);
    powerIcon.Height(16);
    powerIcon.FontSize(16);
    powerMode.Icon(powerIcon);
    SYSTEM_POWER_STATUS supplyStatus{};
    const bool supplyKnown = GetSystemPowerStatus(&supplyStatus) && supplyStatus.ACLineStatus != 255;
    const bool ac = supplyKnown && supplyStatus.ACLineStatus == 1;
    {
        auto getMode = g_powerProfileModule ? reinterpret_cast<GetMode>(GetProcAddress(g_powerProfileModule,
            ac ? "PowerGetUserConfiguredACPowerMode" : "PowerGetUserConfiguredDCPowerMode")) : nullptr;
        auto setMode = g_powerProfileModule ? reinterpret_cast<SetMode>(GetProcAddress(g_powerProfileModule,
            ac ? "PowerSetUserConfiguredACPowerMode" : "PowerSetUserConfiguredDCPowerMode")) : nullptr;


        GUID current{};
        const bool readable = getMode && getMode(&current) == ERROR_SUCCESS;
        powerMode.IsEnabled(supplyKnown && readable && setMode);
        for (int i = 0; i < 3; ++i) {
            wuc::ToggleMenuFlyoutItem item;
            item.Text(LocalizedText(labels[i]));
            item.IsChecked(readable && IsEqualGUID(current, modes[i]));
            const GUID mode = modes[i];
            {
        auto eventSource = item;
        auto eventToken = eventSource.Click([setMode, mode](auto const&, auto const&) {
        if (g_unloading) return;
                const DWORD error = setMode ? setMode(&mode) : ERROR_NOT_SUPPORTED;
                if (error != ERROR_SUCCESS) {
                    Wh_Log(L"Changing power mode failed: %lu", error);
                }
            });
        g_contextMenuEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Click(eventToken);
        });
    }
            powerMode.Items().Append(item);
        }

    }
    flyout.Items().Append(powerMode);
    AppendWinUiEnergySaverItem(flyout);
    AppendWinUiBatteryPercentageItem(flyout);
    AppendWinUiSeparator(flyout.Items());
    AppendWinUiContextItem(flyout.Items(), L"Power and sleep settings",
                           TrayContextCommand::BatteryPowerSettings, L"\xE713");
}

static void PositionTrayPopupPresenter(wux::XamlRoot const& root,
                                       wucp::Popup const& popup,
                                       wux::FrameworkElement const& presenter,
                                       wux::FrameworkElement const& target) {
    RECT bar{}, host{};
    bool horizontal{}, first{};
    if (!root || !GetTaskbarGeometry(&bar, &host, &horizontal, &first)) return;
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromRect(&bar, MONITOR_DEFAULTTONEAREST), &mi)) return;
    const double scale = root.RasterizationScale();
    const double gap = 12.0 * scale;
    presenter.UpdateLayout();
    auto origin = presenter.TransformToVisual(root.Content()).TransformPoint({0, 0});
    const double width = presenter.ActualWidth() * scale;
    const double height = presenter.ActualHeight() * scale;
    if (width <= 0 || height <= 0) return;
    double x = host.left + origin.X * scale;
    double y = host.top + origin.Y * scale;
    const double oldX = x, oldY = y;
    if (horizontal) {
        // Align with the button; the monitor clamp below keeps menus
        // inside the existing edge inset when there is insufficient room.
        auto targetOrigin = target.TransformToVisual(root.Content())
                                .TransformPoint({0, 0});
        x = host.left + targetOrigin.X * scale;
        y = first ? bar.bottom + gap : bar.top - gap - height;
    } else {
        x = first ? bar.right + gap : bar.left - gap - width;
        y = mi.rcMonitor.bottom - gap - height;
    }
    x = (std::max)(mi.rcMonitor.left + gap,
                   (std::min)(x, mi.rcMonitor.right - gap - width));
    y = (std::max)(mi.rcMonitor.top + gap,
                   (std::min)(y, mi.rcMonitor.bottom - gap - height));
    popup.HorizontalOffset(popup.HorizontalOffset() + (x - oldX) / scale);
    popup.VerticalOffset(popup.VerticalOffset() + (y - oldY) / scale);
}

// A Popup's light-dismiss switch also affects its implicit Escape handling.
// Keep an explicit, revocable Escape path and restore the original property.
static void KeepPopupOpenForStyling(wucp::Popup const& popup,wucp::FlyoutBase const& flyout,
                                   std::vector<std::function<void()>>& revokers) {
    if(!g_disableFlyoutDismissal)return;
    auto presenter=popup.Child().try_as<wux::FrameworkElement>();if(!presenter)return;
    auto marker=winrt::box_value(L"SeparateTrayStylingEscapeHandler");
    if(presenter.Resources().HasKey(marker))return;
    bool original=popup.IsLightDismissEnabled();popup.IsLightDismissEnabled(false);
    auto token=presenter.PreviewKeyDown([weak=winrt::make_weak(flyout)](auto const&,wuxi::KeyRoutedEventArgs const& args){
        if(static_cast<UINT>(args.Key())==VK_ESCAPE && !args.Handled())if(auto source=weak.get()){
            args.Handled(true);source.Hide();
        }
    });
    presenter.Resources().Insert(marker,winrt::box_value(true));
    revokers.push_back([weak=winrt::make_weak(presenter),owner=winrt::make_weak(popup),token,marker,original]{
        if(auto element=weak.get()){element.PreviewKeyDown(token);if(element.Resources().HasKey(marker))element.Resources().Remove(marker);}
        if(auto source=owner.get())source.IsLightDismissEnabled(original);
    });
}

static void PositionTrayMenuPopup(wux::XamlRoot const& root,
                                 wuc::MenuFlyout const& flyout,
                                 wux::FrameworkElement const& target) {
    if (!root) return;
    for (auto const& popup : wuxm::VisualTreeHelper::GetOpenPopupsForXamlRoot(root)) {
        auto presenter = popup.Child().try_as<wuc::MenuFlyoutPresenter>();
        if (!presenter || presenter.Items().Size() == 0 || flyout.Items().Size() == 0 ||
            presenter.Items().GetAt(0) != flyout.Items().GetAt(0)) continue;
        KeepPopupOpenForStyling(popup,flyout,g_contextMenuEventRevokers);
        presenter.Name(L"SeparateTrayContextMenuPresenter");
        PositionTrayPopupPresenter(root, popup, presenter, target);
    }
}

static void ShowWinUiFlyoutNearTaskbar(wuc::MenuFlyout const& flyout,
                                       wux::FrameworkElement const& target) {
    RECT taskbarRect{};
    RECT hostRect{};
    bool horizontal = true;
    bool nearFirstEdge = true;
    if (!GetTaskbarGeometry(&taskbarRect, &hostRect, &horizontal,
                            &nearFirstEdge)) {
        flyout.ShowAt(target);
        return;
    }

    constexpr float kGap = 12.0f;
    wf::Point point{
        static_cast<float>(target.ActualWidth() / 2.0),
        static_cast<float>(target.ActualHeight() / 2.0)};
    wucp::FlyoutPlacementMode placement = wucp::FlyoutPlacementMode::Auto;

    if (horizontal) {
        if (nearFirstEdge) {
            point.Y = static_cast<float>(target.ActualHeight()) + kGap;
            placement = wucp::FlyoutPlacementMode::Bottom;
        } else {
            point.Y = -kGap;
            placement = wucp::FlyoutPlacementMode::Top;
        }
    } else {
        if (nearFirstEdge) {
            point.X = static_cast<float>(target.ActualWidth()) + kGap;
            placement = wucp::FlyoutPlacementMode::Right;
        } else {
            point.X = -kGap;
            placement = wucp::FlyoutPlacementMode::Left;
        }
    }

    wucp::FlyoutShowOptions options;
    options.Position(winrt::box_value(point).as<wf::IReference<wf::Point>>());
    options.Placement(placement);
    options.ShowMode(wucp::FlyoutShowMode::Standard);
    // Position the measured native presenter, rather than relying on ShowAt's
    // anchor, whose final placement includes framework offsets and clamping.
    auto weakRoot = winrt::make_weak(target.XamlRoot());
    auto weakTarget = winrt::make_weak(target);
    {
        auto eventSource = flyout;
        auto eventToken = eventSource.Opened([weakRoot, weakTarget](auto const& sender, auto const&) {
        if (g_unloading) return;
        try {
            auto root = weakRoot.get();
            auto target = weakTarget.get();
            if (root && target)
                PositionTrayMenuPopup(root, sender.template as<wuc::MenuFlyout>(), target);
        } catch (...) {
            Wh_Log(L"Menu placement failed: 0x%08X", winrt::to_hresult());
        }
    });
        g_contextMenuEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Opened(eventToken);
        });
    }
    flyout.ShowAt(target, options);
}


static bool ShowWinUiTrayContextMenu(wux::FrameworkElement const& target,
                                     ButtonKind kind) {
    if (!target) {
        return false;
    }
    try {
        // Menu event handlers belong to the current flyout. Revoke the old
        // set before replacing it so repeated right-clicks do not retain
        // delegates for every menu previously opened this session.
        if (g_activeTrayContextFlyout) g_activeTrayContextFlyout.Hide();
        g_activeTrayContextFlyout = nullptr;
        RevokeEvents(g_contextMenuEventRevokers);
        auto flyout = wuc::MenuFlyout();
        if (kind == ButtonKind::Bluetooth) {
            AppendWinUiBluetoothContextMenu(flyout);
        } else if (kind == ButtonKind::Sound) {
            AppendWinUiSoundContextMenu(flyout);
        } else if (kind == ButtonKind::Network) {
            AppendWinUiNetworkContextMenu(flyout);
        } else if (kind == ButtonKind::QuickSettings) {
            AppendWinUiQuickSettingsContextMenu(flyout);
        } else if (kind == ButtonKind::Battery) {
            AppendWinUiBatteryContextMenu(flyout);
        } else if (kind == ButtonKind::Project || kind == ButtonKind::Cast) {
            AppendWinUiContextItem(flyout.Items(), L"Display settings",
                                   TrayContextCommand::QuickSettingsDisplaySettings,
                                   L"\xE713");
        }

        // Optional groups must not leave leading, trailing or doubled dividers.
        auto items = flyout.Items();
        bool previousSeparator = true;
        for (uint32_t i = 0; i < items.Size();) {
            bool separator = !!items.GetAt(i).try_as<wuc::MenuFlyoutSeparator>();
            if (separator && (previousSeparator || i + 1 == items.Size())) {
                items.RemoveAt(i);
                continue;
            }
            previousSeparator = separator;
            ++i;
        }
        g_activeTrayContextFlyout = flyout;
        ShowWinUiFlyoutNearTaskbar(flyout, target);
        return true;
    } catch (...) {
        Wh_Log(L"WinUI context menu failed for %s: 0x%08X",
               ButtonKindName(kind), winrt::to_hresult());
        return false;
    }
}

static void ShowTrayContextMenu(wux::FrameworkElement const& target,
                                ButtonKind kind) {
    ShowWinUiTrayContextMenu(target, kind);
}

static bool TryParseButtonKind(std::wstring const& rawToken,
                               ButtonKind* kind) {
    std::wstring token = ToLower(Trim(rawToken));
    if (token == L"project") { *kind = ButtonKind::Project; return true; }
    if (token == L"cast") { *kind = ButtonKind::Cast; return true; }
    if (token == L"battery") {
        *kind = ButtonKind::Battery;
        return true;
    }
    if (token == L"bluetooth" || token == L"bt") {
        *kind = ButtonKind::Bluetooth;
        return true;
    }
    if (token == L"network" || token == L"wifi" || token == L"wi-fi") {
        *kind = ButtonKind::Network;
        return true;
    }
    if (token == L"sound" || token == L"audio" || token == L"volume") {
        *kind = ButtonKind::Sound;
        return true;
    }
    if (token == L"controlcenter" || token == L"quick_settings" || token == L"quicksettings" ||
        token == L"control_center" ||
        token == L"grouped") {
        *kind = ButtonKind::QuickSettings;
        return true;
    }
    return false;
}

static bool IsButtonKindVisible(ButtonKind kind) {
    switch (kind) {
        case ButtonKind::Bluetooth:
            return g_settings.showBluetoothButton;
        case ButtonKind::Network:
            return g_settings.showNetworkButton;
        case ButtonKind::Sound:
            return g_settings.showSoundButton;
        case ButtonKind::QuickSettings:
            return g_settings.showControlCenterButton;
        case ButtonKind::Battery:
            return g_settings.showBatteryButton;
        case ButtonKind::Project:
            return g_settings.showProjectButton;
        case ButtonKind::Cast:
            return g_settings.showCastButton;
        default:
            return false;
    }
}

static void AppendOrderedButtonKind(std::vector<ButtonKind>& order,
                                    bool used[],
                                    ButtonKind kind) {
    const size_t index = static_cast<size_t>(kind);
    if (index >= kButtonKindCount || used[index] || !IsButtonKindVisible(kind)) {
        return;
    }

    used[index] = true;
    order.push_back(kind);
}

static std::vector<ButtonKind> GetVisibleButtonOrder() {
    std::vector<ButtonKind> order;
    bool used[kButtonKindCount]{};

    size_t start = 0;
    while (start <= g_settings.buttonOrder.size()) {
        size_t comma = g_settings.buttonOrder.find(L',', start);
        std::wstring token = g_settings.buttonOrder.substr(
            start, comma == std::wstring::npos ? std::wstring::npos
                                               : comma - start);

        ButtonKind kind{};
        if (TryParseButtonKind(token, &kind)) {
            AppendOrderedButtonKind(order, used, kind);
        } else if (!Trim(token).empty()) {
            Wh_Log(L"Ignoring unknown buttonOrder entry: [%s].",
                   Trim(token).c_str());
        }

        if (comma == std::wstring::npos) {
            break;
        }
        start = comma + 1;
    }

    // Older saved order lists predate the optional buttons.
    for (auto kind : {ButtonKind::Project, ButtonKind::Cast})
        AppendOrderedButtonKind(order, used, kind);
    std::wstring orderLog;
    for (auto kind : order) {
        if (!orderLog.empty()) {
            orderLog += L",";
        }
        orderLog += ButtonKindName(kind);
    }
    Wh_Log(L"Resolved visible tray button order: %s", orderLog.c_str());

    return order;
}

static bool SoundUsesQuickSettings() {
    // The native output picker needs the same tracked close path as Quick
    // Settings; URI activation doesn't reliably toggle it closed.
    return _wcsicmp(g_settings.soundClickAction.c_str(), L"quick_settings") == 0 ||
           _wcsicmp(g_settings.soundClickAction.c_str(), L"sound_output") == 0;
}

static std::atomic<HWND> g_openedTrayFlyout[kButtonKindCount]{};
static std::atomic<ULONGLONG> g_openedTrayFlyoutTick[kButtonKindCount]{};
static std::atomic<ULONGLONG> g_trayFlyoutFocusHandoffUntil[kButtonKindCount]{};
static std::atomic<ULONGLONG> g_trayFlyoutGeneration{0};
static SRWLOCK g_trayFlyoutStateLock = SRWLOCK_INIT;
// Immersive shell windows aren't always returned by EnumWindows. Retain the
// identity learned from activation separately from the current toggle state.
// Access is protected by g_trayFlyoutStateLock; PID guards against HWND reuse.
static HWND g_knownTrayFlyout[kButtonKindCount]{};
static DWORD g_knownTrayFlyoutProcess[kButtonKindCount]{};

static bool IsTaskbarForeground(HWND hwnd) {
    wchar_t className[64]{};
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid == GetCurrentProcessId() &&
           GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
           (_wcsicmp(className, L"Shell_TrayWnd") == 0 ||
            _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0);
}

static bool IsTrayFlyoutActivationHelper(HWND hwnd) {
    wchar_t className[128]{};
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    // Network URI activation briefly focuses Explorer's activation broker.
    // It isn't an application switch or a flyout we should activate/dismiss.
    return pid == GetCurrentProcessId() &&
           GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
           _wcsicmp(className, L"ApplicationManager_DesktopShellWindow") == 0;
}

static void CALLBACK TrayFlyoutForegroundChanged(HWINEVENTHOOK, DWORD event,
                                                 HWND hwnd, LONG, LONG,
                                                 DWORD, DWORD) {
    if (event != EVENT_SYSTEM_FOREGROUND || g_unloading) return;
    // Out-of-context events can be delivered after a newer focus transition.
    if (hwnd != GetForegroundWindow()) return;
    if (IsTrayFlyoutActivationHelper(hwnd)) return;
    for (size_t i = 0; i < ARRAYSIZE(g_openedTrayFlyout); ++i) {
        const HWND recorded = g_openedTrayFlyout[i].load();
        if (recorded && recorded != hwnd) {
            wchar_t focusClass[128]{};
            GetClassNameW(hwnd, focusClass, ARRAYSIZE(focusClass));
            Wh_Log(L"Flyout focus transition: kind=%zu popup=%p foreground=%p class=%s taskbar=%d",
                   i, recorded, hwnd, focusClass, IsTaskbarForeground(hwnd));
            if (IsTaskbarForeground(hwnd)) {
                // Pointer activation precedes Tapped. Preserve this one click
                // even if Shell auto-dismisses its flyout while focusing tray.
                g_trayFlyoutFocusHandoffUntil[i] = GetTickCount64() + 500;
                continue;
            }
            if(g_disableFlyoutDismissal && recorded && IsWindowVisible(recorded))continue;
            g_openedTrayFlyout[i] = nullptr;
            g_openedTrayFlyoutTick[i] = 0;
            g_trayFlyoutFocusHandoffUntil[i] = 0;
        }
    }
    RequestTrayCheckedRefresh();
}

static bool IsShellHostedWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    DWORD processId{};
    GetWindowThreadProcessId(hwnd, &processId);
    HANDLE process = processId ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId) : nullptr;
    if (!process) return false;
    wchar_t path[MAX_PATH]{};
    DWORD length = ARRAYSIZE(path);
    const bool ok = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);
    PCWSTR name = ok ? wcsrchr(path, L'\\') : nullptr;
    name = name ? name + 1 : path;
    if (!ok) return false;
    if (_wcsicmp(name, L"explorer.exe") == 0) {
        // Explorer also owns Run, properties sheets and other shell dialogs.
        // Only its dedicated Control Center window is a toggle target.
        wchar_t className[128]{};
        return GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
               _wcsicmp(className, L"ControlCenterWindow") == 0;
    }
    return _wcsicmp(name, L"ShellHost.exe") == 0 ||
           _wcsicmp(name, L"ShellExperienceHost.exe") == 0;
}

static bool IsRecordedTrayFlyout(HWND hwnd) {
    wchar_t className[128]{};
    if (!hwnd || !IsShellHostedWindow(hwnd) ||
        !GetClassNameW(hwnd, className, ARRAYSIZE(className))) return false;
    // A flyout can have different shell window classes between builds (some
    // are Explorer-hosted), but it is never a taskbar, desktop or folder.
    return _wcsicmp(className, L"Shell_TrayWnd") != 0 &&
           _wcsicmp(className, L"Shell_SecondaryTrayWnd") != 0 &&
           _wcsicmp(className, L"CabinetWClass") != 0 &&
           _wcsicmp(className, L"Progman") != 0 &&
           _wcsicmp(className, L"WorkerW") != 0;
}

static bool IsTrayFlyoutVisible(HWND hwnd) {
    if (!IsWindowVisible(hwnd)) return false;
    DWORD cloaked = 0;
    // CoreWindow hosts can retain WS_VISIBLE while the compositor hides them.
    return FAILED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) || !cloaked;
}

static void CALLBACK TrayFlyoutVisibilityChanged(HWINEVENTHOOK,DWORD,HWND window,
                                                  LONG object,LONG child,DWORD,DWORD) {
    if(g_unloading || !window || object!=OBJID_WINDOW || child!=CHILDID_SELF)return;
    for(auto const& tracked:g_openedTrayFlyout)if(tracked.load()==window){RequestTrayCheckedRefresh();return;}
}

static void DismissTrayFlyoutAsync(size_t index, HWND opened,
                                   ULONGLONG generation) {
    const bool stylingClose=g_disableFlyoutDismissal.load();
    HANDLE worker = StartOwnedWorker([index, opened, generation, stylingClose] {
        HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
        Wh_Log(L"Flyout dismiss worker: kind=%zu popup=%p foreground=%p visible=%d generation=%llu current=%llu valid=%d",
               index, opened, GetForegroundWindow(), IsTrayFlyoutVisible(opened),
               generation, g_trayFlyoutGeneration.load(), IsRecordedTrayFlyout(opened));
        if (!taskbar || g_unloading || generation != g_trayFlyoutGeneration.load() ||
            !IsRecordedTrayFlyout(opened))
            return;
        struct ExplicitClose {
            HANDLE event=nullptr;HWND window=nullptr;bool property=false;
            ~ExplicitClose(){if(property)RemovePropW(window,NativeFlyoutDismissal::kExplicitCloseProperty);if(event)CloseHandle(event);}
        } explicitClose;
        if(stylingClose) {
            DWORD process=0;GetWindowThreadProcessId(opened,&process);
            if(!process)return;
            explicitClose.window=opened;
            explicitClose.property=SetPropW(opened,NativeFlyoutDismissal::kExplicitCloseProperty,reinterpret_cast<HANDLE>(1))!=FALSE;
            explicitClose.event=CreateEventW(nullptr,TRUE,TRUE,NativeFlyoutDismissal::ExplicitCloseEventName(process).c_str());
            const bool signaled=explicitClose.event && SetEvent(explicitClose.event);
            if(!signaled && !explicitClose.property) {
                Wh_Log(L"Cannot authorize explicit flyout dismissal: %lu",GetLastError());return;
            }
        }
        if (IsTrayFlyoutVisible(opened)) {
            HWND foreground = GetForegroundWindow();
            if (foreground != opened) {
                if (!stylingClose && !IsTaskbarForeground(foreground) &&
                    !IsTrayFlyoutActivationHelper(foreground)) return;
                // Focusing an already-foreground taskbar produces no
                // deactivation. Activate this exact popup first, then wait
                // off the UI thread for the cross-thread activation to finish.
                if (!SetForegroundWindow(opened)) {
                    Wh_Log(L"Cannot activate tracked flyout for dismissal: %p", opened);
                    return;
                }
                const auto deadline = GetTickCount64() + 500;
                while (!g_unloading && generation == g_trayFlyoutGeneration.load() &&
                       IsTrayFlyoutVisible(opened) &&
                       GetForegroundWindow() != opened &&
                       GetTickCount64() < deadline) {
                    const HWND foreground = GetForegroundWindow();
                    if (!stylingClose && !IsTaskbarForeground(foreground) &&
                        !IsTrayFlyoutActivationHelper(foreground)) return;
                    Sleep(5);
                }
            }
            if (g_unloading || generation != g_trayFlyoutGeneration.load()) return;
            if (IsTrayFlyoutVisible(opened) &&
                (GetForegroundWindow() != opened || !SetForegroundWindow(taskbar))) {
                Wh_Log(L"Tracked flyout dismissal could not change focus: %p", opened);
                return;
            }
            const auto deadline = GetTickCount64() + 500;
            while (!g_unloading && generation == g_trayFlyoutGeneration.load() &&
                   IsTrayFlyoutVisible(opened) && GetTickCount64() < deadline)
                Sleep(10);
        }
        if (g_unloading || generation != g_trayFlyoutGeneration.load()) return;
        if (IsTrayFlyoutVisible(opened)) {
            Wh_Log(L"Tracked flyout is still visible after deactivation: %p", opened);
            return;
        }
        AcquireSRWLockExclusive(&g_trayFlyoutStateLock);
        if (generation == g_trayFlyoutGeneration.load()) {
            g_openedTrayFlyout[index] = nullptr;
            g_openedTrayFlyoutTick[index] = 0;
            g_trayFlyoutFocusHandoffUntil[index] = 0;
        }
        ReleaseSRWLockExclusive(&g_trayFlyoutStateLock);
        RequestTrayCheckedRefresh();
        Wh_Log(L"Dismissed tracked tray flyout: %p", opened);
    });
    if (worker) CloseHandle(worker);
}

static void CaptureOpenedTrayFlyoutAsync(ButtonKind kind, ULONGLONG generation,
                                         ULONGLONG requestedAt) {
    AcquireSRWLockExclusive(&g_trayFlyoutStateLock);
    if (g_unloading || generation != g_trayFlyoutGeneration.load()) {
        ReleaseSRWLockExclusive(&g_trayFlyoutStateLock);
        return;
    }
    const size_t index = static_cast<size_t>(kind);
    g_openedTrayFlyout[index] = nullptr;
    g_openedTrayFlyoutTick[index] = 0;
    g_trayFlyoutFocusHandoffUntil[index] = 0;
    ReleaseSRWLockExclusive(&g_trayFlyoutStateLock);
    HANDLE thread = StartOwnedWorker([kind, index, generation, requestedAt] {
        const HWND initialForeground = GetForegroundWindow();
        // Activation and device discovery can overlap. Give every shell flyout
        // the focus needed for native dismiss-on-deactivate as soon as its
        // window appears, rather than waiting for its contents to finish.
        const auto deadline = GetTickCount64() + 6000;
        while (!g_unloading && generation == g_trayFlyoutGeneration.load() &&
               GetTickCount64() < deadline) {
            HWND hwnd = GetForegroundWindow();
            if (!IsRecordedTrayFlyout(hwnd) || !IsTrayFlyoutVisible(hwnd)) {
                // URI activation can show Control Center without activating
                // it. Foreground-only capture then misses it altogether, and
                // Windows never starts its normal dismiss-on-deactivate path.
                // Stop if the user has already switched to another window.
                if (hwnd != initialForeground && !IsTaskbarForeground(hwnd) &&
                    !IsTrayFlyoutActivationHelper(hwnd)) return;
                struct Search {
                    HWND window{};
                    unsigned count{};
                    bool network = false;
                } search;
                search.network = kind == ButtonKind::Network;
                AcquireSRWLockShared(&g_trayFlyoutStateLock);
                const HWND known = g_knownTrayFlyout[index];
                const DWORD knownProcess = g_knownTrayFlyoutProcess[index];
                ReleaseSRWLockShared(&g_trayFlyoutStateLock);
                DWORD process = 0;
                GetWindowThreadProcessId(known, &process);
                if (known && process == knownProcess &&
                    IsTrayFlyoutVisible(known) && IsRecordedTrayFlyout(known)) {
                    search.window = known;
                    search.count = 1;
                }
                if (!search.count) {
                    EnumWindows([](HWND window, LPARAM param) -> BOOL {
                        auto& result = *reinterpret_cast<Search*>(param);
                        wchar_t name[128]{};
                        if (IsTrayFlyoutVisible(window) &&
                            GetClassNameW(window, name, ARRAYSIZE(name)) &&
                            (_wcsicmp(name, L"ControlCenterWindow") == 0 ||
                             (result.network && _wcsicmp(name, L"Windows.UI.Core.CoreWindow") == 0)) &&
                            IsRecordedTrayFlyout(window)) {
                            result.window = window;
                            ++result.count;
                        }
                        return TRUE;
                    }, reinterpret_cast<LPARAM>(&search));
                }
                // Never activate an ambiguous or unrelated shell window.
                if (search.count == 1 && GetForegroundWindow() == hwnd &&
                    generation == g_trayFlyoutGeneration.load()) {
                    if (SetForegroundWindow(search.window))
                        hwnd = GetForegroundWindow();
                    // Track the identified popup even if Windows hasn't
                    // completed activation yet. A repeated tray click can
                    // then dismiss it while the taskbar retains focus.
                    if (!IsRecordedTrayFlyout(hwnd)) hwnd = search.window;
                }
            }
            if (generation != g_trayFlyoutGeneration.load()) return;
            if (IsTrayFlyoutVisible(hwnd) && IsRecordedTrayFlyout(hwnd)) {
                AcquireSRWLockExclusive(&g_trayFlyoutStateLock);
                const bool current = generation == g_trayFlyoutGeneration.load();
                if (current) {
                    g_openedTrayFlyout[index] = hwnd;
                    g_openedTrayFlyoutTick[index] = GetTickCount64();
                    g_knownTrayFlyout[index] = hwnd;
                    GetWindowThreadProcessId(hwnd, &g_knownTrayFlyoutProcess[index]);
                }
                ReleaseSRWLockExclusive(&g_trayFlyoutStateLock);
                if (!current) return;
                RequestTrayCheckedRefresh();
                Wh_Log(L"Tracked %s flyout after %llu ms: %p",
                       ButtonKindName(kind), GetTickCount64() - requestedAt, hwnd);
                return;
            }
            Sleep(25);
        }
    });
    if (thread) CloseHandle(thread);
}

// Battery panels run entirely inside the mod. No redistributed runtime,
// generated assembly, companion process or installed asset is required.
// Independent presentation experiments for the Battery usage page.
static constexpr bool kMatchBatteryDetailsText = true;
static constexpr bool kShowSettingsBadge = true;

struct PowerIconPixels {
    int width=0,height=0;
    std::vector<BYTE> bgra;
};
struct EmbeddedBatteryApp {
    std::wstring name;
    double percent=0;
    std::shared_ptr<const PowerIconPixels> icon;
    bool system=false;
};
struct EmbeddedBatteryData {
    unsigned usageGeneration=0;
    SYSTEM_POWER_STATUS power{255, 255, 255, 0, MAXDWORD, MAXDWORD};
    int mode = -1;
    ULONGLONG modeSerial = 0;
    double current = -1, full = -1, design = -1;
    int cycles = -1;
    std::wstring chargeEstimate;
    std::vector<EmbeddedBatteryApp> apps;
    ULONGLONG revision = 0;
};
static SRWLOCK g_embeddedBatteryDataLock = SRWLOCK_INIT;
[[clang::no_destroy]] static EmbeddedBatteryData g_embeddedBatteryData;
static std::atomic<bool> g_embeddedBatteryCollecting{false};
static std::atomic<ULONGLONG> g_embeddedBatteryNextRead{0};
static std::atomic<bool> g_embeddedBatteryVisible{false};
static std::atomic<bool> g_embeddedBatteryNeedsDetails{false};
static std::atomic<bool> g_embeddedBatteryNeedsUsage{false};
static std::atomic<DWORD> g_embeddedBatteryWriteError{0};
static std::atomic<bool> g_embeddedBatteryWriting{false};
static std::atomic<ULONGLONG> g_embeddedBatteryModeSerial{0};
static SRWLOCK g_embeddedBatteryWriteLock = SRWLOCK_INIT;
static std::optional<std::pair<int, bool>> g_embeddedBatteryModeRequest;
static const GUID kEmbeddedBatteryModes[]{
    {0x961cc777,0x2547,0x4f9d,{0x81,0x74,0x7d,0x86,0x18,0x1b,0x8a,0x7a}},
    {}, {0xded574b5,0x45a0,0x4f42,{0x87,0x37,0x46,0x34,0x5c,0x09,0xc2,0x38}}};
static constexpr PCWSTR kEmbeddedBatteryModeNames[]{
    L"Best power efficiency", L"Balanced", L"Best performance"};

static EmbeddedBatteryData EmbeddedBatterySnapshot() {
    AcquireSRWLockShared(&g_embeddedBatteryDataLock);
    struct Unlock {~Unlock(){ReleaseSRWLockShared(&g_embeddedBatteryDataLock);}} unlock;
    auto copy = g_embeddedBatteryData;
    return copy;
}
static ULONGLONG BatteryFileTimeNow() {
    FILETIME time{}; GetSystemTimeAsFileTime(&time);
    return (static_cast<ULONGLONG>(time.dwHighDateTime) << 32) | time.dwLowDateTime;
}
static bool EmbeddedBatteryPresent(SYSTEM_POWER_STATUS const& power) {
    return power.BatteryFlag != 255 && !(power.BatteryFlag & 128);
}
static int ReadEmbeddedBatteryMode(SYSTEM_POWER_STATUS const& supply) {
    if (!EmbeddedBatteryPresent(supply) || supply.ACLineStatus > 1) return -1;
    HMODULE module = LoadLibraryExW(L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return -1;
    using GetMode = DWORD(WINAPI*)(GUID*);
    auto get = reinterpret_cast<GetMode>(GetProcAddress(module, supply.ACLineStatus == 1
        ? "PowerGetUserConfiguredACPowerMode" : "PowerGetUserConfiguredDCPowerMode"));
    GUID mode{}; int result = -1;
    if (get && get(&mode) == 0)
        for (int i=0; i<3; ++i) if (IsEqualGUID(mode,kEmbeddedBatteryModes[i])) result=i;
    FreeLibrary(module);
    return result;
}

// The same read-only Settings property used by the companion. All objects
// are created, read and released in this worker's apartment.
static std::wstring ReadEmbeddedChargeEstimate() {
    try {
        HMODULE module=LoadLibraryExW(L"SettingsHandlers_OneCore_BatterySaver.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        if(!module)return {};
        struct Library {HMODULE module;~Library(){FreeLibrary(module);}} library{module};
        using GetSetting=HRESULT(WINAPI*)(HSTRING,::IInspectable**);
        auto get=reinterpret_cast<GetSetting>(GetProcAddress(module,"GetSetting"));
        if(!get)return {};
        winrt::hstring name{L"SystemSettings_BatterySaver_LandingPage_EstimatedTimeRemaining"};
        winrt::com_ptr<::IInspectable> raw;
        winrt::check_hresult(get(reinterpret_cast<HSTRING>(winrt::get_abi(name)),raw.put()));
        auto item=raw.as<BatterySettingItem>();
        auto read = [&](PCWSTR name) {
            winrt::hstring key{name}; wf::IInspectable value{nullptr};
            winrt::check_hresult(item->GetValue(reinterpret_cast<HSTRING>(winrt::get_abi(key)),
                reinterpret_cast<::IInspectable**>(winrt::put_abi(value))));
            return std::wstring(winrt::unbox_value<winrt::hstring>(value));
        };
        if (read(L"EstimatedTimeRemainingLable") != L"BatterySaver_LandingPage_BatteryLife_EstimatedTime_ChargingLabel") return {};
        auto text = read(L"EstimatedTimeRemaining");
        if (text.size()>96 || !std::any_of(text.begin(),text.end(),iswdigit)) return {};
        return text;
    } catch (...) { return {}; }
}

static void ReadEmbeddedBatteryHealth(EmbeddedBatteryData& data) {
    // WMI exposes measured capacities, including multi-battery machines.
    // Unknown values stay unknown; current capacity is never estimated.
    try {
        winrt::com_ptr<IWbemLocator> locator;
        winrt::check_hresult(CoCreateInstance(CLSID_WbemLocator,nullptr,CLSCTX_INPROC_SERVER,
            IID_IWbemLocator,locator.put_void()));
        winrt::com_ptr<IWbemServices> services;
        BSTR ns = SysAllocString(L"ROOT\\WMI");
        HRESULT hr = locator->ConnectServer(ns,nullptr,nullptr,nullptr,0,nullptr,nullptr,services.put());
        SysFreeString(ns); winrt::check_hresult(hr);
        winrt::check_hresult(CoSetProxyBlanket(services.get(),RPC_C_AUTHN_WINNT,RPC_C_AUTHZ_NONE,
            nullptr,RPC_C_AUTHN_LEVEL_CALL,RPC_C_IMP_LEVEL_IMPERSONATE,nullptr,EOAC_NONE));
        auto number = [&](PCWSTR query, PCWSTR property, bool sum) -> double {
            BSTR language = SysAllocString(L"WQL"), text = SysAllocString(query);
            winrt::com_ptr<IEnumWbemClassObject> rows;
            HRESULT result = services->ExecQuery(language,text,WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
                nullptr,rows.put());
            SysFreeString(language); SysFreeString(text);
            if (FAILED(result)) return -1;
            double value = -1;
            for (unsigned i=0; i<32 && !g_unloading; ++i) {
                winrt::com_ptr<IWbemClassObject> row; ULONG count=0;
                result=rows->Next(250,1,row.put(),&count);
                if (FAILED(result) || !count) break;
                VARIANT raw{},converted{}; VariantInit(&raw); VariantInit(&converted);
                if (SUCCEEDED(row->Get(property,0,&raw,nullptr,nullptr)) &&
                    SUCCEEDED(VariantChangeType(&converted,&raw,0,VT_UI4))) {
                    const DWORD n=converted.ulVal;
                    if (n != MAXDWORD && (!sum || n)) value=sum ? (std::max)(0.,value)+n : (std::max)(value,double(n));
                }
                VariantClear(&converted); VariantClear(&raw);
            }
            return value;
        };
        const double current=number(L"SELECT RemainingCapacity FROM BatteryStatus",L"RemainingCapacity",true);
        const double full=number(L"SELECT FullChargedCapacity FROM BatteryFullChargedCapacity",L"FullChargedCapacity",true);
        const double design=number(L"SELECT DesignedCapacity FROM BatteryStaticData",L"DesignedCapacity",true);
        const double cycles=number(L"SELECT CycleCount FROM BatteryCycleCount",L"CycleCount",false);
        data.current=current<0 ? -1 : current/1000.; data.full=full<0 ? -1 : full/1000.;
        data.design=design<0 ? -1 : design/1000.; data.cycles=static_cast<int>(cycles);
    } catch (...) { Wh_Log(L"Battery details unavailable: 0x%08X",winrt::to_hresult()); }
}

// Runs only Windows' own powercfg.exe. No helper is distributed with the mod.
// Every wait is bounded and observes unload; stdout/stderr cannot fill a pipe.
static bool RunEmbeddedBatteryReport(std::wstring const& output) {
    wchar_t system[MAX_PATH]{};
    if (!GetSystemDirectoryW(system,ARRAYSIZE(system))) return false;
    auto executable=std::wstring(system)+L"\\powercfg.exe";
    auto command=L"\""+executable+L"\" /batteryreport /duration 3 /output \""+output+L"\"";
    STARTUPINFOW startup{sizeof(startup)}; startup.dwFlags=STARTF_USESHOWWINDOW; startup.wShowWindow=SW_HIDE;
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(executable.c_str(),command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,
        nullptr,nullptr,&startup,&process)) return false;
    CloseHandle(process.hThread);
    const auto deadline=GetTickCount64()+8000;
    bool done=false;
    while (!g_unloading && GetTickCount64()<deadline) {
        if (WaitForSingleObject(process.hProcess,50)==WAIT_OBJECT_0) { done=true; break; }
    }
    if (!done) { TerminateProcess(process.hProcess,ERROR_CANCELLED); WaitForSingleObject(process.hProcess,1000); }
    DWORD code=MAXDWORD; GetExitCodeProcess(process.hProcess,&code); CloseHandle(process.hProcess);
    return done && code==0;
}
static std::atomic<bool> g_embeddedBatteryReportRunning{false};
static std::wstring EmbeddedBatteryReportPath() {
    wchar_t storage[MAX_PATH]{};
    if (!Wh_GetModStoragePath(storage, ARRAYSIZE(storage))) return {};
    const int result = SHCreateDirectoryExW(nullptr, storage, nullptr);
    if (result != ERROR_SUCCESS && result != ERROR_ALREADY_EXISTS) {
        Wh_Log(L"Cannot create battery report storage: %d", result);
        return {};
    }
    return std::wstring(storage) + L"\\battery-report.html";
}

template<class T> static bool ReadBatteryAbi(const void* ptr,T& value) {
    SIZE_T size=0;
    return ptr && ReadProcessMemory(GetCurrentProcess(),ptr,&value,sizeof(value),&size) && size==sizeof(value);
}
static std::wstring ReadBatteryAbiString(const wchar_t* ptr) {
    if (!ptr) return {};
    std::wstring result;
    for (size_t i=0;i<4096;++i) {
        wchar_t ch{}; if (!ReadBatteryAbi(ptr+i,ch)) return {};
        if (!ch) return result; result+=ch;
    }
    return {};
}
// Resolve E3 identities in the collector's STA. Only immutable pixel data
// crosses to the tray dispatcher. Never load an executable to get its icon.
namespace PowerApps {
using Item=winrt::com_ptr<IShellItem2>;
static std::wstring Lower(std::wstring text) {
    if(!text.empty())CharLowerBuffW(text.data(),static_cast<DWORD>(text.size()));
    return text;
}
static std::wstring Property(IShellItem2* item,PROPERTYKEY const& key) {
    PWSTR value=nullptr;
    if(!item || FAILED(item->GetString(key,&value)) || !value)return {};
    auto result=std::wstring(value);CoTaskMemFree(value);return result;
}
static std::wstring DisplayName(IShellItem2* item) {
    PWSTR value=nullptr;
    if(!item || FAILED(item->GetDisplayName(SIGDN_NORMALDISPLAY,&value)) || !value)return {};
    auto result=std::wstring(value);CoTaskMemFree(value);return result;
}
// Ask the shell for the generic .exe artwork even if the original executable
// has disappeared. Request the same 48px image-list entry used by Explorer.
static std::shared_ptr<const PowerIconPixels> GenericApplicationIcon() {
    SHFILEINFOW info{};
    if(!SHGetFileInfoW(L"application.exe",FILE_ATTRIBUTE_NORMAL,&info,sizeof(info),
                       SHGFI_USEFILEATTRIBUTES|SHGFI_SYSICONINDEX))return {};
    winrt::com_ptr<IImageList> list;
    HICON icon=nullptr;
    if(FAILED(SHGetImageList(SHIL_EXTRALARGE,IID_PPV_ARGS(list.put()))) ||
       FAILED(list->GetIcon(info.iIcon,ILD_TRANSPARENT,&icon)) || !icon)return {};
    struct Dispose {HICON h;~Dispose(){DestroyIcon(h);}} dispose{icon};
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::com_ptr<IWICBitmap> bitmap;
    winrt::com_ptr<IWICBitmapSource> source;
    if(FAILED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,
                               IID_PPV_ARGS(factory.put()))) ||
       FAILED(factory->CreateBitmapFromHICON(icon,bitmap.put())) ||
       FAILED(WICConvertBitmapSource(GUID_WICPixelFormat32bppPBGRA,bitmap.get(),source.put())))return {};
    UINT width=0,height=0;
    if(FAILED(source->GetSize(&width,&height)) || !width || !height || width>256 || height>256)return {};
    auto result=std::make_shared<PowerIconPixels>();
    result->width=width;result->height=height;
    result->bgra.resize(width*height*4);
    if(FAILED(source->CopyPixels(nullptr,4*width,4*width*height,result->bgra.data())))return {};
    return result;
}
static auto ReadIcon(Item const& item) -> std::shared_ptr<const PowerIconPixels> {
    if(!item)return {};
    auto factory=item.try_as<IShellItemImageFactory>();if(!factory)return {};
    HBITMAP image=nullptr;
    if(FAILED(factory->GetImage({48,48},SIIGBF_ICONONLY,&image)) || !image)return {};
    struct Release {HBITMAP h;~Release(){DeleteObject(h);}} release{image};
    BITMAP bm{};
    if(!GetObjectW(image,sizeof(bm),&bm) || bm.bmWidth<1 || bm.bmWidth>256 ||
       bm.bmHeight<1 || bm.bmHeight>256)return {};
    auto icon=std::make_shared<PowerIconPixels>();
    icon->width=bm.bmWidth;icon->height=bm.bmHeight;
    icon->bgra.resize(size_t(icon->width)*icon->height*4);
    BITMAPINFO info{};
    info.bmiHeader={sizeof(BITMAPINFOHEADER),bm.bmWidth,-bm.bmHeight,1,32,BI_RGB};
    auto dc=GetDC(nullptr);if(!dc)return {};
    auto lines=GetDIBits(dc,image,0,bm.bmHeight,icon->bgra.data(),&info,DIB_RGB_COLORS);
    ReleaseDC(nullptr,dc);if(lines!=bm.bmHeight)return {};
    // IShellItemImageFactory returns straight BGRA. XAML WriteableBitmap
    // consumes premultiplied BGRA, including at transparent antialiased edges.
    bool visible=false;
    for(size_t i=0;i<icon->bgra.size();i+=4){
        BYTE* pixel=icon->bgra.data()+i;
        const auto alpha=pixel[3];
        if(alpha)visible=true;
        if(alpha!=255)for(int c=0;c<3;++c)pixel[c]=BYTE((pixel[c]*alpha+127)/255);
    }
    return visible ? icon : nullptr;
}
struct Resolver {
    std::unordered_map<std::wstring,Item> catalog;
    std::vector<std::pair<std::wstring,std::wstring>> drives;
    std::wstring windows;
    Resolver(){
        wchar_t dir[MAX_PATH]{};GetWindowsDirectoryW(dir,ARRAYSIZE(dir));
        windows=Lower(dir)+L"\\";
        for(wchar_t letter=L'A';letter<=L'Z';++letter) {
            wchar_t drive[]{letter,L':',0};wchar_t path[1024]{};
            if(GetDriveTypeW((std::wstring(drive)+L"\\").c_str())==DRIVE_FIXED &&
               QueryDosDeviceW(drive,path,ARRAYSIZE(path)))drives.emplace_back(Lower(path)+L"\\",Lower(drive)+L"\\");
        }
        // AppsFolder resolves localized package names and scale-appropriate logos,
        // including older package versions still in the 24-hour history.
        Item folder;
        if(FAILED(SHCreateItemFromParsingName(L"shell:AppsFolder",nullptr,IID_PPV_ARGS(folder.put()))))return;
        winrt::com_ptr<IEnumShellItems> items;
        if(FAILED(folder->BindToHandler(nullptr,BHID_EnumItems,IID_PPV_ARGS(items.put()))))return;
        while(!g_unloading){
            winrt::com_ptr<IShellItem> child;
            if(items->Next(1,child.put(),nullptr)!=S_OK)break;
            auto item=child.try_as<IShellItem2>();if(!item)continue;
            auto app=Lower(Property(item.get(),PKEY_AppUserModel_ID));
            auto sep=app.find(L'!');
            if(sep!=std::wstring::npos){
                catalog.try_emplace(app,item);
                catalog.try_emplace(app.substr(0,sep),item);
            }
            auto path=Lower(Property(item.get(),PKEY_Link_TargetParsingPath));
            if(path.ends_with(L".exe") && path!=windows+L"explorer.exe" &&
               Property(item.get(),PKEY_Link_Arguments).empty())catalog.try_emplace(path,item);
        }
    }
    std::wstring Key(std::wstring text) const {
        text=Lower(std::move(text));
        for(auto const& [device,drive]:drives)if(text.starts_with(device))return drive+text.substr(device.size());
        if(text.starts_with(L"\\??\\"))text.erase(0,4);
        if(text.find(L'\\')!=std::wstring::npos)return text;
        auto bang=text.find(L'!');
        if(bang!=std::wstring::npos && catalog.contains(text))return text;
        if(bang!=std::wstring::npos)text.resize(bang);
        const auto first=text.find(L'_'),last=text.rfind(L'_');
        if(first!=std::wstring::npos && last>first && text.size()-last==14)
            return text.substr(0,first)+text.substr(last);
        return text;
    }
    EmbeddedBatteryApp Resolve(std::wstring const& key,double used,bool icons) {
        auto filename=std::wstring(PathFindFileNameW(key.c_str()));
        auto hit=catalog.find(key);
        const bool desktop=key.size()>3 && key[1]==L':' && key[2]==L'\\' && key.ends_with(L".exe");
        // Infrastructure with no launchable app belongs in the system bucket.
        if(hit==catalog.end() && (key.starts_with(windows+L"system32\\") ||
           key.starts_with(windows+L"syswow64\\") || key.starts_with(windows+L"systemapps\\") ||
           filename==L"msedgewebview2.exe" || filename==L"runtimebroker.exe" ||
           filename==L"backgroundtaskhost.exe"))return {{},used,{},true};
        Item item;
        if(hit!=catalog.end())item=hit->second;
        else if(desktop && GetDriveTypeW(key.substr(0,3).c_str())==DRIVE_FIXED)
            SHCreateItemFromParsingName(key.c_str(),nullptr,IID_PPV_ARGS(item.put()));
        auto name=hit!=catalog.end()?DisplayName(item.get()):Property(item.get(),PKEY_FileDescription);
        if(name.empty())name=DisplayName(item.get());
        if(name.size()>4 && Lower(name).ends_with(L".exe"))name.resize(name.size()-4);
        if(name.empty()){
            if(filename.ends_with(L".exe"))filename.resize(filename.size()-4);
            else if(auto pos=filename.find(L'_');pos!=std::wstring::npos)filename.resize(pos);
            name=filename;
        }
        if(name.empty())return {{},used,{},true};
        return {std::move(name),used,(icons && item)?ReadIcon(item):nullptr};
    }
};
static std::vector<EmbeddedBatteryApp> Aggregate(std::unordered_map<std::wstring,double> const& raw,double system) {
    if(raw.empty() && !system)return {};
    Resolver resolver;
    std::unordered_map<std::wstring,double> groups;
    double total=system;
    for(auto const& [id,energy]:raw){groups[resolver.Key(id)]+=energy;total+=energy;}
    if(!std::isfinite(total)||total<=0)return {};
    std::vector<EmbeddedBatteryApp> apps;
    for(auto const& [key,energy]:groups){
        if(g_unloading)return {};
        auto app=resolver.Resolve(key,energy,energy>=total*.003);
        if(app.system){system+=energy;continue;}
        auto same=std::find_if(apps.begin(),apps.end(),[&](auto const& a){
            return _wcsicmp(a.name.c_str(),app.name.c_str())==0;
        });
        if(same==apps.end())apps.push_back(std::move(app));
        else {same->percent+=energy;if(!same->icon)same->icon=app.icon;}
    }
    if(system>0){
        std::shared_ptr<const PowerIconPixels> badge;
        if constexpr(kShowSettingsBadge) {
            // Use Settings' installed artwork at the current Windows version.
            auto it=resolver.catalog.find(L"windows.immersivecontrolpanel_cw5n1h2txyewy");
            if(it!=resolver.catalog.end())badge=ReadIcon(it->second);
            if(!badge) {
                Item settings;
                auto exe=resolver.windows+L"immersivecontrolpanel\\systemsettings.exe";
                if(SUCCEEDED(SHCreateItemFromParsingName(exe.c_str(),nullptr,IID_PPV_ARGS(settings.put()))))
                    badge=ReadIcon(settings);
            }
        }
        apps.push_back({L"System + services",system,std::move(badge),true});
    }
    for(auto& app:apps)app.percent=100*app.percent/total;
    std::erase_if(apps,[](auto const& app){return app.percent<0.3;});
    std::shared_ptr<const PowerIconPixels> generic;
    for(auto& app:apps)if(!app.system && !app.icon){
        if(!generic)generic=GenericApplicationIcon();
        app.icon=generic;
    }
    return apps;
}
} // namespace PowerApps



static std::vector<EmbeddedBatteryApp> ReadEmbeddedAppPowerUsage() {
    // This private x64 E3 schema was verified on build 26300 only. Fail
    // closed on other builds, missing exports, access denial or schema drift.
    using Version = LONG(WINAPI*)(OSVERSIONINFOW*);
    auto version=reinterpret_cast<Version>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"RtlGetVersion"));
    OSVERSIONINFOW os{sizeof(os)};
    if (!version || version(&os)!=0 || os.dwBuildNumber!=26300 || sizeof(void*)!=8) return {};
    HMODULE module=LoadLibraryExW(L"srumapi.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return {};
    struct Library { HMODULE module; ~Library(){FreeLibrary(module);} } library{module};
    using Query=DWORD(WINAPI*)(int,SYSTEMTIME*,SYSTEMTIME*,DWORD,void*,void**);
    using Free=void(WINAPI*)(void*);
    auto query=reinterpret_cast<Query>(GetProcAddress(module,"SruQueryStatsEx"));
    auto release=reinterpret_cast<Free>(GetProcAddress(module,"SruFreeRecordSet"));
    if (!query || !release) return {};
    HANDLE token=nullptr;
    if (!OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&token)) return {};
    DWORD tokenSize=0; GetTokenInformation(token,TokenUser,nullptr,0,&tokenSize);
    std::vector<BYTE> user(tokenSize);
    const bool userKnown=GetTokenInformation(token,TokenUser,user.data(),tokenSize,&tokenSize)!=FALSE;
    CloseHandle(token); if (!userKnown) return {};
    SYSTEMTIME from{},to{}; GetSystemTime(&to);
    ULONGLONG begin=BatteryFileTimeNow()-86400ULL*10000000;
    FILETIME beginTime{static_cast<DWORD>(begin),static_cast<DWORD>(begin>>32)};
    FileTimeToSystemTime(&beginTime,&from);
    void* raw=nullptr;
    const DWORD result=query(7,&from,&to,1,nullptr,&raw);
    struct Records { void* data; Free free; ~Records(){if(data)free(data);} } owner{raw,release};
    if (result || !raw) return {};
    struct Set { WORD count; BYTE pad[6]; const BYTE* records; } set{};
    struct Record { SYSTEMTIME time; DWORD appType; DWORD pad; const wchar_t* app; ULONGLONG sidSize;
        const void* sid; WORD count; BYTE pad2[6]; const BYTE* columns; };
    struct Column { WORD index; WORD pad; DWORD type; DWORD length; DWORD pad2; const BYTE* blob; };
    static_assert(sizeof(Record)==64 && sizeof(Column)==24 && offsetof(Record,columns)==56);
    if (!ReadBatteryAbi(raw,set) || !set.records) return {};
    std::unordered_map<std::wstring,double> energy;
    double system=0;
    for (unsigned i=0;i<set.count && !g_unloading;++i) {
        Record record{}; Column column{};
        if (!ReadBatteryAbi(set.records+i*sizeof(Record),record) || record.appType>2 || record.count!=1 ||
            !ReadBatteryAbi(record.columns,column) || column.index!=0 || column.type!=3 ||
            column.length<16 || column.length>256 || record.sidSize<8 || record.sidSize>68) continue;
        std::vector<BYTE> blob(column.length),sid(static_cast<size_t>(record.sidSize)); SIZE_T read=0;
        if (!ReadProcessMemory(GetCurrentProcess(),column.blob,blob.data(),blob.size(),&read) || read!=blob.size() ||
            !ReadProcessMemory(GetCurrentProcess(),record.sid,sid.data(),sid.size(),&read) || read!=sid.size() ||
            sid.size()<8 || 8u+4u*sid[1]>sid.size() ||
            !IsValidSid(sid.data()) || GetLengthSid(sid.data())>sid.size()) continue;
        const bool services=IsWellKnownSid(sid.data(),WinLocalSystemSid) || IsWellKnownSid(sid.data(),WinLocalServiceSid) ||
            IsWellKnownSid(sid.data(),WinNetworkServiceSid);
        if (!services && !EqualSid(sid.data(),reinterpret_cast<TOKEN_USER*>(user.data())->User.Sid)) continue;
        WORD mask=0; DWORD duration=0; memcpy(&mask,blob.data()+8,2); memcpy(&duration,blob.data()+4,4);
        if (!(blob[0]&1) || (mask&~0x07fc) || !duration) continue;
        size_t offset=16+(blob[1]&8); double used=0; bool valid=true;
        for (int bit=2;bit<=10;++bit) if(mask&(1<<bit)) {
            if (offset+8>blob.size()) {valid=false;break;}
            ULONGLONG counter=0; memcpy(&counter,blob.data()+offset,8); offset+=8;
            if (counter>LLONG_MAX) {valid=false;break;} used+=static_cast<double>(counter);
        }
        FILETIME ft{}; if (!valid || used<=0 || !SystemTimeToFileTime(&record.time,&ft)) continue;
        const ULONGLONG end=((ULONGLONG)ft.dwHighDateTime<<32)|ft.dwLowDateTime;
        const auto now=BatteryFileTimeNow();
        const auto low=(std::max)(begin,end>duration*10000ULL ? end-duration*10000ULL : 0ULL);
        const auto high=(std::min)(now,end); if (high<=low) continue;
        used*=double(high-low)/(duration*10000.);
        if (services) {system+=used;continue;}
        auto app=ReadBatteryAbiString(record.app); if (app.empty()) continue;
        std::transform(app.begin(),app.end(),app.begin(),towlower);
        energy[app]+=used;
    }
    return PowerApps::Aggregate(energy,system);
}

static void RequestEmbeddedBatteryData(bool force=false) {
    if (g_unloading || (!force && (!g_embeddedBatteryVisible || GetTickCount64()<g_embeddedBatteryNextRead.load()))) return;
    if (g_embeddedBatteryCollecting.exchange(true)) return;
    if (HANDLE worker=StartOwnedWorker([] {
        struct Finish { ~Finish(){g_embeddedBatteryCollecting=false;} } finish;
        try {
            winrt::init_apartment(winrt::apartment_type::single_threaded);
            struct Apartment { ~Apartment(){winrt::uninit_apartment();} } apartment;
            auto data=EmbeddedBatterySnapshot();
            const BOOL known=::GetSystemPowerStatus(&data.power);
            if (!known) data.power={255,255,255,0,MAXDWORD,MAXDWORD};
            const auto serial=g_embeddedBatteryModeSerial.load();
            const bool writing=g_embeddedBatteryWriting.load();
            data.mode=ReadEmbeddedBatteryMode(data.power);
            data.modeSerial=!writing && !g_embeddedBatteryWriting && serial==g_embeddedBatteryModeSerial.load()
                ? serial : MAXULONGLONG;
            const bool charging=(data.power.BatteryFlag&8) && data.power.ACLineStatus!=0 && data.power.BatteryLifePercent!=100;
            data.chargeEstimate=charging ? ReadEmbeddedChargeEstimate() : std::wstring();
            if (g_embeddedBatteryNeedsDetails.exchange(false)) ReadEmbeddedBatteryHealth(data);
            if (g_embeddedBatteryNeedsUsage.exchange(false)) {
                data.apps=ReadEmbeddedAppPowerUsage();
                ++data.usageGeneration;
            }
            ++data.revision;
            AcquireSRWLockExclusive(&g_embeddedBatteryDataLock);
            g_embeddedBatteryData=std::move(data);
            ReleaseSRWLockExclusive(&g_embeddedBatteryDataLock);
        } catch (...) {Wh_Log(L"Battery panel data refresh failed: 0x%08X",winrt::to_hresult());}
        g_embeddedBatteryNextRead=GetTickCount64()+2000;
        if (!g_unloading) PostTrayRefresh(false);
    })) CloseHandle(worker);
    else g_embeddedBatteryCollecting=false;
}
static void QueueEmbeddedBatteryMode(int mode,bool ac) {
    if (mode<0 || mode>2 || g_unloading) return;
    g_embeddedBatteryWriteError=0;
    AcquireSRWLockExclusive(&g_embeddedBatteryWriteLock);
    g_embeddedBatteryModeRequest=std::pair{mode,ac};
    ++g_embeddedBatteryModeSerial;
    const bool already=g_embeddedBatteryWriting.exchange(true);
    ReleaseSRWLockExclusive(&g_embeddedBatteryWriteLock);
    if (already) return;
    if (HANDLE worker=StartOwnedWorker([] {
        for (;;) {
            AcquireSRWLockExclusive(&g_embeddedBatteryWriteLock);
            auto request=std::exchange(g_embeddedBatteryModeRequest,std::nullopt);
            if (!request || g_unloading) {
                g_embeddedBatteryModeRequest.reset(); g_embeddedBatteryWriting=false;
                ReleaseSRWLockExclusive(&g_embeddedBatteryWriteLock); break;
            }
            ReleaseSRWLockExclusive(&g_embeddedBatteryWriteLock);
            DWORD error=ERROR_NOT_SUPPORTED;
            HMODULE module=LoadLibraryExW(L"powrprof.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
            if(module) {
                using Set=DWORD(WINAPI*)(const GUID*);
                auto set=reinterpret_cast<Set>(GetProcAddress(module,request->second
                    ? "PowerSetUserConfiguredACPowerMode" : "PowerSetUserConfiguredDCPowerMode"));
                if(set && !g_unloading) error=set(&kEmbeddedBatteryModes[request->first]);
                FreeLibrary(module);
            }
            g_embeddedBatteryWriteError=error;
            if(error) Wh_Log(L"Battery panel power-mode write failed: %lu",error);
        }
        if (!g_unloading) {g_embeddedBatteryNextRead=0; RequestEmbeddedBatteryData(true);}
    })) CloseHandle(worker);
    else {g_embeddedBatteryWriting=false;g_embeddedBatteryWriteError=ERROR_NOT_ENOUGH_MEMORY;PostTrayRefresh(false);}
}

// PowerAndBatteryPageTemplates binds ActiveBaseGlyphOutline and
// ActiveBaseGlyphFill. Settings Fluent Icons is a private package font,
// so resolve it from Windows instead of relying on Explorer's font lookup.
struct SettingsBatteryArt {
    wux::Shapes::Path outline{nullptr}, fill{nullptr};
    winrt::com_ptr<IDWriteFontFace> face;
    UINT32 lastOutline=0, lastFill=0;
    bool attempted=false;

    static winrt::com_ptr<IDWriteFontFace> OpenFont() {
        wchar_t windows[MAX_PATH]{};
        const auto n=GetWindowsDirectoryW(windows,ARRAYSIZE(windows));
        if (!n || n>=ARRAYSIZE(windows)) return nullptr;
        const auto path=std::wstring(windows)+
            L"\\SystemResources\\Windows.UI.SettingsAppThreshold\\SystemSettings\\Assets\\Fonts\\SettingsIcons.ttf";
        winrt::com_ptr<IDWriteFactory> factory;
        winrt::check_hresult(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(factory.put())));
        winrt::com_ptr<IDWriteFontFile> file;
        winrt::check_hresult(factory->CreateFontFileReference(path.c_str(),nullptr,file.put()));
        auto raw=file.get();
        winrt::com_ptr<IDWriteFontFace> font;
        winrt::check_hresult(factory->CreateFontFace(DWRITE_FONT_FACE_TYPE_TRUETYPE,1,&raw,0,
            DWRITE_FONT_SIMULATIONS_NONE,font.put()));
        return font;
    }

    wuxm::Geometry ReadGlyph(UINT32 code) const {
        UINT16 glyph=0;
        winrt::check_hresult(face->GetGlyphIndices(&code,1,&glyph));
        if (!glyph) return nullptr;
        auto sink=winrt::make_self<BatteryGlyphSink>();
        sink->fullGlyph=wuxm::PathGeometry();
        winrt::check_hresult(face->GetGlyphRunOutline(60,&glyph,nullptr,nullptr,1,FALSE,FALSE,sink.get()));
        winrt::check_hresult(sink->result);
        if (!sink->fullGlyph.Figures().Size()) return nullptr;
        if (sink->fillMode==D2D1_FILL_MODE_WINDING) sink->fullGlyph.FillRule(wuxm::FillRule::Nonzero);
        return sink->fullGlyph;
    }

    // The Settings and taskbar fonts have different code points. Each
    // decorated outline has matching fills with the symbol already cut out.
    bool Prepare(int level, bool charging, wchar_t trayBase, bool unknown) noexcept {
        try {
            if (!attempted) {
                attempted=true;
                face=OpenFont();
            }
            if (!face) return false;
            UINT32 frame=0xE3CC, third=0xE3CF;
            if (unknown) { frame=charging ? 0xE385 : 0xE384; level=0; }
            else if (trayBase==0xF849) { frame=0xE37B; third=0xE37C; }
            else if (trayBase==0xF8E4) { frame=0xE466; third=0xE467; }
            else if (charging) { frame=0xE686; third=0xE687; }
            const UINT32 bar=!level ? 0 : level<3 ? 0xE3CC+level : third+level-3;
            if (frame==lastOutline && bar==lastFill) return true;
            auto base=frame==lastOutline ? outline.Data() : ReadGlyph(frame);
            auto ink=bar==lastFill ? fill.Data() : bar ? ReadGlyph(bar) : nullptr;
            if (!base || (bar && !ink)) return false;
            const auto bounds=base.Bounds();
            if (bounds.Width<45 || bounds.Width>50 || bounds.Height<25 || bounds.Height>40)
                return false;
            if (frame!=lastOutline) outline.Data(base);
            if (bar!=lastFill) fill.Data(ink);
            lastOutline=frame;
            lastFill=bar;
            return true;
        } catch (...) {
            face=nullptr;
            Wh_Log(L"Settings battery artwork unavailable: 0x%08X",winrt::to_hresult().value);
            return false;
        }
    }
};

struct EmbeddedBatteryView {
    // Match the shell's pixel offsets without changing row heights or column widths.
    double rasterScale=1.;
    void Shift(wux::FrameworkElement const& element,double x,double y) const {
        wuxm::TranslateTransform shift;
        shift.X(x / rasterScale);
        shift.Y(y / rasterScale);
        element.RenderTransform(shift);
    }
    wuc::Flyout flyout{nullptr};
    wuc::Grid root{nullptr};
    wuc::Grid overview{nullptr};
    wuc::Grid information{nullptr};
    wuc::Grid tiles{nullptr};
    wuc::StackPanel tools{nullptr};
    wuc::StackPanel rows{nullptr};
    unsigned usageGeneration=0;
    wuc::Grid details{nullptr};
    wuc::TextBlock charge{nullptr}, status{nullptr}, hint{nullptr}, heading{nullptr};
    wuc::Slider slider{nullptr};
    wuc::Button back{nullptr}, sort{nullptr}, detailsButton{nullptr}, usageButton{nullptr}, reportButton{nullptr};
    wucp::ToggleButton energyTile{nullptr};
    wuc::Border heroFill{nullptr}, heroOutline{nullptr}, heroTerminal{nullptr};
    SettingsBatteryArt settingsArt;
    wuc::FontIcon heroClassic{nullptr};
    wux::Shapes::Path heroBolt{nullptr}, heroChargingFill{nullptr};
    int heroChargingLevel = -1;
    wux::FrameworkElement heroLeaf{nullptr};
    wuxm::Animation::Storyboard motion{nullptr};
    RECT sortBounds{};
    bool navigating=false;
    // The presenter slides independently of the page navigation storyboard.
    winrt::weak_ref<wuc::FlyoutPresenter> surface;
    wuxm::CompositionTarget::Rendering_revoker slide;
    wuxm::TranslateTransform slideOffset{nullptr};
    bool dismissing=false, commitDismiss=false;
    winrt::weak_ref<wux::FrameworkElement> target;
    std::vector<std::function<void()>> revokers;
    BatteryOverviewStyle layout=BatteryOverviewStyle::Default;
    unsigned page=0;
    bool IsCompact() const {
        return layout==BatteryOverviewStyle::Compact;
    }
    bool HasTiles() const {
        return layout==BatteryOverviewStyle::Default || layout==BatteryOverviewStyle::Alternative;
    }
    double PageHeight() const {
        if(page)return 403;
        if(!IsCompact()) {
            double height=layout==BatteryOverviewStyle::Minimal ? 290. : 403.;
            if(hint.Visibility()==wux::Visibility::Visible) {
                hint.Measure({static_cast<float>(root.Width()-32),INFINITY});
                // DesiredSize includes the top margin used to place the message.
                height+=std::ceil(std::max(0.,double(hint.DesiredSize().Height)-hint.Margin().Top))+4;
            }
            return height;
        }
        // Allow translated captions, multi-line estimates and hints to grow above the footer.
        overview.Measure({static_cast<float>(root.Width()),INFINITY});
        return std::round(overview.DesiredSize().Height*rasterScale)/rasterScale+48.;
    }
    bool open=false, updating=false, sortByName=false;
    int optimisticMode=-1;
    ULONGLONG optimisticSerial=0, renderedRevision=MAXULONGLONG;
};
[[clang::no_destroy]] static std::shared_ptr<EmbeddedBatteryView> g_embeddedBatteryView;

static std::wstring BatteryPanelText(PCWSTR text) {
    auto native=LocalizedText(text);
    if(native!=text || PRIMARYLANGID(GetUserDefaultUILanguage())!=LANG_POLISH)return native;
    // Keep the companion's Polish fallbacks for labels without a Windows
    // resource. Existing native PRI/MUI localization always takes priority.
    static constexpr std::pair<PCWSTR,PCWSTR> polish[]{
        {L"Power & battery",L"Zasilanie i bateria"},{L"Power & battery settings",L"Ustawienia zasilania i baterii"},
        {L"Battery details",L"Szczegóły baterii"},{L"Battery usage",L"Użycie baterii"},
        {L"Estimated time until fully charged",L"Szacowany czas do pełnego naładowania"},{L"Battery level",L"Poziom baterii"},
        {L"Battery health",L"Kondycja baterii"},{L"Current capacity",L"Bieżąca pojemność"},
        {L"Full charge capacity",L"Pojemność po pełnym naładowaniu"},{L"Design capacity",L"Pojemność projektowa"},
        {L"Cycle count",L"Liczba cykli"},{L"Estimated time remaining",L"Szacowany pozostały czas"},
        {L"No battery detected",L"Nie wykryto baterii"},{L"Power report",L"Raport zasilania"},
        {L"Now",L"Teraz"},{L"Loading",L"Wczytywanie"},{L"Back",L"Wstecz"},{L"Sort by",L"Sortuj według"},
        {L"Name",L"Nazwa"},{L"Overall usage",L"Łączne użycie"},
        {L"Open Windows battery usage",L"Otwórz zużycie baterii w ustawieniach Windows"},
        {L"Windows hasn't provided app battery usage data.",L"Windows nie udostępnił danych o zużyciu energii przez aplikacje."}};
    for(auto const& entry:polish)if(std::wstring_view(text)==entry.first)return entry.second;
    return native;
}
static wuc::TextBlock EmbeddedBatteryText(std::wstring const& text,double size=14) {
    wuc::TextBlock block; block.Text(text); block.FontSize(size);
    block.TextWrapping(wux::TextWrapping::Wrap); block.VerticalAlignment(wux::VerticalAlignment::Center);
    return block;
}
static std::wstring EmbeddedBatteryNumber(double value,int decimals=1) {
    if(value<0 || !std::isfinite(value)) return L"'";
    wchar_t buffer[64]{}; swprintf_s(buffer,L"%.*f",decimals,value);
    wchar_t localized[80]{};
    NUMBERFMTW format{}; wchar_t decimal[8]{},separator[8]{};
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT,LOCALE_SDECIMAL,decimal,ARRAYSIZE(decimal));
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT,LOCALE_STHOUSAND,separator,ARRAYSIZE(separator));
    format.NumDigits=decimals;format.LeadingZero=1;format.lpDecimalSep=decimal;format.lpThousandSep=separator;
    if(GetNumberFormatEx(LOCALE_NAME_USER_DEFAULT,0,buffer,&format,localized,ARRAYSIZE(localized))) return localized;
    return buffer;
}
static std::wstring EmbeddedBatteryDuration(DWORD seconds) {
    if(!seconds || seconds>=86400)return L"'";
    const unsigned minutes=std::max(1u,static_cast<unsigned>((seconds+30)/60));
    const auto hours=minutes/60, rest=minutes%60;
    std::wstring text;
    if(hours)text=std::to_wstring(hours)+(PRIMARYLANGID(GetUserDefaultUILanguage())==LANG_POLISH ? L"godz." : L"h");
    if(rest) {
        if(hours)text+=L" ";
        text+=std::to_wstring(rest)+L"min";
    }
    return text;
}
template<class T> static T EmbeddedBatteryFind(std::shared_ptr<EmbeddedBatteryView> const& view,PCWSTR name) {
    return view->root.FindName(name).template as<T>();
}
static void SetEmbeddedBatteryLabel(wux::FrameworkElement const& control,std::wstring const& label) {
    wuxa::AutomationProperties::SetName(control,label);
    wuc::ToolTipService::SetToolTip(control,winrt::box_value(label));
}
static void BindEmbeddedBatteryClick(std::shared_ptr<EmbeddedBatteryView> const& view,
    wucp::ButtonBase const& button,std::function<void(std::shared_ptr<EmbeddedBatteryView> const&)> action) {
    const std::weak_ptr<EmbeddedBatteryView> weak=view;
    auto token=button.Click([weak,action=std::move(action)](auto const&,auto const&) {
        if(g_unloading) return;
        if(auto v=weak.lock();v && !v->dismissing) {try{action(v);}catch(...){Wh_Log(L"Battery panel action failed: 0x%08X",winrt::to_hresult());}}
    });
    view->revokers.push_back([source=winrt::make_weak(button),token] {if(auto b=source.get()) b.Click(token);});
}
static bool BatteryMotionEnabled() {
    try {return !g_unloading && winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled();}
    catch(...) {return false;}
}

// Control Center moves its surface from behind the taskbar, including the
// space between the edge and the resting panel. Fit separate curves to the
// measured Control Center and Bluetooth entrance and dismissal frames.
static double BatterySlideProgress(double t,bool hide) {
    // Invert the x coordinate of each cubic Bezier to obtain y at time t.
    const auto cubic=[](double u,double a,double b) {
        const double v=1-u;
        return u*(3*v*(v*a+u*b)+u*u);
    };
    double low=0,high=1;
    for(int i=0;i<16;++i) {
        double u=(low+high)*.5;
        if(cubic(u,hide ? .6 : .1,hide ? .9 : .3)<t)low=u;
        else high=u;
    }
    return cubic((low+high)*.5,hide ? 0 : .375,hide ? .4 : 1);
}

static bool SlideBatterySurface(std::shared_ptr<EmbeddedBatteryView> const& view,bool hide) {
    auto presenter=view->surface.get();
    RECT bar{},host{};bool horizontal{},first{};
    if(!presenter || !BatteryMotionEnabled() ||
       !GetTaskbarGeometry(&bar,&host,&horizontal,&first))return false;
    const auto width=presenter.ActualWidth(),height=presenter.ActualHeight();
    if(width<=0 || height<=0)return false;
    constexpr double gap=12.;
    const double hidden=(first ? -1. : 1.)*((horizontal ? height : width)+gap);
    const double start=hide ? (horizontal ? view->slideOffset.Y() : view->slideOffset.X()) : hidden;
    const double end=hide ? hidden : 0.;
    const double fraction=(std::clamp)(std::abs((end-start)/hidden),0.,1.);
    if(fraction<.01)return false;
    const double duration=(hide ? 175. : 267.)*fraction;
    view->slide.revoke();
    // A windowed XAML popup moves a real window. Update translation and
    // clipping on the same rendering tick so they cannot drift apart.
    wuxm::RectangleGeometry clip;
    auto place=[clip,horizontal,first](EmbeddedBatteryView& v,double offset){
        const auto x=horizontal ? 0. : offset,y=horizontal ? offset : 0.;
        auto p=v.surface.get();if(!p)return;
        const double w=p.ActualWidth(),h=p.ActualHeight();
        const double edge=first ? (std::max)(0.,-offset-gap) : (std::max)(0.,offset-gap);
        clip.Rect({float(!horizontal && first ? edge : 0.),float(horizontal && first ? edge : 0.),
                   float((std::max)(0.,w-(horizontal ? 0. : edge))),
                   float((std::max)(0.,h-(horizontal ? edge : 0.)))});
        v.slideOffset.X(x);v.slideOffset.Y(y);
    };
    using Clock=std::chrono::steady_clock;
    const auto begin=Clock::now();
    view->slide=wuxm::CompositionTarget::Rendering(winrt::auto_revoke,
        [weak=std::weak_ptr<EmbeddedBatteryView>(view),begin,place,start,end,duration,hide](auto const&,auto const&){
            auto v=weak.lock();
            if(!v || !v->open || g_unloading || hide!=v->dismissing)return;
            try {
                const double t=std::chrono::duration<double,std::milli>(Clock::now()-begin).count()/duration;
                if(t<1) {
                    place(*v,start+(end-start)*BatterySlideProgress(t,hide));
                    return;
                }
            }catch(...){Wh_Log(L"Battery animation interrupted: 0x%08X",winrt::to_hresult());}
            v->slide.revoke();
            try {
                if(v->dismissing) {
                    v->commitDismiss=true;
                    v->flyout.Hide();
                } else {
                    v->slideOffset.X(0);v->slideOffset.Y(0);
                    if(auto p=v->surface.get())p.Clip(nullptr);
                }
            }catch(...){Wh_Log(L"Battery slide completion failed: 0x%08X",winrt::to_hresult());}
        });
    place(*view,start);
    presenter.Clip(clip);
    return true;
}

static void PositionEmbeddedBatteryFlyout(std::shared_ptr<EmbeddedBatteryView> const& view) {
    try {
    if(!view || !view->open) return;
    auto target=view->target.get(); if(!target) return;
    auto root=target.XamlRoot(); if(!root) return;
    for(auto const& popup:wuxm::VisualTreeHelper::GetOpenPopupsForXamlRoot(root)) {
        auto presenter=popup.Child().try_as<wuc::FlyoutPresenter>();
        if(presenter && presenter.Content()==view->root) {
            view->surface=winrt::make_weak(presenter);
            KeepPopupOpenForStyling(popup,view->flyout,view->revokers);
            presenter.Name(L"SeparateTrayBatteryFlyoutPresenter");
            PositionTrayPopupPresenter(root,popup,presenter,target);
            // FlyoutBase re-applies its default placement whenever the presenter
            // changes size. Keep the measured taskbar edge fixed during resizes.
            RECT bar{},host{};bool horizontal{},first{};
            if(!GetTaskbarGeometry(&bar,&host,&horizontal,&first))return;
            const bool growDown=horizontal && first;
            auto anchor=[weak=std::weak_ptr<EmbeddedBatteryView>(view),
                         source=winrt::make_weak(popup),growDown,
                         left=popup.HorizontalOffset(),top=popup.VerticalOffset(),
                         height=presenter.ActualHeight()](auto const&,auto const&) {
                auto v=weak.lock();
                if(!v || !v->open || g_unloading)return;
                try {
                    auto p=source.get();if(!p)return;
                    auto child=p.Child().try_as<wuc::FlyoutPresenter>();
                    if(!child || child.ActualHeight()<=0)return;
                    const double y=growDown ? top : top+height-child.ActualHeight();
                    if(std::abs(p.HorizontalOffset()-left)>.01)p.HorizontalOffset(left);
                    if(std::abs(p.VerticalOffset()-y)>.01)p.VerticalOffset(y);
                }catch(...){Wh_Log(L"Battery anchor update failed: 0x%08X",winrt::to_hresult());}
            };
            for(auto property:{wucp::Popup::HorizontalOffsetProperty(),wucp::Popup::VerticalOffsetProperty()}) {
                auto token=popup.RegisterPropertyChangedCallback(property,anchor);
                view->revokers.push_back([source=winrt::make_weak(popup),property,token]{
                    if(auto p=source.get())p.UnregisterPropertyChangedCallback(property,token);
                });
            }
            auto resized=presenter.SizeChanged(anchor);
            view->revokers.push_back([source=winrt::make_weak(presenter),resized]{
                if(auto p=source.get())p.SizeChanged(resized);
            });
            return;
        }
    }
    } catch(...) {Wh_Log(L"Battery panel positioning failed: 0x%08X",winrt::to_hresult());}
}
static void CloseEmbeddedBatteryFlyout() {
    auto view=std::exchange(g_embeddedBatteryView,nullptr);
    g_embeddedBatteryVisible=false;
    RequestTrayCheckedRefresh();
    if(!view) return;
    view->open=false;
    try {if(view->sort && view->sort.Flyout())view->sort.Flyout().Hide();} catch(...){}
    try {if(view->motion) view->motion.Stop();} catch(...){}
    view->slide.revoke();
    try {view->flyout.Hide();} catch(...){}
    RevokeEvents(view->revokers);
}
static bool EmbeddedBatteryHighContrast() {
    HIGHCONTRASTW contrast{sizeof(contrast)};
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(contrast),&contrast,0) && (contrast.dwFlags&HCF_HIGHCONTRASTON);
}
static void StyleEmbeddedBatteryFlyout(std::shared_ptr<EmbeddedBatteryView> const& view) {
    if(auto target=view->target.get()) view->root.RequestedTheme(target.ActualTheme());
    const bool dark=view->root.ActualTheme()==wux::ElementTheme::Dark;
    const bool contrast=EmbeddedBatteryHighContrast();
    auto fallback=dark ? wu::Color{255,28,28,28} : wu::Color{255,238,238,238};
    auto material=view->root.Resources().Lookup(winrt::box_value(L"BatteryPanelMaterial")).as<wuxm::AcrylicBrush>();
    material.BackgroundSource(wuxm::AcrylicBackgroundSource::Backdrop);
    material.TintColor(dark ? wu::Color{255,32,32,32} : wu::Color{255,243,243,243});
    material.TintOpacity(dark ? .5 : 0.);material.TintLuminosityOpacity(dark ? .96 : .9);
    material.FallbackColor(fallback);material.AlwaysUseFallback(contrast);
    auto accent=view->root.Resources().Lookup(winrt::box_value(L"BatteryAccent")).as<wuxm::SolidColorBrush>();
    winrt::Windows::UI::ViewManagement::UISettings colors;
    if(contrast) {const auto color=GetSysColor(COLOR_HIGHLIGHT);accent.Color({255,GetRValue(color),GetGValue(color),GetBValue(color)});}
    else accent.Color(colors.GetColorValue(dark ? winrt::Windows::UI::ViewManagement::UIColorType::AccentLight2 : winrt::Windows::UI::ViewManagement::UIColorType::AccentDark1));
    if(contrast)material.FallbackColor(colors.GetColorValue(winrt::Windows::UI::ViewManagement::UIColorType::Background));
    const auto foreground=MakeIconBrush();
    if(auto p=view->surface.get()){
        // ControlCenterRegion uses SurfaceStrokeColorDefaultBrush over the
        // real backdrop. Painting acrylic under that stroke flattens the edge.
        const double border=contrast ? 2. : 1.;
        p.BorderThickness({border,border,border,border});
        p.BackgroundSizing(wuc::BackgroundSizing::InnerBorderEdge);
        p.BorderBrush(contrast ? foreground : wuxm::SolidColorBrush(wu::Color{102,117,117,117}));
    }
    if(contrast) {
        view->heroOutline.BorderBrush(foreground);
        view->heroTerminal.Background(foreground);
    } else {
        view->heroOutline.BorderBrush(wuxm::SolidColorBrush(dark ? wu::Color{255,255,255,255} : wu::Color{228,0,0,0}));
        view->heroTerminal.Background(view->heroOutline.BorderBrush());
    }
}
static void RenderEmbeddedBatteryDetails(std::shared_ptr<EmbeddedBatteryView> const& view,EmbeddedBatteryData const& data) {
    view->details.Children().Clear();view->details.RowDefinitions().Clear();
    auto capacity=[](double n){return n<0 ? std::wstring(L"'") : EmbeddedBatteryNumber(n)+L" Wh";};
    const std::pair<PCWSTR,std::wstring> values[]{
        {L"Battery level",data.power.BatteryLifePercent<=100 ? std::to_wstring(data.power.BatteryLifePercent)+L"%" : L"'"},
        {L"Battery health",data.full>=0 && data.design>0 ? EmbeddedBatteryNumber(100*data.full/data.design,0)+L"%" : L"'"},
        {L"Estimated time remaining",data.power.ACLineStatus==0 ? EmbeddedBatteryDuration(data.power.BatteryLifeTime) : L"'"},
        {L"Current capacity",capacity(data.current)},{L"Full charge capacity",capacity(data.full)},
        {L"Design capacity",capacity(data.design)},{L"Cycle count",data.cycles>=0 ? std::to_wstring(data.cycles) : L"'"}};
    const PCWSTR icons[]{L"\xE946",L"\xE95E",L"\xE823",L"\xEBA0",L"\xEBAA",L"\xE9CA",L"\xE72C"};
    for(unsigned i=0;i<ARRAYSIZE(values);++i) {
        wuc::RowDefinition row;row.Height({1,wux::GridUnitType::Star});view->details.RowDefinitions().Append(row);
        wuc::Grid line;line.ColumnSpacing(12);
        for(auto length:{wux::GridLength{24,wux::GridUnitType::Pixel},wux::GridLength{1,wux::GridUnitType::Star},wux::GridLength{0,wux::GridUnitType::Auto}}) {
            wuc::ColumnDefinition column;column.Width(length);line.ColumnDefinitions().Append(column);
        }
        wuc::FontIcon icon;icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));icon.Glyph(icons[i]);icon.FontSize(16);
        icon.VerticalAlignment(wux::VerticalAlignment::Center);
        auto align=wuxm::TranslateTransform();align.Y(-2);icon.RenderTransform(align);
        line.Children().Append(icon);
        auto label=EmbeddedBatteryText(BatteryPanelText(values[i].first));wuc::Grid::SetColumn(label,1);line.Children().Append(label);
        auto value=EmbeddedBatteryText(values[i].second);
        value.Opacity(.7);
        wuc::Grid::SetColumn(value,2);line.Children().Append(value);
        wuc::Grid::SetRow(line,i);view->details.Children().Append(line);
    }
}
static wuc::Image BatteryUsageBitmap(PowerIconPixels const& pixels,double size) {
    try {
        wuxm::Imaging::WriteableBitmap bitmap(pixels.width,pixels.height);
        auto buffer=bitmap.PixelBuffer();
        if(buffer.Capacity()>=pixels.bgra.size()) {
            memcpy(buffer.data(),pixels.bgra.data(),pixels.bgra.size());
            bitmap.Invalidate();
            wuc::Image image;image.Source(bitmap);image.Stretch(wuxm::Stretch::Uniform);
            image.Width(size);image.Height(size);
            wuxa::AutomationProperties::SetAccessibilityView(image,wuxa::Peers::AccessibilityView::Raw);
            return image;
        }
    } catch(...) {Wh_Log(L"App image unavailable: %08X",winrt::to_hresult());}
    return nullptr;
}
static wux::FrameworkElement BatteryUsageIcon(EmbeddedBatteryApp const& app) {
    if(app.system) {
        // This aggregate has no executable and no entry in AppsFolder.
        wuxm::LinearGradientBrush blue;
        blue.StartPoint({0,0});blue.EndPoint({.25f,1});
        for(int i=0;i<2;++i){
            wuxm::GradientStop stop;stop.Offset(i);
            stop.Color(i ? wu::Color{255,0,113,199} : wu::Color{255,64,204,255});
            blue.GradientStops().Append(stop);
        }
        auto fill=EmbeddedBatteryHighContrast() ? MakeIconBrush() : blue.as<wuxm::Brush>();
        // A single brush runs across the four panes with transparent gaps.
        auto logo=wuxmk::XamlReader::Load(LR"LOGO(
<Path xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
 Width="22" Height="22" Stretch="Fill"
 Data="M0,0 H10.5 V10.5 H0 Z M11.5,0 H22 V10.5 H11.5 Z M0,11.5 H10.5 V22 H0 Z M11.5,11.5 H22 V22 H11.5 Z"/>
)LOGO").as<wux::Shapes::Path>();
        logo.Fill(fill);
        wuxa::AutomationProperties::SetAccessibilityView(logo,wuxa::Peers::AccessibilityView::Raw);
        if constexpr(kShowSettingsBadge) {
            if(app.icon)if(auto badge=BatteryUsageBitmap(*app.icon,14)){
                wuc::Grid group;group.Width(24);group.Height(24);
                logo.Width(20);logo.Height(20);
                logo.HorizontalAlignment(wux::HorizontalAlignment::Left);
                logo.VerticalAlignment(wux::VerticalAlignment::Top);
                badge.HorizontalAlignment(wux::HorizontalAlignment::Right);
                badge.VerticalAlignment(wux::VerticalAlignment::Bottom);
                group.Children().Append(logo);group.Children().Append(badge);
                return group;
            }
        }
        return logo;
    }
    if(app.icon)if(auto image=BatteryUsageBitmap(*app.icon,24))return image;
    // Last resort when even the shell image list is unavailable.
    wuc::Grid window;window.Width(23);window.Height(17);
    window.BorderBrush(MakeIconBrush());window.BorderThickness({.5,.5,.5,.5});
    window.Background(wuxm::SolidColorBrush({255,249,249,249}));
    wuc::Border pane;pane.Margin({6,2,6,2});pane.Background(wuxm::SolidColorBrush({255,0,120,212}));
    window.Children().Append(pane);
    return window;
}
static void RenderEmbeddedBatteryUsage(std::shared_ptr<EmbeddedBatteryView> const& view,EmbeddedBatteryData const& data) {
    view->rows.Children().Clear();
    view->usageGeneration=data.usageGeneration;
    auto apps=data.apps;
    std::sort(apps.begin(),apps.end(),[byName=view->sortByName](auto const& a,auto const& b){
        if(!byName && a.percent!=b.percent)return a.percent>b.percent;
        return CompareStringEx(LOCALE_NAME_USER_DEFAULT,NORM_IGNORECASE,a.name.c_str(),-1,b.name.c_str(),-1,nullptr,nullptr,0)==CSTR_LESS_THAN;
    });
    if(apps.empty()) {
        view->rows.Children().Append(EmbeddedBatteryText(BatteryPanelText(g_embeddedBatteryCollecting
            ? L"Loading" : L"Windows hasn't provided app battery usage data.")));
    }
    EmbeddedBatteryFind<wuc::HyperlinkButton>(view,L"UsageSettings").Visibility(apps.empty() ? wux::Visibility::Visible : wux::Visibility::Collapsed);
    view->sort.Visibility(apps.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
    unsigned count=0;
    for(auto const& app:apps) {
        if(++count>100)break;
        wuc::Grid line;line.MinHeight(48);line.ColumnSpacing(16);
        wuc::ColumnDefinition iconColumn;iconColumn.Width({24,wux::GridUnitType::Pixel});line.ColumnDefinitions().Append(iconColumn);
        wuc::ColumnDefinition contentColumn;line.ColumnDefinitions().Append(contentColumn);
        auto icon=BatteryUsageIcon(app);
        icon.VerticalAlignment(wux::VerticalAlignment::Center);
        line.Children().Append(icon);
        wuc::StackPanel content;content.Spacing(2);content.VerticalAlignment(wux::VerticalAlignment::Center);
        wuc::ColumnDefinition percentColumn;percentColumn.Width({0,wux::GridUnitType::Auto});line.ColumnDefinitions().Append(percentColumn);
        constexpr double size=kMatchBatteryDetailsText ? 14. : 12.;
        auto name=EmbeddedBatteryText(app.name,size);name.TextWrapping(wux::TextWrapping::NoWrap);
        name.TextTrimming(wux::TextTrimming::CharacterEllipsis);content.Children().Append(name);
        auto percent=EmbeddedBatteryText(EmbeddedBatteryNumber(app.percent)+L"%",size);
        percent.TextWrapping(wux::TextWrapping::NoWrap);
        if constexpr(kMatchBatteryDetailsText)percent.Opacity(.7);
        else {name.LineHeight(16);percent.LineHeight(16);}
        percent.HorizontalAlignment(wux::HorizontalAlignment::Right);
        view->Shift(percent,0,7);
        wuc::Grid::SetColumn(percent,2);line.Children().Append(percent);
        wuc::Grid track;track.Height(5);
        for (double width : {app.percent, 100 - app.percent}) {
            wuc::ColumnDefinition column;
            column.Width({width, wux::GridUnitType::Star});
            track.ColumnDefinitions().Append(column);
        }
        wuc::Border background;background.Background(MakeIconBrush());background.Opacity(.12);background.CornerRadius({2.5,2.5,2.5,2.5});
        wuc::Grid::SetColumnSpan(background,2);track.Children().Append(background);
        wuc::Border fill;fill.Background(view->root.Resources().Lookup(winrt::box_value(L"BatteryAccent")).as<wuxm::Brush>());fill.CornerRadius({2.5,2.5,2.5,2.5});
        track.Children().Append(fill);content.Children().Append(track);
        wuc::Grid::SetColumn(content,1);line.Children().Append(content);view->rows.Children().Append(line);
    }
}
static void RefreshEmbeddedBatteryFlyout();
static void FinishBatteryNavigation(EmbeddedBatteryView& view) {
    (view.page ? view.overview : view.information).Visibility(wux::Visibility::Collapsed);
    view.root.Height(view.PageHeight());
    view.motion.Stop();
    view.motion.Children().Clear();
    view.navigating=false;
}

static void AnimateBatteryNavigation(EmbeddedBatteryView& view,double oldHeight) {
    namespace anim=wuxm::Animation;
    auto incoming=view.page ? view.information : view.overview;
    auto outgoing=view.page ? view.overview : view.information;
    const auto target=view.PageHeight();
    // Keep the original height until the first animation frame.
    auto add=[&](wux::DependencyObject const& element,PCWSTR property,double from,double to,
                 int milliseconds,bool resize=false) {
        anim::DoubleAnimation animation;
        animation.Duration({std::chrono::milliseconds(milliseconds),wux::DurationType::TimeSpan});
        animation.From(from);animation.To(to);
        animation.EnableDependentAnimation(resize);
        anim::CubicEase easing;easing.EasingMode(anim::EasingMode::EaseOut);
        animation.EasingFunction(easing);
        anim::Storyboard::SetTarget(animation,element);
        anim::Storyboard::SetTargetProperty(animation,property);
        view.motion.Children().Append(animation);
    };
    // Control Center crossfades the pages, leaving the acrylic and footer in place.
    const double direction=(view.page ? 1. : -1.)*
        (view.root.FlowDirection()==wux::FlowDirection::RightToLeft ? -1. : 1.);
    add(outgoing,L"Opacity",1,0,105);
    add(incoming,L"Opacity",0,1,140);
    add(outgoing.RenderTransform(),L"X",0,12*direction,145);
    add(incoming.RenderTransform(),L"X",-24*direction,0,330);
    if(std::abs(oldHeight-target)>.1)add(view.root,L"Height",oldHeight,target,210,true);
    view.motion.Begin();
}

static void NavigateEmbeddedBattery(std::shared_ptr<EmbeddedBatteryView> const& view,unsigned page) {
    const auto previous=view->page;
    const double oldHeight=view->root.ActualHeight();
    bool animate=previous!=page && oldHeight>0 && view->root.IsLoaded() && BatteryMotionEnabled();
    if(view->navigating)FinishBatteryNavigation(*view);
    view->navigating=true;
    view->page=page;view->renderedRevision=MAXULONGLONG;
    auto incoming=page ? view->information : view->overview;
    auto outgoing=page ? view->overview : view->information;
    incoming.Visibility(wux::Visibility::Visible);
    incoming.IsHitTestVisible(true);outgoing.IsHitTestVisible(false);
    if(page) {
        view->details.Visibility(page==1 ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        EmbeddedBatteryFind<wuc::ScrollViewer>(view,L"UsageScroll").Visibility(page==2 ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        view->heading.Text(BatteryPanelText(page==1 ? L"Battery details" : L"Battery usage"));
        view->sort.Visibility(wux::Visibility::Collapsed);
        if(page==1)g_embeddedBatteryNeedsDetails=true;
        if(page==2)g_embeddedBatteryNeedsUsage=true;
        RequestEmbeddedBatteryData(true);
    }
    auto tools=view->tools.Children();
    if(tools.Size()==0)tools.Append(view->reportButton);
    if(!view->HasTiles()) {
        if(!page && tools.Size()==1) {
            tools.InsertAt(0,view->detailsButton);tools.InsertAt(1,view->usageButton);
        } else if(page && tools.Size()==3) {
            tools.RemoveAt(1);tools.RemoveAt(0);
        }
    }
    RefreshEmbeddedBatteryFlyout();
    if(animate)try {
        AnimateBatteryNavigation(*view,oldHeight);
    }catch(...) {
        Wh_Log(L"Battery transition unavailable: 0x%08X",winrt::to_hresult());
        animate=false;
    }
    if(!animate)FinishBatteryNavigation(*view);
    if(page)view->back.Focus(wux::FocusState::Programmatic);
    else if(previous) {
        if(view->HasTiles())
            EmbeddedBatteryFind<wuc::Button>(view,previous==1 ? L"BatteryDetailsTile" : L"BatteryUsageTile").Focus(wux::FocusState::Programmatic);
        else (previous==1 ? view->detailsButton : view->usageButton).Focus(wux::FocusState::Programmatic);
    }
}
// The Modern charging frame and bolt are two contours of HeroBolt. Leave
// the same clear space in the level bar so the actual backdrop shows
// through, including on translucent surfaces. All points use BatterySymbol's
// 48 x 40 coordinate space. The regular rounded bar fits up to level 3.
static wuxm::Geometry MakeChargingFill(int level) {
    const float right = 3.5f + 3.8f * level;
    wuxm::PathFigure shape;
    shape.StartPoint({6,14});
    auto line = [&](float x, float y) {
        wuxm::LineSegment segment;
        segment.Point({x,y});
        shape.Segments().Append(segment);
    };
    auto corner = [&](float cx, float cy, float x, float y) {
        wuxm::QuadraticBezierSegment segment;
        segment.Point1({cx,cy});
        segment.Point2({x,y});
        shape.Segments().Append(segment);
    };
    // Trace the upper edge up to the bolt, then follow its cutout only
    // as far as the current level. Never paint across the lightning tip.
    // HeroBolt sits 0.571 DIP higher (1 px at 175%). Intersect its
    // sloping clearance edges with the unchanged top of the fill.
    constexpr float shoulder = 16.679f, tip = 25.429f;
    constexpr float edgeAtTop = 24.1f + (tip - 14) / 1.6f;
    line(15.5f + (shoulder - 14) * (2.f / 3.25f),14);
    line(15.5f,shoulder);
    if (right <= 22.1f) {
        line(right,shoulder);
    } else {
        line(22.1f,shoulder);
        line(21.6f,tip);
        line(std::min(right,24.1f),tip);
        if (right > 24.1f) {
            const float edge = std::min(right,edgeAtTop);
            line(edge,tip - (edge - 24.1f) * 1.6f);
            if (right > edge) {
                const float radius = std::min(right - edge,2.5f);
                line(right - radius,14);
                corner(right,14,right,14 + radius);
            }
        }
    }
    line(right,30.5f);
    corner(right,33,right - 2.5f,33);
    line(6,33);
    corner(3.5f,33,3.5f,30.5f);
    line(3.5f,16.5f);
    corner(3.5f,14,6,14);
    shape.IsClosed(true);
    wuxm::PathGeometry geometry;
    geometry.Figures().Append(shape);
    return geometry;
}

static void UpdateFlyoutLeaf(std::shared_ptr<EmbeddedBatteryView> const& view,
                             bool visible, bool dark, bool contrast) {
    if (!visible) {
        if (view->heroLeaf) SetTrayVisibility(view->heroLeaf, wux::Visibility::Collapsed);
        return;
    }
    auto symbol = EmbeddedBatteryFind<wuc::Viewbox>(view,L"BatterySymbol");
    auto canvas = symbol.Child().as<wuc::Canvas>();
    if (!view->heroLeaf) {
        auto leaf = CreateBatteryLeaf(L"BatteryFlyoutLeaf");
        canvas.Children().Append(leaf);
        view->heroLeaf = leaf;
    }
    // Align the leaf center to the same corner of the 47 x 26 battery as
    // on the tray. Canvas places the unscaled center at (5,5).
    PlaceBatteryLeaf(view->heroLeaf, 47./20.,
                     .35 * 47./20. - 5., 10.5 + 2.83 * 26./10. - 5.);
    UpdateBatteryLeafColors(view->heroLeaf, !dark, !contrast && g_settings.useGreenLeaf);
    SetTrayVisibility(view->heroLeaf, wux::Visibility::Visible);
}

static void RefreshEmbeddedBatteryFlyout() {
    auto view=g_embeddedBatteryView;
    if(!view || !view->open || view->updating || g_unloading)return;
    view->updating=true;
    struct Finish {bool& flag;~Finish(){flag=false;}} finish{view->updating};
    try {
        RequestEmbeddedBatteryData();
        auto data=EmbeddedBatterySnapshot();
        SYSTEM_POWER_STATUS live{};
        bool sameSupply=true;
        if(GetSystemPowerStatus(&live)) {
            sameSupply=data.power.ACLineStatus==live.ACLineStatus;
            data.power=live;
            if(!sameSupply){g_embeddedBatteryNextRead=0;RequestEmbeddedBatteryData(true);}
        }
        const bool present=EmbeddedBatteryPresent(data.power);
        const auto percent=present && data.power.BatteryLifePercent<=100
            ? std::to_wstring(data.power.BatteryLifePercent)+L"%" : std::wstring(L"'");
        if(view->charge.Text()!=percent)view->charge.Text(percent);
        const bool charging=present && data.power.BatteryFlag!=255 && (data.power.BatteryFlag&8) &&
            data.power.ACLineStatus!=0 && data.power.BatteryLifePercent!=100;
        const bool saver=IsTrayEnergySaverActive(data.power);
        auto status=BatteryPanelText(!present ? L"No battery detected" : data.power.BatteryLifePercent==100 ? L"Fully charged" :
            charging ? L"Charging" : data.power.ACLineStatus==1 ? L"Plugged in" : L"On battery");
        std::wstring estimate;
        if(charging && sameSupply && !data.chargeEstimate.empty()) {
            status=BatteryPanelText(L"Estimated time until fully charged");
            estimate=data.chargeEstimate;
        } else if(present && data.power.ACLineStatus==0 && data.power.BatteryLifeTime>0 && data.power.BatteryLifeTime<86400) {
            status=BatteryPanelText(L"Estimated time remaining");
            estimate=EmbeddedBatteryDuration(data.power.BatteryLifeTime);
        }
        if(!estimate.empty())status+=L": ";
        auto labelRun=view->status.Inlines().GetAt(0).as<wux::Documents::Run>();
        auto timeRun=view->status.Inlines().GetAt(1).as<wux::Documents::Run>();
        const bool statusChanged=labelRun.Text()!=status || timeRun.Text()!=estimate;
        if(statusChanged) {
            labelRun.Text(status);timeRun.Text(estimate);
            wuxa::AutomationProperties::SetName(view->status,status+estimate);
        }
        wuxa::AutomationProperties::SetName(view->charge,BatteryPanelText(L"Battery")+L": "+percent);
        const bool contrast=EmbeddedBatteryHighContrast();
        const bool dark=view->root.ActualTheme()==wux::ElementTheme::Dark;
        auto foreground=view->heroOutline.BorderBrush();
        const bool classic = g_settings.classicBatteryIcon;
        const int level = data.power.BatteryLifePercent <= 100 ?
            (data.power.BatteryLifePercent + 9) / 10 : 0;
        auto& art=view->settingsArt;
        const wchar_t trayBase = classic ? 0 : NativeBatteryBase();
        const bool nativeArt=!classic && art.Prepare(level,charging,trayBase,
            !present || data.power.BatteryLifePercent>100);
        SetTrayVisibility(art.outline, nativeArt ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        SetTrayVisibility(art.fill, nativeArt && art.lastFill ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        const bool fallback = !classic && !nativeArt;
        const bool showBolt = fallback && charging;
        const bool cutFill = showBolt && level >= 4;
        SetTrayVisibility(view->heroOutline, fallback && !charging ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        SetTrayVisibility(view->heroTerminal, fallback ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        SetTrayVisibility(view->heroFill, fallback && !cutFill ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        SetTrayVisibility(view->heroBolt, showBolt ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        SetTrayVisibility(view->heroChargingFill, cutFill ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        SetTrayVisibility(view->heroClassic, classic ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        if (classic) {
            UpdateFlyoutLeaf(view, false, dark, contrast);
            SetTrayGlyph(view->heroClassic, ClassicBatterySymbol(data.power, saver));
            SetTrayForeground(view->heroClassic, foreground);
        } else {
            wuxm::Brush fill=foreground;
            const bool saverOnBattery = present && saver && !BatteryPowerConnected(data.power);
            const bool showLeaf = BatteryLeafVisible(saverOnBattery, g_settings.energySaverLeafGlyph, trayBase);
            const bool keepSaverFill = saverOnBattery &&
                (!g_settings.energySaverLeafGlyph || g_settings.keepOrangeBatteryFill);
            UpdateFlyoutLeaf(view, showLeaf, dark, contrast);
            if(!contrast && present && (charging || keepSaverFill || data.power.BatteryLifePercent<=10))
                fill=wuxm::SolidColorBrush(charging ? (dark ? wu::Color{255,159,216,159} : wu::Color{255,15,123,15}) :
                    keepSaverFill ? wu::Color{255,234,163,0} : (dark ? wu::Color{255,255,153,164} : wu::Color{255,196,43,28}));
            if (nativeArt) {
                art.outline.Fill(foreground);
                art.fill.Fill(fill);
            } else {
                if (showBolt) view->heroBolt.Fill(foreground);
                if (cutFill) {
                    if (level != view->heroChargingLevel) {
                        view->heroChargingFill.Data(MakeChargingFill(level));
                        view->heroChargingLevel = level;
                    }
                    view->heroChargingFill.Fill(fill);
                } else {
                    view->heroFill.Background(fill);
                    view->heroFill.Width(38. * level / 10.);
                }
            }
        }
        const bool modeKnown=present && sameSupply && data.power.ACLineStatus<=1 && data.mode>=0 && data.mode<3;
        if(view->optimisticMode>=0 && !g_embeddedBatteryWriting && data.modeSerial==g_embeddedBatteryModeSerial.load())view->optimisticMode=-1;
        const int mode=view->optimisticMode>=0 ? view->optimisticMode : data.mode;
        view->slider.IsEnabled(modeKnown && !g_unloading);
        if(mode>=0 && mode<3 && view->slider.Value()!=mode)view->slider.Value(mode);
        wuxa::AutomationProperties::SetItemStatus(view->slider,mode>=0 && mode<3 ? BatteryPanelText(kEmbeddedBatteryModeNames[mode]) : L"");
        const bool saverKnown=GetEnergySaverDisplayState()>=0;
        view->energyTile.IsEnabled(present && saverKnown);view->energyTile.IsChecked(saver);
        const auto saverLabel=BatteryPanelText(saver ? L"Disable Energy saver" : L"Enable Energy saver");
        SetEmbeddedBatteryLabel(view->energyTile,saverLabel);
        const auto error=g_embeddedBatteryWriteError.load();
        std::wstring hint;
        if(error) {wchar_t text[256]{};FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM|FORMAT_MESSAGE_IGNORE_INSERTS,
            nullptr,error,0,text,ARRAYSIZE(text),nullptr);hint=text[0] ? text : std::to_wstring(error);}
        if(view->hint.Text()!=hint || statusChanged) {
            view->hint.Text(hint);view->hint.Visibility(hint.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
            if(!view->page && view->root.IsLoaded() && !view->navigating)
                view->root.Height(view->PageHeight());
        }
        if(data.revision!=view->renderedRevision) {
            view->renderedRevision=data.revision;
            if(view->page==1)RenderEmbeddedBatteryDetails(view,data);
            else if(view->page==2 && (data.apps.empty() || !view->rows.Children().Size() ||
                    view->usageGeneration!=data.usageGeneration))RenderEmbeddedBatteryUsage(view,data);
        }
    } catch(...) {Wh_Log(L"Battery panel refresh failed: 0x%08X",winrt::to_hresult());}
}

static bool ShowEmbeddedBatteryFlyout(wux::FrameworkElement const& target) {
    if(!target || !target.XamlRoot() || g_unloading)return false;
    if(g_embeddedBatteryView && g_embeddedBatteryView->open) {
        try {g_embeddedBatteryView->flyout.Hide();}catch(...){CloseEmbeddedBatteryFlyout();}
        return true;
    }
    CloseEmbeddedBatteryFlyout();
    try {
        auto view=std::make_shared<EmbeddedBatteryView>();
        view->target=winrt::make_weak(target);view->layout=g_batteryOverviewStyle.load();
        view->root=wuxmk::XamlReader::Load(LR"BATTERY(
<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
      Name="SeparateTrayBatteryFlyoutContent" Background="Transparent" Width="360" Height="403" RequestedTheme="Default">
  <Grid.Resources><ResourceDictionary xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml">
<ResourceDictionary.ThemeDictionaries>
  <ResourceDictionary x:Key="Dark">
    <SolidColorBrush x:Key="BatteryCheckedHover" Color="{ThemeResource SystemAccentColorLight3}"/>
    <SolidColorBrush x:Key="BatteryCheckedPressed" Color="{ThemeResource SystemAccentColorLight1}"/>
    <SolidColorBrush x:Key="BatteryCheckedDisabled" Color="#28FFFFFF"/>
    <SolidColorBrush x:Key="BatteryTileDisabled" Color="#0BFFFFFF"/>
    <SolidColorBrush x:Key="BatterySurfaceOverlay" Color="#09FFFFFF"/>
    <SolidColorBrush x:Key="BatteryTextPrimary" Color="#FFFFFFFF"/>
    <SolidColorBrush x:Key="BatteryTextSecondary" Color="#C5FFFFFF"/>
    <SolidColorBrush x:Key="BatteryEstimateLabel" Color="#99FFFFFF"/>
    <SolidColorBrush x:Key="BatteryFooterStroke" Color="#19000000"/>
    <SolidColorBrush x:Key="BatteryTextDisabled" Color="#5DFFFFFF"/>
    <SolidColorBrush x:Key="BatteryControlFill" Color="#0FFFFFFF"/>
    <SolidColorBrush x:Key="BatteryControlHover" Color="#15FFFFFF"/>
    <SolidColorBrush x:Key="BatteryControlPressed" Color="#08FFFFFF"/>
    <SolidColorBrush x:Key="BatteryControlStroke" Color="#20FFFFFF"/>
    <LinearGradientBrush x:Key="BatteryTileStroke" MappingMode="Absolute" StartPoint="0,0" EndPoint="0,3">
      <GradientStop Offset="0.33" Color="#18FFFFFF"/>
      <GradientStop Offset="1" Color="#12FFFFFF"/>
    </LinearGradientBrush>
    <LinearGradientBrush x:Key="BatteryAccentStroke" MappingMode="Absolute" StartPoint="0,0" EndPoint="0,3">
      <LinearGradientBrush.RelativeTransform><ScaleTransform ScaleY="-1" CenterY="0.5"/></LinearGradientBrush.RelativeTransform>
      <GradientStop Offset="0.33" Color="#23000000"/>
      <GradientStop Offset="1" Color="#14FFFFFF"/>
    </LinearGradientBrush>
    <SolidColorBrush x:Key="BatterySubtleHover" Color="#0FFFFFFF"/>
    <SolidColorBrush x:Key="BatterySubtlePressed" Color="#0AFFFFFF"/>
    <SolidColorBrush x:Key="BatteryControlStrong" Color="#8BFFFFFF"/>
    <SolidColorBrush x:Key="BatteryThumbOuter" Color="#FF454545"/>
    <SolidColorBrush x:Key="BatteryDivider" Color="#15FFFFFF"/>
    <SolidColorBrush x:Key="BatteryOnAccent" Color="#FF000000"/>
  </ResourceDictionary>
  <ResourceDictionary x:Key="Light">
    <SolidColorBrush x:Key="BatteryCheckedHover" Color="{ThemeResource SystemAccentColorDark2}"/>
    <SolidColorBrush x:Key="BatteryCheckedPressed" Color="{ThemeResource SystemAccentColor}"/>
    <SolidColorBrush x:Key="BatteryCheckedDisabled" Color="#37000000"/>
    <SolidColorBrush x:Key="BatteryTileDisabled" Color="#4DF9F9F9"/>
    <SolidColorBrush x:Key="BatterySurfaceOverlay" Color="#40FFFFFF"/>
    <SolidColorBrush x:Key="BatteryTextPrimary" Color="#E4000000"/>
    <SolidColorBrush x:Key="BatteryTextSecondary" Color="#9E000000"/>
    <SolidColorBrush x:Key="BatteryEstimateLabel" Color="#9E000000"/>
    <SolidColorBrush x:Key="BatteryFooterStroke" Color="#0F000000"/>
    <SolidColorBrush x:Key="BatteryTextDisabled" Color="#5C000000"/>
    <SolidColorBrush x:Key="BatteryControlFill" Color="#B3FFFFFF"/>
    <SolidColorBrush x:Key="BatteryControlHover" Color="#80F9F9F9"/>
    <SolidColorBrush x:Key="BatteryControlPressed" Color="#4DF9F9F9"/>
    <SolidColorBrush x:Key="BatteryControlStroke" Color="#1A000000"/>
    <LinearGradientBrush x:Key="BatteryTileStroke" MappingMode="Absolute" StartPoint="0,0" EndPoint="0,3">
      <LinearGradientBrush.RelativeTransform><ScaleTransform ScaleY="-1" CenterY="0.5"/></LinearGradientBrush.RelativeTransform>
      <GradientStop Offset="0.33" Color="#29000000"/>
      <GradientStop Offset="1" Color="#0F000000"/>
    </LinearGradientBrush>
    <LinearGradientBrush x:Key="BatteryAccentStroke" MappingMode="Absolute" StartPoint="0,0" EndPoint="0,3">
      <LinearGradientBrush.RelativeTransform><ScaleTransform ScaleY="-1" CenterY="0.5"/></LinearGradientBrush.RelativeTransform>
      <GradientStop Offset="0.33" Color="#66000000"/>
      <GradientStop Offset="1" Color="#14FFFFFF"/>
    </LinearGradientBrush>
    <SolidColorBrush x:Key="BatterySubtleHover" Color="#09000000"/>
    <SolidColorBrush x:Key="BatterySubtlePressed" Color="#06000000"/>
    <SolidColorBrush x:Key="BatteryControlStrong" Color="#72000000"/>
    <SolidColorBrush x:Key="BatteryThumbOuter" Color="#FFFFFFFF"/>
    <SolidColorBrush x:Key="BatteryDivider" Color="#0F000000"/>
    <SolidColorBrush x:Key="BatteryOnAccent" Color="#FFFFFFFF"/>
  </ResourceDictionary>
  <ResourceDictionary x:Key="HighContrast">
    <SolidColorBrush x:Key="BatteryCheckedHover" Color="{ThemeResource SystemColorHighlightColor}"/>
    <SolidColorBrush x:Key="BatteryCheckedPressed" Color="{ThemeResource SystemColorHighlightColor}"/>
    <SolidColorBrush x:Key="BatteryCheckedDisabled" Color="{ThemeResource SystemColorGrayTextColor}"/>
    <SolidColorBrush x:Key="BatteryTileDisabled" Color="{ThemeResource SystemColorButtonFaceColor}"/>
    <SolidColorBrush x:Key="BatterySurfaceOverlay" Color="#00000000"/>
    <SolidColorBrush x:Key="BatteryTextPrimary" Color="{ThemeResource SystemColorWindowTextColor}"/>
    <SolidColorBrush x:Key="BatteryTextSecondary" Color="{ThemeResource SystemColorWindowTextColor}"/>
    <SolidColorBrush x:Key="BatteryEstimateLabel" Color="{ThemeResource SystemColorWindowTextColor}"/>
    <SolidColorBrush x:Key="BatteryFooterStroke" Color="{ThemeResource SystemColorWindowTextColor}"/>
    <SolidColorBrush x:Key="BatteryTextDisabled" Color="{ThemeResource SystemColorGrayTextColor}"/>
    <SolidColorBrush x:Key="BatteryControlFill" Color="{ThemeResource SystemColorWindowColor}"/>
    <SolidColorBrush x:Key="BatteryControlHover" Color="{ThemeResource SystemColorHighlightColor}"/>
    <SolidColorBrush x:Key="BatteryControlPressed" Color="{ThemeResource SystemColorHighlightColor}"/>
    <SolidColorBrush x:Key="BatteryControlStroke" Color="{ThemeResource SystemColorWindowTextColor}"/>
    <SolidColorBrush x:Key="BatteryTileStroke" Color="{ThemeResource SystemColorWindowTextColor}"/>
    <SolidColorBrush x:Key="BatteryAccentStroke" Color="{ThemeResource SystemColorHighlightTextColor}"/>
    <SolidColorBrush x:Key="BatterySubtleHover" Color="{ThemeResource SystemColorHighlightColor}"/>
    <SolidColorBrush x:Key="BatterySubtlePressed" Color="{ThemeResource SystemColorHighlightColor}"/>
    <SolidColorBrush x:Key="BatteryControlStrong" Color="{ThemeResource SystemColorWindowTextColor}"/>
    <SolidColorBrush x:Key="BatteryThumbOuter" Color="{ThemeResource SystemColorWindowColor}"/>
    <SolidColorBrush x:Key="BatteryDivider" Color="{ThemeResource SystemColorWindowTextColor}"/>
    <SolidColorBrush x:Key="BatteryOnAccent" Color="{ThemeResource SystemColorHighlightTextColor}"/>
  </ResourceDictionary>
</ResourceDictionary.ThemeDictionaries>
<SolidColorBrush x:Key="BatteryAccent" Color="{ThemeResource SystemAccentColor}"/>
<AcrylicBrush x:Key="BatteryPanelMaterial" BackgroundSource="Backdrop" TintColor="#FF202020" TintOpacity="0.5" TintLuminosityOpacity="0.96" FallbackColor="#FF1C1C1C"/>
<Style TargetType="TextBlock">
  <Setter Property="FontFamily" Value="Segoe UI Variable Text"/>
  <Setter Property="FontSize" Value="14"/>
  <Setter Property="LineHeight" Value="20"/>
  <Setter Property="Foreground" Value="{ThemeResource BatteryTextPrimary}"/>
</Style>
<!-- These authored templates retain the built-in controls' input and
     accessibility behavior while matching the approved Fluent appearance. -->
<ControlTemplate x:Key="BatteryTileTemplate" TargetType="ButtonBase">
  <ContentPresenter BackgroundSizing="OuterBorderEdge" x:Name="Face" Content="{TemplateBinding Content}" CornerRadius="{TemplateBinding CornerRadius}" Control.IsTemplateFocusTarget="True"
    Background="{TemplateBinding Background}" Foreground="{TemplateBinding Foreground}"
    BorderBrush="{TemplateBinding BorderBrush}" BorderThickness="{TemplateBinding BorderThickness}"
    HorizontalContentAlignment="Center" VerticalContentAlignment="Center">
    <VisualStateManager.VisualStateGroups>
      <VisualStateGroup x:Name="CommonStates">
        <VisualState x:Name="Normal"/>
        <VisualState x:Name="PointerOver"><VisualState.Setters>
          <Setter Target="Face.Background" Value="{ThemeResource BatteryControlHover}"/>
          <Setter Target="Face.BorderBrush" Value="{ThemeResource BatteryTileStroke}"/>
        </VisualState.Setters></VisualState>
        <VisualState x:Name="Pressed"><VisualState.Setters>
          <Setter Target="Face.Background" Value="{ThemeResource BatteryControlPressed}"/>
          <Setter Target="Face.Foreground" Value="{ThemeResource BatteryTextSecondary}"/>
        </VisualState.Setters></VisualState>
        <VisualState x:Name="Disabled"><VisualState.Setters>
          <Setter Target="Face.Background" Value="{ThemeResource BatteryTileDisabled}"/>
          <Setter Target="Face.Foreground" Value="{ThemeResource BatteryTextDisabled}"/>
        </VisualState.Setters></VisualState>
        <VisualState x:Name="Checked"><VisualState.Setters>
          <Setter Target="Face.Background" Value="{ThemeResource BatteryAccent}"/>
          <Setter Target="Face.BorderBrush" Value="{ThemeResource BatteryAccentStroke}"/>
          <Setter Target="Face.Foreground" Value="{ThemeResource BatteryOnAccent}"/>
        </VisualState.Setters></VisualState>
        <VisualState x:Name="CheckedPointerOver"><VisualState.Setters>
          <Setter Target="Face.Background" Value="{ThemeResource BatteryCheckedHover}"/>
          <Setter Target="Face.BorderBrush" Value="{ThemeResource BatteryAccentStroke}"/>
          <Setter Target="Face.Foreground" Value="{ThemeResource BatteryOnAccent}"/>
        </VisualState.Setters></VisualState>
        <VisualState x:Name="CheckedPressed"><VisualState.Setters>
          <Setter Target="Face.Background" Value="{ThemeResource BatteryCheckedPressed}"/>
          <Setter Target="Face.BorderBrush" Value="{ThemeResource BatteryAccentStroke}"/>
          <Setter Target="Face.Foreground" Value="{ThemeResource BatteryOnAccent}"/>
        </VisualState.Setters></VisualState>
        <VisualState x:Name="CheckedDisabled"><VisualState.Setters>
          <Setter Target="Face.Background" Value="{ThemeResource BatteryCheckedDisabled}"/>
          <Setter Target="Face.Foreground" Value="{ThemeResource BatteryTextDisabled}"/>
        </VisualState.Setters></VisualState>
      </VisualStateGroup>
    </VisualStateManager.VisualStateGroups>
  </ContentPresenter>
</ControlTemplate>
<Style x:Key="BatteryTile" TargetType="Button">
  <Setter Property="CornerRadius" Value="4"/>
  <Setter Property="UseSystemFocusVisuals" Value="True"/>
  <Setter Property="Background" Value="{ThemeResource BatteryControlFill}"/>
  <Setter Property="Foreground" Value="{ThemeResource BatteryTextPrimary}"/>
  <Setter Property="BorderBrush" Value="{ThemeResource BatteryTileStroke}"/>
  <Setter Property="BorderThickness" Value="1"/>
  <Setter Property="Template" Value="{StaticResource BatteryTileTemplate}"/>
</Style>
<Style x:Key="BatteryToggleTile" TargetType="ToggleButton">
  <Setter Property="CornerRadius" Value="4"/>
  <Setter Property="UseSystemFocusVisuals" Value="True"/>
  <Setter Property="Background" Value="{ThemeResource BatteryControlFill}"/>
  <Setter Property="Foreground" Value="{ThemeResource BatteryTextPrimary}"/>
  <Setter Property="BorderBrush" Value="{ThemeResource BatteryTileStroke}"/>
  <Setter Property="BorderThickness" Value="1"/>
  <Setter Property="Template" Value="{StaticResource BatteryTileTemplate}"/>
</Style>
<Style x:Key="BatterySubtle" TargetType="Button">
  <Setter Property="CornerRadius" Value="4"/>
  <Setter Property="UseSystemFocusVisuals" Value="True"/>
  <Setter Property="Background" Value="Transparent"/>
  <Setter Property="Foreground" Value="{ThemeResource BatteryTextPrimary}"/>
  <Setter Property="Template"><Setter.Value><ControlTemplate TargetType="Button">
    <Grid>
      <VisualStateManager.VisualStateGroups><VisualStateGroup x:Name="CommonStates">
        <VisualState x:Name="Normal"/>
        <VisualState x:Name="PointerOver"><VisualState.Setters><Setter Target="Highlight.Background" Value="{ThemeResource BatterySubtleHover}"/></VisualState.Setters></VisualState>
        <VisualState x:Name="Pressed"><VisualState.Setters><Setter Target="Highlight.Background" Value="{ThemeResource BatterySubtlePressed}"/><Setter Target="Face.Foreground" Value="{ThemeResource BatteryTextSecondary}"/></VisualState.Setters></VisualState>
        <VisualState x:Name="Disabled"><VisualState.Setters><Setter Target="Face.Foreground" Value="{ThemeResource BatteryTextDisabled}"/></VisualState.Setters></VisualState>
      </VisualStateGroup></VisualStateManager.VisualStateGroups>
      <Border x:Name="Highlight" IsHitTestVisible="False" Margin="{TemplateBinding Padding}"
              CornerRadius="{TemplateBinding CornerRadius}"/>
      <ContentPresenter x:Name="Face" Content="{TemplateBinding Content}" CornerRadius="{TemplateBinding CornerRadius}" Control.IsTemplateFocusTarget="True"
       Background="{TemplateBinding Background}" Foreground="{TemplateBinding Foreground}"
       HorizontalContentAlignment="Center" VerticalContentAlignment="Center"/>
    </Grid>
  </ControlTemplate></Setter.Value></Setter>
</Style>
<Style x:Key="BatteryThumb" TargetType="Thumb">
  <Setter Property="Background" Value="{ThemeResource BatteryAccent}"/>
  <Setter Property="Template"><Setter.Value><ControlTemplate TargetType="Thumb">
    <Border Background="{ThemeResource BatteryThumbOuter}" BorderBrush="{ThemeResource BatteryControlStroke}" BorderThickness="1" CornerRadius="11">
      <Ellipse x:Name="Dot" Width="12" Height="12" Fill="{TemplateBinding Background}" RenderTransformOrigin="0.5,0.5">
        <Ellipse.RenderTransform><CompositeTransform/></Ellipse.RenderTransform>
      </Ellipse>
      <VisualStateManager.VisualStateGroups><VisualStateGroup x:Name="CommonStates">
        <VisualState x:Name="Normal"/>
        <VisualState x:Name="PointerOver"><Storyboard>
          <DoubleAnimation Storyboard.TargetName="Dot" Storyboard.TargetProperty="(UIElement.RenderTransform).(CompositeTransform.ScaleX)" To="1.167" Duration="0:0:0.083"/>
          <DoubleAnimation Storyboard.TargetName="Dot" Storyboard.TargetProperty="(UIElement.RenderTransform).(CompositeTransform.ScaleY)" To="1.167" Duration="0:0:0.083"/>
        </Storyboard></VisualState>
        <VisualState x:Name="Pressed"><Storyboard>
          <DoubleAnimation Storyboard.TargetName="Dot" Storyboard.TargetProperty="(UIElement.RenderTransform).(CompositeTransform.ScaleX)" To="0.833" Duration="0:0:0.083"/>
          <DoubleAnimation Storyboard.TargetName="Dot" Storyboard.TargetProperty="(UIElement.RenderTransform).(CompositeTransform.ScaleY)" To="0.833" Duration="0:0:0.083"/>
        </Storyboard></VisualState>
        <VisualState x:Name="Disabled"><VisualState.Setters><Setter Target="Dot.Opacity" Value="0.4"/></VisualState.Setters></VisualState>
      </VisualStateGroup></VisualStateManager.VisualStateGroups>
    </Border>
  </ControlTemplate></Setter.Value></Setter>
</Style>
<Style x:Key="BatterySlider" TargetType="Slider">
  <Setter Property="CornerRadius" Value="4"/>
  <Setter Property="Background" Value="{ThemeResource BatteryControlStrong}"/>
  <Setter Property="Foreground" Value="{ThemeResource BatteryAccent}"/>
  <Setter Property="UseSystemFocusVisuals" Value="True"/>
  <Setter Property="Template"><Setter.Value><ControlTemplate TargetType="Slider">
    <Grid Background="Transparent">
      <VisualStateManager.VisualStateGroups>
        <VisualStateGroup x:Name="CommonStates"><VisualState x:Name="Normal"/><VisualState x:Name="PointerOver"/><VisualState x:Name="Pressed"/>
          <VisualState x:Name="Disabled"><VisualState.Setters><Setter Target="HorizontalTemplate.Opacity" Value="0.4"/></VisualState.Setters></VisualState>
        </VisualStateGroup>
      </VisualStateManager.VisualStateGroups>
      <Border x:Name="FocusBorder" CornerRadius="4" Control.IsTemplateFocusTarget="True"/>
      <Grid x:Name="SliderContainer" Background="Transparent">
        <Grid x:Name="HorizontalTemplate" MinHeight="32">
          <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>
          <Grid.RowDefinitions><RowDefinition Height="14"/><RowDefinition Height="Auto"/><RowDefinition Height="14"/></Grid.RowDefinitions>
          <Rectangle x:Name="HorizontalTrackRect" Margin="3,0" Fill="{TemplateBinding Background}" Height="4" RadiusX="2" RadiusY="2" Grid.Row="1" Grid.ColumnSpan="3"/>
          <Rectangle x:Name="HorizontalDecreaseRect" Fill="{TemplateBinding Foreground}" Height="4" RadiusX="2" RadiusY="2" Grid.Row="1">
          <Rectangle.RenderTransform><TranslateTransform X="3"/></Rectangle.RenderTransform>
        </Rectangle>
          <TickBar x:Name="TopTickBar" Visibility="Collapsed" Fill="{ThemeResource BatteryControlStrong}" Height="4" Margin="0,0,0,4" VerticalAlignment="Bottom" Grid.ColumnSpan="3"/>
          <TickBar x:Name="HorizontalInlineTickBar" Visibility="Collapsed" Fill="{ThemeResource BatteryControlStrong}" Height="4" Grid.Row="1" Grid.ColumnSpan="3"/>
          <TickBar x:Name="BottomTickBar" Visibility="Collapsed" Fill="{ThemeResource BatteryControlStrong}" Height="4" Margin="0,4,0,0" VerticalAlignment="Top" Grid.Row="2" Grid.ColumnSpan="3"/>
          <Thumb x:Name="HorizontalThumb" Style="{StaticResource BatteryThumb}" Width="22" Height="22" Grid.Column="1" Grid.RowSpan="3" AutomationProperties.AccessibilityView="Raw"/>
        </Grid>
      </Grid>
    </Grid>
  </ControlTemplate></Setter.Value></Setter>
</Style>

    <Style x:Key="FooterLink" TargetType="Button">
  <Setter Property="CornerRadius" Value="4"/>
  <Setter Property="UseSystemFocusVisuals" Value="True"/>
      <Setter Property="Background" Value="Transparent"/>
      <Setter Property="BorderThickness" Value="0"/>
      <Setter Property="FontSize" Value="12"/>
      <Setter Property="Foreground" Value="{ThemeResource BatteryTextSecondary}"/>
      <Setter Property="Padding" Value="16,0,8,0"/>
      <Setter Property="HorizontalContentAlignment" Value="Left"/>
      <Setter Property="Template"><Setter.Value><ControlTemplate TargetType="Button">
        <Grid Background="{TemplateBinding Background}" CornerRadius="{TemplateBinding CornerRadius}" Control.IsTemplateFocusTarget="True">
          <VisualStateManager.VisualStateGroups><VisualStateGroup x:Name="CommonStates">
            <VisualState x:Name="Normal"/><VisualState x:Name="PointerOver"/>
        <VisualState x:Name="Pressed"><VisualState.Setters><Setter Target="Label.Foreground" Value="{ThemeResource BatteryTextPrimary}"/></VisualState.Setters></VisualState>
            <VisualState x:Name="Disabled"><VisualState.Setters><Setter Target="Label.Foreground" Value="{ThemeResource BatteryTextDisabled}"/></VisualState.Setters></VisualState>
          </VisualStateGroup></VisualStateManager.VisualStateGroups>
          <ContentPresenter x:Name="Label" Content="{TemplateBinding Content}" Padding="{TemplateBinding Padding}"
             Foreground="{TemplateBinding Foreground}" FontSize="{TemplateBinding FontSize}" VerticalAlignment="Center"/>
        </Grid>
      </ControlTemplate></Setter.Value></Setter>
    </Style>
  </ResourceDictionary></Grid.Resources>
  <Grid.RowDefinitions><RowDefinition Height="*"/><RowDefinition Height="48"/></Grid.RowDefinitions>
  <Border Name="BatteryUpperTint" Background="{ThemeResource BatterySurfaceOverlay}" CornerRadius="7,7,0,0" IsHitTestVisible="False"/>
  <Grid Name="BatteryPages">
    <Grid.Clip><RectangleGeometry/></Grid.Clip>
  <Grid Name="BatteryOverview" VerticalAlignment="Top">
    <Grid.RenderTransform><TranslateTransform/></Grid.RenderTransform>
    <TextBlock Name="BatteryPanelHeading" Text="Power &amp; battery" FontSize="14" LineHeight="20" Margin="16,15,16,0" VerticalAlignment="Top"/>
    <Grid Name="OverviewBody" Margin="16,50,16,0">
      <StackPanel Name="BatteryHero" Height="100" Spacing="10" VerticalAlignment="Top" Margin="0,-1,0,0">
        <Grid Name="BatteryChargeRow" ColumnSpacing="24">
          <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>
          <TextBlock Name="BatteryCharge" FontFamily="Segoe UI Variable Display" FontSize="56" LineHeight="68" FontWeight="SemiBold" VerticalAlignment="Center"/>
          <Viewbox Name="BatterySymbol" Grid.Column="1" Width="48" Height="40" VerticalAlignment="Center" IsHitTestVisible="False">
          <Canvas Width="48" Height="40">
            <Canvas.RenderTransform><TranslateTransform Y="-5.75"/></Canvas.RenderTransform>
            <Path Name="SettingsBatteryOutline" Visibility="Collapsed"/>
            <Path Name="SettingsBatteryFill" Visibility="Collapsed"/>
            <FontIcon Name="ClassicBatterySymbol" FontFamily="Segoe Fluent Icons" FontSize="40" Width="40" Height="40" Canvas.Left="4" Canvas.Top="3.5" Visibility="Collapsed"/>
            <Border Name="HeroOutline" Width="45" Height="26" Canvas.Left="0" Canvas.Top="10.5" BorderThickness="2" CornerRadius="5"/>
            <Border Name="HeroTerminal" Width="3" Height="7" Canvas.Left="44" Canvas.Top="20" CornerRadius="1"/>
            <Border Name="HeroFill" Height="19" Canvas.Left="3.5" Canvas.Top="14" CornerRadius="2.5"/>
            <Path Name="HeroChargingFill" Visibility="Collapsed"/>
            <Path Name="HeroBolt" Visibility="Collapsed"
              Data="M 26.55,1.329 L 18.2,15.179 H 23.7 L 23.2,24.029 L 31.75,10.229 H 26.05 Z
                    M 19.21,10.5 H 5 A 5,5 0 0 0 0,15.5 V 31.5 A 5,5 0 0 0 5,36.5
                    H 40 A 5,5 0 0 0 45,31.5 V 15.5 A 5,5 0 0 0 40,10.5 H 33.35 L 32.15,12.5
                    H 40 A 3,3 0 0 1 43,15.5 V 31.5 A 3,3 0 0 1 40,34.5
                    H 5 A 3,3 0 0 1 2,31.5 V 15.5 A 3,3 0 0 1 5,12.5 H 18.01 Z"/>
          </Canvas>
          </Viewbox>
        </Grid>
        <TextBlock Name="BatteryStatus" FontSize="14" LineHeight="20" Foreground="{ThemeResource BatteryEstimateLabel}" TextWrapping="Wrap"><Run/><Run Foreground="{ThemeResource BatteryTextPrimary}"/></TextBlock>
      </StackPanel>
      <StackPanel Name="BatteryModePanel" Spacing="4" Margin="0,123,0,0" VerticalAlignment="Top">
        <Slider Name="PowerModeSlider" Style="{StaticResource BatterySlider}" Minimum="0" Maximum="2" Value="1" StepFrequency="1" SmallChange="1" LargeChange="1"
                SnapsTo="StepValues" TickPlacement="Outside" TickFrequency="1" IsThumbToolTipEnabled="False" Height="32"/>
        <Grid ColumnSpacing="8">
          <Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition/></Grid.ColumnDefinitions>
          <TextBlock Name="EfficiencyCaption" Foreground="{ThemeResource BatteryTextSecondary}" FontSize="12" LineHeight="16" TextWrapping="Wrap"/>
          <TextBlock Name="PerformanceCaption" Grid.Column="1" FontSize="12" LineHeight="16" TextAlignment="Right" TextWrapping="Wrap"/>
        </Grid>
      </StackPanel>
      <Border Name="BatteryTilesDivider" Height="1" Margin="-16,186,-16,0" VerticalAlignment="Top" Background="{ThemeResource BatteryDivider}"/>
      <Grid Name="BatteryTiles" ColumnSpacing="12" Margin="8,210,8,0" VerticalAlignment="Top">
        <Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition/><ColumnDefinition/></Grid.ColumnDefinitions>
        <StackPanel Spacing="6">
          <Button Name="BatteryDetailsTile" Style="{StaticResource BatteryTile}" Height="48" HorizontalAlignment="Stretch" Padding="0" CornerRadius="4"><FontIcon Glyph="&#xE946;" FontFamily="Segoe Fluent Icons" FontSize="16"/></Button>
          <TextBlock Name="DetailsCaption" FontSize="12" LineHeight="16" HorizontalAlignment="Center" TextAlignment="Center" TextWrapping="Wrap"/>
        </StackPanel>
        <StackPanel Grid.Column="1" Spacing="6">
          <Button Name="BatteryUsageTile" Style="{StaticResource BatteryTile}" Height="48" HorizontalAlignment="Stretch" Padding="0" CornerRadius="4"><FontIcon Glyph="&#xE9D9;" FontFamily="Segoe Fluent Icons" FontSize="16"/></Button>
          <TextBlock Name="UsageCaption" FontSize="12" LineHeight="16" HorizontalAlignment="Center" TextAlignment="Center" TextWrapping="Wrap"/>
        </StackPanel>
        <StackPanel Grid.Column="2" Spacing="6">
          <ToggleButton Name="BatteryEnergySaverTile" Style="{StaticResource BatteryToggleTile}" Height="48" HorizontalAlignment="Stretch" Padding="0" CornerRadius="4"><FontIcon Glyph="&#xF1E8;" FontFamily="Segoe Fluent Icons" FontSize="16"/></ToggleButton>
          <TextBlock Name="SaverCaption" FontSize="12" LineHeight="16" HorizontalAlignment="Center" TextAlignment="Center" TextWrapping="Wrap"/>
        </StackPanel>
      </Grid>
      <TextBlock Name="BatteryPanelHint" FontSize="10" LineHeight="12" TextWrapping="Wrap" VerticalAlignment="Bottom" Margin="0,0,0,6" Opacity="0.65" Visibility="Collapsed"/>
    </Grid>
  </Grid>
  <Grid Name="BatteryInformation" Visibility="Collapsed" Height="355" VerticalAlignment="Top">
    <Grid.RenderTransform><TranslateTransform/></Grid.RenderTransform>
    <Grid.RowDefinitions><RowDefinition Height="50"/><RowDefinition/></Grid.RowDefinitions>
    <Grid Margin="4,0,7,0" ColumnSpacing="4">
      <Grid.ColumnDefinitions><ColumnDefinition Width="40"/><ColumnDefinition/><ColumnDefinition Width="40"/></Grid.ColumnDefinitions>
      <Button Name="BatteryPageBack" Width="40" Height="40" Padding="0" BorderThickness="0" Background="Transparent"><FontIcon Glyph="&#xE72B;" FontFamily="Segoe Fluent Icons" FontSize="12"/></Button>
      <TextBlock Name="BatteryPageHeading" Grid.Column="1" FontSize="14" TextWrapping="Wrap" VerticalAlignment="Center"/>
      <Button Name="BatteryUsageSort" Grid.Column="2" Width="40" Height="40" Padding="0" BorderThickness="0" Background="Transparent"><FontIcon Glyph="&#xE8CB;" FontFamily="Segoe Fluent Icons" FontSize="16"/></Button>
    </Grid>
    <Grid Name="BatteryDetailRows" Grid.Row="1" Padding="16,0,16,8"/>
    <ScrollViewer Name="UsageScroll" CornerRadius="4" UseSystemFocusVisuals="True" Grid.Row="1" VerticalScrollBarVisibility="Auto" HorizontalScrollBarVisibility="Disabled" HorizontalScrollMode="Disabled" Padding="16,0,16,8">
      <StackPanel Spacing="8"><StackPanel Name="BatteryUsageRows"/><HyperlinkButton Name="UsageSettings" CornerRadius="4" UseSystemFocusVisuals="True" HorizontalAlignment="Left" FontSize="12"/></StackPanel>
    </ScrollViewer>
  </Grid>
  </Grid>
  <Border Name="BatteryFooter" Grid.Row="1" BorderThickness="0,1,0,0" BorderBrush="{ThemeResource BatteryFooterStroke}" CornerRadius="0,0,7,7">
    <Grid Name="BatteryFooterRow"><Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>
      <Button Name="OpenPowerSettings" Style="{StaticResource FooterLink}" HorizontalAlignment="Stretch"/>
      <StackPanel Name="BatteryFooterTools" Grid.Column="1" Orientation="Horizontal" VerticalAlignment="Center" Margin="2,3,6,3"/>
    </Grid>
  </Border>
</Grid>)BATTERY").as<wuc::Grid>();
        // The native panel measures 360 DIPs including the outer stroke.
        const double scale=target.XamlRoot().RasterizationScale();
        const double stroke=EmbeddedBatteryHighContrast() ? 2. : 1.;
        view->root.Width(360.-2.*std::round(stroke*scale)/scale);
        view->overview=EmbeddedBatteryFind<wuc::Grid>(view,L"BatteryOverview");
        view->information=EmbeddedBatteryFind<wuc::Grid>(view,L"BatteryInformation");
        view->tools=EmbeddedBatteryFind<wuc::StackPanel>(view,L"BatteryFooterTools");
        view->rows=EmbeddedBatteryFind<wuc::StackPanel>(view,L"BatteryUsageRows");
        view->details=EmbeddedBatteryFind<wuc::Grid>(view,L"BatteryDetailRows");
        view->tiles=EmbeddedBatteryFind<wuc::Grid>(view,L"BatteryTiles");
        view->charge=EmbeddedBatteryFind<wuc::TextBlock>(view,L"BatteryCharge");
        view->status=EmbeddedBatteryFind<wuc::TextBlock>(view,L"BatteryStatus");
        view->hint=EmbeddedBatteryFind<wuc::TextBlock>(view,L"BatteryPanelHint");
        view->heading=EmbeddedBatteryFind<wuc::TextBlock>(view,L"BatteryPageHeading");
        view->slider=EmbeddedBatteryFind<wuc::Slider>(view,L"PowerModeSlider");
        view->back=EmbeddedBatteryFind<wuc::Button>(view,L"BatteryPageBack");
        view->sort=EmbeddedBatteryFind<wuc::Button>(view,L"BatteryUsageSort");
        view->rasterScale=scale;
        view->Shift(EmbeddedBatteryFind<wuc::TextBlock>(view,L"BatteryPanelHeading"),0,2);
        view->Shift(view->heading,0,2);
        view->Shift(view->back,0,-3);
        view->Shift(view->sort,5,-3);
        view->energyTile=EmbeddedBatteryFind<wucp::ToggleButton>(view,L"BatteryEnergySaverTile");
        view->heroFill=EmbeddedBatteryFind<wuc::Border>(view,L"HeroFill");
        view->heroOutline=EmbeddedBatteryFind<wuc::Border>(view,L"HeroOutline");
        view->heroTerminal=EmbeddedBatteryFind<wuc::Border>(view,L"HeroTerminal");
        view->settingsArt.outline=EmbeddedBatteryFind<wux::Shapes::Path>(view,L"SettingsBatteryOutline");
        view->settingsArt.fill=EmbeddedBatteryFind<wux::Shapes::Path>(view,L"SettingsBatteryFill");
        view->heroClassic=EmbeddedBatteryFind<wuc::FontIcon>(view,L"ClassicBatterySymbol");
        view->heroChargingFill=EmbeddedBatteryFind<wux::Shapes::Path>(view,L"HeroChargingFill");
        view->heroBolt=EmbeddedBatteryFind<wux::Shapes::Path>(view,L"HeroBolt");
        for(auto const& pair:std::initializer_list<std::pair<PCWSTR,PCWSTR>>{
            {L"BatteryPanelHeading",L"Power & battery"},{L"EfficiencyCaption",L"Best power efficiency"},
            {L"PerformanceCaption",L"Best performance"},{L"DetailsCaption",L"Battery details"},
            {L"UsageCaption",L"Battery usage"},{L"SaverCaption",L"Energy saver"}})
            EmbeddedBatteryFind<wuc::TextBlock>(view,pair.first).Text(BatteryPanelText(pair.second));
        auto settings=EmbeddedBatteryFind<wuc::Button>(view,L"OpenPowerSettings");
        settings.Height(40);settings.Margin({4,2,0,0});settings.Padding({11,5,11,6});
        settings.HorizontalAlignment(wux::HorizontalAlignment::Left);settings.VerticalAlignment(wux::VerticalAlignment::Center);
        settings.Content(winrt::box_value(BatteryPanelText(L"Power & battery settings")));
        auto usageSettings=EmbeddedBatteryFind<wuc::HyperlinkButton>(view,L"UsageSettings");
        usageSettings.Content(winrt::box_value(BatteryPanelText(L"Open Windows battery usage")));
        wuxa::AutomationProperties::SetName(view->slider,BatteryPanelText(L"Power mode"));
        // Name and AutomationId are intentionally identical: Taskbar Styler
        // and accessibility tools can identify in-process elements directly.
        std::function<void(wux::FrameworkElement const&)> identify=[&](auto const& element) {
            if(!element)return;
            if(!element.Name().empty())wuxa::AutomationProperties::SetAutomationId(element,element.Name());
            for(int i=0,n=wuxm::VisualTreeHelper::GetChildrenCount(element);i<n;++i)
                if(auto child=wuxm::VisualTreeHelper::GetChild(element,i).template try_as<wux::FrameworkElement>())identify(child);
        };
        identify(view->root);
        auto tool=[&](PCWSTR name,PCWSTR glyph,PCWSTR label) {
            wuc::Button button;button.Name(name);button.Width(40);button.Height(40);
            // FooterIconButtonStyle insets the hover/press fill by 2 DIPs on each side.
            // Keep the focus presenter and hit target at the full button size.
            button.MinWidth(0);button.MinHeight(0);button.Padding({2,2,2,2});button.BorderThickness({0});
            button.Background(wuxm::SolidColorBrush({0,0,0,0}));button.CornerRadius({4,4,4,4});
            button.Style(view->root.Resources().Lookup(winrt::box_value(L"BatterySubtle")).as<wux::Style>());
            wuc::FontIcon icon;icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));icon.Glyph(glyph);icon.FontSize(16);
            // The info circle sits one physical pixel above the other two glyphs.
            if(std::wstring_view(name)==L"BatteryDetails") {
                auto shift=wuxm::TranslateTransform();
                auto anchor=view->target.get();
                double scale=anchor && anchor.XamlRoot() ? anchor.XamlRoot().RasterizationScale() : 1.;
                shift.Y(1./std::max(1.,scale));icon.RenderTransform(shift);
            }
            button.Content(icon);SetEmbeddedBatteryLabel(button,BatteryPanelText(label));
            wuxa::AutomationProperties::SetAutomationId(button,name);return button;
        };
        view->detailsButton=tool(L"BatteryDetails",L"\xE946",L"Battery details");
        view->usageButton=tool(L"BatteryUsage",L"\xE9D9",L"Battery usage");
        view->reportButton=tool(L"OpenPowerReport",L"\xE9F9",L"Power report");
        auto navigate=[](unsigned page){return [page](auto const& v){NavigateEmbeddedBattery(v,page);};};
        BindEmbeddedBatteryClick(view,view->detailsButton,navigate(1));
        BindEmbeddedBatteryClick(view,view->usageButton,navigate(2));
        BindEmbeddedBatteryClick(view,EmbeddedBatteryFind<wuc::Button>(view,L"BatteryDetailsTile"),navigate(1));
        BindEmbeddedBatteryClick(view,EmbeddedBatteryFind<wuc::Button>(view,L"BatteryUsageTile"),navigate(2));
        BindEmbeddedBatteryClick(view,view->back,[](auto const& v){NavigateEmbeddedBattery(v,0);});
        wuxa::AutomationProperties::SetName(view->back,BatteryPanelText(L"Back"));
        SetEmbeddedBatteryLabel(view->sort,BatteryPanelText(L"Sort by"));
        view->back.Style(view->root.Resources().Lookup(winrt::box_value(L"BatterySubtle")).as<wux::Style>());
        view->sort.Style(view->root.Resources().Lookup(winrt::box_value(L"BatterySubtle")).as<wux::Style>());
        auto toggleSaver=[](auto const& v) {
            if(v->updating)return;
            ToggleTrayEnergySaver();RefreshEmbeddedBatteryFlyout();
        };
        BindEmbeddedBatteryClick(view,view->energyTile,toggleSaver);
        BindEmbeddedBatteryClick(view,settings,[](auto const& v){v->flyout.Hide();ExecuteAction(L"ms-settings:powersleep");});
        BindEmbeddedBatteryClick(view,usageSettings,[](auto const& v){v->flyout.Hide();ExecuteAction(L"ms-settings:batterysaver-usagedetails");});
        BindEmbeddedBatteryClick(view,view->reportButton,[](auto const& v) {
            v->flyout.Hide();
            if (g_embeddedBatteryReportRunning.exchange(true)) return;
            if(HANDLE worker=StartOwnedWorker([] {
                struct ResetReportRunning {
                    ~ResetReportRunning() { g_embeddedBatteryReportRunning = false; }
                } reset;
                const auto path=EmbeddedBatteryReportPath();
                if(!path.empty() && RunEmbeddedBatteryReport(path) && !g_unloading)ExecuteAction(path);
                else {if(!path.empty())DeleteFileW(path.c_str());Wh_Log(L"Battery report could not be generated.");}
            }))CloseHandle(worker);
            else g_embeddedBatteryReportRunning = false;
        });
        wuc::MenuFlyout sort;
        for(bool name:{true,false}) {
            wuc::ToggleMenuFlyoutItem item;
            item.CornerRadius({4, 4, 4, 4});
            item.UseSystemFocusVisuals(true);
            item.Text(BatteryPanelText(name ? L"Name" : L"Overall usage"));
            item.IsChecked(!name);
            auto token=item.Click([weak=std::weak_ptr<EmbeddedBatteryView>(view),name,menu=winrt::make_weak(sort)](auto const&,auto const&) {
                if(g_unloading)return;
                if(auto v=weak.lock()) {
                    v->sortByName=name;RenderEmbeddedBatteryUsage(v,EmbeddedBatterySnapshot());
                    if(auto list=menu.get())for(unsigned i=0;i<list.Items().Size();++i)
                        list.Items().GetAt(i).as<wuc::ToggleMenuFlyoutItem>().IsChecked((i==0)==name);
                }
            });
            view->revokers.push_back([source=winrt::make_weak(item),token]{if(auto item=source.get())item.Click(token);});
            sort.Items().Append(item);
        }
        // A taskbar XamlRoot only covers the bar. Place the sub-menu relative to
        // the sort button, then clamp its measured bounds to the same 12 DIP inset.
        sort.ShouldConstrainToRootBounds(false);
        sort.Placement(wucp::FlyoutPlacementMode::BottomEdgeAlignedRight);
        // Taskbar XAML uses a windowed popup for the menu. On some builds the
        // light-dismiss layer swallows outside presses before the parent sees them.
        // Watch only while this menu is open. Never consume a shell mouse message.
        auto menuTimer=wux::DispatcherTimer();
        menuTimer.Interval(std::chrono::milliseconds(16));
        auto watch=menuTimer.Tick([weak=std::weak_ptr<EmbeddedBatteryView>(view),
                                  menu=winrt::make_weak(sort)](auto const& sender,auto const&){
            try {
                auto v=weak.lock();auto m=menu.get();
                if(g_unloading || !v || !v->open || !m || !m.IsOpen()){
                    sender.template as<wux::DispatcherTimer>().Stop();
                    return;
                }
                if(!((GetAsyncKeyState(VK_LBUTTON)|GetAsyncKeyState(VK_RBUTTON)|
                      GetAsyncKeyState(VK_MBUTTON))&0x8000))return;
                if(g_disableFlyoutDismissal)return;
                POINT pt{};
                if(GetCursorPos(&pt) && !PtInRect(&v->sortBounds,pt))m.Hide();
            }catch(...){Wh_Log(L"Sort menu dismissal failed: %08X",winrt::to_hresult());}
        });
        auto sortClosed=sort.Closed([menuTimer](auto const&,auto const&){menuTimer.Stop();});
        view->revokers.push_back([src=winrt::make_weak(sort),menuTimer,watch,sortClosed]{
            menuTimer.Stop();menuTimer.Tick(watch);
            if(auto m=src.get())m.Closed(sortClosed);
        });
        auto sortOpened=sort.Opened([menuTimer,weak=std::weak_ptr<EmbeddedBatteryView>(view)](auto const&,auto const&){
            auto v=weak.lock();if(!v || !v->open || g_unloading)return;
            try {
                auto root=v->sort.XamlRoot();if(!root)return;
                RECT bar{},host{};bool horizontal{},first{};
                if(!GetTaskbarGeometry(&bar,&host,&horizontal,&first))return;
                MONITORINFO mi{sizeof(mi)};
                if(!GetMonitorInfoW(MonitorFromRect(&bar,MONITOR_DEFAULTTONEAREST),&mi))return;
                const double scale=root.RasterizationScale(),gap=12.*scale;
                for(auto const& popup:wuxm::VisualTreeHelper::GetOpenPopupsForXamlRoot(root)){
                    auto panel=popup.Child().try_as<wuc::MenuFlyoutPresenter>();
                    if(!panel || !panel.IsLoaded() || !panel.Items().Size() ||
                       panel.Items().GetAt(0)!=v->sort.Flyout().as<wuc::MenuFlyout>().Items().GetAt(0))continue;
                    KeepPopupOpenForStyling(popup,v->sort.Flyout(),v->revokers);
                    panel.UpdateLayout();
                    auto origin=panel.TransformToVisual(root.Content()).TransformPoint({});
                    double x=host.left+origin.X*scale,y=host.top+origin.Y*scale;
                    double right=mi.rcMonitor.right-gap-panel.ActualWidth()*scale;
                    double bottom=mi.rcMonitor.bottom-gap-panel.ActualHeight()*scale;
                    double align=x;
                    if(auto surface=v->surface.get()){
                        auto start=surface.TransformToVisual(root.Content()).TransformPoint({});
                        align=host.left+(start.X+surface.ActualWidth()-panel.ActualWidth())*scale;
                    }
                    double left=std::max(mi.rcMonitor.left+gap,std::min(right,align));
                    double top=std::max(mi.rcMonitor.top+gap,std::min(bottom,y));
                    popup.HorizontalOffset(popup.HorizontalOffset()+(left-x)/scale);
                    popup.VerticalOffset(popup.VerticalOffset()+(top-y)/scale);
                    v->sortBounds={LONG(std::floor(left)),LONG(std::floor(top)),
                        LONG(std::ceil(left+panel.ActualWidth()*scale)),
                        LONG(std::ceil(top+panel.ActualHeight()*scale))};
                    menuTimer.Start();
                    break;
                }
            }catch(...){Wh_Log(L"Sort menu placement failed: %08X",winrt::to_hresult());}
        });
        view->revokers.push_back([src=winrt::make_weak(sort),sortOpened]{if(auto m=src.get())m.Opened(sortOpened);});
        view->sort.Flyout(sort);
        const std::weak_ptr<EmbeddedBatteryView> weak=view;
        // Only handle Back inside this flyout. Let the sort menu dismiss
        // first, and use the same transition and focus restoration as Back.
        auto goBack=[weak,menu=winrt::make_weak(sort)](auto const& args) {
            auto v=weak.lock();
            if(g_unloading || !v || !v->open || v->dismissing || !v->page)return;
            args.Handled(true);
            if(auto m=menu.get();m && m.IsOpen()){m.Hide();return;}
            NavigateEmbeddedBattery(v,0);
        };
        auto keyBack=view->root.PreviewKeyDown([goBack](auto const&,wuxi::KeyRoutedEventArgs const& args) {
            try {
                const auto key=static_cast<UINT>(args.Key());
                if(key==VK_BROWSER_BACK || key==VK_BACK ||
                   (key==VK_LEFT && (args.KeyStatus().IsMenuKeyDown || (GetKeyState(VK_MENU)&0x8000))))
                    goBack(args);
            }catch(...){Wh_Log(L"Battery keyboard Back failed: %08X",winrt::to_hresult());}
        });
        view->revokers.push_back([src=winrt::make_weak(view->root),keyBack]{
            if(auto r=src.get())r.PreviewKeyDown(keyBack);
        });
        auto press=winrt::box_value(wuxi::PointerEventHandler([goBack,menu=winrt::make_weak(sort)]
                (auto const&,wuxi::PointerRoutedEventArgs const& args){
            try {
                if(args.GetCurrentPoint(nullptr).Properties().IsXButton1Pressed())goBack(args);
                else if(auto m=menu.get();m && m.IsOpen())m.Hide();
            }catch(...){Wh_Log(L"Battery pointer press failed: %08X",winrt::to_hresult());}
        }));
        view->root.AddHandler(wux::UIElement::PointerPressedEvent(),press,true);
        view->revokers.push_back([src=winrt::make_weak(view->root),press]{
            if(auto r=src.get())r.RemoveHandler(wux::UIElement::PointerPressedEvent(),press);
        });
        auto sliderToken=view->slider.ValueChanged([weak](auto const& source,auto const&) {
            try {
            auto v=weak.lock();if(!v || v->updating || g_unloading)return;
            const int mode=static_cast<int>(std::lround(source.template as<wuc::Slider>().Value()));
            SYSTEM_POWER_STATUS supply{};
            if(!GetSystemPowerStatus(&supply) || !EmbeddedBatteryPresent(supply) || supply.ACLineStatus>1)return;
            QueueEmbeddedBatteryMode(mode,supply.ACLineStatus==1);
            v->optimisticMode=mode;v->optimisticSerial=g_embeddedBatteryModeSerial.load();RefreshEmbeddedBatteryFlyout();
            } catch(...) {Wh_Log(L"Battery mode interaction failed: 0x%08X",winrt::to_hresult());}
        });
        view->revokers.push_back([source=winrt::make_weak(view->slider),sliderToken]{if(auto s=source.get())s.ValueChanged(sliderToken);});
        auto pages=EmbeddedBatteryFind<wuc::Grid>(view,L"BatteryPages");
        auto clip=pages.Clip();
        auto clipToken=pages.SizeChanged([clip](auto const&,wux::SizeChangedEventArgs const& args){
            try {auto size=args.NewSize();clip.Rect({0,0,size.Width,size.Height});}catch(...){}
        });
        view->revokers.push_back([source=winrt::make_weak(pages),clipToken]{if(auto p=source.get())p.SizeChanged(clipToken);});
        view->motion=wuxm::Animation::Storyboard();
        auto motionToken=view->motion.Completed([weak](auto const&,auto const&){
            if(auto v=weak.lock();v && v->open && v->navigating)try {
                FinishBatteryNavigation(*v);
            }catch(...){Wh_Log(L"Battery transition completion failed: 0x%08X",winrt::to_hresult());}
        });
        view->revokers.push_back([source=winrt::make_weak(view->motion),motionToken]{if(auto t=source.get())t.Completed(motionToken);});
        view->flyout=wuc::Flyout();view->flyout.Content(view->root);
        view->flyout.ShouldConstrainToRootBounds(false);
        view->flyout.AreOpenCloseAnimationsEnabled(false);
        view->flyout.Placement(wucp::FlyoutPlacementMode::BottomEdgeAlignedRight);
        auto presenterStyle=wuxmk::XamlReader::Load(LR"BATTERY(
<Style xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" TargetType="FlyoutPresenter">
  <Setter Property="Padding" Value="0"/><Setter Property="MinWidth" Value="0"/>
  <Setter Property="MaxWidth" Value="400"/><Setter Property="MaxHeight" Value="800"/>
  <Setter Property="BorderThickness" Value="1"/>
  <Setter Property="BorderBrush" Value="#66757575"/>
  <Setter Property="CornerRadius" Value="8"/>
  <Setter Property="BackgroundSizing" Value="InnerBorderEdge"/>
  <Setter Property="Template"><Setter.Value><ControlTemplate TargetType="FlyoutPresenter">
    <Grid BackgroundSizing="InnerBorderEdge" Background="{TemplateBinding Background}"
          BorderBrush="{TemplateBinding BorderBrush}" BorderThickness="{TemplateBinding BorderThickness}"
          CornerRadius="{TemplateBinding CornerRadius}">
      <ContentPresenter Content="{TemplateBinding Content}" ContentTemplate="{TemplateBinding ContentTemplate}"
                        Padding="{TemplateBinding Padding}"/>
    </Grid>
  </ControlTemplate></Setter.Value></Setter>
</Style>)BATTERY").as<wux::Style>();
        wux::Setter materialSetter;materialSetter.Property(wuc::Control::BackgroundProperty());
        materialSetter.Value(view->root.Resources().Lookup(winrt::box_value(L"BatteryPanelMaterial")));
        presenterStyle.Setters().Append(materialSetter);
        view->flyout.FlyoutPresenterStyle(presenterStyle);
        // Loaded can precede Opened by a frame. Wait for final placement
        // before exposing the presenter at its taskbar-edge start position.
        auto loaded=view->root.Loaded([weak](auto const&,auto const&){
            auto v=weak.lock();if(!v || !v->open || v->surface.get() || g_unloading)return;
            try {
                for(auto e=v->root.as<wux::DependencyObject>();e;e=wuxm::VisualTreeHelper::GetParent(e))
                    if(auto p=e.try_as<wuc::FlyoutPresenter>()){
                        v->surface=winrt::make_weak(p);
                        p.Opacity(0);
                        break;
                    }
            }catch(...){}
        });
        view->revokers.push_back([source=winrt::make_weak(view->root),loaded]{if(auto r=source.get())r.Loaded(loaded);});
        view->slideOffset=wuxm::TranslateTransform();
        auto opened=view->flyout.Opened([weak](auto const&,auto const&){
            auto v=weak.lock();if(!v || !v->open || g_unloading)return;
            // The final windowed presenter is only known after positioning.
            PositionEmbeddedBatteryFlyout(v);
            StyleEmbeddedBatteryFlyout(v);
            RefreshEmbeddedBatteryFlyout();
            if(auto p=v->surface.get())try {
                p.Opacity(1);
                if(!v->dismissing) {
                    p.RenderTransform(v->slideOffset);
                    SlideBatterySurface(v,false);
                }
            }catch(...){Wh_Log(L"Battery slide unavailable: 0x%08X",winrt::to_hresult());}
        });
        auto closing=view->flyout.Closing([weak](auto const&,wucp::FlyoutBaseClosingEventArgs const& args){
            auto v=weak.lock();if(!v || !v->open || v->commitDismiss || g_unloading)return;
            try {
                if(!v->dismissing) {
                    if(!SlideBatterySurface(v,true))return;
                    v->dismissing=true;
                }
                args.Cancel(true);
            }catch(...){Wh_Log(L"Battery dismissal animation unavailable: 0x%08X",winrt::to_hresult());}
        });
        view->revokers.push_back([source=winrt::make_weak(view->flyout),closing]{if(auto f=source.get())f.Closing(closing);});
        auto closed=view->flyout.Closed([weak](auto const&,auto const&){
            if(auto v=weak.lock()){
                v->open=false;
                v->slide.revoke();
                try {v->motion.Stop();}catch(...){}
                if(g_embeddedBatteryView==v){g_embeddedBatteryVisible=false;RequestTrayCheckedRefresh();}
            }
        });
        view->revokers.push_back([source=winrt::make_weak(view->flyout),opened]{if(auto f=source.get())f.Opened(opened);});
        view->revokers.push_back([source=winrt::make_weak(view->flyout),closed]{if(auto f=source.get())f.Closed(closed);});
        auto theme=view->root.ActualThemeChanged([weak](auto const&,auto const&){try{if(auto v=weak.lock()){StyleEmbeddedBatteryFlyout(v);RefreshEmbeddedBatteryFlyout();}}catch(...){Wh_Log(L"Battery theme update failed: 0x%08X",winrt::to_hresult());}});
        view->revokers.push_back([source=winrt::make_weak(view->root),theme]{if(auto e=source.get())e.ActualThemeChanged(theme);});
        auto modePanel=EmbeddedBatteryFind<wuc::StackPanel>(view,L"BatteryModePanel");
        const bool tiles=view->HasTiles();
        auto divider=EmbeddedBatteryFind<wuc::Border>(view,L"BatteryTilesDivider");
        auto body=EmbeddedBatteryFind<wuc::Grid>(view,L"OverviewBody");
        // Use the Default XAML positions as the reference. Round each edge
        // separately as XAML does, including at fractional display scales.
        auto snap=[scale](double dip){return std::round(dip*scale)/scale;};
        const double modeSpan=snap(divider.Margin().Top)-snap(modePanel.Margin().Top);
        const double bodyTop=snap(body.Margin().Top);
        const double fullBody=snap(355)-bodyTop;
        const double tileSpan=fullBody-snap(view->tiles.Margin().Top);
        if(view->IsCompact()) {
            // Reserve the same space after a one-line caption. The auto rows
            // still expand for wrapped estimates, translated captions and errors.
            const double bottom=modeSpan-snap(32)-snap(modePanel.Spacing())-snap(16);
            body.Margin({16,10,16,bottom});
            for(int i=0;i<3;++i) {
                wuc::RowDefinition row;row.Height({0,wux::GridUnitType::Auto});
                body.RowDefinitions().Append(row);
            }
            auto hero=EmbeddedBatteryFind<wuc::StackPanel>(view,L"BatteryHero");
            hero.Height(NAN);hero.Spacing(0);hero.Margin({0});
            view->charge.FontSize(32);view->charge.LineHeight(40);
            EmbeddedBatteryFind<wuc::Grid>(view,L"BatteryChargeRow").ColumnSpacing(12);
            auto symbol=EmbeddedBatteryFind<wuc::Viewbox>(view,L"BatterySymbol");
            symbol.Width(27.5);symbol.Height(23);
            EmbeddedBatteryFind<wuc::TextBlock>(view,L"BatteryPanelHeading").Visibility(wux::Visibility::Collapsed);
            wuc::Grid::SetRow(modePanel,1);modePanel.Margin({0,3,0,0});
            wuc::Grid::SetRow(view->hint,2);view->hint.Margin({0,4,0,0});
        } else {
            if(view->layout==BatteryOverviewStyle::Alternative) {
                const double tileTop=snap(119);
                view->tiles.Margin({8,tileTop,8,0});
                divider.Margin({-16,tileTop+tileSpan,-16,0});
                modePanel.Margin({0,fullBody-modeSpan,0,0});
            } else if(!tiles) {
                modePanel.Margin({0,snap(290-48)-bodyTop-modeSpan,0,0});
            }
            view->hint.VerticalAlignment(wux::VerticalAlignment::Top);
            view->hint.Margin({0,tiles ? 295. : 182.,0,0});
        }
        view->tiles.Visibility(tiles ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        divider.Visibility(tiles ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        g_embeddedBatteryView=view;view->open=true;g_embeddedBatteryVisible=true;RequestTrayCheckedRefresh();
        StyleEmbeddedBatteryFlyout(view);RequestEmbeddedBatteryData(true);NavigateEmbeddedBattery(view,0);
        wucp::FlyoutShowOptions options;options.ShowMode(wucp::FlyoutShowMode::Standard);
        view->flyout.ShowAt(target,options);
        Wh_Log(L"Opened embedded battery panel (layout %u).",static_cast<unsigned>(view->layout));
        return true;
    } catch(...) {
        Wh_Log(L"Embedded battery flyout failed: 0x%08X",winrt::to_hresult());CloseEmbeddedBatteryFlyout();return false;
    }
}

static bool HandleTrayButtonClick(ButtonKind kind) {
    if (kind == ButtonKind::Battery && g_selectedBatteryPanel.load()!=BatteryPanelStyle::None) {
        if (!ShowEmbeddedBatteryFlyout(g_batteryButton)) ExecuteAction(L"ms-settings:powersleep");
        return true;
    }
    const auto requestedAt = GetTickCount64();
    Wh_Log(L"Tray button activated: %ls", ButtonKindName(kind));
    if (kind == ButtonKind::Battery && g_settings.batteryCustomAction) {
        ExecuteAction(g_settings.batteryAction);
        return true;
    }

    const size_t index = static_cast<size_t>(kind);
    const bool canToggle = kind != ButtonKind::Sound || SoundUsesQuickSettings();
    const HWND opened = g_openedTrayFlyout[index].load();
    Wh_Log(L"Flyout click state: kind=%zu popup=%p tick=%llu foreground=%p taskbar=%d visible=%d",
           index, opened, g_openedTrayFlyoutTick[index].load(), GetForegroundWindow(),
           IsTaskbarForeground(GetForegroundWindow()), IsTrayFlyoutVisible(opened));
    if (canToggle && g_openedTrayFlyoutTick[index].load()) {
        const HWND foreground = GetForegroundWindow();
        const ULONGLONG handoffUntil = g_trayFlyoutFocusHandoffUntil[index].load();
        // Tapped can also precede delivery of the foreground notification.
        const bool trayHandoff = IsTaskbarForeground(foreground) &&
            (IsTrayFlyoutVisible(opened) || !handoffUntil ||
             GetTickCount64() <= handoffUntil);
        // A kept-open popup remains a toggle target even after another app
        // received focus. This path is an explicit click on its related button.
        const bool keptOpen=g_disableFlyoutDismissal && IsTrayFlyoutVisible(opened);
        if ((foreground == opened || trayHandoff || keptOpen) && IsRecordedTrayFlyout(opened)) {
            AcquireSRWLockExclusive(&g_trayFlyoutStateLock);
            const auto generation = ++g_trayFlyoutGeneration;
            ReleaseSRWLockExclusive(&g_trayFlyoutStateLock);
            DismissTrayFlyoutAsync(index, opened, generation);
            return true;
        }
        // A hidden/destroyed recorded flyout means it was dismissed outside
        // this button. Open a fresh one; never send Escape to another window.
        g_openedTrayFlyout[index] = nullptr;
        g_openedTrayFlyoutTick[index] = 0;
    }

    // Only the most recently activated button owns the shared shell flyout.
    // A previous capture must not associate a newer page with an older button.
    AcquireSRWLockExclusive(&g_trayFlyoutStateLock);
    const auto generation = ++g_trayFlyoutGeneration;
    for (size_t i = 0; i < kButtonKindCount; ++i) {
        g_openedTrayFlyout[i] = nullptr;
        g_openedTrayFlyoutTick[i] = 0;
        g_trayFlyoutFocusHandoffUntil[i] = 0;
    }
    ReleaseSRWLockExclusive(&g_trayFlyoutStateLock);
    RequestTrayCheckedRefresh();
    std::function<void()> launched;
    if (canToggle) launched = [kind, generation, requestedAt] {
        CaptureOpenedTrayFlyoutAsync(kind, generation, requestedAt);
    };
    if (kind == ButtonKind::Bluetooth) {
        OpenBluetooth(std::move(launched));
    } else if (kind == ButtonKind::Network) {
        OpenNetwork(std::move(launched));
    } else if (kind == ButtonKind::Project) {
        ExecuteAction(L"key:Win+P", std::move(launched));
    } else if (kind == ButtonKind::Cast) {
        LaunchCachedFlyoutUri(g_castFlyoutUri, std::move(launched));
    } else if (kind == ButtonKind::QuickSettings) {
        if (_wcsicmp(g_settings.controlCenterAction.c_str(), L"ms-controlcenter:") == 0)
            OpenControlCenter(std::move(launched));
        else
            ExecuteAction(g_settings.controlCenterAction, std::move(launched));
    } else if (kind == ButtonKind::Battery) {
        if (g_settings.nativePowerBattery)
            ExecuteAction(L"ms-controlcenter:powersleep", std::move(launched));
        else
            OpenControlCenter(std::move(launched));
    } else {
        OpenSound(std::move(launched));
    }

    return true;
}

static void ActivateTrayHotkey(size_t index) {
    switch (static_cast<TrayHotkey>(index)) {
        case TrayHotkey::Bluetooth: HandleTrayButtonClick(ButtonKind::Bluetooth); break;
        case TrayHotkey::Network: HandleTrayButtonClick(ButtonKind::Network); break;
        case TrayHotkey::SwitchOutput:
            QueueAudioWork({AudioWorkKind::CycleOutput});
            break;
        case TrayHotkey::Battery:
            // The shortcut deliberately bypasses Battery click action, which
            // could open Settings, Control Center or a custom command.
            try {
                SYSTEM_POWER_STATUS status{};
                if (!g_batteryFlyoutHotkeyAvailable || !g_settings.showBatteryButton ||
                    !g_batteryButton || !g_batteryButton.XamlRoot() ||
                    g_batteryButton.Visibility()!=wux::Visibility::Visible ||
                    !GetSystemPowerStatus(&status) || !EmbeddedBatteryPresent(status)) return;
                if (!ShowEmbeddedBatteryFlyout(g_batteryButton))
                    Wh_Log(L"Battery flyout could not be opened by hotkey.");
            } catch (...) {Wh_Log(L"Battery flyout hotkey failed: 0x%08X",winrt::to_hresult());}
            break;
        default: break;
    }
}

static HANDLE g_trayHotkeyThread = nullptr;
static HANDLE g_trayHotkeyReady = nullptr;
static DWORD g_trayHotkeyThreadId = 0;
static SRWLOCK g_trayHotkeyThreadLock = SRWLOCK_INIT;
// Used only on the dedicated keyboard-hook thread.
static bool g_trayHotkeyDown[256]{};
static bool g_trayHotkeySuppressed[256]{};

static LRESULT CALLBACK TrayHotkeyHook(int code, WPARAM message, LPARAM param) {
    if (code != HC_ACTION || g_unloading)
        return CallNextHookEx(nullptr, code, message, param);
    auto const& key = *reinterpret_cast<KBDLLHOOKSTRUCT const*>(param);
    if ((key.flags & LLKHF_INJECTED) || key.vkCode >= 256)
        return CallNextHookEx(nullptr, code, message, param);
    const UINT vk = key.vkCode;
    const bool up = message == WM_KEYUP || message == WM_SYSKEYUP;
    const bool down = message == WM_KEYDOWN || message == WM_SYSKEYDOWN;
    if (up) {
        const bool suppressed = g_trayHotkeySuppressed[vk];
        g_trayHotkeyDown[vk] = g_trayHotkeySuppressed[vk] = false;
        if (suppressed) return 1;
    } else if (down) {
        const bool first = !g_trayHotkeyDown[vk];
        g_trayHotkeyDown[vk] = true;
        if (g_trayHotkeySuppressed[vk]) return 1;
        if (first) {
            const auto held = [](int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; };
            const UINT modifiers = (held(VK_CONTROL) ? MOD_CONTROL : 0) |
                (held(VK_MENU) ? MOD_ALT : 0) | (held(VK_SHIFT) ? MOD_SHIFT : 0) |
                ((held(VK_LWIN) || held(VK_RWIN)) ? MOD_WIN : 0);
            const DWORD binding = (modifiers << 16) | vk;
            for (size_t i = 0; i < ARRAYSIZE(g_trayHotkeys); ++i) {
                if (g_trayHotkeys[i].load() != binding) continue;
                if (i==static_cast<size_t>(TrayHotkey::Battery) && !g_batteryFlyoutHotkeyAvailable.load())
                    continue; // Do not swallow a shortcut on a desktop or with the Battery icon hidden.
                // Post only: URI activation and XAML work never run in a
                // low-level keyboard hook or block its message pump.
                AcquireSRWLockShared(&g_refreshLock);
                const bool posted = !g_unloading && g_refreshWindow &&
                    PostMessageW(g_refreshWindow, kTrayHotkeyMessage, i, 0);
                ReleaseSRWLockShared(&g_refreshLock);
                if (!posted) break;
                g_trayHotkeySuppressed[vk] = true;
                // Mark Win as used so releasing a consumed shortcut doesn't
                // open Start. This injected key is ignored by our own hook.
                INPUT input[2]{};
                input[0].type = input[1].type = INPUT_KEYBOARD;
                input[0].ki.wVk = input[1].ki.wVk = 0xFF;
                input[1].ki.dwFlags = KEYEVENTF_KEYUP;
                SendInput(ARRAYSIZE(input), input, sizeof(INPUT));
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, message, param);
}

static DWORD WINAPI TrayHotkeyThread(void*) {
    std::fill(std::begin(g_trayHotkeyDown), std::end(g_trayHotkeyDown), false);
    std::fill(std::begin(g_trayHotkeySuppressed), std::end(g_trayHotkeySuppressed), false);
    MSG message{};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      reinterpret_cast<PCWSTR>(&TrayHotkeyHook), &module);
    HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, TrayHotkeyHook, module, 0);
    if (!hook) Wh_Log(L"Flyout keyboard hook failed: %lu", GetLastError());
    SetEvent(g_trayHotkeyReady);
    if (!hook) return 0;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    UnhookWindowsHookEx(hook);
    return 0;
}

static void StartTrayHotkeys() {
    AcquireSRWLockExclusive(&g_trayHotkeyThreadLock);
    if (g_unloading || g_trayHotkeyThread || !HasTrayHotkeys()) {
        ReleaseSRWLockExclusive(&g_trayHotkeyThreadLock);
        return;
    }
    g_trayHotkeyReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_trayHotkeyReady) {
        ReleaseSRWLockExclusive(&g_trayHotkeyThreadLock);
        return;
    }
    g_trayHotkeyThread = CreateThread(nullptr, 0, TrayHotkeyThread, nullptr, 0,
                                    &g_trayHotkeyThreadId);
    if (g_trayHotkeyThread) WaitForSingleObject(g_trayHotkeyReady, INFINITE);
    CloseHandle(g_trayHotkeyReady);
    g_trayHotkeyReady = nullptr;
    ReleaseSRWLockExclusive(&g_trayHotkeyThreadLock);
}

static void StopTrayHotkeys() {
    AcquireSRWLockExclusive(&g_trayHotkeyThreadLock);
    if (g_trayHotkeyThread) {
        PostThreadMessageW(g_trayHotkeyThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_trayHotkeyThread, INFINITE);
        CloseHandle(g_trayHotkeyThread);
        g_trayHotkeyThread = nullptr;
    }
    ReleaseSRWLockExclusive(&g_trayHotkeyThreadLock);
}

// PointerPressed is handled for a middle click, but the private tray control
// can still raise Tapped afterwards. Keep a short per-button suppression
// window so middle-click never falls through to the normal click action.
static ULONGLONG g_suppressTapUntil[kButtonKindCount]{};

static size_t ButtonKindIndex(ButtonKind kind) {
    return static_cast<size_t>(kind);
}

static void SuppressMiddleClickTap(ButtonKind kind) {
    g_suppressTapUntil[ButtonKindIndex(kind)] = GetTickCount64() + 750;
}

static bool ConsumeSuppressedTap(ButtonKind kind) {
    auto& until = g_suppressTapUntil[ButtonKindIndex(kind)];
    if (until && GetTickCount64() <= until) {
        until = 0;
        return true;
    }
    return false;
}

static wuc::FontIcon CreateTrayFontIcon(PCWSTR glyph, wuxm::Brush const& brush) {
    wuc::FontIcon icon;
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    icon.FontSize(TrayGlyphSize());
    icon.Glyph(glyph);
    icon.Foreground(brush);
    icon.HorizontalAlignment(wux::HorizontalAlignment::Center);
    icon.VerticalAlignment(wux::VerticalAlignment::Center);
    return icon;
}

static IconLayers CreateTrayIconLayers(PCWSTR primaryGlyph) {
    IconLayers layers;

    wuc::Grid host;
    host.Name(L"SeparateTrayIconLayers");
    host.HorizontalAlignment(wux::HorizontalAlignment::Center);
    host.VerticalAlignment(wux::VerticalAlignment::Center);
    host.Width(TrayGlyphSize());
    host.Height(TrayGlyphSize());

    layers.host = host;
    layers.underlay = CreateTrayFontIcon(L"", MakeUnderlayBrush());
    layers.underlay.Opacity(NativeTrayUnderlayOpacity());
    layers.primary = CreateTrayFontIcon(primaryGlyph, MakeIconBrush());
    layers.overlay = CreateTrayFontIcon(L"", MakeIconBrush());
    layers.underlay.Name(L"SeparateTrayIconUnderlay");
    layers.primary.Name(L"SeparateTrayIconPrimary");
    layers.overlay.Name(L"SeparateTrayIconOverlay");

    layers.underlay.Visibility(wux::Visibility::Collapsed);
    layers.overlay.Visibility(wux::Visibility::Collapsed);

    host.Children().Append(layers.underlay);
    host.Children().Append(layers.primary);
    host.Children().Append(layers.overlay);

    return layers;
}

static wux::FrameworkElement TryCreateNativeOmniButton(PCWSTR name) {
    try {
        auto loaded = wuxmk::XamlReader::Load(
            LR"(<SystemTray:OmniButton xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" xmlns:SystemTray="using:SystemTray" MinWidth="0" HorizontalAlignment="Center" VerticalAlignment="Center" HorizontalContentAlignment="Center" VerticalContentAlignment="Center"/>)");
        auto element = loaded.try_as<wux::FrameworkElement>();
        if (!element) {
            Wh_Log(L"XamlReader loaded object, but it is not FrameworkElement: %s.",
                   winrt::get_class_name(loaded).c_str());
            return nullptr;
        }

        element.Name(name);

        // XamlReader can construct the private SystemTray.OmniButton type, but
        // does not automatically give it the taskbar instance's style. Use the
        // live ControlCenterButton style first: it is the matching control
        // type and owns the BackgroundBorder/hover template that Taskbar
        // Styler can target.
        if (auto control = element.try_as<wuc::Control>()) {
            bool styleApplied = false;
            if (g_nativeGroupedButtonStyle) {
                try {
                    control.Style(g_nativeGroupedButtonStyle);
                    styleApplied = true;
                    Wh_Log(L"Applied the live ControlCenterButton style to OmniButton#%s.",
                           name);
                } catch (winrt::hresult_error const& e) {
                    Wh_Log(L"ControlCenterButton style is incompatible with OmniButton#%s: 0x%08X %s.",
                           name, e.code(), e.message().c_str());
                } catch (...) {
                    Wh_Log(L"ControlCenterButton style is incompatible with OmniButton#%s: 0x%08X.",
                           name, winrt::to_hresult());
                }
            }
            if (!styleApplied && g_nativeNotifyIconStyle) {
                try {
                    control.Style(g_nativeNotifyIconStyle);
                    styleApplied = true;
                    Wh_Log(L"Applied the live NotifyIconView style to OmniButton#%s.",
                           name);
                } catch (winrt::hresult_error const& e) {
                    Wh_Log(L"NotifyIconView style is incompatible with OmniButton#%s: 0x%08X %s.",
                           name, e.code(), e.message().c_str());
                } catch (...) {
                    Wh_Log(L"NotifyIconView style is incompatible with OmniButton#%s: 0x%08X.",
                           name, winrt::to_hresult());
                }
            }
            if (!styleApplied) {
                Wh_Log(L"Native OmniButton#%s was created before a compatible tray style was captured.",
                       name);
            }
        } else {
            Wh_Log(L"Native tray element %s#%s is not projected as Control; cannot apply its live style.",
                   winrt::get_class_name(element).c_str(), name);
        }

        ApplyTrayButtonMetrics(element);
        Wh_Log(L"Created native tray element through XamlReader: %s#%s",
               winrt::get_class_name(element).c_str(), element.Name().c_str());
        return element;
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"XamlReader SystemTray.OmniButton creation failed: 0x%08X %s",
               e.code(), e.message().c_str());
    } catch (...) {
        Wh_Log(L"XamlReader SystemTray.OmniButton creation failed: 0x%08X",
               winrt::to_hresult());
    }

    return nullptr;
}

static wux::FrameworkElement CreateFallbackButton(PCWSTR name) {
    wuc::Button button;
    button.Name(name);
    button.HorizontalAlignment(wux::HorizontalAlignment::Center);
    button.VerticalAlignment(wux::VerticalAlignment::Center);
    button.HorizontalContentAlignment(wux::HorizontalAlignment::Center);
    button.VerticalContentAlignment(wux::VerticalAlignment::Center);

    if (g_nativeGroupedButtonStyle) {
        try {
            button.Style(g_nativeGroupedButtonStyle);
            Wh_Log(L"Applied captured grouped-button style to fallback Button#%s.",
                   name);
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"Applying captured grouped-button style to Button#%s failed: 0x%08X %s",
                   name, e.code(), e.message().c_str());
            button.Padding({0, 0, 0, 0});
            button.BorderThickness({0, 0, 0, 0});
            button.Background(wuxm::SolidColorBrush(wu::Colors::Transparent()));
        } catch (...) {
            Wh_Log(L"Applying captured grouped-button style to Button#%s failed: 0x%08X",
                   name, winrt::to_hresult());
            button.Padding({0, 0, 0, 0});
            button.BorderThickness({0, 0, 0, 0});
            button.Background(wuxm::SolidColorBrush(wu::Colors::Transparent()));
        }
    } else {
        button.Padding({0, 0, 0, 0});
        button.BorderThickness({0, 0, 0, 0});
        button.Background(wuxm::SolidColorBrush(wu::Colors::Transparent()));
        Wh_Log(L"No captured grouped-button style; using plain fallback Button#%s.",
               name);
    }

    ApplyTrayButtonMetrics(button);
    return button;
}

static bool SetElementIcon(wux::FrameworkElement const& element,
                           wux::UIElement const& icon) {
    if (auto contentControl = element.try_as<wuc::ContentControl>()) {
        contentControl.Content(icon);
        Wh_Log(L"Set icon through ContentControl on %s#%s.",
               winrt::get_class_name(element).c_str(), element.Name().c_str());
        return true;
    }

    if (auto itemsControl = element.try_as<wuc::ItemsControl>()) {
        itemsControl.Items().Append(icon);
        Wh_Log(L"Set icon through ItemsControl.Items on %s#%s.",
               winrt::get_class_name(element).c_str(), element.Name().c_str());
        return true;
    }

    Wh_Log(L"Cannot set icon content on %s#%s: not ContentControl.",
           winrt::get_class_name(element).c_str(), element.Name().c_str());
    return false;
}

// OmniButton's stock template is designed around the grouped Quick Settings
// content: an ItemsPresenter containing a horizontal stack of several entries.
// A button made with XamlReader gets the same template, but its generated item
// host keeps the grouped layout's left bias. Centre the *template's item host*,
// leaving the OmniButton, its BackgroundBorder, and all of its native visual
// states untouched.
static void CenterNativeOmniButtonItemHost(wux::FrameworkElement const& button) {
    try {
        std::vector<wux::DependencyObject> stack;
        stack.push_back(button);
        int centeredHosts = 0;

        while (!stack.empty()) {
            auto current = stack.back();
            stack.pop_back();

            auto element = current.try_as<wux::FrameworkElement>();
            if (element && current != button) {
                const auto className = winrt::get_class_name(current);
                if (_wcsicmp(className.c_str(),
                             L"Windows.UI.Xaml.Controls.ItemsPresenter") == 0 ||
                    _wcsicmp(className.c_str(),
                             L"Windows.UI.Xaml.Controls.StackPanel") == 0) {
                    element.HorizontalAlignment(wux::HorizontalAlignment::Center);
                    element.VerticalAlignment(wux::VerticalAlignment::Center);
                    ++centeredHosts;
                }

                if (auto content = current.try_as<wuc::ContentControl>()) {
                    content.HorizontalContentAlignment(wux::HorizontalAlignment::Center);
                    content.VerticalContentAlignment(wux::VerticalAlignment::Center);
                }
            }

            const int count = wuxm::VisualTreeHelper::GetChildrenCount(current);
            for (int i = 0; i < count; ++i) {
                auto child = wuxm::VisualTreeHelper::GetChild(current, i);
                if (child) {
                    stack.push_back(child);
                }
            }
        }

        Wh_Log(L"Centered %d native OmniButton item-host element(s) for %s#%s.",
               centeredHosts, winrt::get_class_name(button).c_str(),
               button.Name().c_str());
    } catch (...) {
        Wh_Log(L"CenterNativeOmniButtonItemHost failed for %s#%s: 0x%08X",
               winrt::get_class_name(button).c_str(), button.Name().c_str(),
               winrt::to_hresult());
    }
}

struct TrayButtonInputState {
    int wheelRemainder = 0;
    HMONITOR wheelMonitor = nullptr;
    ULONGLONG lastWheelTick = 0;
    bool enterDown = false;
    bool spaceDown = false;

    int ConsumeWheelDelta(int delta, ULONGLONG now) {
        if (now - lastWheelTick > 1500) wheelRemainder = 0;
        lastWheelTick = now;
        const long long total = static_cast<long long>(wheelRemainder) + delta;
        wheelRemainder = static_cast<int>(total % WHEEL_DELTA);
        return static_cast<int>(total / WHEEL_DELTA);
    }
};

static void AttachTrayButtonHandlers(wux::FrameworkElement const& element,
                                     ButtonKind kind) {
    if (kind == ButtonKind::Battery) {
        auto token = element.SizeChanged([](auto const&, auto const&) {
            // Reconcile the border against the final arranged size, rather
            // than leaving margins calculated from the previous orientation.
            if (!g_unloading) PostTrayRefresh(false);
        });
        g_uiEventRevokers.push_back([weak = winrt::make_weak(element), token] {
            if (auto source = weak.get()) source.SizeChanged(token);
        });
    }
    auto uiElement = element.as<wux::UIElement>();
    {
        auto token = uiElement.PointerEntered([kind](wf::IInspectable const& sender,
                                                 wuxi::PointerRoutedEventArgs const&) {
            if (!g_unloading) ApplyHoverBackgroundMetrics(sender.as<wux::FrameworkElement>());
            if (!g_unloading && kind == ButtonKind::Project)
                RequestTrayRefresh(RefreshDisplay);
        });
        g_uiEventRevokers.push_back([weak = winrt::make_weak(uiElement), token] {
            if (auto source = weak.get()) source.PointerEntered(token);
        });
    }
    auto input = std::make_shared<TrayButtonInputState>();
    if (auto control = element.try_as<wuc::Control>()) {
        control.IsTabStop(true);
        control.UseSystemFocusVisuals(true);
    }
    wuxa::AutomationProperties::SetHelpText(element,
        L"Press Enter or Space to activate. Press Shift+F10 or the Menu key for options.");

    {
        auto eventSource = uiElement;
        auto eventToken = eventSource.KeyDown([kind, input](wf::IInspectable const& sender,
                                    wuxi::KeyRoutedEventArgs const& args) {
        if (g_unloading) return;
        using Key = winrt::Windows::System::VirtualKey;
        const auto key = args.Key();
        if (key == Key::Enter) {
            args.Handled(true);
            if (!input->enterDown) {
                input->enterDown = true;
                HandleTrayButtonClick(kind);
            }
        } else if (key == Key::Space) {
            input->spaceDown = true;
            args.Handled(true);
        } else if (key == Key::Application ||
                   (key == Key::F10 && (GetKeyState(VK_SHIFT) & 0x8000))) {
            args.Handled(true);
            ShowTrayContextMenu(sender.as<wux::FrameworkElement>(), kind);
        }
    });
        g_uiEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.KeyDown(eventToken);
        });
    }
    {
        auto eventSource = uiElement;
        auto eventToken = eventSource.KeyUp([kind, input](wf::IInspectable const&,
                                  wuxi::KeyRoutedEventArgs const& args) {
        if (g_unloading) return;
        using Key = winrt::Windows::System::VirtualKey;
        if (args.Key() == Key::Enter) {
            input->enterDown = false;
            args.Handled(true);
        } else if (args.Key() == Key::Space) {
            const bool activate = input->spaceDown;
            input->spaceDown = false;
            args.Handled(true);
            if (activate) HandleTrayButtonClick(kind);
        }
    });
        g_uiEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.KeyUp(eventToken);
        });
    }
    {
        auto eventSource = uiElement;
        auto eventToken = eventSource.LostFocus([input](wf::IInspectable const&, wux::RoutedEventArgs const&) {
        if (g_unloading) return;
        input->enterDown = input->spaceDown = false;
    });
        g_uiEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.LostFocus(eventToken);
        });
    }

    {
        auto eventSource = uiElement;
        auto eventToken = eventSource.RightTapped(
        [kind](wf::IInspectable const& sender,
               wuxi::RightTappedRoutedEventArgs const& args) {
        if (g_unloading) return;
            auto element = sender.try_as<wux::FrameworkElement>();
            if (element) {
                ShowTrayContextMenu(element, kind);
            }
            args.Handled(true);
        });
        g_uiEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.RightTapped(eventToken);
        });
    }

    {
        auto eventSource = uiElement;
        auto eventToken = eventSource.Tapped([kind](wf::IInspectable const&,
                            wuxi::TappedRoutedEventArgs const& args) {
        if (g_unloading) return;
        if (GetTickCount64()<g_trayDragSuppressUntil || ConsumeSuppressedTap(kind)) {
            args.Handled(true);
            return;
        }

        HandleTrayButtonClick(kind);
        args.Handled(true);
    });
        g_uiEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Tapped(eventToken);
        });
    }

    {
        auto eventSource = uiElement;
        auto eventToken = eventSource.PointerPressed(
        [kind](wf::IInspectable const& sender,
               wuxi::PointerRoutedEventArgs const& args) {
        if (g_unloading) return;
            auto element = sender.try_as<wux::UIElement>();
            auto point = args.GetCurrentPoint(element);
            if (!point.Properties().IsMiddleButtonPressed()) {
                return;
            }

            SuppressMiddleClickTap(kind);
            if (kind == ButtonKind::Sound && g_settings.soundMiddleClickToggleMute) {
                ToggleDefaultEndpointMute();
            } else if (kind == ButtonKind::Bluetooth && g_settings.bluetoothMiddleClickToggle) {
                ToggleTrayRadio(wdr::RadioKind::Bluetooth);
            } else if (kind == ButtonKind::Network && g_settings.networkMiddleClickToggle) {
                ToggleTrayRadio(wdr::RadioKind::WiFi);
            } else if (kind == ButtonKind::Battery && g_settings.batteryMiddleClickToggle) {
                ToggleTrayEnergySaver();
            } else {
                std::wstring action;
                switch (kind) {
                    case ButtonKind::Sound: action = g_settings.soundMiddleClickAction; break;
                    case ButtonKind::Bluetooth: action = g_settings.bluetoothMiddleClickAction; break;
                    case ButtonKind::Network: action = g_settings.networkMiddleClickAction; break;
                    case ButtonKind::ControlCenter: action = g_settings.controlCenterMiddleClickAction; break;
                    case ButtonKind::Battery: action = g_settings.batteryMiddleClickAction; break;
                    default: break;
                }
                if (!action.empty()) ExecuteAction(action);
            }
            args.Handled(true);
        });
        g_uiEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.PointerPressed(eventToken);
        });
    }

    if (kind == ButtonKind::Sound || kind == ButtonKind::ControlCenter) {
        auto eventToken = uiElement.PointerWheelChanged(
            [kind, input](wf::IInspectable const& sender,
                          wuxi::PointerRoutedEventArgs const& args) {
                if (g_unloading) return;
                const auto action = kind == ButtonKind::Sound ? TrayWheelAction::Volume :
                    g_settings.controlCenterWheelAction;
                if (action == TrayWheelAction::None) return;
                auto point = args.GetCurrentPoint(sender.try_as<wux::UIElement>());
                if (point.Properties().IsHorizontalMouseWheel()) return;
                const int delta = point.Properties().MouseWheelDelta();
                if (!delta) return;
                HMONITOR monitor = nullptr;
                if (action == TrayWheelAction::Brightness) {
                    POINT cursor{};
                    if (!GetCursorPos(&cursor)) return;
                    monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONULL);
                    if (!monitor) return;
                    // Do not carry a fractional notch over to another display.
                    if (input->wheelMonitor != monitor) {
                        input->wheelRemainder = 0;
                        input->wheelMonitor = monitor;
                    }
                }
                const int steps = input->ConsumeWheelDelta(delta, GetTickCount64());
                if (steps) {
                    if (action == TrayWheelAction::Volume) StepDefaultEndpointVolume(steps);
                    else DisplayBrightness::QueueWheel(monitor, steps);
                }
                args.Handled(true);
            });
        g_uiEventRevokers.push_back([weakSource = winrt::make_weak(uiElement), eventToken] {
            if (auto source = weakSource.get()) source.PointerWheelChanged(eventToken);
        });
    }
}

static wux::FrameworkElement CreateTrayButton(ButtonKind kind,
                                              PCWSTR glyph,
                                              PCWSTR name,
                                              PCWSTR tooltip) {
    // OmniButton is the private tray control that accepts injected XAML
    // content on this build while keeping the native pointer-over chrome.
    auto element = TryCreateNativeOmniButton(name);
    bool nativeElement = static_cast<bool>(element);
    if (!element) {
        element = CreateFallbackButton(name);
    }

    SetTrayToolTip(element, LocalizedText(tooltip));

    IconLayers icon = CreateTrayIconLayers(glyph);
    bool iconSet = SetElementIcon(element, icon.host);
    if (!iconSet && nativeElement) {
        if (!iconSet) {
            Wh_Log(L"Native tray element#%s has no public content/items "
                   L"surface; falling back to styled public Button.", name);
            element = CreateFallbackButton(name);
            icon = CreateTrayIconLayers(glyph);
            iconSet = SetElementIcon(element, icon.host);
        }
        SetTrayToolTip(element, LocalizedText(tooltip));
    }

    if (kind == ButtonKind::Bluetooth) {
        g_bluetoothIcon = icon;
    } else if (kind == ButtonKind::Network) {
        g_networkIcon = icon;
    } else if (kind == ButtonKind::Sound) {
        g_soundIcon = icon;
    } else if (kind == ButtonKind::QuickSettings) {
        g_compactGroupedIcon = icon;
    } else if (kind == ButtonKind::Battery) {
        g_batteryIcon = icon;
    } else if (kind >= ButtonKind::Project && kind <= ButtonKind::Cast) {
        g_extraIcons[static_cast<size_t>(kind) - static_cast<size_t>(ButtonKind::Project)] = icon;
    }

    AttachTrayButtonHandlers(element, kind);
    AttachTrayCheckedState(element,kind);

    if (nativeElement &&
        _wcsicmp(winrt::get_class_name(element).c_str(),
                 L"SystemTray.OmniButton") == 0) {
        // The private control's visual tree exists only once it is in the live
        // taskbar. Do this on Loaded rather than offsetting the FontIcon itself.
        {
        auto eventSource = element;
        auto eventToken = eventSource.Loaded([](wf::IInspectable const& sender,
                          wux::RoutedEventArgs const&) {
        if (g_unloading) return;
            if (auto button = sender.try_as<wux::FrameworkElement>()) {
                ApplyTrayButtonMetrics(button);
                CenterNativeOmniButtonItemHost(button);
                ApplyHoverBackgroundMetrics(button);
            }
        });
        g_uiEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Loaded(eventToken);
        });
    }
    }

    return element;
}

struct OrderedTrayButtons {
    std::vector<wux::FrameworkElement> all;
};

static std::vector<ButtonKind> GetVisibleButtonOrder();
static wux::FrameworkElement ButtonElementForKind(ButtonKind kind);


static wux::FrameworkElement ButtonElementForKind(ButtonKind kind) {
    if (kind >= ButtonKind::Project && kind <= ButtonKind::Cast)
        return g_extraButtons[static_cast<size_t>(kind) - static_cast<size_t>(ButtonKind::Project)];
    switch (kind) {
        case ButtonKind::Bluetooth:
            return g_bluetoothButton;
        case ButtonKind::Network:
            return g_networkButton;
        case ButtonKind::Sound:
            return g_soundButton;
        case ButtonKind::QuickSettings:
            return g_compactGroupedButton;
        case ButtonKind::Battery:
            return g_batteryButton;
        default:
            return nullptr;
    }
}

// Keep the shell's checked/hover/pressed states instead of painting a second
// background. The active button follows observed flyout visibility, not focus.
static bool IsTrayButtonFlyoutOpen(ButtonKind kind) {
    if(g_unloading)return false;
    if(kind==ButtonKind::Battery && g_embeddedBatteryVisible)return true;
    auto index=static_cast<size_t>(kind);if(index>=kButtonKindCount)return false;
    auto window=g_openedTrayFlyout[index].load();
    return window && IsRecordedTrayFlyout(window) && IsTrayFlyoutVisible(window);
}
static wux::VisualStateGroup FindTrayCommonStates(wux::DependencyObject const& node,int depth=0) {
    if(!node || depth>8)return nullptr;
    if(auto element=node.try_as<wux::FrameworkElement>())
        for(auto group:wux::VisualStateManager::GetVisualStateGroups(element))if(group.Name()==L"CommonStates")return group;
    for(int i=0,n=wuxm::VisualTreeHelper::GetChildrenCount(node);i<n;++i)
        if(auto group=FindTrayCommonStates(wuxm::VisualTreeHelper::GetChild(node,i),depth+1))return group;
    return nullptr;
}
static bool TrayPointerOver(wux::FrameworkElement const& button) {
    POINT point{};if(!g_taskbarWnd || !button.IsLoaded() || !GetCursorPos(&point) ||
        GetAncestor(WindowFromPoint(point),GA_ROOT)!=GetAncestor(g_taskbarWnd,GA_ROOT) || !ScreenToClient(g_taskbarWnd,&point))return false;
    auto root=button.XamlRoot();if(!root)return false;double scale=root.RasterizationScale();if(scale<=0)return false;
    auto bounds=button.TransformToVisual(nullptr).TransformBounds({0,0,float(button.ActualWidth()),float(button.ActualHeight())});
    return point.x/scale>=bounds.X && point.x/scale<bounds.X+bounds.Width &&
           point.y/scale>=bounds.Y && point.y/scale<bounds.Y+bounds.Height;
}
static PCWSTR TrayCheckedStateName(bool selected,bool over,bool pressed,bool enabled) {
    if(!enabled)return selected ? L"CheckedDisabled" : L"Disabled";
    if(pressed)return selected ? L"CheckedPressed" : L"Pressed";
    if(over)return selected ? L"CheckedPointerOver" : L"PointerOver";
    return selected ? L"Checked" : L"Normal";
}
struct TrayCheckedState : std::enable_shared_from_this<TrayCheckedState> {
    ButtonKind kind;winrt::weak_ref<wux::FrameworkElement> element;
    wux::VisualStateGroup group{nullptr};winrt::event_token changed{};
    std::vector<std::function<void()>> revokers;bool syncing=false,stopped=false;
    explicit TrayCheckedState(ButtonKind value):kind(value){}
    bool Has(PCWSTR name) const {for(auto state:group.States())if(state.Name()==name)return true;return false;}
    void Bind() {
        auto button=element.get();if(!button || !button.IsLoaded())return;
        auto next=FindTrayCommonStates(button);if(next==group)return;
        if(group && changed.value)group.CurrentStateChanged(changed);
        group=next;changed={};if(!group)return;
        changed=group.CurrentStateChanged([weak=weak_from_this()](auto const&,auto const&){
            if(auto state=weak.lock();state && !state->syncing && !state->stopped)RequestTrayCheckedRefresh();
        });
    }
    void Sync(bool selected) {
        if(stopped || syncing)return;Bind();auto button=element.get();if(!button || !group)return;
        auto control=button.try_as<wuc::Control>();auto current=group.CurrentState();if(!control || !current)return;
        auto name=current.Name();bool pressed=name==L"Pressed" || name==L"CheckedPressed";
        PCWSTR target=TrayCheckedStateName(selected,TrayPointerOver(button),pressed,control.IsEnabled());
        if(!Has(target)) {
            // Older/public fallback templates have no checked variants.
            target=TrayCheckedStateName(false,selected || TrayPointerOver(button),pressed,control.IsEnabled());
            if(!Has(target))return;
        }
        if(name==target)return;
        syncing=true;try{wux::VisualStateManager::GoToState(control,target,true);}catch(...){syncing=false;throw;}syncing=false;
    }
    void Attach(wux::FrameworkElement const& button) {
        element=winrt::make_weak(button);auto weak=weak_from_this();
        auto loaded=button.Loaded([weak](auto const&,auto const&){if(auto state=weak.lock();state && !state->stopped){state->Bind();RequestTrayCheckedRefresh();}});
        revokers.push_back([source=winrt::make_weak(button),loaded]{if(auto value=source.get())value.Loaded(loaded);});
        for(auto event:{wux::UIElement::PointerEnteredEvent(),wux::UIElement::PointerExitedEvent(),wux::UIElement::PointerPressedEvent(),wux::UIElement::PointerReleasedEvent()}) {
            auto handler=winrt::box_value(wuxi::PointerEventHandler([](auto const&,auto const&){RequestTrayCheckedRefresh();}));
            button.AddHandler(event,handler,true);revokers.push_back([source=winrt::make_weak(button),event,handler]{if(auto value=source.get())value.RemoveHandler(event,handler);});
        }
        Bind();RequestTrayCheckedRefresh();
    }
    void Remove() {
        stopped=true;if(group && changed.value){group.CurrentStateChanged(changed);changed={};}
        RevokeEvents(revokers);
        if(auto button=element.get();button && button.IsLoaded())if(auto control=button.try_as<wuc::Control>())
            wux::VisualStateManager::GoToState(control,TrayPointerOver(button) ? L"PointerOver" : L"Normal",false);
        group=nullptr;element={};
    }
};
[[clang::no_destroy]] static std::vector<std::shared_ptr<TrayCheckedState>> g_trayCheckedStates;
static void AttachTrayCheckedState(wux::FrameworkElement const& element,ButtonKind kind) {
    auto state=std::make_shared<TrayCheckedState>(kind);g_trayCheckedStates.push_back(state);state->Attach(element);
}
static void RefreshTrayCheckedStates() {
    for(auto const& state:g_trayCheckedStates)try{state->Sync(IsTrayButtonFlyoutOpen(state->kind));}
        catch(...){Wh_Log(L"Tray checked state refresh failed: %08X",winrt::to_hresult());}
}
static void ClearTrayCheckedStates() {
    auto states=std::move(g_trayCheckedStates);g_trayCheckedStates.clear();
    for(auto const& state:states)try{state->Remove();}catch(...){Wh_Log(L"Tray checked state cleanup failed: %08X",winrt::to_hresult());}
}

// Tray Icons by HeyOkay (GPL-3.0-only). Keep every slot still until release.
struct TrayDragState {
    int source=-1, target=-1;
    double start=0, crossStart=0;
    bool active=false;

    // A boundary is a gap in the original order. Remove the source before
    // converting that gap into the destination index for MoveTrayButton.
    template<class Cells>
    int Move(double axis,double cross,double extent,double crossSize,const Cells& cells) {
        if(!active && (std::abs(axis-start)>=4. || std::abs(cross-crossStart)>=4.))
            active=true;
        target=-1;
        if(!active || axis<0 || axis>=extent || cross<0 || cross>=crossSize)return -1;
        int i=0;
        while(i+1<static_cast<int>(cells.size()) && axis>=cells[i+1].origin)++i;
        const int boundary=i+(axis>=cells[i].origin+cells[i].size*.5);
        target=boundary-(boundary>source);
        return i==source ? -1 : boundary;
    }
};
static std::vector<ButtonKind> MoveTrayButton(std::vector<ButtonKind> order,ButtonKind source,ButtonKind target) {
    auto a=std::find(order.begin(),order.end(),source),b=std::find(order.begin(),order.end(),target);
    if(a!=order.end() && b!=order.end()) {if(a<b)std::rotate(a,a+1,b+1);else if(a>b)std::rotate(b,a,a+1);}
    return order;
}
struct TrayReorder : std::enable_shared_from_this<TrayReorder> {
    using Preview=wux::Hosting::ElementCompositionPreview;
    struct Cell {
        ButtonKind kind;
        wux::FrameworkElement button{nullptr};
        double origin=0,size=0;
        int row=0,column=0,rowSpan=1,columnSpan=1;
    };
    wuc::Panel panel{nullptr};std::vector<Cell> cells;std::vector<std::function<void()>> revokers;
    TrayDragState drag;wux::DispatcherTimer timer{nullptr};winrt::event_token tick{};
    wuxi::Pointer pointer{nullptr};
    POINT screenStart{};double scale=1;wuxm::GeneralTransform inverse{nullptr};
    bool vertical=false,stopped=false;double extent=0,first=0,crossSize=0;
    wu::Composition::ContainerVisual overlay{nullptr},owner{nullptr};
    wu::Composition::SpriteVisual icon{nullptr},line{nullptr};
    wux::FrameworkElement dimmed{nullptr};
    wf::IInspectable opacityLocal{nullptr};
    wux::Data::BindingBase opacityBinding{nullptr};

    bool Measure() {
        cells.clear();auto kinds=GetVisibleButtonOrder();
        for(auto kind:kinds) {
            auto b=ButtonElementForKind(kind);
            if(!b || b.Visibility()!=wux::Visibility::Visible || b.ActualWidth()<=0 || b.ActualHeight()<=0 ||
                wuxm::VisualTreeHelper::GetParent(b)!=panel)continue;
            cells.push_back({kind,b});
        }
        if(cells.size()<2)return false;
        auto a=cells.front().button.TransformToVisual(panel).TransformPoint({0,0});
        auto b=cells.back().button.TransformToVisual(panel).TransformPoint({0,0});
        vertical=std::abs(b.Y-a.Y)>std::abs(b.X-a.X);
        std::sort(cells.begin(),cells.end(),[&](auto const& x,auto const& y){
            auto p=x.button.TransformToVisual(panel).TransformPoint({0,0}),q=y.button.TransformToVisual(panel).TransformPoint({0,0});
            return vertical ? p.Y<q.Y : p.X<q.X;
        });
        for(auto& c:cells) {
            c.row=wuc::Grid::GetRow(c.button);c.column=wuc::Grid::GetColumn(c.button);
            c.rowSpan=wuc::Grid::GetRowSpan(c.button);c.columnSpan=wuc::Grid::GetColumnSpan(c.button);
            auto p=c.button.TransformToVisual(panel).TransformPoint({0,0});auto m=c.button.Margin();
            c.origin=(vertical ? p.Y-m.Top : p.X-m.Left);
            c.size=vertical ? c.button.ActualHeight()+m.Top+m.Bottom : c.button.ActualWidth()+m.Left+m.Right;
        }
        first=cells.front().origin;extent=cells.back().origin+cells.back().size-first;
        for(size_t i=0;i<cells.size();++i){cells[i].origin-=first;if(i+1<cells.size())cells[i].size=cells[i+1].origin-first-cells[i].origin;}
        crossSize=vertical ? panel.ActualWidth() : panel.ActualHeight();
        return extent>0;
    }
    // Each injected button has exactly one item. Capture that subtree,
    // including battery layers and optional labels, without its hover chrome.
    static wux::FrameworkElement Content(wux::FrameworkElement const& button) {
        if(auto control=button.try_as<wuc::ContentControl>())
            return control.Content().try_as<wux::FrameworkElement>();
        if(auto items=button.try_as<wuc::ItemsControl>();items && items.Items().Size())
            return items.Items().GetAt(0).try_as<wux::FrameworkElement>();
        return nullptr;
    }
    void BeginPreview() {
        auto button=cells[drag.source].button;
        auto content=Content(button);
        if(!content || content.ActualWidth()<=0 || content.ActualHeight()<=0)
            throw winrt::hresult_error(E_UNEXPECTED);
        auto source=Preview::GetElementVisual(content);
        auto compositor=source.Compositor();
        auto surface=compositor.CreateVisualSurface();
        surface.SourceVisual(source);
        surface.SourceSize({float(content.ActualWidth()),float(content.ActualHeight())});
        icon=compositor.CreateSpriteVisual();
        icon.Size(surface.SourceSize());
        icon.Brush(compositor.CreateSurfaceBrush(surface));

        line=compositor.CreateSpriteVisual();
        auto color=MakeIconBrush().as<wuxm::SolidColorBrush>().Color();
        color.A=139;
        line.Brush(compositor.CreateColorBrush(color));
        line.IsVisible(false);
        overlay=compositor.CreateContainerVisual();
        overlay.Children().InsertAtBottom(line);
        overlay.Children().InsertAtTop(icon);
        // Keep any existing hand-in visual installed by the shell or a styler.
        if(auto existing=Preview::GetElementChildVisual(panel)) {
            owner=existing.as<wu::Composition::ContainerVisual>();
            owner.Children().InsertAtTop(overlay);
        } else {
            Preview::SetElementChildVisual(panel,overlay);
        }

        auto prop=wux::UIElement::OpacityProperty();
        opacityLocal=button.ReadLocalValue(prop);
        if(auto expression=button.GetBindingExpression(prop))opacityBinding=expression.ParentBinding();
        dimmed=button;
        button.Opacity(button.Opacity()*.30);
        // Capture at the panel so moving over another button doesn't light it up.
        panel.CapturePointer(pointer);
        if(auto control=button.try_as<wuc::Control>())
            wux::VisualStateManager::GoToState(control,L"Normal",false);
    }
    void Restore() noexcept {
        try {
            if(overlay) {
                if(owner)owner.Children().Remove(overlay);
                else if(Preview::GetElementChildVisual(panel)==overlay)
                    Preview::SetElementChildVisual(panel,nullptr);
            }
        } catch(...) {Wh_Log(L"Tray drag preview cleanup failed: %08X",winrt::to_hresult());}
        overlay=nullptr;owner=nullptr;line=nullptr;icon=nullptr;
        try {
            if(dimmed) {
                auto prop=wux::UIElement::OpacityProperty();
                if(opacityBinding)dimmed.SetBinding(prop,opacityBinding);
                else if(opacityLocal==wux::DependencyProperty::UnsetValue())dimmed.ClearValue(prop);
                else dimmed.SetValue(prop,opacityLocal);
            }
        } catch(...) {Wh_Log(L"Tray drag opacity restore failed: %08X",winrt::to_hresult());}
        dimmed=nullptr;opacityLocal=nullptr;opacityBinding=nullptr;
    }
    void UpdatePreview(double axis,double cross) {
        bool was=drag.active;
        int gap=drag.Move(axis,cross,extent,crossSize,cells);
        if(!drag.active)return;
        if(!was)BeginPreview();
        auto pixel=[this](double x){return float(std::round(x*scale)/scale);};
        auto size=icon.Size();
        double x=vertical ? cross : first+axis;
        double y=vertical ? first+axis : cross;
        icon.Offset({pixel(x-size.x),pixel(y-size.y),0});
        line.IsVisible(gap>=0);
        if(gap<0)return;
        double edge=first+(gap==static_cast<int>(cells.size()) ? extent : cells[gap].origin);
        float length=pixel((std::min)(24.,crossSize));
        float thickness=pixel(1.);
        float along=pixel(edge-thickness*.5);
        float across=pixel((crossSize-length)*.5);
        line.Size({vertical ? length : thickness,vertical ? thickness : length});
        line.Offset({vertical ? across : along,vertical ? along : across,0});
    }
    static void AnimateDrop(wux::FrameworkElement const& button) noexcept {
        try {
            if(!wu::ViewManagement::UISettings().AnimationsEnabled())return;
            auto content=Content(button);
            if(!content)return;
            auto visual=Preview::GetElementVisual(content);
            auto compositor=visual.Compositor();
            auto animation=compositor.CreateVector3KeyFrameAnimation();
            auto scale=visual.Scale();
            visual.CenterPoint({float(content.ActualWidth()*.5),float(content.ActualHeight()*.5),0});
            animation.InsertKeyFrame(0.f,{0,0,scale.z});
            animation.InsertKeyFrame(1.f,scale,
                compositor.CreateCubicBezierEasingFunction({.4f,0},{.6f,1}));
            animation.Duration(std::chrono::milliseconds(110));
            visual.StartAnimation(L"Scale",animation);
        } catch(...) {Wh_Log(L"Tray drop animation skipped: %08X",winrt::to_hresult());}
    }
    bool Arrange(std::vector<ButtonKind> const& order) {
        std::vector<wux::FrameworkElement> buttons;
        for(auto kind:order)if(auto b=ButtonElementForKind(kind);b && wuxm::VisualTreeHelper::GetParent(b)==panel)buttons.push_back(b);
        if(auto grid=panel.try_as<wuc::Grid>()) {
            struct Slot {int row,column,rowSpan,columnSpan;};std::vector<Slot> slots;
            for(auto const& c:cells)slots.push_back({c.row,c.column,c.rowSpan,c.columnSpan});
            std::vector<wux::FrameworkElement> shown;
            for(auto const& b:buttons)if(std::any_of(cells.begin(),cells.end(),[&](auto const& c){return c.button==b;}))shown.push_back(b);
            if(shown.size()!=slots.size())return false;
            for(size_t i=0;i<slots.size();++i)for(size_t j=0;j<i;++j)
                if(slots[i].row==slots[j].row && slots[i].column==slots[j].column)return false;
            for(size_t i=0;i<shown.size();++i){wuc::Grid::SetRow(shown[i],slots[i].row);wuc::Grid::SetColumn(shown[i],slots[i].column);
                wuc::Grid::SetRowSpan(shown[i],slots[i].rowSpan);wuc::Grid::SetColumnSpan(shown[i],slots[i].columnSpan);}
        }
        {
            auto children=panel.Children();std::vector<uint32_t> indices;
            for(auto const& b:buttons){uint32_t i;if(!children.IndexOf(b,i))return false;indices.push_back(i);}
            std::sort(indices.begin(),indices.end());
            for(auto i=indices.rbegin();i!=indices.rend();++i)children.RemoveAt(*i);
            for(size_t i=0;i<buttons.size();++i)children.InsertAt(indices[i],buttons[i]);
        }
        panel.InvalidateMeasure();panel.InvalidateArrange();return true;
    }
    void StopFrames() {if(timer){timer.Stop();if(tick.value)timer.Tick(tick);tick={};timer=nullptr;}}
    void Finish(bool drop) {
        auto previous=std::exchange(drag,{});
        if(previous.source<0)return;
        StopFrames();
        if(previous.active || !drop)g_trayDragSuppressUntil=GetTickCount64()+350;
        Restore();
        auto pressed=std::exchange(pointer,nullptr);
        try{if(previous.active && pressed)panel.ReleasePointerCapture(pressed);}catch(...){}
        if(!drop || !previous.active || previous.target<0 || previous.source==previous.target)return;
        std::vector<ButtonKind> order;size_t start=0;
        do {auto end=g_settings.buttonOrder.find(L',',start);ButtonKind kind{};
            if(TryParseButtonKind(g_settings.buttonOrder.substr(start,end==std::wstring::npos ? end : end-start),&kind) &&
                std::find(order.begin(),order.end(),kind)==order.end())order.push_back(kind);
            if(end==std::wstring::npos)break;start=end+1;
        }while(start<=g_settings.buttonOrder.size());
        for(auto kind:{ButtonKind::Project,ButtonKind::Cast})if(std::find(order.begin(),order.end(),kind)==order.end())order.push_back(kind);
        auto moved=MoveTrayButton(order,cells[previous.source].kind,cells[previous.target].kind);
        std::wstring saved;for(auto kind:moved){if(!saved.empty())saved+=L",";saved+=ButtonKindName(kind);}
        if(!Arrange(moved)){Wh_Log(L"Tray drag cancelled: unsupported parent layout");return;}
        if(!Wh_SetStringValue(L"trayDragOrder",(saved).c_str())) {
            Arrange(order);Wh_Log(L"Tray drag order could not be saved");return;
        }
        AnimateDrop(cells[previous.source].button);
        g_settings.buttonOrder=std::move(saved);Wh_Log(L"Saved dragged tray order: %s",g_settings.buttonOrder.c_str());
    }
    bool CanContinue() const {
        if(stopped || g_unloading || g_settings.lockTrayPositions || !panel.IsLoaded() ||
           GetAsyncKeyState(VK_ESCAPE)<0)return false;
        for(auto const& c:cells)
            if(!c.button.IsLoaded() || c.button.Visibility()!=wux::Visibility::Visible ||
               wuxm::VisualTreeHelper::GetParent(c.button)!=panel)return false;
        return true;
    }
    void Render() {
        if(drag.source<0)return;
        if(!CanContinue()){Finish(false);return;}
        POINT cursor{};
        if(!GetCursorPos(&cursor) || !inverse){Finish(false);return;}
        auto zero=inverse.TransformPoint({0,0});
        auto delta=inverse.TransformPoint({static_cast<float>((cursor.x-screenStart.x)/scale),
                                           static_cast<float>((cursor.y-screenStart.y)/scale)});
        UpdatePreview(drag.start+(vertical ? delta.Y-zero.Y : delta.X-zero.X),
                      drag.crossStart+(vertical ? delta.X-zero.X : delta.Y-zero.Y));
        int key=GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
        if(GetAsyncKeyState(key)>=0)Finish(true);
    }
    void Pointer(wux::RoutedEvent const& event,wuxi::PointerRoutedEventArgs const& args) {
        if(stopped || g_unloading || g_settings.lockTrayPositions ||
           args.Pointer().PointerDeviceType()!=winrt::Windows::Devices::Input::PointerDeviceType::Mouse)return;
        bool down=event==wux::UIElement::PointerPressedEvent();
        if(!down && (!pointer || args.Pointer().PointerId()!=pointer.PointerId()))return;
        if(!down && (event==wux::UIElement::PointerCanceledEvent() || !CanContinue())){Finish(false);return;}
        auto point=args.GetCurrentPoint(panel);auto position=point.Position();
        double cross=vertical ? position.X : position.Y;
        if(down) {
            if(point.Properties().PointerUpdateKind()!=winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonPressed)return;
            Finish(false);if(!Measure())return;
            int source=-1;
            for(auto node=args.OriginalSource().try_as<wux::DependencyObject>();node && node!=panel;node=wuxm::VisualTreeHelper::GetParent(node))
                for(size_t i=0;i<cells.size();++i)if(cells[i].button==node)source=static_cast<int>(i);
            if(source<0 || !GetCursorPos(&screenStart))return;
            double axis=(vertical ? position.Y : position.X)-first;
            cross=vertical ? position.X : position.Y;
            if(axis<0 || axis>=extent)return;
            drag={source,source,axis,cross};pointer=args.Pointer();
            scale=panel.XamlRoot().RasterizationScale();
            if(scale<=0)scale=1;
            inverse=panel.TransformToVisual(nullptr).Inverse();
            auto weak=weak_from_this();timer=wux::DispatcherTimer();timer.Interval(std::chrono::milliseconds(16));
            tick=timer.Tick([weak](auto const&,auto const&){if(auto self=weak.lock())try{self->Render();}catch(...){self->Finish(false);}});timer.Start();
            return;
        }
        UpdatePreview((vertical ? position.Y : position.X)-first,cross);
        if(drag.active)args.Handled(true);
        if(event==wux::UIElement::PointerReleasedEvent() && !point.Properties().IsLeftButtonPressed())Finish(true);
    }
    void Attach(wuc::Panel const& parent) {
        panel=parent;
        for(auto event:{wux::UIElement::PointerPressedEvent(),wux::UIElement::PointerMovedEvent(),
                       wux::UIElement::PointerReleasedEvent(),wux::UIElement::PointerCanceledEvent()}) {
            auto handler=winrt::box_value(wuxi::PointerEventHandler([weak=weak_from_this(),event](auto const&,auto const& args){
                if(auto self=weak.lock())try{self->Pointer(event,args);}catch(...){self->Finish(false);Wh_Log(L"Tray drag failed: %08X",winrt::to_hresult());}}));
            panel.AddHandler(event,handler,true);revokers.push_back([weak=winrt::make_weak(panel),event,handler]{if(auto p=weak.get())p.RemoveHandler(event,handler);});
        }
    }
    void Remove(){stopped=true;Finish(false);RevokeEvents(revokers);cells.clear();panel=nullptr;}
};
[[clang::no_destroy]] static std::shared_ptr<TrayReorder> g_trayReorder;
static void StopTrayReorder(){if(auto old=std::exchange(g_trayReorder,nullptr))old->Remove();}
static void EnsureTrayReorder(){
    if(g_settings.lockTrayPositions){StopTrayReorder();return;}
    if(g_unloading || !g_trayPanel)return;
    if(g_trayReorder && g_trayReorder->panel==g_trayPanel)return;
    StopTrayReorder();g_trayReorder=std::make_shared<TrayReorder>();g_trayReorder->Attach(g_trayPanel);
}

static void SetTrayPercentageContent(
    wux::FrameworkElement const& button, wux::FrameworkElement const& iconHost,
    wuc::StackPanel& contentPanel, wuc::TextBlock& percentageText,
    PCWSTR contentName, PCWSTR textName, wux::Visibility visibility) {
    // Detach the glyph host from the original icon content before reparenting.
    if (auto items = button.try_as<wuc::ItemsControl>()) items.Items().Clear();
    else if (auto control = button.try_as<wuc::ContentControl>()) control.Content(nullptr);
    wuc::StackPanel content;
    contentPanel = content;
    content.Name(contentName);
    content.Orientation(wuc::Orientation::Horizontal);
    content.VerticalAlignment(wux::VerticalAlignment::Center);
    content.Spacing(4);
    // Percentage content has breathing room inside its hover surface.
    content.Margin({8, 0, 8, 0});
    content.Children().Append(iconHost);
    percentageText = wuc::TextBlock();
    percentageText.Name(textName);
    // Percentage is caption text, not a 16-DIP icon glyph. Let the tray's
    // caption style supply typography; retain a 12-DIP fallback if absent.
    percentageText.FontSize(12);
    try {
        auto style = wux::Application::Current().Resources().TryLookup(
            winrt::box_value(L"CaptionTextBlockStyle")).try_as<wux::Style>();
        if (style) {
            percentageText.Style(style);
            percentageText.ClearValue(wuc::TextBlock::FontSizeProperty());
        }
    } catch (...) {
        // The taskbar can be created before application resources exist.
    }
    percentageText.VerticalAlignment(wux::VerticalAlignment::Center);
    percentageText.HorizontalAlignment(wux::HorizontalAlignment::Center);
    wuxm::TranslateTransform percentageOffset;
    // Keep the full inter-item gap; only a small baseline correction is
    // needed. These are XAML DIPs, scaled by the monitor's DPI.
    percentageOffset.Y(-1);
    percentageText.RenderTransform(percentageOffset);
    percentageText.Visibility(visibility);
    content.Children().Append(percentageText);
    SetElementIcon(button, content);
}

static OrderedTrayButtons CreateTrayButtons() {
    OrderedTrayButtons buttons;
    if (g_settings.showBatteryButton) {
        g_batteryButton = CreateTrayButton(ButtonKind::Battery, g_settings.classicBatteryIcon ? L"\xEBA0" : L"\xF8D0",
            L"SeparateQuickSettingsXamlBattery", L"Battery");
        auto host = g_batteryIcon.host;
        // Let Classic use its normal square advance. SysBatt includes extra side bearings.
        // Let the glyph measure naturally; the outer icon-only button supplies
        // the stable width without clipping its font layout box.
        host.Width(NAN);
        host.Height(NAN);
        host.RenderTransform(wuxm::TranslateTransform());
        for (auto const& glyph : {g_batteryIcon.primary, g_batteryIcon.overlay, g_batteryIcon.underlay}) {
            glyph.FontFamily(g_settings.classicBatteryIcon ? wuxm::FontFamily(L"Segoe Fluent Icons") :
                g_nativeBatteryFont ? g_nativeBatteryFont :
                wuxm::FontFamily(L"SysBatt Fluent Icons"));
            glyph.FontSize(TrayGlyphSize(true));
            glyph.Width(NAN);
            glyph.Height(NAN);
        }
        // Replace the original icon content before reparenting its grid.
        // A separate layer leaves the native outline/fill/charging layers
        // intact and stays inside the battery's existing measurement box.
        if (!g_settings.classicBatteryIcon) {
            g_batteryLeafIcon = CreateBatteryLeaf();
            host.Children().Append(g_batteryLeafIcon);
        }
        SetTrayPercentageContent(g_batteryButton, host, g_batteryContent,
            g_batteryPercentageText, L"SeparateTrayBatteryContent",
            L"SeparateTrayBatteryPercentage", wux::Visibility::Collapsed);
        ApplyTrayButtonMetrics(g_batteryButton);
        UpdateSeparateBatteryButton();
    }

    if (g_settings.showBluetoothButton) {
        g_bluetoothButton =
            CreateTrayButton(ButtonKind::Bluetooth, L"\xE702",
                             L"SeparateQuickSettingsXamlBluetooth",
                             L"Bluetooth");
        Wh_Log(L"Bluetooth tray button created: element=%p icon=%p.",
               winrt::get_abi(g_bluetoothButton),
               winrt::get_abi(g_bluetoothIcon.primary));
    } else {
        g_bluetoothButton = nullptr;
    }

    if (g_settings.showNetworkButton) {
        g_networkButton =
            CreateTrayButton(ButtonKind::Network, L"\xE701",
                             L"SeparateQuickSettingsXamlNetwork",
                             L"Network");
    } else {
        g_networkButton = nullptr;
    }

    if (g_settings.showSoundButton) {
        g_soundButton = CreateTrayButton(ButtonKind::Sound, L"\xE767",
                                         L"SeparateQuickSettingsXamlSound",
                                         L"Sound");
        if (g_settings.showVolumePercentage) {
            SetTrayPercentageContent(g_soundButton, g_soundIcon.host, g_soundContent,
                g_soundPercentageText, L"SeparateTraySoundContent",
                L"SeparateTraySoundPercentage", wux::Visibility::Visible);
            if (g_settings.constantVolumeWidth) {
                // Measure every valid label with the actual caption typography,
                // including proportional digits, rather than assuming 100% is widest.
                wuc::TextBlock probe;
                probe.FontFamily(g_soundPercentageText.FontFamily());
                probe.FontSize(g_soundPercentageText.FontSize());
                probe.FontWeight(g_soundPercentageText.FontWeight());
                probe.FontStyle(g_soundPercentageText.FontStyle());
                probe.FontStretch(g_soundPercentageText.FontStretch());
                probe.CharacterSpacing(g_soundPercentageText.CharacterSpacing());
                g_soundPercentageReservedWidth = 0;
                for (int percent = 0; percent <= 100; ++percent) {
                    probe.Text(std::to_wstring(percent) + L"%");
                    probe.Measure({INFINITY, INFINITY});
                    g_soundPercentageReservedWidth = (std::max)(g_soundPercentageReservedWidth,
                        static_cast<double>(probe.DesiredSize().Width));
                }
                g_soundPercentageReservedWidth = std::ceil(g_soundPercentageReservedWidth);
                g_soundPercentageText.Width(g_soundPercentageReservedWidth);
                g_soundPercentageText.TextAlignment(wux::TextAlignment::Right);
            }
            ApplyTrayButtonMetrics(g_soundButton);
        }
    } else {
        g_soundButton = nullptr;
    }

    if (g_settings.showControlCenterButton) {
        auto compactGlyph =
            GlyphFromHexSetting(g_settings.controlCenterGlyph, L'\xF4C3');
        g_compactGroupedButton =
            CreateTrayButton(ButtonKind::QuickSettings, compactGlyph.c_str(),
                             L"SeparateQuickSettingsXamlControlCenter",
                             L"Control Center");
    } else {
        g_compactGroupedButton = nullptr;
    }

    struct ExtraButton {
        ButtonKind kind;
        bool visible;
        PCWSTR glyph;
        PCWSTR name;
        PCWSTR tooltip;
    };
    const auto projectGlyph = GlyphFromHexSetting(g_settings.projectGlyph, L'\xEBC6');
    const auto castGlyph = GlyphFromHexSetting(g_settings.castGlyph, L'\xF117');
    const ExtraButton extras[] = {
        {ButtonKind::Project, g_settings.showProjectButton, projectGlyph.c_str(),
         L"SeparateQuickSettingsXamlProject", L"Project"},
        {ButtonKind::Cast, g_settings.showCastButton, castGlyph.c_str(),
         L"SeparateQuickSettingsXamlCast", L"Cast"},
    };
    for (size_t i = 0; i < ARRAYSIZE(extras); ++i) {
        auto const& extra = extras[i];
        g_extraButtons[i] = extra.visible
            ? CreateTrayButton(extra.kind, extra.glyph, extra.name, extra.tooltip)
            : nullptr;
    }

    for (auto kind : GetVisibleButtonOrder()) {
        auto element = ButtonElementForKind(kind);
        if (element) buttons.all.push_back(element);
    }

    return buttons;
}

// Optional 16-DIP chevron glyph; preserve the native button and interaction.
struct ChevronStyle : std::enable_shared_from_this<ChevronStyle> {
    struct SavedProperty {
        wux::FrameworkElement owner{nullptr};
        wux::DependencyProperty property{nullptr};
        wf::IInspectable local{nullptr};
        wux::Data::BindingBase binding{nullptr};
        void Capture(wux::FrameworkElement const& element, wux::DependencyProperty const& prop) {
            owner = element; property = prop;
            local = owner.ReadLocalValue(property);
            if (auto expression = owner.GetBindingExpression(property)) binding = expression.ParentBinding();
        }
        void Restore() {
            if (!owner) return;
            if (binding) owner.SetBinding(property, binding);
            else if (local == wux::DependencyProperty::UnsetValue()) owner.ClearValue(property);
            else owner.SetValue(property, local);
            owner = nullptr; property = nullptr; local = nullptr; binding = nullptr;
        }
    };
    wux::FrameworkElement button{nullptr};
    SavedProperty glyphFontSize;
    winrt::event_token layoutUpdated{};
    bool applying = false;

    static wuc::TextBlock FindSizeTarget(wux::DependencyObject const& root, int depth = 0) {
        if (!root || depth > 12) return nullptr;
        if (auto text = root.try_as<wuc::TextBlock>(); text && text.Name() == L"InnerTextBlock") {
            auto parent = wuxm::VisualTreeHelper::GetParent(text).try_as<wux::FrameworkElement>();
            if (parent && parent.Name() == L"Base" &&
                winrt::get_class_name(parent) == L"SystemTray.AdaptiveTextBlock") return text;
        }
        for (int i = 0, count = wuxm::VisualTreeHelper::GetChildrenCount(root); i < count; ++i)
            if (auto found = FindSizeTarget(wuxm::VisualTreeHelper::GetChild(root, i), depth + 1)) return found;
        return nullptr;
    }

    void Apply() {
        if (applying || g_unloading) return;
        applying = true;
        try {
            if (glyphFontSize.owner && !glyphFontSize.owner.XamlRoot()) glyphFontSize.Restore();
            if (!glyphFontSize.owner) {
                if (auto text = FindSizeTarget(button)) {
                    glyphFontSize.Capture(text, wuc::TextBlock::FontSizeProperty());
                    text.FontSize(16);
                }
            }
            // Apply once per template instance, rather than fighting Styler
            // whenever another style changes the same property.
        } catch (...) { Wh_Log(L"Chevron size failed: %08X", winrt::to_hresult()); }
        applying = false;
    }

    void Attach(wux::FrameworkElement const& element) {
        button = element;
        auto weak = weak_from_this();
        layoutUpdated = button.LayoutUpdated([weak](auto const&, auto const&) {
            if (auto self = weak.lock()) self->Apply();
        });
        Apply();
    }

    void Remove() noexcept {
        applying = true;
        try {
            if (button && layoutUpdated.value) button.LayoutUpdated(layoutUpdated);
            // Preserve a later style applied by another mod.
            if (auto text = glyphFontSize.owner.try_as<wuc::TextBlock>(); text && text.FontSize() == 16)
                glyphFontSize.Restore();
        } catch (...) { Wh_Log(L"Chevron size restore failed: %08X", winrt::to_hresult()); }
        button = nullptr;
    }
};
[[clang::no_destroy]] static std::optional<std::vector<std::shared_ptr<ChevronStyle>>> g_chevronStyles;

static void RestoreChevronStyles() {
    if (!g_chevronStyles) return;
    for (auto const& style : *g_chevronStyles) style->Remove();
    g_chevronStyles.reset();
}

static void ApplyChevronStyles(wux::DependencyObject const& root, int depth = 0) {
    if (!root || depth > 48 || !g_settings.increaseChevronSize) return;
    if (auto element = root.try_as<wux::FrameworkElement>(); element &&
        winrt::get_class_name(element) == L"SystemTray.ChevronIconView") {
        if (!g_chevronStyles) g_chevronStyles.emplace();
        for (auto const& style : *g_chevronStyles) if (style->button == element) return;
        auto style = std::make_shared<ChevronStyle>();
        g_chevronStyles->push_back(style);
        style->Attach(element);
        return;
    }
    for (int i = 0, count = wuxm::VisualTreeHelper::GetChildrenCount(root); i < count; ++i)
        ApplyChevronStyles(wuxm::VisualTreeHelper::GetChild(root, i), depth + 1);
}

static bool TryInjectBesideControlCenterButton(wux::FrameworkElement const& root) {
    auto controlCenterButton = FindControlCenterButton(root);
    if (!controlCenterButton) {
        Wh_Log(L"TryInjectBesideControlCenterButton: ControlCenterButton not "
               L"found from root.");
        return false;
    }

    Wh_Log(L"TryInjectBesideControlCenterButton: ControlCenterButton found.");

    auto parentElement = FindAncestorFrameworkElement(controlCenterButton);
    if (!parentElement) {
        Wh_Log(L"TryInjectBesideControlCenterButton: parent not found.");
        return false;
    }

    if (auto parentPanel = parentElement.try_as<wuc::Panel>()) {
        RemoveInjectedControls(parentPanel);
        g_trayPanel = parentPanel;
        g_trayControlCenterButton = controlCenterButton;
        CaptureTrayButtonMetricsFromPanel(parentPanel, controlCenterButton);
        AttachTaskbarSizeRefreshHandlers(parentElement, controlCenterButton);
        ResolveNativeNetworkGlyphs();
        ResolveNativeSoundGlyphs();
        ApplyNativeBatteryFont();
        ResolveNativeBatteryGlyphs();
        HideOriginalGroupedButton(controlCenterButton);

        auto children = parentPanel.Children();
        uint32_t insertIndex = children.Size();
        uint32_t controlCenterIndex = 0;
        if (children.IndexOf(controlCenterButton.as<wux::UIElement>(),
                             controlCenterIndex)) {
            insertIndex = controlCenterIndex;
        }

        auto buttons = CreateTrayButtons();
        for (uint32_t i = 0; i < buttons.all.size(); ++i) {
            children.InsertAt(insertIndex + i,
                              buttons.all[i].as<wux::UIElement>());
        }

        UpdateDynamicXamlIcons();
        EnsureUpdateTimer();
        Wh_Log(L"TryInjectBesideControlCenterButton: injected into parent "
               L"panel %s#%s at index=%u.",
               winrt::get_class_name(parentElement).c_str(),
               parentElement.Name().c_str(), insertIndex);
        return true;
    }

    Wh_Log(L"TryInjectBesideControlCenterButton: parent is not a Panel: %s#%s",
           winrt::get_class_name(parentElement).c_str(),
           parentElement.Name().c_str());
    return false;
}

static void InsertGridTrayButtons(wuc::Grid const& trayGrid,
                                  std::vector<wux::FrameworkElement> const& buttons,
                                  int insertCol) {
    const int buttonCount = static_cast<int>(buttons.size());
    if (!trayGrid || buttonCount <= 0) {
        return;
    }

    RestoreGridTrayMutation();
    g_gridTrayMutation.emplace();
    g_gridTrayMutation->grid = winrt::make_weak(trayGrid);
    for (int i = 0; i < buttonCount; ++i) {
        wuc::ColumnDefinition column;
        column.Width({1.0, wux::GridUnitType::Auto});
        if (insertCol + i >=
            static_cast<int>(trayGrid.ColumnDefinitions().Size())) {
            trayGrid.ColumnDefinitions().Append(column);
        } else {
            trayGrid.ColumnDefinitions().InsertAt(insertCol + i, column);
        }
        g_gridTrayMutation->columns.push_back(column);
    }

    for (uint32_t i = 0; i < trayGrid.Children().Size(); ++i) {
        auto child =
            trayGrid.Children().GetAt(i).try_as<wux::FrameworkElement>();
        if (!child || IsInjectedElement(child)) {
            continue;
        }

        int childCol = wuc::Grid::GetColumn(child);
        if (childCol >= insertCol) {
            g_gridTrayMutation->shiftedChildren.emplace_back(
                winrt::make_weak(child), childCol);
            wuc::Grid::SetColumn(child, childCol + buttonCount);
        }
    }

    for (uint32_t i = 0; i < buttons.size(); ++i) {
        wuc::Grid::SetColumn(buttons[i], insertCol + static_cast<int>(i));
        trayGrid.Children().Append(buttons[i]);
    }

    Wh_Log(L"Inserted %d separated tray button(s) at SystemTrayFrameGrid column %d.",
           buttonCount, insertCol);
}

static bool ApplyXamlButtons() {
    if (g_unloading) {
        return false;
    }

    HWND taskbarWnd = g_taskbarWnd ? g_taskbarWnd : FindCurrentProcessTaskbarWnd();
    if (!taskbarWnd) {
        Wh_Log(L"ApplyXamlButtons: taskbar window not found.");
        return false;
    }
    g_taskbarWnd = taskbarWnd;
    Wh_Log(L"ApplyXamlButtons: taskbar window=%p", taskbarWnd);

    auto xamlRoot = GetTaskbarXamlRoot(taskbarWnd);
    if (!xamlRoot) {
        Wh_Log(L"ApplyXamlButtons: XamlRoot not found.");
        return false;
    }
    Wh_Log(L"ApplyXamlButtons: XamlRoot found.");

    auto root = xamlRoot.Content().try_as<wux::FrameworkElement>();
    if (!root) {
        Wh_Log(L"ApplyXamlButtons: root FrameworkElement not found.");
        return false;
    }
    Wh_Log(L"ApplyXamlButtons: root=%s#%s",
           winrt::get_class_name(root).c_str(), root.Name().c_str());

    ApplyChevronStyles(root);

    auto trayFrame = FindChildByName(root, L"SystemTrayFrameGrid");
    auto trayGrid = trayFrame.try_as<wuc::Grid>();
    if (!trayGrid) {
        Wh_Log(L"ApplyXamlButtons: SystemTrayFrameGrid not found.");
        if (!g_dumpedTree) {
            g_dumpedTree = true;
            Wh_Log(L"ApplyXamlButtons: dumping XAML tree because "
                   L"SystemTrayFrameGrid was not found.");
            DumpXamlTree(root, 0, 7);
        }
        if (TryInjectBesideControlCenterButton(root)) {
            return true;
        }
        return false;
    }
    Wh_Log(L"ApplyXamlButtons: SystemTrayFrameGrid found.");

    RemoveInjectedControls(trayGrid);

    auto controlCenterButton = FindControlCenterButton(trayGrid);
    if (controlCenterButton) {
        Wh_Log(L"ApplyXamlButtons: ControlCenterButton found, column=%d.",
               wuc::Grid::GetColumn(controlCenterButton));
    } else {
        Wh_Log(L"ApplyXamlButtons: ControlCenterButton not found; injecting at "
               L"end of SystemTrayFrameGrid.");
    }

    CaptureTrayButtonMetricsFromPanel(trayGrid, controlCenterButton);
    g_trayPanel = trayGrid;
    g_trayControlCenterButton = controlCenterButton;
    AttachTaskbarSizeRefreshHandlers(trayGrid, controlCenterButton);
    ResolveNativeNetworkGlyphs();
    ResolveNativeSoundGlyphs();
    ApplyNativeBatteryFont();
    ResolveNativeBatteryGlyphs();
    HideOriginalGroupedButton(controlCenterButton);

    int insertCol = static_cast<int>(trayGrid.ColumnDefinitions().Size());
    if (controlCenterButton) {
        insertCol = wuc::Grid::GetColumn(controlCenterButton);
        if (insertCol < 0) {
            insertCol = static_cast<int>(trayGrid.ColumnDefinitions().Size());
        }
    }

    auto buttons = CreateTrayButtons();
    InsertGridTrayButtons(trayGrid, buttons.all, insertCol);

    EnsureUpdateTimer();

    UpdateDynamicXamlIcons();
    Wh_Log(L"ApplyXamlButtons: injected native XAML tray buttons.");
    return true;
}

static void ApplyXamlButtonsWithRetry() {
    if (g_unloading) {
        return;
    }

    if (DetectTaskbarKind(g_taskbarWnd) == TaskbarKind::Legacy ||
        ApplyXamlButtons()) {
        g_retryCount = 0;
        if (g_retryTimer) {
            g_retryTimer.Stop();
            g_retryTimer = nullptr;
        }
        return;
    }

    if (++g_retryCount > 50) {
        Wh_Log(L"ApplyXamlButtonsWithRetry: giving up after %d attempts.",
               g_retryCount);
        if (g_retryTimer) {
            g_retryTimer.Stop();
            g_retryTimer = nullptr;
        }
        return;
    }

    if (!g_retryTimer) {
        g_retryTimer = wux::DispatcherTimer();
        g_retryTimer.Interval(std::chrono::milliseconds(100));
        {
        auto eventSource = g_retryTimer;
        auto eventToken = eventSource.Tick([](wf::IInspectable const&,
                             wf::IInspectable const&) {
        if (g_unloading) return;
            ApplyXamlButtonsWithRetry();
        });
        g_timerEventRevokers.push_back([weakSource = winrt::make_weak(eventSource), eventToken] {
            if (auto source = weakSource.get()) source.Tick(eventToken);
        });
    }
        g_retryTimer.Start();
        Wh_Log(L"ApplyXamlButtonsWithRetry: retry timer started.");
    }
}

static void RemoveXamlButtons() {
    ClearTrayCheckedStates();
    g_batteryFlyoutHotkeyAvailable=false;
    StopTrayReorder();
    CloseEmbeddedBatteryFlyout();
    RestoreChevronStyles();
    // Settings reapplication rebuilds XAML only. Its status subscriptions are
    // independent of the settings and must stay alive rather than making the
    // taskbar thread wait for an in-flight RPC snapshot.
    if (g_unloading) {
        try { DestroyTrayRefreshWindow(); }
        catch (...) { Wh_Log(L"DestroyTrayRefreshWindow error: 0x%08X", winrt::to_hresult()); }
    }
    try {
        RevokeEvents(g_timerEventRevokers);
        RevokeEvents(g_contextMenuEventRevokers);
        RevokeEvents(g_uiEventRevokers);
        g_underlaySourceRoot = {};
        g_underlaySource = {};
        g_underlayObservedText = {};
        RevokeEvents(g_nativeNetworkEventRevokers);
        g_nativeNetworkSourceDirty = true;
    }
    catch (...) { Wh_Log(L"Event revocation error: 0x%08X", winrt::to_hresult()); }
    try { if (g_activeTrayContextFlyout) g_activeTrayContextFlyout.Hide(); } catch (...) {}
    g_activeTrayContextFlyout = nullptr;
    for (auto& query : g_btQueries) {
        if (query) {
            try { query.Cancel(); } catch (...) {}
            query = nullptr;
        }
    }
    g_btConnectedNames.clear();
    g_btConnectedCount = 0;
    g_btQueryTick = 0;
    g_btQueryRequested = false;
    g_btQueryInvalidated = true;
    try {
        if (g_updateTimer) {
            g_updateTimer.Stop();
            g_updateTimer = nullptr;
        }
        g_updateTimerFast = false;
        if (g_retryTimer) {
            g_retryTimer.Stop();
            g_retryTimer = nullptr;
        }
        if (g_metricRefreshTimer) {
            g_metricRefreshTimer.Stop();
            g_metricRefreshTimer = nullptr;
        }
        g_retryCount = 0;
        g_metricRefreshPending = false;
        if (g_sizeRefreshTrayElement) {
            g_sizeRefreshTrayElement.SizeChanged(g_sizeRefreshTrayToken);
            g_sizeRefreshTrayElement = nullptr;
            g_sizeRefreshTrayToken = {};
        }
        if (g_sizeRefreshControlCenterButton) {
            g_sizeRefreshControlCenterButton.SizeChanged(
                g_sizeRefreshControlCenterToken);
            g_sizeRefreshControlCenterButton = nullptr;
            g_sizeRefreshControlCenterToken = {};
        }

        HWND taskbarWnd = g_taskbarWnd ? g_taskbarWnd : FindCurrentProcessTaskbarWnd();
        auto xamlRoot = taskbarWnd ? GetTaskbarXamlRoot(taskbarWnd) : nullptr;
        auto root = xamlRoot ? xamlRoot.Content().try_as<wux::FrameworkElement>()
                             : nullptr;
        auto trayFrame = root ? FindChildByName(root, L"SystemTrayFrameGrid")
                              : nullptr;
        if (auto trayGrid = trayFrame.try_as<wuc::Grid>()) {
            RemoveInjectedControls(trayGrid);
        } else if (root) {
            auto controlCenterButton = FindControlCenterButton(root);
            auto parentElement = controlCenterButton
                                     ? FindAncestorFrameworkElement(
                                           controlCenterButton)
                                     : nullptr;
            if (auto parentPanel = parentElement.try_as<wuc::Panel>()) {
                RemoveInjectedControls(parentPanel);
            }
        }

        RestoreOriginalGroupedButton();
        g_bluetoothButton = nullptr;
        g_networkButton = nullptr;
        g_soundButton = nullptr;
        g_bluetoothIcon = {};
        g_networkIcon = {};
        g_soundIcon = {};
        g_soundContent = nullptr;
        g_soundPercentageText = nullptr;
        g_originalGroupedButton = nullptr;
    } catch (...) {
        Wh_Log(L"RemoveXamlButtons error: 0x%08X", winrt::to_hresult());
    }
    // Release cached XAML references on this UI thread, not at DLL destruction.
    RestoreGridTrayMutation();
    g_underlayFallback = nullptr;
    g_bluetoothButton = g_networkButton = g_soundButton = g_batteryButton = nullptr;
    g_compactGroupedButton = g_trayControlCenterButton = g_originalGroupedButton = nullptr;
    g_bluetoothIcon = {}; g_networkIcon = {}; g_soundIcon = {};
    g_soundContent = nullptr;
    g_soundPercentageText = nullptr;
    g_batteryIcon = {}; g_compactGroupedIcon = {};
    for (auto& button : g_extraButtons) button = nullptr;
    for (auto& icon : g_extraIcons) icon = {};
    g_batteryLeafIcon = nullptr;
    g_batteryPercentageText = nullptr;
    g_batteryContent = nullptr;
    g_trayPanel = nullptr;
    // Preserve the font across settings/layout rebuilds, but release it on
    // actual mod unload while still on the taskbar's owning UI thread.
    if (g_unloading) g_nativeBatteryFont = nullptr;
    g_nativeGroupedButtonStyle = g_nativeNotifyIconStyle = nullptr;
    g_sizeRefreshTrayElement = g_sizeRefreshControlCenterButton = nullptr;
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID);
static UINT g_runFromWindowThreadRegisteredMsg = 0;

static void WINAPI ApplyXamlButtonsProc(PVOID) {
    try { ApplyXamlButtonsWithRetry(); }
    catch (...) { Wh_Log(L"ApplyXamlButtonsProc error: 0x%08X", winrt::to_hresult()); }
}

static void WINAPI RemoveXamlButtonsProc(PVOID) {
    try { RemoveXamlButtons(); }
    catch (...) { Wh_Log(L"RemoveXamlButtonsProc error: 0x%08X", winrt::to_hresult()); }
}

static void WINAPI ReloadSettingsAndReapplyProc(PVOID) {
    try {
        LoadSettings();

        if (HasTrayHotkeys()) StartTrayHotkeys(); else StopTrayHotkeys();
        RemoveXamlButtons();
        ApplyXamlButtonsWithRetry();
    }
    catch (...) { Wh_Log(L"ReloadSettingsAndReapplyProc error: 0x%08X", winrt::to_hresult()); }
}

static LRESULT CALLBACK RunFromWindowThreadHookProc(int code,
                                                    WPARAM wParam,
                                                    LPARAM lParam) {
    if (code == HC_ACTION) {
        const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp && cwp->message == g_runFromWindowThreadRegisteredMsg) {
            struct Param {
                RunFromWindowThreadProc_t proc;
                PVOID procParam;
            };

            auto* param = reinterpret_cast<Param*>(cwp->lParam);
            param->proc(param->procParam);
        }
    }

    return CallNextHookEx(nullptr, code, wParam, lParam);
}

static bool RunFromWindowThread(HWND hwnd,
                                RunFromWindowThreadProc_t proc,
                                PVOID procParam) {
    if (!hwnd) {
        return false;
    }

    if (!g_runFromWindowThreadRegisteredMsg) {
        g_runFromWindowThreadRegisteredMsg =
            RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_"
                                   WH_MOD_ID);
    }

    DWORD threadId = GetWindowThreadProcessId(hwnd, nullptr);
    if (!threadId) {
        return false;
    }

    if (threadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC,
                                   RunFromWindowThreadHookProc, nullptr,
                                   threadId);
    if (!hook) {
        Wh_Log(L"RunFromWindowThread: SetWindowsHookEx failed: %lu",
               GetLastError());
        return false;
    }

    struct Param {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    } param{proc, procParam};

    SendMessageW(hwnd, g_runFromWindowThreadRegisteredMsg, 0,
                 reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

static void ApplyFromTaskbarThread() {
    g_taskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!g_taskbarWnd) {
        Wh_Log(L"ApplyFromTaskbarThread: Shell_TrayWnd not found.");
        return;
    }

    if (DetectTaskbarKind(g_taskbarWnd) == TaskbarKind::Legacy) return;
    RunFromWindowThread(g_taskbarWnd, ApplyXamlButtonsProc, nullptr);
}

static void WINAPI TrayUI_StartTaskbar_Hook(void* self) {
    TrayUI_StartTaskbar_Original(self);
    ApplyFromTaskbarThread();
}

static bool HookTaskbarDllSymbols() {
    HMODULE taskbarModule =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbarModule) {
        Wh_Log(L"HookTaskbarDllSymbols: taskbar.dll not loaded.");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &Std_Ref_Decref_Original},
        {{LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"},
         &TrayUI_StartTaskbar_Original,
         TrayUI_StartTaskbar_Hook},
    };

    if (!WindhawkUtils::HookSymbols(taskbarModule, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookTaskbarDllSymbols: failed to resolve taskbar symbols.");
        return false;
    }

    Wh_Log(L"HookTaskbarDllSymbols: resolved taskbar XAML symbols.");
    return true;
}

static bool IsSliderWheelActive(wuc::Slider const& slider) {
    try{auto resources=slider.Resources();return resources.HasKey(winrt::box_value(L"SeparateTrayWheelUntil")) &&
        winrt::unbox_value<uint64_t>(resources.Lookup(winrt::box_value(L"SeparateTrayWheelUntil")))>GetTickCount64();}catch(...){return false;}
}
struct SliderWheelMotion : std::enable_shared_from_this<SliderWheelMotion> {
    winrt::weak_ref<wuc::Slider> slider;wux::DispatcherTimer timer{nullptr};winrt::event_token tick{};
    double target=0;ULONGLONG previous=0;bool running=false;
    void Mark(wuc::Slider const& control){control.Resources().Insert(winrt::box_value(L"SeparateTrayWheelUntil"),winrt::box_value<uint64_t>(GetTickCount64()+160));}
    void Stop(){running=false;if(timer)timer.Stop();}
    void Advance() {
        auto control=slider.get();if(!control || !control.IsLoaded() || !control.IsEnabled()){Stop();return;}
        auto now=GetTickCount64();double elapsed=std::min(50.,double(now-previous));previous=now;
        double next=target+(control.Value()-target)*std::exp(-elapsed/35.);
        if(std::abs(next-target)<.015){next=target;Stop();}
        Mark(control);control.Value(next);
    }
    void Wheel(wuxi::PointerRoutedEventArgs const& args) {
        auto control=slider.get();if(!control || args.Handled() || !control.IsEnabled())return;
        auto point=args.GetCurrentPoint(control);if(point.Properties().IsHorizontalMouseWheel())return;
        if(!running)target=control.Value();
        target=(std::clamp)(target+point.Properties().MouseWheelDelta()/120.*2.,control.Minimum(),control.Maximum());
        Mark(control);args.Handled(true);
        if(!running){running=true;previous=GetTickCount64();timer.Start();}
    }
    void Remove(){Stop();if(timer){timer.Tick(tick);timer=nullptr;}
        if(auto control=slider.get()){auto key=winrt::box_value(L"SeparateTrayWheelUntil");if(control.Resources().HasKey(key))control.Resources().Remove(key);}}
};
static std::function<void()> AttachSliderWheel(wux::FrameworkElement const& row,wuc::Slider const& slider) {
    auto motion=std::make_shared<SliderWheelMotion>();motion->slider=winrt::make_weak(slider);
    motion->timer=wux::DispatcherTimer();motion->timer.Interval(std::chrono::milliseconds(16));
    motion->tick=motion->timer.Tick([weak=std::weak_ptr(motion)](auto const&,auto const&){if(auto state=weak.lock())try{state->Advance();}catch(...){state->Stop();}});
    auto handler=winrt::box_value(wuxi::PointerEventHandler([motion](auto const&,auto const& args){try{motion->Wheel(args);}catch(...){motion->Stop();}}));
    auto press=winrt::box_value(wuxi::PointerEventHandler([motion](auto const&,auto const&){motion->Stop();}));
    row.AddHandler(wux::UIElement::PointerWheelChangedEvent(),handler,true);
    slider.AddHandler(wux::UIElement::PointerPressedEvent(),press,true);
    return [weak=winrt::make_weak(row),source=winrt::make_weak(slider),handler,press,motion]{
        if(auto element=weak.get())element.RemoveHandler(wux::UIElement::PointerWheelChangedEvent(),handler);
        if(auto control=source.get())control.RemoveHandler(wux::UIElement::PointerPressedEvent(),press);
        motion->Remove();};
}

namespace DisplayConfigBrightness {
// Windows' SDR-content-brightness slider spans 80..480 nits. DisplayConfig
// expresses this as thousandths of 80 nits, not as the panel's backlight level.
// https://learn.microsoft.com/windows/win32/api/wingdi/ns-wingdi-displayconfig_sdr_white_level
constexpr ULONG WhiteLevel(int percent) {
  return 1000 + 50 * std::clamp(percent, 0, 100);
}
constexpr int Percentage(ULONG white) {
  return white <= 1000 ? 0 : white >= 6000 ? 100 : int((white - 1000 + 25) / 50);
}
constexpr bool IsHdrMode(UINT32 activeColorMode) {
  // DISPLAYCONFIG_ADVANCED_COLOR_MODE_HDR. WCG/ACM (1) is not HDR.
  return activeColorMode == 2;
}
struct Target {
  LUID adapter{};
  UINT32 id = 0;
};
struct State {
  Target target;
  bool hdrActive = false;
  bool external = false;
  LONG error = ERROR_SUCCESS;
};
template <class T>
void Header(T &info, DISPLAYCONFIG_DEVICE_INFO_TYPE type, Target target) {
  info.header.type = type;
  info.header.size = sizeof(info);
  info.header.adapterId = target.adapter;
  info.header.id = target.id;
}
inline LONG ReadHdrActive(Target target, bool &hdrActive) {
  // The newer SDK declaration is hidden behind NTDDI_WIN11_GA in MinGW.
  // Keep the ABI local so the mod still builds with Windhawk's existing target.
  // https://github.com/microsoft/win32metadata/blob/main/generation/WinSDK/RecompiledIdlHeaders/um/wingdi.h
  struct ColorInfo2 {
    DISPLAYCONFIG_DEVICE_INFO_HEADER header;
    UINT32 flags;
    DISPLAYCONFIG_COLOR_ENCODING encoding;
    UINT32 bitsPerChannel;
    UINT32 activeColorMode;
  } info2{};
  static_assert(sizeof(ColorInfo2) == 36);
  Header(info2, static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(15), target);
  LONG error = DisplayConfigGetDeviceInfo(&info2.header);
  if (error == ERROR_SUCCESS) {
    hdrActive = IsHdrMode(info2.activeColorMode);
    return error;
  }
  if (error != ERROR_INVALID_PARAMETER && error != ERROR_NOT_SUPPORTED)
    return error;
  DISPLAYCONFIG_GET_ADVANCED_COLOR_INFO info{};
  Header(info, DISPLAYCONFIG_DEVICE_INFO_GET_ADVANCED_COLOR_INFO, target);
  error = DisplayConfigGetDeviceInfo(&info.header);
  if (error == ERROR_SUCCESS) {
    // The mod targets Windows 11 24H2+, where INFO_2 normally succeeds.
    // Legacy Advanced Color enabled can mean either HDR or SDR with ACM.
    // Fail closed rather than change the wrong control on an ambiguous driver.
    if (info.advancedColorEnabled)
      return ERROR_NOT_SUPPORTED;
    hdrActive = false;
  }
  return error;
}
inline State Probe(HMONITOR monitor) {
  State result;
  MONITORINFOEXW monitorInfo{};
  monitorInfo.cbSize = sizeof(monitorInfo);
  if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo)) {
    result.error = ERROR_INVALID_MONITOR_HANDLE;
    return result;
  }
  // Topology can change between the size query and the actual enumeration.
  for (int attempt = 0; attempt < 3; ++attempt) {
    UINT32 pathCount = 0, modeCount = 0;
    result.error = GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount, &modeCount);
    if (result.error != ERROR_SUCCESS)
      return result;
    std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathCount);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(modeCount);
    result.error = QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount, paths.data(),
                                     &modeCount, modes.data(), nullptr);
    if (result.error == ERROR_INSUFFICIENT_BUFFER)
      continue;
    if (result.error != ERROR_SUCCESS)
      return result;
    unsigned matches = 0;
    LONG colorError = ERROR_SUCCESS;
    for (UINT32 i = 0; i < pathCount; ++i) {
      auto const &path = paths[i];
      DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
      Header(source, DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME,
             {path.sourceInfo.adapterId, path.sourceInfo.id});
      if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS ||
          _wcsicmp(source.viewGdiDeviceName, monitorInfo.szDevice) != 0)
        continue;
      ++matches;
      Target target{path.targetInfo.adapterId, path.targetInfo.id};
      const auto technology=path.targetInfo.outputTechnology;
      result.target=target;
      result.external=technology!=DISPLAYCONFIG_OUTPUT_TECHNOLOGY_INTERNAL &&
          technology!=DISPLAYCONFIG_OUTPUT_TECHNOLOGY_LVDS &&
          technology!=DISPLAYCONFIG_OUTPUT_TECHNOLOGY_DISPLAYPORT_EMBEDDED &&
          technology!=DISPLAYCONFIG_OUTPUT_TECHNOLOGY_UDI_EMBEDDED;
      bool hdrActive = false;
      LONG error = ReadHdrActive(target, hdrActive);
      if (error != ERROR_SUCCESS)
        colorError = error;
      if (hdrActive) {
        result.hdrActive = true;
        result.target = target;
      }
    }
    // A cloned GDI source may identify several physical targets. A single
    // slider must not silently change a different target or all cloned panels.
    result.error = !matches ? ERROR_NOT_FOUND
                   : matches != 1 ? ERROR_NOT_SUPPORTED
                                                    : colorError;
    return result;
  }
  return result;
}
inline LONG Read(Target target, int &percent) {
  DISPLAYCONFIG_SDR_WHITE_LEVEL info{};
  Header(info, DISPLAYCONFIG_DEVICE_INFO_GET_SDR_WHITE_LEVEL, target);
  LONG error = DisplayConfigGetDeviceInfo(&info.header);
  if (error == ERROR_SUCCESS) {
    if (!info.SDRWhiteLevel)
      return ERROR_INVALID_DATA;
    percent = Percentage(info.SDRWhiteLevel);
  }
  return error;
}
inline LONG Write(Target target, int percent) {
  // There is no documented setter for the system SDR white level. Windows'
  // private DisplayConfig request -18 is also used by HDRTray/Luma:
  // https://github.com/res2k/HDRTray/blob/main/common/HDR.cpp
  // https://github.com/Filoppi/Luma-Framework/blob/main/Source/Core/utils/display.inl
  // Always return its real status; a working getter does not prove this private
  // request is supported on a particular Windows build/driver.
  struct SetWhite {
    DISPLAYCONFIG_DEVICE_INFO_HEADER header;
    ULONG whiteLevel;
    BYTE finalValue;
  } info{};
  static_assert(sizeof(SetWhite) == 28);
  Header(info, static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(-18), target);
  info.whiteLevel = WhiteLevel(percent);
  info.finalValue = TRUE;
  return DisplayConfigSetDeviceInfo(&info.header);
}
} // namespace DisplayConfigBrightness

// Separate Tray Icons by HeyOkay (GPL-3.0-only). No DDC/CI or HDR peak writes.
namespace SoundOutputMasterVolume {
static bool Enabled();
static void RecoverMixer(wux::FrameworkElement const& view) noexcept;
}

namespace DisplayBrightness {
// Hardware backlight fallback for SDR desktop monitors. The handles are scoped
// to each operation so display hotplug never leaves stale physical handles.
struct PhysicalMonitor {HANDLE handle;WCHAR description[128];};
static LONG DdcLevel(HMONITOR monitor,int& percent,bool write) {
    HMODULE module=LoadLibraryExW(L"dxva2.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(!module)return GetLastError();
    struct Library {HMODULE module;~Library(){FreeLibrary(module);}} library{module};
    using Count=BOOL(WINAPI*)(HMONITOR,DWORD*);using Get=BOOL(WINAPI*)(HMONITOR,DWORD,PhysicalMonitor*);
    using Destroy=BOOL(WINAPI*)(DWORD,PhysicalMonitor*);using Read=BOOL(WINAPI*)(HANDLE,DWORD*,DWORD*,DWORD*);
    using Write=BOOL(WINAPI*)(HANDLE,DWORD);
    auto count=reinterpret_cast<Count>(GetProcAddress(module,"GetNumberOfPhysicalMonitorsFromHMONITOR"));
    auto get=reinterpret_cast<Get>(GetProcAddress(module,"GetPhysicalMonitorsFromHMONITOR"));
    auto destroy=reinterpret_cast<Destroy>(GetProcAddress(module,"DestroyPhysicalMonitors"));
    auto read=reinterpret_cast<Read>(GetProcAddress(module,"GetMonitorBrightness"));
    auto set=reinterpret_cast<Write>(GetProcAddress(module,"SetMonitorBrightness"));
    if(!count || !get || !destroy || !read || !set)return ERROR_NOT_SUPPORTED;
    DWORD size=0;if(!count(monitor,&size))return GetLastError();if(size!=1)return ERROR_NOT_SUPPORTED;
    PhysicalMonitor physical{};if(!get(monitor,1,&physical))return GetLastError();
    struct Handle {Destroy destroy;PhysicalMonitor* monitor;~Handle(){destroy(1,monitor);}} handle{destroy,&physical};
    DWORD low=0,current=0,high=0;if(!read(physical.handle,&low,&current,&high))return GetLastError();
    if(high<=low || current<low || current>high)return ERROR_INVALID_DATA;
    if(write){DWORD next=low+static_cast<DWORD>(std::lround((std::clamp)(percent,0,100)*(high-low)/100.));
        if(!set(physical.handle,next))return GetLastError();}
    else percent=static_cast<int>(std::lround((current-low)*100./(high-low)));
    return ERROR_SUCCESS;
}
static std::atomic<bool> enabled{true},stopping{false};
static bool ObserveControls() {
    return enabled || SoundOutputMasterVolume::Enabled();
}
struct Snapshot {HMONITOR monitor=nullptr;DisplayConfigBrightness::Target target{};int percent=0;LONG error=0;
    bool available=false,hdr=false;ULONGLONG revision=0;};
struct Command {HMONITOR monitor;DisplayConfigBrightness::Target target;int percent;bool hdr;};
// Wheel input comes from Explorer, not from the shell-host slider. Keep
// relative requests separate from absolute slider writes and resolve the
// current display level on the worker, so repeated notches never use stale UI.
struct WheelCommand {HMONITOR monitor;std::wstring device;int steps;};
static constexpr int kBrightnessWheelStep = 5;
static int WheelAdjustedPercent(int current, int steps) noexcept {
    return static_cast<int>((std::clamp)(static_cast<long long>(current) +
        static_cast<long long>(steps) * kBrightnessWheelStep, 0LL, 100LL));
}
static std::mutex workerMutex,lifecycleMutex;
static HANDLE worker=nullptr,stopEvent=nullptr,wakeEvent=nullptr;
static Snapshot latest;
static HMONITOR pendingRead=nullptr;
static std::optional<Command> pendingWrite;
static std::deque<WheelCommand> pendingWheel;
static bool SameTarget(DisplayConfigBrightness::Target a,DisplayConfigBrightness::Target b) {
    return a.id==b.id && a.adapter.HighPart==b.adapter.HighPart && a.adapter.LowPart==b.adapter.LowPart;
}
static Snapshot Latest(){std::lock_guard lock(workerMutex);return latest;}

// DisplayConfig target paths are monitor device-interface paths. WMI uses
// the same PnP instance identifier with an optional numeric instance suffix.
// Match the actual internal panel rather than writing to every active panel.
static std::wstring MonitorInstanceId(PCWSTR path) {
    std::wstring id(path);
    if (!id.starts_with(LR"(\\?\)") && !id.starts_with(LR"(\\.\)")) return {};
    id.erase(0, 4);
    const auto first=id.find(L'#'), second=first==std::wstring::npos ? first : id.find(L'#',first+1);
    const auto third=second==std::wstring::npos ? second : id.find(L'#',second+1);
    if (first==std::wstring::npos || second==std::wstring::npos || third==std::wstring::npos) return {};
    id.resize(third);
    std::replace(id.begin(),id.end(),L'#',L'\\');
    return id;
}
static bool MatchesMonitorInstance(std::wstring const& id, PCWSTR instance) {
    if (id.empty() || !instance || _wcsnicmp(instance,id.c_str(),id.size())!=0) return false;
    const auto* suffix=instance+id.size();
    if (!*suffix) return true;
    if (*suffix++!=L'_' || !*suffix) return false;
    for (;*suffix;++suffix) if (*suffix<L'0' || *suffix>L'9') return false;
    return true;
}
static std::wstring TargetInstanceId(DisplayConfigBrightness::Target target) {
    DISPLAYCONFIG_TARGET_DEVICE_NAME info{};
    DisplayConfigBrightness::Header(info,DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME,target);
    if (DisplayConfigGetDeviceInfo(&info.header)!=ERROR_SUCCESS) return {};
    return MonitorInstanceId(info.monitorDevicePath);
}
struct WheelBstr {
    BSTR value;
    explicit WheelBstr(PCWSTR text):value(SysAllocString(text)) {
        if (!value) throw winrt::hresult_error(E_OUTOFMEMORY);
    }
    ~WheelBstr(){SysFreeString(value);}
    WheelBstr(WheelBstr const&)=delete;
    operator BSTR() const {return value;}
};
struct WheelVariant {
    VARIANT value{};
    ~WheelVariant(){VariantClear(&value);}
    WheelVariant()=default;
    WheelVariant(WheelVariant const&)=delete;
};
static winrt::com_ptr<IWbemClassObject> FindPanelRow(IWbemServices* services,PCWSTR query,
    std::wstring const& id, PCWSTR exactInstance=nullptr) {
    WheelBstr language(L"WQL"), text(query);
    winrt::com_ptr<IEnumWbemClassObject> rows;
    winrt::check_hresult(services->ExecQuery(language,text,
        WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,nullptr,rows.put()));
    winrt::com_ptr<IWbemClassObject> match;
    for (unsigned i=0;i<64 && !stopping && !g_unloading;++i) {
        winrt::com_ptr<IWbemClassObject> row;ULONG count=0;
        const HRESULT hr=rows->Next(1000,1,row.put(),&count);
        if (FAILED(hr)) winrt::check_hresult(hr);
        if (!count) return hr==WBEM_S_FALSE ? match : winrt::com_ptr<IWbemClassObject>{};
        WheelVariant active,instance;
        if (FAILED(row->Get(L"Active",0,&active.value,nullptr,nullptr)) ||
            active.value.vt!=VT_BOOL || active.value.boolVal!=VARIANT_TRUE ||
            FAILED(row->Get(L"InstanceName",0,&instance.value,nullptr,nullptr)) ||
            instance.value.vt!=VT_BSTR || !instance.value.bstrVal) continue;
        if (!MatchesMonitorInstance(id,instance.value.bstrVal) ||
            (exactInstance && _wcsicmp(exactInstance,instance.value.bstrVal)!=0)) continue;
        if (match) return {}; // Ambiguous monitor; never adjust both.
        match=std::move(row);
    }
    return {};
}
static bool StillOnDisplay(WheelCommand const& command,DisplayConfigBrightness::State const& initial) {
    if (stopping || g_unloading) return false;
    MONITORINFOEXW info{};info.cbSize=sizeof(info);
    if (!GetMonitorInfoW(command.monitor,&info) || _wcsicmp(info.szDevice,command.device.c_str())!=0) return false;
    const auto now=DisplayConfigBrightness::Probe(command.monitor);
    return now.error==ERROR_SUCCESS && now.external==initial.external &&
        now.hdrActive==initial.hdrActive && SameTarget(now.target,initial.target);
}
static LONG AdjustInternalPanel(WheelCommand const& command,DisplayConfigBrightness::State const& probe) {
    const auto id=TargetInstanceId(probe.target);
    if (id.empty()) return ERROR_NOT_SUPPORTED;
    const auto init=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
    if (FAILED(init)) return init;
    struct Apartment {~Apartment(){CoUninitialize();}} apartment;
    try {
        winrt::com_ptr<IWbemLocator> locator;
        winrt::check_hresult(CoCreateInstance(CLSID_WbemLocator,nullptr,CLSCTX_INPROC_SERVER,
            IID_IWbemLocator,locator.put_void()));
        winrt::com_ptr<IWbemServices> services;
        WheelBstr ns(L"ROOT\\WMI");
        winrt::check_hresult(locator->ConnectServer(ns,nullptr,nullptr,nullptr,
            WBEM_FLAG_CONNECT_USE_MAX_WAIT,nullptr,nullptr,services.put()));
        winrt::check_hresult(CoSetProxyBlanket(services.get(),RPC_C_AUTHN_WINNT,RPC_C_AUTHZ_NONE,
            nullptr,RPC_C_AUTHN_LEVEL_CALL,RPC_C_IMP_LEVEL_IMPERSONATE,nullptr,EOAC_NONE));
        auto row=FindPanelRow(services.get(),L"SELECT * FROM WmiMonitorBrightness",id);
        if (!row) return ERROR_NOT_SUPPORTED;
        WheelVariant instance,current,converted;
        winrt::check_hresult(row->Get(L"InstanceName",0,&instance.value,nullptr,nullptr));
        winrt::check_hresult(row->Get(L"CurrentBrightness",0,&current.value,nullptr,nullptr));
        winrt::check_hresult(VariantChangeType(&converted.value,&current.value,0,VT_UI4));
        if (instance.value.vt!=VT_BSTR || !instance.value.bstrVal || converted.value.ulVal>100)
            return ERROR_INVALID_DATA;
        const int percent=WheelAdjustedPercent(static_cast<int>(converted.value.ulVal),command.steps);
        if (percent==static_cast<int>(converted.value.ulVal)) return ERROR_SUCCESS;
        auto methods=FindPanelRow(services.get(),L"SELECT * FROM WmiMonitorBrightnessMethods",
            id,instance.value.bstrVal);
        if (!methods) return ERROR_NOT_SUPPORTED;
        WheelVariant path;
        winrt::check_hresult(methods->Get(L"__RELPATH",0,&path.value,nullptr,nullptr));
        if (path.value.vt!=VT_BSTR || !path.value.bstrVal) return ERROR_INVALID_DATA;
        WheelBstr className(L"WmiMonitorBrightnessMethods"), methodName(L"WmiSetBrightness");
        winrt::com_ptr<IWbemClassObject> klass,signature,inputs;
        winrt::check_hresult(services->GetObject(className,0,nullptr,klass.put(),nullptr));
        winrt::check_hresult(klass->GetMethod(methodName,0,signature.put(),nullptr));
        if (!signature) return ERROR_NOT_SUPPORTED;
        winrt::check_hresult(signature->SpawnInstance(0,inputs.put()));
        WheelVariant brightness,timeout;
        brightness.value.vt=VT_UI1;brightness.value.bVal=static_cast<BYTE>(percent);
        timeout.value.vt=VT_I4;timeout.value.lVal=0;
        winrt::check_hresult(inputs->Put(L"Brightness",0,&brightness.value,0));
        winrt::check_hresult(inputs->Put(L"Timeout",0,&timeout.value,0));
        // Revalidate after WMI queries: monitor paths and color modes can change
        // while the input is queued. A laptop panel always uses its backlight.
        if (!StillOnDisplay(command,probe) || _wcsicmp(TargetInstanceId(probe.target).c_str(),id.c_str())!=0)
            return ERROR_INVALID_STATE;
        winrt::com_ptr<IWbemCallResult> call;
        winrt::check_hresult(services->ExecMethod(path.value.bstrVal,methodName,
            WBEM_FLAG_RETURN_IMMEDIATELY,nullptr,inputs.get(),nullptr,call.put()));
        if (!call) return ERROR_INVALID_DATA;
        winrt::com_ptr<IWbemClassObject> output;
        const HRESULT result=call->GetResultObject(5000,output.put());
        if (result==WBEM_S_TIMEDOUT) return ERROR_TIMEOUT;
        winrt::check_hresult(result);
        if (!output) return ERROR_INVALID_DATA;
        WheelVariant returned,status;
        winrt::check_hresult(output->Get(L"ReturnValue",0,&returned.value,nullptr,nullptr));
        winrt::check_hresult(VariantChangeType(&status.value,&returned.value,0,VT_UI4));
        return static_cast<LONG>(status.value.ulVal);
    } catch (...) {return static_cast<LONG>(winrt::to_hresult());}
}
static LONG AdjustDisplayWheel(WheelCommand const& command) {
    MONITORINFOEXW info{};info.cbSize=sizeof(info);
    if (!GetMonitorInfoW(command.monitor,&info) || _wcsicmp(info.szDevice,command.device.c_str())!=0)
        return ERROR_INVALID_MONITOR_HANDLE;
    const auto probe=DisplayConfigBrightness::Probe(command.monitor);
    if (probe.error!=ERROR_SUCCESS) return probe.error;
    if (!probe.external) return AdjustInternalPanel(command,probe);
    int current=0;
    LONG error=probe.hdrActive ? DisplayConfigBrightness::Read(probe.target,current) : DdcLevel(command.monitor,current,false);
    if (error!=ERROR_SUCCESS) return error;
    int next=WheelAdjustedPercent(current,command.steps);
    if (next==current) return ERROR_SUCCESS;
    if (!StillOnDisplay(command,probe)) return ERROR_INVALID_STATE;
    return probe.hdrActive ? DisplayConfigBrightness::Write(probe.target,next) : DdcLevel(command.monitor,next,true);
}
static DWORD WINAPI Worker(void*) {
    HANDLE events[]{stopEvent,wakeEvent};
    while(WaitForMultipleObjects(2,events,FALSE,INFINITE)==WAIT_OBJECT_0+1) {
        for(;;) {
            if(stopping || WaitForSingleObject(stopEvent,0)==WAIT_OBJECT_0)return 0;
            HMONITOR monitor=nullptr;std::optional<Command> write;std::optional<WheelCommand> wheel;
            {std::lock_guard lock(workerMutex);
                if (!pendingWheel.empty()) {
                    wheel=std::move(pendingWheel.front());pendingWheel.pop_front();
                } else {
                    write=std::exchange(pendingWrite,std::nullopt);
                    monitor=write ? write->monitor : std::exchange(pendingRead,nullptr);
                }
            }
            if (wheel) {
                try {
                    const LONG error=AdjustDisplayWheel(*wheel);
                    if (error!=ERROR_SUCCESS) Wh_Log(L"Brightness wheel adjustment unavailable: 0x%08lX",error);
                } catch (...) {Wh_Log(L"Brightness wheel adjustment failed: 0x%08X",winrt::to_hresult());}
                WaitForSingleObject(stopEvent,50);
                continue;
            }
            if(!monitor)break;
            auto probe=DisplayConfigBrightness::Probe(monitor);
            Snapshot result;result.monitor=monitor;result.target=probe.target;
            result.error=probe.error;result.hdr=probe.hdrActive;result.available=probe.external && probe.error==ERROR_SUCCESS;
            if(write) {
                if(probe.error || !probe.external || (!SameTarget(probe.target,write->target) || probe.hdrActive!=write->hdr))result.error=ERROR_INVALID_STATE;
                else if(!stopping)result.error=probe.hdrActive ? DisplayConfigBrightness::Write(probe.target,write->percent) : DdcLevel(monitor,write->percent,true);
            }
            if(result.available && result.error==ERROR_SUCCESS)result.error=probe.hdrActive ? DisplayConfigBrightness::Read(probe.target,result.percent) : DdcLevel(monitor,result.percent,false);
            if(result.error!=ERROR_SUCCESS)result.available=false;
            {std::lock_guard lock(workerMutex);result.revision=latest.revision+1;latest=result;}
            if(write)WaitForSingleObject(stopEvent,50);
            if(write && result.error)Wh_Log(L"Display brightness write failed: %ld",result.error);
        }
    }
    return 0;
}
static bool StartWorker() {
    std::lock_guard lock(lifecycleMutex);if(stopping)return false;if(worker)return true;
    stopEvent=CreateEventW(nullptr,TRUE,FALSE,nullptr);wakeEvent=CreateEventW(nullptr,FALSE,FALSE,nullptr);
    if(stopEvent && wakeEvent)worker=CreateThread(nullptr,0,Worker,nullptr,0,nullptr);
    if(worker)return true;
    if(stopEvent)CloseHandle(stopEvent);if(wakeEvent)CloseHandle(wakeEvent);stopEvent=wakeEvent=nullptr;return false;
}
static void Read(HMONITOR monitor) {
    if(!monitor || !StartWorker())return;
    std::lock_guard life(lifecycleMutex);if(stopping || !wakeEvent)return;
    {std::lock_guard lock(workerMutex);pendingRead=monitor;}SetEvent(wakeEvent);
}
static void Write(Snapshot const& state,int percent) {
    if(!state.available || stopping || !StartWorker())return;
    std::lock_guard life(lifecycleMutex);if(stopping || !wakeEvent)return;
    {std::lock_guard lock(workerMutex);pendingWrite=Command{state.monitor,state.target,(std::clamp)(percent,0,100),state.hdr};}
    SetEvent(wakeEvent);
}
static void QueueWheel(HMONITOR monitor,int steps) {
    if (!monitor || !steps || g_unloading || stopping) return;
    MONITORINFOEXW info{};info.cbSize=sizeof(info);
    if (!GetMonitorInfoW(monitor,&info) || !StartWorker()) return;
    std::lock_guard life(lifecycleMutex);
    if (stopping || g_unloading || !wakeEvent) return;
    {
        std::lock_guard lock(workerMutex);
        // Preserve direction changes at range boundaries and requests for
        // distinct displays. Bound the queue during unusually long DDC calls.
        if (!pendingWheel.empty() && pendingWheel.back().monitor==monitor &&
            pendingWheel.back().device==info.szDevice &&
            (pendingWheel.back().steps>0)==(steps>0)) {
            pendingWheel.back().steps=static_cast<int>((std::clamp)(
                static_cast<long long>(pendingWheel.back().steps)+steps,-20LL,20LL));
        } else if (pendingWheel.size()<64) {
            pendingWheel.push_back({monitor,info.szDevice,(std::clamp)(steps,-20,20)});
        }
    }
    SetEvent(wakeEvent);
}
static void StopWorker() {
    HANDLE thread=nullptr;
    {std::lock_guard lock(lifecycleMutex);stopping=true;thread=worker;if(stopEvent)SetEvent(stopEvent);}
    if(thread)WaitForSingleObject(thread,INFINITE);
    std::lock_guard life(lifecycleMutex);if(worker)CloseHandle(worker);if(stopEvent)CloseHandle(stopEvent);if(wakeEvent)CloseHandle(wakeEvent);
    worker=stopEvent=wakeEvent=nullptr;
    std::lock_guard lock(workerMutex);pendingWrite.reset();pendingRead=nullptr;pendingWheel.clear();latest={};
}
static wux::FrameworkElement Named(wux::DependencyObject const& root,PCWSTR name,int depth=0) {
    if(!root || depth>48)return nullptr;
    if(auto item=root.try_as<wux::FrameworkElement>();item && item.Name()==name)return item;
    for(int i=0,n=wuxm::VisualTreeHelper::GetChildrenCount(root);i<n;++i)
        if(auto item=Named(wuxm::VisualTreeHelper::GetChild(root,i),name,depth+1))return item;
    return nullptr;
}
static wuc::Slider FirstSlider(wux::DependencyObject const& root,int depth=0) {
    if(!root || depth>32)return nullptr;
    if(auto slider=root.try_as<wuc::Slider>())return slider;
    for(int i=0,n=wuxm::VisualTreeHelper::GetChildrenCount(root);i<n;++i)
        if(auto slider=FirstSlider(wuxm::VisualTreeHelper::GetChild(root,i),depth+1))return slider;
    return nullptr;
}
static HWND HostWindow() {
    HWND host=nullptr;
    EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM data)->BOOL {
        wchar_t name[96]{};GetClassNameW(window,name,ARRAYSIZE(name));
        if(_wcsicmp(name,L"ControlCenterWindow")==0){*reinterpret_cast<HWND*>(data)=window;return FALSE;}
        if(_wcsicmp(name,L"Windows.UI.Core.CoreWindow")==0 && IsWindowVisible(window))*reinterpret_cast<HWND*>(data)=window;
        return TRUE;
    },reinterpret_cast<LPARAM>(&host));return host;
}
struct Property {
    wux::FrameworkElement owner{nullptr};wux::DependencyProperty property{nullptr};
    wf::IInspectable local{nullptr};wux::Data::BindingBase binding{nullptr};
    Property(wux::FrameworkElement const& element,wux::DependencyProperty const& key):owner(element),property(key) {
        local=owner.ReadLocalValue(key);if(auto expression=owner.GetBindingExpression(key))binding=expression.ParentBinding();
    }
    void Restore() {
        if (binding) {
            owner.SetBinding(property, binding);
        } else if (local == wux::DependencyProperty::UnsetValue()) {
            owner.ClearValue(property);
        } else {
            owner.SetValue(property, local);
        }
    }
};
// Use the installed Control Center types and its own composition asset. The
// native AsyncSlider owns wheel/drag/keyboard timing; no copied Windows assets.
namespace mux=winrt::Microsoft::UI::Xaml::Controls;
static wf::IActivationFactory NativeFactory(HMODULE module,PCWSTR name) {
    using Get=HRESULT(WINAPI*)(void*,void**);
    auto get=reinterpret_cast<Get>(GetProcAddress(module,"DllGetActivationFactory"));
    if(!get)throw winrt::hresult_error(E_NOINTERFACE);
    wf::IActivationFactory factory{nullptr};winrt::hstring type(name);
    winrt::check_hresult(get(winrt::get_abi(type),winrt::put_abi(factory)));return factory;
}
struct View : std::enable_shared_from_this<View> {
    winrt::weak_ref<wux::FrameworkElement> root;
    winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};DWORD thread=0;
    wuc::Grid wrapper{nullptr},row{nullptr};wuc::Slider slider{nullptr};
    wux::FrameworkElement group{nullptr};std::vector<Property> saved;
    winrt::weak_ref<wuc::Panel> originalParent;uint32_t originalIndex=0;
    std::optional<Property> hiddenNative;
    wux::DispatcherTimer timer{nullptr};std::vector<std::function<void()>> revokers,rowRevokers;
    wuxmk::IXamlMember asyncValue{nullptr};mux::AnimatedIcon brightnessPlayer{nullptr};
    mux::IAnimatedIconStatics iconStates{nullptr};
    wuc::Button iconButton{nullptr};
    Snapshot current;HMONITOR monitor=nullptr;ULONGLONG lastRead=0,lastUser=0,seen=0;bool updating=false,removed=false;
    ULONGLONG fastUntil=0,lastMixerCheck=0;
    bool presented=false;
    bool NativeAvailable(wux::FrameworkElement const& view) {
        auto content=Named(view,L"BrightnessPlayer");wux::FrameworkElement nativeRow{nullptr};
        for(auto parent=content;parent;parent=wuxm::VisualTreeHelper::GetParent(parent).try_as<wux::FrameworkElement>())
            if(parent.try_as<wuc::GridViewItem>()){nativeRow=parent;break;}
        if(!nativeRow)return false;
        auto native=FirstSlider(nativeRow);
        if(!native || !native.IsEnabled() || native.Maximum()<=native.Minimum() || native.Visibility()!=wux::Visibility::Visible)return false;
        for(auto p=native.as<wux::FrameworkElement>();p;p=wuxm::VisualTreeHelper::GetParent(p).try_as<wux::FrameworkElement>()) {
            if(p.Visibility()!=wux::Visibility::Visible && (!hiddenNative || hiddenNative->owner!=p))return false;
            if(auto control=p.try_as<wuc::Control>();control && !control.IsEnabled())return false;
            if(p==nativeRow)return true;
        }
        return false;
    }
    void RestoreHidden(){if(hiddenNative){try{hiddenNative->Restore();}catch(...){}hiddenNative.reset();}}
    bool Install(wux::FrameworkElement const& view) {
        if(wrapper)return true;
        group=Named(view,L"SlidersGroup");if(!group)return false;
        auto parent=wuxm::VisualTreeHelper::GetParent(group).try_as<wuc::Panel>();if(!parent){group=nullptr;return false;}
        uint32_t index=0;if(!parent.Children().IndexOf(group,index)){group=nullptr;return false;}
        originalParent=winrt::make_weak(parent);originalIndex=index;
        bool complete=false;
        struct Rollback {View& view;bool& complete;~Rollback(){if(!complete)try{view.RemoveRow();}catch(...){}}} rollback{*this,complete};
        wrapper=wuc::Grid();wrapper.Name(L"SeparateTrayHdrBrightnessContainer");
        for(int i=0;i<2;++i){wuc::RowDefinition def;def.Height({0,wux::GridUnitType::Auto});wrapper.RowDefinitions().Append(def);}
        row=wuxmk::XamlReader::Load(LR"BRIGHTNESS(
<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" Name="SeparateTrayHdrBrightnessRow" Height="44" Margin="12,16,14,-8" Visibility="Collapsed">
  <Grid.ColumnDefinitions><ColumnDefinition Width="40"/><ColumnDefinition/></Grid.ColumnDefinitions>
  <Button Name="SeparateTrayBrightnessIcon" Width="40" Height="40" Padding="0" BorderThickness="0" Background="Transparent" IsTabStop="False" AutomationProperties.AccessibilityView="Raw" VerticalAlignment="Center" HorizontalAlignment="Center">
    <Button.Style>
      <Style TargetType="Button">
        <Setter Property="Template">
          <Setter.Value>
            <ControlTemplate TargetType="Button">
              <ContentPresenter Content="{TemplateBinding Content}" Foreground="{TemplateBinding Foreground}" HorizontalContentAlignment="Center" VerticalContentAlignment="Center"/>
            </ControlTemplate>
          </Setter.Value>
        </Setter>
      </Style>
    </Button.Style>
    <FontIcon FontFamily="Segoe Fluent Icons" FontSize="20" Glyph="&#xE706;"/>
  </Button>
  <Slider Name="SeparateTrayHdrSdrBrightnessSlider" Grid.Column="1" Height="40" Margin="4,0,44,0" Padding="0" Minimum="0" Maximum="100" StepFrequency="1" SmallChange="1" LargeChange="10" VerticalAlignment="Center" IsThumbToolTipEnabled="True"/>
</Grid>)BRIGHTNESS").as<wuc::Grid>();
        slider=row.FindName(L"SeparateTrayHdrSdrBrightnessSlider").as<wuc::Slider>();
        iconButton=row.FindName(L"SeparateTrayBrightnessIcon").as<wuc::Button>();
        TryNativeSlider();
        const auto label=LocalizedText(L"Brightness");
        wuxa::AutomationProperties::SetName(slider,label);
        wuxa::AutomationProperties::SetAutomationId(slider,L"SeparateTrayHdrSdrBrightnessSlider");
        wuc::ToolTipService::SetToolTip(row,winrt::box_value(label));
        for(auto key:{wuc::Grid::RowProperty(),wuc::Grid::ColumnProperty(),wuc::Grid::RowSpanProperty(),wuc::Grid::ColumnSpanProperty(),
                     wux::FrameworkElement::MarginProperty()}) {
            saved.emplace_back(group,key);wrapper.SetValue(key,group.GetValue(key));
        }
        parent.Children().RemoveAt(index);wuc::Grid::SetRow(row,0);wuc::Grid::SetRow(group,1);wuc::Grid::SetColumn(group,0);
        wuc::Grid::SetRowSpan(group,1);wuc::Grid::SetColumnSpan(group,1);group.Margin({0});
        wrapper.Children().Append(row);wrapper.Children().Append(group);parent.Children().InsertAt(index,wrapper);
        auto weak=weak_from_this();auto token=slider.ValueChanged([weak](auto const&,auto const&) {
            if(auto self=weak.lock())try {
                self->RefreshBrightnessVisual();
                if(self->updating || self->removed || stopping || !self->current.available)return;
                int percent=static_cast<int>(std::lround(self->slider.Value()));self->lastUser=GetTickCount64();
                Write(self->current,percent);
            }catch(...){Wh_Log(L"Display brightness input failed: %08X",winrt::to_hresult());}
        });
        rowRevokers.push_back([source=winrt::make_weak(slider),token]{if(auto s=source.get())s.ValueChanged(token);});
        if(!asyncValue)rowRevokers.push_back(AttachSliderWheel(row,slider));
        complete=true;
        return true;
    }
    // Control Center may scope these to the page or the application.
    wf::IInspectable Resource(PCWSTR name) const {
        try {
            auto key=winrt::box_value(name);
            for(auto p=group;p;p=wuxm::VisualTreeHelper::GetParent(p).try_as<wux::FrameworkElement>())
                if(auto value=p.Resources().TryLookup(key))return value;
            if(auto app=wux::Application::Current())return app.Resources().TryLookup(key);
        }catch(...){}
        return nullptr;
    }
    void TryNativeSlider() {
        auto module=GetModuleHandleW(L"ControlCenter.dll");if(!module)return;
        try {
            auto provider=NativeFactory(module,L"ControlCenter.XamlMetaDataProvider").ActivateInstance<wuxmk::IXamlMetadataProvider>();
            auto type=provider.GetXamlType(L"ControlCenter.AsyncSlider");
            auto control=type.ActivateInstance().as<wuc::Slider>();auto member=type.GetMember(L"AsyncValue");
            if(!member)throw winrt::hresult_error(E_NOINTERFACE);
            control.Name(slider.Name());control.Minimum(0);control.Maximum(100);control.StepFrequency(1);
            control.SmallChange(1);control.LargeChange(10);control.VerticalAlignment(slider.VerticalAlignment());
            control.Height(slider.Height());control.Margin(slider.Margin());control.Padding({0});
            control.IsThumbToolTipEnabled(true);wuc::Grid::SetColumn(control,1);
            uint32_t index;if(!row.Children().IndexOf(slider,index))return;
            row.Children().RemoveAt(index);row.Children().InsertAt(index,control);slider=control;asyncValue=member;
            Wh_Log(L"Brightness uses Windows ControlCenter.AsyncSlider");
        }catch(...){Wh_Log(L"Native brightness slider unavailable: %08X",winrt::to_hresult());}
        try {
            wchar_t windows[MAX_PATH]{};GetWindowsDirectoryW(windows,ARRAYSIZE(windows));
            const auto path=std::wstring(windows)+L"\\SystemApps\\Microsoft.UI.Xaml.CBS_8wekyb3d8bbwe\\Microsoft.UI.Xaml.dll";
            auto winui=GetModuleHandleW(path.c_str());if(!winui)throw winrt::hresult_error(E_NOINTERFACE);
            wf::IInspectable inner{nullptr};
            auto source=NativeFactory(module,L"ControlCenter.QA_Brightness").ActivateInstance<mux::IAnimatedVisualSource2>();
            if(!source.Markers().HasKey(L"Brightness_at_0") || !source.Markers().HasKey(L"Brightness_at_100"))throw winrt::hresult_error(E_NOTIMPL);
            auto factory=NativeFactory(winui,L"Microsoft.UI.Xaml.Controls.AnimatedIcon");
            auto player=factory.as<mux::IAnimatedIconFactory>().CreateInstance(nullptr,inner);
            auto states=factory.as<mux::IAnimatedIconStatics>();
            player.MirroredWhenRightToLeft(false);
            player.HorizontalAlignment(wux::HorizontalAlignment::Center);
            player.VerticalAlignment(wux::VerticalAlignment::Center);
            // An unresolved BrightnessIconSize binding leaves the icon auto-sized inside its 40 DIP button.
            player.MaxWidth(20);player.MaxHeight(20);player.Width(20);player.Height(20);
            wuxa::AutomationProperties::SetAccessibilityView(player,wuxa::Peers::AccessibilityView::Raw);
            if(auto scaling=Resource(L"IconScalingController"))try {
                for(auto property:{wux::FrameworkElement::WidthProperty(),wux::FrameworkElement::HeightProperty()}) {
                    wux::Data::Binding binding;
                    binding.Source(scaling);binding.Path(wux::PropertyPath(L"BrightnessIconSize"));
                    player.SetBinding(property,binding);
                }
            }catch(...){player.Width(20);player.Height(20);}
            player.Source(source);
            states.SetState(player,L"0");
            iconButton.Content(player);
            brightnessPlayer=player;iconStates=states;
            Wh_Log(L"Brightness uses Control Center's animated icon");
        }catch(...){Wh_Log(L"Native brightness animation unavailable: %08X",winrt::to_hresult());}
        try {
            if(auto style=Resource(L"BrightnessIconButtonStyle").try_as<wux::Style>()) {
                iconButton.Style(style);
                iconButton.ClearValue(wuc::Control::BorderThicknessProperty());
            }
        }catch(...){}
    }
    void RefreshBrightnessVisual() {
        // AnimatedIcon propagates its own inherited foreground to QA_Brightness.
        // AsyncSlider.Foreground is the accent brush for the filled rail.
        if(!brightnessPlayer || !iconStates)return;
        try {
            auto state=winrt::to_hstring((std::clamp)(slider.Value()/100.,0.,1.));
            if(iconStates.GetState(brightnessPlayer)!=state)iconStates.SetState(brightnessPlayer,state);
        }catch(...){Wh_Log(L"Brightness animation state failed: %08X",winrt::to_hresult());}
    }
    // A freshly reparented SlidersGroup may not have been arranged yet.
    // Never paint the default XAML slider while waiting for the real template.
    bool AlignNative(wux::FrameworkElement const& view) {
        auto volumeButton=Named(group,L"VolumeL2Button");
        auto volumeRow=volumeButton ? wuxm::VisualTreeHelper::GetParent(volumeButton) : group;
        auto native=FirstSlider(volumeRow);
        if(!native || native.ActualWidth()<=0 || native.ActualHeight()<=0 ||
           group.ActualWidth()<=0 || wrapper.ActualWidth()<=0 || !native.Template())return false;
        auto item=native.as<wux::FrameworkElement>();
        for(auto parent=item;parent && parent!=group;parent=wuxm::VisualTreeHelper::GetParent(parent).try_as<wux::FrameworkElement>())
            if(parent.try_as<wuc::GridViewItem>()){item=parent;break;}
        // Keep the group's own top inset and bottom padding exactly once.
        // Native item height 44 + 4 above and below gives a 52 DIP pitch.
        auto start=native.TransformToVisual(group).TransformPoint({0,0});
        if(item!=native && item.ActualHeight()>0) {
            auto origin=item.TransformToVisual(group).TransformPoint({0,0});
            auto margin=item.Margin();
            double right=std::max(0.,group.ActualWidth()-origin.X-item.ActualWidth());
            row.Height(item.ActualHeight());
            double top=origin.Y;
            if(auto stack=wuxm::VisualTreeHelper::GetParent(item).try_as<wuc::ItemsStackPanel>())
                top=stack.TransformToVisual(group).TransformPoint({0,0}).Y+margin.Top;
            row.Margin({origin.X,top,right,margin.Top+margin.Bottom-top});
        }
        auto bounds=row.Margin();
        double leading=std::max(0.,start.X-bounds.Left-native.Margin().Left);
        double trailing=std::max(0.,group.ActualWidth()-bounds.Right-start.X-native.ActualWidth());
        row.ColumnDefinitions().GetAt(0).Width({leading,wux::GridUnitType::Pixel});
        slider.Margin({native.Margin().Left,0,trailing,0});
        if(native.ActualHeight()>0)slider.Height(native.ActualHeight());
        auto appearance=native;
        auto brightness=Named(view,L"BrightnessPlayer");
        for(auto parent=brightness;parent;parent=wuxm::VisualTreeHelper::GetParent(parent).try_as<wux::FrameworkElement>())
            if(parent.try_as<wuc::GridViewItem>()){if(auto existing=FirstSlider(parent);existing && existing.Template())appearance=existing;break;}
        if(appearance.Style() && slider.Style()!=appearance.Style())slider.Style(appearance.Style());
        if(slider.Template()!=appearance.Template())slider.Template(appearance.Template());
        slider.StepFrequency(appearance.StepFrequency());slider.SmallChange(appearance.SmallChange());slider.LargeChange(appearance.LargeChange());
        iconButton.IsEnabled(slider.IsEnabled());
        if(auto host=group.try_as<wuc::Control>();host && host.Foreground() && iconButton.Foreground()!=host.Foreground())
            iconButton.Foreground(host.Foreground());
        RefreshBrightnessVisual();
        return true;
    }
    void HideRow() {
        presented=false;
        if(row)row.Visibility(wux::Visibility::Collapsed);
        RestoreHidden();
    }
    // Let XAML finish Connect/Loaded before changing the visual tree. Use the
    // existing UI timer for a bounded startup burst, never for monitor I/O.
    void Wake() {
        if(stopping || removed || !timer)return;
        if(enabled && !presented && !fastUntil) {
            fastUntil=GetTickCount64()+1000;
            timer.Interval(std::chrono::milliseconds(1));
        }
        if(!timer.IsEnabled())timer.Start();
    }
    void Poll() {
        if(stopping || removed || !ObserveControls())return;
        auto view=root.get();if(!view || !view.IsLoaded())return;
        HWND host=HostWindow();if(!host || !IsWindowVisible(host))return;
        DWORD cloaked=0;if(SUCCEEDED(DwmGetWindowAttribute(host,DWMWA_CLOAKED,&cloaked,sizeof(cloaked))) && cloaked)return;
        const auto now=GetTickCount64();
        // Keep the mixer tree walk at its normal cadence during startup.
        if(!lastMixerCheck || now-lastMixerCheck>=400) {
            lastMixerCheck=now;
            SoundOutputMasterVolume::RecoverMixer(view);
        }
        if(!enabled)return;
        if(NativeAvailable(view)){
            HideRow();fastUntil=0;
            return;
        }
        HMONITOR next=MonitorFromWindow(host,MONITOR_DEFAULTTONEAREST);
        if(next!=monitor){
            monitor=next;lastRead=lastUser=seen=0;HideRow();current={};
            fastUntil=now+1000;
        }
        if(!lastRead || (now-lastRead>=2000 && now-lastUser>=1000)){lastRead=now;Read(monitor);}
        auto state=Latest();if(state.monitor!=monitor)return;
        if(!state.available){HideRow();current=state;fastUntil=0;return;}
        if(!Install(view))return;
        current=state;
        if(!presented) {
            // Measure the wrapper with the new row still collapsed. This lets
            // the volume slider supply the final margins and thumb template.
            if(wrapper.ActualWidth()<=0)wrapper.UpdateLayout();
            if(removed || !row)return;
        }
        if(!AlignNative(view)) {
            if(!presented)HideRow();
            return;
        }
        auto content=Named(view,L"BrightnessPlayer");
        for(auto p=content;p;p=wuxm::VisualTreeHelper::GetParent(p).try_as<wux::FrameworkElement>())
            if(p.try_as<wuc::GridViewItem>()) {
                if(!hiddenNative){hiddenNative.emplace(p,wux::UIElement::VisibilityProperty());p.Visibility(wux::Visibility::Collapsed);}break;
            }
        if(!presented || (state.revision!=seen && now-lastUser>500 && !IsSliderWheelActive(slider))) {
            updating=true;
            try {
                if(asyncValue)asyncValue.SetValue(slider,winrt::box_value(double(state.percent)));
                // AsyncSlider can defer publishing its Value until Loaded.
                if(!asyncValue || (!presented && slider.Value()!=state.percent))slider.Value(state.percent);
            } catch(...) {updating=false;throw;}
            updating=false;seen=state.revision;RefreshBrightnessVisual();
            const auto text=state.hdr ? std::to_wstring(80+state.percent*4)+L" nits" : std::to_wstring(state.percent)+L"%";
            wuxa::AutomationProperties::SetName(slider,LocalizedText(state.hdr ? L"SDR content brightness (HDR)" : L"Brightness"));
            wuxa::AutomationProperties::SetItemStatus(slider,text);
            wuc::ToolTipService::SetToolTip(slider,winrt::box_value(text));
        }
        if(!presented) {
            row.Opacity(0);
            row.IsHitTestVisible(false);
            row.Visibility(wux::Visibility::Visible);
            slider.ApplyTemplate();
            wrapper.UpdateLayout();
            if(removed || !row)return;
            if(slider.ActualWidth()<=0 || slider.ActualHeight()<=0 ||
               !wuxm::VisualTreeHelper::GetChildrenCount(slider)) {
                HideRow();
                return;
            }
            // Some builds finish the thumb and AnimatedIcon on Loaded. Give
            // them a layout turn without painting an intermediate frame.
            if(now<fastUntil) {
                auto thumb=Named(slider,L"HorizontalThumb");
                if((thumb && (thumb.ActualWidth()<=0 || thumb.ActualHeight()<=0)) ||
                   (brightnessPlayer && (brightnessPlayer.ActualWidth()<=0 ||
                                         brightnessPlayer.ActualHeight()<=0)))return;
            }
            RefreshBrightnessVisual();
            row.IsHitTestVisible(true);
            row.Opacity(1);
            presented=true;fastUntil=0;
        }
    }
    void Tick() {
        try {Poll();}catch(...) {
            if(!presented)try{HideRow();}catch(...){}
            Wh_Log(L"Display brightness layout failed: %08X",winrt::to_hresult());
        }
        if(removed || stopping || !timer)return;
        if(GetTickCount64()>=fastUntil)fastUntil=0;
        const auto interval=std::chrono::milliseconds(fastUntil ? 16 : 400);
        if(timer.Interval()!=interval)timer.Interval(interval);
    }
    void Attach(wux::FrameworkElement const& view) {
        root=winrt::make_weak(view);dispatcher=view.Dispatcher();thread=GetCurrentThreadId();
        timer=wux::DispatcherTimer();timer.Interval(std::chrono::milliseconds(400));
        auto weak=weak_from_this();auto tick=timer.Tick([weak](auto const&,auto const&){if(auto self=weak.lock())self->Tick();});
        revokers.push_back([source=winrt::make_weak(timer),tick]{if(auto t=source.get())t.Tick(tick);});
        auto loaded=view.Loaded([weak](auto const&,auto const&){if(auto self=weak.lock())if(!stopping && !self->removed){self->lastRead=0;self->Wake();}});
        revokers.push_back([source=winrt::make_weak(view),loaded]{if(auto v=source.get())v.Loaded(loaded);});
        auto unloaded=view.Unloaded([weak](auto const&,auto const&){if(auto self=weak.lock())try{self->timer.Stop();self->RemoveRow();}catch(...){}});
        revokers.push_back([source=winrt::make_weak(view),unloaded]{if(auto v=source.get())v.Unloaded(unloaded);});
        if(view.IsLoaded())Wake();
    }
    void RemoveRow() {
        presented=false;fastUntil=0;lastMixerCheck=lastUser=seen=0;current={};
        RevokeEvents(rowRevokers);RestoreHidden();
        if(wrapper && group) {
            auto parent=originalParent.get();uint32_t index=originalIndex;
            if(wuxm::VisualTreeHelper::GetParent(group)==wrapper)wrapper.Children().Clear();
            if(parent && parent.Children().IndexOf(wrapper,index))parent.Children().RemoveAt(index);
            for(auto& property:saved)property.Restore();
            if(parent && !wuxm::VisualTreeHelper::GetParent(group))parent.Children().InsertAt(std::min(index,parent.Children().Size()),group);
        }
        saved.clear();
        group = nullptr;
        wrapper = nullptr;
        row = nullptr;
        asyncValue = nullptr;
        brightnessPlayer = nullptr;
        iconStates = nullptr;
        iconButton = nullptr;
        slider = nullptr;
        originalParent = {};
    }
    void Remove() {
        removed=true;try{timer.Stop();}catch(...){}RevokeEvents(revokers);RemoveRow();timer=nullptr;
    }
};
static std::mutex viewsMutex;
[[clang::no_destroy]] static std::vector<std::shared_ptr<View>> views;
static void Observe(wux::FrameworkElement const& element,bool focused) {
    if(!ObserveControls() || stopping)return;
    std::lock_guard lock(viewsMutex);
    std::erase_if(views,[](auto const& view){if(view->thread!=GetCurrentThreadId())return false;
        if(view->removed || !view->root.get()){view->Remove();return true;}return false;});
    for(auto const& view:views)if(view->thread==GetCurrentThreadId() && view->root.get()==element) {
        if(focused && element.IsLoaded())view->Wake();
        return;
    }
    auto view=std::make_shared<View>();view->Attach(element);views.push_back(view);
}
using FocusFn=HRESULT(WINAPI*)(void*,void*);
using ConnectFn=HRESULT(WINAPI*)(void*,int,void*);
static FocusFn focusOriginal=nullptr;static ConnectFn connectOriginal=nullptr;
static void Discover(void* object,bool focused=false) noexcept {
    if(stopping || !ObserveControls() || !object)return;
    try {wux::FrameworkElement element{nullptr};
        if(SUCCEEDED(static_cast<::IUnknown*>(object)->QueryInterface(winrt::guid_of<wux::FrameworkElement>(),winrt::put_abi(element))) && element)
            Observe(element,focused);
    }catch(...){Wh_Log(L"Display brightness discovery failed: %08X",winrt::to_hresult());}
}
static HRESULT WINAPI FocusHook(void* self,void* args){auto result=focusOriginal(self,args);Discover(self,true);return result;}
static HRESULT WINAPI ConnectHook(void* self,int id,void* target){auto result=connectOriginal(self,id,target);Discover(self);return result;}
static void Uninit() {
    StopWorker();std::vector<std::shared_ptr<View>> pending;
    {std::lock_guard lock(viewsMutex);pending.swap(views);}
    for(auto const& view:pending) {
        bool removed=false;
        try{removed=view->dispatcher.TryRunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,[view]{view->Remove();}).get();}catch(...){}
        try{view->dispatcher.TryRunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Low,[]{}).get();}catch(...){}
        if(!removed){(void)new std::shared_ptr<View>(view);Wh_Log(L"Display brightness dispatcher unavailable; retained affine references");}
    }
}
} // namespace DisplayBrightness


// Sound Output Master Volume, by Asteski, imported from version 0.2.6.
// Distributed under GPL-3.0. The glyph size is fixed at 16 pixels.
namespace SoundOutputMasterVolume {
namespace xaml = winrt::Windows::UI::Xaml;
namespace controls = xaml::Controls;
namespace media = xaml::Media;
namespace automation = xaml::Automation;
namespace foundation = winrt::Windows::Foundation;
using winrt::Windows::UI::Core::CoreDispatcher;
using winrt::Windows::UI::Core::CoreDispatcherPriority;

static std::atomic<bool> g_stopping = false;
static constexpr int kGlyphSize = 16;
namespace mux = winrt::Microsoft::UI::Xaml::Controls;
static std::atomic<bool> g_enabled = false;
static bool g_legacyMixerIcons = false;

// Only settings which change controls in the shell host need a reload.
// In particular, the device-following tray glyph is owned by Explorer.
// Reloading this host while the mixer is open removes its row, and Windows
// may reuse the page without activating a new VolumeMixerList.
struct HostSettings {
    bool master, legacy, brightness, disableDismissal;
    bool operator==(const HostSettings&) const = default;
};
static HostSettings ReadHostSettings() {
    const bool master=Wh_GetIntSetting(L"sound.showMasterVolumeInOutputPicker")!=0;
    return {master, master && Wh_GetIntSetting(L"sound.legacyMixerIcons")!=0,
            Wh_GetIntSetting(L"controlCenter.showDisplayBrightness")!=0,
            Wh_GetIntSetting(L"advanced.disableFlyoutDismissal")!=0};
}
static HostSettings g_hostSettings{};
static void LoadSettings() {
    g_hostSettings=ReadHostSettings();
    g_disableFlyoutDismissal=g_hostSettings.disableDismissal;
    g_enabled=g_hostSettings.master;
    g_legacyMixerIcons=g_hostSettings.legacy;
    DisplayBrightness::enabled=g_hostSettings.brightness;
}
static bool NeedsReload() noexcept {
    try { return g_hostSettings!=ReadHostSettings(); }
    catch (...) { return true; }
}

// One MTA service owns all Core Audio registrations for this process.
// Rows read cached plain values and queue writes; they never own COM audio
// interfaces, so a dead XAML dispatcher cannot prevent audio cleanup.
struct MasterRow;
static void NotifyAudioRows();
struct AudioSnapshot {
    bool available = false;
    float level = 0;
    bool muted = false;
    wchar_t deviceGlyph = L'\xE767';
};
struct AudioCommand { bool toggleMute; float level; };
static std::mutex g_audioLifecycleMutex, g_audioDataMutex;
static AudioSnapshot g_audioSnapshot;
static std::deque<AudioCommand> g_audioCommands;
static HANDLE g_audioThread = nullptr, g_audioStop = nullptr;
static HANDLE g_audioChanged = nullptr, g_audioRebind = nullptr;

struct MasterAudioObserver : winrt::implements<MasterAudioObserver,
        IMMNotificationClient, IAudioEndpointVolumeCallback> {
    HANDLE changed, rebind;
    std::atomic<bool> stopping{false};
    MasterAudioObserver(HANDLE volumeEvent, HANDLE deviceEvent)
        : changed(volumeEvent), rebind(deviceEvent) {}
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override {
        if (!stopping) SetEvent(changed);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (!stopping && flow == eRender && role == eMultimedia) SetEvent(rebind);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override {
        if (!stopping) SetEvent(rebind);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override {
        if (!stopping) SetEvent(rebind);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override {
        if (!stopping) SetEvent(rebind);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
};

static AudioSnapshot ReadAudioSnapshot() {
    std::lock_guard lock(g_audioDataMutex);
    return g_audioSnapshot;
}

static DWORD WINAPI AudioServiceThread(void*) {
    const HRESULT apartment = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(apartment)) {
        Wh_Log(L"Master volume MTA initialization failed: %08X", apartment);
        return 0;
    }
    // This worker starts only for an enabled, instantiated master-volume row.
    // PRI/MUI file loading must not delay sound-host process initialization.
    RefreshTrayLocalization();
    {
        winrt::com_ptr<IMMDeviceEnumerator> enumerator;
        winrt::com_ptr<IAudioEndpointVolume> volume;
        auto observer = winrt::make_self<MasterAudioObserver>(g_audioChanged, g_audioRebind);
        bool endpointRegistered = false, volumeRegistered = false;
        auto unbind = [&] {
            if (volume && volumeRegistered) volume->UnregisterControlChangeNotify(observer.get());
            volumeRegistered = false;
            volume = nullptr;
        };
        wchar_t deviceGlyph = L'\xE767';
        auto bind = [&] {
            unbind();
            try {
                if (!enumerator) {
                    winrt::check_hresult(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                        CLSCTX_INPROC_SERVER, __uuidof(IMMDeviceEnumerator), enumerator.put_void()));
                    winrt::check_hresult(enumerator->RegisterEndpointNotificationCallback(observer.get()));
                    endpointRegistered = true;
                }
                winrt::com_ptr<IMMDevice> device;
                winrt::check_hresult(enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, device.put()));
                winrt::check_hresult(device->Activate(__uuidof(IAudioEndpointVolume),
                    CLSCTX_INPROC_SERVER, nullptr, volume.put_void()));
                if (g_legacyMixerIcons) {
                    SoundState output{};
                    output.outputFormFactor = GetAudioEndpointFormFactor(device.get());
                    output.outputName = GetAudioEndpointFriendlyName(device.get());
                    deviceGlyph = GetSoundOutputDeviceGlyph(output).c_str()[0];
                }
                    winrt::check_hresult(volume->RegisterControlChangeNotify(observer.get()));
                volumeRegistered = true;
            } catch (...) {
                volume = nullptr;
                Wh_Log(L"Master volume endpoint binding failed: %08X", winrt::to_hresult());
                if (!endpointRegistered) enumerator = nullptr;
            }
        };
        auto publish = [&] {
            AudioSnapshot snapshot;
            snapshot.deviceGlyph = deviceGlyph;
            if (volume) {
                BOOL muted = FALSE;
                snapshot.available = SUCCEEDED(volume->GetMasterVolumeLevelScalar(&snapshot.level)) &&
                    SUCCEEDED(volume->GetMute(&muted));
                snapshot.muted = muted != FALSE;
            }
            {
                std::lock_guard lock(g_audioDataMutex);
                g_audioSnapshot = snapshot;
            }
            NotifyAudioRows();
        };
        bind();
        publish();
        const HANDLE waits[]{g_audioStop, g_audioRebind, g_audioChanged};
        while (!g_stopping) {
            const DWORD result = WaitForMultipleObjects(3, waits, FALSE, INFINITE);
            if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) break;
            if (g_stopping) break;
            if (result == WAIT_OBJECT_0 + 1 ||
                WaitForSingleObject(g_audioRebind, 0) == WAIT_OBJECT_0)
                bind();
            std::deque<AudioCommand> commands;
            {
                std::lock_guard lock(g_audioDataMutex);
                commands.swap(g_audioCommands);
            }
            for (auto const& command : commands) {
                if (g_stopping || !volume) break;
                HRESULT hr;
                if (command.toggleMute) {
                    BOOL muted = FALSE;
                    hr = volume->GetMute(&muted);
                    if (SUCCEEDED(hr)) hr = volume->SetMute(!muted, nullptr);
                } else {
                    hr = volume->SetMasterVolumeLevelScalar(command.level, nullptr);
                    if (SUCCEEDED(hr)) hr = volume->SetMute(FALSE, nullptr);
                }
                if (FAILED(hr)) Wh_Log(L"Master volume write failed: %08X", hr);
            }
            publish();
        }
        observer->stopping = true;
        unbind();
        if (enumerator && endpointRegistered)
            enumerator->UnregisterEndpointNotificationCallback(observer.get());
        // All audio interfaces and registrations are released here, in MTA,
        // before the unload thread joins us and closes notification events.
    }
    CoUninitialize();
    return 0;
}

static void EnsureAudioService() {
    std::lock_guard lock(g_audioLifecycleMutex);
    if (g_stopping || g_audioThread) return;
    g_audioStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_audioChanged = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_audioRebind = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_audioStop && g_audioChanged && g_audioRebind)
        g_audioThread = CreateThread(nullptr, 0, AudioServiceThread, nullptr, 0, nullptr);
    if (!g_audioThread) {
        for (auto event : {g_audioStop, g_audioChanged, g_audioRebind}) if (event) CloseHandle(event);
        g_audioStop = g_audioChanged = g_audioRebind = nullptr;
        Wh_Log(L"Could not start master volume audio service");
    }
}

static void QueueAudioCommand(AudioCommand command) {
    std::lock_guard lock(g_audioLifecycleMutex);
    if (g_stopping || !g_audioThread) return;
    {
        std::lock_guard dataLock(g_audioDataMutex);
        // Collapse adjacent slider updates while retaining mute-click order.
        if (!command.toggleMute && !g_audioCommands.empty() && !g_audioCommands.back().toggleMute)
            g_audioCommands.back() = command;
        else
            g_audioCommands.push_back(command);
    }
    SetEvent(g_audioChanged);
}

static void StopAudioService() {
    std::lock_guard lock(g_audioLifecycleMutex);
    if (g_audioStop) SetEvent(g_audioStop);
    if (g_audioThread) {
        WaitForSingleObject(g_audioThread, INFINITE);
        CloseHandle(g_audioThread);
        g_audioThread = nullptr;
    }
    for (auto event : {g_audioStop, g_audioChanged, g_audioRebind}) if (event) CloseHandle(event);
    g_audioStop = g_audioChanged = g_audioRebind = nullptr;
    std::lock_guard dataLock(g_audioDataMutex);
    g_audioCommands.clear();
    g_audioSnapshot = {};
}

struct MasterRow : std::enable_shared_from_this<MasterRow> {
    controls::Grid row{nullptr}, wrapper{nullptr};
    controls::Panel parent{nullptr};
    xaml::FrameworkElement list{nullptr};
    controls::Primitives::ToggleButton mute{nullptr};
    mux::AnimatedIcon player{nullptr};
    mux::IAnimatedIconStatics iconStates{nullptr};
    controls::FontIcon systemIcon{nullptr}, muteBadge{nullptr};
    struct SessionGlyph {
        winrt::weak_ref<controls::FontIcon> slot;
        xaml::Data::BindingBase original;
    };
    std::vector<SessionGlyph> sessionGlyphs;
    foundation::IInspectable systemSession{nullptr};
    winrt::event_token containerChanging{}, mixerLoading{};
    winrt::event_token layoutUpdated{};
    bool nativeStyle = false, syncingTemplate = false;
    wchar_t fallbackGlyph = 0;
    controls::FontIcon glyph{nullptr};
    controls::Slider slider{nullptr};
    std::function<void()> wheelCleanup;
    bool listening = false;
    winrt::event_token clicked{}, changed{}, loaded{}, unloaded{};
    int oldRow{}, oldColumn{}, oldRowSpan{}, oldColumnSpan{};
    bool updating = false;
    bool hasMuteState = false, lastMuted = false;
    ULONGLONG localizationGeneration = 0;
    void LoadVolumeAnimation() noexcept {
        if (g_legacyMixerIcons) return;
        try {
            auto cc = GetModuleHandleW(L"ControlCenter.dll");
            if (!cc) cc = GetModuleHandleW(L"Windows.UI.ControlCenter.dll");
            wchar_t windows[MAX_PATH]{};
            GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
            auto path = std::wstring(windows) +
                L"\\SystemApps\\Microsoft.UI.Xaml.CBS_8wekyb3d8bbwe\\Microsoft.UI.Xaml.dll";
            auto winui = GetModuleHandleW(path.c_str());
            if (!cc || !winui) return;
            auto source = DisplayBrightness::NativeFactory(cc, L"ControlCenter.QA_Volume")
                              .ActivateInstance<mux::IAnimatedVisualSource2>();
            if (!source.Markers().HasKey(L"MuteToVolume_01_Start")) return;
            auto factory = DisplayBrightness::NativeFactory(winui, L"Microsoft.UI.Xaml.Controls.AnimatedIcon");
            foundation::IInspectable inner{nullptr};
            auto icon = factory.as<mux::IAnimatedIconFactory>().CreateInstance(nullptr, inner);
            iconStates = factory.as<mux::IAnimatedIconStatics>();
            icon.Name(L"SoundOutputMasterAnimation");
            icon.MirroredWhenRightToLeft(false);
            icon.Width(kGlyphSize);
            icon.Height(kGlyphSize);
            icon.HorizontalAlignment(xaml::HorizontalAlignment::Center);
            icon.VerticalAlignment(xaml::VerticalAlignment::Center);
            automation::AutomationProperties::SetAccessibilityView(icon, automation::Peers::AccessibilityView::Raw);
            icon.Source(source);
            player = icon;
        } catch (...) { Wh_Log(L"Volume animation unavailable: %08X", winrt::to_hresult()); }
    }

    void UpdateIcon(bool muted, float level) {
        if (g_legacyMixerIcons) {
            // The original IconGlyph binding follows the endpoint on the master button.
            if (systemIcon && !glyph.Glyph().empty()) return;
            winrt::hstring value;
            if (value.empty() && fallbackGlyph) value = winrt::hstring(&fallbackGlyph, 1);
            if (!value.empty() && glyph.Glyph() != value) glyph.Glyph(value);
            return;
        }
        if (player) {
            try {
                auto state = muted ? L"Mute" : level <= 0 ? L"Volume_00" :
                             level <= .33f ? L"Volume_01" :
                             level <= .66f ? L"Volume_33" : L"Volume_66";
                if (iconStates.GetState(player) != state) iconStates.SetState(player, state);
                if (mute.Content() != player) mute.Content(player);
                return;
            } catch (...) {
                player = nullptr;
                mute.Content(glyph);
            }
        }
        glyph.Glyph(muted ? L"\xE74F" : level == 0 ? L"\xE992" :
                    level <= .33f ? L"\xE993" : level <= .66f ? L"\xE994" : L"\xE995");
    }

    void ResetMasterBinding() {
        systemIcon = nullptr;
        systemSession = nullptr;
        glyph.ClearValue(controls::FontIcon::GlyphProperty());
        if (fallbackGlyph) glyph.Glyph(winrt::hstring(&fallbackGlyph, 1));
    }

    void RestoreSystemIcon() {
        for (auto& saved : sessionGlyphs) try {
            if (auto icon=saved.slot.get(); icon && icon.Glyph()==L"\xE7F3" &&
                !icon.GetBindingExpression(controls::FontIcon::GlyphProperty()))
                icon.SetBinding(controls::FontIcon::GlyphProperty(),saved.original);
        } catch (...) { Wh_Log(L"Mixer binding restore failed: %08X",winrt::to_hresult()); }
        sessionGlyphs.clear();
        if (systemIcon) ResetMasterBinding();
    }

    void PrepareSessionGlyph(controls::FontIcon const& icon) {
        // IconGlyph can be empty or collapsed while Windows is resolving
        // sessions. Prepare its template slot before that first notification.
        // Leave ShowIconGlyph and both per-app image bindings entirely native.
        const auto key=controls::FontIcon::GlyphProperty();
        auto expression=icon.GetBindingExpression(key);
        if (!expression) return;
        auto binding=expression.ParentBinding();
        if (!binding.Path() || binding.Path().Path()!=L"IconGlyph") return;
        std::erase_if(sessionGlyphs,[&](auto const& saved){
            auto slot=saved.slot.get();return !slot || slot==icon;
        });
        sessionGlyphs.push_back({winrt::make_weak(icon),binding});
        icon.ClearValue(key);
        icon.Glyph(L"\xE7F3");
    }

    void BindSystemSession() {
        if (systemIcon && (!systemIcon.IsLoaded() || !systemIcon.Parent() ||
            systemIcon.Visibility()!=xaml::Visibility::Visible ||
            systemIcon.DataContext()!=systemSession)) ResetMasterBinding();
        if (systemIcon) return;
        for (auto& saved: sessionGlyphs) {
            auto slot=saved.slot.get();
            if (!slot || !slot.IsLoaded() || !slot.Parent() ||
                slot.Visibility()!=xaml::Visibility::Visible || !slot.DataContext()) continue;
            xaml::Data::Binding device;
            device.Source(slot.DataContext());
            device.Path(xaml::PropertyPath(L"IconGlyph"));
            device.Mode(xaml::Data::BindingMode::OneWay);
            glyph.SetBinding(controls::FontIcon::GlyphProperty(),device);
            systemSession=slot.DataContext();
            systemIcon=slot;
            break;
        }
    }

    // Only the System sounds session displays IconGlyph. Applications use
    // image sources. Do not rely on row order, device name or UI language.
    void ReadMixerTemplate(xaml::DependencyObject const& node) {
        if (!nativeStyle) {
            if (auto button = node.try_as<controls::Primitives::ToggleButton>()) {
                if (auto style = button.Style()) {
                    mute.Style(style);
                    mute.ClearValue(controls::Control::TemplateProperty());
                    nativeStyle = true;
                }
            }
        }
        if (g_legacyMixerIcons) {
            if (auto icon=node.try_as<controls::FontIcon>()) PrepareSessionGlyph(icon);
        }
        // A realized data template can own the toggle content before the
        // ContentPresenter has become a visual child.
        if (g_legacyMixerIcons) {
            if (auto toggle=node.try_as<controls::Primitives::ToggleButton>()) {
                if (auto content=toggle.Content().try_as<xaml::DependencyObject>())
                    ReadMixerTemplate(content);
            }
        }
        for (int i = 0, count = media::VisualTreeHelper::GetChildrenCount(node); i < count; ++i) {
            if (nativeStyle && !g_legacyMixerIcons) break;
            ReadMixerTemplate(media::VisualTreeHelper::GetChild(node, i));
        }
    }

    void SyncMixerTemplate(xaml::DependencyObject const& realized = nullptr) noexcept {
        if (syncingTemplate || (nativeStyle && !g_legacyMixerIcons)) return;
        syncingTemplate = true;
        struct Reset { bool& active; ~Reset() { active = false; } } reset{syncingTemplate};
        try {
            if (g_legacyMixerIcons) BindSystemSession();
            if (realized || !nativeStyle || (g_legacyMixerIcons && !systemIcon))
                ReadMixerTemplate(realized ? realized : list.as<xaml::DependencyObject>());
            if (g_legacyMixerIcons) {
                BindSystemSession();
                UpdateIcon(false,0);
            }
        } catch (...) {
            Wh_Log(L"Mixer icon sync failed: %08X", winrt::to_hresult());
        }
    }

    void Refresh() noexcept {
        try {
            const int size = kGlyphSize;
            if (glyph.FontSize() != size) glyph.FontSize(size);
            const auto generation = g_trayLocalizationGeneration.load();
            if (localizationGeneration != generation)
                automation::AutomationProperties::SetName(slider, LocalizedText(L"Master volume"));
            const auto snapshot = ReadAudioSnapshot();
            if (!snapshot.available) throw winrt::hresult_error(E_NOTFOUND);
            const float level = snapshot.level;
            const bool muted = snapshot.muted;
            updating = true;
            if(!IsSliderWheelActive(slider))slider.Value(level * 100);
            updating = false;
            slider.IsEnabled(true);
            mute.IsEnabled(true);
            fallbackGlyph = snapshot.deviceGlyph;
            if (muteBadge) muteBadge.Visibility(muted ? xaml::Visibility::Visible : xaml::Visibility::Collapsed);
            if (winrt::unbox_value_or<bool>(mute.IsChecked(), false) != muted) mute.IsChecked(muted);
            UpdateIcon(muted, level);
            if (!hasMuteState || lastMuted != (muted != FALSE) ||
                localizationGeneration != generation) {
                automation::AutomationProperties::SetName(mute,
                                                         LocalizedText(muted ? L"Unmute volume" : L"Mute volume"));
                controls::ToolTipService::SetToolTip(mute,
                    winrt::box_value(winrt::hstring(LocalizedText(muted ? L"Unmute volume" : L"Mute volume"))));
                lastMuted = muted != FALSE;
                hasMuteState = true;
                localizationGeneration = generation;
            }
        } catch (...) {
            updating = false;
            // A disconnected XAML element can also reject the fallback
            // update. Never let that escape this notification callback.
            try { slider.IsEnabled(false); } catch (...) {}
            try { mute.IsEnabled(false); } catch (...) {}
            try { if (muteBadge) muteBadge.Visibility(xaml::Visibility::Collapsed); } catch (...) {}
            try { if (!g_legacyMixerIcons) UpdateIcon(true, 0); } catch (...) {}
        }
    }

    void Create(xaml::FrameworkElement const& appList, controls::Panel const& host) {
        list = appList;
        parent = host;
        row = controls::Grid();
        row.Name(L"SoundOutputMasterVolume");
        row.Height(44);
        row.Margin({0, 0, 0, 0});

        // This row sits outside the app ListView. Match its non-staggered
        // item entrance on the grid so the mute glyph and slider move together.
        try {
            media::Animation::EntranceThemeTransition entrance;
            entrance.IsStaggeringEnabled(false);
            media::Animation::TransitionCollection transitions;
            transitions.Append(entrance);
            row.Transitions(transitions);
        } catch (...) {
            Wh_Log(L"Master volume entrance unavailable: %08X", winrt::to_hresult());
        }

        auto iconColumn = controls::ColumnDefinition();
        iconColumn.Width({40, xaml::GridUnitType::Pixel});
        row.ColumnDefinitions().Append(iconColumn);
        auto sliderColumn = controls::ColumnDefinition();
        sliderColumn.Width({1, xaml::GridUnitType::Star});
        row.ColumnDefinitions().Append(sliderColumn);
        mute = controls::Primitives::ToggleButton();
        mute.Name(L"SoundOutputMasterMute");
        // A fallback for an empty mixer. Once an app row loads, share its
        // actual VolumeIconButtonStyle including theme and high contrast states.
        mute.Template(xaml::Markup::XamlReader::Load(LR"(
            <ControlTemplate TargetType="ToggleButton"
                xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
                xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml">
              <ContentPresenter x:Name="Face" Content="{TemplateBinding Content}" CornerRadius="4"
                 Background="Transparent" HorizontalContentAlignment="Center" VerticalContentAlignment="Center">
                <ContentPresenter.Resources><ResourceDictionary><ResourceDictionary.ThemeDictionaries>
                  <ResourceDictionary x:Key="Default"><SolidColorBrush x:Key="Hover" Color="#0FFFFFFF"/><SolidColorBrush x:Key="Down" Color="#0AFFFFFF"/></ResourceDictionary>
                  <ResourceDictionary x:Key="Light"><SolidColorBrush x:Key="Hover" Color="#09000000"/><SolidColorBrush x:Key="Down" Color="#06000000"/></ResourceDictionary>
                  <ResourceDictionary x:Key="HighContrast"><SolidColorBrush x:Key="Hover" Color="{ThemeResource SystemColorHighlightColor}"/><SolidColorBrush x:Key="Down" Color="{ThemeResource SystemColorHighlightColor}"/></ResourceDictionary>
                </ResourceDictionary.ThemeDictionaries></ResourceDictionary></ContentPresenter.Resources>
                <VisualStateManager.VisualStateGroups><VisualStateGroup x:Name="CommonStates">
                  <VisualState x:Name="Normal"/>
                  <VisualState x:Name="PointerOver"><VisualState.Setters><Setter Target="Face.Background" Value="{ThemeResource Hover}"/></VisualState.Setters></VisualState>
                  <VisualState x:Name="Pressed"><VisualState.Setters><Setter Target="Face.Background" Value="{ThemeResource Down}"/></VisualState.Setters></VisualState>
                </VisualStateGroup></VisualStateManager.VisualStateGroups>
              </ContentPresenter>
            </ControlTemplate>
        )").as<controls::ControlTemplate>());
        mute.Width(40);
        mute.Height(40);
        mute.Padding({0, 0, 0, 0});
        mute.VerticalAlignment(xaml::VerticalAlignment::Center);
        // Translate the whole button, including
        // its hit target, without shifting the adjacent slider's left edge.
        mute.Background(media::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
        mute.BorderBrush(media::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
        mute.BorderThickness({0, 0, 0, 0});
        auto buttonOffset = media::TranslateTransform();
        buttonOffset.X(2);
        buttonOffset.Y(1);
        mute.RenderTransform(buttonOffset);
        glyph = controls::FontIcon();
        glyph.Name(L"SoundOutputMasterGlyph");
        glyph.FontFamily(media::FontFamily(L"Segoe Fluent Icons"));
        glyph.FontSize(kGlyphSize);
        mute.Content(glyph);
        LoadVolumeAnimation();
        slider = controls::Slider();
        slider.Name(L"SoundOutputMasterSlider");
        slider.Minimum(0);
        slider.Maximum(100);
        slider.StepFrequency(1);
        slider.SmallChange(1);
        slider.LargeChange(10);
        slider.Margin({6, 0, 16, 0});
        slider.VerticalAlignment(xaml::VerticalAlignment::Center);
        automation::AutomationProperties::SetName(slider, LocalizedText(L"Master volume"));
        controls::Grid::SetColumn(slider, 1);
        row.Children().Append(mute);
        if (g_legacyMixerIcons) {
            muteBadge = controls::FontIcon();
            muteBadge.Name(L"SoundOutputMasterMuteBadge");
            muteBadge.FontFamily(media::FontFamily(L"Segoe Fluent Icons"));
            muteBadge.Glyph(L"\xE74F");
            muteBadge.FontSize(12);
            muteBadge.HorizontalAlignment(xaml::HorizontalAlignment::Right);
            muteBadge.VerticalAlignment(xaml::VerticalAlignment::Bottom);
            muteBadge.IsHitTestVisible(false);
            automation::AutomationProperties::SetAccessibilityView(muteBadge,automation::Peers::AccessibilityView::Raw);
            muteBadge.Visibility(xaml::Visibility::Collapsed);
            row.Children().Append(muteBadge);
        }
        row.Children().Append(slider);

        auto weak = weak_from_this();
        if (g_legacyMixerIcons) {
            mixerLoading = list.Loading([weak](auto const&, auto const&) {
                if (auto self=weak.lock(); self && !g_stopping) self->SyncMixerTemplate();
            });
            if (auto mixer=list.try_as<controls::ListViewBase>()) {
                containerChanging=mixer.ContainerContentChanging(
                    [weak](auto const&, controls::ContainerContentChangingEventArgs const& args) {
                        auto self=weak.lock();
                        if (!self || g_stopping) return;
                        try {
                            auto container=args.ItemContainer();
                            if (!container) return;
                            if (args.InRecycleQueue()) {
                                if (self->systemIcon && self->systemSession==container.DataContext())
                                    self->ResetMasterBinding();
                                return;
                            }
                            if (!container.ContentTemplateRoot()) container.ApplyTemplate();
                            if (auto content=container.ContentTemplateRoot())
                                self->SyncMixerTemplate(content);
                            else self->SyncMixerTemplate(container);
                        } catch (...) { Wh_Log(L"Mixer item preparation failed: %08X",winrt::to_hresult()); }
                    });
            }
        }
        layoutUpdated = list.LayoutUpdated([weak](auto const&, auto const&) {
            if (auto self = weak.lock(); self && !g_stopping && (self->listening || g_legacyMixerIcons))
                self->SyncMixerTemplate();
        });
        clicked = mute.Click([weak](auto const&, auto const&) {
            if (auto self = weak.lock(); self && !g_stopping) {
                try {
                    QueueAudioCommand({true, 0});
                } catch (...) { Wh_Log(L"Mute failed: %08X", winrt::to_hresult()); }
            }
        });
        changed = slider.ValueChanged([weak](auto const&, auto const& args) {
            if (auto self = weak.lock(); self && !self->updating && !g_stopping) {
                try {
                    QueueAudioCommand({false, static_cast<float>(args.NewValue() / 100)});
                } catch (...) { Wh_Log(L"Volume failed: %08X", winrt::to_hresult()); }
            }
        });
        wheelCleanup=AttachSliderWheel(row,slider);
        loaded = row.Loaded([weak](auto const&, auto const&) {
            if (auto self = weak.lock(); self && !g_stopping) {
                self->listening = true;
                self->SyncMixerTemplate();
                EnsureAudioService();
                self->Refresh();
            }
        });
        unloaded = row.Unloaded([weak](auto const&, auto const&) {
            if (auto self = weak.lock()) self->listening = false;
        });

        // The native mixer stacks its heading and app list vertically. Inserting
        // a sibling keeps the existing app containers and their transitions alive.
        uint32_t index;
        if (!parent.Children().IndexOf(list, index))
            throw winrt::hresult_error(E_UNEXPECTED);
        if (auto stack = parent.try_as<controls::StackPanel>();
            stack && stack.Orientation() == controls::Orientation::Vertical) {
            parent.Children().InsertAt(index, row);
        } else {
            WrapList(index);
        }
        listening = true;
        SyncMixerTemplate();
        EnsureAudioService();
        Refresh();
        Wh_Log(L"Inserted master volume above %s#%s",
               winrt::get_class_name(list).c_str(), list.Name().c_str());
    }

    // Preserve the original placement on builds with a non-stacking host.
    void WrapList(uint32_t index) {
        wrapper = controls::Grid();
        wrapper.Name(L"SoundOutputMasterVolumeHost");
        auto top = controls::RowDefinition();
        top.Height({1, xaml::GridUnitType::Auto});
        wrapper.RowDefinitions().Append(top);
        wrapper.RowDefinitions().Append(controls::RowDefinition());
        oldRow = controls::Grid::GetRow(list);
        oldColumn = controls::Grid::GetColumn(list);
        oldRowSpan = controls::Grid::GetRowSpan(list);
        oldColumnSpan = controls::Grid::GetColumnSpan(list);
        controls::Grid::SetRow(wrapper, oldRow);
        controls::Grid::SetColumn(wrapper, oldColumn);
        controls::Grid::SetRowSpan(wrapper, oldRowSpan);
        controls::Grid::SetColumnSpan(wrapper, oldColumnSpan);
        parent.Children().RemoveAt(index);
        try {
            controls::Grid::SetRow(list, 1);
            controls::Grid::SetColumn(list, 0);
            controls::Grid::SetRowSpan(list, 1);
            controls::Grid::SetColumnSpan(list, 1);
            wrapper.Children().Append(row);
            wrapper.Children().Append(list);
            parent.Children().InsertAt(index, wrapper);
        } catch (...) {
            wrapper.Children().Clear();
            RestorePlacement();
            parent.Children().InsertAt(index, list);
            throw;
        }
    }

    void RestorePlacement() {
        controls::Grid::SetRow(list, oldRow);
        controls::Grid::SetColumn(list, oldColumn);
        controls::Grid::SetRowSpan(list, oldRowSpan);
        controls::Grid::SetColumnSpan(list, oldColumnSpan);
    }

    bool Remove() noexcept {
        listening = false;
        bool clean = true;
        auto attempt = [&](auto&& action) {
            try { action(); }
            catch (...) {
                clean = false;
                Wh_Log(L"Master row cleanup step failed: %08X", winrt::to_hresult());
            }
        };
        // Revoke independently so one disconnected element cannot skip the
        // later handlers or stop cleanup of the remaining rows.
        if (mute) {
            attempt([&] { mute.Click(clicked); });
        }
        if (list && mixerLoading) attempt([&] { list.Loading(mixerLoading); });
        if (list && containerChanging) attempt([&] {
            list.as<controls::ListViewBase>().ContainerContentChanging(containerChanging);
        });
        if (list && layoutUpdated) attempt([&] { list.LayoutUpdated(layoutUpdated); });
        attempt([&] { RestoreSystemIcon(); });
        if(wheelCleanup)attempt([&]{auto remove=std::exchange(wheelCleanup,{});remove();});
        if (slider) attempt([&] { slider.ValueChanged(changed); });
        if (row) {
            attempt([&] { row.Loaded(loaded); });
            attempt([&] { row.Unloaded(unloaded); });
        }
        if (!wrapper && parent && row) {
            attempt([&] {
                uint32_t index;
                if (parent.Children().IndexOf(row,index)) parent.Children().RemoveAt(index);
            });
        } else if (wrapper && parent && list) {
            attempt([&] {
                uint32_t index;
                if (parent.Children().IndexOf(wrapper, index)) {
                    parent.Children().RemoveAt(index);
                    wrapper.Children().Clear();
                    RestorePlacement();
                    parent.Children().InsertAt(index, list);
                }
            });
        }
        return clean;
    }
};

struct UiState {
    std::atomic<bool> refreshQueued{false};
    DWORD threadId{};
    CoreDispatcher dispatcher{nullptr};
    std::vector<std::shared_ptr<MasterRow>> rows;
    struct Observer {
        winrt::weak_ref<xaml::FrameworkElement> element;
        winrt::event_token loading{}, loaded{};
    };
    std::vector<Observer> observers;
};
static std::mutex g_uiMutex;
[[clang::no_destroy]] static std::optional<std::vector<std::shared_ptr<UiState>>>
    g_uiStates{std::in_place};
static std::shared_ptr<UiState> CurrentUi(xaml::FrameworkElement const& element) {
    std::lock_guard lock(g_uiMutex);
    if (g_stopping || !g_uiStates) return nullptr;
    for (auto const& state : *g_uiStates)
        if (state->threadId == GetCurrentThreadId() && state->dispatcher == element.Dispatcher()) return state;
    auto state = std::make_shared<UiState>();
    state->threadId = GetCurrentThreadId();
    state->dispatcher = element.Dispatcher();
    g_uiStates->push_back(state);
    return state;
}

static void NotifyAudioRows() {
    if (g_stopping) return;
    std::vector<std::shared_ptr<UiState>> states;
    {
        std::lock_guard lock(g_uiMutex);
        if (g_uiStates) states = *g_uiStates;
    }
    // Uninit joins this worker before moving the global state vector. A weak
    // capture ensures queued notifications don't own thread-affine row state.
    for (auto const& state : states) {
        if (g_stopping || state->refreshQueued.exchange(true)) continue;
        try {
            state->dispatcher.TryRunAsync(CoreDispatcherPriority::Low,
                [weak = std::weak_ptr<UiState>(state)] {
                    if (auto state = weak.lock()) {
                        state->refreshQueued = false;
                        if (g_stopping) return;
                        for (auto const& row : state->rows)
                            if (row->listening) row->Refresh();
                    }
                });
        } catch (...) {
            state->refreshQueued = false;
            Wh_Log(L"Master volume dispatcher unavailable: %08X", winrt::to_hresult());
        }
    }
}

static xaml::FrameworkElement FindAppList(xaml::DependencyObject const& root) {
    // Select the items control within VolumeMixerList, never the endpoint list
    // or an individual app's visual template.
    for (int i = 0, count = media::VisualTreeHelper::GetChildrenCount(root);
         i < count; ++i) {
        auto child = media::VisualTreeHelper::GetChild(root, i);
        if (child.try_as<controls::ItemsControl>())
            return child.as<xaml::FrameworkElement>();
        if (auto found = FindAppList(child)) return found;
    }
    return nullptr;
}

static void AttachMasterRow(xaml::FrameworkElement const& mixer) {
    if (!g_enabled || g_stopping) return;
    auto state = CurrentUi(mixer);
    if (!state) return;

    // During Loading, the UserControl content can be available before its
    // visual tree. Loaded retries if the template has not been built yet.
    xaml::FrameworkElement list{nullptr};
    if (auto control = mixer.try_as<controls::UserControl>()) {
        if (auto content = control.Content())
            list = FindAppList(content);
    }
    if (!list) list = FindAppList(mixer);
    if (!list) return;
    auto parent = media::VisualTreeHelper::GetParent(list).try_as<controls::Panel>();
    if (!parent) return;

    for (auto it = state->rows.begin(); it != state->rows.end();) {
        if ((*it)->list == list && (*it)->row.Parent()) return;
        if (!(*it)->row.XamlRoot()) {
            (*it)->Remove();
            it = state->rows.erase(it);
        } else {
            ++it;
        }
    }

    auto row = std::make_shared<MasterRow>();
    try {
        row->Create(list, parent);
        state->rows.push_back(row);
    } catch (...) {
        row->Remove();
        throw;
    }
}

// IXamlType::ActivateInstance has a public COM ABI. The shell's metadata
// provider supplies the actual function used by the compiled XAML loader,
// including when WinRT activation factories aren't used for custom controls.
using ActivateType_t = HRESULT(WINAPI*)(void*, void**);
static ActivateType_t ActivateType_Original;
static HRESULT WINAPI ActivateType_Hook(void* type, void** result) {
    HRESULT hr = ActivateType_Original(type, result);
    if (FAILED(hr) || !result || !*result || g_stopping) return hr;
    try {
        foundation::IInspectable object{nullptr};
        winrt::copy_from_abi(object, *result);
        auto element = object.try_as<xaml::FrameworkElement>();
        if (element && winrt::get_class_name(element) == L"ControlCenter.VolumeMixerList") {
            auto state = CurrentUi(element);
            if (!state) return hr;
            auto weak = winrt::make_weak(element);
            auto attach = [weak](auto const&, auto const&) {
                if (g_stopping) return;
                try {
                    if (auto mixer = weak.get()) AttachMasterRow(mixer);
                } catch (...) { Wh_Log(L"Mixer attachment failed: %08X", winrt::to_hresult()); }
            };
            // Join the first layout pass, before the app rows begin animating.
            auto& observer = state->observers.emplace_back();
            observer.element = weak;
            observer.loaded = element.Loaded(attach);
            observer.loading = element.Loading(attach);
            Wh_Log(L"Observed native VolumeMixerList activation");
        }
    } catch (...) { Wh_Log(L"Mixer activation observation failed: %08X", winrt::to_hresult()); }
    return hr;
}

static bool Enabled() { return g_enabled && !g_stopping; }

// Settings can be reloaded while Windows keeps the previous page alive.
// Such a page will never pass through ActivateInstance a second time.
static void RecoverMixer(xaml::FrameworkElement const& view) noexcept {
    if (!Enabled()) return;
    try {
        auto node = DisplayBrightness::Named(view,L"MixerGroupTitle");
        while (node) {
            if (winrt::get_class_name(node) == L"ControlCenter.VolumeMixerList") {
                AttachMasterRow(node);
                return;
            }
            node = media::VisualTreeHelper::GetParent(node).try_as<xaml::FrameworkElement>();
        }
    } catch (...) { Wh_Log(L"Existing mixer attachment failed: %08X",winrt::to_hresult()); }
}

static std::atomic<bool> g_activationHookAttempted{false};

static HMODULE GetControlCenterModule() {
    auto module = GetModuleHandleW(L"ControlCenter.dll");
    return module ? module : GetModuleHandleW(L"Windows.UI.ControlCenter.dll");
}

static void HandleControlCenterModule(HMODULE module, bool applyHooks) {
    if (!module || module != GetControlCenterModule() || g_stopping ||
        g_activationHookAttempted.exchange(true)) return;
    const bool observeControls = g_isSoundOutputHost && DisplayBrightness::ObserveControls();
    try {
        std::vector<WindhawkUtils::SYMBOL_HOOK> controlCenterDllHooks;
        if (observeControls) {
            controlCenterDllHooks.emplace_back(
                std::initializer_list<std::wstring_view>{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterView,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnGotFocus(void *))"},
                &DisplayBrightness::focusOriginal, DisplayBrightness::FocusHook, true);
            controlCenterDllHooks.emplace_back(
                std::initializer_list<std::wstring_view>{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterView,struct winrt::Windows::UI::Xaml::Markup::IComponentConnector>::Connect(int,void *))"},
                &DisplayBrightness::connectOriginal, DisplayBrightness::ConnectHook, true);
        }
        if (g_disableFlyoutDismissal) {
            controlCenterDllHooks.emplace_back(
                std::initializer_list<std::wstring_view>{L"private: void __cdecl winrt::ControlCenter::ControlCenterApplication::OnDeactivated(void)"},
                &NativeFlyoutDismissal::OnDeactivatedOriginal, NativeFlyoutDismissal::OnDeactivatedHook, true);
        }
        if (!controlCenterDllHooks.empty()) {
            bool ok = WindhawkUtils::HookSymbols(module, controlCenterDllHooks.data(), controlCenterDllHooks.size());
            if (ok && applyHooks) ok = Wh_ApplyHookOperations();
            Wh_Log(L"Control Center symbol hooks: %s", ok ? L"ready" : L"unavailable");
            if (g_disableFlyoutDismissal && !NativeFlyoutDismissal::OnDeactivatedOriginal)
                Wh_Log(L"Developer native flyout dismissal is unavailable on this Windows build");
        }
    } catch (...) {
        Wh_Log(L"Control Center observation unavailable: %08X", winrt::to_hresult());
    }
    if (!g_isSoundOutputHost || !g_enabled) return;
    const HRESULT apartmentHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    const bool uninitialize = SUCCEEDED(apartmentHr);
    try {
        if (FAILED(apartmentHr) && apartmentHr != RPC_E_CHANGED_MODE)
            winrt::throw_hresult(apartmentHr);
        auto factoryFn = reinterpret_cast<HRESULT(WINAPI*)(void*,void**)>(
            GetProcAddress(module, "DllGetActivationFactory"));
        if (!factoryFn) throw winrt::hresult_error(E_NOINTERFACE);
        winrt::hstring name = L"ControlCenter.XamlMetaDataProvider";
        foundation::IActivationFactory factory{nullptr};
        winrt::check_hresult(factoryFn(winrt::get_abi(name), winrt::put_abi(factory)));
        auto provider = factory.ActivateInstance<foundation::IInspectable>()
            .as<xaml::Markup::IXamlMetadataProvider>();
        auto type = provider.GetXamlType(L"ControlCenter.VolumeMixerList");
        if (!type || !type.IsConstructible()) throw winrt::hresult_error(E_NOINTERFACE);
        // Six IInspectable methods precede twelve IXamlType getters.
        auto target = (*reinterpret_cast<void***>(winrt::get_abi(type)))[18];
        if (!WindhawkUtils::SetFunctionHook(reinterpret_cast<ActivateType_t>(target),
                                           ActivateType_Hook, &ActivateType_Original) ||
            (applyHooks && !Wh_ApplyHookOperations()))
            throw winrt::hresult_error(E_FAIL);
        Wh_Log(L"Hooked native mixer XAML activation at %p", target);
    } catch (...) {
        Wh_Log(L"Mixer activation hook unavailable: %08X", winrt::to_hresult());
    }
    if (uninitialize) CoUninitialize();
}

BOOL Init() {
    LoadSettings();
    if (!DisplayBrightness::ObserveControls() && !g_disableFlyoutDismissal) return FALSE;
    Wh_Log(L"Waiting for ControlCenter module load notification");
    HandleControlCenterModule(GetControlCenterModule(), false);
    return TRUE;
}

void AfterInit() {
    // Close the race between the initial lookup and enabling the loader hook.
    HandleControlCenterModule(GetControlCenterModule(), true);
}


void Uninit() {
    g_stopping = true;
    DisplayBrightness::Uninit();
    // This is independent of every XAML dispatcher, including dead ones.
    // Join guarantees all endpoint/volume registrations have been removed
    // and the service can no longer queue a UI notification.
    StopAudioService();
    std::vector<std::shared_ptr<UiState>> states;
    {
        std::lock_guard lock(g_uiMutex);
        if (g_uiStates) states = std::move(*g_uiStates);
        g_uiStates.reset();
    }
    for (auto const& state : states) {
        auto retained = std::make_shared<std::atomic<bool>>(false);
        try {
            const bool cleaned = state->dispatcher.TryRunAsync(CoreDispatcherPriority::Low,
                [state, retained] {
                    for (auto const& observer : state->observers) {
                        try {
                            if (auto element = observer.element.get()) {
                                if (observer.loading) element.Loading(observer.loading);
                                if (observer.loaded) element.Loaded(observer.loaded);
                            }
                        } catch (...) {
                            *retained = true;
                            Wh_Log(L"Mixer observer cleanup failed: %08X", winrt::to_hresult());
                        }
                    }
                    state->observers.clear();
                    for (auto it = state->rows.begin(); it != state->rows.end();) {
                        if ((*it)->Remove()) {
                            it = state->rows.erase(it);
                        } else {
                            *retained = true;
                            ++it;
                        }
                    }
                }).get();
            if (!cleaned) *retained = true;
        } catch (...) {
            *retained = true;
            Wh_Log(L"Master volume UI cleanup unavailable: %08X", winrt::to_hresult());
        }
        // Always attempt the barrier, even when a row's cleanup failed.
        // No producer can queue more work after StopAudioService has joined.
        try {
            if (!state->dispatcher.TryRunAsync(CoreDispatcherPriority::Low, [] {}).get())
                *retained = true;
        } catch (...) {
            *retained = true;
            Wh_Log(L"Master volume UI drain unavailable: %08X", winrt::to_hresult());
        }
        if (*retained) {
            // Only XAML references remain here. A dead dispatcher cannot run
            // its events; all Core Audio callbacks were removed above.
            // Keep affine references until process exit without pinning code.
            (void)new std::shared_ptr<UiState>(state);
            Wh_Log(L"Retained unreachable XAML state; mod remains unloadable");
        }
    }
}


} // namespace SoundOutputMasterVolume


static HMODULE GetTaskbarViewModuleHandle() {
    auto module = GetModuleHandleW(L"Taskbar.View.dll");
    return module ? module : GetModuleHandleW(L"ExplorerExtensions.dll");
}

static void HandleRelevantModuleLoaded(HMODULE module) {
    if (!module || g_unloading) return;
    if (g_isSoundOutputHost) {
        if (SoundOutputMasterVolume::g_activationHookAttempted.load()) return;
        if (module == SoundOutputMasterVolume::GetControlCenterModule())
            SoundOutputMasterVolume::HandleControlCenterModule(module, true);
    } else {
        if (g_disableFlyoutDismissal && !SoundOutputMasterVolume::g_activationHookAttempted.load() &&
            module == SoundOutputMasterVolume::GetControlCenterModule())
            SoundOutputMasterVolume::HandleControlCenterModule(module, true);
        if (g_nativeTooltipResolutionAttempted.load()) return;
        if (module == GetTaskbarViewModuleHandle()) ResolveNativeTooltipPlacement(module);
    }
}

using ModuleLoad_t = decltype(&LoadLibraryExW);
static ModuleLoad_t g_moduleLoadOriginal = nullptr;
static HMODULE WINAPI ModuleLoadHook(LPCWSTR name, HANDLE file, DWORD flags) {
    auto module = g_moduleLoadOriginal(name, file, flags);
    if (module) HandleRelevantModuleLoaded(module);
    return module;
}

static bool HookModuleLoading() {
    auto kernelbase = GetModuleHandleW(L"kernelbase.dll");
    auto target = kernelbase ? reinterpret_cast<ModuleLoad_t>(
        GetProcAddress(kernelbase, "LoadLibraryExW")) : nullptr;
    return target && WindhawkUtils::SetFunctionHook(target, ModuleLoadHook, &g_moduleLoadOriginal);
}

static std::atomic<bool> g_explorerInitialized{false};
static HANDLE g_taskbarStartupStop = nullptr;
static HANDLE g_taskbarStartupThread = nullptr;
static constexpr UINT kTaskbarCreatedMessage = WM_APP + 1;

static bool InitializeXamlTaskbar(bool applyHooks) {
    if (g_unloading ||
        DetectTaskbarKind(FindCurrentProcessTaskbarWnd()) != TaskbarKind::Xaml)
        return false;
    // Loading taskbar.dll can change a legacy taskbar's appearance by itself.
    // No taskbar module loads or symbol resolution precede positive detection.
    if (!HookTaskbarDllSymbols() || !HookModuleLoading()) return false;
    if (applyHooks && !Wh_ApplyHookOperations()) return false;
    ResolveNativeTooltipPlacement(GetTaskbarViewModuleHandle());
    g_explorerInitialized = true;
    ResolveFlyoutUrisAsync();
    Wh_Log(L"Confirmed XAML taskbar; Explorer hooks initialized.");
    return true;
}

static void CALLBACK TaskbarCreatedEvent(HWINEVENTHOOK, DWORD, HWND hwnd,
                                         LONG objectId, LONG childId,
                                         DWORD, DWORD) {
    if (g_unloading || objectId != OBJID_WINDOW || childId != CHILDID_SELF)
        return;
    wchar_t className[64]{};
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) return;
    if (_wcsicmp(className, L"Shell_TrayWnd") == 0 ||
        _wcsicmp(className,
                 L"Windows.UI.Composition.DesktopWindowContentBridge") == 0)
        PostThreadMessageW(GetCurrentThreadId(), kTaskbarCreatedMessage, 0, 0);
}

static DWORD WINAPI WaitForXamlTaskbar(void*) {
    // OUTOFCONTEXT notifications run on this thread and are removed here
    // before it exits. The stop event also wakes an otherwise idle message loop.
    MSG message{};
    PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE);
    auto hook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW,
        nullptr, TaskbarCreatedEvent, GetCurrentProcessId(), 0,
        WINEVENT_OUTOFCONTEXT);
    if (!hook) {
        Wh_Log(L"Taskbar startup notification registration failed: %lu",
               GetLastError());
        return 0;
    }

    // Probe after subscribing to cover creation during notification setup.
    bool probe = true;
    while (!g_unloading) {
        if (probe &&
            DetectTaskbarKind(FindCurrentProcessTaskbarWnd()) == TaskbarKind::Xaml) {
            try {
                if (InitializeXamlTaskbar(true)) {

                    ApplyFromTaskbarThread();
                }
            } catch (...) {
                Wh_Log(L"Deferred taskbar initialization failed: 0x%08X",
                       winrt::to_hresult());
            }
            break;
        }
        probe = false;
        DWORD wait = MsgWaitForMultipleObjects(1, &g_taskbarStartupStop,
                                               FALSE, INFINITE, QS_ALLINPUT);
        if (wait != WAIT_OBJECT_0 + 1) break;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == kTaskbarCreatedMessage) probe = true;
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    UnhookWinEvent(hook);
    return 0;
}

static void StopTaskbarStartupWatcher() {
    if (g_taskbarStartupStop) SetEvent(g_taskbarStartupStop);
    if (g_taskbarStartupThread) {
        WaitForSingleObject(g_taskbarStartupThread, INFINITE);
        CloseHandle(g_taskbarStartupThread);
        g_taskbarStartupThread = nullptr;
    }
    if (g_taskbarStartupStop) {
        CloseHandle(g_taskbarStartupStop);
        g_taskbarStartupStop = nullptr;
    }
}

BOOL Wh_ModInit() {
    wchar_t processPath[MAX_PATH]{};
    GetModuleFileNameW(nullptr, processPath, ARRAYSIZE(processPath));
    const wchar_t* processName = wcsrchr(processPath, L'\\');
    processName = processName ? processName + 1 : processPath;
    g_isSoundOutputHost = _wcsicmp(processName, L"explorer.exe") != 0;
    if (g_isSoundOutputHost) {
        if (!SoundOutputMasterVolume::Init()) return FALSE;
        return HookModuleLoading();
    }
    if (DetectTaskbarKind(FindCurrentProcessTaskbarWnd()) == TaskbarKind::Legacy) {
        Wh_Log(L"Legacy Win32 taskbar detected; skipping Explorer initialization.");
        return FALSE;
    }
    LoadSettings();
    if (g_disableFlyoutDismissal)
        SoundOutputMasterVolume::HandleControlCenterModule(SoundOutputMasterVolume::GetControlCenterModule(), false);

    if (DetectTaskbarKind(FindCurrentProcessTaskbarWnd()) == TaskbarKind::Xaml) {
        if (!InitializeXamlTaskbar(false)) return FALSE;
    } else {
        g_taskbarStartupStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!g_taskbarStartupStop) return FALSE;
        Wh_Log(L"Waiting for a confirmed XAML taskbar before initialization.");
    }

    Wh_Log(L"Separate Quick Settings Tray Icons XAML loaded.");
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_isSoundOutputHost) { SoundOutputMasterVolume::AfterInit(); return; }
    if (!g_explorerInitialized) {
        g_taskbarStartupThread =
            CreateThread(nullptr, 0, WaitForXamlTaskbar, nullptr, 0, nullptr);
        if (!g_taskbarStartupThread) {
            Wh_Log(L"Taskbar startup watcher creation failed: %lu", GetLastError());
            StopTaskbarStartupWatcher();
        }
        return;
    }

    // Also handle a module loaded during initialization, before hooks applied.
    HandleRelevantModuleLoaded(GetTaskbarViewModuleHandle());
    ApplyFromTaskbarThread();
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = FALSE;
    if (g_isSoundOutputHost) { *reload = SoundOutputMasterVolume::NeedsReload(); return TRUE; }
    if (!g_explorerInitialized) {
        LoadSettings();
        return TRUE;
    }
    if (HWND currentTaskbar = FindCurrentProcessTaskbarWnd())
        g_taskbarWnd = currentTaskbar;
    if (g_taskbarWnd &&
        DetectTaskbarKind(g_taskbarWnd) != TaskbarKind::Legacy &&
        RunFromWindowThread(g_taskbarWnd, ReloadSettingsAndReapplyProc, nullptr))
        return TRUE;

    // Explorer can briefly have no taskbar during a rebuild. Preserve the new
    // values so the next TrayUI::StartTaskbar injection uses them.
    LoadSettings();
    if (HasTrayHotkeys()) StartTrayHotkeys(); else StopTrayHotkeys();
    return TRUE;
}

void Wh_ModUninit() {
    if (g_isSoundOutputHost) {
        g_unloading=true;
        SoundOutputMasterVolume::Uninit();
        WaitForOwnedWorkers();
        ClearTrayLocalization();
        return;
    }
    g_unloading = true;


    ClearTrayLocalization();
    StopTrayHotkeys();
    StopTaskbarStartupWatcher();
    DisplayBrightness::StopWorker();
    if (!g_explorerInitialized) return;
    // This can wait for network/audio RPC, so do it on Windhawk's unload
    // thread before any XAML cleanup is marshalled to Explorer's UI thread.
    StopStatusEvents();
    TakeAudioWork();
    if (HWND currentTaskbar = FindCurrentProcessTaskbarWnd())
        g_taskbarWnd = currentTaskbar;
    bool removed = false;
    if (g_taskbarWnd) {
        removed = RunFromWindowThread(g_taskbarWnd, RemoveXamlButtonsProc, nullptr);
    }
    if (!removed) {
        // XAML must remain on its owner thread, but native resources cannot
        // survive merely because Shell_TrayWnd is temporarily unavailable.
        HWND refresh = nullptr;
        AcquireSRWLockShared(&g_refreshLock);
        refresh = g_refreshWindow;
        ReleaseSRWLockShared(&g_refreshLock);
        if (refresh && IsWindow(refresh)) {
            removed = SendMessageW(refresh, kDestroyRefreshWindowMessage,
                                   0, 0) == 1;
        }
        if (!removed) {
            // No owner window remains to marshal through. This is best effort
            // only; thread-affine objects cannot be cleaned up here reliably.
            Wh_Log(L"Owner-thread teardown unavailable; attempting final cleanup.");
            RemoveXamlButtons();
        }
    }
    WaitForOwnedWorkers();
    AcquireSRWLockExclusive(&g_embeddedBatteryDataLock);
    g_embeddedBatteryData=EmbeddedBatteryData{};
    ReleaseSRWLockExclusive(&g_embeddedBatteryDataLock);


    if (g_batterySettingsModule) {
        FreeLibrary(g_batterySettingsModule);
        g_batterySettingsModule = nullptr;
    }
    if (g_powerProfileModule) {
        FreeLibrary(g_powerProfileModule);
        g_powerProfileModule = nullptr;
    }
}

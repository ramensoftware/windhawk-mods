// ==WindhawkMod==
// @id              windhawk-mawaqit
// @name            Mawaqit Prayer Clock
// @description     Mawaqit prayer clock with live countdown, multi-monitor taskbar support, prayer schedule popup, and customizable themes.
// @version         0.9.1
// @author          HHeitlager
// @github          https://github.com/hheitlager
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32 -luuid -lgdi32 -lgdiplus -lwinhttp -lwindowsapp -ladvapi32 -luser32 -lcomctl32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*

# Mawaqit Prayer Clock

## Bring your daily prayer times to the Windows 11 taskbar.
See the next prayer and a live countdown, then click the clock to open the prayer schedule.

## Features
- Browse yesterday, today, and tomorrow, with Gregorian and Hijri dates and mosque-published Iqamah times where available.
- Mark prayers as completed locally. The clock can show **Now** and an optional **Time passed** reminder for an unmarked prayer.
- Enable optional Windows prayer notifications and mute individual prayers from the schedule. Notifications are off by default.
- Customize colors, icons, popup animations, and placement on primary and secondary taskbars.
- Use the mod’s interface in English, Arabic, Dutch, French, German, or Turkish.

## Screenshots
Choose a style that matches your Windows desktop.

| Windows / System | Catppuccin Mocha |
|:---:|:---:|
| ![Windows](https://raw.githubusercontent.com/hheitlager/windhawk-mawaqit/main/screenshots/Mawaqit-Windows-System-Default-v090.png) | ![Catppuccin](https://raw.githubusercontent.com/hheitlager/windhawk-mawaqit/main/screenshots/Mawaqit-Catppuccin-Mocha-v090.png) |

| Prayer Tracker | Custom Settings Window |
|:---:|:---:|
| ![Catppuccin](https://raw.githubusercontent.com/hheitlager/windhawk-mawaqit/main/screenshots/Mawaqit-Tracker-and-Bells-v090.gif) | ![Emberveil](https://raw.githubusercontent.com/hheitlager/windhawk-mawaqit/main/screenshots/Mawaqit-Custom-Settings-v090.gif) |

## Desktop Integration
See how Mawaqit Prayer Clock looks on a customized Windows 11 desktop.

![Desktop](https://raw.githubusercontent.com/hheitlager/windhawk-mawaqit/main/screenshots/My-Desktop-v090.png)

## Getting Started
**1. Find your mosque**
Open your mosque’s page on [Mawaqit](https://mawaqit.net/) or [Google search for a Mawaqit mosque near you](https://www.google.com/search?q=mawaqit+mosque+near+me) and copy its full URL or mosque ID.

![Where to find the mosque ID](https://raw.githubusercontent.com/hheitlager/windhawk-mawaqit/main/screenshots/Mawaqit-Mosque-Identifier.png)

**2. Configure your mosque**
Right-click the taskbar clock, choose **Settings**, and enter the mosque in **Quick setup**. If the clock is not visible yet, use the mod’s **Settings** tab in Windhawk.

**3. Make it yours**
Changes to the clock and popup apply while Settings is open. Choose **Save to Windhawk** to keep your changes, including the selected display language. Windows may ask for administrator approval. Closing Settings without saving discards the unsaved changes. On portable installs without windhawk-cli, use **Copy settings** and import the JSON in Windhawk.

**You're ready!**

## Good to Know
- **Windows 11 only.** Supports primary and secondary monitors.
- **Internet access.** The mod fetches your selected mosque’s page from mawaqit.net over HTTPS and caches the schedule locally. It fetches when the cache is missing or stale, at the refresh interval (weekly by default), when mosque or schedule settings change, and when you choose **Refresh prayer times**. Mawaqit receives the mosque identifier and can see your IP address.
- **Windows notifications.** Mawaqit temporarily registers a separate sender for prayer alerts and tests, and restores it at startup if notifications are enabled or the sender was registered before. The mod removes the registration on unload, and Windows discards it at sign-out.
- **No account required.** Simply select your mosque.
- **Mosque-specific schedules.** Prayer times reflect the schedule and adjustments published by your selected mosque.

## Upgrading
If you saved settings locally in v0.9.0, they remain active. Use **Save to Windhawk** to move them into Windhawk settings. Windows treats the renamed prayer notification sender as new, so you may need to reapply its notification preferences.

Settings keys and defaults are retained from v0.8.0. If you are upgrading from v0.7.1, back up your settings first: the v0.8.0 redesign retained the mosque identifier, selected theme, and taskbar position. Reapply your other preferences manually.

## Credits and Acknowledgements
- Mawaqit Prayer Clock is an independent, open-source community project built for [Windhawk](https://windhawk.net).
- Special thanks to the Windhawk community and the developers whose work helped inspire this mod, including the contributors to [Taskbar Folder Menus](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-folder-menus.wh.cpp).
- Additional acknowledgements and third-party license information can be found in the project's [GitHub repository](https://github.com/hheitlager/windhawk-mawaqit).

## License
MIT License.

## Disclaimer
This is an unofficial community project and is not affiliated with or endorsed by Mawaqit.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- General:
  - Mosque: al-haram-makkah-saudi-arabia
    $name: Mawaqit mosque identifier or URL
    $description: '(Default: al-haram-makkah-saudi-arabia)'
  - Theme: system
    $name: Theme
    $options:
    - system: Windows / System
    - monochrome: Monochrome
    - traditional: Traditional Islamic
    - catppuccin: Catppuccin Mocha
    - catppuccin-latte: Catppuccin Latte
    - emberveil: Emberveil
    - emberveil-midnight: Emberveil Midnight
    - emberveil-daybreak: Emberveil Daybreak
    - emerald-mosque: Emerald Mosque
    - dracula: Dracula
    - dracula-light: Dracula Light
    - nord: Nord
    - nord-light: Nord Light
    - gruvbox: Gruvbox Dark
    - gruvbox-light: Gruvbox Light
    - tokyo-night: Tokyo Night
    - tokyo-night-day: Tokyo Night Day
    - solarized-dark: Solarized Dark
    - solarized-light: Solarized Light
    - rose-pine: Rosé Pine
    - everforest: Everforest
    - synthwave-84: SynthWave '84
    - flexoki: Flexoki
    - kanagawa: Kanagawa
    - ayu: Ayu
    - one-dark: One Dark
    - custom: Custom
    $description: '(Default: Windows / System)'
  - AutomaticTheme: false
    $name: Automatic light/dark theme
    $description: 'Switch between matching light and dark variants automatically when available. (Default: Off)'
  - Position: before-tray
    $name: Taskbar position
    $description: 'Choose where the clock appears on the taskbar. Dynamic center moves aside for applications and hides when there is no room. (Default:
      Before system tray)'
    $options:
    - before-tray: Before system tray
    - after-tray: After tray icons
    - before-start: Before Windows start
    - before-icons: Before taskbar icons
    - after-icons: After taskbar icons
    - center: Dynamic center (experimental)
  - DisplayLanguage: system
    $name: Display language
    $description: 'Language for the custom settings and prayer interface. (Default: Follow Windows)'
    $options:
    - system: Follow Windows
    - en: English
    - nl: Nederlands
    - tr: Türkçe
    - fr: Français
    - de: Deutsch
    - ar: العربية
  - TimeFormat: 24h
    $name: Time format
    $options:
    - 24h: 24-hour
    - 12h: 12-hour
    $description: 'Choose how scheduled prayer times appear in the pill and popup. Countdowns and Iqamah offsets are unaffected. (Default: 24-hour)'
  - ShowAmPm: true
    $name: Show AM/PM
    $description: 'Show AM or PM after clock times when using 12-hour format. (Default: On)'
- TaskbarPill:
  - Monitors:
    - ShowPrimaryMonitor: true
      $name: Show clock on primary monitor
      $description: 'Display the clock on your main taskbar. (Default: On)'
    - ShowSecondaryMonitors: false
      $name: Show clock on secondary monitors
      $description: 'Also show the clock on taskbars on your other monitors. (Default: Off)'
  - Layout:
    - Style: floating
      $name: Pill layout
      $options:
      - floating: Floating pill
      - attached: Attached to taskbar
      $description: 'Floating creates a separate rounded pill; Attached blends the clock into the taskbar. (Default: Floating pill)'
    - Width: 0
      $name: Pill width
      $description: 'Set to 0 to size the clock automatically for its text, font size and padding; or choose a fixed width of 190–400 px. (Default:
        0)'
    - Height: 0
      $name: Pill height
      $description: 'Set to 0 to adjust automatically to the taskbar, or choose a height between 1 and 100 px. (Default: 0)'
    - Margins: "0, 0, 0, 0"
      $name: Margin (left, top, right, bottom)
      $description: 'Move the clock left, right, up, or down (−100 to 100 px per side). (Default: 0, 0, 0, 0)'
    - Padding: "0, 0, 0, 0"
      $name: Padding (left, top, right, bottom)
      $description: 'Adjust the space between the clock edges and its text (0–100 px per side). (Default: 0, 0, 0, 0)'
  - Content:
    - ShowNextPrayer: name
      $name: Show next prayer
      $options:
      - none: None
      - name: Name
      - icon: Icon
      - both: Name and icon
      $description: 'Choose how to show the next prayer. None hides its name, icon, and time; countdown and date controls remain independent. (Default: Name)'
    - ShowNextPrayerTime: true
      $name: Show next prayer time
      $description: 'Show the scheduled time beside the next prayer name or icon on the taskbar. Countdown and popup times are unaffected. (Default: On)'
    - NextPrayerIconStyle: prayer-period
      $name: Next prayer icon style
      $options:
      - prayer-period: Prayer period
      - mosque: Mosque
      - grand-mosque: Grand mosque
      - dua: Open hands (Du’a)
      - crescent-star: Crescent and star
      - clock: Clock
      - celestial: Celestial (preview)
      $description: 'Choose a prayer-specific or fixed icon. Applies when Show next prayer includes an icon. (Default: Prayer period)'
    - ShowCountdown: true
      $name: Show countdown
      $description: 'Show the time remaining until the next prayer. (Default: On)'
    - ShowIqamahTime: true
      $name: Show Iqamah time
      $description: 'Show the mosque''s Iqamah delay (+N minutes) next to the countdown and each prayer in the popup. (Default: On)'
    - ShowFajrWindowCountdown: false
      $name: Show Shuruq and Imsak
      $description: 'Include Shuruq (sunrise) and, when provided by your mosque, Imsak in the popup schedule. After Fajr begins, the countdown
        shows the time remaining until Shuruq. Imsak is informational and does not start a prayer countdown. Disabled by default. (Default: Off)'
    - HijriDate: "off"
      $name: Hijri date in pill
      $options:
      - "off": Off
      - numeric: Numeric
      - full: Full
      $description: 'Show the Islamic date in the pill, as numbers or full text. (Default: Off)'
  - Typography:
    - FontWeight: normal
      $name: Font weight
      $description: 'Choose the text weight. (Default: Normal)'
      $options:
      - normal: Normal
      - medium: Medium
      - semibold: Semi-bold
      - bold: Bold
    - FontSize: 15
      $name: Font size
      $description: 'Adjust the clock''s text size (10–24 px). This does not affect the popup. (Default: 15)'
    - IqamahFontScale: 80
      $name: Iqamah font scale (%)
      $description: 'Size of the Iqamah suffix relative to the pill font (50–100%, default 80%). (Default: 80)'
    - TextShadow: false
      $name: Pill text shadow
      $description: 'Add a subtle dark shadow behind the pill text for readability on transparent or blurred taskbars. Does not affect the popup.
        (Default: Off)'
  - Appearance:
    - BackgroundStyle: solid
      $name: Background style
      $description: 'Choose the clock background material. Blur and Acrylic are experimental and depend on Windows composition support. (Default:
        Solid)'
      $options:
      - solid: Solid
      - transparent: Transparent
      - blur: Blur (experimental)
      - acrylic: Acrylic (experimental)
    - BackgroundOpacity: 100
      $name: Background opacity (%)
      $description: 'Pill background opacity from 0 (fully transparent) to 100 (opaque). Transparent keeps the pill transparent but uses a subtle
        acrylic-tinted popup for readability. Blur and Acrylic may interpret opacity differently. (Default: 100)'
    - CornerRadius: 13
      $name: Corner radius
      $description: 'Choose how rounded the clock''s corners appear (0–30 px). Set to 0 for square corners; higher values create rounder corners.
        (Default: 13)'
    - ShowBorder: false
      $name: Show pill border
      $description: 'Draw a border using the theme countdown accent (or the custom border color). Attached layout shows only the left and right edges. (Default: Off)'
    - BorderOpacity: 20
      $name: Border opacity (%)
      $description: 'Set the pill border opacity from 0 (invisible) to 100 (opaque). Applies to theme and custom border colors in both layouts when Show pill border is enabled. (Default: 20)'
  $name: Taskbar pill
- Popup:
  - Behavior:
    - Enabled: true
      $name: Show popup
      $description: 'Show the daily prayer schedule when you interact with the clock. (Default: On)'
    - PrayerNotifications: false
      $name: Prayer notifications
      $description: 'Show a Windows notification at prayer time. The bells in the prayer schedule control each prayer separately. (Default: Off)'
    - PrayerTracker: true
      $name: Prayer tracker
      $description: 'Mark prayers locally and show a Time passed reminder after Now ends. Turning this off keeps saved marks. (Default: On)'
    - MinimumNowMinutes: 5
      $name: Minimum Now duration (minutes)
      $description: 'Show Now for at least this long after adhan, or until iqamah if it is later. Set to 0 to use only the iqamah window. (Default: 5)'
    - PassedReminderMinutes: 30
      $name: Time passed reminder duration (minutes)
      $description: 'After Now ends, remind you to mark the prayer if the tracker is on. Set to 0 for Off. The next prayer always takes priority. (Default: 30)'
    - OpenOnHover: true
      $name: Open popup when hovering over clock
      $description: 'Open without clicking. The popup closes after the cursor leaves both clock and popup. (Default: On)'
    - AutoCloseSeconds: 5
      $name: Popup auto-close (seconds, 0 = disabled)
      $description: 'Close after the pointer stays outside the pill and popup for 1–300 seconds. Set to 0 to disable. Hover-opened popups may close sooner using the hover close delay. (Default: 5)'
    - HoverOpenDelayMs: 500
      $name: Hover open delay (ms)
      $description: 'Wait before opening the popup while hovering (0–5000 ms). Moving away or pressing a mouse button cancels the pending open. (Default: 500)'
    - HoverCloseDelayMs: 500
      $name: Hover close delay (ms)
      $description: 'Delay after leaving the clock and popup (0–5000 ms). (Default: 500)'
    - Animation: reveal-settle
      $name: Popup animation
      $options:
      - slide: Slide
      - reveal: Reveal
      - reveal-settle: Reveal & Settle
      - fade: Fade
      - scale-fade: Scale & Fade
      - soft-spring: Soft Spring
      $description: 'Choose how the popup opens and closes. Animations follow the taskbar edge. Windows animation settings are respected. (Default: Reveal & Settle)'
  - Layout:
    - Placement: floating
      $name: Popup placement
      $options:
      - floating: Floating
      - attached: Attached to pill
      $description: 'Floating shows a separate popup; Attached visually connects it to the pill. (Default: Floating)'
    - AttachedCornerStyle: adaptive
      $name: Attached corner style
      $options:
      - adaptive: Adaptive
      - rounded: Rounded
      - square: Square
      $description: 'When attached, Adaptive adjusts the shared corners; Rounded keeps them curved; Square makes them straight. (Default: Adaptive)'
    - ScalePercent: 100
      $name: Popup scale (%)
      $description: 'Scale the entire popup, including its text, icons and spacing. 100% uses the normal size. (Default: 100)'
  - Content:
    - ShowPrayerIcons: true
      $name: Show prayer icons
      $description: 'Show an icon beside each prayer in the schedule. (Default: On)'
    - PrayerIconStyle: prayer-period
      $name: Schedule icon style
      $options:
      - prayer-period: Prayer period
      - celestial: Celestial (preview)
      - clock: Clock
    - HighlightNextPrayer: true
      $name: Highlight next prayer
      $description: 'Use the theme accent to make the upcoming prayer easier to spot. (Default: On)'
    - ShowNextPrayerBorder: true
      $name: Border around next prayer
      $description: 'Draw a border around the upcoming prayer row. (Default: On)'
    - HighlightOpacity: 20
      $name: Highlight opacity (%)
      $description: 'Control how strong the upcoming prayer highlight appears (0–100%). (Default: 20)'
    - BoldNextPrayer: true
      $name: Bold next prayer
      $description: 'Make the upcoming prayer stand out with bold text. (Default: On)'
    - HijriDate: full
      $name: Hijri date in popup
      $options:
      - "off": Off
      - numeric: Numeric
      - full: Full
      $description: 'Show the Islamic date in the popup, as numbers or full text. (Default: Full)'
  - Appearance:
    - BackgroundStyle: follow-pill
      $name: Popup background material
      $description: 'Choose the popup material independently of the taskbar pill. Follow pill preserves the previous behavior. (Default: Follow
        pill)'
      $options:
      - follow-pill: Follow pill
      - solid: Solid
      - transparent: Transparent
      - blur: Blur (experimental)
      - acrylic: Acrylic (experimental)
    - BackgroundOpacity: -1
      $name: Background opacity (%)
      $description: '-1 follows the pill opacity (legacy behavior); 0–100 sets the popup independently. For Transparent, Blur and Acrylic this
        controls the backdrop tint strength. (Default: -1)'
    - ShowBorder: true
      $name: Show popup border
      $description: 'Draw an outline around the popup. (Default: On)'
    - FooterCountdownFormat: compact
      $name: Footer countdown format
      $description: 'Choose how the popup footer writes the countdown. Does not affect the taskbar pill. (Default: Compact)'
      $options:
      - compact: Compact
      - short-units: Short units
      - full-words: Full words
    - ShowSeparators: true
      $name: Show popup separators
      $description: 'Add subtle dividing lines between sections of the popup. (Default: On)'
  - Typography:
    - FontSize: 15
      $name: Font size
      $description: 'Set the popup base text size (10–24 px). Larger text expands the popup layout. Popup scale still zooms the entire popup. (Default: 15)'
    - FontWeight: normal
      $name: Font weight
      $description: 'Choose the text weight. (Default: Normal)'
      $options:
      - normal: Normal
      - medium: Medium
      - semibold: Semi-bold
      - bold: Bold
    - TextShadow: false
      $name: Popup text shadow
      $description: 'Add a subtle shadow to popup text for extra contrast. (Default: Off)'
- ThemeColorOverrides:
  - Pill:
    - Background: ''
      $name: Pill background
      $description: 'Leave empty to use the theme background. (Default: Empty)'
    - Border: ''
      $name: Pill border
      $description: 'Leave empty to use the countdown accent. (Default: Empty)'
    - Icon: ''
      $name: Pill icon
      $description: 'Leave empty to use the resolved prayer text color. (Default: Empty)'
    - Text: ''
      $name: Pill prayer text
      $description: 'Leave empty to use the theme text color. (Default: Empty)'
    - Countdown: ''
      $name: Pill countdown
      $description: 'Leave empty to use the theme countdown accent. (Default: Empty)'
    - Iqamah: ''
      $name: Pill Iqamah
      $description: 'Leave empty to use the theme secondary accent when available, otherwise the countdown color. (Default: Empty)'
    - HijriDate: ''
      $name: Pill Hijri date
      $description: 'Leave empty to use the resolved prayer text color. (Default: Empty)'
    - Separator: ''
      $name: Pill separator
      $description: 'Shown only with the Custom theme. Leave empty to use its separator color. (Default: Empty)'
  - Popup:
    - Background: ''
      $name: Popup background
      $description: 'Leave empty to use the theme background. (Default: Empty)'
    - Border: ''
      $name: Popup border
      $description: 'Leave empty to use the theme border color. (Default: Empty)'
    - MosqueName: ''
      $name: Mosque name
      $description: 'Leave empty to use the resolved popup main text color. (Default: Empty)'
    - HijriDate: ''
      $name: Popup Hijri date
      $description: 'Leave empty to use the resolved popup secondary text color. (Default: Empty)'
    - Icon: ''
      $name: Prayer icons
      $description: 'Leave empty to use each prayer row text color, including the highlighted row. (Default: Empty)'
    - Text: ''
      $name: Popup main text
      $description: 'Leave empty to use the theme text color. (Default: Empty)'
    - Muted: ''
      $name: Popup secondary text
      $description: 'Leave empty to use the theme secondary text color. (Default: Empty)'
    - Iqamah: ''
      $name: Popup Iqamah
      $description: 'Leave empty to use the resolved popup secondary text color. (Default: Empty)'
    - Rule: ''
      $name: Popup dividers
      $description: 'Leave empty to use the theme divider color. (Default: Empty)'
    - NextPrayerBackground: ''
      $name: Next prayer highlight background
      $description: 'Leave empty to use the existing theme highlight accent. (Default: Empty)'
    - NextPrayerBorder: ''
      $name: Next prayer highlight border
      $description: 'Leave empty to use the resolved next prayer highlight background color. (Default: Empty)'
    - NextPrayerText: ''
      $name: Next prayer highlight text
      $description: 'Leave empty to use the existing theme highlighted row text color; icons follow unless separately overridden. (Default: Empty)'
    - Footer: ''
      $name: Popup footer
      $description: 'Leave empty to use the theme footer color. (Default: Empty)'
  $name: Theme color overrides
  $description: 'Accepts #RRGGBB or RRGGBB (for example, #FFBC5E or FFBC5E). Leave a field empty to inherit its existing color.'
- Advanced:
  - RefreshHours: 168
    $name: Refresh interval (hours)
    $description: 'Choose how often to update the prayer schedule from Mawaqit (1–720 hours). Examples: 24 = daily, 168 = weekly, 720 = every 30 days. (Default: 168)'
*/
// ==/WindhawkModSettings==

#include <initializer_list>
#include <windows.h>
#include <commctrl.h>
#include <utility>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <propsys.h>
#include <gdiplus.h>
#include <dwmapi.h>
#undef GetCurrentTime
#include <unknwn.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Data.Xml.Dom.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <chrono>
#include <functional>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <windhawk_utils.h>
#include <atomic>
#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include <cstdint>
#include <winhttp.h>
#include <map>
#include <mutex>
#include <string_view>
#include <cstring>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <vector>
#include <ctime>
#include <cwchar>
#include <iterator>
#include <cstdlib>
#include <cstring>
#include <cstdio>

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Media;

namespace folder_menus_slot_lease
{

using winrt::Windows::UI::Xaml::FrameworkElement;
using winrt::Windows::UI::Xaml::GridUnitType;
using winrt::Windows::UI::Xaml::Controls::ColumnDefinition;
using winrt::Windows::UI::Xaml::Controls::Grid;
using winrt::Windows::UI::Xaml::Controls::Panel;
using winrt::Windows::UI::Xaml::Controls::StackPanel;

enum class Anchor
{
    BeforeIcons,
    BeforeShowDesktop,
};

// Which layout contract the live tray panel follows.
enum class Kind
{
    Unsupported, // some other Panel: do not guess its layout semantics.
    Columns,     // Grid. A slot is a column index.
    Order,       // StackPanel. A slot is a child index.
};

struct Lease
{
    std::wstring markerName;
    int slot = -1;
    Kind kind = Kind::Unsupported;
    bool createdBaseColumn = false;
};

inline Kind Classify(FrameworkElement const &parent)
{
    if (!parent)
        return Kind::Unsupported;
    if (parent.try_as<Grid>())
        return Kind::Columns;
    if (parent.try_as<StackPanel>())
        return Kind::Order;
    return Kind::Unsupported;
}

// Class name of an unexpected panel, so a mod can log what it actually got
// instead of reporting a bare "not found" for an element that is right there.
inline std::wstring ClassName(FrameworkElement const &element)
{
    if (!element)
        return L"(null)";
    try
    {
        return std::wstring(winrt::get_class_name(element));
    }
    catch (...)
    {
        return L"(unknown)";
    }
}

// Named direct children, for logging when an anchor cannot be resolved. A tray
// restructure shows up here as missing or renamed names, which is the one thing
// a user's debug log otherwise cannot tell us.
inline std::wstring DescribeChildren(Panel const &parent)
{
    if (!parent)
        return L"(none)";
    std::wstring names;
    try
    {
        for (auto const &child : parent.Children())
        {
            auto element = child.try_as<FrameworkElement>();
            if (!element || element.Name().empty())
                continue;
            if (!names.empty())
                names += L", ";
            names += element.Name();
        }
    }
    catch (...)
    {
        return L"(unreadable)";
    }
    return names.empty() ? L"(no named children)" : names;
}

inline FrameworkElement FindDirectChild(Panel const &parent, wchar_t const *name)
{
    if (!parent || !name)
        return nullptr;
    for (auto const &child : parent.Children())
    {
        auto element = child.try_as<FrameworkElement>();
        if (element && element.Name() == name)
            return element;
    }
    return nullptr;
}

inline int IndexOfChild(Panel const &parent, FrameworkElement const &child)
{
    if (!parent || !child)
        return -1;
    for (uint32_t i = 0; i < parent.Children().Size(); ++i)
    {
        if (parent.Children().GetAt(i).try_as<FrameworkElement>() == child)
            return static_cast<int>(i);
    }
    return -1;
}

inline bool ResolveSlot(Panel const &parent, Anchor anchor, int &slot)
{
    Kind kind = Classify(parent);
    if (kind == Kind::Unsupported)
        return false;

    if (anchor == Anchor::BeforeIcons)
    {
        slot = 0;
        return true;
    }

    wchar_t const *referenceName = nullptr;
    switch (anchor)
    {
    case Anchor::BeforeShowDesktop:
        referenceName = L"ShowDesktopStack";
        break;
    case Anchor::BeforeIcons:
        break;
    }

    auto reference = FindDirectChild(parent, referenceName);
    if (!reference)
        return false; // Never silently turn an unavailable anchor into slot 0.

    if (kind == Kind::Columns)
    {
        slot = Grid::GetColumn(reference);
        return true;
    }

    // StackPanel slots follow direct child order.
    int index = IndexOfChild(parent, reference);
    if (index < 0)
        return false;
    slot = index;
    return true;
}

inline bool Release(Panel const &parent, Lease &lease);

inline bool AcquireAt(Panel const &parent, int slot, std::wstring const &markerName, Lease &lease)
{
    Kind kind = Classify(parent);
    if (kind == Kind::Unsupported || slot < 0 || markerName.empty())
        return false;

    // A marker with this name already in the tray is either this caller's own
    // live lease — refuse, acquiring twice would strand the first slot — or a
    // leftover from an instance whose teardown never reached the UI thread.
    // Refusing the leftover would block every later apply until Explorer
    // restarts, so release it and take the slot fresh, correcting the
    // requested slot if the released one sat before it.
    if (auto stale = FindDirectChild(parent, markerName.c_str()))
    {
        if (lease.markerName == markerName)
            return false;
        int staleSlot = kind == Kind::Columns ? Grid::GetColumn(stale) : IndexOfChild(parent, stale);
        Lease leftover{markerName, staleSlot, kind};
        if (!Release(parent, leftover))
            return false;
        if (staleSlot >= 0 && staleSlot < slot)
            --slot;
    }

    Grid marker;
    marker.Name(markerName);
    marker.Width(0.0);
    marker.Height(0.0);
    marker.IsHitTestVisible(false);

    if (kind == Kind::Columns)
    {
        auto grid = parent.try_as<Grid>();
        if (!grid)
            return false;
        // A Grid without ColumnDefinitions uses one implicit full-width column.
        // Materialize that implicit column before inserting a lease column;
        // otherwise the repeater is shifted to column 1 in a ONE-column grid.
        bool createdBaseColumn = grid.ColumnDefinitions().Size() == 0;
        if (createdBaseColumn)
        {
            ColumnDefinition base;
            base.Width({1.0, GridUnitType::Star});
            grid.ColumnDefinitions().Append(base);
        }
        ColumnDefinition definition;
        definition.Width({1.0, GridUnitType::Auto});
        slot = std::min(slot, static_cast<int>(grid.ColumnDefinitions().Size()));
        if (static_cast<uint32_t>(slot) < grid.ColumnDefinitions().Size())
            grid.ColumnDefinitions().InsertAt(slot, definition);
        else
            grid.ColumnDefinitions().Append(definition);

        for (auto const &child : grid.Children())
        {
            auto element = child.try_as<FrameworkElement>();
            if (!element)
                continue;
            int start = Grid::GetColumn(element);
            int span = Grid::GetColumnSpan(element);
            if (start >= slot)
                Grid::SetColumn(element, start + 1);
            else if (start + span > slot)
                Grid::SetColumnSpan(element, span + 1);
        }

        Grid::SetColumn(marker, slot);
        grid.Children().Append(marker);
        lease.createdBaseColumn = createdBaseColumn;
    }
    else
    {
        // Order: no column is created or owned. The marker simply holds the
        // position, and PlaceChild drops the content next to it.
        uint32_t index = std::min(static_cast<uint32_t>(slot), parent.Children().Size());
        parent.Children().InsertAt(index, marker);
        slot = static_cast<int>(index);
    }

    lease = {markerName, slot, kind, lease.createdBaseColumn};
    return true;
}

// Live index of the lease marker. Other mods inject and remove siblings around
// us, so the acquire-time index is a hint, never the truth at removal time.
inline bool FindMarker(Panel const &parent, Lease const &lease, uint32_t &index)
{
    if (!parent || lease.markerName.empty())
        return false;
    for (uint32_t i = 0; i < parent.Children().Size(); ++i)
    {
        auto element = parent.Children().GetAt(i).try_as<FrameworkElement>();
        if (element && element.Name() == lease.markerName)
        {
            index = i;
            return true;
        }
    }
    return false;
}

// Put mod content into the leased slot. On a Grid the content joins the leased
// column; on a StackPanel it is inserted directly after the marker, so the
// marker's position is the content's position.
inline bool PlaceChild(Panel const &parent, Lease const &lease, FrameworkElement const &content)
{
    if (!parent || !content || lease.kind == Kind::Unsupported)
        return false;

    uint32_t markerIndex = 0;
    if (!FindMarker(parent, lease, markerIndex))
        return false;

    if (lease.kind == Kind::Columns)
    {
        auto marker = parent.Children().GetAt(markerIndex).try_as<FrameworkElement>();
        Grid::SetColumn(content, marker ? Grid::GetColumn(marker) : lease.slot);
        parent.Children().Append(content);
        return true;
    }

    parent.Children().InsertAt(markerIndex + 1, content);
    return true;
}

inline bool Release(Panel const &parent, Lease &lease)
{
    if (!parent || lease.markerName.empty())
        return false;

    uint32_t markerIndex = 0;
    if (!FindMarker(parent, lease, markerIndex))
        return false;

    if (lease.kind == Kind::Order)
    {
        parent.Children().RemoveAt(markerIndex);
        lease = {};
        return true;
    }

    auto grid = parent.try_as<Grid>();
    auto marker = parent.Children().GetAt(markerIndex).try_as<FrameworkElement>();
    int liveColumn = marker ? Grid::GetColumn(marker) : lease.slot;
    if (!grid || liveColumn < 0)
        return false;

    grid.Children().RemoveAt(markerIndex);
    if (static_cast<uint32_t>(liveColumn) < grid.ColumnDefinitions().Size())
        grid.ColumnDefinitions().RemoveAt(liveColumn);

    for (auto const &child : grid.Children())
    {
        auto element = child.try_as<FrameworkElement>();
        if (!element)
            continue;
        int start = Grid::GetColumn(element);
        int span = Grid::GetColumnSpan(element);
        if (start > liveColumn)
            Grid::SetColumn(element, start - 1);
        else if (start < liveColumn && start + span > liveColumn)
            Grid::SetColumnSpan(element, std::max(1, span - 1));
    }

    // Restore the original implicit-column layout only for columns we created.
    if (lease.createdBaseColumn && grid.ColumnDefinitions().Size() == 1)
        grid.ColumnDefinitions().Clear();
    lease = {};
    return true;
}

} // namespace folder_menus_slot_lease
// Enumerate live primary and secondary Explorer taskbar windows.
namespace mawaqit_monitor_discovery
{
struct TaskbarRecord
{
    HWND hwnd = nullptr;
    HMONITOR monitor = nullptr;
    bool primaryTaskbar = false;
    std::wstring device;
    bool primaryMonitor = false;
};

inline std::vector<TaskbarRecord> EnumerateTaskbars()
{
    std::vector<TaskbarRecord> result;
    EnumWindows(
        [](HWND hwnd, LPARAM context) -> BOOL {
            DWORD pid = 0;
            wchar_t className[64]{};
            if (GetWindowThreadProcessId(hwnd, &pid) == 0 || pid != GetCurrentProcessId() ||
                !GetClassNameW(hwnd, className, ARRAYSIZE(className)))
                return TRUE;
            bool primary = _wcsicmp(className, L"Shell_TrayWnd") == 0;
            if (!primary && _wcsicmp(className, L"Shell_SecondaryTrayWnd") != 0)
                return TRUE;
            HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
            MONITORINFOEXW info{};
            info.cbSize = sizeof(info);
            TaskbarRecord entry{};
            entry.hwnd = hwnd;
            entry.monitor = monitor;
            entry.primaryTaskbar = primary;
            if (monitor && GetMonitorInfoW(monitor, &info))
            {
                entry.device = info.szDevice;
                entry.primaryMonitor = (info.dwFlags & MONITORINFOF_PRIMARY) != 0;
            }
            reinterpret_cast<std::vector<TaskbarRecord> *>(context)->push_back(std::move(entry));
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

inline void LogInventory()
{
    auto taskbars = EnumerateTaskbars();
    Wh_Log(L"[Mawaqit][Monitor] Taskbar discovery: count=%u", (unsigned)taskbars.size());
    for (auto const &bar : taskbars)
        Wh_Log(L"[Mawaqit][Monitor] hwnd=%p class=%s monitor=%s primaryMonitor=%d uiThread=%lu", bar.hwnd,
               bar.primaryTaskbar ? L"Shell_TrayWnd" : L"Shell_SecondaryTrayWnd",
               bar.device.empty() ? L"(unresolved)" : bar.device.c_str(), bar.primaryMonitor ? 1 : 0,
               (unsigned long)GetWindowThreadProcessId(bar.hwnd, nullptr));
}
} // namespace mawaqit_monitor_discovery

namespace folder_menus_taskbar_window
{

// ---- Window discovery -------------------------------------------------------

inline HWND FindCurrentProcessTaskbarWnd()
{
    HWND result = nullptr;
    EnumWindows(
        [](HWND window, LPARAM parameter) -> BOOL {
            DWORD processId = 0;
            WCHAR className[32];
            if (GetWindowThreadProcessId(window, &processId) && processId == GetCurrentProcessId() &&
                GetClassName(window, className, ARRAYSIZE(className)) && _wcsicmp(className, L"Shell_TrayWnd") == 0)
            {
                *reinterpret_cast<HWND *>(parameter) = window;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

// Shell_TrayWnd can be recreated inside Explorer. A cache is useful only while
// it names a live window; otherwise rediscover before dispatch or teardown.
inline HWND ResolveTaskbarWnd(HWND cached)
{
    if (cached && IsWindow(cached))
        return cached;
    return FindCurrentProcessTaskbarWnd();
}

} // namespace folder_menus_taskbar_window
namespace folder_menus_dispatch
{

// ---- UI-thread marshalling --------------------------------------------------
//
// XAML may only be touched from the thread that owns it. This posts work onto
// the taskbar's thread with a CALLWNDPROC hook and a private registered
// message, and reports whether the callback actually ran — a caller that
// assumes it did will corrupt its own state when the dispatch failed.

using ThreadProc = void (*)(void *);
using ExceptionLogFn = void (*)(PCWSTR context);

inline ExceptionLogFn g_logException = nullptr;

// Point this at the mod's logger once in Wh_ModInit so failures inside a UI
// callback are reported in the mod's own voice.
inline void SetExceptionLogger(ExceptionLogFn logger)
{
    g_logException = logger;
}

inline bool Invoke(ThreadProc proc, void *parameter)
{
    try
    {
        proc(parameter);
        return true;
    }
    catch (...)
    {
        if (g_logException)
            g_logException(L"UI callback");
    }
    return false;
}

// A dispatch is owned by a registry rather than by the calling worker's stack.
// A timed-out SendMessage must never leave a hook with a dangling Dispatch*.
struct Dispatch
{
    ThreadProc proc;
    void *parameter;
    std::mutex executionMutex;
    bool ran = false;
    bool cancelled = false;
    bool succeeded = false;
};

inline std::mutex g_registryMutex;
inline std::unordered_map<ULONG_PTR, std::shared_ptr<Dispatch>> g_requests;
inline std::atomic<ULONG_PTR> g_nextRequestId{1};
inline std::atomic<UINT> g_dispatchMessage{0};

// Returns false if the taskbar cannot service the request promptly. Any
// callback already executing is allowed to finish before the caller returns,
// keeping the caller-owned parameter valid for the entire invocation.
inline bool RunFromWindowThread(HWND window, ThreadProc proc, void *parameter, PCWSTR messageName,
                                DWORD timeoutMs = 2000)
{
    UINT message = RegisterWindowMessageW(messageName);
    if (!message || !IsWindow(window))
        return false;

    DWORD threadId = GetWindowThreadProcessId(window, nullptr);
    if (!threadId)
        return false;
    if (threadId == GetCurrentThreadId())
        return Invoke(proc, parameter);

    g_dispatchMessage.store(message, std::memory_order_release);
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION)
            {
                auto const *call = reinterpret_cast<CWPSTRUCT const *>(lParam);
                UINT expected = g_dispatchMessage.load(std::memory_order_acquire);
                if (expected && call->message == expected)
                {
                    auto id = static_cast<ULONG_PTR>(call->lParam);
                    std::shared_ptr<Dispatch> request;
                    {
                        std::lock_guard<std::mutex> lock(g_registryMutex);
                        auto it = g_requests.find(id);
                        if (it != g_requests.end())
                            request = it->second;
                    }
                    if (request)
                    {
                        // Serializes duplicate hooks and cancellation. Holding
                        // this lock through Invoke ensures a timed-out caller
                        // cannot return while its stack parameter is in use.
                        std::lock_guard<std::mutex> lock(request->executionMutex);
                        if (!request->ran && !request->cancelled)
                        {
                            request->ran = true;
                            request->succeeded = Invoke(request->proc, request->parameter);
                        }
                    }
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook)
        return false;

    auto request = std::make_shared<Dispatch>();
    request->proc = proc;
    request->parameter = parameter;
    ULONG_PTR id = g_nextRequestId.fetch_add(1, std::memory_order_relaxed);
    {
        std::lock_guard<std::mutex> lock(g_registryMutex);
        g_requests.emplace(id, request);
    }

    DWORD_PTR ignored = 0;
    BOOL delivered = FALSE;
    if (timeoutMs == INFINITE)
    {
        // Shutdown must finish removing callbacks and windows before the mod unloads.
        SendMessageW(window, message, 0, static_cast<LPARAM>(id));
        delivered = TRUE;
    }
    else
    {
        delivered = SendMessageTimeoutW(window, message, 0, static_cast<LPARAM>(id), SMTO_ABORTIFHUNG | SMTO_BLOCK,
                                        timeoutMs, &ignored);
    }
    {
        std::lock_guard<std::mutex> lock(g_registryMutex);
        g_requests.erase(id);
    }
    // Even if the message is processed late, it can no longer find the
    // request. A hook which already found it must finish before we return.
    bool succeeded = false;
    {
        std::lock_guard<std::mutex> lock(request->executionMutex);
        request->cancelled = true;
        succeeded = delivered && request->ran && request->succeeded;
    }
    UnhookWindowsHookEx(hook);
    return succeeded;
}

} // namespace folder_menus_dispatch
namespace folder_menus_taskbar_xaml
{

using winrt::Windows::UI::Xaml::FrameworkElement;
using winrt::Windows::UI::Xaml::XamlRoot;

// ---- XamlRoot ---------------------------------------------------------------

using CTaskBand_GetTaskbarHost_t = void *(WINAPI *)(void *, void *);
using TaskbarHost_FrameHeight_t = int(WINAPI *)(void *);
using Ref_count_base_Decref_t = void(WINAPI *)(void *);
using TrayUI_StartTaskbar_t = void(WINAPI *)(void *);

inline CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
inline TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;
inline Ref_count_base_Decref_t Ref_count_base_Decref_Original = nullptr;
inline TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original = nullptr;
inline void *CTaskBand_ITaskListWndSite_vftable = nullptr;
inline void *CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;
inline CTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original = nullptr;

// The mod's rebuild callback, invoked after Explorer rebuilds the taskbar.
inline void (*g_onTaskbarRebuilt)() = nullptr;

inline void WINAPI TrayUI_StartTaskbar_Hook(void *self)
{
    TrayUI_StartTaskbar_Original(self);
    try
    {
        if (g_onTaskbarRebuilt)
            g_onTaskbarRebuilt();
    }
    catch (...)
    {
        if (folder_menus_dispatch::g_logException)
            folder_menus_dispatch::g_logException(L"TrayUI::StartTaskbar hook");
    }
}

inline bool HookTaskbarSymbols(void (*onTaskbarRebuilt)())
{
    g_onTaskbarRebuilt = onTaskbarRebuilt;
    HMODULE taskbar = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbar)
        return false;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &Ref_count_base_Decref_Original},
        {{LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"},
         &TrayUI_StartTaskbar_Original,
         TrayUI_StartTaskbar_Hook},
        // Secondary symbols are optional. Never fail the working primary clock.
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CSecondaryTaskBand_ITaskListWndSite_vftable,
         nullptr,
         true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &CSecondaryTaskBand_GetTaskbarHost_Original,
         nullptr,
         true},
    };
    const bool hooked = WindhawkUtils::HookSymbols(taskbar, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
    Wh_Log(L"[Mawaqit DIAG] HookSymbols=%d; primary vftable=%p GetTaskbarHost=%p FrameHeight=%p; "
           L"Decref=%p StartTaskbar=%p; secondary vftable=%p GetTaskbarHost=%p",
           hooked ? 1 : 0, CTaskBand_ITaskListWndSite_vftable, CTaskBand_GetTaskbarHost_Original,
           TaskbarHost_FrameHeight_Original, Ref_count_base_Decref_Original, TrayUI_StartTaskbar_Original,
           CSecondaryTaskBand_ITaskListWndSite_vftable, CSecondaryTaskBand_GetTaskbarHost_Original);
    if (!hooked)
        return false;
    if (!CSecondaryTaskBand_ITaskListWndSite_vftable || !CSecondaryTaskBand_GetTaskbarHost_Original)
        Wh_Log(L"[Mawaqit] Secondary taskbar symbols unavailable; primary clock remains supported");
    return true;
}

// The FrameworkElement lives at an offset inside TaskbarHost that MOVES
// between Windows builds, so it is read out of TaskbarHost::FrameHeight's
// prologue at runtime rather than hardcoded.
inline size_t FrameworkElementOffset()
{
    size_t offset = 0x10;
#if defined(_M_X64)
    BYTE const *code = reinterpret_cast<BYTE const *>(TaskbarHost_FrameHeight_Original);
    if (code[0] == 0x48 && code[1] == 0x83 && code[2] == 0xEC && code[4] == 0x48 && code[5] == 0x83 &&
        code[6] == 0xC1 && code[7] <= 0x7F)
    {
        offset = code[7];
    }
#elif defined(_M_ARM64)
    DWORD const *code = reinterpret_cast<DWORD const *>(TaskbarHost_FrameHeight_Original);
    if (code[0] == 0xD503237F && (code[1] & 0xFFC07FFF) == 0xA9807BFD && code[2] == 0x910003FD &&
        (code[3] & 0xFFF00FE0) == 0xF8400C00)
    {
        offset = (code[3] >> 12) & 0xFF;
    }
#else
#error "Unsupported architecture"
#endif
    return offset;
}

inline XamlRoot GetTaskbarXamlRoot(HWND taskbarWnd)
{
    if (!CTaskBand_GetTaskbarHost_Original || !TaskbarHost_FrameHeight_Original || !Ref_count_base_Decref_Original ||
        !CTaskBand_ITaskListWndSite_vftable)
    {
        return nullptr;
    }

    HWND taskSwWnd = (HWND)GetProp(taskbarWnd, L"TaskbandHWND");
    if (!taskSwWnd)
    {
        return nullptr;
    }
    void *taskBand = (void *)GetWindowLongPtr(taskSwWnd, 0);
    if (!taskBand)
    {
        return nullptr;
    }

    void *site = taskBand;
    for (int i = 0; *(void **)site != CTaskBand_ITaskListWndSite_vftable; ++i)
    {
        if (i == 20)
        {
            return nullptr;
        }
        site = (void **)site + 1;
    }

    void *host[2]{};
    CTaskBand_GetTaskbarHost_Original(site, host);
    if (!host[0] || !host[1])
    {
        if (host[1])
            Ref_count_base_Decref_Original(host[1]);
        return nullptr;
    }

    auto *unknown = *(IUnknown **)((BYTE *)host[0] + FrameworkElementOffset());
    if (!unknown)
    {
        Ref_count_base_Decref_Original(host[1]);
        return nullptr;
    }
    FrameworkElement element = nullptr;
    unknown->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
    auto result = element ? element.XamlRoot() : nullptr;
    Ref_count_base_Decref_Original(host[1]);
    return result;
}

// Secondary taskbars use WorkerW and CSecondaryTaskBand, not TaskbandHWND.
// Mirrors the established Windhawk multirow taskbar resolution path.
inline XamlRoot GetSecondaryTaskbarXamlRoot(HWND taskbarWnd)
{
    if (!CSecondaryTaskBand_ITaskListWndSite_vftable || !CSecondaryTaskBand_GetTaskbarHost_Original ||
        !TaskbarHost_FrameHeight_Original || !Ref_count_base_Decref_Original)
    {
        return nullptr;
    }
    HWND worker = FindWindowExW(taskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!worker)
        return nullptr;
    void *taskBand = (void *)GetWindowLongPtrW(worker, 0);
    if (!taskBand)
        return nullptr;
    void *site = taskBand;
    int offset = 0;
    for (; offset < 20; ++offset)
    {
        if (*(void **)site == CSecondaryTaskBand_ITaskListWndSite_vftable)
            break;
        site = (void **)site + 1;
    }
    if (offset == 20)
        return nullptr;
    void *host[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(site, host);
    if (!host[0] || !host[1])
    {
        if (host[1])
            Ref_count_base_Decref_Original(host[1]);
        return nullptr;
    }
    auto *unknown = *(IUnknown **)((BYTE *)host[0] + FrameworkElementOffset());
    FrameworkElement element = nullptr;
    if (unknown)
        unknown->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
    auto root = element ? element.XamlRoot() : nullptr;
    Ref_count_base_Decref_Original(host[1]);
    return root;
}

} // namespace folder_menus_taskbar_xaml

// Windhawk-managed per-mod cache, removed when the mod is uninstalled.
static std::wstring CacheDir()
{
    WCHAR path[MAX_PATH]{};
    if (!Wh_GetModStoragePath(path, ARRAYSIZE(path)))
        return L"";
    return path;
}

// Shared configuration ownership: refresh worker reads, settings loader writes.
// The generation changes only when the schedule's mosque or refresh interval changes.
static SRWLOCK g_settingsLock = SRWLOCK_INIT;
static std::atomic<unsigned long long> g_scheduleConfigGeneration{0};
static SRWLOCK g_gdiplusLock = SRWLOCK_INIT;
static ULONG_PTR g_gdiplusToken = 0;

static bool EnsureGdiplusStarted()
{
    AcquireSRWLockExclusive(&g_gdiplusLock);
    if (!g_gdiplusToken)
    {
        Gdiplus::GdiplusStartupInput input;
        if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr) != Gdiplus::Ok)
            g_gdiplusToken = 0;
    }
    bool started = g_gdiplusToken != 0;
    ReleaseSRWLockExclusive(&g_gdiplusLock);
    return started;
}

static void ShutdownGdiplus()
{
    AcquireSRWLockExclusive(&g_gdiplusLock);
    if (g_gdiplusToken)
    {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
    ReleaseSRWLockExclusive(&g_gdiplusLock);
}

namespace NativeUpdater
{

static void fail(const char *s)
{
    throw std::runtime_error(s);
}
static std::string narrow(const std::wstring &s)
{
    if (s.empty())
        return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string r(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), r.data(), n, nullptr, nullptr);
    return r;
}
static std::string quote(const std::string &s)
{
    std::string o = "\"";
    for (unsigned char c : s)
    {
        switch (c)
        {
        case '"':
            o += "\\\"";
            break;
        case '\\':
            o += "\\\\";
            break;
        case '\n':
            o += "\\n";
            break;
        case '\r':
            o += "\\r";
            break;
        case '\t':
            o += "\\t";
            break;
        default:
            if (c < 32)
            {
                char b[7];
                snprintf(b, sizeof(b), "\\u%04x", c);
                o += b;
            }
            else
                o += (char)c;
        }
    }
    return o + "\"";
}

struct J
{
    enum Kind
    {
        Null,
        Str,
        Arr,
        Obj,
        Other
    } kind = Null;
    std::string s;
    std::vector<J> a;
    std::map<std::string, J> o;
    const J &key(const std::string &k) const
    {
        auto it = o.find(k);
        if (it == o.end())
            fail("Missing JSON key");
        return it->second;
    }
    const J &idx(size_t i) const
    {
        if (i >= a.size())
            fail("JSON array index missing");
        return a[i];
    }
};

struct Parser
{
    const std::string &s;
    size_t p = 0;
    int depth = 0;
    void ws()
    {
        while (p < s.size() && (s[p] == ' ' || s[p] == '\r' || s[p] == '\n' || s[p] == '\t'))
            p++;
    }
    void expect(char c)
    {
        ws();
        if (p >= s.size() || s[p++] != c)
            fail("Malformed JSON");
    }
    static void utf8(std::string &out, unsigned cp)
    {
        if (cp < 128)
            out += (char)cp;
        else if (cp < 2048)
        {
            out += (char)(0xC0 | (cp >> 6));
            out += (char)(0x80 | (cp & 63));
        }
        else if (cp < 65536)
        {
            out += (char)(0xE0 | (cp >> 12));
            out += (char)(0x80 | ((cp >> 6) & 63));
            out += (char)(0x80 | (cp & 63));
        }
        else
        {
            out += (char)(0xF0 | (cp >> 18));
            out += (char)(0x80 | ((cp >> 12) & 63));
            out += (char)(0x80 | ((cp >> 6) & 63));
            out += (char)(0x80 | (cp & 63));
        }
    }
    unsigned hex4()
    {
        if (p + 4 > s.size())
            fail("Invalid Unicode escape");
        unsigned v = 0;
        for (int i = 0; i < 4; i++)
        {
            char c = s[p++];
            v <<= 4;
            if (c >= '0' && c <= '9')
                v += c - '0';
            else if (c >= 'a' && c <= 'f')
                v += c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                v += c - 'A' + 10;
            else
                fail("Invalid Unicode hex");
        }
        return v;
    }
    std::string str()
    {
        expect('"');
        std::string o;
        bool done = false;
        while (p < s.size())
        {
            unsigned char c = s[p++];
            if (c == '"')
            {
                done = true;
                break;
            }
            if (c < 32)
                fail("Control char in JSON string");
            if (c != '\\')
            {
                o += (char)c;
                continue;
            }
            if (p >= s.size())
                fail("Invalid JSON escape");
            char e = s[p++];
            switch (e)
            {
            case '"':
            case '\\':
            case '/':
                o += e;
                break;
            case 'n':
                o += '\n';
                break;
            case 'r':
                o += '\r';
                break;
            case 't':
                o += '\t';
                break;
            case 'b':
                o += '\b';
                break;
            case 'f':
                o += '\f';
                break;
            case 'u': {
                unsigned cp = hex4();
                if (cp >= 0xD800 && cp <= 0xDBFF)
                {
                    if (p + 2 > s.size() || s[p++] != '\\' || s[p++] != 'u')
                        fail("Bad surrogate");
                    unsigned low = hex4();
                    if (low < 0xDC00 || low > 0xDFFF)
                        fail("Bad low surrogate");
                    cp = 0x10000 + ((cp - 0xD800) << 10) + (low - 0xDC00);
                }
                else if (cp >= 0xDC00 && cp <= 0xDFFF)
                    fail("Bad surrogate");
                utf8(o, cp);
                break;
            }
            default:
                fail("Unknown JSON escape");
            }
        }
        if (!done)
            fail("Unterminated JSON string");
        return o;
    }
    J value()
    {
        ws();
        if (++depth > 80)
            fail("JSON nesting too deep");
        if (p >= s.size())
            fail("Truncated JSON");
        J v;
        char c = s[p];
        if (c == '"')
        {
            v.kind = J::Str;
            v.s = str();
        }
        else if (c == '{')
        {
            v.kind = J::Obj;
            p++;
            ws();
            if (p < s.size() && s[p] == '}')
                p++;
            else
                for (;;)
                {
                    std::string k = str();
                    expect(':');
                    v.o.emplace(std::move(k), value());
                    ws();
                    if (p >= s.size())
                        fail("Truncated object");
                    char t = s[p++];
                    if (t == '}')
                        break;
                    if (t != ',')
                        fail("Invalid object separator");
                }
        }
        else if (c == '[')
        {
            v.kind = J::Arr;
            p++;
            ws();
            if (p < s.size() && s[p] == ']')
                p++;
            else
                for (;;)
                {
                    v.a.push_back(value());
                    ws();
                    if (p >= s.size())
                        fail("Truncated array");
                    char t = s[p++];
                    if (t == ']')
                        break;
                    if (t != ',')
                        fail("Invalid array separator");
                }
        }
        else
        {
            v.kind = J::Other;
            size_t b = p;
            while (p < s.size() && s[p] != ',' && s[p] != ']' && s[p] != '}' && s[p] != ' ' && s[p] != '\r' &&
                   s[p] != '\n')
                p++;
            if (b == p)
                fail("Invalid JSON token");
            v.s = s.substr(b, p - b);
        }
        depth--;
        return v;
    }
};

struct Http
{
    HINTERNET h = nullptr;
    explicit Http(HINTERNET x) : h(x)
    {
        if (!h)
            fail("WinHTTP failed");
    }
    ~Http()
    {
        if (h)
            WinHttpCloseHandle(h);
    }
    Http(const Http &) = delete;
    Http &operator=(const Http &) = delete;
};

// Network access and cached schedules
//
// The mod retrieves the selected mosque's public prayer schedule
// using an HTTPS GET request to:
//   https://mawaqit.net/<language>/<mosque-identifier>
//
// Mawaqit can observe the requesting IP address and selected
// mosque identifier. No Mawaqit account is required.
//
// Schedules are cached locally in Windhawk-managed mod storage.
// Normal refresh: every RefreshHours hours (default: 168 / weekly).
// Failed download: retry after approximately one hour.
// Mosque or refresh interval changed: request a fresh schedule.
// Cache format upgrade to v4: download a fresh schedule once.
//
// Network requests use WinHTTP over HTTPS with redirects disabled.
// The maximum accepted response size is 8 MB.
static std::string fetch(const std::wstring &path, PCWSTR host = L"mawaqit.net",
                         size_t maxBytes = 8 * 1024 * 1024)
{
    Http session(WinHttpOpen(L"EmberveilMawaqit/0.5", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME,
                             WINHTTP_NO_PROXY_BYPASS, 0));
    WinHttpSetTimeouts(session.h, 5000, 5000, 15000, 15000);
    Http conn(WinHttpConnect(session.h, host, INTERNET_DEFAULT_HTTPS_PORT, 0));
    Http req(WinHttpOpenRequest(conn.h, L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                WINHTTP_FLAG_SECURE));
    DWORD redirects = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    WinHttpSetOption(req.h, WINHTTP_OPTION_REDIRECT_POLICY, &redirects, sizeof(redirects));
    if (!WinHttpSendRequest(req.h, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) ||
        !WinHttpReceiveResponse(req.h, nullptr))
        fail("HTTP request failed");
    DWORD status = 0, len = sizeof(status);
    if (!WinHttpQueryHeaders(req.h, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                             &status, &len, WINHTTP_NO_HEADER_INDEX) ||
        status != 200)
        fail("Mawaqit did not return HTTP 200");
    std::string result;
    char b[8192];
    for (;;)
    {
        DWORD got = 0;
        if (!WinHttpReadData(req.h, b, sizeof(b), &got))
            fail("HTTP read failed");
        if (!got)
            break;
        if (result.size() + got > maxBytes)
            fail("Response too large");
        result.append(b, got);
    }
    return result;
}

static std::string extract(const std::string &html)
{
    size_t pos = html.find("let confData");
    if (pos == std::string::npos)
        fail("Mawaqit confData not found");
    pos = html.find('=', pos);
    if (pos == std::string::npos)
        fail("confData assignment missing");
    pos = html.find('{', pos);
    if (pos == std::string::npos)
        fail("confData object missing");
    // The parser consumes exactly one JSON object, so nested braces and quoted strings are safe.
    std::string rest = html.substr(pos);
    Parser p{rest};
    J root = p.value();
    if (root.kind != J::Obj)
        fail("confData is not an object");
    return rest.substr(0, p.p);
}

static bool leap(int y)
{
    return y % 4 == 0 && (y % 100 != 0 || y % 400 == 0);
}
static int days(int y, int m)
{
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return d[m - 1] + (m == 2 && leap(y));
}
static std::string date(int y, int m, int d)
{
    char b[16];
    snprintf(b, sizeof(b), "%04d-%02d-%02d", y, m, d);
    return b;
}
static bool validTime(const std::string &t)
{
    return t.size() == 5 && t[2] == ':' && t[0] >= '0' && t[0] <= '2' && t[1] >= '0' && t[1] <= '9' && t[3] >= '0' &&
           t[3] <= '5' && t[4] >= '0' && t[4] <= '9' && ((t[0] - '0') * 10 + t[1] - '0') < 24;
}
static void writeFile(const std::wstring &path, const std::string &content)
{
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        fail("Cannot create temporary cache file");
    DWORD written = 0;
    BOOL ok = WriteFile(h, content.data(), (DWORD)content.size(), &written, nullptr);
    FlushFileBuffers(h);
    CloseHandle(h);
    if (!ok || written != content.size())
        fail("Cache write failed");
}
static void replace(const std::wstring &from, const std::wstring &to)
{
    if (!MoveFileExW(from.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        fail("Cache replace failed");
}

static std::wstring normalize(std::wstring input, std::wstring &slug)
{
    // Accept public and admin page links, but always download from the public host.
    for (const wchar_t *prefix : {L"https://mawaqit.net/", L"https://admin.mawaqit.net/"})
    {
        std::wstring candidate(prefix);
        if (input.compare(0, candidate.size(), candidate) == 0)
        {
            input.erase(0, candidate.size());
            break;
        }
    }
    if (input.empty() || input.find_first_of(L"?#\\@") != std::wstring::npos ||
        input.find(L"://") != std::wstring::npos)
        fail("Invalid mosque URL/identifier");
    if (input.back() == L'/')
        input.pop_back();
    std::wstring lang = L"nl";
    size_t slash = input.find(L'/');
    if (slash != std::wstring::npos)
    {
        lang = input.substr(0, slash);
        slug = input.substr(slash + 1);
    }
    else
        slug = input;
    // Both /<language>/<slug> and /<language>/m/<slug> identify the same mosque.
    if (slug.compare(0, 2, L"m/") == 0)
        slug.erase(0, 2);
    auto valid = [](wchar_t c) {
        return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9') || c == L'_' ||
               c == L'-';
    };
    if (lang.size() != 2 || !std::all_of(lang.begin(), lang.end(), [](wchar_t c) { return c >= L'a' && c <= L'z'; }) ||
        slug.empty() || slug.size() > 120 || !std::all_of(slug.begin(), slug.end(), valid))
        fail("Invalid mosque slug or language");
    return L"/" + lang + L"/" + slug;
}

static bool Run(const std::wstring &mosque, unsigned long long expectedGeneration)
{
    std::wstring slug;
    std::wstring path = normalize(mosque, slug);
    std::string html = fetch(path);
    std::string json = extract(html);
    Parser parser{json};
    J root = parser.value();
    const J &cal = root.key("calendar");
    if (cal.kind != J::Arr || cal.a.size() != 12)
        fail("Calendar must have 12 months");
    // Iqamah is optional. Respect the mosque's explicit enable flag.
    const auto enabledIt = root.o.find("iqamaEnabled");
    const bool iqamaEnabled = enabledIt != root.o.end() && enabledIt->second.s == "true";
    const auto iqamaIt = root.o.find("iqamaCalendar");
    const J *iqamaCal =
        iqamaEnabled && iqamaIt != root.o.end() && iqamaIt->second.kind == J::Arr && iqamaIt->second.a.size() == 12
            ? &iqamaIt->second
            : nullptr;
    const J &nameVal = root.key("name");
    const J &tzVal = root.key("timezone");
    if (tzVal.kind != J::Str || tzVal.s.empty())
        fail("Missing timezone");
    std::string name = nameVal.kind == J::Str && !nameVal.s.empty() ? nameVal.s : narrow(slug);
    // Use the local Windows date for the cached schedule year.
    SYSTEMTIME now;
    GetLocalTime(&now);
    int year = now.wYear;
    std::ostringstream sched;
    sched << "# Emberveil Mawaqit schedule v4\n# Source: https://mawaqit.net" << narrow(path) << "\n# Year: " << year
          << "\n";
    for (int m = 1; m <= 12; m++)
    {
        const J &month = cal.idx(m - 1);
        if (month.kind != J::Obj)
            fail("Month is not an object");
        for (int d = 1; d <= days(year, m); d++)
        {
            const J &entry = month.key(std::to_string(d));
            if (entry.kind != J::Arr || (entry.a.size() != 6 && entry.a.size() != 7))
                fail("Invalid calendar day");
            // Seven-entry calendars include Imsak before Fajr and Shuruq.
            // Six-entry calendars begin with Fajr and Shuruq.
            const bool hasImsak = entry.a.size() == 7;
            sched << date(year, m, d);
            for (int i : {0, 2, 3, 4, 5})
            {
                const J &t = entry.idx(i + (hasImsak ? 1 : 0));
                if (t.kind != J::Str || !validTime(t.s))
                    fail("Invalid prayer time");
                sched << '|' << t.s;
            }
            // Five optional Iqamah values follow the five prayer times.
            // Preserve +N or HH:mm; invalid/missing values become empty fields.
            const J *iqamaDay = nullptr;
            if (iqamaCal)
            {
                const J &iqamaMonth = iqamaCal->idx(m - 1);
                if (iqamaMonth.kind == J::Obj)
                {
                    auto it = iqamaMonth.o.find(std::to_string(d));
                    if (it != iqamaMonth.o.end() && it->second.kind == J::Arr && it->second.a.size() == 5)
                        iqamaDay = &it->second;
                }
            }
            for (int i = 0; i < 5; ++i)
            {
                sched << '|';
                if (!iqamaDay)
                {
                    sched << '-';
                    continue;
                }
                const J &value = iqamaDay->idx(i);
                if (value.kind != J::Str)
                {
                    sched << '-';
                    continue;
                }
                const std::string &raw = value.s;
                bool relative = raw.size() >= 2 && raw.size() <= 4 && raw[0] == '+' &&
                                std::all_of(raw.begin() + 1, raw.end(), [](char c) {
                                    return c >= '0' && c <= '9';
                                });
                if ((relative && std::stoi(raw.substr(1)) <= 180) || validTime(raw))
                    sched << raw;
                else
                    sched << '-';
            }
            // Shuruq follows Fajr; seven-entry calendars have an Imsak prefix.
            const J &sunrise = entry.idx(hasImsak ? 2 : 1);
            if (sunrise.kind != J::Str || !validTime(sunrise.s))
                fail("Invalid Shuruq time");
            sched << '|' << sunrise.s;
            // Append optional Imsak after the existing v3 fields.
            sched << '|';
            if (hasImsak)
            {
                const J &imsak = entry.idx(0);
                if (imsak.kind != J::Str || !validTime(imsak.s))
                    fail("Invalid Imsak time");
                sched << imsak.s;
            }
            else
            {
                sched << '-';
            }
            sched << '\n';
        }
    }
    std::wstring dir = CacheDir();
    if (dir.empty())
        fail("Windhawk mod storage unavailable");
    if (!CreateDirectoryW(dir.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS)
        fail("Cannot create cache folder");
    // Mawaqit publishes the mosque's moon-sighting adjustment in confData.
    // Cache it independently from the annual prayer schedule.
    int hijriAdjustment = 0;
    auto adjustmentIt = root.o.find("hijriAdjustment");
    const wchar_t *adjustmentSource = adjustmentIt == root.o.end()
                                         ? L"missing"
                                         : L"unsupported-type";
    if (adjustmentIt != root.o.end() &&
        (adjustmentIt->second.kind == J::Other || adjustmentIt->second.kind == J::Str))
    {
        adjustmentSource = L"invalid-value";
        try
        {
            size_t consumed = 0;
            int parsed = std::stoi(adjustmentIt->second.s, &consumed);
            if (consumed == adjustmentIt->second.s.size() && parsed >= -5 && parsed <= 5)
            {
                hijriAdjustment = parsed;
                adjustmentSource = L"explicit";
            }
        }
        catch (const std::invalid_argument &)
        {
        }
        catch (const std::out_of_range &)
        {
        }
    }
    Wh_Log(L"[Mawaqit][Hijri] confData adjustment source=%ls effective=%d",
           adjustmentSource, hijriAdjustment);
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    SYSTEMTIME utc;
    GetSystemTime(&utc);
    char stamp[40];
    snprintf(stamp, sizeof(stamp), "%04u-%02u-%02uT%02u:%02u:%02uZ", utc.wYear, utc.wMonth, utc.wDay, utc.wHour,
             utc.wMinute, utc.wSecond);
    std::ostringstream meta;
    meta << "{\n  \"schemaVersion\": 1,\n  \"mosqueName\": " << quote(name)
         << ",\n  \"mosqueIdentifier\": " << quote(narrow(slug))
         << ",\n  \"mosqueUrl\": " << quote("https://mawaqit.net" + narrow(path))
         << ",\n  \"timezone\": " << quote(tzVal.s) << ",\n  \"scheduleYear\": " << year
         << ",\n  \"localDate\": " << quote(date(now.wYear, now.wMonth, now.wDay))
         << ",\n  \"hijriAdjustment\": " << quote(std::to_string(hijriAdjustment))
         << ",\n  \"updatedAtUtc\": " << quote(stamp) << "\n}\n";
    std::wstring tmp1 = dir + L"\\schedule.native.tmp", tmp2 = dir + L"\\metadata.native.tmp";
    DeleteFileW(tmp1.c_str());
    DeleteFileW(tmp2.c_str());
    try
    {
        writeFile(tmp1, sched.str());
        writeFile(tmp2, meta.str());
        // A settings change while fetching must never publish the obsolete
        // mosque's schedule. Serialize validation and both cache replacements
        // against settings updates.
        AcquireSRWLockShared(&g_settingsLock);
        if (g_scheduleConfigGeneration.load(std::memory_order_acquire) != expectedGeneration)
        {
            ReleaseSRWLockShared(&g_settingsLock);
            DeleteFileW(tmp1.c_str());
            DeleteFileW(tmp2.c_str());
            Wh_Log(L"[Mawaqit] Discarded obsolete schedule download before cache commit");
            return false;
        }
        try
        {
            replace(tmp1, dir + L"\\schedule.txt");
            replace(tmp2, dir + L"\\metadata.json");
        }
        catch (...)
        {
            ReleaseSRWLockShared(&g_settingsLock);
            throw;
        }
        ReleaseSRWLockShared(&g_settingsLock);
    }
    catch (...)
    {
        DeleteFileW(tmp1.c_str());
        DeleteFileW(tmp2.c_str());
        throw;
    }
    return true;
}
} // namespace NativeUpdater

static std::wstring g_mosqueName = L"Mosque", g_hijriDate = L"", g_hijriNumeric = L"";
static std::wstring g_hijriMode = L"off";
static std::wstring g_popupHijriMode = L"full";
static std::wstring PillHijriDate()
{
    std::wstring mode;
    AcquireSRWLockShared(&g_settingsLock);
    mode = g_hijriMode;
    ReleaseSRWLockShared(&g_settingsLock);
    const std::wstring &date = mode == L"full" ? g_hijriDate : g_hijriNumeric;
    return mode != L"off" && !date.empty() ? L"• " + date : L"";
}
struct Prayer
{
    std::wstring name;
    int minute;
    int iqamahDelay = -1; // -1 = unavailable, otherwise minutes after adhan.
};
static bool g_showIqamah = true;
static bool g_showFajrWindowCountdown = false;
static int g_shuruqMinute = -1;
static int g_imsakMinute = -1;
static int ParseIqamahDelay(const std::wstring &raw, int prayerMinute)
{
    if (raw.size() >= 2 && raw.size() <= 4 && raw[0] == L'+')
    {
        int delay = 0;
        for (size_t i = 1; i < raw.size(); ++i)
        {
            if (raw[i] < L'0' || raw[i] > L'9')
                return -1;
            delay = delay * 10 + (raw[i] - L'0');
        }
        return delay <= 180 ? delay : -1;
    }
    if (raw.size() == 5 && raw[2] == L':' && raw[0] >= L'0' && raw[0] <= L'2' && raw[1] >= L'0' && raw[1] <= L'9' &&
        raw[3] >= L'0' && raw[3] <= L'5' && raw[4] >= L'0' && raw[4] <= L'9')
    {
        int h = (raw[0] - L'0') * 10 + raw[1] - L'0';
        if (h > 23)
            return -1;
        int absolute = h * 60 + (raw[3] - L'0') * 10 + raw[4] - L'0';
        int delay = (absolute - prayerMinute + 1440) % 1440;
        return delay <= 180 ? delay : -1;
    }
    return -1;
}
static std::wstring IqamahSuffix(const Prayer &prayer)
{
    return g_showIqamah && prayer.iqamahDelay >= 0 ? L"+" + std::to_wstring(prayer.iqamahDelay) : L"";
}
static const wchar_t *kNames[] = {L"Fajr", L"Dhuhr", L"Asr", L"Maghrib", L"Isha"};
static std::wstring g_prayerLabelWithoutTime, g_prayerClockTime;
static std::wstring g_label = L"Loading schedule", g_countdown = L"--:--";
static int g_countdownSeconds = -1;
enum class PrayerStatus { None, Now, Passed };
static PrayerStatus g_prayerStatus = PrayerStatus::None;
static std::wstring g_iqamahSuffix;
static bool g_showCountdown = true;
namespace localization { static std::wstring Text(std::wstring_view english); }
static std::wstring PillCountdown()
{
    return localization::Text(g_countdown);
}
static std::wstring PillIqamah()
{
    return g_showCountdown && g_showIqamah ? g_iqamahSuffix : L"";
}
static std::wstring g_loadedDate;
static std::vector<Prayer> g_yesterday, g_today, g_tomorrow;

static std::wstring DateKey(const SYSTEMTIME &t)
{
    wchar_t b[16];
    swprintf(b, 16, L"%04u-%02u-%02u", t.wYear, t.wMonth, t.wDay);
    return b;
}

static std::wstring CachePath()
{
    std::wstring dir = CacheDir();
    return dir.empty() ? L"" : dir + L"\\schedule.txt";
}

static std::wstring Utf8ToWide(const std::string &s)
{
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    if (n <= 0)
        return L"";
    std::wstring result(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &result[0], n);
    return result;
}
namespace localization {
using Entry = std::pair<std::wstring_view, std::wstring_view>;
// Built-in translations are reviewed and shipped with the mod.
static constexpr Entry ar[] = {
    {L" and ", L" و"},
    {L"1 second", L"ثانية واحدة"},
    {L"10 seconds", L"١٠ ثوانٍ"},
    {L"100% (Recommended)", L"١٠٠٪ (موصى به)"},
    {L"12-hour", L"١٢ ساعة"},
    {L"24-hour", L"٢٤ ساعة"},
    {L"250 ms", L"٢٥٠ مللي ثانية"},
    {L"3 seconds", L"٣ ثوانٍ"},
    {L"30 seconds", L"٣٠ ثانية"},
    {L"5 seconds (Default)", L"٥ ثوانٍ (افتراضي)"},
    {L"500 ms (Default)", L"٥٠٠ مللي ثانية (افتراضي)"},
    {L"750 ms", L"٧٥٠ مللي ثانية"},
    {L"AH", L"هـ"},
    {L"Acrylic (experimental)", L"أكريليك (تجريبي)"},
    {L"Adaptive", L"متكيف"},
    {L"Advanced", L"متقدم"},
    {L"After taskbar icons", L"بعد أيقونات شريط المهام"},
    {L"After tray icons", L"بعد أيقونات منطقة الإعلام"},
    {L"Appearance", L"المظهر"},
    {L"Apr", L"أبريل"},
    {L"Asr", L"العصر"},
    {L"Attached corner style", L"نمط الزوايا عند الإرساء"},
    {L"Attached pill", L"ساعة مرساة"},
    {L"Attached to pill", L"مرسى إلى الساعة"},
    {L"Attached to taskbar", L"مرسى إلى شريط المهام"},
    {L"Aug", L"أغسطس"},
    {L"Automatic", L"تلقائي"},
    {L"Automatic light/dark theme", L"سمة فاتحة أو داكنة تلقائيًا"},
    {L"Background opacity (%)", L"عتامة الخلفية (%)"},
    {L"Background style", L"نمط الخلفية"},
    {L"Before Windows start", L"قبل زر البدء"},
    {L"Before system tray", L"قبل منطقة الإعلام"},
    {L"Before taskbar icons", L"قبل أيقونات شريط المهام"},
    {L"Behavior", L"السلوك"},
    {L"Blur (experimental)", L"تمويه (تجريبي)"},
    {L"Bold", L"عريض"},
    {L"Bold next prayer", L"عرض الصلاة القادمة بخط عريض"},
    {L"Border around next prayer", L"إطار حول الصلاة القادمة"},
    {L"Border opacity (%)", L"عتامة الإطار (%)"},
    {L"Bottom", L"أسفل"},
    {L"Celestial (preview)", L"رموز فلكية (معاينة)"},
    {L"Clear local overrides and return to Windhawk settings.", L"مسح التعديلات المحلية والعودة إلى إعدادات Windhawk."},
    {L"Click again to clear local overrides and discard this draft.", L"انقر مرة أخرى لمسح التعديلات المحلية وتجاهل هذه المسودة."},
    {L"Clock", L"ساعة"},
    {L"Clock format", L"تنسيق الساعة"},
    {L"Compact", L"مختصر"},
    {L"Content", L"المحتوى"},
    {L"Copy diagnostics", L"نسخ بيانات التشخيص"},
    {L"Copy settings", L"نسخ الإعدادات"},
    {L"Copy the mod version, Windows build, and taskbar placement.", L"نسخ إصدار الإضافة ورقم بناء ويندوز والموضع في شريط المهام."},
    {L"Copy the settings as JSON, then paste them into the mod’s Advanced page in Windhawk.", L"انسخ الإعدادات بصيغة JSON، ثم ألصقها في صفحة «متقدم» للإضافة في Windhawk."},
    {L"Corner radius", L"نصف قطر الزوايا"},
    {L"Could not clear local overrides.", L"تعذر مسح التعديلات المحلية."},
    {L"Could not complete the action.", L"تعذر إكمال الإجراء."},
    {L"Could not copy diagnostics.", L"تعذر نسخ بيانات التشخيص."},
    {L"Could not copy settings.", L"تعذر نسخ الإعدادات."},
    {L"Could not copy settings. Check the draft values.", L"تعذر نسخ الإعدادات. تحقّق من قيم المسودة."},
    {L"Could not discard draft.", L"تعذر تجاهل المسودة."},
    {L"Could not open GitHub.", L"تعذر فتح GitHub."},
    {L"Could not request a refresh.", L"تعذر طلب التحديث."},
    {L"Could not reset settings.", L"تعذر إعادة ضبط الإعدادات."},
    {L"Could not save local settings.", L"تعذر حفظ الإعدادات محليًا."},
    {L"Could not send the test notification. Check Windows notification settings.", L"تعذّر إرسال الإشعار التجريبي. تحقّق من إعدادات الإشعارات في ويندوز."},
    {L"Crescent and star", L"هلال ونجمة"},
    {L"Custom", L"مخصص"},
    {L"Daily (24 hours)", L"يوميًا (٢٤ ساعة)"},
    {L"Data & timing", L"البيانات والتوقيت"},
    {L"Dec", L"ديسمبر"},
    {L"Dhu al-Hijjah", L"ذو الحجة"},
    {L"Dhu al-Qi'dah", L"ذو القعدة"},
    {L"Dhuhr", L"الظهر"},
    {L"Diagnostics copied.", L"تم نسخ بيانات التشخيص."},
    {L"Discard changes", L"تجاهل التغييرات"},
    {L"Display language", L"لغة العرض"},
    {L"Draft discarded.", L"تم تجاهل المسودة."},
    {L"Dynamic center (experimental)", L"توسيط ديناميكي (تجريبي)"},
    {L"Emerald Mosque", L"المسجد الزمردي"},
    {L"English", L"English"},
    {L"Every 2 weeks", L"كل أسبوعين"},
    {L"Every 3 days", L"كل ٣ أيام"},
    {L"Fade", L"تلاشٍ"},
    {L"Fajr", L"الفجر"},
    {L"Fajr ends", L"نهاية وقت الفجر"},
    {L"Feb", L"فبراير"},
    {L"Fetch the latest schedule now using your active mosque.", L"جلب أحدث مواقيت الصلاة للمسجد المحدد الآن."},
    {L"Floating", L"عائم"},
    {L"Floating pill", L"ساعة عائمة"},
    {L"Follow Windows", L"اتباع لغة ويندوز"},
    {L"Follow pill", L"اتباع إعداد ساعة شريط المهام"},
    {L"Follow the taskbar pill opacity or set a separate value.", L"اتبع عتامة ساعة شريط المهام أو عيّن قيمة مستقلة."},
    {L"Font size", L"حجم الخط"},
    {L"Font weight", L"سماكة الخط"},
    {L"Footer countdown format", L"تنسيق العد التنازلي في التذييل"},
    {L"Fri", L"الجمعة"},
    {L"From theme", L"من السمة"},
    {L"Full", L"كامل"},
    {L"Full words", L"وحدات مكتوبة بالكامل"},
    {L"Get Windows alerts at prayer time. Use the bells in the schedule to mute individual prayers.", L"تلقَّ إشعارًا من ويندوز عند دخول وقت الصلاة. استخدم رموز الأجراس في الجدول لكتم إشعار أي صلاة على حدة."},
    {L"Grand mosque", L"مسجد كبير"},
    {L"Help & diagnostics", L"المساعدة والتشخيص"},
    {L"Help & feedback", L"المساعدة والملاحظات"},
    {L"Highlight next prayer", L"إبراز الصلاة القادمة"},
    {L"Highlight opacity (%)", L"عتامة الإبراز (%)"},
    {L"Hijri date in pill", L"التاريخ الهجري في الساعة"},
    {L"Hijri date in popup", L"التاريخ الهجري في النافذة"},
    {L"Hover close delay (ms)", L"تأخير الإغلاق بعد مغادرة المؤشر (مللي ثانية)"},
    {L"Hover open delay (ms)", L"تأخير الفتح عند التمرير (مللي ثانية)"},
    {L"How often to refresh the prayer schedule, in hours.", L"الفاصل بالساعات بين تحديث مواقيت الصلاة والتحقّق من اللغات المتوفرة."},
    {L"How to enter margins", L"كيفية إدخال الهوامش"},
    {L"Icon", L"الأيقونة"},
    {L"Imsak", L"الإمساك"},
    {L"Install or update a local translation pack.", L"تثبيت حزمة لغة محلية أو تحديثها."},
    {L"Iqamah font scale (%)", L"مقياس خط الإقامة (%)"},
    {L"Isha", L"العشاء"},
    {L"Issue draft opened in your browser.", L"تم فتح مسودة البلاغ في متصفحك."},
    {L"Jan", L"يناير"},
    {L"Jul", L"يوليو"},
    {L"Jumada al-Akhirah", L"جمادى الآخرة"},
    {L"Jumada al-Ula", L"جمادى الأولى"},
    {L"Jun", L"يونيو"},
    {L"Keep at least one display enabled so you can reopen Settings.", L"أبقِ شاشة واحدة على الأقل مفعّلة لتتمكن من إعادة فتح الإعدادات."},
    {L"Languages", L"اللغات"},
    {L"Layout", L"التخطيط"},
    {L"Layout & typography", L"التخطيط والخطوط"},
    {L"Left", L"يسار"},
    {L"Loading schedule", L"جارٍ تحميل مواقيت الصلاة"},
    {L"Loading...", L"جارٍ التحميل…"},
    {L"Local settings", L"الإعدادات المحلية"},
    {L"Maghrib", L"المغرب"},
    {L"Mar", L"مارس"},
    {L"Margin (left, top, right, bottom)", L"الهامش (يسار، أعلى، يمين، أسفل)"},
    {L"Margins move the pill relative to its taskbar position. For example, set Bottom to 4 to add four units below the pill. Each value can be from −100 to 100.", L"تحرّك الهوامش الساعة بالنسبة إلى موضعها في شريط المهام. مثلًا، اضبط «أسفل» على ٤ لإضافة أربع وحدات تحت الساعة. يمكن أن تتراوح كل قيمة بين −١٠٠ و١٠٠."},
    {L"Mark prayers locally and show a reminder after Now ends.", L"علّم الصلوات محليًا واعرض تذكيرًا بعد انتهاء «الآن»."},
    {L"Mawaqit Prayer Clock Settings", L"إعدادات ساعة مواقيت الصلاة"},
    {L"Mawaqit mosque identifier or URL", L"معرّف المسجد في مواقيت أو رابطه"},
    {L"May", L"مايو"},
    {L"Medium", L"متوسط"},
    {L"Minimum Now duration (minutes)", L"الحد الأدنى لمدة «الآن» (بالدقائق)"},
    {L"Mon", L"الاثنين"},
    {L"Monochrome", L"أحادي اللون"},
    {L"Mosque", L"المسجد"},
    {L"Mosque name", L"اسم المسجد"},
    {L"Mosque, theme and displays", L"المسجد والسمة والشاشات"},
    {L"Muharram", L"المحرّم"},
    {L"Name", L"الاسم"},
    {L"Name and icon", L"الاسم والأيقونة"},
    {L"Nederlands", L"Nederlands"},
    {L"Next prayer highlight background", L"خلفية إبراز الصلاة القادمة"},
    {L"Next prayer highlight border", L"إطار إبراز الصلاة القادمة"},
    {L"Next prayer highlight text", L"نص إبراز الصلاة القادمة"},
    {L"Next prayer icon style", L"نمط أيقونة الصلاة القادمة"},
    {L"No delay", L"بلا تأخير"},
    {L"No unsaved changes", L"لا توجد تغييرات غير محفوظة"},
    {L"No unsaved changes.", L"لا توجد تغييرات غير محفوظة."},
    {L"None", L"بلا"},
    {L"Normal", L"عادي"},
    {L"Nov", L"نوفمبر"},
    {L"Now", L"الآن"},
    {L"Now using Windhawk settings.", L"تُستخدم الآن إعدادات Windhawk."},
    {L"Numeric", L"رقمي"},
    {L"Oct", L"أكتوبر"},
    {L"Off", L"إيقاف"},
    {L"Only affects the taskbar time. The countdown and popup schedule stay unchanged.", L"يؤثر فقط في الوقت المعروض على شريط المهام. لا يغيّر العد التنازلي أو المواقيت في النافذة."},
    {L"Open Quick setup → Display language to see what’s available.", L"افتح الإعداد السريع ← لغة العرض للاطّلاع على اللغات والتحديثات المتوفرة."},
    {L"Open a GitHub bug report draft.", L"فتح مسودة بلاغ عن خلل على GitHub."},
    {L"Open a GitHub draft and attach your language pack.", L"افتح مسودة على GitHub وأرفق حزمة اللغة."},
    {L"Open a GitHub feature request draft.", L"فتح مسودة طلب ميزة على GitHub."},
    {L"Open hands (Du’a)", L"يدان مرفوعتان للدعاء"},
    {L"Open popup when hovering over clock", L"فتح النافذة عند تمرير المؤشر فوق الساعة"},
    {L"Padding (left, top, right, bottom)", L"الحشو (يسار، أعلى، يمين، أسفل)"},
    {L"Pill Hijri date", L"التاريخ الهجري في الساعة"},
    {L"Pill Iqamah", L"الإقامة في الساعة"},
    {L"Pill background", L"خلفية الساعة"},
    {L"Pill border", L"إطار الساعة"},
    {L"Pill countdown", L"العد التنازلي في الساعة"},
    {L"Pill height", L"ارتفاع الساعة"},
    {L"Pill icon", L"أيقونة الساعة"},
    {L"Pill layout", L"تخطيط الساعة"},
    {L"Pill prayer text", L"اسم الصلاة في الساعة"},
    {L"Pill separator", L"فاصل الساعة"},
    {L"Pill text shadow", L"ظل نص الساعة"},
    {L"Pill width", L"عرض الساعة"},
    {L"Popup", L"النافذة المنبثقة"},
    {L"Popup Hijri date", L"التاريخ الهجري في النافذة"},
    {L"Popup Iqamah", L"الإقامة في النافذة"},
    {L"Popup animation", L"حركة النافذة"},
    {L"Popup auto-close (seconds, 0 = disabled)", L"إغلاق النافذة تلقائيًا (ثوانٍ، ٠ = إيقاف)"},
    {L"Popup background", L"خلفية النافذة"},
    {L"Popup background material", L"خامة خلفية النافذة"},
    {L"Popup background opacity mode", L"وضع عتامة خلفية النافذة"},
    {L"Popup border", L"إطار النافذة"},
    {L"Popup colors", L"ألوان النافذة"},
    {L"Popup dividers", L"فواصل النافذة"},
    {L"Popup footer", L"تذييل النافذة"},
    {L"Popup highlight & footer", L"إبراز النافذة وتذييلها"},
    {L"Popup main text", L"النص الرئيسي للنافذة"},
    {L"Popup placement", L"موضع النافذة"},
    {L"Popup scale (%)", L"مقياس النافذة (%)"},
    {L"Popup secondary text", L"النص الثانوي للنافذة"},
    {L"Popup text shadow", L"ظل نص النافذة"},
    {L"Prayer icons", L"أيقونات الصلاة"},
    {L"Prayer notification test", L"اختبار إشعارات الصلاة"},
    {L"Prayer notifications", L"إشعارات الصلاة"},
    {L"Prayer period", L"فترة الصلاة"},
    {L"Prayer schedule", L"مواقيت الصلاة"},
    {L"Prayer times refresh requested.", L"تم طلب تحديث مواقيت الصلاة."},
    {L"Prayer tracker", L"متابعة الصلوات"},
    {L"Quick setup", L"الإعداد السريع"},
    {L"Rabi' al-Awwal", L"ربيع الأول"},
    {L"Rabi' al-Thani", L"ربيع الآخر"},
    {L"Rajab", L"رجب"},
    {L"Ramadan", L"رمضان"},
    {L"Refresh interval (hours)", L"الفاصل بين التحديثات (بالساعات)"},
    {L"Refresh prayer times", L"تحديث مواقيت الصلاة"},
    {L"Report a bug", L"الإبلاغ عن خلل"},
    {L"Request a feature", L"اقتراح ميزة"},
    {L"Reset to theme", L"استعادة قيمة السمة"},
    {L"Reveal", L"إظهار"},
    {L"Reveal & Settle", L"إظهار واستقرار"},
    {L"Right", L"يمين"},
    {L"Rounded", L"مستدير"},
    {L"Safar", L"صفر"},
    {L"Sat", L"السبت"},
    {L"Save to Windhawk", L"حفظ في Windhawk"},
    {L"Windhawk settings", L"إعدادات Windhawk"},
    {L"Saving to Windhawk. Check for a Windows approval prompt.", L"جارٍ الحفظ في Windhawk. تحقق من ظهور طلب موافقة من Windows."},
    {L"Saved to Windhawk.", L"تم الحفظ في Windhawk."},
    {L"Saved to Windhawk. Newer changes are still unsaved.", L"تم الحفظ في Windhawk. التغييرات الأحدث لم تُحفظ بعد."},
    {L"Save canceled. Your unsaved changes are still active.", L"أُلغي الحفظ. لا تزال تغييراتك غير المحفوظة نشطة."},
    {L"Could not save to Windhawk.", L"تعذّر الحفظ في Windhawk."},
    {L"Saved to Windhawk, but old local overrides could not be cleared.", L"تم الحفظ في Windhawk، لكن تعذّر مسح التجاوزات المحلية القديمة."},
    {L"Saving to portable Windhawk requires windhawk-cli. Use Copy settings to import manually.", L"يتطلب الحفظ في إصدار Windhawk المحمول أداة windhawk-cli. استخدم «نسخ الإعدادات» للاستيراد يدويًا."},
    {L"Could not locate Windhawk settings.", L"تعذّر العثور على إعدادات Windhawk."},
    {L"Could not verify the saved settings in Windhawk.", L"تعذّر التحقق من الإعدادات المحفوظة في Windhawk."},
    {L"Saved locally.", L"تم الحفظ محليًا."},
    {L"Scale & Fade", L"تحجيم وتلاشٍ"},
    {L"Schedule icon style", L"نمط رموز جدول الصلاة"},
    {L"Schedule unavailable", L"مواقيت الصلاة غير متاحة"},
    {L"Semi-bold", L"شبه عريض"},
    {L"Send test notification", L"إرسال إشعار تجريبي"},
    {L"Sep", L"سبتمبر"},
    {L"Settings", L"الإعدادات"},
    {L"Settings copied. Paste the JSON into the mod’s Advanced page in Windhawk.", L"تم نسخ الإعدادات. ألصق JSON في صفحة «متقدم» للإضافة في Windhawk."},
    {L"Sha'ban", L"شعبان"},
    {L"Shawwal", L"شوّال"},
    {L"Short units", L"وحدات مختصرة"},
    {L"Show AM/PM", L"عرض ص/م"},
    {L"Show Iqamah time", L"عرض وقت الإقامة"},
    {L"Show Shuruq and Imsak", L"عرض الشروق والإمساك"},
    {L"Show clock on primary monitor", L"عرض الساعة على الشاشة الرئيسية"},
    {L"Show clock on secondary monitors", L"عرض الساعة على الشاشات الثانوية"},
    {L"Show countdown", L"عرض العد التنازلي"},
    {L"Show next prayer", L"عرض الصلاة القادمة"},
    {L"Show next prayer time", L"عرض وقت الصلاة القادمة"},
    {L"Show pill border", L"عرض إطار الساعة"},
    {L"Show popup", L"عرض النافذة المنبثقة"},
    {L"Show popup border", L"عرض إطار النافذة"},
    {L"Show popup separators", L"عرض الفواصل في النافذة"},
    {L"Show prayer icons", L"عرض أيقونات الصلاة"},
    {L"Shuruq", L"الشروق"},
    {L"Slide", L"انزلاق"},
    {L"Soft Spring", L"ارتداد ناعم"},
    {L"Solid", L"لون مصمت"},
    {L"Square", L"مربع"},
    {L"Start after Now ends. Use 0 for Off.", L"تبدأ بعد انتهاء «الآن». استخدم ٠ للإيقاف."},
    {L"Start at adhan. A later iqamah keeps Now visible longer.", L"تبدأ عند الأذان. إذا تأخرت الإقامة، تبقى «الآن» ظاهرة مدة أطول."},
    {L"Submit a translation", L"إرسال ترجمة"},
    {L"Sun", L"الأحد"},
    {L"Switches between light and dark variants when the theme has both.", L"يبدّل بين النسختين الفاتحة والداكنة إذا كانت السمة توفرهما."},
    {L"Taskbar pill", L"ساعة شريط المهام"},
    {L"Taskbar pill colors", L"ألوان ساعة شريط المهام"},
    {L"Taskbar position", L"الموضع في شريط المهام"},
    {L"Test notification sent.", L"تم إرسال الإشعار التجريبي."},
    {L"Theme", L"السمة"},
    {L"Theme & colors", L"السمة والألوان"},
    {L"This is a test from Mawaqit Prayer Clock.", L"هذا إشعار تجريبي من ساعة مواقيت الصلاة."},
    {L"Thu", L"الخميس"},
    {L"Time format", L"تنسيق الوقت"},
    {L"Time passed", L"مضى وقت الأذان"},
    {L"Time passed reminder duration (minutes)", L"مدة التذكير بعد الأذان (بالدقائق)"},
    {L"Today", L"اليوم"},
    {L"Tomorrow", L"غدًا"},
    {L"Tomorrow unavailable", L"مواقيت الغد غير متاحة"},
    {L"Top", L"أعلى"},
    {L"Traditional Islamic", L"إسلامي تقليدي"},
    {L"Transparent", L"شفاف"},
    {L"Try a Windows notification without waiting for prayer time.", L"جرّب إشعار ويندوز دون انتظار وقت الصلاة."},
    {L"Tue", L"الثلاثاء"},
    {L"Typography", L"الخطوط"},
    {L"Unsaved changes", L"تغييرات غير محفوظة"},
    {L"Use 0 for automatic width, or set a fixed width from 190 to 400.", L"أدخل ٠ للعرض التلقائي، أو اختر عرضًا ثابتًا بين ١٩٠ و٤٠٠."},
    {L"Use 0 to keep the popup open until it is dismissed.", L"استخدم ٠ لإبقاء النافذة مفتوحة حتى تغلقها."},
    {L"Use Windhawk settings", L"استخدام إعدادات Windhawk"},
    {L"Wed", L"الأربعاء"},
    {L"Weekly (Default)", L"أسبوعيًا (افتراضي)"},
    {L"Windows / System", L"ويندوز / النظام"},
    {L"Yesterday", L"أمس"},
    {L"footer.duration", L"بعد {duration}"},
    {L"footer.heading", L"{prayer} الساعة {time}"},
    {L"footer.inline", L"{heading} {duration}"},
    {L"footer.tomorrow", L"غدًا: {heading}"},
    {L"h", L"س"},
    {L"hour", L"ساعة"},
    {L"hours", L"ساعات"},
    {L"m", L"د"},
    {L"minute", L"دقيقة"},
    {L"minutes", L"دقائق"},
    {L"notifications.mute", L"كتم إشعارات صلاة {prayer}"},
    {L"notifications.prayer-time", L"حان وقت صلاة {prayer}"},
    {L"notifications.unmute", L"إلغاء كتم إشعارات صلاة {prayer}"},
    {L"s", L"ث"},
    {L"second", L"ثانية"},
    {L"seconds", L"ثوانٍ"},
    {L"settings.custom-percent", L"{value}٪ (مخصص)"},
    {L"settings.invalid-value", L"تحقّق من قيمة «{setting}»."},
};
static constexpr Entry de[] = {
    {L" and ", L" und "},
    {L"1 second", L"1 Sekunde"},
    {L"10 seconds", L"10 Sekunden"},
    {L"100% (Recommended)", L"100 % (empfohlen)"},
    {L"12-hour", L"12 Stunden"},
    {L"24-hour", L"24 Stunden"},
    {L"250 ms", L"250 ms"},
    {L"3 seconds", L"3 Sekunden"},
    {L"30 seconds", L"30 Sekunden"},
    {L"5 seconds (Default)", L"5 Sekunden (Standard)"},
    {L"500 ms (Default)", L"500 ms (Standard)"},
    {L"750 ms", L"750 ms"},
    {L"AH", L"AH"},
    {L"Acrylic (experimental)", L"Acryl (experimentell)"},
    {L"Adaptive", L"Adaptiv"},
    {L"Advanced", L"Erweitert"},
    {L"After taskbar icons", L"Nach den Taskleistensymbolen"},
    {L"After tray icons", L"Nach den Infobereichssymbolen"},
    {L"Appearance", L"Darstellung"},
    {L"Apr", L"Apr."},
    {L"Asr", L"Asr"},
    {L"Attached corner style", L"Eckenstil beim Andocken"},
    {L"Attached pill", L"Angedockte Uhr"},
    {L"Attached to pill", L"An die Uhr angedockt"},
    {L"Attached to taskbar", L"An die Taskleiste angedockt"},
    {L"Aug", L"Aug."},
    {L"Automatic", L"Automatisch"},
    {L"Automatic light/dark theme", L"Automatisches Hell-/Dunkeldesign"},
    {L"Background opacity (%)", L"Deckkraft des Hintergrunds (%)"},
    {L"Background style", L"Hintergrundstil"},
    {L"Before Windows start", L"Vor der Startschaltfläche"},
    {L"Before system tray", L"Vor dem Infobereich"},
    {L"Before taskbar icons", L"Vor den Taskleistensymbolen"},
    {L"Behavior", L"Verhalten"},
    {L"Blur (experimental)", L"Weichzeichnung (experimentell)"},
    {L"Bold", L"Fett"},
    {L"Bold next prayer", L"Nächstes Gebet fett anzeigen"},
    {L"Border around next prayer", L"Rahmen um das nächste Gebet"},
    {L"Border opacity (%)", L"Deckkraft des Rahmens (%)"},
    {L"Bottom", L"Unten"},
    {L"Celestial (preview)", L"Himmelssymbole (Vorschau)"},
    {L"Clear local overrides and return to Windhawk settings.", L"Lokale Anpassungen entfernen und wieder die Windhawk-Einstellungen verwenden."},
    {L"Click again to clear local overrides and discard this draft.", L"Erneut klicken, um lokale Anpassungen zu entfernen und diesen Entwurf zu verwerfen."},
    {L"Clock", L"Uhr"},
    {L"Clock format", L"Uhrzeitformat"},
    {L"Compact", L"Kompakt"},
    {L"Content", L"Inhalt"},
    {L"Copy diagnostics", L"Diagnosedaten kopieren"},
    {L"Copy settings", L"Einstellungen kopieren"},
    {L"Copy the mod version, Windows build, and taskbar placement.", L"Mod-Version, Windows-Build und Taskleistenposition kopieren."},
    {L"Copy the settings as JSON, then paste them into the mod’s Advanced page in Windhawk.", L"Einstellungen als JSON kopieren und auf der Seite „Erweitert“ des Mods in Windhawk einfügen."},
    {L"Corner radius", L"Eckenradius"},
    {L"Could not clear local overrides.", L"Lokale Anpassungen konnten nicht entfernt werden."},
    {L"Could not complete the action.", L"Die Aktion konnte nicht abgeschlossen werden."},
    {L"Could not copy diagnostics.", L"Diagnosedaten konnten nicht kopiert werden."},
    {L"Could not copy settings.", L"Einstellungen konnten nicht kopiert werden."},
    {L"Could not copy settings. Check the draft values.", L"Einstellungen konnten nicht kopiert werden. Bitte die Werte im Entwurf prüfen."},
    {L"Could not discard draft.", L"Der Entwurf konnte nicht verworfen werden."},
    {L"Could not open GitHub.", L"GitHub konnte nicht geöffnet werden."},
    {L"Could not request a refresh.", L"Aktualisierung konnte nicht angefordert werden."},
    {L"Could not reset settings.", L"Einstellungen konnten nicht zurückgesetzt werden."},
    {L"Could not save local settings.", L"Die Einstellungen konnten nicht lokal gespeichert werden."},
    {L"Could not send the test notification. Check Windows notification settings.", L"Die Testbenachrichtigung konnte nicht gesendet werden. Prüfe die Windows-Benachrichtigungseinstellungen."},
    {L"Crescent and star", L"Mondsichel und Stern"},
    {L"Custom", L"Benutzerdefiniert"},
    {L"Daily (24 hours)", L"Täglich (24 Stunden)"},
    {L"Data & timing", L"Daten und Zeitsteuerung"},
    {L"Dec", L"Dez."},
    {L"Dhu al-Hijjah", L"Dhū l-Hiddscha"},
    {L"Dhu al-Qi'dah", L"Dhū l-Qaʿda"},
    {L"Dhuhr", L"Dhuhr"},
    {L"Diagnostics copied.", L"Diagnosedaten kopiert."},
    {L"Discard changes", L"Änderungen verwerfen"},
    {L"Display language", L"Anzeigesprache"},
    {L"Draft discarded.", L"Entwurf verworfen."},
    {L"Dynamic center (experimental)", L"Dynamische Zentrierung (experimentell)"},
    {L"Emerald Mosque", L"Smaragdmoschee"},
    {L"English", L"English"},
    {L"Every 2 weeks", L"Alle 2 Wochen"},
    {L"Every 3 days", L"Alle 3 Tage"},
    {L"Fade", L"Überblenden"},
    {L"Fajr", L"Fadschr"},
    {L"Fajr ends", L"Ende der Fadschr-Zeit"},
    {L"Feb", L"Feb."},
    {L"Fetch the latest schedule now using your active mosque.", L"Die neuesten Gebetszeiten der ausgewählten Moschee jetzt abrufen."},
    {L"Floating", L"Schwebend"},
    {L"Floating pill", L"Schwebende Uhr"},
    {L"Follow Windows", L"Windows-Sprache verwenden"},
    {L"Follow pill", L"Taskleistenuhr übernehmen"},
    {L"Follow the taskbar pill opacity or set a separate value.", L"Deckkraft der Taskleistenuhr übernehmen oder einen eigenen Wert festlegen."},
    {L"Font size", L"Schriftgröße"},
    {L"Font weight", L"Schriftstärke"},
    {L"Footer countdown format", L"Countdownformat in der Fußzeile"},
    {L"Fri", L"Fr"},
    {L"From theme", L"Aus dem Design"},
    {L"Full", L"Vollständig"},
    {L"Full words", L"Ausgeschriebene Einheiten"},
    {L"Get Windows alerts at prayer time. Use the bells in the schedule to mute individual prayers.", L"Erhalte Windows-Benachrichtigungen zur Gebetszeit. Über die Glocken im Gebetsplan lassen sich einzelne Gebete stummschalten."},
    {L"Grand mosque", L"Große Moschee"},
    {L"Help & diagnostics", L"Hilfe und Diagnose"},
    {L"Help & feedback", L"Hilfe und Feedback"},
    {L"Highlight next prayer", L"Nächstes Gebet hervorheben"},
    {L"Highlight opacity (%)", L"Deckkraft der Hervorhebung (%)"},
    {L"Hijri date in pill", L"Hidschra-Datum in der Uhr"},
    {L"Hijri date in popup", L"Hidschra-Datum im Fenster"},
    {L"Hover close delay (ms)", L"Schließverzögerung nach dem Zeigen (ms)"},
    {L"Hover open delay (ms)", L"Öffnungsverzögerung beim Zeigen (ms)"},
    {L"How often to refresh the prayer schedule, in hours.", L"Legt fest, wie oft Gebetszeiten und verfügbare Sprachen geprüft werden (in Stunden)."},
    {L"How to enter margins", L"Außenabstände eingeben"},
    {L"Icon", L"Symbol"},
    {L"Imsak", L"Imsak"},
    {L"Install or update a local translation pack.", L"Ein lokales Sprachpaket installieren oder aktualisieren."},
    {L"Iqamah font scale (%)", L"Schriftskalierung der Iqama (%)"},
    {L"Isha", L"Ischa"},
    {L"Issue draft opened in your browser.", L"Der Issue-Entwurf wurde im Browser geöffnet."},
    {L"Jan", L"Jan."},
    {L"Jul", L"Juli"},
    {L"Jumada al-Akhirah", L"Dschumādā ath-Thāniya"},
    {L"Jumada al-Ula", L"Dschumādā al-Ūlā"},
    {L"Jun", L"Juni"},
    {L"Keep at least one display enabled so you can reopen Settings.", L"Mindestens einen Bildschirm aktiviert lassen, damit sich die Einstellungen erneut öffnen lassen."},
    {L"Languages", L"Sprachen"},
    {L"Layout", L"Layout"},
    {L"Layout & typography", L"Layout und Typografie"},
    {L"Left", L"Links"},
    {L"Loading schedule", L"Gebetszeiten werden geladen"},
    {L"Loading...", L"Wird geladen …"},
    {L"Local settings", L"Lokale Einstellungen"},
    {L"Maghrib", L"Maghrib"},
    {L"Mar", L"März"},
    {L"Margin (left, top, right, bottom)", L"Außenabstand (links, oben, rechts, unten)"},
    {L"Margins move the pill relative to its taskbar position. For example, set Bottom to 4 to add four units below the pill. Each value can be from −100 to 100.", L"Außenabstände verschieben die Uhr relativ zu ihrer Position auf der Taskleiste. Mit dem Wert 4 bei „Unten“ kommen beispielsweise vier Einheiten unter der Uhr hinzu. Jeder Wert kann zwischen −100 und 100 liegen."},
    {L"Mark prayers locally and show a reminder after Now ends.", L"Gebete lokal abhaken und nach Ablauf von „Jetzt“ eine Erinnerung anzeigen."},
    {L"Mawaqit Prayer Clock Settings", L"Einstellungen der Mawaqit-Gebetsuhr"},
    {L"Mawaqit mosque identifier or URL", L"Mawaqit-Moscheekennung oder URL"},
    {L"May", L"Mai"},
    {L"Medium", L"Mittel"},
    {L"Minimum Now duration (minutes)", L"Mindestdauer für „Jetzt“ (Minuten)"},
    {L"Mon", L"Mo"},
    {L"Monochrome", L"Monochrom"},
    {L"Mosque", L"Moschee"},
    {L"Mosque name", L"Name der Moschee"},
    {L"Mosque, theme and displays", L"Moschee, Design und Bildschirme"},
    {L"Muharram", L"Muharram"},
    {L"Name", L"Name"},
    {L"Name and icon", L"Name und Symbol"},
    {L"Nederlands", L"Nederlands"},
    {L"Next prayer highlight background", L"Hintergrund der Hervorhebung des nächsten Gebets"},
    {L"Next prayer highlight border", L"Rahmen der Hervorhebung des nächsten Gebets"},
    {L"Next prayer highlight text", L"Text der Hervorhebung des nächsten Gebets"},
    {L"Next prayer icon style", L"Symbolstil für das nächste Gebet"},
    {L"No delay", L"Keine Verzögerung"},
    {L"No unsaved changes", L"Keine ungespeicherten Änderungen"},
    {L"No unsaved changes.", L"Keine ungespeicherten Änderungen."},
    {L"None", L"Keine"},
    {L"Normal", L"Normal"},
    {L"Nov", L"Nov."},
    {L"Now", L"Jetzt"},
    {L"Now using Windhawk settings.", L"Jetzt werden die Windhawk-Einstellungen verwendet."},
    {L"Numeric", L"Numerisch"},
    {L"Oct", L"Okt."},
    {L"Off", L"Aus"},
    {L"Only affects the taskbar time. The countdown and popup schedule stay unchanged.", L"Betrifft nur die Uhrzeit in der Taskleiste. Countdown und Gebetszeiten im Fenster bleiben unverändert."},
    {L"Open Quick setup → Display language to see what’s available.", L"Öffne Schnelleinrichtung → Anzeigesprache, um die verfügbaren Sprachen und Updates zu sehen."},
    {L"Open a GitHub bug report draft.", L"Einen Entwurf für einen Fehlerbericht auf GitHub öffnen."},
    {L"Open a GitHub draft and attach your language pack.", L"Einen Entwurf auf GitHub öffnen und das Sprachpaket anhängen."},
    {L"Open a GitHub feature request draft.", L"Einen Entwurf für einen Funktionswunsch auf GitHub öffnen."},
    {L"Open hands (Du’a)", L"Offene Hände (Du’a)"},
    {L"Open popup when hovering over clock", L"Beim Zeigen auf die Uhr öffnen"},
    {L"Padding (left, top, right, bottom)", L"Innenabstand (links, oben, rechts, unten)"},
    {L"Pill Hijri date", L"Hidschra-Datum in der Uhr"},
    {L"Pill Iqamah", L"Iqama in der Uhr"},
    {L"Pill background", L"Hintergrund der Uhr"},
    {L"Pill border", L"Rahmen der Uhr"},
    {L"Pill countdown", L"Countdown in der Uhr"},
    {L"Pill height", L"Höhe der Uhr"},
    {L"Pill icon", L"Symbol der Uhr"},
    {L"Pill layout", L"Layout der Uhr"},
    {L"Pill prayer text", L"Gebetsname in der Uhr"},
    {L"Pill separator", L"Trennlinie in der Uhr"},
    {L"Pill text shadow", L"Textschatten der Uhr"},
    {L"Pill width", L"Breite der Uhr"},
    {L"Popup", L"Gebetsfenster"},
    {L"Popup Hijri date", L"Hidschra-Datum im Fenster"},
    {L"Popup Iqamah", L"Iqama im Fenster"},
    {L"Popup animation", L"Fensteranimation"},
    {L"Popup auto-close (seconds, 0 = disabled)", L"Automatisch schließen (Sekunden, 0 = aus)"},
    {L"Popup background", L"Hintergrund des Fensters"},
    {L"Popup background material", L"Hintergrundmaterial des Fensters"},
    {L"Popup background opacity mode", L"Modus für die Deckkraft des Fensterhintergrunds"},
    {L"Popup border", L"Rahmen des Fensters"},
    {L"Popup colors", L"Fensterfarben"},
    {L"Popup dividers", L"Trennlinien im Fenster"},
    {L"Popup footer", L"Fußzeile des Fensters"},
    {L"Popup highlight & footer", L"Hervorhebung und Fußzeile"},
    {L"Popup main text", L"Haupttext des Fensters"},
    {L"Popup placement", L"Fensterposition"},
    {L"Popup scale (%)", L"Fensterskalierung (%)"},
    {L"Popup secondary text", L"Sekundärtext des Fensters"},
    {L"Popup text shadow", L"Textschatten im Fenster"},
    {L"Prayer icons", L"Gebetssymbole"},
    {L"Prayer notification test", L"Test der Gebetsbenachrichtigungen"},
    {L"Prayer notifications", L"Gebetsbenachrichtigungen"},
    {L"Prayer period", L"Gebetsabschnitt"},
    {L"Prayer schedule", L"Gebetszeiten"},
    {L"Prayer times refresh requested.", L"Aktualisierung der Gebetszeiten angefordert."},
    {L"Prayer tracker", L"Gebete abhaken"},
    {L"Quick setup", L"Schnelleinrichtung"},
    {L"Rabi' al-Awwal", L"Rabīʿ al-awwal"},
    {L"Rabi' al-Thani", L"Rabīʿ ath-thānī"},
    {L"Rajab", L"Radschab"},
    {L"Ramadan", L"Ramadan"},
    {L"Refresh interval (hours)", L"Aktualisierungsintervall (Stunden)"},
    {L"Refresh prayer times", L"Gebetszeiten aktualisieren"},
    {L"Report a bug", L"Fehler melden"},
    {L"Request a feature", L"Funktion vorschlagen"},
    {L"Reset to theme", L"Auf Designwert zurücksetzen"},
    {L"Reveal", L"Aufdecken"},
    {L"Reveal & Settle", L"Aufdecken und Einrasten"},
    {L"Right", L"Rechts"},
    {L"Rounded", L"Abgerundet"},
    {L"Safar", L"Safar"},
    {L"Sat", L"Sa"},
    {L"Save to Windhawk", L"In Windhawk speichern"},
    {L"Windhawk settings", L"Windhawk-Einstellungen"},
    {L"Saving to Windhawk. Check for a Windows approval prompt.", L"Wird in Windhawk gespeichert. Achte auf eine Windows-Bestätigungsanfrage."},
    {L"Saved to Windhawk.", L"In Windhawk gespeichert."},
    {L"Saved to Windhawk. Newer changes are still unsaved.", L"In Windhawk gespeichert. Neuere Änderungen sind noch nicht gespeichert."},
    {L"Save canceled. Your unsaved changes are still active.", L"Speichern abgebrochen. Deine ungespeicherten Änderungen sind weiterhin aktiv."},
    {L"Could not save to Windhawk.", L"Speichern in Windhawk fehlgeschlagen."},
    {L"Saved to Windhawk, but old local overrides could not be cleared.", L"In Windhawk gespeichert. Alte lokale Überschreibungen konnten nicht gelöscht werden."},
    {L"Saving to portable Windhawk requires windhawk-cli. Use Copy settings to import manually.", L"Das Speichern in portablem Windhawk erfordert windhawk-cli. Verwende „Einstellungen kopieren“ für den manuellen Import."},
    {L"Could not locate Windhawk settings.", L"Die Windhawk-Einstellungen wurden nicht gefunden."},
    {L"Could not verify the saved settings in Windhawk.", L"Die in Windhawk gespeicherten Einstellungen konnten nicht überprüft werden."},
    {L"Saved locally.", L"Lokal gespeichert."},
    {L"Scale & Fade", L"Skalieren und überblenden"},
    {L"Schedule icon style", L"Symbolstil für Gebetszeiten"},
    {L"Schedule unavailable", L"Gebetszeiten nicht verfügbar"},
    {L"Semi-bold", L"Halbfett"},
    {L"Send test notification", L"Testbenachrichtigung senden"},
    {L"Sep", L"Sept."},
    {L"Settings", L"Einstellungen"},
    {L"Settings copied. Paste the JSON into the mod’s Advanced page in Windhawk.", L"Einstellungen kopiert. Das JSON auf der Seite „Erweitert“ des Mods in Windhawk einfügen."},
    {L"Sha'ban", L"Schaʿbān"},
    {L"Shawwal", L"Schawwāl"},
    {L"Short units", L"Abgekürzte Einheiten"},
    {L"Show AM/PM", L"AM/PM anzeigen"},
    {L"Show Iqamah time", L"Iqama-Zeit anzeigen"},
    {L"Show Shuruq and Imsak", L"Schuruq und Imsak anzeigen"},
    {L"Show clock on primary monitor", L"Uhr auf dem Hauptbildschirm anzeigen"},
    {L"Show clock on secondary monitors", L"Uhr auf weiteren Bildschirmen anzeigen"},
    {L"Show countdown", L"Countdown anzeigen"},
    {L"Show next prayer", L"Nächstes Gebet anzeigen"},
    {L"Show next prayer time", L"Uhrzeit des nächsten Gebets anzeigen"},
    {L"Show pill border", L"Rahmen der Uhr anzeigen"},
    {L"Show popup", L"Gebetsfenster anzeigen"},
    {L"Show popup border", L"Fensterrahmen anzeigen"},
    {L"Show popup separators", L"Trennlinien im Fenster anzeigen"},
    {L"Show prayer icons", L"Gebetssymbole anzeigen"},
    {L"Shuruq", L"Schuruq"},
    {L"Slide", L"Gleiten"},
    {L"Soft Spring", L"Sanftes Federn"},
    {L"Solid", L"Einfarbig"},
    {L"Square", L"Eckig"},
    {L"Start after Now ends. Use 0 for Off.", L"Beginnt nach Ablauf von „Jetzt“. Mit 0 deaktivieren."},
    {L"Start at adhan. A later iqamah keeps Now visible longer.", L"Beginnt mit dem Adhan. Eine spätere Iqama verlängert „Jetzt“."},
    {L"Submit a translation", L"Übersetzung einreichen"},
    {L"Sun", L"So"},
    {L"Switches between light and dark variants when the theme has both.", L"Wechselt zwischen hellen und dunklen Varianten, wenn das Design beide anbietet."},
    {L"Taskbar pill", L"Taskleistenuhr"},
    {L"Taskbar pill colors", L"Farben der Taskleistenuhr"},
    {L"Taskbar position", L"Position in der Taskleiste"},
    {L"Test notification sent.", L"Testbenachrichtigung gesendet."},
    {L"Theme", L"Design"},
    {L"Theme & colors", L"Design und Farben"},
    {L"This is a test from Mawaqit Prayer Clock.", L"Dies ist ein Test der Mawaqit-Gebetsuhr."},
    {L"Thu", L"Do"},
    {L"Time format", L"Zeitformat"},
    {L"Time passed", L"Zeit bereits verstrichen"},
    {L"Time passed reminder duration (minutes)", L"Dauer der Erinnerung nach Gebetsbeginn (Minuten)"},
    {L"Today", L"Heute"},
    {L"Tomorrow", L"Morgen"},
    {L"Tomorrow unavailable", L"Gebetszeiten für morgen nicht verfügbar"},
    {L"Top", L"Oben"},
    {L"Traditional Islamic", L"Traditionell islamisch"},
    {L"Transparent", L"Transparent"},
    {L"Try a Windows notification without waiting for prayer time.", L"Teste eine Windows-Benachrichtigung, ohne auf die Gebetszeit zu warten."},
    {L"Tue", L"Di"},
    {L"Typography", L"Typografie"},
    {L"Unsaved changes", L"Ungespeicherte Änderungen"},
    {L"Use 0 for automatic width, or set a fixed width from 190 to 400.", L"Für automatische Breite 0 eingeben oder eine feste Breite von 190 bis 400 wählen."},
    {L"Use 0 to keep the popup open until it is dismissed.", L"Mit 0 bleibt das Fenster bis zum manuellen Schließen geöffnet."},
    {L"Use Windhawk settings", L"Windhawk-Einstellungen verwenden"},
    {L"Wed", L"Mi"},
    {L"Weekly (Default)", L"Wöchentlich (Standard)"},
    {L"Windows / System", L"Windows / System"},
    {L"Yesterday", L"Gestern"},
    {L"footer.duration", L"in {duration}"},
    {L"footer.heading", L"{prayer} um {time}"},
    {L"footer.inline", L"{heading} {duration}"},
    {L"footer.tomorrow", L"Morgen: {heading}"},
    {L"h", L"h"},
    {L"hour", L"Stunde"},
    {L"hours", L"Stunden"},
    {L"m", L"min"},
    {L"minute", L"Minute"},
    {L"minutes", L"Minuten"},
    {L"notifications.mute", L"Benachrichtigungen für {prayer} stummschalten"},
    {L"notifications.prayer-time", L"Zeit für {prayer}"},
    {L"notifications.unmute", L"Benachrichtigungen für {prayer} wieder einschalten"},
    {L"s", L"s"},
    {L"second", L"Sekunde"},
    {L"seconds", L"Sekunden"},
    {L"settings.custom-percent", L"{value} % (benutzerdefiniert)"},
    {L"settings.invalid-value", L"Bitte den Wert für „{setting}“ prüfen."},
};
static constexpr Entry fr[] = {
    {L" and ", L" et "},
    {L"1 second", L"1 seconde"},
    {L"10 seconds", L"10 secondes"},
    {L"100% (Recommended)", L"100 % (recommandé)"},
    {L"12-hour", L"12 heures"},
    {L"24-hour", L"24 heures"},
    {L"250 ms", L"250 ms"},
    {L"3 seconds", L"3 secondes"},
    {L"30 seconds", L"30 secondes"},
    {L"5 seconds (Default)", L"5 secondes (par défaut)"},
    {L"500 ms (Default)", L"500 ms (par défaut)"},
    {L"750 ms", L"750 ms"},
    {L"AH", L"AH"},
    {L"Acrylic (experimental)", L"Acrylique (expérimental)"},
    {L"Adaptive", L"Adaptatif"},
    {L"Advanced", L"Avancé"},
    {L"After taskbar icons", L"Après les icônes de la barre des tâches"},
    {L"After tray icons", L"Après les icônes de notification"},
    {L"Appearance", L"Apparence"},
    {L"Apr", L"avr."},
    {L"Asr", L"Asr"},
    {L"Attached corner style", L"Style des coins en mode ancré"},
    {L"Attached pill", L"Horloge ancrée"},
    {L"Attached to pill", L"Ancrée à l’horloge"},
    {L"Attached to taskbar", L"Ancrée à la barre des tâches"},
    {L"Aug", L"août"},
    {L"Automatic", L"Automatique"},
    {L"Automatic light/dark theme", L"Thème clair/sombre automatique"},
    {L"Background opacity (%)", L"Opacité de l’arrière-plan (%)"},
    {L"Background style", L"Style de l’arrière-plan"},
    {L"Before Windows start", L"Avant le bouton Démarrer"},
    {L"Before system tray", L"Avant la zone de notification"},
    {L"Before taskbar icons", L"Avant les icônes de la barre des tâches"},
    {L"Behavior", L"Comportement"},
    {L"Blur (experimental)", L"Flou (expérimental)"},
    {L"Bold", L"Gras"},
    {L"Bold next prayer", L"Afficher la prochaine prière en gras"},
    {L"Border around next prayer", L"Bordure de la prochaine prière"},
    {L"Border opacity (%)", L"Opacité de la bordure (%)"},
    {L"Bottom", L"Bas"},
    {L"Celestial (preview)", L"Icônes célestes (aperçu)"},
    {L"Clear local overrides and return to Windhawk settings.", L"Effacez les réglages locaux et revenez aux paramètres de Windhawk."},
    {L"Click again to clear local overrides and discard this draft.", L"Cliquez de nouveau pour effacer les réglages locaux et abandonner ce brouillon."},
    {L"Clock", L"Horloge"},
    {L"Clock format", L"Format de l’horloge"},
    {L"Compact", L"Compact"},
    {L"Content", L"Contenu"},
    {L"Copy diagnostics", L"Copier les diagnostics"},
    {L"Copy settings", L"Copier les paramètres"},
    {L"Copy the mod version, Windows build, and taskbar placement.", L"Copiez la version du mod, la build de Windows et la position dans la barre des tâches."},
    {L"Copy the settings as JSON, then paste them into the mod’s Advanced page in Windhawk.", L"Copiez les paramètres au format JSON, puis collez-les dans la page Avancé du mod dans Windhawk."},
    {L"Corner radius", L"Rayon des coins"},
    {L"Could not clear local overrides.", L"Impossible d’effacer les réglages locaux."},
    {L"Could not complete the action.", L"Impossible de terminer l’action."},
    {L"Could not copy diagnostics.", L"Impossible de copier les diagnostics."},
    {L"Could not copy settings.", L"Impossible de copier les paramètres."},
    {L"Could not copy settings. Check the draft values.", L"Impossible de copier les paramètres. Vérifiez les valeurs du brouillon."},
    {L"Could not discard draft.", L"Impossible d’abandonner le brouillon."},
    {L"Could not open GitHub.", L"Impossible d’ouvrir GitHub."},
    {L"Could not request a refresh.", L"Impossible de demander l’actualisation."},
    {L"Could not reset settings.", L"Impossible de réinitialiser les paramètres."},
    {L"Could not save local settings.", L"Impossible d’enregistrer les paramètres localement."},
    {L"Could not send the test notification. Check Windows notification settings.", L"Impossible d’envoyer la notification de test. Vérifiez les paramètres de notification de Windows."},
    {L"Crescent and star", L"Croissant et étoile"},
    {L"Custom", L"Personnalisé"},
    {L"Daily (24 hours)", L"Chaque jour (24 heures)"},
    {L"Data & timing", L"Données et horaires"},
    {L"Dec", L"déc."},
    {L"Dhu al-Hijjah", L"Dhou al-hijja"},
    {L"Dhu al-Qi'dah", L"Dhou al-qi’da"},
    {L"Dhuhr", L"Dhohr"},
    {L"Diagnostics copied.", L"Diagnostics copiés."},
    {L"Discard changes", L"Annuler les modifications"},
    {L"Display language", L"Langue d’affichage"},
    {L"Draft discarded.", L"Brouillon abandonné."},
    {L"Dynamic center (experimental)", L"Centrage dynamique (expérimental)"},
    {L"Emerald Mosque", L"Mosquée émeraude"},
    {L"English", L"English"},
    {L"Every 2 weeks", L"Toutes les 2 semaines"},
    {L"Every 3 days", L"Tous les 3 jours"},
    {L"Fade", L"Fondu"},
    {L"Fajr", L"Fajr"},
    {L"Fajr ends", L"Fin du Fajr"},
    {L"Feb", L"févr."},
    {L"Fetch the latest schedule now using your active mosque.", L"Récupérez les derniers horaires de la mosquée sélectionnée."},
    {L"Floating", L"Flottante"},
    {L"Floating pill", L"Horloge flottante"},
    {L"Follow Windows", L"Suivre la langue de Windows"},
    {L"Follow pill", L"Suivre l’horloge de la barre des tâches"},
    {L"Follow the taskbar pill opacity or set a separate value.", L"Reprenez l’opacité de l’horloge de la barre des tâches ou définissez une autre valeur."},
    {L"Font size", L"Taille de police"},
    {L"Font weight", L"Graisse de la police"},
    {L"Footer countdown format", L"Format du compte à rebours en bas"},
    {L"Fri", L"ven."},
    {L"From theme", L"Du thème"},
    {L"Full", L"Complet"},
    {L"Full words", L"En toutes lettres"},
    {L"Get Windows alerts at prayer time. Use the bells in the schedule to mute individual prayers.", L"Recevez une notification Windows à l’heure de la prière. Utilisez les cloches du calendrier pour désactiver les notifications de chaque prière."},
    {L"Grand mosque", L"Grande mosquée"},
    {L"Help & diagnostics", L"Aide et diagnostic"},
    {L"Help & feedback", L"Aide et commentaires"},
    {L"Highlight next prayer", L"Mettre en évidence la prochaine prière"},
    {L"Highlight opacity (%)", L"Opacité de la mise en évidence (%)"},
    {L"Hijri date in pill", L"Date hégirienne dans l’horloge"},
    {L"Hijri date in popup", L"Date hégirienne dans la fenêtre"},
    {L"Hover close delay (ms)", L"Délai de fermeture après survol (ms)"},
    {L"Hover open delay (ms)", L"Délai d’ouverture au survol (ms)"},
    {L"How often to refresh the prayer schedule, in hours.", L"Fréquence, en heures, de l’actualisation des horaires de prière et de la vérification des langues disponibles."},
    {L"How to enter margins", L"Comment saisir les marges"},
    {L"Icon", L"Icône"},
    {L"Imsak", L"Imsak"},
    {L"Install or update a local translation pack.", L"Installer ou mettre à jour un pack de langue local."},
    {L"Iqamah font scale (%)", L"Taille du texte de l’iqama (%)"},
    {L"Isha", L"Icha"},
    {L"Issue draft opened in your browser.", L"Le brouillon a été ouvert dans votre navigateur."},
    {L"Jan", L"janv."},
    {L"Jul", L"juil."},
    {L"Jumada al-Akhirah", L"Joumada ath-thania"},
    {L"Jumada al-Ula", L"Joumada al-oula"},
    {L"Jun", L"juin"},
    {L"Keep at least one display enabled so you can reopen Settings.", L"Laissez au moins un écran activé pour pouvoir rouvrir les paramètres."},
    {L"Languages", L"Langues"},
    {L"Layout", L"Disposition"},
    {L"Layout & typography", L"Disposition et typographie"},
    {L"Left", L"Gauche"},
    {L"Loading schedule", L"Chargement des horaires"},
    {L"Loading...", L"Chargement…"},
    {L"Local settings", L"Paramètres locaux"},
    {L"Maghrib", L"Maghrib"},
    {L"Mar", L"mars"},
    {L"Margin (left, top, right, bottom)", L"Marge (gauche, haut, droite, bas)"},
    {L"Margins move the pill relative to its taskbar position. For example, set Bottom to 4 to add four units below the pill. Each value can be from −100 to 100.", L"Les marges déplacent l’horloge par rapport à sa position dans la barre des tâches. Par exemple, réglez Bas sur 4 pour ajouter quatre unités sous l’horloge. Chaque valeur peut aller de −100 à 100."},
    {L"Mark prayers locally and show a reminder after Now ends.", L"Cochez les prières localement et affichez un rappel à la fin de « Maintenant »."},
    {L"Mawaqit Prayer Clock Settings", L"Paramètres de l’horloge de prière Mawaqit"},
    {L"Mawaqit mosque identifier or URL", L"Identifiant ou URL de la mosquée Mawaqit"},
    {L"May", L"mai"},
    {L"Medium", L"Moyen"},
    {L"Minimum Now duration (minutes)", L"Durée minimale de « Maintenant » (minutes)"},
    {L"Mon", L"lun."},
    {L"Monochrome", L"Monochrome"},
    {L"Mosque", L"Mosquée"},
    {L"Mosque name", L"Nom de la mosquée"},
    {L"Mosque, theme and displays", L"Mosquée, thème et écrans"},
    {L"Muharram", L"Mouharram"},
    {L"Name", L"Nom"},
    {L"Name and icon", L"Nom et icône"},
    {L"Nederlands", L"Nederlands"},
    {L"Next prayer highlight background", L"Fond de la mise en évidence de la prochaine prière"},
    {L"Next prayer highlight border", L"Bordure de la mise en évidence de la prochaine prière"},
    {L"Next prayer highlight text", L"Texte de la mise en évidence de la prochaine prière"},
    {L"Next prayer icon style", L"Style de l’icône de la prochaine prière"},
    {L"No delay", L"Sans délai"},
    {L"No unsaved changes", L"Aucune modification non enregistrée"},
    {L"No unsaved changes.", L"Aucune modification non enregistrée."},
    {L"None", L"Aucun"},
    {L"Normal", L"Normal"},
    {L"Nov", L"nov."},
    {L"Now", L"Maintenant"},
    {L"Now using Windhawk settings.", L"Les paramètres de Windhawk sont désormais utilisés."},
    {L"Numeric", L"Numérique"},
    {L"Oct", L"oct."},
    {L"Off", L"Désactivé"},
    {L"Only affects the taskbar time. The countdown and popup schedule stay unchanged.", L"Affecte uniquement l’heure dans la barre des tâches. Le compte à rebours et les horaires de la fenêtre restent inchangés."},
    {L"Open Quick setup → Display language to see what’s available.", L"Ouvrez Configuration rapide → Langue d’affichage pour voir les nouveautés."},
    {L"Open a GitHub bug report draft.", L"Ouvrez un brouillon de signalement de bogue sur GitHub."},
    {L"Open a GitHub draft and attach your language pack.", L"Ouvrez un brouillon sur GitHub et joignez votre pack de langue."},
    {L"Open a GitHub feature request draft.", L"Ouvrez un brouillon de demande de fonctionnalité sur GitHub."},
    {L"Open hands (Du’a)", L"Mains ouvertes (dou’a)"},
    {L"Open popup when hovering over clock", L"Ouvrir au survol de l’horloge"},
    {L"Padding (left, top, right, bottom)", L"Marge intérieure (gauche, haut, droite, bas)"},
    {L"Pill Hijri date", L"Date hégirienne de l’horloge"},
    {L"Pill Iqamah", L"Iqama dans l’horloge"},
    {L"Pill background", L"Arrière-plan de l’horloge"},
    {L"Pill border", L"Bordure de l’horloge"},
    {L"Pill countdown", L"Compte à rebours de l’horloge"},
    {L"Pill height", L"Hauteur de l’horloge"},
    {L"Pill icon", L"Icône de l’horloge"},
    {L"Pill layout", L"Disposition de l’horloge"},
    {L"Pill prayer text", L"Nom de la prière dans l’horloge"},
    {L"Pill separator", L"Séparateur de l’horloge"},
    {L"Pill text shadow", L"Ombre du texte de l’horloge"},
    {L"Pill width", L"Largeur de l’horloge"},
    {L"Popup", L"Fenêtre contextuelle"},
    {L"Popup Hijri date", L"Date hégirienne dans la fenêtre"},
    {L"Popup Iqamah", L"Iqama dans la fenêtre"},
    {L"Popup animation", L"Animation de la fenêtre"},
    {L"Popup auto-close (seconds, 0 = disabled)", L"Fermeture automatique (secondes, 0 = désactivée)"},
    {L"Popup background", L"Arrière-plan de la fenêtre"},
    {L"Popup background material", L"Matériau d’arrière-plan de la fenêtre"},
    {L"Popup background opacity mode", L"Mode d’opacité de l’arrière-plan de la fenêtre"},
    {L"Popup border", L"Bordure de la fenêtre"},
    {L"Popup colors", L"Couleurs de la fenêtre"},
    {L"Popup dividers", L"Séparateurs de la fenêtre"},
    {L"Popup footer", L"Pied de la fenêtre"},
    {L"Popup highlight & footer", L"Mise en évidence et pied de la fenêtre"},
    {L"Popup main text", L"Texte principal de la fenêtre"},
    {L"Popup placement", L"Placement de la fenêtre"},
    {L"Popup scale (%)", L"Échelle de la fenêtre (%)"},
    {L"Popup secondary text", L"Texte secondaire de la fenêtre"},
    {L"Popup text shadow", L"Ombre du texte de la fenêtre"},
    {L"Prayer icons", L"Icônes de prière"},
    {L"Prayer notification test", L"Test des notifications de prière"},
    {L"Prayer notifications", L"Notifications de prière"},
    {L"Prayer period", L"Moment de la prière"},
    {L"Prayer schedule", L"Horaires de prière"},
    {L"Prayer times refresh requested.", L"Actualisation des horaires demandée."},
    {L"Prayer tracker", L"Suivi des prières"},
    {L"Quick setup", L"Configuration rapide"},
    {L"Rabi' al-Awwal", L"Rabi al-awwal"},
    {L"Rabi' al-Thani", L"Rabi ath-thani"},
    {L"Rajab", L"Rajab"},
    {L"Ramadan", L"Ramadan"},
    {L"Refresh interval (hours)", L"Intervalle d’actualisation (heures)"},
    {L"Refresh prayer times", L"Actualiser les horaires"},
    {L"Report a bug", L"Signaler un bogue"},
    {L"Request a feature", L"Suggérer une fonctionnalité"},
    {L"Reset to theme", L"Rétablir la valeur du thème"},
    {L"Reveal", L"Dévoilement"},
    {L"Reveal & Settle", L"Dévoilement et stabilisation"},
    {L"Right", L"Droite"},
    {L"Rounded", L"Arrondi"},
    {L"Safar", L"Safar"},
    {L"Sat", L"sam."},
    {L"Save to Windhawk", L"Enregistrer dans Windhawk"},
    {L"Windhawk settings", L"Paramètres Windhawk"},
    {L"Saving to Windhawk. Check for a Windows approval prompt.", L"Enregistrement dans Windhawk. Vérifiez si Windows demande une autorisation."},
    {L"Saved to Windhawk.", L"Enregistré dans Windhawk."},
    {L"Saved to Windhawk. Newer changes are still unsaved.", L"Enregistré dans Windhawk. Les modifications plus récentes restent non enregistrées."},
    {L"Save canceled. Your unsaved changes are still active.", L"Enregistrement annulé. Vos modifications non enregistrées restent actives."},
    {L"Could not save to Windhawk.", L"Impossible d’enregistrer dans Windhawk."},
    {L"Saved to Windhawk, but old local overrides could not be cleared.", L"Enregistré dans Windhawk, mais les remplacements locaux précédents n’ont pas pu être effacés."},
    {L"Saving to portable Windhawk requires windhawk-cli. Use Copy settings to import manually.", L"L’enregistrement dans Windhawk portable nécessite windhawk-cli. Utilisez « Copier les paramètres » pour les importer manuellement."},
    {L"Could not locate Windhawk settings.", L"Impossible de trouver les paramètres de Windhawk."},
    {L"Could not verify the saved settings in Windhawk.", L"Impossible de vérifier les paramètres enregistrés dans Windhawk."},
    {L"Saved locally.", L"Enregistré localement."},
    {L"Scale & Fade", L"Mise à l’échelle et fondu"},
    {L"Schedule icon style", L"Style des icônes du calendrier de prière"},
    {L"Schedule unavailable", L"Horaires indisponibles"},
    {L"Semi-bold", L"Semi-gras"},
    {L"Send test notification", L"Envoyer une notification de test"},
    {L"Sep", L"sept."},
    {L"Settings", L"Paramètres"},
    {L"Settings copied. Paste the JSON into the mod’s Advanced page in Windhawk.", L"Paramètres copiés. Collez le JSON dans la page Avancé du mod dans Windhawk."},
    {L"Sha'ban", L"Chaabane"},
    {L"Shawwal", L"Chawwal"},
    {L"Short units", L"Unités abrégées"},
    {L"Show AM/PM", L"Afficher AM/PM"},
    {L"Show Iqamah time", L"Afficher l’heure de l’iqama"},
    {L"Show Shuruq and Imsak", L"Afficher le chourouq et l’imsak"},
    {L"Show clock on primary monitor", L"Afficher l’horloge sur l’écran principal"},
    {L"Show clock on secondary monitors", L"Afficher l’horloge sur les écrans secondaires"},
    {L"Show countdown", L"Afficher le compte à rebours"},
    {L"Show next prayer", L"Afficher la prochaine prière"},
    {L"Show next prayer time", L"Afficher l’heure de la prochaine prière"},
    {L"Show pill border", L"Afficher la bordure de l’horloge"},
    {L"Show popup", L"Afficher la fenêtre contextuelle"},
    {L"Show popup border", L"Afficher la bordure de la fenêtre"},
    {L"Show popup separators", L"Afficher les séparateurs dans la fenêtre"},
    {L"Show prayer icons", L"Afficher les icônes de prière"},
    {L"Shuruq", L"Chourouq"},
    {L"Slide", L"Glissement"},
    {L"Soft Spring", L"Rebond doux"},
    {L"Solid", L"Uni"},
    {L"Square", L"Carré"},
    {L"Start after Now ends. Use 0 for Off.", L"Commence à la fin de « Maintenant ». Saisissez 0 pour désactiver."},
    {L"Start at adhan. A later iqamah keeps Now visible longer.", L"Commence à l’adhan. Une iqama plus tardive prolonge « Maintenant »."},
    {L"Submit a translation", L"Proposer une traduction"},
    {L"Sun", L"dim."},
    {L"Switches between light and dark variants when the theme has both.", L"Bascule entre les variantes claire et sombre si le thème propose les deux."},
    {L"Taskbar pill", L"Horloge de la barre des tâches"},
    {L"Taskbar pill colors", L"Couleurs de l’horloge de la barre des tâches"},
    {L"Taskbar position", L"Position dans la barre des tâches"},
    {L"Test notification sent.", L"Notification de test envoyée."},
    {L"Theme", L"Thème"},
    {L"Theme & colors", L"Thème et couleurs"},
    {L"This is a test from Mawaqit Prayer Clock.", L"Ceci est un test de l’horloge de prière Mawaqit."},
    {L"Thu", L"jeu."},
    {L"Time format", L"Format de l’heure"},
    {L"Time passed", L"L’heure est passée"},
    {L"Time passed reminder duration (minutes)", L"Durée du rappel après l’heure (minutes)"},
    {L"Today", L"Aujourd’hui"},
    {L"Tomorrow", L"Demain"},
    {L"Tomorrow unavailable", L"Horaires de demain indisponibles"},
    {L"Top", L"Haut"},
    {L"Traditional Islamic", L"Islamique traditionnel"},
    {L"Transparent", L"Transparent"},
    {L"Try a Windows notification without waiting for prayer time.", L"Essayez une notification Windows sans attendre l’heure de la prière."},
    {L"Tue", L"mar."},
    {L"Typography", L"Typographie"},
    {L"Unsaved changes", L"Modifications non enregistrées"},
    {L"Use 0 for automatic width, or set a fixed width from 190 to 400.", L"Saisissez 0 pour une largeur automatique ou choisissez une largeur fixe de 190 à 400."},
    {L"Use 0 to keep the popup open until it is dismissed.", L"Saisissez 0 pour garder la fenêtre ouverte jusqu’à sa fermeture manuelle."},
    {L"Use Windhawk settings", L"Utiliser les paramètres de Windhawk"},
    {L"Wed", L"mer."},
    {L"Weekly (Default)", L"Chaque semaine (par défaut)"},
    {L"Windows / System", L"Windows / Système"},
    {L"Yesterday", L"Hier"},
    {L"footer.duration", L"dans {duration}"},
    {L"footer.heading", L"{prayer} à {time}"},
    {L"footer.inline", L"{heading} {duration}"},
    {L"footer.tomorrow", L"Demain : {heading}"},
    {L"h", L"h"},
    {L"hour", L"heure"},
    {L"hours", L"heures"},
    {L"m", L"min"},
    {L"minute", L"minute"},
    {L"minutes", L"minutes"},
    {L"notifications.mute", L"Désactiver les notifications pour {prayer}"},
    {L"notifications.prayer-time", L"C’est l’heure de la prière : {prayer}"},
    {L"notifications.unmute", L"Réactiver les notifications pour {prayer}"},
    {L"s", L"s"},
    {L"second", L"seconde"},
    {L"seconds", L"secondes"},
    {L"settings.custom-percent", L"{value} % (personnalisé)"},
    {L"settings.invalid-value", L"Vérifiez la valeur de « {setting} »."},
};
static constexpr Entry nl[] = {
    {L" and ", L" en "},
    {L"1 second", L"1 seconde"},
    {L"10 seconds", L"10 seconden"},
    {L"100% (Recommended)", L"100% (aanbevolen)"},
    {L"12-hour", L"12-uursnotatie"},
    {L"24-hour", L"24-uursnotatie"},
    {L"250 ms", L"250 ms"},
    {L"3 seconds", L"3 seconden"},
    {L"30 seconds", L"30 seconden"},
    {L"5 seconds (Default)", L"5 seconden (standaard)"},
    {L"500 ms (Default)", L"500 ms (standaard)"},
    {L"750 ms", L"750 ms"},
    {L"AH", L"AH"},
    {L"Acrylic (experimental)", L"Acryl (experimenteel)"},
    {L"Adaptive", L"Adaptief"},
    {L"Advanced", L"Geavanceerd"},
    {L"After taskbar icons", L"Na de taakbalkpictogrammen"},
    {L"After tray icons", L"Na de systeemvakpictogrammen"},
    {L"Appearance", L"Uiterlijk"},
    {L"Apr", L"apr"},
    {L"Asr", L"Asr"},
    {L"Attached corner style", L"Hoekstijl bij vastmaken"},
    {L"Attached pill", L"Vast aan de taakbalk"},
    {L"Attached to pill", L"Vast aan de taakbalkklok"},
    {L"Attached to taskbar", L"Vast aan de taakbalk"},
    {L"Aug", L"aug"},
    {L"Automatic", L"Automatisch"},
    {L"Automatic light/dark theme", L"Automatisch licht/donker thema"},
    {L"Background opacity (%)", L"Achtergronddekking (%)"},
    {L"Background style", L"Achtergrondstijl"},
    {L"Before Windows start", L"Vóór de Startknop"},
    {L"Before system tray", L"Vóór het systeemvak"},
    {L"Before taskbar icons", L"Vóór de taakbalkpictogrammen"},
    {L"Behavior", L"Gedrag"},
    {L"Blur (experimental)", L"Vervaging (experimenteel)"},
    {L"Bold", L"Vet"},
    {L"Bold next prayer", L"Volgend gebed vet tonen"},
    {L"Border around next prayer", L"Rand om volgend gebed"},
    {L"Border opacity (%)", L"Randdekking (%)"},
    {L"Bottom", L"Onder"},
    {L"Celestial (preview)", L"Hemeliconen (voorbeeld)"},
    {L"Clear local overrides and return to Windhawk settings.", L"Wis lokale aanpassingen en gebruik weer de Windhawk-instellingen."},
    {L"Click again to clear local overrides and discard this draft.", L"Klik opnieuw om lokale aanpassingen te wissen en wijzigingen te verwerpen."},
    {L"Clock", L"Klok"},
    {L"Clock format", L"Kloknotatie"},
    {L"Compact", L"Compact"},
    {L"Content", L"Inhoud"},
    {L"Copy diagnostics", L"Diagnosegegevens kopiëren"},
    {L"Copy settings", L"Instellingen kopiëren"},
    {L"Copy the mod version, Windows build, and taskbar placement.", L"Kopieer de modversie, Windows-build en positie op de taakbalk."},
    {L"Copy the settings as JSON, then paste them into the mod’s Advanced page in Windhawk.", L"Kopieer de instellingen als JSON en plak ze op de pagina Geavanceerd van de mod in Windhawk."},
    {L"Corner radius", L"Hoekradius"},
    {L"Could not clear local overrides.", L"Lokale aanpassingen konden niet worden gewist."},
    {L"Could not complete the action.", L"De actie kon niet worden voltooid."},
    {L"Could not copy diagnostics.", L"Diagnosegegevens konden niet worden gekopieerd."},
    {L"Could not copy settings.", L"Instellingen konden niet worden gekopieerd."},
    {L"Could not copy settings. Check the draft values.", L"Instellingen konden niet worden gekopieerd. Controleer de ingevulde waarden."},
    {L"Could not discard draft.", L"De wijzigingen konden niet worden verworpen."},
    {L"Could not open GitHub.", L"GitHub kon niet worden geopend."},
    {L"Could not request a refresh.", L"Vernieuwen kon niet worden aangevraagd."},
    {L"Could not reset settings.", L"Instellingen konden niet worden teruggezet."},
    {L"Could not save local settings.", L"De lokale instellingen konden niet worden opgeslagen."},
    {L"Could not send the test notification. Check Windows notification settings.", L"Kan de testmelding niet verzenden. Controleer de meldingsinstellingen van Windows."},
    {L"Crescent and star", L"Halve maan en ster"},
    {L"Custom", L"Aangepast"},
    {L"Daily (24 hours)", L"Dagelijks (24 uur)"},
    {L"Data & timing", L"Gegevens en timing"},
    {L"Dec", L"dec"},
    {L"Dhu al-Hijjah", L"Dhoel Hidja"},
    {L"Dhu al-Qi'dah", L"Dhoel Qi'dah"},
    {L"Dhuhr", L"Dhohr"},
    {L"Diagnostics copied.", L"Diagnosegegevens gekopieerd."},
    {L"Discard changes", L"Wijzigingen verwerpen"},
    {L"Display language", L"Taalweergave"},
    {L"Draft discarded.", L"Wijzigingen verworpen."},
    {L"Dynamic center (experimental)", L"Dynamisch centreren (experimenteel)"},
    {L"Emerald Mosque", L"Smaragdgroene moskee"},
    {L"English", L"English"},
    {L"Every 2 weeks", L"Elke 2 weken"},
    {L"Every 3 days", L"Elke 3 dagen"},
    {L"Fade", L"Vervagen"},
    {L"Fajr", L"Fadjr"},
    {L"Fajr ends", L"Fadjr eindigt"},
    {L"Feb", L"feb"},
    {L"Fetch the latest schedule now using your active mosque.", L"Haal nu de nieuwste gebedstijden voor je actieve moskee op."},
    {L"Floating", L"Zwevend"},
    {L"Floating pill", L"Zwevende klok"},
    {L"Follow Windows", L"Windows volgen"},
    {L"Follow pill", L"Taakbalkklok volgen"},
    {L"Follow the taskbar pill opacity or set a separate value.", L"Volg de dekking van de taakbalkklok of kies een eigen waarde."},
    {L"Font size", L"Lettergrootte"},
    {L"Font weight", L"Letterdikte"},
    {L"Footer countdown format", L"Notatie van aftelling onderaan"},
    {L"Fri", L"vr"},
    {L"From theme", L"Uit thema"},
    {L"Full", L"Voluit"},
    {L"Full words", L"Voluit"},
    {L"Get Windows alerts at prayer time. Use the bells in the schedule to mute individual prayers.", L"Ontvang Windows-meldingen op gebedstijd. Gebruik de bellen bij de gebedstijden om afzonderlijke gebeden te dempen."},
    {L"Grand mosque", L"Grote moskee"},
    {L"Help & diagnostics", L"Hulp en diagnose"},
    {L"Help & feedback", L"Hulp en feedback"},
    {L"Highlight next prayer", L"Volgend gebed markeren"},
    {L"Highlight opacity (%)", L"Dekking van markering (%)"},
    {L"Hijri date in pill", L"Hidjridatum op de taakbalk"},
    {L"Hijri date in popup", L"Hidjridatum in de pop-up"},
    {L"Hover close delay (ms)", L"Sluitvertraging na aanwijzen (ms)"},
    {L"Hover open delay (ms)", L"Openingsvertraging bij aanwijzen (ms)"},
    {L"How often to refresh the prayer schedule, in hours.", L"Hoe vaak de gebedstijden en de lijst met beschikbare talen worden gecontroleerd, in uren."},
    {L"How to enter margins", L"Marges invoeren"},
    {L"Icon", L"Pictogram"},
    {L"Imsak", L"Imsak"},
    {L"Install or update a local translation pack.", L"Installeer of werk een lokaal taalpakket bij."},
    {L"Iqamah font scale (%)", L"Lettergrootte voor iqamah (%)"},
    {L"Isha", L"Isha"},
    {L"Issue draft opened in your browser.", L"Het concept is geopend in je browser."},
    {L"Jan", L"jan"},
    {L"Jul", L"jul"},
    {L"Jumada al-Akhirah", L"Jumadal Akhira"},
    {L"Jumada al-Ula", L"Jumadal Oela"},
    {L"Jun", L"jun"},
    {L"Keep at least one display enabled so you can reopen Settings.", L"Laat minstens één scherm ingeschakeld om Instellingen opnieuw te kunnen openen."},
    {L"Languages", L"Talen"},
    {L"Layout", L"Indeling"},
    {L"Layout & typography", L"Indeling en typografie"},
    {L"Left", L"Links"},
    {L"Loading schedule", L"Gebedstijden laden"},
    {L"Loading...", L"Laden…"},
    {L"Local settings", L"Lokale instellingen"},
    {L"Maghrib", L"Maghrib"},
    {L"Mar", L"mrt"},
    {L"Margin (left, top, right, bottom)", L"Marge (links, boven, rechts, onder)"},
    {L"Margins move the pill relative to its taskbar position. For example, set Bottom to 4 to add four units below the pill. Each value can be from −100 to 100.", L"Met marges verschuif je de klok op de taakbalk. Zet Onder bijvoorbeeld op 4 voor vier extra eenheden onder de klok. Elke waarde mag tussen −100 en 100 liggen."},
    {L"Mark prayers locally and show a reminder after Now ends.", L"Vink gebeden lokaal af en toon een herinnering nadat ‘Nu’ afloopt."},
    {L"Mawaqit Prayer Clock Settings", L"Mawaqit Gebedsklok Instellingen"},
    {L"Mawaqit mosque identifier or URL", L"Mawaqit-moskee-ID of URL"},
    {L"May", L"mei"},
    {L"Medium", L"Medium"},
    {L"Minimum Now duration (minutes)", L"Minimale duur van ‘Nu’ (minuten)"},
    {L"Mon", L"ma"},
    {L"Monochrome", L"Monochroom"},
    {L"Mosque", L"Moskee"},
    {L"Mosque name", L"Naam van moskee"},
    {L"Mosque, theme and displays", L"Moskee, thema en beeldschermen"},
    {L"Muharram", L"Moeharram"},
    {L"Name", L"Naam"},
    {L"Name and icon", L"Naam en pictogram"},
    {L"Nederlands", L"Nederlands"},
    {L"Next prayer highlight background", L"Achtergrond bij volgend gebed"},
    {L"Next prayer highlight border", L"Rand bij volgend gebed"},
    {L"Next prayer highlight text", L"Tekst bij volgend gebed"},
    {L"Next prayer icon style", L"Pictogramstijl van volgend gebed"},
    {L"No delay", L"Geen vertraging"},
    {L"No unsaved changes", L"Geen niet-opgeslagen wijzigingen"},
    {L"No unsaved changes.", L"Geen niet-opgeslagen wijzigingen."},
    {L"None", L"Geen"},
    {L"Normal", L"Normaal"},
    {L"Nov", L"nov"},
    {L"Now", L"Nu"},
    {L"Now using Windhawk settings.", L"De Windhawk-instellingen zijn nu actief."},
    {L"Numeric", L"Numeriek"},
    {L"Oct", L"okt"},
    {L"Off", L"Uit"},
    {L"Only affects the taskbar time. The countdown and popup schedule stay unchanged.", L"Geldt alleen voor de tijd op de taakbalk. De aftelling en de gebedstijden in de pop-up blijven gelijk."},
    {L"Open Quick setup → Display language to see what’s available.", L"Ga naar Snel instellen → Taalweergave om te zien wat er beschikbaar is."},
    {L"Open a GitHub bug report draft.", L"Open een concept voor een foutmelding op GitHub."},
    {L"Open a GitHub draft and attach your language pack.", L"Open een concept op GitHub en voeg je taalpakket als bijlage toe."},
    {L"Open a GitHub feature request draft.", L"Open een concept voor een functieverzoek op GitHub."},
    {L"Open hands (Du’a)", L"Open handen (du’a)"},
    {L"Open popup when hovering over clock", L"Pop-up openen bij aanwijzen van de klok"},
    {L"Padding (left, top, right, bottom)", L"Binnenruimte (links, boven, rechts, onder)"},
    {L"Pill Hijri date", L"Hidjridatum op de taakbalk"},
    {L"Pill Iqamah", L"Iqamah op de taakbalk"},
    {L"Pill background", L"Achtergrond van taakbalkklok"},
    {L"Pill border", L"Rand van taakbalkklok"},
    {L"Pill countdown", L"Aftelling op de taakbalk"},
    {L"Pill height", L"Hoogte van de taakbalkklok"},
    {L"Pill icon", L"Pictogram van taakbalkklok"},
    {L"Pill layout", L"Indeling van de taakbalkklok"},
    {L"Pill prayer text", L"Gebedstekst op de taakbalk"},
    {L"Pill separator", L"Scheidingslijn op de taakbalk"},
    {L"Pill text shadow", L"Tekstschaduw op de taakbalk"},
    {L"Pill width", L"Breedte van de taakbalkklok"},
    {L"Popup", L"Pop-up"},
    {L"Popup Hijri date", L"Hidjridatum in de pop-up"},
    {L"Popup Iqamah", L"Iqamah in de pop-up"},
    {L"Popup animation", L"Pop-upanimatie"},
    {L"Popup auto-close (seconds, 0 = disabled)", L"Pop-up automatisch sluiten (seconden, 0 = uit)"},
    {L"Popup background", L"Achtergrond van pop-up"},
    {L"Popup background material", L"Achtergrondmateriaal van de pop-up"},
    {L"Popup background opacity mode", L"Modus voor achtergronddekking van de pop-up"},
    {L"Popup border", L"Rand van pop-up"},
    {L"Popup colors", L"Kleuren van de pop-up"},
    {L"Popup dividers", L"Scheidingslijnen in pop-up"},
    {L"Popup footer", L"Voettekst van pop-up"},
    {L"Popup highlight & footer", L"Markering en voettekst"},
    {L"Popup main text", L"Hoofdtekst van pop-up"},
    {L"Popup placement", L"Plaatsing van de pop-up"},
    {L"Popup scale (%)", L"Schaal van de pop-up (%)"},
    {L"Popup secondary text", L"Secundaire tekst van pop-up"},
    {L"Popup text shadow", L"Tekstschaduw in de pop-up"},
    {L"Prayer icons", L"Gebedspictogrammen"},
    {L"Prayer notification test", L"Test van gebedsmeldingen"},
    {L"Prayer notifications", L"Gebedsmeldingen"},
    {L"Prayer period", L"Gebedsperiode"},
    {L"Prayer schedule", L"Gebedstijden"},
    {L"Prayer times refresh requested.", L"Vernieuwen van gebedstijden aangevraagd."},
    {L"Prayer tracker", L"Gebeden afvinken"},
    {L"Quick setup", L"Snel instellen"},
    {L"Rabi' al-Awwal", L"Rabi al-awwal"},
    {L"Rabi' al-Thani", L"Rabi al-thani"},
    {L"Rajab", L"Radjab"},
    {L"Ramadan", L"Ramadan"},
    {L"Refresh interval (hours)", L"Vernieuwingsinterval (uren)"},
    {L"Refresh prayer times", L"Gebedstijden vernieuwen"},
    {L"Report a bug", L"Fout melden"},
    {L"Request a feature", L"Functie aanvragen"},
    {L"Reset to theme", L"Terugzetten naar thema"},
    {L"Reveal", L"Onthullen"},
    {L"Reveal & Settle", L"Onthullen en vertragen"},
    {L"Right", L"Rechts"},
    {L"Rounded", L"Afgerond"},
    {L"Safar", L"Safar"},
    {L"Sat", L"za"},
    {L"Save to Windhawk", L"Opslaan in Windhawk"},
    {L"Windhawk settings", L"Windhawk-instellingen"},
    {L"Saving to Windhawk. Check for a Windows approval prompt.", L"Bezig met opslaan in Windhawk. Kijk of Windows om toestemming vraagt."},
    {L"Saved to Windhawk.", L"Opgeslagen in Windhawk."},
    {L"Saved to Windhawk. Newer changes are still unsaved.", L"Opgeslagen in Windhawk. Nieuwere wijzigingen zijn nog niet opgeslagen."},
    {L"Save canceled. Your unsaved changes are still active.", L"Opslaan geannuleerd. Je niet-opgeslagen wijzigingen zijn nog actief."},
    {L"Could not save to Windhawk.", L"Opslaan in Windhawk is mislukt."},
    {L"Saved to Windhawk, but old local overrides could not be cleared.", L"Opgeslagen in Windhawk, maar oude lokale overschrijvingen konden niet worden gewist."},
    {L"Saving to portable Windhawk requires windhawk-cli. Use Copy settings to import manually.", L"Opslaan in portable Windhawk vereist windhawk-cli. Gebruik ‘Instellingen kopiëren’ om handmatig te importeren."},
    {L"Could not locate Windhawk settings.", L"De Windhawk-instellingen zijn niet gevonden."},
    {L"Could not verify the saved settings in Windhawk.", L"De opgeslagen instellingen konden niet worden geverifieerd in Windhawk."},
    {L"Saved locally.", L"Lokaal opgeslagen."},
    {L"Scale & Fade", L"Schalen en vervagen"},
    {L"Schedule icon style", L"Pictogramstijl gebedstijden"},
    {L"Schedule unavailable", L"Gebedstijden niet beschikbaar"},
    {L"Semi-bold", L"Halfvet"},
    {L"Send test notification", L"Testmelding verzenden"},
    {L"Sep", L"sep"},
    {L"Settings", L"Instellingen"},
    {L"Settings copied. Paste the JSON into the mod’s Advanced page in Windhawk.", L"Instellingen gekopieerd. Plak de JSON op de pagina Geavanceerd van de mod in Windhawk."},
    {L"Sha'ban", L"Sja'baan"},
    {L"Shawwal", L"Sjawwal"},
    {L"Short units", L"Korte eenheden"},
    {L"Show AM/PM", L"AM/PM tonen"},
    {L"Show Iqamah time", L"Iqamah-tijd tonen"},
    {L"Show Shuruq and Imsak", L"Sjoeroeq en Imsak tonen"},
    {L"Show clock on primary monitor", L"Klok tonen op het hoofdscherm"},
    {L"Show clock on secondary monitors", L"Klok tonen op andere beeldschermen"},
    {L"Show countdown", L"Aftelling tonen"},
    {L"Show next prayer", L"Volgend gebed tonen"},
    {L"Show next prayer time", L"Tijd van volgend gebed tonen"},
    {L"Show pill border", L"Rand om de taakbalkklok tonen"},
    {L"Show popup", L"Pop-up tonen"},
    {L"Show popup border", L"Rand om de pop-up tonen"},
    {L"Show popup separators", L"Scheidingslijnen in de pop-up tonen"},
    {L"Show prayer icons", L"Gebedspictogrammen tonen"},
    {L"Shuruq", L"Sjoeroeq"},
    {L"Slide", L"Schuiven"},
    {L"Soft Spring", L"Zachte veer"},
    {L"Solid", L"Effen"},
    {L"Square", L"Recht"},
    {L"Start after Now ends. Use 0 for Off.", L"Begint nadat ‘Nu’ afloopt. Gebruik 0 om uit te schakelen."},
    {L"Start at adhan. A later iqamah keeps Now visible longer.", L"Begint bij adhan. Een latere iqamah houdt ‘Nu’ langer zichtbaar."},
    {L"Submit a translation", L"Vertaling indienen"},
    {L"Sun", L"zo"},
    {L"Switches between light and dark variants when the theme has both.", L"Schakelt tussen lichte en donkere varianten als het thema beide heeft."},
    {L"Taskbar pill", L"Taakbalkklok"},
    {L"Taskbar pill colors", L"Kleuren van de taakbalkklok"},
    {L"Taskbar position", L"Positie op de taakbalk"},
    {L"Test notification sent.", L"Testmelding verzonden."},
    {L"Theme", L"Thema"},
    {L"Theme & colors", L"Thema en kleuren"},
    {L"This is a test from Mawaqit Prayer Clock.", L"Dit is een test van Mawaqit Gebedsklok."},
    {L"Thu", L"do"},
    {L"Time format", L"Tijdnotatie"},
    {L"Time passed", L"Tijd verstreken"},
    {L"Time passed reminder duration (minutes)", L"Duur van herinnering na gebedstijd (minuten)"},
    {L"Today", L"Vandaag"},
    {L"Tomorrow", L"Morgen"},
    {L"Tomorrow unavailable", L"Gebedstijden voor morgen niet beschikbaar"},
    {L"Top", L"Boven"},
    {L"Traditional Islamic", L"Traditioneel islamitisch"},
    {L"Transparent", L"Transparant"},
    {L"Try a Windows notification without waiting for prayer time.", L"Probeer een Windows-melding zonder op de gebedstijd te wachten."},
    {L"Tue", L"di"},
    {L"Typography", L"Typografie"},
    {L"Unsaved changes", L"Niet-opgeslagen wijzigingen"},
    {L"Use 0 for automatic width, or set a fixed width from 190 to 400.", L"Gebruik 0 voor automatische breedte of kies een vaste breedte van 190 tot 400."},
    {L"Use 0 to keep the popup open until it is dismissed.", L"Gebruik 0 om de pop-up open te houden tot je deze sluit."},
    {L"Use Windhawk settings", L"Windhawk-instellingen gebruiken"},
    {L"Wed", L"wo"},
    {L"Weekly (Default)", L"Wekelijks (standaard)"},
    {L"Windows / System", L"Windows / systeem"},
    {L"Yesterday", L"Gisteren"},
    {L"footer.duration", L"over {duration}"},
    {L"footer.heading", L"{prayer} om {time}"},
    {L"footer.inline", L"{heading} {duration}"},
    {L"footer.tomorrow", L"Morgen: {heading}"},
    {L"h", L"u"},
    {L"hour", L"uur"},
    {L"hours", L"uur"},
    {L"m", L"m"},
    {L"minute", L"minuut"},
    {L"minutes", L"minuten"},
    {L"notifications.mute", L"Meldingen voor {prayer} dempen"},
    {L"notifications.prayer-time", L"Tijd voor {prayer}"},
    {L"notifications.unmute", L"Meldingen voor {prayer} inschakelen"},
    {L"s", L"s"},
    {L"second", L"seconde"},
    {L"seconds", L"seconden"},
    {L"settings.custom-percent", L"{value}% (aangepast)"},
    {L"settings.invalid-value", L"Controleer de waarde voor {setting}."},
};
static constexpr Entry tr[] = {
    {L" and ", L" ve "},
    {L"1 second", L"1 saniye"},
    {L"10 seconds", L"10 saniye"},
    {L"100% (Recommended)", L"%100 (önerilen)"},
    {L"12-hour", L"12 saat"},
    {L"24-hour", L"24 saat"},
    {L"250 ms", L"250 ms"},
    {L"3 seconds", L"3 saniye"},
    {L"30 seconds", L"30 saniye"},
    {L"5 seconds (Default)", L"5 saniye (varsayılan)"},
    {L"500 ms (Default)", L"500 ms (varsayılan)"},
    {L"750 ms", L"750 ms"},
    {L"AH", L"H"},
    {L"Acrylic (experimental)", L"Akrilik (deneysel)"},
    {L"Adaptive", L"Uyarlanabilir"},
    {L"Advanced", L"Gelişmiş"},
    {L"After taskbar icons", L"Görev çubuğu simgelerinden sonra"},
    {L"After tray icons", L"Bildirim alanı simgelerinden sonra"},
    {L"Appearance", L"Görünüm"},
    {L"Apr", L"Nis"},
    {L"Asr", L"İkindi"},
    {L"Attached corner style", L"Sabitleme köşe biçimi"},
    {L"Attached pill", L"Sabitlenmiş saat"},
    {L"Attached to pill", L"Saate sabitlenmiş"},
    {L"Attached to taskbar", L"Görev çubuğuna sabitlenmiş"},
    {L"Aug", L"Ağu"},
    {L"Automatic", L"Otomatik"},
    {L"Automatic light/dark theme", L"Otomatik açık/koyu tema"},
    {L"Background opacity (%)", L"Arka plan opaklığı (%)"},
    {L"Background style", L"Arka plan biçimi"},
    {L"Before Windows start", L"Başlat düğmesinden önce"},
    {L"Before system tray", L"Bildirim alanından önce"},
    {L"Before taskbar icons", L"Görev çubuğu simgelerinden önce"},
    {L"Behavior", L"Davranış"},
    {L"Blur (experimental)", L"Bulanık (deneysel)"},
    {L"Bold", L"Kalın"},
    {L"Bold next prayer", L"Sıradaki namazı kalın yaz"},
    {L"Border around next prayer", L"Sıradaki namazın çevresinde kenarlık"},
    {L"Border opacity (%)", L"Kenarlık opaklığı (%)"},
    {L"Bottom", L"Alt"},
    {L"Celestial (preview)", L"Gökyüzü simgeleri (önizleme)"},
    {L"Clear local overrides and return to Windhawk settings.", L"Yerel değişiklikleri silin ve Windhawk ayarlarını kullanmaya dönün."},
    {L"Click again to clear local overrides and discard this draft.", L"Yerel değişiklikleri silmek ve bu taslağı iptal etmek için tekrar tıklayın."},
    {L"Clock", L"Saat"},
    {L"Clock format", L"Saat biçimi"},
    {L"Compact", L"Kompakt"},
    {L"Content", L"İçerik"},
    {L"Copy diagnostics", L"Tanılama bilgilerini kopyala"},
    {L"Copy settings", L"Ayarları kopyala"},
    {L"Copy the mod version, Windows build, and taskbar placement.", L"Mod sürümünü, Windows derlemesini ve görev çubuğundaki konumu kopyalayın."},
    {L"Copy the settings as JSON, then paste them into the mod’s Advanced page in Windhawk.", L"Ayarları JSON olarak kopyalayın, ardından Windhawk’ta modun Gelişmiş sayfasına yapıştırın."},
    {L"Corner radius", L"Köşe yarıçapı"},
    {L"Could not clear local overrides.", L"Yerel değişiklikler silinemedi."},
    {L"Could not complete the action.", L"İşlem tamamlanamadı."},
    {L"Could not copy diagnostics.", L"Tanılama bilgileri kopyalanamadı."},
    {L"Could not copy settings.", L"Ayarlar kopyalanamadı."},
    {L"Could not copy settings. Check the draft values.", L"Ayarlar kopyalanamadı. Taslaktaki değerleri denetleyin."},
    {L"Could not discard draft.", L"Taslak iptal edilemedi."},
    {L"Could not open GitHub.", L"GitHub açılamadı."},
    {L"Could not request a refresh.", L"Yenileme istenemedi."},
    {L"Could not reset settings.", L"Ayarlar sıfırlanamadı."},
    {L"Could not save local settings.", L"Yerel ayarlar kaydedilemedi."},
    {L"Could not send the test notification. Check Windows notification settings.", L"Test bildirimi gönderilemedi. Windows bildirim ayarlarını kontrol edin."},
    {L"Crescent and star", L"Hilal ve yıldız"},
    {L"Custom", L"Özel"},
    {L"Daily (24 hours)", L"Günlük (24 saat)"},
    {L"Data & timing", L"Veri ve zamanlama"},
    {L"Dec", L"Ara"},
    {L"Dhu al-Hijjah", L"Zilhicce"},
    {L"Dhu al-Qi'dah", L"Zilkade"},
    {L"Dhuhr", L"Öğle"},
    {L"Diagnostics copied.", L"Tanılama bilgileri kopyalandı."},
    {L"Discard changes", L"Değişiklikleri iptal et"},
    {L"Display language", L"Görüntüleme dili"},
    {L"Draft discarded.", L"Taslak iptal edildi."},
    {L"Dynamic center (experimental)", L"Dinamik ortalama (deneysel)"},
    {L"Emerald Mosque", L"Zümrüt Camii"},
    {L"English", L"English"},
    {L"Every 2 weeks", L"2 haftada bir"},
    {L"Every 3 days", L"3 günde bir"},
    {L"Fade", L"Soldurma"},
    {L"Fajr", L"Sabah"},
    {L"Fajr ends", L"Sabah namazının bitişi"},
    {L"Feb", L"Şub"},
    {L"Fetch the latest schedule now using your active mosque.", L"Seçili caminin güncel namaz vakitlerini şimdi alın."},
    {L"Floating", L"Yüzen"},
    {L"Floating pill", L"Yüzen saat"},
    {L"Follow Windows", L"Windows dilini kullan"},
    {L"Follow pill", L"Görev çubuğu saatini izle"},
    {L"Follow the taskbar pill opacity or set a separate value.", L"Görev çubuğu saatinin opaklığını izleyin veya ayrı bir değer belirleyin."},
    {L"Font size", L"Yazı boyutu"},
    {L"Font weight", L"Yazı kalınlığı"},
    {L"Footer countdown format", L"Alt bilgi geri sayım biçimi"},
    {L"Fri", L"Cum"},
    {L"From theme", L"Temadan"},
    {L"Full", L"Tam"},
    {L"Full words", L"Tam sözcükler"},
    {L"Get Windows alerts at prayer time. Use the bells in the schedule to mute individual prayers.", L"Namaz vakti geldiğinde Windows bildirimi alın. Her namazın bildirimini ayrı ayrı kapatmak için vakit listesindeki zil simgelerini kullanın."},
    {L"Grand mosque", L"Büyük cami"},
    {L"Help & diagnostics", L"Yardım ve tanılama"},
    {L"Help & feedback", L"Yardım ve geri bildirim"},
    {L"Highlight next prayer", L"Sıradaki namazı vurgula"},
    {L"Highlight opacity (%)", L"Vurgu opaklığı (%)"},
    {L"Hijri date in pill", L"Saatte hicrî tarih"},
    {L"Hijri date in popup", L"Pencerede hicrî tarih"},
    {L"Hover close delay (ms)", L"İşaretçi ayrılınca kapatma gecikmesi (ms)"},
    {L"Hover open delay (ms)", L"Üzerine gelince açma gecikmesi (ms)"},
    {L"How often to refresh the prayer schedule, in hours.", L"Namaz vakitlerinin ve kullanılabilir diller listesinin kaç saatte bir kontrol edileceği."},
    {L"How to enter margins", L"Dış boşluk nasıl girilir?"},
    {L"Icon", L"Simge"},
    {L"Imsak", L"İmsak"},
    {L"Install or update a local translation pack.", L"Yerel bir dil paketi kurun veya güncelleyin."},
    {L"Iqamah font scale (%)", L"Kamet yazı ölçeği (%)"},
    {L"Isha", L"Yatsı"},
    {L"Issue draft opened in your browser.", L"Bildirim taslağı tarayıcınızda açıldı."},
    {L"Jan", L"Oca"},
    {L"Jul", L"Tem"},
    {L"Jumada al-Akhirah", L"Cemâziyelâhir"},
    {L"Jumada al-Ula", L"Cemâziyelevvel"},
    {L"Jun", L"Haz"},
    {L"Keep at least one display enabled so you can reopen Settings.", L"Ayarları tekrar açabilmek için en az bir ekranı etkin bırakın."},
    {L"Languages", L"Diller"},
    {L"Layout", L"Yerleşim"},
    {L"Layout & typography", L"Yerleşim ve tipografi"},
    {L"Left", L"Sol"},
    {L"Loading schedule", L"Vakitler yükleniyor"},
    {L"Loading...", L"Yükleniyor…"},
    {L"Local settings", L"Yerel ayarlar"},
    {L"Maghrib", L"Akşam"},
    {L"Mar", L"Mar"},
    {L"Margin (left, top, right, bottom)", L"Dış boşluk (sol, üst, sağ, alt)"},
    {L"Margins move the pill relative to its taskbar position. For example, set Bottom to 4 to add four units below the pill. Each value can be from −100 to 100.", L"Dış boşluk, saatin görev çubuğundaki konumunu kaydırır. Örneğin Alt değerini 4 yaparak saatin altına dört birim boşluk ekleyin. Her değer −100 ile 100 arasında olabilir."},
    {L"Mark prayers locally and show a reminder after Now ends.", L"Namazları yerel olarak işaretleyin ve “Şimdi” süresi bitince hatırlatma gösterin."},
    {L"Mawaqit Prayer Clock Settings", L"Mawaqit Namaz Saati Ayarları"},
    {L"Mawaqit mosque identifier or URL", L"Mawaqit cami kimliği veya URL’si"},
    {L"May", L"May"},
    {L"Medium", L"Orta"},
    {L"Minimum Now duration (minutes)", L"En kısa “Şimdi” süresi (dakika)"},
    {L"Mon", L"Pzt"},
    {L"Monochrome", L"Tek renkli"},
    {L"Mosque", L"Cami"},
    {L"Mosque name", L"Cami adı"},
    {L"Mosque, theme and displays", L"Cami, tema ve ekranlar"},
    {L"Muharram", L"Muharrem"},
    {L"Name", L"Ad"},
    {L"Name and icon", L"Ad ve simge"},
    {L"Nederlands", L"Nederlands"},
    {L"Next prayer highlight background", L"Sıradaki namazın vurgu arka planı"},
    {L"Next prayer highlight border", L"Sıradaki namazın vurgu kenarlığı"},
    {L"Next prayer highlight text", L"Sıradaki namazın vurgu metni"},
    {L"Next prayer icon style", L"Sıradaki namazın simge biçimi"},
    {L"No delay", L"Gecikme yok"},
    {L"No unsaved changes", L"Kaydedilmemiş değişiklik yok"},
    {L"No unsaved changes.", L"Kaydedilmemiş değişiklik yok."},
    {L"None", L"Yok"},
    {L"Normal", L"Normal"},
    {L"Nov", L"Kas"},
    {L"Now", L"Şimdi"},
    {L"Now using Windhawk settings.", L"Artık Windhawk ayarları kullanılıyor."},
    {L"Numeric", L"Sayısal"},
    {L"Oct", L"Eki"},
    {L"Off", L"Kapalı"},
    {L"Only affects the taskbar time. The countdown and popup schedule stay unchanged.", L"Yalnızca görev çubuğundaki saati etkiler. Geri sayım ve pencere içindeki vakitler değişmez."},
    {L"Open Quick setup → Display language to see what’s available.", L"Nelerin mevcut olduğunu görmek için Hızlı kurulum → Görüntüleme dili bölümünü açın."},
    {L"Open a GitHub bug report draft.", L"GitHub’da bir hata bildirimi taslağı açın."},
    {L"Open a GitHub draft and attach your language pack.", L"GitHub’da bir taslak açın ve dil paketinizi ekleyin."},
    {L"Open a GitHub feature request draft.", L"GitHub’da bir özellik isteği taslağı açın."},
    {L"Open hands (Du’a)", L"Açık eller (dua)"},
    {L"Open popup when hovering over clock", L"İşaretçi saatin üzerindeyken pencereyi aç"},
    {L"Padding (left, top, right, bottom)", L"İç boşluk (sol, üst, sağ, alt)"},
    {L"Pill Hijri date", L"Saatte hicrî tarih"},
    {L"Pill Iqamah", L"Saatte kamet vakti"},
    {L"Pill background", L"Saat arka planı"},
    {L"Pill border", L"Saat kenarlığı"},
    {L"Pill countdown", L"Saatte geri sayım"},
    {L"Pill height", L"Saat yüksekliği"},
    {L"Pill icon", L"Saat simgesi"},
    {L"Pill layout", L"Saat yerleşimi"},
    {L"Pill prayer text", L"Saatte namaz adı"},
    {L"Pill separator", L"Saat ayırıcısı"},
    {L"Pill text shadow", L"Saat metin gölgesi"},
    {L"Pill width", L"Saat genişliği"},
    {L"Popup", L"Açılır pencere"},
    {L"Popup Hijri date", L"Pencerede hicrî tarih"},
    {L"Popup Iqamah", L"Pencerede kamet vakti"},
    {L"Popup animation", L"Pencere animasyonu"},
    {L"Popup auto-close (seconds, 0 = disabled)", L"Pencereyi otomatik kapat (saniye, 0 = kapalı)"},
    {L"Popup background", L"Pencere arka planı"},
    {L"Popup background material", L"Pencere arka plan malzemesi"},
    {L"Popup background opacity mode", L"Pencere arka plan opaklığı modu"},
    {L"Popup border", L"Pencere kenarlığı"},
    {L"Popup colors", L"Pencere renkleri"},
    {L"Popup dividers", L"Pencere ayırıcıları"},
    {L"Popup footer", L"Pencere alt bilgisi"},
    {L"Popup highlight & footer", L"Pencere vurgusu ve alt bilgisi"},
    {L"Popup main text", L"Pencere ana metni"},
    {L"Popup placement", L"Pencere konumu"},
    {L"Popup scale (%)", L"Pencere ölçeği (%)"},
    {L"Popup secondary text", L"Pencere ikincil metni"},
    {L"Popup text shadow", L"Pencere metin gölgesi"},
    {L"Prayer icons", L"Namaz simgeleri"},
    {L"Prayer notification test", L"Namaz bildirimi testi"},
    {L"Prayer notifications", L"Namaz bildirimleri"},
    {L"Prayer period", L"Namaz vakti"},
    {L"Prayer schedule", L"Namaz vakitleri"},
    {L"Prayer times refresh requested.", L"Namaz vakitlerinin yenilenmesi istendi."},
    {L"Prayer tracker", L"Namaz takibi"},
    {L"Quick setup", L"Hızlı kurulum"},
    {L"Rabi' al-Awwal", L"Rebiülevvel"},
    {L"Rabi' al-Thani", L"Rebiülahir"},
    {L"Rajab", L"Recep"},
    {L"Ramadan", L"Ramazan"},
    {L"Refresh interval (hours)", L"Yenileme aralığı (saat)"},
    {L"Refresh prayer times", L"Namaz vakitlerini yenile"},
    {L"Report a bug", L"Hata bildir"},
    {L"Request a feature", L"Özellik öner"},
    {L"Reset to theme", L"Tema değerine dön"},
    {L"Reveal", L"Ortaya çıkma"},
    {L"Reveal & Settle", L"Ortaya çıkma ve yerleşme"},
    {L"Right", L"Sağ"},
    {L"Rounded", L"Yuvarlatılmış"},
    {L"Safar", L"Safer"},
    {L"Sat", L"Cmt"},
    {L"Save to Windhawk", L"Windhawk’a kaydet"},
    {L"Windhawk settings", L"Windhawk ayarları"},
    {L"Saving to Windhawk. Check for a Windows approval prompt.", L"Windhawk’a kaydediliyor. Windows onay istemini kontrol et."},
    {L"Saved to Windhawk.", L"Windhawk’a kaydedildi."},
    {L"Saved to Windhawk. Newer changes are still unsaved.", L"Windhawk’a kaydedildi. Daha yeni değişiklikler henüz kaydedilmedi."},
    {L"Save canceled. Your unsaved changes are still active.", L"Kaydetme iptal edildi. Kaydedilmemiş değişikliklerin hâlâ etkin."},
    {L"Could not save to Windhawk.", L"Windhawk’a kaydedilemedi."},
    {L"Saved to Windhawk, but old local overrides could not be cleared.", L"Windhawk’a kaydedildi ancak eski yerel geçersiz kılmalar temizlenemedi."},
    {L"Saving to portable Windhawk requires windhawk-cli. Use Copy settings to import manually.", L"Taşınabilir Windhawk’a kaydetmek için windhawk-cli gerekir. Elle içe aktarmak için “Ayarları kopyala” seçeneğini kullan."},
    {L"Could not locate Windhawk settings.", L"Windhawk ayarları bulunamadı."},
    {L"Could not verify the saved settings in Windhawk.", L"Windhawk’ta kaydedilen ayarlar doğrulanamadı."},
    {L"Saved locally.", L"Yerel olarak kaydedildi."},
    {L"Scale & Fade", L"Ölçekleme ve soldurma"},
    {L"Schedule icon style", L"Namaz vakitleri simge stili"},
    {L"Schedule unavailable", L"Namaz vakitleri kullanılamıyor"},
    {L"Semi-bold", L"Yarı kalın"},
    {L"Send test notification", L"Test bildirimi gönder"},
    {L"Sep", L"Eyl"},
    {L"Settings", L"Ayarlar"},
    {L"Settings copied. Paste the JSON into the mod’s Advanced page in Windhawk.", L"Ayarlar kopyalandı. JSON’u Windhawk’ta modun Gelişmiş sayfasına yapıştırın."},
    {L"Sha'ban", L"Şaban"},
    {L"Shawwal", L"Şevval"},
    {L"Short units", L"Kısa birimler"},
    {L"Show AM/PM", L"AM/PM göster"},
    {L"Show Iqamah time", L"Kamet vaktini göster"},
    {L"Show Shuruq and Imsak", L"Güneş ve imsak vakitlerini göster"},
    {L"Show clock on primary monitor", L"Saati ana ekranda göster"},
    {L"Show clock on secondary monitors", L"Saati diğer ekranlarda göster"},
    {L"Show countdown", L"Geri sayımı göster"},
    {L"Show next prayer", L"Sıradaki namazı göster"},
    {L"Show next prayer time", L"Sıradaki namazın vaktini göster"},
    {L"Show pill border", L"Saat kenarlığını göster"},
    {L"Show popup", L"Açılır pencereyi göster"},
    {L"Show popup border", L"Pencere kenarlığını göster"},
    {L"Show popup separators", L"Pencere ayırıcılarını göster"},
    {L"Show prayer icons", L"Namaz simgelerini göster"},
    {L"Shuruq", L"Güneş"},
    {L"Slide", L"Kaydırma"},
    {L"Soft Spring", L"Yumuşak yay"},
    {L"Solid", L"Düz renk"},
    {L"Square", L"Köşeli"},
    {L"Start after Now ends. Use 0 for Off.", L"“Şimdi” bitince başlar. Kapatmak için 0 girin."},
    {L"Start at adhan. A later iqamah keeps Now visible longer.", L"Ezanla başlar. Kamet daha geçse “Şimdi” daha uzun görünür."},
    {L"Submit a translation", L"Çeviri gönder"},
    {L"Sun", L"Paz"},
    {L"Switches between light and dark variants when the theme has both.", L"Tema açık ve koyu seçenekleri içeriyorsa bunlar arasında otomatik geçiş yapar."},
    {L"Taskbar pill", L"Görev çubuğu saati"},
    {L"Taskbar pill colors", L"Görev çubuğu saati renkleri"},
    {L"Taskbar position", L"Görev çubuğundaki konum"},
    {L"Test notification sent.", L"Test bildirimi gönderildi."},
    {L"Theme", L"Tema"},
    {L"Theme & colors", L"Tema ve renkler"},
    {L"This is a test from Mawaqit Prayer Clock.", L"Bu, Mawaqit Namaz Saati’nden gelen bir test bildirimidir."},
    {L"Thu", L"Per"},
    {L"Time format", L"Zaman biçimi"},
    {L"Time passed", L"Vakit geçti"},
    {L"Time passed reminder duration (minutes)", L"Vakit geçti hatırlatmasının süresi (dakika)"},
    {L"Today", L"Bugün"},
    {L"Tomorrow", L"Yarın"},
    {L"Tomorrow unavailable", L"Yarının vakitleri kullanılamıyor"},
    {L"Top", L"Üst"},
    {L"Traditional Islamic", L"Geleneksel İslami"},
    {L"Transparent", L"Saydam"},
    {L"Try a Windows notification without waiting for prayer time.", L"Namaz vaktini beklemeden bir Windows bildirimi deneyin."},
    {L"Tue", L"Sal"},
    {L"Typography", L"Tipografi"},
    {L"Unsaved changes", L"Kaydedilmemiş değişiklikler"},
    {L"Use 0 for automatic width, or set a fixed width from 190 to 400.", L"Otomatik genişlik için 0 girin veya 190 ile 400 arasında sabit bir genişlik seçin."},
    {L"Use 0 to keep the popup open until it is dismissed.", L"Pencereyi siz kapatana kadar açık tutmak için 0 girin."},
    {L"Use Windhawk settings", L"Windhawk ayarlarını kullan"},
    {L"Wed", L"Çar"},
    {L"Weekly (Default)", L"Haftalık (varsayılan)"},
    {L"Windows / System", L"Windows / Sistem"},
    {L"Yesterday", L"Dün"},
    {L"footer.duration", L"{duration} kaldı"},
    {L"footer.heading", L"{prayer}, saat {time}"},
    {L"footer.inline", L"{heading} · {duration}"},
    {L"footer.tomorrow", L"Yarın: {heading}"},
    {L"h", L"sa"},
    {L"hour", L"saat"},
    {L"hours", L"saat"},
    {L"m", L"dk"},
    {L"minute", L"dakika"},
    {L"minutes", L"dakika"},
    {L"notifications.mute", L"{prayer} bildirimlerini kapat"},
    {L"notifications.prayer-time", L"{prayer} vakti"},
    {L"notifications.unmute", L"{prayer} bildirimlerini aç"},
    {L"s", L"sn"},
    {L"second", L"saniye"},
    {L"seconds", L"saniye"},
    {L"settings.custom-percent", L"%{value} (özel)"},
    {L"settings.invalid-value", L"{setting} değerini denetleyin."},
};

static constexpr std::wstring_view supported[] = {L"ar", L"de", L"fr", L"nl", L"tr"};
static std::atomic<int> active{-1};

static int LocaleIndex(std::wstring_view code)
{
    for (size_t i = 0; i < ARRAYSIZE(supported); ++i)
        if (supported[i] == code) return static_cast<int>(i);
    return -1;
}

static bool PackCode(std::wstring_view code) { return LocaleIndex(code) >= 0; }

static void Load(std::wstring_view selected)
{
    if (selected.empty() || selected == L"system")
    {
        wchar_t locale[LOCALE_NAME_MAX_LENGTH]{};
        if (LCIDToLocaleName(MAKELCID(GetUserDefaultUILanguage(), SORT_DEFAULT),
                             locale, ARRAYSIZE(locale), 0))
        {
            std::wstring_view code(locale);
            selected = code.substr(0, code.find(L'-'));
        }
        active.store(LocaleIndex(selected));
        return;
    }
    active.store(LocaleIndex(selected));
}

static std::wstring Text(std::wstring_view id, std::wstring_view fallback)
{
    const auto find = [&](const auto& entries) -> std::wstring {
        for (const auto& [key, value] : entries)
            if (id == key) return std::wstring(value);
        return std::wstring(fallback);
    };
    switch (active.load())
    {
    case 0: return find(ar);
    case 1: return find(de);
    case 2: return find(fr);
    case 3: return find(nl);
    case 4: return find(tr);
    default: return std::wstring(fallback);
    }
}

static std::wstring Text(std::wstring_view english) { return Text(english, english); }

static std::wstring Format(std::wstring_view id, std::wstring_view fallback,
                           std::initializer_list<std::pair<std::wstring_view, std::wstring_view>> fields)
{
    const auto pattern = Text(id, fallback);
    std::wstring result;
    for (size_t pos = 0; pos < pattern.size();)
    {
        bool replaced = false;
        for (const auto& [key, value] : fields)
            if (pattern.compare(pos, key.size(), key) == 0)
            {
                result += value;
                pos += key.size();
                replaced = true;
                break;
            }
        if (!replaced) result += pattern[pos++];
    }
    return result;
}
} // namespace localization

// Minimal JSON string reader for the two fields written by our trusted updater.
// Handles standard JSON escapes and Unicode escapes, including surrogate pairs.

static std::wstring JsonField(const std::wstring &json, const wchar_t *key)
{
    std::wstring token = L"\"" + std::wstring(key) + L"\"";
    size_t at = json.find(token);
    if (at == std::wstring::npos)
        return L"";
    at = json.find(L':', at + token.size());
    if (at == std::wstring::npos)
        return L"";
    at = json.find_first_not_of(L" \r\n\t", at + 1);
    if (at == std::wstring::npos || json[at] != L'"')
        return L"";
    std::wstring out;
    for (size_t i = at + 1; i < json.size(); i++)
    {
        wchar_t c = json[i];
        if (c == L'"')
            break;
        if (c != L'\\')
        {
            out += c;
            continue;
        }
        if (++i >= json.size())
            break;
        c = json[i];
        if (c == L'u' && i + 4 < json.size())
        {
            unsigned code = 0;
            bool valid = true;
            for (int j = 0; j < 4; j++)
            {
                wchar_t h = json[i + 1 + j];
                unsigned v;
                if (h >= L'0' && h <= L'9')
                    v = h - L'0';
                else if (h >= L'a' && h <= L'f')
                    v = h - L'a' + 10;
                else if (h >= L'A' && h <= L'F')
                    v = h - L'A' + 10;
                else
                {
                    valid = false;
                    break;
                }
                code = code * 16 + v;
            }
            if (valid)
            {
                out += (wchar_t)code;
                i += 4;
            }
            continue;
        }
        switch (c)
        {
        case L'n':
            out += L'\n';
            break;
        case L'r':
            out += L'\r';
            break;
        case L't':
            out += L'\t';
            break;
        default:
            out += c;
            break;
        }
    }
    return out;
}

static int g_mosqueHijriAdjustment{};
static bool g_hasHijriMetadata{};

static std::pair<std::wstring, std::wstring> HijriForDate(const SYSTEMTIME &today, int adjustment)
{
    const int a = (14 - today.wMonth) / 12;
    const int y = today.wYear + 4800 - a;
    const int m = today.wMonth + 12 * a - 3;
    const int julianDay = today.wDay + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045 + adjustment;
    // Kuwaiti arithmetic calendar, verified against MAWAQIT's offline helper:
    // https://github.com/mawaqit/mawaqit-py (mawaqit.hijri).
    // Apply the mosque adjustment to the civil day before conversion.
    constexpr int epoch = 1948084;
    constexpr int cycleDays = 10631;
    constexpr double yearDays = cycleDays / 30.0;
    constexpr double phase = 8.01 / 60.0;
    const int elapsed = julianDay - epoch;
    if (elapsed < 0)
        return {};
    const int cycle = elapsed / cycleDays;
    const int inCycle = elapsed % cycleDays;
    const int yearInCycle = static_cast<int>(std::floor((inCycle - phase) / yearDays));
    const int yearDay = inCycle - static_cast<int>(std::floor(yearInCycle * yearDays + phase));
    const int hijriYear = cycle * 30 + yearInCycle;
    const int hijriMonth = std::min(12, static_cast<int>(std::floor((yearDay + 28.5001) / 29.5)));
    const int hijriDay = yearDay - static_cast<int>(std::floor(29.5001 * hijriMonth - 29.0));
    if (hijriYear >= 1 && hijriMonth >= 1 && hijriDay >= 1 && hijriDay <= 30)
    {
        static const wchar_t *months[] = {
            L"Muharram", L"Safar",   L"Rabi' al-Awwal", L"Rabi' al-Thani", L"Jumada al-Ula", L"Jumada al-Akhirah",
            L"Rajab",    L"Sha'ban", L"Ramadan",        L"Shawwal",        L"Dhu al-Qi'dah", L"Dhu al-Hijjah"};
        wchar_t full[120], numeric[32];
        swprintf(full, 120, L"%d %ls %d %ls", hijriDay, localization::Text(months[hijriMonth - 1]).c_str(),
                 hijriYear, localization::Text(L"AH").c_str());
        swprintf(numeric, 32, L"%02d-%02d-%04d", hijriDay, hijriMonth, hijriYear);
        return {full, numeric};
    }
    return {};
}

static void LoadMetadata()
{
    g_hasHijriMetadata = false;
    g_mosqueName = L"Mosque";
    g_hijriDate = L"";
    g_hijriNumeric = L"";
    std::wstring path = CachePath();
    if (path.empty())
        return;
    size_t slash = path.find_last_of(L'\\');
    if (slash == std::wstring::npos)
        return;
    path = path.substr(0, slash + 1) + L"metadata.json";
    std::ifstream f(path.c_str(), std::ios::binary);
    if (!f)
        return;
    std::string bytes((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    if (bytes.size() > 65536)
        return;
    std::wstring json = Utf8ToWide(bytes);
    std::wstring name = JsonField(json, L"mosqueName");
    if (!name.empty())
        g_mosqueName = name;
    // Recalculate from the current local day, rather than retaining a stale
    // one-day snapshot in metadata.json across a week-long schedule cache.
    // The Kuwaiti calendar is shifted by the mosque's Mawaqit
    // hijriAdjustment. Moon-sighting changes are picked up on the next fetch.
    SYSTEMTIME today{};
    GetLocalTime(&today);
    const std::wstring adjustmentText = JsonField(json, L"hijriAdjustment");
    int adjustment = 0;
    if (!adjustmentText.empty())
    {
        wchar_t *end = nullptr;
        long value = wcstol(adjustmentText.c_str(), &end, 10);
        if (end != adjustmentText.c_str() && *end == 0 && value >= -5 && value <= 5)
            adjustment = (int)value;
    }
    g_mosqueHijriAdjustment = adjustment;
    g_hasHijriMetadata = true;
    auto dates = HijriForDate(today, adjustment);
    g_hijriDate = std::move(dates.first);
    g_hijriNumeric = std::move(dates.second);
    if (!g_hijriNumeric.empty())
        Wh_Log(L"[Mawaqit][Hijri] date=%ls adjustment=%d source=kuwaiti+mosque-adjustment",
               g_hijriNumeric.c_str(), adjustment);
}

static bool ParseDay(const std::wstring &line, const std::wstring &date, std::vector<Prayer> &out)
{
    if (line.size() < date.size() + 1 || line.compare(0, date.size(), date) != 0 || line[date.size()] != L'|')
        return false;
    std::wistringstream s(line.substr(date.size() + 1));
    std::wstring item;
    std::vector<Prayer> result;
    for (int i = 0; i < 5; i++)
    {
        if (!std::getline(s, item, L'|') || item.size() != 5 || item[2] != L':' || item[0] < L'0' || item[0] > L'2' ||
            item[1] < L'0' || item[1] > L'9' || item[3] < L'0' || item[3] > L'5' || item[4] < L'0' || item[4] > L'9')
            return false;
        int hour = (item[0] - L'0') * 10 + item[1] - L'0';
        int minute = (item[3] - L'0') * 10 + item[4] - L'0';
        if (hour > 23)
            return false;
        result.push_back({kNames[i], hour * 60 + minute});
    }
    // v1 caches contain only prayer times; v2 adds five Iqamah fields.
    if (std::getline(s, item, L'|'))
    {
        result[0].iqamahDelay = ParseIqamahDelay(item, result[0].minute);
        for (int i = 1; i < 5; ++i)
        {
            if (!std::getline(s, item, L'|'))
                return false;
            result[i].iqamahDelay = ParseIqamahDelay(item, result[i].minute);
        }
        // v3 adds Shuruq; newer caches optionally append Imsak.
        if (std::getline(s, item, L'|'))
        {
            if (std::getline(s, item, L'|') && std::getline(s, item, L'|'))
                return false;
        }
    }
    out = result;
    return true;
}

static int ParseShuruq(const std::wstring &line)
{
    // v3: date | five adhan times | five Iqamah fields | Shuruq.
    std::vector<std::wstring> fields;
    std::wistringstream stream(line);
    std::wstring part;
    while (std::getline(stream, part, L'|'))
        fields.push_back(part);
    if (fields.size() != 12 && fields.size() != 13)
        return -1;
    const std::wstring &time = fields[11];
    if (time.size() != 5 || time[2] != L':' || time[0] < L'0' || time[0] > L'2' || time[1] < L'0' || time[1] > L'9' ||
        time[3] < L'0' || time[3] > L'5' || time[4] < L'0' || time[4] > L'9')
        return -1;
    int hour = (time[0] - L'0') * 10 + (time[1] - L'0');
    return hour <= 23 ? hour * 60 + (time[3] - L'0') * 10 + time[4] - L'0' : -1;
}

static int ParseImsak(const std::wstring &line)
{
    // date | five adhan | five Iqamah | Shuruq | optional Imsak.
    std::vector<std::wstring> fields;
    std::wistringstream stream(line);
    std::wstring part;
    while (std::getline(stream, part, L'|'))
        fields.push_back(part);
    if (fields.size() != 13)
        return -1;
    const std::wstring &time = fields[12];
    if (time.size() != 5 || time[2] != L':' || time[0] < L'0' || time[0] > L'2' || time[1] < L'0' || time[1] > L'9' ||
        time[3] < L'0' || time[3] > L'5' || time[4] < L'0' || time[4] > L'9')
        return -1;
    int hour = (time[0] - L'0') * 10 + time[1] - L'0';
    return hour <= 23 ? hour * 60 + (time[3] - L'0') * 10 + time[4] - L'0' : -1;
}

// Treat local dates as calendar days, independent of DST or time of day.
constexpr ULONGLONG kCalendarDayTicks = 864000000000ULL;
static long long CalendarDay(SYSTEMTIME date)
{
    date.wHour = date.wMinute = date.wSecond = date.wMilliseconds = 0;
    FILETIME ft{};
    if (!SystemTimeToFileTime(&date, &ft)) return 0;
    ULARGE_INTEGER value{};
    value.LowPart = ft.dwLowDateTime;
    value.HighPart = ft.dwHighDateTime;
    return static_cast<long long>(value.QuadPart / kCalendarDayTicks);
}

static SYSTEMTIME CalendarDate(long long day)
{
    ULARGE_INTEGER value{};
    value.QuadPart = static_cast<ULONGLONG>(day) * kCalendarDayTicks;
    FILETIME ft{value.LowPart, value.HighPart};
    SYSTEMTIME date{};
    FileTimeToSystemTime(&ft, &date);
    return date;
}

static long long LocalCalendarDay()
{
    SYSTEMTIME local{};
    GetLocalTime(&local);
    return CalendarDay(local);
}

static long long g_scheduleCalendarDay{};
static long long g_livePrayerDay{};
static int g_yesterdayShuruq{-1}, g_yesterdayImsak{-1};
static int g_tomorrowShuruq{-1}, g_tomorrowImsak{-1};

static void LoadSchedule(const SYSTEMTIME &now)
{
    std::wstring today = DateKey(now);
    if (today == g_loadedDate)
        return;
    LoadMetadata();
    FILETIME ft;
    SystemTimeToFileTime(&now, &ft);
    ULARGE_INTEGER v;
    v.LowPart = ft.dwLowDateTime;
    v.HighPart = ft.dwHighDateTime;
    SYSTEMTIME previous, next;
    v.QuadPart -= 864000000000ULL;
    ft.dwLowDateTime = v.LowPart;
    ft.dwHighDateTime = v.HighPart;
    FileTimeToSystemTime(&ft, &previous);
    std::wstring yesterday = DateKey(previous);
    v.QuadPart += 2ULL * 864000000000ULL;
    ft.dwLowDateTime = v.LowPart;
    ft.dwHighDateTime = v.HighPart;
    FileTimeToSystemTime(&ft, &next);
    std::wstring tomorrow = DateKey(next);
    std::wstring path = CachePath();
    std::wifstream file(path.c_str());
    if (!file)
        return;
    std::wstring line;
    std::vector<Prayer> previousDay, a, b;
    int sunrise = -1, previousSunrise = -1, nextSunrise = -1;
    int imsak = -1, previousImsak = -1, nextImsak = -1;
    while (std::getline(file, line))
    {
        if (previousDay.empty() && ParseDay(line, yesterday, previousDay))
        {
            previousSunrise = ParseShuruq(line);
            previousImsak = ParseImsak(line);
        }
        if (a.empty() && ParseDay(line, today, a))
        {
            sunrise = ParseShuruq(line);
            imsak = ParseImsak(line);
        }
        if (b.empty() && ParseDay(line, tomorrow, b))
        {
            nextSunrise = ParseShuruq(line);
            nextImsak = ParseImsak(line);
        }
        if (!previousDay.empty() && !a.empty() && !b.empty())
            break;
    }
    if (a.size() != 5)
        return;
    g_yesterday = previousDay;
    g_today = a;
    g_shuruqMinute = sunrise;
    g_imsakMinute = imsak;
    g_tomorrow = b;
    g_yesterdayShuruq = previousSunrise;
    g_yesterdayImsak = previousImsak;
    g_tomorrowShuruq = nextSunrise;
    g_tomorrowImsak = nextImsak;
    g_scheduleCalendarDay = CalendarDay(now);
    g_loadedDate = today;
}

// Presentation only: schedule comparisons continue to use minutes since midnight.
static bool g_use12HourTime = false;
static bool g_showAmPm = true;
static std::wstring FormatClockTime(int minute)
{
    const int dayMinute = ((minute % 1440) + 1440) % 1440;
    const int hour = dayMinute / 60;
    wchar_t text[16];
    if (!g_use12HourTime)
        swprintf(text, 16, L"%02d:%02d", hour, dayMinute % 60);
    else
        swprintf(text, 16, L"%d:%02d%ls", hour % 12 == 0 ? 12 : hour % 12, dayMinute % 60,
                 g_showAmPm ? (hour < 12 ? L" AM" : L" PM") : L"");
    return text;
}

static bool g_enablePopup = true;
static bool g_prayerTrackerEnabled = true;
static int g_minimumNowMinutes = 5;
static int g_passedReminderMinutes = 30;

static int PrayerNowEndMinute(const Prayer &prayer, int nextAdhanMinute)
{
    return std::min(nextAdhanMinute, prayer.minute + std::max(g_minimumNowMinutes, prayer.iqamahDelay));
}
static int g_gracePrayerIndex = -1;
static void RefreshPrayerMarks(long long today);
static unsigned PrayerMarksForDay(long long day);
static int RecentUncheckedPrayer(const std::vector<Prayer> &prayers, int nowMinute, unsigned marks);

// Keep the toast identity separate from the Explorer process hosting the mod.
static constexpr wchar_t kPrayerToastAppId[] = L"Windhawk.Mawaqit.PrayerClock";
static bool g_prayerNotifications = false;
static constexpr int kBellColumn = 34;
static int g_bellHovered = -1;
static constexpr wchar_t kMutedPrayersKey[] = L"PrayerNotificationsMutedV1";
static constexpr PCWSTR kDeliveredPrayerKeys[] = {
    L"PrayerToastFajrDay", L"PrayerToastDhuhrDay", L"PrayerToastAsrDay",
    L"PrayerToastMaghribDay", L"PrayerToastIshaDay"
};

// 48 px violet badge artwork derived from the pill paths. The two changing
// styles use Fajr as their stable app identity.
struct PrayerBadge {
    const char *png;
    DWORD size;
};
static PrayerBadge PrayerBadgeForStyle(std::wstring_view style)
{
    alignas(DWORD) static const char badge0[] =
        "\x89\x50\x4e\x47\x0d\x0a\x1a\x0a\x00\x00\x00\x0d\x49\x48\x44\x52\x00\x00\x00\x30\x00\x00\x00\x30\x08\x06\x00\x00\x00\x57\x02\xf9"
        "\x87\x00\x00\x07\xd4\x49\x44\x41\x54\x78\xda\xd5\x9a\x7b\x50\x54\xd7\x1d\xc7\x3f\x67\xef\x2e\xbb\xcb\xf2\xd6\x58\x4d\x3a\x9d\x11"
        "\x34\x09\x3e\x1a\x83\x55\x03\x02\x0a\x12\xe5\xe5\x23\x71\x82\x4d\xd2\x58\x4d\x26\x1a\x0c\xe2\x23\xd4\x2a\xc6\xe2\x5a\xdb\x19\x4d"
        "\xd4\xb1\x36\x46\x6b\x8d\x4e\x91\x38\xb1\xa6\x6a\x47\x19\x23\x45\x23\xf8\x4e\xd4\x3c\x8c\x71\x54\x88\xd2\xa9\x8f\x50\x23\xa0\xb0"
        "\x2b\xcb\xee\xe9\x1f\xc0\xdd\xdd\xa2\x70\x77\x55\x26\x9c\xbf\xee\xb9\xf7\x77\xce\xf9\x7d\xcf\xf9\xbd\xcf\x15\x52\x4a\xba\x72\xd3"
        "\x3f\x88\x49\x52\xe3\xac\x11\x3a\x94\x44\x9d\x24\x1e\x88\x96\x82\x28\xa0\x07\x60\x69\x21\xa9\x07\x79\x5d\x48\x51\xe9\x12\xf2\x2c"
        "\x88\xc3\x3a\x45\x7f\x70\x77\xf9\xfc\x9b\xf7\xbb\xb6\xf0\xf7\x04\x92\x92\xac\xa6\xc0\x46\xfd\x0b\x48\x39\x19\x48\x06\x74\x3e\x4e"
        "\xe1\x04\x4a\x85\x90\x85\xf5\x01\xae\xed\x07\x0e\x14\xd8\x3b\x05\x40\x56\xdc\x2a\x73\x03\x0d\x6f\x4a\xe4\x5c\xa0\xd7\x03\x92\x84"
        "\xab\x52\xb0\x22\x48\x5a\xd6\x6e\x3b\x32\xc7\xf6\xd0\x00\x64\xc4\x2d\xcd\x04\xfe\x04\xf4\x7e\x38\x12\x2d\x2a\x85\x10\xb9\xbb\x0f"
        "\xe7\xef\x79\xa0\x00\x92\x92\xac\xa6\x40\xbb\x6e\x19\x42\xe4\x76\x92\x6e\x16\x2a\x8d\xce\x37\xfe\xf9\x79\x41\xc3\x7d\x03\x48\x4d"
        "\xfc\x63\x2f\xa5\xc9\x55\x0c\x0c\xf2\x95\x8b\x88\x6e\x41\x00\xfc\x70\xe3\xb6\x1f\x87\xc1\x49\x1c\xce\xcc\x3d\x27\x0a\xae\xb5\x47"
        "\xd6\xae\xe2\x65\x26\x58\x23\x95\x26\x79\xc8\x1f\xe6\x13\x53\xfa\xb3\x79\x67\x2e\x9b\x77\xe6\x92\x98\xd2\xdf\x77\x00\x92\xc1\xe8"
        "\x95\x43\x99\x09\xd6\x48\xbf\x00\x8c\x19\x6e\xed\x21\x9d\xca\x5e\x90\x91\xbe\xae\x1d\x16\x61\x61\x46\x5e\x2a\x8a\xa2\x43\x51\x74"
        "\xcc\xc8\x4b\x25\x2c\xc2\xe2\x8f\x28\x45\x49\xa7\xbe\x24\x63\xa8\xb5\xa7\x4f\x00\xb2\xe2\x56\x99\xf5\x52\xf9\x04\xe8\xeb\xcf\xaa"
        "\xd9\x73\x53\x09\x0e\x31\xab\xfd\xe0\x10\x33\x6f\xcc\x19\xe3\xa7\x3a\xc8\x48\xa9\x57\xf6\x24\x25\x59\x4d\x9a\x01\x34\xc8\xfa\xd5"
        "\xfe\x88\x0d\xc0\x8b\xaf\x26\x10\x9f\x1c\xdd\xe6\x7d\xc2\xa8\x7e\x4c\xfa\xf5\x70\xff\x6c\x13\xc4\x58\x1a\x95\x95\x9a\x00\x64\xc4"
        "\x2d\xcd\x94\x82\xd7\xfd\x59\x28\x6d\x42\x0c\x2f\xbf\x36\x42\xed\x37\x36\x36\xe1\x70\x38\xd5\xfe\x2b\xd3\x92\x48\x1d\xf7\xb4\x7f"
        "\xe7\x20\xc9\x4e\x8f\x5d\x92\xd6\xae\x15\xca\x8a\x5b\x65\xae\xa7\xe1\x8c\x3f\x72\x3f\x3e\x6b\x28\xaf\xcf\x1a\x8d\x10\x2d\x0b\xba"
        "\x24\xcb\x0a\x76\x20\x84\x60\xde\xe2\x09\x08\x9d\x68\x65\x84\xad\x1f\x94\x51\xb4\xb1\xcc\x1f\x1c\x15\x0d\x46\xe7\x00\x4f\xaf\xed"
        "\x15\x0b\xd5\x53\x9f\x03\xf8\xc4\xbc\x10\xf0\xea\x9b\x29\x3c\xff\xd2\x33\x5e\xef\x37\xac\x29\xa1\xbc\xf4\xac\xaa\x03\x33\xf2\x52"
        "\x55\xfa\x97\x5e\x4b\x24\x38\xc4\xcc\xfa\xd5\xfb\x90\x2e\x9f\x22\x81\xa8\x40\xbb\x92\x0d\xac\x6a\x73\x02\xe9\xe9\x6b\x8c\xd4\xd4"
        "\x56\x0a\x78\x54\xeb\x6c\x06\x83\x42\x5e\xc1\x04\x2f\x99\x97\x12\x36\xfe\xb9\x84\x1d\x5b\x8f\x7b\xd1\x4e\x7c\x39\x96\xa9\x33\x46"
        "\xa9\x27\x04\x50\x5e\x7a\x96\x15\x4b\x76\x79\x89\x99\x86\x76\xcd\x82\x25\xb2\x35\xe4\x50\x75\x40\xd4\xd6\x65\xf9\xc2\x7c\x80\x51"
        "\xcf\xe2\x77\x7f\xe9\xc5\x7c\x93\xc3\xc9\xbb\xd6\x9d\xec\xd8\x7a\x1c\xa3\xc9\xc0\xa4\x29\xf1\x4c\x9a\x12\x8f\xd1\x64\xe0\xe3\xa2"
        "\xa3\xac\xfc\xfd\x2e\x9a\x9a\x5c\x5e\x8a\x5d\xf0\xce\x24\x02\x8c\x3e\x05\xc5\x3d\x6f\xcb\x86\xe7\xdb\x2a\x71\x73\x54\xa9\x99\xf9"
        "\x82\xe5\x93\x18\x34\xc4\x1d\x12\xd9\x1a\x1a\x59\xfc\x9b\x8f\xf8\x74\xdf\x19\x00\x72\xe6\xa5\x33\x79\xda\x48\x26\x4f\x1b\x49\xce"
        "\xbc\x74\x00\xf6\xef\xfd\x9a\x25\xf3\x3e\xc2\x66\x6b\x54\xc7\x3d\x3d\x34\x92\x45\xcb\xb2\x08\x08\xd0\xfb\x62\x96\x5e\xf1\x02\x90"
        "\x1a\x67\x8d\x00\x92\xb4\x8e\xcf\x2b\x98\xe0\xc5\x7c\x6d\x4d\x03\xf3\x73\x0a\x39\x7d\xa2\xb2\x39\x76\x1a\x33\x90\xe4\xd4\x81\xea"
        "\xf7\xe4\xd4\x81\x24\x8d\x19\x00\xc0\xc9\x63\x15\xe4\xe7\x6c\xa1\xb6\xc6\x1d\xe6\xc4\x0c\x8d\x64\xce\xdb\xe3\x7c\xe0\x5f\xa6\x3c"
        "\x97\x64\x0d\x53\x01\x18\xd0\x8f\x00\x14\xad\xa6\x72\xf8\xc8\x27\xd5\x7e\xcd\xcd\x7a\x16\xe4\x14\x72\xf1\xdc\x55\x00\x62\x47\x3c"
        "\xc1\xec\x85\x63\xdb\x8c\x9b\x9d\x3f\x96\xd8\xc4\x27\x00\x38\xff\xed\x15\xf2\x67\x6e\xa1\xce\x03\x44\x62\x4a\x3f\xc6\x68\x37\xb1"
        "\x8a\xc3\xae\x24\xaa\x00\xa4\x94\x9a\x3c\xcc\xa3\x3f\x8d\x60\xda\xac\xd1\x6e\xb1\xb1\x35\xb2\x30\xb7\x88\xcb\x95\xd5\x2d\x3b\x3f"
        "\x80\x05\x4b\x27\xa2\xd7\xb7\xf5\x8f\x7a\x83\xc2\x82\x3f\x4c\x64\xe4\xe8\xe6\x93\xb8\x54\xf1\x3d\x0b\x67\x15\x61\xb7\x39\x54\x9a"
        "\xe9\xb3\x47\xd3\xeb\xb1\x70\x6d\x7e\x41\x10\xef\xa9\x03\xd1\x5a\xbd\xac\xa7\xc2\xbd\xbf\x62\x2f\x97\x2a\xbe\x07\x20\x25\xe3\x29"
        "\xde\x5a\x34\x1e\x45\x71\x33\xbf\x63\xeb\x71\x76\x6d\x3b\xe1\xde\x36\x45\x47\xde\xef\xc6\x33\x2a\xed\xe7\x00\x54\x5e\xb8\xce\xfa"
        "\x55\x9f\xa8\xdf\x8d\x26\x03\x2f\x4e\x4d\xd0\xea\xda\x9e\x74\x9f\x80\xe8\x38\xe6\x09\x0a\x36\x91\x30\xaa\x9f\xda\xff\xec\xe8\x45"
        "\x4a\x8b\xbf\x02\x60\x58\x7c\x5f\x72\xe7\x67\xa8\xce\x0a\x60\xfb\x96\xa3\xfc\x75\x4d\x09\x1b\x56\xef\xe3\xe3\xa2\xa3\x6e\xf9\xd5"
        "\x09\x66\xe5\x67\x32\x24\xb6\x0f\x00\xfb\x76\x7f\xc1\xc9\x63\x15\x6e\x51\x7a\xb6\x3f\x96\x20\x93\x16\x4d\x78\xdc\xf3\x04\xba\x75"
        "\x44\xfe\x8b\xd8\x3e\x18\x0c\x6e\x35\x69\x65\x2a\xbc\x5b\x10\x73\x16\x8e\xf3\xda\xf9\xa2\x8d\x65\x6c\x5a\x5b\xaa\xfa\x85\x0f\xde"
        "\x2b\xf5\xf2\xbc\x8a\xa2\x63\xee\xa2\x71\x6a\x84\xea\x09\xd0\x60\x50\x18\xfc\x4c\x94\xa6\x74\xc3\x13\x40\x50\x47\xd4\x7d\xa3\xdd"
        "\x2e\xa2\xfe\xb6\x9d\x33\x5f\x54\x01\x30\x35\x3b\x99\xe0\x50\xb3\xc7\xce\x1f\xe1\xc3\xbb\x84\x09\x1f\x6e\x2c\xf3\x62\x34\x24\x2c"
        "\x90\x29\xd9\xc9\x00\x7c\x75\xfa\x32\xf5\xb7\xef\xa8\xdf\x1e\x8f\xd6\xe4\x8e\x42\x3a\x4c\x68\x3c\xdb\x4f\x7a\x86\xaa\xcf\x97\x2a"
        "\xaa\x91\x2e\x49\x70\x88\x99\x84\x14\xb7\x58\x7d\x7d\xfa\x32\x9b\xd7\x1d\xb8\xe7\x1c\x9b\xde\xdf\xcf\x37\x5f\xfe\x5b\xed\x8f\x48"
        "\xe9\x4f\x50\xb0\x09\xe9\x92\x54\x7d\x57\xed\x5e\xab\x57\xa8\x66\x93\xda\x0a\xa0\xc3\x9c\x2f\x30\xc8\xa8\x3e\xdf\xae\x6b\x2e\x1c"
        "\xc4\x0c\x8b\xf4\x72\x40\x5b\x36\x1c\x6c\x37\xb6\x91\x2e\x49\xe1\x86\x4f\xbd\x1c\x62\xcc\xb0\xe6\xd0\xab\xae\xd6\x5d\x8c\xb0\x04"
        "\x6b\xd1\x01\xea\x3c\x01\xdc\xe8\xd0\xf0\x7a\xc8\xb8\xd3\xd9\x1c\x0e\xf4\xf4\x30\x79\x76\x9b\x83\x6f\xbe\xac\xea\x70\xd5\x33\xa7"
        "\x2f\x7b\x99\xce\x56\xb3\xe9\x6c\x72\xde\x75\xad\x76\xda\x0f\x2a\x00\x21\xb9\xe0\x4f\x6c\xdb\xad\xbb\x5b\x75\x6e\x54\xdf\x42\x4b"
        "\x85\x46\xca\x66\x5a\x75\x8e\x47\x82\xfd\xcd\xd4\xce\x7b\x9e\xc0\xb7\xfe\x4c\xa1\xd3\xb9\x77\xca\xe5\x72\x69\x1e\xe7\x49\xeb\x39"
        "\x87\x8f\x79\xda\x39\x15\x80\x4b\x70\xa8\xab\x15\x75\xa5\x14\xe5\x2a\x00\x9d\xa2\x3f\xd8\x52\xab\xec\x2a\xad\xc9\xe1\xd0\x97\xa9"
        "\x00\x76\x97\xcf\xbf\x89\x10\xfb\xbb\x10\x80\x7f\x95\x7c\xfe\xdb\x5a\xef\x84\x06\xd7\xdf\xba\x90\x00\x15\xb6\x49\x68\x5c\xa1\x61"
        "\x7f\x97\x70\xa5\x0b\x70\x7f\xb5\xc1\xe8\xfa\x47\x1b\x00\xc5\xc5\x33\xef\x20\x58\xf9\xa3\xdf\x7b\xc4\x72\xcf\xaa\x84\x97\x0d\x0b"
        "\x92\x96\xb5\x20\x2a\x7f\xac\xcc\x0b\xc4\x45\x9b\xb1\x69\xdd\x3d\x0b\x5b\xdb\x8e\xcc\xb1\x89\xce\x2b\xa1\xfb\xb1\xfb\x72\xe6\xff"
        "\xdf\xe4\xb4\xc9\xa4\x77\x1f\xce\xdf\x93\x11\xb7\x74\x3d\x30\xdd\x33\x72\x34\x07\x06\xa8\x34\xa1\xe1\x16\x06\x0d\xe9\x4d\xf7\x1e"
        "\x21\xea\x3b\x93\xd9\xe0\x95\x27\xb7\xd7\x4c\x66\x83\xfa\xdc\xbd\x47\x08\x83\x86\xf4\x26\x34\xdc\x5d\xfc\x35\x07\x06\x10\x12\x16"
        "\xe8\x95\x72\x02\xef\xed\x39\xf2\xf6\xde\x76\x2b\x73\xad\xad\xf9\xfe\x4b\x39\x84\x64\xf0\xcf\x7a\x77\x67\xc5\x5f\xa6\x12\x68\x31"
        "\x76\xea\x6e\x37\xd4\xdf\xe1\xad\x69\x9b\xa8\xfa\xee\xbf\x00\x9f\xc9\xb0\xd0\x84\xe2\xe2\x99\x77\x34\x15\x77\x0f\x1c\x28\xb0\x4b"
        "\x45\x49\x43\xc8\xf3\x31\xc3\xa2\x3a\x9d\x79\x80\x40\x8b\x91\x98\x61\x51\x00\x15\x7a\x97\x6e\xec\xdd\x98\x6f\x37\x1f\x28\x2e\x5b"
        "\x50\x2d\x74\xae\xb4\x53\x27\x2a\xab\x6e\xd5\xd9\x3a\x1d\xc0\xad\x3a\x1b\xa7\x4e\x54\x56\x29\x4e\x9e\xdd\x75\x2c\xff\xfa\x3d\x15"
        "\xbb\xa3\x2b\xa6\x8c\xa1\xd6\x9e\x96\x70\xcb\xde\x5e\x8f\x85\x3f\xd5\x99\x00\xae\xfd\xe7\xe6\x29\x7b\x6d\x63\x7a\x7b\xcc\x6b\x02"
        "\xd0\x5a\x37\x15\x37\x6b\x96\x77\xe6\x25\x9f\x05\xcb\x74\x2d\x57\xae\x3e\x5d\xb3\xa6\xc7\x2e\x49\x13\x42\xb7\x06\x88\x7a\x18\x5c"
        "\x0b\xc4\x45\x89\x9c\x79\x37\x6b\xf3\x40\x00\xa8\x16\xca\xae\x64\x4b\x41\x9e\x2f\xc5\xe0\xf6\xed\x3b\x57\x40\xbc\x63\x33\x36\xad"
        "\xf3\xf5\xc6\xde\xef\x5f\x0d\xd2\xd3\xd7\x18\x75\xb5\x35\x2f\xb8\xa4\xee\x57\x02\x99\xa2\xb5\x34\xe9\xd1\x9c\x40\x89\x94\x62\x0b"
        "\xe1\x21\xdb\xef\x65\x65\x1e\x1a\x00\xcf\xf6\x5c\x92\x35\xcc\x61\x57\x12\x5b\xca\x7d\xd1\x20\xfb\x48\xc4\x23\x02\x82\x5b\x76\xf8"
        "\x96\x40\x56\x03\x17\x40\x9c\x93\x52\x94\x3b\x1c\xfa\xb2\xd6\x90\xf8\xbe\xc4\xae\xab\xff\x6e\xf3\x3f\xe3\xec\xd6\x4d\xce\xb7\xca"
        "\x19\x00\x00\x00\x00\x49\x45\x4e\x44\xae\x42\x60\x82";
    if (style == L"mosque") return {badge0, sizeof(badge0) - 1};
    alignas(DWORD) static const char badge1[] =
        "\x89\x50\x4e\x47\x0d\x0a\x1a\x0a\x00\x00\x00\x0d\x49\x48\x44\x52\x00\x00\x00\x30\x00\x00\x00\x30\x08\x06\x00\x00\x00\x57\x02\xf9"
        "\x87\x00\x00\x07\x50\x49\x44\x41\x54\x78\xda\xd5\x5a\x7b\x50\x54\x55\x18\xff\x9d\xbd\x97\x85\x75\x17\x58\x76\x05\x5a\x45\x09\x49"
        "\xe2\x61\x85\xbd\x05\x5b\x5c\x07\x0b\x51\xc7\x7c\x36\x16\x95\x33\x4e\x29\x85\x85\x1a\x6a\x50\xd2\x16\xd2\x54\x53\x2a\x68\xa3\x4d"
        "\x83\x29\x28\x4d\x30\xa5\xc9\xc3\xc6\x0c\x65\x13\x1b\x35\xb3\x9a\x0c\x23\xb1\xd0\xa0\x97\x0b\x2a\xbb\x2c\xfb\xb8\xa7\x3f\x80\xbb"
        "\xef\x05\x76\x57\xb4\x6f\x66\x67\xf6\x3c\xee\x77\xbe\xdf\x3d\xbf\xef\x3b\xdf\x39\xe7\x12\x4a\x29\xfe\xcf\xc2\xfa\x43\x49\x46\x8a"
        "\x5a\x26\x00\xa3\x14\x50\x4c\x05\x90\x40\x09\x62\x01\x44\x00\x10\xf7\x77\xd1\x01\xf4\x2f\x42\x49\x2b\x47\xe8\x59\x80\x1c\x13\x30"
        "\xec\xd1\x1a\xcd\xfa\x4e\x5f\xc7\x26\xde\xce\x80\x4a\xa5\x0e\x1a\x65\x64\x17\x81\xd2\xa7\x00\x4c\x07\x20\x18\xa6\x0a\x0b\x80\xc3"
        "\x84\xd0\x72\x9d\x90\xab\x6e\x68\x28\x34\x8c\x08\x80\xc5\x29\x9b\x44\x7a\xe8\x9f\xa7\xa0\xab\x01\x28\xfc\xc4\x84\x0e\x4a\xf0\xae"
        "\x84\x8a\xdf\xff\xa4\x69\x55\xcf\x75\x03\x30\x2b\xa5\x68\x36\x80\x12\x00\x31\xd7\x87\xd1\xa4\x95\x10\xf2\x42\xcd\xb1\xfc\x5a\xbf"
        "\x02\x50\xa9\xd4\x41\xa3\x0c\x82\xb7\x40\xc8\x0b\x23\xe4\x9b\xe5\x8c\xd1\xb2\xe2\xf3\x53\x85\x7a\x9f\x01\x64\x28\x8b\x15\x8c\x99"
        "\xab\x03\x90\x3c\xa2\xe1\x85\xe0\x5b\x98\x2c\xb3\x6b\x4f\x14\xfe\xe9\x35\x80\xd9\x0f\xa9\x27\x50\x0b\x7b\x08\xa0\x13\x6e\x50\x94"
        "\x3c\x4f\x18\xcb\xc3\x35\x9a\xc2\xd6\x61\x03\x78\x24\x55\x1d\xc1\x52\xe6\x6b\x00\x13\x6f\x6c\xa4\x27\xad\x30\x9b\x53\xdd\xcd\x84"
        "\xc0\x5d\xa4\x61\x29\xf3\xc5\x8d\x37\x1e\x00\xe8\x04\xca\x32\xb5\x2a\x95\x3a\x68\xc8\x00\xf4\x54\xb7\x65\xc4\x39\xef\xd1\x1d\x70"
        "\xb7\xd8\xc8\xbc\x37\x24\x0a\xf5\x87\xca\x03\x2e\x3b\x13\xe0\x7a\x67\x1e\x9e\xc6\xa0\x94\xcb\xac\x3b\xbe\xa1\xde\xed\x0c\x2c\x4e"
        "\xd9\x24\x02\xc8\x16\x57\x0f\x27\xdf\x17\x83\xca\xfa\x35\xa8\x38\x90\x8b\xb8\xc4\x31\x7e\x37\x3c\x2e\x71\x0c\x2a\x0e\xe4\xa2\xb2"
        "\x7e\x0d\x92\xef\x8b\x71\x03\x4e\x50\xea\x48\x25\x3b\x00\x3a\xe8\x72\x5c\x45\x9c\xe0\x50\x11\xf2\x0a\x1f\x45\x70\x88\x08\x61\x72"
        "\x09\xd6\xaa\xe7\x21\x48\x14\x30\xa8\x51\x13\xe3\x15\x98\x18\x3f\xf8\x62\x1d\x24\x0a\xc0\x5a\xf5\x3c\x84\xc9\x25\x08\x0e\xe9\x1f"
        "\x2b\x54\xe4\xaa\x6b\xec\x28\x03\x93\xed\x12\x40\x66\x66\x69\x20\x05\x72\x5d\x3d\x95\xbd\x3a\x03\x52\x99\x98\x2f\x2b\xc6\x86\x61"
        "\xe9\x8a\xe9\x1e\x8d\x9a\xbf\xe4\x41\x6c\x2e\x5b\x86\xcd\x65\xcb\x30\x7f\xc9\x83\x1e\xfb\x2e\x5d\x31\x1d\x8a\xb1\x61\x7c\x59\x2a"
        "\x13\x23\x7b\x75\x86\x3b\x87\x58\xdb\xc7\x14\x07\x00\xe4\xca\xd5\xc5\x04\x70\xe2\xc6\x94\xb4\xdb\x91\x36\x23\xc9\x79\x8d\x58\x70"
        "\x2f\x26\x25\x8f\x77\x39\xc6\x1d\x77\x47\x63\xe9\x73\x56\x80\x4b\x9f\x9b\xee\xb6\xef\xa4\xe4\xf1\x98\xbd\xe0\x5e\xa7\xfa\xb4\x19"
        "\x49\x98\x92\x76\xbb\xab\x47\x6e\xe9\xa6\xfa\xf9\xce\x14\xea\xcb\x2a\x9d\xa8\x93\x93\x97\xc9\x97\xcd\x26\x0b\x28\xd7\xe7\x61\x44"
        "\x40\x90\x5b\x30\xc7\x89\x4a\x51\xe3\xe5\x78\xb9\x68\x01\x18\xc6\xaa\x9a\x61\x04\x78\xb9\x68\x01\xc6\x8c\x93\x39\x51\x27\xb7\x60"
        "\x0e\x88\x80\xf4\x99\xc0\x51\x98\x4d\x16\xbe\x3d\x27\x2f\xd3\x35\x95\x08\x9e\xb4\x03\x90\x91\xa2\x96\x01\x50\x0d\x46\x9d\xbd\x65"
        "\x8d\xd8\x5f\x75\xd2\x8e\x4a\x4f\xdb\x50\x29\x3c\x32\x04\x6f\x6c\x7e\x1c\xa1\xd2\x51\x4e\x63\x4a\x65\x62\x14\x6d\x7a\x1c\xf2\xf0"
        "\x60\xbe\xee\x69\x07\xea\xec\xaf\x3a\x89\xbd\x65\x8d\x83\x52\x89\x80\xa6\xcf\x53\xa9\xa5\x3c\x80\x00\xb0\x69\x00\x18\xdb\x4e\x32"
        "\xb9\x04\xca\x74\x2b\x75\x5a\x9a\x3b\x50\x5d\x71\x1c\xbb\x77\x34\xa0\xfd\xa2\xd6\x9a\x2b\xcd\x9d\x8c\x20\x51\x00\x64\x72\x09\x8a"
        "\x4b\xb2\x10\x71\x4b\x28\xdf\x76\xe6\xd4\x05\xfc\x70\xfa\x37\xbe\x1c\x39\x46\x8a\xe2\xd2\x2c\x84\xc9\x25\x08\x12\x05\x20\x63\xee"
        "\x64\xbe\xad\xfd\xa2\x16\xbb\x77\x34\xa0\xba\xe2\x38\x5a\x9a\x3b\xf8\x7a\x65\x7a\x12\x64\x72\x89\x23\x06\xc6\x64\x60\x94\x3c\x00"
        "\x4a\x69\xaa\x63\x0f\x59\x78\x30\x08\xb1\x49\x0f\x3f\x38\x02\x8b\x85\x43\xaf\xc1\x84\xca\x9d\x1a\xbe\x5e\x28\x64\x11\x15\x3d\x1a"
        "\x1b\x4b\xb2\xec\x28\xd2\xd2\xdc\x81\xa2\xf5\x55\x78\x63\x5d\x15\xce\x9f\xfb\xd3\x8e\x62\x1b\x4b\x9e\x40\x54\xf4\x68\x08\x85\xd6"
        "\x0d\x61\xe5\x4e\x0d\x7a\x0d\x26\x58\x2c\x1c\xca\x3f\x38\x62\xb7\x2e\xc8\x6c\x66\x8d\x67\x3c\xc1\x54\x5b\x1f\x48\x18\x2c\xd4\x19"
        "\x7a\x4c\xd6\xff\x06\x93\x5d\xdb\x2b\x6f\x2e\xc4\xf8\x98\xd1\x7c\xf9\xb7\xf3\x7f\x63\xc3\xea\x4a\xf4\xe8\x8d\xd0\xeb\x7a\xf1\xea"
        "\xaa\xbd\xf8\xfd\xc2\x3f\x7c\x7b\x74\x4c\x38\x0a\x8a\x17\xda\xeb\xb7\xd1\x69\x3b\x96\x87\x14\x23\xde\x3a\x03\xc4\xb7\x9c\x27\x3c"
        "\xd2\x4a\x9b\x3f\xda\xb4\x78\x35\x77\x2f\xae\x76\x59\x53\xf9\x2b\x5d\x7a\xe4\xe7\x54\xa0\xed\xc2\xbf\x7c\x9d\x2d\xd5\xbc\x5c\xb3"
        "\xe3\x6c\x67\x40\xee\x8f\xd5\xb4\xfd\x92\x16\xeb\x9f\xdf\x0d\xed\xe5\x6e\xa7\xb6\xae\x4e\x1d\x0a\x5e\xdc\x83\x8e\x3f\x3a\xe1\x27"
        "\x91\xd9\x02\x90\xf8\xaa\xad\xa7\xc7\x88\xa2\x75\x55\x2e\x8d\x1f\x10\xed\xbf\xd7\xf0\xda\x9a\x8f\xa1\xd7\xf5\xfa\x03\x40\x08\xbc"
        "\x38\x49\x70\x2b\x65\x5b\x0f\xdb\xf1\xdc\x9d\x5c\x6a\xbb\x8c\x5d\xdb\x1b\xfc\x96\x43\x0d\x00\xe8\xf6\x89\x3a\x17\xb5\x38\xb8\xff"
        "\xf4\x90\xfb\xd7\xef\x3b\x8d\xf6\x4b\x5a\x5f\x6d\xbf\x6a\x0b\xe0\xb2\x2f\x9a\x1a\x0f\x9f\x05\xc7\x0d\x3d\xcf\xb6\x58\x38\x68\x0e"
        "\xff\xec\x2b\x00\x2d\x0f\x80\x50\xb4\xf8\xa2\xe9\xa7\x33\x6d\xc3\x7f\xe6\xfb\x36\x1f\xed\xa7\xbf\xd8\xce\x80\x4f\xaf\xc3\x93\xe3"
        "\x7a\x72\x68\x1f\xc3\x68\x33\x0f\x80\x23\xf8\xda\x17\x55\xba\xee\xe1\x47\x95\xee\x6b\xbe\x45\x22\x4a\x89\x06\xe8\x3f\xdc\x15\x30"
        "\xec\x51\x6a\x31\x5b\x1c\xf3\x21\x6f\x25\x2a\x5a\x8e\x27\x96\xa5\x21\xf1\xce\x28\x50\x0a\xfc\xfc\xe3\x45\xec\xf9\xb0\x11\x97\xda"
        "\x2e\xfb\x2b\xf8\x98\x4d\x26\xb6\x91\x9f\x81\x1a\xcd\xfa\x4e\x10\xf2\x95\x3f\x34\x3f\xf0\x50\x1c\x4a\x77\x3d\x03\x65\x7a\x22\x46"
        "\x47\x84\x20\x3c\x32\x04\xca\xf4\x24\x6c\x2d\x7f\x16\xa9\xd3\xe2\xfd\x05\xe0\xcb\x43\xa7\xd6\x5d\xb1\xdf\xd0\x80\xdb\xed\xab\xd6"
        "\xa4\xbb\xc6\xa1\xa0\x78\xa1\x5d\x92\x36\x20\x01\x01\x0c\xd6\xbe\x3e\x1f\x89\x77\x8e\xf3\xc7\x51\x4b\xb9\xd3\x86\x86\x0b\x95\x56"
        "\x51\xa0\xdd\x6b\x97\x12\x10\xac\xd9\x30\xd7\x6e\x23\x73\xec\x48\x33\x9a\x8e\x34\xf3\x65\x96\x15\xe0\xa5\xc2\xb9\xfc\x06\xc6\x4b"
        "\xe9\xd0\x07\x72\x9f\x3a\x01\xa8\xab\x5b\xd9\x0b\x82\xf7\xbc\xd5\xaa\x18\x1b\x86\x48\x85\x94\x2f\xd7\x7d\xf6\x2d\x8a\xf3\xab\xb1"
        "\x31\xbf\x1a\xf5\xfb\xac\x8b\x5c\xa4\x42\x6a\xb7\x89\x19\xf6\xbb\x07\x79\xdb\xf6\x2e\xc1\x2e\x95\x90\x50\xf1\xfb\x00\x69\xf5\x46"
        "\xb1\xed\x9b\x07\x80\xe3\x8d\xbf\xf0\xff\x9b\x8e\x9e\xf3\xd8\x77\xe8\x07\x5c\xe4\xd7\x9e\x40\xf3\x76\xb7\xc7\x2a\x9f\x34\xad\xea"
        "\x21\x23\x77\x84\xee\xc5\xdb\xa7\x2b\x1d\x6f\x72\x9c\xbc\xad\xe6\x58\x7e\xed\xac\x94\xa2\x1d\x00\x96\xdb\x9d\xf1\x24\x28\x10\x20"
        "\xec\x8b\xb2\x31\xb1\x11\x4e\xce\xeb\xe8\xb8\xb1\x71\x91\xe0\x38\x8e\xff\x6f\x2b\x09\x93\xa2\x60\x34\x9a\xed\xea\x62\x62\x23\xf8"
        "\x2c\xf5\x56\x07\xfd\xfd\xb2\xad\xb6\xe9\x95\x83\x2e\x16\x04\xea\xf4\x9b\x36\xed\xb5\xa0\xbc\xec\x5d\x67\xe9\x4d\x22\x79\x2b\x3e"
        "\xfa\x69\xe6\xcc\x92\x40\x57\xb6\xba\x04\x40\x29\xc5\xe9\x13\xad\xca\x9b\x05\xc0\x49\x4d\xcb\x34\x77\x76\x7a\xba\xe0\x60\x8d\x46"
        "\xf3\x09\xa1\x90\x9d\x7c\x23\x79\x6f\x34\x9a\xbf\x13\x0a\xd9\xfb\x01\x98\x87\x74\x3a\xed\x08\xe2\x44\xe3\x39\x65\x55\xe5\x37\xdb"
        "\x8c\xbd\xe6\xf8\x91\x34\x3c\x30\x90\x3d\xfb\x58\xd6\xd4\x9c\x7b\x52\x63\x35\xee\x8c\x1f\x0a\x00\xfe\xdc\x94\x74\x76\xbd\x3d\x92"
        "\x97\x7c\x62\x88\x97\x0f\xe5\xca\x75\x58\xd7\xac\x99\x53\x5e\x9f\x49\x88\xa0\x14\x40\xec\xf5\xb0\x9a\x80\xfc\x4a\x41\x57\xba\x8c"
        "\x36\xfe\x00\x00\x0c\x5c\xb9\x32\xd9\x94\xe0\x25\x57\x87\xc1\xde\xc5\x77\xb4\x03\xe4\x9d\x9e\x40\xf3\xf6\xe1\xde\xd8\x7b\xfd\xa9"
        "\x41\x66\x66\x69\xa0\xe0\x4a\xd7\x22\x8e\x0a\xb2\x08\x68\xba\x17\xa9\xb8\x05\xc0\x21\x4a\x49\x05\xc2\x42\xaa\xeb\xea\x56\x7a\xb5"
        "\x41\x20\xfe\xf8\x5a\x65\x9e\x4a\x2d\x35\x19\x18\x65\xff\x71\x5f\x02\x40\x6f\xa3\x20\xe1\x04\x08\xee\x7f\xc3\xd7\x08\xe8\x3f\x00"
        "\x5a\x00\xd2\x4c\x29\xd1\x98\x4c\x6c\xe3\x40\x4a\xec\x13\xed\xfe\xef\x9f\xdb\xfc\x07\x5c\x57\xf3\x72\xb5\x68\x36\x9e\x00\x00\x00"
        "\x00\x49\x45\x4e\x44\xae\x42\x60\x82";
    if (style == L"grand-mosque") return {badge1, sizeof(badge1) - 1};
    alignas(DWORD) static const char badge2[] =
        "\x89\x50\x4e\x47\x0d\x0a\x1a\x0a\x00\x00\x00\x0d\x49\x48\x44\x52\x00\x00\x00\x30\x00\x00\x00\x30\x08\x06\x00\x00\x00\x57\x02\xf9"
        "\x87\x00\x00\x08\x99\x49\x44\x41\x54\x78\xda\xd5\x9a\x6b\x54\x54\xd7\x15\x80\xbf\x73\xef\x00\x03\x0c\x4f\x79\x2c\x15\x11\x95\xa6"
        "\xa1\xd5\x54\xfa\x54\x42\x34\xa8\x31\x46\x6d\xac\xa6\xd1\x26\x51\xb3\xd2\xae\x65\xd4\xaa\x8d\xb1\xad\x9a\xc6\x65\xec\xd2\x84\xda"
        "\x15\xad\x89\xaf\x98\xb6\xb6\x6a\x7e\x54\xad\x6d\x7d\x50\xf1\x19\x35\x48\x35\xbe\xb1\xf1\x81\x10\x14\x03\xa2\x30\x03\x32\xcc\xc0"
        "\x30\x73\x4f\x7f\xcc\xdc\x71\x60\x10\x19\xc0\x2e\xd9\xbf\xee\xec\xb3\xcf\x9e\xbd\xcf\xdd\x67\x3f\xaf\x90\x52\xd2\x95\xc1\xd0\x19"
        "\x4c\x46\x65\x2c\x89\x55\x50\x87\x28\x92\x4c\x20\x4d\x0a\xfa\x01\x09\x40\xb8\x87\xa4\x0e\x64\x85\x90\xa2\x58\x13\xf2\x0b\x10\x79"
        "\x8a\x6a\x38\xb2\xfb\xd8\x02\x4b\x47\xff\x5b\xb4\xf7\x0d\x64\x65\x2d\x31\x86\x39\x0c\x2f\x22\xe5\x54\x60\x18\xa0\x04\xc8\xc2\x05"
        "\x1c\x14\x42\x6e\xae\x0b\xd6\xb6\x1f\x3e\xbc\xb8\xfe\xff\xa2\xc0\xc4\x8c\x95\xa1\x36\x6c\x3f\x97\xc8\x37\x81\xee\x9d\x64\x09\xe5"
        "\x52\xf0\xbe\x49\x86\xaf\xdd\x7a\x7c\xae\xfd\xa1\x29\x30\x26\x63\xe9\x58\xe0\x03\xa0\xcf\xc3\xb1\x68\x51\x2c\x84\x98\xb3\x3b\xef"
        "\xad\x3d\x9d\xaa\x40\x56\xd6\x12\x63\x58\xbd\xf2\xbb\x60\x63\xd0\x9c\x94\xbe\x09\x58\x6b\xeb\x29\xff\xca\x4c\x67\xdd\x7f\x21\xa0"
        "\x7b\xcf\x58\x4c\x11\x46\x4a\x8a\x6f\xe3\x68\x70\x6e\x56\x1d\xae\xe9\x3b\x4f\x2d\xb6\x75\x58\x81\x51\x43\xde\xed\xae\x3a\xb5\x9c"
        "\xe1\xcf\x3d\x31\x70\xd6\xfc\xd1\x04\x07\xbb\xef\xfd\xf5\xe2\x3b\x2c\x5d\xb8\x8d\xb2\x52\x73\x87\x84\xef\xd1\x2b\x96\x45\xd9\x13"
        "\x49\xee\x13\x07\x80\xa3\xc1\xc9\xea\xe5\x39\x1c\xdc\x7b\xe1\x34\x8d\xae\xb1\x7b\x4e\x2e\xbe\xd5\xda\x7e\xf5\x9d\x77\xde\x69\x09"
        "\x1f\x04\x8c\xbf\x53\x51\x3d\x5d\x3a\xb5\x35\x31\xb1\xe1\xfd\x16\x2c\x7d\x01\x55\x55\xb0\xd6\xd6\xa3\x28\x82\xd8\x38\x13\xdf\xfa"
        "\x6e\x0a\x39\xff\x38\xdd\xa1\x93\x5f\xbe\xf6\x55\x92\xfb\xc4\xe1\x6c\x74\x61\xb3\x39\x08\x0d\x0b\x66\xf0\xd0\xaf\x53\x74\xa5\xbc"
        "\xc7\xb7\x07\xa7\xbe\xda\xbb\x6f\x5c\x52\xb8\xc9\x18\x0e\x5c\x03\xb4\xb6\xbc\x81\x28\x60\x27\x30\xa4\xf9\x42\xfe\xd1\x2b\x2c\x5b"
        "\xb8\x8d\x98\x6e\x11\x7c\xfc\xb7\x99\x18\x43\x83\x98\x3f\x73\x13\x17\xcf\xdd\x68\x97\x02\x03\xd2\x7b\x93\xbd\x66\x0a\x76\xbb\x83"
        "\x69\x93\xd6\x61\xa9\xaa\x65\x51\xf6\x44\x7e\xf0\xd4\x63\x2d\x91\x1f\x01\xc6\x01\x35\xbe\xc8\x96\x5c\xdf\x1c\x60\x88\xdd\xe6\x70"
        "\x1d\xce\x2d\xa0\xb4\xa4\xd2\xbb\x70\x32\xaf\x10\x29\xc1\x5c\x59\x4b\xe1\xe5\x32\x00\x7a\x26\x77\x6b\xf7\x1b\xe8\xd9\x2b\x16\x80"
        "\x6b\x97\xca\x31\x57\xd6\x22\x25\x9c\xc8\x2b\xf4\xae\xdf\xf8\xb2\x92\xc3\xb9\x05\xd8\xed\x0e\x17\x30\x14\x98\xdd\x96\x40\xf6\x13"
        "\x80\x0d\xab\xf6\xa9\xfb\x76\x9d\x23\x3a\x36\x9c\x4d\xff\xfa\x05\xaa\xaa\x50\x5b\x73\xcf\xc3\xe9\xcf\x91\x51\xa1\x04\x87\x18\x90"
        "\x9a\xa4\xb1\xd1\xd5\x26\xc1\x83\x83\x0d\x20\x20\x22\x2a\xd4\xcd\xeb\xee\x3d\xbe\x77\xab\xdd\xf7\xd6\xe5\xd2\x58\x38\x6b\x33\xd5"
        "\x96\x3a\x9e\x7d\x3e\x5d\x9d\xb3\x60\x0c\xc0\x24\x60\x69\xab\x0a\xb8\x5c\x5a\x1f\x55\x55\x28\x2e\xac\x00\xa0\xda\x5c\x87\xb9\xd2"
        "\x4a\x7c\x62\x64\x13\x3a\xdd\xf0\x7e\x3c\x39\x83\x29\xd3\x9e\x46\x4a\xb8\x54\x50\xca\xca\xa5\xbb\xa8\x28\xaf\x6e\x51\xf0\xc4\xee"
        "\xd1\xbc\xb9\xe8\x79\xd2\x06\x24\x01\x60\xb7\x39\x9a\xf0\xf2\x05\x73\x65\x2d\xd5\x96\x3a\x00\x8a\xae\xde\xd2\x65\xeb\xab\xaa\x4d"
        "\x8d\x46\x01\x54\xe0\x3b\xc0\xcb\xb7\x6f\xd7\x66\x28\x8a\x08\x05\xa8\xf7\x30\xf7\xfd\xa3\x96\xc0\x14\x61\x44\x55\x15\x0c\x06\x85"
        "\x01\xe9\xbd\x59\xbe\x6e\x2a\x41\x41\xaa\xbf\x57\x08\x52\x59\xbe\x6e\x2a\xfd\x07\x26\xa3\xaa\x0a\xaa\xaa\x60\x8a\x30\xde\x97\xaf"
        "\xdd\xd6\xe8\x7d\xd6\x65\x51\x14\x11\x66\x36\xd7\x0e\x06\x5e\xf6\xc8\xac\x1a\x80\x7f\x03\xcf\x00\x24\x24\x44\x04\x6c\xc7\x77\x2a"
        "\x6a\x78\x6b\xce\x27\xa8\xaa\x42\xf6\xea\x29\xc4\x25\x44\x92\x39\x2c\x8d\xc3\xb9\x17\x9b\xd0\x65\x0e\xfb\x06\x71\x09\x91\x58\xaa"
        "\xac\x2c\x9c\xbd\x05\x4d\xd3\x58\xb6\xea\x15\xe2\x13\xa3\x02\xf0\x5a\x82\xd8\xd8\x88\xe3\x3e\xa8\xfd\x8a\x47\x78\xbb\x94\x9c\x76"
        "\x38\x9c\x01\x87\xa6\xfc\xa3\x57\x29\x2b\x35\x53\x5a\x52\xc9\xc9\xe3\xee\x0b\x98\xd2\x2f\xc1\x8f\x4e\xc7\x9d\xcc\x2b\xa4\xb4\xa4"
        "\x92\xaf\x6e\x98\xf9\xcf\xd1\xab\x01\x1f\x98\xc3\xe1\x94\x52\x93\x67\x00\x3b\xf0\x8c\x6e\x50\x93\xc6\x66\x2e\x5b\x95\xbd\x68\x87"
        "\x08\x94\xa1\x6e\xa7\xfa\x7d\x01\x88\x8e\x09\xf7\xa3\x8b\x8e\x09\x03\xa0\xa6\xfa\x5e\x70\xb5\xf8\xec\x6d\x2b\x64\xbf\xfd\x77\x31"
        "\xe6\xc9\x77\x57\xe8\xce\x46\xf1\xfa\x58\x29\xa7\x5e\x3c\x1b\xb8\x3f\x97\xda\xbd\x97\xa6\x79\x9e\x85\xe2\x7f\x0e\x3a\x4e\xf3\xa1"
        "\xf7\xdd\xdb\x56\x28\x38\x7b\x03\x04\x53\x3c\x71\x01\x05\x90\xa3\x32\x96\x18\x80\xac\x3a\x6b\x3d\x8f\x72\x7d\x23\x25\xd8\xea\x1a"
        "\x10\xc8\x11\xe3\xb3\x96\x08\x40\x2a\xee\xbc\xc1\x30\xd4\xe3\x8d\xba\x0a\xa8\x8d\xf5\xea\x10\xaf\x09\x49\x29\x9f\xec\x6a\xa5\xa4"
        "\x14\x64\xfa\xde\x81\xb4\x56\x4b\x27\x97\x3b\xc2\x3a\x9d\xf7\x22\xad\xcb\xe9\x8f\x0b\x14\xf4\xbd\x2e\x1f\x1e\x5e\x9c\xeb\x41\x7c"
        "\xe5\xe3\xde\x48\x2c\x05\x5f\x6b\x8d\xf4\x2f\xeb\x0e\x31\x20\x3d\x85\xf3\xa7\x4b\xbc\xb8\xed\x5b\xf2\xa9\xb6\xd8\xfc\xfc\x7d\x20"
        "\x70\x38\xf7\x22\xf1\x89\x51\x1c\xd8\x73\xde\x8b\x3b\x7f\xba\x84\xed\x5b\xf2\x29\x38\x5b\xf2\xa0\xa8\xf0\x98\x6f\x2a\xd1\xed\x5e"
        "\x8e\x63\xc3\x14\x19\x4a\x5d\x5d\x83\x97\xf4\x54\x7e\x11\xa7\xf2\x8b\x9a\x6c\x2f\xba\x7a\xcb\x1b\xe2\xdb\x0b\x96\x2a\x2b\x1f\xad"
        "\xcc\x6d\xea\xe7\x1b\x9c\x6c\x5c\x7b\xb0\x09\xae\xae\xae\x01\x4d\x93\x58\xef\x36\xa9\x36\x63\x7d\x15\x30\xe9\xd8\x5f\xcd\xf8\x2b"
        "\x61\xe1\x21\x58\xaa\xac\x8f\x8c\xbd\x5b\xaa\xac\xcc\x9b\xb6\x11\x9b\xcf\xa1\x02\x91\x2d\x26\x73\x37\xaf\x57\x3d\x92\x97\xf6\xea"
        "\x17\x65\x2d\xe2\xf5\x4b\x6c\xa5\xeb\xc1\x5d\x5f\x05\xaa\xba\xa0\x02\x66\x5d\x01\xbb\x90\x14\x76\x3d\xf9\xe5\x55\xc0\xae\x00\x13"
        "\x80\x4b\x5d\x4f\x01\x71\x19\x98\xa0\x00\xb9\x9a\xe0\xb3\xce\x60\xa9\xb7\x5c\x5a\x2a\x2d\x75\x5c\x4b\xc5\x4e\xfb\xf2\x22\x71\x0c"
        "\xc8\x55\x00\x14\xd5\x70\xc4\xd3\xab\xec\x10\x44\x7a\x6a\xdc\x1a\x8b\x7f\x3f\x4a\xaf\x75\xf5\x3a\xb8\x83\xe0\x6c\x6c\x34\x1c\xf5"
        "\x5e\xe2\xdd\xc7\x16\x58\x10\xe2\x50\x87\x15\x88\x76\xe7\xfc\x77\x6b\xfc\x15\xd0\x9b\x00\x51\x51\x61\x9d\xa1\xc0\x81\xfd\xa7\xe6"
        "\xd7\x34\x69\xab\x08\xb4\x4d\x1d\xe5\xda\x27\xd5\x5d\x75\xdd\xbe\x55\xe3\xb7\xa6\xe3\x52\x52\x13\x3a\xc3\x80\x36\xfb\xf5\x85\xb4"
        "\xa8\xe8\x6d\x12\xca\xda\xcb\x32\x29\xb9\x1b\xf1\x89\x51\x68\x9a\xa4\xe0\xcc\x75\xbf\xf5\xf3\x67\x4a\x90\x9a\x24\xb1\x7b\x34\x3d"
        "\x92\x62\x3b\x22\x7d\xb9\x2d\x44\xdb\xe1\xa7\x40\x4e\xce\xec\x06\x04\x2b\xda\xcb\x35\x73\x98\x3b\xa1\xbd\x76\xa5\xbc\x49\x9f\xc7"
        "\xd7\x84\xf4\xdc\xe9\xa9\xe1\x69\xed\x3f\x7b\xc4\x72\xdf\x59\x42\x93\x26\x8b\x49\x86\xaf\x05\x51\x1c\x28\x53\x53\x84\x91\xf1\x2f"
        "\x0d\x72\x1b\xa7\x4f\x66\xd9\x1c\xf6\x7b\xd6\xc6\xbf\x34\x88\x70\x53\x48\xe0\x8e\x13\x71\xcd\x1e\xe2\x5c\xdf\x3c\x95\xf0\xe6\x43"
        "\x5b\x8f\xcf\xb5\x0b\x21\xe6\x04\xda\xa0\x9d\x31\x6f\x14\xa6\x08\x23\xb7\xca\x2c\xe4\xee\x3c\x7b\x5f\xda\xbd\x3b\xcf\x52\x51\x5e"
        "\x4d\x44\x64\x28\x33\xe6\x8d\x42\x88\x40\x4f\x5f\xce\x6e\x36\xc9\x31\x28\xc0\x56\xc0\x7b\x1c\x9e\xe1\xc2\x47\x6d\x61\xa8\x28\x82"
        "\x9f\xce\x1a\xc1\xd3\x23\xfb\x23\x35\xc9\x86\x3f\xec\xc3\xe9\xd4\x5a\xf1\x7d\x2e\x3e\x5e\xb5\x1f\xa9\x49\xb2\x9e\x1d\xc0\x6b\x33"
        "\x87\xb7\xd8\x00\xb8\x0f\xac\xd9\x73\xfc\xed\xbd\x3e\xbf\x43\x80\xed\x0a\x30\x1e\x38\x09\x0c\xd2\x57\x6c\x21\xae\x37\x10\xb4\xda"
        "\x37\x4f\xea\xdd\x8d\xf7\x56\x4f\x61\x82\xc7\x74\xfe\xb8\xfa\x00\x27\x3e\x7b\x70\x46\x92\x7f\xf4\x0a\x7f\xf6\xe4\xfb\x2f\xbc\x32"
        "\x98\xf7\x3e\x98\x4c\xd2\x83\x1b\xc4\x9f\xcb\xe8\xa8\x79\x3e\xbf\x33\x80\x53\xc0\x38\x21\xa5\xbc\x0b\xe8\x2d\xb9\x3c\xe0\x13\xe0"
        "\xf8\xeb\x53\x36\xdc\xbe\x59\x5c\xf1\x29\xd2\x5d\xf9\x08\x45\x90\x9c\x12\xc7\xe3\xfd\x93\xc8\x1c\x96\x46\xfa\xf7\xfa\x22\x04\x38"
        "\x1c\x4e\x36\xae\x39\xc8\xce\x6d\x9f\x07\x64\x0e\xe3\x26\x7d\x9f\xd7\x66\x0e\x27\x28\x48\x45\x4a\x38\x73\xa2\x88\xbc\x4f\x2f\x73"
        "\xb9\xe0\x26\x37\xae\x57\xfa\xb6\x5c\x8a\x92\x93\xe2\x86\xae\xdb\x3a\x3d\xde\x23\xf8\x64\x60\xb0\x1e\x1f\x85\x94\xb2\x17\xb0\x0a"
        "\xf8\x11\x20\x9a\xf5\x7c\xac\x16\xb3\xd5\x18\x62\x0c\x36\xb4\x74\xe9\x2e\x9c\x29\x61\xfd\x8a\x5c\xae\x17\xdf\x69\x67\xdc\x48\xe4"
        "\xf5\xb9\x23\x19\x90\xde\xdb\x6f\xad\xce\xda\x40\x43\xbd\xc3\x19\x13\x6b\xaa\x17\x8a\x30\x35\x5b\xd6\x80\x1d\xc0\x1b\xbe\x03\x8e"
        "\x54\xe0\x67\xb8\x47\xa6\xe9\xb8\xa7\x34\xcd\x8a\x7b\x8d\x2f\x0b\x2b\xf8\xef\x85\x52\xf6\xed\x3a\x47\x49\xd1\xed\x4e\xc9\x6b\xfa"
        "\xa4\x26\x32\xf2\x87\x03\xf9\xe6\x13\xbd\x48\x49\x4d\xa0\x79\x07\x5a\xaf\x36\x81\xb3\xc0\x21\xe0\x4f\x40\x11\xdc\x7f\x46\x66\x04"
        "\x92\x80\x18\x20\xca\x62\xa9\xb5\x2f\xfd\xf5\xf6\x69\xc5\xd7\x2a\xa6\x3a\x1a\x9c\x0f\x35\xc7\x0c\x0e\x31\xd0\xbb\x6f\xfc\x3f\x7f"
        "\x93\x3d\xf1\xfd\xf8\xf8\x08\x23\xee\x89\x8c\x05\xb8\x09\xf8\xcd\x92\x03\x1a\xb3\x8e\x1e\xfc\xdb\xe7\x84\x50\x3e\x04\xfa\x3d\x94"
        "\x04\x19\x71\x4d\x22\x67\x37\xf3\x36\xad\xef\x09\x74\xd0\xed\x1e\xb9\xaa\x33\xa4\xe0\x97\x02\x7a\x74\x4a\x6a\x0c\x65\x20\x7e\x6f"
        "\x0f\x71\xae\x0f\x74\x62\xdf\xee\x4f\x0d\x46\x8f\xfe\x30\x44\xa9\xa9\x7e\x51\x93\xca\x64\x81\x1c\xd1\x8e\xd6\xa4\x0b\xd8\x2f\xa5"
        "\xd8\x42\x4c\xe4\xf6\x9c\x9c\xd9\x0d\xed\x7a\x6b\x9d\xf1\xb5\xca\xf8\xac\x25\xd1\x8d\xf5\xea\x10\x4f\xbb\x2f\x0d\x64\xaa\x44\xc4"
        "\x0b\x8f\x7b\x96\x50\x2b\x90\x77\x80\x42\x10\x97\xa5\x14\xc7\x1a\x1b\x0d\x47\xf5\x94\xb8\x43\x66\xd7\xd5\x3f\xb7\xf9\x1f\xc0\x8b"
        "\x8c\x35\xc6\x3e\xf3\x1d\x00\x00\x00\x00\x49\x45\x4e\x44\xae\x42\x60\x82";
    if (style == L"dua") return {badge2, sizeof(badge2) - 1};
    alignas(DWORD) static const char badge3[] =
        "\x89\x50\x4e\x47\x0d\x0a\x1a\x0a\x00\x00\x00\x0d\x49\x48\x44\x52\x00\x00\x00\x30\x00\x00\x00\x30\x08\x06\x00\x00\x00\x57\x02\xf9"
        "\x87\x00\x00\x09\xf4\x49\x44\x41\x54\x78\xda\xd5\x5a\x69\x50\x54\x57\x16\xfe\xee\x7b\xdd\x34\xcd\xbe\x08\xa2\x32\xa2\xe0\x46\x04"
        "\x17\x4c\x10\x01\x51\x10\x91\x4d\x1c\x8d\xa2\x8e\x4b\x2c\x8d\xa8\x11\x05\x31\x99\x64\xd0\xe8\xc0\x38\x64\x1c\xb7\x28\x6a\x1c\x67"
        "\x1c\x4a\xd1\x22\xb1\xc8\x18\x45\x50\x54\xe2\x82\xe2\x02\x71\xd7\xb8\xb0\x29\x04\x05\x04\x65\x6b\x96\x5e\xee\xfc\x40\xba\xdf\xeb"
        "\x85\x6e\x51\xac\xca\xa9\xea\xaa\x77\xdf\xbd\xef\xbe\xef\xdc\xfb\x9d\x73\xcf\x39\xaf\x09\xa5\x14\xbf\x67\x11\xbc\x8b\x49\x82\xbd"
        "\x13\x6c\x18\xb0\x7e\x0c\x85\x2f\x00\x57\x4a\xe0\x02\xc0\x1e\x80\xe9\xeb\x21\x4d\x00\xad\x24\x94\x14\x2b\x08\xbd\x0f\x90\x4b\x0c"
        "\x2b\x38\x7f\x3c\xf7\xab\x97\x6f\xfb\x6e\xd2\xd5\x1d\xf0\xf7\x4f\x30\x36\x69\x13\xcc\x00\xa5\xf3\x01\x04\x00\x60\xde\x70\x0a\x39"
        "\x80\x1c\x42\x68\x6a\x93\x91\x22\xfd\xec\xd9\xf5\x2d\xef\x45\x81\x48\xef\x6d\x62\x09\x24\xcb\x29\x68\x1c\x80\x5e\xef\x88\x09\xcf"
        "\x28\xc1\x16\x33\x6a\xba\xfb\x70\xde\xaa\xe6\x6e\x53\x20\xcc\x7b\x43\x38\x80\x1d\x00\xfa\x77\x0f\xa3\x49\x31\x21\x64\xe5\xf1\x4b"
        "\xf1\x99\xef\x54\x01\x7f\xff\x04\x63\x93\x16\x66\x23\x08\x59\xf9\x9e\x6c\x33\x95\x6d\x93\x2f\x3d\x56\xb0\x5e\xf2\xd6\x0a\x04\xfb"
        "\x25\xf5\x62\x65\x8a\x2c\x00\x23\xba\x0b\xad\xb1\x58\x88\x1e\x76\x16\x28\x7f\x5a\xc3\x41\x86\x5f\x20\x95\x87\x67\x5e\x5b\xff\xbc"
        "\xcb\x0a\x84\x8f\x4d\x70\xa6\x72\xc1\x69\x80\x3a\x77\x17\x78\x1b\x5b\x33\x6c\x4f\x59\x04\x9b\x1e\xe6\xf8\xf9\xe4\x1d\x6c\x49\x3c"
        "\xca\xed\x2e\x22\xac\x3c\xe8\x78\xee\xfa\xe2\x37\x56\x60\x92\x4f\x82\xbd\x80\xb2\x17\x01\x0c\x34\x04\x88\xb9\x85\x18\xfd\x06\xd8"
        "\xa3\x57\x6f\x6b\x98\x99\x1b\x43\x26\x93\xe3\xdc\xe9\x7b\xa8\x7f\xd5\x39\x0b\x66\x2d\xf0\xc5\xbc\xa8\xf1\x00\x00\x4a\x81\x45\x33"
        "\x76\xa2\xb2\xe2\x15\xcf\x2e\x20\x93\xf9\xe8\xda\x09\xad\x0a\x44\x7a\x6f\x13\x37\xa1\x29\x4f\x1f\x6d\x4c\xcd\x44\x08\x0c\x1b\x0e"
        "\xff\x49\xee\x18\x30\xc8\x01\x84\x21\xbc\xfe\x87\xf7\x7e\x43\xdc\xe2\x94\x4e\x15\xd8\x79\x20\x0a\xfd\x07\xd8\x2b\xdb\xff\xdd\x95"
        "\x83\x1f\x0f\x5d\xe6\x8d\xa1\xc0\xf5\x66\x91\xdc\x47\x9b\xab\xd5\x7a\x90\x49\x68\xd3\x76\x10\xdd\xe0\x19\x86\x60\xf2\xf4\x8f\x30"
        "\xe7\x53\x3f\x98\x9a\x19\xeb\x04\xe7\xe8\xd4\xa3\x53\xf0\x8e\x7d\x6d\x79\xe0\x01\xc0\x37\xc0\x55\x43\x01\x02\x78\x98\xb6\xb1\x5b"
        "\x01\x7c\xa6\x81\x45\x9b\xab\xa4\x04\x8b\x75\x52\xc5\x52\x8c\xc4\xad\xb3\x11\x15\x1b\xd4\x29\x78\x85\x82\x22\x65\x77\x0e\xef\x9e"
        "\xc8\x58\x08\x33\x73\x63\xe5\x6f\xfc\x24\x37\x8d\xe7\x06\x0e\xe9\x8d\x7e\x2e\xf6\xbc\x71\x2c\xcb\x80\x52\x2c\x0b\x1d\x93\x18\xd2"
        "\x29\x85\xda\xa9\x23\xb9\xab\xcb\x68\xcd\x2d\xc4\xf8\x66\xe7\x5c\xf4\x1f\xd0\x53\x03\x2c\xc3\xa1\x4f\x5b\xab\x0c\x49\x6b\xd2\x91"
        "\x9f\x57\xa8\xdc\xb1\xb5\xff\x88\xc4\x68\xdf\x81\x5d\x32\xf4\xb6\x56\x19\xbe\xdb\x7a\x12\xa7\x32\x6e\x16\x49\x44\x72\x37\x2e\x95"
        "\x78\x3b\xd0\x84\xa6\x68\x5d\xe0\x19\x86\x60\x4d\xd2\x74\x1e\xf8\x86\xba\x66\xec\xde\x7c\x12\x2f\x6b\x1a\x79\xca\x70\xc1\x03\xc0"
        "\x10\x37\xc7\x2e\x83\x07\x00\x23\x91\x00\xb3\x3e\xf1\x05\x00\x17\x93\x16\x76\x99\x56\x0a\x85\x86\x26\x8b\x28\x10\xab\x6b\x92\x05"
        "\xcb\x02\xe0\xee\xe1\xa4\x6c\x57\x94\xd5\x22\x66\xe1\x3e\x88\x4d\x84\xb0\xb5\x33\x57\xde\x4f\x4b\xc9\xe5\x81\x07\x80\xb2\x27\x2f"
        "\xd0\x50\xaf\x3b\x42\x68\x96\xb4\x21\xfd\xe0\xe5\x4e\x95\xf8\xf5\x6e\x79\x87\x41\xfc\x39\xd2\x7b\x9b\x58\xc3\x88\x49\x5d\x7d\x24"
        "\x80\xde\x5a\x43\x88\x69\x1f\xe2\xe3\x39\x63\x94\xed\xba\x57\x12\xc4\xaf\x3c\x84\x17\xd5\xf5\x88\x98\xe1\xa9\x52\xaa\xbc\x16\x87"
        "\x0f\x5c\xd2\x78\xbe\xa1\xae\x19\x09\x5f\xfc\x80\xc4\xad\xb3\x61\x62\x2a\xe2\xcd\x93\xba\xf7\x1c\x6e\x15\x94\xa2\xa2\xbc\x16\x37"
        "\x0b\x4a\xe0\x31\xda\x19\xd3\x66\x7b\xf1\x9e\xbf\x77\xab\x0c\x3b\x37\x66\x75\x34\x1d\x1a\xa9\x64\x1a\x80\x43\x7c\x0a\xb5\x47\x95"
        "\x1a\xd2\xcf\xc5\x1e\x8b\x63\x26\xaa\x42\x48\xb9\x02\x9b\xff\xfa\x13\xaa\x2b\xeb\xe0\x36\xbc\x2f\x6f\xf5\x7f\x3c\x74\x05\x32\xa9"
        "\x5c\xfb\x0a\xde\x29\xc7\xba\xb8\x34\x48\x9a\x5a\x95\xf7\x2c\xad\x4c\x60\x24\x12\xa0\xa2\xbc\x16\x00\x70\xe3\x5a\x31\xdc\x47\x3a"
        "\x69\x80\x5f\xbf\x3a\x0d\xcd\xcd\x6d\x5c\xb7\x34\x8f\x47\xa1\x60\xef\x04\x1b\x00\xfe\x1a\x16\x4e\x80\x98\xbf\x84\x43\x28\x64\x95"
        "\xf7\x76\x6d\x3a\x81\xeb\xd7\xda\x0f\xc6\x81\xae\xbd\x78\x8a\xe5\xe6\xdc\xef\x9c\x06\x77\xca\xf1\xcf\x75\x47\x34\x16\x28\xee\xeb"
        "\x08\x7c\x77\x68\x29\x22\x66\x7c\x04\x1b\x5b\x33\x65\x5f\x75\x65\x5d\x3b\x78\x49\x9b\x9a\x5b\xa5\x81\x53\xfd\x13\xac\x94\x14\x12"
        "\x42\x30\x4e\x01\xca\xaa\xbf\xd0\xcb\x6f\x30\x06\x7d\xa0\x62\xd5\xd9\xec\xbb\xc8\x3e\x76\x43\xf5\x72\x67\x7b\x9e\x4d\x34\x35\xea"
        "\x0f\xe9\xb9\x3b\x06\x00\x13\xc3\x46\x80\xbc\x76\x60\x4b\x56\x4d\x02\xf7\x5c\xb5\xb2\x31\x03\xc3\x68\x4d\x33\x58\x69\x0b\xeb\x07"
        "\xe0\x18\xd3\xce\x1e\xea\xa3\x6d\xd4\xd4\x59\xa3\x79\x86\xf6\xef\xed\xa7\x78\xfd\x7d\x9c\x6c\x95\xd7\x4f\x4b\x5f\x18\xe4\x51\x7c"
        "\x02\x5c\x35\x76\x59\x57\x5b\x28\x64\xe1\x35\x76\x90\xd6\x79\x28\x81\x2f\xd7\x06\x5c\xd5\x07\xf4\xec\x6d\x85\x0f\x86\xf5\x55\xb6"
        "\xb3\x8e\xfc\x82\x3a\xb5\xb8\x86\x2a\x54\xcb\x25\x6d\x93\xe9\x05\x6f\x61\x65\x82\xe1\xa3\xfa\xe9\x3c\xf8\xb4\x89\x6f\x80\xab\x8e"
        "\xd9\xe8\x10\xa5\x02\x94\x68\x06\x6c\x1e\x9e\xce\xbc\xd5\x38\x93\x75\x4b\x63\x8a\x16\x8e\x61\x89\xc5\x46\x7a\x15\xf0\x1a\x3b\x08"
        "\x2c\xcb\x68\x1c\x52\xfb\x92\xcf\x60\xc1\xd4\x1d\xb8\x92\xfb\x48\xe3\x99\x91\x9e\xce\x3c\xcf\xc5\xd9\xab\x41\x5c\x37\x6a\xab\xde"
        "\xed\xea\xee\xc8\x31\xa6\x7a\x3c\x2d\xd1\xa4\x48\x43\x7d\x8b\xc1\x71\x0f\x00\xd8\xf7\xb4\xe4\xb5\x1f\xdc\x2d\xc7\xb6\x0d\x19\xca"
        "\x3c\xe0\x6f\x5f\x1e\x86\xff\x24\x77\x2c\x59\x15\x04\x73\x0b\xb1\x92\x46\x56\x36\xa6\x3c\xef\xd5\x11\x89\x73\x29\x64\xa6\xde\xdb"
        "\xab\x8f\xb5\xf2\xba\xf0\xe1\x33\xad\x80\xee\xdf\x2e\x53\xd9\x43\x5f\x1b\xd8\xa9\x01\x54\x97\xec\x8c\x9b\x28\x29\xac\x42\x43\x7d"
        "\x33\xf6\x25\x9f\xc1\x17\x4b\xf7\xf3\x93\x18\x00\x67\xb3\xef\xe0\xb3\x39\xff\xc2\xa5\x73\x0f\xd0\xda\x22\xc5\x89\x9f\xae\xa3\xa2"
        "\xac\x56\x2b\x23\x3b\x2d\xab\x58\x73\xdc\x59\xed\x8b\x06\xad\x63\x6e\xe4\xf3\xf3\x0c\xff\x49\x6e\x5a\x0f\x32\xae\x5b\x8c\x9e\xbf"
        "\x57\xef\x4e\xd5\xd6\x34\x22\x29\x3e\xdd\x20\xa7\xd0\xb1\x03\x8d\xda\xce\x00\x95\x8f\xd7\x6e\x60\xe5\x4f\x6a\x50\xc6\xf1\x3e\xd3"
        "\xfe\xe4\xa5\x83\xaf\xdd\x22\xf5\x5c\x05\x6a\xd4\x7b\x5b\x5b\x64\xbc\xc4\x45\x97\xa4\xa5\xe4\xf2\xa2\xd5\x45\x2b\x02\xdf\x97\x02"
        "\xb5\x4a\x05\x08\xc5\x63\xf5\xde\xe7\x9c\xb4\xce\xb1\xaf\xad\xce\x59\x2e\xe4\xdc\xc7\x93\x92\x6a\x55\x11\x20\x62\x24\xc2\x3f\xfe"
        "\xf0\x8d\xd1\x88\x4d\x8c\x30\x25\xd2\x13\xd3\x66\x7b\x41\x64\x2c\x34\xe0\x09\xfa\x88\xbb\x03\xbf\xaa\x77\x97\x16\x55\x29\xaf\x5d"
        "\x06\xf7\x82\xd8\x44\xbb\x9b\xa4\x0a\x8a\x6f\xff\x9e\x81\x36\xce\x39\xb0\x6c\x75\x30\xe2\xd6\x46\xc0\xca\xda\xd4\x30\xe0\x33\x3d"
        "\xb1\x2f\x3d\x1a\x51\xb1\x41\x58\xb4\x22\x10\x0b\x97\x4f\x30\xa4\x22\xf4\x40\xa9\x80\x82\xe0\xa2\x7a\xf7\xad\x82\x12\x55\xde\x29"
        "\x60\xe0\xeb\xef\xaa\x73\xaa\x47\xf7\x2b\xb8\xd1\x22\x00\x60\x42\xe8\x30\xa4\x1c\x59\x81\x98\xf8\x70\x8c\xf1\x1b\x0c\x5b\x3b\x73"
        "\xb0\x2c\x03\x23\x91\x00\x0e\xbd\xad\x31\x3e\xc8\x0d\xab\xd6\x4c\x46\x6a\x46\x2c\xa2\x62\x82\x60\x69\x65\xa2\x0a\x37\x7a\x98\xeb"
        "\x5f\x7f\x4a\x72\x95\x5e\x88\x61\x05\xe7\xa9\x5c\x26\x07\xc0\xaa\xa2\xc0\xa7\xa8\xad\x69\x54\x06\x57\x53\x67\x7b\x21\xe7\xc4\x6d"
        "\x9d\x27\x66\xce\x89\xdb\xb0\xb6\x35\xc3\xbc\xa8\xf1\x10\x08\xda\x37\xd6\xc8\x48\x80\xa0\xf0\x11\x08\x0a\x7f\xb3\x92\x52\x76\xc6"
        "\x0d\x7d\x43\x64\x52\xa9\xe0\x82\x72\x07\x8e\xe7\x7e\xf5\x12\x84\xfc\xcc\x1b\x21\x53\x20\xfb\xa8\x6a\x22\x27\x67\x3b\xbd\xdc\x4e"
        "\x3f\x98\x87\xd8\x85\xff\xc1\x83\x7b\xbf\x75\xd9\x32\x8b\x1e\x3e\x47\xc1\xe5\x42\x7d\xc3\xce\x9c\x2e\xf8\xb2\x8e\x97\x0f\x10\x28"
        "\x0e\xa8\x8f\x3a\xf2\xfd\x15\x5e\xfc\xb3\x30\x3a\x10\x83\x87\xf6\xe9\x74\xe6\x92\xc2\x2a\xac\x5e\x9c\x82\xaf\xa2\x53\x91\x77\xee"
        "\x81\x46\x28\xcc\xab\x7e\x68\x9e\xae\xf8\x7e\xff\x45\xe8\xaf\x76\xd2\x54\x8d\xa4\x3e\x34\x34\x59\x84\x57\x75\xc5\x44\x2d\x2b\x9b"
        "\x10\x32\x0c\x71\x5f\x47\x28\xdb\x8d\x0d\x2d\x58\x17\x97\x86\x87\x06\xae\x32\xcb\x32\x70\x19\xec\x00\x87\xde\xd6\xb0\xb4\x36\x81"
        "\x5c\xa6\xc0\xcb\xda\x46\x3c\x2b\x7f\x89\x71\x13\x87\x22\x72\xbe\x2a\x10\xbe\x7e\xb5\x08\xeb\xe2\xd2\xf4\x29\xf0\x4c\x22\x92\x3b"
        "\x77\x24\xf6\xbc\xaa\x44\xa8\xcf\x86\xd5\x84\x62\xb3\xfa\x13\x31\xf1\xe1\x3c\x1e\x4b\xa5\x72\xa4\xec\xca\x41\x46\x7a\xbe\x4e\x9b"
        "\xd0\x27\xf3\x97\xf8\x63\xe6\x27\x3e\xbc\xf4\x32\x7a\xde\x5e\xd4\xd6\x34\x76\xbe\xf6\x20\xab\xb2\xf2\xd6\x7c\xab\xb5\x2a\x61\x46"
        "\x4d\x77\x03\x44\xa3\x0e\xb9\x6b\xd3\x09\x5c\xe5\x44\x8a\x42\x21\x8b\xa8\xd8\x20\x24\xef\x5f\x0c\xbf\xc0\xa1\x10\x08\x59\x83\x81"
        "\x9b\x9a\x19\x63\xf5\xba\x29\x3c\xf0\x54\x41\xb1\x3d\x29\x43\x2f\x78\x02\x52\xd8\x2c\x92\xed\xe9\xb4\xb4\x18\xee\x93\x14\x46\xa9"
        "\xe2\xb8\x46\x09\x4f\xc8\x62\xf9\xe7\x21\x08\x9a\xac\xe9\x51\xea\x5e\x49\x70\xf9\xc2\x43\x5c\xcd\x7d\x84\x9b\xf9\x25\xbc\x33\xa1"
        "\x43\xec\x7a\x5a\x22\x20\xd8\x0d\x7f\x9c\x39\x1a\x16\x1c\x97\x29\x97\x2b\xb0\x6d\xc3\x31\x9c\xcd\xbe\x6b\x88\xfe\x21\x99\x79\x6b"
        "\x4f\xea\xad\x8d\x86\x79\x6f\xd8\x03\x60\x89\xb6\x19\x02\x82\xdd\xf1\xe9\xca\x89\x3c\xbf\xad\x1e\xdf\x97\x95\xbe\xc0\x8b\xea\x06"
        "\x48\xdb\x64\x10\x19\x0b\xe1\xe8\x64\xcb\x8b\x6e\xb9\x54\xdc\xb8\xee\x7f\xb8\x7c\xfe\xa1\x21\xe0\x77\x65\xe6\xad\x8d\x36\xa8\xb8"
        "\xdb\xfe\xfd\x8b\xbd\x08\x8a\x51\xba\x8a\xba\xd3\xe7\x7a\x23\x64\x8a\x07\xcc\x2d\xc5\x5d\xb2\x81\xd2\xa2\x2a\x6c\x49\x3c\x8a\xe2"
        "\xc7\x95\x86\x0c\xcf\xa7\x56\x96\x63\xb3\xb2\x56\xb4\x1a\x5c\x5e\x0f\xf5\xfb\xc6\x8e\xc8\x65\x17\x41\xc9\x20\x9d\x15\x33\x23\x01"
        "\xbc\xc7\x0f\xc1\x98\x71\x83\x31\xca\xcb\xc5\xa0\xac\xac\xb4\xa8\x0a\x47\x7f\xb8\x86\x33\x59\xb7\x0c\x75\x00\x45\x02\x05\xe3\x73"
        "\xf4\x4a\x7c\x65\x17\x3f\x70\xb0\xa7\x00\xb8\xe8\x2d\xff\x19\x09\x30\x6c\x94\x13\x5c\xdd\xff\x00\xc7\xbe\xb6\xb0\xb4\x32\x81\xc8"
        "\x58\x88\xa6\xc6\x16\x54\x57\xd5\xe3\x49\x71\x35\x6e\xe6\x97\xf0\x62\x2c\x43\xc0\xb3\x72\x4c\x3c\x76\x75\x6d\x49\x97\xbe\xd0\x00"
        "\x40\x98\x67\x82\x03\x15\xb0\x99\x04\xf0\xc0\xfb\x95\x7c\x81\x82\x99\xac\x6b\xe5\x75\x96\xd7\xd5\x25\xf3\xda\xfa\xe7\xb0\xb2\xf4"
        "\x06\xa5\x3b\xde\x23\xf8\x54\x53\x98\x8e\xd3\x07\xde\xa0\x1d\xe0\xd9\xc5\x98\xc4\x10\x42\x98\x64\x43\x28\xd5\x15\x21\x20\x85\x14"
        "\x74\x85\xba\xab\x7c\x67\x0a\x28\x3d\x54\x0b\xbb\x8c\x12\x7c\x4e\x74\x14\x83\xdf\x54\x28\x50\x01\x90\x4d\xcd\x22\xd9\x9e\x37\xfd"
        "\x62\xdf\xe5\xbf\x1a\x84\x86\x26\x8b\x98\xba\x57\x33\x14\x94\x99\x4b\x40\x03\xb9\xa1\xb8\x81\x22\x07\x70\x9a\x52\x72\x10\xd6\x16"
        "\xe9\xda\x5c\x64\xb7\x2a\xc0\x2b\x41\xfa\x27\x58\x49\x5b\x58\xbf\xd7\xe5\x3e\x57\x80\x0e\xa0\x20\x76\x04\x30\x7f\xbd\xc2\x0d\x04"
        "\xb4\x1a\xc0\x63\x80\x3c\xa0\x94\xe4\x4a\xa5\x82\x0b\x1d\x21\xf1\x5b\xd1\xee\xf7\xfe\x77\x9b\xff\x03\x1e\xe2\xf5\xf0\x2e\x1b\x83"
        "\xf0\x00\x00\x00\x00\x49\x45\x4e\x44\xae\x42\x60\x82";
    if (style == L"crescent-star") return {badge3, sizeof(badge3) - 1};
    alignas(DWORD) static const char badge4[] =
        "\x89\x50\x4e\x47\x0d\x0a\x1a\x0a\x00\x00\x00\x0d\x49\x48\x44\x52\x00\x00\x00\x30\x00\x00\x00\x30\x08\x06\x00\x00\x00\x57\x02\xf9"
        "\x87\x00\x00\x07\xa0\x49\x44\x41\x54\x78\xda\xd5\x9a\x7b\x50\x94\xd7\x19\xc6\x7f\x67\xbf\x95\xe5\x0e\x62\xa3\x88\x31\xa9\xa2\xa2"
        "\x26\x4d\x34\x37\x15\x90\x74\x53\x6f\x01\x86\xd4\x74\x34\x63\xc6\x34\x4e\x3b\x9d\xc6\x89\x97\xd4\xd6\x48\x32\x18\x03\x12\x8d\xed"
        "\x34\x78\x49\x1c\x27\x49\x93\x5a\x6d\xa3\x21\xb1\xb5\x61\x89\x16\x8d\x51\x10\x51\xc4\x09\xd3\xc1\x00\x82\x3a\xc9\x28\x68\x9c\x08"
        "\x0a\xcb\xde\x4f\xff\xc0\x5d\xf8\x80\xbd\x7c\xbb\x9a\xea\xf9\xeb\xe3\xe3\x9c\xf7\xbc\xcf\x9e\xe7\xbc\xe7\x79\xdf\xf3\x09\x29\x25"
        "\x77\x72\xd3\xdf\x0c\x23\x73\x52\xf3\x13\x74\x28\x19\x3a\x49\x3a\x30\x41\x0a\x92\x81\xa1\x40\xd4\x8d\x2e\x9d\x20\x2f\x09\x29\xce"
        "\xba\x84\x3c\x0d\xe2\xa8\x4e\xd1\x1f\x2e\x29\xcf\xbd\x1a\xea\xdc\x22\xd8\x15\x30\x1a\xf3\xc3\x23\x6d\xfa\x79\x48\xf9\x4b\xe0\x09"
        "\x40\xa7\xd1\x84\x13\x38\x28\x84\xdc\xd1\x19\xe6\xfa\xe4\xd0\xa1\x35\x96\x1f\x04\xc0\xfc\xd4\xa2\x08\x33\xe6\x17\x25\x72\x05\x30"
        "\xfc\x26\x31\xa1\x45\x0a\xfe\x1c\x2d\xa3\xb6\x7e\x5c\xf9\xbb\xae\x5b\x06\x20\x2b\xb5\x30\x1b\xd8\x0c\x8c\xba\x35\x8c\x16\x67\x85"
        "\x10\xcb\x4a\x8e\xbe\x6a\xba\xa9\x00\x8c\xc6\xfc\xf0\x48\x8b\x6e\x03\x42\x2c\x0b\xd4\x70\x72\x4a\x22\xcb\x73\xb3\x01\xd8\xf4\x66"
        "\x09\xcd\x0d\xad\x5a\x90\xec\x50\x6c\xce\x17\xfe\x7d\x72\x8d\x39\x64\x00\x73\x32\xd6\x0d\x57\x1c\xae\x52\x60\x92\x16\xe7\xd7\x6d"
        "\x5e\x48\x74\x4c\x38\x00\x1d\xd7\x2d\xbc\xba\x6c\xa7\x36\x10\x82\x1a\xec\xce\x6c\xd3\x89\x35\xad\x41\x03\xc8\x9e\x9e\x3f\x5a\x3a"
        "\xf5\x65\x20\x47\x07\x3a\xef\xe8\xb1\xc3\x58\xb7\x79\x21\x31\x71\x11\xaa\xf7\x9d\x1d\x16\xf2\x96\xff\x83\xc6\xaf\x2f\x6a\x59\x89"
        "\x66\xa1\x38\x67\x95\x94\xaf\x39\xab\x19\xc0\xec\xb4\xfc\xa1\x7a\xa9\x54\x00\x63\x43\x75\x3e\x34\x10\xe2\x2c\x0e\x47\x9a\xb7\x95"
        "\xd0\x79\x8b\x34\x7a\xa9\xec\xd7\xe2\x7c\x72\x4a\x22\xeb\xdf\x7e\xce\xab\xf3\x00\x51\xd1\xe1\xac\xdd\xf8\x2c\xc9\x29\x89\x1a\x00"
        "\xc8\xd1\x52\xaf\x98\x8c\xc6\xfc\xf0\x80\x01\x98\x65\xe7\xa6\x50\x38\xef\xab\x45\xc7\x84\xb3\x6e\xf3\x42\x4d\x20\x04\x3c\x14\x65"
        "\x53\xde\x0a\x88\x42\x37\x42\xe5\x67\xa1\xd0\xa6\xa6\xaa\x99\xb0\x30\x3d\x3f\x79\xe8\x5e\x00\x6a\x6b\xce\x63\x31\xdb\x98\x32\x7d"
        "\x5c\x48\x74\x92\xd2\x95\x59\x7a\xec\xb5\xcf\xbd\xae\xc0\xfc\xd4\xa2\x08\x10\x9b\x02\x35\x78\xf7\xbd\x43\xfa\xd1\xa6\xba\xb2\x89"
        "\xb5\xab\x3e\xc6\x66\x73\x78\xde\x39\xec\x4e\xd6\xe7\x7d\x4a\x75\x65\x93\x8a\x4e\x05\x45\x0b\xb8\xfb\x9e\x21\x81\xaf\x84\xd0\x6d"
        "\xe9\x4b\x25\x15\x80\x4e\x3a\x97\x68\x89\x38\xb3\x73\x26\xab\x68\x53\x5d\xd9\xc4\x1b\xaf\x14\x63\xb7\x3b\xfb\xf5\xb5\xdb\x9d\xbc"
        "\xf1\x4a\xb1\x0a\x44\x4c\x6c\x04\xb3\x9f\x9a\xac\x25\x2a\x25\x47\x5a\x94\xc5\x03\x02\xc8\xcc\xdc\x62\x90\xf0\x92\x16\x6b\x8d\xa7"
        "\x7b\x96\xff\xc4\xd1\x33\x5e\x9d\xef\x0b\xe2\x78\xc5\x99\x01\x6d\x04\xb8\x21\x5e\xee\x66\x4a\x1f\x35\x2a\xda\xaf\xcd\x07\x92\xb4"
        "\xd8\x2a\x3f\x78\x9a\xef\xaf\x74\x10\x1b\x1f\xc1\x89\x8a\x33\x38\x9d\x2e\xbf\x63\xdc\x20\x1e\x4b\x1f\xcb\xb5\xb6\x2e\xea\x6a\xbf"
        "\xd1\xaa\x37\x12\x3b\xa4\xf9\x69\xe0\xef\x6a\x39\xdd\xad\x2a\x35\xb7\x20\x1c\xc0\xe9\x74\x71\xec\x70\x43\x08\x92\x89\xe7\xdc\x00"
        "\x74\x6e\x3d\x0f\x18\xef\x94\x24\x46\x20\x67\xcc\x35\xe6\xc7\x7b\x00\x0c\x42\xff\x38\xa0\xdc\x41\x89\x98\x62\xb7\x28\x19\x1e\x00"
        "\x52\xca\xb4\x3b\x2d\x95\x94\x82\xf4\xde\x51\x68\x82\xbf\x01\x31\x71\x11\x3c\xb3\x28\x9d\x59\xd9\x93\x10\x22\x30\x9e\x0f\xf4\xec"
        "\x3d\xc6\xc3\xcc\xac\x07\x79\x66\x51\xba\x4f\x39\xd2\x0b\xc2\x78\xcf\x26\x96\xc2\xbf\xe6\x59\x91\x97\xc3\x63\x69\xdd\xdd\x52\xee"
        "\x1f\xc1\xdb\x1b\x4c\xf8\x52\xe2\x95\x5f\xd6\x7b\xfa\x57\x7e\x59\xef\xd7\xf9\x25\xab\xb2\x98\x93\xd3\x7d\x26\x8c\xbf\x6f\x04\xf9"
        "\x2b\x77\xfb\x83\x3c\xae\x77\x14\xf2\x7b\x1c\x0e\xf9\x51\x4c\x4f\x8e\x70\x63\x22\x5f\x20\xca\x4c\xb5\xd4\xd7\x5d\x00\xe0\xdb\xf3"
        "\x57\x02\x76\xbe\xef\x5c\x3e\x5a\x42\x6f\x0a\x45\xfb\xeb\xfd\xc1\xd6\x83\x2a\x79\x30\x27\x67\x32\xbf\x7a\x71\x86\xcf\x31\xdf\x9e"
        "\xbf\xe2\xd3\x79\x80\x5f\x2f\x99\xa9\x72\xde\x66\x73\xf0\xc1\x3b\x07\x03\x01\x10\x8b\x96\x4a\xc2\x57\xd5\xe7\x28\xcc\x2d\x56\x83"
        "\xd0\x26\x03\xbc\xc8\x91\x49\x2a\xe7\x0b\x73\x8b\xf9\xea\xe4\xb9\x80\xc7\xbb\x01\x74\x04\xd2\xb9\xa6\xaa\x99\xb5\xab\x8a\xb1\x5a"
        "\xec\x00\x9c\x3a\xee\x35\x51\x62\xd8\xf0\x78\x26\x3e\x30\x92\x89\x0f\x8c\x64\x68\x62\x9c\xd7\x7e\x6e\x1b\x36\x6b\xb7\xf3\x35\x55"
        "\xcd\x81\xfa\x7e\xcd\x23\xa7\xb3\x52\x0b\x1b\xb5\x24\x2f\x77\x0d\x8b\x25\x31\x69\x30\x75\xb5\xdf\xe0\x72\x49\x95\xc2\x9c\xbb\x60"
        "\x0a\xc6\xd9\xf7\x93\x98\x34\x58\x35\xa6\xf5\xe2\x55\xbe\xf8\xfc\xbf\xfc\x73\xd7\x71\xcc\x9d\xd6\x9e\x5f\x50\x27\xb8\xef\xc1\x7b"
        "\x68\xbd\x78\x95\xef\x2e\x5d\xd3\xb2\x78\x0d\xa6\xca\xbc\xf1\x42\x4a\x49\xf6\xb4\x42\x93\x14\x64\x86\x42\x85\x49\x8f\x8c\x62\x55"
        "\xc1\x5c\x62\xe3\x23\x7d\xf6\x6b\x6f\x33\xb3\x61\xf5\x1e\x6a\x6b\xce\x87\x7a\x12\x7c\x66\xaa\x5c\x9d\xe3\xa6\xd0\xd7\xa1\x98\x9a"
        "\x32\x7d\x1c\x05\x45\x0b\xfc\x3a\x0f\x10\x17\x1f\x49\x41\xd1\xb3\x4c\x49\x1f\x1b\x22\x00\x51\xef\x09\xa3\x2e\x41\x85\x80\xdf\x07"
        "\x63\x26\x69\x64\x02\x2b\x5f\xff\x39\x8a\xd2\x13\x0f\xce\x35\x5d\xc6\xb4\xe7\x24\xcd\x8d\xad\x08\x21\x48\x1e\x97\x48\xd6\xd3\x0f"
        "\xf3\xe3\xe4\xa1\xdd\x12\x58\xaf\x63\xe5\xeb\x73\x59\xfa\xfc\x7b\xb4\x5c\x08\xae\x3c\x2a\xa5\x28\xf7\x00\xd0\x29\xfa\xc3\xd2\xe9"
        "\x70\x06\xa3\x87\x9e\x7f\xc1\x48\x44\x44\x98\xe7\xef\x7f\xed\x3e\xc1\x5f\xb6\x94\xa9\xf6\x46\x43\xdd\x05\xf6\xed\x3d\xc5\x6f\x96"
        "\xcf\x22\x67\xde\xa3\x00\x44\x44\x86\xb1\x68\xf1\x13\xac\xcf\xfb\x34\x18\xff\x1d\x76\xbb\xfe\x88\x27\x0a\x95\x94\xe7\x5e\x45\x88"
        "\x2f\xb4\x5a\x49\x18\x12\x4d\xda\xe3\xe3\x55\x49\xcd\xfb\x9b\xff\xa3\x72\xde\xdd\x5c\x2e\xc9\xbb\x1b\xf7\x53\x7d\xac\x27\x23\x4b"
        "\xfb\xe9\x78\x06\x0f\x89\x0e\x06\xc0\x81\xb2\x93\xab\xda\xd5\x09\x0d\xae\xbf\x49\xc4\x4c\x80\x41\x83\x14\xa6\x66\xa4\x10\x15\xdd"
        "\x93\x2e\x9a\x3b\xad\x54\x95\x37\x60\xb3\xf6\x9c\x03\x8f\x4c\x1b\x83\xd0\xf5\x08\xa3\x9d\xef\x1d\xf6\x29\x2f\xa4\xec\xee\xf3\xe8"
        "\xb4\x31\xdd\x73\xea\x04\x0f\x4f\x4d\xe6\x80\xa9\xd6\xd3\x27\xcc\xa0\x67\xea\xf4\x14\x22\xa3\x0c\xaa\x02\x40\xd5\x91\x86\x5e\xd9"
        "\x9e\xdc\xd1\x2f\x23\x73\xc5\xc5\x17\xd3\xd6\xbe\x41\x40\xd2\x8a\xd5\x4f\x91\x31\x63\x62\x3f\x07\x8e\x57\x9c\xa1\xe0\xe5\x1e\x8d"
        "\x92\x98\x14\xef\x79\xbe\x7e\xad\x8b\xe6\x46\xff\xa5\xc3\xa6\xfa\x16\x3a\xae\x5b\x3c\xb9\xf4\xf0\x11\xea\x70\x9b\xbb\xf6\x17\x03"
        "\x6e\xf0\x23\x07\x4e\xb3\xe1\xb5\x3d\x00\x2d\x66\x83\x6b\x4f\xbf\x9c\xb8\xb4\x74\xa9\x15\xc1\x5b\x00\x29\x13\x07\xce\x2c\xfb\xbe"
        "\x0f\x33\x0c\xf2\x3c\x5f\x6e\x69\x0f\x78\xfd\x2f\xb5\xb4\x79\x9e\x0d\xbd\x6c\x04\x32\xb7\x44\xfc\xb1\xf7\x5d\x82\x4a\x4a\x44\xcb"
        "\xa8\xad\x20\xce\xee\xda\x5e\xa1\xa2\x8a\x3b\x97\xfd\xe8\xc3\x72\xd5\xbb\x7d\x7b\x4f\x71\xb9\xb5\x9d\x2e\xb3\x8d\xdd\xdb\x2b\x02"
        "\x06\xb0\xfb\xaf\x15\x74\x99\x6d\x5c\x6e\x6d\x67\xdf\xde\x53\xaa\xff\x7d\xf4\x61\x79\xbf\xc2\x80\xcd\xea\x60\xd7\xf6\x0a\x04\xa2"
        "\xa9\xcb\xe0\xd8\xe6\xb3\xb0\x95\x9d\xb6\x2e\x4b\x4a\x57\x89\xa2\xe8\x88\x88\xec\x89\x2e\x96\x2e\x1b\x0e\x87\xcb\xab\xa2\xd4\x7a"
        "\xd1\xe3\x6b\x8c\x5e\xaf\x23\xbc\x57\x64\xeb\x32\xdb\xdc\x39\xc5\x93\xa6\xca\xbc\x7d\x7e\x8b\xbb\x59\xa9\x85\xdb\x80\xdf\xde\x66"
        "\x49\xd8\x3b\xa6\xca\xbc\x25\x81\xd5\x46\x0d\xce\x97\x10\xd4\xdc\x46\xce\x57\xcb\xf8\xb8\x01\x0f\xda\x01\x6f\x29\x0f\x1d\x5a\x13"
        "\xd9\xd6\x66\x36\x95\x1f\xa8\x1b\x65\xb5\xd8\x13\xfe\x9f\x9e\x87\x19\x06\xb5\x65\xfc\x6c\xc2\xbe\xf8\x84\xe8\x28\xc0\xea\xb7\xb8"
        "\xeb\xde\x9f\xc0\xec\xdb\x8c\x42\xfb\x81\x39\x01\x51\x88\x5b\x76\x89\x17\x52\x1b\x15\x30\x85\xe8\x16\x76\x1b\xdd\x79\x27\x80\xd5"
        "\x62\x8f\xb4\xdb\x9d\x86\x1f\xc2\x53\xbd\x5e\xb1\x19\xc2\xf5\x66\x21\x84\x9b\x1e\xdf\xe3\x45\x6c\x6a\xba\x66\xcd\x9c\x56\xf0\xa4"
        "\x10\xba\x2d\x40\xf2\xad\xa9\xb8\x89\x26\x89\x5c\xda\x37\x54\xfa\x1c\xa3\xf5\xa2\xbb\xfb\xca\x55\x59\x2c\x05\x7f\x10\x1a\x8b\xc1"
        "\x5e\x35\x12\x5c\x04\xf1\xa7\x2e\x83\x63\x9b\xd6\x1b\xfb\xa0\x3f\x35\xc8\xcc\xdc\x62\xd0\xb5\xb7\xcd\x73\x49\xdd\x42\x81\x9c\x11"
        "\x84\x14\x77\x02\x65\x52\x8a\x9d\x0c\x8e\xfd\xa4\xb4\x74\xa9\x35\xa8\x55\xbb\x19\x5f\xab\xcc\x35\xe6\xc7\xdb\x2d\x4a\xc6\x8d\x72"
        "\xdf\x04\x90\x63\x24\xe2\x2e\x01\x31\x37\x7e\xe1\xeb\x02\xf9\x1d\x70\x06\x44\xbd\x94\xa2\xdc\x6e\xd7\x1f\x71\x4b\xe2\x90\x68\x77"
        "\xa7\x7f\x6e\xf3\x3f\x34\xdf\x25\x49\xea\x7e\x98\x42\x00\x00\x00\x00\x49\x45\x4e\x44\xae\x42\x60\x82";
    alignas(DWORD) static const char badge5[] =
        "\x89\x50\x4e\x47\x0d\x0a\x1a\x0a\x00\x00\x00\x0d\x49\x48\x44\x52\x00\x00\x00\x30\x00\x00\x00\x30\x08\x06\x00\x00\x00\x57\x02\xf9"
        "\x87\x00\x00\x07\xd0\x49\x44\x41\x54\x78\xda\xd5\x5a\x7b\x50\x94\xd7\x15\xff\xdd\xfd\x16\x96\x65\x79\x0a\x6a\x49\x02\x31\x50\x93"
        "\x2a\x98\x20\x28\xc1\x65\xc1\xd9\x94\xb4\xbc\xcc\x4c\x88\x2f\x32\xa6\x83\x74\xa6\x69\x8c\x64\x42\x8c\x15\x13\x13\x66\x95\xc9\x24"
        "\x63\x7c\x34\x4c\x32\xb6\xd3\x54\x13\x6c\x94\x8c\xa9\xa3\x01\x62\x2a\x2d\x81\x05\x02\x44\xa0\x06\xb5\x4e\x0c\x20\xe8\x04\x94\x45"
        "\x76\xd9\xa7\xfb\xba\xfd\x03\xf8\x76\x3f\x79\xec\x5d\x44\x99\x9c\xbf\xbe\x7b\xbf\xfb\xdd\x7b\x7e\xf7\xdc\xf3\xbb\xe7\x9c\x5d\x42"
        "\x29\xc5\xcf\x59\xc4\xb3\x31\x49\x86\x5c\x35\x4f\x04\x2e\x4d\x44\xa1\x00\xb0\x84\x12\xc4\x00\x58\x00\x40\x36\x36\xc4\x08\xd0\x1b"
        "\x84\x92\x6e\x27\xa1\x97\x00\xd2\x28\xe2\xc4\x75\x95\xea\xe2\xe1\xbb\x5d\x9b\xcc\xd4\x02\x4a\xa5\xca\xcf\xdf\x2a\x5e\x07\x4a\x7f"
        "\x07\xe0\x29\x00\x22\x2f\xa7\x70\x00\xf8\x37\x21\xb4\xdc\xe8\xeb\x3c\x51\x5b\x5b\x62\xb9\x2f\x00\xd6\xcb\x0f\x48\x4d\x30\xbd\x4c"
        "\x41\x5f\x03\x10\x31\x4b\x27\xa1\x9f\x12\xec\x0b\xa0\xb2\x8f\x3e\x6f\x2a\x32\xdf\x33\x00\xd9\xf2\xd2\x1c\x00\x1f\x00\x78\xe4\xde"
        "\x9c\x68\xd2\x4d\x08\x79\xa5\xb2\xf1\x8d\xaa\x59\x05\xa0\x54\xaa\xfc\xfc\x2d\xa2\xf7\x40\xc8\x2b\xf7\xc9\x37\xcb\x39\xab\xe3\x8f"
        "\xa7\xcf\x95\x98\xee\x1a\x40\x46\xda\x3b\x11\x9c\xdd\x59\x0d\x20\xfe\xbe\xd2\x0b\x41\x1b\x6c\x8e\x9c\xaa\xd6\x92\x81\x19\x03\xc8"
        "\x49\x55\x45\x53\x87\xf8\x2c\x40\xa3\xe7\x88\x25\xbb\x08\xe7\xf8\x4d\xa5\xba\xa4\xdb\x6b\x00\xbf\x4d\x51\x2d\x10\x53\xae\x01\xc0"
        "\xe2\xb9\x65\x7a\xd2\x0d\xbb\x3d\x65\x2a\x4b\x88\xa6\x62\x1a\x31\xe5\xbe\x9e\x7b\xe5\x01\x80\x46\x53\x31\x57\xa5\x54\xaa\xfc\x98"
        "\x2f\x32\x13\x35\xfe\x19\xc4\xfb\x33\xcf\x71\x22\xc4\xc5\x47\x21\x2e\x3e\x0a\xe1\x0b\x82\x10\x1a\x16\x00\x00\xb8\xa5\xd1\x43\x33"
        "\xa8\xc7\x85\x8e\x3e\x5c\x3c\xdf\x07\x87\xc3\xe9\xa5\x3b\x20\x41\x66\xe5\xf6\x03\xd8\xe2\xf1\x08\x8d\x51\xe5\x97\xde\x2c\x30\x2f"
        "\x3c\x10\x1b\xf3\x15\x48\x4b\x5f\x8a\xc0\x20\xe9\xb4\x63\xf5\x23\x66\xd4\xd7\x5c\xc2\xf1\x23\x0d\xb8\xa5\xd1\x7b\x67\x0b\xea\xcc"
        "\xaa\xfe\xf6\xed\xaf\xa6\x04\xb0\x5e\x7e\x40\x6a\x84\xe9\x02\xab\xd3\x72\x9c\x08\x79\x05\xa9\xc8\xcd\x4b\x86\xc4\xcf\xc7\x2b\x65"
        "\x6e\x5b\x6c\xf8\xe7\x67\xcd\x38\x76\x58\xed\x8d\x45\xba\x4c\x12\x47\x9c\xfb\xad\x2d\xf0\x01\x23\x8c\x5b\x59\x95\x0f\x08\xf4\xc3"
        "\xee\xfd\x79\xc8\xdb\x9c\x3a\x41\x79\xab\xd5\x8e\xde\x9e\x41\x18\xf4\x16\x18\xf4\x16\xf4\xf6\x0c\xc2\x6a\xb5\x0b\xc6\x48\xfc\x7c"
        "\x90\x57\x90\x0a\xd5\xbe\x8d\x08\x08\xf4\x63\x05\x10\xe3\x6f\xe1\x5e\x9a\xd4\x02\x59\x59\x65\x12\x68\x75\xdd\x04\x78\x80\x45\xf9"
        "\xf7\xff\x92\x8f\xc8\x45\xe1\x82\xfe\xef\xdb\xaf\xa2\xf2\xc4\x39\xb4\xb5\x74\xe1\xa9\x8c\xc7\xf1\xf2\xf6\x4c\x00\xc0\x87\x7b\xbf"
        "\x42\xed\x99\x4e\x24\x3c\x19\x8d\x35\x6b\x57\x62\x59\xc2\xc3\x82\xef\xae\x5d\xd5\xe0\xf5\x17\x8f\xc0\xa0\x67\x0a\x87\x06\x64\x90"
        "\x45\x8f\x87\x1c\xbc\x05\x88\x6e\x64\x3d\x8b\xf2\x1c\x27\xc2\xce\xd2\xe7\x04\xca\xeb\xb4\x26\xa8\xb6\x57\x60\xe7\xd6\xa3\x68\xfc"
        "\xe6\x32\x2c\x66\x1b\x92\x52\x5c\x04\x96\x94\xb2\x18\x66\xb3\x15\x8d\xdf\x5c\x46\xf1\xd6\x72\xec\xfe\x53\x05\x74\x5a\xd7\x25\x1b"
        "\xb9\x28\x1c\x3b\xf6\xe4\x82\xe3\x98\xe2\xc1\x5f\x18\xa8\x29\x77\xe2\x11\x1a\x8d\x2a\x3d\x4a\x5e\x41\x2a\xe2\x57\xba\x42\xa1\xbe"
        "\x1e\x0d\x5e\x2d\xf8\x18\xad\x8d\x57\x84\xfc\x2c\x22\x93\x3e\x03\x40\x4b\xc3\x15\x14\xfd\xfe\xef\xb8\x76\x55\xc3\xf7\x25\x24\x45"
        "\x63\x43\xbe\x82\x95\x96\x5e\x10\x00\xc8\x90\xab\xe6\x01\x50\xb2\xb0\x4d\x6e\x5e\xb2\x8b\x51\x74\x66\xa8\xb6\x57\xe0\xe6\x80\xce"
        "\x6b\x76\xbf\xd1\xaf\xc5\xdb\xaf\x1d\x83\x76\xd8\xc8\xf7\xad\xdb\x24\x47\xf8\x82\x20\x06\xfd\x69\xfa\xb3\x4a\x55\x08\x0f\xc0\x07"
        "\xe2\xd5\x00\x38\x8f\xbb\xbf\x59\x21\x70\xd8\xfd\xa5\xa7\x31\xf0\xd3\xcc\x73\x92\x9b\x03\x3a\x94\xbd\xeb\x0a\x3c\x7d\x25\x62\xac"
        "\x7b\x41\xce\x44\x80\x36\x0b\x97\xc6\x03\xa0\x94\xa6\xb0\x9c\xfd\xb4\xf4\x58\xbe\xdd\xd9\xd1\x3b\xe1\xd8\xcc\x44\x9a\xd5\x3f\xe0"
        "\x7c\xdb\x55\xbe\xbd\xfa\xe9\x58\x26\x5f\xa0\x04\x0a\x77\x1f\x58\xe2\xe9\x83\xb8\xf8\x28\x01\xdd\x9d\xfa\xbc\x75\xd6\x82\x85\xea"
        "\x93\x6d\xfc\x73\x60\x90\x14\x4b\x9f\x88\x64\xb9\xd6\x7e\xe5\xb2\x00\xf1\x1c\xf3\xc4\xc5\x47\x09\x78\xfe\xbf\xad\x3d\xb3\x06\xa0"
        "\xad\xb9\x0b\x36\x9b\x83\x6f\x2f\x5b\xfe\x30\x8b\x27\x3f\xea\x6e\x81\x30\x4f\xc3\xc3\xe6\x07\xba\xf2\xbf\xeb\xc3\x30\x9b\xad\xb3"
        "\x06\xc0\x6c\xb2\xa2\xff\xfa\xf0\xa4\x6b\x4d\xc7\x29\xee\x00\x02\x58\x18\x68\x5c\xbc\x8d\x61\x96\x3e\x1e\x89\x8c\x67\x96\x83\x90"
        "\xa9\xc7\xb8\xcf\x19\x16\xce\x04\x20\x08\x33\xa8\x24\x30\xcb\xe0\xcd\x11\xfe\x59\xea\xef\x8b\xc2\xe2\x6c\xec\x39\xf0\x3c\xe6\x2f"
        "\x0c\x9e\xd5\x75\xc6\x01\x18\x3c\x0d\x74\xdf\xa1\x79\x0c\x26\xfe\xf4\x50\x2d\x3a\x5a\x85\x89\xd4\xf2\xa4\x68\x7c\x74\xf4\x0f\x93"
        "\x5a\xc3\xdd\xc2\x43\x6c\x16\x1e\x71\x07\x30\xe4\x69\xf4\xd0\xa0\x6b\xd2\x88\x07\x43\x21\x95\xfa\x4e\x3b\x5e\xa7\x35\xe1\xad\xa2"
        "\xcf\x50\xf6\x5e\x35\x4c\xc6\xdb\x7c\xbf\xbf\x4c\x82\xc2\xe2\x6c\x6c\xde\xf2\x6b\x81\x85\x22\x1e\x0a\xe5\xdb\x1a\x37\xeb\x4d\xb7"
        "\xa7\x3c\x00\x42\xe1\x91\xd0\x3b\x3b\xfa\x5c\x17\x8e\xaf\x18\x89\xc9\x31\x0c\xf1\x3b\x70\xe6\x54\x3b\xb6\x6c\xfa\xeb\x04\x6b\xb8"
        "\xc7\x4a\x89\xc9\x31\xf0\xf1\x71\xdd\xa3\x9d\xed\xbd\x2c\x34\xfa\x83\xbb\x05\xfe\xe7\x69\xf8\xc5\xf3\x7d\xd0\x8f\xb8\x6a\x4e\x39"
        "\x6b\x57\xb0\xfb\xc3\x0d\x1d\x6f\x0d\xa3\xe1\x36\xa8\x93\xe2\xeb\x2f\x3b\xf8\xf7\x6b\xd6\xae\x74\x9d\x0b\xad\x09\x97\xbe\xbf\xc6"
        "\x42\xa3\x97\xf9\x94\xd2\x49\xd0\x40\x80\x6d\xd3\xd6\x01\x1d\x4e\xd4\xd7\x5c\x42\x76\x6e\x22\xcf\xd5\x4f\x2a\x16\xa3\xa5\x81\xed"
        "\x36\x1e\xb7\x46\xdd\xbf\x2e\x40\x22\xf5\x81\xf6\xd6\x68\x0c\xb4\x2a\xed\x31\xc1\x1d\x53\x57\x73\x11\x4e\x27\x65\x98\x8f\xa8\x79"
        "\x0b\x88\x38\x71\xdd\x58\xad\x72\x5a\x39\x7e\x58\x0d\x8b\xd9\xc6\xb7\x8b\xde\x7c\x06\x11\x0f\x86\x7a\xc7\xf9\x66\x2b\xaf\xfc\xc2"
        "\x88\x10\x14\x16\x67\x0b\xde\x55\x7c\xd2\xc8\x32\x8d\xdd\x66\x13\xd7\xf3\x00\x2a\xd5\xc5\xc3\x20\xe4\x3f\x1e\xbd\x66\xc8\x80\x93"
        "\xc7\x9a\x5d\xd7\x7e\xb0\x14\x25\x7b\x37\x60\x61\x44\x88\xd7\xf4\xb7\xf0\x81\x10\xa8\xf6\x6d\x44\x70\x88\x3f\xdf\xf7\xc5\xd1\x6f"
        "\x31\x3c\x64\x60\xf9\xbc\xe6\xec\xb9\x1d\x3a\x61\x42\x03\xe7\xa7\x2c\x5f\x1e\x3b\xac\x16\x38\x64\xe4\xa2\x70\x1c\xfc\xb8\x00\xc9"
        "\xa9\x8f\x32\x2b\xbf\x2a\xed\x31\x1c\xfc\x5b\x81\x20\x29\x6a\x6f\xe9\x42\xc5\x27\x0d\xac\xe9\x7d\xf9\x5d\xa7\x94\x7b\x0f\xe5\x23"
        "\xea\x91\xf0\x3b\x98\xaa\x17\x95\x5f\x9c\x43\x5b\x73\x17\xcc\x26\x61\xa8\xe1\x2f\x93\x20\x31\x39\x06\x6b\xd6\xae\x40\xec\x13\x51"
        "\x82\x77\x7d\x3d\xa3\x29\xa5\xd1\xc0\x94\x52\xf6\x9b\x24\x8e\xe8\xf1\xc4\x5e\x50\x95\xc8\x4a\x29\xdd\x46\x28\xde\x67\x4d\xea\x77"
        "\xec\xc9\x45\x42\xd2\xc4\x1a\x80\xcd\xe6\x40\xff\xf5\x61\x0c\x0d\x8e\x8c\xc5\x36\x41\x88\x78\x28\x54\x40\x95\xee\x3b\xff\xee\x5b"
        "\x27\x59\x95\x07\x05\x29\xaa\x6e\x7a\xf3\xe0\xac\x95\x55\x36\xe4\x2b\xf0\xdc\xf3\xab\xe0\x27\xf5\xae\xac\x62\x31\xdb\x70\xe2\x1f"
        "\x4d\xa8\x38\xd2\xc0\xc4\x3a\xa3\xc7\x9c\xfc\x68\x94\xd8\x97\xb9\x97\x55\x26\x14\xb6\x72\x52\xde\xc9\xa6\xd4\x59\xe9\x55\x61\x2b"
        "\x2c\x00\x1b\xf2\x15\x58\x9d\x1e\x8b\xc0\x60\x0f\x85\x2d\x9d\x19\x75\x35\x17\x71\xfc\x48\x03\xab\xc3\xba\x4b\x66\x55\xd3\xae\x33"
        "\x1e\x8b\xbb\xd9\xf2\xd2\x43\x00\x5e\xf4\x3a\xb0\x12\x11\xc4\xba\x95\x16\xc7\xa3\xca\x21\x8d\x1e\x9a\x9b\x23\x7c\x69\x91\x75\xc7"
        "\xef\x90\x0f\xab\x9a\x76\x6d\x65\xab\x8d\x4a\x1c\xaf\xfa\x5b\xb9\x15\xa0\x48\xf4\x66\x05\xa7\x93\xa2\xb3\xbd\x97\x31\x14\xf0\x4a"
        "\xbe\xa3\x21\xc1\xdb\x98\xab\xd3\xb5\xb5\x25\x16\xca\x71\x99\x20\xa3\xf1\xc6\x1c\x4b\x97\xd8\x29\x5a\x53\x5d\x5d\x78\x9b\x19\x00"
        "\x00\x54\xd7\xef\x1c\x24\x22\x67\x26\x80\xae\xb9\x54\x9e\x73\xe0\xe9\x53\xcd\x6f\xdc\xf0\x94\x0f\x4c\x2a\x95\xea\x92\x6e\xd8\x1d"
        "\x0a\x0a\xb4\xcf\x81\xf2\xdf\x89\x9d\xa2\x94\xd3\x2d\xbb\x7a\x58\x12\x9a\x29\xa5\xaa\xb5\x64\x00\x21\xc1\x72\x50\xfa\xc1\x7d\x54"
        "\xbe\x5c\x06\xd9\xea\xe9\x76\x7e\x5a\x16\x9a\x4a\xb2\x56\xed\xce\x24\x44\x54\x06\x20\xe6\x5e\x68\x4d\x40\x7e\xa4\xa0\x85\x77\x52"
        "\xe5\xac\x01\x00\xc6\x7f\x72\xe5\x5e\xa2\x04\xaf\xb3\x84\x1d\x6c\xb7\x2b\x7e\x02\xc8\x5e\xb3\xc4\x7e\xc8\xdb\x5f\xec\x67\xfc\x57"
        "\x83\xac\xac\x32\x89\x48\xa7\x5d\xe7\xa4\xa2\x4d\x04\x34\x9d\xa5\x34\x79\x67\x8a\x01\xe0\x2c\xa5\xe4\x28\x42\x83\x4e\x4c\xc5\x32"
        "\xf7\x0c\x80\xbb\x3c\xab\x54\x85\xd8\x2c\x5c\xda\x58\xb9\x6f\x09\x40\x7f\x49\x41\xe6\x13\x20\x70\x6c\x87\xf5\x04\x74\x10\xc0\x15"
        "\x80\x5c\xa6\x94\xa8\x6d\x36\x71\xfd\x78\x48\x7c\x57\xc7\xee\xe7\xfe\x77\x9b\xff\x03\x07\xe4\x41\x24\xd6\xd4\xeb\xe3\x00\x00\x00"
        "\x00\x49\x45\x4e\x44\xae\x42\x60\x82";
    if (style == L"clock") return {badge5, sizeof(badge5) - 1};
    alignas(DWORD) static const char badge6[] =
        "\x89\x50\x4e\x47\x0d\x0a\x1a\x0a\x00\x00\x00\x0d\x49\x48\x44\x52\x00\x00\x00\x30\x00\x00\x00\x30\x08\x06\x00\x00\x00\x57\x02\xf9"
        "\x87\x00\x00\x05\x66\x49\x44\x41\x54\x78\xda\xd5\x5a\x6d\x4c\x53\x57\x18\x7e\xce\xbd\x97\xde\xd2\x0f\x64\xb5\xea\xfc\x88\xc9\x60"
        "\x23\x10\x34\x9a\xed\x87\x5b\x51\x4c\x97\x39\x05\xbb\x1f\x5b\x02\x8b\x61\xec\xcf\xb2\x6c\x66\xa8\x73\x5b\xb2\xcd\x10\x9a\x12\x67"
        "\x22\xcb\x20\x68\x66\x34\x31\x2e\x19\xe3\xcf\x24\x2e\xc3\xb6\x83\x99\x89\x58\x61\x7e\x2e\x26\x2e\x1b\x41\xa9\x46\xcd\xd4\x29\x0e"
        "\x84\x96\x42\xef\xbd\xef\x7e\x48\x6b\x2b\x6d\x69\xb5\xa5\xf4\xfd\x75\x7a\x7b\xee\x3d\xcf\x73\xde\xf7\x3c\xe7\x3d\xef\xbd\x8c\x88"
        "\x90\xc9\x26\x24\xe3\x21\x1b\x4c\x36\x03\x07\xbe\x94\x23\xac\x06\x50\x44\x0c\xf9\x00\xe6\x03\xd0\x4e\x76\xf1\x00\x74\x87\x11\x73"
        "\x2b\x8c\xfe\x02\x58\x0f\xc7\x0b\xdd\x76\xd7\x17\xff\x3d\xed\xd8\xec\x49\x3d\x60\x36\xdb\xd4\x9a\x09\xa1\x02\x44\xef\x02\x78\x15"
        "\x00\x97\xe0\x23\x64\x00\xbf\x31\x46\x2d\x1e\x95\xd2\xd6\xd5\x65\xf5\xcd\x08\x81\x4a\x53\x53\xb6\x17\xde\x8f\x08\xf4\x09\x80\x85"
        "\x49\x8a\x84\x5b\xc4\xf0\x8d\x8e\xb4\xfb\x7e\xec\xdd\x3e\x96\x32\x02\x1b\x4d\x3b\x2d\x00\xf6\x00\x78\x2e\x35\x11\xcd\xdc\x8c\xb1"
        "\xad\xf6\x9e\x1d\x8e\xa4\x12\x30\x9b\x6d\x6a\x8d\x8f\xdb\x0d\xc6\xb6\xce\xd0\xda\x6c\xe1\x27\xe4\x0f\xdb\xcf\x5b\xbd\x4f\x4d\x60"
        "\x43\xe9\xae\x85\xbc\xa4\x38\x01\xac\x9c\x51\x79\x61\xb8\x00\xbf\x6c\x71\x9c\xb5\xde\x7e\x62\x02\x96\x35\xb6\x3c\x92\x85\x63\x00"
        "\xe5\xa5\x49\x25\x07\x18\x2f\xbf\x6e\x77\x59\xdd\x09\x13\x58\x5f\x62\x9b\x2f\x10\x7f\x0a\xc0\x0b\xe9\x55\x7a\xe6\x86\x24\x95\x44"
        "\xf3\x04\x17\x4d\x69\x04\xe2\x3b\xd3\x0f\x1e\x00\x28\x8f\x04\xde\x61\x36\xdb\xd4\x71\x13\xf0\x92\xa7\x79\xc6\x63\x3e\xe6\x72\xc0"
        "\x8b\xda\x09\xbe\x31\xae\x10\x9a\x94\xca\xa3\xb3\x31\x6d\x20\x52\xca\x9d\xbf\xd7\xfd\x12\x95\x40\xa5\xa9\x29\xdb\x03\xef\x9f\x69"
        "\x5c\xb4\xd3\x2e\x6a\xaf\x28\x2f\x0b\xdd\xb5\xc3\x42\xc8\x03\x4f\xcd\x2c\x06\x0f\x00\xf9\x1a\x1f\xbf\x39\xa2\x07\xca\xcb\xf7\x8a"
        "\x18\x1a\x76\x33\x60\xd1\x2c\x4f\x40\x6f\x6b\xa1\xcd\x0b\xa4\x1c\x41\x0f\xb0\xe1\x07\x95\x19\x00\x1e\x00\x9e\x1d\x25\xef\x5b\x53"
        "\x43\xe8\x61\x56\x99\x19\xc6\x50\x1d\x16\x42\x1b\x4c\x36\x03\x0f\xfe\x5f\x00\x7c\x86\x50\x90\x55\xa2\x6c\xfc\xa9\xcb\x3a\xc4\x01"
        "\x40\x16\x84\xb5\xa9\x00\xaf\xd3\xab\xa1\xd3\xab\x53\x41\x80\xf7\xfb\xf8\xd2\x60\x08\x11\x51\x49\xb2\x47\x58\xb5\xa6\x00\xad\xf6"
        "\xed\x68\xb5\x6f\xc7\xaa\x35\x05\xc9\xdf\x13\x18\x56\x87\xae\x81\xa2\x64\x0f\xb0\xde\xb2\x12\x42\x16\x0f\x21\x8b\xc7\x7a\x4b\x2a"
        "\x36\x75\x2a\x7c\xe4\x01\x96\xfc\x9c\x47\xc8\xe2\x23\xb6\x93\xb8\x92\x0b\x42\x3d\x30\x37\x03\x0b\x12\x86\x50\x02\xba\x0c\x24\x90"
        "\x83\x44\x2a\x09\xc5\x2b\x96\xa2\xa5\x7d\x1b\x0e\xb5\xd5\xa0\xb0\x78\x71\xd2\xd1\x14\x16\x2f\xc6\xa1\xb6\x1a\xb4\xb4\x6f\x43\xf1"
        "\x8a\xa5\x71\xdf\x17\x20\x30\x3a\x5d\xc7\x8a\x6a\x13\x0c\x46\x3d\x16\x2c\xca\xc5\xce\xe6\x2a\x14\x2d\x5f\x92\x34\xf0\x45\xcb\x97"
        "\x60\x67\x73\x15\x16\x2c\xca\x85\xc1\xa8\x47\x45\xb5\x29\x9e\xdb\x1e\x84\x12\x18\x9c\xae\xf7\xd5\x2b\x77\x82\xed\x6c\x8d\x0a\xf5"
        "\x8d\x9b\x92\x42\xa2\x68\xf9\x12\xd4\x37\x6e\x42\xb6\x46\x15\x71\xac\x18\x76\x3f\x48\x80\x11\x2e\x4f\xd7\xbb\xf5\x60\x37\x7a\x4e"
        "\xf4\x05\x7f\x6b\xb4\x22\xea\x1b\x37\xa1\x70\x59\x64\x12\x92\x5f\x8e\xd8\x0e\x0b\x9b\x65\x0f\xc1\x6b\xb4\x62\xf0\x5a\xcf\x89\x3e"
        "\xb4\x1e\xec\x8e\x47\x46\xfb\x43\x3d\xf0\xf7\x74\xdd\x25\x49\x41\x43\xdd\x91\x29\x24\xea\x1a\x2a\x23\xca\x64\xa7\xfd\x22\x24\xbf"
        "\x0c\xc9\x2f\xa3\xd3\x7e\x31\xa2\xcc\xd6\x35\x54\x4e\x01\xdf\x50\x77\x04\x92\xa4\xc4\x23\xa3\x7d\x41\x02\x0a\xc3\xa9\x78\x7c\x16"
        "\x89\x84\x4e\xaf\x86\x28\x4e\x2d\xb1\x9e\x71\xf5\xa3\xca\xd2\x84\x2a\x4b\x13\xce\xb8\xfa\xa7\xfc\x2f\x8a\x42\x58\x9a\x91\x18\x78"
        "\x80\x88\xb9\x82\x04\x38\x5e\xe8\xc6\xc3\x5a\x65\xdc\x24\x8e\x1e\x3e\x87\x1b\xd7\xee\xe1\x40\x53\x27\x3c\xa3\xe3\x11\xfb\x8e\x8e"
        "\xf8\x30\x3a\x12\xb9\xe4\xe9\x19\x1d\xc7\x81\xa6\x4e\xdc\xb8\x76\x0f\x47\x0f\x9f\x4b\x08\x3c\x00\xc9\xef\x17\x4e\x86\x1d\x68\x36"
        "\x96\x7c\xf5\x2b\x88\xd6\x65\xc8\x1e\xd0\xe1\xe8\xad\x2d\x03\x42\xca\xeb\x0c\xca\xf7\x04\x16\x46\xc0\x30\x57\x87\x97\x5e\xce\x07"
        "\x2f\xa4\x27\xcb\x96\x25\x19\x17\x4e\x0f\xe0\xfe\xe0\xe3\x2a\x4f\x2d\xc1\xb5\x14\x68\x28\x73\x72\x0f\x63\x68\x78\x77\xe0\x54\xa6"
        "\xce\xce\x42\xf3\x77\xef\xc1\x60\xd4\xa7\x75\xaa\xef\xdf\x1b\xc1\xfb\x6f\xef\x83\x6f\xcc\x1f\xb8\x74\xcb\x2b\x2a\x47\xa6\x9c\xc8"
        "\x9c\xce\x2d\xe3\x60\x08\xd6\x5e\x8c\xf3\x72\xd2\x0e\x1e\x00\x0c\x46\x3d\x8c\xf3\x72\x1e\xcd\x3d\x58\x43\xd4\xaa\x84\x8e\xb4\xfb"
        "\x00\xe6\x06\x80\x9b\xd7\x07\x71\xbc\xe3\x12\xd2\xf9\x06\x8a\x08\x38\xde\x71\x09\x37\xaf\x0f\x4e\x86\x39\xbb\x32\x26\x4a\xfb\x63"
        "\x16\xb6\x2c\x25\xbb\x36\x12\x29\xf6\xc0\x6f\x95\x28\x40\xa5\x12\xd2\x42\x60\x62\x42\xc2\xc4\xb8\x14\x7a\xa9\xcc\xd1\x5b\xdb\x11"
        "\x93\xc0\x64\x75\x6e\x3f\x80\x0f\x66\x99\xf2\x7c\xeb\xe8\xad\xad\x89\x96\xcc\x85\x99\x57\x94\x3f\x06\xc3\x85\x59\x04\xfe\x1c\xe5"
        "\xce\xf9\x34\x56\x36\x1a\x66\x5d\x5d\x56\x1f\xf1\x7c\x19\x18\xf5\xcf\x02\xf0\x03\x82\xc2\xbd\xe1\x74\x6e\x19\x8f\x9b\x00\x00\x38"
        "\x4f\x7e\x79\x97\x71\x4a\x19\x80\x81\x74\x82\xe7\x65\xac\xfb\xf9\xf4\x8e\x3b\xd3\x9d\x07\x22\x9a\xdd\x65\x75\x43\x92\x57\x13\xf0"
        "\x47\x3a\xc2\x46\x50\xb8\x92\xf6\x33\xb5\x57\xe3\x39\xd0\x44\x35\xc7\x59\xeb\x6d\xe4\xce\x31\x81\x68\xcf\x0c\x82\x6f\xd1\x42\xbb"
        "\x36\xd6\xcc\xc7\x54\xa1\x68\x56\xfe\x4a\x7d\x19\x63\xdc\x5e\x00\xf9\xa9\x40\xcd\xc0\xae\x10\x68\xcb\xe3\x52\x99\x34\x02\x40\xe0"
        "\x95\x2b\xbf\x99\x18\x3e\x4b\x56\x31\x98\x80\x7f\x00\xf6\xf5\x98\x28\xed\x4f\xf4\x8d\xfd\x13\x7f\x6a\x50\x5e\xbe\x57\xe4\x86\x87"
        "\x2a\x14\xe2\xde\x61\xa0\xd7\x90\x78\x69\x52\x06\x70\x8c\x88\xfd\x80\x67\x72\xda\xa2\xa9\x4c\xca\x08\x84\xda\x9b\x66\x5b\xae\xdf"
        "\xc7\x97\x4e\x96\xfb\x8a\x00\x7a\x9e\xc0\xe6\x31\x40\x3f\x39\xc3\x23\x0c\x74\x17\xc0\x65\x80\xf5\x11\x31\x97\xdf\x2f\x9c\x3c\x76"
        "\xfe\xf3\xe1\xa7\x0e\xbb\x4c\xff\xdc\xe6\x7f\x2a\xd7\x2e\x38\x6b\x89\xdc\x42\x00\x00\x00\x00\x49\x45\x4e\x44\xae\x42\x60\x82";
    if (style == L"celestial") return {badge6, sizeof(badge6) - 1};
    return {badge4, sizeof(badge4) - 1};
}

static std::wstring CommittedPrayerIconStyle();

static bool WritePrayerBadge(const std::wstring &path, PrayerBadge badge)
{
    if (GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES) return true;
    const auto temp = path + L".tmp";
    std::ofstream out(temp.c_str(), std::ios::binary | std::ios::trunc);
    out.write(badge.png,badge.size);
    out.close();
    if (out && MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) return true;
    DeleteFileW(temp.c_str());
    return false;
}

static constexpr wchar_t kPrayerToastRegistryKey[] =
    L"Software\\Classes\\AppUserModelId\\Windhawk.Mawaqit.PrayerClock";
static constexpr wchar_t kPrayerToastDisplayName[] = L"Mawaqit Prayer Clock";
static constexpr wchar_t kPrayerToastRegisteredKey[] = L"PrayerToastSenderRegisteredV1";
static bool g_createdToastRegistration = false; // Read at unload after all toast producers stop.

static void RemovePrayerToastIdentity()
{
    const LSTATUS status = RegDeleteKeyW(HKEY_CURRENT_USER, kPrayerToastRegistryKey);
    if (status != ERROR_SUCCESS && status != ERROR_FILE_NOT_FOUND)
        Wh_Log(L"[Mawaqit][Notifications] Could not remove sender registration (%ld)", status);
}

static void EnsurePrayerToastIdentity(PCWSTR &stage)
{
    static std::mutex identityLock;
    static std::wstring registeredStyle;
    const std::lock_guard guard(identityLock);
    const auto style = CommittedPrayerIconStyle();
    if (g_createdToastRegistration && style == registeredStyle) return;

    stage = L"register notification sender";
    HKEY sender{};
    winrt::check_hresult(HRESULT_FROM_WIN32(RegCreateKeyExW(HKEY_CURRENT_USER, kPrayerToastRegistryKey, 0,
        nullptr, REG_OPTION_VOLATILE, KEY_SET_VALUE, nullptr, &sender, nullptr)));
    g_createdToastRegistration = true;
    struct KeyGuard {
        HKEY key;
        ~KeyGuard() {
            RegCloseKey(key);
        }
    }
    keyGuard{sender};
    winrt::check_hresult(HRESULT_FROM_WIN32(RegSetValueExW(sender, L"DisplayName", 0, REG_SZ,
        reinterpret_cast<const BYTE *>(kPrayerToastDisplayName), sizeof(kPrayerToastDisplayName))));

    const auto cache = CacheDir();
    bool hasIcon = false;
    if (!cache.empty() && (CreateDirectoryW(cache.c_str(), nullptr) || GetLastError() == ERROR_ALREADY_EXISTS))
    {
        const auto png = cache + L"\\notification-badge-v1-" + style + L".png";
        if (WritePrayerBadge(png, PrayerBadgeForStyle(style)))
            hasIcon = RegSetValueExW(sender, L"IconUri", 0, REG_SZ,
                reinterpret_cast<const BYTE *>(png.c_str()),
                static_cast<DWORD>((png.size()+1)*sizeof(wchar_t))) == ERROR_SUCCESS;
    }
    if (!hasIcon) RegDeleteValueW(sender, L"IconUri");
    registeredStyle = style;
    // Remember that Windows has had a sender registered, so its friendly
    // identity can be restored after logon even before the next prayer.
    Wh_SetIntValue(kPrayerToastRegisteredKey, 1);
}

static void RestorePrayerToastIdentityAtStartup()
{
    // The taskbar-owning Explorer is the only process that calls this.
    // Remove only the old mod-owned registration; leave notification
    // history and Windows notification preferences untouched.
    constexpr wchar_t legacyKey[] =
        L"Software\\Classes\\AppUserModelId\\HHeitlager.Mawaqit.PrayerClock";
    const LSTATUS status = RegDeleteKeyW(HKEY_CURRENT_USER, legacyKey);
    if (status != ERROR_SUCCESS && status != ERROR_FILE_NOT_FOUND)
        Wh_Log(L"[Mawaqit][Notifications] Could not remove legacy sender registration (%ld)", status);
    if (!g_prayerNotifications && !Wh_GetIntValue(kPrayerToastRegisteredKey, 0))
        return;

    PCWSTR stage = L"restore notification sender";
    try
    {
        EnsurePrayerToastIdentity(stage);
    }
    catch (const winrt::hresult_error &e)
    {
        Wh_Log(L"[Mawaqit][Notifications] %ls failed (0x%08X): %ls",
               stage, static_cast<unsigned>(e.code().value), e.message().c_str());
    }
    catch (...) { Wh_Log(L"[Mawaqit][Notifications] %ls failed", stage); }
}

static bool SendPrayerToast(const std::wstring &title, const std::wstring &body)
{
    using namespace winrt::Windows::UI::Notifications;
    PCWSTR stage = L"prepare notification identity";
    try
    {
        EnsurePrayerToastIdentity(stage);
        stage = L"create toast notifier";
        auto notifier = ToastNotificationManager::CreateToastNotifier(kPrayerToastAppId);
        stage = L"read notification setting";
        try
        {
            const auto setting = notifier.Setting();
            if (setting != NotificationSetting::Enabled)
            {
                Wh_Log(L"[Mawaqit][Notifications] Windows disabled sender (setting=%d)", static_cast<int>(setting));
                return false;
            }
        }
        catch (const winrt::hresult_error &e)
        {
            // A newly registered sender can lack a notification settings entry.
            // Let Show apply Windows policy instead of treating that as a block.
            if (e.code().value != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) throw;
            Wh_Log(L"[Mawaqit][Notifications] No sender settings entry yet; attempting toast");
        }
        stage = L"build toast content";
        winrt::Windows::Data::Xml::Dom::XmlDocument xml;
        xml.LoadXml(L"<toast activationType='protocol' launch='ms-settings:notifications'>"
                    L"<visual><binding template='ToastGeneric'><text/><text/></binding></visual></toast>");
        auto texts = xml.GetElementsByTagName(L"text");
        texts.Item(0).AppendChild(xml.CreateTextNode(title));
        texts.Item(1).AppendChild(xml.CreateTextNode(body));
        stage = L"show toast";
        notifier.Show(ToastNotification(xml));
        Wh_Log(L"[Mawaqit][Notifications] Windows accepted toast submission");
        return true;
    }
    catch (const winrt::hresult_error &e)
    {
        Wh_Log(L"[Mawaqit][Notifications] %ls failed (0x%08X): %ls",
               stage, static_cast<unsigned>(e.code().value), e.message().c_str());
    }
    catch (...) { Wh_Log(L"[Mawaqit][Notifications] %ls failed", stage); }
    return false;
}

struct PendingPrayerToast
{
    size_t index;
    long long day;
    int minute;
    std::wstring title, body;
};
static std::mutex g_prayerToastLock;
static std::vector<PendingPrayerToast> g_pendingPrayerToasts;

// Called by the countdown worker after the synchronous XAML dispatch returns.
static void DeliverPendingPrayerToasts()
{
    std::vector<PendingPrayerToast> pending;
    {
        const std::lock_guard guard(g_prayerToastLock);
        pending.swap(g_pendingPrayerToasts);
    }
    if (pending.empty()) return;
    try
    {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        struct ApartmentScope {
            ~ApartmentScope() {
                winrt::uninit_apartment();
            }
        }
        apartment;
        for (const auto &toast : pending)
        {
            SYSTEMTIME now{};
            GetLocalTime(&now);
            if (CalendarDay(now) != toast.day || now.wHour * 60 + now.wMinute != toast.minute)
                continue;
            if (SendPrayerToast(toast.title, toast.body))
                Wh_SetIntValue(kDeliveredPrayerKeys[toast.index], static_cast<int>(toast.day));
        }
    }
    catch (const winrt::hresult_error &e)
    {
        Wh_Log(L"[Mawaqit][Notifications] Could not initialize toast worker: %ls", e.message().c_str());
    }
}

static void CheckPrayerNotifications()
{
    if (!g_prayerNotifications) return;
    SYSTEMTIME now{};
    GetLocalTime(&now);
    // Accept the entire scheduled minute. Clock changes and UI stalls can
    // skip its first few seconds; never replay a prayer from an earlier minute.
    const auto day = CalendarDay(now);
    if (!day || day != g_scheduleCalendarDay) return;
    const int minute = now.wHour * 60 + now.wMinute;
    static long long observedDay[5]{};
    static int observedMinute[5]{};
    static long long attemptedDay[5]{};
    for (size_t i = 0; i < g_today.size() && i < ARRAYSIZE(kDeliveredPrayerKeys); ++i)
    {
        if (g_today[i].minute != minute) continue;
        const unsigned muted = Wh_GetIntValue(kMutedPrayersKey, 0);
        const int delivered = Wh_GetIntValue(kDeliveredPrayerKeys[i], 0);
        const bool silenced = (muted & (1u << i)) != 0;
        const bool duplicate = attemptedDay[i] >= day || delivered >= day;
        if (observedDay[i] != day || observedMinute[i] != minute)
        {
            observedDay[i] = day;
            observedMinute[i] = minute;
            Wh_Log(L"[Mawaqit][Notifications] Scheduled %ls at %02u:%02u:%02u: %ls (day=%lld, last delivered=%d)",
                   kNames[i], static_cast<unsigned>(now.wHour), static_cast<unsigned>(now.wMinute),
                   static_cast<unsigned>(now.wSecond), silenced ? L"muted" :
                   duplicate ? L"already handled" : L"queued", day, delivered);
        }
        if (silenced || duplicate) continue;
        attemptedDay[i] = day;
        const auto title = localization::Format(L"notifications.prayer-time", L"Time for {prayer}",
                                                {{L"{prayer}", localization::Text(kNames[i])}});
        const std::lock_guard guard(g_prayerToastLock);
        g_pendingPrayerToasts.push_back({i, day, minute, title, FormatClockTime(minute) + L" · " + g_mosqueName});
    }
}

static void UpdateCountdown()
{
    SYSTEMTIME now;
    GetLocalTime(&now);
    LoadSchedule(now);
    g_livePrayerDay = g_scheduleCalendarDay;
    g_gracePrayerIndex = -1;
    g_countdownSeconds = -1;
    g_prayerStatus = PrayerStatus::None;
    g_iqamahSuffix.clear();
    g_prayerLabelWithoutTime.clear();
    g_prayerClockTime.clear();
    if (g_today.empty())
    {
        g_label = L"Schedule unavailable";
        g_countdown = L"--:--";
        return;
    }
    int nowSec = now.wHour * 3600 + now.wMinute * 60 + now.wSecond;
    auto publishNow = [&](const Prayer &prayer, long long day) {
        g_livePrayerDay = day;
        g_prayerLabelWithoutTime = prayer.name;
        g_prayerClockTime = FormatClockTime((prayer.minute + std::max(0, prayer.iqamahDelay)) % 1440);
        g_label = prayer.name + L"  " + g_prayerClockTime;
        g_prayerStatus = PrayerStatus::Now;
        g_countdown = L"Now";
    };
    // A late Isha can still be in its Now period after midnight, but
    // cannot override today's Fajr once it begins.
    if (g_yesterday.size() == 5)
    {
        const auto &isha = g_yesterday.back();
        const int end = PrayerNowEndMinute(isha, 1440 + g_today.front().minute);
        if (1440 * 60 + nowSec < end * 60)
        {
            publishNow(isha, g_scheduleCalendarDay - 1);
            return;
        }
    }
    for (size_t i = 0; i < g_today.size(); ++i)
    {
        const auto &prayer = g_today[i];
        const int nextAdhan = i + 1 < g_today.size() ? g_today[i + 1].minute :
                              !g_tomorrow.empty() ? 1440 + g_tomorrow.front().minute : 2880;
        if (nowSec >= prayer.minute * 60 && nowSec < PrayerNowEndMinute(prayer, nextAdhan) * 60)
        {
            publishNow(prayer, g_scheduleCalendarDay);
            return;
        }
    }
    if (g_showFajrWindowCountdown && g_shuruqMinute >= 0 && !g_today.empty() && nowSec >= g_today.front().minute * 60 &&
        nowSec < g_shuruqMinute * 60)
    {
        int sec = g_shuruqMinute * 60 - nowSec;
        wchar_t label[80], count[32];
        g_prayerLabelWithoutTime = L"Fajr ends";
        g_prayerClockTime = FormatClockTime(g_shuruqMinute);
        swprintf(label, 80, L"Fajr ends at %ls", g_prayerClockTime.c_str());
        swprintf(count, 32, L"-%d:%02d:%02d", sec / 3600, (sec / 60) % 60, sec % 60);
        g_label = label;
        g_countdownSeconds = sec;
        g_countdown = count;
        return;
    }
    const auto today = CalendarDay(now);
    if (g_enablePopup && g_prayerTrackerEnabled && today == g_scheduleCalendarDay)
    {
        RefreshPrayerMarks(today);
        g_gracePrayerIndex = RecentUncheckedPrayer(g_today, nowSec / 60, PrayerMarksForDay(today));
        if (g_gracePrayerIndex >= 0)
        {
            const auto &p = g_today[g_gracePrayerIndex];
            g_prayerLabelWithoutTime = p.name;
            g_prayerClockTime = FormatClockTime(p.minute);
            g_label = p.name + L"  " + g_prayerClockTime;
            g_prayerStatus = PrayerStatus::Passed;
            g_countdown = L"Time passed";
            return;
        }
    }
    for (const auto &p : g_today)
    {
        int sec = p.minute * 60 - nowSec;
        if (sec > 0)
        {
            wchar_t label[80], count[32];
            g_prayerLabelWithoutTime = p.name;
            g_prayerClockTime = FormatClockTime(p.minute);
            swprintf(label, 80, L"%ls  %ls", p.name.c_str(), g_prayerClockTime.c_str());
            swprintf(count, 32, L"-%d:%02d:%02d", sec / 3600, (sec / 60) % 60, sec % 60);
            g_label = label;
            g_countdownSeconds = sec;
            g_countdown = count;
            g_iqamahSuffix = IqamahSuffix(p);
            return;
        }
    }
    if (!g_tomorrow.empty())
    {
        g_livePrayerDay = g_scheduleCalendarDay + 1;
        const auto &p = g_tomorrow.front();
        int sec = 86400 - nowSec + p.minute * 60;
        wchar_t label[80], count[32];
        g_prayerLabelWithoutTime = p.name;
        g_prayerClockTime = FormatClockTime(p.minute);
        swprintf(label, 80, L"%ls  %ls", p.name.c_str(), g_prayerClockTime.c_str());
        swprintf(count, 32, L"-%d:%02d:%02d", sec / 3600, (sec / 60) % 60, sec % 60);
        g_label = label;
        g_countdownSeconds = sec;
        g_countdown = count;
        g_iqamahSuffix = IqamahSuffix(p);
    }
    else
    {
        g_label = L"Tomorrow unavailable";
        g_countdown = L"--:--";
    }
}

namespace slot = folder_menus_slot_lease;
namespace taskwin = folder_menus_taskbar_window;
namespace taskxaml = folder_menus_taskbar_xaml;

static std::atomic<bool> g_stopping{false};
// TrayUI::StartTaskbar can recreate XAML without restarting explorer.exe.
static std::atomic<bool> g_taskbarRebuildPending{false};
static std::atomic<bool> g_settingsPending{false};

static slot::Lease g_lease{};
static winrt::weak_ref<FrameworkElement> g_placeholder;
static winrt::weak_ref<Panel> g_parent;
struct Insets
{
    int left = 0, top = 0, right = 0, bottom = 0;
};
static Insets ParseInsets(const std::wstring &value, int minVal, int maxVal)
{
    Insets result{};
    int values[4]{};
    if (swscanf_s(value.c_str(), L" %d , %d , %d , %d ", &values[0], &values[1], &values[2], &values[3]) == 4)
    {
        for (int &v : values)
            v = std::clamp(v, minVal, maxVal);
        result = {values[0], values[1], values[2], values[3]};
    }
    return result;
}
static bool g_attachedPill = false;
static int g_width = 0, g_pillHeight = 0, g_cornerRadius = 13, g_fontSize = 15;
static int g_iqamahFontScale = 80;
static int g_pillFontWeight = FW_NORMAL, g_popupFontWeight = FW_NORMAL;
static int g_popupFontSize = 15;
static Insets g_margins{}, g_padding{};
static std::wstring g_theme = L"system";
static bool g_dynamicLightDarkMode = false;
static std::wstring g_backgroundStyle = L"solid";
static int g_backgroundOpacity = 100;
static bool g_pillTextShadow = false;
static bool g_showPillBorder = false;
static int g_pillBorderOpacity = 20;
// Popup options are independent of the XAML pill. -1 inherits legacy opacity.
static std::wstring g_popupBackgroundStyle = L"follow-pill";
static int g_popupBackgroundOpacity = -1;
static bool g_popupShowBorder = true, g_popupShowSeparators = true;
enum class FooterCountdownFormat { Compact, ShortUnits, FullWords };
static FooterCountdownFormat g_footerCountdownFormat = FooterCountdownFormat::Compact;
static bool g_popupTextShadow = false;
static bool g_popupShowNextPrayerAccent = false;
static bool g_popupShowNextPrayerBorder = false;
static bool g_popupBoldNextPrayer = false;
static bool g_popupShowPrayerIcons = false;
static std::wstring g_popupPrayerIconStyle = L"prayer-period";
static int g_popupNextPrayerAccentOpacity = 20;
static int g_popupScale = 100;
static std::wstring g_popupLayout = L"floating";
static std::wstring g_popupAttachedCorners = L"adaptive";
static bool g_popupAttachedAtTop = false; // true when popup meets top-mounted taskbar

// Kept as persisted advanced settings so they can be hidden from the UI later.
static const std::wstring &PopupMaterial()
{
    return g_popupBackgroundStyle == L"follow-pill" ? g_backgroundStyle : g_popupBackgroundStyle;
}
static int PopupOpacity()
{
    return g_popupBackgroundOpacity < 0 ? (PopupMaterial() == L"transparent" ? 0 : g_backgroundOpacity)
                                        : g_popupBackgroundOpacity;
}
static std::wstring g_position = L"before-tray";
static bool g_showPrimaryMonitor = true, g_showSecondaryMonitors = true;
// Six semantic source colors for the experimental SynthWave palette.
// Existing pill/popup structures and all other themes remain unchanged.
struct SynthWaveColors
{
    unsigned background, surface, primary, secondary, text, muted;
};
static constexpr SynthWaveColors kSynthWave{0x0E0B1F, 0x1A1038, 0xFF2D9C, 0x00E5FF, 0xF8F8FF, 0xB9A6FF};
// Optional six-role palette accents for established theme families.
// Legacy pill and popup palettes remain authoritative for all existing roles.
// No new settings, and Windows Default/Custom/Emberveil families are untouched.
struct ExtendedThemeColors
{
    unsigned background, surface, primary, secondary, text, muted;
};
static bool TryExtendedThemeColors(const std::wstring &theme, ExtendedThemeColors &out)
{
    if (theme == L"catppuccin")
    {
        out = {0x211E32, 0x302D47, 0xCFA1FF, 0x89DCEB, 0xCDD6F4, 0xA6ADC8};
        return true;
    }
    if (theme == L"catppuccin-latte")
    {
        out = {0xEFF1F5, 0xE6E9EF, 0x8839EF, 0x179299, 0x4C4F69, 0x6C6F85};
        return true;
    }
    if (theme == L"dracula-light")
    {
        out = {0xF8F7FC, 0xEAE7F2, 0x7545B5, 0xB72F79, 0x292537, 0x655D77};
        return true;
    }
    if (theme == L"nord-light")
    {
        out = {0xECEFF4, 0xE5E9F0, 0x3B668B, 0x5E81AC, 0x2E3440, 0x4C566A};
        return true;
    }
    if (theme == L"gruvbox-light")
    {
        out = {0xFBF1C7, 0xEBDBB2, 0x9D0006, 0xB57614, 0x3C3836, 0x665C54};
        return true;
    }
    if (theme == L"tokyo-night-day")
    {
        out = {0xE1E2E7, 0xD5D6DB, 0x2959AA, 0x7847BD, 0x343B58, 0x61709A};
        return true;
    }
    if (theme == L"dracula")
    {
        out = {0x282A36, 0x44475A, 0xBD93F9, 0xFF79C6, 0xF8F8F2, 0xBFBFD0};
        return true;
    }
    if (theme == L"nord")
    {
        out = {0x2E3440, 0x4C566A, 0x88C0D0, 0xA3BE8C, 0xECEFF4, 0xD8DEE9};
        return true;
    }
    if (theme == L"gruvbox")
    {
        out = {0x282828, 0x504945, 0xFABD2F, 0xFE8019, 0xEBDBB2, 0xA89984};
        return true;
    }
    if (theme == L"tokyo-night")
    {
        out = {0x1A1B26, 0x414868, 0x7AA2F7, 0xBB9AF7, 0xC0CAF5, 0xA9B1D6};
        return true;
    }
    if (theme == L"rose-pine")
    {
        out = {0x191724, 0x403B50, 0xEB6F92, 0xF6C177, 0xE0DEF4, 0x908CAA};
        return true;
    }
    if (theme == L"everforest")
    {
        out = {0x2D353B, 0x475258, 0xA7C080, 0xDBBC7F, 0xD3C6AA, 0x9DA9A0};
        return true;
    }
    if (theme == L"solarized-dark")
    {
        out = {0x002B36, 0x586E75, 0xB58900, 0x2AA198, 0x93A1A1, 0x839496};
        return true;
    }
    if (theme == L"solarized-light")
    {
        out = {0xFDF6E3, 0xEEE8D5, 0x268BD2, 0xCB4B16, 0x586E75, 0x657B83};
        return true;
    }
    if (theme == L"flexoki")
    {
        out = {0xFFFCF0, 0xDAD8CE, 0x205EA6, 0xBC5215, 0x100F0F, 0x6F6E69};
        return true;
    }
    if (theme == L"kanagawa")
    {
        out = {0x1F1F28, 0x54546D, 0x98BB6C, 0xE6C384, 0xDCD7BA, 0xC8C093};
        return true;
    }
    if (theme == L"ayu")
    {
        out = {0x0B0F14, 0x39424C, 0xFFB454, 0x59C2FF, 0xE6E1CF, 0xA6A39B};
        return true;
    }
    if (theme == L"one-dark")
    {
        out = {0x282C34, 0x4B5263, 0x61AFEF, 0x98C379, 0xABB2BF, 0x9DA5B4};
        return true;
    }
    return false;
}
struct PillPalette
{
    winrt::Windows::UI::Color background, foreground, countdown, separator;
};
// Taskbar pill background material is independent from popup composition.
// XAML AcrylicBrush may render FallbackColor when hosted inside Explorer's taskbar.
static Brush CreatePillBackground(winrt::Windows::UI::Color color)
{
    if (g_backgroundStyle == L"transparent" || g_backgroundOpacity == 0)
        return nullptr;
    const double opacity = (double)g_backgroundOpacity / 100.0;
    if (g_backgroundStyle == L"blur" || g_backgroundStyle == L"acrylic")
    {
        try
        {
            AcrylicBrush material;
            // Backdrop is used because HostBackdrop may render as a solid
            // fallback inside Explorer. Tint strengths distinguish the materials.
            auto source = AcrylicBackgroundSource::Backdrop;
            material.BackgroundSource(source);
            material.TintColor(color);
            material.TintOpacity(g_backgroundStyle == L"blur" ? 0.12 * opacity : 0.45 * opacity);
            material.Opacity(opacity);
            material.FallbackColor(color);
            Brush assigned = material;
            auto actual = assigned.try_as<AcrylicBrush>();
            Wh_Log(L"[Mawaqit][PillMaterial] requested=%s opacity=%d "
                   L"acrylicBrush=%d source=%s tintOpacity=%.3f "
                   L"brushOpacity=%.3f fallback=#%02X%02X%02X",
                   g_backgroundStyle.c_str(), g_backgroundOpacity, actual ? 1 : 0,
                   source == AcrylicBackgroundSource::Backdrop ? L"Backdrop" : L"HostBackdrop", material.TintOpacity(),
                   material.Opacity(), (unsigned)color.R, (unsigned)color.G, (unsigned)color.B);
            return assigned;
        }
        catch (winrt::hresult_error const &e)
        {
            Wh_Log(L"[Mawaqit][PillMaterial] %s acrylic failed HRESULT=0x%08X: %s; "
                   L"using solid fallback",
                   g_backgroundStyle.c_str(), (unsigned)e.code().value, e.message().c_str());
        }
        catch (...)
        {
            Wh_Log(L"[Mawaqit][PillMaterial] %s acrylic failed (unknown exception); "
                   L"using solid fallback",
                   g_backgroundStyle.c_str());
        }
    }
    SolidColorBrush brush;
    brush.Color(color);
    brush.Opacity(opacity);
    return brush;
}

// Border opacity is independent of the background and foreground controls.
static SolidColorBrush CreatePillBorderBrush(winrt::Windows::UI::Color color)
{
    SolidColorBrush brush(color);
    brush.Opacity((double)g_pillBorderOpacity / 100.0);
    return brush;
}

static winrt::Windows::UI::Color Rgb(unsigned c)
{
    return winrt::Windows::UI::Color{255, (uint8_t)(c >> 16), (uint8_t)(c >> 8), (uint8_t)c};
}
// Accept six RGB hex digits, with or without a leading '#'. Surrounding
// whitespace is ignored for colors copied from code, websites, or text files.
static bool TryParseThemeHex(const std::wstring &input, unsigned &rgb)
{
    const size_t first = input.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos)
        return false;
    const size_t last = input.find_last_not_of(L" \t\r\n");
    const size_t start = first + (input[first] == L'#' ? 1 : 0);
    if (last + 1 - start != 6)
        return false;
    unsigned value = 0;
    for (size_t i = start; i <= last; ++i)
    {
        wchar_t c = input[i];
        unsigned digit = (c >= L'0' && c <= L'9')   ? (unsigned)(c - L'0')
                         : (c >= L'a' && c <= L'f') ? (unsigned)(c - L'a' + 10)
                         : (c >= L'A' && c <= L'F') ? (unsigned)(c - L'A' + 10)
                                                    : 16;
        if (digit > 15)
            return false;
        value = (value << 4) | digit;
    }
    rgb = value;
    return true;
}
static COLORREF ParseThemeHex(const std::wstring &input, COLORREF fallback)
{
    unsigned rgb;
    return TryParseThemeHex(input, rgb) ? RGB((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255) : fallback;
}
static std::wstring ReadSetting(PCWSTR key);
static unsigned ReadCustomHex(PCWSTR key, unsigned fallback)
{
    COLORREF c = ParseThemeHex(ReadSetting(key), RGB((fallback >> 16) & 255, (fallback >> 8) & 255, fallback & 255));
    return (unsigned)GetRValue(c) << 16 | (unsigned)GetGValue(c) << 8 | GetBValue(c);
}
// Empty or invalid overrides inherit the selected theme. All colors are RGB hex.
static bool TryThemeOverride(PCWSTR key, unsigned &rgb)
{
    return TryParseThemeHex(ReadSetting(key), rgb);
}
static winrt::Windows::UI::Color OverridePillColor(PCWSTR key, winrt::Windows::UI::Color base)
{
    unsigned rgb;
    return TryThemeOverride(key, rgb) ? Rgb(rgb) : base;
}
static COLORREF OverridePopupColor(PCWSTR key, COLORREF base)
{
    unsigned rgb = 0;
    return TryThemeOverride(key, rgb) ? RGB((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255) : base;
}
static bool WindowsLightMode()
{
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", 0,
                      KEY_QUERY_VALUE, &key) != ERROR_SUCCESS)
        return false;
    DWORD value = 0, bytes = sizeof(value);
    LONG result =
        RegQueryValueExW(key, L"AppsUseLightTheme", nullptr, nullptr, reinterpret_cast<BYTE *>(&value), &bytes);
    RegCloseKey(key);
    return result == ERROR_SUCCESS && value != 0;
}
// System appearance is the taskbar mode, independent of Windows app mode.
static bool WindowsSystemLightMode()
{
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", 0,
                      KEY_QUERY_VALUE, &key) != ERROR_SUCCESS)
        return false;
    DWORD value = 0, bytes = sizeof(value), type = 0;
    LONG result =
        RegQueryValueExW(key, L"SystemUsesLightTheme", nullptr, &type, reinterpret_cast<BYTE *>(&value), &bytes);
    RegCloseKey(key);
    return result == ERROR_SUCCESS && type == REG_DWORD && value != 0;
}
// AccentColor is stored as a Windows COLORREF-style BGR value in a DWORD:
// e.g. 0xFFD47800 means RGB #0078D4, not #D47800.
static COLORREF WindowsAccentColor()
{
    struct Candidate
    {
        PCWSTR path;
        PCWSTR name;
    };
    static const Candidate candidates[] = {
        {L"Software\\Microsoft\\Windows\\DWM", L"AccentColor"},
        {L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent", L"AccentColorMenu"},
    };
    for (const auto &candidate : candidates)
    {
        HKEY key = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, candidate.path, 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS)
            continue;
        DWORD value = 0, type = 0, bytes = sizeof(value);
        LONG status = RegQueryValueExW(key, candidate.name, nullptr, &type, reinterpret_cast<BYTE *>(&value), &bytes);
        RegCloseKey(key);
        if (status == ERROR_SUCCESS && type == REG_DWORD && bytes == sizeof(value))
            return RGB(value & 0xFF, (value >> 8) & 0xFF, (value >> 16) & 0xFF);
    }
    return GetSysColor(COLOR_HIGHLIGHT);
}
// Resolve appearance without changing the user's selected theme setting.
// Only established light/dark pairs switch; all other presets stay fixed.
// Emberveil Midnight is intentionally exempt, even in Windows Light mode.
static const std::wstring &ResolveEffectiveTheme(const std::wstring& theme, bool automatic)
{
    if (!automatic)
        return theme;
    const bool light = WindowsSystemLightMode();
    if (theme == L"monochrome")
    {
        static const std::wstring dark = L"monochrome", day = L"monochrome-light";
        return light ? day : dark;
    }
    if (theme == L"catppuccin" || theme == L"catppuccin-latte")
    {
        static const std::wstring dark = L"catppuccin", day = L"catppuccin-latte";
        return light ? day : dark;
    }
    if (theme == L"emberveil" || theme == L"emberveil-daybreak")
    {
        static const std::wstring dark = L"emberveil", day = L"emberveil-daybreak";
        return light ? day : dark;
    }
    if (theme == L"dracula" || theme == L"dracula-light")
    {
        static const std::wstring dark = L"dracula", day = L"dracula-light";
        return light ? day : dark;
    }
    if (theme == L"nord" || theme == L"nord-light")
    {
        static const std::wstring dark = L"nord", day = L"nord-light";
        return light ? day : dark;
    }
    if (theme == L"gruvbox" || theme == L"gruvbox-light")
    {
        static const std::wstring dark = L"gruvbox", day = L"gruvbox-light";
        return light ? day : dark;
    }
    if (theme == L"tokyo-night" || theme == L"tokyo-night-day")
    {
        static const std::wstring dark = L"tokyo-night", day = L"tokyo-night-day";
        return light ? day : dark;
    }
    if (theme == L"solarized-dark" || theme == L"solarized-light")
    {
        static const std::wstring dark = L"solarized-dark", day = L"solarized-light";
        return light ? day : dark;
    }
    return theme;
}
static const std::wstring &EffectiveTheme()
{
    return ResolveEffectiveTheme(g_theme,g_dynamicLightDarkMode);
}

static PillPalette ResolvePillPaletteBase(const std::wstring &theme, bool overrides = true, int transparent = -1)
{
    if (theme == L"monochrome")
        return {Rgb(0x202020), Rgb(0xF4F4F4), Rgb(0xD0D0D0), Rgb(0xB8B8B8)};
    if (theme == L"monochrome-light")
        return {Rgb(0xF2F2F2), Rgb(0x202020), Rgb(0x404040), Rgb(0x666666)};
    if (theme == L"traditional")
        return {Rgb(0x123D34), Rgb(0xF5EAD3), Rgb(0xE4C784), Rgb(0xC9B789)};
    if (theme == L"catppuccin")
        return {Rgb(0x211E32), Rgb(0xCDD6F4), Rgb(0xCFA1FF), Rgb(0xA6ADC8)};
    if (theme == L"emberveil")
        return {Rgb(0x171B20), Rgb(0xF5E6C8), Rgb(0xFFBC5E), Rgb(0xD9A441)};
    if (theme == L"emberveil-midnight")
        return {Rgb(0x0A0C0E), Rgb(0xF5E6C8), Rgb(0xFFBC5E), Rgb(0xB8A98A)};
    if (theme == L"emberveil-daybreak")
        return {Rgb(0xFFF2D8), Rgb(0x1A1F26), Rgb(0xB87924), Rgb(0x8A642D)};
    if (theme == L"emerald-mosque")
        return {Rgb(0x102B27), Rgb(0xF3E8CF), Rgb(0xD4AF70), Rgb(0xB6C9BD)};
    if (theme == L"catppuccin-latte")
        return {Rgb(0xEFF1F5), Rgb(0x4C4F69), Rgb(0x8839EF), Rgb(0x6C6F85)};
    if (theme == L"dracula-light")
        return {Rgb(0xF8F7FC), Rgb(0x292537), Rgb(0x7545B5), Rgb(0x655D77)};
    if (theme == L"nord-light")
        return {Rgb(0xECEFF4), Rgb(0x2E3440), Rgb(0x3B668B), Rgb(0x4C566A)};
    if (theme == L"gruvbox-light")
        return {Rgb(0xFBF1C7), Rgb(0x3C3836), Rgb(0x9D0006), Rgb(0x665C54)};
    if (theme == L"tokyo-night-day")
        return {Rgb(0xE1E2E7), Rgb(0x343B58), Rgb(0x2959AA), Rgb(0x61709A)};
    if (theme == L"dracula")
        return {Rgb(0x282A36), Rgb(0xF8F8F2), Rgb(0xBD93F9), Rgb(0x6272A4)};
    if (theme == L"nord")
        return {Rgb(0x2E3440), Rgb(0xECEFF4), Rgb(0x88C0D0), Rgb(0x81A1C1)};
    if (theme == L"gruvbox")
        return {Rgb(0x282828), Rgb(0xEBDBB2), Rgb(0xFABD2F), Rgb(0x928374)};
    if (theme == L"tokyo-night")
        return {Rgb(0x1A1B26), Rgb(0xC0CAF5), Rgb(0x7AA2F7), Rgb(0x565F89)};
    if (theme == L"solarized-dark")
        return {Rgb(0x002B36), Rgb(0x93A1A1), Rgb(0xB58900), Rgb(0x586E75)};
    if (theme == L"solarized-light")
        return {Rgb(0xFDF6E3), Rgb(0x586E75), Rgb(0x268BD2), Rgb(0x93A1A1)};
    if (theme == L"rose-pine")
        return {Rgb(0x191724), Rgb(0xE0DEF4), Rgb(0xEB6F92), Rgb(0x908CAA)};
    if (theme == L"everforest")
        return {Rgb(0x2D353B), Rgb(0xD3C6AA), Rgb(0xA7C080), Rgb(0x9DA9A0)};
    if (theme == L"synthwave-84")
        return {Rgb(kSynthWave.background), Rgb(kSynthWave.text), Rgb(kSynthWave.secondary), Rgb(kSynthWave.muted)};
    if (theme == L"flexoki")
        return {Rgb(0xFFFCF0), Rgb(0x100F0F), Rgb(0x205EA6), Rgb(0x6F6E69)};
    if (theme == L"kanagawa")
        return {Rgb(0x1F1F28), Rgb(0xDCD7BA), Rgb(0x98BB6C), Rgb(0xC8C093)};
    if (theme == L"ayu")
        return {Rgb(0x0B0F14), Rgb(0xE6E1CF), Rgb(0xFFB454), Rgb(0x8A9199)};
    if (theme == L"one-dark")
        return {Rgb(0x282C34), Rgb(0xABB2BF), Rgb(0x61AFEF), Rgb(0x7F848E)};
    if (theme == L"custom")
        return {Rgb((overrides ? ReadCustomHex(L"ThemeColorOverrides.Pill.Background", 0x211E32) : 0x211E32)),
                Rgb((overrides ? ReadCustomHex(L"ThemeColorOverrides.Pill.Text", 0xF5E6C8) : 0xF5E6C8)),
                Rgb((overrides ? ReadCustomHex(L"ThemeColorOverrides.Pill.Countdown", 0xFFBC5E) : 0xFFBC5E)),
                Rgb((overrides ? ReadCustomHex(L"ThemeColorOverrides.Pill.Separator", 0xB8A98A) : 0xB8A98A))};
    COLORREF c = WindowsAccentColor();
    auto accent = winrt::Windows::UI::Color{255, GetRValue(c), GetGValue(c), GetBValue(c)};
    // Windows/System Default: accent-colored pill with a contrasting foreground.
    // Preserve the previous transparent-pill treatment when no background is drawn.
    if (transparent < 0 ? (g_backgroundStyle == L"transparent" || g_backgroundOpacity == 0) : transparent != 0)
    {
        if (WindowsSystemLightMode())
            return {Rgb(0xF2F2F2), Rgb(0x202020), accent, Rgb(0x666666)};
        return {Rgb(0x292929), Rgb(0xF4F4F4), accent, Rgb(0xB8B8B8)};
    }
    // The accent-filled Windows/System pill deliberately uses white text.
    // Users choosing a very light accent can adjust the text in custom overrides.
    return {accent, Rgb(0xFFFFFF), Rgb(0xFFFFFF), Rgb(0xFFFFFF)};
}
static PillPalette ResolvePillPalette(const std::wstring &theme)
{
    auto palette = ResolvePillPaletteBase(theme);
    unsigned rgb = 0;
    if (TryThemeOverride(L"ThemeColorOverrides.Pill.Background", rgb))
        palette.background = Rgb(rgb);
    if (TryThemeOverride(L"ThemeColorOverrides.Pill.Text", rgb))
        palette.foreground = Rgb(rgb);
    if (TryThemeOverride(L"ThemeColorOverrides.Pill.Countdown", rgb))
        palette.countdown = Rgb(rgb);
    if (TryThemeOverride(L"ThemeColorOverrides.Pill.Separator", rgb))
        palette.separator = Rgb(rgb);
    return palette;
}
static bool g_showNext = true;
static bool g_showNextPrayerTime = true;
static std::wstring g_nextPrayerDisplay = L"name";
static std::wstring g_nextPrayerIconStyle = L"prayer-period";
static std::wstring g_primaryRenderedPrayerIcon;
static std::atomic<int> g_popupAutoCloseSeconds{5};
static ULONGLONG g_popupAutoCloseDeadline = 0;
static bool g_openPopupOnHover = false;
static int g_hoverOpenDelayMs = 500;
static int g_hoverCloseDelayMs = 500;
// Accessed only from the taskbar UI thread (the popup is created on that thread).
static bool g_hoverPopupActive = false;
static HWND g_pillMenuHost{};
static ULONGLONG g_hoverOutsideSince = 0;
static std::wstring g_mosque = L"al-haram-makkah-saudi-arabia";
static int g_refreshHours = 168;
static HANDLE g_stopEvent = nullptr, g_refreshEvent = nullptr;
static HANDLE g_updateWorker = nullptr;
static HANDLE g_countdownWorker = nullptr;
static void UpdateClockOnUiThread();
[[clang::no_destroy]] static TextBlock g_prayerText{nullptr};
[[clang::no_destroy]] static Viewbox g_prayerIcon{nullptr};
[[clang::no_destroy]] static TextBlock g_countdownText{nullptr};
[[clang::no_destroy]] static TextBlock g_iqamahText{nullptr};
[[clang::no_destroy]] static TextBlock g_hijriText{nullptr};
[[clang::no_destroy]] static TextBlock g_iqamahShadow{nullptr};
[[clang::no_destroy]] static TextBlock g_prayerShadow{nullptr};
[[clang::no_destroy]] static TextBlock g_countdownShadow{nullptr};
[[clang::no_destroy]] static Grid g_pill{nullptr};
static HWND g_popup = nullptr;
static winrt::event_token g_tapToken{};
static bool g_tapRegistered = false;
static winrt::event_token g_hoverToken{};
static bool g_hoverRegistered = false;
static void OpenNativeSettings();
static winrt::event_token g_settingsTapToken{};
static bool g_settingsTapRegistered{};
static winrt::event_token g_hoverExitToken{}, g_hoverPressToken{};
static bool g_hoverExitRegistered = false, g_hoverPressRegistered = false;

// Popup is a small independent Win32 window owned by the taskbar UI thread.
// The native taskbar slot remains XAML; this preserves the original v0.6.6
// popup behavior without introducing another XAML layout lease.
static COLORREF PopupRgb(unsigned v)
{
    return RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
}
struct PopupColors
{
    COLORREF bg, border, text, muted, rule, footer;
};
static PopupColors PopupThemeBase(const std::wstring& theme, bool overrides = true)
{
    if (theme == L"monochrome")
        return {PopupRgb(0x202020), PopupRgb(0xD0D0D0), PopupRgb(0xF4F4F4),
                PopupRgb(0xB8B8B8), PopupRgb(0x505050), PopupRgb(0xD0D0D0)};
    if (theme == L"monochrome-light")
        return {PopupRgb(0xF2F2F2), PopupRgb(0x404040), PopupRgb(0x202020),
                PopupRgb(0x666666), PopupRgb(0xD0D0D0), PopupRgb(0x404040)};
    if (theme == L"custom")
        return {PopupRgb((overrides ? ReadCustomHex(L"ThemeColorOverrides.Popup.Background", 0x1D1D2D) : 0x1D1D2D)),
                PopupRgb((overrides ? ReadCustomHex(L"ThemeColorOverrides.Popup.Border", 0x3B3B58) : 0x3B3B58)),
                PopupRgb((overrides ? ReadCustomHex(L"ThemeColorOverrides.Popup.Text", 0xD3D0E8) : 0xD3D0E8)),
                PopupRgb((overrides ? ReadCustomHex(L"ThemeColorOverrides.Popup.Muted", 0xB8B3D1) : 0xB8B3D1)),
                PopupRgb((overrides ? ReadCustomHex(L"ThemeColorOverrides.Popup.Rule", 0x424158) : 0x424158)),
                PopupRgb((overrides ? ReadCustomHex(L"ThemeColorOverrides.Popup.Footer", 0xA29DBB) : 0xA29DBB))};
    if (theme == L"traditional")
        return {PopupRgb(0x102F29), PopupRgb(0x527361), PopupRgb(0xF5EAD3),
                PopupRgb(0xC9B789), PopupRgb(0x527361), PopupRgb(0xE4C784)};
    if (theme == L"catppuccin")
        return {PopupRgb(0x302D47), PopupRgb(0x58536F), PopupRgb(0xCDD6F4),
                PopupRgb(0xA6ADC8), PopupRgb(0x58536F), PopupRgb(0xB4BEFE)};
    if (theme == L"emberveil")
        return {PopupRgb(0x171B20), PopupRgb(0x212832), PopupRgb(0xF5E6C8),
                PopupRgb(0xF5E6C8), PopupRgb(0x212832), PopupRgb(0xD9A441)};
    if (theme == L"emberveil-midnight")
        return {PopupRgb(0x101418), PopupRgb(0x353A3E), PopupRgb(0xF5E6C8),
                PopupRgb(0xB8A98A), PopupRgb(0x353A3E), PopupRgb(0xFFBC5E)};
    if (theme == L"emberveil-daybreak")
        return {PopupRgb(0xF5E6C8), PopupRgb(0xE2CFA8), PopupRgb(0x1A1F26),
                PopupRgb(0x6F624F), PopupRgb(0xE2CFA8), PopupRgb(0xB87924)};
    if (theme == L"emerald-mosque")
        return {PopupRgb(0x102B27), PopupRgb(0x386057), PopupRgb(0xF3E8CF),
                PopupRgb(0xB6C9BD), PopupRgb(0x386057), PopupRgb(0xD4AF70)};
    if (theme == L"catppuccin-latte")
        return {PopupRgb(0xEFF1F5), PopupRgb(0xDCE0E8), PopupRgb(0x4C4F69),
                PopupRgb(0x6C6F85), PopupRgb(0xDCE0E8), PopupRgb(0x8839EF)};
    if (theme == L"dracula-light")
        return {PopupRgb(0xF8F7FC), PopupRgb(0xDCD6E9), PopupRgb(0x292537),
                PopupRgb(0x655D77), PopupRgb(0xDCD6E9), PopupRgb(0x7545B5)};
    if (theme == L"nord-light")
        return {PopupRgb(0xECEFF4), PopupRgb(0xD8DEE9), PopupRgb(0x2E3440),
                PopupRgb(0x4C566A), PopupRgb(0xD8DEE9), PopupRgb(0x3B668B)};
    if (theme == L"gruvbox-light")
        return {PopupRgb(0xFBF1C7), PopupRgb(0xD5C4A1), PopupRgb(0x3C3836),
                PopupRgb(0x665C54), PopupRgb(0xD5C4A1), PopupRgb(0x9D0006)};
    if (theme == L"tokyo-night-day")
        return {PopupRgb(0xE1E2E7), PopupRgb(0xC4C8DA), PopupRgb(0x343B58),
                PopupRgb(0x61709A), PopupRgb(0xC4C8DA), PopupRgb(0x2959AA)};
    if (theme == L"dracula")
        return {PopupRgb(0x282A36), PopupRgb(0x44475A), PopupRgb(0xF8F8F2),
                PopupRgb(0xBFBFD0), PopupRgb(0x44475A), PopupRgb(0xBD93F9)};
    if (theme == L"nord")
        return {PopupRgb(0x2E3440), PopupRgb(0x4C566A), PopupRgb(0xECEFF4),
                PopupRgb(0xD8DEE9), PopupRgb(0x4C566A), PopupRgb(0x88C0D0)};
    if (theme == L"gruvbox")
        return {PopupRgb(0x282828), PopupRgb(0x504945), PopupRgb(0xEBDBB2),
                PopupRgb(0xA89984), PopupRgb(0x504945), PopupRgb(0xFABD2F)};
    if (theme == L"tokyo-night")
        return {PopupRgb(0x1A1B26), PopupRgb(0x414868), PopupRgb(0xC0CAF5),
                PopupRgb(0xA9B1D6), PopupRgb(0x414868), PopupRgb(0x7AA2F7)};
    if (theme == L"solarized-dark")
        return {PopupRgb(0x002B36), PopupRgb(0x586E75), PopupRgb(0x93A1A1),
                PopupRgb(0x839496), PopupRgb(0x586E75), PopupRgb(0xB58900)};
    if (theme == L"solarized-light")
        return {PopupRgb(0xFDF6E3), PopupRgb(0xEEE8D5), PopupRgb(0x586E75),
                PopupRgb(0x657B83), PopupRgb(0x93A1A1), PopupRgb(0x268BD2)};
    if (theme == L"rose-pine")
        return {PopupRgb(0x191724), PopupRgb(0x403B50), PopupRgb(0xE0DEF4),
                PopupRgb(0x908CAA), PopupRgb(0x403B50), PopupRgb(0xF6C177)};
    if (theme == L"everforest")
        return {PopupRgb(0x2D353B), PopupRgb(0x475258), PopupRgb(0xD3C6AA),
                PopupRgb(0x9DA9A0), PopupRgb(0x475258), PopupRgb(0xDBBC7F)};
    if (theme == L"synthwave-84")
        return {PopupRgb(kSynthWave.background), PopupRgb(kSynthWave.primary), PopupRgb(kSynthWave.text),
                PopupRgb(kSynthWave.muted),      PopupRgb(kSynthWave.surface), PopupRgb(kSynthWave.secondary)};
    if (theme == L"flexoki")
        return {PopupRgb(0xFFFCF0), PopupRgb(0xDAD8CE), PopupRgb(0x100F0F),
                PopupRgb(0x6F6E69), PopupRgb(0xDAD8CE), PopupRgb(0x205EA6)};
    if (theme == L"kanagawa")
        return {PopupRgb(0x1F1F28), PopupRgb(0x54546D), PopupRgb(0xDCD7BA),
                PopupRgb(0xC8C093), PopupRgb(0x54546D), PopupRgb(0xE6C384)};
    if (theme == L"ayu")
        return {PopupRgb(0x0B0F14), PopupRgb(0x39424C), PopupRgb(0xE6E1CF),
                PopupRgb(0xA6A39B), PopupRgb(0x39424C), PopupRgb(0x59C2FF)};
    if (theme == L"one-dark")
        return {PopupRgb(0x282C34), PopupRgb(0x4B5263), PopupRgb(0xABB2BF),
                PopupRgb(0x9DA5B4), PopupRgb(0x4B5263), PopupRgb(0x98C379)};
    // The popup is a taskbar flyout: follow Windows/taskbar mode, not app mode.
    if (WindowsSystemLightMode())
        return {PopupRgb(0xFAFAFA), PopupRgb(0xD1D1D1), PopupRgb(0x202020),
                PopupRgb(0x666666), PopupRgb(0xD1D1D1), WindowsAccentColor()};
    return {PopupRgb(0x202020), PopupRgb(0x505050), PopupRgb(0xF4F4F4),
            PopupRgb(0xB8B8B8), PopupRgb(0x505050), WindowsAccentColor()};
}
// Cached popup palette. Only the taskbar UI thread accesses this state.
// Explicit invalidation handles settings changes and Windows mode/accent changes.
static bool g_popupPaletteValid = false;
static PopupColors g_popupPaletteCached{};
static COLORREF g_popupNextAccentCached = CLR_INVALID;
static COLORREF g_popupNextTextCached = CLR_INVALID;
static COLORREF g_popupMosqueColor, g_popupHijriColor, g_popupIqamahColor, g_popupNextBorderColor;
static COLORREF g_popupIconColor = CLR_INVALID;
static void InvalidatePopupPaletteCache()
{
    g_popupPaletteValid = false;
}
static PopupColors PopupThemeUncached()
{
    auto colors = PopupThemeBase(EffectiveTheme());
    colors.bg = OverridePopupColor(L"ThemeColorOverrides.Popup.Background", colors.bg);
    colors.border = OverridePopupColor(L"ThemeColorOverrides.Popup.Border", colors.border);
    colors.text = OverridePopupColor(L"ThemeColorOverrides.Popup.Text", colors.text);
    colors.muted = OverridePopupColor(L"ThemeColorOverrides.Popup.Muted", colors.muted);
    colors.rule = OverridePopupColor(L"ThemeColorOverrides.Popup.Rule", colors.rule);
    colors.footer = OverridePopupColor(L"ThemeColorOverrides.Popup.Footer", colors.footer);
    return colors;
}
static void EnsurePopupPaletteCache()
{
    if (g_popupPaletteValid)
        return;
    g_popupPaletteCached = PopupThemeUncached();
    g_popupNextAccentCached = OverridePopupColor(L"ThemeColorOverrides.Popup.NextPrayerBackground",
                                                 EffectiveTheme() == L"synthwave-84" ? PopupRgb(kSynthWave.primary)
                                                                                     : g_popupPaletteCached.footer);
    unsigned int nextTextRgb = 0;
    g_popupNextTextCached = TryThemeOverride(L"ThemeColorOverrides.Popup.NextPrayerText", nextTextRgb)
                                ? RGB((nextTextRgb >> 16) & 0xFF, (nextTextRgb >> 8) & 0xFF, nextTextRgb & 0xFF)
                                : CLR_INVALID;
    g_popupMosqueColor = OverridePopupColor(L"ThemeColorOverrides.Popup.MosqueName", g_popupPaletteCached.text);
    g_popupHijriColor = OverridePopupColor(L"ThemeColorOverrides.Popup.HijriDate", g_popupPaletteCached.muted);
    g_popupIqamahColor = OverridePopupColor(L"ThemeColorOverrides.Popup.Iqamah", g_popupPaletteCached.muted);
    g_popupNextBorderColor = OverridePopupColor(L"ThemeColorOverrides.Popup.NextPrayerBorder", g_popupNextAccentCached);
    unsigned iconRgb;
    g_popupIconColor = TryThemeOverride(L"ThemeColorOverrides.Popup.Icon", iconRgb)
                           ? RGB((iconRgb >> 16) & 255, (iconRgb >> 8) & 255, iconRgb & 255)
                           : CLR_INVALID;
    g_popupPaletteValid = true;
}
static PopupColors PopupTheme()
{
    EnsurePopupPaletteCache();
    return g_popupPaletteCached;
}
// Use the existing per-pixel alpha renderer for translucent Solid and genuine
// Transparent. Foreground text and decorative elements remain visible.
// Multiplies the existing popup material alpha during Fade / Scale & Fade.
static double g_popupFrameOpacity = 1.0;

static bool PopupUsesLayeredAlpha()
{
    return (PopupMaterial() == L"solid" || PopupMaterial() == L"transparent") && PopupOpacity() < 100;
}

static void ConfigurePopupAlpha(HWND hwnd)
{
    const bool layered = PopupUsesLayeredAlpha();
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    const LONG_PTR wanted = layered ? (style | WS_EX_LAYERED) : (style & ~WS_EX_LAYERED);
    if (style != wanted)
    {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, wanted);
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

// Popup backdrop uses the dynamically resolved Windows accent API.
// Keep the GDI foreground rendering path independent of composition support.
struct MawaqitAccentPolicy
{
    int state;
    int flags;
    DWORD gradientColor;
    int animationId;
};
struct MawaqitWindowCompositionAttributeData
{
    int attribute;
    PVOID data;
    SIZE_T size;
};
static void ConfigurePopupComposition(HWND hwnd)
{
    if (!hwnd)
        return;
    using SetComposition = BOOL(WINAPI *)(HWND, MawaqitWindowCompositionAttributeData *);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    auto setComposition =
        user32 ? reinterpret_cast<SetComposition>(GetProcAddress(user32, "SetWindowCompositionAttribute")) : nullptr;
    if (!setComposition)
    {
        Wh_Log(L"[Mawaqit][PopupBackdrop] Composition API unavailable; using GDI popup rendering");
        return;
    }
    // ACCENT_DISABLED=0, BLURBEHIND=3, ACRYLICBLURBEHIND=4.
    // Gradient is AABBGGRR (alpha is the high byte).
    const bool blur = PopupMaterial() == L"blur";
    const bool acrylic = PopupMaterial() == L"acrylic";
    MawaqitAccentPolicy policy{};
    policy.state = blur ? 3 : acrylic ? 4 : 0;
    // Match Wallpaper Switcher's Acrylic: alpha 192 and the theme surface
    // color. PopupTheme already applies the user's background override.
    // COLORREF is BBGGRR, matching the lower bytes of the accent gradient.
    policy.gradientColor = acrylic ? (0xC0000000u | (PopupTheme().bg & 0x00FFFFFFu))
                                   : blur ? 0x60272020u : 0;
    unsigned tintRgb = 0;
    if (blur && TryThemeOverride(L"ThemeColorOverrides.Popup.Background", tintRgb))
    {
        // ACCENT_POLICY expects AABBGGRR, not AARRGGBB. Preserve each
        // material's existing alpha while overriding only the tint RGB.
        policy.gradientColor = (policy.gradientColor & 0xFF000000u) | ((tintRgb & 0xFFu) << 16) |
                               (tintRgb & 0x00FF00u) | ((tintRgb >> 16) & 0xFFu);
    }
    // The high byte controls tint strength; preserve the original appearance
    // whenever opacity inherits the pill's setting.
    if (policy.state != 0 && g_popupBackgroundOpacity >= 0)
    {
        const DWORD baseAlpha = (policy.gradientColor >> 24) & 0xFFu;
        const DWORD alpha = (baseAlpha * static_cast<DWORD>(PopupOpacity()) + 50u) / 100u;
        policy.gradientColor = (policy.gradientColor & 0x00FFFFFFu) | (alpha << 24);
    }
    MawaqitWindowCompositionAttributeData data{19, &policy, sizeof(policy)};
    SetLastError(0);
    const BOOL ok = setComposition(hwnd, &data);
    if (!ok)
        Wh_Log(L"[Mawaqit][PopupBackdrop] Composition rejected style=%ls accent=%d "
               L"error=%lu; retaining GDI popup rendering",
               PopupMaterial().c_str(), policy.state, GetLastError());
    else
        Wh_Log(L"[Mawaqit][PopupBackdrop] style=%ls accent=%d "
               L"gradient=0x%08lX; GDI foreground retained",
               PopupMaterial().c_str(), policy.state, static_cast<unsigned long>(policy.gradientColor));
}

// DWM accent backdrops use Windows' standard rounded-corner geometry.
// Blur and Acrylic use Windows backdrop corners; transparent uses the
// configurable radius and the same GDI geometry as Solid.
static int PopupRadiusDip()
{
    return (PopupMaterial() == L"blur" || PopupMaterial() == L"acrylic") ? 8 : std::max(0, g_cornerRadius);
}

static void ConfigurePopupDwmCorners(HWND hwnd)
{
    if (!hwnd || (PopupMaterial() != L"blur" && PopupMaterial() != L"acrylic"))
        return;
    HMODULE dwm = LoadLibraryW(L"dwmapi.dll");
    if (!dwm)
        return;
    using DwmSetAttribute = HRESULT(WINAPI *)(HWND, DWORD, LPCVOID, DWORD);
    auto setAttribute = reinterpret_cast<DwmSetAttribute>(GetProcAddress(dwm, "DwmSetWindowAttribute"));
    if (setAttribute)
    {
        constexpr DWORD kCornerPreferenceAttribute = 33;
        constexpr DWORD kRound = 2;      // DWMWCP_ROUND
        constexpr DWORD kDoNotRound = 1; // DWMWCP_DONOTROUND
        const DWORD preference =
            g_popupLayout == L"attached" && g_popupAttachedCorners != L"rounded" ? kDoNotRound : kRound;
        const HRESULT hr = setAttribute(hwnd, kCornerPreferenceAttribute, &preference, sizeof(preference));
        if (FAILED(hr))
            Wh_Log(L"[Mawaqit][Popup] DWM rounding failed: 0x%08lX", static_cast<unsigned long>(hr));
    }
    FreeLibrary(dwm);
}

static int PopupCornerRadiusPx(int width, int height, UINT dpi)
{
    const int scaled = MulDiv(PopupRadiusDip() * g_popupScale, static_cast<int>(dpi ? dpi : 96), 9600);
    return std::clamp(scaled, 0, std::min(width, height) / 2);
}

// Typography controls the GDI text size. Grow the logical layout only as
// needed for larger text; icons, borders and outer padding keep their size.
// ScalePercent remains a separate zoom applied to the final viewport.
static int PopupTextGrowth()
{
    return std::max(0, g_popupFontSize - 15);
}

static int PopupLogicalWidth()
{
    // Reserve additional room for the AM/PM suffix in the schedule columns.
    // Both the font size and the final popup zoom/DPI scaling are respected.
    const int suffixWidth = g_use12HourTime && g_showAmPm ? g_popupFontSize * 3 : 0;
    const int footerWidth = g_footerCountdownFormat == FooterCountdownFormat::FullWords ? 28 : 0;
    return 270 + PopupTextGrowth() * 14 + suffixWidth + footerWidth +
           (g_prayerNotifications ? kBellColumn : 0);
}

static int PopupRowPitch()
{
    return 32 + PopupTextGrowth();
}

// The heading follows the popup base size with a 20% emphasis, capped
// before the independent popup scale and monitor DPI are applied.
static int PopupMosqueFontSize()
{
    return std::min(26, MulDiv(g_popupFontSize, 120, 100));
}

// Measure the mosque name with the same GDI font and width used for painting.
// Bound extreme names to five lines so a malformed title cannot consume the screen.
static int PopupMosqueNameHeight()
{
    HDC dc = GetDC(nullptr);
    if (!dc)
        return std::max(20, PopupMosqueFontSize() + 2);
    HFONT font = CreateFontW(-PopupMosqueFontSize(), 0, 0, 0, g_popupFontWeight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    HGDIOBJ oldFont = font ? SelectObject(dc, font) : nullptr;
    TEXTMETRICW metrics{};
    GetTextMetricsW(dc, &metrics);
    const int lineHeight = std::max(1, static_cast<int>(metrics.tmHeight + metrics.tmExternalLeading));
    RECT bounds{0, 0, PopupLogicalWidth() - 28, 0};
    DrawTextW(dc, g_mosqueName.c_str(), -1, &bounds, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
    if (font)
    {
        SelectObject(dc, oldFont);
        DeleteObject(font);
    }
    ReleaseDC(nullptr, dc);
    return std::clamp(static_cast<int>(bounds.bottom - bounds.top), lineHeight, lineHeight * 5);
}

struct PopupGeometry
{
    int nameHeight;
    int hijriTop;
    int dateTop;
    int topRule;
    int firstRow;
    int bottomRule;
    int height;
};

static long long g_popupCalendarDay{};

static std::wstring PopupHijriMode()
{
    AcquireSRWLockShared(&g_settingsLock);
    auto mode = g_popupHijriMode;
    ReleaseSRWLockShared(&g_settingsLock);
    return mode;
}

static std::wstring PopupHijriDate(const SYSTEMTIME &date)
{
    const auto mode = PopupHijriMode();
    if (!g_hasHijriMetadata || mode == L"off") return {};
    auto hijri = HijriForDate(date, g_mosqueHijriAdjustment);
    return mode == L"numeric" ? std::move(hijri.second) : std::move(hijri.first);
}

static std::wstring FormatFooterDuration(int totalSeconds, FooterCountdownFormat format)
{
    const int hours = totalSeconds / 3600;
    const int minutes = (totalSeconds / 60) % 60;
    const int seconds = totalSeconds % 60;
    if (format == FooterCountdownFormat::Compact)
    {
        wchar_t value[32]{};
        swprintf(value, 32, L"%d:%02d:%02d", hours, minutes, seconds);
        return value;
    }
    const bool full = format == FooterCountdownFormat::FullWords;
    std::vector<std::wstring> units;
    auto append = [&](int count, PCWSTR abbreviation, PCWSTR singular) {
        auto value = std::to_wstring(count);
        if (full)
        {
            value += L" ";
            const auto plural = std::wstring(singular) + L"s";
            value += localization::Text(count == 1 ? std::wstring(singular) : plural);
        }
        else value += localization::Text(abbreviation);
        units.push_back(std::move(value));
    };
    if (hours) append(hours, L"h", L"hour");
    if (minutes) append(minutes, L"m", L"minute");
    if (seconds || units.empty()) append(seconds, L"s", L"second");
    std::wstring value = units.front();
    for (size_t i = 1; i < units.size(); ++i)
        value += (full ? (i + 1 == units.size() ? localization::Text(L" and ") : L", ") : L" ") + units[i];
    return value;
}

static int PopupFooterExtraHeight()
{
    return g_footerCountdownFormat == FooterCountdownFormat::FullWords ? 20 + PopupTextGrowth() : 0;
}

static PopupGeometry GetPopupGeometry()
{
    const int growth = PopupTextGrowth();
    const int rowHeight = PopupRowPitch();
    constexpr int scheduleBottomGap = 8;
    const int footerHeight = 42 + growth + PopupFooterExtraHeight();
    PopupGeometry layout{};
    layout.nameHeight = PopupMosqueNameHeight();
    layout.hijriTop = 12 + layout.nameHeight + 4;
    layout.dateTop = layout.hijriTop + (PopupHijriMode() == L"off" ? 0 : 22 + growth);
    layout.topRule = layout.dateTop + 29 + growth;
    layout.firstRow = layout.topRule + 12;
    const int optionalRows = g_showFajrWindowCountdown ? 1 +
        (g_imsakMinute >= 0 || g_yesterdayImsak >= 0 || g_tomorrowImsak >= 0 ? 1 : 0) : 0;
    layout.bottomRule = layout.firstRow + (5 + optionalRows) * rowHeight + scheduleBottomGap;
    layout.height = layout.bottomRule + footerHeight;
    return layout;
}

static int PopupLogicalHeight()
{
    return GetPopupGeometry().height;
}

static bool g_popupSettingsHovered = false;
static int g_popupDayHovered = 0;
static constexpr int kFooterActionsHeight = 42;
static constexpr UINT_PTR kFooterActionsTimer = 4;
static int g_footerActionsVisible = 0;
static int g_footerActionHovered = 0;
static int g_footerKeyboardFocus = -1; // 0: chevron, 1: settings, 2: refresh
static ULONGLONG g_footerLastInside = 0;
static ULONGLONG g_footerLastFrame = 0;
static HWND g_footerTooltip{};
static bool RequestPrayerTimesRefresh();

static int PopupDisplayedLogicalHeight()
{
    return PopupLogicalHeight() + g_footerActionsVisible;
}

static RECT FooterActionRect(int action)
{
    const int center = PopupLogicalWidth() / 2;
    const int left = center + (action == 1 ? -46 : 4);
    const int top = PopupLogicalHeight() + 5;
    return RECT{left, top, left + 42, top + 32};
}

static RECT PopupSettingsRect()
{
    const int top = GetPopupGeometry().bottomRule + 8;
    const int right = PopupLogicalWidth() - 12;
    return RECT{right - 26, top, right, top + 24 + PopupTextGrowth()};
}

static RECT PopupDayButton(const PopupGeometry &layout, int direction)
{
    const int width = PopupLogicalWidth();
    const int left = width - (direction < 0 ? 68 : 40);
    return RECT{left, layout.dateTop, left + 28, layout.dateTop + 26 + PopupTextGrowth()};
}

static bool PopupDayEnabled(int direction, long long today)
{
    const auto selected = std::clamp(g_popupCalendarDay ? g_popupCalendarDay : today, today - 1, today + 1);
    return direction < 0 ? selected > today - 1 : selected < today + 1;
}

static bool PopupRectHit(HWND hwnd, LPARAM position, const RECT &button)
{
    RECT client{};
    GetClientRect(hwnd, &client);
    if (client.right <= 0 || client.bottom <= 0) return false;
    const POINT logical{
        MulDiv(static_cast<short>(LOWORD(position)), PopupLogicalWidth(), client.right),
        MulDiv(static_cast<short>(HIWORD(position)), PopupDisplayedLogicalHeight(), client.bottom)};
    return PtInRect(&button, logical) != FALSE;
}

// One bit per prayer, keyed by local civil date. Taskbar UI thread only.
using PrayerMarks = std::map<long long, unsigned>;
static PrayerMarks g_prayerMarks;
static long long g_prayerMarksDay{};
static int g_popupPrayerHovered = -1;
static bool PopupMotionAllowed();
static constexpr UINT_PTR kPrayerIconTimer = 3;
struct PrayerIconMotion
{
    double progress{};
    ULONGLONG updated{};
    bool towardCheckbox{};
};
static PrayerIconMotion g_prayerIconMotion[5]{};
static bool g_prayerIconTimerRunning{};

static void ResetPrayerIconMotion(HWND hwnd)
{
    if (hwnd && g_prayerIconTimerRunning) KillTimer(hwnd, kPrayerIconTimer);
    g_prayerIconTimerRunning = false;
    for (auto &icon : g_prayerIconMotion) icon = {};
}

static double AdvancePrayerIcon(int index, bool checkbox, ULONGLONG now, bool &animating)
{
    auto &motion = g_prayerIconMotion[index];
    const double target = checkbox ? 1.0 : 0.0;
    if (motion.progress == target)
    {
        motion.towardCheckbox = checkbox;
        motion.updated = now;
        return target;
    }
    if (!PopupMotionAllowed())
    {
        motion = {target, now, checkbox};
        return target;
    }
    if (motion.towardCheckbox == checkbox)
    {
        const double step = (now - motion.updated) / 140.0;
        motion.progress = std::clamp(motion.progress + (checkbox ? step : -step), 0.0, 1.0);
    }
    motion.towardCheckbox = checkbox;
    motion.updated = now;
    animating = animating || motion.progress != target;
    return motion.progress;
}

static std::wstring PrayerMarksPath()
{
    auto dir = CacheDir();
    return dir.empty() ? L"" : dir + L"\\prayer-tracker-v1.txt";
}

static bool SavePrayerMarks(const PrayerMarks &marks)
{
    const auto path = PrayerMarksPath();
    if (path.empty()) return false;
    const auto dir = path.substr(0, path.find_last_of(L'\\'));
    if (!CreateDirectoryW(dir.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS)
        return false;
    const auto temp = path + L".tmp";
    std::ofstream out(temp.c_str(), std::ios::binary | std::ios::trunc);
    for (const auto &[day, mask] : marks)
        if (mask) out << day << ' ' << mask << '\n';
    out.close();
    if (out && MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return true;
    DeleteFileW(temp.c_str());
    Wh_Log(L"[Mawaqit][Tracker] Could not save local prayer marks");
    return false;
}

static void RefreshPrayerMarks(long long today)
{
    if (!today || today == g_prayerMarksDay) return;
    if (!g_prayerMarksDay)
    {
        const auto path = PrayerMarksPath();
        std::ifstream in(path.c_str(), std::ios::binary);
        long long day{};
        unsigned mask{};
        while (in >> day >> mask)
            if (mask && mask <= 31) g_prayerMarks[day] = mask;
    }
    g_prayerMarksDay = today;
    const auto removed = std::erase_if(g_prayerMarks, [today](const auto &entry) {
        return entry.first < today - 1 || entry.first > today;
    });
    if (removed) SavePrayerMarks(g_prayerMarks);
}

static unsigned PrayerMarksForDay(long long day)
{
    const auto marks = g_prayerMarks.find(day);
    return marks == g_prayerMarks.end() ? 0u : marks->second;
}

static bool PrayerCanBeMarked(long long day, long long today, int nowMinute, int prayerMinute)
{
    return day == today - 1 || (day == today && nowMinute >= prayerMinute);
}

// Highlight only the most recent prayer to start. Checking it clears the
// reminder; it should not bring back a reminder for an earlier prayer.
static int RecentUncheckedPrayer(const std::vector<Prayer> &prayers, int nowMinute, unsigned marks)
{
    if (g_passedReminderMinutes <= 0) return -1;
    int recent = -1;
    int mostRecentStart = -1;
    for (int i = 0; i < static_cast<int>(prayers.size()) && i < 5; ++i)
    {
        const int start = prayers[i].minute;
        if (start <= nowMinute && start >= mostRecentStart)
        {
            recent = i;
            mostRecentStart = start;
        }
    }
    if (recent < 0 || (marks & (1u << recent))) return -1;
    const int nextAdhan = recent + 1 < static_cast<int>(prayers.size()) ? prayers[recent + 1].minute : 1440;
    const int nowEnd = PrayerNowEndMinute(prayers[recent], nextAdhan);
    return nowMinute >= nowEnd && nowMinute - nowEnd < g_passedReminderMinutes ? recent : -1;
}

static int PrayerTrackerHit(HWND hwnd, LPARAM position, bool iconOnly)
{
    if (!g_prayerTrackerEnabled) return -1;
    const auto layout = GetPopupGeometry();
    const auto offset = g_popupCalendarDay - g_scheduleCalendarDay;
    const int imsak = offset == -1 ? g_yesterdayImsak : offset == 0 ? g_imsakMinute :
                      offset == 1 ? g_tomorrowImsak : -1;
    const int first = layout.firstRow + (g_showFajrWindowCountdown && imsak >= 0 ? PopupRowPitch() : 0);
    for (int i = 0; i < 5; ++i)
    {
        const int row = i + (g_showFajrWindowCountdown && i > 0 ? 1 : 0);
        const int y = first + row * PopupRowPitch();
        const RECT hit{12, y - 2, iconOnly ? 47 : PopupLogicalWidth() - 12, y + PopupRowPitch() - 2};
        if (PopupRectHit(hwnd, position, hit)) return i;
    }
    return -1;
}

static RECT PrayerBellRect(int prayer)
{
    if (!g_prayerNotifications || prayer < 0 || prayer >= 5) return {};
    const auto offset = g_popupCalendarDay - g_scheduleCalendarDay;
    const int imsak = offset == -1 ? g_yesterdayImsak : offset == 0 ? g_imsakMinute :
                      offset == 1 ? g_tomorrowImsak : -1;
    const int row = prayer + (g_showFajrWindowCountdown && prayer > 0 ? 1 : 0) +
                    (g_showFajrWindowCountdown && imsak >= 0 ? 1 : 0);
    const int y = GetPopupGeometry().firstRow + row * PopupRowPitch();
    const int right = PopupLogicalWidth() - 12;
    return {right - kBellColumn, y - 2, right, y + PopupRowPitch() - 2};
}

static int PrayerBellAt(HWND hwnd, LPARAM position)
{
    if (!g_prayerNotifications) return -1;
    for (int i = 0; i < 5; ++i)
        if (PopupRectHit(hwnd, position, PrayerBellRect(i))) return i;
    return -1;
}

static bool TogglePrayerMark(int index)
{
    if (!g_prayerTrackerEnabled || index < 0 || index >= 5) return false;
    SYSTEMTIME now{};
    GetLocalTime(&now);
    const auto today = CalendarDay(now);
    const auto day = g_popupCalendarDay;
    const auto offset = day - g_scheduleCalendarDay;
    const auto *prayers = offset == -1 ? &g_yesterday : offset == 0 ? &g_today :
                          offset == 1 ? &g_tomorrow : nullptr;
    if (!prayers || index >= static_cast<int>(prayers->size()) ||
        !PrayerCanBeMarked(day, today, now.wHour * 60 + now.wMinute, (*prayers)[index].minute))
        return false;
    RefreshPrayerMarks(today);
    auto next = g_prayerMarks;
    auto &mask = next[day];
    mask ^= 1u << index;
    if (!mask) next.erase(day);
    if (!SavePrayerMarks(next)) return false;
    g_prayerMarks.swap(next);
    return true;
}

static bool PopupSettingsHit(HWND hwnd, LPARAM position)
{
    return PopupRectHit(hwnd, position, PopupSettingsRect());
}

// The preview uses the same inset 24-unit artwork in the pill and popup.
struct IconPoint {
    int x, y;
};
template <typename Stroke>
static bool PreviewCelestial(int prayer, Stroke stroke)
{
    switch (prayer)
    {
    case 0:
        stroke({{3,18},{21,18}});
        stroke({{7,15},{5,13}});
        stroke({{12,14},{12,10}});
        stroke({{17,15},{19,13}});
        break;
    case 5:
        stroke({{3,18},{21,18}});
        stroke({{7,18},{8,15},{10,13},{14,13},{16,15},{17,18}});
        stroke({{12,6},{12,9}});
        stroke({{5,10},{7,12}});
        stroke({{19,10},{17,12}});
        break;
    case 1:
        stroke({{12,7},{16,8},{17,12},{16,16},{12,17},{8,16},{7,12},{8,8},{12,7}});
        stroke({{12,2},{12,4}});
        stroke({{12,20},{12,22}});
        stroke({{2,12},{4,12}});
        stroke({{20,12},{22,12}});
        stroke({{5,5},{6,6}});
        stroke({{18,18},{19,19}});
        stroke({{5,19},{6,18}});
        stroke({{18,6},{19,5}});
        break;
    case 2:
        stroke({{3,18},{21,18}});
        stroke({{6,15},{6,12},{8,10},{11,10},{13,12},{13,15}});
        stroke({{10,15},{17,15}});
        stroke({{13,12},{19,12}});
        break;
    case 3:
        stroke({{3,13},{21,13}});
        stroke({{7,13},{8,10},{10,8},{14,8},{16,10},{17,13}});
        stroke({{6,17},{18,17}});
        stroke({{9,21},{15,21}});
        break;
    default:
        return false; // Keep the existing starless Isha crescent.
    }
    return true;
}

// Lucide icon geometry (24x24, round caps/joins, 2-unit stroke).
// Render with antialiased GDI+ at the popup's actual device-pixel size rather
// than rounding every SVG coordinate to a tiny integer GDI pixel.
// Source: https://lucide.dev/icons/{sunrise,sun,sun-dim,sunset,moon} (ISC).
static void DrawPopupPrayerIcon(HDC dc, int prayerIndex, int left, int top, COLORREF color,
                                double scale = 1.0)
{
    using namespace Gdiplus;
    if (!EnsureGdiplusStarted())
        return;
    // The popup uses MM_ANISOTROPIC: convert logical icon bounds to device
    // pixels explicitly so GDI+ does not apply a second viewport transform.
    // Optical alignment with the prayer text: leave balanced space above and
    // below the icon, including inside the next-prayer highlight. Apply before
    // LPtoDP so the correction follows popup zoom and monitor DPI.
    ++top;
    POINT bounds[] = {{left, top}, {left + 20, top + 20}};
    LPtoDP(dc, bounds, 2);
    const REAL w = static_cast<REAL>(bounds[1].x - bounds[0].x);
    const REAL h = static_cast<REAL>(bounds[1].y - bounds[0].y);
    if (w <= 0 || h <= 0)
        return;

    // GDI+ inherits the HDC's anisotropic mapping. The icon bounds above
    // are already converted to device pixels, so temporarily use MM_TEXT
    // to prevent applying the popup scale a second time (which displaced
    // icons increasingly at 150% and 200%). Restore the mapping afterwards.
    const int savedMapping = SaveDC(dc);
    SetMapMode(dc, MM_TEXT);
    {
        Graphics graphics(dc);
        graphics.SetSmoothingMode(SmoothingModeAntiAlias);
        graphics.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        graphics.TranslateTransform(bounds[0].x + static_cast<REAL>(w * (1.0 - scale) / 2.0),
                                    bounds[0].y + static_cast<REAL>(h * (1.0 - scale) / 2.0));
        graphics.ScaleTransform(static_cast<REAL>(w * scale / 24.0), static_cast<REAL>(h * scale / 24.0));
        Pen pen(Color(255, GetRValue(color), GetGValue(color), GetBValue(color)), 2.0f);
        pen.SetStartCap(LineCapRound);
        pen.SetEndCap(LineCapRound);
        pen.SetLineJoin(LineJoinRound);

        auto line = [&](REAL x1, REAL y1, REAL x2, REAL y2) {
            graphics.DrawLine(&pen, x1, y1, x2, y2);
        };
        auto sun = [&]() {
            graphics.DrawEllipse(&pen, 8.0f, 8.0f, 8.0f, 8.0f);
        };
        if (g_popupPrayerIconStyle == L"celestial" && PreviewCelestial(prayerIndex,
            [&](std::initializer_list<IconPoint> points) {
                PointF path[16];
                int count = 0;
                for (auto point : points)
                    path[count++] = PointF(static_cast<REAL>(point.x), static_cast<REAL>(point.y));
                graphics.DrawLines(&pen, path, count);
            })) {}
        else if (prayerIndex == 0 || prayerIndex == 3)
        {
            // Original Lucide sunrise / sunset: arrow above a semicircle,
            // horizontal horizon, and four rays. Arrow direction distinguishes them.
            line(12, 2, 12, 10);
            line(4.93f, 10.93f, 6.34f, 12.34f);
            line(2, 18, 4, 18);
            line(20, 18, 22, 18);
            line(19.07f, 10.93f, 17.66f, 12.34f);
            line(22, 22, 2, 22);
            if (prayerIndex == 0)
            {
                line(8, 6, 12, 2);
                line(12, 2, 16, 6);
            }
            else
            {
                line(8, 6, 12, 10);
                line(12, 10, 16, 6);
            }
            graphics.DrawArc(&pen, 8.0f, 14.0f, 8.0f, 8.0f, 180.0f, 180.0f);
        }
        else if (prayerIndex == 5)
        {
            // Shuruq: sun at the horizon, using the existing Fajr silhouette
            // without its upward arrow. Keep the short vertical ray close to
            // the top of the rising sun, with a small visible gap.
            line(12, 8, 12, 10);
            line(4.93f, 10.93f, 6.34f, 12.34f);
            line(2, 18, 4, 18);
            line(20, 18, 22, 18);
            line(19.07f, 10.93f, 17.66f, 12.34f);
            line(22, 22, 2, 22);
            graphics.DrawArc(&pen, 8.0f, 14.0f, 8.0f, 8.0f, 180.0f, 180.0f);
        }
        else if (prayerIndex == 1)
        {
            // Lucide sun: centered disc and eight evenly spaced rays.
            sun();
            line(12, 2, 12, 4);
            line(12, 20, 12, 22);
            line(4.93f, 4.93f, 6.34f, 6.34f);
            line(17.66f, 17.66f, 19.07f, 19.07f);
            line(2, 12, 4, 12);
            line(20, 12, 22, 12);
            line(6.34f, 17.66f, 4.93f, 19.07f);
            line(19.07f, 4.93f, 17.66f, 6.34f);
        }
        else if (prayerIndex == 2)
        {
            // Lucide sun-dim: disc with short rays and a quieter silhouette.
            sun();
            line(12, 4, 12, 2);
            line(12, 22, 12, 20);
            line(4.93f, 4.93f, 6.34f, 6.34f);
            line(17.66f, 17.66f, 19.07f, 19.07f);
            line(2, 12, 4, 12);
            line(20, 12, 22, 12);
            line(6.34f, 17.66f, 4.93f, 19.07f);
            line(19.07f, 4.93f, 17.66f, 6.34f);
        }
        else if (prayerIndex == 4)
        {
            // Lucide moon: one continuous crescent outline (not two nested moons).
            GraphicsPath crescent;
            crescent.StartFigure();
            crescent.AddBezier(20.985f, 12.486f, 19.2f, 18.0f, 16.0f, 21.0f, 11.514f, 21.0f);
            crescent.AddBezier(11.514f, 21.0f, 6.25f, 21.0f, 3.0f, 17.25f, 3.0f, 12.0f);
            crescent.AddBezier(3.0f, 12.0f, 3.0f, 7.514f, 6.0f, 4.3f, 11.514f, 3.015f);
            crescent.AddBezier(11.514f, 3.015f, 9.2f, 5.6f, 9.0f, 8.0f, 9.0f, 9.0f);
            crescent.AddBezier(9.0f, 9.0f, 9.0f, 12.5f, 11.5f, 15.0f, 15.0f, 15.0f);
            crescent.AddBezier(15.0f, 15.0f, 17.0f, 15.0f, 19.0f, 14.0f, 20.985f, 12.486f);
            graphics.DrawPath(&pen, &crescent);
        }
    } // Destroy Graphics before restoring the HDC mapping.
    RestoreDC(dc, savedMapping);
}

static void PaintPrayerPopup(HWND hwnd)
{
    PAINTSTRUCT ps{};
    HDC dc = BeginPaint(hwnd, &ps);
    if (!dc)
        return;
    // Render the popup into an off-screen GDI bitmap first.
    // Opaque styles use the original GDI rendering path; translucent Solid
    // uses a 32-bit DIB to supply per-pixel alpha to UpdateLayeredWindow.
    RECT pixelClient{};
    GetClientRect(hwnd, &pixelClient);
    const int pixelWidth = pixelClient.right - pixelClient.left;
    const int pixelHeight = pixelClient.bottom - pixelClient.top;
    if (pixelWidth <= 0 || pixelHeight <= 0)
    {
        EndPaint(hwnd, &ps);
        return;
    }
    const bool layered = PopupUsesLayeredAlpha();
    HDC bufferDc = CreateCompatibleDC(dc);
    HBITMAP bitmap = nullptr;
    void *dibPixels = nullptr;
    if (bufferDc && layered)
    {
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = pixelWidth;
        bi.bmiHeader.biHeight = -pixelHeight; // top-down BGRA
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        bitmap = CreateDIBSection(bufferDc, &bi, DIB_RGB_COLORS, &dibPixels, nullptr, 0);
    }
    else if (bufferDc)
        bitmap = CreateCompatibleBitmap(dc, pixelWidth, pixelHeight);
    if (!bufferDc || !bitmap)
    {
        if (bitmap)
            DeleteObject(bitmap);
        if (bufferDc)
            DeleteDC(bufferDc);
        Wh_Log(L"[Mawaqit][PopupAlpha] buffer allocation failed; using direct GDI");
        bufferDc = nullptr;
        bitmap = nullptr;
    }
    HGDIOBJ previousBitmap = bitmap ? SelectObject(bufferDc, bitmap) : nullptr;
    HDC renderDc = bufferDc ? bufferDc : dc;
    // Draw in the typography-aware logical coordinate space. The GDI
    // viewport applies the independent popup zoom and monitor DPI.
    RECT client{};
    GetClientRect(hwnd, &client);
    int savedDc = SaveDC(renderDc);
    SetMapMode(renderDc, MM_ANISOTROPIC);
    SetWindowExtEx(renderDc, PopupLogicalWidth(), PopupDisplayedLogicalHeight(), nullptr);
    SetViewportExtEx(renderDc, client.right - client.left, client.bottom - client.top, nullptr);
    RECT r{0, 0, PopupLogicalWidth(), PopupDisplayedLogicalHeight()};
    auto colors = PopupTheme();
    HBRUSH bg = CreateSolidBrush(colors.bg);
    FillRect(renderDc, &r, bg);
    DeleteObject(bg);
    // Draw the outline just INSIDE the clipped popup region. Drawing
    // on the outermost pixel row/column caused GDI's non-antialiased stroke
    // to be cut by SetWindowRgn, leaving uneven/square corner fragments.
    // Keep the geometry in the same logical viewport as the content.
    constexpr int borderInset = 1;
    const int logicalRadius = std::clamp(PopupRadiusDip(), 0, static_cast<int>(std::min(r.right, r.bottom) / 2));
    const bool attached = g_popupLayout == L"attached";
    const bool adaptive = attached && g_popupAttachedCorners == L"adaptive";
    const bool square = attached && g_popupAttachedCorners == L"square";
    const int innerRadius = square ? 0 : std::max(0, logicalRadius - borderInset);
    HPEN border = g_popupShowBorder ? CreatePen(PS_SOLID, 1, colors.border) : nullptr;
    if (border)
    {
        HGDIOBJ prevPen = SelectObject(renderDc, border);
        HGDIOBJ oldBrush = SelectObject(renderDc, GetStockObject(NULL_BRUSH));
        const int left = borderInset;
        const int top = borderInset;
        const int right = r.right - borderInset;
        const int bottom = r.bottom - borderInset;
        if (innerRadius == 0)
            Rectangle(renderDc, left, top, right, bottom);
        else if (adaptive)
        {
            // Draw the rounded outline only away from the taskbar-facing
            // edge, then draw a straight line on that edge.
            const int savedClip = SaveDC(renderDc);
            if (g_popupAttachedAtTop)
                IntersectClipRect(renderDc, 0, innerRadius + 1, r.right, r.bottom);
            else
                IntersectClipRect(renderDc, 0, 0, r.right, r.bottom - innerRadius - 1);
            RoundRect(renderDc, left, top, right, bottom, innerRadius * 2, innerRadius * 2);
            RestoreDC(renderDc, savedClip);
            MoveToEx(renderDc, left, g_popupAttachedAtTop ? top : bottom - 1, nullptr);
            LineTo(renderDc, right, g_popupAttachedAtTop ? top : bottom - 1);
            // Keep the side edges connected to the straight taskbar-facing edge.
            MoveToEx(renderDc, left, g_popupAttachedAtTop ? top : bottom - innerRadius, nullptr);
            LineTo(renderDc, left, g_popupAttachedAtTop ? top + innerRadius : bottom);
            MoveToEx(renderDc, right - 1, g_popupAttachedAtTop ? top : bottom - innerRadius, nullptr);
            LineTo(renderDc, right - 1, g_popupAttachedAtTop ? top + innerRadius : bottom);
        }
        else
            RoundRect(renderDc, left, top, right, bottom, innerRadius * 2, innerRadius * 2);
        SelectObject(renderDc, oldBrush);
        SelectObject(renderDc, prevPen);
        DeleteObject(border);
    }
    SetBkMode(renderDc, TRANSPARENT);
    // Rasterize glyphs at their final physical size with MM_TEXT. Scaled
    // anisotropic GDI text can lose smoothing at popup zoom / monitor DPI.
    // Layered alpha surfaces use grayscale edges to avoid ClearType fringes.
    const DWORD textQuality = layered ? ANTIALIASED_QUALITY : CLEARTYPE_QUALITY;
    auto makePopupFont = [&](int logicalSize, int weight) {
        const int pixels = std::max(1, MulDiv(logicalSize, pixelHeight, PopupDisplayedLogicalHeight()));
        return CreateFontW(-pixels, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                           OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, textQuality, DEFAULT_PITCH, L"Segoe UI");
    };
    HFONT font = makePopupFont(g_popupFontSize, g_popupFontWeight);
    HGDIOBJ oldFont = SelectObject(renderDc, font);
    HFONT boldFont = makePopupFont(g_popupFontSize, std::max(g_popupFontWeight, static_cast<int>(FW_BOLD)));
    HFONT headingFont = makePopupFont(PopupMosqueFontSize(), g_popupFontWeight);
    auto drawPopupText = [&](const std::wstring &value, RECT rect, COLORREF color, UINT flags) {
        POINT bounds[] = {{rect.left, rect.top}, {rect.right, rect.bottom}};
        if (!LPtoDP(renderDc, bounds, 2))
            return;
        RECT physical{bounds[0].x, bounds[0].y, bounds[1].x, bounds[1].y};
        const int textDc = SaveDC(renderDc);
        if (!textDc)
            return;
        SetMapMode(renderDc, MM_TEXT);
        if (g_popupTextShadow)
        {
            RECT shadowRect = physical;
            const int offset = std::max(1, MulDiv(1, pixelHeight, PopupDisplayedLogicalHeight()));
            OffsetRect(&shadowRect, offset, offset);
            SetTextColor(renderDc, RGB(0, 0, 0));
            DrawTextW(renderDc, value.c_str(), -1, &shadowRect, flags);
        }
        SetTextColor(renderDc, color);
        DrawTextW(renderDc, value.c_str(), -1, &physical, flags);
        RestoreDC(renderDc, textDc);
    };
    auto line = [&](const std::wstring &value, int left, int top, int right, int height, COLORREF color, UINT flags) {
        RECT rect{left, top, right, top + height};
        drawPopupText(value, rect, color, flags | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
    };
    const PopupGeometry layout = GetPopupGeometry();
    RECT nameRect{14, 12, r.right - 14, 12 + layout.nameHeight};
    if (headingFont)
        SelectObject(renderDc, headingFont);
    drawPopupText(g_mosqueName, nameRect, g_popupMosqueColor, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX | DT_WORD_ELLIPSIS);
    SelectObject(renderDc, font);
    SYSTEMTIME popupNow{};
    GetLocalTime(&popupNow);
    const long long today = CalendarDay(popupNow);
    const int nowMinute = popupNow.wHour * 60 + popupNow.wMinute;
    RefreshPrayerMarks(today);
    g_popupCalendarDay = std::clamp(g_popupCalendarDay ? g_popupCalendarDay : today, today - 1, today + 1);
    const unsigned checkedPrayers = g_prayerTrackerEnabled ? PrayerMarksForDay(g_popupCalendarDay) : 0u;
    const bool viewingToday = g_popupCalendarDay == today;
    const auto date = CalendarDate(g_popupCalendarDay);
    static const std::vector<Prayer> empty;
    const auto scheduleOffset = g_popupCalendarDay - g_scheduleCalendarDay;
    const auto &prayers = scheduleOffset == -1 ? g_yesterday : scheduleOffset == 0 ? g_today :
                          scheduleOffset == 1 ? g_tomorrow : empty;
    const int imsak = scheduleOffset == -1 ? g_yesterdayImsak : scheduleOffset == 0 ? g_imsakMinute :
                      scheduleOffset == 1 ? g_tomorrowImsak : -1;
    const int shuruq = scheduleOffset == -1 ? g_yesterdayShuruq : scheduleOffset == 0 ? g_shuruqMinute :
                       scheduleOffset == 1 ? g_tomorrowShuruq : -1;
    const bool showLiveRow = viewingToday && g_popupCalendarDay == g_livePrayerDay;
    const int gracePrayer = viewingToday && g_prayerTrackerEnabled ? g_gracePrayerIndex : -1;
    auto clockIcon = [&](int rowY, COLORREF ink, double scale = 1.0) {
        if (HFONT icon = CreateFontW(-static_cast<int>(std::lround(17.0 * scale)), 0, 0, 0,
                                    FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0,
                                    ANTIALIASED_QUALITY, 0, L"Segoe Fluent Icons"))
        {
            const auto previous = SelectObject(renderDc, icon);
            line(L"\uE917", 20, rowY, 40, 23 + PopupTextGrowth(), ink, DT_CENTER);
            SelectObject(renderDc, previous);
            DeleteObject(icon);
        }
    };
    const bool prayerIconLane = g_popupShowPrayerIcons || g_prayerTrackerEnabled;
    const auto relative = localization::Text(viewingToday ? L"Today" : g_popupCalendarDay < today ? L"Yesterday" : L"Tomorrow");
    static const wchar_t *weekdays[] = {L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat"};
    static const wchar_t *months[] = {L"Jan", L"Feb", L"Mar", L"Apr", L"May", L"Jun",
                                    L"Jul", L"Aug", L"Sep", L"Oct", L"Nov", L"Dec"};
    wchar_t dateLabel[96]{};
    swprintf(dateLabel, 96, L"%ls · %ls %u %ls", relative.c_str(), localization::Text(weekdays[date.wDayOfWeek]).c_str(),
             date.wDay, localization::Text(months[date.wMonth - 1]).c_str());
    const std::wstring popupHijri = PopupHijriDate(date);
    if (!popupHijri.empty())
        line(popupHijri, 14, layout.hijriTop, r.right - 14, 18 + PopupTextGrowth(),
             g_popupHijriColor, DT_CENTER);
    line(dateLabel, 14, PopupDayButton(layout, -1).top, PopupDayButton(layout, -1).left - 4,
         26 + PopupTextGrowth(), colors.text, DT_LEFT);
    for (int direction : {-1, 1})
    {
        const RECT button = PopupDayButton(layout, direction);
        if (!PopupDayEnabled(direction, today))
            continue;
        // Draw the icon at its own size rather than relying on the tiny
        // quotation-mark glyph in the schedule font.
        const LONG x = (button.left + button.right) / 2;
        const LONG y = (button.top + button.bottom) / 2;
        const POINT chevron[] = {
            {x - 3 * direction, y - 5},
            {x + 2 * direction, y},
            {x - 3 * direction, y + 5}};
        const COLORREF color = g_popupDayHovered == direction ? colors.text : colors.muted;
        if (HPEN pen = CreatePen(PS_SOLID, 2, color))
        {
            const auto previous = SelectObject(renderDc, pen);
            Polyline(renderDc, chevron, ARRAYSIZE(chevron));
            SelectObject(renderDc, previous);
            DeleteObject(pen);
        }
    }
    const int topRule = layout.topRule, bottomRule = layout.bottomRule;
    if (g_popupShowSeparators)
    {
        HPEN rule = CreatePen(PS_SOLID, 1, colors.rule);
        if (rule)
        {
            HGDIOBJ prevRulePen = SelectObject(renderDc, rule);
            MoveToEx(renderDc, 12, topRule, nullptr);
            LineTo(renderDc, r.right - 12, topRule);
            MoveToEx(renderDc, 12, bottomRule, nullptr);
            LineTo(renderDc, r.right - 12, bottomRule);
            SelectObject(renderDc, prevRulePen);
            DeleteObject(rule);
        }
    }
    // Keep informational Imsak/Shuruq times in the same Adhan column as
    // prayers whenever an Iqamah suffix column is present.
    bool hasIqamahColumn = g_showIqamah;
    if (hasIqamahColumn)
    {
        hasIqamahColumn = false;
        for (const auto &prayer : prayers)
        {
            if (!IqamahSuffix(prayer).empty())
            {
                hasIqamahColumn = true;
                break;
            }
        }
    }
    // At reduced viewport scales, GDI glyph rounding can clip the right-aligned
    // Iqamah suffix inside its original 45-unit logical column. Reserve a
    // little extra width on the LEFT while retaining the same right padding.
    // Keep 100%+ geometry pixel-identical to the approved popup.
    const int iqamahColumnExtra = (g_popupScale < 100 ? 12 : 0) + PopupTextGrowth() * 3;
    const int timesRight = r.right - (g_prayerNotifications ? kBellColumn : 0);
    const int adhanColumnRight = hasIqamahColumn ? timesRight - 66 - iqamahColumnExtra : timesRight - 20;
    const unsigned mutedPrayers = g_prayerNotifications ? Wh_GetIntValue(kMutedPrayersKey, 0) : 0;
    HFONT bellFont = g_prayerNotifications ? CreateFontW(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Segoe Fluent Icons") : nullptr;
    const bool showImsak = g_showFajrWindowCountdown && imsak >= 0;
    const int rowCount = 5 + (g_showFajrWindowCountdown ? 1 : 0) + (showImsak ? 1 : 0);
    const int firstRow = layout.firstRow;
    const int prayerRowHeight = PopupRowPitch(); // Actual row pitch, including space between rows.
    // GDI popup: blend the theme accent against the popup background before
    // painting text. No extra layered window, so existing popup materials work.
    EnsurePopupPaletteCache();
    COLORREF accent = g_popupNextAccentCached;
    const int accentAlpha = g_popupNextPrayerAccentOpacity;
    COLORREF highlight = RGB((GetRValue(accent) * accentAlpha + GetRValue(colors.bg) * (100 - accentAlpha) + 50) / 100,
                             (GetGValue(accent) * accentAlpha + GetGValue(colors.bg) * (100 - accentAlpha) + 50) / 100,
                             (GetBValue(accent) * accentAlpha + GetBValue(colors.bg) * (100 - accentAlpha) + 50) / 100);
    bool iconAnimating = false;
    const auto iconNow = GetTickCount64();
    for (int row = 0; row < rowCount; row++)
    {
        if (showImsak && row == 0)
        {
            const std::wstring time = FormatClockTime(imsak);
            const int y = firstRow + row * prayerRowHeight;
            line(localization::Text(L"Imsak"), 20, y, r.right - 20, 21 + PopupTextGrowth(), colors.text, DT_LEFT);
            line(time, 20, y, adhanColumnRight, 21 + PopupTextGrowth(), colors.text, DT_RIGHT);
            continue;
        }
        const int prayerRow = row - (showImsak ? 1 : 0);
        if (g_showFajrWindowCountdown && prayerRow == 1)
        {
            std::wstring sunrise = L"--:--";
            if (shuruq >= 0)
            {
                sunrise = FormatClockTime(shuruq);
            }
            int y = firstRow + row * prayerRowHeight;
            if (g_popupShowPrayerIcons)
            {
                const auto ink = g_popupIconColor != CLR_INVALID ? g_popupIconColor : colors.text;
                if (g_popupPrayerIconStyle == L"clock") clockIcon(y, ink);
                else DrawPopupPrayerIcon(renderDc, 5, 20, y + 1 + PopupTextGrowth() / 2, ink);
            }
            line(localization::Text(L"Shuruq"), g_popupShowPrayerIcons ? 48 : 20, y, r.right - 20, 21 + PopupTextGrowth(), colors.text,
                 DT_LEFT);
            // Align Shuruq with the Adhan-time column; keep Iqamah column blank.
            line(sunrise, 20, y, adhanColumnRight, 21 + PopupTextGrowth(), colors.text, DT_RIGHT);
            continue;
        }
        int i = g_showFajrWindowCountdown && prayerRow > 1 ? prayerRow - 1 : prayerRow;
        std::wstring time = L"--:--";
        if (i < (int)prayers.size())
        {
            time = FormatClockTime(prayers[i].minute);
        }
        int y = firstRow + row * prayerRowHeight;
        // Iqamah may keep the same prayer live. Give its reminder a different
        // treatment from the normal next-prayer highlight in that case too.
        const bool graceRow = i == gracePrayer;
        const bool isNextPrayerRow = !graceRow && showLiveRow && g_label.rfind(kNames[i], 0) == 0;
        if (graceRow || (isNextPrayerRow &&
            ((g_popupShowNextPrayerAccent && accentAlpha > 0) || g_popupShowNextPrayerBorder)))
        {
            const auto dim = [](int foreground, int background) {
                return (foreground + background) / 2;
            };
            const COLORREF graceOutline = RGB(dim(GetRValue(colors.muted), GetRValue(colors.bg)),
                                              dim(GetGValue(colors.muted), GetGValue(colors.bg)),
                                              dim(GetBValue(colors.muted), GetBValue(colors.bg)));
            HBRUSH fill = !graceRow && g_popupShowNextPrayerAccent && accentAlpha > 0
                ? CreateSolidBrush(highlight) : nullptr;
            HPEN outline = graceRow ? CreatePen(PS_SOLID, 1, graceOutline)
                : g_popupShowNextPrayerBorder ? CreatePen(PS_SOLID, 1, g_popupNextBorderColor) : nullptr;
            HGDIOBJ oldPen = SelectObject(renderDc, outline ? static_cast<HGDIOBJ>(outline) : GetStockObject(NULL_PEN));
            HGDIOBJ oldBrush = SelectObject(renderDc, fill ? static_cast<HGDIOBJ>(fill) : GetStockObject(NULL_BRUSH));
            // Fixed 2 px bottom padding and natural gaps between 32 px rows.
            // The text columns stay unchanged; the row pitch creates genuine
            // separation from the previous and following prayer rows.
            const int left = 12;
            const int top = y - 2;
            const int right = r.right - 12;
            const int bottom = y + 26 + PopupTextGrowth();
            if (right > left && bottom > top)
                RoundRect(renderDc, left, top, right, bottom, 10, 10);
            SelectObject(renderDc, oldBrush);
            SelectObject(renderDc, oldPen);
            if (fill)
                DeleteObject(fill);
            if (outline)
                DeleteObject(outline);
        }
        // Emphasize only the next prayer's row, regardless of accent visibility.
        // Restore the normal font before drawing the next row or footer.
        // Accent 2 on the selected prayer row gives supported theme families
        // a subtle identity boost without changing existing backgrounds,
        // borders, footer colors, or any Windhawk settings.
        ExtendedThemeColors extended{};
        const bool hasExtended = TryExtendedThemeColors(EffectiveTheme(), extended);
        const COLORREF rowTextColor = isNextPrayerRow && g_popupNextTextCached != CLR_INVALID ? g_popupNextTextCached
                                      : isNextPrayerRow
                                          ? (EffectiveTheme() == L"synthwave-84" ? PopupRgb(kSynthWave.secondary)
                                             : hasExtended                       ? PopupRgb(extended.secondary)
                                                                                 : colors.text)
                                          : colors.text;
        // Past rows are quieter regardless of tracker completion. Keep the
        // live prayer prominent and leave future schedule rows at full contrast.
        const bool pastRow = !isNextPrayerRow && i < static_cast<int>(prayers.size()) &&
            (g_popupCalendarDay < today ||
             (viewingToday && prayers[i].minute < nowMinute));
        const auto rowInk = [&](COLORREF ink) {
            if (!pastRow) return ink;
            const auto channel = [](int fg, int bg) {
                return (72 * fg + 28 * bg + 50) / 100;
            };
            return RGB(channel(GetRValue(ink), GetRValue(colors.bg)),
                       channel(GetGValue(ink), GetGValue(colors.bg)),
                       channel(GetBValue(ink), GetBValue(colors.bg)));
        };
        const bool boldThisRow = g_popupBoldNextPrayer && boldFont && isNextPrayerRow;
        if (boldThisRow)
            SelectObject(renderDc, boldFont);
        if (prayerIconLane)
        {
            const COLORREF baseIconColor = g_popupIconColor != CLR_INVALID ? g_popupIconColor : rowTextColor;
            const COLORREF iconColor = g_popupPrayerHovered == i ? baseIconColor : rowInk(baseIconColor);
            const bool checked = (checkedPrayers & (1u << i)) != 0;
            const bool eligible = g_prayerTrackerEnabled && i < static_cast<int>(prayers.size()) &&
                PrayerCanBeMarked(g_popupCalendarDay, today, nowMinute, prayers[i].minute);
            const bool showCheckmark = eligible && checked;
            const double transition = AdvancePrayerIcon(i, eligible && g_popupPrayerHovered == i && !checked,
                                                        iconNow, iconAnimating);
            // Shrink in place, swap at the midpoint, then grow to full size.
            // Reversing hover walks the same path from the current size.
            const double eased = transition * transition * (3.0 - 2.0 * transition);
            const double scale = showCheckmark ? 1.0 : 0.60 + 0.40 * std::abs(2.0 * eased - 1.0);
            if (showCheckmark || transition >= 0.5)
            {
                if (HFONT icon = CreateFontW(-static_cast<int>(std::lround(17.0 * scale)), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                             DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Segoe Fluent Icons"))
                {
                    const auto previous = SelectObject(renderDc, icon);
                    line(showCheckmark ? L"\uE73E" : L"\uE739", 20, y, 40, 23 + PopupTextGrowth(),
                         iconColor, DT_CENTER);
                    SelectObject(renderDc, previous);
                    DeleteObject(icon);
                }
            }
            else if (g_popupShowPrayerIcons && g_popupPrayerIconStyle == L"clock")
                clockIcon(y, iconColor, scale);
            else if (g_popupShowPrayerIcons)
                DrawPopupPrayerIcon(renderDc, i, 20, y + 1 + PopupTextGrowth() / 2, iconColor, scale);
        }
        auto rowLabel = localization::Text(kNames[i]);
        if (graceRow) rowLabel += L" · " + localization::Text(L"Time passed");
        const int labelRight = graceRow
            ? adhanColumnRight - (g_use12HourTime && g_showAmPm ? 69 : 45) - PopupTextGrowth()
            : timesRight - 20;
        line(rowLabel, prayerIconLane ? 48 : 20, y, labelRight, 23 + PopupTextGrowth(), rowInk(rowTextColor),
             DT_LEFT);
        if (i < (int)prayers.size() && !IqamahSuffix(prayers[i]).empty())
        {
            line(time, 20, y, timesRight - 66 - iqamahColumnExtra, 23 + PopupTextGrowth(), rowInk(rowTextColor), DT_RIGHT);
            line(IqamahSuffix(prayers[i]), timesRight - 65 - iqamahColumnExtra, y, timesRight - 20, 23 + PopupTextGrowth(),
                 rowInk(g_popupIqamahColor), DT_RIGHT);
        }
        else
            line(time, 20, y, timesRight - 20, 23 + PopupTextGrowth(), rowInk(rowTextColor), DT_RIGHT);
        if (boldThisRow)
            SelectObject(renderDc, font);
        if (bellFont)
        {
            const auto bell = PrayerBellRect(i);
            const bool muted = (mutedPrayers & (1u << i)) != 0;
            const auto ink = g_bellHovered == i ? rowTextColor : rowInk(muted ? colors.muted : rowTextColor);
            const auto old = SelectObject(renderDc, bellFont);
            line(muted ? L"\uE7ED" : L"\uEA8F", bell.left, y, bell.right,
                 23 + PopupTextGrowth(), ink, DT_CENTER);
            SelectObject(renderDc, old);
        }
    }
    if (bellFont) DeleteObject(bellFont);
    if (iconAnimating && !g_prayerIconTimerRunning)
        g_prayerIconTimerRunning = SetTimer(hwnd, kPrayerIconTimer, 15, nullptr) != 0;
    else if (!iconAnimating && g_prayerIconTimerRunning)
    {
        KillTimer(hwnd, kPrayerIconTimer);
        g_prayerIconTimerRunning = false;
    }
    const RECT settingsRect = PopupSettingsRect();
    const int footerLeft = r.right - settingsRect.left + 2;
    const int footerRight = settingsRect.left - 2;
    const int footerTop = bottomRule + 8;
    const int footerLineHeight = 24 + PopupTextGrowth();
    const bool prayerStatus = g_prayerStatus != PrayerStatus::None;
    if (viewingToday && !prayers.empty() && g_countdownSeconds >= 0)
    {
        const auto prayer = localization::Text(g_prayerLabelWithoutTime);
        const auto heading = localization::Format(L"footer.heading", L"{prayer} at {time}",
            {{L"{prayer}", prayer}, {L"{time}", g_prayerClockTime}});
        const auto taggedHeading = g_livePrayerDay > today
            ? localization::Format(L"footer.tomorrow", L"Tomorrow: {heading}", {{L"{heading}", heading}})
            : heading;
        const auto formatted = FormatFooterDuration(g_countdownSeconds, g_footerCountdownFormat);
        const auto duration = localization::Format(L"footer.duration", L"in {duration}", {{L"{duration}", formatted}});
        auto footerLine = [&](const std::wstring &text, int y, int left, int right) {
            POINT bounds[] = {{left, y}, {right, y}};
            SIZE extent{};
            HFONT smaller = nullptr;
            HGDIOBJ original = nullptr;
            if (LPtoDP(renderDc, bounds, 2))
            {
                const int available = bounds[1].x - bounds[0].x;
                const int measureDc = SaveDC(renderDc);
                if (measureDc)
                {
                    SetMapMode(renderDc, MM_TEXT);
                    const bool measured = GetTextExtentPoint32W(
                        renderDc, text.c_str(), static_cast<int>(text.size()), &extent);
                    RestoreDC(renderDc, measureDc);
                    if (measured && available > 2 && extent.cx > available)
                    {
                        LOGFONTW fd{};
                        if (font && GetObjectW(font, sizeof(fd), &fd))
                        {
                            fd.lfHeight = MulDiv(fd.lfHeight, available - 2, extent.cx);
                            if (fd.lfHeight != 0 && (smaller = CreateFontIndirectW(&fd)))
                                original = SelectObject(renderDc, smaller);
                        }
                    }
                }
            }
            line(text, left, y, right, footerLineHeight, colors.footer, DT_CENTER);
            if (smaller)
            {
                SelectObject(renderDc, original);
                DeleteObject(smaller);
            }
        };
        if (g_footerCountdownFormat == FooterCountdownFormat::FullWords)
        {
            footerLine(taggedHeading, footerTop, footerLeft, footerRight);
            footerLine(duration, footerTop + PopupFooterExtraHeight(), 14, r.right - 14);
        }
        else
            footerLine(localization::Format(L"footer.inline", L"{heading} {duration}",
                {{L"{heading}", taggedHeading}, {L"{duration}", duration}}), footerTop, footerLeft, footerRight);
    }
    else
    {
        const std::wstring footer = prayers.empty() ? localization::Text(L"Schedule unavailable") :
            !viewingToday ? L"" :
            prayerStatus ? localization::Text(g_prayerLabelWithoutTime) + L" · " + localization::Text(g_countdown)
                         : localization::Text(g_label);
        line(footer, footerLeft, settingsRect.top + PopupFooterExtraHeight() / 2,
             footerRight, footerLineHeight, colors.footer, DT_CENTER);
    }
    if (HPEN pen = CreatePen(PS_SOLID, 2,
                             g_popupSettingsHovered || g_footerKeyboardFocus == 0 ? colors.text : colors.muted))
    {
        const auto previous = SelectObject(renderDc, pen);
        const LONG x = (settingsRect.left + settingsRect.right) / 2;
        const LONG y = (settingsRect.top + settingsRect.bottom) / 2;
        const int direction = g_footerActionsVisible ? -1 : 1;
        const POINT chevron[] = {{x - 4, y - 2 * direction}, {x, y + 2 * direction},
                                 {x + 4, y - 2 * direction}};
        Polyline(renderDc, chevron, ARRAYSIZE(chevron));
        SelectObject(renderDc, previous);
        DeleteObject(pen);
    }
    if (g_footerActionsVisible)
    {
        if (HPEN divider = CreatePen(PS_SOLID, 1, colors.rule))
        {
            const auto previous = SelectObject(renderDc, divider);
            MoveToEx(renderDc, 12, PopupLogicalHeight(), nullptr);
            LineTo(renderDc, r.right - 12, PopupLogicalHeight());
            SelectObject(renderDc, previous);
            DeleteObject(divider);
        }
        const int fontPixels = std::max(1, MulDiv(16, pixelHeight, PopupDisplayedLogicalHeight()));
        if (HFONT icon = CreateFontW(-fontPixels, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                     DEFAULT_CHARSET, 0, 0, textQuality, 0, L"Segoe Fluent Icons"))
        {
            const auto previous = SelectObject(renderDc, icon);
            for (int action : {1, 2})
            {
                const RECT button = FooterActionRect(action);
                const bool active = g_footerActionHovered == action || g_footerKeyboardFocus == action;
                if (active)
                {
                    if (HPEN outline = CreatePen(PS_SOLID, 1, colors.muted))
                    {
                        const auto oldPen = SelectObject(renderDc, outline);
                        const auto oldBrush = SelectObject(renderDc, GetStockObject(NULL_BRUSH));
                        RoundRect(renderDc, button.left, button.top, button.right, button.bottom, 8, 8);
                        SelectObject(renderDc, oldBrush);
                        SelectObject(renderDc, oldPen);
                        DeleteObject(outline);
                    }
                }
                line(action == 1 ? L"\uE713" : L"\uE72C", button.left, button.top, button.right,
                     button.bottom - button.top, active ? colors.text : colors.muted, DT_CENTER);
            }
            SelectObject(renderDc, previous);
            DeleteObject(icon);
        }
    }
    SelectObject(renderDc, oldFont);
    if (headingFont)
        DeleteObject(headingFont);
    if (boldFont)
        DeleteObject(boldFont);
    DeleteObject(font);
    RestoreDC(renderDc, savedDc);
    if (bufferDc)
    {
        if (layered && dibPixels)
        {
            // GDI writes RGB but not useful alpha. Reconstruct approximate
            // foreground coverage from the rendered pixel versus theme BG.
            // Preserve contrasting foreground pixels while fading the background.
            // Matching foreground/background RGB cannot be distinguished here.
            const COLORREF bgColor = colors.bg;
            const int bgR = GetRValue(bgColor), bgG = GetGValue(bgColor);
            const int bgB = GetBValue(bgColor);
            // Transparent uses zero background alpha by default; explicit
            // popup opacity can add background while keeping text opaque.
            const int bgAlpha = std::max(0, std::min(255, (PopupOpacity() * 255 + 50) / 100));
            auto *pixels = static_cast<unsigned char *>(dibPixels);
            for (int i = 0; i < pixelWidth * pixelHeight; ++i)
            {
                unsigned char *p = pixels + i * 4; // BGRA
                const int dB = std::abs((int)p[0] - bgB);
                const int dG = std::abs((int)p[1] - bgG);
                const int dR = std::abs((int)p[2] - bgR);
                // Differences are a conservative estimate of foreground
                // coverage. The exact text pixels stay fully opaque.
                const int difference = std::max(dR, std::max(dG, dB));
                const int coverage = difference == 0 ? 0 : std::min(255, difference * 4);
                const int materialAlpha = bgAlpha + ((255 - bgAlpha) * coverage + 127) / 255;
                const int alpha = std::clamp(static_cast<int>(std::lround(materialAlpha * g_popupFrameOpacity)), 0, 255);
                // Convert the original GDI RGB into premultiplied BGRA. The animation
                // factor multiplies, rather than replaces, Mawaqit's material alpha.
                p[0] = (unsigned char)((p[0] * alpha + 127) / 255);
                p[1] = (unsigned char)((p[1] * alpha + 127) / 255);
                p[2] = (unsigned char)((p[2] * alpha + 127) / 255);
                p[3] = (unsigned char)alpha;
            }
            RECT wr{};
            GetWindowRect(hwnd, &wr);
            POINT dst{wr.left, wr.top}, src{0, 0};
            SIZE size{pixelWidth, pixelHeight};
            BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            if (!UpdateLayeredWindow(hwnd, nullptr, &dst, &size, bufferDc, &src, 0, &blend, ULW_ALPHA))
                Wh_Log(L"[Mawaqit][PopupAlpha] UpdateLayeredWindow failed: %lu", GetLastError());
        }
        else
            BitBlt(dc, 0, 0, pixelWidth, pixelHeight, bufferDc, 0, 0, SRCCOPY);
        SelectObject(bufferDc, previousBitmap);
        DeleteObject(bitmap);
        DeleteDC(bufferDc);
    }
    EndPaint(hwnd, &ps);
}
// The popup is an activatable flyout: Windows notifies it when focus leaves.
// No session-wide mouse hook or cross-application Escape polling is needed.
// All animation state belongs to the taskbar/popup UI thread.
static constexpr UINT_PTR kPopupAnimationTimer = 2;
static bool g_popupAnimating = false;
static bool g_popupClosing = false;
static bool g_popupMotionEnabled = true;
static ULONGLONG g_popupAnimationStarted = 0;
static DWORD g_popupAnimationDuration = 300;
static int g_popupTargetY = 0;
static int g_popupTargetX = 0;
static int g_popupWidth = 0;
static int g_popupHeight = 0;
static bool g_popupAnimationGlobalAlpha = false;
static HRGN g_popupBaseRegion = nullptr;
static std::wstring g_popupAnimationSetting = L"reveal-settle";
static ULONGLONG g_popupLastDeactivated = 0;
// Remember the originating XAML pill and taskbar while the native popup is open.
static winrt::weak_ref<Grid> g_popupAnchorPill;
// One pending hover belongs to the taskbar UI thread and is cancelled on
// pointer exit, interaction, rebuild, settings change and unload.
static UINT_PTR g_hoverOpenTimer = 0;
static winrt::weak_ref<Grid> g_pendingHoverPill;
static HWND g_pendingHoverTaskbar = nullptr;
static ULONGLONG g_hoverEnteredAt = 0;
static void TogglePrayerPopup(Grid const &anchorPill, HWND anchorTaskbar, bool hover);

static bool AnyMouseButtonDown()
{
    return ((GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON) | GetAsyncKeyState(VK_MBUTTON) |
             GetAsyncKeyState(VK_XBUTTON1) | GetAsyncKeyState(VK_XBUTTON2)) & 0x8000) != 0;
}

static void CancelHoverOpen()
{
    if (g_hoverOpenTimer)
    {
        KillTimer(nullptr, g_hoverOpenTimer);
        g_hoverOpenTimer = 0;
    }
    g_pendingHoverPill = {};
    g_pendingHoverTaskbar = nullptr;
    g_hoverEnteredAt = 0;
}

static bool CursorInsidePill(Grid const &pill, HWND taskbar)
{
    if (!pill || !taskbar || !IsWindow(taskbar) || pill.Visibility() != Visibility::Visible)
        return false;
    RECT bar{};
    POINT cursor{};
    if (!GetWindowRect(taskbar, &bar) || !GetCursorPos(&cursor))
        return false;
    try
    {
        auto pt = pill.TransformToVisual(nullptr).TransformPoint({0, 0});
        UINT dpi = GetDpiForWindow(taskbar);
        double scale = static_cast<double>(dpi ? dpi : 96) / 96.0;
        RECT rect{bar.left + static_cast<LONG>(std::lround(pt.X * scale)),
                  bar.top + static_cast<LONG>(std::lround(pt.Y * scale)),
                  bar.left + static_cast<LONG>(std::lround((pt.X + pill.ActualWidth()) * scale)),
                  bar.top + static_cast<LONG>(std::lround((pt.Y + pill.ActualHeight()) * scale))};
        return PtInRect(&rect, cursor) != FALSE;
    }
    catch (...) { return false; }
}

static void CancelHoverForPill(Grid const &pill)
{
    auto pending = g_pendingHoverPill.get();
    if (pending && pending == pill)
        CancelHoverOpen();
}

static void CALLBACK HoverOpenTimerProc(HWND, UINT, UINT_PTR timerId, DWORD)
{
    if (timerId != g_hoverOpenTimer || !g_hoverOpenTimer)
        return;
    auto pending = g_pendingHoverPill.get();
    HWND bar = g_pendingHoverTaskbar;
    if (g_stopping.load() || !g_enablePopup || !g_openPopupOnHover || AnyMouseButtonDown() ||
        !CursorInsidePill(pending, bar) || (g_popup && IsWindowVisible(g_popup)))
    {
        CancelHoverOpen();
        return;
    }
    if (GetTickCount64() - g_hoverEnteredAt >= static_cast<ULONGLONG>(g_hoverOpenDelayMs))
    {
        CancelHoverOpen();
        try
        {
            TogglePrayerPopup(pending, bar, true);
        }
        catch (...)
        {
            Wh_Log(L"[Mawaqit] Hover popup open failed");
        }
    }
}

static void ScheduleHoverOpen(Grid const &pill, HWND taskbar)
{
    CancelHoverOpen();
    if (!g_enablePopup || !g_openPopupOnHover || g_stopping.load() || AnyMouseButtonDown() ||
        (g_pillMenuHost && IsWindowVisible(g_pillMenuHost)) ||
        (g_popup && IsWindowVisible(g_popup)))
        return;
    if (!taskbar)
        taskbar = taskwin::FindCurrentProcessTaskbarWnd();
    if (!CursorInsidePill(pill, taskbar))
        return;
    g_pendingHoverPill = pill;
    g_pendingHoverTaskbar = taskbar;
    g_hoverEnteredAt = GetTickCount64();
    g_hoverOpenTimer = SetTimer(nullptr, 0, 25, HoverOpenTimerProc);
    if (!g_hoverOpenTimer)
    {
        Wh_Log(L"[Mawaqit] Hover open timer failed: %lu", GetLastError());
        CancelHoverOpen();
    }
}
static HWND g_popupAnchorTaskbar = nullptr;

// Poll hover/close at 50 ms, but redraw time-based popup content at most once per second.
static ULONGLONG g_popupLastPeriodicPaint = 0;

static bool PopupMotionAllowed()
{
    BOOL enabled = TRUE;
    return SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0) && enabled;
}

namespace popup_animation
{
enum class Style
{
    Slide,
    Reveal,
    RevealSettle,
    Fade,
    ScaleFade,
    SoftSpring
};
struct Geometry
{
    int dx = 0, dy = -1; // Direction away from the taskbar.
    int x = 0, y = 0, width = 0, height = 0;
    double travel = 0.0; // Available motion toward the taskbar, in physical pixels.
    double settle = 0.0;
    double dpiScale = 1.0;
};
struct FrameState
{
    double offset = 0.0; // Positive moves toward the taskbar.
    double reveal = 1.0;
    bool clipped = false;
    double opacity = 1.0;
    double scale = 1.0;
};
static double Clamp01(double t) { return std::clamp(t, 0.0, 1.0); }
static double EaseOut(double t)
{
    t = Clamp01(t);
    return 1.0 - (1.0 - t) * (1.0 - t) * (1.0 - t);
}
static double EaseIn(double t)
{
    t = Clamp01(t);
    return t * t * t;
}
static double SmoothStep(double t)
{
    t = Clamp01(t);
    return t * t * (3.0 - 2.0 * t);
}
static Style SelectedStyle()
{
    if (g_popupAnimationSetting == L"slide") return Style::Slide;
    if (g_popupAnimationSetting == L"reveal") return Style::Reveal;
    // A global alpha fade requires WS_EX_LAYERED on this HWND. Keep native
    // Acrylic active throughout the motion by using a clipped reveal instead.
    if (g_popupAnimationSetting == L"fade" || g_popupAnimationSetting == L"scale-fade")
    {
        if (PopupMaterial() == L"acrylic") return Style::Reveal;
        return g_popupAnimationSetting == L"fade" ? Style::Fade : Style::ScaleFade;
    }
    if (g_popupAnimationSetting == L"soft-spring") return Style::SoftSpring;
    return Style::RevealSettle;
}
static DWORD DurationMs(Style style, bool closing)
{
    switch (style)
    {
    case Style::RevealSettle: return closing ? 225 : 300;
    case Style::Fade:
    case Style::ScaleFade: return closing ? 160 : 220;
    case Style::SoftSpring: return closing ? 190 : 340;
    default: return closing ? 180 : 240;
    }
}
static FrameState Evaluate(Style style, double t, bool closing, const Geometry &geometry)
{
    t = Clamp01(t);
    switch (style)
    {
    case Style::Slide: {
        const double ease = closing ? EaseIn(t) : EaseOut(t);
        return {geometry.travel * (closing ? ease : 1.0 - ease), 1.0, false};
    }
    case Style::Reveal: {
        const double ease = closing ? EaseIn(t) : EaseOut(t);
        return {0.0, closing ? 1.0 - ease : ease, true};
    }
    case Style::RevealSettle:
        // Approved playground v0.1.2 curves: preserve values and timing.
        if (!closing)
        {
            const double expand = Clamp01(t / 0.92);
            const double settle = SmoothStep((t - 0.50) / 0.50);
            return {geometry.settle * (1.0 - settle), EaseOut(expand), true};
        }
        else
        {
            const double settle = SmoothStep(t / 0.50);
            const double collapse = Clamp01((t - 0.08) / 0.92);
            return {geometry.settle * settle, 1.0 - EaseIn(collapse), true};
        }
    case Style::Fade: {
        const double opacity = closing ? 1.0 - SmoothStep(t) : SmoothStep(t);
        return {0.0, 1.0, false, opacity, 1.0};
    }
    case Style::ScaleFade: {
        const double progress = closing ? 1.0 - SmoothStep(t) : SmoothStep(t);
        return {0.0, 1.0, false, progress, 0.96 + 0.04 * progress};
    }
    case Style::SoftSpring: {
        if (closing)
            return {geometry.travel * EaseIn(t), 1.0, false};
        const double overshoot = std::min(6.0 * geometry.dpiScale, geometry.travel * 0.35);
        constexpr double split = 0.64;
        if (t < split)
        {
            const double u = t / split;
            const double eased = u * u * (3.0 - 2.0 * u);
            return {geometry.travel + (-overshoot - geometry.travel) * eased, 1.0, false};
        }
        const double u = (t - split) / (1.0 - split);
        const double eased = u * u * (3.0 - 2.0 * u);
        return {-overshoot * (1.0 - eased), 1.0, false};
    }
    }
    return {};
}
} // namespace popup_animation

static popup_animation::Geometry g_popupAnimationGeometry{};

static HRGN ClonePopupRegion(HRGN source)
{
    if (!source)
        return nullptr;
    HRGN copy = CreateRectRgn(0, 0, 0, 0);
    if (!copy || CombineRgn(copy, source, nullptr, RGN_COPY) == ERROR)
    {
        if (copy) DeleteObject(copy);
        return nullptr;
    }
    return copy;
}

static HRGN CreatePopupShapeRegion(int width, int height, UINT dpi, double scaleFactor = 1.0)
{
    const bool square = g_popupLayout == L"attached" && g_popupAttachedCorners == L"square";
    const int radius = square ? 0 : std::clamp(
        static_cast<int>(std::lround(PopupCornerRadiusPx(g_popupWidth, g_popupHeight, dpi) * scaleFactor)),
        0, std::min(width, height) / 2);
    HRGN shape = radius == 0 ? CreateRectRgn(0, 0, width, height)
                             : CreateRoundRectRgn(0, 0, width, height, radius * 2, radius * 2);
    const bool adaptive = g_popupLayout == L"attached" && g_popupAttachedCorners == L"adaptive";
    if (shape && adaptive && radius > 0)
    {
        HRGN strip = g_popupAttachedAtTop ? CreateRectRgn(0, 0, width, radius)
                                         : CreateRectRgn(0, height - radius, width, height);
        if (strip)
        {
            CombineRgn(shape, shape, strip, RGN_OR);
            DeleteObject(strip);
        }
    }
    return shape;
}

static bool SetPopupRegionOwned(HWND hwnd, HRGN region)
{
    if (!region)
        return false;
    if (SetWindowRgn(hwnd, region, TRUE))
        return true; // Ownership transfers to the window.
    DeleteObject(region);
    return false;
}

static void ApplyPopupAnimationRegion(HWND hwnd, const popup_animation::FrameState &frame, int width, int height)
{
    if (!g_popupBaseRegion || !hwnd)
        return;
    HRGN shape = nullptr;
    if (frame.scale < 0.9999)
        shape = CreatePopupShapeRegion(width, height, GetDpiForWindow(hwnd), frame.scale);
    else
        shape = ClonePopupRegion(g_popupBaseRegion);
    if (!shape)
        return;
    if (frame.clipped)
    {
        const int extent = g_popupAnimationGeometry.dy != 0 ? height : width;
        const int visible = std::clamp(static_cast<int>(std::lround(extent * popup_animation::Clamp01(frame.reveal))), 0, extent);
        int left = 0, top = 0, right = width, bottom = height;
        if (g_popupAnimationGeometry.dy < 0) top = height - visible;
        else if (g_popupAnimationGeometry.dy > 0) bottom = visible;
        else if (g_popupAnimationGeometry.dx < 0) left = width - visible;
        else right = visible;
        HRGN clip = CreateRectRgn(left, top, right, bottom);
        if (clip)
        {
            CombineRgn(shape, shape, clip, RGN_AND);
            DeleteObject(clip);
        }
    }
    SetPopupRegionOwned(hwnd, shape);
}

static void StopPopupAnimation()
{
    if (g_popup && IsWindow(g_popup))
        KillTimer(g_popup, kPopupAnimationTimer);
    g_popupAnimating = false;
    g_popupClosing = false;
}

// Every interruption returns the HWND to its exact Mawaqit-computed final
// rectangle, corner region, material alpha mode, and full opacity.
static void RestorePopupAnimationVisuals(HWND hwnd, bool releaseShape)
{
    if (hwnd && IsWindow(hwnd))
    {
        g_popupFrameOpacity = 1.0;
        if (g_popupWidth > 0 && g_popupHeight > 0)
            SetWindowPos(hwnd, nullptr, g_popupTargetX, g_popupTargetY, g_popupWidth, g_popupHeight,
                         SWP_NOZORDER | SWP_NOACTIVATE);
        if (g_popupBaseRegion)
            SetPopupRegionOwned(hwnd, ClonePopupRegion(g_popupBaseRegion));
        if (g_popupAnimationGlobalAlpha)
        {
            g_popupAnimationGlobalAlpha = false;
            ConfigurePopupAlpha(hwnd);
            ConfigurePopupDwmCorners(hwnd);
            ConfigurePopupComposition(hwnd);
        }
        InvalidateRect(hwnd, nullptr, FALSE);
        UpdateWindow(hwnd);
    }
    if (releaseShape && g_popupBaseRegion)
    {
        DeleteObject(g_popupBaseRegion);
        g_popupBaseRegion = nullptr;
    }
}

static void ResetFooterActions(HWND hwnd)
{
    if (hwnd) KillTimer(hwnd, kFooterActionsTimer);
    if (auto tooltip = std::exchange(g_footerTooltip, nullptr)) DestroyWindow(tooltip);
    g_footerActionsVisible = 0;
    g_footerActionHovered = 0;
    g_footerKeyboardFocus = -1;
    g_footerLastInside = 0;
    g_footerLastFrame = 0;
}

static int FooterActionAt(HWND hwnd, LPARAM position)
{
    if (g_footerActionsVisible != kFooterActionsHeight) return 0;
    for (int action : {1, 2})
        if (PopupRectHit(hwnd, position, FooterActionRect(action))) return action;
    return 0;
}

static bool PopupFooterHit(HWND hwnd, LPARAM position)
{
    const RECT footer{0, GetPopupGeometry().bottomRule, PopupLogicalWidth(), PopupDisplayedLogicalHeight()};
    return PopupRectHit(hwnd, position, footer);
}

static void SetupFooterTooltip(HWND hwnd)
{
    if (g_footerTooltip) return;
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_WIN95_CLASSES};
    if (!InitCommonControlsEx(&init)) return;
    g_footerTooltip = CreateWindowExW(WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, hwnd, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!g_footerTooltip) return;
    RECT client{};
    GetClientRect(hwnd, &client);
    auto addTip = [&](UINT_PTR id, RECT button, std::wstring &label) {
        TOOLINFOW tool{};
        tool.cbSize = sizeof(tool);
        tool.uFlags = TTF_SUBCLASS;
        tool.hwnd = hwnd;
        tool.uId = id;
        tool.rect = {MulDiv(button.left, client.right, PopupLogicalWidth()),
                     MulDiv(button.top, client.bottom, PopupDisplayedLogicalHeight()),
                     MulDiv(button.right, client.right, PopupLogicalWidth()),
                     MulDiv(button.bottom, client.bottom, PopupDisplayedLogicalHeight())};
        tool.lpszText = label.data();
        SendMessageW(g_footerTooltip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
    };
    static std::wstring tooltipLabels[7];
    if (g_footerActionsVisible == kFooterActionsHeight)
        for (int action : {1, 2})
        {
            auto &label = tooltipLabels[action-1];
            label = localization::Text(action == 1 ? L"Settings" : L"Refresh prayer times");
            addTip(action, FooterActionRect(action), label);
        }
    if (g_prayerNotifications)
    {
        const unsigned muted = Wh_GetIntValue(kMutedPrayersKey, 0);
        for (int i = 0; i < 5; ++i)
        {
            auto &label = tooltipLabels[i+2];
            const bool off = (muted & (1u << i)) != 0;
            label = localization::Format(off ? L"notifications.unmute" : L"notifications.mute",
                off ? L"Unmute {prayer} notifications" : L"Mute {prayer} notifications",
                {{L"{prayer}", localization::Text(kNames[i])}});
            addTip(i+3, PrayerBellRect(i), label);
        }
    }
    SendMessageW(g_footerTooltip, TTM_SETDELAYTIME, TTDT_INITIAL, 450);
}

static void ResizeFooterActions(HWND hwnd, int visible)
{
    if (visible == g_footerActionsVisible || g_popupHeight <= 0) return;
    if (auto tooltip = std::exchange(g_footerTooltip, nullptr)) DestroyWindow(tooltip);
    g_footerActionsVisible = visible;
    const int extra = MulDiv(visible, g_popupHeight, PopupLogicalHeight());
    const int height = g_popupHeight + extra;
    int y = g_popupTargetY;
    MONITORINFO mi{sizeof(mi)};
    UINT dpi = GetDpiForWindow(hwnd);
    if (!dpi) dpi = 96;
    if (GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi))
    {
        const int gap = MulDiv(4, dpi, 96);
        // Keep the base position unless the extension would go off-screen
        // or across the bottom taskbar edge.
        const int safeBottom = g_popupAnimationGeometry.dy < 0
            ? g_popupTargetY + g_popupHeight : mi.rcMonitor.bottom - gap;
        y = std::max<int>(mi.rcMonitor.top + gap, std::min(y, safeBottom - height));
    }
    SetWindowPos(hwnd, nullptr, g_popupTargetX, y, g_popupWidth, height, SWP_NOZORDER | SWP_NOACTIVATE);
    SetPopupRegionOwned(hwnd, CreatePopupShapeRegion(g_popupWidth, height, dpi));
    if (visible == kFooterActionsHeight || g_prayerNotifications) SetupFooterTooltip(hwnd);
    InvalidateRect(hwnd, nullptr, FALSE);
}

static void WakeFooterActions(HWND hwnd)
{
    const auto now = GetTickCount64();
    g_footerLastInside = now;
    if (g_footerLastFrame) return;
    g_footerLastFrame = now;
    if (!SetTimer(hwnd, kFooterActionsTimer, 16, nullptr))
        g_footerLastFrame = 0;
}

static void TickFooterActions(HWND hwnd)
{
    if (g_popupAnimating || g_popupClosing || !IsWindowVisible(hwnd)) return;
    const auto now = GetTickCount64();
    POINT pt{};
    RECT client{};
    const bool pointer = GetCursorPos(&pt) && ScreenToClient(hwnd, &pt) && GetClientRect(hwnd, &client) &&
                         PtInRect(&client, pt);
    const LPARAM position = pointer ? MAKELPARAM(pt.x, pt.y) : 0;
    if (pointer && PopupFooterHit(hwnd, position)) g_footerLastInside = now;
    const bool expand = g_footerKeyboardFocus >= 0 || now - g_footerLastInside < 300;
    const int step = std::max(1, static_cast<int>(std::min<ULONGLONG>(now - g_footerLastFrame, 50) *
                                                   kFooterActionsHeight / 150));
    g_footerLastFrame = now;
    const int next = g_popupMotionEnabled
        ? std::clamp(g_footerActionsVisible + (expand ? step : -step), 0, kFooterActionsHeight)
        : expand ? kFooterActionsHeight : 0;
    ResizeFooterActions(hwnd, next);
    const int hovered = pointer ? FooterActionAt(hwnd, position) : 0;
    if (g_footerActionHovered != hovered)
    {
        g_footerActionHovered = hovered;
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    if (!expand && !next) ResetFooterActions(hwnd);
}

static void RunFooterAction(int action)
{
    if (action == 1) OpenNativeSettings();
    else if (action == 2 && !RequestPrayerTimesRefresh())
        Wh_Log(L"[Mawaqit] Could not request prayer schedule refresh from the popup");
}

static void FinishPopupHide()
{
    ResetFooterActions(g_popup);
    g_popupSettingsHovered = false;
    g_popupDayHovered = 0;
    g_popupPrayerHovered = -1;
    ResetPrayerIconMotion(g_popup);
    StopPopupAnimation();
    if (g_popup && IsWindow(g_popup))
    {
        KillTimer(g_popup, 1);
        ShowWindow(g_popup, SW_HIDE);
        RestorePopupAnimationVisuals(g_popup, true);
    }
}

static void ResolvePopupAnimationGeometry(HWND taskbar, RECT const &monitorWork)
{
    auto &geometry = g_popupAnimationGeometry;
    geometry = {};
    geometry.x = g_popupTargetX;
    geometry.y = g_popupTargetY;
    geometry.width = g_popupWidth;
    geometry.height = g_popupHeight;
    UINT dpi = taskbar ? GetDpiForWindow(taskbar) : (g_popup ? GetDpiForWindow(g_popup) : 96);
    if (!dpi) dpi = 96;
    geometry.dpiScale = static_cast<double>(dpi) / 96.0;

    RECT bar{};
    if (taskbar && GetWindowRect(taskbar, &bar))
    {
        RECT monitor{};
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST), &mi))
            monitor = mi.rcMonitor;
        const bool horizontal = (bar.right - bar.left) >= (bar.bottom - bar.top);
        if (horizontal)
        {
            const int topDistance = std::abs(bar.top - monitor.top);
            const int bottomDistance = std::abs(monitor.bottom - bar.bottom);
            geometry.dy = topDistance <= bottomDistance ? 1 : -1;
            geometry.dx = 0;
        }
        else
        {
            const int leftDistance = std::abs(bar.left - monitor.left);
            const int rightDistance = std::abs(monitor.right - bar.right);
            geometry.dx = leftDistance <= rightDistance ? 1 : -1;
            geometry.dy = 0;
        }
    }

    RECT work = monitorWork;
    if (work.right <= work.left || work.bottom <= work.top)
    {
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(MonitorFromWindow(taskbar ? taskbar : g_popup, MONITOR_DEFAULTTONEAREST), &mi))
            work = mi.rcMonitor;
    }
    // Limit movement toward the detected taskbar edge to free work-area space.
    // Mawaqit's final placement remains authoritative, including attached layout.
    double available = 0.0;
    if (geometry.dy < 0)
        available = std::max<LONG>(0, work.bottom - (geometry.y + geometry.height));
    else if (geometry.dy > 0)
        available = std::max<LONG>(0, geometry.y - work.top);
    else if (geometry.dx > 0)
        available = std::max<LONG>(0, geometry.x - work.left);
    else
        available = std::max<LONG>(0, work.right - (geometry.x + geometry.width));
    const UINT dpiValue = static_cast<UINT>(std::lround(geometry.dpiScale * 96.0));
    geometry.travel = std::min<double>(MulDiv(22, dpiValue, 96), available);
    geometry.settle = std::min<double>(MulDiv(6, dpiValue, 96), available);
}

static void ConfigurePopupAnimationAlpha(HWND hwnd)
{
    const auto style = popup_animation::SelectedStyle();
    const bool opacityStyle = style == popup_animation::Style::Fade || style == popup_animation::Style::ScaleFade;
    g_popupAnimationGlobalAlpha = opacityStyle && !PopupUsesLayeredAlpha();
    if (!g_popupAnimationGlobalAlpha)
        return; // Per-pixel alpha is multiplied inside PaintPrayerPopup instead.
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (!(exStyle & WS_EX_LAYERED))
    {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
}

static void ApplyPopupAnimationFrame(HWND hwnd, popup_animation::FrameState const &frame)
{
    if (!hwnd || !IsWindow(hwnd))
        return;
    const auto style = popup_animation::SelectedStyle();
    const bool scaleStyle = style == popup_animation::Style::ScaleFade;
    const int width = scaleStyle ? std::max(1, static_cast<int>(std::lround(g_popupWidth * frame.scale))) : g_popupWidth;
    const int height = scaleStyle ? std::max(1, static_cast<int>(std::lround(g_popupHeight * frame.scale))) : g_popupHeight;
    int x = g_popupTargetX - g_popupAnimationGeometry.dx * static_cast<int>(std::lround(frame.offset));
    int y = g_popupTargetY - g_popupAnimationGeometry.dy * static_cast<int>(std::lround(frame.offset));
    if (scaleStyle)
    {
        const int dw = g_popupWidth - width, dh = g_popupHeight - height;
        if (g_popupAnimationGeometry.dx < 0) x = g_popupTargetX + dw;
        else if (g_popupAnimationGeometry.dx > 0) x = g_popupTargetX;
        else x = g_popupTargetX + dw / 2;
        if (g_popupAnimationGeometry.dy < 0) y = g_popupTargetY + dh;
        else if (g_popupAnimationGeometry.dy > 0) y = g_popupTargetY;
        else y = g_popupTargetY + dh / 2;
    }
    SetWindowPos(hwnd, nullptr, x, y, width, height, SWP_NOZORDER | SWP_NOACTIVATE);
    ApplyPopupAnimationRegion(hwnd, frame, width, height);
    g_popupFrameOpacity = std::clamp(frame.opacity, 0.0, 1.0);
    if (g_popupAnimationGlobalAlpha)
        SetLayeredWindowAttributes(hwnd, 0, static_cast<BYTE>(std::lround(255.0 * g_popupFrameOpacity)), LWA_ALPHA);
    InvalidateRect(hwnd, nullptr, FALSE);
    UpdateWindow(hwnd);
}

static void BeginPopupCloseAnimation()
{
    if (!g_popup || !IsWindowVisible(g_popup) || g_popupClosing)
        return;
    g_popupAutoCloseDeadline = 0;
    g_hoverPopupActive = false;
    g_hoverOutsideSince = 0;
    KillTimer(g_popup, 1);
    if (g_footerActionsVisible) ResizeFooterActions(g_popup, 0);
    ResetFooterActions(g_popup);
    if (!g_popupMotionEnabled)
    {
        FinishPopupHide();
        return;
    }

    // A close request during opening cancels that run and snaps back to the
    // stable open state before applying the selected close transition.
    if (g_popupAnimating)
    {
        StopPopupAnimation();
        RestorePopupAnimationVisuals(g_popup, false);
    }
    ConfigurePopupAnimationAlpha(g_popup);
    g_popupAnimationStarted = GetTickCount64();
    g_popupAnimationDuration = popup_animation::DurationMs(popup_animation::SelectedStyle(), true);
    g_popupAnimating = true;
    g_popupClosing = true;
    ApplyPopupAnimationFrame(g_popup,
                             popup_animation::Evaluate(popup_animation::SelectedStyle(), 0.0, true,
                                                       g_popupAnimationGeometry));
    if (!SetTimer(g_popup, kPopupAnimationTimer, 15, nullptr))
    {
        Wh_Log(L"[Mawaqit] Popup close animation timer failed: %lu; hiding immediately", GetLastError());
        FinishPopupHide();
    }
}

static void HidePrayerPopup(bool deactivated = false)
{
    g_popupAutoCloseDeadline = 0;
    g_hoverPopupActive = false;
    g_hoverOutsideSince = 0;
    // Focus loss must hide immediately so the flyout never floats above a new app.
    if (deactivated)
    {
        FinishPopupHide();
        g_popupLastDeactivated = GetTickCount64();
    }
    else
        BeginPopupCloseAnimation();
}
static void BrowsePopupDay(HWND hwnd, int direction)
{
    const auto today = LocalCalendarDay();
    const auto current = std::clamp(g_popupCalendarDay ? g_popupCalendarDay : today, today - 1, today + 1);
    g_popupCalendarDay = std::clamp(current + direction, today - 1, today + 1);
    g_popupPrayerHovered = -1;
    g_bellHovered = -1;
    if (g_prayerNotifications)
    {
        if (auto tooltip = std::exchange(g_footerTooltip, nullptr)) DestroyWindow(tooltip);
        SetupFooterTooltip(hwnd);
    }
    ResetPrayerIconMotion(hwnd);
    g_hoverPopupActive = false;
    g_hoverOutsideSince = 0;
    const int seconds = g_popupAutoCloseSeconds.load();
    g_popupAutoCloseDeadline = seconds > 0 ? GetTickCount64() + static_cast<ULONGLONG>(seconds) * 1000 : 0;
    InvalidateRect(hwnd, nullptr, FALSE);
}

static LRESULT CALLBACK PrayerPopupProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg)
    {
    case WM_ACTIVATE:
        if (LOWORD(wp) == WA_INACTIVE && IsWindowVisible(hwnd))
            HidePrayerPopup(true);
        return 0;
    case WM_MOUSEMOVE:
    {
        const bool hovered = !g_popupClosing && PopupSettingsHit(hwnd, lp);
        if (!g_popupClosing && !g_popupAnimating && PopupFooterHit(hwnd, lp))
            WakeFooterActions(hwnd);
        int dayHovered = 0;
        if (!g_popupClosing && !g_popupAnimating)
        {
            const auto layout = GetPopupGeometry();
            const auto today = LocalCalendarDay();
            for (int direction : {-1, 1})
                if (PopupDayEnabled(direction, today) && PopupRectHit(hwnd, lp, PopupDayButton(layout, direction)))
                    dayHovered = direction;
        }
        if (g_prayerNotifications && !g_popupClosing && !g_popupAnimating) SetupFooterTooltip(hwnd);
        const int bellHovered = !g_popupClosing && !g_popupAnimating ? PrayerBellAt(hwnd, lp) : -1;
        const int prayerHovered = bellHovered < 0 && !g_popupClosing && !g_popupAnimating ? PrayerTrackerHit(hwnd, lp, false) : -1;
        if (hovered != g_popupSettingsHovered || dayHovered != g_popupDayHovered || prayerHovered != g_popupPrayerHovered || bellHovered != g_bellHovered)
        {
            if (hovered || dayHovered || prayerHovered >= 0 || bellHovered >= 0)
            {
                TRACKMOUSEEVENT tracking{sizeof(tracking), TME_LEAVE, hwnd, 0};
                if (!TrackMouseEvent(&tracking)) break;
            }
            g_bellHovered = bellHovered;
            g_popupSettingsHovered = hovered;
            g_popupDayHovered = dayHovered;
            g_popupPrayerHovered = prayerHovered;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        break;
    }
    case WM_MOUSELEAVE:
        if (g_popupSettingsHovered || g_popupDayHovered || g_popupPrayerHovered >= 0 || g_bellHovered >= 0)
        {
            g_bellHovered = -1;
            g_popupSettingsHovered = false;
            g_popupDayHovered = 0;
            g_popupPrayerHovered = -1;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    case WM_LBUTTONUP:
        if (!g_popupClosing && !g_popupAnimating)
        {
            const auto layout = GetPopupGeometry();
            const auto today = LocalCalendarDay();
            for (int direction : {-1, 1})
                if (PopupDayEnabled(direction, today) && PopupRectHit(hwnd, lp, PopupDayButton(layout, direction)))
                {
                    BrowsePopupDay(hwnd, direction);
                    return 0;
                }
        }
        if (!g_popupClosing && !g_popupAnimating)
            if (const int prayer = PrayerBellAt(hwnd, lp); prayer >= 0)
            {
                const unsigned muted = Wh_GetIntValue(kMutedPrayersKey, 0);
                if (Wh_SetIntValue(kMutedPrayersKey, muted ^ (1u << prayer)))
                {
                    if (auto tooltip = std::exchange(g_footerTooltip, nullptr)) DestroyWindow(tooltip);
                    SetupFooterTooltip(hwnd);
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
                return 0;
            }
        if (!g_popupClosing && !g_popupAnimating && TogglePrayerMark(PrayerTrackerHit(hwnd, lp, true)))
        {
            UpdateCountdown();
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        if (!g_popupClosing && !g_popupAnimating)
        {
            if (const int action = FooterActionAt(hwnd, lp))
            {
                RunFooterAction(action);
                return 0;
            }
            if (PopupSettingsHit(hwnd, lp))
            {
                WakeFooterActions(hwnd);
                return 0;
            }
        }
        break;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_XBUTTONDOWN:
    case WM_MOUSEWHEEL:
        g_hoverPopupActive = false;
        g_hoverOutsideSince = 0;
        break;
    case WM_KEYDOWN:
        if (!g_popupClosing && wp == VK_TAB)
        {
            const bool backwards = GetKeyState(VK_SHIFT) < 0;
            g_footerKeyboardFocus = g_footerKeyboardFocus < 0 ? (backwards ? 2 : 0) :
                (g_footerKeyboardFocus + (backwards ? 2 : 1)) % 3;
            WakeFooterActions(hwnd);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        if (!g_popupClosing && g_footerKeyboardFocus >= 0 && (wp == VK_RETURN || wp == VK_SPACE))
        {
            if (g_footerKeyboardFocus > 0) RunFooterAction(g_footerKeyboardFocus);
            else WakeFooterActions(hwnd);
            return 0;
        }
        if (!g_popupClosing && (wp == VK_LEFT || wp == VK_RIGHT))
        {
            BrowsePopupDay(hwnd, wp == VK_LEFT ? -1 : 1);
            return 0;
        }
        if (wp == VK_ESCAPE)
        {
            if (g_footerKeyboardFocus >= 0)
            {
                ResizeFooterActions(hwnd, 0);
                ResetFooterActions(hwnd);
                return 0;
            }
            HidePrayerPopup();
            return 0;
        }
        g_hoverPopupActive = false;
        g_hoverOutsideSince = 0;
        break;
    case WM_PAINT:
        PaintPrayerPopup(hwnd);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_CLOSE:
        HidePrayerPopup();
        return 0;
    case WM_TIMER: {
        if (wp == kFooterActionsTimer)
        {
            TickFooterActions(hwnd);
            return 0;
        }
        if (wp == kPrayerIconTimer)
        {
            if (g_prayerIconTimerRunning) InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        if (wp == kPopupAnimationTimer && g_popupAnimating)
        {
            const ULONGLONG elapsed = GetTickCount64() - g_popupAnimationStarted;
            const double t = std::min(1.0, static_cast<double>(elapsed) / std::max<DWORD>(1, g_popupAnimationDuration));
            const bool closing = g_popupClosing;
            const auto frame = popup_animation::Evaluate(popup_animation::SelectedStyle(), t, closing,
                                                         g_popupAnimationGeometry);
            ApplyPopupAnimationFrame(hwnd, frame);
            if (t >= 1.0)
            {
                StopPopupAnimation();
                if (closing)
                    FinishPopupHide();
                else
                    RestorePopupAnimationVisuals(hwnd, false);
            }
            return 0;
        }
        if (wp == 1)
        {
            if (IsWindowVisible(hwnd) && !g_popupClosing)
            {
                POINT cursor{};
                RECT popupRect{};
                auto anchor = g_popupAnchorPill.get();
                bool pointerKnown = GetCursorPos(&cursor) && GetWindowRect(hwnd, &popupRect);
                bool inside = pointerKnown && (PtInRect(&popupRect, cursor) ||
                              CursorInsidePill(anchor, g_popupAnchorTaskbar));
                ULONGLONG now = GetTickCount64();
                int seconds = g_popupAutoCloseSeconds.load();
                if (inside || !pointerKnown || (g_footerKeyboardFocus >= 0 && GetForegroundWindow() == hwnd))
                {
                    g_hoverOutsideSince = 0;
                    g_popupAutoCloseDeadline = seconds > 0 ? now + static_cast<ULONGLONG>(seconds) * 1000 : 0;
                }
                else
                {
                    if (g_hoverPopupActive && !g_popupAnimating)
                    {
                        if (!g_hoverOutsideSince)
                            g_hoverOutsideSince = now;
                        if (now - g_hoverOutsideSince >= static_cast<ULONGLONG>(g_hoverCloseDelayMs))
                        {
                            HidePrayerPopup();
                            return 0;
                        }
                    }
                    if (g_popupAutoCloseDeadline && now >= g_popupAutoCloseDeadline)
                    {
                        Wh_Log(L"[Mawaqit] Popup auto-close inactivity timeout reached");
                        HidePrayerPopup();
                        return 0;
                    }
                }
            }
            // Hover and auto-close checks need the responsive 50 ms timer; the
            // countdown and schedule do not need 20 full GDI repaints/second.
            ULONGLONG now = GetTickCount64();
            if (now - g_popupLastPeriodicPaint >= 1000)
            {
                g_popupLastPeriodicPaint = now;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
        }
        return 0;
    }
    case WM_DESTROY:
        ResetFooterActions(hwnd);
        ResetPrayerIconMotion(hwnd);
        StopPopupAnimation();
        KillTimer(hwnd, 1);
        if (g_popupBaseRegion)
        {
            DeleteObject(g_popupBaseRegion);
            g_popupBaseRegion = nullptr;
        }
        g_popupAnimationGlobalAlpha = false;
        g_popupFrameOpacity = 1.0;
        if (g_popup == hwnd)
            g_popup = nullptr;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
static wchar_t g_popupClassName[128]{};
static HINSTANCE g_popupClassInstance = nullptr;
static bool g_popupClassRegistered = false;
static void DestroyPrayerPopup()
{
    if (g_popup)
    {
        // A rebuild/unload is a forced close, never an animated transition.
        FinishPopupHide();
        g_popupAutoCloseDeadline = 0;
        g_hoverPopupActive = false;
        g_hoverOutsideSince = 0;
        DestroyWindow(g_popup);
        g_popup = nullptr;
    }
    if (g_popupClassRegistered)
    {
        if (!UnregisterClassW(g_popupClassName, g_popupClassInstance))
            Wh_Log(L"[Mawaqit] Popup class unregister failed: %lu", GetLastError());
        else
            g_popupClassRegistered = false;
    }
}
// Find the painted taskbar background for the popup's owning monitor.
// Unlike the taskbar HWND, this reflects Taskbar Styler's XAML margins.
static bool StyledPopupTaskbarEdge(Grid const &pill, HWND taskbar, bool top, int &edgePx)
{
    if (!pill || !taskbar || g_popupLayout != L"attached")
        return false;
    try
    {
        winrt::Windows::UI::Xaml::DependencyObject root = pill;
        for (int i = 0; i < 20; ++i)
        {
            auto next = VisualTreeHelper::GetParent(root);
            if (!next)
                break;
            root = next;
        }
        struct Node
        {
            winrt::Windows::UI::Xaml::DependencyObject object;
            int depth;
        };
        std::vector<Node> pending{{root, 0}};
        int visited = 0;
        while (!pending.empty() && visited++ < 350)
        {
            auto node = pending.back();
            pending.pop_back();
            auto fe = node.object.try_as<FrameworkElement>();
            if (fe && fe.Name() == L"BackgroundControl" &&
                winrt::get_class_name(node.object) == L"Taskbar.TaskbarBackground")
            {
                const double height = fe.ActualHeight();
                if (height <= 15.0 || !std::isfinite(height))
                    return false;
                auto transform = fe.TransformToVisual(nullptr);
                auto origin = transform.TransformPoint({0, 0});
                const double edgeDip = origin.Y + (top ? height : 0.0);
                if (!std::isfinite(edgeDip))
                    return false;
                RECT bar{};
                if (!GetWindowRect(taskbar, &bar))
                    return false;
                UINT dpi = GetDpiForWindow(taskbar);
                if (!dpi)
                    dpi = 96;
                const double scale = static_cast<double>(dpi) / 96.0;
                const double candidate = bar.top + edgeDip * scale;
                // Reject uninitialized or unrelated visual-tree geometry.
                if (candidate < bar.top - 16 * scale || candidate > bar.bottom + 16 * scale)
                    return false;
                edgePx = static_cast<int>(std::lround(candidate));
                return true;
            }
            if (node.depth >= 12)
                continue;
            int count = VisualTreeHelper::GetChildrenCount(node.object);
            for (int i = count - 1; i >= 0; --i)
                pending.push_back({VisualTreeHelper::GetChild(node.object, i), node.depth + 1});
        }
    }
    catch (...)
    { /* Keep the native HWND fallback during XAML rebuilds. */
    }
    return false;
}

// Reposition an already-visible attached popup without recreating it or
// interfering with entry/exit animation, hover timers, or popup content.
static void RefreshAttachedPopupPositionOnUiThread()
{
    if (g_footerActionsVisible) return;
    if (g_popupLayout != L"attached" || !g_popup || !IsWindowVisible(g_popup) || g_popupAnimating || g_popupClosing ||
        !g_popupAnchorTaskbar || !IsWindow(g_popupAnchorTaskbar))
        return;
    auto pill = g_popupAnchorPill.get();
    if (!pill)
        return;
    RECT bar{}, current{};
    if (!GetWindowRect(g_popupAnchorTaskbar, &bar) || !GetWindowRect(g_popup, &current))
        return;
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(g_popupAnchorTaskbar, MONITOR_DEFAULTTONEAREST), &mi))
        return;
    const bool top = bar.top <= mi.rcMonitor.top + 10;
    int edge = 0;
    if (!StyledPopupTaskbarEdge(pill, g_popupAnchorTaskbar, top, edge))
        return;
    UINT dpi = GetDpiForWindow(g_popupAnchorTaskbar);
    if (!dpi)
        dpi = 96;
    const double scale = static_cast<double>(dpi) / 96.0;
    const int w = current.right - current.left;
    const int h = current.bottom - current.top;
    const int margin = MulDiv(4, dpi, 96);
    int x = current.left;
    try
    {
        auto pt = pill.TransformToVisual(nullptr).TransformPoint({0, 0});
        x = bar.left + static_cast<int>(std::lround((pt.X + pill.ActualWidth() / 2.0) * scale)) - w / 2;
    }
    catch (...)
    {
    }
    int y = top ? edge : edge - h;
    x = std::clamp(x, static_cast<int>(mi.rcMonitor.left) + margin, static_cast<int>(mi.rcMonitor.right) - w - margin);
    y = std::clamp(y, static_cast<int>(mi.rcMonitor.top) + margin, static_cast<int>(mi.rcMonitor.bottom) - h - margin);
    if (x != current.left || y != current.top)
    {
        SetWindowPos(g_popup, nullptr, x, y, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
        g_popupTargetX = x;
        g_popupTargetY = y;
        ResolvePopupAnimationGeometry(g_popupAnchorTaskbar, mi.rcWork);
        Wh_Log(L"[Mawaqit][PopupFit][Live] x=%d y=%d edge=%d top=%d", x, y, edge, top ? 1 : 0);
    }
}

static void TogglePrayerPopup(Grid const &anchorPill, HWND anchorTaskbar, bool hover)
{

    if (!g_enablePopup)
    {
        Wh_Log(L"[Mawaqit] Popup click ignored: disabled by settings");
        return;
    }
    // Avoid reopening immediately after losing activation.
    if (g_popupLastDeactivated && GetTickCount64() - g_popupLastDeactivated < 300)
        return;
    if (g_popup && IsWindowVisible(g_popup))
    {
        if (g_popupClosing)
        {
            // Re-entry during closing cancels the close at a stable endpoint.
            // A later refinement can reverse the current frame seamlessly.
            StopPopupAnimation();
            RestorePopupAnimationVisuals(g_popup, false);
            g_popupClosing = false;
            g_hoverPopupActive = hover;
            g_hoverOutsideSince = 0;
            const int seconds = g_popupAutoCloseSeconds.load();
            g_popupAutoCloseDeadline = seconds > 0
                                           ? GetTickCount64() + static_cast<ULONGLONG>(seconds) * 1000
                                           : 0;
            SetTimer(g_popup, 1, 50, nullptr);
            if (!hover)
            {
                SetForegroundWindow(g_popup);
                SetFocus(g_popup);
            }
            return;
        }
        if (hover)
            return;
        auto currentAnchor = g_popupAnchorPill.get();
        if (g_hoverPopupActive && currentAnchor && currentAnchor == anchorPill && !g_popupClosing)
        {
            g_hoverPopupActive = false;
            g_hoverOutsideSince = 0;
            int seconds = g_popupAutoCloseSeconds.load();
            g_popupAutoCloseDeadline = seconds > 0 ? GetTickCount64() + static_cast<ULONGLONG>(seconds) * 1000 : 0;
            SetForegroundWindow(g_popup);
            SetFocus(g_popup);
            return;
        }
        if (currentAnchor && currentAnchor != anchorPill)
            FinishPopupHide(); // Open against the newly clicked monitor below.
        else
        {
            HidePrayerPopup();
            return;
        }
    }
    if (hover && !g_openPopupOnHover)
        return;
    g_popupCalendarDay = LocalCalendarDay();
    if (!g_popup)
    {

        // Register a unique class per loaded mod instance. A previous Windhawk
        // hot-reload can leave a process-wide class pointing at unloaded code.
        if (!g_popupClassName[0])
        {
            LARGE_INTEGER stamp{};
            QueryPerformanceCounter(&stamp);
            swprintf_s(g_popupClassName, L"MawaqitPopup_%lu_%llX_%p", GetCurrentProcessId(),
                       (unsigned long long)stamp.QuadPart, reinterpret_cast<void *>(&PrayerPopupProc));
        }
        if (!g_popupClassInstance)
        {
            HMODULE module = nullptr;
            if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                    reinterpret_cast<LPCWSTR>(&PrayerPopupProc), &module))
            {
                Wh_Log(L"[Mawaqit] Popup module lookup failed: %lu", GetLastError());
                return;
            }
            g_popupClassInstance = module;
        }
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = PrayerPopupProc;
        wc.hInstance = g_popupClassInstance;
        wc.lpszClassName = g_popupClassName;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        if (!g_popupClassRegistered)
        {
            ATOM atom = RegisterClassExW(&wc);
            Wh_Log(L"[Mawaqit] class-register result=%u error=%lu", (unsigned)atom, atom ? 0 : GetLastError());
            if (!atom)
                return;
            g_popupClassRegistered = true;
        }

        g_popup = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, g_popupClassName, L"Mawaqit Prayer Times", WS_POPUP,
                                  0, 0, 270, 252, nullptr, nullptr, wc.hInstance, nullptr);

        if (!g_popup)
        {
            Wh_Log(L"[Mawaqit] Popup creation failed: %lu", GetLastError());
            return;
        }
    }

    LoadMetadata();

    UpdateCountdown();

    HWND taskbar = anchorTaskbar && IsWindow(anchorTaskbar) ? anchorTaskbar : taskwin::FindCurrentProcessTaskbarWnd();
    RECT bar{};
    if (taskbar)
        GetWindowRect(taskbar, &bar);
    RECT monitor{};
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR mon = MonitorFromWindow(taskbar ? taskbar : g_popup, MONITOR_DEFAULTTONEAREST);
    if (GetMonitorInfoW(mon, &mi))
        monitor = mi.rcMonitor;
    // Win32 window rectangles are physical pixels; XAML coordinates are DIPs.
    UINT dpi = taskbar ? GetDpiForWindow(taskbar) : 96;
    if (!dpi)
        dpi = 96;
    const double scale = static_cast<double>(dpi) / 96.0;
    // The GDI viewport maps the typography-aware logical layout to this scaled
    // physical window, scaling fonts, columns and row spacing together.
    const int w = MulDiv(PopupLogicalWidth() * g_popupScale, dpi, 9600);
    const int h = MulDiv(PopupLogicalHeight() * g_popupScale, dpi, 9600);
    const int edgeGap = g_popupLayout == L"attached" ? 0 : MulDiv(11 * g_popupScale, dpi, 9600);
    const int screenMargin = MulDiv(4, dpi, 96);
    bool top = bar.top <= monitor.top + 10;
    int x = bar.left + (bar.right - bar.left - w) / 2;
    // Center below the XAML pill if possible, otherwise use taskbar center.
    if (anchorPill)
    {
        try
        {
            auto transform = anchorPill.TransformToVisual(nullptr);
            auto pt = transform.TransformPoint({0, 0});
            x = bar.left + (int)std::lround((pt.X + anchorPill.ActualWidth() / 2.0) * scale) - w / 2;
        }
        catch (...)
        {
        }
    }
    int styledEdge = 0;
    const bool styledEdgeFound = StyledPopupTaskbarEdge(anchorPill, taskbar, top, styledEdge);
    int y =
        styledEdgeFound ? (top ? styledEdge : styledEdge - h) : (top ? bar.bottom + edgeGap : bar.top - h - edgeGap);
    g_popupAnchorPill = anchorPill;
    g_popupAnchorTaskbar = taskbar;
    if (g_popupLayout == L"attached")
    {
        Wh_Log(L"[Mawaqit][PopupFit] styled=%d edge=%d y=%d top=%d", styledEdgeFound ? 1 : 0, styledEdge, y,
               top ? 1 : 0);
    }
    g_popupAttachedAtTop = g_popupLayout == L"attached" && top;
    x = std::max<int>(monitor.left + screenMargin, std::min<int>(x, monitor.right - w - screenMargin));
    y = std::max<int>(monitor.top + screenMargin, std::min<int>(y, monitor.bottom - h - screenMargin));
    // Mawaqit computes this final rectangle and the popup shape. The animation
    // engine receives them as immutable destinations and only supplies frames.
    StopPopupAnimation();
    RestorePopupAnimationVisuals(g_popup, false);
    if (g_popupBaseRegion)
    {
        DeleteObject(g_popupBaseRegion);
        g_popupBaseRegion = nullptr;
    }
    g_popupFrameOpacity = 1.0;
    g_popupMotionEnabled = PopupMotionAllowed();
    g_popupTargetX = x;
    g_popupTargetY = y;
    g_popupWidth = w;
    g_popupHeight = h;
    g_popupAnimationStarted = 0;
    g_popupAnimationDuration = 0;
    ResolvePopupAnimationGeometry(taskbar, mi.rcWork);

    // Prepare the final rounded/adaptive shape before applying a transient
    // reveal clip or presentation scale.
    g_popupBaseRegion = CreatePopupShapeRegion(w, h, dpi);
    ConfigurePopupAlpha(g_popup);
    SetWindowPos(g_popup, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE);
    if (g_popupBaseRegion && !SetPopupRegionOwned(g_popup, ClonePopupRegion(g_popupBaseRegion)))
        Wh_Log(L"[Mawaqit][PopupCorners] Failed to install base popup region");
    ConfigurePopupAnimationAlpha(g_popup);
    ConfigurePopupDwmCorners(g_popup);
    ConfigurePopupComposition(g_popup);

    const auto style = popup_animation::SelectedStyle();
    if (g_popupMotionEnabled)
    {
        g_popupAnimating = true;
        g_popupClosing = false;
        g_popupAnimationStarted = GetTickCount64();
        g_popupAnimationDuration = popup_animation::DurationMs(style, false);
        ApplyPopupAnimationFrame(g_popup,
                                 popup_animation::Evaluate(style, 0.0, false, g_popupAnimationGeometry));
        ShowWindow(g_popup, SW_SHOWNOACTIVATE);
        if (!SetTimer(g_popup, kPopupAnimationTimer, 15, nullptr))
        {
            Wh_Log(L"[Mawaqit] Popup open animation timer failed: %lu; showing at final position", GetLastError());
            StopPopupAnimation();
            RestorePopupAnimationVisuals(g_popup, false);
        }
    }
    else
    {
        g_popupAnimating = false;
        g_popupClosing = false;
        ApplyPopupAnimationFrame(g_popup,
                                 popup_animation::Evaluate(style, 1.0, false, g_popupAnimationGeometry));
        ShowWindow(g_popup, SW_SHOWNOACTIVATE);
        RestorePopupAnimationVisuals(g_popup, false);
    }
    InvalidateRect(g_popup, nullptr, FALSE);
    UpdateWindow(g_popup);
    if (!hover)
    {
        SetForegroundWindow(g_popup);
        SetFocus(g_popup);
    }
    g_hoverPopupActive = hover;
    g_hoverOutsideSince = 0;
    g_popupLastPeriodicPaint = GetTickCount64();
    SetTimer(g_popup, 1, 50, nullptr);
    // Arm at open; pointer presence refreshes the deadline until the user leaves.
    int autoClose = g_popupAutoCloseSeconds.load();
    g_popupAutoCloseDeadline = autoClose > 0 ? GetTickCount64() + static_cast<ULONGLONG>(autoClose) * 1000 : 0;
    Wh_Log(L"[Mawaqit][Monitor] Popup opened: taskbar=%p anchor=%s x=%d y=%d auto-close=%d seconds", taskbar,
           anchorTaskbar ? L"secondary" : L"primary", x, y, autoClose);

    InvalidateRect(g_popup, nullptr, FALSE);
}

static constexpr wchar_t kSlotName[] = L"MawaqitTaskbarSlot";
static constexpr wchar_t kLeaseName[] = L"MawaqitTaskbarLease";

static FrameworkElement FindNamed(FrameworkElement const &root, wchar_t const *name, int depth = 0)
{
    if (!root || depth > 24)
        return nullptr;
    if (root.Name() == name)
        return root;
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++)
    {
        auto child = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (auto found = FindNamed(child, name, depth + 1))
            return found;
    }
    return nullptr;
}

static FrameworkElement LiveTaskbarRoot()
{
    HWND wnd = taskwin::FindCurrentProcessTaskbarWnd();
    if (!wnd)
        return nullptr;
    auto xamlRoot = taskxaml::GetTaskbarXamlRoot(wnd);
    return xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>() : nullptr;
}

static Panel LiveTray()
{
    auto root = LiveTaskbarRoot();
    return root ? FindNamed(root, L"SystemTrayFrameGrid").try_as<Panel>() : nullptr;
}

// Locate the application repeater's actual parent for icon-area insertion.
// Do not substitute a tray slot when the XAML hierarchy differs.
static bool FindApplicationRepeater(FrameworkElement const &root, Panel &parent, FrameworkElement &repeater,
                                    int depth = 0)
{
    if (!root || depth > 24)
        return false;
    // Windows 11 taskbar applications are hosted by TaskbarFrameRepeater.
    // Only lease beside a direct child of a supported panel.
    if (auto panel = root.try_as<Panel>())
    {
        for (auto const &child : panel.Children())
        {
            auto element = child.try_as<FrameworkElement>();
            if (element && element.Name() == L"TaskbarFrameRepeater" &&
                slot::Classify(panel) != slot::Kind::Unsupported)
            {
                parent = panel;
                repeater = element;
                return true;
            }
        }
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++)
    {
        auto child = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (child && FindApplicationRepeater(child, parent, repeater, depth + 1))
            return true;
    }
    return false;
}

// Newer taskbars wrap the icon grid in a scroll viewer and place the
// tray inside the repeater. Use that grid for both insertion and geometry.
static Grid ResolveTaskbarOverlayGrid(FrameworkElement const &root)
{
    Panel iconsParent{nullptr};
    FrameworkElement repeater{nullptr};
    if (FindApplicationRepeater(root, iconsParent, repeater))
    {
        if (auto grid = iconsParent.try_as<Grid>();
            grid && grid.Name() == L"RootGrid" && FindNamed(grid, L"SystemTrayFrameGrid"))
            return grid;
    }
    // Preserve the original overlay host on layouts with a separate tray.
    return root.try_as<Grid>();
}

// Center uses a full-width taskbar root Grid overlay rather than a leased
// application/tray slot. Only accept a root that actually spans the taskbar;
// otherwise skip rather than accidentally center inside a small subpanel.
static Panel ResolveCenterParent()
{
    auto root = LiveTaskbarRoot();
    auto grid = ResolveTaskbarOverlayGrid(root);
    HWND wnd = taskwin::FindCurrentProcessTaskbarWnd();
    RECT rect{};
    if (!grid || !wnd || !GetWindowRect(wnd, &rect))
        return nullptr;
    double dpi = (double)GetDpiForWindow(wnd);
    double taskbarWidth = (rect.right - rect.left) * 96.0 / dpi;
    if (taskbarWidth <= 0 || grid.ActualWidth() < taskbarWidth * 0.75)
    {
        Wh_Log(L"[Mawaqit] Center skipped: root Grid width %.1f vs taskbar %.1f DIP", grid.ActualWidth(), taskbarWidth);
        return nullptr;
    }
    Panel iconsParent{nullptr};
    FrameworkElement repeater{nullptr};
    auto tray = FindNamed(root, L"SystemTrayFrameGrid");
    if (!tray || tray.ActualWidth() <= 0 || !FindApplicationRepeater(root, iconsParent, repeater) || !repeater ||
        repeater.ActualWidth() <= 0)
    {
        Wh_Log(L"[Mawaqit] Center waiting for application/tray layout");
        return nullptr;
    }
    return grid;
}

static bool ResolveTraySlot(const Panel &tray, int &index)
{
    if (!tray) return false;
    if (g_position == L"after-tray")
    {
        if (slot::ResolveSlot(tray, slot::Anchor::BeforeShowDesktop, index))
            return true;
        Wh_Log(L"[Mawaqit] Show Desktop anchor unavailable; using before-tray. Tray children: %ls",
               slot::DescribeChildren(tray).c_str());
    }
    return slot::ResolveSlot(tray, slot::Anchor::BeforeIcons, index);
}

static void ReserveTrayPillSpacing(const Grid &box)
{
    if (g_position != L"before-tray" && g_position != L"after-tray")
        return;
    // Keep visual margins inside our own leased slot. A RenderTransform
    // alone does not reserve any space and can paint over the overflow chevron.
    const double visualX = g_attachedPill ? 0.0 : g_margins.left - g_margins.right;
    const double leadingGap = g_position == L"after-tray" ? 5.0 : 0.0;
    constexpr double trailingGap = 8.0;
    box.Margin({leadingGap + std::max(0.0, -visualX), 0.0,
                trailingGap + std::max(0.0, visualX), 0.0});
}

static Panel ResolvePositionParent(int &slotIndex)
{
    slotIndex = -1;
    if (g_position == L"before-icons" || g_position == L"before-start")
    {
        // The stock taskbar repeater occupies a star-sized Grid column. A
        // leased Auto column changes its layout and can displace the entire
        // taskbar. Anchor visually to the first realized button instead.
        auto root = LiveTaskbarRoot();
        auto grid = ResolveTaskbarOverlayGrid(root);
        Panel iconsParent{nullptr};
        FrameworkElement repeater{nullptr};
        if (grid && grid.ActualWidth() > 0 && FindApplicationRepeater(root, iconsParent, repeater) && repeater &&
            repeater.ActualWidth() > 0)
        {
            slotIndex = 0;
            return grid;
        }
        return nullptr;
    }
    if (g_position == L"after-icons")
    {
        // Unlike before-icons, the repeater's column spans nearly the whole
        // taskbar. Use a non-layout-affecting overlay anchored to realized icons.
        auto root = LiveTaskbarRoot();
        auto grid = ResolveTaskbarOverlayGrid(root);
        Panel iconsParent{nullptr};
        FrameworkElement repeater{nullptr};
        if (grid && grid.ActualWidth() > 0 && FindApplicationRepeater(root, iconsParent, repeater) && repeater &&
            repeater.ActualWidth() > 0)
        {
            slotIndex = 0;
            return grid;
        }
        return nullptr;
    }
    if (g_position == L"center")
    {
        auto center = ResolveCenterParent();
        if (center)
            slotIndex = 0;
        return center;
    }
    if (g_position == L"before-tray" || g_position == L"after-tray")
    {
        auto tray = LiveTray();
        if (ResolveTraySlot(tray, slotIndex))
            return tray;
    }
    return nullptr;
}

// Measure the actual button descendants, never the full-width ItemsRepeater host.
// Layout-only containers can extend to the tray even when no button occupies
// that region. A missing measurement is reported as unavailable, not guessed.
static void MeasureTaskbarButtonBounds(FrameworkElement const &node, Grid const &grid, double &right,
                                       unsigned &measured, int depth = 0)
{
    if (!node || depth > 12 || node.Visibility() != Visibility::Visible)
        return;
    auto name = std::wstring(node.Name());
    // Taskbar buttons are represented by named button roots across Windows 11
    // builds. Exclude full-width panels, presenters, and repeater placeholders.
    bool button =
        name.find(L"TaskbarButton") != std::wstring::npos || name.find(L"TaskListButton") != std::wstring::npos;
    if (button && node.ActualWidth() > 8.0 && node.ActualWidth() < 200.0)
    {
        try
        {
            auto pos = node.TransformToVisual(grid).TransformPoint({0, 0});
            if (std::isfinite(pos.X) && pos.X >= 0 && pos.X + node.ActualWidth() <= grid.ActualWidth() + 1.0)
            {
                right = std::max(right, pos.X + node.ActualWidth());
                ++measured;
                return; // Do not count nested content inside the same button.
            }
        }
        catch (...)
        {
        }
    }
    int count = VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i)
    {
        auto child = VisualTreeHelper::GetChild(node, i).try_as<FrameworkElement>();
        if (child)
            MeasureTaskbarButtonBounds(child, grid, right, measured, depth + 1);
    }
}

// Find the leftmost native taskbar button, including Start.
// before-start selects the whole group; before-icons selects applications only.
static void FindBeforeIconsTargets(FrameworkElement const &node, Grid const &grid, FrameworkElement &first,
                                   double &firstLeft, FrameworkElement &lastLaunchButton, double &launchRight,
                                   unsigned &launchCount, int depth = 0)
{
    if (!node || depth > 24 || node.Visibility() != Visibility::Visible)
        return;
    auto name = std::wstring(node.Name());
    auto type = std::wstring(winrt::get_class_name(node));
    bool app = name.find(L"TaskbarButton") != std::wstring::npos || name.find(L"TaskListButton") != std::wstring::npos;
    bool launch =
        name.find(L"LaunchListButton") != std::wstring::npos || type.find(L"LaunchListButton") != std::wstring::npos;
    if ((app || launch) && node.ActualWidth() > 8.0)
    {
        try
        {
            auto pos = node.TransformToVisual(grid).TransformPoint({0, 0});
            double x = static_cast<double>(pos.X);
            double right = x + node.ActualWidth();
            if (std::isfinite(x) && x >= 0 && right <= grid.ActualWidth() + 1.0)
            {
                if (launch)
                {
                    if (right > launchRight)
                    {
                        launchRight = right;
                        lastLaunchButton = node;
                    }
                    ++launchCount;
                }
                if ((g_position == L"before-start" || !launch) && x < firstLeft)
                {
                    firstLeft = x;
                    first = node;
                }
                return;
            }
        }
        catch (...)
        {
        }
    }
    int count = VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i)
    {
        auto child = VisualTreeHelper::GetChild(node, i).try_as<FrameworkElement>();
        if (child)
            FindBeforeIconsTargets(child, grid, first, firstLeft, lastLaunchButton, launchRight, launchCount, depth + 1);
    }
}

// Used by after-icons and dynamic-center as the empty-app fallback. Before-icons
// uses the persistent launch-button reservation below instead.
static void PlacePillAfterLaunchGroup(Grid const &grid, Grid const &pill, double launchRight)
{
    double width = pill.ActualWidth() > 0 ? pill.ActualWidth() : pill.Width();
    auto tray = FindNamed(grid, L"SystemTrayFrameGrid");
    if (!tray || !std::isfinite(width) || width <= 0)
    {
        pill.Visibility(Visibility::Collapsed);
        return;
    }
    double rightLimit = tray.TransformToVisual(grid).TransformPoint({0, 0}).X;
    double left = launchRight + 5.0;
    bool room = left >= 0 && left + width + 5.0 <= rightLimit;
    if (pill.Visibility() != (room ? Visibility::Visible : Visibility::Collapsed))
        pill.Visibility(room ? Visibility::Visible : Visibility::Collapsed);
    if (!room)
        return;
    auto translation = pill.RenderTransform().try_as<TranslateTransform>();
    if (!translation)
    {
        translation = TranslateTransform();
        pill.RenderTransform(translation);
    }
    double centered = (grid.ActualWidth() - width) / 2.0;
    double visualOffset = g_attachedPill ? 0.0
                                         : static_cast<double>(g_margins.left - g_margins.right) +
                                               (g_position == L"before-icons" ? 5.0 : 0.0);
    double offset = left - centered - visualOffset;
    if (std::abs(translation.X() - offset) > 0.01)
        translation.X(offset);
}

// A reservation records only Mawaqit's additive contribution. Releasing it
// subtracts that contribution from the live margin, so increments made by
// other taskbar mods while we were active are retained.
struct ButtonMarginReservation
{
    winrt::weak_ref<FrameworkElement> target;
    double amount = 0.0;
    bool rightSide = false;
    double lastLeft = std::numeric_limits<double>::quiet_NaN();
};

static ButtonMarginReservation g_beforeIconsReservation;
static thread_local std::map<HWND, unsigned> g_beforeIconsDiagnosticPasses;

static void ReleaseButtonMarginReservation(ButtonMarginReservation &reservation, HWND taskbar, wchar_t const *label)
{
    if (auto target = reservation.target.get())
    {
        try
        {
            auto margin = target.Margin();
            double &side = reservation.rightSide ? margin.Right : margin.Left;
            side -= reservation.amount;
            target.Margin(margin);
            Wh_Log(L"[Mawaqit][Reservation] taskbar=%p owner=%s event=release target=%p side=%s amount=%.1f live=%.1f",
                   taskbar, label, winrt::get_abi(target), reservation.rightSide ? L"right" : L"left",
                   reservation.amount, side);
        }
        catch (...)
        {
            Wh_Log(L"[Mawaqit][Reservation] taskbar=%p owner=%s event=release-failed", taskbar, label);
        }
    }
    reservation = {};
}

static bool EnsureButtonMarginReservation(ButtonMarginReservation &reservation, FrameworkElement const &target,
                                          bool rightSide, double requested, HWND taskbar, wchar_t const *label)
{
    if (!target || !std::isfinite(requested) || requested < 0.0 || requested > 800.0)
        return false;
    auto previous = reservation.target.get();
    if (previous && (previous != target || reservation.rightSide != rightSide))
        ReleaseButtonMarginReservation(reservation, taskbar, label);
    if (!reservation.target.get())
    {
        reservation.target = winrt::make_weak(target);
        reservation.rightSide = rightSide;
        reservation.amount = 0.0;
    }
    if (std::abs(reservation.amount - requested) > 0.5)
    {
        try
        {
            auto margin = target.Margin();
            double &side = rightSide ? margin.Right : margin.Left;
            side += requested - reservation.amount;
            target.Margin(margin);
            reservation.amount = requested;
            Wh_Log(L"[Mawaqit][Reservation] taskbar=%p owner=%s event=resize target=%p side=%s amount=%.1f live=%.1f",
                   taskbar, label, winrt::get_abi(target), rightSide ? L"right" : L"left", requested, side);
        }
        catch (...)
        {
            return false;
        }
    }
    return true;
}

struct OccupiedTaskbarInterval
{
    double left;
    double right;
};

static bool IsNativeTaskbarChildName(std::wstring const &name)
{
    return name.find(L"SystemTray") != std::wstring::npos ||
           name.find(L"TaskbarFrameRepeater") != std::wstring::npos ||
           name.find(L"TaskbarButton") != std::wstring::npos ||
           name.find(L"TaskListButton") != std::wstring::npos ||
           name.find(L"LaunchListButton") != std::wstring::npos ||
           name.find(L"ShowDesktop") != std::wstring::npos ||
           name.find(L"Search") != std::wstring::npos ||
           name.find(L"Start") != std::wstring::npos;
}

// Other taskbar mods commonly place their compact widgets as direct children
// of the full-width taskbar root. Treat those visible, bounded children as
// occupied intervals without depending on another mod's name or implementation.
static std::vector<OccupiedTaskbarInterval> FindOccupiedOverlayIntervals(
    Grid const &grid, FrameworkElement const &ownPill, double launchRight, double appLimit, double ownWidth)
{
    std::vector<OccupiedTaskbarInterval> result;
    for (auto const &child : grid.Children())
    {
        auto element = child.try_as<FrameworkElement>();
        if (!element || element.Visibility() != Visibility::Visible || element.ActualWidth() <= 0.0 ||
            element.ActualHeight() <= 8.0 || element.ActualWidth() > std::min(600.0, grid.ActualWidth() * 0.45))
            continue;
        if (winrt::get_abi(element) == winrt::get_abi(ownPill))
            continue;
        auto name = std::wstring(element.Name());
        if (IsNativeTaskbarChildName(name) || name.find(L"Mawaqit") != std::wstring::npos)
            continue;
        try
        {
            auto point = element.TransformToVisual(grid).TransformPoint({0, 0});
            double left = point.X;
            double right = left + element.ActualWidth();
            if (!std::isfinite(left) || !std::isfinite(right) || right <= launchRight || left >= appLimit ||
                right - left > std::max(ownWidth * 3.0, 600.0))
                continue;
            result.push_back({left, right});
        }
        catch (...)
        {
        }
    }
    std::sort(result.begin(), result.end(), [](auto const &a, auto const &b) {
        return a.left < b.left;
    });
    return result;
}

static bool IsIntervalFree(double left, double width, std::vector<OccupiedTaskbarInterval> const &occupied,
                           double gap)
{
    for (auto const &interval : occupied)
        if (left < interval.right + gap && left + width + gap > interval.left)
            return false;
    return true;
}

static double FindFirstFreeOverlayLeft(double start, double width,
                                       std::vector<OccupiedTaskbarInterval> const &occupied, double gap)
{
    double left = start;
    for (auto const &interval : occupied)
    {
        if (left + width + gap <= interval.left)
            break;
        if (left < interval.right + gap && left + width + gap > interval.left)
            left = interval.right + gap;
    }
    return left;
}

static void UpdatePersistentBeforeIconsPlacement(Grid const &grid, Grid const &pill,
                                                  ButtonMarginReservation &reservation, HWND taskbar,
                                                  wchar_t const *label)
{
    auto tray = FindNamed(grid, L"SystemTrayFrameGrid");
    FrameworkElement first{nullptr};
    FrameworkElement lastLaunchButton{nullptr};
    double firstLeft = grid.ActualWidth();
    double launchRight = 0.0;
    unsigned launchCount = 0;
    FindBeforeIconsTargets(grid, grid, first, firstLeft, lastLaunchButton, launchRight, launchCount);
    double width = pill.ActualWidth() > 0.0 ? pill.ActualWidth() : pill.Width();
    if (!tray || !lastLaunchButton || launchCount == 0 || !std::isfinite(width) || width <= 0.0)
    {
        pill.Visibility(Visibility::Collapsed);
        if (!lastLaunchButton || !tray)
            ReleaseButtonMarginReservation(reservation, taskbar, label);
        return;
    }

    double trayLeft = tray.TransformToVisual(grid).TransformPoint({0, 0}).X;
    double appLimit = first ? std::min(firstLeft, trayLeft) : trayLeft;
    constexpr double gap = 5.0;
    double start = launchRight + gap;
    // Before reserving, the first app may still be immediately beside the
    // launch group. Use the tray edge as the potential limit; adding our slot
    // then moves the app area, and the post-layout pass verifies real clearance.
    auto occupied = FindOccupiedOverlayIntervals(grid, pill, launchRight, trayLeft, width);
    double wantedLeft = std::numeric_limits<double>::quiet_NaN();
    if (std::isfinite(reservation.lastLeft) && reservation.lastLeft >= start &&
        reservation.lastLeft + width + gap <= trayLeft && IsIntervalFree(reservation.lastLeft, width, occupied, gap))
        wantedLeft = reservation.lastLeft;
    else
        wantedLeft = FindFirstFreeOverlayLeft(start, width, occupied, gap);

    bool room = std::isfinite(wantedLeft) && wantedLeft >= start && wantedLeft + width + gap <= trayLeft;
    if (!room)
    {
        pill.Visibility(Visibility::Collapsed);
        bool hadReservation = reservation.amount > 0.0;
        ReleaseButtonMarginReservation(reservation, taskbar, label);
        if (hadReservation)
            grid.UpdateLayout();
        Wh_Log(L"[Mawaqit][Placement] taskbar=%p pos=before-icons owner=%s result=no-room launchRight=%.1f appLimit=%.1f pillWidth=%.1f occupied=%u",
               taskbar, label, launchRight, appLimit, width, (unsigned)occupied.size());
        return;
    }

    auto launchMargin = lastLaunchButton.Margin();
    double externalReservation = launchMargin.Right -
        ((reservation.target.get() == lastLaunchButton && reservation.rightSide) ? reservation.amount : 0.0);
    double requiredExtent = wantedLeft + width + gap - launchRight;
    double requested = std::max(0.0, requiredExtent - externalReservation);
    bool reservationChanged = reservation.target.get() != lastLaunchButton || !reservation.rightSide ||
                              std::abs(reservation.amount - requested) > 0.5;
    if (!EnsureButtonMarginReservation(reservation, lastLaunchButton, true, requested, taskbar, label))
    {
        pill.Visibility(Visibility::Collapsed);
        Wh_Log(L"[Mawaqit][Reservation] taskbar=%p owner=%s event=apply-failed", taskbar, label);
        return;
    }
    if (reservationChanged)
        grid.UpdateLayout();

    // Re-measure after reserving: the application repeater may have moved or
    // reflowed. Keep the same launch anchor and choose a free slot in the new gap.
    first = nullptr;
    lastLaunchButton = nullptr;
    firstLeft = grid.ActualWidth();
    launchRight = 0.0;
    launchCount = 0;
    FindBeforeIconsTargets(grid, grid, first, firstLeft, lastLaunchButton, launchRight, launchCount);
    tray = FindNamed(grid, L"SystemTrayFrameGrid");
    if (!tray || !lastLaunchButton || lastLaunchButton != reservation.target.get() || launchCount == 0)
    {
        pill.Visibility(Visibility::Collapsed);
        Wh_Log(L"[Mawaqit][Placement] taskbar=%p pos=before-icons owner=%s result=anchor-changed", taskbar, label);
        return;
    }
    trayLeft = tray.TransformToVisual(grid).TransformPoint({0, 0}).X;
    appLimit = first ? std::min(firstLeft, trayLeft) : trayLeft;
    occupied = FindOccupiedOverlayIntervals(grid, pill, launchRight, trayLeft, width);
    if (!std::isfinite(reservation.lastLeft) || reservation.lastLeft < launchRight + gap ||
        reservation.lastLeft + width + gap > appLimit || !IsIntervalFree(reservation.lastLeft, width, occupied, gap))
        wantedLeft = FindFirstFreeOverlayLeft(launchRight + gap, width, occupied, gap);
    else
        wantedLeft = reservation.lastLeft;
    room = std::isfinite(wantedLeft) && wantedLeft >= launchRight + gap && wantedLeft + width + gap <= appLimit;
    if (!room)
    {
        pill.Visibility(Visibility::Collapsed);
        ReleaseButtonMarginReservation(reservation, taskbar, label);
        grid.UpdateLayout();
        return;
    }

    pill.Visibility(Visibility::Visible);
    auto transform = pill.RenderTransform().try_as<TranslateTransform>();
    if (!transform)
    {
        transform = TranslateTransform();
        pill.RenderTransform(transform);
    }
    double centered = (grid.ActualWidth() - width) / 2.0;
    double visualOffset = g_attachedPill ? 0.0 : static_cast<double>(g_margins.left - g_margins.right) + 5.0;
    double translationX = wantedLeft - centered - visualOffset;
    if (std::abs(transform.X() - translationX) > 0.01)
        transform.X(translationX);
    reservation.lastLeft = wantedLeft;

    unsigned pass = ++g_beforeIconsDiagnosticPasses[taskbar];
    if (pass <= 4 || pass == 8 || pass % 30 == 0)
    {
        double appRight = first ? firstLeft : trayLeft;
        Wh_Log(L"[Mawaqit][Placement] taskbar=%p pass=%u pos=before-icons owner=%s target=%p launchRight=%.1f appLeft=%.1f trayLeft=%.1f pillLeft=%.1f pillWidth=%.1f marginR=%.1f ownReserve=%.1f otherOverlays=%u result=visible",
               taskbar, pass, label, winrt::get_abi(lastLaunchButton), launchRight, appRight, trayLeft,
               wantedLeft, width, lastLaunchButton.Margin().Right, reservation.amount, (unsigned)occupied.size());
    }
}

static void ReleaseBeforeIconsReservation()
{
    ReleaseButtonMarginReservation(g_beforeIconsReservation, taskwin::FindCurrentProcessTaskbarWnd(), L"primary");
}

static void UpdateBeforeIconsOnUiThread()
{
    if ((g_position != L"before-icons" && g_position != L"before-start") || !g_pill)
        return;
    auto root = LiveTaskbarRoot();
    auto grid = ResolveTaskbarOverlayGrid(root);
    if (!grid || grid.ActualWidth() <= 0)
        return;
    HWND taskbar = taskwin::FindCurrentProcessTaskbarWnd();
    if (g_position == L"before-icons")
    {
        try
        {
            UpdatePersistentBeforeIconsPlacement(grid, g_pill, g_beforeIconsReservation, taskbar, L"primary");
        }
        catch (...)
        {
            Wh_Log(L"[Mawaqit][Placement] taskbar=%p pos=before-icons owner=primary measurement-failed", taskbar);
        }
        return;
    }
    Panel iconsParent{nullptr};
    FrameworkElement repeater{nullptr};
    if (!FindApplicationRepeater(root, iconsParent, repeater) || !repeater)
        return;
    try
    {
        double firstLeft = grid.ActualWidth();
        double launchRight = 0.0;
        unsigned launchCount = 0;
        FrameworkElement first{nullptr};
        FrameworkElement lastLaunchButton{nullptr};
        FindBeforeIconsTargets(root, grid, first, firstLeft, lastLaunchButton, launchRight, launchCount);
        double pillWidth = g_pill.ActualWidth();
        if (pillWidth <= 0)
            pillWidth = g_pill.Width();
        if (!first || !std::isfinite(pillWidth) || pillWidth <= 0 || launchCount == 0)
        {
            ReleaseBeforeIconsReservation();
            g_pill.Visibility(Visibility::Collapsed);
            return;
        }
        double centeredLeft = (grid.ActualWidth() - pillWidth) / 2.0;
        // before-start reserves before the first launch/app button. Keep it
        // independent from the persistent before-icons launch-group slot.
        double requestedWidth = pillWidth + 10.0;
        bool reservationChanged = g_beforeIconsReservation.target.get() != first || g_beforeIconsReservation.rightSide ||
                                  std::abs(g_beforeIconsReservation.amount - requestedWidth) > 0.5;
        if (!EnsureButtonMarginReservation(g_beforeIconsReservation, first, false, requestedWidth, taskbar, L"primary"))
        {
            g_pill.Visibility(Visibility::Collapsed);
            return;
        }
        if (reservationChanged)
            grid.UpdateLayout();
        firstLeft = grid.ActualWidth();
        launchRight = 0.0;
        launchCount = 0;
        first = nullptr;
        lastLaunchButton = nullptr;
        FindBeforeIconsTargets(root, grid, first, firstLeft, lastLaunchButton, launchRight, launchCount);
        if (!first || first != g_beforeIconsReservation.target.get() || launchCount == 0)
        {
            g_pill.Visibility(Visibility::Collapsed);
            return;
        }
        double desiredLeft = firstLeft - pillWidth - 5.0;
        // Never draw outside the taskbar; log when Windows has not yet
        // completed the layout or cannot provide sufficient room.
        double visualOffset = g_attachedPill ? 0.0 : static_cast<double>(g_margins.left - g_margins.right) + 5.0;
        double visibleLeft = desiredLeft;
        double minimumLeft = g_position == L"before-start" ? 5.0 : launchRight + 5.0;
        bool room = visibleLeft >= minimumLeft && visibleLeft + pillWidth <= firstLeft - 5.0;
        if (g_pill.Visibility() != (room ? Visibility::Visible : Visibility::Collapsed))
            g_pill.Visibility(room ? Visibility::Visible : Visibility::Collapsed);
        if (room)
        {
            auto transform = g_pill.RenderTransform().try_as<TranslateTransform>();
            if (!transform)
            {
                transform = TranslateTransform();
                g_pill.RenderTransform(transform);
            }
            if (std::abs(transform.X() - (desiredLeft - centeredLeft - visualOffset)) > 0.01)
                transform.X(desiredLeft - centeredLeft - visualOffset);
        }
    }
    catch (...)
    {
        Wh_Log(L"[Mawaqit] Before-icons measurement unavailable; retrying");
    }
}

// Keep the overlay centered until the live application repeater reaches it,
// then translate right, stopping before the tray. Windows icon layout and
// overflow behavior remain unchanged.
static void UpdateDynamicCenterOnUiThread()
{
    if (g_position != L"center" || !g_pill)
        return;
    auto root = LiveTaskbarRoot();
    auto grid = ResolveTaskbarOverlayGrid(root);
    auto tray = LiveTray();
    if (!grid || !tray || grid.ActualWidth() <= 0)
        return;
    Panel iconsParent{nullptr};
    FrameworkElement repeater{nullptr};
    if (!FindApplicationRepeater(root, iconsParent, repeater) || !repeater)
        return;
    try
    {
        auto point = winrt::Windows::Foundation::Point{0, 0};
        auto appOrigin = repeater.TransformToVisual(grid).TransformPoint(point);
        auto trayOrigin = tray.TransformToVisual(grid).TransformPoint(point);
        double pillWidth = g_pill.ActualWidth();
        if (pillWidth <= 0)
            pillWidth = g_pill.Width();
        double centeredLeft = (grid.ActualWidth() - pillWidth) / 2.0;
        // ItemsRepeater can occupy the entire taskbar even when its realized
        // buttons use only a small portion. Measure the realized children.
        double appRight = appOrigin.X;
        unsigned measuredButtons = 0;
        MeasureTaskbarButtonBounds(repeater, grid, appRight, measuredButtons);
        // An empty application list is valid (for example on a desktop with
        // no pinned/running apps). Measure the native launch group instead of
        // treating zero apps as an unfinished layout. Never use repeater width.
        if (measuredButtons == 0)
        {
            FrameworkElement first{nullptr};
            double firstLeft = grid.ActualWidth();
            double launchRight = 0.0;
            unsigned launchCount = 0;
            FrameworkElement lastLaunchButton{nullptr};
            FindBeforeIconsTargets(root, grid, first, firstLeft, lastLaunchButton, launchRight, launchCount);
            if (launchCount == 0)
            {
                g_pill.Visibility(Visibility::Collapsed);
                return; // Neither apps nor launch buttons have valid bounds yet.
            }
            appRight = launchRight;
        }
        double gap = 5.0;
        double maximumLeft = trayOrigin.X - pillWidth - gap;
        double wantedLeft = std::max(centeredLeft, appRight + gap);
        // If the available region is exhausted, hide rather than overlap the
        // system tray or the application buttons. This does not force overflow.
        bool room = maximumLeft >= centeredLeft && wantedLeft <= maximumLeft;
        if (g_pill.Visibility() != (room ? Visibility::Visible : Visibility::Collapsed))
            g_pill.Visibility(room ? Visibility::Visible : Visibility::Collapsed);
        double left = std::min(wantedLeft, maximumLeft);
        if (room)
        {
            auto translation = g_pill.RenderTransform().try_as<TranslateTransform>();
            if (!translation)
            {
                translation = TranslateTransform();
                g_pill.RenderTransform(translation);
            }
            if (std::abs(translation.X() - (left - centeredLeft)) > 0.01)
                translation.X(left - centeredLeft);
        }
    }
    catch (...)
    {
        // Do not disturb the stable anchored positions on unsupported trees.
        Wh_Log(L"[Mawaqit] Dynamic center bounds unavailable; retaining last placement");
    }
}

// After-icons is visually anchored to the last realized taskbar button.
// Never resize or re-column the taskbar's full-width ItemsRepeater.
static void UpdateAfterIconsOnUiThread()
{
    if (g_position != L"after-icons" || !g_pill)
        return;
    auto root = LiveTaskbarRoot();
    auto grid = ResolveTaskbarOverlayGrid(root);
    if (!grid || grid.ActualWidth() <= 0)
        return;
    Panel iconsParent{nullptr};
    FrameworkElement repeater{nullptr};
    if (!FindApplicationRepeater(root, iconsParent, repeater) || !repeater)
        return;
    try
    {
        auto origin = repeater.TransformToVisual(grid).TransformPoint({0, 0});
        double appRight = origin.X;
        unsigned measured = 0;
        MeasureTaskbarButtonBounds(repeater, grid, appRight, measured);
        if (measured == 0)
        {
            FrameworkElement first{nullptr};
            double firstLeft = grid.ActualWidth();
            double launchRight = 0.0;
            unsigned launches = 0;
            FrameworkElement lastLaunchButton{nullptr};
            FindBeforeIconsTargets(root, grid, first, firstLeft, lastLaunchButton, launchRight, launches);
            if (launches > 0)
                PlacePillAfterLaunchGroup(grid, g_pill, launchRight);
            else
                g_pill.Visibility(Visibility::Collapsed);
            return;
        }
        double pillWidth = g_pill.ActualWidth();
        if (pillWidth <= 0)
            pillWidth = g_pill.Width();
        double centeredLeft = (grid.ActualWidth() - pillWidth) / 2.0;
        double desiredLeft = appRight + 5.0;
        double rightLimit = grid.ActualWidth();
        if (auto tray = LiveTray())
        {
            auto trayPos = tray.TransformToVisual(grid).TransformPoint({0, 0});
            rightLimit = trayPos.X;
        }
        bool room = measured > 0 && desiredLeft + pillWidth + 5.0 <= rightLimit;
        if (g_pill.Visibility() != (room ? Visibility::Visible : Visibility::Collapsed))
            g_pill.Visibility(room ? Visibility::Visible : Visibility::Collapsed);
        if (room)
        {
            auto transform = g_pill.RenderTransform().try_as<TranslateTransform>();
            if (!transform)
            {
                transform = TranslateTransform();
                g_pill.RenderTransform(transform);
            }
            if (std::abs(transform.X() - (desiredLeft - centeredLeft)) > 0.01)
                transform.X(desiredLeft - centeredLeft);
        }
    }
    catch (...)
    {
        Wh_Log(L"[Mawaqit] After-icons measurement unavailable; retrying");
    }
}

// Secondary taskbars own independent XAML objects, leases, and event tokens.
// Never reuse the primary widget's XAML objects, lease, or parent.
struct SecondaryClockInstance
{
    HWND taskbar = nullptr;
    std::wstring monitor;
    winrt::weak_ref<Panel> parent;
    winrt::weak_ref<Grid> pill;
    winrt::weak_ref<TextBlock> prayer;
    winrt::weak_ref<Viewbox> prayerIcon;
    std::wstring renderedPrayerIcon;
    winrt::weak_ref<TextBlock> countdown;
    winrt::weak_ref<TextBlock> iqamah;
    winrt::weak_ref<TextBlock> hijri;
    winrt::weak_ref<TextBlock> iqamahShadow;
    winrt::weak_ref<TextBlock> prayerShadow;
    winrt::weak_ref<TextBlock> countdownShadow;
    slot::Lease lease{};
    // Secondary taskbars use the same additive ownership model as primary.
    ButtonMarginReservation beforeReservation;
    winrt::event_token tapToken{};
    bool tapRegistered = false;
    winrt::event_token hoverToken{};
    bool hoverRegistered = false;
    winrt::event_token settingsTapToken{};
    bool settingsTapRegistered{};
    winrt::event_token hoverExitToken{}, hoverPressToken{};
    bool hoverExitRegistered = false, hoverPressRegistered = false;
};
static std::vector<SecondaryClockInstance> g_secondaryClocks;
static constexpr wchar_t kSecondarySlotName[] = L"MawaqitSecondaryClockSlot";
static constexpr wchar_t kSecondaryLeaseName[] = L"MawaqitSecondaryClockLease";
// Defined below, shared by primary and secondary taskbar pill creation.
static double PillSlotHeight(HWND taskbar);
static void RefreshAttachedFitsOnUiThread();
struct AttachedFit
{
    double height;
    double offsetY;
    bool detected;
};
static AttachedFit ResolveAttachedFit(Panel const &insertionParent, HWND taskbar, wchar_t const *monitorLabel);

// The shadow is a second, non-hit-testable TextBlock underneath the actual text.
// It is offset by 1 DIP, with no effect on the foreground color or pill opacity.
static Grid MakePillTextWithShadow(TextBlock const &foreground, TextBlock &shadow)
{
    Grid layer;
    layer.VerticalAlignment(VerticalAlignment::Center);
    shadow = TextBlock();
    shadow.FontSize(foreground.FontSize());
    shadow.FontWeight(foreground.FontWeight());
    shadow.VerticalAlignment(VerticalAlignment::Center);
    shadow.Margin(foreground.Margin());
    shadow.IsHitTestVisible(false);
    shadow.Opacity(0.50);
    SolidColorBrush ink;
    ink.Color(winrt::Windows::UI::Color{255, 0, 0, 0});
    shadow.Foreground(ink);
    TranslateTransform offset;
    offset.X(0.75);
    offset.Y(1.0);
    shadow.RenderTransform(offset);
    layer.Children().Append(shadow);
    layer.Children().Append(foreground);
    return layer;
}

static winrt::Windows::UI::Color ResolvePillIqamahColor(winrt::Windows::UI::Color countdownColor)
{
    // Accent 2 is available for the expanded theme families and SynthWave.
    // Preserve legacy appearance for Windows Default, Custom, and untouched themes.
    if (EffectiveTheme() == L"synthwave-84")
        return Rgb(kSynthWave.secondary);
    ExtendedThemeColors extended{};
    if (TryExtendedThemeColors(EffectiveTheme(), extended))
        return Rgb(extended.secondary);
    return countdownColor;
}

static TextBlock MakeIqamahText(winrt::Windows::UI::Color countdownColor)
{
    TextBlock iqamah;
    iqamah.FontSize((double)g_fontSize * g_iqamahFontScale / 100.0);
    iqamah.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(g_pillFontWeight)});
    iqamah.VerticalAlignment(VerticalAlignment::Center);
    iqamah.Margin({3, 0, 5, 0});
    countdownColor = ResolvePillIqamahColor(countdownColor);
    unsigned rgb;
    if (TryThemeOverride(L"ThemeColorOverrides.Pill.Iqamah", rgb))
        countdownColor = Rgb(rgb);
    SolidColorBrush brush;
    brush.Color(countdownColor);
    iqamah.Foreground(brush);
    return iqamah;
}

// Taskbar-only Lucide geometry, in 24x24 coordinates. The popup renderer is untouched.
static std::wstring PrayerIconGeometry(std::wstring_view style, std::wstring_view name)
{
    if (style == L"mosque")
        // Prayer arch (preview E), on the shared 24-unit icon canvas.
        return L"M5 21 V13 C5 8 10 7 12 3 C14 7 19 8 19 13 V21 "
               L"M8 21 V14 C8 11 11 10 12 8 C13 10 16 11 16 14 V21 M4 21 H20";
    if (style == L"grand-mosque")
        return L"M3 21 V9 L5 6 L7 9 V21 M17 21 V9 L19 6 L21 9 V21 "
               L"M7 21 V15 C7 11 10 10 12 7 C14 10 17 11 17 15 V21 M3 21 H21 "
               L"M10 21 V18 Q12 15 14 18 V21";
    if (style == L"dua")
        // Four upright fingers and an outward thumb on each palm.
        return L"M10 22 C6 22 4 20 3 17 L1.5 13 Q1 11 2.5 11 Q3.5 11 5 14 "
               L"L5 8 Q5 6 6.5 6 Q8 6 8 8 L8 11 L8 5 Q8 3 9.5 3 Q11 3 11 5 "
               L"L11 10 L11 4 Q11 2 12.5 2 Q14 2 14 4 L14 10 L14 7 Q14 5 15.5 5 "
               L"Q17 5 17 7 L17 15 C17 20 14 22 10 22 Z "
               L"M28 22 C32 22 34 20 35 17 L36.5 13 Q37 11 35.5 11 Q34.5 11 33 14 "
               L"L33 8 Q33 6 31.5 6 Q30 6 30 8 L30 11 L30 5 Q30 3 28.5 3 Q27 3 27 5 "
               L"L27 10 L27 4 Q27 2 25.5 2 Q24 2 24 4 L24 10 L24 7 Q24 5 22.5 5 "
               L"Q21 5 21 7 L21 15 C21 20 24 22 28 22 Z";
    if (style == L"crescent-star")
        return L"M19 15 C17 20 13 22 8 20 C2 18 1 11 5 7 Q7 4 11 4 "
               L"C7 7 7 12 10 15 Q14 18 19 15 Z M18 3 L19 6 L22 6 L20 8 L21 11 "
               L"L18 9 L15 11 L16 8 L14 6 L17 6 Z";
    if (style == L"celestial")
    {
        const int index = name.find(L"Fajr") != std::wstring::npos ? 0 :
                          name.find(L"Dhuhr") != std::wstring::npos ? 1 :
                          name.find(L"Asr") != std::wstring::npos ? 2 :
                          name.find(L"Maghrib") != std::wstring::npos ? 3 : -1;
        std::wstring data;
        if (PreviewCelestial(index, [&](std::initializer_list<IconPoint> points) {
            bool first = true;
            for (auto point : points)
            {
                data += first ? L"M" : L"L";
                data += std::to_wstring(point.x) + L" " + std::to_wstring(point.y) + L" ";
                first = false;
            }
        })) return data;
    }
    // Labels include scheduled time (e.g. "Maghrib 18:38").
    if (name.find(L"Fajr") != std::wstring::npos)
        return L"M12 2 V10 M8 6 L12 2 L16 6 M4.93 10.93 L6.34 12.34 M2 18 H4 M20 18 H22 M19.07 10.93 L17.66 12.34 M22 "
               L"22 H2 M8 18 A4 4 0 0 1 16 18";
    if (name.find(L"Dhuhr") != std::wstring::npos)
        return L"M12 2 V4 M12 20 V22 M4.93 4.93 L6.34 6.34 M17.66 17.66 L19.07 19.07 M2 12 H4 M20 12 H22 M4.93 19.07 "
               L"L6.34 17.66 M17.66 6.34 L19.07 4.93 M16 12 A4 4 0 1 1 8 12 A4 4 0 1 1 16 12";
    if (name.find(L"Asr") != std::wstring::npos)
        return L"M12 4 V6 M12 18 V20 M4 12 H6 M18 12 H20 M6.34 6.34 L7.76 7.76 M16.24 16.24 L17.66 17.66 M6.34 17.66 "
               L"L7.76 16.24 M16.24 7.76 L17.66 6.34 M16 12 A4 4 0 1 1 8 12 A4 4 0 1 1 16 12";
    if (name.find(L"Maghrib") != std::wstring::npos)
        return L"M12 2 V10 M8 6 L12 10 L16 6 M4.93 10.93 L6.34 12.34 M2 18 H4 M20 18 H22 M19.07 10.93 L17.66 12.34 M22 "
               L"22 H2 M8 18 A4 4 0 0 1 16 18";
    if (name.find(L"Isha") != std::wstring::npos)
        return L"M20.985 12.486 C19.2 18 16 21 11.514 21 C6.25 21 3 17.25 3 12 C3 7.514 6 4.3 11.514 3.015 C9.2 5.6 9 "
               L"8 9 9 C9 12.5 11.5 15 15 15 C17 15 19 14 20.985 12.486";
    return L"";
}

// The arch occupies more of its canvas than the prayer-period symbols. Keep its
// painted height close to the text's capital height rather than the line box.
static double PillPrayerIconSize()
{
    return g_nextPrayerIconStyle == L"mosque" ? (double)g_fontSize * 0.9 : (double)g_fontSize + 3.0;
}

static double PrayerIconAspect(std::wstring_view style)
{
    return style == L"dua" ? 38.0 / 24.0 : 1.0;
}

static FrameworkElement MakePrayerIconArtwork(std::wstring_view style, std::wstring_view name,
                                               winrt::Windows::UI::Color color)
{
    using namespace winrt::Windows::UI::Xaml::Markup;
    using namespace winrt::Windows::UI::Xaml::Shapes;
    if (style == L"clock")
    {
        TextBlock glyph;
        glyph.FontFamily(FontFamily(L"Segoe Fluent Icons"));
        glyph.FontSize(20);
        glyph.Text(L"\uE917");
        glyph.Foreground(SolidColorBrush(color));
        return glyph;
    }
    Canvas canvas;
    canvas.Width(24 * PrayerIconAspect(style));
    canvas.Height(24);
    Path path;
    // XAML's path mini-language parses the same geometry as the Lucide source.
    auto markup = L"<Path xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' Data='" +
                  PrayerIconGeometry(style,name) + L"' />";
    path = XamlReader::Load(markup).as<Path>();
    SolidColorBrush ink;
    ink.Color(color);
    path.Stroke(ink);
    path.StrokeThickness(style == L"dua" ? 1.25 : 2.0);
    path.StrokeStartLineCap(PenLineCap::Round);
    path.StrokeEndLineCap(PenLineCap::Round);
    path.StrokeLineJoin(PenLineJoin::Round);
    path.Fill(nullptr);
    canvas.Children().Append(path);
    return canvas;
}

static winrt::Windows::UI::Xaml::Controls::Viewbox MakePillPrayerIcon(winrt::Windows::UI::Color color)
{
    color = OverridePillColor(L"ThemeColorOverrides.Pill.Icon", color);
    Viewbox view;
    view.Width(PillPrayerIconSize() * PrayerIconAspect(g_nextPrayerIconStyle));
    view.Height(PillPrayerIconSize());
    view.VerticalAlignment(VerticalAlignment::Center);
    view.Margin({5, 0, 0, 0});
    // TextBlock centers its line box, whose visible glyphs sit slightly lower.
    // Correct the optical center without changing layout height or spacing.
    TranslateTransform opticalOffset;
    opticalOffset.Y((g_nextPrayerIconStyle == L"clock" ? 2.0 : 1.0) +
                    ((double)g_fontSize - 15.0) * 0.08);
    view.RenderTransform(opticalOffset);
    view.Child(MakePrayerIconArtwork(g_nextPrayerIconStyle,g_label,color));
    return view;
}

static void RefreshPillPrayerIcon(Viewbox const &icon, winrt::Windows::UI::Color color)
{
    if (!icon)
        return;
    auto replacement = MakePillPrayerIcon(color);
    auto child = replacement.Child();
    replacement.Child(nullptr);
    icon.Child(nullptr);
    icon.Child(child);
}

static bool PillShowsPrayerText()
{
    return g_showNext && (g_nextPrayerDisplay != L"icon" || g_showNextPrayerTime);
}

static void LogException(PCWSTR context);

// Match Simple Wallpaper Switcher's XAML presenter: tinted surface, inset
// rows, a thin border and rounded presenter and item corners.
static Style PillMenuPresenterStyle()
{
    const auto palette=ResolvePillPalette(EffectiveTheme());
    Style style;
    style.TargetType(winrt::xaml_typename<MenuFlyoutPresenter>());
    auto add=[&](DependencyProperty property,const winrt::Windows::Foundation::IInspectable& value){
        Setter setter;
        setter.Property(property);
        setter.Value(value);
        style.Setters().Append(setter);
    };
    auto mix=[](uint8_t a,uint8_t b){
        return static_cast<uint8_t>((a*72+b*28)/100);
    };
    const auto bg=palette.background, muted=palette.separator;
    add(Control::BackgroundProperty(),SolidColorBrush(winrt::Windows::UI::Color{255,bg.R,bg.G,bg.B}));
    add(Control::ForegroundProperty(),SolidColorBrush(palette.foreground));
    add(Control::BorderBrushProperty(),SolidColorBrush(winrt::Windows::UI::Color{
        255,mix(bg.R,muted.R),mix(bg.G,muted.G),mix(bg.B,muted.B)}));
    add(Control::BorderThicknessProperty(),winrt::box_value(Thickness{1,1,1,1}));
    add(Control::PaddingProperty(),winrt::box_value(Thickness{5,5,5,5}));
    add(Control::CornerRadiusProperty(),winrt::box_value(CornerRadius{10,10,10,10}));
    return style;
}

static bool RequestPrayerTimesRefresh()
{
    if (g_stopping.load() || !g_refreshEvent || !SetEvent(g_refreshEvent))
        return false;
    Wh_Log(L"[Mawaqit] Manual prayer schedule refresh requested");
    return true;
}

static UINT_PTR g_pillMenuActionTimer{};
static winrt::weak_ref<Grid> g_pillMenuActionAnchor;
static HWND g_pillMenuActionTaskbar{};
static bool g_pillMenuActionSettings{};

static void CancelPillMenuAction()
{
    if(g_pillMenuActionTimer)KillTimer(nullptr,g_pillMenuActionTimer);
    g_pillMenuActionTimer=0;
    g_pillMenuActionAnchor={};
    g_pillMenuActionTaskbar=nullptr;
}

static void CALLBACK RunPillMenuAction(HWND,UINT,UINT_PTR id,DWORD)
{
    if(id!=g_pillMenuActionTimer)return;
    const auto anchor=g_pillMenuActionAnchor;
    const auto taskbar=g_pillMenuActionTaskbar;
    const bool settings=g_pillMenuActionSettings;
    CancelPillMenuAction();
    if(g_stopping.load())return;
    try{
        if(settings)OpenNativeSettings();
        else if(auto target=anchor.get()){
            CancelHoverOpen();
            DestroyPrayerPopup();
            TogglePrayerPopup(target,taskbar,false);
        }
    }catch(...){LogException(L"Running clock context menu action");}
}

static void SetPillMenuSurface(const DependencyObject& element,
                               const MenuFlyoutItemBase& firstItem,
                               winrt::Windows::UI::Color background,int depth=0)
{
    if(!element||depth>12)return;
    if(auto presenter=element.try_as<MenuFlyoutPresenter>()){
        const auto items=presenter.Items();
        if(items.Size()&&items.GetAt(0)==firstItem){
            background.A=255;
            presenter.Opacity(1);
            presenter.Background(SolidColorBrush(background));
        }
        return;
    }
    const int count=VisualTreeHelper::GetChildrenCount(element);
    for(int i=0;i<count;++i)
        SetPillMenuSurface(VisualTreeHelper::GetChild(element,i),firstItem,background,depth+1);
}

// The flyout has its own XAML root, so its placement rectangle never
// intersects the taskbar island. All objects belong to the taskbar UI thread.
[[clang::no_destroy]] static winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource g_pillMenuSource{nullptr};
[[clang::no_destroy]] static Grid g_pillMenuRoot{nullptr};
[[clang::no_destroy]] static MenuFlyout g_pillMenu{nullptr};
static winrt::event_token g_pillMenuClosedToken{};

static void ClosePillContextMenu()
{
    if (auto menu = std::exchange(g_pillMenu, nullptr))
    {
        try {
            menu.Closed(g_pillMenuClosedToken);
            menu.Hide();
        }
        catch (...) { LogException(L"Closing clock context menu"); }
    }
    if (g_pillMenuHost) ShowWindow(g_pillMenuHost, SW_HIDE);
}

static void DestroyPillMenuHost()
{
    ClosePillContextMenu();
    if (auto source = std::exchange(g_pillMenuSource, nullptr))
    {
        try { source.Close(); }
        catch (...) { LogException(L"Closing clock menu XAML host"); }
    }
    g_pillMenuRoot = nullptr;
    if (auto host = std::exchange(g_pillMenuHost, nullptr)) DestroyWindow(host);
}

static void EnsurePillMenuHost(int x, int y)
{
    if (g_pillMenuHost) return;
    try
    {
        g_pillMenuHost = CreateWindowExW(WS_EX_TOOLWINDOW, L"STATIC", L"",
            WS_POPUP | WS_CLIPCHILDREN, x, y, 1, 1, nullptr, nullptr,
            GetModuleHandleW(nullptr), nullptr);
        if (!g_pillMenuHost) winrt::throw_last_error();
        g_pillMenuSource = winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource();
        auto native = g_pillMenuSource.as<IDesktopWindowXamlSourceNative>();
        winrt::check_hresult(native->AttachToWindow(g_pillMenuHost));
        HWND island{};
        winrt::check_hresult(native->get_WindowHandle(&island));
        if (!island || !SetWindowPos(island, nullptr, 0, 0, 1, 1,
                SWP_NOACTIVATE | SWP_NOZORDER | SWP_SHOWWINDOW))
            winrt::throw_last_error();
        g_pillMenuRoot = Grid();
        g_pillMenuRoot.Width(1);
        g_pillMenuRoot.Height(1);
        g_pillMenuSource.Content(g_pillMenuRoot);
    }
    catch (...)
    {
        DestroyPillMenuHost();
        throw;
    }
}

static void ShowPillContextMenu(const Grid& pill, HWND taskbar)
{
    using Placement = winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutPlacementMode;
    CancelPillMenuAction();
    ClosePillContextMenu();
    CancelHoverOpen();
    DestroyPrayerPopup();
    if (!taskbar) taskbar = taskwin::FindCurrentProcessTaskbarWnd();
    RECT bar{};
    POINT pt{};
    MONITORINFO monitor{sizeof(monitor)};
    if (!taskbar || !GetWindowRect(taskbar, &bar) ||
        !GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST), &monitor))
        return;

    const auto& bounds = monitor.rcMonitor;
    const UINT dpi = GetDpiForWindow(taskbar);
    const double scale = (dpi ? dpi : 96) / 96.0;
    const int gap = MulDiv(4, dpi ? dpi : 96, 96);
    const auto center = pill.TransformToVisual(nullptr).TransformPoint({
        static_cast<float>(pill.ActualWidth() / 2.0),
        static_cast<float>(pill.ActualHeight() / 2.0)});
    pt.x = bar.left + static_cast<LONG>(std::lround(center.X * scale));
    pt.y = bar.top + static_cast<LONG>(std::lround(center.Y * scale));
    Placement placement;
    if (bar.bottom - bar.top <= bar.right - bar.left)
    {
        const bool top = bar.top - bounds.top < bounds.bottom - bar.bottom;
        int edge = top ? bar.bottom : bar.top;
        int styledEdge{};
        if (StyledPopupTaskbarEdge(pill, taskbar, top, styledEdge)) edge = styledEdge;
        pt.y = top ? edge + gap : edge - gap;
        placement = top ? Placement::Bottom : Placement::Top;
    }
    else
    {
        const bool left = bar.left - bounds.left < bounds.right - bar.right;
        pt.x = left ? bar.right + gap : bar.left - gap;
        placement = left ? Placement::Right : Placement::Left;
    }
    pt.x = std::clamp(pt.x, bounds.left, bounds.right - 1);
    pt.y = std::clamp(pt.y, bounds.top, bounds.bottom - 1);

    try
    {
        EnsurePillMenuHost(pt.x, pt.y);
        auto menu = MenuFlyout();
        const auto palette = ResolvePillPalette(EffectiveTheme());
        g_pillMenuRoot.RequestedTheme(pill.ActualTheme());
        menu.MenuFlyoutPresenterStyle(PillMenuPresenterStyle());
        menu.Placement(placement);
        winrt::weak_ref<Grid> anchor = pill;
        auto pending = std::make_shared<int>(0);
        auto add = [&](PCWSTR label, PCWSTR glyph, int command)
        {
            MenuFlyoutItem item;
            item.Text(localization::Text(label));
            item.Foreground(SolidColorBrush(palette.foreground));
            item.CornerRadius(CornerRadius{5,5,5,5});
            FontIcon icon;
            icon.FontFamily(FontFamily(L"Segoe Fluent Icons"));
            icon.Glyph(glyph);
            item.Icon(icon);
            item.Click([pending, command](auto const&, auto const&) {
                *pending = command;
            });
            menu.Items().Append(item);
        };
        if (g_enablePopup) add(L"Prayer schedule", L"\uE787", 1);
        add(L"Refresh prayer times", L"\uE72C", 3);
        add(L"Settings", L"\uE713", 2);
        g_pillMenuClosedToken = menu.Closed([anchor, taskbar, pending](auto const&, auto const&)
        {
            if (g_pillMenuHost) ShowWindow(g_pillMenuHost, SW_HIDE);
            const int command = std::exchange(*pending, 0);
            if (!command || g_stopping.load()) return;
            if (command == 3)
            {
                if (!RequestPrayerTimesRefresh())
                    Wh_Log(L"[Mawaqit] Could not request prayer schedule refresh");
                return;
            }
            CancelPillMenuAction();
            g_pillMenuActionAnchor = anchor;
            g_pillMenuActionTaskbar = taskbar;
            g_pillMenuActionSettings = command == 2;
            // Wait until XAML's dismiss and focus restoration have unwound.
            g_pillMenuActionTimer = SetTimer(nullptr, 0, 50, RunPillMenuAction);
            if (!g_pillMenuActionTimer) CancelPillMenuAction();
        });
        auto weakMenu = winrt::make_weak(menu);
        menu.Opened([weakMenu, background = palette.background](auto const&, auto const&)
        {
            try
            {
                if (auto opened = weakMenu.get(); opened && g_pillMenuRoot)
                {
                    if (const auto root = g_pillMenuRoot.XamlRoot(); root && opened.Items().Size())
                        for (const auto& popup : VisualTreeHelper::GetOpenPopupsForXamlRoot(root))
                            SetPillMenuSurface(popup.Child(), opened.Items().GetAt(0), background);
                }
            }
            catch (...) { LogException(L"Applying clock context menu surface"); }
        });
        g_pillMenu = menu;
        SetWindowPos(g_pillMenuHost, HWND_TOPMOST, pt.x, pt.y, 1, 1, SWP_NOACTIVATE);
        ShowWindow(g_pillMenuHost, SW_SHOWNORMAL);
        SetForegroundWindow(g_pillMenuHost);
        // Use element placement so XAML centers the presenter on the host.
        // The point overload instead treats the anchor as a context-click.
        menu.as<winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutBase>().ShowAt(g_pillMenuRoot);
    }
    catch (...)
    {
        DestroyPillMenuHost();
        throw;
    }
}

static std::wstring PillPrayerNameText()
{
    if (!PillShowsPrayerText())
        return {};
    if (g_nextPrayerDisplay == L"icon")
        return g_prayerClockTime;
    if (g_prayerLabelWithoutTime.empty()) return localization::Text(g_label);
    const auto label = localization::Text(g_prayerLabelWithoutTime);
    if (!g_showNextPrayerTime || g_prayerClockTime.empty()) return label;
    if (g_prayerLabelWithoutTime == L"Fajr ends")
        return localization::Format(L"footer.heading", L"{prayer} at {time}",
            {{L"{prayer}",label},{L"{time}",g_prayerClockTime}});
    return label + L"  " + g_prayerClockTime;
}

// Auto width is measured in XAML DIPs on the taskbar UI thread. Use representative
// maximum-length countdown and Iqamah strings so the pill does not jitter each second.
// Fixed widths bypass this calculation entirely.
static double EffectivePillWidth()
{
    if (g_width != 0)
        return (double)g_width;

    auto measure = [](std::wstring const &value, double fontSize) -> double {
        TextBlock sample;
        sample.FontSize(fontSize);
        sample.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(g_pillFontWeight)});
        sample.Text(value);
        sample.Measure(winrt::Windows::Foundation::Size{10000.0f, 1000.0f});
        return sample.DesiredSize().Width;
    };

    double width = (double)g_padding.left + g_padding.right;
    if (g_showNext)
    {
        if (PillShowsPrayerText())
        {
            const auto label = PillPrayerNameText();
            const auto sample = g_nextPrayerDisplay == L"icon" ? FormatClockTime(23 * 60 + 59)
                              : g_showNextPrayerTime ? L"Maghrib  " + FormatClockTime(23 * 60 + 59)
                                                     : std::wstring(L"Maghrib");
            width += measure(label.empty() ? sample : label, (double)g_fontSize) + 9.0;
        }
        if (g_showNext && g_nextPrayerDisplay != L"name")
            width += PillPrayerIconSize() * PrayerIconAspect(g_nextPrayerIconStyle) + 5.0;
    }
    if (g_theme == L"custom" && g_showNext && g_showCountdown)
        width += measure(L"|", (double)g_fontSize);
    if (g_showCountdown)
    {
        const double countdownWidth = measure(L"-23:59:59", (double)g_fontSize);
        // Localized status text can exceed the numeric countdown budget.
        // Keep normal ticks stable and widen only while the status is shown.
        const double statusWidth = g_prayerStatus != PrayerStatus::None
            ? measure(PillCountdown(), (double)g_fontSize) : 0.0;
        width += std::max(countdownWidth, statusWidth) + 9.0;
        if (g_showIqamah)
            width += measure(L"+180", (double)g_fontSize * g_iqamahFontScale / 100.0) + 8.0;
    }
    if (!PillHijriDate().empty())
        width += measure(PillHijriDate(), (double)g_fontSize) + 9.0;
    // Leave a small allowance for glyph rounding, borders, and the shadow offset.
    return std::max(32.0, std::ceil(width + 4.0));
}

static void ReleaseSecondaryBeforeReservation(SecondaryClockInstance &instance)
{
    ReleaseButtonMarginReservation(instance.beforeReservation, instance.taskbar, instance.monitor.c_str());
}

static void UpdateSecondaryBeforePosition(SecondaryClockInstance &instance)
{
    auto pill = instance.pill.get();
    auto parent = instance.parent.get();
    auto grid = parent ? parent.try_as<Grid>() : nullptr;
    if (!pill || !grid || grid.ActualWidth() <= 0)
        return;
    if (g_position == L"before-icons")
    {
        try
        {
            UpdatePersistentBeforeIconsPlacement(grid, pill, instance.beforeReservation, instance.taskbar,
                                                 instance.monitor.c_str());
        }
        catch (...)
        {
            pill.Visibility(Visibility::Collapsed);
            Wh_Log(L"[Mawaqit][Placement] taskbar=%p pos=before-icons owner=%s measurement-failed",
                   instance.taskbar, instance.monitor.c_str());
        }
        return;
    }
    try
    {
        FrameworkElement first{nullptr};
        double firstLeft = grid.ActualWidth();
        double launchRight = 0.0;
        unsigned launches = 0;
        FrameworkElement lastLaunchButton{nullptr};
        FindBeforeIconsTargets(grid, grid, first, firstLeft, lastLaunchButton, launchRight, launches);
        double width = pill.ActualWidth() > 0 ? pill.ActualWidth() : pill.Width();
        double requested = width + 10.0;
        if (!first || launches == 0 || !std::isfinite(width) || width <= 0 || requested > 800.0)
        {
            pill.Visibility(Visibility::Collapsed);
            ReleaseSecondaryBeforeReservation(instance);
            return;
        }
        bool reservationChanged = instance.beforeReservation.target.get() != first || instance.beforeReservation.rightSide ||
                                  std::abs(instance.beforeReservation.amount - requested) > 0.5;
        if (!EnsureButtonMarginReservation(instance.beforeReservation, first, false, requested,
                                           instance.taskbar, instance.monitor.c_str()))
        {
            pill.Visibility(Visibility::Collapsed);
            return;
        }
        if (reservationChanged)
            grid.UpdateLayout();
        firstLeft = grid.ActualWidth();
        launchRight = 0.0;
        launches = 0;
        first = nullptr;
        lastLaunchButton = nullptr;
        FindBeforeIconsTargets(grid, grid, first, firstLeft, lastLaunchButton, launchRight, launches);
        if (!first || first != instance.beforeReservation.target.get() || launches == 0)
        {
            pill.Visibility(Visibility::Collapsed);
            return;
        }
        double desired = firstLeft - width - 5.0;
        double minimumLeft = g_position == L"before-start" ? 5.0 : launchRight + 5.0;
        bool room = desired >= minimumLeft && desired + width <= firstLeft - 5.0;
        if (pill.Visibility() != (room ? Visibility::Visible : Visibility::Collapsed))
            pill.Visibility(room ? Visibility::Visible : Visibility::Collapsed);
        if (room)
        {
            auto translation = pill.RenderTransform().try_as<TranslateTransform>();
            if (!translation)
            {
                translation = TranslateTransform();
                pill.RenderTransform(translation);
            }
            double centered = (grid.ActualWidth() - width) / 2.0;
            double visualOffset = g_attachedPill ? 0.0 : static_cast<double>(g_margins.left - g_margins.right) + 5.0;
            if (std::abs(translation.X() - (desired - centered - visualOffset)) > 0.01)
                translation.X(desired - centered - visualOffset);
        }
    }
    catch (...)
    {
        pill.Visibility(Visibility::Collapsed);
        Wh_Log(L"[Mawaqit][Monitor] %s layout retry on %s", g_position.c_str(), instance.monitor.c_str());
    }
}

static void RemoveSecondaryClocksOnUiThread()
{
    CancelHoverOpen();
    for (auto &instance : g_secondaryClocks)
    {
        ReleaseSecondaryBeforeReservation(instance);
        auto pill = instance.pill.get();
        if (pill)
        {
            if (instance.hoverExitRegistered) {
                try {
                    pill.PointerExited(instance.hoverExitToken);
                } catch (...) {} instance.hoverExitRegistered = false;
            }
            if (instance.settingsTapRegistered) {
                try {
                    pill.RightTapped(instance.settingsTapToken);
                } catch (...) {} instance.settingsTapRegistered = false;
            }
            if (instance.hoverPressRegistered) {
                try {
                    pill.PointerPressed(instance.hoverPressToken);
                } catch (...) {} instance.hoverPressRegistered = false;
            }
            if (instance.hoverRegistered)
            {
                try
                {
                    pill.PointerEntered(instance.hoverToken);
                }
                catch (...)
                {
                }
                instance.hoverRegistered = false;
            }
            if (instance.tapRegistered)
            {
                try
                {
                    pill.Tapped(instance.tapToken);
                }
                catch (...)
                {
                }
                instance.tapRegistered = false;
            }
        }
        auto parent = instance.parent.get();
        if (parent)
        {
            for (int i = (int)parent.Children().Size() - 1; i >= 0; --i)
            {
                auto child = parent.Children().GetAt(i).try_as<FrameworkElement>();
                if (child && child.Name() == kSecondarySlotName)
                    parent.Children().RemoveAt(i);
            }
            if (!instance.lease.markerName.empty())
                slot::Release(parent, instance.lease);
        }
    }
    g_secondaryClocks.clear();
}

// A weak reference can remain alive after Explorer detaches a taskbar tree.
// Validate that the tracked pill still belongs to its recorded parent.
static bool SecondaryClockAttachedOnUiThread(SecondaryClockInstance const &instance)
{
    if (!IsWindow(instance.taskbar))
        return false;
    auto parent = instance.parent.get();
    auto pill = instance.pill.get();
    if (!parent || !pill)
        return false;
    try
    {
        for (auto const &child : parent.Children())
            if (child.try_as<Grid>() == pill)
                return true;
    }
    catch (...)
    {
    }
    return false;
}

static void EnsureSecondaryClocksOnUiThread()
{
    if (g_stopping.load() || !g_showSecondaryMonitors)
        return;
    // Retire detached or destroyed secondary instances before rediscovery.
    // Removal uses the existing token-revocation and slot-release path.
    bool stale = false;
    for (auto const &instance : g_secondaryClocks)
        if (!SecondaryClockAttachedOnUiThread(instance))
        {
            stale = true;
            break;
        }
    if (stale)
    {
        Wh_Log(L"[Mawaqit][Monitor] Stale secondary clock detected; rebuilding secondary slots");
        RemoveSecondaryClocksOnUiThread();
    }
    for (auto const &record : mawaqit_monitor_discovery::EnumerateTaskbars())
    {
        if (record.primaryTaskbar || !IsWindow(record.hwnd))
            continue;
        bool existing = false;
        for (auto const &instance : g_secondaryClocks)
            if (instance.taskbar == record.hwnd && SecondaryClockAttachedOnUiThread(instance))
            {
                existing = true;
                break;
            }
        if (existing)
            continue;
        // Resolve the secondary XAML tree without development-only hierarchy dumps.
        auto xamlRoot = taskxaml::GetSecondaryTaskbarXamlRoot(record.hwnd);
        auto root = xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>() : nullptr;
        auto trayElement = root ? FindNamed(root, L"SystemTrayFrameGrid") : nullptr;
        auto parent = trayElement ? trayElement.try_as<Panel>() : nullptr;
        auto kind = parent ? slot::Classify(parent) : slot::Kind::Unsupported;
        if (!parent || kind == slot::Kind::Unsupported)
        {
            continue;
        }
        // Both before positions reserve on their selected native button.
        // Use the full-width root for the overlay; do not lease a Grid column.
        bool overlay = g_position == L"center" || g_position == L"after-icons" || g_position == L"before-start" ||
                       g_position == L"before-icons";
        int index = -1;
        if (overlay)
        {
            auto rootGrid = ResolveTaskbarOverlayGrid(root);
            RECT bar{};
            double expectedWidth = 0;
            if (GetWindowRect(record.hwnd, &bar))
                expectedWidth = (bar.right - bar.left) * 96.0 / std::max(96u, GetDpiForWindow(record.hwnd));
            if (!rootGrid || expectedWidth <= 0 || rootGrid.ActualWidth() < expectedWidth * 0.75)
            {
                Wh_Log(L"[Mawaqit][Monitor] Overlay awaiting full-width secondary root: %s", record.device.c_str());
                continue;
            }
            parent = rootGrid;
        }
        else if (!ResolveTraySlot(parent, index))
            continue;
        Wh_Log(L"[Mawaqit][Monitor] Secondary position: monitor=%s requested=%s mode=%s slot=%d", record.device.c_str(),
               g_position.c_str(), overlay ? L"overlay" : L"lease", index);
        const auto attachedFit = ResolveAttachedFit(parent, record.hwnd, record.device.c_str());
        SecondaryClockInstance instance{};
        instance.taskbar = record.hwnd;
        instance.monitor = record.device;
        if (!overlay && !slot::AcquireAt(parent, index, kSecondaryLeaseName, instance.lease))
            continue;
        try
        {
            Grid box;
            box.Name(kSecondarySlotName);
            ReserveTrayPillSpacing(box);
            box.Width(EffectivePillWidth());
            box.Height(attachedFit.height);
            box.VerticalAlignment(VerticalAlignment::Center);
            Border surface;
            auto palette = ResolvePillPalette(EffectiveTheme());
            surface.Background(CreatePillBackground(palette.background));
            surface.BorderThickness(Thickness{0, 0, 0, 0});
            surface.BorderBrush(nullptr);
            if (g_showPillBorder)
            {
                unsigned int borderRgb;
                auto borderColor = palette.countdown;
                if (TryThemeOverride(L"ThemeColorOverrides.Pill.Border", borderRgb))
                    borderColor = Rgb(borderRgb);
                surface.BorderBrush(CreatePillBorderBrush(borderColor));
                surface.BorderThickness(g_attachedPill ? Thickness{1, 0, 1, 0} : Thickness{1, 1, 1, 1});
            }
            double r = g_attachedPill ? 0.0 : (double)g_cornerRadius;
            surface.CornerRadius({r, r, r, r});
            // Match the primary pill's visual margins and position corrections.
            // Keep the native secondary taskbar slot unchanged.
            double positionOffsetX = 0.0;
            if (g_position == L"before-icons" || g_position == L"before-start")
                positionOffsetX = 5.0;
            TranslateTransform offset;
            offset.X(g_attachedPill ? 0.0 : (double)(g_margins.left - g_margins.right) + positionOffsetX);
            offset.Y(g_attachedPill ? attachedFit.offsetY : (double)(g_margins.top - g_margins.bottom));
            surface.RenderTransform(offset);
            surface.Padding({(double)g_padding.left, g_attachedPill ? 0.0 : (double)g_padding.top,
                             (double)g_padding.right, g_attachedPill ? 0.0 : (double)g_padding.bottom});
            StackPanel content;
            content.Orientation(Orientation::Horizontal);
            content.HorizontalAlignment(HorizontalAlignment::Center);
            content.VerticalAlignment(VerticalAlignment::Center);
            TextBlock prayer;
            prayer.Name(L"MawaqitSecondaryPrayer");
            prayer.FontSize((double)g_fontSize);
            prayer.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(g_pillFontWeight)});
            prayer.Margin({5, 0, 4, 0});
            prayer.VerticalAlignment(VerticalAlignment::Center);
            SolidColorBrush fg;
            fg.Color(palette.foreground);
            prayer.Foreground(fg);
            TextBlock countdown;
            countdown.Name(L"MawaqitSecondaryCountdown");
            countdown.FontSize((double)g_fontSize);
            countdown.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(g_pillFontWeight)});
            countdown.Margin({4, 0, 5, 0});
            countdown.VerticalAlignment(VerticalAlignment::Center);
            SolidColorBrush accent;
            accent.Color(palette.countdown);
            countdown.Foreground(accent);
            TextBlock iqamah = MakeIqamahText(palette.countdown);
            iqamah.Name(L"MawaqitSecondaryIqamah");
            TextBlock iqamahShadow{nullptr};
            TextBlock prayerShadow{nullptr};
            TextBlock countdownShadow{nullptr};
            // Hidden components must not reserve margins or shadow-layer space.
            prayer.Visibility(PillShowsPrayerText() ? Visibility::Visible : Visibility::Collapsed);
            countdown.Visibility(g_showCountdown ? Visibility::Visible : Visibility::Collapsed);
            iqamah.Visibility((g_showCountdown && g_showIqamah) ? Visibility::Visible : Visibility::Collapsed);
            Viewbox prayerIcon{nullptr};
            if (g_showNext && g_nextPrayerDisplay != L"name")
            {
                prayerIcon = MakePillPrayerIcon(palette.foreground);
                prayerIcon.Name(L"MawaqitSecondaryPrayerIcon");
                prayerIcon.Visibility(g_showNext ? Visibility::Visible : Visibility::Collapsed);
                content.Children().Append(prayerIcon);
            }
            if (g_pillTextShadow)
            {
                auto layer = MakePillTextWithShadow(prayer, prayerShadow);
                layer.Visibility(PillShowsPrayerText() ? Visibility::Visible
                                                                                : Visibility::Collapsed);
                content.Children().Append(layer);
            }
            else
                content.Children().Append(prayer);
            if (g_theme == L"custom" && g_showNext && g_showCountdown)
            {
                TextBlock separator;
                separator.Text(L"|");
                separator.FontSize((double)g_fontSize);
                separator.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(g_pillFontWeight)});
                SolidColorBrush separatorBrush;
                separatorBrush.Color(palette.separator);
                separator.Foreground(separatorBrush);
                content.Children().Append(separator);
            }
            if (g_pillTextShadow)
            {
                auto layer = MakePillTextWithShadow(countdown, countdownShadow);
                layer.Visibility(g_showCountdown ? Visibility::Visible : Visibility::Collapsed);
                content.Children().Append(layer);
            }
            else
                content.Children().Append(countdown);
            if (g_pillTextShadow)
            {
                auto layer = MakePillTextWithShadow(iqamah, iqamahShadow);
                layer.Visibility((g_showCountdown && g_showIqamah) ? Visibility::Visible : Visibility::Collapsed);
                content.Children().Append(layer);
            }
            else
                content.Children().Append(iqamah);
            TextBlock hijri;
            hijri.Name(L"MawaqitSecondaryHijri");
            hijri.FontSize((double)g_fontSize);
            hijri.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(g_pillFontWeight)});
            hijri.VerticalAlignment(VerticalAlignment::Center);
            hijri.Margin({4, 0, 5, 0});
            hijri.Foreground(SolidColorBrush(OverridePillColor(L"ThemeColorOverrides.Pill.HijriDate", palette.foreground)));
            hijri.Text(PillHijriDate());
            hijri.Visibility(PillHijriDate().empty() ? Visibility::Collapsed : Visibility::Visible);
            content.Children().Append(hijri);
            surface.Child(content);
            box.Children().Append(surface);
            if (overlay)
            {
                auto grid = parent.try_as<Grid>();
                Grid::SetColumn(box, 0);
                Grid::SetColumnSpan(box, std::max(1, (int)grid.ColumnDefinitions().Size()));
                Grid::SetRow(box, 0);
                Grid::SetRowSpan(box, std::max(1, (int)grid.RowDefinitions().Size()));
                box.HorizontalAlignment(HorizontalAlignment::Center);
                Canvas::SetZIndex(box, 100);
                if (g_position == L"before-start" || g_position == L"before-icons")
                    box.Visibility(Visibility::Collapsed);
                grid.Children().Append(box);
            }
            else if (!slot::PlaceChild(parent, instance.lease, box))
            {
                slot::Release(parent, instance.lease);
                continue;
            }
            // The popup is still shared; anchor refinement follows after the
            // secondary rendering contract is verified on a real machine.
            // Use the event sender rather than strongly capturing the event source.
            // Store each token immediately so partial insertion can revoke it.
            instance.pill = box;
            instance.tapToken = box.Tapped([secondaryTaskbar = record.hwnd](auto const &sender, auto const &) {
                CancelHoverOpen();
                if (auto pill = sender.template try_as<Grid>())
                    TogglePrayerPopup(pill, secondaryTaskbar, false);
            });
            instance.tapRegistered = true;
            instance.hoverToken =
                box.PointerEntered([secondaryTaskbar = record.hwnd](auto const &sender, auto const &) {
                    if (g_openPopupOnHover)
                        if (auto pill = sender.template try_as<Grid>())
                            ScheduleHoverOpen(pill, secondaryTaskbar);
                });
            instance.hoverRegistered = true;
            instance.hoverExitToken = box.PointerExited([](auto const &sender, auto const &) {
                if (auto pill = sender.template try_as<Grid>())
                    CancelHoverForPill(pill);
            });
            instance.hoverExitRegistered = true;
            instance.hoverPressToken = box.PointerPressed([](auto const &sender, auto const &) {
                if (auto pill = sender.template try_as<Grid>())
                    CancelHoverForPill(pill);
            });
            instance.hoverPressRegistered = true;
        instance.settingsTapToken = box.RightTapped([secondaryTaskbar = record.hwnd](auto const& sender, auto const& args) {
            args.Handled(true);
            try {
                if(auto pill=sender.template try_as<Grid>())
                    ShowPillContextMenu(pill,secondaryTaskbar);
            }catch(...){LogException(L"Opening clock context menu");}
        });
        instance.settingsTapRegistered = true;
            instance.parent = parent;
            instance.prayer = prayer;
            instance.prayerIcon = prayerIcon;
            instance.renderedPrayerIcon = g_label;
            instance.countdown = countdown;
            instance.iqamah = iqamah;
            instance.hijri = hijri;
            instance.iqamahShadow = iqamahShadow;
            instance.prayerShadow = prayerShadow;
            instance.countdownShadow = countdownShadow;
            prayer.Text(PillPrayerNameText());
            countdown.Text(g_showCountdown ? PillCountdown() : L"");
            iqamah.Text(PillIqamah());
            if (iqamahShadow)
                iqamahShadow.Text(PillIqamah());
            g_secondaryClocks.push_back(std::move(instance));
            Wh_Log(L"[Mawaqit][Monitor] Secondary clock inserted on %s hwnd=%p", record.device.c_str(), record.hwnd);
        }
        catch (...)
        {
            // Roll back subscriptions before detaching partially inserted XAML.
            if (auto pill = instance.pill.get())
            {
                if (instance.hoverExitRegistered) {
                    try {
                        pill.PointerExited(instance.hoverExitToken);
                    } catch (...) {} instance.hoverExitRegistered = false;
                }
                if (instance.settingsTapRegistered) {
                    try {
                        pill.RightTapped(instance.settingsTapToken);
                    } catch (...) {} instance.settingsTapRegistered = false;
                }
                if (instance.hoverPressRegistered) {
                    try {
                        pill.PointerPressed(instance.hoverPressToken);
                    } catch (...) {} instance.hoverPressRegistered = false;
                }
                if (instance.hoverRegistered)
                {
                    try
                    {
                        pill.PointerEntered(instance.hoverToken);
                    }
                    catch (...)
                    {
                    }
                }
                if (instance.tapRegistered)
                {
                    try
                    {
                        pill.Tapped(instance.tapToken);
                    }
                    catch (...)
                    {
                    }
                }
            }
            for (int i = (int)parent.Children().Size() - 1; i >= 0; --i)
            {
                auto child = parent.Children().GetAt(i).try_as<FrameworkElement>();
                if (child && child.Name() == kSecondarySlotName)
                    parent.Children().RemoveAt(i);
            }
            slot::Release(parent, instance.lease);
            Wh_Log(L"[Mawaqit][Monitor] Secondary insertion failed on %s", record.device.c_str());
        }
    }
}

static void UpdateSecondaryClocksOnUiThread()
{
    EnsureSecondaryClocksOnUiThread();
    const auto prayerValue = PillPrayerNameText();
    const auto countdownValue = g_showCountdown ? PillCountdown() : L"";
    const auto iqamahValue = PillIqamah();
    const auto hijriValue = PillHijriDate();
    auto setTextIfChanged = [](TextBlock const &control, std::wstring const &value) {
        if (control && control.Text() != value)
            control.Text(value);
    };
    for (auto &instance : g_secondaryClocks)
    {
        // Secondary TextBlock weak_refs can expire even while their XAML pill
        // remains attached. Resolve live controls for the recurring tick too,
        // not just for appearance changes (perf.5).
        auto pillRoot = instance.pill.get();
        auto liveText = [&](winrt::weak_ref<TextBlock> const &weak, wchar_t const *name) -> TextBlock {
            if (auto control = weak.get())
                return control;
            if (!pillRoot)
                return nullptr;
            auto walk = [&](auto &&self, DependencyObject const &node, int depth) -> TextBlock {
                if (!node || depth > 16)
                    return nullptr;
                if (auto text = node.try_as<TextBlock>(); text && text.Name() == name)
                    return text;
                int count = VisualTreeHelper::GetChildrenCount(node);
                for (int i = 0; i < count; ++i)
                    if (auto found = self(self, VisualTreeHelper::GetChild(node, i), depth + 1))
                        return found;
                return nullptr;
            };
            return walk(walk, pillRoot, 0);
        };
        // Recover the live secondary icon when its weak reference has expired.
        // Text controls already use this fallback; icons must do so as well.
        if (instance.renderedPrayerIcon != g_label)
        {
            auto icon = instance.prayerIcon.get();
            if (!icon && pillRoot)
            {
                auto findIcon = [&](auto &&self, DependencyObject const &node, int depth) -> Viewbox {
                    if (!node || depth > 16)
                        return nullptr;
                    if (auto view = node.try_as<Viewbox>(); view && view.Name() == L"MawaqitSecondaryPrayerIcon")
                        return view;
                    int count = VisualTreeHelper::GetChildrenCount(node);
                    for (int i = 0; i < count; ++i)
                        if (auto found = self(self, VisualTreeHelper::GetChild(node, i), depth + 1))
                            return found;
                    return nullptr;
                };
                icon = findIcon(findIcon, pillRoot, 0);
                if (icon)
                    instance.prayerIcon = icon;
            }
            if (icon)
            {
                RefreshPillPrayerIcon(icon, ResolvePillPalette(EffectiveTheme()).foreground);
                instance.renderedPrayerIcon = g_label;
            }
        }
        if (auto prayer = liveText(instance.prayer, L"MawaqitSecondaryPrayer"))
            setTextIfChanged(prayer, prayerValue);
        if (auto countdown = liveText(instance.countdown, L"MawaqitSecondaryCountdown"))
            setTextIfChanged(countdown, countdownValue);
        if (auto iqamah = liveText(instance.iqamah, L"MawaqitSecondaryIqamah"))
            setTextIfChanged(iqamah, iqamahValue);
        if (auto hijri = liveText(instance.hijri, L"MawaqitSecondaryHijri"))
        {
            setTextIfChanged(hijri, hijriValue);
            hijri.Visibility(hijriValue.empty() ? Visibility::Collapsed : Visibility::Visible);
        }
        if (auto shadow = instance.iqamahShadow.get())
            setTextIfChanged(shadow, iqamahValue);
        if (auto shadow = instance.prayerShadow.get())
            setTextIfChanged(shadow, prayerValue);
        if (auto shadow = instance.countdownShadow.get())
            setTextIfChanged(shadow, countdownValue);
        if (g_width == 0)
            if (auto pill = instance.pill.get())
                pill.Width(EffectivePillWidth());
        if (g_position == L"before-start" || g_position == L"before-icons")
            UpdateSecondaryBeforePosition(instance);
        if ((g_position == L"center" || g_position == L"after-icons") && instance.pill.get())
        {
            try
            {
                auto pill = instance.pill.get();
                auto grid = instance.parent.get().try_as<Grid>();
                if (!grid || grid.ActualWidth() <= 0)
                    continue;
                double width = pill.ActualWidth() > 0 ? pill.ActualWidth() : pill.Width();
                double centered = (grid.ActualWidth() - width) / 2.0;
                double desired = centered;
                auto tray = FindNamed(grid, L"SystemTrayFrameGrid");
                double trayLeft = grid.ActualWidth();
                if (tray)
                    trayLeft = tray.TransformToVisual(grid).TransformPoint({0, 0}).X;
                Panel iconsParent{nullptr};
                FrameworkElement repeater{nullptr};
                double appRight = 0;
                bool measured = false;
                if (FindApplicationRepeater(grid, iconsParent, repeater) && repeater)
                {
                    appRight = repeater.TransformToVisual(grid).TransformPoint({0, 0}).X;
                    int count = VisualTreeHelper::GetChildrenCount(repeater);
                    for (int i = 0; i < count; ++i)
                    {
                        auto child = VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
                        if (!child || child.Visibility() != Visibility::Visible || child.ActualWidth() <= 0 ||
                            child.ActualWidth() > 400)
                            continue;
                        auto p = child.TransformToVisual(grid).TransformPoint({0, 0});
                        if (std::isfinite(p.X) && p.X >= 0 && p.X + child.ActualWidth() <= grid.ActualWidth() + 1)
                        {
                            appRight = std::max(appRight, p.X + child.ActualWidth());
                            measured = true;
                        }
                    }
                }
                if (!measured && g_position == L"after-icons")
                {
                    FrameworkElement first{nullptr};
                    double firstLeft = grid.ActualWidth();
                    double launchRight = 0.0;
                    unsigned launches = 0;
                    FrameworkElement lastLaunchButton{nullptr};
                    FindBeforeIconsTargets(grid, grid, first, firstLeft, lastLaunchButton, launchRight, launches);
                    if (launches > 0)
                        PlacePillAfterLaunchGroup(grid, pill, launchRight);
                    else
                        pill.Visibility(Visibility::Collapsed);
                    continue;
                }
                desired = g_position == L"after-icons" ? appRight + 5.0 : std::max(centered, appRight + 5.0);
                bool room = measured && desired + width + 5.0 <= trayLeft;
                if (pill.Visibility() != (room ? Visibility::Visible : Visibility::Collapsed))
                    pill.Visibility(room ? Visibility::Visible : Visibility::Collapsed);
                if (room)
                {
                    auto translation = pill.RenderTransform().try_as<TranslateTransform>();
                    if (!translation)
                    {
                        translation = TranslateTransform();
                        pill.RenderTransform(translation);
                    }
                    if (std::abs(translation.X() - (desired - centered)) > 0.01)
                        translation.X(desired - centered);
                }
            }
            catch (...)
            {
                Wh_Log(L"[Mawaqit][Monitor] Secondary overlay layout retry");
            }
        }
    }
}

static void RemoveOnUiThread()
{
    DestroyPillMenuHost();
    CancelPillMenuAction();
    CancelHoverOpen();
    RemoveSecondaryClocksOnUiThread();
    DestroyPrayerPopup();
    if (g_pill)
    {
        if (g_hoverExitRegistered) {
            try {
                g_pill.PointerExited(g_hoverExitToken);
            } catch (...) {} g_hoverExitRegistered = false;
        }
        if (g_settingsTapRegistered) {
            try {
                g_pill.RightTapped(g_settingsTapToken);
            } catch (...) {} g_settingsTapRegistered = false;
        }
        if (g_hoverPressRegistered) {
            try {
                g_pill.PointerPressed(g_hoverPressToken);
            } catch (...) {} g_hoverPressRegistered = false;
        }
        if (g_hoverRegistered)
        {
            try
            {
                g_pill.PointerEntered(g_hoverToken);
            }
            catch (...)
            {
            }
            g_hoverRegistered = false;
        }
        if (g_tapRegistered)
        {
            try
            {
                g_pill.Tapped(g_tapToken);
            }
            catch (...)
            {
            }
            g_tapRegistered = false;
        }
    }
    ReleaseBeforeIconsReservation();
    auto parent = g_parent.get();
    if (!parent)
        parent = LiveTray();
    if (parent)
    {
        for (int i = (int)parent.Children().Size() - 1; i >= 0; --i)
        {
            auto fe = parent.Children().GetAt(i).try_as<FrameworkElement>();
            if (fe && fe.Name() == kSlotName)
                parent.Children().RemoveAt(i);
        }
        if (!g_lease.markerName.empty())
        {
            if (!slot::Release(parent, g_lease))
                Wh_Log(L"[Mawaqit] Could not release old lease; taskbar may have rebuilt");
        }
    }
    g_placeholder = {};
    g_parent = {};
    g_lease = {};
    g_prayerText = nullptr;
    g_prayerIcon = nullptr;
    g_primaryRenderedPrayerIcon.clear();
    g_countdownText = nullptr;
    g_iqamahText = nullptr;
    g_hijriText = nullptr;
    g_iqamahShadow = nullptr;
    g_prayerShadow = nullptr;
    g_countdownShadow = nullptr;
    g_pill = nullptr;
}

// Attached mode uses the owning taskbar's actual height in XAML DIPs.
// Floating mode keeps the legacy 30 DIP / explicit height behavior.
// Prefer the styled background container over the native taskbar allocation.
// All coordinates are XAML DIPs in the insertion parent's local coordinate space.
// A failed or ambiguous lookup preserves the previous full-height behavior.
static AttachedFit ResolveAttachedFit(Panel const &insertionParent, HWND taskbar, wchar_t const *monitorLabel)
{
    const double fallback = PillSlotHeight(taskbar);
    AttachedFit result{fallback, 0.0, false};
    if (!g_attachedPill || !insertionParent)
        return result;
    try
    {
        winrt::Windows::UI::Xaml::DependencyObject root = insertionParent;
        for (int i = 0; i < 14; ++i)
        {
            auto next = VisualTreeHelper::GetParent(root);
            if (!next)
                break;
            root = next;
        }
        struct Node
        {
            winrt::Windows::UI::Xaml::DependencyObject object;
            int depth;
        };
        std::vector<Node> pending{{root, 0}};
        int visited = 0;
        while (!pending.empty() && visited++ < 350)
        {
            auto node = pending.back();
            pending.pop_back();
            auto fe = node.object.try_as<FrameworkElement>();
            if (fe && fe.Name() == L"BackgroundControl" &&
                winrt::get_class_name(node.object) == L"Taskbar.TaskbarBackground")
            {
                double height = fe.ActualHeight();
                double parentHeight = insertionParent.ActualHeight();
                if (height > 15.0 && height <= fallback && parentHeight > 0.0)
                {
                    auto transform = fe.TransformToVisual(insertionParent);
                    auto origin = transform.TransformPoint(winrt::Windows::Foundation::Point{0, 0});
                    // The pill slot is vertically centered in its insertion parent.
                    double offset = origin.Y + (height - parentHeight) / 2.0;
                    if (std::isfinite(offset) && std::abs(offset) <= fallback)
                    {
                        // Cover the full styled background when borderless. With side
                        // borders, extend one physical pixel above and below it to
                        // close rasterization gaps. Keep the content vertically centered.
                        const double pixelDip = 96.0 / std::max(96u, GetDpiForWindow(taskbar));
                        const double fittedHeight = height + (g_showPillBorder ? 2.0 * pixelDip : 0.0);
                        result = {fittedHeight, offset, true};
                        if (monitorLabel)
                            Wh_Log(L"[Mawaqit][AttachedFit] %s background=%.1f fitted=%.1f parent=%.1f y=%.1f "
                                   L"correction=%.1f",
                                   monitorLabel, height, fittedHeight, parentHeight, origin.Y, offset);
                    }
                }
                break;
            }
            if (node.depth >= 12)
                continue;
            int count = VisualTreeHelper::GetChildrenCount(node.object);
            for (int i = count - 1; i >= 0; --i)
                pending.push_back({VisualTreeHelper::GetChild(node.object, i), node.depth + 1});
        }
    }
    catch (...)
    { /* Windows builds/themes may expose different XAML trees. */
    }
    if (!result.detected && monitorLabel)
        Wh_Log(L"[Mawaqit][AttachedFit] %s fallback=%.1f", monitorLabel, fallback);
    return result;
}

// Re-evaluate styled taskbar bounds on the existing countdown UI cadence.
// Update the live XAML controls in place; do not release slots or reinsert pills.
static void RefreshAttachedFitsOnUiThread()
{
    if (!g_attachedPill || g_stopping.load())
        return;
    auto apply = [](Panel const &parent, Grid const &box, HWND hwnd, wchar_t const *label) {
        if (!parent || !box || !hwnd)
            return;
        auto fit = ResolveAttachedFit(parent, hwnd, nullptr);
        if (!fit.detected)
            return; // Preserve the last valid fit during theme transitions.
        bool changed = std::abs(box.Height() - fit.height) > 0.1;
        if (changed)
            box.Height(fit.height);
        for (auto const &child : box.Children())
        {
            auto surface = child.try_as<Border>();
            if (!surface)
                continue;
            auto transform = surface.RenderTransform().try_as<TranslateTransform>();
            if (transform && std::abs(transform.Y() - fit.offsetY) > 0.1)
            {
                transform.Y(fit.offsetY);
                changed = true;
            }
            break;
        }
        if (changed)
            Wh_Log(L"[Mawaqit][AttachedFit][Live] %s height=%.1f offset=%.1f", label, fit.height, fit.offsetY);
    };
    if (g_showPrimaryMonitor)
        apply(g_parent.get(), g_pill, taskwin::FindCurrentProcessTaskbarWnd(), L"primary");
    for (auto const &instance : g_secondaryClocks)
        apply(instance.parent.get(), instance.pill.get(), instance.taskbar, instance.monitor.c_str());
}

static double PillSlotHeight(HWND taskbar)
{
    if (!g_attachedPill)
        return g_pillHeight > 0 ? (double)g_pillHeight : 30.0;
    RECT bounds{};
    if (taskbar && GetWindowRect(taskbar, &bounds) && bounds.bottom > bounds.top)
        return (bounds.bottom - bounds.top) * 96.0 / std::max(96u, GetDpiForWindow(taskbar));
    return 48.0; // Temporary fallback until the taskbar window is available.
}

static void InsertOnUiThread()
{
    if (g_stopping.load())
        return;
    if (!g_showPrimaryMonitor)
    {
        Wh_Log(L"[Mawaqit][Monitor] Primary clock disabled by settings");
        UpdateSecondaryClocksOnUiThread();
        return;
    }
    int slotIndex = -1;
    auto parent = ResolvePositionParent(slotIndex);
    if (!parent)
    {
        Wh_Log(L"[Mawaqit] Position parent unavailable: %s", g_position.c_str());
        return;
    }
    if (slot::Classify(parent) == slot::Kind::Unsupported)
    {
        Wh_Log(L"[Mawaqit] Unsupported tray panel: %s", slot::ClassName(parent).c_str());
        return;
    }
    // Existing slot? This prevents duplicates during repeated initialization.
    for (auto child : parent.Children())
    {
        auto fe = child.try_as<FrameworkElement>();
        if (fe && fe.Name() == kSlotName)
        {
            Wh_Log(L"[Mawaqit] Slot already exists");
            return;
        }
    }
    const auto attachedFit = ResolveAttachedFit(parent, taskwin::FindCurrentProcessTaskbarWnd(), L"primary");
    // Slot is resolved from the selected position before creating XAML content.
    // Layout settings are DIPs, so XAML performs monitor DPI scaling.
    double dpi = 96.0;
    if (auto wnd = taskwin::FindCurrentProcessTaskbarWnd())
        dpi = (double)GetDpiForWindow(wnd);
    double widthDip = EffectivePillWidth();
    Grid box;
    box.Name(kSlotName);
    ReserveTrayPillSpacing(box);
    box.Width(widthDip);
    box.Height(attachedFit.height);
    box.HorizontalAlignment(HorizontalAlignment::Center);
    box.VerticalAlignment(VerticalAlignment::Center);
    auto palette = ResolvePillPalette(EffectiveTheme());
    Border pillSurface;
    pillSurface.Background(CreatePillBackground(palette.background));
    pillSurface.BorderThickness(Thickness{0, 0, 0, 0});
    pillSurface.BorderBrush(nullptr);
    if (g_showPillBorder)
    {
        unsigned int borderRgb;
        auto borderColor = palette.countdown;
        if (TryThemeOverride(L"ThemeColorOverrides.Pill.Border", borderRgb))
            borderColor = Rgb(borderRgb);
        pillSurface.BorderBrush(CreatePillBorderBrush(borderColor));
        pillSurface.BorderThickness(g_attachedPill ? Thickness{1, 0, 1, 0} : Thickness{1, 1, 1, 1});
    }
    double radius = g_attachedPill ? 0.0 : (double)g_cornerRadius;
    pillSurface.CornerRadius({radius, radius, radius, radius});
    // Position offsets are visual only; the native slot remains reserved.
    // Add subtle position-specific spacing without overriding custom margins.
    double positionOffsetX = 0.0;
    if (g_position == L"before-icons" || g_position == L"before-start")
        positionOffsetX = 5.0; // Equivalent to additional margins: 10, 0, 5, 0.
    TranslateTransform offset;
    offset.X(g_attachedPill ? 0.0 : (double)(g_margins.left - g_margins.right) + positionOffsetX);
    offset.Y(g_attachedPill ? attachedFit.offsetY : (double)(g_margins.top - g_margins.bottom));
    pillSurface.RenderTransform(offset);
    pillSurface.Padding({(double)g_padding.left, g_attachedPill ? 0.0 : (double)g_padding.top, (double)g_padding.right,
                         g_attachedPill ? 0.0 : (double)g_padding.bottom});
    pillSurface.HorizontalAlignment(HorizontalAlignment::Stretch);
    pillSurface.VerticalAlignment(VerticalAlignment::Stretch);
    // XAML text controls in the native taskbar layout.
    StackPanel content;
    content.Orientation(Orientation::Horizontal);
    content.HorizontalAlignment(HorizontalAlignment::Center);
    content.VerticalAlignment(VerticalAlignment::Center);
    TextBlock prayer;
    prayer.FontSize((double)g_fontSize);
    prayer.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(g_pillFontWeight)});
    prayer.VerticalAlignment(VerticalAlignment::Center);
    prayer.Margin({5, 0, 4, 0});
    SolidColorBrush foreground;
    foreground.Color(palette.foreground);
    prayer.Foreground(foreground);
    TextBlock countdown;
    countdown.FontSize((double)g_fontSize);
    countdown.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(g_pillFontWeight)});
    countdown.VerticalAlignment(VerticalAlignment::Center);
    countdown.Margin({4, 0, 5, 0});
    SolidColorBrush accent;
    accent.Color(palette.countdown);
    countdown.Foreground(accent);
    prayer.Text(localization::Text(L"Loading..."));
    countdown.Text(L"--:--");
    TextBlock iqamah = MakeIqamahText(palette.countdown);
    TextBlock iqamahShadow{nullptr};
    TextBlock prayerShadow{nullptr};
    TextBlock countdownShadow{nullptr};
    // Hidden components must not reserve margins or shadow-layer space.
    prayer.Visibility(PillShowsPrayerText() ? Visibility::Visible : Visibility::Collapsed);
    countdown.Visibility(g_showCountdown ? Visibility::Visible : Visibility::Collapsed);
    iqamah.Visibility((g_showCountdown && g_showIqamah) ? Visibility::Visible : Visibility::Collapsed);
    Viewbox prayerIcon{nullptr};
    if (g_showNext && g_nextPrayerDisplay != L"name")
    {
        prayerIcon = MakePillPrayerIcon(palette.foreground);
        prayerIcon.Visibility(g_showNext ? Visibility::Visible : Visibility::Collapsed);
        content.Children().Append(prayerIcon);
    }
    if (g_pillTextShadow)
    {
        auto layer = MakePillTextWithShadow(prayer, prayerShadow);
        layer.Visibility(PillShowsPrayerText() ? Visibility::Visible : Visibility::Collapsed);
        content.Children().Append(layer);
    }
    else
        content.Children().Append(prayer);
    if (g_theme == L"custom" && g_showNext && g_showCountdown)
    {
        TextBlock separator;
        separator.Text(L"|");
        separator.FontSize((double)g_fontSize);
        separator.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(g_pillFontWeight)});
        separator.VerticalAlignment(VerticalAlignment::Center);
        separator.Margin({0, 0, 0, 0});
        SolidColorBrush separatorBrush;
        separatorBrush.Color(palette.separator);
        separator.Foreground(separatorBrush);
        content.Children().Append(separator);
    }
    if (g_pillTextShadow)
    {
        auto layer = MakePillTextWithShadow(countdown, countdownShadow);
        layer.Visibility(g_showCountdown ? Visibility::Visible : Visibility::Collapsed);
        content.Children().Append(layer);
    }
    else
        content.Children().Append(countdown);
    if (g_pillTextShadow)
    {
        auto layer = MakePillTextWithShadow(iqamah, iqamahShadow);
        layer.Visibility((g_showCountdown && g_showIqamah) ? Visibility::Visible : Visibility::Collapsed);
        content.Children().Append(layer);
    }
    else
        content.Children().Append(iqamah);
    TextBlock hijri;
    hijri.FontSize((double)g_fontSize);
    hijri.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(g_pillFontWeight)});
    hijri.VerticalAlignment(VerticalAlignment::Center);
    hijri.Margin({4, 0, 5, 0});
    hijri.Foreground(SolidColorBrush(OverridePillColor(L"ThemeColorOverrides.Pill.HijriDate", palette.foreground)));
    hijri.Text(PillHijriDate());
    hijri.Visibility(PillHijriDate().empty() ? Visibility::Collapsed : Visibility::Visible);
    content.Children().Append(hijri);
    pillSurface.Child(content);
    box.Children().Append(pillSurface);
    if (g_position == L"center" || g_position == L"after-icons" ||
        (g_position == L"before-icons" || g_position == L"before-start"))
    {
        // A full-width Grid child is horizontally centered, then dynamically shifted.
        // It owns no grid column and must not change existing taskbar layout.
        // The pill remains the only hit-testable part of this overlay.
        auto grid = parent.try_as<Grid>();
        if (!grid)
            return;
        Grid::SetColumn(box, 0);
        Grid::SetColumnSpan(box, std::max(1, (int)grid.ColumnDefinitions().Size()));
        Grid::SetRow(box, 0);
        Grid::SetRowSpan(box, std::max(1, (int)grid.RowDefinitions().Size()));
        box.HorizontalAlignment(HorizontalAlignment::Center);
        box.VerticalAlignment(VerticalAlignment::Center);
        Canvas::SetZIndex(box, 100);
        grid.Children().Append(box);
    }
    else
    {
        if (!slot::AcquireAt(parent, slotIndex, kLeaseName, g_lease))
        {
            Wh_Log(L"[Mawaqit] Lease acquisition failed");
            return;
        }
        bool placed = false;
        try
        {
            placed = slot::PlaceChild(parent, g_lease, box);
        }
        catch (...)
        {
            slot::Release(parent, g_lease);
            throw;
        }
        if (!placed)
        {
            slot::Release(parent, g_lease);
            return;
        }
    }
    g_placeholder = box;
    g_pill = box;
    try
    {
        g_tapToken = box.Tapped([](auto const &, auto const &) {
            CancelHoverOpen();
            TogglePrayerPopup(g_pill, nullptr, false);
        });
        g_tapRegistered = true;
        g_hoverToken = box.PointerEntered([](auto const &, auto const &) {
            if (g_openPopupOnHover)
                ScheduleHoverOpen(g_pill, nullptr);
        });
        g_hoverRegistered = true;
        g_hoverExitToken = box.PointerExited([](auto const &sender, auto const &) {
            if (auto pill = sender.template try_as<Grid>())
                CancelHoverForPill(pill);
        });
        g_hoverExitRegistered = true;
        g_hoverPressToken = box.PointerPressed([](auto const &sender, auto const &) {
            if (auto pill = sender.template try_as<Grid>())
                CancelHoverForPill(pill);
        });
        g_hoverPressRegistered = true;
        g_settingsTapToken = box.RightTapped([](auto const& sender, auto const& args) {
            args.Handled(true);
            try {
                if(auto pill=sender.template try_as<Grid>())
                    ShowPillContextMenu(pill,nullptr);
            }catch(...){LogException(L"Opening clock context menu");}
        });
        g_settingsTapRegistered = true;
    }
    catch (...)
    {
        // Roll back a partially registered primary pill before propagating.
        if (g_hoverExitRegistered) {
            try {
                box.PointerExited(g_hoverExitToken);
            } catch (...) {} g_hoverExitRegistered = false;
        }
        if (g_settingsTapRegistered) {
            try {
                box.RightTapped(g_settingsTapToken);
            } catch (...) {} g_settingsTapRegistered = false;
        }
        if (g_hoverPressRegistered) {
            try {
                box.PointerPressed(g_hoverPressToken);
            } catch (...) {} g_hoverPressRegistered = false;
        }
        if (g_hoverRegistered)
        {
            try
            {
                box.PointerEntered(g_hoverToken);
            }
            catch (...)
            {
            }
            g_hoverRegistered = false;
        }
        if (g_tapRegistered)
        {
            try
            {
                box.Tapped(g_tapToken);
            }
            catch (...)
            {
            }
            g_tapRegistered = false;
        }
        throw;
    }
    g_prayerText = prayer;
    g_prayerIcon = prayerIcon;
    g_primaryRenderedPrayerIcon = g_label;
    g_countdownText = countdown;
    g_iqamahText = iqamah;
    g_hijriText = hijri;
    g_iqamahShadow = iqamahShadow;
    g_prayerShadow = prayerShadow;
    g_countdownShadow = countdownShadow;
    g_parent = parent;
    UpdateDynamicCenterOnUiThread();
    UpdateAfterIconsOnUiThread();
    UpdateBeforeIconsOnUiThread();
    UpdateCountdown();
    UpdateSecondaryClocksOnUiThread();
    prayer.Text(PillPrayerNameText());
    countdown.Text(g_showCountdown ? PillCountdown() : L"");
    iqamah.Text(PillIqamah());
    if (iqamahShadow)
        iqamahShadow.Text(PillIqamah());
    if (prayerShadow)
        prayerShadow.Text(PillPrayerNameText());
    if (countdownShadow)
        countdownShadow.Text(g_showCountdown ? PillCountdown() : L"");
    Wh_Log(L"[Mawaqit] Native XAML position %s inserted: %d physical px, %.1f DIP, DPI %.0f", g_position.c_str(),
           g_width, widthDip, dpi);
}

static void LogException(PCWSTR context)
{
    try
    {
        throw;
    }
    catch (winrt::hresult_error const &e)
    {
        Wh_Log(L"[Mawaqit] %s failed HRESULT 0x%08X: %s", context, (unsigned)e.code().value, e.message().c_str());
    }
    catch (...)
    {
        Wh_Log(L"[Mawaqit] %s failed", context);
    }
}

static bool OnTaskbarThread(folder_menus_dispatch::ThreadProc proc)
{
    HWND wnd = taskwin::FindCurrentProcessTaskbarWnd();
    return wnd && folder_menus_dispatch::RunFromWindowThread(wnd, proc, nullptr, L"Windhawk_Mawaqit_TaskbarDispatch");
}

// Explorer can inject the mod before creating its taskbar HWNDs. Bootstrap
// waits for ownership rather than permanently skipping workers at AfterInit.
static DWORD WINAPI ScheduleWorker(void *);
static DWORD WINAPI CountdownWorker(void *);
static DWORD WINAPI StartWorker(void *)
{
    bool workersStarted = false;
    // Keep the bootstrap bounded for file-manager Explorer processes.
    for (int i = 0; i < 40 && !g_stopping.load(); ++i)
    {
        if (!mawaqit_monitor_discovery::EnumerateTaskbars().empty())
        {
            if (!workersStarted)
            {
                workersStarted = true;
                // Only the Explorer that owns the taskbar can have a sender.
                // Clear any registration left by a previous interrupted run.
                RemovePrayerToastIdentity();
                RestorePrayerToastIdentityAtStartup();
                mawaqit_monitor_discovery::LogInventory();
                Wh_Log(L"[Mawaqit] Taskbar ownership detected; starting workers");
                if (!g_stopping.load())
                {
                    g_updateWorker = CreateThread(nullptr, 0, ScheduleWorker, nullptr, 0, nullptr);
                    if (!g_updateWorker)
                        Wh_Log(L"[Mawaqit] Failed to start schedule worker: error=%lu", GetLastError());
                    g_countdownWorker = CreateThread(nullptr, 0, CountdownWorker, nullptr, 0, nullptr);
                    if (!g_countdownWorker)
                        Wh_Log(L"[Mawaqit] Failed to start countdown worker: error=%lu", GetLastError());
                }
            }
            bool dispatched = OnTaskbarThread([](void *) {
                InsertOnUiThread();
            });
            // Secondary-only configurations intentionally have no primary placeholder.
            if (dispatched && (g_placeholder.get() || !g_showPrimaryMonitor))
                return 0;
        }
        if (WaitForSingleObject(g_stopEvent, 1500) != WAIT_TIMEOUT)
            break;
    }
    return 0;
}
static HANDLE g_worker = nullptr;

// Runs only on the taskbar XAML thread. Re-resolve the live parent rather
// than trusting weak references to the previous taskbar visual tree.
static void EnsureTaskbarSlotOnUiThread()
{
    if (g_stopping.load())
        return;
    if (!g_showPrimaryMonitor)
    {
        UpdateSecondaryClocksOnUiThread();
        g_taskbarRebuildPending.store(false, std::memory_order_release);
        return;
    }
    int index = -1;
    auto parent = ResolvePositionParent(index);
    if (!parent)
        return; // New taskbar tree may still be initializing.
    // A matching name alone isn't sufficient: it might be a leftover slot
    // from a detached instance. Verify the tracked XAML object and parent.
    bool present = false;
    auto tracked = g_placeholder.get();
    auto trackedParent = g_parent.get();
    if (tracked && trackedParent == parent)
    {
        for (auto const &child : parent.Children())
            if (child.try_as<FrameworkElement>() == tracked)
            {
                present = true;
                break;
            }
    }
    if (present && g_showPrimaryMonitor)
    {
        UpdateSecondaryClocksOnUiThread();
        g_taskbarRebuildPending.store(false, std::memory_order_release);
        return;
    }
    Wh_Log(L"[Mawaqit] Taskbar slot missing after recreation; restoring");
    RemoveOnUiThread();
    InsertOnUiThread();
    // Keep checking if insertion was deferred because the tree is incomplete.
    g_taskbarRebuildPending.store(false, std::memory_order_release);
}

static void LoadModSettings();
static void ApplyPendingSettingsOnUiThread()
{
    if (g_stopping.load() || !g_settingsPending.exchange(false, std::memory_order_acq_rel))
        return;
    try
    {
        LoadModSettings();
        InvalidatePopupPaletteCache();
        // Removal destroys the popup immediately, so don't schedule a closing
        // animation or re-arm an auto-close timer for a soon-to-be-dead window.
        RemoveOnUiThread();
        InsertOnUiThread();
        Wh_Log(L"[Mawaqit] Pending settings applied on taskbar thread");
    }
    catch (...)
    {
        // Keep the request for the next countdown tick if rebuilding throws.
        g_settingsPending.store(true, std::memory_order_release);
        LogException(L"Applying pending settings");
    }
}

// Recolor the existing XAML objects in place. Do not release taskbar leases.
static void RefreshPillAppearanceOnUiThread()
{
    auto palette = ResolvePillPalette(EffectiveTheme());
    auto recolor = [&](Grid const &box, TextBlock const &prayer, TextBlock const &countdown, TextBlock const &iqamah,
                       TextBlock const &hijri, Viewbox const &icon) {
        if (box)
        {
            for (auto const &child : box.Children())
            {
                auto surface = child.try_as<Border>();
                if (!surface)
                    continue;
                surface.Background(CreatePillBackground(palette.background));
                if (g_showPillBorder)
                {
                    unsigned int borderRgb;
                    auto borderColor = palette.countdown;
                    if (TryThemeOverride(L"ThemeColorOverrides.Pill.Border", borderRgb))
                        borderColor = Rgb(borderRgb);
                    surface.BorderBrush(CreatePillBorderBrush(borderColor));
                    surface.BorderThickness(g_attachedPill ? Thickness{1, 0, 1, 0} : Thickness{1, 1, 1, 1});
                }
                else
                {
                    surface.BorderThickness(Thickness{0, 0, 0, 0});
                    surface.BorderBrush(nullptr);
                }
            }
        }
        if (prayer)
            prayer.Foreground(SolidColorBrush(palette.foreground));
        if (countdown)
            countdown.Foreground(SolidColorBrush(palette.countdown));
        if (hijri)
            hijri.Foreground(SolidColorBrush(OverridePillColor(L"ThemeColorOverrides.Pill.HijriDate", palette.foreground)));
        if (iqamah)
        {
            auto color = ResolvePillIqamahColor(palette.countdown);
            unsigned rgb;
            if (TryThemeOverride(L"ThemeColorOverrides.Pill.Iqamah", rgb))
                color = Rgb(rgb);
            iqamah.Foreground(SolidColorBrush(color));
        }
        if (icon)
            RefreshPillPrayerIcon(icon, palette.foreground);
    };
    recolor(g_pill, g_prayerText, g_countdownText, g_iqamahText, g_hijriText, g_prayerIcon);
    unsigned updated = g_pill ? 1 : 0;
    for (auto &instance : g_secondaryClocks)
    {
        auto box = instance.pill.get();
        if (!box)
            continue;
        // The secondary XAML controls can outlive their projected weak_ref handles.
        // Locate the live controls under the still-attached pill instead of trusting
        // weak_ref::get() during an appearance transition.
        auto findLiveText = [&](wchar_t const *name) -> TextBlock {
            auto walk = [&](auto &&self, DependencyObject const &node, int depth) -> TextBlock {
                if (!node || depth > 16)
                    return nullptr;
                if (auto text = node.try_as<TextBlock>(); text && text.Name() == name)
                    return text;
                int count = VisualTreeHelper::GetChildrenCount(node);
                for (int i = 0; i < count; ++i)
                {
                    if (auto found = self(self, VisualTreeHelper::GetChild(node, i), depth + 1))
                        return found;
                }
                return nullptr;
            };
            return walk(walk, box, 0);
        };
        auto prayer = findLiveText(L"MawaqitSecondaryPrayer");
        auto countdown = findLiveText(L"MawaqitSecondaryCountdown");
        auto iqamah = findLiveText(L"MawaqitSecondaryIqamah");
        auto hijri = findLiveText(L"MawaqitSecondaryHijri");
        recolor(box, prayer, countdown, iqamah, hijri, instance.prayerIcon.get());
        ++updated;
    }
    Wh_Log(L"[Mawaqit][Appearance] refreshed=%u theme=%s systemLight=%d appLight=%d", updated, EffectiveTheme().c_str(),
           WindowsSystemLightMode(), WindowsLightMode());
}

static void UpdateClockOnUiThread()
{
    if (g_stopping.load())
        return;
    ApplyPendingSettingsOnUiThread();
    // Windows can reapply XAML theme resources after its registry values change.
    // Retry appearance application on the next two countdown UI passes, without
    // touching taskbar slots or rebuilding controls.
    static unsigned appearanceSettleTicks = 0;
    // The countdown worker already visits the UI thread regularly. Detect
    // actual mode transitions without adding another worker or window hook.
    static int previousSystemLight = -1;
    static int previousAppLight = -1;
    static COLORREF previousAccent = CLR_INVALID;
    int currentSystemLight = WindowsSystemLightMode() ? 1 : 0;
    int currentAppLight = WindowsLightMode() ? 1 : 0;
    COLORREF currentAccent = WindowsAccentColor();
    if (previousSystemLight < 0)
    {
        previousSystemLight = currentSystemLight;
        previousAppLight = currentAppLight;
        previousAccent = currentAccent;
        Wh_Log(L"[Mawaqit][Appearance] initial systemLight=%d appLight=%d accent=#%02X%02X%02X", currentSystemLight,
               WindowsLightMode(), GetRValue(currentAccent), GetGValue(currentAccent), GetBValue(currentAccent));
    }
    else if (previousSystemLight != currentSystemLight || previousAppLight != currentAppLight ||
             previousAccent != currentAccent)
    {
        Wh_Log(L"[Mawaqit][Appearance] change systemLight=%d->%d accent=#%02X%02X%02X->#%02X%02X%02X",
               previousSystemLight, currentSystemLight, GetRValue(previousAccent), GetGValue(previousAccent),
               GetBValue(previousAccent), GetRValue(currentAccent), GetGValue(currentAccent), GetBValue(currentAccent));
        Wh_Log(L"[Mawaqit][Appearance] appLight=%d->%d", previousAppLight, currentAppLight);
        previousSystemLight = currentSystemLight;
        previousAppLight = currentAppLight;
        previousAccent = currentAccent;
        if (g_theme == L"system" || g_dynamicLightDarkMode)
        {
            InvalidatePopupPaletteCache();
            RefreshPillAppearanceOnUiThread();
            appearanceSettleTicks = 3;
            if (g_popup && IsWindow(g_popup))
                InvalidateRect(g_popup, nullptr, FALSE);
        }
    }
    if (appearanceSettleTicks != 0)
    {
        const unsigned pass = 4 - appearanceSettleTicks;
        --appearanceSettleTicks;
        // The first retry is deferred until the next UI update; do not run
        // twice in the same tick as the initial appearance change.
        if (pass > 1)
        {
            RefreshPillAppearanceOnUiThread();
            Wh_Log(L"[Mawaqit][Appearance][Settle] retry=%u remaining=%u", pass - 1, appearanceSettleTicks);
        }
    }
    // Check occasionally even without a StartTaskbar notification: some
    // Windows shell changes replace the XAML tree through other paths.
    static unsigned healthTick = 0;
    if (g_taskbarRebuildPending.exchange(false, std::memory_order_acq_rel) || ++healthTick >= 5)
    {
        healthTick = 0;
        EnsureTaskbarSlotOnUiThread();
    }
    // Poll styled geometry every two seconds, including after Taskbar Styler edits.
    static unsigned attachedFitTick = 0;
    if (++attachedFitTick >= 2)
    {
        attachedFitTick = 0;
        RefreshAttachedFitsOnUiThread();
        RefreshAttachedPopupPositionOnUiThread();
    }
    UpdateCountdown();
    CheckPrayerNotifications();
    const auto prayerValue = PillPrayerNameText();
    const auto countdownValue = g_showCountdown ? PillCountdown() : L"";
    const auto iqamahValue = PillIqamah();
    const auto hijriValue = PillHijriDate();
    auto setTextIfChanged = [](TextBlock const &control, std::wstring const &value) {
        if (control && control.Text() != value)
            control.Text(value);
    };
    auto prayer = g_prayerText;
    auto countdown = g_countdownText;
    if (g_prayerIcon && g_primaryRenderedPrayerIcon != g_label)
    {
        RefreshPillPrayerIcon(g_prayerIcon, ResolvePillPalette(EffectiveTheme()).foreground);
        g_primaryRenderedPrayerIcon = g_label;
    }
    if (prayer)
        setTextIfChanged(prayer, prayerValue);
    if (countdown)
        setTextIfChanged(countdown, countdownValue);
    if (g_iqamahText)
        setTextIfChanged(g_iqamahText, iqamahValue);
    if (g_hijriText)
    {
        setTextIfChanged(g_hijriText, hijriValue);
        const auto desiredVisibility = hijriValue.empty() ? Visibility::Collapsed : Visibility::Visible;
        if (g_hijriText.Visibility() != desiredVisibility)
            g_hijriText.Visibility(desiredVisibility);
    }
    if (g_iqamahShadow)
        setTextIfChanged(g_iqamahShadow, iqamahValue);
    if (g_prayerShadow)
        setTextIfChanged(g_prayerShadow, prayerValue);
    if (g_countdownShadow)
        setTextIfChanged(g_countdownShadow, countdownValue);
    if (g_width == 0 && g_pill)
    {
        const double desiredWidth = EffectivePillWidth();
        if (std::abs(g_pill.Width() - desiredWidth) > 0.01)
            g_pill.Width(desiredWidth);
    }
    UpdateDynamicCenterOnUiThread();
    UpdateAfterIconsOnUiThread();
    UpdateBeforeIconsOnUiThread();
    UpdateSecondaryClocksOnUiThread();
}

// XAML DispatcherTimer did not tick in the taskbar's hosting context on the
// tested Windows build. A Win32 waitable worker supplies the cadence; all
// TextBlock writes still execute on the owning taskbar/XAML thread.
static DWORD WINAPI CountdownWorker(void *)
{
    while (!g_stopping.load())
    {
        DWORD wait = WaitForSingleObject(g_stopEvent, 1000);
        if (wait != WAIT_TIMEOUT)
            break;
        if (g_stopping.load())
            break;
        if (!OnTaskbarThread([](void *) { UpdateClockOnUiThread(); }))
        {
            static unsigned failures = 0;
            if (++failures <= 3 || failures % 60 == 0)
                Wh_Log(L"[Mawaqit] Countdown UI dispatch failed (%u)", failures);
        }
        if (!g_stopping.load())
            DeliverPendingPrayerToasts();
    }
    return 0;
}

// Return remaining cache lifetime only when it belongs to the selected mosque,
// includes today's date, and both cache files are present.
static DWORD FreshScheduleCacheRemainingMs(const std::wstring &mosque, int hours)
{
    try
    {
        std::wstring dir = CacheDir();
        if (dir.empty())
            return 0;
        std::wstring slug;
        NativeUpdater::normalize(mosque, slug);
        std::ifstream metadata((dir + L"\\metadata.json").c_str(), std::ios::binary);
        if (!metadata)
            return 0;
        std::string json((std::istreambuf_iterator<char>(metadata)), std::istreambuf_iterator<char>());
        if (json.size() > 65536)
            return 0;
        NativeUpdater::Parser parser{json};
        auto root = parser.value();
        if (root.key("mosqueIdentifier").s != NativeUpdater::narrow(slug))
            return 0;
        // One-time metadata upgrade when Hijri is enabled. Existing schedule
        // caches predate the mosque's hijriAdjustment field.
        bool hijriEnabled;
        AcquireSRWLockShared(&g_settingsLock);
        hijriEnabled = g_hijriMode != L"off" || g_popupHijriMode != L"off";
        ReleaseSRWLockShared(&g_settingsLock);
        auto adjustmentIt = root.o.find("hijriAdjustment");
        if (hijriEnabled && (adjustmentIt == root.o.end() || adjustmentIt->second.kind != NativeUpdater::J::Str))
        {
            Wh_Log(L"[Mawaqit][Hijri] Cached adjustment unavailable; refreshing mosque metadata");
            return 0;
        }
        SYSTEMTIME now;
        GetLocalTime(&now);
        if (root.key("scheduleYear").s != std::to_string(now.wYear))
            return 0;
        std::wstring schedulePath = dir + L"\\schedule.txt";
        std::ifstream schedule(schedulePath.c_str(), std::ios::binary);
        if (!schedule)
            return 0;
        std::string header;
        if (!std::getline(schedule, header) || header != "# Emberveil Mawaqit schedule v4")
            return 0;
        std::string today = NativeUpdater::date(now.wYear, now.wMonth, now.wDay) + "|";
        bool found = false;
        std::string line;
        while (std::getline(schedule, line))
            if (line.compare(0, today.size(), today) == 0)
            {
                found = true;
                break;
            }
        if (!found)
            return 0;
        WIN32_FILE_ATTRIBUTE_DATA attrs{};
        if (!GetFileAttributesExW((dir + L"\\metadata.json").c_str(), GetFileExInfoStandard, &attrs))
            return 0;
        FILETIME current;
        GetSystemTimeAsFileTime(&current);
        ULARGE_INTEGER updated{}, nowTicks{};
        updated.LowPart = attrs.ftLastWriteTime.dwLowDateTime;
        updated.HighPart = attrs.ftLastWriteTime.dwHighDateTime;
        nowTicks.LowPart = current.dwLowDateTime;
        nowTicks.HighPart = current.dwHighDateTime;
        if (nowTicks.QuadPart < updated.QuadPart)
            return 0;
        ULONGLONG elapsedMs = (nowTicks.QuadPart - updated.QuadPart) / 10000ULL;
        ULONGLONG lifetimeMs = (ULONGLONG)hours * 60 * 60 * 1000;
        return elapsedMs < lifetimeMs ? (DWORD)(lifetimeMs - elapsedMs) : 0;
    }
    catch (...)
    {
        return 0;
    }
}

// A schedule covers one calendar year. Never sleep past local New Year's
// midnight with the previous year's data, even when the refresh interval
// (or its remaining cached lifetime) would otherwise cross that boundary.
// A short December 31 check also accommodates clock adjustments and sleep.
static DWORD LimitRefreshDelayAtYearEnd(DWORD delay)
{
    SYSTEMTIME now{};
    GetLocalTime(&now);
    if (now.wMonth != 12 || now.wDay != 31)
        return delay;
    ULONGLONG secondsLeft = (23u - now.wHour) * 3600ULL + (59u - now.wMinute) * 60ULL + (60u - now.wSecond);
    // Wake just after midnight, allowing Windows to advance the local date.
    ULONGLONG untilNewYearMs = (secondsLeft + 2ULL) * 1000ULL;
    DWORD capped = (DWORD)std::min<ULONGLONG>(untilNewYearMs, 3600000ULL);
    return std::min(delay, capped);
}

static DWORD WINAPI ScheduleWorker(void *)
{
    std::wstring initialMosque;
    int initialHours;
    AcquireSRWLockShared(&g_settingsLock);
    initialMosque = g_mosque;
    initialHours = g_refreshHours;
    ReleaseSRWLockShared(&g_settingsLock);
    DWORD delay = FreshScheduleCacheRemainingMs(initialMosque, initialHours);
    if (delay)
        Wh_Log(L"[Mawaqit] Fresh cached schedule; next download in %lu ms", (unsigned long)delay);
    while (!g_stopping.load())
    {
        HANDLE events[] = {g_stopEvent, g_refreshEvent};
        DWORD result = WaitForMultipleObjects(2, events, FALSE, LimitRefreshDelayAtYearEnd(delay));
        if (result == WAIT_OBJECT_0 || result == WAIT_FAILED)
            return 0;
        // A capped wait may expire before midnight. Recheck the cache and
        // retain its remaining lifetime instead of downloading every hour.
        if (result == WAIT_TIMEOUT && delay > 3600000u)
        {
            SYSTEMTIME current{};
            GetLocalTime(&current);
            if (current.wMonth == 12 && current.wDay == 31)
            {
                std::wstring cachedMosque;
                int cachedHours;
                AcquireSRWLockShared(&g_settingsLock);
                cachedMosque = g_mosque;
                cachedHours = g_refreshHours;
                ReleaseSRWLockShared(&g_settingsLock);
                DWORD remaining = FreshScheduleCacheRemainingMs(cachedMosque, cachedHours);
                if (remaining)
                {
                    delay = remaining;
                    continue;
                }
            }
        }
        std::wstring mosque;
        int hours;
        AcquireSRWLockShared(&g_settingsLock);
        mosque = g_mosque;
        hours = g_refreshHours;
        const auto generation = g_scheduleConfigGeneration.load(std::memory_order_acquire);
        ReleaseSRWLockShared(&g_settingsLock);
        Wh_Log(L"[Mawaqit] Refresh started: mosque=%s interval=%d hours", mosque.c_str(), hours);
        bool ok = false;
        try
        {
            ok = NativeUpdater::Run(mosque, generation);
        }
        catch (const std::exception &e)
        {
            Wh_Log(L"[Mawaqit] Schedule update: %hs", e.what());
        }
        catch (...)
        {
            Wh_Log(L"[Mawaqit] Schedule update failed");
        }
        if (g_stopping.load())
            return 0;
        // The settings may change after cache commit, but before UI dispatch.
        // Skip obsolete UI work and immediately retry with the latest snapshot.
        const bool obsolete = g_scheduleConfigGeneration.load(std::memory_order_acquire) != generation;
        if (obsolete)
        {
            Wh_Log(L"[Mawaqit] Refresh configuration changed; retrying latest settings");
            delay = 0;
            continue;
        }
        if (ok)
        {
            Wh_Log(L"[Mawaqit] Schedule updated");
            OnTaskbarThread([](void *) {
                g_loadedDate.clear();
                g_yesterday.clear();
                g_today.clear();
                g_tomorrow.clear();
                LoadMetadata();
                UpdateClockOnUiThread();
            });
        }
        delay = (DWORD)(ok ? hours : 1) * 60u * 60u * 1000u;
        Wh_Log(L"[Mawaqit] Refresh finished: success=%d next-delay=%lu ms", ok ? 1 : 0, (unsigned long)delay);
    }
    return 0;
}

namespace native_settings {
struct Option {
    PCWSTR value;
    PCWSTR label;
};
struct Field {
    PCWSTR key, label, initial;
    int type;
    std::vector<Option> options;
};
struct Page {
    PCWSTR label;
    std::vector<Field> fields;
};
static const std::vector<Page> pages = {
    {L"Quick setup", {
        {L"General.Mosque",L"Mawaqit mosque identifier or URL",L"al-haram-makkah-saudi-arabia",0,{}},
        {L"General.Theme",L"Theme",L"system",0,{{L"system",L"Windows / System"},{L"monochrome",L"Monochrome"},{L"traditional",L"Traditional Islamic"},{L"catppuccin",L"Catppuccin Mocha"},{L"catppuccin-latte",L"Catppuccin Latte"},{L"emberveil",L"Emberveil"},{L"emberveil-midnight",L"Emberveil Midnight"},{L"emberveil-daybreak",L"Emberveil Daybreak"},{L"emerald-mosque",L"Emerald Mosque"},{L"dracula",L"Dracula"},{L"dracula-light",L"Dracula Light"},{L"nord",L"Nord"},{L"nord-light",L"Nord Light"},{L"gruvbox",L"Gruvbox Dark"},{L"gruvbox-light",L"Gruvbox Light"},{L"tokyo-night",L"Tokyo Night"},{L"tokyo-night-day",L"Tokyo Night Day"},{L"solarized-dark",L"Solarized Dark"},{L"solarized-light",L"Solarized Light"},{L"rose-pine",L"Rosé Pine"},{L"everforest",L"Everforest"},{L"synthwave-84",L"SynthWave '84"},{L"flexoki",L"Flexoki"},{L"kanagawa",L"Kanagawa"},{L"ayu",L"Ayu"},{L"one-dark",L"One Dark"},{L"custom",L"Custom"}}},
        {L"General.Position",L"Taskbar position",L"before-tray",0,{{L"before-tray",L"Before system tray"},{L"after-tray",L"After tray icons"},{L"before-start",L"Before Windows start"},{L"before-icons",L"Before taskbar icons"},{L"after-icons",L"After taskbar icons"},{L"center",L"Dynamic center (experimental)"}}},
        {L"TaskbarPill.Monitors.ShowPrimaryMonitor",L"Show clock on primary monitor",L"1",1,{}},
        {L"TaskbarPill.Monitors.ShowSecondaryMonitors",L"Show clock on secondary monitors",L"0",1,{}},
    }},
    {L"Clock format", {
        {L"General.DisplayLanguage",L"Display language",L"system",0,{
            {L"system", L"Follow Windows"},
            {L"en", L"English"},
            {L"nl", L"Nederlands"},
            {L"tr", L"Türkçe"},
            {L"fr", L"Français"},
            {L"de", L"Deutsch"},
            {L"ar", L"العربية"},
        }},
        {L"General.TimeFormat",L"Time format",L"24h",0,{{L"24h",L"24-hour"},{L"12h",L"12-hour"}}},
        {L"General.ShowAmPm",L"Show AM/PM",L"1",1,{}},
    }},
    {L"Taskbar pill · Layout", {
        {L"TaskbarPill.Layout.Style",L"Pill layout",L"floating",0,{{L"floating",L"Floating pill"},{L"attached",L"Attached to taskbar"}}},
        {L"TaskbarPill.Layout.Width",L"Pill width",L"0",2,{}},
        {L"TaskbarPill.Layout.Height",L"Pill height",L"0",2,{}},
        {L"TaskbarPill.Layout.Margins",L"Margin (left, top, right, bottom)",L"0, 0, 0, 0",0,{}},
        {L"TaskbarPill.Layout.Padding",L"Padding (left, top, right, bottom)",L"0, 0, 0, 0",0,{}}
    }},
    {L"Taskbar pill · Content", {
        {L"TaskbarPill.Content.ShowNextPrayer",L"Show next prayer",L"name",0,{{L"none",L"None"},{L"name",L"Name"},{L"icon",L"Icon"},{L"both",L"Name and icon"}}},
        {L"TaskbarPill.Content.ShowNextPrayerTime",L"Show next prayer time",L"1",1,{}},
        {L"TaskbarPill.Content.NextPrayerIconStyle",L"Next prayer icon style",L"prayer-period",0,{{L"prayer-period",L"Prayer period"},{L"mosque",L"Mosque"},{L"grand-mosque",L"Grand mosque"},{L"dua",L"Open hands (Du’a)"},{L"crescent-star",L"Crescent and star"},{L"clock",L"Clock"},{L"celestial",L"Celestial (preview)"}}},
        {L"TaskbarPill.Content.ShowCountdown",L"Show countdown",L"1",1,{}},
        {L"TaskbarPill.Content.ShowIqamahTime",L"Show Iqamah time",L"1",1,{}},
        {L"TaskbarPill.Content.ShowFajrWindowCountdown",L"Show Shuruq and Imsak",L"0",1,{}},
        {L"TaskbarPill.Content.HijriDate",L"Hijri date in pill",L"off",0,{{L"off",L"Off"},{L"numeric",L"Numeric"},{L"full",L"Full"}}}
    }},
    {L"Taskbar pill · Typography", {
        {L"TaskbarPill.Typography.FontWeight",L"Font weight",L"normal",0,{{L"normal",L"Normal"},{L"medium",L"Medium"},{L"semibold",L"Semi-bold"},{L"bold",L"Bold"}}},
        {L"TaskbarPill.Typography.FontSize",L"Font size",L"15",2,{}},
        {L"TaskbarPill.Typography.IqamahFontScale",L"Iqamah font scale (%)",L"80",2,{}},
        {L"TaskbarPill.Typography.TextShadow",L"Pill text shadow",L"0",1,{}}
    }},
    {L"Taskbar pill · Appearance", {
        {L"General.AutomaticTheme",L"Automatic light/dark theme",L"0",1,{}},
        {L"TaskbarPill.Appearance.BackgroundStyle",L"Background style",L"solid",0,{{L"solid",L"Solid"},{L"transparent",L"Transparent"},{L"blur",L"Blur (experimental)"},{L"acrylic",L"Acrylic (experimental)"}}},
        {L"TaskbarPill.Appearance.BackgroundOpacity",L"Background opacity (%)",L"100",2,{}},
        {L"TaskbarPill.Appearance.CornerRadius",L"Corner radius",L"13",2,{}},
        {L"TaskbarPill.Appearance.ShowBorder",L"Show pill border",L"0",1,{}},
        {L"TaskbarPill.Appearance.BorderOpacity",L"Border opacity (%)",L"20",2,{}}
    }},
    {L"Popup · Behavior", {
        {L"Popup.Behavior.Enabled",L"Show popup",L"1",1,{}},
        {L"Popup.Behavior.PrayerNotifications",L"Prayer notifications",L"0",1,{}},
        {L"Popup.Behavior.PrayerTracker",L"Prayer tracker",L"1",1,{}},
        {L"Popup.Behavior.MinimumNowMinutes",L"Minimum Now duration (minutes)",L"5",2,{}},
        {L"Popup.Behavior.PassedReminderMinutes",L"Time passed reminder duration (minutes)",L"30",2,{}},
        {L"Popup.Behavior.OpenOnHover",L"Open popup when hovering over clock",L"1",1,{}},
        {L"Popup.Behavior.AutoCloseSeconds",L"Popup auto-close (seconds, 0 = disabled)",L"5",2,{}},
        {L"Popup.Behavior.HoverOpenDelayMs",L"Hover open delay (ms)",L"500",2,{}},
        {L"Popup.Behavior.HoverCloseDelayMs",L"Hover close delay (ms)",L"500",2,{}},
        {L"Popup.Behavior.Animation",L"Popup animation",L"reveal-settle",0,{{L"slide",L"Slide"},{L"reveal",L"Reveal"},{L"reveal-settle",L"Reveal & Settle"},{L"fade",L"Fade"},{L"scale-fade",L"Scale & Fade"},{L"soft-spring",L"Soft Spring"}}}
    }},
    {L"Popup · Layout & type", {
        {L"Popup.Layout.Placement",L"Popup placement",L"floating",0,{{L"floating",L"Floating"},{L"attached",L"Attached to pill"}}},
        {L"Popup.Layout.AttachedCornerStyle",L"Attached corner style",L"adaptive",0,{{L"adaptive",L"Adaptive"},{L"rounded",L"Rounded"},{L"square",L"Square"}}},
        {L"Popup.Layout.ScalePercent",L"Popup scale (%)",L"100",2,{}},
        {L"Popup.Typography.FontSize",L"Font size",L"15",2,{}},
        {L"Popup.Typography.FontWeight",L"Font weight",L"normal",0,{{L"normal",L"Normal"},{L"medium",L"Medium"},{L"semibold",L"Semi-bold"},{L"bold",L"Bold"}}},
        {L"Popup.Typography.TextShadow",L"Popup text shadow",L"0",1,{}}
    }},
    {L"Popup · Content", {
        {L"Popup.Content.ShowPrayerIcons",L"Show prayer icons",L"1",1,{}},
        {L"Popup.Content.PrayerIconStyle",L"Schedule icon style",L"prayer-period",0,
            {{L"prayer-period",L"Prayer period"},{L"celestial",L"Celestial (preview)"},{L"clock",L"Clock"}}},
        {L"Popup.Content.HighlightNextPrayer",L"Highlight next prayer",L"1",1,{}},
        {L"Popup.Content.ShowNextPrayerBorder",L"Border around next prayer",L"1",1,{}},
        {L"Popup.Content.HighlightOpacity",L"Highlight opacity (%)",L"20",2,{}},
        {L"Popup.Content.BoldNextPrayer",L"Bold next prayer",L"1",1,{}},
        {L"Popup.Content.HijriDate",L"Hijri date in popup",L"full",0,{{L"off",L"Off"},{L"numeric",L"Numeric"},{L"full",L"Full"}}}
    }},
    {L"Popup · Appearance", {
        {L"Popup.Appearance.BackgroundStyle",L"Popup background material",L"follow-pill",0,{{L"follow-pill",L"Follow pill"},{L"solid",L"Solid"},{L"transparent",L"Transparent"},{L"blur",L"Blur (experimental)"},{L"acrylic",L"Acrylic (experimental)"}}},
        {L"Popup.Appearance.BackgroundOpacity",L"Background opacity (%)",L"-1",2,{}},
        {L"Popup.Appearance.ShowBorder",L"Show popup border",L"1",1,{}},
        {L"Popup.Appearance.ShowSeparators",L"Show popup separators",L"1",1,{}},
        {L"Popup.Appearance.FooterCountdownFormat",L"Footer countdown format",L"compact",0,
            {{L"compact",L"Compact"},{L"short-units",L"Short units"},{L"full-words",L"Full words"}}}
    }},
    {L"Theme colors · Pill", {
        {L"ThemeColorOverrides.Pill.Background",L"Pill background",L"",0,{}},
        {L"ThemeColorOverrides.Pill.Border",L"Pill border",L"",0,{}},
        {L"ThemeColorOverrides.Pill.Icon",L"Pill icon",L"",0,{}},
        {L"ThemeColorOverrides.Pill.Text",L"Pill prayer text",L"",0,{}},
        {L"ThemeColorOverrides.Pill.Countdown",L"Pill countdown",L"",0,{}},
        {L"ThemeColorOverrides.Pill.Iqamah",L"Pill Iqamah",L"",0,{}},
        {L"ThemeColorOverrides.Pill.HijriDate",L"Pill Hijri date",L"",0,{}},
        {L"ThemeColorOverrides.Pill.Separator",L"Pill separator",L"",0,{}}
    }},
    {L"Theme colors · Popup (1)", {
        {L"ThemeColorOverrides.Popup.Background",L"Popup background",L"",0,{}},
        {L"ThemeColorOverrides.Popup.Border",L"Popup border",L"",0,{}},
        {L"ThemeColorOverrides.Popup.MosqueName",L"Mosque name",L"",0,{}},
        {L"ThemeColorOverrides.Popup.HijriDate",L"Popup Hijri date",L"",0,{}},
        {L"ThemeColorOverrides.Popup.Icon",L"Prayer icons",L"",0,{}},
        {L"ThemeColorOverrides.Popup.Text",L"Popup main text",L"",0,{}},
        {L"ThemeColorOverrides.Popup.Muted",L"Popup secondary text",L"",0,{}},
        {L"ThemeColorOverrides.Popup.Iqamah",L"Popup Iqamah",L"",0,{}},
        {L"ThemeColorOverrides.Popup.Rule",L"Popup dividers",L"",0,{}},
        {L"ThemeColorOverrides.Popup.NextPrayerBackground",L"Next prayer highlight background",L"",0,{}}
    }},
    {L"Theme colors · Popup (2)", {
        {L"ThemeColorOverrides.Popup.NextPrayerBorder",L"Next prayer highlight border",L"",0,{}},
        {L"ThemeColorOverrides.Popup.NextPrayerText",L"Next prayer highlight text",L"",0,{}},
        {L"ThemeColorOverrides.Popup.Footer",L"Popup footer",L"",0,{}}
    }},
    {L"Advanced", {
        {L"Advanced.RefreshHours",L"Refresh interval (hours)",L"168",2,{}}
    }},
};
using Values = std::map<std::wstring,std::wstring>;
static SRWLOCK valuesLock = SRWLOCK_INIT;
static Values overrides, overrideBases, liveOverrides;
static bool liveVisible{};
static void SetLiveVisible(bool visible)
{
    AcquireSRWLockExclusive(&valuesLock);
    const bool changed=liveVisible!=visible&&!liveOverrides.empty();
    liveVisible=visible;
    ReleaseSRWLockExclusive(&valuesLock);
    if(changed)g_settingsPending.store(true,std::memory_order_release);
}
static void QueueSettingsBadgeRefresh();

static void PublishLive(Values next)
{
    AcquireSRWLockExclusive(&valuesLock);
    const bool changed=liveVisible&&liveOverrides!=next;
    constexpr auto iconKey=L"TaskbarPill.Content.NextPrayerIconStyle";
    const auto oldIcon=liveOverrides.find(iconKey), newIcon=next.find(iconKey);
    const bool iconChanged=oldIcon==liveOverrides.end() ? newIcon!=next.end() :
                           newIcon==next.end() || oldIcon->second!=newIcon->second;
    liveOverrides.swap(next);
    ReleaseSRWLockExclusive(&valuesLock);
    if(changed)g_settingsPending.store(true,std::memory_order_release);
    if(iconChanged)QueueSettingsBadgeRefresh();
}
static Values draft, initial;
static constexpr PCWSTR groups[]={L"Quick setup",L"Taskbar pill",L"Popup",L"Theme & colors",L"Advanced"};

static std::wstring Path()
{
    auto dir = CacheDir();
    return dir.empty() ? dir : dir + L"\\settings-session-v1.txt";
}
static const Field* Find(const std::wstring& key)
{
    for (auto& page : pages) for (auto& field : page.fields)
        if (key == field.key) return &field;
    return nullptr;
}
static bool Valid(const Field& f, const std::wstring& value)
{
    if (value.size() > 1024 || value.find_first_of(L"\t\r\n") != std::wstring::npos ||
        value.find(L'\0') != std::wstring::npos) return false;
    if (std::wstring_view(f.key)==L"General.DisplayLanguage")
        return value==L"system" || value==L"en" || localization::PackCode(value);
    if (!f.options.empty())
        return std::any_of(f.options.begin(), f.options.end(), [&](const Option& o){
            return value == o.value;
        });
    if (f.type == 1) return value == L"0" || value == L"1";
    if (f.type == 2) {
        size_t i = !value.empty() && value.front() == L'-' ? 1 : 0;
        if (i == value.size() || value.size() > 9) return false;
        for (; i < value.size(); ++i) if (value[i] < L'0' || value[i] > L'9') return false;
        int n=static_cast<int>(wcstol(value.c_str(),nullptr,10));
        std::wstring_view key=f.key;
        const auto ends=[&](std::wstring_view suffix){
            return key.size()>=suffix.size()&&key.substr(key.size()-suffix.size())==suffix;
        };
        if(key==L"Advanced.RefreshHours") return n>=1&&n<=720;
        if(key==L"TaskbarPill.Layout.Width") return n==0||(n>=190&&n<=400);
        if(key==L"TaskbarPill.Layout.Height") return n>=0&&n<=100;
        if(key==L"TaskbarPill.Appearance.CornerRadius") return n>=0&&n<=30;
        if(ends(L".FontSize")) return n>=10&&n<=24;
        if(ends(L".IqamahFontScale")) return n>=50&&n<=100;
        if(ends(L".ScalePercent")) return n>=50&&n<=200;
        if(ends(L"DelayMs")) return n>=0&&n<=5000;
        if(ends(L".AutoCloseSeconds")) return n>=0&&n<=300;
        if(key==L"Popup.Behavior.MinimumNowMinutes") return n>=0&&n<=60;
        if(key==L"Popup.Behavior.PassedReminderMinutes") return n>=0&&n<=180;
        if(key==L"Popup.Appearance.BackgroundOpacity") return n>=-1&&n<=100;
        if(ends(L"Opacity")) return n>=0&&n<=100;
    }
    const std::wstring_view key=f.key;
    if(key==L"TaskbarPill.Layout.Margins"||key==L"TaskbarPill.Layout.Padding"){
        std::wistringstream stream(value);
        const int low=key.ends_with(L"Margins")?-100:0;
        for(int i=0;i<4;++i){
            int n{};
            wchar_t comma{};
            if(!(stream>>n)||n<low||n>100)return false;
            if(i<3&&(!(stream>>comma)||comma!=L','))return false;
        }
        stream>>std::ws;
        return stream.eof();
    }
    if (std::wstring_view(f.key).find(L"ThemeColorOverrides.") == 0 && !value.empty()) {
        unsigned rgb{};
        return TryParseThemeHex(value, rgb);
    }
    return true;
}
static std::wstring Base(const Field& f);
static std::mutex overrideFileLock;

static bool WriteOverrides(const Values& next, const Values& bases)
{
    auto dir=CacheDir();
    if (dir.empty() || (!CreateDirectoryW(dir.c_str(),nullptr) && GetLastError()!=ERROR_ALREADY_EXISTS)) return false;
    auto path=Path();
    auto temp=path+L".tmp-"+std::to_wstring(GetCurrentProcessId());
    std::wstring data(1,0xfeff);
    for (const auto& [key,value] : next)
        data+=key+L"\t"+value+L"\t"+bases.at(key)+L"\n";
    DWORD bytes=static_cast<DWORD>(data.size()*sizeof(wchar_t)), wrote{};
    HANDLE file=CreateFileW(temp.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if (file==INVALID_HANDLE_VALUE) return false;
    bool ok=WriteFile(file,data.data(),bytes,&wrote,nullptr)&&wrote==bytes&&FlushFileBuffers(file);
    CloseHandle(file);
    if (!ok || !MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(temp.c_str());
        return false;
    }
    return true;
}

static void Load()
{
    const std::lock_guard fileLock(overrideFileLock);
    Values next, bases;
    bool rewrite=false;
    auto path = Path();
    if (path.empty()) return;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file != INVALID_HANDLE_VALUE) {
        struct FileGuard {
            HANDLE handle;
            ~FileGuard() {
                CloseHandle(handle);
            }
        }
        guard{file};
        DWORD size = GetFileSize(file, nullptr), count{};
        if (size >= 2 && size <= 262144 && size % sizeof(wchar_t) == 0) {
            std::wstring data(size / sizeof(wchar_t), L'\0');
            if (ReadFile(file,data.data(),size,&count,nullptr) && count == size && data.front() == 0xfeff) {
                for (size_t pos=1; pos<data.size();) {
                    const auto end=data.find(L'\n',pos);
                    if (end==std::wstring::npos) break;
                    const auto line=data.substr(pos,end-pos);
                    pos=end+1;
                    const auto split=line.find(L'\t');
                    if (split==std::wstring::npos) continue;
                    const auto baseline=line.find(L'\t',split+1);
                    const auto key=line.substr(0,split), value=line.substr(split+1,baseline-split-1);
                    const auto field=Find(key);
                    if (!field || !Valid(*field,value)) continue;
                    auto current=Base(*field);
                    if (baseline!=std::wstring::npos && line.substr(baseline+1)!=current) {
                        rewrite=true;
                        continue;
                    }
                    rewrite |= baseline==std::wstring::npos;
                    next[key]=value;
                    bases[key]=std::move(current);
                }
            }
        }
    }
    if (rewrite && !WriteOverrides(next,bases))
        Wh_Log(L"[Mawaqit][Settings] Could not persist local override reconciliation");
    AcquireSRWLockExclusive(&valuesLock);
    overrides.swap(next);
    overrideBases.swap(bases);
    ReleaseSRWLockExclusive(&valuesLock);
}

static bool ClearSavedOverrides()
{
    const std::lock_guard fileLock(overrideFileLock);
    if (overrides.empty()) return true;
    if (!WriteOverrides({}, {})) return false;
    AcquireSRWLockExclusive(&valuesLock);
    overrides.clear();
    overrideBases.clear();
    ReleaseSRWLockExclusive(&valuesLock);
    return true;
}

static bool HasSavedOverrides()
{
    const std::lock_guard fileLock(overrideFileLock);
    return !overrides.empty();
}

static bool Read(PCWSTR key, std::wstring& value, bool includeLive = true)
{
    // Copy with RAII so an allocation failure cannot leave the lock held.
    struct Guard {
        Guard(){AcquireSRWLockShared(&valuesLock);}
        ~Guard(){ReleaseSRWLockShared(&valuesLock);}
    } guard;
    if(includeLive&&liveVisible){
        auto it=liveOverrides.find(key);
        if(it!=liveOverrides.end()){
            value=it->second;
            return true;
        }
    }
    auto it=overrides.find(key);
    if (it==overrides.end()) return false;
    value=it->second;
    return true;
}
static std::wstring ReadWindhawkValue(PCWSTR key)
{
    struct SettingString {
        PCWSTR value;
        ~SettingString() { Wh_FreeStringSetting(value); }
    } raw{Wh_GetStringSetting(key)};
    return raw.value;
}

static std::wstring Base(const Field& field)
{
    auto value = ReadWindhawkValue(field.key);
    // Windhawk exposes installed DWORDs and portable integers as text here.
    // "0" is a saved value. An empty optional color means use the theme.
    if (!Valid(field, value) || (value.empty() && field.initial[0]))
        return field.initial;
    return value;
}
static void ReadDraft()
{
    draft.clear();
    for (auto& page:pages) for (auto& f:page.fields) {
        std::wstring value;
        if (!Read(f.key,value,false)) value=Base(f);
        draft[f.key]=value;
    }
    initial=draft;
}
// XAML Island hosting, scrollable page structure and MakeCard adapted from
// Taskbar Fluent Media Player by Salyts & GR0UD (MIT).
// https://github.com/Salyts/Taskbar-Fluent-Media-Player
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = wux::Controls;
namespace wuxh = wux::Hosting;
namespace wuxm = wux::Media;

static SRWLOCK settingsThreadLock=SRWLOCK_INIT;
struct ThreadGuard {
    ThreadGuard(){AcquireSRWLockExclusive(&settingsThreadLock);}
    ~ThreadGuard(){ReleaseSRWLockExclusive(&settingsThreadLock);}
};
static HANDLE settingsThread{};
static DWORD settingsThreadId{};
static std::atomic<HWND> settingsWindow{};
static constexpr UINT refreshSettingsBadge = WM_APP + 45;
static void QueueSettingsBadgeRefresh()
{
    if (auto window=settingsWindow.load()) PostMessageW(window,refreshSettingsBadge,0,0);
}
static constexpr UINT focusSettings = WM_APP + 31;
static constexpr UINT windhawkSettingsUpdated = WM_APP + 46;
static constexpr UINT saveDraftCompleted = WM_APP + 48;
static bool s_light{};
static constexpr bool s_micaOn = false;

// EMBERVEIL_SETTINGS_UI_BEGIN brush_card 
static wuxm::SolidColorBrush Brush(uint8_t a,uint8_t r,uint8_t g,uint8_t b)
{
    return wuxm::SolidColorBrush(winrt::Windows::UI::Color{a,r,g,b});
}

static wuxc::Border MakeCard() {
    wuxc::Border b;
    b.CornerRadius(wux::CornerRadius{ 8,8,8,8 });
    // Over Mica: CardBackgroundFillColorDefault (translucent), otherwise the solid card colors.
    if (s_micaOn) b.Background(s_light ? Brush(0xB3, 255, 255, 255) : Brush(0x0D, 255, 255, 255));
    else          b.Background(s_light ? Brush(255, 251, 251, 251) : Brush(255, 43, 43, 43));
    b.BorderBrush(s_light ? Brush(20, 0, 0, 0) : Brush(24, 255, 255, 255));
    b.BorderThickness(wux::Thickness{ 1,1,1,1 });
    b.Padding(wux::Thickness{ 14, 4, 14, 4 });
    b.Margin(wux::Thickness{ 0, 0, 0, 4 });
    return b;
}
// EMBERVEIL_SETTINGS_UI_END brush_card

// Emberveil adapter: product localization.
static std::wstring EmberveilTranslateLabel(std::wstring_view value){
    return localization::Text(value);
}

// EMBERVEIL_SETTINGS_UI_BEGIN text 
static wuxc::TextBlock Text(PCWSTR value,double size=14,bool heading=false)
{
    wuxc::TextBlock t;
    t.Text(winrt::hstring{EmberveilTranslateLabel(value)});
    t.FontSize(size);
    t.TextWrapping(wux::TextWrapping::Wrap);
    HIGHCONTRASTW hc{sizeof(hc)};
    if(!(SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(hc),&hc,0)&&(hc.dwFlags&HCF_HIGHCONTRASTON)))
        t.Foreground(s_light?Brush(255,27,27,27):Brush(255,245,245,245));
    if(heading)t.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    return t;
}
// EMBERVEIL_SETTINGS_UI_END text

// EMBERVEIL_SETTINGS_UI_BEGIN clipboard 
static std::wstring Quote(const std::wstring& s)
{
    std::wstring out=L"\"";
    for(wchar_t ch:s) {
        if(ch==L'"'||ch==L'\\')out+=L'\\';
        if(ch<32){
            constexpr wchar_t hex[]=L"0123456789abcdef";
            out+=L"\\u00";
            out+=hex[ch>>4];
            out+=hex[ch&15];
        }
        else out+=ch;
    }
    return out+L'"';
}
static bool CopyText(const std::wstring& json)
{
    HGLOBAL buf=GlobalAlloc(GMEM_MOVEABLE,(json.size()+1)*sizeof(wchar_t));
    if(!buf)return false;
    auto data=GlobalLock(buf);
    if(!data){
        GlobalFree(buf);
        return false;
    }
    memcpy(data,json.c_str(),(json.size()+1)*sizeof(wchar_t));
    GlobalUnlock(buf);
    if(!OpenClipboard(settingsWindow.load())){
        GlobalFree(buf);
        return false;
    }
    bool ok=EmptyClipboard()&&SetClipboardData(CF_UNICODETEXT,buf);
    CloseClipboard();
    if(!ok)GlobalFree(buf);
    return ok;
}
// EMBERVEIL_SETTINGS_UI_END clipboard

static bool CopyDraft()
{
    std::wstring json=L"{";
    for(auto& [key,v]:draft) {
        auto f=Find(key);
        if(!f||!Valid(*f,v)) return false;
        json+=(json.size()>1?L",\r\n  ":L"\r\n  ")+Quote(key)+L": "+(f->type?std::to_wstring(wcstol(v.c_str(),nullptr,10)):Quote(v));
    }
    json+=L"\r\n}";
    return CopyText(json);
}
// Save helper based on Explorer New Look by DanRotaru (MIT).
class LockedTempFile {
   public:
    LockedTempFile() = default;
    LockedTempFile(LockedTempFile const&) = delete;
    LockedTempFile& operator=(LockedTempFile const&) = delete;
    ~LockedTempFile() {
        if (m_file != INVALID_HANDLE_VALUE) {
            CloseHandle(m_file);
            DeleteFileW(m_path.c_str());
        }
        if (m_folder != INVALID_HANDLE_VALUE) {
            CloseHandle(m_folder);
            RemoveDirectoryW(m_folderPath.c_str());
        }
    }

    std::wstring const& Path() const { return m_path; }

    DWORD Create(PCWSTR fileName, std::string const& bytes) {
        WCHAR tempDir[MAX_PATH];
        DWORD length = GetTempPathW(ARRAYSIZE(tempDir), tempDir);
        if (!length || length >= ARRAYSIZE(tempDir))
            return ERROR_PATH_NOT_FOUND;
        m_folderPath = std::wstring(tempDir) + L"mawaqit-settings-" +
                       std::to_wstring(GetCurrentProcessId()) + L"-" +
                       std::to_wstring(GetTickCount64());
        // A new folder: fails if anything exists under that name already.
        if (!CreateDirectoryW(m_folderPath.c_str(), nullptr))
            return GetLastError();
        m_folder = CreateFileW(
            m_folderPath.c_str(), FILE_LIST_DIRECTORY,
            FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
            FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT,
            nullptr);
        if (m_folder == INVALID_HANDLE_VALUE) {
            DWORD error = GetLastError();
            RemoveDirectoryW(m_folderPath.c_str());
            return error;
        }
        if (!IsPlain(m_folder))
            return ERROR_ACCESS_DENIED;

        std::wstring path = m_folderPath + L"\\" + fileName;
        HANDLE writer = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                                    CREATE_NEW, FILE_ATTRIBUTE_TEMPORARY,
                                    nullptr);
        if (writer == INVALID_HANDLE_VALUE)
            return GetLastError();
        DWORD written = 0;
        bool ok = WriteFile(writer, bytes.data(), (DWORD)bytes.size(),
                            &written, nullptr) &&
                  written == bytes.size();
        CloseHandle(writer);
        if (!ok) {
            DeleteFileW(path.c_str());
            return ERROR_WRITE_FAULT;
        }

        // Fails if another process opened it for writing meanwhile.
        m_file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                             nullptr, OPEN_EXISTING,
                             FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
        if (m_file == INVALID_HANDLE_VALUE) {
            DWORD error = GetLastError();
            DeleteFileW(path.c_str());
            return error;
        }
        m_path = path;
        if (!IsPlain(m_file))
            return ERROR_ACCESS_DENIED;
        // Changed before it was locked: not used.
        std::string check(bytes.size() + 1, '\0');
        DWORD read = 0;
        if (!ReadFile(m_file, check.data(), (DWORD)check.size(), &read,
                      nullptr) ||
            read != bytes.size() || check.compare(0, read, bytes) != 0) {
            return ERROR_INVALID_DATA;
        }
        return ERROR_SUCCESS;
    }

   private:
    // Not a link to somewhere else.
    static bool IsPlain(HANDLE handle) {
        BY_HANDLE_FILE_INFORMATION info;
        return GetFileInformationByHandle(handle, &info) &&
               !(info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT);
    }

    std::wstring m_folderPath;
    std::wstring m_path;
    HANDLE m_folder = INVALID_HANDLE_VALUE;
    HANDLE m_file = INVALID_HANDLE_VALUE;
};

std::string ToUtf8(std::wstring const& text) {
    if (text.empty())
        return {};
    int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(),
                                   nullptr, 0, nullptr, nullptr);
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(),
                        result.data(), size, nullptr, nullptr);
    return result;
}

// Runs a program (hidden) and waits for it; elevated with runas. Returns the
// error of starting it, or sets *exitCode.
DWORD RunAndWait(std::wstring const& file,
                 std::wstring const& parameters,
                 bool elevated,
                 HWND owner,
                 DWORD* exitCode) {
    SHELLEXECUTEINFOW info{sizeof(info)};
    info.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC;
    info.hwnd = owner;
    info.lpVerb = elevated ? L"runas" : L"open";
    info.lpFile = file.c_str();
    info.lpParameters = parameters.c_str();
    info.nShow = SW_HIDE;
    if (!ShellExecuteExW(&info))
        return GetLastError();
    *exitCode = 1;
    if (info.hProcess) {
        // Not waited for forever: unloading waits for this thread.
        while (WaitForSingleObject(info.hProcess, 200) == WAIT_TIMEOUT &&
               !g_stopping.load()) {
        }
        GetExitCodeProcess(info.hProcess, exitCode);
        CloseHandle(info.hProcess);
    }
    return ERROR_SUCCESS;
}


struct WindhawkStorage {
    std::wstring root;
    std::wstring registryPath;
    bool portable = false;
};

static std::wstring WindhawkRootFromEngineDll() {
    const auto engine = GetModuleHandleW(L"windhawk.dll");
    if (!engine) return {};
    WCHAR path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(engine, path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path)) return {};
    std::wstring root(path, length);
    for (int i = 0; i < 4; ++i) {
        const auto slash = root.find_last_of(L'\\');
        if (slash == root.npos) return {};
        root.resize(slash);
    }
    return root;
}

static WindhawkStorage LocateWindhawkStorage(std::wstring root) {
    if (root.empty()) return {};
    const auto ini = root + L"\\windhawk.ini";
    if (GetFileAttributesW(ini.c_str()) == INVALID_FILE_ATTRIBUTES) return {};
    WCHAR portable[4]{};
    if (GetPrivateProfileStringW(L"Storage", L"Portable", L"", portable,
                                 ARRAYSIZE(portable), ini.c_str()) != 1) return {};
    if (portable[0] == L'1') return {std::move(root), {}, true};
    if (portable[0] != L'0') return {};
    WCHAR registry[MAX_PATH];
    const DWORD count = GetPrivateProfileStringW(L"Storage", L"RegistryKey", L"",
        registry, ARRAYSIZE(registry), ini.c_str());
    if (!count || count >= ARRAYSIZE(registry) - 1) return {};
    std::wstring key(registry, count);
    if (!key.starts_with(L"HKLM\\")) return {};
    key.erase(0, 5);
    // This path is also used in a .reg section header.
    if (key.empty() || key.find_first_of(L"[]\r\n") != key.npos) return {};
    key += L"\\Engine\\Mods\\" WH_MOD_ID;
    return {std::move(root), std::move(key), false};
}

struct WindhawkSettingValue {
    std::wstring name;
    std::wstring value;
    int type;
    bool writeToRegistry;
};

static std::vector<WindhawkSettingValue> BuildWindhawkSettings(const Values& snapshot)
{
    const std::lock_guard fileLock(overrideFileLock);
    std::vector<WindhawkSettingValue> values;
    for (const auto& page : pages) {
        for (const auto& field : page.fields) {
            const auto& value = snapshot.at(field.key);
            const bool writeToRegistry = value != initial.at(field.key) ||
                                         overrides.contains(field.key);
            values.push_back({field.key, value, field.type, writeToRegistry});
        }
    }
    return values;
}

static std::wstring WindhawkSettingsJson(const std::vector<WindhawkSettingValue>& values) {
    std::wstring json = L"{\n";
    for (size_t i = 0; i < values.size(); ++i) {
        const auto& entry = values[i];
        if (i) json += L",\n";
        json += Quote(entry.name) + L": ";
        if (entry.type == 1) json += entry.value == L"0" ? L"false" : L"true";
        else if (entry.type == 2) json += std::to_wstring(wcstol(entry.value.c_str(), nullptr, 10));
        else json += Quote(entry.value);
    }
    return json + L"\n}";
}

static DWORD WriteWindhawkRegistry(const WindhawkStorage& storage,
                                    const std::vector<WindhawkSettingValue>& values, HWND owner) {
    const auto settingsPath = storage.registryPath + L"\\Settings";
    HKEY modKey = nullptr;
    // Probe the process view first, then the alternate Windows registry views.
    REGSAM view = 0;
    LSTATUS result = ERROR_FILE_NOT_FOUND;
    for (REGSAM candidate : {REGSAM{0}, REGSAM{KEY_WOW64_64KEY}, REGSAM{KEY_WOW64_32KEY}}) {
        result = RegOpenKeyExW(HKEY_LOCAL_MACHINE, storage.registryPath.c_str(),
                              0, KEY_QUERY_VALUE | candidate, &modKey);
        if (result != ERROR_FILE_NOT_FOUND && result != ERROR_PATH_NOT_FOUND) {
            view = candidate;
            break;
        }
    }
    if (result != ERROR_SUCCESS) {
        Wh_Log(L"[Settings] Opening Windhawk mod registry key failed (%ld): %s",
               result, storage.registryPath.c_str());
        return result;
    }
    DWORD previous = 0;
    DWORD length = sizeof(previous);
    RegGetValueW(modKey, nullptr, L"SettingsChangeTime", RRF_RT_REG_DWORD,
                 nullptr, &previous, &length);
    RegCloseKey(modKey);
    const DWORD changed = std::max(static_cast<DWORD>(std::time(nullptr)), previous + 1);
    HKEY settingsKey = nullptr;
    modKey = nullptr;
    result = RegOpenKeyExW(HKEY_LOCAL_MACHINE, storage.registryPath.c_str(),
                           0, KEY_SET_VALUE | KEY_CREATE_SUB_KEY | view, &modKey);
    if (result == ERROR_SUCCESS) {
        result = RegCreateKeyExW(modKey, L"Settings", 0, nullptr,
                                 REG_OPTION_NON_VOLATILE, KEY_SET_VALUE,
                                 nullptr, &settingsKey, nullptr);
    }
    if (result == ERROR_SUCCESS) {
        for (const auto& entry : values) {
            if (entry.type == 1 || entry.type == 2) {
                const auto value = static_cast<DWORD>(wcstol(entry.value.c_str(), nullptr, 10));
                result = RegSetValueExW(settingsKey, entry.name.c_str(), 0, REG_DWORD,
                    reinterpret_cast<const BYTE*>(&value), sizeof(value));
            } else {
                result = RegSetValueExW(settingsKey, entry.name.c_str(), 0, REG_SZ,
                    reinterpret_cast<const BYTE*>(entry.value.c_str()),
                    static_cast<DWORD>((entry.value.size() + 1) * sizeof(wchar_t)));
            }
            if (result != ERROR_SUCCESS) break;
        }
        RegCloseKey(settingsKey);
        if (result == ERROR_SUCCESS) {
            result = RegSetValueExW(modKey, L"SettingsChangeTime", 0, REG_DWORD,
                reinterpret_cast<const BYTE*>(&changed), sizeof(changed));
        }
    }
    if (modKey) RegCloseKey(modKey);
    if (result != ERROR_ACCESS_DENIED) return result;

    std::wstring script = L"Windows Registry Editor Version 5.00\r\n\r\n";
    script += L"[HKEY_LOCAL_MACHINE\\" + settingsPath + L"]\r\n";
    constexpr wchar_t hex[] = L"0123456789abcdef";
    const auto dword = [&](DWORD value) {
        std::wstring formatted = L"dword:";
        for (int shift = 28; shift >= 0; shift -= 4)
            formatted += hex[(value >> shift) & 15];
        return formatted;
    };
    for (const auto& entry : values) {
        script += L"\"" + entry.name + L"\"=";
        if (entry.type == 1 || entry.type == 2) {
            script += dword(static_cast<DWORD>(wcstol(entry.value.c_str(), nullptr, 10)));
        } else {
            // UTF-16 bytes keep user paths and any special characters literal.
            script += L"hex(1):";
            const auto* bytes = reinterpret_cast<const BYTE*>(entry.value.c_str());
            const size_t count = (entry.value.size() + 1) * sizeof(wchar_t);
            for (size_t i = 0; i < count; ++i) {
                if (i) script += L',';
                if (i && i % 24 == 0) script += L"\\\r\n  ";
                script += hex[bytes[i] >> 4];
                script += hex[bytes[i] & 15];
            }
        }
        script += L"\r\n";
    }
    script += L"\r\n[HKEY_LOCAL_MACHINE\\" + storage.registryPath + L"]\r\n";
    script += L"\"SettingsChangeTime\"=" + dword(changed) + L"\r\n";
    std::string bytes = "\xFF\xFE";
    bytes.append(reinterpret_cast<const char*>(script.data()), script.size() * sizeof(wchar_t));
    LockedTempFile file;
    DWORD error = file.Create(L"settings.reg", bytes);
    if (error != ERROR_SUCCESS) return error;
    WCHAR systemDir[MAX_PATH];
    const UINT size = GetSystemDirectoryW(systemDir, ARRAYSIZE(systemDir));
    if (!size || size >= ARRAYSIZE(systemDir)) return ERROR_PATH_NOT_FOUND;
    DWORD exitCode = 1;
    std::wstring params = L"import \"" + file.Path() + L"\"";
    if (view == KEY_WOW64_64KEY) params += L" /reg:64";
    if (view == KEY_WOW64_32KEY) params += L" /reg:32";
    if (owner) SetForegroundWindow(owner);
    error = RunAndWait(std::wstring(systemDir, size) + L"\\reg.exe",
                       params, true, owner, &exitCode);
    return error != ERROR_SUCCESS ? error : exitCode == 0 ? ERROR_SUCCESS : ERROR_WRITE_FAULT;
}

static bool WriteSettingsToWindhawk(const std::vector<WindhawkSettingValue>& values,
                                    HWND owner, std::wstring& error) {
    const auto root = WindhawkRootFromEngineDll();
    const auto cli = root.empty() ? std::wstring{} : root + L"\\windhawk-cli.exe";
    const auto attrs = cli.empty() ? INVALID_FILE_ATTRIBUTES : GetFileAttributesW(cli.c_str());
    DWORD result;
    std::vector<WindhawkSettingValue> registryValues;
    const auto* writtenValues = &values;
    if (attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
        LockedTempFile file;
        result = file.Create(L"settings.json", ToUtf8(WindhawkSettingsJson(values)));
        if (result == ERROR_SUCCESS) {
            const auto params = std::wstring(L"mod settings write \"" WH_MOD_ID L"\" \"") +
                file.Path() + L"\"";
            DWORD exitCode = 1;
            result = RunAndWait(cli, params, false, owner, &exitCode);
            if (result == ERROR_SUCCESS && (exitCode == 11 || exitCode == 12))
                result = RunAndWait(cli, params, true, owner, &exitCode);
            if (result == ERROR_SUCCESS && exitCode != 0)
                result = ERROR_WRITE_FAULT;
        }
    } else {
        const auto storage = LocateWindhawkStorage(root);
        if (storage.root.empty()) {
            error = localization::Text(L"Could not locate Windhawk settings.");
            return false;
        }
        if (storage.portable) {
            error = localization::Text(L"Saving to portable Windhawk requires windhawk-cli. Use Copy settings to import manually.");
            return false;
        }
        // Preserve unrelated Windhawk edits while the registry save awaits approval.
        for (const auto& entry : values) {
            if (entry.writeToRegistry) registryValues.push_back(entry);
        }
        if (registryValues.empty()) return true;

        writtenValues = &registryValues;
        result = WriteWindhawkRegistry(storage, registryValues, owner);
    }
    if (result != ERROR_SUCCESS) {
        error = result == ERROR_CANCELLED
            ? localization::Text(L"Save canceled. Your unsaved changes are still active.")
            : localization::Text(L"Could not save to Windhawk.") + L" (" + std::to_wstring(result) + L")";
        return false;
    }
    // Verify only the settings this save wrote.
    for (const auto& entry : *writtenValues) {
        if (entry.type == 1 || entry.type == 2) {
            if (Wh_GetIntSetting(entry.name.c_str()) == wcstol(entry.value.c_str(), nullptr, 10)) continue;
        } else if (ReadWindhawkValue(entry.name.c_str()) == entry.value) {
            continue;
        }
        error = localization::Text(L"Could not verify the saved settings in Windhawk.");
        return false;
    }
    return true;
}

// The Settings thread owns this state. The worker receives a frozen draft
// and reports back without accessing XAML controls.
struct SettingsSave {
    HWND window{};
    Values snapshot;
    std::vector<WindhawkSettingValue> values;
    std::wstring error;
    bool saved = false;
};
static SettingsSave pendingSave;
static HANDLE saveThread{};

static DWORD WINAPI SaveSettingsWorker(void*)
{
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    try {
        pendingSave.saved = WriteSettingsToWindhawk(
            pendingSave.values, pendingSave.window, pendingSave.error);
        if (pendingSave.saved) {
            if (!ClearSavedOverrides()) {
                pendingSave.error = localization::Text(
                    L"Saved to Windhawk, but old local overrides could not be cleared.");
            }
            g_settingsPending.store(true, std::memory_order_release);
        }
    } catch (...) {
        LogException(L"Saving Mawaqit settings to Windhawk");
        pendingSave.error = localization::Text(L"Could not save to Windhawk.");
    }
    if (SUCCEEDED(com)) CoUninitialize();
    if (!g_stopping.load()) PostMessageW(pendingSave.window, saveDraftCompleted, 0, 0);
    return 0;
}

static void JoinSettingsSave()
{
    if (!saveThread) return;
    WaitForSingleObject(saveThread, INFINITE);
    CloseHandle(saveThread);
    saveThread = nullptr;
}

namespace wma = wuxm::Animation;
// EMBERVEIL_SETTINGS_UI_BEGIN motion 
static bool MotionOn()
{
    BOOL enabled=TRUE;
    return !SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&enabled,0)||enabled;
}
static wuxm::SolidColorBrush AccentBrush()
{
    return s_light?Brush(255,87,68,151):Brush(255,170,151,234);
}
static void StyleButton(const wuxc::Button& button,bool pressScale=false)
{
    button.CornerRadius({5,5,5,5});
    button.Background(s_light?Brush(255,246,246,246):Brush(255,54,54,54));
    button.UseSystemFocusVisuals(true);
    HIGHCONTRASTW hc{sizeof(hc)};
    const bool highContrast=SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(hc),&hc,0)&&(hc.dwFlags&HCF_HIGHCONTRASTON);
    if(!highContrast)button.Foreground(s_light?Brush(255,27,27,27):Brush(255,245,245,245));
    std::wstring templateText=LR"(
<ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" TargetType="Button">
  <Grid x:Name="Root" Background="Transparent" RenderTransformOrigin="0.5,0.5">
    <Grid.RenderTransform><ScaleTransform x:Name="PressScale" ScaleX="1" ScaleY="1"/></Grid.RenderTransform>
    <VisualStateManager.VisualStateGroups>
      <VisualStateGroup x:Name="CommonStates">
        <VisualState x:Name="Normal"/>
        <VisualState x:Name="PointerOver"><VisualState.Setters><Setter Target="Feedback.Opacity" Value="0.08"/></VisualState.Setters></VisualState>
        <VisualState x:Name="Pressed"><VisualState.Setters><Setter Target="Feedback.Opacity" Value="0.15"/>@PRESS_SCALE@</VisualState.Setters></VisualState>
        <VisualState x:Name="Disabled"><VisualState.Setters><Setter Target="Root.Opacity" Value="0.4"/></VisualState.Setters></VisualState>
      </VisualStateGroup>
    </VisualStateManager.VisualStateGroups>
    <Border Background="{TemplateBinding Background}" CornerRadius="5"/>
    <Border x:Name="Feedback" Background="@FEEDBACK@" CornerRadius="5" Opacity="0" IsHitTestVisible="False"/>
    <ContentPresenter Content="{TemplateBinding Content}" ContentTemplate="{TemplateBinding ContentTemplate}" Padding="{TemplateBinding Padding}" HorizontalContentAlignment="{TemplateBinding HorizontalContentAlignment}" VerticalContentAlignment="Center"/>
  </Grid>
</ControlTemplate>)";
    const auto feedback=templateText.find(L"@FEEDBACK@");
    templateText.replace(feedback,wcslen(L"@FEEDBACK@"),highContrast?L"{ThemeResource SystemControlForegroundBaseHighBrush}":s_light?L"Black":L"White");
    const auto pos=templateText.find(L"@PRESS_SCALE@");
    BOOL motion=TRUE;
    const bool animate=pressScale&&(!SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&motion,0)||motion);
    templateText.replace(pos,wcslen(L"@PRESS_SCALE@"),animate?
        L"<Setter Target=\"PressScale.ScaleX\" Value=\"0.98\"/><Setter Target=\"PressScale.ScaleY\" Value=\"0.98\"/>":L"");
    try {button.Template(wux::Markup::XamlReader::Load(templateText).as<wuxc::ControlTemplate>());}
    catch(...){Wh_Log(L"[EmberveilSettingsUI] Button template unavailable; using host fallback.");}
}
static void AddMotion(const wma::Storyboard& story,const wux::DependencyObject& target,
                      PCWSTR property,double from,double middle,double to,int first,int total)
{
    wma::DoubleAnimationUsingKeyFrames track;
    track.EnableDependentAnimation(true);
    wma::Storyboard::SetTarget(track,target);
    wma::Storyboard::SetTargetProperty(track,property);
    auto add=[&](int ms,double value){
        wma::EasingDoubleKeyFrame frame;
        frame.KeyTime(wma::KeyTimeHelper::FromTimeSpan(std::chrono::milliseconds(ms)));
        if(first>0&&ms==first){
            wma::CubicEase stretch;
            stretch.EasingMode(wma::EasingMode::EaseIn);
            frame.EasingFunction(stretch);
        }else if(first>0&&ms==total){
            wma::ExponentialEase settle;
            settle.Exponent(4.0);
            settle.EasingMode(wma::EasingMode::EaseOut);
            frame.EasingFunction(settle);
        }
        frame.Value(value);
        track.KeyFrames().Append(frame);
    };
    add(0,from);
    if(first>0&&first<total)add(first,middle);
    add(total,to);
    story.Children().Append(track);
}
static wma::TransitionCollection EntranceTransitions(double fromY) {
    if (!MotionOn()) return nullptr;
    wma::TransitionCollection transitions;
    wma::EntranceThemeTransition entrance;
    entrance.IsStaggeringEnabled(true);
    entrance.FromVerticalOffset(fromY);
    transitions.Append(entrance);
    return transitions;
}
// EMBERVEIL_SETTINGS_UI_END motion

// EMBERVEIL_SETTINGS_UI_BEGIN controls 
// Host-independent templates for ordinary controls. These use the same
// Windows.UI.Xaml controls, but no host-provided default control template.
static wuxc::ControlTemplate EmberveilTemplate(std::wstring xaml) {
    const auto replace=[&](std::wstring_view key,PCWSTR value){
        size_t at=0;
        while((at=xaml.find(key,at))!=xaml.npos){
            xaml.replace(at,key.size(),value);
            at+=wcslen(value);
        }
    };
    HIGHCONTRASTW high{sizeof(high)};
    const bool hc=SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(high),&high,0)&&(high.dwFlags&HCF_HIGHCONTRASTON);
    const auto systemHex=[](int index){
        const COLORREF c=GetSysColor(index);
        wchar_t value[10]{};
        swprintf_s(value,L"#%02X%02X%02X",GetRValue(c),GetGValue(c),GetBValue(c));
        return std::wstring(value);
    };
    const auto color=[&](std::wstring_view token,PCWSTR light,PCWSTR dark,int system){
        const auto val=hc?systemHex(system):std::wstring(s_light?light:dark);
        replace(token,val.c_str());
    };
    color(L"@FIELD@",L"#FFFFFF",L"#363636",COLOR_WINDOW);
    color(L"@HOVER@",L"#F5F5F5",L"#414141",COLOR_BTNFACE);
    color(L"@PRESSED@",L"#EAEAEA",L"#454545",COLOR_BTNFACE);
    color(L"@TEXT@",L"#1B1B1B",L"#F5F5F5",COLOR_WINDOWTEXT);
    color(L"@MUTED@",L"#666666",L"#B7B7B7",COLOR_GRAYTEXT);
    color(L"@EDGE@",L"#D2D2D2",L"#515151",COLOR_WINDOWTEXT);
    color(L"@ACCENT@",L"#6857A1",L"#8D80BA",COLOR_HIGHLIGHT);
    color(L"@ACCENTTEXT@",L"#FFFFFF",L"#FFFFFF",COLOR_HIGHLIGHTTEXT);
    color(L"@TRACK@",L"#BDBDBD",L"#A0A0A0",COLOR_GRAYTEXT);
    color(L"@THUMB@",L"#E5E5E5",L"#525252",COLOR_BTNFACE);
    color(L"@OFF@",L"#FFFFFF",L"#282828",COLOR_WINDOW);
    replace(L"@DURATION@",MotionOn()?L"0:0:0.12":L"0:0:0");
    try {return wux::Markup::XamlReader::Load(xaml).as<wuxc::ControlTemplate>();}
    catch(const winrt::hresult_error& e){
        Wh_Log(L"[EmberveilSettingsUI] Control template unavailable: %ls",e.message().c_str());
        return nullptr;
    }
    catch(...){
        Wh_Log(L"[EmberveilSettingsUI] Control template unavailable.");
        return nullptr;
    }
}
static void StyleSettingsInput(const wuxc::TextBox& box) {
    box.MinHeight(32);
    box.Padding({10,4,10,4});
    if(auto controlTemplate=EmberveilTemplate(LR"(
<ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" TargetType="TextBox">
  <Grid x:Name="Root" MinHeight="{TemplateBinding MinHeight}">
    <VisualStateManager.VisualStateGroups>
      <VisualStateGroup x:Name="CommonStates">
        <VisualState x:Name="Normal"/>
        <VisualState x:Name="PointerOver"><VisualState.Setters><Setter Target="Frame.Background" Value="@HOVER@"/></VisualState.Setters></VisualState>
        <VisualState x:Name="Focused"><VisualState.Setters><Setter Target="Underline.Background" Value="@ACCENT@"/><Setter Target="Underline.Height" Value="2"/></VisualState.Setters></VisualState>
        <VisualState x:Name="Disabled"><VisualState.Setters><Setter Target="Root.Opacity" Value="0.45"/></VisualState.Setters></VisualState>
      </VisualStateGroup>
      <VisualStateGroup x:Name="ButtonStates">
        <VisualState x:Name="ButtonVisible"><VisualState.Setters><Setter Target="DeleteButton.Visibility" Value="Visible"/></VisualState.Setters></VisualState>
        <VisualState x:Name="ButtonCollapsed"/>
      </VisualStateGroup>
    </VisualStateManager.VisualStateGroups>
    <Border x:Name="Frame" Background="@FIELD@" CornerRadius="5" BorderBrush="@EDGE@" BorderThickness="0,0,0,1"/>
    <Grid>
      <Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>
      <ScrollViewer x:Name="ContentElement" Margin="{TemplateBinding Padding}" IsTabStop="False" ZoomMode="Disabled" HorizontalScrollMode="Auto" HorizontalScrollBarVisibility="Hidden" VerticalScrollMode="Disabled" VerticalScrollBarVisibility="Hidden" />
      <ContentControl x:Name="PlaceholderTextContentPresenter" Grid.ColumnSpan="2" Content="{TemplateBinding PlaceholderText}" Foreground="@MUTED@" Margin="{TemplateBinding Padding}" VerticalContentAlignment="Center" IsHitTestVisible="False" IsTabStop="False"/>
      <Button x:Name="DeleteButton" Grid.Column="1" Content="&#xE8BB;" FontFamily="Segoe Fluent Icons" FontSize="12" Padding="5,0" Margin="0,2,3,2" Background="Transparent" BorderThickness="0" IsTabStop="False" Visibility="Collapsed"/>
    </Grid>
    <Border x:Name="Underline" Height="1" Background="@EDGE@" VerticalAlignment="Bottom" Margin="3,0,3,0" IsHitTestVisible="False"/>
  </Grid>
</ControlTemplate>)"))box.Template(controlTemplate);
    HIGHCONTRASTW hc{sizeof(hc)};
    if(!(SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(hc),&hc,0)&&(hc.dwFlags&HCF_HIGHCONTRASTON))){
        box.Foreground(s_light?Brush(255,27,27,27):Brush(255,245,245,245));
        box.SelectionHighlightColor(AccentBrush());
    }
}
static void StyleSettingsDescription(const wuxc::TextBlock& text) {
    text.FontSize(12);
    text.Opacity(0.75);
}
static bool StyleSettingsToggle(const wuxc::Primitives::ToggleButton& toggle,bool compact=false) {
    toggle.Width(40);
    toggle.Height(20);
    toggle.MinWidth(0);
    toggle.MinHeight(0);
    toggle.Margin(compact?wux::Thickness{0,0,0,0}:wux::Thickness{0,0,12,0});
    toggle.Padding({0,0,0,0});
    toggle.HorizontalAlignment(wux::HorizontalAlignment::Right);
    toggle.UseSystemFocusVisuals(true);
    if(auto controlTemplate=EmberveilTemplate(LR"(
<ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" TargetType="ToggleButton">
  <Grid x:Name="Root" Width="40" Height="20" Background="Transparent">
    <VisualStateManager.VisualStateGroups>
      <VisualStateGroup x:Name="CommonStates">
        <VisualState x:Name="Normal"/>
        <VisualState x:Name="PointerOver"><VisualState.Setters><Setter Target="Feedback.Opacity" Value="0.10"/></VisualState.Setters></VisualState>
        <VisualState x:Name="Pressed"><VisualState.Setters><Setter Target="Feedback.Opacity" Value="0.20"/></VisualState.Setters></VisualState>
        <VisualState x:Name="Disabled"><VisualState.Setters><Setter Target="Root.Opacity" Value="0.4"/></VisualState.Setters></VisualState>
      </VisualStateGroup>
      <VisualStateGroup x:Name="EmberveilToggleStates">
        <VisualState x:Name="EmberveilOff">
          <Storyboard><DoubleAnimation Storyboard.TargetName="KnobMove" Storyboard.TargetProperty="X" To="0" Duration="@DURATION@"/></Storyboard>
          <VisualState.Setters><Setter Target="Track.Background" Value="@OFF@"/><Setter Target="Track.BorderBrush" Value="@MUTED@"/><Setter Target="Knob.Fill" Value="@MUTED@"/></VisualState.Setters>
        </VisualState>
        <VisualState x:Name="EmberveilOn">
          <Storyboard><DoubleAnimation Storyboard.TargetName="KnobMove" Storyboard.TargetProperty="X" To="20" Duration="@DURATION@"/></Storyboard>
          <VisualState.Setters><Setter Target="Track.Background" Value="@ACCENT@"/><Setter Target="Track.BorderBrush" Value="@ACCENT@"/><Setter Target="Knob.Fill" Value="@ACCENTTEXT@"/></VisualState.Setters>
        </VisualState>
      </VisualStateGroup>
    </VisualStateManager.VisualStateGroups>
    <Border x:Name="Track" CornerRadius="10" Background="@OFF@" BorderBrush="@MUTED@" BorderThickness="1"/>
    <Border x:Name="Feedback" CornerRadius="10" Background="@TEXT@" Opacity="0" IsHitTestVisible="False"/>
    <Ellipse x:Name="Knob" Fill="@MUTED@" Width="12" Height="12" HorizontalAlignment="Left" VerticalAlignment="Center" Margin="4,0,0,0" IsHitTestVisible="False">
      <Ellipse.RenderTransform><TranslateTransform x:Name="KnobMove"/></Ellipse.RenderTransform>
    </Ellipse>
  </Grid>
</ControlTemplate>)")){
        toggle.Template(controlTemplate);
        // Host ToggleButton state names differ: drive our own visual group
        // directly from the actual IsChecked value, not implicit host states.
        const auto sync=[](const wuxc::Primitives::ToggleButton& button,bool animate){
            const auto checked=button.IsChecked();
            wux::VisualStateManager::GoToState(
                button,checked&&checked.Value()?L"EmberveilOn":L"EmberveilOff",animate);
        };
        toggle.Loaded([sync](auto const& sender,auto const&){
            sync(sender.template as<wuxc::Primitives::ToggleButton>(),false);
        });
        toggle.Checked([sync](auto const& sender,auto const&){
            sync(sender.template as<wuxc::Primitives::ToggleButton>(),true);
        });
        toggle.Unchecked([sync](auto const& sender,auto const&){
            sync(sender.template as<wuxc::Primitives::ToggleButton>(),true);
        });
        return true;
    }
    toggle.Width(60);
    toggle.Height(32);
    return false;
}
static void StyleSettingsSlider(const wuxc::Slider& slider,double minimum,double maximum,
                                double step=1,double large=10) {
    slider.Maximum(maximum);
    slider.Minimum(minimum);
    slider.StepFrequency(step);
    slider.SmallChange(step);
    slider.LargeChange(large);
    slider.IsThumbToolTipEnabled(false);
    slider.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    slider.VerticalAlignment(wux::VerticalAlignment::Center);
    slider.UseSystemFocusVisuals(true);
    if(auto controlTemplate=EmberveilTemplate(LR"(
<ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" TargetType="Slider">
  <Grid x:Name="SliderContainer" Background="Transparent" Height="32">
    <VisualStateManager.VisualStateGroups>
      <VisualStateGroup x:Name="CommonStates">
        <VisualState x:Name="Normal"/>
        <VisualState x:Name="PointerOver"/>
        <VisualState x:Name="Pressed"/>
        <VisualState x:Name="Disabled"><VisualState.Setters><Setter Target="SliderContainer.Opacity" Value="0.4"/></VisualState.Setters></VisualState>
      </VisualStateGroup>
      <VisualStateGroup x:Name="FocusStates"><VisualState x:Name="Focused"/><VisualState x:Name="Unfocused"/><VisualState x:Name="PointerFocused"/></VisualStateGroup>
    </VisualStateManager.VisualStateGroups>
    <Grid x:Name="HorizontalTemplate" Background="Transparent" VerticalAlignment="Center" Height="32">
      <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/></Grid.ColumnDefinitions>
      <Rectangle x:Name="HorizontalTrackRect" Grid.ColumnSpan="3" Fill="@TRACK@" Height="4" RadiusX="2" RadiusY="2" VerticalAlignment="Center"/>
      <Rectangle x:Name="HorizontalDecreaseRect" Grid.Column="0" Fill="@ACCENT@" Height="4" RadiusX="2" RadiusY="2" VerticalAlignment="Center"/>
      <Thumb x:Name="HorizontalThumb" Grid.Column="1" Width="20" Height="20" VerticalAlignment="Center" AutomationProperties.AccessibilityView="Raw">
        <Thumb.Template>
          <ControlTemplate TargetType="Thumb">
            <Grid Background="Transparent">
              <Ellipse Width="20" Height="20" Fill="@THUMB@" Stroke="@EDGE@" StrokeThickness="1"/>
              <Ellipse Width="10" Height="10" Fill="@ACCENT@"/>
            </Grid>
          </ControlTemplate>
        </Thumb.Template>
      </Thumb>
    </Grid>
  </Grid>
</ControlTemplate>)"))slider.Template(controlTemplate);
}
static void StyleSettingsFooterButton(const wuxc::Button& button,bool primary) {
    StyleButton(button);
    button.MinHeight(34);
    if(primary){
        button.Background(Brush(255,92,80,150));
        button.Foreground(Brush(255,255,255,255));
    }
}
static wuxc::ControlTemplate SidebarButtonTemplate() {
    return wux::Markup::XamlReader::Load(LR"(
<ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
                 xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
                 TargetType="Button">
    <Grid Background="Transparent">
        <VisualStateManager.VisualStateGroups>
            <VisualStateGroup x:Name="CommonStates">
                <VisualState x:Name="Normal"/>
                <VisualState x:Name="PointerOver">
                    <VisualState.Setters>
                        <Setter Target="Feedback.Opacity" Value="0.07"/>
                    </VisualState.Setters>
                </VisualState>
                <VisualState x:Name="Pressed">
                    <VisualState.Setters>
                        <Setter Target="Feedback.Opacity" Value="0.14"/>
                    </VisualState.Setters>
                </VisualState>
                <VisualState x:Name="Disabled"/>
            </VisualStateGroup>
        </VisualStateManager.VisualStateGroups>
        <Border Background="{TemplateBinding Background}" CornerRadius="5"/>
        <Border x:Name="Feedback" Background="{ThemeResource SystemControlForegroundBaseHighBrush}"
                CornerRadius="5" Opacity="0" IsHitTestVisible="False"/>
        <ContentPresenter Content="{TemplateBinding Content}"
                          ContentTemplate="{TemplateBinding ContentTemplate}"
                          Padding="{TemplateBinding Padding}"
                          HorizontalContentAlignment="{TemplateBinding HorizontalContentAlignment}"
                          VerticalContentAlignment="Center"/>
    </Grid>
</ControlTemplate>)").as<wuxc::ControlTemplate>();
}
// EMBERVEIL_SETTINGS_UI_END controls

static std::wstring DisplayTheme(std::wstring theme)
{
    return ResolveEffectiveTheme(theme,draft.at(L"General.AutomaticTheme")==L"1");
}
static PillPalette SettingsPillPalette(const std::wstring& theme)
{
    return ResolvePillPaletteBase(DisplayTheme(theme),false,
        draft.at(L"TaskbarPill.Appearance.BackgroundStyle")==L"transparent"||
        draft.at(L"TaskbarPill.Appearance.BackgroundOpacity")==L"0");
}
static wuxc::StackPanel ThemeSwatches(const std::wstring& theme)
{
    const auto p=SettingsPillPalette(theme);
    wuxc::StackPanel strip;
    strip.Orientation(wuxc::Orientation::Horizontal);
    strip.Spacing(3);
    strip.VerticalAlignment(wux::VerticalAlignment::Center);
    for(auto color:{p.background,p.foreground,p.countdown,p.separator}){
        wuxc::Border dot;
        dot.Width(10);
        dot.Height(10);
        dot.CornerRadius({3,3,3,3});
        dot.Background(wuxm::SolidColorBrush(color));
        dot.BorderThickness({1,1,1,1});
        dot.BorderBrush(Brush(80,125,125,125));
        strip.Children().Append(dot);
    }
    return strip;
}
static std::wstring InheritedColor(std::wstring_view key)
{
    const auto theme=DisplayTheme(draft.at(L"General.Theme"));
    const auto p=SettingsPillPalette(theme);
    const auto q=PopupThemeBase(theme,false);
    auto toRef=[](auto c){
        return RGB(c.R,c.G,c.B);
    };
    ExtendedThemeColors extended{};
    const bool ext=TryExtendedThemeColors(theme,extended);
    COLORREF c{};
    const auto suffix=key.substr(key.rfind(L'.')+1);
    if(key.starts_with(L"ThemeColorOverrides.Pill.")){
        if(suffix==L"Background")c=toRef(p.background);
        else if(suffix==L"Countdown")c=toRef(p.countdown);
        else if(suffix==L"Iqamah")c=theme==L"synthwave-84"?PopupRgb(kSynthWave.secondary):ext?PopupRgb(extended.secondary):toRef(p.countdown);
        else if(suffix==L"Separator"||suffix==L"Border")c=toRef(p.separator);
        else c=toRef(p.foreground);
    }else{
        if(suffix==L"Background")c=q.bg;
        else if(suffix==L"Border")c=q.border;
        else if(suffix==L"Rule")c=q.rule;
        else if(suffix==L"Footer")c=q.footer;
        else if(suffix==L"Muted"||suffix==L"Iqamah"||suffix==L"HijriDate")c=q.muted;
        else if(suffix==L"NextPrayerBorder"||suffix==L"NextPrayerBackground")
            c=theme==L"synthwave-84"?PopupRgb(kSynthWave.primary):q.footer;
        else if(suffix==L"NextPrayerText")
            c=theme==L"synthwave-84"?PopupRgb(kSynthWave.secondary):ext?PopupRgb(extended.secondary):q.text;
        else c=q.text;
    }
    wchar_t hex[8]{};
    swprintf_s(hex,L"#%02X%02X%02X",GetRValue(c),GetGValue(c),GetBValue(c));
    return hex;
}
static wuxc::Viewbox PrayerStylePreview(std::wstring_view style)
{
    wuxc::Viewbox preview;
    preview.Width(16 * PrayerIconAspect(style));
    preview.Height(16);
    preview.VerticalAlignment(wux::VerticalAlignment::Center);
    preview.IsHitTestVisible(false);
    const auto ink=s_light ? winrt::Windows::UI::Color{255,45,45,45}
                           : winrt::Windows::UI::Color{255,232,232,232};
    preview.Child(MakePrayerIconArtwork(style,L"Fajr",ink));
    return preview;
}

// Emberveil adapter: dropdown decorations and same-selection policy.
static constexpr bool kEmberveilReapplySameSelection = false;
static wux::UIElement EmberveilDropdownPreview(const std::vector<std::wstring>& themes,
                                               const std::vector<std::wstring>& iconStyles,int index){
    if(index<0)return nullptr;
    if(static_cast<size_t>(index)<themes.size())return ThemeSwatches(themes[index]);
    if(static_cast<size_t>(index)<iconStyles.size())return PrayerStylePreview(iconStyles[index]);
    return nullptr;
}

// EMBERVEIL_SETTINGS_UI_BEGIN dropdown 
struct DropdownState {
    std::vector<std::wstring> labels, themes, iconStyles;
    int sel = 0;
    std::function<void(int)> onPick;
    wuxc::TextBlock text{ nullptr };
    wuxc::StackPanel current{nullptr};
};

static wuxc::Button MakeDropdown(std::vector<std::wstring> labels, int sel, std::function<void(int)> onPick, std::vector<std::wstring> themes = {},
                                  bool labelsAreDisplayText = false, std::vector<std::wstring> iconStyles = {}) {
    using winrt::hstring;
    auto st = std::make_shared<DropdownState>();
    if(!labelsAreDisplayText)
        for(auto& label:labels)label=EmberveilTranslateLabel(label);
    st->labels = std::move(labels);
    st->themes = std::move(themes);
    st->iconStyles = std::move(iconStyles);
    st->sel = st->labels.empty() ? 0 : std::clamp(sel, 0, (int)st->labels.size() - 1);
    st->onPick = std::move(onPick);

    wuxc::Grid content;
    content.ColumnSpacing(10);
    for (auto w : { wux::GridUnitType::Star, wux::GridUnitType::Auto }) {
        wuxc::ColumnDefinition col;
        col.Width(wux::GridLength{ 1.0, w });
        content.ColumnDefinitions().Append(col);
    }
    wuxc::TextBlock text;
    text.Text(hstring{ st->labels.empty() ? std::wstring{} : st->labels[st->sel] });
    text.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    text.VerticalAlignment(wux::VerticalAlignment::Center);
    st->text = text;
    wuxc::TextBlock chevron;
    chevron.Text(hstring{ L"\uE972" });
    chevron.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    chevron.FontSize(10);
    chevron.Opacity(0.7);
    chevron.VerticalAlignment(wux::VerticalAlignment::Center);
    chevron.RenderTransformOrigin(winrt::Windows::Foundation::Point{ 0.5f, 0.5f });
    wuxm::RotateTransform turn;
    chevron.RenderTransform(turn);
    wuxc::Grid::SetColumn(chevron, 1);
    st->current=wuxc::StackPanel();
    st->current.Orientation(wuxc::Orientation::Horizontal);
    st->current.Spacing(8);
    if(auto preview=EmberveilDropdownPreview(st->themes,st->iconStyles,st->sel))st->current.Children().Append(preview);
    st->current.Children().Append(text);
    content.Children().Append(st->current);
    content.Children().Append(chevron);

    wuxc::Button btn;
    StyleButton(btn,true);
    btn.Content(content);
    btn.Padding(wux::Thickness{ 11, 5, 10, 6 });
    btn.MinWidth(120);
    btn.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    btn.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);

    wuxc::Flyout fly;
    fly.Placement(winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutPlacementMode::BottomEdgeAlignedLeft);
    wux::Style presenter(winrt::xaml_typename<wuxc::FlyoutPresenter>());
    presenter.Setters().Append(wux::Setter(wuxc::Control::PaddingProperty(), winrt::box_value(wux::Thickness{ 4, 4, 4, 4 })));
    presenter.Setters().Append(wux::Setter(wuxc::Control::CornerRadiusProperty(), winrt::box_value(wux::CornerRadius{ 8, 8, 8, 8 })));
    presenter.Setters().Append(wux::Setter(wux::FrameworkElement::MinWidthProperty(), winrt::box_value(0.0)));
    presenter.Setters().Append(wux::Setter(wux::FrameworkElement::MaxWidthProperty(), winrt::box_value(640.0)));
    fly.FlyoutPresenterStyle(presenter);

    // Rebuilt on every open: the items animate in each time, and the list is as
    // wide as the button. The handlers hold the button and flyout weakly; the
    // button's own Click handler is what keeps the flyout alive.
    winrt::weak_ref<wuxc::Button> weakBtn = btn;
    winrt::weak_ref<wuxc::Flyout> weakFly = fly;
    fly.Opening([st, weakBtn, weakFly, turn](auto const&, auto const&) {
        auto b = weakBtn.get();
        auto f = weakFly.get();
        if (!b || !f) return;
        turn.Angle(180.0);
        wuxc::StackPanel list;
        list.Spacing(2);
        list.XYFocusKeyboardNavigation(wux::Input::XYFocusKeyboardNavigationMode::Enabled);
        list.ChildrenTransitions(EntranceTransitions(-10));
        for (int i = 0; i < (int)st->labels.size(); i++) {
            const bool current = i == st->sel;
            wuxc::Grid line;
            line.ColumnSpacing(10);
            for (auto w : { wux::GridUnitType::Auto, wux::GridUnitType::Star }) {
                wuxc::ColumnDefinition col;
                col.Width(wux::GridLength{ 1.0, w });
                line.ColumnDefinitions().Append(col);
            }
            wuxc::Border pill;  // the current option's accent mark
            pill.Width(3);
            pill.Height(16);
            pill.CornerRadius(wux::CornerRadius{ 1.5, 1.5, 1.5, 1.5 });
            pill.Background(current ? AccentBrush() : Brush(0, 0, 0, 0));
            pill.VerticalAlignment(wux::VerticalAlignment::Center);
            wuxc::TextBlock label;
            label.Text(hstring{ st->labels[i] });
            label.TextTrimming(wux::TextTrimming::CharacterEllipsis);
            label.VerticalAlignment(wux::VerticalAlignment::Center);
            wuxc::Grid::SetColumn(label, 1);
            line.Children().Append(pill);
            wuxc::StackPanel choice;
            choice.Orientation(wuxc::Orientation::Horizontal);
            choice.Spacing(8);
            if(auto preview=EmberveilDropdownPreview(st->themes,st->iconStyles,i))choice.Children().Append(preview);
            choice.Children().Append(label);
            wuxc::Grid::SetColumn(choice,1);
            line.Children().Append(choice);

            wuxc::Button item;
            StyleButton(item);
            item.Content(line);
            item.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            item.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);
            item.Padding(wux::Thickness{ 8, 7, 12, 8 });
            item.BorderThickness(wux::Thickness{ 0, 0, 0, 0 });
            item.CornerRadius(wux::CornerRadius{ 4, 4, 4, 4 });
            item.Background(current ? (s_light ? Brush(12, 0, 0, 0) : Brush(16, 255, 255, 255)) : Brush(0, 0, 0, 0));
            item.Click([st, weakFly, i](auto const&, auto const&) {
                if (auto f = weakFly.get()) f.Hide();
                if (i == st->sel) {
                    if (kEmberveilReapplySameSelection && st->onPick) st->onPick(i);
                    return;
                }
                st->sel = i;
                st->text.Text(hstring{ st->labels[i] });
                if(st->current.Children().Size()>1)st->current.Children().RemoveAt(0);
                if(auto preview=EmberveilDropdownPreview(st->themes,st->iconStyles,i))
                    st->current.Children().InsertAt(0,preview);
                if (st->onPick) st->onPick(i);
            });
            list.Children().Append(item);
        }
        wuxc::ScrollViewer scroll;
        scroll.Content(list);
        scroll.MaxHeight(360);
        scroll.Width(std::max(b.ActualWidth() - 8.0, 120.0));
        scroll.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Auto);
        f.Content(scroll);
    });
    fly.Opened([st, weakFly](auto const&, auto const&) {
        try {
            auto f = weakFly.get();
            auto scroll = f ? f.Content().try_as<wuxc::ScrollViewer>() : nullptr;
            auto list = scroll ? scroll.Content().try_as<wuxc::StackPanel>() : nullptr;
            if (list && st->sel < (int)list.Children().Size())
                list.Children().GetAt(st->sel).as<wuxc::Button>().Focus(wux::FocusState::Programmatic);
        } catch (...) { LogException(L"Focusing settings dropdown"); }
    });
    fly.Closed([turn](auto const&, auto const&) {
        turn.Angle(0.0);
    });
    btn.Click([fly, weakBtn](auto const&, auto const&) {
        if (auto b = weakBtn.get()) fly.ShowAt(b);
    });
    return btn;
}
// EMBERVEIL_SETTINGS_UI_END dropdown

static bool OpenTranslationDraft()
{
    constexpr PCWSTR url=L"https://github.com/hheitlager/windhawk-mawaqit/issues/new?title=%5BTranslation%5D%20"
        L"&body=Language%3A%20%0ALocale%20code%3A%20%0A%0AAttach%20your%20language%20pack%20JSON%20here%20"
        L"or%20in%20the%20first%20comment.%20A%20link%20to%20a%20pull%20request%20also%20works.%0A";
    return reinterpret_cast<INT_PTR>(ShellExecuteW(settingsWindow.load(), L"open",
        url, nullptr, nullptr, SW_SHOWNORMAL)) > 32;
}

static bool OpenIssue(bool bug)
{
    constexpr PCWSTR bugUrl=L"https://github.com/hheitlager/windhawk-mawaqit/issues/new?title=%5BBug%5D%20&body=%23%23%20What%20happened%3F%0A%0A%0A%23%23%20What%20did%20you%20expect%3F%0A%0A%0A%23%23%20Steps%20to%20reproduce%0A1.%20%0A2.%20%0A%0A%23%23%20Versions%20and%20diagnostics%0APaste%20Copy%20diagnostics%20here%20if%20useful%2C%20and%20add%20your%20Windhawk%20version.%0A";
    constexpr PCWSTR featureUrl=L"https://github.com/hheitlager/windhawk-mawaqit/issues/new?title=%5BFeature%5D%20&body=%23%23%20What%20are%20you%20trying%20to%20do%3F%0A%0A%0A%23%23%20What%20would%20you%20like%20Mawaqit%20to%20do%3F%0A%0A%0A%23%23%20Current%20workaround%20%28if%20any%29%0A";
    return reinterpret_cast<INT_PTR>(ShellExecuteW(settingsWindow.load(),L"open",
               bug?bugUrl:featureUrl,nullptr,nullptr,SW_SHOWNORMAL))>32;
}

static bool CopyDiagnostics()
{
    // Allowlisted snapshot only: no settings export, identifiers, paths or logs.
#ifdef WH_MOD_VERSION
    std::wstring text = L"Mawaqit: " + std::wstring(WH_MOD_VERSION) + L"\r\n";
#else
    std::wstring text = L"Mawaqit: 0.9.1\r\n";
#endif
    OSVERSIONINFOW version{};
    version.dwOSVersionInfoSize = sizeof(version);
    using GetVersion = LONG(WINAPI*)(OSVERSIONINFOW*);
    const auto module = GetModuleHandleW(L"ntdll.dll");
    const auto getVersion = module
        ? reinterpret_cast<GetVersion>(GetProcAddress(module, "RtlGetVersion")) : nullptr;
    if (getVersion && getVersion(&version) == 0)
    {
        text += L"Windows build: " + std::to_wstring(version.dwBuildNumber);
        DWORD revision = 0, bytes = sizeof(revision);
        if (RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
                         L"UBR", RRF_RT_REG_DWORD, nullptr, &revision, &bytes) == ERROR_SUCCESS)
            text += L"." + std::to_wstring(revision);
        text += L"\r\n";
    }
    else
        text += L"Windows build: unavailable\r\n";

    std::wstring snapshot;
    const HWND primary = taskwin::FindCurrentProcessTaskbarWnd();
    const bool captured = primary && folder_menus_dispatch::RunFromWindowThread(
        primary, [](void* data) {
            auto& out = *static_cast<std::wstring*>(data);
            auto add = [&](PCWSTR label, const std::wstring& value) {
                out += std::wstring(label) + L": " + value + L"\r\n";
            };
            constexpr PCWSTR languages[] = {L"ar", L"de", L"fr", L"nl", L"tr"};
            const int locale = localization::active.load();
            add(L"Display language", locale >= 0 && locale < 5 ? languages[locale] : L"en");
            AcquireSRWLockShared(&valuesLock);
            const bool preview = liveVisible && !liveOverrides.empty();
            ReleaseSRWLockShared(&valuesLock);
            add(L"Settings", g_settingsPending.load() ? L"update pending; values below are currently applied"
                                                       : preview ? L"live preview" : L"saved");
            add(L"Taskbar placement", g_position);
            add(L"Pill width mode", g_width == 0 ? L"auto" : L"fixed");
            add(L"Pill font", std::to_wstring(g_fontSize) + L" DIP, weight " +
                             std::to_wstring(g_pillFontWeight));
            add(L"Pill countdown", !g_showCountdown ? L"hidden"
                : g_prayerStatus == PrayerStatus::Passed ? L"Time passed"
                : g_prayerStatus == PrayerStatus::Now ? L"Now"
                : g_countdownSeconds >= 0 ? L"countdown" : L"unavailable");
            add(L"Calculated pill width", std::to_wstring(std::lround(EffectivePillWidth())) + L" DIP");
            add(L"Popup material", PopupMaterial());
            add(L"Prayer notifications", g_prayerNotifications ? L"enabled" : L"disabled");
            SYSTEMTIME now{};
            GetLocalTime(&now);
            add(L"Schedule data", g_today.empty() ? L"unavailable" :
                g_scheduleCalendarDay == CalendarDay(now) ? L"loaded for today" : L"loaded for another day");

            unsigned secondary = 0;
            for (const auto& bar : mawaqit_monitor_discovery::EnumerateTaskbars())
            {
                std::wstring label = bar.primaryTaskbar ? L"Primary taskbar" :
                    L"Secondary taskbar " + std::to_wstring(++secondary);
                const UINT dpi = GetDpiForWindow(bar.hwnd);
                RECT bounds{};
                MONITORINFO monitor{sizeof(monitor)};
                PCWSTR edge = L"unknown edge";
                if (GetWindowRect(bar.hwnd, &bounds) && GetMonitorInfoW(bar.monitor, &monitor))
                {
                    if (bounds.right - bounds.left >= bounds.bottom - bounds.top)
                        edge = (bounds.top - monitor.rcMonitor.top <= monitor.rcMonitor.bottom - bounds.bottom)
                            ? L"top" : L"bottom";
                    else
                        edge = (bounds.left - monitor.rcMonitor.left <= monitor.rcMonitor.right - bounds.right)
                            ? L"left" : L"right";
                }
                std::wstring details = edge;
                details += dpi ? L", " + std::to_wstring(dpi) + L" DPI" : L", DPI unavailable";
                Grid pill{nullptr};
                if (GetWindowThreadProcessId(bar.hwnd, nullptr) == GetCurrentThreadId())
                {
                    if (bar.primaryTaskbar) pill = g_pill;
                    else for (const auto& instance : g_secondaryClocks)
                        if (instance.taskbar == bar.hwnd) { pill = instance.pill.get(); break; }
                }
                if (pill && pill.Visibility() == Visibility::Visible && pill.ActualWidth() > 0)
                    details += L", actual pill width " + std::to_wstring(std::lround(pill.ActualWidth())) + L" DIP";
                else
                    details += L", actual pill width unavailable";
                add(label.c_str(), details);
            }
        }, &snapshot, L"Windhawk_Mawaqit_TaskbarDispatch", 1000);
    text += captured ? snapshot : L"Live taskbar diagnostics: unavailable\r\n";
    return CopyText(text);
}

static PCWSTR SettingHelp(std::wstring_view key)
{
    if(key==L"General.AutomaticTheme")return L"Switches between light and dark variants when the theme has both.";
    if(key==L"TaskbarPill.Layout.Width")return L"Use 0 for automatic width, or set a fixed width from 190 to 400.";
    if(key==L"TaskbarPill.Content.ShowNextPrayerTime")return L"Only affects the taskbar time. The countdown and popup schedule stay unchanged.";
    if(key==L"Popup.Behavior.PrayerNotifications")return L"Get Windows alerts at prayer time. Use the bells in the schedule to mute individual prayers.";
    if(key==L"Popup.Behavior.PrayerTracker")return L"Mark prayers locally and show a reminder after Now ends.";
    if(key==L"Popup.Behavior.MinimumNowMinutes")return L"Start at adhan. A later iqamah keeps Now visible longer.";
    if(key==L"Popup.Behavior.PassedReminderMinutes")return L"Start after Now ends. Use 0 for Off.";
    if(key==L"Popup.Behavior.AutoCloseSeconds")return L"Use 0 to keep the popup open until it is dismissed.";
    if(key==L"Popup.Appearance.BackgroundOpacity")return L"Follow the taskbar pill opacity or set a separate value.";
    if(key==L"Advanced.RefreshHours")return L"How often to refresh the prayer schedule, in hours.";
    return nullptr;
}

// Product adapter selects content and callbacks, not control appearance.
// EMBERVEIL_SETTINGS_UI_BEGIN settings_view 
struct SettingsView {

    // Presentation state only; drafts and saved values are never discarded
    // when a group is collapsed or the user switches pages.
    std::map<std::wstring, bool> collapsedGroups;
    struct GroupMotion {
        wux::FrameworkElement content{nullptr};
        wuxm::RotateTransform rotation{nullptr};
        wuxm::RectangleGeometry clip{nullptr};
        double naturalHeight = 0, fromHeight = 0, toHeight = 0;
        double fromAngle = 0, toAngle = 0;
        ULONGLONG started = 0;
        bool collapse = false;
    };
    std::map<std::wstring, GroupMotion> groupMotions;
    wux::DispatcherTimer groupTimer{nullptr};

    static void FinishGroupMotion(GroupMotion& motion) {
        motion.content.Visibility(motion.collapse ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        motion.content.Height(std::numeric_limits<double>::quiet_NaN());
        motion.content.Clip(nullptr);
        motion.content.IsHitTestVisible(true);
        motion.rotation.Angle(motion.toAngle);
    }

    void StopGroupMotion() {
        if (groupTimer) groupTimer.Stop();
        for (auto& [key, motion] : groupMotions) FinishGroupMotion(motion);
        groupMotions.clear();
    }

    void TickGroupMotion() {
        const auto now = GetTickCount64();
        for (auto it = groupMotions.begin(); it != groupMotions.end();) {
            auto& motion = it->second;
            const double t = std::min(1.0, (now - motion.started) / 220.0);
            // Smoothstep: ease in and out without overshooting layout bounds.
            const double eased = t * t * (3.0 - 2.0 * t);
            const double height = motion.fromHeight + (motion.toHeight - motion.fromHeight) * eased;
            motion.content.Height(height);
            const double width = std::max(motion.content.ActualWidth(), page.ActualWidth());
            motion.clip.Rect({0, 0, static_cast<float>(width), static_cast<float>(height)});
            motion.rotation.Angle(motion.fromAngle + (motion.toAngle - motion.fromAngle) * eased);
            if (t >= 1.0) {
                FinishGroupMotion(motion);
                it = groupMotions.erase(it);
            } else ++it;
        }
        if (groupMotions.empty() && groupTimer) groupTimer.Stop();
    }

    void AnimateGroup(const std::wstring& key, const wux::FrameworkElement& content,
                      const wuxm::RotateTransform& rotation, bool collapse, double width) {
        const double toAngle = collapse ? 0.0 : 90.0;
        // No animations when the Windows reduced-motion setting is active.
        if (!MotionOn() || width <= 0) {
            groupMotions.erase(key);
            content.Visibility(collapse ? wux::Visibility::Collapsed : wux::Visibility::Visible);
            content.Height(std::numeric_limits<double>::quiet_NaN());
            content.Clip(nullptr);
            content.IsHitTestVisible(true);
            rotation.Angle(toAngle);
            return;
        }

        double naturalHeight = 0, fromHeight = 0;
        if (auto active = groupMotions.find(key); active != groupMotions.end()) {
            // Reverse from the visible pose rather than starting over.
            naturalHeight = active->second.naturalHeight;
            fromHeight = content.Height();
        } else if (collapse) {
            naturalHeight = fromHeight = content.ActualHeight();
        } else {
            // Measure at the available page width before publishing a visible
            // frame. The old collapsed body has no usable ActualHeight.
            content.Height(std::numeric_limits<double>::quiet_NaN());
            content.Visibility(wux::Visibility::Visible);
            content.Measure({static_cast<float>(width), std::numeric_limits<float>::infinity()});
            const auto margin = content.Margin();
            naturalHeight = std::max(0.0, static_cast<double>(content.DesiredSize().Height)
                                           - margin.Top - margin.Bottom);
        }
        if (!std::isfinite(naturalHeight) || naturalHeight <= 0) {
            content.Visibility(collapse ? wux::Visibility::Collapsed : wux::Visibility::Visible);
            content.Height(std::numeric_limits<double>::quiet_NaN());
            content.Clip(nullptr);
            content.IsHitTestVisible(true);
            rotation.Angle(toAngle);
            groupMotions.erase(key);
            return;
        }
        const double toHeight = collapse ? 0.0 : naturalHeight;
        wuxm::RectangleGeometry clip;
        clip.Rect({0, 0, static_cast<float>(width), static_cast<float>(fromHeight)});
        content.Clip(clip);
        content.Height(fromHeight);
        content.Visibility(wux::Visibility::Visible);
        content.IsHitTestVisible(false);
        groupMotions[key] = {content, rotation, clip, naturalHeight, fromHeight, toHeight,
            rotation.Angle(), toAngle, GetTickCount64(), collapse};
        if (!groupTimer) {
            groupTimer = wux::DispatcherTimer();
            groupTimer.Interval(std::chrono::milliseconds(16));
            groupTimer.Tick([this](auto const&, auto const&) {
                TickGroupMotion();
            });
        }
        groupTimer.Start();
    }
    std::vector<wux::FrameworkElement> rowLabels;
    std::vector<std::pair<const Field*,wuxc::Control>> controls;
    void UpdateEnabled()
    {
        const auto on=[](PCWSTR key){
            return draft.at(key)==L"1";
        };
        size_t rowIndex=0;
        for(auto& [field,control]:controls){
            std::wstring_view key=field->key;
            bool enabled=true;
            if(key==L"General.ShowAmPm")enabled=draft.at(L"General.TimeFormat")==L"12h";
            if(key==L"TaskbarPill.Content.ShowNextPrayerTime")enabled=draft.at(L"TaskbarPill.Content.ShowNextPrayer")!=L"none";
            if(key==L"TaskbarPill.Content.NextPrayerIconStyle"){
                auto& mode=draft.at(L"TaskbarPill.Content.ShowNextPrayer");
                enabled=mode==L"icon"||mode==L"both";
            }
            if(key==L"TaskbarPill.Appearance.BorderOpacity")enabled=on(L"TaskbarPill.Appearance.ShowBorder");
            if(key==L"Popup.Content.PrayerIconStyle")enabled=on(L"Popup.Content.ShowPrayerIcons");
            if(key==L"Popup.Layout.AttachedCornerStyle")enabled=draft.at(L"Popup.Layout.Placement")==L"attached";
            if(key==L"Popup.Behavior.HoverOpenDelayMs"||key==L"Popup.Behavior.HoverCloseDelayMs")
                enabled=on(L"Popup.Behavior.Enabled")&&on(L"Popup.Behavior.OpenOnHover");
            if(key==L"Popup.Behavior.PassedReminderMinutes")enabled=on(L"Popup.Behavior.PrayerTracker");
            if(key.starts_with(L"Popup.")&&key!=L"Popup.Behavior.PrayerNotifications"&&key!=L"Popup.Behavior.Enabled"&&key!=L"Popup.Behavior.MinimumNowMinutes")
                enabled=enabled&&on(L"Popup.Behavior.Enabled");
            control.IsEnabled(enabled);
            rowLabels[rowIndex++].Opacity(enabled?1.0:0.5);
        }
    }

    void Changed(const Field& f,std::wstring value)
    {
        draft[f.key]=std::move(value);
        UpdateEnabled();
        PublishDraft();
        UpdateDraftActions();
        if (!saveThread) status.Text(localization::Text(L""));
    }

    void PublishDraft()
    {
        Values next;
        const bool hasDisplay=draft.at(L"TaskbarPill.Monitors.ShowPrimaryMonitor")==L"1"||
                              draft.at(L"TaskbarPill.Monitors.ShowSecondaryMonitors")==L"1";
        for(const auto& [key,v]:draft){
            if(v==initial.at(key)||!Valid(*Find(key),v)||key==L"General.DisplayLanguage")continue;
            if(!hasDisplay&&std::wstring_view(key).starts_with(L"TaskbarPill.Monitors."))continue;
            next.emplace(key,v);
        }
        PublishLive(std::move(next));
    }

    void SyncWindhawkSettings()
    {
        if (saveThread) return;
        auto oldDraft=draft, oldInitial=initial;
        ReadDraft();
        for (auto& [key,value] : draft)
            if (initial.at(key)==oldInitial.at(key) && oldDraft.at(key)!=oldInitial.at(key))
                value=std::move(oldDraft.at(key));
        PublishDraft();
        RefreshSettingsLanguage();
    }
    wuxc::StackPanel page;
    wuxc::ScrollViewer scroll;
    wuxc::StackPanel nav;
    wuxm::CompositeTransform marker, pageTransform;
    wma::Storyboard markerAnimation{nullptr}, pageFade{nullptr}, pageEntrance{nullptr};

    void StopPageEntrance() {
        if (pageEntrance) {
            pageEntrance.Stop();
            pageEntrance = nullptr;
        }
    }

    void AnimatePageEntrance() {
        StopPageEntrance();
        if (!MotionOn()) return;
        pageEntrance = wma::Storyboard();
        AddMotion(pageEntrance, page, L"Opacity", 0.0, 0.0, 1.0, 0, 180);
        AddMotion(pageEntrance, pageTransform, L"TranslateY", 12.0, 12.0, 0.0, 0, 220);
        pageEntrance.Completed([this](auto const&, auto const&) {
            StopPageEntrance();
        });
        pageEntrance.Begin();
    }
    int selected=-1, pending=-1;

    void SelectPage(int index)
    {
        if(index==selected)return;
        const int old=selected;
        selected=pending=index;
        for(uint32_t i=0;i<nav.Children().Size();++i)
            nav.Children().GetAt(i).as<wuxc::Button>().Background(
                static_cast<int>(i)==index?(s_light?Brush(18,0,0,0):Brush(22,255,255,255)):Brush(0,0,0,0));
        if(markerAnimation){
            markerAnimation.Stop();
            markerAnimation=nullptr;
        }
        const double from=old*40.0+12.0, to=index*40.0+12.0;
        marker.TranslateY(to);
        marker.ScaleY(1);
        if(old>=0&&MotionOn()){
            markerAnimation=wma::Storyboard();
            AddMotion(markerAnimation,marker,L"TranslateY",from,std::min(from,to),to,110,360);
            AddMotion(markerAnimation,marker,L"ScaleY",1.0,1.0+std::abs(to-from)/16.0,1.0,110,360);
            markerAnimation.Begin();
        }
        if(pageFade)return;
        if (old < 0 || !MotionOn()) {
            ShowPage(index, true);
            return;
        }
        StopPageEntrance();
        pageFade=wma::Storyboard();
        AddMotion(pageFade,page,L"Opacity",1,1,0,0,90);
        pageFade.Completed([this](auto const&,auto const&){
            auto completed=pageFade;
            pageFade=nullptr;
            completed.Stop();
            ShowPage(pending, true);
        });
        pageFade.Begin();
    }

    void StopMotion()
    {
        StopGroupMotion();
        StopPageEntrance();
        if(pageFade){
            pageFade.Stop();
            pageFade=nullptr;
        }
        if(markerAnimation){
            markerAnimation.Stop();
            markerAnimation=nullptr;
        }
    }
    wuxc::TextBlock status, draftStatus;
    wuxc::Button saveButton, discardButton;


    void UpdateDraftActions()
    {
        const bool dirty=draft!=initial;
        saveButton.IsEnabled(!saveThread && (dirty || HasSavedOverrides()));
        discardButton.IsEnabled(!saveThread && dirty);
        draftStatus.Text(EmberveilTranslateLabel(dirty?L"Unsaved changes":L"No unsaved changes"));
    }
    void DiscardDraft()
    {
        if (saveThread) return;
        ReadDraft();
        PublishLive({});
        if(pageFade){
            pageFade.Stop();
            pageFade=nullptr;
        }
        ShowPage(selected);
        status.Text(localization::Text(L"Draft discarded."));
    }
    static wuxc::Grid InlineOptions(const wuxc::Button& mode,
                                    const wux::FrameworkElement& custom)
    {
        wuxc::Grid options;
        options.ColumnSpacing(8);
        options.RowSpacing(4);
        wuxc::ColumnDefinition modeColumn, customColumn;
        modeColumn.Width({3,wux::GridUnitType::Star});
        customColumn.Width({1,wux::GridUnitType::Star});
        customColumn.MinWidth(52);
        options.ColumnDefinitions().Append(modeColumn);
        options.ColumnDefinitions().Append(customColumn);
        wuxc::RowDefinition first, second;
        first.Height({1,wux::GridUnitType::Auto});
        second.Height({1,wux::GridUnitType::Auto});
        options.RowDefinitions().Append(first);
        options.RowDefinitions().Append(second);
        mode.MinWidth(0);
        mode.VerticalAlignment(wux::VerticalAlignment::Center);
        custom.VerticalAlignment(wux::VerticalAlignment::Center);
        options.Children().Append(mode);
        options.Children().Append(custom);
        const auto place=[mode,custom](bool stacked){
            wuxc::Grid::SetColumnSpan(mode,stacked?2:1);
            wuxc::Grid::SetColumn(custom,stacked?0:1);
            wuxc::Grid::SetRow(custom,stacked?1:0);
            wuxc::Grid::SetColumnSpan(custom,stacked?2:1);
        };
        place(false);
        // Keep controls aligned and stack them when the shared column is narrow.
        options.SizeChanged([place](auto const&,auto const& args){
            const bool narrow=args.NewSize().Width<210;
            const bool wasNarrow=args.PreviousSize().Width<210;
            if(args.PreviousSize().Width==0 || narrow!=wasNarrow)place(narrow);
        });
        return options;
    }

    wuxc::Grid MakeRangeEditor(const Field& f,const wuxc::Slider& slider,long minimum,long maximum,
                               long value,double step,double large,double numberWidth,
                               std::function<std::wstring(int)> format,
                               std::function<void(int)> changed)
    {
        StyleSettingsSlider(slider,minimum,maximum,step,large);
        slider.Value(std::clamp(value,minimum,maximum));
        wux::Automation::AutomationProperties::SetName(slider,EmberveilTranslateLabel(f.label));
        wuxc::Grid row;
        wuxc::ColumnDefinition track, number;
        track.Width({1,wux::GridUnitType::Star});
        number.Width({numberWidth,wux::GridUnitType::Pixel});
        row.ColumnDefinitions().Append(track);
        row.ColumnDefinitions().Append(number);
        row.Children().Append(slider);
        auto label=Text(format(static_cast<int>(slider.Value())).c_str());
        label.HorizontalAlignment(wux::HorizontalAlignment::Right);
        label.VerticalAlignment(wux::VerticalAlignment::Center);
        label.IsHitTestVisible(false);
        wuxc::Grid::SetColumn(label,1);
        row.Children().Append(label);
        slider.ValueChanged([label,format=std::move(format),changed=std::move(changed)](auto const&,auto const& args){
            const int next=static_cast<int>(std::lround(args.NewValue()));
            label.Text(format(next));
            changed(next);
        });
        return row;
    }
    wuxc::Grid MakeRow(const Field& f)
    {
        wuxc::Grid row;
        const bool poolItem = std::wstring_view(f.key).starts_with(L"Transitions.Random");
        const PCWSTR help=SettingHelp(f.key);
        row.MinHeight(poolItem ? 38 : 47);
        row.Padding(poolItem ? wux::Thickness{8,3,8,3} : wux::Thickness{0,5,0,5});
        wuxc::ColumnDefinition labelCol,inputCol;
        labelCol.Width({3,wux::GridUnitType::Star});
        inputCol.Width({poolItem ? 1.0 : 2.0,
                        poolItem ? wux::GridUnitType::Auto : wux::GridUnitType::Star});
        row.ColumnDefinitions().Append(labelCol);
        row.ColumnDefinitions().Append(inputCol);
        wuxc::StackPanel label;
        label.Margin({0,0,12,0});
        label.VerticalAlignment(wux::VerticalAlignment::Center);
        label.Spacing(3);
        wuxc::StackPanel titleLine;
        titleLine.Orientation(wuxc::Orientation::Horizontal);
        titleLine.Spacing(6);
        auto title = Text(f.label);
        title.VerticalAlignment(wux::VerticalAlignment::Center);
        titleLine.Children().Append(title);
        label.Children().Append(titleLine);
        if (help && *help) {
            auto details = Text(help, 12);
            StyleSettingsDescription(details);
            label.Children().Append(details);
        }
        if(std::wstring_view(f.key)==L"TaskbarPill.Layout.Margins"){
            wuxc::Button info;
            StyleButton(info);
            wuxc::FontIcon glyph;
            glyph.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
            glyph.Glyph(L"\uE946");
            glyph.FontSize(12);
            info.Content(glyph);
            info.Padding({6,3,6,3});
            wux::Automation::AutomationProperties::SetName(info,localization::Text(L"How to enter margins"));
            wuxc::Flyout tip;
            auto explanation=Text(L"Margins move the pill relative to its taskbar position. "
                                  L"For example, set Bottom to 4 to add four units below the pill. "
                                  L"Each value can be from −100 to 100.",13);
            explanation.MaxWidth(270);
            tip.Content(explanation);
            info.Flyout(tip);
            info.VerticalAlignment(wux::VerticalAlignment::Center);
            titleLine.Children().Append(info);
        }
        row.Children().Append(label);
        const auto* field = &f;
        const auto& value = draft.at(f.key);
        wuxc::Control control{nullptr};
        wuxc::Control labelFocus{nullptr};
        wux::FrameworkElement adornment{nullptr};
        if (!f.options.empty()) {
            std::vector<std::wstring> labels, themes,iconStyles;
            int selectedOption = 0;
            for (size_t i = 0; i < f.options.size(); ++i) {
                labels.emplace_back(f.options[i].label);
                if (std::wstring_view(f.key)==L"Appearance.Theme"||std::wstring_view(f.key)==L"General.Theme")themes.emplace_back(f.options[i].value);
                if(std::wstring_view(f.key)==L"TaskbarPill.Content.NextPrayerIconStyle"||std::wstring_view(f.key)==L"Popup.Content.PrayerIconStyle")iconStyles.emplace_back(f.options[i].value);
            }
            for (size_t i = 0; i < f.options.size(); ++i)
                if (value == f.options[i].value) selectedOption = static_cast<int>(i);
            control = MakeDropdown(std::move(labels), selectedOption, [this, field](int index) {
                Changed(*field, field->options[static_cast<size_t>(index)].value);
            }, std::move(themes),false,std::move(iconStyles));
        } else if (f.type == 1 || f.type == 4) {
            wuxc::Primitives::ToggleButton toggle;
            const bool templated=StyleSettingsToggle(toggle,poolItem);
            const bool stringToggle=f.type==4;
            toggle.IsChecked(winrt::box_value(value==(stringToggle?L"on":L"1")).as<winrt::Windows::Foundation::IReference<bool>>());
            if(!templated)toggle.Content(winrt::box_value(winrt::hstring{EmberveilTranslateLabel(value==(stringToggle?L"on":L"1")?L"On":L"Off")}));
            const auto weak=winrt::make_weak(toggle);
            toggle.Checked([this,field,stringToggle,templated,weak](auto const&,auto const&){
                if(!templated)if(auto b=weak.get())b.Content(winrt::box_value(winrt::hstring{EmberveilTranslateLabel(L"On")}));
                Changed(*field,stringToggle?L"on":L"1");
            });
            toggle.Unchecked([this,field,stringToggle,templated,weak](auto const&,auto const&){
                if(!templated)if(auto b=weak.get())b.Content(winrt::box_value(winrt::hstring{EmberveilTranslateLabel(L"Off")}));
                Changed(*field,stringToggle?L"off":L"0");
            });
            control=toggle;
        }else if(std::wstring_view(f.key)==L"Popup.Layout.ScalePercent"){
            std::vector<std::wstring> values{L"100",L"125",L"150",L"175"};
            std::vector<std::wstring> labels{L"100% (Recommended)",L"125%",L"150%",L"175%"};
            const auto match=std::find(values.begin(),values.end(),value);
            const int selected=static_cast<int>(match-values.begin());
            if(match==values.end()){
                values.push_back(value);
                labels.push_back(localization::Format(L"settings.custom-percent",L"{value}% (Custom)",{{L"{value}",value}}));
            }
            control=MakeDropdown(std::move(labels),selected,[this,field,values=std::move(values)](int index){
                Changed(*field,values[static_cast<size_t>(index)]);
            });
        }else if(const std::wstring_view key=f.key;
                 key==L"TaskbarPill.Layout.Width"||key==L"TaskbarPill.Layout.Height"||
                 key.ends_with(L"DelayMs")||key.ends_with(L".AutoCloseSeconds")||
                 key==L"Advanced.RefreshHours"){
            const bool width=key.ends_with(L".Width");
            const bool autoSize=width||key.ends_with(L".Height");
            std::vector<std::wstring> values,labels;
            if(autoSize){
                values={L"0"};
                labels={L"Automatic"};
            }else if(key.ends_with(L"DelayMs")){
                values={L"0",L"250",L"500",L"750",L"1000"};
                labels={L"No delay",L"250 ms",L"500 ms (Default)",L"750 ms",L"1 second"};
            }else if(key.ends_with(L".AutoCloseSeconds")){
                values={L"0",L"3",L"5",L"10",L"30"};
                labels={L"Off",L"3 seconds",L"5 seconds (Default)",L"10 seconds",L"30 seconds"};
            }else{
                values={L"24",L"72",L"168",L"336"};
                labels={L"Daily (24 hours)",L"Every 3 days",L"Weekly (Default)",L"Every 2 weeks"};
            }
            const auto match=std::find(values.begin(),values.end(),value);
            const int selected=static_cast<int>(match-values.begin());
            const int customIndex=static_cast<int>(values.size());
            labels.emplace_back(L"Custom");
            const bool custom=selected==customIndex;
            const std::wstring defaultCustom=autoSize?(width?L"190":L"24"):f.initial;
            auto customMode=std::make_shared<bool>(custom);
            wuxc::TextBox box;
            StyleSettingsInput(box);
            box.MaxLength(9);
            box.Text(custom?value:defaultCustom);
            box.IsEnabled(custom);
            box.Opacity(custom?1.0:0.55);
            box.TextChanged([this,field,customMode,autoSize](auto const& sender,auto const&){
                if(!*customMode)return;
                const std::wstring entered=sender.template as<wuxc::TextBox>().Text().c_str();
                Changed(*field,autoSize&&wcstol(entered.c_str(),nullptr,10)==0?L"":entered);
            });
            wux::Automation::AutomationProperties::SetName(box,(std::wstring(f.label)+L" custom value").c_str());
            auto mode=MakeDropdown(std::move(labels),selected,
                [this,field,box,customMode,customIndex,values=std::move(values),defaultCustom,autoSize](int index){
                    *customMode=index==customIndex;
                    box.IsEnabled(*customMode);
                    box.Opacity(*customMode?1.0:0.55);
                    if(*customMode){
                        const std::wstring entered=box.Text().c_str();
                        if(!Valid(*field,entered)||(autoSize&&wcstol(entered.c_str(),nullptr,10)==0))box.Text(defaultCustom);
                        Changed(*field,box.Text().c_str());
                    }else{
                        Changed(*field,values[static_cast<size_t>(index)]);
                    }
                });
            wux::Automation::AutomationProperties::SetName(mode,localization::Text(f.label));
            box.MinWidth(0);
            auto options=InlineOptions(mode,box);
            wuxc::ContentControl container;
            container.IsTabStop(false);
            container.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);
            container.Content(options);
            control=container;
            labelFocus=mode;
        }else if(f.type==2 && (std::wstring_view(f.key).ends_with(L"Opacity")||
                 std::wstring_view(f.key).ends_with(L".CornerRadius")||
                 std::wstring_view(f.key).ends_with(L".FontSize")||
                 std::wstring_view(f.key).ends_with(L".IqamahFontScale"))){
            const bool canFollow=std::wstring_view(f.key)==L"Popup.Appearance.BackgroundOpacity";
            const bool follows=canFollow&&value==L"-1";
            const std::wstring_view key=f.key;
            const bool fontSize=key.ends_with(L".FontSize");
            const bool corner=key.ends_with(L".CornerRadius");
            const bool iqamah=key.ends_with(L".IqamahFontScale");
            const long minimum=fontSize?10:iqamah?50:0;
            const long maximum=fontSize?24:corner?30:100;
            const PCWSTR unit=fontSize||corner?L" px":L"%";
            wuxc::Slider slider;
            auto sliderRow=MakeRangeEditor(f,slider,minimum,maximum,
                follows?100:wcstol(value.c_str(),nullptr,10),1,10,54,
                [unit](int n){return std::to_wstring(n)+unit;},
                [this,field,canFollow](int n){
                    if(!canFollow||draft.at(field->key)!=L"-1")Changed(*field,std::to_wstring(n));
                });

            wuxc::ContentControl container;
            container.IsTabStop(false);
            container.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);
            if(canFollow){
                slider.IsEnabled(!follows);
                sliderRow.Opacity(follows?0.55:1.0);
                auto mode=MakeDropdown({L"Follow pill",L"Custom"},follows?0:1,[this,field,slider,sliderRow](int index){
                    slider.IsEnabled(index!=0);
                    sliderRow.Opacity(index==0?0.55:1.0);
                    Changed(*field,index==0?L"-1":std::to_wstring(static_cast<int>(slider.Value())));
                });
                wux::Automation::AutomationProperties::SetName(mode,localization::Text(L"Popup background opacity mode"));
                wuxc::StackPanel options;
                options.Spacing(4);
                options.Children().Append(mode);
                options.Children().Append(sliderRow);
                container.Content(options);
                labelFocus=mode;
            }else{
                container.Content(sliderRow);
                labelFocus=slider;
            }
            control=container;
        }else if(std::wstring_view(f.key)==L"TaskbarPill.Layout.Margins"||
                 std::wstring_view(f.key)==L"TaskbarPill.Layout.Padding"){
            const bool margins=std::wstring_view(f.key).ends_with(L"Margins");
            const auto insets=ParseInsets(value,margins?-100:0,100);
            const int values[]={insets.left,insets.top,insets.right,insets.bottom};
            constexpr PCWSTR names[]={L"Left",L"Top",L"Right",L"Bottom"};
            auto parts=std::make_shared<std::vector<std::wstring>>();
            for(int n:values)parts->push_back(std::to_wstring(n));
            wuxc::Grid boxes;
            boxes.ColumnSpacing(5);
            for(int i=0;i<4;++i){
                wuxc::ColumnDefinition column;
                column.Width({1,wux::GridUnitType::Star});
                boxes.ColumnDefinitions().Append(column);
                wuxc::StackPanel side;
                side.Spacing(3);
                side.Children().Append(Text(names[i],11));
                wuxc::TextBox box;
                StyleSettingsInput(box);
                box.MinWidth(0);
                box.Padding({4,4,4,4});
                box.MaxLength(4);
                box.Text((*parts)[i]);
                wux::Automation::AutomationProperties::SetName(box,(std::wstring(f.label)+L": "+names[i]).c_str());
                box.TextChanged([this,field,parts,i](auto const& sender,auto const&){
                    (*parts)[i]=sender.template as<wuxc::TextBox>().Text().c_str();
                    Changed(*field,(*parts)[0]+L", "+(*parts)[1]+L", "+(*parts)[2]+L", "+(*parts)[3]);
                });
                side.Children().Append(box);
                wuxc::Grid::SetColumn(side,i);
                boxes.Children().Append(side);
                if(i==0)labelFocus=box;
            }
            wuxc::ContentControl container;
            container.IsTabStop(false);
            container.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);
            container.Content(boxes);
            control=container;
        }else{
            wuxc::TextBox box;
            StyleSettingsInput(box);
            box.MaxLength(1024);
            box.Text(value);
            if(std::wstring_view(f.key).starts_with(L"ThemeColorOverrides.")){
                const auto inherited=InheritedColor(f.key);
                box.PlaceholderText(inherited+L" · "+localization::Text(L"From theme"));
                wuxc::Border swatch;
                swatch.Width(18);
                swatch.Height(18);
                swatch.CornerRadius({4,4,4,4});
                swatch.VerticalAlignment(wux::VerticalAlignment::Center);
                swatch.BorderThickness({1,1,1,1});
                swatch.BorderBrush(Brush(95,128,128,128));
                wuxc::Button reset;
                StyleButton(reset);
                wuxc::FontIcon resetIcon;
                resetIcon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
                resetIcon.Glyph(L"\uE777");
                resetIcon.FontSize(12);
                reset.Content(resetIcon);
                wuxc::ToolTipService::SetToolTip(reset,winrt::box_value(winrt::hstring{localization::Text(L"Reset to theme")}));
                wux::Automation::AutomationProperties::SetName(reset,localization::Text(L"Reset to theme"));
                winrt::weak_ref<wuxc::TextBox> weakBox=box;
                reset.Click([weakBox](auto const&,auto const&){
                    if(auto input=weakBox.get())input.Text(L"");
                });
                auto update=[swatch,reset,inherited](const std::wstring& text){
                    unsigned rgb{};
                    const bool valid=TryParseThemeHex(text.empty()?inherited:text,rgb);
                    swatch.Background(valid?wuxm::SolidColorBrush(Rgb(rgb)):Brush(0,0,0,0));
                    reset.IsEnabled(!text.empty());
                };
                update(value);
                box.TextChanged([this,field,update](auto const& sender,auto const&){
                    std::wstring text=sender.template as<wuxc::TextBox>().Text().c_str();
                    update(text);
                    Changed(*field,std::move(text));
                });
                wuxc::Grid colorRow;
                colorRow.ColumnSpacing(8);
                for(auto unit:{wux::GridUnitType::Auto,wux::GridUnitType::Star,wux::GridUnitType::Auto}){
                    wuxc::ColumnDefinition col;
                    col.Width({1,unit});
                    colorRow.ColumnDefinitions().Append(col);
                }
                colorRow.Children().Append(swatch);
                wuxc::Grid::SetColumn(box,1);
                colorRow.Children().Append(box);
                wuxc::Grid::SetColumn(reset,2);
                colorRow.Children().Append(reset);
                adornment=colorRow;
            }else
            {
                box.TextChanged([this,field](auto const& sender,auto const&){
                    Changed(*field,std::wstring(sender.template as<wuxc::TextBox>().Text().c_str()));
                });
            }
            control=box;
        }
        if(!labelFocus)labelFocus=control;
        winrt::weak_ref<wuxc::Control> weakFocus = labelFocus;
        title.Tapped([weakFocus](auto const&, auto const& args) {
            if (auto input = weakFocus.get(); input && input.IsEnabled()) {
                input.Focus(wux::FocusState::Pointer);
                args.Handled(true);
            }
        });
        wux::Automation::AutomationProperties::SetName(control, EmberveilTranslateLabel(f.label));
        control.HorizontalAlignment((f.type == 1 || f.type == 4) ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Stretch);
        control.VerticalAlignment(wux::VerticalAlignment::Center);
        if (!adornment) adornment = control;
        adornment.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Grid::SetColumn(adornment, 1);
        row.Children().Append(adornment);
        rowLabels.push_back(label);
        controls.emplace_back(field,control);
        return row;
    }

    wuxc::Button GroupHeading(PCWSTR title, const wux::FrameworkElement& body) {
        const std::wstring key = std::to_wstring(selected)+L":"+title;
        const auto displayTitle=EmberveilTranslateLabel(title);
        const bool collapsed = collapsedGroups[key];
        body.Visibility(collapsed ? wux::Visibility::Collapsed : wux::Visibility::Visible);

        wuxc::Grid line;
        wuxc::ColumnDefinition titleCol, glyphCol;
        titleCol.Width({1, wux::GridUnitType::Star});
        glyphCol.Width({1, wux::GridUnitType::Auto});
        line.ColumnDefinitions().Append(titleCol);
        line.ColumnDefinitions().Append(glyphCol);
        auto heading = Text(title, 14, true);
        heading.VerticalAlignment(wux::VerticalAlignment::Center);
        line.Children().Append(heading);
        auto chevron = Text(L"\uE76C", 12);
        chevron.RenderTransformOrigin(winrt::Windows::Foundation::Point{0.5f, 0.5f});
        wuxm::RotateTransform rotation;
        rotation.Angle(collapsed ? 0.0 : 90.0);
        chevron.RenderTransform(rotation);
        chevron.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
        chevron.VerticalAlignment(wux::VerticalAlignment::Center);
        chevron.Opacity(0.8);
        wuxc::Grid::SetColumn(chevron, 1);
        line.Children().Append(chevron);

        wuxc::Button button;
        button.Template(wux::Markup::XamlReader::Load(LR"(
<ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
                 TargetType="Button">
    <Grid Background="Transparent">
        <ContentPresenter Content="{TemplateBinding Content}"
                          Padding="{TemplateBinding Padding}"
                          HorizontalContentAlignment="{TemplateBinding HorizontalContentAlignment}"
                          VerticalContentAlignment="Center"
                          IsHitTestVisible="False"/>
    </Grid>
</ControlTemplate>)").as<wuxc::ControlTemplate>());
        button.UseSystemFocusVisuals(true);
        button.Background(Brush(0,0,0,0));
        button.BorderThickness({0,0,0,0});
        button.Padding({2,0,8,0});
        button.Margin({0,20,0,5});
        button.MinHeight(24);
        button.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        button.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);
        button.Content(line);
        wux::Automation::AutomationProperties::SetName(button,
            displayTitle + (collapsed ? L", collapsed" : L", expanded"));
        button.Click([this, key, displayTitle](auto const& sender, auto const&) {
            // The heading and its group body are adjacent children of page.
            // Resolve the live sibling on click instead of depending on weak
            // references to the projected XAML FrameworkElement interfaces.
            wuxc::Button clicked = sender.template as<wuxc::Button>();
            auto children = page.Children();
            uint32_t index = 0;
            if (!children.IndexOf(clicked, index) || index + 1 >= children.Size()) return;
            auto content = children.GetAt(index + 1).as<wux::FrameworkElement>();
            auto glyph = clicked.Content().as<wuxc::Grid>().Children().GetAt(1).as<wuxc::TextBlock>();
            const bool collapse = !collapsedGroups[key];
            collapsedGroups[key] = collapse;
            auto rotation = glyph.RenderTransform().as<wuxm::RotateTransform>();
            AnimateGroup(key, content, rotation, collapse, clicked.ActualWidth());
            wux::Automation::AutomationProperties::SetName(
                clicked, displayTitle + (collapse ? L", collapsed" : L", expanded"));
        });
        return button;
    }
    wuxc::StackPanel AddCard(const Page& content,PCWSTR heading=nullptr)
    {
        auto card=MakeCard();
        wuxc::StackPanel body;
        body.Children().Append(card);
        page.Children().Append(GroupHeading(heading?heading:content.label, body));
        wuxc::StackPanel rows;
        if (wcscmp(content.label, L"Random pool") == 0) {
            auto help = Text(L"Random uses the enabled effects. Turn them all off to apply without animation.", 12);
            help.Opacity(0.75);
            help.Margin({0,6,0,8});
            rows.Children().Append(help);
            wuxc::Grid pool;
            pool.ColumnSpacing(10);
            pool.RowSpacing(5);
            pool.Margin({0,0,0,5});
            for (const auto& f : content.fields) {
                auto cell = MakeRow(f);
                wuxc::Border tile;
                tile.CornerRadius({5,5,5,5});
                tile.Background(s_light ? Brush(10,0,0,0) : Brush(10,255,255,255));
                tile.Child(cell);
                pool.Children().Append(tile);
            }

            // Reflow the existing controls when the available card width changes.
            // Their bindings, keyboard focus, and unsaved values stay intact.
            const auto columns = std::make_shared<int>(0);
            const auto reflow = [columns](const wuxc::Grid& grid, double width) {
                constexpr double minimumCellWidth = 185.0;
                constexpr double spacing = 10.0;
                const int count = std::clamp(
                    static_cast<int>((width + spacing) / (minimumCellWidth + spacing)), 1, 5);
                if (*columns == count) return;
                *columns = count;
                grid.ColumnDefinitions().Clear();
                grid.RowDefinitions().Clear();
                for (int i = 0; i < count; ++i) {
                    wuxc::ColumnDefinition column;
                    column.Width({1, wux::GridUnitType::Star});
                    grid.ColumnDefinitions().Append(column);
                }
                const auto children = grid.Children();
                const auto size = children.Size();
                for (uint32_t i = 0; i < (size + count - 1) / count; ++i) {
                    wuxc::RowDefinition row;
                    row.Height({1, wux::GridUnitType::Auto});
                    grid.RowDefinitions().Append(row);
                }
                for (uint32_t i = 0; i < size; ++i) {
                    const auto item = children.GetAt(i).as<wux::FrameworkElement>();
                    wuxc::Grid::SetColumn(item, static_cast<int>(i % count));
                    wuxc::Grid::SetRow(item, static_cast<int>(i / count));
                }
            };
            pool.SizeChanged([weak = winrt::make_weak(pool), reflow](
                auto const&, const wux::SizeChangedEventArgs& args) {
                if (auto grid = weak.get()) reflow(grid, args.NewSize().Width);
            });
            reflow(pool, page.ActualWidth() - 36.0);
            rows.Children().Append(pool);
            card.Child(rows);
            page.Children().Append(body);
            return rows;
        }
        bool first=true;
        for(const auto& f:content.fields){
            if(!first){
                wuxc::Border rule;
                rule.Height(1);
                rule.Background(s_light?Brush(20,0,0,0):Brush(24,255,255,255));
                rows.Children().Append(rule);
            }
            first=false;
            rows.Children().Append(MakeRow(f));
        }
        card.Child(rows);
        page.Children().Append(body);
        return rows;
    }

    wuxc::StackPanel AddActionGroup(PCWSTR title) {
        auto card=MakeCard();
        page.Children().Append(GroupHeading(title,card));
        wuxc::StackPanel rows;
        card.Child(rows);
        page.Children().Append(card);
        return rows;
    }

    void AddActionRow(const wuxc::StackPanel& rows, PCWSTR description,
                      const wuxc::Button& button, bool compact=false)
    {
        if(rows.Children().Size()){
            wuxc::Border rule;
            rule.Height(1);
            rule.Background(s_light?Brush(20,0,0,0):Brush(24,255,255,255));
            rows.Children().Append(rule);
        }
        wuxc::Grid row;
        row.MinHeight(47);
        row.Padding({0,5,0,5});
        wuxc::ColumnDefinition labelCol,actionCol;
        labelCol.Width({3,wux::GridUnitType::Star});
        actionCol.Width({2,wux::GridUnitType::Star});
        row.ColumnDefinitions().Append(labelCol);
        row.ColumnDefinitions().Append(actionCol);
        auto detail=Text(description,13);
        detail.Margin({0,0,12,0});
        detail.VerticalAlignment(wux::VerticalAlignment::Center);
        row.Children().Append(detail);

        StyleButton(button);
        button.MinHeight(34);
        button.Padding({8,4,8,4});
        button.HorizontalAlignment(wux::HorizontalAlignment::Right);
        button.MinWidth(0);
        const double desiredWidth=compact?82.0:190.0;
        button.Width(desiredWidth);
        const auto weakButton=winrt::make_weak(button);
        row.SizeChanged([weakButton,desiredWidth](auto const&,const wux::SizeChangedEventArgs& args){
            if(auto b=weakButton.get())b.Width(std::max(0.0,std::min(desiredWidth,args.NewSize().Width*0.4)));
        });
        button.HorizontalContentAlignment(wux::HorizontalAlignment::Center);
        button.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Grid::SetColumn(button,1);
        row.Children().Append(button);
        rows.Children().Append(row);
    }
    void ShowPage(int index,bool animate=false)
    {
        if(index<0||static_cast<size_t>(index)>=std::size(groups))return;
        controls.clear();
        rowLabels.clear();
        StopGroupMotion();
        StopPageEntrance();
        page.Children().Clear();
        page.Children().Append(Text(groups[index],28,true));
        switch(index){
        case 0:
            AddCard(pages[0],L"Mosque, theme and displays");
            AddCard(pages[1],L"Clock format");
            break;
        case 1:
            AddCard(pages[2],L"Layout");
            AddCard(pages[3],L"Content");
            AddCard(pages[4],L"Typography");
            AddCard(pages[5],L"Appearance");
            break;
        case 2:
            AddCard(pages[6],L"Behavior");
            AddCard(pages[7],L"Layout & typography");
            AddCard(pages[8],L"Content");
            AddCard(pages[9],L"Appearance");
            break;
        case 3:
            AddCard(pages[10],L"Taskbar pill colors");
            AddCard(pages[11],L"Popup colors");
            AddCard(pages[12],L"Popup highlight & footer");
            break;
        case 4: {
            auto dataRows=AddCard(pages[13],L"Data & timing");
            wuxc::Button refresh, copy;
            refresh.Content(winrt::box_value(winrt::hstring{localization::Text(L"Refresh prayer times")}));
            refresh.Click([this](auto const&, auto const&) {
                status.Text(localization::Text(RequestPrayerTimesRefresh()
                    ? L"Prayer times refresh requested." : L"Could not request a refresh."));
            });
            copy.Content(winrt::box_value(winrt::hstring{localization::Text(L"Copy settings")}));
            copy.Click([this](auto const&, auto const&) {
                try {
                    status.Text(localization::Text(CopyDraft()
                        ? L"Settings copied. Paste the JSON into the mod’s Advanced page in Windhawk."
                        : L"Could not copy settings. Check the draft values."));
                } catch (...) {
                    status.Text(localization::Text(L"Could not copy settings."));
                }
            });
            AddActionRow(dataRows, L"Fetch the latest schedule now using your active mosque.", refresh);
            auto actionGroup = [&](PCWSTR name) {
                return AddActionGroup(name);
            };
            auto windhawkActions = actionGroup(L"Windhawk settings");
            AddActionRow(windhawkActions, L"Copy the settings as JSON, then paste them into the mod’s Advanced page in Windhawk.", copy);
            auto languageActions=actionGroup(L"Languages");
            wuxc::Button translation;
            translation.Content(winrt::box_value(winrt::hstring{localization::Text(L"Submit a translation")}));
            translation.Click([this](auto const&,auto const&){
                status.Text(localization::Text(OpenTranslationDraft() ?
                    L"Issue draft opened in your browser." : L"Could not open GitHub."));
            });
            AddActionRow(languageActions,L"Open a GitHub draft and attach your language pack.",translation);
            auto helpActions=actionGroup(L"Help & diagnostics");
            auto addHelpAction=[&](int i){
                constexpr PCWSTR labels[]={L"Report a bug",L"Request a feature",L"Copy diagnostics"};
                wuxc::Button button;
                constexpr PCWSTR descriptions[]={
                    L"Open a GitHub bug report draft.",
                    L"Open a GitHub feature request draft.",
                    L"Copy the mod version, Windows build, and taskbar placement."
                };
                button.Content(winrt::box_value(winrt::hstring{localization::Text(labels[i])}));
                button.Click([this,i](auto const&,auto const&){
                    try{
                        if(i==2)status.Text(localization::Text(CopyDiagnostics()?L"Diagnostics copied.":L"Could not copy diagnostics."));
                        else status.Text(localization::Text(OpenIssue(i==0)?L"Issue draft opened in your browser.":L"Could not open GitHub."));
                    }catch(...){status.Text(localization::Text(L"Could not complete the action."));}
                });
                AddActionRow(helpActions,descriptions[i],button);
            };
            addHelpAction(2);
            wuxc::Button test;
            test.Content(winrt::box_value(winrt::hstring{localization::Text(L"Send test notification")}));
            test.Click([this](auto const&,auto const&){
                const bool sent=SendPrayerToast(localization::Text(L"Prayer notification test"),
                    localization::Text(L"This is a test from Mawaqit Prayer Clock."));
                status.Text(localization::Text(sent ? L"Test notification sent." :
                    L"Could not send the test notification. Check Windows notification settings."));
            });
            AddActionRow(helpActions,L"Try a Windows notification without waiting for prayer time.",test);
            addHelpAction(0);
            addHelpAction(1);
            break;
        }}
        UpdateEnabled();
        UpdateDraftActions();
        scroll.ChangeView(nullptr,winrt::box_value(0.0).as<winrt::Windows::Foundation::IReference<double>>(),nullptr,true);
        if(animate)AnimatePageEntrance();
    }
    void RefreshSettingsLanguage()
    {
        localization::Load(initial.at(L"General.DisplayLanguage"));
        if(auto window=settingsWindow.load())
            SetWindowTextW(window,localization::Text(L"Mawaqit Prayer Clock Settings").c_str());
        for(uint32_t i=0;i<nav.Children().Size();++i)
        {
            auto line=nav.Children().GetAt(i).as<wuxc::Button>().Content().as<wuxc::StackPanel>();
            line.Children().GetAt(1).as<wuxc::TextBlock>().Text(localization::Text(groups[i]));
        }
        saveButton.Content(winrt::box_value(winrt::hstring{localization::Text(L"Save to Windhawk")}));
        discardButton.Content(winrt::box_value(winrt::hstring{localization::Text(L"Discard changes")}));
        ShowPage(selected);
    }

    void SaveDraft()
    {
        try {
            for(const auto& [key,value]:draft){
                const auto f=Find(key);
                if(initial.at(key)!=value&&!Valid(*f,value)){
                    status.Text(localization::Format(L"settings.invalid-value",L"Check the value for {setting}.",
                        {{L"{setting}",localization::Text(f->label)}}));
                    return;
                }
            }
            if(draft.at(L"TaskbarPill.Monitors.ShowPrimaryMonitor")==L"0"&&
               draft.at(L"TaskbarPill.Monitors.ShowSecondaryMonitors")==L"0"){
                status.Text(localization::Text(L"Keep at least one display enabled so you can reopen Settings."));
                return;
            }
            if (saveThread || (draft == initial && !HasSavedOverrides())) return;
            const auto window = settingsWindow.load();
            pendingSave = {window, draft, BuildWindhawkSettings(draft), {}, false};
            if (GetForegroundWindow() != window) SetForegroundWindow(window);
            saveThread = CreateThread(nullptr, 0, SaveSettingsWorker, nullptr, 0, nullptr);
            if (!saveThread) {
                pendingSave = {};
                status.Text(localization::Text(L"Could not save to Windhawk."));
                return;
            }
            UpdateDraftActions();
            status.Text(localization::Text(L"Saving to Windhawk. Check for a Windows approval prompt."));
        } catch (...) {
            status.Text(localization::Text(L"Could not save to Windhawk."));
        }
    }

    void CompleteSave()
    {
        if (!saveThread) return;
        JoinSettingsSave();
        auto completed = std::move(pendingSave);
        pendingSave = {};
        if (completed.saved) {
            const auto current = std::move(draft);
            ReadDraft();
            for (auto& [key, value] : draft) {
                if (current.at(key) != completed.snapshot.at(key)) value = current.at(key);
            }
            PublishDraft();
            RefreshSettingsLanguage();
        }
        UpdateDraftActions();
        if (!completed.error.empty()) {
            status.Text(completed.error);
        } else {
            status.Text(localization::Text(draft == initial ? L"Saved to Windhawk."
                : L"Saved to Windhawk. Newer changes are still unsaved."));
        }
    }

    wuxc::Grid BuildUi()
    {
        wuxc::Grid root;
        root.RequestedTheme(s_light?wux::ElementTheme::Light:wux::ElementTheme::Dark);
        root.Background(s_light?Brush(255,249,249,249):Brush(255,32,32,32));
        wuxc::ColumnDefinition sidebarCol, pageCol;
        sidebarCol.Width({240,wux::GridUnitType::Pixel});
        pageCol.Width({1,wux::GridUnitType::Star});
        root.ColumnDefinitions().Append(sidebarCol);
        root.ColumnDefinitions().Append(pageCol);

        wuxc::Grid sidebar;
        sidebar.Padding({4,12,4,0});
        wuxc::RowDefinition bodyRow,footerRow;
        bodyRow.Height({1,wux::GridUnitType::Star});
        footerRow.Height({1,wux::GridUnitType::Auto});
        root.RowDefinitions().Append(bodyRow);
        root.RowDefinitions().Append(footerRow);
        constexpr PCWSTR glyphs[]={L"\uE80F",L"\uE90E",L"\uE9A4",L"\uE790",L"\uE713"};
        const auto sidebarTemplate = SidebarButtonTemplate();
        for(size_t i=0;i<std::size(groups);++i){
            wuxc::Button item;
            wuxc::StackPanel line;
            line.Orientation(wuxc::Orientation::Horizontal);
            line.Spacing(14);
            wuxc::FontIcon icon;
            icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
            icon.FontSize(16);
            icon.Width(16);
            icon.Glyph(glyphs[i]);
            line.Children().Append(icon);
            line.Children().Append(Text(groups[i]));
            item.Content(line);
            item.Template(sidebarTemplate);
            item.UseSystemFocusVisuals(true);
            item.Height(36);
            item.Margin({4,2,4,2});
            item.Padding({14,0,12,0});
            item.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            item.HorizontalContentAlignment(wux::HorizontalAlignment::Left);
            item.CornerRadius({5,5,5,5});
            item.BorderThickness({0,0,0,0});
            item.Click([this,i](auto const&,auto const&){
                SelectPage(static_cast<int>(i));
            });
            nav.Children().Append(item);
        }
        wuxc::Border pill;
        pill.Width(3);
        pill.Height(16);
        pill.CornerRadius({1.5,1.5,1.5,1.5});
        pill.Background(AccentBrush());
        pill.RenderTransform(marker);
        wuxc::Canvas overlay;
        overlay.IsHitTestVisible(false);
        wuxc::Canvas::SetLeft(pill,4);
        overlay.Children().Append(pill);
        wuxc::Grid navHost;
        navHost.Children().Append(nav);
        navHost.Children().Append(overlay);
        wuxc::ScrollViewer navScroll;
        navScroll.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Auto);
        navScroll.HorizontalScrollMode(wuxc::ScrollMode::Disabled);
        navScroll.Content(navHost);
        sidebar.Children().Append(navScroll);

        wuxc::Grid footer;
        footer.Padding({16,10,16,10});
        footer.Background(s_light?Brush(255,239,239,239):Brush(255,40,40,40));
        wuxc::ColumnDefinition statusCol,actionsCol;
        statusCol.Width({1,wux::GridUnitType::Star});
        actionsCol.Width({1,wux::GridUnitType::Auto});
        footer.ColumnDefinitions().Append(statusCol);
        footer.ColumnDefinitions().Append(actionsCol);
        wuxc::StackPanel feedback;
        feedback.VerticalAlignment(wux::VerticalAlignment::Center);
        draftStatus.FontSize(13);
        status.TextWrapping(wux::TextWrapping::Wrap);
        status.FontSize(12);
        feedback.Children().Append(draftStatus);
        feedback.Children().Append(status);
        footer.Children().Append(feedback);

        wuxc::StackPanel actions;
        actions.Orientation(wuxc::Orientation::Horizontal);
        actions.VerticalAlignment(wux::VerticalAlignment::Center);
        actions.Spacing(8);
        actions.Margin({12,0,0,0});
        StyleSettingsFooterButton(discardButton,false);
        discardButton.Content(winrt::box_value(winrt::hstring{EmberveilTranslateLabel(L"Discard changes")}));
        discardButton.Click([this](auto const&,auto const&){
            try {
                DiscardDraft();
            }catch(...){
                status.Text(EmberveilTranslateLabel(L"Could not discard draft."));
            }
        });
        StyleSettingsFooterButton(saveButton,true);
        saveButton.Content(winrt::box_value(winrt::hstring{EmberveilTranslateLabel(L"Save to Windhawk")}));
        saveButton.Click([this](auto const&,auto const&){
            SaveDraft();
        });
        actions.Children().Append(discardButton);
        actions.Children().Append(saveButton);
        wuxc::Grid::SetColumn(actions,1);
        footer.Children().Append(actions);
        wuxc::Grid::SetRow(footer,1);
        wuxc::Grid::SetColumnSpan(footer,2);
        root.Children().Append(footer);
        root.Children().Append(sidebar);

        page.Padding({36,20,28,28});
        page.RenderTransform(pageTransform);
        // The scroll surface is not an editor. Keep the actual controls in
        // the Tab order without letting the surface act as a focus target.
        scroll.IsTabStop(false);
        scroll.HorizontalScrollMode(wuxc::ScrollMode::Disabled);
        scroll.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Visible);
        scroll.Content(page);
        wuxc::Grid::SetColumn(scroll,1);
        root.Children().Append(scroll);
        SelectPage(0);
        return root;
    }
};
// EMBERVEIL_SETTINGS_UI_END settings_view

static thread_local HWND settingsIsland{};
static thread_local wuxc::Grid* settingsRoot{};
static thread_local SettingsView* settingsView{};

// EMBERVEIL_SETTINGS_UI_BEGIN resize 
static void ResizeSettingsIsland(HWND host)
{
    if(!settingsIsland||IsIconic(host))return;
    RECT rect{};
    if(!GetClientRect(host,&rect)||rect.right<=0||rect.bottom<=0)return;
    SetWindowPos(settingsIsland,nullptr,0,0,rect.right,rect.bottom,SWP_NOZORDER|SWP_NOACTIVATE);
    if(settingsRoot){
        const double dpi=std::max(96u,GetDpiForWindow(settingsIsland));
        settingsRoot->Width(rect.right*96.0/dpi);
        settingsRoot->Height(rect.bottom*96.0/dpi);
    }
}
// EMBERVEIL_SETTINGS_UI_END resize

static void RefreshSettingsBadge(HWND host);

static LRESULT CALLBACK SettingsProc(HWND h,UINT m,WPARAM w,LPARAM l)
{
    switch(m){
    case WM_SIZE:
        try {
            ResizeSettingsIsland(h);
        }catch(...){
            LogException(L"Resizing settings island");
        }
        return 0;
    case WM_GETMINMAXINFO:{
        const auto dpi=GetDpiForWindow(h);
        auto info=reinterpret_cast<MINMAXINFO*>(l);
        info->ptMinTrackSize={MulDiv(640,dpi,96),MulDiv(440,dpi,96)};
        MONITORINFO mi{sizeof(mi)};
        if(GetMonitorInfoW(MonitorFromWindow(h,MONITOR_DEFAULTTONEAREST),&mi)){
            info->ptMaxPosition={mi.rcWork.left-mi.rcMonitor.left,mi.rcWork.top-mi.rcMonitor.top};
            info->ptMaxSize={mi.rcWork.right-mi.rcWork.left,mi.rcWork.bottom-mi.rcWork.top};
        }
        return 0;
    }
    case WM_DPICHANGED:{
        const auto& r=*reinterpret_cast<const RECT*>(l);
        SetWindowPos(h,nullptr,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_NOZORDER|SWP_NOACTIVATE);
        return 0;
    }
    case windhawkSettingsUpdated:
        try { if(settingsView)settingsView->SyncWindhawkSettings(); }
        catch (...) { LogException(L"Applying Windhawk settings"); }
        return 0;
    case saveDraftCompleted:
        try { if (settingsView) settingsView->CompleteSave(); }
        catch (...) { LogException(L"Completing Windhawk save"); }
        return 0;
    case refreshSettingsBadge:
        RefreshSettingsBadge(h);
        return 0;
    case focusSettings:
        RefreshSettingsBadge(h);
        SetLiveVisible(true);
        ShowWindow(h,IsIconic(h)?SW_RESTORE:SW_SHOW);
        SetForegroundWindow(h);
        return 0;
    case WM_CLOSE:
        if (saveThread) return 0;
        SetLiveVisible(false);
        ShowWindow(h, SW_HIDE);
        try { if (settingsView) settingsView->DiscardDraft(); }
        catch (...) { LogException(L"Discarding closed settings draft"); }
        return 0;
    }
    return DefWindowProcW(h,m,w,l);
}

// Rasterize the Fluent clock glyph for the native window frame and taskbar.
static void SetSettingsWindowIdentity(HWND host)
{
    // Explorer hosts the island, but this window should have its own taskbar group.
    constexpr PROPERTYKEY appIdKey{
        {0x9F4C2855,0x9F79,0x4B39,{0xA8,0xD0,0xE1,0xD4,0x2D,0xE1,0xD5,0xF3}},5};
    winrt::com_ptr<IPropertyStore> store;
    if(SUCCEEDED(SHGetPropertyStoreForWindow(host,__uuidof(IPropertyStore),store.put_void()))){
        wchar_t id[]=L"Windhawk.Mawaqit.PrayerClock.Settings";
        PROPVARIANT value{};
        value.vt=VT_LPWSTR;
        value.pwszVal=id;
        const HRESULT result=store->SetValue(appIdKey,value);
        if(FAILED(result))Wh_Log(L"Could not set Settings taskbar identity: 0x%08X",static_cast<unsigned>(result));
    }
}

static void RefreshSettingsBadge(HWND host)
{
    const auto badge=PrayerBadgeForStyle(ReadSetting(L"TaskbarPill.Content.NextPrayerIconStyle"));
    const auto dpi=GetDpiForWindow(host);
    for (const auto kind : {ICON_SMALL, ICON_BIG})
    {
        const int metric=kind==ICON_SMALL ? SM_CXSMICON : SM_CXICON;
        const int size=GetSystemMetricsForDpi(metric,dpi);
        auto icon=CreateIconFromResourceEx(reinterpret_cast<PBYTE>(const_cast<char *>(badge.png)),
                                         badge.size,TRUE,0x00030000,size,size,LR_DEFAULTCOLOR);
        if (icon)
            if (auto old=reinterpret_cast<HICON>(SendMessageW(host,WM_SETICON,kind,reinterpret_cast<LPARAM>(icon))))
                DestroyIcon(old);
    }
}

static DWORD WINAPI SettingsThread(void*)
{
    HWND host{};
    bool initialized=false, registered=false;
    const auto instance=GetModuleHandleW(nullptr);
    constexpr PCWSTR name=L"Windhawk.Mawaqit.XamlSettings";
// EMBERVEIL_SETTINGS_UI_BEGIN host_thread_setup 
    MSG msg{};
    PeekMessageW(&msg,nullptr,0,0,PM_NOREMOVE);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
// EMBERVEIL_SETTINGS_UI_END host_thread_setup

    try {
        if(g_stopping.load())return 0;
        winrt::init_apartment(winrt::apartment_type::single_threaded);
        initialized=true;
        auto manager=wuxh::WindowsXamlManager::InitializeForCurrentThread();
        try {
            WNDCLASSW wc{};
            wc.lpfnWndProc=SettingsProc;
            wc.hInstance=instance;
            wc.lpszClassName=name;
            wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
            wc.hbrBackground=GetSysColorBrush(COLOR_WINDOW);
            registered=RegisterClassW(&wc)!=0;
            if(!registered)winrt::throw_last_error();
            POINT pt{};
            GetCursorPos(&pt);
            MONITORINFO mi{sizeof(mi)};
            GetMonitorInfoW(MonitorFromPoint(pt,MONITOR_DEFAULTTONEAREST),&mi);
            host=CreateWindowExW(WS_EX_APPWINDOW,name,localization::Text(L"Mawaqit Prayer Clock Settings").c_str(),
                   WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,pt.x,pt.y,900,650,nullptr,nullptr,instance,nullptr);
            if(!host)winrt::throw_last_error();
            SetSettingsWindowIdentity(host);
            const auto dpi=GetDpiForWindow(host);
            RefreshSettingsBadge(host);
            const int w=std::min<int>(MulDiv(980,dpi,96),mi.rcWork.right-mi.rcWork.left);
            const int h=std::min<int>(MulDiv(700,dpi,96),mi.rcWork.bottom-mi.rcWork.top);
            SetWindowPos(host,nullptr,mi.rcWork.left+(mi.rcWork.right-mi.rcWork.left-w)/2,
                         mi.rcWork.top+(mi.rcWork.bottom-mi.rcWork.top-h)/2,w,h,SWP_NOZORDER|SWP_NOACTIVATE);

// EMBERVEIL_SETTINGS_UI_BEGIN host_theme 
            DWORD light=1,bytes=sizeof(light);
            RegGetValueW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                         L"AppsUseLightTheme",RRF_RT_REG_DWORD,nullptr,&light,&bytes);
            s_light=light!=0;
            if(auto dwm=GetModuleHandleW(L"dwmapi.dll")){
                using SetAttr=HRESULT(WINAPI*)(HWND,DWORD,LPCVOID,DWORD);
                if(auto set=reinterpret_cast<SetAttr>(GetProcAddress(dwm,"DwmSetWindowAttribute"))){
                    const BOOL dark=!s_light;
                    set(host,20,&dark,sizeof(dark));
                    const COLORREF caption=s_light?RGB(249,249,249):RGB(32,32,32);
                    set(host,35,&caption,sizeof(caption));
                }
            }
// EMBERVEIL_SETTINGS_UI_END host_theme

            ReadDraft();
            SettingsView view;
            wuxc::Grid root{nullptr};
            wuxh::DesktopWindowXamlSource source;
            try {
// EMBERVEIL_SETTINGS_UI_BEGIN host_attach 
                auto native=source.as<IDesktopWindowXamlSourceNative>();
                winrt::check_hresult(native->AttachToWindow(host));
                HWND island{};
                winrt::check_hresult(native->get_WindowHandle(&island));
                settingsIsland=island;
                RECT rc{};
                GetClientRect(host,&rc);
                SetWindowPos(island,nullptr,0,0,rc.right,rc.bottom,SWP_SHOWWINDOW|SWP_NOZORDER|SWP_NOACTIVATE);
// EMBERVEIL_SETTINGS_UI_END host_attach

                root=view.BuildUi();
                source.Content(root);
                settingsRoot=&root;
                settingsView=&view;
                ResizeSettingsIsland(host);
                settingsWindow.store(host);
                if(!g_stopping.load()){
                    SetLiveVisible(true);
                    ShowWindow(host,SW_SHOW);
                    SetForegroundWindow(host);
// EMBERVEIL_SETTINGS_UI_BEGIN host_message_loop 
                    auto native2=source.try_as<IDesktopWindowXamlSourceNative2>();
                    while(GetMessageW(&msg,nullptr,0,0)>0){
                        BOOL handled=FALSE;
                        if(native2)native2->PreTranslateMessage(&msg,&handled);
                        if(!handled){
                            TranslateMessage(&msg);
                            DispatchMessageW(&msg);
                        }
                    }
// EMBERVEIL_SETTINGS_UI_END host_message_loop

                }
            }catch(...){LogException(L"Hosting XAML settings");}
            view.StopMotion();
            JoinSettingsSave();
            SetLiveVisible(false);
            PublishLive({});
            settingsRoot=nullptr;
            settingsView=nullptr;
            settingsIsland=nullptr;
            settingsWindow.store(nullptr);
            try {
                source.Close();
            }catch(...){
                LogException(L"Closing settings island");
            }
        }catch(...){LogException(L"Creating XAML settings");}
        if(host)
        {
            for (const auto kind : {ICON_SMALL, ICON_BIG})
                if (auto icon=reinterpret_cast<HICON>(SendMessageW(host,WM_SETICON,kind,0))) DestroyIcon(icon);
            DestroyWindow(host);
        }
        if(registered)UnregisterClassW(name,instance);
        manager.Close();
    }catch(...){LogException(L"Running XAML settings");}
    if(initialized)winrt::uninit_apartment();
    return 0;
}

static void Open()
{
    ThreadGuard lock;
    if(g_stopping.load())return;
    if(const auto host=settingsWindow.load()){
        PostMessageW(host,focusSettings,0,0);
        return;
    }
    if(settingsThread){
        if(WaitForSingleObject(settingsThread,0)!=WAIT_OBJECT_0)return;
        CloseHandle(settingsThread);
        settingsThread=nullptr;
    }
    settingsThread=CreateThread(nullptr,0,SettingsThread,nullptr,0,&settingsThreadId);
}

static void Close()
{
    ThreadGuard lock;
    if(!settingsThread)return;
    if(auto host=settingsWindow.load())PostMessageW(host,WM_CANCELMODE,0,0);
    PostThreadMessageW(settingsThreadId,WM_QUIT,0,0);
    WaitForSingleObject(settingsThread,INFINITE);
    CloseHandle(settingsThread);
    settingsThread=nullptr;
}
} // namespace native_settings

static void OpenNativeSettings()
{
    if (g_stopping.load()) return;
    try {
        OnTaskbarThread([](void*) {
            if (g_stopping.load()) return;
            try {
                CancelHoverOpen();
                DestroyPrayerPopup();
                native_settings::Open();
            } catch (...) { LogException(L"Opening settings panel"); }
        });
    } catch (...) { LogException(L"Dispatching settings panel"); }
}

static std::wstring CommittedPrayerIconStyle()
{
    constexpr auto key = L"TaskbarPill.Content.NextPrayerIconStyle";
    std::wstring style;
    if (!native_settings::Read(key, style, false))
    {
        const auto raw = Wh_GetStringSetting(key);
        if (raw) {
            style = raw;
            Wh_FreeStringSetting(raw);
        }
    }
    for (auto known : {L"clock",L"mosque",L"grand-mosque",L"dua",L"crescent-star",L"celestial"})
        if (style == known) return style;
    return L"prayer-period";
}

static std::wstring ReadSetting(PCWSTR key)
{
    std::wstring local;
    if (native_settings::Read(key, local)) return local;
    return native_settings::ReadWindhawkValue(key);
}

static std::wstring ReadNextPrayerDisplay()
{
    auto value = ReadSetting(L"TaskbarPill.Content.ShowNextPrayer");
    if (value == L"none" || value == L"name" || value == L"icon" || value == L"both")
        return value;
    return L"name";
}

static int ReadFontWeight(PCWSTR key)
{
    auto value = ReadSetting(key);
    if (value == L"medium")
        return FW_MEDIUM;
    if (value == L"semibold")
        return FW_SEMIBOLD;
    if (value == L"bold")
        return FW_BOLD;
    return FW_NORMAL;
}

static int ReadIntSetting(PCWSTR key, int missingDefault = 0)
{
    std::wstring value;
    if (!native_settings::Read(key, value)) {
        const auto* field = native_settings::Find(key);
        if (!field) return missingDefault;
        value = native_settings::Base(*field);
    }
    return static_cast<int>(wcstol(value.c_str(), nullptr, 10));
}

static void LoadModSettings()
{
    localization::Load(ReadSetting(L"General.DisplayLanguage"));
    g_use12HourTime = ReadSetting(L"General.TimeFormat") == L"12h";
    g_showAmPm = ReadIntSetting(L"General.ShowAmPm", 1) != 0;
    std::wstring position = ReadSetting(L"General.Position");
    if (position != L"after-tray" && position != L"before-icons" && position != L"before-start" &&
        position != L"after-icons" && position != L"center")
        position = L"before-tray";
    g_position = position;
    g_showPrimaryMonitor = ReadIntSetting(L"TaskbarPill.Monitors.ShowPrimaryMonitor") != 0;
    g_showSecondaryMonitors = ReadIntSetting(L"TaskbarPill.Monitors.ShowSecondaryMonitors") != 0;
    Wh_Log(L"[Mawaqit][Monitor] effective monitors primary=%d secondary=%d", g_showPrimaryMonitor ? 1 : 0,
           g_showSecondaryMonitors ? 1 : 0);
    Wh_Log(L"[Mawaqit][Monitor] Visibility: primary=%d secondary=%d unified-position=%s", g_showPrimaryMonitor ? 1 : 0,
           g_showSecondaryMonitors ? 1 : 0, g_position.c_str());
    auto theme = ReadSetting(L"General.Theme");
    if (theme != L"monochrome" && theme != L"traditional" && theme != L"catppuccin" && theme != L"emberveil" && theme != L"emberveil-midnight" &&
        theme != L"emberveil-daybreak" && theme != L"emerald-mosque" && theme != L"dracula" && theme != L"nord" &&
        theme != L"gruvbox" && theme != L"tokyo-night" && theme != L"solarized-dark" && theme != L"solarized-light" &&
        theme != L"catppuccin-latte" && theme != L"dracula-light" && theme != L"nord-light" &&
        theme != L"gruvbox-light" && theme != L"tokyo-night-day" && theme != L"rose-pine" && theme != L"everforest" &&
        theme != L"synthwave-84" && theme != L"flexoki" && theme != L"kanagawa" && theme != L"ayu" &&
        theme != L"one-dark" && theme != L"custom")
        theme = L"system";
    g_theme = theme;
    g_dynamicLightDarkMode = ReadIntSetting(L"General.AutomaticTheme") != 0;
    Wh_Log(L"[Mawaqit][Appearance] selected=%s effective=%s dynamic=%d", g_theme.c_str(), EffectiveTheme().c_str(),
           g_dynamicLightDarkMode ? 1 : 0);
    auto backgroundStyle = ReadSetting(L"TaskbarPill.Appearance.BackgroundStyle");
    if (backgroundStyle != L"transparent" && backgroundStyle != L"blur" && backgroundStyle != L"acrylic")
        backgroundStyle = L"solid";
    g_backgroundStyle = backgroundStyle;
    g_pillFontWeight = ReadFontWeight(L"TaskbarPill.Typography.FontWeight");
    g_popupFontWeight = ReadFontWeight(L"Popup.Typography.FontWeight");
    g_popupFontSize = std::clamp(ReadIntSetting(L"Popup.Typography.FontSize", 15), 10, 24);
    g_pillTextShadow = ReadIntSetting(L"TaskbarPill.Typography.TextShadow") != 0;
    g_showPillBorder = ReadIntSetting(L"TaskbarPill.Appearance.ShowBorder") != 0;
    g_pillBorderOpacity = std::clamp(ReadIntSetting(L"TaskbarPill.Appearance.BorderOpacity", 20), 0, 100);
    g_backgroundOpacity = std::clamp(ReadIntSetting(L"TaskbarPill.Appearance.BackgroundOpacity"), 0, 100);
    auto popupStyle = ReadSetting(L"Popup.Appearance.BackgroundStyle");
    if (popupStyle != L"solid" && popupStyle != L"transparent" && popupStyle != L"blur" && popupStyle != L"acrylic")
        popupStyle = L"follow-pill";
    g_popupBackgroundStyle = popupStyle;
    g_popupBackgroundOpacity = std::clamp(ReadIntSetting(L"Popup.Appearance.BackgroundOpacity"), -1, 100);
    g_popupScale = std::clamp(ReadIntSetting(L"Popup.Layout.ScalePercent", 100), 50, 200);
    g_popupLayout = ReadSetting(L"Popup.Layout.Placement");
    if (g_popupLayout != L"attached")
        g_popupLayout = L"floating";
    g_popupAttachedCorners = ReadSetting(L"Popup.Layout.AttachedCornerStyle");
    if (g_popupAttachedCorners != L"rounded" && g_popupAttachedCorners != L"square")
        g_popupAttachedCorners = L"adaptive";
    g_popupTextShadow = ReadIntSetting(L"Popup.Typography.TextShadow") != 0;
    g_popupShowBorder = ReadIntSetting(L"Popup.Appearance.ShowBorder") != 0;
    g_popupShowSeparators = ReadIntSetting(L"Popup.Appearance.ShowSeparators") != 0;
    const auto footerFormat = ReadSetting(L"Popup.Appearance.FooterCountdownFormat");
    g_footerCountdownFormat = footerFormat == L"short-units" ? FooterCountdownFormat::ShortUnits :
                              footerFormat == L"full-words" ? FooterCountdownFormat::FullWords :
                              FooterCountdownFormat::Compact;
    g_popupShowNextPrayerAccent = ReadIntSetting(L"Popup.Content.HighlightNextPrayer", 1) != 0;
    g_popupShowNextPrayerBorder = ReadIntSetting(L"Popup.Content.ShowNextPrayerBorder", 1) != 0;
    g_popupBoldNextPrayer = ReadIntSetting(L"Popup.Content.BoldNextPrayer", 1) != 0;
    g_popupPrayerIconStyle = ReadSetting(L"Popup.Content.PrayerIconStyle");
    g_popupShowPrayerIcons = ReadIntSetting(L"Popup.Content.ShowPrayerIcons", 1) != 0;
    g_popupNextPrayerAccentOpacity = std::clamp(ReadIntSetting(L"Popup.Content.HighlightOpacity", 20), 0, 100);

    g_attachedPill = ReadSetting(L"TaskbarPill.Layout.Style") == L"attached";
    int width = ReadIntSetting(L"TaskbarPill.Layout.Width");
    g_width = width == 0 ? 0 : (width >= 190 && width <= 400) ? width : 0;
    int height = ReadIntSetting(L"TaskbarPill.Layout.Height");
    g_pillHeight = (height >= 0 && height <= 100) ? height : 0;
    int radius = ReadIntSetting(L"TaskbarPill.Appearance.CornerRadius");
    g_cornerRadius = (radius >= 0 && radius <= 30) ? radius : 13;
    int font = ReadIntSetting(L"TaskbarPill.Typography.FontSize");
    g_fontSize = (font >= 10 && font <= 24) ? font : 15;
    int iqamahScale = ReadIntSetting(L"TaskbarPill.Typography.IqamahFontScale");
    g_iqamahFontScale = std::clamp(iqamahScale, 50, 100);
    auto marginSetting = ReadSetting(L"TaskbarPill.Layout.Margins");
    if (!marginSetting.empty())
        g_margins = ParseInsets(marginSetting.c_str(), -100, 100);
    auto paddingSetting = ReadSetting(L"TaskbarPill.Layout.Padding");
    if (!paddingSetting.empty())
        g_padding = ParseInsets(paddingSetting.c_str(), 0, 100);
    g_nextPrayerDisplay = ReadNextPrayerDisplay();
    g_showNext = g_nextPrayerDisplay != L"none";
    g_showNextPrayerTime = ReadIntSetting(L"TaskbarPill.Content.ShowNextPrayerTime", 1) != 0;
    g_nextPrayerIconStyle = ReadSetting(L"TaskbarPill.Content.NextPrayerIconStyle");
    if (g_nextPrayerIconStyle != L"mosque" && g_nextPrayerIconStyle != L"grand-mosque" &&
        g_nextPrayerIconStyle != L"dua" && g_nextPrayerIconStyle != L"crescent-star" &&
        g_nextPrayerIconStyle != L"clock" && g_nextPrayerIconStyle != L"celestial")
        g_nextPrayerIconStyle = L"prayer-period";
    g_showCountdown = ReadIntSetting(L"TaskbarPill.Content.ShowCountdown") != 0;
    std::wstring hijriMode = ReadSetting(L"TaskbarPill.Content.HijriDate");
    if (hijriMode != L"full" && hijriMode != L"numeric")
        hijriMode = L"off";
    g_showIqamah = ReadIntSetting(L"TaskbarPill.Content.ShowIqamahTime") != 0;
    g_showFajrWindowCountdown = ReadIntSetting(L"TaskbarPill.Content.ShowFajrWindowCountdown") != 0;
    std::wstring popupHijriMode = ReadSetting(L"Popup.Content.HijriDate");
    if (popupHijriMode != L"off" && popupHijriMode != L"numeric")
        popupHijriMode = L"full";
    g_enablePopup = ReadIntSetting(L"Popup.Behavior.Enabled") != 0;
    g_prayerNotifications = ReadIntSetting(L"Popup.Behavior.PrayerNotifications", 0) != 0;
    Wh_Log(L"[Mawaqit][Notifications] Scheduled alerts %ls", g_prayerNotifications ? L"enabled" : L"disabled");
    g_prayerTrackerEnabled = ReadIntSetting(L"Popup.Behavior.PrayerTracker", 1) != 0;
    g_minimumNowMinutes = std::clamp(ReadIntSetting(L"Popup.Behavior.MinimumNowMinutes", 5), 0, 60);
    g_passedReminderMinutes = std::clamp(ReadIntSetting(L"Popup.Behavior.PassedReminderMinutes", 30), 0, 180);
    g_openPopupOnHover = ReadIntSetting(L"Popup.Behavior.OpenOnHover") != 0;
    g_hoverOpenDelayMs = std::clamp(ReadIntSetting(L"Popup.Behavior.HoverOpenDelayMs", 500), 0, 5000);
    g_hoverCloseDelayMs = std::clamp(ReadIntSetting(L"Popup.Behavior.HoverCloseDelayMs"), 0, 5000);
    int autoClose = std::clamp(ReadIntSetting(L"Popup.Behavior.AutoCloseSeconds"), 0, 300);
    g_popupAutoCloseSeconds.store(autoClose);
    Wh_Log(L"[Mawaqit] Popup auto-close configured: %d seconds", autoClose);
    g_popupAnimationSetting = ReadSetting(L"Popup.Behavior.Animation");
    if (g_popupAnimationSetting != L"slide" && g_popupAnimationSetting != L"reveal" &&
        g_popupAnimationSetting != L"reveal-settle" && g_popupAnimationSetting != L"fade" &&
        g_popupAnimationSetting != L"scale-fade" && g_popupAnimationSetting != L"soft-spring")
        g_popupAnimationSetting = L"reveal-settle";
    std::wstring mosque = ReadSetting(L"General.Mosque");
    if (mosque.empty())
        mosque = L"al-haram-makkah-saudi-arabia";
    int hours = ReadIntSetting(L"Advanced.RefreshHours", 168);
    if (hours < 1 || hours > 720)
        hours = 168;
    AcquireSRWLockExclusive(&g_settingsLock);
    bool hijriModesChanged = g_hijriMode != hijriMode || g_popupHijriMode != popupHijriMode;
    g_hijriMode = std::move(hijriMode);
    g_popupHijriMode = std::move(popupHijriMode);
    bool changed = g_mosque != mosque || g_refreshHours != hours;
    g_mosque = mosque;
    g_refreshHours = hours;
    if (changed)
        g_scheduleConfigGeneration.fetch_add(1, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_settingsLock);
    Wh_Log(L"[Mawaqit] Settings: next=%d countdown=%d popup=%d theme=%s mosque=%s refresh=%d h "
           L"changed=%d",
           g_showNext ? 1 : 0, g_showCountdown ? 1 : 0, g_enablePopup ? 1 : 0, g_theme.c_str(), mosque.c_str(), hours,
           changed ? 1 : 0);
    if ((changed || hijriModesChanged) && g_refreshEvent)
    {
        Wh_Log(L"[Mawaqit] Rechecking cached schedule after settings change");
        SetEvent(g_refreshEvent);
    }
}

BOOL Wh_ModInit()
{
    native_settings::Load();
    g_stopping = false;
    LoadModSettings();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_refreshEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_refreshEvent)
    {
        if (g_refreshEvent)
        {
            CloseHandle(g_refreshEvent);
            g_refreshEvent = nullptr;
        }
        if (g_stopEvent)
        {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
        return FALSE;
    }
    folder_menus_dispatch::SetExceptionLogger(LogException);
    if (!taskxaml::HookTaskbarSymbols([]() {
            // Hook may fire while Explorer is constructing the new taskbar.
            // Defer all XAML access to the regular UI-thread countdown tick.
            g_taskbarRebuildPending.store(true, std::memory_order_release);
        }))
    {
        Wh_Log(L"[Mawaqit] Failed to hook taskbar symbols");
        CloseHandle(g_refreshEvent);
        g_refreshEvent = nullptr;
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}
void Wh_ModAfterInit()
{
    // Do not decide taskbar ownership from a single early snapshot: on Explorer
    // restart the shell windows may appear several seconds after injection.
    g_worker = CreateThread(nullptr, 0, StartWorker, nullptr, 0, nullptr);
    if (!g_worker)
        Wh_Log(L"[Mawaqit] Failed to start taskbar bootstrap worker: error=%lu", GetLastError());
}
void Wh_ModSettingsChanged()
{
    // Windhawk also loads into Explorer instances that don't own taskbars.
    // They have no workers to retry a UI dispatch and no taskbar UI to rebuild.
    if (g_stopping.load() || mawaqit_monitor_discovery::EnumerateTaskbars().empty())
        return;
    native_settings::Load();
    if (auto window=native_settings::settingsWindow.load())
        PostMessageW(window,native_settings::windhawkSettingsUpdated,0,0);
    Wh_Log(L"[Mawaqit] Settings change received; scheduling native slot rebuild");
    g_settingsPending.store(true, std::memory_order_release);
    bool dispatched = OnTaskbarThread([](void *) {
        ApplyPendingSettingsOnUiThread();
    });
    if (!dispatched)
        Wh_Log(L"[Mawaqit] Settings dispatch unavailable; pending update will retry on countdown "
               L"tick");
    else
        Wh_Log(L"[Mawaqit] Settings rebuild dispatched successfully");
}
void Wh_ModUninit()
{
    g_stopping = true;
    if (g_stopEvent)
        SetEvent(g_stopEvent);
    if (g_refreshEvent)
        SetEvent(g_refreshEvent);
    native_settings::Close();
    if (g_worker)
    {
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
        g_worker = nullptr;
    }
    if (g_updateWorker)
    {
        WaitForSingleObject(g_updateWorker, INFINITE);
        CloseHandle(g_updateWorker);
        g_updateWorker = nullptr;
    }
    if (g_countdownWorker)
    {
        WaitForSingleObject(g_countdownWorker, INFINITE);
        CloseHandle(g_countdownWorker);
        g_countdownWorker = nullptr;
    }
    if (HWND wnd = taskwin::FindCurrentProcessTaskbarWnd())
    {
        if (!folder_menus_dispatch::RunFromWindowThread(
                wnd, [](void *) { RemoveOnUiThread(); }, nullptr, L"Windhawk_Mawaqit_TaskbarDispatch", INFINITE))
            Wh_Log(L"[Mawaqit] Teardown could not reach taskbar thread");
    }
    if (g_createdToastRegistration) RemovePrayerToastIdentity();
    ShutdownGdiplus();
    if (g_refreshEvent)
    {
        CloseHandle(g_refreshEvent);
        g_refreshEvent = nullptr;
    }
    if (g_stopEvent)
    {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

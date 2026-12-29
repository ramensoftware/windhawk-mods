// ==WindhawkMod==
// @id              virtual-desktop-indicators
// @name            Virtual Desktop Indicators
// @description     Shows the active virtual desktop as a taskbar badge or markers on Windows 11
// @version         0.9.1
// @author          meteoni
// @github          https://github.com/Meteoni
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion -lcomctl32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Virtual Desktop Indicators

Displays the current virtual desktop on the Windows 11 taskbar as a badge,
markers, or both.

Virtual Desktop Indicators is a maintained continuation of [Taskbar Desktop Indicator](https://windhawk.net/mods/taskbar-desktop-indicator)
by [Simon Benedict](https://github.com/simon-ami). Custom text on the Task View button was contributed by [Asteski](https://github.com/Asteski).

## What's new in this fork

* A badge on Task View, Start, or a custom target that shows the current desktop number, total count, or both.
* Markers beside taskbar buttons, in the system tray, or at either taskbar edge, with support for custom XAML targets.
* Custom text on the Task View button, such as the desktop name and number, with an adjustable button size and an option to hide its icon.
* Vertical taskbar support. Workspace markers stay in one column, and desktop numbers and names stay upright.
* Registry notifications detect desktop changes by default, including desktop renames and deletions.

Markers can show one symbol per desktop, the desktop number in Roman or Arabic numerals, or the desktop name. You can customize symbols, colors, fonts, sizes, and the badge position. The active and inactive markers can use different symbols, including icon font glyphs such as Segoe Fluent Icons. By default, the badge and markers are hidden when only one desktop exists. Text on the Task View button stays visible.

## Screenshot

![Workspace badge](https://raw.githubusercontent.com/Meteoni/meteoni-assets/main/virtual-desktop-indicators/badge-total.png) \
_Workspace badge_

![Fraction mode](https://raw.githubusercontent.com/Meteoni/meteoni-assets/main/virtual-desktop-indicators/badge-fraction.png) \
_Fraction mode_

![Workspace markers](https://raw.githubusercontent.com/Meteoni/meteoni-assets/main/virtual-desktop-indicators/marker-indicator.png) \
_Workspace markers_

![Number mode](https://raw.githubusercontent.com/Meteoni/meteoni-assets/main/virtual-desktop-indicators/roman-number.png) \
_Number mode_

## Notes

* Windows 11 only
* Some marker presets can fall back to another position when the target is missing.
* The badge is hidden when its selected control is missing or hidden.
* To use an icon as a marker symbol, set **Font family** to `Segoe Fluent Icons` and paste the icon's character into **Marker symbol**. The [icon list](https://learn.microsoft.com/windows/apps/design/style/segoe-fluent-icons-font) shows each icon's code point.
* If the indicator doesn't update when you switch desktops, set Change detection under
  Compatibility to COM notifications or Registry polling.

## Task View button text

**Button text** can combine your own text with these patterns:

* `%name%` - the desktop name. An unnamed desktop shows as "Desktop 2" in the Windows display language, or just "Desktop" when the text also includes the number.
* `%number%` - the desktop number. `%number_roman%` uses Roman numerals.
* `%total%` - the number of desktops. `%total_roman%` uses Roman numerals.
* `%newline%` or `%n%` - a new line.

For example, `%name% (%number%/%total%)` shows "Work (2/3)" and `[ %number% ]` shows "[ 2 ]". On a vertical taskbar, the text goes below the icon and wraps to fit. When the button fits its text, very long text is cut off with an ellipsis.

## Finding a custom target

1. Open [UWPSpy](https://ramensoftware.com/uwpspy), select the `explorer.exe` process that owns the taskbar, and start a UWP inspection. With the inspector focused, hover over a taskbar control and press `Ctrl+D` to locate it in the visual tree.
2. Choose the button or container that occupies the taskbar slot. If UWPSpy selects a text or icon inside it, go up to the enclosing control and read its XAML `Name` and class.
3. Set **Placement target** to **Custom** under **Taskbar badge** or **Taskbar markers**. Start with `#Name`, for example `#ControlCenterButton` for Quick Settings. If several controls share that name, try the full `Class#Name`, for example `SystemTray.OmniButton#ControlCenterButton`. Choose a corner for the badge or **Before** or **After** for markers.

A custom target must match exactly one visible taskbar element. Markers need room on
the chosen side, and the badge must fit within the selected control.

Try setting the target if a Windows update causes the indicator to disappear.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Badge:
  - placementTarget: taskView
    $name: Placement target
    $description: Choose the taskbar control that carries the badge.
    $options:
      - "off": "Off"
      - taskView: Task View
      - start: Start
      - custom: Custom
  - customTarget: ""
    $name: Custom target
    $description: 'Enter an exact XAML name, class, or Class#Name. See "Finding a custom target" in Readme.'
    #! $showIf: {placementTarget: custom}
  - displayMode: total
    $name: Display mode
    #! $hideIf: {placementTarget: "off"}
    $description: Choose what the badge shows.
    $options:
      - current: Current desktop
      - total: Total desktops
      - currentAndTotal: Current / total
  - position: topLeft
    $name: Badge corner
    #! $hideIf: {placementTarget: "off"}
    $description: Corner of the selected control that the badge is anchored to.
    $options:
      - topLeft: Top left
      - topRight: Top right
      - bottomLeft: Bottom left
      - bottomRight: Bottom right
  - offsetX: 1
    $name: Horizontal offset
    #! $hideIf: {placementTarget: "off"}
    $description: Positive moves the badge inward from the chosen corner, negative moves it outward.
  - offsetY: 1
    $name: Vertical offset
    #! $hideIf: {placementTarget: "off"}
    $description: Positive moves the badge inward from the chosen corner, negative moves it outward.
  - shape: rounded
    $name: Shape
    #! $hideIf: {placementTarget: "off"}
    $description: Shape of the badge.
    $options:
      - rounded: Rounded square
      - circle: Circle
      - square: Square
  - size: 17
    $name: Badge size
    #! $hideIf: {placementTarget: "off"}
    $description: Badge height and minimum width in DIPs.
  - backgroundColor: ""
    $name: Background color
    #! $hideIf: {placementTarget: "off"}
    $description: 'Leave empty or enter "accent" to follow the Windows accent. Use #RRGGBB or #AARRGGBB to override.'
  - borderThickness: 0
    $name: Border thickness
    #! $hideIf: {placementTarget: "off"}
    $description: 0 hides the border.
  - borderColor: "#FFFFFF"
    $name: Border color
    #! $hideIf: {placementTarget: "off"}
    $description: 'Used when Border thickness is above 0. Use #RRGGBB, #AARRGGBB, or "accent" for the Windows accent color.'
  - textColor: ""
    $name: Text color
    #! $hideIf: {placementTarget: "off"}
    $description: 'Leave empty to pick black or white for contrast with the background. Use #RRGGBB, #AARRGGBB, or "accent" for the Windows accent color to override. "accent" needs a custom background.'
  - fontFamily: "Segoe UI"
    $name: Font family
    #! $hideIf: {placementTarget: "off"}
  - fontSize: 13
    $name: Font size
    #! $hideIf: {placementTarget: "off"}
  - fontWeight: semiBold
    $name: Font weight
    #! $hideIf: {placementTarget: "off"}
    $options:
      - normal: Normal
      - semiBold: Semibold
      - bold: Bold
  - maximumNumber: 99
    $name: Maximum displayed desktop number
    #! $hideIf: {placementTarget: "off"}
    $description: Each number above this limit uses a plus sign, for example 99+.
  $name: Taskbar badge
- Markers:
  - placementTarget: clock
    $name: Placement target
    $description: Choose a taskbar control or edge.
    $options:
      - "off": "Off"
      - clock: Next to clock
      - clockSlot: Clock (separate slot)
      - start: Start
      - search: Search
      - taskView: Task View
      - widgets: Widgets
      - apps: App buttons
      - firstApp: First app button
      - quickSettings: Quick Settings
      - showDesktop: Show Desktop
      - leadingEdge: Leading edge (left or top)
      - trailingEdge: Trailing edge (right or bottom)
      - custom: Custom
  - customTarget: ""
    $name: Custom target
    $description: 'Enter an exact XAML name, class, or Class#Name. See "Finding a custom target" in Readme.'
    #! $showIf: {placementTarget: custom}
  - location: after
    $name: Location
    $description: Before and after mean above and below on a vertical taskbar.
    $options:
      - before: Before
      - after: After
    #! $showIf: {placementTarget: [clock, clockSlot, start, search, taskView, widgets, apps, firstApp, quickSettings, showDesktop, custom]}
  - indicatorMode: markers
    $name: Indicator mode
    #! $hideIf: {placementTarget: "off"}
    $description: Show either the current desktop number, one marker per desktop with the active desktop highlighted, or the current desktop name.
    $options:
      - number: Current desktop number
      - markers: Workspace markers
      - desktopName: Current desktop name
  - markerSymbol: "┃"
    $name: Marker symbol
    #! $showIf: {indicatorMode: markers}
    #! $hideIf: {placementTarget: "off"}
    $description: Symbol or short text used for each workspace marker in workspace markers mode, or only the active one when Separate inactive marker symbol is set. E.g. ┃, ⬤, ●, •, ○, ◉, ⎕, ∎
  - inactiveMarkerSymbol: ""
    $name: Separate inactive marker symbol
    #! $showIf: {indicatorMode: markers}
    #! $hideIf: {placementTarget: "off"}
    $description: Symbol or short text used for non-active workspace markers. Leave empty to use Marker symbol for all markers.
  - inactiveMarkerOpacity: 35
    $name: Inactive marker opacity
    #! $showIf: {indicatorMode: markers}
    #! $hideIf: {placementTarget: "off"}
    $description: 'Opacity percentage for non-active markers in workspace markers mode. 100 matches the active marker, lower values make inactive markers dimmer. Not used when Inactive marker color is a #RRGGBB or #AARRGGBB value.'
    #! $min: 0
    #! $max: 100
  - activeIndicatorColor: ""
    $name: Indicator color
    #! $hideIf: {placementTarget: "off"}
    $description: >-
      Optional custom color for number mode and the active workspace marker. Use
      #RRGGBB, #AARRGGBB, or "accent" for the Windows accent color. Leave empty to
      use the taskbar text color.
  - inactiveMarkerColor: ""
    $name: Inactive marker color
    #! $showIf: {indicatorMode: markers}
    #! $hideIf: {placementTarget: "off"}
    $description: >-
      Optional custom color for inactive workspace markers. Use #RRGGBB,
      #AARRGGBB, or "accent" for the Windows accent color. Leave empty to use the
      taskbar text color, dimmed by Inactive marker opacity.
  - numberingFormat: roman
    $name: Numbering format
    #! $showIf: {indicatorMode: [number, desktopName]}
    #! $hideIf: {placementTarget: "off"}
    $description: Choose Roman or Arabic numerals for desktop numbers, including unnamed desktops in name mode.
    $options:
      - roman: Roman numerals
      - arabic: Arabic numerals
  - fontFamily: ""
    $name: Font family
    #! $hideIf: {placementTarget: "off"}
    $description: >-
      Font for the desktop indicator in all modes. Leave empty to use the taskbar
      font. Icon fonts such as Segoe Fluent Icons or a Nerd Font let the marker
      symbol use their icon glyphs.
  - indicatorWeight: bold
    $name: Indicator weight
    #! $hideIf: {placementTarget: "off"}
    $description: Font weight for the desktop indicator in all modes.
    $options:
      - normal: Normal
      - bold: Bold
  - indicatorSize: normal
    $name: Indicator size
    #! $hideIf: {placementTarget: "off"}
    $description: >-
      Font size for the desktop indicator in all modes. Smaller, Normal, and
      Larger scale the taskbar text size. Custom uses Indicator font size.
    $options:
      - smaller: Smaller
      - normal: Normal
      - larger: Larger
      - custom: Custom
  - indicatorFontSize: 12
    $name: Indicator font size
    #! $showIf: {indicatorSize: custom}
    #! $hideIf: {placementTarget: "off"}
    $description: Font size for the desktop indicator.
    #! $min: 6
    #! $max: 28
  - indicatorCharacterSpacing: 1
    $name: Indicator character spacing
    #! $hideIf: {placementTarget: "off"}
    $description: >-
      Number of spaces between workspace markers or between the characters of a
      desktop number. Desktop names keep their original spacing.
  - nearPadding: 8
    $name: Near padding
    #! $hideIf: {placementTarget: "off"}
    $description: Space in DIPs on the side of the marker facing its target or taskbar edge. Negative values reduce the reserved space.
    #! $min: -96
    #! $max: 96
  - farPadding: -2
    $name: Far padding
    #! $hideIf: {placementTarget: "off"}
    $description: Space in DIPs on the opposite side from the target or taskbar edge. Negative values reduce the reserved space.
    #! $min: -96
    #! $max: 96
  - verticalOffset: 0
    $name: Vertical offset
    #! $hideIf: {placementTarget: "off"}
    $description: Moves the markers down (positive) or up (negative) in DIPs. On a vertical taskbar, workspace markers move left (positive) or right (negative) instead. Useful for symbols that sit above or below the middle of their font, such as ●.
    #! $min: -20
    #! $max: 20
  $name: Taskbar markers
- TaskView:
  - text: ""
    $name: Button text
    $description: 'Leave empty for no text. Patterns: %name%, %number%, %total%, %number_roman%, %total_roman%, %newline%. For example, "%name% (%number%/%total%)" shows "Work (2/3)".'
  - textColor: ""
    $name: Text color
    #! $hideIf: {text: ""}
    $description: 'Leave empty to use the taskbar text color. Use #RRGGBB, #AARRGGBB, or "accent" for the Windows accent color.'
  - fontFamily: ""
    $name: Font family
    #! $hideIf: {text: ""}
    $description: Leave empty to use the default font.
  - fontSize: 12
    $name: Font size
    #! $hideIf: {text: ""}
    #! $min: 6
    #! $max: 28
  - fontWeight: normal
    $name: Font weight
    #! $hideIf: {text: ""}
    $options:
      - normal: Normal
      - semiBold: Semibold
      - bold: Bold
  - textOffsetX: 0
    $name: Horizontal text offset
    #! $hideIf: {text: ""}
    $description: Moves the text right (positive) or left (negative) in DIPs.
    #! $min: -96
    #! $max: 96
  - textOffsetY: 0
    $name: Vertical text offset
    #! $hideIf: {text: ""}
    $description: Moves the text down (positive) or up (negative) in DIPs.
    #! $min: -96
    #! $max: 96
  - hideIcon: false
    $name: Hide Task View icon
    $description: Without button text, this leaves an empty button. If the badge overlaps the text, change its corner or offsets.
  - size: 0
    $name: Button size
    $description: Width in DIPs on a horizontal taskbar, height on a vertical one. 0 fits the button to its text, or keeps the native size without text. A fixed size needs enough room for both the icon and the text.
    #! $min: 0
    #! $max: 500
  $name: Task View button
- minimumCount: 2
  $name: Minimum number of desktops
  $description: Hide the badge and markers while fewer virtual desktops exist. 1 always shows them.
  #! $min: 1
- Compatibility:
  - mode: registryNotification
    $name: Change detection
    $description: Try COM notifications or registry polling if the indicator misses desktop changes.
    $options:
      - registryNotification: Registry notifications
      - com: COM notifications
      - registryPolling: Registry polling
  - desktopChangeDebounceMs: 75
    $name: Notification debounce (ms)
    $description: Wait for rapid changes to settle. 0 updates immediately.
    #! $showIf: {mode: [com, registryNotification]}
    #! $min: 0
    #! $max: 1000
  - pollIntervalMs: 0
    $name: Poll interval (ms)
    $description: 0 uses 100 ms. The shortest interval is 16 ms. Lower values read the registry more often.
    #! $showIf: {mode: registryPolling}
    #! $min: 0
    #! $max: 2000
  $name: Compatibility
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <commctrl.h>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#undef GetCurrentTime

#include <servprov.h>
#include <objectarray.h>
#include <winstring.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;
using WindhawkUtils::StringSetting;
using namespace winrt::Windows::UI::Text;
namespace Documents = winrt::Windows::UI::Xaml::Documents;
namespace ViewManagement = winrt::Windows::UI::ViewManagement;

enum class MarkerPlacement : uint8_t {
    Off, BeforeClockText, AfterClockText, LeadingEdge, TrailingEdge,
    BeforeStart, AfterStart, BeforeSearch, AfterSearch,
    BeforeTaskView, AfterTaskView, BeforeWidgets, AfterWidgets,
    BeforeApps, AfterFirstApp, AfterApps,
    BeforeClock, AfterClock, BeforeQuickSettings, AfterQuickSettings,
    BeforeShowDesktop, AfterShowDesktop, BeforeCustom, AfterCustom,
};

enum class BadgePlacement : uint8_t { Off, TaskView, Start, Custom };

struct IndicatorPlacement {
    BadgePlacement badge = BadgePlacement::Off;
    MarkerPlacement markers = MarkerPlacement::Off;
    uint16_t buttonSize = 0;
    bool hasText = false;
    bool hideIcon = false;
    bool UsesButton() const { return buttonSize || hasText || hideIcon; }
    bool FitsContent() const { return hasText && !buttonSize; }
    bool UsesClockHooks() const {
        return markers == MarkerPlacement::BeforeClockText || markers == MarkerPlacement::AfterClockText;
    }
    bool UsesBadge() const { return badge != BadgePlacement::Off; }
    bool UsesTaskbarRoot() const { return UsesButton() || UsesBadge() || markers != MarkerPlacement::Off; }
    bool operator==(const IndicatorPlacement&) const = default;
};

enum class TaskbarUpdate : WPARAM {
    Render, Restore, Discover, RetryDiscovery, ClockChanged, RefreshClock, SlotLayout
};
UINT g_placementMessage;
IndicatorPlacement g_placement;
std::atomic<IndicatorPlacement> g_requestedPlacement;

IndicatorPlacement ReadIndicatorPlacement() {
    const auto target = StringSetting::make(L"Markers.placementTarget");
    const auto location = StringSetting::make(L"Markers.location");
    const std::wstring_view targetName = target.get();
    const bool after = std::wstring_view(location.get()) != L"before";
    constexpr struct {
        std::wstring_view target;
        MarkerPlacement before;
        MarkerPlacement after;
    } targets[] = {
        {L"off", MarkerPlacement::Off, MarkerPlacement::Off},
        {L"clock", MarkerPlacement::BeforeClockText, MarkerPlacement::AfterClockText},
        {L"leadingEdge", MarkerPlacement::LeadingEdge, MarkerPlacement::LeadingEdge},
        {L"trailingEdge", MarkerPlacement::TrailingEdge, MarkerPlacement::TrailingEdge},
        {L"start", MarkerPlacement::BeforeStart, MarkerPlacement::AfterStart},
        {L"search", MarkerPlacement::BeforeSearch, MarkerPlacement::AfterSearch},
        {L"taskView", MarkerPlacement::BeforeTaskView, MarkerPlacement::AfterTaskView},
        {L"widgets", MarkerPlacement::BeforeWidgets, MarkerPlacement::AfterWidgets},
        {L"apps", MarkerPlacement::BeforeApps, MarkerPlacement::AfterApps},
        {L"firstApp", MarkerPlacement::BeforeApps, MarkerPlacement::AfterFirstApp},
        {L"clockSlot", MarkerPlacement::BeforeClock, MarkerPlacement::AfterClock},
        {L"quickSettings", MarkerPlacement::BeforeQuickSettings, MarkerPlacement::AfterQuickSettings},
        {L"showDesktop", MarkerPlacement::BeforeShowDesktop, MarkerPlacement::AfterShowDesktop},
        {L"custom", MarkerPlacement::BeforeCustom, MarkerPlacement::AfterCustom},
    };
    const auto buttonSize = static_cast<uint16_t>(std::clamp(Wh_GetIntSetting(L"TaskView.size"), 0, 500));
    const auto buttonText = StringSetting::make(L"TaskView.text");
    const bool hideIcon = Wh_GetIntSetting(L"TaskView.hideIcon");
    const bool hasText = *buttonText.get();
    const auto badgeTarget = StringSetting::make(L"Badge.placementTarget");
    const std::wstring_view badgeName = badgeTarget.get();
    auto badge = BadgePlacement::TaskView;
    if (badgeName == L"off") badge = BadgePlacement::Off;
    else if (badgeName == L"start") badge = BadgePlacement::Start;
    else if (badgeName == L"custom") badge = BadgePlacement::Custom;
    for (const auto& entry : targets) {
        if (entry.target == targetName) return {badge, after ? entry.after : entry.before, buttonSize, hasText, hideIcon};
    }
    return {badge, MarkerPlacement::AfterClockText, buttonSize, hasText, hideIcon};
}

enum class IndicatorMode {
    Number,
    Markers,
    DesktopName,
};

enum class IndicatorSegmentStyle {
    Normal,
    Dimmed,
};

struct IndicatorSegment {
    std::wstring text;
    IndicatorSegmentStyle style = IndicatorSegmentStyle::Normal;
};

struct MarkerContent {
    std::wstring text;
    std::vector<IndicatorSegment> markerSegments;
};

struct IndicatorLayout {
    double labelWidth = 0;
    std::vector<IndicatorSegment> suffixSegments;
};

enum class WinVersion {
    Unsupported,
    Win10,
    Win11,
    Win11_22H2,
    Win11_24H2,
};

enum class NumberingFormat {
    Roman,
    Arabic,
};

enum class IndicatorWeight {
    Normal,
    Bold,
};

enum class IndicatorSize {
    Smaller,
    Normal,
    Larger,
    Custom,
};

constexpr wchar_t kDefaultMarkerSymbol[] = L"\u2503";

struct MarkerPadding {
    int nearTarget = 6;
    int farFromTarget = 6;

    std::pair<int, int> InLayoutOrder(bool nearAtStart) const {
        return nearAtStart ? std::pair{nearTarget, farFromTarget} : std::pair{farFromTarget, nearTarget};
    }
};

struct TaskViewTextSettings {
    std::wstring format;
    std::wstring color;
    std::wstring fontFamily;
    int fontSize;
    FontWeight fontWeight;
    int offsetX, offsetY;
};

struct ModSettings {
    TaskViewTextSettings buttonText;
    IndicatorMode indicatorMode = IndicatorMode::Markers;
    std::wstring markerSymbol = kDefaultMarkerSymbol;
    std::wstring inactiveMarkerSymbol;
    std::wstring activeIndicatorColor;
    std::wstring inactiveMarkerColor;
    std::wstring fontFamily;
    int minimumCount = 2;
    NumberingFormat numberingFormat = NumberingFormat::Roman;
    MarkerPadding padding;
    int indicatorCharacterSpacing = 1;
    int inactiveMarkerOpacity = 35;
    IndicatorWeight indicatorWeight = IndicatorWeight::Bold;
    IndicatorSize indicatorSize = IndicatorSize::Normal;
    int indicatorFontSize = 12;
    int markerOffsetY = 0;
};

enum class BadgeDisplayMode {
    Current,
    Total,
    CurrentAndTotal,
};

struct BadgeSettings {
    BadgeDisplayMode displayMode;
    std::wstring shape;
    int size;
    int borderThickness;
    std::optional<winrt::Windows::UI::Color> background;
    winrt::Windows::UI::Color border;
    bool borderAccent;
    HorizontalAlignment numberHorizontal;
    VerticalAlignment numberVertical;
    int numberOffsetX;
    int numberOffsetY;
    std::optional<winrt::Windows::UI::Color> textColor;
    bool textAccent;
    std::wstring fontFamily;
    int fontSize;
    FontWeight fontWeight;
    int maximumNumber;
};

struct BadgeVisualState {
    uint64_t settingsGeneration = 0;
    std::wstring label;
    double maxWidth = 0;
    winrt::Windows::Foundation::Size size{};
    ViewManagement::UISettings systemColors{nullptr};
    winrt::Windows::UI::Color background{};
    winrt::Windows::UI::Color foreground{};
    winrt::Windows::UI::Color border{};
};

constexpr wchar_t kClockIndicatorName[] = L"WindhawkVirtualDesktopIndicatorClockTextBlock";

struct TaskbarLayoutValue {
    winrt::Windows::Foundation::IInspectable localValue{nullptr};
    Data::Binding binding{nullptr};

    void Capture(FrameworkElement const& element, DependencyProperty const& property) {
        localValue = element.ReadLocalValue(property);
        auto expression = element.GetBindingExpression(property);
        binding = expression ? expression.ParentBinding() : nullptr;
    }

    void Restore(FrameworkElement const& element, DependencyProperty const& property) const {
        if (binding) element.SetBinding(property, binding);
        else if (localValue == DependencyProperty::UnsetValue()) element.ClearValue(property);
        else element.SetValue(property, localValue);
    }
};

struct ClockHeightChange {
    FrameworkElement element;
    TaskbarLayoutValue original;
    double originalMinimum;
    double applied;

    bool StillApplied(DependencyProperty const& property) const {
        auto local = element.ReadLocalValue(property)
                         .try_as<winrt::Windows::Foundation::IReference<double>>();
        return local && local.Value() == applied;
    }
};

struct GridTrackChange {
    FrameworkElement child;
    DependencyProperty property;
    TaskbarLayoutValue original;
    int applied;
};

struct ClockEntry {
    const DWORD threadId = GetCurrentThreadId();
    bool wasLoaded = false;
    winrt::weak_ref<Controls::TextBlock> dateTextBlock;
    winrt::weak_ref<Controls::TextBlock> timeTextBlock;
    winrt::weak_ref<FrameworkElement> iconContent;
    winrt::weak_ref<Controls::Grid> containerGrid;
    winrt::weak_ref<Controls::StackPanel> stackPanel;
    FrameworkElement separateIndicator{nullptr};
    // XAML doesn't report the indicator's parent while the clock is detached.
    Controls::Panel indicatorParent{nullptr};
    winrt::event_token indicatorParentSizeChanged{};
    Controls::ColumnDefinition clockColumn{nullptr};
    Controls::ColumnDefinition markerColumn{nullptr};
    std::vector<GridTrackChange> columnChanges;
    std::vector<ClockHeightChange> heightChanges;
    FrameworkElement rotatedIcon{nullptr};
    TaskbarLayoutValue originalIconMargin;
    Thickness appliedIconMargin{};
    bool verticalIndicator = false;
    bool markerAfterClock = true;
    bool clockDiscovered = false;
};

using ClockEntryPtr = std::shared_ptr<ClockEntry>;

struct NotificationInterfaceConfig {
    int64_t iidPart1 = 0;
    int64_t iidPart2 = 0;
    int methodCount = 0;
};

struct DesktopSnapshot {
    std::vector<GUID> desktopIds;
    std::vector<std::wstring> desktopNames;
    int currentDesktopNumber = 1;
};

struct VirtualDesktopNotificationObject {
    void** vtable = nullptr;
    LONG refCount = 1;
    std::atomic<bool> active = true;
};

WinVersion g_winVersion = WinVersion::Unsupported;
WORD g_explorerBuildNumber = 0;
WORD g_explorerRevisionNumber = 0;
std::atomic<bool> g_systemTrayModuleHooked = false;
std::atomic<bool> g_taskbarViewModuleHooked = false;
std::atomic<bool> g_unloading = false;
std::mutex g_desktopSnapshotMutex;
DesktopSnapshot g_desktopSnapshot;
std::atomic<uint64_t> g_desktopChangeGeneration = 0;
std::atomic<int> g_desktopChangeDebounceMs = 75;
std::atomic<int> g_pollIntervalMs = 100;
enum class DesktopDetectionMode { Com, RegistryNotification, RegistryPolling };
DesktopDetectionMode g_desktopDetectionMode;

DesktopDetectionMode ReadDesktopDetectionMode() {
    auto mode = StringSetting::make(L"Compatibility.mode");
    if (wcscmp(mode.get(), L"com") == 0) {
        return DesktopDetectionMode::Com;
    }
    if (wcscmp(mode.get(), L"registryPolling") == 0) {
        return DesktopDetectionMode::RegistryPolling;
    }
    return DesktopDetectionMode::RegistryNotification;
}
std::atomic<bool> g_virtualDesktopNotificationsRegistered = false;

std::mutex g_clockEntriesMutex;
[[clang::no_destroy]] std::vector<ClockEntryPtr> g_clockEntries;

HANDLE g_desktopChangedEvent = nullptr;
HANDLE g_notificationStopEvent = nullptr;
HANDLE g_notificationThread = nullptr;
std::mutex g_settingsMutex;
ModSettings g_settings;
BadgeSettings g_badgeSettings;
uint64_t g_badgeSettingsGeneration;
DWORD g_virtualDesktopNotificationCookie = 0;
VirtualDesktopNotificationObject* g_virtualDesktopNotificationObject = nullptr;

using ClockSystemTrayIconDataModel_RefreshIcon_t = void(WINAPI*)(LPVOID, LPVOID);
ClockSystemTrayIconDataModel_RefreshIcon_t
    ClockSystemTrayIconDataModel_RefreshIcon_Original;
ClockSystemTrayIconDataModel_RefreshIcon_t
    ClockSystemTrayIconDataModel2_RefreshIcon_Original;

using DateTimeIconContent_OnApplyTemplate_t = void(WINAPI*)(LPVOID);
DateTimeIconContent_OnApplyTemplate_t
    DateTimeIconContent_OnApplyTemplate_Original;

using BadgeIconContent_get_ViewModel_t = HRESULT(WINAPI*)(LPVOID, LPVOID);
BadgeIconContent_get_ViewModel_t BadgeIconContent_get_ViewModel_Original;

using ClockButton_v_OnDisplayStateChange_t = void(WINAPI*)(LPVOID, bool);
ClockButton_v_OnDisplayStateChange_t ClockButton_v_OnDisplayStateChange_Original;

void RequestTaskbarPlacementUpdate(TaskbarUpdate update = TaskbarUpdate::Render);
void PostTaskbarUpdate(HWND window, TaskbarUpdate update);
bool HasTaskbarOnThread(DWORD threadId);
bool IsVerticalClock(XamlRoot const& root);

const CLSID CLSID_ImmersiveShell = {
    0xc2f03a33,
    0x21f5,
    0x47fa,
    {0xb4, 0xbb, 0x15, 0x63, 0x62, 0xa2, 0xf2, 0x39},
};

const GUID SID_VirtualDesktopNotificationService = {
    0xa501fdec,
    0x4a09,
    0x464c,
    {0xae, 0x4e, 0x1b, 0x9c, 0x21, 0xb8, 0x49, 0x18},
};

const GUID IID_IUnknown_Local = {
    0x00000000,
    0x0000,
    0x0000,
    {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46},
};

const GUID IID_IVirtualDesktopNotificationService = {
    0x0cd45e71,
    0xd927,
    0x4f15,
    {0x8b, 0x0a, 0x8f, 0xef, 0x52, 0x53, 0x37, 0xbf},
};

MIDL_INTERFACE("0CD45E71-D927-4F15-8B0A-8FEF525337BF")
IVirtualDesktopNotificationService : public IUnknown {
   public:
    virtual HRESULT STDMETHODCALLTYPE Register(IUnknown* pNotification,
                                               DWORD* pdwCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE Unregister(DWORD dwCookie) = 0;
};

// Both the service and its cookie belong to the notification worker's STA.
IVirtualDesktopNotificationService* g_virtualDesktopNotificationService = nullptr;

std::wstring ToRomanNumeral(int value) {
    if (value <= 0) {
        return L"?";
    }

    struct RomanPart {
        int value;
        PCWSTR numeral;
    };

    static constexpr RomanPart kRomanParts[] = {
        {1000, L"M"}, {900, L"CM"}, {500, L"D"}, {400, L"CD"}, {100, L"C"},
        {90, L"XC"},  {50, L"L"},   {40, L"XL"}, {10, L"X"},   {9, L"IX"},
        {5, L"V"},    {4, L"IV"},   {1, L"I"},
    };

    std::wstring result;
    for (const auto& part : kRomanParts) {
        while (value >= part.value) {
            result += part.numeral;
            value -= part.value;
        }
    }

    return result;
}

std::wstring ToArabicNumeral(int value) {
    return std::to_wstring(std::max(value, 0));
}

std::wstring BuildPadding(int count) {
    return std::wstring(std::max(count, 0), L' ');
}

bool TryParseColorString(const std::wstring& value,
                         winrt::Windows::UI::Color* color) {
    if (!color) {
        return false;
    }

    const wchar_t* start = value.c_str();
    while (*start && iswspace(*start)) {
        ++start;
    }

    const wchar_t* end = start + wcslen(start);
    while (end > start && iswspace(*(end - 1))) {
        --end;
    }

    if (start == end) {
        return false;
    }

    std::wstring trimmed(start, end);
    if (trimmed.rfind(L"#", 0) == 0) {
        trimmed.erase(0, 1);
    } else if (trimmed.rfind(L"0x", 0) == 0 || trimmed.rfind(L"0X", 0) == 0) {
        trimmed.erase(0, 2);
    }

    if (trimmed.size() != 6 && trimmed.size() != 8) {
        return false;
    }

    if (!std::all_of(trimmed.begin(), trimmed.end(),
                     [](wchar_t ch) { return iswxdigit(ch) != 0; })) {
        return false;
    }

    unsigned long parsed = wcstoul(trimmed.c_str(), nullptr, 16);
    if (trimmed.size() == 6) {
        color->A = 0xFF;
        color->R = static_cast<BYTE>((parsed >> 16) & 0xFF);
        color->G = static_cast<BYTE>((parsed >> 8) & 0xFF);
        color->B = static_cast<BYTE>(parsed & 0xFF);
    } else {
        color->A = static_cast<BYTE>((parsed >> 24) & 0xFF);
        color->R = static_cast<BYTE>((parsed >> 16) & 0xFF);
        color->G = static_cast<BYTE>((parsed >> 8) & 0xFF);
        color->B = static_cast<BYTE>(parsed & 0xFF);
    }

    return true;
}

bool IsAccentColorString(std::wstring_view value) {
    while (!value.empty() && iswspace(value.front())) value.remove_prefix(1);
    while (!value.empty() && iswspace(value.back())) value.remove_suffix(1);
    return value.size() == 6 && _wcsnicmp(value.data(), L"accent", 6) == 0;
}

// The accent shade Windows uses for marks drawn directly on the taskbar.
bool TryGetTaskbarAccentColor(bool dark, winrt::Windows::UI::Color* color) {
    try {
        *color = ViewManagement::UISettings().GetColorValue(
            dark ? ViewManagement::UIColorType::AccentLight2 : ViewManagement::UIColorType::AccentDark1);
        return true;
    } catch (winrt::hresult_error const&) {
        return false;
    }
}

bool TryResolveColorString(const std::wstring& value, bool dark, winrt::Windows::UI::Color* color) {
    if (IsAccentColorString(value)) return TryGetTaskbarAccentColor(dark, color);
    return TryParseColorString(value, color);
}

std::wstring ApplyIndicatorCharacterSpacing(const std::wstring& text, int spacing) {
    spacing = std::max(spacing, 0);
    if (spacing == 0 || text.size() < 2) {
        return text;
    }

    std::wstring gap = BuildPadding(spacing);
    std::wstring result;
    result.reserve(text.size() + (text.size() - 1) * gap.size());

    for (size_t i = 0; i < text.size(); ++i) {
        if (i > 0) {
            result += gap;
        }
        result += text[i];
    }

    return result;
}

std::wstring FormatDesktopNumber(int value, ModSettings const& settings) {
    std::wstring desktopNumber;
    switch (settings.numberingFormat) {
        case NumberingFormat::Arabic:
            desktopNumber = ToArabicNumeral(value);
            break;
        case NumberingFormat::Roman:
        default:
            desktopNumber = ToRomanNumeral(value);
            break;
    }

    return ApplyIndicatorCharacterSpacing(desktopNumber, settings.indicatorCharacterSpacing);
}

// The text around the number in the default desktop name, in the Windows display language.
struct DefaultDesktopName {
    std::wstring prefix = L"Desktop ";
    std::wstring suffix;
};

DefaultDesktopName const& GetDefaultDesktopName() {
    static const DefaultDesktopName result = [] {
        DefaultDesktopName name;
        HMODULE module = LoadLibraryExW(L"twinui.pcshell.dll", nullptr,
                                        LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE |
                                            LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!module) return name;
        // "Desktop %d", the name Task View shows for an unnamed desktop.
        wchar_t buffer[128];
        const int length = LoadStringW(module, 13011, buffer, ARRAYSIZE(buffer));
        FreeLibrary(module);
        const std::wstring_view format(buffer, std::max(length, 0));
        const auto number = format.find(L"%d");
        if (number == format.npos || format.size() == 2) {
            Wh_Log(L"Localized desktop name unavailable");
            return name;
        }
        name.prefix = format.substr(0, number);
        name.suffix = format.substr(number + 2);
        return name;
    }();
    return result;
}

std::wstring FormatTaskViewText(std::wstring_view format, DesktopSnapshot const& snapshot) {
    // Windows may not store any desktops until a second one is created.
    const bool noDesktops = snapshot.desktopIds.empty();
    const int current = noDesktops ? 1 : snapshot.currentDesktopNumber;
    const int count = noDesktops ? 1 : static_cast<int>(snapshot.desktopIds.size());
    if (current < 1 || current > count) return {};

    const auto trim = [](std::wstring_view value) {
        const auto first = value.find_first_not_of(L" \t\r\n");
        return first == value.npos ? std::wstring()
            : std::wstring(value.substr(first, value.find_last_not_of(L" \t\r\n") - first + 1));
    };
    const auto number = std::to_wstring(current);
    std::wstring name;
    if (static_cast<size_t>(current) <= snapshot.desktopNames.size()) name = trim(snapshot.desktopNames[current - 1]);
    const auto& defaultName = GetDefaultDesktopName();
    const auto numberedName = defaultName.prefix + number + defaultName.suffix;
    if (name.empty() || !_wcsicmp(name.c_str(), numberedName.c_str())) {
        // Don't repeat the number when the text already shows it.
        const bool showsNumber = format.find(L"%number%") != format.npos ||
                                 format.find(L"%number_roman%") != format.npos;
        name = showsNumber ? trim(defaultName.prefix + defaultName.suffix) : numberedName;
    }

    const std::pair<std::wstring_view, std::wstring> patterns[] = {
        {L"%name%", name},
        {L"%number%", number},
        {L"%number_roman%", ToRomanNumeral(current)},
        {L"%total%", std::to_wstring(count)},
        {L"%total_roman%", ToRomanNumeral(count)},
        {L"%newline%", L"\n"},
        {L"%n%", L"\n"},
    };
    std::wstring text;
    while (!format.empty()) {
        const auto match = std::ranges::find_if(patterns, [&](const auto& pattern) {
            return format.starts_with(pattern.first);
        });
        if (match != std::end(patterns)) {
            text += match->second;
            format.remove_prefix(match->first.size());
        } else {
            text += format.front();
            format.remove_prefix(1);
        }
    }
    return text;
}

MarkerContent BuildMarkerContent(ModSettings const& settings, int currentDesktopNumber,
                                 int desktopCount, const std::vector<std::wstring>& desktopNames) {
    MarkerContent content;
    if (settings.indicatorMode == IndicatorMode::Markers) {
        const auto gap = BuildPadding(settings.indicatorCharacterSpacing);
        const std::wstring_view symbol = settings.markerSymbol.empty()
            ? std::wstring_view(kDefaultMarkerSymbol) : std::wstring_view(settings.markerSymbol);
        const std::wstring_view inactiveSymbol = settings.inactiveMarkerSymbol.empty()
            ? symbol : std::wstring_view(settings.inactiveMarkerSymbol);
        desktopCount = std::max(desktopCount, 1);
        currentDesktopNumber = std::clamp(currentDesktopNumber, 1, desktopCount);
        for (int i = 1; i <= desktopCount; ++i) {
            if (i > 1 && !gap.empty()) {
                content.text += gap;
                content.markerSegments.push_back({gap});
            }
            const bool active = i == currentDesktopNumber;
            const auto markerSymbol = active ? symbol : inactiveSymbol;
            content.text += markerSymbol;
            content.markerSegments.push_back({
                std::wstring(markerSymbol), active
                    ? IndicatorSegmentStyle::Normal : IndicatorSegmentStyle::Dimmed});
        }
        return content;
    }

    if (settings.indicatorMode == IndicatorMode::DesktopName && currentDesktopNumber > 0 &&
        static_cast<size_t>(currentDesktopNumber) <= desktopNames.size()) {
        content.text = desktopNames[currentDesktopNumber - 1];
    }
    if (content.text.empty()) content.text = FormatDesktopNumber(currentDesktopNumber, settings);
    return content;
}

FontWeight GetConfiguredIndicatorFontWeight() {
    switch (g_settings.indicatorWeight) {
        case IndicatorWeight::Bold:
            return FontWeights::Bold();
        case IndicatorWeight::Normal:
        default:
            return FontWeights::Normal();
    }
}

double GetConfiguredIndicatorFontSize(double baseFontSize) {
    switch (g_settings.indicatorSize) {
        case IndicatorSize::Smaller:
            return baseFontSize * 0.9;
        case IndicatorSize::Larger:
            return baseFontSize * 1.15;
        case IndicatorSize::Custom:
            return g_settings.indicatorFontSize;
        case IndicatorSize::Normal:
        default:
            return baseFontSize;
    }
}

// An empty setting keeps the font inherited from the taskbar text.
void ApplyConfiguredIndicatorFontFamily(Documents::Run const& run) {
    if (!g_settings.fontFamily.empty()) {
        run.FontFamily(Media::FontFamily(winrt::hstring(g_settings.fontFamily)));
    }
}

bool UseTabularNumeralsForIndicator() {
    return g_settings.indicatorMode == IndicatorMode::Number &&
           g_settings.numberingFormat == NumberingFormat::Arabic;
}

NotificationInterfaceConfig GetNotificationInterfaceConfig() {
    if (g_explorerBuildNumber < 22000) {
        return {};
    }

    if (g_explorerBuildNumber < 22483 ||
        (g_explorerBuildNumber == 22621 && g_explorerRevisionNumber < 2215)) {
        return {
            5481970284372180562ll,
            -1679294552252794956ll,
            13,
        };
    }

    if (g_explorerBuildNumber < 22631 ||
        (g_explorerBuildNumber == 22631 && g_explorerRevisionNumber < 3085)) {
        return {
            5123538856297626140ll,
            8491238173783613346ll,
            14,
        };
    }

    return {
        5308375338100058445ll,
        -2401892766147978065ll,
        14,
    };
}

bool IsCurrentNotificationInterface(REFIID riid) {
    auto config = GetNotificationInterfaceConfig();
    if (config.methodCount == 0) {
        return false;
    }

    auto riidParts = reinterpret_cast<const int64_t*>(&riid);
    return riidParts[0] == config.iidPart1 && riidParts[1] == config.iidPart2;
}

void MarkDesktopStateDirty() {
    if (g_unloading) {
        return;
    }

    // A generation keeps notifications arriving during a read from being lost.
    g_desktopChangeGeneration.fetch_add(1);
    if (g_desktopChangedEvent) {
        SetEvent(g_desktopChangedEvent);
    }
}

HRESULT STDMETHODCALLTYPE VirtualDesktopNotification_QueryInterface(
    VirtualDesktopNotificationObject* pThis,
    REFIID riid,
    void** ppvObject) {
    if (!ppvObject) {
        return E_POINTER;
    }

    *ppvObject = nullptr;

    if (InlineIsEqualGUID(riid, IID_IUnknown_Local) ||
        IsCurrentNotificationInterface(riid)) {
        *ppvObject = pThis;
        InterlockedIncrement(&pThis->refCount);
        return S_OK;
    }

    return E_NOINTERFACE;
}

ULONG STDMETHODCALLTYPE
VirtualDesktopNotification_AddRef(VirtualDesktopNotificationObject* pThis) {
    return static_cast<ULONG>(InterlockedIncrement(&pThis->refCount));
}

ULONG STDMETHODCALLTYPE
VirtualDesktopNotification_Release(VirtualDesktopNotificationObject* pThis) {
    LONG refCount = InterlockedDecrement(&pThis->refCount);
    if (refCount == 0) {
        delete[] pThis->vtable;
        delete pThis;
    }

    return static_cast<ULONG>(std::max<LONG>(refCount, 0));
}

HRESULT STDMETHODCALLTYPE VirtualDesktopNotification_StateChanged(
    VirtualDesktopNotificationObject* notification) {
    if (notification->active) {
        MarkDesktopStateDirty();
    }
    return S_OK;
}

VirtualDesktopNotificationObject* CreateVirtualDesktopNotificationObject() {
    auto config = GetNotificationInterfaceConfig();
    if (config.methodCount < 3) {
        return nullptr;
    }

    auto object = new (std::nothrow) VirtualDesktopNotificationObject();
    if (!object) {
        return nullptr;
    }

    object->vtable = new (std::nothrow) void*[config.methodCount];
    if (!object->vtable) {
        delete object;
        return nullptr;
    }

    // The callbacks ignore extra integer and pointer arguments on x64 and ARM64.
    // Every notification marks desktop state dirty for the worker to read.
    for (int i = 3; i < config.methodCount; ++i) {
        object->vtable[i] = reinterpret_cast<void*>(
            &VirtualDesktopNotification_StateChanged);
    }

    object->vtable[0] = reinterpret_cast<void*>(
        &VirtualDesktopNotification_QueryInterface);
    object->vtable[1] = reinterpret_cast<void*>(
        &VirtualDesktopNotification_AddRef);
    object->vtable[2] = reinterpret_cast<void*>(
        &VirtualDesktopNotification_Release);

    return object;
}

std::vector<BYTE> ReadRegistryValue(HKEY root,
                                    const std::wstring& subKey,
                                    const std::wstring& valueName,
                                    DWORD* valueType) {
    DWORD type = 0;
    DWORD size = 0;

    LONG ret = RegGetValueW(root, subKey.c_str(), valueName.c_str(),
                            RRF_RT_ANY, &type, nullptr, &size);
    if (ret != ERROR_SUCCESS || size == 0) {
        return {};
    }

    std::vector<BYTE> buffer(size);
    ret = RegGetValueW(root, subKey.c_str(), valueName.c_str(), RRF_RT_ANY, &type,
                       buffer.data(), &size);
    if (ret != ERROR_SUCCESS) {
        return {};
    }

    buffer.resize(size);
    if (valueType) {
        *valueType = type;
    }

    return buffer;
}

bool ParseGuidValue(const std::vector<BYTE>& buffer, DWORD type, GUID* guid) {
    if (!guid || buffer.empty()) {
        return false;
    }

    if (type == REG_BINARY && buffer.size() >= sizeof(GUID)) {
        memcpy(guid, buffer.data(), sizeof(GUID));
        return true;
    }

    if (type == REG_SZ || type == REG_EXPAND_SZ) {
        const wchar_t* text = reinterpret_cast<const wchar_t*>(buffer.data());
        if (!text || !*text) {
            return false;
        }

        return SUCCEEDED(CLSIDFromString(text, guid));
    }

    return false;
}

constexpr wchar_t kDesktopRegistryPath[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops";

std::wstring GetSessionDesktopRegistryPath() {
    DWORD sessionId = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &sessionId);
    return L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\SessionInfo\\" +
           std::to_wstring(sessionId) + L"\\VirtualDesktops";
}

bool ReadDesktopValuesFromKey(const std::wstring& path,
                              std::vector<GUID>* ids,
                              GUID* current) {
    DWORD type = 0;
    auto buffer =
        ReadRegistryValue(HKEY_CURRENT_USER, path, L"VirtualDesktopIDs", &type);
    if (type != REG_BINARY || buffer.size() < sizeof(GUID) ||
        buffer.size() % sizeof(GUID) != 0) {
        return false;
    }

    std::vector<GUID> list(buffer.size() / sizeof(GUID));
    memcpy(list.data(), buffer.data(), buffer.size());

    buffer = ReadRegistryValue(HKEY_CURRENT_USER, path, L"CurrentVirtualDesktop", &type);
    if (!ParseGuidValue(buffer, type, current)) {
        return false;
    }

    *ids = std::move(list);
    return true;
}

// Reads the ordered desktop IDs and the current desktop from the same key, so
// the two never come from different keys. Windows 11 keeps both in the root
// key; the session key is only used when the root key doesn't hold them.
bool ReadDesktopValues(std::vector<GUID>* ids, GUID* current) {
    return ReadDesktopValuesFromKey(kDesktopRegistryPath, ids, current) ||
           ReadDesktopValuesFromKey(GetSessionDesktopRegistryPath(), ids, current);
}

std::wstring ReadRegistryStringValue(HKEY root,
                                     const std::wstring& subKey,
                                     const std::wstring& valueName) {
    DWORD type = 0;
    auto buffer = ReadRegistryValue(root, subKey, valueName, &type);
    if ((type != REG_SZ && type != REG_EXPAND_SZ) ||
        buffer.size() < sizeof(wchar_t)) {
        return {};
    }

    std::wstring value(reinterpret_cast<const wchar_t*>(buffer.data()),
                       buffer.size() / sizeof(wchar_t));
    while (!value.empty() && value.back() == L'\0') {
        value.pop_back();
    }

    return value;
}

std::wstring GuidToRegistryString(const GUID& guid) {
    wchar_t guidText[39] = {};
    if (StringFromGUID2(guid, guidText, ARRAYSIZE(guidText)) == 0) {
        return {};
    }

    return guidText;
}

std::wstring ReadVirtualDesktopName(const GUID& desktopId) {
    std::wstring desktopIdText = GuidToRegistryString(desktopId);
    if (desktopIdText.empty()) {
        return {};
    }

    const auto desktopSubkey = L"\\Desktops\\" + desktopIdText;

    for (const auto& path : {
             kDesktopRegistryPath + desktopSubkey,
             GetSessionDesktopRegistryPath() + desktopSubkey,
         }) {
        std::wstring name = ReadRegistryStringValue(HKEY_CURRENT_USER, path, L"Name");
        if (!name.empty()) {
            return name;
        }
    }

    return {};
}

bool ReadRegistryDesktopSnapshot(DesktopSnapshot* snapshot) {
    DesktopSnapshot candidate;
    GUID currentGuid{};
    if (!ReadDesktopValues(&candidate.desktopIds, &currentGuid)) {
        return false;
    }

    auto currentDesktop = std::find_if(
        candidate.desktopIds.begin(), candidate.desktopIds.end(),
        [&](const GUID& id) { return InlineIsEqualGUID(id, currentGuid); });
    if (currentDesktop == candidate.desktopIds.end()) {
        // Deletion can leave the current GUID and ordered IDs temporarily out
        // of sync. Keep the previous snapshot rather than guessing desktop 1.
        return false;
    }

    candidate.currentDesktopNumber =
        static_cast<int>(currentDesktop - candidate.desktopIds.begin() + 1);
    candidate.desktopNames.reserve(candidate.desktopIds.size());
    for (const auto& desktopId : candidate.desktopIds) {
        candidate.desktopNames.push_back(ReadVirtualDesktopName(desktopId));
    }

    // The registry values aren't transactional. Reject a read if the list or
    // current GUID changed while collecting names; follow-up checks also catch
    // valid-looking old state that hasn't reached the registry yet.
    std::vector<GUID> verifiedIds;
    GUID verifiedCurrentGuid{};
    if (!ReadDesktopValues(&verifiedIds, &verifiedCurrentGuid) ||
        verifiedIds.size() != candidate.desktopIds.size() ||
        !std::equal(candidate.desktopIds.begin(), candidate.desktopIds.end(),
                    verifiedIds.begin(),
                    [](const GUID& left, const GUID& right) {
                        return InlineIsEqualGUID(left, right);
                    }) ||
        !InlineIsEqualGUID(currentGuid, verifiedCurrentGuid)) {
        return false;
    }

    *snapshot = std::move(candidate);
    return true;
}

bool ReadComDesktopSnapshot(winrt::com_ptr<IUnknown>& cachedManager,
                            DesktopSnapshot* snapshot) {
    // The manager and desktop vtable layouts follow MultiWM's Windows 11
    // profiles. Early builds use a monitor argument and an extra desktop slot.
    constexpr GUID managerService = {
        0xc5e0cdca, 0x7b6e, 0x41b2, {0x9f, 0xc4, 0xd9, 0x39, 0x75, 0xcc, 0x46, 0x7b}};
    constexpr GUID managerIidWithMonitor = {
        0xb2f925b9, 0x5a0f, 0x4d2e, {0x9f, 0x4d, 0x2b, 0x15, 0x07, 0x59, 0x3c, 0x10}};
    constexpr GUID managerIid22H2 = {
        0xa3175f2d, 0x239c, 0x4bd2, {0x8a, 0xa0, 0xee, 0xba, 0x8b, 0x0b, 0x13, 0x8e}};
    constexpr GUID managerIidCurrent = {
        0x53f5ca0b, 0x158f, 0x4124, {0x90, 0x0c, 0x05, 0x71, 0x58, 0x06, 0x0b, 0x27}};
    constexpr GUID desktopIidWithMonitor = {
        0x536d3495, 0xb208, 0x4cc9, {0xae, 0x26, 0xde, 0x81, 0x11, 0x27, 0x5b, 0xf8}};
    constexpr GUID desktopIidCurrent = {
        0x3f07f4be, 0xb107, 0x441a, {0xaf, 0x0f, 0x39, 0xd8, 0x25, 0x29, 0x07, 0x2c}};
    const bool usesMonitor = g_explorerBuildNumber < 22483 ||
        (g_explorerBuildNumber == 22621 && g_explorerRevisionNumber < 2215);
    if (!usesMonitor && g_explorerBuildNumber < 22621) {
        return false;
    }

    // A failed read releases the cached manager so the next read reconnects.
    auto manager = std::move(cachedManager);
    if (!manager) {
        winrt::com_ptr<IServiceProvider> services;
        HRESULT hr = CoCreateInstance(CLSID_ImmersiveShell, nullptr,
                                      CLSCTX_INPROC_SERVER | CLSCTX_LOCAL_SERVER,
                                      IID_PPV_ARGS(services.put()));
        if (FAILED(hr)) {
            return false;
        }

        hr = services->QueryService(managerService,
                                    usesMonitor ? managerIidWithMonitor : managerIidCurrent,
                                    manager.put_void());
        if (FAILED(hr) && !usesMonitor) {
            hr = services->QueryService(managerService, managerIid22H2, manager.put_void());
        }
        if (FAILED(hr)) {
            return false;
        }
    }

    constexpr int kGetCurrentDesktopSlot = 6;
    const int getDesktopsSlot = usesMonitor && g_explorerBuildNumber >= 22449 ? 8 : 7;
    auto managerVtable = *reinterpret_cast<void***>(manager.get());
    auto callManager = [&](int slot, auto out) {
        if (usesMonitor) {
            using Method = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HMONITOR, decltype(out));
            return reinterpret_cast<Method>(managerVtable[slot])(manager.get(), nullptr, out);
        }
        using Method = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, decltype(out));
        return reinterpret_cast<Method>(managerVtable[slot])(manager.get(), out);
    };
    auto getDesktopId = [](IUnknown* desktop, GUID* id) {
        constexpr int kGetIdSlot = 4;
        using GetId = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, GUID*);
        auto vtable = *reinterpret_cast<void***>(desktop);
        return reinterpret_cast<GetId>(vtable[kGetIdSlot])(desktop, id);
    };

    winrt::com_ptr<IUnknown> currentDesktop;
    GUID currentId{};
    winrt::com_ptr<IObjectArray> desktops;
    UINT count = 0;
    if (FAILED(callManager(kGetCurrentDesktopSlot, currentDesktop.put())) || !currentDesktop ||
        FAILED(getDesktopId(currentDesktop.get(), &currentId)) ||
        FAILED(callManager(getDesktopsSlot, desktops.put())) || !desktops ||
        FAILED(desktops->GetCount(&count)) || count == 0) {
        return false;
    }

    DesktopSnapshot candidate;
    candidate.currentDesktopNumber = 0;
    candidate.desktopIds.reserve(count);
    candidate.desktopNames.reserve(count);
    const GUID& desktopIid = usesMonitor ? desktopIidWithMonitor : desktopIidCurrent;
    const int getNameSlot = usesMonitor ? 6 : 5;
    for (UINT index = 0; index < count; ++index) {
        winrt::com_ptr<IUnknown> desktop;
        GUID id{};
        if (FAILED(desktops->GetAt(index, desktopIid, desktop.put_void())) || !desktop ||
            FAILED(getDesktopId(desktop.get(), &id))) {
            return false;
        }

        winrt::hstring name;
        using GetName = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HSTRING*);
        auto vtable = *reinterpret_cast<void***>(desktop.get());
        auto getName = reinterpret_cast<GetName>(vtable[getNameSlot]);
        if (FAILED(getName(desktop.get(), reinterpret_cast<HSTRING*>(winrt::put_abi(name))))) {
            return false;
        }
        candidate.desktopIds.push_back(id);
        candidate.desktopNames.emplace_back(name.c_str(), name.size());
        if (InlineIsEqualGUID(id, currentId)) {
            candidate.currentDesktopNumber = static_cast<int>(index + 1);
        }
    }
    if (candidate.currentDesktopNumber == 0) {
        return false;
    }

    *snapshot = std::move(candidate);
    cachedManager = std::move(manager);
    return true;
}

bool PublishDesktopSnapshot(DesktopSnapshot snapshot, uint64_t generation) {
    bool changed;
    {
        std::lock_guard<std::mutex> lock(g_desktopSnapshotMutex);
        if (g_unloading || generation != g_desktopChangeGeneration.load()) {
            return false;
        }

        changed = snapshot.currentDesktopNumber !=
                      g_desktopSnapshot.currentDesktopNumber ||
                  snapshot.desktopNames != g_desktopSnapshot.desktopNames ||
                  snapshot.desktopIds.size() != g_desktopSnapshot.desktopIds.size() ||
                  !std::equal(snapshot.desktopIds.begin(), snapshot.desktopIds.end(),
                              g_desktopSnapshot.desktopIds.begin(),
                              [](const GUID& left, const GUID& right) {
                                  return InlineIsEqualGUID(left, right);
                              });
        if (changed) {
            g_desktopSnapshot = std::move(snapshot);
        }
    }

    if (changed) {
        RequestTaskbarPlacementUpdate();
    }
    return true;
}


void LoadBadgeSettings() {
    auto readString = [](PCWSTR key) {
        return std::wstring(StringSetting::make(key).get());
    };
    auto readColor = [&](PCWSTR key) -> std::optional<winrt::Windows::UI::Color> {
        winrt::Windows::UI::Color color{};
        if (TryParseColorString(readString(key), &color)) return color;
        return std::nullopt;
    };
    auto displayMode = readString(L"Badge.displayMode");
    auto position = readString(L"Badge.position");
    auto fontFamily = readString(L"Badge.fontFamily");
    auto fontWeight = readString(L"Badge.fontWeight");

    g_badgeSettings = {
        .displayMode = displayMode == L"total" ? BadgeDisplayMode::Total
            : displayMode == L"currentAndTotal" ? BadgeDisplayMode::CurrentAndTotal
                                               : BadgeDisplayMode::Current,
        .shape = readString(L"Badge.shape"),
        .size = std::clamp(Wh_GetIntSetting(L"Badge.size"), 8, 48),
        .borderThickness = std::clamp(Wh_GetIntSetting(L"Badge.borderThickness"), 0, 6),
        .background = readColor(L"Badge.backgroundColor"),
        .border = readColor(L"Badge.borderColor").value_or(winrt::Windows::UI::Color{255, 255, 255, 255}),
        .borderAccent = IsAccentColorString(readString(L"Badge.borderColor")),
        .numberHorizontal = position.ends_with(L"Right") ? HorizontalAlignment::Right
                                                         : HorizontalAlignment::Left,
        .numberVertical = position.starts_with(L"bottom") ? VerticalAlignment::Bottom : VerticalAlignment::Top,
        .numberOffsetX = Wh_GetIntSetting(L"Badge.offsetX"),
        .numberOffsetY = Wh_GetIntSetting(L"Badge.offsetY"),
        .textColor = readColor(L"Badge.textColor"),
        .textAccent = IsAccentColorString(readString(L"Badge.textColor")),
        .fontFamily = fontFamily.empty() ? L"Segoe UI" : std::move(fontFamily),
        .fontSize = std::clamp(Wh_GetIntSetting(L"Badge.fontSize"), 6, 40),
        .fontWeight = fontWeight == L"normal" ? FontWeights::Normal()
            : fontWeight == L"bold" ? FontWeights::Bold() : FontWeights::SemiBold(),
        .maximumNumber = std::max(1, Wh_GetIntSetting(L"Badge.maximumNumber")),
    };
    ++g_badgeSettingsGeneration;
}

void LoadSettings() {
    std::lock_guard lock(g_settingsMutex);
    LoadBadgeSettings();
    const auto buttonWeight = StringSetting::make(L"TaskView.fontWeight");
    g_settings.buttonText = {
        StringSetting::make(L"TaskView.text").get(),
        StringSetting::make(L"TaskView.textColor").get(),
        StringSetting::make(L"TaskView.fontFamily").get(),
        std::clamp(Wh_GetIntSetting(L"TaskView.fontSize"), 6, 28),
        wcscmp(buttonWeight.get(), L"bold") == 0 ? FontWeights::Bold()
            : wcscmp(buttonWeight.get(), L"semiBold") == 0 ? FontWeights::SemiBold() : FontWeights::Normal(),
        std::clamp(Wh_GetIntSetting(L"TaskView.textOffsetX"), -96, 96),
        std::clamp(Wh_GetIntSetting(L"TaskView.textOffsetY"), -96, 96),
    };
    StringSetting indicatorMode = StringSetting::make(L"Markers.indicatorMode");
    if (wcscmp(indicatorMode.get(), L"number") == 0) {
        g_settings.indicatorMode = IndicatorMode::Number;
    } else if (wcscmp(indicatorMode.get(), L"desktopName") == 0) {
        g_settings.indicatorMode = IndicatorMode::DesktopName;
    } else {
        g_settings.indicatorMode = IndicatorMode::Markers;
    }

    StringSetting markerSymbol = StringSetting::make(L"Markers.markerSymbol");
    g_settings.markerSymbol = markerSymbol.get();
    if (g_settings.markerSymbol.empty()) {
        g_settings.markerSymbol = kDefaultMarkerSymbol;
    }

    StringSetting inactiveMarkerSymbol = StringSetting::make(L"Markers.inactiveMarkerSymbol");
    g_settings.inactiveMarkerSymbol = inactiveMarkerSymbol.get();

    StringSetting activeIndicatorColor = StringSetting::make(L"Markers.activeIndicatorColor");
    g_settings.activeIndicatorColor = activeIndicatorColor.get();

    StringSetting inactiveMarkerColor = StringSetting::make(L"Markers.inactiveMarkerColor");
    g_settings.inactiveMarkerColor = inactiveMarkerColor.get();

    StringSetting fontFamily = StringSetting::make(L"Markers.fontFamily");
    g_settings.fontFamily = fontFamily.get();

    g_settings.minimumCount = std::max(1, Wh_GetIntSetting(L"minimumCount"));

    StringSetting numberingFormat = StringSetting::make(L"Markers.numberingFormat");
    if (wcscmp(numberingFormat.get(), L"arabic") == 0) {
        g_settings.numberingFormat = NumberingFormat::Arabic;
    } else {
        g_settings.numberingFormat = NumberingFormat::Roman;
    }

    StringSetting indicatorWeight = StringSetting::make(L"Markers.indicatorWeight");
    if (wcscmp(indicatorWeight.get(), L"normal") == 0) {
        g_settings.indicatorWeight = IndicatorWeight::Normal;
    } else {
        g_settings.indicatorWeight = IndicatorWeight::Bold;
    }

    StringSetting indicatorSize = StringSetting::make(L"Markers.indicatorSize");
    if (wcscmp(indicatorSize.get(), L"smaller") == 0) {
        g_settings.indicatorSize = IndicatorSize::Smaller;
    } else if (wcscmp(indicatorSize.get(), L"larger") == 0) {
        g_settings.indicatorSize = IndicatorSize::Larger;
    } else if (wcscmp(indicatorSize.get(), L"custom") == 0) {
        g_settings.indicatorSize = IndicatorSize::Custom;
    } else {
        g_settings.indicatorSize = IndicatorSize::Normal;
    }
    g_settings.indicatorFontSize = std::clamp(Wh_GetIntSetting(L"Markers.indicatorFontSize"), 6, 28);

    g_settings.padding = {
        std::clamp(Wh_GetIntSetting(L"Markers.nearPadding"), -96, 96),
        std::clamp(Wh_GetIntSetting(L"Markers.farPadding"), -96, 96),
    };
    g_settings.markerOffsetY = std::clamp(Wh_GetIntSetting(L"Markers.verticalOffset"), -20, 20);
    g_settings.indicatorCharacterSpacing =
        std::max(0, Wh_GetIntSetting(L"Markers.indicatorCharacterSpacing"));
    g_settings.inactiveMarkerOpacity =
        std::clamp(Wh_GetIntSetting(L"Markers.inactiveMarkerOpacity"), 0, 100);
    const int pollInterval = Wh_GetIntSetting(L"Compatibility.pollIntervalMs");
    g_pollIntervalMs.store(pollInterval > 0 ? std::clamp(pollInterval, 16, 2000) : 100);
    g_desktopChangeDebounceMs.store(
        std::clamp(Wh_GetIntSetting(L"Compatibility.desktopChangeDebounceMs"), 0, 1000));
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE module, UINT* length) {
    void* fixedFileInfo = nullptr;
    UINT fixedFileInfoLength = 0;

    HRSRC versionResource =
        FindResourceW(module, MAKEINTRESOURCEW(VS_VERSION_INFO), RT_VERSION);
    if (versionResource) {
        HGLOBAL loadedResource = LoadResource(module, versionResource);
        if (loadedResource) {
            void* lockedResource = LockResource(loadedResource);
            if (lockedResource &&
                (!VerQueryValueW(lockedResource, L"\\", &fixedFileInfo,
                                 &fixedFileInfoLength) ||
                 fixedFileInfoLength == 0)) {
                fixedFileInfo = nullptr;
                fixedFileInfoLength = 0;
            }
        }
    }

    if (length) {
        *length = fixedFileInfoLength;
    }

    return static_cast<VS_FIXEDFILEINFO*>(fixedFileInfo);
}

WinVersion GetExplorerVersion() {
    VS_FIXEDFILEINFO* fixedFileInfo = GetModuleVersionInfo(nullptr, nullptr);
    if (!fixedFileInfo) {
        return WinVersion::Unsupported;
    }

    WORD major = HIWORD(fixedFileInfo->dwFileVersionMS);
    WORD build = HIWORD(fixedFileInfo->dwFileVersionLS);
    WORD revision = LOWORD(fixedFileInfo->dwFileVersionLS);

    g_explorerBuildNumber = build;
    g_explorerRevisionNumber = revision;

    if (major != 10) {
        return WinVersion::Unsupported;
    }

    if (build < 22000) {
        return WinVersion::Win10;
    }

    if (build == 22000) {
        return WinVersion::Win11;
    }

    if (build < 26100) {
        return WinVersion::Win11_22H2;
    }

    return WinVersion::Win11_24H2;
}

bool RegisterVirtualDesktopNotificationsOnCurrentThread() {
    if (g_virtualDesktopNotificationsRegistered) {
        return true;
    }

    auto config = GetNotificationInterfaceConfig();
    if (config.methodCount == 0) {
        Wh_Log(L"Virtual desktop notifications unavailable for Explorer build %u.%u",
               g_explorerBuildNumber, g_explorerRevisionNumber);
        return false;
    }

    IServiceProvider* serviceProvider = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_ImmersiveShell, nullptr,
                                  CLSCTX_INPROC_SERVER | CLSCTX_LOCAL_SERVER,
                                  IID_PPV_ARGS(&serviceProvider));
    if (FAILED(hr)) {
        Wh_Log(L"Virtual desktop notification registration failed at CoCreateInstance: hr=0x%08X",
               hr);
        return false;
    }

    IVirtualDesktopNotificationService* notificationService = nullptr;
    hr = serviceProvider->QueryService(SID_VirtualDesktopNotificationService,
                                       IID_IVirtualDesktopNotificationService,
                                       reinterpret_cast<void**>(&notificationService));
    serviceProvider->Release();
    if (FAILED(hr)) {
        Wh_Log(L"Virtual desktop notification registration failed at QueryService: hr=0x%08X",
               hr);
        return false;
    }

    auto notificationObject = CreateVirtualDesktopNotificationObject();
    if (!notificationObject) {
        Wh_Log(L"Virtual desktop notification registration failed: couldn't create notification object");
        notificationService->Release();
        return false;
    }

    DWORD cookie = 0;
    hr = notificationService->Register(reinterpret_cast<IUnknown*>(notificationObject),
                                       &cookie);
    if (FAILED(hr)) {
        notificationService->Release();
        Wh_Log(L"Virtual desktop notification registration failed at Register: hr=0x%08X, cookie=%lu",
               hr, cookie);
        VirtualDesktopNotification_Release(notificationObject);
        return false;
    }

    g_virtualDesktopNotificationService = notificationService;
    g_virtualDesktopNotificationObject = notificationObject;
    g_virtualDesktopNotificationCookie = cookie;
    g_virtualDesktopNotificationsRegistered = true;
    MarkDesktopStateDirty();
    return true;
}

void UnregisterVirtualDesktopNotificationsOnCurrentThread() {
    auto notification = g_virtualDesktopNotificationObject;
    notification->active = false;
    HRESULT hr = g_virtualDesktopNotificationService->Unregister(
        g_virtualDesktopNotificationCookie);
    if (FAILED(hr)) {
        Wh_Log(L"Virtual desktop notification unregister failed: 0x%08X", hr);
        CoDisconnectObject(reinterpret_cast<IUnknown*>(notification), 0);
    }
    g_virtualDesktopNotificationService->Release();
    g_virtualDesktopNotificationService = nullptr;
    VirtualDesktopNotification_Release(notification);
    g_virtualDesktopNotificationObject = nullptr;
    g_virtualDesktopNotificationCookie = 0;
    g_virtualDesktopNotificationsRegistered = false;
}

class DesktopReconciliationSchedule {
public:
    DesktopReconciliationSchedule(ULONGLONG now, uint64_t generation, bool polling)
        : polling(polling), observedGeneration(generation), nextReadAt(now),
          settleUntil(polling ? 0 : now + kSettleWindowMs) {}

    std::optional<uint64_t> ReadDue(ULONGLONG now, uint64_t generation,
                                    ULONGLONG debounceMs, int pollInterval) {
        if (generation != observedGeneration) {
            observedGeneration = generation;
            if (!debouncePending) burstStartedAt = now;
            // Keep continuous bursts from postponing updates indefinitely.
            nextReadAt = std::min(now + debounceMs,
                                  burstStartedAt + std::max<ULONGLONG>(debounceMs, 250));
            settleUntil = polling ? 0 : now + debounceMs + kSettleWindowMs;
            debouncePending = true;
        }
        if (pollInterval != previousPollInterval) {
            previousPollInterval = pollInterval;
            nextPollAt = pollInterval > 0 ? now + pollInterval : 0;
        }
        if (nextPollAt && now >= nextPollAt) {
            if (!nextReadAt) nextReadAt = now;
            nextPollAt = now + pollInterval;
        }
        if (nextReadAt && now >= nextReadAt) return observedGeneration;
        return std::nullopt;
    }

    bool ReadFinished(ULONGLONG now) {
        debouncePending = false;
        nextReadAt = now < settleUntil ? std::min(now + kFollowUpIntervalMs, settleUntil) : 0;
        return nextReadAt != 0;
    }

    ULONGLONG NextWakeAt() const {
        constexpr auto noDeadline = std::numeric_limits<ULONGLONG>::max();
        return std::min(nextReadAt ? nextReadAt : noDeadline, nextPollAt ? nextPollAt : noDeadline);
    }

private:
    static constexpr ULONGLONG kFollowUpIntervalMs = 100;
    static constexpr ULONGLONG kSettleWindowMs = 1000;
    const bool polling;
    uint64_t observedGeneration;
    ULONGLONG nextReadAt;
    ULONGLONG settleUntil;
    ULONGLONG burstStartedAt = 0;
    ULONGLONG nextPollAt = 0;
    int previousPollInterval = -1;
    bool debouncePending = false;
};

DWORD WINAPI VirtualDesktopNotificationThreadProc(LPVOID) {
    const auto mode = g_desktopDetectionMode;
    const bool polling = mode == DesktopDetectionMode::RegistryPolling;
    HRESULT initHr = E_NOTIMPL;
    if (mode == DesktopDetectionMode::Com) {
        initHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        if (SUCCEEDED(initHr)) {
            RegisterVirtualDesktopNotificationsOnCurrentThread();
        } else {
            Wh_Log(L"Virtual desktop notification thread failed to initialize COM: hr=0x%08X",
                   initHr);
        }
    }

    {
        struct RegistryWatch {
            std::wstring path;
            winrt::handle event;
            HKEY key = nullptr;
            bool watchingParent = false;

            void CloseKey() {
                if (key) {
                    RegCloseKey(key);
                    key = nullptr;
                    ResetEvent(event.get());
                }
            }

            ~RegistryWatch() {
                CloseKey();
            }
        };
        auto armRegistryWatch = [](RegistryWatch& watch) {
            constexpr DWORD kDesktopChangeFilter =
                REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET;
            if (watch.key && !watch.watchingParent &&
                RegNotifyChangeKeyValue(watch.key, TRUE, kDesktopChangeFilter,
                                        watch.event.get(), TRUE) == ERROR_SUCCESS) {
                return true;
            }

            // Watch the nearest existing parent for creation when a key is absent.
            watch.CloseKey();
            auto path = watch.path;
            constexpr std::wstring_view kExplorerRegistryPath =
                L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer";
            while (path.size() >= kExplorerRegistryPath.size()) {
                const auto status = RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(),
                                                  0, KEY_NOTIFY, &watch.key);
                if (status == ERROR_SUCCESS) {
                    watch.watchingParent = path != watch.path;
                    const DWORD filter = watch.watchingParent ? REG_NOTIFY_CHANGE_NAME
                                                              : kDesktopChangeFilter;
                    if (RegNotifyChangeKeyValue(watch.key, TRUE, filter,
                                                watch.event.get(), TRUE) == ERROR_SUCCESS) {
                        // A missing key may have appeared before the parent watch was armed.
                        HKEY desktopKey = nullptr;
                        if (!watch.watchingParent ||
                            RegOpenKeyExW(HKEY_CURRENT_USER, watch.path.c_str(), 0,
                                          KEY_NOTIFY, &desktopKey) != ERROR_SUCCESS) {
                            return true;
                        }
                        watch.CloseKey();
                        watch.key = desktopKey;
                        watch.watchingParent = false;
                        if (RegNotifyChangeKeyValue(watch.key, TRUE, kDesktopChangeFilter,
                                                    watch.event.get(), TRUE) == ERROR_SUCCESS) {
                            return true;
                        }
                    }
                    watch.CloseKey();
                    break;
                }
                if (status != ERROR_FILE_NOT_FOUND && status != ERROR_PATH_NOT_FOUND) {
                    break;
                }
                path.resize(path.find_last_of(L'\\'));
            }
            return false;
        };

        winrt::com_ptr<IUnknown> comDesktopManager;
        RegistryWatch watches[2];
        HANDLE waitEvents[4] = {g_notificationStopEvent, g_desktopChangedEvent};
        RegistryWatch* watchesByEvent[ARRAYSIZE(waitEvents)] = {};
        DWORD waitEventCount = 2;
        if (mode == DesktopDetectionMode::RegistryNotification) {
            watches[0].path = kDesktopRegistryPath;
            watches[1].path = GetSessionDesktopRegistryPath();
            for (auto& watch : watches) {
                watch.event.attach(CreateEventW(nullptr, FALSE, FALSE, nullptr));
                if (!watch.event) {
                    Wh_Log(L"Couldn't create registry notification event for %s", watch.path.c_str());
                    continue;
                }
                waitEvents[waitEventCount] = watch.event.get();
                watchesByEvent[waitEventCount++] = &watch;
            }
        }

        const auto startedAt = GetTickCount64();
        DesktopReconciliationSchedule reconciliation(startedAt, g_desktopChangeGeneration.load(), polling);
        ULONGLONG nextRegistryRetryAt = startedAt;
        ULONGLONG nextRegistrationAt = startedAt + 1000;
        bool stopping = false;

        while (!stopping && !g_unloading) {
            ULONGLONG now = GetTickCount64();
            if (SUCCEEDED(initHr) && !g_virtualDesktopNotificationsRegistered &&
                now >= nextRegistrationAt) {
                RegisterVirtualDesktopNotificationsOnCurrentThread();
                now = GetTickCount64();
                nextRegistrationAt = now + 1000;
            }

            if (mode == DesktopDetectionMode::RegistryNotification &&
                nextRegistryRetryAt && now >= nextRegistryRetryAt) {
                nextRegistryRetryAt = 0;
                for (auto& watch : watches) {
                    if (watch.event && !watch.key) {
                        if (armRegistryWatch(watch)) {
                            MarkDesktopStateDirty();
                        } else {
                            nextRegistryRetryAt = now + 1000;
                        }
                    }
                }
            }

            auto generation = reconciliation.ReadDue(now, g_desktopChangeGeneration.load(),
                polling ? 0 : g_desktopChangeDebounceMs.load(),
                polling ? g_pollIntervalMs.load() : 0);
            if (generation) {
                DesktopSnapshot snapshot;
                bool valid = mode == DesktopDetectionMode::Com
                    ? SUCCEEDED(initHr) && ReadComDesktopSnapshot(comDesktopManager, &snapshot)
                    : ReadRegistryDesktopSnapshot(&snapshot);
                if (valid) {
                    valid = PublishDesktopSnapshot(std::move(snapshot), *generation);
                }
                now = GetTickCount64();
                const bool followUpScheduled = reconciliation.ReadFinished(now);
                if (!valid && !followUpScheduled && !g_unloading &&
                    *generation == g_desktopChangeGeneration.load()) {
                    Wh_Log(L"Desktop state did not settle; keeping the last valid indicator");
                }
                // Recheck the generation before waiting. An event received
                // during reconciliation starts a fresh debounce on this pass.
                if (*generation != g_desktopChangeGeneration.load()) {
                    continue;
                }
            }

            ULONGLONG nextWakeAt = reconciliation.NextWakeAt();
            if (SUCCEEDED(initHr) && !g_virtualDesktopNotificationsRegistered) {
                nextWakeAt = std::min(nextWakeAt, nextRegistrationAt);
            }
            if (mode == DesktopDetectionMode::RegistryNotification && nextRegistryRetryAt) {
                nextWakeAt = std::min(nextWakeAt, nextRegistryRetryAt);
            }
            DWORD waitTimeout = INFINITE;
            if (nextWakeAt != std::numeric_limits<ULONGLONG>::max()) {
                waitTimeout = static_cast<DWORD>(std::min<ULONGLONG>(
                    nextWakeAt > now ? nextWakeAt - now : 0, INFINITE - 1));
            }

            const DWORD waitResult = MsgWaitForMultipleObjectsEx(
                waitEventCount, waitEvents, waitTimeout, QS_ALLINPUT,
                MWMO_INPUTAVAILABLE);
            if (waitResult == WAIT_OBJECT_0) {
                stopping = true;
            } else if (waitResult == WAIT_OBJECT_0 + waitEventCount) {
                MSG msg;
                // Bound message draining so a busy queue can't starve the
                // reconciliation deadline or unload request.
                for (int i = 0; i < 64 &&
                     PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++i) {
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
            } else if (waitResult >= WAIT_OBJECT_0 + 2 &&
                       waitResult < WAIT_OBJECT_0 + waitEventCount) {
                auto& watch = *watchesByEvent[waitResult - WAIT_OBJECT_0];
                if (!armRegistryWatch(watch)) {
                    nextRegistryRetryAt = GetTickCount64() + 1000;
                }
                MarkDesktopStateDirty();
            } else if (waitResult != WAIT_OBJECT_0 + 1 && waitResult != WAIT_TIMEOUT) {
                Wh_Log(L"Virtual desktop notification thread wait returned unexpectedly: %lu",
                       waitResult);
                stopping = true;
            }
        }
    }

    if (g_virtualDesktopNotificationsRegistered) {
        UnregisterVirtualDesktopNotificationsOnCurrentThread();
    }

    if (SUCCEEDED(initHr)) {
        CoUninitialize();
    }
    return 0;
}

bool EnsureVirtualDesktopNotificationThread() {
    if (g_notificationThread &&
        WaitForSingleObject(g_notificationThread, 0) == WAIT_OBJECT_0) {
        CloseHandle(g_notificationThread);
        g_notificationThread = nullptr;


        if (g_notificationStopEvent) {
            CloseHandle(g_notificationStopEvent);
            g_notificationStopEvent = nullptr;
        }
        if (g_desktopChangedEvent) {
            CloseHandle(g_desktopChangedEvent);
            g_desktopChangedEvent = nullptr;
        }
    }

    if (g_notificationThread) {
        return true;
    }

    g_notificationStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_notificationStopEvent) {
        Wh_Log(L"Failed to create virtual desktop notification stop event");
        return false;
    }

    g_desktopChangedEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_desktopChangedEvent) {
        Wh_Log(L"Failed to create desktop reconciliation event");
        CloseHandle(g_notificationStopEvent);
        g_notificationStopEvent = nullptr;
        return false;
    }

    g_notificationThread = CreateThread(nullptr, 0,
                                        VirtualDesktopNotificationThreadProc,
                                        nullptr, 0, nullptr);
    if (!g_notificationThread) {
        Wh_Log(L"Failed to create virtual desktop notification thread");
        CloseHandle(g_desktopChangedEvent);
        g_desktopChangedEvent = nullptr;
        CloseHandle(g_notificationStopEvent);
        g_notificationStopEvent = nullptr;
        return false;
    }

    return true;
}

void StopVirtualDesktopNotificationThread() {
    if (g_notificationStopEvent) {
        SetEvent(g_notificationStopEvent);
    }

    if (g_notificationThread) {
        // The worker must finish before its event handles or mod code go away.
        WaitForSingleObject(g_notificationThread, INFINITE);
        CloseHandle(g_notificationThread);
        g_notificationThread = nullptr;
    }

    if (g_notificationStopEvent) {
        CloseHandle(g_notificationStopEvent);
        g_notificationStopEvent = nullptr;
    }
    if (g_desktopChangedEvent) {
        CloseHandle(g_desktopChangedEvent);
        g_desktopChangedEvent = nullptr;
    }
}

FrameworkElement FindDescendantByName(const DependencyObject& parent,
                                      const winrt::hstring& name) {
    auto frameworkElement = parent.try_as<FrameworkElement>();
    if (frameworkElement && frameworkElement.Name() == name) {
        return frameworkElement;
    }

    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < childrenCount; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i);
        auto result = FindDescendantByName(child, name);
        if (result) {
            return result;
        }
    }

    return nullptr;
}

bool TryGetClockTextBlocks(FrameworkElement root,
                           Controls::TextBlock* dateTextBlock,
                           Controls::TextBlock* timeTextBlock) {
    if (!dateTextBlock || !timeTextBlock) {
        return false;
    }

    *dateTextBlock = FindDescendantByName(root, L"DateInnerTextBlock")
                         .try_as<Controls::TextBlock>();
    *timeTextBlock = FindDescendantByName(root, L"TimeInnerTextBlock")
                         .try_as<Controls::TextBlock>();

    return static_cast<bool>(*dateTextBlock || *timeTextBlock);
}

Controls::Grid TryGetClockContainerGrid(FrameworkElement const& root, Controls::TextBlock const& source) {
    if (auto grid = FindDescendantByName(root, L"ContainerGrid").try_as<Controls::Grid>()) return grid;

    for (auto parent = Media::VisualTreeHelper::GetParent(source); parent && parent != root;
         parent = Media::VisualTreeHelper::GetParent(parent)) {
        if (auto grid = parent.try_as<Controls::Grid>()) return grid;
    }
    return root.try_as<Controls::Grid>();
}

Controls::StackPanel TryGetClockStackPanel(Controls::Grid containerGrid) {
    if (!containerGrid) {
        return nullptr;
    }

    for (const auto& child : containerGrid.Children()) {
        auto stackPanel = child.try_as<Controls::StackPanel>();
        if (stackPanel) {
            return stackPanel;
        }
    }

    return nullptr;
}

ClockEntryPtr AddOrGetClockEntry(Controls::TextBlock dateTextBlock,
                                 Controls::TextBlock timeTextBlock) {
    const auto currentThread = GetCurrentThreadId();
    auto sameBlock = [&](const ClockEntryPtr& entry) {
        if (entry->threadId != currentThread) return false;
        auto existingDate = entry->dateTextBlock.get();
        auto existingTime = entry->timeTextBlock.get();
        return (existingDate && dateTextBlock && existingDate == dateTextBlock) ||
               (existingTime && timeTextBlock && existingTime == timeTextBlock);
    };

    std::lock_guard<std::mutex> lock(g_clockEntriesMutex);

    g_clockEntries.erase(
        std::remove_if(g_clockEntries.begin(), g_clockEntries.end(),
                       [&](const ClockEntryPtr& entry) {
                           return entry->threadId == currentThread &&
                                  !entry->dateTextBlock.get() &&
                                  !entry->timeTextBlock.get() &&
                                  !entry->separateIndicator;
                       }),
        g_clockEntries.end());

    auto it = std::find_if(g_clockEntries.begin(), g_clockEntries.end(), sameBlock);
    if (it != g_clockEntries.end()) {
        (*it)->dateTextBlock = dateTextBlock;
        (*it)->timeTextBlock = timeTextBlock;
        return *it;
    }

    auto entry = std::make_shared<ClockEntry>();
    entry->dateTextBlock = dateTextBlock;
    entry->timeTextBlock = timeTextBlock;
    g_clockEntries.push_back(entry);
    return entry;
}

std::vector<ClockEntryPtr> GetClockEntriesOnCurrentThread() {
    std::lock_guard lock(g_clockEntriesMutex);
    std::vector<ClockEntryPtr> entries;
    const auto currentThread = GetCurrentThreadId();
    for (const auto& entry : g_clockEntries) {
        if (entry->threadId == currentThread) entries.push_back(entry);
    }
    return entries;
}

double MeasureSingleRunTextWidth(const Controls::TextBlock& source,
                                 const std::wstring& text,
                                 FontWeight fontWeight) {
    Controls::TextBlock measureBlock;
    measureBlock.FontFamily(source.FontFamily());
    measureBlock.FontSize(source.FontSize());
    measureBlock.FontStretch(source.FontStretch());
    measureBlock.FontStyle(source.FontStyle());
    measureBlock.FontWeight(source.FontWeight());
    measureBlock.CharacterSpacing(source.CharacterSpacing());
    measureBlock.IsTextScaleFactorEnabled(source.IsTextScaleFactorEnabled());
    measureBlock.TextWrapping(TextWrapping::NoWrap);

    auto inlines = measureBlock.Inlines();
    inlines.Clear();

    Documents::Run run;
    run.Text(winrt::hstring(text));
    run.FontWeight(fontWeight);
    run.FontSize(GetConfiguredIndicatorFontSize(source.FontSize()));
    ApplyConfiguredIndicatorFontFamily(run);
    if (UseTabularNumeralsForIndicator()) {
        Documents::Typography::SetNumeralAlignment(
            run, FontNumeralAlignment::Tabular);
    }
    inlines.Append(run);

    measureBlock.Measure(winrt::Windows::Foundation::Size{
        std::numeric_limits<float>::infinity(),
        std::numeric_limits<float>::infinity(),
    });
    return measureBlock.DesiredSize().Width;
}

IndicatorLayout BuildIndicatorLayout(const Controls::TextBlock& source,
                                      MarkerContent const& content) {
    IndicatorLayout layout;
    layout.labelWidth = MeasureSingleRunTextWidth(source, content.text, GetConfiguredIndicatorFontWeight());
    layout.suffixSegments = content.markerSegments;
    if (layout.suffixSegments.empty() && !content.text.empty()) {
        layout.suffixSegments.push_back({content.text});
    }
    return layout;
}

Media::Brush CreateConfiguredIndicatorBrush(const std::wstring& colorValue, bool dark) {
    winrt::Windows::UI::Color color{};
    if (!TryResolveColorString(colorValue, dark, &color)) {
        return nullptr;
    }

    return Media::SolidColorBrush(color);
}

Media::Brush CreateDimmedIndicatorBrush(Controls::TextBlock targetTextBlock) {
    winrt::Windows::UI::Color color{255, 255, 255, 255};

    // An accent inactive color is dimmed like the inherited text color; hex colors are used as typed.
    const bool accent = IsAccentColorString(g_settings.inactiveMarkerColor) &&
        TryGetTaskbarAccentColor(targetTextBlock.ActualTheme() == ElementTheme::Dark, &color);
    if (!accent) {
        if (TryParseColorString(g_settings.inactiveMarkerColor, &color)) {
            return Media::SolidColorBrush(color);
        }

        auto solidBrush = targetTextBlock.Foreground().try_as<Media::SolidColorBrush>();
        if (solidBrush) {
            color = solidBrush.Color();
        }
    }

    color.A = static_cast<BYTE>((color.A * std::clamp(
        g_settings.inactiveMarkerOpacity, 0, 100)) / 100);

    return Media::SolidColorBrush(color);
}

void SetIndicatorTextBlockContent(Controls::TextBlock targetTextBlock,
                                  const IndicatorLayout& layout, double fontScale = 1) {
    auto inlines = targetTextBlock.Inlines();
    inlines.Clear();

    const auto indicatorBrush = CreateConfiguredIndicatorBrush(
        g_settings.activeIndicatorColor, targetTextBlock.ActualTheme() == ElementTheme::Dark);
    const auto dimmedBrush = CreateDimmedIndicatorBrush(targetTextBlock);
    const auto fontWeight = GetConfiguredIndicatorFontWeight();
    const auto fontSize = GetConfiguredIndicatorFontSize(targetTextBlock.FontSize()) * fontScale;
    const bool useTabularNumerals = UseTabularNumeralsForIndicator();

    for (const auto& segment : layout.suffixSegments) {
        if (segment.text.empty()) continue;
        Documents::Run run;
        run.Text(winrt::hstring(segment.text));
        run.FontWeight(fontWeight);
        run.FontSize(fontSize);
        ApplyConfiguredIndicatorFontFamily(run);
        if (useTabularNumerals) {
            Documents::Typography::SetNumeralAlignment(run, FontNumeralAlignment::Tabular);
        }
        const auto& brush = segment.style == IndicatorSegmentStyle::Dimmed ? dimmedBrush : indicatorBrush;
        if (brush) run.Foreground(brush);
        inlines.Append(run);
    }
}

winrt::Windows::Foundation::Size LayoutVerticalMarkerText(Controls::TextBlock const& text,
                                                          IndicatorLayout const& layout,
                                                          double availableWidth) {
    const auto unconstrained = std::numeric_limits<float>::infinity();
    const bool rotate = g_settings.indicatorMode == IndicatorMode::Markers;
    const bool hasWidth = std::isfinite(availableWidth) && availableWidth > 0;
    const double fontSize = GetConfiguredIndicatorFontSize(text.FontSize());
    const double inset = hasWidth ? std::min(availableWidth / 8, fontSize / 3) : 0;
    const double innerWidth = hasWidth ? availableWidth - 2 * inset : unconstrained;
    const double naturalWidth = std::max(1.0, std::ceil(layout.labelWidth));
    const double textWidth = rotate ? naturalWidth : std::min(naturalWidth, innerWidth);
    const double fit = textWidth / naturalWidth;
    // Keep longer labels at the configured size and let them wrap inside the inset.
    const double fontScale = fit >= 0.85 ? fit : 1;

    text.TextWrapping(rotate ? TextWrapping::NoWrap : TextWrapping::Wrap);
    SetIndicatorTextBlockContent(text, layout, fontScale);
    text.Width(textWidth);
    text.Measure({static_cast<float>(textWidth), unconstrained});
    const double textHeight = std::max<double>(1, std::ceil(text.DesiredSize().Height));

    if (rotate) {
        const double scale = std::min(1.0, innerWidth / textHeight);
        const double rotatedWidth = textHeight * scale;
        Media::CompositeTransform transform;
        transform.ScaleX(scale);
        transform.ScaleY(scale);
        transform.Rotation(90);
        text.RenderTransform(transform);
        Controls::Canvas::SetLeft(text, inset + rotatedWidth);
        return {static_cast<float>(rotatedWidth + 2 * inset), static_cast<float>(textWidth * scale)};
    }

    text.ClearValue(UIElement::RenderTransformProperty());
    Controls::Canvas::SetLeft(text, inset);
    return {static_cast<float>(textWidth + 2 * inset), static_cast<float>(textHeight)};
}

double PanelContentWidth(Controls::Panel const& panel) {
    const double width = panel.ActualWidth();
    if (width <= 0) return 0;

    Thickness padding{};
    Thickness border{};
    if (auto grid = panel.try_as<Controls::Grid>()) {
        padding = grid.Padding();
        border = grid.BorderThickness();
    } else if (auto stack = panel.try_as<Controls::StackPanel>()) {
        padding = stack.Padding();
        border = stack.BorderThickness();
    }
    return std::max(1.0, width - padding.Left - padding.Right - border.Left - border.Right);
}

void RenderDesktopBadge(const Controls::Border& badge,
                        BadgeVisualState& state,
                        int activeDesktop,
                        int desktopCount,
                        const Controls::Canvas& overlay,
                        double maxWidth) {
    // The callers hold the settings mutex and run on the taskbar thread.
    const auto& settings = g_badgeSettings;
    if (desktopCount < g_settings.minimumCount) {
        if (badge.Visibility() != Visibility::Collapsed) {
            badge.Visibility(Visibility::Collapsed);
        }
        return;
    }

    const bool settingsChanged = state.settingsGeneration != g_badgeSettingsGeneration;
    bool sizeChanged = settingsChanged || badge.Visibility() != Visibility::Visible;
    if (badge.Visibility() != Visibility::Visible) {
        badge.Visibility(Visibility::Visible);
    }
    if (settingsChanged) {
        const double radius = settings.shape == L"circle" ? settings.size / 2.0
            : settings.shape == L"square" ? 0 : settings.size / 4.0;
        const double thickness = settings.borderThickness;
        badge.MinHeight(settings.size);
        badge.MinWidth(settings.size);
        badge.Padding(Thickness{2, 0, 2, 0});
        badge.CornerRadius(CornerRadius{radius, radius, radius, radius});
        if (thickness <= 0) badge.BorderBrush(nullptr);
        badge.BorderThickness(Thickness{thickness, thickness, thickness, thickness});

        Controls::TextBlock text;
        text.FontFamily(Media::FontFamily(settings.fontFamily));
        text.FontSize(settings.fontSize);
        text.FontWeight(settings.fontWeight);
        text.TextAlignment(TextAlignment::Center);
        text.VerticalAlignment(VerticalAlignment::Center);
        text.Margin(Thickness{0, -2, 0, 0});
        badge.Child(text);
        overlay.HorizontalAlignment(settings.numberHorizontal);
        overlay.VerticalAlignment(settings.numberVertical);
        state.settingsGeneration = g_badgeSettingsGeneration;
    }

    auto text = badge.Child().as<Controls::TextBlock>();
    if (settingsChanged || !settings.background || !settings.textColor || settings.borderAccent) {
        using winrt::Windows::UI::Color;
        const bool dark = badge.ActualTheme() == ElementTheme::Dark;
        auto background = settings.background.value_or(Color{255, 2, 83, 160});
        if (!settings.background) {
            try {
                if (!state.systemColors) state.systemColors = ViewManagement::UISettings();
                // The base accent is often a mid-tone where black text narrowly wins the contrast pick but reads poorly.
                background = state.systemColors.GetColorValue(ViewManagement::UIColorType::AccentDark1);
            } catch (winrt::hresult_error const&) {
                // Keep the badge readable if Windows cannot provide an accent.
            }
        }

        auto foreground = settings.textColor.value_or(Color{255, 255, 255, 255});
        // Accent text on the accent background would be two neighbouring shades, so keep the contrast pick there.
        const bool accentText = settings.textAccent && settings.background &&
                                TryGetTaskbarAccentColor(dark, &foreground);
        if (!settings.textColor && !accentText) {
            const double alpha = background.A / 255.0;
            // For translucent overrides, estimate the surface behind the badge
            // using the taskbar theme before comparing black and white contrast.
            const double surface = dark ? 0.0 : 1.0;
            auto linearChannel = [&](uint8_t channel) {
                const double srgb = alpha * (channel / 255.0) + (1 - alpha) * surface;
                return srgb <= 0.04045 ? srgb / 12.92 : std::pow((srgb + 0.055) / 1.055, 2.4);
            };
            const double luminance = 0.2126 * linearChannel(background.R) +
                                     0.7152 * linearChannel(background.G) +
                                     0.0722 * linearChannel(background.B);
            if ((luminance + 0.05) / 0.05 > 1.05 / (luminance + 0.05)) {
                foreground = Color{255, 0, 0, 0};
            }
        }
        if (settingsChanged || background != state.background) {
            badge.Background(Media::SolidColorBrush(background));
            state.background = background;
        }
        if (settingsChanged || foreground != state.foreground) {
            text.Foreground(Media::SolidColorBrush(foreground));
            state.foreground = foreground;
        }
        if (settings.borderThickness > 0) {
            auto border = settings.border;
            // The default background is AccentDark1, the same shade as a light-mode accent border, so use the lighter one.
            if (settings.borderAccent) TryGetTaskbarAccentColor(dark || !settings.background, &border);
            if (settingsChanged || border != state.border) {
                badge.BorderBrush(Media::SolidColorBrush(border));
                state.border = border;
            }
        }
    }
    auto formatNumber = [&](int number) {
        auto value = std::to_wstring(std::min(number, settings.maximumNumber));
        if (number > settings.maximumNumber) value += L"+";
        return value;
    };
    auto label = formatNumber(settings.displayMode == BadgeDisplayMode::Total ? desktopCount
                                                                              : activeDesktop);
    if (settings.displayMode == BadgeDisplayMode::CurrentAndTotal) {
        label.push_back(L'/');
        label += formatNumber(desktopCount);
    }
    if (state.label != label || state.maxWidth != maxWidth) {
        state.label = label;
        state.maxWidth = maxWidth;
        sizeChanged = true;
    }

    if (sizeChanged) {
        // A Canvas has no desired size. Anchor that zero-size point to the
        // button so the badge cannot change its native layout or hit region.
        constexpr float unconstrained = std::numeric_limits<float>::infinity();
        text.Text(winrt::hstring(label));
        text.TextWrapping(TextWrapping::NoWrap);
        badge.Height(settings.size);
        badge.MaxWidth(unconstrained);
        badge.Measure({unconstrained, unconstrained});
        if (maxWidth > 0 && badge.DesiredSize().Width > maxWidth) {
            // Automatic wrapping doesn't break after a slash between digits.
            if (const auto slash = label.find(L'/'); slash != label.npos) {
                label.insert(slash + 1, L"\n");
                text.Text(winrt::hstring(label));
            }
            text.TextWrapping(TextWrapping::Wrap);
            badge.Height(std::numeric_limits<double>::quiet_NaN());
            badge.MaxWidth(maxWidth);
            badge.Measure({unconstrained, unconstrained});
        }
        const auto size = badge.DesiredSize();
        state.size = size;
        const auto horizontal = overlay.HorizontalAlignment();
        const auto vertical = overlay.VerticalAlignment();
        // Offsets move the badge inward from its corner, so equal values
        // mirror across corners.
        const double left = horizontal == HorizontalAlignment::Right
            ? -settings.numberOffsetX - size.Width : settings.numberOffsetX;
        const double top = vertical == VerticalAlignment::Bottom
            ? -settings.numberOffsetY - size.Height : settings.numberOffsetY;
        Controls::Canvas::SetLeft(badge, left);
        Controls::Canvas::SetTop(badge, top);
    }
}

// The legacy Vertical Taskbar mod rotates the clock by 90 degrees and uses its
// margins to swap the layout width and height. Extra height has to be swapped too.
void SetRotatedClockGrowth(ClockEntry& entry, FrameworkElement const& icon, double growth) {
    const auto property = FrameworkElement::MarginProperty();
    if (auto previous = std::exchange(entry.rotatedIcon, nullptr);
        previous && previous.Margin() == entry.appliedIconMargin) {
        entry.originalIconMargin.Restore(previous, property);
    }
    if (growth <= 0) return;

    entry.originalIconMargin.Capture(icon, property);
    auto margin = icon.Margin();
    margin.Left += growth / 2;
    margin.Right += growth / 2;
    margin.Top -= growth / 2;
    margin.Bottom -= growth / 2;
    entry.rotatedIcon = icon;
    entry.appliedIconMargin = margin;
    icon.Margin(margin);
}

void RestoreClockHeights(ClockEntry& entry) {
    try {
        SetRotatedClockGrowth(entry, nullptr, 0);
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Clock margin restore failed: 0x%08X", static_cast<unsigned>(error.code().value));
    }
    if (entry.heightChanges.empty()) return;
    const auto minHeight = FrameworkElement::MinHeightProperty();
    for (auto it = entry.heightChanges.rbegin(); it != entry.heightChanges.rend(); ++it) {
        try {
            if (it->StillApplied(minHeight)) it->original.Restore(it->element, minHeight);
        } catch (winrt::hresult_error const& error) {
            Wh_Log(L"Clock height restore failed: 0x%08X", static_cast<unsigned>(error.code().value));
        }
    }
    entry.heightChanges.clear();
}

void RestoreClockIndicator(const ClockEntryPtr& entry) {
    RestoreClockHeights(*entry);
    if (auto parent = std::exchange(entry->indicatorParent, nullptr); parent && entry->separateIndicator) {
        if (auto token = std::exchange(entry->indicatorParentSizeChanged, {}); token.value) parent.SizeChanged(token);
        uint32_t index;
        if (parent.Children().IndexOf(entry->separateIndicator, index)) {
            parent.Children().RemoveAt(index);
        }
    }

    if (auto containerGrid = entry->containerGrid.get()) {
        // A rebuilt clock can retain a previous instance with our unique name.
        auto children = containerGrid.Children();
        for (uint32_t i = children.Size(); i > 0; --i) {
            auto child = children.GetAt(i - 1).try_as<FrameworkElement>();
            if (child && child.Name() == kClockIndicatorName) {
                children.RemoveAt(i - 1);
            }
        }

        for (const auto& change : entry->columnChanges) {
            uint32_t index;
            if (children.IndexOf(change.child, index) &&
                winrt::unbox_value<int>(change.child.GetValue(change.property)) == change.applied) {
                change.original.Restore(change.child, change.property);
            }
        }
        auto columns = containerGrid.ColumnDefinitions();
        for (const auto& column : {entry->markerColumn, entry->clockColumn}) {
            uint32_t index;
            if (column && columns.IndexOf(column, index)) columns.RemoveAt(index);
        }
    }

    entry->separateIndicator = nullptr;
    entry->markerColumn = nullptr;
    entry->clockColumn = nullptr;
    entry->columnChanges.clear();
    entry->verticalIndicator = false;
}

// Markers.verticalOffset. A render transform moves the marker without changing the layout.
void ApplyMarkerOffset(UIElement const& marker, bool vertical) {
    if (!g_settings.markerOffsetY) {
        marker.ClearValue(UIElement::RenderTransformProperty());
        return;
    }
    Media::TranslateTransform transform;
    if (vertical && g_settings.indicatorMode == IndicatorMode::Markers) {
        // These markers are rotated by 90 degrees, so down in the font is left on screen.
        transform.X(-g_settings.markerOffsetY);
    } else {
        transform.Y(g_settings.markerOffsetY);
    }
    marker.RenderTransform(transform);
}

void ApplyHorizontalClockIndicator(const ClockEntryPtr& entry, Controls::TextBlock const& source,
                                   MarkerContent const& content, bool after) {
    auto containerGrid = entry->containerGrid.get();
    if (!containerGrid) return;

    auto indicator = entry->separateIndicator.try_as<Controls::TextBlock>();
    if (!indicator) {
        indicator = Controls::TextBlock();
        indicator.Name(kClockIndicatorName);
        indicator.IsHitTestVisible(false);
        indicator.VerticalAlignment(VerticalAlignment::Center);
        indicator.TextAlignment(TextAlignment::Center);
        indicator.TextWrapping(TextWrapping::NoWrap);
        entry->separateIndicator = indicator;
        entry->indicatorParent = containerGrid;

        auto columns = containerGrid.ColumnDefinitions();
        if (columns.Size() == 0) {
            // Make the implicit clock column explicit before adding the marker column.
            entry->clockColumn = Controls::ColumnDefinition();
            entry->clockColumn.Width(GridLengthHelper::Auto());
            columns.Append(entry->clockColumn);
        }
        entry->markerColumn = Controls::ColumnDefinition();
        entry->markerColumn.Width(GridLengthHelper::Auto());
        const auto markerIndex = after ? columns.Size() : 0;
        Controls::Grid::SetColumn(indicator, markerIndex);
        Controls::Grid::SetRowSpan(indicator, std::max(1u, containerGrid.RowDefinitions().Size()));
        columns.InsertAt(markerIndex, entry->markerColumn);
        if (!after) {
            const auto columnProperty = Controls::Grid::ColumnProperty();
            for (const auto& child : containerGrid.Children()) {
                auto element = child.try_as<FrameworkElement>();
                if (!element) continue;
                const int column = Controls::Grid::GetColumn(element) + 1;
                auto& change = entry->columnChanges.emplace_back(element, columnProperty, TaskbarLayoutValue{}, column);
                change.original.Capture(element, columnProperty);
                Controls::Grid::SetColumn(element, column);
            }
        }
        containerGrid.Children().Append(indicator);
    }

    indicator.FontFamily(source.FontFamily());
    indicator.FontSize(source.FontSize());
    indicator.FontStretch(source.FontStretch());
    indicator.FontStyle(source.FontStyle());
    indicator.FontWeight(source.FontWeight());
    indicator.CharacterSpacing(source.CharacterSpacing());
    indicator.IsTextScaleFactorEnabled(source.IsTextScaleFactorEnabled());
    indicator.Foreground(source.Foreground());

    const auto layout = BuildIndicatorLayout(indicator, content);
    indicator.MinWidth(layout.labelWidth);
    const auto [leadingPadding, trailingPadding] = g_settings.padding.InLayoutOrder(after);
    indicator.Margin(Thickness{static_cast<double>(leadingPadding), 0, static_cast<double>(trailingPadding), 0});
    SetIndicatorTextBlockContent(indicator, layout);
    ApplyMarkerOffset(indicator, false);
}

void ApplyVerticalClockIndicator(const ClockEntryPtr& entry,
                                 Controls::TextBlock const& source, MarkerContent const& content, bool after) {
    auto stack = entry->stackPanel.get();
    if (!stack || stack.Orientation() != Controls::Orientation::Vertical) {
        if (entry->separateIndicator) RestoreClockIndicator(entry);
        return;
    }

    auto indicator = entry->separateIndicator.try_as<Controls::Canvas>();
    if (!indicator) {
        indicator = Controls::Canvas();
        indicator.Name(kClockIndicatorName);
        indicator.IsHitTestVisible(false);
        indicator.HorizontalAlignment(HorizontalAlignment::Center);
        Controls::TextBlock text;
        text.TextAlignment(TextAlignment::Center);
        indicator.Children().Append(text);
        entry->separateIndicator = indicator;
        entry->verticalIndicator = true;
        entry->indicatorParent = stack;
        entry->indicatorParentSizeChanged = stack.SizeChanged([](auto const&, SizeChangedEventArgs const& args) {
            if (args.NewSize().Width != args.PreviousSize().Width) RequestTaskbarPlacementUpdate();
        });
        auto children = stack.Children();
        children.InsertAt(after ? children.Size() : 0, indicator);
    }

    auto text = indicator.Children().GetAt(0).as<Controls::TextBlock>();
    text.FontFamily(source.FontFamily());
    text.FontSize(source.FontSize());
    text.FontStretch(source.FontStretch());
    text.FontStyle(source.FontStyle());
    text.FontWeight(source.FontWeight());
    text.CharacterSpacing(source.CharacterSpacing());
    text.IsTextScaleFactorEnabled(source.IsTextScaleFactorEnabled());
    text.Foreground(source.Foreground());
    const auto [leadingPadding, trailingPadding] = g_settings.padding.InLayoutOrder(after);
    indicator.Margin(Thickness{0, static_cast<double>(leadingPadding), 0, static_cast<double>(trailingPadding)});
    auto icon = entry->iconContent.get();
    auto width = stack.ActualWidth();
    if (auto grid = entry->containerGrid.get()) {
        // The panel can be as narrow as the clock text.
        const auto margin = stack.Margin();
        if (const double gridWidth = PanelContentWidth(grid); gridWidth > 0) {
            width = std::max(width, gridWidth - margin.Left - margin.Right);
        }
    }
    if (auto root = stack.XamlRoot(); root && root.Size().Width > 0) {
        width = width > 0 ? std::min<double>(width, root.Size().Width) : root.Size().Width;
    }
    const auto stackPadding = stack.Padding();
    const auto stackBorder = stack.BorderThickness();
    const double availableWidth = width > 0
        ? std::max(1.0, width - stackPadding.Left - stackPadding.Right - stackBorder.Left - stackBorder.Right) : 0;
    const auto markerSize = LayoutVerticalMarkerText(text, BuildIndicatorLayout(text, content), availableWidth);
    indicator.Width(markerSize.Width);
    indicator.Height(markerSize.Height);
    ApplyMarkerOffset(indicator, true);

    const auto measureWidth = width > 0 ? static_cast<float>(width)
                                       : std::numeric_limits<float>::infinity();
    double requiredHeight = 0;
    int lines = 0;
    for (auto const& child : stack.Children()) {
        if (child.Visibility() != Visibility::Visible) continue;
        child.Measure({measureWidth, std::numeric_limits<float>::infinity()});
        requiredHeight += child.DesiredSize().Height;
        ++lines;
    }
    requiredHeight += std::max(0, lines - 1) * stack.Spacing();

    const auto rotation = icon ? icon.RenderTransform().try_as<Media::RotateTransform>() : nullptr;
    const bool rotated = rotation && std::abs(rotation.Angle()) == 90;
    double rotatedGrowth = 0;

    auto clockHost = icon ? icon : FrameworkElement(stack);
    // Limit height changes to the clock and the presenters it owns. The
    // parents of a rotated clock measure its height along their width.
    for (auto parent = rotated ? nullptr : Media::VisualTreeHelper::GetParent(clockHost); parent;
         parent = Media::VisualTreeHelper::GetParent(parent)) {
        auto element = parent.try_as<FrameworkElement>();
        if (!element) continue;
        auto name = element.Name();
        if (name == L"SystemTrayFrameGrid") break;
        if (name == L"ClockButton" || name == L"NotificationCenterButton") {
            clockHost = element;
            break;
        }
        if (winrt::get_class_name(element) == L"SystemTray.DateTimeIcon") clockHost = element;
    }
    const auto minHeight = FrameworkElement::MinHeightProperty();
    auto& changes = entry->heightChanges;
    for (DependencyObject child = stack; child; child = Media::VisualTreeHelper::GetParent(child)) {
        auto element = child.try_as<FrameworkElement>();
        if (!element) continue;

        const auto addInsets = [&](auto const& container) {
            const auto padding = container.Padding();
            const auto thickness = container.BorderThickness();
            requiredHeight += padding.Top + padding.Bottom + thickness.Top + thickness.Bottom;
        };
        if (auto border = element.try_as<Controls::Border>()) {
            addInsets(border);
        } else if (auto grid = element.try_as<Controls::Grid>()) {
            addInsets(grid);
        } else if (auto panel = element.try_as<Controls::StackPanel>()) {
            addInsets(panel);
        } else if (auto control = element.try_as<Controls::Control>()) {
            const auto padding = control.Padding();
            requiredHeight += padding.Top + padding.Bottom;
        }

        const auto height = element.Height();
        const auto limit = std::min(std::isnan(height) ? element.MaxHeight() : height,
                                    element.MaxHeight());
        auto change = std::ranges::find_if(changes, [&](const ClockHeightChange& item) {
            return item.element == element;
        });
        const bool ownsMinimum = change != changes.end() && change->StillApplied(minHeight);
        const double originalMinimum = ownsMinimum ? change->originalMinimum : element.MinHeight();
        if (limit > 0 && requiredHeight > std::max(limit, originalMinimum)) {
            // MinHeight can fit the new row while leaving the visual state's
            // Height and MaxHeight setters in control of their own properties.
            if (change == changes.end()) {
                change = changes.emplace(changes.end(),
                    ClockHeightChange{element, {}, originalMinimum, requiredHeight});
            }
            if (!ownsMinimum) {
                change->original.Capture(element, minHeight);
                change->originalMinimum = originalMinimum;
            }
            if (!ownsMinimum || change->applied != requiredHeight) {
                change->applied = requiredHeight;
                element.MinHeight(requiredHeight);
            }
            if (rotated && element == icon) {
                rotatedGrowth = requiredHeight - std::max(limit, originalMinimum);
            }
        } else if (change != changes.end()) {
            if (ownsMinimum) change->original.Restore(element, minHeight);
            changes.erase(change);
        }
        if (child == clockHost) break;

        const auto margin = element.Margin();
        requiredHeight += margin.Top + margin.Bottom;
    }
    SetRotatedClockGrowth(*entry, icon, rotatedGrowth);
}

void ApplyIndicator(const ClockEntryPtr& entry, bool vertical, bool after) {
    if (g_unloading) return;

    auto source = entry->dateTextBlock.get();
    if (!source || source.Visibility() != Visibility::Visible) source = entry->timeTextBlock.get();

    DesktopSnapshot snapshot;
    {
        std::lock_guard<std::mutex> lock(g_desktopSnapshotMutex);
        snapshot = g_desktopSnapshot;
    }
    if (snapshot.desktopIds.empty()) return;

    const int desktopCount = static_cast<int>(snapshot.desktopIds.size());
    std::lock_guard lock(g_settingsMutex);
    if (desktopCount < g_settings.minimumCount || !source || source.Visibility() != Visibility::Visible) {
        if (entry->separateIndicator) RestoreClockIndicator(entry);
        return;
    }

    if (entry->separateIndicator && (entry->verticalIndicator != vertical || entry->markerAfterClock != after)) {
        RestoreClockIndicator(entry);
    }
    const auto content = BuildMarkerContent(g_settings, snapshot.currentDesktopNumber,
                                            desktopCount, snapshot.desktopNames);
    try {
        if (vertical) {
            ApplyVerticalClockIndicator(entry, source, content, after);
        } else {
            ApplyHorizontalClockIndicator(entry, source, content, after);
        }
        entry->markerAfterClock = after;
    } catch (...) {
        RestoreClockIndicator(entry);
        throw;
    }
}

void UpdateAllClockEntriesCurrentThread() {
    const bool after = g_requestedPlacement.load().markers == MarkerPlacement::AfterClockText;
    for (const auto& entry : GetClockEntriesOnCurrentThread()) {
        try {
            auto clock = entry->dateTextBlock.get();
            if (!clock) clock = entry->timeTextBlock.get();
            if (clock && clock.IsLoaded()) {
                entry->wasLoaded = true;
            } else if (!clock || entry->wasLoaded) {
                RestoreClockIndicator(entry);
                if (clock) {
                    // Explorer can load the same clock again without a new template.
                    entry->clockDiscovered = false;
                    continue;
                }
                std::lock_guard lock(g_clockEntriesMutex);
                std::erase(g_clockEntries, entry);
                continue;
            }
            ApplyIndicator(entry, IsVerticalClock(clock.XamlRoot()), after);
        } catch (winrt::hresult_error const& error) {
            Wh_Log(L"Clock update failed: 0x%08X", static_cast<unsigned>(error.code().value));
        }
    }
}

void RestoreClockEntriesOnCurrentThread() {
    for (const auto& entry : GetClockEntriesOnCurrentThread()) {
        try {
            RestoreClockIndicator(entry);
        } catch (winrt::hresult_error const& error) {
            Wh_Log(L"Clock restore failed: 0x%08X", static_cast<unsigned>(error.code().value));
        }
    }
    std::lock_guard lock(g_clockEntriesMutex);
    const auto currentThread = GetCurrentThreadId();
    std::erase_if(g_clockEntries, [&](const ClockEntryPtr& entry) {
        return entry->threadId == currentThread;
    });
    if (g_clockEntries.empty()) std::vector<ClockEntryPtr>().swap(g_clockEntries);
}

void ProcessDateTimeIconContentElement(FrameworkElement root) {
    if (g_unloading || !HasTaskbarOnThread(GetCurrentThreadId())) return;
    Controls::TextBlock dateTextBlock = nullptr;
    Controls::TextBlock timeTextBlock = nullptr;
    if (!TryGetClockTextBlocks(root, &dateTextBlock, &timeTextBlock)) {
        return;
    }

    auto entry = AddOrGetClockEntry(dateTextBlock, timeTextBlock);
    auto containerGrid = TryGetClockContainerGrid(root, timeTextBlock ? timeTextBlock : dateTextBlock);
    if (entry->containerGrid.get() != containerGrid || entry->iconContent.get() != root ||
        !entry->clockDiscovered) {
        if (entry->clockDiscovered) RestoreClockIndicator(entry);
        entry->iconContent = root;
        entry->containerGrid = containerGrid;
        entry->stackPanel = containerGrid ? TryGetClockStackPanel(containerGrid)
                                          : Controls::StackPanel{nullptr};
        entry->clockDiscovered = true;
        RequestTaskbarPlacementUpdate(TaskbarUpdate::ClockChanged);
    }
}

void ClockSystemTrayIconDataModel_RefreshIcon_Hook_Impl(
    LPVOID pThis,
    LPVOID param1,
    ClockSystemTrayIconDataModel_RefreshIcon_t original) {
    original(pThis, param1);
    RequestTaskbarPlacementUpdate(TaskbarUpdate::ClockChanged);
}

void WINAPI ClockSystemTrayIconDataModel_RefreshIcon_Hook(LPVOID pThis,
                                                          LPVOID param1) {
    ClockSystemTrayIconDataModel_RefreshIcon_Hook_Impl(
        pThis, param1, ClockSystemTrayIconDataModel_RefreshIcon_Original);
}

void WINAPI ClockSystemTrayIconDataModel2_RefreshIcon_Hook(LPVOID pThis,
                                                           LPVOID param1) {
    ClockSystemTrayIconDataModel_RefreshIcon_Hook_Impl(
        pThis, param1, ClockSystemTrayIconDataModel2_RefreshIcon_Original);
}

void WINAPI DateTimeIconContent_OnApplyTemplate_Hook(LPVOID pThis) {
    DateTimeIconContent_OnApplyTemplate_Original(pThis);

    IUnknown* elementUnknown = *((IUnknown**)pThis + 1);
    if (!elementUnknown) {
        return;
    }

    FrameworkElement root = nullptr;
    elementUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                   winrt::put_abi(root));
    if (!root) {
        return;
    }

    try {
        ProcessDateTimeIconContentElement(root);
    } catch (...) {
        Wh_Log(L"Failed to process DateTimeIconContent template");
    }
}

HRESULT WINAPI BadgeIconContent_get_ViewModel_Hook(LPVOID pThis, LPVOID pArgs) {
    HRESULT hr = BadgeIconContent_get_ViewModel_Original(pThis, pArgs);

    try {
        winrt::Windows::Foundation::IInspectable inspectable = nullptr;
        winrt::check_hresult(
            ((IUnknown*)pThis)
                ->QueryInterface(
                    winrt::guid_of<winrt::Windows::Foundation::IInspectable>(),
                    winrt::put_abi(inspectable)));

        if (winrt::get_class_name(inspectable) == L"SystemTray.DateTimeIconContent") {
            auto root = inspectable.try_as<FrameworkElement>();
            if (root && root.IsLoaded()) {
                ProcessDateTimeIconContentElement(root);
            }
        }
    } catch (...) {
    }

    return hr;
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandleW(L"SystemTray.dll");

    if (!module) {
        module = GetModuleHandleW(L"Taskbar.View.dll");
        // First known Taskbar.View.dll version without SystemTray symbols:
        // 2604.8002.200.6000.
        if (module) {
            VS_FIXEDFILEINFO* fixedFileInfo = GetModuleVersionInfo(module, nullptr);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;

            if (!moduleMajor || moduleMajor >= 2604) {
                Wh_Log(L"Skipping Taskbar.View.dll version %d", moduleMajor);
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandleW(L"ExplorerExtensions.dll");
    }

    return module;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    return module ? module : GetModuleHandleW(L"ExplorerExtensions.dll");
}

using UpdateButtonPaddingFn = void(WINAPI*)(void*);
UpdateButtonPaddingFn g_originalUpdateButtonPadding;
void WINAPI UpdateButtonPaddingHook(void* self);

// Older builds keep the clock and Task View symbols in the same module. Resolve
// them in one HookSymbols call, since a second call would replace its symbol cache.
// Each set is tried once.
bool HookTaskbarModuleSymbols(HMODULE module) {
    if (!module) return false;
    const bool hookSystemTray = g_placement.UsesClockHooks() && !g_systemTrayModuleHooked &&
                                module == GetSystemTrayModuleHandle() &&
                                !g_systemTrayModuleHooked.exchange(true);
    const bool hookTaskbarView = g_placement.UsesButton() && !g_taskbarViewModuleHooked &&
                                 module == GetTaskbarViewModuleHandle() &&
                                 !g_taskbarViewModuleHooked.exchange(true);
    if (!hookSystemTray && !hookTaskbarView) return false;

    // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK systemTrayHooks[] = {
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::ClockSystemTrayIconDataModel::RefreshIcon(class SystemTrayTelemetry::ClockUpdate &))"},
            &ClockSystemTrayIconDataModel_RefreshIcon_Original,
            ClockSystemTrayIconDataModel_RefreshIcon_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::ClockSystemTrayIconDataModel2::RefreshIcon(class SystemTrayTelemetry::ClockUpdate &))"},
            &ClockSystemTrayIconDataModel2_RefreshIcon_Original,
            ClockSystemTrayIconDataModel2_RefreshIcon_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::SystemTray::implementation::DateTimeIconContent::OnApplyTemplate(void))"},
            &DateTimeIconContent_OnApplyTemplate_Original,
            DateTimeIconContent_OnApplyTemplate_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::BadgeIconContent,struct winrt::SystemTray::IBadgeIconContent>::get_ViewModel(void * *))"},
            &BadgeIconContent_get_ViewModel_Original,
            BadgeIconContent_get_ViewModel_Hook,
            true,
        },
    };

    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {
            {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateButtonPadding(void))"},
            &g_originalUpdateButtonPadding,
            UpdateButtonPaddingHook,
            true,  // The button works without it.
        },
    };

    // Alias for the extract_mod_symbols.py script.
    using COMBINED_SH = WindhawkUtils::SYMBOL_HOOK;
    COMBINED_SH hooks[ARRAYSIZE(systemTrayHooks) + ARRAYSIZE(taskbarViewHooks)];
    size_t count = 0;
    if (hookSystemTray) {
        for (auto& hook : systemTrayHooks) hooks[count++] = std::move(hook);
    }
    if (hookTaskbarView) {
        for (auto& hook : taskbarViewHooks) hooks[count++] = std::move(hook);
    }

    if (!HookSymbols(module, hooks, count)) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

bool HookExplorerExeSymbols() {
    WindhawkUtils::SYMBOL_HOOK explorerExeHooks[] = {
        {
            {LR"(protected: virtual void __cdecl ClockButton::v_OnDisplayStateChange(bool))"},
            &ClockButton_v_OnDisplayStateChange_Original,
            nullptr,
            true,
        },
    };

    if (!HookSymbols(GetModuleHandle(nullptr), explorerExeHooks,
                     ARRAYSIZE(explorerExeHooks))) {
        Wh_Log(L"HookSymbols for explorer.exe failed");
        return false;
    }

    return true;
}

void RefreshClockButtonWindow(HWND hWnd) {
    if (!hWnd || !ClockButton_v_OnDisplayStateChange_Original) {
        return;
    }

    HWND clockButtonWnd = FindWindowExW(hWnd, nullptr, L"ClockButton", nullptr);
    if (!clockButtonWnd) {
        return;
    }

    LONG_PTR clockButtonLongPtr = GetWindowLongPtrW(clockButtonWnd, 0);
    if (clockButtonLongPtr) {
        ClockButton_v_OnDisplayStateChange_Original((LPVOID)clockButtonLongPtr,
                                                    true);
    }
}

void TriggerWin11ClockUpdateWatcher() {
    constexpr WCHAR kTempValueName[] = L"_temp_windhawk_" WH_MOD_ID;

    HKEY hSubKey;
    LONG result = RegOpenKeyExW(HKEY_CURRENT_USER,
                                L"Control Panel\\TimeDate\\AdditionalClocks", 0,
                                KEY_WRITE, &hSubKey);
    if (result != ERROR_SUCCESS) {
        Wh_Log(L"Failed to open clock update watcher key: %ld", result);
        return;
    }

    if (RegSetValueExW(hSubKey, kTempValueName, 0, REG_SZ, (const BYTE*)L"",
                       sizeof(WCHAR)) != ERROR_SUCCESS) {
        Wh_Log(L"Failed to create temp clock update watcher value");
    } else if (RegDeleteValueW(hSubKey, kTempValueName) != ERROR_SUCCESS) {
        Wh_Log(L"Failed to remove temp clock update watcher value");
    }

    RegCloseKey(hSubKey);
}

void RefreshLiveTaskbarClock(HWND window) {
    TriggerWin11ClockUpdateWatcher();
    RefreshClockButtonWindow(window);
}


using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR libFileName,
                                   HANDLE file,
                                   DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(libFileName, file, flags);
    if (module && !g_unloading && HookTaskbarModuleSymbols(module)) {
        Wh_Log(L"Loaded %s", libFileName);
        Wh_ApplyHookOperations();
    }

    return module;
}

void EnsureDesktopChangeTracking() {
    EnsureVirtualDesktopNotificationThread();
    MarkDesktopStateDirty();
}

// XAML root lookup follows Michael Maltsev's MIT-licensed Start button always on the left.
// The badge uses the visual settings from Taskbar Count Badges.
using GetTaskbarHostFn = void*(WINAPI*)(void*, void**);
using ReleaseTaskbarHostFn = void(WINAPI*)(void*);
using SecondaryTrayGetWindowFn = HWND(WINAPI*)(void*);
using SecondaryTrayInitHostFn = void(WINAPI*)(void*, void*);

void* g_taskListSiteVtable;
GetTaskbarHostFn g_getTaskbarHost;
void* g_secondaryTaskListSiteVtable;
GetTaskbarHostFn g_getSecondaryTaskbarHost;
ReleaseTaskbarHostFn g_releaseTaskbarHost;
void* g_taskbarFrameHeight;
HMODULE g_loadedTaskbarModule;
bool g_taskbarRootAvailable;
SecondaryTrayGetWindowFn g_secondaryTrayGetWindow;
SecondaryTrayInitHostFn g_secondaryTrayInitHostOriginal;

void AttachTaskbarWindow(HWND window, bool secondary);

void WINAPI SecondaryTrayInitHost_Hook(void* tray, void* model) {
    g_secondaryTrayInitHostOriginal(tray, model);
    if (g_unloading || !g_secondaryTrayGetWindow) return;

    const auto window = g_secondaryTrayGetWindow(tray);
    if (GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId()) {
        try {
            AttachTaskbarWindow(window, true);
            PostTaskbarUpdate(window, TaskbarUpdate::Discover);
        } catch (...) {
            Wh_Log(L"Could not update a newly initialized secondary taskbar");
        }
    }
}

struct TaskbarBadgeSlot {
    Controls::Grid parent{nullptr};
    FrameworkElement target{nullptr};
    Controls::Canvas overlay{nullptr};
    Controls::Canvas corner{nullptr};
    Controls::Border indicator{nullptr};
    BadgeVisualState badgeVisual;
    std::wstring customTarget;
    winrt::event_token themeChanged{};
    winrt::event_token unloaded{};
    winrt::event_token layoutUpdated{};
    winrt::event_token targetSizeChanged{};
    bool layoutQueued{};
    bool fitToTarget{};
};

class TaskbarMarkerSlot {
public:
    explicit TaskbarMarkerSlot(HWND window) : window(window) {}
    bool Attach(FrameworkElement const& root, Controls::Grid const& frameGrid,
                FrameworkElement const& repeater, MarkerPlacement position, bool vertical);
    void Remove() noexcept;
    bool Invalidate(bool placementChanged, bool vertical);
    bool Render(DesktopSnapshot const& snapshot, int count);
    bool RefreshOverlay();
    bool HandleTimer(HWND window, UINT_PTR timer);
    bool IsAttached() const { return !!indicator; }

private:
    void ReserveMargin(FrameworkElement const& anchor, double space);
    void UpdateOverlay();
    void UpdateTrayNameWidth();
    void FitNameWidth(double availableSpace, double availableThickness);
    void LayoutContent(double textLength, double textThickness, double availableThickness);
    void RenderContent(DesktopSnapshot const& snapshot, int count);
    bool CustomAnchorUnavailable() const;

    HWND window;
    Controls::Panel parent{nullptr};
    FrameworkElement taskbarRoot{nullptr};
    FrameworkElement repeater{nullptr};
    Controls::Canvas overlay{nullptr};
    Controls::Border indicator{nullptr};
    Controls::TextBlock text{nullptr};
    Controls::ColumnDefinition column{nullptr};
    Controls::RowDefinition row{nullptr};
    std::vector<GridTrackChange> trackChanges;
    size_t appliedTrackChanges{};
    FrameworkElement anchor{nullptr};
    FrameworkElement trayAnchor{nullptr};
    FrameworkElement customAnchor{nullptr};
    Controls::Panel nativeTray{nullptr};
    TaskbarLayoutValue originalMarginValue;
    winrt::event_token layoutToken{};
    winrt::event_token sizeToken{};
    winrt::event_token unloadedToken{};
    winrt::event_token themeToken{};
    MarkerPlacement position = MarkerPlacement::Off;
    Thickness appliedMargin{};
    MarkerPadding padding;
    double originalMargin{};
    double reserved{};
    double extent{};
    double textStart{};
    double textEnd{};
    double preferredNameWidth{};
    double minNameWidth{};
    int settleRetries{};
    bool vertical{};
    bool after{};
    bool mirrored{};
    bool layoutQueued{};
    bool customRetryQueued{};
    bool customPlacementBlocked{};
    bool nameLayoutDirty{};
    bool marginOverwritten{};
    bool canAcceptMargin{};
};

bool IsVerticalTaskbar(HWND window) {
    RECT bounds{};
    return GetClientRect(window, &bounds) && bounds.bottom > bounds.right;
}

bool ResolveTaskbarPlacementSymbols() {
    auto taskbar = GetModuleHandleW(L"taskbar.dll");
    if (!taskbar) {
        taskbar = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!taskbar) {
            return false;
        }
        g_loadedTaskbarModule = taskbar;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &g_taskListSiteVtable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &g_getTaskbarHost},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &g_secondaryTaskListSiteVtable, nullptr, true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &g_getSecondaryTaskbarHost, nullptr, true},
        {{LR"(public: virtual struct HWND__ * __cdecl CSecondaryTray::GetTrayWindow(void))"},
         &g_secondaryTrayGetWindow, nullptr, true},
        {{LR"(public: virtual void __cdecl CSecondaryTray::InitModelAndHost(struct winrt::WindowsUdk::UI::Shell::TaskbarModel))"},
         &g_secondaryTrayInitHostOriginal, SecondaryTrayInitHost_Hook, true},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &g_releaseTaskbarHost},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &g_taskbarFrameHeight},
    };
    if (HookSymbols(taskbar, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        return true;
    }
    if (g_loadedTaskbarModule) {
        FreeLibrary(g_loadedTaskbarModule);
        g_loadedTaskbarModule = nullptr;
    }
    return false;
}

FrameworkElement GetTaskbarRoot(HWND window, bool secondary) {
    const auto getHost = secondary ? g_getSecondaryTaskbarHost : g_getTaskbarHost;
    const auto siteVtable = secondary ? g_secondaryTaskListSiteVtable : g_taskListSiteVtable;
    if (!getHost || !siteVtable) return nullptr;

    // Explorer exposes the secondary task band through a WorkerW child.
    const auto taskbandWindow = secondary ? FindWindowExW(window, nullptr, L"WorkerW", nullptr)
        : static_cast<HWND>(GetPropW(window, L"TaskbandHWND"));
    auto site = taskbandWindow &&
                        GetWindowThreadProcessId(taskbandWindow, nullptr) == GetCurrentThreadId()
        ? reinterpret_cast<void**>(GetWindowLongPtrW(taskbandWindow, 0))
        : nullptr;
    if (!site) {
        return nullptr;
    }

    // Decode the hosted XAML interface offset from TaskbarHost::FrameHeight.
    size_t elementOffset = 0;
#if defined(_M_X64)
    const auto bytes = static_cast<const uint8_t*>(g_taskbarFrameHeight);
    // sub rsp, imm8; add rcx, imm8
    if (bytes && bytes[0] == 0x48 && bytes[1] == 0x83 && bytes[2] == 0xEC &&
        bytes[4] == 0x48 && bytes[5] == 0x83 && bytes[6] == 0xC1 && bytes[7] <= 0x7F) {
        elementOffset = bytes[7];
    }
#elif defined(_M_ARM64)
    const auto instructions = static_cast<const uint32_t*>(g_taskbarFrameHeight);
    // pacibsp; stp fp, lr, [sp, #-imm]!; mov fp, sp; ldr x8, [x0, #imm]!
    if (instructions && instructions[0] == 0xD503237F &&
        (instructions[1] & 0xFFC07FFF) == 0xA9807BFD && instructions[2] == 0x910003FD &&
        (instructions[3] & 0xFFF00FFF) == 0xF8400C08) {
        elementOffset = (instructions[3] >> 12) & 0xFF;
    }
#endif
    if (elementOffset < sizeof(void*) || elementOffset % alignof(void*) != 0) {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        return nullptr;
    }

    constexpr auto siteSlots = 20;
    MEMORY_BASIC_INFORMATION region{};
    if (!VirtualQuery(site, &region, sizeof(region)) || region.State != MEM_COMMIT ||
        (region.Protect & (PAGE_NOACCESS | PAGE_GUARD)) || region.RegionSize < siteSlots * sizeof(void*) ||
        reinterpret_cast<uintptr_t>(site) - reinterpret_cast<uintptr_t>(region.BaseAddress) >
            region.RegionSize - siteSlots * sizeof(void*)) {
        return nullptr;
    }
    for (int slot = 0; slot < siteSlots; ++slot) {
        if (site[slot] != siteVtable) {
            continue;
        }
        void* host[2]{};
        getHost(site + slot, host);
        FrameworkElement element{nullptr};
        if (host[0]) {
            auto unknown = *reinterpret_cast<IUnknown**>(
                static_cast<unsigned char*>(host[0]) + elementOffset);
            if (unknown) {
                unknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                        winrt::put_abi(element));
            }
        }
        if (host[1]) {
            g_releaseTaskbarHost(host[1]);
        }
        auto root = element ? element.XamlRoot() : nullptr;
        return root ? root.Content().try_as<FrameworkElement>() : nullptr;
    }
    return nullptr;
}

template <typename Predicate>
FrameworkElement FindTaskbarVisual(DependencyObject const& parent,
                                  Predicate const& matches,
                                  int remainingDepth = 6) {
    if (!parent) {
        return nullptr;
    }
    if (auto element = parent.try_as<FrameworkElement>(); element && matches(element)) {
        return element;
    }
    if (remainingDepth > 0) {
        int children = Media::VisualTreeHelper::GetChildrenCount(parent);
        for (int i = 0; i < children; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(parent, i);
            if (auto match = FindTaskbarVisual(child, matches, remainingDepth - 1)) {
                return match;
            }
        }
    }
    return nullptr;
}

constexpr wchar_t kBadgeOverlayName[] = L"VirtualDesktopIndicatorBadgeOverlay";
constexpr wchar_t kMarkerOverlayName[] = L"VirtualDesktopIndicatorMarkerOverlay";
constexpr wchar_t kStandaloneMarkerName[] = L"VirtualDesktopIndicatorMarker";

bool IsVisibleTaskbarTarget(FrameworkElement const& target, FrameworkElement const& root) {
    if (!target || !target.IsLoaded()) return false;
    for (auto current = DependencyObject(target); current; current = Media::VisualTreeHelper::GetParent(current)) {
        if (auto visual = current.try_as<FrameworkElement>()) {
            const auto name = visual.Name();
            if (visual.Visibility() != Visibility::Visible || name == kBadgeOverlayName ||
                name == kMarkerOverlayName || name == kStandaloneMarkerName || name == kClockIndicatorName) {
                return false;
            }
        }
        if (current == root) return true;
    }
    return false;
}

struct CustomTaskbarTarget {
    FrameworkElement element{nullptr};
    bool valid{};
};

CustomTaskbarTarget FindCustomTaskbarTarget(FrameworkElement const& root, std::wstring_view selector,
                                           PCWSTR indicator, bool reportMissing) {
    const auto first = selector.find_first_not_of(L" \t\r\n");
    if (first != std::wstring_view::npos) {
        selector = selector.substr(first, selector.find_last_not_of(L" \t\r\n") - first + 1);
    }
    const auto separator = selector.find(L'#');
    const auto name = separator == std::wstring_view::npos ? selector : selector.substr(separator + 1);
    const auto className = selector.substr(0, separator);
    if (first == std::wstring_view::npos || name.empty() || name.contains(L'#')) {
        Wh_Log(L"Custom %s target must be a XAML name, class, or Class#Name", indicator);
        return {};
    }

    FrameworkElement match{nullptr};
    const auto duplicate = FindTaskbarVisual(root, [&](FrameworkElement const& element) {
        const auto elementName = element.Name();
        if (separator == std::wstring_view::npos) {
            if (elementName != name && winrt::get_class_name(element) != name) return false;
        } else if (elementName != name || (!className.empty() && winrt::get_class_name(element) != className)) {
            return false;
        }
        if (!IsVisibleTaskbarTarget(element, root)) return false;
        if (match) return true;
        match = element;
        return false;
    }, 32);
    if (duplicate) match = nullptr;
    if (!match && reportMissing) {
        Wh_Log(L"Custom %s target %.*s: %s", indicator, static_cast<int>(selector.size()), selector.data(),
               duplicate ? L"multiple visible matches" : L"no visible match");
    }
    return {match, true};
}

void RemoveBadgeSlot(TaskbarBadgeSlot& badge) {
    auto slot = std::exchange(badge, {});
    if (slot.themeChanged.value) {
        slot.indicator.ActualThemeChanged(slot.themeChanged);
    }
    if (slot.unloaded.value) slot.parent.Unloaded(slot.unloaded);
    if (slot.layoutUpdated.value) slot.parent.LayoutUpdated(slot.layoutUpdated);
    if (slot.targetSizeChanged.value) slot.target.SizeChanged(slot.targetSizeChanged);
    if (slot.parent) {
        auto children = slot.parent.Children();
        uint32_t index;
        if (children.IndexOf(slot.overlay, index)) children.RemoveAt(index);
    }
}

Controls::Border CreateTaskbarIndicator(PCWSTR name) {
    Controls::Border indicator;
    indicator.Name(name);
    indicator.IsHitTestVisible(false);
    indicator.Visibility(Visibility::Collapsed);
    return indicator;
}

void TaskbarMarkerSlot::ReserveMargin(FrameworkElement const& anchor, double space) {
    auto& slot = *this;
    if (!slot.anchor && (!anchor || space <= 0)) return;
    const auto property = FrameworkElement::MarginProperty();
    auto marginEdge = [&](Thickness& margin) -> double& {
        if (slot.vertical) return slot.after ? margin.Bottom : margin.Top;
        return slot.after != slot.mirrored ? margin.Right : margin.Left;
    };
    if (slot.anchor && slot.reserved > 0) {
        auto margin = slot.anchor.Margin();
        const bool wasOverwritten = slot.marginOverwritten;
        // A visual state can cover our value, which returns with the normal state.
        const auto local = slot.anchor.ReadLocalValue(property)
                               .try_as<winrt::Windows::Foundation::IReference<Thickness>>();
        const bool covered = local && local.Value() == slot.appliedMargin;
        slot.marginOverwritten =
            std::abs(marginEdge(margin) - slot.originalMargin - slot.reserved) > 0.1;
        // A style change can be temporary. Keep the original margin so we can
        // release our reservation if the previous applied value is put back.
        if (!slot.marginOverwritten) {
            if (slot.anchor == anchor && std::abs(slot.reserved - space) < 0.1) return;
            if (slot.anchor != anchor || space <= 0) {
                if (margin == slot.appliedMargin) {
                    slot.originalMarginValue.Restore(slot.anchor, property);
                } else {
                    // A different taskbar component may have changed another edge.
                    marginEdge(margin) = slot.originalMargin;
                    slot.anchor.Margin(margin);
                }
                slot.reserved = 0;
            }
        } else if (slot.anchor != anchor || space <= 0) {
            if (covered) {
                slot.originalMarginValue.Restore(slot.anchor, property);
                slot.reserved = 0;
            }
        } else if (!wasOverwritten) {
            slot.settleRetries = 4;
        } else if (!covered && slot.settleRetries == 0 && slot.canAcceptMargin) {
            // The change is lasting, so reserve space on top of it. Trying once per
            // render avoids competing with a component that keeps resetting the margin.
            slot.canAcceptMargin = false;
            slot.marginOverwritten = false;
            slot.reserved = 0;
        }
    }
    if (slot.anchor != anchor) {
        slot.anchor = anchor;
        slot.originalMarginValue = {};
        slot.reserved = 0;
        slot.marginOverwritten = false;
    }
    if (anchor && space > 0 && !slot.marginOverwritten) {
        auto margin = anchor.Margin();
        if (slot.reserved == 0) {
            slot.originalMarginValue.Capture(anchor, property);
            slot.originalMargin = marginEdge(margin);
        } else if (margin != slot.appliedMargin) {
            // Another component changed an edge while our reservation was active.
            // Preserve its other edges when this reservation is eventually released.
            auto unreserved = margin;
            marginEdge(unreserved) = slot.originalMargin;
            slot.originalMarginValue = {winrt::box_value(unreserved)};
        }
        marginEdge(margin) = slot.originalMargin + space;
        anchor.Margin(margin);
        slot.appliedMargin = margin;
        slot.reserved = space;
        slot.settleRetries = 4;
    }
}

void TaskbarMarkerSlot::Remove() noexcept {
    auto& slot = *this;
    if (!slot.parent) return;
    KillTimer(window, reinterpret_cast<UINT_PTR>(this));
    auto restore = [](auto&& action) {
        try {
            action();
        } catch (...) {
            Wh_Log(L"Taskbar marker cleanup failed: 0x%08X",
                   static_cast<unsigned>(winrt::to_hresult().value));
        }
    };
    if (slot.layoutToken.value) slot.parent.LayoutUpdated(slot.layoutToken);
    if (slot.sizeToken.value) {
        (slot.overlay ? FrameworkElement(slot.overlay) : FrameworkElement(slot.parent)).SizeChanged(slot.sizeToken);
    }
    if (slot.unloadedToken.value) slot.parent.Unloaded(slot.unloadedToken);
    if (slot.themeToken.value) slot.indicator.ActualThemeChanged(slot.themeToken);
    restore([&] { ReserveMargin(nullptr, 0); });
    restore([&] {
        auto children = slot.parent.Children();
        uint32_t index;
        if (children.IndexOf(slot.overlay ? UIElement(slot.overlay) : UIElement(slot.indicator), index)) {
            children.RemoveAt(index);
        }
    });
    if (auto grid = slot.parent.try_as<Controls::Grid>()) {
        while (slot.appliedTrackChanges > 0) {
            const auto& change = slot.trackChanges[--slot.appliedTrackChanges];
            restore([&] {
                uint32_t index;
                if (grid.Children().IndexOf(change.child, index) &&
                    winrt::unbox_value<int>(change.child.GetValue(change.property)) == change.applied) {
                    change.original.Restore(change.child, change.property);
                }
            });
        }
        restore([&] {
            uint32_t index;
            if (slot.column && grid.ColumnDefinitions().IndexOf(slot.column, index)) {
                grid.ColumnDefinitions().RemoveAt(index);
            } else if (slot.row && grid.RowDefinitions().IndexOf(slot.row, index)) {
                grid.RowDefinitions().RemoveAt(index);
            }
        });
    }
    slot = TaskbarMarkerSlot{window};
}

bool TaskbarMarkerSlot::Attach(FrameworkElement const& root, Controls::Grid const& frameGrid,
                               FrameworkElement const& repeater, MarkerPlacement position,
                               bool vertical) {
    auto& slot = *this;
    const bool custom = position == MarkerPlacement::BeforeCustom ||
                        position == MarkerPlacement::AfterCustom;
    const bool usesTrayAnchor = position >= MarkerPlacement::BeforeClock &&
                                position <= MarkerPlacement::AfterShowDesktop;
    auto tray = FindTaskbarVisual(root, [](FrameworkElement const& element) {
        return element.Name() == L"SystemTrayFrameGrid";
    }, 18).try_as<Controls::Panel>();
    auto stack = tray.try_as<Controls::StackPanel>();
    FrameworkElement trayAnchor{nullptr};
    const bool afterTrayAnchor = position == MarkerPlacement::AfterClock ||
                                 position == MarkerPlacement::AfterQuickSettings ||
                                 position == MarkerPlacement::AfterShowDesktop ||
                                 position == MarkerPlacement::AfterCustom;
    auto contains = [](DependencyObject const& ancestor, DependencyObject child) {
        for (; child; child = Media::VisualTreeHelper::GetParent(child)) {
            if (child == ancestor) return true;
        }
        return false;
    };
    FrameworkElement customAnchor{nullptr};
    auto overlayGrid = frameGrid;
    if (custom) {
        const auto setting = StringSetting::make(L"Markers.customTarget");
        const auto match = FindCustomTaskbarTarget(root, setting.get(), L"marker", !slot.parent || slot.customAnchor);
        if (!match.valid) {
            Remove();
            return true;
        }
        customAnchor = match.element;
        if (customAnchor && customAnchor != tray && contains(tray, customAnchor)) {
            trayAnchor = customAnchor;
        } else if (customAnchor && frameGrid && !contains(frameGrid, customAnchor)) {
            // A relocated taskbar control can be beside the frame, outside its repeater.
            for (auto parent = Media::VisualTreeHelper::GetParent(frameGrid); parent;
                 parent = Media::VisualTreeHelper::GetParent(parent)) {
                if (auto grid = parent.try_as<Controls::Grid>(); grid && contains(grid, customAnchor)) {
                    overlayGrid = grid;
                    break;
                }
            }
        }
    } else if (usesTrayAnchor) {
        const bool showDesktop = position == MarkerPlacement::BeforeShowDesktop ||
                                 position == MarkerPlacement::AfterShowDesktop;
        const bool quickSettings = position == MarkerPlacement::BeforeQuickSettings ||
                                   position == MarkerPlacement::AfterQuickSettings;
        trayAnchor = FindTaskbarVisual(tray, [&](FrameworkElement const& element) {
            const auto name = element.Name();
            if (showDesktop) return name == L"ShowDesktopStack";
            if (quickSettings) return name == L"ControlCenterButton";
            return name == L"NotificationCenterButton";
        });
        if (!trayAnchor && !showDesktop && !quickSettings) {
            trayAnchor = FindTaskbarVisual(tray, [](FrameworkElement const& element) {
                return element.Name() == L"ClockButton";
            });
        }
    }
    if (trayAnchor || usesTrayAnchor) {
        while (trayAnchor && Media::VisualTreeHelper::GetParent(trayAnchor) != tray) {
            if (trayAnchor.Visibility() != Visibility::Visible) break;
            trayAnchor = Media::VisualTreeHelper::GetParent(trayAnchor).try_as<FrameworkElement>();
        }
        if (trayAnchor && trayAnchor.Visibility() != Visibility::Visible) {
            trayAnchor = nullptr;
        }
        if (!trayAnchor && usesTrayAnchor) {
            position = MarkerPlacement::TrailingEdge;
        }
    }

    const bool leading = position == MarkerPlacement::LeadingEdge;
    const bool trailing = position == MarkerPlacement::TrailingEdge;
    bool inTray = !!trayAnchor;
    bool edgeReady = true;
    if (leading || trailing) {
        const double rootLength = vertical ? root.ActualHeight() : root.ActualWidth();
        edgeReady = tray && tray.IsLoaded() && rootLength > 0;
        if (edgeReady) {
            const auto bounds = tray.TransformToVisual(root).TransformBounds(
                {0, 0, static_cast<float>(tray.ActualWidth()), static_cast<float>(tray.ActualHeight())});
            const double start = vertical ? bounds.Y : bounds.X;
            const double length = vertical ? bounds.Height : bounds.Width;
            // A mirrored root measures X from the physical right.
            const bool fromOrigin =
                leading != (!vertical && root.FlowDirection() == FlowDirection::RightToLeft);
            edgeReady = length > 0;
            inTray = edgeReady && (fromOrigin ? start <= 1 : start + length >= rootLength - 1);
        }
    }
    Controls::Panel parent = inTray ? tray : overlayGrid;
    auto layout = inTray ? FrameworkElement(tray) : repeater;
    const bool mirrored = layout && !vertical && layout.FlowDirection() == FlowDirection::RightToLeft;
    if (!parent || !parent.IsLoaded() || !layout ||
        (inTray && stack && (stack.Orientation() == Controls::Orientation::Vertical) != vertical)) {
        Remove();
        return false;
    }
    if (slot.parent == parent && slot.repeater == repeater &&
        slot.trayAnchor == trayAnchor && slot.customAnchor == customAnchor && slot.position == position &&
        slot.vertical == vertical && slot.mirrored == mirrored) {
        auto children = parent.Children();
        uint32_t index;
        if (children.IndexOf(slot.overlay ? UIElement(slot.overlay) : UIElement(slot.indicator), index)) {
            if (!inTray || !stack) return edgeReady;
            uint32_t anchorIndex;
            if (trayAnchor) {
                if (children.IndexOf(trayAnchor, anchorIndex) &&
                    (afterTrayAnchor ? index == anchorIndex + 1 : index + 1 == anchorIndex)) {
                    return edgeReady;
                }
            } else if (trailing != mirrored ? index + 1 == children.Size() : index == 0) {
                return edgeReady;
            }
        }
    }
    Remove();

    auto indicator = CreateTaskbarIndicator(kStandaloneMarkerName);
    indicator.FlowDirection(FlowDirection::LeftToRight);
    Controls::TextBlock markerText;
    markerText.TextWrapping(vertical ? TextWrapping::Wrap : TextWrapping::NoWrap);
    markerText.TextTrimming(vertical ? TextTrimming::None : TextTrimming::CharacterEllipsis);
    markerText.TextAlignment(TextAlignment::Center);
    markerText.FontSize(12);
    Controls::Canvas strip;
    strip.Children().Append(markerText);
    indicator.Child(strip);
    indicator.HorizontalAlignment(HorizontalAlignment::Center);
    indicator.VerticalAlignment(VerticalAlignment::Center);

    slot.vertical = vertical;
    slot.position = position;
    slot.mirrored = mirrored;
    slot.customAnchor = customAnchor;
    slot.nativeTray = tray;
    slot.repeater = repeater;
    if (inTray) {
        slot.taskbarRoot = root;
        const bool atCollectionEnd = trailing != slot.mirrored;
        if (stack) {
            auto children = stack.Children();
            uint32_t index = atCollectionEnd ? children.Size() : 0;
            if (trayAnchor && !children.IndexOf(trayAnchor, index)) return false;
            slot.parent = tray;
            slot.indicator = indicator;
            children.InsertAt(index + (trayAnchor && afterTrayAnchor), indicator);
        } else if (auto grid = tray.try_as<Controls::Grid>()) {
            auto columns = grid.ColumnDefinitions();
            auto rows = grid.RowDefinitions();
            const int trackCount = vertical ? rows.Size() : columns.Size();
            if (trackCount < 2) return false;
            int index = atCollectionEnd ? trackCount : 0;
            if (trayAnchor) {
                const int start = vertical ? Controls::Grid::GetRow(trayAnchor)
                                           : Controls::Grid::GetColumn(trayAnchor);
                const int span = vertical ? Controls::Grid::GetRowSpan(trayAnchor)
                                          : Controls::Grid::GetColumnSpan(trayAnchor);
                index = std::min(start + (afterTrayAnchor ? span : 0), trackCount);
            }
            slot.parent = tray;
            slot.indicator = indicator;
            // Record Explorer's assignments before making any edits. A
            // spanning child keeps covering the same native tracks.
            const auto positionProperty = vertical ? Controls::Grid::RowProperty()
                                                   : Controls::Grid::ColumnProperty();
            const auto spanProperty = vertical ? Controls::Grid::RowSpanProperty()
                                               : Controls::Grid::ColumnSpanProperty();
            for (auto const& element : tray.Children()) {
                auto child = element.try_as<FrameworkElement>();
                if (!child) continue;
                const int start = vertical ? Controls::Grid::GetRow(child)
                                           : Controls::Grid::GetColumn(child);
                const int span = vertical ? Controls::Grid::GetRowSpan(child)
                                          : Controls::Grid::GetColumnSpan(child);
                if (start >= index || span > index - start) {
                    const bool move = start >= index;
                    auto& change = slot.trackChanges.emplace_back(
                        child, move ? positionProperty : spanProperty, TaskbarLayoutValue{},
                        (move ? start : span) + 1);
                    change.original.Capture(child, change.property);
                }
            }
            const GridLength autoSize{1, GridUnitType::Auto};
            if (vertical) {
                Controls::RowDefinition row;
                row.Height(autoSize);
                slot.row = row;
                rows.InsertAt(index, row);
                Controls::Grid::SetRow(indicator, index);
                Controls::Grid::SetColumnSpan(indicator, std::max(1u, columns.Size()));
            } else {
                Controls::ColumnDefinition column;
                column.Width(autoSize);
                slot.column = column;
                columns.InsertAt(index, column);
                Controls::Grid::SetColumn(indicator, index);
                Controls::Grid::SetRowSpan(indicator, std::max(1u, rows.Size()));
            }
            for (const auto& change : slot.trackChanges) {
                change.child.SetValue(change.property, winrt::box_value(change.applied));
                ++slot.appliedTrackChanges;
            }
            tray.Children().Append(indicator);
        } else {
            return false;
        }
        slot.trayAnchor = trayAnchor;
        slot.after = afterTrayAnchor != slot.mirrored;
    } else {
        Controls::Canvas overlay;
        overlay.Name(kMarkerOverlayName);
        overlay.FlowDirection(FlowDirection::LeftToRight);
        overlay.IsHitTestVisible(false);
        Controls::Canvas::SetZIndex(overlay, 100);
        Controls::Grid::SetColumnSpan(overlay, std::max(1u, overlayGrid.ColumnDefinitions().Size()));
        Controls::Grid::SetRowSpan(overlay, std::max(1u, overlayGrid.RowDefinitions().Size()));
        overlay.Children().Append(indicator);
        slot.parent = overlayGrid;
        slot.overlay = overlay;
        slot.indicator = indicator;
        const bool after = position == MarkerPlacement::AfterStart ||
                           position == MarkerPlacement::AfterSearch ||
                           position == MarkerPlacement::AfterTaskView ||
                           position == MarkerPlacement::AfterWidgets ||
                           position == MarkerPlacement::AfterFirstApp ||
                           position == MarkerPlacement::AfterApps ||
                           position == MarkerPlacement::AfterCustom;
        slot.after = leading || trailing ? trailing : after != slot.mirrored;
        overlayGrid.Children().Append(overlay);
    }
    if (slot.overlay || custom || !vertical) {
        slot.layoutToken = slot.parent.LayoutUpdated([this](auto const&, auto const&) {
            if (g_unloading) return;
            if (CustomAnchorUnavailable() && !customRetryQueued) {
                customRetryQueued = SetTimer(window, reinterpret_cast<UINT_PTR>(this), 500, nullptr) != 0;
            }
            if ((overlay || this->customAnchor || preferredNameWidth > 0) && !layoutQueued) {
                layoutQueued = true;
                PostTaskbarUpdate(window, TaskbarUpdate::SlotLayout);
            }
        });
    }
    if (vertical) {
        auto sizeOwner = slot.overlay ? FrameworkElement(slot.overlay) : FrameworkElement(slot.parent);
        slot.sizeToken = sizeOwner.SizeChanged([window = window](auto const&, SizeChangedEventArgs const& args) {
            if (args.NewSize().Width != args.PreviousSize().Width) PostTaskbarUpdate(window, TaskbarUpdate::Render);
        });
    }
    slot.text = markerText;
    slot.unloadedToken = slot.parent.Unloaded([this](auto const&, auto const&) {
        PostTaskbarUpdate(window, TaskbarUpdate::Discover);
    });
    // Inactive markers use a dimmed copy of the theme's text color.
    slot.themeToken = slot.indicator.ActualThemeChanged([this](auto const&, auto const&) {
        PostTaskbarUpdate(window, TaskbarUpdate::Render);
    });
    return edgeReady;
}

void TaskbarMarkerSlot::UpdateOverlay() {
    auto& slot = *this;
    if (!slot.overlay) return;
    slot.layoutQueued = false;
    const double length = slot.vertical ? slot.overlay.ActualHeight() : slot.overlay.ActualWidth();
    const double thickness = slot.vertical ? slot.overlay.ActualWidth() : slot.overlay.ActualHeight();
    const auto position = slot.position;
    const bool leading = position == MarkerPlacement::LeadingEdge;
    const bool trailing = position == MarkerPlacement::TrailingEdge;
    const bool custom = position == MarkerPlacement::BeforeCustom || position == MarkerPlacement::AfterCustom;
    const bool fitDesktopName = slot.preferredNameWidth > 0;

    struct Item {
        FrameworkElement element;
        double start;
        double end;
        bool app;
        bool tray;
    };
    std::vector<Item> items;
    auto addItem = [&](FrameworkElement const& item, bool app, bool tray) {
        if (!item || item.Visibility() != Visibility::Visible) return;
        auto bounds = item.TransformToVisual(slot.overlay).TransformBounds(
            {0, 0, static_cast<float>(item.ActualWidth()), static_cast<float>(item.ActualHeight())});
        const double size = slot.vertical ? bounds.Height : bounds.Width;
        if (!std::isfinite(size) || size < 0.5) return;
        const double start = slot.vertical ? bounds.Y : bounds.X;
        // The repeater keeps unrealized/animating entries far outside the taskbar.
        if (!std::isfinite(start) || start + size <= 0 || start >= length) return;
        items.push_back({item, start, start + size, app, tray});
    };
    int children = Media::VisualTreeHelper::GetChildrenCount(slot.repeater);
    for (int i = 0; (slot.extent > 0 || fitDesktopName) && i < children; ++i) {
        auto item = Media::VisualTreeHelper::GetChild(slot.repeater, i).try_as<FrameworkElement>();
        if (!item || item.Visibility() != Visibility::Visible) continue;
        const auto name = winrt::get_class_name(item);
        const bool app = name == L"Taskbar.TaskListButton";
        const bool tray = name == L"Taskbar.SystemTrayFrame" ||
                          item.Name() == L"SystemTrayFrame" ||
                          (name == L"Taskbar.TaskbarExtensionElement" &&
                           !!FindTaskbarVisual(item, [](FrameworkElement const& child) {
                               return child.Name() == L"SystemTrayFrameGrid";
                           }, 6));
        addItem(item, app, tray);
    }
    FrameworkElement customLayoutItem = slot.customAnchor;
    bool customInRepeater = false;
    if (custom && (slot.extent > 0 || fitDesktopName)) {
        for (auto child = DependencyObject(slot.customAnchor); child;) {
            auto parent = Media::VisualTreeHelper::GetParent(child);
            if (parent == slot.repeater) {
                customLayoutItem = child.try_as<FrameworkElement>();
                customInRepeater = true;
                break;
            }
            child = parent;
        }
        if (!customInRepeater) addItem(customLayoutItem, false, false);
    }
    if (((custom && slot.extent > 0) || fitDesktopName) && slot.nativeTray && !std::ranges::any_of(items, &Item::tray)) {
        addItem(slot.nativeTray, false, true);
    }
    std::ranges::sort(items, {}, &Item::start);
    double rowSpace = length;
    if (fitDesktopName && length > 0) {
        double occupiedEnd = 0;
        for (const auto& item : items) {
            const double end = std::min(item.end, length);
            rowSpace -= std::max(0.0, end - std::max(occupiedEnd, item.start));
            occupiedEnd = std::max(occupiedEnd, end);
        }
    }
    if (slot.mirrored) std::ranges::reverse(items);

    const Item* anchor = nullptr;
    for (auto const& item : items) {
        if (custom) {
            if (item.element != customLayoutItem) continue;
            anchor = &item;
            break;
        }
        if (item.tray) continue;
        if (leading || trailing) {
            if (!anchor || (leading && item.start < anchor->start) ||
                (trailing && item.end > anchor->end)) {
                anchor = &item;
            }
            continue;
        }
        if (item.app && (position == MarkerPlacement::BeforeApps ||
                         position == MarkerPlacement::AfterFirstApp ||
                         position == MarkerPlacement::AfterApps)) {
            anchor = &item;
            if (position != MarkerPlacement::AfterApps) break;
            continue;
        }
        auto match = FindTaskbarVisual(item.element, [&](FrameworkElement const& child) {
            const auto id = Automation::AutomationProperties::GetAutomationId(child);
            const auto name = child.Name();
            const auto type = winrt::get_class_name(child);
            switch (position) {
                case MarkerPlacement::BeforeStart:
                case MarkerPlacement::AfterStart:
                    return id == L"StartButton" || name == L"StartButton";
                case MarkerPlacement::BeforeSearch:
                case MarkerPlacement::AfterSearch:
                    return type == L"Taskbar.SearchBoxButton" ||
                           type == L"Taskbar.SearchBoxLaunchListButton" ||
                           type == L"SearchUx.SearchUI.SearchButtonControl" ||
                           type == L"SearchUx.SearchUI.SearchBoxButton" ||
                           type == L"SearchUx.SearchUI.SearchIconButton" ||
                           name == L"SearchBoxButton" || name == L"SearchIconButton";
                case MarkerPlacement::BeforeTaskView:
                case MarkerPlacement::AfterTaskView:
                    return id == L"TaskViewButton" || name == L"TaskViewButton";
                case MarkerPlacement::BeforeWidgets:
                case MarkerPlacement::AfterWidgets:
                    return id == L"WidgetsButton" || name == L"WidgetsButton" ||
                           type == L"Taskbar.WidgetsButton";
                default:
                    return false;
            }
        }, 5);
        if (match && match.Visibility() == Visibility::Visible) {
            anchor = &item;
            break;
        }
    }

    // A secondary taskbar can omit a button type or have no app buttons yet.
    if (!anchor && !leading && !trailing && !custom) {
        for (const auto& item : items) {
            if (!item.tray &&
                (!anchor || (slot.after ? item.end > anchor->end : item.start < anchor->start))) {
                anchor = &item;
            }
        }
    }
    double nameSpace = 0;
    if (fitDesktopName) {
        const bool towardEnd = leading || (!trailing && (!anchor || slot.after));
        const double edge = leading ? 0 : trailing ? length : anchor
            ? (towardEnd ? anchor->end : anchor->start) : 0;
        auto gap = [&](bool trayOnly) {
            double boundary = towardEnd ? length : 0;
            for (const auto& item : items) {
                if (trayOnly && !item.tray) continue;
                if (towardEnd && item.end > edge) boundary = std::min(boundary, std::max(edge, item.start));
                if (!towardEnd && item.start < edge) boundary = std::max(boundary, std::min(edge, item.end));
            }
            return towardEnd ? boundary - edge : edge - boundary;
        };
        nameSpace = gap(false);
        // The native row can reflow into unused space. Its item widths exclude our margin.
        if (anchor && (!custom || customInRepeater) && !slot.marginOverwritten) {
            nameSpace = std::max(nameSpace, rowSpace);
        }
        if (leading || trailing) nameSpace = std::min(nameSpace, gap(true));
        if (custom && !anchor) nameSpace = 0;
        FitNameWidth(nameSpace, thickness);
    }
    double start = trailing ? length - slot.extent : 0;
    double reserve = 0;
    if (anchor && (leading || trailing)) {
        const double oldReserve = anchor->element == slot.anchor && !slot.marginOverwritten
                                      ? slot.reserved : 0;
        const double available = trailing ? length - anchor->end : anchor->start;
        reserve = std::clamp(slot.extent - available + oldReserve, 0.0, slot.extent);
        if (available + 0.5 < slot.extent && reserve <= oldReserve + 0.1) {
            reserve = slot.extent;
        }
    } else if (anchor) {
        start = slot.after ? anchor->end : anchor->start - slot.extent;
        // Other mods can own the layout outside the repeater. Use the available gap there.
        if (!custom || customInRepeater) reserve = slot.extent;
    }
    ReserveMargin(anchor ? anchor->element : nullptr, reserve);

    // Test the text inside the reserved slot. Negative padding explicitly
    // allows the text outside it to overlap nearby controls.
    constexpr double layoutTolerance = 1;
    const double textStart = start + std::max(0.0, slot.textStart);
    const double textEnd = start + std::min(slot.extent, slot.textEnd);
    const auto obstacle = std::ranges::find_if(items, [&](const Item& item) {
        return textStart + layoutTolerance < item.end &&
               textEnd - layoutTolerance > item.start;
    });
    const bool withinTaskbar = textStart >= -layoutTolerance && textEnd <= length + layoutTolerance;
    const bool visible = slot.extent > 0 && (!custom || anchor) && obstacle == items.end() && withinTaskbar;
    if (custom) {
        const bool blocked = anchor && (slot.extent > 0 || fitDesktopName) && !visible;
        if (blocked && !slot.customPlacementBlocked) {
            if (fitDesktopName && slot.extent <= 0) {
                Wh_Log(L"Custom desktop name has %.1f DIPs of available space beside its target", nameSpace);
            } else if (!withinTaskbar) {
                Wh_Log(L"Custom marker range %.1f to %.1f DIPs is outside the taskbar range 0 to %.1f DIPs",
                       textStart, textEnd, length);
            } else {
                Wh_Log(L"Custom marker range %.1f to %.1f DIPs overlaps %s#%s at %.1f to %.1f DIPs",
                       textStart, textEnd, winrt::get_class_name(obstacle->element).c_str(),
                       obstacle->element.Name().c_str(), obstacle->start, obstacle->end);
            }
        }
        slot.customPlacementBlocked = blocked;
    }
    auto visibility = visible ? Visibility::Visible : Visibility::Collapsed;
    if (slot.indicator.Visibility() != visibility) slot.indicator.Visibility(visibility);
    if (visible) {
        const double cross = (thickness -
                              (slot.vertical ? slot.indicator.Width() : slot.indicator.Height())) / 2;
        const double left = slot.vertical ? cross : start;
        const double top = slot.vertical ? start : cross;
        if (Controls::Canvas::GetLeft(slot.indicator) != left) {
            Controls::Canvas::SetLeft(slot.indicator, left);
        }
        if (Controls::Canvas::GetTop(slot.indicator) != top) {
            Controls::Canvas::SetTop(slot.indicator, top);
        }
    }
    // Repeater transitions can keep moving items after LayoutUpdated stops.
    if (slot.settleRetries > 0) {
        SetTimer(window, reinterpret_cast<UINT_PTR>(this), 180, nullptr);
    }
}

void TaskbarMarkerSlot::RenderContent(DesktopSnapshot const& snapshot, int count) {
    auto& slot = *this;
    if (!slot.text) return;
    slot.preferredNameWidth = 0;
    if (count < g_settings.minimumCount) {
        slot.extent = 0;
        slot.indicator.Visibility(Visibility::Collapsed);
        return;
    }

    const auto content = BuildMarkerContent(g_settings, snapshot.currentDesktopNumber,
                                            count, snapshot.desktopNames);
    const auto layout = BuildIndicatorLayout(slot.text, content);
    slot.padding = g_settings.padding;
    ApplyMarkerOffset(slot.indicator, slot.vertical);
    slot.settleRetries = 4;
    slot.canAcceptMargin = true;

    double availableThickness = slot.parent.ActualHeight();
    double textLength;
    double textThickness;
    if (slot.vertical) {
        availableThickness = slot.overlay ? slot.overlay.ActualWidth() : 0;
        if (availableThickness <= 0) availableThickness = PanelContentWidth(slot.parent);
        if (auto root = slot.parent.XamlRoot(); root && root.Size().Width > 0) {
            const auto rootWidth = root.Size().Width;
            availableThickness = availableThickness > 0
                ? std::min<double>(availableThickness, rootWidth) : rootWidth;
        }
        const auto size = LayoutVerticalMarkerText(slot.text, layout, availableThickness);
        textLength = size.Height;
        textThickness = size.Width;
    } else {
        const double width = std::max(1.0, std::ceil(layout.labelWidth));
        SetIndicatorTextBlockContent(slot.text, layout);
        if (g_settings.indicatorMode == IndicatorMode::DesktopName) {
            slot.preferredNameWidth = std::min(width, 240.0);
            const auto ellipsisWidth = MeasureSingleRunTextWidth(slot.text, L"\u2026", GetConfiguredIndicatorFontWeight());
            slot.minNameWidth = std::min(slot.preferredNameWidth, std::ceil(ellipsisWidth));
            slot.nameLayoutDirty = true;
            return;
        }
        slot.text.Width(width);
        slot.text.Measure({static_cast<float>(width), std::numeric_limits<float>::infinity()});
        textLength = width;
        textThickness = std::ceil(slot.text.DesiredSize().Height);
    }
    LayoutContent(textLength, textThickness, availableThickness);
}

void TaskbarMarkerSlot::FitNameWidth(double availableSpace, double availableThickness) {
    const double positivePadding = std::max(0, padding.nearTarget) + std::max(0, padding.farFromTarget);
    const double width = std::min(preferredNameWidth, std::floor(availableSpace - positivePadding));
    if (width < std::max(1.0, minNameWidth)) {
        extent = 0;
        if (indicator.Visibility() != Visibility::Collapsed) indicator.Visibility(Visibility::Collapsed);
        return;
    }
    if (!nameLayoutDirty && extent > 0 && text.Width() == width) return;

    text.Width(width);
    text.Measure({static_cast<float>(width), std::numeric_limits<float>::infinity()});
    LayoutContent(width, std::ceil(text.DesiredSize().Height), availableThickness);
    nameLayoutDirty = false;
}

void TaskbarMarkerSlot::UpdateTrayNameWidth() {
    if (!taskbarRoot || taskbarRoot.ActualWidth() <= 0 || parent.ActualWidth() <= 0) return;

    const auto boundsInTaskbar = [&](FrameworkElement const& element) {
        return element.TransformToVisual(taskbarRoot).TransformBounds(
            {0, 0, static_cast<float>(element.ActualWidth()), static_cast<float>(element.ActualHeight())});
    };
    const auto trayBounds = boundsInTaskbar(parent);
    const double trayStart = trayBounds.X;
    const double trayEnd = trayStart + trayBounds.Width;
    if (!std::isfinite(trayEnd) || trayBounds.Width <= 0) return;
    const double trayCenter = (trayStart + trayEnd) / 2;
    const double length = taskbarRoot.ActualWidth();
    double leftLimit = 0;
    double rightLimit = length;
    if (repeater) {
        DependencyObject trayItem = parent;
        while (trayItem) {
            auto owner = Media::VisualTreeHelper::GetParent(trayItem);
            if (owner == repeater) break;
            trayItem = owner;
        }
        const int count = Media::VisualTreeHelper::GetChildrenCount(repeater);
        for (int i = 0; i < count; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
            if (!child || child == trayItem || child.Visibility() != Visibility::Visible || child.ActualWidth() <= 0) {
                continue;
            }
            const auto bounds = boundsInTaskbar(child);
            const double start = bounds.X;
            const double end = start + bounds.Width;
            if (!std::isfinite(end) || end <= 0 || start >= length) continue;
            if ((start + end) / 2 < trayCenter) leftLimit = std::max(leftLimit, end);
            else rightLimit = std::min(rightLimit, start);
        }
    }

    // The pinned tray grows inward. Add back our arranged width so reflow does not reduce the budget twice.
    const double gap = trayStart < length - trayEnd ? rightLimit - trayEnd : trayStart - leftLimit;
    const double ownWidth = indicator.Visibility() == Visibility::Visible ? indicator.ActualWidth() : 0;
    FitNameWidth(gap + ownWidth, parent.ActualHeight());
}

void TaskbarMarkerSlot::LayoutContent(double textLength, double textThickness, double availableThickness) {
    auto& slot = *this;
    const double thickness = availableThickness > 0 ? std::min(textThickness, availableThickness)
                                                    : textThickness;
    const bool nearAtStart = slot.position == MarkerPlacement::LeadingEdge ||
                             (slot.position != MarkerPlacement::TrailingEdge && slot.after);
    const auto [leadingPadding, trailingPadding] = slot.padding.InLayoutOrder(nearAtStart);
    // Keep at least one DIP of the text inside even if both values are negative.
    slot.textStart = std::max<double>(1 - textLength, leadingPadding);
    slot.textEnd = slot.textStart + textLength;
    slot.extent = std::max(1.0, slot.textEnd + std::max<double>(1 - textLength, trailingPadding));
    slot.indicator.Width(slot.vertical ? thickness : slot.extent);
    slot.indicator.Height(slot.vertical ? slot.extent : thickness);
    if (!slot.vertical) Controls::Canvas::SetLeft(slot.text, slot.textStart);
    // On a taskbar thinner than the text, center the text in the clipped box.
    Controls::Canvas::SetTop(slot.text, slot.vertical ? slot.textStart : (thickness - textThickness) / 2);
    // The clip limits the cross axis and leaves room for the signed padding
    // on the axis along the taskbar.
    const auto clipStart = static_cast<float>(std::min(0.0, slot.textStart));
    const auto clipLength =
        static_cast<float>(std::max(slot.extent, slot.textEnd)) - clipStart;
    const auto clipThickness = static_cast<float>(thickness);
    Media::RectangleGeometry clip;
    clip.Rect(slot.vertical ? winrt::Windows::Foundation::Rect{0, clipStart, clipThickness, clipLength}
                            : winrt::Windows::Foundation::Rect{clipStart, 0, clipLength, clipThickness});
    slot.indicator.Clip(clip);
    if (!slot.overlay) slot.indicator.Visibility(Visibility::Visible);
}

bool TaskbarMarkerSlot::Invalidate(bool placementChanged, bool vertical) {
    auto layout = overlay ? repeater : parent;
    const bool mirrored = layout && !vertical && layout.FlowDirection() == FlowDirection::RightToLeft;
    if (placementChanged ||
        (parent && (this->vertical != vertical || this->mirrored != mirrored || !parent.IsLoaded()))) {
        Remove();
        return true;
    }
    return false;
}

bool TaskbarMarkerSlot::CustomAnchorUnavailable() const {
    if (position != MarkerPlacement::BeforeCustom && position != MarkerPlacement::AfterCustom) return false;
    if (!customAnchor || !customAnchor.IsLoaded()) return true;

    bool withinTrayAnchor = !trayAnchor;
    for (auto current = DependencyObject(customAnchor); current;
         current = Media::VisualTreeHelper::GetParent(current)) {
        if (auto visual = current.try_as<UIElement>(); visual && visual.Visibility() != Visibility::Visible) {
            return true;
        }
        if (!trayAnchor && current == nativeTray && customAnchor != nativeTray) return true;
        if (current == trayAnchor) withinTrayAnchor = true;
        if (current == parent) return !withinTrayAnchor;
    }
    return true;
}

bool TaskbarMarkerSlot::RefreshOverlay() {
    layoutQueued = false;
    if (!indicator) return true;
    if (CustomAnchorUnavailable()) {
        ReserveMargin(nullptr, 0);
        if (indicator.Visibility() != Visibility::Collapsed) indicator.Visibility(Visibility::Collapsed);
        return true;
    }
    if (overlay) {
        if (!parent.IsLoaded() || !repeater.IsLoaded()) {
            Remove();
            return false;
        }
        UpdateOverlay();
    } else if (preferredNameWidth > 0) {
        UpdateTrayNameWidth();
    }
    return true;
}

bool TaskbarMarkerSlot::Render(DesktopSnapshot const& snapshot, int count) {
    if (CustomAnchorUnavailable()) return RefreshOverlay();
    {
        std::lock_guard lock(g_settingsMutex);
        RenderContent(snapshot, count);
    }
    return RefreshOverlay();
}

bool TaskbarMarkerSlot::HandleTimer(HWND window, UINT_PTR timer) {
    if (timer != reinterpret_cast<UINT_PTR>(this)) return false;
    KillTimer(window, timer);
    if (std::exchange(customRetryQueued, false) && !g_unloading) {
        PostTaskbarUpdate(window, TaskbarUpdate::Discover);
    } else if (!g_unloading && settleRetries > 0) {
        --settleRetries;
        PostTaskbarUpdate(window, TaskbarUpdate::SlotLayout);
    }
    return true;
}

bool AttachBadgeSlot(HWND window, TaskbarBadgeSlot& slot, FrameworkElement const& root,
                     Controls::Grid const& frameGrid, FrameworkElement const& repeater,
                     BadgePlacement placement) {
    FrameworkElement target{nullptr};
    const bool fitToTarget = placement != BadgePlacement::TaskView;
    std::wstring customTarget;
    if (placement == BadgePlacement::Custom) {
        const auto setting = StringSetting::make(L"Badge.customTarget");
        customTarget = setting.get();
        const auto match = FindCustomTaskbarTarget(root, customTarget, L"badge", !slot.parent || slot.target);
        if (!match.valid) {
            RemoveBadgeSlot(slot);
            return true;
        }
        target = match.element;
    } else {
        target = FindTaskbarVisual(repeater, [&](FrameworkElement const& element) {
            const auto id = Automation::AutomationProperties::GetAutomationId(element);
            const auto name = element.Name();
            bool matches = false;
            switch (placement) {
                case BadgePlacement::TaskView:
                    matches = id == L"TaskViewButton" || name == L"TaskViewButton";
                    break;
                case BadgePlacement::Start:
                    matches = id == L"StartButton" || name == L"StartButton" || name == L"LaunchListButton";
                    break;
                default:
                    break;
            }
            return matches && IsVisibleTaskbarTarget(element, root);
        }, placement == BadgePlacement::TaskView ? 2 : 6);
    }

    Controls::Grid host{nullptr};
    if (target && placement == BadgePlacement::TaskView) {
        host = FindTaskbarVisual(target, [](FrameworkElement const& element) {
            return !!element.try_as<Controls::Grid>();
        }, 4).try_as<Controls::Grid>();
        // Keep the default corner anchored to Task View's button grid.
        if (host) target = host;
    }
    for (auto element = DependencyObject(target); !host && element; element = Media::VisualTreeHelper::GetParent(element)) {
        host = element.try_as<Controls::Grid>();
    }
    // An empty overlay can watch for a target that appears after the taskbar loads.
    if (!host) host = root.try_as<Controls::Grid>();
    if (!host) host = frameGrid;
    if (!host || !host.IsLoaded()) {
        RemoveBadgeSlot(slot);
        return false;
    }
    if (slot.parent == host && slot.target == target && slot.fitToTarget == fitToTarget) {
        slot.customTarget = std::move(customTarget);
        return !!target;
    }
    RemoveBadgeSlot(slot);

    Controls::Canvas overlay;
    overlay.Name(kBadgeOverlayName);
    overlay.IsHitTestVisible(false);
    overlay.FlowDirection(FlowDirection::LeftToRight);
    Controls::Grid::SetColumnSpan(overlay, std::max(1u, host.ColumnDefinitions().Size()));
    Controls::Grid::SetRowSpan(overlay, std::max(1u, host.RowDefinitions().Size()));
    Controls::Canvas::SetZIndex(overlay, 100);
    Controls::Canvas corner;
    corner.Visibility(Visibility::Collapsed);
    auto indicator = CreateTaskbarIndicator(L"VirtualDesktopIndicatorBadge");
    corner.Children().Append(indicator);
    overlay.Children().Append(corner);
    slot = {.parent = host, .target = target, .overlay = overlay, .corner = corner, .indicator = indicator,
            .customTarget = std::move(customTarget), .fitToTarget = fitToTarget};
    host.Children().Append(overlay);
    slot.themeChanged = indicator.ActualThemeChanged([window](auto const&, auto const&) {
        PostTaskbarUpdate(window, TaskbarUpdate::Render);
    });
    slot.unloaded = host.Unloaded([window](auto const&, auto const&) {
        PostTaskbarUpdate(window, TaskbarUpdate::Discover);
    });
    slot.layoutUpdated = host.LayoutUpdated([window, &slot](auto const&, auto const&) {
        if (slot.layoutQueued || g_unloading) return;
        slot.layoutQueued = true;
        PostTaskbarUpdate(window, TaskbarUpdate::SlotLayout);
    });
    if (target) {
        slot.targetSizeChanged = target.SizeChanged([window](auto const&, auto const&) {
            PostTaskbarUpdate(window, TaskbarUpdate::Render);
        });
    }
    return !!target;
}

bool PositionBadgeSlot(TaskbarBadgeSlot& slot) {
    slot.layoutQueued = false;
    if (!slot.parent) return true;
    bool targetReady = IsVisibleTaskbarTarget(slot.target, slot.parent);
    const bool badgeVisible = slot.indicator.Visibility() == Visibility::Visible;
    if (targetReady && badgeVisible && !slot.customTarget.empty()) {
        // A layout change can add a second visible match while the original stays loaded.
        const auto xamlRoot = slot.parent.XamlRoot();
        const auto root = xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>() : nullptr;
        targetReady = FindCustomTaskbarTarget(root, slot.customTarget, L"badge", false).element == slot.target;
    }
    bool show = targetReady && badgeVisible;
    if (show) {
        const auto bounds = slot.target == slot.parent
            ? winrt::Windows::Foundation::Rect{
                0, 0, static_cast<float>(slot.overlay.ActualWidth()), static_cast<float>(slot.overlay.ActualHeight())}
            : slot.target.TransformToVisual(slot.overlay).TransformBounds(
                {0, 0, static_cast<float>(slot.target.ActualWidth()), static_cast<float>(slot.target.ActualHeight())});
        show = bounds.Width > 0 && bounds.Height > 0 &&
            (!slot.fitToTarget || (slot.badgeVisual.size.Width <= bounds.Width && slot.badgeVisual.size.Height <= bounds.Height));
        if (show) {
            const double left = bounds.X + (slot.corner.HorizontalAlignment() == HorizontalAlignment::Right ? bounds.Width : 0);
            const double top = bounds.Y + (slot.corner.VerticalAlignment() == VerticalAlignment::Bottom ? bounds.Height : 0);
            if (Controls::Canvas::GetLeft(slot.corner) != left) Controls::Canvas::SetLeft(slot.corner, left);
            if (Controls::Canvas::GetTop(slot.corner) != top) Controls::Canvas::SetTop(slot.corner, top);
        }
    }
    const auto visibility = show ? Visibility::Visible : Visibility::Collapsed;
    if (slot.corner.Visibility() != visibility) slot.corner.Visibility(visibility);
    return targetReady;
}

template <typename Update, typename Cleanup>
bool TryTaskbarSlotUpdate(PCWSTR name, Update&& update, Cleanup&& remove) {
    try {
        return update();
    } catch (...) {
        Wh_Log(L"Taskbar %s update failed: 0x%08X", name,
               static_cast<unsigned>(winrt::to_hresult().value));
    }
    try {
        remove();
    } catch (...) {
        Wh_Log(L"Taskbar %s cleanup failed: 0x%08X", name,
               static_cast<unsigned>(winrt::to_hresult().value));
    }
    return false;
}

class TaskbarPlacement {
public:
    TaskbarPlacement(HWND window, DWORD threadId, bool secondary)
        : window(window), threadId(threadId), secondary(secondary),
          cleanupEvent(CreateEventW(nullptr, TRUE, FALSE, nullptr)), marker(window) {}

    void Update(TaskbarUpdate update);
    bool HandleTimer(UINT_PTR timer);
    void Restore();
    void Request(TaskbarUpdate update) const { PostTaskbarUpdate(window, update); }
    bool TracksTaskViewButton(FrameworkElement const& button) const { return button == taskViewButton; }
    // Returns true if the button changed and its content must be rebuilt.
    bool UpdateTaskViewSize(FrameworkElement const& button, unsigned size);
    XamlRoot ClockRoot() const { return clockRoot; }

    const HWND window;
    const DWORD threadId;
    const bool secondary;
    const winrt::handle cleanupEvent;

private:
    void RefreshSlots(TaskbarUpdate update);
    bool DiscoverSlots(IndicatorPlacement placement, bool vertical);

    static constexpr int kDiscoveryRetries = 4;
    static constexpr double kLabelGap = 6;
    static constexpr double kVerticalLabelGap = 2;
    static constexpr double kMaxFittedLabel = 240;
    // Task View button. Sizes run along the taskbar: widths, or heights when vertical.
    bool buttonVertical = false;
    FrameworkElement taskViewButton{nullptr};
    FrameworkElement buttonPanel{nullptr};
    TaskbarLayoutValue originalSize;
    FrameworkElement taskIcon{nullptr};
    TaskbarLayoutValue originalIconMargin;
    TaskbarLayoutValue originalIconOpacity;
    bool iconHidden = false;
    Thickness nativeIconMargin{};
    bool iconMarginAdjusted = false;
    double nativeSize = 0;
    unsigned contentSize = 0;
    double contentPadding = 0;
    winrt::event_token buttonLabelLayout{};
    winrt::event_token buttonLabelTheme{};
    Controls::TextBlock buttonLabel{nullptr};
    double appliedSize = 0;

    DependencyProperty ButtonSizeProperty() const {
        return buttonVertical ? FrameworkElement::HeightProperty() : FrameworkElement::WidthProperty();
    }
    double ButtonPanelSize(FrameworkElement const& panel) const {
        return buttonVertical ? panel.Height() : panel.Width();
    }
    double ButtonArrangedSize(FrameworkElement const& element) const {
        return buttonVertical ? element.ActualHeight() : element.ActualWidth();
    }
    double& TrailingEdge(Thickness& margin) const { return buttonVertical ? margin.Bottom : margin.Right; }

    void RestoreTaskViewSize() noexcept {
        // Each step runs even if an earlier one fails on a detached element.
        auto restore = [](auto&& action) {
            try {
                action();
            } catch (...) {
                Wh_Log(L"Task View button cleanup failed: 0x%08X",
                       static_cast<unsigned>(winrt::to_hresult().value));
            }
        };
        if (buttonLabel) {
            restore([&] { if (buttonLabelLayout.value) buttonLabel.LayoutUpdated(buttonLabelLayout); });
            restore([&] { if (buttonLabelTheme.value) buttonLabel.ActualThemeChanged(buttonLabelTheme); });
            restore([&] {
                auto host = Media::VisualTreeHelper::GetParent(buttonLabel).try_as<Controls::Panel>();
                uint32_t index;
                if (host && host.Children().IndexOf(buttonLabel, index)) host.Children().RemoveAt(index);
            });
        }
        if (taskIcon) {
            restore([&] { if (iconHidden) originalIconOpacity.Restore(taskIcon, UIElement::OpacityProperty()); });
            restore([&] { if (iconMarginAdjusted) originalIconMargin.Restore(taskIcon, FrameworkElement::MarginProperty()); });
        }
        if (buttonPanel) {
            restore([&] {
                if (appliedSize && ButtonPanelSize(buttonPanel) == appliedSize)
                    originalSize.Restore(buttonPanel, ButtonSizeProperty());
            });
        }
        buttonLabel = nullptr;
        buttonLabelLayout = {};
        buttonLabelTheme = {};
        taskIcon = nullptr;
        iconHidden = false;
        originalIconOpacity = {};
        iconMarginAdjusted = false;
        originalIconMargin = {};
        buttonPanel = nullptr;
        originalSize = {};
        appliedSize = 0;
        nativeSize = 0;
        contentSize = 0;
        taskViewButton = nullptr;
    }

    TaskbarBadgeSlot badge;
    TaskbarMarkerSlot marker;
    XamlRoot clockRoot{nullptr};
    IndicatorPlacement appliedPlacement;
    bool needsDiscovery = true;
    int discoveryRetries = 0;
};

std::mutex g_taskbarPlacementsMutex;
[[clang::no_destroy]] std::vector<std::shared_ptr<TaskbarPlacement>> g_taskbarPlacements;

std::vector<std::shared_ptr<TaskbarPlacement>> GetTaskbarPlacements() {
    std::lock_guard lock(g_taskbarPlacementsMutex);
    return g_taskbarPlacements;
}

bool HasTaskbarOnThread(DWORD threadId) {
    std::lock_guard lock(g_taskbarPlacementsMutex);
    return std::ranges::any_of(g_taskbarPlacements, [=](const auto& placement) {
        return placement->threadId == threadId;
    });
}

bool IsVerticalClock(XamlRoot const& root) {
    if (!root) return false;

    const auto threadId = GetCurrentThreadId();
    for (const auto& placement : GetTaskbarPlacements()) {
        if (placement->threadId == threadId && placement->ClockRoot() == root) {
            return IsVerticalTaskbar(placement->window);
        }
    }
    const auto size = root.Size();
    return size.Height > size.Width;
}

bool TaskbarPlacement::UpdateTaskViewSize(FrameworkElement const& button, unsigned size) {
    if (!button || button != taskViewButton) return false;
    const auto placement = g_requestedPlacement.load();
    if (!placement.UsesButton()) {
        RestoreTaskViewSize();
        return false;
    }
    bool rebuild = false;
    if (const bool vertical = IsVerticalTaskbar(window); vertical != buttonVertical) {
        rebuild = !!buttonPanel;
        RestoreTaskViewSize();
        taskViewButton = button;
        buttonVertical = vertical;
    }
    auto panel = FindTaskbarVisual(button, [](FrameworkElement const& element) {
        return element.Name() == L"ExperienceToggleButtonRootPanel";
    }, 3);
    if (!panel) return rebuild;
    const double current = ButtonPanelSize(panel);
    if (placement.FitsContent()) size = panel == buttonPanel ? contentSize : 0;
    if (panel != buttonPanel || current != appliedSize) {
        if (panel != buttonPanel) {
            rebuild = rebuild || buttonPanel;
            RestoreTaskViewSize();
            taskViewButton = button;
        }
        const double arranged = ButtonArrangedSize(panel);
        if (!buttonPanel) Wh_Log(L"Task View native size %.1f (NaN = auto), arranged %.1f, vertical %d", current, arranged, buttonVertical);
        if (std::isfinite(current) && current > 0) {
            rebuild = rebuild || (nativeSize > 0 && nativeSize != current);
            nativeSize = current;
        } else if (!appliedSize && arranged > 0) {
            nativeSize = arranged;
        }
        if (size) originalSize.Capture(panel, ButtonSizeProperty());
        buttonPanel = panel;
    }
    if (!taskIcon) {
        taskIcon = FindTaskbarVisual(panel, [](FrameworkElement const& element) {
            return element.Name() == L"Icon";
        }, 4);
    }
    if (size && nativeSize <= 0) return rebuild;
    if (!size && appliedSize && current == appliedSize)
        originalSize.Restore(panel, ButtonSizeProperty());
    if (taskIcon) {
        const double extra = std::max(0.0, size - nativeSize);
        if (nativeSize > 0 && extra > 0) {
            if (!iconMarginAdjusted) {
                originalIconMargin.Capture(taskIcon, FrameworkElement::MarginProperty());
                nativeIconMargin = taskIcon.Margin();
                iconMarginAdjusted = true;
            }
            // Reserve the added size after the icon so the native icon layout
            // still centers within its original slot, preserving its leading inset.
            auto margin = nativeIconMargin;
            TrailingEdge(margin) += extra;
            if (taskIcon.Margin() != margin) taskIcon.Margin(margin);
        } else if (iconMarginAdjusted) {
            originalIconMargin.Restore(taskIcon, FrameworkElement::MarginProperty());
            iconMarginAdjusted = false;
        }
    }
    appliedSize = size;
    if (appliedSize && current != appliedSize) {
        panel.SetValue(ButtonSizeProperty(), winrt::box_value(appliedSize));
        Wh_Log(L"Task View panel size: %.1f -> %.1f", current, appliedSize);
    }
    return rebuild;
}

void WINAPI UpdateButtonPaddingHook(void* self) {
    g_originalUpdateButtonPadding(self);
    const auto requested = g_requestedPlacement.load();
    if (!requested.UsesButton() || g_unloading) return;
    try {
        FrameworkElement button{nullptr};
        // ExperienceToggleButton exposes its XAML interface through the second
        // interface pointer, as in the taskbar-icon-size padding hook.
        if (FAILED(reinterpret_cast<IUnknown**>(self)[1]->QueryInterface(
                winrt::guid_of<FrameworkElement>(), winrt::put_abi(button))) ||
            Automation::AutomationProperties::GetAutomationId(button) != L"TaskViewButton") return;
        const auto placements = GetTaskbarPlacements();
        bool tracked = false;
        for (const auto& placement : placements) {
            if (placement->threadId != GetCurrentThreadId() || !placement->TracksTaskViewButton(button)) continue;
            tracked = true;
            if (placement->UpdateTaskViewSize(button, requested.buttonSize)) placement->Request(TaskbarUpdate::Discover);
        }
        if (!tracked) {
            // The button was created after discovery ended, or replaced.
            for (const auto& placement : placements) {
                if (placement->threadId == GetCurrentThreadId()) placement->Request(TaskbarUpdate::Discover);
            }
        }
    } catch (...) {
        Wh_Log(L"Task View padding update failed: 0x%08X", static_cast<unsigned>(winrt::to_hresult().value));
    }
}


bool TaskbarPlacement::DiscoverSlots(IndicatorPlacement placement, bool vertical) {
    if (!placement.UsesButton()) RestoreTaskViewSize();
    if (!g_taskbarRootAvailable || !placement.UsesTaskbarRoot()) {
        return true;
    }

    auto root = GetTaskbarRoot(window, secondary);
    clockRoot = root && placement.UsesClockHooks() ? root.XamlRoot() : nullptr;
    if (!root) {
        Wh_Log(L"Taskbar placement: no XAML root");
        return false;
    }
    if (placement.UsesClockHooks() && !placement.UsesBadge() && !placement.UsesButton()) return !!clockRoot;

    auto frame = FindTaskbarVisual(root, [](FrameworkElement const& element) {
        return winrt::get_class_name(element) == L"Taskbar.TaskbarFrame";
    }, 3);
    auto rootGrid = frame ? FindTaskbarVisual(frame, [](FrameworkElement const& element) {
        return element.Name() == L"RootGrid" && element.try_as<Controls::Grid>();
    }, 2).try_as<Controls::Grid>() : nullptr;
    auto repeater = rootGrid ? FindTaskbarVisual(rootGrid, [](FrameworkElement const& element) {
        return element.Name() == L"TaskbarFrameRepeater";
    }, 4) : nullptr;
    const bool buttonReady = !placement.UsesButton() ||
        TryTaskbarSlotUpdate(L"Task View button", [&] {
            auto button = FindTaskbarVisual(repeater, [](FrameworkElement const& element) {
                return element.Name() == L"TaskViewButton" ||
                       Automation::AutomationProperties::GetAutomationId(element) == L"TaskViewButton";
            }, 2);
            if (button != taskViewButton) RestoreTaskViewSize();
            taskViewButton = button;
            UpdateTaskViewSize(button, placement.buttonSize);
            return buttonPanel && taskIcon && (placement.FitsContent()
                ? nativeSize > 0 && taskIcon.ActualWidth() > 0
                : !placement.buttonSize || appliedSize);
        }, [&] { RestoreTaskViewSize(); });
    const bool badgeReady = !placement.UsesBadge() ||
        TryTaskbarSlotUpdate(L"badge", [&] {
            return AttachBadgeSlot(window, badge, root, rootGrid, repeater, placement.badge);
        }, [&] { RemoveBadgeSlot(badge); });
    const bool markerReady = placement.markers == MarkerPlacement::Off || placement.UsesClockHooks() ||
        TryTaskbarSlotUpdate(L"marker", [&] {
            return marker.Attach(root, rootGrid, repeater, placement.markers, vertical);
        }, [&] { marker.Remove(); });
    return buttonReady && badgeReady && markerReady && (!placement.UsesClockHooks() || clockRoot);
}

void TaskbarPlacement::RefreshSlots(TaskbarUpdate update) {
    const auto retryTimer = reinterpret_cast<UINT_PTR>(this);
    if (update == TaskbarUpdate::SlotLayout) {
        const bool markerReady = TryTaskbarSlotUpdate(L"marker", [&] {
            return marker.RefreshOverlay();
        }, [&] { marker.Remove(); });
        const bool badgeReady = TryTaskbarSlotUpdate(L"badge", [&] {
            return PositionBadgeSlot(badge);
        }, [&] { RemoveBadgeSlot(badge); });
        if ((!markerReady || !badgeReady) && discoveryRetries == 0) {
            discoveryRetries = kDiscoveryRetries;
            SetTimer(window, retryTimer, 500, nullptr);
        }
        return;
    }

    const auto placement = g_requestedPlacement.load();
    const bool vertical = IsVerticalTaskbar(window);
    bool badgeReady = placement.UsesBadge() || !badge.parent ||
        TryTaskbarSlotUpdate(L"badge", [&] {
            RemoveBadgeSlot(badge);
            return true;
        }, [&] { RemoveBadgeSlot(badge); });
    bool markerReady = TryTaskbarSlotUpdate(L"marker", [&] {
        if (marker.Invalidate(appliedPlacement.markers != placement.markers, vertical)) {
            needsDiscovery = true;
            discoveryRetries = kDiscoveryRetries;
        }
        return true;
    }, [&] { marker.Remove(); });
    if (appliedPlacement != placement) {
        appliedPlacement = placement;
        needsDiscovery = true;
        discoveryRetries = kDiscoveryRetries;
    }
    const bool discover = std::exchange(needsDiscovery, false);
    bool discoveryReady = true;
    if (discover) {
        try {
            discoveryReady = DiscoverSlots(placement, vertical);
        } catch (...) {
            Wh_Log(L"Taskbar discovery failed: 0x%08X",
                   static_cast<unsigned>(winrt::to_hresult().value));
            discoveryReady = false;
        }
    }

    bool labelReady = true;
    if (buttonPanel || badge.indicator || marker.IsAttached()) {
        DesktopSnapshot snapshot;
        {
            std::lock_guard lock(g_desktopSnapshotMutex);
            snapshot = g_desktopSnapshot;
        }
        const auto count = static_cast<int>(snapshot.desktopIds.size());
        if (taskIcon) {
            labelReady = TryTaskbarSlotUpdate(L"Task View label", [&] {
                auto host = Media::VisualTreeHelper::GetParent(taskIcon).try_as<Controls::Panel>();
                if (!host) {
                    RestoreTaskViewSize();
                    return false;
                }
                if (placement.hideIcon != iconHidden) {
                    if (placement.hideIcon) {
                        originalIconOpacity.Capture(taskIcon, UIElement::OpacityProperty());
                        taskIcon.Opacity(0);
                    } else {
                        originalIconOpacity.Restore(taskIcon, UIElement::OpacityProperty());
                    }
                    iconHidden = placement.hideIcon;
                }
                std::wstring label;
                TaskViewTextSettings textSettings{};
                int offsetX = 0, offsetY = 0;
                if (placement.hasText) {
                    std::lock_guard lock(g_settingsMutex);
                    textSettings = g_settings.buttonText;
                    label = FormatTaskViewText(textSettings.format, snapshot);
                    offsetX = g_settings.buttonText.offsetX;
                    offsetY = g_settings.buttonText.offsetY;
                }
                if (!buttonLabel && !label.empty()) {
                    buttonLabel = Controls::TextBlock();
                    buttonLabel.FontSize(textSettings.fontSize);
                    if (buttonVertical) {
                        buttonLabel.HorizontalAlignment(HorizontalAlignment::Center);
                        buttonLabel.TextAlignment(TextAlignment::Center);
                        buttonLabel.TextWrapping(TextWrapping::Wrap);
                    }
                    buttonLabel.RenderTransform(Media::TranslateTransform());
                    buttonLabel.VerticalAlignment(VerticalAlignment::Center);
                    buttonLabel.TextTrimming(TextTrimming::CharacterEllipsis);
                    buttonLabel.IsHitTestVisible(false);
                    host.Children().Append(buttonLabel);
                    // The accent shade depends on the theme.
                    buttonLabelTheme = buttonLabel.ActualThemeChanged([this](auto const&, auto const&) {
                        Request(TaskbarUpdate::Render);
                    });
                    buttonLabelLayout = buttonLabel.LayoutUpdated([this](auto const&, auto const&) {
                        if (!taskIcon || !buttonLabel || !taskIcon.IsLoaded() || !buttonLabel.IsLoaded()) return;
                        try {
                            // Icon and label share a parent. Use the icon's arranged
                            // position so its press animation cannot shift the label.
                            const auto icon = taskIcon.ActualOffset();
                            Thickness target{};
                            if (buttonVertical) {
                                if (!iconHidden) target.Top = std::ceil(icon.y + taskIcon.ActualHeight()) + kVerticalLabelGap;
                            } else {
                                const bool fit = g_requestedPlacement.load().FitsContent();
                                const double edge = icon.x + (iconHidden ? 0.0 : taskIcon.ActualWidth());
                                target.Left = fit && iconHidden ? contentPadding
                                    : std::ceil(edge) + (iconHidden ? 0 : kLabelGap);
                                target.Right = fit ? 0 : 4;
                            }
                            if (std::isfinite(target.Left) && std::isfinite(target.Top) && buttonLabel.Margin() != target)
                                buttonLabel.Margin(target);
                        } catch (winrt::hresult_error const&) {
                            // The template can detach during a layout pass.
                        }
                    });
                }
                if (buttonLabel) {
                    auto offset = buttonLabel.RenderTransform().as<Media::TranslateTransform>();
                    if (offset.X() != offsetX) offset.X(offsetX);
                    if (offset.Y() != offsetY) offset.Y(offsetY);
                    buttonLabel.Visibility(label.empty() ? Visibility::Collapsed : Visibility::Visible);
                    if (buttonLabel.Text() != label) buttonLabel.Text(label);
                }
                if (!label.empty()) {
                    if (textSettings.fontFamily.empty()) buttonLabel.ClearValue(Controls::TextBlock::FontFamilyProperty());
                    else buttonLabel.FontFamily(Media::FontFamily(textSettings.fontFamily));
                    buttonLabel.FontWeight(textSettings.fontWeight);
                    const auto brush = CreateConfiguredIndicatorBrush(
                        textSettings.color, buttonLabel.ActualTheme() == ElementTheme::Dark);
                    if (brush) buttonLabel.Foreground(brush);
                    else buttonLabel.ClearValue(Controls::TextBlock::ForegroundProperty());
                }
                const double iconSize = ButtonArrangedSize(taskIcon);
                if (!label.empty() && nativeSize > 0 && iconSize > 0) {
                    const auto unlimited = std::numeric_limits<float>::infinity();
                    // A vertical taskbar limits the text width, so the text wraps there.
                    const float textWidth = buttonVertical
                        ? static_cast<float>(std::max(1.0, buttonPanel.ActualWidth() - 4)) : unlimited;
                    Controls::TextBlock measure;
                    measure.FontFamily(buttonLabel.FontFamily());
                    measure.FontWeight(buttonLabel.FontWeight());
                    measure.CharacterSpacing(buttonLabel.CharacterSpacing());
                    auto measureText = [&](std::wstring_view value, double fontSize, float width) {
                        measure.FontSize(fontSize);
                        measure.TextWrapping(std::isfinite(width) ? TextWrapping::Wrap : TextWrapping::NoWrap);
                        measure.Text(winrt::hstring(value));
                        measure.Measure({width, unlimited});
                        return measure.DesiredSize();
                    };
                    // Shrink slightly when that keeps the longest word on one line.
                    const double labelFontSize = textSettings.fontSize;
                    auto fontSizeFor = [&](std::wstring_view value) {
                        if (!buttonVertical) return labelFontSize;
                        float widest = 1;
                        while (!value.empty()) {
                            const auto end = std::min(value.find_first_of(L" \n"), value.size());
                            if (end) widest = std::max(widest, measureText(value.substr(0, end), labelFontSize, unlimited).Width);
                            value.remove_prefix(std::min(end + 1, value.size()));
                        }
                        return labelFontSize * std::clamp<double>(textWidth / widest, 0.75, 1);
                    };
                    const double fontSize = fontSizeFor(label);
                    if (buttonLabel.FontSize() != fontSize) buttonLabel.FontSize(fontSize);
                    const double limit = placement.FitsContent() ? kMaxFittedLabel : unlimited;
                    buttonLabel.MaxWidth(buttonVertical ? textWidth : limit);
                    buttonLabel.MaxHeight(buttonVertical ? limit : unlimited);
                    if (buttonVertical) {
                        buttonLabel.VerticalAlignment(iconHidden ? VerticalAlignment::Center : VerticalAlignment::Top);
                    }

                    if (placement.FitsContent()) {
                        contentPadding = std::max(0.0, (nativeSize - iconSize) / 2);
                        // The offset doesn't change the layout, so a negative one can't free any space.
                        const double offset = std::max(0, buttonVertical ? offsetY : offsetX);
                        const double gap = buttonVertical ? kVerticalLabelGap : kLabelGap;
                        const auto measured = measureText(label, fontSize, textWidth);
                        const double textSize = std::min<double>(buttonVertical ? measured.Height : measured.Width, kMaxFittedLabel);
                        const double extent = iconHidden ? textSize + 2.0 * offset
                            : iconSize + gap + offset + textSize;
                        contentSize = static_cast<unsigned>(std::max(1.0, std::ceil(2 * contentPadding + extent)));
                    }
                } else if (label.empty()) {
                    contentSize = 0;
                }
                return !placement.FitsContent() || !UpdateTaskViewSize(taskViewButton, contentSize);
            }, [&] { RestoreTaskViewSize(); });
        }
        if (badgeReady && badge.target) {
            badgeReady = TryTaskbarSlotUpdate(L"badge", [&] {
                std::lock_guard lock(g_settingsMutex);
                RenderDesktopBadge(badge.indicator, badge.badgeVisual,
                                   snapshot.currentDesktopNumber, count,
                                    badge.corner, vertical ? badge.target.ActualWidth() : 0);
                return PositionBadgeSlot(badge);
            }, [&] { RemoveBadgeSlot(badge); });
        }
        if (markerReady && marker.IsAttached()) {
            markerReady = TryTaskbarSlotUpdate(L"marker", [&] {
                return marker.Render(snapshot, count);
            }, [&] { marker.Remove(); });
        }
    }
    if (!labelReady || !badgeReady || !markerReady || !discoveryReady) {
        if (discoveryRetries == 0 && update != TaskbarUpdate::RetryDiscovery) {
            discoveryRetries = kDiscoveryRetries;
        }
        if (discoveryRetries > 0) SetTimer(window, retryTimer, 500, nullptr);
    } else if (discover) {
        KillTimer(window, retryTimer);
        discoveryRetries = 0;
    }
}

void TaskbarPlacement::Update(TaskbarUpdate update) {
    if (g_unloading) return;

    const bool clockUpdate = update == TaskbarUpdate::ClockChanged ||
                             update == TaskbarUpdate::RefreshClock;
    if (update == TaskbarUpdate::Discover || update == TaskbarUpdate::RetryDiscovery) {
        needsDiscovery = true;
        if (update == TaskbarUpdate::Discover) discoveryRetries = kDiscoveryRetries;
    }
    const bool usesClock = g_placement.UsesClockHooks();
    if (g_taskbarRootAvailable && (!clockUpdate || needsDiscovery)) {
        RefreshSlots(update);
    }
    if (usesClock) {
        if (update == TaskbarUpdate::RefreshClock) {
            RefreshLiveTaskbarClock(window);
        }
        if (clockUpdate || update == TaskbarUpdate::Render ||
            update == TaskbarUpdate::Discover || update == TaskbarUpdate::RetryDiscovery) {
            UpdateAllClockEntriesCurrentThread();
        }
    }
}

bool TaskbarPlacement::HandleTimer(UINT_PTR timer) {
    if (timer != reinterpret_cast<UINT_PTR>(this)) {
        return marker.HandleTimer(window, timer);
    }
    KillTimer(window, timer);
    if (!g_unloading && discoveryRetries > 0) {
        --discoveryRetries;
        Request(TaskbarUpdate::RetryDiscovery);
    }
    return true;
}

void TaskbarPlacement::Restore() {
    KillTimer(window, reinterpret_cast<UINT_PTR>(this));
    discoveryRetries = 0;
    needsDiscovery = true;
    RestoreTaskViewSize();
    appliedPlacement = {};
    clockRoot = nullptr;
    marker.Remove();
    TryTaskbarSlotUpdate(L"badge", [&] {
        RemoveBadgeSlot(badge);
        return true;
    }, [&] { RemoveBadgeSlot(badge); });
}

LRESULT CALLBACK TaskbarPlacementProc(HWND window, UINT message, WPARAM wParam,
                                     LPARAM lParam, DWORD_PTR refData) {
    std::shared_ptr<TaskbarPlacement> placement;
    {
        std::lock_guard lock(g_taskbarPlacementsMutex);
        auto match = std::ranges::find_if(g_taskbarPlacements, [&](const auto& entry) {
            return entry.get() == reinterpret_cast<TaskbarPlacement*>(refData);
        });
        if (match != g_taskbarPlacements.end()) placement = *match;
    }
    if (!placement) return DefSubclassProc(window, message, wParam, lParam);

    if (message == g_placementMessage) {
        auto update = static_cast<TaskbarUpdate>(wParam);
        try {
            if (update == TaskbarUpdate::Restore) {
                placement->Restore();
                if (g_placement.UsesClockHooks()) RestoreClockEntriesOnCurrentThread();
            } else {
                placement->Update(update);
            }
        } catch (...) {
            Wh_Log(L"Taskbar update failed: 0x%08X",
                   static_cast<unsigned>(winrt::to_hresult().value));
        }
        if (update == TaskbarUpdate::Restore) SetEvent(placement->cleanupEvent.get());
        return 0;
    }

    if (message == WM_TIMER && placement->HandleTimer(wParam)) return 0;

    if (message == WM_NCDESTROY) {
        {
            std::lock_guard lock(g_taskbarPlacementsMutex);
            std::erase(g_taskbarPlacements, placement);
        }
        placement->Restore();
        if (g_placement.UsesClockHooks() && !HasTaskbarOnThread(placement->threadId)) {
            RestoreClockEntriesOnCurrentThread();
        }
        SetEvent(placement->cleanupEvent.get());
        // Reconcile surviving taskbars after their shared layout changes.
        RequestTaskbarPlacementUpdate(TaskbarUpdate::Discover);
    }

    const auto result = DefSubclassProc(window, message, wParam, lParam);
    if (message == WM_SETTINGCHANGE || message == WM_DISPLAYCHANGE ||
        message == WM_SIZE || message == WM_DPICHANGED) {
        placement->Request(TaskbarUpdate::Discover);
    } else if (message == WM_DWMCOLORIZATIONCOLORCHANGED ||
               message == WM_THEMECHANGED || message == WM_SYSCOLORCHANGE) {
        placement->Request(TaskbarUpdate::Render);
    }
    return result;
}

void AttachTaskbarWindow(HWND window, bool secondary) {
    DWORD processId = 0;
    const auto threadId = GetWindowThreadProcessId(window, &processId);
    if (!threadId || processId != GetCurrentProcessId()) return;

    auto placement = std::make_shared<TaskbarPlacement>(window, threadId, secondary);
    if (!placement->cleanupEvent) return;

    std::unique_lock lock(g_taskbarPlacementsMutex);
    if (g_unloading || std::ranges::any_of(g_taskbarPlacements, [=](const auto& entry) {
            return entry->window == window;
        })) return;
    g_taskbarPlacements.push_back(placement);
    // Startup enumeration can target other threads. Creation hooks already
    // run on the owner and can finish registration before unload takes the lock.
    if (threadId != GetCurrentThreadId()) lock.unlock();
    const bool installed = WindhawkUtils::SetWindowSubclassFromAnyThread(
        window, TaskbarPlacementProc, reinterpret_cast<DWORD_PTR>(placement.get()));
    if (!lock.owns_lock()) lock.lock();
    if (!installed) {
        std::erase(g_taskbarPlacements, placement);
        SetEvent(placement->cleanupEvent.get());
        return;
    }
    if (std::ranges::find(g_taskbarPlacements, placement) == g_taskbarPlacements.end()) return;
    if (g_placement.UsesClockHooks()) placement->Request(TaskbarUpdate::RefreshClock);
    if (g_taskbarRootAvailable) placement->Request(TaskbarUpdate::Discover);
}

using CreateWindowExWFn = decltype(&CreateWindowExW);
CreateWindowExWFn g_createWindowExOriginal;

HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR caption,
                                DWORD style, int x, int y, int width, int height,
                                HWND parent, HMENU menu, HINSTANCE instance, void* params) {
    HWND window = g_createWindowExOriginal(exStyle, className, caption, style, x, y,
                                           width, height, parent, menu, instance, params);
    if (window && !g_unloading && className && !IS_INTRESOURCE(className)) {
        const bool secondary = _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
        if (secondary || _wcsicmp(className, L"Shell_TrayWnd") == 0) {
            try {
                AttachTaskbarWindow(window, secondary);
            } catch (...) {
                Wh_Log(L"Could not track a newly created taskbar");
            }
        }
    }
    return window;
}

void PostTaskbarUpdate(HWND window, TaskbarUpdate update) {
    if (!g_unloading) PostMessageW(window, g_placementMessage, static_cast<WPARAM>(update), 0);
}

void RequestTaskbarPlacementUpdate(TaskbarUpdate update) {
    if (g_unloading) return;
    std::lock_guard lock(g_taskbarPlacementsMutex);
    for (auto current = g_taskbarPlacements.begin(); current != g_taskbarPlacements.end(); ++current) {
        const auto& placement = *current;
        if (update != TaskbarUpdate::ClockChanged ||
            std::none_of(g_taskbarPlacements.begin(), current, [&](const auto& previous) {
                return previous->threadId == placement->threadId;
            })) {
            placement->Request(update);
        }
    }
}

BOOL Wh_ModInit() {
    g_placement = ReadIndicatorPlacement();
    g_requestedPlacement = g_placement;
    g_unloading = false;
    g_desktopDetectionMode = ReadDesktopDetectionMode();
    LoadSettings();
    g_winVersion = GetExplorerVersion();
    if (g_winVersion < WinVersion::Win11) {
        Wh_Log(L"Only Windows 11 is supported");
        return FALSE;
    }

    // COM mode gets its first snapshot on the worker's COM apartment.
    if (g_desktopDetectionMode != DesktopDetectionMode::Com) {
        const auto generation = g_desktopChangeGeneration.load();
        DesktopSnapshot snapshot;
        if (ReadRegistryDesktopSnapshot(&snapshot)) {
            PublishDesktopSnapshot(std::move(snapshot), generation);
        }
    }

    g_placementMessage = RegisterWindowMessageW(L"Windhawk_DesktopIndicatorPlacement_" WH_MOD_ID);
    if (!g_placementMessage ||
        !WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                       &g_createWindowExOriginal)) {
        return FALSE;
    }
    g_taskbarRootAvailable = g_placement.UsesTaskbarRoot() && ResolveTaskbarPlacementSymbols();
    if (g_placement.UsesTaskbarRoot() && !g_taskbarRootAvailable) {
        if (!g_placement.UsesClockHooks()) return FALSE;
        if (g_placement.UsesBadge()) {
            Wh_Log(L"Taskbar placement symbols unavailable; continuing with clock markers");
        }
    }

    if (g_placement.UsesClockHooks()) {
        HookExplorerExeSymbols();

        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
            if (!HookTaskbarModuleSymbols(systemTrayModule)) {
                Wh_Log(L"System tray symbols not found in initial module");
                return FALSE;
            }
        } else {
            Wh_Log(L"System tray module not loaded yet");
        }
    }

    if (g_placement.UsesButton()) {
        // The button still works without this hook, so a failure isn't fatal.
        HookTaskbarModuleSymbols(GetTaskbarViewModuleHandle());
    }

    if (g_placement.UsesClockHooks() || g_placement.UsesButton()) {
        HMODULE kernelBaseModule = GetModuleHandleW(L"kernelbase.dll");
        auto loadLibraryExW = (decltype(&LoadLibraryExW))GetProcAddress(
            kernelBaseModule, "LoadLibraryExW");
        if (!loadLibraryExW) {
            return FALSE;
        }

        if (!WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                           &LoadLibraryExW_Original)) {
            return FALSE;
        }
    }

    EnsureDesktopChangeTracking();

    return TRUE;
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    // The clock hooks, Task View hook and taskbar frame symbols are only set up at load.
    const auto placement = ReadIndicatorPlacement();
    if (placement.UsesClockHooks() != g_placement.UsesClockHooks() ||
        placement.UsesButton() != g_placement.UsesButton() ||
        placement.UsesTaskbarRoot() != g_placement.UsesTaskbarRoot() ||
        (placement.UsesBadge() && !g_requestedPlacement.load().UsesBadge() && !g_taskbarRootAvailable)) {
        *reload = TRUE;
        return TRUE;
    }
    const auto detectionMode = ReadDesktopDetectionMode();
    if (detectionMode != g_desktopDetectionMode) {
        StopVirtualDesktopNotificationThread();
        g_desktopDetectionMode = detectionMode;
    }
    LoadSettings();
    EnsureDesktopChangeTracking();
    g_requestedPlacement = placement;
    // A corrected setting must be able to reattach a slot after its retries ran out.
    RequestTaskbarPlacementUpdate(TaskbarUpdate::Discover);
    return TRUE;
}

void Wh_ModAfterInit() {
    // Covers a module loaded during init.
    const bool hookedSystemTray = HookTaskbarModuleSymbols(GetSystemTrayModuleHandle());
    const bool hookedTaskbarView = HookTaskbarModuleSymbols(GetTaskbarViewModuleHandle());
    if (hookedSystemTray || hookedTaskbarView) {
        Wh_ApplyHookOperations();
    }

    EnumWindows([](HWND window, LPARAM) -> BOOL {
        wchar_t className[32];
        if (GetClassNameW(window, className, ARRAYSIZE(className))) {
            const bool secondary = _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
            if (secondary || _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                try {
                    AttachTaskbarWindow(window, secondary);
                } catch (...) {
                    Wh_Log(L"Could not track an existing taskbar");
                }
            }
        }
        return TRUE;
    }, 0);
}

void Wh_ModBeforeUninit() {
    {
        std::lock_guard lock(g_taskbarPlacementsMutex);
        g_unloading = true;
    }
    StopVirtualDesktopNotificationThread();

    const auto placements = GetTaskbarPlacements();
    for (const auto& placement : placements) {
        auto window = placement->window;
        const auto restore = static_cast<WPARAM>(TaskbarUpdate::Restore);
        if (WaitForSingleObject(placement->cleanupEvent.get(), 0) != WAIT_OBJECT_0) {
            if (placement->threadId == GetCurrentThreadId()) {
                SendMessageW(window, g_placementMessage, restore, 0);
            } else if (PostMessageW(window, g_placementMessage, restore, 0)) {
                // Waiting for the owner also avoids reentering an in-progress XAML update.
                WaitForSingleObject(placement->cleanupEvent.get(), INFINITE);
            } else {
                SendMessageW(window, g_placementMessage, restore, 0);
            }
        }
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, TaskbarPlacementProc);
    }
    std::lock_guard lock(g_taskbarPlacementsMutex);
    decltype(g_taskbarPlacements){}.swap(g_taskbarPlacements);
}

void Wh_ModUninit() {
    if (g_loadedTaskbarModule) {
        FreeLibrary(g_loadedTaskbarModule);
        g_loadedTaskbarModule = nullptr;
    }
}

// ==WindhawkMod==
// @id              true-glass-taskbar
// @name            True Glass Taskbar & Alt+Tab
// @description     Optical Liquid Glass refraction shader for Windows 11 Taskbar, Alt+Tab, Task View and flyouts, with FrostyGlass fallback, desktop-aware auto-hide, and fade+grow spawn animations.
// @version         1.0.0
// @author          danielc1304
// @github          https://github.com/danielc1304
// @homepage        https://github.com/danielc1304/windhawk-liquid-glass
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -lole32 -loleaut32 -lruntimeobject -lshlwapi -ld2d1 -ld3d11 -ldxgi -ldwmapi -lshcore -lshell32
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// Based on the Windows 11 Styler mods by m417z (GPL-3.0) and the
// optical Liquid Glass shader approach from MacOS Style Dock (GPL-3.0).
//
// For bug reports and feature requests, please open an issue here:
// https://github.com/danielc1304/windhawk-liquid-glass/issues

// ==WindhawkModReadme==
/*
# Liquid Glass Taskbar & Alt+Tab

Optical **Liquid Glass** (`Lens` / `Refract`) shader for the Windows 11 Taskbar, Alt+Tab, Task View, Volume/Brightness flyouts, Overflow menu, and Input Switcher, with automatic **FrostyGlass** fallback.

## Features
- Real-time DXGI + Direct2D optical lens refraction with edge saturation/brightness reflections.
- **Task View wallpaper refraction:** Task View cards, desktop bar, dock, and system tray refract your actual desktop wallpaper instead of the previous app window.
- **Hybrid auto-hide:** keeps the dock visible on the desktop and hides it only when a window is maximized or snapped.
- **Smooth Alt+Tab fade + grow animation** and Apple-style edge-forming **materialize** animation on appear.
- **Virtual desktop switch safety:** automatically shows default Frosty blur during desktop slide transitions.
- **Emergency hotkeys:** `Win+Ctrl+Shift+G` (freeze frame for screenshots) and `Win+Ctrl+Shift+K` (revert to FrostyGlass).

## Credits
- Base Windows 11 Taskbar XAML styling engine by **m417z** ([`windows-11-taskbar-styler`](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/windows-11-taskbar-styler.wh.cpp), GPL-3.0).
- **FrostyGlass** visual preset adapted from [`windows-11-taskbar-styling-guide`](https://github.com/ramensoftware/windows-11-taskbar-styling-guide/blob/main/Themes/FrostyGlass/README.md) as the built-in default style and fallback.
- Optical Liquid Glass shader architecture, border glows, and Hybrid auto-hide behavior inspired by **MacOS Style Dock** by **Zach Vaughn** ([`zachvdev`](https://github.com/zachvdev), GPL-3.0).

## License
GNU General Public License v3.0 (GPL-3.0).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- theme: "FrostyLiquidGlass"
  $name: Style
  $description: >-
    Built-in Liquid Glass style based on FrostyGlass. Falls back
    automatically to FrostyGlass blur when Liquid Glass is disabled or
    unavailable.
  $options:
  - "FrostyLiquidGlass": Liquid Glass (Default)
  - "FrostyGlass": FrostyGlass (Blur only)
- styleConstants: [""]
  $name: Style constants
  $description: >-
    Some themes support style constants for customization, such as colors. Refer
    to the theme page for available constants. For technical details, refer to
    the mod description.
- controlStyles:
  - - target: ""
      $name: Target
    - styles: [""]
      $name: Styles
  $name: Control styles
- themeResourceVariables: [""]
  $name: Resource variables
  $description: >-
    Use "Key=Value" to override an existing resource with a new value.

    Use "Key@Dark=Value" or "Key@Light=Value" to define theme-aware resources
    that can be referenced with {ThemeResource Key} in styles.

    The ":=" syntax can be used to set a XAML value. For details, refer to the
    mod description.
- clickThroughTaskbar: false
  $name: Click-through taskbar
  $description: >-
    Make the empty parts of the taskbar click-through. Only the area with the
    taskbar buttons and the system tray stays visible and clickable. Mainly
    useful for dock themes such as DockLike.
- xamlDiagnosticsHandling: alert
  $name: XAML diagnostics consumer handling
  $description: >-
    How to handle other programs that try to use XAML diagnostics. There can
    only be one consumer at a time. Block will prevent other programs from using
    it, which might break them. Allow will let them use it, which might break
    this mod.
  $options:
  - alert: Alert (prompt before blocking)
  - block: Block other consumers
  - allow: Allow other consumers
- liquidGlassEnabled: true
  $name: Liquid Glass enabled
  $description: >-
    Enables the real-time DXGI + Direct2D optical Lens/Refract glass shader
    behind FrostyLiquidGlass (and any <WindhawkLiquidGlass .../> or
    LiquidGlass="true" brush). Falls back cleanly to standard FrostyGlass blur
    when off or unavailable.
- edgeStyle: lens
  $name: Liquid Glass edge style
  $description: >-
    Lens mirrors the outer rim squeezed toward the edge and stretches the inner
    fold (from MacOS Style Dock). Refract bends smoothly without mirroring.
    Frosted skips DXGI capture and uses standard WindhawkBlur (0% extra GPU).
  $options:
  - lens: Lens
  - refract: Refract
  - frosted: Frosted
- refractionStrength: 300
  $name: Liquid Glass refraction strength (0-150)
  $description: >-
    How strongly the rim bends pixels from behind the surface. Higher values
    reach further inward. (Default = 120)
- blurAmount: 4
  $name: Liquid Glass blur amount (0-100)
  $description: >-
    Softness applied over the refracted glass (0 keeps the bend sharp, 100 is
    heavy frosted blur). Scaled to the same range as MacOS Style Dock.
    (Default = 8)
- tintOpacity: 5
  $name: Liquid Glass tint opacity (0-100)
  $description: >-
    Opacity percentage of the theme tint color composited over the refracted
    glass. (Default = 15)
- rimGlow: 30
  $name: Liquid Glass rim glow (0-100)
  $description: >-
    Subtle specular highlight stroke drawn along the inner rounded border to
    accentuate the curved glass edge. 0 disables it. (Default = 30)
- edgeSaturation: 35
  $name: Liquid Glass edge saturation boost (0-200)
  $description: >-
    Extra color saturation (%) applied only along the distorted rim reflections
    so colors bending through the curved glass edge stand out more vividly.
    0 disables this GPU pass. (Default = 35)
- edgeBrightness: 18
  $name: Liquid Glass edge brightness boost (0-100)
  $description: >-
    Extra brightness (%) applied only along the distorted rim reflections so
    the inner optical reflection pops more clearly while keeping the flat
    interior legible. 0 disables this GPU pass. (Default = 18)
- brightnessLimit: 80
  $name: Liquid Glass brightness limit (0-100)
  $description: >-
    Per-pixel maximum brightness cap for what shines through the glass, to keep
    white text legible over bright wallpapers. 100 disables capping (saves 2
    GPU shader passes per frame). (Default = 80)
- fpsLimitEnabled: false
  $name: Limit Liquid Glass frame rate
  $description: >-
    When enabled, caps Liquid Glass redraws to the custom FPS value below to
    save battery. When disabled, caps automatically to the monitor refresh rate
    (Hz). (Default = Disabled)
- fpsLimit: 30
  $name: Custom Liquid Glass FPS limit (10-240)
  $description: >-
    Maximum Liquid Glass redraws per second when "Limit Liquid Glass frame
    rate" is enabled. Ignored when disabled (uses monitor Hz). (Default = 30)
- disableOnBattery: false
  $name: Disable Liquid Glass on battery / energy saver
  $description: >-
    Automatically falls back to FrostyGlass blur when running on battery power
    or when Windows Energy Saver is active. (Default = Enabled)
- disableInFullscreen: true
  $name: Disable Liquid Glass in fullscreen apps/games
  $description: >-
    Automatically releases DXGI capture and falls back to FrostyGlass blur when
    a fullscreen app, game, or presentation is active. (Default = Enabled)
- frostyFallbackOpacity: 15
  $name: FrostyGlass fallback tint opacity (0-100)
  $description: >-
    Tint opacity percentage used by the standard WindhawkBlur fallback
    (FrostyGlass) when Liquid Glass is off, on battery, in fullscreen, in
    Frosted mode, or while DXGI initializes. (Default = 15)
- frostyFallbackBlur: 4
  $name: FrostyGlass fallback blur amount (0-100)
  $description: >-
    BlurAmount used by the standard WindhawkBlur fallback (FrostyGlass).
    (Default = 20)
- frostyTintColor: ""
  $name: Glass / fallback tint color (#RRGGBB)
  $description: >-
    Shared base tint color for Liquid Glass and FrostyGlass fallback. Leave
    blank to follow the Windows light/dark theme automatically
    ({ThemeResource SystemChromeDarkColor}). (Default = Blank)
- cornerRadius: 20
  $name: Corner radius (0-50)
  $description: >-
    Corner radius in DIPs applied to FrostyLiquidGlass and FrostyGlass
    containers, pills, panels, flyouts and toasts. Also drives the optical
    Lens refraction curve and MacOS Style border corners. (Default = 10)
- borderStyle: macos
  $name: Border style
  $description: >-
    Border appearance for FrostyLiquidGlass and FrostyGlass. MacOS Style
    recreates MacOS Style Dock's directional inner glows and specular edge
    highlights. (Default = MacOS Style)
  $options:
  - macos: MacOS Style
  - frosty: Frosty Gradient (original)
  - standard: Standard solid
  - custom: Custom solid (#HEX)
  - none: No Border
- borderWidth: 0
  $name: Border width (0-8)
  $description: >-
    XAML border thickness in DIPs. Ignored when Border style is No Border.
    (Default = 1)
- borderOpacity: 100
  $name: Border opacity (0-100)
  $description: >-
    Global opacity percentage applied to the border stroke and MacOS edge
    bevel line. (Default = 100)
- borderColor: "#FFFFFF"
  $name: Custom border color (#RRGGBB)
  $description: >-
    Hex color used when Border style is Custom solid. (Default = #FFFFFF)
- macTopGlowOpacity: 6
  $name: MacOS Style top glow opacity (0-100)
  $description: >-
    Inner glow/shadow intensity along the top edge (MacOS Style border only).
    0 disables it. (Default = 12)
- macBottomGlowOpacity: 3
  $name: MacOS Style bottom glow opacity (0-100)
  $description: >-
    Inner glow/shadow intensity along the bottom edge (MacOS Style border
    only). 0 disables it. (Default = 10)
- macSideGlowOpacity: 4
  $name: MacOS Style left/right glow opacity (0-100)
  $description: >-
    Inner glow/shadow intensity along the left and right edges (MacOS Style
    border only). 0 disables it. (Default = 4)
- macGlowSize: 25
  $name: MacOS Style glow size (0-50)
  $description: >-
    How far inward the MacOS Style inner glow reaches, as a percentage of the
    element height (capped at 28 DIPs for tall panels). (Default = 14)
- macGlowColor: ""
  $name: MacOS Style glow color (#RRGGBB)
  $description: >-
    Color for the MacOS Style inner glows. Leave blank for an automatic lighter
    shade of the tint color (like MacOS Style Dock). A dark hex color creates
    an inner shadow instead. (Default = Blank)
- taskbarAutoHideMode: hybrid
  $name: Taskbar auto-hide behavior
  $description: >-
    Hybrid mimics MacOS Style Dock: keeps the taskbar visible on the desktop
    and auto-hides it only when a window is maximized or snapped to the bottom
    edge of that monitor. Off leaves Windows' default behavior untouched.
  $options:
  - hybrid: Hybrid (keep visible on desktop)
  - off: Off (Windows default)
- taskbarAutoHideDelayMs: 450
  $name: Taskbar auto-hide delay (0-2000 ms)
  $description: >-
    Delay before hiding the taskbar in Hybrid mode after maximizing a window
    (while the pointer is not over the taskbar). (Default = 450)
- altTabSpawnAnimation: true
  $name: Alt+Tab spawn animation (fade + grow)
  $description: >-
    Plays the same smooth fade + grow spawn animation as Start Menu whenever
    Alt+Tab appears.
- altTabSpawnScale: 82
  $name: Alt+Tab spawn start scale (50-98%)
  $description: >-
    Initial scale percentage for Alt+Tab before growing to 100%. (Default = 82)
- altTabSpawnDurationMs: 240
  $name: Alt+Tab spawn duration (50-600 ms)
  $description: >-
    Duration of the Alt+Tab fade + grow animation in milliseconds.
    (Default = 240)
*/
// ==/WindhawkModSettings==

#include <commctrl.h>
#include <xamlom.h>

#include <atomic>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.UI.Xaml.h>

struct ThemeTargetStyles {
    PCWSTR target;
    std::vector<PCWSTR> styles;
};

struct Theme {
    std::vector<ThemeTargetStyles> targetStyles;
    std::vector<PCWSTR> styleConstants;
    std::vector<PCWSTR> themeResourceVariables;
};

// clang-format off

// The themes below are generated automatically from the theme YAML files in
// the styling guide and should not be edited manually. Submit changes as pull
// requests to the styling guide:
// https://github.com/ramensoftware/windows-11-taskbar-styling-guide

const Theme g_themeFrostyGlass = {{
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid", {
        L"Margin=0,0,0,4",
        L"BorderThickness={{$TrayInFrame?0:$BorderThickness}}",
        L"BorderBrush:={{$TrayInFrame?skip():`$BorderBrush`}}",
        L"CornerRadius={{$TrayInFrame?0:$CornerRadius}}",
        L"Background:={{$TrayInFrame?skip():`$Background`}}",
        L"Padding={{$TrayInFrame?0:`2,0,1.5,0`}}"}},
    ThemeTargetStyles{L"Taskbar.AugmentedEntryPointButton#AugmentedEntryPointButton > Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel", {
        L"Margin=3.5",
        L"Background:=$Background",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"StackPanel#SystemTrayFrameGrid, Grid#SystemTrayFrameGrid", {
        L"Margin=12,0,12,4",
        L"Background:=$Background",
        L"BorderThickness=$BorderThickness",
        L"BorderBrush:=$BorderBrush",
        L"CornerRadius=$CornerRadius",
        L"Padding=-1,0,-1,0"}},
    ThemeTargetStyles{L"SystemTray.ChevronIconView", {
        L"Padding=4.5,4,2,4",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.NotifyIconView#NotifyItemIcon", {
        L"Padding=$TrayPadding",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.OmniButton#ControlCenterButton", {
        L"Padding=$TrayPadding",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.OmniButton#NotificationCenterButton", {
        L"Padding=2,4,4.5,4",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.OmniButton#NotificationCenterButton > Grid > ContentPresenter > ItemsPresenter > StackPanel > ContentPresenter > SystemTray.IconView#SystemTrayIcon > Grid", {
        L"Padding=2,2,5,4",
        L"CornerRadius=7",
        L"HorizontalAlignment=Center"}},
    ThemeTargetStyles{L"SystemTray.IconView#SystemTrayIcon > Grid#ContainerGrid > ContentPresenter#ContentPresenter > Grid#ContentGrid > SystemTray.TextIconContent > Grid#ContainerGrid", {
        L"Padding=$TrayPadding",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.StackListView#IconStack > ItemsPresenter > StackPanel > ContentPresenter > SystemTray.IconView#SystemTrayIcon", {
        L"Padding=$TrayPadding",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.Stack#ShowDesktopStack", {
        L"Visibility=1"}},
    ThemeTargetStyles{L"Taskbar.Gripper#GripperControl", {
        L"Width=Auto"}},
    ThemeTargetStyles{L"SystemTray.SystemTrayFrame", {
        L"HorizontalAlignment=Right",
        L"CornerRadius=$CornerRadius",
        L"Width=Auto"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Grid#AugmentedEntryPointContentGrid", {
        L"Margin=4,0,0,0",
        L"HorizontalAlignment=Center"}},
    ThemeTargetStyles{L"TextBlock#TimeInnerTextBlock", {
        L"FontSize=13",
        L"FontFamily=Segoe UI VF",
        L"Margin=0",
        L"Padding=0",
        L"RenderTransform:=<TranslateTransform X=\"5\" Y=\"2\" />",
        L"Width=Auto"}},
    ThemeTargetStyles{L"TextBlock#DateInnerTextBlock", {
        L"Visibility=1",
        L"RenderTransform:=<TranslateTransform X=\"4\" Y=\"0\" />",
        L"FontSize=11",
        L"FontFamily=Segoe UI VF"}},
    ThemeTargetStyles{L"TextBlock#InnerTextBlock[Text=\uE971], TextBlock#InnerTextBlock[Text=\uE972]", {
        L"Text=\uED14"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Grid#ConfirmatorMainGrid", {
        L"BorderThickness=$BorderThickness",
        L"BorderBrush:=$BorderBrush",
        L"Background:=$Background",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"TextBlock#SearchBoxTextBlock", {
        L"Text=Search",
        L"FontSize=10",
        L"FontFamily=vivo Sans EN VF"}},
    ThemeTargetStyles{L"SystemTray.OmniButton#NotificationCenterButton > Grid > ContentPresenter > ItemsPresenter > StackPanel > ContentPresenter > SystemTray.IconView#SystemTrayIcon > Grid > Grid > SystemTray.TextIconContent", {
        L"Visibility=1"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Button", {
        L"BorderThickness=1",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#OverflowFlyoutBackgroundBorder", {
        L"BorderThickness=$BorderThickness",
        L"BorderBrush:=$BorderBrush",
        L"Background:=$Background",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopBarElement#VirtualDesktopBar", {
        L"CornerRadius=$CornerRadius",
        L"Background:=$Background"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#BackgroundDimmingLayer", {
        L"Background:=$Background",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#SnapBarBorder", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness=$BorderThickness",
        L"RenderTransform:=<TranslateTransform X=\"0\" Y=\"10\" />",
        L"Margin=0,0,0,-10",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#SnapPickerBorder", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness=$BorderThickness",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#SearchPillBackgroundElement", {
        L"BorderBrush:=$ElementBorderBrush",
        L"CornerRadius=$ElementCornerRadius",
        L"BorderThickness=$ElementBorderThickness",
        L"Margin=0"}},
    ThemeTargetStyles{L"Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel", {
        L"RenderTransform:=<TranslateTransform X=\"0\" Y=\"0\" />",
        L"Padding=1.5,4,1.5,4"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.ToolTip > Windows.UI.Xaml.Controls.ContentPresenter#LayoutRoot", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"SearchUx.SearchUI.SearchButtonControl", {
        L"Width=Auto",
        L"Margin=-1,0,-1,0",
        L"Padding=$TrayPadding",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopBarElement > Windows.UI.Xaml.Controls.Grid#GridElement > Windows.UI.Xaml.Controls.Border#VirtualDesktopSwitcherBackground", {
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness=$BorderThickness",
        L"Background:=$Background",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.SwitchItemListViewItem > Grid > Border", {
        L"Background:=$Background",
        L"CornerRadius=$CornerRadius",
        L"BorderThickness:=$BorderThickness",
        L"BorderBrush:=$BorderBrush"}},
    ThemeTargetStyles{L"Border#VirtualDesktopBarBackground", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness=$BorderThickness",
        L"CornerRadius=$CornerRadius",
        L"Margin=0,0,0,-3"}},
    ThemeTargetStyles{L"Border#HoverFlyoutBackground", {
        L"BorderBrush:=$BorderBrush",
        L"CornerRadius=$CornerRadius",
        L"BorderThickness=$BorderThickness",
        L"Background:=$Background"}},
    ThemeTargetStyles{L"Taskbar.TaskbarBackground#HoverFlyoutBackgroundControl > Grid > Rectangle#BackgroundFill", {
        L"Fill:=Transparent"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.TextInput.Common.InputSwitcher > ContentControl > ContentPresenter > Grid", {
        L"BorderBrush:=$BorderBrush",
        L"CornerRadius=$CornerRadius",
        L"BorderThickness=$BorderThickness",
        L"Background:=$Background"}},
    ThemeTargetStyles{L"Taskbar.TaskListButton#TaskListButton", {
        L"CornerRadius=7",
        L"Padding=$TrayPadding",
        L"Visibility=0"}},
    ThemeTargetStyles{L"Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel > Windows.UI.Xaml.Controls.Grid > Windows.UI.Xaml.Controls.Border#BackgroundElement, Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel > Windows.UI.Xaml.Controls.Border#BackgroundElement", {
        L"CornerRadius=7",
        L"Padding=$TrayPadding",
        L"Visibility=0"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid@DockingStates", {
        L"Tag=horizontal",
        L"Tag@DockedLeft=vertical",
        L"Tag@DockedRight=vertical",
        L"Tag=>taskbarDock"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame", {
        L"HorizontalAlignment={{$TrayInFrame?`Left`:`Center`}}",
        L"Width={{taskbarDock==`vertical`?skip():`Auto`}}",
        L"Padding={{$TrayInFrame?0:`1,0,1,0`}}",
        L"MinWidth={{$TrayInFrame?$DockOffset+$DockWidth:skip()}}"}},
    ThemeTargetStyles{L"StackPanel#SystemTrayFrameGrid, Grid#SystemTrayFrameGrid", {
        L"Visibility=0"}},
    ThemeTargetStyles{L"Grid#IconPanel > Border#BackgroundElement, Taskbar.TaskListLabeledButtonPanel > Border#BackgroundElement", {
        L"Visibility=0"}},
    ThemeTargetStyles{L"Taskbar.ExperienceToggleButton#LaunchListButton[AutomationProperties.AutomationId=StartButton]", {
        L"Visibility=0"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.TextInput.Common.InputSwitcher > ContentControl > ContentPresenter > Grid > Grid", {
        L"Background:=Transparent",
        L"BorderBrush:=Transparent"}},
    ThemeTargetStyles{L"Taskbar.TaskItemThumbnailView > Grid@CommonStates > Border#BackgroundBorder", {
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopElementThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#MainBorder", {
        L"CornerRadius:=$CornerRadius",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness",
        L"Background:=$Background",
        L"Margin=0,0,0,0"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopElementThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#BorderHighlight", {
        L"CornerRadius:=$CornerRadius",
        L"Visibility=1"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopElementThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#ActiveDesktopPill", {
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.NewVirtualDesktopElementThemed#NewVirtualDesktopButtonThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#MainBorder", {
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.NewVirtualDesktopElementThemed#NewVirtualDesktopButtonThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#BorderHighlight", {
        L"CornerRadius:=$CornerRadius",
        L"Visibility=1"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.MenuFlyoutPresenter > Windows.UI.Xaml.Controls.Border", {
        L"Background:=$Background",
        L"CornerRadius:=$CornerRadius",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness"}},
    ThemeTargetStyles{L"Taskbar.TaskbarBackground#BackgroundControl > Windows.UI.Xaml.Controls.Grid > Windows.UI.Xaml.Shapes.Rectangle#BackgroundFill", {
        L"Visibility=Collapsed"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.AltTab > Windows.UI.Xaml.Controls.Grid#ModalRootGrid > Windows.UI.Xaml.Controls.Border#BackgroundElement", {
        L"Background=Transparent",
        L"BorderThickness=0",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.AltTab > Windows.UI.Xaml.Controls.Grid#ModalRootGrid > Windows.UI.Xaml.Controls.Border#BackgroundElement > WindowsInternal.ComposableShell.Experiences.Switcher.SwitchItemList", {
        L"Background:=$Background",
        L"BorderThickness:=$BorderThickness",
        L"BorderBrush:=$BorderBrush",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid", {
        L"Background:={{$TrayInFrame?`$Background`:skip()}}",
        L"BorderBrush:={{$TrayInFrame?`$BorderBrush`:skip()}}",
        L"BorderThickness={{$TrayInFrame?$BorderThickness:skip()}}",
        L"CornerRadius={{$TrayInFrame?$CornerRadius:skip()}}",
        L"Margin={{$TrayInFrame?$DockOffset:skip()}},0,{{$TrayInFrame?max(FrostyRepeaterWidth-$DockOffset-$DockWidth,0):skip()}},0"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid > Rectangle#BackgroundFill", {
        L"Visibility=Collapsed"}},
    ThemeTargetStyles{L"Rectangle#BackgroundStroke", {
        L"Visibility=Collapsed"}},
    ThemeTargetStyles{L"Taskbar.AugmentedEntryPointButton#AugmentedEntryPointButton > Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel", {
        L"Margin=0"}},
    ThemeTargetStyles{L"Taskbar.Gripper#GripperControl", {
        L"Width=Auto",
        L"MinWidth=24"}},
    ThemeTargetStyles{L"StackPanel#SystemTrayFrameGrid, Grid#SystemTrayFrameGrid", {
        L"Background:=$Background",
        L"CornerRadius:=$CornerRadius",
        L"BorderThickness:=$BorderThickness",
        L"BorderBrush:=$BorderBrush",
        L"BackgroundSizing=InnerBorderEdge"}},
    ThemeTargetStyles{L"SearchUx.SearchUI.SearchIconButton > SearchUx.SearchUI.SearchButtonRootGrid#SearchBoxButtonRootPanel > Windows.UI.Xaml.Controls.Grid > Windows.UI.Xaml.Controls.Border#BackgroundElement, SearchUx.SearchUI.SearchIconButton > SearchUx.SearchUI.SearchButtonRootGrid#SearchBoxButtonRootPanel > Windows.UI.Xaml.Controls.Border#BackgroundElement", {
        L"CornerRadius:=7",
        L"Padding=$TrayPadding"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#SearchPillBackgroundElement", {
        L"CornerRadius:=7",
        L"Padding=$TrayPadding"}},
    ThemeTargetStyles{L"Border#TaskbarSearchBackground", {
        L"CornerRadius=$CornerRadius",
        L"Background:=$Background",
        L"BorderThickness=$BorderThickness",
        L"BorderBrush:=$BorderBrush"}},
    ThemeTargetStyles{L"SystemTray.NotifyIconView > Grid#ContainerGrid > Border#BackgroundBorder", {
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"Taskbar.TaskbarExtensionElement > ContentPresenter > SystemTray.SystemTrayFrame", {
        L"ActualWidth=>TrayInFrameWidth",
        L"Margin={{$TrayInFrame?(containerGridWidth-$DockOffset-3-FrostyRepeaterWidth):skip()}},0,{{$TrayInFrame?-(containerGridWidth-$DockOffset-3-FrostyRepeaterWidth):skip()}},-4"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid > Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater", {
        L"HorizontalAlignment={{$TrayInFrame?`Left`:skip()}}",
        L"MaxWidth={{$TrayInFrame?containerGridWidth-TrayInFrameWidth-5.5:skip()}}",
        L"ActualWidth=>FrostyRepeaterWidth"}},
    ThemeTargetStyles{L"Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.ExperienceToggleButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.TaskListButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.AugmentedEntryPointButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.TaskbarExtensionElement, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.OverflowToggleButton", {
        L"Margin={{$TrayInFrame?3+$DockOffset:skip()}},0,{{$TrayInFrame?-(3+$DockOffset):skip()}},0"}},
    ThemeTargetStyles{L":root > ScrollViewer > ScrollContentPresenter > Border", {
        L"ActualWidth=>containerGridWidth"}},
}, {
    L"Background=<WindhawkBlur BlurAmount=\"20\" TintColor=\"{ThemeResource SystemChromeDarkColor}\" TintOpacity=\"0.15\" />",
    L"BorderBrush2=<LinearGradientBrush StartPoint=\"0,0\" EndPoint=\"0,1\"><GradientStop Color=\"{ThemeResource SystemChromeHighColor}\" Offset=\"0.0\" /><GradientStop Color=\"{ThemeResource SystemChromeLowColor}\" Offset=\"0.25\" /><GradientStop Color=\"{ThemeResource SystemChromeHighColor}\" Offset=\"1\" /></LinearGradientBrush>",
    L"BorderThickness=1",
    L"CornerRadius=10",
    L"BorderBrush=<LinearGradientBrush StartPoint=\"0,0\" EndPoint=\"0,1\"><GradientStop Color=\"#50808080\" Offset=\"0.0\" /><GradientStop Color=\"#50404040\" Offset=\"0.25\" /><GradientStop Color=\"#50808080\" Offset=\"1\" /></LinearGradientBrush>",
    L"Background2=<AcrylicBrush TintColor=\"{ThemeResource SystemChromeAltHighColor}\" TintOpacity=\"0.3\" FallbackColor=\"{ThemeResource SystemChromeAltHighColor}\" />",
    L"TrayPadding=2,4,2,4",
    L"ElementBG=<SolidColorBrush Color=\"{ThemeResource SystemChromeAltHighColor}\" Opacity=\"0.3\" />",
    L"ElementBorderThickness=1",
    L"ElementBorderBrush=<LinearGradientBrush StartPoint=\"0,0\" EndPoint=\"0,1\"><GradientStop Color=\"#50808080\" Offset=\"1\" /><GradientStop Color=\"#50606060\" Offset=\"0.15\" /></LinearGradientBrush>",
    L"ElementCornerRadius=10",
    L"Background3=Transparent",
    L"BorderBrush3=Transparent",
    L"TrayInFrame=(TrayInFrameWidth==``?0:taskbarDock!=`vertical`)",
    L"DockWidth=(FrostyRepeaterWidth-TrayInFrameWidth+5.5)",
    L"DockOffset=max((containerGridWidth-$DockWidth)/2,0)",
}};

const Theme g_themeFrostyLiquidGlass = {{
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid", {
        L"Margin=0,0,0,4",
        L"BorderThickness={{$TrayInFrame?0:$BorderThickness}}",
        L"BorderBrush:={{$TrayInFrame?skip():`$BorderBrush`}}",
        L"CornerRadius={{$TrayInFrame?0:$CornerRadius}}",
        L"Background:={{$TrayInFrame?skip():`$Background`}}",
        L"Padding={{$TrayInFrame?0:`2,0,1.5,0`}}"}},
    ThemeTargetStyles{L"Taskbar.AugmentedEntryPointButton#AugmentedEntryPointButton > Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel", {
        L"Margin=3.5",
        L"Background:=$Background",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"StackPanel#SystemTrayFrameGrid, Grid#SystemTrayFrameGrid", {
        L"Margin=12,0,12,4",
        L"Background:=$Background",
        L"BorderThickness=$BorderThickness",
        L"BorderBrush:=$BorderBrush",
        L"CornerRadius=$CornerRadius",
        L"Padding=-1,0,-1,0"}},
    ThemeTargetStyles{L"SystemTray.ChevronIconView", {
        L"Padding=4.5,4,2,4",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.NotifyIconView#NotifyItemIcon", {
        L"Padding=$TrayPadding",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.OmniButton#ControlCenterButton", {
        L"Padding=$TrayPadding",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.OmniButton#NotificationCenterButton", {
        L"Padding=2,4,4.5,4",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.OmniButton#NotificationCenterButton > Grid > ContentPresenter > ItemsPresenter > StackPanel > ContentPresenter > SystemTray.IconView#SystemTrayIcon > Grid", {
        L"Padding=2,2,5,4",
        L"CornerRadius=7",
        L"HorizontalAlignment=Center"}},
    ThemeTargetStyles{L"SystemTray.IconView#SystemTrayIcon > Grid#ContainerGrid > ContentPresenter#ContentPresenter > Grid#ContentGrid > SystemTray.TextIconContent > Grid#ContainerGrid", {
        L"Padding=$TrayPadding",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.StackListView#IconStack > ItemsPresenter > StackPanel > ContentPresenter > SystemTray.IconView#SystemTrayIcon", {
        L"Padding=$TrayPadding",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"SystemTray.Stack#ShowDesktopStack", {
        L"Visibility=1"}},
    ThemeTargetStyles{L"Taskbar.Gripper#GripperControl", {
        L"Width=Auto"}},
    ThemeTargetStyles{L"SystemTray.SystemTrayFrame", {
        L"HorizontalAlignment=Right",
        L"CornerRadius=$CornerRadius",
        L"Width=Auto"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Grid#AugmentedEntryPointContentGrid", {
        L"Margin=4,0,0,0",
        L"HorizontalAlignment=Center"}},
    ThemeTargetStyles{L"TextBlock#TimeInnerTextBlock", {
        L"FontSize=13",
        L"FontFamily=Segoe UI VF",
        L"Margin=0",
        L"Padding=0",
        L"RenderTransform:=<TranslateTransform X=\"5\" Y=\"2\" />",
        L"Width=Auto"}},
    ThemeTargetStyles{L"TextBlock#DateInnerTextBlock", {
        L"Visibility=1",
        L"RenderTransform:=<TranslateTransform X=\"4\" Y=\"0\" />",
        L"FontSize=11",
        L"FontFamily=Segoe UI VF"}},
    ThemeTargetStyles{L"TextBlock#InnerTextBlock[Text=\uE971], TextBlock#InnerTextBlock[Text=\uE972]", {
        L"Text=\uED14"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Grid#ConfirmatorMainGrid", {
        L"BorderThickness=$BorderThickness",
        L"BorderBrush:=$BorderBrush",
        L"Background:=$Background",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"TextBlock#SearchBoxTextBlock", {
        L"Text=Search",
        L"FontSize=10",
        L"FontFamily=vivo Sans EN VF"}},
    ThemeTargetStyles{L"SystemTray.OmniButton#NotificationCenterButton > Grid > ContentPresenter > ItemsPresenter > StackPanel > ContentPresenter > SystemTray.IconView#SystemTrayIcon > Grid > Grid > SystemTray.TextIconContent", {
        L"Visibility=1"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Button", {
        L"BorderThickness=1",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#OverflowFlyoutBackgroundBorder", {
        L"BorderThickness=$BorderThickness",
        L"BorderBrush:=$BorderBrush",
        L"Background:=$Background",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopBarElement#VirtualDesktopBar", {
        L"CornerRadius=$CornerRadius",
        L"Background:=$Background"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#BackgroundDimmingLayer", {
        L"Background:=Transparent",
        L"BorderThickness=0",
        L"CornerRadius=0"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#SnapBarBorder", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness=$BorderThickness",
        L"RenderTransform:=<TranslateTransform X=\"0\" Y=\"10\" />",
        L"Margin=0,0,0,-10",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#SnapPickerBorder", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness=$BorderThickness",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#SearchPillBackgroundElement", {
        L"BorderBrush:=$ElementBorderBrush",
        L"CornerRadius=$ElementCornerRadius",
        L"BorderThickness=$ElementBorderThickness",
        L"Margin=0"}},
    ThemeTargetStyles{L"Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel", {
        L"RenderTransform:=<TranslateTransform X=\"0\" Y=\"0\" />",
        L"Padding=1.5,4,1.5,4"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.ToolTip > Windows.UI.Xaml.Controls.ContentPresenter#LayoutRoot", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"SearchUx.SearchUI.SearchButtonControl", {
        L"Width=Auto",
        L"Margin=-1,0,-1,0",
        L"Padding=$TrayPadding",
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopBarElement > Windows.UI.Xaml.Controls.Grid#GridElement > Windows.UI.Xaml.Controls.Border#VirtualDesktopSwitcherBackground", {
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness=$BorderThickness",
        L"Background:=$Background",
        L"CornerRadius=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.SwitchItemListViewItem > Grid > Border", {
        L"Background:=$Background",
        L"CornerRadius=$CornerRadius",
        L"BorderThickness:=$BorderThickness",
        L"BorderBrush:=$BorderBrush"}},
    ThemeTargetStyles{L"Border#VirtualDesktopBarBackground", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness=$BorderThickness",
        L"CornerRadius=$CornerRadius",
        L"Margin=0,0,0,-3"}},
    ThemeTargetStyles{L"Border#HoverFlyoutBackground", {
        L"BorderBrush:=$BorderBrush",
        L"CornerRadius=$CornerRadius",
        L"BorderThickness=$BorderThickness",
        L"Background:=$Background"}},
    ThemeTargetStyles{L"Taskbar.TaskbarBackground#HoverFlyoutBackgroundControl > Grid > Rectangle#BackgroundFill", {
        L"Fill:=Transparent"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.TextInput.Common.InputSwitcher > ContentControl > ContentPresenter > Grid", {
        L"BorderBrush:=$BorderBrush",
        L"CornerRadius=$CornerRadius",
        L"BorderThickness=$BorderThickness",
        L"Background:=$Background"}},
    ThemeTargetStyles{L"Taskbar.TaskListButton#TaskListButton", {
        L"CornerRadius=7",
        L"Padding=$TrayPadding",
        L"Visibility=0"}},
    ThemeTargetStyles{L"Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel > Windows.UI.Xaml.Controls.Grid > Windows.UI.Xaml.Controls.Border#BackgroundElement, Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel > Windows.UI.Xaml.Controls.Border#BackgroundElement", {
        L"CornerRadius=7",
        L"Padding=$TrayPadding",
        L"Visibility=0"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid@DockingStates", {
        L"Tag=horizontal",
        L"Tag@DockedLeft=vertical",
        L"Tag@DockedRight=vertical",
        L"Tag=>taskbarDock"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame", {
        L"HorizontalAlignment={{$TrayInFrame?`Left`:`Center`}}",
        L"Width={{taskbarDock==`vertical`?skip():`Auto`}}",
        L"Padding={{$TrayInFrame?0:`1,0,1,0`}}",
        L"MinWidth={{$TrayInFrame?$DockOffset+$DockWidth:skip()}}"}},
    ThemeTargetStyles{L"StackPanel#SystemTrayFrameGrid, Grid#SystemTrayFrameGrid", {
        L"Visibility=0"}},
    ThemeTargetStyles{L"Grid#IconPanel > Border#BackgroundElement, Taskbar.TaskListLabeledButtonPanel > Border#BackgroundElement", {
        L"Visibility=0"}},
    ThemeTargetStyles{L"Taskbar.ExperienceToggleButton#LaunchListButton[AutomationProperties.AutomationId=StartButton]", {
        L"Visibility=0"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.TextInput.Common.InputSwitcher > ContentControl > ContentPresenter > Grid > Grid", {
        L"Background:=Transparent",
        L"BorderBrush:=Transparent"}},
    ThemeTargetStyles{L"Taskbar.TaskItemThumbnailView > Grid@CommonStates > Border#BackgroundBorder", {
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopElementThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#MainBorder", {
        L"CornerRadius:=$CornerRadius",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness",
        L"Background:=$Background",
        L"Margin=0,0,0,0"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopElementThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#BorderHighlight", {
        L"CornerRadius:=$CornerRadius",
        L"Visibility=1"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopElementThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#ActiveDesktopPill", {
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.NewVirtualDesktopElementThemed#NewVirtualDesktopButtonThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#MainBorder", {
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.NewVirtualDesktopElementThemed#NewVirtualDesktopButtonThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#BorderHighlight", {
        L"CornerRadius:=$CornerRadius",
        L"Visibility=1"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.MenuFlyoutPresenter > Windows.UI.Xaml.Controls.Border", {
        L"Background:=$Background",
        L"CornerRadius:=$CornerRadius",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness"}},
    ThemeTargetStyles{L"Taskbar.TaskbarBackground#BackgroundControl > Windows.UI.Xaml.Controls.Grid > Windows.UI.Xaml.Shapes.Rectangle#BackgroundFill", {
        L"Visibility=Collapsed"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.AltTab > Windows.UI.Xaml.Controls.Grid#ModalRootGrid > Windows.UI.Xaml.Controls.Border#BackgroundElement", {
        L"Background=Transparent",
        L"BorderThickness=0",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.AltTab > Windows.UI.Xaml.Controls.Grid#ModalRootGrid > Windows.UI.Xaml.Controls.Border#BackgroundElement > WindowsInternal.ComposableShell.Experiences.Switcher.SwitchItemList", {
        L"Background:=$Background",
        L"BorderThickness:=$BorderThickness",
        L"BorderBrush:=$BorderBrush",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid", {
        L"Background:={{$TrayInFrame?`$Background`:skip()}}",
        L"BorderBrush:={{$TrayInFrame?`$BorderBrush`:skip()}}",
        L"BorderThickness={{$TrayInFrame?$BorderThickness:skip()}}",
        L"CornerRadius={{$TrayInFrame?$CornerRadius:skip()}}",
        L"Margin={{$TrayInFrame?$DockOffset:skip()}},0,{{$TrayInFrame?max(FrostyRepeaterWidth-$DockOffset-$DockWidth,0):skip()}},0"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid > Rectangle#BackgroundFill", {
        L"Visibility=Collapsed"}},
    ThemeTargetStyles{L"Rectangle#BackgroundStroke", {
        L"Visibility=Collapsed"}},
    ThemeTargetStyles{L"Taskbar.AugmentedEntryPointButton#AugmentedEntryPointButton > Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel", {
        L"Margin=0"}},
    ThemeTargetStyles{L"Taskbar.Gripper#GripperControl", {
        L"Width=Auto",
        L"MinWidth=24"}},
    ThemeTargetStyles{L"StackPanel#SystemTrayFrameGrid, Grid#SystemTrayFrameGrid", {
        L"Background:=$Background",
        L"CornerRadius:=$CornerRadius",
        L"BorderThickness:=$BorderThickness",
        L"BorderBrush:=$BorderBrush",
        L"BackgroundSizing=InnerBorderEdge"}},
    ThemeTargetStyles{L"SearchUx.SearchUI.SearchIconButton > SearchUx.SearchUI.SearchButtonRootGrid#SearchBoxButtonRootPanel > Windows.UI.Xaml.Controls.Grid > Windows.UI.Xaml.Controls.Border#BackgroundElement, SearchUx.SearchUI.SearchIconButton > SearchUx.SearchUI.SearchButtonRootGrid#SearchBoxButtonRootPanel > Windows.UI.Xaml.Controls.Border#BackgroundElement", {
        L"CornerRadius:=7",
        L"Padding=$TrayPadding"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Border#SearchPillBackgroundElement", {
        L"CornerRadius:=7",
        L"Padding=$TrayPadding"}},
    ThemeTargetStyles{L"Border#TaskbarSearchBackground", {
        L"CornerRadius=$CornerRadius",
        L"Background:=$Background",
        L"BorderThickness=$BorderThickness",
        L"BorderBrush:=$BorderBrush"}},
    ThemeTargetStyles{L"SystemTray.NotifyIconView > Grid#ContainerGrid > Border#BackgroundBorder", {
        L"CornerRadius=7"}},
    ThemeTargetStyles{L"Taskbar.TaskbarExtensionElement > ContentPresenter > SystemTray.SystemTrayFrame", {
        L"ActualWidth=>TrayInFrameWidth",
        L"Margin={{$TrayInFrame?(containerGridWidth-$DockOffset-3-FrostyRepeaterWidth):skip()}},0,{{$TrayInFrame?-(containerGridWidth-$DockOffset-3-FrostyRepeaterWidth):skip()}},-4"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid > Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater", {
        L"HorizontalAlignment={{$TrayInFrame?`Left`:skip()}}",
        L"MaxWidth={{$TrayInFrame?containerGridWidth-TrayInFrameWidth-5.5:skip()}}",
        L"ActualWidth=>FrostyRepeaterWidth"}},
    ThemeTargetStyles{L"Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.ExperienceToggleButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.TaskListButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.AugmentedEntryPointButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.TaskbarExtensionElement, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.OverflowToggleButton", {
        L"Margin={{$TrayInFrame?3+$DockOffset:skip()}},0,{{$TrayInFrame?-(3+$DockOffset):skip()}},0"}},
    ThemeTargetStyles{L"SystemTray.NotificationAreaOverflow > Grid#OverflowRootGrid > Border", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.SwitchItemListViewItem > Grid#Root > Border#BackgroundBorder", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.NewVirtualDesktopElementThemed#NewVirtualDesktopButtonThemed > Windows.UI.Xaml.Controls.Grid#MainGrid > Windows.UI.Xaml.Controls.Border#MainBorder", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"WindowsInternal.ComposableShell.Experiences.Switcher.SnapAssistList > Grid > Border#ListBackground", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Grid#VolumeConfirmator", {
        L"Background:=Transparent"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Grid#BrightnessConfirmator", {
        L"Background:=Transparent"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.Grid#TextConfirmator", {
        L"Background:=Transparent"}},
    ThemeTargetStyles{L"Popup > Windows.UI.Xaml.Controls.Border#InputSwitcherPopupBorder", {
        L"Background:=$Background",
        L"BorderBrush:=$BorderBrush",
        L"BorderThickness:=$BorderThickness",
        L"CornerRadius:=$CornerRadius"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.MenuFlyoutPresenter", {
        L"Background:=Transparent",
        L"BorderThickness=0"}},
    ThemeTargetStyles{L"Windows.UI.Xaml.Controls.ToolTip", {
        L"Background:=Transparent",
        L"BorderThickness=0"}},
    ThemeTargetStyles{L":root > ScrollViewer > ScrollContentPresenter > Border", {
        L"ActualWidth=>containerGridWidth"}},
}, {
    L"Background=<WindhawkLiquidGlass BlurAmount=\"20\" TintColor=\"{ThemeResource SystemChromeDarkColor}\" TintOpacity=\"0.15\" />",
    L"BorderBrush2=<LinearGradientBrush StartPoint=\"0,0\" EndPoint=\"0,1\"><GradientStop Color=\"{ThemeResource SystemChromeHighColor}\" Offset=\"0.0\" /><GradientStop Color=\"{ThemeResource SystemChromeLowColor}\" Offset=\"0.25\" /><GradientStop Color=\"{ThemeResource SystemChromeHighColor}\" Offset=\"1\" /></LinearGradientBrush>",
    L"BorderThickness=1",
    L"CornerRadius=10",
    L"BorderBrush=<LinearGradientBrush StartPoint=\"0,0\" EndPoint=\"0,1\"><GradientStop Color=\"#50808080\" Offset=\"0.0\" /><GradientStop Color=\"#50404040\" Offset=\"0.25\" /><GradientStop Color=\"#50808080\" Offset=\"1\" /></LinearGradientBrush>",
    L"Background2=<AcrylicBrush TintColor=\"{ThemeResource SystemChromeAltHighColor}\" TintOpacity=\"0.3\" FallbackColor=\"{ThemeResource SystemChromeAltHighColor}\" />",
    L"TrayPadding=2,4,2,4",
    L"ElementBG=<SolidColorBrush Color=\"{ThemeResource SystemChromeAltHighColor}\" Opacity=\"0.3\" />",
    L"ElementBorderThickness=1",
    L"ElementBorderBrush=<LinearGradientBrush StartPoint=\"0,0\" EndPoint=\"0,1\"><GradientStop Color=\"#50808080\" Offset=\"1\" /><GradientStop Color=\"#50606060\" Offset=\"0.15\" /></LinearGradientBrush>",
    L"ElementCornerRadius=10",
    L"Background3=Transparent",
    L"BorderBrush3=Transparent",
    L"TrayInFrame=(TrayInFrameWidth==``?0:taskbarDock!=`vertical`)",
    L"DockWidth=(FrostyRepeaterWidth-TrayInFrameWidth+5.5)",
    L"DockOffset=max((containerGridWidth-$DockWidth)/2,0)",
}};


// clang-format on

std::atomic<bool> g_initialized;
thread_local bool g_initializedForThread;

HANDLE g_restartExplorerPromptThread;
std::atomic<HWND> g_restartExplorerPromptWindow;

constexpr WCHAR kRestartExplorerPromptTitle[] =
    L"Windows 11 Taskbar Styler - Windhawk";
constexpr WCHAR kRestartExplorerPromptTextFormat[] =
    L"Restarting Explorer is required for the mod to activate.\n\nDo you want "
    L"to restart Explorer now?\n\nStatus code: 0x%08X";
constexpr WCHAR kRestartExplorerCommand[] =
    LR"(cmd /c "echo Terminating Explorer...)"
    LR"( & taskkill /f /im explorer.exe)"
    LR"( & timeout /t 1 /nobreak >nul)"
    LR"( & start explorer.exe)"
    LR"( & echo Starting Explorer...)"
    LR"( & timeout /t 3 /nobreak >nul")";

void PromptToRestartExplorer(HRESULT statusCode) {
    if (g_restartExplorerPromptThread) {
        if (WaitForSingleObject(g_restartExplorerPromptThread, 0) !=
            WAIT_OBJECT_0) {
            return;
        }

        CloseHandle(g_restartExplorerPromptThread);
    }

    g_restartExplorerPromptThread = CreateThread(
        nullptr, 0,
        [](LPVOID lpParameter) -> DWORD {
            HRESULT statusCode =
                static_cast<HRESULT>(reinterpret_cast<ULONG_PTR>(lpParameter));

            WCHAR promptText[256];
            _snwprintf_s(promptText, _TRUNCATE,
                         kRestartExplorerPromptTextFormat, statusCode);

            TASKDIALOGCONFIG taskDialogConfig{
                .cbSize = sizeof(taskDialogConfig),
                .dwFlags = TDF_ALLOW_DIALOG_CANCELLATION,
                .dwCommonButtons = TDCBF_YES_BUTTON | TDCBF_NO_BUTTON,
                .pszWindowTitle = kRestartExplorerPromptTitle,
                .pszMainIcon = TD_INFORMATION_ICON,
                .pszContent = promptText,
                .pfCallback = [](HWND hwnd, UINT msg, WPARAM wParam,
                                 LPARAM lParam, LONG_PTR lpRefData) -> HRESULT {
                    switch (msg) {
                        case TDN_CREATED:
                            g_restartExplorerPromptWindow = hwnd;
                            SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                                         SWP_NOMOVE | SWP_NOSIZE);
                            break;

                        case TDN_DESTROYED:
                            g_restartExplorerPromptWindow = nullptr;
                            break;
                    }

                    return S_OK;
                },
            };

            int button;
            if (SUCCEEDED(TaskDialogIndirect(&taskDialogConfig, &button,
                                             nullptr, nullptr)) &&
                button == IDYES) {
                WCHAR commandLine[ARRAYSIZE(kRestartExplorerCommand)];
                memcpy(commandLine, kRestartExplorerCommand,
                       sizeof(kRestartExplorerCommand));
                STARTUPINFO si = {
                    .cb = sizeof(si),
                };
                PROCESS_INFORMATION pi{};
                if (CreateProcess(nullptr, commandLine, nullptr, nullptr, FALSE,
                                  0, nullptr, nullptr, &si, &pi)) {
                    CloseHandle(pi.hThread);
                    CloseHandle(pi.hProcess);
                }
            }

            return 0;
        },
        reinterpret_cast<LPVOID>(static_cast<ULONG_PTR>(statusCode)), 0,
        nullptr);
}

// An InstanceHandle is the address of an interface on the element, so it names
// an element only for as long as that element lives: an element allocated over
// a destroyed one is reported under the same handle. Everything the mod records
// is therefore keyed by an id minted per reported element, which is never
// reused, rather than by the handle itself.
enum class ElementId : uint64_t { None = 0 };

ElementId GetOrCreateElementId(
    InstanceHandle handle,
    winrt::Windows::Foundation::IInspectable const& element);
ElementId FindElementId(InstanceHandle handle);
void ForgetElementId(InstanceHandle handle);

void ApplyCustomizations(ElementId elementId,
                         winrt::Windows::UI::Xaml::FrameworkElement element,
                         PCWSTR fallbackClassName);
void CleanupCustomizations(ElementId elementId);
void QueueDiagnosticsRelease(InstanceHandle handle);

void HandleClickThroughIslandRoot(
    winrt::Windows::Foundation::IInspectable const& inspectable);

HMODULE GetCurrentModuleHandle() {
    HMODULE module;
    if (!GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           L"", &module)) {
        return nullptr;
    }

    return module;
}

// The XAML composition diagnostics rebuild a process-wide visual tree walker
// without any locking whenever a DirectComposition visual is added, so any UI
// thread which adds one corrupts the heap while another thread is in the same
// code. Only element mutations are needed here, and those are reported by an
// unrelated code path, so the composition diagnostics are kept from being
// created at all: XamlDiagnostics::CreateCompVisualDiag skips them when the
// HKLM\Software\Microsoft\XAML\Debug\DisableCompositionDiag value is 1.
// Windows.UI.Xaml.dll reads and caches the value once, from within
// AdviseVisualTreeChange, so answering that single read is enough.
thread_local bool g_reportCompositionDiagAsDisabled;

////////////////////////////////////////////////////////////////////////////////
// clang-format off

#pragma region winrt_hpp

#include <Unknwn.h>
#include <weakreference.h>
#include <winrt/base.h>

// forward declare namespaces we alias
namespace winrt {
    namespace Windows {
        namespace Foundation {}
        namespace UI::Xaml {}
    }
}

// alias some long namespaces for convenience
namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;

// A weak reference for the object, or an empty one when the object is null or
// doesn't support weak references: cppwinrt's make_weak dereferences a null
// pointer for an object without that support instead of reporting it. Throws,
// as make_weak does, when the object supports weak references but one can't be
// made.
winrt::weak_ref<wf::IInspectable> TryMakeWeak(wf::IInspectable const& object)
{
    if (!object.try_as<::IWeakReferenceSource>())
    {
        return nullptr;
    }

    return winrt::make_weak(object);
}

#pragma endregion  // winrt_hpp

#pragma region visualtreewatcher_hpp

#include <winrt/Windows.UI.Xaml.h>

// XamlDiagnostics implements this interface too, and xamlom.h does not declare
// it. UnregisterInstance closes the runtime object cached for a handle, the
// only reference the diagnostics keep to an element once it was reported.
static constexpr GUID IID_IXamlDiagnosticsTestHooks =
    {0x735941a2, 0x3ee3, 0x495a, {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};

struct IXamlDiagnosticsTestHooks : IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetDispatcherQueueForObject(InstanceHandle handle, void** dispatcherQueue) = 0;
};

// The handle a mutation callback would report for an element, for elements
// which were reached some other way, e.g. by walking the visual tree. Derived
// the way the diagnostics derive it, by querying IInspectable and taking the
// pointer, and not through GetHandleFromIInspectable: that one creates the
// runtime object when none is cached, so asking it about an element whose
// reference was released would take a new reference and pin it again.
InstanceHandle HandleFromInspectable(wf::IInspectable const& instance)
{
    winrt::com_ptr<::IInspectable> inspectable;
    winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(instance))->QueryInterface(winrt::guid_of<wf::IInspectable>(), inspectable.put_void()));
    return reinterpret_cast<InstanceHandle>(inspectable.get());
}

class VisualTreeWatcher : public winrt::implements<VisualTreeWatcher, IVisualTreeServiceCallback2, winrt::non_agile>
{
public:
    VisualTreeWatcher(winrt::com_ptr<IUnknown> site);

    VisualTreeWatcher(const VisualTreeWatcher&) = delete;
    VisualTreeWatcher& operator=(const VisualTreeWatcher&) = delete;

    VisualTreeWatcher(VisualTreeWatcher&&) = delete;
    VisualTreeWatcher& operator=(VisualTreeWatcher&&) = delete;

    ~VisualTreeWatcher();

    void UnadviseVisualTreeChange();

    void ReleaseDiagnosticsReference(InstanceHandle handle);

    bool TakeDiagnosticsReference(wf::IInspectable const& element);

    std::vector<DWORD> GetCallbackThreadIds();

private:
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation, VisualElement element, VisualMutationType mutationType) override;
    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle element, VisualElementState elementState, LPCWSTR context) noexcept override;

    void RecordCallbackThread();

    wf::IInspectable FromHandle(InstanceHandle handle)
    {
        wf::IInspectable obj;
        winrt::check_hresult(m_XamlDiagnostics->GetIInspectableFromHandle(handle, reinterpret_cast<::IInspectable**>(winrt::put_abi(obj))));
        return obj;
    }

    winrt::com_ptr<IXamlDiagnostics> m_XamlDiagnostics = nullptr;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_XamlDiagnosticsTestHooks = nullptr;

    winrt::slim_mutex m_callbackThreadIdsLock;
    std::vector<DWORD> m_callbackThreadIds;
};

#pragma endregion  // visualtreewatcher_hpp

#pragma region visualtreewatcher_cpp

VisualTreeWatcher::VisualTreeWatcher(winrt::com_ptr<IUnknown> site) :
    m_XamlDiagnostics(site.as<IXamlDiagnostics>())
{
    Wh_Log(L"Constructing VisualTreeWatcher");

    HRESULT hr = m_XamlDiagnostics->QueryInterface(IID_IXamlDiagnosticsTestHooks, m_XamlDiagnosticsTestHooks.put_void());
    if (FAILED(hr)) {
        Wh_Log(L"IXamlDiagnosticsTestHooks is unavailable, elements will be leaked: %08X", hr);
    }

    // winrt::check_hresult(m_XamlDiagnostics.as<IVisualTreeService3>()->AdviseVisualTreeChange(this));

    // Calling AdviseVisualTreeChange from the current thread causes the app to
    // hang in Advising::RunOnUIThread sometimes. Creating a new thread and
    // calling it from there fixes it.
    HANDLE thread = CreateThread(
        nullptr, 0,
        [](LPVOID lpParam) -> DWORD {
            auto watcher = reinterpret_cast<VisualTreeWatcher*>(lpParam);
            auto service = watcher->m_XamlDiagnostics.as<IVisualTreeService3>();
            g_reportCompositionDiagAsDisabled = true;
            HRESULT hr = service->AdviseVisualTreeChange(watcher);
            g_reportCompositionDiagAsDisabled = false;
            watcher->Release();
            if (FAILED(hr)) {
                Wh_Log(L"AdviseVisualTreeChange failed with error %08X", hr);
                PromptToRestartExplorer(hr);
            }
            return 0;
        },
        this, 0, nullptr);
    if (thread) {
        AddRef();
        CloseHandle(thread);
    }
}

VisualTreeWatcher::~VisualTreeWatcher()
{
    Wh_Log(L"Destructing VisualTreeWatcher");
}

void VisualTreeWatcher::UnadviseVisualTreeChange()
{
    Wh_Log(L"UnadviseVisualTreeChange VisualTreeWatcher");
    HRESULT hr = m_XamlDiagnostics.as<IVisualTreeService3>()->UnadviseVisualTreeChange(this);
    if (FAILED(hr)) {
        Wh_Log(L"UnadviseVisualTreeChange failed with error %08X", hr);
    }
}

void VisualTreeWatcher::ReleaseDiagnosticsReference(InstanceHandle handle)
{
    if (!m_XamlDiagnosticsTestHooks) {
        return;
    }

    HRESULT hr = m_XamlDiagnosticsTestHooks->UnregisterInstance(handle);
    if (FAILED(hr)) {
        Wh_Log(L"UnregisterInstance failed with error %08X", hr);
    }
}

// GetHandleFromIInspectable creates the runtime object of an element which has
// none cached, and that object holds the element until its removal is reported.
bool VisualTreeWatcher::TakeDiagnosticsReference(wf::IInspectable const& element)
{
    InstanceHandle handle;
    HRESULT hr = m_XamlDiagnostics->GetHandleFromIInspectable(reinterpret_cast<::IInspectable*>(winrt::get_abi(element)), &handle);
    if (FAILED(hr)) {
        Wh_Log(L"GetHandleFromIInspectable failed with error %08X", hr);
        return false;
    }

    return true;
}

std::vector<DWORD> VisualTreeWatcher::GetCallbackThreadIds()
{
    winrt::slim_lock_guard lock(m_callbackThreadIdsLock);
    return m_callbackThreadIds;
}

void VisualTreeWatcher::RecordCallbackThread()
{
    DWORD threadId = GetCurrentThreadId();

    winrt::slim_lock_guard lock(m_callbackThreadIdsLock);
    if (std::find(m_callbackThreadIds.begin(), m_callbackThreadIds.end(), threadId) == m_callbackThreadIds.end()) {
        m_callbackThreadIds.push_back(threadId);
    }
}

HRESULT VisualTreeWatcher::OnVisualTreeChange(ParentChildRelation relation, VisualElement element, VisualMutationType mutationType) try
{
    RecordCallbackThread();

    Wh_Log(L"========================================");

    switch (mutationType)
    {
    case Add:
        Wh_Log(L"Mutation type: Add %llu", element.Handle);
        break;

    case Remove:
        Wh_Log(L"Mutation type: Remove %llu", element.Handle);
        break;

    default:
        Wh_Log(L"Mutation type: %d %llu", static_cast<int>(mutationType), element.Handle);
        break;
    }

    Wh_Log(L"Element type: %s", element.Type);

    if (!g_initializedForThread)
    {
        Wh_Log(L"Not initialized for thread %u", GetCurrentThreadId());
        return S_OK;
    }

    // Caught here rather than by the handler below, so that the bookkeeping
    // which hands the element's reference back still runs when the styling work
    // throws. Otherwise a single failed element would be held for good.
    try
    {
        if (mutationType == Add)
        {
            const auto inspectable = FromHandle(element.Handle);
            auto elementId = GetOrCreateElementId(element.Handle, inspectable);
            auto frameworkElement = inspectable.try_as<wux::FrameworkElement>();
            if (frameworkElement)
            {
                Wh_Log(L"FrameworkElement name: %s", frameworkElement.Name().c_str());
                if (elementId == ElementId::None)
                {
                    Wh_Log(L"Skipping element which can't be given an id");
                }
                else
                {
                    ApplyCustomizations(elementId, frameworkElement, element.Type);
                }
            }
            else
            {
                Wh_Log(L"Skipping non-FrameworkElement");
                HandleClickThroughIslandRoot(inspectable);
            }
        }
        else if (mutationType == Remove)
        {
            CleanupCustomizations(FindElementId(element.Handle));
        }
    }
    catch (...)
    {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }

    if (mutationType == Add)
    {
        QueueDiagnosticsRelease(element.Handle);
        QueueDiagnosticsRelease(relation.Parent);
    }
    else if (mutationType == Remove)
    {
        // Queued rather than released outright: this report arrives from inside
        // the Leave walk which is still visiting the subtree being removed.
        QueueDiagnosticsRelease(element.Handle);
        ForgetElementId(element.Handle);
    }

    return S_OK;
}
catch (...)
{
    HRESULT hr = winrt::to_hresult();
    Wh_Log(L"Error %08X", hr);

    // Returning an error prevents (some?) further messages, always return
    // success.
    // return hr;
    return S_OK;
}

HRESULT VisualTreeWatcher::OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept
{
    return S_OK;
}

#pragma endregion  // visualtreewatcher_cpp

#pragma region tap_hpp

#include <ocidl.h>

// Read by the UI threads while the thread which injects or uninitializes the TAP
// replaces it.
[[clang::no_destroy]] winrt::com_ptr<VisualTreeWatcher> g_visualTreeWatcher;
SRWLOCK g_visualTreeWatcherLock = SRWLOCK_INIT;

// {C85D8CC7-5463-40E8-A432-F5916B6427E5}
static constexpr CLSID CLSID_WindhawkTAP = { 0xc85d8cc7, 0x5463, 0x40e8, { 0xa4, 0x32, 0xf5, 0x91, 0x6b, 0x64, 0x27, 0xe5 } };

class WindhawkTAP : public winrt::implements<WindhawkTAP, IObjectWithSite, winrt::non_agile>
{
public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown *pUnkSite) override;
    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void **ppvSite) noexcept override;

private:
    winrt::com_ptr<IUnknown> site;
};

#pragma endregion  // tap_hpp

#pragma region tap_cpp

winrt::com_ptr<VisualTreeWatcher> GetVisualTreeWatcher()
{
    AcquireSRWLockShared(&g_visualTreeWatcherLock);
    auto watcher = g_visualTreeWatcher;
    ReleaseSRWLockShared(&g_visualTreeWatcherLock);
    return watcher;
}

// Hands the previous watcher back to be unadvised and released outside the
// lock: both can wait on the UI threads, which take it.
winrt::com_ptr<VisualTreeWatcher> ExchangeVisualTreeWatcher(winrt::com_ptr<VisualTreeWatcher> watcher)
{
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    std::swap(g_visualTreeWatcher, watcher);
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    return watcher;
}

HRESULT WindhawkTAP::SetSite(IUnknown *pUnkSite) try
{
    // Only ever 1 VTW at once.
    if (auto previous = ExchangeVisualTreeWatcher(nullptr))
    {
        previous->UnadviseVisualTreeChange();
    }

    site.copy_from(pUnkSite);

    if (site)
    {
        // Decrease refcount increased by InitializeXamlDiagnosticsEx.
        FreeLibrary(GetCurrentModuleHandle());

        ExchangeVisualTreeWatcher(winrt::make_self<VisualTreeWatcher>(site));
    }

    return S_OK;
}
catch (...)
{
    HRESULT hr = winrt::to_hresult();
    Wh_Log(L"Error %08X", hr);
    return hr;
}

HRESULT WindhawkTAP::GetSite(REFIID riid, void **ppvSite) noexcept
{
    return site.as(riid, ppvSite);
}

#pragma endregion  // tap_cpp

#pragma region simplefactory_hpp

#include <Unknwn.h>

template<class T>
struct SimpleFactory : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile>
{
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppvObject) override try
    {
        if (!pUnkOuter)
        {
            *ppvObject = nullptr;
            return winrt::make<T>().as(riid, ppvObject);
        }
        else
        {
            return CLASS_E_NOAGGREGATION;
        }
    }
    catch (...)
    {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
        return hr;
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override
    {
        return S_OK;
    }
};

#pragma endregion  // simplefactory_hpp

#pragma region module_cpp

#include <combaseapi.h>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"

__declspec(dllexport)
_Use_decl_annotations_ STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try
{
    if (rclsid == CLSID_WindhawkTAP)
    {
        *ppv = nullptr;
        return winrt::make<SimpleFactory<WindhawkTAP>>().as(riid, ppv);
    }
    else
    {
        return CLASS_E_CLASSNOTAVAILABLE;
    }
}
catch (...)
{
    HRESULT hr = winrt::to_hresult();
    Wh_Log(L"Error %08X", hr);
    return hr;
}

__declspec(dllexport)
_Use_decl_annotations_ STDAPI DllCanUnloadNow()
{
    if (winrt::get_module_lock())
    {
        return S_FALSE;
    }
    else
    {
        return S_OK;
    }
}

#pragma clang diagnostic pop

#pragma endregion  // module_cpp

#pragma region api_cpp

bool g_inInjectWindhawkTAP = false;

using PFN_INITIALIZE_XAML_DIAGNOSTICS_EX = decltype(&InitializeXamlDiagnosticsEx);

HRESULT InjectWindhawkTAP() noexcept
{
    HMODULE module = GetCurrentModuleHandle();
    if (!module)
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    WCHAR location[MAX_PATH];
    switch (GetModuleFileName(module, location, ARRAYSIZE(location)))
    {
    case 0:
    case ARRAYSIZE(location):
        return HRESULT_FROM_WIN32(GetLastError());
    }

    const HMODULE wux(LoadLibraryEx(L"Windows.UI.Xaml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32));
    if (!wux) [[unlikely]]
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    const auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(GetProcAddress(wux, "InitializeXamlDiagnosticsEx"));
    if (!ixde) [[unlikely]]
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    // I didn't find a better way than trying many connections until one works.
    // Reference:
    // https://github.com/microsoft/microsoft-ui-xaml/blob/d74a0332cf0d5e58f12eddce1070fa7a79b4c2db/src/dxaml/xcp/dxaml/lib/DXamlCore.cpp#L2782
    g_inInjectWindhawkTAP = true;

    HRESULT hr;
    for (int i = 0; i < 10000; i++)
    {
        WCHAR connectionName[256];
        wsprintf(connectionName, L"VisualDiagConnection%d", i + 1);

        hr = ixde(connectionName, GetCurrentProcessId(), L"", location, CLSID_WindhawkTAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND))
        {
            break;
        }
    }

    g_inInjectWindhawkTAP = false;

    return hr;
}

#pragma endregion  // api_cpp

// clang-format on
////////////////////////////////////////////////////////////////////////////////

#include <windhawk_utils.h>

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <filesystem>
#include <limits>
#include <list>
#include <memory>
#include <mutex>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

using namespace std::string_view_literals;

#include <initguid.h>

#include <commctrl.h>
#include <d2d1_1.h>
#include <roapi.h>
#include <shlwapi.h>
#include <windows.graphics.effects.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <winstring.h>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.Power.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>

#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>

// --- Liquid Glass additions ---
#include <array>
#include <functional>
#include <span>
#include <d3d11.h>
#include <d3d11_1.h>
#include <dxgi1_2.h>
#include <dxgi1_6.h>
#include <wincodec.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
// --- End Liquid Glass additions ---

using namespace winrt::Windows::UI::Xaml;

namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
namespace wge = winrt::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace wuxh = wux::Hosting;
namespace awge = ABI::Windows::Graphics::Effects;

////////////////////////////////////////////////////////////////////////////////
// Liquid Glass Optical Shader Engine (extracted & adapted from MacOS Style Dock)
// Pipeline: DXGI Desktop Duplication (HDR->SDR aware) -> Direct2D1 Effects
//   (Crop -> Border -> DisplacementMap [32bpc float] -> GaussianBlur ->
//    ColorMatrix brightness cap) -> Tint & RimGlow -> CompositionDrawingSurface
////////////////////////////////////////////////////////////////////////////////
// COM Interop interfaces matching macos-style-dock.wh.cpp (must be at global scope for __CRT_UUID_DECL)
MIDL_INTERFACE("25297D5C-3AD4-4C9C-B5CF-E36A38512330")
ILGCompositorInterop : public IUnknown {
public:
    virtual HRESULT STDMETHODCALLTYPE CreateCompositionSurfaceForHandle(
        HANDLE swapChain, void** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateCompositionSurfaceForSwapChain(
        IUnknown* swapChain, void** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateGraphicsDevice(
        IUnknown* renderingDevice, void** result) = 0;
};
__CRT_UUID_DECL(ILGCompositorInterop, 0x25297d5c, 0x3ad4, 0x4c9c, 0xb5, 0xcf,
                0xe3, 0x6a, 0x38, 0x51, 0x23, 0x30)

MIDL_INTERFACE("FD04E6E3-FE0C-4C3C-AB19-A07601A576EE")
ILGDrawingSurfaceInterop : public IUnknown {
public:
    virtual HRESULT STDMETHODCALLTYPE BeginDraw(
        const RECT* updateRect, REFIID iid, void** updateObject,
        POINT* updateOffset) = 0;
    virtual HRESULT STDMETHODCALLTYPE EndDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE Resize(SIZE sizePixels) = 0;
    virtual HRESULT STDMETHODCALLTYPE Scroll(
        const RECT* scrollRect, const RECT* clipRect, int offsetX, int offsetY) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResumeDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE SuspendDraw() = 0;
};
__CRT_UUID_DECL(ILGDrawingSurfaceInterop, 0xfd04e6e3, 0xfe0c, 0x4c3c, 0xab, 0x19,
                0xa0, 0x76, 0x01, 0xa5, 0x76, 0xee)

MIDL_INTERFACE("45D64A29-A63E-4CB6-B498-5781D298CB4F")
ILGCoreWindowInterop : public IUnknown {
public:
    virtual HRESULT STDMETHODCALLTYPE get_WindowHandle(HWND* hwnd) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_MessageHandled(boolean value) = 0;
};
__CRT_UUID_DECL(ILGCoreWindowInterop, 0x45d64a29, 0xa63e, 0x4cb6, 0xb4, 0x98,
                0x57, 0x81, 0xd2, 0x98, 0xcb, 0x4f)

namespace lg {

constexpr bool kOnDemandCapture = false;
constexpr bool kIsTaskbarMod = true;

using ICompositorInterop = ::ILGCompositorInterop;
using IDrawingSurfaceInterop = ::ILGDrawingSurfaceInterop;
using ICoreWindowInterop = ::ILGCoreWindowInterop;

// Direct2D effect CLSIDs (verified against macos-style-dock.wh.cpp)
constexpr GUID kGaussianBlurId = {
    0x1feb6d69, 0x2fe6, 0x4ac9, {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};
constexpr GUID kColorMatrixId = {
    0x921f03d6, 0x641c, 0x47df, {0x85, 0x2d, 0xb4, 0xbb, 0x61, 0x53, 0xae, 0x11}};
constexpr GUID kDisplacementMapId = {
    0xedc48364, 0x0417, 0x4111, {0x94, 0x50, 0x43, 0x84, 0x5f, 0xa9, 0xf8, 0x90}};
constexpr GUID kCropId = {
    0xe23f7110, 0x0e9a, 0x4324, {0xaf, 0x47, 0x6a, 0x2c, 0x0c, 0x46, 0xf3, 0x5b}};
constexpr GUID kBorderId = {
    0x2a2d49c0, 0x4acf, 0x43c7, {0x8c, 0x6a, 0x7c, 0x4a, 0x27, 0x87, 0x4d, 0x27}};
constexpr GUID kGammaTransferId = {
    0x409444c4, 0xc419, 0x41a0, {0xb0, 0xc1, 0x8c, 0xd0, 0xc0, 0xa1, 0x8e, 0x42}};
constexpr GUID kSaturationId = {
    0x5cb2d9cf, 0x327d, 0x459f, {0xa0, 0xce, 0x40, 0xc0, 0xb2, 0x08, 0x6b, 0xf7}};

constexpr UINT32 kEffectPrecision = 0x80000007;  // D2D1_PROPERTY_PRECISION
constexpr UINT32 k32BitFloat = 5;                // D2D1_BUFFER_PRECISION_32BPC_FLOAT
constexpr DWORD kExcludeFromCapture = 0x11;      // WDA_EXCLUDEFROMCAPTURE
constexpr float kMaxBlur = 60.0f;                // Match macos-style-dock scale
constexpr float kDefaultEdgeDepth = 17.0f;
constexpr float kLensStretch = 0.6f;
constexpr float kLensFold = 1.0f / 4.8f;

constexpr UINT kGlassTickFastMs = 50;
constexpr UINT kGlassTickWatchMs = 500;
constexpr UINT kGlassTickIdleMs = 1000;
constexpr DWORD kCaptureWaitMs = 500;
constexpr DWORD kMutexWaitMs = 100;
constexpr ULONGLONG kCaptureSettleMs = 80;
constexpr ULONGLONG kCaptureRetryBaseMs = 250;
constexpr ULONGLONG kCaptureRetryMaxMs = 2000;
constexpr int kGlassMaxFailures = 5;
constexpr UINT_PTR kGlassTimerId = 0x4C470001;
constexpr UINT kMsgFrameReady = WM_APP + 0x210;
constexpr UINT kMsgWakeTick = WM_APP + 0x211;
constexpr UINT kMsgStopNow = WM_APP + 0x212;
constexpr UINT kMsgToggleFreeze = WM_APP + 0x213;
constexpr WPARAM kCmdEmergencyStop = 1;
constexpr WPARAM kCmdToggleFreeze = 2;
constexpr int kStopHotkeyId = 0x4C47;
constexpr int kFreezeHotkeyId = 0x4C48;
constexpr WCHAR kControlMsgName[] = L"WindhawkLiquidGlassControl_v1";
constexpr WCHAR kMsgWndClass[] = L"WH_LG_MsgWnd_" WH_MOD_ID;

enum class EdgeStyle {
    Lens,
    Refract,
    Frosted,
};

enum class BorderStyle {
    Mac,
    Frosty,
    Standard,
    Custom,
    None,
};

struct RgbColor {
    uint8_t r = 255;
    uint8_t g = 255;
    uint8_t b = 255;
};

struct Settings {
    std::atomic<bool> enabled{true};
    std::atomic<int> edgeStyle{static_cast<int>(EdgeStyle::Lens)};
    std::atomic<int> refractionStrength{120};  // 0..150
    std::atomic<int> blurAmount{8};            // 0..100
    std::atomic<int> tintOpacity{15};          // 0..100
    std::atomic<int> rimGlow{30};              // 0..100
    std::atomic<int> edgeSaturation{35};       // 0..200 (% extra saturation on rim)
    std::atomic<int> edgeBrightness{18};       // 0..100 (% extra brightness on rim)
    std::atomic<int> brightnessLimit{80};      // 0..100
    std::atomic<bool> fpsLimitEnabled{false};
    std::atomic<int> fpsLimit{30};             // 10..240
    std::atomic<bool> disableOnBattery{true};
    std::atomic<bool> disableInFullscreen{true};
    // Extended appearance settings
    std::atomic<int> frostyFallbackOpacity{15};  // 0..100
    std::atomic<int> frostyFallbackBlur{20};     // 0..100
    std::atomic<int> cornerRadius{10};           // 0..50
    std::atomic<int> borderStyle{static_cast<int>(BorderStyle::Mac)};
    std::atomic<int> borderWidth{1};             // 0..8
    std::atomic<int> borderOpacity{100};         // 0..100
    std::atomic<int> macTopGlowOpacity{12};      // 0..100
    std::atomic<int> macBottomGlowOpacity{10};   // 0..100
    std::atomic<int> macSideGlowOpacity{4};      // 0..100
    std::atomic<int> macGlowSize{14};            // 0..50 (% of height, cap 28 DIP)
    // Taskbar Alt+Tab spawn animation settings
    std::atomic<bool> altTabSpawnAnimation{true};
    std::atomic<int> altTabSpawnScale{82};       // 50..98
    std::atomic<int> altTabSpawnDurationMs{240}; // 50..600
    std::mutex colorLock;
    std::optional<RgbColor> frostyTintColor;
    RgbColor borderColor{255, 255, 255};
    std::optional<RgbColor> macGlowColor;
};

struct ElementOverrides {
    bool liquidGlass = false;
    std::optional<EdgeStyle> edgeStyle;
    std::optional<float> edgeDepth;
    std::optional<float> refractionStrength;  // 0..1.5
    std::optional<float> rimGlow;             // 0..1.0
    std::optional<int> brightnessLimit;       // 0..100
};

struct BrushConfig {
    bool active = false;
    EdgeStyle edgeStyle = EdgeStyle::Lens;
    float edgeDepth = kDefaultEdgeDepth;
    float refractionStrength = 1.2f;
    float blurDip = 4.8f;
    float tintOpacity = 0.15f;
    float rimGlow = 0.30f;
    float edgeSaturation = 0.35f;
    float edgeBrightness = 0.18f;
    int brightnessLimit = 80;
    winrt::Windows::UI::Color tintColor{255, 20, 20, 20};
    BorderStyle borderStyle = BorderStyle::Mac;
    float borderOpacity = 1.0f;
    float macTopGlowOpacity = 0.12f;
    float macBottomGlowOpacity = 0.10f;
    float macSideGlowOpacity = 0.04f;
    float macGlowSize = 0.14f;
    std::optional<RgbColor> macGlowColor;
};

inline bool ParseHexColor(PCWSTR text, RgbColor& out) {
    if (!text) return false;
    std::wstring_view s(text);
    while (!s.empty() && (s.front() == L' ' || s.front() == L'\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == L' ' || s.back() == L'\t')) s.remove_suffix(1);
    if (s.empty()) return false;
    if (s.front() == L'#') s.remove_prefix(1);
    if (s.size() == 8) s.remove_prefix(2);  // ignore alpha prefix if supplied
    if (s.size() != 6) return false;
    unsigned int val = 0;
    for (wchar_t ch : s) {
        val <<= 4;
        if (ch >= L'0' && ch <= L'9') val |= static_cast<unsigned int>(ch - L'0');
        else if (ch >= L'a' && ch <= L'f') val |= static_cast<unsigned int>(ch - L'a' + 10);
        else if (ch >= L'A' && ch <= L'F') val |= static_cast<unsigned int>(ch - L'A' + 10);
        else return false;
    }
    out = {static_cast<uint8_t>((val >> 16) & 0xFF),
           static_cast<uint8_t>((val >> 8) & 0xFF),
           static_cast<uint8_t>(val & 0xFF)};
    return true;
}

inline std::wstring FormatArgbHex(uint8_t a, RgbColor c) {
    wchar_t buf[16]{};
    swprintf_s(buf, L"#%02X%02X%02X%02X", a, c.r, c.g, c.b);
    return buf;
}

inline std::wstring FormatRgbHex(RgbColor c) {
    wchar_t buf[16]{};
    swprintf_s(buf, L"#%02X%02X%02X", c.r, c.g, c.b);
    return buf;
}

inline float ColorLightness(RgbColor c) {
    float r = c.r / 255.0f, g = c.g / 255.0f, b = c.b / 255.0f;
    return (std::max({r, g, b}) + std::min({r, g, b})) * 0.5f;
}

inline RgbColor ShiftColorLightness(RgbColor c, float delta) {
    auto shift = [delta](uint8_t ch) -> uint8_t {
        float v = ch / 255.0f;
        float nv = delta >= 0.0f ? v + (1.0f - v) * delta : v * (1.0f + delta);
        return static_cast<uint8_t>(std::lround(std::clamp(nv, 0.0f, 1.0f) * 255.0f));
    };
    return {shift(c.r), shift(c.g), shift(c.b)};
}

[[clang::no_destroy]] Settings g_settings;
std::atomic<bool> g_stopped{false};
std::atomic<bool> g_frozen{false};
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_powerOrFullscreenBlocked{false};
std::atomic<ULONGLONG> g_envCheckedAt{0};
UINT g_controlMsg = 0;

std::atomic<HANDLE> g_hotkeyThread{nullptr};
std::atomic<DWORD> g_hotkeyThreadId{0};
std::atomic<bool> g_hotkeyFallbackOwnedStop{false};
std::atomic<bool> g_hotkeyFallbackOwnedFreeze{false};

// Broadcast targets: every active UI thread's hidden message window.
std::mutex g_msgWindowsLock;
[[clang::no_destroy]] std::vector<HWND> g_msgWindows;

// D2D1 / D3D11 helpers
template <typename T>
void SetEffectValue(ID2D1Effect* effect, UINT32 index, T const& value) {
    winrt::check_hresult(effect->SetValue(
        index, D2D1_PROPERTY_TYPE_UNKNOWN,
        reinterpret_cast<const BYTE*>(&value), sizeof(value)));
}

inline D2D1_MATRIX_3X2_F D2DTranslation(float x, float y) {
    return D2D1_MATRIX_3X2_F{1.0f, 0.0f, 0.0f, 1.0f, x, y};
}

inline winrt::com_ptr<ID2D1Effect> CreateGlassEffect(ID2D1DeviceContext* ctx,
                                                     GUID const& id,
                                                     ID2D1Image* input) {
    winrt::com_ptr<ID2D1Effect> effect;
    winrt::check_hresult(ctx->CreateEffect(id, effect.put()));
    effect->SetInput(0, input, TRUE);
    return effect;
}

inline winrt::com_ptr<ID2D1Image> EffectOutput(ID2D1Effect* effect) {
    winrt::com_ptr<ID2D1Image> image;
    effect->GetOutput(image.put());
    return image;
}

inline winrt::com_ptr<ID2D1Image> ColorScale(
    ID2D1DeviceContext* ctx,
    ID2D1Image* input,
    float scale,
    float offset,
    bool clamp,
    std::vector<winrt::com_ptr<ID2D1Effect>>& keep) {
    auto& effect = keep.emplace_back(CreateGlassEffect(ctx, kColorMatrixId, input));
    D2D1_MATRIX_5X4_F matrix{};
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    matrix.m[3][3] = 1.0f;
    matrix.m[4][0] = matrix.m[4][1] = matrix.m[4][2] = offset;
    SetEffectValue(effect.get(), 0, matrix);
    SetEffectValue(effect.get(), 2, static_cast<BOOL>(clamp));
    return EffectOutput(effect.get());
}

inline winrt::com_ptr<ID2D1Image> FromScRgb(
    ID2D1DeviceContext* ctx,
    ID2D1Image* input,
    float white,
    std::vector<winrt::com_ptr<ID2D1Effect>>& keep) {
    auto linear = ColorScale(ctx, input, 1.0f / std::max(white, 0.1f), 0.0f, true, keep);
    SetEffectValue(keep.back().get(), kEffectPrecision, k32BitFloat);
    auto& curve = keep.emplace_back(CreateGlassEffect(ctx, kGammaTransferId, linear.get()));
    for (UINT32 channel = 0; channel < 3; channel++) {
        SetEffectValue(curve.get(), channel * 4 + 0, 1.055f);
        SetEffectValue(curve.get(), channel * 4 + 1, 1.0f / 2.4f);
        SetEffectValue(curve.get(), channel * 4 + 2, -0.055f);
    }
    SetEffectValue(curve.get(), 15, static_cast<BOOL>(TRUE));
    SetEffectValue(curve.get(), 16, static_cast<BOOL>(TRUE));
    return EffectOutput(curve.get());
}

template <typename F>
F LoadSystemFunction(PCWSTR dll, PCSTR name) {
    HMODULE module = GetModuleHandleW(dll);
    if (!module) {
        module = LoadLibraryExW(dll, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    auto fn = module ? reinterpret_cast<F>(GetProcAddress(module, name)) : nullptr;
    if (!fn) {
        winrt::throw_hresult(E_NOINTERFACE);
    }
    return fn;
}

inline bool GlassDeviceLost(HRESULT hr) {
    return hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET ||
           hr == DXGI_ERROR_DEVICE_HUNG ||
           hr == DXGI_ERROR_DRIVER_INTERNAL_ERROR ||
           hr == static_cast<HRESULT>(0x8899000C);  // D2DERR_RECREATE_TARGET
}

inline bool IsContentionError(HRESULT hr) {
    return hr == DXGI_ERROR_NOT_CURRENTLY_AVAILABLE || hr == E_ACCESSDENIED;
}

inline LONG RoundUp(LONG value, LONG step) {
    return (value + step - 1) / step * step;
}

struct GlassLock {
    ID2D1Multithread* lock;
    explicit GlassLock(ID2D1Multithread* l) : lock(l) {
        if (lock) lock->Enter();
    }
    ~GlassLock() {
        if (lock) lock->Leave();
    }
};

struct DpiScope {
    DPI_AWARENESS_CONTEXT before = nullptr;
    DpiScope() {
        before = SetThreadDpiAwarenessContext(
            DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    }
    ~DpiScope() {
        if (before) SetThreadDpiAwarenessContext(before);
    }
};

// Window & environment checks
inline bool IsWindowCloaked(HWND hwnd) {
    BOOL cloaked = FALSE;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked;
}

inline bool IsHostWindowVisible(HWND hwnd) {
    return hwnd && IsWindow(hwnd) && IsWindowVisible(hwnd) &&
           !IsIconic(hwnd) && !IsWindowCloaked(hwnd);
}

inline bool IsExcludableWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(hwnd, &pid) || pid != GetCurrentProcessId()) {
        return false;
    }
    WCHAR cls[64]{};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return false;
    if (!_wcsicmp(cls, L"Progman") || !_wcsicmp(cls, L"WorkerW") ||
        !_wcsicmp(cls, L"Shell_Desktop")) {
        return false;
    }
    return true;
}

inline bool IsOnBatteryOrEnergySaver() {
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SYSTEM\\CurrentControlSet\\Control\\Power", 0,
                      KEY_QUERY_VALUE, &key) == ERROR_SUCCESS) {
        DWORD value = 0, type = 0, size = sizeof(value);
        bool saver = RegQueryValueExW(key, L"EnergySaverState", nullptr, &type,
                                      reinterpret_cast<LPBYTE>(&value),
                                      &size) == ERROR_SUCCESS &&
                     type == REG_DWORD && value == 1;
        RegCloseKey(key);
        if (saver) return true;
    }
    SYSTEM_POWER_STATUS sps{};
    if (GetSystemPowerStatus(&sps)) {
        if (sps.ACLineStatus == 0 || sps.SystemStatusFlag != 0) {
            return true;
        }
    }
    return false;
}

inline bool IsFullscreenAppActive() {
    // Only trust SHQueryUserNotificationState for presentation mode:
    // QUNS_BUSY / QUNS_RUNNING_D3D_FULL_SCREEN can trigger falsely on
    // maximized desktop windows or stay stuck after minimizing a game
    // (same safeguard as macos-style-dock.wh.cpp).
    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
        state == QUNS_PRESENTATION_MODE) {
        return true;
    }
    HWND fg = GetForegroundWindow();
    if (!fg || !IsWindow(fg) || IsIconic(fg) || !IsWindowVisible(fg) ||
        IsWindowCloaked(fg)) {
        return false;
    }
    if (fg == GetShellWindow() || fg == GetDesktopWindow()) {
        return false;
    }
    DWORD fgPid = 0;
    GetWindowThreadProcessId(fg, &fgPid);
    if (fgPid == GetCurrentProcessId()) return false;
    WCHAR cls[64]{};
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) &&
        (!_wcsicmp(cls, L"Progman") || !_wcsicmp(cls, L"WorkerW") ||
         !_wcsicmp(cls, L"Shell_TrayWnd") ||
         !_wcsicmp(cls, L"Shell_SecondaryTrayWnd") ||
         !_wcsicmp(cls, L"Windows.UI.Core.CoreWindow") ||
         !_wcsicmp(cls, L"ControlCenterWindow") ||
         !_wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") ||
         !_wcsicmp(cls, L"XamlExplorerHostIslandWindow") ||
         !_wcsicmp(cls, L"Xaml_WindowedPopupClass") ||
         !_wcsicmp(cls, L"Shell_InputSwitchTopLevelWindow") ||
         !_wcsicmp(cls, L"MultitaskingViewFrame") ||
         !_wcsicmp(cls, L"NativeHWNDHost"))) {
        return false;
    }
    // Normal maximized windows with a title bar (WS_CAPTION) are NOT
    // fullscreen games/videos, even when WorkingArea == rcMonitor (floating
    // or auto-hide taskbar).
    LONG_PTR style = GetWindowLongPtrW(fg, GWL_STYLE);
    if ((style & WS_CAPTION) == WS_CAPTION) return false;

    DpiScope dpi;
    RECT winRect{};
    if (FAILED(DwmGetWindowAttribute(fg, DWMWA_EXTENDED_FRAME_BOUNDS, &winRect,
                                     sizeof(winRect)))) {
        if (!GetWindowRect(fg, &winRect)) return false;
    }
    HMONITOR mon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{.cbSize = sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) return false;
    return winRect.left <= mi.rcMonitor.left &&
           winRect.top <= mi.rcMonitor.top &&
           winRect.right >= mi.rcMonitor.right &&
           winRect.bottom >= mi.rcMonitor.bottom;
}

inline bool IsEnvironmentBlocked() {
    bool checkBat = g_settings.disableOnBattery.load();
    bool checkFs = g_settings.disableInFullscreen.load();
    if (!checkBat && !checkFs) {
        g_powerOrFullscreenBlocked = false;
        return false;
    }
    ULONGLONG now = GetTickCount64();
    ULONGLONG prev = g_envCheckedAt.load();
    if (prev != 0 && now - prev < 500) {
        return g_powerOrFullscreenBlocked.load();
    }
    g_envCheckedAt = now;
    bool batBlocked = checkBat && IsOnBatteryOrEnergySaver();
    bool fsBlocked = checkFs && IsFullscreenAppActive();
    bool blocked = batBlocked || fsBlocked;
    bool wasBlocked = g_powerOrFullscreenBlocked.exchange(blocked);
    if (blocked != wasBlocked) {
        Wh_Log(L"Liquid Glass: environment pause=%d (battery=%d, fullscreen=%d)",
               blocked ? 1 : 0, batBlocked ? 1 : 0, fsBlocked ? 1 : 0);
    }
    return blocked;
}

inline bool GloballyEnabled() {
    if (g_unloading.load() || g_stopped.load() || !g_settings.enabled.load()) {
        return false;
    }
    if (static_cast<EdgeStyle>(g_settings.edgeStyle.load()) ==
        EdgeStyle::Frosted) {
        return false;
    }
    return true;
}

inline void EnsureControlMessage() {
    if (!g_controlMsg) {
        g_controlMsg = RegisterWindowMessageW(kControlMsgName);
    }
}

inline void RegisterMsgWindow(HWND hwnd) {
    std::lock_guard lock(g_msgWindowsLock);
    if (std::find(g_msgWindows.begin(), g_msgWindows.end(), hwnd) ==
        g_msgWindows.end()) {
        g_msgWindows.push_back(hwnd);
    }
}

inline void UnregisterMsgWindow(HWND hwnd) {
    std::lock_guard lock(g_msgWindowsLock);
    g_msgWindows.erase(
        std::remove(g_msgWindows.begin(), g_msgWindows.end(), hwnd),
        g_msgWindows.end());
}

inline void PostToAllMsgWindows(UINT msg, WPARAM wp = 0, LPARAM lp = 0) {
    std::vector<HWND> snapshot;
    {
        std::lock_guard lock(g_msgWindowsLock);
        snapshot = g_msgWindows;
    }
    for (HWND hwnd : snapshot) {
        if (IsWindow(hwnd)) {
            PostMessageW(hwnd, msg, wp, lp);
        }
    }
}

// Per-thread excluded window ownership across this process (prevents an idle
// secondary UI thread in explorer.exe / ShellHost.exe / ShellExperienceHost.exe
// from stripping WDA_EXCLUDEFROMCAPTURE off another thread's active window).
std::mutex g_excludedLock;
[[clang::no_destroy]] std::unordered_map<HWND, ULONGLONG> g_excludedWindows;
[[clang::no_destroy]] std::unordered_map<DWORD, std::vector<HWND>>
    g_excludedByThread;

inline void RestoreAllExcludedWindows() {
    std::vector<HWND> toRestore;
    {
        std::lock_guard lock(g_excludedLock);
        for (auto& [hwnd, _] : g_excludedWindows) {
            toRestore.push_back(hwnd);
        }
        g_excludedWindows.clear();
        g_excludedByThread.clear();
    }
    for (HWND hwnd : toRestore) {
        if (IsWindow(hwnd)) {
            SetWindowDisplayAffinity(hwnd, WDA_NONE);
        }
    }
}

inline void SyncExcludedWindows(std::vector<HWND> const& wantList,
                                bool frozen) {
    if (frozen) {
        RestoreAllExcludedWindows();
        return;
    }
    DWORD tid = GetCurrentThreadId();
    ULONGLONG now = GetTickCount64();
    std::vector<HWND> toAdd;
    std::vector<HWND> toRemove;
    {
        std::lock_guard lock(g_excludedLock);
        if (wantList.empty()) {
            g_excludedByThread.erase(tid);
        } else {
            auto& mine = g_excludedByThread[tid];
            mine.clear();
            for (HWND hwnd : wantList) {
                if (IsExcludableWindow(hwnd)) {
                    mine.push_back(hwnd);
                }
            }
            if (mine.empty()) {
                g_excludedByThread.erase(tid);
            }
        }

        // Build union across all live threads in this process
        std::vector<HWND> unionWanted;
        for (auto itT = g_excludedByThread.begin();
             itT != g_excludedByThread.end();) {
            auto& list = itT->second;
            list.erase(std::remove_if(list.begin(), list.end(),
                                      [](HWND h) { return !IsWindow(h); }),
                       list.end());
            if (list.empty()) {
                itT = g_excludedByThread.erase(itT);
                continue;
            }
            for (HWND h : list) {
                if (std::find(unionWanted.begin(), unionWanted.end(), h) ==
                    unionWanted.end()) {
                    unionWanted.push_back(h);
                }
            }
            ++itT;
        }

        for (HWND hwnd : unionWanted) {
            if (g_excludedWindows.find(hwnd) == g_excludedWindows.end()) {
                g_excludedWindows.emplace(hwnd, now);
                toAdd.push_back(hwnd);
            }
        }
        for (auto it = g_excludedWindows.begin();
             it != g_excludedWindows.end();) {
            bool keep = IsWindow(it->first) &&
                        std::find(unionWanted.begin(), unionWanted.end(),
                                  it->first) != unionWanted.end();
            if (!keep) {
                toRemove.push_back(it->first);
                it = g_excludedWindows.erase(it);
            } else {
                ++it;
            }
        }
    }
    for (HWND hwnd : toAdd) {
        if (!SetWindowDisplayAffinity(hwnd, kExcludeFromCapture)) {
            Wh_Log(L"Liquid Glass: SetWindowDisplayAffinity failed (%u)",
                   GetLastError());
        }
    }
    for (HWND hwnd : toRemove) {
        if (IsWindow(hwnd)) {
            SetWindowDisplayAffinity(hwnd, WDA_NONE);
        }
    }
}

inline int GetMonitorRefreshHz(HMONITOR monitor) {
    if (!monitor) return 60;
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(monitor, reinterpret_cast<MONITORINFO*>(&mi))) {
        return 60;
    }
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    if (!EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)) {
        return 60;
    }
    if (dm.dmDisplayFrequency <= 1) return 60;
    return std::clamp(static_cast<int>(dm.dmDisplayFrequency), 24, 480);
}

inline bool IsWindowExclusionSettled(HWND hwnd, ULONGLONG now) {
    std::lock_guard lock(g_excludedLock);
    auto it = g_excludedWindows.find(hwnd);
    if (it == g_excludedWindows.end()) return false;
    return now >= it->second + kCaptureSettleMs;
}

// Adapter / HDR helpers
inline winrt::com_ptr<IDXGIAdapter1> AdapterFor(HMONITOR monitor) {
    winrt::com_ptr<IDXGIFactory1> factory;
    if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), factory.put_void()))) {
        return nullptr;
    }
    winrt::com_ptr<IDXGIAdapter1> adapter;
    for (UINT i = 0; SUCCEEDED(factory->EnumAdapters1(i, adapter.put()));
         i++, adapter = nullptr) {
        winrt::com_ptr<IDXGIOutput> output;
        for (UINT j = 0; SUCCEEDED(adapter->EnumOutputs(j, output.put()));
             j++, output = nullptr) {
            DXGI_OUTPUT_DESC desc{};
            if (SUCCEEDED(output->GetDesc(&desc)) && desc.Monitor == monitor) {
                return adapter;
            }
        }
    }
    return nullptr;
}

inline float SdrWhite(HMONITOR monitor) {
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) return 1.0f;
    std::vector<DISPLAYCONFIG_PATH_INFO> paths;
    std::vector<DISPLAYCONFIG_MODE_INFO> modes;
    LONG result = ERROR_INSUFFICIENT_BUFFER;
    for (int tries = 0; result == ERROR_INSUFFICIENT_BUFFER && tries < 3; tries++) {
        UINT32 pathCount = 0, modeCount = 0;
        if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount,
                                        &modeCount) != ERROR_SUCCESS) {
            return 1.0f;
        }
        paths.resize(pathCount);
        modes.resize(modeCount);
        result = QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount,
                                    paths.data(), &modeCount, modes.data(),
                                    nullptr);
        paths.resize(pathCount);
    }
    if (result != ERROR_SUCCESS) return 1.0f;
    for (auto const& path : paths) {
        DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
        source.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
        source.header.size = sizeof(source);
        source.header.adapterId = path.sourceInfo.adapterId;
        source.header.id = path.sourceInfo.id;
        if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS ||
            _wcsicmp(source.viewGdiDeviceName, info.szDevice)) {
            continue;
        }
        struct {
            DISPLAYCONFIG_DEVICE_INFO_HEADER header;
            ULONG level;
        } white{};
        white.header.type = static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(11);
        white.header.size = sizeof(white);
        white.header.adapterId = path.targetInfo.adapterId;
        white.header.id = path.targetInfo.id;
        if (DisplayConfigGetDeviceInfo(&white.header) == ERROR_SUCCESS &&
            white.level > 0) {
            return white.level / 1000.0f;
        }
        return 1.0f;
    }
    return 1.0f;
}

inline bool IsHdrOutput(winrt::com_ptr<IDXGIOutput> const& output) {
    auto output6 = output.try_as<IDXGIOutput6>();
    DXGI_OUTPUT_DESC1 desc{};
    return output6 && SUCCEEDED(output6->GetDesc1(&desc)) &&
           desc.ColorSpace == DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020;
}

inline HRESULT DuplicateOutputIn(
    winrt::com_ptr<IDXGIOutput> const& output,
    ID3D11Device* device,
    std::span<DXGI_FORMAT const> formats,
    winrt::com_ptr<IDXGIOutputDuplication>& duplication) {
    auto output5 = output.try_as<IDXGIOutput5>();
    if (!output5) return E_NOINTERFACE;
    DpiScope dpi;
    duplication = nullptr;
    return output5->DuplicateOutput1(device, 0,
                                     static_cast<UINT>(formats.size()),
                                     formats.data(), duplication.put());
}

inline bool ChangedNear(IDXGIOutputDuplication* duplication,
                        RECT const& screen,
                        DXGI_OUTDUPL_FRAME_INFO const& info,
                        RECT area,
                        std::vector<BYTE>& buffer) {
    if (!info.TotalMetadataBufferSize) return true;
    OffsetRect(&area, -screen.left, -screen.top);
    buffer.resize(info.TotalMetadataBufferSize);
    UINT size = 0;
    RECT hit{};
    auto* moves = reinterpret_cast<DXGI_OUTDUPL_MOVE_RECT*>(buffer.data());
    if (FAILED(duplication->GetFrameMoveRects(
            static_cast<UINT>(buffer.size()), moves, &size))) {
        return true;
    }
    for (UINT i = 0; i < size / sizeof(*moves); i++) {
        if (IntersectRect(&hit, &moves[i].DestinationRect, &area)) return true;
    }
    auto* dirty = reinterpret_cast<RECT*>(buffer.data());
    if (FAILED(duplication->GetFrameDirtyRects(
            static_cast<UINT>(buffer.size()), dirty, &size))) {
        return true;
    }
    for (UINT i = 0; i < size / sizeof(*dirty); i++) {
        if (IntersectRect(&hit, &dirty[i], &area)) return true;
    }
    return false;
}

inline RECT PointerRect() {
    CURSORINFO info{.cbSize = sizeof(info)};
    if (!GetCursorInfo(&info) || !(info.flags & CURSOR_SHOWING) ||
        !info.hCursor) {
        return {};
    }
    thread_local HCURSOR known = nullptr;
    thread_local POINT hotspot{}, size{};
    if (info.hCursor != known) {
        ICONINFO icon{};
        if (!GetIconInfo(info.hCursor, &icon)) return {};
        BITMAP bitmap{};
        bool color = icon.hbmColor &&
                     GetObjectW(icon.hbmColor, sizeof(bitmap), &bitmap);
        if (!color && icon.hbmMask &&
            GetObjectW(icon.hbmMask, sizeof(bitmap), &bitmap)) {
            bitmap.bmHeight /= 2;
        }
        if (icon.hbmColor) DeleteObject(icon.hbmColor);
        if (icon.hbmMask) DeleteObject(icon.hbmMask);
        known = info.hCursor;
        hotspot = {static_cast<LONG>(icon.xHotspot),
                   static_cast<LONG>(icon.yHotspot)};
        size = {std::max(bitmap.bmWidth, 32L), std::max(bitmap.bmHeight, 32L)};
    }
    constexpr LONG kPad = 8;
    POINT p = info.ptScreenPos;
    return {p.x - 2 * hotspot.x - kPad, p.y - 2 * hotspot.y - kPad,
            p.x + 2 * (size.x - hotspot.x) + kPad,
            p.y + 2 * (size.y - hotspot.y) + kPad};
}

// Per-monitor capture worker (full monitor shared texture + multi-thread
// subscriber sharing so secondary UI threads in explorer.exe — Alt+Tab,
// Task View, Volume/Brightness Confirmator, Overflow, Flyouts, InputSwitcher,
// Popups — share the single DXGI session with zero E_INVALIDARG conflict).
struct CaptureWorker {
    struct Subscriber {
        HWND notifyHwnd = nullptr;
        RECT watchRect{};
        std::atomic<bool> framePosted{false};
        Subscriber() = default;
        Subscriber(Subscriber const&) = delete;
    };

    winrt::com_ptr<ID3D11Device> device;
    winrt::com_ptr<ID3D11DeviceContext> context;
    winrt::com_ptr<IDXGIOutputDuplication> duplication;
    winrt::com_ptr<ID3D11Texture2D> sharedTex;
    winrt::com_ptr<IDXGIKeyedMutex> sharedLock;
    HANDLE sharedHandle = nullptr;
    HMONITOR monitor = nullptr;
    RECT screen{};
    int refreshHz = 60;
    std::mutex watchMutex;
    std::unordered_map<DWORD, std::shared_ptr<Subscriber>> subs;
    enum State { Running, Lost, Contended, Failed };
    std::atomic<State> state{Running};
    std::atomic<HRESULT> error{S_OK};
    std::atomic<bool> stop{false};
    std::atomic<bool> watching{true};
    std::atomic<bool> forceFullNext{false};
    std::atomic<ULONGLONG> forceFullUntilMs{0};
    std::atomic<uint64_t> copied{0};
};

struct HdrToTarget {
    winrt::com_ptr<ID2D1DeviceContext> ctx;
    winrt::com_ptr<ID3D11Texture2D> scratch;
    winrt::com_ptr<ID2D1Bitmap1> scratchBitmap;
    std::vector<winrt::com_ptr<ID2D1Effect>> effects;
    winrt::com_ptr<ID2D1Image> converted;
    float convertedWhite = 0.0f;
    float white = 0.0f;
    ULONGLONG whiteAt = 0;
};

inline bool UpdateSdrWhite(CaptureWorker& w, HdrToTarget& h) {
    ULONGLONG now = GetTickCount64();
    if (h.white > 0.0f && now - h.whiteAt < 2000) return false;
    h.whiteAt = now;
    float white = SdrWhite(w.monitor);
    if (white == h.white) return false;
    h.white = white;
    return true;
}

inline void DrawHdrPieces(CaptureWorker& w,
                          HdrToTarget& h,
                          ID3D11Texture2D* frame,
                          std::span<RECT const> pieces) {
    RECT const& s = w.screen;
    UINT sw = static_cast<UINT>(s.right - s.left);
    UINT sh = static_cast<UINT>(s.bottom - s.top);
    if (!h.ctx) {
        using CreateD2D_t = HRESULT(WINAPI*)(
            IDXGIDevice*, const D2D1_CREATION_PROPERTIES*, ID2D1Device**);
        D2D1_CREATION_PROPERTIES creation{D2D1_THREADING_MODE_SINGLE_THREADED,
                                          D2D1_DEBUG_LEVEL_NONE,
                                          D2D1_DEVICE_CONTEXT_OPTIONS_NONE};
        winrt::com_ptr<ID2D1Device> d2dDev;
        winrt::check_hresult(
            LoadSystemFunction<CreateD2D_t>(L"d2d1.dll", "D2D1CreateDevice")(
                w.device.as<IDXGIDevice>().get(), &creation, d2dDev.put()));
        winrt::com_ptr<ID2D1DeviceContext> ctx;
        winrt::check_hresult(d2dDev->CreateDeviceContext(
            D2D1_DEVICE_CONTEXT_OPTIONS_NONE, ctx.put()));
        D2D1_BITMAP_PROPERTIES1 targetProps{
            {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED},
            96.0f,
            96.0f,
            static_cast<D2D1_BITMAP_OPTIONS>(D2D1_BITMAP_OPTIONS_TARGET |
                                             D2D1_BITMAP_OPTIONS_CANNOT_DRAW),
            nullptr};
        winrt::com_ptr<ID2D1Bitmap1> target;
        winrt::check_hresult(ctx->CreateBitmapFromDxgiSurface(
            w.sharedTex.as<IDXGISurface>().get(), &targetProps, target.put()));
        ctx->SetTarget(target.get());

        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = sw;
        desc.Height = sh;
        desc.MipLevels = desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        desc.SampleDesc.Count = 1;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        winrt::check_hresult(
            w.device->CreateTexture2D(&desc, nullptr, h.scratch.put()));
        D2D1_BITMAP_PROPERTIES1 sourceProps{
            {DXGI_FORMAT_R16G16B16A16_FLOAT, D2D1_ALPHA_MODE_IGNORE},
            96.0f,
            96.0f,
            D2D1_BITMAP_OPTIONS_NONE,
            nullptr};
        winrt::check_hresult(ctx->CreateBitmapFromDxgiSurface(
            h.scratch.as<IDXGISurface>().get(), &sourceProps,
            h.scratchBitmap.put()));
        h.ctx = ctx;
    }
    UpdateSdrWhite(w, h);
    if (!h.converted || h.convertedWhite != h.white) {
        h.effects.clear();
        h.converted = FromScRgb(h.ctx.get(), h.scratchBitmap.get(), h.white,
                                h.effects);
        h.convertedWhite = h.white;
    }
    h.ctx->BeginDraw();
    for (RECT r : pieces) {
        if (r.right <= r.left || r.bottom <= r.top) continue;
        OffsetRect(&r, -s.left, -s.top);
        D3D11_BOX box{static_cast<UINT>(r.left), static_cast<UINT>(r.top), 0,
                      static_cast<UINT>(r.right), static_cast<UINT>(r.bottom), 1};
        w.context->CopySubresourceRegion(h.scratch.get(), 0,
                                         static_cast<UINT>(r.left),
                                         static_cast<UINT>(r.top), 0, frame, 0,
                                         &box);
        D2D1_RECT_F rect{static_cast<float>(r.left), static_cast<float>(r.top),
                         static_cast<float>(r.right),
                         static_cast<float>(r.bottom)};
        h.ctx->PushAxisAlignedClip(&rect, D2D1_ANTIALIAS_MODE_ALIASED);
        D2D1_POINT_2F at{rect.left, rect.top};
        h.ctx->DrawImage(h.converted.get(), &at, &rect,
                         D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
                         D2D1_COMPOSITE_MODE_SOURCE_COPY);
        h.ctx->PopAxisAlignedClip();
    }
    winrt::check_hresult(h.ctx->EndDraw());
}

inline void SubtractRectIntoPieces(RECT const& base,
                                   RECT const& hole,
                                   std::array<RECT, 4>& pieces,
                                   size_t& count) {
    RECT clip{};
    if (!IntersectRect(&clip, &base, &hole)) {
        pieces[0] = base;
        count = 1;
        return;
    }
    pieces = {
        RECT{base.left, base.top, base.right, clip.top},
        RECT{base.left, clip.bottom, base.right, base.bottom},
        RECT{base.left, clip.top, clip.left, clip.bottom},
        RECT{clip.right, clip.top, base.right, clip.bottom},
    };
    count = 4;
}

inline void RemoveActiveWorker(CaptureWorker* target);

inline DWORD WINAPI CaptureThreadProc(void* param) {
    auto& w = *static_cast<CaptureWorker*>(param);
    bool first = true;
    bool filled = false;
    bool missed = false;
    RECT pointerBefore{};
    std::vector<BYTE> buffer;
    HdrToTarget hdr;
    try {
        while (!w.stop.load()) {
            DXGI_OUTDUPL_FRAME_INFO info{};
            winrt::com_ptr<IDXGIResource> resource;
            HRESULT hr = w.duplication->AcquireNextFrame(kCaptureWaitMs, &info,
                                                         resource.put());
            if (hr == DXGI_ERROR_WAIT_TIMEOUT) {
                if (hdr.ctx && UpdateSdrWhite(w, hdr)) missed = true;
                continue;
            }
            if (FAILED(hr)) {
                w.error = hr;
                w.state = IsContentionError(hr) ? CaptureWorker::Contended
                                                : CaptureWorker::Lost;
                break;
            }
            struct FrameGuard {
                IDXGIOutputDuplication* dup;
                ~FrameGuard() { dup->ReleaseFrame(); }
            } guard{w.duplication.get()};

            RECT watch{};
            bool hasSubs = false;
            {
                std::lock_guard lock(w.watchMutex);
                for (auto const& [_, sub] : w.subs) {
                    if (!sub) continue;
                    if (!hasSubs) {
                        watch = sub->watchRect;
                        hasSubs = true;
                    } else {
                        UnionRect(&watch, &watch, &sub->watchRect);
                    }
                }
            }
            if (!hasSubs) break;
            ULONGLONG nowTick = GetTickCount64();
            bool needFull =
                std::exchange(first, false) ||
                w.forceFullNext.exchange(false) ||
                (nowTick < w.forceFullUntilMs.load(std::memory_order_relaxed));
            RECT region{};
            if (needFull) {
                region = w.screen;
            } else if (!IntersectRect(&region, &watch, &w.screen)) {
                region = w.screen;
            }

            bool keep = needFull ||
                        std::exchange(missed, false) ||
                        (info.LastPresentTime.QuadPart != 0 &&
                         ChangedNear(w.duplication.get(), w.screen, info,
                                     region, buffer));
            if (!keep || w.stop.load()) continue;

            auto texture = resource.as<ID3D11Texture2D>();
            D3D11_TEXTURE2D_DESC desc{};
            texture->GetDesc(&desc);
            bool isHdr = desc.Format == DXGI_FORMAT_R16G16B16A16_FLOAT;
            if (!isHdr && desc.Format != DXGI_FORMAT_B8G8R8A8_UNORM) {
                missed = true;
                continue;
            }

            HRESULT sync = w.sharedLock->AcquireSync(0, kMutexWaitMs);
            if (sync == static_cast<HRESULT>(WAIT_TIMEOUT)) {
                missed = true;
                continue;
            }
            if (sync != S_OK) {
                w.error = sync;
                w.state = CaptureWorker::Lost;
                break;
            }

            RECT pointerNow = PointerRect();
            RECT pointerUnion{};
            UnionRect(&pointerUnion, &pointerNow, &pointerBefore);
            pointerBefore = pointerNow;

            std::array<RECT, 4> pieces{};
            size_t count = 0;
            if (filled && !needFull) {
                SubtractRectIntoPieces(region, pointerUnion, pieces, count);
            } else {
                pieces[0] = w.screen;
                count = 1;
                filled = true;
            }

            {
                struct UnlockGuard {
                    IDXGIKeyedMutex* mtx;
                    ~UnlockGuard() { mtx->ReleaseSync(0); }
                } unlock{w.sharedLock.get()};

                if (isHdr) {
                    DrawHdrPieces(
                        w, hdr, texture.get(),
                        std::span<RECT const>(pieces.data(), count));
                } else {
                    for (size_t i = 0; i < count; i++) {
                        RECT const& r = pieces[i];
                        if (r.right <= r.left || r.bottom <= r.top) continue;
                        D3D11_BOX box{
                            static_cast<UINT>(r.left - w.screen.left),
                            static_cast<UINT>(r.top - w.screen.top),
                            0,
                            static_cast<UINT>(r.right - w.screen.left),
                            static_cast<UINT>(r.bottom - w.screen.top),
                            1};
                        w.context->CopySubresourceRegion(
                            w.sharedTex.get(), 0,
                            static_cast<UINT>(r.left - w.screen.left),
                            static_cast<UINT>(r.top - w.screen.top), 0,
                            texture.get(), 0, &box);
                    }
                }
            }
            w.copied++;
            if (w.watching.load()) {
                std::vector<std::shared_ptr<CaptureWorker::Subscriber>> snap;
                {
                    std::lock_guard lock(w.watchMutex);
                    snap.reserve(w.subs.size());
                    for (auto const& [_, sub] : w.subs) {
                        if (sub && sub->notifyHwnd) snap.push_back(sub);
                    }
                }
                for (auto& sub : snap) {
                    if (!sub->framePosted.exchange(true)) {
                        if (!PostMessageW(sub->notifyHwnd, kMsgFrameReady, 0,
                                          0)) {
                            sub->framePosted = false;
                        }
                    }
                }
            }
        }
    } catch (...) {
        w.error = winrt::to_hresult();
        w.state = CaptureWorker::Failed;
    }
    w.stop = true;
    RemoveActiveWorker(&w);
    hdr = HdrToTarget{};
    w.sharedHandle = nullptr;
    w.sharedLock = nullptr;
    w.sharedTex = nullptr;
    w.duplication = nullptr;
    w.context = nullptr;
    w.device = nullptr;
    return 0;
}

std::mutex g_workersLock;
[[clang::no_destroy]] std::list<std::pair<std::shared_ptr<CaptureWorker>, HANDLE>>
    g_workers;
[[clang::no_destroy]] std::unordered_map<HMONITOR, std::shared_ptr<CaptureWorker>>
    g_activeWorkers;

inline bool HasActiveWorker(HMONITOR monitor) {
    if (!monitor) return false;
    std::lock_guard guard(g_workersLock);
    auto it = g_activeWorkers.find(monitor);
    return it != g_activeWorkers.end() && it->second &&
           it->second->state.load() == CaptureWorker::Running &&
           !it->second->stop.load() && it->second->sharedHandle != nullptr;
}

inline void RemoveActiveWorker(CaptureWorker* target) {
    std::lock_guard guard(g_workersLock);
    for (auto it = g_activeWorkers.begin(); it != g_activeWorkers.end();) {
        if (it->second.get() == target) {
            it = g_activeWorkers.erase(it);
        } else {
            ++it;
        }
    }
}

inline void ReapWorkers() {
    std::lock_guard guard(g_workersLock);
    g_workers.remove_if([](auto const& entry) {
        if (WaitForSingleObject(entry.second, 0) != WAIT_OBJECT_0) return false;
        CloseHandle(entry.second);
        return true;
    });
}

inline void JoinWorkers() {
    decltype(g_workers) workers;
    {
        std::lock_guard guard(g_workersLock);
        g_activeWorkers.clear();
        workers.swap(g_workers);
    }
    for (auto& [worker, thread] : workers) {
        worker->stop = true;
    }
    for (auto& [worker, thread] : workers) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
}

struct WorkerHandle {
    std::shared_ptr<CaptureWorker> worker;
    std::shared_ptr<CaptureWorker::Subscriber> sub;
    DWORD ownerTid = 0;
    winrt::com_ptr<ID3D11Texture2D> sharedTex;
    winrt::com_ptr<IDXGIKeyedMutex> sharedLock;
    uint64_t taken = 0;

    WorkerHandle() = default;
    WorkerHandle(WorkerHandle const&) = delete;
    WorkerHandle& operator=(WorkerHandle const&) = delete;
    ~WorkerHandle() { Stop(); }
    explicit operator bool() const { return worker != nullptr && sub != nullptr; }

    void Stop() {
        if (worker) {
            std::lock_guard guard(g_workersLock);
            bool empty = false;
            {
                std::lock_guard wlock(worker->watchMutex);
                if (ownerTid) worker->subs.erase(ownerTid);
                empty = worker->subs.empty();
            }
            if (empty) {
                worker->stop = true;
                auto it = g_activeWorkers.find(worker->monitor);
                if (it != g_activeWorkers.end() && it->second == worker) {
                    g_activeWorkers.erase(it);
                }
            }
        }
        sub = nullptr;
        worker = nullptr;
        ownerTid = 0;
        sharedTex = nullptr;
        sharedLock = nullptr;
        taken = 0;
    }
};

// Lightweight AppContainer-only client for standalone LGCaptureHelper.exe.
// Non-AppContainer processes (explorer.exe, StartMenuExperienceHost.exe,
// ShellHost.exe) never touch this path and run 100% standalone DXGI capture.
namespace helper_ipc {

constexpr WCHAR kPipeName[] = L"\\\\.\\pipe\\WindhawkLGAC_v1";
constexpr uint32_t kProtoMagic = 0x574C4733u;  // 'WLG3'
constexpr uint32_t kProtoVersion = 3u;

enum Cmd : uint32_t {
    CMD_PING = 1,
    CMD_SUBSCRIBE = 2,
    CMD_UPDATE = 3,
    CMD_GET_TEXTURES = 4,
    CMD_UNSUBSCRIBE = 5,
    CMD_STOP_HELPER = 6,
};

enum Status : uint32_t {
    ST_OK = 0,
    ST_STARTING = 1,
    ST_PAUSED_ENV = 2,
    ST_NO_MONITOR = 3,
    ST_UNSUPPORTED = 4,
    ST_BUSY = 5,
    ST_ERROR = 6,
};

constexpr uint32_t kFlagPauseOnBattery = 1u << 0;
constexpr uint32_t kFlagPauseInFullscreen = 1u << 1;

#pragma pack(push, 1)
struct Request {
    uint32_t magic;
    uint32_t version;
    uint32_t cmd;
    uint32_t clientId;
    int64_t monitor;
    RECT watchRect;
    uint32_t wantEvent;
    uint32_t targetFps;
    uint32_t flags;
    uint32_t reserved;
};

struct Response {
    uint32_t magic;
    uint32_t version;
    uint32_t status;
    uint32_t refreshHz;
    uint64_t sessionId;
    uint64_t seq;
    uint64_t texGeneration;
    uint64_t remoteStateHandle;
    uint64_t remoteEventHandle;
    uint64_t remoteTexHandle0;
    uint64_t remoteTexHandle1;
    RECT screen;
};
#pragma pack(pop)

struct alignas(64) SharedState {
    std::atomic<uint64_t> sessionId;
    std::atomic<uint64_t> seq;
    std::atomic<uint64_t> texGeneration;
    std::atomic<uint32_t> activeSlot;
    std::atomic<uint32_t> status;
    std::atomic<uint32_t> refreshHz;
    std::atomic<uint32_t> lastStage;
    std::atomic<int32_t> lastHr;
    std::atomic<uint32_t> restartCount;
    int32_t screenLeft;
    int32_t screenTop;
    int32_t screenRight;
    int32_t screenBottom;
    int32_t filledLeft[2];
    int32_t filledTop[2];
    int32_t filledRight[2];
    int32_t filledBottom[2];
    std::atomic<uint64_t> heartbeatMs;
};

inline bool IsProcessAppContainer() {
    static int s_cached = -1;
    if (s_cached >= 0) return s_cached != 0;
    using OpenProcTok_t = BOOL(WINAPI*)(HANDLE, DWORD, PHANDLE);
    using GetTokInfo_t =
        BOOL(WINAPI*)(HANDLE, TOKEN_INFORMATION_CLASS, LPVOID, DWORD, PDWORD);
    auto openTok = LoadSystemFunction<OpenProcTok_t>(L"advapi32.dll",
                                                     "OpenProcessToken");
    auto getInfo = LoadSystemFunction<GetTokInfo_t>(L"advapi32.dll",
                                                    "GetTokenInformation");
    DWORD isAc = 0;
    if (openTok && getInfo) {
        HANDLE tok = nullptr;
        if (openTok(GetCurrentProcess(), TOKEN_QUERY, &tok)) {
            DWORD len = 0;
            getInfo(tok, static_cast<TOKEN_INFORMATION_CLASS>(29) /*TokenIsAppContainer*/,
                    &isAc, sizeof(isAc), &len);
            CloseHandle(tok);
        }
    }
    s_cached = isAc ? 1 : 0;
    return isAc != 0;
}

inline uint32_t NextClientId() {
    static std::atomic<uint32_t> s_id{0};
    return ++s_id;
}

inline bool Transact(Request const& req, Response& resp) {
    HANDLE pipe = CreateFileW(kPipeName, GENERIC_READ | GENERIC_WRITE, 0,
                              nullptr, OPEN_EXISTING, 0, nullptr);
    if (pipe == INVALID_HANDLE_VALUE) {
        if (GetLastError() == ERROR_PIPE_BUSY) {
            if (!WaitNamedPipeW(kPipeName, 120)) return false;
            pipe = CreateFileW(kPipeName, GENERIC_READ | GENERIC_WRITE, 0,
                               nullptr, OPEN_EXISTING, 0, nullptr);
        }
        if (pipe == INVALID_HANDLE_VALUE) return false;
    }
    DWORD mode = PIPE_READMODE_MESSAGE;
    SetNamedPipeHandleState(pipe, &mode, nullptr, nullptr);
    DWORD bytes = 0;
    BOOL ok = TransactNamedPipe(
        pipe, const_cast<Request*>(&req), sizeof(req), &resp, sizeof(resp),
        &bytes, nullptr);
    CloseHandle(pipe);
    return ok && bytes == sizeof(resp) && resp.magic == kProtoMagic &&
           resp.version == kProtoVersion;
}

inline uint32_t CurrentTargetFps() {
    if (!g_settings.fpsLimitEnabled.load()) return 0u;
    return static_cast<uint32_t>(std::clamp(g_settings.fpsLimit.load(), 10, 240));
}

inline uint32_t CurrentFlags() {
    uint32_t f = 0;
    if (g_settings.disableOnBattery.load()) f |= kFlagPauseOnBattery;
    if (g_settings.disableInFullscreen.load()) f |= kFlagPauseInFullscreen;
    return f;
}

inline bool RectContains(RECT const& outer, RECT const& inner) {
    return outer.left <= inner.left && outer.top <= inner.top &&
           outer.right >= inner.right && outer.bottom >= inner.bottom;
}

struct WakeCtx {
    HWND notifyHwnd = nullptr;
    std::atomic<bool> framePosted{false};
};

inline VOID CALLBACK NotifyCallback(PVOID param, BOOLEAN) {
    auto* ctx = static_cast<WakeCtx*>(param);
    if (!ctx || !ctx->notifyHwnd) return;
    if (!ctx->framePosted.exchange(true, std::memory_order_acq_rel)) {
        if (!PostMessageW(ctx->notifyHwnd, kMsgFrameReady, 0, 0)) {
            ctx->framePosted.store(false, std::memory_order_release);
        }
    }
}

}  // namespace helper_ipc

struct HelperHandle {
    bool active = false;
    uint32_t clientId = 0;
    uint64_t sessionId = 0;
    HMONITOR monitor = nullptr;
    HANDLE stateHandle = nullptr;
    helper_ipc::SharedState const* state = nullptr;
    HANDLE eventHandle = nullptr;
    HANDLE waitHandle = nullptr;
    std::shared_ptr<helper_ipc::WakeCtx> wake;
    std::array<winrt::com_ptr<ID3D11Texture2D>, 2> slotTex;
    std::array<winrt::com_ptr<IDXGIKeyedMutex>, 2> slotLock;
    uint64_t texGen = 0;
    uint64_t taken = 0;
    RECT lastSentWatch{};
    bool hasSentWatch = false;
    uint32_t lastSentFps = 0;
    uint32_t lastSentFlags = 0;
    ULONGLONG lastUpdateMs = 0;
    ULONGLONG badStatusSince = 0;
    bool loggedMissing = false;
    bool loggedError = false;

    HelperHandle() = default;
    HelperHandle(HelperHandle const&) = delete;
    HelperHandle& operator=(HelperHandle const&) = delete;
    ~HelperHandle() { Stop(); }
    explicit operator bool() const { return active; }

    void CloseTextures() {
        slotLock[0] = nullptr;
        slotLock[1] = nullptr;
        slotTex[0] = nullptr;
        slotTex[1] = nullptr;
        texGen = 0;
    }

    void Stop() {
        if (waitHandle) {
            UnregisterWaitEx(waitHandle, INVALID_HANDLE_VALUE);
            waitHandle = nullptr;
        }
        if (active && clientId) {
            helper_ipc::Request req{};
            req.magic = helper_ipc::kProtoMagic;
            req.version = helper_ipc::kProtoVersion;
            req.cmd = helper_ipc::CMD_UNSUBSCRIBE;
            req.clientId = clientId;
            req.monitor = static_cast<int64_t>(reinterpret_cast<uintptr_t>(monitor));
            helper_ipc::Response resp{};
            helper_ipc::Transact(req, resp);
        }
        CloseTextures();
        if (state) {
            UnmapViewOfFile(const_cast<helper_ipc::SharedState*>(state));
            state = nullptr;
        }
        if (stateHandle) {
            CloseHandle(stateHandle);
            stateHandle = nullptr;
        }
        if (eventHandle) {
            CloseHandle(eventHandle);
            eventHandle = nullptr;
        }
        wake.reset();
        active = false;
        clientId = 0;
        sessionId = 0;
        monitor = nullptr;
        taken = 0;
        hasSentWatch = false;
        lastUpdateMs = 0;
        badStatusSince = 0;
        loggedError = false;
    }
};

struct MonitorCapture {
    HMONITOR monitor = nullptr;
    WorkerHandle worker;
    HelperHandle helper;
    RECT screen{};
    winrt::com_ptr<ID3D11Texture2D> frameTex;
    uint64_t frameNumber = 0;
    bool used = false;
    bool unsupported = false;
    bool loggedFailure = false;
    bool loggedContention = false;
    ULONGLONG retryAt = 0;
    int contentionRetries = 0;
    int failures = 0;
    ULONGLONG failedUntil = 0;
    int refreshHz = 60;
    std::chrono::steady_clock::time_point lastDrawAt{};
    bool hasLastDraw = false;
};

struct GlassDevice {
    winrt::com_ptr<ID3D11Device> d3d;
    winrt::com_ptr<ID3D11DeviceContext> context;
    winrt::com_ptr<ID2D1Device> d2d;
    winrt::com_ptr<ID2D1Multithread> lock;
    std::vector<std::pair<wuc::Compositor, wuc::CompositionGraphicsDevice>>
        graphics;
};

// Per-element optical surface state owned by a XamlBlurBrush
struct ElementSurface {
    wuc::CompositionDrawingSurface surface{nullptr};
    wuc::CompositionSurfaceBrush surfaceBrush{nullptr};
    SIZE surfaceSize{};
    winrt::com_ptr<ID3D11Texture2D> behind;
    winrt::com_ptr<ID2D1Bitmap1> behindBitmap;
    winrt::com_ptr<ID2D1Bitmap1> map;
    SIZE mapCapacity{};
    std::vector<float> mapPixels;
    float mapScale = 0.0f;
    winrt::com_ptr<ID2D1Bitmap1> edgeMask;
    winrt::com_ptr<ID2D1BitmapBrush> edgeMaskBrush;
    SIZE edgeMaskSize{};
    std::vector<uint8_t> edgeMaskPixels;
    std::array<float, 13> mapFor{};
    std::array<float, 18> drawState{};
    uint64_t drawnFrame = 0;
    bool shown = false;
    bool dirty = true;
    std::chrono::steady_clock::time_point matStart{};
    bool matActive = false;
    int matStep = 100;

    void Reset() {
        surfaceBrush = nullptr;
        surface = nullptr;
        surfaceSize = {};
        behind = nullptr;
        behindBitmap = nullptr;
        map = nullptr;
        mapCapacity = {};
        mapPixels.clear();
        mapScale = 0.0f;
        edgeMaskBrush = nullptr;
        edgeMask = nullptr;
        edgeMaskSize = {};
        edgeMaskPixels.clear();
        mapFor = {};
        drawState = {};
        drawnFrame = 0;
        shown = false;
        dirty = true;
    }
};

struct CornerRadii {
    float tl = 0.0f;
    float tr = 0.0f;
    float br = 0.0f;
    float bl = 0.0f;
};

inline float RimReach(EdgeStyle style) {
    return style == EdgeStyle::Lens ? 1.0f + kLensStretch : 1.0f;
}

inline float RimShift(EdgeStyle style, float u) {
    if (style == EdgeStyle::Refract) {
        return 0.5f * u * u;
    }
    // Lens (default): mirrors the outer rim squeezed toward the edge,
    // stretching what's just inside toward the fold (from macos-style-dock).
    if (u >= kLensFold) {
        return 2.0f * u * u + 2.0f * kLensFold * kLensStretch;
    }
    float x = std::max(u + kLensStretch, 0.0f);
    return 2.0f * kLensFold * x * x / (kLensFold + kLensStretch);
}

inline float BuildGlassMap(std::vector<float>& pixels,
                           int w,
                           int h,
                           float sx,
                           float sy,
                           float sw,
                           float sh,
                           CornerRadii const& radii,
                           float k,
                           EdgeStyle style,
                           float edgeDepth,
                           float strength,
                           std::vector<uint8_t>* edgeMaskOut = nullptr,
                           int maskW = 0,
                           int maskH = 0) {
    float most = std::max(RimShift(style, 1.0f), 2.0f);
    float scale = std::max(2.0f * most * edgeDepth * k * strength, 1.0f);
    pixels.assign(static_cast<size_t>(w) * static_cast<size_t>(h) * 4, 0.5f);
    for (size_t i = 3; i < pixels.size(); i += 4) pixels[i] = 1.0f;
    if (edgeMaskOut && maskW > 0 && maskH > 0) {
        edgeMaskOut->assign(static_cast<size_t>(maskW) * static_cast<size_t>(maskH), 0);
    }

    float halfW = sw * 0.5f;
    float halfH = sh * 0.5f;
    float cx = sx + halfW;
    float cy = sy + halfH;
    float maxR = std::min(halfW, halfH);
    float rTL = std::clamp(radii.tl, 0.0f, maxR);
    float rTR = std::clamp(radii.tr, 0.0f, maxR);
    float rBR = std::clamp(radii.br, 0.0f, maxR);
    float rBL = std::clamp(radii.bl, 0.0f, maxR);
    float minR = std::min({rTL, rTR, rBR, rBL});

    float rim = std::min(edgeDepth * k, maxR * 0.5f);
    if (rim <= 0.0f || strength <= 0.0f) return scale;
    float reach = rim * RimReach(style);

    auto bend = [&](int x, int y) {
        float px = x + 0.5f - cx;
        float py = y + 0.5f - cy;
        float ax = std::fabs(px);
        float ay = std::fabs(py);
        float radius = (px < 0.0f) ? ((py < 0.0f) ? rTL : rBL)
                                   : ((py < 0.0f) ? rTR : rBR);
        float qx = ax - (halfW - radius);
        float qy = ay - (halfH - radius);
        float ox = std::max(qx, 0.0f);
        float oy = std::max(qy, 0.0f);
        float depth = radius - std::min(std::max(qx, qy), 0.0f) -
                      std::sqrt(ox * ox + oy * oy);
        if (depth < 0.0f || depth >= reach) return;
        if (edgeMaskOut && maskW > 0 && maskH > 0) {
            int mx = static_cast<int>(x + 0.5f - sx);
            int my = static_cast<int>(y + 0.5f - sy);
            if (mx >= 0 && mx < maskW && my >= 0 && my < maskH) {
                float t = std::clamp(1.0f - depth / reach, 0.0f, 1.0f);
                float smooth = t * t * (3.0f - 2.0f * t);
                (*edgeMaskOut)[static_cast<size_t>(my) * static_cast<size_t>(maskW) +
                               static_cast<size_t>(mx)] =
                    static_cast<uint8_t>(std::lround(smooth * 255.0f));
            }
        }
        float round = std::max(radius, reach);
        float nx = std::max(ax - (halfW - round), 0.0f);
        float ny = std::max(ay - (halfH - round), 0.0f);
        float length = std::sqrt(nx * nx + ny * ny);
        if (length <= 0.0f) return;
        float u = 1.0f - depth / rim;
        float offset = rim * RimShift(style, u) * strength / scale / length;
        float* p = &pixels[(static_cast<size_t>(y) * static_cast<size_t>(w) +
                            static_cast<size_t>(x)) *
                           4];
        p[0] = 0.5f - std::copysign(nx, px) * offset;
        p[1] = 0.5f - std::copysign(ny, py) * offset;
    };

    int x0 = std::max(0, static_cast<int>(sx));
    int x1 = std::min(w, static_cast<int>(std::ceil(sx + sw)));
    int y0 = std::max(0, static_cast<int>(sy));
    int y1 = std::min(h, static_cast<int>(std::ceil(sy + sh)));
    float ends = halfW - minR - reach;
    int innerLeft =
        std::clamp(static_cast<int>(std::floor(cx - ends - 0.5f)) + 1, x0, x1);
    int innerRight =
        std::clamp(static_cast<int>(std::ceil(cx + ends - 0.5f)), innerLeft, x1);
    for (int y = y0; y < y1; y++) {
        bool edge = std::fabs(y + 0.5f - cy) >= halfH - reach;
        for (int x = x0; x < x1; x++) {
            if (!edge && x == innerLeft) x = innerRight;
            if (x >= x1) break;
            bend(x, y);
        }
    }
    return scale;
}

inline CornerRadii ReadElementCornerRadii(
    wux::FrameworkElement const& fe, float k) {
    wux::CornerRadius cr{};
    bool found = false;
    try {
        if (auto b = fe.try_as<wux::Controls::Border>()) {
            cr = b.CornerRadius();
            found = true;
        } else if (auto g = fe.try_as<wux::Controls::Grid>()) {
            cr = g.CornerRadius();
            found = true;
        } else if (auto c = fe.try_as<wux::Controls::Control>()) {
            cr = c.CornerRadius();
            found = true;
        } else if (auto cp = fe.try_as<wux::Controls::ContentPresenter>()) {
            cr = cp.CornerRadius();
            found = true;
        } else if (auto sp = fe.try_as<wux::Controls::StackPanel>()) {
            cr = sp.CornerRadius();
            found = true;
        } else if (auto rp = fe.try_as<wux::Controls::RelativePanel>()) {
            cr = rp.CornerRadius();
            found = true;
        } else if (auto rect = fe.try_as<wux::Shapes::Rectangle>()) {
            double r = std::max(rect.RadiusX(), rect.RadiusY());
            cr = {r, r, r, r};
            found = true;
        }
    } catch (...) {
    }
    if (!found) return {};
    return {static_cast<float>(cr.TopLeft) * k,
            static_cast<float>(cr.TopRight) * k,
            static_cast<float>(cr.BottomRight) * k,
            static_cast<float>(cr.BottomLeft) * k};
}

inline bool IsEffectivelyVisible(wux::UIElement const& el) {
    try {
        wux::DependencyObject cur = el;
        while (cur) {
            if (auto uie = cur.try_as<wux::UIElement>()) {
                if (uie.Visibility() != wux::Visibility::Visible ||
                    uie.Opacity() <= 0.001) {
                    return false;
                }
            }
            cur = wux::Media::VisualTreeHelper::GetParent(cur);
        }
        return true;
    } catch (...) {
        return false;
    }
}

struct WindowPair {
    HWND topHwnd = nullptr;
    HWND clientHwnd = nullptr;
};

struct RegisteredBrush {
    uint64_t id = 0;
    std::function<bool()> isAlive;
    std::function<bool(BrushConfig& outConfig,
                       wux::UIElement& outElement,
                       wuc::Compositor& outCompositor,
                       ElementSurface*& outSurface)> query;
    std::function<void(wuc::CompositionSurfaceBrush const&)> showGlass;
    std::function<void()> showFallback;
    HWND lastTopHwnd = nullptr;
};

// Thread-local controller managing D3D/D2D, DXGI captures, message window,
// WinEvent hook, and active brushes on a single XAML UI thread.
using StartOpenAnimCb = void (*)(wux::UIElement const& el, HWND topHwnd, bool open);
inline StartOpenAnimCb g_startOpenAnimCb = nullptr;
inline std::atomic<bool> g_taskViewOpen{false};

class ThreadController {
public:
    static ThreadController& Current() {
        thread_local ThreadController instance;
        return instance;
    }

    uint64_t Register(RegisteredBrush brush) {
        if (g_unloading.load()) return 0;
        EnsureMessageWindow();
        EnsureWinEventHook();
        uint64_t id = ++m_nextId;
        brush.id = id;
        m_brushes.push_back(std::move(brush));
        Wake();
        return id;
    }

    void Unregister(uint64_t id) {
        if (!id) return;
        for (auto it = m_brushes.begin(); it != m_brushes.end(); ++it) {
            if (it->id == id) {
                if (it->showFallback) {
                    try {
                        it->showFallback();
                    } catch (...) {
                    }
                }
                m_brushes.erase(it);
                break;
            }
        }
        if (m_brushes.empty()) {
            StopCapturesAndTimers();
            SyncExcludedWindows({}, g_frozen.load());
        }
    }

    void MarkAllDirty() {
        for (auto& b : m_brushes) {
            BrushConfig cfg;
            wux::UIElement el{nullptr};
            wuc::Compositor comp{nullptr};
            ElementSurface* surf = nullptr;
            if (b.query && b.query(cfg, el, comp, surf) && surf) {
                surf->dirty = true;
            }
        }
    }

    void Wake() {
        if (!m_msgHwnd || !IsWindow(m_msgHwnd)) return;
        if (g_unloading.load()) return;
        if (!m_wakePosted.exchange(true)) {
            if (!PostMessageW(m_msgHwnd, kMsgWakeTick, 0, 0)) {
                m_wakePosted = false;
            }
        }
        SetTimerInterval(kGlassTickFastMs);
    }

    void Shutdown() {
        if constexpr (kIsTaskbarMod) StopAltTabRenderAnim();
        StopCapturesAndTimers();
        for (auto& b : m_brushes) {
            if (b.showFallback) {
                try {
                    b.showFallback();
                } catch (...) {
                }
            }
        }
        m_brushes.clear();
        m_rootToWindow.clear();
        if constexpr (kIsTaskbarMod) {
            if (m_vdKey) {
                RegCloseKey(m_vdKey);
                m_vdKey = nullptr;
            }
        }
        m_device = GlassDevice{};
        if (m_winEventHook) {
            UnhookWinEvent(m_winEventHook);
            m_winEventHook = nullptr;
        }
        if (m_msgHwnd) {
            UnregisterMsgWindow(m_msgHwnd);
            DestroyWindow(m_msgHwnd);
            m_msgHwnd = nullptr;
        }
        m_timerInterval = 0;
        m_wakePosted = false;
        m_framePosted = false;
        SyncExcludedWindows({}, false);
    }

    void OnEmergencyStop() {
        StopCapturesAndTimers();
        for (auto& b : m_brushes) {
            if (b.showFallback) {
                try {
                    b.showFallback();
                } catch (...) {
                }
            }
        }
        m_device = GlassDevice{};
        SyncExcludedWindows({}, false);
    }

    void OnToggleFreeze() {
        bool frozen = g_frozen.load();
        if (frozen) {
            for (auto& c : m_captures) c.worker.Stop();
            SyncExcludedWindows({}, true);
        } else {
            MarkAllDirty();
            Wake();
        }
    }

    void Tick() {
        m_wakePosted = false;
        m_framePosted = false;
        if (g_unloading.load()) {
            Shutdown();
            return;
        }
        ReapWorkers();
        CheckHotkeyFallback();

        // Prune dead brushes first
        m_brushes.erase(
            std::remove_if(m_brushes.begin(), m_brushes.end(),
                           [](RegisteredBrush const& b) {
                               return !b.isAlive || !b.isAlive();
                           }),
            m_brushes.end());

        if (m_brushes.empty()) {
            StopCapturesAndTimers();
            SyncExcludedWindows({}, g_frozen.load());
            return;
        }

        if (!GloballyEnabled() || IsEnvironmentBlocked()) {
            FallbackAllAndPause(GloballyEnabled() ? kGlassTickIdleMs : 0);
            return;
        }

        ULONGLONG now = GetTickCount64();
        struct Job {
            RegisteredBrush* brush;
            BrushConfig cfg;
            wux::UIElement element{nullptr};
            wuc::Compositor compositor{nullptr};
            ElementSurface* surface = nullptr;
            WindowPair win;
            RECT pxRect{};
            float x = 0, y = 0, w = 0, h = 0;
            float k = 1.0f;
            CornerRadii radii{};
            HMONITOR monitor = nullptr;
            MonitorCapture* capture = nullptr;
        };

        std::vector<Job> jobs;
        std::vector<HWND> wantExcluded;
        std::unordered_map<HMONITOR, RECT> monitorWatch;
        std::unordered_map<HWND, wux::UIElement> startOpenNow;
        bool anyHostVisible = false;

        DpiScope dpi;
        for (auto& b : m_brushes) {
            BrushConfig cfg;
            wux::UIElement el{nullptr};
            wuc::Compositor comp{nullptr};
            ElementSurface* surf = nullptr;
            if (!b.query(cfg, el, comp, surf) || !el || !comp || !surf) {
                if (b.showFallback) b.showFallback();
                continue;
            }
            if (!cfg.active || cfg.edgeStyle == EdgeStyle::Frosted) {
                if (surf->shown && b.showFallback) b.showFallback();
                continue;
            }
            auto fe = el.try_as<wux::FrameworkElement>();
            auto root = fe ? fe.XamlRoot() : nullptr;
            if (!fe || !root) {
                if (surf->shown && b.showFallback) b.showFallback();
                continue;
            }
            WindowPair win = ResolveWindow(root, b.lastTopHwnd);
            b.lastTopHwnd = win.topHwnd;
            if (!win.topHwnd || !win.clientHwnd) {
                static std::atomic<bool> s_loggedNoWin{false};
                if (!s_loggedNoWin.exchange(true)) {
                    Wh_Log(L"Liquid Glass: could not resolve host HWND");
                }
                if (surf->shown && b.showFallback) b.showFallback();
                continue;
            }
            if (!IsHostWindowVisible(win.topHwnd)) {
                if (surf->shown && b.showFallback) b.showFallback();
                continue;
            }
            anyHostVisible = true;
            if (g_startOpenAnimCb) {
                startOpenNow.try_emplace(win.topHwnd, el);
            }
            if (!IsEffectivelyVisible(el)) {
                if (surf->shown && b.showFallback) b.showFallback();
                continue;
            }
            double aw = fe.ActualWidth();
            double ah = fe.ActualHeight();
            if (aw < 2.0 || ah < 2.0) {
                if (surf->shown && b.showFallback) b.showFallback();
                continue;
            }
            POINT origin{0, 0};
            if (!ClientToScreen(win.clientHwnd, &origin)) {
                continue;
            }
            winrt::Windows::Foundation::Point pt{0, 0};
            try {
                pt = el.TransformToVisual(nullptr).TransformPoint({0, 0});
            } catch (...) {
                continue;
            }
            float k = static_cast<float>(root.RasterizationScale());
            if (k <= 0.0f) k = 1.0f;
            float x = origin.x + pt.X * k;
            float y = origin.y + pt.Y * k;
            float w = static_cast<float>(aw) * k;
            float h = static_cast<float>(ah) * k;
            int pad = static_cast<int>(std::ceil(3.0f * cfg.blurDip * k)) + 4;
            RECT watch{static_cast<LONG>(std::floor(x)) - pad,
                       static_cast<LONG>(std::floor(y)) - pad,
                       static_cast<LONG>(std::ceil(x + w)) + pad,
                       static_cast<LONG>(std::ceil(y + h)) + pad};
            HMONITOR mon = MonitorFromWindow(win.topHwnd, MONITOR_DEFAULTTONEAREST);
            if (!mon) continue;

            if (std::find(wantExcluded.begin(), wantExcluded.end(), win.topHwnd) ==
                wantExcluded.end()) {
                wantExcluded.push_back(win.topHwnd);
            }
            auto itW = monitorWatch.find(mon);
            if (itW == monitorWatch.end()) {
                monitorWatch.emplace(mon, watch);
            } else {
                UnionRect(&itW->second, &itW->second, &watch);
            }

            Job job;
            job.brush = &b;
            job.cfg = cfg;
            job.element = el;
            job.compositor = comp;
            job.surface = surf;
            job.win = win;
            job.pxRect = watch;
            job.x = x;
            job.y = y;
            job.w = w;
            job.h = h;
            job.k = k;
            job.radii = ReadElementCornerRadii(fe, k);
            job.monitor = mon;
            jobs.push_back(std::move(job));
        }

        // Notify Start Menu spawn animation directly on real window visibility
        // transitions (same reliable trigger as Alt+Tab, works on 26H2 even if
        // CoreWindow::VisibilityChanged doesn't fire).
        if (g_startOpenAnimCb) {
            for (auto const& [shwnd, sel] : startOpenNow) {
                if (!m_startSeenVisible[shwnd]) {
                    m_startSeenVisible[shwnd] = true;
                    g_startOpenAnimCb(sel, shwnd, /*open=*/true);
                }
            }
            for (auto it = m_startSeenVisible.begin();
                 it != m_startSeenVisible.end();) {
                if (startOpenNow.find(it->first) == startOpenNow.end() &&
                    !IsHostWindowVisible(it->first)) {
                    HWND closedHwnd = it->first;
                    it = m_startSeenVisible.erase(it);
                    g_startOpenAnimCb(nullptr, closedHwnd, /*open=*/false);
                } else {
                    ++it;
                }
            }
        }

        // On-demand capture release: 0% CPU/GPU while panels/toasts are closed
        if (!anyHostVisible || jobs.empty()) {
            if (!startOpenNow.empty()) {
                // Element is mid-fade-in (Opacity ~0) — keep fast tick alive
                SetTimerInterval(kGlassTickFastMs);
                SyncExcludedWindows(wantExcluded, g_frozen.load());
                return;
            }
            StopCapturesAndTimers();
            if constexpr (!kOnDemandCapture) {
                SetTimerInterval(kGlassTickIdleMs);
            }
            SyncExcludedWindows({}, g_frozen.load());
            return;
        }

        // Virtual desktop switch detection (Taskbar/Dock): show clean default
        // Frosty blur throughout the native Windows slide animation so the dock
        // never turns black during desktop transitions.
        if constexpr (kIsTaskbarMod) {
            if (CheckVirtualDesktopChanged(now)) {
                m_desktopSwitchUntilMs = now + 650;
            }
            if (now < m_desktopSwitchUntilMs) {
                m_inDesktopSwitch = true;
                for (auto& b : m_brushes) {
                    if (b.showFallback) {
                        try {
                            b.showFallback();
                        } catch (...) {
                        }
                    }
                }
                SetTimerInterval(kGlassTickFastMs);
                return;
            }
            if (m_inDesktopSwitch) {
                m_inDesktopSwitch = false;
                for (auto& b : m_brushes) {
                    BrushConfig cfg;
                    wux::UIElement el{nullptr};
                    wuc::Compositor comp{nullptr};
                    ElementSurface* surf = nullptr;
                    if (b.query && b.query(cfg, el, comp, surf) && surf) {
                        surf->shown = false;
                        surf->dirty = true;
                    }
                }
            }
        }

        // Exclude active host windows from desktop duplication & screenshots
        SyncExcludedWindows(wantExcluded, g_frozen.load());

        for (auto& c : m_captures) c.used = false;

        bool frozen = g_frozen.load();
        bool deviceLost = false;
        UINT nextTimerMs = kGlassTickWatchMs;

        for (auto& job : jobs) {
            job.capture = GetOrCreateCapture(job.monitor);
            if (!job.capture) {
                if (job.brush->showFallback) job.brush->showFallback();
                continue;
            }
            job.capture->used = true;
            if (job.capture->unsupported || now < job.capture->failedUntil) {
                if (job.brush->showFallback) job.brush->showFallback();
                continue;
            }
            if (auto itW = monitorWatch.find(job.monitor);
                itW != monitorWatch.end()) {
                if (job.capture->worker) {
                    std::lock_guard lock(job.capture->worker.worker->watchMutex);
                    job.capture->worker.sub->watchRect = itW->second;
                } else if constexpr (kOnDemandCapture) {
                    if (job.capture->helper) {
                        UpdateHelperWatchIfNeeded(*job.capture, itW->second, now);
                    }
                }
            }
            if (!frozen && !job.capture->worker && !job.capture->helper) {
                if (now >= job.capture->retryAt &&
                    IsWindowExclusionSettled(job.win.topHwnd, now)) {
                    try {
                        EnsureDevice(job.monitor);
                        bool started = false;
                        if constexpr (kOnDemandCapture) {
                            if (helper_ipc::IsProcessAppContainer()) {
                                auto itW = monitorWatch.find(job.monitor);
                                RECT iw = (itW != monitorWatch.end())
                                              ? itW->second
                                              : job.pxRect;
                                started = StartHelperCapture(*job.capture, iw);
                            } else {
                                started = StartCapture(*job.capture);
                            }
                        } else {
                            started = StartCapture(*job.capture);
                        }
                        if (!started) {
                            bool usingHelper = false;
                            if constexpr (kOnDemandCapture) {
                                usingHelper = helper_ipc::IsProcessAppContainer();
                            }
                            if (usingHelper) {
                                job.capture->retryAt = now + 2000;
                                nextTimerMs = std::min<UINT>(nextTimerMs, 1000);
                            } else {
                                ULONGLONG delay = kCaptureRetryBaseMs;
                                if (job.capture->contentionRetries > 0) {
                                    delay = std::min(
                                        kCaptureRetryMaxMs,
                                        kCaptureRetryBaseMs
                                            << std::min(
                                                job.capture->contentionRetries - 1,
                                                2));
                                }
                                job.capture->retryAt = now + delay;
                                nextTimerMs =
                                    std::min<UINT>(nextTimerMs, kGlassTickFastMs);
                            }
                        }
                    } catch (...) {
                        HRESULT hr = winrt::to_hresult();
                        if (GlassDeviceLost(hr)) {
                            deviceLost = true;
                            break;
                        }
                        CaptureFailed(*job.capture, L"Starting capture", hr);
                        nextTimerMs =
                            std::min<UINT>(nextTimerMs, kGlassTickFastMs);
                    }
                } else {
                    nextTimerMs = std::min<UINT>(nextTimerMs, kGlassTickFastMs);
                }
            }
        }

        if (!deviceLost) {
            m_captures.remove_if(
                [](MonitorCapture const& c) { return !c.used; });
            if (!frozen) {
                auto steadyNow = std::chrono::steady_clock::now();
                bool limitEnabled = g_settings.fpsLimitEnabled.load();
                int customFps = std::clamp(g_settings.fpsLimit.load(), 10, 240);
                for (auto& c : m_captures) {
                    try {
                        int targetFps = limitEnabled
                                            ? customFps
                                            : std::max(24, c.refreshHz);
                        double minIntervalMs = 1000.0 / targetFps;
                        bool hasPending =
                            (c.worker &&
                             c.worker.worker->copied.load() != c.worker.taken) ||
                            (c.helper && c.helper.state &&
                             c.helper.state->seq.load(std::memory_order_acquire) !=
                                 c.helper.taken);
                        if (c.frameTex && c.hasLastDraw && hasPending) {
                            double elapsedMs =
                                std::chrono::duration<double, std::milli>(
                                    steadyNow - c.lastDrawAt)
                                    .count();
                            if (elapsedMs < minIntervalMs) {
                                UINT waitMs = static_cast<UINT>(
                                    std::max(8.0, std::ceil(minIntervalMs -
                                                            elapsedMs)));
                                nextTimerMs = std::min(nextTimerMs, waitMs);
                                continue;
                            }
                        }
                        if (TakeFrame(c)) {
                            c.lastDrawAt = steadyNow;
                            c.hasLastDraw = true;
                        }
                    } catch (...) {
                        HRESULT hr = winrt::to_hresult();
                        if (GlassDeviceLost(hr)) {
                            deviceLost = true;
                            break;
                        }
                        CaptureFailed(c, L"Copying frame", hr);
                        nextTimerMs =
                            std::min<UINT>(nextTimerMs, kGlassTickFastMs);
                    }
                }
            }
        }

        SetTimerInterval(nextTimerMs);

        if (!deviceLost) {
            if constexpr (kIsTaskbarMod) {
                std::unordered_map<HWND, bool> altTabNow;
                bool taskViewNow = false;
                for (auto& job : jobs) {
                    if (!job.element || !job.win.topHwnd) continue;
                    try {
                        auto cls = winrt::get_class_name(job.element);
                        auto fe = job.element.try_as<wux::FrameworkElement>();
                        std::wstring name = fe ? std::wstring(fe.Name()) : L"";
                        if (cls == L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopBarElement" ||
                            cls == L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopElementThemed" ||
                            cls == L"WindowsInternal.ComposableShell.Experiences.Switcher.NewVirtualDesktopElementThemed" ||
                            name == L"BackgroundDimmingLayer" ||
                            name == L"VirtualDesktopBar" ||
                            name == L"VirtualDesktopSwitcherBackground" ||
                            name == L"VirtualDesktopBarBackground") {
                            taskViewNow = true;
                        }
                        wux::FrameworkElement animTarget{nullptr};
                        if (cls == L"WindowsInternal.ComposableShell.Experiences.Switcher.SwitchItemList") {
                            animTarget = fe;
                        } else if (fe && (cls == L"Windows.UI.Xaml.Controls.Border" || cls == L"Windows.UI.Xaml.Controls.Grid")) {
                            auto p = fe;
                            for (int d = 0; d < 6 && p; d++) {
                                auto pcls = winrt::get_class_name(p);
                                if (pcls == L"WindowsInternal.ComposableShell.Experiences.Switcher.SwitchItemList") {
                                    animTarget = p;
                                    break;
                                }
                                if (pcls == L"WindowsInternal.ComposableShell.Experiences.Switcher.AltTab") {
                                    break;
                                }
                                p = wux::Media::VisualTreeHelper::GetParent(p)
                                        .try_as<wux::FrameworkElement>();
                            }
                        }
                        if (animTarget) {
                            altTabNow[job.win.topHwnd] = true;
                            if (g_settings.altTabSpawnAnimation.load() &&
                                !m_altTabSeenVisible[job.win.topHwnd]) {
                                m_altTabSeenVisible[job.win.topHwnd] = true;
                                PlayAltTabSpawnAnimation(animTarget);
                            }
                        }
                    } catch (...) {
                    }
                }
                if (taskViewNow && !m_taskViewWasOpen) {
                    m_taskViewWasOpen = true;
                    g_taskViewOpen.store(true, std::memory_order_release);
                    ULONGLONG until = now + 1000;
                    for (auto& c : m_captures) {
                        if (c.worker && c.worker.worker) {
                            c.worker.worker->forceFullUntilMs.store(
                                until, std::memory_order_relaxed);
                        }
                    }
                    nextTimerMs = std::min<UINT>(nextTimerMs, kGlassTickFastMs);
                } else if (taskViewNow) {
                    g_taskViewOpen.store(true, std::memory_order_release);
                    for (auto& c : m_captures) {
                        if (c.worker && c.worker.worker &&
                            now < c.worker.worker->forceFullUntilMs.load(
                                      std::memory_order_relaxed)) {
                            nextTimerMs =
                                std::min<UINT>(nextTimerMs, kGlassTickFastMs);
                        }
                    }
                } else if (!taskViewNow && m_taskViewWasOpen) {
                    m_taskViewWasOpen = false;
                    g_taskViewOpen.store(false, std::memory_order_release);
                    for (auto& c : m_captures) {
                        if (c.worker && c.worker.worker) {
                            c.worker.worker->forceFullNext = true;
                        }
                    }
                }
                for (auto it = m_altTabSeenVisible.begin();
                     it != m_altTabSeenVisible.end();) {
                    if (altTabNow.find(it->first) == altTabNow.end() &&
                        !IsHostWindowVisible(it->first)) {
                        it = m_altTabSeenVisible.erase(it);
                    } else {
                        ++it;
                    }
                }
            }
            bool anyMatAnimating = false;
            bool tvGlobalOpen = false;
            if constexpr (kIsTaskbarMod) {
                tvGlobalOpen = g_taskViewOpen.load(std::memory_order_acquire);
                if (tvGlobalOpen != m_lastSeenTvGlobal) {
                    m_lastSeenTvGlobal = tvGlobalOpen;
                    for (auto& j : jobs) {
                        if (j.surface) j.surface->dirty = true;
                    }
                    nextTimerMs = std::min<UINT>(nextTimerMs, kGlassTickFastMs);
                    SetTimerInterval(nextTimerMs);
                }
            }
            for (auto& job : jobs) {
                MonitorCapture* drawCap = job.capture;
                if constexpr (kIsTaskbarMod) {
                    bool useWallpaper =
                        IsTaskViewElement(job.element, m_taskViewWasOpen);
                    if (!useWallpaper && tvGlobalOpen && job.win.topHwnd) {
                        WCHAR wcls[64]{};
                        if (GetClassNameW(job.win.topHwnd, wcls,
                                          ARRAYSIZE(wcls)) &&
                            (!_wcsicmp(wcls, L"Shell_TrayWnd") ||
                             !_wcsicmp(wcls, L"Shell_SecondaryTrayWnd"))) {
                            useWallpaper = true;
                        }
                    }
                    if (useWallpaper && job.monitor) {
                        RECT monRect{};
                        MONITORINFO mi{.cbSize = sizeof(mi)};
                        if (GetMonitorInfoW(job.monitor, &mi)) {
                            monRect = mi.rcMonitor;
                        } else if (job.capture) {
                            monRect = job.capture->screen;
                        }
                        if (monRect.right > monRect.left &&
                            monRect.bottom > monRect.top) {
                            if (MonitorCapture* wp =
                                    GetWallpaperCapture(job.monitor, monRect)) {
                                drawCap = wp;
                            }
                        }
                    }
                }
                if (!drawCap || !drawCap->frameTex) {
                    if (job.brush->showFallback) job.brush->showFallback();
                    continue;
                }
                try {
                    if (DrawGlass(*job.surface, job.compositor, job.cfg, job.x,
                                  job.y, job.w, job.h, job.k, job.radii,
                                  *drawCap)) {
                        if (job.brush->showGlass) {
                            job.brush->showGlass(job.surface->surfaceBrush);
                        }
                        if (job.surface->matActive) {
                            anyMatAnimating = true;
                        }
                    }
                } catch (...) {
                    HRESULT hr = winrt::to_hresult();
                    if (GlassDeviceLost(hr)) {
                        deviceLost = true;
                        break;
                    }
                    if (drawCap == job.capture) {
                        CaptureFailed(*job.capture, L"Drawing glass", hr);
                    }
                    if (job.brush->showFallback) job.brush->showFallback();
                }
            }
            if (anyMatAnimating) {
                SetTimerInterval(16);
            }
        }

        if (deviceLost) {
            Wh_Log(L"Liquid Glass: GPU device lost; falling back temporarily");
            for (auto& b : m_brushes) {
                if (b.showFallback) b.showFallback();
            }
            m_captures.clear();
            if constexpr (kIsTaskbarMod) m_wallpaperCache.clear();
            m_device = GlassDevice{};
        }
    }

private:
    ThreadController() = default;
    ~ThreadController() { Shutdown(); }

    void FallbackAllAndPause(UINT timerMs) {
        StopCapturesAndTimers();
        for (auto& b : m_brushes) {
            if (b.showFallback) {
                try {
                    b.showFallback();
                } catch (...) {
                }
            }
        }
        SyncExcludedWindows({}, false);
        if (timerMs > 0) {
            SetTimerInterval(timerMs);
        }
    }

    void StopCapturesAndTimers() {
        if constexpr (kIsTaskbarMod) {
            if (m_taskViewWasOpen) {
                m_taskViewWasOpen = false;
                g_taskViewOpen.store(false, std::memory_order_release);
            }
        }
        if (m_msgHwnd && m_timerInterval != 0) {
            KillTimer(m_msgHwnd, kGlassTimerId);
            m_timerInterval = 0;
        }
        m_captures.clear();
        if constexpr (kIsTaskbarMod) m_wallpaperCache.clear();
    }

    void SetTimerInterval(UINT ms) {
        if (!m_msgHwnd || !IsWindow(m_msgHwnd)) return;
        if (ms == 0) {
            if (m_timerInterval != 0) {
                KillTimer(m_msgHwnd, kGlassTimerId);
                m_timerInterval = 0;
            }
            return;
        }
        if (m_timerInterval != ms) {
            if (SetTimer(m_msgHwnd, kGlassTimerId, ms, nullptr)) {
                m_timerInterval = ms;
            }
        }
    }

    void EnsureDevice(HMONITOR monitor) {
        if (m_device.d2d) return;
        auto adapter = AdapterFor(monitor);
        winrt::check_hresult(D3D11CreateDevice(
            adapter.get(),
            adapter ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE,
            nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
            D3D11_SDK_VERSION, m_device.d3d.put(), nullptr,
            m_device.context.put()));
        using CreateD2D_t = HRESULT(WINAPI*)(
            IDXGIDevice*, const D2D1_CREATION_PROPERTIES*, ID2D1Device**);
        D2D1_CREATION_PROPERTIES props{D2D1_THREADING_MODE_MULTI_THREADED,
                                       D2D1_DEBUG_LEVEL_NONE,
                                       D2D1_DEVICE_CONTEXT_OPTIONS_NONE};
        winrt::check_hresult(
            LoadSystemFunction<CreateD2D_t>(L"d2d1.dll", "D2D1CreateDevice")(
                m_device.d3d.as<IDXGIDevice>().get(), &props,
                m_device.d2d.put()));
        winrt::com_ptr<ID2D1Factory> factory;
        m_device.d2d->GetFactory(factory.put());
        m_device.lock = factory.try_as<ID2D1Multithread>();
    }

    wuc::CompositionGraphicsDevice GraphicsDeviceFor(
        wuc::Compositor const& compositor) {
        for (auto& [c, dev] : m_device.graphics) {
            if (c == compositor) return dev;
        }
        wuc::CompositionGraphicsDevice dev{nullptr};
        winrt::check_hresult(
            compositor.as<ICompositorInterop>()->CreateGraphicsDevice(
                m_device.d2d.get(), winrt::put_abi(dev)));
        m_device.graphics.emplace_back(compositor, dev);
        return dev;
    }

    MonitorCapture* GetOrCreateCapture(HMONITOR monitor) {
        for (auto& c : m_captures) {
            if (c.monitor == monitor) return &c;
        }
        auto& c = m_captures.emplace_back();
        c.monitor = monitor;
        return &c;
    }

    void CaptureFailed(MonitorCapture& c, PCWSTR what, HRESULT hr) {
        c.worker.Stop();
        if constexpr (kOnDemandCapture) c.helper.Stop();
        c.frameTex = nullptr;
        if (IsContentionError(hr)) {
            c.contentionRetries++;
            ULONGLONG delay = std::min(
                kCaptureRetryMaxMs,
                kCaptureRetryBaseMs
                    << std::min(c.contentionRetries - 1, 2));
            c.retryAt = GetTickCount64() + delay;
            if (!std::exchange(c.loggedContention, true)) {
                Wh_Log(L"Liquid Glass: DXGI session busy (0x%08X), falling back "
                       L"to FrostyGlass and retrying",
                       hr);
            }
            return;
        }
        if (++c.failures >= kGlassMaxFailures) {
            c.unsupported = true;
            Wh_Log(L"Liquid Glass: %s failed (0x%08X) %d times; using "
                   L"FrostyGlass until settings change",
                   what, hr, c.failures);
            return;
        }
        Wh_Log(L"Liquid Glass: %s failed (0x%08X); retrying in %llu ms", what, hr,
               kCaptureRetryBaseMs * 2);
        c.failedUntil = c.retryAt = GetTickCount64() + kCaptureRetryBaseMs * 2;
    }

    bool StartCapture(MonitorCapture& c) {
        DWORD tid = GetCurrentThreadId();
        // Reuse an already-running in-process DXGI worker on this monitor!
        // Windows forbids two DuplicateOutput sessions per monitor in the same
        // process (e.g. explorer.exe hosting Taskbar + Alt+Tab + Task View +
        // Volume/Brightness Confirmator + Overflow + Flyouts on separate threads).
        {
            std::shared_ptr<CaptureWorker> existing;
            HANDLE shared = nullptr;
            {
                std::lock_guard guard(g_workersLock);
                auto it = g_activeWorkers.find(c.monitor);
                if (it != g_activeWorkers.end() && it->second &&
                    it->second->state.load() == CaptureWorker::Running &&
                    !it->second->stop.load() && it->second->sharedHandle) {
                    existing = it->second;
                    shared = it->second->sharedHandle;
                }
            }
            if (existing && shared) {
                winrt::com_ptr<ID3D11Texture2D> opened;
                HRESULT hr = m_device.d3d->OpenSharedResource(
                    shared, __uuidof(ID3D11Texture2D), opened.put_void());
                if (SUCCEEDED(hr) && opened) {
                    auto openedLock = opened.try_as<IDXGIKeyedMutex>();
                    if (openedLock) {
                        auto sub = std::make_shared<CaptureWorker::Subscriber>();
                        sub->notifyHwnd = m_msgHwnd;
                        sub->watchRect = existing->screen;
                        {
                            std::lock_guard wlock(existing->watchMutex);
                            existing->subs[tid] = sub;
                        }
                        existing->forceFullNext = true;
                        c.worker.Stop();
                        c.worker.worker = existing;
                        c.worker.sub = sub;
                        c.worker.ownerTid = tid;
                        c.worker.sharedTex = opened;
                        c.worker.sharedLock = openedLock;
                        c.screen = existing->screen;
                        c.refreshHz = existing->refreshHz;
                        c.contentionRetries = 0;
                        c.loggedContention = false;
                        c.loggedFailure = false;
                        return true;
                    }
                }
            }
        }

        winrt::com_ptr<IDXGIAdapter> adapter;
        winrt::check_hresult(
            m_device.d3d.as<IDXGIDevice>()->GetAdapter(adapter.put()));
        winrt::com_ptr<IDXGIOutput> output;
        for (UINT i = 0; SUCCEEDED(adapter->EnumOutputs(i, output.put()));
             i++, output = nullptr) {
            DXGI_OUTPUT_DESC desc{};
            if (FAILED(output->GetDesc(&desc)) || desc.Monitor != c.monitor) {
                continue;
            }
            auto w = std::make_shared<CaptureWorker>();
            w->monitor = c.monitor;
            auto sub = std::make_shared<CaptureWorker::Subscriber>();
            sub->notifyHwnd = m_msgHwnd;
            winrt::check_hresult(D3D11CreateDevice(
                adapter.get(), D3D_DRIVER_TYPE_UNKNOWN, nullptr,
                D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION,
                w->device.put(), nullptr, w->context.put()));

            bool hdr = IsHdrOutput(output);
            HRESULT hr = E_FAIL;
            if (hdr) {
                const DXGI_FORMAT hdrFormats[] = {
                    DXGI_FORMAT_R16G16B16A16_FLOAT};
                hr = DuplicateOutputIn(output, w->device.get(), hdrFormats,
                                       w->duplication);
            }
            if (FAILED(hr)) {
                w->duplication = nullptr;
                hr = output.as<IDXGIOutput1>()->DuplicateOutput(
                    w->device.get(), w->duplication.put());
            }
            if (FAILED(hr) && !hdr) {
                const DXGI_FORMAT sdrFormats[] = {
                    DXGI_FORMAT_B8G8R8A8_UNORM,
                    DXGI_FORMAT_R16G16B16A16_FLOAT};
                hr = DuplicateOutputIn(output, w->device.get(), sdrFormats,
                                       w->duplication);
            }
            if (FAILED(hr)) {
                if (IsContentionError(hr)) {
                    c.contentionRetries++;
                    if (!std::exchange(c.loggedContention, true)) {
                        Wh_Log(L"Liquid Glass: DXGI capture busy (0x%08X); "
                               L"using FrostyGlass while retrying",
                               hr);
                    }
                } else if (!std::exchange(c.loggedFailure, true)) {
                    Wh_Log(L"Liquid Glass: DuplicateOutput failed (0x%08X); "
                           L"using FrostyGlass for now",
                           hr);
                }
                return false;
            }
            c.contentionRetries = 0;
            c.loggedContention = false;
            c.loggedFailure = false;
            static std::atomic<bool> s_loggedStarted{false};
            if (!s_loggedStarted.exchange(true)) {
                Wh_Log(L"Liquid Glass: DXGI capture active (%ldx%ld, hdr=%d)",
                       desc.DesktopCoordinates.right -
                           desc.DesktopCoordinates.left,
                       desc.DesktopCoordinates.bottom -
                           desc.DesktopCoordinates.top,
                       hdr ? 1 : 0);
            }

            DXGI_OUTDUPL_DESC dupDesc{};
            w->duplication->GetDesc(&dupDesc);
            if (dupDesc.Rotation != DXGI_MODE_ROTATION_IDENTITY &&
                dupDesc.Rotation != DXGI_MODE_ROTATION_UNSPECIFIED) {
                Wh_Log(L"Liquid Glass: rotated screen detected; falling back to "
                       L"FrostyGlass");
                c.unsupported = true;
                return false;
            }

            c.screen = w->screen = desc.DesktopCoordinates;
            c.refreshHz = w->refreshHz = GetMonitorRefreshHz(c.monitor);
            sub->watchRect = desc.DesktopCoordinates;
            w->subs[tid] = sub;

            D3D11_TEXTURE2D_DESC texDesc{};
            texDesc.Width = static_cast<UINT>(c.screen.right - c.screen.left);
            texDesc.Height = static_cast<UINT>(c.screen.bottom - c.screen.top);
            texDesc.MipLevels = texDesc.ArraySize = 1;
            texDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            texDesc.SampleDesc = {1, 0};
            texDesc.Usage = D3D11_USAGE_DEFAULT;
            texDesc.BindFlags =
                D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
            texDesc.MiscFlags = D3D11_RESOURCE_MISC_SHARED_KEYEDMUTEX;
            winrt::check_hresult(
                w->device->CreateTexture2D(&texDesc, nullptr, w->sharedTex.put()));
            w->sharedLock = w->sharedTex.as<IDXGIKeyedMutex>();

            HANDLE shared = nullptr;
            winrt::check_hresult(
                w->sharedTex.as<IDXGIResource>()->GetSharedHandle(&shared));
            w->sharedHandle = shared;
            winrt::com_ptr<ID3D11Texture2D> opened;
            winrt::check_hresult(m_device.d3d->OpenSharedResource(
                shared, __uuidof(ID3D11Texture2D), opened.put_void()));
            auto openedLock = opened.as<IDXGIKeyedMutex>();

            {
                std::lock_guard guard(g_workersLock);
                if (g_unloading.load()) return false;
                HANDLE thread =
                    CreateThread(nullptr, 0, CaptureThreadProc, w.get(), 0, nullptr);
                if (!thread) winrt::throw_last_error();
                g_workers.emplace_back(w, thread);
                g_activeWorkers[c.monitor] = w;
            }
            c.worker.Stop();
            c.worker.worker = w;
            c.worker.sub = sub;
            c.worker.ownerTid = tid;
            c.worker.sharedTex = opened;
            c.worker.sharedLock = openedLock;
            return true;
        }
        c.unsupported = true;
        return false;
    }

    bool OpenHelperTextures(HelperHandle& h,
                            HANDLE texH0,
                            HANDLE texH1,
                            uint64_t gen,
                            RECT const& screen,
                            uint32_t refreshHz,
                            MonitorCapture& c) {
        auto closeHandles = [&]() {
            if (texH0) CloseHandle(texH0);
            if (texH1) CloseHandle(texH1);
        };
        if (!texH0 || !texH1) {
            closeHandles();
            return false;
        }
        auto dev1 = m_device.d3d.try_as<ID3D11Device1>();
        if (!dev1) {
            closeHandles();
            return false;
        }
        winrt::com_ptr<ID3D11Texture2D> t0, t1;
        HRESULT hr0 = dev1->OpenSharedResource1(
            texH0, __uuidof(ID3D11Texture2D), t0.put_void());
        HRESULT hr1 = dev1->OpenSharedResource1(
            texH1, __uuidof(ID3D11Texture2D), t1.put_void());
        closeHandles();
        if (FAILED(hr0) || FAILED(hr1) || !t0 || !t1) {
            return false;
        }
        auto l0 = t0.try_as<IDXGIKeyedMutex>();
        auto l1 = t1.try_as<IDXGIKeyedMutex>();
        if (!l0 || !l1) return false;
        h.slotTex = {t0, t1};
        h.slotLock = {l0, l1};
        h.texGen = gen;
        h.taken = 0;
        c.screen = screen;
        if (refreshHz >= 24) c.refreshHz = static_cast<int>(refreshHz);
        return true;
    }

    bool StartHelperCapture(MonitorCapture& c, RECT const& initialWatch) {
        auto& h = c.helper;
        h.Stop();
        uint32_t cid = helper_ipc::NextClientId();
        uint32_t fps = helper_ipc::CurrentTargetFps();
        uint32_t flags = helper_ipc::CurrentFlags();
        RECT initWatch = initialWatch;
        if (initWatch.right <= initWatch.left ||
            initWatch.bottom <= initWatch.top) {
            MONITORINFO mi{.cbSize = sizeof(mi)};
            if (GetMonitorInfoW(c.monitor, &mi)) {
                initWatch = mi.rcMonitor;
            }
        } else {
            initWatch.left -= 16;
            initWatch.top -= 16;
            initWatch.right += 16;
            initWatch.bottom += 16;
        }
        helper_ipc::Request req{};
        req.magic = helper_ipc::kProtoMagic;
        req.version = helper_ipc::kProtoVersion;
        req.cmd = helper_ipc::CMD_SUBSCRIBE;
        req.clientId = cid;
        req.monitor = static_cast<int64_t>(reinterpret_cast<uintptr_t>(c.monitor));
        req.watchRect = initWatch;
        req.wantEvent = 1;
        req.targetFps = fps;
        req.flags = flags;
        helper_ipc::Response resp{};
        if (!helper_ipc::Transact(req, resp)) {
            if (!std::exchange(h.loggedMissing, true)) {
                Wh_Log(L"Liquid Glass: LGCaptureHelper.exe not running; "
                       L"AppContainer host using FrostyGlass");
            }
            return false;
        }
        if (resp.status == helper_ipc::ST_UNSUPPORTED) {
            c.unsupported = true;
            return false;
        }
        HANDLE stH = reinterpret_cast<HANDLE>(static_cast<uintptr_t>(resp.remoteStateHandle));
        HANDLE evH = reinterpret_cast<HANDLE>(static_cast<uintptr_t>(resp.remoteEventHandle));
        HANDLE t0H = reinterpret_cast<HANDLE>(static_cast<uintptr_t>(resp.remoteTexHandle0));
        HANDLE t1H = reinterpret_cast<HANDLE>(static_cast<uintptr_t>(resp.remoteTexHandle1));
        if (!stH) {
            if (evH) CloseHandle(evH);
            if (t0H) CloseHandle(t0H);
            if (t1H) CloseHandle(t1H);
            return false;
        }
        auto* view = static_cast<helper_ipc::SharedState const*>(
            MapViewOfFile(stH, FILE_MAP_READ, 0, 0,
                          sizeof(helper_ipc::SharedState)));
        if (!view) {
            CloseHandle(stH);
            if (evH) CloseHandle(evH);
            if (t0H) CloseHandle(t0H);
            if (t1H) CloseHandle(t1H);
            return false;
        }
        h.active = true;
        h.clientId = cid;
        h.sessionId = resp.sessionId ? resp.sessionId
                                     : view->sessionId.load(std::memory_order_acquire);
        h.monitor = c.monitor;
        h.stateHandle = stH;
        h.state = view;
        h.eventHandle = evH;
        h.lastSentWatch = initWatch;
        h.hasSentWatch = true;
        h.lastSentFps = fps;
        h.lastSentFlags = flags;
        h.lastUpdateMs = GetTickCount64();
        h.badStatusSince = 0;
        h.loggedMissing = false;
        h.loggedError = false;
        if (resp.refreshHz >= 24) c.refreshHz = static_cast<int>(resp.refreshHz);
        if (resp.screen.right > resp.screen.left) c.screen = resp.screen;
        if (t0H && t1H && resp.texGeneration > 0) {
            OpenHelperTextures(h, t0H, t1H, resp.texGeneration, resp.screen,
                               resp.refreshHz, c);
        } else {
            if (t0H) CloseHandle(t0H);
            if (t1H) CloseHandle(t1H);
        }
        if (evH && m_msgHwnd) {
            h.wake = std::make_shared<helper_ipc::WakeCtx>();
            h.wake->notifyHwnd = m_msgHwnd;
            RegisterWaitForSingleObject(&h.waitHandle, evH,
                                        helper_ipc::NotifyCallback,
                                        h.wake.get(), INFINITE,
                                        WT_EXECUTEDEFAULT);
        }
        Wh_Log(L"Liquid Glass: connected to LGCaptureHelper (AppContainer)");
        return true;
    }

    void UpdateHelperWatchIfNeeded(MonitorCapture& c,
                                   RECT const& watch,
                                   ULONGLONG now) {
        auto& h = c.helper;
        if (!h.active) return;
        uint32_t fps = helper_ipc::CurrentTargetFps();
        uint32_t flags = helper_ipc::CurrentFlags();
        bool covered = h.hasSentWatch &&
                       helper_ipc::RectContains(h.lastSentWatch, watch);
        bool cfgChanged = (fps != h.lastSentFps) || (flags != h.lastSentFlags);
        bool heartbeatDue = (now - h.lastUpdateMs) >= 1000;
        if (covered && !cfgChanged && !heartbeatDue) return;

        // Expand slightly (+16 px) to absorb scroll/resize jitter without pipe calls.
        RECT sendRect = watch;
        if (!covered) {
            sendRect.left -= 16;
            sendRect.top -= 16;
            sendRect.right += 16;
            sendRect.bottom += 16;
        } else {
            sendRect = h.lastSentWatch;
        }
        helper_ipc::Request req{};
        req.magic = helper_ipc::kProtoMagic;
        req.version = helper_ipc::kProtoVersion;
        req.cmd = helper_ipc::CMD_UPDATE;
        req.clientId = h.clientId;
        req.monitor = static_cast<int64_t>(reinterpret_cast<uintptr_t>(c.monitor));
        req.watchRect = sendRect;
        req.targetFps = fps;
        req.flags = flags;
        helper_ipc::Response resp{};
        if (!helper_ipc::Transact(req, resp)) {
            h.Stop();
            c.retryAt = now + 1500;
            return;
        }
        // Session was recreated by helper (e.g. after idle/recovery) -> re-subscribe.
        if (resp.sessionId != 0 && h.sessionId != 0 &&
            resp.sessionId != h.sessionId) {
            Wh_Log(L"Liquid Glass: helper session refreshed; reconnecting");
            h.Stop();
            c.retryAt = now + 50;
            return;
        }
        if (resp.status == helper_ipc::ST_ERROR ||
            resp.status == helper_ipc::ST_BUSY ||
            resp.status == helper_ipc::ST_NO_MONITOR) {
            uint32_t stg = h.state ? h.state->lastStage.load(std::memory_order_relaxed) : 0;
            int32_t lhr = h.state ? h.state->lastHr.load(std::memory_order_relaxed) : 0;
            if (!std::exchange(h.loggedError, true)) {
                Wh_Log(L"Liquid Glass: helper status=%u stage=%u hr=0x%08X; reconnecting",
                       resp.status, stg, static_cast<unsigned>(lhr));
            }
            h.Stop();
            c.retryAt = now + 400;
            return;
        }
        h.lastSentWatch = sendRect;
        h.hasSentWatch = true;
        h.lastSentFps = fps;
        h.lastSentFlags = flags;
        h.lastUpdateMs = now;
    }

    bool TakeHelperFrame(MonitorCapture& c) {
        auto& h = c.helper;
        if (h.wake) h.wake->framePosted.store(false, std::memory_order_release);
        if (!h.active || !h.state) return false;
        uint32_t st = h.state->status.load(std::memory_order_acquire);
        if (st == helper_ipc::ST_UNSUPPORTED) {
            c.unsupported = true;
            h.Stop();
            return false;
        }
        ULONGLONG hb = h.state->heartbeatMs.load(std::memory_order_relaxed);
        ULONGLONG now = GetTickCount64();
        if (hb != 0 && now > hb + 3500 && st != helper_ipc::ST_PAUSED_ENV) {
            Wh_Log(L"Liquid Glass: helper heartbeat stale; reconnecting");
            h.Stop();
            c.retryAt = now + 350;
            return false;
        }
        if (st == helper_ipc::ST_PAUSED_ENV) {
            h.badStatusSince = 0;
            return false;
        }
        if (st == helper_ipc::ST_BUSY || st == helper_ipc::ST_ERROR ||
            st == helper_ipc::ST_NO_MONITOR) {
            if (!h.badStatusSince) h.badStatusSince = now;
            if (now - h.badStatusSince >= 600) {
                uint32_t stg = h.state->lastStage.load(std::memory_order_relaxed);
                int32_t lhr = h.state->lastHr.load(std::memory_order_relaxed);
                if (!std::exchange(h.loggedError, true)) {
                    Wh_Log(L"Liquid Glass: helper error status=%u stage=%u hr=0x%08X; reconnecting",
                           st, stg, static_cast<unsigned>(lhr));
                }
                h.Stop();
                c.retryAt = now + 350;
            }
            return false;
        }
        h.badStatusSince = 0;
        h.loggedError = false;
        uint64_t gen = h.state->texGeneration.load(std::memory_order_acquire);
        if (gen == 0) return false;
        if (gen != h.texGen || !h.slotTex[0] || !h.slotTex[1]) {
            helper_ipc::Request req{};
            req.magic = helper_ipc::kProtoMagic;
            req.version = helper_ipc::kProtoVersion;
            req.cmd = helper_ipc::CMD_GET_TEXTURES;
            req.clientId = h.clientId;
            req.monitor = static_cast<int64_t>(reinterpret_cast<uintptr_t>(c.monitor));
            helper_ipc::Response resp{};
            if (!helper_ipc::Transact(req, resp)) {
                h.Stop();
                c.retryAt = now + 1500;
                return false;
            }
            HANDLE t0 = reinterpret_cast<HANDLE>(static_cast<uintptr_t>(resp.remoteTexHandle0));
            HANDLE t1 = reinterpret_cast<HANDLE>(static_cast<uintptr_t>(resp.remoteTexHandle1));
            if (!OpenHelperTextures(h, t0, t1, resp.texGeneration, resp.screen,
                                    resp.refreshHz, c)) {
                return false;
            }
        }
        uint64_t seq = h.state->seq.load(std::memory_order_acquire);
        if (seq == 0 || seq == h.taken) return false;
        uint32_t slot = h.state->activeSlot.load(std::memory_order_acquire) & 1u;
        if (!h.slotTex[slot] || !h.slotLock[slot]) return false;

        RECT filled{h.state->filledLeft[slot], h.state->filledTop[slot],
                    h.state->filledRight[slot], h.state->filledBottom[slot]};
        RECT copyRect{};
        RECT watch = h.hasSentWatch ? h.lastSentWatch : c.screen;
        if (!IntersectRect(&copyRect, &watch, &filled) ||
            !IntersectRect(&copyRect, &copyRect, &c.screen) ||
            copyRect.right <= copyRect.left ||
            copyRect.bottom <= copyRect.top) {
            return false;
        }

        D3D11_TEXTURE2D_DESC desc{}, have{};
        h.slotTex[slot]->GetDesc(&desc);
        if (c.frameTex) c.frameTex->GetDesc(&have);
        winrt::com_ptr<ID3D11Texture2D> target = c.frameTex;
        if (!target || have.Width != desc.Width || have.Height != desc.Height ||
            have.Format != desc.Format) {
            desc.BindFlags = desc.CPUAccessFlags = desc.MiscFlags = 0;
            target = nullptr;
            winrt::check_hresult(
                m_device.d3d->CreateTexture2D(&desc, nullptr, target.put()));
        }

        {
            GlassLock lock(m_device.lock.get());
            if (h.slotLock[slot]->AcquireSync(0, 0) != S_OK) return false;
            D3D11_BOX box{
                static_cast<UINT>(copyRect.left - c.screen.left),
                static_cast<UINT>(copyRect.top - c.screen.top),
                0,
                static_cast<UINT>(copyRect.right - c.screen.left),
                static_cast<UINT>(copyRect.bottom - c.screen.top),
                1};
            m_device.context->CopySubresourceRegion(
                target.get(), 0,
                static_cast<UINT>(copyRect.left - c.screen.left),
                static_cast<UINT>(copyRect.top - c.screen.top), 0,
                h.slotTex[slot].get(), 0, &box);
            h.slotLock[slot]->ReleaseSync(0);
        }
        c.frameTex = target;
        c.frameNumber++;
        h.taken = seq;
        if (h.wake) h.wake->framePosted.store(false, std::memory_order_release);
        return true;
    }

    bool CheckVirtualDesktopChanged(ULONGLONG now) {
        if constexpr (!kIsTaskbarMod) return false;
        if (now - m_vdLastPollMs < 32) return false;
        m_vdLastPollMs = now;
        if (!m_vdKey) {
            if (RegOpenKeyExW(
                    HKEY_CURRENT_USER,
                    L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops",
                    0, KEY_QUERY_VALUE, &m_vdKey) != ERROR_SUCCESS) {
                m_vdKey = nullptr;
                return false;
            }
        }
        GUID cur{};
        DWORD sz = sizeof(cur);
        DWORD type = 0;
        if (RegQueryValueExW(m_vdKey, L"CurrentVirtualDesktop", nullptr, &type,
                             reinterpret_cast<LPBYTE>(&cur),
                             &sz) != ERROR_SUCCESS ||
            type != REG_BINARY || sz != sizeof(cur)) {
            return false;
        }
        if (!m_vdHasGuid) {
            m_vdLastGuid = cur;
            m_vdHasGuid = true;
            return false;
        }
        if (memcmp(&cur, &m_vdLastGuid, sizeof(GUID)) != 0) {
            m_vdLastGuid = cur;
            return true;
        }
        return false;
    }

    bool TakeFrame(MonitorCapture& c) {
        if constexpr (kOnDemandCapture) {
            if (c.helper) return TakeHelperFrame(c);
        }
        auto& t = c.worker;
        if (!t) return false;
        auto& w = *t.worker;
        switch (w.state.load()) {
            case CaptureWorker::Lost:
                t.Stop();
                if constexpr (kIsTaskbarMod) {
                    // During virtual desktop switch, show default Frosty blur
                    // cleanly instead of black.
                    m_desktopSwitchUntilMs = GetTickCount64() + 650;
                }
                c.retryAt = GetTickCount64() + 500;
                return false;
            case CaptureWorker::Contended: {
                HRESULT hr = w.error.load();
                CaptureFailed(c, L"DXGI capture",
                              FAILED(hr) ? hr : DXGI_ERROR_NOT_CURRENTLY_AVAILABLE);
                return false;
            }
            case CaptureWorker::Failed: {
                HRESULT hr = w.error.load();
                CaptureFailed(c, L"Capturing screen", FAILED(hr) ? hr : E_FAIL);
                return false;
            }
            default:
                break;
        }
        uint64_t copied = w.copied.load();
        if (copied == t.taken) return false;

        D3D11_TEXTURE2D_DESC desc{}, have{};
        t.sharedTex->GetDesc(&desc);
        if (c.frameTex) c.frameTex->GetDesc(&have);
        winrt::com_ptr<ID3D11Texture2D> target = c.frameTex;
        bool needFullCopy = !target || have.Width != desc.Width ||
                            have.Height != desc.Height ||
                            have.Format != desc.Format;
        if (needFullCopy) {
            desc.BindFlags = desc.CPUAccessFlags = desc.MiscFlags = 0;
            target = nullptr;
            winrt::check_hresult(
                m_device.d3d->CreateTexture2D(&desc, nullptr, target.put()));
        }
        RECT watch{};
        {
            std::lock_guard lock(w.watchMutex);
            watch = t.sub->watchRect;
        }
        RECT copyRect{};
        bool useSubrect = !needFullCopy &&
                          IntersectRect(&copyRect, &watch, &c.screen) &&
                          copyRect.right > copyRect.left &&
                          copyRect.bottom > copyRect.top;
        {
            GlassLock lock(m_device.lock.get());
            if (t.sharedLock->AcquireSync(0, 0) != S_OK) return false;
            if (useSubrect) {
                D3D11_BOX box{
                    static_cast<UINT>(copyRect.left - c.screen.left),
                    static_cast<UINT>(copyRect.top - c.screen.top),
                    0,
                    static_cast<UINT>(copyRect.right - c.screen.left),
                    static_cast<UINT>(copyRect.bottom - c.screen.top),
                    1};
                m_device.context->CopySubresourceRegion(
                    target.get(), 0,
                    static_cast<UINT>(copyRect.left - c.screen.left),
                    static_cast<UINT>(copyRect.top - c.screen.top), 0,
                    t.sharedTex.get(), 0, &box);
            } else {
                m_device.context->CopyResource(target.get(), t.sharedTex.get());
            }
            t.sharedLock->ReleaseSync(0);
        }
        c.frameTex = target;
        c.frameNumber++;
        t.taken = copied;
        t.sub->framePosted = false;
        return true;
    }

    bool DrawGlass(ElementSurface& s,
                   wuc::Compositor const& compositor,
                   BrushConfig const& cfg,
                   float x,
                   float y,
                   float w,
                   float h,
                   float k,
                   CornerRadii const& radii,
                   MonitorCapture& c) {
        if (!c.frameTex || w <= 0.0f || h <= 0.0f) return false;

        // Apple-style Liquid Glass materialize animation: optical distortion,
        // blur, tint, and specular rim bloom smoothly from container edges.
        if (!s.shown) {
            s.matStart = std::chrono::steady_clock::now();
            s.matActive = true;
            s.matStep = 0;
        }
        float mat = 1.0f;
        float edgeMat = 1.0f;
        if (s.matActive) {
            double elMs = std::chrono::duration<double, std::milli>(
                              std::chrono::steady_clock::now() - s.matStart)
                              .count();
            float rawP = static_cast<float>(std::clamp(elMs / 240.0, 0.0, 1.0));
            mat = 1.0f - std::pow(1.0f - rawP, 3.0f);
            float ep = std::clamp((rawP - 0.08f) / 0.92f, 0.0f, 1.0f);
            edgeMat = ep * ep * (3.0f - 2.0f * ep);
            s.matStep = static_cast<int>(std::lround(rawP * 100.0f));
            if (rawP >= 1.0f) {
                s.matActive = false;
                mat = 1.0f;
                edgeMat = 1.0f;
                s.matStep = 100;
            }
        }
        float effBlurDip = cfg.blurDip * mat;
        float effTintOp = cfg.tintOpacity * mat;
        float effRimGlow = cfg.rimGlow * edgeMat;
        float effBorderOp = cfg.borderOpacity * edgeMat;
        float effEdgeSat = cfg.edgeSaturation * edgeMat;
        float effEdgeBright = cfg.edgeBrightness * edgeMat;
        float effMacTop = cfg.macTopGlowOpacity * edgeMat;
        float effMacBottom = cfg.macBottomGlowOpacity * edgeMat;
        float effMacSide = cfg.macSideGlowOpacity * edgeMat;

        uint32_t macColorPack = cfg.macGlowColor
                                      ? (0x01000000u |
                                         (static_cast<uint32_t>(cfg.macGlowColor->r) << 16) |
                                         (static_cast<uint32_t>(cfg.macGlowColor->g) << 8) |
                                         static_cast<uint32_t>(cfg.macGlowColor->b))
                                      : 0u;
        std::array<float, 18> state{
            x,
            y,
            w,
            h,
            radii.tl,
            radii.tr,
            radii.br,
            radii.bl,
            effBlurDip,
            effTintOp,
            effRimGlow,
            static_cast<float>((static_cast<uint32_t>(cfg.brightnessLimit) << 24) |
                               (static_cast<uint32_t>(cfg.tintColor.R) << 16) |
                               (static_cast<uint32_t>(cfg.tintColor.G) << 8) |
                               static_cast<uint32_t>(cfg.tintColor.B)),
            static_cast<float>((static_cast<uint32_t>(cfg.borderStyle) << 16) |
                               static_cast<uint32_t>(std::lround(effBorderOp * 100.0f))),
            effMacTop * 1000.0f + effMacBottom,
            effMacSide * 1000.0f + cfg.macGlowSize,
            static_cast<float>(macColorPack),
            effEdgeSat,
            effEdgeBright};
        if (!s.dirty && s.shown && !s.matActive && state == s.drawState &&
            s.drawnFrame == c.frameNumber && s.surfaceBrush) {
            return true;
        }

        int pad = static_cast<int>(std::ceil(3.0f * cfg.blurDip * k));
        LONG left = static_cast<LONG>(std::floor(x));
        LONG top = static_cast<LONG>(std::floor(y));
        float fx = x - left;
        float fy = y - top;
        SIZE size{std::max(1L, static_cast<LONG>(std::ceil(w))),
                  std::max(1L, static_cast<LONG>(std::ceil(h)))};
        SIZE area{size.cx + 1 + 2 * pad, size.cy + 1 + 2 * pad};
        RECT around{left - pad, top - pad, left - pad + area.cx,
                    top - pad + area.cy};
        RECT valid{};
        if (!IntersectRect(&valid, &around, &c.screen)) return false;

        D3D11_TEXTURE2D_DESC srcDesc{}, have{};
        c.frameTex->GetDesc(&srcDesc);
        if (s.behind) s.behind->GetDesc(&have);
        if (!s.behind || have.Format != srcDesc.Format ||
            static_cast<LONG>(have.Width) < area.cx ||
            static_cast<LONG>(have.Height) < area.cy) {
            D3D11_TEXTURE2D_DESC desc{};
            desc.Width = static_cast<UINT>(RoundUp(area.cx, 128));
            desc.Height = static_cast<UINT>(RoundUp(area.cy, 64));
            desc.MipLevels = desc.ArraySize = 1;
            desc.Format = srcDesc.Format;
            desc.SampleDesc.Count = 1;
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            s.behind = nullptr;
            s.behindBitmap = nullptr;
            winrt::check_hresult(
                m_device.d3d->CreateTexture2D(&desc, nullptr, s.behind.put()));
        }
        {
            GlassLock lock(m_device.lock.get());
            D3D11_BOX box{static_cast<UINT>(valid.left - c.screen.left),
                          static_cast<UINT>(valid.top - c.screen.top),
                          0,
                          static_cast<UINT>(valid.right - c.screen.left),
                          static_cast<UINT>(valid.bottom - c.screen.top),
                          1};
            m_device.context->CopySubresourceRegion(
                s.behind.get(), 0, static_cast<UINT>(valid.left - around.left),
                static_cast<UINT>(valid.top - around.top), 0, c.frameTex.get(),
                0, &box);
        }
        OffsetRect(&valid, -around.left, -around.top);

        if (!s.surface) {
            auto dev = GraphicsDeviceFor(compositor);
            s.surface = dev.CreateDrawingSurface(
                {static_cast<float>(size.cx), static_cast<float>(size.cy)},
                winrt::Windows::Graphics::DirectX::DirectXPixelFormat::
                    B8G8R8A8UIntNormalized,
                winrt::Windows::Graphics::DirectX::DirectXAlphaMode::
                    Premultiplied);
            s.surfaceSize = size;
            s.surfaceBrush = compositor.CreateSurfaceBrush(s.surface);
            s.surfaceBrush.Stretch(wuc::CompositionStretch::Fill);
        } else if (size.cx != s.surfaceSize.cx || size.cy != s.surfaceSize.cy) {
            winrt::check_hresult(
                s.surface.as<IDrawingSurfaceInterop>()->Resize(size));
            s.surfaceSize = size;
        }

        auto interop = s.surface.as<IDrawingSurfaceInterop>();
        winrt::com_ptr<ID2D1DeviceContext> ctx;
        POINT offset{};
        winrt::check_hresult(interop->BeginDraw(
            nullptr, __uuidof(ID2D1DeviceContext), ctx.put_void(), &offset));
        try {
            ctx->SetDpi(96.0f, 96.0f);
            if (!s.behindBitmap) {
                D2D1_BITMAP_PROPERTIES1 props{
                    {srcDesc.Format, D2D1_ALPHA_MODE_IGNORE},
                    96.0f,
                    96.0f,
                    D2D1_BITMAP_OPTIONS_NONE,
                    nullptr};
                winrt::check_hresult(ctx->CreateBitmapFromDxgiSurface(
                    s.behind.as<IDXGISurface>().get(), &props,
                    s.behindBitmap.put()));
            }

            std::array<float, 13> mapKey{
                static_cast<float>(area.cx),
                static_cast<float>(area.cy),
                pad + fx,
                pad + fy,
                w,
                h,
                radii.tl,
                radii.tr,
                radii.br,
                radii.bl,
                static_cast<float>(cfg.edgeStyle),
                cfg.edgeDepth,
                cfg.refractionStrength};
            bool mapRebuilt = !s.map || mapKey != s.mapFor || !s.edgeMask ||
                              s.edgeMaskSize.cx != size.cx ||
                              s.edgeMaskSize.cy != size.cy;
            if (mapRebuilt) {
                s.mapScale = BuildGlassMap(
                    s.mapPixels, area.cx, area.cy, pad + fx, pad + fy, w, h,
                    radii, k, cfg.edgeStyle, cfg.edgeDepth,
                    cfg.refractionStrength, &s.edgeMaskPixels,
                    static_cast<int>(size.cx), static_cast<int>(size.cy));
                if (!s.map || s.mapCapacity.cx < area.cx ||
                    s.mapCapacity.cy < area.cy) {
                    s.map = nullptr;
                    s.mapCapacity = {RoundUp(area.cx, 128),
                                     RoundUp(area.cy, 64)};
                    D2D1_BITMAP_PROPERTIES1 props{
                        {DXGI_FORMAT_R32G32B32A32_FLOAT,
                         D2D1_ALPHA_MODE_PREMULTIPLIED},
                        96.0f,
                        96.0f,
                        D2D1_BITMAP_OPTIONS_NONE,
                        nullptr};
                    winrt::check_hresult(ctx->CreateBitmap(
                        D2D1_SIZE_U{static_cast<UINT32>(s.mapCapacity.cx),
                                    static_cast<UINT32>(s.mapCapacity.cy)},
                        nullptr, 0, &props, s.map.put()));
                }
                D2D1_RECT_U rect{0, 0, static_cast<UINT32>(area.cx),
                                 static_cast<UINT32>(area.cy)};
                winrt::check_hresult(s.map->CopyFromMemory(
                    &rect, s.mapPixels.data(),
                    static_cast<UINT32>(area.cx) * 16));

                if (!s.edgeMask || s.edgeMaskSize.cx != size.cx ||
                    s.edgeMaskSize.cy != size.cy) {
                    s.edgeMaskBrush = nullptr;
                    s.edgeMask = nullptr;
                    D2D1_BITMAP_PROPERTIES1 mProps{
                        {DXGI_FORMAT_A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED},
                        96.0f,
                        96.0f,
                        D2D1_BITMAP_OPTIONS_NONE,
                        nullptr};
                    if (SUCCEEDED(ctx->CreateBitmap(
                            D2D1_SIZE_U{static_cast<UINT32>(size.cx),
                                        static_cast<UINT32>(size.cy)},
                            s.edgeMaskPixels.data(),
                            static_cast<UINT32>(size.cx), &mProps,
                            s.edgeMask.put()))) {
                        s.edgeMaskSize = size;
                        D2D1_BITMAP_BRUSH_PROPERTIES bProps{
                            D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP,
                            D2D1_BITMAP_INTERPOLATION_MODE_LINEAR};
                        ctx->CreateBitmapBrush(s.edgeMask.get(), &bProps,
                                               nullptr, s.edgeMaskBrush.put());
                    }
                } else {
                    D2D1_RECT_U mRect{0, 0, static_cast<UINT32>(size.cx),
                                      static_cast<UINT32>(size.cy)};
                    s.edgeMask->CopyFromMemory(&mRect, s.edgeMaskPixels.data(),
                                               static_cast<UINT32>(size.cx));
                }
                s.mapFor = mapKey;
            }

            std::vector<winrt::com_ptr<ID2D1Effect>> keep;
            keep.reserve(10);

            auto& crop = keep.emplace_back(
                CreateGlassEffect(ctx.get(), kCropId, s.behindBitmap.get()));
            struct {
                float left, top, right, bottom;
            } cropRect{static_cast<float>(valid.left),
                       static_cast<float>(valid.top),
                       static_cast<float>(valid.right),
                       static_cast<float>(valid.bottom)};
            SetEffectValue(crop.get(), 0, cropRect);
            SetEffectValue(crop.get(), 1, static_cast<UINT32>(1));
            auto& border = keep.emplace_back(CreateGlassEffect(
                ctx.get(), kBorderId, EffectOutput(crop.get()).get()));

            auto& displace = keep.emplace_back(CreateGlassEffect(
                ctx.get(), kDisplacementMapId, EffectOutput(border.get()).get()));
            SetEffectValue(displace.get(), kEffectPrecision, k32BitFloat);
            displace->SetInput(1, s.map.get(), TRUE);
            SetEffectValue(displace.get(), 0, s.mapScale * mat);
            SetEffectValue(displace.get(), 1, static_cast<UINT32>(0));
            SetEffectValue(displace.get(), 2, static_cast<UINT32>(1));
            auto glass = EffectOutput(displace.get());

            float deviation = effBlurDip * k;
            if (deviation > 0.0f) {
                auto& blur = keep.emplace_back(CreateGlassEffect(
                    ctx.get(), kGaussianBlurId, glass.get()));
                SetEffectValue(blur.get(), 0, deviation);
                SetEffectValue(blur.get(), 2, static_cast<UINT32>(1));
                glass = EffectOutput(blur.get());
            }

            if (cfg.brightnessLimit < 100) {
                float ceiling = std::max(cfg.brightnessLimit / 100.0f, 0.01f);
                glass = ColorScale(ctx.get(), glass.get(), 1.0f / ceiling, 0.0f,
                                   true, keep);
                glass = ColorScale(ctx.get(), glass.get(), ceiling, 0.0f, false,
                                   keep);
            }

            D2D1_MATRIX_3X2_F atSurface = D2DTranslation(
                static_cast<float>(offset.x), static_cast<float>(offset.y));
            ctx->SetTransform(&atSurface);
            D2D1_RECT_F bounds{0.0f, 0.0f, static_cast<float>(size.cx),
                               static_cast<float>(size.cy)};
            ctx->PushAxisAlignedClip(&bounds, D2D1_ANTIALIAS_MODE_ALIASED);
            struct PopClip {
                ID2D1DeviceContext* c;
                ~PopClip() { c->PopAxisAlignedClip(); }
            } popClip{ctx.get()};

            D2D1_RECT_F source{pad + fx, pad + fy, pad + fx + size.cx,
                               pad + fy + size.cy};
            ctx->DrawImage(glass.get(), nullptr, &source,
                           D2D1_INTERPOLATION_MODE_LINEAR,
                           D2D1_COMPOSITE_MODE_SOURCE_COPY);

            // Optical rim reflection boost: increase saturation & brightness
            // strictly inside the distorted edge zone using the cached A8 rim mask.
            if (s.edgeMaskBrush &&
                (effEdgeSat > 0.001f || effEdgeBright > 0.001f)) {
                auto edgeImg = glass;
                if (effEdgeSat > 0.001f) {
                    auto& sat = keep.emplace_back(
                        CreateGlassEffect(ctx.get(), kSaturationId, edgeImg.get()));
                    SetEffectValue(sat.get(), 0,
                                   std::clamp(1.0f + effEdgeSat, 0.0f, 3.0f));
                    edgeImg = EffectOutput(sat.get());
                }
                if (effEdgeBright > 0.001f) {
                    float gain = 1.0f + effEdgeBright;
                    auto& mat = keep.emplace_back(
                        CreateGlassEffect(ctx.get(), kColorMatrixId, edgeImg.get()));
                    D2D1_MATRIX_5X4_F m{
                        gain, 0,    0,    0,
                        0,    gain, 0,    0,
                        0,    0,    gain, 0,
                        0,    0,    0,    1,
                        0,    0,    0,    0};
                    SetEffectValue(mat.get(), 0, m);
                    SetEffectValue(mat.get(), 2, static_cast<UINT32>(1));  // clamp output
                    edgeImg = EffectOutput(mat.get());
                }
                D2D1_LAYER_PARAMETERS1 edgeLayer = D2D1::LayerParameters1(
                    bounds, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                    D2D1::IdentityMatrix(), 1.0f, s.edgeMaskBrush.get(),
                    D2D1_LAYER_OPTIONS1_NONE);
                ctx->PushLayer(&edgeLayer, nullptr);
                ctx->DrawImage(edgeImg.get(), nullptr, &source,
                               D2D1_INTERPOLATION_MODE_LINEAR,
                               D2D1_COMPOSITE_MODE_SOURCE_OVER);
                ctx->PopLayer();
            }

            // Theme tint overlay
            if (effTintOp > 0.001f) {
                D2D1_COLOR_F tint{cfg.tintColor.R / 255.0f,
                                  cfg.tintColor.G / 255.0f,
                                  cfg.tintColor.B / 255.0f,
                                  std::clamp(effTintOp, 0.0f, 1.0f)};
                winrt::com_ptr<ID2D1SolidColorBrush> tintBrush;
                if (SUCCEEDED(ctx->CreateSolidColorBrush(tint, tintBrush.put()))) {
                    ctx->FillRectangle(bounds, tintBrush.get());
                }
            }

            // MacOS Style border: directional inner glows following rounded corners
            // + subtle specular inner bevel line (inspired by DrawMacBorder in macos-style-dock)
            if (cfg.borderStyle == BorderStyle::Mac && size.cx > 4 && size.cy > 4) {
                float maxR = std::min(static_cast<float>(size.cx),
                                      static_cast<float>(size.cy)) *
                             0.5f;
                float avgR = std::clamp(
                    (radii.tl + radii.tr + radii.br + radii.bl) * 0.25f, 0.0f,
                    maxR);
                RgbColor baseRgb{cfg.tintColor.R, cfg.tintColor.G,
                                 cfg.tintColor.B};
                float baseL = ColorLightness(baseRgb);
                RgbColor lighter = ShiftColorLightness(baseRgb, 0.70f);
                RgbColor darker = ShiftColorLightness(baseRgb, -0.70f);
                RgbColor glowRgb = cfg.macGlowColor.value_or(lighter);
                bool glowIsLight = ColorLightness(glowRgb) >= baseL;

                float reach = std::min(
                    static_cast<float>(size.cy) * cfg.macGlowSize, 28.0f * k);
                if (reach > 1.0f &&
                    (cfg.macTopGlowOpacity > 0.001f ||
                     cfg.macBottomGlowOpacity > 0.001f ||
                     cfg.macSideGlowOpacity > 0.001f)) {
                    winrt::com_ptr<ID2D1Factory> factory;
                    ctx->GetFactory(factory.put());
                    winrt::com_ptr<ID2D1RoundedRectangleGeometry> maskGeom;
                    D2D1_ROUNDED_RECT maskRR{bounds, avgR, avgR};
                    bool pushedLayer = false;
                    if (factory &&
                        SUCCEEDED(factory->CreateRoundedRectangleGeometry(
                            &maskRR, maskGeom.put()))) {
                        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(
                            bounds, maskGeom.get(),
                            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                            D2D1::IdentityMatrix(), 1.0f, nullptr,
                            D2D1_LAYER_OPTIONS1_NONE);
                        ctx->PushLayer(&lp, nullptr);
                        pushedLayer = true;
                    }
                    auto drawSideGlow = [&](D2D1_RECT_F rect,
                                            D2D1_POINT_2F p0,
                                            D2D1_POINT_2F p1,
                                            float opacity) {
                        if (opacity <= 0.001f) return;
                        float a = std::clamp(opacity, 0.0f, 1.0f);
                        D2D1_GRADIENT_STOP stops[3] = {
                            {0.0f, D2D1::ColorF(glowRgb.r / 255.0f,
                                                glowRgb.g / 255.0f,
                                                glowRgb.b / 255.0f, a)},
                            {0.40f, D2D1::ColorF(glowRgb.r / 255.0f,
                                                 glowRgb.g / 255.0f,
                                                 glowRgb.b / 255.0f, a * 0.35f)},
                            {1.0f, D2D1::ColorF(glowRgb.r / 255.0f,
                                                glowRgb.g / 255.0f,
                                                glowRgb.b / 255.0f, 0.0f)},
                        };
                        winrt::com_ptr<ID2D1GradientStopCollection> sc;
                        winrt::com_ptr<ID2D1LinearGradientBrush> gb;
                        if (SUCCEEDED(ctx->CreateGradientStopCollection(
                                stops, ARRAYSIZE(stops), sc.put())) &&
                            SUCCEEDED(ctx->CreateLinearGradientBrush(
                                D2D1::LinearGradientBrushProperties(p0, p1),
                                sc.get(), gb.put()))) {
                            ctx->FillRectangle(rect, gb.get());
                        }
                    };
                    float fw = static_cast<float>(size.cx);
                    float fh = static_cast<float>(size.cy);
                    float rV = std::min(reach, fh * 0.5f);
                    float rH = std::min(reach, fw * 0.5f);
                    drawSideGlow({0.0f, 0.0f, fw, rV}, {0.0f, 0.0f},
                                 {0.0f, rV}, effMacTop);
                    drawSideGlow({0.0f, fh - rV, fw, fh}, {0.0f, fh},
                                 {0.0f, fh - rV}, effMacBottom);
                    drawSideGlow({0.0f, 0.0f, rH, fh}, {0.0f, 0.0f},
                                 {rH, 0.0f}, effMacSide);
                    drawSideGlow({fw - rH, 0.0f, fw, fh}, {fw, 0.0f},
                                 {fw - rH, 0.0f}, effMacSide);
                    if (pushedLayer) {
                        ctx->PopLayer();
                    }
                }

                // Thin specular bevel line along the rounded edge (matches macOS Dock)
                if (effBorderOp > 0.001f) {
                    float t = std::clamp(effTintOp / 0.30f, 0.0f, 1.0f);
                    float macLineA = (0.20f + 0.45f * t) * effBorderOp;
                    float strokeW = std::max(1.0f, 1.0f * k);
                    float inset = strokeW * 0.5f;
                    D2D1_ROUNDED_RECT rr{
                        {inset, inset, static_cast<float>(size.cx) - inset,
                         static_cast<float>(size.cy) - inset},
                        std::max(0.0f, avgR - inset),
                        std::max(0.0f, avgR - inset)};
                    RgbColor edgeCol = glowIsLight ? lighter : darker;
                    D2D1_GRADIENT_STOP stops[3] = {
                        {0.0f, D2D1::ColorF(edgeCol.r / 255.0f,
                                            edgeCol.g / 255.0f,
                                            edgeCol.b / 255.0f,
                                            macLineA * (glowIsLight ? 0.85f : 0.65f))},
                        {0.50f, D2D1::ColorF(edgeCol.r / 255.0f,
                                             edgeCol.g / 255.0f,
                                             edgeCol.b / 255.0f,
                                             macLineA * 0.25f)},
                        {1.0f, D2D1::ColorF(edgeCol.r / 255.0f,
                                            edgeCol.g / 255.0f,
                                            edgeCol.b / 255.0f,
                                            macLineA * (glowIsLight ? 0.60f : 0.50f))},
                    };
                    winrt::com_ptr<ID2D1GradientStopCollection> stopCol;
                    winrt::com_ptr<ID2D1LinearGradientBrush> bevelBrush;
                    if (SUCCEEDED(ctx->CreateGradientStopCollection(
                            stops, ARRAYSIZE(stops), stopCol.put())) &&
                        SUCCEEDED(ctx->CreateLinearGradientBrush(
                            D2D1::LinearGradientBrushProperties(
                                D2D1::Point2F(0.0f, 0.0f),
                                D2D1::Point2F(0.0f, static_cast<float>(size.cy))),
                            stopCol.get(), bevelBrush.put()))) {
                        ctx->DrawRoundedRectangle(rr, bevelBrush.get(), strokeW);
                    }
                }
            }

            // Subtle specular rim glow along the inner rounded edge
            if (cfg.borderStyle != BorderStyle::None &&
                effRimGlow > 0.001f && size.cx > 4 && size.cy > 4) {
                float strokeW = std::max(1.0f, 1.25f * k);
                float inset = strokeW * 0.5f;
                float avgR =
                    (radii.tl + radii.tr + radii.br + radii.bl) * 0.25f;
                D2D1_ROUNDED_RECT rr{
                    {inset, inset, static_cast<float>(size.cx) - inset,
                     static_cast<float>(size.cy) - inset},
                    avgR, avgR};
                float a = std::clamp(effRimGlow, 0.0f, 1.0f);
                D2D1_GRADIENT_STOP stops[3] = {
                    {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.55f * a)},
                    {0.45f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.12f * a)},
                    {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.35f * a)},
                };
                winrt::com_ptr<ID2D1GradientStopCollection> stopCol;
                winrt::com_ptr<ID2D1LinearGradientBrush> rimBrush;
                if (SUCCEEDED(ctx->CreateGradientStopCollection(
                        stops, ARRAYSIZE(stops), stopCol.put())) &&
                    SUCCEEDED(ctx->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties(
                            D2D1::Point2F(0.0f, 0.0f),
                            D2D1::Point2F(0.0f, static_cast<float>(size.cy))),
                        stopCol.get(), rimBrush.put()))) {
                    ctx->DrawRoundedRectangle(rr, rimBrush.get(), strokeW);
                }
            }
        } catch (...) {
            interop->EndDraw();
            throw;
        }
        winrt::check_hresult(interop->EndDraw());

        s.drawState = state;
        s.drawnFrame = c.frameNumber;
        s.dirty = false;
        s.shown = true;
        return true;
    }

    WindowPair ResolveWindow(wux::XamlRoot const& root, HWND cachedTop) {
        uintptr_t rootKey =
            reinterpret_cast<uintptr_t>(winrt::get_abi(root));

        auto isValidTopLevel = [](HWND hwnd) -> bool {
            if (!hwnd || !IsWindow(hwnd)) return false;
            if (GetAncestor(hwnd, GA_ROOT) != hwnd) return false;
            RECT r{};
            if (!GetWindowRect(hwnd, &r)) return false;
            return (r.right - r.left) > 10 && (r.bottom - r.top) > 10;
        };

        auto isIslandClass = [](PCWSTR cls) -> bool {
            return !_wcsicmp(cls, L"Shell_TrayWnd") ||
                   !_wcsicmp(cls, L"Shell_SecondaryTrayWnd") ||
                   !_wcsicmp(cls, L"ControlCenterWindow") ||
                   !_wcsicmp(cls, L"XamlExplorerHostIslandWindow") ||
                   !_wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") ||
                   !_wcsicmp(cls, L"Shell_InputSwitchTopLevelWindow") ||
                   !_wcsicmp(cls, L"MultitaskingViewFrame") ||
                   !_wcsicmp(cls, L"NativeHWNDHost");
        };

        auto wrapIsland = [](HWND hwnd) -> WindowPair {
            HWND bridge = FindWindowExW(
                hwnd, nullptr,
                L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
            return {hwnd, bridge ? bridge : hwnd};
        };

        auto logResolved = [](WindowPair const& p) {
            static thread_local HWND s_lastLogged = nullptr;
            if (p.topHwnd && p.topHwnd != s_lastLogged) {
                s_lastLogged = p.topHwnd;
                WCHAR cls[64]{};
                GetClassNameW(p.topHwnd, cls, ARRAYSIZE(cls));
                RECT r{};
                GetWindowRect(p.topHwnd, &r);
                Wh_Log(L"Liquid Glass: resolved host HWND=0x%p (%s), "
                       L"client=0x%p, vis=%d, cloaked=%d, rect=%ldx%ld",
                       p.topHwnd, cls, p.clientHwnd,
                       IsWindowVisible(p.topHwnd) ? 1 : 0,
                       IsWindowCloaked(p.topHwnd) ? 1 : 0,
                       r.right - r.left, r.bottom - r.top);
            }
        };

        if (isValidTopLevel(cachedTop)) {
            WCHAR cls[64]{};
            GetClassNameW(cachedTop, cls, ARRAYSIZE(cls));
            WindowPair res =
                isIslandClass(cls) ? wrapIsland(cachedTop)
                                   : WindowPair{cachedTop, cachedTop};
            logResolved(res);
            return res;
        }
        if (auto it = m_rootToWindow.find(rootKey);
            it != m_rootToWindow.end() && isValidTopLevel(it->second.topHwnd)) {
            logResolved(it->second);
            return it->second;
        }

        // 1. Check XAML Islands hosts FIRST (explorer.exe, ShellHost.exe, etc.)
        //    Windows 11 XAML Island threads ALSO host a hidden dummy
        //    CoreWindow (e.g. child of Shell_TrayWnd or 1x1 in ShellHost.exe).
        //    Calling CoreWindow::GetForCurrentThread() first would lock onto
        //    that hidden dummy and keep IsHostWindowVisible() false forever!
        double scale = root.RasterizationScale();
        auto rSize = root.Size();
        LONG targetW = std::lround(rSize.Width * scale);
        LONG targetH = std::lround(rSize.Height * scale);

        struct EnumCtx {
            DWORD tid;
            LONG tw;
            LONG th;
            std::vector<WindowPair> all;
            std::vector<WindowPair> exact;
            std::vector<WindowPair> coreWindows;
        } ctx{GetCurrentThreadId(), targetW, targetH};

        EnumThreadWindows(
            ctx.tid,
            [](HWND hwnd, LPARAM lp) -> BOOL {
                auto& c = *reinterpret_cast<EnumCtx*>(lp);
                if (GetAncestor(hwnd, GA_ROOT) != hwnd) return TRUE;
                WCHAR cls[64]{};
                if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return TRUE;
                HWND bridge = FindWindowExW(
                    hwnd, nullptr,
                    L"Windows.UI.Composition.DesktopWindowContentBridge",
                    nullptr);
                bool island = bridge != nullptr ||
                              !_wcsicmp(cls, L"Shell_TrayWnd") ||
                              !_wcsicmp(cls, L"Shell_SecondaryTrayWnd") ||
                              !_wcsicmp(cls, L"ControlCenterWindow") ||
                              !_wcsicmp(cls, L"XamlExplorerHostIslandWindow") ||
                              !_wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") ||
                              !_wcsicmp(cls, L"Shell_InputSwitchTopLevelWindow") ||
                              !_wcsicmp(cls, L"MultitaskingViewFrame") ||
                              !_wcsicmp(cls, L"NativeHWNDHost");
                if (island) {
                    HWND client = bridge ? bridge : hwnd;
                    RECT cr{};
                    if (!GetClientRect(client, &cr)) return TRUE;
                    WindowPair pair{hwnd, client};
                    c.all.push_back(pair);
                    if (std::abs((cr.right - cr.left) - c.tw) <= 4 &&
                        std::abs((cr.bottom - cr.top) - c.th) <= 4) {
                        c.exact.push_back(pair);
                    }
                    return TRUE;
                }
                bool popup = !_wcsicmp(cls, L"Xaml_WindowedPopupClass");
                if (popup || !_wcsicmp(cls, L"Windows.UI.Core.CoreWindow")) {
                    RECT cr{};
                    if (GetClientRect(hwnd, &cr) &&
                        (cr.right - cr.left) > 10 &&
                        (cr.bottom - cr.top) > 10) {
                        WindowPair pair{hwnd, hwnd};
                        c.coreWindows.push_back(pair);
                        if (popup &&
                            std::abs((cr.right - cr.left) - c.tw) <= 4 &&
                            std::abs((cr.bottom - cr.top) - c.th) <= 4) {
                            c.exact.push_back(pair);
                        }
                    }
                }
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&ctx));

        WindowPair chosen{};
        if (ctx.exact.size() == 1) {
            chosen = ctx.exact[0];
        } else if (!ctx.exact.empty()) {
            // Stable 1-to-1 assignment for identical dual monitors
            for (auto const& cand : ctx.exact) {
                bool taken = false;
                for (auto const& [rk, existing] : m_rootToWindow) {
                    if (rk != rootKey && existing.topHwnd == cand.topHwnd) {
                        taken = true;
                        break;
                    }
                }
                if (!taken) {
                    chosen = cand;
                    break;
                }
            }
            if (!chosen.topHwnd) chosen = ctx.exact[0];
        } else if (ctx.all.size() == 1 && IsHostWindowVisible(ctx.all[0].topHwnd)) {
            chosen = ctx.all[0];
        } else if (!ctx.all.empty()) {
            for (auto const& cand : ctx.all) {
                if (IsHostWindowVisible(cand.topHwnd)) {
                    chosen = cand;
                    break;
                }
            }
        }

        // 2. Genuine CoreWindow host (StartMenuExperienceHost, SearchHost,
        //    SearchApp, LockApp, ShellExperienceHost)
        if (!chosen.topHwnd) {
            try {
                if (auto cw = winrt::Windows::UI::Core::CoreWindow::
                        GetForCurrentThread()) {
                    HWND hwnd = nullptr;
                    if (auto interop = cw.try_as<ICoreWindowInterop>()) {
                        if (SUCCEEDED(interop->get_WindowHandle(&hwnd)) &&
                            isValidTopLevel(hwnd)) {
                            chosen = {hwnd, hwnd};
                        }
                    }
                }
            } catch (...) {
            }
        }

        // 3. Fallback: pick best non-tiny top-level CoreWindow on this thread,
        //    or any remaining island host if no CoreWindow was found.
        if (!chosen.topHwnd && !ctx.coreWindows.empty()) {
            for (auto const& cand : ctx.coreWindows) {
                if (IsHostWindowVisible(cand.topHwnd)) {
                    chosen = cand;
                    break;
                }
            }
            if (!chosen.topHwnd) chosen = ctx.coreWindows[0];
        }
        if (!chosen.topHwnd && !ctx.all.empty()) {
            chosen = ctx.all[0];
        }

        if (chosen.topHwnd) {
            m_rootToWindow[rootKey] = chosen;
            logResolved(chosen);
        }
        return chosen;
    }

    void CheckHotkeyFallback() {
        static thread_local bool prevStop = false;
        static thread_local bool prevFreeze = false;
        bool win = (GetAsyncKeyState(VK_LWIN) & 0x8000) ||
                   (GetAsyncKeyState(VK_RWIN) & 0x8000);
        bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000);
        bool shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000);
        bool kDown = win && ctrl && shift && (GetAsyncKeyState('K') & 0x8000);
        bool gDown = win && ctrl && shift && (GetAsyncKeyState('G') & 0x8000);
        if (!g_hotkeyFallbackOwnedStop.load() && kDown && !prevStop) {
            TriggerEmergencyStop();
        }
        if (!g_hotkeyFallbackOwnedFreeze.load() && gDown && !prevFreeze) {
            TriggerToggleFreeze();
        }
        prevStop = kDown;
        prevFreeze = gDown;
    }

    static LRESULT CALLBACK MsgWndProc(HWND hwnd,
                                       UINT msg,
                                       WPARAM wp,
                                       LPARAM lp) {
        if (g_controlMsg && msg == g_controlMsg) {
            if (wp == kCmdEmergencyStop) {
                g_stopped = true;
                Wh_SetIntValue(L"liquidGlassStopped", 1);
                RestoreAllExcludedWindows();
                Current().OnEmergencyStop();
            } else if (wp == kCmdToggleFreeze) {
                bool next = !g_frozen.load();
                g_frozen = next;
                Current().OnToggleFreeze();
            }
            return 0;
        }
        switch (msg) {
            case WM_TIMER:
                if (wp == kGlassTimerId) {
                    Current().Tick();
                    return 0;
                }
                break;
            case kMsgFrameReady:
            case kMsgWakeTick:
                Current().Tick();
                return 0;
            case kMsgStopNow:
                Current().OnEmergencyStop();
                return 0;
            case kMsgToggleFreeze:
                Current().OnToggleFreeze();
                return 0;
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }

    void EnsureMessageWindow() {
        if (m_msgHwnd && IsWindow(m_msgHwnd)) return;
        EnsureControlMessage();
        WNDCLASSEXW wc{.cbSize = sizeof(wc)};
        wc.lpfnWndProc = MsgWndProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = kMsgWndClass;
        RegisterClassExW(&wc);
        // Zero-size top-level tool window (NOT HWND_MESSAGE) so it receives
        // HWND_BROADCAST control messages across explorer/Start/Shell hosts.
        m_msgHwnd = CreateWindowExW(
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kMsgWndClass, L"",
            WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
        if (m_msgHwnd) {
            if (g_controlMsg) {
                ChangeWindowMessageFilterEx(m_msgHwnd, g_controlMsg,
                                            MSGFLT_ALLOW, nullptr);
            }
            RegisterMsgWindow(m_msgHwnd);
        }
    }

    static void CALLBACK WinEventProc(HWINEVENTHOOK,
                                      DWORD event,
                                      HWND hwnd,
                                      LONG idObject,
                                      LONG,
                                      DWORD,
                                      DWORD) {
        if (idObject != OBJID_WINDOW || !hwnd) return;
        if (event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_HIDE ||
            event == EVENT_OBJECT_CLOAKED || event == EVENT_OBJECT_UNCLOAKED ||
            event == EVENT_OBJECT_LOCATIONCHANGE) {
            Current().Wake();
        }
    }

    void EnsureWinEventHook() {
        if (m_winEventHook) return;
        m_winEventHook = SetWinEventHook(
            EVENT_OBJECT_SHOW, EVENT_OBJECT_UNCLOAKED, nullptr, WinEventProc,
            GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    }

    static void TriggerEmergencyStop() {
        bool already = g_stopped.exchange(true);
        Wh_SetIntValue(L"liquidGlassStopped", 1);
        RestoreAllExcludedWindows();
        PostToAllMsgWindows(kMsgStopNow);
        if (!already) {
            MessageBeep(MB_ICONEXCLAMATION);
            Wh_Log(L"Emergency stop (Win+Ctrl+Shift+K): Liquid Glass disabled "
                   L"until settings are saved again");
        }
    }

    static void TriggerToggleFreeze() {
        bool frozen = !g_frozen.load();
        g_frozen = frozen;
        if (frozen) {
            RestoreAllExcludedWindows();
            Wh_Log(L"Liquid Glass frozen (Win+Ctrl+Shift+G): visible in "
                   L"screenshots");
        } else {
            Wh_Log(L"Liquid Glass thawed (Win+Ctrl+Shift+G): live capture "
                   L"resumed");
        }
        PostToAllMsgWindows(kMsgToggleFreeze);
        MessageBeep(MB_OK);
    }

    friend void StartHotkeys();
    friend DWORD WINAPI HotkeyThreadProc(void* readyEvent);

    // Vsync-driven fade + grow (ease-out cubic, immune to SPI_GETCLIENTAREAANIMATION=FALSE!)
    static float EvalGrowScale(float p, float sc) {
        if (p >= 1.0f) return 1.0f;
        if (p <= 0.0f) return sc;
        float e = 1.0f - std::pow(1.0f - p, 3.0f);
        return sc + (1.0f - sc) * e;
    }

    static float EvalFadeOpacity(float p) {
        float u = std::clamp(p / 0.55f, 0.0f, 1.0f);
        return u * u * (3.0f - 2.0f * u);
    }

    void StopAltTabRenderAnim() {
        if (m_altTabRenderingToken.value) {
            try {
                wux::Media::CompositionTarget::Rendering(m_altTabRenderingToken);
            } catch (...) {
            }
            m_altTabRenderingToken = {};
        }
        if (auto fe = m_altTabAnimEl.get()) {
            try {
                fe.Opacity(1.0);
                auto v = wuxh::ElementCompositionPreview::GetElementVisual(fe);
                v.StopAnimation(L"Opacity");
                v.StopAnimation(L"Scale");
                v.Opacity(1.0f);
                v.Scale({1.0f, 1.0f, 1.0f});
            } catch (...) {
            }
        }
        m_altTabAnimEl = nullptr;
    }

    void PlayAltTabSpawnAnimation(wux::UIElement const& el) {
        try {
            auto fe = el.try_as<wux::FrameworkElement>();
            if (!fe) return;
            StopAltTabRenderAnim();
            m_altTabAnimEl = winrt::make_weak(fe);
            m_altTabAnimStart = std::chrono::steady_clock::now();
            m_altTabAnimDurMs = static_cast<double>(
                std::clamp(g_settings.altTabSpawnDurationMs.load(), 50, 600));
            m_altTabAnimScale =
                std::clamp(g_settings.altTabSpawnScale.load(), 50, 98) / 100.0f;

            static std::atomic<bool> s_loggedAt{false};
            if (!s_loggedAt.exchange(true)) {
                Wh_Log(L"LG AltTabAnim: playing fade+grow (scale=%.2f, "
                       L"dur=%.0fms)",
                       m_altTabAnimScale, m_altTabAnimDurMs);
            }

            // Apply initial frame immediately
            fe.Opacity(0.0);
            auto visual = wuxh::ElementCompositionPreview::GetElementVisual(fe);
            visual.StopAnimation(L"Opacity");
            visual.StopAnimation(L"Scale");
            visual.Opacity(1.0f);
            float w = static_cast<float>(fe.ActualWidth());
            float h = static_cast<float>(fe.ActualHeight());
            if (w >= 2.0f && h >= 2.0f) {
                visual.CenterPoint({w * 0.5f, h * 0.5f, 0.0f});
                visual.Scale({m_altTabAnimScale, m_altTabAnimScale, 1.0f});
            }

            m_altTabRenderingToken = wux::Media::CompositionTarget::Rendering(
                [this](winrt::Windows::Foundation::IInspectable const&,
                       winrt::Windows::Foundation::IInspectable const&) {
                    auto f = m_altTabAnimEl.get();
                    if (!f || g_unloading.load()) {
                        StopAltTabRenderAnim();
                        return;
                    }
                    double elMs = std::chrono::duration<double, std::milli>(
                                      std::chrono::steady_clock::now() -
                                      m_altTabAnimStart)
                                      .count();
                    float p = static_cast<float>(
                        std::clamp(elMs / m_altTabAnimDurMs, 0.0, 1.0));
                    try {
                        f.Opacity(EvalFadeOpacity(p));
                        auto v = wuxh::ElementCompositionPreview::GetElementVisual(f);
                        float fw = static_cast<float>(f.ActualWidth());
                        float fh = static_cast<float>(f.ActualHeight());
                        if (fw < 2.0f || fh < 2.0f) {
                            auto rs = f.RenderSize();
                            fw = rs.Width;
                            fh = rs.Height;
                        }
                        if (fw >= 2.0f && fh >= 2.0f) {
                            float s = EvalGrowScale(p, m_altTabAnimScale);
                            v.CenterPoint({fw * 0.5f, fh * 0.5f, 0.0f});
                            v.Scale({s, s, 1.0f});
                        }
                    } catch (...) {
                    }
                    if (p >= 1.0f) {
                        StopAltTabRenderAnim();
                    }
                });
        } catch (...) {
        }
    }

    static bool IsTaskViewElement(wux::UIElement const& el, bool taskViewOpen) {
        if (!el || !taskViewOpen) return false;
        try {
            auto cur = el.try_as<wux::FrameworkElement>();
            for (int d = 0; d < 12 && cur; d++) {
                auto cls = winrt::get_class_name(cur);
                if (cls == L"WindowsInternal.ComposableShell.Experiences.Switcher.AltTab") {
                    return false;
                }
                if (cls == L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopBarElement" ||
                    cls == L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopElementThemed" ||
                    cls == L"WindowsInternal.ComposableShell.Experiences.Switcher.NewVirtualDesktopElementThemed" ||
                    cls == L"WindowsInternal.ComposableShell.Experiences.Switcher.SwitchItemListViewItem") {
                    return true;
                }
                auto name = cur.Name();
                if (name == L"VirtualDesktopBar" ||
                    name == L"VirtualDesktopSwitcherBackground" ||
                    name == L"VirtualDesktopBarBackground" ||
                    name == L"BackgroundDimmingLayer") {
                    return true;
                }
                cur = wux::Media::VisualTreeHelper::GetParent(cur)
                          .try_as<wux::FrameworkElement>();
            }
        } catch (...) {
        }
        return false;
    }

    struct WallpaperEntry {
        MonitorCapture capture;
        std::wstring path;
        FILETIME writeTime{};
        int style = 10;
        int tile = 0;
        int width = 0;
        int height = 0;
        ULONGLONG checkedAt = 0;
    };

    static std::wstring ReadWallpaperPath(int& outStyle, int& outTile) {
        outStyle = 10;  // Fill
        outTile = 0;
        HKEY key = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", 0,
                          KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
            return {};
        }
        WCHAR path[MAX_PATH * 2]{};
        DWORD sz = sizeof(path);
        DWORD type = 0;
        bool ok = RegQueryValueExW(key, L"WallPaper", nullptr, &type,
                                   reinterpret_cast<LPBYTE>(path), &sz) ==
                      ERROR_SUCCESS &&
                  (type == REG_SZ || type == REG_EXPAND_SZ);
        WCHAR buf[32]{};
        sz = sizeof(buf);
        if (RegQueryValueExW(key, L"WallpaperStyle", nullptr, &type,
                             reinterpret_cast<LPBYTE>(buf), &sz) ==
                ERROR_SUCCESS &&
            type == REG_SZ) {
            outStyle = _wtoi(buf);
        }
        sz = sizeof(buf);
        if (RegQueryValueExW(key, L"TileWallpaper", nullptr, &type,
                             reinterpret_cast<LPBYTE>(buf), &sz) ==
                ERROR_SUCCESS &&
            type == REG_SZ) {
            outTile = _wtoi(buf);
        }
        RegCloseKey(key);
        if (!ok || !path[0]) return {};
        return path;
    }

    MonitorCapture* GetWallpaperCapture(HMONITOR mon, RECT const& screen) {
        int sw = screen.right - screen.left;
        int sh = screen.bottom - screen.top;
        if (sw < 16 || sh < 16 || !m_device.d3d) return nullptr;

        auto& entry = m_wallpaperCache[mon];
        ULONGLONG now = GetTickCount64();
        if (entry.capture.frameTex && entry.width == sw && entry.height == sh &&
            entry.checkedAt && now - entry.checkedAt < 2000) {
            return &entry.capture;
        }
        entry.checkedAt = now;

        int style = 10, tile = 0;
        std::wstring path = ReadWallpaperPath(style, tile);
        if (path.empty()) return entry.capture.frameTex ? &entry.capture : nullptr;

        WIN32_FILE_ATTRIBUTE_DATA fad{};
        FILETIME wt{};
        if (GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad)) {
            wt = fad.ftLastWriteTime;
        }
        if (entry.capture.frameTex && entry.path == path &&
            entry.width == sw && entry.height == sh &&
            entry.style == style && entry.tile == tile &&
            CompareFileTime(&entry.writeTime, &wt) == 0) {
            return &entry.capture;
        }

        // Decode wallpaper with WIC (inbox COM, zero external DLLs)
        static const GUID kCLSID_WICImagingFactory = {
            0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
        winrt::com_ptr<IWICImagingFactory> factory;
        if (FAILED(CoCreateInstance(kCLSID_WICImagingFactory, nullptr,
                                    CLSCTX_INPROC_SERVER,
                                    __uuidof(IWICImagingFactory),
                                    factory.put_void()))) {
            return nullptr;
        }
        winrt::com_ptr<IWICBitmapDecoder> decoder;
        if (FAILED(factory->CreateDecoderFromFilename(
                path.c_str(), nullptr, GENERIC_READ,
                WICDecodeMetadataCacheOnLoad, decoder.put()))) {
            return nullptr;
        }
        winrt::com_ptr<IWICBitmapFrameDecode> frame;
        if (FAILED(decoder->GetFrame(0, frame.put()))) return nullptr;
        UINT iw = 0, ih = 0;
        if (FAILED(frame->GetSize(&iw, &ih)) || iw == 0 || ih == 0) return nullptr;

        // Match Windows' WallpaperStyle scaling (10=Fill, 6=Fit, 2=Stretch, 0=Center/Tile)
        double scaleX = static_cast<double>(sw) / iw;
        double scaleY = static_cast<double>(sh) / ih;
        UINT drawW = static_cast<UINT>(sw);
        UINT drawH = static_cast<UINT>(sh);
        int dstX = 0, dstY = 0;
        if (style == 10 || style == 22) {  // Fill / Span
            double sc = std::max(scaleX, scaleY);
            drawW = std::max(1u, static_cast<UINT>(std::lround(iw * sc)));
            drawH = std::max(1u, static_cast<UINT>(std::lround(ih * sc)));
            dstX = (sw - static_cast<int>(drawW)) / 2;
            dstY = (sh - static_cast<int>(drawH)) / 2;
        } else if (style == 6) {  // Fit
            double sc = std::min(scaleX, scaleY);
            drawW = std::max(1u, static_cast<UINT>(std::lround(iw * sc)));
            drawH = std::max(1u, static_cast<UINT>(std::lround(ih * sc)));
            dstX = (sw - static_cast<int>(drawW)) / 2;
            dstY = (sh - static_cast<int>(drawH)) / 2;
        } else if (style == 0 && !tile) {  // Center
            drawW = iw;
            drawH = ih;
            dstX = (sw - static_cast<int>(drawW)) / 2;
            dstY = (sh - static_cast<int>(drawH)) / 2;
        }

        winrt::com_ptr<IWICBitmapScaler> scaler;
        if (FAILED(factory->CreateBitmapScaler(scaler.put())) ||
            FAILED(scaler->Initialize(frame.get(), drawW, drawH,
                                      WICBitmapInterpolationModeCubic))) {
            return nullptr;
        }
        winrt::com_ptr<IWICFormatConverter> conv;
        if (FAILED(factory->CreateFormatConverter(conv.put())) ||
            FAILED(conv->Initialize(scaler.get(), GUID_WICPixelFormat32bppBGRA,
                                    WICBitmapDitherTypeNone, nullptr, 0.0,
                                    WICBitmapPaletteTypeCustom))) {
            return nullptr;
        }

        std::vector<uint8_t> src(static_cast<size_t>(drawW) * drawH * 4);
        if (FAILED(conv->CopyPixels(nullptr, drawW * 4,
                                    static_cast<UINT>(src.size()), src.data()))) {
            return nullptr;
        }

        std::vector<uint8_t> out(static_cast<size_t>(sw) * sh * 4, 0);
        // Set opaque alpha on background
        for (size_t i = 3; i < out.size(); i += 4) out[i] = 255;
        if (style == 0 && tile) {
            for (int y = 0; y < sh; y++) {
                size_t sy = static_cast<size_t>(y % drawH);
                for (int x = 0; x < sw; x++) {
                    size_t sx = static_cast<size_t>(x % drawW);
                    std::memcpy(&out[(static_cast<size_t>(y) * sw + x) * 4],
                                &src[(sy * drawW + sx) * 4], 4);
                }
            }
        } else {
            for (int y = 0; y < sh; y++) {
                int sy = y - dstY;
                if (sy < 0 || sy >= static_cast<int>(drawH)) continue;
                int x0 = std::max(0, dstX);
                int x1 = std::min(sw, dstX + static_cast<int>(drawW));
                if (x1 <= x0) continue;
                int sx0 = x0 - dstX;
                std::memcpy(&out[(static_cast<size_t>(y) * sw + x0) * 4],
                            &src[(static_cast<size_t>(sy) * drawW + sx0) * 4],
                            static_cast<size_t>(x1 - x0) * 4);
            }
        }

        D3D11_TEXTURE2D_DESC td{};
        td.Width = static_cast<UINT>(sw);
        td.Height = static_cast<UINT>(sh);
        td.MipLevels = td.ArraySize = 1;
        td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        td.SampleDesc = {1, 0};
        td.Usage = D3D11_USAGE_IMMUTABLE;
        td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA initData{out.data(), static_cast<UINT>(sw * 4), 0};
        winrt::com_ptr<ID3D11Texture2D> tex;
        if (FAILED(m_device.d3d->CreateTexture2D(&td, &initData, tex.put()))) {
            return nullptr;
        }

        entry.capture.monitor = mon;
        entry.capture.screen = screen;
        entry.capture.frameTex = tex;
        entry.capture.frameNumber++;
        entry.path = std::move(path);
        entry.writeTime = wt;
        entry.style = style;
        entry.tile = tile;
        entry.width = sw;
        entry.height = sh;
        Wh_Log(L"Liquid Glass: loaded wallpaper %dx%d for Task View refraction", sw, sh);
        return &entry.capture;
    }

    uint64_t m_nextId = 0;
    std::vector<RegisteredBrush> m_brushes;
    std::unordered_map<uintptr_t, WindowPair> m_rootToWindow;
    std::unordered_map<HWND, bool> m_altTabSeenVisible;
    std::unordered_map<HWND, bool> m_startSeenVisible;
    std::unordered_map<HMONITOR, WallpaperEntry> m_wallpaperCache;
    bool m_taskViewWasOpen = false;
    bool m_lastSeenTvGlobal = false;
    winrt::weak_ref<wux::FrameworkElement> m_altTabAnimEl;
    winrt::event_token m_altTabRenderingToken{};
    std::chrono::steady_clock::time_point m_altTabAnimStart{};
    double m_altTabAnimDurMs = 240.0;
    float m_altTabAnimScale = 0.82f;
    GlassDevice m_device;
    std::list<MonitorCapture> m_captures;
    HKEY m_vdKey = nullptr;
    GUID m_vdLastGuid{};
    bool m_vdHasGuid = false;
    ULONGLONG m_vdLastPollMs = 0;
    ULONGLONG m_desktopSwitchUntilMs = 0;
    bool m_inDesktopSwitch = false;
    HWND m_msgHwnd = nullptr;
    HWINEVENTHOOK m_winEventHook = nullptr;
    UINT m_timerInterval = 0;
    std::atomic<bool> m_wakePosted{false};
    std::atomic<bool> m_framePosted{false};
};

// Global hotkey thread (Win+Ctrl+Shift+K emergency stop, Win+Ctrl+Shift+G freeze)
inline DWORD WINAPI HotkeyThreadProc(void* readyEvent) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(static_cast<HANDLE>(readyEvent));
    EnsureControlMessage();
    constexpr UINT kMods = MOD_WIN | MOD_CONTROL | MOD_SHIFT | MOD_NOREPEAT;
    bool stopOk = RegisterHotKey(nullptr, kStopHotkeyId, kMods, 'K') != FALSE;
    bool freezeOk =
        RegisterHotKey(nullptr, kFreezeHotkeyId, kMods, 'G') != FALSE;
    g_hotkeyFallbackOwnedStop = stopOk;
    g_hotkeyFallbackOwnedFreeze = freezeOk;
    if (!stopOk) {
        Wh_Log(L"Win+Ctrl+Shift+K owned by another process; using broadcast/poll "
               L"listener");
    }
    if (!freezeOk) {
        Wh_Log(L"Win+Ctrl+Shift+G owned by another process; using broadcast/poll "
               L"listener");
    }
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message != WM_HOTKEY) continue;
        if (msg.wParam == kStopHotkeyId) {
            ThreadController::TriggerEmergencyStop();
            if (g_controlMsg) {
                PostMessageW(HWND_BROADCAST, g_controlMsg, kCmdEmergencyStop, 0);
            }
        } else if (msg.wParam == kFreezeHotkeyId) {
            ThreadController::TriggerToggleFreeze();
            if (g_controlMsg) {
                PostMessageW(HWND_BROADCAST, g_controlMsg, kCmdToggleFreeze, 0);
            }
        }
    }
    if (stopOk) UnregisterHotKey(nullptr, kStopHotkeyId);
    if (freezeOk) UnregisterHotKey(nullptr, kFreezeHotkeyId);
    g_hotkeyFallbackOwnedStop = false;
    g_hotkeyFallbackOwnedFreeze = false;
    return 0;
}

inline void StartHotkeys() {
    if (g_unloading.load() || g_hotkeyThread.load()) return;
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) return;
    DWORD tid = 0;
    HANDLE thread = CreateThread(nullptr, 0, HotkeyThreadProc, ready, 0, &tid);
    if (thread) {
        WaitForSingleObject(ready, 2000);
        g_hotkeyThreadId = tid;
        g_hotkeyThread = thread;
    }
    CloseHandle(ready);
}

inline void StopHotkeys() {
    HANDLE thread = g_hotkeyThread.exchange(nullptr);
    DWORD tid = g_hotkeyThreadId.exchange(0);
    if (thread) {
        if (tid) PostThreadMessageW(tid, WM_QUIT, 0, 0);
        WaitForSingleObject(thread, 2000);
        CloseHandle(thread);
    }
}

inline void LoadSettings(bool resetEmergencyStop) {
    EnsureControlMessage();
    g_unloading = false;
    if (resetEmergencyStop) {
        g_stopped = false;
        Wh_SetIntValue(L"liquidGlassStopped", 0);
    } else {
        g_stopped = Wh_GetIntValue(L"liquidGlassStopped", 0) != 0;
    }
    g_settings.enabled = Wh_GetIntSetting(L"liquidGlassEnabled") != 0;
    PCWSTR edge = Wh_GetStringSetting(L"edgeStyle");
    if (edge && _wcsicmp(edge, L"refract") == 0) {
        g_settings.edgeStyle = static_cast<int>(EdgeStyle::Refract);
    } else if (edge && _wcsicmp(edge, L"frosted") == 0) {
        g_settings.edgeStyle = static_cast<int>(EdgeStyle::Frosted);
    } else {
        g_settings.edgeStyle = static_cast<int>(EdgeStyle::Lens);
    }
    if (edge) Wh_FreeStringSetting(edge);
    g_settings.refractionStrength =
        std::clamp(Wh_GetIntSetting(L"refractionStrength"), 0, 150);
    g_settings.blurAmount = std::clamp(Wh_GetIntSetting(L"blurAmount"), 0, 100);
    g_settings.tintOpacity =
        std::clamp(Wh_GetIntSetting(L"tintOpacity"), 0, 100);
    g_settings.rimGlow = std::clamp(Wh_GetIntSetting(L"rimGlow"), 0, 100);
    g_settings.edgeSaturation =
        std::clamp(Wh_GetIntSetting(L"edgeSaturation"), 0, 200);
    g_settings.edgeBrightness =
        std::clamp(Wh_GetIntSetting(L"edgeBrightness"), 0, 100);
    g_settings.brightnessLimit =
        std::clamp(Wh_GetIntSetting(L"brightnessLimit"), 0, 100);
    g_settings.fpsLimitEnabled = Wh_GetIntSetting(L"fpsLimitEnabled") != 0;
    g_settings.fpsLimit = std::clamp(Wh_GetIntSetting(L"fpsLimit"), 10, 240);
    g_settings.disableOnBattery = Wh_GetIntSetting(L"disableOnBattery") != 0;
    g_settings.disableInFullscreen =
        Wh_GetIntSetting(L"disableInFullscreen") != 0;

    // Extended appearance settings
    g_settings.frostyFallbackOpacity =
        std::clamp(Wh_GetIntSetting(L"frostyFallbackOpacity"), 0, 100);
    g_settings.frostyFallbackBlur =
        std::clamp(Wh_GetIntSetting(L"frostyFallbackBlur"), 0, 100);
    g_settings.cornerRadius =
        std::clamp(Wh_GetIntSetting(L"cornerRadius"), 0, 50);

    PCWSTR bStyle = Wh_GetStringSetting(L"borderStyle");
    if (bStyle && _wcsicmp(bStyle, L"frosty") == 0) {
        g_settings.borderStyle = static_cast<int>(BorderStyle::Frosty);
    } else if (bStyle && _wcsicmp(bStyle, L"standard") == 0) {
        g_settings.borderStyle = static_cast<int>(BorderStyle::Standard);
    } else if (bStyle && _wcsicmp(bStyle, L"custom") == 0) {
        g_settings.borderStyle = static_cast<int>(BorderStyle::Custom);
    } else if (bStyle && _wcsicmp(bStyle, L"none") == 0) {
        g_settings.borderStyle = static_cast<int>(BorderStyle::None);
    } else {
        g_settings.borderStyle = static_cast<int>(BorderStyle::Mac);
    }
    if (bStyle) Wh_FreeStringSetting(bStyle);

    g_settings.borderWidth =
        std::clamp(Wh_GetIntSetting(L"borderWidth"), 0, 8);
    g_settings.borderOpacity =
        std::clamp(Wh_GetIntSetting(L"borderOpacity"), 0, 100);
    g_settings.macTopGlowOpacity =
        std::clamp(Wh_GetIntSetting(L"macTopGlowOpacity"), 0, 100);
    g_settings.macBottomGlowOpacity =
        std::clamp(Wh_GetIntSetting(L"macBottomGlowOpacity"), 0, 100);
    g_settings.macSideGlowOpacity =
        std::clamp(Wh_GetIntSetting(L"macSideGlowOpacity"), 0, 100);
    g_settings.macGlowSize =
        std::clamp(Wh_GetIntSetting(L"macGlowSize"), 0, 50);

    if constexpr (kIsTaskbarMod) {
        g_settings.altTabSpawnAnimation =
            Wh_GetIntSetting(L"altTabSpawnAnimation") != 0;
        g_settings.altTabSpawnScale =
            std::clamp(Wh_GetIntSetting(L"altTabSpawnScale"), 50, 98);
        g_settings.altTabSpawnDurationMs =
            std::clamp(Wh_GetIntSetting(L"altTabSpawnDurationMs"), 50, 600);
    }

    {
        std::lock_guard lock(g_settings.colorLock);
        PCWSTR tintStr = Wh_GetStringSetting(L"frostyTintColor");
        RgbColor parsed{};
        g_settings.frostyTintColor =
            ParseHexColor(tintStr, parsed) ? std::optional<RgbColor>(parsed)
                                           : std::nullopt;
        if (tintStr) Wh_FreeStringSetting(tintStr);

        PCWSTR borderHex = Wh_GetStringSetting(L"borderColor");
        RgbColor bParsed{255, 255, 255};
        if (ParseHexColor(borderHex, bParsed)) {
            g_settings.borderColor = bParsed;
        } else {
            g_settings.borderColor = {255, 255, 255};
        }
        if (borderHex) Wh_FreeStringSetting(borderHex);

        PCWSTR glowHex = Wh_GetStringSetting(L"macGlowColor");
        RgbColor gParsed{};
        g_settings.macGlowColor =
            ParseHexColor(glowHex, gParsed) ? std::optional<RgbColor>(gParsed)
                                            : std::nullopt;
        if (glowHex) Wh_FreeStringSetting(glowHex);
    }

    g_envCheckedAt = 0;
    if (g_settings.enabled.load()) {
        StartHotkeys();
    } else {
        StopHotkeys();
    }
}

inline std::vector<std::wstring> BuildAppearanceConstants(
    bool isLiquidGlassTheme) {
    std::vector<std::wstring> out;
    std::optional<RgbColor> tintColor;
    RgbColor customBorderColor{255, 255, 255};
    {
        std::lock_guard lock(g_settings.colorLock);
        tintColor = g_settings.frostyTintColor;
        customBorderColor = g_settings.borderColor;
    }

    int fallbackOpacityPct = g_settings.frostyFallbackOpacity.load();
    int fallbackBlur = g_settings.frostyFallbackBlur.load();
    int radius = g_settings.cornerRadius.load();
    auto bStyle = static_cast<BorderStyle>(g_settings.borderStyle.load());
    int bWidth = (bStyle == BorderStyle::None) ? 0 : g_settings.borderWidth.load();
    int bOp = g_settings.borderOpacity.load();
    auto scaleA = [bOp](int baseAlpha) -> uint8_t {
        return static_cast<uint8_t>(
            std::clamp((baseAlpha * bOp + 50) / 100, 0, 255));
    };

    // Background ($Background)
    wchar_t opBuf[16]{};
    swprintf_s(opBuf, L"%.2f", fallbackOpacityPct / 100.0f);
    std::wstring tintAttr = tintColor
                                ? (L"TintColor=\"" + FormatRgbHex(*tintColor) + L"\"")
                                : L"TintColor=\"{ThemeResource SystemChromeDarkColor}\"";
    std::wstring tag = isLiquidGlassTheme ? L"WindhawkLiquidGlass" : L"WindhawkBlur";
    out.push_back(L"Background=<" + tag + L" BlurAmount=\"" +
                  std::to_wstring(fallbackBlur) + L"\" " + tintAttr +
                  L" TintOpacity=\"" + opBuf + L"\" />");

    // Corner radius ($CornerRadius, $ElementCornerRadius)
    std::wstring rStr = std::to_wstring(radius);
    out.push_back(L"CornerRadius=" + rStr);
    out.push_back(L"ElementCornerRadius=" + rStr);

    // Border thickness ($BorderThickness, $ElementBorderThickness)
    std::wstring bwStr = std::to_wstring(bWidth);
    out.push_back(L"BorderThickness=" + bwStr);
    out.push_back(L"ElementBorderThickness=" + bwStr);

    // Border brush ($BorderBrush, $ElementBorderBrush)
    std::wstring brush;
    switch (bStyle) {
        case BorderStyle::Mac: {
            uint8_t aTop = scaleA(0x88);
            uint8_t aMid = scaleA(0x28);
            uint8_t aBot = scaleA(0x60);
            brush = L"<LinearGradientBrush StartPoint=\"0,0\" EndPoint=\"0,1\">"
                    L"<GradientStop Color=\"" +
                    FormatArgbHex(aTop, {255, 255, 255}) +
                    L"\" Offset=\"0.0\" />"
                    L"<GradientStop Color=\"" +
                    FormatArgbHex(aMid, {255, 255, 255}) +
                    L"\" Offset=\"0.35\" />"
                    L"<GradientStop Color=\"" +
                    FormatArgbHex(aBot, {235, 240, 255}) +
                    L"\" Offset=\"1.0\" /></LinearGradientBrush>";
            break;
        }
        case BorderStyle::Frosty: {
            uint8_t a = scaleA(0x50);
            brush = L"<LinearGradientBrush StartPoint=\"0,0\" EndPoint=\"0,1\">"
                    L"<GradientStop Color=\"" +
                    FormatArgbHex(a, {0x80, 0x80, 0x80}) +
                    L"\" Offset=\"0.0\" />"
                    L"<GradientStop Color=\"" +
                    FormatArgbHex(a, {0x40, 0x40, 0x40}) +
                    L"\" Offset=\"0.25\" />"
                    L"<GradientStop Color=\"" +
                    FormatArgbHex(a, {0x80, 0x80, 0x80}) +
                    L"\" Offset=\"1\" /></LinearGradientBrush>";
            break;
        }
        case BorderStyle::Standard: {
            uint8_t a = scaleA(0x55);
            brush = L"<SolidColorBrush Color=\"" +
                    FormatArgbHex(a, {0xC8, 0xC8, 0xC8}) + L"\" />";
            break;
        }
        case BorderStyle::Custom: {
            uint8_t a = scaleA(255);
            brush = L"<SolidColorBrush Color=\"" +
                    FormatArgbHex(a, customBorderColor) + L"\" />";
            break;
        }
        case BorderStyle::None:
        default:
            brush = L"Transparent";
            break;
    }
    out.push_back(L"BorderBrush=" + brush);
    out.push_back(L"ElementBorderBrush=" + brush);
    return out;
}

inline BrushConfig BuildEffectiveConfig(ElementOverrides const& ov,
                                        winrt::Windows::UI::Color tint) {
    BrushConfig cfg;
    if (!ov.liquidGlass || !GloballyEnabled()) {
        cfg.active = false;
        return cfg;
    }
    cfg.edgeStyle = ov.edgeStyle.value_or(
        static_cast<EdgeStyle>(g_settings.edgeStyle.load()));
    if (cfg.edgeStyle == EdgeStyle::Frosted) {
        cfg.active = false;
        return cfg;
    }
    cfg.active = true;
    cfg.edgeDepth = std::clamp(ov.edgeDepth.value_or(kDefaultEdgeDepth),
                               2.0f, 100.0f);
    cfg.refractionStrength = std::clamp(
        ov.refractionStrength.value_or(
            g_settings.refractionStrength.load() / 100.0f),
        0.0f, 1.5f);
    cfg.blurDip = g_settings.blurAmount.load() * kMaxBlur / 100.0f;
    cfg.tintOpacity =
        std::clamp(g_settings.tintOpacity.load() / 100.0f, 0.0f, 1.0f);
    cfg.rimGlow = std::clamp(
        ov.rimGlow.value_or(g_settings.rimGlow.load() / 100.0f), 0.0f, 1.0f);
    cfg.edgeSaturation =
        std::clamp(g_settings.edgeSaturation.load() / 100.0f, 0.0f, 2.0f);
    cfg.edgeBrightness =
        std::clamp(g_settings.edgeBrightness.load() / 100.0f, 0.0f, 1.0f);
    cfg.brightnessLimit = std::clamp(
        ov.brightnessLimit.value_or(g_settings.brightnessLimit.load()), 0, 100);
    {
        std::lock_guard lock(g_settings.colorLock);
        if (g_settings.frostyTintColor) {
            cfg.tintColor = {tint.A, g_settings.frostyTintColor->r,
                             g_settings.frostyTintColor->g,
                             g_settings.frostyTintColor->b};
        } else {
            cfg.tintColor = tint;
        }
        cfg.macGlowColor = g_settings.macGlowColor;
    }
    cfg.borderStyle = static_cast<BorderStyle>(g_settings.borderStyle.load());
    cfg.borderOpacity =
        std::clamp(g_settings.borderOpacity.load() / 100.0f, 0.0f, 1.0f);
    cfg.macTopGlowOpacity =
        std::clamp(g_settings.macTopGlowOpacity.load() / 100.0f, 0.0f, 1.0f);
    cfg.macBottomGlowOpacity =
        std::clamp(g_settings.macBottomGlowOpacity.load() / 100.0f, 0.0f, 1.0f);
    cfg.macSideGlowOpacity =
        std::clamp(g_settings.macSideGlowOpacity.load() / 100.0f, 0.0f, 1.0f);
    cfg.macGlowSize =
        std::clamp(g_settings.macGlowSize.load() / 100.0f, 0.0f, 0.50f);
    return cfg;
}

inline void ShutdownForCurrentThread() {
    ThreadController::Current().Shutdown();
}

inline void GlobalShutdown() {
    g_unloading = true;
    StopHotkeys();
    PostToAllMsgWindows(kMsgStopNow);
    JoinWorkers();
    RestoreAllExcludedWindows();
}

}  // namespace lg


enum class XamlDiagnosticsHandling {
    kAlert,
    kBlock,
    kAllow,
};

struct {
    bool clickThroughTaskbar;
    XamlDiagnosticsHandling xamlDiagnosticsHandling;
} g_settings;

// https://stackoverflow.com/a/51274008
template <auto fn>
struct deleter_from_fn {
    template <typename T>
    constexpr void operator()(T* arg) const {
        fn(arg);
    }
};
using string_setting_unique_ptr =
    std::unique_ptr<const WCHAR[], deleter_from_fn<Wh_FreeStringSetting>>;

using PropertyKeyValue =
    std::pair<DependencyProperty, winrt::Windows::Foundation::IInspectable>;

using PropertyValuesUnresolved =
    std::vector<std::pair<std::wstring, std::wstring>>;
using PropertyValues = std::vector<PropertyKeyValue>;
// Nullopt once resolving has failed, which no element matches.
using PropertyValuesMaybeUnresolved =
    std::variant<PropertyValuesUnresolved, std::optional<PropertyValues>>;

struct ElementMatcher {
    enum class Kind {
        Element,   // Normal element matcher.
        Wildcard,  // '*': matches zero or more intermediate ancestors.
        Root,      // ':root': asserts the next element has no parent.
    };
    Kind kind = Kind::Element;
    std::wstring type;
    std::wstring name;
    std::optional<std::wstring> visualStateGroupName;
    int oneBasedIndex = 0;
    PropertyValuesMaybeUnresolved propertyValues;
};

// A `Property[@VisualState][:]=value` rule that sets a control property.
// `value` may contain `{{...}}` placeholders, in which case `isDynamic()`
// returns true and the rule is re-resolved on every apply.
struct ValueRule {
    std::wstring propertyName;
    std::wstring visualState;
    std::wstring value;
    bool isXamlValue = false;

    bool isDynamic() const { return value.find(L"{{") != std::wstring::npos; }
};

// A `Property=>VarName` rule that observes a control property and writes its
// current value into the named mod-global style variable.
struct CaptureRule {
    std::wstring propertyName;
    std::wstring varName;
};

// Parsed-but-not-yet-resolved rules for one target. Captures and value-rules
// are intentionally split: they live in different fields of `ResolvedRules`
// post-resolution, and the parser already validates that captures cannot carry
// `:=` or `@VisualState`.
struct UnresolvedRules {
    std::vector<ValueRule> valueRules;
    std::vector<CaptureRule> captureRules;
};

struct XamlBlurBrushParams {
    float blurAmount;
    winrt::Windows::UI::Color tint;
    std::optional<uint8_t> tintOpacity;
    std::wstring tintThemeResourceKey;  // Empty if not from ThemeResource
    std::optional<float> tintLuminosityOpacity;
    std::optional<float> tintSaturation;
    std::optional<float> noiseOpacity;
    std::optional<float> noiseDensity;
    std::optional<winrt::Windows::UI::Color> fallbackColor;
    std::wstring fallbackThemeResourceKey;  // Empty if not from ThemeResource
    lg::ElementOverrides liquidGlass;
};

// Holds the raw rule body for a style whose value depends on `{{...}}`
// substitutions. Re-resolved on every apply and on every variable change.
// `propertyName` is kept alongside the value because Windows.UI.Xaml's
// DependencyProperty does not expose its name, and the re-resolution path needs
// to feed the name back to the XAML parser.
struct DynamicStyleTemplate {
    std::wstring propertyName;
    std::wstring rawValue;
    bool isXamlValue = false;
};

// Tagged value for one (property, visualState) cell of PropertyOverrides.
// Possible states:
// - IInspectable        : fully resolved WinRT value (literal or static XAML).
//                         Apply directly via SetValue.
// - XamlBlurBrushParams : parsed `<WindhawkBlur .../>` parameters. The brush
//                         instance is constructed at apply time (needs the live
//                         UIElement).
// - DynamicStyleTemplate: rule body contains `{{...}}` substitutions.
//                         Re-resolved on every apply and on every variable
//                         change. This arm appears only inside
//                         PropertyOverrides cells; it is never stored in
//                         ElementPropertyCustomizationState::customValue (see
//                         notes there).
using PropertyOverrideValue =
    std::variant<winrt::Windows::Foundation::IInspectable,
                 XamlBlurBrushParams,
                 DynamicStyleTemplate>;

// Property -> visual state -> value.
using PropertyOverrides =
    std::unordered_map<DependencyProperty,
                       std::unordered_map<std::wstring, PropertyOverrideValue>>;

// Resolved counterpart to CaptureRule: the property name string has been turned
// into an actual DependencyProperty by the XAML parser, so the apply path can
// call RegisterPropertyChangedCallback / GetValue directly without re-resolving
// on every use.
struct CaptureSpec {
    DependencyProperty property{nullptr};
    std::wstring varName;
};

// Property -> visual state -> setter XAML.
using PropertyOverrideSetters =
    std::unordered_map<DependencyProperty,
                       std::unordered_map<std::wstring, std::wstring>>;

struct ResolvedRules {
    PropertyOverrides propertyOverrides;
    // Setters of the values in propertyOverrides that are objects, other than
    // ones from resources. Each element gets its own instance parsed from them:
    // an element or a geometry can't be shared, and a template animating a
    // shared object, e.g. a brush's color, would change it for every element.
    PropertyOverrideSetters elementInstanceSetters;
    std::vector<CaptureSpec> captures;
    // Whether this target consumes style variables. Lets ApplyCustomizations
    // skip the visual-tree bookkeeping that only variable users need.
    bool hasDynamicValues = false;
};

using PropertyOverridesMaybeUnresolved =
    std::variant<UnresolvedRules, ResolvedRules>;

// A `{{Var}}` reference resolved for one consuming property. The owner lets a
// value change on some other capture of the same name be skipped.
struct StyleVariableDependency {
    std::wstring name;
    ElementId owner = ElementId::None;  // None when the variable was undefined
};

// Interned node of an element's visual-tree spine. Nodes are shared by every
// tracked element under the same ancestor, so the pool holds one node per
// distinct ancestor rather than a full path per element. Once a node exists its
// `parent` and `depth` are final; an element that is later reparented keeps the
// spine it was first seen with, and only the nodes of a spine interned before
// its root object was attached (see GetOrCreateElementTreeNode) are ever
// replaced.
struct ElementTreeNode {
    // A node can outlive the object it describes -- descendant nodes and
    // not-yet-cleaned-up ElementCustomizationState entries keep it alive -- so
    // this is what proves a pool hit isn't a recycled address.
    winrt::weak_ref<DependencyObject> ref;
    std::shared_ptr<ElementTreeNode> parent;
    uint32_t depth = 0;
    // The depth-0 node this spine hangs from, `this` for a root itself. The
    // parent chain keeps it alive, so a raw pointer is enough.
    ElementTreeNode* root = nullptr;
};

// Keyed by the object's IUnknown pointer: COM only guarantees a stable pointer
// for that interface, and the same element is reached both as a
// FrameworkElement and as a VisualTreeHelper::GetParent result.
thread_local std::unordered_map<void*, std::weak_ptr<ElementTreeNode>>
    g_elementTreeNodes;

// Expired pool entries are reaped once the map grows past this, which is then
// set to twice the surviving size, making the sweep amortized O(1).
thread_local size_t g_elementTreeNodesReapThreshold = 64;

void* ElementIdentityKey(DependencyObject const& object) {
    return winrt::get_abi(object.as<winrt::Windows::Foundation::IUnknown>());
}

// A depth-0 node is a placeholder root until proven otherwise: if its object
// has since gained a parent, the spine was interned before that object was
// attached and stops short of the real root. Asked of any node on the spine,
// not just of the root itself, so that a descendant interned through a
// placeholder root is repaired too.
bool IsStaleSpine(ElementTreeNode const& node) {
    auto object = node.root->ref.get();
    return object && Media::VisualTreeHelper::GetParent(object);
}

// Fetch (or build) the spine node for `object`. Uses
// VisualTreeHelper::GetParent rather than Parent(), same reason as in
// FindElementPropertyOverrides. Returns nullptr if a node can't be built,
// leaving callers with no proximity information rather than a wrong answer.
std::shared_ptr<ElementTreeNode> GetOrCreateElementTreeNode(
    DependencyObject object) {
    if (!object) {
        return nullptr;
    }

    std::shared_ptr<ElementTreeNode> node;

    // Ancestors still lacking a node, innermost first. The walk stops at the
    // first ancestor that is already interned, so a new sibling of an
    // already-seen element costs one GetParent call.
    std::vector<DependencyObject> missing;

    try {
        for (auto iter = object; iter;
             iter = Media::VisualTreeHelper::GetParent(iter)) {
            auto key = ElementIdentityKey(iter);

            if (auto it = g_elementTreeNodes.find(key);
                it != g_elementTreeNodes.end()) {
                auto existing = it->second.lock();
                // A weak_ref never resolves to an object other than its own, so
                // a live ref proves this address hasn't been recycled since.
                if (!existing || !existing->ref.get()) {
                    Wh_Log(L"Replacing stale tree node for a reused address");
                    g_elementTreeNodes.erase(it);
                } else if (!IsStaleSpine(*existing)) {
                    node = std::move(existing);
                    break;
                } else {
                    // Drop the node and keep walking: the ancestors above it
                    // are stale for the same reason, up to the placeholder
                    // root, above which the real spine gets built. A stale
                    // shared_ptr already cached elsewhere (see
                    // EnsureElementTreeNode) is refreshed the same way on its
                    // own next use, so no element is stuck unrankable.
                    Wh_Log(L"Rebuilding tree node interned before attachment");
                    g_elementTreeNodes.erase(it);
                }
            }

            missing.push_back(iter);
        }

        for (auto it = missing.rbegin(); it != missing.rend(); ++it) {
            auto fresh = std::make_shared<ElementTreeNode>();
            fresh->ref = *it;
            fresh->depth = node ? node->depth + 1 : 0;
            fresh->root = node ? node->root : fresh.get();
            fresh->parent = std::move(node);
            g_elementTreeNodes[ElementIdentityKey(*it)] = fresh;
            node = std::move(fresh);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return nullptr;
    }

    return node;
}

void ReapElementTreeNodesIfNeeded() {
    if (g_elementTreeNodes.size() < g_elementTreeNodesReapThreshold) {
        return;
    }

    std::erase_if(g_elementTreeNodes,
                  [](const auto& item) { return item.second.expired(); });
    g_elementTreeNodesReapThreshold =
        std::max<size_t>(64, g_elementTreeNodes.size() * 2);
}

// Depth of the lowest common ancestor of two spine nodes, or -1 when they have
// none (separate visual trees, or a node that couldn't be built). A node counts
// as its own ancestor, so an element on the other's parent chain scores its own
// depth -- the deepest score that element can reach.
int ElementTreeLcaDepth(ElementTreeNode const* a, ElementTreeNode const* b) {
    if (!a || !b) {
        return -1;
    }

    while (a->depth > b->depth) {
        a = a->parent.get();
    }
    while (b->depth > a->depth) {
        b = b->parent.get();
    }

    while (a != b) {
        a = a->parent.get();
        b = b->parent.get();
        if (!a || !b) {
            return -1;
        }
    }

    return static_cast<int>(a->depth);
}

struct ElementCustomizationRules {
    ElementMatcher elementMatcher;
    std::vector<ElementMatcher> parentElementMatchers;
    PropertyOverridesMaybeUnresolved propertyOverrides;
};

thread_local std::vector<ElementCustomizationRules>
    g_elementsCustomizationRules;

// A property's pre-style value, and how it was set when that was through a
// binding, which writing the value back would replace for good.
struct OriginalValue {
    winrt::Windows::Foundation::IInspectable value;
    Data::BindingBase binding{nullptr};
    // A TemplateBinding, which reads back as nothing and can't be set again.
    bool templateBound = false;
};

struct ElementPropertyCustomizationState {
    std::optional<OriginalValue> originalValue;
    // The most recently applied value, re-pushed by the per-DP property-
    // changed callback when something external (animation, system Setter)
    // overrides it. Although PropertyOverrideValue's variant declares a
    // DynamicStyleTemplate arm, customValue here is always either IInspectable
    // or XamlBlurBrushParams in practice -- dynamic styles get resolved into
    // one of those before being stored, and the source template lives
    // separately in `dynamicTemplate` below.
    std::optional<PropertyOverrideValue> customValue;
    // The value SetOrClearValue wrote for customValue, or XAML's animation copy
    // of it, which is what a write by something else is told apart from.
    winrt::Windows::Foundation::IInspectable lastAppliedValue{nullptr};
    int64_t propertyChangedToken = 0;
    // Source template for dynamic styles whose value contains `{{...}}`
    // substitutions; re-evaluated whenever a referenced variable changes, with
    // the resolved result written back into `customValue`. Empty for static
    // styles.
    std::optional<DynamicStyleTemplate> dynamicTemplate;
    // Style variables this property's value depends on, each with the capture
    // that supplied it. Populated alongside `dynamicTemplate`; empty for static
    // styles.
    std::vector<StyleVariableDependency> variableDependencies;
    // Makes this property re-resolve on any change to any of its variables:
    // expansion aborts at the first failure, so the names past that point have
    // no recorded owner and a targeted propagation would never reach them.
    bool lastResolveFailed = false;
};

struct CapturePropertyCustomizationState {
    std::wstring varName;
    int64_t propertyChangedToken = 0;
};

struct ElementCustomizationStateForVisualStateGroup {
    std::unordered_map<DependencyProperty, ElementPropertyCustomizationState>
        propertyCustomizationStates;
    winrt::event_token visualStateGroupCurrentStateChangedToken;
};

struct StyleVariableState;

struct ElementCustomizationState {
    // Held for as long as the state is, as is each visual state group below:
    // what is registered on them can only be unregistered through them.
    FrameworkElement element{nullptr};

    // The registry of the XamlRoot the element was matched in, which it can
    // leave before its state is cleaned up.
    std::shared_ptr<StyleVariableState> styleVariableState;

    // Scores how close each capture of a style variable is to this element.
    // Only built for elements that capture or consume a variable.
    std::shared_ptr<ElementTreeNode> treeNode;

    // Capture state lives at the element level: capture rules (`Prop=>Var`) are
    // intentionally not visual-state-aware (the parser rejects `@VisualState`
    // on them), and a single element observed by multiple targets with
    // different VSGs should still only register one
    // RegisterPropertyChangedCallback per DP and one SizeChanged subscription.
    std::unordered_map<DependencyProperty, CapturePropertyCustomizationState>
        captureCustomizationStates;

    // ActualWidth/ActualHeight (and other layout-driven DPs) do not fire
    // RegisterPropertyChangedCallback on UWP, so any element with capture rules
    // also subscribes to `FrameworkElement.SizeChanged` to pick up size
    // changes.
    winrt::event_token captureSizeChangedToken;

    // The group is null for rules without one. The callbacks registered for a
    // group find its state gone if they outlive it, and keep it alive while
    // they run, since applying a value can tear it down.
    std::list<std::pair<
        VisualStateGroup,
        std::shared_ptr<ElementCustomizationStateForVisualStateGroup>>>
        perVisualStateGroup;
};

thread_local std::unordered_map<ElementId, ElementCustomizationState>
    g_elementsCustomizationState;

// Empties a thread local container and frees its storage, which clear() keeps.
// A thread local isn't destroyed when the module is unloaded while its thread
// lives on, so what it still holds then is leaked.
template <typename T>
void ResetThreadLocal(T& container) {
    container = T{};
}

// A handle is an address, so a destroyed element can be replaced by one
// reporting the same handle, and an entry made for that predecessor must not
// name the new one. An entry holds its element until the diagnostics are made
// to release it, which never happens while the mod has state which needs it
// held, and only a weak reference after that. The weak reference isn't relied
// on any sooner: a XAML one stops resolving once the element's reference count
// drops to zero, even if the element survives that, as reported elements were
// seen to do.
struct ElementIdEntry {
    ElementId id = ElementId::None;
    wf::IInspectable element{nullptr};
    winrt::weak_ref<wf::IInspectable> weakElement;
};

thread_local std::unordered_map<InstanceHandle, ElementIdEntry> g_elementIds;
thread_local uint64_t g_lastElementId;

bool ElementIdEntryNames(ElementIdEntry const& entry,
                         wf::IInspectable const& element) {
    return entry.element ? entry.element == element
                         : entry.weakElement.get() == element;
}

ElementId GetOrCreateElementId(InstanceHandle handle,
                               wf::IInspectable const& element) {
    if (!handle || !element) {
        return ElementId::None;
    }

    auto& entry = g_elementIds[handle];
    if (entry.id == ElementId::None || !ElementIdEntryNames(entry, element)) {
        // A predecessor the diagnostics released reported no removal.
        if (entry.id != ElementId::None) {
            CleanupCustomizations(entry.id);
        }

        entry.id = static_cast<ElementId>(++g_lastElementId);

        winrt::weak_ref<wf::IInspectable> weakElement;
        try {
            weakElement = TryMakeWeak(element);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }

        entry.weakElement = std::move(weakElement);
    }

    entry.element = element;
    return entry.id;
}

// By handle alone, for the element which is being reported as removed: it is
// the element the entry was made for, and a stale entry names something already
// destroyed, whose state is due for teardown either way.
ElementId FindElementId(InstanceHandle handle) {
    auto it = g_elementIds.find(handle);
    return it != g_elementIds.end() ? it->second.id : ElementId::None;
}

void ForgetElementId(InstanceHandle handle) {
    g_elementIds.erase(handle);
}

// For an element the diagnostics were just made to release. The entry stays,
// weakly, for as long as the element lives on.
void ReleaseElementIdEntry(InstanceHandle handle) {
    auto it = g_elementIds.find(handle);
    if (it == g_elementIds.end()) {
        return;
    }

    it->second.element = nullptr;
    if (!it->second.weakElement.get()) {
        ElementId elementId = it->second.id;
        g_elementIds.erase(it);
        CleanupCustomizations(elementId);
    }
}

// For an element about to get state that holds it. No removal is reported for
// an element the diagnostics were made to release, so that state would hold it
// for good, and the diagnostics are made to hold it again.
void EnsureElementHeld(wf::IInspectable const& element) {
    InstanceHandle handle;
    try {
        handle = HandleFromInspectable(element);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return;
    }

    auto it = g_elementIds.find(handle);
    if (it == g_elementIds.end() || it->second.element ||
        !ElementIdEntryNames(it->second, element)) {
        return;
    }

    auto visualTreeWatcher = GetVisualTreeWatcher();
    if (!visualTreeWatcher ||
        !visualTreeWatcher->TakeDiagnosticsReference(element)) {
        return;
    }

    Wh_Log(L"Holding released element %llu",
           static_cast<uint64_t>(it->second.id));
    it->second.element = element;
}

// Dead entries are reaped once the map grows past this, which is then set to
// twice the surviving size, making the sweep amortized O(1).
thread_local size_t g_elementIdsReapThreshold = 64;

// An element whose diagnostics reference was handed back is destroyed without a
// removal being reported for it, so what the mod keys by that element has to be
// found rather than told. A released entry whose weak reference no longer
// resolves names such an element, and is torn down the way its removal would
// have.
void ReapDeadElementIdsIfNeeded() {
    if (g_elementIds.size() < g_elementIdsReapThreshold) {
        return;
    }

    // Collected before anything is torn down: CleanupCustomizations runs XAML
    // work which can re-enter ApplyCustomizations and rehash the map.
    std::vector<std::pair<InstanceHandle, ElementId>> dead;
    for (const auto& [handle, entry] : g_elementIds) {
        if (!entry.element && !entry.weakElement.get()) {
            dead.push_back({handle, entry.id});
        }
    }

    if (!dead.empty()) {
        Wh_Log(L"Reaping %zu of %zu element ids", dead.size(),
               g_elementIds.size());
    }

    for (const auto& [handle, elementId] : dead) {
        CleanupCustomizations(elementId);
        g_elementIds.erase(handle);
    }

    g_elementIdsReapThreshold = std::max<size_t>(64, g_elementIds.size() * 2);
}

// The element's spine node. An element can be matched before its subtree is
// attached, in which case the eager build in ApplyCustomizations interns a
// spine that stops at a placeholder root; re-checked on every use so it's
// rebuilt once the subtree is actually in the tree.
ElementTreeNode* EnsureElementTreeNode(
    ElementCustomizationState& elementCustomizationState) {
    if (!elementCustomizationState.treeNode ||
        IsStaleSpine(*elementCustomizationState.treeNode)) {
        elementCustomizationState.treeNode =
            GetOrCreateElementTreeNode(elementCustomizationState.element);
    }

    return elementCustomizationState.treeNode.get();
}

// Mod-global style variable registry. Populated by `Property=>VarName` capture
// rules and consumed by `{{VarName}}` substitutions in other styles. Every
// capturing element gets its own entry, so a name stays defined until its last
// capture goes away, and a consumer reading the name resolves to whichever
// capture is closest to it in the visual tree.
struct StyleVariableValue {
    std::wstring stringForm;        // invariant-formatted text representation
    std::optional<double> numeric;  // only present when source was numeric
    // True for primitive captures whose `stringForm` is meaningful to insert
    // verbatim into a XAML attribute (numeric, boolean, string). False for
    // opaque types -- their stringForm is the captured class name, kept only
    // for diagnostics; bare-identifier substitution skips such variables.
    bool substitutable = false;
};

// One element's capture of a variable. FindElementPropertyOverrides dedupes
// captures by name, so (name, elementId) identifies an entry.
struct StyleVariableCapture {
    ElementId elementId;
    StyleVariableValue value;
};

struct StyleVariableConsumer {
    ElementId elementId;
    DependencyProperty property{nullptr};
    // Each consumer remembers its own fallbackClassName so that propagation can
    // re-resolve dynamic styles using the consumer's match-site context, not
    // the (potentially different) capturer's.
    std::wstring fallbackClassName;
};

// Per-XamlRoot scope for the style variable registry. Multiple taskbars on one
// UI thread each have their own XamlRoot; keying by XamlRoot prevents
// `Property=>Var` captures on one taskbar from being substituted into
// `{{Var}}` on another. An entry is kept for as long as the state of an element
// matched in it, and the callbacks registered on such an element find it gone
// if they outlive it. std::list keeps a walk over the entries valid when a
// re-entrant lookup adds one.
struct StyleVariableState : std::enable_shared_from_this<StyleVariableState> {
    // Weak: the last reference to a XamlRoot can shut down the XAML core, which
    // mustn't happen from TLS destructors, under the loader lock.
    winrt::weak_ref<XamlRoot> xamlRoot;
    std::unordered_map<std::wstring, std::vector<StyleVariableCapture>>
        variables;
    std::unordered_map<std::wstring, std::vector<StyleVariableConsumer>>
        consumers;
    // How many entries the two maps above hold for each element. They're keyed
    // by variable name, so without this, asking whether an element appears in
    // either of them means walking every name.
    std::unordered_map<ElementId, size_t> elementRefs;
    // Elements whose captures are out of `variables` while they sit in a
    // recycled repeater item. See RefreshRecycledItemCaptures.
    std::unordered_set<ElementId> withdrawnCaptureOwners;
};

void AddStyleVariableElementRef(StyleVariableState* state,
                                ElementId elementId) {
    state->elementRefs[elementId]++;
}

void ReleaseStyleVariableElementRefs(StyleVariableState* state,
                                     ElementId elementId,
                                     size_t count) {
    if (!count) {
        return;
    }

    auto it = state->elementRefs.find(elementId);
    if (it == state->elementRefs.end()) {
        return;
    }

    if (it->second > count) {
        it->second -= count;
    } else {
        state->elementRefs.erase(it);
    }
}

thread_local std::list<std::shared_ptr<StyleVariableState>>
    g_styleVariableState;

// Non-zero while a frame is holding a StyleVariableState*. Suppresses reaping,
// which would otherwise free the entry out from under that frame: applying or
// restoring a style runs arbitrary XAML work that can re-enter and reap.
thread_local int g_styleVariableStatePinDepth;

struct StyleVariableStatePin {
    StyleVariableStatePin() { g_styleVariableStatePinDepth++; }
    ~StyleVariableStatePin() { g_styleVariableStatePinDepth--; }
    StyleVariableStatePin(const StyleVariableStatePin&) = delete;
    StyleVariableStatePin& operator=(const StyleVariableStatePin&) = delete;
};

// Non-zero while PropagateStyleVariableChange is running, so nested calls queue
// instead of recursing. Separate from the pin above: a propagation started from
// a pinned but non-propagating frame must run, not queue with nobody to drain
// it.
thread_local int g_styleVariablePropagationDepth;

struct PendingStyleVariablePropagation {
    StyleVariableState* state;
    std::wstring varName;
    std::optional<ElementId> changedOwner;

    bool operator==(const PendingStyleVariablePropagation&) const = default;
};

// Propagations queued while another one is running, drained by the outermost
// PropagateStyleVariableChange frame. Not kept per-StyleVariableState: a nested
// propagation can target a different XamlRoot than the outer frame's, and that
// queue still has to be drained.
thread_local std::vector<PendingStyleVariablePropagation>
    g_pendingStyleVariablePropagations;

// Drops the entries nothing but the list refers to.
void ReapStyleVariableStates() {
    if (g_styleVariableStatePinDepth == 0) {
        g_styleVariableState.remove_if(
            [](std::shared_ptr<StyleVariableState> const& entry) {
                return entry.use_count() == 1;
            });
    }
}

// Look up (or create) the entry for a XamlRoot.
StyleVariableState* GetStyleVariableState(XamlRoot const& xamlRoot) {
    if (!xamlRoot) {
        return nullptr;
    }
    for (auto& entry : g_styleVariableState) {
        if (entry->xamlRoot.get() == xamlRoot) {
            return entry.get();
        }
    }
    auto& fresh = g_styleVariableState.emplace_back(
        std::make_shared<StyleVariableState>());
    fresh->xamlRoot = xamlRoot;
    return fresh.get();
}

// Convenience for entry points that have a FrameworkElement. Returns nullptr
// if the element is detached (no XamlRoot yet).
StyleVariableState* GetStyleVariableState(FrameworkElement const& element) {
    if (!element) {
        return nullptr;
    }
    XamlRoot xamlRoot{nullptr};
    try {
        xamlRoot = element.XamlRoot();
    } catch (...) {
        // Defensive: detached elements may throw on XamlRoot().
    }
    return GetStyleVariableState(xamlRoot);
}

thread_local bool g_elementPropertyModifying;

thread_local std::list<
    std::pair<winrt::weak_ref<DependencyObject>,
              winrt::Windows::Foundation::IAsyncOperation<bool>>>
    g_delayedBackgroundFillSet;

// An image with a remote source fails to load when the process starts before
// the network is up. Such images are tracked so that the load can be retried
// once there's internet access, and are cached in a file in the mod storage
// folder, which is what's loaded when it's there, so that the image shows up at
// once and offline. Only a target which has no image is retried, and only a
// source which isn't showing anything is replaced, so an image that's currently
// displayed can't be blanked out.
struct TrackedImage {
    // An ImageBrush or an Image element. Both hold an image source which can
    // fail to load and both report the outcome, but through unrelated types, so
    // the source is addressed by DependencyProperty and each type gets its own
    // revoker pair.
    winrt::weak_ref<DependencyObject> target;
    DependencyProperty sourceProperty{nullptr};
    // The remote address: the entry's identity and what's downloaded, even
    // while the cached file is what's loaded.
    winrt::Windows::Foundation::Uri uri{nullptr};
    std::wstring url;
    // The cached copy of the image, empty when there's no cache folder.
    std::filesystem::path cachePath;

    // Decode properties of the BitmapImage the style declared, reapplied to the
    // BitmapImage a retry creates.
    int32_t decodePixelWidth = 0;
    int32_t decodePixelHeight = 0;
    Media::Imaging::DecodePixelType decodePixelType =
        Media::Imaging::DecodePixelType::Physical;
    Media::Imaging::BitmapCreateOptions createOptions =
        Media::Imaging::BitmapCreateOptions::None;
    bool autoPlay = true;

    Media::ImageBrush::ImageFailed_revoker brushImageFailedRevoker;
    Media::ImageBrush::ImageOpened_revoker brushImageOpenedRevoker;
    Controls::Image::ImageFailed_revoker elementImageFailedRevoker;
    Controls::Image::ImageOpened_revoker elementImageOpenedRevoker;

    // Whether the target has an image. Retries target the ones which don't.
    bool loaded = false;

    // Whether the target is loading from the cached file rather than from the
    // remote address, which is what a load failure is judged by.
    bool usingCache = false;

    // The BitmapImage the last retry assigned to the target, which is the mod's
    // value just like the one the style declared.
    winrt::weak_ref<Media::Imaging::BitmapImage> retryImage;

    ULONGLONG lastRetryTick = 0;
    int retryCount = 0;
};

struct TrackedImagesForThread {
    // Entries are held by shared_ptr so that event handlers can reference them
    // via a weak_ptr and do nothing once an entry is gone.
    std::list<std::shared_ptr<TrackedImage>> images;
    winrt::Windows::System::DispatcherQueue dispatcher{nullptr};
    winrt::Windows::System::DispatcherQueueTimer retryTimer{nullptr};
    winrt::Windows::System::DispatcherQueueTimer::Tick_revoker
        retryTimerTickRevoker;
    // Tick the scheduled retry round is due at, zero if none is scheduled.
    ULONGLONG retryDueTick = 0;
};

thread_local TrackedImagesForThread g_trackedImagesForThread;

// The remote address of each cached file which has been substituted for one, so
// that a target given an already substituted source is tracked as well.
// Outlives the entries, since the style value it describes is shared by targets
// which come and go. Thread local like that value.
thread_local std::unordered_map<std::wstring, winrt::Windows::Foundation::Uri>
    g_imageCacheUriRemotes;

// A single connectivity transition raises several network status events, and
// the state right after the first one isn't final yet.
constexpr DWORD kNetworkChangeDebounceMs = 2000;

// Minimum delay between the retries of an image, doubling with each attempt up
// to about five minutes. Also keeps a retry from being started while the
// previous one is still loading.
constexpr ULONGLONG kImageRetryBaseDelayMs = 5000;
constexpr int kImageRetryMaxBackoffShift = 6;
constexpr ULONGLONG kImageRetryMaxDelayMs = kImageRetryBaseDelayMs
                                            << kImageRetryMaxBackoffShift;

// Caps the attempts of an image, bounding the series of retries which a failure
// starts. The count starts over once the image has been idle for the maximum
// delay, so connectivity which returns much later can still recover it.
constexpr int kImageRetryMaxCount = 20;

// Guards the globals below it. The network status handler acquires it, so it
// must never be held while adding or removing that handler: the event source
// can wait for an invocation which is already in flight, and registering from a
// UI thread pumps messages, which can re-enter this code on the same thread.
std::mutex g_imageRetryMutex;
bool g_imageRetryActive;
// Set once the mod is being unloaded, so that nothing which runs during the
// uninitialization tracks an image again.
bool g_imageRetryStopping;
// The dispatcher of each UI thread which has tracked images, used to run a
// retry on the thread that owns the image.
std::vector<winrt::weak_ref<winrt::Windows::System::DispatcherQueue>>
    g_imageRetryDispatchers;
winrt::event_token g_networkStatusChangedToken;
// Set while a thread is registering the handler outside the mutex, so that a
// concurrent or re-entrant call doesn't register a second one.
bool g_networkStatusChangedRegistering;
// Callbacks which are on their way into mod code, counted so that the module
// isn't freed out from under them.
size_t g_imageRetryPendingCallbacks;
std::condition_variable g_imageRetryPendingCallbacksCv;

// A cached file is fetched again once it's this old, and its write time is
// stamped whether or not the fetch gets through, so that the write time doubles
// as when the file was last known to be in use.
constexpr ULONGLONG kImageCacheRefreshIntervalMs = 7ULL * 24 * 60 * 60 * 1000;
// A file which nothing stamps ages until it's swept. Long enough for a theme
// which is switched away from and back to keep its images.
constexpr ULONGLONG kImageCacheMaxUnusedMs = 30ULL * 24 * 60 * 60 * 1000;

// Guards the globals below it.
std::mutex g_imageDownloadMutex;
// The URL of each image to fetch, or an empty string for a cache sweep. The
// path a URL is cached at follows from the URL, so it isn't carried along.
std::list<std::wstring> g_imageDownloadQueue;
// The URL of every queued and in flight job, so that one image isn't fetched
// twice at once. A job which failed is dropped: the retries of the image it's
// for are what ask again, and they're already paced and capped.
std::unordered_set<std::wstring> g_imageDownloadUrls;
// The URL of every cached file which failed to load, taking the images it's
// for back to the remote address for the rest of the process. Not per entry,
// since the file is what was rejected and the entries which share the URL
// would otherwise hand it out again. Global for the same reason: the file is
// process wide, not thread wide.
std::unordered_set<std::wstring> g_imageCacheRejectedUrls;
PTP_WORK g_imageDownloadWork;
// Whether a callback is draining the queue; a job added meanwhile joins it.
bool g_imageDownloadRunning;
bool g_imageDownloadStopping;

enum class ResourceVariableTheme {
    None,
    Dark,
    Light,
};

enum class ResourceVariableType {
    String,
    Xaml,
    ThemeResourceReference,
};

struct ResourceVariableEntry {
    std::wstring key;
    std::wstring value;
    ResourceVariableTheme theme;
    ResourceVariableType type;
};

thread_local std::vector<ResourceVariableEntry> g_resourceVariables;

// Track original resource values for restoration (per-thread since
// Application::Current().Resources() is per-thread).
thread_local std::unordered_map<std::wstring,
                                winrt::Windows::Foundation::IInspectable>
    g_originalResourceValues;

// Track our merged theme dictionary for cleanup (per-thread).
thread_local ResourceDictionary g_resourceVariablesThemeDict{nullptr};
thread_local bool g_resourceVariablesThemeDictMerged;

// The application resources that the resource variables were merged into
// (per-thread).
thread_local ResourceDictionary g_resourceVariablesTargetResources{nullptr};

// For listening to theme color changes (per-thread).
thread_local winrt::Windows::UI::ViewManagement::UISettings g_uiSettings{
    nullptr};
thread_local winrt::event_token g_colorValuesChangedToken;

// Per-XamlRoot state for the click-through taskbar option. Each taskbar
// (primary and per secondary monitor) has its own XamlRoot on the shared UI
// thread, and is clipped independently via SetWindowRgn. Identity is tracked
// via weak_ref so a destroyed XamlRoot's slot cannot be confused with a new one
// at the same address. std::list is used so the ClickThroughTaskbarState*
// returned by GetClickThroughState stays valid even if a reentrant XAML call
// adds or reaps entries while the pointer is in use.
struct ClickThroughTaskbarState {
    winrt::weak_ref<XamlRoot> xamlRoot;
    // The XAML island's native window, from IDesktopWindowXamlSourceNative. Its
    // GA_ROOT ancestor is the top-level taskbar window the region is applied
    // to.
    HWND islandHwnd = nullptr;
    winrt::weak_ref<FrameworkElement> taskbarFrame;
    winrt::weak_ref<FrameworkElement> systemTrayFrame;
    FrameworkElement::LayoutUpdated_revoker layoutUpdatedRevoker;
    // Quantized signature of the last applied region, to skip redundant work on
    // the frequent LayoutUpdated event.
    std::vector<long long> lastRegionSignature;
};

thread_local std::list<ClickThroughTaskbarState> g_clickThroughTaskbarState;

// Bounding box of the window region last applied, per top-level taskbar
// window. Tells whether the current region is still ours: Explorer can clear or
// replace it with no XAML layout change, e.g. on an auto-hide toggle, which the
// signature can't see. Keyed by window, which outlives the XamlRoot when the
// island is rebuilt.
thread_local std::unordered_map<HWND, RECT> g_clickThroughAppliedRgnBoxes;

// Look up (or create) the entry for a live XamlRoot. Reaps any entries whose
// XamlRoot has been destroyed before searching, so a recycled address cannot
// collide with a stale entry.
ClickThroughTaskbarState* GetClickThroughState(XamlRoot const& xamlRoot) {
    if (!xamlRoot) {
        return nullptr;
    }
    g_clickThroughTaskbarState.remove_if(
        [](ClickThroughTaskbarState const& entry) {
            return !entry.xamlRoot.get();
        });
    for (auto& entry : g_clickThroughTaskbarState) {
        if (entry.xamlRoot.get() == xamlRoot) {
            return &entry;
        }
    }
    auto& fresh = g_clickThroughTaskbarState.emplace_back();
    fresh.xamlRoot = xamlRoot;
    return &fresh;
}

// Tracks XAML island roots (DesktopWindowXamlSource) seen for click-through, so
// the island's native window can be matched to a taskbar's XamlRoot. Needed
// because a freshly created island (e.g. a secondary taskbar attached after the
// mod loaded) reports its root before the content/XamlRoot is ready, so the
// association has to be resolved lazily once the frames lay out.
struct ClickThroughIslandRoot {
    winrt::weak_ref<wuxh::DesktopWindowXamlSource> source;
    HWND islandHwnd = nullptr;
};

thread_local std::list<ClickThroughIslandRoot> g_clickThroughIslandRoots;

// Top-level taskbar windows subclassed for click-through, tracked so each is
// subclassed once and released on cleanup. The subclass reapplies the clip
// region as soon as the window moves or is shown (e.g. an auto-hidden taskbar
// sliding into view), since Explorer resets the region across auto-hide state
// changes and the XAML LayoutUpdated event can lag well behind that.
thread_local std::unordered_set<HWND> g_clickThroughSubclassedWindows;

thread_local bool g_applyingClickThroughRegion = false;

// Find the island native window whose root content shares the given XamlRoot.
// Reaps entries whose source has been destroyed. Returns nullptr if not found
// yet (the island's content may not be attached at the time of the call).
HWND ResolveClickThroughIslandHwnd(XamlRoot const& xamlRoot) {
    g_clickThroughIslandRoots.remove_if(
        [](ClickThroughIslandRoot const& entry) {
            return !entry.source.get();
        });
    for (auto& entry : g_clickThroughIslandRoots) {
        auto source = entry.source.get();
        if (!source) {
            continue;
        }
        auto content = source.Content();
        if (!content) {
            continue;
        }
        XamlRoot contentXamlRoot = nullptr;
        try {
            contentXamlRoot = content.XamlRoot();
        } catch (...) {
        }
        if (contentXamlRoot && contentXamlRoot == xamlRoot) {
            return entry.islandHwnd;
        }
    }
    return nullptr;
}

// `bound` is set when the value is read through a binding or a TemplateBinding,
// or is an explicit null.
winrt::Windows::Foundation::IInspectable ReadLocalValueWithWorkaround(
    DependencyObject elementDo,
    DependencyProperty property,
    bool* bound = nullptr) {
    if (bound) {
        *bound = false;
    }

    auto value = elementDo.ReadLocalValue(property);
    if (!value || value.try_as<Data::BindingExpressionBase>()) {
        // A TemplateBinding reads as null, or for some properties such as
        // CornerRadius as a BindingExpressionBase, and a Binding reads as a
        // BindingExpression. None of these writes back the bound value, which
        // is the base value. An explicit null has a null base value.
        Wh_Log(L"ReadLocalValue returned %s, using GetAnimationBaseValue",
               value ? winrt::get_class_name(value).c_str() : L"null");
        value = elementDo.GetAnimationBaseValue(property);
        if (bound) {
            *bound = true;
        }
    } else if (value == DependencyProperty::UnsetValue()) {
        // A Grid's definitions, and transitions which markup lists without
        // naming the collection type, are in a collection which isn't a local
        // value, and clearing the property would leave the element without
        // them.
        auto effectiveValue = elementDo.GetValue(property);
        if (effectiveValue.try_as<Controls::ColumnDefinitionCollection>() ||
            effectiveValue.try_as<Controls::RowDefinitionCollection>() ||
            effectiveValue.try_as<Media::Animation::TransitionCollection>()) {
            Wh_Log(L"ReadLocalValue returned unset, using GetValue for %s",
                   winrt::get_class_name(effectiveValue).c_str());
            value = std::move(effectiveValue);
        }
    }

    Wh_Log(L"Read property value %s",
           value ? (value == DependencyProperty::UnsetValue()
                        ? L"(unset)"
                        : winrt::get_class_name(value).c_str())
                 : L"(null)");

    return value;
}

OriginalValue ReadOriginalValue(DependencyObject elementDo,
                                DependencyProperty property) {
    bool bound = false;
    OriginalValue original{
        ReadLocalValueWithWorkaround(elementDo, property, &bound)};
    if (!bound) {
        return original;
    }

    auto element = elementDo.try_as<FrameworkElement>();
    if (auto expression =
            element ? element.GetBindingExpression(property) : nullptr) {
        original.binding = expression.ParentBinding();
    } else {
        // A null is taken to be an explicit one, which a binding mustn't
        // replace.
        original.templateBound = original.value != nullptr;
    }

    return original;
}

// The name each property was given in the rules. XAML doesn't expose a
// DependencyProperty's name. Keyed by pointer, since a property lives for as
// long as XAML does.
std::unordered_map<void*, std::wstring> g_propertyNames;
SRWLOCK g_propertyNamesLock = SRWLOCK_INIT;

void RecordPropertyName(DependencyProperty const& property,
                        std::wstring_view name) {
    // Only names a binding path takes as they are, which an attached
    // property's isn't.
    if (name.empty() || name.find_first_of(L".:(") != name.npos) {
        return;
    }

    AcquireSRWLockExclusive(&g_propertyNamesLock);
    g_propertyNames.try_emplace(winrt::get_abi(property), name);
    ReleaseSRWLockExclusive(&g_propertyNamesLock);
}

std::wstring GetPropertyName(DependencyProperty const& property) {
    std::wstring name;
    AcquireSRWLockShared(&g_propertyNamesLock);
    if (auto it = g_propertyNames.find(winrt::get_abi(property));
        it != g_propertyNames.end()) {
        name = it->second;
    }
    ReleaseSRWLockShared(&g_propertyNamesLock);
    return name;
}

////////////////////////////////////////////////////////////////////////////////
// Noise generation
//
// Generates a tileable noise BMP in memory. Density controls the brightness
// distribution curve via a power function (lower density = sparser bright
// pixels). Opacity is handled downstream by the composition effect graph.

// The last stream generated, cached to avoid regenerating when density hasn't
// changed. The cached stream is never read directly; callers get independent
// clones via CloneStream() so they don't share a seek cursor.
thread_local float g_noiseStreamDensity =
    std::numeric_limits<float>::quiet_NaN();
thread_local winrt::Windows::Storage::Streams::InMemoryRandomAccessStream
    g_noiseStream{nullptr};

winrt::Windows::Storage::Streams::IRandomAccessStream CreateNoiseStream(
    float density) {
    if (density == g_noiseStreamDensity && g_noiseStream) {
        return g_noiseStream.CloneStream();
    }

    // Use 256x256 to minimize visible tiling seams.
    constexpr int kSize = 256;
    constexpr DWORD kBpp = 32;
    constexpr DWORD rowSize = kSize * (kBpp / 8);
    constexpr DWORD dataSize = rowSize * kSize;

    BITMAPFILEHEADER fileHeader{
        .bfType = 0x4D42,  // "BM"
        .bfSize =
            sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + dataSize,
        .bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER),
    };

    BITMAPINFOHEADER infoHeader{
        .biSize = sizeof(BITMAPINFOHEADER),
        .biWidth = kSize,
        .biHeight = kSize,
        .biPlanes = 1,
        .biBitCount = kBpp,
        .biSizeImage = dataSize,
    };

    std::vector<uint8_t> pixels(dataSize);

    // Precompute the density power curve as a lookup table so that
    // std::pow is called 256 times instead of once per pixel (65536).
    float safeDensity = std::clamp(density, 0.001f, 1.0f);
    float exponent = 1.0f / safeDensity;

    uint8_t lut[256];
    for (int i = 0; i < 256; i++) {
        lut[i] = static_cast<uint8_t>(std::pow(i / 255.0f, exponent) * 255.0f);
    }

    std::mt19937 rng(0);
    std::uniform_int_distribution<int> dist(0, 255);

    for (size_t i = 0; i < pixels.size(); i += 4) {
        uint8_t gray = lut[dist(rng)];

        // Fully opaque; opacity is applied downstream by ColorMatrixEffect.
        pixels[i] = gray;
        pixels[i + 1] = gray;
        pixels[i + 2] = gray;
        pixels[i + 3] = 255;
    }

    winrt::Windows::Storage::Streams::InMemoryRandomAccessStream stream;
    winrt::Windows::Storage::Streams::DataWriter writer(stream);
    writer.WriteBytes(winrt::array_view<const uint8_t>(
        reinterpret_cast<const uint8_t*>(&fileHeader), sizeof(fileHeader)));
    writer.WriteBytes(winrt::array_view<const uint8_t>(
        reinterpret_cast<const uint8_t*>(&infoHeader), sizeof(infoHeader)));
    writer.WriteBytes(pixels);
    writer.StoreAsync().get();
    writer.DetachStream();

    g_noiseStream = std::move(stream);
    g_noiseStreamDensity = density;

    return g_noiseStream.CloneStream();
}

// Blur background implementation, copied from TranslucentTB.
////////////////////////////////////////////////////////////////////////////////
// clang-format off
template <> inline constexpr winrt::guid winrt::impl::guid_v<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>{
    winrt::impl::guid_v<winrt::Windows::Foundation::IPropertyValue>
};

typedef enum MY_D2D1_GAUSSIANBLUR_OPTIMIZATION
{
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_SPEED = 0,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED = 1,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_QUALITY = 2,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_FORCE_DWORD = 0xffffffff

} MY_D2D1_GAUSSIANBLUR_OPTIMIZATION;

////////////////////////////////////////////////////////////////////////////////
// XamlBlurBrush.h
class XamlBlurBrush : public Media::XamlCompositionBrushBaseT<XamlBlurBrush>
{
public:
    XamlBlurBrush(UIElement element,
                  float blurAmount,
                  winrt::Windows::UI::Color tint,
                  std::optional<uint8_t> tintOpacity,
                  winrt::hstring tintThemeResourceKey,
                  std::optional<float> tintLuminosityOpacity,
                  std::optional<float> tintSaturation,
                  std::optional<float> noiseOpacity,
                  std::optional<float> noiseDensity,
                  std::optional<winrt::Windows::UI::Color> fallbackColor,
                  winrt::hstring fallbackThemeResourceKey,
                  lg::ElementOverrides liquidGlass = {});
    ~XamlBlurBrush();

    void OnConnected();
    void OnDisconnected();

private:
    void RefreshThemeTint();
    void RefreshFallbackColor();
    bool ShouldUseFallback() const;
    void RefreshBrush();
    wuc::CompositionBrush CreateEffectBrush();
    wuc::CompositionBrush CreateFallbackBrush();

    wuc::Compositor m_compositor;
    float m_blurAmount;
    winrt::Windows::UI::Color m_tint;
    std::optional<uint8_t> m_tintOpacity;
    winrt::hstring m_tintThemeResourceKey;
    std::optional<float> m_tintLuminosityOpacity;
    std::optional<float> m_tintSaturation;
    std::optional<float> m_noiseOpacity;
    std::optional<float> m_noiseDensity;
    std::optional<winrt::Windows::UI::Color> m_fallbackColor;
    winrt::hstring m_fallbackThemeResourceKey;
    Media::SolidColorBrush m_proxyBrush{nullptr};
    Media::SolidColorBrush m_fallbackProxyBrush{nullptr};
    winrt::weak_ref<FrameworkElement> m_weakProxyElement;
    winrt::hstring m_proxyKey;
    winrt::hstring m_fallbackProxyKey;
    winrt::Windows::UI::ViewManagement::UISettings m_uiSettings{nullptr};
    winrt::event_token m_advancedEffectsEnabledChangedToken{};
    winrt::event_token m_energySaverStatusChangedToken{};
    winrt::Windows::System::DispatcherQueue m_dispatcher{nullptr};
    HKEY m_powerKey{nullptr};
    HANDLE m_regNotifyEvent{nullptr};
    HANDLE m_regWaitHandle{nullptr};
    winrt::weak_ref<UIElement> m_weakElement;
    lg::ElementOverrides m_liquidGlass;
    lg::ElementSurface m_lgSurface;
    uint64_t m_lgRegId{0};
    bool m_lgActiveBrush{false};

    void ShowLiquidGlassBrush(wuc::CompositionSurfaceBrush const& brush);
    void ShowStandardFallbackBrush();

    static void CALLBACK OnEnergySaverRegistryChanged(PVOID context,
                                                      BOOLEAN timerOrWaitFired);
};

////////////////////////////////////////////////////////////////////////////////
// windows.graphics.effects.interop.h
#ifndef BUILD_WINDOWS
namespace ABI {
#endif
namespace Windows {
namespace Graphics {
namespace Effects {

typedef interface IGraphicsEffectSource                         IGraphicsEffectSource;
typedef interface IGraphicsEffectD2D1Interop                    IGraphicsEffectD2D1Interop;


typedef enum GRAPHICS_EFFECT_PROPERTY_MAPPING
{
    GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORX,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORY,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORZ,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORW,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RECT_TO_VECTOR4,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RADIANS_TO_DEGREES,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR3,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4
} GRAPHICS_EFFECT_PROPERTY_MAPPING;

//+-----------------------------------------------------------------------------
//
//  Interface:
//      IGraphicsEffectD2D1Interop
//
//  Synopsis:
//      An interface providing a Interop counterpart to IGraphicsEffect
//      and allowing for metadata queries.
//
//------------------------------------------------------------------------------

#undef INTERFACE
#define INTERFACE IGraphicsEffectD2D1Interop
DECLARE_INTERFACE_IID_(IGraphicsEffectD2D1Interop, IUnknown, "2FC57384-A068-44D7-A331-30982FCF7177")
{
    STDMETHOD(GetEffectId)(
        _Out_ GUID * id
        ) PURE;

    STDMETHOD(GetNamedPropertyMapping)(
        LPCWSTR name,
        _Out_ UINT * index,
        _Out_ GRAPHICS_EFFECT_PROPERTY_MAPPING * mapping
        ) PURE;

    STDMETHOD(GetPropertyCount)(
        _Out_ UINT * count
        ) PURE;

    STDMETHOD(GetProperty)(
        UINT index,
        _Outptr_ winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue> ** value
        ) PURE;

    STDMETHOD(GetSource)(
        UINT index,
        _Outptr_ IGraphicsEffectSource ** source
        ) PURE;

    STDMETHOD(GetSourceCount)(
        _Out_ UINT * count
        ) PURE;
};


} // namespace Effects
} // namespace Graphics
} // namespace Windows
#ifndef BUILD_WINDOWS
} // namespace ABI
#endif

template <> inline constexpr winrt::guid winrt::impl::guid_v<ABI::Windows::Graphics::Effects::IGraphicsEffectD2D1Interop>{
    0x2FC57384, 0xA068, 0x44D7, { 0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77 }
};


////////////////////////////////////////////////////////////////////////////////
// CompositeEffect.h
struct CompositeEffect : winrt::implements<CompositeEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    std::vector<wge::IGraphicsEffectSource> Sources;
    D2D1_COMPOSITE_MODE Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
private:
    winrt::hstring m_name = L"CompositeEffect";
};

////////////////////////////////////////////////////////////////////////////////
// CompositeEffect.cpp
HRESULT CompositeEffect::GetEffectId(GUID* id) noexcept
{
    if (id == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1Composite;
    return S_OK;
}

HRESULT CompositeEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (index == nullptr || mapping == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"Mode")
    {
        *index = D2D1_COMPOSITE_PROP_MODE;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT CompositeEffect::GetPropertyCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

HRESULT CompositeEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (value == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_COMPOSITE_PROP_MODE:
            *value = wf::PropertyValue::CreateUInt32((UINT32)Mode).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT CompositeEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept try
{
    if (source == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    winrt::copy_to_abi(Sources.at(index), *reinterpret_cast<void**>(source));
    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT CompositeEffect::GetSourceCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = static_cast<UINT>(Sources.size());
    return S_OK;
}

winrt::hstring CompositeEffect::Name()
{
    return m_name;
}

void CompositeEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// FloodEffect.h
struct FloodEffect : winrt::implements<FloodEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    winrt::Windows::UI::Color Color{};
private:
    winrt::hstring m_name = L"FloodEffect";
};

////////////////////////////////////////////////////////////////////////////////
// FloodEffect.cpp
HRESULT FloodEffect::GetEffectId(GUID* id) noexcept
{
    if (id == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1Flood;
    return S_OK;
}

HRESULT FloodEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (index == nullptr || mapping == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"Color")
    {
        *index = D2D1_FLOOD_PROP_COLOR;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT FloodEffect::GetPropertyCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

HRESULT FloodEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (value == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_FLOOD_PROP_COLOR:
            *value = wf::PropertyValue::CreateSingleArray({
                Color.R / 255.0f,
                Color.G / 255.0f,
                Color.B / 255.0f,
                Color.A / 255.0f,
            }).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT FloodEffect::GetSource(UINT, awge::IGraphicsEffectSource** source) noexcept
{
    if (source == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    return E_BOUNDS;
}

HRESULT FloodEffect::GetSourceCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 0;
    return S_OK;
}

winrt::hstring FloodEffect::Name()
{
    return m_name;
}

void FloodEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// BorderEffect.h
struct BorderEffect : winrt::implements<BorderEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    wge::IGraphicsEffectSource Source{nullptr};
    D2D1_BORDER_EDGE_MODE ExtendX = D2D1_BORDER_EDGE_MODE_WRAP;
    D2D1_BORDER_EDGE_MODE ExtendY = D2D1_BORDER_EDGE_MODE_WRAP;
private:
    winrt::hstring m_name = L"BorderEffect";
};

////////////////////////////////////////////////////////////////////////////////
// BorderEffect.cpp
HRESULT BorderEffect::GetEffectId(GUID* id) noexcept
{
    if (!id)
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1Border;
    return S_OK;
}

HRESULT BorderEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (!index || !mapping)
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"ExtendX")
    {
        *index = D2D1_BORDER_PROP_EDGE_MODE_X;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    if (nameView == L"ExtendY")
    {
        *index = D2D1_BORDER_PROP_EDGE_MODE_Y;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT BorderEffect::GetPropertyCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 2;
    return S_OK;
}

HRESULT BorderEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (!value)
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_BORDER_PROP_EDGE_MODE_X:
            *value = wf::PropertyValue::CreateUInt32((UINT32)ExtendX).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_BORDER_PROP_EDGE_MODE_Y:
            *value = wf::PropertyValue::CreateUInt32((UINT32)ExtendY).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT BorderEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept
{
    if (!source)
    {
        return E_INVALIDARG;
    }

    if (index == 0 && Source)
    {
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }

    return E_BOUNDS;
}

HRESULT BorderEffect::GetSourceCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

winrt::hstring BorderEffect::Name()
{
    return m_name;
}

void BorderEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// GaussianBlurEffect.h
struct GaussianBlurEffect : winrt::implements<GaussianBlurEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    wge::IGraphicsEffectSource Source;

    float BlurAmount = 3.0f;
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION Optimization = MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED;
    D2D1_BORDER_MODE BorderMode = D2D1_BORDER_MODE_SOFT;
private:
    winrt::hstring m_name = L"GaussianBlurEffect";
};

////////////////////////////////////////////////////////////////////////////////
// GaussianBlurEffect.cpp
HRESULT GaussianBlurEffect::GetEffectId(GUID* id) noexcept
{
    if (id == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1GaussianBlur;
    return S_OK;
}

HRESULT GaussianBlurEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (index == nullptr || mapping == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"BlurAmount")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }
    else if (nameView == L"Optimization")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }
    else if (nameView == L"BorderMode")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_BORDER_MODE;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT GaussianBlurEffect::GetPropertyCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 3;
    return S_OK;
}

HRESULT GaussianBlurEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (value == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION:
            *value = wf::PropertyValue::CreateSingle(BlurAmount).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION:
            *value = wf::PropertyValue::CreateUInt32((UINT32)Optimization).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_GAUSSIANBLUR_PROP_BORDER_MODE:
            *value = wf::PropertyValue::CreateUInt32((UINT32)BorderMode).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT GaussianBlurEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept
{
    if (source == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    if (index == 0)
    {
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }
    else
    {
        return E_BOUNDS;
    }
}

HRESULT GaussianBlurEffect::GetSourceCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

winrt::hstring GaussianBlurEffect::Name()
{
    return m_name;
}

void GaussianBlurEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// ColorMatrixEffect.h
struct ColorMatrixEffect : winrt::implements<ColorMatrixEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    wge::IGraphicsEffectSource Source{nullptr};

    // D2D1_MATRIX_5X4_F: 5 rows x 4 columns (20 floats), initialized to identity.
    float Matrix[20] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1,
        0, 0, 0, 0,
    };

    uint32_t AlphaMode = D2D1_COLORMATRIX_ALPHA_MODE_PREMULTIPLIED;
    bool ClampOutput = false;
private:
    winrt::hstring m_name = L"ColorMatrixEffect";
};

////////////////////////////////////////////////////////////////////////////////
// ColorMatrixEffect.cpp
HRESULT ColorMatrixEffect::GetEffectId(GUID* id) noexcept
{
    if (!id)
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1ColorMatrix;
    return S_OK;
}

HRESULT ColorMatrixEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (!index || !mapping)
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"ColorMatrix")
    {
        *index = D2D1_COLORMATRIX_PROP_COLOR_MATRIX;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    if (nameView == L"AlphaMode")
    {
        *index = D2D1_COLORMATRIX_PROP_ALPHA_MODE;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    if (nameView == L"ClampOutput")
    {
        *index = D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT ColorMatrixEffect::GetPropertyCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 3;
    return S_OK;
}

HRESULT ColorMatrixEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (!value)
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_COLORMATRIX_PROP_COLOR_MATRIX:
            *value = wf::PropertyValue::CreateSingleArray(
                winrt::array_view<const float>(Matrix, Matrix + 20)
            ).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_COLORMATRIX_PROP_ALPHA_MODE:
            *value = wf::PropertyValue::CreateUInt32(AlphaMode).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT:
            *value = wf::PropertyValue::CreateBoolean(ClampOutput).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT ColorMatrixEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept
{
    if (!source)
    {
        return E_INVALIDARG;
    }

    if (index == 0 && Source)
    {
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }

    return E_BOUNDS;
}

HRESULT ColorMatrixEffect::GetSourceCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

winrt::hstring ColorMatrixEffect::Name()
{
    return m_name;
}

void ColorMatrixEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// XamlBlurBrush.cpp
XamlBlurBrush::XamlBlurBrush(UIElement element,
                             float blurAmount,
                             winrt::Windows::UI::Color tint,
                             std::optional<uint8_t> tintOpacity,
                             winrt::hstring tintThemeResourceKey,
                             std::optional<float> tintLuminosityOpacity,
                             std::optional<float> tintSaturation,
                             std::optional<float> noiseOpacity,
                             std::optional<float> noiseDensity,
                             std::optional<winrt::Windows::UI::Color> fallbackColor,
                             winrt::hstring fallbackThemeResourceKey,
                             lg::ElementOverrides liquidGlass) :
    m_compositor(wuxh::ElementCompositionPreview::GetElementVisual(element)
                     .Compositor()),
    m_weakElement(winrt::make_weak(element)),
    m_liquidGlass(std::move(liquidGlass)),
    m_blurAmount(blurAmount),
    m_tint(tint),
    m_tintOpacity(tintOpacity),
    m_tintThemeResourceKey(std::move(tintThemeResourceKey)),
    m_tintLuminosityOpacity(tintLuminosityOpacity),
    m_tintSaturation(tintSaturation),
    m_noiseOpacity(noiseOpacity),
    m_noiseDensity(noiseDensity),
    m_fallbackColor(fallbackColor),
    m_fallbackThemeResourceKey(std::move(fallbackThemeResourceKey))
{
    auto fe = element.try_as<FrameworkElement>();

    auto createProxy = [&](winrt::hstring const& themeResourceKey)
        -> Media::SolidColorBrush
    {
        if (!fe)
        {
            return nullptr;
        }
        std::wstring xaml =
            L"<SolidColorBrush"
            L" xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/"
            L"presentation\""
            L" Color=\"{ThemeResource " +
            std::wstring(themeResourceKey) + L"}\"/>";
        try
        {
            return Markup::XamlReader::Load(winrt::hstring(xaml))
                .try_as<Media::SolidColorBrush>();
        }
        catch (winrt::hresult_error const& ex)
        {
            Wh_Log(L"Failed to create proxy brush: %08X", ex.code());
            return nullptr;
        }
    };

    static std::atomic<uint64_t> s_proxyCounter{0};

    if (!m_tintThemeResourceKey.empty())
    {
        if (auto proxyBrush = createProxy(m_tintThemeResourceKey))
        {
            auto proxyKey = winrt::hstring(
                L"__WhBlurProxy_" +
                std::to_wstring(++s_proxyCounter));
            fe.Resources().Insert(
                winrt::box_value(proxyKey), proxyBrush);
            m_proxyBrush = proxyBrush;
            m_weakProxyElement = winrt::make_weak(fe);
            m_proxyKey = proxyKey;
            Wh_Log(L"Tint proxy brush for %s inserted with key %s",
                   m_tintThemeResourceKey.c_str(),
                   proxyKey.c_str());
        }

        if (m_proxyBrush)
        {
            m_proxyBrush.RegisterPropertyChangedCallback(
                Media::SolidColorBrush::ColorProperty(),
                [weakThis = get_weak()](auto&&, auto&&)
                {
                    if (auto self = weakThis.get())
                    {
                        Wh_Log(L"Tint theme color changed");
                        self->RefreshBrush();
                    }
                });
        }
    }

    if (!m_fallbackThemeResourceKey.empty())
    {
        if (auto proxyBrush = createProxy(m_fallbackThemeResourceKey))
        {
            auto proxyKey = winrt::hstring(
                L"__WhBlurFallbackProxy_" +
                std::to_wstring(++s_proxyCounter));
            fe.Resources().Insert(
                winrt::box_value(proxyKey), proxyBrush);
            m_fallbackProxyBrush = proxyBrush;
            if (!m_weakProxyElement.get())
            {
                m_weakProxyElement = winrt::make_weak(fe);
            }
            m_fallbackProxyKey = proxyKey;
            Wh_Log(L"Fallback proxy brush for %s inserted with key %s",
                   m_fallbackThemeResourceKey.c_str(),
                   proxyKey.c_str());
        }

        if (m_fallbackProxyBrush)
        {
            m_fallbackProxyBrush.RegisterPropertyChangedCallback(
                Media::SolidColorBrush::ColorProperty(),
                [weakThis = get_weak()](auto&&, auto&&)
                {
                    if (auto self = weakThis.get())
                    {
                        Wh_Log(L"Fallback theme color changed");
                        self->RefreshBrush();
                    }
                });
        }
    }

    if (m_fallbackColor || !m_fallbackThemeResourceKey.empty())
    {
        m_dispatcher =
            winrt::Windows::System::DispatcherQueue::GetForCurrentThread();

        try
        {
            m_uiSettings = winrt::Windows::UI::ViewManagement::UISettings();
            auto dispatcher = m_dispatcher;
            m_advancedEffectsEnabledChangedToken =
                m_uiSettings.AdvancedEffectsEnabledChanged(
                    [weakThis = get_weak(), dispatcher](auto&&, auto&&)
                    {
                        dispatcher.TryEnqueue([weakThis]
                        {
                            if (auto self = weakThis.get())
                            {
                                Wh_Log(L"AdvancedEffectsEnabled changed");
                                self->RefreshBrush();
                            }
                        });
                    });
            m_energySaverStatusChangedToken =
                winrt::Windows::System::Power::PowerManager::
                    EnergySaverStatusChanged(
                        [weakThis = get_weak(), dispatcher](auto&&, auto&&)
                        {
                            dispatcher.TryEnqueue([weakThis]
                            {
                                if (auto self = weakThis.get())
                                {
                                    Wh_Log(L"EnergySaverStatus changed");
                                    self->RefreshBrush();
                                }
                            });
                        });
        }
        catch (winrt::hresult_error const& ex)
        {
            Wh_Log(L"Failed to register fallback state listeners: %08X",
                   ex.code());
        }

        // Watch HKLM\SYSTEM\CurrentControlSet\Control\Power for changes to
        // EnergySaverState. On Windows 11 24H2+ neither the WinRT
        // PowerManager.EnergySaverStatus property nor the Win32
        // GetSystemPowerStatus.SystemStatusFlag flag reliably reflects the
        // "Always use energy saver" setting; the registry value is the only
        // signal that updates in that case. The wait callback re-arms the
        // notification and posts a brush refresh on the UI thread.
        LONG regStatus = RegOpenKeyExW(
            HKEY_LOCAL_MACHINE,
            L"SYSTEM\\CurrentControlSet\\Control\\Power", 0, KEY_NOTIFY,
            &m_powerKey);
        if (regStatus == ERROR_SUCCESS)
        {
            m_regNotifyEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
            if (m_regNotifyEvent)
            {
                regStatus = RegNotifyChangeKeyValue(m_powerKey, FALSE,
                                                   REG_NOTIFY_CHANGE_LAST_SET,
                                                   m_regNotifyEvent, TRUE);
                if (regStatus == ERROR_SUCCESS)
                {
                    if (!RegisterWaitForSingleObject(
                            &m_regWaitHandle, m_regNotifyEvent,
                            OnEnergySaverRegistryChanged, this, INFINITE,
                            WT_EXECUTEINWAITTHREAD))
                    {
                        Wh_Log(L"RegisterWaitForSingleObject failed: %lu",
                               GetLastError());
                        m_regWaitHandle = nullptr;
                    }
                }
                else
                {
                    Wh_Log(L"RegNotifyChangeKeyValue failed: %ld", regStatus);
                    CloseHandle(m_regNotifyEvent);
                    m_regNotifyEvent = nullptr;
                    RegCloseKey(m_powerKey);
                    m_powerKey = nullptr;
                }
            }
            else
            {
                Wh_Log(L"CreateEvent failed: %lu", GetLastError());
                RegCloseKey(m_powerKey);
                m_powerKey = nullptr;
            }
        }
        else
        {
            Wh_Log(L"RegOpenKeyEx for Power key failed: %ld", regStatus);
        }
    }
}

void CALLBACK XamlBlurBrush::OnEnergySaverRegistryChanged(PVOID context,
                                                          BOOLEAN)
{
    auto* self = static_cast<XamlBlurBrush*>(context);

    // Re-arm before dispatching so a rapid second change isn't dropped.
    if (self->m_powerKey && self->m_regNotifyEvent)
    {
        RegNotifyChangeKeyValue(self->m_powerKey, FALSE,
                                REG_NOTIFY_CHANGE_LAST_SET,
                                self->m_regNotifyEvent, TRUE);
    }

    if (self->m_dispatcher)
    {
        auto weakThis = self->get_weak();
        self->m_dispatcher.TryEnqueue([weakThis]
        {
            if (auto strongThis = weakThis.get())
            {
                Wh_Log(L"Power registry key changed, refreshing brush");
                strongThis->RefreshBrush();
            }
        });
    }
}

XamlBlurBrush::~XamlBlurBrush()
{
    if (m_lgRegId)
    {
        auto id = std::exchange(m_lgRegId, 0);
        lg::ThreadController::Current().Unregister(id);
    }
    m_lgSurface.Reset();
    // Tear down the registry watch first so no more callbacks can fire while
    // we close the underlying handles.
    if (m_regWaitHandle)
    {
        UnregisterWaitEx(m_regWaitHandle, INVALID_HANDLE_VALUE);
        m_regWaitHandle = nullptr;
    }
    if (m_regNotifyEvent)
    {
        CloseHandle(m_regNotifyEvent);
        m_regNotifyEvent = nullptr;
    }
    if (m_powerKey)
    {
        RegCloseKey(m_powerKey);
        m_powerKey = nullptr;
    }

    if (m_uiSettings && m_advancedEffectsEnabledChangedToken.value)
    {
        try
        {
            m_uiSettings.AdvancedEffectsEnabledChanged(
                m_advancedEffectsEnabledChangedToken);
        }
        catch (...)
        {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }

    if (m_energySaverStatusChangedToken.value)
    {
        try
        {
            winrt::Windows::System::Power::PowerManager::
                EnergySaverStatusChanged(m_energySaverStatusChangedToken);
        }
        catch (...)
        {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }

    if (auto element = m_weakProxyElement.get())
    {
        try
        {
            if (!m_proxyKey.empty())
            {
                element.Resources().Remove(winrt::box_value(m_proxyKey));
            }
            if (!m_fallbackProxyKey.empty())
            {
                element.Resources().Remove(
                    winrt::box_value(m_fallbackProxyKey));
            }
        }
        catch (...)
        {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }
}

void XamlBlurBrush::ShowLiquidGlassBrush(wuc::CompositionSurfaceBrush const& brush)
{
    if (!brush) return;
    if (!m_lgActiveBrush || CompositionBrush() != brush)
    {
        auto prev = CompositionBrush();
        m_lgActiveBrush = true;
        CompositionBrush(brush);
        if (prev && prev != brush)
        {
            try { prev.Close(); } catch (...) {}
        }
    }
}

void XamlBlurBrush::ShowStandardFallbackBrush()
{
    if (!m_lgActiveBrush && CompositionBrush())
    {
        return;
    }
    m_lgActiveBrush = false;
    m_lgSurface.shown = false;
    CompositionBrush(ShouldUseFallback() ? CreateFallbackBrush()
                                         : CreateEffectBrush());
}

void XamlBlurBrush::OnConnected()
{
    if (!CompositionBrush())
    {
        RefreshThemeTint();
        RefreshFallbackColor();

        m_lgActiveBrush = false;
        CompositionBrush(ShouldUseFallback() ? CreateFallbackBrush()
                                             : CreateEffectBrush());
    }
    if (m_liquidGlass.liquidGlass && !m_lgRegId)
    {
        auto weakThis = get_weak();
        lg::RegisteredBrush entry;
        entry.isAlive = [weakThis]() { return weakThis.get() != nullptr; };
        entry.query = [weakThis](lg::BrushConfig& outCfg,
                                 UIElement& outEl,
                                 wuc::Compositor& outComp,
                                 lg::ElementSurface*& outSurf) {
            auto self = weakThis.get();
            if (!self) return false;
            outEl = self->m_weakElement.get();
            if (!outEl) return false;
            outComp = self->m_compositor;
            outSurf = &self->m_lgSurface;
            outCfg = lg::BuildEffectiveConfig(self->m_liquidGlass, self->m_tint);
            return true;
        };
        entry.showGlass = [weakThis](wuc::CompositionSurfaceBrush const& brush) {
            if (auto self = weakThis.get()) self->ShowLiquidGlassBrush(brush);
        };
        entry.showFallback = [weakThis]() {
            if (auto self = weakThis.get()) self->ShowStandardFallbackBrush();
        };
        m_lgRegId = lg::ThreadController::Current().Register(std::move(entry));
    }
}

wuc::CompositionBrush XamlBlurBrush::CreateFallbackBrush()
{
    return m_compositor.CreateColorBrush(m_fallbackColor.value_or(m_tint));
}

wuc::CompositionBrush XamlBlurBrush::CreateEffectBrush()
{
    auto backdropBrush = m_compositor.CreateBackdropBrush();

    // Rec. 709 luma coefficients, used for saturation and luminosity.
    constexpr float kLumaR = 0.2126f;
    constexpr float kLumaG = 0.7152f;
    constexpr float kLumaB = 0.0722f;

    // 1. Blur
    auto blurEffect = winrt::make_self<GaussianBlurEffect>();
    blurEffect->Source = wuc::CompositionEffectSourceParameter(L"backdrop");
    blurEffect->BlurAmount = m_blurAmount;
    blurEffect->Name(L"BlurEffect");

    wge::IGraphicsEffectSource topOfStack = *blurEffect;

    // 2. Saturation (optional)
    if (m_tintSaturation && *m_tintSaturation != 1.0f)
    {
        float s = std::max(*m_tintSaturation, 0.0f);
        float invS = 1.0f - s;

        auto satMatrix = winrt::make_self<ColorMatrixEffect>();
        satMatrix->Source = topOfStack;

        // Standard saturation matrix: lerp between luminance and identity.
        auto& m = satMatrix->Matrix;
        m[0]  = invS * kLumaR + s; m[1]  = invS * kLumaR;     m[2]  = invS * kLumaR;     m[3]  = 0.0f;
        m[4]  = invS * kLumaG;     m[5]  = invS * kLumaG + s; m[6]  = invS * kLumaG;     m[7]  = 0.0f;
        m[8]  = invS * kLumaB;     m[9]  = invS * kLumaB;     m[10] = invS * kLumaB + s; m[11] = 0.0f;
        m[12] = 0.0f;              m[13] = 0.0f;              m[14] = 0.0f;              m[15] = 1.0f;

        satMatrix->Name(L"SaturationEffect");
        topOfStack = *satMatrix;
    }

    // 3. Luminosity (optional) - shifts pixel luminance towards the tint's
    // luminance, blended by the opacity factor.
    if (m_tintLuminosityOpacity && *m_tintLuminosityOpacity > 0.0f)
    {
        float op = std::clamp(*m_tintLuminosityOpacity, 0.0f, 1.0f);

        float tintLum = (m_tint.R / 255.0f) * kLumaR +
                        (m_tint.G / 255.0f) * kLumaG +
                        (m_tint.B / 255.0f) * kLumaB;

        auto lumMatrix = winrt::make_self<ColorMatrixEffect>();
        lumMatrix->Source = topOfStack;

        auto& m = lumMatrix->Matrix;
        m[0]  = 1.0f - (kLumaR * op); m[1]  = -(kLumaR * op);       m[2]  = -(kLumaR * op);       m[3]  = 0.0f;
        m[4]  = -(kLumaG * op);       m[5]  = 1.0f - (kLumaG * op); m[6]  = -(kLumaG * op);       m[7]  = 0.0f;
        m[8]  = -(kLumaB * op);       m[9]  = -(kLumaB * op);       m[10] = 1.0f - (kLumaB * op); m[11] = 0.0f;
        m[12] = 0.0f;                 m[13] = 0.0f;                 m[14] = 0.0f;                 m[15] = 1.0f;
        m[16] = tintLum * op;         m[17] = tintLum * op;         m[18] = tintLum * op;         m[19] = 0.0f;

        lumMatrix->Name(L"LuminosityBlend");
        topOfStack = *lumMatrix;
    }

    // 4. Noise overlay (optional) - procedural tiled noise with adjustable
    // density and opacity.
    wuc::CompositionSurfaceBrush noiseBrush{nullptr};
    if (m_noiseOpacity && *m_noiseOpacity > 0.0f)
    {
        float density = m_noiseDensity.value_or(1.0f);

        auto stream = CreateNoiseStream(density);
        auto surface =
            Media::LoadedImageSurface::StartLoadFromStream(stream);
        noiseBrush = m_compositor.CreateSurfaceBrush(surface);
        noiseBrush.Stretch(wuc::CompositionStretch::None);

        // Tile via border effect (wrap mode).
        auto borderEffect = winrt::make_self<BorderEffect>();
        borderEffect->Source =
            wuc::CompositionEffectSourceParameter(L"NoiseSource");

        // Scale all channels by opacity for premultiplied blending.
        float nOp = std::clamp(*m_noiseOpacity, 0.0f, 1.0f);

        auto opacityEffect = winrt::make_self<ColorMatrixEffect>();
        opacityEffect->Source = *borderEffect;
        // Matrix: Scale all channels by opacity (for premultiplied blending).
        opacityEffect->Matrix[0] = nOp;
        opacityEffect->Matrix[5] = nOp;
        opacityEffect->Matrix[10] = nOp;
        opacityEffect->Matrix[15] = nOp;
        opacityEffect->Name(L"NoiseOpacityEffect");

        // Composite noise over the current stack.
        auto noiseComposite = winrt::make_self<CompositeEffect>();
        noiseComposite->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
        noiseComposite->Sources.push_back(topOfStack);
        noiseComposite->Sources.push_back(*opacityEffect);
        noiseComposite->Name(L"NoiseComposite");
        topOfStack = *noiseComposite;
    }

    // 5. Tint (flood color composited over the stack).
    auto floodEffect = winrt::make_self<FloodEffect>();
    floodEffect->Color = m_tint;
    floodEffect->Name(L"FloodEffect");

    auto compositeEffect = winrt::make_self<CompositeEffect>();
    compositeEffect->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
    compositeEffect->Sources.push_back(topOfStack);
    compositeEffect->Sources.push_back(*floodEffect);

    auto factory = m_compositor.CreateEffectFactory(*compositeEffect);
    auto brush = factory.CreateBrush();

    brush.SetSourceParameter(L"backdrop", backdropBrush);

    // Bind the noise brush if we created one.
    if (noiseBrush)
    {
        brush.SetSourceParameter(L"NoiseSource", noiseBrush);
    }

    return brush;
}

void XamlBlurBrush::OnDisconnected()
{
    if (m_lgRegId)
    {
        auto id = std::exchange(m_lgRegId, 0);
        lg::ThreadController::Current().Unregister(id);
    }
    m_lgSurface.Reset();
    bool wasLg = std::exchange(m_lgActiveBrush, false);
    if (const auto brush = CompositionBrush())
    {
        if (!wasLg) brush.Close();
        CompositionBrush(nullptr);
    }
}

void XamlBlurBrush::RefreshThemeTint()
{
    if (!m_proxyBrush)
    {
        return;
    }

    m_tint = m_proxyBrush.Color();
    if (m_tintOpacity)
    {
        m_tint.A = *m_tintOpacity;
    }
}

void XamlBlurBrush::RefreshFallbackColor()
{
    if (!m_fallbackProxyBrush)
    {
        return;
    }

    m_fallbackColor = m_fallbackProxyBrush.Color();
}

bool XamlBlurBrush::ShouldUseFallback() const
{
    if (!m_fallbackColor && m_fallbackThemeResourceKey.empty())
    {
        return false;
    }

    // The HKLM\SYSTEM\CurrentControlSet\Control\Power\EnergySaverState value
    // is the only signal that consistently reflects "Always use energy saver"
    // on Windows 11 24H2+; the WinRT and Win32 power-status APIs can stay
    // stuck in the off state on those builds. 1 = enabled, 2 = disabled.
    bool energySaverActive = false;
    HKEY key{};
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SYSTEM\\CurrentControlSet\\Control\\Power", 0,
                      KEY_QUERY_VALUE, &key) == ERROR_SUCCESS)
    {
        DWORD value = 0;
        DWORD type = 0;
        DWORD size = sizeof(value);
        if (RegQueryValueExW(key, L"EnergySaverState", nullptr, &type,
                             reinterpret_cast<LPBYTE>(&value),
                             &size) == ERROR_SUCCESS &&
            type == REG_DWORD)
        {
            energySaverActive = (value == 1);
        }
        RegCloseKey(key);
    }

    // Backup for older Windows where the registry value above isn't populated.
    if (!energySaverActive)
    {
        SYSTEM_POWER_STATUS powerStatus{};
        if (GetSystemPowerStatus(&powerStatus) &&
            powerStatus.SystemStatusFlag != 0)
        {
            energySaverActive = true;
        }
    }

    bool advancedEffectsOff = false;
    if (m_uiSettings)
    {
        try
        {
            advancedEffectsOff = !m_uiSettings.AdvancedEffectsEnabled();
        }
        catch (...)
        {
            Wh_Log(L"AdvancedEffectsEnabled query failed: %08X",
                   winrt::to_hresult());
        }
    }

    return energySaverActive || advancedEffectsOff;
}

void XamlBlurBrush::RefreshBrush()
{
    m_lgSurface.dirty = true;
    if (m_lgActiveBrush)
    {
        RefreshThemeTint();
        RefreshFallbackColor();
        lg::ThreadController::Current().Wake();
        return;
    }
    if (const auto brush = CompositionBrush())
    {
        brush.Close();
        CompositionBrush(nullptr);
        OnConnected();
    }
}

// clang-format on
////////////////////////////////////////////////////////////////////////////////

// Helper functions for tracking, caching and retrying remote image loads.

// Reports true if the query itself fails, as a retry which turns out to be
// pointless is harmless, while skipping a necessary one leaves images missing.
bool HasInternetAccess() {
    try {
        auto profile = winrt::Windows::Networking::Connectivity::
            NetworkInformation::GetInternetConnectionProfile();
        return profile && profile.GetNetworkConnectivityLevel() ==
                              winrt::Windows::Networking::Connectivity::
                                  NetworkConnectivityLevel::InternetAccess;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return true;
    }
}

// The folder the remote images are cached in, empty if it's not available, in
// which case images are only ever loaded from their remote source.
const std::filesystem::path& GetImageCacheDir() {
    static const std::filesystem::path dir = []() -> std::filesystem::path {
        WCHAR storagePathBuffer[MAX_PATH];
        if (!Wh_GetModStoragePath(storagePathBuffer,
                                  ARRAYSIZE(storagePathBuffer))) {
            Wh_Log(L"Wh_GetModStoragePath failed");
            return std::filesystem::path();
        }

        auto path = std::filesystem::path{storagePathBuffer} / L"images";

        std::error_code ec;
        std::filesystem::create_directories(path, ec);
        if (!std::filesystem::is_directory(path, ec)) {
            Wh_Log(L"Failed to create %s", path.c_str());
            return std::filesystem::path();
        }

        return path;
    }();

    return dir;
}

// The cached copy of a remote image, named uniquely after its URL. Empty when
// there's no cache folder. The extension of the URL is kept so that the folder
// can be looked through.
std::filesystem::path ImageCachePath(std::wstring_view url) {
    const auto& cacheDir = GetImageCacheDir();
    if (cacheDir.empty()) {
        return std::filesystem::path();
    }

    // FNV-1a; one mod's folder, so an unlikely collision is good enough.
    uint64_t hash = 14695981039346656037ULL;
    for (wchar_t c : url) {
        hash ^= (uint16_t)c;
        hash *= 1099511628211ULL;
    }

    WCHAR hashString[17];
    swprintf_s(hashString, L"%016llx", hash);

    std::wstring name = hashString;

    auto urlPath = url.substr(0, url.find_first_of(L"?#"));
    auto extension = std::filesystem::path(urlPath).extension().native();
    if (extension.length() >= 2 && extension.length() <= 5 &&
        std::all_of(extension.begin() + 1, extension.end(), [](wchar_t c) {
            return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
                   (c >= L'0' && c <= L'9');
        })) {
        name += extension;
    }

    return cacheDir / name;
}

// XAML loads a local image through a file URI.
winrt::Windows::Foundation::Uri ImageCacheFileUri(
    const std::filesystem::path& path) {
    // Room for every character to be escaped, plus the scheme.
    std::wstring uri(path.native().size() * 3 + 16, L'\0');

    DWORD uriLength = (DWORD)uri.size();
    HRESULT hr = UrlCreateFromPath(path.c_str(), uri.data(), &uriLength, 0);
    if (FAILED(hr)) {
        Wh_Log(L"UrlCreateFromPath returned 0x%08X", hr);
        return nullptr;
    }

    uri.resize(uriLength);

    try {
        return winrt::Windows::Foundation::Uri(uri);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return nullptr;
    }
}

// The time since a file was written.
ULONGLONG FileAgeMs(std::filesystem::file_time_type writeTime) {
    auto age = std::filesystem::file_time_type::clock::now() - writeTime;

    // A file stamped in the future, e.g. after a clock change, is brand new.
    if (age.count() <= 0) {
        return 0;
    }

    return std::chrono::duration_cast<std::chrono::milliseconds>(age).count();
}

// The time since a file was written, nullopt if there's no such file.
std::optional<ULONGLONG> FileAgeMs(const std::filesystem::path& path) {
    std::error_code ec;
    auto writeTime = std::filesystem::last_write_time(path, ec);
    if (ec) {
        return std::nullopt;
    }

    return FileAgeMs(writeTime);
}

void TouchFile(const std::filesystem::path& path) {
    std::error_code ec;
    std::filesystem::last_write_time(
        path, std::filesystem::file_time_type::clock::now(), ec);
}

// Removes the files which haven't been stamped for a long time, which is what
// becomes of a theme's images once it's out of use, and of what an interrupted
// download leaves behind.
void SweepImageCache() {
    const auto& cacheDir = GetImageCacheDir();
    if (cacheDir.empty()) {
        return;
    }

    Wh_Log(L"Sweeping the image cache");

    try {
        std::error_code ec;
        for (const auto& entry :
             std::filesystem::directory_iterator(cacheDir, ec)) {
            if (!entry.is_regular_file(ec)) {
                continue;
            }

            auto writeTime = entry.last_write_time(ec);
            if (ec || FileAgeMs(writeTime) < kImageCacheMaxUnusedMs) {
                continue;
            }

            Wh_Log(L"Removing unused cached image: %s",
                   entry.path().filename().c_str());
            std::filesystem::remove(entry.path(), ec);
        }
    } catch (const std::exception& ex) {
        Wh_Log(L"Error sweeping the image cache: %S", ex.what());
    }
}

// Via a temporary file, so that a partial or failed response, which the engine
// writes before the status code is known, never becomes the cached image.
void DownloadImage(const std::wstring& url) {
    auto cachePath = ImageCachePath(url);
    if (cachePath.empty()) {
        return;
    }

    auto tempPath = cachePath;
    tempPath += L".tmp" + std::to_wstring(GetCurrentProcessId());

    bool succeeded = false;

    WH_GET_URL_CONTENT_OPTIONS options{
        .optionsSize = sizeof(options),
        .targetFilePath = tempPath.c_str(),
    };

    if (const WH_URL_CONTENT* urlContent =
            Wh_GetUrlContent(url.c_str(), &options)) {
        if (urlContent->statusCode == 200) {
            succeeded = true;
        } else {
            Wh_Log(L"Wh_GetUrlContent returned %d", urlContent->statusCode);
        }

        Wh_FreeUrlContent(urlContent);
    } else {
        Wh_Log(L"Wh_GetUrlContent failed");
    }

    std::error_code ec;

    if (succeeded) {
        auto size = std::filesystem::file_size(tempPath, ec);
        if (ec || size == 0) {
            Wh_Log(L"No downloaded file to move into place");
            succeeded = false;
        }
    }

    if (succeeded) {
        std::filesystem::rename(tempPath, cachePath, ec);
        if (ec) {
            // Another process can be reading it.
            Wh_Log(L"Failed to move %s into place", tempPath.c_str());
        }
    }

    std::filesystem::remove(tempPath, ec);
}

void ProcessImageDownloads() {
    for (;;) {
        std::wstring url;

        {
            std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

            if (g_imageDownloadStopping || g_imageDownloadQueue.empty()) {
                g_imageDownloadRunning = false;
                return;
            }

            url = std::move(g_imageDownloadQueue.front());
            g_imageDownloadQueue.pop_front();
        }

        if (url.empty()) {
            SweepImageCache();
            continue;
        }

        Wh_Log(L"Downloading image: %s", url.c_str());
        DownloadImage(url);

        std::lock_guard<std::mutex> lock(g_imageDownloadMutex);
        g_imageDownloadUrls.erase(url);
    }
}

// Must be called with g_imageDownloadMutex held, with the job it's for already
// queued.
void SubmitImageDownloadWork() {
    if (g_imageDownloadRunning) {
        return;
    }

    if (!g_imageDownloadWork) {
        g_imageDownloadWork =
            CreateThreadpoolWork([](PTP_CALLBACK_INSTANCE, PVOID,
                                    PTP_WORK) { ProcessImageDownloads(); },
                                 nullptr, nullptr);
        if (!g_imageDownloadWork) {
            Wh_Log(L"Failed to create the image download work item");
            g_imageDownloadQueue.clear();
            g_imageDownloadUrls.clear();
            return;
        }
    }

    g_imageDownloadRunning = true;
    SubmitThreadpoolWork(g_imageDownloadWork);
}

void QueueImageDownload(const std::wstring& url) {
    std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

    if (g_imageDownloadStopping) {
        return;
    }

    if (!g_imageDownloadUrls.insert(url).second) {
        return;
    }

    g_imageDownloadQueue.push_back(url);

    SubmitImageDownloadWork();
}

// Asks the download thread for a sweep, once per process. Not tied to there
// being anything to download, so that a cache which is fully up to date, and
// whose unused files nothing else removes, is swept too.
void QueueImageCacheSweep() {
    static std::once_flag once;
    std::call_once(once, []() {
        std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

        if (g_imageDownloadStopping) {
            return;
        }

        g_imageDownloadQueue.emplace_back();

        SubmitImageDownloadWork();
    });
}

// Whether the cached file of a URL failed to load, which takes the images it's
// for back to the remote address.
bool IsImageCacheRejected(const std::wstring& url) {
    std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

    return g_imageCacheRejectedUrls.contains(url);
}

void RejectImageCache(const std::wstring& url) {
    std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

    g_imageCacheRejectedUrls.insert(url);
}

void StopImageDownloads() {
    PTP_WORK work;

    {
        std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

        g_imageDownloadStopping = true;
        g_imageDownloadQueue.clear();
        g_imageDownloadUrls.clear();
        g_imageCacheRejectedUrls.clear();

        work = g_imageDownloadWork;
        g_imageDownloadWork = nullptr;
    }

    // A request which is in flight can't be cancelled, so a server which is
    // slow to answer holds up the unload for as long as it takes. Accepted as
    // it is: the alternative is letting the callback run on into a module which
    // is going away.
    if (work) {
        WaitForThreadpoolWorkCallbacks(work, TRUE);
        CloseThreadpoolWork(work);
    }
}

// The address an entry should load from: the cached file when there is one, the
// remote address otherwise. Asks for the download the answer implies.
winrt::Windows::Foundation::Uri ImageSourceUri(
    const std::shared_ptr<TrackedImage>& tracked) {
    if (!tracked->cachePath.empty() && !IsImageCacheRejected(tracked->url)) {
        if (auto age = FileAgeMs(tracked->cachePath)) {
            if (*age >= kImageCacheRefreshIntervalMs) {
                // Stamped whether or not the download gets through, so that an
                // offline machine doesn't lose the images it's using.
                TouchFile(tracked->cachePath);
                QueueImageDownload(tracked->url);
            }

            if (auto uri = ImageCacheFileUri(tracked->cachePath)) {
                return uri;
            }
        } else {
            QueueImageDownload(tracked->url);
        }
    }

    return tracked->uri;
}

// Takes the BitmapImage the style declared off a cached file which has been
// rejected, so that reapplying the value doesn't put the file which failed back
// on the target. Nothing is showing from that file, so this is the one case
// where a source is replaced without regard for what the target holds.
void RestoreRejectedImageSource(
    const std::shared_ptr<TrackedImage>& tracked,
    Media::Imaging::BitmapImage const& bitmapImage) {
    try {
        if (bitmapImage.UriSource().Equals(tracked->uri) ||
            !IsImageCacheRejected(tracked->url)) {
            return;
        }

        Wh_Log(L"Loading remote image for: %s", tracked->url.c_str());

        bitmapImage.UriSource(tracked->uri);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void StartImageRetry(const std::shared_ptr<TrackedImage>& tracked) {
    auto target = tracked->target.get();
    if (!target) {
        return;
    }

    Wh_Log(L"Retrying image load for: %s", tracked->url.c_str());

    tracked->lastRetryTick = GetTickCount64();
    tracked->retryCount++;

    // An Image element's source is a property the mod customizes, and writing
    // to it would otherwise be seen as an external change and reverted to the
    // failed source the style declared.
    bool wasModifying = g_elementPropertyModifying;
    g_elementPropertyModifying = true;

    try {
        // The cached file when a download has landed since the last attempt.
        auto uri = ImageSourceUri(tracked);
        tracked->usingCache = !uri.Equals(tracked->uri);

        Media::Imaging::BitmapImage retryImage;
        // Bypass the XAML image cache: a retry is only needed when what the
        // cache holds for the URI is a failed or missing image.
        retryImage.CreateOptions(
            tracked->createOptions |
            Media::Imaging::BitmapCreateOptions::IgnoreImageCache);
        retryImage.DecodePixelType(tracked->decodePixelType);
        retryImage.DecodePixelWidth(tracked->decodePixelWidth);
        retryImage.DecodePixelHeight(tracked->decodePixelHeight);
        retryImage.AutoPlay(tracked->autoPlay);

        // A BitmapImage is loaded by the framework as part of the tree it's
        // used in, so it has to be assigned to the target for anything to
        // happen. A new object rather than the failed one, since reassigning
        // the same URI to a BitmapImage doesn't reload it. The target's own
        // ImageOpened and ImageFailed report how this attempt went.
        target.SetValue(tracked->sourceProperty, retryImage);
        tracked->retryImage = winrt::make_weak(retryImage);

        // The URI goes last: XAML decodes an image to the size it's displayed
        // at only when the BitmapImage is already connected to the live tree by
        // the time its source is set. Setting the URI first decodes at the
        // image's natural size, which is then scaled at render time and looks
        // poor.
        retryImage.UriSource(uri);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    g_elementPropertyModifying = wasModifying;
}

// The wait before the next attempt of an image which has been retried
// `retryCount` times.
ULONGLONG ImageRetryDelayMs(int retryCount) {
    return kImageRetryBaseDelayMs
           << std::clamp(retryCount - 1, 0, kImageRetryMaxBackoffShift);
}

void ScheduleImageLoadRetryOnCurrentThread(ULONGLONG delayMs, bool reschedule);

// Retries every image which is due, and arms the next round for the earliest
// image which isn't, so that a failed image recovers on its own instead of
// waiting for something external to start a round.
void RetryFailedImageLoadsOnCurrentThread() {
    if (!g_initializedForThread) {
        return;
    }

    Wh_Log(L"Retrying failed image loads on current thread");

    auto& images = g_trackedImagesForThread.images;

    std::erase_if(images,
                  [](const auto& tracked) { return !tracked->target.get(); });

    // Copy the entries before iterating: a retry can raise image events, and
    // their handlers modify the entries.
    std::vector<std::shared_ptr<TrackedImage>> snapshot(images.begin(),
                                                        images.end());

    ULONGLONG tick = GetTickCount64();

    ULONGLONG nextRoundDelay = 0;
    auto armNextRoundIn = [&nextRoundDelay](ULONGLONG delay) {
        if (!nextRoundDelay || delay < nextRoundDelay) {
            nextRoundDelay = delay;
        }
    };

    for (const auto& tracked : snapshot) {
        if (tracked->loaded) {
            continue;
        }

        ULONGLONG remaining = 0;

        if (tracked->lastRetryTick) {
            ULONGLONG sinceLastRetry = tick - tracked->lastRetryTick;
            if (sinceLastRetry >= kImageRetryMaxDelayMs) {
                tracked->retryCount = 0;
            } else {
                ULONGLONG delay = ImageRetryDelayMs(tracked->retryCount);
                if (sinceLastRetry < delay) {
                    remaining = delay - sinceLastRetry;
                }
            }
        }

        // An image which ran out of attempts is left to a network status
        // change, which is what the count starting over is for.
        if (tracked->retryCount >= kImageRetryMaxCount) {
            continue;
        }

        if (remaining) {
            armNextRoundIn(remaining);
            continue;
        }

        StartImageRetry(tracked);

        if (tracked->retryCount < kImageRetryMaxCount) {
            armNextRoundIn(ImageRetryDelayMs(tracked->retryCount));
        }
    }

    if (nextRoundDelay) {
        ScheduleImageLoadRetryOnCurrentThread(nextRoundDelay,
                                              /*reschedule=*/false);
    }
}

// Runs a retry round in `delayMs`. A round which is already scheduled is kept
// if it's due sooner, unless `reschedule` moves it to the new time.
void ScheduleImageLoadRetryOnCurrentThread(ULONGLONG delayMs, bool reschedule) {
    if (!g_initializedForThread) {
        return;
    }

    auto& state = g_trackedImagesForThread;

    ULONGLONG dueTick = GetTickCount64() + delayMs;

    if (!reschedule && state.retryDueTick && state.retryDueTick <= dueTick) {
        return;
    }

    try {
        if (!state.retryTimer) {
            if (!state.dispatcher) {
                return;
            }

            state.retryTimer = state.dispatcher.CreateTimer();
            state.retryTimer.IsRepeating(false);
            state.retryTimerTickRevoker = state.retryTimer.Tick(
                winrt::auto_revoke,
                [](winrt::Windows::System::DispatcherQueueTimer const&,
                   winrt::Windows::Foundation::IInspectable const&) {
                    g_trackedImagesForThread.retryDueTick = 0;
                    RetryFailedImageLoadsOnCurrentThread();
                });
        }

        state.retryTimer.Stop();
        state.retryTimer.Interval(std::chrono::milliseconds{delayMs});
        state.retryTimer.Start();
        state.retryDueTick = dueTick;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

// Counts a callback which is about to be handed to code outside the mod for as
// long as the returned reference is alive, so that StopImageLoadRetries waits
// for it whether it ends up running or being dropped. Null once the retries
// have been stopped, which is the caller's cue not to hand it over at all.
std::shared_ptr<void> TrackImageRetryCallback() {
    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        if (!g_imageRetryActive) {
            return nullptr;
        }

        g_imageRetryPendingCallbacks++;
    }

    // The pointer is only a non-null tag; the deleter is what the reference is
    // for, and it runs whether the shared_ptr is destroyed or its construction
    // throws.
    return std::shared_ptr<void>(&g_imageRetryPendingCallbacks, [](void*) {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        g_imageRetryPendingCallbacks--;

        // Under the lock, since the module can be freed as soon as the waiter
        // sees the count drop.
        g_imageRetryPendingCallbacksCv.notify_all();
    });
}

void ScheduleImageLoadRetryOnAllUiThreads() {
    // Losing connectivity raises a network status event just like gaining it
    // does, and there's nothing to retry with no internet access.
    if (!HasInternetAccess()) {
        Wh_Log(L"No internet access, not retrying image loads");
        return;
    }

    std::vector<winrt::Windows::System::DispatcherQueue> dispatchers;
    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        if (!g_imageRetryActive) {
            return;
        }

        for (auto& weakDispatcher : g_imageRetryDispatchers) {
            if (auto dispatcher = weakDispatcher.get()) {
                dispatchers.push_back(dispatcher);
            }
        }

        std::erase_if(g_imageRetryDispatchers, [](const auto& weakDispatcher) {
            return !weakDispatcher.get();
        });
    }

    for (auto& dispatcher : dispatchers) {
        auto callbackRef = TrackImageRetryCallback();
        if (!callbackRef) {
            return;
        }

        try {
            dispatcher.TryEnqueue([callbackRef]() {
                ScheduleImageLoadRetryOnCurrentThread(kNetworkChangeDebounceMs,
                                                      /*reschedule=*/true);
            });
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error dispatching retry to UI thread %08X: %s", ex.code(),
                   ex.message().c_str());
        }
    }
}

void OnNetworkStatusChanged(
    winrt::Windows::Foundation::IInspectable const& sender) {
    Wh_Log(L">");

    // Runs on a Windows Runtime thread pool thread, where the connectivity
    // query is allowed and doesn't hold up a UI thread.
    ScheduleImageLoadRetryOnAllUiThreads();
}

// Must not be called with g_imageRetryMutex held.
winrt::event_token RegisterNetworkStatusChangedHandler() {
    // Removing the handler doesn't wait for an invocation which is already in
    // flight, and the event source releases the handler, which is mod code,
    // only after that invocation. The handler holds the reference so that it
    // covers both.
    auto callbackRef = TrackImageRetryCallback();
    if (!callbackRef) {
        return {};
    }

    try {
        auto token = winrt::Windows::Networking::Connectivity::
            NetworkInformation::NetworkStatusChanged(
                [callbackRef](
                    winrt::Windows::Foundation::IInspectable const& sender) {
                    OnNetworkStatusChanged(sender);
                });
        Wh_Log(L"Registered global network status change handler");
        return token;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error registering network status handler %08X: %s", ex.code(),
               ex.message().c_str());
        return {};
    }
}

// Must not be called with g_imageRetryMutex held.
void UnregisterNetworkStatusChangedHandler(winrt::event_token token) {
    try {
        winrt::Windows::Networking::Connectivity::NetworkInformation::
            NetworkStatusChanged(token);
        Wh_Log(L"Unregistered global network status change handler");
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error unregistering network status handler %08X: %s",
               ex.code(), ex.message().c_str());
    }
}

void StopImageLoadRetries() {
    winrt::event_token token;

    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        // Makes any handler which acquires the mutex from here on return
        // early, which is what stops the retries. Removing the handler only
        // stops further invocations.
        g_imageRetryActive = false;
        g_imageRetryStopping = true;

        token = g_networkStatusChangedToken;
        g_networkStatusChangedToken = {};

        g_imageRetryDispatchers.clear();
    }

    if (token) {
        UnregisterNetworkStatusChangedHandler(token);
    }

    // The module is freed once the mod is uninitialized, so the callbacks which
    // are already on their way into it are let through first. What they wait on
    // is a connectivity query and a dispatcher pass of a UI thread, and the
    // uninitialization which follows depends on those threads running anyway.
    // A callback still returns through mod code after dropping its reference,
    // which the rest of the uninitialization is left to outlast.
    std::unique_lock<std::mutex> lock(g_imageRetryMutex);
    g_imageRetryPendingCallbacksCv.wait(
        lock, [] { return g_imageRetryPendingCallbacks == 0; });
}

// Drops the calling thread from the dispatcher registry, and stops the retries
// altogether once the last thread is out of it.
void StopImageLoadRetriesForCurrentThread() {
    auto dispatcher = g_trackedImagesForThread.dispatcher;
    if (!dispatcher) {
        return;
    }

    g_trackedImagesForThread.dispatcher = nullptr;

    winrt::event_token token;

    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        std::erase_if(g_imageRetryDispatchers, [&dispatcher](
                                                   const auto& weakDispatcher) {
            auto registeredDispatcher = weakDispatcher.get();
            return !registeredDispatcher || registeredDispatcher == dispatcher;
        });

        if (!g_imageRetryDispatchers.empty()) {
            return;
        }

        // What StopImageLoadRetries does, kept under the lock which found the
        // registry empty so that a thread which registers in between isn't
        // stopped as well.
        g_imageRetryActive = false;

        token = g_networkStatusChangedToken;
        g_networkStatusChangedToken = {};
    }

    if (token) {
        UnregisterNetworkStatusChangedHandler(token);
    }
}

Media::Imaging::BitmapImage SetupImageTracking(
    DependencyObject const& target,
    DependencyProperty const& sourceProperty,
    Media::Imaging::BitmapImage const& bitmapImage,
    winrt::Windows::Foundation::Uri const& uri) {
    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        if (g_imageRetryStopping) {
            return nullptr;
        }
    }

    auto& images = g_trackedImagesForThread.images;

    std::erase_if(images,
                  [](const auto& tracked) { return !tracked->target.get(); });

    auto it = std::find_if(images.begin(), images.end(),
                           [&target](const auto& tracked) {
                               if (auto trackedTarget = tracked->target.get()) {
                                   return trackedTarget == target;
                               }
                               return false;
                           });

    if (it != images.end()) {
        // Resolved style values are cached, so the same source object is
        // applied to many targets and reapplied on every visual state change.
        // Keep the retry state which was collected so far unless the source
        // changed.
        if ((*it)->uri.Equals(uri)) {
            RestoreRejectedImageSource(*it, bitmapImage);

            // A declared image which shows nothing has typically failed, and
            // isn't loaded again by being reapplied, so it would blank a retry
            // image which has loaded since, or cut short one which is still
            // loading. The target keeps its retry image instead.
            Media::Imaging::BitmapImage retryImage{nullptr};
            if (bitmapImage.PixelWidth() == 0) {
                retryImage = (*it)->retryImage.get();
            }
            auto const& applied = retryImage ? retryImage : bitmapImage;

            // The image being applied is what a load failure is judged by, and
            // what decides whether the target has an image.
            (*it)->usingCache = !applied.UriSource().Equals(uri);

            bool wasLoaded = (*it)->loaded;
            (*it)->loaded = applied.PixelWidth() != 0;

            // Nothing else starts a round for a target which loses its image
            // this way: the value may have failed already, which raises no
            // further event.
            if (wasLoaded && !(*it)->loaded) {
                ScheduleImageLoadRetryOnCurrentThread(kImageRetryBaseDelayMs,
                                                      /*reschedule=*/false);
            }
            return retryImage;
        }

        images.erase(it);
    }

    Wh_Log(L"Tracking %s with remote image source: %s",
           winrt::get_class_name(target).c_str(), uri.RawUri().c_str());

    auto tracked = std::make_shared<TrackedImage>();
    tracked->target = winrt::make_weak(target);
    tracked->sourceProperty = sourceProperty;
    tracked->uri = uri;
    tracked->url = std::wstring(uri.RawUri());
    tracked->cachePath = ImageCachePath(tracked->url);

    if (!tracked->cachePath.empty()) {
        QueueImageCacheSweep();
    }

    try {
        tracked->decodePixelWidth = bitmapImage.DecodePixelWidth();
        tracked->decodePixelHeight = bitmapImage.DecodePixelHeight();
        tracked->decodePixelType = bitmapImage.DecodePixelType();
        tracked->createOptions = bitmapImage.CreateOptions();
        tracked->autoPlay = bitmapImage.AutoPlay();
        // A load which completed before tracking started raises no further
        // event, so the decoded size is what tells an image that's there from
        // one that isn't. An image which is still loading counts as missing,
        // which at worst costs a redundant download.
        tracked->loaded = bitmapImage.PixelWidth() != 0;

        // The cached file when there is one, and a download asked for when
        // there isn't.
        auto sourceUri = ImageSourceUri(tracked);

        // Assigned to the BitmapImage the style declared rather than to a new
        // object, so that the value the element customization state knows stays
        // the one which is applied and nothing looks like an external change.
        // Only while the image isn't showing anything: swapping a source which
        // is would blank its targets for the length of a load, and the file is
        // there for the next process either way.
        if (!tracked->loaded && !sourceUri.Equals(bitmapImage.UriSource())) {
            bool fromCache = !sourceUri.Equals(uri);
            Wh_Log(L"Loading %s image for: %s",
                   fromCache ? L"cached" : L"remote", tracked->url.c_str());

            // Recorded before the substitution, so that a source which was
            // pointed at a cached file is never one no entry can be recovered
            // from.
            if (fromCache) {
                g_imageCacheUriRemotes.insert_or_assign(
                    std::wstring(sourceUri.RawUri()), uri);
            }

            bitmapImage.UriSource(sourceUri);
        }

        tracked->usingCache = !bitmapImage.UriSource().Equals(uri);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    std::weak_ptr<TrackedImage> trackedWeak = tracked;

    auto onImageFailed = [trackedWeak](
                             winrt::Windows::Foundation::IInspectable const&,
                             ExceptionRoutedEventArgs const& e) {
        auto tracked = trackedWeak.lock();
        if (!tracked) {
            return;
        }

        Wh_Log(L"Image load failed for: %s, error: %s", tracked->url.c_str(),
               e.ErrorMessage().c_str());

        tracked->loaded = false;

        // A cached file which doesn't decode is dropped, taking every image the
        // URL is for back to the remote address and fetching the file once
        // more, in case it was left incomplete, for the next process. The
        // declared source is pointed back at the remote address by the next
        // apply, rather than from here, so that a source isn't swapped from
        // within the event which reports how loading it went.
        if (tracked->usingCache) {
            Wh_Log(L"Dropping the cached image which failed to load");

            tracked->usingCache = false;
            RejectImageCache(tracked->url);

            std::error_code ec;
            std::filesystem::remove(tracked->cachePath, ec);

            QueueImageDownload(tracked->url);
        }

        // Waiting for the base delay coalesces the failures of a batch of
        // images into a single round, and keeps the retries off the burst of
        // requests the failures came from.
        ScheduleImageLoadRetryOnCurrentThread(kImageRetryBaseDelayMs,
                                              /*reschedule=*/false);
    };

    auto onImageOpened = [trackedWeak](
                             winrt::Windows::Foundation::IInspectable const&,
                             RoutedEventArgs const&) {
        auto tracked = trackedWeak.lock();
        if (!tracked) {
            return;
        }

        Wh_Log(L"Image loaded for: %s", tracked->url.c_str());

        tracked->loaded = true;
        tracked->retryCount = 0;
        tracked->lastRetryTick = 0;
    };

    if (auto brush = target.try_as<Media::ImageBrush>()) {
        tracked->brushImageFailedRevoker =
            brush.ImageFailed(winrt::auto_revoke, onImageFailed);
        tracked->brushImageOpenedRevoker =
            brush.ImageOpened(winrt::auto_revoke, onImageOpened);
    } else if (auto image = target.try_as<Controls::Image>()) {
        tracked->elementImageFailedRevoker =
            image.ImageFailed(winrt::auto_revoke, onImageFailed);
        tracked->elementImageOpenedRevoker =
            image.ImageOpened(winrt::auto_revoke, onImageOpened);
    }

    images.push_back(std::move(tracked));

    bool registerHandler = false;

    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        // Checked again, since StopImageLoadRetries runs on another thread.
        if (g_imageRetryStopping) {
            return nullptr;
        }

        g_imageRetryActive = true;

        if (!g_trackedImagesForThread.dispatcher) {
            try {
                auto dispatcher = winrt::Windows::System::DispatcherQueue::
                    GetForCurrentThread();
                if (dispatcher) {
                    g_trackedImagesForThread.dispatcher = dispatcher;
                    g_imageRetryDispatchers.push_back(
                        winrt::make_weak(dispatcher));
                    Wh_Log(
                        L"Registered UI thread dispatcher for network retry");
                }
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"Error getting dispatcher for current thread %08X: %s",
                       ex.code(), ex.message().c_str());
            }
        }

        if (!g_networkStatusChangedToken &&
            !g_networkStatusChangedRegistering) {
            g_networkStatusChangedRegistering = true;
            registerHandler = true;
        }
    }

    if (!registerHandler) {
        return nullptr;
    }

    winrt::event_token token = RegisterNetworkStatusChangedHandler();

    bool stopped;

    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        g_networkStatusChangedRegistering = false;

        stopped = !g_imageRetryActive;
        if (!stopped) {
            g_networkStatusChangedToken = token;
        }
    }

    // StopImageLoadRetries ran while the handler was being registered, so it
    // found no token to remove.
    if (stopped && token) {
        UnregisterNetworkStatusChangedHandler(token);
    }

    return nullptr;
}

// Tracks the target if the image source is a remote URL, which can fail to
// load and is worth caching. Returns the image to apply in place of
// `imageSource`, null if it's `imageSource` itself.
Media::Imaging::BitmapImage TrackIfRemoteImageSource(
    DependencyObject const& target,
    DependencyProperty const& sourceProperty,
    winrt::Windows::Foundation::IInspectable const& imageSource) {
    auto bitmapImage = imageSource.try_as<Media::Imaging::BitmapImage>();
    if (!bitmapImage) {
        return nullptr;
    }

    auto uri = bitmapImage.UriSource();
    if (!uri) {
        return nullptr;
    }

    auto scheme = uri.SchemeName();
    if (scheme == L"file") {
        // A cached file which was substituted for its remote address, by which
        // the entry is identified. A style value is shared by many targets, so
        // the substitution a previous target's entry made is what the rest of
        // them are given.
        auto it = g_imageCacheUriRemotes.find(std::wstring(uri.RawUri()));
        if (it == g_imageCacheUriRemotes.end()) {
            return nullptr;
        }

        uri = it->second;
    } else if (scheme != L"http" && scheme != L"https") {
        return nullptr;
    }

    return SetupImageTracking(target, sourceProperty, bitmapImage, uri);
}

// Stops tracking the image which the target shows through `sourceProperty`.
void UntrackImageTarget(DependencyObject const& target,
                        DependencyProperty const& sourceProperty) {
    std::erase_if(g_trackedImagesForThread.images, [&](const auto& tracked) {
        return tracked->sourceProperty == sourceProperty &&
               tracked->target.get() == target;
    });
}

// Whether `value` is the image a retry assigned to the target's
// `sourceProperty`.
bool IsImageRetryValue(DependencyObject const& target,
                       DependencyProperty const& sourceProperty,
                       winrt::Windows::Foundation::IInspectable const& value) {
    if (!value) {
        return false;
    }

    const auto& images = g_trackedImagesForThread.images;
    return std::any_of(images.begin(), images.end(), [&](const auto& tracked) {
        return tracked->sourceProperty == sourceProperty &&
               tracked->retryImage.get() == value &&
               tracked->target.get() == target;
    });
}

// Returns the value written, UnsetValue for a clear, so that callers can
// record what they applied. Reading it back is not an option: while a visual
// state has a setter on the property, ReadLocalValue keeps reporting the value
// from before that state rather than the one written.
winrt::Windows::Foundation::IInspectable SetOrClearValue(
    DependencyObject elementDo,
    DependencyProperty property,
    const PropertyOverrideValue& overrideValue,
    bool initialApply = false,
    bool styleValue = true) {
    winrt::Windows::Foundation::IInspectable value;
    if (auto* inspectable =
            std::get_if<winrt::Windows::Foundation::IInspectable>(
                &overrideValue)) {
        value = *inspectable;
    } else if (auto* blurBrushParams =
                   std::get_if<XamlBlurBrushParams>(&overrideValue)) {
        if (auto uiElement = elementDo.try_as<UIElement>()) {
            value = winrt::make<XamlBlurBrush>(
                uiElement, blurBrushParams->blurAmount, blurBrushParams->tint,
                blurBrushParams->tintOpacity,
                winrt::hstring(blurBrushParams->tintThemeResourceKey),
                blurBrushParams->tintLuminosityOpacity,
                blurBrushParams->tintSaturation, blurBrushParams->noiseOpacity,
                blurBrushParams->noiseDensity, blurBrushParams->fallbackColor,
                winrt::hstring(blurBrushParams->fallbackThemeResourceKey),
                blurBrushParams->liquidGlass);
        } else {
            Wh_Log(L"Can't get UIElement for blur brush");
            return nullptr;
        }
    } else {
        Wh_Log(L"Unsupported override value");
        return nullptr;
    }

    // If customized before
    // `winrt::Taskbar::implementation::TaskbarBackground::OnApplyTemplate` is
    // executed, it can lead to a crash, or the customization may be overridden.
    // See:
    // https://github.com/ramensoftware/windows-11-taskbar-styling-guide/issues/4
    if (winrt::get_class_name(elementDo) ==
            L"Windows.UI.Xaml.Shapes.Rectangle" &&
        elementDo.as<FrameworkElement>().Name() == L"BackgroundFill" &&
        property == Shapes::Shape::FillProperty()) {
        auto it = std::find_if(g_delayedBackgroundFillSet.begin(),
                               g_delayedBackgroundFillSet.end(),
                               [&elementDo](const auto& it) {
                                   if (auto elementDoIter = it.first.get()) {
                                       return elementDoIter == elementDo;
                                   }
                                   return false;
                               });

        if (value != DependencyProperty::UnsetValue() && initialApply &&
            it == g_delayedBackgroundFillSet.end()) {
            Wh_Log(L"Delaying SetValue for BackgroundFill");
            auto asyncOp = elementDo.Dispatcher().TryRunAsync(
                winrt::Windows::UI::Core::CoreDispatcherPriority::High,
                [elementDo, property, value]() {
                    Wh_Log(L"Running delayed SetValue for BackgroundFill");
                    g_elementPropertyModifying = true;
                    try {
                        elementDo.SetValue(property, value);
                    } catch (winrt::hresult_error const& ex) {
                        Wh_Log(L"Error %08X: %s", ex.code(),
                               ex.message().c_str());
                    }
                    g_elementPropertyModifying = false;
                    std::erase_if(g_delayedBackgroundFillSet,
                                  [&elementDo](const auto& it) {
                                      if (auto elementDoIter = it.first.get()) {
                                          return elementDoIter == elementDo;
                                      }
                                      return false;
                                  });
                });
            g_delayedBackgroundFillSet.emplace_back(elementDo,
                                                    std::move(asyncOp));
            return value;
        } else if (it != g_delayedBackgroundFillSet.end()) {
            Wh_Log(L"Canceling delayed SetValue for BackgroundFill");
            it->second.Cancel();
            g_delayedBackgroundFillSet.erase(it);
        }
    }

    if (value == DependencyProperty::UnsetValue()) {
        Wh_Log(L"Clearing property value");
        try {
            elementDo.ClearValue(property);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
        return value;
    }

    Wh_Log(L"Setting property value %s",
           value ? winrt::get_class_name(value).c_str() : L"(null)");

    // Track a remote image source for retry on network reconnection. A style
    // can declare one as the ImageBrush a property is set to (e.g. Background),
    // as the ImageSource of an ImageBrush it targets, or as the Source of an
    // Image element. A value being restored isn't tracked: it's the app's own,
    // and during uninitialization tracking it would register handlers which
    // outlive the mod.
    if (styleValue) {
        if (auto imageBrush = value.try_as<Media::ImageBrush>()) {
            TrackIfRemoteImageSource(imageBrush,
                                     Media::ImageBrush::ImageSourceProperty(),
                                     imageBrush.ImageSource());
        } else if (auto imageBrush = elementDo.try_as<Media::ImageBrush>()) {
            if (property == Media::ImageBrush::ImageSourceProperty()) {
                if (auto retryImage =
                        TrackIfRemoteImageSource(imageBrush, property, value)) {
                    value = retryImage;
                }
            }
        } else if (auto image = elementDo.try_as<Controls::Image>()) {
            if (property == Controls::Image::SourceProperty()) {
                if (auto retryImage =
                        TrackIfRemoteImageSource(image, property, value)) {
                    value = retryImage;
                }
            }
        }
    }

    // This might fail. See `ReadLocalValueWithWorkaround` for an example (which
    // we now handle but there might be other cases).
    try {
        // `setter.Value()` returns font weight as an int. Using it with
        // `SetValue` results in the following error: 0x80004002 (No such
        // interface supported). Box it as `Windows.UI.Text.FontWeight` as a
        // workaround.
        if (property == Controls::TextBlock::FontWeightProperty() ||
            property == Controls::Control::FontWeightProperty() ||
            property == Controls::RichTextBlock::FontWeightProperty() ||
            property == Controls::FontIcon::FontWeightProperty() ||
            property == Controls::FontIconSource::FontWeightProperty() ||
            property == Controls::ContentPresenter::FontWeightProperty()) {
            auto valueInt = value.try_as<int>();
            if (valueInt && *valueInt >= std::numeric_limits<uint16_t>::min() &&
                *valueInt <= std::numeric_limits<uint16_t>::max()) {
                value = winrt::box_value(winrt::Windows::UI::Text::FontWeight{
                    static_cast<uint16_t>(*valueInt)});
            }
        }

        // A Grid treats row and column definitions as its own only while it's
        // their parent, which setting a collection parsed from a style doesn't
        // make it: ActualWidth/ActualHeight read 0, and changing a definition
        // doesn't update the layout. SetValue does take over a collection which
        // another Grid created, so the value is copied into a scratch Grid's
        // collection, kept alive through the SetValue call below.
        // A collection being restored is the Grid's own and goes back as is.
        Controls::Grid definitionsCloneOwner{nullptr};
        if (styleValue) {
            if (auto sourceColumns =
                    value.try_as<Controls::ColumnDefinitionCollection>()) {
                definitionsCloneOwner = Controls::Grid{};
                auto clonedColumns = definitionsCloneOwner.ColumnDefinitions();
                for (auto const& column : sourceColumns) {
                    Controls::ColumnDefinition clonedColumn;
                    clonedColumn.Width(column.Width());
                    clonedColumn.MinWidth(column.MinWidth());
                    clonedColumn.MaxWidth(column.MaxWidth());
                    clonedColumns.Append(clonedColumn);
                }
                value = clonedColumns;
            } else if (auto sourceRows =
                           value.try_as<Controls::RowDefinitionCollection>()) {
                definitionsCloneOwner = Controls::Grid{};
                auto clonedRows = definitionsCloneOwner.RowDefinitions();
                for (auto const& row : sourceRows) {
                    Controls::RowDefinition clonedRow;
                    clonedRow.Height(row.Height());
                    clonedRow.MinHeight(row.MinHeight());
                    clonedRow.MaxHeight(row.MaxHeight());
                    clonedRows.Append(clonedRow);
                }
                value = clonedRows;
            }
        }

        elementDo.SetValue(property, value);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    return value;
}

// https://stackoverflow.com/a/5665377
std::wstring EscapeXmlAttribute(std::wstring_view data) {
    std::wstring buffer;
    buffer.reserve(data.size());
    for (const auto c : data) {
        switch (c) {
            case '&':
                buffer.append(L"&amp;");
                break;
            case '\"':
                buffer.append(L"&quot;");
                break;
            // case '\'':
            //     buffer.append(L"&apos;");
            //     break;
            case '<':
                buffer.append(L"&lt;");
                break;
            case '>':
                buffer.append(L"&gt;");
                break;
            default:
                buffer.push_back(c);
                break;
        }
    }

    return buffer;
}

// https://stackoverflow.com/a/54364173
std::wstring_view TrimStringView(std::wstring_view s) {
    s.remove_prefix(std::min(s.find_first_not_of(L" \t\r\v\n"), s.size()));
    s.remove_suffix(
        std::min(s.size() - s.find_last_not_of(L" \t\r\v\n") - 1, s.size()));
    return s;
}

// https://stackoverflow.com/a/46931770
std::vector<std::wstring_view> SplitStringView(std::wstring_view s,
                                               std::wstring_view delimiter) {
    size_t pos_start = 0, pos_end, delim_len = delimiter.length();
    std::wstring_view token;
    std::vector<std::wstring_view> res;

    while ((pos_end = s.find(delimiter, pos_start)) !=
           std::wstring_view::npos) {
        token = s.substr(pos_start, pos_end - pos_start);
        pos_start = pos_end + delim_len;
        res.push_back(token);
    }

    res.push_back(s.substr(pos_start));
    return res;
}

// Locale-independent std::stof. Skips leading whitespace and a plus sign, and
// ignores trailing characters. Throws if there's no number to parse.
float ParseFloatInvariant(std::wstring_view sv) {
    sv = TrimStringView(sv);
    if (sv.starts_with(L'+')) {
        sv.remove_prefix(1);
    }

    std::string narrow;
    narrow.reserve(sv.size());
    for (auto c : sv) {
        if (c > 127) {
            break;
        }
        narrow.push_back(static_cast<char>(c));
    }

    float result = 0;
    auto [ptr, ec] =
        std::from_chars(narrow.data(), narrow.data() + narrow.size(), result);
    if (ec != std::errc{}) {
        throw std::runtime_error("Invalid float value");
    }
    return result;
}

std::optional<PropertyOverrideValue> ParseNonXamlPropertyOverrideValue(
    std::wstring_view stringValue) {
    // Example:
    // <WindhawkBlur BlurAmount="10" TintColor="#FFFF0000"/>

    auto substr = TrimStringView(stringValue);

    constexpr auto kWindhawkBlurPrefix = L"<WindhawkBlur "sv;
    constexpr auto kWindhawkLiquidGlassPrefix = L"<WindhawkLiquidGlass "sv;
    lg::ElementOverrides liquidGlassOv;
    if (substr.starts_with(kWindhawkLiquidGlassPrefix)) {
        liquidGlassOv.liquidGlass = true;
        substr = substr.substr(std::size(kWindhawkLiquidGlassPrefix));
    } else if (substr.starts_with(kWindhawkBlurPrefix)) {
        substr = substr.substr(std::size(kWindhawkBlurPrefix));
    } else {
        return std::nullopt;
    }
    Wh_Log(L"%.*s", static_cast<int>(substr.length()), substr.data());

    constexpr auto kWindhawkBlurSuffix = L"/>"sv;
    if (!substr.ends_with(kWindhawkBlurSuffix)) {
        throw std::runtime_error("WindhawkBlur: Bad suffix");
    }
    substr = substr.substr(0, substr.size() - std::size(kWindhawkBlurSuffix));

    bool pendingTintColorThemeResource = false;
    bool pendingFallbackColorThemeResource = false;
    std::wstring tintThemeResourceKey;
    std::wstring fallbackThemeResourceKey;
    winrt::Windows::UI::Color tint{};
    std::optional<winrt::Windows::UI::Color> fallbackColor;
    float tintOpacity = std::numeric_limits<float>::quiet_NaN();
    float tintLuminosityOpacity = std::numeric_limits<float>::quiet_NaN();
    float tintSaturation = std::numeric_limits<float>::quiet_NaN();
    float noiseOpacity = std::numeric_limits<float>::quiet_NaN();
    float noiseDensity = std::numeric_limits<float>::quiet_NaN();
    float blurAmount = 0;

    constexpr auto kTintColorThemeResourcePrefix =
        L"TintColor=\"{ThemeResource"sv;
    constexpr auto kTintColorThemeResourceSuffix = L"}\""sv;
    constexpr auto kTintColorPrefix = L"TintColor=\"#"sv;
    constexpr auto kTintOpacityPrefix = L"TintOpacity=\""sv;
    constexpr auto kTintLuminosityOpacityPrefix = L"TintLuminosityOpacity=\""sv;
    constexpr auto kTintSaturationPrefix = L"TintSaturation=\""sv;
    constexpr auto kNoiseOpacityPrefix = L"NoiseOpacity=\""sv;
    constexpr auto kNoiseDensityPrefix = L"NoiseDensity=\""sv;
    constexpr auto kBlurAmountPrefix = L"BlurAmount=\""sv;
    constexpr auto kFallbackColorThemeResourcePrefix =
        L"FallbackColor=\"{ThemeResource"sv;
    constexpr auto kFallbackColorThemeResourceSuffix = L"}\""sv;
    constexpr auto kFallbackColorPrefix = L"FallbackColor=\"#"sv;
    constexpr auto kLiquidGlassAttrPrefix = L"LiquidGlass=\""sv;
    constexpr auto kEdgeStyleAttrPrefix = L"EdgeStyle=\""sv;
    constexpr auto kEdgeDepthAttrPrefix = L"EdgeDepth=\""sv;
    constexpr auto kRefractionStrengthAttrPrefix = L"RefractionStrength=\""sv;
    constexpr auto kRimGlowAttrPrefix = L"RimGlow=\""sv;
    constexpr auto kBrightnessLimitAttrPrefix = L"BrightnessLimit=\""sv;
    for (const auto prop : SplitStringView(substr, L" ")) {
        const auto propSubstr = TrimStringView(prop);
        if (propSubstr.empty()) {
            continue;
        }

        Wh_Log(L"  %.*s", static_cast<int>(propSubstr.length()),
               propSubstr.data());

        if (pendingTintColorThemeResource) {
            if (!propSubstr.ends_with(kTintColorThemeResourceSuffix)) {
                throw std::runtime_error(
                    "WindhawkBlur: Invalid TintColor theme resource syntax");
            }

            pendingTintColorThemeResource = false;

            tintThemeResourceKey = propSubstr.substr(
                0,
                propSubstr.size() - std::size(kTintColorThemeResourceSuffix));

            continue;
        }

        if (pendingFallbackColorThemeResource) {
            if (!propSubstr.ends_with(kFallbackColorThemeResourceSuffix)) {
                throw std::runtime_error(
                    "WindhawkBlur: Invalid FallbackColor theme resource "
                    "syntax");
            }

            pendingFallbackColorThemeResource = false;

            fallbackThemeResourceKey = propSubstr.substr(
                0, propSubstr.size() -
                       std::size(kFallbackColorThemeResourceSuffix));

            continue;
        }

        if (propSubstr == kTintColorThemeResourcePrefix) {
            pendingTintColorThemeResource = true;
            continue;
        }

        if (propSubstr == kFallbackColorThemeResourcePrefix) {
            pendingFallbackColorThemeResource = true;
            continue;
        }

        if (propSubstr.starts_with(kTintColorPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintColorPrefix),
                propSubstr.size() - std::size(kTintColorPrefix) - 1);

            bool hasAlpha;
            switch (valStr.size()) {
                case 6:
                    hasAlpha = false;
                    break;
                case 8:
                    hasAlpha = true;
                    break;
                default:
                    throw std::runtime_error(
                        "WindhawkBlur: Unsupported TintColor value");
            }

            auto valNum = std::stoul(std::wstring(valStr), nullptr, 16);
            uint8_t a = hasAlpha ? HIBYTE(HIWORD(valNum)) : 255;
            uint8_t r = LOBYTE(HIWORD(valNum));
            uint8_t g = HIBYTE(LOWORD(valNum));
            uint8_t b = LOBYTE(LOWORD(valNum));
            tint = {a, r, g, b};
            continue;
        }

        if (propSubstr.starts_with(kFallbackColorPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kFallbackColorPrefix),
                propSubstr.size() - std::size(kFallbackColorPrefix) - 1);

            bool hasAlpha;
            switch (valStr.size()) {
                case 6:
                    hasAlpha = false;
                    break;
                case 8:
                    hasAlpha = true;
                    break;
                default:
                    throw std::runtime_error(
                        "WindhawkBlur: Unsupported FallbackColor value");
            }

            auto valNum = std::stoul(std::wstring(valStr), nullptr, 16);
            uint8_t a = hasAlpha ? HIBYTE(HIWORD(valNum)) : 255;
            uint8_t r = LOBYTE(HIWORD(valNum));
            uint8_t g = HIBYTE(LOWORD(valNum));
            uint8_t b = LOBYTE(LOWORD(valNum));
            fallbackColor = winrt::Windows::UI::Color{a, r, g, b};
            continue;
        }

        if (propSubstr.starts_with(kTintOpacityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintOpacityPrefix),
                propSubstr.size() - std::size(kTintOpacityPrefix) - 1);
            tintOpacity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kTintLuminosityOpacityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintLuminosityOpacityPrefix),
                propSubstr.size() - std::size(kTintLuminosityOpacityPrefix) -
                    1);
            tintLuminosityOpacity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kTintSaturationPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintSaturationPrefix),
                propSubstr.size() - std::size(kTintSaturationPrefix) - 1);
            tintSaturation = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kNoiseOpacityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kNoiseOpacityPrefix),
                propSubstr.size() - std::size(kNoiseOpacityPrefix) - 1);
            noiseOpacity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kNoiseDensityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kNoiseDensityPrefix),
                propSubstr.size() - std::size(kNoiseDensityPrefix) - 1);
            noiseDensity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kBlurAmountPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kBlurAmountPrefix),
                propSubstr.size() - std::size(kBlurAmountPrefix) - 1);
            blurAmount = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kLiquidGlassAttrPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kLiquidGlassAttrPrefix),
                propSubstr.size() - std::size(kLiquidGlassAttrPrefix) - 1);
            liquidGlassOv.liquidGlass = (_wcsicmp(std::wstring(valStr).c_str(), L"true") == 0 ||
                                         valStr == L"1");
            continue;
        }

        if (propSubstr.starts_with(kEdgeStyleAttrPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = std::wstring(propSubstr.substr(
                std::size(kEdgeStyleAttrPrefix),
                propSubstr.size() - std::size(kEdgeStyleAttrPrefix) - 1));
            if (_wcsicmp(valStr.c_str(), L"refract") == 0) {
                liquidGlassOv.edgeStyle = lg::EdgeStyle::Refract;
            } else if (_wcsicmp(valStr.c_str(), L"frosted") == 0) {
                liquidGlassOv.edgeStyle = lg::EdgeStyle::Frosted;
            } else {
                liquidGlassOv.edgeStyle = lg::EdgeStyle::Lens;
            }
            continue;
        }

        if (propSubstr.starts_with(kEdgeDepthAttrPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kEdgeDepthAttrPrefix),
                propSubstr.size() - std::size(kEdgeDepthAttrPrefix) - 1);
            liquidGlassOv.edgeDepth = std::stof(std::wstring(valStr));
            continue;
        }

        if (propSubstr.starts_with(kRefractionStrengthAttrPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kRefractionStrengthAttrPrefix),
                propSubstr.size() - std::size(kRefractionStrengthAttrPrefix) - 1);
            float v = std::stof(std::wstring(valStr));
            liquidGlassOv.refractionStrength = v > 1.5f ? v / 100.0f : v;
            continue;
        }

        if (propSubstr.starts_with(kRimGlowAttrPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kRimGlowAttrPrefix),
                propSubstr.size() - std::size(kRimGlowAttrPrefix) - 1);
            float v = std::stof(std::wstring(valStr));
            liquidGlassOv.rimGlow = v > 1.0f ? v / 100.0f : v;
            continue;
        }

        if (propSubstr.starts_with(kBrightnessLimitAttrPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kBrightnessLimitAttrPrefix),
                propSubstr.size() - std::size(kBrightnessLimitAttrPrefix) - 1);
            liquidGlassOv.brightnessLimit = std::stoi(std::wstring(valStr));
            continue;
        }

        throw std::runtime_error("WindhawkBlur: Bad property");
    }

    if (pendingTintColorThemeResource) {
        throw std::runtime_error(
            "WindhawkBlur: Unterminated TintColor theme resource");
    }

    if (pendingFallbackColorThemeResource) {
        throw std::runtime_error(
            "WindhawkBlur: Unterminated FallbackColor theme resource");
    }

    if (!std::isnan(tintOpacity)) {
        if (tintOpacity < 0.0f) {
            tintOpacity = 0.0f;
        } else if (tintOpacity > 1.0f) {
            tintOpacity = 1.0f;
        }

        tint.A = static_cast<uint8_t>(tintOpacity * 255.0f);
    }

    return XamlBlurBrushParams{
        .blurAmount = blurAmount,
        .tint = tint,
        .tintOpacity =
            !std::isnan(tintOpacity) ? std::optional(tint.A) : std::nullopt,
        .tintThemeResourceKey = std::move(tintThemeResourceKey),
        .tintLuminosityOpacity = !std::isnan(tintLuminosityOpacity)
                                     ? std::optional(tintLuminosityOpacity)
                                     : std::nullopt,
        .tintSaturation = !std::isnan(tintSaturation)
                              ? std::optional(tintSaturation)
                              : std::nullopt,
        .noiseOpacity = !std::isnan(noiseOpacity) ? std::optional(noiseOpacity)
                                                  : std::nullopt,
        .noiseDensity = !std::isnan(noiseDensity) ? std::optional(noiseDensity)
                                                  : std::nullopt,
        .fallbackColor = fallbackColor,
        .fallbackThemeResourceKey = std::move(fallbackThemeResourceKey),
        .liquidGlass = std::move(liquidGlassOv),
    };
}

Style GetStyleFromXamlSetters(const std::wstring_view type,
                              const std::wstring_view xamlStyleSetters) {
    std::wstring xaml =
        LR"(<ResourceDictionary
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
    xmlns:d="http://schemas.microsoft.com/expression/blend/2008"
    xmlns:mc="http://schemas.openxmlformats.org/markup-compatibility/2006"
    xmlns:muxc="using:Microsoft.UI.Xaml.Controls")";

    if (auto pos = type.rfind('.'); pos != type.npos) {
        auto typeNamespace = std::wstring_view(type).substr(0, pos);
        auto typeName = std::wstring_view(type).substr(pos + 1);

        xaml += L"\n    xmlns:windhawkstyler=\"using:";
        xaml += EscapeXmlAttribute(typeNamespace);
        xaml +=
            L"\">\n"
            L"    <Style TargetType=\"windhawkstyler:";
        xaml += EscapeXmlAttribute(typeName);
        xaml += L"\">\n";
    } else {
        xaml +=
            L">\n"
            L"    <Style TargetType=\"";
        xaml += EscapeXmlAttribute(type);
        xaml += L"\">\n";
    }

    xaml += xamlStyleSetters;

    xaml +=
        L"    </Style>\n"
        L"</ResourceDictionary>";

    Wh_Log(L"======================================== XAML:");
    std::wstringstream ss(xaml);
    std::wstring line;
    while (std::getline(ss, line, L'\n')) {
        Wh_Log(L"%s", line.c_str());
    }
    Wh_Log(L"========================================");

    auto resourceDictionary =
        Markup::XamlReader::Load(xaml).as<ResourceDictionary>();

    auto [styleKey, styleInspectable] = resourceDictionary.First().Current();
    return styleInspectable.as<Style>();
}

Style GetStyleFromXamlSettersWithFallbackType(
    const std::wstring_view type,
    const std::wstring_view fallbackType,
    const std::wstring_view xamlStyleSetters) {
    try {
        return GetStyleFromXamlSetters(type, xamlStyleSetters);
    } catch (winrt::hresult_error const& ex) {
        constexpr HRESULT kStowedException = 0x802B000A;
        if (ex.code() != kStowedException || fallbackType.empty() ||
            fallbackType == type) {
            throw;
        }

        // For some types such as JumpViewUI.JumpListListViewItem, the following
        // error is returned:
        //
        // Error 802B000A: Failed to create a 'System.Type' from the text
        // 'windhawkstyler:JumpListListViewItem'. [Line: 8 Position: 12]
        //
        // Retry with a fallback type, which will allow to at least use the
        // basic properties.
        Wh_Log(L"Retrying with fallback type type due to error %08X: %s",
               ex.code(), ex.message().c_str());
        return GetStyleFromXamlSetters(fallbackType, xamlStyleSetters);
    }
}

// Picks the setters of `style`, parsed from `xaml`, whose value is an object
// that parsing creates anew. An object from resources, which parsing again
// gives back unchanged, is shared anyway, and styles and templates are sealed
// once in use. A later setter for the same property and visual state replaces
// an earlier one.
PropertyOverrideSetters GetElementInstanceSetters(
    std::wstring_view type,
    std::wstring_view fallbackType,
    std::wstring const& xaml,
    Style const& style,
    std::vector<ValueRule> const& valueRules,
    std::vector<std::wstring> const& valueRuleSetterXamls) {
    PropertyOverrideSetters result;

    auto isObject = [](winrt::Windows::Foundation::IInspectable const& value) {
        return value.try_as<DependencyObject>() && !value.try_as<Style>() &&
               !value.try_as<FrameworkTemplate>();
    };

    try {
        bool hasObjectValues = false;
        for (size_t i = 0; i < valueRules.size() && !hasObjectValues; i++) {
            hasObjectValues =
                isObject(style.Setters().GetAt(i).as<Setter>().Value());
        }

        if (!hasObjectValues) {
            return result;
        }

        auto styleAgain =
            GetStyleFromXamlSettersWithFallbackType(type, fallbackType, xaml);

        for (size_t i = 0; i < valueRules.size(); i++) {
            const auto setter = style.Setters().GetAt(i).as<Setter>();
            const auto value = setter.Value();
            const auto& visualState = valueRules[i].visualState;
            auto& setters = result[setter.Property()];
            if (isObject(value) &&
                styleAgain.Setters().GetAt(i).as<Setter>().Value() != value) {
                setters[visualState] = valueRuleSetterXamls[i];
            } else {
                setters.erase(visualState);
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        result.clear();
    }

    std::erase_if(result, [](const auto& item) { return item.second.empty(); });

    return result;
}

const ResolvedRules& GetResolvedPropertyOverrides(
    const std::wstring_view type,
    const std::wstring_view fallbackType,
    PropertyOverridesMaybeUnresolved* propertyOverridesMaybeUnresolved) {
    if (const auto* resolved =
            std::get_if<ResolvedRules>(propertyOverridesMaybeUnresolved)) {
        return *resolved;
    }

    ResolvedRules resolved;

    try {
        const auto& unresolved =
            std::get<UnresolvedRules>(*propertyOverridesMaybeUnresolved);
        const auto& valueRules = unresolved.valueRules;
        const auto& captureRules = unresolved.captureRules;

        if (!valueRules.empty() || !captureRules.empty()) {
            // Build a single XAML <Style> with one <Setter> per rule. Setters
            // for value rules come first, followed by one per capture rule.
            // Dynamic / capture rules emit a placeholder `{x:Null}` value -- we
            // only need the resolved DependencyProperty from those setters; the
            // value is computed elsewhere (per apply for dynamic, never for
            // captures).
            std::wstring xaml;

            std::vector<std::optional<PropertyOverrideValue>>
                propertyOverrideValues;
            propertyOverrideValues.reserve(valueRules.size());

            std::vector<std::wstring> valueRuleSetterXamls;
            valueRuleSetterXamls.reserve(valueRules.size());

            for (const auto& rule : valueRules) {
                const bool isDynamic = rule.isDynamic();
                const size_t setterStart = xaml.size();

                propertyOverrideValues.push_back(
                    !isDynamic && rule.isXamlValue
                        ? ParseNonXamlPropertyOverrideValue(rule.value)
                        : std::nullopt);

                xaml += L"        <Setter Property=\"";
                xaml += EscapeXmlAttribute(rule.propertyName);
                xaml += L"\"";
                if (isDynamic || propertyOverrideValues.back() ||
                    (rule.isXamlValue && rule.value.empty())) {
                    xaml += L" Value=\"{x:Null}\" />\n";
                } else if (!rule.isXamlValue) {
                    xaml += L" Value=\"";
                    xaml += EscapeXmlAttribute(rule.value);
                    xaml += L"\" />\n";
                } else {
                    xaml +=
                        L">\n"
                        L"            <Setter.Value>\n";
                    xaml += rule.value;
                    xaml +=
                        L"\n"
                        L"            </Setter.Value>\n"
                        L"        </Setter>\n";
                }

                valueRuleSetterXamls.push_back(xaml.substr(setterStart));
            }

            for (const auto& rule : captureRules) {
                xaml += L"        <Setter Property=\"";
                xaml += EscapeXmlAttribute(rule.propertyName);
                xaml += L"\" Value=\"{x:Null}\" />\n";
            }

            auto style = GetStyleFromXamlSettersWithFallbackType(
                type, fallbackType, xaml);

            uint32_t setterIndex = 0;
            for (size_t i = 0; i < valueRules.size(); i++, setterIndex++) {
                const auto& rule = valueRules[i];
                const auto setter =
                    style.Setters().GetAt(setterIndex).as<Setter>();
                auto property = setter.Property();
                RecordPropertyName(property, rule.propertyName);
                if (rule.isDynamic()) {
                    resolved.propertyOverrides[property][rule.visualState] =
                        DynamicStyleTemplate{rule.propertyName, rule.value,
                                             rule.isXamlValue};
                    resolved.hasDynamicValues = true;
                } else {
                    resolved.propertyOverrides[property][rule.visualState] =
                        propertyOverrideValues[i].value_or(
                            rule.isXamlValue && rule.value.empty()
                                ? DependencyProperty::UnsetValue()
                                : setter.Value());
                }
            }

            for (const auto& rule : captureRules) {
                const auto setter =
                    style.Setters().GetAt(setterIndex++).as<Setter>();
                resolved.captures.push_back({setter.Property(), rule.varName});
            }

            resolved.elementInstanceSetters =
                GetElementInstanceSetters(type, fallbackType, xaml, style,
                                          valueRules, valueRuleSetterXamls);
        }

        Wh_Log(L"%.*s: %zu override styles, %zu captures",
               static_cast<int>(type.length()), type.data(),
               resolved.propertyOverrides.size(), resolved.captures.size());
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    } catch (std::exception const& ex) {
        Wh_Log(L"Error: %S", ex.what());
    }

    *propertyOverridesMaybeUnresolved = std::move(resolved);
    return std::get<ResolvedRules>(*propertyOverridesMaybeUnresolved);
}

// Resolve a single style rule's expanded textual value into a usable
// PropertyOverrideValue. Built for re-resolving dynamic `{{...}}` styles on
// every variable change; falls back to the same XAML-Setter parse trick used by
// the bulk resolver above. propertyName is the property whose XAML name should
// appear on the synthetic Setter (already known at apply time).
std::optional<PropertyOverrideValue> ResolveExpandedSinglePropertyValue(
    std::wstring_view type,
    std::wstring_view fallbackType,
    std::wstring_view propertyName,
    std::wstring_view expandedValue,
    bool isXamlValue) {
    if (isXamlValue) {
        if (auto blur = ParseNonXamlPropertyOverrideValue(expandedValue)) {
            return *blur;
        }

        if (TrimStringView(expandedValue).empty()) {
            return PropertyOverrideValue{DependencyProperty::UnsetValue()};
        }
    }

    std::wstring xaml = L"        <Setter Property=\"";
    xaml += EscapeXmlAttribute(propertyName);
    xaml += L"\"";
    if (!isXamlValue) {
        xaml += L" Value=\"";
        xaml += EscapeXmlAttribute(expandedValue);
        xaml += L"\" />\n";
    } else {
        xaml +=
            L">\n"
            L"            <Setter.Value>\n";
        xaml += expandedValue;
        xaml +=
            L"\n"
            L"            </Setter.Value>\n"
            L"        </Setter>\n";
    }

    try {
        auto style =
            GetStyleFromXamlSettersWithFallbackType(type, fallbackType, xaml);
        const auto setter = style.Setters().GetAt(0).as<Setter>();
        return PropertyOverrideValue{setter.Value()};
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    } catch (std::exception const& ex) {
        Wh_Log(L"Error: %S", ex.what());
    }

    return std::nullopt;
}

const std::optional<PropertyValues>& GetResolvedPropertyValues(
    const std::wstring_view type,
    const std::wstring_view fallbackType,
    PropertyValuesMaybeUnresolved* propertyValuesMaybeUnresolved) {
    if (const auto* resolved = std::get_if<std::optional<PropertyValues>>(
            propertyValuesMaybeUnresolved)) {
        return *resolved;
    }

    std::optional<PropertyValues> propertyValues{std::in_place};

    try {
        const auto& propertyValuesStr =
            std::get<PropertyValuesUnresolved>(*propertyValuesMaybeUnresolved);
        if (!propertyValuesStr.empty()) {
            std::wstring xaml;

            for (const auto& [property, value] : propertyValuesStr) {
                xaml += L"        <Setter Property=\"";
                xaml += EscapeXmlAttribute(property);
                xaml += L"\" Value=\"";
                xaml += EscapeXmlAttribute(value);
                xaml += L"\" />\n";
            }

            auto style = GetStyleFromXamlSettersWithFallbackType(
                type, fallbackType, xaml);

            for (size_t i = 0; i < propertyValuesStr.size(); i++) {
                const auto setter = style.Setters().GetAt(i).as<Setter>();
                propertyValues->push_back({
                    setter.Property(),
                    setter.Value(),
                });
            }
        }

        Wh_Log(L"%.*s: %zu matcher styles", static_cast<int>(type.length()),
               type.data(), propertyValues->size());
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        propertyValues.reset();
    } catch (std::exception const& ex) {
        Wh_Log(L"Error: %S", ex.what());
        propertyValues.reset();
    }

    *propertyValuesMaybeUnresolved = std::move(propertyValues);
    return std::get<std::optional<PropertyValues>>(
        *propertyValuesMaybeUnresolved);
}

// https://stackoverflow.com/a/12835139
VisualStateGroup GetVisualStateGroup(FrameworkElement element,
                                     std::wstring_view visualStateGroupName) {
    // The TaskListButtonPanel child element of the search box (with "Icon and
    // label" configuration) returns a list of size 1, but accessing the first
    // item leads to a null dereference crash. Skip this element.
    if (winrt::get_class_name(element) == L"Taskbar.TaskListButtonPanel") {
        auto parent = Media::VisualTreeHelper::GetParent(element)
                          .try_as<FrameworkElement>();
        if (parent && winrt::get_class_name(parent) ==
                          L"Taskbar.SearchBoxLaunchListButton") {
            return nullptr;
        }
    }

    // Same as above for an updated element layout (around Jun 2025).
    if (winrt::get_class_name(element) ==
        L"SearchUx.SearchUI.SearchButtonRootGrid") {
        auto parent = Media::VisualTreeHelper::GetParent(element)
                          .try_as<FrameworkElement>();
        if (parent && winrt::get_class_name(parent) ==
                          L"SearchUx.SearchUI.SearchPillButton") {
            return nullptr;
        }
    }

    auto list = VisualStateManager::GetVisualStateGroups(element);

    for (const auto& v : list) {
        if (v.Name() == visualStateGroupName) {
            return v;
        }
    }

    return nullptr;
}

// Locale-independent double formatter. Uses `std::to_chars` shortest round-trip
// representation so XAML always sees `.` as the decimal separator. Non-finite
// values use the spellings the XAML double converter accepts (case-sensitive;
// it rejects "-NaN").
std::wstring FormatDoubleInvariant(double d) {
    if (std::isnan(d)) {
        return L"NaN";
    }
    if (std::isinf(d)) {
        return d < 0 ? L"-Infinity" : L"Infinity";
    }
    char buf[64];
    auto [end, ec] = std::to_chars(buf, buf + std::size(buf), d);
    if (ec != std::errc{}) {
        return L"0";
    }
    return std::wstring(buf, end);
}

// Locale-independent double parser. Accepts an optional leading sign followed
// by a decimal fraction or exponent. Returns std::nullopt on partial / bad
// input.
std::optional<double> ParseDoubleInvariant(std::wstring_view sv) {
    std::string narrow;
    narrow.reserve(sv.size());
    for (auto c : sv) {
        if (c > 127) {
            return std::nullopt;
        }
        narrow.push_back(static_cast<char>(c));
    }
    double result = 0;
    auto* first = narrow.data();
    auto* last = first + narrow.size();
    auto [ptr, ec] = std::from_chars(first, last, result);
    if (ec != std::errc{} || ptr != last) {
        return std::nullopt;
    }
    return result;
}

using UnboxedPropertyValue = std::variant<std::wstring,
                                          bool,
                                          char16_t,
                                          uint8_t,
                                          int16_t,
                                          uint16_t,
                                          int32_t,
                                          uint32_t,
                                          int64_t,
                                          uint64_t,
                                          float,
                                          double>;

// Unwraps a boxed primitive into a typed primitive variant. Dispatches on
// IPropertyValue::Type(). Returns std::nullopt for non-primitive (opaque)
// values such as brushes or thicknesses.
std::optional<UnboxedPropertyValue> TryUnboxPropertyValue(
    winrt::Windows::Foundation::IInspectable const& value) {
    using winrt::Windows::Foundation::IPropertyValue;
    using winrt::Windows::Foundation::PropertyType;

    auto pv = value.try_as<IPropertyValue>();
    if (!pv) {
        return std::nullopt;
    }

    switch (pv.Type()) {
        case PropertyType::String:
            return UnboxedPropertyValue{std::wstring(pv.GetString())};
        case PropertyType::Boolean:
            return UnboxedPropertyValue{pv.GetBoolean()};
        case PropertyType::Char16:
            return UnboxedPropertyValue{pv.GetChar16()};
        case PropertyType::Double:
            return UnboxedPropertyValue{pv.GetDouble()};
        case PropertyType::Single:
            return UnboxedPropertyValue{pv.GetSingle()};
        case PropertyType::UInt8:
            return UnboxedPropertyValue{pv.GetUInt8()};
        case PropertyType::Int16:
            return UnboxedPropertyValue{pv.GetInt16()};
        case PropertyType::UInt16:
            return UnboxedPropertyValue{pv.GetUInt16()};
        case PropertyType::Int32:
            return UnboxedPropertyValue{pv.GetInt32()};
        case PropertyType::UInt32:
            return UnboxedPropertyValue{pv.GetUInt32()};
        case PropertyType::Int64:
            return UnboxedPropertyValue{pv.GetInt64()};
        case PropertyType::UInt64:
            return UnboxedPropertyValue{pv.GetUInt64()};
        case PropertyType::OtherType: {
            // Common for enums.
            if (auto intVal = value.try_as<int32_t>()) {
                return UnboxedPropertyValue{*intVal};
            }
            return std::nullopt;
        }
        default: {
            return std::nullopt;
        }
    }
}

// Invariant-formatted text form, suitable for XAML attribute use or diagnostic
// logs.
std::wstring FormatUnboxedPropertyValue(UnboxedPropertyValue const& v) {
    return std::visit(
        [](auto const& x) -> std::wstring {
            using T = std::decay_t<decltype(x)>;
            if constexpr (std::is_same_v<T, std::wstring>) {
                return x;
            } else if constexpr (std::is_same_v<T, bool>) {
                return x ? L"True" : L"False";
            } else if constexpr (std::is_same_v<T, char16_t>) {
                // Single-character text form so substitution emits the
                // character itself.
                return std::wstring(1, static_cast<wchar_t>(x));
            } else if constexpr (std::is_floating_point_v<T>) {
                return FormatDoubleInvariant(static_cast<double>(x));
            } else {
                return std::to_wstring(x);
            }
        },
        v);
}

// Numeric-as-double form, or std::nullopt if the value isn't numeric (i.e.
// holds a string).
std::optional<double> UnboxedPropertyValueAsNumeric(
    UnboxedPropertyValue const& v) {
    return std::visit(
        [](auto const& x) -> std::optional<double> {
            using T = std::decay_t<decltype(x)>;
            if constexpr (std::is_same_v<T, std::wstring>) {
                return std::nullopt;
            } else {
                return static_cast<double>(x);
            }
        },
        v);
}

bool TestElementMatcher(FrameworkElement element,
                        ElementMatcher& matcher,
                        VisualStateGroup* visualStateGroup,
                        PCWSTR fallbackClassName) {
    if (!matcher.type.empty() &&
        matcher.type != winrt::get_class_name(element) &&
        (!fallbackClassName || matcher.type != fallbackClassName)) {
        return false;
    }

    if (!matcher.name.empty() && matcher.name != element.Name()) {
        return false;
    }

    if (matcher.oneBasedIndex) {
        auto parent = Media::VisualTreeHelper::GetParent(element);
        if (!parent) {
            return false;
        }

        int index = matcher.oneBasedIndex - 1;
        if (index < 0 ||
            index >= Media::VisualTreeHelper::GetChildrenCount(parent) ||
            Media::VisualTreeHelper::GetChild(parent, index) != element) {
            return false;
        }
    }

    auto elementDo = element.as<DependencyObject>();

    const auto& propertyValues = GetResolvedPropertyValues(
        matcher.type,
        fallbackClassName ? fallbackClassName
                          : winrt::name_of<FrameworkElement>(),
        &matcher.propertyValues);
    if (!propertyValues) {
        return false;
    }

    for (const auto& propertyValue : *propertyValues) {
        const auto value =
            ReadLocalValueWithWorkaround(elementDo, propertyValue.first);
        if (!value) {
            Wh_Log(L"Null property value");
            return false;
        } else if (value == DependencyProperty::UnsetValue()) {
            return false;
        }

        auto expectedUnboxed = TryUnboxPropertyValue(propertyValue.second);
        auto valueUnboxed = TryUnboxPropertyValue(value);
        if (!expectedUnboxed || !valueUnboxed) {
            Wh_Log(L"Unsupported property class: %s",
                   winrt::get_class_name(value).c_str());
            return false;
        }

        if (*expectedUnboxed != *valueUnboxed) {
            return false;
        }
    }

    if (matcher.visualStateGroupName && visualStateGroup) {
        *visualStateGroup =
            GetVisualStateGroup(element, *matcher.visualStateGroupName);
    }

    return true;
}

// Aggregated resolved rules for an element. Value-rules are still bucketed by
// visual-state-group (each target's rules live under that target's @VSGName);
// captures are intentionally NOT per-VSG -- they are wired up once at element
// level (see SetUpCapturesForElement).
struct ElementResolvedRules {
    std::unordered_map<VisualStateGroup, PropertyOverrides> overridesPerVSG;
    std::vector<CaptureSpec> captures;
    bool hasDynamicValues = false;
};

ElementResolvedRules FindElementPropertyOverrides(FrameworkElement element,
                                                  PCWSTR fallbackClassName) {
    ElementResolvedRules result;
    std::unordered_set<DependencyProperty> propertiesAdded;
    std::unordered_set<std::wstring> capturesAdded;

    for (auto it = g_elementsCustomizationRules.rbegin();
         it != g_elementsCustomizationRules.rend(); ++it) {
        auto& override = *it;

        VisualStateGroup visualStateGroup = nullptr;

        if (!TestElementMatcher(element, override.elementMatcher,
                                &visualStateGroup, fallbackClassName)) {
            continue;
        }

        // Using iter.Parent() was sometimes returning null, so use
        // VisualTreeHelper::GetParent below instead.
        //
        // Recursive lambda so that '*' can backtrack: when a candidate match
        // for the wildcard's next matcher leads to a failure further up the
        // chain, retry with a farther ancestor.
        auto& parentMatchers = override.parentElementMatchers;
        auto matchParents = [&](auto& self, FrameworkElement iter,
                                size_t mi) -> bool {
            if (mi >= parentMatchers.size()) {
                return true;
            }

            auto& matcher = parentMatchers[mi];

            if (matcher.kind == ElementMatcher::Kind::Root) {
                if (Media::VisualTreeHelper::GetParent(iter)) {
                    return false;
                }

                return self(self, iter, mi + 1);
            }

            if (matcher.kind == ElementMatcher::Kind::Wildcard) {
                // '*' is always followed by an Element matcher (validated at
                // parse time). Walk up parents and try recursing for each
                // ancestor that matches the next matcher.
                auto& nextMatcher = parentMatchers[mi + 1];
                auto cur = iter;
                while (true) {
                    auto parent = Media::VisualTreeHelper::GetParent(cur)
                                      .try_as<FrameworkElement>();
                    if (!parent) {
                        return false;
                    }

                    cur = parent;
                    if (TestElementMatcher(cur, nextMatcher, &visualStateGroup,
                                           nullptr) &&
                        self(self, cur, mi + 2)) {
                        return true;
                    }
                }
            }

            auto parent = Media::VisualTreeHelper::GetParent(iter)
                              .try_as<FrameworkElement>();
            if (!parent) {
                return false;
            }

            if (!TestElementMatcher(parent, matcher, &visualStateGroup,
                                    nullptr)) {
                return false;
            }

            return self(self, parent, mi + 1);
        };

        if (!matchParents(matchParents, element, 0)) {
            continue;
        }

        std::wstring_view fallbackType =
            fallbackClassName ? fallbackClassName
                              : winrt::name_of<FrameworkElement>();
        const auto& resolvedRules = GetResolvedPropertyOverrides(
            override.elementMatcher.type, fallbackType,
            &override.propertyOverrides);

        result.hasDynamicValues |= resolvedRules.hasDynamicValues;

        auto& propertyOverridesForVSG =
            result.overridesPerVSG[visualStateGroup];
        std::wstring elementInstanceXaml;
        std::vector<std::pair<DependencyProperty, std::wstring>>
            elementInstanceCells;
        for (const auto& [property, valuesPerVisualState] :
             resolvedRules.propertyOverrides) {
            bool propertyInserted = propertiesAdded.insert(property).second;
            if (!propertyInserted) {
                continue;
            }

            auto& propertyOverrides = propertyOverridesForVSG[property];
            for (const auto& [visualState, value] : valuesPerVisualState) {
                propertyOverrides.insert({visualState, value});
            }

            if (auto it = resolvedRules.elementInstanceSetters.find(property);
                it != resolvedRules.elementInstanceSetters.end()) {
                for (const auto& [visualState, setterXaml] : it->second) {
                    elementInstanceXaml += setterXaml;
                    elementInstanceCells.push_back({property, visualState});
                }
            }
        }

        // On failure, the element keeps the values shared with other elements.
        if (!elementInstanceCells.empty()) {
            try {
                auto style = GetStyleFromXamlSettersWithFallbackType(
                    override.elementMatcher.type, fallbackType,
                    elementInstanceXaml);
                for (size_t i = 0; i < elementInstanceCells.size(); i++) {
                    const auto& [property, visualState] =
                        elementInstanceCells[i];
                    propertyOverridesForVSG[property][visualState] =
                        style.Setters().GetAt(i).as<Setter>().Value();
                }
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
            }
        }

        for (const auto& capture : resolvedRules.captures) {
            if (!capturesAdded.insert(capture.varName).second) {
                continue;
            }

            result.captures.push_back(capture);
        }
    }

    std::erase_if(result.overridesPerVSG,
                  [](const auto& item) { return item.second.empty(); });

    return result;
}

struct StyleVariableResolution {
    // Points into state->variables; only valid until that map is next touched,
    // so read it out before doing anything that could apply a style.
    const StyleVariableValue* value = nullptr;
    ElementId owner = ElementId::None;
};

// How well a capture serves a consumer, as a sort key -- smaller is better.
// Captures are ranked by, in order:
//
//  1. Deepest common ancestor with the consumer.
//  2. Shallowest capture element. On a tie the capture that lies on the
//     consumer's own parent chain *is* the common ancestor, so this is what
//     makes a capture on an ancestor beat one on a cousin below it.
//  3. Registration order, applied by the callers below keeping the last of
//     equal keys. Only a last resort, but latest-wins is the useful direction:
//     a host that rebuilds a subtree often leaves the previous copy in the tree
//     beside the new one, and a consumer above both ties on the keys above.
//     The newer capture is the live one.
//
// The closest capture wins even when its value is opaque, in which case the
// consuming style is skipped rather than falling through to a farther capture
// that happens to be usable.
std::pair<int, int> StyleVariableCaptureRank(
    ElementTreeNode const* consumerNode,
    ElementTreeNode const* captureNode) {
    int lcaDepth = ElementTreeLcaDepth(consumerNode, captureNode);
    int captureDepth = captureNode ? static_cast<int>(captureNode->depth)
                                   : std::numeric_limits<int>::max();
    return {-lcaDepth, captureDepth};
}

// Pick the capture of `varName` that `consumerNode` should read.
StyleVariableResolution FindWinningCapture(
    StyleVariableState* state,
    const std::wstring& varName,
    ElementTreeNode const* consumerNode) {
    StyleVariableResolution result;

    auto it = state->variables.find(varName);
    if (it == state->variables.end() || it->second.empty()) {
        return result;
    }

    const auto& captures = it->second;
    if (captures.size() == 1) {
        // The common case by far: nothing to rank, and the owner's spine node
        // never has to be resolved.
        return {&captures.front().value, captures.front().elementId};
    }

    std::pair<int, int> bestRank;
    for (const auto& capture : captures) {
        ElementTreeNode const* captureNode = nullptr;
        if (auto elementIt =
                g_elementsCustomizationState.find(capture.elementId);
            elementIt != g_elementsCustomizationState.end()) {
            captureNode = EnsureElementTreeNode(elementIt->second);
        }

        auto rank = StyleVariableCaptureRank(consumerNode, captureNode);
        if (!result.value || rank <= bestRank) {
            bestRank = rank;
            result = {&capture.value, capture.elementId};
        }
    }

    return result;
}

// A capture reduced to what ranking needs. The node is held by strong ref so a
// snapshot stays usable even after re-entrant work tears the owning element
// down.
struct StyleVariableCandidate {
    ElementId owner = ElementId::None;
    std::shared_ptr<ElementTreeNode> node;
};

// Resolve every capture's spine node once. A pass that ranks one variable
// against many consumers would otherwise repeat the same lookups per consumer,
// and only the ranking actually varies between them.
std::vector<StyleVariableCandidate> SnapshotStyleVariableCaptures(
    const std::vector<StyleVariableCapture>& captures) {
    std::vector<StyleVariableCandidate> candidates;
    candidates.reserve(captures.size());

    for (const auto& capture : captures) {
        StyleVariableCandidate candidate;
        candidate.owner = capture.elementId;
        if (auto elementIt =
                g_elementsCustomizationState.find(capture.elementId);
            elementIt != g_elementsCustomizationState.end()) {
            auto& elementCustomizationState = elementIt->second;
            EnsureElementTreeNode(elementCustomizationState);
            candidate.node = elementCustomizationState.treeNode;
        }

        candidates.push_back(std::move(candidate));
    }

    return candidates;
}

// The owner FindWinningCapture would pick, ranked from a snapshot. A snapshot
// taken before a re-entrant capture change can go stale, which at worst skips a
// consumer that needed redoing -- the change that invalidated it queues its own
// propagation, and that pass re-snapshots and picks the consumer up.
ElementId PickWinningCaptureOwner(
    const std::vector<StyleVariableCandidate>& candidates,
    ElementTreeNode const* consumerNode) {
    ElementId owner = ElementId::None;
    bool haveBest = false;
    std::pair<int, int> bestRank;

    for (const auto& candidate : candidates) {
        auto rank =
            StyleVariableCaptureRank(consumerNode, candidate.node.get());
        if (!haveBest || rank <= bestRank) {
            haveBest = true;
            bestRank = rank;
            owner = candidate.owner;
        }
    }

    return owner;
}

// What a `{{...}}` expansion needs. `consumerNode` is the consuming element's
// position in the tree, used to pick the closest capture of each name.
struct StyleVariableLookupContext {
    StyleVariableState* state;
    ElementTreeNode const* consumerNode;
    std::vector<StyleVariableDependency>* outDeps;
};

bool IsValidStyleVariableIdentifier(std::wstring_view sv) {
    if (sv.empty()) {
        return false;
    }
    auto isStart = [](wchar_t c) {
        return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
               c == L'_';
    };
    auto isCont = [&](wchar_t c) {
        return isStart(c) || (c >= L'0' && c <= L'9');
    };
    if (!isStart(sv[0])) {
        return false;
    }
    for (size_t i = 1; i < sv.size(); i++) {
        if (!isCont(sv[i])) {
            return false;
        }
    }
    return true;
}

// Value produced while evaluating a `{{ ... }}` expression: either a number or
// a string. Number literals and numeric variables produce numbers; backtick-
// delimited string literals and string-typed variables produce strings.
struct StyleExpressionValue {
    // Engaged => numeric value; otherwise `text` holds the string value.
    std::optional<double> number;
    std::wstring text;

    static StyleExpressionValue Number(double d) { return {d, std::wstring()}; }
    static StyleExpressionValue String(std::wstring s) {
        return {std::nullopt, std::move(s)};
    }

    bool IsNumber() const { return number.has_value(); }
};

// Thrown by a live skip() call to unwind the evaluator. Not a std::exception,
// so a generic failure handler on the way up does not mistake it for an error.
struct StyleVariableSkipRequested {};

// Recursive-descent evaluator for `{{ ... }}` expressions. Operands: number
// literals, backtick-delimited string literals, style variable references, and
// parenthesized subexpressions. Operators: binary + - * /, unary - / +, the
// comparisons < <= == >= > !=, the conditional operator cond ? a : b, the
// two-arg functions min(a, b) and max(a, b), and skip(), which throws
// StyleVariableSkipRequested so the consuming style is left unapplied.
// Standard math precedence.
// Arithmetic, relational, unary-sign, and min/max operators require numeric
// operands; == and != compare two numbers or two strings; the conditional
// selects one of its (possibly string) branches. Evaluate() formats the result
// to text.
//
// Variable references pushed into outDeps so the dependent style can be
// re-evaluated when those variables change.
class StyleVariableExpressionEvaluator {
   public:
    StyleVariableExpressionEvaluator(std::wstring_view text,
                                     const StyleVariableLookupContext* context)
        : m_text(text), m_context(context) {}

    // Returns the text form of the result: numeric results are formatted with
    // FormatDoubleInvariant, string results are returned verbatim. Throws
    // std::runtime_error on parse / evaluation failure (including when a value
    // is used where the grammar requires a number).
    std::wstring Evaluate() {
        m_pos = 0;
        SkipWhitespace();
        StyleExpressionValue v = ParseExpression();
        SkipWhitespace();
        if (m_pos != m_text.size()) {
            throw std::runtime_error(
                "Unexpected trailing characters in style variable expression");
        }
        if (v.IsNumber()) {
            return FormatDoubleInvariant(*v.number);
        }
        return v.text;
    }

   private:
    void SkipWhitespace() {
        while (m_pos < m_text.size() &&
               (m_text[m_pos] == L' ' || m_text[m_pos] == L'\t' ||
                m_text[m_pos] == L'\r' || m_text[m_pos] == L'\n')) {
            m_pos++;
        }
    }

    bool ConsumeChar(wchar_t c) {
        SkipWhitespace();
        if (m_pos < m_text.size() && m_text[m_pos] == c) {
            m_pos++;
            return true;
        }
        return false;
    }

    // Tries to consume the multi-char operator `op` at the current position
    // (after skipping leading whitespace). The operator must match exactly with
    // no embedded whitespace; advances past it and returns true on success.
    bool ConsumeOperator(std::wstring_view op) {
        SkipWhitespace();
        if (m_text.size() - m_pos >= op.size() &&
            m_text.compare(m_pos, op.size(), op) == 0) {
            m_pos += op.size();
            return true;
        }
        return false;
    }

    // Unwraps a numeric operand. In a dead ternary branch (m_live == false) the
    // value is discarded, so a string operand is tolerated (reported as 0)
    // rather than aborting the whole expression.
    double RequireNumber(const StyleExpressionValue& v) {
        if (v.IsNumber()) {
            return *v.number;
        }
        if (m_live) {
            throw std::runtime_error(
                "Non-numeric value used where a number is required in style "
                "variable expression");
        }
        return 0.0;
    }

    // Equality test for == / !=. Two numbers compare numerically, two strings
    // compare by content. A number/string mismatch is always unequal rather
    // than an error, so `{{var == `` ? default : var}}` can supply a fallback
    // for an undefined variable (which reads as the empty string) without
    // failing when the variable is instead a captured number.
    bool ValuesEqual(const StyleExpressionValue& a,
                     const StyleExpressionValue& b) {
        if (a.IsNumber() && b.IsNumber()) {
            return *a.number == *b.number;
        }
        if (!a.IsNumber() && !b.IsNumber()) {
            return a.text == b.text;
        }
        return false;
    }

    StyleExpressionValue ParseExpression() { return ParseTernary(); }

    // Conditional operator `cond ? thenVal : elseVal`, right-associative.
    // Short-circuit: only the taken branch is evaluated. The untaken branch is
    // still parsed (to advance the position and enforce syntax) with m_live
    // cleared, which suppresses value-level errors (division by zero, a
    // non-numeric / undefined variable, an unknown function), skip(), and
    // dependency capture for that branch.
    StyleExpressionValue ParseTernary() {
        StyleExpressionValue cond = ParseEquality();
        if (!ConsumeChar(L'?')) {
            return cond;
        }
        bool condTrue = RequireNumber(cond) != 0.0;
        bool prevLive = m_live;

        m_live = prevLive && condTrue;
        StyleExpressionValue thenVal = ParseExpression();
        m_live = prevLive;

        if (!ConsumeChar(L':')) {
            throw std::runtime_error(
                "Missing ':' for '?' in style variable expression");
        }

        m_live = prevLive && !condTrue;
        StyleExpressionValue elseVal = ParseTernary();
        m_live = prevLive;

        return condTrue ? thenVal : elseVal;
    }

    StyleExpressionValue ParseEquality() {
        StyleExpressionValue v = ParseRelational();
        while (true) {
            if (ConsumeOperator(L"==")) {
                v = StyleExpressionValue::Number(
                    ValuesEqual(v, ParseRelational()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L"!=")) {
                v = StyleExpressionValue::Number(
                    ValuesEqual(v, ParseRelational()) ? 0.0 : 1.0);
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseRelational() {
        StyleExpressionValue v = ParseAdditive();
        while (true) {
            // Match the two-char operators before their single-char prefixes.
            if (ConsumeOperator(L"<=")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs <= RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L">=")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs >= RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L"<")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs < RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L">")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs > RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseAdditive() {
        StyleExpressionValue v = ParseTerm();
        while (true) {
            SkipWhitespace();
            if (ConsumeChar(L'+')) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(lhs +
                                                 RequireNumber(ParseTerm()));
            } else if (ConsumeChar(L'-')) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(lhs -
                                                 RequireNumber(ParseTerm()));
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseTerm() {
        StyleExpressionValue v = ParseFactor();
        while (true) {
            SkipWhitespace();
            if (ConsumeChar(L'*')) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(lhs *
                                                 RequireNumber(ParseFactor()));
            } else if (ConsumeChar(L'/')) {
                double lhs = RequireNumber(v);
                double rhs = RequireNumber(ParseFactor());
                if (rhs == 0.0) {
                    if (m_live) {
                        throw std::runtime_error(
                            "Division by zero in style variable expression");
                    }
                    // Dead ternary branch: the result is discarded, so skip the
                    // divide instead of throwing or producing inf/nan.
                    v = StyleExpressionValue::Number(lhs);
                } else {
                    v = StyleExpressionValue::Number(lhs / rhs);
                }
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseFactor() {
        SkipWhitespace();
        if (ConsumeChar(L'+')) {
            return StyleExpressionValue::Number(RequireNumber(ParseFactor()));
        }
        if (ConsumeChar(L'-')) {
            return StyleExpressionValue::Number(-RequireNumber(ParseFactor()));
        }
        return ParsePrimary();
    }

    StyleExpressionValue ParsePrimary() {
        SkipWhitespace();
        if (m_pos >= m_text.size()) {
            throw std::runtime_error(
                "Unexpected end of style variable expression");
        }

        wchar_t c = m_text[m_pos];
        if (c == L'(') {
            m_pos++;
            StyleExpressionValue v = ParseExpression();
            SkipWhitespace();
            if (!ConsumeChar(L')')) {
                throw std::runtime_error(
                    "Missing ')' in style variable expression");
            }
            return v;
        }

        if (c == L'`') {
            return ParseStringLiteral();
        }

        if ((c >= L'0' && c <= L'9') || c == L'.') {
            return StyleExpressionValue::Number(ParseNumberLiteral());
        }

        if ((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') || c == L'_') {
            return ParseIdentifierOrCall();
        }

        throw std::runtime_error(
            "Unexpected character in style variable expression");
    }

    // Backtick-delimited string literal. A doubled backtick encodes one literal
    // backtick character; every other character is taken verbatim. Backtick is
    // used (rather than a quote) so that literals don't clash with the string
    // quoting of YAML settings or with the double quotes of XAML attributes,
    // inside which these expressions often appear. The literal must be closed
    // before the end of the expression.
    StyleExpressionValue ParseStringLiteral() {
        m_pos++;  // Skip the opening backtick.
        std::wstring out;
        while (m_pos < m_text.size()) {
            wchar_t c = m_text[m_pos];
            if (c == L'`') {
                if (m_pos + 1 < m_text.size() && m_text[m_pos + 1] == L'`') {
                    out.push_back(L'`');
                    m_pos += 2;
                    continue;
                }
                m_pos++;
                return StyleExpressionValue::String(std::move(out));
            }
            out.push_back(c);
            m_pos++;
        }
        throw std::runtime_error(
            "Unterminated string literal in style variable expression");
    }

    double ParseNumberLiteral() {
        size_t start = m_pos;
        bool sawDigit = false;
        bool sawDot = false;
        while (m_pos < m_text.size()) {
            wchar_t c = m_text[m_pos];
            if (c >= L'0' && c <= L'9') {
                sawDigit = true;
                m_pos++;
            } else if (c == L'.' && !sawDot) {
                sawDot = true;
                m_pos++;
            } else {
                break;
            }
        }
        if (m_pos < m_text.size() &&
            (m_text[m_pos] == L'e' || m_text[m_pos] == L'E')) {
            m_pos++;
            if (m_pos < m_text.size() &&
                (m_text[m_pos] == L'+' || m_text[m_pos] == L'-')) {
                m_pos++;
            }
            while (m_pos < m_text.size() && m_text[m_pos] >= L'0' &&
                   m_text[m_pos] <= L'9') {
                m_pos++;
            }
        }
        if (!sawDigit) {
            throw std::runtime_error(
                "Bad number literal in style variable expression");
        }
        auto parsed = ParseDoubleInvariant(m_text.substr(start, m_pos - start));
        if (!parsed) {
            throw std::runtime_error(
                "Bad number literal in style variable expression");
        }
        return *parsed;
    }

    StyleExpressionValue ParseIdentifierOrCall() {
        size_t start = m_pos;
        while (m_pos < m_text.size()) {
            wchar_t c = m_text[m_pos];
            if ((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
                (c >= L'0' && c <= L'9') || c == L'_') {
                m_pos++;
            } else {
                break;
            }
        }
        std::wstring_view ident = m_text.substr(start, m_pos - start);
        SkipWhitespace();
        if (m_pos < m_text.size() && m_text[m_pos] == L'(') {
            m_pos++;
            if (ident == L"skip") {
                if (!ConsumeChar(L')')) {
                    throw std::runtime_error(
                        "skip() takes no arguments in style variable "
                        "expression");
                }
                if (m_live) {
                    throw StyleVariableSkipRequested{};
                }
                // Dead ternary branch: value discarded.
                return StyleExpressionValue::Number(0.0);
            }
            double a = RequireNumber(ParseExpression());
            if (!ConsumeChar(L',')) {
                throw std::runtime_error(
                    "Expected ',' in min/max style variable call");
            }
            double b = RequireNumber(ParseExpression());
            if (!ConsumeChar(L')')) {
                throw std::runtime_error(
                    "Missing ')' after min/max style variable call");
            }
            if (ident == L"min") {
                return StyleExpressionValue::Number((a < b) ? a : b);
            }
            if (ident == L"max") {
                return StyleExpressionValue::Number((a > b) ? a : b);
            }
            if (m_live) {
                throw std::runtime_error(
                    "Unknown function in style variable expression");
            }
            // Dead ternary branch: value discarded, don't fail on the name.
            return StyleExpressionValue::Number(0.0);
        }
        return LookupVariable(std::wstring(ident));
    }

    StyleExpressionValue LookupVariable(const std::wstring& name) {
        // In a dead ternary branch (m_live == false) the value is discarded, so
        // skip the lookup along with dependency capture and the value-level
        // errors below; the branch must not abort the whole expression, and
        // every operator tolerates a string operand while not live.
        if (!m_live) {
            return StyleExpressionValue::String(L"");
        }

        auto resolution =
            FindWinningCapture(m_context->state, name, m_context->consumerNode);

        if (m_context->outDeps) {
            m_context->outDeps->push_back({name, resolution.owner});
        }
        if (!resolution.value) {
            Wh_Log(L"Style variable '%s' not defined; treating as empty string",
                   name.c_str());
            // Undefined reads as the empty string sentinel, so `{{var == `` ?
            // default : var}}` can detect the undefined state and substitute a
            // fallback. Arithmetic on an undefined variable then fails
            // RequireNumber and skips the style, rather than silently using 0.
            return StyleExpressionValue::String(L"");
        }
        if (resolution.value->numeric) {
            return StyleExpressionValue::Number(*resolution.value->numeric);
        }
        // Non-numeric primitive (e.g. a captured string property): usable as a
        // string operand.
        if (resolution.value->substitutable) {
            return StyleExpressionValue::String(resolution.value->stringForm);
        }
        // Opaque capture (brush, thickness, etc.): no value form usable in an
        // expression.
        throw std::runtime_error(
            "Style variable used in expression is not a primitive value");
    }

    std::wstring_view m_text;
    const StyleVariableLookupContext* m_context;
    size_t m_pos = 0;
    // When false, we're parsing (but discarding) the untaken branch of a
    // ternary; value-level errors and dependency capture are suppressed.
    bool m_live = true;
};

// Evaluate a single expression body (the text between `{{` and `}}`). If the
// body is a bare identifier, returns the variable's `stringForm` directly --
// but only when the captured value is a primitive type flagged `substitutable`
// (numeric, boolean, or string). Missing variables and opaque-type captures
// both cause this function to return std::nullopt, at which point
// ExpandStyleVariables aborts the whole expansion and the consuming style is
// skipped. This matches the arithmetic path's behaviour of failing closed
// rather than substituting a value that won't parse. A live skip() call unwinds
// through here as StyleVariableSkipRequested.
std::optional<std::wstring> EvaluateStyleVariableExpression(
    std::wstring_view exprText,
    const StyleVariableLookupContext* context) {
    auto trimmed = TrimStringView(exprText);
    if (trimmed.empty()) {
        Wh_Log(L"Empty style variable expression");
        return std::nullopt;
    }

    if (IsValidStyleVariableIdentifier(trimmed)) {
        std::wstring name(trimmed);
        auto resolution =
            FindWinningCapture(context->state, name, context->consumerNode);
        if (context->outDeps) {
            context->outDeps->push_back({name, resolution.owner});
        }
        if (!resolution.value) {
            Wh_Log(L"Style variable '%s' not yet defined; skipping style",
                   name.c_str());
            return std::nullopt;
        }
        if (!resolution.value->substitutable) {
            Wh_Log(
                L"Style variable '%s' is not substitutable (captured type "
                L"'%s'); skipping style",
                name.c_str(), resolution.value->stringForm.c_str());
            return std::nullopt;
        }
        return resolution.value->stringForm;
    }

    try {
        StyleVariableExpressionEvaluator eval(trimmed, context);
        return eval.Evaluate();
    } catch (StyleVariableSkipRequested const&) {
        Wh_Log(L"skip() reached in '%.*s'; leaving style unapplied",
               static_cast<int>(trimmed.size()), trimmed.data());
        throw;
    } catch (std::exception const& ex) {
        Wh_Log(L"Style variable expression failed: %S (in '%.*s')", ex.what(),
               static_cast<int>(trimmed.size()), trimmed.data());
        return std::nullopt;
    }
}

// Walks the input text, repeatedly expanding the innermost `{{ ... }}`
// substitution. Returns std::nullopt on parse failure (and logs a warning); a
// StyleVariableSkipRequested from an expression propagates out.
//
// Inner-matching rule: the first `}}` is paired with the *rightmost* `{{` that
// precedes it. So `{{{x}}}` -> `{` + value-of-x + `}` (literal outer braces).
//
// Substituted text is treated as literal (no further `{{...}}` expansion of the
// substituted output) to keep behavior predictable.
std::optional<std::wstring> ExpandStyleVariables(
    std::wstring_view input,
    const StyleVariableLookupContext* context) {
    std::wstring result(input);
    size_t scanFrom = 0;

    while (true) {
        size_t closePos = std::wstring::npos;
        for (size_t i = scanFrom; i + 1 < result.size(); i++) {
            if (result[i] == L'}' && result[i + 1] == L'}') {
                closePos = i;
                break;
            }
        }
        if (closePos == std::wstring::npos) {
            break;
        }

        // Find rightmost `{{` strictly before closePos. Search from closePos -
        // 1 downward; the pair occupies indices (j-1, j).
        size_t openPos = std::wstring::npos;
        if (closePos >= 2) {
            for (size_t j = closePos - 1; j >= 1; j--) {
                if (result[j - 1] == L'{' && result[j] == L'{') {
                    openPos = j - 1;
                    break;
                }
                if (j == 1) {
                    break;
                }
            }
        }

        if (openPos == std::wstring::npos) {
            Wh_Log(L"Unmatched '}}' in style value at offset %zu", closePos);
            return std::nullopt;
        }

        std::wstring_view exprText(result.data() + openPos + 2,
                                   closePos - openPos - 2);
        auto expanded = EvaluateStyleVariableExpression(exprText, context);
        if (!expanded) {
            return std::nullopt;
        }

        size_t spanLen = closePos + 2 - openPos;
        result.replace(openPos, spanLen, *expanded);
        scanFrom = openPos + expanded->size();
    }

    return result;
}

// Read a property's current effective value and convert it to a
// StyleVariableValue suitable for `{{Var}}` substitution. Numeric primitives
// produce both string + numeric forms and are flagged substitutable; boolean
// and string primitives are flagged substitutable but have no numeric form.
// Opaque types (brushes, thicknesses, etc.) record only the captured class name
// as a diagnostic and are NOT flagged substitutable -- the bare- identifier
// substitution path skips them rather than emitting a class name into the XAML
// output.
StyleVariableValue ReadCapturedStyleVariableValue(FrameworkElement element,
                                                  DependencyProperty property) {
    StyleVariableValue out;

    auto elementDo = element.as<DependencyObject>();
    winrt::Windows::Foundation::IInspectable value{nullptr};
    // Get effective value so layout-driven properties like ActualWidth (which
    // never have a local value) still capture.
    try {
        value = elementDo.GetValue(property);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
    if (!value || value == DependencyProperty::UnsetValue()) {
        out.stringForm = L"";
        return out;
    }

    try {
        if (auto unboxed = TryUnboxPropertyValue(value)) {
            out.stringForm = FormatUnboxedPropertyValue(*unboxed);
            out.numeric = UnboxedPropertyValueAsNumeric(*unboxed);
            out.substitutable = true;
            return out;
        }

        // Opaque value (brush, thickness, etc.). Stored as a diagnostic only;
        // not flagged substitutable, so bare `{{Var}}` skips the consuming
        // style with a clear log message rather than emitting `className` into
        // the XAML.
        out.stringForm = std::wstring(winrt::get_class_name(value));
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        out.stringForm = L"";
    }
    return out;
}

// Remove this (elementId, property) entry from the consumer lists of every
// variable named in oldDeps, then add it for every variable named in newDeps.
// `fallbackClassName` is stored on each newly-added consumer entry so the
// per-consumer context is preserved across propagations; it is irrelevant when
// newDeps is empty (pure-removal calls from the cleanup paths).
void UpdateStyleVariableConsumers(
    StyleVariableState* state,
    ElementId elementId,
    DependencyProperty property,
    PCWSTR fallbackClassName,
    const std::vector<StyleVariableDependency>& oldDeps,
    const std::vector<StyleVariableDependency>& newDeps) {
    if (!state) {
        // Without a registry there is nothing to clean up, and nowhere to
        // route propagations for new registrations (newDeps).
        return;
    }

    for (const auto& dep : oldDeps) {
        auto it = state->consumers.find(dep.name);
        if (it == state->consumers.end()) {
            continue;
        }
        auto& consumers = it->second;
        ReleaseStyleVariableElementRefs(
            state, elementId,
            std::erase_if(consumers, [&](const StyleVariableConsumer& c) {
                return c.elementId == elementId && c.property == property;
            }));
        if (consumers.empty()) {
            state->consumers.erase(it);
        }
    }

    std::wstring fallbackClassNameStr =
        fallbackClassName ? fallbackClassName : L"";
    for (const auto& dep : newDeps) {
        auto& consumers = state->consumers[dep.name];
        bool already = std::any_of(consumers.begin(), consumers.end(),
                                   [&](const StyleVariableConsumer& c) {
                                       return c.elementId == elementId &&
                                              c.property == property;
                                   });
        if (!already) {
            consumers.push_back({elementId, property, fallbackClassNameStr});
            AddStyleVariableElementRef(state, elementId);
        }
    }
}

// Value comparison of `a` and `b` as boxes of the first struct type in
// T, Ts... that `a` is a box of; nullopt when it is none of them.
template <typename T, typename... Ts>
std::optional<bool> SameBoxedStruct(
    winrt::Windows::Foundation::IInspectable const& a,
    winrt::Windows::Foundation::IInspectable const& b) {
    if (auto ra = a.try_as<winrt::Windows::Foundation::IReference<T>>()) {
        auto rb = b.try_as<winrt::Windows::Foundation::IReference<T>>();
        return rb && ra.Value() == rb.Value();
    }
    if constexpr (sizeof...(Ts) > 0) {
        return SameBoxedStruct<Ts...>(a, b);
    } else {
        return std::nullopt;
    }
}

// Whether two values read from a property are the same local value. XAML boxes
// value types anew on every read, so those compare by value: primitives and
// enums through TryUnboxPropertyValue, then the struct types styles commonly
// set. Any other boxed value type is taken as unchanged if
// `unknownBoxedValuesSame` is set: adopting a value that may be the mod's own
// would leave it in place on cleanup, the worse mistake. Reference types,
// UnsetValue included, compare by identity.
bool SameLocalValue(winrt::Windows::Foundation::IInspectable const& a,
                    winrt::Windows::Foundation::IInspectable const& b,
                    bool unknownBoxedValuesSame = true) {
    if (a == b) {
        return true;
    }
    if (!a || !b) {
        return false;
    }

    auto ua = TryUnboxPropertyValue(a);
    auto ub = TryUnboxPropertyValue(b);
    if (ua || ub) {
        return ua && ub &&
               std::visit(
                   [](auto const& x, auto const& y) -> bool {
                       using X = std::decay_t<decltype(x)>;
                       if constexpr (!std::is_same_v<
                                         X, std::decay_t<decltype(y)>>) {
                           return false;
                       } else if constexpr (std::is_floating_point_v<X>) {
                           return x == y || (std::isnan(x) && std::isnan(y));
                       } else {
                           return x == y;
                       }
                   },
                   *ua, *ub);
    }

    if (auto same = SameBoxedStruct<
            Thickness, CornerRadius, GridLength,
            winrt::Windows::Foundation::Point, winrt::Windows::Foundation::Size,
            winrt::Windows::Foundation::Rect, winrt::Windows::UI::Color,
            winrt::Windows::UI::Text::FontWeight>(a, b)) {
        return *same;
    }

    auto isBoxedValue = [](winrt::Windows::Foundation::IInspectable const& v) {
        return v.try_as<winrt::Windows::Foundation::IPropertyValue>() !=
                   nullptr ||
               std::wstring_view(winrt::get_class_name(v))
                   .starts_with(L"Windows.Foundation.IReference`1<");
    };
    return unknownBoxedValuesSame && isBoxedValue(a) && isBoxedValue(b);
}

// Whether templates are known to bind the property, by name, with a
// TemplateBinding to a property of another name, such as a ScrollBar's
// Visibility to ComputedVerticalScrollBarVisibility. Tallied from the control
// templates of the Windows SDK's generic.xaml and of WinUI.
bool IsTemplateBoundToOtherName(FrameworkElement const& element,
                                std::wstring_view name) {
    // Bound to a property of another name in about a quarter of the templates
    // or more.
    static constexpr std::wstring_view kOftenOtherName[] = {
        L"AllowDrop",
        L"CanDragItems",
        L"CanReorderItems",
        L"Child",
        L"Command",
        L"CommandParameter",
        L"Components",
        L"Content",
        L"ContentMargin",
        L"ContentTemplate",
        L"DataContext",
        L"Fill",
        L"Glyph",
        L"HorizontalAlignment",
        L"IsEnabled",
        L"ItemContainerStyle",
        L"ItemContainerStyleSelector",
        L"ItemTemplate",
        L"ItemTemplateSelector",
        L"ItemsSource",
        L"Margin",
        L"Maximum",
        L"MaximumRowsOrColumns",
        L"Opacity",
        L"RequestedTheme",
        L"Shape",
        L"Source",
        L"Stroke",
        L"StrokeThickness",
        L"Style",
        L"Text",
        L"To",
        L"Value",
        L"VerticalAlignment",
        L"ViewportSize",
        L"Visibility",
    };
    if (std::ranges::find(kOftenOtherName, name) != std::end(kOftenOtherName)) {
        return true;
    }

    // Bound to a property of another name only in the templates of these
    // controls, by property.
    static constexpr std::pair<std::wstring_view, std::wstring_view>
        kOtherNameByControl[] = {
            {L"Background", L"CalendarView"},
            {L"Background", L"SplitView"},
            {L"ContentTemplateSelector", L"Expander"},
            {L"FontSize", L"TreeViewItem"},
            {L"Foreground", L"CalendarView"},
            {L"Foreground", L"TreeViewItem"},
            {L"Height", L"Button"},
            {L"Height", L"ProgressBar"},
            {L"Width", L"Button"},
            {L"Width", L"NavigationView"},
            {L"Width", L"TextBox"},
        };
    if (std::ranges::find(
            kOtherNameByControl, name,
            &std::pair<std::wstring_view, std::wstring_view>::first) ==
        std::end(kOtherNameByControl)) {
        return false;
    }

    // The templated parent is taken to be the nearest Control ancestor.
    for (auto parent = Media::VisualTreeHelper::GetParent(element); parent;
         parent = Media::VisualTreeHelper::GetParent(parent)) {
        if (!parent.try_as<Controls::Control>()) {
            continue;
        }

        auto fullClassName = winrt::get_class_name(parent);
        std::wstring_view className = fullClassName;
        className = className.substr(className.rfind(L'.') + 1);
        return std::ranges::find(
                   kOtherNameByControl,
                   std::pair<std::wstring_view, std::wstring_view>{
                       name, className}) != std::end(kOtherNameByControl);
    }

    return false;
}

// A TemplateBinding can't be set again, so a binding to the templated parent's
// property of the same name stands in for one. It's kept only if it gives back
// the value the property had, which also rules out most bindings to a property
// of another name that IsTemplateBoundToOtherName doesn't know of.
bool BindToTemplatedParent(
    FrameworkElement const& element,
    DependencyProperty const& property,
    winrt::Windows::Foundation::IInspectable const& value) {
    auto name = GetPropertyName(property);
    if (name.empty() || IsTemplateBoundToOtherName(element, name)) {
        return false;
    }

    try {
        Data::RelativeSource relativeSource;
        relativeSource.Mode(Data::RelativeSourceMode::TemplatedParent);
        Data::Binding binding;
        binding.RelativeSource(relativeSource);
        binding.Path(PropertyPath(name));
        element.SetBinding(property, binding);
        if (SameLocalValue(element.GetAnimationBaseValue(property), value,
                           /*unknownBoxedValuesSame=*/false)) {
            Wh_Log(L"Bound %s to the templated parent", name.c_str());
            return true;
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    Wh_Log(L"Binding %s to the templated parent didn't give back its value",
           name.c_str());
    return false;
}

// Puts back the value the property had before the style. The target's image
// entry goes with the style's value: a retry would put that image back, and the
// restored image's load events would be taken for it.
void RestoreOriginalValue(DependencyObject elementDo,
                          DependencyProperty property,
                          OriginalValue const& originalValue) {
    UntrackImageTarget(elementDo, property);

    auto element = elementDo.try_as<FrameworkElement>();
    if (element && originalValue.binding) {
        try {
            element.SetBinding(property, originalValue.binding);
            return;
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    if (element && originalValue.templateBound &&
        BindToTemplatedParent(element, property, originalValue.value)) {
        return;
    }

    SetOrClearValue(elementDo, property, originalValue.value,
                    /*initialApply=*/false, /*styleValue=*/false);
}

// Before animating a property of a brush or a transform, such as Fill.Color in
// ProgressBar's paused state, XAML replaces the value with a copy of it, unless
// the value is such a copy itself. Whether `value` is one shows in whether a
// storyboard that targets it through a holder replaces the holder's value.
bool IsXamlAnimationCopy(
    winrt::Windows::Foundation::IInspectable const& value) {
    DependencyObject holder{nullptr};
    DependencyProperty property{nullptr};
    PCWSTR path = nullptr;
    if (value.try_as<Media::SolidColorBrush>() ||
        value.try_as<Media::LinearGradientBrush>()) {
        holder = Controls::Border();
        property = Controls::Border::BackgroundProperty();
        path = L"(Border.Background).(Brush.Opacity)";
    } else if (value.try_as<Media::Transform>()) {
        // A path which doesn't resolve is an error, so it names a property of
        // the transform's own type.
        holder = Media::SolidColorBrush();
        property = Media::Brush::TransformProperty();
        if (value.try_as<Media::TranslateTransform>()) {
            path = L"(Brush.Transform).(TranslateTransform.X)";
        } else if (value.try_as<Media::ScaleTransform>()) {
            path = L"(Brush.Transform).(ScaleTransform.ScaleX)";
        } else if (value.try_as<Media::RotateTransform>()) {
            path = L"(Brush.Transform).(RotateTransform.Angle)";
        } else if (value.try_as<Media::SkewTransform>()) {
            path = L"(Brush.Transform).(SkewTransform.AngleX)";
        } else if (value.try_as<Media::CompositeTransform>()) {
            path = L"(Brush.Transform).(CompositeTransform.Rotation)";
        } else if (value.try_as<Media::MatrixTransform>()) {
            path = L"(Brush.Transform).(MatrixTransform.Matrix)";
        } else if (value.try_as<Media::TransformGroup>()) {
            path = L"(Brush.Transform).(TransformGroup.Children)";
        }
    }

    if (!path) {
        return false;
    }

    try {
        holder.SetValue(property, value);
        // Without key frames, beginning the storyboard only resolves the path.
        Media::Animation::ObjectAnimationUsingKeyFrames animation;
        Media::Animation::Storyboard::SetTarget(animation, holder);
        Media::Animation::Storyboard::SetTargetProperty(animation, path);
        Media::Animation::Storyboard storyboard;
        storyboard.Children().Append(animation);
        storyboard.Begin();
        storyboard.Stop();
        return holder.ReadLocalValue(property) == value;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return false;
    }
}

// Whether `value` is XAML's animation copy of `applied`. XAML copies only the
// property's current value, so a copy of the same type is taken to be one of
// `applied`.
bool IsAnimationCopy(winrt::Windows::Foundation::IInspectable const& value,
                     winrt::Windows::Foundation::IInspectable const& applied) {
    return value && applied && value != applied &&
           winrt::get_class_name(value) == winrt::get_class_name(applied) &&
           IsXamlAnimationCopy(value);
}

// XAML's animation copy of a XamlCompositionBrushBase is an instance of that
// base class itself, which nothing else creates. It lacks the original's
// composition brush, so it renders nothing.
bool IsCompositionBrushCopy(
    winrt::Windows::Foundation::IInspectable const& value) {
    return value && std::wstring_view(winrt::get_class_name(value)) ==
                        winrt::name_of<Media::XamlCompositionBrushBase>();
}

// Let XAML's animation copy of the applied value stand in for it. Applying the
// value again would make the running animation change it in place, for every
// element that shares it. A composition brush's copy renders nothing, so it
// isn't taken.
bool TakeAnimationCopyAsApplied(
    FrameworkElement element,
    DependencyProperty property,
    ElementPropertyCustomizationState* propertyCustomizationState) {
    auto localValue = element.ReadLocalValue(property);
    if (!IsAnimationCopy(localValue,
                         propertyCustomizationState->lastAppliedValue)) {
        return false;
    }

    Wh_Log(L"Taking animation copy of the applied value");
    propertyCustomizationState->lastAppliedValue = localValue;
    return true;
}

// Record a write by something other than the mod as the property's pre-style
// value. A local value still equal to the one the mod applied means nothing
// external happened (animating the property changes only the effective value),
// and adopting the mod's own brush would make it survive cleanup and crash when
// the DLL is unloaded. An image which a retry assigned is the mod's too, and so
// is XAML's animation copy of the applied value.
void AdoptExternalValueAsOriginal(
    FrameworkElement element,
    DependencyProperty property,
    ElementPropertyCustomizationState* propertyCustomizationState) {
    if (!propertyCustomizationState->customValue) {
        return;
    }
    auto original = ReadOriginalValue(element, property);
    auto const& localValue = original.value;
    if (!SameLocalValue(localValue,
                        propertyCustomizationState->lastAppliedValue) &&
        !IsImageRetryValue(element, property, localValue) &&
        !IsCompositionBrushCopy(localValue) &&
        !IsAnimationCopy(localValue,
                         propertyCustomizationState->lastAppliedValue)) {
        propertyCustomizationState->originalValue = std::move(original);
    }
}

// Put the property back to its pre-style value and forget what was applied.
// Leaves the dynamic template alone, so a later variable change can apply the
// style again.
void UnapplyStyleValue(
    FrameworkElement element,
    DependencyProperty property,
    ElementPropertyCustomizationState* propertyCustomizationState) {
    AdoptExternalValueAsOriginal(element, property, propertyCustomizationState);
    if (propertyCustomizationState->originalValue) {
        bool wasModifying = g_elementPropertyModifying;
        g_elementPropertyModifying = true;
        RestoreOriginalValue(element, property,
                             *propertyCustomizationState->originalValue);
        g_elementPropertyModifying = wasModifying;
        propertyCustomizationState->originalValue.reset();
    }
    propertyCustomizationState->lastAppliedValue = nullptr;
    propertyCustomizationState->customValue.reset();
}

// Re-evaluate the dynamic template stored on `propertyCustomizationState` and
// return the resolved IInspectable / XamlBlurBrushParams ready to be applied.
// Updates the (elementId, property) -> state->consumers registry to match the
// freshly computed dependency set so future variable changes route to this
// property. The dependency registry is committed *before* the final XAML
// resolution attempt: ExpandStyleVariables records every variable name it scans
// into newDeps even on partial parse failure, which lets a future change to any
// of those variables re-enter this function and retry. The trade-off is that on
// resolution failure the caller's last-good `customValue` is preserved (we
// return std::nullopt and the caller leaves the property as-is); this
// self-heals on the next variable change.
//
// `fallbackClassName` is the consumer-element's own fallback class name (the
// one that was used when matching the consumer's target rule), which is
// generally NOT the same as the capturer's. It is what
// ResolveExpandedSinglePropertyValue feeds to the synthetic <Style> used to
// re-parse the rule body, and it is also stored on each new
// StyleVariableConsumer entry so subsequent propagations route through this
// same context.
//
// `elementCustomizationState` is the consumer's own entry when the caller
// already has it, saving the lookup needed to rank captures by proximity; pass
// nullptr to have it looked up from `elementId`.
//
// Returns std::nullopt if the state has no template, expansion failed, or XAML
// resolution failed. A skip() in the rule body also yields std::nullopt, after
// putting the property back to its original value.
std::optional<PropertyOverrideValue> ResolveDynamicStyleValue(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    DependencyProperty property,
    PCWSTR fallbackClassName,
    ElementPropertyCustomizationState* propertyCustomizationState,
    ElementCustomizationState* elementCustomizationState) {
    if (!propertyCustomizationState->dynamicTemplate) {
        return std::nullopt;
    }

    const auto& tmpl = *propertyCustomizationState->dynamicTemplate;

    if (!elementCustomizationState) {
        if (auto it = g_elementsCustomizationState.find(elementId);
            it != g_elementsCustomizationState.end()) {
            elementCustomizationState = &it->second;
        }
    }

    ElementTreeNode const* consumerNode =
        elementCustomizationState
            ? EnsureElementTreeNode(*elementCustomizationState)
            : nullptr;

    std::vector<StyleVariableDependency> newDeps;
    StyleVariableLookupContext context{state, consumerNode, &newDeps};
    std::optional<std::wstring> expanded;
    bool skipped = false;
    try {
        expanded = ExpandStyleVariables(tmpl.rawValue, &context);
    } catch (StyleVariableSkipRequested const&) {
        skipped = true;
    }

    UpdateStyleVariableConsumers(
        state, elementId, property, fallbackClassName,
        propertyCustomizationState->variableDependencies, newDeps);
    propertyCustomizationState->variableDependencies = std::move(newDeps);

    if (skipped) {
        // Every variable that decides whether skip() is reached was read
        // before it, so targeted propagation still reaches this property.
        propertyCustomizationState->lastResolveFailed = false;
        UnapplyStyleValue(element, property, propertyCustomizationState);
        return std::nullopt;
    }

    if (!expanded) {
        propertyCustomizationState->lastResolveFailed = true;
        return std::nullopt;
    }

    auto typeName = winrt::get_class_name(element);
    auto resolved = ResolveExpandedSinglePropertyValue(
        std::wstring_view(typeName),
        fallbackClassName ? std::wstring_view(fallbackClassName)
                          : winrt::name_of<FrameworkElement>(),
        tmpl.propertyName, *expanded, tmpl.isXamlValue);
    if (!resolved) {
        Wh_Log(
            L"Dynamic style resolution failed for '%s' on %s; keeping "
            L"previously applied value",
            tmpl.propertyName.c_str(), typeName.c_str());
    }
    propertyCustomizationState->lastResolveFailed = !resolved;
    return resolved;
}

// Whether a change to `varName` can alter this property's resolved value.
// `changedOwner` is set when one capture's value changed: only consumers that
// read from that capture are affected. It is empty when the set of captures
// changed instead, in which case `winningOwner` is the capture the consumer
// would read now, and only a consumer whose recorded owner differs needs
// redoing.
bool StyleVariableChangeAffectsConsumer(
    const ElementPropertyCustomizationState& propertyCustomizationState,
    const std::wstring& varName,
    std::optional<ElementId> changedOwner,
    ElementId winningOwner) {
    if (propertyCustomizationState.lastResolveFailed) {
        return true;
    }

    for (const auto& dep : propertyCustomizationState.variableDependencies) {
        if (dep.name != varName) {
            continue;
        }

        return changedOwner ? dep.owner == *changedOwner
                            : dep.owner != winningOwner;
    }

    return false;
}

// Re-evaluate the dependent styles a change to `varName` can actually reach.
// Each consumer carries its own fallbackClassName (recorded when the consumer
// was registered), so propagation uses the consumer's own match-site context to
// re-parse the rule body, even when the capturer was matched against a
// different type/fallback class.
void PropagateStyleVariableChangeCore(StyleVariableState* state,
                                      const std::wstring& varName,
                                      std::optional<ElementId> changedOwner) {
    auto consumersIt = state->consumers.find(varName);
    if (consumersIt == state->consumers.end()) {
        return;
    }

    // Only the ranking varies per consumer, so the captures' spine nodes are
    // resolved once for the whole pass. Needed only when the set of captures
    // changed; a value change routes by the recorded owner instead.
    std::vector<StyleVariableCandidate> candidates;
    if (!changedOwner) {
        if (auto varIt = state->variables.find(varName);
            varIt != state->variables.end()) {
            candidates = SnapshotStyleVariableCaptures(varIt->second);
        }
    }

    auto consumersCopy = consumersIt->second;
    for (const auto& consumer : consumersCopy) {
        auto stateIt = g_elementsCustomizationState.find(consumer.elementId);
        if (stateIt == g_elementsCustomizationState.end()) {
            continue;
        }
        // A reference rather than the iterator: applying a style below can
        // realize children, which re-enters ApplyCustomizations and may rehash
        // g_elementsCustomizationState. Rehashing invalidates iterators but not
        // references to the mapped values. A re-entrant cleanup or re-apply of
        // this same elementId would invalidate both the reference and the loop
        // below, but the re-entrancy is for the newly realized children.
        auto& elementState = stateIt->second;

        auto element = elementState.element;

        // A handful of pointer comparisons against the snapshot above, far
        // cheaper than the re-parse it avoids.
        ElementId winningOwner =
            changedOwner ? ElementId::None
                         : PickWinningCaptureOwner(
                               candidates, EnsureElementTreeNode(elementState));

        PCWSTR consumerFallbackClassName =
            consumer.fallbackClassName.empty()
                ? nullptr
                : consumer.fallbackClassName.c_str();

        for (auto& [vsg, vsgState] : elementState.perVisualStateGroup) {
            auto propIt =
                vsgState->propertyCustomizationStates.find(consumer.property);
            if (propIt == vsgState->propertyCustomizationStates.end()) {
                continue;
            }
            auto& propState = propIt->second;
            if (!propState.dynamicTemplate) {
                continue;
            }

            if (!StyleVariableChangeAffectsConsumer(
                    propState, varName, changedOwner, winningOwner)) {
                continue;
            }

            auto resolved = ResolveDynamicStyleValue(
                state, consumer.elementId, element, consumer.property,
                consumerFallbackClassName, &propState, &elementState);
            if (!resolved) {
                continue;
            }
            AdoptExternalValueAsOriginal(element, consumer.property,
                                         &propState);
            if (!propState.originalValue) {
                propState.originalValue =
                    ReadOriginalValue(element, consumer.property);
            }
            propState.customValue = *resolved;

            bool wasModifying = g_elementPropertyModifying;
            g_elementPropertyModifying = true;
            propState.lastAppliedValue =
                SetOrClearValue(element, consumer.property, *resolved);
            g_elementPropertyModifying = wasModifying;
        }
    }
}

// Notify the styles that depend on `varName`. `changedOwner` names the capture
// whose value changed, or is empty when captures were added or removed.
//
// Applying a style can realize children (running ApplyCustomizations, which
// adds captures) or write a captured property (running a capture callback,
// which g_elementPropertyModifying deliberately does not suppress), so this
// re-enters. Nested calls queue instead of running, and the outermost frame
// drains the queue, which also coalesces a burst into one pass.
void PropagateStyleVariableChange(StyleVariableState* state,
                                  const std::wstring& varName,
                                  std::optional<ElementId> changedOwner) {
    PendingStyleVariablePropagation propagation{state, varName, changedOwner};

    if (g_styleVariablePropagationDepth > 0) {
        auto& pending = g_pendingStyleVariablePropagations;
        if (std::find(pending.begin(), pending.end(), propagation) ==
            pending.end()) {
            pending.push_back(std::move(propagation));
        }
        return;
    }

    StyleVariableStatePin statePin;

    struct DepthScope {
        DepthScope() { g_styleVariablePropagationDepth++; }
        ~DepthScope() { g_styleVariablePropagationDepth--; }
    } depthScope;

    PropagateStyleVariableChangeCore(state, varName, changedOwner);

    // A style that writes a property some rule captures keeps refilling the
    // queue. The unchanged-value fast path settles most such loops within a
    // round or two; a value that oscillates never settles, so give up loudly
    // instead of hanging the UI thread.
    constexpr int kMaxDrainRounds = 32;

    for (int round = 0; !g_pendingStyleVariablePropagations.empty(); round++) {
        if (round >= kMaxDrainRounds) {
            Wh_Log(
                L"Style variables did not settle after %d rounds; dropping %zu "
                L"queued update(s)",
                kMaxDrainRounds, g_pendingStyleVariablePropagations.size());
            g_pendingStyleVariablePropagations.clear();
            break;
        }

        auto pending = std::move(g_pendingStyleVariablePropagations);
        g_pendingStyleVariablePropagations.clear();
        for (const auto& pendingPropagation : pending) {
            PropagateStyleVariableChangeCore(pendingPropagation.state,
                                             pendingPropagation.varName,
                                             pendingPropagation.changedOwner);
        }
    }
}

// std::optional<double>'s operator== follows IEEE (NaN != NaN), which would
// report a NaN capture such as Height=Auto as changed on every re-read.
bool SameNumericValue(const std::optional<double>& a,
                      const std::optional<double>& b) {
    if (a.has_value() != b.has_value()) {
        return false;
    }
    return !a || *a == *b || (std::isnan(*a) && std::isnan(*b));
}

// Store a capture's freshly read value and notify dependents if it changed.
// The comparison is against this capture's own previous value: comparing
// against whichever capture currently wins would silently drop a second
// capturer's change whenever it happened to match. Used by every path that
// publishes a captured value -- the per-property capture callback and the
// SizeChanged catch-all -- so the no-op fast path applies uniformly.
void SetStyleVariableIfChangedAndPropagate(StyleVariableState* state,
                                           const std::wstring& varName,
                                           ElementId owner,
                                           StyleVariableValue value) {
    auto varIt = state->variables.find(varName);
    if (varIt == state->variables.end()) {
        return;
    }

    auto& captures = varIt->second;
    auto it = std::find_if(captures.begin(), captures.end(),
                           [owner](const StyleVariableCapture& capture) {
                               return capture.elementId == owner;
                           });
    if (it == captures.end()) {
        // The capture was torn down between the notification and here.
        return;
    }

    if (it->value.stringForm == value.stringForm &&
        SameNumericValue(it->value.numeric, value.numeric) &&
        it->value.substitutable == value.substitutable) {
        Wh_Log(L"Style variable '%s' unchanged at '%s'", varName.c_str(),
               value.stringForm.c_str());
        return;
    }

    Wh_Log(L"Style variable '%s' changed: '%s' -> '%s'", varName.c_str(),
           it->value.stringForm.c_str(), value.stringForm.c_str());
    it->value = std::move(value);
    PropagateStyleVariableChange(state, varName, owner);
}

// True for layout-driven DPs whose updates do not fire
// RegisterPropertyChangedCallback on UWP, so capture rules on those DPs need
// `FrameworkElement.SizeChanged` as their notification source instead.
bool IsLayoutDrivenSizeProperty(DependencyProperty property) {
    return property == FrameworkElement::ActualWidthProperty() ||
           property == FrameworkElement::ActualHeightProperty();
}

// Wire up `Property=>VarName` capture rules for an element. Called once per
// matched element (captures are not visual-state-aware). Seeds the variables
// from the current property values, registers per-DP property-changed
// callbacks, and -- because UWP's ActualWidth/ActualHeight don't fire those
// callbacks on layout -- subscribes to FrameworkElement.SizeChanged as a
// catch-all that re-reads every active capture on resize.
//
// Seeding writes the captured values into state->variables in a single batch
// (to avoid intermediate inconsistent states for consumers that depend on
// multiple variables from this element) and only then propagates. Every seeded
// name propagates, even one whose value matches an existing capture's: adding a
// capture changes which captures a consumer chooses between, so the consumers
// have to be re-scored regardless of the value. The function does not need the
// capturer's fallbackClassName: each StyleVariableConsumer entry already
// carries its own consumer-side fallback, so propagation routes through the
// right context per consumer.
void SetUpCapturesForElement(StyleVariableState* state,
                             ElementId elementId,
                             FrameworkElement element,
                             const std::vector<CaptureSpec>& captures,
                             ElementCustomizationState* elementState) {
    if (captures.empty()) {
        return;
    }

    auto elementDo = element.as<DependencyObject>();

    std::weak_ptr<StyleVariableState> weakState = state->weak_from_this();

    // Names seeded below, propagated once the whole batch is in place.
    std::vector<std::wstring> seededVarNames;
    seededVarNames.reserve(captures.size());

    // Captures whose source DP is layout-driven (ActualWidth/ActualHeight) need
    // a SizeChanged subscription as their notification source. Collect them so
    // we only subscribe once and only when needed.
    std::vector<std::pair<DependencyProperty, std::wstring>>
        sizeChangedCaptures;

    for (const auto& capture : captures) {
        const auto [it, inserted] =
            elementState->captureCustomizationStates.insert(
                {capture.property, {}});
        if (!inserted) {
            // Same DP captured twice on this element (different rules with the
            // same property); keep the first and warn so the dropped second is
            // not a silent footgun for users who later try to reference the
            // dropped variable in a `{{...}}` substitution.
            Wh_Log(
                L"Capture for property already registered on %s; "
                L"dropping duplicate variable '%s' (kept: '%s')",
                winrt::get_class_name(element).c_str(), capture.varName.c_str(),
                it->second.varName.c_str());
            continue;
        }
        auto& captureState = it->second;
        captureState.varName = capture.varName;

        auto value = ReadCapturedStyleVariableValue(element, capture.property);

        // No entry for this element can exist yet: the insert above rejects a
        // second capture of the same DP, and FindElementPropertyOverrides
        // rejects a second capture of the same name.
        auto& capturesForVar = state->variables[capture.varName];
        Wh_Log(
            L"Seeding capture variable '%s' from %s with value '%s' "
            L"(%zu other capture(s))",
            capture.varName.c_str(), winrt::get_class_name(element).c_str(),
            value.stringForm.c_str(), capturesForVar.size());
        capturesForVar.push_back({elementId, std::move(value)});
        AddStyleVariableElementRef(state, elementId);

        seededVarNames.push_back(capture.varName);

        if (IsLayoutDrivenSizeProperty(capture.property)) {
            sizeChangedCaptures.push_back({capture.property, capture.varName});
            // No property-changed callback: the DP doesn't fire one for layout
            // updates anyway, and SizeChanged below covers it.
            continue;
        }

        std::wstring varName = capture.varName;
        captureState.propertyChangedToken =
            elementDo.RegisterPropertyChangedCallback(
                capture.property,
                [weakState, varName, elementId](DependencyObject sender,
                                                DependencyProperty property) {
                    auto state = weakState.lock();
                    if (!state) {
                        return;
                    }
                    auto element = sender.try_as<FrameworkElement>();
                    if (!element) {
                        return;
                    }
                    auto value =
                        ReadCapturedStyleVariableValue(element, property);
                    SetStyleVariableIfChangedAndPropagate(
                        state.get(), varName, elementId, std::move(value));
                });
    }

    if (!sizeChangedCaptures.empty()) {
        elementState->captureSizeChangedToken = element.SizeChanged(
            [weakState, elementId,
             sizeChangedCaptures = std::move(sizeChangedCaptures)](
                winrt::Windows::Foundation::IInspectable const& sender,
                SizeChangedEventArgs const& e) {
                auto state = weakState.lock();
                if (!state) {
                    return;
                }
                auto element = sender.try_as<FrameworkElement>();
                if (!element) {
                    return;
                }
                Wh_Log(L"SizeChanged on %s: %.3fx%.3f",
                       winrt::get_class_name(element).c_str(),
                       e.NewSize().Width, e.NewSize().Height);
                for (const auto& [property, varName] : sizeChangedCaptures) {
                    auto value =
                        ReadCapturedStyleVariableValue(element, property);
                    SetStyleVariableIfChangedAndPropagate(
                        state.get(), varName, elementId, std::move(value));
                }
            });
    }

    // The new captures may be closer to consumers registered before this
    // element was matched than whatever they were reading.
    for (const auto& varName : seededVarNames) {
        PropagateStyleVariableChange(state, varName, std::nullopt);
    }
}

// Tear down capture subscriptions for an element. Called from
// CleanupCustomizations and UninitializeSettingsAndTap before the
// ElementCustomizationState entry is erased.
void RestoreCapturesForElement(FrameworkElement element,
                               const ElementCustomizationState& elementState) {
    for (const auto& [property, captureState] :
         elementState.captureCustomizationStates) {
        if (!captureState.propertyChangedToken) {
            continue;
        }
        try {
            element.UnregisterPropertyChangedCallback(
                property, captureState.propertyChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    if (elementState.captureSizeChangedToken) {
        try {
            element.SizeChanged(elementState.captureSizeChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }
}

// Take an element's captures out of the registry, returning the names they were
// under. Other elements may still capture the same names, so a name only
// becomes undefined once its last capture is gone.
std::vector<std::wstring> WithdrawCapturesForElement(
    StyleVariableState* state,
    ElementId elementId,
    const ElementCustomizationState& elementState) {
    std::vector<std::wstring> varNames;

    for (const auto& [property, captureState] :
         elementState.captureCustomizationStates) {
        if (captureState.varName.empty()) {
            continue;
        }

        auto varIt = state->variables.find(captureState.varName);
        if (varIt == state->variables.end()) {
            continue;
        }

        size_t removed = std::erase_if(
            varIt->second, [elementId](const StyleVariableCapture& capture) {
                return capture.elementId == elementId;
            });
        if (!removed) {
            continue;
        }

        ReleaseStyleVariableElementRefs(state, elementId, removed);

        varNames.push_back(captureState.varName);
        if (varIt->second.empty()) {
            state->variables.erase(varIt);
        }
    }

    return varNames;
}

// Put back the captures WithdrawCapturesForElement took out, returning the
// names they're under. Values are read afresh: the capture callbacks drop
// changes for a capture that isn't in the registry.
std::vector<std::wstring> RepublishCapturesForElement(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    const ElementCustomizationState& elementState) {
    std::vector<std::wstring> varNames;

    for (const auto& [property, captureState] :
         elementState.captureCustomizationStates) {
        if (captureState.varName.empty()) {
            continue;
        }

        auto& captures = state->variables[captureState.varName];
        if (std::any_of(captures.begin(), captures.end(),
                        [elementId](const StyleVariableCapture& capture) {
                            return capture.elementId == elementId;
                        })) {
            continue;
        }

        captures.push_back(
            {elementId, ReadCapturedStyleVariableValue(element, property)});
        AddStyleVariableElementRef(state, elementId);

        varNames.push_back(captureState.varName);
    }

    return varNames;
}

void ApplyCustomizationsForVisualStateGroup(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    VisualStateGroup visualStateGroup,
    PCWSTR fallbackClassName,
    PropertyOverrides propertyOverrides,
    std::shared_ptr<ElementCustomizationStateForVisualStateGroup>
        elementCustomizationStateForVisualStateGroup) {
    auto elementDo = element.as<DependencyObject>();

    VisualState currentVisualState(
        visualStateGroup ? visualStateGroup.CurrentState() : nullptr);

    std::wstring currentVisualStateName(
        currentVisualState ? currentVisualState.Name() : L"");

    for (const auto& [property, valuesPerVisualState] : propertyOverrides) {
        const auto [propertyCustomizationStatesIt, inserted] =
            elementCustomizationStateForVisualStateGroup
                ->propertyCustomizationStates.insert({property, {}});
        if (!inserted) {
            continue;
        }

        auto& propertyCustomizationState =
            propertyCustomizationStatesIt->second;

        auto it = valuesPerVisualState.find(currentVisualStateName);
        if (it == valuesPerVisualState.end() &&
            !currentVisualStateName.empty()) {
            it = valuesPerVisualState.find(L"");
        }

        if (it != valuesPerVisualState.end()) {
            std::optional<PropertyOverrideValue> resolved;
            if (auto* tmpl = std::get_if<DynamicStyleTemplate>(&it->second)) {
                propertyCustomizationState.dynamicTemplate = *tmpl;
                resolved = ResolveDynamicStyleValue(
                    state, elementId, element, property, fallbackClassName,
                    &propertyCustomizationState,
                    /*elementCustomizationState=*/nullptr);
            } else {
                resolved = it->second;
            }

            if (resolved) {
                propertyCustomizationState.originalValue =
                    ReadOriginalValue(element, property);
                propertyCustomizationState.customValue = *resolved;
                propertyCustomizationState.lastAppliedValue = SetOrClearValue(
                    element, property, *resolved, /*initialApply=*/true);
            }
        }

        // Shares ownership of the group, which keeps its entries for as long
        // as it lives.
        std::weak_ptr<ElementPropertyCustomizationState>
            weakPropertyCustomizationState =
                std::shared_ptr<ElementPropertyCustomizationState>(
                    elementCustomizationStateForVisualStateGroup,
                    &propertyCustomizationState);

        propertyCustomizationState.propertyChangedToken =
            elementDo.RegisterPropertyChangedCallback(
                property,
                [weakPropertyCustomizationState](DependencyObject sender,
                                                 DependencyProperty property) {
                    if (g_elementPropertyModifying) {
                        return;
                    }

                    auto propertyCustomizationState =
                        weakPropertyCustomizationState.lock();
                    if (!propertyCustomizationState) {
                        return;
                    }

                    auto element = sender.try_as<FrameworkElement>();
                    if (!element) {
                        return;
                    }

                    if (!propertyCustomizationState->customValue) {
                        return;
                    }

                    if (TakeAnimationCopyAsApplied(
                            element, property,
                            propertyCustomizationState.get())) {
                        return;
                    }

                    AdoptExternalValueAsOriginal(
                        element, property, propertyCustomizationState.get());

                    Wh_Log(L"Re-applying style for %s",
                           winrt::get_class_name(element).c_str());

                    g_elementPropertyModifying = true;
                    propertyCustomizationState->lastAppliedValue =
                        SetOrClearValue(
                            element, property,
                            *propertyCustomizationState->customValue);
                    g_elementPropertyModifying = false;
                });
    }

    if (visualStateGroup) {
        std::wstring fallbackClassNameStr =
            fallbackClassName ? fallbackClassName : L"";
        std::weak_ptr<StyleVariableState> weakState = state->weak_from_this();
        std::weak_ptr<ElementCustomizationStateForVisualStateGroup>
            weakElementCustomizationStateForVisualStateGroup =
                elementCustomizationStateForVisualStateGroup;
        elementCustomizationStateForVisualStateGroup
            ->visualStateGroupCurrentStateChangedToken =
            visualStateGroup.CurrentStateChanged(
                [weakState, propertyOverrides, elementId, fallbackClassNameStr,
                 weakElementCustomizationStateForVisualStateGroup](
                    winrt::Windows::Foundation::IInspectable const& sender,
                    VisualStateChangedEventArgs const& e) {
                    auto state = weakState.lock();
                    auto elementCustomizationStateForVisualStateGroup =
                        weakElementCustomizationStateForVisualStateGroup.lock();
                    if (!state ||
                        !elementCustomizationStateForVisualStateGroup) {
                        return;
                    }

                    auto elementStateIt =
                        g_elementsCustomizationState.find(elementId);
                    if (elementStateIt == g_elementsCustomizationState.end()) {
                        return;
                    }

                    auto element = elementStateIt->second.element;

                    Wh_Log(L"Re-applying all styles for %s",
                           winrt::get_class_name(element).c_str());

                    g_elementPropertyModifying = true;

                    auto& propertyCustomizationStates =
                        elementCustomizationStateForVisualStateGroup
                            ->propertyCustomizationStates;

                    PCWSTR fallbackClassNamePtr =
                        fallbackClassNameStr.empty()
                            ? nullptr
                            : fallbackClassNameStr.c_str();

                    for (const auto& [property, valuesPerVisualState] :
                         propertyOverrides) {
                        auto& propertyCustomizationState =
                            propertyCustomizationStates.at(property);

                        auto newState = e.NewState();
                        auto newStateName =
                            std::wstring{newState ? newState.Name() : L""};
                        auto it = valuesPerVisualState.find(newStateName);
                        if (it == valuesPerVisualState.end()) {
                            it = valuesPerVisualState.find(L"");
                            if (it != valuesPerVisualState.end()) {
                                auto oldState = e.OldState();
                                auto oldStateName = std::wstring{
                                    oldState ? oldState.Name() : L""};
                                if (!valuesPerVisualState.contains(
                                        oldStateName)) {
                                    continue;
                                }
                            }
                        }

                        if (it != valuesPerVisualState.end()) {
                            std::optional<PropertyOverrideValue> resolved;
                            if (auto* tmpl = std::get_if<DynamicStyleTemplate>(
                                    &it->second)) {
                                propertyCustomizationState.dynamicTemplate =
                                    *tmpl;
                                resolved = ResolveDynamicStyleValue(
                                    state.get(), elementId, element, property,
                                    fallbackClassNamePtr,
                                    &propertyCustomizationState,
                                    /*elementCustomizationState=*/nullptr);
                            } else {
                                // Transitioning from dynamic to static for this
                                // visual state: clear template metadata and
                                // unregister consumer entries.
                                if (propertyCustomizationState
                                        .dynamicTemplate) {
                                    UpdateStyleVariableConsumers(
                                        state.get(), elementId, property,
                                        /*fallbackClassName=*/nullptr,
                                        propertyCustomizationState
                                            .variableDependencies,
                                        {});
                                    propertyCustomizationState
                                        .variableDependencies.clear();
                                    propertyCustomizationState.dynamicTemplate
                                        .reset();
                                }

                                resolved = it->second;
                            }

                            if (resolved) {
                                AdoptExternalValueAsOriginal(
                                    element, property,
                                    &propertyCustomizationState);
                                if (!propertyCustomizationState.originalValue) {
                                    propertyCustomizationState.originalValue =
                                        ReadOriginalValue(element, property);
                                }

                                propertyCustomizationState.customValue =
                                    *resolved;
                                propertyCustomizationState.lastAppliedValue =
                                    SetOrClearValue(element, property,
                                                    *resolved);
                            }
                        } else {
                            if (propertyCustomizationState.dynamicTemplate) {
                                UpdateStyleVariableConsumers(
                                    state.get(), elementId, property,
                                    /*fallbackClassName=*/nullptr,
                                    propertyCustomizationState
                                        .variableDependencies,
                                    {});
                                propertyCustomizationState.variableDependencies
                                    .clear();
                                propertyCustomizationState.dynamicTemplate
                                    .reset();
                            }
                            UnapplyStyleValue(element, property,
                                              &propertyCustomizationState);
                        }
                    }

                    g_elementPropertyModifying = false;
                });
    }
}

void RestoreCustomizationsForVisualStateGroup(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    VisualStateGroup visualStateGroup,
    const ElementCustomizationStateForVisualStateGroup&
        elementCustomizationStateForVisualStateGroup) {
    // Before the properties are restored, so that a visual state change which
    // restoring one causes can't apply the style again.
    if (visualStateGroup && elementCustomizationStateForVisualStateGroup
                                .visualStateGroupCurrentStateChangedToken) {
        try {
            visualStateGroup.CurrentStateChanged(
                elementCustomizationStateForVisualStateGroup
                    .visualStateGroupCurrentStateChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    for (const auto& [property, propState] :
         elementCustomizationStateForVisualStateGroup
             .propertyCustomizationStates) {
        try {
            element.UnregisterPropertyChangedCallback(
                property, propState.propertyChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }

        if (!propState.variableDependencies.empty()) {
            UpdateStyleVariableConsumers(state, elementId, property,
                                         /*fallbackClassName=*/nullptr,
                                         propState.variableDependencies, {});
        }

        if (propState.originalValue) {
            RestoreOriginalValue(element, property, *propState.originalValue);
        }
    }
}

// Quantize a size to the nearest 0.5px so signatures and comparisons aren't
// thrown off by sub-pixel jitter.
long long QuantizeLayoutSize(double value) {
    if (value < 0 || std::isnan(value)) {
        return 0;
    }
    return static_cast<long long>(value * 2 + 0.5);
}

bool IsTaskbarTopLevelWindow(HWND hWnd) {
    WCHAR className[32];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return false;
    }

    return _wcsicmp(className, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
}

// The repeater item that holds the system tray. On some builds, the tray is an
// item of a repeater inside the taskbar frame. Null when the tray isn't inside
// the frame.
FrameworkElement SystemTrayItemInTaskbarFrame(
    FrameworkElement const& systemTrayFrame,
    FrameworkElement const& taskbarFrame) {
    try {
        FrameworkElement item{nullptr};
        DependencyObject child = systemTrayFrame;
        while (true) {
            auto parent = Media::VisualTreeHelper::GetParent(child);
            if (!parent) {
                return nullptr;
            }

            if (!item && parent.try_as<muxc::ItemsRepeater>()) {
                item = child.try_as<FrameworkElement>();
            }

            if (parent == taskbarFrame) {
                return item;
            }

            child = std::move(parent);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return nullptr;
    }
}

// The element that draws the background of the taskbar frame: the content of
// the root grid's BackgroundControl, which a style can move or resize apart
// from the frame.
FrameworkElement FindTaskbarFrameBackground(
    FrameworkElement const& taskbarFrame) {
    try {
        int count = Media::VisualTreeHelper::GetChildrenCount(taskbarFrame);
        for (int i = 0; i < count; i++) {
            auto rootGrid = Media::VisualTreeHelper::GetChild(taskbarFrame, i);
            int rootGridCount =
                Media::VisualTreeHelper::GetChildrenCount(rootGrid);
            for (int j = 0; j < rootGridCount; j++) {
                auto child = Media::VisualTreeHelper::GetChild(rootGrid, j)
                                 .try_as<FrameworkElement>();
                if (!child ||
                    winrt::get_class_name(child) !=
                        L"Taskbar.TaskbarBackground" ||
                    child.Name() != L"BackgroundControl") {
                    continue;
                }

                if (Media::VisualTreeHelper::GetChildrenCount(child) > 0) {
                    if (auto content = Media::VisualTreeHelper::GetChild(child, 0)
                                           .try_as<FrameworkElement>()) {
                        return content;
                    }
                }

                return child;
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    return nullptr;
}

// Click-through taskbar: clip the top-level taskbar window to the TaskbarFrame
// and SystemTrayFrame rects so the empty areas become both invisible and
// click-through. When the tray is an item inside the frame, the frame's
// background and items take the place of the frame's rect, see below.
void UpdateClickThroughRegion(ClickThroughTaskbarState& state) {
    auto taskbarFrame = state.taskbarFrame.get();
    if (!taskbarFrame) {
        Wh_Log(L"No live TaskbarFrame");
        return;
    }

    XamlRoot xamlRoot = nullptr;
    try {
        xamlRoot = taskbarFrame.XamlRoot();
    } catch (...) {
        Wh_Log(L"Error %08X: %s", winrt::to_hresult(),
               winrt::to_message().c_str());
    }
    if (!xamlRoot) {
        Wh_Log(L"No XamlRoot for TaskbarFrame");
        return;
    }

    // Resolve the island native window lazily. A freshly created island reports
    // its root before its content/XamlRoot is ready, so the association can't
    // be made at island-add time; by the time the frames lay out it can.
    if (!state.islandHwnd) {
        state.islandHwnd = ResolveClickThroughIslandHwnd(xamlRoot);
    }
    if (!state.islandHwnd) {
        Wh_Log(L"Island window not resolved yet");
        return;
    }

    // XamlRoot.RasterizationScale reports a scale factor snapped to one of the
    // standard values, so with a custom display scaling level (e.g. 110%) it
    // doesn't match the DIP-to-pixel ratio the island is laid out with, and the
    // region comes out too small. The island window's DPI gives the actual
    // ratio; RasterizationScale is only a fallback.
    double rasterizationScale = xamlRoot.RasterizationScale();
    UINT islandDpi = GetDpiForWindow(state.islandHwnd);
    double scale = islandDpi ? islandDpi / 96.0 : rasterizationScale;
    if (scale <= 0) {
        Wh_Log(L"Invalid scale %f", scale);
        return;
    }

    auto content = xamlRoot.Content();
    if (!content) {
        Wh_Log(L"No XamlRoot content");
        return;
    }

    HWND topLevelWnd = GetAncestor(state.islandHwnd, GA_ROOT);
    if (!topLevelWnd || !IsTaskbarTopLevelWindow(topLevelWnd)) {
        Wh_Log(L"Island %08X is not under a taskbar window",
               (DWORD)(ULONG_PTR)state.islandHwnd);
        return;
    }

    // Bounds of a frame relative to the island root, in DIPs.
    auto frameRect = [&content](FrameworkElement const& frame)
        -> std::optional<winrt::Windows::Foundation::Rect> {
        if (!frame) {
            return std::nullopt;
        }
        auto rect = frame.TransformToVisual(content).TransformBounds(
            {0, 0, static_cast<float>(frame.ActualWidth()),
             static_cast<float>(frame.ActualHeight())});
        if (rect.Width <= 0 || rect.Height <= 0) {
            return std::nullopt;
        }
        return rect;
    };

    auto taskbarFrameRect = frameRect(taskbarFrame);
    if (!taskbarFrameRect) {
        // Without the taskbar frame there's nothing meaningful to keep, and an
        // empty region would hide the whole taskbar. Retry on the next pass.
        Wh_Log(L"TaskbarFrame not laid out yet");
        return;
    }

    auto systemTrayFrame = state.systemTrayFrame.get();
    auto systemTrayFrameRect = frameRect(systemTrayFrame);

    // With the tray inside the frame, the frame stays at the left edge and a
    // style moves a dock by its background and items, so those make up the
    // region. The tray item is left out, since the tray can be moved away from
    // it, and the tray's own rect is added below.
    std::vector<winrt::Windows::Foundation::Rect> contentRects;
    FrameworkElement systemTrayItem{nullptr};
    if (systemTrayFrame) {
        systemTrayItem =
            SystemTrayItemInTaskbarFrame(systemTrayFrame, taskbarFrame);
    }
    if (systemTrayItem) {
        try {
            if (auto rect =
                    frameRect(FindTaskbarFrameBackground(taskbarFrame))) {
                contentRects.push_back(*rect);
            }

            auto repeater = Media::VisualTreeHelper::GetParent(systemTrayItem);
            int count = Media::VisualTreeHelper::GetChildrenCount(repeater);
            for (int i = 0; i < count; i++) {
                auto item = Media::VisualTreeHelper::GetChild(repeater, i)
                                .try_as<FrameworkElement>();
                if (!item || item == systemTrayItem ||
                    item.Visibility() != Visibility::Visible) {
                    continue;
                }

                if (auto rect = frameRect(item)) {
                    contentRects.push_back(*rect);
                }
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
            contentRects.clear();
        }
    }

    // LayoutUpdated is frequent; only re-apply when the result actually
    // changes.
    auto appendRect =
        [](std::vector<long long>& sig,
           std::optional<winrt::Windows::Foundation::Rect> const& rect) {
            if (rect) {
                sig.push_back(QuantizeLayoutSize(rect->X));
                sig.push_back(QuantizeLayoutSize(rect->Y));
                sig.push_back(QuantizeLayoutSize(rect->Width));
                sig.push_back(QuantizeLayoutSize(rect->Height));
            } else {
                sig.push_back(-1);
            }
        };

    std::vector<long long> signature;
    signature.push_back(reinterpret_cast<long long>(topLevelWnd));
    signature.push_back(QuantizeLayoutSize(scale * 100));
    appendRect(signature, taskbarFrameRect);
    appendRect(signature, systemTrayFrameRect);
    for (auto const& rect : contentRects) {
        appendRect(signature, rect);
    }

    RECT tlRect;
    if (!GetWindowRect(topLevelWnd, &tlRect)) {
        Wh_Log(L"GetWindowRect failed for %08X", (DWORD)(ULONG_PTR)topLevelWnd);
        return;
    }

    int tlWidth = tlRect.right - tlRect.left;
    int tlHeight = tlRect.bottom - tlRect.top;

    RECT currentRgnBox;
    bool hasRgn = GetWindowRgnBox(topLevelWnd, &currentRgnBox) != ERROR;
    auto appliedRgnBoxIt = g_clickThroughAppliedRgnBoxes.find(topLevelWnd);
    bool rgnIsOurs = hasRgn &&
                     appliedRgnBoxIt != g_clickThroughAppliedRgnBoxes.end() &&
                     EqualRect(&currentRgnBox, &appliedRgnBoxIt->second);

    // Explorer clips the taskbar window through the very same window region:
    // TaskbarController::UpdateHostWindowClip narrows it to the collapsed
    // extent while the tablet taskbar is folded, and that narrowed window is
    // what keeps the fold from being expanded by a pointer anywhere along the
    // taskbar. Our region can't stand in for it, since the frames stay laid out
    // at the expanded size (the fold is a composition transform), so replacing
    // it would widen the hover area rather than narrow it. Only take the window
    // over when nothing else is clipping it: no region, or the full-window one
    // Explorer sets when it isn't narrowing anything.
    if (hasRgn && !rgnIsOurs) {
        RECT fullRgnBox = {0, 0, tlWidth, tlHeight};
        if (!EqualRect(&currentRgnBox, &fullRgnBox)) {
            Wh_Log(L"Leaving the region of %08X to its owner",
                   (DWORD)(ULONG_PTR)topLevelWnd);
            return;
        }
    }

    // Skip the redundant SetWindowRgn (and the redraw it forces) only when the
    // desired region is unchanged AND the window still carries the region we
    // applied. Toggling auto-hide makes Explorer reset the taskbar window
    // region without any XAML layout change, so a matching signature alone
    // doesn't prove our region is still in effect.
    if (signature == state.lastRegionSignature && rgnIsOurs) {
        return;
    }

    // Convert DIP rects to physical pixels in top-level window coordinates. The
    // island client origin and the window rect are both physical/screen pixels,
    // so multiplying DIPs by the rasterization scale keeps everything
    // DPI-consistent.
    POINT islandOrigin = {0, 0};
    ClientToScreen(state.islandHwnd, &islandOrigin);

    auto toWindowRect =
        [&](winrt::Windows::Foundation::Rect const& dip) -> RECT {
        int left = (islandOrigin.x - tlRect.left) + std::lround(dip.X * scale);
        int top = (islandOrigin.y - tlRect.top) + std::lround(dip.Y * scale);
        int right = left + std::lround(dip.Width * scale);
        int bottom = top + std::lround(dip.Height * scale);
        return RECT{std::clamp(left, 0, tlWidth), std::clamp(top, 0, tlHeight),
                    std::clamp(right, 0, tlWidth),
                    std::clamp(bottom, 0, tlHeight)};
    };

    HRGN rgn = CreateRectRgn(0, 0, 0, 0);
    if (!rgn) {
        Wh_Log(L"CreateRectRgn failed");
        return;
    }

    auto addRect = [&](winrt::Windows::Foundation::Rect const& dip) {
        RECT rect = toWindowRect(dip);
        if (HRGN rectRgn =
                CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom)) {
            CombineRgn(rgn, rgn, rectRgn, RGN_OR);
            DeleteObject(rectRgn);
        }
    };

    if (contentRects.empty()) {
        addRect(*taskbarFrameRect);
    }
    for (auto const& rect : contentRects) {
        addRect(rect);
    }
    if (systemTrayFrameRect) {
        addRect(*systemTrayFrameRect);
    }

    RECT rgnBox;
    if (GetRgnBox(rgn, &rgnBox) == NULLREGION) {
        // An empty region would hide the whole taskbar. Retry on the next pass.
        Wh_Log(L"Empty click-through region");
        DeleteObject(rgn);
        return;
    }

    Wh_Log(L"Applying region to %08X, dpi=%u, rasterization scale=%f",
           (DWORD)(ULONG_PTR)topLevelWnd, islandDpi, rasterizationScale);

    // SetWindowRgn takes ownership of the region on success. Record what was
    // applied only then, so a failed apply is retried on the next pass. The
    // call sends WM_WINDOWPOSCHANGED synchronously; the guard stops the
    // subclass from reentering and reapplying mid-call.
    g_applyingClickThroughRegion = true;
    BOOL applied = SetWindowRgn(topLevelWnd, rgn, TRUE);
    g_applyingClickThroughRegion = false;
    if (applied) {
        state.lastRegionSignature = std::move(signature);
        g_clickThroughAppliedRgnBoxes[topLevelWnd] = rgnBox;
    } else {
        Wh_Log(L"SetWindowRgn failed for %08X", (DWORD)(ULONG_PTR)topLevelWnd);
        DeleteObject(rgn);
    }
}

// Reapply the click-through clip for the taskbar window rooted at topLevelWnd.
// UpdateClickThroughRegion is a no-op when the clip is already correct, so this
// is cheap to call on every window move.
void ReapplyClickThroughForTopLevel(HWND topLevelWnd) {
    for (auto& entry : g_clickThroughTaskbarState) {
        if (entry.islandHwnd &&
            GetAncestor(entry.islandHwnd, GA_ROOT) == topLevelWnd) {
            UpdateClickThroughRegion(entry);
        }
    }
}

LRESULT CALLBACK ClickThroughTaskbarSubclassProc(HWND hWnd,
                                                 UINT uMsg,
                                                 WPARAM wParam,
                                                 LPARAM lParam,
                                                 DWORD_PTR) {
    switch (uMsg) {
        case WM_WINDOWPOSCHANGED: {
            // The taskbar moved or was shown - e.g. an auto-hidden taskbar
            // sliding into view, or auto-hide being toggled. Explorer resets
            // the window region across these transitions, so reapply the clip
            // now rather than waiting for the next XAML layout pass. Ignore the
            // notification our own SetWindowRgn raises, to avoid reentering the
            // region update.
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (!g_applyingClickThroughRegion) {
                ReapplyClickThroughForTopLevel(hWnd);
            }
            return result;
        }

        case WM_NCDESTROY:
            g_clickThroughSubclassedWindows.erase(hWnd);
            g_clickThroughAppliedRgnBoxes.erase(hWnd);
            break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Subclass the taskbar's top-level window so the clip is reapplied as soon as
// the window moves or is shown (e.g. an auto-hidden taskbar sliding into view),
// which Explorer accompanies by resetting the window region. Idempotent; the
// top-level window is resolved from the island once it is known.
void EnsureClickThroughSubclass(ClickThroughTaskbarState& state) {
    if (!state.islandHwnd) {
        return;
    }

    HWND topLevelWnd = GetAncestor(state.islandHwnd, GA_ROOT);
    if (!topLevelWnd || !IsTaskbarTopLevelWindow(topLevelWnd)) {
        return;
    }

    if (g_clickThroughSubclassedWindows.contains(topLevelWnd)) {
        return;
    }

    if (WindhawkUtils::SetWindowSubclassFromAnyThread(
            topLevelWnd, ClickThroughTaskbarSubclassProc, 0)) {
        g_clickThroughSubclassedWindows.insert(topLevelWnd);
    }
}

void HandleClickThroughElement(FrameworkElement element) {
    auto className = winrt::get_class_name(element);

    bool isTaskbarFrame = className == L"Taskbar.TaskbarFrame";
    bool isSystemTrayFrame = className == L"SystemTray.SystemTrayFrame";
    if (!isTaskbarFrame && !isSystemTrayFrame) {
        return;
    }

    XamlRoot xamlRoot = nullptr;
    try {
        xamlRoot = element.XamlRoot();
    } catch (...) {
        Wh_Log(L"Error %08X: %s", winrt::to_hresult(),
               winrt::to_message().c_str());
    }
    if (!xamlRoot) {
        Wh_Log(L"No XamlRoot for %s", className.c_str());
        return;
    }

    auto* state = GetClickThroughState(xamlRoot);
    if (!state) {
        Wh_Log(L"No state for %s", className.c_str());
        return;
    }

    if (isTaskbarFrame) {
        state->taskbarFrame = element;
    } else {
        state->systemTrayFrame = element;
    }

    // Hook LayoutUpdated once per XamlRoot, on the taskbar frame (always
    // present; its layout passes also cover system tray changes in the same
    // tree).
    if (isTaskbarFrame && !state->layoutUpdatedRevoker) {
        auto weakXamlRoot = winrt::make_weak(xamlRoot);
        state->layoutUpdatedRevoker = element.LayoutUpdated(
            winrt::auto_revoke,
            [weakXamlRoot](winrt::Windows::Foundation::IInspectable const&,
                           winrt::Windows::Foundation::IInspectable const&) {
                auto strongXamlRoot = weakXamlRoot.get();
                if (!strongXamlRoot) {
                    return;
                }
                if (auto* state = GetClickThroughState(strongXamlRoot)) {
                    UpdateClickThroughRegion(*state);
                    EnsureClickThroughSubclass(*state);
                }
            });
    }

    UpdateClickThroughRegion(*state);
    EnsureClickThroughSubclass(*state);
}

// The XAML island root reports as a DesktopWindowXamlSource (not a
// FrameworkElement), so it bypasses ApplyCustomizations. Track it here so its
// native window can be matched to a taskbar's XamlRoot once the frames lay out
// (see ResolveClickThroughIslandHwnd). Resolving the HWND from the root is how
// UWPSpy handles system XAML islands.
void HandleClickThroughIslandRoot(
    winrt::Windows::Foundation::IInspectable const& inspectable) {
    if (!g_settings.clickThroughTaskbar) {
        return;
    }

    auto source = inspectable.try_as<wuxh::DesktopWindowXamlSource>();
    if (!source) {
        return;
    }

    HWND islandHwnd = nullptr;
    if (auto native = inspectable.try_as<IDesktopWindowXamlSourceNative>()) {
        native->get_WindowHandle(&islandHwnd);
    }
    if (!islandHwnd) {
        Wh_Log(L"Failed to get window handle for island root");
        return;
    }

    // Reap dead entries and replace any with this same window, then track the
    // island.
    g_clickThroughIslandRoots.remove_if(
        [&](ClickThroughIslandRoot const& entry) {
            return !entry.source.get() || entry.islandHwnd == islandHwnd;
        });
    try {
        auto weakSource = winrt::make_weak(source);
        auto& entry = g_clickThroughIslandRoots.emplace_back();
        entry.source = std::move(weakSource);
        entry.islandHwnd = islandHwnd;
    } catch (...) {
        Wh_Log(L"Error %08X: %s", winrt::to_hresult(),
               winrt::to_message().c_str());
    }
}

// Remove the click-through regions applied by the mod from the taskbar windows
// on the current thread, restoring the normal rectangular windows. A region
// other than the one recorded as applied is Explorer's own clip (see
// UpdateClickThroughRegion) and is left in place.
void ClearClickThroughRegions() {
    for (const auto& [topLevelWnd, appliedRgnBox] :
         g_clickThroughAppliedRgnBoxes) {
        // Stale if the window was destroyed with no subclass attached to drop
        // the record; the handle may have been reused since.
        if (!IsTaskbarTopLevelWindow(topLevelWnd)) {
            continue;
        }

        RECT currentRgnBox;
        if (GetWindowRgnBox(topLevelWnd, &currentRgnBox) == ERROR ||
            !EqualRect(&currentRgnBox, &appliedRgnBox)) {
            continue;
        }

        SetWindowRgn(topLevelWnd, nullptr, TRUE);
    }
    ResetThreadLocal(g_clickThroughAppliedRgnBoxes);
}

// Explorer never erases the taskbar window: Shell_TrayWnd,
// Shell_SecondaryTrayWnd and their legacy children all use a NULL class brush,
// and nothing paints into them, so whatever DWM leaves in the window's
// redirection surface stays there for the window's lifetime. The surface is
// normally all zeros, which composites as fully transparent, but a
// reallocation - a mode or display change, a fullscreen transition - can leave
// opaque white in it. An opaque taskbar background hides that, a see-through
// style doesn't, and it shows as white boxes behind the taskbar.
//
// Filling the window black puts the surface back to zeros: GDI leaves the
// alpha channel at zero, so the fill composites as transparent rather than as
// an opaque black bar. Invalidating instead does nothing, since the NULL brush
// means the erase draws nothing over the leftovers. The DC must come from
// GetDCEx without DCX_CLIPCHILDREN, or the fill is clipped away entirely - the
// XAML island covers the whole window, and the leftovers sit underneath it.
void ResetTaskbarWindowSurface(HWND hWnd) {
    RECT rect;
    if (!GetWindowRect(hWnd, &rect)) {
        return;
    }

    HDC hdc = GetDCEx(hWnd, nullptr, DCX_WINDOW | DCX_CACHE);
    if (!hdc) {
        Wh_Log(L"GetDCEx failed for %08X", (DWORD)(ULONG_PTR)hWnd);
        return;
    }

    RECT fillRect = {0, 0, rect.right - rect.left, rect.bottom - rect.top};
    FillRect(hdc, &fillRect, (HBRUSH)GetStockObject(BLACK_BRUSH));

    ReleaseDC(hWnd, hdc);
}

thread_local std::unordered_set<HWND> g_taskbarSurfaceSubclassedWindows;

// A reallocation invalidates the window, so the fill rides the paint which
// follows it. The fill can't be left to that paint: every DC it hands out is
// clipped to what the child windows leave uncovered, and the XAML island
// leaves nothing.
LRESULT CALLBACK TaskbarSurfaceSubclassProc(HWND hWnd,
                                            UINT uMsg,
                                            WPARAM wParam,
                                            LPARAM lParam,
                                            DWORD_PTR) {
    switch (uMsg) {
        case WM_PAINT:
            ResetTaskbarWindowSurface(hWnd);
            break;

        case WM_NCDESTROY:
            g_taskbarSurfaceSubclassedWindows.erase(hWnd);
            break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Idempotent, so a window reached both by creation and by the sweep below is
// only subclassed once.
void EnsureTaskbarSurfaceSubclass(HWND hWnd) {
    if (g_taskbarSurfaceSubclassedWindows.contains(hWnd)) {
        return;
    }

    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
            hWnd, TaskbarSurfaceSubclassProc, 0)) {
        return;
    }

    g_taskbarSurfaceSubclassedWindows.insert(hWnd);

    // Leftovers already in the surface don't invalidate the window, so no
    // paint would come to fill on.
    ResetTaskbarWindowSurface(hWnd);
}

// Covers the taskbars which already exist when the mod is enabled. Later ones
// are subclassed as they are created.
void EnsureTaskbarSurfaceSubclasses() {
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM) -> BOOL {
            if (IsTaskbarTopLevelWindow(hWnd)) {
                EnsureTaskbarSurfaceSubclass(hWnd);
            }

            return TRUE;
        },
        0);
}

// Item elements sitting in a recycle pool, consumed by the matching
// ElementPrepared. A freshly created element is prepared without ever having
// been in one, and its Add mutation already applied the styles, so re-matching
// it would restore and re-push every value for nothing.
thread_local std::unordered_set<ElementId> g_recycledElements;

// The item each element was last matched against, which lets a reuse for that
// same item be left alone. A layout can realize elements during measure only to
// ask for their size and recycle them again during arrange, so an element is
// cleared and handed straight back for the same item on every layout pass.
// Re-matching there sets dependency properties from inside the pass, which
// dirties layout and schedules another one, and layout never settles: XAML
// gives up after enough passes and fails the process with a layout cycle.
//
// A boxed value is recorded by value, since a source can box it anew on every
// read. Anything else is recorded by a weak reference, so that a destroyed item
// can't be mistaken for a successor at the same address, which would leave an
// element wearing the styles matched for its predecessor.
using RepeaterItem =
    std::variant<winrt::weak_ref<wf::IInspectable>, UnboxedPropertyValue>;

thread_local std::unordered_map<ElementId, RepeaterItem> g_elementMatchedItems;

struct VirtualizingRepeaterState {
    muxc::ItemsRepeater::ElementClearing_revoker elementClearingRevoker;
    muxc::ItemsRepeater::ElementPrepared_revoker elementPreparedRevoker;
};

thread_local std::unordered_map<ElementId, VirtualizingRepeaterState>
    g_virtualizingRepeaters;

// The id of an element which was reached some other way, e.g. by walking the
// visual tree. None for an element the mutation callbacks never reported, which
// leaves callers to skip it rather than key it by something made up.
ElementId ElementIdFromElement(FrameworkElement const& element) {
    if (!element) {
        return ElementId::None;
    }

    try {
        auto it = g_elementIds.find(HandleFromInspectable(element));
        if (it == g_elementIds.end() ||
            !ElementIdEntryNames(it->second, element)) {
            return ElementId::None;
        }

        return it->second.id;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return ElementId::None;
    }
}

// Tear down and re-match every element of a subtree. The whole subtree is
// revisited rather than only its root, since a rule can match a descendant
// through a condition on an ancestor, and descendants of a reused element get
// no mutation of their own.
void ReapplyCustomizationsForSubtree(FrameworkElement element) {
    // Caught per element, both because these run from a layout pass the caller
    // can't fail, and so that one element's failure doesn't skip the rest of
    // the subtree.
    try {
        if (auto elementId = ElementIdFromElement(element);
            elementId != ElementId::None) {
            CleanupCustomizations(elementId);
            auto className = winrt::get_class_name(element);
            ApplyCustomizations(elementId, element, className.c_str());
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    // Snapshotted because applying a style runs arbitrary XAML work which can
    // change the children collection mid-walk.
    std::vector<FrameworkElement> children;
    try {
        int count = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < count; i++) {
            if (auto child = Media::VisualTreeHelper::GetChild(element, i)
                                 .try_as<FrameworkElement>()) {
                children.push_back(std::move(child));
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return;
    }

    for (const auto& child : children) {
        ReapplyCustomizationsForSubtree(child);
    }
}

// The item a repeater realized an element for, nullopt when there is no such
// item or it is neither a boxed value nor supports a weak reference.
std::optional<RepeaterItem> RepeaterItemAt(muxc::ItemsRepeater const& repeater,
                                           int index) {
    try {
        auto itemsSourceView = repeater.ItemsSourceView();
        if (!itemsSourceView || index < 0 || index >= itemsSourceView.Count()) {
            return std::nullopt;
        }

        auto item = itemsSourceView.GetAt(index);
        if (auto value = TryUnboxPropertyValue(item)) {
            return RepeaterItem{std::move(*value)};
        }

        if (auto weakItem = TryMakeWeak(item)) {
            return RepeaterItem{std::move(weakItem)};
        }

        return std::nullopt;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return std::nullopt;
    }
}

// Never true for a destroyed item.
bool SameRepeaterItem(RepeaterItem const& a, RepeaterItem const& b) {
    using WeakItem = winrt::weak_ref<wf::IInspectable>;
    if (auto* weakA = std::get_if<WeakItem>(&a)) {
        auto* weakB = std::get_if<WeakItem>(&b);
        auto strongA = weakA->get();
        return weakB && strongA && strongA == weakB->get();
    }

    auto* valueB = std::get_if<UnboxedPropertyValue>(&b);
    return valueB && std::get<UnboxedPropertyValue>(a) == *valueB;
}

// Whether the element is in an item element a repeater holds without having it
// realized, i.e. one sitting in its recycle pool.
bool IsInRecycledRepeaterItem(FrameworkElement element) {
    try {
        DependencyObject child = element;
        while (child) {
            auto parent = Media::VisualTreeHelper::GetParent(child);
            if (auto repeater = parent.try_as<muxc::ItemsRepeater>()) {
                if (repeater.GetElementIndex(child.as<UIElement>()) < 0) {
                    return true;
                }
            }

            child = std::move(parent);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    return false;
}

thread_local bool g_recycledItemCapturesRefreshQueued;
thread_local winrt::Windows::System::DispatcherQueueTimer
    g_recycledItemCapturesRefreshTimer{nullptr};
thread_local winrt::Windows::System::DispatcherQueueTimer::Tick_revoker
    g_recycledItemCapturesRefreshTimerTickRevoker;

// The captures of an element in a recycled repeater item are withdrawn, as if
// the item was removed: the recycle pool keeps the item in the tree, out of
// sight, and its captures would keep publishing the values they last saw. This
// runs once layout is done rather than on each clear and prepare, since a
// layout can clear an element and hand it straight back within a pass, and
// flipping the captures there would restyle their consumers on every pass.
void RefreshRecycledItemCaptures() {
    g_recycledItemCapturesRefreshQueued = false;

    // Propagating runs arbitrary XAML work, which can re-enter and reap.
    StyleVariableStatePin statePin;

    for (const auto& entry : g_styleVariableState) {
        auto& state = *entry;
        std::vector<ElementId> owners(state.withdrawnCaptureOwners.begin(),
                                      state.withdrawnCaptureOwners.end());
        for (const auto& [varName, captures] : state.variables) {
            for (const auto& capture : captures) {
                owners.push_back(capture.elementId);
            }
        }

        std::sort(owners.begin(), owners.end());
        owners.erase(std::unique(owners.begin(), owners.end()), owners.end());

        std::vector<std::wstring> changedVarNames;
        for (ElementId owner : owners) {
            auto it = g_elementsCustomizationState.find(owner);
            if (it == g_elementsCustomizationState.end()) {
                continue;
            }

            auto& elementState = it->second;
            auto element = elementState.element;

            bool withdrawn = state.withdrawnCaptureOwners.contains(owner);
            if (IsInRecycledRepeaterItem(element) == withdrawn) {
                continue;
            }

            std::vector<std::wstring> varNames;
            if (withdrawn) {
                Wh_Log(L"Republishing captures of %llu",
                       static_cast<uint64_t>(owner));
                varNames = RepublishCapturesForElement(&state, owner, element,
                                                       elementState);
                state.withdrawnCaptureOwners.erase(owner);
            } else {
                Wh_Log(L"Withdrawing captures of %llu",
                       static_cast<uint64_t>(owner));
                varNames =
                    WithdrawCapturesForElement(&state, owner, elementState);
                state.withdrawnCaptureOwners.insert(owner);
            }

            changedVarNames.insert(changedVarNames.end(), varNames.begin(),
                                   varNames.end());
        }

        std::sort(changedVarNames.begin(), changedVarNames.end());
        changedVarNames.erase(
            std::unique(changedVarNames.begin(), changedVarNames.end()),
            changedVarNames.end());

        for (const auto& varName : changedVarNames) {
            PropagateStyleVariableChange(&state, varName, std::nullopt);
        }
    }
}

// Armed from inside a layout pass, and the timer carries the refresh out of it.
void QueueRecycledItemCapturesRefresh() {
    if (g_recycledItemCapturesRefreshQueued) {
        return;
    }

    if (std::none_of(g_styleVariableState.begin(), g_styleVariableState.end(),
                     [](const std::shared_ptr<StyleVariableState>& state) {
                         return !state->variables.empty() ||
                                !state->withdrawnCaptureOwners.empty();
                     })) {
        return;
    }

    try {
        if (!g_recycledItemCapturesRefreshTimer) {
            auto dispatcherQueue =
                winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!dispatcherQueue) {
                Wh_Log(L"No dispatcher queue, recycled item captures stay");
                return;
            }

            g_recycledItemCapturesRefreshTimer = dispatcherQueue.CreateTimer();
            g_recycledItemCapturesRefreshTimer.IsRepeating(false);
            g_recycledItemCapturesRefreshTimer.Interval(
                std::chrono::milliseconds{1});
            g_recycledItemCapturesRefreshTimerTickRevoker =
                g_recycledItemCapturesRefreshTimer.Tick(
                    winrt::auto_revoke,
                    [](winrt::Windows::System::DispatcherQueueTimer const&,
                       winrt::Windows::Foundation::IInspectable const&) {
                        RefreshRecycledItemCaptures();
                    });
        }

        g_recycledItemCapturesRefreshTimer.Start();
        g_recycledItemCapturesRefreshQueued = true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void StopRecycledItemCapturesRefresh() {
    if (g_recycledItemCapturesRefreshTimer) {
        try {
            g_recycledItemCapturesRefreshTimer.Stop();
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    g_recycledItemCapturesRefreshTimerTickRevoker.revoke();
    g_recycledItemCapturesRefreshTimer = nullptr;
    g_recycledItemCapturesRefreshQueued = false;
}

// A virtualizing container recycles its item elements instead of destroying
// them: the recycle pool keeps the element parented, out of sight, so XAML
// diagnostics reports no Remove/Add mutation and the styles matched for the
// previous item would stay on the element once it's reused for another one.
// Treat a cleared element as removed and a prepared one as newly added.
void HandleVirtualizingRepeater(ElementId elementId, FrameworkElement element) {
    auto repeater = element.try_as<muxc::ItemsRepeater>();
    if (!repeater || g_virtualizingRepeaters.contains(elementId)) {
        return;
    }

    Wh_Log(L"Tracking recycling of %s", winrt::get_class_name(element).c_str());

    auto& state = g_virtualizingRepeaters[elementId];

    state.elementClearingRevoker = repeater.ElementClearing(
        winrt::auto_revoke,
        [](muxc::ItemsRepeater const&,
           muxc::ItemsRepeaterElementClearingEventArgs const& args) {
            // Ahead of the early returns: the item's descendants can hold
            // captures even when the item itself has no id.
            QueueRecycledItemCapturesRefresh();

            auto element = args.Element().try_as<FrameworkElement>();
            if (!element) {
                return;
            }

            auto elementId = ElementIdFromElement(element);
            if (elementId == ElementId::None) {
                return;
            }

            Wh_Log(L"Element cleared: %llu", static_cast<uint64_t>(elementId));

            // Nothing is restored here. Whether the styles still apply depends
            // on the item the element is handed back for, which only the
            // matching ElementPrepared knows, and until then they sit on an
            // element the recycle pool keeps out of sight.
            g_recycledElements.insert(elementId);
        });

    state.elementPreparedRevoker = repeater.ElementPrepared(
        winrt::auto_revoke,
        [](muxc::ItemsRepeater const& sender,
           muxc::ItemsRepeaterElementPreparedEventArgs const& args) {
            QueueRecycledItemCapturesRefresh();

            auto element = args.Element().try_as<FrameworkElement>();
            if (!element) {
                return;
            }

            auto elementId = ElementIdFromElement(element);
            if (elementId == ElementId::None) {
                return;
            }

            auto item = RepeaterItemAt(sender, args.Index());

            // Held across the walk below, so that an item which no weak
            // reference can get back, such as one a source wraps anew on every
            // read, is never recorded: such an entry could match nothing.
            wf::IInspectable strongItem;
            if (item) {
                if (auto* weakItem =
                        std::get_if<winrt::weak_ref<wf::IInspectable>>(
                            &*item)) {
                    strongItem = weakItem->get();
                    if (!strongItem) {
                        item.reset();
                    }
                }
            }

            if (!g_recycledElements.erase(elementId)) {
                // Freshly created, so the styles its Add mutation applied are
                // the ones for this item, and only the item is recorded.
                if (item) {
                    g_elementMatchedItems[elementId] = std::move(*item);
                }
                return;
            }

            if (item) {
                auto it = g_elementMatchedItems.find(elementId);
                if (it != g_elementMatchedItems.end() &&
                    SameRepeaterItem(it->second, *item)) {
                    Wh_Log(L"Element reused for the same item: %llu",
                           static_cast<uint64_t>(elementId));
                    return;
                }
            }

            Wh_Log(L"Element reused: %llu", static_cast<uint64_t>(elementId));

            ReapplyCustomizationsForSubtree(element);

            // After the walk, which erases the entry as part of the teardown.
            if (item) {
                g_elementMatchedItems[elementId] = std::move(*item);
            }
        });
}

// An element can be in a recycle pool with no clear ever seen for it, as when
// the diagnostics attach to a live tree, and its next prepare is a reuse all
// the same. A freshly created element isn't taken for one: a repeater gives it
// its index ahead of adding it.
void MarkIfInRecyclePool(ElementId elementId, FrameworkElement element) {
    try {
        auto repeater = Media::VisualTreeHelper::GetParent(element)
                            .try_as<muxc::ItemsRepeater>();
        if (repeater && repeater.GetElementIndex(element) < 0) {
            g_recycledElements.insert(elementId);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void MergeResourceVariables();
void EnsureResourceVariablesMerged();

void ApplyCustomizations(ElementId elementId,
                         FrameworkElement element,
                         PCWSTR fallbackClassName) {
    // The app's resources can be reset during initialization, even after the
    // first element is added, so the resource variables are merged on the
    // first element add and verified on subsequent ones.
    if (!g_resourceVariablesThemeDict) {
        MergeResourceVariables();
    } else if (!g_resourceVariables.empty()) {
        EnsureResourceVariablesMerged();
    }

    // Handle click-through before the no-customizations early return below,
    // since it must run for the taskbar elements even with no styles
    // configured.
    if (g_settings.clickThroughTaskbar) {
        HandleClickThroughElement(element);
    }

    // Before the early return below: a repeater rarely has styles of its own,
    // but its item elements do, and one that matches nothing for its current
    // item can match for the next.
    HandleVirtualizingRepeater(elementId, element);
    MarkIfInRecyclePool(elementId, element);

    // Everything below holds `state` across calls that run arbitrary XAML work
    // and can re-enter, so keep the entry from being reaped underneath it.
    StyleVariableStatePin statePin;

    auto* state = GetStyleVariableState(element);
    if (!state) {
        Wh_Log(L"No XamlRoot for %s, skipping",
               winrt::get_class_name(element).c_str());
        return;
    }

    auto resolved = FindElementPropertyOverrides(element, fallbackClassName);
    if (resolved.overridesPerVSG.empty() && resolved.captures.empty()) {
        return;
    }

    Wh_Log(L"Applying styles to %s", winrt::get_class_name(element).c_str());

    EnsureElementHeld(element);

    auto& elementCustomizationState = g_elementsCustomizationState[elementId];

    for (const auto& [visualStateGroup, stateIter] :
         elementCustomizationState.perVisualStateGroup) {
        RestoreCustomizationsForVisualStateGroup(
            state, elementId, element, visualStateGroup, *stateIter);
    }

    elementCustomizationState.element = element;
    elementCustomizationState.styleVariableState = state->shared_from_this();
    elementCustomizationState.perVisualStateGroup.clear();

    // Elements that neither capture nor consume a variable pay nothing. The
    // rest get their spine now that the element has been matched; if it isn't
    // attached yet the spine stops at a placeholder root, which
    // EnsureElementTreeNode rebuilds on first use once the element is actually
    // in the tree. Cleared unconditionally so a re-apply that drops all
    // variable use cannot leave a stale node behind.
    elementCustomizationState.treeNode = nullptr;
    if (!resolved.captures.empty() || resolved.hasDynamicValues) {
        elementCustomizationState.treeNode =
            GetOrCreateElementTreeNode(element);
    }

    // Wire up captures first so any variables they define are visible to
    // dynamic value-rules applied below. Note: SetUpCapturesForElement does not
    // need this element's fallbackClassName -- propagation routes through each
    // consumer's own stored fallback.
    SetUpCapturesForElement(state, elementId, element, resolved.captures,
                            &elementCustomizationState);

    // The element may be in an item already sitting in a recycle pool, which
    // no clear will be reported for.
    if (!resolved.captures.empty()) {
        QueueRecycledItemCapturesRefresh();
    }

    for (auto& [visualStateGroup, overridesForVisualStateGroup] :
         resolved.overridesPerVSG) {
        auto elementCustomizationStateForVisualStateGroup =
            std::make_shared<ElementCustomizationStateForVisualStateGroup>();
        elementCustomizationState.perVisualStateGroup.push_back(
            {visualStateGroup, elementCustomizationStateForVisualStateGroup});

        ApplyCustomizationsForVisualStateGroup(
            state, elementId, element, visualStateGroup, fallbackClassName,
            std::move(overridesForVisualStateGroup),
            elementCustomizationStateForVisualStateGroup);
    }
}

// The diagnostics create a runtime object which holds every element they
// report, and drop it only once the element is reported as removed. Removals
// are reported for elements taken out of their parent, which is how a taskbar
// button or a recycled list item is released, but a tree which is discarded
// whole, Task View for example, is never taken apart that way: dropping its
// root would destroy it. Holding every element is what stops that destruction,
// so nothing is ever removed and nothing is ever reported. Elements which don't
// need to be held are handed back from here so the teardown can happen.
//
// Reporting an element recreates the runtime object of its parent, which is why
// each report queues the parent as well, and why the queue is drained only once
// the burst of reports has stopped: releasing mid-burst would just be undone by
// the next child of whatever was released.
thread_local std::vector<InstanceHandle> g_pendingDiagnosticsRelease;
thread_local ULONGLONG g_lastDiagnosticsReleaseQueueTick;
thread_local bool g_diagnosticsReleaseDrainQueued;
thread_local winrt::Windows::System::DispatcherQueueTimer
    g_diagnosticsReleaseDrainTimer{nullptr};
thread_local winrt::Windows::System::DispatcherQueueTimer::Tick_revoker
    g_diagnosticsReleaseDrainTimerTickRevoker;

// Long enough to sit out a tree being built.
constexpr ULONGLONG kDiagnosticsReleaseDelay = 200;

// Releasing an element the mod holds state for would strand that state, since
// no removal is reported for a handle whose runtime object is gone. Such an
// element stays held, and its own removal releases it.
//
// Which leaves a styled element of a tree discarded whole held for good, and
// with it everything below it, since a parent holds its children. Rules that
// match the taskbar match almost nothing of such a tree, so what this retains
// is small, but a rule written against a bare type would retain much more.
//
// Virtualization bookkeeping doesn't count, being weak and torn down once the
// element is gone. A repeater has to be let go of in any case: it holds its
// items source, and the taskbar only rebuilds a group's thumbnails, the one way
// tab changes reach them, once nothing holds the previous list.
bool ElementHasState(ElementId elementId) {
    if (elementId == ElementId::None) {
        return false;
    }

    if (g_elementsCustomizationState.contains(elementId)) {
        return true;
    }

    for (const auto& state : g_styleVariableState) {
        if (state->elementRefs.contains(elementId)) {
            return true;
        }
    }

    for (const auto& propagation : g_pendingStyleVariablePropagations) {
        if (propagation.changedOwner == elementId) {
            return true;
        }
    }

    return false;
}

void FlushDiagnosticsReleases() {
    auto pending = std::move(g_pendingDiagnosticsRelease);
    g_pendingDiagnosticsRelease.clear();

    auto visualTreeWatcher = GetVisualTreeWatcher();
    if (!visualTreeWatcher) {
        return;
    }

    // A handle is queued once per report naming it, so a parent appears once
    // per child, and each repeat would pay for another ElementHasState scan.
    std::sort(pending.begin(), pending.end());
    pending.erase(std::unique(pending.begin(), pending.end()), pending.end());

    for (InstanceHandle handle : pending) {
        if (ElementHasState(FindElementId(handle))) {
            continue;
        }

        // The diagnostics' reference first, so that an element left with no
        // other is destroyed by dropping the entry's, and is seen to be gone.
        visualTreeWatcher->ReleaseDiagnosticsReference(handle);
        ReleaseElementIdEntry(handle);
    }

    // Here rather than anywhere else on the report path: the releases above are
    // what let elements be destroyed unreported, and this runs from the
    // dispatcher, so the teardown of what they were keyed by is outside the
    // walk the reports came from.
    ReapDeadElementIdsIfNeeded();

    // After the teardown above, which can leave entries unreferenced.
    ReapStyleVariableStates();
}

void DrainDiagnosticsReleases();

// Reports arrive from inside XAML's own Enter and Leave walks, and a release
// there re-enters the diagnostics while the tree is being mutated: dropping the
// last reference to an element the walk is still visiting destroys it mid-walk.
// The drain is therefore armed on the thread's dispatcher, which runs it once
// the walk has finished.
//
// It waits on a one-shot timer, which the thread teardown can stop, rather than
// on a dispatcher item, which it cannot: the module is freed once the mod is
// uninitialized, and an item still on the dispatcher would call into it.
void ArmDiagnosticsReleaseDrain(ULONGLONG delay) {
    try {
        if (!g_diagnosticsReleaseDrainTimer) {
            auto dispatcherQueue =
                winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!dispatcherQueue) {
                // Releasing from here is the one thing that isn't safe, so the
                // elements stay held instead.
                Wh_Log(L"No dispatcher queue, elements will be held");
                return;
            }

            g_diagnosticsReleaseDrainTimer = dispatcherQueue.CreateTimer();
            g_diagnosticsReleaseDrainTimer.IsRepeating(false);
            g_diagnosticsReleaseDrainTimerTickRevoker =
                g_diagnosticsReleaseDrainTimer.Tick(
                    winrt::auto_revoke,
                    [](winrt::Windows::System::DispatcherQueueTimer const&,
                       winrt::Windows::Foundation::IInspectable const&) {
                        DrainDiagnosticsReleases();
                    });
        }

        g_diagnosticsReleaseDrainTimer.Interval(
            std::chrono::milliseconds{delay});
        g_diagnosticsReleaseDrainTimer.Start();
        g_diagnosticsReleaseDrainQueued = true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void DrainDiagnosticsReleases() {
    g_diagnosticsReleaseDrainQueued = false;

    ULONGLONG elapsed = GetTickCount64() - g_lastDiagnosticsReleaseQueueTick;
    if (elapsed < kDiagnosticsReleaseDelay) {
        ArmDiagnosticsReleaseDrain(kDiagnosticsReleaseDelay - elapsed);
        return;
    }

    FlushDiagnosticsReleases();
}

void QueueDiagnosticsRelease(InstanceHandle handle) {
    if (!handle) {
        return;
    }

    g_pendingDiagnosticsRelease.push_back(handle);
    g_lastDiagnosticsReleaseQueueTick = GetTickCount64();

    if (!g_diagnosticsReleaseDrainQueued) {
        ArmDiagnosticsReleaseDrain(kDiagnosticsReleaseDelay);
    }
}

void StopDiagnosticsReleases() {
    ResetThreadLocal(g_pendingDiagnosticsRelease);

    if (g_diagnosticsReleaseDrainTimer) {
        try {
            g_diagnosticsReleaseDrainTimer.Stop();
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    g_diagnosticsReleaseDrainTimerTickRevoker.revoke();
    g_diagnosticsReleaseDrainTimer = nullptr;
    g_diagnosticsReleaseDrainQueued = false;
}

void CleanupCustomizations(ElementId elementId) {
    // Unconditional: a repeater, or an item element which matched no rule, has
    // no customization state but can still have virtualization bookkeeping.
    g_virtualizingRepeaters.erase(elementId);
    g_recycledElements.erase(elementId);
    g_elementMatchedItems.erase(elementId);

    auto it = g_elementsCustomizationState.find(elementId);
    if (it == g_elementsCustomizationState.end()) {
        return;
    }

    // A reference rather than the iterator: restoring a style below runs
    // arbitrary XAML work that can re-enter ApplyCustomizations and rehash
    // g_elementsCustomizationState, which invalidates iterators but not
    // references to the mapped values. A re-entrant cleanup or re-apply of this
    // same elementId would invalidate both the reference and the loop below,
    // but the re-entrancy is for other elements, not the one being torn down
    // here.
    auto& elementCustomizationState = it->second;

    // Likewise keeps `state` from being reaped once the erase below lets go of
    // it.
    StyleVariableStatePin statePin;

    auto element = elementCustomizationState.element;
    auto* state = elementCustomizationState.styleVariableState.get();

    RestoreCapturesForElement(element, elementCustomizationState);

    // After RestoreCapturesForElement so the just-unregistered capture
    // callbacks can't re-seed a variable mid-teardown.
    auto removedVarNames =
        WithdrawCapturesForElement(state, elementId, elementCustomizationState);
    state->withdrawnCaptureOwners.erase(elementId);

    for (const auto& [visualStateGroup, stateIter] :
         elementCustomizationState.perVisualStateGroup) {
        RestoreCustomizationsForVisualStateGroup(
            state, elementId, element, visualStateGroup, *stateIter);
    }

    // By elementId, not by `it`: a re-entrant apply above may have rehashed the
    // map since the lookup.
    g_elementsCustomizationState.erase(elementId);

    ReapElementTreeNodesIfNeeded();

    // Deferred until this element is out of g_elementsCustomizationState, both
    // so it can't be scored as a winning capture while being torn down and so
    // the loops above don't walk state that re-entrant style applies could
    // invalidate. Every removal propagates, not just the one that left a name
    // undefined: dropping one of several captures still changes which one wins
    // for the consumers that were closest to it.
    for (const auto& varName : removedVarNames) {
        PropagateStyleVariableChange(state, varName, std::nullopt);
    }
}

using StyleConstant = std::pair<std::wstring, std::wstring>;
using StyleConstants = std::vector<StyleConstant>;

std::wstring ApplyStyleConstants(std::wstring_view style,
                                 const StyleConstants& styleConstants) {
    std::wstring result;

    size_t lastPos = 0;
    size_t findPos;

    while ((findPos = style.find('$', lastPos)) != style.npos) {
        result.append(style, lastPos, findPos - lastPos);

        const StyleConstant* constant = nullptr;
        for (const auto& s : styleConstants) {
            if (s.first == style.substr(findPos + 1, s.first.size())) {
                constant = &s;
                break;
            }
        }

        if (constant) {
            result += constant->second;
            lastPos = findPos + 1 + constant->first.size();
        } else {
            result += '$';
            lastPos = findPos + 1;
        }
    }

    // Care for the rest after last occurrence.
    result += style.substr(lastPos);

    return result;
}

std::optional<StyleConstant> ParseStyleConstant(
    std::wstring_view constant,
    const StyleConstants& styleConstants) {
    // Skip if commented.
    if (constant.starts_with(L"//")) {
        return std::nullopt;
    }

    auto eqPos = constant.find(L'=');
    if (eqPos == constant.npos) {
        Wh_Log(L"Skipping entry with no '=': %.*s",
               static_cast<int>(constant.length()), constant.data());
        return std::nullopt;
    }

    auto key = TrimStringView(constant.substr(0, eqPos));
    auto valueRaw = TrimStringView(constant.substr(eqPos + 1));
    auto value = ApplyStyleConstants(valueRaw, styleConstants);

    return StyleConstant{std::wstring(key), std::move(value)};
}

StyleConstants LoadStyleConstants(
    const std::vector<PCWSTR>& themeStyleConstants) {
    StyleConstants result;

    auto addToResult = [&result](StyleConstant sc) {
        // Keep sorted by name length to replace long names first. Reverse the
        // order to allow overriding definitions with the same name.
        auto insertIndex = std::lower_bound(
            result.begin(), result.end(), sc,
            [](const StyleConstant& a, const StyleConstant& b) {
                return a.first.size() > b.first.size();
            });

        result.insert(insertIndex, std::move(sc));
    };

    for (const auto themeStyleConstant : themeStyleConstants) {
        if (auto parsed = ParseStyleConstant(themeStyleConstant, result)) {
            addToResult(std::move(*parsed));
        }
    }

    for (int i = 0;; i++) {
        string_setting_unique_ptr constantSetting(
            Wh_GetStringSetting(L"styleConstants[%d]", i));
        if (!*constantSetting.get()) {
            break;
        }

        if (auto parsed = ParseStyleConstant(constantSetting.get(), result)) {
            addToResult(std::move(*parsed));
        }
    }

    return result;
}

ElementMatcher ElementMatcherFromString(std::wstring_view str) {
    ElementMatcher result;
    PropertyValuesUnresolved propertyValuesUnresolved;

    auto trimmed = TrimStringView(str);
    if (trimmed == L"*") {
        result.kind = ElementMatcher::Kind::Wildcard;
        return result;
    }
    if (trimmed == L":root") {
        result.kind = ElementMatcher::Kind::Root;
        return result;
    }

    auto i = str.find_first_of(L"#@[");
    result.type = TrimStringView(str.substr(0, i));
    if (result.type.empty()) {
        throw std::runtime_error("Bad target syntax, empty type");
    }

    while (i != str.npos) {
        auto iNext = str.find_first_of(L"#@[", i + 1);
        auto nextPart =
            str.substr(i + 1, iNext == str.npos ? str.npos : iNext - (i + 1));

        switch (str[i]) {
            case L'#':
                if (!result.name.empty()) {
                    throw std::runtime_error(
                        "Bad target syntax, more than one name");
                }

                result.name = TrimStringView(nextPart);
                if (result.name.empty()) {
                    throw std::runtime_error("Bad target syntax, empty name");
                }
                break;

            case L'@':
                if (result.visualStateGroupName) {
                    throw std::runtime_error(
                        "Bad target syntax, more than one visual state group");
                }

                result.visualStateGroupName = TrimStringView(nextPart);
                break;

            case L'[': {
                auto rule = TrimStringView(nextPart);
                if (rule.length() == 0 || rule.back() != L']') {
                    throw std::runtime_error("Bad target syntax, missing ']'");
                }

                rule = TrimStringView(rule.substr(0, rule.length() - 1));
                if (rule.length() == 0) {
                    throw std::runtime_error(
                        "Bad target syntax, empty property");
                }

                if (rule.find_first_not_of(L"0123456789") == rule.npos) {
                    result.oneBasedIndex = std::stoi(std::wstring(rule));
                    break;
                }

                auto ruleEqPos = rule.find(L'=');
                if (ruleEqPos == rule.npos) {
                    throw std::runtime_error(
                        "Bad target syntax, missing '=' in property");
                }

                auto ruleKey = TrimStringView(rule.substr(0, ruleEqPos));
                auto ruleVal = TrimStringView(rule.substr(ruleEqPos + 1));

                if (ruleKey.length() == 0) {
                    throw std::runtime_error(
                        "Bad target syntax, empty property name");
                }

                propertyValuesUnresolved.push_back(
                    {std::wstring(ruleKey), std::wstring(ruleVal)});
                break;
            }

            default:
                throw std::runtime_error("Bad target syntax");
        }

        i = iNext;
    }

    result.propertyValues = std::move(propertyValuesUnresolved);

    return result;
}

// Parses a single `controlStyles[*].styles[*]` entry into either a ValueRule
// (`Property[@VisualState][:]=value`) or a CaptureRule (`Property=>VarName`).
// Throws std::runtime_error on malformed input or disallowed combinations such
// as `:=>` or `@VisualState=>`.
std::variant<ValueRule, CaptureRule> ParseRule(std::wstring_view str) {
    auto eqPos = str.find(L'=');
    if (eqPos == str.npos) {
        throw std::runtime_error("Bad style syntax, '=' is missing");
    }

    auto name = str.substr(0, eqPos);
    auto value = str.substr(eqPos + 1);

    if (!value.empty() && value.front() == L'>') {
        // Capture rule: `Property=>VarName`. The right-hand side (after the
        // leading `>` marker) is the name of a mod-global style variable into
        // which the property's current value is captured.
        value = value.substr(1);

        if (!name.empty() && name.back() == L':') {
            throw std::runtime_error(
                "Bad style syntax, ':=>' is not valid (':=' XAML value "
                "cannot be combined with '=>' capture)");
        }

        if (name.find(L'@') != name.npos) {
            throw std::runtime_error(
                "Bad style syntax, '@VisualState' not allowed on a capture "
                "rule");
        }

        auto trimmedPropertyName = TrimStringView(name);
        if (trimmedPropertyName.empty()) {
            throw std::runtime_error("Bad style syntax, empty name");
        }

        auto trimmedVarName = TrimStringView(value);
        if (trimmedVarName.empty()) {
            throw std::runtime_error(
                "Bad style syntax, empty capture variable name");
        }
        if (!IsValidStyleVariableIdentifier(trimmedVarName)) {
            throw std::runtime_error(
                "Bad style syntax, invalid capture variable name");
        }

        return CaptureRule{std::wstring(trimmedPropertyName),
                           std::wstring(trimmedVarName)};
    }

    ValueRule result;
    result.value = TrimStringView(value);

    if (!name.empty() && name.back() == L':') {
        result.isXamlValue = true;
        name = name.substr(0, name.size() - 1);
    }

    auto atPos = name.find(L'@');
    if (atPos != name.npos) {
        result.visualState = TrimStringView(name.substr(atPos + 1));
        name = name.substr(0, atPos);
    }

    result.propertyName = TrimStringView(name);
    if (result.propertyName.empty()) {
        throw std::runtime_error("Bad style syntax, empty name");
    }

    return result;
}

std::wstring AdjustTypeName(std::wstring_view type) {
    if (type.find_first_of(L".:") == type.npos) {
        if (type == L"Rectangle") {
            return L"Windows.UI.Xaml.Shapes.Rectangle";
        }

        return L"Windows.UI.Xaml.Controls." + std::wstring{type};
    }

    static const std::vector<std::pair<std::wstring_view, std::wstring_view>>
        adjustments = {
            {L"taskbar:", L"Taskbar."},
            {L"systemtray:", L"SystemTray."},
            {L"udk:", L"WindowsUdk.UI.Shell."},
            {L"muxc:", L"Microsoft.UI.Xaml.Controls."},
    };

    for (const auto& adjustment : adjustments) {
        if (type.starts_with(adjustment.first)) {
            auto result = std::wstring{adjustment.second};
            result += type.substr(adjustment.first.size());
            return result;
        }
    }

    return std::wstring{type};
}

// Splits a target string on the commas which separate targets, ignoring commas
// which are part of a `[Property=Value]` clause.
std::vector<std::wstring_view> SplitTargetString(std::wstring_view target) {
    std::vector<std::wstring_view> result;

    size_t partBegin = 0;
    bool inProperty = false;
    for (size_t i = 0; i < target.size(); i++) {
        switch (target[i]) {
            case L'[':
                inProperty = true;
                break;

            case L']':
                inProperty = false;
                break;

            case L',':
                if (!inProperty) {
                    result.push_back(target.substr(partBegin, i - partBegin));
                    partBegin = i + 1;
                }
                break;
        }
    }

    result.push_back(target.substr(partBegin));

    return result;
}

void AddElementCustomizationRulesForSingleTarget(
    std::wstring_view target,
    const std::vector<std::wstring>& styles) {
    ElementCustomizationRules elementCustomizationRules;

    auto targetParts = SplitStringView(target, L" > ");

    bool first = true;
    bool hasVisualStateGroup = false;
    for (auto i = targetParts.rbegin(); i != targetParts.rend(); ++i) {
        const auto& targetPart = *i;
        const bool isLeftmost = (i + 1 == targetParts.rend());

        auto matcher = ElementMatcherFromString(targetPart);

        const auto& prevParents =
            elementCustomizationRules.parentElementMatchers;
        const bool prevIsWildcard =
            !prevParents.empty() &&
            prevParents.back().kind == ElementMatcher::Kind::Wildcard;

        switch (matcher.kind) {
            case ElementMatcher::Kind::Element:
                matcher.type = AdjustTypeName(matcher.type);
                break;

            case ElementMatcher::Kind::Wildcard:
                if (first) {
                    throw std::runtime_error(
                        "Bad target syntax, '*' can't be the matched element");
                }
                if (isLeftmost) {
                    throw std::runtime_error(
                        "Bad target syntax, '*' can't be the leftmost target "
                        "part");
                }
                if (prevIsWildcard) {
                    throw std::runtime_error(
                        "Bad target syntax, '*' can't be adjacent to another "
                        "'*'");
                }
                break;

            case ElementMatcher::Kind::Root:
                if (first) {
                    throw std::runtime_error(
                        "Bad target syntax, ':root' can't be the matched "
                        "element");
                }
                if (!isLeftmost) {
                    throw std::runtime_error(
                        "Bad target syntax, ':root' must be the leftmost "
                        "target part");
                }
                if (prevIsWildcard) {
                    throw std::runtime_error(
                        "Bad target syntax, ':root' must be followed by a "
                        "non-wildcard target part");
                }
                break;
        }

        if (matcher.visualStateGroupName) {
            if (hasVisualStateGroup) {
                throw std::runtime_error(
                    "Element type can't have more than one visual state group");
            }

            hasVisualStateGroup = true;
        }

        if (first) {
            UnresolvedRules unresolvedRules;
            for (const auto& style : styles) {
                auto parsed = ParseRule(style);
                if (auto* valueRule = std::get_if<ValueRule>(&parsed)) {
                    unresolvedRules.valueRules.push_back(std::move(*valueRule));
                } else {
                    unresolvedRules.captureRules.push_back(
                        std::move(std::get<CaptureRule>(parsed)));
                }
            }

            elementCustomizationRules.elementMatcher = std::move(matcher);
            elementCustomizationRules.propertyOverrides =
                std::move(unresolvedRules);
        } else {
            elementCustomizationRules.parentElementMatchers.push_back(
                std::move(matcher));
        }

        first = false;
    }

    g_elementsCustomizationRules.push_back(
        std::move(elementCustomizationRules));
}

void AddElementCustomizationRules(std::wstring_view target,
                                  const std::vector<std::wstring>& styles) {
    auto targets = SplitTargetString(target);

    for (const auto& singleTarget : targets) {
        try {
            AddElementCustomizationRulesForSingleTarget(singleTarget, styles);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X for target %.*s", ex.code(),
                   static_cast<int>(singleTarget.length()),
                   singleTarget.data());
        } catch (std::exception const& ex) {
            Wh_Log(L"Error for target %.*s: %S",
                   static_cast<int>(singleTarget.length()), singleTarget.data(),
                   ex.what());
        }
    }
}

bool ProcessSingleTargetStylesFromSettings(
    int index,
    const StyleConstants& styleConstants) {
    string_setting_unique_ptr targetStringSetting(
        Wh_GetStringSetting(L"controlStyles[%d].target", index));
    if (!*targetStringSetting.get()) {
        return false;
    }

    // Skip if commented.
    if (targetStringSetting[0] == L'/' && targetStringSetting[1] == L'/') {
        return true;
    }

    Wh_Log(L"Processing styles for %s", targetStringSetting.get());

    std::vector<std::wstring> styles;

    for (int styleIndex = 0;; styleIndex++) {
        string_setting_unique_ptr styleSetting(Wh_GetStringSetting(
            L"controlStyles[%d].styles[%d]", index, styleIndex));
        if (!*styleSetting.get()) {
            break;
        }

        // Skip if commented.
        if (styleSetting[0] == L'/' && styleSetting[1] == L'/') {
            continue;
        }

        styles.push_back(
            ApplyStyleConstants(styleSetting.get(), styleConstants));
    }

    if (styles.size() > 0) {
        AddElementCustomizationRules(targetStringSetting.get(), styles);
    }

    return true;
}

std::optional<ResourceVariableEntry> ParseResourceVariable(
    std::wstring_view entry,
    const StyleConstants& styleConstants) {
    // Skip if commented.
    if (entry.starts_with(L"//")) {
        return std::nullopt;
    }

    // Find the first '=' to split key and value.
    auto eqPos = entry.find(L'=');
    if (eqPos == entry.npos) {
        Wh_Log(L"Skipping entry with no '=': %.*s",
               static_cast<int>(entry.length()), entry.data());
        return std::nullopt;
    }

    auto keyPart = TrimStringView(entry.substr(0, eqPos));
    auto valueRaw = TrimStringView(entry.substr(eqPos + 1));
    auto value = ApplyStyleConstants(valueRaw, styleConstants);

    constexpr std::wstring_view kThemeResourcePrefix = L"{ThemeResource ";

    ResourceVariableType type = ResourceVariableType::String;
    if (keyPart.size() > 0 && keyPart.back() == L':') {
        type = ResourceVariableType::Xaml;
        keyPart = keyPart.substr(0, keyPart.size() - 1);
        keyPart = TrimStringView(keyPart);
    } else if (value.starts_with(kThemeResourcePrefix) &&
               value.ends_with(L"}")) {
        type = ResourceVariableType::ThemeResourceReference;
        value = TrimStringView(
            value.substr(kThemeResourcePrefix.size(),
                         value.size() - kThemeResourcePrefix.size() - 1));
    }

    ResourceVariableTheme theme = ResourceVariableTheme::None;
    std::wstring key;

    // Check for @theme suffix in key part.
    auto atPos = keyPart.find(L'@');
    if (atPos != keyPart.npos) {
        key = TrimStringView(keyPart.substr(0, atPos));
        auto themePart = TrimStringView(keyPart.substr(atPos + 1));
        if (themePart == L"Dark") {
            theme = ResourceVariableTheme::Dark;
        } else if (themePart == L"Light") {
            theme = ResourceVariableTheme::Light;
        } else {
            Wh_Log(L"Unknown theme '%.*s', expected 'Dark' or 'Light'",
                   static_cast<int>(themePart.size()), themePart.data());
            return std::nullopt;
        }
    } else {
        key = std::wstring(keyPart);
    }

    return ResourceVariableEntry{std::move(key), std::move(value), theme, type};
}

winrt::Windows::Foundation::IInspectable ParseXamlValue(
    std::wstring_view xamlValue) {
    std::wstring xaml;
    xaml += L"        <Setter Property=\"Tag\">\n";
    xaml += L"            <Setter.Value>\n";
    xaml += xamlValue;
    xaml += L"\n";
    xaml += L"            </Setter.Value>\n";
    xaml += L"        </Setter>\n";

    auto style = GetStyleFromXamlSetters(L"FrameworkElement", xaml);
    return style.Setters().GetAt(0).as<Setter>().Value();
}

bool ProcessResourceVariable(ResourceDictionary resources,
                             ResourceDictionary darkDict,
                             ResourceDictionary lightDict,
                             const ResourceVariableEntry& entry) {
    auto boxedKey = winrt::box_value(entry.key);

    if (entry.theme != ResourceVariableTheme::None) {
        ResourceDictionary& targetDict =
            entry.theme == ResourceVariableTheme::Dark ? darkDict : lightDict;

        if (targetDict.HasKey(boxedKey)) {
            Wh_Log(
                L"Resource variable key '%s' already exists in theme '%s', "
                L"skipping",
                entry.key.c_str(),
                entry.theme == ResourceVariableTheme::Dark ? L"Dark"
                                                           : L"Light");
            return false;
        }

        winrt::Windows::Foundation::IInspectable value;
        switch (entry.type) {
            case ResourceVariableType::String:
                value = winrt::box_value(entry.value);
                break;
            case ResourceVariableType::Xaml:
                value =
                    entry.value.empty() ? nullptr : ParseXamlValue(entry.value);
                break;
            case ResourceVariableType::ThemeResourceReference:
                value = resources.Lookup(winrt::box_value(entry.value));
                break;
        }

        targetDict.Insert(boxedKey, value);

        return true;
    }

    // key= - convert using existing resource type.
    auto existingResource = resources.TryLookup(boxedKey);
    if (!existingResource) {
        Wh_Log(L"Resource variable key '%s' not found, skipping",
               entry.key.c_str());
        return false;
    }

    auto [it, inserted] =
        g_originalResourceValues.try_emplace(entry.key, existingResource);
    if (!inserted) {
        Wh_Log(L"Resource variable key '%s' already modified, skipping",
               entry.key.c_str());
        return false;
    }

    winrt::Windows::Foundation::IInspectable value;
    switch (entry.type) {
        case ResourceVariableType::String: {
            auto resourceClassName = winrt::get_class_name(existingResource);

            // Unwrap IReference<T> to get inner type name.
            if (resourceClassName.starts_with(
                    L"Windows.Foundation.IReference`1<") &&
                resourceClassName.ends_with(L'>')) {
                size_t prefixSize =
                    sizeof("Windows.Foundation.IReference`1<") - 1;
                resourceClassName =
                    winrt::hstring(resourceClassName.data() + prefixSize,
                                   resourceClassName.size() - prefixSize - 1);
            }

            value = Markup::XamlBindingHelper::ConvertValue(
                Interop::TypeName{resourceClassName},
                winrt::box_value(entry.value));
            break;
        }

        case ResourceVariableType::Xaml:
            value = entry.value.empty() ? nullptr : ParseXamlValue(entry.value);
            break;

        case ResourceVariableType::ThemeResourceReference:
            value = resources.Lookup(winrt::box_value(entry.value));
            break;
    }

    resources.Insert(boxedKey, value);

    return true;
}

void RefreshThemeResourceEntries() {
    if (g_resourceVariables.empty()) {
        return;
    }

    Wh_Log(L"Refreshing theme resource entries");

    auto resources = Application::Current().Resources();

    auto darkDict = g_resourceVariablesThemeDict.ThemeDictionaries()
                        .TryLookup(winrt::box_value(L"Dark"))
                        .try_as<ResourceDictionary>();
    auto lightDict = g_resourceVariablesThemeDict.ThemeDictionaries()
                         .TryLookup(winrt::box_value(L"Light"))
                         .try_as<ResourceDictionary>();

    for (const auto& entry : g_resourceVariables) {
        if (entry.type != ResourceVariableType::ThemeResourceReference) {
            continue;
        }

        try {
            auto boxedKey = winrt::box_value(entry.key);
            auto value = resources.Lookup(winrt::box_value(entry.value));

            if (entry.theme == ResourceVariableTheme::Dark && darkDict) {
                darkDict.Insert(boxedKey, value);
            } else if (entry.theme == ResourceVariableTheme::Light &&
                       lightDict) {
                lightDict.Insert(boxedKey, value);
            } else {
                resources.Insert(boxedKey, value);
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error refreshing '%s': %08X", entry.key.c_str(),
                   ex.code());
        }
    }
}

std::vector<ResourceVariableEntry> ProcessResourceVariablesFromSettings(
    const StyleConstants& styleConstants,
    const std::vector<PCWSTR>& themeResourceVariables) {
    std::vector<ResourceVariableEntry> resourceVariables;

    for (const auto& themeResourceVariable : themeResourceVariables) {
        Wh_Log(L"Processing theme resource variable %s", themeResourceVariable);

        auto parsed =
            ParseResourceVariable(themeResourceVariable, styleConstants);
        if (parsed) {
            resourceVariables.push_back(std::move(*parsed));
        }
    }

    for (int i = 0;; i++) {
        string_setting_unique_ptr setting(
            Wh_GetStringSetting(L"themeResourceVariables[%d]", i));
        if (!*setting.get()) {
            break;
        }

        Wh_Log(L"Processing resource variable %s", setting.get());

        auto parsed = ParseResourceVariable(setting.get(), styleConstants);
        if (parsed) {
            resourceVariables.push_back(std::move(*parsed));
        }
    }

    return resourceVariables;
}

void MergeResourceVariables() {
    auto resources = Application::Current().Resources();

    // Create theme dictionaries for @Dark/@Light resources.
    g_resourceVariablesThemeDict = ResourceDictionary();
    ResourceDictionary darkDict;
    ResourceDictionary lightDict;
    bool hasThemeResources = false;
    bool hasThemeResourceReferences = false;

    for (auto it = g_resourceVariables.rbegin();
         it != g_resourceVariables.rend(); ++it) {
        Wh_Log(L"Processing resource variable %s", it->key.c_str());

        try {
            if (ProcessResourceVariable(resources, darkDict, lightDict, *it)) {
                if (it->theme != ResourceVariableTheme::None) {
                    hasThemeResources = true;
                }

                if (it->type == ResourceVariableType::ThemeResourceReference) {
                    hasThemeResourceReferences = true;
                }
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        } catch (std::exception const& ex) {
            Wh_Log(L"Error: %S", ex.what());
        }
    }

    if (hasThemeResources) {
        g_resourceVariablesThemeDict.ThemeDictionaries().Insert(
            winrt::box_value(L"Dark"), darkDict);
        g_resourceVariablesThemeDict.ThemeDictionaries().Insert(
            winrt::box_value(L"Light"), lightDict);

        resources.MergedDictionaries().Append(g_resourceVariablesThemeDict);
    }

    g_resourceVariablesThemeDictMerged = hasThemeResources;
    g_resourceVariablesTargetResources = resources;

    // Register for color changes to refresh theme resource references.
    if (hasThemeResourceReferences && !g_colorValuesChangedToken) {
        g_uiSettings = winrt::Windows::UI::ViewManagement::UISettings();
        auto dispatcherQueue =
            winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
        g_colorValuesChangedToken =
            g_uiSettings.ColorValuesChanged([dispatcherQueue](auto&&, auto&&) {
                dispatcherQueue.TryEnqueue(RefreshThemeResourceEntries);
            });
    }
}

void EnsureResourceVariablesMerged() {
    try {
        auto resources = Application::Current().Resources();
        if (resources != g_resourceVariablesTargetResources) {
            Wh_Log(
                L"Application resources were replaced, merging resource "
                L"variables again");
            // The original values belong to the replaced resources.
            g_originalResourceValues.clear();
            MergeResourceVariables();
            return;
        }

        if (g_resourceVariablesThemeDictMerged) {
            auto merged = resources.MergedDictionaries();
            uint32_t index;
            if (!merged.IndexOf(g_resourceVariablesThemeDict, index)) {
                Wh_Log(
                    L"Resource variables dictionary was removed, merging "
                    L"it again");
                merged.Append(g_resourceVariablesThemeDict);
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

std::optional<bool> IsOsFeatureEnabled(UINT32 featureId) {
    enum FEATURE_ENABLED_STATE {
        FEATURE_ENABLED_STATE_DEFAULT = 0,
        FEATURE_ENABLED_STATE_DISABLED = 1,
        FEATURE_ENABLED_STATE_ENABLED = 2,
    };

#pragma pack(push, 1)
    struct RTL_FEATURE_CONFIGURATION {
        unsigned int featureId;
        unsigned __int32 group : 4;
        FEATURE_ENABLED_STATE enabledState : 2;
        unsigned __int32 enabledStateOptions : 1;
        unsigned __int32 unused1 : 1;
        unsigned __int32 variant : 6;
        unsigned __int32 variantPayloadKind : 2;
        unsigned __int32 unused2 : 16;
        unsigned int payload;
    };
#pragma pack(pop)

    using RtlQueryFeatureConfiguration_t =
        int(NTAPI*)(UINT32, int, INT64*, RTL_FEATURE_CONFIGURATION*);
    static RtlQueryFeatureConfiguration_t pRtlQueryFeatureConfiguration = []() {
        HMODULE hNtDll = GetModuleHandle(L"ntdll.dll");
        return hNtDll ? (RtlQueryFeatureConfiguration_t)GetProcAddress(
                            hNtDll, "RtlQueryFeatureConfiguration")
                      : nullptr;
    }();

    if (!pRtlQueryFeatureConfiguration) {
        Wh_Log(L"RtlQueryFeatureConfiguration not found");
        return std::nullopt;
    }

    RTL_FEATURE_CONFIGURATION feature = {0};
    INT64 changeStamp = 0;
    HRESULT hr =
        pRtlQueryFeatureConfiguration(featureId, 1, &changeStamp, &feature);
    if (SUCCEEDED(hr)) {
        Wh_Log(L"RtlQueryFeatureConfiguration result for %u: %d", featureId,
               feature.enabledState);

        switch (feature.enabledState) {
            case FEATURE_ENABLED_STATE_DISABLED:
                return false;
            case FEATURE_ENABLED_STATE_ENABLED:
                return true;
            case FEATURE_ENABLED_STATE_DEFAULT:
                return std::nullopt;
        }
    } else {
        Wh_Log(L"RtlQueryFeatureConfiguration error for %u: %08X", featureId,
               hr);
    }

    return std::nullopt;
}

void ProcessAllStylesFromSettings() {
    PCWSTR themeName = Wh_GetStringSetting(L"theme");
    const Theme* theme = nullptr;
    if (wcscmp(themeName, L"FrostyGlass") == 0) {
        theme = &g_themeFrostyGlass;
    } else {
        theme = &g_themeFrostyLiquidGlass;
    }
    Wh_FreeStringSetting(themeName);

    std::vector<std::wstring> lgAppearanceOwned;
    std::vector<PCWSTR> lgMergedConstants;
    if (theme == &g_themeFrostyLiquidGlass || theme == &g_themeFrostyGlass) {
        lgMergedConstants = theme->styleConstants;
        lgAppearanceOwned = lg::BuildAppearanceConstants(
            theme == &g_themeFrostyLiquidGlass);
        for (auto const& s : lgAppearanceOwned) {
            lgMergedConstants.push_back(s.c_str());
        }
    }
    StyleConstants styleConstants = LoadStyleConstants(
        !lgMergedConstants.empty()
            ? lgMergedConstants
            : (theme ? theme->styleConstants : std::vector<PCWSTR>{}));

    if (theme) {
        for (const auto& themeTargetStyle : theme->targetStyles) {
            try {
                std::vector<std::wstring> styles;
                styles.reserve(themeTargetStyle.styles.size());
                for (const auto& s : themeTargetStyle.styles) {
                    styles.push_back(ApplyStyleConstants(s, styleConstants));
                }

                AddElementCustomizationRules(themeTargetStyle.target, styles);
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"Error %08X", ex.code());
            } catch (std::exception const& ex) {
                Wh_Log(L"Error: %S", ex.what());
            }
        }
    }

    for (int i = 0;; i++) {
        try {
            if (!ProcessSingleTargetStylesFromSettings(i, styleConstants)) {
                break;
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        } catch (std::exception const& ex) {
            Wh_Log(L"Error: %S", ex.what());
        }
    }

    g_resourceVariables = ProcessResourceVariablesFromSettings(
        styleConstants,
        theme ? theme->themeResourceVariables : std::vector<PCWSTR>{});
}

void UninitializeResourceVariables() {
    // Unregister color change handler.
    if (g_colorValuesChangedToken) {
        g_uiSettings.ColorValuesChanged(g_colorValuesChangedToken);
        g_colorValuesChangedToken = {};
    }
    g_uiSettings = nullptr;
    ResetThreadLocal(g_resourceVariables);

    // Restore original resource values.
    auto resources = Application::Current().Resources();
    for (const auto& [key, originalValue] : g_originalResourceValues) {
        try {
            resources.Insert(winrt::box_value(key), originalValue);
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }
    ResetThreadLocal(g_originalResourceValues);

    // Remove our merged theme dictionary.
    if (g_resourceVariablesThemeDict) {
        auto merged = resources.MergedDictionaries();
        uint32_t index;
        if (merged.IndexOf(g_resourceVariablesThemeDict, index)) {
            merged.RemoveAt(index);
        }
        g_resourceVariablesThemeDict = nullptr;
    }
    g_resourceVariablesThemeDictMerged = false;
    g_resourceVariablesTargetResources = nullptr;
}

void UninitializeForCurrentThread() {
    lg::ShutdownForCurrentThread();
    // Drop the click-through subclasses before restoring the windows below.
    // ClearClickThroughRegions calls SetWindowRgn, which sends
    // WM_WINDOWPOSCHANGED synchronously, and a still-attached subclass would
    // reapply the very region being cleared.
    for (HWND hWnd : g_clickThroughSubclassedWindows) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hWnd, ClickThroughTaskbarSubclassProc);
    }
    ResetThreadLocal(g_clickThroughSubclassedWindows);

    for (HWND hWnd : g_taskbarSurfaceSubclassedWindows) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hWnd, TaskbarSurfaceSubclassProc);
    }
    ResetThreadLocal(g_taskbarSurfaceSubclassedWindows);

    // Restore taskbars clipped for click-through, then drop tracking (revokers
    // auto-unhook LayoutUpdated).
    ClearClickThroughRegions();
    g_clickThroughTaskbarState.clear();
    g_clickThroughIslandRoots.clear();

    // Clear tracked images for this thread (revokers will automatically
    // unregister).
    if (auto& timer = g_trackedImagesForThread.retryTimer) {
        try {
            timer.Stop();
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }
    g_trackedImagesForThread.retryTimerTickRevoker.revoke();
    g_trackedImagesForThread.retryTimer = nullptr;
    g_trackedImagesForThread.retryDueTick = 0;
    g_trackedImagesForThread.images.clear();
    ResetThreadLocal(g_imageCacheUriRemotes);
    StopImageLoadRetriesForCurrentThread();

    for (const auto& [elementDo, asyncOp] : g_delayedBackgroundFillSet) {
        asyncOp.Cancel();
    }

    g_delayedBackgroundFillSet.clear();

    // Before the teardown below, so that no recycling callback can fire into
    // half-cleared state, and no pending release can consult state which is
    // being cleared.
    StopDiagnosticsReleases();
    StopRecycledItemCapturesRefresh();
    ResetThreadLocal(g_virtualizingRepeaters);
    ResetThreadLocal(g_recycledElements);
    ResetThreadLocal(g_elementMatchedItems);

    // Detached from the global before being walked: restoring a value runs
    // arbitrary XAML work, and whatever it re-enters looks its elements up in
    // g_elementsCustomizationState. Walking a map nothing else can reach keeps
    // a re-entrant insert or erase from invalidating this loop, and leaving the
    // global empty makes those lookups miss, which is what teardown wants.
    auto elementsCustomizationState = std::move(g_elementsCustomizationState);
    g_elementsCustomizationState.clear();

    for (const auto& [elementId, elementCustomizationState] :
         elementsCustomizationState) {
        auto element = elementCustomizationState.element;
        auto* state = elementCustomizationState.styleVariableState.get();

        RestoreCapturesForElement(element, elementCustomizationState);

        for (const auto& [visualStateGroup, stateIter] :
             elementCustomizationState.perVisualStateGroup) {
            RestoreCustomizationsForVisualStateGroup(
                state, elementId, element, visualStateGroup, *stateIter);
        }
    }

    // Before g_elementTreeNodes, since the states hold the last strong refs to
    // the spine nodes.
    elementsCustomizationState.clear();
    ResetThreadLocal(g_elementTreeNodes);
    g_elementTreeNodesReapThreshold = 64;
    ResetThreadLocal(g_pendingStyleVariablePropagations);
    g_styleVariableState.clear();

    // After everything keyed by an id. g_lastElementId keeps counting, since an
    // id must never name two elements.
    ResetThreadLocal(g_elementIds);
    g_elementIdsReapThreshold = 64;

    ResetThreadLocal(g_elementsCustomizationRules);

    UninitializeResourceVariables();

    g_noiseStream = nullptr;

    g_initializedForThread = false;
}

winrt::com_ptr<VisualTreeWatcher> UninitializeSettingsAndTap() {
    auto watcher = ExchangeVisualTreeWatcher(nullptr);
    if (watcher) {
        watcher->UnadviseVisualTreeChange();
    }

    g_initialized = false;

    return watcher;
}

// Bounds the wait for a thread which doesn't get to its messages, giving up the
// guarantee for that thread rather than hanging the caller.
constexpr UINT kUnadvisedVisualTreeWatcherWaitTimeout = 5000;

// Any window of the thread. EnumThreadWindows doesn't report message-only
// windows, so those are looked through when it finds none.
HWND FindThreadWindow(DWORD threadId) {
    HWND hWnd = nullptr;
    EnumThreadWindows(
        threadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            *reinterpret_cast<HWND*>(lParam) = hWnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&hWnd));
    if (hWnd) {
        return hWnd;
    }

    while ((hWnd = FindWindowEx(HWND_MESSAGE, hWnd, nullptr, nullptr))) {
        if (GetWindowThreadProcessId(hWnd, nullptr) == threadId) {
            return hWnd;
        }
    }

    return nullptr;
}

// XAML calls the watcher without holding a reference, so a thread it was called
// on can still be inside a call after the unadvise. A thread which processes a
// message sent after the unadvise is past any such call.
//
// The watcher can hold the last reference to the diagnostics, whose destruction
// stops XAML from reporting mutations to any diagnostics created before it, so
// this has to come before the TAP is injected again.
void ReleaseUnadvisedVisualTreeWatcher(
    winrt::com_ptr<VisualTreeWatcher> watcher) {
    if (!watcher) {
        return;
    }

    for (DWORD threadId : watcher->GetCallbackThreadIds()) {
        HWND hWnd = FindThreadWindow(threadId);

        // The id may have been reused by a thread of another process.
        DWORD processId = 0;
        if (!hWnd || !GetWindowThreadProcessId(hWnd, &processId) ||
            processId != GetCurrentProcessId()) {
            Wh_Log(L"No window to wait on for thread %u", threadId);
            continue;
        }

        SendMessageTimeout(hWnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG,
                           kUnadvisedVisualTreeWatcherWaitTimeout, nullptr);
    }
}

void InitializeForCurrentThread() {
    if (g_initializedForThread) {
        return;
    }

    EnsureTaskbarSurfaceSubclasses();

    ProcessAllStylesFromSettings();

    g_initializedForThread = true;
}

void InitializeSettingsAndTap() {
    if (g_initialized.exchange(true)) {
        return;
    }

    HRESULT hr = InjectWindhawkTAP();
    if (FAILED(hr)) {
        Wh_Log(L"Error %08X", hr);
    }
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

void OnWindowCreated(HWND hWnd,
                     HWND hWndParent,
                     LPCWSTR lpClassName,
                     PCSTR funcName) {
    BOOL bTextualClassName = ((ULONG_PTR)lpClassName & ~(ULONG_PTR)0xffff) != 0;

    // Only on an initialized thread, since teardown only visits those and a
    // subclass left behind would outlive the mod. A taskbar created before its
    // thread is initialized is picked up by the sweep there.
    if (g_initializedForThread && IsTaskbarTopLevelWindow(hWnd)) {
        EnsureTaskbarSurfaceSubclass(hWnd);
    }

    WCHAR className[64];
    if (hWndParent && GetClassName(hWnd, className, ARRAYSIZE(className)) &&
        _wcsicmp(className,
                 L"Windows.UI.Composition.DesktopWindowContentBridge") == 0 &&
        GetClassName(hWndParent, className, ARRAYSIZE(className)) &&
        _wcsicmp(className, L"Shell_TrayWnd") == 0) {
        Wh_Log(L"Initializing - Created DesktopWindowContentBridge window");
        InitializeForCurrentThread();
        InitializeSettingsAndTap();
        return;
    }

    if (bTextualClassName &&
        (_wcsicmp(lpClassName, L"XamlExplorerHostIslandWindow") == 0 ||
         _wcsicmp(lpClassName, L"Shell_InputSwitchTopLevelWindow") == 0)) {
        Wh_Log(L"Initializing - Created XAML host window: %08X via %S",
               (DWORD)(ULONG_PTR)hWnd, funcName);
        InitializeForCurrentThread();
        InitializeSettingsAndTap();
        return;
    }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 PVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, hWndParent, lpClassName, __FUNCTION__);

    return hWnd;
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD dwExStyle,
                                           LPCWSTR lpClassName,
                                           LPCWSTR lpWindowName,
                                           DWORD dwStyle,
                                           int X,
                                           int Y,
                                           int nWidth,
                                           int nHeight,
                                           HWND hWndParent,
                                           HMENU hMenu,
                                           HINSTANCE hInstance,
                                           PVOID lpParam,
                                           DWORD dwBand);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD dwExStyle,
                                    LPCWSTR lpClassName,
                                    LPCWSTR lpWindowName,
                                    DWORD dwStyle,
                                    int X,
                                    int Y,
                                    int nWidth,
                                    int nHeight,
                                    HWND hWndParent,
                                    HMENU hMenu,
                                    HINSTANCE hInstance,
                                    PVOID lpParam,
                                    DWORD dwBand) {
    HWND hWnd = CreateWindowInBand_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, hWndParent, lpClassName, __FUNCTION__);

    return hWnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD dwExStyle,
                                             LPCWSTR lpClassName,
                                             LPCWSTR lpWindowName,
                                             DWORD dwStyle,
                                             int X,
                                             int Y,
                                             int nWidth,
                                             int nHeight,
                                             HWND hWndParent,
                                             HMENU hMenu,
                                             HINSTANCE hInstance,
                                             PVOID lpParam,
                                             DWORD dwBand,
                                             DWORD dwTypeFlags);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD dwExStyle,
                                      LPCWSTR lpClassName,
                                      LPCWSTR lpWindowName,
                                      DWORD dwStyle,
                                      int X,
                                      int Y,
                                      int nWidth,
                                      int nHeight,
                                      HWND hWndParent,
                                      HMENU hMenu,
                                      HINSTANCE hInstance,
                                      PVOID lpParam,
                                      DWORD dwBand,
                                      DWORD dwTypeFlags) {
    HWND hWnd = CreateWindowInBandEx_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand, dwTypeFlags);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, hWndParent, lpClassName, __FUNCTION__);

    return hWnd;
}

PFN_INITIALIZE_XAML_DIAGNOSTICS_EX InitializeXamlDiagnosticsEx_Original;
HRESULT WINAPI
InitializeXamlDiagnosticsEx_Hook(_In_ PCWSTR endPointName,
                                 _In_ DWORD pid,
                                 _In_ PCWSTR wszDllXamlDiagnostics,
                                 _In_ PCWSTR wszTAPDllName,
                                 _In_ CLSID tapClsid,
                                 _In_opt_ PCWSTR wszInitializationData) {
    if (g_inInjectWindhawkTAP) {
        return InitializeXamlDiagnosticsEx_Original(
            endPointName, pid, wszDllXamlDiagnostics, wszTAPDllName, tapClsid,
            wszInitializationData);
    }

    bool blockCall = false;

    switch (g_settings.xamlDiagnosticsHandling) {
        case XamlDiagnosticsHandling::kAlert: {
            void* retAddress = __builtin_return_address(0);

            WCHAR modulePath[MAX_PATH];
            PCWSTR modulePathStr = L"<unknown>";
            HMODULE module;
            if (GetModuleHandleEx(
                    GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                    reinterpret_cast<LPCWSTR>(retAddress), &module)) {
                switch (GetModuleFileName(module, modulePath,
                                          ARRAYSIZE(modulePath))) {
                    case 0:
                    case ARRAYSIZE(modulePath):
                        break;

                    default:
                        modulePathStr = modulePath;
                        break;
                }
            }

            WCHAR message[1024];
            _snwprintf_s(
                message, _TRUNCATE,
                L"The following module is trying to use XAML diagnostics:\n\n"
                L"%s\n\n"
                L"There can only be one consumer at a time. Blocking it might "
                L"break that module, but allowing it might break this mod.\n\n"
                L"Do you want to block it?\n\n"
                L"Note: You can change this behavior in the mod settings.",
                modulePathStr);
            int result = MessageBox(nullptr, message,
                                    L"Windows 11 Taskbar Styler - Windhawk",
                                    MB_YESNO | MB_ICONQUESTION | MB_TOPMOST);
            blockCall = (result == IDYES);
            break;
        }

        case XamlDiagnosticsHandling::kBlock:
            blockCall = true;
            break;

        case XamlDiagnosticsHandling::kAllow:
            blockCall = false;
            break;
    }

    if (blockCall) {
        Wh_Log(L"Blocking InitializeXamlDiagnosticsEx call");
        // Return success to avoid exception in the caller.
        return S_OK;
    }

    Wh_Log(L"Allowing InitializeXamlDiagnosticsEx call");
    return InitializeXamlDiagnosticsEx_Original(
        endPointName, pid, wszDllXamlDiagnostics, wszTAPDllName, tapClsid,
        wszInitializationData);
}

bool HookInitializeXamlDiagnosticsExIfNeeded() {
    if (InitializeXamlDiagnosticsEx_Original) {
        return false;  // Already hooked
    }

    const HMODULE wux = GetModuleHandle(L"Windows.UI.Xaml.dll");
    if (!wux) {
        return false;  // DLL not loaded yet
    }

    const auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(
        GetProcAddress(wux, "InitializeXamlDiagnosticsEx"));
    if (!ixde) {
        return false;
    }

    Wh_Log(L"Hooking InitializeXamlDiagnosticsEx to handle other consumers");
    return WindhawkUtils::SetFunctionHook(
        ixde, InitializeXamlDiagnosticsEx_Hook,
        &InitializeXamlDiagnosticsEx_Original);
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);

    if (module && !InitializeXamlDiagnosticsEx_Original && lpLibFileName) {
        PCWSTR fileName = wcsrchr(lpLibFileName, L'\\');
        fileName = fileName ? fileName + 1 : lpLibFileName;
        if (_wcsicmp(fileName, L"Windows.UI.Xaml.dll") == 0 &&
            HookInitializeXamlDiagnosticsExIfNeeded()) {
            Wh_ApplyHookOperations();
        }
    }

    return module;
}

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey,
                                  LPCWSTR lpSubKey,
                                  DWORD ulOptions,
                                  REGSAM samDesired,
                                  PHKEY phkResult) {
    LSTATUS result = RegOpenKeyExW_Original(hKey, lpSubKey, ulOptions,
                                            samDesired, phkResult);
    if (result == ERROR_SUCCESS || !g_reportCompositionDiagAsDisabled ||
        hKey != HKEY_LOCAL_MACHINE || !lpSubKey ||
        _wcsicmp(lpSubKey, L"Software\\Microsoft\\XAML\\Debug") != 0) {
        return result;
    }

    // The key usually doesn't exist, and the value isn't queried unless the key
    // could be opened, so hand out a key which does exist.
    Wh_Log(L"Substituting the XAML debug key");
    return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft",
                                  ulOptions, samDesired, phkResult);
}

using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;
LSTATUS WINAPI RegQueryValueExW_Hook(HKEY hKey,
                                     LPCWSTR lpValueName,
                                     LPDWORD lpReserved,
                                     LPDWORD lpType,
                                     LPBYTE lpData,
                                     LPDWORD lpcbData) {
    if (!g_reportCompositionDiagAsDisabled || !lpValueName ||
        _wcsicmp(lpValueName, L"DisableCompositionDiag") != 0) {
        return RegQueryValueExW_Original(hKey, lpValueName, lpReserved, lpType,
                                         lpData, lpcbData);
    }

    Wh_Log(L"Reporting DisableCompositionDiag as set");

    if (lpType) {
        *lpType = REG_DWORD;
    }

    if (lpData && (!lpcbData || *lpcbData < sizeof(DWORD))) {
        if (lpcbData) {
            *lpcbData = sizeof(DWORD);
        }
        return ERROR_MORE_DATA;
    }

    if (lpData) {
        *reinterpret_cast<DWORD*>(lpData) = 1;
    }

    if (lpcbData) {
        *lpcbData = sizeof(DWORD);
    }

    return ERROR_SUCCESS;
}

std::vector<HWND> GetXamlHostWnds() {
    struct ENUM_WINDOWS_PARAM {
        std::vector<HWND>* hWnds;
    };

    std::vector<HWND> hWnds;
    ENUM_WINDOWS_PARAM param = {&hWnds};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;

            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
                dwProcessId != GetCurrentProcessId()) {
                return TRUE;
            }

            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            if (_wcsicmp(szClassName, L"XamlExplorerHostIslandWindow") == 0 ||
                _wcsicmp(szClassName, L"Shell_InputSwitchTopLevelWindow") ==
                    0) {
                param.hWnds->push_back(hWnd);
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnds;
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

HWND GetTaskbarUiWnd() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return nullptr;
    }

    return FindWindowEx(hTaskbarWnd, nullptr,
                        L"Windows.UI.Composition.DesktopWindowContentBridge",
                        nullptr);
}

PTP_TIMER g_statsTimer;

bool StartStatsTimer() {
    static constexpr WCHAR kStatsBaseUrl[] =
        L"https://github.com/ramensoftware/"
        L"windows-11-taskbar-styling-guide/"
        L"releases/download/stats-v6/";

    ULONGLONG lastStatsTime = 0;
    Wh_GetBinaryValue(L"statsTimerLastTime", &lastStatsTime,
                      sizeof(lastStatsTime));

    // -1 can be set for disabling the stats timer.
    if (lastStatsTime == 0xFFFFFFFF'FFFFFFFF) {
        return false;
    }

    FILETIME currentTimeFt;
    GetSystemTimeAsFileTime(&currentTimeFt);

    ULONGLONG currentTime = ((ULONGLONG)currentTimeFt.dwHighDateTime << 32) |
                            currentTimeFt.dwLowDateTime;

    constexpr ULONGLONG k10Minutes = 10 * 60 * 10000000LL;
    constexpr ULONGLONG k24Hours = 24 * 60 * 60 * 10000000LL;

    ULONGLONG minDueTime = currentTime + k10Minutes;
    ULONGLONG maxDueTime = currentTime + k24Hours;

    ULONGLONG dueTime = lastStatsTime + k24Hours;
    if (dueTime < minDueTime) {
        dueTime = minDueTime;
    } else if (dueTime > maxDueTime) {
        dueTime = maxDueTime;
    }

    g_statsTimer = CreateThreadpoolTimer(
        [](PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER) {
            Wh_Log(L">");

            string_setting_unique_ptr themeName(Wh_GetStringSetting(L"theme"));
            if (!*themeName.get()) {
                return;
            }

            HANDLE mutex =
                CreateMutex(nullptr, FALSE, L"WindhawkStats_" WH_MOD_ID);
            if (mutex) {
                WaitForSingleObject(mutex, INFINITE);
            }

            ULONGLONG lastStatsTime = 0;
            Wh_GetBinaryValue(L"statsTimerLastTime", &lastStatsTime,
                              sizeof(lastStatsTime));

            FILETIME currentTimeFt;
            GetSystemTimeAsFileTime(&currentTimeFt);
            ULONGLONG currentTime =
                ((ULONGLONG)currentTimeFt.dwHighDateTime << 32) |
                currentTimeFt.dwLowDateTime;

            const WH_URL_CONTENT* content = nullptr;
            if (currentTime - lastStatsTime >= k10Minutes) {
                Wh_SetBinaryValue(L"statsTimerLastTime", &currentTime,
                                  sizeof(currentTime));

                std::wstring themeNameEscaped = themeName.get();
                std::replace(themeNameEscaped.begin(), themeNameEscaped.end(),
                             L' ', L'_');
                std::replace(themeNameEscaped.begin(), themeNameEscaped.end(),
                             L'&', L'_');
                std::replace(themeNameEscaped.begin(), themeNameEscaped.end(),
                             L'.', L'_');

                std::wstring statsUrl = kStatsBaseUrl;
                statsUrl += themeNameEscaped;
                statsUrl += L".txt";

                Wh_Log(L"Submitting stats to %s", statsUrl.c_str());

                content = Wh_GetUrlContent(statsUrl.c_str(), nullptr);
            } else {
                Wh_Log(L"Skipping, last submission %llu seconds ago",
                       (currentTime - lastStatsTime) / 10000000LL);
            }

            if (mutex) {
                ReleaseMutex(mutex);
                CloseHandle(mutex);
            }

            if (!content) {
                Wh_Log(L"Failed to get stats content");
                return;
            }

            if (content->statusCode != 200) {
                Wh_Log(L"Stats content status code: %d", content->statusCode);
            }

            Wh_FreeUrlContent(content);
            Wh_Log(L"Stats content submitted");
        },
        nullptr, nullptr);
    if (!g_statsTimer) {
        Wh_Log(L"Failed to create stats timer");
        return false;
    }

    constexpr DWORD k24HoursInMs = 24 * 60 * 60 * 1000;
    constexpr ULONGLONG k10MinutesInMs = 10 * 60 * 1000;

    FILETIME dueTimeFt;
    dueTimeFt.dwLowDateTime = (DWORD)(dueTime & 0xFFFFFFFF);
    dueTimeFt.dwHighDateTime = (DWORD)(dueTime >> 32);
    SetThreadpoolTimer(g_statsTimer, &dueTimeFt, k24HoursInMs, k10MinutesInMs);
    return true;
}

void StopStatsTimer() {
    if (g_statsTimer) {
        SetThreadpoolTimer(g_statsTimer, nullptr, 0, 0);
        WaitForThreadpoolTimerCallbacks(g_statsTimer, TRUE);
        CloseThreadpoolTimer(g_statsTimer);
        g_statsTimer = nullptr;
    }
}


////////////////////////////////////////////////////////////////////////////////
// Desktop-aware Hybrid Auto-Hide for Taskbar Styler (matches MacOS Style Dock)
// When Windows' auto-hide is enabled, keeps the taskbar visible on the desktop
// and only lets it auto-hide when a window is maximized or snapped to the
// bottom edge of that monitor. Zero work-area jumps, 0% idle CPU.
////////////////////////////////////////////////////////////////////////////////
namespace lg_taskbar_hide {

constexpr UINT_PTR kCheckTimerId = 0x4C480001;
constexpr UINT_PTR kSlideTimerId = 0x4C480002;
constexpr UINT kCheckDebounceMs = 50;
constexpr UINT kSlideTickMs = 15;
constexpr double kSlideDurationMs = 200.0;
constexpr WCHAR kHideWndClass[] = L"WH_LG_TaskbarHideWnd";

std::atomic<bool> g_hybrid{true};
std::atomic<int> g_delayMs{450};
std::atomic<bool> g_unloading{false};

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original = nullptr;

std::mutex g_lock;
struct MonitorState {
    bool stayShown = true;
    bool sliding = false;
    bool slideToShow = true;
    int startY = 0;
    int targetY = 0;
    int width = 0;
    int height = 0;
    int left = 0;
    std::chrono::steady_clock::time_point slideStart{};
    ULONGLONG wantHideSince = 0;
};
std::unordered_map<HWND, MonitorState> g_tbStates;
HWND g_msgHwnd = nullptr;
HANDLE g_thread = nullptr;
std::vector<HWINEVENTHOOK> g_hooks;
bool g_checkPending = false;
bool g_slideRunning = false;

inline bool IsTaskbarWindow(HWND w) {
    if (!w || !IsWindow(w)) return false;
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(w, &pid) || pid != GetCurrentProcessId()) {
        return false;
    }
    WCHAR cls[64]{};
    return GetClassNameW(w, cls, ARRAYSIZE(cls)) &&
           (!_wcsicmp(cls, L"Shell_TrayWnd") ||
            !_wcsicmp(cls, L"Shell_SecondaryTrayWnd"));
}

inline bool IsAppWindowForHide(HWND w) {
    if (!IsWindowVisible(w) || IsIconic(w)) return false;
    if (GetWindowLongPtrW(w, GWL_EXSTYLE) &
        (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT)) {
        return false;
    }
    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked) {
        return false;
    }
    WCHAR cls[64]{};
    if (!GetClassNameW(w, cls, ARRAYSIZE(cls))) return false;
    for (PCWSTR shell : {L"Progman", L"WorkerW", L"Shell_TrayWnd",
                         L"Shell_SecondaryTrayWnd",
                         L"Windows.UI.Core.CoreWindow",
                         L"Windows.UI.Input.InputSite.WindowClass",
                         L"EdgeUiInputTopWndClass",
                         L"DummyDWMListenerWindow",
                         L"XamlExplorerHostIslandWindow",
                         L"TopLevelWindowForOverflowXamlIsland",
                         L"Shell_InputSwitchTopLevelWindow",
                         L"ControlCenterWindow", L"MultitaskingViewFrame",
                         L"NativeHWNDHost", L"Xaml_WindowedPopupClass"}) {
        if (!_wcsicmp(cls, shell)) return false;
    }
    return true;
}

inline bool IsSnappedWindow(HWND w) {
    using IsWindowArranged_t = BOOL(WINAPI*)(HWND);
    static auto fn = reinterpret_cast<IsWindowArranged_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "IsWindowArranged"));
    return fn && fn(w);
}

inline std::vector<HWND> FindTaskbarWindows() {
    std::vector<HWND> out;
    EnumWindows(
        [](HWND w, LPARAM lp) -> BOOL {
            if (IsTaskbarWindow(w)) {
                reinterpret_cast<std::vector<HWND>*>(lp)->push_back(w);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&out));
    return out;
}

inline bool HasMaximizedOrSnappedOnMonitor(RECT const& monRect, LONG dockTop) {
    struct Ctx {
        RECT mon;
        LONG dockTop;
        bool found;
    } ctx{monRect, dockTop, false};
    EnumWindows(
        [](HWND w, LPARAM lp) -> BOOL {
            auto& c = *reinterpret_cast<Ctx*>(lp);
            if (!IsAppWindowForHide(w)) return TRUE;
            RECT r{};
            if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r,
                                             sizeof(r)))) {
                if (!GetWindowRect(w, &r)) return TRUE;
            }
            bool wide = r.left <= c.mon.left + 1 && r.right >= c.mon.right - 1;
            bool on = r.left < c.mon.right && r.right > c.mon.left;
            if ((wide || (on && IsSnappedWindow(w))) && r.top < c.dockTop &&
                r.bottom >= c.dockTop - 1) {
                c.found = true;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return ctx.found;
}

inline bool IsCursorNearTaskbarBottom(RECT const& monRect, int tbHeight) {
    POINT pt{};
    if (!GetCursorPos(&pt)) return false;
    return pt.x >= monRect.left && pt.x < monRect.right &&
           pt.y >= monRect.bottom - tbHeight - 8 && pt.y <= monRect.bottom + 2;
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    if (g_hybrid.load() && !g_unloading.load() && !(uFlags & SWP_NOMOVE) &&
        IsTaskbarWindow(hWnd)) {
        HMONITOR mon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{.cbSize = sizeof(mi)};
        if (GetMonitorInfoW(mon, &mi)) {
            RECT r{};
            GetWindowRect(hWnd, &r);
            int h = (uFlags & SWP_NOSIZE) ? (r.bottom - r.top) : cy;
            if (h > 10) {
                int shownY = mi.rcMonitor.bottom - h;
                bool keepShown = false;
                {
                    std::lock_guard lock(g_lock);
                    auto it = g_tbStates.find(hWnd);
                    keepShown = (it == g_tbStates.end()) ? true : it->second.stayShown;
                }
                if (keepShown && Y > shownY) {
                    Y = shownY;
                }
            }
        }
    }
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

inline void StartSlideTimer() {
    if (g_msgHwnd && !g_slideRunning) {
        SetTimer(g_msgHwnd, kSlideTimerId, kSlideTickMs, nullptr);
        g_slideRunning = true;
    }
}

inline void StepSlides() {
    auto now = std::chrono::steady_clock::now();
    bool anyActive = false;
    struct MoveCmd {
        HWND hwnd;
        int left;
        int y;
        int w;
        int h;
    };
    std::vector<MoveCmd> moves;
    {
        std::lock_guard lock(g_lock);
        for (auto& [hwnd, st] : g_tbStates) {
            if (!st.sliding) continue;
            if (!IsWindow(hwnd)) {
                st.sliding = false;
                continue;
            }
            double t = std::chrono::duration<double, std::milli>(now - st.slideStart)
                           .count() /
                       kSlideDurationMs;
            if (t >= 1.0) {
                moves.push_back({hwnd, st.left, st.targetY, st.width, st.height});
                st.sliding = false;
            } else {
                double e = 1.0 - std::pow(1.0 - std::clamp(t, 0.0, 1.0), 3.0);
                int y = static_cast<int>(
                    std::lround(st.startY + (st.targetY - st.startY) * e));
                moves.push_back({hwnd, st.left, y, st.width, st.height});
                anyActive = true;
            }
        }
    }
    auto swp = SetWindowPos_Original ? SetWindowPos_Original : &SetWindowPos;
    for (auto const& m : moves) {
        swp(m.hwnd, nullptr, m.left, m.y, m.w, m.h,
            SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSIZE);
    }
    if (!anyActive && g_msgHwnd && g_slideRunning) {
        KillTimer(g_msgHwnd, kSlideTimerId);
        g_slideRunning = false;
    }
}

inline void EvaluateAll() {
    g_checkPending = false;
    if (g_unloading.load() || !g_hybrid.load()) return;

    auto tbs = FindTaskbarWindows();
    ULONGLONG nowMs = GetTickCount64();
    int delayMs = std::clamp(g_delayMs.load(), 0, 2000);
    bool needRecheck = false;
    bool needSlide = false;

    std::lock_guard lock(g_lock);
    for (HWND tb : tbs) {
        HMONITOR mon = MonitorFromWindow(tb, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{.cbSize = sizeof(mi)};
        if (!GetMonitorInfoW(mon, &mi)) continue;
        RECT r{};
        if (!GetWindowRect(tb, &r)) continue;
        int w = r.right - r.left;
        int h = r.bottom - r.top;
        if (h <= 10 || w <= 10) continue;

        int shownY = mi.rcMonitor.bottom - h;
        int hiddenY = mi.rcMonitor.bottom - 2;
        bool hasMax = HasMaximizedOrSnappedOnMonitor(mi.rcMonitor, shownY);
        auto& st = g_tbStates[tb];
        bool wantStayShown = !hasMax;

        if (wantStayShown) {
            st.wantHideSince = 0;
            bool wasHidden = !st.stayShown;
            st.stayShown = true;
            if (wasHidden || r.top > shownY + 1) {
                st.sliding = true;
                st.slideToShow = true;
                st.startY = r.top;
                st.targetY = shownY;
                st.left = r.left;
                st.width = w;
                st.height = h;
                st.slideStart = std::chrono::steady_clock::now();
                needSlide = true;
            }
        } else {
            if (st.stayShown) {
                if (IsCursorNearTaskbarBottom(mi.rcMonitor, h)) {
                    st.wantHideSince = 0;
                    needRecheck = true;
                } else {
                    if (!st.wantHideSince) st.wantHideSince = nowMs;
                    if (nowMs - st.wantHideSince >= static_cast<ULONGLONG>(delayMs)) {
                        st.stayShown = false;
                        st.wantHideSince = 0;
                        st.sliding = true;
                        st.slideToShow = false;
                        st.startY = r.top;
                        st.targetY = hiddenY;
                        st.left = r.left;
                        st.width = w;
                        st.height = h;
                        st.slideStart = std::chrono::steady_clock::now();
                        needSlide = true;
                    } else {
                        needRecheck = true;
                    }
                }
            }
        }
    }
    if (needSlide) StartSlideTimer();
    if (needRecheck && g_msgHwnd && !g_checkPending) {
        g_checkPending = SetTimer(g_msgHwnd, kCheckTimerId, 120, nullptr) != 0;
    }
}

inline void ScheduleCheck() {
    if (g_unloading.load() || !g_hybrid.load() || g_checkPending || !g_msgHwnd) {
        return;
    }
    g_checkPending =
        SetTimer(g_msgHwnd, kCheckTimerId, kCheckDebounceMs, nullptr) != 0;
}

void CALLBACK OnWinEvent(HWINEVENTHOOK,
                         DWORD,
                         HWND hwnd,
                         LONG idObject,
                         LONG idChild,
                         DWORD,
                         DWORD) {
    if (!g_unloading.load() && g_hybrid.load() && hwnd &&
        idObject == OBJID_WINDOW && idChild == CHILDID_SELF &&
        hwnd != g_msgHwnd && !IsTaskbarWindow(hwnd)) {
        ScheduleCheck();
    }
}

constexpr UINT_PTR kWatchdogTimerId = 0x4C470003;

LRESULT CALLBACK HideWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_TIMER) {
        if (wp == kCheckTimerId) {
            KillTimer(hwnd, kCheckTimerId);
            EvaluateAll();
            return 0;
        }
        if (wp == kSlideTimerId) {
            StepSlides();
            return 0;
        }
        if (wp == kWatchdogTimerId) {
            if (!g_unloading.load() && g_hybrid.load()) {
                EvaluateAll();
            }
            return 0;
        }
    } else if (msg == WM_APP + 1) {
        EvaluateAll();
        return 0;
    } else if (msg == WM_CLOSE) {
        DestroyWindow(hwnd);
        return 0;
    } else if (msg == WM_DESTROY) {
        KillTimer(hwnd, kWatchdogTimerId);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

DWORD WINAPI HideThreadProc(void*) {
    WNDCLASSEXW wc{.cbSize = sizeof(wc)};
    wc.lpfnWndProc = HideWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kHideWndClass;
    RegisterClassExW(&wc);
    g_msgHwnd = CreateWindowExW(0, kHideWndClass, L"", WS_POPUP, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    if (!g_msgHwnd) return 0;

    constexpr std::pair<DWORD, DWORD> kEvents[] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED},
    };
    for (auto [lo, hi] : kEvents) {
        if (HWINEVENTHOOK h =
                SetWinEventHook(lo, hi, nullptr, OnWinEvent, 0, 0,
                                WINEVENT_OUTOFCONTEXT)) {
            g_hooks.push_back(h);
        }
    }

    // Lightweight watchdog catches empty virtual desktop switches and overrides
    // native auto-hide if Windows slides the taskbar down on the desktop.
    SetTimer(g_msgHwnd, kWatchdogTimerId, 300, nullptr);
    PostMessageW(g_msgHwnd, WM_APP + 1, 0, 0);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    for (HWINEVENTHOOK h : g_hooks) UnhookWinEvent(h);
    g_hooks.clear();
    g_msgHwnd = nullptr;
    g_checkPending = false;
    g_slideRunning = false;
    return 0;
}

inline void LoadSettings() {
    PCWSTR mode = Wh_GetStringSetting(L"taskbarAutoHideMode");
    bool hybrid = !(mode && _wcsicmp(mode, L"off") == 0);
    if (mode) Wh_FreeStringSetting(mode);
    g_hybrid = hybrid;
    g_delayMs = std::clamp(Wh_GetIntSetting(L"taskbarAutoHideDelayMs"), 0, 2000);
    if (g_msgHwnd) PostMessageW(g_msgHwnd, WM_APP + 1, 0, 0);
}

inline void Start() {
    static std::atomic<bool> hooked{false};
    if (!hooked.exchange(true)) {
        if (HMODULE u32 = GetModuleHandleW(L"user32.dll")) {
            if (auto pSwp = reinterpret_cast<SetWindowPos_t>(
                    GetProcAddress(u32, "SetWindowPos"))) {
                Wh_SetFunctionHook(reinterpret_cast<void*>(pSwp),
                                   reinterpret_cast<void*>(SetWindowPos_Hook),
                                   reinterpret_cast<void**>(&SetWindowPos_Original));
            }
        }
    }
    if (!g_thread) {
        g_unloading = false;
        g_thread = CreateThread(nullptr, 0, HideThreadProc, nullptr, 0, nullptr);
    }
}

inline void Stop() {
    g_unloading = true;
    g_hybrid = false;
    if (g_msgHwnd) PostMessageW(g_msgHwnd, WM_CLOSE, 0, 0);
    if (g_thread) {
        WaitForSingleObject(g_thread, 2000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    std::lock_guard lock(g_lock);
    g_tbStates.clear();
}

}  // namespace lg_taskbar_hide

void LoadSettings() {
    lg::LoadSettings(/*resetEmergencyStop=*/false);
    lg_taskbar_hide::LoadSettings();
    lg_taskbar_hide::Start();
    g_settings.clickThroughTaskbar = Wh_GetIntSetting(L"clickThroughTaskbar");

    PCWSTR xamlDiagnosticsHandling =
        Wh_GetStringSetting(L"xamlDiagnosticsHandling");
    g_settings.xamlDiagnosticsHandling = XamlDiagnosticsHandling::kAlert;
    if (wcscmp(xamlDiagnosticsHandling, L"block") == 0) {
        g_settings.xamlDiagnosticsHandling = XamlDiagnosticsHandling::kBlock;
    } else if (wcscmp(xamlDiagnosticsHandling, L"allow") == 0) {
        g_settings.xamlDiagnosticsHandling = XamlDiagnosticsHandling::kAllow;
    }
    Wh_FreeStringSetting(xamlDiagnosticsHandling);
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);

    HMODULE user32Module =
        LoadLibraryEx(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (user32Module) {
        auto pCreateWindowInBand = (CreateWindowInBand_t)GetProcAddress(
            user32Module, "CreateWindowInBand");
        if (pCreateWindowInBand) {
            WindhawkUtils::SetFunctionHook(pCreateWindowInBand,
                                           CreateWindowInBand_Hook,
                                           &CreateWindowInBand_Original);
        }

        auto pCreateWindowInBandEx = (CreateWindowInBandEx_t)GetProcAddress(
            user32Module, "CreateWindowInBandEx");
        if (pCreateWindowInBandEx) {
            WindhawkUtils::SetFunctionHook(pCreateWindowInBandEx,
                                           CreateWindowInBandEx_Hook,
                                           &CreateWindowInBandEx_Original);
        }
    }

    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
    auto pKernelBaseLoadLibraryExW = (decltype(&LoadLibraryExW))GetProcAddress(
        kernelBaseModule, "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                   LoadLibraryExW_Hook,
                                   &LoadLibraryExW_Original);

    auto pKernelBaseRegOpenKeyExW =
        (RegOpenKeyExW_t)GetProcAddress(kernelBaseModule, "RegOpenKeyExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseRegOpenKeyExW, RegOpenKeyExW_Hook,
                                   &RegOpenKeyExW_Original);

    auto pKernelBaseRegQueryValueExW = (RegQueryValueExW_t)GetProcAddress(
        kernelBaseModule, "RegQueryValueExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseRegQueryValueExW,
                                   RegQueryValueExW_Hook,
                                   &RegQueryValueExW_Original);

    // Hook immediately if DLL is already loaded.
    HookInitializeXamlDiagnosticsExIfNeeded();

    // Disabled in Liquid Glass fork
    // StartStatsTimer();

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    bool initialize = false;

    HWND hTaskbarUiWnd = GetTaskbarUiWnd();
    if (hTaskbarUiWnd) {
        Wh_Log(L"Initializing - Found DesktopWindowContentBridge window");
        RunFromWindowThread(
            hTaskbarUiWnd, [](PVOID) { InitializeForCurrentThread(); },
            nullptr);
        initialize = true;
    }

    for (auto hXamlHostWnd : GetXamlHostWnds()) {
        Wh_Log(L"Initializing for %08X", (DWORD)(ULONG_PTR)hXamlHostWnd);
        RunFromWindowThread(
            hXamlHostWnd, [](PVOID) { InitializeForCurrentThread(); }, nullptr);
        initialize = true;
    }

    if (initialize) {
        InitializeSettingsAndTap();
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
    lg_taskbar_hide::Stop();
    lg::GlobalShutdown();

    HWND restartExplorerPromptWindow = g_restartExplorerPromptWindow;
    if (restartExplorerPromptWindow) {
        PostMessage(restartExplorerPromptWindow, WM_CLOSE, 0, 0);
    }

    if (g_restartExplorerPromptThread) {
        WaitForSingleObject(g_restartExplorerPromptThread, INFINITE);
        CloseHandle(g_restartExplorerPromptThread);
        g_restartExplorerPromptThread = nullptr;
    }

    StopStatsTimer();

    StopImageDownloads();

    // Before the UI threads are uninitialized, so that a retry can't be
    // scheduled on a thread which is being uninitialized.
    StopImageLoadRetries();

    auto unadvisedWatcher = UninitializeSettingsAndTap();

    HWND hTaskbarUiWnd = GetTaskbarUiWnd();
    if (hTaskbarUiWnd) {
        Wh_Log(L"Uninitializing - Found DesktopWindowContentBridge window");
        RunFromWindowThread(
            hTaskbarUiWnd, [](PVOID) { UninitializeForCurrentThread(); },
            nullptr);
    }

    for (auto hXamlHostWnd : GetXamlHostWnds()) {
        Wh_Log(L"Uninitializing for %08X", (DWORD)(ULONG_PTR)hXamlHostWnd);
        RunFromWindowThread(
            hXamlHostWnd, [](PVOID) { UninitializeForCurrentThread(); },
            nullptr);
    }

    ReleaseUnadvisedVisualTreeWatcher(std::move(unadvisedWatcher));
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    auto unadvisedWatcher = UninitializeSettingsAndTap();

    LoadSettings();
    lg::LoadSettings(/*resetEmergencyStop=*/true);
    lg_taskbar_hide::LoadSettings();

    bool initialize = false;

    HWND hTaskbarUiWnd = GetTaskbarUiWnd();
    if (hTaskbarUiWnd) {
        Wh_Log(L"Reinitializing - Found DesktopWindowContentBridge window");
        RunFromWindowThread(
            hTaskbarUiWnd,
            [](PVOID) {
                UninitializeForCurrentThread();
                InitializeForCurrentThread();
            },
            nullptr);
        initialize = true;
    }

    for (auto hXamlHostWnd : GetXamlHostWnds()) {
        Wh_Log(L"Reinitializing for %08X", (DWORD)(ULONG_PTR)hXamlHostWnd);
        RunFromWindowThread(
            hXamlHostWnd,
            [](PVOID) {
                UninitializeForCurrentThread();
                InitializeForCurrentThread();
            },
            nullptr);
        initialize = true;
    }

    ReleaseUnadvisedVisualTreeWatcher(std::move(unadvisedWatcher));

    if (initialize) {
        InitializeSettingsAndTap();
    }
}

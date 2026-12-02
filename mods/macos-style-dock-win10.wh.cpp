// ==WindhawkMod==
// @id              macos-style-dock-win10
// @name            MacOS Style Dock (Windows 10)
// @description     Turns the Windows 10 taskbar into a floating macOS-style dock with magnifying icons
// @version         1.0.0
// @author          Muhammed Hashir M
// @github          https://github.com/hashir-one
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lgdi32 -lshell32 -lshcore -ladvapi32 -ldwmapi -lgdiplus -ld2d1 -lcomctl32
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MacOS Style Dock (Windows 10)

Brings a floating, hardware-accelerated macOS-style dock to **64-bit Windows 10**
(`x86-64`) by hiding the native taskbar and rendering a Direct2D dock driven
directly by `explorer.exe` (`CTaskListWnd`).

Ported from and inspired by Zach Vaughn's Windows 11
[MacOS Style Dock](https://github.com/zachvdev) (`macos-style-dock`, GPL-3.0).

## Screenshots
![Floating macOS-style dock on Windows 10](https://raw.githubusercontent.com/hashir-one/macos-style-dock-win10/main/screenshots/dock-desktop.jpg)

![Grouped Preview Shelf above the dock](https://raw.githubusercontent.com/hashir-one/macos-style-dock-win10/main/screenshots/dock-preview-shelf.jpg)

![Icon magnification, label tooltip, and Preview Shelf](https://raw.githubusercontent.com/hashir-one/macos-style-dock-win10/main/screenshots/dock-magnify-preview.jpg)

![Integrated Power Module in Glass Cards layout](https://raw.githubusercontent.com/hashir-one/macos-style-dock-win10/main/screenshots/dock-power-cards.jpg)

![Integrated Power Module in macOS Popover Menu layout](https://raw.githubusercontent.com/hashir-one/macos-style-dock-win10/main/screenshots/dock-power-popover.jpg)

## Features
- **Dock only**: Hides the stock Windows 10 taskbar (`Shell_TrayWnd` and
  secondary taskbars via window region) and draws a floating dock on each
  monitor. Note: this also hides the Start button, notification-area tray icons,
  and clock — use `Win`, `Win+A`, or `Win+B` to reach them.
- **Translucent glass & macOS border**: Configurable light/dark/system/custom
  backdrop opacity (with optional low-opacity readability boost), macOS inner
  edge glow, highlight/shadow rim, or custom border colors.
- **Smooth VSync magnification**: `DwmFlush`-paced icon magnification with
  macOS-style neighbor spreading.
- **Squircle icons & dividers**: Optional macOS squircle tiles, high-resolution
  icon extraction, running indicators, progress bars, overlay badges, and custom
  dividers.
- **Mac-style grouped Preview Shelf**: Multi-window thumbnail shelf above the
  dock with click-to-switch, middle-click actions, and close buttons (or native
  Windows thumbnails).
- **Integrated Power Module**: Optional sculpted macOS-style Power button at the
  right end of the dock with Lock, Sleep, Hibernate (when available), Restart,
  Shut Down, and Sign Out in either a compact macOS Popover Menu or floating
  Glass Cards layout, configurable backdrop/opacity, in-glass confirmation, and
  **macOS Crimson**, **Obsidian Graphite**, or **Anodized Silver** icon themes.
- **Native integration**: Left-click launch/switch/minimize, middle-click new
  instance, right-click native Jump Lists & context menus, drag-to-reorder on
  the dock, drag-and-drop shortcuts/apps onto the dock to pin, and Auto-Hide
  (`Hybrid` on maximized windows, `On`, or `Off` with AppBar reserve). In
  `Hybrid` mode, moving a window so its title bar would sit behind the dock
  gently shifts it upward to stay accessible.

## Important Notes
- **Windows auto-hide setting**: While enabled, the mod turns on Windows'
  "Automatically hide the taskbar" setting (even in `Off` mode, where the dock
  registers its own AppBar strip) so the hidden native taskbar does not reserve a
  separate 40 px bottom gap, and restores your previous setting on clean unload.
  If `explorer.exe` crashes or loses power and you then disable/remove the mod
  before loading it again, toggle **"Automatically hide the taskbar"** back off
  in Windows Settings.
- **Conflicts**: Disable other taskbar/dock mods (such as `mac-island-dock` or
  `macos-style-dock`) before enabling this mod so multiple mods do not hook the
  same `explorer.exe` taskbar methods.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- dockSize:
  - size: 70
    $name: Size (0-100)
    $description: Scales the dock and icons. (Default = 70)
  - paddingHorizontal: 13
    $name: Horizontal Padding (0-20)
    $description: Space on the left and right of icons. (Default = 13)
  - paddingVertical: 12
    $name: Vertical Padding (0-20)
    $description: Space on the top and bottom of icons. (Default = 12)
  - iconSpacing: 12
    $name: Icon Spacing (0-20)
    $description: Space between icons. (Default = 12)
  - magnification: 60
    $name: Magnification (0-100)
    $description: How much icons grow when hovered. (Default = 60)
  - magnificationRange: 55
    $name: Magnification Range (0-100)
    $description: Horizontally affected distance from cursor. (Default = 55)
  - animationSpeed: 100
    $name: Animation Speed (ms)
    $description: How fast/slow animations occur. (Default = 100)
  - bottomOffset: 18
    $name: Bottom Offset (0-100)
    $description: Extra distance lifting the dock above the bottom of the screen (~18 is about 5mm; 0 = flush near edge).
  - autoHide: hybrid
    $name: Auto-Hide
    $description: Hybrid hides the dock when a window is maximized. (Default = Hybrid)
    $options:
    - hybrid: Hybrid
    - always: "On"
    - never: "Off"
  $name: Dock Size
- dockColor:
  - background: light
    $name: Dock Background Color
    $description: (Default = Light)
    $options:
    - light: Light
    - dark: Dark
    - system: System
    - custom: Custom
    - none: No Background
  - opacity: 15
    $name: Dock Background Opacity (0-100)
    $description: (Default = 15)
  - raiseOpacity: true
    $name: Raise Low Opacity for Readability
    $description: Automatically raises very low Dock and Preview Shelf opacities for legibility (Windows 10 layered windows do not support behind-window DWM blur). (Default = Enabled)
  - customColor: "#333333"
    $name: Dock Custom Background Color (#HEX)
    $description: Used when "Dock Background Color" is "Custom."
  - capBrightness: true
    $name: Cap Dock Per-Pixel Brightness
    $description: Caps brightness shining through the dock. (Default = Enabled)
  - brightnessLimit: 80
    $name: Dock Brightness Limit (0-100)
    $description: Used when "Cap Dock Per-Pixel Brightness" is on. (Default = 80)
  - border: mac
    $name: Dock Border Style
    $description: (Default = MacOS Style)
    $options:
    - mac: MacOS Style
    - standard: Standard
    - custom: Custom
    - none: No Border
  - borderOpacity: 100
    $name: Dock Custom Border Opacity (0-100)
    $description: Used when "Border Style" is "Custom" or "Standard." (Default = 100)
  - borderWidth: 1
    $name: Dock Custom Border Width (0-8)
    $description: Used when "Border Style" is "Custom" or "Standard." (Default = 1)
  - borderColor: "#FFFFFF"
    $name: Dock Custom Border Color (#HEX)
    $description: Used when "Border Style" is "Custom."
  $name: Dock Color
- dockItems:
  - explorerFirst: true
    $name: Keep File Explorer First
    $description: Keeps File Explorer on the far left. (Default = Enabled)
  - highResIcons: true
    $name: Use High Resolution Icons
    $description: Loads high-resolution app icons up to magnified size. (Default = Enabled)
  - tooltips: true
    $name: Show Tooltips over Icons
    $description: Shows macOS-style app name labels over icons. (Default = Enabled)
  - previews: true
    $name: Show Window Previews
    $description: Hovering over a running app icon shows live preview thumbnails above the icon. (Default = Enabled)
  - previewStyle: mac
    $name: Window Preview Style
    $description: Choose macOS frosted glass preview cards or classic Windows 10 thumbnails. (Default = MacOS Style)
    $options:
    - mac: MacOS Style
    - windows: Windows 10 Classic
  - indicators: mac
    $name: App Activity Indicators
    $description: (Default = MacOS Style)
    $options:
    - mac: MacOS Style
    - hybrid: Hybrid Dots
    - windows: Windows Pill
    - none: None
  - dividerAfterExplorer: false
    $name: Divider After File Explorer
    $description: (Default = Disabled)
  - dividers: [0]
    $name: Custom Index Dividers
    $description: Up to 5, each after the icon at that position from the left. (Default = 0)
  - squircleIcons: true
    $name: Squircle Icons
    $description: Turns app icons into macOS-style tiles. (Default = Enabled)
  - squircleColor: auto
    $name: Squircle Color
    $description: (Default = Auto)
    $options:
    - alwaysLight: Always Light
    - preferLight: Prefer Light
    - auto: Auto
    - preferDark: Prefer Dark
    - alwaysDark: Always Dark
    - custom: Custom
  - squircleCustomColor: "#FFFFFF"
    $name: Custom Squircle Color (#HEX)
    $description: Used when "Squircle Color" is set to "Custom."
  $name: Dock Items
- additional:
  - glowDirection: vertical
    $name: Dock Glow Direction
    $description: MacOS Style border only. (Default = Vertical)
    $options:
    - vertical: Vertical
    - horizontal: Horizontal
    - both: Both
  - glowSpread: 8
    $name: Dock Glow Spread (0-20)
    $description: Adjusts how large the glow is. (Default = 8)
  - glowOpacity: 63
    $name: Dock Glow Opacity (0-100)
    $description: Adjusts how opaque the glow is. (Default = 63)
  - glowColor: ""
    $name: Dock Glow Custom Color (#HEX)
    $description: Leave blank for a lighter shade of the background color.
  - tooltipColor: ""
    $name: Tooltip Custom Color (#HEX)
    $description: Leave blank for light gray.
  $name: Additional Settings
- powerModule:
  - enabled: true
    $name: Enable Power Module
    $description: Adds a macOS-style Power button at the right end of the dock. (Default = Enabled)
  - iconStyle: ruby
    $name: Power Button Icon
    $description: Visual style for the Power button in the dock. (Default = macOS Crimson)
    $options:
    - ruby: macOS Crimson
    - obsidian: Obsidian Graphite (Glowing Red)
    - silver: Anodized Silver
  - style: macMenu
    $name: Power Panel Style
    $description: Choose between a compact macOS popover menu or floating glass action cards. (Default = macOS Popover Menu)
    $options:
    - macMenu: macOS Popover Menu
    - macCards: macOS Glass Cards
  - background: auto
    $name: Power Panel Background
    $description: Backdrop theme for the Power panel when dock background is None, or force Light/Dark glass. (Default = Auto)
    $options:
    - auto: Auto (Match Dock or Windows Theme)
    - dark: Dark Frosted Glass
    - light: Light Frosted Glass
  - opacity: 82
    $name: Power Panel Opacity (0 - 100)
    $description: Adjusts the Power panel background opacity from 0 (transparent) to 100 (solid). (Default = 82)
  - confirm: destructive
    $name: Confirm Power Actions
    $description: Show an in-glass confirmation prompt before executing power actions. (Default = Shut Down, Restart & Sign Out)
    $options:
    - destructive: Shut Down, Restart & Sign Out
    - always: All Actions
    - off: Immediate (No Confirmation)
  - showHibernate: auto
    $name: Show Hibernate Option
    $description: Shows Hibernate when supported and enabled in Windows. (Default = Auto)
    $options:
    - auto: Auto
    - never: Never
  - showDivider: true
    $name: Divider Before Power Button
    $description: Separates app icons from the Power button with a divider. (Default = Enabled)
  $name: Power Module
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <commctrl.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <ole2.h>
#include <powrprof.h>
#include <sddl.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <windowsx.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <cwctype>
#include <initializer_list>
#include <limits>
#include <list>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.h>

namespace wf = winrt::Windows::Foundation;

using winrt::Windows::UI::Color;

// =============================================================================
// SETTINGS
// =============================================================================

enum class Background { Light, Dark, System, Custom, None };
enum class Border { Mac, Standard, Custom, None };
enum class AutoHide { Hybrid, On, Off };
enum class GlowEdges { TopBottom, Sides, All };
enum class TileColor {
  AlwaysLight,
  PreferLight,
  Auto,
  PreferDark,
  AlwaysDark,
  Custom
};
enum class Indicators { Dots, HybridDots, Windows, None };
enum class PreviewStyle { Mac, Windows };
enum class PowerIconStyle { Ruby, Obsidian, Silver };
enum class PowerStyle { MacMenu, MacCards };
enum class PowerBg { Auto, Dark, Light };
enum class PowerConfirm { Destructive, Always, Off };
enum class PowerHibernate { Auto, Never };

struct PowerSettings {
  bool enabled;
  PowerIconStyle iconStyle;
  PowerStyle style;
  PowerBg background;
  int opacity;
  PowerConfirm confirm;
  PowerHibernate showHibernate;
  bool showDivider;
};

constexpr float kMacIconScale = 1024.0f / 824.0f;
constexpr size_t kMaxCustomDividers = 5;

struct Look {
  Background background;
  uint8_t color[3];
  int opacity;
  bool raiseOpacity;
  Border border;
  int borderOpacity;
  int borderWidth;
  uint8_t borderColor[3];
};

struct Settings {
  int size;
  int paddingH, paddingV, spacing;
  float scale;
  int range;
  int animationMs;
  int bottomOffset;
  AutoHide autoHide;
  Look dockLook;
  int dockBrightnessLimit;
  bool explorerFirst;
  bool highResIcons;
  bool tooltips;
  bool previews;
  PreviewStyle previewStyle;
  Indicators indicators;
  bool dividerAfterExplorer;
  std::vector<int> customDividers;
  bool squircleIcons;
  TileColor tileColor;
  uint8_t tileCustomColor[3];
  GlowEdges glowEdges;
  float glowSize;
  float glowOpacity;
  bool glowCustom;
  uint8_t glowColor[3];
  uint8_t tooltipColor[3];
  PowerSettings power;
} g_settings;

bool ParseHexColor(std::wstring_view text, uint8_t rgb[3]) {
  std::wstring digits;
  for (wchar_t c : text) {
    if (c == L'#' || iswspace(c))
      continue;
    if (!iswxdigit(c))
      return false;
    digits.push_back(c);
  }
  if (digits.size() != 6)
    return false;
  for (int i = 0; i < 3; i++) {
    rgb[i] =
        (uint8_t)std::wcstoul(digits.substr(i * 2, 2).c_str(), nullptr, 16);
  }
  return true;
}

int ChoiceSetting(PCWSTR name, std::initializer_list<PCWSTR> options,
                  int fallback) {
  auto value = WindhawkUtils::StringSetting::make(name);
  int i = 0;
  for (PCWSTR option : options) {
    if (!wcscmp(value, option))
      return i;
    i++;
  }
  return fallback;
}

bool HexSetting(PCWSTR name, uint8_t rgb[3]) {
  auto value = WindhawkUtils::StringSetting::make(name);
  PCWSTR text = value ? (PCWSTR)value : L"";
  if (ParseHexColor(text, rgb))
    return true;
  if (*text)
    Wh_Log(L"%s \"%s\" isn't 6 hex digits", name, text);
  return false;
}

Look LookSetting(std::wstring const &group) {
  auto name = [&](PCWSTR key) { return group + L"." + key; };
  auto percent = [&](PCWSTR key) {
    return std::clamp(Wh_GetIntSetting(name(key).c_str()), 0, 100);
  };
  Look look{};
  look.background = (Background)ChoiceSetting(
      name(L"background").c_str(),
      {L"light", L"dark", L"system", L"custom", L"none"}, 0);
  if (look.background == Background::Custom &&
      !HexSetting(name(L"customColor").c_str(), look.color)) {
    look.background = Background::Light;
  }
  look.opacity = percent(L"opacity");
  look.raiseOpacity = Wh_GetIntSetting(name(L"raiseOpacity").c_str()) != 0;
  look.border = (Border)ChoiceSetting(
      name(L"border").c_str(), {L"mac", L"standard", L"custom", L"none"}, 0);
  look.borderOpacity = percent(L"borderOpacity");
  look.borderWidth =
      std::clamp(Wh_GetIntSetting(name(L"borderWidth").c_str()), 0, 8);
  if (look.border == Border::Custom &&
      !HexSetting(name(L"borderColor").c_str(), look.borderColor)) {
    std::fill(std::begin(look.borderColor), std::end(look.borderColor), 0xFF);
  }
  return look;
}

void ComputeSizes();
void RefreshSystemAppsLightTheme();

void LoadSettings() {
  auto &s = g_settings;
  auto percent = [](PCWSTR name) {
    return std::clamp(Wh_GetIntSetting(name), 0, 100);
  };
  auto padding = [](PCWSTR name) {
    return std::clamp(Wh_GetIntSetting(name), 0, 20);
  };

  s.size = percent(L"dockSize.size");
  s.paddingH = padding(L"dockSize.paddingHorizontal");
  s.paddingV = padding(L"dockSize.paddingVertical");
  s.spacing = padding(L"dockSize.iconSpacing");
  s.scale = 1.0f + percent(L"dockSize.magnification") / 100.0f;
  s.range = percent(L"dockSize.magnificationRange");
  s.animationMs =
      std::clamp(Wh_GetIntSetting(L"dockSize.animationSpeed"), 0, 1000);
  s.bottomOffset = percent(L"dockSize.bottomOffset");
  s.autoHide = (AutoHide)ChoiceSetting(L"dockSize.autoHide",
                                       {L"hybrid", L"always", L"never"}, 0);

  RefreshSystemAppsLightTheme();
  s.dockLook = LookSetting(L"dockColor");
  s.dockBrightnessLimit = Wh_GetIntSetting(L"dockColor.capBrightness")
                              ? percent(L"dockColor.brightnessLimit")
                              : 100;

  s.explorerFirst = Wh_GetIntSetting(L"dockItems.explorerFirst") != 0;
  s.highResIcons = Wh_GetIntSetting(L"dockItems.highResIcons") != 0;
  s.tooltips = Wh_GetIntSetting(L"dockItems.tooltips") != 0;
  s.previews = Wh_GetIntSetting(L"dockItems.previews") != 0;
  s.previewStyle = (PreviewStyle)ChoiceSetting(
      L"dockItems.previewStyle", {L"mac", L"windows"}, 0);
  s.indicators = (Indicators)ChoiceSetting(
      L"dockItems.indicators", {L"mac", L"hybrid", L"windows", L"none"}, 0);
  s.dividerAfterExplorer =
      Wh_GetIntSetting(L"dockItems.dividerAfterExplorer") != 0;
  s.customDividers.clear();
  for (size_t i = 0; i < kMaxCustomDividers; i++) {
    int at = Wh_GetIntSetting(L"dockItems.dividers[%d]", (int)i);
    if (at > 0)
      s.customDividers.push_back(at);
  }
  std::sort(s.customDividers.begin(), s.customDividers.end());
  s.customDividers.erase(
      std::unique(s.customDividers.begin(), s.customDividers.end()),
      s.customDividers.end());
  s.squircleIcons = Wh_GetIntSetting(L"dockItems.squircleIcons") != 0;
  s.tileColor =
      (TileColor)ChoiceSetting(L"dockItems.squircleColor",
                               {L"alwaysLight", L"preferLight", L"auto",
                                L"preferDark", L"alwaysDark", L"custom"},
                               2);
  if (s.tileColor == TileColor::Custom &&
      !HexSetting(L"dockItems.squircleCustomColor", s.tileCustomColor)) {
    s.tileColor = TileColor::Auto;
  }

  s.glowEdges = (GlowEdges)ChoiceSetting(
      L"additional.glowDirection", {L"vertical", L"horizontal", L"both"}, 0);
  s.glowSize =
      (float)std::clamp(Wh_GetIntSetting(L"additional.glowSpread"), 0, 20);
  s.glowOpacity = percent(L"additional.glowOpacity") / 100.0f;
  s.glowCustom = HexSetting(L"additional.glowColor", s.glowColor);
  if (!HexSetting(L"additional.tooltipColor", s.tooltipColor)) {
    std::fill(std::begin(s.tooltipColor), std::end(s.tooltipColor), 0xBF);
  }

  s.power.enabled = Wh_GetIntSetting(L"powerModule.enabled") != 0;
  s.power.iconStyle = (PowerIconStyle)ChoiceSetting(
      L"powerModule.iconStyle", {L"ruby", L"obsidian", L"silver"}, 0);
  s.power.style = (PowerStyle)ChoiceSetting(
      L"powerModule.style", {L"macMenu", L"macCards"}, 0);
  s.power.background = (PowerBg)ChoiceSetting(
      L"powerModule.background", {L"auto", L"dark", L"light"}, 0);
  s.power.opacity = std::clamp(Wh_GetIntSetting(L"powerModule.opacity"), 0, 100);
  s.power.confirm = (PowerConfirm)ChoiceSetting(
      L"powerModule.confirm", {L"destructive", L"always", L"off"}, 0);
  s.power.showHibernate = (PowerHibernate)ChoiceSetting(
      L"powerModule.showHibernate", {L"auto", L"never"}, 0);
  s.power.showDivider = Wh_GetIntSetting(L"powerModule.showDivider") != 0;

  ComputeSizes();
}

// =============================================================================
// SIZES
// =============================================================================

constexpr double kStockTaskbarHeight = 40;
constexpr int kMinTaskbarHeight = 40;
constexpr float kDefaultIconSize = 44;
constexpr float kDividerWidth = 1;
constexpr float kDividerGapScale = 1.25f;
constexpr float kDividerInsetScale = 0.7f;

struct Sizes {
  float icon;
  float gap;
  float padX, padY;
  float pitch;
  float dockHeight, dockRadius, bottomGap;
  float radius;
  float iconLoadSize;
  float dividerSpace, dividerLeft;
} g_size;

int g_taskbarHeight = 0;

float DividerInset() { return std::round(g_size.padY * kDividerInsetScale); }

void ComputeSizes() {
  auto &s = g_settings;
  auto &z = g_size;

  float icon = std::round(kDefaultIconSize * std::exp2((s.size - 60) / 50.0f));
  float k = icon / kDefaultIconSize;

  z.icon = icon;
  z.gap = std::round(s.spacing * k);
  z.padX = std::round(s.paddingH * k);
  z.padY = std::round(s.paddingV * k);
  z.pitch = icon + z.gap;
  z.dockHeight = icon + 2 * z.padY;
  z.dockRadius = std::round(z.dockHeight * 0.3f);
  z.bottomGap = std::round(icon / 7.0f) + s.bottomOffset;
  z.radius = icon * (1.0f + s.range / 20.0f);
  z.iconLoadSize = s.highResIcons ? std::ceil(icon * s.scale) : icon;

  float room = kDividerGapScale * z.gap;
  z.dividerLeft = room + kDividerWidth / 2.0f;
  z.dividerSpace = room + kDividerWidth + room;

  float dockTop = z.bottomGap + z.dockHeight;
  float iconTop = z.bottomGap + z.padY + s.scale * icon;
  g_taskbarHeight = std::max((int)std::ceil(std::max(dockTop, iconTop) + 8),
                             kMinTaskbarHeight);
}

// =============================================================================
// UTILITIES, MEMORY GUARDS & MOD WINDOW
// =============================================================================

std::atomic<bool> g_unloading = false;

HINSTANCE ModuleInstance() {
  HMODULE module = nullptr;
  GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                    (LPCWSTR)&ModuleInstance, &module);
  return module;
}

bool IsReadableMemory(void const *ptr, size_t bytes) {
  if (!ptr || (uintptr_t)ptr < 0x10000)
    return false;
  MEMORY_BASIC_INFORMATION mbi{};
  if (!VirtualQuery(ptr, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT)
    return false;
  DWORD ok = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY |
             PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE |
             PAGE_EXECUTE_WRITECOPY;
  if ((mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) || !(mbi.Protect & ok))
    return false;
  uintptr_t start = (uintptr_t)ptr;
  uintptr_t regEnd = (uintptr_t)mbi.BaseAddress + mbi.RegionSize;
  return bytes <= regEnd - start;
}

template <typename F> void ForEachTaskbarWindow(F f) {
  EnumWindows(
      [](HWND w, LPARAM l) -> BOOL {
        DWORD pid = 0;
        WCHAR cls[32];
        if (GetWindowThreadProcessId(w, &pid) && pid == GetCurrentProcessId() &&
            GetClassNameW(w, cls, ARRAYSIZE(cls))) {
          bool primary = !_wcsicmp(cls, L"Shell_TrayWnd");
          if (primary || !_wcsicmp(cls, L"Shell_SecondaryTrayWnd"))
            (*(F *)l)(w, primary);
        }
        return TRUE;
      },
      (LPARAM)&f);
}

HWND FindTaskbar() {
  HWND result = nullptr;
  ForEachTaskbarWindow([&result](HWND w, bool primary) {
    if (primary && !result)
      result = w;
  });
  return result;
}

using RunProc_t = void (*)(void *);

bool RunFromWindowThread(HWND hWnd, RunProc_t proc, void *param) {
  static const UINT msg =
      RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
  struct Param {
    RunProc_t proc;
    void *param;
  };
  DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
  if (!tid)
    return false;
  if (tid == GetCurrentThreadId()) {
    proc(param);
    return true;
  }
  HHOOK hook = SetWindowsHookExW(
      WH_CALLWNDPROC,
      [](int code, WPARAM w, LPARAM l) -> LRESULT {
        auto *cwp = (const CWPSTRUCT *)l;
        if (code == HC_ACTION && cwp->message == msg) {
          auto *p = (Param *)cwp->lParam;
          p->proc(p->param);
        }
        return CallNextHookEx(nullptr, code, w, l);
      },
      nullptr, tid);
  if (!hook)
    return false;
  Param p{proc, param};
  SendMessageW(hWnd, msg, 0, (LPARAM)&p);
  UnhookWindowsHookEx(hook);
  return true;
}

template <typename F> void Try(F &&f, PCWSTR what = nullptr) {
  try {
    f();
  } catch (...) {
    if (what)
      Wh_Log(L"%s failed: 0x%08X", what, (unsigned)winrt::to_hresult());
  }
}

template <typename F> F LoadSystemFunction(PCWSTR dll, PCSTR name) {
  HMODULE module = GetModuleHandleW(dll);
  if (!module)
    module = LoadLibraryExW(dll, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  auto f = module ? (F)GetProcAddress(module, name) : nullptr;
  if (!f)
    winrt::throw_hresult(E_NOINTERFACE);
  return f;
}

constexpr WCHAR kWindowClass[] = L"Windhawk_" WH_MOD_ID;
constexpr WCHAR kDockClass[] = L"WindhawkDock_" WH_MOD_ID;
constexpr WCHAR kPreviewClass[] = L"WindhawkPreview_" WH_MOD_ID;
constexpr WCHAR kPowerClass[] = L"WindhawkPower_" WH_MOD_ID;
constexpr UINT kAppBarMessage = WM_APP;
constexpr UINT kUpdateOverWindowsMessage = WM_APP + 1;
constexpr UINT kSyncDockMessage = WM_APP + 2;
constexpr UINT kFrameMessage = WM_APP + 3;

constexpr UINT_PTR kReapplyTimer = 1;
constexpr UINT_PTR kPollTimer = 3;
constexpr UINT_PTR kMaximizedCheckTimer = 6;
constexpr UINT_PTR kFrameFallbackTimer = 10;
constexpr UINT_PTR kHoverPreviewTimer = 11;
constexpr UINT_PTR kHoverDismissTimer = 12;
constexpr UINT_PTR kPreviewWatchTimer = 13;
constexpr UINT_PTR kStartDockTimer = 14;
constexpr UINT_PTR kIconRetryTimer = 15;
constexpr UINT_PTR kPowerWatchTimer = 16;

constexpr UINT kHoverPreviewDelayMs = 320;
constexpr UINT kHoverSwitchDelayMs = 120;
constexpr UINT kHoverDismissDelayMs = 220;
constexpr UINT kPreviewWatchMs = 50;

std::atomic<HWND> g_modWindow = nullptr;
std::atomic<bool> g_dockStarted = false;

LRESULT CALLBACK ModWindowProc(HWND hWnd, UINT msg, WPARAM wParam,
                               LPARAM lParam);
LRESULT CALLBACK DockWindowProc(HWND hWnd, UINT msg, WPARAM wParam,
                                LPARAM lParam);
LRESULT CALLBACK PreviewWindowProc(HWND hWnd, UINT msg, WPARAM wParam,
                                   LPARAM lParam);
LRESULT CALLBACK PowerWindowProc(HWND hWnd, UINT msg, WPARAM wParam,
                                 LPARAM lParam);

bool RegisterWindowClasses() {
  static bool registered = [] {
    WNDCLASSW wc{};
    wc.lpfnWndProc = ModWindowProc;
    wc.hInstance = ModuleInstance();
    wc.lpszClassName = kWindowClass;
    if (!RegisterClassW(&wc))
      return false;

    WNDCLASSEXW dwc{sizeof(dwc)};
    dwc.lpfnWndProc = DockWindowProc;
    dwc.hInstance = ModuleInstance();
    dwc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    dwc.lpszClassName = kDockClass;
    if (!RegisterClassExW(&dwc))
      return false;

    WNDCLASSEXW pwc{sizeof(pwc)};
    pwc.lpfnWndProc = PreviewWindowProc;
    pwc.hInstance = ModuleInstance();
    pwc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    pwc.lpszClassName = kPreviewClass;
    if (!RegisterClassExW(&pwc))
      return false;

    WNDCLASSEXW powc{sizeof(powc)};
    powc.lpfnWndProc = PowerWindowProc;
    powc.hInstance = ModuleInstance();
    powc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    powc.lpszClassName = kPowerClass;
    return RegisterClassExW(&powc) != 0;
  }();
  return registered;
}

HWND EnsureModWindow() {
  if (!g_modWindow && !g_unloading && RegisterWindowClasses()) {
    g_modWindow =
        CreateWindowExW(0, kWindowClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                        nullptr, ModuleInstance(), nullptr);
  }
  return g_modWindow;
}

// =============================================================================
// COLORS, SQUIRCLE GEOMETRY & DIRECT2D
// =============================================================================

constexpr float kEdgeHighlight = 0.7f;
constexpr float kEdgeShadow = 0.7f;
constexpr float kDividerOpacity = 0.75f;
constexpr float kEdgeHighlightOpacity = 0.5f;
constexpr float kEdgeMinOpacity = 0.20f;
constexpr float kEdgeMaxOpacity = 0.65f;
constexpr int kEdgeMaxOpacityAt = 30;
constexpr int kGlowSteps = 10;
constexpr float kGlowFalloff = 4.5f;
constexpr float kMarkDarkLightness = 0.05f;
constexpr float kMarkLightLightness = 0.9f;
constexpr uint8_t kMarkAlphaOnLight = 200;
constexpr uint8_t kMarkAlphaOnDark = 125;
constexpr uint8_t kStandardEdgeAlphaOnLight = 135;

bool IsLightColor(uint8_t r, uint8_t g, uint8_t b) {
  return 0.299f * r + 0.587f * g + 0.114f * b > 140;
}

float Lightness(Color color) {
  int mx = std::max({color.R, color.G, color.B});
  int mn = std::min({color.R, color.G, color.B});
  return (mx + mn) / 510.0f;
}

Color ShiftLightness(Color color, float delta) {
  float r = color.R / 255.0f, g = color.G / 255.0f, b = color.B / 255.0f;
  float mx = std::max({r, g, b}), mn = std::min({r, g, b});
  float l = (mx + mn) / 2, h = 0, s = 0;
  if (mx != mn) {
    float d = mx - mn;
    s = l > 0.5f ? d / (2 - mx - mn) : d / (mx + mn);
    if (mx == r)
      h = (g - b) / d + (g < b ? 6 : 0);
    else if (mx == g)
      h = (b - r) / d + 2;
    else
      h = (r - g) / d + 4;
    h /= 6;
  }
  l = std::clamp(l + delta, 0.0f, 1.0f);
  auto channel = [](float p, float q, float t) {
    if (t < 0)
      t += 1;
    if (t > 1)
      t -= 1;
    if (t < 1.0f / 6)
      return p + (q - p) * 6 * t;
    if (t < 1.0f / 2)
      return q;
    if (t < 2.0f / 3)
      return p + (q - p) * (2.0f / 3 - t) * 6;
    return p;
  };
  if (s == 0) {
    r = g = b = l;
  } else {
    float q = l < 0.5f ? l * (1 + s) : l + s - l * s;
    float p = 2 * l - q;
    r = channel(p, q, h + 1.0f / 3);
    g = channel(p, q, h);
    b = channel(p, q, h - 1.0f / 3);
  }
  auto byte = [](float v) {
    return (uint8_t)std::lround(std::clamp(v, 0.0f, 1.0f) * 255);
  };
  return {color.A, byte(r), byte(g), byte(b)};
}

Color GlowColor(Color fill, float strength) {
  Color glow = ShiftLightness(fill, (1 - Lightness(fill)) * kEdgeHighlight);
  glow.A = (uint8_t)std::min(255L, std::lround(fill.A * strength));
  return glow;
}

std::array<std::pair<float, float>, kGlowSteps * 2> GlowStops(float reach) {
  std::array<std::pair<float, float>, kGlowSteps * 2> stops;
  float end = std::exp(-kGlowFalloff);
  for (int i = 0; i < kGlowSteps; i++) {
    float t = i / (kGlowSteps - 1.0f);
    float strength = (std::exp(-kGlowFalloff * t * t) - end) / (1 - end);
    stops[i] = {reach * t, strength};
    stops[kGlowSteps * 2 - 1 - i] = {1 - reach * t, strength};
  }
  return stops;
}

bool ReadSystemAppsLightTheme() {
  DWORD val = 0, sz = sizeof(val);
  if (RegGetValueW(
          HKEY_CURRENT_USER,
          L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
          L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &val,
          &sz) == ERROR_SUCCESS) {
    return val != 0;
  }
  return false;
}

bool g_systemAppsLight = false;

void RefreshSystemAppsLightTheme() {
  g_systemAppsLight = ReadSystemAppsLightTheme();
}

bool SystemAppsLightTheme() { return g_systemAppsLight; }

Color LookFill(Look const &look, bool systemLight, bool &light) {
  uint8_t alpha = (uint8_t)(look.opacity * 255 / 100);
  light = look.background == Background::Light;
  if (look.background == Background::System ||
      look.background == Background::None) {
    light = systemLight;
  }
  if (look.background == Background::Custom) {
    auto [r, g, b] = look.color;
    light = IsLightColor(r, g, b);
    return Color{alpha, r, g, b};
  }
  return light ? Color{alpha, 0xCC, 0xCC, 0xCC}
               : Color{alpha, 0x33, 0x33, 0x33};
}

Color MarkColor(Color fill, bool light) {
  Color mark =
      ShiftLightness(fill, (light ? kMarkDarkLightness : kMarkLightLightness) -
                               Lightness(fill));
  mark.A = light ? kMarkAlphaOnLight : kMarkAlphaOnDark;
  return mark;
}

constexpr float kCornerReach = 1.52866f;
constexpr float kCorner[16][2] = {
    {kCornerReach, 0},    {1.08849f, 0},        {0.86841f, 0},
    {0.66993f, 0.06550f}, {0.66993f, 0.06550f}, {0.63149f, 0.07491f},
    {0.63149f, 0.07491f}, {0.37282f, 0.16906f}, {0.16906f, 0.37282f},
    {0.07491f, 0.63149f}, {0.07491f, 0.63149f}, {0.06550f, 0.66993f},
    {0.06550f, 0.66993f}, {0, 0.86841f},        {0, 1.08849f},
    {0, kCornerReach},
};

float SquircleRadius(float w, float h, float r) {
  return std::clamp(std::min(w, h) / 2.0f / kCornerReach, 0.0f, r);
}

std::vector<wf::Point> Squircle(float x, float y, float w, float h, float rx,
                                float ry) {
  struct Corner {
    float x, y, inX, inY, outX, outY;
  };
  Corner corners[] = {{x + w, y, -1, 0, 0, 1},
                      {x + w, y + h, 0, -1, -1, 0},
                      {x, y + h, 1, 0, 0, -1},
                      {x, y, 0, 1, 1, 0}};
  std::vector<wf::Point> points;
  for (auto &c : corners) {
    for (int i = 0; i < 16; i++) {
      auto [in, out] = kCorner[i];
      wf::Point point{c.x + (in * c.inX + out * c.outX) * rx,
                      c.y + (in * c.inY + out * c.outY) * ry};
      if (i == 0 && !points.empty())
        points.insert(points.end(), {points.back(), point});
      points.push_back(point);
    }
  }
  return points;
}

[[clang::no_destroy]] winrt::com_ptr<ID2D1Factory> g_d2dFactory;

ID2D1Factory *EnsureD2DFactory() {
  if (!g_d2dFactory) {
    winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED,
                                           __uuidof(ID2D1Factory), nullptr,
                                           g_d2dFactory.put_void()));
  }
  return g_d2dFactory.get();
}

winrt::com_ptr<ID2D1PathGeometry>
SquircleD2D(ID2D1Factory *factory, std::vector<wf::Point> const &points) {
  winrt::com_ptr<ID2D1PathGeometry> path;
  winrt::check_hresult(factory->CreatePathGeometry(path.put()));
  winrt::com_ptr<ID2D1GeometrySink> sink;
  winrt::check_hresult(path->Open(sink.put()));
  auto at = [&](size_t i) { return D2D1_POINT_2F{points[i].X, points[i].Y}; };
  sink->BeginFigure(at(0), D2D1_FIGURE_BEGIN_FILLED);
  for (size_t i = 1; i + 2 < points.size(); i += 3)
    sink->AddBezier({at(i), at(i + 1), at(i + 2)});
  sink->EndFigure(D2D1_FIGURE_END_CLOSED);
  winrt::check_hresult(sink->Close());
  return path;
}

winrt::com_ptr<ID2D1GeometryGroup>
SquircleRingD2D(ID2D1Factory *factory, std::vector<wf::Point> const &outerPts,
                std::vector<wf::Point> const &innerPts) {
  auto outer = SquircleD2D(factory, outerPts);
  auto inner = SquircleD2D(factory, innerPts);
  ID2D1Geometry *arr[2] = {outer.get(), inner.get()};
  winrt::com_ptr<ID2D1GeometryGroup> group;
  winrt::check_hresult(factory->CreateGeometryGroup(D2D1_FILL_MODE_ALTERNATE,
                                                    arr, 2, group.put()));
  return group;
}

D2D1_COLOR_F D2DColor(Color c) {
  return D2D1::ColorF(c.R / 255.0f, c.G / 255.0f, c.B / 255.0f, c.A / 255.0f);
}

// =============================================================================
// PIXEL IMAGES, SQUIRCLE TILES & ICON EXTRACTION
// =============================================================================

struct PixelImage {
  int width = 0;
  int height = 0;
  std::vector<BYTE> pixels; // premultiplied BGRA
  explicit operator bool() const {
    return width > 0 && height > 0 && !pixels.empty();
  }
};

PixelImage PixelsFromHBitmap(HBITMAP bitmap) {
  PixelImage out;
  if (!bitmap)
    return out;
  BITMAP bm{};
  if (!GetObject(bitmap, sizeof(bm), &bm) || bm.bmWidth <= 0 ||
      bm.bmHeight <= 0)
    return out;
  BITMAPINFO bi{};
  bi.bmiHeader = {
      sizeof(BITMAPINFOHEADER), bm.bmWidth, -bm.bmHeight, 1, 32, BI_RGB};
  std::vector<BYTE> pixels((size_t)bm.bmWidth * bm.bmHeight * 4);
  HDC dc = GetDC(nullptr);
  int rows =
      GetDIBits(dc, bitmap, 0, bm.bmHeight, pixels.data(), &bi, DIB_RGB_COLORS);
  ReleaseDC(nullptr, dc);
  if (rows != bm.bmHeight)
    return out;

  bool anyAlpha = false, straight = false;
  for (size_t i = 0; i < pixels.size(); i += 4) {
    BYTE a = pixels[i + 3];
    anyAlpha |= a != 0;
    straight |= pixels[i] > a || pixels[i + 1] > a || pixels[i + 2] > a;
  }
  for (size_t i = 0; i < pixels.size(); i += 4) {
    if (!anyAlpha) {
      pixels[i + 3] = 255;
    } else if (straight) {
      BYTE a = pixels[i + 3];
      for (int c = 0; c < 3; c++)
        pixels[i + c] = (BYTE)(pixels[i + c] * a / 255);
    }
  }
  out = {bm.bmWidth, bm.bmHeight, std::move(pixels)};
  return out;
}

PixelImage PixelsFromHIcon(HICON icon) {
  PixelImage out;
  if (!icon)
    return out;
  ICONINFO ii{};
  if (!GetIconInfo(icon, &ii))
    return out;
  if (ii.hbmColor) {
    out = PixelsFromHBitmap(ii.hbmColor);
  } else if (ii.hbmMask) {
    BITMAP bm{};
    if (GetObject(ii.hbmMask, sizeof(bm), &bm) && bm.bmWidth > 0 &&
        bm.bmHeight >= 2) {
      int h = bm.bmHeight / 2;
      HDC screen = GetDC(nullptr);
      HDC mem = CreateCompatibleDC(screen);
      BITMAPINFO bi{};
      bi.bmiHeader = {sizeof(BITMAPINFOHEADER), bm.bmWidth, -h, 1, 32, BI_RGB};
      void *bits = nullptr;
      HBITMAP dib =
          CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
      if (dib && bits) {
        HGDIOBJ old = SelectObject(mem, dib);
        DrawIconEx(mem, 0, 0, icon, bm.bmWidth, h, 0, nullptr, DI_NORMAL);
        SelectObject(mem, old);
        out.width = bm.bmWidth;
        out.height = h;
        out.pixels.assign((BYTE *)bits,
                          (BYTE *)bits + (size_t)bm.bmWidth * h * 4);
        for (size_t i = 0; i < out.pixels.size(); i += 4) {
          BYTE a = out.pixels[i + 3];
          for (int c = 0; c < 3; c++)
            out.pixels[i + c] = (BYTE)(out.pixels[i + c] * a / 255);
        }
      }
      if (dib)
        DeleteObject(dib);
      DeleteDC(mem);
      ReleaseDC(nullptr, screen);
    }
  }
  if (ii.hbmColor)
    DeleteObject(ii.hbmColor);
  if (ii.hbmMask)
    DeleteObject(ii.hbmMask);
  return out;
}

// ---- GDI+ & Squircle Tile Generator ----
constexpr int kAlphaShown = 64;
constexpr int kAlphaSolid = 224;
constexpr float kTileMinCoverage = 0.84f;
constexpr float kTileMinAspect = 0.9f;
constexpr float kTileFlatFrom = 0.25f;
constexpr float kTileFlatShare = 0.9f;
constexpr float kTileEdgeDepth = 0.03f;
constexpr float kTileTrim = 0.015f;
constexpr float kShapeSize = 0.72f;
constexpr float kLongShapeSize = 0.8f;
constexpr float kDarkTileFrom = 0.55f;
constexpr float kPreferLightDarkFrom = 0.75f;
constexpr float kPreferDarkLightUpTo = 0.35f;
constexpr float kTileCorner = 0.225f;
constexpr float kTileShadowBlur = 0.012f;
constexpr float kTileShadowDrop = 0.01f;
constexpr float kTileShadowOpacity = 0.3f;
constexpr std::array<Color, 2> kLightTile{
    {{255, 0xFF, 0xFF, 0xFF}, {255, 0xE9, 0xE9, 0xEE}}};
constexpr std::array<Color, 2> kDarkTile{
    {{255, 0x4A, 0x4A, 0x4E}, {255, 0x1F, 0x1F, 0x22}}};
constexpr float kCustomTileShade = 0.08f;

ULONG_PTR g_gdiplus = 0;

bool EnsureGdiplus() {
  Gdiplus::GdiplusStartupInput input;
  if (!g_gdiplus &&
      Gdiplus::GdiplusStartup(&g_gdiplus, &input, nullptr) != Gdiplus::Ok) {
    g_gdiplus = 0;
  }
  return g_gdiplus != 0;
}

void ShutdownGdiplus() {
  if (g_gdiplus)
    Gdiplus::GdiplusShutdown(g_gdiplus);
  g_gdiplus = 0;
}

Gdiplus::Color GdiColor(Color c) { return Gdiplus::Color(c.A, c.R, c.G, c.B); }

void BlurAlpha(std::vector<float> &v, int w, int h, float sigma) {
  int r = (int)std::lround((std::sqrt(4 * sigma * sigma + 1) - 1) / 2);
  if (r < 1)
    return;
  std::vector<float> tmp(v.size());
  auto pass = [r](float const *src, float *dst, int lines, int length, int step,
                  int lineStep) {
    for (int line = 0; line < lines; line++) {
      float const *s = src + (size_t)line * lineStep;
      float *d = dst + (size_t)line * lineStep;
      float sum = 0;
      for (int k = -r; k <= r; k++)
        sum += s[std::clamp(k, 0, length - 1) * step];
      for (int i = 0; i < length; i++) {
        d[i * step] = sum / (2 * r + 1);
        sum += s[std::min(i + r + 1, length - 1) * step] -
               s[std::max(i - r, 0) * step];
      }
    }
  };
  for (int i = 0; i < 3; i++) {
    pass(v.data(), tmp.data(), h, w, 1, w);
    pass(tmp.data(), v.data(), w, h, w, 1);
  }
}

std::array<Color, 2> TileColors(float outline) {
  switch (g_settings.tileColor) {
  case TileColor::AlwaysLight:
    return kLightTile;
  case TileColor::AlwaysDark:
    return kDarkTile;
  case TileColor::PreferLight:
    return outline >= kPreferLightDarkFrom ? kDarkTile : kLightTile;
  case TileColor::PreferDark:
    return outline > kPreferDarkLightUpTo ? kDarkTile : kLightTile;
  case TileColor::Custom: {
    auto [r, g, b] = g_settings.tileCustomColor;
    Color top{255, r, g, b};
    return {top, ShiftLightness(top, -kCustomTileShade)};
  }
  case TileColor::Auto:
    break;
  }
  return outline >= kDarkTileFrom ? kDarkTile : kLightTile;
}

PixelImage FinishMacTile(Gdiplus::Bitmap &face, int t, bool circleMask = false,
                         Gdiplus::Color rimTop = Gdiplus::Color(0, 0, 0, 0),
                         Gdiplus::Color rimBottom = Gdiplus::Color(0, 0, 0, 0),
                         float rimWidth = 0.0f) {
  namespace gp = Gdiplus;
  int size = (int)std::ceil(t * kMacIconScale);
  float o = (size - t) / 2.0f;

  gp::GraphicsPath path;
  if (circleMask) {
    float inset = t * 0.03f;
    path.AddEllipse(o + inset, o + inset, t - 2.0f * inset, t - 2.0f * inset);
  } else {
    std::vector<gp::PointF> points;
    for (auto &p : Squircle(o, o, (float)t, (float)t, kTileCorner * t,
                           kTileCorner * t)) {
      points.push_back({p.X, p.Y});
    }
    path.AddBeziers(points.data(), (INT)points.size());
    path.CloseFigure();
  }

  PixelImage out{size, size, std::vector<BYTE>((size_t)size * size * 4)};
  {
    gp::Bitmap mask(size, size, size * 4, PixelFormat32bppPARGB,
                    out.pixels.data());
    gp::Graphics g(&mask);
    g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
    gp::SolidBrush black(gp::Color(255, 0, 0, 0));
    g.FillPath(&black, &path);
  }
  std::vector<float> shadow((size_t)size * size);
  for (size_t i = 0; i < shadow.size(); i++)
    shadow[i] = out.pixels[i * 4 + 3] / 255.0f;
  BlurAlpha(shadow, size, size, kTileShadowBlur * t);
  int drop = (int)std::lround(kTileShadowDrop * t);
  for (int y = 0; y < size; y++) {
    for (int x = 0; x < size; x++) {
      float a = y >= drop ? shadow[(size_t)(y - drop) * size + x] : 0;
      BYTE *p = &out.pixels[((size_t)y * size + x) * 4];
      p[0] = p[1] = p[2] = 0;
      p[3] = (BYTE)std::lround(a * kTileShadowOpacity * 255);
    }
  }
  {
    gp::Bitmap canvas(size, size, size * 4, PixelFormat32bppPARGB,
                      out.pixels.data());
    gp::Graphics g(&canvas);
    g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
    gp::TextureBrush brush(&face);
    brush.TranslateTransform(o, o);
    g.FillPath(&brush, &path);
    if (rimWidth > 0.0f) {
      g.SetClip(&path);
      gp::LinearGradientBrush rimGrad(
          gp::PointF(0.0f, o - 1.0f), gp::PointF(0.0f, o + (gp::REAL)t + 1.0f),
          rimTop, rimBottom);
      gp::Pen rimPen(&rimGrad, rimWidth * 2.0f);
      g.DrawPath(&rimPen, &path);
    }
  }
  return out;
}

PixelImage MakeSquircleIcon(PixelImage src, int targetPx) {
  namespace gp = Gdiplus;
  if (!src || !EnsureGdiplus())
    return {};
  int w = src.width, h = src.height;
  auto &source = src.pixels;

  int x0 = w, y0 = h, x1 = -1, y1 = -1;
  int sx0 = w, sy0 = h, sx1 = -1, sy1 = -1;
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      BYTE alpha = source[((size_t)y * w + x) * 4 + 3];
      if (alpha < kAlphaShown)
        continue;
      x0 = std::min(x0, x), x1 = std::max(x1, x);
      y0 = std::min(y0, y), y1 = std::max(y1, y);
      if (alpha < kAlphaSolid)
        continue;
      sx0 = std::min(sx0, x), sx1 = std::max(sx1, x);
      sy0 = std::min(sy0, y), sy1 = std::max(sy1, y);
    }
  }
  if (x1 < 0)
    return {};

  auto shown = [&](int x, int y) {
    return x >= 0 && y >= 0 && x < w && y < h &&
           source[((size_t)y * w + x) * 4 + 3] >= kAlphaShown;
  };
  int bw = x1 - x0 + 1, bh = y1 - y0 + 1, solid = 0;
  double weight = 0, lightness = 0;
  for (int y = y0; y <= y1; y++) {
    for (int x = x0; x <= x1; x++) {
      BYTE const *p = &source[((size_t)y * w + x) * 4];
      if (p[3] >= kAlphaSolid)
        solid++;
      if (!shown(x, y) || (shown(x - 1, y) && shown(x + 1, y) &&
                           shown(x, y - 1) && shown(x, y + 1))) {
        continue;
      }
      lightness += (0.299 * p[2] + 0.587 * p[1] + 0.114 * p[0]) / 255.0;
      weight += p[3] / 255.0;
    }
  }
  float aspect = (float)std::min(bw, bh) / std::max(bw, bh);
  int depth = std::max(1, (int)std::round(std::max(bw, bh) * kTileEdgeDepth));
  auto flat = [&](bool vertical, bool end) {
    int length = vertical ? sy1 - sy0 + 1 : sx1 - sx0 + 1;
    int from = (int)(length * kTileFlatFrom), to = length - from, found = 0;
    for (int i = from; i < to; i++) {
      for (int d = 0; d < depth; d++) {
        int x = vertical ? (end ? sx1 - d : sx0 + d) : sx0 + i;
        int y = vertical ? sy0 + i : (end ? sy1 - d : sy0 + d);
        if (source[((size_t)y * w + x) * 4 + 3] >= kAlphaSolid) {
          found++;
          break;
        }
      }
    }
    return found >= kTileFlatShare * (to - from);
  };
  bool tile = aspect >= kTileMinAspect && solid >= kTileMinCoverage * bw * bh &&
              sx1 >= 0 && flat(false, false) && flat(false, true) &&
              flat(true, false) && flat(true, true);
  float outline = weight > 0 ? (float)(lightness / weight) : 0;

  int t = std::max({w, h, targetPx});
  gp::Bitmap icon(w, h, w * 4, PixelFormat32bppPARGB, source.data());
  gp::Bitmap face(t, t, PixelFormat32bppPARGB);
  {
    gp::Graphics g(&face);
    g.SetInterpolationMode(gp::InterpolationModeHighQualityBicubic);
    g.SetPixelOffsetMode(gp::PixelOffsetModeHalf);
    gp::ImageAttributes edges;
    edges.SetWrapMode(gp::WrapModeTileFlipXY);
    if (tile) {
      float trim = std::max(bw, bh) * kTileTrim;
      g.DrawImage(&icon, gp::RectF(0, 0, (gp::REAL)t, (gp::REAL)t), x0 + trim,
                  y0 + trim, bw - 2 * trim, bh - 2 * trim, gp::UnitPixel,
                  &edges);
    } else {
      auto colors = TileColors(outline);
      gp::LinearGradientBrush back(gp::PointF(0, -1),
                                   gp::PointF(0, (gp::REAL)t + 1),
                                   GdiColor(colors[0]), GdiColor(colors[1]));
      g.FillRectangle(&back, 0, 0, t, t);
      float k = t * (aspect >= 0.85f ? kShapeSize : kLongShapeSize) /
                std::max(bw, bh);
      gp::RectF at((t - bw * k) / 2, (t - bh * k) / 2, bw * k, bh * k);
      g.DrawImage(&icon, at, (gp::REAL)x0, (gp::REAL)y0, (gp::REAL)bw,
                  (gp::REAL)bh, gp::UnitPixel, &edges);
    }
  }

  return FinishMacTile(face, t);
}

bool IsLocalPath(std::wstring const &path) {
  if (path.size() < 3 || !iswalpha(path[0]) || path[1] != L':' ||
      path[2] != L'\\') {
    return false;
  }
  WCHAR root[] = {path[0], L':', L'\\', L'\0'};
  UINT type = GetDriveTypeW(root);
  return type == DRIVE_FIXED || type == DRIVE_REMOVABLE ||
         type == DRIVE_RAMDISK;
}

PixelImage ShellIconPixels(std::wstring const &name, int px) {
  winrt::com_ptr<IShellItemImageFactory> factory;
  if (FAILED(SHCreateItemFromParsingName(name.c_str(), nullptr,
                                         __uuidof(IShellItemImageFactory),
                                         factory.put_void()))) {
    return {};
  }
  HBITMAP bmp = nullptr;
  if (FAILED(factory->GetImage(
          {px, px}, (SIIGBF)(SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK), &bmp)) ||
      !bmp) {
    return {};
  }
  PixelImage out = PixelsFromHBitmap(bmp);
  DeleteObject(bmp);
  return out;
}

PixelImage ShellIdListIconPixels(PCIDLIST_ABSOLUTE pidl, int px) {
  if (!pidl)
    return {};
  winrt::com_ptr<IShellItemImageFactory> factory;
  if (FAILED(SHCreateItemFromIDList(pidl, __uuidof(IShellItemImageFactory),
                                    factory.put_void()))) {
    return {};
  }
  HBITMAP bmp = nullptr;
  if (FAILED(factory->GetImage(
          {px, px}, (SIIGBF)(SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK), &bmp)) ||
      !bmp) {
    return {};
  }
  PixelImage out = PixelsFromHBitmap(bmp);
  DeleteObject(bmp);
  return out;
}

PixelImage AppIdIconPixels(std::wstring const &appId, int px) {
  if (appId.empty())
    return {};
  std::wstring path;
  if (appId.size() > 38 && appId[0] == L'{' && appId[37] == L'}') {
    GUID folder;
    PWSTR folderPath = nullptr;
    if (SUCCEEDED(CLSIDFromString(appId.substr(0, 38).c_str(), &folder)) &&
        SUCCEEDED(SHGetKnownFolderPath(folder, KF_FLAG_DONT_VERIFY, nullptr,
                                       &folderPath))) {
      path = folderPath + appId.substr(38);
    }
    CoTaskMemFree(folderPath);
  } else if (appId.find(L":\\") != std::wstring::npos ||
             appId.rfind(L"\\\\", 0) == 0) {
    path = appId;
  }
  if (!path.empty() && !IsLocalPath(path))
    return {};
  PixelImage pxImg = ShellIconPixels(L"shell:AppsFolder\\" + appId, px);
  if (!pxImg && !path.empty())
    pxImg = ShellIconPixels(path, px);
  return pxImg;
}

std::wstring ProcessExePathForWindow(HWND hwnd) {
  DWORD pid = 0;
  GetWindowThreadProcessId(hwnd, &pid);
  if (!pid)
    return {};
  HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
  if (!proc)
    return {};
  WCHAR exe[MAX_PATH];
  DWORD len = ARRAYSIZE(exe);
  bool ok = QueryFullProcessImageNameW(proc, 0, exe, &len);
  CloseHandle(proc);
  return ok ? std::wstring(exe, len) : std::wstring{};
}

bool EndsWithNoCase(std::wstring const &s, std::wstring_view suffix) {
  return s.size() >= suffix.size() &&
         !_wcsicmp(s.c_str() + s.size() - suffix.size(), suffix.data());
}

PixelImage WindowIconPixels(HWND hwnd, int px) {
  if (!hwnd || !IsWindow(hwnd))
    return {};
  HWND target = hwnd;
  std::wstring exe = ProcessExePathForWindow(hwnd);
  if (EndsWithNoCase(exe, L"\\ApplicationFrameHost.exe")) {
    if (HWND core = FindWindowExW(hwnd, nullptr,
                                  L"Windows.UI.Core.CoreWindow", nullptr)) {
      target = core;
      std::wstring coreExe = ProcessExePathForWindow(core);
      if (!coreExe.empty())
        exe = std::move(coreExe);
    }
  }
  if (!exe.empty() && IsLocalPath(exe) &&
      !EndsWithNoCase(exe, L"\\ApplicationFrameHost.exe")) {
    if (auto img = ShellIconPixels(exe, px))
      return img;
    SHFILEINFOW sfi{};
    if (SHGetFileInfoW(exe.c_str(), 0, &sfi, sizeof(sfi),
                       SHGFI_ICON | SHGFI_LARGEICON) &&
        sfi.hIcon) {
      auto img = PixelsFromHIcon(sfi.hIcon);
      DestroyIcon(sfi.hIcon);
      if (img)
        return img;
    }
  }
  for (HWND w : {target, hwnd}) {
    if (!w)
      continue;
    for (WPARAM kind : {ICON_BIG, ICON_SMALL2, ICON_SMALL}) {
      HICON icon = nullptr;
      SendMessageTimeoutW(w, WM_GETICON, kind, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK,
                          30, (PDWORD_PTR)&icon);
      if (icon) {
        if (auto img = PixelsFromHIcon(icon))
          return img;
      }
    }
    for (int idx : {GCLP_HICON, GCLP_HICONSM}) {
      if (HICON icon = (HICON)GetClassLongPtrW(w, idx)) {
        if (auto img = PixelsFromHIcon(icon))
          return img;
      }
    }
  }
  return {};
}

// =============================================================================
// FLOATING TOOLTIP LABEL WINDOW
// =============================================================================

constexpr float kLabelHeight = 30;
constexpr float kLabelPadX = 11;
constexpr float kLabelFontSize = 14;
constexpr float kLabelGlowReach = 0.3f;
constexpr float kLabelGlowStrength = 0.24f;
constexpr float kLabelArrow = 7.5f;
constexpr float kLabelArrowHalf = 8.5f;
constexpr float kLabelArrowTip = 2;
constexpr float kLabelArrowBase = 4.5f;
constexpr float kLabelGap = 6;
constexpr float kLabelDockGap = 3;
constexpr Color kLabelInkOnLight{255, 0x0A, 0x0A, 0x0A};
constexpr Color kLabelInkOnDark{255, 0xF5, 0xF5, 0xF5};

struct Label {
  HWND hwnd = nullptr;
  std::wstring text;
  RECT rect{};
  bool shown = false;
};

Label g_label;
bool g_labelSuppressed = false;

void HideLabel() {
  if (g_label.shown && g_label.hwnd)
    ShowWindow(g_label.hwnd, SW_HIDE);
  g_label.shown = false;
}

void SuppressLabel() {
  g_labelSuppressed = true;
  HideLabel();
}

HWND EnsureLabelWindow() {
  if (g_label.hwnd)
    return g_label.hwnd;
  if (!EnsureGdiplus() || !RegisterWindowClasses())
    return nullptr;
  g_label.hwnd =
      CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
                          WS_EX_NOACTIVATE | WS_EX_TOPMOST,
                      kWindowClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                      ModuleInstance(), nullptr);
  return g_label.hwnd;
}

void DestroyLabel() {
  if (g_label.hwnd)
    DestroyWindow(g_label.hwnd);
  g_label = {};
}

void LabelShape(Gdiplus::GraphicsPath &path, float w, float h, float scale) {
  using Gdiplus::PointF;
  float i = 0.5f, d = h - 2 * i, b = h - i;
  float cx = w / 2, tipRound = kLabelArrowTip * scale,
        baseRound = kLabelArrowBase * scale;
  PointF right{cx + kLabelArrowHalf * scale, b},
      tip{cx, b + kLabelArrow * scale};
  PointF left{cx - kLabelArrowHalf * scale, b};

  auto toward = [](PointF from, PointF to, float distance) {
    float dx = to.X - from.X, dy = to.Y - from.Y, length = std::hypot(dx, dy);
    return PointF{from.X + dx / length * distance,
                  from.Y + dy / length * distance};
  };
  auto corner = [&path](PointF a, PointF c, PointF b) {
    path.AddBezier(
        a, PointF{a.X + (c.X - a.X) * 2 / 3, a.Y + (c.Y - a.Y) * 2 / 3},
        PointF{b.X + (c.X - b.X) * 2 / 3, b.Y + (c.Y - b.Y) * 2 / 3}, b);
  };

  path.AddArc(i, i, d, d, 180, 90);
  path.AddArc(w - i - d, i, d, d, 270, 90);
  path.AddArc(w - i - d, i, d, d, 0, 90);
  corner(PointF{right.X + baseRound, b}, right, toward(right, tip, baseRound));
  corner(toward(tip, right, tipRound), tip, toward(tip, left, tipRound));
  corner(toward(left, tip, baseRound), left, PointF{left.X - baseRound, b});
  path.AddArc(i, i, d, d, 90, 90);
  path.CloseFigure();
}

struct LabelFont {
  Gdiplus::FontFamily family{L"Segoe UI"};
  Gdiplus::Font font;
  Gdiplus::StringFormat format;

  explicit LabelFont(float scale)
      : font(&family, kLabelFontSize * scale, Gdiplus::FontStyleRegular,
             Gdiplus::UnitPixel) {
    format.SetAlignment(Gdiplus::StringAlignmentCenter);
    format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
  }
};

float LabelTextWidth(std::wstring const &text, float scale) {
  static std::wstring measuredText;
  static float measuredScale = 0, measuredWidth = 0;
  if (text == measuredText && scale == measuredScale)
    return measuredWidth;
  namespace gp = Gdiplus;
  LabelFont label(scale);
  gp::RectF bounds;
  gp::Bitmap probe(1, 1, PixelFormat32bppPARGB);
  gp::Graphics g(&probe);
  g.SetTextRenderingHint(gp::TextRenderingHintAntiAliasGridFit);
  g.MeasureString(text.c_str(), (INT)text.size(), &label.font, gp::PointF(0, 0),
                  &label.format, &bounds);
  measuredText = text;
  measuredScale = scale;
  measuredWidth = bounds.Width;
  return measuredWidth;
}

void DrawLabel(std::wstring const &text, POINT tip, float scale) {
  if (text.empty() || !EnsureLabelWindow())
    return HideLabel();
  namespace gp = Gdiplus;
  int h = (int)std::round(kLabelHeight * scale);
  float minWidth = h + 2 * (kLabelArrowHalf + kLabelArrowBase) * scale;
  int w = (int)std::ceil(
      std::max(LabelTextWidth(text, scale) + 2 * kLabelPadX * scale, minWidth));
  int height = h + (int)std::ceil(kLabelArrow * scale) + 1;
  RECT rect{tip.x - w / 2, tip.y - height, tip.x - w / 2 + w, tip.y};
  if (g_label.shown && text == g_label.text && EqualRect(&rect, &g_label.rect))
    return;

  LabelFont label(scale);
  BITMAPINFO bi{};
  bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -height, 1, 32, BI_RGB};
  void *bits = nullptr;
  HDC screen = GetDC(nullptr);
  HDC dc = CreateCompatibleDC(screen);
  if (HBITMAP bmp =
          CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0)) {
    {
      gp::Bitmap canvas(w, height, w * 4, PixelFormat32bppPARGB, (BYTE *)bits);
      gp::Graphics g(&canvas);
      g.Clear(gp::Color(0, 0, 0, 0));
      g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
      gp::GraphicsPath path;
      LabelShape(path, (float)w, (float)h, scale);
      auto [r, gr, b] = g_settings.tooltipColor;
      Color fillColor{255, r, gr, b};
      gp::SolidBrush fill(GdiColor(fillColor));
      g.FillPath(&fill, &path);

      Color glow = GlowColor(fillColor, kLabelGlowStrength);
      gp::Color colors[kGlowSteps * 2];
      gp::REAL positions[kGlowSteps * 2];
      int i = 0;
      for (auto [offset, strength] : GlowStops(kLabelGlowReach)) {
        Color color = glow;
        color.A = (uint8_t)std::lround(glow.A * strength);
        colors[i] = GdiColor(color);
        positions[i++] = offset;
      }
      gp::LinearGradientBrush glowBrush(gp::PointF(0, 0),
                                        gp::PointF(0, (gp::REAL)h),
                                        GdiColor(glow), GdiColor(glow));
      glowBrush.SetInterpolationColors(colors, positions, kGlowSteps * 2);
      glowBrush.SetWrapMode(gp::WrapModeTileFlipY);
      g.FillPath(&glowBrush, &path);

      Color ink = IsLightColor(r, gr, b) ? kLabelInkOnLight : kLabelInkOnDark;
      gp::SolidBrush inkBrush(GdiColor(ink));
      g.SetTextRenderingHint(gp::TextRenderingHintAntiAliasGridFit);
      g.DrawString(text.c_str(), (INT)text.size(), &label.font,
                   gp::RectF(0, 0, (gp::REAL)w, (gp::REAL)h), &label.format,
                   &inkBrush);
    }
    HGDIOBJ old = SelectObject(dc, bmp);
    POINT pos{rect.left, rect.top}, zero{};
    SIZE size{w, height};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_label.hwnd, screen, &pos, &size, dc, &zero, 0, &blend,
                        ULW_ALPHA);
    SelectObject(dc, old);
    DeleteObject(bmp);
  }
  DeleteDC(dc);
  ReleaseDC(nullptr, screen);

  if (!g_label.shown) {
    SetWindowPos(g_label.hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
  }
  g_label = {g_label.hwnd, text, rect, true};
}

// =============================================================================
// WINDOWS 10 EXPLORER.EXE HOOK TARGETS & TASKBAR INSTANCES
// =============================================================================

using TraySettingChange_t = void(WINAPI *)(void *pThis, HWND, UINT, WPARAM,
                                           LPARAM);
using TaskListWndProc_t = LRESULT(WINAPI *)(void *pThis, HWND, UINT, WPARAM,
                                            LPARAM);
using TaskListHandlePaint_t = void(WINAPI *)(void *pThis, HDC);
using TaskListGetTaskAtIndex_t = HRESULT(WINAPI *)(void *pAcc, int index,
                                                   void **ppGroup,
                                                   void **ppItem, int *pBtnIdx,
                                                   bool *pPinned);
using TaskListGetActiveBtn_t = HRESULT(WINAPI *)(void *pAcc, void **ppGroup,
                                                 int *pBtnIdx);
using TaskListDoDefaultAction_t = HRESULT(WINAPI *)(void *pAcc, void *pGroup,
                                                    int btnIdx);
using TaskListGetTBGroup_t = void *(WINAPI *)(void *pBase, void *pGroup,
                                              int *pIndex);
using TaskListHandleClick_t = void(WINAPI *)(void *pBase, void *pTBGroup,
                                             int itemIdx, int action,
                                             int param5, int param6);
using TaskListDisplayExtendedUI_t = HRESULT(WINAPI *)(void *pBase,
                                                      void *pTBGroup,
                                                      int itemIdx, DWORD flags,
                                                      int param4);
using TaskListDismissHoverUI_t = HRESULT(WINAPI *)(void *pUI, int param);
using TaskListOnContextMenu_t = void(WINAPI *)(void *pSite, POINT pt, HWND hwnd,
                                               bool kb, void *pGroup,
                                               void *pItem);
using TaskListSwitchToItem_t = void(WINAPI *)(void *pSite, void *pItem);
using TaskListCloseItem_t = void(WINAPI *)(void *pSite, void *pItem);
using TaskListShowJumpView_t = HRESULT(WINAPI *)(void *pUI, void *pGroup,
                                                 void *pItem, bool kb);
using TaskListReorderGroup_t = HRESULT(WINAPI *)(void *pUI, void *pGroup,
                                                 void *pTargetGroup);
using TaskListGetIconRect_t = HRESULT(WINAPI *)(void *pUI, void *pGroup,
                                                void *pItem, RECT *pRect);
using TaskListShowToolTip_t = void(WINAPI *)(void *pBase, DWORD flags);
using TaskListActivateTask_t = HRESULT(WINAPI *)(void *pUI, void *pGroup,
                                                 void *pItem);
using TaskListTaskNotify_t = HRESULT(WINAPI *)(void *pUI, void *pGroup,
                                               void *pItem);
using TaskListTaskDestroyed_t = HRESULT(WINAPI *)(void *pUI, void *pGroup,
                                                  void *pItem, int flags);
using TaskListTaskProgress_t = HRESULT(WINAPI *)(void *pUI, void *pGroup,
                                                 void *pItem, int param);
using TaskListRedrawTask_t = HRESULT(WINAPI *)(void *pUI, void *pGroup,
                                               void *pItem, DWORD flags);
using TaskListGroupNotify_t = void(WINAPI *)(void *pUI, void *pGroup);
using TaskListGroupUnpinned_t = void(WINAPI *)(void *pUI, void *pGroup,
                                               int flags);
using TaskBtnGetNumItems_t = int(WINAPI *)(void *pTBGroup);
using TaskBtnGetTaskItem_t = void *(WINAPI *)(void *pTBGroup, int index);
using TaskBtnGetGroup_t = void *(WINAPI *)(void *pTBGroup);
using TaskBtnIsFlashing_t = int(WINAPI *)(void *pTBGroup);
using TaskBtnGetProgress_t = DWORD(WINAPI *)(void *pTBGroup, int *pState,
                                             int *pPercent);
using ThumbWndProc_t = LRESULT(WINAPI *)(void *pThis, HWND, UINT, WPARAM,
                                         LPARAM);
using ThumbDisplayUI_t = BOOL(WINAPI *)(void *pThis, void *pTBGroup,
                                        void *pItem1, void *pItem2,
                                        DWORD flags);
using ThumbLayoutThumbnails_t = void(WINAPI *)(void *pThis);
using TaskGroupGetStr_t = PCWSTR(WINAPI *)(void *pGroup);
using TaskGroupGetPidl_t = PCIDLIST_ABSOLUTE(WINAPI *)(void *pGroup);
using TaskGroupGetTitle_t = HRESULT(WINAPI *)(void *pGroup, void *pItem,
                                              PWSTR buf, int len);
using TaskGroupGetInt_t = int(WINAPI *)(void *pGroup);
using TaskGroupGetIconId_t = HRESULT(WINAPI *)(void *pGroup, void *pItem,
                                               int *pIconId);
using TaskBandGetImageList_t = HRESULT(WINAPI *)(void *pBand, UINT kind,
                                                 HIMAGELIST *ppIml);
using TaskItemGetWindow_t = HWND(WINAPI *)(void *pItem);
using TaskItemGetOverlay_t = HICON(WINAPI *)(void *pItem);

TraySettingChange_t TrayUI__HandleSettingChange_Original;

TaskListWndProc_t CTaskListWnd_v_WndProc_Original;
TaskListHandlePaint_t CTaskListWnd__HandlePaint_Original;
void *CTaskListWnd_vftable_ITaskListUI = nullptr;
void *CTaskListWndMulti_vftable_ITaskListUI = nullptr;
void *CTaskListWnd_vftable_ITaskListSite = nullptr;
void *CTaskListWnd_vftable_ITaskListAcc = nullptr;
void *CTaskListWnd_vftable_IDropTarget = nullptr;
TaskListGetTaskAtIndex_t CTaskListWnd_GetTaskAtIndex_Addr;
TaskListGetActiveBtn_t CTaskListWnd_GetActiveBtn_Addr;
TaskListDoDefaultAction_t CTaskListWnd_DoDefaultAction_Addr;
TaskListGetTBGroup_t CTaskListWnd__GetTBGroupFromGroup_Addr;
TaskListHandleClick_t CTaskListWnd__HandleClick_Addr;
TaskListDisplayExtendedUI_t CTaskListWnd__DisplayExtendedUI_Original;
TaskListDismissHoverUI_t CTaskListWnd_DismissHoverUI_Addr;
TaskListDismissHoverUI_t CTaskListWndMulti_DismissHoverUI_Addr;
TaskListOnContextMenu_t CTaskListWnd_OnContextMenu_Addr;
TaskListSwitchToItem_t CTaskListWnd_SwitchToItem_Addr;
TaskListCloseItem_t CTaskListWnd_CloseItem_Addr;
TaskListShowJumpView_t CTaskListWnd_ShowJumpView_Addr;
TaskListShowJumpView_t CTaskListWndMulti_ShowJumpView_Addr;
TaskListReorderGroup_t CTaskListWnd_ReorderTaskGroup_Addr;
TaskListReorderGroup_t CTaskListWndMulti_ReorderTaskGroup_Addr;
TaskListGetIconRect_t CTaskListWnd_GetTaskbarIconRect_Addr;
TaskListGetIconRect_t CTaskListWndMulti_GetTaskbarIconRect_Addr;
TaskListShowToolTip_t CTaskListWnd__ShowToolTip_Original;
TaskListActivateTask_t CTaskListWnd_ActivateTask_Original;
TaskListTaskNotify_t CTaskListWnd_TaskCreated_Original;
TaskListTaskDestroyed_t CTaskListWnd_TaskDestroyed_Original;
TaskListTaskNotify_t CTaskListWnd_TaskReordered_Original;
TaskListTaskNotify_t CTaskListWnd_TaskInclusionChanged_Original;
TaskListTaskProgress_t CTaskListWnd_TaskProgressUpdate_Original;
TaskListRedrawTask_t CTaskListWnd_RedrawTask_Original;
TaskListGroupNotify_t CTaskListWnd_InvalidateTaskGroup_Original;
TaskListGroupNotify_t CTaskListWnd_HandleTaskGroupPinned_Original;
TaskListGroupUnpinned_t CTaskListWnd_HandleTaskGroupUnpinned_Original;

TaskBtnGetNumItems_t CTaskBtnGroup_GetNumItems_Addr;
TaskBtnGetTaskItem_t CTaskBtnGroup_GetTaskItem_Addr;
TaskBtnGetGroup_t CTaskBtnGroup_GetGroup_Addr;
TaskBtnIsFlashing_t CTaskBtnGroup_IsFlashing_Addr;
TaskBtnGetProgress_t CTaskBtnGroup_GetGroupProgress_Addr;
ThumbWndProc_t CTaskListThumbnailWnd_v_WndProc_Original;
ThumbDisplayUI_t CTaskListThumbnailWnd_DisplayUI_Original;
ThumbLayoutThumbnails_t CTaskListThumbnailWnd_LayoutThumbnails_Original;
TaskGroupGetStr_t CTaskGroup_GetAppID_Addr;
TaskGroupGetStr_t CTaskGroup_GetExeName_Addr;
TaskGroupGetPidl_t CTaskGroup_GetShortcutIDList_Addr;
TaskGroupGetPidl_t CTaskGroup_GetApplicationIDList_Addr;
TaskGroupGetTitle_t CTaskGroup_GetTitleText_Addr;
TaskGroupGetTitle_t CTaskGroup_GetToolTipText_Addr;
TaskGroupGetInt_t CTaskGroup_GetNumItems_Addr;
TaskGroupGetIconId_t CTaskGroup_GetIconId_Addr;
TaskBandGetImageList_t CTaskBand_GetImageList_Original;
void *CWindowTaskItem_vftable_ITaskItem = nullptr;
void *CImmersiveTaskItem_vftable_ITaskItem = nullptr;
void *CImmersiveTaskItem_vftable = nullptr;
TaskItemGetWindow_t CWindowTaskItem_GetWindow_Addr;
TaskItemGetWindow_t CImmersiveTaskItem_GetWindow_Addr;
TaskItemGetOverlay_t CTaskItem_GetOverlayIcon_Addr;

struct TaskListInstance {
  void *base = nullptr;       // CTaskListWnd* (CImpWndProc*)
  void *ui = nullptr;         // ITaskListUI*
  void *site = nullptr;       // ITaskListSite*
  void *acc = nullptr;        // ITaskListAcc*
  IDropTarget *dropTarget = nullptr;
  HWND listHwnd = nullptr;    // MSTaskListWClass
  HWND taskbarHwnd = nullptr; // Shell_TrayWnd or Shell_SecondaryTrayWnd
  HMONITOR monitor = nullptr;
  bool isMulti = false;
};

std::vector<TaskListInstance> g_taskLists;
std::vector<HIMAGELIST> g_taskImageLists;

void *FindSubobjectByVtable(void *base, std::initializer_list<void *> vtables,
                            void **matchedOut = nullptr,
                            size_t maxOffset = 0x80) {
  if (!IsReadableMemory(base, maxOffset))
    return nullptr;
  for (size_t off = 0; off < maxOffset; off += sizeof(void *)) {
    void *sub = (BYTE *)base + off;
    void *vtbl = *(void **)sub;
    for (void *target : vtables) {
      if (target && vtbl == target) {
        if (matchedOut)
          *matchedOut = target;
        return sub;
      }
    }
  }
  return nullptr;
}

HWND GetTaskItemWindow(void *pItem) {
  if (!IsReadableMemory(pItem, sizeof(void *)))
    return nullptr;
  void *vtbl = *(void **)pItem;
  if (CImmersiveTaskItem_GetWindow_Addr &&
      ((CImmersiveTaskItem_vftable_ITaskItem &&
        vtbl == CImmersiveTaskItem_vftable_ITaskItem) ||
       (CImmersiveTaskItem_vftable && vtbl == CImmersiveTaskItem_vftable))) {
    return CImmersiveTaskItem_GetWindow_Addr(pItem);
  }
  if (CWindowTaskItem_GetWindow_Addr && CWindowTaskItem_vftable_ITaskItem &&
      vtbl == CWindowTaskItem_vftable_ITaskItem) {
    return CWindowTaskItem_GetWindow_Addr(pItem);
  }
  return nullptr;
}

void RequestDockSync() {
  if (HWND w = g_modWindow)
    PostMessageW(w, kSyncDockMessage, 0, 0);
}

HWND EnsureModWindow();
void StartDockOnTaskbarThread();

void RegisterTaskList(void *pBase, HWND listHwnd) {
  if (!pBase || !listHwnd || !IsWindow(listHwnd))
    return;
  if (!g_taskLists.empty()) {
    for (auto &tl : g_taskLists) {
      if (tl.base == pBase && tl.listHwnd == listHwnd)
        return;
    }
  }

  HWND root = GetAncestor(listHwnd, GA_ROOT);
  HMONITOR mon =
      MonitorFromWindow(root ? root : listHwnd, MONITOR_DEFAULTTONEAREST);

  for (auto &tl : g_taskLists) {
    if (tl.base == pBase || tl.listHwnd == listHwnd) {
      tl.base = pBase;
      tl.listHwnd = listHwnd;
      tl.taskbarHwnd = root;
      tl.monitor = mon;
      return;
    }
  }

  TaskListInstance tl;
  tl.base = pBase;
  tl.listHwnd = listHwnd;
  tl.taskbarHwnd = root;
  tl.monitor = mon;
  void *matchedUiVtable = nullptr;
  tl.ui = FindSubobjectByVtable(
      pBase,
      {CTaskListWnd_vftable_ITaskListUI, CTaskListWndMulti_vftable_ITaskListUI},
      &matchedUiVtable);
  tl.site = FindSubobjectByVtable(pBase, {CTaskListWnd_vftable_ITaskListSite});
  tl.acc = FindSubobjectByVtable(pBase, {CTaskListWnd_vftable_ITaskListAcc});
  tl.dropTarget =
      (IDropTarget *)FindSubobjectByVtable(pBase, {CTaskListWnd_vftable_IDropTarget});
  tl.isMulti = CTaskListWndMulti_vftable_ITaskListUI &&
               matchedUiVtable == CTaskListWndMulti_vftable_ITaskListUI;
  g_taskLists.push_back(tl);
  if (!g_dockStarted && !g_unloading) {
    if (HWND mw = EnsureModWindow())
      SetTimer(mw, kStartDockTimer, 50, nullptr);
  }
  RequestDockSync();
}

void UnregisterTaskList(void *pBase, HWND listHwnd) {
  std::erase_if(g_taskLists, [&](TaskListInstance const &tl) {
    return tl.base == pBase || tl.listHwnd == listHwnd;
  });
  RequestDockSync();
}

// =============================================================================
// DOCK STATE, ICON CACHE & COMPOSITION VIEWS
// =============================================================================

void StartFrames();
void MarkTaskListsDirty();
void RevealDock(bool reveal);
void UpdatePolling();
void DismissHoverPreview();
void HidePreviewShelf(bool immediate);
void DestroyPreviewShelf();
void SyncOpenPreviewShelf();
bool IsPreviewShelfKeepingDock(POINT pt);
bool StepPreviewShelf(float dt, float alphaExp);
void OnPreviewWatchTimer();
void HidePowerPanel(bool immediate);
void DestroyPowerPanel();
bool IsPowerPanelKeepingDock(POINT pt);
bool StepPowerPanel(float dt, float alphaExp);
void OnPowerWatchTimer();
void SyncOpenPowerPanel();

struct DockItemData {
  std::wstring key;
  std::wstring label;
  void *group = nullptr;
  void *tbGroup = nullptr;
  void *item = nullptr;
  winrt::com_ptr<IUnknown> groupRef;
  winrt::com_ptr<IUnknown> tbGroupRef;
  winrt::com_ptr<IUnknown> itemRef;
  HWND appHwnd = nullptr;
  bool isExplorer = false;
  bool isPower = false;
  bool isRunning = false;
  bool isActive = false;
  bool isFlashing = false;
  int progressState = 0;
  int progressPct = 0;
  HICON overlayIcon = nullptr;
  int slotIndex = 0;

  float center = 0;
  float width = 0;
  float scale = 1.0f;
  float shift = 0;
  bool dividerAfter = false;
  float dividerShift = 0;
};

struct CachedIcon {
  std::wstring cacheKey;
  PixelImage image;
  bool isSquircle = false;
  float imageScale = 1.0f;
};

struct OverlayCacheEntry {
  HICON icon = nullptr;
  winrt::com_ptr<ID2D1Bitmap> bitmap;
};

struct LayeredD2DSurface {
  HDC memDc = nullptr;
  HBITMAP dib = nullptr;
  HGDIOBJ oldBmp = nullptr;
  void *dibBits = nullptr;
  SIZE dibSize{};
  winrt::com_ptr<ID2D1DCRenderTarget> rt;

  void Release() {
    rt = nullptr;
    if (memDc) {
      if (oldBmp)
        SelectObject(memDc, oldBmp);
      DeleteDC(memDc);
    }
    if (dib)
      DeleteObject(dib);
    memDc = nullptr;
    dib = nullptr;
    oldBmp = nullptr;
    dibBits = nullptr;
    dibSize = {};
  }

  bool Ensure(int widthPx, int heightPx, bool *recreated = nullptr) {
    if (recreated)
      *recreated = false;
    if (widthPx <= 0 || heightPx <= 0)
      return false;
    if (dib && (dibSize.cx != widthPx || dibSize.cy != heightPx)) {
      Release();
      if (recreated)
        *recreated = true;
    }
    if (!dib) {
      HDC screen = GetDC(nullptr);
      memDc = CreateCompatibleDC(screen);
      BITMAPINFO bi{};
      bi.bmiHeader = {sizeof(BITMAPINFOHEADER),
                      widthPx,
                      -heightPx,
                      1,
                      32,
                      BI_RGB};
      dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &dibBits, nullptr, 0);
      ReleaseDC(nullptr, screen);
      if (!memDc || !dib || !dibBits) {
        Release();
        return false;
      }
      oldBmp = SelectObject(memDc, dib);
      dibSize = {widthPx, heightPx};
    }
    if (!rt) {
      D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
          D2D1_RENDER_TARGET_TYPE_DEFAULT,
          D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                            D2D1_ALPHA_MODE_PREMULTIPLIED),
          96.0f, 96.0f, D2D1_RENDER_TARGET_USAGE_NONE, D2D1_FEATURE_LEVEL_DEFAULT);
      winrt::check_hresult(
          EnsureD2DFactory()->CreateDCRenderTarget(&props, rt.put()));
      RECT rc{0, 0, widthPx, heightPx};
      winrt::check_hresult(rt->BindDC(memDc, &rc));
      if (recreated)
        *recreated = true;
    }
    return true;
  }

  void Present(HWND hwnd, POINT dst, SIZE sz, BYTE alpha = 255) const {
    if (!hwnd || !memDc)
      return;
    HDC screen = GetDC(nullptr);
    POINT src{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, screen, &dst, &sz, memDc, &src, 0, &blend,
                        ULW_ALPHA);
    ReleaseDC(nullptr, screen);
  }

  ~LayeredD2DSurface() { Release(); }
};

class DockDropTarget;

struct DockView {
  HMONITOR monitor = nullptr;
  HWND dockHwnd = nullptr;
  HWND taskbarHwnd = nullptr;
  DockDropTarget *dropTarget = nullptr;
  float dpiScale = 1.0f;
  RECT monitorRect{};
  int winWidthPx = 0, winHeightPx = 0;

  LayeredD2DSurface surface;
  std::unordered_map<std::wstring, winrt::com_ptr<ID2D1Bitmap>> itemBitmaps;
  std::unordered_map<std::wstring, OverlayCacheEntry> overlayBitmaps;

  std::vector<DockItemData> items;
  float baseLeft = 0, baseWidth = 0;
  float left = -1, width = -1, top = 0;
  float hideY = 0, renderedHideY = -1;
  bool needsRedrawPlate = true;
  bool needsIconSync = true;
  bool lastPresentedEmpty = true;

  DockView() = default;
  DockView(DockView const &) = delete;
  DockView &operator=(DockView const &) = delete;

  void ReleaseRenderResources() {
    overlayBitmaps.clear();
    itemBitmaps.clear();
    surface.Release();
  }

  ~DockView() { ReleaseRenderResources(); }
};

[[clang::no_destroy]] std::list<DockView> g_dockViews;
std::unordered_map<std::wstring, CachedIcon> g_iconCache;
std::unordered_map<std::wstring, ULONGLONG> g_iconRetryAt;

DockView *g_hoverView = nullptr;
float g_pointerX = 0;
bool g_pointerOver = false;
bool g_anchorLeftEnd = false;
float g_maxGrowth = 0;
float g_lastGrowth = 0;
float g_growLeftEase = 0;

bool g_dragging = false;
bool g_oleDragging = false;
DockView *g_dragView = nullptr;
int g_dragIndex = -1;
float g_dragStartX = 0;
float g_dragCurrentX = 0;
bool g_dragMoved = false;

bool EnsureRenderTarget(DockView &v) {
  bool recreated = false;
  if (!v.surface.Ensure(v.winWidthPx, v.winHeightPx, &recreated)) {
    v.overlayBitmaps.clear();
    v.itemBitmaps.clear();
    return false;
  }
  if (recreated) {
    v.overlayBitmaps.clear();
    v.itemBitmaps.clear();
  }
  return true;
}

void PresentDockView(DockView &v) {
  v.surface.Present(
      v.dockHwnd, {v.monitorRect.left, v.monitorRect.bottom - v.winHeightPx},
      {v.winWidthPx, v.winHeightPx});
}

ID2D1Bitmap *EnsureD2DBitmap(
    ID2D1RenderTarget *rt,
    std::unordered_map<std::wstring, winrt::com_ptr<ID2D1Bitmap>> &map,
    std::wstring const &key, PixelImage const &img) {
  if (!img || !rt)
    return nullptr;
  auto it = map.find(key);
  if (it != map.end())
    return it->second.get();
  winrt::com_ptr<ID2D1Bitmap> bmp;
  HRESULT hr = rt->CreateBitmap(
      D2D1::SizeU(img.width, img.height), img.pixels.data(), img.width * 4,
      D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                               D2D1_ALPHA_MODE_PREMULTIPLIED)),
      bmp.put());
  if (FAILED(hr) || !bmp)
    return nullptr;
  return map.emplace(key, std::move(bmp)).first->second.get();
}

ID2D1Bitmap *EnsureViewBitmap(DockView &v, std::wstring const &key,
                              PixelImage const &img) {
  return EnsureD2DBitmap(v.surface.rt.get(), v.itemBitmaps, key, img);
}

ID2D1Bitmap *EnsureOverlayBitmap(DockView &v, std::wstring const &itemKey,
                                 HICON icon) {
  if (!icon || !v.surface.rt)
    return nullptr;
  auto &entry = v.overlayBitmaps[itemKey];
  if (entry.icon == icon && entry.bitmap)
    return entry.bitmap.get();
  entry.icon = icon;
  entry.bitmap = nullptr;
  PixelImage img = PixelsFromHIcon(icon);
  if (!img)
    return nullptr;
  HRESULT hr = v.surface.rt->CreateBitmap(
      D2D1::SizeU(img.width, img.height), img.pixels.data(), img.width * 4,
      D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                               D2D1_ALPHA_MODE_PREMULTIPLIED)),
      entry.bitmap.put());
  if (FAILED(hr))
    entry.bitmap = nullptr;
  return entry.bitmap.get();
}

CachedIcon MakeCachedIcon(std::wstring const &cacheKey, PixelImage raw,
                          int px) {
  CachedIcon ci;
  ci.cacheKey = cacheKey;
  if (g_settings.squircleIcons) {
    PixelImage tile = MakeSquircleIcon(std::move(raw), px);
    if (tile) {
      ci.image = std::move(tile);
      ci.isSquircle = true;
      ci.imageScale = kMacIconScale;
      return ci;
    }
  }
  ci.image = std::move(raw);
  ci.imageScale = 1.0f;
  return ci;
}

struct PowerIconPalette {
  Color bgTop, bgMid, bgBot;
  Color domeGlow;
  Color ambientCenter;
  Color dishTop, dishBot;
  Color dishRimTop, dishRimBot;
  Color rimTop, rimBot;
  Color glyphShadow;
  Color glyphBloom;
  Color arcTop, arcBot;
  Color stemTop, stemBot;
};

PowerIconPalette GetPowerIconPalette(PowerIconStyle style) {
  static constexpr PowerIconPalette kPalettes[] = {
      // Ruby: Rich macOS Crimson enamel tile + crisp sculpted white Power glyph
      {
          {255, 0xFF, 0x52, 0x47}, {255, 0xE2, 0x24, 0x2A}, {255, 0xA8, 0x0F, 0x1D},
          {52, 0xFF, 0xC8, 0xBE},  {40, 0xFF, 0x8A, 0x7A},
          {34, 0x5C, 0x04, 0x0C},  {18, 0xFF, 0x9C, 0x90},
          {0, 0, 0, 0},            {0, 0, 0, 0},
          {135, 0xFF, 0xDF, 0xD8}, {135, 0x54, 0x04, 0x0E},
          {145, 0x56, 0x04, 0x0E}, {0, 0, 0, 0},
          {255, 0xFF, 0xFF, 0xFF}, {255, 0xEC, 0xEF, 0xF5},
          {255, 0xFF, 0xFF, 0xFF}, {255, 0xEC, 0xEF, 0xF5},
      },
      // Obsidian: Space Black anodized tile + crisp luminous coral-red Power glyph
      {
          {255, 0x41, 0x46, 0x53}, {255, 0x23, 0x27, 0x31}, {255, 0x11, 0x13, 0x19},
          {48, 0xD6, 0xDF, 0xF5},  {68, 0xFF, 0x3B, 0x30},
          {85, 0x0B, 0x0D, 0x12},  {30, 0x35, 0x3A, 0x47},
          {68, 0x04, 0x05, 0x07},  {24, 0x8E, 0x96, 0xAA},
          {92, 0xFF, 0xFF, 0xFF},  {165, 0x04, 0x05, 0x07},
          {175, 0x04, 0x05, 0x08}, {38, 0xFF, 0x42, 0x38},
          {255, 0xFF, 0x6B, 0x60}, {255, 0xFF, 0x35, 0x2C},
          {255, 0xFF, 0x7A, 0x6E}, {255, 0xFF, 0x3B, 0x30},
      },
      // Silver: Anodized Mac aluminum + dark charcoal arc & crimson stem
      {
          {255, 0xFF, 0xFF, 0xFF}, {255, 0xEA, 0xED, 0xF3}, {255, 0xC9, 0xCF, 0xDC},
          {90, 0xFF, 0xFF, 0xFF},  {48, 0xFF, 0xFF, 0xFF},
          {30, 0x94, 0x9C, 0xAE},  {48, 0xFF, 0xFF, 0xFF},
          {36, 0x88, 0x90, 0xA2},  {110, 0xFF, 0xFF, 0xFF},
          {225, 0xFF, 0xFF, 0xFF}, {120, 0x88, 0x91, 0xA3},
          {64, 0x70, 0x78, 0x8A},  {0, 0, 0, 0},
          {255, 0x34, 0x39, 0x46}, {255, 0x1B, 0x1E, 0x27},
          {255, 0xFF, 0x4B, 0x3F}, {255, 0xD2, 0x20, 0x18},
      },
  };
  size_t idx = (size_t)style;
  return kPalettes[idx < std::size(kPalettes) ? idx : 0];
}

CachedIcon MakePowerCachedIcon(std::wstring const &cacheKey, int px) {
  if (!EnsureGdiplus())
    return {};
  namespace gp = Gdiplus;
  int t = std::max(64, px);
  bool circleMask = !g_settings.squircleIcons;
  PowerIconPalette pal = GetPowerIconPalette(g_settings.power.iconStyle);

  gp::Bitmap face(t, t, PixelFormat32bppPARGB);
  {
    gp::Graphics g(&face);
    g.SetSmoothingMode(gp::SmoothingModeHighQuality);
    g.SetCompositingQuality(gp::CompositingQualityHighQuality);
    g.SetPixelOffsetMode(gp::PixelOffsetModeHighQuality);

    gp::LinearGradientBrush bgBrush(gp::PointF(0.0f, -1.0f),
                                    gp::PointF(0.0f, (gp::REAL)t + 1.0f),
                                    GdiColor(pal.bgTop), GdiColor(pal.bgBot));
    gp::Color bgStops[3] = {GdiColor(pal.bgTop), GdiColor(pal.bgMid),
                            GdiColor(pal.bgBot)};
    gp::REAL bgPos[3] = {0.0f, 0.50f, 1.0f};
    bgBrush.SetInterpolationColors(bgStops, bgPos, 3);
    g.FillRectangle(&bgBrush, 0, 0, t, t);

    auto fillGlow = [&](gp::RectF const &bounds, gp::PointF center, Color c) {
      if (c.A == 0)
        return;
      gp::GraphicsPath p;
      p.AddEllipse(bounds);
      gp::PathGradientBrush pgb(&p);
      pgb.SetCenterPoint(center);
      pgb.SetCenterColor(GdiColor(c));
      gp::Color sur(0, c.R, c.G, c.B);
      int count = 1;
      pgb.SetSurroundColors(&sur, &count);
      g.FillPath(&pgb, &p);
    };

    // Soft upper circular specular sheen and center aura behind the glyph.
    fillGlow(gp::RectF(-0.10f * t, -0.45f * t, 1.20f * t, 1.05f * t),
             gp::PointF(0.50f * t, 0.08f * t), pal.domeGlow);

    // Subtle concave circular keywell with generous clearance around the glyph.
    float wr = t * (circleMask ? 0.340f : 0.365f);
    gp::RectF wellRect(0.50f * t - wr, 0.50f * t - wr, 2.0f * wr, 2.0f * wr);
    gp::LinearGradientBrush wellFill(
        gp::PointF(0.0f, wellRect.Y - 2.0f),
        gp::PointF(0.0f, wellRect.Y + wellRect.Height + 2.0f),
        GdiColor(pal.dishTop), GdiColor(pal.dishBot));
    g.FillEllipse(&wellFill, wellRect);
    if (pal.dishRimTop.A > 0 || pal.dishRimBot.A > 0) {
      gp::LinearGradientBrush wellRim(
          gp::PointF(0.0f, wellRect.Y - 2.0f),
          gp::PointF(0.0f, wellRect.Y + wellRect.Height + 2.0f),
          GdiColor(pal.dishRimTop), GdiColor(pal.dishRimBot));
      gp::Pen wellRimPen(&wellRim, std::max(1.0f, t * 0.011f));
      g.DrawEllipse(&wellRimPen, wellRect);
    }

    fillGlow(gp::RectF(0.14f * t, 0.14f * t, 0.72f * t, 0.72f * t),
             gp::PointF(0.50f * t, 0.50f * t), pal.ambientCenter);

    // Bold SF-Symbol-proportioned Power glyph (balanced inside keywell).
    float cx = 0.50f * t;
    float cy = 0.520f * t;
    float r = t * (circleMask ? 0.195f : 0.205f);
    float stroke = std::max(2.6f, t * 0.086f);
    float yTop = cy - r * 1.15f;
    float yBot = cy - r * 0.02f;

    auto drawGlyph = [&](gp::Pen &arcPen, gp::Pen &stemPen, float dy) {
      g.DrawArc(&arcPen, cx - r, (cy + dy) - r, 2.0f * r, 2.0f * r, -46.0f,
                272.0f);
      g.DrawLine(&stemPen, cx, yTop + dy, cx, yBot + dy);
    };

    if (pal.glyphShadow.A > 0) {
      auto drawShadowPass = [&](float dy, float extraW, BYTE alphaScale) {
        Color sc{(BYTE)((pal.glyphShadow.A * alphaScale) / 255),
                 pal.glyphShadow.R, pal.glyphShadow.G, pal.glyphShadow.B};
        gp::Pen sp(GdiColor(sc), stroke + extraW);
        sp.SetStartCap(gp::LineCapRound);
        sp.SetEndCap(gp::LineCapRound);
        drawGlyph(sp, sp, dy);
      };
      drawShadowPass(t * 0.026f, t * 0.020f, 95);
      drawShadowPass(t * 0.014f, t * 0.008f, 155);
    }

    if (pal.glyphBloom.A > 0) {
      gp::Pen bloomPen(GdiColor(pal.glyphBloom), stroke * 1.48f);
      bloomPen.SetStartCap(gp::LineCapRound);
      bloomPen.SetEndCap(gp::LineCapRound);
      drawGlyph(bloomPen, bloomPen, 0.0f);
    }

    gp::LinearGradientBrush arcBrush(gp::PointF(0.0f, cy - r - stroke),
                                     gp::PointF(0.0f, cy + r + stroke),
                                     GdiColor(pal.arcTop), GdiColor(pal.arcBot));
    arcBrush.SetWrapMode(gp::WrapModeTileFlipXY);
    gp::Pen arcPen(&arcBrush, stroke);
    arcPen.SetStartCap(gp::LineCapRound);
    arcPen.SetEndCap(gp::LineCapRound);

    gp::LinearGradientBrush stemBrush(gp::PointF(0.0f, yTop - stroke),
                                      gp::PointF(0.0f, yBot + stroke),
                                      GdiColor(pal.stemTop), GdiColor(pal.stemBot));
    stemBrush.SetWrapMode(gp::WrapModeTileFlipXY);
    gp::Pen stemPen(&stemBrush, stroke);
    stemPen.SetStartCap(gp::LineCapRound);
    stemPen.SetEndCap(gp::LineCapRound);

    drawGlyph(arcPen, stemPen, 0.0f);
  }

  CachedIcon ci;
  ci.cacheKey = cacheKey;
  ci.image = FinishMacTile(face, t, circleMask, GdiColor(pal.rimTop),
                           GdiColor(pal.rimBot), std::max(1.1f, t * 0.016f));
  ci.isSquircle = !circleMask;
  ci.imageScale = kMacIconScale;
  return ci;
}

CachedIcon const *EnsureItemIcon(DockView const &v, DockItemData const &item) {
  int px = (int)std::ceil(g_size.icon * g_settings.scale * v.dpiScale);
  std::wstring cacheKey =
      item.key + L"@" + std::to_wstring(px) +
      (g_settings.squircleIcons ? L":sq" : L":raw");
  if (item.isPower) {
    cacheKey += L":p" + std::to_wstring((int)g_settings.power.iconStyle);
  }
  if (auto it = g_iconCache.find(cacheKey); it != g_iconCache.end())
    return &it->second;

  if (item.isPower) {
    if (CachedIcon ci = MakePowerCachedIcon(cacheKey, px); ci.image) {
      return &g_iconCache.emplace(cacheKey, std::move(ci)).first->second;
    }
    return nullptr;
  }

  int fetchPx =
      g_settings.highResIcons ? px : (int)std::ceil(g_size.icon * v.dpiScale);

  std::wstring fbKey =
      L"__fallback__@" + std::to_wstring(px) +
      (g_settings.squircleIcons ? L":sq" : L":raw");
  ULONGLONG now = GetTickCount64();
  auto retryIt = g_iconRetryAt.find(cacheKey);
  if (retryIt != g_iconRetryAt.end() && now < retryIt->second) {
    auto fbIt = g_iconCache.find(fbKey);
    if (fbIt != g_iconCache.end())
      return &fbIt->second;
  }

  PixelImage raw;

  if (item.group && CTaskGroup_GetAppID_Addr) {
    if (PCWSTR appId = CTaskGroup_GetAppID_Addr(item.group); appId && *appId) {
      raw = AppIdIconPixels(appId, fetchPx);
    }
  }
  if (!raw && item.group && CTaskGroup_GetShortcutIDList_Addr) {
    raw = ShellIdListIconPixels(CTaskGroup_GetShortcutIDList_Addr(item.group),
                                fetchPx);
  }
  if (!raw && item.group && CTaskGroup_GetApplicationIDList_Addr) {
    if (PCIDLIST_ABSOLUTE pidl =
            CTaskGroup_GetApplicationIDList_Addr(item.group)) {
      raw = ShellIdListIconPixels(pidl, fetchPx);
      CoTaskMemFree((void *)pidl);
    }
  }
  if (!raw && item.appHwnd) {
    raw = WindowIconPixels(item.appHwnd, fetchPx);
  }
  if (!raw && item.group && CTaskGroup_GetIconId_Addr &&
      !g_taskImageLists.empty()) {
    int iconId = -1;
    if (SUCCEEDED(CTaskGroup_GetIconId_Addr(item.group, item.item, &iconId)) &&
        iconId >= 0) {
      for (HIMAGELIST himl : g_taskImageLists) {
        if (HICON hIcon = ImageList_GetIcon(himl, iconId, ILD_TRANSPARENT)) {
          raw = PixelsFromHIcon(hIcon);
          DestroyIcon(hIcon);
          if (raw)
            break;
        }
      }
    }
  }
  if (raw) {
    g_iconRetryAt.erase(cacheKey);
    return &g_iconCache
                .emplace(cacheKey, MakeCachedIcon(cacheKey, std::move(raw), px))
                .first->second;
  }

  bool firstRetry = (g_iconRetryAt.find(cacheKey) == g_iconRetryAt.end());
  g_iconRetryAt[cacheKey] = now + 1000;
  if (firstRetry) {
    if (HWND mw = g_modWindow)
      SetTimer(mw, kIconRetryTimer, 1100, nullptr);
  }
  if (auto fbIt = g_iconCache.find(fbKey); fbIt != g_iconCache.end())
    return &fbIt->second;
  if (HICON defIcon = LoadIconW(nullptr, IDI_APPLICATION)) {
    if (PixelImage defRaw = PixelsFromHIcon(defIcon)) {
      return &g_iconCache
                  .emplace(fbKey, MakeCachedIcon(fbKey, std::move(defRaw), px))
                  .first->second;
    }
  }
  return nullptr;
}

// =============================================================================
// TASKBAR SYNCHRONIZATION (CTaskListWnd -> DockView::items)
// =============================================================================

std::optional<TaskListInstance> FindTaskListForView(DockView const &v) {
  for (auto const &tl : g_taskLists) {
    if (tl.taskbarHwnd == v.taskbarHwnd || tl.monitor == v.monitor)
      return tl;
  }
  if (!g_taskLists.empty())
    return g_taskLists.front();
  return std::nullopt;
}

std::wstring ReadGroupLabel(void *group, void *item) {
  WCHAR buf[256] = {};
  if (group && CTaskGroup_GetToolTipText_Addr &&
      SUCCEEDED(
          CTaskGroup_GetToolTipText_Addr(group, item, buf, ARRAYSIZE(buf))) &&
      buf[0]) {
    std::wstring s(buf);
    size_t nl = s.find(L'\n');
    if (nl != std::wstring::npos)
      s.resize(nl);
    return s;
  }
  if (group && CTaskGroup_GetTitleText_Addr &&
      SUCCEEDED(
          CTaskGroup_GetTitleText_Addr(group, item, buf, ARRAYSIZE(buf))) &&
      buf[0]) {
    return buf;
  }
  if (group && CTaskGroup_GetExeName_Addr) {
    if (PCWSTR exe = CTaskGroup_GetExeName_Addr(group); exe && *exe)
      return exe;
  }
  return {};
}

bool IsExplorerGroup(void *group) {
  if (!group || !CTaskGroup_GetAppID_Addr)
    return false;
  PCWSTR id = CTaskGroup_GetAppID_Addr(group);
  return id && !_wcsicmp(id, L"Microsoft.Windows.Explorer");
}

void KeepExplorerFirstInList(std::vector<DockItemData> &apps) {
  if (!g_settings.explorerFirst)
    return;
  for (size_t i = 0; i < apps.size(); i++) {
    if (apps[i].isExplorer) {
      if (i > 0)
        std::rotate(apps.begin(), apps.begin() + (ptrdiff_t)i,
                    apps.begin() + (ptrdiff_t)i + 1);
      return;
    }
  }
}

void SyncDockItems(DockView &v) {
  std::vector<DockItemData> next;
  auto tlOpt = FindTaskListForView(v);
  if (tlOpt && tlOpt->acc && IsWindow(tlOpt->listHwnd) &&
      CTaskListWnd_GetTaskAtIndex_Addr) {
    TaskListInstance tl = *tlOpt;
    Try(
        [&] {
          void *activeGroup = nullptr;
          int activeBtn = -1;
          if (CTaskListWnd_GetActiveBtn_Addr) {
            CTaskListWnd_GetActiveBtn_Addr(tl.acc, &activeGroup, &activeBtn);
          }

          std::unordered_map<void *, size_t> seenGroups;
          for (int i = 0; i < 256; i++) {
            void *pGroup = nullptr;
            void *pItem = nullptr;
            int btnIdx = 0;
            bool isPinned = false;
            HRESULT hr = CTaskListWnd_GetTaskAtIndex_Addr(
                tl.acc, i, &pGroup, &pItem, &btnIdx, &isPinned);
            if (FAILED(hr))
              break;

            if (pGroup && seenGroups.find(pGroup) == seenGroups.end()) {
              int groupSlot = (int)next.size();
              void *tbGroup =
                  (tl.base && CTaskListWnd__GetTBGroupFromGroup_Addr)
                      ? CTaskListWnd__GetTBGroupFromGroup_Addr(tl.base, pGroup,
                                                               &groupSlot)
                      : nullptr;
              DockItemData d;
              d.group = pGroup;
              d.tbGroup = tbGroup;
              d.item = pItem;
              ((IUnknown *)pGroup)->AddRef();
              d.groupRef.attach((IUnknown *)pGroup);
              if (tbGroup) {
                ((IUnknown *)tbGroup)->AddRef();
                d.tbGroupRef.attach((IUnknown *)tbGroup);
              }
              d.slotIndex = groupSlot;
              d.isExplorer = IsExplorerGroup(pGroup);
              d.isActive = (activeGroup == pGroup);

              int numItems = 0;
              if (tbGroup && CTaskBtnGroup_GetNumItems_Addr) {
                numItems = CTaskBtnGroup_GetNumItems_Addr(tbGroup);
              } else if (CTaskGroup_GetNumItems_Addr) {
                numItems = CTaskGroup_GetNumItems_Addr(pGroup);
              }
              d.isRunning = (numItems > 0) || (pItem != nullptr);
              if (!d.item && tbGroup && CTaskBtnGroup_GetTaskItem_Addr &&
                  numItems > 0) {
                d.item = CTaskBtnGroup_GetTaskItem_Addr(tbGroup, 0);
              }
              if (d.item) {
                ((IUnknown *)d.item)->AddRef();
                d.itemRef.attach((IUnknown *)d.item);
                d.appHwnd = GetTaskItemWindow(d.item);
                if (CTaskItem_GetOverlayIcon_Addr) {
                  d.overlayIcon = CTaskItem_GetOverlayIcon_Addr(d.item);
                }
              }
              if (tbGroup && CTaskBtnGroup_IsFlashing_Addr) {
                d.isFlashing = CTaskBtnGroup_IsFlashing_Addr(tbGroup) != 0;
              }
              if (tbGroup && CTaskBtnGroup_GetGroupProgress_Addr) {
                CTaskBtnGroup_GetGroupProgress_Addr(tbGroup, &d.progressState,
                                                    &d.progressPct);
              }

              PCWSTR appId = CTaskGroup_GetAppID_Addr
                                 ? CTaskGroup_GetAppID_Addr(pGroup)
                                 : nullptr;
              PCWSTR exe = CTaskGroup_GetExeName_Addr
                               ? CTaskGroup_GetExeName_Addr(pGroup)
                               : nullptr;
              if (appId && *appId) {
                d.key = std::wstring(L"app:") + appId;
              } else if (exe && *exe) {
                d.key = std::wstring(L"exe:") + exe;
              } else {
                wchar_t buf[32];
                swprintf_s(buf, L"grp:%p", pGroup);
                d.key = buf;
              }
              d.label = ReadGroupLabel(pGroup, d.item);
              seenGroups[pGroup] = next.size();
              next.push_back(std::move(d));
            }
            if (pGroup)
              ((IUnknown *)pGroup)->Release();
            if (pItem)
              ((IUnknown *)pItem)->Release();
          }
          if (activeGroup)
            ((IUnknown *)activeGroup)->Release();

          std::sort(next.begin(), next.end(),
                    [](DockItemData const &a, DockItemData const &b) {
                      return a.slotIndex < b.slotIndex;
                    });
          KeepExplorerFirstInList(next);
        },
        L"SyncDockItems");
  }

  size_t appCount = next.size();
  if (appCount > 0) {
    if (g_settings.dividerAfterExplorer) {
      for (size_t i = 0; i + 1 < appCount; i++) {
        if (next[i].isExplorer) {
          next[i].dividerAfter = true;
          break;
        }
      }
    }
    for (int pos : g_settings.customDividers) {
      size_t idx = (size_t)(pos - 1);
      if (idx + 1 < appCount)
        next[idx].dividerAfter = true;
    }
  }
  if (g_settings.power.enabled) {
    if (appCount > 0 && g_settings.power.showDivider)
      next.back().dividerAfter = true;
    DockItemData pwr;
    pwr.key = L"__power__";
    pwr.label = L"Power";
    pwr.isPower = true;
    pwr.slotIndex = std::numeric_limits<int>::max();
    next.push_back(std::move(pwr));
  }

  for (auto &item : next) {
    for (auto const &old : v.items) {
      if (old.key == item.key) {
        item.scale = old.scale;
        item.shift = old.shift;
        item.dividerShift = old.dividerShift;
        break;
      }
    }
  }
  std::wstring dragKey;
  if (g_dragging && g_dragView == &v && g_dragIndex >= 0 &&
      g_dragIndex < (int)v.items.size()) {
    dragKey = v.items[g_dragIndex].key;
  }
  v.items = std::move(next);
  if (!dragKey.empty()) {
    int updatedIdx = -1;
    for (int i = 0; i < (int)v.items.size(); i++) {
      if (v.items[i].key == dragKey) {
        updatedIdx = i;
        break;
      }
    }
    if (updatedIdx >= 0) {
      g_dragIndex = updatedIdx;
    } else {
      g_dragging = false;
      g_dragView = nullptr;
      g_dragIndex = -1;
      if (v.dockHwnd && GetCapture() == v.dockHwnd)
        ReleaseCapture();
    }
  }
  v.needsIconSync = false;

  size_t n = v.items.size();

  float viewW = v.winWidthPx / v.dpiScale;
  float totalW = 0;
  for (auto &item : v.items) {
    item.width = g_size.pitch;
    totalW += item.width;
    if (item.dividerAfter)
      totalW += g_size.dividerSpace;
  }

  float x = (viewW - totalW) / 2.0f;
  v.baseLeft = x - g_size.padX + g_size.gap / 2.0f;
  v.baseWidth = totalW - g_size.gap + 2 * g_size.padX;
  if (n == 0)
    v.baseWidth = 0;

  float viewH = v.winHeightPx / v.dpiScale;
  v.top = viewH - g_size.bottomGap - g_size.dockHeight;

  float cur = x;
  for (auto &item : v.items) {
    item.center = cur + item.width / 2.0f;
    cur += item.width;
    if (item.dividerAfter)
      cur += g_size.dividerSpace;
  }
  v.needsRedrawPlate = true;
  SyncOpenPreviewShelf();
  SyncOpenPowerPanel();
}

// =============================================================================
// DOCK PLATE SURFACE, BLUR & ITEM VISUALS
// =============================================================================

Color FrostedPlateFill(Look const &look, bool &light) {
  Color fill = LookFill(look, SystemAppsLightTheme(), light);
  if (look.background == Background::None || look.opacity <= 0)
    return fill;
  if (light && g_settings.dockBrightnessLimit < 100) {
    float c = std::clamp(g_settings.dockBrightnessLimit / 100.0f, 0.0f, 1.0f);
    fill.R = (uint8_t)std::lround(fill.R * c);
    fill.G = (uint8_t)std::lround(fill.G * c);
    fill.B = (uint8_t)std::lround(fill.B * c);
  }
  // Windows 10 layered popups cannot host behind-window DWM blur, so lift
  // low opacities when raiseOpacity is enabled to keep controls legible.
  if (look.raiseOpacity && look.opacity < 75) {
    float targetMin = light ? 58.0f : 66.0f;
    float lifted = look.opacity + (targetMin - look.opacity) * 0.85f;
    if (lifted > look.opacity) {
      fill.A = (uint8_t)std::lround(std::clamp(lifted, 0.0f, 92.0f) * 255.0f /
                                    100.0f);
    }
  }
  return fill;
}

Look PowerPanelLook() {
  Look look = g_settings.dockLook;
  switch (g_settings.power.background) {
  case PowerBg::Auto:
    if (look.background == Background::None)
      look.background = Background::System;
    break;
  case PowerBg::Dark:
    look.background = Background::Dark;
    break;
  case PowerBg::Light:
    look.background = Background::Light;
    break;
  }
  look.opacity = std::clamp(g_settings.power.opacity, 0, 100);
  // Keep panel transparency directly tied to the Power opacity slider.
  look.raiseOpacity = false;
  if (look.opacity <= 0)
    look.background = Background::None;
  return look;
}

void DrawFrostedPlate(ID2D1RenderTarget *rt, ID2D1Factory *factory,
                      float plateW, float plateH, float radius, Color fill,
                      bool light, Look const &look = g_settings.dockLook) {
  Color mark = MarkColor(fill, light);

  float r = SquircleRadius(plateW, plateH, radius);
  float in = std::max(0.0f, r - 1.0f);
  auto outline = Squircle(0, 0, plateW, plateH, r, r);
  auto outlineGeo = SquircleD2D(factory, outline);

  if (look.background != Background::None) {
    if (fill.A > 0) {
      Color topFill = ShiftLightness(fill, light ? 0.08f : 0.06f);
      D2D1_GRADIENT_STOP fillStops[2] = {
          {0.0f, D2DColor(topFill)},
          {1.0f, D2DColor(fill)},
      };
      winrt::com_ptr<ID2D1GradientStopCollection> coll;
      winrt::check_hresult(rt->CreateGradientStopCollection(
          fillStops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, coll.put()));
      winrt::com_ptr<ID2D1LinearGradientBrush> gbrush;
      winrt::check_hresult(rt->CreateLinearGradientBrush(
          D2D1::LinearGradientBrushProperties({0, 0}, {0, plateH}), coll.get(),
          gbrush.put()));
      rt->FillGeometry(outlineGeo.get(), gbrush.get());
    }
  } else {
    // 1/255 alpha hit-surface keeps layered hover continuous across icon gaps.
    winrt::com_ptr<ID2D1SolidColorBrush> hitBrush;
    winrt::check_hresult(
        rt->CreateSolidColorBrush(D2DColor(Color{1, 0, 0, 0}), hitBrush.put()));
    rt->FillGeometry(outlineGeo.get(), hitBrush.get());
  }

  auto scaledAlpha = [](uint8_t alpha, int pct) {
    return (uint8_t)std::lround(alpha * pct / 100.0f);
  };

  if (look.border == Border::Mac) {
    Color glowStart = GlowColor(fill, g_settings.glowOpacity);
    if (g_settings.glowCustom) {
      auto [cr, cg, cb] = g_settings.glowColor;
      glowStart = Color{glowStart.A, cr, cg, cb};
    }
    float glowDepth = g_settings.glowSize * g_size.icon / kDefaultIconSize;
    auto drawGlow = [&](bool vertical) {
      float extent = vertical ? plateH : plateW;
      auto arr = GlowStops(std::clamp(glowDepth / extent, 0.0f, 0.5f));
      D2D1_GRADIENT_STOP stops[kGlowSteps * 2];
      for (size_t i = 0; i < arr.size(); i++) {
        Color sc = glowStart;
        sc.A = (uint8_t)std::lround(glowStart.A * arr[i].second);
        stops[i] = {arr[i].first, D2DColor(sc)};
      }
      winrt::com_ptr<ID2D1GradientStopCollection> coll;
      winrt::check_hresult(rt->CreateGradientStopCollection(
          stops, kGlowSteps * 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
          coll.put()));
      winrt::com_ptr<ID2D1LinearGradientBrush> gbrush;
      auto props = D2D1::LinearGradientBrushProperties(
          D2D1::Point2F(0, 0),
          vertical ? D2D1::Point2F(0, plateH) : D2D1::Point2F(plateW, 0));
      winrt::check_hresult(
          rt->CreateLinearGradientBrush(props, coll.get(), gbrush.put()));
      rt->FillGeometry(outlineGeo.get(), gbrush.get());
    };
    if (g_settings.glowEdges != GlowEdges::Sides)
      drawGlow(true);
    if (g_settings.glowEdges != GlowEdges::TopBottom)
      drawGlow(false);

    Color lighter =
        ShiftLightness(fill, (1 - Lightness(fill)) * kEdgeHighlight);
    Color darker = ShiftLightness(fill, -Lightness(fill) * kEdgeShadow);
    float t = std::clamp((float)look.opacity / kEdgeMaxOpacityAt, 0.0f, 1.0f);
    uint8_t edgeAlpha = (uint8_t)std::lround(
        255 * (kEdgeMinOpacity + (kEdgeMaxOpacity - kEdgeMinOpacity) * t));
    lighter.A = (uint8_t)std::lround(edgeAlpha * kEdgeHighlightOpacity);
    darker.A = edgeAlpha;

    winrt::com_ptr<ID2D1SolidColorBrush> lightBrush, darkBrush;
    winrt::check_hresult(
        rt->CreateSolidColorBrush(D2DColor(lighter), lightBrush.put()));
    winrt::check_hresult(
        rt->CreateSolidColorBrush(D2DColor(darker), darkBrush.put()));
    if (g_settings.glowEdges == GlowEdges::All) {
      auto ring = SquircleRingD2D(
          factory, outline, Squircle(1, 1, plateW - 2, plateH - 2, in, in));
      rt->FillGeometry(ring.get(), lightBrush.get());
    } else if (g_settings.glowEdges == GlowEdges::TopBottom) {
      auto lRing = SquircleRingD2D(factory, outline,
                                   Squircle(0, 1, plateW, plateH - 2, r, in));
      auto dRing = SquircleRingD2D(factory, outline,
                                   Squircle(1, 0, plateW - 2, plateH, in, r));
      rt->FillGeometry(dRing.get(), darkBrush.get());
      rt->FillGeometry(lRing.get(), lightBrush.get());
    } else {
      auto lRing = SquircleRingD2D(factory, outline,
                                   Squircle(1, 0, plateW - 2, plateH, in, r));
      auto dRing = SquircleRingD2D(factory, outline,
                                   Squircle(0, 1, plateW, plateH - 2, r, in));
      rt->FillGeometry(dRing.get(), darkBrush.get());
      rt->FillGeometry(lRing.get(), lightBrush.get());
    }
  } else if (look.border == Border::Standard || look.border == Border::Custom) {
    Color line = mark;
    if (look.border == Border::Standard) {
      if (light)
        line.A = kStandardEdgeAlphaOnLight;
      line.A = scaledAlpha(line.A, look.borderOpacity);
    } else {
      auto [cr, cg, cb] = look.borderColor;
      line = Color{scaledAlpha(255, look.borderOpacity), cr, cg, cb};
    }
    float w =
        std::min((float)look.borderWidth, std::min(plateW, plateH) / 2.0f);
    float inner = std::max(0.0f, r - w);
    if (w > 0) {
      auto ring = SquircleRingD2D(
          factory, outline,
          Squircle(w, w, plateW - 2 * w, plateH - 2 * w, inner, inner));
      winrt::com_ptr<ID2D1SolidColorBrush> brush;
      winrt::check_hresult(
          rt->CreateSolidColorBrush(D2DColor(line), brush.put()));
      rt->FillGeometry(ring.get(), brush.get());
    }
  }
}

void DrawPlateGeometry(ID2D1RenderTarget *rt, ID2D1Factory *factory,
                       DockView const &v, float plateLeft, float plateW,
                       float plateH, Color fill, bool light) {
  DrawFrostedPlate(rt, factory, plateW, plateH, g_size.dockRadius, fill, light);

  Color mark = MarkColor(fill, light);
  Color divColor = mark;
  divColor.A = (uint8_t)std::lround(mark.A * kDividerOpacity);
  winrt::com_ptr<ID2D1SolidColorBrush> divBrush;
  winrt::check_hresult(
      rt->CreateSolidColorBrush(D2DColor(divColor), divBrush.put()));
  float inset = DividerInset();
  for (auto const &item : v.items) {
    if (!item.dividerAfter)
      continue;
    float dx = item.center + item.width / 2.0f + g_size.dividerLeft -
               g_size.gap / 2.0f + item.dividerShift - plateLeft;
    rt->FillRectangle(D2D1::RectF(dx - kDividerWidth / 2.0f, inset,
                                  dx + kDividerWidth / 2.0f, plateH - inset),
                      divBrush.get());
  }
}

bool DockHidden();
bool DockFullyHidden();

void UpdateDockVisuals(DockView &v, float extraLeft, float totalGrowth) {
  if (!v.dockHwnd || v.winWidthPx <= 0 || v.winHeightPx <= 0)
    return;

  if (v.items.empty() || DockFullyHidden()) {
    if (!v.lastPresentedEmpty && EnsureRenderTarget(v) && v.surface.dibBits) {
      std::memset(v.surface.dibBits, 0, (size_t)v.winWidthPx * v.winHeightPx * 4);
      PresentDockView(v);
      v.lastPresentedEmpty = true;
    }
    v.needsRedrawPlate = false;
    return;
  }

  float plateLeft = v.baseLeft - extraLeft;
  float plateW = v.baseWidth + totalGrowth;
  float plateH = g_size.dockHeight;
  bool plateMoved = std::fabs(plateLeft - v.left) > 0.05f ||
                    std::fabs(plateW - v.width) > 0.05f;
  bool hideMoved = std::fabs(v.hideY - v.renderedHideY) > 0.05f;

  if (!v.needsRedrawPlate && !plateMoved && !hideMoved && !v.lastPresentedEmpty)
    return;

  v.left = plateLeft;
  v.width = plateW;
  v.renderedHideY = v.hideY;
  v.needsRedrawPlate = false;

  Try(
      [&] {
        if (!EnsureRenderTarget(v))
          return;
        ID2D1Factory *factory = EnsureD2DFactory();
        ID2D1DCRenderTarget *rt = v.surface.rt.get();

        rt->BeginDraw();
        rt->SetDpi(96.0f * v.dpiScale, 96.0f * v.dpiScale);
        rt->SetTransform(D2D1::Matrix3x2F::Identity());
        rt->Clear(D2D1::ColorF(0, 0, 0, 0));

        bool light = false;
        Color fill = FrostedPlateFill(g_settings.dockLook, light);
        Color dotColor = MarkColor(fill, light);

        rt->SetTransform(
            D2D1::Matrix3x2F::Translation(plateLeft, v.top + v.hideY));
        DrawPlateGeometry(rt, factory, v, plateLeft, plateW, plateH, fill,
                          light);

        rt->SetTransform(D2D1::Matrix3x2F::Translation(0.0f, v.hideY));
        float iconBottomY = v.top + g_size.padY + g_size.icon;
        float dotY = v.top + g_size.dockHeight - g_size.padY * 0.4f;

        winrt::com_ptr<ID2D1SolidColorBrush> scratchBrush;
        auto fillBrush = [&](Color c) -> ID2D1SolidColorBrush * {
          if (!scratchBrush) {
            winrt::check_hresult(rt->CreateSolidColorBrush(
                D2DColor(c), scratchBrush.put()));
          } else {
            scratchBrush->SetColor(D2DColor(c));
          }
          return scratchBrush.get();
        };

        for (size_t i = 0; i < v.items.size(); i++) {
          auto const &item = v.items[i];
          float cx = item.center + item.shift;
          float dragDim =
              (g_dragging && g_dragView == &v && (int)i == g_dragIndex &&
               !item.isPower)
                  ? 0.7f
                  : 1.0f;

          if (item.isRunning && !g_dragging &&
              g_settings.indicators != Indicators::None &&
              item.progressState == 0) {
            if (g_settings.indicators == Indicators::Windows) {
              float w = item.isActive ? 16.0f : 6.0f;
              float h = 3.0f;
              Color c = item.isActive ? Color{255, 0x4C, 0xC2, 0xFF} : dotColor;
              if (item.isFlashing)
                c = Color{255, 0xFF, 0x99, 0x00};
              rt->FillRoundedRectangle(
                  D2D1::RoundedRect(
                      D2D1::RectF(cx - w / 2.0f, dotY - h / 2.0f,
                                  cx + w / 2.0f, dotY + h / 2.0f),
                      1.5f, 1.5f),
                  fillBrush(c));
            } else {
              Color c = dotColor;
              if (g_settings.indicators == Indicators::HybridDots) {
                if (item.isFlashing)
                  c = Color{255, 0xFF, 0x99, 0x00};
                else if (item.isActive)
                  c = Color{255, 0x4C, 0xC2, 0xFF};
              }
              rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, dotY), 2.0f, 2.0f),
                              fillBrush(c));
            }
          }

          if (CachedIcon const *ci = EnsureItemIcon(v, item)) {
            if (ID2D1Bitmap *bmp =
                    EnsureViewBitmap(v, ci->cacheKey, ci->image)) {
              float baseSz = g_size.icon * ci->imageScale;
              float scaledSz = baseSz * item.scale;
              float centerOffsetFromBottom = baseSz / 2.0f + g_size.icon / 2.0f;
              float left = cx - scaledSz / 2.0f;
              float top = iconBottomY - centerOffsetFromBottom * item.scale;
              rt->DrawBitmap(bmp,
                             D2D1::RectF(left, top, left + scaledSz,
                                         top + scaledSz),
                             dragDim, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            }
          }

          if (item.overlayIcon) {
            if (ID2D1Bitmap *obmp =
                    EnsureOverlayBitmap(v, item.key, item.overlayIcon)) {
              float bsz = g_size.icon * 0.42f * item.scale;
              float topY = iconBottomY - g_size.icon * item.scale;
              float left = cx + (g_size.icon * item.scale) * 0.5f - bsz;
              rt->DrawBitmap(obmp,
                             D2D1::RectF(left, topY, left + bsz, topY + bsz),
                             1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            }
          }

          if (item.progressState > 0) {
            float pw = g_size.icon * 0.75f;
            float ph = 3.0f;
            float fillW =
                pw * std::clamp(item.progressPct / 100.0f, 0.1f, 1.0f);
            Color pc{255, 0x10, 0xB9, 0x81};
            if (item.progressState == 4)
              pc = {255, 0xEF, 0x44, 0x44};
            else if (item.progressState == 8)
              pc = {255, 0xF5, 0x9E, 0x0B};
            float left = cx - pw / 2.0f;
            rt->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(left, dotY - ph / 2.0f,
                                              left + fillW, dotY + ph / 2.0f),
                                  1.5f, 1.5f),
                fillBrush(pc));
          }
        }

        HRESULT hr = rt->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) {
          v.overlayBitmaps.clear();
          v.itemBitmaps.clear();
          v.surface.rt = nullptr;
          v.needsRedrawPlate = true;
          return;
        }
        winrt::check_hresult(hr);
        PresentDockView(v);
        v.lastPresentedEmpty = false;
      },
      L"DrawDockLayered");
}

bool SameColor(Color a, Color b) {
  return a.A == b.A && a.R == b.R && a.G == b.G && a.B == b.B;
}

// =============================================================================
// NATIVE TASKBAR HIDING, AUTO-HIDE & MAXIMIZED WINDOW TRACKING
// =============================================================================

constexpr float kDockSlideMs = 250.0f;
constexpr int kDockHideTicks = 6;
constexpr UINT kMaximizedCheckMs = 50;
constexpr UINT kTraySettingMessage = WM_USER + 0x1CA;
constexpr WPARAM kTraySettingAutoHideGet = 3;
constexpr WPARAM kTraySettingAutoHideSet = 4;

bool g_managingAutoHide = false;
bool g_autoHideBefore = false;
bool g_dockRevealed = false;
float g_dockShown = 1.0f;
int g_dockAwayTicks = 0;
bool g_windowMaximized = false;

std::vector<HWINEVENTHOOK> g_windowEventHooks;
HWINEVENTHOOK g_windowDropHook = nullptr;
bool g_maximizedCheckPending = false;

struct AppBar {
  HWND hwnd;
  RECT rect;
};
std::vector<AppBar> g_appBars;

std::wstring UserValueName(PCWSTR name) {
  static std::wstring sid = [] {
    std::wstring result;
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
      return result;
    alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size = 0;
    PWSTR text = nullptr;
    if (GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size) &&
        ConvertSidToStringSidW(((TOKEN_USER *)buffer)->User.Sid, &text)) {
      result = text;
      LocalFree(text);
    }
    CloseHandle(token);
    return result;
  }();
  return std::wstring(name) + L"_" + sid;
}

void ApplyAutoHide() {
  HWND tb = FindTaskbar();
  if (!tb)
    return;
  if (!g_unloading) {
    if (!g_managingAutoHide) {
      g_autoHideBefore = SendMessageW(tb, kTraySettingMessage,
                                      kTraySettingAutoHideGet, 0) != 0;
      g_managingAutoHide = true;
    }
    SendMessageW(tb, kTraySettingMessage, kTraySettingAutoHideSet, TRUE);
  } else if (g_managingAutoHide) {
    SendMessageW(tb, kTraySettingMessage, kTraySettingAutoHideSet,
                 g_autoHideBefore);
    g_managingAutoHide = false;
  }
  Wh_SetIntValue(UserValueName(L"managingAutoHide").c_str(),
                 g_managingAutoHide);
  Wh_SetIntValue(UserValueName(L"autoHideBefore").c_str(), g_autoHideBefore);
}

void HideTaskbars() {
  ForEachTaskbarWindow([](HWND tb, bool) {
    if (g_unloading) {
      SetWindowRgn(tb, nullptr, TRUE);
      return;
    }
    RECT rgnBox{};
    if (GetWindowRgnBox(tb, &rgnBox) != NULLREGION) {
      HRGN empty = CreateRectRgn(0, 0, 0, 0);
      if (!SetWindowRgn(tb, empty, TRUE) && empty)
        DeleteObject(empty);
    }
  });
}

int StripHeight(UINT dpi) {
  float height = std::max(g_size.bottomGap + g_size.dockHeight,
                          (float)kStockTaskbarHeight);
  return MulDiv((int)std::ceil(height), dpi, 96);
}

bool DockHides() {
  return g_settings.autoHide == AutoHide::On ||
         (g_settings.autoHide == AutoHide::Hybrid && g_windowMaximized);
}
bool DockHidden() { return DockHides() && !g_dockRevealed; }
bool DockFullyHidden() { return DockHidden() && g_dockShown <= 0.0f; }

void RevealDock(bool reveal) {
  g_dockAwayTicks = 0;
  if (reveal == g_dockRevealed)
    return;
  g_dockRevealed = reveal;
  if (!reveal) {
    g_pointerOver = false;
    DismissHoverPreview();
  }
  StartFrames();
}

void RemoveAppBars() {
  for (auto &bar : g_appBars) {
    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = bar.hwnd;
    SHAppBarMessage(ABM_REMOVE, &abd);
    DestroyWindow(bar.hwnd);
  }
  g_appBars.clear();
}

void AddAppBar(RECT const &rect) {
  HWND w = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kWindowClass,
                           L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                           ModuleInstance(), nullptr);
  if (!w)
    return;
  g_appBars.push_back({w, rect});
  APPBARDATA abd{sizeof(abd)};
  abd.hWnd = w;
  abd.uCallbackMessage = kAppBarMessage;
  SHAppBarMessage(ABM_NEW, &abd);
  abd.uEdge = ABE_BOTTOM;
  abd.rc = rect;
  SHAppBarMessage(ABM_QUERYPOS, &abd);
  abd.rc.top = abd.rc.bottom - (rect.bottom - rect.top);
  SHAppBarMessage(ABM_SETPOS, &abd);
}

void UpdateAppBars() {
  std::vector<RECT> want;
  if (!g_unloading && g_settings.autoHide == AutoHide::Off) {
    ForEachTaskbarWindow([&want](HWND tb, bool) {
      HMONITOR mon = MonitorFromWindow(tb, MONITOR_DEFAULTTONEAREST);
      MONITORINFO mi{sizeof(mi)};
      UINT dx, dy;
      if (GetMonitorInfoW(mon, &mi) &&
          SUCCEEDED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy))) {
        RECT r = mi.rcMonitor;
        r.top = r.bottom - StripHeight(dy);
        want.push_back(r);
      }
    });
  }
  if (want.size() == g_appBars.size() &&
      std::equal(want.begin(), want.end(), g_appBars.begin(),
                 [](RECT const &a, AppBar const &b) {
                   return EqualRect(&a, &b.rect);
                 })) {
    return;
  }
  RemoveAppBars();
  for (auto const &r : want)
    AddAppBar(r);
}

void ScheduleOverWindows(bool autoHide) {
  if (g_unloading)
    return;
  if (autoHide)
    ApplyAutoHide();
  HWND w = EnsureModWindow();
  if (w)
    PostMessageW(w, kUpdateOverWindowsMessage, 0, 0);
}

bool IsAppWindow(HWND w) {
  if (!IsWindowVisible(w) || IsIconic(w))
    return false;
  if (GetWindowLongPtrW(w, GWL_EXSTYLE) & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE))
    return false;
  BOOL cloaked = FALSE;
  if (SUCCEEDED(
          DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
      cloaked) {
    return false;
  }
  WCHAR cls[64];
  if (!GetClassNameW(w, cls, ARRAYSIZE(cls)))
    return false;
  for (PCWSTR shell :
       {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow", kWindowClass, kDockClass, kPreviewClass,
        kPowerClass}) {
    if (!wcscmp(cls, shell))
      return false;
  }
  return true;
}

int TitleBarHeight(UINT dpi) {
  return GetSystemMetricsForDpi(SM_CYCAPTION, dpi) +
         GetSystemMetricsForDpi(SM_CYSIZEFRAME, dpi) +
         GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
}

DWORD IntegrityLevel(HANDLE token) {
  alignas(TOKEN_MANDATORY_LABEL)
      BYTE buf[sizeof(TOKEN_MANDATORY_LABEL) + SECURITY_MAX_SID_SIZE];
  DWORD sz = 0;
  if (!GetTokenInformation(token, TokenIntegrityLevel, buf, sizeof(buf), &sz))
    return 0;
  PSID sid = ((TOKEN_MANDATORY_LABEL *)buf)->Label.Sid;
  return *GetSidSubAuthority(sid, *GetSidSubAuthorityCount(sid) - 1);
}

bool IsAboveExplorer(HWND w) {
  static DWORD explorer = [] {
    HANDLE t = nullptr;
    DWORD lvl = OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &t)
                    ? IntegrityLevel(t)
                    : 0;
    if (t)
      CloseHandle(t);
    return lvl;
  }();
  DWORD pid = 0;
  GetWindowThreadProcessId(w, &pid);
  HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
  HANDLE tok = nullptr;
  bool above = !proc || !OpenProcessToken(proc, TOKEN_QUERY, &tok) ||
               IntegrityLevel(tok) > explorer;
  if (tok)
    CloseHandle(tok);
  if (proc)
    CloseHandle(proc);
  return above;
}

bool IsWindowMaximized() {
  struct Screen {
    RECT rect;
    LONG dockTop, lowest;
  };
  std::vector<Screen> screens;
  ForEachTaskbarWindow([&screens](HWND tb, bool) {
    HMONITOR mon = MonitorFromWindow(tb, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    UINT dx, dy;
    if (GetMonitorInfoW(mon, &mi) &&
        SUCCEEDED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy))) {
      LONG top = mi.rcMonitor.bottom - StripHeight(dy);
      screens.push_back({mi.rcMonitor, top, top - TitleBarHeight(dy)});
    }
  });
  struct Search {
    std::vector<Screen> *screens;
    bool found = false;
  } search{&screens};
  EnumWindows(
      [](HWND w, LPARAM l) -> BOOL {
        auto &s = *(Search *)l;
        RECT r{};
        if (!IsAppWindow(w) ||
            (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r,
                                          sizeof(r))) &&
             !GetWindowRect(w, &r))) {
          return TRUE;
        }
        for (auto &sc : *s.screens) {
          bool wide =
              r.left <= sc.rect.left + 1 && r.right >= sc.rect.right - 1;
          bool on = r.left < sc.rect.right && r.right > sc.rect.left;
          bool covered =
              wide && r.top < sc.dockTop && r.bottom >= sc.dockTop - 1;
          bool stuck = on && r.top > sc.lowest && r.top < sc.rect.bottom &&
                       IsAboveExplorer(w);
          if (covered || stuck) {
            s.found = true;
            return FALSE;
          }
        }
        return TRUE;
      },
      (LPARAM)&search);
  return search.found;
}

void UpdateCursorPollTimer() {
  HWND w = g_modWindow;
  if (!w)
    return;
  if (!g_unloading && DockHides())
    SetTimer(w, kPollTimer, 80, nullptr);
  else
    KillTimer(w, kPollTimer);
}

void CheckWindowMaximized() {
  g_maximizedCheckPending = false;
  if (g_unloading || g_settings.autoHide != AutoHide::Hybrid)
    return;
  bool max = IsWindowMaximized();
  if (max == g_windowMaximized)
    return;
  g_windowMaximized = max;
  g_dockRevealed = max && g_pointerOver;
  g_dockAwayTicks = 0;
  UpdateCursorPollTimer();
  StartFrames();
}

void ScheduleMaximizedCheck() {
  if (g_maximizedCheckPending || g_windowEventHooks.empty())
    return;
  HWND w = g_modWindow;
  g_maximizedCheckPending =
      w && SetTimer(w, kMaximizedCheckTimer, kMaximizedCheckMs, nullptr);
}

void CALLBACK OnWindowEvent(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject,
                            LONG idChild, DWORD, DWORD) {
  if (!g_unloading && hwnd && idObject == OBJID_WINDOW &&
      idChild == CHILDID_SELF) {
    ScheduleMaximizedCheck();
  }
}

void WatchWindows(bool watch) {
  if (watch == !g_windowEventHooks.empty())
    return;
  if (!watch) {
    for (HWINEVENTHOOK h : g_windowEventHooks)
      UnhookWinEvent(h);
    g_windowEventHooks.clear();
    return;
  }
  constexpr std::pair<DWORD, DWORD> kEvents[] = {
      {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
      {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
      {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
      {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
      {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED},
  };
  for (auto [f, l] : kEvents) {
    if (HWINEVENTHOOK h = SetWinEventHook(f, l, nullptr, OnWindowEvent, 0, 0,
                                          WINEVENT_OUTOFCONTEXT)) {
      g_windowEventHooks.push_back(h);
    }
  }
}

void KeepTitleBarAboveDock(HWND w) {
  RECT r{};
  if (!IsAppWindow(w) || IsZoomed(w) ||
      (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r,
                                    sizeof(r))) &&
       !GetWindowRect(w, &r))) {
    return;
  }
  HMONITOR mon =
      MonitorFromPoint({(r.left + r.right) / 2, r.top}, MONITOR_DEFAULTTONULL);
  bool docked = false;
  ForEachTaskbarWindow([&](HWND tb, bool) {
    docked = docked || MonitorFromWindow(tb, MONITOR_DEFAULTTONEAREST) == mon;
  });
  MONITORINFO mi{sizeof(mi)};
  UINT dx, dy;
  RECT wr{};
  if (!mon || !docked || !GetMonitorInfoW(mon, &mi) ||
      FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy)) ||
      !GetWindowRect(w, &wr)) {
    return;
  }
  LONG lowest = mi.rcMonitor.bottom - StripHeight(dy) - TitleBarHeight(dy);
  if (r.top <= lowest)
    return;
  SetWindowPos(w, nullptr, wr.left, wr.top - (r.top - lowest), 0, 0,
               SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
}

void CALLBACK OnWindowDropped(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject,
                              LONG idChild, DWORD, DWORD) {
  if (!g_unloading && hwnd && idObject == OBJID_WINDOW &&
      idChild == CHILDID_SELF) {
    Try([&] { KeepTitleBarAboveDock(hwnd); });
  }
}

void WatchWindowDrops(bool watch) {
  if (watch == (g_windowDropHook != nullptr))
    return;
  if (!watch) {
    UnhookWinEvent(g_windowDropHook);
    g_windowDropHook = nullptr;
    return;
  }
  g_windowDropHook =
      SetWinEventHook(EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND,
                      nullptr, OnWindowDropped, 0, 0, WINEVENT_OUTOFCONTEXT);
}

bool IsFlyout(HWND hwnd, bool popups) {
  HWND root = hwnd ? GetAncestor(hwnd, GA_ROOT) : nullptr;
  WCHAR cls[96];
  if (!root || !GetClassNameW(root, cls, ARRAYSIZE(cls)))
    return false;
  for (PCWSTR notFlyout : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
                           L"Progman", L"WorkerW", kDockClass}) {
    if (!wcscmp(cls, notFlyout))
      return false;
  }
  for (PCWSTR flyout : {L"#32768", L"TaskListThumbnailWnd", kPreviewClass,
                        kPowerClass, L"NotifyIconOverflowWindow",
                        L"ClockFlyoutWindow", L"Windows.UI.Core.CoreWindow",
                        L"ControlCenterWindow", L"DV2ControlHost"}) {
    if (!wcscmp(cls, flyout))
      return true;
  }
  DWORD pid = 0;
  GetWindowThreadProcessId(root, &pid);
  if (HANDLE proc =
          OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
    WCHAR path[MAX_PATH];
    DWORD sz = ARRAYSIZE(path);
    bool shell = false;
    if (QueryFullProcessImageNameW(proc, 0, path, &sz)) {
      PCWSTR file = wcsrchr(path, L'\\');
      file = file ? file + 1 : path;
      shell = !_wcsicmp(file, L"ShellExperienceHost.exe") ||
              !_wcsicmp(file, L"SearchApp.exe") ||
              !_wcsicmp(file, L"StartMenuExperienceHost.exe");
    }
    CloseHandle(proc);
    if (shell)
      return true;
  }
  if (!popups)
    return false;
  LONG_PTR style = GetWindowLongPtrW(root, GWL_STYLE);
  LONG_PTR ex = GetWindowLongPtrW(root, GWL_EXSTYLE);
  return (ex & WS_EX_TOPMOST) && (style & WS_POPUP) && !(style & WS_CAPTION);
}

bool FullScreenAppOn(HMONITOR monitor, RECT const &m) {
  QUERY_USER_NOTIFICATION_STATE state{};
  if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
      state == QUNS_PRESENTATION_MODE) {
    return true;
  }
  HWND w = GetForegroundWindow();
  if (!w || !IsAppWindow(w) ||
      MonitorFromWindow(w, MONITOR_DEFAULTTONULL) != monitor) {
    return false;
  }
  if ((GetWindowLongPtrW(w, GWL_STYLE) & WS_CAPTION) == WS_CAPTION)
    return false;
  RECT r{};
  return GetWindowRect(w, &r) && r.left <= m.left && r.top <= m.top &&
         r.right >= m.right && r.bottom >= m.bottom;
}

bool DockSpanOnMonitor(HMONITOR monitor, LONG &left, LONG &right) {
  for (auto const &v : g_dockViews) {
    if (v.monitor != monitor || v.baseWidth <= 0)
      continue;
    RECT wr{};
    if (!v.dockHwnd || !GetWindowRect(v.dockHwnd, &wr))
      continue;
    left = wr.left + (LONG)std::lround(v.baseLeft * v.dpiScale);
    right =
        wr.left + (LONG)std::lround((v.baseLeft + v.baseWidth) * v.dpiScale);
    return true;
  }
  return false;
}

void UpdatePolling() {
  HWND w = EnsureModWindow();
  if (!w)
    return;
  bool autoHide = g_settings.autoHide != AutoHide::Off;
  if (!autoHide)
    g_dockRevealed = false;
  bool hybrid = g_settings.autoHide == AutoHide::Hybrid && !g_unloading;
  if (!hybrid)
    g_windowMaximized = false;
  WatchWindows(hybrid);
  if (hybrid)
    ScheduleMaximizedCheck();
  WatchWindowDrops(hybrid);
  UpdateCursorPollTimer();
}

void OnPollTimer() {
  POINT p{};
  if (g_unloading || !DockHides() || !GetCursorPos(&p))
    return;
  HMONITOR monitor = MonitorFromPoint(p, MONITOR_DEFAULTTONEAREST);
  MONITORINFO mi{sizeof(mi)};
  if (!GetMonitorInfoW(monitor, &mi))
    return;
  RECT const &m = mi.rcMonitor;
  UINT dx = 96, dy = 96;
  GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dx, &dy);

  bool bottom = p.y >= m.bottom - 3;
  bool held = ((GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON)) &
               0x8000) != 0;
  bool fullscreen = bottom && FullScreenAppOn(monitor, m);

  LONG left = 0, right = 0;
  bool inSpan =
      DockSpanOnMonitor(monitor, left, right) && p.x >= left && p.x <= right;
  if (!g_dockRevealed) {
    if (inSpan && bottom && !fullscreen)
      RevealDock(true);
  } else {
    bool nearDock = inSpan && p.y >= m.bottom - StripHeight(dy);
    if (nearDock || g_pointerOver || held || g_oleDragging ||
        IsPreviewShelfKeepingDock(p) || IsPowerPanelKeepingDock(p) ||
        IsFlyout(WindowFromPoint(p), true) ||
        IsFlyout(GetForegroundWindow(), false)) {
      g_dockAwayTicks = 0;
    } else if (++g_dockAwayTicks >= kDockHideTicks) {
      RevealDock(false);
    }
  }
}

// =============================================================================
// FRAME LOOP (VSYNC PACED VIA DWMFLUSH)
// =============================================================================

std::atomic<bool> g_frameRunning = false;
std::atomic<bool> g_vsyncStop = false;
HANDLE g_vsyncThread = nullptr;
HANDLE g_vsyncEvent = nullptr;
std::chrono::steady_clock::time_point g_lastFrame;

DWORD WINAPI VsyncThreadProc(LPVOID) {
  while (!g_vsyncStop) {
    if (!g_frameRunning) {
      WaitForSingleObject(g_vsyncEvent, INFINITE);
      continue;
    }
    DwmFlush();
    if (g_vsyncStop || !g_frameRunning)
      continue;
    if (HWND w = g_modWindow)
      PostMessageW(w, kFrameMessage, 0, 0);
  }
  return 0;
}

void EnsureVsyncThread() {
  if (g_vsyncThread || g_unloading)
    return;
  g_vsyncEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  g_vsyncStop = false;
  g_vsyncThread =
      CreateThread(nullptr, 0, VsyncThreadProc, nullptr, 0, nullptr);
}

void ShutdownVsyncThread() {
  g_frameRunning = false;
  g_vsyncStop = true;
  if (g_vsyncEvent)
    SetEvent(g_vsyncEvent);
  if (g_vsyncThread) {
    WaitForSingleObject(g_vsyncThread, INFINITE);
    CloseHandle(g_vsyncThread);
    g_vsyncThread = nullptr;
  }
  if (g_vsyncEvent) {
    CloseHandle(g_vsyncEvent);
    g_vsyncEvent = nullptr;
  }
}

void StartFrames() {
  if (g_unloading)
    return;
  EnsureVsyncThread();
  if (!g_frameRunning.exchange(true)) {
    g_lastFrame = std::chrono::steady_clock::now();
    if (g_vsyncEvent)
      SetEvent(g_vsyncEvent);
  }
  if (!g_vsyncThread) {
    if (HWND mw = g_modWindow)
      SetTimer(mw, kFrameFallbackTimer, 16, nullptr);
  }
}

void StopFrames() {
  g_frameRunning = false;
  if (HWND mw = g_modWindow)
    KillTimer(mw, kFrameFallbackTimer);
}

DockItemData const *FindHoverItem(DockView const &v, float pointerX) {
  for (auto const &item : v.items) {
    float x = item.center + item.shift;
    if (std::fabs(pointerX - x) <= item.width * item.scale / 2.0f)
      return &item;
  }
  return nullptr;
}

void UpdateDockLabel(DockView *v) {
  if (!g_settings.tooltips || !v || !g_pointerOver || g_dragging ||
      g_labelSuppressed || DockHidden() || !v->dockHwnd) {
    return HideLabel();
  }
  RECT wr{};
  if (!GetWindowRect(v->dockHwnd, &wr))
    return HideLabel();
  DockItemData const *item = FindHoverItem(*v, g_pointerX);
  if (!item)
    return HideLabel();
  float x = item->center + item->shift;
  float bottom = v->top + g_size.padY + g_size.icon;
  float tipY = std::min(bottom - g_size.icon * item->scale - kLabelGap,
                        v->top - kLabelDockGap);
  POINT tip{wr.left + (LONG)std::lround(x * v->dpiScale),
            wr.top + (LONG)std::lround((tipY + v->hideY) * v->dpiScale)};
  DrawLabel(item->label, tip, v->dpiScale);
}

void OnFrame() {
  if (g_unloading)
    return;
  auto now = std::chrono::steady_clock::now();
  float dt =
      std::min(std::chrono::duration<float>(now - g_lastFrame).count(), 0.1f);
  g_lastFrame = now;
  float alpha = 1.0f;
  if (g_settings.animationMs > 0) {
    alpha = 1.0f - std::exp(-dt / (g_settings.animationMs / 3000.0f));
  }

  for (auto &v : g_dockViews) {
    if (v.needsIconSync)
      SyncDockItems(v);
  }

  bool settled = true;
  float shownTarget = DockHidden() ? 0.0f : 1.0f;
  if (g_dockShown != shownTarget) {
    float step = dt * 1000.0f / kDockSlideMs;
    g_dockShown = std::clamp(
        g_dockShown + (shownTarget > g_dockShown ? step : -step), 0.0f, 1.0f);
    if (g_dockShown != shownTarget)
      settled = false;
  }
  float eased = g_dockShown * g_dockShown * (3.0f - 2.0f * g_dockShown);
  float hideY = std::round((1.0f - eased) *
                           (g_size.bottomGap + g_size.dockHeight + 2.0f));

  for (auto &v : g_dockViews) {
    bool over =
        g_pointerOver && g_hoverView == &v && !g_dragging && !DockHidden();
    std::vector<float> scales(v.items.size(), 1.0f);
    for (size_t i = 0; i < v.items.size(); i++) {
      auto &item = v.items[i];
      float d = std::fabs(g_pointerX - item.center);
      float target = 1.0f;
      if (over && d < g_size.radius) {
        float k = (std::cos(d / g_size.radius * 3.14159265f) + 1.0f) / 2.0f;
        target = 1.0f + (g_settings.scale - 1.0f) * k;
      }
      float s = item.scale + (target - item.scale) * alpha;
      if (std::fabs(target - s) < 0.001f)
        s = target;
      else
        settled = false;
      scales[i] = s;
    }

    float total = 0;
    for (size_t i = 0; i < v.items.size(); i++) {
      total += (scales[i] - 1.0f) * v.items[i].width;
    }

    float extraLeft = 0;
    if (&v == g_hoverView) {
      bool anchorWas = g_anchorLeftEnd;
      if (over && !v.items.empty()) {
        auto &first = v.items.front();
        auto &last = v.items.back();
        float middle =
            (first.center - first.width / 2 + last.center + last.width / 2) / 2;
        g_anchorLeftEnd = g_pointerX > middle;
        g_maxGrowth = std::max(g_maxGrowth, total);
      } else if (g_lastGrowth > 0) {
        g_maxGrowth *= total / g_lastGrowth;
      } else {
        g_maxGrowth = total;
      }
      g_lastGrowth = total;
      auto growLeftFor = [&](bool leftEnd) {
        return leftEnd ? g_maxGrowth / 2.0f : total - g_maxGrowth / 2.0f;
      };
      if (g_anchorLeftEnd != anchorWas) {
        g_growLeftEase += growLeftFor(anchorWas) - growLeftFor(g_anchorLeftEnd);
      }
      g_growLeftEase *= 1.0f - alpha;
      if (std::fabs(g_growLeftEase) < 0.05f)
        g_growLeftEase = 0;
      else
        settled = false;
      extraLeft = growLeftFor(g_anchorLeftEnd) + g_growLeftEase;
    }

    float before = 0;
    for (size_t i = 0; i < v.items.size(); i++) {
      auto &item = v.items[i];
      float extra = (scales[i] - 1.0f) * item.width;
      float shift = before + extra / 2.0f - extraLeft;
      if (g_dragging && g_dragView == &v && (int)i == g_dragIndex &&
          !item.isPower) {
        shift = g_dragCurrentX - g_dragStartX;
      }
      before += extra;
      if (std::fabs(item.scale - scales[i]) > 0.0005f ||
          std::fabs(item.shift - shift) > 0.05f) {
        v.needsRedrawPlate = true;
      }
      item.scale = scales[i];
      item.shift = shift;
      item.dividerShift = before - extraLeft;
    }

    if (std::fabs(v.hideY - hideY) > 0.05f) {
      v.hideY = hideY;
      v.needsRedrawPlate = true;
    }
    UpdateDockVisuals(v, extraLeft, total);
  }

  UpdateDockLabel(g_hoverView);
  bool previewSettled = StepPreviewShelf(dt, alpha);
  bool powerSettled = StepPowerPanel(dt, alpha);
  if (settled && previewSettled && powerSettled)
    StopFrames();
}

// =============================================================================
// DOCK WINDOWS & INPUT FORWARDING
// =============================================================================

int HitTestItem(DockView const &v, float x, float y);

bool ResolveDropTarget(DockView const &v, TaskListInstance &outTl) {
  if (auto tl = FindTaskListForView(v);
      tl && tl->dropTarget && IsWindow(tl->listHwnd)) {
    outTl = *tl;
    return true;
  }
  for (auto const &tl : g_taskLists) {
    if (!tl.isMulti && tl.dropTarget && IsWindow(tl.listHwnd)) {
      outTl = tl;
      return true;
    }
  }
  for (auto const &tl : g_taskLists) {
    if (tl.dropTarget && IsWindow(tl.listHwnd)) {
      outTl = tl;
      return true;
    }
  }
  return false;
}

POINTL MapDockDropPoint(DockView const &v, HWND listHwnd, void *ui,
                        HMONITOR tlMonitor, bool isMulti, POINTL screenPt) {
  RECT listRc{};
  if (!listHwnd || !GetWindowRect(listHwnd, &listRc) ||
      listRc.right <= listRc.left || listRc.bottom <= listRc.top) {
    return screenPt;
  }
  LONG midY = (listRc.top + listRc.bottom) / 2;
  RECT dockRc{};
  if (!v.dockHwnd || !GetWindowRect(v.dockHwnd, &dockRc))
    return {std::max(listRc.left + 2, listRc.right - 8), midY};

  float clientX = (screenPt.x - dockRc.left) / v.dpiScale;
  float clientY = (screenPt.y - dockRc.top) / v.dpiScale;
  int hitIdx = HitTestItem(v, clientX, clientY);
  auto getIconRect = isMulti && CTaskListWndMulti_GetTaskbarIconRect_Addr
                         ? CTaskListWndMulti_GetTaskbarIconRect_Addr
                         : CTaskListWnd_GetTaskbarIconRect_Addr;
  if (ui && tlMonitor == v.monitor && getIconRect && hitIdx >= 0 &&
      hitIdx < (int)v.items.size() && !v.items[hitIdx].isPower &&
      v.items[hitIdx].group) {
    RECT btnRc{};
    if (SUCCEEDED(getIconRect(ui, v.items[hitIdx].group, v.items[hitIdx].item,
                              &btnRc)) &&
        btnRc.right > btnRc.left && btnRc.bottom > btnRc.top) {
      return {(btnRc.left + btnRc.right) / 2,
              (btnRc.top + btnRc.bottom) / 2};
    }
  }
  return {std::max(listRc.left + 2, listRc.right - 8), midY};
}

class DockDropTarget final : public IDropTarget {
  std::atomic<ULONG> m_ref{1};
  DockView *m_view = nullptr;
  IDropTarget *m_activeTarget = nullptr;
  HWND m_activeListHwnd = nullptr;
  void *m_activeUi = nullptr;
  HMONITOR m_activeMonitor = nullptr;
  bool m_activeIsMulti = false;

  void ReleaseTarget() {
    if (m_activeTarget) {
      IDropTarget *dt = m_activeTarget;
      m_activeTarget = nullptr;
      dt->Release();
    }
    m_activeListHwnd = nullptr;
    m_activeUi = nullptr;
    m_activeMonitor = nullptr;
    m_activeIsMulti = false;
  }

  void HoverAtScreenPoint(POINTL pt) {
    if (m_view && m_view->dockHwnd && !m_view->items.empty()) {
      RECT wr{};
      if (GetWindowRect(m_view->dockHwnd, &wr)) {
        g_hoverView = m_view;
        g_pointerX = (pt.x - wr.left) / m_view->dpiScale;
        g_pointerOver = true;
      }
    }
    g_oleDragging = true;
    g_dockAwayTicks = 0;
    RevealDock(true);
    StartFrames();
  }

  void EndOleDragUi() {
    g_oleDragging = false;
    g_pointerOver = false;
    StartFrames();
  }

public:
  explicit DockDropTarget(DockView *view) : m_view(view) {}

  void Invalidate() {
    if (m_activeTarget) {
      m_activeTarget->DragLeave();
      ReleaseTarget();
    }
    m_view = nullptr;
  }

  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv)
      return E_POINTER;
    if (riid == __uuidof(IUnknown) || riid == __uuidof(IDropTarget)) {
      *ppv = static_cast<IDropTarget *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }

  ULONG STDMETHODCALLTYPE AddRef() override { return ++m_ref; }

  ULONG STDMETHODCALLTYPE Release() override {
    ULONG c = --m_ref;
    if (c == 0)
      delete this;
    return c;
  }

  HRESULT STDMETHODCALLTYPE DragEnter(IDataObject *pDataObj, DWORD grfKeyState,
                                      POINTL pt, DWORD *pdwEffect) override {
    if (!pdwEffect)
      return E_INVALIDARG;
    if (!m_view || g_unloading) {
      *pdwEffect = DROPEFFECT_NONE;
      return E_UNEXPECTED;
    }
    if (m_activeTarget) {
      m_activeTarget->DragLeave();
      ReleaseTarget();
    }
    HoverAtScreenPoint(pt);

    TaskListInstance dropTl;
    if (!ResolveDropTarget(*m_view, dropTl)) {
      *pdwEffect = DROPEFFECT_NONE;
      return S_OK;
    }
    m_activeListHwnd = dropTl.listHwnd;
    m_activeUi = dropTl.ui;
    m_activeMonitor = dropTl.monitor;
    m_activeIsMulti = dropTl.isMulti;

    POINTL mapped = MapDockDropPoint(*m_view, m_activeListHwnd, m_activeUi,
                                     m_activeMonitor, m_activeIsMulti, pt);
    DWORD effect = *pdwEffect;
    HRESULT hr =
        dropTl.dropTarget->DragEnter(pDataObj, grfKeyState, mapped, &effect);
    if (SUCCEEDED(hr)) {
      m_activeTarget = dropTl.dropTarget;
      m_activeTarget->AddRef();
      *pdwEffect = effect;
    } else {
      ReleaseTarget();
      *pdwEffect = DROPEFFECT_NONE;
    }
    return hr;
  }

  HRESULT STDMETHODCALLTYPE DragOver(DWORD grfKeyState, POINTL pt,
                                     DWORD *pdwEffect) override {
    if (!pdwEffect)
      return E_INVALIDARG;
    if (!m_view || g_unloading) {
      *pdwEffect = DROPEFFECT_NONE;
      ReleaseTarget();
      EndOleDragUi();
      return S_OK;
    }
    HoverAtScreenPoint(pt);
    if (!m_activeTarget || !IsWindow(m_activeListHwnd)) {
      *pdwEffect = DROPEFFECT_NONE;
      return S_OK;
    }
    POINTL mapped = MapDockDropPoint(*m_view, m_activeListHwnd, m_activeUi,
                                     m_activeMonitor, m_activeIsMulti, pt);
    return m_activeTarget->DragOver(grfKeyState, mapped, pdwEffect);
  }

  HRESULT STDMETHODCALLTYPE DragLeave() override {
    if (m_activeTarget)
      m_activeTarget->DragLeave();
    ReleaseTarget();
    EndOleDragUi();
    return S_OK;
  }

  HRESULT STDMETHODCALLTYPE Drop(IDataObject *pDataObj, DWORD grfKeyState,
                                 POINTL pt, DWORD *pdwEffect) override {
    if (!pdwEffect)
      return E_INVALIDARG;
    HRESULT hr = S_OK;
    if (m_view && !g_unloading && m_activeTarget && IsWindow(m_activeListHwnd)) {
      POINTL mapped = MapDockDropPoint(*m_view, m_activeListHwnd, m_activeUi,
                                       m_activeMonitor, m_activeIsMulti, pt);
      hr = m_activeTarget->Drop(pDataObj, grfKeyState, mapped, pdwEffect);
    } else {
      *pdwEffect = DROPEFFECT_NONE;
    }
    ReleaseTarget();
    EndOleDragUi();
    for (auto &dv : g_dockViews)
      dv.needsIconSync = true;
    RequestDockSync();
    return hr;
  }
};

void CleanupDockView(DockView &v) {
  if (v.dockHwnd) {
    RevokeDragDrop(v.dockHwnd);
    DestroyWindow(v.dockHwnd);
    v.dockHwnd = nullptr;
  }
  if (v.dropTarget) {
    v.dropTarget->Invalidate();
    v.dropTarget->Release();
    v.dropTarget = nullptr;
  }
}

void EnsureDockViews() {
  Try(
      [&] {
        RegisterWindowClasses();
        std::vector<HWND> taskbars;
        ForEachTaskbarWindow([&](HWND tb, bool) { taskbars.push_back(tb); });

        g_dockViews.remove_if([&](DockView &v) {
          if (std::find(taskbars.begin(), taskbars.end(), v.taskbarHwnd) !=
              taskbars.end()) {
            return false;
          }
          CleanupDockView(v);
          if (g_hoverView == &v)
            g_hoverView = nullptr;
          if (g_dragView == &v) {
            g_dragView = nullptr;
            g_dragging = false;
            g_dragIndex = -1;
          }
          return true;
        });

        for (HWND tb : taskbars) {
          HMONITOR mon = MonitorFromWindow(tb, MONITOR_DEFAULTTONEAREST);
          MONITORINFO mi{sizeof(mi)};
          UINT dx = 96, dy = 96;
          if (!GetMonitorInfoW(mon, &mi) ||
              FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy))) {
            continue;
          }
          float scale = dy / 96.0f;
          int w = mi.rcMonitor.right - mi.rcMonitor.left;
          int h = (int)std::ceil(g_taskbarHeight * scale);
          int x = mi.rcMonitor.left;
          int y = mi.rcMonitor.bottom - h;

          DockView *existing = nullptr;
          for (auto &v : g_dockViews) {
            if (v.taskbarHwnd == tb) {
              existing = &v;
              break;
            }
          }
          if (!existing) {
            auto &v = g_dockViews.emplace_back();
            v.monitor = mon;
            v.taskbarHwnd = tb;
            v.dpiScale = scale;
            v.monitorRect = mi.rcMonitor;
            v.winWidthPx = w;
            v.winHeightPx = h;
            v.dockHwnd = CreateWindowExW(
                WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
                    WS_EX_NOACTIVATE,
                kDockClass, L"", WS_POPUP | WS_VISIBLE, x, y, w, h, nullptr,
                nullptr, ModuleInstance(), &v);
            if (!v.dockHwnd) {
              g_dockViews.pop_back();
              continue;
            }
            v.dropTarget = new DockDropTarget(&v);
            if (FAILED(RegisterDragDrop(v.dockHwnd, v.dropTarget))) {
              v.dropTarget->Invalidate();
              v.dropTarget->Release();
              v.dropTarget = nullptr;
            }

            float eased =
                g_dockShown * g_dockShown * (3.0f - 2.0f * g_dockShown);
            v.hideY = std::round((1.0f - eased) *
                                 (g_size.bottomGap + g_size.dockHeight + 2.0f));
            SyncDockItems(v);
            v.needsRedrawPlate = true;
          } else {
            existing->monitor = mon;
            existing->dpiScale = scale;
            existing->monitorRect = mi.rcMonitor;
            if (existing->winWidthPx != w || existing->winHeightPx != h) {
              existing->winWidthPx = w;
              existing->winHeightPx = h;
              if (existing->dockHwnd) {
                SetWindowPos(existing->dockHwnd, HWND_TOPMOST, x, y, w, h,
                             SWP_NOACTIVATE | SWP_SHOWWINDOW);
              }
              existing->needsIconSync = true;
              existing->needsRedrawPlate = true;
            }
          }
        }
        StartFrames();
      },
      L"EnsureDockViews");
}

void DestroyDockViews() {
  for (auto &v : g_dockViews)
    CleanupDockView(v);
  g_dockViews.clear();
  g_hoverView = g_dragView = nullptr;
  g_dragging = false;
  g_oleDragging = false;
  g_dragIndex = -1;
}

int HitTestItem(DockView const &v, float x, float y) {
  if (DockHidden() || y < 0 || y > v.winHeightPx / v.dpiScale)
    return -1;
  for (int i = 0; i < (int)v.items.size(); i++) {
    auto const &item = v.items[i];
    float cx = item.center + item.shift;
    float halfW = item.width * item.scale / 2.0f;
    float itemBottom = v.top + g_size.padY + g_size.icon;
    float itemTop = itemBottom - g_size.icon * item.scale - 4.0f;
    if (x >= cx - halfW && x <= cx + halfW && y >= itemTop &&
        y <= v.top + g_size.dockHeight) {
      return i;
    }
  }
  return -1;
}

constexpr float kThumbGap = 8.0f;

struct ThumbAnchor {
  bool active = false;
  HMONITOR monitor = nullptr;
  void *group = nullptr;
  LONG anchorX = 0;
  LONG anchorTopY = 0;
};

ThumbAnchor g_thumbAnchor;
HWND g_thumbHwnd = nullptr;
int g_thumbDisplayDepth = 0;

struct ThumbDepthGuard {
  int &depth;
  explicit ThumbDepthGuard(int &d) : depth(d) { ++depth; }
  ~ThumbDepthGuard() { --depth; }
};

HWND g_hoverPreviewViewHwnd = nullptr;
void *g_hoverPreviewTargetGroup = nullptr;
void *g_hoverPreviewShownGroup = nullptr;
bool g_thumbFromClick = false;

bool IsThumbWindowHandle(HWND hwnd) {
  if (!hwnd || !IsWindow(hwnd))
    return false;
  HWND root = GetAncestor(hwnd, GA_ROOT);
  if (!root)
    root = hwnd;
  if (g_thumbHwnd && (hwnd == g_thumbHwnd || root == g_thumbHwnd))
    return true;
  WCHAR cls[64] = {};
  return GetClassNameW(root, cls, ARRAYSIZE(cls)) &&
         !wcscmp(cls, L"TaskListThumbnailWnd");
}

bool IsCursorOverThumbWindow() {
  POINT pt{};
  if (!GetCursorPos(&pt))
    return false;
  if (IsThumbWindowHandle(WindowFromPoint(pt)))
    return true;
  if (g_thumbHwnd && IsWindow(g_thumbHwnd) && IsWindowVisible(g_thumbHwnd)) {
    RECT tr{};
    if (GetWindowRect(g_thumbHwnd, &tr) && PtInRect(&tr, pt))
      return true;
  }
  return false;
}

void KillHoverPreviewTimers() {
  if (HWND mw = g_modWindow) {
    KillTimer(mw, kHoverPreviewTimer);
    KillTimer(mw, kHoverDismissTimer);
  }
}

void DismissNativeThumbnails() {
  if (g_unloading)
    return;
  Try(
      [] {
        for (auto const &tl : g_taskLists) {
          if (!tl.ui || !CTaskListWnd_DismissHoverUI_Addr)
            continue;
          auto dismiss =
              tl.isMulti && CTaskListWndMulti_DismissHoverUI_Addr
                  ? CTaskListWndMulti_DismissHoverUI_Addr
                  : CTaskListWnd_DismissHoverUI_Addr;
          dismiss(tl.ui, 0);
        }
      },
      L"DismissNativeThumbnails");
}

bool ComputePreviewAnchor(DockView const &v, DockItemData const &item,
                          bool forHover, LONG &outX, LONG &outTopY) {
  if (!v.dockHwnd || (!item.group && !item.isPower))
    return false;
  RECT wr{};
  if (!GetWindowRect(v.dockHwnd, &wr))
    return false;
  float cx = item.center + item.shift;
  float iconBottomY = v.top + g_size.padY + g_size.icon;
  if (forHover && g_settings.tooltips && !g_labelSuppressed &&
      !item.label.empty()) {
    float tipY = std::min(iconBottomY - g_size.icon * item.scale - kLabelGap,
                          v.top - kLabelDockGap) +
                 v.hideY;
    int labelH = (int)std::round(kLabelHeight * v.dpiScale) +
                 (int)std::ceil(kLabelArrow * v.dpiScale) + 1;
    outTopY = wr.top + (LONG)std::lround(tipY * v.dpiScale) - labelH -
              (LONG)std::lround(kThumbGap * v.dpiScale);
  } else {
    float visualTop =
        std::min(v.top, iconBottomY - g_size.icon * item.scale) + v.hideY;
    outTopY =
        wr.top + (LONG)std::lround((visualTop - kThumbGap) * v.dpiScale);
  }
  outX = wr.left + (LONG)std::lround(cx * v.dpiScale);
  return true;
}

// =============================================================================
// MACOS-STYLE FROSTED GLASS PREVIEW SHELF
// =============================================================================

constexpr float kMacPreviewThumbH = 116.0f;
constexpr float kMacPreviewCardMinW = 148.0f;
constexpr float kMacPreviewCardMaxW = 228.0f;
constexpr float kMacPreviewCardPadX = 8.0f;
constexpr float kMacPreviewHeaderH = 30.0f;
constexpr float kMacPreviewCardBottom = 8.0f;
constexpr float kMacPreviewCardRadius = 11.0f;
constexpr float kMacPreviewShelfPadX = 12.0f;
constexpr float kMacPreviewShelfPadY = 12.0f;
constexpr float kMacPreviewCardGap = 10.0f;
constexpr float kMacPreviewShelfRadius = 16.0f;
constexpr float kMacPreviewCloseSize = 13.0f;
constexpr float kMacPreviewCloseHit = 20.0f;
constexpr float kMacPreviewScrollArrowW = 24.0f;
constexpr float kMacPreviewTitleFontSize = 12.5f;
constexpr float kMacPreviewFadeMs = 150.0f;

struct PreviewCard {
  HWND hwnd = nullptr;
  void *item = nullptr;
  winrt::com_ptr<IUnknown> itemRef;
  std::wstring title;
  std::wstring iconKey;
  HTHUMBNAIL dwmThumb = nullptr;
  SIZE srcSize{};
  bool isActive = false;
  float hoverScale = 1.0f;
  float closeHover = 0.0f;
  float x = 0, y = 0, w = 0, h = 0;
};

struct PreviewShelf {
  HWND hwnd = nullptr;
  HWND dockHwnd = nullptr;
  HWND taskbarHwnd = nullptr;
  HMONITOR monitor = nullptr;
  RECT monitorRect{};
  float dpiScale = 1.0f;
  void *group = nullptr;
  winrt::com_ptr<IUnknown> groupRef;
  std::wstring appKey;
  bool visible = false;
  bool sticky = false;
  bool forHover = true;
  bool pointerOver = false;
  int hoveredCard = -1;
  int hoveredClose = -1;
  int hoveredArrow = 0;
  int pressedCard = -1;
  int pressedClose = -1;
  int pressedArrow = 0;
  HWND fgAtOpen = nullptr;
  ULONGLONG leaveStartTick = 0;
  ULONGLONG closingCardTick = 0;

  float anchorCenterX = 0;
  float curCenterX = 0;
  float anchorBottomY = 0;
  float curBottomY = 0;
  float alpha = 0.0f;
  float targetAlpha = 0.0f;

  float shelfW = 0, shelfH = 0;
  float cardsTotalW = 0;
  float viewAreaLeft = 0, viewAreaW = 0;
  float scrollX = 0, targetScrollX = 0, maxScrollX = 0;
  int winLeftPx = 0, winTopPx = 0, winWidthPx = 0, winHeightPx = 0;
  bool needsLayout = true;
  bool needsRedraw = true;

  LayeredD2DSurface surface;
  std::unordered_map<std::wstring, winrt::com_ptr<ID2D1Bitmap>> bitmaps;
  std::vector<PreviewCard> cards;
};

[[clang::no_destroy]] PreviewShelf g_preview;
std::unordered_map<std::wstring, PixelImage> g_previewCardIcons;

void UnregisterPreviewThumb(PreviewCard &card) {
  if (card.dwmThumb) {
    DwmUnregisterThumbnail(card.dwmThumb);
    card.dwmThumb = nullptr;
  }
}

void ClearPreviewCards() {
  for (auto &c : g_preview.cards)
    UnregisterPreviewThumb(c);
  g_preview.cards.clear();
  g_preview.hoveredCard = g_preview.hoveredClose = -1;
  g_preview.hoveredArrow = 0;
  g_preview.pressedCard = g_preview.pressedClose = -1;
  g_preview.pressedArrow = 0;
}

HWND EnsurePreviewWindow() {
  if (g_preview.hwnd && IsWindow(g_preview.hwnd))
    return g_preview.hwnd;
  if (g_unloading || !RegisterWindowClasses())
    return nullptr;
  g_preview.hwnd = CreateWindowExW(
      WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
      kPreviewClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
      ModuleInstance(), nullptr);
  return g_preview.hwnd;
}

bool IsActivePreviewWindow(HWND cardHwnd, HWND fg) {
  if (!cardHwnd || !fg)
    return false;
  if (cardHwnd == fg)
    return true;
  if (GetAncestor(fg, GA_ROOTOWNER) == cardHwnd)
    return true;
  return GetWindow(fg, GW_OWNER) == cardHwnd;
}

std::wstring ReadPreviewCardTitle(DockItemData const &dockItem, void *taskItem,
                                  HWND hwnd) {
  WCHAR buf[256] = {};
  if (dockItem.group && taskItem && CTaskGroup_GetTitleText_Addr &&
      SUCCEEDED(CTaskGroup_GetTitleText_Addr(dockItem.group, taskItem, buf,
                                             ARRAYSIZE(buf))) &&
      buf[0]) {
    return buf;
  }
  if (hwnd && IsWindow(hwnd) && GetWindowTextW(hwnd, buf, ARRAYSIZE(buf)) &&
      buf[0]) {
    return buf;
  }
  return dockItem.label;
}

PixelImage const *FindOrLoadPreviewIcon(DockView const &v,
                                        DockItemData const &dockItem,
                                        HWND hwnd, std::wstring const &key) {
  if (auto it = g_previewCardIcons.find(key); it != g_previewCardIcons.end()) {
    return it->second ? &it->second : nullptr;
  }
  if (CachedIcon const *ci = EnsureItemIcon(v, dockItem); ci && ci->image) {
    return &g_previewCardIcons.emplace(key, ci->image).first->second;
  }
  if (hwnd && IsWindow(hwnd)) {
    if (PixelImage img = WindowIconPixels(
            hwnd, (int)std::ceil(32.0f * std::max(1.0f, v.dpiScale)))) {
      return &g_previewCardIcons.emplace(key, std::move(img)).first->second;
    }
  }
  return nullptr;
}

bool BuildPreviewCardsForItem(DockView const &v, DockItemData const &item,
                              bool preserveInteraction = false) {
  if (!EnsurePreviewWindow() || !item.tbGroup ||
      !CTaskBtnGroup_GetNumItems_Addr || !CTaskBtnGroup_GetTaskItem_Addr) {
    return false;
  }

  auto cardItemAt = [&](int idx) -> void * {
    return (idx >= 0 && idx < (int)g_preview.cards.size())
               ? g_preview.cards[idx].item
               : nullptr;
  };
  void *prevHoverItem = preserveInteraction ? cardItemAt(g_preview.hoveredCard)
                                            : nullptr;
  void *prevHoverClose =
      preserveInteraction ? cardItemAt(g_preview.hoveredClose) : nullptr;
  void *prevPressItem = preserveInteraction ? cardItemAt(g_preview.pressedCard)
                                            : nullptr;
  void *prevPressClose =
      preserveInteraction ? cardItemAt(g_preview.pressedClose) : nullptr;
  int prevHoverArrow = preserveInteraction ? g_preview.hoveredArrow : 0;
  int prevPressArrow = preserveInteraction ? g_preview.pressedArrow : 0;

  std::vector<PreviewCard> prevCards = std::move(g_preview.cards);
  g_preview.cards.clear();

  int numItems = CTaskBtnGroup_GetNumItems_Addr(item.tbGroup);
  if (numItems <= 0) {
    for (auto &c : prevCards)
      UnregisterPreviewThumb(c);
    return false;
  }

  HWND fg = GetForegroundWindow();
  for (int i = 0; i < numItems; i++) {
    void *tItem = CTaskBtnGroup_GetTaskItem_Addr(item.tbGroup, i);
    if (!tItem)
      continue;
    HWND cardHwnd = GetTaskItemWindow(tItem);
    if (cardHwnd && !IsWindow(cardHwnd))
      cardHwnd = nullptr;

    PreviewCard card;
    card.item = tItem;
    ((IUnknown *)tItem)->AddRef();
    card.itemRef.attach((IUnknown *)tItem);
    card.hwnd = cardHwnd;
    card.title = ReadPreviewCardTitle(item, tItem, cardHwnd);
    card.isActive = IsActivePreviewWindow(cardHwnd, fg);
    card.iconKey = item.key + L"#" +
                   std::to_wstring(cardHwnd ? (uintptr_t)cardHwnd : (uintptr_t)tItem);
    FindOrLoadPreviewIcon(v, item, cardHwnd, card.iconKey);

    for (auto &old : prevCards) {
      if (old.hwnd && old.hwnd == cardHwnd && old.dwmThumb) {
        card.dwmThumb = old.dwmThumb;
        card.srcSize = old.srcSize;
        card.hoverScale = old.hoverScale;
        card.closeHover = old.closeHover;
        old.dwmThumb = nullptr;
        break;
      }
    }
    if (!card.dwmThumb && cardHwnd && g_preview.hwnd) {
      if (SUCCEEDED(DwmRegisterThumbnail(g_preview.hwnd, cardHwnd,
                                         &card.dwmThumb)) &&
          card.dwmThumb) {
        DwmQueryThumbnailSourceSize(card.dwmThumb, &card.srcSize);
      } else {
        card.dwmThumb = nullptr;
      }
    } else if (card.dwmThumb &&
               (card.srcSize.cx <= 0 || card.srcSize.cy <= 0)) {
      DwmQueryThumbnailSourceSize(card.dwmThumb, &card.srcSize);
    }

    g_preview.cards.push_back(std::move(card));
  }

  for (auto &old : prevCards)
    UnregisterPreviewThumb(old);

  auto findCardByItem = [&](void *target) -> int {
    if (!target)
      return -1;
    for (int i = 0; i < (int)g_preview.cards.size(); i++) {
      if (g_preview.cards[i].item == target)
        return i;
    }
    return -1;
  };
  g_preview.hoveredCard = findCardByItem(prevHoverItem);
  g_preview.hoveredClose = findCardByItem(prevHoverClose);
  g_preview.pressedCard = findCardByItem(prevPressItem);
  g_preview.pressedClose = findCardByItem(prevPressClose);
  g_preview.hoveredArrow = preserveInteraction ? prevHoverArrow : 0;
  g_preview.pressedArrow = preserveInteraction ? prevPressArrow : 0;
  g_preview.needsLayout = true;
  g_preview.needsRedraw = true;
  return !g_preview.cards.empty();
}

void LayoutPreviewShelf() {
  if (g_preview.cards.empty()) {
    g_preview.shelfW = g_preview.shelfH = 0;
    g_preview.needsLayout = false;
    return;
  }

  float monW =
      std::max(320.0f, (g_preview.monitorRect.right - g_preview.monitorRect.left) /
                           g_preview.dpiScale);
  float maxShelfW = std::max(280.0f, monW - 24.0f);
  float cardH =
      kMacPreviewHeaderH + kMacPreviewThumbH + kMacPreviewCardBottom;
  float innerThumbMaxW = kMacPreviewCardMaxW - 2 * kMacPreviewCardPadX;
  float innerThumbMinW = kMacPreviewCardMinW - 2 * kMacPreviewCardPadX;

  float totalW = 0;
  for (size_t i = 0; i < g_preview.cards.size(); i++) {
    auto &c = g_preview.cards[i];
    float aspect =
        (c.srcSize.cx > 0 && c.srcSize.cy > 0)
            ? std::clamp((float)c.srcSize.cx / (float)c.srcSize.cy, 0.55f, 2.25f)
            : (16.0f / 10.0f);
    float thumbW =
        std::clamp(kMacPreviewThumbH * aspect, innerThumbMinW, innerThumbMaxW);
    c.w = thumbW + 2 * kMacPreviewCardPadX;
    c.h = cardH;
    totalW += c.w;
    if (i + 1 < g_preview.cards.size())
      totalW += kMacPreviewCardGap;
  }
  g_preview.cardsTotalW = totalW;

  if (totalW + 2 * kMacPreviewShelfPadX <= maxShelfW) {
    g_preview.shelfW = totalW + 2 * kMacPreviewShelfPadX;
    g_preview.viewAreaLeft = kMacPreviewShelfPadX;
    g_preview.viewAreaW = totalW;
    g_preview.maxScrollX = 0;
    g_preview.scrollX = g_preview.targetScrollX = 0;
  } else {
    g_preview.shelfW = maxShelfW;
    g_preview.viewAreaLeft = kMacPreviewShelfPadX + kMacPreviewScrollArrowW;
    g_preview.viewAreaW =
        std::max(100.0f, maxShelfW - 2 * (kMacPreviewShelfPadX +
                                          kMacPreviewScrollArrowW));
    g_preview.maxScrollX = std::max(0.0f, totalW - g_preview.viewAreaW);
    g_preview.scrollX = std::clamp(g_preview.scrollX, 0.0f, g_preview.maxScrollX);
    g_preview.targetScrollX =
        std::clamp(g_preview.targetScrollX, 0.0f, g_preview.maxScrollX);
  }

  g_preview.shelfH = cardH + 2 * kMacPreviewShelfPadY;
  float x = g_preview.viewAreaLeft;
  for (auto &c : g_preview.cards) {
    c.x = x;
    c.y = kMacPreviewShelfPadY;
    x += c.w + kMacPreviewCardGap;
  }
  g_preview.needsLayout = false;
  g_preview.needsRedraw = true;
}

void GetCardScaledBounds(PreviewCard const &c, float scrollX, float &l,
                         float &t, float &w, float &h) {
  float cx = c.x - scrollX + c.w / 2.0f;
  float cy = c.y + c.h / 2.0f;
  w = c.w * c.hoverScale;
  h = c.h * c.hoverScale;
  l = cx - w / 2.0f;
  t = cy - h / 2.0f;
}

D2D1_RECT_F GetCardCloseCenterAndRadius(float l, float t, float w,
                                        float &outCx, float &outCy) {
  outCx = l + w - 10.0f - kMacPreviewCloseSize / 2.0f;
  outCy = t + kMacPreviewHeaderH / 2.0f;
  float hr = kMacPreviewCloseHit / 2.0f;
  return D2D1::RectF(outCx - hr, outCy - hr, outCx + hr, outCy + hr);
}

bool ComputeCardThumbViewport(PreviewCard const &c, float scrollX,
                              D2D1_RECT_F &outSlot, D2D1_RECT_F &outThumb) {
  float l = 0, t = 0, w = 0, h = 0;
  GetCardScaledBounds(c, scrollX, l, t, w, h);
  float slotL = l + kMacPreviewCardPadX;
  float slotT = t + kMacPreviewHeaderH;
  float slotR = l + w - kMacPreviewCardPadX;
  float slotB = t + h - kMacPreviewCardBottom;
  outSlot = D2D1::RectF(slotL, slotT, slotR, slotB);

  float slotW = std::max(1.0f, slotR - slotL);
  float slotH = std::max(1.0f, slotB - slotT);
  if (c.srcSize.cx <= 0 || c.srcSize.cy <= 0) {
    outThumb = outSlot;
    return false;
  }
  float scale = std::min(slotW / (float)c.srcSize.cx,
                         slotH / (float)c.srcSize.cy);
  float drawW = c.srcSize.cx * scale;
  float drawH = c.srcSize.cy * scale;
  float ox = slotL + (slotW - drawW) / 2.0f;
  float oy = slotT + (slotH - drawH) / 2.0f;
  outThumb = D2D1::RectF(ox, oy, ox + drawW, oy + drawH);
  return true;
}

void SyncPreviewDwmThumbnails(BYTE alphaByte) {
  if (!g_preview.hwnd || !g_preview.visible)
    return;
  float s = g_preview.dpiScale;
  float clipL = g_preview.viewAreaLeft;
  float clipR = g_preview.viewAreaLeft + g_preview.viewAreaW;

  for (auto &c : g_preview.cards) {
    if (!c.dwmThumb)
      continue;
    DWM_THUMBNAIL_PROPERTIES props{};
    props.dwFlags = DWM_TNP_VISIBLE | DWM_TNP_OPACITY | DWM_TNP_RECTDESTINATION;
    props.opacity = alphaByte;
    D2D1_RECT_F slot{}, thumb{};
    if (alphaByte == 0 ||
        !ComputeCardThumbViewport(c, g_preview.scrollX, slot, thumb)) {
      props.fVisible = FALSE;
      DwmUpdateThumbnailProperties(c.dwmThumb, &props);
      continue;
    }
    float visL = std::max(thumb.left, clipL);
    float visR = std::min(thumb.right, clipR);
    if (visR - visL <= 2.0f) {
      props.fVisible = FALSE;
      DwmUpdateThumbnailProperties(c.dwmThumb, &props);
      continue;
    }
    if (visL > thumb.left + 0.25f || visR < thumb.right - 0.25f) {
      float span = std::max(1.0f, thumb.right - thumb.left);
      float fL = std::clamp((visL - thumb.left) / span, 0.0f, 1.0f);
      float fR = std::clamp((visR - thumb.left) / span, 0.0f, 1.0f);
      props.dwFlags |= DWM_TNP_RECTSOURCE;
      props.rcSource = {(LONG)std::lround(c.srcSize.cx * fL), 0,
                        (LONG)std::lround(c.srcSize.cx * fR), c.srcSize.cy};
    }
    props.fVisible = TRUE;
    props.rcDestination = {
        (LONG)std::lround(visL * s), (LONG)std::lround(thumb.top * s),
        (LONG)std::lround(visR * s), (LONG)std::lround(thumb.bottom * s)};
    DwmUpdateThumbnailProperties(c.dwmThumb, &props);
  }
}

void DrawPreviewTitlesGdiPlus(bool light) {
  if (!g_preview.surface.dibBits || g_preview.winWidthPx <= 0 ||
      g_preview.winHeightPx <= 0 || !EnsureGdiplus()) {
    return;
  }
  namespace gp = Gdiplus;
  float s = g_preview.dpiScale;
  gp::Bitmap canvas(g_preview.winWidthPx, g_preview.winHeightPx,
                    g_preview.winWidthPx * 4, PixelFormat32bppPARGB,
                    (BYTE *)g_preview.surface.dibBits);
  gp::Graphics g(&canvas);
  g.SetTextRenderingHint(gp::TextRenderingHintAntiAliasGridFit);
  g.SetClip(gp::RectF(g_preview.viewAreaLeft * s, 0.0f,
                      g_preview.viewAreaW * s, (gp::REAL)g_preview.winHeightPx));

  gp::FontFamily family(L"Segoe UI");
  gp::Font font(&family, kMacPreviewTitleFontSize * s, gp::FontStyleRegular,
                gp::UnitPixel);
  gp::StringFormat fmt;
  fmt.SetAlignment(gp::StringAlignmentNear);
  fmt.SetLineAlignment(gp::StringAlignmentCenter);
  fmt.SetFormatFlags(gp::StringFormatFlagsNoWrap);
  fmt.SetTrimming(gp::StringTrimmingEllipsisCharacter);

  Color titleCol = light ? Color{240, 0x12, 0x12, 0x14}
                         : Color{245, 0xF5, 0xF5, 0xF7};
  gp::SolidBrush textBrush(GdiColor(titleCol));

  for (auto const &c : g_preview.cards) {
    if (c.title.empty())
      continue;
    float l = 0, t = 0, w = 0, h = 0;
    GetCardScaledBounds(c, g_preview.scrollX, l, t, w, h);
    if (l + w < g_preview.viewAreaLeft ||
        l > g_preview.viewAreaLeft + g_preview.viewAreaW) {
      continue;
    }
    float closeCx = 0, closeCy = 0;
    GetCardCloseCenterAndRadius(l, t, w, closeCx, closeCy);
    float textLeft = l + 30.0f;
    float textRight = closeCx - kMacPreviewCloseSize / 2.0f - 6.0f;
    if (textRight <= textLeft + 8.0f)
      continue;
    gp::RectF rect(textLeft * s, t * s, (textRight - textLeft) * s,
                   kMacPreviewHeaderH * s);
    g.DrawString(c.title.c_str(), (INT)c.title.size(), &font, rect, &fmt,
                 &textBrush);
  }
}

void RenderPreviewShelf() {
  if (!g_preview.hwnd || !g_preview.visible || g_preview.winWidthPx <= 0 ||
      g_preview.winHeightPx <= 0) {
    return;
  }

  float alphaNorm = std::clamp(g_preview.alpha, 0.0f, 1.0f);
  float easedAlpha = alphaNorm * alphaNorm * (3.0f - 2.0f * alphaNorm);
  BYTE alphaByte = (BYTE)std::lround(easedAlpha * 255.0f);

  Try(
      [&] {
        bool recreated = false;
        if (!g_preview.surface.Ensure(g_preview.winWidthPx,
                                      g_preview.winHeightPx, &recreated)) {
          return;
        }
        if (recreated)
          g_preview.bitmaps.clear();

        ID2D1Factory *factory = EnsureD2DFactory();
        ID2D1DCRenderTarget *rt = g_preview.surface.rt.get();
        rt->BeginDraw();
        rt->SetDpi(96.0f * g_preview.dpiScale, 96.0f * g_preview.dpiScale);
        rt->SetTransform(D2D1::Matrix3x2F::Identity());
        rt->Clear(D2D1::ColorF(0, 0, 0, 0));

        bool light = false;
        Color fill = FrostedPlateFill(g_settings.dockLook, light);

        DrawFrostedPlate(rt, factory, g_preview.shelfW, g_preview.shelfH,
                         kMacPreviewShelfRadius, fill, light);

        winrt::com_ptr<ID2D1SolidColorBrush> brush;
        auto setBrush = [&](Color c) -> ID2D1SolidColorBrush * {
          if (!brush) {
            winrt::check_hresult(
                rt->CreateSolidColorBrush(D2DColor(c), brush.put()));
          } else {
            brush->SetColor(D2DColor(c));
          }
          return brush.get();
        };

        rt->PushAxisAlignedClip(
            D2D1::RectF(g_preview.viewAreaLeft,
                        std::max(0.0f, kMacPreviewShelfPadY - 4.0f),
                        g_preview.viewAreaLeft + g_preview.viewAreaW,
                        g_preview.shelfH -
                            std::max(0.0f, kMacPreviewShelfPadY - 4.0f)),
            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        for (size_t i = 0; i < g_preview.cards.size(); i++) {
          auto const &c = g_preview.cards[i];
          float l = 0, t = 0, w = 0, h = 0;
          GetCardScaledBounds(c, g_preview.scrollX, l, t, w, h);
          if (l + w < g_preview.viewAreaLeft - 4.0f ||
              l > g_preview.viewAreaLeft + g_preview.viewAreaW + 4.0f) {
            continue;
          }

          bool isHovered = (int)i == g_preview.hoveredCard;
          float r = SquircleRadius(w, h, kMacPreviewCardRadius);
          auto cardPts = Squircle(l, t, w, h, r, r);
          auto cardGeo = SquircleD2D(factory, cardPts);

          Color cardBg = light ? (isHovered ? Color{118, 0xFF, 0xFF, 0xFF}
                                            : Color{78, 0xFA, 0xFA, 0xFC})
                               : (isHovered ? Color{95, 0xFF, 0xFF, 0xFF}
                                            : Color{52, 0xFF, 0xFF, 0xFF});
          rt->FillGeometry(cardGeo.get(), setBrush(cardBg));

          Color rimCol = isHovered
                             ? (light ? Color{180, 0xFF, 0xFF, 0xFF}
                                      : Color{155, 0xFF, 0xFF, 0xFF})
                         : c.isActive
                             ? Color{185, 0x4C, 0xC2, 0xFF}
                             : (light ? Color{44, 0x00, 0x00, 0x00}
                                      : Color{46, 0xFF, 0xFF, 0xFF});
          float rimW = (isHovered || c.isActive) ? 1.35f : 1.0f;
          float innerR = std::max(0.0f, r - rimW);
          auto rimGeo = SquircleRingD2D(
              factory, cardPts,
              Squircle(l + rimW, t + rimW, w - 2 * rimW, h - 2 * rimW, innerR,
                       innerR));
          rt->FillGeometry(rimGeo.get(), setBrush(rimCol));

          D2D1_RECT_F slot{}, thumb{};
          bool hasThumb = ComputeCardThumbViewport(c, g_preview.scrollX, slot, thumb);
          D2D1_ROUNDED_RECT slotRR = D2D1::RoundedRect(slot, 6.0f, 6.0f);
          Color slotBg = light ? Color{36, 0x00, 0x00, 0x00}
                               : Color{88, 0x00, 0x00, 0x00};
          rt->FillRoundedRectangle(slotRR, setBrush(slotBg));
          Color slotBorder = light ? Color{30, 0x00, 0x00, 0x00}
                                   : Color{32, 0xFF, 0xFF, 0xFF};
          rt->DrawRoundedRectangle(slotRR, setBrush(slotBorder), 1.0f);

          ID2D1Bitmap *iconBmp = nullptr;
          if (auto imgIt = g_previewCardIcons.find(c.iconKey);
              imgIt != g_previewCardIcons.end() && imgIt->second) {
            iconBmp = EnsureD2DBitmap(rt, g_preview.bitmaps, c.iconKey,
                                      imgIt->second);
          }
          if (iconBmp) {
            float iconSz = 16.0f;
            float ix = l + 9.0f;
            float iy = t + (kMacPreviewHeaderH - iconSz) / 2.0f;
            rt->DrawBitmap(iconBmp, D2D1::RectF(ix, iy, ix + iconSz, iy + iconSz),
                           1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            if (!hasThumb) {
              float fbSz = 40.0f;
              float fx = (slot.left + slot.right - fbSz) / 2.0f;
              float fy = (slot.top + slot.bottom - fbSz) / 2.0f;
              rt->DrawBitmap(iconBmp,
                             D2D1::RectF(fx, fy, fx + fbSz, fy + fbSz), 0.9f,
                             D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            }
          }

          float closeCx = 0, closeCy = 0;
          GetCardCloseCenterAndRadius(l, t, w, closeCx, closeCy);
          float redMix = std::max(isHovered ? 0.82f : 0.0f, c.closeHover);
          Color dotRest = light ? Color{52, 0x00, 0x00, 0x00}
                                : Color{62, 0xFF, 0xFF, 0xFF};
          Color dotRed{(uint8_t)std::lround(215 + 40 * c.closeHover), 0xFF, 0x5F,
                       0x57};
          Color dotCol{
              (uint8_t)std::lround(dotRest.A + (dotRed.A - dotRest.A) * redMix),
              (uint8_t)std::lround(dotRest.R + (dotRed.R - dotRest.R) * redMix),
              (uint8_t)std::lround(dotRest.G + (dotRed.G - dotRest.G) * redMix),
              (uint8_t)std::lround(dotRest.B + (dotRed.B - dotRest.B) * redMix)};
          rt->FillEllipse(
              D2D1::Ellipse(D2D1::Point2F(closeCx, closeCy),
                            kMacPreviewCloseSize / 2.0f,
                            kMacPreviewCloseSize / 2.0f),
              setBrush(dotCol));
          if (redMix > 0.1f) {
            Color xCol{(uint8_t)std::lround(220 * redMix), 0x4D, 0x00, 0x00};
            float d = 2.75f;
            auto *xb = setBrush(xCol);
            rt->DrawLine({closeCx - d, closeCy - d}, {closeCx + d, closeCy + d},
                         xb, 1.35f);
            rt->DrawLine({closeCx + d, closeCy - d}, {closeCx - d, closeCy + d},
                         xb, 1.35f);
          }
        }

        rt->PopAxisAlignedClip();

        if (g_preview.maxScrollX > 0.5f) {
          auto drawArrow = [&](bool isRight, bool enabled, bool hovered) {
            float ax = isRight
                           ? g_preview.viewAreaLeft + g_preview.viewAreaW + 2.0f
                           : kMacPreviewShelfPadX - 2.0f;
            float aw = kMacPreviewScrollArrowW - 2.0f;
            float ay = g_preview.shelfH / 2.0f;
            float pillH = 44.0f;
            Color pillBg =
                enabled
                    ? (hovered ? Color{95, 0xFF, 0xFF, 0xFF}
                               : (light ? Color{55, 0x00, 0x00, 0x00}
                                        : Color{48, 0xFF, 0xFF, 0xFF}))
                    : Color{18, 0x80, 0x80, 0x80};
            rt->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(ax, ay - pillH / 2.0f, ax + aw,
                                              ay + pillH / 2.0f),
                                  aw / 2.0f, aw / 2.0f),
                setBrush(pillBg));
            Color chev =
                enabled ? (light ? Color{220, 0x14, 0x14, 0x16}
                                 : Color{235, 0xFF, 0xFF, 0xFF})
                        : Color{75, 0x80, 0x80, 0x80};
            float mx = ax + aw / 2.0f + (isRight ? -2.0f : 2.0f);
            float dx = isRight ? 4.5f : -4.5f;
            auto *cb = setBrush(chev);
            rt->DrawLine({mx, ay - 5.5f}, {mx + dx, ay}, cb, 1.7f);
            rt->DrawLine({mx + dx, ay}, {mx, ay + 5.5f}, cb, 1.7f);
          };
          drawArrow(false, g_preview.scrollX > 0.5f,
                    g_preview.hoveredArrow == -1);
          drawArrow(true, g_preview.scrollX < g_preview.maxScrollX - 0.5f,
                    g_preview.hoveredArrow == 1);
        }

        HRESULT hr = rt->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) {
          g_preview.bitmaps.clear();
          g_preview.surface.Release();
          g_preview.needsRedraw = true;
          return;
        }
        winrt::check_hresult(hr);

        DrawPreviewTitlesGdiPlus(light);
        g_preview.surface.Present(
            g_preview.hwnd, {g_preview.winLeftPx, g_preview.winTopPx},
            {g_preview.winWidthPx, g_preview.winHeightPx}, alphaByte);
        SyncPreviewDwmThumbnails(alphaByte);
      },
      L"RenderPreviewShelf");
}

void HidePreviewShelf(bool immediate) {
  if (HWND mw = g_modWindow) {
    if (immediate)
      KillTimer(mw, kPreviewWatchTimer);
  }
  if (!g_preview.visible)
    return;
  g_preview.sticky = false;
  g_preview.targetAlpha = 0.0f;
  if (immediate || g_settings.animationMs <= 0) {
    g_preview.alpha = 0.0f;
    g_preview.visible = false;
    ClearPreviewCards();
    if (g_preview.hwnd && IsWindow(g_preview.hwnd))
      ShowWindow(g_preview.hwnd, SW_HIDE);
    g_preview.group = nullptr;
    g_preview.groupRef = nullptr;
    if (HWND mw = g_modWindow)
      KillTimer(mw, kPreviewWatchTimer);
  } else {
    StartFrames();
  }
}

void DestroyPreviewShelf() {
  if (HWND mw = g_modWindow)
    KillTimer(mw, kPreviewWatchTimer);
  HidePreviewShelf(true);
  g_preview.bitmaps = {};
  g_preview.cards.clear();
  g_preview.cards.shrink_to_fit();
  g_preview.surface.Release();
  if (HWND w = g_preview.hwnd) {
    g_preview.hwnd = nullptr;
    DestroyWindow(w);
  }
  g_previewCardIcons = {};
}

void ShowMacPreviewForGroup(DockView const &v, DockItemData const &item,
                            bool forHover, bool sticky) {
  if (g_unloading || !item.isRunning || !item.group || !item.tbGroup ||
      !EnsurePreviewWindow()) {
    return;
  }
  LONG ax = 0, ay = 0;
  if (!ComputePreviewAnchor(v, item, forHover, ax, ay))
    return;
  HidePowerPanel(false);

  bool sameGroup = g_preview.visible && g_preview.group == item.group;
  if (!sameGroup)
    g_preview.scrollX = g_preview.targetScrollX = 0;

  g_preview.dockHwnd = v.dockHwnd;
  g_preview.taskbarHwnd = v.taskbarHwnd;
  g_preview.monitor = v.monitor;
  g_preview.monitorRect = v.monitorRect;
  g_preview.dpiScale = v.dpiScale;
  g_preview.group = item.group;
  ((IUnknown *)item.group)->AddRef();
  g_preview.groupRef.attach((IUnknown *)item.group);
  g_preview.appKey = item.key;

  if (!BuildPreviewCardsForItem(v, item, sameGroup)) {
    HidePreviewShelf(false);
    return;
  }
  LayoutPreviewShelf();

  g_preview.anchorCenterX = (float)ax;
  g_preview.anchorBottomY = (float)ay;
  if (!g_preview.visible || g_preview.alpha <= 0.02f) {
    g_preview.curCenterX = (float)ax;
    g_preview.curBottomY = (float)ay;
  }
  g_preview.forHover = forHover;
  g_preview.sticky = sticky;
  g_preview.fgAtOpen = GetForegroundWindow();
  g_preview.leaveStartTick = 0;
  g_preview.visible = true;
  g_preview.targetAlpha = 1.0f;
  g_preview.needsRedraw = true;

  if (g_settings.animationMs <= 0)
    g_preview.alpha = 1.0f;
  StepPreviewShelf(0.016f, 1.0f);
  SetWindowPos(g_preview.hwnd, HWND_TOPMOST, g_preview.winLeftPx,
               g_preview.winTopPx, g_preview.winWidthPx, g_preview.winHeightPx,
               SWP_NOACTIVATE | SWP_SHOWWINDOW);
  Wh_Log(L"ShowMacPreview: hwnd=%p group=%p cards=%zu sticky=%d pos=(%d,%d %dx%d)",
         g_preview.hwnd, g_preview.group, g_preview.cards.size(), sticky ? 1 : 0,
         g_preview.winLeftPx, g_preview.winTopPx, g_preview.winWidthPx,
         g_preview.winHeightPx);
  if (HWND mw = g_modWindow)
    SetTimer(mw, kPreviewWatchTimer, kPreviewWatchMs, nullptr);
  StartFrames();
}

void SyncOpenPreviewShelf() {
  if (g_unloading || !g_preview.visible || !g_preview.group ||
      g_preview.targetAlpha <= 0.0f) {
    return;
  }
  DockView const *matchView = nullptr;
  DockItemData const *matchItem = nullptr;
  for (auto const &v : g_dockViews) {
    if (g_preview.dockHwnd && v.dockHwnd != g_preview.dockHwnd)
      continue;
    for (auto const &item : v.items) {
      if (item.group == g_preview.group) {
        matchView = &v;
        matchItem = &item;
        break;
      }
    }
    if (matchItem)
      break;
  }
  if (!matchView || !matchItem || !matchItem->isRunning || !matchItem->tbGroup) {
    HidePreviewShelf(false);
    return;
  }
  LONG ax = 0, ay = 0;
  if (ComputePreviewAnchor(*matchView, *matchItem, g_preview.forHover, ax, ay)) {
    g_preview.anchorCenterX = (float)ax;
    g_preview.anchorBottomY = (float)ay;
  }
  if (!BuildPreviewCardsForItem(*matchView, *matchItem, true)) {
    HidePreviewShelf(false);
    return;
  }
  LayoutPreviewShelf();
  StartFrames();
}

bool StepPreviewShelf(float dt, float alphaExp) {
  if (!g_preview.visible || !g_preview.hwnd)
    return true;
  bool settled = true;

  float fadeStep =
      g_settings.animationMs > 0 ? (dt * 1000.0f / kMacPreviewFadeMs) : 1.0f;
  if (g_preview.alpha != g_preview.targetAlpha) {
    float nextA =
        g_preview.alpha +
        (g_preview.targetAlpha > g_preview.alpha ? fadeStep : -fadeStep);
    g_preview.alpha = std::clamp(nextA, 0.0f, 1.0f);
    if (g_preview.targetAlpha > 0.0f &&
        g_preview.alpha >= g_preview.targetAlpha) {
      g_preview.alpha = g_preview.targetAlpha;
    } else if (g_preview.targetAlpha <= 0.0f && g_preview.alpha <= 0.01f) {
      g_preview.alpha = 0.0f;
      HidePreviewShelf(true);
      return true;
    } else {
      settled = false;
    }
    g_preview.needsRedraw = true;
  }

  if (g_preview.needsLayout)
    LayoutPreviewShelf();

  auto easeVal = [&](float &cur, float target, float eps) {
    if (std::fabs(target - cur) <= eps) {
      cur = target;
      return;
    }
    cur += (target - cur) * alphaExp;
    if (std::fabs(target - cur) <= eps)
      cur = target;
    else
      settled = false;
    g_preview.needsRedraw = true;
  };
  easeVal(g_preview.curCenterX, g_preview.anchorCenterX, 0.35f);
  easeVal(g_preview.curBottomY, g_preview.anchorBottomY, 0.35f);
  easeVal(g_preview.scrollX, g_preview.targetScrollX, 0.25f);

  for (size_t i = 0; i < g_preview.cards.size(); i++) {
    auto &c = g_preview.cards[i];
    float targetS = ((int)i == g_preview.hoveredCard) ? 1.028f : 1.0f;
    float targetC = ((int)i == g_preview.hoveredClose) ? 1.0f : 0.0f;
    easeVal(c.hoverScale, targetS, 0.002f);
    easeVal(c.closeHover, targetC, 0.02f);
  }

  int wPx = std::max(1, (int)std::ceil(g_preview.shelfW * g_preview.dpiScale));
  int hPx = std::max(1, (int)std::ceil(g_preview.shelfH * g_preview.dpiScale));
  int xPx = (int)std::lround(g_preview.curCenterX) - wPx / 2;
  int yPx = (int)std::lround(g_preview.curBottomY) - hPx;
  RECT const &m = g_preview.monitorRect;
  if (m.right > m.left && m.bottom > m.top) {
    int pad = 6;
    int minX = m.left + pad;
    int maxX = std::max<int>(minX, m.right - wPx - pad);
    xPx = std::clamp(xPx, minX, maxX);
    yPx = std::max<int>(yPx, m.top + pad);
  }
  if (xPx != g_preview.winLeftPx || yPx != g_preview.winTopPx ||
      wPx != g_preview.winWidthPx || hPx != g_preview.winHeightPx) {
    g_preview.winLeftPx = xPx;
    g_preview.winTopPx = yPx;
    g_preview.winWidthPx = wPx;
    g_preview.winHeightPx = hPx;
    g_preview.needsRedraw = true;
  }

  if (g_preview.needsRedraw) {
    g_preview.needsRedraw = false;
    RenderPreviewShelf();
  }
  return settled;
}

void HitTestPreview(float x, float y, int &outCard, int &outClose,
                    int &outArrow) {
  outCard = -1;
  outClose = -1;
  outArrow = 0;
  if (x < 0 || y < 0 || x > g_preview.shelfW || y > g_preview.shelfH)
    return;
  if (g_preview.maxScrollX > 0.5f) {
    if (x < g_preview.viewAreaLeft) {
      if (g_preview.scrollX > 0.5f)
        outArrow = -1;
      return;
    }
    if (x > g_preview.viewAreaLeft + g_preview.viewAreaW) {
      if (g_preview.scrollX < g_preview.maxScrollX - 0.5f)
        outArrow = 1;
      return;
    }
  }
  for (int i = 0; i < (int)g_preview.cards.size(); i++) {
    auto const &c = g_preview.cards[i];
    float l = 0, t = 0, w = 0, h = 0;
    GetCardScaledBounds(c, g_preview.scrollX, l, t, w, h);
    if (x >= l && x <= l + w && y >= t && y <= t + h) {
      outCard = i;
      float ccx = 0, ccy = 0;
      D2D1_RECT_F hit = GetCardCloseCenterAndRadius(l, t, w, ccx, ccy);
      if (x >= hit.left && x <= hit.right && y >= hit.top && y <= hit.bottom)
        outClose = i;
      return;
    }
  }
}

bool IsCursorOverPreviewShelf(POINT pt) {
  if (!g_preview.hwnd || !g_preview.visible || !IsWindowVisible(g_preview.hwnd))
    return false;
  HWND under = WindowFromPoint(pt);
  HWND underRoot = under ? GetAncestor(under, GA_ROOT) : nullptr;
  if (under == g_preview.hwnd || underRoot == g_preview.hwnd)
    return true;
  RECT r{};
  return GetWindowRect(g_preview.hwnd, &r) && PtInRect(&r, pt);
}

bool IsPreviewShelfKeepingDock(POINT pt) {
  return g_preview.visible && g_preview.targetAlpha > 0.0f &&
         (g_preview.sticky || IsCursorOverPreviewShelf(pt));
}

bool IsCursorOverSamePreviewDockItem() {
  if (!g_pointerOver || !g_hoverView ||
      g_hoverView->dockHwnd != g_preview.dockHwnd) {
    return false;
  }
  DockItemData const *hit = FindHoverItem(*g_hoverView, g_pointerX);
  return hit && hit->isRunning && hit->group == g_preview.group;
}

std::optional<TaskListInstance> FindTaskListForPreview() {
  for (auto const &tl : g_taskLists) {
    if (tl.taskbarHwnd == g_preview.taskbarHwnd ||
        tl.monitor == g_preview.monitor) {
      return tl;
    }
  }
  if (!g_taskLists.empty())
    return g_taskLists.front();
  return std::nullopt;
}

void ActivatePreviewCard(PreviewCard const &card) {
  void *item = card.item;
  winrt::com_ptr<IUnknown> itemRef = card.itemRef;
  winrt::com_ptr<IUnknown> groupRef = g_preview.groupRef;
  HWND hwnd = card.hwnd;
  auto tlOpt = FindTaskListForPreview();
  Wh_Log(L"ActivatePreviewCard: site=%p switchAddr=%p item=%p hwnd=%p fgBefore=%p",
         tlOpt ? tlOpt->site : nullptr, (void *)CTaskListWnd_SwitchToItem_Addr,
         item, hwnd, GetForegroundWindow());
  Try(
      [&] {
        if (tlOpt && tlOpt->site && CTaskListWnd_SwitchToItem_Addr && item) {
          CTaskListWnd_SwitchToItem_Addr(tlOpt->site, item);
        } else if (hwnd && IsWindow(hwnd)) {
          if (IsIconic(hwnd))
            ShowWindow(hwnd, SW_RESTORE);
          SwitchToThisWindow(hwnd, TRUE);
          SetForegroundWindow(hwnd);
        }
      },
      L"ActivatePreviewCard");
  HidePreviewShelf(true);
  Wh_Log(L"ActivatePreviewCard done: fgAfter=%p", GetForegroundWindow());
}

void ClosePreviewCard(PreviewCard const &card) {
  void *item = card.item;
  winrt::com_ptr<IUnknown> itemRef = card.itemRef;
  winrt::com_ptr<IUnknown> groupRef = g_preview.groupRef;
  HWND hwnd = card.hwnd;
  auto tlOpt = FindTaskListForPreview();
  Wh_Log(L"ClosePreviewCard: site=%p closeAddr=%p item=%p hwnd=%p",
         tlOpt ? tlOpt->site : nullptr, (void *)CTaskListWnd_CloseItem_Addr,
         item, hwnd);
  if ((!tlOpt || !tlOpt->site || !CTaskListWnd_CloseItem_Addr || !item) &&
      (!hwnd || !IsWindow(hwnd))) {
    return;
  }
  g_preview.closingCardTick = GetTickCount64();
  Try(
      [&] {
        if (tlOpt && tlOpt->site && CTaskListWnd_CloseItem_Addr && item) {
          CTaskListWnd_CloseItem_Addr(tlOpt->site, item);
        } else if (hwnd && IsWindow(hwnd)) {
          PostMessageW(hwnd, WM_CLOSE, 0, 0);
        }
      },
      L"ClosePreviewCard");
  MarkTaskListsDirty();
}

LRESULT CALLBACK PreviewWindowProc(HWND hWnd, UINT msg, WPARAM wParam,
                                   LPARAM lParam) {
  switch (msg) {
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATE;
  case WM_NCHITTEST:
    return (g_preview.visible &&
            (g_preview.alpha > 0.01f || g_preview.targetAlpha > 0.0f))
               ? HTCLIENT
               : HTTRANSPARENT;
  case WM_MOUSEMOVE: {
    if (!g_preview.visible)
      return 0;
    KillHoverPreviewTimers();
    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
    TrackMouseEvent(&tme);
    g_preview.pointerOver = true;
    g_preview.leaveStartTick = 0;
    g_dockAwayTicks = 0;
    float x = GET_X_LPARAM(lParam) / g_preview.dpiScale;
    float y = GET_Y_LPARAM(lParam) / g_preview.dpiScale;
    int card = -1, close = -1, arrow = 0;
    HitTestPreview(x, y, card, close, arrow);
    if (card != g_preview.hoveredCard || close != g_preview.hoveredClose ||
        arrow != g_preview.hoveredArrow) {
      g_preview.hoveredCard = card;
      g_preview.hoveredClose = close;
      g_preview.hoveredArrow = arrow;
      g_preview.needsRedraw = true;
      StartFrames();
    }
    return 0;
  }
  case WM_MOUSELEAVE:
    g_preview.pointerOver = false;
    if (g_preview.hoveredCard >= 0 || g_preview.hoveredClose >= 0 ||
        g_preview.hoveredArrow != 0) {
      g_preview.hoveredCard = g_preview.hoveredClose = -1;
      g_preview.hoveredArrow = 0;
      g_preview.needsRedraw = true;
      StartFrames();
    }
    return 0;
  case WM_LBUTTONDOWN: {
    if (!g_preview.visible)
      return 0;
    KillHoverPreviewTimers();
    float x = GET_X_LPARAM(lParam) / g_preview.dpiScale;
    float y = GET_Y_LPARAM(lParam) / g_preview.dpiScale;
    HitTestPreview(x, y, g_preview.pressedCard, g_preview.pressedClose,
                   g_preview.pressedArrow);
    Wh_Log(L"Preview LBUTTONDOWN (%.1f,%.1f) -> card=%d close=%d arrow=%d cards=%zu",
           x, y, g_preview.pressedCard, g_preview.pressedClose,
           g_preview.pressedArrow, g_preview.cards.size());
    SetCapture(hWnd);
    return 0;
  }
  case WM_LBUTTONUP: {
    if (GetCapture() == hWnd)
      ReleaseCapture();
    int pCard = g_preview.pressedCard;
    int pClose = g_preview.pressedClose;
    int pArrow = g_preview.pressedArrow;
    g_preview.pressedCard = g_preview.pressedClose = -1;
    g_preview.pressedArrow = 0;
    if (!g_preview.visible)
      return 0;
    float x = GET_X_LPARAM(lParam) / g_preview.dpiScale;
    float y = GET_Y_LPARAM(lParam) / g_preview.dpiScale;
    int card = -1, close = -1, arrow = 0;
    HitTestPreview(x, y, card, close, arrow);
    Wh_Log(L"Preview LBUTTONUP (%.1f,%.1f) down=(%d,%d,%d) up=(%d,%d,%d)",
           x, y, pCard, pClose, pArrow, card, close, arrow);
    if (arrow != 0 && (pArrow == 0 || arrow == pArrow) &&
        g_preview.maxScrollX > 0.5f) {
      float step = g_preview.viewAreaW * 0.72f;
      g_preview.targetScrollX = std::clamp(
          g_preview.targetScrollX + arrow * step, 0.0f, g_preview.maxScrollX);
      StartFrames();
    } else if (pClose >= 0) {
      if (close == pClose && close < (int)g_preview.cards.size())
        ClosePreviewCard(g_preview.cards[close]);
    } else if (card >= 0 && card < (int)g_preview.cards.size() &&
               (pCard < 0 || card == pCard)) {
      ActivatePreviewCard(g_preview.cards[card]);
    }
    return 0;
  }
  case WM_CAPTURECHANGED:
    g_preview.pressedCard = g_preview.pressedClose = -1;
    g_preview.pressedArrow = 0;
    return 0;
  case WM_MBUTTONUP: {
    if (!g_preview.visible)
      return 0;
    float x = GET_X_LPARAM(lParam) / g_preview.dpiScale;
    float y = GET_Y_LPARAM(lParam) / g_preview.dpiScale;
    int card = -1, close = -1, arrow = 0;
    HitTestPreview(x, y, card, close, arrow);
    if (card >= 0 && card < (int)g_preview.cards.size())
      ClosePreviewCard(g_preview.cards[card]);
    return 0;
  }
  case WM_MOUSEWHEEL: {
    if (g_preview.visible && g_preview.maxScrollX > 0.5f) {
      int delta = GET_WHEEL_DELTA_WPARAM(wParam);
      float step = (kMacPreviewCardMaxW + kMacPreviewCardGap) * 0.85f *
                   (-delta / 120.0f);
      g_preview.targetScrollX =
          std::clamp(g_preview.targetScrollX + step, 0.0f, g_preview.maxScrollX);
      StartFrames();
    }
    return 0;
  }
  case WM_NCDESTROY:
    if (g_preview.hwnd == hWnd)
      g_preview.hwnd = nullptr;
    break;
  }
  return DefWindowProcW(hWnd, msg, wParam, lParam);
}

void OnPreviewWatchTimer() {
  HWND mw = g_modWindow;
  if (g_unloading || !g_preview.visible || g_preview.targetAlpha <= 0.0f) {
    if (mw)
      KillTimer(mw, kPreviewWatchTimer);
    return;
  }
  if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0) {
    HidePreviewShelf(false);
    return;
  }
  POINT pt{};
  if (!GetCursorPos(&pt))
    return;
  HWND under = WindowFromPoint(pt);
  HWND underRoot = under ? GetAncestor(under, GA_ROOT) : nullptr;
  bool overShelf = IsCursorOverPreviewShelf(pt);

  bool overAnyDock = false;
  for (auto const &v : g_dockViews) {
    if (v.dockHwnd && (under == v.dockHwnd || underRoot == v.dockHwnd)) {
      overAnyDock = true;
      break;
    }
  }
  bool overSameDockItem = IsCursorOverSamePreviewDockItem();

  HWND fg = GetForegroundWindow();
  if (g_preview.sticky) {
    if (g_preview.closingCardTick &&
        GetTickCount64() - g_preview.closingCardTick < 650) {
      g_preview.fgAtOpen = fg;
    } else if (fg && g_preview.fgAtOpen && fg != g_preview.fgAtOpen &&
               fg != g_preview.hwnd && GetCapture() != g_preview.hwnd) {
      HidePreviewShelf(false);
      return;
    }
    bool mouseDown = ((GetAsyncKeyState(VK_LBUTTON) |
                       GetAsyncKeyState(VK_RBUTTON) |
                       GetAsyncKeyState(VK_MBUTTON)) &
                      0x8000) != 0;
    if (mouseDown && !overShelf && !overAnyDock &&
        GetCapture() != g_preview.hwnd) {
      HidePreviewShelf(false);
    }
    return;
  }

  if (overShelf || overSameDockItem) {
    if (mw)
      KillTimer(mw, kHoverDismissTimer);
    g_preview.leaveStartTick = 0;
    g_dockAwayTicks = 0;
  } else {
    ULONGLONG now = GetTickCount64();
    if (g_preview.leaveStartTick == 0)
      g_preview.leaveStartTick = now;
    else if (now - g_preview.leaveStartTick >= 420)
      HidePreviewShelf(false);
  }
}

// =============================================================================
// MACOS-STYLE FROSTED GLASS POWER MODULE
// =============================================================================

enum class PowerActionId { Lock, Sleep, Hibernate, Restart, ShutDown, SignOut };

struct PowerEntry {
  PowerActionId id = PowerActionId::Lock;
  PCWSTR label = L"";
  PCWSTR cardLabel = L"";
  PCWSTR hint = L"";
  PCWSTR confirmTitle = L"";
  PCWSTR confirmBody = L"";
  PCWSTR confirmVerb = L"";
  bool destructive = false;
  bool dividerBefore = false;
  float hoverAnim = 0.0f;
};

constexpr float kPowerMenuWidth = 238.0f;
constexpr float kPowerMenuPadX = 8.0f;
constexpr float kPowerMenuPadY = 8.0f;
constexpr float kPowerMenuRowH = 34.0f;
constexpr float kPowerMenuDivH = 9.0f;
constexpr float kPowerCardsTileW = 82.0f;
constexpr float kPowerCardsTileH = 90.0f;
constexpr float kPowerCardsGap = 8.0f;
constexpr float kPowerCardsPadX = 12.0f;
constexpr float kPowerCardsPadY = 12.0f;
constexpr float kPowerConfirmW = 292.0f;
constexpr float kPowerConfirmH = 152.0f;
constexpr float kPowerPanelRadius = 16.0f;
constexpr float kPowerFadeMs = 150.0f;
constexpr float kPowerSlideDip = 10.0f;

struct PowerPanel {
  HWND hwnd = nullptr;
  HWND dockHwnd = nullptr;
  HMONITOR monitor = nullptr;
  RECT monitorRect{};
  float dpiScale = 1.0f;
  bool visible = false;
  bool confirming = false;
  bool pointerOver = false;
  int hoveredIndex = -1;
  int pressedIndex = -1;
  float hoverCancel = 0.0f;
  float hoverConfirm = 0.0f;
  HWND fgAtOpen = nullptr;

  float anchorCenterX = 0;
  float curCenterX = 0;
  float anchorBottomY = 0;
  float curBottomY = 0;
  float alpha = 0.0f;
  float targetAlpha = 0.0f;
  float panelW = 0;
  float panelH = 0;
  int winLeftPx = 0, winTopPx = 0, winWidthPx = 0, winHeightPx = 0;
  bool needsLayout = true;
  bool needsRedraw = true;

  PowerEntry confirmEntry{};
  std::vector<PowerEntry> entries;
  std::vector<D2D1_RECT_F> itemRects;
  D2D1_RECT_F cancelRect{};
  D2D1_RECT_F confirmRect{};

  LayeredD2DSurface surface;
};

[[clang::no_destroy]] PowerPanel g_power;

bool IsHibernateSupported() {
  if (g_settings.power.showHibernate == PowerHibernate::Never)
    return false;
  bool supported = false;
  Try(
      [&] {
        using GetPwrCaps_t = BOOLEAN(WINAPI *)(PSYSTEM_POWER_CAPABILITIES);
        auto getCaps = LoadSystemFunction<GetPwrCaps_t>(
            L"powrprof.dll", "GetPwrCapabilities");
        SYSTEM_POWER_CAPABILITIES caps{};
        if (getCaps(&caps))
          supported = (caps.SystemS4 != FALSE && caps.HiberFilePresent != FALSE);
      },
      L"GetPwrCapabilities");
  return supported;
}

std::vector<PowerEntry> BuildPowerEntries() {
  std::vector<PowerEntry> list;
  list.push_back({PowerActionId::Lock, L"Lock Screen", L"Lock", L"Win+L",
                  L"Lock your PC?",
                  L"Your apps will stay open while locked.", L"Lock", false,
                  false});
  list.push_back({PowerActionId::Sleep, L"Sleep", L"Sleep", L"",
                  L"Put PC to sleep?",
                  L"Your session stays ready in memory.", L"Sleep", false,
                  false});
  if (IsHibernateSupported()) {
    list.push_back({PowerActionId::Hibernate, L"Hibernate", L"Hibernate", L"",
                    L"Hibernate your PC?",
                    L"Saves your open session to disk and powers down.",
                    L"Hibernate", false, false});
  }
  list.push_back({PowerActionId::Restart, L"Restart...", L"Restart", L"",
                  L"Restart your computer?",
                  L"Open apps will be asked to close before restarting.",
                  L"Restart", true, true});
  list.push_back({PowerActionId::ShutDown, L"Shut Down...", L"Shut Down", L"",
                  L"Shut down your computer?",
                  L"Open apps will be asked to close before turning off.",
                  L"Shut Down", true, false});
  list.push_back({PowerActionId::SignOut, L"Sign Out", L"Sign Out", L"",
                  L"Sign out of Windows?",
                  L"All open apps in your session will close.", L"Sign Out",
                  true, true});
  return list;
}

Color PowerActionAccent(PowerActionId id) {
  switch (id) {
  case PowerActionId::Lock:
    return Color{255, 0x5A, 0xC8, 0xFA};
  case PowerActionId::Sleep:
    return Color{255, 0x7D, 0x7A, 0xFF};
  case PowerActionId::Hibernate:
    return Color{255, 0x5E, 0xCE, 0xB8};
  case PowerActionId::Restart:
    return Color{255, 0x3A, 0x9F, 0xFF};
  case PowerActionId::ShutDown:
    return Color{255, 0xFF, 0x5F, 0x57};
  case PowerActionId::SignOut:
    return Color{255, 0xFF, 0x9F, 0x0A};
  }
  return Color{255, 0xF5, 0xF5, 0xF7};
}

bool NeedsPowerConfirm(PowerEntry const &entry) {
  switch (g_settings.power.confirm) {
  case PowerConfirm::Off:
    return false;
  case PowerConfirm::Always:
    return true;
  case PowerConfirm::Destructive:
    return entry.destructive;
  }
  return entry.destructive;
}

bool EnableShutdownPrivilege() {
  HANDLE token = nullptr;
  if (!OpenProcessToken(GetCurrentProcess(),
                        TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token)) {
    return false;
  }
  TOKEN_PRIVILEGES tkp{};
  bool ok = LookupPrivilegeValueW(nullptr, SE_SHUTDOWN_NAME,
                                  &tkp.Privileges[0].Luid) != FALSE;
  if (ok) {
    tkp.PrivilegeCount = 1;
    tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    ok = AdjustTokenPrivileges(token, FALSE, &tkp, 0, nullptr, nullptr) !=
             FALSE &&
         GetLastError() == ERROR_SUCCESS;
  }
  CloseHandle(token);
  return ok;
}

void ExecutePowerAction(PowerActionId id) {
  HidePowerPanel(true);
  DismissHoverPreview();
  Try(
      [&] {
        switch (id) {
        case PowerActionId::Lock:
          if (!LockWorkStation())
            Wh_Log(L"LockWorkStation failed: %lu", GetLastError());
          break;
        case PowerActionId::Sleep:
        case PowerActionId::Hibernate: {
          EnableShutdownPrivilege();
          using SetSuspendState_t = BOOLEAN(WINAPI *)(BOOLEAN, BOOLEAN, BOOLEAN);
          auto suspend = LoadSystemFunction<SetSuspendState_t>(
              L"powrprof.dll", "SetSuspendState");
          if (!suspend(id == PowerActionId::Hibernate ? TRUE : FALSE, FALSE,
                       FALSE)) {
            Wh_Log(L"SetSuspendState failed: %lu", GetLastError());
          }
          break;
        }
        case PowerActionId::Restart:
          if (!EnableShutdownPrivilege())
            Wh_Log(L"EnableShutdownPrivilege failed: %lu", GetLastError());
          if (!ExitWindowsEx(EWX_REBOOT,
                             SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_FLAG_PLANNED)) {
            Wh_Log(L"ExitWindowsEx(EWX_REBOOT) failed: %lu", GetLastError());
          }
          break;
        case PowerActionId::ShutDown:
          if (!EnableShutdownPrivilege())
            Wh_Log(L"EnableShutdownPrivilege failed: %lu", GetLastError());
          if (!ExitWindowsEx(EWX_POWEROFF,
                             SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_FLAG_PLANNED)) {
            Wh_Log(L"ExitWindowsEx(EWX_POWEROFF) failed: %lu", GetLastError());
          }
          break;
        case PowerActionId::SignOut:
          if (!ExitWindowsEx(EWX_LOGOFF, SHTDN_REASON_MAJOR_OTHER))
            Wh_Log(L"ExitWindowsEx(EWX_LOGOFF) failed: %lu", GetLastError());
          break;
        }
      },
      L"ExecutePowerAction");
}

HWND EnsurePowerWindow() {
  if (g_power.hwnd && IsWindow(g_power.hwnd))
    return g_power.hwnd;
  if (g_unloading || !RegisterWindowClasses())
    return nullptr;
  g_power.hwnd = CreateWindowExW(
      WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
      kPowerClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
      ModuleInstance(), nullptr);
  return g_power.hwnd;
}

bool PtInD2DRect(D2D1_RECT_F const &r, float x, float y) {
  return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

void DrawD2DArc(ID2D1RenderTarget *rt, ID2D1Factory *factory, float cx,
                float cy, float radius, float startDeg, float sweepDeg,
                ID2D1Brush *brush, float strokeW,
                ID2D1StrokeStyle *strokeStyle) {
  float startRad = startDeg * 3.14159265f / 180.0f;
  float endRad = (startDeg + sweepDeg) * 3.14159265f / 180.0f;
  D2D1_POINT_2F p1{cx + radius * std::cos(startRad),
                   cy + radius * std::sin(startRad)};
  D2D1_POINT_2F p2{cx + radius * std::cos(endRad),
                   cy + radius * std::sin(endRad)};
  winrt::com_ptr<ID2D1PathGeometry> geo;
  winrt::check_hresult(factory->CreatePathGeometry(geo.put()));
  winrt::com_ptr<ID2D1GeometrySink> sink;
  winrt::check_hresult(geo->Open(sink.put()));
  sink->BeginFigure(p1, D2D1_FIGURE_BEGIN_HOLLOW);
  sink->AddArc(D2D1::ArcSegment(
      p2, D2D1::SizeF(radius, radius), 0.0f,
      sweepDeg >= 0 ? D2D1_SWEEP_DIRECTION_CLOCKWISE
                    : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
      std::fabs(sweepDeg) > 180.0f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
  sink->EndFigure(D2D1_FIGURE_END_OPEN);
  winrt::check_hresult(sink->Close());
  rt->DrawGeometry(geo.get(), brush, strokeW, strokeStyle);
}

void DrawPowerActionGlyph(ID2D1RenderTarget *rt, ID2D1Factory *factory,
                          PowerActionId id, float cx, float cy, float r,
                          ID2D1SolidColorBrush *brush, float strokeW,
                          ID2D1StrokeStyle *roundStroke) {
  switch (id) {
  case PowerActionId::Lock: {
    D2D1_ROUNDED_RECT body = D2D1::RoundedRect(
        D2D1::RectF(cx - r * 0.64f, cy - r * 0.12f, cx + r * 0.64f,
                    cy + r * 0.80f),
        r * 0.22f, r * 0.22f);
    rt->DrawRoundedRectangle(body, brush, strokeW, roundStroke);
    DrawD2DArc(rt, factory, cx, cy - r * 0.36f, r * 0.38f, 180.0f, 180.0f,
               brush, strokeW, roundStroke);
    rt->DrawLine({cx - r * 0.38f, cy - r * 0.36f},
                 {cx - r * 0.38f, cy - r * 0.14f}, brush, strokeW, roundStroke);
    rt->DrawLine({cx + r * 0.38f, cy - r * 0.36f},
                 {cx + r * 0.38f, cy - r * 0.14f}, brush, strokeW, roundStroke);
    rt->FillEllipse(D2D1::Ellipse({cx, cy + r * 0.34f}, strokeW * 0.72f,
                                  strokeW * 0.72f),
                    brush);
    break;
  }
  case PowerActionId::Sleep:
  case PowerActionId::Hibernate: {
    float mr = (id == PowerActionId::Hibernate) ? r * 0.72f : r * 0.84f;
    float mcx = (id == PowerActionId::Hibernate) ? cx - r * 0.12f : cx;
    float mcy = (id == PowerActionId::Hibernate) ? cy + r * 0.04f : cy;
    DrawD2DArc(rt, factory, mcx, mcy, mr, -42.0f, 255.0f, brush, strokeW,
               roundStroke);
    DrawD2DArc(rt, factory, mcx + mr * 0.42f, mcy - mr * 0.28f, mr * 0.72f,
               48.0f, 145.0f, brush, strokeW, roundStroke);
    if (id == PowerActionId::Hibernate) {
      float bx = cx + r * 0.42f;
      rt->DrawLine({bx, cy - r * 0.56f}, {bx, cy - r * 0.12f}, brush, strokeW,
                   roundStroke);
      rt->DrawLine({bx + r * 0.34f, cy - r * 0.56f},
                   {bx + r * 0.34f, cy - r * 0.12f}, brush, strokeW,
                   roundStroke);
    }
    break;
  }
  case PowerActionId::Restart: {
    DrawD2DArc(rt, factory, cx, cy, r * 0.78f, -45.0f, 285.0f, brush, strokeW,
               roundStroke);
    float rad = -45.0f * 3.14159265f / 180.0f;
    float ax = cx + r * 0.78f * std::cos(rad);
    float ay = cy + r * 0.78f * std::sin(rad);
    rt->DrawLine({ax - r * 0.36f, ay + r * 0.02f}, {ax + r * 0.04f, ay + r * 0.04f},
                 brush, strokeW, roundStroke);
    rt->DrawLine({ax + r * 0.04f, ay - r * 0.36f}, {ax + r * 0.04f, ay + r * 0.04f},
                 brush, strokeW, roundStroke);
    break;
  }
  case PowerActionId::ShutDown: {
    DrawD2DArc(rt, factory, cx, cy + r * 0.06f, r * 0.78f, -50.0f, 280.0f,
               brush, strokeW, roundStroke);
    rt->DrawLine({cx, cy - r * 0.88f}, {cx, cy - r * 0.04f}, brush, strokeW,
                 roundStroke);
    break;
  }
  case PowerActionId::SignOut: {
    rt->DrawLine({cx - r * 0.18f, cy - r * 0.74f},
                 {cx - r * 0.68f, cy - r * 0.74f}, brush, strokeW, roundStroke);
    rt->DrawLine({cx - r * 0.68f, cy - r * 0.74f},
                 {cx - r * 0.68f, cy + r * 0.74f}, brush, strokeW, roundStroke);
    rt->DrawLine({cx - r * 0.68f, cy + r * 0.74f},
                 {cx - r * 0.18f, cy + r * 0.74f}, brush, strokeW, roundStroke);
    rt->DrawLine({cx - r * 0.22f, cy}, {cx + r * 0.76f, cy}, brush, strokeW,
                 roundStroke);
    rt->DrawLine({cx + r * 0.42f, cy - r * 0.34f}, {cx + r * 0.76f, cy}, brush,
                 strokeW, roundStroke);
    rt->DrawLine({cx + r * 0.42f, cy + r * 0.34f}, {cx + r * 0.76f, cy}, brush,
                 strokeW, roundStroke);
    break;
  }
  }
}

void LayoutPowerPanel() {
  if (g_power.confirming) {
    g_power.panelW = kPowerConfirmW;
    g_power.panelH = kPowerConfirmH;
    float btnW = 126.0f;
    float btnH = 32.0f;
    float btnY = g_power.panelH - 14.0f - btnH;
    float gap = 12.0f;
    float left = (g_power.panelW - (2 * btnW + gap)) / 2.0f;
    g_power.cancelRect = D2D1::RectF(left, btnY, left + btnW, btnY + btnH);
    g_power.confirmRect = D2D1::RectF(left + btnW + gap, btnY,
                                      left + 2 * btnW + gap, btnY + btnH);
    g_power.needsLayout = false;
    g_power.needsRedraw = true;
    return;
  }

  g_power.itemRects.clear();
  size_t n = g_power.entries.size();
  if (n == 0) {
    g_power.panelW = g_power.panelH = 0;
    g_power.needsLayout = false;
    return;
  }

  if (g_settings.power.style == PowerStyle::MacCards) {
    float monW =
        std::max(300.0f, (g_power.monitorRect.right - g_power.monitorRect.left) /
                             std::max(1.0f, g_power.dpiScale));
    float maxW = std::max(260.0f, monW - 24.0f);
    float avail = maxW - 2 * kPowerCardsPadX - (n > 1 ? (n - 1) * kPowerCardsGap : 0);
    float tileW = std::min(kPowerCardsTileW, std::max(60.0f, avail / n));
    float totalW =
        2 * kPowerCardsPadX + n * tileW + (n > 1 ? (n - 1) * kPowerCardsGap : 0);
    g_power.panelW = totalW;
    g_power.panelH = kPowerCardsTileH + 2 * kPowerCardsPadY;
    float x = kPowerCardsPadX;
    for (size_t i = 0; i < n; i++) {
      g_power.itemRects.push_back(D2D1::RectF(
          x, kPowerCardsPadY, x + tileW, kPowerCardsPadY + kPowerCardsTileH));
      x += tileW + kPowerCardsGap;
    }
  } else {
    float y = kPowerMenuPadY;
    for (auto const &e : g_power.entries) {
      if (e.dividerBefore)
        y += kPowerMenuDivH;
      g_power.itemRects.push_back(
          D2D1::RectF(kPowerMenuPadX, y, kPowerMenuWidth - kPowerMenuPadX,
                      y + kPowerMenuRowH));
      y += kPowerMenuRowH + 2.0f;
    }
    g_power.panelW = kPowerMenuWidth;
    g_power.panelH = y - 2.0f + kPowerMenuPadY;
  }
  g_power.needsLayout = false;
  g_power.needsRedraw = true;
}

void DrawPowerTextGdiPlus(bool light) {
  if (!g_power.surface.dibBits || g_power.winWidthPx <= 0 ||
      g_power.winHeightPx <= 0 || !EnsureGdiplus()) {
    return;
  }
  namespace gp = Gdiplus;
  float s = g_power.dpiScale;
  gp::Bitmap canvas(g_power.winWidthPx, g_power.winHeightPx,
                    g_power.winWidthPx * 4, PixelFormat32bppPARGB,
                    (BYTE *)g_power.surface.dibBits);
  gp::Graphics g(&canvas);
  g.SetTextRenderingHint(gp::TextRenderingHintAntiAliasGridFit);

  gp::FontFamily family(L"Segoe UI");
  Color mainInk =
      light ? Color{242, 0x10, 0x10, 0x14} : Color{245, 0xF5, 0xF5, 0xF7};
  Color mutedInk =
      light ? Color{155, 0x24, 0x24, 0x2C} : Color{165, 0xC8, 0xCA, 0xD2};

  if (g_power.confirming) {
    gp::Font titleFont(&family, 14.5f * s, gp::FontStyleBold, gp::UnitPixel);
    gp::Font bodyFont(&family, 11.8f * s, gp::FontStyleRegular, gp::UnitPixel);
    gp::Font btnFont(&family, 13.0f * s, gp::FontStyleBold, gp::UnitPixel);
    gp::StringFormat centerFmt;
    centerFmt.SetAlignment(gp::StringAlignmentCenter);
    centerFmt.SetLineAlignment(gp::StringAlignmentCenter);
    centerFmt.SetFormatFlags(gp::StringFormatFlagsNoWrap);
    centerFmt.SetTrimming(gp::StringTrimmingEllipsisCharacter);

    gp::SolidBrush titleBrush(GdiColor(mainInk));
    gp::SolidBrush bodyBrush(GdiColor(mutedInk));
    g.DrawString(g_power.confirmEntry.confirmTitle, -1, &titleFont,
                 gp::RectF(16.0f * s, 56.0f * s, (g_power.panelW - 32.0f) * s,
                           24.0f * s),
                 &centerFmt, &titleBrush);
    g.DrawString(g_power.confirmEntry.confirmBody, -1, &bodyFont,
                 gp::RectF(16.0f * s, 79.0f * s, (g_power.panelW - 32.0f) * s,
                           20.0f * s),
                 &centerFmt, &bodyBrush);

    g.DrawString(L"Cancel", -1, &btnFont,
                 gp::RectF(g_power.cancelRect.left * s,
                           g_power.cancelRect.top * s,
                           (g_power.cancelRect.right - g_power.cancelRect.left) * s,
                           (g_power.cancelRect.bottom - g_power.cancelRect.top) * s),
                 &centerFmt, &titleBrush);
    gp::SolidBrush okBrush(GdiColor(Color{255, 0xFF, 0xFF, 0xFF}));
    g.DrawString(g_power.confirmEntry.confirmVerb, -1, &btnFont,
                 gp::RectF(g_power.confirmRect.left * s,
                           g_power.confirmRect.top * s,
                           (g_power.confirmRect.right - g_power.confirmRect.left) * s,
                           (g_power.confirmRect.bottom - g_power.confirmRect.top) * s),
                 &centerFmt, &okBrush);
    return;
  }

  if (g_settings.power.style == PowerStyle::MacCards) {
    gp::Font cardFont(&family, 12.2f * s, gp::FontStyleRegular, gp::UnitPixel);
    gp::StringFormat fmt;
    fmt.SetAlignment(gp::StringAlignmentCenter);
    fmt.SetLineAlignment(gp::StringAlignmentCenter);
    fmt.SetFormatFlags(gp::StringFormatFlagsNoWrap);
    fmt.SetTrimming(gp::StringTrimmingEllipsisCharacter);
    gp::SolidBrush inkBrush(GdiColor(mainInk));
    for (size_t i = 0; i < g_power.entries.size() && i < g_power.itemRects.size();
         i++) {
      auto const &r = g_power.itemRects[i];
      g.DrawString(g_power.entries[i].cardLabel, -1, &cardFont,
                   gp::RectF((r.left + 4.0f) * s, (r.bottom - 30.0f) * s,
                             (r.right - r.left - 8.0f) * s, 22.0f * s),
                   &fmt, &inkBrush);
    }
    return;
  }

  gp::Font rowFont(&family, 13.5f * s, gp::FontStyleRegular, gp::UnitPixel);
  gp::Font hintFont(&family, 11.2f * s, gp::FontStyleRegular, gp::UnitPixel);
  gp::StringFormat nearFmt, farFmt;
  nearFmt.SetAlignment(gp::StringAlignmentNear);
  nearFmt.SetLineAlignment(gp::StringAlignmentCenter);
  nearFmt.SetFormatFlags(gp::StringFormatFlagsNoWrap);
  farFmt.SetAlignment(gp::StringAlignmentFar);
  farFmt.SetLineAlignment(gp::StringAlignmentCenter);
  farFmt.SetFormatFlags(gp::StringFormatFlagsNoWrap);

  gp::SolidBrush inkBrush(GdiColor(mainInk));
  gp::SolidBrush hintBrush(GdiColor(mutedInk));
  for (size_t i = 0; i < g_power.entries.size() && i < g_power.itemRects.size();
       i++) {
    auto const &e = g_power.entries[i];
    auto const &r = g_power.itemRects[i];
    g.DrawString(e.label, -1, &rowFont,
                 gp::RectF((r.left + 38.0f) * s, r.top * s,
                           (r.right - r.left - 78.0f) * s,
                           (r.bottom - r.top) * s),
                 &nearFmt, &inkBrush);
    if (e.hint && e.hint[0]) {
      g.DrawString(e.hint, -1, &hintFont,
                   gp::RectF((r.left + 12.0f) * s, r.top * s,
                             (r.right - r.left - 22.0f) * s,
                             (r.bottom - r.top) * s),
                   &farFmt, &hintBrush);
    }
  }
}

void RenderPowerPanel() {
  if (!g_power.hwnd || !g_power.visible || g_power.winWidthPx <= 0 ||
      g_power.winHeightPx <= 0) {
    return;
  }
  float alphaNorm = std::clamp(g_power.alpha, 0.0f, 1.0f);
  float easedAlpha = alphaNorm * alphaNorm * (3.0f - 2.0f * alphaNorm);
  BYTE alphaByte = (BYTE)std::lround(easedAlpha * 255.0f);

  Try(
      [&] {
        if (!g_power.surface.Ensure(g_power.winWidthPx, g_power.winHeightPx))
          return;
        ID2D1Factory *factory = EnsureD2DFactory();
        ID2D1DCRenderTarget *rt = g_power.surface.rt.get();
        winrt::com_ptr<ID2D1StrokeStyle> roundStroke;
        D2D1_STROKE_STYLE_PROPERTIES sp = D2D1::StrokeStyleProperties(
            D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
            D2D1_LINE_JOIN_ROUND);
        winrt::check_hresult(
            factory->CreateStrokeStyle(sp, nullptr, 0, roundStroke.put()));

        rt->BeginDraw();
        rt->SetDpi(96.0f * g_power.dpiScale, 96.0f * g_power.dpiScale);
        rt->SetTransform(D2D1::Matrix3x2F::Identity());
        rt->Clear(D2D1::ColorF(0, 0, 0, 0));

        bool light = false;
        Look panelLook = PowerPanelLook();
        Color fill = FrostedPlateFill(panelLook, light);
        if (fill.A == 0)
          panelLook.background = Background::None;
        DrawFrostedPlate(rt, factory, g_power.panelW, g_power.panelH,
                         kPowerPanelRadius, fill, light, panelLook);

        winrt::com_ptr<ID2D1SolidColorBrush> brush;
        auto setBrush = [&](Color c) -> ID2D1SolidColorBrush * {
          if (!brush) {
            winrt::check_hresult(
                rt->CreateSolidColorBrush(D2DColor(c), brush.put()));
          } else {
            brush->SetColor(D2DColor(c));
          }
          return brush.get();
        };

        if (g_power.confirming) {
          Color accent = PowerActionAccent(g_power.confirmEntry.id);
          float badgeCx = g_power.panelW / 2.0f;
          float badgeCy = 32.0f;
          rt->FillEllipse(
              D2D1::Ellipse({badgeCx, badgeCy}, 18.0f, 18.0f),
              setBrush(Color{48, accent.R, accent.G, accent.B}));
          rt->DrawEllipse(
              D2D1::Ellipse({badgeCx, badgeCy}, 18.0f, 18.0f),
              setBrush(Color{135, accent.R, accent.G, accent.B}), 1.15f);
          DrawPowerActionGlyph(rt, factory, g_power.confirmEntry.id, badgeCx,
                               badgeCy, 9.5f, setBrush(accent), 1.9f,
                               roundStroke.get());

          Color cancelBg{
              (uint8_t)std::lround((light ? 34 : 42) +
                                   48 * g_power.hoverCancel),
              (uint8_t)(light ? 0x00 : 0xFF), (uint8_t)(light ? 0x00 : 0xFF),
              (uint8_t)(light ? 0x00 : 0xFF)};
          rt->FillRoundedRectangle(
              D2D1::RoundedRect(g_power.cancelRect, 9.0f, 9.0f),
              setBrush(cancelBg));
          rt->DrawRoundedRectangle(
              D2D1::RoundedRect(g_power.cancelRect, 9.0f, 9.0f),
              setBrush(light ? Color{35, 0, 0, 0} : Color{45, 0xFF, 0xFF, 0xFF}),
              1.0f);

          Color okBg{(uint8_t)std::lround(195 + 60 * g_power.hoverConfirm),
                     accent.R, accent.G, accent.B};
          rt->FillRoundedRectangle(
              D2D1::RoundedRect(g_power.confirmRect, 9.0f, 9.0f),
              setBrush(okBg));
        } else if (g_settings.power.style == PowerStyle::MacCards) {
          for (size_t i = 0;
               i < g_power.entries.size() && i < g_power.itemRects.size(); i++) {
            auto const &e = g_power.entries[i];
            auto const &r = g_power.itemRects[i];
            float h = e.hoverAnim;
            float lift = 2.0f * h;
            D2D1_RECT_F cardR =
                D2D1::RectF(r.left, r.top - lift, r.right, r.bottom - lift);
            float rad = SquircleRadius(cardR.right - cardR.left,
                                       cardR.bottom - cardR.top, 11.0f);
            auto cardGeo = SquircleD2D(
                factory, Squircle(cardR.left, cardR.top,
                                  cardR.right - cardR.left,
                                  cardR.bottom - cardR.top, rad, rad));
            Color accent = PowerActionAccent(e.id);
            Color tileBg =
                light ? Color{(uint8_t)std::lround(68 + 64 * h), 0xFA, 0xFA, 0xFC}
                      : Color{(uint8_t)std::lround(44 + 54 * h), 0xFF, 0xFF, 0xFF};
            rt->FillGeometry(cardGeo.get(), setBrush(tileBg));
            Color rimCol{
                (uint8_t)std::lround(42 + 135 * h),
                (uint8_t)std::lround((light ? 0x40 : 0xFF) * (1.0f - h) +
                                     accent.R * h),
                (uint8_t)std::lround((light ? 0x40 : 0xFF) * (1.0f - h) +
                                     accent.G * h),
                (uint8_t)std::lround((light ? 0x45 : 0xFF) * (1.0f - h) +
                                     accent.B * h)};
            rt->DrawGeometry(cardGeo.get(), setBrush(rimCol), 1.0f + 0.35f * h);

            float gcx = (cardR.left + cardR.right) / 2.0f;
            float gcy = cardR.top + 33.0f;
            rt->FillEllipse(
                D2D1::Ellipse({gcx, gcy}, 18.0f, 18.0f),
                setBrush(Color{(uint8_t)std::lround(38 + 42 * h), accent.R,
                               accent.G, accent.B}));
            DrawPowerActionGlyph(rt, factory, e.id, gcx, gcy, 9.5f,
                                 setBrush(accent), 1.85f, roundStroke.get());
          }
        } else {
          for (size_t i = 0;
               i < g_power.entries.size() && i < g_power.itemRects.size(); i++) {
            auto const &e = g_power.entries[i];
            auto const &r = g_power.itemRects[i];
            if (e.dividerBefore) {
              float divY = r.top - kPowerMenuDivH / 2.0f;
              rt->DrawLine(
                  {kPowerMenuPadX + 8.0f, divY},
                  {g_power.panelW - kPowerMenuPadX - 8.0f, divY},
                  setBrush(light ? Color{36, 0, 0, 0}
                                 : Color{42, 0xFF, 0xFF, 0xFF}),
                  1.0f);
            }
            float h = e.hoverAnim;
            Color accent = PowerActionAccent(e.id);
            if (h > 0.01f) {
              Color rowBg{(uint8_t)std::lround((e.destructive ? 78 : 54) * h),
                          accent.R, accent.G, accent.B};
              rt->FillRoundedRectangle(D2D1::RoundedRect(r, 8.0f, 8.0f),
                                       setBrush(rowBg));
            }
            float gcx = r.left + 19.0f;
            float gcy = (r.top + r.bottom) / 2.0f;
            Color glyphCol{
                245,
                (uint8_t)std::lround((light ? 0x1A : 0xEE) * (1.0f - h) +
                                     accent.R * h),
                (uint8_t)std::lround((light ? 0x1C : 0xF0) * (1.0f - h) +
                                     accent.G * h),
                (uint8_t)std::lround((light ? 0x22 : 0xF4) * (1.0f - h) +
                                     accent.B * h)};
            if (e.id == PowerActionId::ShutDown)
              glyphCol = Color{255, accent.R, accent.G, accent.B};
            DrawPowerActionGlyph(rt, factory, e.id, gcx, gcy, 7.2f,
                                 setBrush(glyphCol), 1.65f, roundStroke.get());
          }
        }

        HRESULT hr = rt->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) {
          g_power.surface.Release();
          g_power.needsRedraw = true;
          return;
        }
        winrt::check_hresult(hr);

        DrawPowerTextGdiPlus(light);
        g_power.surface.Present(
            g_power.hwnd, {g_power.winLeftPx, g_power.winTopPx},
            {g_power.winWidthPx, g_power.winHeightPx}, alphaByte);
      },
      L"RenderPowerPanel");
}

void HidePowerPanel(bool immediate) {
  if (HWND mw = g_modWindow) {
    if (immediate)
      KillTimer(mw, kPowerWatchTimer);
  }
  if (!g_power.visible)
    return;
  g_power.targetAlpha = 0.0f;
  if (immediate || g_settings.animationMs <= 0) {
    g_power.alpha = 0.0f;
    g_power.visible = false;
    g_power.confirming = false;
    g_power.hoveredIndex = g_power.pressedIndex = -1;
    if (g_power.hwnd && IsWindow(g_power.hwnd))
      ShowWindow(g_power.hwnd, SW_HIDE);
    if (HWND mw = g_modWindow)
      KillTimer(mw, kPowerWatchTimer);
  } else {
    StartFrames();
  }
}

void DestroyPowerPanel() {
  if (HWND mw = g_modWindow)
    KillTimer(mw, kPowerWatchTimer);
  HidePowerPanel(true);
  g_power.surface.Release();
  if (HWND w = g_power.hwnd) {
    g_power.hwnd = nullptr;
    DestroyWindow(w);
  }
  g_power.entries.clear();
  g_power.entries.shrink_to_fit();
  g_power.itemRects.clear();
  g_power.itemRects.shrink_to_fit();
}

bool IsCursorOverPowerPanel(POINT pt) {
  if (!g_power.hwnd || !g_power.visible || !IsWindowVisible(g_power.hwnd))
    return false;
  HWND under = WindowFromPoint(pt);
  HWND underRoot = under ? GetAncestor(under, GA_ROOT) : nullptr;
  if (under == g_power.hwnd || underRoot == g_power.hwnd)
    return true;
  RECT r{};
  return GetWindowRect(g_power.hwnd, &r) && PtInRect(&r, pt);
}

bool IsPowerPanelKeepingDock(POINT) {
  return g_power.visible && g_power.targetAlpha > 0.0f;
}

bool StepPowerPanel(float dt, float alphaExp) {
  if (!g_power.visible || !g_power.hwnd)
    return true;
  bool settled = true;

  float fadeStep =
      g_settings.animationMs > 0 ? (dt * 1000.0f / kPowerFadeMs) : 1.0f;
  if (g_power.alpha != g_power.targetAlpha) {
    float nextA =
        g_power.alpha +
        (g_power.targetAlpha > g_power.alpha ? fadeStep : -fadeStep);
    g_power.alpha = std::clamp(nextA, 0.0f, 1.0f);
    if (g_power.targetAlpha > 0.0f && g_power.alpha >= g_power.targetAlpha) {
      g_power.alpha = g_power.targetAlpha;
    } else if (g_power.targetAlpha <= 0.0f && g_power.alpha <= 0.01f) {
      g_power.alpha = 0.0f;
      HidePowerPanel(true);
      return true;
    } else {
      settled = false;
    }
    g_power.needsRedraw = true;
  }

  if (g_power.needsLayout)
    LayoutPowerPanel();

  auto easeVal = [&](float &cur, float target, float eps) {
    if (std::fabs(target - cur) <= eps) {
      cur = target;
      return;
    }
    cur += (target - cur) * alphaExp;
    if (std::fabs(target - cur) <= eps)
      cur = target;
    else
      settled = false;
    g_power.needsRedraw = true;
  };

  float desiredBottom =
      g_power.anchorBottomY +
      (1.0f - g_power.alpha) * (kPowerSlideDip * g_power.dpiScale);
  easeVal(g_power.curCenterX, g_power.anchorCenterX, 0.35f);
  easeVal(g_power.curBottomY, desiredBottom, 0.35f);
  easeVal(g_power.hoverCancel,
          (g_power.confirming && g_power.hoveredIndex == 0) ? 1.0f : 0.0f,
          0.02f);
  easeVal(g_power.hoverConfirm,
          (g_power.confirming && g_power.hoveredIndex == 1) ? 1.0f : 0.0f,
          0.02f);
  for (size_t i = 0; i < g_power.entries.size(); i++) {
    float targetH =
        (!g_power.confirming && (int)i == g_power.hoveredIndex) ? 1.0f : 0.0f;
    easeVal(g_power.entries[i].hoverAnim, targetH, 0.02f);
  }

  int wPx = std::max(1, (int)std::ceil(g_power.panelW * g_power.dpiScale));
  int hPx = std::max(1, (int)std::ceil(g_power.panelH * g_power.dpiScale));
  int xPx = (int)std::lround(g_power.curCenterX) - wPx / 2;
  int yPx = (int)std::lround(g_power.curBottomY) - hPx;
  RECT const &m = g_power.monitorRect;
  if (m.right > m.left && m.bottom > m.top) {
    int pad = 6;
    int minX = m.left + pad;
    int maxX = std::max<int>(minX, m.right - wPx - pad);
    xPx = std::clamp(xPx, minX, maxX);
    yPx = std::max<int>(yPx, m.top + pad);
  }
  if (xPx != g_power.winLeftPx || yPx != g_power.winTopPx ||
      wPx != g_power.winWidthPx || hPx != g_power.winHeightPx) {
    g_power.winLeftPx = xPx;
    g_power.winTopPx = yPx;
    g_power.winWidthPx = wPx;
    g_power.winHeightPx = hPx;
    g_power.needsRedraw = true;
  }

  if (g_power.needsRedraw) {
    g_power.needsRedraw = false;
    RenderPowerPanel();
  }
  return settled;
}

int HitTestPower(float x, float y) {
  if (g_power.confirming) {
    if (PtInD2DRect(g_power.cancelRect, x, y))
      return 0;
    if (PtInD2DRect(g_power.confirmRect, x, y))
      return 1;
    return -1;
  }
  for (int i = 0; i < (int)g_power.itemRects.size(); i++) {
    if (PtInD2DRect(g_power.itemRects[i], x, y))
      return i;
  }
  return -1;
}

void ShowPowerPanelForItem(DockView const &v, DockItemData const &item) {
  if (g_unloading || !g_settings.power.enabled || !EnsurePowerWindow())
    return;
  LONG ax = 0, ay = 0;
  if (!ComputePreviewAnchor(v, item, /*forHover=*/false, ax, ay))
    return;
  DismissHoverPreview();

  g_power.dockHwnd = v.dockHwnd;
  g_power.monitor = v.monitor;
  g_power.monitorRect = v.monitorRect;
  g_power.dpiScale = v.dpiScale;
  g_power.confirming = false;
  g_power.hoveredIndex = g_power.pressedIndex = -1;
  g_power.hoverCancel = g_power.hoverConfirm = 0.0f;
  g_power.entries = BuildPowerEntries();
  LayoutPowerPanel();

  g_power.anchorCenterX = (float)ax;
  g_power.anchorBottomY = (float)ay;
  if (!g_power.visible || g_power.alpha <= 0.02f) {
    g_power.curCenterX = (float)ax;
    g_power.curBottomY = (float)ay + kPowerSlideDip * g_power.dpiScale;
  }
  g_power.fgAtOpen = GetForegroundWindow();
  g_power.visible = true;
  g_power.targetAlpha = 1.0f;
  g_power.needsRedraw = true;

  if (g_settings.animationMs <= 0)
    g_power.alpha = 1.0f;
  StepPowerPanel(0.016f, 1.0f);
  SetWindowPos(g_power.hwnd, HWND_TOPMOST, g_power.winLeftPx, g_power.winTopPx,
               g_power.winWidthPx, g_power.winHeightPx,
               SWP_NOACTIVATE | SWP_SHOWWINDOW);
  if (HWND mw = g_modWindow)
    SetTimer(mw, kPowerWatchTimer, kPreviewWatchMs, nullptr);
  StartFrames();
}

void TogglePowerPanelForItem(DockView const &v, DockItemData const &item) {
  if (g_power.visible && g_power.targetAlpha > 0.5f) {
    HidePowerPanel(false);
  } else {
    ShowPowerPanelForItem(v, item);
  }
}

void SyncOpenPowerPanel() {
  if (g_unloading || !g_power.visible || g_power.targetAlpha <= 0.0f)
    return;
  if (!g_settings.power.enabled) {
    HidePowerPanel(false);
    return;
  }
  for (auto const &v : g_dockViews) {
    if (g_power.dockHwnd && v.dockHwnd != g_power.dockHwnd)
      continue;
    for (auto const &item : v.items) {
      if (item.isPower) {
        LONG ax = 0, ay = 0;
        if (ComputePreviewAnchor(v, item, /*forHover=*/false, ax, ay)) {
          g_power.anchorCenterX = (float)ax;
          g_power.anchorBottomY = (float)ay;
          StartFrames();
        }
        return;
      }
    }
  }
  HidePowerPanel(false);
}

LRESULT CALLBACK PowerWindowProc(HWND hWnd, UINT msg, WPARAM wParam,
                                 LPARAM lParam) {
  switch (msg) {
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATE;
  case WM_NCHITTEST:
    return (g_power.visible &&
            (g_power.alpha > 0.01f || g_power.targetAlpha > 0.0f))
               ? HTCLIENT
               : HTTRANSPARENT;
  case WM_MOUSEMOVE: {
    if (!g_power.visible)
      return 0;
    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
    TrackMouseEvent(&tme);
    g_power.pointerOver = true;
    g_dockAwayTicks = 0;
    float x = GET_X_LPARAM(lParam) / g_power.dpiScale;
    float y = GET_Y_LPARAM(lParam) / g_power.dpiScale;
    int hit = HitTestPower(x, y);
    if (hit != g_power.hoveredIndex) {
      g_power.hoveredIndex = hit;
      g_power.needsRedraw = true;
      StartFrames();
    }
    return 0;
  }
  case WM_MOUSELEAVE:
    g_power.pointerOver = false;
    if (g_power.hoveredIndex >= 0) {
      g_power.hoveredIndex = -1;
      g_power.needsRedraw = true;
      StartFrames();
    }
    return 0;
  case WM_LBUTTONDOWN: {
    if (!g_power.visible)
      return 0;
    float x = GET_X_LPARAM(lParam) / g_power.dpiScale;
    float y = GET_Y_LPARAM(lParam) / g_power.dpiScale;
    g_power.pressedIndex = HitTestPower(x, y);
    SetCapture(hWnd);
    return 0;
  }
  case WM_LBUTTONUP: {
    if (GetCapture() == hWnd)
      ReleaseCapture();
    int pIdx = g_power.pressedIndex;
    g_power.pressedIndex = -1;
    if (!g_power.visible)
      return 0;
    float x = GET_X_LPARAM(lParam) / g_power.dpiScale;
    float y = GET_Y_LPARAM(lParam) / g_power.dpiScale;
    int hit = HitTestPower(x, y);
    if (hit >= 0 && (pIdx < 0 || hit == pIdx)) {
      if (g_power.confirming) {
        if (hit == 0) {
          g_power.confirming = false;
          g_power.hoveredIndex = -1;
          g_power.needsLayout = true;
          g_power.needsRedraw = true;
          StartFrames();
        } else if (hit == 1) {
          ExecutePowerAction(g_power.confirmEntry.id);
        }
      } else if (hit < (int)g_power.entries.size()) {
        PowerEntry entry = g_power.entries[hit];
        if (NeedsPowerConfirm(entry)) {
          g_power.confirming = true;
          g_power.confirmEntry = entry;
          g_power.hoveredIndex = -1;
          g_power.hoverCancel = g_power.hoverConfirm = 0.0f;
          g_power.needsLayout = true;
          g_power.needsRedraw = true;
          StartFrames();
        } else {
          ExecutePowerAction(entry.id);
        }
      }
    }
    return 0;
  }
  case WM_CAPTURECHANGED:
    g_power.pressedIndex = -1;
    return 0;
  case WM_NCDESTROY:
    if (g_power.hwnd == hWnd)
      g_power.hwnd = nullptr;
    break;
  }
  return DefWindowProcW(hWnd, msg, wParam, lParam);
}

void OnPowerWatchTimer() {
  HWND mw = g_modWindow;
  if (g_unloading || !g_power.visible || g_power.targetAlpha <= 0.0f) {
    if (mw)
      KillTimer(mw, kPowerWatchTimer);
    return;
  }
  if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0) {
    if (g_power.confirming) {
      g_power.confirming = false;
      g_power.hoveredIndex = -1;
      g_power.needsLayout = true;
      g_power.needsRedraw = true;
      StartFrames();
    } else {
      HidePowerPanel(false);
    }
    return;
  }
  POINT pt{};
  if (!GetCursorPos(&pt))
    return;
  HWND under = WindowFromPoint(pt);
  HWND underRoot = under ? GetAncestor(under, GA_ROOT) : nullptr;
  bool overPanel = IsCursorOverPowerPanel(pt);
  bool overAnyDock = false;
  for (auto const &v : g_dockViews) {
    if (v.dockHwnd && (under == v.dockHwnd || underRoot == v.dockHwnd)) {
      overAnyDock = true;
      break;
    }
  }
  HWND fg = GetForegroundWindow();
  if (fg && g_power.fgAtOpen && fg != g_power.fgAtOpen &&
      fg != g_power.hwnd && GetCapture() != g_power.hwnd) {
    HidePowerPanel(false);
    return;
  }
  bool mouseDown = ((GetAsyncKeyState(VK_LBUTTON) |
                     GetAsyncKeyState(VK_RBUTTON) |
                     GetAsyncKeyState(VK_MBUTTON)) &
                    0x8000) != 0;
  if (mouseDown && !overPanel && !overAnyDock &&
      GetCapture() != g_power.hwnd) {
    HidePowerPanel(false);
  }
}

void DismissHoverPreview() {
  KillHoverPreviewTimers();
  g_hoverPreviewTargetGroup = nullptr;
  g_hoverPreviewShownGroup = nullptr;
  g_thumbFromClick = false;
  if (g_settings.previewStyle == PreviewStyle::Mac)
    HidePreviewShelf(false);
  DismissNativeThumbnails();
}

bool SetThumbAnchorFromItem(DockView const &v, DockItemData const &item,
                            bool forHover) {
  LONG ax = 0, ay = 0;
  if (!ComputePreviewAnchor(v, item, forHover, ax, ay))
    return false;
  g_thumbAnchor = {true, v.monitor, item.group, ax, ay};
  return true;
}

bool FindDockItemForGroup(void *pGroup, HMONITOR preferredMon,
                          DockView const *&outView,
                          DockItemData const *&outItem) {
  outView = nullptr;
  outItem = nullptr;
  if (!pGroup)
    return false;
  auto matchInView = [&](DockView const &v) {
    for (auto const &item : v.items) {
      if (item.group == pGroup) {
        outView = &v;
        outItem = &item;
        return true;
      }
    }
    return false;
  };
  if (g_hoverView && matchInView(*g_hoverView))
    return true;
  if (preferredMon) {
    for (auto const &v : g_dockViews) {
      if (v.monitor == preferredMon && matchInView(v))
        return true;
    }
  }
  for (auto const &v : g_dockViews) {
    if (matchInView(v))
      return true;
  }
  return false;
}

bool SetThumbAnchorForGroup(void *pGroup, bool forHover) {
  DockView const *v = nullptr;
  DockItemData const *item = nullptr;
  if (!FindDockItemForGroup(pGroup, g_thumbAnchor.monitor, v, item))
    return false;
  return SetThumbAnchorFromItem(*v, *item, forHover);
}

POINT ComputeThumbWindowPos(int w, int h) {
  int x = g_thumbAnchor.anchorX - w / 2;
  int y = g_thumbAnchor.anchorTopY - h;
  MONITORINFO mi{sizeof(mi)};
  if (g_thumbAnchor.monitor && GetMonitorInfoW(g_thumbAnchor.monitor, &mi)) {
    int pad = 4;
    int margin =
        (mi.rcMonitor.right - mi.rcMonitor.left >= w + 2 * pad) ? pad : 0;
    int minX = mi.rcMonitor.left + margin;
    int maxX = std::max<int>(minX, mi.rcMonitor.right - w - margin);
    x = std::clamp(x, minX, maxX);
    y = std::max<int>(y, mi.rcMonitor.top + pad);
  }
  return {x, y};
}

void ClearThumbState(HWND closingHwnd = nullptr) {
  g_thumbAnchor.active = false;
  g_hoverPreviewShownGroup = nullptr;
  g_thumbFromClick = false;
  if (closingHwnd && g_thumbHwnd == closingHwnd)
    g_thumbHwnd = nullptr;
}

bool ResolveThumbWindowPlacement(HWND hwnd, int cx, int cy, bool needSize,
                                 POINT &outPt) {
  RECT cur{};
  int w = cx;
  int h = cy;
  if ((needSize || w <= 0 || h <= 0) && GetWindowRect(hwnd, &cur)) {
    w = cur.right - cur.left;
    h = cur.bottom - cur.top;
  }
  if (w <= 0 || h <= 0)
    return false;
  outPt = ComputeThumbWindowPos(w, h);
  return true;
}

void RepositionThumbWindowIfVisible() {
  if (g_unloading || !g_thumbAnchor.active || !g_thumbHwnd ||
      !IsWindow(g_thumbHwnd) || !IsWindowVisible(g_thumbHwnd)) {
    return;
  }
  RECT r{};
  POINT pt{};
  if (GetWindowRect(g_thumbHwnd, &r) &&
      ResolveThumbWindowPlacement(g_thumbHwnd, 0, 0, true, pt) &&
      (r.left != pt.x || r.top != pt.y)) {
    SetWindowPos(g_thumbHwnd, HWND_TOPMOST, pt.x, pt.y, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE);
  }
}

void UpdateHoverPreviewTarget(DockView *v) {
  HWND mw = g_modWindow;
  if (!mw || g_unloading)
    return;
  if (!g_settings.previews || !v || !g_pointerOver || g_dragging ||
      DockHidden()) {
    KillTimer(mw, kHoverPreviewTimer);
    g_hoverPreviewTargetGroup = nullptr;
    return;
  }
  bool isMac = g_settings.previewStyle == PreviewStyle::Mac;
  bool alreadyShown =
      isMac ? (g_preview.visible && g_preview.targetAlpha > 0.0f)
            : (g_thumbHwnd && IsWindowVisible(g_thumbHwnd));
  DockItemData const *hit = FindHoverItem(*v, g_pointerX);
  void *targetGroup =
      (hit && hit->isRunning && hit->group) ? hit->group : nullptr;
  if (targetGroup == g_hoverPreviewTargetGroup &&
      v->dockHwnd == g_hoverPreviewViewHwnd) {
    bool sameOpen =
        isMac ? (alreadyShown && targetGroup && targetGroup == g_preview.group)
              : (alreadyShown && targetGroup &&
                 targetGroup == g_hoverPreviewShownGroup);
    if (sameOpen)
      KillTimer(mw, kHoverDismissTimer);
    return;
  }
  g_hoverPreviewViewHwnd = v->dockHwnd;
  g_hoverPreviewTargetGroup = targetGroup;
  KillTimer(mw, kHoverPreviewTimer);
  if (targetGroup) {
    KillTimer(mw, kHoverDismissTimer);
    bool sameOpen =
        isMac ? (alreadyShown && targetGroup == g_preview.group)
              : (alreadyShown && targetGroup == g_hoverPreviewShownGroup);
    if (sameOpen)
      return;
    SetTimer(mw, kHoverPreviewTimer,
             alreadyShown ? kHoverSwitchDelayMs : kHoverPreviewDelayMs,
             nullptr);
  } else if (isMac ? (g_preview.visible && !g_preview.sticky)
                   : (g_hoverPreviewShownGroup && !g_thumbFromClick)) {
    SetTimer(mw, kHoverDismissTimer, kHoverDismissDelayMs, nullptr);
  }
}

void OnHoverPreviewTimer() {
  if (HWND mw = g_modWindow)
    KillTimer(mw, kHoverPreviewTimer);
  if (g_unloading || !g_settings.previews || !g_pointerOver || !g_hoverView ||
      g_dragging || DockHidden() || !g_hoverPreviewTargetGroup) {
    return;
  }
  DockView &v = *g_hoverView;
  if (v.dockHwnd != g_hoverPreviewViewHwnd)
    return;
  DockItemData const *hit = FindHoverItem(v, g_pointerX);
  if (!hit || !hit->isRunning || !hit->group ||
      hit->group != g_hoverPreviewTargetGroup) {
    return;
  }
  if (g_settings.previewStyle == PreviewStyle::Mac) {
    DockItemData item = *hit;
    ShowMacPreviewForGroup(v, item, /*forHover=*/true, /*sticky=*/false);
    return;
  }
  auto tlOpt = FindTaskListForView(v);
  if (!tlOpt || !tlOpt->base || !IsWindow(tlOpt->listHwnd) ||
      !CTaskListWnd__GetTBGroupFromGroup_Addr ||
      !CTaskListWnd__DisplayExtendedUI_Original) {
    return;
  }
  void *tbGroup =
      CTaskListWnd__GetTBGroupFromGroup_Addr(tlOpt->base, hit->group, nullptr);
  if (!tbGroup)
    return;
  DockItemData item = *hit;
  Try(
      [&] {
        g_hoverPreviewShownGroup = item.group;
        g_thumbFromClick = false;
        SetThumbAnchorFromItem(v, item, /*forHover=*/true);
        HRESULT hr = CTaskListWnd__DisplayExtendedUI_Original(
            tlOpt->base, tbGroup, 0, 0, 0);
        if (FAILED(hr)) {
          g_hoverPreviewShownGroup = nullptr;
          g_thumbAnchor.active = false;
        }
      },
      L"OnHoverPreviewTimer");
}

void OnHoverDismissTimer() {
  HWND mw = g_modWindow;
  if (g_settings.previewStyle == PreviewStyle::Mac) {
    POINT pt{};
    if (GetCursorPos(&pt) &&
        (IsCursorOverPreviewShelf(pt) || IsCursorOverSamePreviewDockItem())) {
      if (mw)
        KillTimer(mw, kHoverDismissTimer);
      return;
    }
    if (mw)
      KillTimer(mw, kHoverDismissTimer);
    if (!g_unloading && g_preview.visible && !g_preview.sticky)
      HidePreviewShelf(false);
    return;
  }
  if (g_unloading || !g_hoverPreviewShownGroup || g_thumbFromClick) {
    if (mw)
      KillTimer(mw, kHoverDismissTimer);
    return;
  }
  if (IsCursorOverThumbWindow()) {
    if (mw)
      SetTimer(mw, kHoverDismissTimer, kHoverDismissDelayMs, nullptr);
    return;
  }
  if (g_pointerOver && g_hoverView && g_settings.previews) {
    if (DockItemData const *hit = FindHoverItem(*g_hoverView, g_pointerX)) {
      if (hit->isRunning && hit->group == g_hoverPreviewShownGroup) {
        if (mw)
          KillTimer(mw, kHoverDismissTimer);
        return;
      }
    }
  }
  if (mw)
    KillTimer(mw, kHoverDismissTimer);
  DismissHoverPreview();
}

void HandleDockClick(DockView &v, int idx, UINT button) {
  if (idx < 0 || idx >= (int)v.items.size())
    return;
  DockItemData item = v.items[idx];
  if (item.isPower) {
    if (button == WM_LBUTTONUP || button == WM_RBUTTONUP) {
      KillHoverPreviewTimers();
      g_hoverPreviewTargetGroup = nullptr;
      SuppressLabel();
      TogglePowerPanelForItem(v, item);
    }
    return;
  }
  HidePowerPanel(false);
  auto tlOpt = FindTaskListForView(v);
  if (!tlOpt || !item.group || !IsWindow(tlOpt->listHwnd))
    return;
  TaskListInstance tl = *tlOpt;

  void *tbGroup =
      (tl.base && CTaskListWnd__GetTBGroupFromGroup_Addr)
          ? CTaskListWnd__GetTBGroupFromGroup_Addr(tl.base, item.group, nullptr)
          : nullptr;
  if (!tbGroup && item.isRunning)
    return;

  Try(
      [&] {
        if (button == WM_LBUTTONUP) {
          KillHoverPreviewTimers();
          g_hoverPreviewShownGroup = nullptr;
          g_hoverPreviewTargetGroup = nullptr;
          g_thumbFromClick = true;
          SuppressLabel();

          if (g_settings.previewStyle == PreviewStyle::Mac) {
            int numItems =
                (tbGroup && CTaskBtnGroup_GetNumItems_Addr)
                    ? CTaskBtnGroup_GetNumItems_Addr(tbGroup)
                    : (CTaskGroup_GetNumItems_Addr
                           ? CTaskGroup_GetNumItems_Addr(item.group)
                           : 0);
            if (item.isRunning && numItems > 1) {
              if (g_preview.visible && g_preview.sticky &&
                  g_preview.group == item.group &&
                  g_preview.targetAlpha > 0.5f) {
                HidePreviewShelf(false);
              } else {
                ShowMacPreviewForGroup(v, item, /*forHover=*/false,
                                       /*sticky=*/true);
              }
              return;
            }
            HidePreviewShelf(false);
          }

          SetThumbAnchorFromItem(v, item, /*forHover=*/false);
          if (tl.acc && CTaskListWnd_DoDefaultAction_Addr) {
            CTaskListWnd_DoDefaultAction_Addr(tl.acc, item.group, 0);
          } else if (tl.ui && CTaskListWnd_ActivateTask_Original) {
            CTaskListWnd_ActivateTask_Original(tl.ui, item.group, item.item);
          }
        } else if (button == WM_MBUTTONUP) {
          DismissHoverPreview();
          if (tl.base && tbGroup && CTaskListWnd__HandleClick_Addr) {
            CTaskListWnd__HandleClick_Addr(tl.base, tbGroup, 0,
                                           1 /* new instance */, 0, 0);
          }
        } else if (button == WM_RBUTTONUP) {
          DismissHoverPreview();
          SuppressLabel();
          RECT wr{};
          if (GetWindowRect(v.dockHwnd, &wr)) {
            float cx = item.center + item.shift;
            float topY =
                v.top + g_size.padY + g_size.icon - g_size.icon * item.scale;
            POINT screenPt{wr.left + (int)std::lround(cx * v.dpiScale),
                           wr.top + (int)std::lround(topY * v.dpiScale)};
            auto showJump = tl.isMulti && CTaskListWndMulti_ShowJumpView_Addr
                                ? CTaskListWndMulti_ShowJumpView_Addr
                                : CTaskListWnd_ShowJumpView_Addr;
            if (tl.site && CTaskListWnd_OnContextMenu_Addr) {
              CTaskListWnd_OnContextMenu_Addr(tl.site, screenPt, tl.listHwnd,
                                              false, item.group, item.item);
            } else if (tl.ui && showJump) {
              showJump(tl.ui, item.group, item.item, false);
            }
          }
        }
      },
      L"HandleDockClick");
}

void CommitDragReorder(DockView &v, int dragIdx) {
  if (dragIdx < 0 || dragIdx >= (int)v.items.size())
    return;
  DockItemData dragged = v.items[dragIdx];
  if (dragged.isPower || !dragged.group ||
      (g_settings.explorerFirst && dragged.isExplorer))
    return;

  auto tlOpt = FindTaskListForView(v);
  if (!tlOpt || !tlOpt->ui || !IsWindow(tlOpt->listHwnd))
    return;
  TaskListInstance tl = *tlOpt;
  auto reorder = tl.isMulti && CTaskListWndMulti_ReorderTaskGroup_Addr
                     ? CTaskListWndMulti_ReorderTaskGroup_Addr
                     : CTaskListWnd_ReorderTaskGroup_Addr;
  if (!reorder)
    return;

  float dropX = dragged.center + (g_dragCurrentX - g_dragStartX);
  int targetIdx = dragIdx;
  float bestDist = std::numeric_limits<float>::max();
  for (int i = 0; i < (int)v.items.size(); i++) {
    if (v.items[i].isPower || !v.items[i].group ||
        (g_settings.explorerFirst && v.items[i].isExplorer))
      continue;
    float dist = std::fabs(dropX - v.items[i].center);
    if (dist < bestDist) {
      bestDist = dist;
      targetIdx = i;
    }
  }
  if (targetIdx != dragIdx && v.items[targetIdx].group) {
    Try(
        [&] {
          reorder(tl.ui, dragged.group, v.items[targetIdx].group);
          v.needsIconSync = true;
          RequestDockSync();
        },
        L"CommitDragReorder");
  }
}

LRESULT CALLBACK DockWindowProc(HWND hWnd, UINT msg, WPARAM wParam,
                                LPARAM lParam) {
  auto *v = (DockView *)GetWindowLongPtrW(hWnd, GWLP_USERDATA);
  switch (msg) {
  case WM_NCCREATE: {
    auto *cs = (CREATESTRUCTW *)lParam;
    SetWindowLongPtrW(hWnd, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
    return TRUE;
  }
  case WM_NCHITTEST: {
    if (!v || DockFullyHidden() || v->items.empty())
      return HTTRANSPARENT;
    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    ScreenToClient(hWnd, &pt);
    float x = pt.x / v->dpiScale;
    float y = pt.y / v->dpiScale;
    float pL = std::min(v->left >= 0 ? v->left : v->baseLeft, v->baseLeft);
    float pR = std::max(
        (v->left >= 0 ? v->left + v->width : v->baseLeft + v->baseWidth),
        v->baseLeft + v->baseWidth);
    if (x >= pL && x <= pR && y >= v->top && y <= v->top + g_size.dockHeight) {
      return HTCLIENT;
    }
    if (HitTestItem(*v, x, y) >= 0)
      return HTCLIENT;
    return HTTRANSPARENT;
  }
  case WM_MOUSEMOVE: {
    if (!v)
      break;
    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
    TrackMouseEvent(&tme);
    float x = GET_X_LPARAM(lParam) / v->dpiScale;
    float y = GET_Y_LPARAM(lParam) / v->dpiScale;

    if (g_dragging && g_dragView == v) {
      g_dragCurrentX = x;
      if (g_dragIndex >= 0 && g_dragIndex < (int)v->items.size() &&
          !v->items[g_dragIndex].isPower &&
          !(g_settings.explorerFirst && v->items[g_dragIndex].isExplorer) &&
          std::fabs(x - g_dragStartX) > 4.0f) {
        g_dragMoved = true;
      }
      StartFrames();
      return 0;
    }

    float pL = std::min(v->left >= 0 ? v->left : v->baseLeft, v->baseLeft);
    float pR = std::max(
        (v->left >= 0 ? v->left + v->width : v->baseLeft + v->baseWidth),
        v->baseLeft + v->baseWidth);
    bool inSpan = !v->items.empty() && x >= pL && x <= pR;
    bool over = inSpan && (y >= v->top || (g_pointerOver && g_hoverView == v));
    if (DockHidden()) {
      if (inSpan)
        RevealDock(true);
      return 0;
    }
    if (!over) {
      g_labelSuppressed = false;
      if (g_pointerOver) {
        g_pointerOver = false;
        StartFrames();
      }
      UpdateHoverPreviewTarget(nullptr);
      return 0;
    }
    g_hoverView = v;
    g_pointerX = x;
    g_pointerOver = true;
    StartFrames();
    UpdateHoverPreviewTarget(v);
    return 0;
  }
  case WM_MOUSELEAVE: {
    if (g_hoverView == v) {
      g_pointerOver = false;
      g_labelSuppressed = false;
      if (HWND mw = g_modWindow) {
        KillTimer(mw, kHoverPreviewTimer);
        if (g_hoverPreviewShownGroup && !g_thumbFromClick)
          SetTimer(mw, kHoverDismissTimer, kHoverDismissDelayMs, nullptr);
      }
      g_hoverPreviewTargetGroup = nullptr;
      StartFrames();
    }
    return 0;
  }
  case WM_LBUTTONDOWN: {
    if (!v)
      break;
    KillHoverPreviewTimers();
    g_hoverPreviewTargetGroup = nullptr;
    float x = GET_X_LPARAM(lParam) / v->dpiScale;
    float y = GET_Y_LPARAM(lParam) / v->dpiScale;
    int idx = HitTestItem(*v, x, y);
    if (idx >= 0) {
      SetCapture(hWnd);
      g_dragging = true;
      g_dragView = v;
      g_dragIndex = idx;
      g_dragStartX = g_dragCurrentX = x;
      g_dragMoved = false;
      v->needsRedrawPlate = true;
      StartFrames();
    }
    return 0;
  }
  case WM_LBUTTONUP: {
    if (!v)
      break;
    if (GetCapture() == hWnd)
      ReleaseCapture();
    float x = GET_X_LPARAM(lParam) / v->dpiScale;
    float y = GET_Y_LPARAM(lParam) / v->dpiScale;
    int wasIdx = g_dragIndex;
    bool wasMoved = g_dragMoved;
    g_dragging = false;
    g_dragIndex = -1;
    g_dragMoved = false;
    g_dragView = nullptr;
    v->needsRedrawPlate = true;
    if (wasMoved) {
      CommitDragReorder(*v, wasIdx);
    } else {
      int idx = HitTestItem(*v, x, y);
      if (idx >= 0 && (wasIdx < 0 || idx == wasIdx))
        HandleDockClick(*v, idx, WM_LBUTTONUP);
    }
    StartFrames();
    return 0;
  }
  case WM_CAPTURECHANGED: {
    if (g_dragView)
      g_dragView->needsRedrawPlate = true;
    g_dragging = false;
    g_dragIndex = -1;
    g_dragMoved = false;
    g_dragView = nullptr;
    StartFrames();
    return 0;
  }
  case WM_MBUTTONUP:
  case WM_RBUTTONUP: {
    if (!v)
      break;
    float x = GET_X_LPARAM(lParam) / v->dpiScale;
    float y = GET_Y_LPARAM(lParam) / v->dpiScale;
    int idx = HitTestItem(*v, x, y);
    if (idx >= 0)
      HandleDockClick(*v, idx, msg);
    return 0;
  }
  }
  return DefWindowProcW(hWnd, msg, wParam, lParam);
}

// =============================================================================
// MOD WINDOW PROCEDURE & RESET
// =============================================================================

void ResetAll() {
  StopFrames();
  ShutdownVsyncThread();
  WatchWindows(false);
  WatchWindowDrops(false);
  Try(DestroyLabel);
  Try(DestroyPreviewShelf);
  Try(DestroyPowerPanel);
  Try(DestroyDockViews);
  Try(RemoveAppBars);
  Try(HideTaskbars);
  for (auto const &tl : g_taskLists) {
    if (tl.listHwnd && IsWindow(tl.listHwnd)) {
      InvalidateRect(tl.listHwnd, nullptr, TRUE);
    }
  }

  g_taskLists.clear();
  g_taskImageLists.clear();
  g_previewCardIcons = {};
  g_iconCache = {};
  g_iconRetryAt = {};
  g_thumbAnchor = {};
  g_thumbHwnd = nullptr;
  g_thumbDisplayDepth = 0;
  g_hoverPreviewViewHwnd = nullptr;
  g_hoverPreviewTargetGroup = nullptr;
  g_hoverPreviewShownGroup = nullptr;
  g_thumbFromClick = false;
  g_d2dFactory = nullptr;
  ShutdownGdiplus();

  g_dockStarted = false;
  if (HWND w = g_modWindow.exchange(nullptr)) {
    KillTimer(w, kStartDockTimer);
    KillTimer(w, kIconRetryTimer);
    KillTimer(w, kHoverPreviewTimer);
    KillTimer(w, kHoverDismissTimer);
    KillTimer(w, kPreviewWatchTimer);
    KillTimer(w, kPowerWatchTimer);
    DestroyWindow(w);
  }
}

LRESULT CALLBACK ModWindowProc(HWND hWnd, UINT msg, WPARAM wParam,
                               LPARAM lParam) {
  switch (msg) {
  case kAppBarMessage:
    if (wParam == ABN_POSCHANGED && !g_unloading)
      Try(UpdateAppBars);
    return 0;
  case kUpdateOverWindowsMessage:
    if (!g_unloading) {
      Try(UpdateAppBars);
      Try(HideTaskbars);
    }
    return 0;
  case kSyncDockMessage:
    if (!g_unloading) {
      EnsureDockViews();
      for (auto &v : g_dockViews)
        v.needsIconSync = true;
      StartFrames();
    }
    return 0;
  case kFrameMessage:
    if (!g_unloading)
      Try(OnFrame, L"OnFrame");
    return 0;
  case WM_TIMER:
    switch (wParam) {
    case kReapplyTimer:
      KillTimer(hWnd, kReapplyTimer);
      if (!g_unloading) {
        EnsureDockViews();
        MarkTaskListsDirty();
        ApplyAutoHide();
        Try(UpdateAppBars);
        Try(HideTaskbars);
      }
      return 0;
    case kStartDockTimer:
      KillTimer(hWnd, kStartDockTimer);
      if (!g_unloading && !g_dockStarted && FindTaskbar())
        Try(StartDockOnTaskbarThread, L"StartDockOnTaskbarThread");
      return 0;
    case kIconRetryTimer:
      KillTimer(hWnd, kIconRetryTimer);
      if (!g_unloading) {
        for (auto &v : g_dockViews)
          v.needsRedrawPlate = true;
        StartFrames();
      }
      return 0;
    case kPollTimer:
      Try(OnPollTimer);
      return 0;
    case kMaximizedCheckTimer:
      KillTimer(hWnd, kMaximizedCheckTimer);
      Try(CheckWindowMaximized);
      return 0;
    case kFrameFallbackTimer:
      if (!g_unloading && g_frameRunning)
        Try(OnFrame, L"OnFrame");
      return 0;
    case kHoverPreviewTimer:
      Try(OnHoverPreviewTimer, L"OnHoverPreviewTimer");
      return 0;
    case kHoverDismissTimer:
      Try(OnHoverDismissTimer, L"OnHoverDismissTimer");
      return 0;
    case kPreviewWatchTimer:
      Try(OnPreviewWatchTimer, L"OnPreviewWatchTimer");
      return 0;
    case kPowerWatchTimer:
      Try(OnPowerWatchTimer, L"OnPowerWatchTimer");
      return 0;
    }
    break;
  case WM_SETTINGCHANGE:
  case WM_DISPLAYCHANGE:
    if (!g_unloading) {
      RefreshSystemAppsLightTheme();
      ScheduleOverWindows(false);
      for (auto &v : g_dockViews)
        v.needsRedrawPlate = true;
      if (g_preview.visible) {
        g_preview.needsLayout = true;
        g_preview.needsRedraw = true;
      }
      if (g_power.visible) {
        g_power.needsLayout = true;
        g_power.needsRedraw = true;
      }
      RequestDockSync();
    }
    break;
  }
  return DefWindowProcW(hWnd, msg, wParam, lParam);
}

// =============================================================================
// EXPLORER.EXE HOOK IMPLEMENTATIONS
// =============================================================================

void WINAPI TrayUI__HandleSettingChange_Hook(void *pThis, HWND hwnd, UINT msg,
                                             WPARAM wp, LPARAM lp) {
  TrayUI__HandleSettingChange_Original(pThis, hwnd, msg, wp, lp);
  if (!g_unloading) {
    if (HWND mw = g_modWindow)
      PostMessageW(mw, WM_SETTINGCHANGE, 0, 0);
  }
}

LRESULT WINAPI CTaskListWnd_v_WndProc_Hook(void *pThis, HWND hwnd, UINT msg,
                                           WPARAM wp, LPARAM lp) {
  if (!g_unloading) {
    if (msg == WM_NCDESTROY) {
      UnregisterTaskList(pThis, hwnd);
    } else if (msg != WM_NCCREATE && msg != WM_DESTROY) {
      RegisterTaskList(pThis, hwnd);
    }
  }
  return CTaskListWnd_v_WndProc_Original(pThis, hwnd, msg, wp, lp);
}

void WINAPI CTaskListWnd__HandlePaint_Hook(void *pThis, HDC hdc) {
  if (g_unloading)
    return CTaskListWnd__HandlePaint_Original(pThis, hdc);
}

void MarkTaskListsDirty() {
  if (g_unloading)
    return;
  for (auto &v : g_dockViews)
    v.needsIconSync = true;
  StartFrames();
}

HRESULT WINAPI CTaskListWnd_ActivateTask_Hook(void *pUI, void *pGroup,
                                              void *pItem) {
  HRESULT hr = CTaskListWnd_ActivateTask_Original(pUI, pGroup, pItem);
  MarkTaskListsDirty();
  return hr;
}

HRESULT WINAPI CTaskListWnd_TaskCreated_Hook(void *pUI, void *pGroup,
                                             void *pItem) {
  HRESULT hr = CTaskListWnd_TaskCreated_Original(pUI, pGroup, pItem);
  MarkTaskListsDirty();
  return hr;
}

HRESULT WINAPI CTaskListWnd_TaskDestroyed_Hook(void *pUI, void *pGroup,
                                               void *pItem, int flags) {
  HRESULT hr = CTaskListWnd_TaskDestroyed_Original(pUI, pGroup, pItem, flags);
  MarkTaskListsDirty();
  return hr;
}

HRESULT WINAPI CTaskListWnd_TaskReordered_Hook(void *pUI, void *pGroup,
                                               void *pItem) {
  HRESULT hr = CTaskListWnd_TaskReordered_Original(pUI, pGroup, pItem);
  MarkTaskListsDirty();
  return hr;
}

HRESULT WINAPI CTaskListWnd_TaskInclusionChanged_Hook(void *pUI, void *pGroup,
                                                      void *pItem) {
  HRESULT hr = CTaskListWnd_TaskInclusionChanged_Original(pUI, pGroup, pItem);
  MarkTaskListsDirty();
  return hr;
}

HRESULT WINAPI CTaskListWnd_TaskProgressUpdate_Hook(void *pUI, void *pGroup,
                                                    void *pItem, int param) {
  HRESULT hr =
      CTaskListWnd_TaskProgressUpdate_Original(pUI, pGroup, pItem, param);
  MarkTaskListsDirty();
  return hr;
}

HRESULT WINAPI CTaskListWnd_RedrawTask_Hook(void *pUI, void *pGroup,
                                            void *pItem, DWORD flags) {
  HRESULT hr = CTaskListWnd_RedrawTask_Original(pUI, pGroup, pItem, flags);
  MarkTaskListsDirty();
  return hr;
}

void WINAPI CTaskListWnd_InvalidateTaskGroup_Hook(void *pUI, void *pGroup) {
  CTaskListWnd_InvalidateTaskGroup_Original(pUI, pGroup);
  MarkTaskListsDirty();
}

void WINAPI CTaskListWnd_HandleTaskGroupPinned_Hook(void *pUI, void *pGroup) {
  CTaskListWnd_HandleTaskGroupPinned_Original(pUI, pGroup);
  MarkTaskListsDirty();
}

void WINAPI CTaskListWnd_HandleTaskGroupUnpinned_Hook(void *pUI, void *pGroup,
                                                      int flags) {
  CTaskListWnd_HandleTaskGroupUnpinned_Original(pUI, pGroup, flags);
  MarkTaskListsDirty();
}

HRESULT WINAPI CTaskBand_GetImageList_Hook(void *pBand, UINT kind,
                                           HIMAGELIST *ppIml) {
  HRESULT hr = CTaskBand_GetImageList_Original(pBand, kind, ppIml);
  if (SUCCEEDED(hr) && ppIml && *ppIml) {
    if (std::find(g_taskImageLists.begin(), g_taskImageLists.end(), *ppIml) ==
        g_taskImageLists.end()) {
      g_taskImageLists.push_back(*ppIml);
    }
  }
  return hr;
}

void WINAPI CTaskListWnd__ShowToolTip_Hook(void *pBase, DWORD flags) {
  if (g_unloading || !g_settings.tooltips)
    CTaskListWnd__ShowToolTip_Original(pBase, flags);
}

HRESULT WINAPI CTaskListWnd__DisplayExtendedUI_Hook(void *pBase, void *pTBGroup,
                                                    int itemIdx, DWORD flags,
                                                    int param4) {
  if (!g_unloading && g_settings.previewStyle == PreviewStyle::Mac &&
      pTBGroup && CTaskBtnGroup_GetGroup_Addr &&
      IsReadableMemory(pTBGroup, sizeof(void *))) {
    bool click = (flags & 2) != 0;
    if (!click && !g_settings.previews)
      return S_OK;
    if (void *pGroup = CTaskBtnGroup_GetGroup_Addr(pTBGroup)) {
      HMONITOR baseMon = nullptr;
      for (auto const &tl : g_taskLists) {
        if (tl.base == pBase) {
          baseMon = tl.monitor;
          break;
        }
      }
      DockView const *matchView = nullptr;
      DockItemData const *matchItem = nullptr;
      if (FindDockItemForGroup(pGroup, baseMon, matchView, matchItem) &&
          matchItem->isRunning) {
        ShowMacPreviewForGroup(*matchView, *matchItem, /*forHover=*/!click,
                               /*sticky=*/click);
        return S_OK;
      }
    }
  }
  return CTaskListWnd__DisplayExtendedUI_Original(pBase, pTBGroup, itemIdx,
                                                  flags, param4);
}

BOOL WINAPI CTaskListThumbnailWnd_DisplayUI_Hook(void *pThis, void *pTBGroup,
                                                 void *pItem1, void *pItem2,
                                                 DWORD flags) {
  ThumbDepthGuard guard(g_thumbDisplayDepth);
  if (!g_unloading && pTBGroup && CTaskBtnGroup_GetGroup_Addr &&
      IsReadableMemory(pTBGroup, sizeof(void *))) {
    if (void *pGroup = CTaskBtnGroup_GetGroup_Addr(pTBGroup)) {
      bool forHover = (flags & 2) == 0;
      if (!SetThumbAnchorForGroup(pGroup, forHover))
        g_thumbAnchor.active = false;
    }
  }
  BOOL shown = CTaskListThumbnailWnd_DisplayUI_Original(pThis, pTBGroup, pItem1,
                                                        pItem2, flags);
  RepositionThumbWindowIfVisible();
  return shown;
}

void WINAPI CTaskListThumbnailWnd_LayoutThumbnails_Hook(void *pThis) {
  ThumbDepthGuard guard(g_thumbDisplayDepth);
  CTaskListThumbnailWnd_LayoutThumbnails_Original(pThis);
  RepositionThumbWindowIfVisible();
}

LRESULT WINAPI CTaskListThumbnailWnd_v_WndProc_Hook(void *pThis, HWND hwnd,
                                                   UINT msg, WPARAM wp,
                                                   LPARAM lp) {
  if (hwnd && msg != WM_NCDESTROY)
    g_thumbHwnd = hwnd;
  if (!g_unloading && g_thumbAnchor.active) {
    if (msg == WM_WINDOWPOSCHANGING && lp) {
      auto *wpos = (WINDOWPOS *)lp;
      if (wpos->flags & SWP_HIDEWINDOW) {
        if (g_thumbDisplayDepth == 0)
          ClearThumbState();
      } else if (!(wpos->flags & SWP_NOMOVE) || (wpos->flags & SWP_SHOWWINDOW)) {
        POINT pt{};
        if (ResolveThumbWindowPlacement(
                hwnd, wpos->cx, wpos->cy, (wpos->flags & SWP_NOSIZE) != 0, pt)) {
          wpos->x = pt.x;
          wpos->y = pt.y;
          wpos->hwndInsertAfter = HWND_TOPMOST;
          wpos->flags &= ~(SWP_NOMOVE | SWP_NOZORDER);
        }
      }
    } else if (msg == WM_SHOWWINDOW && !wp) {
      if (g_thumbDisplayDepth == 0)
        ClearThumbState();
    }
  }
  if (msg == WM_NCDESTROY)
    ClearThumbState(hwnd);
  return CTaskListThumbnailWnd_v_WndProc_Original(pThis, hwnd, msg, wp, lp);
}

// =============================================================================
// HOOK INSTALLATION
// =============================================================================

bool HookExplorerSymbols() {
  HMODULE explorer = GetModuleHandleW(nullptr);
  if (!explorer)
    return false;

  // explorer.exe
  WindhawkUtils::SYMBOL_HOOK hooks[] = {
      {{LR"(public: void __cdecl TrayUI::_HandleSettingChange(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
       &TrayUI__HandleSettingChange_Original,
       TrayUI__HandleSettingChange_Hook,
       true},
      {{LR"(protected: virtual __int64 __cdecl CTaskListWnd::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
       &CTaskListWnd_v_WndProc_Original,
       CTaskListWnd_v_WndProc_Hook},
      {{LR"(protected: void __cdecl CTaskListWnd::_HandlePaint(struct HDC__ *))"},
       &CTaskListWnd__HandlePaint_Original,
       CTaskListWnd__HandlePaint_Hook},
      {{LR"(const CTaskListWnd::`vftable'{for `ITaskListUI'})"},
       &CTaskListWnd_vftable_ITaskListUI},
      {{LR"(const CTaskListWndMulti::`vftable'{for `ITaskListUI'})"},
       &CTaskListWndMulti_vftable_ITaskListUI,
       nullptr,
       true},
      {{LR"(const CTaskListWnd::`vftable'{for `ITaskListSite'})"},
       &CTaskListWnd_vftable_ITaskListSite},
      {{LR"(const CTaskListWnd::`vftable'{for `ITaskListAcc'})"},
       &CTaskListWnd_vftable_ITaskListAcc},
      {{LR"(const CTaskListWnd::`vftable'{for `IDropTarget'})"},
       &CTaskListWnd_vftable_IDropTarget,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::GetTaskAtIndex(int,struct ITaskGroup * *,struct ITaskItem * *,int *,bool *))"},
       &CTaskListWnd_GetTaskAtIndex_Addr},
      {{LR"(public: virtual long __cdecl CTaskListWnd::GetActiveBtn(struct ITaskGroup * *,int *))"},
       &CTaskListWnd_GetActiveBtn_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::DoDefaultAction(struct ITaskGroup *,int))"},
       &CTaskListWnd_DoDefaultAction_Addr,
       nullptr,
       true},
      {{LR"(protected: struct ITaskBtnGroup * __cdecl CTaskListWnd::_GetTBGroupFromGroup(struct ITaskGroup *,int *))"},
       &CTaskListWnd__GetTBGroupFromGroup_Addr,
       nullptr,
       true},
      {{LR"(protected: void __cdecl CTaskListWnd::_HandleClick(struct ITaskBtnGroup *,int,enum CTaskListWnd::eCLICKACTION,int,int))"},
       &CTaskListWnd__HandleClick_Addr,
       nullptr,
       true},
      {{LR"(protected: long __cdecl CTaskListWnd::_DisplayExtendedUI(struct ITaskBtnGroup *,int,unsigned long,int))"},
       &CTaskListWnd__DisplayExtendedUI_Original,
       CTaskListWnd__DisplayExtendedUI_Hook,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::DismissHoverUI(int))"},
       &CTaskListWnd_DismissHoverUI_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWndMulti::DismissHoverUI(int))"},
       &CTaskListWndMulti_DismissHoverUI_Addr,
       nullptr,
       true},
      {{LR"(public: virtual void __cdecl CTaskListWnd::OnContextMenu(struct tagPOINT,struct HWND__ *,bool,struct ITaskGroup *,struct ITaskItem *))"},
       &CTaskListWnd_OnContextMenu_Addr,
       nullptr,
       true},
      {{LR"(public: virtual void __cdecl CTaskListWnd::SwitchToItem(struct ITaskItem *))"},
       &CTaskListWnd_SwitchToItem_Addr,
       nullptr,
       true},
      {{LR"(public: virtual void __cdecl CTaskListWnd::CloseItem(struct ITaskItem *))"},
       &CTaskListWnd_CloseItem_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::ShowJumpView(struct ITaskGroup *,struct ITaskItem *,bool))"},
       &CTaskListWnd_ShowJumpView_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWndMulti::ShowJumpView(struct ITaskGroup *,struct ITaskItem *,bool))"},
       &CTaskListWndMulti_ShowJumpView_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::ReorderTaskGroup(struct ITaskGroup *,struct ITaskGroup *))"},
       &CTaskListWnd_ReorderTaskGroup_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWndMulti::ReorderTaskGroup(struct ITaskGroup *,struct ITaskGroup *))"},
       &CTaskListWndMulti_ReorderTaskGroup_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::GetTaskbarIconRect(struct ITaskGroup *,struct ITaskItem *,struct tagRECT *))"},
       &CTaskListWnd_GetTaskbarIconRect_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWndMulti::GetTaskbarIconRect(struct ITaskGroup *,struct ITaskItem *,struct tagRECT *))"},
       &CTaskListWndMulti_GetTaskbarIconRect_Addr,
       nullptr,
       true},
      {{LR"(protected: void __cdecl CTaskListWnd::_ShowToolTip(enum ShowToolTipFlags))"},
       &CTaskListWnd__ShowToolTip_Original,
       CTaskListWnd__ShowToolTip_Hook,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::ActivateTask(struct ITaskGroup *,struct ITaskItem *))"},
       &CTaskListWnd_ActivateTask_Original,
       CTaskListWnd_ActivateTask_Hook,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::TaskCreated(struct ITaskGroup *,struct ITaskItem *))"},
       &CTaskListWnd_TaskCreated_Original,
       CTaskListWnd_TaskCreated_Hook,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::TaskDestroyed(struct ITaskGroup *,struct ITaskItem *,enum TaskDestroyedFlags))"},
       &CTaskListWnd_TaskDestroyed_Original,
       CTaskListWnd_TaskDestroyed_Hook,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::TaskReordered(struct ITaskGroup *,struct ITaskItem *))"},
       &CTaskListWnd_TaskReordered_Original,
       CTaskListWnd_TaskReordered_Hook,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::TaskInclusionChanged(struct ITaskGroup *,struct ITaskItem *))"},
       &CTaskListWnd_TaskInclusionChanged_Original,
       CTaskListWnd_TaskInclusionChanged_Hook,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::TaskProgressUpdate(struct ITaskGroup *,struct ITaskItem *,int))"},
       &CTaskListWnd_TaskProgressUpdate_Original,
       CTaskListWnd_TaskProgressUpdate_Hook,
       true},
      {{LR"(public: virtual long __cdecl CTaskListWnd::RedrawTask(struct ITaskGroup *,struct ITaskItem *,unsigned long))"},
       &CTaskListWnd_RedrawTask_Original,
       CTaskListWnd_RedrawTask_Hook,
       true},
      {{LR"(public: virtual void __cdecl CTaskListWnd::InvalidateTaskGroup(struct ITaskGroup *))"},
       &CTaskListWnd_InvalidateTaskGroup_Original,
       CTaskListWnd_InvalidateTaskGroup_Hook,
       true},
      {{LR"(public: virtual void __cdecl CTaskListWnd::HandleTaskGroupPinned(struct ITaskGroup *))"},
       &CTaskListWnd_HandleTaskGroupPinned_Original,
       CTaskListWnd_HandleTaskGroupPinned_Hook,
       true},
      {{LR"(public: virtual void __cdecl CTaskListWnd::HandleTaskGroupUnpinned(struct ITaskGroup *,enum HandleTaskGroupUnpinnedFlags))"},
       &CTaskListWnd_HandleTaskGroupUnpinned_Original,
       CTaskListWnd_HandleTaskGroupUnpinned_Hook,
       true},
      {{LR"(public: virtual int __cdecl CTaskBtnGroup::GetNumItems(void))"},
       &CTaskBtnGroup_GetNumItems_Addr,
       nullptr,
       true},
      {{LR"(public: virtual struct ITaskItem * __cdecl CTaskBtnGroup::GetTaskItem(int))"},
       &CTaskBtnGroup_GetTaskItem_Addr,
       nullptr,
       true},
      {{LR"(public: virtual struct ITaskGroup * __cdecl CTaskBtnGroup::GetGroup(void))"},
       &CTaskBtnGroup_GetGroup_Addr,
       nullptr,
       true},
      {{LR"(private: virtual __int64 __cdecl CTaskListThumbnailWnd::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
       &CTaskListThumbnailWnd_v_WndProc_Original,
       CTaskListThumbnailWnd_v_WndProc_Hook,
       true},
      {{LR"(public: virtual int __cdecl CTaskListThumbnailWnd::DisplayUI(struct ITaskBtnGroup *,struct ITaskItem *,struct ITaskItem *,unsigned long))"},
       &CTaskListThumbnailWnd_DisplayUI_Original,
       CTaskListThumbnailWnd_DisplayUI_Hook,
       true},
      {{LR"(public: virtual void __cdecl CTaskListThumbnailWnd::LayoutThumbnails(void))"},
       &CTaskListThumbnailWnd_LayoutThumbnails_Original,
       CTaskListThumbnailWnd_LayoutThumbnails_Hook,
       true},
      {{LR"(public: virtual int __cdecl CTaskBtnGroup::IsFlashing(void))"},
       &CTaskBtnGroup_IsFlashing_Addr,
       nullptr,
       true},
      {{LR"(public: virtual unsigned long __cdecl CTaskBtnGroup::GetGroupProgress(enum _TBPSTATE *,int *))"},
       &CTaskBtnGroup_GetGroupProgress_Addr,
       nullptr,
       true},
      {{LR"(public: virtual unsigned short const * __cdecl CTaskGroup::GetAppID(void))"},
       &CTaskGroup_GetAppID_Addr,
       nullptr,
       true},
      {{LR"(public: virtual unsigned short const * __cdecl CTaskGroup::GetExeName(void))"},
       &CTaskGroup_GetExeName_Addr,
       nullptr,
       true},
      {{LR"(public: virtual struct _ITEMIDLIST_ABSOLUTE const * __cdecl CTaskGroup::GetShortcutIDList(void))"},
       &CTaskGroup_GetShortcutIDList_Addr,
       nullptr,
       true},
      {{LR"(public: virtual struct _ITEMIDLIST_ABSOLUTE * __cdecl CTaskGroup::GetApplicationIDList(void))"},
       &CTaskGroup_GetApplicationIDList_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskGroup::GetTitleText(struct ITaskItem *,unsigned short *,int))"},
       &CTaskGroup_GetTitleText_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskGroup::GetToolTipText(struct ITaskItem *,unsigned short *,int))"},
       &CTaskGroup_GetToolTipText_Addr,
       nullptr,
       true},
      {{LR"(public: virtual int __cdecl CTaskGroup::GetNumItems(void))"},
       &CTaskGroup_GetNumItems_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskGroup::GetIconId(struct ITaskItem *,int *))"},
       &CTaskGroup_GetIconId_Addr,
       nullptr,
       true},
      {{LR"(public: virtual long __cdecl CTaskBand::GetImageList(unsigned int,struct _IMAGELIST * *))"},
       &CTaskBand_GetImageList_Original,
       CTaskBand_GetImageList_Hook,
       true},
      {{LR"(const CWindowTaskItem::`vftable'{for `ITaskItem'})"},
       &CWindowTaskItem_vftable_ITaskItem,
       nullptr,
       true},
      {{LR"(const CImmersiveTaskItem::`vftable'{for `ITaskItem'})"},
       &CImmersiveTaskItem_vftable_ITaskItem,
       nullptr,
       true},
      {{LR"(const CImmersiveTaskItem::`vftable')"},
       &CImmersiveTaskItem_vftable,
       nullptr,
       true},
      {{LR"(public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void))"},
       &CWindowTaskItem_GetWindow_Addr,
       nullptr,
       true},
      {{LR"(public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetWindow(void))"},
       &CImmersiveTaskItem_GetWindow_Addr,
       nullptr,
       true},
      {{LR"(public: virtual struct HICON__ * __cdecl CTaskItem::GetOverlayIcon(void))"},
       &CTaskItem_GetOverlayIcon_Addr,
       nullptr,
       true},
  };
  return WindhawkUtils::HookSymbols(explorer, hooks, ARRAYSIZE(hooks));
}

// =============================================================================
// WINDHAWK ENTRY POINTS
// =============================================================================

void StartDockOnTaskbarThread() {
  if (g_unloading || g_dockStarted.exchange(true))
    return;
  if (HWND w = EnsureModWindow())
    KillTimer(w, kStartDockTimer);
  EnsureDockViews();
  UpdatePolling();
  ScheduleOverWindows(true);
  if (HWND w = EnsureModWindow())
    SetTimer(w, kReapplyTimer, 2000, nullptr);

  ForEachTaskbarWindow([](HWND tb, bool primary) {
    if (primary) {
      HWND rebar = FindWindowExW(tb, nullptr, L"ReBarWindow32", nullptr);
      HWND taskSw =
          rebar ? FindWindowExW(rebar, nullptr, L"MSTaskSwWClass", nullptr)
                : nullptr;
      HWND list =
          taskSw ? FindWindowExW(taskSw, nullptr, L"MSTaskListWClass", nullptr)
                 : nullptr;
      if (list) {
        SendMessageW(list, WM_NULL, 0, 0);
        InvalidateRect(list, nullptr, FALSE);
      }
    } else {
      HWND worker = FindWindowExW(tb, nullptr, L"WorkerW", nullptr);
      HWND list =
          worker ? FindWindowExW(worker, nullptr, L"MSTaskListWClass", nullptr)
                 : nullptr;
      if (list) {
        SendMessageW(list, WM_NULL, 0, 0);
        InvalidateRect(list, nullptr, FALSE);
      }
    }
  });
}

BOOL Wh_ModInit() {
  LoadSettings();
  g_managingAutoHide =
      Wh_GetIntValue(UserValueName(L"managingAutoHide").c_str(), 0) != 0;
  g_autoHideBefore =
      Wh_GetIntValue(UserValueName(L"autoHideBefore").c_str(), 0) != 0;
  g_dockShown = g_settings.autoHide == AutoHide::On ? 0.0f : 1.0f;

  if (!HookExplorerSymbols()) {
    Wh_Log(L"explorer.exe symbol hooking failed");
    return FALSE;
  }
  return TRUE;
}

void Wh_ModAfterInit() {
  if (HWND tb = FindTaskbar()) {
    RunFromWindowThread(
        tb, [](void *) { StartDockOnTaskbarThread(); }, nullptr);
  }
}

void Wh_ModBeforeUninit() {
  g_unloading = true;
  HWND target = g_modWindow.load();
  if (!target)
    target = FindTaskbar();
  if (!target || !RunFromWindowThread(target, [](void *) { ResetAll(); }, nullptr)) {
    StopFrames();
    ShutdownVsyncThread();
  }
  ApplyAutoHide();
  UnregisterClassW(kPowerClass, ModuleInstance());
  UnregisterClassW(kPreviewClass, ModuleInstance());
  UnregisterClassW(kDockClass, ModuleInstance());
  UnregisterClassW(kWindowClass, ModuleInstance());
}

void Wh_ModSettingsChanged() {
  HWND tb = FindTaskbar();
  bool ran = tb && RunFromWindowThread(
                       tb,
                       [](void *) {
                         LoadSettings();
                         Try(HideLabel);
                         if (!g_settings.previews)
                           DismissHoverPreview();
                         if (g_settings.previewStyle == PreviewStyle::Mac) {
                           DismissNativeThumbnails();
                           if (g_preview.visible) {
                             g_preview.bitmaps.clear();
                             g_preview.needsLayout = true;
                             g_preview.needsRedraw = true;
                           }
                         } else {
                           HidePreviewShelf(true);
                         }
                         if (!g_settings.power.enabled) {
                           HidePowerPanel(true);
                         } else if (g_power.visible) {
                           g_power.entries = BuildPowerEntries();
                           g_power.hoveredIndex = -1;
                           g_power.needsLayout = true;
                           g_power.needsRedraw = true;
                         }
                         g_iconCache.clear();
                         g_iconRetryAt.clear();
                         g_previewCardIcons.clear();
                         Try(UpdatePolling);
                         Try(EnsureDockViews);
                         for (auto &v : g_dockViews) {
                           v.itemBitmaps.clear();
                           v.overlayBitmaps.clear();
                           v.needsIconSync = true;
                           v.needsRedrawPlate = true;
                         }
                         ScheduleOverWindows(true);
                         StartFrames();
                       },
                       nullptr);
  if (!ran)
    LoadSettings();
}
